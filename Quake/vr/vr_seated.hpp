#include "vr_seated_limits.hpp"
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Client-only header"
#endif
// vr_seated.hpp -- seated play (docs/vr-port/SEATED.md). With Position: Seated (vr_bodycal_seated, VR Calibration's
// first row) the game stands you up: the head, the hands and the tracked body are raised by your standing eye height
// (vr_height_calibration) less your seated one (vr_seated_height), so your eyes are a standing player's, the body
// stands on the floor with its legs planted and walking (body tracking's legs left out: bodytrack.cpp), a jump in the
// room doesn't jump (it can't be made sitting; the head rising as you sit up would), the holsters and pouches take
// their seated layout (vr_*_seated_*: body.cpp, view.cpp), and a hand reaching low goes further down so that the floor
// is in reach from the chair (vr_seated_reach). vr_crouch_toggle crouches (vr_seated_crouch_depth); ducking in the
// chair still crouches as far as the head goes down. Standing, vr_crouch_toggle lowers the head and hands by the same
// depth (lift() negative) until toggled back or you crouch for real (vr_crouch_toggle_cancel); vr_crouch_button gives
// it a button (the turning stick pulled down by default, crouchtut).

#pragma once

namespace qvr
{
struct TrackingState;
class SeatCtx;
} // namespace qvr

namespace qvr::seated
{

// Seated play is on (vr_bodycal_seated); never in flatscreen play, which always stands (the setting stays the headset's).
[[nodiscard]] bool active();

// Your eyes' height sitting, metres: vr_seated_height, or 0.74 of the standing height while it isn't measured.
[[nodiscard]] float eyeHeight();

// A seated eye height this share of the standing one (vr_height_calibration) or over is not one (measured standing):
// vr_seated_height_now refuses it; config version 219 cleared a saved one.


// Metres the tracking is raised in the game now: the standing eye height less the seated one (vr_seated_stand), less
// vr_seated_crouch_depth as far as the crouch toggle has eased in; 0 standing.
[[nodiscard]] float lift();

// Once a frame, before the tracking is placed (hands.cpp): the crouch toggle eased; `in` as the game places it into
// `out`: the head and the hands raised by lift(), a hand low lowered again towards the floor (vr_seated_reach; not
// while a calibration measures you). False (`out` untouched) standing: the tracking as it is.
bool raise(const TrackingState& in, TrackingState& out);

// The floor reach: metres a hand `realY` metres over the room's floor is lowered from the lift (0 over
// vr_seated_reach_start, all of the lift at vr_seated_reach_floor and under).
[[nodiscard]] float handDrop(float realY);

// The crouch toggle (vr_crouch_toggle) is on: the view and the body lowered by vr_seated_crouch_depth, seated or
// standing (crouchtut; never in flat play). The wrist gadget's crouched mark. Let go by a death (once alive again), a
// disconnect or a new game; kept into the next level.
[[nodiscard]] bool toggled();

// Same physical duck that takes over from the toggle. Height is in metres above the play-space floor.
[[nodiscard]] bool realCrouch(float height);

// A stick press chosen for the crouch toggle (vr_crouch_button 2, 3): `now` is the press (true) or its release. True: the
// press (and its release) is taken here, its bound key never sent (not when bullet time is on the same stick: it takes it).
[[nodiscard]] bool stickPress(int hand, bool now);

// The turning stick (vr_crouch_button 1, vr_input.cpp): pulled straight down (the slide's gesture, slide::stickDown) it
// toggles the crouch, unless `slides` (running fast enough for vr_slide's slide: that wins). `allowed`: on foot, out of
// the water, nothing aiming the stick. True while held: its down does nothing else (no +movedown).
[[nodiscard]] bool stickDown(float x, float y, bool allowed, bool slides);

// vr_crouch_toggle_test (Debug > Tests; a headset, the mock's): one frame of it (vr_input.cpp, after the sticks).
void testFrame(const SeatCtx& ctx);

// CL_Disconnect (seat 0, the headset's): standing at the next game, a running vr_crouch_toggle_test ended. Not while
// `loadingSave`: a save loaded while alive keeps the toggle as it is.
void disconnected();
void loadingSave(bool on);

// The chosen crouch stick is also the one that starts bullet time (vr_bullettime_trigger): both happen on a press.
[[nodiscard]] bool crouchButtonConflict();

void registerCommands(); // vr_seated_status, vr_crouch_toggle, vr_seated_height_now

} // namespace qvr::seated
