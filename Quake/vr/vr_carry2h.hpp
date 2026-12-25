// vr_carry2h.hpp -- a prop held in both hands (vr_carry.qc: a box, backpack, gib, head or armour gripped by the
// second hand while the first carries it; vr_carry_two_hands).
//
// When the second hand takes hold, each hand's grip is kept in the object's frame, with the object's turn in each
// hand. From then on the object follows both hands rigidly, as if held at both grips:
//
// - Its turn: each hand alone would carry the object turned so (its turn in that hand); the two are averaged (a
//   quaternion mean, never degenerate: the halves are on the same side), and that is then swung the least way that
//   lines up its grip-to-grip axis with the line between the hands. So rotating both hands together rotates it
//   exactly; moving one hand swings it about the other; twisting both hands about the line between them rolls it
//   (one hand alone: half as much).
// - Its place: the middle of its grips on the middle of the hands. Pulling the hands apart (or together) never
//   stretches it: each hand is then off its grip along the line by half the change.
// - Hands (almost) on the same spot, or gripped there: no line to follow, the average turn alone (as one hand).
//
// When every hand moves as one rigid body, the solve gives back that motion exactly. The server places the object so
// (QC's carry2h); the local client draws it so from the hands of this frame (vr_held.cpp), and draws each hand on its
// grip as long as it holds it, however far that is off its controller (a hand pulled off lets go: detached).

#pragma once

#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "edict.h"

namespace qvr::carry2h
{

// A pose: a place in the world and a turn (the axes forward, left, up as columns: held::axesFromAngles's).
struct Frame
{
    glm::vec3 pos{0.f};
    glm::quat rot{1.f, 0.f, 0.f, 0.f};
};

// What was kept when the second hand took hold. Hands: [0] off, [1] main (as hands::State).
struct Hold
{
    glm::quat inHand[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}}; // the object's turn in each hand
    glm::vec3 grip[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each hand's grip, in the object's frame (from its origin)
    glm::vec3 axis{1.f, 0.f, 0.f}; // from the off hand's grip to the main hand's, in the object's frame (unit)
    float     span{0.f};           // the grips' distance (world units)
    // Where each hand holds it from, off its controller, in the controller's frame (world units): a hand that took it
    // drawn held out of it at its surface while the real hand was in it (vr_hand_collide_props_keep_out), or whose grip
    // the grip fit moved out of it, keeps that reach, so the grip stays at the surface; zero otherwise.
    glm::vec3 reach[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    // Each drawn wrist's turn off its controller's (in the controller's frame) to lie flat on it (gripfit::seat): only
    // drawn, the object's turn is the controllers'.
    glm::quat wrist[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}};
    // A jointed cut-off limb held by two of its parts: the hand that has the object's own part places it alone; the other
    // has part `part`, at its grip and turn in that part's space (it pulls it: box3d::limbPull). -1: placed by both.
    int       lead{-1}, part{-1};
    glm::vec3 partGrip{0.f};
    glm::quat partTurn{1.f, 0.f, 0.f, 0.f};
};

[[nodiscard]] Hold record(const Frame& object, const Frame hands[2]);

// Hand `hand`'s controller pose `at` moved by its reach (Hold::reach): where it holds the object from.
[[nodiscard]] Frame reached(const Hold& hold, const Frame& at, int hand);

// The object's pose for the hands at `hands`.
[[nodiscard]] Frame solve(const Hold& hold, const Frame hands[2]);

// Where hand `hand` would be, held on its grip on the object at `object` (its controller's pose: the pose `hands`
// has in record and solve).
[[nodiscard]] Frame onGrip(const Hold& hold, const Frame& object, int hand);

// The turn a hand is drawn at while both hold the thing: its grip's, `grip`, but no more than 40 degrees off its
// controller's, `controller` (a hand's own twist the other doesn't share).
[[nodiscard]] glm::quat drawnTurn(const glm::quat& grip, const glm::quat& controller);

// A turn from angles (held::axesFromAngles's conventions) and back.
[[nodiscard]] glm::quat fromAngles(const float* angles, bool brush);
void                    toAngles(const glm::quat& q, float* out, bool brush);

// Server side (QC's carry2h): the object `ent` the player `player` holds in both hands. `grab`: the second hand has
// just taken hold (the grips are kept; the result is where it is). Else the place it should go to (its angles are
// set now); kept first if nothing was (a saved game, a new server). Its hands are the player's fields.
[[nodiscard]] glm::vec3 serverPlace(edict_t* ent, edict_t* player, bool grab);

// Entity `num`, held in both hands, moved from `from` to `to` (its origin and turn): `to` kept out of the level's
// solids (box3d::holdClear: its box stops at a wall and slides along it; its turn kept if the new one would put it in),
// however far the hands push (vr_carry_two_hands_solid). Server side (serverPlace) and a listen server's client
// (vr_held.cpp). True if the level stopped it.
bool clear(int num, const Frame& from, Frame& to);
// Solid carried props cannot sweep through the carrier's torso. Uses the drawn box and the physics body's width.
bool                    bodyClear(edict_t* ent, edict_t* player, const Frame& from, Frame& to);
[[nodiscard]] bool      bodyFits(edict_t* ent, edict_t* player, const Frame& at);
[[nodiscard]] glm::vec3 bodyPlace(edict_t* ent, edict_t* player, const glm::vec3& target);
// The body held `ent` off its hands' place for it, `wanted`, at `at`: whether it was pulled away from it. A hand that
// holds it is still within bodyReach of it (its drawn box): no, however far a large thing's middle is from its place.
[[nodiscard]] bool  pulledOff(edict_t* ent, edict_t* player, const glm::vec3& wanted, const glm::vec3& at);
[[nodiscard]] float moveScale(edict_t* player);
// Dragging a body (vr_carry_drag; Carrying and Throwing > Carrying, "Drag Slowdown"): while a hand holds one (a dead
// ragdoll, an active ragdoll, an enemy held standing: vr_foegrab), the walk is cut by vr_carry_drag times its mass over
// a grunt's (its ragdoll's, else QC VR_Grapple_MonsterMass), the bodies in the two hands added (one in both counts
// once), at most vr_carry_drag_max. VR_CarryMoveScale applies 1 - cut on top of the props' load (moveScale).
struct DragLoad
{
    int   bodies{0}; // distinct bodies held
    float mass{0.f}; // kg, theirs together
    float cut{0.f};  // the walk speed taken off (0..vr_carry_drag_max)
};
inline constexpr float dragGruntKg = 80.f; // a grunt's (VR_Grapple_MonsterMass's monster_army; its ragdoll's parts too)
[[nodiscard]] DragLoad dragLoad(edict_t* player);
void                   loadTest_f();
void                   dragTest_f(); // vr_carry_drag_test (vr_carry2h.cpp)
void                   gripTest_f(); // vr_carry2h_grip_test (vr_carry2h.cpp)

// Server side (QC's carryreach): whether `player`'s `hand` (0 off, 1 main) can take hold of `ent`: its fist touches the
// thing's drawn surface, as a hand touching it can (held::grabTouch); vr_debug_carry draws the test. Or, the hand that
// let go of it held in both (keep), within Two-Handed Grab Reach of where it held it (gripping it again where it is).
[[nodiscard]] bool reaches(edict_t* ent, edict_t* player, int hand);

// A listen server's own player: whether `hand` holds, or can take hold of, a gib skewered on that player's blade (QC
// vr_skewer.qc): its grip is for the gib (VR_Skewer_Grip), not for the weapon the gib is on (vr_twohand.cpp: its grips
// on a blade).
[[nodiscard]] bool reachesSkewered(int seatIndex, int hand);

// Server side (QC's carry2hoff): which hands have been pulled off `ent`, held in both of `player`'s: bit 1 the off
// hand, 2 the main hand. A hand is off it when it is further from its grip on it (where the drawn hand is held) than
// Two-Handed Hand Drift (vr_carry_two_hands_drift) plus vr_carry_two_hands_detach, and its fist no longer touches it
// (held::grabTouch, with a tolerance of detachTouch): pulled away, not sliding along its surface.
[[nodiscard]] int detached(edict_t* ent, edict_t* player);

// Server side (QC's carry2hkeep; detached for a hand pulled off): `ent`, held in both of `player`'s hands, is held by
// `hand` (0 off, 1 main) alone from now on: moved onto that hand's grip (turned as it is) and its hold forgotten. The
// drawn hand, eased back from its grip onto the controller, then still holds it where it did (round 21, "Held props:
// no gap after two hands").
void keep(edict_t* ent, edict_t* player, int hand);

// The hold the server keeps for entity `num` (a listen server's client draws it with the same hold: vr_held.cpp).
// False: none.
[[nodiscard]] bool serverHold(int num, Hold& out);

// Forgets the kept holds (a new server).
void resetServer();

// Forgets entity `num`'s hold (it was removed: physics::forgetEntity).
void forgetEntity(int num);

} // namespace qvr::carry2h
