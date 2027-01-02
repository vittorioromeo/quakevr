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
// When each seat last stepped, and when the world and the sky last did (every local seat's says the same: worldStep).
struct Clock
{
    Stepped own, world, sky;
};
seat::PerSeat<Clock, seat::Lifetime::Managed, seat::Replication::Local> clocks;
} // namespace

FramePass::FramePass(const SeatCtx& ctx) :
    seat_(ctx, clocks.get(ctx).own.timeHere()),
    world_(ctx.client().time, clocks.get(ctx).world.timeHere()),
    sky_(ctx.client().time, clocks.get(ctx).sky.timeHere()),
    seatFirst_(clocks.get(ctx).own.frame != host_framecount)
{
    if (seatFirst_)
    {
        clocks.get(ctx).own.mark(ctx.client().time);
    }
}

// The frame's one step `which` of what the seats share: this pass's (every local seat's clock says so), or taken already.
static bool takeShared(const SeatCtx& ctx, Stepped Clock::* which, const double now)
{
    if ((clocks.get(ctx).*which).frame == host_framecount)
    {
        return false;
    }
    (clocks.get(ctx).*which).mark(now);
    forEachLocalSeat([&](const SeatCtx& other) { (clocks.get(other).*which).mark(now); });
    return true;
}

const WorldStep* FramePass::worldStep()
{
    worldTaken_ = worldTaken_ || (seatFirst_ && takeShared(seat_.ctx(), &Clock::world, world_.now()));
    return worldTaken_ ? &world_ : nullptr;
}

const WorldStep* FramePass::skyStep()
{
    skyTaken_ = skyTaken_ || (seatFirst_ && takeShared(seat_.ctx(), &Clock::sky, sky_.now()));
    return skyTaken_ ? &sky_ : nullptr;
}

int lastStepFrame(const int i)
{
    int frame = -1;
    withLocalSeat(i, [&frame](const SeatCtx& ctx) { frame = clocks.get(ctx).own.frame; });
    return frame;
}
} // namespace qvr::seat
