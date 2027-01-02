// vr_framestep.hpp -- whose turn it is in a drawn frame, and how often (docs/vr-port/ARCHITECTURE_GUARDS.md 3.2).
//
// Two kinds of things move on in a drawn frame: what all the local players share, once (it takes a WorldStep), and what
// each of them has of their own, once for each (it takes a SeatStep). What is only drawn takes neither. No system can
// make a step, copy it or keep it: the set-up of a player's view (VR_SetupViewEntities), which every drawn seat goes
// through, on a flat screen, in splitscreen's tiles and in a headset, makes the FramePass that gives them. So a system
// never tests the frame's number itself, and what is each player's can't be called for the first one alone.
//
//     void rubble::step(const WorldStep&);             if (const WorldStep* world = pass.worldStep())
//     void rubble::draw();                                 rubble::step(*world);
//                                                      rubble::draw(); // into every seat's scene
#pragma once
#include "vr_seat_ctx.hpp"

#include "Zancle/Math/Clamp.hpp"

extern "C" void VR_SetupViewEntities(void);

namespace qvr
{
namespace seat
{
class FramePass;
}

// The game time a step covers.
class StepTime
{
    double now_, length_;

protected:
    StepTime(const double now, const double last) : now_(now), length_(last < 0.0 ? 0.0 : now - last)
    {
    }
    ~StepTime() = default;

public:
    StepTime(const StepTime&)            = delete;
    StepTime& operator=(const StepTime&) = delete;

    [[nodiscard]] double now() const // the client's clock (cl.time)
    {
        return now_;
    }
    // Seconds since the last step of its kind, `most` at most: 0 while paused, in a map's first and when the clock went back.
    [[nodiscard]] float seconds(const double most) const
    {
        return static_cast<float>(za::clamp(length_, 0.0, most));
    }
};

// What the local players share moves on. It has no eye and no player on purpose: what matters to someone is asked of
// every local player (seat::forEachLocalSeat), never of the first.
class WorldStep final : public StepTime
{
    friend class seat::FramePass;

    WorldStep(const double now, const double last) : StepTime(now, last)
    {
    }
};

// What one local player has of their own moves on: every drawn seat's pass has one.
class SeatStep final : public StepTime
{
    friend class seat::FramePass;
    const SeatCtx& ctx_;

    SeatStep(const SeatCtx& ctx, const double last) : StepTime(ctx.client().time, last), ctx_(ctx)
    {
    }

public:
    [[nodiscard]] const SeatCtx& ctx() const
    {
        return ctx_;
    }
};

namespace seat
{
// One seat's part of a drawn frame.
class FramePass final
{
    friend void ::VR_SetupViewEntities();

    SeatStep  seat_;
    WorldStep world_, sky_;
    bool      seatFirst_, worldTaken_{false}, skyTaken_{false};

    explicit FramePass(const SeatCtx& ctx);

public:
    FramePass(const FramePass&)            = delete;
    FramePass& operator=(const FramePass&) = delete;

    // Null when the seat's view is set up again in the same frame (a dialog's redraws): drawn, not moved on again.
    [[nodiscard]] const SeatStep* seatStep() const
    {
        return seatFirst_ ? &seat_ : nullptr;
    }
    // The frame's one world step, for the first pass that asks (then for all of that pass); null in the others'. Ask
    // where the pass is sure to go on: a seat with nothing to draw leaves it to the next.
    [[nodiscard]] const WorldStep* worldStep();
    // The same for what moves on even when the first seat has nothing to draw (an intermission's camera: the wind and
    // the rain): the frame's first pass, whatever it goes on to do. It leaves worldStep to the seat that draws.
    [[nodiscard]] const WorldStep* skyStep();
};

// host_framecount of seat `i`'s last step (-1: none yet).
[[nodiscard]] int lastStepFrame(int i);
} // namespace seat
} // namespace qvr
