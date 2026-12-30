// vr_avatar.cpp -- see vr_avatar.hpp. The legs are vr_avatar_legs.cpp, the climbing feet vr_avatar_climb.cpp; what
// they share is vr_avatar_internal.hpp.

#include "q_types.h"
#include "vr_hand.hpp"
#include <stdio.h>
#include "vr_modelmetadata.hpp"
#include "vr_axestick.hpp"
#include "vr_trace_client.hpp"
#include "vr_avatar.hpp"
#include "vr_arm_dimensions.hpp"
#include "vr_avatar_internal.hpp"
#include "vr_bodyaction_view.hpp"
#include "vr_caldemo.hpp"
#include "vr_protocol.hpp"
#include "vr_agarmor.hpp"
#include "vr_playersteps.hpp"
#include "vr_selfcollide.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/exponential.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "view.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr_hands.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatkick.hpp"
#include "vr_flatlegsweep.hpp"
#include "vr_proneroll.hpp"
#include "vr_slide.hpp"
#include "vr_flatmove.hpp"
#include "vr_flatsight.hpp"
#include "vr_flattp.hpp"
#include "vr_flycam.hpp"
#include "vr_sightalign.hpp"
#include "vr_units.hpp"
#include "vr_flatfgrab.hpp"
#include "vr_backend.hpp"
#include "vr_bodycal.hpp"
#include "vr_body.hpp"
#include "vr_bodytrack.hpp"
#include "vr_box3d.hpp"
#include "vr_climb.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "tunables/vr_tunables_embed.hpp"
#include "tunables/vr_tunables_body.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "tunables/vr_tunables_rope.hpp"
#include "vr_lines.hpp"
#include "vr_motion.hpp"
#include "vr_profile.hpp"
#include "vr_ragdoll.hpp"
#include "vr_seat.hpp"
#include "vr_seated.hpp"
#include "vr_view.hpp"
#include "vr_mpavatar.hpp"
#include "vr_move.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Copysign.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "vr_zancle.hpp"
#include "vr_rig2.hpp"


#include "vr_geom.hpp"
#include "vr_api_host.h"
#include "vr_api_render.h"
#include "vr_mem.hpp"

namespace qvr::avatar
{
using namespace detail;

namespace
{
// The arms' easing from one frame to the next, per side (solveArm: the main thread's frame).
struct ArmEase
{
    float  swivel[2]{0.f, 0.f};       // the elbow's swing about the shoulder-wrist line (easing the wrist)
    double swivelTime[2]{-1.0, -1.0}; // when it was set (-1: never)
    float  out[2]{0.f, 0.f};          // the elbow's swing out of the torso
    double outTime[2]{-1.0, -1.0};
    // (mantle3) A flat mantle's arm: the elbow as drawn last (from its shoulder: its swivel about the
    // shoulder-to-wrist line eased from there), how long since the mantle let it go (catching up with the solved one),
    // and when it was set (-1: not on a mantle).
    glm::vec3 mantleElbow[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float     mantleOff[2]{0.f, 0.f};
    double    mantleTime[2]{-1.0, -1.0};
    float     twist[2]{0.f, 0.f}; // the forearm's twist (kept continuous past a half turn)
    float  embed[2]{0.f, 0.f}; // 0..1: the hand on a blade in a body, its arm's stretch eased in (vr_embed_arm_stretch)
    double embedTime[2]{-1.0, -1.0}; // when it was last eased
    float  embedGapCm[2]{0.f, 0.f};  // cm the wrist was past that stretch, last solved
    float embedPastCm[2]{0.f, 0.f}; // cm the wrist was past the most the arm reaches (signed: negative within it), last solved
    float flatHeld[2]{1.f, 1.f}; // flat play: the stretch kept while the hand is on a blade (armStretchNow)
    glm::vec3 pastSeen[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // the blade each hand was on as drawn as embedPastCm was measured
    glm::vec3 pastEye{0.f};                                // and the eye then
    glm::vec3 reachShoulder[2]{glm::vec3{0.f},
                               glm::vec3{0.f}}; // (embedReachNow) the shoulder from the eye, in player-yaw-local axes
    float     reachMost[2]{0.f, 0.f};           // the most the arm's wrist reaches then (units)
    glm::vec3 reachHead{0.f}; // (ropefix4) the head your body was last posed under (pose's: the view's ride on it)
    bool      reachValid[2]{false, false};
    float     stretched[2]{1.f, 1.f}; // the arm's stretch taken, last solved (1: none; up to armStretchNow)
    float wristGap[2]{0.f, 0.f}; // (climbfix) units from the drawn wrist to the arm's end, your own body last solved
    float upperLen[2]{0.f, 0.f}; // (mantleanim) the upper arm's and the forearm's lengths, unstretched (world units),
    float foreLen[2]{0.f, 0.f};  // your own body last solved
    // (ladderelbow, keepBend) the elbow from the shoulder as last solved from its pole (in the chest's axes: forward,
    // up, their cross), when (vr_gametime; -1: never) and whether its bend was still turning towards the pole's; and
    // the same as of the solve before that time (a second solve in one frame starts from there, not from itself).
    glm::vec3 keepElbow[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    double    keepTime[2]{-1.0, -1.0};
    bool      keepLag[2]{false, false};
    glm::vec3 keepPrev[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    double    keepPrevTime[2]{-1.0, -1.0};
    bool      keepPrevLag[2]{false, false};
    // (ladderpose, catchUpElbow) the elbow from the shoulder as last drawn (the chest's axes, as keepElbow) and when
    // (vr_gametime; -1: never); and the same as of the solve before that time (a second solve in one frame starts there).
    glm::vec3 catchElbow[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    double    catchTime[2]{-1.0, -1.0};
    glm::vec3 catchPrev[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    double    catchPrevTime[2]{-1.0, -1.0};
};
// The pose being drawn: skinning matrices in model bone order (the model has JointCount bones).
struct Posed
{
    const entity_t*                   ent{nullptr};
    const qmodel_t*                   model{nullptr}; // (with `frame`: kept by hide())
    glm::vec3                         origin{0.f};    // the entity's
    float                             scale{0.f};
    za::Array<float, JointCount * 12> skin{};
    za::U32                           stumpMask{0};
    float                             stumpReach{0.f};
    za::Array<float, JointCount * 12> shadowSkin{}; // skin with the neck and head drawn (the shadow maps': shadowLight)
    glm::vec3                         eyes{0.f};    // the head this frame (world)
    float                             m2w{0.f};     // world units per metre
    bool                              shadowHead{false}; // the light being drawn casts the head's shadow (shadowLight)
    glm::vec3                         wrist[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // per hand
    glm::vec3                         forearm[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    Shoulder                          shoulders[2]; // per side
    bool                              legs{false};
    glm::vec3                         thighJoint[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // per side, in the pelvis's frame
    glm::mat3                         thighNow[2]{glm::mat3{1.f}, glm::mat3{1.f}};
    glm::mat3                         thighStill[2]{glm::mat3{1.f}, glm::mat3{1.f}};
    float climb{0.f}; // (ropes8b) the climbing pose's weight as posed (climbHang): Follower::thigh's gear on the hips
    int   frame{-1};  // (mantleelbow) host_framecount when posed (shoulderLastPosed: kept by hide())
    // (vrbody) The drawn hands' palms as posed: the hands gearPoint goes by, the same on his own client and on a copy.
    glm::vec3 palm[2]{};
    // (beltgear) The state it was posed from, besides its head (Skeleton::head): which state the Follower may carry
    // the gear on this pose's trunk for (a flat-screen body's own).
    float     bodyYaw{0.f};
    glm::vec3 headAngles{0.f};
    bool      flat{false}; // posed as flat-screen play's own body (localFlat)
};


// The forearms' frames as last posed or solved (forearmFrame), per hand: the twist, about the forearm's axis from
// its untwisted axes, at the elbow (none), at each twist joint and at the wrist (the hand's whole roll).
constexpr int twistJoints = 4;
struct ForearmTwist
{
    bool      valid{false};
    glm::vec3 elbow{0.f};
    glm::mat3 untwisted{1.f}; // the forearm bone's axes
    glm::mat3 hand{1.f};      // the hand bone's
    float     length{0.f};
    float     places[twistJoints + 2]{};
    float     angles[twistJoints + 2]{}; // radians
};

// Per-body pose and history, updated in place.
struct BodyState
{
    int          frame{-1};     // host_framecount it was last posed
    double       posedAt{-1.0}; // realtime then (a body not posed for a while starts afresh)
    Motion       motion;
    ArmEase      armEase;
    ForearmTwist forearms[2];
    Posed        posed;
    Skeleton     skeleton;
    bool         bareArms{false};
};

struct RemotePose
{
    const Subject&    subject;
    bodyaction::Actor actor;
    BodyState&        body;
};
struct NeckBend
{
    bool  valid{false};
    float total{0.f};   // off the chest's line
    float forward{0.f}; // towards the chest's front (+) or back (-)
    float side{0.f};    // towards the body's left (+) or right (-)
};

struct ArmCostTrace
{
    static constexpr int count = 24;
    bool                 want  = false;
    float                cost[count]{};
};

struct ElbowWatch
{
    glm::vec3  elbow[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3  wrist[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3  poleElbow[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    int        frame[2]{-10, -10};
    ElbowSteps steps[2];
};

struct ViewBodies
{
    BodyState         self;
    NeckBend          lastNeckBend;
    ArmCostTrace      costTrace;
    ElbowWatch        elbowWatch;
    glm::vec3         debugHead{};
    int               debugFrame{-1};
    int               toolCameraFrame{-1};
    const RemotePose* remote{};

    [[nodiscard]] BodyState& body()
    {
        return remote ? remote->body : self;
    }
};

[[nodiscard]] ViewBodies& viewBodies(seat::Seat& owner)
{
    return seat::part<ViewBodies>(owner, seat::Part::AvatarSelf);
}
// The seat whose view poses, yours and the other players' bodies as it sees them: the avatar's one reading of it. What
// is your own body's alone (your lean, your slide, your box on the server) is asked of detail::ownSeat() instead, which
// is no seat while another player's body is posed.
[[nodiscard]] seat::Seat& posingSeat()
{
    return seat::current();
}
[[nodiscard]] ViewBodies& viewBodies()
{
    return viewBodies(posingSeat());
}
[[nodiscard]] BodyState& activeBody()
{
    return viewBodies().body();
}

// posedMesh's buffer (the main thread: the player's gore binding its wounds, the flat sweep).
struct PosedMeshScratch
{
    za::Vector<unsigned char> vertPart; // a surface's vertices' parts
    auto                      members()
    {
        return qvr::mem::list(vertPart);
    }
};
mem::Scratch<PosedMeshScratch> posedMeshScratch{"avatar posed mesh"};


// The twist joints' places along the forearm, from the elbow (make_vrbody.py's TWISTS: at its rings).
constexpr float twistPlaces[twistJoints] = {0.05f / 0.26f, 0.12f / 0.26f, 0.19f / 0.26f, 0.225f / 0.26f};

constexpr const char* jointNames[JointCount] =
    {"pelvis",       "spine",        "chest",        "neck",         "head",         "clavicle_l",
     "upperarm_l",   "forearm_l",    "hand_l",       "clavicle_r",   "upperarm_r",   "forearm_r",
     "hand_r",       "thigh_l",      "calf_l",       "foot_l",       "thigh_r",      "calf_r",
     "foot_r",       "foretwist1_l", "foretwist2_l", "foretwist3_l", "foretwist4_l", "wrist_l",
     "foretwist1_r", "foretwist2_r", "foretwist3_r", "foretwist4_r", "wrist_r"};

constexpr int parentOf[JointCount] =
    {-1,        Pelvis,    Spine,    Chest,    Neck,     Chest,    ClavicleL, UpperArmL, ForearmL, Chest,
     ClavicleR, UpperArmR, ForearmR, Pelvis,   ThighL,   CalfL,    Pelvis,    ThighR,    CalfR,    ForearmL,
     ForearmL,  ForearmL,  ForearmL, ForearmL, ForearmR, ForearmR, ForearmR,  ForearmR,  ForearmR};

// The first of a side's forearm helper joints (ForeTwist1 .. 4, then Wrist).
[[nodiscard]] constexpr int foreHelpers(int side)
{
    return side == 0 ? ForeTwist1L : ForeTwist1R;
}

} // namespace

namespace detail
{

// Columns: x along `dir`, z towards `hint`, y = z x x (make_vrbody.py's frame()).
[[nodiscard]] glm::mat3 basis(const glm::vec3& dir, const glm::vec3& hint)
{
    const glm::vec3 x = safeNormalize(dir);
    glm::vec3       z = hint - x * glm::dot(hint, x);
    if (glm::length(z) < 1e-5f)
    {
        z = glm::cross(x, za::abs(x.z) < 0.9f ? UP : FWD);
    }
    z = glm::normalize(z);
    return glm::mat3(x, glm::cross(z, x), z);
}

} // namespace detail

namespace
{

// Built before main (no first-call guard): read by any thread.
const Bind bindPose = []
{
    Bind r{};
    r.pos[Pelvis] = {0.f, 0.f, 0.95f};
    r.pos[Spine]  = {-0.01f, 0.f, 1.10f};
    r.pos[Chest]  = {-0.01f, 0.f, 1.28f};
    r.pos[Neck]   = {-0.01f, 0.f, 1.47f};
    r.pos[Head]   = {0.f, 0.f, 1.57f};

    const float s30 = za::sin(glm::radians(30.f));
    const float c30 = za::cos(glm::radians(30.f));
    for (int side = 0; side < 2; side++)
    {
        const float sy   = side == 0 ? 1.f : -1.f;
        const int   clav = side == 0 ? ClavicleL : ClavicleR;
        r.pos[clav]      = {0.f, 0.03f * sy, 1.43f};
        r.pos[clav + 1]  = {-0.01f, 0.19f * sy, 1.42f};
        r.pos[clav + 2]  = r.pos[clav + 1] + glm::vec3{0.f, upperArmM * s30 * sy, -upperArmM * c30};
        r.pos[clav + 3]  = r.pos[clav + 2] + glm::vec3{0.f, forearmM * s30 * sy, -forearmM * c30};

        const int thigh  = side == 0 ? ThighL : ThighR;
        r.pos[thigh]     = {0.f, 0.09f * sy, 0.92f};
        r.pos[thigh + 1] = {0.f, 0.09f * sy, 0.50f};
        r.pos[thigh + 2] = {-0.02f, 0.09f * sy, 0.08f};
        r.toe[side]      = {0.15f, 0.09f * sy, 0.02f};
    }

    for (int j : {Pelvis, Spine, Chest, Neck})
    {
        r.rot[j] = basis(r.pos[j + 1] - r.pos[j], FWD);
    }
    r.rot[Head] = basis(UP, FWD);
    for (int side = 0; side < 2; side++)
    {
        const int clav  = side == 0 ? ClavicleL : ClavicleR;
        r.rot[clav]     = basis(r.pos[clav + 1] - r.pos[clav], UP);
        r.rot[clav + 1] = basis(r.pos[clav + 2] - r.pos[clav + 1], BACK);
        r.rot[clav + 2] = basis(r.pos[clav + 3] - r.pos[clav + 2], BACK);
        r.rot[clav + 3] = basis(r.pos[clav + 3] - r.pos[clav + 2], BACK);
        for (int k = 0; k <= twistJoints; k++)
        {
            const int j = foreHelpers(side) + k;
            r.pos[j]    = glm::mix(r.pos[clav + 2], r.pos[clav + 3], k < twistJoints ? twistPlaces[k] : 1.f);
            r.rot[j]    = r.rot[clav + 2];
        }

        const int thigh  = side == 0 ? ThighL : ThighR;
        r.rot[thigh]     = basis(r.pos[thigh + 1] - r.pos[thigh], FWD);
        r.rot[thigh + 1] = basis(r.pos[thigh + 2] - r.pos[thigh + 1], FWD);
        r.rot[thigh + 2] = basis(r.toe[side] - r.pos[thigh + 2], UP);
    }

    for (int j = Pelvis + 1; j < JointCount; j++)
    {
        const int p = parentOf[j];
        r.offset[j] = glm::transpose(r.rot[p]) * (r.pos[j] - r.pos[p]);
    }
    return r;
}();

} // namespace

namespace detail
{

const Bind& bind()
{
    return bindPose;
}

} // namespace detail

namespace
{

// A joint's offset from its parent, in the parent's bind frame, in metres.
[[nodiscard]] const glm::vec3& localOffset(int joint)
{
    return bind().offset[joint];
}

} // namespace

namespace detail
{

[[nodiscard]] float boneLength(int from, int to)
{
    return glm::distance(bind().pos[from], bind().pos[to]);
}

} // namespace detail

namespace
{

// A turn in the body's frame: `pitch` degrees tips its up towards its forward (about its left), `yaw` turns its forward
// towards its left (about the vertical), `roll` tips its up towards its right (about its forward).
[[nodiscard]] glm::mat3 bodyTurn(const Body& b, float pitch, float yaw, float roll)
{
    return glm::mat3_cast(glm::angleAxis(glm::radians(yaw), UP) * glm::angleAxis(glm::radians(pitch), b.left) *
                          glm::angleAxis(glm::radians(roll), b.fwd));
}

} // namespace

namespace detail
{

Motion& activeMotion()
{
    return activeBody().motion;
}

const Subject* activeSubject()
{
    const auto* remote = viewBodies().remote;
    return remote ? &remote->subject : nullptr;
}

seat::Seat* ownSeat()
{
    auto& posing = posingSeat();
    return viewBodies(posing).remote ? nullptr : &posing;
}


float metresToUnits()
{
    const auto* subject = detail::activeSubject();
    return subject ? subject->metresToUnits : units::metresToUnits();
}

float eyeHeight()
{
    const auto* subject = detail::activeSubject();
    return subject ? subject->eyeHeight : units::eyeHeight();
}

float bodyScale()
{
    const auto* subject = detail::activeSubject();
    return subject ? subject->eyeHeight / units::modelEyeHeight : units::bodyScale();
}

bool localFlat()
{
    const auto* subject = detail::activeSubject();
    return !subject && flatplay::active();
}

glm::vec3 velocity()
{
    const auto* subject = detail::activeSubject();
    return subject ? subject->velocity : glm::vec3{cl.velocity[0], cl.velocity[1], cl.velocity[2]};
}

bool onGround()
{
    const auto* subject = detail::activeSubject();
    return subject ? subject->onGround : cl.onground;
}

bodycal::Arms arms()
{
    const auto* subject = detail::activeSubject();
    return subject ? subject->arms : bodycal::ownArms();
}

// World position of `joint` from its posed parent.
[[nodiscard]] glm::vec3 childPos(const Body& b, int joint)
{
    const Bone& p = b.bones[parentOf[joint]];
    glm::vec3   o = localOffset(joint) * (b.m2w * p.size);
    o.x *= p.stretch;
    return p.pos + p.rot * o;
}

} // namespace detail

namespace
{

// The legs fitted to the height you stand at (vr_body_leg_fit; archive/ROUND22.md, "Body and Equipment"). The body is scaled to
// the Height setting (vr_height_calibration) and hangs from the head: standing taller than it (a Height set low), the
// legs were too short and the feet hung in the air (eyes at 1.70 m, Height 1.55: the ankles 23 cm up), standing lower
// (a Height set high) the knees stayed bent and the body crouched; Body Calibration fixed it only by measuring the
// height again. Here the legs (hip to ankle; the feet keep the body's size) are lengthened or shortened so that, at the
// height the headset sees you stand at (hands::State::standingHeight, learnt as Leaning Detection learns it: it rises
// quickly as you stand up straighter, settles slowly), the feet reach the floor with the knees straight, between 0.75
// and 1.3 times; the crouch is measured from there too. Sets b.legM2w; returns how much higher than the scaled body
// that stands (world units). Seated, with the reference poses (standingHeight their own height) or off: none.
[[nodiscard]] float legFit(const hands::State& s, Body& b, float floorLift)
{
    b.legM2w              = b.m2w;
    const float m2u       = detail::metresToUnits();
    const float scaledFor = b.m2w / m2u * units::modelEyeHeight; // the eye height the body is scaled to
    if (!vr_body_leg_fit.value || posedSeated() || s.standingHeight <= 0.f)
    {
        return 0.f;
    }
    const float leg = (boneLength(ThighL, ThighL + 1) + boneLength(ThighL + 1, ThighL + 2)) * b.m2w;
    if (leg <= 0.f)
    {
        return 0.f;
    }
    // (flatfeet: the floor raised to the box's by `floorLift` units, the standing eyes that much nearer it)
    const float fit = CLAMP(0.75f, 1.f + ((s.standingHeight - scaledFor) * m2u - floorLift) / leg, 1.3f);
    b.legM2w        = b.m2w * fit;
    return (fit - 1.f) * leg;
}

// adspose (FLATPLAY.md, "Seen from outside"): the local flat-screen body is drawn from outside its eyes this frame (the
// third-person camera away from them, the orbit aid): posed for being seen, the head at the eye, not for the eye's view.
[[nodiscard]] bool localSeenFromOutside()
{
    return localFlat() && (flattp::away() || flatplay::orbit.dist > 0.f);
}

// A flat-screen player's gun with a sight line, seen from outside: another's as his copy draws it (Subject::sight), or
// the local body's own seen from outside; the one whose rear sight is nearest `eye`. False: none, or a headset player.
struct GunSight
{
    glm::vec3 rear{0.f}, front{0.f};
    int       hand{HAND_MAIN};
};
[[nodiscard]] bool gunSight(const hands::State& s, const glm::vec3& eye, GunSight& out)
{
    const auto* subject = detail::activeSubject();
    if (posingOther())
    {
        out = GunSight{subject->sightRear, subject->sightFront, subject->sightHand};
        return subject->sight;
    }
    if (!localSeenFromOutside())
    {
        return false;
    }
    float best = 1e9f;
    for (int h = 0; h < HAND_COUNT; h++)
    {
        view::WeaponFrame           wf;
        const sightalign::SightLine line = view::weaponFrame(s, h, wf) ? sightalign::sightLine(wf.model)
                                                                       : sightalign::SightLine{};
        const glm::vec3             rear{wf.modelToWorld * glm::vec4{line.rear, 1.f}};
        if (line.valid && glm::distance(rear, eye) < best)
        {
            best = glm::distance(rear, eye);
            out  = GunSight{rear, glm::vec3{wf.modelToWorld * glm::vec4{line.front, 1.f}}, h};
        }
    }
    return best < 1e9f;
}

// The head of a flat-screen player on his sights, seen from outside (vr_flat_seen_*): his eye is on the sight line
// behind the rear sight (the ironsight solved the gun so: vr_flatsight.cpp), so the drawn head is put there, looking
// along the sights, tilted onto the stock (the cheek weld) with its middle off the line away from the gun, the aiming
// eye over it; the chest pitched by a share of the look, the shoulders going up and down with the gun. `w` how far on
// the sights the gun is (0: not: the sight line off the look, or off the eye, or the rear sight not ahead of it), eased
// so that the ironsight's travel takes the head there and back. Its middle eye `mid` and its turn `rot` (solveTorso's
// basis: x up, z forward).
struct SeenAds
{
    float     w{0.f};
    glm::vec3 mid{0.f};
    glm::mat3 rot{1.f};
    float     chest{0.f};
    glm::vec3 dir{0.f}, up{0.f}, right{0.f}; // the sight line's way, its up and right (untilted)
    int       hand{HAND_MAIN};
};
[[nodiscard]] SeenAds seenAds(const hands::State& s, const glm::vec3& eye, const glm::vec3& hf, const glm::vec3& hu)
{
    SeenAds  out;
    GunSight g;
    // (avatarikfix) Gate local seenAds by actual ADS pose share so a hipfired 2H weapon (e.g. shotgun) bobbing near
    // the eye line never false-triggers ADS and jerks walkShare / torso lean / legs every few steps.
    const float localAds = posingOther() ? 1.f : flatsight::poseShare();
    if (vr_flat_seen_ads.value == 0.f || localAds <= 0.f || !gunSight(s, eye, g))
    {
        return out;
    }
    const float len = glm::distance(g.front, g.rear);
    if (len < 1.f)
    {
        return out;
    }
    const glm::vec3 dir  = (g.front - g.rear) / len;
    const glm::vec3 back = eye - g.rear;
    const float     t    = glm::dot(back, dir); // (negative: the eye behind the rear sight)
    const float     off  = glm::length(back - dir * t);
    // (On the look: within 14 degrees all, none past 25; the eye within 1.8 units of the line, none past 4 -- rejects
    // hipfire 2H weapons at ~5-6 units off for remote MP avatars too; the rear sight ahead of the eye by up to 22, none
    // past 30.)
    out.w = localAds * geom::smooth01((glm::dot(dir, hf) - 0.906f) / 0.064f) * (1.f - geom::smooth01((off - 1.8f) / 2.2f)) *
            (1.f - geom::smooth01((-t - 22.f) / 8.f)) * geom::smooth01((2.f - t) / 2.f);
    if (out.w <= 0.f)
    {
        return out;
    }
    const glm::vec3 up    = safeNormalize(hu - dir * glm::dot(hu, dir), UP);
    const glm::vec3 right = safeNormalize(glm::cross(dir, up), -FWD);
    const float side = g.hand == HAND_OFF ? -1.f : 1.f; // (the gun's side: HAND_OFF is the left controller, left-handed too)
    // (the head at the eye, which the ironsight stood behind the rear sight: only the cheek's offset off it, not snapped
    // onto the line, which a gun held off the eye's line by up to 3 units took the drawn eyes away from his own)
    out.mid = eye - right * (side * za::clamp(vr_flat_seen_cheek_side.value, 0.f, 4.f));
    const glm::vec3 tilted = glm::angleAxis(glm::radians(side * za::clamp(vr_flat_seen_cheek_roll.value, 0.f, 30.f)), dir) *
                             up;
    out.rot   = basis(tilted, dir);
    out.chest = s.headAngles.x * za::clamp(vr_flat_seen_chest.value, 0.f, 1.f);
    out.dir   = dir;
    out.up    = up;
    out.right = right;
    out.hand  = g.hand;
    return out;
}

// solveArm on the sights seen from outside (Body::seenAds): the elbows' way off the gun's down, out at the arm's side
// by these shares of it (the gun hand's well out: a rifleman's raised a little; the other under the fore-end), the gun
// hand's a little back along the line.
constexpr float ropeHipsMostDeg = 45.f; // the trunk turned at most this far about the neck towards a rope (ropeHips)
constexpr float seenGunElbowOut = 0.8f;
constexpr float seenSupportElbowOut = 0.25f;
constexpr float seenGunElbowBack    = 0.f;

// The spine from the head. The top of the neck is found behind and below the eyes. A crouch lowers
// the pelvis straight down under the neck (the legs bend) and tilts the back forward about it, as a
// person crouching does; when the pelvis can go no lower, the back bends further.
//
// Leaning (the head off the box's middle, hands::State::lean, where the body stands: vr_lean_radius,
// vr_lean_detect): the back tilts towards the lean about the hips, which stay over the feet, as far as
// the head has gone down for it (a tilt swings the head down on an arc); the hips shift the rest of the
// way (a lean with the head kept high: the legs slant).
//
// The crouched pose (vr_body_crouch_*, `crouchPose`; off for the reference poses): as deep as the body crouches
// (crouchPoseWeight), the neck sits further from the eyes, the trunk (pelvis, spine, chest) moves and the spine and chest
// turn about the spine's base, the pelvis moves and tips on top; the shoulders and the elbows in solveArm.
// flatfeet: a player's box's feet under its origin (Quake's player box, crouched too: the crouch lowers its top), and the
// most a flat-screen body's floor is moved to it (units: a body height at the ends of vr_flat_body_height's range).
constexpr float crouchSeat = 0.52f; // (avatarikfix) crouched pelvis least height (leg share): natural squat & neck clearance
constexpr float flatBoxFeet  = 24.f;
constexpr float flatLiftMost = 24.f;

// (neckgap) The local body's neck as last posed (solveTorso, not posingOther): its bend off the chest's line, degrees
// (vr_body_neck_report; the body's neck skirt, make_vrbody.py, keeps any bend closed onto the torso).

// (terrainik6) The trunk's ride down with the ground under the body being posed, world units (<= 0 but for a landing's
// rebound): the gait's terrainDrop (a slope under the box, a lower step under a foot: updateGait) and a landing's dip,
// by `share`, within the leg's reach (`leg`: its length, world units).
// vrbody (his VR note start_2026-12-12_17-11-15: over a stair step's edge "my IK body will go down a lot and my head
// will stay up ... my shoulders go much lower than they're supposed to be and it doesn't match the position of the
// camera"): only a flat-screen body's. Its view rides down with it (VR_FlatViewDrop, terrainDropZ); a headset's eye is
// where the player's head is, so the trunk hung from it stays fitted to it (the head on the neck, the shoulders and
// the arms where the hands expect them) and the foot over the lower step hangs as far as the leg goes. Every copy of
// the body the same: its owner's, another client's, another seat's (Subject::flat).
// On a slope (Gait::onSlope; never on a step's level tread) the headset's trunk gives headsetSlopeGive of the leg (2.5
// units: the neck's and the spine's own slack, the shoulders still in the hands' reach), so the feet hang less over a
// ramp the box's corner holds the body up from.
constexpr float headsetSlopeGive = 0.1f;
// (vrbody) A drawn hand's palm (gearPoint's hand: a copy's state carries no hands, its drawn ones do).
[[nodiscard]] glm::vec3 palmOf(const HandPose& h)
{
    return h.wrist + h.forward * 3.5f;
}

[[nodiscard]] float groundDrop(float leg, float share, bool flatBody)
{
    auto& gait = detail::activeMotion().gait;
    return flatBody ? za::clamp((gait.terrainDrop + gait.landDip) * share, -0.55f * leg, 0.28f * leg)
                    : za::clamp(gait.terrainDrop * share * gait.onSlope, -headsetSlopeGive * leg, 0.f);
}

// `walkMotion` false: without the walk's trunk motion (gaitTrunk, leanTrunk): Follower::walkTurn's reference.
// (`walkMotion`: the share of the walk's trunk motion and the lean taken, 0 .. 1: the Follower's gear takes less.)
void solveTorso(const hands::State& s, Body& b, float scale = 0.f, bool crouchPose = true, float walkMotion = 1.f, bool recordRope = false)
{
    auto&       motionState = detail::activeMotion();
    auto&       bodyPitch   = motionState.bodyPitch;
    auto&       climbHang   = motionState.climbHang;
    auto&       climbing    = motionState.climbing;
    const auto* subject     = detail::activeSubject();
    auto&       water       = motionState.water;
    const Bind& bd          = bind();
    b.m2w                   = detail::metresToUnits() * (scale > 0.f ? scale : detail::bodyScale());
    b.floorZ                = s.head.z - s.headHeight * detail::metresToUnits();
    // flatfeet (his feedback 2026-11-29: "in flatscreen mode it seems like the players' feet penetrate the floor a
    // little bit, this is noticeable in splitscreen"): a flat-screen body's head stands at Quake's view height over its
    // box's feet (46 units), not at its body height (vr_flat_body_height: 1.55 m at vr_world_scale 1.2 is 48.8 units),
    // so the floor the head's height gives was 2.8 units under the box's: the feet sank. Its floor is raised to the
    // box's (the legs fitted that much shorter: legFit, the trunk where it was), and its feet stand on its box's floor
    // (footFloorZ: the local body's floorZ also rides the view's bob and a step's easing with the drawn body; the feet
    // do not). deskcam (his words 2026-12-01: "Let's try lifting the camera and un-shortening the legs"): a flat
    // body's head stands at its own eye height over its box's feet (flatplay::bodyEyeLift over
    // Quake's 46: his client lifts his view, his posed head and the head his moves send, so another's copy comes lifted
    // too), the floor its head gives is its box's already: nothing raised, the legs full length. (Another's lift is
    // taken as this client's setting gives it: the same in one process, splitscreen and the desk seat.)
    const bool  flatBody  = subject ? subject->flat : localFlat();
    const float m2uFloor  = detail::metresToUnits();
    const float floorLift = flatBody && s.standingHeight > 0.f
                                ? za::clamp(s.standingHeight * m2uFloor - (DEFAULT_VIEWHEIGHT + flatBoxFeet) -
                                                flatplay::bodyEyeLift(s.standingHeight, m2uFloor),
                                            -flatLiftMost,
                                            flatLiftMost)
                                : 0.f;
    b.floorZ += floorLift;
    b.footFloorZ          = flatBody ? s.playerOrigin.z - flatBoxFeet : b.floorZ;
    const float standLift = legFit(s, b, floorLift);

    // A headset's slide (vr_slide_legs; slide::headsetLegs, the flat slide's turn): the hips and legs to the slide's
    // way, the chest turned back to the tracked body's below (the local body only: the flat one turns its s.bodyYaw).
    const bool headsetSlideLegs = crouchPose && !subject && !flatplay::active();
    glm::vec3  right, up;
    hands::angleVectors({0.f, s.bodyYaw + (headsetSlideLegs ? slide::headsetLegsOff() : 0.f), 0.f}, b.fwd, right, up);
    b.left = -right;

    glm::vec3 hf, hr, hu;
    hands::angleVectors(s.headAngles, hf, hr, hu);
    // Flatscreen play (1P, 3P, and remote MP flat bodies): a pitch of the view pivots the head about the neck rather
    // than translating the neck/torso in space, so the neck top is measured with a level look (using pitched hf/hu in
    // 3P lifted the pelvis +14.5 cm when looking down, crushing horizontal leg stride to zero).
    glm::vec3 nf = hf, nr = hr, nu = hu;
    if (flatBody)
    {
        hands::angleVectors({0.f, s.headAngles.y, 0.f}, nf, nr, nu);
    }
    glm::vec3 standingTop = s.head - (nf * vr_body_eye_forward.value + nu * vr_body_eye_up.value) * b.m2w;
    // adspose: seen from outside (another's flat body, the local one from the third-person camera), the head is at the
    // eye (the flat eye's own crouch and look offsets below are the eye view's: they leave the head under it) and, on
    // the sights, on the stock (seenAds). (vr_flat_seen_ads 0: none of it, the body as the eye view poses it)
    const bool  seenOn    = vr_flat_seen_ads.value != 0.f;
    const float seen      = seenOn && localSeenFromOutside() ? 1.f : 0.f;
    const bool  flatOther = seenOn && subject && subject->flat;
    glm::vec3   eyeAt     = s.head + (flatOther ? flatplay::seenEyeShift(s.headAngles) : glm::vec3{0.f});
    if (!posingOther() && localFlat())
    {
        glm::vec3 rayDir;
        flatplay::crosshairRay(s, s.headAngles, eyeAt, rayDir);
    }
    // (ropepose) Hanging on a rope (crouchPose: not the reference poses), no crouch.
    const float   onRope = crouchPose ? detail::ropeHang() : 0.f;
    const SeenAds ads    = crouchPose ? seenAds(s, eyeAt, hf, hu) : SeenAds{};
    if (ads.w > 0.f)
    {
        standingTop = glm::mix(standingTop,
                               ads.mid - (ads.rot[2] * vr_body_eye_forward.value + ads.rot[0] * vr_body_eye_up.value) * b.m2w,
                               ads.w);
    }
    b.seenAds   = ads.w * za::clamp(vr_flat_seen_elbows.value, 0.f, 1.f);
    b.seenDir   = ads.dir;
    b.seenUp    = ads.up;
    b.seenRight = ads.right;
    b.seenHand  = ads.hand;

    const float torsoLen = glm::distance(bd.pos[Pelvis], bd.pos[Head]) * b.m2w;

    // The lean's tilt: how far out it swings the top of the neck (at most as far as the head has gone down allows, and
    // a fifth of the lean always in the hips), and how much of the drop below the calibrated height that takes; the
    // rest is a crouch.
    // Climbing (updateClimbing, last frame's), the body hangs under the head, by the face, not leant back over the
    // box's middle: its feet within reach of footholds (not the reference poses).
    const float     leanKeep = crouchPose ? 1.f - climbHang : 1.f;
    const glm::vec3 leanOff{s.lean.x * leanKeep, s.lean.y * leanKeep, 0.f};
    const float     leanLen   = glm::length(leanOff);
    float           tiltReach = 0.f;
    if (leanLen > 0.01f)
    {
        // Down from where the player stands up straight (learnt: the calibrated height is only close to it).
        // (vrfeel: less what a look down takes off the eyes' height, as the standing height is learnt: vr_hands.cpp
        // levelEyeHeight; a flat body's look pivots about the neck, nf and nu level)
        const float lookDrop = (vr_body_eye_up.value * (1.f - nu.z) - vr_body_eye_forward.value * nf.z) * b.m2w;
        const float leanDrop = za::max(0.f, (s.standingHeight - s.headHeight) * detail::metresToUnits() - lookDrop);
        const float h        = za::min(leanDrop, torsoLen);
        const float allowed  = za::sqrt(za::max(0.f, torsoLen * torsoLen - (torsoLen - h) * (torsoLen - h)));
        // Only as sure as it is a lean (vr_lean_detect): the body lagging the head as the player walks in the room
        // stays upright, the hips with the head, the feet catching up.
        const float sure = vr_lean_detect.value > 0.f ? s.leanHold : 1.f;
        tiltReach        = sure * za::min(leanLen * 0.8f, allowed, 0.7f * torsoLen);
    }
    // Lying down (vr_prone; vr_avatar_pitch.cpp, BodyPitch::lying): the trunk straight under the neck, no lean, crouch
    // or crouch tilt, by its share: the body's pitch below lays that straight trunk on the floor behind the head.
    const float lying = crouchPose ? za::max(bodyPitch.lying, bodyPitch.sliding)
                                   : 0.f; // (sliding: the same straight trunk, leant back)
    // Body tracking (vr_bodytrack.cpp; not the reference poses): the tracked spine's tilt blended in, which then also
    // tells the crouch from the lean (the drop it does not explain is a crouch) and replaces the crouch's own tilt.
    // liedown4 (his VR note 2026-12-05 02:58, face up: "my head is on the ground and then my torso goes up like a bridge
    // ... and then my feet go down"): none of it lying down or sliding, by that share. The tracked spine lying flat
    // (tilted ~80-90 degrees from upright) swung the upright trunk that far about the neck below, then the body's pitch
    // laid the swung trunk down by its own ~84 degrees on top: the trunk stood up off the head, the hips 0.6 m in the
    // air, the legs down to the floor from them. The lying pitch and roll (from the head, as with no tracking) own the
    // trunk there; the tracked legs were already out by the same share (solveLeg).
    bodytrack::Trunk tracked = crouchPose && !posingOther() ? bodytrack::trunk() : bodytrack::Trunk{};
    tracked.weight *= 1.f - lying;
    glm::vec3 leanDir = leanLen > 0.01f ? leanOff / leanLen : b.fwd;
    if (tracked.weight > 0.f)
    {
        const glm::vec3 v = glm::mix(leanDir * tiltReach, tracked.dir * (torsoLen * za::sin(tracked.tilt)), tracked.weight);
        tiltReach = za::min(glm::length(v), 0.95f * torsoLen);
        leanDir   = tiltReach > 1e-4f ? glm::normalize(v) : leanDir;
    }
    tiltReach *= 1.f - lying;
    const float tiltDrop = torsoLen - za::sqrt(torsoLen * torsoLen - tiltReach * tiltReach);

    // How deep the crouch is: 0 standing, 1 with the pelvis at squatting height.
    // (Standing: as high as the height you stand at, the legs fitted to it: legFit.)
    const float standZ     = b.floorZ + standLift + bd.pos[Pelvis].z * b.m2w;
    const float squatZ     = b.floorZ + 0.3f * b.legM2w;
    const auto  depthUnder = [&](const glm::vec3& neck)
    {
        const float headDrop = za::max(0.f, b.floorZ + standLift + bd.pos[Head].z * b.m2w - neck.z);
        const float drop     = za::max(0.f, headDrop - tiltDrop);
        return standZ > squatZ ? za::min(1.f, drop / (standZ - squatZ)) : 0.f;
    };

    // The crouched pose's share, from the crouch under the standing neck (the neck's own crouched offset then lowers it
    // a little more, which the pose below follows).
    // (ropepose: hanging on a rope, no crouch -- no floor under him: another's copy, his head lower than his standing
    // height, took a fifth of it, the trunk further back off the rope; swimming too: keep the regular swimming pose)
    b.crouchPose = crouchPose
                       ? crouchPoseWeight(depthUnder(standingTop)) * (1.f - lying) * (1.f - onRope) * (1.f - water.swim)
                       : 0.f;
    const float w = b.crouchPose;
    glm::vec3 top = standingTop - (nf * vr_body_crouch_eye_forward.value + nu * vr_body_crouch_eye_up.value) * (w * b.m2w);
    // Flatscreen play: the crouch takes his shoulders further down off the eye than his head goes (world units, as the mode's own).
    top += posingOther() ? glm::vec3{0.f} : flatplay::crouchNeck(nf, s.headAngles.x) * (w * (1.f - seen));
    // Sliding (flat-screen play, vr_flatmove.cpp): the leant-back trunk hangs off a neck further back than the eye (the
    // chin to the chest): the chest under the view, the legs out in front seen past it (vr_flat_slide_neck_back).
    // (Not the reference poses: the Follower's upright reference moved back with it, the holsters and pouches it
    // carries ended up that far forward on the slid body, the ammo pouch in front of the camera: his note 2026-11-08.)
    top -= b.fwd * (crouchPose ? flatmove::slideNeckBack(posingOther()) * bodyPitch.sliding : 0.f);
    // Flat-screen lying down: the trunk hangs from further under the eye (vr_flat_prone_neck_drop; the head and the
    // neck are not drawn), so the body lies lower than the view, the chest almost on the floor (his note 2026-11-08:
    // the torso too high), the view and the gun's poses (made for that eye: their floor clearance) as they were. Your
    // own body's alone (playerhitpose): another player's head and neck are drawn, and your flat-screen drop sank his
    // lying body into the floor under them (his legs under it, out of the shots' reach).
    top -= UP * (crouchPose && !posingOther() ? flatplay::proneNeckDrop() * bodyPitch.lying : 0.f);
    // liedown3: lying on the back with the head nodded to the chest, the trunk under a bent neck (updateBodyPitch's
    // BodyPitch::neckShift: the straight trunk's top moved to where it puts the hips); the head stays at the eye, the
    // neck spanning the bend.
    const glm::vec3 neckBend = crouchPose && !posingOther() ? bodyPitch.neckShift * bodyPitch.lying : glm::vec3{0.f};
    top += neckBend;
    const glm::vec3 top0   = top + UP * tiltDrop; // the neck as it would be without the tilt
    const float     crouch = depthUnder(top);
    const float     tilt = glm::radians(CLAMP(0.f, vr_body_crouch_tilt.value, 80.f)) * crouch * (1.f - tracked.weight);
    // (legs5, his note: crouched "the thighs press into the belly") The crouched pelvis no lower than crouchSeat of the
    // leg off the floor, the trunk tipped forward over it as far as that takes, the neck (and the eyes) where they are:
    // at the squat's 0.3 the flat crouch's thighs came up along the trunk, the hips flexed 140-180 deg (a person's
    // deep squat about 120, the trunk tipped 40-60 deg).
    // (by the crouched pose's share: not lying, sliding, swimming or on a rope)
    const float seatZ     = squatZ + za::max(0.f, b.floorZ + crouchSeat * b.legM2w - squatZ) * w;
    float       crouchedZ = za::max(top0.z - torsoLen * za::cos(tilt), seatZ);
    crouchedZ             = za::min(crouchedZ, top0.z - 0.3f * torsoLen); // lying down: keep the back from folding over
    // Lying down or sliding: the straight trunk, its full length, by its share -- the crouched trunk's lean forward
    // taken off by it, not its pelvis's height. (Mixing the heights, a trunk nearly straight met the squat's floor
    // where the slide took the crouch to it: the lean, the square root of what the height leaves of the trunk, grew
    // from 0.1 to 1.7 units in a frame and the shoulders and the gun jumped with it, down e1m1's ramp.)
    const float crouchedDz = top0.z - crouchedZ;
    const float lean       = (crouchedDz < torsoLen ? za::sqrt(torsoLen * torsoLen - crouchedDz * crouchedDz) : 0.f) *
                             (1.f - lying);
    const float dz         = za::sqrt(za::max(0.f, torsoLen * torsoLen - lean * lean));
    const float pelvisZ    = top0.z - dz;

    // The torso sits vr_body_torso_back behind the neck (looking down shows the chest rather than
    // the top of the shoulders), the pelvis under it; the back leans forward from there.
    const glm::vec3 back = b.fwd * (vr_body_torso_back.value * b.m2w);
    // (legs5) The pelvis back by the lean the seat adds (over what the squat's floor left), so the tipped trunk still
    // reaches the neck: under it, the chest's top went 4.5 units past the neck's and the drawn head sank into the upper
    // back (crouched, seen from outside only the neck's hole showed).
    const float seatLean = [&]
    {
        const float z  = za::min(za::max(top0.z - torsoLen * za::cos(tilt), squatZ), top0.z - 0.3f * torsoLen);
        const float d  = top0.z - z;
        const float at = d < torsoLen ? za::sqrt(torsoLen * torsoLen - d * d) * (1.f - lying) : 0.f;
        return za::max(0.f, lean - at);
    }();
    const glm::vec3 pelvis0 = glm::vec3{top0.x, top0.y, pelvisZ} - back - b.fwd * seatLean;
    const glm::vec3 axis    = safeNormalize(b.fwd * lean + UP * za::min(dz, torsoLen));

    // Tilted about the hips towards the lean, so that the neck comes to where it is: the hips end up over the feet
    // (less what the tilt could not reach).
    glm::mat3 turn{1.f};
    if (tiltReach > 0.f)
    {
        const glm::vec3 spine = top0 - pelvis0;
        float           angle = za::asin(za::min(1.f, tiltReach / za::max(glm::length(spine), 1e-3f)));
        // crouchlean (his note 2026-11-30: "Leaning while crouched seems to put the player in a very extreme angle"):
        // crouched, the pelvis sits under the neck only the crouch's short drop (the trunk's length goes into its
        // forward lean), so the same reach asked for 90 degrees and the forward-leant trunk lay flat on its side, the
        // head by the hip (the flat lean: 54 degrees sideways, 90 off straight up). By how deep the crouch is, the tilt
        // is held to at most vr_body_crouch_lean_most, the hips taking the rest; upright (crouch 0) the limit is 90
        // degrees, past any asin: the upright lean exactly as it was.
        const float most = glm::radians(za::clamp(vr_body_crouch_lean_most.value, 5.f, 90.f));
        angle            = za::min(angle, glm::half_pi<float>() + (most - glm::half_pi<float>()) * crouch);
        turn             = glm::mat3_cast(glm::angleAxis(angle, safeNormalize(glm::cross(UP, leanDir), b.left)));
    }
    // (ropes4) On a climbable rope (updateClimbing's ropeWrap, last frame's): the trunk turned about the neck so the hips
    // come in to the rope under the hands (ropeHips), the legs round it within reach -- not hanging behind as off a ledge.
    if (glm::vec3 in; crouchPose && detail::ropeHips(top - turn * (top0 - pelvis0), in, recordRope))
    {
        const glm::vec3 from = -turn * (top0 - pelvis0);
        const glm::vec3 to   = from + in;
        const float angle = za::min(za::acos(za::clamp(glm::dot(glm::normalize(from), glm::normalize(to)), -1.f, 1.f)),
                                    glm::radians(ropeHipsMostDeg));
        if (const glm::vec3 axis = glm::cross(from, to); angle > 1e-4f && glm::length(axis) > 1e-6f)
        {
            turn = glm::mat3_cast(glm::angleAxis(angle, glm::normalize(axis))) * turn;
        }
    }
    const glm::vec3 pelvis = top - turn * (top0 - pelvis0);
    // (crouchads: the lean `axis` gives the chest, about the hips' tilt; solveArm takes it back out of the elbow's pole, as
    // deep as the crouch: all of it in a full crouch, none at crouch 0 -- standing on the sights the neck sits a hair under
    // its standing height, a fraction of a degree of lean that stays, so the upright arms are as they were)
    b.unlean = glm::mat3{1.f};
    if (lean > 0.f && crouch > 0.f)
    {
        const float leanAngle = za::atan2(lean, za::min(dz, torsoLen)) * za::min(crouch, 1.f);
        b.unlean = turn * glm::mat3_cast(glm::angleAxis(-leanAngle, safeNormalize(glm::cross(UP, b.fwd), b.left))) *
                   glm::transpose(turn);
    }

    Bone& p = b.bones[Pelvis];
    p       = Bone{};
    p.pos   = pelvis;
    p.rot   = turn * basis(glm::mix(UP, axis, 0.4f), b.fwd);

    Bone& sp = b.bones[Spine];
    sp       = Bone{};
    sp.pos   = childPos(b, Spine);
    sp.rot   = turn * basis(glm::mix(UP, axis, 0.75f), b.fwd);

    Bone& c = b.bones[Chest];
    c       = Bone{};
    c.pos   = childPos(b, Chest);
    c.rot   = turn * basis(axis, b.fwd);

    // The crouched pose: the trunk moves (the legs follow the pelvis), the spine and chest turn about the spine's base,
    // the pelvis moves and tips on top (in the body's facing; Body Calibration's upright chest never has it).
    if (w != 0.f)
    {
        const glm::vec3 bodyRight = -b.left;
        const glm::vec3 trunk     = (-b.fwd * vr_body_crouch_torso_back.value + UP * vr_body_crouch_torso_up.value +
                                     bodyRight * vr_body_crouch_torso_right.value) *
                                    (w * b.m2w);
        const glm::vec3 hips      = (-b.fwd * vr_body_crouch_pelvis_back.value + UP * vr_body_crouch_pelvis_up.value) *
                                    (w * b.m2w);
        const glm::mat3 torsoTurn = bodyTurn(b,
                                             vr_body_crouch_torso_pitch.value * w,
                                             vr_body_crouch_torso_yaw.value * w,
                                             vr_body_crouch_torso_roll.value * w);
        const glm::vec3 chestFromSpine = c.pos - sp.pos;
        p.pos += trunk + hips;
        p.rot = bodyTurn(b, vr_body_crouch_pelvis_pitch.value * w, 0.f, 0.f) * p.rot;
        sp.pos += trunk;
        sp.rot = torsoTurn * sp.rot;
        c.pos  = sp.pos + torsoTurn * chestFromSpine;
        c.rot  = torsoTurn * c.rot;
    }
    // Sliding with the hips and legs to the slide's way (flatscreen play's vr_flat_slide_legs, flatplay::trunkTwist; a
    // headset's vr_slide_legs, slide::headsetLegsTwist): the chest turned back to the view about the trunk, half of it
    // in the spine.
    const auto twistChest = [&](float twist)
    {
        // (Turned about the upright trunk, then leant back with it by the body's pitch: the chest's facing seen from
        // above turns further, by 1 / cos(pitch). Less here, so that it faces the view.)
        twist = glm::degrees(za::atan2(za::sin(glm::radians(twist)) * za::cos(glm::radians(bodyPitch.angle)),
                                       za::cos(glm::radians(twist))));
        const glm::vec3 axis      = safeNormalize(c.pos - p.pos, UP);
        const glm::mat3 half      = glm::mat3_cast(glm::angleAxis(glm::radians(0.5f * twist), axis));
        const glm::vec3 fromSpine = c.pos - sp.pos;
        sp.rot                    = half * sp.rot;
        c.pos                     = sp.pos + half * fromSpine;
        c.rot                     = half * half * c.rot;
    };
    // Flatscreen play: the chest takes a share of the look's pitch, half of it in the spine below (flatplay::chestPitch), and leans
    // into a gun sighted in both hands (flatsight::stanceLean: the head stays, the collapsed neck spans it).
    // crouchview: how far forward the crouch has folded this trunk (the chest's line off upright, in the body's
    // facing), before the look's lean, the walk's motion and the body's turns below: the carry at the end goes by it.
    const float crouchTip = glm::degrees(za::atan2(glm::dot(c.rot[0], b.fwd), glm::dot(c.rot[0], UP)));
    if (crouchPose && localFlat())
    {
        // (Not in a slide: the leant-back trunk stays straight, its chest under the view: vr_flatmove.cpp.)
        // (avatarikfix) While crouched and looking up, fade backward chest pitch so the chest doesn't straighten up
        // into the 1P camera or shoulders.
        const float     pitchFade      = s.headAngles.x < 0.f ? 1.f - w : 1.f;
        const float     lean           = (flatplay::chestPitch(s.headAngles.x) * pitchFade +
                                          (flatplay::onBody() ? flatsight::stanceLean() : 0.f)) *
                                         (1.f - bodyPitch.sliding);
        const glm::vec3 chestFromSpine = c.pos - sp.pos;
        const glm::mat3 spineTurn      = bodyTurn(b, 0.5f * lean, 0.f, 0.f);
        sp.rot                         = spineTurn * sp.rot;
        c.pos                          = sp.pos + spineTurn * chestFromSpine;
        c.rot                          = bodyTurn(b, lean, 0.f, 0.f) * c.rot;
        if (const float twist = flatplay::trunkTwist(); twist != 0.f)
        {
            twistChest(twist);
        }
    }
    if (const float twist = headsetSlideLegs ? slide::headsetLegsTwist() : 0.f; twist != 0.f)
    {
        twistChest(twist);
    }
    // (slidehands) Another flat player's slide: his hips face the yaw he sends and his head the view, so the chest
    // turns back by the difference, by the slide's share (off it the two differ by a long gun's stance, which turns the
    // whole trunk). Without it his copy's shoulders stayed square to the slide, 25 degrees off the arms he sends.
    if (crouchPose && subject && subject->flat && bodyPitch.sliding > 0.f)
    {
        twistChest(geom::yawDelta(s.headAngles.y, s.bodyYaw) * bodyPitch.sliding);
    }
    // adspose: on the sights, seen from outside, the chest pitched by a share of the look (half of it in the spine): the
    // shoulders go up and down with the gun, not left under it (vr_flat_seen_chest). Not in a slide (its trunk is straight).
    if (const float lean = ads.chest * ads.w * (1.f - bodyPitch.sliding); lean != 0.f)
    {
        const glm::vec3 chestFromSpine = c.pos - sp.pos;
        const glm::mat3 spineTurn      = bodyTurn(b, 0.5f * lean, 0.f, 0.f);
        sp.rot                         = spineTurn * sp.rot;
        c.pos                          = sp.pos + spineTurn * chestFromSpine;
        c.rot                          = bodyTurn(b, lean, 0.f, 0.f) * c.rot;
    }
    // The tracked chest's twist from the hips (the hips face bodyYaw: bodytrack::bodyYaw), half in the spine.
    if (tracked.weight > 0.f && tracked.twist != 0.f)
    {
        const glm::vec3 axis = safeNormalize(c.pos - p.pos, UP);
        const glm::mat3 half = glm::mat3_cast(glm::angleAxis(glm::radians(0.5f * tracked.twist * tracked.weight), axis));
        const glm::vec3 chestFromSpine = c.pos - sp.pos;
        sp.rot                         = half * sp.rot;
        c.pos                          = sp.pos + half * chestFromSpine;
        c.rot                          = half * half * c.rot;
    }
    // And the trunk swung about the top of the neck until the spine (the pelvis to the neck) has the tracked tilt from
    // its upright direction (what the crouched pose's own turns and moves left), by the torso weight.
    if (tracked.weight > 0.f)
    {
        const glm::vec3 upright  = safeNormalize(UP * torsoLen + back);
        const glm::vec3 tiltAxis = safeNormalize(glm::cross(UP, tracked.dir), b.left);
        const glm::vec3 want     = glm::angleAxis(tracked.tilt, tiltAxis) * upright;
        const glm::vec3 now      = safeNormalize(top - p.pos);
        const glm::vec3 axis     = glm::cross(now, want);
        const float     s        = glm::length(axis);
        if (s > 1e-5f)
        {
            const float     angle = za::atan2(s, glm::dot(now, want)) * tracked.weight;
            const glm::mat3 swing = glm::mat3_cast(glm::angleAxis(angle, axis / s));
            for (Bone* bone : {&p, &sp, &c})
            {
                bone->pos = top + swing * (bone->pos - top);
                bone->rot = swing * bone->rot;
            }
        }
    }

    // tpbody (his words 2026-12-01: "the player's torso is almost completely still while walking/running, which looks
    // unnatural"): the trunk moves with the walk (vr_avatar_legs.cpp gaitTrunk: the hips and the chest turned against each
    // other, a sway and a bob), not the reference poses; less lying down, sliding, on a rope, swimming, climbing, sighted.
    if (crouchPose)
    {
        // (Gone within the first fifth of a slide's ease: its pelvis on the floor bobbed 1.8 units with it, vr_body_lie_test.)
        const float unslid    = za::max(0.f, 1.f - 5.f * bodyPitch.sliding);
        const float walkShare = walkMotion * (1.f - lying) * unslid * (1.f - onRope) * (1.f - water.swim) * leanKeep *
                                (1.f - ads.w);
        // (vrbody: hung from a headset, its player's share of the motion: Body Lean and Sway in VR)
        const float motion = headsetMotion(flatBody);
        gaitTrunk(b, top, walkShare * motion, flatBody);
        // bodylean (vr_avatar_motion.cpp): the trunk leant into the movement about the neck's top (the head stays at the
        // eyes, the hips and the feet go out) and the hips' stride; none climbing, seated or on a body tracker's trunk.
        leanTrunk(b, top, walkShare * (1.f - climbing.weight) * (1.f - tracked.weight) * (posedSeated() ? 0.f : 1.f), motion);
        // (terrainik6) Apply terrainDrop + landDip (clamped to leg reach). Stair step-up smoothing is already handled
        // identically by view.c's sv->stepz and vr_hands.cpp's rig().stairSmoothZ (never double-subtracted).
        const float terrainShare = (1.f - lying) * unslid * (1.f - onRope) * (1.f - water.swim) *
                                   (1.f - climbing.weight) * (posedSeated() ? 0.f : 1.f);
        const float leg          = (boneLength(ThighL, CalfL) + boneLength(CalfL, FootL)) * b.legM2w;
        const float bodyDrop     = groundDrop(leg, terrainShare, flatBody);
        b.groundDrop             = bodyDrop;
        if (za::abs(bodyDrop) > 1e-3f)
        {
            p.pos.z += bodyDrop;
            sp.pos.z += bodyDrop;
            c.pos.z += bodyDrop;
        }
    }
    else
    {
        b.leanTilt    = glm::vec3{0.f};
        b.motionShare = 0.f;
    }

    // The body's pitch (vr_avatar_pitch.cpp; swimming under water: vr_body_swim_tilt): the trunk turned forward about
    // the top of the neck, so the head stays at the eyes; the arms and legs solve from the turned shoulders and hips
    // (not the reference poses).
    if (crouchPose && bodyPitch.angle != 0.f)
    {
        // (Lying down, the flat-screen lean rolls the lying trunk in place: bodyLeanRollTurn, identity otherwise.)
        const glm::mat3 pitch = bodyLeanRollTurn(b) * bodyPitchTurn(b);
        for (Bone* bone : {&p, &sp, &c})
        {
            bone->pos = top + pitch * (bone->pos - top);
            bone->rot = pitch * bone->rot;
        }
    }
    // proneroll: lying down in a headset, on a side or the back (vr_proneroll.cpp, the head's and hands' reading): the laid
    // trunk rolled about its own length (the neck's top to the pelvis), so the hips stay on the floor where they lie and
    // the belly turns to the side or up; + takes the left side up. solveLeg rolls the legs with it (Body::lieRoll).
    b.lieRoll = glm::mat3{1.f};
    if (const float roll = crouchPose && !posingOther() ? proneroll::drawnRoll() * bodyPitch.lying : 0.f; roll != 0.f)
    {
        const glm::vec3 along = safeNormalize(top - p.pos, b.fwd);
        b.lieRoll             = glm::mat3_cast(glm::angleAxis(glm::radians(roll), along));
        for (Bone* bone : {&p, &sp, &c})
        {
            bone->pos = top + b.lieRoll * (bone->pos - top);
            bone->rot = b.lieRoll * bone->rot;
        }
    }
    // The front kick's lean back (flat-screen play, vr_flatkick.cpp; every body's, from its player's body action:
    // flatanimsync): the trunk about the neck's top as the pitch's, so the head stays at the eyes and the hips come
    // forward under the kick.
    if (crouchPose)
    {
        // (stomp3: a stomp's twist to the left about the up axis, on top.)
        if (const float lean = flatkick::torsoLean(), twist = flatkick::torsoTwist(); lean != 0.f || twist != 0.f)
        {
            const glm::mat3 kickTurn = glm::mat3_cast(glm::angleAxis(glm::radians(twist), glm::vec3{0.f, 0.f, 1.f}) *
                                                      glm::angleAxis(glm::radians(lean), b.left));
            for (Bone* bone : {&p, &sp, &c})
            {
                bone->pos = top + kickTurn * (bone->pos - top);
                bone->rot = kickTurn * bone->rot;
            }
        }
        // The crouched leg sweep's (sweepkick, vr_flatlegsweep.cpp): the trunk leaned over the sweep and turned with
        // the foot, about the neck's top as the kick's.
        if (float lean = 0.f, twist = 0.f; flatlegsweep::torso(lean, twist))
        {
            const glm::mat3 sweepTurn = glm::mat3_cast(glm::angleAxis(glm::radians(twist), glm::vec3{0.f, 0.f, 1.f}) *
                                                       glm::angleAxis(glm::radians(lean), b.left));
            for (Bone* bone : {&p, &sp, &c})
            {
                bone->pos = top + sweepTurn * (bone->pos - top);
                bone->rot = sweepTurn * bone->rot;
            }
        }
    }

    // crouchview: flatscreen play, his own body from his own eye: a look up carries the eye back and down, and a trunk
    // the crouch has folded forward goes with it (flatplay::lookUpCarry), so the eye stays over the shoulders, not in
    // the upper back. The posed trunk moved whole, last: its crouch, its lean and its turns as they were.
    if (crouchPose && !posingOther() && localFlat())
    {
        const glm::vec3 carry = flatplay::lookUpCarry(s.headAngles, crouchTip) * (1.f - seen);
        for (Bone* bone : {&p, &sp, &c})
        {
            bone->pos += carry;
        }
    }

    // The neck spans the rest of the way to the top of the neck; the head sits there. Neither is
    // drawn in 1P: the eyes are inside them.
    // Let the lower neck lead a downward look. Keeping it vertical and rotating only at the
    // skull buries the chin in the collar. Leave the eye, shoulders and weapon aim in place.
    constexpr float flatNodLimit = 40.f;
    const float nod = flatBody ? geom::smoothstep(5.f, flatNodLimit, s.headAngles.x) * (1.f - lying) * (1.f - water.swim)
                               : 0.f;
    Bone& n = b.bones[Neck];
    n       = Bone{};
    n.pos   = childPos(b, Neck);
    glm::vec3 headAt;
    {
        const float     neckLen      = boneLength(Neck, Head) * b.m2w;
        const float     uprightBlend = 0.65f * (1.f - lying) * (1.f - water.swim);
        const float     lookSteep    = za::clamp((za::abs(s.headAngles.x) - 15.f) / 70.f, 0.f, 1.f);
        const float     upShare      = za::min(0.88f, uprightBlend + 0.25f * lookSteep * (1.f - lying));
        const glm::vec3 neckDir      = safeNormalize(glm::mix(b.bones[Chest].rot[0], UP, upShare), UP);
        const glm::vec3 attachedHead = n.pos + neckLen * (neckDir + nod * (0.6f * nf + 0.22f * UP));
        // A remote flat player's camera already includes the crouch and neck
        // offsets. Anchor the eyes there independently of the chest animation,
        // keeping the cheek offset only while the stock is shouldered.
        const float     eyeWeight = flatOther && crouchPose ? (1.f - onRope) * (1.f - lying) * (1.f - water.swim) : 0.f;
        const glm::vec3 eyeTop    = eyeAt - (hf * vr_body_eye_forward.value + hu * vr_body_eye_up.value) * b.m2w;
        headAt                    = glm::mix(attachedHead, eyeTop, eyeWeight);
        if (ads.w > 0.f)
        {
            const glm::vec3 stock = ads.mid -
                                    (ads.rot[2] * vr_body_eye_forward.value + ads.rot[0] * vr_body_eye_up.value) * b.m2w;
            headAt = glm::mix(headAt, stock, ads.w);
        }
    }
    n.rot  = basis(headAt - n.pos, turn * b.fwd);
    n.size = COLLAPSED;
    if (!posingOther())
    {
        const glm::mat3& c = b.bones[Chest].rot;
        const glm::vec3  d{glm::dot(n.rot[0], c[0]), glm::dot(n.rot[0], c[1]), glm::dot(n.rot[0], c[2])};
        viewBodies().lastNeckBend = {true,
                                     glm::degrees(za::acos(za::clamp(d.x, -1.f, 1.f))),
                                     glm::degrees(za::atan2(d.z, d.x)),
                                     glm::degrees(za::atan2(-d.y, d.x))}; // (the bone's y is the body's right: basis)
    }

    Bone& h = b.bones[Head];
    h       = Bone{};
    h.pos   = headAt;
    // (terrainik4/5) Clamp visual Head bone pitch to natural human neck range when upright, and apply
    // coherent strafe/curve head roll matching the camera roll when vr_body_head_strafe_roll > 0.
    float headRoll = s.headAngles.z;
    if (vr_body_head_strafe_roll.value != 0.f && !posingOther() && localFlat() && lying < 0.5f && water.swim < 0.5f &&
        cl.viewentity > 0 && cl.viewentity < cl.num_entities)
    {
        headRoll += V_CalcRoll(cl_entities[cl.viewentity].angles, cl.velocity) *
                    za::clamp(vr_body_head_strafe_roll.value, 0.f, 2.f);
    }
    const float headPitch = (lying < 0.5f && water.swim < 0.5f)
                                ? za::clamp(s.headAngles.x, -55.f, flatBody ? flatNodLimit : 50.f)
                                : s.headAngles.x;
    if (headPitch != s.headAngles.x || headRoll != s.headAngles.z)
    {
        glm::vec3 vhf, vhr, vhu;
        hands::angleVectors({headPitch, s.headAngles.y, headRoll}, vhf, vhr, vhu);
        h.rot = basis(vhu, vhf);
    }
    else
    {
        h.rot = basis(hu, hf);
    }
    if (ads.w > 0.f)
    {
        h.rot = glm::mat3_cast(glm::slerp(glm::quat_cast(h.rot), glm::quat_cast(ads.rot), ads.w)); // (on the stock)
    }
    h.size = COLLAPSED;
}

} // namespace

void neckReport_f()
{
    const auto& lastNeckBend = viewBodies().lastNeckBend;
    if (!lastNeckBend.valid)
    {
        Con_Printf("vr_body_neck_report: no body posed yet\n");
        return;
    }
    Con_Printf("vr_body_neck_report: the neck %.1f deg off the chest's line (forward %.1f, left %.1f)\n",
               lastNeckBend.total,
               lastNeckBend.forward,
               lastNeckBend.side);
}

namespace detail
{

// The drawn head's eyes (seen from outside): the head bone's own frame (x up, z forward: solveTorso's basis(hu, hf)), the
// eyes vr_body_eye_forward ahead of the skull's base and vr_body_eye_up above it, as solveTorso stands the base under them.
[[nodiscard]] glm::vec3 headEyeOf(const Body& b)
{
    const Bone& h = b.bones[Head];
    return h.pos + (h.rot[0] * vr_body_eye_up.value + h.rot[2] * vr_body_eye_forward.value) * b.m2w;
}

// Two-bone chain from `root` towards `target`, bending towards `pole`: the middle joint.
[[nodiscard]] glm::vec3 twoBone(
    const glm::vec3& root,
    const glm::vec3& target,
    float            a,
    float            b,
    const glm::vec3& pole,
    const glm::vec3& fallbackPole,
    glm::vec3&       bend)
{
    const glm::vec3 toTarget = target - root;
    const float     d        = glm::length(toTarget);
    const glm::vec3 dir      = d > 1e-4f ? toTarget / d : -UP;
    const float     reach    = CLAMP(za::abs(a - b) + 1e-3f, d, a + b - 1e-4f);

    const float cosA = CLAMP(-1.f, (a * a + reach * reach - b * b) / (2.f * a * reach), 1.f);
    const float sinA = za::sqrt(za::max(0.f, 1.f - cosA * cosA));

    bend = pole - dir * glm::dot(pole, dir);
    if (glm::length(bend) < 1e-3f)
    {
        bend = fallbackPole - dir * glm::dot(fallbackPole, dir);
    }
    bend = safeNormalize(bend, glm::cross(dir, UP));

    return root + dir * (a * cosA) + bend * (a * sinA);
}

} // namespace detail

namespace
{

// The wrist's turn from a forearm (along `foreDir`, its hint `hint`) to the hand (`handRot`, the hand bone's axes) of
// the arm on `side` (0 left, 1 right): its roll about the forearm (radians, -pi .. pi) and, in the rolled forearm's
// axes, the bend's flexion (positive towards the palm, negative towards the back of the hand: extension) and deviation
// (positive towards the little finger: ulnar, negative towards the thumb: radial) (radians, the bend's angle split by
// its direction). The hint is the side of the forearm away from the elbow's bend, where the little finger is with the
// thumb up (no roll).
struct WristTurn
{
    float twist, flexion, deviation;
};

[[nodiscard]] WristTurn wristTurn(const glm::vec3& foreDir, const glm::vec3& hint, const glm::mat3& handRot, int side)
{
    const glm::mat3 untwisted = basis(foreDir, hint);
    const glm::quat turn      = glm::normalize(glm::quat_cast(handRot * glm::transpose(untwisted)));
    float           twist     = 2.f * za::atan2(glm::dot(glm::vec3{turn.x, turn.y, turn.z}, foreDir), turn.w);
    twist -= glm::two_pi<float>() * za::round(twist / glm::two_pi<float>());
    const glm::vec3 h      = glm::transpose(glm::mat3_cast(glm::angleAxis(twist, foreDir)) * untwisted) * handRot[0];
    const float     bend   = za::acos(CLAMP(-1.f, h.x, 1.f));
    const float     across = za::sqrt(h.y * h.y + h.z * h.z);
    // The rolled forearm's y (its z, the little finger's side, times its x) is the back of a right hand and the palm
    // of a left one (the hands mirror each other).
    const float toPalm = side == 0 ? 1.f : -1.f;
    return {twist, across > 1e-6f ? toPalm * bend * h.y / across : 0.f, across > 1e-6f ? bend * h.z / across : 0.f};
}

// vr_debug_arm 1: the swing's cost every 15 degrees from -180 (easeWrist), printed with the arm (traceArm).

// How far past a wrist's reach a turn is (0 within it; vr_body_wrist_limits scales the reach). A wrist's range is
// lopsided: about 85 degrees of flexion and 80 of extension, 45 towards the little finger and 30 towards the thumb (a
// hand gripping something rests in a little extension and ulnar deviation). The bend is measured against that range,
// quadrant by quadrant (an ellipse's quarter in each), and strains only 15% past it, reaching 1 at 45% past: a real
// elbow doesn't move while the wrist bends, even hard; only a bend no wrist makes says the forearm is elsewhere. The
// roll strains from 60 degrees (a forearm turns about 85 either way; past that, the upper arm turns and the elbow
// swings), reaching 1 at 85. A strain of 1 is worth swinging the elbow 45 degrees (easeWrist).
[[nodiscard]] float wristStrain(const WristTurn& t, float limits)
{
    const float flexRange   = t.flexion >= 0.f ? 85.f : 80.f;
    const float devRange    = t.deviation >= 0.f ? 45.f : 30.f;
    const float bend        = za::sqrt(glm::pow(t.flexion / glm::radians(flexRange * limits), 2.f) +
                                       glm::pow(t.deviation / glm::radians(devRange * limits), 2.f));
    const float bendStrain  = za::max(0.f, bend - 1.15f) / 0.3f;
    const float twistStrain = za::max(0.f, za::abs(t.twist) - glm::radians(60.f * limits)) / glm::radians(25.f);
    return bendStrain * bendStrain + twistStrain * twistStrain;
}

// The elbow's swing round the line from the shoulder to the wrist (radians) that best eases the wrist (the hand bone's
// axes `handRot`) from the arm's `elbow` and its bend `bend`: the least of the wrist's strain plus the swing's own
// cost (so that within the wrist's reach the elbow stays where the pole puts it). The swing nearest the last one
// (`last`) is kept unless another is clearly better, so that where two are about as good (the hand upside down) the
// elbow does not flick between them.
// With the hand near the face or the chest the arm is folded, the elbow far off the line from the shoulder to the wrist,
// and the swing that eases the wrist most could put it by the neck or across the chest, or into the torso (where the
// torso then pushes it out the shorter way, up or down, whatever that does to the wrist). So a swing costs more
// (vr_body_elbow_lift: `lift`) that takes the elbow (its joint `elbowRadius` thick) into the torso, or across the chest
// past 50 degrees from straight ahead (a shoulder's horizontal reach across), or over the shoulder while across it;
// `up`, `outward` and `forward` are the chest's up, the clavicle's way out and the chest's forward, `upperArm` its
// length. Crossing and rising count only past where the pole puts the elbow: an arm the pole already raises or crosses
// (reaching up, or across the body) swings as before. Each costs 1 (as a 45 degree swing) 0.4 of the upper arm (10 cm)
// past it, times `lift`; the torso four times that. An elbow the pole spreads out to the side (`spread`, 0 .. 1:
// solveArm) also costs for rising past where the pole puts it, across the chest or not.
// A tucked arm (`tuck`, 0 .. 1: elbowTuck) keeps its elbow where the pole puts it (down and back): the wrist's strain
// counts for less (down to 0.15 of it) and the swing for more (up to 7 times), so that the elbow swings out or across
// only a little for a hand turned past a wrist's reach by the face, and never round to the neck.
[[nodiscard]] float easeWrist(
    ArmCostTrace&    costTrace,
    const glm::vec3& shoulder,
    const glm::vec3& wrist,
    const glm::vec3& elbow,
    const glm::vec3& bend,
    const glm::mat3& handRot,
    int              side,
    float            limits,
    float            last,
    const glm::vec3& up,
    const glm::vec3& outward,
    const glm::vec3& forward,
    float            upperArm,
    float            lift,
    float            elbowRadius,
    float            spread,
    float            tuck)
{
    const float     strainWeight = 1.f - 0.85f * tuck;
    const float     swingWeight  = 1.f + 6.f * tuck;
    const glm::vec3 axis         = safeNormalize(wrist - shoulder);
    const glm::vec3 centre       = shoulder + axis * glm::dot(elbow - shoulder, axis);
    const float     most         = glm::radians(150.f);
    const float     freeRise     = za::max(0.f, glm::dot(elbow - shoulder, up));
    const float     freeIn       = za::max(0.f, -glm::dot(elbow - shoulder, outward));
    const float     liftScale    = 0.4f * upperArm;
    constexpr float crossing = 1.192f; // tan 50 degrees: how far across, per its distance ahead, an elbow goes freely
    const auto      cost     = [&](float swivel)
    {
        const glm::quat q       = glm::angleAxis(swivel, axis);
        const glm::vec3 swung   = centre + q * (elbow - centre);
        const glm::vec3 foreDir = safeNormalize(wrist - swung, axis);
        const float     s       = swivel / glm::radians(45.f);
        float c = strainWeight * wristStrain(wristTurn(foreDir, q * bend, handRot, side), limits) + swingWeight * s * s;
        if (lift > 0.f)
        {
            const glm::vec3 e      = swung - shoulder;
            const float     across = -glm::dot(e, outward);
            const float in = za::max(0.f, across - za::max(freeIn, za::max(0.f, glm::dot(e, forward)) * crossing)) / liftScale;
            const float rise   = za::max(0.f, glm::dot(e, up) - freeRise) / liftScale *
                                 za::max(spread, CLAMP(0.f, across / liftScale, 1.f));
            const float inside = selfcollide::elbowDepth(swung, elbowRadius) / liftScale;
            c += lift * (rise * rise + in * in + 4.f * inside * inside);
        }
        return c;
    };

    // A swing's cost is at least its own term (the wrist's strain and the lift's are never negative): a swing whose own
    // term is no less than the best cost so far cannot beat it, and is not tried (the same result, far fewer tries
    // while the wrist is within its reach). The same expression as cost's: rounding keeps the sum no less than it.
    const bool prune      = strainWeight >= 0.f;
    const auto swingAlone = [&](float swivel)
    {
        const float s = swivel / glm::radians(45.f);
        return swingWeight * s * s;
    };

    // The least cost within `reach` steps of `step` from `from`, then finer about it, and last the least of the
    // parabola through it and its neighbours (so that the elbow moves smoothly as the hand does).
    const auto search = [&](float from, float step, int reach, float& found)
    {
        float best     = CLAMP(-most, from, most);
        float bestCost = cost(best);
        for (int stage = 0; stage < 3; stage++, step *= 0.2f, reach = 5)
        {
            const float at = best;
            for (int i = -reach; i <= reach; i++)
            {
                const float swivel = at + step * static_cast<float>(i);
                if (i == 0 || za::abs(swivel) > most || (prune && swingAlone(swivel) >= bestCost))
                {
                    continue;
                }
                if (const float c = cost(swivel); c < bestCost)
                {
                    best     = swivel;
                    bestCost = c;
                }
            }
        }
        step *= 5.f; // the last stage's
        const float below = cost(best - step);
        const float above = cost(best + step);
        if (const float curve = below + above - 2.f * bestCost; curve > 1e-6f)
        {
            best = CLAMP(-most, best + CLAMP(-0.5f, 0.5f * (below - above) / curve, 0.5f) * step, most);
        }
        found = best;
        return cost(best);
    };
    if (costTrace.want)
    {
        for (int i = 0; i < ArmCostTrace::count; i++)
        {
            costTrace.cost[i] = cost(glm::radians(15.f * static_cast<float>(i - ArmCostTrace::count / 2)));
        }
    }
    float       anywhere, nearby;
    const float anywhereCost = search(0.f, glm::radians(10.f), 15, anywhere);
    const float nearbyCost   = search(last, glm::radians(2.f), 15, nearby);
    return anywhereCost < 0.8f * nearbyCost - 0.05f ? anywhere : nearby;
}

// Shoulder and arm of `side` (0 left, 1 right) to the wrist.
// make_vrbody.py's HAND_UNIT: metres of the modelled body a hand unit at the default sizes, the size the bare
// forearms' ends are fitted to the hand at.
// The bare forearms' constants are generated by make_vrbody.py (vr_bodybare.inc).
namespace bodybare
{
#include "vr_bodybare.inc"
} // namespace bodybare
constexpr float handUnit = bodybare::handUnit;

// vr_debug_arm: a drawn arm's IK, in the body's axes (forward, left, up; cm from the chest) and in the tracking
// space's (metres from the head: right, up, back; to set up vr_mock_hand poses): the shoulder, the elbow (and where
// the pole alone put it), the wrist, the elbow's angle and swing, the hand's axes, and the wrist's turn against the
// solved forearm (and against the pole's), with its strain, how tucked the elbow is (elbowTuck) and its swing out of
// the torso (degrees). 1: printed once; 2: every frame into arm_trace.txt (the
// game directory), whether a take plays (vr_motion_play) and the client's time.

// The debug traces' open files (vr_debug_arm 2, vr_debug_lean: the main thread's frame).
struct Traces
{
    FILE* arm  = nullptr; // arm_trace.txt (traceArm)
    FILE* lean = nullptr; // lean_trace.txt (traceLean)
};
Traces traces;

void traceArm(const ViewBodies& view,
              const Body&       b,
              int               side,
              const glm::vec3&  shoulder,
              const glm::vec3&  poleElbow,
              const glm::vec3&  poleBend,
              const glm::vec3&  elbow,
              const glm::vec3&  bend,
              const glm::vec3&  wrist,
              const glm::mat3&  handRot,
              float             swivel,
              float             tuck,
              float             out)
{
    const auto&     costTrace = view.costTrace;
    const glm::vec3 o         = b.bones[Chest].pos;
    const auto      dir       = [&](const glm::vec3& v)
    { return glm::vec3{glm::dot(v, b.fwd), glm::dot(v, b.left), glm::dot(v, UP)}; };
    const auto cm = [&](const glm::vec3& v) { return dir(v - o) * (100.f / b.m2w); };
    const auto tr = [&](const glm::vec3& v)
    { return glm::vec3{-glm::dot(v, b.left), glm::dot(v, UP), -glm::dot(v, b.fwd)}; };
    const auto trm      = [&](const glm::vec3& v) { return tr(v - view.debugHead) / units::metresToUnits(); };
    const auto turnFrom = [&](const glm::vec3& e, const glm::vec3& h)
    { return wristTurn(safeNormalize(wrist - e, glm::normalize(e - shoulder)), h, handRot, side); };
    const float     limits = vr_body_wrist_limits.value > 0.f ? vr_body_wrist_limits.value : 1.f; // (0: as at 1)
    const WristTurn t = turnFrom(elbow, bend), t0 = turnFrom(poleElbow, poleBend);
    const float     angle = glm::degrees(
        za::acos(CLAMP(-1.f, glm::dot(glm::normalize(shoulder - elbow), safeNormalize(wrist - elbow, UP)), 1.f)));
    const glm::vec3 S = cm(shoulder), E = cm(elbow), E0 = cm(poleElbow), W = cm(wrist), hf = dir(handRot[0]),
                    hu   = dir(-handRot[2]);
    const char*     line = va(
        "%s S %.1f %.1f %.1f E %.1f %.1f %.1f E0 %.1f %.1f %.1f W %.1f %.1f %.1f elbow %.1f swivel %.1f "
        "hand f %.3f %.3f %.3f u %.3f %.3f %.3f wrist flex %.1f dev %.1f twist %.1f strain %.3f "
        "pole flex %.1f dev %.1f twist %.1f strain %.3f tuck %.2f torso %.1f",
        side == 0 ? "L" : "R",
        S.x,
        S.y,
        S.z,
        E.x,
        E.y,
        E.z,
        E0.x,
        E0.y,
        E0.z,
        W.x,
        W.y,
        W.z,
        angle,
        glm::degrees(swivel),
        hf.x,
        hf.y,
        hf.z,
        hu.x,
        hu.y,
        hu.z,
        glm::degrees(t.flexion),
        glm::degrees(t.deviation),
        glm::degrees(t.twist),
        wristStrain(t, limits),
        glm::degrees(t0.flexion),
        glm::degrees(t0.deviation),
        glm::degrees(t0.twist),
        wristStrain(t0, limits),
        tuck,
        glm::degrees(out));
    if (vr_debug_arm.value >= 2.f)
    {
        FILE*& file = traces.arm;
        if (!file && !(file = fopen(va("%s/arm_trace.txt", com_gamedir), "w")))
        {
            return;
        }
        fprintf(file, "%d %.4f %s\n", motion::playing() ? 1 : 0, cl.time, line);
        return;
    }
    Con_Printf("arm %s\n", line);
    if (costTrace.want)
    {
        Con_Printf("armcost %s", side == 0 ? "L" : "R");
        for (const float c : costTrace.cost)
        {
            Con_Printf(" %.2f", c);
        }
        Con_Printf("\n");
    }
    const glm::vec3 ts = trm(shoulder), te = trm(elbow), tw = trm(wrist), tf = tr(handRot[0]), tu = tr(-handRot[2]);
    Con_Printf("armT %s S %.4f %.4f %.4f E %.4f %.4f %.4f W %.4f %.4f %.4f F %.4f %.4f %.4f U %.4f %.4f %.4f\n",
               side == 0 ? "L" : "R",
               ts.x,
               ts.y,
               ts.z,
               te.x,
               te.y,
               te.z,
               tw.x,
               tw.y,
               tw.z,
               tf.x,
               tf.y,
               tf.z,
               tu.x,
               tu.y,
               tu.z);
    if (side == 1)
    {
        Cvar_SetValueQuick(&vr_debug_arm, 0.f);
    }
}

// The arms' lengths in world units: the upper arm (the shoulder joint to the elbow) and the forearm (the elbow to the
// drawn hand's wrist). Measured (Body Calibration: vr_bodycal_upper_arm and vr_bodycal_forearm, real centimetres), or
// the model's proportions times vr_body_arm_length; the player's tweak on top (vr_body_tweak_*, cm).
struct ArmLengths
{
    float upper{0.f}, fore{0.f};
    bool  calibrated{false};
};
[[nodiscard]] ArmLengths armLengths(float m2w)
{
    const auto* subject = detail::activeSubject();
    const float length  = subject ? subject->armLength : vr_body_arm_length.value;
    const float cm      = detail::metresToUnits() * 0.01f;
    ArmLengths  r;
    // (another player's: his measurements and tweaks, from his calibration: MP_PLAN B3c)
    const bodycal::Arms a = detail::arms();
    r.upper      = armBoneLength(boneLength(UpperArmL, ForearmL) * m2w, length, a.measuredCm[0], a.tweakCm[0], cm);
    r.fore       = armBoneLength(boneLength(ForearmL, HandL) * m2w, length, a.measuredCm[1], a.tweakCm[1], cm);
    r.calibrated = a.calibrated();
    return r;
}

// The clavicle's turn about the base of the neck for a wrist `reach` from the shoulder at rest (the clavicle along
// `lateral`, the chest's up and forward; the arm `armLen` long): it rises by up to `upDegrees` as the hand goes up, and
// swings forward by up to `forwardDegrees` as the hand reaches far forward (from half the arm's length in front of the
// shoulder to 0.9 of it). The model's shoulders rise from the hand level with the shoulder to 0.6 of the arm above it;
// calibrated ones (Body Calibration), continuously from the hand 0.6 of the arm below the shoulder (the arm about 37
// degrees below level) to straight up, as a real shoulder rises through the arm's whole lift (the clavicle's elevation
// with the humerus's, after Ludewig et al. 2009): the calibration's fit measures its amount with this same model.
[[nodiscard]] glm::mat3 clavicleTurn(
    const glm::vec3& reach,
    const glm::vec3& lateral,
    const glm::vec3& cUp,
    const glm::vec3& cFwd,
    float            armLen,
    float            upDegrees,
    float            forwardDegrees,
    bool             calibrated)
{
    const float     from        = calibrated ? -0.6f : 0.f;
    const float     to          = calibrated ? 1.f : 0.6f;
    const float     raiseAmount = CLAMP(0.f, (glm::dot(reach, cUp) / armLen - from) / (to - from), 1.f);
    const float     swingAmount = CLAMP(0.f, (glm::dot(reach, cFwd) / armLen - 0.5f) / 0.4f, 1.f);
    const glm::quat raise       = glm::angleAxis(glm::radians(upDegrees * raiseAmount),
                                                 safeNormalize(glm::cross(lateral, cUp), cFwd));
    const glm::quat swing       = glm::angleAxis(glm::radians(forwardDegrees * swingAmount),
                                                 safeNormalize(glm::cross(lateral, cFwd), cUp));
    return glm::mat3_cast(raise * swing);
}

// How tucked a folded arm's elbow is (0 .. 1, vr_body_elbow_tuck): the wrist within vr_body_elbow_tuck_near of the
// arm's length `armLen` from the shoulder (the hand at the face or the chest) fully, fading out by
// vr_body_elbow_tuck_far (the arm out in front). Only with the hand in front of the shoulder (fading in over its first
// 0.15 of the arm's length) and not raised to the forehead or over it (fading out from 0.15 of the arm's length above
// the shoulder to 0.32): a hand there, or behind the head, lifts the elbow up and out, as a person's does. `up` and
// `forward` are the chest's.
[[nodiscard]] float elbowTuck(const glm::vec3& shoulder,
                              const glm::vec3& wrist,
                              float            armLen,
                              const glm::vec3& up,
                              const glm::vec3& forward)
{
    const float strength = CLAMP(0.f, vr_body_elbow_tuck.value, 1.f);
    if (strength <= 0.f || armLen <= 0.f)
    {
        return 0.f;
    }
    const auto smooth = [](float from, float to, float x)
    {
        const float t = CLAMP(0.f, (x - from) / (to - from), 1.f);
        return t * t * (3.f - 2.f * t);
    };
    const glm::vec3 r      = (wrist - shoulder) / armLen;
    const float     fullAt = CLAMP(0.1f, vr_body_elbow_tuck_near.value, 1.5f);
    const float     noneAt = za::max(fullAt + 0.05f, vr_body_elbow_tuck_far.value);
    const float     folded = 1.f - smooth(fullAt, noneAt, glm::length(r));
    const float     ahead  = smooth(0.f, 0.15f, glm::dot(r, forward));
    const float     below  = 1.f - smooth(0.15f, 0.32f, glm::dot(r, up));
    return strength * folded * ahead * below;
}

// Player yaw axes (forward, left, up): used to store/restore the shoulder offset in player-yaw-local space
// so turning quickly while holding a stuck blade keeps keepOnArm's shoulder sphere aligned with the body.
[[nodiscard]] glm::mat3 playerYawAxes()
{
    glm::vec3 f, r, u;
    hands::angleVectors({0.f, cl.viewangles[YAW], 0.f}, f, r, u);
    return glm::mat3{f, -r, u};
}

// (btnhand6) The elbow's swing to ease the wrist (solveArm) turns at most this fast (radians a second): 480 degrees.
constexpr float swivelRateMost = 8.37758f;

// (ladderelbow) keepBend: under this share of the pole square to the shoulder-to-wrist line the bend keeps its way
// wholly (turns at most keepBendRate), from keepBendAcrossHi not at all (as before); a turn it held back catches up at
// keepBendCatchUp (radians a second) until it is the pole's again.
constexpr float keepBendAcrossLo = 0.3f;
constexpr float keepBendAcrossHi = 0.6f;
constexpr float keepBendRate     = swivelRateMost;
constexpr float keepBendCatchUp  = 2.f * swivelRateMost;
// (ladderpose) A hand on a ladder's rung: its elbow's way, down plus this much out to the arm's side and back from the
// ladder (the body's forward): below the hand and a little outside it, by the rails (solveArm).
constexpr float ladderElbowOut  = 0.4f;
constexpr float ladderElbowBack = 0.3f;

// (ladderelbow) A two-bone arm's bend plane is ill-defined where the shoulder-to-wrist line `line` lies along the pole:
// its part square to the line is small and turns fast as the line moves. Climbing vrtesthall's ladder flat, the hand
// going up onto the rung over the shoulder laid the line along the pole (down, back): `across` (that part's share of
// the pole) 0.99 -> 0.20 in a frame and the elbow swung 8.7 units round. There the bend (`bend`, the pole's: square to
// the line, its elbow `elbow`) starts from the way nearest last frame's elbow (the elbow's least move about the new
// line) and turns from there towards the pole's at most keepBendRate (all of it under keepBendAcrossLo, eased off by
// keepBendAcrossHi); a turn held back catches up at keepBendCatchUp. Away from the pole the bend is the pole's, as
// before. `shoulder`, `wrist`, `a`, `l`: the chain twoBone solved. `fwd`, `up`: the chest's axes (the elbow is kept in
// them: a turning body carries it). Every drawn arm, your own and the other players' (each using its own ArmEase).
void keepBend(int              side,
              const glm::vec3& shoulder,
              const glm::vec3& wrist,
              float            a,
              float            l,
              const glm::vec3& pole,
              const glm::vec3& fwd,
              const glm::vec3& up,
              bool             reset,
              glm::vec3&       elbow,
              glm::vec3&       bend)
{
    auto&           armEase = activeBody().armEase;
    const glm::vec3 across3 = glm::cross(fwd, up);
    const glm::vec3 line    = safeNormalize(wrist - shoulder, -UP);
    const double    now     = vr_gametime;
    if (now != armEase.keepTime[side])
    {
        armEase.keepPrev[side]     = armEase.keepElbow[side];
        armEase.keepPrevTime[side] = armEase.keepTime[side];
        armEase.keepPrevLag[side]  = armEase.keepLag[side];
    }
    const double since  = armEase.keepPrevTime[side] >= 0.0 ? now - armEase.keepPrevTime[side] : -1.0;
    const float  pl     = glm::length(pole);
    const float  across = pl > 1e-4f ? glm::length(pole - line * glm::dot(pole, line)) / pl
                                     : 0.f; // (the pole's share off the line)
    const float  t      = za::clamp((keepBendAcrossHi - across) / (keepBendAcrossHi - keepBendAcrossLo), 0.f, 1.f);
    const float  hold   = t * t * (3.f - 2.f * t);
    bool         lag    = false;
    if (!reset && since > 0.0 && since <= 0.1 && (hold > 0.f || armEase.keepPrevLag[side]))
    {
        const glm::vec3& k     = armEase.keepPrev[side];
        const glm::vec3  was   = fwd * k.x + up * k.y + across3 * k.z;
        const glm::vec3  wasSq = was - line * glm::dot(was, line);
        if (glm::length(wasSq) > 0.1f * glm::length(was))
        {
            const glm::vec3 p    = glm::normalize(wasSq);
            const float     turn = za::atan2(glm::dot(glm::cross(p, bend), line), glm::dot(p, bend));
            const float most  = (keepBendCatchUp + (keepBendRate - keepBendCatchUp) * hold) * static_cast<float>(since);
            const float taken = za::clamp(turn, -most, most);
            lag               = za::abs(turn - taken) > 1e-3f;
            const glm::vec3 kept  = glm::angleAxis(taken, line) * p;
            const glm::vec3 poleE = elbow;
            elbow                 = twoBone(shoulder, wrist, a, l, kept, kept, bend);
            // (vr_debug_arm 5, keepbend: the elbow's move from last frame's as the pole put it, the least any bend
            // gives with these bones (the wrist's own share), and as kept)
            if (vr_debug_arm.value == 5.f)
            {
                glm::vec3       nb;
                const glm::vec3 least = twoBone(shoulder, wrist, a, l, p, p, nb);
                Con_Printf("keepbend %d: across %.2f hold %.2f turn %.1f taken %.1f | pole's %.2f least %.2f kept %.2f\n",
                           side,
                           across,
                           hold,
                           glm::degrees(turn),
                           glm::degrees(taken),
                           glm::distance(poleE - shoulder, was),
                           glm::distance(least - shoulder, was),
                           glm::distance(elbow - shoulder, was));
            }
        }
    }
    const glm::vec3 e       = elbow - shoulder;
    armEase.keepElbow[side] = glm::vec3{glm::dot(e, fwd), glm::dot(e, up), glm::dot(e, across3)};
    armEase.keepTime[side]  = now;
    armEase.keepLag[side]   = lag;
}

// (ladderpose; his note 2026-12-07: "Generally smooth any jump over a small period of time rather than abruptly jump
// multiple units in one frame") The drawn elbow, once everything has posed it, against where it was drawn last frame:
// of its move the wrist forces only the least (the nearest point on this frame's circle of elbows about the
// shoulder-to-wrist line); the rest is its swing round that line, the poles' doing (a tuck letting go, a hand past the
// shoulder, a pose switched on). That swing goes freely up to vr_arm_free_speed (normal motion: as solved);
// past it the elbow catches up over about vr_arm_catchup_time (a gap's share each frame, never less than the free
// speed), turned about that line only: the bones keep their lengths exactly and the hand stays (a straight arm, the
// wrist out of reach, has no swing: kept). The least move itself is not cut: a folded arm whose wrist passes close by
// the shoulder still swings as far as its circle turns over (climbhands' gun hand drawn back past the shoulder from
// the ladder: the wrist 4.35 units, the least elbow 7.90). `shoulder`, `wrist`: the chain solved; `fwd`, `up`: the
// body's facing and the world's up (the elbow is kept in them: a turning body carries it; not the chest's, whose lean
// as a rope slide's crouch lowers the shoulders turned last frame's elbow 5 units off). Every drawn arm, yours and the
// other players' (their ArmEase).
void catchUpElbow(int              side,
                  const glm::vec3& shoulder,
                  const glm::vec3& wrist,
                  const glm::vec3& fwd,
                  const glm::vec3& up,
                  bool             reset,
                  glm::vec3&       elbow,
                  glm::vec3&       bend)
{
    auto&           armEase = activeBody().armEase;
    const glm::vec3 across3 = glm::cross(fwd, up);
    const double    now     = vr_gametime;
    if (now != armEase.catchTime[side])
    {
        armEase.catchPrev[side]     = armEase.catchElbow[side];
        armEase.catchPrevTime[side] = armEase.catchTime[side];
    }
    const double since = armEase.catchPrevTime[side] >= 0.0 ? now - armEase.catchPrevTime[side] : -1.0;
    const float  time  = za::clamp(vr_arm_catchup_time.value, 0.f, 0.5f);
    if (!reset && time > 0.f && since > 0.0 && since <= 0.1)
    {
        const glm::vec3  line  = safeNormalize(wrist - shoulder, -UP);
        const glm::vec3& k     = armEase.catchPrev[side];
        const glm::vec3  was   = fwd * k.x + up * k.y + across3 * k.z;
        const glm::vec3  wasSq = was - line * glm::dot(was, line);
        const glm::vec3  e     = elbow - shoulder;
        const glm::vec3  along = line * glm::dot(e, line);
        const glm::vec3  v     = e - along; // (the solved elbow from its circle's centre)
        const float      r     = glm::length(v);
        if (r > 0.25f && glm::length(wasSq) > 0.1f * glm::length(was))
        {
            const glm::vec3 p    = glm::normalize(wasSq); // (the least move's way)
            const float     turn = za::atan2(glm::dot(glm::cross(p, v), line), glm::dot(p, v));
            const float     gap  = r * za::abs(turn);
            const float     dt   = static_cast<float>(since);
            const float     free = za::clamp(vr_arm_free_speed.value, 0.5f, 20.f) * detail::metresToUnits() * dt;
            const float     most = za::max(free, gap * za::min(1.f, dt / time));
            if (gap > most)
            {
                const float     taken = turn * (most / gap);
                const glm::quat q     = glm::angleAxis(taken - turn, line);
                elbow                 = shoulder + along + q * v;
                bend                  = q * bend;
            }
            if (vr_debug_arm.value == 5.f && gap > free)
            {
                Con_Printf("catchup %d: gap %.2f free %.2f taken %.2f (turn %.1f deg, radius %.1f)\n",
                           side,
                           gap,
                           free,
                           za::min(gap, most),
                           glm::degrees(turn),
                           r);
            }
        }
    }
    const glm::vec3 e        = elbow - shoulder;
    armEase.catchElbow[side] = glm::vec3{glm::dot(e, fwd), glm::dot(e, up), glm::dot(e, across3)};
    armEase.catchTime[side]  = now;
}

// (btnhand6) elbowSteps: each side's elbow and wrist from the shoulder (player-yaw-local) when last posed, that frame,
// and the steps since elbowStepsReset; vr_debug_arm 5 prints each frame's parts.

// The stretch the arm of `side` may take now (vr_body_arm_stretch, or towards vr_embed_arm_stretch while its hand is on
// a blade in a body, or holds the body itself: his note 2026-11-05, "a little bit of IK stretch like we did for the
// enemies"), eased in and back
// (once a frame of game time).
[[nodiscard]] float armStretchNow(int side)
{
    auto&       armEase = activeBody().armEase;
    const bool  onBlade = !posingOther() && (axestick::handOnBlade(side) || view::onHeldBody(side));
    float&      w       = armEase.embed[side];
    double&     at      = armEase.embedTime[side];
    const float dt      = at >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - at, 0.1)) : 0.f;
    at                  = vr_gametime;
    const float ease    = za::max(vr_embed_arm_stretch_ease.value, 0.001f);
    w                   = onBlade ? za::min(1.f, w + dt / ease) : za::max(0.f, w - dt / ease);
    const float normal  = za::max(1.f, vr_body_arm_stretch.value);
    const float smooth  = w * w * (3.f - 2.f * w);
    const float stretch = glm::mix(normal, za::max(normal, vr_embed_arm_stretch.value), smooth);
    // (Flatscreen play's spear thrust: both arms towards vr_flat_thrust_arm_stretch as it goes out, so the other hand
    // keeps on the pole; lanceoffhand, his flat note 2026-11-24. The thrust's own ease is the ease.)
    if (posingOther() || !localFlat())
    {
        return stretch;
    }
    const float out = za::max(flatplay::thrustOutShare(HAND_MAIN), flatplay::thrustOutShare(HAND_OFF));
    const float now = out > 0.f
                          ? glm::mix(stretch, za::max(stretch, za::clamp(vr_flat_thrust_arm_stretch.value, 1.f, 2.f)), out)
                          : stretch;
    // (A thrust that stuck: the most the arm had as it went in it keeps while the hand is on the blade or easing off it,
    // not shrinking out from under keepOnArm while smoothstep is still near 1; eased back once off it. embedhold2/embedholdfix.)
    float&     held        = armEase.flatHeld[side];
    const bool keepStretch = onBlade || view::embedEasing(side);
    held                   = keepStretch ? za::max(held, now) : za::max(now, held - dt / ease * 0.5f);
    // (H's hand on a thing at the feet: the arm goes as much further as the body leans after it, flatfgrab::lean.)
    const float arm  = armEase.upperLen[side] + armEase.foreLen[side];
    const float most = za::max(now, held) + (arm > 0.f ? flatfgrab::lean(side == 0 ? HAND_OFF : HAND_MAIN) / arm : 0.f);
    // (mantleanim, his flat note 2026-12-01: the mantle "causes the arms to stretch in a very unnatural way") A hand on a
    // flat mantle's ledge (easing on or off it too): at most vr_flat_mantle_arm_stretch (keepOnArm keeps it on the arm).
    const float mantle = climb::mantleArms(side == 0 ? HAND_OFF : HAND_MAIN);
    return mantle > 0.f ? za::min(most, za::clamp(vr_flat_mantle_arm_stretch.value, 1.f, 1.5f)) : most;
}

// Body tracking's fit of the arm (vr_bodytrack_arm_fit): the clavicle turns at most this far (degrees) towards the
// tracked shoulder, and it and each arm bone keep within 1 / vr_bodytrack_arm_fit_stretch to vr_bodytrack_arm_fit_stretch
// of their lengths to reach the tracked shoulder and elbow (archive/ROUND22.md, "Elbow fit on real data": Meta's skeleton is
// its own, wider and longer-armed than ours, and its wrists are not ours: 0.8 to 1.25 left the elbow 7 to 12 cm off).
constexpr float     trackedShoulderTurn = 60.f;
[[nodiscard]] float trackedBoneLong()
{
    return CLAMP(1.f, vr_bodytrack_arm_fit_stretch.value, 3.f);
}

// A clavicle before the hand turns it: where its joint stands and its rest turn (the chest's, the shoulders' own
// offset, the crouched pose's). solveArm goes on from here; restShoulders reads the arm's joint off it.
struct ClavicleRest
{
    glm::vec3 pos{0.f};
    glm::mat3 rot{1.f};
    glm::vec3 lateral{0.f};
};

[[nodiscard]] ClavicleRest clavicleRest(const Body& b, int clav)
{
    const Bind&     bd    = bind();
    const Bone&     chest = b.bones[Chest];
    const glm::vec3 cUp   = chest.rot[0];
    const glm::vec3 cFwd  = chest.rot[2];
    ClavicleRest    out;
    out.rot     = chest.rot * glm::transpose(bd.rot[Chest]) * bd.rot[clav];
    out.lateral = out.rot[0];
    // The shoulders' own offset from the chest (bodycal::shoulderOffset: measured, or the default body's, and the
    // tweaks): back, up, and outwards along the clavicle, in metres.
    // Crouched (vr_body_crouch_shoulders_*): further back, up and out, and the collarbone swung back and up about the
    // base of the neck, as deep as the crouch (Body::crouchPose).
    const float     crouched = b.crouchPose;
    const glm::vec3 so       = detail::arms().shoulderOffset +
                               glm::vec3{vr_body_crouch_shoulders_back.value,
                                         vr_body_crouch_shoulders_up.value,
                                         vr_body_crouch_shoulders_out.value} *
                                   crouched;
    out.pos                  = childPos(b, clav) + (-cFwd * so.x + cUp * so.y + out.lateral * so.z) * b.m2w;
    if (crouched != 0.f && (vr_body_crouch_shoulders_swing.value != 0.f || vr_body_crouch_shoulders_shrug.value != 0.f))
    {
        const glm::vec3 swingAxis = safeNormalize(glm::cross(out.lateral, -cFwd), cUp);
        const glm::vec3 shrugAxis = safeNormalize(glm::cross(out.lateral, cUp), cFwd);
        out.rot = glm::mat3_cast(glm::angleAxis(glm::radians(vr_body_crouch_shoulders_shrug.value * crouched), shrugAxis) *
                                 glm::angleAxis(glm::radians(vr_body_crouch_shoulders_swing.value * crouched), swingAxis)) *
                  out.rot;
    }
    return out;
}

// A drawn arm can ease the wrist by swinging the elbow. A forearm-only solve keeps its pole.
void solveArm(ViewBodies& view, Body& b, int side, const HandPose& handPose, bool easeWrists)
{
    auto&       costTrace   = view.costTrace;
    auto&       elbowWatch  = view.elbowWatch;
    auto&       bodyState   = view.body();
    auto&       motionState = bodyState.motion;
    auto&       armEase     = bodyState.armEase;
    auto&       bareArms    = bodyState.bareArms;
    auto&       bodyPitch   = motionState.bodyPitch;
    const auto* subject     = view.remote ? &view.remote->subject : nullptr;
    const int   clav        = side == 0 ? ClavicleL : ClavicleR;
    const int   upper       = clav + 1;
    const int   fore        = clav + 2;
    const int   hand        = clav + 3;

    const Bone&      chest    = b.bones[Chest];
    const glm::vec3  chestUp  = chest.rot[0];
    const glm::vec3  chestFwd = chest.rot[2];
    const glm::vec3& wrist    = handPose.wrist;
    const glm::vec3& handUp   = handPose.up;

    // The shoulder rises when the hand is above it, and swings forward when the hand reaches far
    // forward (the clavicle turns about the base of the neck).
    Bone& c                     = b.bones[clav];
    c                           = Bone{};
    const float        crouched = b.crouchPose;
    const ClavicleRest clavRest = clavicleRest(b, clav);
    const glm::mat3&   rest     = clavRest.rot;
    const glm::vec3&   lateral  = clavRest.lateral;
    c.pos                       = clavRest.pos;

    const ArmLengths    lengths      = armLengths(b.m2w);
    const float         armLen       = lengths.calibrated ? lengths.upper + lengths.fore
                                                          : (boneLength(upper, fore) + boneLength(fore, hand)) * b.m2w;
    const glm::vec3     restShoulder = c.pos + rest * (localOffset(upper) * b.m2w);
    const bodycal::Arms arms         = detail::arms();
    // (calibux2: the demonstration figure's exact arm turns its clavicle as a straight arm along its upper arm would)
    const bool      exact    = subject && subject->exactArms;
    const glm::vec3 upperWay = exact ? safeNormalize(subject->upperWay[side], -UP) : glm::vec3{0.f};
    c.rot                    = clavicleTurn(exact ? upperWay * armLen : wrist - restShoulder,
                                            lateral,
                                            chestUp,
                                            chestFwd,
                                            armLen,
                                            arms.rise,
                                            arms.swing,
                                            lengths.calibrated) *
                               rest;
    // The elbow's axes below (its pole: down, back; the tuck, the spread, the wrist's ease): the chest's, without the
    // crouched trunk's forward lean (Body::unlean; crouchads, his note 2026-11-30: "the elbow/arms are all crooked"
    // crouched on the sights). Leant 46 degrees forward in a full crouch, the chest's down pointed back and its back
    // up, both nearly along an arm reaching forward and up to the sights; what was left of the pole across that arm was
    // a little up and out, and the hand's roll (vr_body_elbow_hand) turned the support elbow straight up over the
    // shoulder. A crouched person's elbows still hang down: the upright arm, lower. (Standing straight unlean is the
    // identity: the same axes as before.)
    const glm::vec3 cUp  = b.unlean * chestUp;
    const glm::vec3 cFwd = b.unlean * chestFwd;

    // Body tracking (vr_bodytrack_arm_fit, by the arm weight): the clavicle turns on, about the base of the neck, to
    // take the shoulder towards the tracked one (a shrug, the shoulder forward or back), by up to trackedShoulderTurn.
    glm::vec3         trackedShoulder{0.f};
    glm::vec3         trackedElbow{0.f};
    float             trackedFit = 0.f;
    bodytrack::ArmFit fitReport; // (vr_bodytrack_stats, vr_bodytrack_dump)
    if (easeWrists && !subject && bodytrack::trackedArm(side, trackedShoulder, trackedElbow, trackedFit))
    {
        fitReport.weight     = trackedFit;
        const glm::vec3 from = safeNormalize(c.rot * localOffset(upper), lateral);
        const glm::vec3 to   = trackedShoulder - c.pos;
        const glm::vec3 axis = glm::cross(from, to);
        if (glm::length(to) > 1e-4f && glm::length(axis) > 1e-6f)
        {
            const float angle     = glm::acos(CLAMP(-1.f, glm::dot(from, glm::normalize(to)), 1.f));
            fitReport.turnLimited = angle > glm::radians(trackedShoulderTurn);
            const float turn      = za::min(angle, glm::radians(trackedShoulderTurn)) * trackedFit;
            c.rot                 = glm::mat3_cast(glm::angleAxis(turn, glm::normalize(axis))) * c.rot;
        }
        // ... and lengthens or shortens (within the arm bones' shares) to put it there: the tracked shoulders may
        // be wider or narrower than ours.
        const glm::vec3 o         = localOffset(upper) * b.m2w;
        const glm::vec3 along     = c.rot * glm::vec3{o.x, 0.f, 0.f};
        const glm::vec3 fixedPart = c.pos + c.rot * glm::vec3{0.f, o.y, o.z};
        if (const float l2 = glm::dot(along, along); l2 > 1e-8f)
        {
            const float want          = glm::dot(trackedShoulder - fixedPart, along) / l2;
            const float s             = CLAMP(1.f / trackedBoneLong(), want, trackedBoneLong());
            fitReport.clavicleClamped = s != want;
            c.stretch                 = glm::mix(1.f, s, trackedFit);
        }
    }

    // The arm: the elbow points down, somewhat out and back, and away from the thumb (turning the palm up brings the
    // elbow in). It may stretch a little to reach.
    Bone& u = b.bones[upper];
    u       = Bone{};
    u.pos   = childPos(b, upper);

    // The model's arms (vr_body_arm_length times its proportions) stretch up to vr_body_arm_stretch, then the shoulder
    // reaches out by up to vr_body_shoulder_reach metres. Calibrated arms (Body Calibration) are the player's own
    // length: past it the shoulder reaches first, as a real one does, and only then does the arm stretch. Only past all
    // of it does the hand leave the arm.
    float a = lengths.upper;
    float l = lengths.fore;
    if (!subject)
    {
        armEase.upperLen[side] = a; // (mantleanim: climb::mantlePlant's elbow on the ledge)
        armEase.foreLen[side]  = l;
    }
    float       d          = glm::distance(wrist, u.pos);
    const float maxStretch = armStretchNow(side);
    // (embedArmPastCmOf: from where the hand is going on a blade, view::embedPinLead, not where it is drawn on its way there.)
    const float dOn           = posingOther() ? d : glm::distance(wrist + view::embedPinLead(side), u.pos);
    armEase.embedPastCm[side] = (dOn - (a + l) * maxStretch - za::max(0.f, vr_body_shoulder_reach.value) * b.m2w) /
                                b.m2w * 100.f;
    if (!subject)
    {
        armEase.pastSeen[side] = view::embedPinSeen(side); // (what that was measured against: embedArmPastFromOf)
        armEase.pastEye        = qvr::geom::vec(r_refdef.vieworg);
        // (embedReachNow: the shoulder from the head the body is posed under in player-yaw-local axes, and the most
        // the arm's wrist reaches. ropefix4: from that head, not the drawn view's place: a view away from the eyes --
        // the third-person camera, the orbit aid, a screenshot's view -- or moved between this pose and the next
        // frame's hands put the shoulder that far off, and keepOnArm pulled hands held on a rope off it, off the wrists.)
        armEase.reachShoulder[side] = glm::transpose(playerYawAxes()) * (u.pos - armEase.reachHead);
        armEase.reachMost[side]     = (a + l) * maxStretch + za::max(0.f, vr_body_shoulder_reach.value) * b.m2w;
        armEase.reachValid[side]    = true;
    }
    if (vr_debug_axestick.value >= 4 && !subject && axestick::handOnBlade(side))
    {
        Con_Printf("embedarm: side %d wrist %.1f %.1f %.1f shoulder %.1f %.1f %.1f: %.1f (on it %.1f) of %.1f x%.2f, past %.1f cm\n",
                   side,
                   wrist.x,
                   wrist.y,
                   wrist.z,
                   u.pos.x,
                   u.pos.y,
                   u.pos.z,
                   d,
                   dOn,
                   a + l,
                   maxStretch,
                   armEase.embedPastCm[side]);
    }
    const auto reachOut = [&]
    {
        if (const float excess = d - (a + l); excess > 0.f)
        {
            const float reach = za::min(excess, za::max(0.f, vr_body_shoulder_reach.value) * b.m2w);
            u.pos += (wrist - u.pos) / d * reach;
            d -= reach;
        }
    };
    if (lengths.calibrated && !exact)
    {
        reachOut();
    }
    const float stretch     = exact ? 1.f : CLAMP(1.f, d / (a + l), maxStretch);
    armEase.stretched[side] = stretch;
    a *= stretch;
    l *= stretch;
    if (!lengths.calibrated && !exact)
    {
        reachOut();
    }
    // (Always: QC measures from what it was as the hand took hold, the stretch not yet eased in.)
    armEase.embedGapCm[side] = za::max(0.f, d - (a + l)) / b.m2w * 100.f;

    // A soft reach (vr_body_arm_soft; polewall, his flat note 2026-11-24): over the last share `s` of the arm's length
    // the elbow eases straight (the solved reach goes on towards the arm's length, never quite to it) and the bones
    // lengthen by as little as keeps the wrist where it is: 1 / (1 - 0.37 s) at the full length, on top of the stretch
    // and the shoulder's reach. A two-bone elbow swings ever faster as its arm comes straight: the shoulders lowered
    // under a hand locked on a pole snapped it 9 cm in a frame (the flat pole slide). Past all of it (the hand off the
    // arm) the arm goes on easing straight towards the wrist, solved for the soft reach's point on the way to it
    // (`ikWrist`), not straight at once (which snapped the other arm 8 cm as its shoulder's reach ran out).
    glm::vec3 ikWrist = wrist;
    if (const float s = exact ? 0.f : CLAMP(0.f, vr_body_arm_soft.value, 0.5f); s > 0.f && d > (a + l) * (1.f - s))
    {
        const float reach = a + l, from = reach * (1.f - s), band = reach * s;
        const auto  soft = [&](float at) { return from + band * (1.f - za::exp(-(at - from) / band)); };
        const float at   = za::min(d, reach);
        const float k    = at / soft(at);
        a *= k;
        l *= k;
        if (d > reach)
        {
            ikWrist = u.pos + (wrist - u.pos) * (soft(d) * k / d);
        }
    }

    // The hand turns the elbow by its roll about the forearm only (vr_body_elbow_hand): the side of the thumb across
    // the forearm that the rest of the pole gives. Bending the wrist (the hand tilted along the forearm: deviation, or
    // Hand Calibration's pitch) doesn't move the elbow; a real one stays put.
    // (Crouched, vr_body_crouch_elbow_out and _back more, as deep as the crouch.)
    const glm::vec3 bodyPole = -cUp + lateral * (vr_body_elbow_out.value + vr_body_crouch_elbow_out.value * crouched) -
                               cFwd * (vr_body_elbow_back.value + vr_body_crouch_elbow_back.value * crouched);
    glm::vec3       bend;
    const glm::vec3 foreGuess   = safeNormalize(wrist - twoBone(u.pos, ikWrist, a, l, bodyPole, lateral, bend), cFwd);
    const glm::vec3 thumbAcross = safeNormalize(handUp - foreGuess * glm::dot(handUp, foreGuess), handUp);
    glm::vec3       pole        = bodyPole - thumbAcross * vr_body_elbow_hand.value;
    float           spreadBy    = 0.f; // (easeWrist)

    // A folded arm (the hand at the face or the chest) tucks its elbow down and back by the ribs, as a person aiming
    // down the sights or holding an axe up by the face does (vr_body_elbow_tuck: elbowTuck): the pole turns down and
    // back (vr_body_elbow_tuck_back per down, which can take the elbow behind the chest), half as far out as the
    // rest's (the elbow under the shoulder, not out to the side, with the hand up by the face) and not turned by the
    // hand's roll (which would take it in across the chest, or out). The wrist's ease swings it out or across only a
    // little (easeWrist), and by the face the hand palm down spreads it less (below).
    // (The drawn arms only, as the wrist's ease: the body-off forearm that carries the wrist gadget stays as it was.)
    const float tuck = easeWrists ? elbowTuck(u.pos, wrist, a + l, cUp, cFwd) : 0.f;
    if (tuck > 0.f)
    {
        const glm::vec3 tucked = -cUp + lateral * (0.5f * vr_body_elbow_out.value) -
                                 cFwd * za::max(0.f, vr_body_elbow_tuck_back.value);
        pole = glm::mix(pole, tucked * (glm::length(pole) / za::max(1e-4f, glm::length(tucked))), tuck);
    }

    // A folded arm (the hand at the face or the chest) with the palm to the floor spreads the elbow out to the side,
    // level with the forearm, as a person's does (wings), instead of standing the forearm up in front of the chest with
    // the wrist bent back 70-80 degrees (within its reach, so nothing else moved it): the pole turns out. Palm up
    // (facing the face) or on its side (a guard), the pole is as before: the elbow tucked
    // in, under the hand. Folded: the wrist within 0.65 of the arm's length of the shoulder, fading out by 0.8 (the
    // hand out in front or at the side swings as before). Palm down: from 0.3 (a little past on its side) to 0.7 (45
    // degrees from flat).
    if (glm::length(handPose.forward) > 0.5f)
    {
        const float     folded = CLAMP(0.f, (0.8f - glm::distance(wrist, u.pos) / (a + l)) / 0.15f, 1.f);
        const glm::vec3 palm = side == 0 ? glm::cross(handPose.forward, handUp) : glm::cross(handUp, handPose.forward);
        const float     palmDown = CLAMP(0.f, (-glm::dot(safeNormalize(palm), UP) - 0.3f) / 0.4f, 1.f);
        const glm::vec3 wings    = (lateral - cUp * 0.35f) * glm::length(pole);
        // By the face (the wrist from 0.15 of the arm's length below the shoulder up) or with the hand pointing up
        // (from 15 degrees over level to 30), a tucked elbow doesn't spread: a palm down there is a gun canted or an
        // axe raised, not the forearm held level before the chest (a look at the wrist), which still spreads.
        const float rise     = glm::dot(wrist - u.pos, cUp) / (a + l);
        const float byFace   = CLAMP(0.f, (rise + 0.15f) / 0.15f, 1.f);
        const float pointsUp = CLAMP(0.f, (glm::dot(safeNormalize(handPose.forward), cUp) - 0.25f) / 0.25f, 1.f);
        spreadBy             = za::min(1.f, folded * palmDown) * (1.f - tuck * za::max(byFace, pointsUp));
        pole                 = glm::mix(pole, wings, spreadBy);
    }
    // Flatscreen play: the free hand on a gun's fore-end, looking up, takes its elbow down under the gun and out at its
    // side (flatsight::elbowPole), as a person's support elbow goes, not up in front of the eye the arm's own pole
    // turns it to there; the wrist's ease below swings it back by as little of that share.
    float flatElbow = 0.f;
    float mantleW   = 0.f; // (vr_debug_arm 5: the mantle's share below)
    if (glm::vec3 way;
        easeWrists && !subject && (flatElbow = flatsight::elbowPole(side == 0 ? HAND_OFF : HAND_MAIN, way)) > 0.f)
    {
        pole = glm::mix(pole, way * glm::length(pole), flatElbow);
    }
    // thrustpose (his flat note 2026-12-04: the elbow "too close to the center and obscures the camera"): a flat
    // one-handed thrust swings the elbow out about the shoulder-to-wrist line by vr_flat_thrust_1h_elbow_out (the hand
    // and its target stay): the pole turned that far about that line, the way that takes it towards the arm's side.
    if (easeWrists && !subject && localFlat())
    {
        const float     swing = flatplay::thrustElbowOut(side == 0 ? HAND_OFF : HAND_MAIN);
        const glm::vec3 line  = safeNormalize(ikWrist - u.pos, cFwd);
        const glm::vec3 off   = pole - line * glm::dot(pole, line);
        if (swing != 0.f && glm::length(off) > 1e-4f)
        {
            const float outward = glm::dot(glm::cross(line, off), lateral) >= 0.f ? 1.f : -1.f;
            pole                = glm::angleAxis(glm::radians(swing) * outward, line) * pole;
        }
    }
    // Lying down (BodyPitch::lying; vr_prone_elbow_out): the elbows out to the sides and down to the floor, as a person
    // aiming lying on his front plants them. The pole above is the chest's: turned forward with the laid trunk, its
    // back (the tuck's, the elbow's own) points up, which stood a sighted gun's elbow up past the head, over the view
    // (his note 2026-11-08). Before the wrist's ease, which still swings it as little as eases the wrist.
    if (const float flare = bodyPitch.lying * CLAMP(0.f, vr_prone_elbow_out.value, 1.f); flare > 0.f)
    {
        const glm::vec3 side    = safeNormalize(lateral - UP * glm::dot(lateral, UP), lateral);
        const glm::vec3 planted = side - UP * 0.25f;
        pole                    = glm::mix(pole, planted * (glm::length(pole) / glm::length(planted)), flare);
    }
    // adspose: a flat-screen player on his sights seen from outside (Body::seenAds, vr_flat_seen_elbows): the arms hold
    // the gun from below, as a rifleman's do: the gun hand's elbow down and out at its side (seenGunElbowOut), the
    // other's down under the fore-end and a little out (seenSupportElbowOut), in the sight line's frame, so neither
    // forearm stands up across the face whatever the look (the arm's own pole is the chest's: looking down the tuck's
    // back turned up past the head, the spread's wings out level with it). Over the rest, and the wrist's ease below
    // swings it back by as little of that share.
    if (b.seenAds > 0.f)
    {
        const bool      gunArm  = (side == 0 ? HAND_OFF : HAND_MAIN) == b.seenHand;
        const glm::vec3 outward = b.seenRight * (side == 0 ? -1.f : 1.f);
        // (down: half the gun's, half the world's -- the gun's alone, looking down 40, took the gun hand's elbow back
        // to the eye's height behind the head, a wing up by the face from in front)
        // Tuck a folded arm more firmly under a short stock when looking down.
        const float     folded = 1.f - geom::smooth01((glm::distance(u.pos, wrist) / b.m2w - 0.15f) / 0.15f);
        const glm::vec3 down   = safeNormalize(-b.seenUp - UP, -UP) - b.seenUp * folded;
        const glm::vec3 way    = safeNormalize(down + outward * (gunArm ? seenGunElbowOut : seenSupportElbowOut) -
                                                   b.seenDir * (gunArm ? seenGunElbowBack : 0.f),
                                               -cUp);
        pole                   = glm::mix(pole, way * glm::length(pole), b.seenAds);
        flatElbow              = za::max(flatElbow, b.seenAds);
    }
    // (ropes10, climbfix, flatwaterclimb) On a climbable rope or pole (local per-hand ropeLine for 0-lag VR/flatscreen
    // detection even without legs/climb_feet, combined with ropeHang for the reaching hand and other players' copies):
    // build the elbow pole directly in the swivel plane perpendicular to the shoulder-to-wrist line so the elbow always
    // flares outwards away from the torso centerline and stays comfortably below/level with the shoulder (never rising
    // into eye level or folding inward across the chest/camera).
    float handRopeW = 0.f;
    if (!subject)
    {
        glm::vec3 ropeAt{0.f}, ropeUp{0.f};
        float     ropeThick = 0.f, w = 0.f;
        if (climb::ropeLine(side == 0 ? HAND_OFF : HAND_MAIN, ropeAt, ropeUp, ropeThick, w))
        {
            handRopeW = w;
        }
    }
    const glm::vec3 worldOut  = side == 0 ? b.left : -b.left;
    const float     ropeShare = za::clamp(vr_rope_elbow_out.value, 0.f, 1.f) * za::max(ropeHang(), handRopeW);
    if (ropeShare > 0.f)
    {
        const glm::vec3 armDir = safeNormalize(ikWrist - u.pos, -UP);
        const glm::vec3 uOut   = safeNormalize(worldOut - armDir * glm::dot(worldOut, armDir), worldOut);
        // Down and back in the player's upright frame (not the tilted chest's cUp, which leans back on a swinging rope
        // so -cUp pointed forward into the camera). Kept unnormalized after orthogonalization against armDir and uOut
        // so it vanishes smoothly (never sign-flipping during a pole slide) and still has dot(uDown, worldOut) == 0.
        const glm::vec3 downRef = glm::normalize(-UP - b.fwd * 0.5f);
        const glm::vec3 uDown   = downRef - armDir * glm::dot(downRef, armDir) - uOut * glm::dot(downRef, uOut);
        // (ropeclimb3c: flat-screen play's own, vr_flat_rope_elbow_wide: the palms turned towards the torso bring the elbows in)
        // (ropeclimb3d: under a level bar faced along it, vr_flat_rope_bar_elbow_wide: the elbows hang under the hands,
        // the forearms up into the palm-down fists, the wrists straight; the upright rope's wide elbows bent them ~60)
        const bool      flatOwn    = localFlat() && !subject;
        const float     wide       = za::clamp(flatOwn ? (climb::flatBarHand(side == 0 ? HAND_OFF : HAND_MAIN)
                                                              ? vr_flat_rope_bar_elbow_wide.value
                                                              : vr_flat_rope_elbow_wide.value)
                                                       : vr_rope_elbow_wide.value,
                                               0.f,
                                               10.f);
        const float     downEffect = za::max(0.f, -glm::dot(uDown, UP));
        const float     downW      = 0.8f + za::max(0.f, glm::dot(uOut, UP)) * downEffect * wide * 0.9f;
        const glm::vec3 way        = safeNormalize(uOut * wide + uDown * downW, uOut);
        pole                       = glm::mix(pole, way * glm::length(pole), ropeShare);
        flatElbow                  = za::max(flatElbow, ropeShare);
    }
    // (ladderpose, his note 2026-12-07: "figure out where a human would keep their elbows IRL") A hand on a ladder's
    // rung (climb::rungHeld; flat and VR, your own body): the elbow below the hand and a little outside it, by the
    // rails, never across the body nor tucked back by the ribs (the folded arm's tuck, which let go in a frame as the
    // hand passed the shoulder): the pole turned towards the world's down, out to the arm's side and a little back
    // (ladderElbowOut, ladderElbowBack) by vr_arm_ladder_elbow as much as the hand is on it; the wrist's ease below
    // swings it back by as little of that share. ROUND26 "ladderpose" has the climbers' pose this follows.
    float ladderW = 0.f;
    if (!subject)
    {
        glm::vec3 rungAxis{0.f}, rungAlong{0.f};
        float     rungThick = 0.f, w = 0.f;
        if (climb::rungHeld(side == 0 ? HAND_OFF : HAND_MAIN, rungAxis, rungAlong, rungThick, w))
        {
            ladderW = za::clamp(vr_arm_ladder_elbow.value, 0.f, 1.f) * w;
        }
    }
    if (ladderW > 0.f)
    {
        const glm::vec3 way = safeNormalize(-UP + worldOut * ladderElbowOut - b.fwd * ladderElbowBack, -UP);
        pole                = glm::mix(pole, way * glm::length(pole), ladderW);
        flatElbow           = za::max(flatElbow, ladderW);
    }
    // (mantleanim) A flat mantle's forearm laid on the ledge (climb::mantleElbow): the elbow towards its place there,
    // from the middle of the shoulder-to-wrist line; the wrist's ease below leaves it.
    if (glm::vec3 onLedge{0.f}; easeWrists && !subject)
    {
        if (const float w = climb::mantleElbow(side == 0 ? HAND_OFF : HAND_MAIN, onLedge); w > 0.f)
        {
            mantleW             = w;
            const glm::vec3 way = safeNormalize(onLedge - (u.pos + ikWrist) * 0.5f, -UP);
            pole                = glm::mix(pole, way * glm::length(pole), w);
            flatElbow           = za::max(flatElbow, w);
        }
    }
    if (exact)
    {
        pole = upperWay;
    }
    glm::vec3 elbow = twoBone(u.pos, ikWrist, a, l, pole, ropeShare > 0.f ? worldOut : lateral, bend);
    // (ladderelbow) With the shoulder-to-wrist line near the pole the bend keeps its way, turning at most so fast (keepBend).
    if (easeWrists)
    {
        keepBend(side, u.pos, ikWrist, a, l, pole, cFwd, cUp, exact || vr_body_elbow_keep.value == 0.f, elbow, bend);
    }
    if (exact)
    {
        elbow = u.pos + upperWay * a; // (the forearm on from it to the wrist, whatever the shoulder did since)
    }

    // The hand bone's axes: the drawn hand's (or, without one, the wrist's roll only).
    const glm::mat3 handRot = glm::length(handPose.forward) > 0.5f
                                  ? basis(handPose.forward, -handUp)
                                  : basis(safeNormalize(wrist - elbow, glm::normalize(elbow - u.pos)), -handUp);

    // Where the hand would bend or turn the wrist past what a wrist does, the elbow swings round (about the line from
    // the shoulder to the wrist) as far as eases it, as a person's does: out when the palm turns down, in when it
    // turns up, up or down when the hand points away from the forearm (easeWrist); it follows the best swing in about
    // a twentieth of a second.
    const glm::vec3 poleElbow = elbow, poleBend = bend; // (vr_debug_arm)
    float (&lastSwivel)[2]      = armEase.swivel;
    double (&lastSwivelTime)[2] = armEase.swivelTime;
    float swivel                = 0.f;
    costTrace.want              = easeWrists && !subject && vr_debug_arm.value == 1.f;
    if (const float limits = easeWrists && !exact ? vr_body_wrist_limits.value : 0.f;
        limits > 0.f && glm::length(handPose.forward) > 0.5f)
    {
        const glm::vec3 axis  = safeNormalize(wrist - u.pos);
        const float     best  = easeWrist(costTrace,
                                          u.pos,
                                          wrist,
                                          elbow,
                                          bend,
                                          handRot,
                                          side,
                                          limits,
                                          lastSwivel[side],
                                          cUp,
                                          lateral,
                                          cFwd,
                                          a,
                                          za::max(0.f, vr_body_elbow_lift.value),
                                          0.03f * b.m2w,
                                          spreadBy,
                                          tuck);
        const double    now   = vr_gametime;
        const double    since = lastSwivelTime[side] >= 0.0 ? CLAMP(0.0, now - lastSwivelTime[side], 0.1) : -1.0;
        swivel = since < 0.0 ? best : glm::mix(lastSwivel[side], best, 1.f - za::exp(-static_cast<float>(since) / 0.05f));
        // (btnhand6: at most swivelRateMost a second: where easeWrist's best swing jumps from one side to the other,
        // the ease's first frame took a quarter of it, 15 degrees and the elbow 2.2 units in a frame on the way back
        // onto the shotgun's grip after a button press.)
        if (since >= 0.0)
        {
            const float most = swivelRateMost * static_cast<float>(since);
            swivel           = lastSwivel[side] + za::clamp(swivel - lastSwivel[side], -most, most);
        }
        const glm::vec3 centre = u.pos + axis * glm::dot(elbow - u.pos, axis);
        const glm::quat q      = glm::angleAxis(swivel * (1.f - flatElbow), axis);
        elbow                  = centre + q * (elbow - centre);
        bend                   = q * bend;
        lastSwivelTime[side]   = now;
    }
    lastSwivel[side] = swivel;

    // Body tracking (vr_bodytrack.cpp): the elbow swung round to the tracked elbow's side (the hand stays).
    if (easeWrists && !subject)
    {
        bodytrack::swivelElbow(side, u.pos, wrist, elbow, bend);
    }

    // An elbow in the torso (the hand across the chest, the pole down and back) swings out of it about the same line,
    // as little as takes it out (vr_body_collide_elbows: the torso's capsules, vr_selfcollide.cpp), eased as above.
    float (&lastOut)[2]      = armEase.out;
    double (&lastOutTime)[2] = armEase.outTime;
    if (easeWrists)
    {
        // (Its joint kept 2 cm out: 3 cm of its flesh's 5.5, less the centimetre an arm at rest lies against the torso
        // by; a relaxed arm hanging at the side is 2.5 cm out.)
        // (another player's: none; the torso's capsules are the local body's)
        const float  want  = posingOther() ? 0.f : selfcollide::elbowSwing(u.pos, elbow, wrist, 0.03f * b.m2w);
        const double now   = vr_gametime;
        const double since = lastOutTime[side] >= 0.0 ? CLAMP(0.0, now - lastOutTime[side], 0.1) : -1.0;
        const float out = since < 0.0 ? want
                                      : glm::mix(lastOut[side], want, 1.f - za::exp(-static_cast<float>(since) / 0.05f));
        lastOut[side]     = za::abs(out) < 1e-4f ? 0.f : out;
        lastOutTime[side] = now;
        if (lastOut[side] != 0.f)
        {
            const glm::vec3 axis   = safeNormalize(wrist - u.pos);
            const glm::vec3 centre = u.pos + axis * glm::dot(elbow - u.pos, axis);
            const glm::quat q      = glm::angleAxis(lastOut[side], axis);
            elbow                  = centre + q * (elbow - centre);
            bend                   = q * bend;
        }
    }

    // (mantle3, his flat note 2026-12-01: "the elbows also move/rotate too much during the animation, it looks jittery")
    // A flat mantle's arm (its hand on the ledge or easing on or off it, or the body leant in over it): the poles above
    // change fast as the hand turns flat and the forearm goes down (the wrist's ease, the planted elbow's pull), and the
    // solved elbow swung up to 90 degrees about the shoulder-to-wrist line in a frame, back and forth. Drawn, its swivel
    // about that line follows the solved one eased (vr_flat_mantle_elbow_ease) and at most vr_flat_mantle_elbow_rate a
    // second (planted on the ledge, quicker: the elbow goes to its place there), the arm's lengths and its hand unchanged.
    // Begun as solved; once the mantle lets it go it catches up with the solved one the same way, then lets go itself.
    if (easeWrists && !subject)
    {
        constexpr float catchUpMost = 0.6f;               // seconds: let go after this whatever the gap
        constexpr float caughtUp    = glm::radians(1.5f); // within this of the solved one: let go
        const int       hand        = side == 0 ? HAND_OFF : HAND_MAIN;
        const float     ease        = za::clamp(vr_flat_mantle_elbow_ease.value, 0.f, 0.3f);
        const bool on = ease > 0.f && localFlat() && (climb::mantleArms(hand) > 0.f || climb::mantleLeanShare() > 0.f);
        double&    at = armEase.mantleTime[side];
        glm::vec3& drawnElbow = armEase.mantleElbow[side];
        float&     off        = armEase.mantleOff[side];
        if (on || at >= 0.0)
        {
            const auto wrapPi = [](float x) { return x - glm::two_pi<float>() * za::round(x / glm::two_pi<float>()); };
            const glm::vec3 axis     = safeNormalize(wrist - u.pos);
            const glm::vec3 ref      = safeNormalize(worldOut - axis * glm::dot(worldOut, axis), cUp);
            const glm::vec3 centre   = u.pos + axis * glm::dot(elbow - u.pos, axis);
            const glm::vec3 v        = elbow - centre;
            const bool      bent     = glm::length(v) >
                                       0.005f * b.m2w; // (half a centimetre: a straight arm's swivel is no turn: kept)
            const auto      swivelOf = [&](const glm::vec3& w)
            { return za::atan2(glm::dot(glm::cross(ref, w), axis), glm::dot(ref, w)); };
            const float  solved = swivelOf(v);
            const double now    = vr_gametime;
            const float  dt     = at >= 0.0 ? static_cast<float>(CLAMP(0.0, now - at, 0.1)) : 0.f;
            // (Where the elbow was drawn last frame, from the shoulder, put on this frame's circle of elbows: the
            // nearest to it, not the same angle about a line that may have swung -- the hand going past the shoulder
            // turns it a quarter turn in a frame, and the same angle about it was a 15-unit jump.)
            const glm::vec3 last       = u.pos + drawnElbow - centre;
            const glm::vec3 lastAcross = last - axis * glm::dot(last, axis);
            float drawnSwivel = at >= 0.0 && glm::length(lastAcross) > 0.005f * b.m2w ? swivelOf(lastAcross) : solved;
            if (bent && dt > 0.f)
            {
                glm::vec3   onLedge{0.f};
                const float pinned = climb::mantleElbow(hand, onLedge); // (planted: as solved, its place on the ledge)
                const float most   = glm::radians(za::clamp(vr_flat_mantle_elbow_rate.value, 60.f, 1440.f)) * dt *
                                     (1.f + 7.f * pinned);
                const float step   = wrapPi(solved - drawnSwivel) *
                                     (1.f - za::exp(-dt / za::max(1e-4f, ease * (1.f - pinned))));
                drawnSwivel        = wrapPi(drawnSwivel + za::clamp(step, -most, most));
            }
            off              = on ? 0.f : off + dt;
            const float turn = wrapPi(drawnSwivel - solved);
            at               = !on && (za::abs(turn) < caughtUp || off > catchUpMost) ? -1.0 : now;
            if (vr_debug_arm.value == 4.f)
            {
                Con_Printf("mantlearm %d: on %d, solved %.1f, drawn %.1f, bent %d, dt %.4f\n",
                           side,
                           on ? 1 : 0,
                           glm::degrees(solved),
                           glm::degrees(drawnSwivel),
                           bent ? 1 : 0,
                           dt);
            }
            if (at >= 0.0 && bent && za::abs(turn) > 1e-5f)
            {
                const glm::quat q = glm::angleAxis(turn, axis);
                elbow             = centre + q * v;
                bend              = q * bend;
            }
            drawnElbow = elbow - u.pos;
        }
    }

    // (ladderpose) An elbow that would jump round its arm in a frame catches up over a short time (catchUpElbow).
    if (easeWrists)
    {
        const glm::vec3 facing = safeNormalize(b.fwd - UP * glm::dot(b.fwd, UP), cFwd);
        // (not with body tracking's fit below: the tracked elbow is where the real one is)
        // (mantlegear: nor while the flat mantle's own smoothing above has the arm, one smoother an arm: on top of it
        // the catch-up kept a planted elbow 2.5 units over its place on the ledge, vr_flatmantle_test's "elbows on the
        // ledge" at lips 80 and 96. It still notes the drawn elbow, so the hand-over back has no step.)
        const bool mantleEased = armEase.mantleTime[side] >= 0.0;
        catchUpElbow(side,
                     u.pos,
                     ikWrist,
                     facing,
                     UP,
                     exact || trackedFit > 0.f || mantleEased || vr_body_elbow_catchup.value == 0.f,
                     elbow,
                     bend);
    }

    // Body tracking (vr_bodytrack_arm_fit): the elbow onto the tracked elbow itself (the swivel above took it only to
    // its side, on our arm's lengths from our shoulder): the upper arm and forearm take the lengths that put it there
    // (each within trackedBoneLong's shares of its own), the hand still on the controller. Last, over the guesses and
    // the torso's push: the tracked elbow is where the real one is.
    if (trackedFit > 0.f)
    {
        const glm::vec3 target = glm::mix(elbow, trackedElbow, trackedFit);
        const float     wantA = glm::distance(target, u.pos), wantL = glm::distance(wrist, target);
        const float     longest = trackedBoneLong();
        float           fa      = CLAMP(a / longest, wantA, a * longest);
        float           fl      = CLAMP(l / longest, wantL, l * longest);
        fitReport.upperClamped  = fa != wantA;
        fitReport.foreClamped   = fl != wantL;
        const float reach       = za::min(glm::distance(wrist, u.pos), a + l); // (as far as the arm reached before)
        if (fa + fl < reach)
        {
            const float k = reach / (fa + fl);
            fa *= k;
            fl *= k;
        }
        glm::vec3 fitBend;
        elbow                = twoBone(u.pos, wrist, fa, fl, target - u.pos, bend, fitBend);
        bend                 = fitBend;
        fitReport.upperShare = fa / za::max(1e-4f, a);
        fitReport.foreShare  = fl / za::max(1e-4f, l);
        fitReport.miss       = glm::distance(elbow, trackedElbow);
        a                    = fa;
        l                    = fl;
    }
    if (easeWrists && !subject)
    {
        bodytrack::armFitted(side, fitReport);
    }

    if (easeWrists && !subject && elbowWatch.frame[side] != host_framecount)
    {
        const glm::mat3 toYaw = glm::transpose(playerYawAxes());
        const glm::vec3 e     = toYaw * (elbow - u.pos);
        const glm::vec3 w     = toYaw * (wrist - u.pos);
        const glm::vec3 e0    = toYaw * (poleElbow - u.pos);
        const bool      next  = elbowWatch.frame[side] == host_framecount - 1;
        const float     step  = next ? glm::distance(e, elbowWatch.elbow[side]) : 0.f;
        const float     wStep = next ? glm::distance(w, elbowWatch.wrist[side]) : 0.f;
        ElbowSteps&     s     = elbowWatch.steps[side];
        if (next)
        {
            const bool most   = step > s.most;
            const bool excess = step - wStep > s.excess;
            if (most)
            {
                s.most      = step;
                s.wristThen = wStep;
            }
            s.excess = za::max(s.excess, step - wStep);
            s.sum += step;
            s.frames++;
            if (vr_debug_arm.value == 6.f && (most || excess))
            {
                Con_Printf("elbowmax %d: step %.2f (wrist %.2f) most %.2f excess %.2f, frame %d\n",
                           side,
                           step,
                           wStep,
                           s.most,
                           s.excess,
                           s.frames);
            }
        }
        s.now = step;
        if (vr_debug_arm.value == 5.f)
        {
            glm::vec3       debugWay;
            const glm::vec3 line = safeNormalize(ikWrist - u.pos, cFwd);
            const float across   = glm::length(pole - line * glm::dot(pole, line)) / za::max(1e-4f, glm::length(pole));
            Con_Printf(
                "armstep %d: elbow %.2f pole's %.2f wrist %.2f | tuck %.2f spread %.2f flat %.2f swivel %.1f out %.1f "
                "across %.2f span %.1f of %.1f | sh %.1f %.1f %.1f pole %.2f %.2f %.2f ads %.2f rope %.2f mantle %.2f sight "
                "%.2f w %.1f %.1f %.1f ladder %.2f bone %.3f\n",
                side,
                step,
                next ? glm::distance(e0, elbowWatch.poleElbow[side]) : 0.f,
                wStep,
                tuck,
                spreadBy,
                flatElbow,
                glm::degrees(swivel),
                glm::degrees(lastOut[side]),
                across,
                glm::length(w),
                a + l,
                (toYaw * (u.pos - armEase.reachHead)).x,
                (toYaw * (u.pos - armEase.reachHead)).y,
                (toYaw * (u.pos - armEase.reachHead)).z,
                (toYaw * safeNormalize(pole)).x,
                (toYaw * safeNormalize(pole)).y,
                (toYaw * safeNormalize(pole)).z,
                b.seenAds,
                ropeShare,
                mantleW,
                flatsight::elbowPole(side == 0 ? HAND_OFF : HAND_MAIN, debugWay),
                w.x,
                w.y,
                w.z,
                ladderW,
                // (ladderpose: the drawn bones off their lengths, the upper arm's or the forearm's to the wrist it
                // was solved for, whichever is more)
                za::max(za::abs(glm::distance(u.pos, elbow) - a), za::abs(glm::distance(elbow, ikWrist) - l)));
        }
        elbowWatch.elbow[side]     = e;
        elbowWatch.wrist[side]     = w;
        elbowWatch.poleElbow[side] = e0;
        elbowWatch.frame[side]     = host_framecount;
    }
    if (easeWrists && !subject && vr_debug_arm.value != 0.f && vr_debug_arm.value < 5.f)
    {
        traceArm(view, b, side, u.pos, poleElbow, poleBend, elbow, bend, wrist, handRot, swivel, tuck, lastOut[side]);
    }

    u.rot     = basis(elbow - u.pos, bend);
    u.stretch = a / (boneLength(upper, fore) * b.m2w); // (the drawn upper arm and forearm each their own length)

    // The forearm turns with the hand's roll: none of it at the elbow, all of it at the wrist, spread along it by
    // its twist joints (vr_body_forearm_twist: the share at its middle; 0.5 turns it evenly). The hand's turn from
    // the untwisted forearm is split into its roll about the forearm (the twist) and the swing that bends the wrist
    // (whatever the twist, the least turn from the forearm to the hand). The bind pose has the palms facing the
    // thighs, thumbs forward: the bones' hint axis is the little finger's side, opposite the top of the (gripping)
    // hand, where the thumb is.
    const glm::vec3 foreDir   = safeNormalize(wrist - elbow, glm::normalize(elbow - u.pos));
    const glm::mat3 untwisted = basis(foreDir, bend);
    const glm::quat turn      = glm::normalize(glm::quat_cast(handRot * glm::transpose(untwisted)));
    float           twist     = 2.f * za::atan2(glm::dot(glm::vec3{turn.x, turn.y, turn.z}, foreDir), turn.w);
    // Kept continuous past a half turn (the nearest to the last frame's, up to 1.25 turns either way): a hand
    // held upside down would otherwise flip the forearm's twist from one side to the other as it shakes.
    float (&lastTwist)[2] = armEase.twist;
    twist -= glm::two_pi<float>() * za::round((twist - lastTwist[side]) / glm::two_pi<float>());
    if (za::abs(twist) > glm::radians(225.f))
    {
        twist -= glm::two_pi<float>() * za::round(twist / glm::two_pi<float>());
    }
    lastTwist[side]            = twist;
    const glm::quat roll       = glm::angleAxis(twist, foreDir);
    const glm::quat wristSwing = glm::normalize(turn * glm::conjugate(roll));

    Bone& f   = b.bones[fore];
    f         = Bone{};
    f.pos     = elbow;
    f.rot     = untwisted;
    f.stretch = l / (boneLength(fore, hand) * b.m2w);

    const float share = CLAMP(0.f, vr_body_forearm_twist.value, 1.f);
    for (int k = 0; k < twistJoints; k++)
    {
        const float at = twistPlaces[k];
        const float s  = at <= 0.5f ? share * at / 0.5f : share + (1.f - share) * (at - 0.5f) / 0.5f;
        Bone&       t  = b.bones[foreHelpers(side) + k];
        t              = Bone{};
        t.pos          = elbow + foreDir * (l * at);
        t.rot          = glm::mat3_cast(glm::angleAxis(twist * s, foreDir)) * untwisted;
        t.stretch      = f.stretch;
    }

    // The wrist joint: all of the roll and half of the bend (the bisector of the forearm and the hand), stretched
    // across the bend by 1 / cos(half the bend), as a mitre joint's section is, so that the bent wrist keeps the
    // thickness of the arm on both sides of it.
    const float     bendAngle      = 2.f * za::acos(CLAMP(-1.f, za::abs(wristSwing.w), 1.f));
    const glm::quat halfWristSwing = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f},
                                                wristSwing.w < 0.f ? -wristSwing : wristSwing,
                                                0.5f);
    Bone&           w              = b.bones[foreHelpers(side) + twistJoints];
    w                              = Bone{};
    w.pos                          = elbow + foreDir * l;
    w.rot                          = glm::mat3_cast(halfWristSwing * roll) * untwisted;
    w.stretch                      = f.stretch; // the forearm's side of the wrist's rings
    if (bendAngle > 1e-3f)
    {
        const glm::vec3 across = glm::transpose(w.rot) * (handRot[0] - foreDir); // in the wrist joint's axes
        const glm::vec3 n      = safeNormalize(across - glm::vec3{across.x, 0.f, 0.f}, glm::vec3{0.f, 0.f, 1.f});
        const float     mitre  = 1.f / za::cos(za::min(bendAngle, glm::radians(120.f)) * 0.5f);
        w.shape                = glm::mat3{1.f} + (mitre - 1.f) * glm::outerProduct(n, n);
    }

    // The hand bone turns with the hand itself, the whole bend: the bracer's lip over the base of the hand goes
    // with it, so that the hand never comes off the arm.
    Bone& h = b.bones[hand];
    h       = Bone{};
    h.pos   = elbow + foreDir * l;
    h.rot   = handRot;
    if (!subject)
    {
        armEase.wristGap[side] = glm::distance(wrist, h.pos);
    }

    // Bare forearms: their ends, fitted round the hand at the default sizes, as big as the hand is drawn against the
    // body (the hand bone's axes are the hand's: x its x, y its y either way, z its -z); the wrist's ring across.
    if (bareArms && handPose.unit.x > 0.f)
    {
        const glm::vec3 grow = glm::clamp(handPose.unit / (b.m2w * handUnit), glm::vec3{0.5f}, glm::vec3{2.f});
        h.shape = glm::mat3{glm::vec3{grow.x, 0.f, 0.f}, glm::vec3{0.f, grow.y, 0.f}, glm::vec3{0.f, 0.f, grow.z}};
        w.shape = w.shape * glm::mat3{glm::vec3{1.f, 0.f, 0.f}, glm::vec3{0.f, grow.y, 0.f}, glm::vec3{0.f, 0.f, grow.z}};
    }
}

// Model bone index of each joint, per model checked (a few: the builds' bodies, their fallback): a table, so that a
// missing build's fallback isn't checked again every frame.
struct ModelInfo
{
    const qmodel_t*            model{nullptr};
    za::String                 name; // the model's (its slot is reused by another after a game change)
    bool                       usable{false};
    bool                       bare{false}; // bare forearms (progs/vrbody*_bare)
    za::Array<int, JointCount> boneOf{};
    glm::vec3                  legShape[VrLegs::parts][VrLegs::corners]{}; // the left leg's parts' hulls (fitLegs)
};

za::Vector<ModelInfo> infos;

[[nodiscard]] const ModelInfo* infoOf(const qmodel_t* model)
{
    for (const ModelInfo& i : infos)
    {
        if (i.model == model && (!model || i.name == model->name))
        {
            return &i;
        }
    }
    return nullptr;
}

// Splitscreen (phase 7): each seat's client poses the bodies it sees (its own entities, each its own memory).
struct Others
{
    BodyState list[otherKeys]; // (the players' then the doll slots': vr_avatar.hpp)
    int       posedFrame{-1};  // the last frame any of them was posed in (poseOther)
};
[[nodiscard]] Others& others()
{
    return seat::part<Others>(posingSeat(), seat::Part::AvatarOthers);
}
[[nodiscard]] auto& othersNow()
{
    return others().list;
}

// The other player's body drawn as `e` this frame, or null.
[[nodiscard]] const BodyState* otherDrawn(const entity_t* e)
{
    if (!e) // (single player too: your own dead body, Subject::doll)
    {
        return nullptr;
    }
    const Others& all = others();
    if (all.posedFrame != host_framecount) // (none this frame: asked for every alias entity, several times a pass)
    {
        return nullptr;
    }
    for (const BodyState& o : all.list)
    {
        if (o.posed.ent == e && o.frame == host_framecount)
        {
            return &o;
        }
    }
    return nullptr;
}

// The turn about `axis` (radians, -pi .. pi) that takes `from` to `to`, less any swing off it.
[[nodiscard]] float twistAbout(const glm::mat3& from, const glm::mat3& to, const glm::vec3& axis)
{
    const glm::quat q = glm::normalize(glm::quat_cast(to * glm::transpose(from)));
    float           t = 2.f * za::atan2(glm::dot(glm::vec3{q.x, q.y, q.z}, axis), q.w);
    return t - glm::two_pi<float>() * za::round(t / glm::two_pi<float>());
}

// The arms' forearm frames from a solved body (its twist joints; neighbours are well under a half turn apart, so the
// angles add up past it).
void keepForearms(const Body& b)
{
    auto& forearms = activeBody().forearms;
    for (int side = 0; side < 2; side++)
    {
        const int     clav   = side == 0 ? ClavicleL : ClavicleR;
        const Bone&   fore   = b.bones[clav + 2];
        const Bone&   hand   = b.bones[clav + 3];
        ForearmTwist& f      = forearms[side == 0 ? HAND_OFF : HAND_MAIN]; // (the left controller, left-handed too)
        f.valid              = true;
        f.elbow              = fore.pos;
        f.untwisted          = fore.rot;
        f.hand               = hand.rot;
        f.length             = glm::distance(fore.pos, hand.pos);
        const glm::vec3 axis = fore.rot[0];
        glm::mat3       last = fore.rot;
        f.places[0]          = 0.f;
        f.angles[0]          = 0.f;
        for (int k = 1; k <= twistJoints + 1; k++)
        {
            const glm::mat3& r = k <= twistJoints ? b.bones[foreHelpers(side) + k - 1].rot : hand.rot;
            f.places[k]        = k <= twistJoints ? twistPlaces[k - 1] : 1.f;
            f.angles[k]        = f.angles[k - 1] + twistAbout(last, r, axis);
            last               = glm::mat3_cast(glm::angleAxis(f.angles[k], axis)) * f.untwisted;
        }
    }
}

// vr_debug_lean: one line a frame into lean_trace.txt (the game directory): the time; the head (x y z, world units) and
// its height (metres); the box's middle (x y); the lean (x y); the pelvis (x y z); each foot (left, right: x y, and its
// lift in metres); whether each is stepping; the walk's amount; and the lean's hold and cues (hands::State).
void traceLean(const Body& b, const hands::State& s)
{
    auto&  motionState = detail::activeMotion();
    auto&  gait        = motionState.gait;
    auto&  stance      = motionState.stance;
    FILE*& file        = traces.lean;
    if (!vr_debug_lean.value)
    {
        if (file)
        {
            fclose(file);
            file = nullptr;
        }
        return;
    }
    if (!file && !(file = fopen(va("%s/lean_trace.txt", com_gamedir), "w")))
    {
        return;
    }
    const glm::vec3& p = b.bones[Pelvis].pos;
    const Foot&      l = stance.feet[0];
    const Foot&      r = stance.feet[1];
    fprintf(file,
            "%.4f %.3f %.3f %.3f %.4f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %d %d %.3f %.3f %.4f "
            "%.4f %.4f %.4f\n",
            vr_gametime,
            s.head.x,
            s.head.y,
            s.head.z,
            s.headHeight,
            s.playerOrigin.x,
            s.playerOrigin.y,
            s.lean.x,
            s.lean.y,
            p.x,
            p.y,
            p.z,
            l.pos.x,
            l.pos.y,
            l.lift,
            r.pos.x,
            r.pos.y,
            r.lift,
            l.step >= 0.f,
            r.step >= 0.f,
            gait.amount,
            s.leanHold,
            s.leanCues.x,
            s.leanCues.y,
            s.leanCues.z,
            s.leanCues.w);
    fflush(file);
}

void queueDebug(const Body& b)
{
    if (!vr_body_debug.value || viewBodies().debugFrame == host_framecount)
    {
        return;
    }
    viewBodies().debugFrame = host_framecount;

    for (int j = 0; j < JointCount; j++)
    {
        const Bone& bone = b.bones[j];
        lines::point(bone.pos, 0.8f, {1.f, 0.9f, 0.2f, 0.8f});
        if (parentOf[j] >= 0)
        {
            lines::line(b.bones[parentOf[j]].pos, bone.pos, 0.3f, {1.f, 0.5f, 0.1f, 0.8f}, {1.f, 0.9f, 0.2f, 0.8f});
        }
        // The bone's hint axis (forward for the spine, the bend for the limbs).
        lines::line(bone.pos, bone.pos + bone.rot[2] * 3.f, 0.2f, {0.2f, 0.6f, 1.f, 0.8f}, {0.2f, 0.6f, 1.f, 0.f});
    }
}

} // namespace

void resetMotion()
{
    auto& state   = activeBody();
    auto& m       = state.motion;
    m.gait        = {};
    m.stance      = {};
    m.water       = {};
    m.climbing    = {};
    m.climbHang   = 0.f;
    m.bodyPitch   = {};
    m.bodyLean    = {};
    state.armEase = {};
    for (auto& f : state.forearms)
        f = {};
}

Torso torso(const hands::State& s, bool crouchPose, float walkMotion)
{
    Body b;
    solveTorso(s, b, 0.f, crouchPose, walkMotion);
    return {{b.bones[Pelvis].pos, b.bones[Pelvis].rot}, {b.bones[Chest].pos, b.bones[Chest].rot}, b.crouchPose};
}

void restShoulders(const hands::State& s, glm::vec3 out[2], float walkMotion)
{
    Body b;
    solveTorso(s, b, 0.f, true, walkMotion);
    for (int side = 0; side < 2; side++)
    {
        const int          clav = side == 0 ? ClavicleL : ClavicleR;
        const ClavicleRest c    = clavicleRest(b, clav);
        out[side]               = c.pos + c.rot * (localOffset(clav + 1) * b.m2w);
    }
}

float crouchPoseWeight(float depth)
{
    if (vr_body_crouch_preview.value >= 0.f)
    {
        depth = vr_body_crouch_preview.value;
    }
    depth                = CLAMP(0.f, depth, 1.f);
    const float strength = za::max(0.f, vr_body_crouch_pose_strength.value);
    if (strength <= 0.f || depth <= 0.f)
    {
        return 0.f;
    }
    return strength * glm::pow(depth, CLAMP(0.1f, vr_body_crouch_pose_curve.value, 10.f));
}

float crouchPoseShare(const hands::State& s)
{
    return torso(s).crouchPose;
}

float terrainDropZ()
{
    auto& gait = detail::activeMotion().gait;
    // (gemrev5: no body drawn, vr_body_mode 0, nothing poses it and the gait's drop would stay as it was left)
    if (posedSeated() || qvr::body::mode() < 1)
    {
        return 0.f;
    }
    // (the leg's length solveTorso clamps by, its legFit's: gait.legWorld; before the first pose the unfitted one)
    const float leg      = gait.legWorld > 0.f ? gait.legWorld
                                               : (boneLength(ThighL, CalfL) + boneLength(CalfL, FootL)) *
                                                     detail::metresToUnits() * units::bodyScale();
    const float bodyDrop = groundDrop(leg, gait.terrainShare, localFlat());
    return za::abs(bodyDrop) > 1e-3f ? bodyDrop : 0.f;
}

bool gaitBob(float& phaseRad, float& amount)
{
    auto& gait = detail::activeMotion().gait;
    if (vr_body_gait.value == 0.f || qvr::body::mode() < 1 || !gait.ikGrounded || gait.amount <= 1e-3f)
    {
        return false;
    }
    phaseRad = gait.phase;
    amount   = gait.amount;
    return true;
}

namespace
{

[[nodiscard]] bool toolCameraNow()
{
    return viewBodies().toolCameraFrame == host_framecount;
}
} // namespace

void noteToolCamera()
{
    viewBodies().toolCameraFrame = host_framecount;
}

hands::State standing(const hands::State& s)
{
    hands::State out = s;
    out.head.z += (units::eyeHeight() - s.headHeight) * units::metresToUnits();
    out.headHeight  = units::eyeHeight();
    out.headAngles  = {0.f, s.bodyYaw, 0.f};
    out.crouchRatio = 0.f;
    // Standing where the head is, upright over it: the box's middle moved under the head, no lean.
    out.playerOrigin += glm::vec3{s.lean.x, s.lean.y, 0.f};
    out.lean           = glm::vec3{0.f};
    out.standingHeight = out.headHeight;
    return out;
}

void armBones(float& upper, float& fore)
{
    upper = boneLength(UpperArmL, ForearmL);
    fore  = boneLength(ForearmL, HandL);
}

Frame uprightChest(const hands::State& s, float yaw, float eyeHeight)
{
    hands::State u    = s;
    const float  rise = (eyeHeight - s.headHeight) * units::metresToUnits();
    u.head.z += rise;
    u.headHeight     = eyeHeight;
    u.standingHeight = eyeHeight;
    u.bodyYaw        = yaw;
    u.crouchRatio    = 0.f;
    u.playerOrigin += glm::vec3{s.lean.x, s.lean.y, 0.f};
    u.lean = glm::vec3{0.f};
    Body b;
    solveTorso(u, b, eyeHeight / units::modelEyeHeight, false);
    return {b.bones[Chest].pos - glm::vec3{0.f, 0.f, rise}, b.bones[Chest].rot};
}

glm::vec3 shoulderInChest(int side, const glm::vec3& wrist, const ShoulderModel& m)
{
    const Bind& bd   = bind();
    const int   clav = side == 0 ? ClavicleL : ClavicleR;
    // The chest bone's axes (up the spine, right, forward) to forward, left, up.
    const auto      flu       = [](const glm::vec3& v) { return glm::vec3{v.z, -v.y, v.x}; };
    const glm::mat3 restLocal = glm::transpose(bd.rot[Chest]) * bd.rot[clav];
    const glm::vec3 lateral   = flu(restLocal[0]);
    const glm::vec3 up{0.f, 0.f, 1.f}, fwd{1.f, 0.f, 0.f};
    const glm::vec3 offset     = -fwd * m.offset.x + up * m.offset.y + lateral * m.offset.z;
    const glm::vec3 pivot      = (flu(localOffset(clav)) + offset) * m.scale;
    const glm::vec3 toShoulder = flu(restLocal * localOffset(clav + 1)) * m.scale;
    const glm::mat3
        turn = clavicleTurn(wrist - (pivot + toShoulder), lateral, up, fwd, m.armLength, m.upDegrees, m.forwardDegrees, m.calibrated);
    return pivot + turn * toShoulder;
}

// (mantleholster, his flat note 2026-12-01: while the mantle played the holsters and pouches "move backwards significantly
// and detach from the body") Your body as drawn over a flat mantle's ledge: leant in as pose() leans it (its head and box,
// climb::mantleLean as last posed), so the gear the Follower carries goes in with the trunk; the reference stays upright.
namespace
{
[[nodiscard]] hands::State drawnLean(const hands::State& s)
{
    hands::State out = s;
    if (!posingOther() && localFlat())
    {
        const glm::vec3 lean = climb::mantleLeanPosed();
        out.head += lean;
        out.playerOrigin += lean;
    }
    return out;
}

// (swimpouch) The trunk solved with `untilt` degrees of the body's pitch taken out (0: as drawn).
// (vrbody) `walkMotion`: the share of the body's motion taken (holsterFollow).
[[nodiscard]] Torso untiltedTorso(const hands::State& s, float untilt, float walkMotion)
{
    auto& bodyPitch = detail::activeMotion().bodyPitch;
    if (untilt == 0.f)
    {
        return torso(s, true, walkMotion);
    }
    const float angle = bodyPitch.angle;
    bodyPitch.angle   = angle - untilt;
    const Torso t     = torso(s, true, walkMotion);
    bodyPitch.angle   = angle;
    return t;
}
} // namespace

Follower::Follower(const hands::State& s, float untilt, float legsLeftOut) :
    now(untiltedTorso(drawnLean(s), untilt, holsterFollow())),
    ref(torso(standing(s), false)),
    legsOff(za::clamp(legsLeftOut, 0.f, 1.f))
{
    auto& bodyState     = activeBody();
    auto& posed         = bodyState.posed;
    auto& posedSkeleton = bodyState.skeleton;
    // (vrbody) A headset's own gear: on the trunk as drawn while no hand is near, on the steady one (`now`) as one
    // comes close (gearPoint).
    if (holsterFollow() < 0.999f)
    {
        onBody  = untiltedTorso(drawnLean(s), untilt, 1.f);
        hand[0] = posed.ent ? posed.palm[0] : s.pos[0]; // (the drawn hands' palms; no body drawn: the hands')
        hand[1] = posed.ent ? posed.palm[1] : s.pos[1];
        steady  = true;
    }
    // (beltgear, his decision 2026-12-07: in flat-screen play the pouch and the chest holsters stay on the belt and follow
    // its motions) Once your flat-screen body is posed from this state, the trunk as drawn: pose() eases the walk's trunk
    // motion, the lean and the pitch for the next frame after posing (updateGait, updateLean, updateBodyPitch), so solving
    // it again here was a frame ahead of the drawn belt (0.2 units at a walk, against the stride and the sway). Moved by
    // the drawn body's ride on the view (flatplay::bodyRide: posed under the head with it), as skeletonUnder carries it.
    // Before this frame's pose (another state), the solve: what the pose will draw. VR: the solve, as before.
    if (posingOther() || !localFlat())
    {
        return;
    }
    if (posed.ent && posed.flat && s.bodyYaw == posed.bodyYaw && s.headAngles == posed.headAngles)
    {
        const glm::vec3 move = drawnLean(s).head - posedSkeleton.head;
        if (glm::length(move + flatplay::bodyRide(s)) <= 0.01f)
        {
            now.pelvis = {posedSkeleton.pelvisFrame.pos + move, posedSkeleton.pelvisFrame.rot};
            now.chest  = {posedSkeleton.chestFrame.pos + move, posedSkeleton.chestFrame.rot};
        }
    }
    // Crouched, the gear's crouched shift (given in the body's facing) turned with the walk's trunk motion (walkTurn):
    // a crouched walk swung the trunk under it, the pouch 1.5 units across the drawn belt.
    if (now.crouchPose > 0.f)
    {
        Body b;
        solveTorso(drawnLean(s), b, 0.f, true, 0.f);
        walk[0] = now.pelvis.rot * glm::transpose(b.bones[Pelvis].rot);
        walk[1] = now.chest.rot * glm::transpose(b.bones[Chest].rot);
    }
}

Torso drawnTorso(const hands::State& s)
{
    if (posingOther() || !localFlat())
    {
        return torso(s);
    }
    const auto&        bodyState     = activeBody();
    const auto&        posed         = bodyState.posed;
    const auto&        posedSkeleton = bodyState.skeleton;
    const glm::vec3    ride          = flatplay::bodyRide(s);
    const hands::State leaned        = drawnLean(s);
    if (posed.ent && posed.flat && s.bodyYaw == posed.bodyYaw && s.headAngles == posed.headAngles &&
        glm::length((leaned.head + ride) - posedSkeleton.head) <= 0.01f)
    {
        return {{posedSkeleton.pelvisFrame.pos, posedSkeleton.pelvisFrame.rot},
                {posedSkeleton.chestFrame.pos, posedSkeleton.chestFrame.rot},
                crouchPoseShare(leaned)};
    }
    Torso t = torso(leaned);
    t.pelvis.pos += ride;
    t.chest.pos += ride;
    return t;
}

glm::vec3 Follower::operator()(Part part, const glm::vec3& standingPoint) const
{
    const glm::vec3 at = carried(part, standingPoint, true);
    return steady ? gearPoint(carried(part, standingPoint, false), at, hand) : at;
}

glm::vec3 Follower::carried(Part part, const glm::vec3& standingPoint, bool steadySpot) const
{
    const Torso& t = steadySpot || !steady ? now : onBody;
    const Frame& f = part == Part::Pelvis ? t.pelvis : t.chest;
    const Frame& r = part == Part::Pelvis ? ref.pelvis : ref.chest;
    return f.pos + f.rot * (glm::transpose(r.rot) * (standingPoint - r.pos));
}

glm::vec3 gearPoint(const glm::vec3& onBody, const glm::vec3& steady, const glm::vec3 hand[2])
{
    // (a holster's handle zone is 3 units round the gun's grip, vr_holster_zone_handle_radius: steady well before it)
    constexpr float headsetGearNear = 5.f, headsetGearFar = 10.f;
    const float     d = za::min(glm::distance(hand[0], steady), glm::distance(hand[1], steady));
    const float     w = za::clamp((headsetGearFar - d) / (headsetGearFar - headsetGearNear), 0.f, 1.f);
    return glm::mix(onBody, steady, w * w * (3.f - 2.f * w));
}

bool Follower::thigh(int side, ThighMotion& out) const
{
    auto& bodyState   = activeBody();
    auto& motionState = bodyState.motion;
    auto& bodyPitch   = motionState.bodyPitch;
    auto& posed       = bodyState.posed;
    if (!posed.ent || !posed.legs || side < 0 || side > 1)
    {
        return false;
    }
    const Frame& p        = now.pelvis;
    out.joint             = p.pos + p.rot * posed.thighJoint[side];
    const glm::mat3 still = p.rot * posed.thighStill[side];
    out.down              = still[0];
    out.turn = p.rot * posed.thighNow[side] * glm::transpose(posed.thighStill[side]) * glm::transpose(p.rot);
    // (flatholsterleg) The standing thigh under the pelvis: the bind pose's (the model stands in it, legs straight down).
    const Bind&     bd       = bind();
    const glm::mat3 standing = glm::transpose(bd.rot[Pelvis]) * bd.rot[side == 0 ? ThighL : ThighR];
    out.fromStanding         = p.rot * posed.thighNow[side] * glm::transpose(standing) * glm::transpose(p.rot);
    // Lying down (BodyPitch::lying): the gear stays on the hips and the belt, by its share. Sliding (::sliding), the hips'
    // holsters ride the legs, down on the floor in front where they are drawn (with the hips, leant back with the trunk,
    // they stood out from the body in front of the camera, high: his note 2026-11-08); the belt's ammo pouch stays on the
    // belt (out.sliding: onBothThighs).
    // (ropes8b, his flat note 2026-11-23: climbing a rope the guns stood out in front of the hips, turned with the thighs
    // wrapped round it) Climbing (a rope, a pole, a ledge: the climbing pose's weight) likewise: the gear stays on the hips.
    // (swimpouch) Swimming, with the gear upright (legsOff): the real belt does not kick with the drawn legs.
    if (const float lie = za::max(za::max(bodyPitch.lying, posed.climb), legsOff); lie > 0.f)
    {
        const glm::quat q = glm::normalize(glm::quat_cast(out.turn));
        out.turn          = glm::mat3_cast(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, q, 1.f - za::min(1.f, lie)));
        const glm::quat f = glm::normalize(glm::quat_cast(out.fromStanding));
        out.fromStanding  = glm::mat3_cast(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, f, 1.f - za::min(1.f, lie)));
    }
    out.sliding = za::min(1.f, bodyPitch.sliding);
    return true;
}

void reset()
{
    infos.clear();
}

namespace
{
qvr::mem::Reset avatarModelSlotsReset{"avatar", qvr::mem::ResetEvent::ModelSlots, qvr::mem::ResetPhase::State, &reset};
} // namespace

namespace
{
[[nodiscard]] constexpr int legJoint(int side, int part)
{
    return (side == 0 ? ThighL : ThighR) + part;
}

// Where a joint is in the model as it was bound (the inverse bind matrix is [R^T | -R^T p]).
[[nodiscard]] glm::vec3 bindJoint(const qmodel_t* model, int bone)
{
    const auto*     hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    const float*    m   = reinterpret_cast<const boneinfo_t*>(reinterpret_cast<const byte*>(hdr) + hdr->boneinfo)[bone]
                              .inverse.mat;
    const glm::vec3 t{m[3], m[7], m[11]};
    return {-(m[0] * t.x + m[4] * t.y + m[8] * t.z),
            -(m[1] * t.x + m[5] * t.y + m[9] * t.z),
            -(m[2] * t.x + m[6] * t.y + m[10] * t.z)};
}

// The way a bone runs in the model as it was bound, and is stretched along (skinBone): its x axis.
[[nodiscard]] glm::vec3 bindAlong(const qmodel_t* model, int bone)
{
    const auto*  hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    const float* m   = reinterpret_cast<const boneinfo_t*>(reinterpret_cast<const byte*>(hdr) + hdr->boneinfo)[bone]
                           .inverse.mat;
    return glm::normalize(glm::vec3{m[0], m[1], m[2]});
}

// A part's own axes in the model as it was bound: up along its bone from the next joint, forward as near the model's as
// that leaves (VrLegs); the boot's the model's.
[[nodiscard]] glm::mat3 partAxes(const qmodel_t* model, int bone, int part)
{
    if (part == 2)
    {
        return glm::mat3{1.f};
    }
    const glm::vec3 up   = -bindAlong(model, bone);
    const glm::vec3 left = glm::normalize(glm::cross(up, glm::vec3{1.f, 0.f, 0.f}));
    return {glm::cross(left, up), left, up};
}

// The model's vertices that make up a part of a leg: those its bone holds, and the rings at its ends it shares with the
// next (the boot: its own only, its shaft goes with the shin).
template <typename Fn>
void eachLegVertex(const qmodel_t* model, int bone, int part, Fn fn)
{
    for (const aliashdr_t* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model))); hdr;
         hdr                   = Mod_NextSurface(const_cast<aliashdr_t*>(hdr)))
    {
        if (hdr->poseverttype != aliashdr_t::PV_IQM)
        {
            continue;
        }
        const auto* v = reinterpret_cast<const iqmvert_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
        for (int i = 0; i < hdr->numverts_vbo; i++)
        {
            int weight = 0;
            for (int w = 0; w < 4; w++)
            {
                weight += v[i].idx[w] == bone ? v[i].weight[w] : 0;
            }
            if (weight >= (part == 2 ? 230 : 100))
            {
                fn(v[i], static_cast<float>(weight) / 255.f);
            }
        }
    }
}

// The hull corners of the left leg's parts, from the model: the vertex furthest out of the corners so far, by the
// direction it is furthest out in, until there are enough (within some millimetres of the whole mesh's hull).
void fitLegs(ModelInfo& info)
{
    constexpr int directions = 256;
    glm::vec3     dirs[directions];
    for (int d = 0; d < directions; d++) // (evenly over the sphere: the golden angle)
    {
        const float z = 1.f - 2.f * (static_cast<float>(d) + 0.5f) / directions;
        const float r = za::sqrt(1.f - z * z), a = 2.39996323f * static_cast<float>(d);
        dirs[d] = {r * za::cos(a), r * za::sin(a), z};
    }
    for (int part = 0; part < VrLegs::parts; part++)
    {
        const int             bone  = info.boneOf[legJoint(0, part)];
        const glm::vec3       joint = bindJoint(info.model, bone);
        const glm::mat3       own   = glm::transpose(partAxes(info.model, bone, part));
        za::Vector<glm::vec3> mesh;
        eachLegVertex(info.model, bone, part, [&](const iqmvert_t& v, float) {
            mesh.pushBack(own * (geom::vec(v.xyz) - joint));
        });
        if (mesh.empty())
        {
            continue;
        }
        glm::vec3 furthest[directions], out[VrLegs::corners];
        float     missing[directions]; // how far the mesh goes past the corners, by direction
        for (int d = 0; d < directions; d++)
        {
            furthest[d] = mesh[0];
            for (const glm::vec3& p : mesh)
            {
                furthest[d] = glm::dot(p - furthest[d], dirs[d]) > 0.f ? p : furthest[d];
            }
            missing[d] = 1e9f;
        }
        const auto worst = [&]
        {
            int at = 0;
            for (int d = 1; d < directions; d++)
            {
                at = missing[d] > missing[at] ? d : at;
            }
            return at;
        };
        for (int i = 0; i < VrLegs::corners; i++)
        {
            const int       to     = worst();
            const glm::vec3 corner = furthest[to];
            info.legShape[part][i] = corner;
            out[i]                 = dirs[to];
            for (int d = 0; d < directions; d++)
            {
                missing[d] = za::min(missing[d], glm::dot(furthest[d] - corner, dirs[d]));
            }
        }
        // Most of what is still missing: the mesh about as much out of the hull as the hull out of the mesh.
        const float more = 0.7f * missing[worst()];
        for (int i = 0; i < VrLegs::corners; i++)
        {
            info.legShape[part][i] += out[i] * more;
        }
    }
}
} // namespace

bool usable(qmodel_t* model)
{
    if (const ModelInfo* known = infoOf(model))
    {
        return known->usable;
    }
    if (infos.size() >= 16)
    {
        infos.clear(); // not expected: a handful of models at most
    }
    infos.emplaceBack();
    ModelInfo& info = infos.back();
    info.model      = model;
    info.name       = model ? model->name : "";
    if (!model || model->type != mod_alias)
    {
        return false;
    }

    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(model));
    if (hdr->poseverttype != aliashdr_t::PV_IQM || hdr->numbones != JointCount)
    {
        return false;
    }

    const auto* bones = reinterpret_cast<const boneinfo_t*>(reinterpret_cast<const byte*>(hdr) + hdr->boneinfo);
    for (int j = 0; j < JointCount; j++)
    {
        const int found = modelmeta::boneIndex(model, jointNames[j], true);
        if (found < 0)
        {
            Con_Printf("%s: no bone \"%s\", not usable as the VR body\n", model->name, jointNames[j]);
            return false;
        }
        info.boneOf[j] = found;

        // The bind position (the inverse bind matrix is [R^T | -R^T p]) should be ours.
        const float*    m = bones[found].inverse.mat;
        const glm::vec3 t{m[3], m[7], m[11]};
        const glm::vec3 pos{-(m[0] * t.x + m[4] * t.y + m[8] * t.z),
                            -(m[1] * t.x + m[5] * t.y + m[9] * t.z),
                            -(m[2] * t.x + m[6] * t.y + m[10] * t.z)};
        if (glm::distance(pos, bind().pos[j] * UNITS) > 0.5f)
        {
            Con_DPrintf("%s: bone \"%s\" is not where vr_avatar.cpp expects it\n", model->name, jointNames[j]);
        }
    }

    info.usable = true;
    info.bare   = ZA_STRSTR(model->name, "_bare.") != nullptr; // (progs/vrbody*_bare.mdl)
    fitLegs(info);
    return true;
}

// The turn taking direction `from` to `to` (the shortest).
[[nodiscard]] glm::quat turnBetween(const glm::vec3& from, const glm::vec3& to)
{
    const glm::vec3 a = safeNormalize(from, UP);
    const glm::vec3 c = safeNormalize(to, UP);
    const float     d = glm::dot(a, c);
    if (d < -0.9999f)
    {
        return glm::angleAxis(glm::pi<float>(), safeNormalize(glm::cross(a, za::abs(a.z) < 0.9f ? UP : FWD), FWD));
    }
    const glm::vec3 axis = glm::cross(a, c);
    return glm::normalize(glm::quat{1.f + d, axis.x, axis.y, axis.z});
}

// The wrist bends with the forearm, but comes off with the hand (make_vrdoll.py).
[[nodiscard]] constexpr int cutParent(int j)
{
    return j == WristL ? HandL : j == WristR ? HandR : parentOf[j];
}

void DollPose::readCuts(int num)
{
    float               stump[4];
    const ragdoll::Rig* rig = ragdoll::stumpLook(num, stump);
    if (!rig)
    {
        return;
    }
    const auto bits = static_cast<za::U32>(stump[0]);
    reach           = stump[1];
    for (int b = 0; b < rig->numBones; b++)
    {
        if (!(bits & (1u << b)))
        {
            continue;
        }
        for (int j = Head; j <= FootR; j++)
        {
            const char* name = j == CalfL ? "shin_l" : j == CalfR ? "shin_r" : jointNames[j];
            if (ZA_STRCMP(name, rig->bones[b].name) == 0)
            {
                cut |= 1u << j;
                break;
            }
        }
    }
    // Both rigs lack the twist helpers. The legacy player model also lacks separate hands and feet.
    for (int j = Head; j < JointCount; j++)
    {
        if (cut & (1u << cutParent(j)))
        {
            cut |= 1u << j;
        }
    }
}

bool DollPose::handCut(int side) const
{
    return cut & (1u << (side == 0 ? HandL : HandR));
}

bool DollPose::armCut(int side) const
{
    return cut & (1u << (side == 0 ? UpperArmL : UpperArmR));
}

void dollStumpLook(const entity_t* e, const aliashdr_t* hdr, float out[4])
{
    if (hdr && hdr->numbones == JointCount)
    {
        if (const BodyState* o = otherDrawn(e); o && o->posed.stumpMask)
        {
            out[0] = static_cast<float>(o->posed.stumpMask);
            out[1] = o->posed.stumpReach;
        }
    }
}

void reportDollCuts(int slot)
{
    const Posed& p         = othersNow()[slot].posed;
    za::U32      collapsed = 0;
    for (int j = 0; j < JointCount; j++)
    {
        const auto* m = &p.shadowSkin[j * 12];
        if (glm::length(glm::vec3{m[0], m[4], m[8]}) < 0.01f)
        {
            collapsed |= 1u << j;
        }
    }
    Con_Printf(" collapsed=%u stumps=%u reach=%.2f\n", collapsed, p.stumpMask, p.stumpMask ? p.stumpReach : 0.f);
}

// A dead player's body (Subject::doll; vr_mpavatar.cpp addDolls): the trunk and head turned as the doll's (each bone's
// bind turned onto its rig bone's rest direction, then with that bone), from the doll's pelvis, the body's own lengths
// down from it; the legs reaching the doll's ankles (scaled to the body's legs) and bending to its knees, the feet with
// its shins; the arms by solveArm to the hands drawn at the doll's wrists (as a living body's to its hands).
void solveDoll(ViewBodies& view, Body& b, const DollPose& d, const HandPose handPoses[2], glm::mat3 still[2])
{
    const Bind& bd        = bind();
    b.m2w                 = detail::metresToUnits() * detail::bodyScale();
    b.legM2w              = b.m2w;
    const glm::mat3 chest = glm::mat3_cast(d.chestRot);
    b.fwd                 = safeNormalize(chest * FWD, FWD);
    b.left                = safeNormalize(chest * glm::vec3{0.f, 1.f, 0.f}, glm::cross(UP, b.fwd));
    b.floorZ              = za::min(d.ankle[0].z, d.ankle[1].z);
    b.footFloorZ          = b.floorZ;
    const auto turned     = [&](int j, const glm::quat& q, const glm::vec3& rest)
    { return glm::mat3_cast(q * turnBetween(bd.rot[j][0], rest)) * bd.rot[j]; };
    Bone& p                  = b.bones[Pelvis];
    p                        = Bone{};
    p.pos                    = d.pelvis;
    p.rot                    = turned(Pelvis, d.pelvisRot, d.pelvisRest);
    const glm::quat spineRot = glm::slerp(d.pelvisRot, d.chestRot, 0.5f);
    const int       trunk[]  = {Spine, Chest, Neck, Head};
    for (const int j : trunk)
    {
        Bone& bone = b.bones[j];
        bone       = Bone{};
        bone.pos   = childPos(b, j);
        bone.rot   = j == Spine   ? turned(j, spineRot, glm::normalize(d.pelvisRest + d.chestRest))
                     : j == Chest ? turned(j, d.chestRot, d.chestRest)
                                  : turned(j, d.headRot, d.headRest);
        bone.size  = d.hideHead && (j == Neck || j == Head) ? COLLAPSED : 1.f;
    }
    solveArm(view, b, 0, handPoses[HAND_OFF], true);
    solveArm(view, b, 1, handPoses[HAND_MAIN], true);
    for (int side = 0; side < 2; side++)
    {
        const int thigh = side == 0 ? ThighL : ThighR;
        Bone&     t     = b.bones[thigh];
        Bone&     c     = b.bones[thigh + 1];
        Bone&     f     = b.bones[thigh + 2];
        t = c = f               = Bone{};
        t.pos                   = childPos(b, thigh);
        const float     a       = boneLength(thigh, thigh + 1) * b.legM2w;
        const float     l       = boneLength(thigh + 1, thigh + 2) * b.legM2w;
        const float     dollLeg = glm::distance(d.hip[side], d.knee[side]) + glm::distance(d.knee[side], d.ankle[side]);
        const glm::vec3 target  = t.pos + (d.ankle[side] - d.hip[side]) * ((a + l) / za::max(dollLeg, 1.f));
        glm::vec3       bend;
        const glm::vec3 knee = twoBone(t.pos, target, a, l, d.knee[side] - 0.5f * (d.hip[side] + d.ankle[side]), b.fwd, bend);
        t.rot                   = basis(knee - t.pos, bend);
        c.pos                   = knee;
        const glm::vec3 shinDir = safeNormalize(target - knee, -UP);
        c.rot                   = basis(shinDir, bend);
        f.pos                   = knee + shinDir * l;
        f.rot = glm::mat3_cast(d.shinRot[side] * turnBetween(bd.rot[thigh + 1][0], d.shinRest[side])) * bd.rot[thigh + 2];
        still[side] = t.rot;
    }
}

// (mantleanim) The state your body is posed from: in third person over a flat mantle's ledge, its head and box leant in
// (climb::mantleLean: the box's middle stands 16 off the face, the chest goes against it), the hands where they are.
hands::State leantState; // seat-shared: a scratch copy, filled and used within one pose() call

glm::vec3 pose(const hands::State& sIn, qmodel_t* model, const entity_t* ent, const HandPose handPoses[2], bool legs)
{
    auto&       view          = viewBodies();
    auto&       bodyState     = view.body();
    auto&       motionState   = bodyState.motion;
    auto&       armEase       = bodyState.armEase;
    auto&       bareArms      = bodyState.bareArms;
    auto&       climbHang     = motionState.climbHang;
    auto&       climbing      = motionState.climbing;
    auto&       footSteps     = motionState.footSteps;
    auto&       posed         = bodyState.posed;
    auto&       posedSkeleton = bodyState.skeleton;
    const auto* subject       = view.remote ? &view.remote->subject : nullptr;
    QVR_PROFILE("avatar IK");
    const glm::vec3 lean = subject || !localFlat() ? glm::vec3{0.f} : climb::mantleLean(sIn.head);
    if (lean != glm::vec3{0.f})
    {
        leantState = sIn;
        leantState.head += lean;
        leantState.playerOrigin += lean;
    }
    const hands::State& s = lean != glm::vec3{0.f} ? leantState : sIn;
    Body                b;
    const ModelInfo*    known = infoOf(model);
    bareArms                  = known && known->bare;
    glm::mat3       still[2];
    const DollPose* doll = subject ? subject->doll : nullptr;
    if (doll)
    {
        solveDoll(view, b, *doll, handPoses, still);
    }
    else
    {
        // The main solve records the rope gap for each body's own climbing history.
        // Auxiliary torso queries must not advance that history.
        solveTorso(s, b, 0.f, true, 1.f, true);
        if (!subject)
            view.debugHead = s.head;
        // (ropefix4: embedReachNow's shoulders from the head given, the view's ride in it, not the mantle's lean.
        // redmantle: but with a first-person mantle's view lean, as keepOnArm's reachHead: this frame's, not a frame late)
        if (!subject)
            armEase.reachHead = sIn.head + climb::mantleViewShifted();

        // The left arm reaches for the left controller (HAND_OFF, left-handed too), the right for the right.
        solveArm(view, b, 0, handPoses[HAND_OFF], true);
        solveArm(view, b, 1, handPoses[HAND_MAIN], true);
        const float dt = legsDeltaTime();
        if (legs)
        {
            updateWater(b, s, dt);
        }
        const glm::vec3 stand = s.head - glm::vec3{s.lean.x, s.lean.y, 0.f}; // where the body stands (the box's middle)
        // (Another player's from how the server has him: lying down, swimming, climbing: MP_PLAN.md, B5b, B5c.)
        updateBodyPitch(s, dt); // (next frame's solveTorso: the trunk's turn)
        updateGait(b, stand, dt);
        updateLean(b, dt); // (bodylean: next frame's solveTorso: the trunk's lean)
        updateStance(b, stand, dt);
        {
            const double t0 = vr_debug_climb_feet.value >= 2.f && !posingOther() ? Sys_DoubleTime() : 0.0;
            updateClimbing(b, dt, legs); // (another player's from his holds: Subject::holds)
            if (!posingOther())
            {
                climbing.updateMs = vr_debug_climb_feet.value >= 2.f ? (Sys_DoubleTime() - t0) * 1000.0 : 0.0;
            }
        }
        solveLeg(b, stand, 0, legs, still[0]);
        solveLeg(b, stand, 1, legs, still[1]);
        if (!posingOther())
        {
            logClimbing(b);
            traceLean(b, s);
            captureLieProbe(b, s);
            gaitTestFrame(b, s);
            legsTestFrame(b, s);
            leanTestFrame(b, s);
            plankTestFrame(b);
            stairsTestFrame(b, s, handPoses);
        }
    }

    // The thighs relative to the pelvis, as they are and standing still (Follower::thigh).
    posed.legs  = legs;
    posed.climb = za::clamp(climbHang, 0.f, 1.f);
    {
        const Bone&     p        = b.bones[Pelvis];
        const glm::mat3 toPelvis = glm::transpose(p.rot);
        for (int side = 0; side < 2; side++)
        {
            const Bone& t          = b.bones[side == 0 ? ThighL : ThighR];
            posed.thighJoint[side] = toPelvis * (t.pos - p.pos);
            posed.thighNow[side]   = toPelvis * t.rot;
            posed.thighStill[side] = toPelvis * still[side];
        }
    }

    // The joints where the body is (before the preview moves it), for the collision proxies (skeleton()).
    {
        Skeleton& k   = posedSkeleton;
        k.m2w         = b.m2w;
        k.head        = s.head;
        k.headJoint   = b.bones[Head].pos;
        k.headEye     = headEyeOf(b);
        k.pelvis      = b.bones[Pelvis].pos;
        k.pelvisFrame = {b.bones[Pelvis].pos, b.bones[Pelvis].rot};
        k.chestFrame  = {b.bones[Chest].pos, b.bones[Chest].rot};
        // (vrbody) Another headset player's gear hangs on those (vr_mpavatar.cpp solveBotGear), and as one of his
        // hands comes to it goes to its steady spot as on his own client (gearPoint): his trunk with his Holsters and
        // Pouches Follow the Sway share of the motion, his Follower's.
        posed.palm[0] = palmOf(handPoses[0]);
        posed.palm[1] = palmOf(handPoses[1]);
        k.gearSteady  = false;
        if (subject && !doll && !subject->flat && subject->holsterSway < 0.999f)
        {
            const Torso gear = torso(s, true, za::clamp(subject->holsterSway, 0.f, 1.f));
            k.pelvisSteady   = gear.pelvis;
            k.chestSteady    = gear.chest;
            k.gearHand[0]    = posed.palm[0];
            k.gearHand[1]    = posed.palm[1];
            k.gearSteady     = true;
        }
        k.headFrame = {b.bones[Head].pos, b.bones[Head].rot};
        k.legs      = legs;
        for (int side = 0; side < 2; side++)
        {
            const int clav   = side == 0 ? ClavicleL : ClavicleR;
            const int hand   = side == 0 ? HAND_OFF : HAND_MAIN; // (the left controller, left-handed too)
            k.shoulder[hand] = b.bones[clav + 1].pos;
            k.elbow[hand]    = b.bones[clav + 2].pos;
            k.wrist[hand]    = b.bones[clav + 3].pos;
            k.handAxis[hand] = b.bones[clav + 3].rot[0];
            k.hip[side]      = b.bones[side == 0 ? ThighL : ThighR].pos;
            k.knee[side]     = b.bones[side == 0 ? CalfL : CalfR].pos;
            const Bone& foot = b.bones[side == 0 ? FootL : FootR];
            k.ankle[side]    = foot.pos;
            k.toe[side]      = foot.pos + foot.rot[0] * (toeLength(side) * b.m2w);
            k.sole[side]     = ankleHeight(side) * b.m2w;
            k.steps[side]    = footSteps[side];
        }
        // Body tracking's debug skeleton and error log (vr_bodytrack.cpp).
        bodytrack::Posed bt{};
        bt.pelvis  = b.bones[Pelvis].pos;
        bt.top     = b.bones[Head].pos;
        bt.neutral = safeNormalize(UP * (glm::distance(bind().pos[Pelvis], bind().pos[Head]) * b.m2w) +
                                   b.fwd * (vr_body_torso_back.value * b.m2w));
        bt.fwd     = b.fwd;
        for (int side = 0; side < 2; side++)
        {
            const int hand    = side == 0 ? HAND_OFF : HAND_MAIN;
            bt.shoulder[side] = k.shoulder[hand];
            bt.elbow[side]    = k.elbow[hand];
            bt.wrist[side]    = k.wrist[hand];
            bt.hip[side]      = k.hip[side];
            bt.knee[side]     = k.knee[side];
            bt.ankle[side]    = k.ankle[side];
        }
        bt.leanHold = s.leanHold;
        if (!posingOther())
        {
            bodytrack::posed(bt);
        }
    }

    // Preview: the body in front of the player, with its head, facing them (2) or turned to show
    // its left side (3).
    if (vr_body_debug.value >= 2.f && !posingOther())
    {
        const glm::vec3 root{s.head.x, s.head.y, 0.f};
        const glm::vec3 centre = root + b.fwd * (1.8f * b.m2w);
        const float     angle  = glm::radians(vr_body_debug.value >= 3.f ? -90.f : 180.f);
        const glm::mat3 turn   = glm::mat3_cast(glm::angleAxis(angle, UP));
        for (Bone& bone : b.bones)
        {
            bone.pos = centre + turn * (bone.pos - root);
            bone.rot = turn * bone.rot;
        }
        b.bones[Neck].size = b.bones[Head].size = 1.f;
    }

    if (!posingOther())
    {
        queueDebug(b);
    }

    // Skinning matrices, relative to the entity (at the pelvis, scaled by k: world units per
    // model unit, so that the bones themselves keep the model's scale and its normals).
    const glm::vec3  origin = b.bones[Pelvis].pos;
    const float      k      = b.m2w / UNITS;
    const auto*      hdr    = static_cast<const aliashdr_t*>(Mod_Extradata(model));
    const auto*      bones  = reinterpret_cast<const boneinfo_t*>(reinterpret_cast<const byte*>(hdr) + hdr->boneinfo);
    const ModelInfo* modelInfo = infoOf(model);
    if (!modelInfo || !modelInfo->usable)
    {
        return origin; // not checked (usable() first) or not usable
    }
    const za::Array<int, JointCount>& boneOf = modelInfo->boneOf;

    // Close each cut at the first missing joint. Shrinking each bone around its own pivot
    // would leave triangles stretched between the severed parts' last physics poses.
    posed.stumpMask = 0;
    if (doll && doll->cut)
    {
        posed.stumpReach = doll->reach;
        for (int j = Head; j < JointCount; j++)
        {
            if (!(doll->cut & (1u << j)))
            {
                continue;
            }
            Bone& bone       = b.bones[j];
            bone.size        = COLLAPSED;
            const int parent = cutParent(j);
            if (doll->cut & (1u << parent))
            {
                bone.pos = b.bones[parent].pos;
            }
            else if (boneOf[j] < 24) // only the cut roots, never the forearm helpers (StumpFlesh)
            {
                posed.stumpMask |= 1u << boneOf[j];
            }
        }
    }

    const auto skinBone = [&](const Bone& bone, float size, const float* inv, float* out)
    {
        const glm::mat3 r = bone.rot * bone.shape *
                            glm::mat3{glm::vec3{bone.stretch * size, 0.f, 0.f},
                                      glm::vec3{0.f, size, 0.f},
                                      glm::vec3{0.f, 0.f, size}};
        const glm::vec3 t = (bone.pos - origin) / k;
        for (int row = 0; row < 3; row++)
        {
            for (int col = 0; col < 4; col++)
            {
                float v = r[0][row] * inv[col] + r[1][row] * inv[4 + col] + r[2][row] * inv[8 + col];
                if (col == 3)
                {
                    v += t[row];
                }
                out[row * 4 + col] = v;
            }
        }
    };
    for (int j = 0; j < JointCount; j++)
    {
        const Bone&  bone = b.bones[j];
        const int    i    = boneOf[j];
        const float* inv  = bones[i].inverse.mat;
        skinBone(bone, bone.size, inv, &posed.skin[i * 12]);
        // The shadow maps': the neck and head as the model has them (the eye views collapse them, solveTorso).
        float* shadow = &posed.shadowSkin[i * 12];
        if ((j == Neck || j == Head) && !doll)
        {
            skinBone(bone, 1.f, inv, shadow);
        }
        else
        {
            ZA_MEMCPY(shadow, &posed.skin[i * 12], 12 * sizeof(float));
        }
    }
    posed.eyes = s.head +
                 (posingOther()
                      ? glm::vec3{0.f}
                      : flatplay::eyeNudge(s.headAngles) +
                            (localFlat() ? glm::vec3{0.f, 0.f, b.groundDrop}
                                         : glm::vec3{0.f})); // (the flatscreen eye, nudged: its inside is hidden from there too)
    posed.m2w = b.m2w;

    posed.ent        = ent;
    posed.model      = model;
    posed.origin     = origin;
    posed.frame      = host_framecount;
    posed.bodyYaw    = s.bodyYaw;
    posed.headAngles = s.headAngles;
    posed.flat       = !posingOther() && !doll && localFlat();
    if (!posingOther())
    {
        playersteps::frame(posedSkeleton); // the player's steps on the feet just posed
        feelTestFrame(s);                  // (flatfeel's test: the body just posed, against this frame's view)
        ropeTestFrame(s);                  // (vr_ropetrunk_test: the same)
    }
    posed.scale    = k;
    const Bind& bd = bind();
    for (int side = 0; side < 2; side++)
    {
        const int clav = side == 0 ? ClavicleL : ClavicleR;
        Shoulder& sh   = posed.shoulders[side];
        sh.joint       = b.bones[clav + 1].pos;
        sh.clavicle    = glm::normalize(glm::quat_cast(b.bones[clav].rot * glm::transpose(bd.rot[clav])));
        sh.upperArm    = glm::normalize(glm::quat_cast(b.bones[clav + 1].rot * glm::transpose(bd.rot[clav + 1])));
        sh.m2w         = b.m2w;

        const int hand      = side == 0 ? HAND_OFF : HAND_MAIN; // (the left controller, left-handed too)
        posed.wrist[hand]   = b.bones[clav + 3].pos;
        posed.forearm[hand] = b.bones[clav + 2].rot[0];
    }
    keepForearms(b);
    return origin;
}

bool skeleton(Skeleton& out)
{
    auto& bodyState     = activeBody();
    auto& posed         = bodyState.posed;
    auto& posedSkeleton = bodyState.skeleton;
    if (!posed.ent)
    {
        return false;
    }
    out = posedSkeleton;
    return true;
}

glm::vec3 poseOther(int                 player,
                    const Subject&      who,
                    const hands::State& s,
                    qmodel_t*           model,
                    const entity_t*     ent,
                    const HandPose      handPoses[2])
{
    auto& view = viewBodies();
    if (player < 1 || player >= otherKeys || view.remote)
    {
        return s.head;
    }
    BodyState& o = othersNow()[player];
    if (o.posedAt < 0.0 || realtime - o.posedAt > 0.5 || realtime < o.posedAt)
    {
        mem::reconstruct(o); // (out of sight a while, or another player in the slot: his feet placed afresh)
    }
    const RemotePose remote{who, {who.action, s.headAngles[YAW], who.onGround, s.playerOrigin, who.player}, o};
    view.remote            = &remote;
    const glm::vec3 origin = pose(s, model, ent, handPoses, true);
    view.remote            = nullptr;
    o.frame                = host_framecount;
    o.posedAt              = realtime;
    others().posedFrame    = host_framecount;
    return origin;
}

void forgetOther(int key)
{
    if (key >= 1 && key < otherKeys)
    {
        mem::reconstruct(othersNow()[key]);
    }
}

bool otherSkeleton(int player, Skeleton& out)
{
    if (player < 1 || player >= otherKeys || othersNow()[player].frame != host_framecount || !othersNow()[player].posed.ent)
    {
        return false;
    }
    out = othersNow()[player].skeleton;
    return true;
}

bool seatOtherSkeleton(int seatIndex, int player, Skeleton& out)
{
    const BodyState* list = seat::part<Others>(seat::at(seatIndex), seat::Part::AvatarOthers).list;
    if (player < 1 || player >= otherKeys || list[player].frame < host_framecount - 1 || !list[player].posed.ent)
    {
        return false;
    }
    out = list[player].skeleton;
    return true;
}

bool otherPitch(int player, float& angle, float& lying, float& sliding)
{
    // (this frame or the last: a report between two frames' poses)
    if (player < 1 || player >= otherKeys || othersNow()[player].frame < host_framecount - 1 ||
        !othersNow()[player].posed.ent)
    {
        return false;
    }
    angle   = othersNow()[player].motion.bodyPitch.angle;
    lying   = othersNow()[player].motion.bodyPitch.lying;
    sliding = othersNow()[player].motion.bodyPitch.sliding;
    return true;
}

bool ownPitch(float& angle, float& lying, float& sliding)
{
    auto& bodyState   = activeBody();
    auto& motionState = bodyState.motion;
    auto& bodyPitch   = motionState.bodyPitch;
    auto& posed       = bodyState.posed;
    if (!posed.ent)
    {
        return false;
    }
    angle   = bodyPitch.angle;
    lying   = bodyPitch.lying;
    sliding = bodyPitch.sliding;
    return true;
}

GaitNow ownGait()
{
    auto&   motionState = detail::activeMotion();
    auto&   bodyPitch   = motionState.bodyPitch;
    auto&   climbing    = motionState.climbing;
    auto&   gait        = motionState.gait;
    auto&   water       = motionState.water;
    GaitNow g;
    g.phase      = trunkPhase(); // (legs2: the arms swing on the legs' own timing)
    g.walk       = gait.amount * (1.f - za::max(bodyPitch.lying, bodyPitch.sliding)) * (1.f - water.swim) *
                   (1.f - za::clamp(climbing.weight, 0.f, 1.f));
    g.run        = gait.run;
    g.forward    = gait.forward;
    g.crawlPhase = gait.crawlPhase;
    g.crawl      = crawlShare(); // (vr_flat_crawl 0: the hands keep still too)
    g.crawling   = gait.crawl * bodyPitch.lying;
    return g;
}

bool otherClimb(int player, float& weight)
{
    if (player < 1 || player >= otherKeys || othersNow()[player].frame < host_framecount - 1 ||
        !othersNow()[player].posed.ent)
    {
        return false;
    }
    weight = othersNow()[player].motion.climbing.weight;
    return true;
}

bool ownClimb(float& weight)
{
    auto& bodyState   = activeBody();
    auto& motionState = bodyState.motion;
    auto& climbing    = motionState.climbing;
    auto& posed       = bodyState.posed;
    if (!posed.ent)
    {
        return false;
    }
    weight = climbing.weight;
    return true;
}

bool otherShoulder(int player, int side, Shoulder& out)
{
    if (player < 1 || player >= otherKeys || side < 0 || side > 1 || othersNow()[player].frame != host_framecount ||
        !othersNow()[player].posed.ent)
    {
        return false;
    }
    out = othersNow()[player].posed.shoulders[side];
    return true;
}

bool skeletonUnder(const glm::vec3& head, Skeleton& out)
{
    if (!skeleton(out))
    {
        return false;
    }
    const glm::vec3 move = head - out.head;
    for (int i = 0; i < 2; i++)
    {
        out.shoulder[i] += move;
        out.elbow[i] += move;
        out.wrist[i] += move;
        out.hip[i] += move;
        out.knee[i] += move;
        out.ankle[i] += move;
        out.toe[i] += move;
    }
    out.head = head;
    return true;
}

namespace
{
// Vertex `v` of the posed body skinned as the shader does (model units, before the entity's origin and scale).
[[nodiscard]] glm::vec3 skinnedVertex(const iqmvert_t& v, const float* skin = nullptr)
{
    auto&     posed = activeBody().posed;
    glm::vec3 p{0.f};
    for (int w = 0; w < 4; w++)
    {
        if (v.weight[w] == 0)
        {
            continue;
        }
        const float* m     = (skin ? skin : posed.skin.data()) + v.idx[w] * 12;
        const float  share = static_cast<float>(v.weight[w]) / 255.f;
        for (int row = 0; row < 3; row++)
        {
            p[row] += share *
                      (m[row * 4] * v.xyz[0] + m[row * 4 + 1] * v.xyz[1] + m[row * 4 + 2] * v.xyz[2] + m[row * 4 + 3]);
        }
    }
    return p;
}
} // namespace

bool posedPoint(const unsigned vert[3], const glm::vec3& bary, glm::vec3& at)
{
    auto& posed = activeBody().posed;
    if (!posed.ent || !posed.ent->model || posed.ent->model->type != mod_alias)
    {
        return false;
    }
    const ModelInfo* const info = infoOf(posed.ent->model);
    if (!info || !info->usable)
    {
        return false;
    }
    glm::vec3 p{0.f};
    int       found = 0;
    unsigned  base  = 0;
    for (const aliashdr_t* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(posed.ent->model)); hdr && found < 3;
         hdr                   = Mod_NextSurface(const_cast<aliashdr_t*>(hdr)))
    {
        if (hdr->poseverttype != aliashdr_t::PV_IQM)
        {
            continue;
        }
        const unsigned count = static_cast<unsigned>(hdr->numverts_vbo);
        const auto*    v     = reinterpret_cast<const iqmvert_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
        for (int k = 0; k < 3; k++)
        {
            if (vert[k] >= base && vert[k] < base + count)
            {
                p += bary[k] * skinnedVertex(v[vert[k] - base]);
                found++;
            }
        }
        base += count;
    }
    if (found < 3)
    {
        return false;
    }
    at = geom::vec(posed.ent->origin) + p * posed.scale;
    return true;
}

bool posedMesh(za::Vector<glm::vec3>&     verts,
               za::Vector<unsigned>&      tris,
               za::Vector<unsigned char>& parts,
               bool                       withHead,
               za::Vector<glm::vec2>*     st)
{
    auto& posed = activeBody().posed;
    verts.clear();
    tris.clear();
    parts.clear();
    if (st)
    {
        st->clear();
    }
    if (!posed.ent || !posed.ent->model || posed.ent->model->type != mod_alias)
    {
        return false;
    }
    qmodel_t* const        model = posed.ent->model;
    const ModelInfo* const info  = infoOf(model);
    if (!info || !info->usable)
    {
        return false;
    }
    const glm::vec3                      origin = geom::vec(posed.ent->origin);
    za::Array<unsigned char, JointCount> partOfBone{};
    for (int j = 0; j < JointCount; j++)
    {
        const char* const name      = jointNames[j];
        partOfBone[info->boneOf[j]] = j == Neck || j == Head ? 1
                                      : ZA_STRSTR(name, "arm") || ZA_STRSTR(name, "hand") || ZA_STRSTR(name, "wrist") ||
                                              ZA_STRSTR(name, "twist")
                                          ? 2
                                          : 0;
    }
    for (const aliashdr_t* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(model)); hdr;
         hdr                   = Mod_NextSurface(const_cast<aliashdr_t*>(hdr)))
    {
        if (hdr->poseverttype != aliashdr_t::PV_IQM)
        {
            continue;
        }
        const unsigned base = static_cast<unsigned>(verts.size());
        const auto*    v    = reinterpret_cast<const iqmvert_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
        const auto*    idx = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
        za::Vector<unsigned char>& vertPart = posedMeshScratch.vertPart;
        vertPart.clear();
        for (int i = 0; i < hdr->numverts_vbo; i++)
        {
            int weightOf[3]{0, 0, 0};
            for (int w = 0; w < 4; w++)
            {
                weightOf[partOfBone[v[i].idx[w]]] += v[i].weight[w];
            }
            verts.pushBack(origin + skinnedVertex(v[i], withHead ? posed.shadowSkin.data() : nullptr) * posed.scale);
            if (st)
            {
                st->pushBack(glm::vec2{v[i].st[0], v[i].st[1]});
            }
            vertPart.pushBack(weightOf[1] >= 127 ? 1 : weightOf[2] >= 127 ? 2 : 0);
        }
        for (int i = 0; i + 2 < hdr->numindexes; i += 3)
        {
            tris.pushBack(base + idx[i]);
            tris.pushBack(base + idx[i + 1]);
            tris.pushBack(base + idx[i + 2]);
            int count[3]{0, 0, 0};
            count[vertPart[idx[i]]]++;
            count[vertPart[idx[i + 1]]]++;
            count[vertPart[idx[i + 2]]]++;
            parts.pushBack(count[1] >= 2 ? 1 : count[2] >= 2 ? 2 : 0);
        }
    }
    return !tris.empty();
}

namespace
{
// The own body's model as last posed, this frame or the last, its legs drawn; else null.
[[nodiscard]] const ModelInfo* lastPosedLegs()
{
    const auto& posed = activeBody().posed;
    if (!posed.legs || !posed.model || posed.frame < 0 || host_framecount - posed.frame > 1)
    {
        return nullptr;
    }
    const ModelInfo* const info = infoOf(posed.model);
    return info && info->usable ? info : nullptr;
}
} // namespace

bool drawnLegs(VrLegs& out)
{
    const ModelInfo* const info = lastPosedLegs();
    if (!info)
    {
        return false;
    }
    const auto& posed = activeBody().posed;
    // A joint of the bind pose moved by a bone's skinning (world, from the entity).
    const auto moved = [&](int bone, const glm::vec3& p)
    {
        const float* m = &posed.skin[static_cast<za::SizeT>(bone) * 12];
        return posed.scale * glm::vec3{m[0] * p.x + m[1] * p.y + m[2] * p.z + m[3],
                                       m[4] * p.x + m[5] * p.y + m[6] * p.z + m[7],
                                       m[8] * p.x + m[9] * p.y + m[10] * p.z + m[11]};
    };
    for (int side = 0; side < 2; side++)
    {
        for (int part = 0; part < VrLegs::parts; part++)
        {
            const int       bone  = info->boneOf[legJoint(side, part)];
            const glm::vec3 joint = bindJoint(posed.model, bone);
            const float*    m     = &posed.skin[static_cast<za::SizeT>(bone) * 12];
            glm::mat3 axes{glm::vec3{m[0], m[4], m[8]}, glm::vec3{m[1], m[5], m[9]}, glm::vec3{m[2], m[6], m[10]}};
            const glm::vec3 along  = bindAlong(posed.model, bone);
            const float     longer = glm::length(axes * along);
            if (!(longer > 1e-3f))
            {
                return false; // (a leg cut off)
            }
            // The bone's turn alone: its stretch (the leg fit, Leg IK Stretch, a kick's reach) taken back along it.
            const glm::mat3 turn = axes * (glm::mat3{1.f} + (1.f / longer - 1.f) * glm::outerProduct(along, along));
            VrLegs::Part&   to   = out.part[side][part];
            to.at                = posed.origin + moved(bone, joint);
            to.rot               = glm::normalize(glm::quat_cast(turn * partAxes(posed.model, bone, part)));
            to.length            = part < 2 ? longer : 1.f;
            if (side == 0)
            {
                for (int i = 0; i < VrLegs::corners; i++)
                {
                    out.shape[part][i] = info->legShape[part][i] * posed.scale;
                }
            }
        }
    }
    return true;
}

bool legMesh(int side, int part, za::Vector<glm::vec4>& out)
{
    out.clear();
    const ModelInfo* const info = lastPosedLegs();
    if (!info)
    {
        return false;
    }
    const auto& posed = activeBody().posed;
    eachLegVertex(posed.model, info->boneOf[legJoint(side, part)], part, [&](const iqmvert_t& v, float held) {
        out.pushBack(glm::vec4{posed.origin + skinnedVertex(v) * posed.scale, held});
    });
    return !out.empty();
}

void hide()
{
    auto& bodyState   = activeBody();
    auto& forearms    = bodyState.forearms;
    auto& posed       = bodyState.posed;
    posed.ent         = nullptr;
    forearms[0].valid = forearms[1].valid = false;
}

bool forearm(int hand, glm::vec3& wrist, glm::vec3& direction)
{
    auto& posed = activeBody().posed;
    if (!posed.ent)
    {
        return false;
    }
    wrist     = posed.wrist[hand];
    direction = posed.forearm[hand];
    return true;
}

float embedArmGapCm(int hand)
{
    auto& armEase = activeBody().armEase;
    return hand == 0 || hand == 1 ? armEase.embedGapCm[hand] : 0.f;
}

namespace
{
// Explicit seats always refer to their own arms, even during another pose.
[[nodiscard]] const ArmEase& armEaseOf(const int s)
{
    return s < 0 ? activeBody().armEase : viewBodies(seat::at(s)).self.armEase;
}
} // namespace

float embedArmGapCmOfImpl(int seatIndex, int hand)
{
    return hand == 0 || hand == 1 ? armEaseOf(seatIndex).embedGapCm[hand] : 0.f;
}

float embedArmPastCmOfImpl(int seatIndex, int hand)
{
    return hand == 0 || hand == 1 ? armEaseOf(seatIndex).embedPastCm[hand] : 0.f;
}

void embedArmPastFromOfImpl(int seatIndex, int hand, glm::vec3& seen, glm::vec3& eye)
{
    const ArmEase& a = armEaseOf(seatIndex);
    seen             = hand == 0 || hand == 1 ? a.pastSeen[hand] : glm::vec3{0.f};
    eye              = a.pastEye;
}

bool embedReachNow(int hand, const glm::vec3& head, glm::vec3& shoulder, float& most)
{
    auto& armEase = activeBody().armEase;
    if ((hand != 0 && hand != 1) || !armEase.reachValid[hand])
    {
        return false;
    }
    shoulder = head + playerYawAxes() * armEase.reachShoulder[hand];
    most     = armEase.reachMost[hand];
    return most > 0.f;
}

float armWristGap(int hand)
{
    auto& armEase = activeBody().armEase;
    return hand == 0 || hand == 1 ? armEase.wristGap[hand] : 0.f;
}

void elbowStepsReset()
{
    for (int side = 0; side < 2; side++)
    {
        viewBodies().elbowWatch.steps[side] = ElbowSteps{};
    }
}

ElbowSteps elbowSteps(int hand)
{
    return hand == 0 || hand == 1 ? viewBodies().elbowWatch.steps[hand] : ElbowSteps{};
}

float armStretched(int hand)
{
    auto& armEase = activeBody().armEase;
    return hand == 0 || hand == 1 ? armEase.stretched[hand] : 1.f;
}

bool armBones(int hand, float& upper, float& fore)
{
    auto& armEase = activeBody().armEase;
    if (hand != 0 && hand != 1)
    {
        return false;
    }
    upper = armEase.upperLen[hand];
    fore  = armEase.foreLen[hand];
    return upper > 0.f && fore > 0.f;
}

bool forearmFrame(int hand, float along, ForearmFrame& out)
{
    auto& forearms = activeBody().forearms;
    if (hand < 0 || hand > 1 || !forearms[hand].valid)
    {
        return false;
    }
    const ForearmTwist& f = forearms[hand];
    along                 = CLAMP(0.f, along, 1.f);
    int k                 = 1;
    while (k < twistJoints + 1 && f.places[k] < along)
    {
        k++;
    }
    const float     t     = (along - f.places[k - 1]) / za::max(f.places[k] - f.places[k - 1], 1e-4f);
    const float     angle = glm::mix(f.angles[k - 1], f.angles[k], t);
    const glm::vec3 axis  = f.untwisted[0];
    out.point             = f.elbow + axis * (f.length * along);
    out.axes              = glm::mat3_cast(glm::angleAxis(angle, axis)) * f.untwisted;
    out.hand              = f.hand;
    out.length            = f.length;
    return true;
}

namespace
{
// make_vrbody.py's BUILDS (vrbody_lean, vrbody, vrbody_brawny, vrbody_fem: FEMININE).
constexpr BuildShape buildShapes[bodyBuilds] = {
    {0.9f, 0.965f, 1.f, 1.f, 0.88f, 0.9f, 0.88f, "progs/vrbody_lean.mdl", "progs/vrbody_lean_bare.mdl"},
    {1.2f, 1.07f, 1.f, 1.f, 1.f, 1.f, 1.f, "progs/vrbody.mdl", "progs/vrbody_bare.mdl"},
    {1.5f, 1.175f, 1.f, 1.f, 1.2f, 1.1f, 1.18f, "progs/vrbody_brawny.mdl", "progs/vrbody_brawny_bare.mdl"},
    {0.9f, 1.f, 0.816f, 0.5f, 0.88f, 1.f, 0.8f, "progs/vrbody_fem.mdl", "progs/vrbody_fem_bare.mdl"},
};
} // namespace

int bodyBuild()
{
    return CLAMP(0, static_cast<int>(vr_body_build.value), bodyBuilds - 1);
}

const BuildShape& buildShape(int build)
{
    return buildShapes[CLAMP(0, build, bodyBuilds - 1)];
}

void forearmGirth(int build, float along, float& hint, float& other, bool bare)
{
    // make_vrbody.py: BUILDS' muscularity m (0.9, 1.2, 1.5, 0.9), forearms fm = 1.08 m, wrists wm = 1 + 0.3 (m - 1);
    // the bracer's rings (loft "bracer") at 0.13, 0.19 and 0.225 m from the elbow and at the wrist (0.26).
    const float m  = buildShape(build).muscle;
    const float fm = m * 1.08f;
    const float wm = 1.f + (m - 1.f) * 0.3f;
    struct Ring
    {
        float at, u, v;
    };
    Ring rings[6] = {{0.13f, 0.049f * fm, 0.043f * fm},
                     {0.19f, za::max(0.041f * wm, 0.040f), za::max(0.033f * wm, 0.0335f)},
                     {0.225f, za::max(0.0385f * wm, 0.039f), za::max(0.030f * wm, 0.0325f)},
                     {0.26f, za::max(0.036f * wm, 0.037f), za::max(0.027f * wm, 0.0295f)}};
    int  count    = 4;
    if (bare)
    {
        // make_vrbody.py's bare_rings: the skin's ring at 0.15 m, then smoothly down to the hand's wrist (its fitted
        // ring's extents, the back's and the palm's sides averaged), the jointed hand at the default size.
        constexpr float handU = bodybare::wristU, handV = bodybare::wristV;
        const float     u15      = glm::mix(0.046f * fm, 0.037f * wm, 3.f / 7.f);
        const float     v15      = glm::mix(0.040f * fm, 0.029f * wm, 3.f / 7.f);
        const float     places[] = {0.15f, 0.19f, 0.225f, 0.26f};
        // The elbow lug can lie before the bare taper begins. Fit that thicker skin too, rather than
        // clamping both bands to the smaller 0.15 m ring and burying the elbow band inside the arm.
        rings[0] = {0.05f, 0.052f * fm, 0.050f * fm};
        rings[1] = {0.12f, 0.046f * fm, 0.040f * fm};
        count    = 6;
        for (int k = 0; k < 4; k++)
        {
            const float t    = (places[k] - 0.15f) / 0.11f;
            const float ease = 1.f - t * t * (3.f - 2.f * t);
            rings[k + 2]     = {places[k], handU + (u15 - handU) * ease, handV + (v15 - handV) * ease};
        }
    }
    const float at = CLAMP(rings[0].at, along * 0.26f, rings[count - 1].at);
    int         k  = 1;
    while (k < count - 1 && rings[k].at < at)
    {
        k++;
    }
    const float t = (at - rings[k - 1].at) / (rings[k].at - rings[k - 1].at);
    hint          = glm::mix(rings[k - 1].u, rings[k].u, t);
    other         = glm::mix(rings[k - 1].v, rings[k].v, t);
}

void solveArms(const hands::State& s, const HandPose handPoses[2])
{
    auto& view     = viewBodies();
    auto& bareArms = view.body().bareArms;
    QVR_PROFILE("avatar arms");
    Body b;
    solveTorso(s, b);
    bareArms = false; // (no body drawn: its frames only)
    solveArm(view, b, 0, handPoses[HAND_OFF], false);
    solveArm(view, b, 1, handPoses[HAND_MAIN], false);
    keepForearms(b);
}

bool shoulder(int side, Shoulder& out)
{
    auto& posed = activeBody().posed;
    if (!posed.ent || side < 0 || side > 1)
    {
        return false;
    }
    out = posed.shoulders[side];
    return true;
}

bool shoulderLastPosed(int side, Shoulder& out)
{
    auto& posed = activeBody().posed;
    if (posed.frame < 0 || host_framecount - posed.frame > 1 || side < 0 || side > 1)
    {
        return false;
    }
    out = posed.shoulders[side];
    return true;
}

const entity_t* posedEntity()
{
    auto& posed = activeBody().posed;
    return posed.ent;
}

const float* skinWithHead()
{
    auto& posed = activeBody().posed;
    return posed.ent ? posed.shadowSkin.data() : nullptr;
}

float modelScale(const entity_t* e)
{
    auto& posed = activeBody().posed;
    if (const entity_t* source = view::cloneSource(e))
    {
        e = source; // (the body's mirror image: vr_bodyclone.cpp)
    }
    if (const entity_t* body = qvr::view::shoulderBody(e))
    {
        e = body; // (a body's shoulder joins: its scale)
    }
    if (const entity_t* body = mpavatar::plateBody(e))
    {
        e = body; // (another player's plates: his body's)
    }
    if (e && qvr::view::plateBonePoses(e, nullptr, qvr::view::PlatePass::View))
    {
        return posed.ent ? posed.scale : 0.f; // (the armour's plates on it)
    }
    if (const BodyState* o = e && e != posed.ent ? otherDrawn(e) : nullptr)
    {
        return o->posed.scale; // (another player's body)
    }
    return e && e == posed.ent ? posed.scale : 0.f;
}

} // namespace qvr::avatar

const qvr::bodyaction::Actor* qvr::bodyaction::posingOther()
{
    const auto* posed = avatar::viewBodies().remote;
    return posed ? &posed->actor : nullptr;
}

namespace qvr::avatar
{
void shadowLight(const glm::vec3& light)
{
    auto& posed = activeBody().posed;
    // Out to a light 30 cm from the eyes: the head (10 cm round them) and the head-mounted flashlight (9 cm out).
    posed.shadowHead = vr_shadow_head.value != 0.f && glm::distance(light, posed.eyes) > 0.3f * posed.m2w;
}

float legsMetreUnits()
{
    auto& posedSkeleton = activeBody().skeleton;
    return posedSkeleton.m2w;
}

float personStep(float speed)
{
    constexpr float base     = 0.55f; // metres
    constexpr float perSpeed = 0.19f; // metres per metre a second
    return CLAMP(0.6f, base + perSpeed * speed, 2.2f);
}
} // namespace qvr::avatar

// The shadow maps' (r_alias.c, R_DrawAliasModelsDepth): the body with its head (shadowLight).
extern "C" int VR_AliasShadowBonePosesSerial(const entity_t* e, const float** matrices, unsigned int* serial)
{
    using namespace qvr::avatar;
    *serial = 0;
    if (const int plates = qvr::view::plateBonePoses(e, matrices, qvr::view::PlatePass::Shadow))
    {
        return plates; // the player's armour plates (vr_view_body.cpp)
    }
    const int   count = VR_AliasBonePosesSerial(e, matrices, serial);
    const auto& posed = activeBody().posed;
    if (count && e && e == posed.ent && posed.shadowHead)
    {
        *serial = 0;
        if (matrices)
        {
            *matrices = posed.shadowSkin.data();
        }
    }
    return count;
}

extern "C" int VR_AliasShadowBonePoses(const entity_t* e, const float** matrices)
{
    unsigned int serial = 0;
    return VR_AliasShadowBonePosesSerial(e, matrices, &serial);
}

// R_PaintAliasWounds: your body's wounds painted on it as it is seen from outside (the mirror, other views): with its head.
extern "C" int VR_AliasWoundBonePoses(const entity_t* e, const float** matrices)
{
    using namespace qvr::avatar;
    const int   count = VR_AliasBonePoses(e, matrices);
    const auto& posed = activeBody().posed;
    if (count == JointCount && matrices && e && e == posed.ent)
    {
        *matrices = posed.shadowSkin.data();
    }
    return count;
}

// questopt5-10: one count for every pose serial (a ragdoll's, a body's on the authored rig, an armour's: a skinned
// model can be drawn by more than one of them; never 0)
namespace
{
unsigned int aliasPoseSerials = 0; // seat-shared: a serial is never given twice, in any seat
}

extern "C" unsigned int VR_NewPoseSerial(void)
{
    aliasPoseSerials = aliasPoseSerials + 1 != 0 ? aliasPoseSerials + 1 : 1;
    return aliasPoseSerials;
}

extern "C" int VR_AliasBonePoses(const entity_t* e, const float** matrices)
{
    unsigned int serial = 0;
    return VR_AliasBonePosesSerial(e, matrices, &serial);
}

extern "C" int VR_AliasBonePosesSerial(const entity_t* e, const float** matrices, unsigned int* serial)
{
    using namespace qvr::avatar;
    *serial = 0; // (only the armour's and the ragdolls' have one)
    if (const int armour = qvr::agarmor::bonePoses(e, matrices, serial))
    {
        return armour; // an armed humanoid's armour: its body's bones as drawn (vr_agarmor.cpp)
    }
    if (const int joins = qvr::view::shoulderBonePoses(e, matrices))
    {
        return joins; // a body's shoulder joins: its bones as drawn (vr_view_body.cpp, vr_shoulderjoin.cpp)
    }
    if (const int plates = qvr::view::plateBonePoses(e, matrices, qvr::view::PlatePass::View))
    {
        return plates; // the player's armour plates: the body's bones (vr_view_body.cpp)
    }
    if (const int hand = qvr::view::handBonePoses(e, matrices))
    {
        return hand; // the jointed hands (vr_handrig.cpp)
    }
    if (const int remote = qvr::mpavatar::bonePoses(e, matrices))
    {
        return remote; // another player's jointed hand, posed as his client drew it (vr_mpavatar.cpp)
    }
    if (const int demo = qvr::caldemo::bonePoses(e, matrices))
    {
        return demo; // the calibration figure's jointed hand (vr_caldemo.cpp)
    }
    if (const int ragdollBones = qvr::ragdoll::bonePoses(e, matrices, serial))
    {
        return ragdollBones; // a ragdoll (vr_ragdoll.cpp)
    }
    if (const int rig2Bones = qvr::rig2::bonePoses(e, matrices, serial))
    {
        return rig2Bones; // the Rig Studio's subject on the authored rig (vr_rig2.cpp)
    }
    const auto& posed = activeBody().posed;
    if (const entity_t* source = qvr::view::cloneSource(e))
    {
        // The body's mirror image (vr_bodyclone.cpp): its source's bones, the body's with its head (it is seen from
        // outside).
        if (const int plates = qvr::view::plateBonePoses(source, matrices, qvr::view::PlatePass::Clone))
        {
            return plates;
        }
        const int count = VR_AliasBonePoses(source, matrices);
        if (count && matrices && source == posed.ent)
        {
            *matrices = posed.shadowSkin.data();
        }
        return count;
    }
    if (const BodyState* other = e && e != posed.ent ? otherDrawn(e) : nullptr)
    {
        if (matrices)
        {
            *matrices = other->posed.shadowSkin.data(); // another player's body: seen from outside, with its head
        }
        return JointCount;
    }
    if (!e || e != posed.ent)
    {
        return 0;
    }
    if (matrices)
    {
        // Seen through a teleporter (the loop's gates show you your own back), the body has its head: the eyes' views
        // collapse it (solveTorso), so as not to see its inside. Not when the view through the gate is drawn from
        // within a head's length of the eyes (an eye half through a gate looking back through the gate it is in). So
        // too any other view from outside the head (vr_mock_camera's spectator view, a third-person camera).
        const bool localFp = qvr::flatplay::active() && !qvr::flycam::on() && !qvr::flattp::away() && !chase_active.value &&
                             qvr::flatplay::orbit.dist <= 0.f && !VR_PortalDrawing() && qvr::vr_body_debug.value < 2.f &&
                             qvr::vr_body_legs_cam.value <= 0.f && !qvr::avatar::toolCameraNow();
        const bool away = !localFp && glm::distance(qvr::geom::vec(r_refdef.vieworg), posed.eyes) > 0.3f * posed.m2w;
        const bool head = away && (VR_PortalDrawing() ? qvr::vr_teleporter_self_head.value != 0.f : true);
        *matrices       = head ? posed.shadowSkin.data() : posed.skin.data();
    }
    return JointCount;
}
