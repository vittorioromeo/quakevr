#pragma once
// vr_avatar_internal.hpp -- what vr_avatar.cpp (see vr_avatar.hpp) shares with its legs (vr_avatar_legs.cpp),
// climbing feet (vr_avatar_climb.cpp) and the body's pitch (vr_avatar_pitch.cpp). Internal: included by those alone.
// Namespace avatar::detail: the skeleton's types and constants and the legs' and climbing's state (once vr_avatar.cpp's
// anonymous namespace), and the functions each file calls in another.
#include "vr_avatar.hpp"
#include "vr_bodyaction_view.hpp"
#include "vr_bodycal.hpp"
#include "vr_geom_closest.hpp"
#include "vr_hands.hpp"
#include "vr_seated.hpp"
#include "vr_units.hpp"

#include "Zancle/Container/Array.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>

namespace qvr::avatar::detail
{

// The modelled body (Misc/quakevr/make_vrbody.py, which these tables must match): model units
// per metre.
constexpr float UNITS = units::perMetre;

// A bone that is not drawn collapses to a point.
constexpr float COLLAPSED = 0.001f;

enum Joint : int
{
    Pelvis,
    Spine,
    Chest,
    Neck,
    Head,
    ClavicleL,
    UpperArmL,
    ForearmL,
    HandL,
    ClavicleR,
    UpperArmR,
    ForearmR,
    HandR,
    ThighL,
    CalfL,
    FootL,
    ThighR,
    CalfR,
    FootR,
    // The forearms' twist and the wrists' bend, spread (make_vrbody.py): four joints along each forearm, turning
    // with a growing share of the hand's roll, and one at the wrist with all of it and half of the wrist's bend.
    ForeTwist1L,
    ForeTwist2L,
    ForeTwist3L,
    ForeTwist4L,
    WristL,
    ForeTwist1R,
    ForeTwist2R,
    ForeTwist3R,
    ForeTwist4R,
    WristR,
    JointCount
};

constexpr glm::vec3 UP{0.f, 0.f, 1.f};
constexpr glm::vec3 FWD{1.f, 0.f, 0.f};
constexpr glm::vec3 BACK{-1.f, 0.f, 0.f};

using geom::safeNormalize;

// The bind pose, in metres.
struct Bind
{
    za::Array<glm::vec3, JointCount> pos;
    za::Array<glm::mat3, JointCount> rot;
    za::Array<glm::vec3, JointCount> offset; // from the parent, in the parent's frame
    glm::vec3                        toe[2];
};

struct Bone
{
    glm::vec3 pos{0.f};
    glm::mat3 rot{1.f};
    float     stretch{1.f}; // along the bone
    float     size{1.f};    // all axes (COLLAPSED: not drawn)
    glm::mat3 shape{1.f};   // in the bone's own axes, before the rest (the wrist's mitre)
};

struct Body
{
    float m2w{1.f};    // world units per metre of the modelled body
    float legM2w{1.f}; // ... of its legs, hip to ankle (m2w times the leg fit: legFit)
    float floorZ{0.f};
    // The floor the feet stand on (the legs' targets): floorZ, but a flat-screen body's own box's floor (flatfeet: the
    // local one's floorZ rides the view's bob and a step's easing with the drawn body, the feet stay on the floor).
    float footFloorZ{0.f};
    float groundDrop{0.f}; // the trunk's ride down with the ground as posed (solveTorso's groundDrop: 0 hung from a headset)
    glm::vec3 fwd{FWD};
    glm::vec3 left{0.f, 1.f, 0.f};
    float     crouchPose{0.f}; // the crouched pose's share (crouchPoseWeight; solveArm's shoulders and elbows)
    // crouchads: the turn that takes the crouched trunk's forward lean (solveTorso's `axis` off straight up) back out
    // of the chest's axes: solveArm's elbow pole is in the chest's axes without it (identity standing straight).
    glm::mat3 unlean{1.f};
    // proneroll: lying down in a headset, the laid trunk's roll about its length (solveTorso; identity otherwise):
    // solveLeg rolls the lying legs with it (the feet stacked on a side, the knees towards the belly's side).
    glm::mat3 lieRoll{1.f};
    // bodylean: the trunk's lean as leanTrunk applied it (world, horizontal: its way and radians; 0 none) and the share
    // of the walk's motion it had (solveLeg: the feet go out with the lean, the knees bend, the stride is kept in reach).
    glm::vec3 leanTilt{0.f};
    float     motionShare{0.f};
    // adspose: a flat-screen player on his sights seen from outside (solveTorso's seenAds): how far on them (0: not), the
    // sight line's way, its up and right (world), the hand holding the gun; solveArm takes the elbows under the gun.
    float                       seenAds{0.f};
    glm::vec3                   seenDir{0.f}, seenUp{0.f}, seenRight{0.f};
    int                         seenHand{1}; // (HAND_MAIN)
    za::Array<Bone, JointCount> bones{};
};

// vr_avatar.cpp: the bind pose, its bones, two-bone IK.
[[nodiscard]] glm::mat3 basis(const glm::vec3& dir, const glm::vec3& hint);
const Bind&             bind();
[[nodiscard]] float     boneLength(int from, int to);
[[nodiscard]] glm::vec3 childPos(const Body& b, int joint);
[[nodiscard]] glm::vec3 twoBone(
    const glm::vec3& root,
    const glm::vec3& target,
    float            a,
    float            b,
    const glm::vec3& pole,
    const glm::vec3& fallbackPole,
    glm::vec3&       bend);

// Climbing's weight (Climbing::weight, 0 .. 1), for solveTorso: the lean taken out while climbing.
extern float climbHang;

// ---- Whose body is posed (MP_PLAN.md, B2d) ----
// pose() poses the local player's body; poseOther() another player's, from his avatar, by the same code: that body's
// own motion (its feet, gait, arms' easing: Motion and vr_avatar.cpp's Other) swapped in for the frame, and what pose()
// reads of the local player (his settings, the client's velocity, flat-screen play, body tracking, the blades his hands
// are on) read from `subject` (vr_avatar.hpp) instead. Null: the local player (every read exactly as before).
struct PosedSubject
{
    const Subject&    who;
    bodyaction::Actor actor;
};
extern const PosedSubject* subject;
[[nodiscard]] inline bool  posingOther()
{
    return subject != nullptr;
}
// units::metresToUnits(), units::eyeHeight(), units::bodyScale() of the body being posed.
[[nodiscard]] float metresToUnits();
[[nodiscard]] float eyeHeight();
[[nodiscard]] float bodyScale();
// The local player's flat-screen play (flatplay::active()); never another's.
[[nodiscard]] bool localFlat();
// The posed body's seated play (seated::active(); another player's: his calibration's, Subject::seated: B6b).
[[nodiscard]] inline bool posedSeated()
{
    return subject ? subject->who.seated : seated::active();
}
// The posed body's velocity (world units a second), and whether it stands on the ground (cl.velocity, cl.onground).
[[nodiscard]] glm::vec3 velocity();
[[nodiscard]] bool      onGround();
// The arms posed: yours (bodycal::ownArms) or the other player's (Subject::arms).
[[nodiscard]] bodycal::Arms arms();

// ---- The legs (vr_avatar_legs.cpp) ----

struct Gait
{
    float     phase{0.f};  // radians, a full cycle is two steps
    float     amount{0.f}; // 0 standing .. 1 walking
    float     air{0.f};    // 0 on the ground .. 1 in the air
    glm::vec3 dir{1.f, 0.f, 0.f};
    float     stride{0.f}; // metres, one step
    float     lift{0.f};   // metres, the swinging foot at its highest
    // tpbody: the walk's pace and way (while walking), and lying down the crawl's cycle (avatar::GaitNow).
    float run{0.f};        // 0 a slow walk .. 1 a full run
    float forward{1.f};    // the walk's way along the body's facing (-1 .. 1)
    float crawlPhase{0.f}; // radians, a full cycle is a crawl stroke of each side
    float crawl{0.f};      // 0 still .. 1 crawling, eased
    // legs (vr_body_gait 1, vr_avatar_legs.cpp "The walk and run cycle"): each foot planted in the world through its
    // stance (locked where it landed), swung along an arc to where the body will be over it next, rolled heel to toe.
    float duty{0.5f};        // the share of a foot's cycle it stands on the ground (old cycle: always half)
    float stepLen{0.f};      // metres of the body between one foot's landing and the other's
    float contact{0.f};      // metres of the body the body travels over a planted foot
    float rate{0.f};         // cycles a second
    float runShare{0.f};     // 0 a walk's cycle .. 1 a run's (by vr_body_gait_run_speed)
    float drop{0.f};         // metres of the body the hips sink running, for the planted leg's reach (eased)
    float legs{0.f};         // 1: the cycle drives the legs (walking, or finishing a step after stopping); 0 standing
    float legsBlend{0.f};    // (gaitfix) 0..1 smooth blend of gait.legs on start/stop/jump
    float speed{0.f};        // (gaitfix) horizontal speed smoothed (metres of the body a second)
    float dt{0.f};           // (gaitfix) this frame's dt (seconds), for smoothing inside gaitFoot/solveLeg
    float smoothFloorZ{0.f}; // (avatarikfix) smoothed reference floor Z (eliminates stair/uneven-terrain jitter)
    bool  smoothFloorValid{false}; // (avatarikfix)
    bool  ikGrounded{true};   // (terrainik) geometry-driven grounded state (immune to slope/stair FL_ONGROUND flicker)
    float groundGrace{0.f};   // (terrainik) short step-off hysteresis timer (seconds)
    bool  wasAirborne{false}; // (terrainik) true once genuinely airborne; triggers landing absorption on touchdown
    float airFallSpeed{0.f};  // (terrainik) peak downward speed while airborne (u/s)
    float landDip{0.f};       // (terrainik) smoothed pelvis impact-absorption dip (world units, <= 0)
    float landDipTarget{0.f}; // (terrainik) target pelvis landing dip (world units, <= 0)
    float landDipTimer{0.f};  // (terrainik) seconds remaining in landing dip absorption
    float landBlend{0.f};     // (terrainik) 1->0 smooth airborne-to-grounded ankle handoff
    float terrainDrop{0.f}; // (terrainik) smoothed pelvis height drop to meet the lower grounded foot (world units, <= 0)
    float onSlope{0.f}; // (vrbody) on a slope (the floor under the box's middle tilted), eased 0 .. 1; 0 on a step's tread
    float terrainShare{1.f}; // (terrainik4) 0..1 share from lying/sliding/swim/climb/rope for unified torso & camera drop
    float     legWorld{0.f}; // (gemrev5) the leg's length solveTorso clamps the drop by (its legFit's), world units
    float     centerGroundZ{0.f}; // (terrainik) traced world ground Z under body center
    float     vrFloorOff{0.f}; // (vrlegsfix) VR room-floor calibration offset (b.footFloorZ - BSP floor on flat ground)
    bool      centerGroundValid{false};
    glm::vec3 airVelTrail{0.f}; // (terrainik) smoothed horizontal velocity trail for calm airborne leg pose
    bool      stopping{false};  // (gemrev4) stopped, the cycle finishing its step: no planted foot lifts off again
    float     hipTurn{0.f};     // (legs3) degrees the legs' frame turns (to the left) towards a diagonal's way (eased)
    float     sideways{0.f};    // (legs3) the way across the legs' frame (0 along it .. 1 straight sideways), eased
    float     backwards{0.f};   // (legs3) ... and back along it (0 forward or sideways .. 1 straight back), eased
    float     slope{0.f};       // (legs3) the way's climb or drop over its run (0 level .. 1), eased
    float     slopeSigned{0.f}; // (avatarikfix) signed slope (+ climbing, - descending), eased
    float     prevPhase{0.f};   // the phase the frame before (a foot's landing: its cycle wrapping)
    float     slid{0.f};        // vr_legs_test: metres a planted foot was dragged after the hip (out of reach), so far
    float     pulled{0.f};      // ... and drawn in along the floor short of its lock (solveLeg), summed over frames
    struct Foot
    {
        glm::vec3 lock{0.f};    // planted: the ankle's place with the foot flat (world)
        float     lockYaw{0.f}; // ... and its yaw (degrees)
        glm::vec2 fromRel{0.f}; // swinging: where the ankle lifted off, from where it stands under the body (world units)
        float fromZ{0.f};       // ... and how high (world)
        float fromYaw{0.f};
        float fromPitch{
            0.f}; // (legs2) its roll as it lifted off: the swing starts from it (an early lift-off: not yet the toe-off's)
        float     swingAt{0.5f}; // the cycle's share where it lifted off
        float     fromKnee{0.f}; // (legs3) ... and its knee's bend then (degrees: the swing's bend starts from it)
        bool      planted{true};
        bool      fresh{true};   // its cycle starts from where it was drawn (walking began, or landed from the air)
        bool      seen{false};   // drawn at least once
        glm::vec3 drawn{0.f};    // the ankle where it was last drawn (world)
        glm::vec3 drawnHip{0.f}; // (terrainik) the hip position when `drawn` was recorded (world)
        float     drawnYaw{0.f};
        float     pitch{0.f};       // degrees, toes up: its roll heel to toe this frame
        float     landZ{0.f};       // (gaitfix) smoothed swing landing height (world Z)
        float     lockTargetZ{0.f}; // (gaitfix) exact floor height where the foot landed (world Z)
        bool      landZValid{false};
        glm::vec3 groundNormal{0.f, 0.f, 1.f}; // (terrainik) smoothed traced surface normal for sole alignment
        float     groundZ{0.f};                // (terrainik) traced world ground Z under this foot
        bool      groundValid{false};
        float     swingArch{0.f}; // (terrainik) 0..1 mid-swing arch (fades normal alignment in mid-air)
        float     swingMidZ{0.f}; // (terrainik) smoothed mid-swing terrain clearance Z
        bool      swingMidValid{false};
        glm::vec3 landFromRel{0.f}; // (terrainik) hip-relative ankle at touchdown for smooth landing handoff
        bool      landFromValid{false};
    } feet[2];
};

struct Water
{
    float     wade{0.f};  // 0 .. 1
    float     swim{0.f};  // 0 .. 1
    float     stick{0.f}; // 0 .. 1, how far the stick pushes, smoothed
    glm::vec3 dir{0.f};   // where the stick moves the player (world), smoothed: its length fades with the stick
    float     phase{0.f}; // radians, the kicks' cycle
};

struct Foot
{
    glm::vec2 pos{0.f};  // where it stands, world units
    float     yaw{0.f};  // degrees
    glm::vec2 from{0.f}; // stepping: where it left from
    float     fromYaw{0.f};
    float     step{-1.f}; // stepping: 0 .. 1 through the step; below 0, planted
    float     lift{0.f};  // metres above the floor
    glm::vec2 slack{0.f}; // walking: how far from under the body it still is, world units
};

struct Stance
{
    bool               valid{false};
    bool               moving{false}; // walking or in the air
    za::Array<Foot, 2> feet{};
    int                follow{-1}; // the foot that squares up after the other's step
    float              lastYaw{0.f};
    float              yawRate{0.f}; // degrees per second the body turns, smoothed (snap turns left out)
};

extern Gait     gait;
extern unsigned footSteps[2];
extern Water    water;
extern Stance   stance;

[[nodiscard]] float legsDeltaTime();
void                updateWater(const Body& b, const hands::State& s, float dt);
void                updateGait(const Body& b, const glm::vec3& stand, float dt);
void                updateStance(const Body& b, const glm::vec3& stand, float dt);
void                solveLeg(Body& b, const glm::vec3& stand, int side, bool shown, glm::mat3& still);
// tpbody: the trunk's motion with the walk (vr_flat_gait_*): the hips turned towards the leg ahead, the chest back the
// other way, the trunk swayed over the standing foot about the neck's top and bobbed (lowest as a foot lands); `share`
// of it. solveTorso, before the body's pitch, on bodies vr_flat_gait_trunk picks (`flatBody`: a flat-screen player's).
void gaitTrunk(Body& b, const glm::vec3& top, float share, bool flatBody);
// tpbody: the posed body's crawl's share (lying down and moving: Gait::crawl), on bodies vr_flat_crawl picks.
[[nodiscard]] float crawlShare();
// legs2: the upper body's phase of the walk (the arms' swing, the trunk's turn and its sway over the standing foot):
// Gait::phase moved so its quarter (pi/2) is the left foot's mid-stance, as the old even cycle's was. The walk and run
// cycle's stance is the first `duty` of a foot's cycle (a run's about a fifth), not its half: without the move the arms
// and the chest swung a tenth to a seventh of a stride late on the legs (vr_flattpbody_test's correlations).
[[nodiscard]] float trunkPhase();

// ---- The body's motion: its lean and the hips' stride (vr_avatar_motion.cpp; bodylean, vr_body_motion) ----

struct BodyLean
{
    float     smoothSpeed{0.f};       // the horizontal speed low-passed (metres of the body a second)
    glm::vec3 lastDir{1.f, 0.f, 0.f}; // the way of travel last frame (the curve's turn rate)
    float     turnRate{0.f};          // radians a second the way of travel turns (+ to the left), smoothed
    glm::vec3 tilt{0.f};              // the lean in the body's axes: x forward, y to its left (radians)
    glm::vec3 tiltRate{0.f};          // the lean's spring's rate
    bool      primed{false};
    bool      wayKnown{false}; // moving fast enough last frame for its way to count (a turn is from one known way)
};
extern BodyLean bodyLean;

// Once a frame for the body being posed, after updateGait: the lean's target from its movement, sprung.
void updateLean(const Body& b, float dt);
// vr_body_motion: the trunk leant about the neck's top and the hips' stride (sway, rise and fall, roll), `share` of it.
// solveTorso, next to gaitTrunk. `motion`: the share of the lean and the hips' sway, bob and roll taken (headsetMotion;
// the hips' sink for the planted leg's reach, the walk's own, by `share` alone).
void leanTrunk(Body& b, const glm::vec3& top, float share, float motion);
// vrbody (his VR note vrstart_2026-12-12_16-58-15: the lean and sway "makes it hard for the player to consistently grab
// things from the ammo pouch and from the holsters ... massively reduced"): the share of the motion (gaitTrunk,
// leanTrunk) the body being posed takes: all of it flat-screen; hung from a headset, its player's Body Lean and Sway
// in VR (yours: vr_body_motion_vr; another's his own, Subject::motionVr: every copy of his body, and the hit shape
// laid on it, sways as his own does).
[[nodiscard]] float headsetMotion(bool flatBody);
// vrbody: the share of a headset body's (already reduced) motion your holster and pouch spots move with
// (vr_body_holster_sway: Follower) once a hand is near one (gearPoint: with none near, the gear is on the drawn
// body); 1 flat-screen and for another's body (his copy's gear takes his own share: Skeleton::gearSteady; his own
// spots travel as his client has them: view::netHolsters).
[[nodiscard]] float holsterFollow();
// flatfeel: the share of the trunk's sideways stride (leanTrunk's hip shift, gaitTrunk's sway) his own flat-screen body
// keeps seen from his own eyes looking down (vr_body_motion_look_down); 1 otherwise.
[[nodiscard]] float lookDownSway();
// The lean's shift of the feet (world units, horizontal): the whole body leans about the neck, so the feet go out with
// the hips (while walking).
[[nodiscard]] glm::vec3 leanFeet(const Body& b);
// The legs' extra length while walking (a share: the knees bend through the stride instead of locking straight).
[[nodiscard]] float walkKnee();
[[nodiscard]] bool  motionOn();

// ---- Climbing (vr_avatar_climb.cpp) ----

struct ClimbFoot
{
    glm::vec3 at{0.f};            // the hold: where the ankle goes (world)
    glm::vec3 from{0.f};          // stepping: where the ankle left from
    glm::vec3 now{0.f};           // where the ankle is aimed now
    glm::vec3 fwd{1.f, 0.f, 0.f}; // on a hold: the foot's forward (into the face)
    float     step{-1.f};         // stepping: 0 .. 1; below 0 on its hold or hanging
    bool      held{false};        // on a hold (or stepping to one); false: hanging
    int       kind{0};            // its hold: 1 the face, 2 a top (a ledge, a rung, the floor)
    float     retry{0.f};         // hanging: seconds before it looks again
    int       serial{0};          // counts its holds (the logs: one hold's slip)
    float     flat{0.f};          // 1 flat on a hold .. 0 pointed, hanging (stepping off a hold: easing)
};

struct Climbing
{
    float                   weight{0.f};       // 0 .. 1, eased in and out
    glm::vec3               in{1.f, 0.f, 0.f}; // into the face (horizontal), from the holds
    glm::vec3               holdMid{0.f};      // the holds' middle
    float                   rise{0.f};         // metres a second the hips rise, smoothed
    glm::vec3               lastHips{0.f};
    bool                    hipsValid{false};
    float                   sway{0.f}; // radians, the hanging legs' slow swing
    glm::vec3               lag{0.f};  // the hanging feet's lag behind the body's motion (world)
    za::Array<ClimbFoot, 2> feet{};
    int                     lastStep{-1};  // the foot that took the last hold
    int                     traces{0};     // this frame's (the logs)
    double                  updateMs{0.0}; // this frame's updateClimbing (vr_debug_climb_feet 2)
    float ropeWrap{0.f}; // 0 .. 1, eased: the feet round a climbable rope the hands hold (vr_climbrope.cpp)
    // (ropes14) Each foot's place round the rope (ropeFoot) from its hip, eased (vr_rope_leg_smooth); invalid: taken as is.
    za::Array<glm::vec3, 2> ropeFootRel{};
    za::Array<bool, 2>      ropeFootValid{};
    // (torchrope t2) The hips' way in to the rope (ropeHips), eased as the feet are: `hipsGapRaw` the gap the trunk's
    // solve last measured (`hipsGapSeen`: this frame), `hipsGap` the eased one it uses; invalid: taken as is.
    float hipsGapRaw{0.f};
    float hipsGap{0.f};
    bool  hipsGapSeen{false};
    bool  hipsGapValid{false};
};

extern Climbing climbing;

[[nodiscard]] float toeLength(int side);
// (legs2) Where the drawn foot ends, shares of the ankle to the toe point (Bind::toe) along the floor: its toes' tips
// ahead, the back of its heel behind (the player model's: vr_flat_feet_test's lowest vertex 1.31 of the way to the toes).
static constexpr float  footToeTip   = 1.3f;
static constexpr float  footHeelBack = 0.35f;
[[nodiscard]] float     ankleHeight(int side);
[[nodiscard]] glm::vec3 climbOutward(int side);
void                    updateClimbing(const Body& b, float dt, bool legs);
// (ropes4) On a climbable rope (Climbing::ropeWrap, last frame's): the way (horizontal, world, eased by ropeWrap and
// the climb's weight) the hips at `pelvis` come in towards the rope, to a belly's depth this side of it. False: none.
[[nodiscard]] bool ropeHips(const glm::vec3& pelvis, glm::vec3& in, bool record = false);
// (ropepose) How far the body hangs on a climbable rope (0..1: ropeWrap eased, by the climb's weight; last frame's).
[[nodiscard]] float ropeHang();
void                logClimbing(const Body& b);

// ---- The body's pitch (vr_avatar_pitch.cpp) ----
// One pose state: the trunk (pelvis, spine, chest) turned `angle` degrees forward about the top of the neck, so the
// head stays where the headset (or the flat-screen eye) is; the arms reach the controllers from where the turned chest
// puts the shoulders, the legs hang from the turned hips and trail along the trunk by `legs`. A source sets the target
// (swimming; lying down, vr_prone: its own target, the legs on the floor), the ease is
// shared. Updated after solveTorso each frame (pose): solveTorso turns by last frame's angle, as with climbHang.
enum class PitchSource : int
{
    None,
    Swim,  // fully under water, off the bottom (vr_body_swim_tilt)
    Prone, // lying down (vr_prone: the server's box, vr_hull.cpp isProne), the legs on the floor behind
    Slide, // flat-screen sliding (vr_flat_slide: vr_flatmove.cpp), the trunk leant back, the legs out in front
    Mantle, // (mantleanim) a flat-screen mantle seen in third person: the trunk forward over the ledge (vr_flat_mantle_pitch)
};

struct BodyPitch
{
    float       angle{0.f};     // degrees now, the trunk forward (eased)
    float       rate{0.f};      // degrees a second (the ease's: continuous, so no pops either way)
    float       target{0.f};    // degrees, this frame's
    float       easeTime{0.8f}; // seconds the ease takes to cover 95% of a step
    float       legs{1.f};      // how much the legs' rest direction turns with the trunk (swimming: all of it)
    PitchSource source{PitchSource::None};
    // Lying down's share of the pose now (0 .. 1): the angle's share of lying down's own while it comes from lying down
    // (and while it eases back up from it). solveTorso straightens the crouched trunk by it (lying, the trunk is the
    // straight line the turn lays flat), solveLeg lays the legs on the floor behind by it.
    float lying{0.f};
    float lyingFrom{0.f}; // 1 once lying down set the angle, 0 once swimming did (the share above keeps to its source)
    float lyingAngle{90.f}; // degrees lying down's target was, last (the share's full)
    // liedown3: on the back, the bent neck's shift of the straight trunk's top (world units, backNeckShift at the
    // target's rise, times the back's share; zero otherwise): solveTorso moves the trunk's top by it times the lying share.
    glm::vec3 neckShift{0.f};
    // Sliding's share (flat-screen play's slide, vr_flat_slide_body_angle: a negative angle, the trunk leant back about
    // the neck so the hips come forward), kept like lying down's: solveTorso straightens the trunk by it, solveLeg lays
    // the legs out in front along the floor.
    // Its own spring (the angle's ease, towards 1 while sliding, 0 after): not the angle's share of the target, whose
    // target jumps where the neck comes low enough for the hips to reach the floor (6 to 23 degrees in a frame down
    // e1m1's ramp: the share dropped from 0.62 to 0.31, the shoulders and the gun 3.7 units forward in one frame).
    // For a target that holds still the two are the same (the spring is linear).
    float sliding{0.f};
    float slidingFrom{0.f};
    float slidingShare{0.f};
    float slidingRate{0.f};
    float slidingAngle{45.f};
    // (swimpouch) 1 once swimming set the angle (and while it eases back from it), 0 once another source did or the
    // trunk settled upright: the angle's share that is the swimming tilt's.
    float swimFrom{0.f};
    // (swimpouch) The gear's upright share (vr_gear_swim_upright): eased towards 1 while the angle is swimming's
    // (vr_gear_swim_upright_in), back to 0 after (vr_gear_swim_upright_out); the gear ignores the tilt by it
    // (gearSwimUntilt). Its own spring, as sliding's.
    float gearUpright{0.f};
    float gearUprightRate{0.f};
    // Swimming's inputs, as last seen (vr_body_pitch prints them).
    int      waterlevel{0};
    bool     onGround{false};
    float    ledgeDist{-1.f}; // units to the nearest ledge out of the water within vr_body_swim_tilt_ledge (-1: none)
    unsigned updates{0};      // frames updated (the body posed) since the last reset
};

extern BodyPitch bodyPitch;
// Swimming's target (the self-test feeds it directly).
struct SwimPitchIn
{
    bool  on{true};
    int   waterlevel{0};
    bool  onGround{false};
    float angle{45.f};      // degrees under water
    float ledgeDist{-1.f};  // units to a ledge out of the water (-1: none)
    float ledgeRange{64.f}; // units: within it, straightening (upright within a third of it)
    float climb{0.f};       // Climbing::weight: holding on takes the tilt out
};
[[nodiscard]] float swimPitchTarget(const SwimPitchIn& in);
// (swimpouch) One frame of the gear's upright share (BodyPitch::gearUpright): towards `on` (1: the angle is swimming's
// and vr_gear_swim_upright is on) over vr_gear_swim_upright_in, back over vr_gear_swim_upright_out.
void easeGearUpright(BodyPitch& p, bool on, float dt);
// Lying down's target: the turn (degrees) that puts the pelvis `drop` units under the neck's top (the neck's top over
// where the hips rest on the floor: vr_prone_hip_floor), the straight trunk `torso` long (the pelvis to the neck's top)
// with the pelvis `torsoBack` behind the neck; never past `most` (vr_prone_body_angle).
[[nodiscard]] float pronePitchTarget(float most, float drop, float torso, float torsoBack);
// Sliding's target: the lean back (degrees, positive; the pitch is its negative) that puts the pelvis `drop` units under
// the neck's top (the buttocks on the floor: vr_flat_slide_hip_floor), the same trunk; never past `most`
// (vr_flat_slide_body_angle). A neck too high for the hips to reach the floor: the lean that takes them lowest.
[[nodiscard]] float slidePitchTarget(float most, float drop, float torso, float torsoBack);
void                easePitch(float& angle, float& rate, float target, float easeTime, float dt);

// The trunk's turn now (about the body's left; identity upright), `share` of it (the legs': BodyPitch::legs).
[[nodiscard]] glm::mat3 bodyPitchTurn(const Body& b, float share = 1.f);
// Lying down, the flat-screen lean's roll of the lying trunk in place (flatmove::proneLeanRoll): about the body's
// forward through the top of the neck, after bodyPitchTurn; identity otherwise. Kept apart from the lying pose itself.
[[nodiscard]] glm::mat3 bodyLeanRollTurn(const Body& b);
// liedown2: how much the local headset body lies on its back (0 .. 1: the drawn roll's, proneroll::drawnRoll, 1 face
// up, 0 on a side or the belly), not yet times the lying share; 0 for another player's or a flat-screen body (no roll).
[[nodiscard]] float backShare();
// liedown3: lying on the back with the head nodded towards the chest (its up `hu` turned `flex` degrees past the
// trunk's line, the trunk `rise` degrees up from the floor), the neck and the upper back bend (vr_prone_back_neck long,
// `m2w` units a metre) instead of the straight trunk standing up under the skull's base: the shift (world units) of the
// straight trunk's top that puts its hips where the bent one has them. `hf`, `hu`: the head's forward and up.
[[nodiscard]] glm::vec3 backNeckShift(const glm::vec3& hf, const glm::vec3& hu, float rise, float m2w);
void                    updateBodyPitch(const hands::State& s, float dt);

// The lying body's probe (vr_avatar_lie.cpp): pose() hands it each posed body (kept only while vr_body_lie_report or
// vr_body_lie_test asks); initLie registers those commands.
void captureLieProbe(const Body& b, const hands::State& s);
void initLie();
// proneroll (vr_avatar_roll.cpp): vr_prone_roll_test, run from each posed local body (captureLieProbe).
void rollTestFrame(const Body& b, const hands::State& s);
void initRoll();
// lieback (vr_avatar_lieback.cpp): vr_prone_back_test, run from each posed local body (captureLieProbe).
void liebackTestFrame(const Body& b, const hands::State& s);
void initLieback();
// liedown2 (vr_avatar_situp.cpp): vr_prone_situp_test, run from each posed local body (captureLieProbe).
void situpTestFrame(const Body& b, const hands::State& s);
void initSitup();
// tpbody (vr_avatar_gaittest.cpp): vr_flattpbody_test, run from each posed local body.
void gaitTestFrame(const Body& b, const hands::State& s);
void initGaitTest();
// vr_legs_test (vr_avatar_legstest.cpp; legs): the walk and run cycle's planted feet, steps, knees and roll.
void legsTestFrame(const Body& b, const hands::State& s);
void initLegsTest();
// The tests' mock head looking `pitch` degrees down as a real head goes (vr_legs_test's look-down walk,
// vr_body_crouch_test's look at the pouch): the eyes swung about the neck's top (vr_body_eye_forward ahead of it,
// vr_body_eye_up over it, the body's scale), not turned in place as vr_mock_look turns them (that is the neck's top
// swung up and back about the eyes: the whole trunk moved). x: metres the eyes go up (0 or less), y: metres forward.
[[nodiscard]] glm::vec2 lookAboutNeck(float pitch);
// bodylean: vr_bodylean_test's frame (vr_avatar_leantest.cpp), from pose() on the local body; its command.
void leanTestFrame(const Body& b, const hands::State& s);
void initLeanTest();
// flatfeel: vr_flatfeel_test's frame (vr_avatar_feeltest.cpp), from pose() on the local body; its command.
void feelTestFrame(const hands::State& s);
void initFeelTest();
// torchrope t2: vr_ropetrunk_test's frame (vr_avatar_ropetest.cpp), from pose() on the local body; its command.
void ropeTestFrame(const hands::State& s);
void initRopeTest();
// bodysink: vr_body_plank_test's frame (vr_avatar_planktest.cpp), from pose() on the local body; its command.
void plankTestFrame(const Body& b);
void initPlankTest();
// vrbody: vr_body_stairs_test's frame (vr_avatar_stairstest.cpp), from pose() on the local body; its command.
void stairsTestFrame(const Body& b, const hands::State& s, const HandPose handPoses[2]);
void initStairsTest();

// The legs', climbing's and the pitch's state of one body, carried from frame to frame (the globals above are the body
// being posed): swapMotion (vr_avatar_legs.cpp) exchanges them with another body's (poseOther).
struct Motion
{
    Gait      gait;
    unsigned  footSteps[2]{0u, 0u};
    Water     water;
    Stance    stance;
    double    legsPosedAt{-1.0};
    Climbing  climbing;
    float     climbHang{0.f};
    BodyPitch bodyPitch;
    BodyLean  bodyLean;
};
void swapMotion(Motion& m);

} // namespace qvr::avatar::detail
