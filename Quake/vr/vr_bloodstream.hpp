// vr_bloodstream.hpp -- blood streaming out of bullet holes (vr_gore_streams; archive/ROUND22.md, "More gore"): a thin,
// continuous stream of blood pouring from where a shot or a nail struck a monster or a corpse, pulsing with a
// heartbeat, weakening over a few seconds, painting the floor (a pool spreading where it lands, moving on as the body
// moves) and running down a wall it falls on.
//
// The stream is a chain of points emitted from the wound about 45 times a second, each then falling on its own
// (gravity, the body's motion at the moment it left), drawn as soft ribbon segments between neighbours (vr_lines' scene
// lines): a velocity-stretched particle chain, so it reads as one unbroken stream that arcs off the body and trails
// behind it as the body moves. The segments thin as the blood speeds up falling (a real stream's continuity), and with
// the flow. The wound is the point the hit's line struck on the model's triangle (as the wounds and the dents place
// it), its corners posed as drawn each frame and pushed in as its dents push them (dents::pushAt): it sits on the
// dented surface, follows the animation, and a ragdoll's bodies (vr_ragdoll.cpp) once the monster falls. Its thickness
// swells and thins as it pours (vr_gore_streams_thickness_*). Where it lands is one short arc traced through the world,
// and the things in it (the local server's monsters, props, doors), a dozen times a second (not each point): the points
// live until then, and the landing is painted with the decals (vr_decals.cpp: the gore's pools, drops and runs, so the
// permanent layer bakes them too; not on things). Small drops spurt from the wound in a cone (vr_gore_streams_spurt*)
// and splash away where it lands (vr_gore_streams_splash*): pooled particles (vr_particles.cpp's bloodDroplet).
//
// Capped per body (vr_gore_streams_per_body) and in all (vr_gore_streams_max); a new one past a cap takes the place of
// the weakest. Fixed storage: no allocations while they run.

#pragma once

#include "vr_playergore.hpp"

#include <glm/vec3.hpp>

namespace qvr
{
class WorldStep;
namespace testkit
{
struct Tally;
}
} // namespace qvr

namespace qvr::bloodstream
{

// A wound arrived (QVR_SVC_WOUND, vr_wounds.cpp): entity `ent` struck at `at` (the world) going `dir`, by `kind`
// (QVR_WOUND_*), `amount` its damage. Shots and nails may start a stream (vr_gore_streams_chance), and so may your
// melee (`melee`, from a melee wound's extra byte: vr_gore_streams_melee_blade, _melee_blunt, _thrown_blade); handled
// next frame.
enum Melee : int
{
    MeleeNone   = 0, // not yours (a monster's claw, a decapitation's cuts) or not a weapon's (a bash, a headbutt)
    MeleeBlade  = 1, // a blade in your hand: the axe, the sword, the chainsaw
    MeleeBlunt  = 2, // a blunt blow in your hand: the crowbar, a punch, a pommel, a gun, a thing in the fist
    MeleeThrown = 3  // a blade you threw
};
void onWound(int ent, const glm::vec3& at, const glm::vec3& dir, int kind, int amount, int melee);

// A blade is in entity `ent`'s wound at `at`, going `dir` (QVR_SVC_BLADEWOUND, QC VR_AxeStick_WoundRun): its stream, bound
// to the body as any, runs on at `strength` / 100 and doesn't weaken or end while these words keep coming (bladeWordLasts:
// only for a word that never comes), past the caps' taking. It stops at stopBladeWound, or forget(blade): its removal.
void onBladeWound(int blade, int ent, const glm::vec3& at, const glm::vec3& dir, int strength);
void stopBladeWound(int blade);
void testBladeTransitions(testkit::Tally& tally);

// A point bound to a body as drawn (vr_drips.cpp's wounded): the vertex of entity `ent`'s model as drawn now (animated,
// an armed humanoid's mesh, or its ragdoll: `kind`) nearest `at` within `reach`; false if none. anchorNow: where it is
// drawn now; false if `ent` is gone or now drawn another way (bind it again then).
[[nodiscard]] bool anchorPoint(int ent, const glm::vec3& at, float reach, int& vertex, int& kind);
[[nodiscard]] bool anchorNow(int ent, int vertex, int kind, glm::vec3& at);

// Your own stream (vr_player_gore_streams; vr_playergore.cpp): from `spot` on your drawn body, its surface facing `normal`,
// the blow going `way`, `amount` its damage; vr_player_gore_stream_time of an enemy's time, vr_player_gore_stream_max at
// once. False if none started (the streams off, the spot not drawn). ownStreams: yours pouring now.
[[nodiscard]] bool startOwn(const playergore::Spot& spot, const glm::vec3& normal, const glm::vec3& way, int amount);
[[nodiscard]] int  ownStreams();
// Another player's (mpopen): a Spot with its `ent` set starts his on his copy (playergore::onWound's), his own cap of
// vr_player_gore_stream_max; its pour's sound is this client's, so every client hears it. otherStreams: theirs pouring now.
[[nodiscard]] int otherStreams();

// How long the stream of the wound `blade` is in has been pouring, s; 0: none (the test's).
[[nodiscard]] float bladeWoundAge(int blade);

// Flying gib continuous blood-waterfall ribbon trail (called from VR_GibTrail while moving fast): trails a
// gravity-arcing blood stream behind the gib and stains world geometry along its flight path.
void gibTrailRibbon(int ent, const glm::vec3& pos, const glm::vec3& vel);

// A drawn frame, after the view's entities and the ragdolls are posed (vr_view.cpp): the streams moved and painted;
// then drawn into each seat's scene.
void step(const WorldStep& now);
void draw();

// All gone (a new map).
void clear();

// How many are running, and their points (vr_decal_count).
void count();

// Entity `ent`'s streams stop pouring (what is falling lands; `drop`: gone at once) and its pending wounds are dropped
// (its removal, vr_dummy_gore_reset).
void forget(int ent, bool drop = false);

// vr_gore_streams_info: each stream pouring: its body, where it is bound, the dent's depth there, how far its start is
// from the dented surface, and how far the vertex nearest the hit (the binding before) is drawn from it.
void info_f();

// vr_gore_stream_test [n]: `n` streams (1) on the monster or corpse nearest the middle of the view, from its chest
// facing you, as if shot there.
void test_f();

} // namespace qvr::bloodstream
