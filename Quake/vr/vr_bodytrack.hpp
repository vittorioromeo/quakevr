// vr_bodytrack.hpp -- body tracking (XR_FB_body_tracking with XR_META_body_tracking_full_body / _fidelity /
// _calibration: Quest 3's inside-out upper body and generated legs, through Virtual Desktop's VDXR), blended into the
// avatar's guessed pose (archive/ROUND22.md, "Body tracking").
//
// A source (the OpenXR backend, or the mock's synthetic body: vr_bodytrack_synth) submits the joints in the tracking
// space each frame; hands.cpp places them in the world with the head and the hands (place()); the avatar, the torso
// direction and the lean detection blend towards them by region (vr_bodytrack_torso, _arms, _legs), each region's
// weight eased in and out (no pops) as the tracking becomes good enough (active, confident, its joints valid) or stops.
// The controllers always own the hands: the arms take only the elbows' swivel about the shoulder-to-wrist line.

#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

namespace qvr
{
struct TrackingState;
}

namespace qvr::bodytrack
{

// XR_FULL_BODY_JOINT_*_META (openxr.h): the ones used here.
enum Joint : int
{
    Hips        = 1,
    SpineLower  = 2,
    SpineMiddle = 3,
    SpineUpper  = 4,
    Chest       = 5,
    Neck        = 6,
    Head        = 7,
    ArmUpperL   = 10, // the shoulder (the upper arm's root)
    ArmLowerL   = 11, // the elbow
    WristTwistL = 12, // the forearm's twist joint, by the wrist (valid without the hand's joints)
    WristL      = 19, // (the hand's: Virtual Desktop sends no hand joints with controllers)
    ArmUpperR   = 15,
    ArmLowerR   = 16,
    WristTwistR = 17,
    WristR      = 45,
    UpperLegL   = 70, // the hip joint
    LowerLegL   = 71, // the knee
    AnkleL      = 73,
    BallL       = 76,
    UpperLegR   = 77,
    LowerLegR   = 78,
    AnkleR      = 80,
    BallR       = 83,
    JointCount  = 84,
};

// Per joint: XrSpaceLocationFlags' position and orientation bits.
inline constexpr unsigned POS_VALID = 1u, POS_TRACKED = 2u, ROT_VALID = 4u, ROT_TRACKED = 8u;

// One frame from a source, in the tracking space (metres; +x right, +y up, -z forward).
struct Raw
{
    bool      active{false};   // XrBodyJointLocationsFB::isActive
    float     confidence{0.f}; // 0 .. 1
    int       fidelity{0};     // 0 unknown, 1 low, 2 high (XrBodyTrackingFidelityStatusMETA)
    int       calibration{0};  // 0 unknown, 1 valid, 2 calibrating, 3 invalid (XrBodyTrackingCalibrationStatusMETA)
    glm::vec3 pos[JointCount]{};
    unsigned  flags[JointCount]{};
};

// What the backend found and made (vr_bodytrack_status).
struct BackendStatus
{
    bool fbExtension{false};          // XR_FB_body_tracking enabled
    bool fullBodyExtension{false};    // XR_META_body_tracking_full_body
    bool fidelityExtension{false};    // XR_META_body_tracking_fidelity
    bool calibrationExtension{false}; // XR_META_body_tracking_calibration
    bool systemSupports{false};       // XrSystemBodyTrackingPropertiesFB::supportsBodyTracking
    bool trackerCreated{false};
    bool fullBodySet{false}; // the tracker made with XR_BODY_JOINT_SET_FULL_BODY_META
    bool highFidelityRequested{false};
    int  locateFailures{0};
    char error[96]{}; // the last failure (empty: none)
};
BackendStatus& backendStatus();

// A source's frame (once a frame, before hands.cpp's update).
void submit(const Raw& raw);

// Restart Body Tracking (vr_bodytrack_restart: the Body Tracking page's button; or the start-up watch, when the first
// seconds of joints after the tracker starts look broken, at most vr_bodytrack_auto_restart times a game): asked here,
// done by the source at its next frame. takeRestart: the source's question, once a frame; true (taken) when asked:
// the source restarts (the OpenXR tracker made again with its calibration reset), the joints here start over (the
// regions eased out and back in) and the start-up watch again.
void               requestRestart(const char* why);
[[nodiscard]] bool takeRestart();

// The mock (vr_backend_mock.cpp, after its head and hands are set): with vr_bodytrack_synth, a synthetic body (leans,
// twist, crouch, neck bend, elbows) that also moves the head as that body carries it, submitted as a source would.
// With vr_bodytrack_replay, instead: a recorded dump's frames (vr_bodytrack_dump), the head, the controllers and the
// tracked joints as they were.
void synthesize(TrackingState& t);
// vr_bodytrack_synth 2 (the mock): the synthetic body hung under the head as the frame's tracking has it (after a
// take's poses: vr_motion_play), the head left there.
void synthesizeUnderHead(TrackingState& t);

// hands.cpp, once a frame in VR after the head is placed: the joints into the world as the hands are (`base` the world
// point under the head's tracking-space floor point `floorBelowHead`, `turnYaw` the play space's turn, `m2u` units per
// metre), smoothed (vr_bodytrack_smooth), and the regions' weights eased. `head`: the headset in the tracking space
// (the start-up watch: the tracked head joint far from it is a broken start).
void place(const glm::vec3& base, const glm::vec3& floorBelowHead, const glm::vec3& head, float turnYaw, float m2u);

// The regions' blend weights now (0: today's guesses alone, bit-identical).
[[nodiscard]] float torsoWeight();
[[nodiscard]] float legWeight(int side);

// The torso: the spine's tilt (hips to chest) from the vertical, `dir` its horizontal direction in the world (unit;
// zero when upright), `tilt` radians; the chest's twist from the hips (degrees, left positive); the hips' yaw.
struct Trunk
{
    float     weight{0.f};
    glm::vec3 dir{0.f};
    float     tilt{0.f};
    float     twist{0.f};
    float     hipsYaw{0.f};
};
[[nodiscard]] Trunk trunk();

// The torso direction (hands::State::bodyYaw) with the tracked hips' yaw blended in (torso weight).
[[nodiscard]] float bodyYaw(float estimated);

// How sure the head's offset from the box (`offMetres`, world axes, metres) is a lean, with the tracked spine's tilt
// blended in: a lean tilts the spine as far as the head went; a step (or a neck bend) does not.
[[nodiscard]] float leanSure(float estimated, const glm::vec2& offMetres);

// solveArm: the elbow swung about the shoulder-to-wrist line towards the tracked elbow's side (arm weight).
void swivelElbow(int side, const glm::vec3& shoulder, const glm::vec3& wrist, glm::vec3& elbow, glm::vec3& bend);

// solveArm: the tracked shoulder (the upper arm's joint) and elbow (world) and the weight the arm takes them by beyond
// the swivel (the arm weight times vr_bodytrack_arm_fit): the clavicle turns the shoulder towards the tracked one, the
// upper arm and forearm take the lengths that put the elbow on the tracked one. False (weight 0) when not.
bool trackedArm(int side, glm::vec3& shoulder, glm::vec3& elbow, float& weight);

// solveArm's fit of the drawn arm, as it went (vr_bodytrack_stats, vr_bodytrack_dump): the weight it took, whether the
// shoulder's turn met its limit, the clavicle's or a bone's length its clamp, and the elbow's miss (world units).
struct ArmFit
{
    float weight{0.f};
    bool  turnLimited{false}, clavicleClamped{false}, upperClamped{false}, foreClamped{false};
    float upperShare{1.f}, foreShare{1.f}; // the bones' lengths taken, as shares of their own
    float miss{0.f};
};
void armFitted(int side, const ArmFit& fit);

// solveLeg: the foot's target and the knee's direction towards the tracked leg's, scaled to the avatar's leg (`hip`,
// thigh and shin lengths). Generated and external legs each have a separate gait blend.
struct FootAxes
{
    glm::vec3 forward{}, up{};
    float     weight{}, tracking{}, stretch{1.f};
};
FootAxes leg(int              side,
             const glm::vec3& hip,
             float            thigh,
             float            shin,
             float            floorZ,
             float            keep,
             float            gait,
             bool             flat,
             glm::vec3&       target,
             glm::vec3&       kneeDir);

// The avatar as posed (avatar.cpp's pose()): for the debug skeleton beside it and the error log (vr_bodytrack_stats).
struct Posed
{
    glm::vec3 pelvis, top, neutral; // the spine from the pelvis to the top of the neck; `neutral` its upright direction
    glm::vec3 fwd;
    glm::vec3 shoulder[2], elbow[2], wrist[2]; // [0] left
    glm::vec3 hip[2], knee[2], ankle[2];
    float     leanHold;
};
void posed(const Posed& p);

// Body Calibration's samples (vr_bodycal.cpp): this frame's joints in the world (the placed, smoothed ones), when the
// source is live and active. Each joint's weight: the source's confidence, times 1 for the upper body's (valid: Virtual
// Desktop flags none of it tracked) and a leg's flagged tracked, GUESSED_WEIGHT for a leg's only inferred (Quest 3's
// generated legs: a weak prior); 0 not valid. The wrists fall back to the forearms' twist joints.
enum CalJoint : int
{
    CalShoulderL,
    CalShoulderR,
    CalElbowL,
    CalElbowR,
    CalWristL,
    CalWristR,
    CalHips,
    CalNeck,
    CalHipL,
    CalHipR,
    CalKneeL,
    CalKneeR,
    CalAnkleL,
    CalAnkleR,
    CalJointCount
};
inline constexpr float GUESSED_WEIGHT = 0.2f;
struct Sample
{
    glm::vec3 pos[CalJointCount]{};
    float     weight[CalJointCount]{};
};
[[nodiscard]] bool sample(Sample& out);

// Whether tracking data comes in now (the source live and active), and the Body page's line saying so (with the
// extensions and the fidelity).
[[nodiscard]] bool        available();
[[nodiscard]] const char* availabilityLine();

void registerCommands(); // vr_bodytrack_status, vr_bodytrack_stats, vr_bodytrack_dump, vr_bodytrack_restart(_test)

} // namespace qvr::bodytrack
