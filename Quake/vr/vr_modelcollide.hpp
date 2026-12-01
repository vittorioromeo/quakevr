// vr_modelcollide.hpp -- held weapons and hands against models (round 21): a weapon held into a monster, a corpse,
// another player or a thing on the ground (a box, a gib, a weapon lying there) is drawn stopped at the model's surface
// -- its triangles as they are drawn this frame, not its box -- as walls already stop it (vr_handpose.cpp).
//
// The test (vr_modelcollide.cpp; on the main thread, no precomputation beyond a model's triangle list): the weapon as
// drawn is rays from the hand to a couple of dozen of its own vertices (spread over it: farthest-point samples of its
// model's pose), and one from 16 units behind the hand (towards the chest) to it: the hand itself in the model. Each
// ray is tested against the triangles of the models near it, posed as the renderer draws them this frame (the lerp
// between their two poses, and their movement's), Moller-Trumbore. A ray that goes into a model's surface (its front)
// makes a plane there: the part of the ray inside, up to where it comes out again (or its end), must go back out of
// that plane. The hand's push is the least move out of all the planes (Gauss-Seidel), tested again from there (at
// most three times: a curved surface). Up to vr_model_collide_max it is all of it; deeper, less and less; none at
// twice as deep (it lets go: a monster walking into you pushes the gun through it rather than away without limit).
// Eased in quickly and out slower.
//
// Drawn only: the hand, the weapon, the fingers and the arm are drawn moved; the game reads the tracked hands and
// muzzles as before (the melee's contacts and kinds, the shots, the aim, the two-handed grips): a blade stopped at a
// monster's surface still hits it as a blade through it did.

#pragma once

#include <glm/vec3.hpp>
#include "vr_hands.hpp"

#include "Zancle/Container/Vector.hpp"


struct entity_s;
struct qmodel_s;

namespace qvr::modelcollide
{

// The view (VR_SetupViewEntities), before the weapons and hands are placed: each hand moved by its push (`s.pos`), so
// that its weapon, its fingers and its arm are drawn out of the models. Once per frame; again in the same frame (a
// redraw), the same push.
void beginView(hands::State& s);

// After they are placed: the push taken back out of what the game reads (the hands, the muzzles and the two-handed
// grips as tracked), and each hand's weapon as it was drawn (`weapon[hand]`, mirrored or not) kept for the next
// frame's test (its model's pose, and where it is in the hand).
void endView(hands::State& s, const entity_s* const weapon[2], const bool mirrored[2]);

// How far `hand`'s weapon and hand are drawn from where they are tracked (world units; zero when nothing stops them):
// what is drawn at the muzzle (a flash, a beam's start) goes there too.
[[nodiscard]] glm::vec3 drawnOffset(int hand);

// The live monster (entity number; 0 none) `hand` went into, its grip's way crossing its surface (not swinging through
// it), and is drawn held out of by the face it went in by however deep (vr_modelcollide.cpp, Through): its grabs take
// hold where it is drawn, drawnOffset() from where it is tracked (vr_foegrab.cpp), not through the body.
[[nodiscard]] int throughBody(int hand);

// The weapon in `hand` as it was drawn last frame, turned with the hand to `rot` (Quake angles): its points (a couple
// of dozen of its model's vertices, spread over it; the farthest apart first) as offsets from the hand in the world,
// into `out`; then those of the prop the hand holds alone (its model's, or its box's corners and faces' middles), as it
// sat in the hand. False without either (none drawn, another model since, a jointed model). For the walls
// (vr_handpose.cpp).
bool weaponShape(int hand, const glm::vec3& rot, za::Vector<glm::vec3>& out);

// The weapon in `hand` (held or carried) as it was drawn last frame: its model's sample points in the world, and the
// hand it was drawn from (`from`). False without one. For vr_gun_wall_depth (vr_handpose.cpp).
bool drawnWeaponPoints(int hand, za::Vector<glm::vec3>& out, glm::vec3& from);

// The triangles of `e` (entity number `num`: its pose is cached by it) as drawn this frame, in the world, three corners
// each (a Quake alias model's; not a jointed one): false (none) otherwise. For the wounds painted on models
// (vr_wounds.cpp): where a hit meets the model's surface.
bool drawnTriangles(const entity_s& e, int num, za::Vector<glm::vec3>& out);

// A monster, a corpse or a ragdoll (an alias model's entity of the monsters' kind: another player too) whose box as
// drawn this frame meets the world box `lo`..`hi`, while `hand` holds what may swing through them (a fist, a melee
// weapon; a gun or a prop with vr_melee_phase_hold): its entity number, else 0. For the strikes let past the level
// (vr_melee_world_pass_*: vr_handpose.cpp).
[[nodiscard]] int strikeTarget(int hand, const glm::vec3& lo, const glm::vec3& hi);

// A new map: nothing pushed, nothing recorded.
void reset();
// A model made again in place (a runtime brush's, vr_brushes.cpp): its triangles made again when next needed.
void forget(const qmodel_s* model);

// vr_model_collide_bench [n] [list]: the test of both hands as they are now, n times (1000): min, median and max
// microseconds, and what it tested (models near, their triangles near the weapon, rays, rounds; "list": the models).
// "vr_model_collide_bench probe": a ray from the head along the view, and each model triangle it goes in or out by.
void bench_f();

} // namespace qvr::modelcollide
