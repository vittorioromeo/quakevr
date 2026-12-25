#pragma once

// vr_gatepictures.hpp -- vr_gate_pictures: the hub gate's pictures of every installed campaign made anew, from a game
// in progress (any map, the hub, the main menu). The maps are loaded by a second copy of the game, hidden and muted,
// started with the switches Setup starts its own with (-prepare <file> -preparepictures only: vr_prepare_pictures.hpp):
// the same code, so the same pictures; and the game in play is never left, saved or changed. It writes no config, no
// save and no record. Below normal priority; ended with the game.
//
//   vr_gate_pictures               every installed campaign's, also those already there
//   vr_gate_pictures missing       only those not there, or of a map that looks different now (Setup's way)
//   vr_gate_pictures <campaign>    one (its folder: id1, hipnotic, rogue, dopa, mg1, mg3, ad, dwell, quoth; arena:
//   Arena Mode) vr_gate_pictures cancel        stopped: the pictures made so far stay
//
// A copy that is stuck (nothing written and next to no processor time used for some seconds, or nothing written for two
// minutes) is stopped and started again, once, by itself; then it is stopped and the console and the menu say where it
// stood (its own start-up log's last step). One that ended early says so. (His note of 2026-12-24: a first copy stood
// still for 25 s at its start, the menu saying "starting" all along.)
//
// Each picture made is shown by the gate at once. Refused in multiplayer; none under OpenGL ES (the shimmer stays).

namespace qvr::gatepictures
{

void init();     // the command
void frame();    // each host frame's end: the copy's progress read
void shutdown(); // the copy stopped

// The menu's line: what it does now, or what the last one did.
[[nodiscard]] const char* statusLine();

// The menu's button: what it says now, and a number that changes when that does (the page is built again).
[[nodiscard]] const char* buttonLabel();
[[nodiscard]] int         buttonState();

} // namespace qvr::gatepictures
