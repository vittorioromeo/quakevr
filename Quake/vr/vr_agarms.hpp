// vr_agarms.hpp -- armed humanoids' arms (archive/ROUND22.md, "Armed humanoids' arms: posed and skinned"; vr_agarms 1): the arms
// of an armed monster (vr_hitreact.cpp's armed rigs: the grunt, the enforcer) taken off its animation and posed by the
// weapon it holds, then drawn skinned.
//
// - The pose: the server (QC vr_armedgrunt_pose.qc) puts each weapon where a player would hold it (a long gun shouldered
//   and aimed, a pistol out in one hand, a blade ready or swung) and sends it (QVR_SVC_ARMPOSE); the weapon's entity frame
//   is the hand's, as your controller is to the weapon you hold (its Weapon Offsets draw the weapon off it). The hand is
//   put there (its grip frame: one per monster kind, the Grip Editor's global offsets, a weapon's own on top), the off
//   hand on a two-handed weapon's second grip (its Weapon Offsets hotspot) or its own weapon, target or hanging free.
// - The arm: two-bone IK from the shoulder (carried by the chest as drawn, its hit reactions too) to the wrist, its elbow
//   where the forearm keeps the wrist as the rest pose has it, low and out, out of the torso; joints limited by reach.
// - The skin: each arm vertex weighed once a model between its upper arm, forearm and hand (the rest pose's bones, the
//   rig's fit; smooth over the elbow and the wrist, its shoulder blended into the body as animated), drawn by the alias
//   shader's RigArm (blends about the joint: no gaps, no stretching; the hand rigid).
//
// The animation keeps the legs, hips, torso and head; ragdolls (staggers, falls, deaths) keep their own paths.

#pragma once

#include "q_defs.h"
#include "render.h"
#include "gl_model.h"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "Zancle/Container/Vector.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::agarms
{

inline constexpr int numBones  = 6;  // right upper arm, forearm, hand; left upper arm, forearm, hand
inline constexpr int blockRows = 26; // the instance's arm rows after its bones' kicks (vr_animsmooth.cpp, RigArm)

// What a model's rig tells (vr_hitreact.cpp's armed rig row for it).
struct Spec
{
    int       kind{0};          // its row (0 the grunt, 1 the enforcer)
    int       upper[2]{-1, -1}; // the rig's bones, right then left
    int       fore[2]{-1, -1};
    int       chest{-1};
    glm::quat gunRot{1.f, 0.f, 0.f, 0.f};   // the rest pose's gun (x its barrel, z up): the hands' grip frames' turn
    glm::vec3 gunRear{0.f}, gunMuzzle{0.f}; // ... its rear and muzzle (a sword's pommel, tip; restFist's held weapon)
    // Each hand's grip frame's turn (right, left): gunRot, or a frame carried from another row's model through the
    // hands' shared vertices (ArmedRig::handFrom: AD's death guard and crossbow knight, one body; adrigs)
    glm::quat gripRot[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}};
    bool (*isGun)(const void* row, int v){nullptr}; // its hidden gun's vertices (never an arm's)
    const void* row{nullptr};
    float torsoSides{1.f};  // its torso proxy's sides fitted from this share of the chest from the waist (agbody::of)
    float torsoWide{0.f};   // ... and at most this wide (units; 0: as fitted)
    float twistShare{0.5f}; // the hand's twist about the forearm the forearm takes (the rest at the wrist)
    float wristMore{0.f};   // degrees its wrist may bend past vr_agarms_wrist_most
    // Its goals retargeted to another body's arms (ArmedRig::armsRef; adrigs2): each weapon hold moved so each arm's
    // elbow bends as that body's arm would bend for the same goal from its shoulder refS (this model's rest space; its
    // upper arm refLu, forearm refLf). refLu 0: none.
    glm::vec3 refS[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float     refLu[2]{0.f, 0.f};
    float     refLf[2]{0.f, 0.f};
};

inline constexpr int maxTrials = 3; // (rigsolve4: Targets::trials)

// A hand's goal: where its grip frame goes (model space), or a point it reaches for.
enum class Goal : int
{
    None  = 0, // hanging free by its side
    Frame = 1, // its grip frame to `frame` (a weapon's, a second grip's)
    Point = 2, // its grip to `frame.pos`, the fist pointing from its shoulder (a punch, a guard)
};

struct Targets
{
    Goal           goal[2]{Goal::None, Goal::None};
    rigpose::Rigid weapon[2];     // Frame: the weapon's entity frame wanted (model space); Point: .pos the fist's point
    rigpose::Rigid offset[2];     // Frame: the hand's grip frame to its weapon's (the Grip Editor's offsets)
    bool           second{false}; // the off hand on the right weapon's second grip (its first Grip hotspot):
    rigpose::Rigid secondAt;      // ... its grip frame there, in the right weapon's frame
    bool           cup{false};    // the off hand under and round the right hand (a Cup hotspot)
    // The pose keys' off hand (agpose GripPos/GripTurn, LPos/LTurn; agent/offhand), when `offKeyed`: on the right
    // weapon (its second grip, a cup) its grip frame moved by gripOff.pos and turned by gripOff.rot about its grip
    // point, both in the weapon's frame; hanging free, its grip frame moved by freeOff.pos and turned by freeOff.rot
    // about its grip point (model space). Not keyed: as before, exactly.
    bool           offKeyed{false};
    rigpose::Rigid gripOff;
    rigpose::Rigid freeOff;
    // The off hand reaching a Point goal (its own target) turned at the wrist, about its grip point (model space; laid on as
    // solved): the dazzle shield's bare hand (QC VR_AGP_Shield, the free hand's turn in the off-hand block). Identity: none.
    glm::quat pointTurn{1.f, 0.f, 0.f, 0.f};
    // The pose key's Off Hand On the Gun (agpose::OffGun, chosen; QC's off-hand block): with the second grip out of
    // reach (a take's lowest, a gun pushed out) the off hand cups the right hand instead of letting go.
    bool keyGun{false};
    bool reaching{
        false}; // the right hand reaching for a weapon lying (QC VR_AGP_REACH): eased in as it nears (vr_agarms_reach_ease)
    glm::vec3 pole[2]{glm::vec3{0.f},
                      glm::vec3{0.f}}; // an elbow's pole wanted (model space; its length the share): a strike's (agent/agstrike)
    // The Rig Studio's animations (vr_rigseq.cpp): a hand's motion (rest -> now: its forearm bone's) given, its goal's
    // place ignored (its weapon still drawn on it as the goal holds it); the arm's IK onto it as onto any goal.
    bool           fk[2]{false, false};
    rigpose::Rigid fkHand[2];
    // The IK stretch (agpose::stretch of its kind and pose class; QC sends it): how far both arms may lengthen to reach
    // their goals (1 none). Eased per entity (stretchEase): a change of class never pops.
    float stretch{1.f};
    // The gun hand's weapon frame kept past its wrist's comfort (the aim before the wrist's most; vr_agrunt_dazzle_aim_wrist):
    // the dazzle shield up, its gun aimed at its target (archive/ROUND26.md "dazzle6"). False: as before.
    bool aimHold{false};
    // (rigsolve4) The Rig Studio's Use grip N (filled only while it wants notes; the game never): the gun's other
    // two-handed hotspots (`trialNth`, 1..), each one's grip frame in the right weapon's frame as `secondAt` is, tried
    // as the second grip is tried: Placed::trial*. `trialOff`: the pose keys' grip offset there, in place of `gripOff`
    // (a key's offset is its hotspot's own: vr_agoffgrip.hpp).
    int            trials{0};
    int            trialNth[maxTrials]{0, 0, 0};
    rigpose::Rigid trialAt[maxTrials];
    rigpose::Rigid trialOff[maxTrials];
    // A strike's pose (the server's swing, punch or shove: hitreact's apBody, not a take's bend): its hands' goals are
    // the blow's own path, the one the hit reads, so they are followed as they come: no jump ease is started on
    // them (a blow's start and stop are as sharp as a jump: eased, the drawn blade trailed the hit by up to 20 units;
    // ROUND28 "swings4"). An ease already under way runs out. And the right weapon's turn is kept past the wrist's most
    // (no turn back towards the forearm: the drawn blade's line is the goal's).
    bool strike{false};
};

// Where the hands put their weapons (model space): drawn there.
struct Placed
{
    bool           on[2]{false, false};
    rigpose::Rigid weapon[2];
    bool           held2{false}; // the off hand on the second grip (else free)
    float          slid{0.f};    // ... slid back along the weapon from it, out of its reach (units)
    bool cupped{false}; // the off hand cupping the right hand (a Cup, or the key's On the Gun past the second grip's reach)
    // The arms as solved (model space; the Pose Studio's handles): each hand's grip frame, elbow and shoulder; the chest.
    rigpose::Rigid hand[2];
    glm::vec3      elbow[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3      shoulder[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    rigpose::Rigid chest;
    // What held each hand off its goal this frame (the Pose Studio names it): its wrist brought into reach (units), its
    // hand pushed out of the body (units), turned back at its wrist's most (degrees); its elbow off its pole (degrees)
    // and why (Limit).
    float reach[2]{0.f, 0.f};
    float limited[2]{0.f, 0.f}; // (rigauto1b: of reach, the wrist brought towards its shoulder's cone, and turned
    float cleared[2]{0.f, 0.f}; // ... out of the torso, units; the rest its arm's length)
    float tooNear[2]{0.f, 0.f}; // (rigsolve3: of reach, the wrist moved OUT: nearer its shoulder than its elbow
                                // folds, elbowMost; the AD kinds' forearms are 1.7 times their upper arms)
    float grip2Reach{0.f}; // (rigauto1b: the off hand's try on its second grip: its reach, a share of its arm, and its
    float grip2Bend{0.f};  // ... wrist's bend, degrees; what takes or lets go the grip; 0 none tried)
    bool  grip2Easing{false}; // (rigauto1b: ... held or let go other than it would be now: in its dwell or its ease)
    bool  grip2Keep{false};   // (rigsolve3: ... the try would keep a grip already held: within its limits and slack)
    bool  grip2Fresh{false};  // (rigsolve: ... the try would take the grip anew: within its limits with none of the
                              // slack a grip already held is kept by; held2 and not this: held by that slack alone)
    // (rigsolve: the off hand's grip frame as asked on its second grip: the hotspot and the pose keys' offset, before
    // the slide back along the gun; `hand[1]` is there unless something held it off. Off: no second grip tried)
    bool           grip2GoalOn{false};
    rigpose::Rigid grip2Goal;
    // (rigsolve4: Targets::trials, each other hotspot tried from the arm as it stands: would the hand take it anew,
    // `trialTake`: within its reach once slid back `trialSlid` units along the gun, its wrist within its limit; and the
    // arm's solve there: its wrist brought in `trialReach` units, the hand turned back `trialWrist` degrees)
    int   trials{0};
    int   trialNth[maxTrials]{0, 0, 0};
    bool  trialTake[maxTrials]{false, false, false};
    float trialSlid[maxTrials]{0.f, 0.f, 0.f};
    float trialReach[maxTrials]{0.f, 0.f, 0.f};
    float trialWrist[maxTrials]{0.f, 0.f, 0.f};
    float pushed[2]{0.f, 0.f};
    float easing[2]{0.f, 0.f};   // (the jump ease's share of each hand's place still its old one: 0 none)
    float rigMoved[2]{0.f, 0.f}; // (how far the authored rig's arms, laid on within its joints' limits, moved each
                                 // weapon's grip off the solved hand's, units: rig2::liveArmed)
    float wrist[2]{0.f, 0.f};
    float poleOff[2]{0.f, 0.f};
    int   poleWhy[2]{0, 0};
    int   skinRetry[2]{0, 0}; // (skinretry: the natural solve's retry with the inner skin weighed: 0 none, 1 the first
                              // elbow kept, 2 the retry's taken)
    glm::vec3 clavicle[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each clavicle's pivot (model space; vr_agarms_clavicle)
    // The arm's bones as solved (rest -> now, model space): its upper arm, forearm and hand (the authored rig's arms
    // are laid on these within its limits: vr_rig2_game.cpp).
    rigpose::Rigid upperM[2], foreM[2], handM[2];
    glm::vec3 wristAt[2]{glm::vec3{0.f},
                         glm::vec3{0.f}}; // each wrist as solved (model space): the dazzle shield's head clearance turns the hand about it
    // The IK stretch used by each arm (its upper arm and forearm lengthened alike; 1 none: in reach) and the most it
    // could (Targets::stretch eased). The bones above take the rest joints to the stretched ones: the upper arm the
    // shoulder (its elbow at the stretched length along it), the forearm the elbow, the hand the wrist.
    float stretch[2]{1.f, 1.f};
    float stretchMost{1.f};
    // The arm retarget's (Spec::refLu, retarget2; vr_adrigs_test prints them): each elbow's angle wanted (the reference
    // arm's, shoulder-elbow-grip, degrees; 0 none), its own before the move, and how far the weapon hold moved (units).
    float retargetWant[2]{0.f, 0.f};
    float retargetFrom[2]{0.f, 0.f};
    float retargetMoved{0.f};
};

// The Rig Studio's: an armed model's shoulder whose upper arm is rig bone `bone` (its pivot the shoulder): its side,
// its chest bone, its clavicle's pivot and the shoulder joint (rest), the shoulder's cone's axis (rest chest space),
// the limits (degrees) and whether the IK keeps them. False: not an armed model's upper arm (or its skin not made yet).
struct ShoulderInfo
{
    int       side{0};
    int       chest{-1};
    glm::vec3 clavicle{0.f}, shoulder{0.f}, axis{0.f, 0.f, -1.f};
    float     cone{0.f}, twist{0.f};
    bool      on{false};
};
bool shoulderLimits(const qmodel_t* model, int bone, ShoulderInfo& out);

// Placed::poleWhy: the cost that most held an elbow off its pole.
enum Limit : int
{
    LimitNone = 0,
    LimitWrist,    // its wrist's comfort (the hand's turn on the forearm)
    LimitBody,     // the body's proxies (vr_agarms_body)
    LimitShoulder, // up past its shoulder, in across its chest
    LimitRate,     // vr_agarms_elbow_rate: still swinging there
    LimitJoint,    // vr_agarms_limits: its shoulder's cone and twist
};

// The rest data's fourth row for vertex `v` (vr_animsmooth.cpp, SmoothRest): x its chain (0 none; 1 + side * 4 + bone +
// its blend to the next bone), y its share of the body as animated, z its rest normal (packed), w its arm rows' offset
// from the bones' first. False: no arm skin on this model (all zero).
bool restRow(const qmodel_t* model, const aliashdr_t* hdr, const ragdoll::Rig& rig, const Spec& spec, int v, glm::vec4& out);

// relinkArms: `e`'s arms solved now onto `t` (posed: its bones as drawn; kick: their hit reactions, or null), its
// weapons drawn on its hands. False: no skin (then the old way).
bool solve(const entity_t*       e,
           const aliashdr_t*     hdr,
           const ragdoll::Rig&   rig,
           const Spec&           spec,
           const rigpose::Rigid* posed,
           const rigpose::Rigid* kick,
           const Targets&        t,
           Placed&               out);

// vr_agarms_jobs: a frame's solves on the job threads, all on the main thread but the solves themselves. batchBegin,
// then for each armed humanoid batchQueue (its state gathered now; `posed` and `kick` kept by the caller until it is
// taken): a ticket, or -1 (solve it in place now: batching off, a debug mode, the batch full); batchRun runs every
// queued solve (on the pool); batchTake each ticket's result (solve's: false none), in any order; batchEnd. The results
// are the same as solve's, bit for bit.
void              batchBegin();
[[nodiscard]] int batchQueue(const entity_t*       e,
                             const aliashdr_t*     hdr,
                             const ragdoll::Rig&   rig,
                             const Spec&           spec,
                             const rigpose::Rigid* posed,
                             const rigpose::Rigid* kick,
                             const Targets&        t);
void              batchRun();
bool              batchTake(int ticket, Placed& out);
void              batchEnd();

// vr_agarms_lod (Graphics > Performance): instead of solve, `e`'s last solve reused this frame (true; `out` placed as
// solve's) when it is far (past vr_agarms_lod_near from the view) and not its turn: solved every vr_agarms_lod_far
// frames in the eyes' views (vr_agarms_lod_margin round them), every vr_agarms_lod_unseen out of them. Its arms ride
// its chest as drawn now, a held weapon its target (its turn the server's: the shots' drawn line) with its hand. False
// (solve it): near, `exact` (a hit reaction, the studios' subject), measured (the glitch finder, the Live tape, ik
// tags), its targets' shape changed (a hand taking or letting go), never solved, or its turn.
bool lodReuse(const entity_t*       e,
              const aliashdr_t*     hdr,
              const ragdoll::Rig&   rig,
              const Spec&           spec,
              const rigpose::Rigid* posed,
              const rigpose::Rigid* kick,
              const Targets&        t,
              bool                  exact,
              Placed&               out);

// Whether `e` is drawn with posed arms now (solved this frame, or easing back to its animation's).
[[nodiscard]] bool active(const entity_t* e);

// Entity `num`'s drawn hand `side` (0 right; its middle) less its head's middle, as last solved (model space: x
// forward, y left, z up), and the host frame it was solved in. False: never solved, or its rig has no head (QC test 90:
// weapondrawnpose(e, side, 29)).
bool drawnHandFromHead(int num, int side, glm::vec3& out, int& frame);
// ... its head's middle then (model space). False: as above.
bool drawnHead(int num, glm::vec3& out);

// A ragdoll made of `num` (vr_box3d_ragdoll.cpp createRagdoll): rig bone `bone`'s frame (as ragdoll::bonePose's: `rot`,
// `pos` given its frame's, model units) moved to where its posed arms were last drawn (an upper arm, a forearm, a hand:
// on its weapons, not the animation's), eased as they were. False (left as given): not one of them, or not posed lately.
bool drawnArmBone(int num, const qmodel_t* model, const ragdoll::Rig& rig, int bone, glm::quat& rot, glm::vec3& pos);

// That ragdoll's hand `side` (0 right) on its forearm as it was drawn when the ragdoll was made (rest model space; a
// rig with no hand bone: its weapon is drawn by it on the forearm, vr_hitreact.cpp ragdollProps). False: none.
bool ragdollWrist(int num, const qmodel_t* model, int side, rigpose::Rigid& out);


// kickInstance: `e`'s arm rows (blockRows, the poses' units), its model's skin's. False: none (its rest data has no skin).
bool rows(const entity_t* e, const aliashdr_t* hdr, glm::vec4* out);

// A ragdoll's weapon on its hand (a stagger, a fall): its hand's grip frame (rest, model units) and the rig bone its
// hand is on. False: none.
bool ragdollGrip(const qmodel_t* model, int side, rigpose::Rigid& grip, int& bone);

// The disarm volumes' (vr_disarmhull.cpp): arm `side`'s vertices (the model's) by part, as its skin weighs them on its
// chain (0 the upper arm, 1 the forearm, 2 the hand): part 0 its hand (from halfway through the wrist's blend on), 1
// its forearm (nearer the forearm's line than the upper arm's, up to the wholly hand's: the two overlap at the wrist),
// 2 its upper arm's top (the tests: in neither). False: no skin made yet.
bool armPart(const qmodel_t* model, int side, int part, const za::Vector<int>*& verts);

// vr_agrunt_ragweapon_check: hand `side`'s vertices (wholly its hand's), the model's rest places (every vertex's) and
// the hand's grip frame at rest (model units), as the posed arms hold a weapon in it. False: none.
bool handSkin(const qmodel_t*               model,
              int                           side,
              const za::Vector<int>*&       verts,
              const za::Vector<glm::vec3>*& rest,
              rigpose::Rigid&               grip);

// vr_agrunt_grip_fit: kind `kind`'s hand `side` at rest (its model's skin, made once one was drawn): its own frame (x
// from the wrist to the hand's middle, y its elbow's hinge square to that) and its grip frame's turn (the rest
// weapon's), model space. False: no such kind drawn yet.
bool restHand(int kind, int side, glm::quat& hand, glm::quat& grip);
// vr_aggrip_handframe (rigauto4): kind `kind`'s hand `side` closed at rest as a fist: its grip frame (restHand's) in
// its fist's frame (x from the wrist to the hand's middle, z the fist's hole toward the thumb: the hand's vertices'
// widest spread square to x, so the forearm's rest twist and the fist's close are in it; y = z x x; both at the hand's
// middle) and the hand's length (twice wrist to middle, units). False: no such kind drawn yet.
bool restFist(int kind, int side, rigpose::Rigid& gripInFist, float& handLen);

// vr_agrunt_ik_err with vr_agarms 1: the arm numbers under vr_agrunt_ik_tag.
void clearErr();
void printErr();
// Tag `tag`'s reach numbers since the last clearErr (adposekind's key check): the right and left hands' grips most off
// their goals and the off hand most off its second grip (units); `by` (two, may be null): each most's way, where the
// wrist was brought less its goal (model space); false: nothing counted under it.
bool reachErr(int tag, float& missR, float& missL, float& second, glm::vec3* by = nullptr);

void registerCommands();
// The models' skins and the entities' arms forgotten (a rig file reloaded: rig2::latch; made again as drawn).
void resetModels();
// vr_armjitter_old (the arms' motion test's before: vr_meleeaudit.hpp, ROUND28 "meleesmooth"): the old ways kept for
// its comparison, by bit: 1 the elbow's place from its samples' parabola alone, 2 the turn out of the torso by its
// deepest vertex alone, 4 the chest's anchor between the lerp's two poses (not as the body is drawn), 8 the turn out
// of the torso taken and dropped at once, 16 the waist a pose turns about at its origin, not where it is drawn
// (meleetell::drawnLag), 32 a strike's hands jump-eased and its weapon turned back at the wrist's most
// (Targets::strike ignored: swingdrawn_test.sh's before, ROUND28 "swings4"), 64 a strike's weapon turned back at
// the wrist's most alone (its hands not eased: the wrist strips' before, ROUND28 "swings5"). 0: as shipped.
#ifndef QVR_NO_TESTS
void              setOldWays(int bits);
[[nodiscard]] int oldWays();
#else
[[nodiscard]] constexpr int oldWays()
{
    return 0;
}
#endif
// vr_agarms_hash: an ARMPOSE message's bytes as read (vr_client.cpp)
void hashMessage(const void* bytes, int n);

// The Pose Studio's Live tape (vr_poselive.hpp): `ent`'s state here (its eases, its last frame's) as bytes, its length
// returned (0: none); and put back (a length of 0: dropped).
inline constexpr int stateBytes = 1024;
int                  saveState(int ent, unsigned char* out);
void                 loadState(int ent, const unsigned char* in, int len);
// The studios (rigsolve3): `ent`'s second grip taken as held, its dwell begun: a key arrived at holding, as the
// game's humanoid comes to it from its Carry or Aim (kept from there if Placed::grip2Keep, else let go again).
void secondTake(int ent);

} // namespace qvr::agarms
