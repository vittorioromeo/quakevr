// vr_physics.hpp -- server-side Quake VR physics shared with other VR sources.

#pragma once

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include "q_defs.h"
#include "progs.h"

extern "C" int VR_ClientTeleport(edict_t* ent); // VR_ClientSpecialMove: 1 teleported, -1 freed

namespace qvr::physics
{

// QC's FL_FORCEGRABBABLE (QC/defs.qc): boxes, gibs, thrown weapons.
inline constexpr int FL_FORCEGRABBABLE = 1 << 15;

// Rigid bodies and held objects (vr_rigid.cpp).

// Whether `p` is inside `ent`'s drawn box (turned with it), grown by `margin`: what a hand must be
// in to take hold of an object (Quake's boxes do not turn, and items' are widened).
[[nodiscard]] bool pointInModelBox(edict_t* ent, const glm::vec3& p, float margin);

// Whether `player`'s hand (0 off, 1 main) is on an armed monster's weapon as its grab takes it (the fist on its drawn
// shape: vr_physics.cpp handOn). Holding enemies (vr_foegrab.cpp) leaves such a grip to the weapon's tug.
[[nodiscard]] bool fistOnArmedWeapon(edict_t* player, int hand);

// Whether `player`'s hand (0 off, 1 main) is on a blade stuck in something (a thrown weapon, a loose bayonet: its
// .handtouch, vr_physics.cpp handOn). Holding enemies (vr_foegrab.cpp) leaves such a grip to the blade (QC
// VR_Embed_Grip: held stuck, then pulled out), not the body it is in.
[[nodiscard]] bool fistOnStuckBlade(edict_t* player, int hand);

// Whether `player`'s hand (0 off, 1 main) takes the weapon lying about or in the air `weapon` only by its resting on or
// leaning against the hand's Box3D body, the fist not reaching it (vr_physics.cpp onWeapon: a gun on the open palm, over
// the fist closing under it): the view carries it where it touches the hand, anywhere on it (vr_view_hands.cpp
// updateGroundSpots), not by its handle. No reach beyond the fist's: grips away from the handle stay the player's.
[[nodiscard]] bool weaponOnHandOnly(edict_t* weapon, edict_t* player, int hand);

// holdpoint: whether `player`'s hand (0 off, 1 main) is at the handle of `weapon` (its origin, or a sword's or dagger's
// reversed hand point), within vr_weapon_grab_anywhere_min: where a grip takes it by its handle, not where the hand is
// (a weapon lying about: onWeapon's slack; one stuck in a body: QC VR_Embed_Grip, his VR note vrtesthall_2026-12-03_01-18-24).
[[nodiscard]] bool handAtWeaponHandle(edict_t* weapon, edict_t* player, int hand);

// Show Disarm Volumes (vr_disarmviz.cpp): handOn's measure of `player`'s fist (hand 0 off, 1 main) on an armed monster's
// weapon without its grip test: the gap (units; negative sunk in) to its drawn surface, its last places' sweep included
// (`swept`: only the sweep reaches it), and the allowance a grab takes it within. ZA_FLOAT_MAX: no fist, no surface, or
// farther than a quarter metre (or the allowance) off.
[[nodiscard]] float armedGrabGap(edict_t* weapon, edict_t* player, int hand, float& allowed, bool& swept);

// The grab query's arbitration on a living ragdoll (vr_grab.hpp): the weapon `body` holds that `player`'s hand (0 off,
// 1 main) grabs instead of the limb under it: the fist within the weapon's allowance of its drawn surface (on a
// ragdoll at least vr_agrunt_rag_grab_weapon; armedGrabGap's measure), or (vr_agrunt_rag_limb_grab) the hand on
// `part` (its ragdoll's part nearest the hand, -1 none) where `part` is the part the weapon rides (QC VR_AG_RagProp),
// the hand holding it (box3d::ragdollHoldingHand) or that hand's forearm. nullptr: the limb's (or no living ragdoll).
[[nodiscard]] edict_t* armedWeaponOver(edict_t* body, edict_t* player, int hand, int part);

// The middle of `ent`'s drawn model (turned with it), in the world: QC's modelcentre.
[[nodiscard]] glm::vec3 modelCentre(edict_t* ent);

// vr_prop_query_test: exact reference checks with temporary live-transform mutations.
void testModelQueries();
void propTouchStats_f();
void testHandContact_f(); // vr_test_handcontact <hand> <0|1>: tests stand in for a weapon against the hand (vr_pickup_test 17)
void grabBench_f(); // vr_agrunt_grab_bench [calls]: the fist-on-weapon gap's cost a call (Debug > Profiling)

// QC's carryangles: a held object's angles (into `out`), turning with the hand at `handAngles`.
// At the grip (`grab`) its turn relative to the hand is kept, and its angles are unchanged.
void carryAngles(edict_t* ent, const float* handAngles, bool grab, float* out);

// QC's propgrip (a prop held the same way every time, vr_props.inc's Grip Mode 1): its turn in the hand from now on
// (its model's axes in the hand's: forward, left, up), as carryAngles keeps it, and its angles now with the hand at
// `handAngles`.
void setCarryTurn(edict_t* ent, const float* handAngles, const glm::mat3& turnInHand);

// Forgets rigid bodies' and held objects' state (a new server).
void resetRigidBodies();

// An entity removed (ED_Free: VR_OnEdictFree): its last free place, its turn in the hand and its two-handed hold
// forgotten, kept by its number, which the next entity put in its slot would otherwise inherit.
void forgetEntity(int num);

// Water splashes and sounds (vr_physics.cpp).

// A new server, loading (VR_OnSpawnServerBeforeLoad): with Quake VR's progs, the water sounds precached, their indices
// kept for playing them (none otherwise: no water sounds, as the progs don't have them).
void precacheWaterSounds();

// Before a toss, bounce or missile's move (vr_rigid.cpp): if it goes into a liquid on the way, its
// splash, at once (it may hit the bottom in the same move).
void predictWaterEntry(edict_t* ent);

// Where the segment `from` -> `to` first goes into a liquid (water, slime, lava) from the open, or
// out of one into it: the surface's point in `at`; false if it crosses none (QC's liquidentry).
[[nodiscard]] bool liquidEntry(const glm::vec3& from, const glm::vec3& to, glm::vec3& at);

// The sound a splash makes (QC's QVR_SPLASH_*).
enum class SplashSound : int
{
    None, // its maker plays its own (the player going in)
    Shot, // a small plip
    Thing // small or big by `strength`
};

// A splash on a liquid's surface at `at`, something going `dir` into it `strength` hard (particles
// Preset::Splash's count: 4 a shot, 6-15 a hand or a thrown thing, 20-50 a body), for every
// client, and its sound (vr_water_sounds) (QC's watersplash).
void waterSplash(const glm::vec3& at, const glm::vec3& dir, float strength, SplashSound sound);
// Water pouring at `at` (a flooding crater's breach, vr_geomod_water.cpp): one of the sloshes (vr_water_sounds).
void flowSound(const glm::vec3& at, float volume);

// Lying down, the stick's share of the crawl (hull::crouchSpeedMax): vr_prone_stick_scale for a VR player crawling with
// his arms (vr_prone_crawl; vr_physics_water.cpp), 1 for the rest.
[[nodiscard]] float crawlStickScale(edict_t* ent);
// ... the stick's crawl speed at most (sv_maxspeed, vr_prone_speed_scale, crawlStickScale).
[[nodiscard]] float crawlTop(edict_t* ent);
// A remote client's frame walked move by move (vr_predict.cpp, MP_PLAN B8g): the crawl's own speed along the floor (x,
// y) his moves carry and change (the stick's share: pmove's crawl), started afresh as VR_AfterCrawlMove's; nullptr when
// he does not crawl with his arms now. Then, after the moves, once a frame, the hands' pulls (the server's alone: his
// replay corrects to them), on the newest move's stick.
[[nodiscard]] float* crawlState(edict_t* ent);
void                 crawlHands(edict_t* ent, float forwardmove, float sidemove);

// A remote client's swim run move by move (vr_pmove.cpp, MP_PLAN B8e): VR_WaterStickScale's three scales (shallow,
// wading, swimming), VR_AfterWaterMove's glide and speed cap (-1: none) for this frame; all 1, 0 and -1 for one who is
// no swimmer (vr_swim off, hands untracked).
void swimRules(edict_t* ent, float& shallow, float& wade, float& swim, float& glide, float& most);

// VR_AfterWaterMove's strokes alone (the glide and the stick's swim ran in his moves): once a server frame after them.
void swimStrokes(edict_t* ent, float forwardmove, float sidemove, float upmove);

// VR_OnHostError (vr_hosterror.cpp): compatibility mode's shot point (VR_BeforePlayerPostThink) forgotten when the
// error jumped out of PlayerPostThink before VR_AfterPlayerPostThink. Whether one was set.
bool onHostError();

// corpsegrip: how many times a corpse's limb under a closing hand gave way to a gun (vr_physics.cpp gunUnderHand): the
// gun its dead hand still holds, or a loose one on or against it whose own take takes it now (loosegun: counted when
// the corpse's touch comes first in edict order). The tests' reading.
[[nodiscard]] int corpseYields();

} // namespace qvr::physics
