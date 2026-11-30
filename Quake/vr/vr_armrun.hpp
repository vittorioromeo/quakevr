// vr_armrun.hpp -- the arm-swing sprint (vr_armrun; his ask, 2026-11-30: ROUND26.md "armrun").
//
// With vr_armrun on, in a headset, the moving stick's top speed is a middle one between the walk and the run
// (vr_armrun_base), and swinging the arms as in running eases it up to a sprint (vr_armrun_sprint) while the swinging
// goes on, back down when it stops (vr_armrun_rampup, vr_armrun_rampdown). The swinging is told from the controllers'
// velocities against the head's, along the head's level forward: each hand's pumps (a half swing, forward or back,
// between two turns) must be fast (vr_armrun_minspeed), long (vr_armrun_minamp), at a running pace
// (vr_armrun_minhz..maxhz), mostly forward and back (vr_armrun_axis), and the hands in turn (their velocities'
// correlation at most -vr_armrun_alt); vr_armrun_swings such pumps of both hands, none more than vr_armrun_grace apart.
// Aiming (one hand, or two together), a slash, a reload or a climb never count: while a hand climbs, reloads, fires,
// grabs or holds a foe, or two hands aim one gun, or you swim, nothing is detected and the speed eases back.

#pragma once

namespace qvr::armrun
{

void init(); // registers vr_armrun_report, vr_armrun_test

// Whether the arm-swing sprint sets the moving stick's speed now (vr_armrun, in a headset, not flatscreen play).
[[nodiscard]] bool on();

// Once a move (VR_AdjustMove), whether or not the stick moves: the detector stepped on this frame's hands (`live`
// false: a menu over the game; it eases back).
void step(bool live);

// The stick's top speed now, between `walk` and `run` (the full push's walking and running speeds): the base speed
// eased up to the sprint by the swinging.
[[nodiscard]] float topSpeed(float walk, float run);

// The speed the stick asked with it this move (the test's and the readout's).
void noteSpeed(float speed);

// Each frame: the readout (vr_debug_armrun) floated ahead of the eyes, and vr_armrun_test's steps.
void frame();

} // namespace qvr::armrun
