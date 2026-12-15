// vr_avatar_motion.cpp -- bodylean (his words 2026-12-06: "make the player body realistically tilt a bit when strafing or
//    moving in a curved motion, without affecting the camera much ... at the moment our player animations look quite
//    stiff and somewhat robotic"): the body's secondary motion while it moves, from its own movement alone (the velocity
//    the body is posed with: yours, or another player's from his entity's messages: no new network data).
//
//    The lean: towards the way it moves with the speed (vr_body_motion_lean: forward running, to the side strafing), into
//    speeding up and back on braking (vr_body_motion_accel: the acceleration read off a low-passed velocity's lag), into
//    a curve towards the turn's centre (vr_body_motion_curve: the speed times the way's turn rate, the lean that balances
//    it), each held softly to its most (a tanh) and the whole to vr_body_motion_most, then sprung (critically damped,
//    vr_body_motion_spring). Kept in the world, so turning on the spot never swings it. The trunk leans about the neck's
//    top (solveTorso, leanTrunk): the head stays at the eyes and the hands on the controllers (the arms solve after), the
//    hips go out and, walking, the feet with them (leanFeet). In the air, climbing, swimming, lying, sliding, seated, on
//    a rope, mantling or sighted it fades out.
//
//    The hips' stride (with the walk's gait): a shift over the standing foot (vr_body_motion_hip_sway), a rise and fall
//    (vr_body_motion_bob, lowest as a foot lands) and a roll, the swinging leg's side dropping (vr_body_motion_hip_roll);
//    the walk's trunk turn (gaitTrunk: the hips against the chest) on every body; the legs a little longer than straight
//    as they walk so the knees bend through the stride (walkKnee, vr_body_motion_knee) and a stride's ends kept in reach
//    on the floor (solveLeg). vr_body_motion 0: none of it (the bodies as before).

#include "q_types.h"
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "vr_climb.hpp"
#include "vr_flattp.hpp"
#include "vr_geom.hpp"
#include "client.h"
#include "cvars/vr_cvars_body.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "tunables/vr_tunables_body.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Tanh.hpp"

namespace qvr::avatar::detail
{


namespace
{

constexpr float smoothTime    = 0.15f; // seconds: the speed's low-pass (speeding up and braking: its lag over this)
constexpr float accelFull     = 15.f;  // metres a second squared of speeding up or braking that lean most of the way
constexpr float turnTime      = 0.08f; // seconds: the way's turn rate smoothed
constexpr float turnMost      = 6.f;   // radians a second: the way's turn rate held to this
constexpr float gravity       = 9.81f; // metres a second squared: the lean that balances a curve's acceleration
constexpr float runUnits      = 320.f; // Quake's running speed, units a second
constexpr float teleportSpeed = 30.f;  // metres a second off the smoothed speed in a frame: a teleport, start afresh
constexpr float brakeShare    = 0.5f;  // braking leans back this share of vr_body_motion_accel's most
constexpr float wayKnownFrom  = 0.3f;  // metres a second: below it the way of travel is not trusted (no curve, no way)
constexpr float wayKnownAt    = 1.0f;  // ... and fully from here
constexpr float springStep    = 0.3f;  // the spring's step at most this share of its time (substeps)

// `x` held softly to `most` (both radians): as it is while small, never past `most`.
[[nodiscard]] float soft(float x, float most)
{
    return most > 1e-5f ? most * za::tanh(x / most) : 0.f;
}

} // namespace

bool motionOn()
{
    return vr_body_motion.value != 0.f;
}

void updateLean(const Body& b, float dt)
{
    auto&     motionState = qvr::avatar::detail::activeMotion();
    auto&     bodyLean    = motionState.bodyLean;
    auto&     gait        = motionState.gait;
    BodyLean& L           = bodyLean;
    if (!motionOn())
    {
        L = BodyLean{};
        return;
    }
    if (dt <= 0.f || b.m2w <= 0.f)
    {
        return;
    }
    const glm::vec3 moving = velocity();
    const glm::vec3 v      = glm::vec3{moving.x, moving.y, 0.f} / b.m2w; // metres a second, of the body
    const float     speed  = glm::length(v);
    if (!L.primed || za::abs(speed - L.smoothSpeed) > teleportSpeed)
    {
        L.smoothSpeed = speed;
        L.turnRate    = 0.f;
        L.primed      = true;
    }
    // Speeding up or braking: the speed's change, read off its low-pass's lag.
    L.smoothSpeed += (speed - L.smoothSpeed) * (1.f - za::exp(-dt / smoothTime));
    const float accel = (speed - L.smoothSpeed) / smoothTime;
    // The way of travel (the last one known once nearly still) and how fast it turns.
    const float     sure = geom::smoothstep(wayKnownFrom, wayKnownAt, speed);
    const glm::vec3 dir  = speed > wayKnownFrom ? v / speed : L.lastDir;
    // (only from one known way to the next: setting off in a new way is no turn; a sudden swing, a wall's, held to a
    // runner's sharpest turn)
    const float turn = L.wayKnown && speed > wayKnownFrom
                           ? za::clamp(za::atan2(L.lastDir.x * dir.y - L.lastDir.y * dir.x, glm::dot(L.lastDir, dir)) / dt,
                                       -turnMost,
                                       turnMost)
                           : 0.f;
    L.turnRate += (turn * sure - L.turnRate) * (1.f - za::exp(-dt / turnTime));
    L.lastDir  = dir;
    L.wayKnown = speed > wayKnownFrom;

    glm::vec3 target{0.f}; // (world, horizontal)
    // (mantling: the climb's own pose; another player's mantle is not known here: his velocity is mostly up then)
    const bool posable = onGround() && !(!posingOther() && climb::mantling());
    if (posable)
    {
        const float run = za::min(1.f, speed * b.m2w / runUnits);
        // With the speed, the way it moves.
        target += dir * (glm::radians(za::clamp(vr_body_motion_lean.value, 0.f, 20.f)) * run * sure);
        // Into speeding up, back braking (half as far).
        const float most = glm::radians(za::clamp(vr_body_motion_accel.value, 0.f, 25.f)) * (accel < 0.f ? brakeShare : 1.f);
        target += dir * (most * za::tanh(accel / accelFull));
        // Into a curve: the speed times the way's turn, towards the turn's centre (+ turning left).
        const glm::vec3 left{-dir.y, dir.x, 0.f};
        target += left *
                  (soft(speed * L.turnRate / gravity, glm::radians(za::clamp(vr_body_motion_curve.value, 0.f, 30.f))) * sure);
        const float all = glm::radians(za::clamp(vr_body_motion_most.value, 0.f, 35.f));
        if (const float len = glm::length(target); len > all)
        {
            target *= all / len;
        }
        target *= 1.f - gait.air;
    }

    // The spring, critically damped (in steps short against its time), in the body's own axes (forward, left): a
    // curve's lean turns with the body as it runs round, not dragged behind it.
    const glm::vec3 want{glm::dot(target, b.fwd), glm::dot(target, b.left), 0.f};
    const float     k     = za::clamp(vr_body_motion_spring.value, 1.f, 40.f);
    const int       steps = za::max(1, static_cast<int>(za::ceil(dt * k / springStep)));
    const float     h     = dt / static_cast<float>(steps);
    for (int i = 0; i < steps; i++)
    {
        L.tiltRate += (k * k * (want - L.tilt) - 2.f * k * L.tiltRate) * h;
        L.tilt += L.tiltRate * h;
    }
    L.tilt.z     = 0.f;
    L.tiltRate.z = 0.f;
}

float lookDownSway()
{
    // flatfeel (his note 2026-12-07: "While moving forward and looking straight down, the torso seems to wobble a bit too
    // much to the sides"): looking down, the pelvis is ~18 units under the eye, so its sideways stride (the hips' shift
    // over the standing foot and gaitTrunk's sway about the neck, 2.7 units peak to peak at a run) swept ~10 degrees of
    // the view. His own flat-screen body seen from his own eyes keeps vr_body_motion_look_down of it straight down (sin^2
    // of the pitch: level all of it); seen from outside (third person, a chase view, other players), all of it.
    if (posingOther() || !localFlat() || chase_active.value || flattp::away())
    {
        return 1.f;
    }
    const float s = za::sin(glm::radians(za::clamp(cl.viewangles[PITCH], 0.f, 90.f)));
    return 1.f - (1.f - za::clamp(vr_body_motion_look_down.value, 0.f, 1.f)) * s * s;
}

float headsetMotion(bool flatBody)
{
    const auto* subject = qvr::avatar::detail::activeSubject();
    return flatBody ? 1.f : za::clamp(posingOther() ? subject->motionVr : vr_body_motion_vr.value, 0.f, 1.f);
}

float holsterFollow()
{
    return posingOther() || localFlat() ? 1.f : za::clamp(vr_body_holster_sway.value, 0.f, 1.f);
}

void leanTrunk(Body& b, const glm::vec3& top, float share, float motion)
{
    auto& motionState = qvr::avatar::detail::activeMotion();
    auto& bodyLean    = motionState.bodyLean;
    auto& gait        = motionState.gait;
    b.leanTilt        = glm::vec3{0.f};
    b.motionShare     = 0.f;
    if (share < 1e-3f)
    {
        return;
    }
    if (!motionOn())
    {
        // (gemrev4) The hips' sink for the planted leg's reach (Gait::drop, vr_body_gait_drop) is the walk's, not the
        // motion's: with the motion off too (else the run's planted foot hangs short of the floor at its stance's ends).
        if (gait.amount * share > 1e-3f)
        {
            const glm::vec3 sink = -UP * (gait.drop * share * b.m2w);
            b.bones[Pelvis].pos += sink;
            b.bones[Spine].pos += 0.5f * sink;
        }
        return;
    }
    b.motionShare = share;

    Bone& p  = b.bones[Pelvis];
    Bone& sp = b.bones[Spine];
    Bone& c  = b.bones[Chest];

    // The hips' stride: over the standing foot (the left on the ground for the phase's first half: vr_avatar_legs.cpp
    // gaitOffset), lowest as a foot lands (down from where it stands, never up: the straight leg's reach), the swinging
    // leg's side dropping; half of the shift in the spine.
    const float k = share * gait.amount;
    if (k > 1e-3f)
    {
        const float s1 = za::sin(trunkPhase()); // (legs2: over the standing foot at its mid-stance)
        // (legs, vr_body_gait: running, lowest with the planted foot under the body, half its stance on, not as it
        // lands; and the hips sunk for the planted leg's reach, Gait::drop)
        const float c2 = za::cos(2.f * (gait.phase - glm::pi<float>() * gait.duty * gait.runShare * gait.legsBlend));
        const glm::vec3 shift = (b.left * (za::clamp(vr_body_motion_hip_sway.value, 0.f, 0.1f) * s1 * lookDownSway()) -
                                 UP * (za::clamp(vr_body_motion_bob.value, 0.f, 0.08f) * (0.5f + 0.5f * c2))) *
                                    (k * motion * b.m2w) -
                                UP * (gait.drop * share * b.m2w);
        const float     roll  = glm::radians(za::clamp(vr_body_motion_hip_roll.value, 0.f, 15.f)) * s1 * k * motion;
        p.pos += shift;
        p.rot = glm::mat3_cast(glm::angleAxis(roll, b.fwd)) * p.rot;
        sp.pos += 0.5f * shift;
    }

    // The lean, about the neck's top.
    const glm::vec3 tilt  = (b.fwd * bodyLean.tilt.x + b.left * bodyLean.tilt.y) * (share * motion); // (to the world's)
    const float     angle = glm::length(tilt);
    if (angle > 1e-5f)
    {
        const glm::vec3 axis = glm::normalize(glm::cross(UP, tilt / angle));
        const glm::mat3 turn = glm::mat3_cast(glm::angleAxis(angle, axis));
        for (Bone* bone : {&p, &sp, &c})
        {
            bone->pos = top + turn * (bone->pos - top);
            bone->rot = turn * bone->rot;
        }
        b.leanTilt = tilt;
    }
}

glm::vec3 leanFeet(const Body& b)
{
    auto&       gait  = qvr::avatar::detail::activeMotion().gait;
    const float angle = glm::length(b.leanTilt);
    if (angle < 1e-5f)
    {
        return glm::vec3{0.f};
    }
    // (the feet as far out as the leant line from the neck's top reaches the floor; walking: standing, they stay put)
    const float h = za::max(0.f, b.bones[Head].pos.z - b.footFloorZ);
    return -(b.leanTilt / angle) * (h * za::sin(angle) * gait.amount);
}

float walkKnee()
{
    auto& gait = qvr::avatar::detail::activeMotion().gait;
    return motionOn() ? za::clamp(vr_body_motion_knee.value, 0.f, 0.12f) * gait.amount * (0.5f + 0.5f * gait.run) : 0.f;
}

} // namespace qvr::avatar::detail
