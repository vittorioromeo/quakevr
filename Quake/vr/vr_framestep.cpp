// vr_framestep.cpp -- see vr_framestep.hpp.

#include "vr_framestep.hpp"

#include "client.h"
#include "host.h"
#include "vr_main.hpp"

namespace qvr::seat
{
namespace
{
struct Stepped
{
    int    frame{-1};      // host_framecount
    int    generation{-1}; // worldGeneration(): another map's step was long ago (its clock starts again)
    double time{-1.0};     // cl.time

    [[nodiscard]] double timeHere() const
    {
        return generation == worldGeneration() ? time : -1.0;
    }
    void mark(const double now)
    {
        *this = {host_framecount, worldGeneration(), now};
    }
};
// When each seat last stepped, and when the world last did (every local seat's says the same: worldStep).
struct Clock
{
    Stepped own, world;
};
seat::PerSeat<Clock, seat::Lifetime::Managed, seat::Replication::Local> clocks;
} // namespace

FramePass::FramePass(const SeatCtx& ctx) :
    seat_(ctx, clocks.get(ctx).own.timeHere()),
    world_(ctx.client().time, clocks.get(ctx).world.timeHere()),
    seatFirst_(clocks.get(ctx).own.frame != host_framecount)
{
    if (seatFirst_)
    {
        clocks.get(ctx).own.mark(ctx.client().time);
    }
}

const WorldStep* FramePass::worldStep()
{
    if (!worldTaken_ && seatFirst_ && clocks.get(seat_.ctx()).world.frame != host_framecount)
    {
        clocks.get(seat_.ctx()).world.mark(world_.now());
        forEachLocalSeat([this](const SeatCtx& other) { clocks.get(other).world.mark(world_.now()); });
        worldTaken_ = true;
    }
    return worldTaken_ ? &world_ : nullptr;
}

int lastStepFrame(const int i)
{
    int frame = -1;
    withLocalSeat(i, [&frame](const SeatCtx& ctx) { frame = clocks.get(ctx).own.frame; });
    return frame;
}
} // namespace qvr::seat
