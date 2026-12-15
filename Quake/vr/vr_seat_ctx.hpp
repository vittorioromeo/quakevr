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
void forEachLocalSeat(Fn&& fn);
} // namespace seat

class SeatCtx final
{
    seat::Seat&         seat_;
    const clientseat_t& net_;
    glm::vec3           eye_;

    friend struct seat::Dispatch;
    template <class Fn>
    friend void seat::forEachLocalSeat(Fn&&);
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
    [[nodiscard]] int visibleCount() const
    {
        return net_.numvisedicts;
    }
    [[nodiscard]] const entity_t* visible(int i) const
    {
        return net_.visedicts[i];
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
    [[nodiscard]] bool connected() const
    {
        return net_.cstatic.state == ca_connected && net_.cstatic.netcon;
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

// Includes the current seat. Skip disconnected, loading and uninitialised slots.
// Never use ambient client globals in fn: its seat may differ from the current one.
template <class Fn>
void forEachLocalSeat(Fn&& fn)
{
    for (int i = 0; i < maxSeats; ++i)
    {
        const auto* net = plays(i) ? netIfMade(i) : nullptr;
        if (!net || net->cstatic.signon != SIGNONS || !net->cstate.worldmodel || !net->entities ||
            net->cstate.viewentity <= 0 || net->cstate.viewentity >= net->cstate.num_entities)
            continue;
        auto&      owner  = at(i);
        const bool active = &owner == &current();
        // Before the first view switch a split seat can still see the previous
        // player's r_refdef. Use this player's own eye estimate on either side.
        if (!owner.refdefSet && (!active || inPlay() > 1))
        {
            const auto& org = net->entities[net->cstate.viewentity].origin;
            fn(SeatCtx{owner, *net, {org[0], org[1], org[2] + net->cstate.viewheight}});
            continue;
        }
        const auto& eye = (active ? r_refdef : owner.refdef).vieworg;
        fn(SeatCtx{owner, *net, {eye[0], eye[1], eye[2]}});
    }
}
} // namespace seat
} // namespace qvr
