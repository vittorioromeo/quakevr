// vr_armrun.hpp -- the arm-swing sprint (vr_armrun; his ask, 2026-11-30: archive/ROUND26.md "armrun").
//
// With vr_armrun on, in a headset, the moving stick's top speed is a middle one between the walk and the run
// (vr_armrun_base), and swinging the arms as in running eases it up to a sprint (vr_armrun_sprint) while the swinging
// goes on, back down when it stops (vr_armrun_rampup, vr_armrun_rampdown). The swinging is told from the controllers'
// velocities against the head's, in the body's forward-up plane: each pump (a half swing of both hands in turn along
// the swing's line) must be fast (vr_armrun_minspeed), long (vr_armrun_minamp), at a running pace
// (vr_armrun_minhz..maxhz), along a line (vr_armrun_axis) and in turn (vr_armrun_alt); vr_armrun_swings such pumps,
// none more than vr_armrun_grace apart. vr_armrun_leniency scales all those thresholds at once (the basic setting).
// Aiming (one hand, or two together), a slash, a reload or a climb never count: while a hand climbs, reloads or holds
// a foe, or two hands aim one gun, or you swim, nothing is detected and the speed eases back. A held prop or melee
// weapon never pauses it (its hand swings as any other). Firing a gun stops it only with vr_armrun_firestop (a real
// shot: fired, not the trigger held).

#pragma once

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include "Zancle/Math/MinMax.hpp"

struct edict_s; // (the game's edict, global: declared here so the elaborated types below name it, not one of their own in this namespace)

namespace qvr::armrun
{

// Head-relative velocities in m/s. Dot product and length are invariant under
// the yaw rotation between the detector and the authoritative move.
[[nodiscard]] inline bool mirrored(const glm::vec3& off, const glm::vec3& main)
{
    constexpr float share  = 0.5f;  // slower hand relative to the faster
    constexpr float cosine = -0.5f; // at least 120 degrees apart
    constexpr float least  = 0.3f;
    const float     a      = glm::length(off);
    const float     b      = glm::length(main);
    const float     fast   = za::max(a, b);
    return fast >= least && za::min(a, b) >= share * fast && glm::dot(off, main) <= cosine * a * b;
}

void init(); // registers vr_armrun_report, vr_armrun_test

// Whether the arm-swing sprint sets the moving stick's speed now (vr_armrun, in a headset, not flatscreen play).
[[nodiscard]] bool on();

// Once a move (VR_AdjustMove), whether or not the stick moves: the detector stepped on this frame's hands (`live`
// false: a menu over the game; it eases back).
void step(bool live);

// The local player's gun in `hand` fired (a shot, or a stream weapon's flame: QVR_SVC_FIRED, vr_weaponfx.cpp
// parseFired): with vr_armrun_firestop, the sprint stops for a moment (firingHold).
void fired(int hand);

// The stick's top speed now, between `walk` and `run` (the full push's walking and running speeds): the base speed
// eased up to the sprint by the swinging.
[[nodiscard]] float topSpeed(float walk, float run);

// The speed the stick asked with it this move (the test's and the readout's).
void noteSpeed(float speed);

// Each frame: the readout (vr_debug_armrun) floated ahead of the eyes, and vr_armrun_test's steps.
void frame();

// pouchspeed (his note vrtesthall_2026-12-04: "When I'm performing the arm swing sprint motions with my hands and arms,
// it triggers the swoosh sound ... Only if I'm actually doing a punch or a slap"): whether `player` (the game's edict)
// is this headset player swinging his arms in turn as in running now, the stick moving him with the sprint on --
// a good pump within the chain's gap, or the hands' motion alternating past the sprint's threshold -- so the melee's
// whoosh and swish keep quiet (vr_melee_bash.cpp). A punch (one hand: alternation 0.5) or a swing standing still is
// never this. Local and remote players use the same accepted movement sample. (sprintsnd: also the hands mirroring each
// other this move, armsInTurn's test: the very first swing, before a pump is judged.)
[[nodiscard]] bool runningArms(const struct edict_s* player);
// sprintsnd (his note 2026-12-04: "if I'm swinging my arms to punch, even if I was running a split second ago, then it
// should play the punching and slapping sound"): runningArms, and the two hands moving in turn this very move (the
// slower at least half the faster's speed, the two well apart: the sprint's mirrored pump, not one hand's blow). A
// stroke at attack speed (the whoosh, a soft swish that reached it) is quiet only then; a punch, a slap or a weapon's
// swing while sprinting, or just after, sounds (the other hand still or slow). Below attack speed, runningArms alone
// keeps the soft swish quiet. Hits always sound (VR_Swish_Blow and the hit sounds are never gated).
[[nodiscard]] bool armsInTurn(const struct edict_s* player);
// The melee's swish or whoosh played for `player` (vr_melee_bash.cpp VR_Swish_Play): vr_armrun_test counts the local
// player's.
void noteSwish(const struct edict_s* player);

} // namespace qvr::armrun
