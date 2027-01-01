#pragma once

// vr_hitreact_internal.hpp -- what vr_hitreact.cpp (see vr_hitreact.hpp) shares with its parts, vr_hitreact_arms.cpp
// (the armed monsters' arm poses placed on their drawn bodies) and vr_hitreact_skin.cpp (relinkSkinned: their arms
// posed by vr_agarms and their weapons drawn on their hands). Internal: included by those three alone. What was the
// file's anonymous namespace and more than one of them uses is namespace hitreact_detail: its types, constants and
// the armed monsters' table here, its functions and state declared here and defined in the file that owns them.

#include "vr_agarms.hpp"
#include "vr_agstance.hpp"
#include "vr_arm_models.hpp"
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "protocol.h"
#include "render.h"
#include "gl_model.h"
#include "vr_modelmetadata.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "vr_rig2.hpp"
#include "vr_rig2_armed.hpp"


#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Base/Strcmp.hpp"


using namespace qvr;

namespace hitreact_detail
{

// vr_hitreact.cpp
[[nodiscard]] glm::vec3      drawnOrigin(const entity_t* e, float* yawDeg);
rigpose::Rigid               composeRigid(const rigpose::Rigid& a, const rigpose::Rigid& b);
[[nodiscard]] rigpose::Rigid gripRigid(int kind, int slot, int hand);
// Row `a`'s grip (gripRigid of its own kind; a row that takes another kind's keys, AD's knights: that kind's changes
// from its shipped grips, on their own zero default, so the Pose Studio's Grips tab moves them as it moves the knight).
[[nodiscard]] rigpose::Rigid gripRigidOf(const ArmedRig* a, int slot, int hand);
[[nodiscard]] bool           lowCarry(const agarms::Targets& t);
void                placeProp(entity_t& p, const entity_t* e, const rigpose::Rigid& w, const rigpose::Rigid* kick);
[[nodiscard]] bool  heldProp(int num);
[[nodiscard]] float viewDistance(const entity_t* e);
[[nodiscard]] bool  placeable(const rigpose::Rigid& w);

// ---------------------------------------------------------------------------------------------------------------------
// Armed monsters' arms on their weapon (armsWanted; QC vr_armedgrunt.qc, vr_armedmon.qc)

constexpr int heldEffect = 128; // QC VR_AG_EF_HELD: a weapon in a monster's hand

[[nodiscard]] inline glm::vec3 toWorld(const entity_t* e, const glm::vec3& local)
{
    float           yawDeg = 0.f;
    const glm::vec3 o      = drawnOrigin(e, &yawDeg);
    const float     yaw    = yawDeg * (3.14159265f / 180.f);
    const float     c = za::cos(yaw), s = za::sin(yaw);
    const glm::vec3 d = local * za::max(ENTSCALE_DECODE(e->scale), 0.01f);
    return o + glm::vec3{c * d.x - s * d.y, s * d.x + c * d.y, d.z};
}

// ---------------------------------------------------------------------------------------------------------------------
// Armed grunts' arm poses (QVR_SVC_ARMPOSE, QC VR_AG_SendPose; archive/ROUND22.md, "Armed grunts: presentation"): where the server
// wants its hands and its weapon, relative to its drawn body and its drawn right hand, every server frame. The client puts
// them on the body as drawn now (its step lerp, its poses' lerp), between the last two messages: the weapon drawn there
// (the held entity's origin and angles replaced after the relink; the server's own is for the game) and the hands on it.

constexpr int maxArmPoses = rigpose::maxArmedPosed; // (more than are drawn at once; one drawn takes an undrawn one's slot: armPoseOf)
constexpr double armPoseStale = 0.3;                // seconds without a message: back to finding its weapon by its hand
constexpr int    apLeft       = 2; // the left hand to its own target (else on the weapon's second grip, or free)
constexpr int    apLeftFree   = 4; // ... the left as the animation has it
constexpr int    apLeftWeapon = 8; // ... the left holding its own weapon at its target (dual wielding: propL, its turn)
constexpr int apAnchor = 64; // vr_agarms: wr and wl weigh its chest's anchor vertex as drawn, not its hands (QC VR_AGP_ANCHOR)
constexpr int apBody  = 32; // its body's turns in a strike follow (torso, elbows: bodyTurn)
constexpr int apFixed = 1;  // ... its hands' targets not turned with them (a take's bend: QC VR_AGP_FIXED)
constexpr int apReach = 128; // vr_agarms: the right hand reaching for a weapon lying (none sent): its grip to fw, up (QC VR_AGP_REACH)
constexpr int apTwo = 16; // the Weapon Holds' two-handed hold: a weapon with no second grip cupped (QC VR_AGP_TWO);
                          // apLeftFree its one-handed (VR_AGP_FREE)
constexpr float handEase = 0.04f; // seconds: the animation's hand followed so (its jumps smoothed)

struct ArmPoseMsg
{
    double    t{-1.0}; // cl.mtime[0] it came with
    int       prop{0};
    int       flags{0};
    float     wr{1.f}; // the right hand's target: wr * the drawn right hand + v (its body's space, units)
    glm::vec3 v{0.f};
    glm::vec3 fwB{1.f, 0.f, 0.f}, upB{0.f, 0.f, 1.f}; // the weapon's turn in its body's space,
    glm::vec3 fwG{1.f, 0.f, 0.f}, upG{0.f, 0.f, 1.f}; // ... in its drawn rifle line's,
    float     wo{1.f};                                // ... the second's share
    float     wl{0.f};                                // the left hand's target: wl * the drawn left hand + vl
    glm::vec3 vl{0.f};
    int       propL{0}; // apLeftWeapon: the left hand's weapon, its turn in its body's space
    glm::vec3 fwL{1.f, 0.f, 0.f}, upL{0.f, 0.f, 1.f};
    glm::vec3 torso{0.f};               // apBody: its torso's turn in a strike (yaw, pitch, roll; degrees)
    glm::vec3 elbowR{0.f}, elbowL{0.f}; // ... its elbows' poles (its body's space; their length the share)
    glm::vec3 waist{0.f};               // ... the point QC turned its targets about (its body's space, units)
    float     take{0.f};                // apFixed: a take's weight (vr_aglegs: 0 standing .. 1 at its lowest)
    int       takeSide{0};              // ... its reaching hand (0 right, 1 left)
    // The pose keys' off hand (QC's off-hand block, told by apLeftFree and apTwo both set: agpose GripPos/GripTurn,
    // LPos/LTurn): its grip on the right weapon moved and turned (the weapon's frame), the free hand's (its body's space).
    bool offKeyed{false};
    bool keyGun{false}; // its key's Off Hand On the Gun (the block's 32): cupped even with a pistol carried low
    unsigned char gripNth{0}; // riggrip: its off hand's two-handed hotspot (the block's 128; 0: the first, view::secondGripAt)
    bool shield{
        false}; // the dazzle shield up (the block's 64, the engine's writer): its weapons kept out of its drawn head (headClear*)
    glm::vec3 gripPos{0.f}, gripTurn{0.f};
    glm::vec3 freePos{0.f}, freeTurn{0.f};
    float     stretch{1.f}; // its kind and class's IK stretch (agpose::stretch; the block's 16)
    bool      look{false};  // agpose: its head looks at its enemy, this far left and up of its body's front (degrees)
    float     lookYaw{0.f}, lookPitch{0.f};
    agstance::Stance stance; // what its body does under its arms (vr_agstance.hpp)
};

struct ArmPose
{
    int        ent{0};
    ArmPoseMsg prev, cur;
    int        frame{-1}; // host_framecount its targets were placed on
    int        prop{0};
    int        flags{0};
    glm::vec3  hand{0.f}; // the animation's right hand, eased (handEase)
    double     handTime{0.0};
    glm::vec3  right{0.f}, left{0.f};                // the hands' targets (model space, units)
    glm::vec3  fw{1.f, 0.f, 0.f}, up{0.f, 0.f, 1.f}; // the weapon's turn (model space)
    int        propL{0};                             // the left hand's weapon (apLeftWeapon), drawn at `left`
    glm::vec3  fwL{1.f, 0.f, 0.f}, upL{0.f, 0.f, 1.f};
    glm::vec3  torso{0.f}; // its torso's turn now (degrees: bodyTurn), its elbows' poles
    glm::vec3  elbowR{0.f}, elbowL{0.f};
    glm::vec3  waist{0.f};       // (model space: the message's over its scale)
    glm::vec3  anchorAt{0.f};    // vr_agarms: its chest's anchor as the frames draw it (model space; apAnchor),
    float      wr{0.f}, wl{0.f}; // ... its weight in the right and left targets (the upper body moves them with it)
    float      take{0.f};        // a take's weight, its reaching hand (vr_aglegs)
    int        takeSide{0};
    bool       offKeyed{false}; // the pose keys' off hand (ArmPoseMsg's; the free hand's in model space)
    bool       keyGun{false};   // its key's Off Hand On the Gun (ArmPoseMsg's; in offKeyed's padding)
    unsigned char gripNth{0}; // riggrip: its off hand's two-handed hotspot (ArmPoseMsg's; 0 the first; in the padding too)
    glm::vec3 gripPos{0.f}, gripTurn{0.f}, freePos{0.f}, freeTurn{0.f};
    float     stretch{1.f};                         // its IK stretch (ArmPoseMsg's: the arms' Targets::stretch)
    float lookW{0.f}, lookYaw{0.f}, lookPitch{0.f}; // its head's look, eased (headLook): its share, its way (degrees)
    agstance::Stance stance;
    // vr_agholds_report: as its arms were last solved (vr_agarms): its kind, its weapon's slot, its off hand's goal (0
    // free, 1 the second grip, 2 cupping the right hand, 3 its own point, 4 its own weapon), the grip held, its point
    // (the weapon's frame, units).
    int       seenFrame{-1};
    int       seenKind{-1};
    int       seenSlot{-1};
    int       seenLeft{0};
    bool      seenHeld2{false};
    glm::vec3 seenSecond{0.f};
};

// vr_agholds_report's agpole lines (outside ArmPose: the Live tape keeps it whole): per arm pose slot, as its arms were
// last solved, each hand's grip and the right weapon as placed (model space).
struct ArmSeen
{
    glm::vec3 hand[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 elbow[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // (model space, as solved: vr_agholds_report's agarm lines)
    glm::vec3 shoulder[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::quat handRot[2]{glm::quat{1.f, 0.f, 0.f, 0.f},
                         glm::quat{1.f, 0.f, 0.f, 0.f}}; // (each hand's grip frame's turn, model space)
    rigpose::Rigid weapon;
    float retargetWant[2]{0.f, 0.f}, retargetFrom[2]{0.f, 0.f}; // (agarms::Placed's: the arm retarget, retarget2)
    float retargetMoved{0.f};
};

struct ArmPoses
{
    ArmPose slots[maxArmPoses];
    int dropped{0}; // vr_agrunt_ik_err: messages that found no slot (that humanoid's arms unposed), since it last printed
    int evicted{0}; // ... slots taken from a humanoid not drawn now for one that is
};
void            forgetDrawnTurns();   // the weapons as drawn lately (vr_hitreact.cpp), with the client's world
extern ArmPoses armPoses;             // (vr_hitreact_arms.cpp)
extern ArmSeen  armSeen[maxArmPoses]; // (vr_hitreact_arms.cpp; armPoses.slots' by index)

// Seat-shared arm poses (splitscreen, armedarms): per arm pose slot, its arms as the first seat to draw it this frame posed them
// (relinkSkinnedEnd): the host frame, that seat, its inputs' signature (relinkArms' poseSig), each weapon's place on its
// hands (model space, as placeProp took it). A later seat drawing it from the same inputs places its weapons from these.
struct ArmShared
{
    int                kind{-1}, slot{-1}, slotL{-1}; // selection still uses the receiving view's own distance
    int                frame{-1};
    int                seat{-1};
    unsigned long long sig{0};
    bool               on[2]{false, false};
    rigpose::Rigid     weapon[2];
    int                sharedFrame{-1}; // (the host frame a later seat last took it: vr_agarms_seat_test)
};
extern ArmShared armShared[maxArmPoses]; // (vr_hitreact_arms.cpp; armPoses.slots' by index)
// ... how many were posed and noted for the other seats, how many seats' passes took a pose shared (relinkShared), and
// how many found one noted this frame by another seat but not alike (posed again): vr_agarms_seat_test's counts.
struct ArmShareCount
{
    int noted{0}, shared{0}, unlike{0};
};
extern ArmShareCount armShareCount; // (vr_hitreact_arms.cpp)

// vr_agrunt_ik_err's ragdoll numbers (ragdollProps): the server's placing of a ragdoll's weapons against its drawn hand.
struct RagErr
{
    int   n{0};
    float offMax{0.f}, offSum{0.f}, turnMax{0.f};
    float propFar{0.f}; // vr_agarms: a held weapon drawn this far from its holder's origin, most (units)
};
extern RagErr ragErr; // (vr_hitreact.cpp)

// vr_hitreact_arms.cpp
[[nodiscard]] ArmPose*  armPoseOf(int ent, bool make);
void                    drawnPoses(const entity_t* e, const aliashdr_t* hdr, int& pose1, int& pose2, float& blend);
[[nodiscard]] glm::vec3 weaponAngles(const glm::vec3& fw, const glm::vec3& up);
[[nodiscard]] glm::vec3 turnYaw(float yawDeg, const glm::vec3& d);
void layOnChest(const ragdoll::Rig& rig, int chest, const rigpose::Rigid& corr, rigpose::Rigid* bones);
bool placeArmPose(const entity_t* e, const aliashdr_t* hdr, int pose1, int pose2, float blend, ArmPose& s);
[[nodiscard]] const ArmPose* armPoseNow(const entity_t* e);
bool bodyTurn(const ragdoll::Rig& rig, const rigpose::Rigid* posed, const ArmPose& s, rigpose::Rigid* out);
bool headLook(const ragdoll::Rig& rig, const rigpose::Rigid* posed, const ArmPose& s, rigpose::Rigid* out);
using rigpose::fitRigid; // (vr_rigpose.hpp)
[[nodiscard]] rigpose::Rigid inverseRigid(const rigpose::Rigid& a);
void                         handFrames_f(); // vr_agarms_handframes (adrigs)

// vr_hitreact_skin.cpp
// One candidate set on the stack of the view controlling the grip editor.
struct GripTarget
{
    int   kind{-1}, slot{-1}, slotL{-1};
    float distance{1e30f};
    void  consider(const entity_t* e, int modelKind, int mainSlot, int offSlot);
};
void relinkSkinned(const ArmPose& s, const entity_t* e, const aliashdr_t* hdr, int pose1, int pose2, float blend, GripTarget* target);
// relinkSkinned in two (the arms' jobs): its bones and targets up to the arms' solve (Begin: false nothing more; with
// `batch` its solve queued, agarms::batchQueue), then the rest with its result (End, after agarms::batchRun).
struct SkinWork
{
    const ArmPose*      s{nullptr};
    const entity_t*     e{nullptr};
    const aliashdr_t*   hdr{nullptr};
    int                 pose1{0}, pose2{0};
    float               blend{0.f};
    const ragdoll::Rig* rig{nullptr};
    agarms::Spec        spec;
    rigpose::Rigid      posed[ragdoll::maxBones];
    rigpose::Rigid      kick[ragdoll::maxBones];
    bool                kicked{false}, layerArms{false}, hasR{false};
    int                 kind{0}, slot{-1}, slotL{-1}; // (kind: the pose keys' and grips', armedPoseKind)
    int                 row{-1};                      // (its armedRigs row)
    glm::vec3           secondPoint{0.f};
    agarms::Targets     t;
    agarms::Placed      placed;
    int                 ticket{-1};   // (agarms::batchQueue's; -1 solved already)
    bool                rec{false};   // (the Pose Studio's Live tape recording it: poselive::recorded after End)
    unsigned long long  sig{0};       // (seat-shared poses: relinkArms' poseSig, noted in armShared by End)
    bool                share{false}; // ... noted (relinkArms' main path only)
    int                 seat{0};      // (the seat posing it: relinkArms')
    rig2::ArmedPose     drawn;        // its bones as drawn on the authored rig
};
// The entity's share of drawing it on the authored rig (rig2::armedBegin; main thread). False: not on one.
bool relinkSkinnedDrawBegin(SkinWork& w);
bool relinkSkinnedBegin(const ArmPose&    s,
                        const entity_t*   e,
                        const aliashdr_t* hdr,
                        int               pose1,
                        int               pose2,
                        float             blend,
                        SkinWork&         w,
                        bool              batch);
void relinkSkinnedEnd(SkinWork& w, GripTarget* target);
// Seat-shared arm poses: the inputs `e`'s arms are posed from in this seat (its model, place, turn, scale, drawn frames,
// the client time, its pose message's time, flags and weapons), hashed: the seats' alike when they see it alike.
[[nodiscard]] unsigned long long poseSig(const ArmPose& s, const entity_t* e, int pose1, int pose2, float blend);
// ... `e`'s weapons placed in this seat from its arms as another seat posed them this frame from the same inputs
// (`sig`): true (nothing else to do: its drawn arms are the frame's, by its number), false (pose it here: none shared,
// the setting off, inputs not alike, or measured: the studios, the Live tape, the IK debug). `seat`: this seat.
[[nodiscard]] bool relinkShared(int seat, const ArmPose& s, const entity_t* e, unsigned long long sig, GripTarget* target);

} // namespace hitreact_detail

using namespace ::hitreact_detail;
