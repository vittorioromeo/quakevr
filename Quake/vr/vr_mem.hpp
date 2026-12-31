#pragma once
#include "vr_mem_reset.hpp"

// vr_mem.hpp -- the VR systems' scratch buffers and caches: each system owns its own, as one struct of containers
// wrapped in mem::Scratch or mem::Cache, which registers it here. Registered sets are
// - released: a scratch set at every map change (a one-off peak isn't kept for the rest of the session), a cache at the
//   events it names (the map, the game directory, a model reload);
// - counted: vr_memstats and vr_limits print their bytes, by system.
// Main thread only: a worker thread's buffers are its own (a local, a thread_local, or a context it is handed), never a
// registered set. How to add one: docs/vr-port/CODE_STYLE.md, "Scratch buffers and caches".
//
//     struct ClimbScratch
//     {
//         za::Vector<int> nearby;          // holds near a hand (nearbyHolds)
//         za::Vector<edict_t*> movers;     // (findHolds)
//     };
//     mem::Scratch<ClimbScratch> scratch{"climb"};
//
//     void findHolds(...)
//     {
//         za::Vector<int>& nearby = scratch.nearby; // cleared by its user: it keeps its capacity between calls
//         nearby.clear();

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/AnkerlUnorderedDenseFwd.hpp" // (includes13: a file that holds a map includes the full header)
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Reflection/Rfl.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"


#ifndef ZA_PRIV_RFL_HAS_SIZE_BUILTIN
// ZANCLE-TODO: the fallback's Anything converts to T&, which attempts to
// copy move-only fields (including maps of unique pointers). Probe these
// value-only aggregates with prvalues until Rfl supports them upstream.
namespace za::rfl::priv
{
template <SizeT>
struct ValueProbe
{
    template <class T>
    consteval operator T() const;
};

template <class T, SizeT... I>
    requires(__is_same(typename T::MoveOnlyBuffers, void))
inline constexpr bool isInitializableWithAnythings<T, IndexSequence<I...>> = requires { T{ValueProbe<I>{}...}; };
} // namespace za::rfl::priv
#endif

namespace qvr::mem
{

// What makes a cache stale (a scratch set is released at every map change).
enum Event : unsigned
{
    MapChange     = 1u << 0, // VR_OnClearMemory: a map, a changelevel, a loaded game, a disconnect (the hunk freed)
    GameDirChange = 1u << 1, // VR_OnGameDirChanged: the models' slots reused for other models, other games' files
    ModelReload   = 1u << 2, // vr_model_reload, vr_hand_reload: the VR models' data made again
    ModelSlots = 1u << 3, // VR_OnModelSlotsEmptied: some models' slots emptied for other models (a map change that let
                          // old maps' models go, a game switch): whatever is kept by a model's pointer
    Never = 0,            // a cache only counted: released by its owner alone (its data pointed into, say)
};

enum class Kind
{
    Scratch, // reused only to spare allocations: nothing in it means anything from one call to the next
    Cache,   // results kept for their key (a model, a texture, a setting): released on its events
};

// The heap memory a container holds (its capacity, and what its elements hold in turn). Every overload is declared
// first, so that each finds the others for its elements.
template <class T>
[[nodiscard]] za::SizeT        heldBytes(const T&);
[[nodiscard]] inline za::SizeT heldBytes(const za::String& s);
template <class A, class B>
[[nodiscard]] za::SizeT heldBytes(const ankerl::unordered_dense::detail::pair<A, B>& p);
template <class T>
[[nodiscard]] za::SizeT heldBytes(const za::Vector<T>& v);
template <class T, za::SizeT N>
[[nodiscard]] za::SizeT heldBytes(const za::SmallVector<T, N>& v);
template <class T, za::SizeT N>
[[nodiscard]] za::SizeT heldBytes(const za::InPlaceVector<T, N>& v);
template <class T, za::SizeT N>
[[nodiscard]] za::SizeT heldBytes(const za::Array<T, N>& a);
template <class T, za::SizeT N>
[[nodiscard]] za::SizeT heldBytes(const T (&a)[N]);
// (ankerl's map and set: its table, forward-declared, so that this header does not need the 2k-line
// AnkerlUnorderedDense.hpp; V void is a set)
template <class K, class V, class H, class E, class B, class C>
[[nodiscard]] za::SizeT heldBytes(const ankerl::unordered_dense::detail::table<K, V, H, E, B, C>& m);
template <class K, class H, class E, class B, class C>
[[nodiscard]] za::SizeT heldBytes(const ankerl::unordered_dense::detail::table<K, void, H, E, B, C>& s);
template <class T>
[[nodiscard]] za::SizeT heldBytes(const za::UniquePtr<T>& p);

template <class T>
za::SizeT heldBytes(const T&)
{
    return 0; // a value that holds no heap memory
}

inline za::SizeT heldBytes(const za::String& s)
{
    return s.capacity() > za::String{}.capacity() ? s.capacity() + 1 : 0; // (within the small-string buffer: none)
}

template <class A, class B>
za::SizeT heldBytes(const ankerl::unordered_dense::detail::pair<A, B>& p)
{
    return heldBytes(p.first) + heldBytes(p.second);
}

template <class Range>
za::SizeT heldBytesOfElements(const Range& r)
{
    za::SizeT n = 0;
    for (const auto& e : r)
    {
        n += heldBytes(e);
    }
    return n;
}

template <class T>
za::SizeT heldBytes(const za::Vector<T>& v)
{
    return v.capacity() * sizeof(T) + heldBytesOfElements(v);
}

template <class T, za::SizeT N>
za::SizeT heldBytes(const za::SmallVector<T, N>& v)
{
    return (v.capacity() > N ? v.capacity() * sizeof(T) : 0) + heldBytesOfElements(v); // (within its own buffer: none)
}

template <class T, za::SizeT N>
za::SizeT heldBytes(const za::InPlaceVector<T, N>& v)
{
    return heldBytesOfElements(v);
}

template <class T, za::SizeT N>
za::SizeT heldBytes(const za::Array<T, N>& a)
{
    return heldBytesOfElements(a);
}

template <class T, za::SizeT N>
za::SizeT heldBytes(const T (&a)[N])
{
    return heldBytesOfElements(a);
}

template <class T>
za::SizeT heldBytes(const za::UniquePtr<T>& p)
{
    return p ? sizeof(T) + heldBytes(*p) : 0;
}

// A dense map: its values' vector and its buckets.
template <class K, class V, class H, class E, class B, class C>
za::SizeT heldBytes(const ankerl::unordered_dense::detail::table<K, V, H, E, B, C>& m)
{
    using Map = ankerl::unordered_dense::detail::table<K, V, H, E, B, C>;
    return m.values().capacity() * sizeof(typename Map::value_type) + m.bucket_count() * sizeof(B) + heldBytesOfElements(m);
}

template <class K, class H, class E, class B, class C>
za::SizeT heldBytes(const ankerl::unordered_dense::detail::table<K, void, H, E, B, C>& s)
{
    return s.values().capacity() * sizeof(K) + s.bucket_count() * sizeof(B) + heldBytesOfElements(s);
}

// Emptied, its memory given back.
template <class T>
void release(T& c)
{
    T empty{};
    za::genericSwap(c, empty);
}

// A registered set (the list is walked by the events and the reports). Static storage only: made before main (other
// files' static initialisers; the list's head is constant-initialised) and never copied.
class Registration
{
public:
    Registration(const char* system, Kind kind, unsigned events) noexcept;
    virtual ~Registration();
    Registration(const Registration&)            = delete;
    Registration& operator=(const Registration&) = delete;

    [[nodiscard]] const char* system() const
    {
        return system_;
    }
    [[nodiscard]] Kind kind() const
    {
        return kind_;
    }
    [[nodiscard]] unsigned events() const
    {
        return events_;
    }
    [[nodiscard]] virtual za::SizeT bytes()   = 0;
    virtual void                    release() = 0;

    [[nodiscard]] static Registration* first();
    [[nodiscard]] Registration*        next() const
    {
        return next_;
    }

private:
    const char*   system_;
    Kind          kind_;
    unsigned      events_;
    Registration* next_;
};

// Visit just the owning aggregate. Containers and user-defined values keep
// their own heldBytes overloads, including those found by ADL.
template <class T>
[[nodiscard]] za::SizeT memberBytes(const T& owner)
{
    za::SizeT result{};
    za::rfl::forEachField(owner, [&](const auto& member) { result += heldBytes(member); });
    return result;
}

namespace detail
{

// Reflect T alone, leaving registration and its linked list untouched.
template <class T>
class Set : public T, public Registration
{
    static_assert(__is_aggregate(T) && za::rfl::numFields<T> > 0);

public:
    Set(const char* system, Kind kind, unsigned events) noexcept : Registration(system, kind, events)
    {
    }

    [[nodiscard]] za::SizeT bytes() override
    {
        return memberBytes(static_cast<const T&>(*this));
    }

    void release() override
    {
        za::rfl::forEachField(static_cast<T&>(*this), [](auto& member) { mem::release(member); });
    }
};

} // namespace detail

// Buffers reused only to spare allocations (their users clear them): released at every map change.
template <class T>
class Scratch final : public detail::Set<T>
{
public:
    explicit Scratch(const char* system) noexcept : detail::Set<T>(system, Kind::Scratch, MapChange)
    {
    }
};

// Results kept for their key: released at the events given (a key that can change otherwise, a setting, is part of the
// key: the cache checks it on use).
template <class T>
class Cache final : public detail::Set<T>
{
public:
    Cache(const char* system, unsigned events) noexcept : detail::Set<T>(system, Kind::Cache, events)
    {
    }
};

// The registered sets that name the event released (VR_OnClearMemory, VR_OnModelSlotsEmptied,
// VR_OnGameDirChanged, the model reloads).
void on(Event event);

// Their bytes: the total of each kind, and the sets that hold the most (vr_memstats, vr_limits).
struct Totals
{
    za::SizeT scratchBytes{0};
    za::SizeT cacheBytes{0};
    int       scratchSets{0};
    int       cacheSets{0};
};
[[nodiscard]] Totals totals();
void                 printLargest(int count); // "  <system> <kind> <KiB>", the largest first

// ---------------------------------------------------------------------------------------------------------------------
// The third kind: state that is not a buffer (what a system keeps about the world it was made in: by entity number, by
// model, a hold, a time on the client's clock), forgotten by its own function at its event. Registered next to the state,
// as the sets are (no list elsewhere to keep in step):
//
//     mem::Reset worldReset{"climb", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &climb::reset}; // vr_climb.cpp
//
// An event's resets run in their phases' order, those of one phase by their systems' names: never in the static
// initialisation's order (unspecified across files). `vr_resets` lists them; CODE_STYLE.md, "Scratch buffers and caches".

// Every reset of the event, in order; a ClientState's: resetSeat's, for that seat alone.
void              resetAll(SharedEvent event);
void              resetSeat(const SeatCtx& ctx);
void              resetConnection(int slot);
[[nodiscard]] int resetCount(ResetEvent event); // (vr_memstats)

// vr_resets' watch on resetAll: each reset printed as it runs ("reset <event> <system> (<phase>)"), and recorded
// (null: an event's start) until taken.
struct ResetCall
{
    ResetEvent   event;
    const Reset* reset; // null: resetAll(event) began
};
void                                traceResets(bool on);
void                                recordResets(bool on);
[[nodiscard]] za::Vector<ResetCall> takeRecordedResets();

void registerDiagCommands(); // vr_resets (vr_mem_diag.cpp)

} // namespace qvr::mem
