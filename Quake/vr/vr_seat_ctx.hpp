// View capability. Player sampling never switches the active client or allocates a seat.
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "SeatCtx is client-only"
#endif
#pragma once
#include "vr_seat.hpp"
#include <glm/vec3.hpp>
#include "client.h"

namespace qvr
{
namespace seat
{
struct Dispatch;
template <class Fn>
void withLocalSeat(int index, Fn&& fn);
} // namespace seat

class SeatCtx final
{
    seat::Seat&         seat_;
    const clientseat_t& net_;
    glm::vec3           eye_;

    [[nodiscard]] static const clientseat_t* sample(const seat::Seat& owner, const refdef_t* activeView, glm::vec3& eye);
    friend struct seat::Dispatch;
    template <class Fn>
    friend void seat::withLocalSeat(int, Fn&&);
    SeatCtx(seat::Seat& owner, const clientseat_t& net, const glm::vec3& eye) : seat_(owner), net_(net), eye_(eye)
    {
    }

public:
    SeatCtx(const SeatCtx&)                                   = delete;
    SeatCtx&                        operator=(const SeatCtx&) = delete;
    [[nodiscard]] const seat::Seat& seat() const
    {
        return seat_;
    }
    [[nodiscard]] seat::Seat& mutableSeat() const
    {
        return seat_;
    }
    [[nodiscard]] int index() const
    {
        return seat_.index;
    }
    [[nodiscard]] const client_state_t& client() const
    {
        return net_.cstate;
    }
    [[nodiscard]] int viewEntity() const
    {
        return client().viewentity;
    }
    [[nodiscard]] const entity_t* entities() const
    {
        return net_.entities;
    }
    [[nodiscard]] const clentlists_t& entityLists() const // its entities by kind (vr_entlists.hpp)
    {
        return *CL_EntListsOf(&net_);
    }
    [[nodiscard]] int visibleCount() const
    {
        return net_.numvisedicts;
    }
    [[nodiscard]] const entity_t* visible(int i) const
    {
        return i >= 0 && i < visibleCount() ? net_.visedicts[i] : nullptr;
    }
    [[nodiscard]] const entity_t* statics() const
    {
        return net_.static_entities;
    }
    [[nodiscard]] const dlight_t* lights() const
    {
        return net_.dlights;
    }
    [[nodiscard]] const glm::vec3& eye() const
    {
        return eye_;
    }
    [[nodiscard]] bool hasWorld() const
    {
        return net_.cstatic.state == ca_connected && client().worldmodel;
    }
    [[nodiscard]] bool signedOn() const // in the level: its signon done (the world loaded in and the player spawned)
    {
        return hasWorld() && net_.cstatic.signon == SIGNONS;
    }
    [[nodiscard]] bool connected() const
    {
        return net_.cstatic.state == ca_connected && net_.cstatic.netcon;
    }
    [[nodiscard]] bool receivingLiveUpdates() const
    {
        return net_.cstatic.state == ca_connected && !net_.cstatic.demoplayback;
    }
    // The game paused (by its host, for all), or a demo played and held.
    [[nodiscard]] bool paused() const
    {
        return net_.cstatic.demoplayback ? net_.cstatic.demospeed == 0.f : client().paused != 0;
    }
    [[nodiscard]] bool isRemoteClient() const;
};

namespace seat
{
template <class T, Replication policy>
T& PerSeat<T, Lifetime::Managed, policy>::get(const SeatCtx& ctx)
{
    return entries_[checked(ctx.index())].value;
}
template <class T, Replication policy>
const T& PerSeat<T, Lifetime::Managed, policy>::get(const SeatCtx& ctx) const
{
    return entries_[checked(ctx.index())].value;
}
template <class T, Replication policy>
void PerSeat<T, Lifetime::Client, policy>::clear(const SeatCtx& ctx)
{
    mem::reconstruct(storage_.entries_[storage_.checked(ctx.index())]);
}

// Only the active view's refdef lives outside the seat. A secondary view becomes usable
// after its first render pass. Neither operation switches views or samples player input.
[[nodiscard]] inline const refdef_t* activeViewOf(const Seat& owner)
{
    return &owner == &current() ? &r_refdef : nullptr;
}
template <class Fn>
void forEachRenderView(Fn&& fn)
{
    const Seat& active = current();
    fn(active.index, *activeViewOf(active));
    for (int i = 0; i < maxSeats; ++i)
    {
        if (i == active.index || !plays(i))
            continue;
        const Seat& other = at(i);
        if (other.refdefSet)
            fn(i, other.refdef);
    }
}

// A targeted event must never fall back to another seat. No network allocation or view switch.
template <class Fn>
void withLocalSeat(int i, Fn&& fn)
{
    if (i < 0 || i >= maxSeats || !plays(i))
        return;
    auto&     owner = at(i);
    glm::vec3 eye;
    if (const auto* net = SeatCtx::sample(owner, activeViewOf(owner), eye))
        fn(SeatCtx{owner, *net, eye});
}

// Includes the current seat. Use the supplied context because the active view can differ.
template <class Fn>
void forEachLocalSeat(Fn&& fn)
{
    for (int i = 0; i < maxSeats; ++i)
        withLocalSeat(i, fn);
}
} // namespace seat
} // namespace qvr
