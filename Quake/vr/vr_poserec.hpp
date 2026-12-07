// vr_poserec.hpp -- the Pose Data Recorder (Debug > Pose Data Recorder; vr_poserec): a debugging tool, not for players.
// The author, 2026-12-03 (01:01-01:03): "some sort of debug recording system where ... I lay down different poses that
// you asked me to, I could press a button when I'm in the right position and collect some data ... so you can improve
// your algorithm" (lying down and crouching; the detection itself is not changed by it).
//
// It loads the calibration room (a plain room; VR Calibration kept from starting there) and asks for the poses in turn
// (standing, squats, kneeling, sitting, on all fours, belly down, belly up, propped up, on each side, bent over: the
// table in vr_poserec.cpp). In position, the player presses a trigger (either hand); 3 seconds of the head and both
// controllers (raw tracking: the play space's metres and turns, with the runtime's floor) are recorded, with the game's
// own reading of them (the head's height over the floor, the crouch, the learnt standing height). B/Y skips a pose,
// the menu button stops (what is recorded is saved). Every session goes to quakevr/poserec/<date>_<time>.txt (the
// format: its header lines), with the floor offset, the heights, the world scale and the body calibration's
// measurements.
//
// The flow (Flow: the poses asked in turn, a press, a capture) is its own, apart from the room and the file: VR
// Calibration can later run a list of its poses as an optional further calibration at its end (archive: archive/ROUND26.md,
// "floorcal").

#pragma once

#include "vr_posing.hpp"

namespace qvr::poserec
{

void init(); // the commands: vr_poserec, vr_poserec_test
// Once a frame (vr_main.cpp, before VR Calibration's): the prompts, the captures.
void               frame();
[[nodiscard]] bool active();
// A controller button while it runs: taken (true) or the game's (false). vr_input.cpp's buttonChanged.
bool button(int hand, posing::Button b, bool down);

} // namespace qvr::poserec
