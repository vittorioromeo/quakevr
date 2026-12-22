// vr_floorcal.hpp -- Floor Calibration (Options > Height and Hand Calibration > Calibrate Floor; VR Calibration's first
// step): the real floor found by touching it with a held controller, vr_floor_offset set so that it is Quake's floor.
//
// The author, 2026-12-03 (vrtesthall 00:59-01:03, and his follow-up): "my feet and my hands are not precisely touching
// the real life floor ... maybe the most accurate one would be to actually keep holding the controller and putting the
// tip of the controller on the floor and then pressing the trigger".
//
// How: hold a trigger (either hand), touch the floor with that controller in any way (its tip, its ring, its flat
// side), rub or tap it about for a moment, let go. While the trigger is held, every frame the controller's lowest point
// is taken (the tracked grip pose and the controller's shape for its interaction profile: Touch, Touch Plus, Touch Pro,
// Index, the Vive wand, WMR, Pico...; an unknown one: a 3 cm ball near its tip, said to be approximate). The floor is a
// robust minimum of the take: the lowest 5% dropped as tracking spikes, then the samples within 1 cm of the lowest left
// that were near still up and down (under 10 cm/s), at least 0.2 s of them (a fast swing through the floor counts
// for nothing); the take's floor is their median. One take is enough when they agree within 5 mm, else another, and the
// median of up to three.
//
// Then a grid shows on Quake's floor, which is where the real floor is now: touching the floor with a hand checks it
// (the panel shows each controller's height over it). A/X and B/Y move the floor 0.5 cm (hands lower, hands higher),
// the trigger keeps it, the grip measures again; the menu button (or B/Y before a take) leaves the floor as it was.
// In VR Calibration it is the first step, and it can't be skipped (his words 2026-12-03: "If it's going to be easy and
// takes just a few seconds, there's no point in making it skippable"): B/Y does nothing there, the menu pauses it.
//
// vr_floor_offset = Quake's floor (the standing box's bottom, 24 units under its origin) less the real floor's height
// in the play space, in units (vr_hands.cpp placeTracked: the play space's floor is vr_floor_offset over the origin).

#pragma once

#include "vr_posing.hpp"

namespace qvr::floorcal
{

void init(); // the commands: vr_floorcal, vr_floorcal_test

// Once a frame (vr_main.cpp, before VR Calibration's frame): the samples, the panel's text, the grid.
void frame();

// Starts it (closes the menu): `returnPage` reopened when it ends (-1: none); `inSetup`: VR Calibration's step (the
// panel says Skip rather than Cancel). False if it can't start (no headset, no game).
bool start(int returnPage, bool inSetup);
// Ends it, the floor as it was (VR Calibration's skip).
void               skip();
[[nodiscard]] bool active();

enum class Outcome
{
    None,
    Measured,  // the new floor kept
    Skipped,   // B/Y before measuring, or skip()
    Cancelled, // the menu opened, the map changed...: the floor as it was
};
// How the last run ended.
[[nodiscard]] Outcome lastOutcome();

// A controller button while it runs: taken (true) or the game's (false). vr_input.cpp's buttonChanged.
bool button(int hand, posing::Button b, bool down);

} // namespace qvr::floorcal
