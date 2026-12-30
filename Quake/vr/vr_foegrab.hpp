// Gripping a living enemy switches it to a physical body. Each hand binds to
// its own part (including a worn pack). The shared body balances and fights
// back until it topples, escapes, or the last hand lets go.
#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "edict.h"

#include "Zancle/String/String.hpp"
#include "vr_api_phys.h"

extern "C" void VR_FoeGrabPreThink(edict_t* ent); // SV_Physics_Client, after VR_ClimbPreThink

namespace qvr::hands
{
struct State;
}

namespace qvr::foegrab
{

inline constexpr float statScale = 8.f; // the spots in the stats: eighths of a unit
void                   init();          // registers vr_foegrab_status

// Server: every hold forgotten (a map loaded, a saved game loaded: their entities are another world's).
void reset();

// Server: a shove's knockdown (QC VR_Knockdown_Try: ragdollshovetopple), `m` just made a ragdoll, driven along the level
// `dir` (box3d::ragdollShove): carried vr_knockdown_shove_travel times `reach` (units: how far the same shove carries a
// standing one) and turned vr_knockdown_shove_topple_angle about its feet over vr_knockdown_shove_topple_time, its feet
// vr_knockdown_shove_feet_lag behind, never faster than vr_knockdown_shove_max_spin. `ledge`: shoved over a ledge (QC
// VR_Knockdown_Ledge; `reach` the units to past its edge): pushed whole, its launch times vr_knockdown_shove_ledge_push
// (kept up until past the edge), turned over its feet as it goes at vr_knockdown_shove_ledge_topple times `strength`
// (the shove's push: two hands 1, one less, a counter more, tired less). With vr_knockdown_debug or vr_foegrab_debug its
// fall is printed as the throw's ("shove trace:"). False: no ragdoll.
bool shoveTopple(edict_t* m, const glm::vec3& dir, float strength, bool ledge = false, float reach = 0.f);

// The leg sweep's (vr_legsweep.cpp). A humanoid: its monster group's Leg Sweep (vr_mgroups.hpp; the training dummy as
// one). Its mass (kg: QC VR_Grapple_MonsterMass, as the grapple and the throw weigh it).
[[nodiscard]] bool  humanoid(edict_t* m);
[[nodiscard]] float monsterMass(edict_t* player, edict_t* m);
// `player` swept `m`'s legs along level `sweep`: knocked down (QC VR_LegSweep_Down: a knockdown as the throw's, `damage`
// dealt), its ragdoll turned over about its feet against the sweep at `topple` rad/s (its top's speed), its feet swept
// along at `feet` units/s (box3d::ragdollTopple, as the throw's), its arms bracing; the sweeping thing passes through it a
// moment. Returns the QC's: 1 down, 2 an anchored training dummy (vr_dummy_anchored: it stands), -2 it can't be knocked down now.
float sweepDown(edict_t* player, edict_t* m, const glm::vec3& sweep, float topple, float feet, float damage);

// Server, flat screen's H (QC vr_flatgrab: handgrab): a flat hand's grip is always closed, so H is its press and its
// release, and the hold itself is VR's own. flatReach: the living enemy, or (`weapons`) the weapon in one's hands, the
// line from..to meets, no further than `most` along it (0..1), its spot noted for `hand` (-1: only looked for): how far
// along it, -1 none. flatSpot: where that spot is now (false: gone, dead, down). flatGrip: the hand is there and
// closes. A nonzero mainOffset records a pair of body contacts either side of the aim point, towards the main hand
// and opposite it. flatHolds: it holds a standing enemy, or is about to. flatLetGo: the hand opens (true: it held one).
[[nodiscard]] float flatReach(edict_t*         player,
                              int              hand,
                              const glm::vec3& from,
                              const glm::vec3& to,
                              float            most,
                              edict_t*&        foe,
                              bool             weapons = true,
                              glm::vec3        mainOffset = glm::vec3{0.f});
[[nodiscard]] bool  flatSpot(edict_t* player, int hand, glm::vec3& at);
void                flatGrip(edict_t* player, int hand);
[[nodiscard]] bool  flatHolds(edict_t* player, int hand);
bool                flatLetGo(edict_t* player, int hand);

void preThink(edict_t* ent);
void serverFrame(); // VR_ServerFrameEnd, before hitmodel::serverFrame

// Server: the player's holds as stats (STAT_QVR_FOEGRAB*), for the drawn hands.
void calcStats(edict_t* ent, int* statsi);

// Server: whether a hand of `player` holds `m` now.
[[nodiscard]] bool holds(const edict_t* player, const edict_t* m);

// Server: the enemy (edict number) `player`'s `hand` (0 off, 1 main) holds now, 0 none (the drag slowdown:
// vr_carry2h.cpp dragScale).
[[nodiscard]] int heldBy(const edict_t* player, int hand);
// Client: whether `hand` holds an enemy now.
[[nodiscard]] bool holding(int hand);

// A voice note's context (vr_notectx_server.cpp, active VM): what the given player's `hand` (HAND_OFF, HAND_MAIN) holds
// of an enemy now, a line ("monster_army #34, health 30"), "" nothing. The server's.
[[nodiscard]] za::String noteHand(const edict_t* player, int hand);

// Client (a listen server's): the neck snap's diagnostic (vr_foegrab_necksnap_debug; Neck Snap > Show Diagnostic) over
// the enemy both hands hold by the head, else the one a hand holds, else the humanoid nearest the hands: its head zone
// (green with both hands in it), where each hand holds or would (green at its head or neck, orange at a shoulder, red
// off it), the line between the palms, the twist's arc against Twist Angle and a panel of the hand line's numbers
// against it; the last hold's outcome a few seconds after. `eye` the viewer's (the panel faces it).
void neckDebugDraw(const glm::vec3& eye);

// Server (its QC VM current): the middle of `m`'s head zone, the neck snap's (standing: on its model standing; its
// ragdoll's head as it lies). False: none. The mock's `vr_mock_hand_to <hand> nearest <classname> head`.
bool headZoneCentre(edict_t* m, glm::vec3& centre);

} // namespace qvr::foegrab
