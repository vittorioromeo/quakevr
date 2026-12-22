#pragma once
#include "Zancle/Base/PlacementNew.hpp"
#include "Zancle/Trait/IsConst.hpp"

namespace qvr
{
class SeatCtx;
}

namespace qvr::mem
{
// Changes only at a server-world boundary, even when a map reuses the same model.
// A renderer starting, reconnecting or reloading never advances this counter.
[[nodiscard]] int serverWorldGeneration();

// Construct directly in the existing, complete object's storage. No T-sized stack temporary.
template <class T>
void reconstruct(T& value)
{
    static_assert(!za::isConst<T> && requires {
        T{};
        value.~T();
    }, "reset requires a mutable, default-constructible object");
    static_assert(noexcept(value.~T()), "reset destructors must not throw");
    value.~T();
    ZA_PLACEMENT_NEW(&value) T{};
}

// When the resets run (each event's hooks call resetAll; what must come before or after it stays a call there).
enum class ResetEvent
{
    ServerWorld, // the server's world gone (VR_OnClearMemory, VR_OnSpawnServerBeforeLoad: a map, a changelevel, a
                 // loaded game): what it kept by entity number would name another entity of the next world
    ClientWorld, // seat zero owns the shared map, its replicas and saved effects. Secondary clients can rejoin it.
    ClientState, // the client's state cleared (VR_OnClientClearState: CL_ParseServerInfo, and VR_OnClearMemory but on a
                 // dedicated server: there once for each seat, in its scope): cl_entities and cl.time start over
    // (VR_OnClearMemory runs both before Host_ClearMemory frees the old world, so a reset may read its models and
    // edicts; at VR_OnSpawnServerBeforeLoad there is no world, sv and the current cl zeroed. Never run one in between.)
    ModelSlots, // some models' slots emptied for other models (VR_OnModelSlotsEmptied: after VR_OnClearMemory, or a
                // game switch): what a system keeps by a model's pointer across maps
    ServerConnection, // just the affected slot at SV_ConnectClient and SV_DropClient
    Test,             // vr_resets test's own registrations alone (made and gone inside the test)
    Count,
};

// The order within an event: a reset that reads or changes another's state says so by its phase.
enum class ResetPhase
{
    World,    // the server's Box3D world, destroyed first: whatever holds its ids forgets them after it is gone
    State,    // a system's own state, which no other reset reads or changes: almost every one
    Settings, // last: what puts settings back (their change hooks reach other systems, which have forgotten the world)
};

[[nodiscard]] const char* name(ResetEvent event);
[[nodiscard]] const char* name(ResetPhase phase);

// A client's state is one player's: its resets are handed the seat it is for, and all the others, which know no seat,
// can't be registered for it. Both are checked as the registration compiles (the names below are the error's text: they
// exist nowhere).
void a_ClientState_reset_takes_the_SeatCtx_it_is_for();
void only_a_ClientState_reset_takes_a_SeatCtx();
struct SharedEvent
{
    ResetEvent event;
    consteval SharedEvent(const ResetEvent e) : event(e)
    {
        if (e == ResetEvent::ClientState)
            a_ClientState_reset_takes_the_SeatCtx_it_is_for();
    }
};
struct SeatEvent
{
    ResetEvent event;
    consteval SeatEvent(const ResetEvent e) : event(e)
    {
        if (e != ResetEvent::ClientState)
            only_a_ClientState_reset_takes_a_SeatCtx();
    }
};

// A registered reset. Static storage (a file's namespace scope, not const: the list links through it), except the
// test's own; never copied. The list is kept in order as each is made (event, phase, system's name), so it is the same
// whichever file's initialiser runs first.
class Reset
{
public:
    Reset(const char* system, SharedEvent event, ResetPhase phase, void (*forget)()) noexcept :
        Reset(system, event.event, phase, forget, nullptr, nullptr)
    {
    }
    Reset(const char* system, SharedEvent event, ResetPhase phase, void* owner, void (*clear)(void*)) noexcept :
        Reset(system, event.event, phase, nullptr, owner, clear)
    {
    }
    // One player's (ClientState): `forgetSeat` clears what it is handed and no one else's. PerSeat::forEachStored,
    // which reaches every seat, is refused in it (qvr_checks seat_state; in a build with the tests, also as it runs).
    Reset(const char* system, SeatEvent event, ResetPhase phase, void (*forgetSeat)(const SeatCtx&)) noexcept :
        Reset(system, event.event, phase, nullptr, nullptr, nullptr)
    {
        forgetSeat_ = forgetSeat;
    }
    Reset(const char* system, SeatEvent event, ResetPhase phase, void* owner, void (*clearSeat)(void*, const SeatCtx&)) noexcept
        :
        Reset(system, event.event, phase, nullptr, owner, nullptr)
    {
        clearSeat_ = clearSeat;
    }
    // A SharedWorld registration clears its own value without a second file-scope handle.
    struct ClearValue
    {
    };
    template <class T>
    Reset(const char* system, SharedEvent event, ResetPhase phase, ClearValue, T& value) noexcept :
        Reset(system, event.event, phase, nullptr, &value, [](void* owner) { reconstruct(*static_cast<T*>(owner)); })
    {
    }
    Reset(const char* system, void* owner, void (*clearSlot)(void*, int)) noexcept :
        Reset(system, ResetEvent::ServerConnection, ResetPhase::State, nullptr, owner, nullptr)
    {
        clearSlot_ = clearSlot;
    }
    ~Reset();
    Reset(const Reset&)            = delete;
    Reset& operator=(const Reset&) = delete;

    [[nodiscard]] const char* system() const
    {
        return system_;
    }
    [[nodiscard]] ResetEvent event() const
    {
        return event_;
    }
    [[nodiscard]] ResetPhase phase() const
    {
        return phase_;
    }
    // `slot`: a ServerConnection reset's (-1: every slot); `seat`: a ClientState reset's (null for the others).
    void run(int slot, const SeatCtx* seat) const
    {
        if (forgetSeat_)
            forgetSeat_(*seat);
        else if (clearSeat_)
            clearSeat_(owner_, *seat);
        else if (clearSlot_)
            clearSlot_(owner_, slot);
        else if (clear_)
            clear_(owner_);
        else
            forget_();
    }

    [[nodiscard]] static const Reset* first();
    [[nodiscard]] const Reset*        next() const
    {
        return next_;
    }

private:
    Reset(const char* system, ResetEvent event, ResetPhase phase, void (*forget)(), void* owner, void (*clear)(void*)) noexcept;

    const char* system_;
    ResetEvent  event_;
    ResetPhase  phase_;
    void (*forget_)();
    Reset* next_;
    void*  owner_{};
    void (*clear_)(void*){};
    void (*clearSlot_)(void*, int){};
    void (*forgetSeat_)(const SeatCtx&){};
    void (*clearSeat_)(void*, const SeatCtx&){};
};

// A ClientState reset is running (PerSeat::forEachStored refuses to).
[[nodiscard]] bool inSeatReset();
[[noreturn]] void  everySeatInSeatReset();

} // namespace qvr::mem
