// vr_foegrab.hpp -- holding enemies (vr_foegrab, experimental, on; Combat > Holding Enemies; archive/ROUND21.md, "Holding
// enemies"): an empty hand whose fist touches a living monster's model as drawn (precise hits' model, vr_hitmodel.cpp,
// within vr_foegrab_leniency cm) as its grip is pressed takes hold of that spot of the model. While the grip stays pressed:
// - the drawn hand stays on the spot as the model moves and animates (the palm where it was on it, in the frame of the
//   triangle it touched: hitmodel::anchorFrame), the controller's turn kept;
// - the monster is held by its hold (QC VR_FoeGrab_Strength: a small enemy's vr_foegrab_strength_small, a big one's
//   _medium, a huge one's _large; or by its mass, vr_foegrab_by_mass), two hands' together 1 - (1 - a)(1 - b): its own
//   movement (its steps, a slide, a leap; flat only) is cut by vr_foegrab_slow times its hold, it follows the holding
//   hands' own move (flat: a pull, the player walking off with it) by vr_foegrab_follow times its hold, and the hand pulls
//   the spot towards it (vr_foegrab_drag times the hold, at most vr_foegrab_drag_speed): a grunt comes along, an ogre a
//   little, a shambler hardly;
// - the dummy (vr_dummy.qc) is held as any enemy but never moved (it stands on its spot);
// - both hands holding one enemy and turning it over hard (vr_foegrab_throw_twist degrees/s, the hands at
//   vr_foegrab_throw_speed m/s) throw it down that way (QC vr_foegrab_throw.qc: a knockdown, for sure, by its kind and
//   health: its monster group's Two-Hand Throw, vr_foegrab_throw_hurt; or by mass), and both let go (throwCheck);
// - its shoves (grunts, enforcers) are resisted (QC vr_enemyshove.qc: vr_foegrab_shove_resist times its hold) or, with
//   vr_foegrab_shove 1, push you fully and break the hold;
// - the holding hand deals no melee blows (QC .vr_foegrab_hands); the other hand fights as ever;
// - taking hold of a monster wakes it as a touch does (QC VR_FoeGrab_Taken: the stealth AI's touch rule).
// It lets go when the grip is released, when the tracked palm is more than vr_foegrab_break cm from the spot it holds
// (pulled away: the monster ran, or you moved), when the monster dies, is knocked down or is moved away (a teleport),
// when it breaks free (its shove with vr_foegrab_shove 1), or the hand takes something else.
//
// The QC never sees the grip of a hand that holds (its grab bits are masked in .vrbits0 from the take until the grip's
// release, as the climb's holds: vr_climb.cpp), so the press picks nothing else up.
//
// Server: preThink (each player's frame, after the climb's: a hand on a ledge takes no enemy) takes and lets go;
// serverFrame (the frame's end, before the precise hits keep the poses) slows and drags the held monsters; afterPoses
// (after them) places the held spots and lets go of a hand pulled too far. The client gets the spots as stats
// (STAT_QVR_FOEGRAB*) and draws the hands on them.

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
void                   printPins();
void                   init(); // registers vr_foegrab_status, vr_foegrab_walk_test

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
// closes. flatHolds: it holds a standing enemy, or is about to. flatLetGo: the hand opens (true: it held one).
[[nodiscard]] float flatReach(edict_t*         player,
                              int              hand,
                              const glm::vec3& from,
                              const glm::vec3& to,
                              float            most,
                              edict_t*&        foe,
                              bool             weapons = true);
[[nodiscard]] bool  flatSpot(edict_t* player, int hand, glm::vec3& at);
void                flatGrip(edict_t* player, int hand);
[[nodiscard]] bool  flatHolds(edict_t* player, int hand);
bool                flatLetGo(edict_t* player, int hand);

void preThink(edict_t* ent);
void serverFrame(); // VR_ServerFrameEnd, before hitmodel::serverFrame
void afterPoses();  // VR_ServerFrameEnd, after it

// Server: the player's holds as stats (STAT_QVR_FOEGRAB*), for the drawn hands.
void calcStats(edict_t* ent, int* statsi);

// Server: whether a hand of `player` holds `m` now (vr_bodycontact.cpp: vr_foegrab_step_in).
[[nodiscard]] bool holds(const edict_t* player, const edict_t* m);

// Server: the stretch (units: the tracked palm from its spot) of `player`'s `hand` (0 off, 1 main) holding standing `m`
// by its worn backpack (QC vr_wornpack.qc's tug: a fist on a living wearer's pack takes the pack); -1 none.
[[nodiscard]] float packStretch(edict_t* player, int hand, edict_t* m);
// Server: how far (cm) that hold's palm (where the hand is drawn) is off the pack's box now (-1 no such hold).
[[nodiscard]] float packPalmGap(edict_t* player, int hand, edict_t* m);
// Server: `player` lifts living `m` by its worn backpack (QC VR_WP_Lift: pulled past
// vr_worn_backpack_lift_force): standing (his hands' pack holds), it is knocked down as a lift knocks it and each of
// those hands holds its ragdoll by the pack (the chest part carrying it, at the lift's strength); a ragdoll already
// held by the pack by his hands, those holds go on. Either way it is lifted: it flails and breaks free after
// vr_foegrab_lift_time (as a two-hand lift). How many hands hold it (0: not lifted).
int packLift(edict_t* player, edict_t* m);
// Server: the enemy (edict number) `player`'s `hand` (0 off, 1 main) holds now, 0 none (the drag slowdown:
// vr_carry2h.cpp dragScale).
[[nodiscard]] int heldBy(const edict_t* player, int hand);
// Client: whether `hand` holds an enemy now.
[[nodiscard]] bool holding(int hand);

// A voice note's context (vr_notectx_server.cpp, active VM): what the given player's `hand` (HAND_OFF, HAND_MAIN) holds of an enemy now,
// a line ("monster_army #34 by the head, hold 0.80 ..."; the two-hand moves' state after it), "" nothing. The server's.
[[nodiscard]] za::String noteHand(const edict_t* player, int hand);

// Client: the drawn `hand`'s place (its controller's `pos`, turned `rot`) moved so that its palm is on the spot it
// holds, eased on and off. Returns how far it is on it, 0 (the controller's) .. 1.
float drawnHand(const hands::State& s, int hand, glm::vec3& pos, const glm::vec3& rot);

// Client (a listen server's): the neck snap's diagnostic (vr_foegrab_necksnap_debug; Neck Snap > Show Diagnostic) over
// the enemy both hands hold by the head, else the one a hand holds, else the humanoid nearest the hands: its head zone
// (green with both hands in it), where each hand holds or would (green at its head or neck, orange at a shoulder, red
// off it), the line between the palms, the twist's arc against Twist Angle and a panel of the hand line's numbers
// against it; the last hold's outcome a few seconds after. `eye` the viewer's (the panel faces it).
void neckDebugDraw(const glm::vec3& eye);

// Client (a listen server's): the lift's and the judo throw's diagnostics (vr_foegrab_lift_debug, vr_foegrab_throw_debug;
// Lift / Two-Hand Throw > Show Diagnostic) over the enemy both hands hold, else the one a hand holds, else the monster
// nearest the hands. The lift: the hands' pull (an arrow from between them: green once at Lift Speed and within 45
// degrees of straight up, the cone of both), the Lift Reach circle round its feet (green with you inside). The throw: the
// turn's way from its top (an arrow, as long as the turn; the circle Turn to Throw). Each with a panel of its numbers
// against their thresholds, what stops it now, its best and the last try's result. `eye` the viewer's.
void grabDebugDraw(const glm::vec3& eye);

// Server (its QC VM current): the middle of `m`'s head zone, the neck snap's (standing: on its model standing; its
// ragdoll's head as it lies). False: none. The mock's `vr_mock_hand_to <hand> nearest <classname> head`.
bool headZoneCentre(edict_t* m, glm::vec3& centre);

} // namespace qvr::foegrab
