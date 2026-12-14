// vr_avatar.hpp -- the player's skinned body (progs/vrbody.md5mesh, from
// Misc/quakevr/make_vrbody.py), posed each frame by inverse kinematics from the head and the
// drawn hands: the spine follows the head (crouching bends the legs and the back), the
// shoulders rise and swing when reaching, and the arms are two-bone chains to the wrists, with
// the elbows placed by heuristics after Parger et al., "Human upper-body inverse kinematics for
// increased embodiment in consumer-grade virtual reality" (VRST 2018). Legs, optionally, stand
// planted under the body, stepping round as it turns, and walk as the player moves; in water they
// wade, and swimming they trail behind and kick where the stick moves the player.
//
// The pose is drawn through the renderer's skeletal (MD5) path, with the entity's own bone
// matrices (VR_AliasBonePoses in r_alias.c) instead of the model's animation.

#pragma once

#include "vr_bodycal.hpp" // bodycal::Arms
#include "vr_bodyaction.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "render.h"
#include "gl_model.h"
#include "vr_hands.hpp"
#include "vr_units.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::seat
{
struct Seat;
}

namespace qvr::avatar
{

struct Frame
{
    glm::vec3 pos{0.f};
    glm::mat3 rot{1.f}; // columns: along the bone (up the spine), side, forward
};

struct Torso
{
    Frame pelvis;
    Frame chest;
    float crouchPose{0.f}; // the crouched pose's share (crouchPoseWeight)
};

// The spine's pose from the head alone (usable before the hands are placed). `crouchPose`: with the crouched pose's
// offsets (vr_body_crouch_*) as deep as the body crouches; off for a reference pose (standing(), the calibration's).
[[nodiscard]] Torso torso(const hands::State& s, bool crouchPose = true, float walkMotion = 1.f);

// (vrbody) Where a headset body's gear point (a holster, a pouch) is: on the body as drawn (`onBody`) while no hand
// is near, so nothing floats off the hips; at its steady spot (`steady`) once a hand is within headsetGearNear units
// of it, eased between from headsetGearFar: the place a hand reaches for holds still, and what is drawn is what is
// grabbed. The same on his own client (Follower) and on every other (Skeleton::gearSteady).
[[nodiscard]] glm::vec3 gearPoint(const glm::vec3& onBody, const glm::vec3& steady, const glm::vec3 hand[2]);
// Where each arm's shoulder joint stands from the head alone, before a hand lifts it (usable before the hands are placed: the
// flatscreen pose stands the hands on these). out[side]: 0 the off hand's, 1 the main hand's, as Skeleton::shoulder.
void restShoulders(const hands::State& s, glm::vec3 out[2]);
// For its scope, the body solved (torso, restShoulders) without flat-screen play's slide in it -- the trunk's lean back about
// the neck, the neck back -- as he crouches at the same eye: the slide's arms posed as crouched, riding the eye
// (flatplay::poseHands, vr_flat_slide_arms; archive/ROUND24.md, "Flat slide: the arms ride the eye"). `on` false: nothing.
struct SlideOff
{
    explicit SlideOff(bool on);
    ~SlideOff()
    {
        end();
    }
    void end(); // the slide back in, before the scope's end
    SlideOff(const SlideOff&)            = delete;
    SlideOff& operator=(const SlideOff&) = delete;

    bool  on{false};
    float sliding{0.f};
    float angle{0.f};
    float gaitAmount{0.f}; // (the walk's share: the trunk still, as crouched still)
};
// Any of the slide in the body's pose now (sliding, or easing out of it).
[[nodiscard]] bool slideIn();

// (terrainik4) Frame-locked clamped vertical torso offset (world units) from terrainDrop + landDip + stairSmooth,
// shared identically by solveTorso, restShoulders, and the flatscreen 1P camera so camera, head, and viewmodel stay locked.
[[nodiscard]] float terrainDropZ();

// (terrainik5) Current avatar IK gait cycle phase (radians) and 0..1 walk/run weight, so flatscreen weapon bob stays
// locked to actual footsteps. Returns false when not actively walking/running on the new gait cycle.
bool gaitBob(float& phaseRad, float& amount);

// V_CalcRefdef: a tool's camera (the ragdoll tool's, the Rig, Weapon, Reload and Death Studios') draws this frame's
// view, from outside the head: his own body drawn with it (VR_AliasBonePosesSerial; gemrev5).
void noteToolCamera();

// The crouched pose's share (vr_body_crouch_*; archive/ROUND21.md, "Crouched pose"): vr_body_crouch_pose_strength times
// the crouch's depth (0 standing, 1 the pelvis at squatting height; vr_body_crouch_preview, 0..1, instead) to the power
// vr_body_crouch_pose_curve. crouchPoseShare(s) solves the torso for it.
[[nodiscard]] float crouchPoseWeight(float depth);
[[nodiscard]] float crouchPoseShare(const hands::State& s);

// `s` standing upright under the same head position, looking straight ahead at the body's yaw.
[[nodiscard]] hands::State standing(const hands::State& s);

// The model's upper arm and forearm (metres of the model, before the body's scale).
void armBones(float& upper, float& fore);

// An arm bone's drawn length (world units) from the model's (`modelLen`: world units at the body's scale): measured
// (`measuredCm` real centimetres; 0: not measured) or the model's times `armLength` (vr_body_arm_length, 0.5..2), the
// tweak (`tweakCm`) on top, at least 5 cm; `cm` the world units of a centimetre. The drawn arms' rule (armLengths) and
// a dead player's ragdoll's (vr_mpavatar.cpp dollRig).
[[nodiscard]] float armBoneLength(float modelLen, float armLength, float measuredCm, float tweakCm, float cm);

// Body Calibration (vr_bodycal.cpp): the chest as the body stands upright under a head (its eyes where `s` has them,
// turned as it has them), facing `yaw`, `eyeHeight` metres tall (the crouch and the lean left out: a seated player's
// chest is upright too). Its axes as Frame's: up the spine, the body's right, forward.
[[nodiscard]] Frame uprightChest(const hands::State& s, float yaw, float eyeHeight);

// The arm model the calibration fits, as the arms are solved (the clavicle's turn about the base of the neck), in the
// chest's frame (forward, left, up; real metres from the chest joint).
struct ShoulderModel
{
    float     scale{1.f};           // the body's scale (eye height / the models')
    glm::vec3 offset{0.f};          // bodycal::shoulderOffset(): back, up, out (metres of the model)
    float     armLength{0.55f};     // the upper arm and forearm (real metres)
    float     upDegrees{25.f};      // bodycal::shoulderRise()
    float     forwardDegrees{20.f}; // bodycal::shoulderSwing()
    bool      calibrated{true};     // the calibrated arms' continuous rise
};
// The shoulder joint of `side` (0 the body's left, 1 its right) with the drawn wrist at `wrist` (the chest's frame).
[[nodiscard]] glm::vec3 shoulderInChest(int side, const glm::vec3& wrist, const ShoulderModel& m);
enum class Part
{
    Pelvis,
    Chest
};

// How a thigh has moved with the legs' animation (walking, stepping, kicking in the water) from
// where it would be with the legs standing still under the body as it now is: a turn about the hip
// joint. `down` is the still thigh's direction, from the hip towards the knee.
struct ThighMotion
{
    glm::vec3 joint{0.f};
    glm::vec3 down{0.f, 0.f, -1.f};
    glm::mat3 turn{1.f};
    // (flatholsterleg) The thigh's turn about the hip joint from where it hangs on the standing body (the bind pose's
    // thigh under the pelvis) to as posed: the crouch's fold and the legs' animation together (`turn` is the latter
    // alone). Flat-screen play's hip holsters ride the thigh by it (vr_body.cpp onTheThigh). Lying down or climbing, as
    // `turn`: the gear stays on the hips by that share.
    glm::mat3 fromStanding{1.f};
    // Sliding's share (flat-screen play): the hips' holsters ride the legs out in front along the floor, the belt's
    // gear (the ammo pouch, on both thighs) does not: it stays on the belt, `turn` times 1 - this.
    float sliding{0.f};
};

// Where points given for the standing body (see standing()) are now, carried by a part as the
// body leans and crouches. The torso is solved (as it is and standing) once, for any number of
// points.
class Follower
{
public:
    // (swimpouch) `untilt` (gearSwimUntilt): degrees of the body's forward pitch taken out of the trunk it carries;
    // `legsLeftOut` (gearSwimLegsOff): the share of the legs' move left out of thigh. 0, 0: the body as drawn.
    explicit Follower(const hands::State& s, float untilt = 0.f, float legsLeftOut = 0.f);

    [[nodiscard]] glm::vec3 operator()(Part part, const glm::vec3& standingPoint) const;

    // (vrbody) The two places operator() goes between for a headset's own gear (gearPoint): `steadySpot` the point on
    // the trunk with the Holsters and Pouches Follow the Sway share of the motion (where a hand finds it), else on the
    // trunk as drawn. Elsewhere (flat-screen play, another's body) both the one trunk.
    [[nodiscard]] glm::vec3 carried(Part part, const glm::vec3& standingPoint, bool steadySpot) const;

    // (tests) The hands gearPoint goes by, in place of the drawn ones.
    void setHands(const glm::vec3& off, const glm::vec3& main)
    {
        hand[0] = off;
        hand[1] = main;
    }

    // The thigh of `side` (0 the body's left, 1 its right) as the legs were last posed (the full
    // body, vr_body_mode 3), carried by the pelvis as it is now. False without posed legs.
    [[nodiscard]] bool thigh(int side, ThighMotion& out) const;

    // The crouched pose's share as the body is now (crouchPoseWeight).
    [[nodiscard]] float crouchPose() const
    {
        return now.crouchPose;
    }

    // (beltgear) How the walk's trunk motion (the hips' turn and stride, the sway) has turned `part` now: a shift given
    // on the body as it stands now (the crouched one: body::crouchShift) turned by it rides the drawn belt. Flat-screen
    // play's own body while crouched; otherwise none (identity).
    [[nodiscard]] const glm::mat3& walkTurn(Part part) const
    {
        return walk[part == Part::Pelvis ? 0 : 1];
    }

private:
    Torso     now;
    Torso     ref;
    Torso     onBody;    // (vrbody) a headset's trunk as drawn (`now`: its steady one), with `steady`
    glm::vec3 hand[2]{}; // ... and its hands
    bool      steady{false};
    glm::mat3 walk[2]{glm::mat3{1.f}, glm::mat3{1.f}};
    float     legsOff{0.f}; // (swimpouch) the legs' move left out of thigh (0 .. 1)
};

// Whether `model` is the skinned body with the expected skeleton.
[[nodiscard]] bool usable(qmodel_t* model);

// Forgets the models checked (a game directory change reuses their slots).
void reset();
// The body's motion begins afresh (motion playback, each take): the gait, the feet's stance, wading, the arms' easing.
void resetMotion();
// Splitscreen (SPLITSCREEN.md, phase 7): your body is the current seat's. seat::makeCurrent calls this as the current
// seat changes: the body posed for `from` is parked in its seat, `to`'s brought back (one seat: never called).
void seatSwitched(seat::Seat& from, seat::Seat& to);

// A drawn hand, in world space: its wrist, the top of the (gripping) hand, where the thumb and
// index finger are, the back of the hand (away from the palm), and the direction from the wrist
// to the fingers.
struct HandPose
{
    glm::vec3 wrist{0.f};
    glm::vec3 up{0.f, 0.f, 1.f};
    glm::vec3 back{0.f, 0.f, 1.f};
    glm::vec3 forward{0.f};
    glm::vec3 unit{0.f}; // the jointed hand's size: world units a hand unit along its x, y, z (0: not the jointed hand)
};

// Poses the body for this frame, per hand (HAND_OFF, HAND_MAIN). Returns the entity origin (the
// pelvis).
glm::vec3 pose(const hands::State& s, qmodel_t* model, const entity_t* ent, const HandPose handPoses[2], bool legs);

// The shadow maps (vr_lighting.cpp) draw the body with its head (vr_shadow_head), which the eye views and the spectator
// camera never draw (the eyes are inside it): set per light before its casters are drawn. A light at the head (the
// head-mounted flashlight, a hand at the face) leaves the head out, or it would shade its own beam.
void shadowLight(const glm::vec3& light);

// The forearm of `hand` (HAND_OFF, HAND_MAIN) as last posed: its wrist and direction (from the
// elbow). False when the body is not posed.
[[nodiscard]] bool forearm(int hand, glm::vec3& wrist, glm::vec3& direction);

// The forearm of `hand` as last posed (pose) or solved (solveArms), at `along` it (0 the elbow, 1 the wrist): the
// point on its axis there, and its axes there: x along the forearm (from the elbow), y and z turned about it by as
// much of the hand's roll as the forearm turns there (the twist joints' shares, in between them interpolated: none
// at the elbow, all at the wrist). The wrist's bend (flexion, deviation) doesn't move them. `hand` gets the hand
// bone's axes (x towards the fingers), whose roll the frame at 1 has without the bend: a direction fixed in the hand,
// `h`, is carried by the forearm there as axes * transpose(hand) * h. False when neither has run this frame.
struct ForearmFrame
{
    glm::vec3 point{0.f};
    glm::mat3 axes{1.f};
    glm::mat3 hand{1.f};
    float     length{0.f}; // the forearm's, elbow to wrist (world units)
};
[[nodiscard]] bool forearmFrame(int hand, float along, ForearmFrame& out);

// A hand drawn on a blade stuck in a body (STAT_QVR_EMBED*): its arm may stretch to vr_embed_arm_stretch (eased in and
// back over vr_embed_arm_stretch_ease); how far (cm) the drawn wrist is past that, as last solved (0: within it, or no
// blade). QC lets go past vr_embed_arm_letgo (.vr_embed_armgap).
[[nodiscard]] float embedArmGapCm(int hand);
// The same signed (embedhold2): cm the drawn wrist is past the most its arm reaches now (the stretch it may take, the shoulder's
// reach), negative while within it (the reach it has left). QC flat play's VR_Embed_FlatGap (.vr_embed_armpast).
[[nodiscard]] float embedArmPastCm(int hand);
// What embedArmPastCm was measured against: the blade `hand` was on as that frame drew it, and the eye (world).
void embedArmPastFrom(int hand, glm::vec3& seen, glm::vec3& eye);
// sysseat (part B Embed 4): the three above for seat `seatIndex`'s own body (its arms as its last frame solved them),
// whichever seat is current: the server's let-go for each local seat's player (vr_axestick.cpp calcStats).
[[nodiscard]] float embedArmGapCmOf(int seatIndex, int hand);
[[nodiscard]] float embedArmPastCmOf(int seatIndex, int hand);
void                embedArmPastFromOf(int seatIndex, int hand, glm::vec3& seen, glm::vec3& eye);
// Flat play (embedhold2/embedholdfix): the shoulder of `hand` now (its last solve's place from the head the body was
// posed under, in player-yaw-local axes, rotated to current yaw at `head`: that head now, the state's with the view's
// ride, flatplay::bodyRide; ropefix4: not the drawn view's place) and the most the wrist may be from it on the arm
// (units); false: not solved yet.
[[nodiscard]] bool embedReachNow(int hand, const glm::vec3& head, glm::vec3& shoulder, float& most);
// The stretch the arm of `hand` took to reach its drawn wrist, as last solved: 1 none, up to vr_body_arm_stretch (or
// the blade's, or a flat spear thrust's vr_flat_thrust_arm_stretch).
[[nodiscard]] float armStretched(int hand);
// (mantleanim) The arm of `hand`'s upper arm and forearm, unstretched (world units), as last solved for your own body;
// false: not solved yet.
[[nodiscard]] bool armBones(int hand, float& upper, float& fore);
// (neckgap) vr_body_neck_report: your own body's neck as last posed, its bend off the chest's line (degrees: forward, left).
void neckReport_f();
// (climbfix) How far (world units) the drawn hand's wrist is from the end of its drawn arm, as last solved for your own body:
// 0 while the arm reaches it; past all of the arm's reach (stretch, shoulder, soft reach) the hand shows off the wrist.
[[nodiscard]] float armWristGap(int hand);
// (btnhand6) The elbow's steps from one frame to the next, your own drawn body (units; the elbow and the wrist from the
// shoulder, in the player's yaw axes: the body's walking and turning left out): the most since elbowStepsReset, the
// wrist's step that frame, and the frames counted. The tests' smoothness metric (an arm IK that flips its bend jumps).
struct ElbowSteps
{
    float most{0.f};      // the largest elbow step in a frame
    float wristThen{0.f}; // the wrist's step that frame
    float excess{0.f};    // the most the elbow stepped past the wrist's step in a frame (an IK flip, not a hand moved)
    float sum{0.f};       // all the elbow's steps
    int   frames{0};      // frames counted
    float now{0.f};       // the last frame's step
};
void                     elbowStepsReset();
[[nodiscard]] ElbowSteps elbowSteps(int hand);

// A body build's proportions (vr_body_build: 0 lean, 1 athletic, 2 brawny, 3 feminine; make_vrbody.py's BUILDS), for
// what is fitted to the body: the factors are 1 for the athletic build, and multiply the engine's athletic numbers.
struct BuildShape
{
    float       muscle;    // the arms' muscularity m (forearms 1.08 m, wrists 1 + 0.3 (m - 1)): 0.9, 1.2, 1.5, 0.9
    float       torso;     // the chest's and thighs' scale, 1 + 0.35 (m - 1) (the feminine build: 1, its chest below)
    float       chestWide; // the chest's half width at the upper holsters against 0.19 torso m (feminine: 0.155 m)
    float       capSide; // the chest's two self-contact capsules' distance apart against the others' (feminine: closer)
    float       limbs;   // the arms' girth against the athletic build's (blood running down them)
    float       belt;    // the belt's depth against the athletic build's (the flashlight's clip)
    float       pauldron; // the pauldrons' size against the athletic build's
    const char* model;
    const char* bareModel; // vr_body_bracers 0
};
inline constexpr int            bodyBuilds = 4;
[[nodiscard]] int               bodyBuild(); // vr_body_build, 0 .. bodyBuilds - 1
[[nodiscard]] const BuildShape& buildShape(int build);

// The forearm's girth `along` it (0 the elbow, 1 the wrist) for a body build (bodyBuild(), buildShape's muscle): the
// semi-axes of the bracer's ring there (make_vrbody.py's, in metres; the bracer runs from 0.13 m to the wrist of a
// 0.26 m forearm, before it the ring where it starts), `hint` along the forearm frame's z (the little finger's
// side), `other` along its y. Its rings are polygons inside this ellipse. Between them it is straight. `bare`: the bare
// forearm's skin instead (vr_body_bracers 0, make_vrbody.py's bare_rings: from 0.15 m, easing down to the hand's
// wrist at the default hand size).
void forearmGirth(int build, float along, float& hint, float& other, bool bare);

// The arms alone, solved as pose() does (the torso and the arm IK: no legs, no skinning), for the forearms' frames
// (forearmFrame) when the body isn't drawn. The elbow isn't swung to ease a bent wrist (vr_body_wrist_limits): with no
// arm drawn, the forearm stays put while the hand bends, as a real one does.
void solveArms(const hands::State& s, const HandPose handPoses[2]);

// A shoulder as last posed (side 0 the body's left, 1 its right), for what is strapped to it (the
// pauldrons): the shoulder joint, and the rotations that take the bind pose's body space (x forward,
// y left, z up; make_vrbody.py) to the world as the clavicle and the upper arm carry it. `m2w` is
// world units per metre of the body. False when the body is not posed.
struct Shoulder
{
    glm::vec3 joint{0.f};
    glm::quat clavicle{1.f, 0.f, 0.f, 0.f};
    glm::quat upperArm{1.f, 0.f, 0.f, 0.f};
    float     m2w{1.f};
};
[[nodiscard]] bool shoulder(int side, Shoulder& out);
// (mantleelbow) The same as your body was last posed (this frame's or the last: pose() itself, before this frame's
// body is posed, when shoulder() says none yet). False when it was not posed then.
[[nodiscard]] bool shoulderLastPosed(int side, Shoulder& out);

// The body as last posed (pose(), before the preview's move: where it is on the player), for the drawn body's collision
// proxies (vr_selfcollide.cpp): its joints in the world. Per hand (HAND_OFF, HAND_MAIN): the shoulder joint, the
// elbow and the wrist; per side (0 the body's left, 1 its right): the hip, the knee and the ankle (`legs`: the full
// body's, posed this frame). `m2w`: world units per metre of the modelled body. False when the body is not posed.
struct Skeleton
{
    float     m2w{1.f};
    glm::vec3 shoulder[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 elbow[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 wrist[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    // (mantle4) the hand bone's way as posed (along it, the wrist to the knuckles): the wrist's bend against the forearm
    glm::vec3 handAxis[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      legs{false};
    glm::vec3 hip[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 knee[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 ankle[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 toe[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // the foot's tip, as posed (the bloody footprints' way and length)
    float sole[2]{0.f, 0.f};                          // the ankle's height over the sole, world units
    unsigned steps[2]{0u, 0u}; // each foot's touchdowns so far: the walk's swings ending, the standing steps (counting up)
    glm::vec3 head{0.f};       // the head it was posed under (hands::State::head)
    glm::vec3 headJoint{0.f}; // the head bone as posed (the skull's base)
    glm::vec3 headEye{0.f}; // the drawn head's eyes, seen from outside (the head bone turned: vr_body_eye_forward / _up)
    glm::vec3 pelvis{0.f};  // the pelvis as posed
    Frame pelvisFrame, chestFrame; // the pelvis's and the chest's bones as posed (Torso's: what carries the holsters)
    // (vrbody) Another headset player's copy: the same with his Holsters and Pouches Follow the Sway share of the
    // motion and his hands (gearPoint: his gear here goes where his own client has it); `gearSteady` false: none.
    Frame     pelvisSteady, chestSteady;
    glm::vec3 gearHand[2]{};
    bool      gearSteady{false};
    Frame     headFrame; // the head bone as posed (the hit shape's head: vr_playerhit.cpp)
};
[[nodiscard]] bool skeleton(Skeleton& out);

// A dead player's body (QC vr_deathdoll.qc's player_body, Quake's body queue: progs/player.mdl in his colours) drawn as
// his own body (mpslide, 2026-11-20; vr_mpavatar.cpp addDolls): the joints and turns of the doll's rig as drawn now (its
// ragdoll's parts, or its death animation's frame where no ragdoll is published), world units. Each turn is the rig bone's
// from its rest pose; each rest direction its bone's in that pose (the body's bones are turned from their bind to it).
struct DollPose
{
    glm::vec3 pelvis{0.f}, waist{0.f}, neck{0.f},
        head{0.f}; // the pelvis's middle, the chest's and the head's joints, the head's middle
    glm::quat          pelvisRot{1.f, 0.f, 0.f, 0.f}, chestRot{1.f, 0.f, 0.f, 0.f}, headRot{1.f, 0.f, 0.f, 0.f};
    glm::vec3          pelvisRest{0.f, 0.f, 1.f}, chestRest{0.f, 0.f, 1.f}, headRest{0.f, 0.f, 1.f};
    glm::vec3          hip[2]{}, knee[2]{}, ankle[2]{}; // [0] left, [1] right
    glm::quat          shinRot[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}};
    glm::vec3          shinRest[2]{glm::vec3{0.f, 0.f, -1.f}, glm::vec3{0.f, 0.f, -1.f}};
    bool               hideHead{false}; // the death view in its head (Immersive): drawn headless
    za::U32            cut{0};          // severed joints in avatar order, including wrist and forearm helpers
    float              reach{0.f};
    void               readCuts(int num);
    [[nodiscard]] bool handCut(int side) const;
    [[nodiscard]] bool armCut(int side) const;
};

// Supply the stump shader data in the replacement avatar's own model bone order.
void dollStumpLook(const entity_t* e, const aliashdr_t* hdr, float out[4]);
void reportDollCuts(int slot); // vr_mp_avatars, model bone masks from the actual skin matrices and shader

// Another player's body (MP_PLAN.md, B2d; vr_mpavatar.cpp draws them): posed by pose()'s own code from his avatar (his
// head, the hands as his client drew them), sized by his calibration, with its own motion (feet, gait, the arms'
// easing) kept per player. What pose() reads of the local player is his instead:
struct Subject
{
    float         metresToUnits{units::perMetre};   // his world scale's (units::metresToUnits)
    float         eyeHeight{units::modelEyeHeight}; // metres (units::eyeHeight: his Height)
    float         armLength{1.f};                   // his vr_body_arm_length
    bodycal::Arms arms{bodycal::defaultArms()};     // his arms' measurements, tweaks and shoulders (his calibration's)
    glm::vec3     velocity{0.f};                    // his entity's, world units a second
    bool          onGround{true};
    bool          lying{false};   // the server has him lying down (his lying box: vr_prone)
    bool          sliding{false}; // the server has him sliding (slide::onServer: the slide pose)
    int           waterlevel{0};  // Quake's, the server's (3: under; swimming off the ground)
    bool          holds[2]{};     // [0] off hand, [1] main: holds a ledge (the server's: climb::serverHold)
    glm::vec3     holdAt[2]{};    // ... where (world), and the way out from its face (horizontal)
    glm::vec3     holdOut[2]{};
    int           player{0};     // his entity (a listen host's foothold traces pass his own box by)
    bool          seated{false}; // he plays seated (posed as his own seated body: no leg fit; B6b)
    // (vrbody) His Body Lean and Sway in VR and his Holsters and Pouches Follow the Sway, from his calibration
    // (vr_body_motion_vr, vr_body_holster_sway). Without one (a bot): all of the motion, the gear on the body, as ever.
    float           motionVr{1.f};
    float           holsterSway{1.f};
    const DollPose* doll{nullptr}; // his dead body: the trunk, head and legs the doll's, the arms to the hands
    // adspose: a flat-screen player's gun with a sight line as drawn here (world): its rear and front sights and the
    // hand holding it (HAND_OFF: the left). solveTorso puts his drawn eyes behind the rear sight while he is on it, the
    // cheek on the stock (vr_flat_seen_ads). `sight` false: none (a headset player's body is never posed so).
    bool flat{false}; // a flat-screen player: his drawn eyes off the head he sends as his view's (flatplay::neckTurn)
    bool sight{false};
    glm::vec3 sightRear{0.f}, sightFront{0.f};
    int       sightHand{1}; // (HAND_MAIN: the right)
    // flatanimsync: his body action (the kick, the stomp, the leg sweep, the wall kick) as his own client poses it:
    // posed by the same code as yours (bodyaction::posingOther while poseOther runs).
    bodyaction::State action;
    // calibux2: the calibration's demonstration figure (vr_caldemo.cpp; the author, 2026-12-04: "If the arms have to be
    // straight, they should be straight"): each upper arm exactly along upperWay (world; [0] the left arm, [1] the
    // right), the elbow there at the bone's length and the forearm on to the wrist, the clavicle turned as for a
    // straight arm that way (an arm hanging from it never shrugs it), no stretch, soft reach, tuck, spread or wrist ease.
    bool      exactArms{false};
    glm::vec3 upperWay[2]{glm::vec3{0.f, 0.f, -1.f}, glm::vec3{0.f, 0.f, -1.f}};
};
// The keys of the other bodies' state (poseOther and the lookups below): a player's entity (1 .. MAX_SCOREBOARD), or a
// doll slot past them (firstDollSlot .. demoKey - 1): a dead player's body drawn as his while his living copy
// is drawn too (vr_mpavatar.cpp addDolls: a respawned player's old bodies; mpbugs4, 2026-11-21).
// The last key is the calibration's demonstration figure's (vr_caldemo.cpp: your own body in front of you, no player's).
inline constexpr int dollSlots     = 8;
inline constexpr int firstDollSlot = MAX_SCOREBOARD + 1;
inline constexpr int demoKey       = firstDollSlot + dollSlots;
inline constexpr int otherKeys     = demoKey + 1;
// Key `key`'s state forgotten (a doll slot given to another body: its feet and eases afresh).
void forgetOther(int key);
// `player`: a key (above: 1 .. otherKeys - 1). Returns the entity origin (the pelvis), as pose(). His swimming, lying down and climbing
// as the server has him (Subject::lying, waterlevel, onGround: the body's pitch; Subject::holds: the trunk hanging under
// the head, the feet on footholds -- found on a listen host, hanging on a client of another server, which has no world to
// trace: MP_PLAN.md, B5c). His arms are his calibration's (Subject::arms: measured, tweaked, shoulders).
glm::vec3 poseOther(int                 player,
                    const Subject&      who,
                    const hands::State& s,
                    qmodel_t*           model,
                    const entity_t*     ent,
                    const HandPose      handPoses[2]);
// Player `player`'s body as posed this frame (false: not posed this frame), and its shoulders (the pauldrons).
[[nodiscard]] bool otherSkeleton(int player, Skeleton& out);
// The same as seat `seatIndex` (0..3) posed it, this frame or the last, whichever seat runs now (the tests: seat 1's
// view of seat 2's player, vr_flatcrouchads_test seat).
[[nodiscard]] bool seatOtherSkeleton(int seatIndex, int player, Skeleton& out);
// Player `player`'s body's pitch as posed this frame (degrees forward; lying: 0 .. 1 how far laid down; sliding: 0 .. 1
// its slide pose's share), false: not posed. ownPitch: your own body's, as last posed.
[[nodiscard]] bool otherPitch(int player, float& angle, float& lying, float& sliding);
[[nodiscard]] bool ownPitch(float& angle, float& lying, float& sliding);
// Your own body's pitch (degrees forward) as last eased, whether or not it is posed this frame yet (ownPitch asks that).
[[nodiscard]] float ownPitchAngle();
// (swimpouch, the player's note 2026-12-11: the ammo pouch out of reach while swimming) Degrees of your own body's
// swimming tilt (vr_body_swim_tilt) the gear ignores now: the holsters and pouches stay where your real, upright belt
// and chest are while the drawn trunk swims (body::Carrier gives it to its Follower). vr_gear_swim_upright 0,
// flat-screen play, another player's body: 0 (as before). The share of the tilt vr_gear_swim_upright_share, eased in
// and out with the swimming (BodyPitch::gearUpright).
[[nodiscard]] float gearSwimUntilt();
// (swimpouch) The share of the swimming legs' kick the gear's leg follow leaves out now (the real belt does not kick):
// the gear's upright share times vr_gear_swim_upright_legs; 0 where gearSwimUntilt is 0 for the setting, flat-screen
// play or another body. (Not by the angle: it eases out with the share after the tilt settles, no pop on the bottom.)
[[nodiscard]] float gearSwimLegsOff();
// (swimpouch) One frame of the gear's upright share's ease (BodyPitch::gearUpright) on a copy: `on` the swimming tilt's.
void gearUprightEase(float& share, float& rate, bool on, float dt);
// (swimpouch, vr_gear_swim_test) For its scope, your own body's pitch is `angle` degrees of swimming tilt with the
// gear's upright share `upright` (nothing else of the pitch: not lying, not sliding); put back as it was after.
struct SwimTiltProbe
{
    SwimTiltProbe(float angle, float upright);
    ~SwimTiltProbe();
    SwimTiltProbe(const SwimTiltProbe&)            = delete;
    SwimTiltProbe& operator=(const SwimTiltProbe&) = delete;

private:
    float saved[7]{};
    int   source{0};
};
// tpbody: your own body's walk and crawl as last posed (vr_avatar_legs.cpp's gait), for flat-screen play's free arms
// (their swing with the walk, their crawl lying down: vr_flatplay.cpp armSwing, crawlPose).
struct GaitNow
{
    float phase{
        0.f}; // radians, the walk's cycle (two steps) for the upper body: the left foot ahead at 0, the right at pi (trunkPhase)
    float walk{0.f};    // 0 .. 1: how far it walks (eased), less what lying down, sliding, swimming and climbing take
    float run{0.f};     // 0 a slow walk .. 1 a full run
    float forward{1.f}; // the walk's way along the body's facing: 1 forwards, -1 backwards, 0 sideways
    float crawlPhase{0.f}; // radians, lying down: the crawl's cycle: the left leg drawn up at 0, the right at pi
    float crawl{0.f};      // 0 .. 1: how far it crawls (eased; lying down and moving)
    float crawling{0.f}; // crawl2: the same whatever vr_flat_crawl draws (VR's too): the crawl's slides (vr_playersteps.cpp)
};
[[nodiscard]] GaitNow ownGait();
// Player `player`'s body's climbing as posed this frame or the last (0 .. 1: the hanging trunk's and the feet's
// weight), false: not posed. ownClimb: your own body's, as last posed.
[[nodiscard]] bool otherClimb(int player, float& weight);
[[nodiscard]] bool ownClimb(float& weight);
[[nodiscard]] bool otherShoulder(int player, int side, Shoulder& out);
// The same body carried by the head's move since it was posed, to under `head` (this frame's hands::State::head): for
// what is placed before this frame's body is posed (flatplay::drawnOffset's arm hold, flatsight's helping hand). The body
// as drawn is a frame old there, and a frame's move (a slide at 400 u/s, a long frame) is units: a frame-time-dependent
// offset, jitter (measured 2026-11-10, archive/ROUND24.md "Slide jitter"). Its pose is the old one; its place is this frame's.
[[nodiscard]] bool skeletonUnder(const glm::vec3& head, Skeleton& out);

// The drawn body as last posed, skinned here as the shader does (world units, the eye views' collapsed neck and head), for a
// test (vr_flat_sweep): the vertices, three indices a triangle, and per triangle its part: 0 the torso and legs, 1 the neck and
// head, 2 an arm or hand. Costs a walk of the whole mesh. False when the body is not posed. `withHead`: the neck and head as
// the model has them (as seen from outside: the mirror, the shadows); `st`: each vertex's texture coordinates too.
[[nodiscard]] bool posedMesh(za::Vector<glm::vec3>&     verts,
                             za::Vector<unsigned>&      tris,
                             za::Vector<unsigned char>& parts,
                             bool                       withHead = false,
                             za::Vector<glm::vec2>*     st       = nullptr);
// A point on the drawn body as posed now: vertices `vert` (numbered as posedMesh numbers them) skinned and blended by `bary`
// (world units): three vertices' walk, not the mesh's, for your own wounds' blood (vr_playergore.cpp). False when not posed.
[[nodiscard]] bool posedPoint(const unsigned vert[3], const glm::vec3& bary, glm::vec3& at);

// Not drawn this frame.
void hide();

// World units per model unit of the posed entity (0 for any other entity).
[[nodiscard]] float modelScale(const entity_t* e);
// The body being drawn (null: none this frame), and its skinning matrices with the head as the model has it (model bone
// order; world = its origin + these; null: none). What's on it in the world: the plates' debris (agarmor::plateWhere).
[[nodiscard]] const entity_t* posedEntity();
[[nodiscard]] const float*    skinWithHead();

// The walk as the legs draw it now (vr_playersteps.cpp).
struct WalkState
{
    bool      onFeet{false};            // on the ground on their own feet: not in the air, swimming or climbing
    bool      walking{false};           // the walk is drawn (its touchdowns, not the standing steps')
    bool      planted[2]{false, false}; // each foot in the part of its cycle where it stands on the ground
    float     stride{0.f};              // metres of the body
    glm::vec3 dir{1.f, 0.f, 0.f};       // the way it walks
};
[[nodiscard]] WalkState walkState();

// World units per metre of the body as last posed.
[[nodiscard]] float legsMetreUnits();

// A person's step length at a speed (metres of the body, metres a second of the body): a walk's 0.7 m at 1.4 m/s to a
// sprint's 2.2 m (Quake's run is a sprint's). The bloody footprints' steps; below a full run the walk's legs' steps
// fall off as this cadence does, as far as vr_body_step_run says.
[[nodiscard]] float personStep(float speed);

// Registers vr_body_pitch (the body's pitch now: the swimming tilt) and vr_body_pitch_test (its self-test):
// vr_avatar_pitch.cpp.
void init();

} // namespace qvr::avatar
