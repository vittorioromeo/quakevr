// vr_amb_flies.hpp -- flies round corpses and gibs (ambwebs; his request 2026-12-05: "a small swarm buzzing round corpses
// and gibs after a delay (a few seconds), tiny dark specks with a faint buzz sound ..., scatter when something moves
// near/hits the body, settle again, gone when the corpse is gibbed/removed. Cap swarms and flies near the view";
// docs/vr-port/archive/ROUND26.md, "ambwebs").
//
// - Client-side, from what this client sees: a body is a monster's or a player's model (or a gib, a head) that has lain
//   still (its place and its frame unchanged: dead) for vr_amb_flies_delay seconds; its swarm comes a fly at a time. It
//   is gone when the body is gone, moved far or turned into another model (gibbed: a head is a new body).
// - Each fly's path is a function of its swarm's seed and the time (no simulation): loops round the body, darts, now
//   and then a landing on it. Something moving near the body (you, your hands, a monster, a shot) or the body hit
//   scatters them wide and up; they settle again over vr_amb_flies_settle. Never nearer your eyes than vr_amb_flies_near.
// - The nearest swarms drawn (Low 4, Medium 8, High 16, times vr_amb_flies_swarms) as specks (vr_amb_webs.cpp's program
//   and atlas, one draw); the two nearest buzz (quakevr/sound/vr/amb/flies.wav, synthesised: make_amb_sounds.py).
#pragma once

namespace qvr::ambflies
{

void init();    // commands (once at client init)
void prepare(); // the buzz loaded (VR_NewMap prewarm)
// Each view (vr_amb_webs.cpp drawTranslucent): the swarms updated once a frame, the flies drawn.
void draw();
// Nothing to draw (Off, or no swarm): the atlas may go.
[[nodiscard]] bool idle();
void               testFrame(); // vr_amb_flies_test's steps, once a host frame
// Debug > Ambient > Flies: its status lines (0 swarms and flies, 1 cost).
[[nodiscard]] const char* pageLine(int line);

} // namespace qvr::ambflies
