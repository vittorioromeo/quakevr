// vr_climb.hpp -- climbing: holds taken with either hand or both (vr_climb, experimental; see vr_climb.cpp).
//
// The physics hooks are VR_ClimbPreThink and VR_ClientClimb (vr_api.h).

#pragma once

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include "q_defs.h"
#include "progs.h"

extern "C" int VR_ClientClimb(edict_t* ent); // VR_ClientSpecialMove: 1 hung or mantled instead of the move, -1 freed

namespace qvr::hands
{
struct State;
}

namespace qvr::pmove
{
struct Mantle;
struct Hang;
struct HangSums;
struct Body;
struct Input;
} // namespace qvr::pmove

namespace qvr::climb
{

void init(); // registers vr_climb_probe, vr_climb_mantle_grunt_test

// Server, a new map loading (VR_OnSpawnServerBeforeLoad): the player's grunts precached (vr_climb_mantle_grunt_sound,
// vr_foegrab_throw_grunt_sound).
void precache();

// The player's grunts (the mantle's, the judo throw's: one list, chosen by a setting's number; the menus' Grunt Sound
// choices): `choice`'s sample (clamped into the list).
[[nodiscard]] const char* gruntSample(float choice);

// Server: `ent` grunts `choice` (gruntSample) at `volume` (0..1; 0 none), on its voice channel, if precached. True: heard.
bool grunt(edict_t* ent, float choice, float volume);

// Server (geomodledge's test, vr_geomodledge_test): what a grip of `ent`'s hand at `hand` would take now -- vr_climb_try's
// search (Grab Leniency as set when `lenient`, else touching only; the head at the body's eyes, the hand still): false if
// nothing. `hold` and `top` the hold's, `entNum` its brush model's entity (0: the world), `volume` a ladder volume's own
// rung, `mantle` whether the mantle's search finds a way onto its top from where the body is (pmove::findMantle).
struct TryHold
{
    glm::vec3 hold{0.f};
    float     top{0.f};
    int       entNum{0};
    bool      volume{false};
    bool      mantle{false};
};
bool tryHold(edict_t* ent, const glm::vec3& hand, bool lenient, TryHold& out);

// Client: whether `hand` holds a ledge now (the server's holds, STAT_QVR_CLIMB): it is not free to take anything else
// (a weapon's second grip, a hotspot).
[[nodiscard]] bool holding(int hand);

// Client: whether `hand` holds a ledge it pushed down on, no grip pressed (Automatic Mantling, vr_climb_push: the
// hold's serial's push bit): an empty hand is drawn closed round the lip (vr_view.cpp).
[[nodiscard]] bool pushHolding(int hand);

// Client (vrfeel2): how far `hand` is drawn from its controller's place this frame to rest on its ledge's top (a
// headset's armed hand on a hold it pushed down on, any hand through the mantle after its hold: vr_climb.cpp restStep);
// the weapon in it is drawn moved as much (view's mantleHeld), and vr_modelcollide.cpp takes it out of the shape it keeps.
[[nodiscard]] glm::vec3 restShift(int hand);

// Client: whether the player mantles now (the server's mantle phase, STAT_QVR_CLIMB's bit 30): flat play's mantle FOV.
[[nodiscard]] bool mantling();

// Client: where `hand` holds now (the server's hold on the lip, STAT_QVR_CLIMB*, without the drawn hand's offsets) and
// the way out from its face (horizontal). False: it holds nothing. (vr_avatar.cpp: the feet's holds while climbing.)
bool heldAt(int hand, glm::vec3& at, glm::vec3& out);

// Server: the same for player `ent`'s hand `hand` (0 off, 1 main), as calcStats sends his own client: the others'
// copies of his body climb from his holds (vr_mpavatar.cpp, MP_PLAN.md B5c).
bool serverHold(edict_t* ent, int hand, glm::vec3& at, glm::vec3& out);

// Server: whether `ent`'s hand `hand` (0 off, 1 main) is empty (no weapon, carried thing, force grab, flashlight) and
// its grip there is not for a holster or a pouch (one that would draw or take something): free to hold on to something
// else (an enemy: vr_foegrab.cpp).
[[nodiscard]] bool handFree(edict_t* ent, int hand, bool holsters = true); // (holsters false: the grip at one counts not)

// Server: the prop (its edict number) `ent`'s hand `hand` (0 off, 1 main) holds a ledge of (vr_climb.cpp, "Holds on
// props"), 0 none: its hand's bodies don't push it (vr_box3d.cpp).
[[nodiscard]] int heldProp(edict_t* ent, int hand);

// Server: how many of `ent`'s hands hold a climbable rope (vr_climb.cpp, "Holds on ropes"), hanging.
[[nodiscard]] int ropeHands(edict_t* ent);
// Server: (ropes14, NOTES.md vrtutorial_2026-11-23_23-12-23) whether `ent` let go of rope or pole `rope` (its edict
// number; any hand, VR or flat: a drop, a jump) under vr_rope_letgo_pass seconds ago: its boxes let him through and his
// body doesn't push it (vr_climbrope.cpp passSolids, disturb), so he jumps where he looks without meeting it.
[[nodiscard]] bool ropeLetGoPass(edict_t* ent, int rope);

// Server (ropecut, his VR note 2026-12-03 01:08: hanging on a rope, cut it with the other hand and "fall with it"): rope
// `rope` was cut `cutS` units along it from its top, the part past the cut now rope entity `part`, `partLength` long:
// hung from the old rope's far end (`reversed`: its holds counted from that end) or `loose`. Every hold past the cut goes
// with that part: on a hung part he hangs from it (and swings with it); a loose one is let go of, `released(client,
// hand, s)` told of each such hand (`s` along the part from its first point: the hand carries it as it falls).
using RopeReleased = void (*)(int client, int hand, float s, void* context);
void ropeSplit(int rope, float cutS, int part, float partLength, bool reversed, bool loose, RopeReleased released, void* context);

// Server: the flatscreen mantles `ent` started since the map loaded (vr_flat_mantle: after a jump, the jump key held,
// looking up at a ledge in reach; vr_climb.cpp flatMantle), and whether it mantles now (any mantle).
[[nodiscard]] int flatMantles(edict_t* ent, bool& mantling);
// Server: `ent` climbs now: hangs (a ledge, a ladder, a rope, a prop or a brush model, still or moving), slips or
// mantles (walljump3: no wall jump then).
[[nodiscard]] bool climbing(edict_t* ent);
// Server: `ent` wall jumped now (walljump::serverKicked): the flat mantle may follow it as it follows a jump off the
// ground (vr_flat_mantle_time from the kick; mantlewj).
void wallJumped(edict_t* ent);

// Server: the flatscreen ladder climbs `ent` started since the map loaded (vr_flat_ladder: walking into a stack of
// rungs; vr_climb.cpp flatLadder), and whether it is on one now.
[[nodiscard]] int flatLadders(edict_t* ent, bool& climbing);
// Server (lookout, the tests): where `ent`'s grip `hand` holds now, drawn or not (a weapon hand's too); false: no grip.
[[nodiscard]] bool gripHold(edict_t* ent, int hand, glm::vec3& at);
// Server: the flatscreen rope climbs `ent` started since the map loaded (vr_flat_rope: walking or jumping into a
// climbable rope; vr_climb.cpp flatRope), and whether it is on one now.
[[nodiscard]] int flatRopes(edict_t* ent, bool& climbing);
// Server (ropes13, the tests): the slides down a rope `ent` began (crouch held on one), and whether he slides now.
[[nodiscard]] int flatRopeSlides(edict_t* ent, bool& sliding);
// Server (climbhands, vr_climbhands_test): the takes of a rope, pole, chain or ladder `ent` was refused for want of a
// free hand (vr_climb_free_hand: a weapon or anything in each hand), frames counted.
[[nodiscard]] int noFreeHand(edict_t* ent);

// Server: every player's holds and mantle forgotten (a map loaded, a saved game loaded: their entity numbers and ledge
// maps are another world's).
void reset();

// Server: `ent` mantling: its way now (the brush model's or prop's motion since it began added) and the time it has
// run, for pmove::mantleStep -> true (false: not mantling). Single player's frame and a remote client's moves (MP B8h).
[[nodiscard]] bool mantlePath(edict_t* ent, pmove::Mantle& m);
// Server: `ent`'s mantle after a frame or his moves ran it (pmove::mantleStep, his place set): its time kept; `done`,
// at its end: he stands (on a brush model or prop: on it), the climb lets go.
void mantleMoved(edict_t* ent, const pmove::Mantle& m, bool done);
// Server: `ent` hanging with every hold on the world (still: a hold on a brush model or prop moves with it, the frame's
// hang its own): its state for pmove::hangStep (the holds, each hand's last place relative to the body, the owed,
// slipping) -> true; false: not hanging so. A remote client's moves run its steps (MP B8i).
[[nodiscard]] bool hangPath(edict_t* ent, pmove::Hang& h);
// Server: after his moves ran the hang's steps (`h`, their sums `s`; his place set): the owed, the hands' last places and
// the mantle's search kept; a move's mantle test began the mantle (h.mantleHand; `m` its way and time run since): the
// climb mantles (or stands, at its end); else the frame's part, single player's too: kept within reach, the owed
// settled, the reach checked (out of reach: he falls), the no-room buzz, the stamina.
void hangMoved(edict_t* ent, const pmove::Hang& h, const pmove::HangSums& s, const pmove::Mantle& m);

// The take of a hold (MP B8j part 2): a pressed grip looking for one, run by single player's frame and by a remote
// client's moves one by one (the server's, VR_PredictPhysics, and his replay's: one code path, the same numbers where
// the two see the same world).
// What the press remembers: pressed at the last move (a press's edge takes), and how long ago a press in the air found
// no hold (it keeps looking while it stays pressed, vr_climb_air_grab_time; -1: none).
struct TakeMemory
{
    bool  pressedLast[2]{false, false};
    float missAge[2]{-1.f, -1.f};
};
// What else decides a take: the server's, once a frame (and with a remote client's state, for his replay).
struct TakeRules
{
    bool     enabled{false};        // climbing on, a walking player alive (the hands tracked: each move's own)
    bool     tired{false};          // too little stamina for a new hang (a hand joining the other is let)
    bool     busy[2]{false, false}; // the hand holds something (a weapon, a carried object, a force grab)
    unsigned holster[2]{0u, 0u};    // the hotspots where a holster wins over a hold (a bit each): standing, hanging
    float    noGrabLeft{0.f};       // seconds before a new hold may be taken (after letting go, or a mantle's end)
    float    airGrabTime{0.f};      // vr_climb_air_grab_time
    float    leniency{0.f}, leniencyAir{0.f}; // the search's radius round the hand (units): on the ground, in the air
    float    minHeight{0.f}, propMinHeight{0.f}; // vr_climb_min_height, vr_climb_prop_min_height
    // The hang's box and the mantle's rules (pmove::Hang's: a hold taken in a move hangs the next moves).
    float minsZ{-24.f}, maxsX{16.f}, maxsY{16.f}, mantleTime{0.f}, mantleHeight{0.f}, mantleSlope{0.f};
    // (climbmomentum, vr_climb_push) the hands that may push down onto a top to hold it (by what they hold; none: off)
    bool pushHands[2]{false, false};
    // (vrmantle) ... and Automatic Mantling's Strictness (vr_climb_push_strict): every condition of a push scaled by it
    float pushStrict{1.f};
};
// The regrab delay (seconds without new holds after letting go of everything or a mantle's end).
inline constexpr float regrabDelay = 0.4f;
// Server: whether `ent`'s holds are taken in his moves (a remote client's moves one by one: VR_PredictWalks; not while
// a hold that moves runs his frame's hang).
[[nodiscard]] bool takesInMoves(edict_t* ent);
// Server: `ent`'s take rules now and its press memory -> false: no climber.
bool takeState(edict_t* ent, TakeRules& r, TakeMemory& m);
// Server: one of `ent`'s moves' takes, after its step (`b` the body the move left, stored in the edict; `in` the move;
// `r` the frame's rules, its noGrabLeft counted down) -> 0 none; 1 a hold on the world taken (b.hang: the next moves
// hang); 2 a hold that moves taken (his frame's hang from the next frame: the frame's moves stop here).
int moveTake(edict_t* ent, pmove::Body& b, TakeRules& r, const pmove::Input& in);
// Client (a remote client's replay, MP B8j part 2): the same take on the world alone, his replayed body `b` (a hold
// taken: b.hang), `m` and `r` the state's, kept through the moves.
void replayTake(pmove::Body& b, TakeMemory& m, TakeRules& r, const pmove::Input& in, float metresToUnits);

// Server: the player's holds as stats (STAT_QVR_CLIMB*), for the drawn hands.
void calcStats(edict_t* ent, int* statsi);

// Client: the drawn `hand`'s place and turn (its controller's `pos` and angles `rot`, before the fist's offsets, whose
// turn `handTurn` is: the drawn hand's axes in the controller's) put on its hold while it holds, eased on and off
// (moved by vr_climb_hand_*, turned to face the hold by vr_climb_hand_turn_blend and vr_climb_hand_pitch/_yaw/_roll).
// `lightShift`: where its light is to be sampled from its place (the place without vr_climb_hand_*: the looks' offset
// doesn't light it differently). Returns how far it is on its hold, 0 (the controller's) .. 1.
float drawnHand(const hands::State& s, int hand, const glm::mat3& handTurn, glm::vec3& pos, glm::vec3& rot, glm::vec3& lightShift);
// (mantle3) Client: whether `hand` holds a weapon and is drawn on a flat mantle's ledge this frame
// (vr_flat_mantle_armed, vr_flat_mantle_fp) or easing back from it: the weapon goes with the hand (the view's
// setupWeapon asks drawnHand for the hand's place first; the hand asks again the same frame and gets the same).
[[nodiscard]] bool mantleArmedHand(int hand);

// Client: whether the hold at `hold` (world) is on a climbable rope as this client draws it (climbrope::clientRopeDistance).
[[nodiscard]] bool ropeHold(const glm::vec3& hold);

// Client (ropes5): a hand on a rope's hold `hold` (a server's: a tick old, on its points or its rider's line) with its
// way out `out` (towards the climber) -> true: its palm's middle on the rope as drawn this frame (the drawn curve's
// point nearest the hold, out from it by ropeHandOut (vr_climb.cpp) or, a thick chain, its surface a little in) and the rope's way
// up there (`up`, if given). False: no rope drawn near it. Yours (drawnHand) and another player's (vr_mpavatar.cpp).
[[nodiscard]] bool ropePalm(
    const glm::vec3& hold,
    const glm::vec3& out,
    glm::vec3&       palm,
    glm::vec3*       up,
    glm::vec3*       axis    = nullptr,
    float*           thick   = nullptr,
    glm::vec3*       usedOut = nullptr,
    bool             kept    = false); // (ropes8a: `axis` the rope's point there,
// `thick` its thickness; ropes8b: `usedOut` the way out the palm went: under a monkey traverse's rope, down square to
// it; ropejitter: `kept`, a hand already drawn on that rope: found further off it, vr_climb.cpp's ropeHoldKeep)
// Client (ropes8a): the drawn `hand` on a rope or a pole: its axis as drawn at the hand (`at`, its way up `up`), its
// thickness, how far the hand is drawn on it (`weight`, 0..1). False: not on one. (vr_view_hands.cpp: the grip round it.)
[[nodiscard]] bool ropeLine(int hand, glm::vec3& at, glm::vec3& up, float& thickness, float& weight);
// (ropeclimb3d) Client: whether `hand` is drawn on a level bar faced along it in flat-screen play (hand over hand: the
// palm-down grip, vr_flat_rope_bar_palm_down; the elbows vr_flat_rope_bar_elbow_wide).
[[nodiscard]] bool flatBarHand(int hand);
// Client (tutorial): the drawn `hand` gripping a thin round rung (vr_climb_rung_grip; vr_climb.cpp findRung): its axis
// at the hand (`axis`, its way `along`), its thickness, how far the hand is drawn on it (`weight`). False: not on one.
[[nodiscard]] bool rungHeld(int hand, glm::vec3& axis, glm::vec3& along, float& thickness, float& weight);
// Client (tutorial): either (a rope, a pole or a round rung through the drawn fist), as ropeLine has it: the hand's
// grip round it (vr_view_hands.cpp ropeGrip, ropeHeld; vr_view.cpp's thumb).
[[nodiscard]] bool gripLine(int hand, glm::vec3& at, glm::vec3& up, float& thickness, float& weight);
// Client (ropewrist): the drawn `hand` gripping a rope or a pole (ropeLine; drawn gripping it, vr_rope_hand_grip): the turn
// pitching its knuckles up by vr_rope_hand_pitch (vr_climb.cpp ropePitchTurn, its hold's way out as eased). False: none.
[[nodiscard]] bool ropePitch(int hand, glm::mat3& turn);
// (ropewrist) Degrees a hand gripping a rope is pitched up: vr_rope_hand_pitch; flat-screen play's (ropeclimb3)
// `hand`'s following its forearm's rise (vr_climb.cpp ropeArmOut), vr_flat_rope_wrist_slant at most (no hand: that).
[[nodiscard]] float ropeHandPitch(int hand = -1);
// (ropeclimb2) Degrees a hand gripping a rope is rolled about its fist's front, the thumb's side out (ropePitch's turn
// has it): vr_rope_hand_roll, flat-screen play's vr_flat_rope_wrist_roll.
[[nodiscard]] float ropeHandRoll();

// Client: how far the drawn `hand` is on its hold, as drawnHand last made it (0..1): a flat mantle's free hand leaves
// the other hand's gun for it (vr_view_hands.cpp).
[[nodiscard]] float drawnShare(int hand);
// Client (ropeclimb3c): how far the drawn `hand` has come from its last hold to its new one (0..1; 1: on it, not moving).
[[nodiscard]] float drawnAlong(int hand);
// Client (mantleanim): the drawn `hand` posed by a flatscreen mantle's forearms on the ledge (vr_flat_mantle_arms;
// vr_climb.cpp mantlePlant): how far (0..1; the arm's IK stretch kept to vr_flat_mantle_arm_stretch by it); its planted
// elbow's place on the ledge (`elbow`) and how far the elbow is pulled there (mantleElbow: the arm's pole, vr_avatar.cpp);
// and, planted, the ledge's top and the plant's share (mantlePlanted: vr_flatmantle_test's elbow check).
[[nodiscard]] float mantleArms(int hand);
[[nodiscard]] float mantleElbow(int hand, glm::vec3& elbow);
[[nodiscard]] bool  mantlePlanted(int hand, glm::vec3& elbow, float& top, float& share);
// Client (mantleanim): in third person, how far your drawn body leans in over a flat mantle's ledge
// (vr_flat_mantle_lean; horizontal, eased; its head at `head`): the chest against the face as he rises, going over with
// him. Once a frame (the avatar's pose; display only).
[[nodiscard]] glm::vec3 mantleLean(const glm::vec3& head);
// (mantleholster) That lean as the body was last posed with it (no easing): what carries the gear on the body with it
// (avatar::Follower: the holsters and pouches).
[[nodiscard]] glm::vec3 mantleLeanPosed();
// (mantle4, his flat note 2026-12-01: "the camera doesn't follow the eyes anymore and I can see the back of my head and
// torso during the mantle") The first-person view's shift for the eye at `eye` (view.c's VR_FlatViewLean, once a frame,
// before the body is posed): the body's lean (mantleLean, stepped here) with the mantle's body animation drawn in first
// person (vr_flat_mantle_fp), so the view stays at the drawn head's eyes; short of a wall in the way. Else none.
[[nodiscard]] glm::vec3 mantleViewShift(const glm::vec3& eye);
// and that shift as this frame's view had it (flatplay::bodyRide, viewMove: the body leans by itself, in pose()).
[[nodiscard]] glm::vec3 mantleViewShifted();
// and the lean's share of its most (0..1): the trunk's bend forward over the ledge (vr_flat_mantle_pitch, vr_avatar_pitch.cpp).
[[nodiscard]] float mantleLeanShare();
// Client: where drawnHand last put the drawn `hand`'s palm middle on its hold (world) -> true; false: not on one.
// (vr_rope_hands_test's samples.)
[[nodiscard]] bool drawnPalm(int hand, glm::vec3& palm);
// Client: the way the back of the drawn `hand` faces in its hold's turn (world; the rope grip's or a ledge's) -> true;
// false: not on a hold. (vr_rope_climb_check grip: ropes6.)
[[nodiscard]] bool drawnBack(int        hand,
                             glm::vec3& back,
                             glm::vec3* front = nullptr); // (ropes8b: `front` the fist's front, the knuckles' way)

} // namespace qvr::climb
