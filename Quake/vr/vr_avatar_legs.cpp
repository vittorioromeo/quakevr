// vr_avatar_legs.cpp -- the body's legs (see vr_avatar.hpp): their clock, walking, wading and swimming, standing
//    steps, and the legs' IK. Moved out of vr_avatar.cpp; what they share is vr_avatar_internal.hpp.

#include "vr_flatmove.hpp"
#include "vr_flatplay.hpp"
#include "q_types.h"
#include "vr_trace_client.hpp"
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "bspfile.h"
#include "client.h"
#include "host.h"
#include "gl_model.h"
#include "vr_hands.hpp"
#include "vr_bodytrack.hpp"
#include "vr_flatkick.hpp"
#include "vr_flatlegsweep.hpp"
#include "vr_walljump.hpp"
#include "vr_climb.hpp"
#include "vr_slide.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_body.hpp"

#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Copysign.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Log.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tan.hpp"


#include "vr_geom.hpp"
#include "vr_api_host.h"

namespace qvr::avatar
{

using namespace detail;

namespace detail
{

[[nodiscard]] float legsDeltaTime()
{
    double&      lastTime = qvr::avatar::detail::activeMotion().legsPosedAt;
    const double now      = vr_gametime;
    const float  dt       = lastTime >= 0.0 ? static_cast<float>(CLAMP(0.0, now - lastTime, 0.1)) : 0.f;
    lastTime              = now;
    return dt;
}

} // namespace detail

namespace
{

// Walking: a gait cycle driven by the player's own movement (the stick, not the room). The feet
// take turns: one on the ground going back under the body, the other swinging forward, lifted,
// along the direction of travel. The cadence: vr_body_step_rate steps a second at a full run,
// fewer below it as a person's cadence falls with the speed (vr_body_step_run: 1 a person's, 0
// nearly even); never more than the speed over the stride (the planted foot would run ahead of the
// ground). Quake moves far faster than anyone walks, and legs spinning to keep up with a stride as
// short as the legs' look silly, so the planted foot slides at speed: less with a longer stride
// (vr_body_stride). Strides lengthen and the feet lift higher with speed, less so sideways and
// backwards; the feet walk vr_body_step_width further apart than the hips; the whole of it eases in
// and out as the player starts and stops, and the feet tuck up in the air. The legs' IK does the
// knees.

} // namespace

namespace detail
{


} // namespace detail

namespace
{

// Each foot's touchdowns so far (side 0 the left): the walk's (its swing ending) and the standing steps'
// (Skeleton::steps, the bloody footprints' steps).
} // namespace

namespace detail
{


} // namespace detail

namespace
{

// Full running speed (Quake's 320 units per second), in metres per second of the body at
// vr_world_scale 1.
constexpr float RUN_UNITS = 320.f;
constexpr float RUN_SPEED = RUN_UNITS / UNITS;

// A person's cadence falling with the speed is only followed down to this share of the even rate: very slowly, a step
// every second or so looks stuck.
constexpr float SLOWEST_STEPS = 0.45f;

// In water (found at the body on the client: what the player sees). Wading, on the bottom in water
// above the knees, the walk gets heavier (vr_body_wade): shorter strides, the knees lifted higher
// through the water, a slower cadence. Swimming, off the bottom in water above the waist or under
// it, the legs float: they trail behind where the stick moves the player and flutter kick, the legs
// in turn, wider (vr_body_swim_kick) and faster (vr_body_swim_kick_rate) the further the stick
// pushes, so that the stick seems to work the legs while the hands swim. With the stick left alone
// they tread water: slow small kicks, the knees bent. Each eases in and out.

} // namespace

namespace detail
{


} // namespace detail

namespace
{

// How high the liquid stands above the body's floor, in metres of the body: sampled up the pelvis's
// column from the floor to a little above `top` (solid below the water is the bottom, the floor
// being where the head's height puts it).
[[nodiscard]] float waterSurface(const Body& b, float top)
{
    if (!cl.worldmodel)
    {
        return 0.f;
    }

    constexpr float  STEP    = 0.1f;
    const glm::vec3& p       = b.bones[Pelvis].pos;
    float            surface = 0.f;
    bool             wet     = false;
    qmodel_t* const  world   = cl.worldmodel;
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
    for (float h = 0.05f; h < top + 0.3f; h += STEP)
    {
        vec3_t    v{p.x, p.y, b.floorZ + h * b.m2w};
        const int c = Mod_PointInLeaf(v, world)->contents;
        if (worldtrace::compiledLiquid(world, glm::vec3{v[0], v[1], v[2]}))
        {
            wet     = true;
            surface = h + STEP * 0.5f;
        }
        else if (wet && c != CONTENTS_SOLID)
        {
            break;
        }
    }
    return surface;
}

} // namespace

namespace detail
{

void updateWater(const Body& b, const hands::State& s, float dt)
{
    auto&       water    = qvr::avatar::detail::activeMotion().water;
    const float head     = (s.head.z - b.floorZ) / b.m2w;
    const float surface  = waterSurface(b, head);
    const bool  under    = surface >= head;
    const bool  ground   = onGround();
    const bool  swimming = under || (!ground && surface > 0.85f);
    const float deep     = CLAMP(0.f, (surface - 0.3f) / 0.45f, 1.f);
    const float wading   = ground && !swimming ? deep * deep * (3.f - 2.f * deep) : 0.f;

    // The stick as the server steers it (the head's angles, VR_MoveAngles), swimming up and down
    // too; full at the walking speed. Another player's: the way he moves (his stick is his client's).
    glm::vec3 f, r, u;
    hands::angleVectors(s.headAngles, f, r, u);
    const glm::vec3 wish = posingOther() ? velocity() : f * cl.cmd.forwardmove + r * cl.cmd.sidemove + UP * cl.cmd.upmove;
    const float len   = glm::length(wish);
    const float stick = za::min(1.f, len / za::max(1.f, cl_forwardspeed.value));

    const float ease = 1.f - za::exp(-4.f * dt);
    water.swim += ((swimming ? 1.f : 0.f) - water.swim) * ease;
    water.wade += (wading - water.wade) * ease;
    water.stick += (stick - water.stick) * (1.f - za::exp(-6.f * dt));
    water.dir += ((len > 1.f ? wish / len * stick : glm::vec3{0.f}) - water.dir) * (1.f - za::exp(-5.f * dt));

    // Treading water, about a kick in 1.4 seconds; at full stick, vr_body_swim_kick_rate more a second.
    const float rate = 0.7f + CLAMP(0.f, vr_body_swim_kick_rate.value, 5.f) * water.stick;
    water.phase      = za::fmod(water.phase + rate * dt * glm::two_pi<float>(), glm::two_pi<float>());
}

} // namespace detail

namespace
{

// The offset of a foot (side 0 left, 1 right) from where it stands, in world units. In the first
// half of its cycle the foot is on the ground, going back from half a stride ahead to half a
// stride behind at an even pace; in the second it swings forward again, lifted.
[[nodiscard]] glm::vec3 gaitOffset(const Body& b, int side)
{
    auto&       gait  = qvr::avatar::detail::activeMotion().gait;
    const float u     = za::fmod(gait.phase / glm::two_pi<float>() + (side == 0 ? 0.f : 0.5f), 1.f);
    float       along = 0.5f - 2.f * u;
    float       lift  = 0.f;
    if (u >= 0.5f)
    {
        const float s = (u - 0.5f) * 2.f;
        along         = -0.5f + s * s * (3.f - 2.f * s);
        lift          = za::sin(glm::pi<float>() * s);
    }
    const float apart = (side == 0 ? 1.f : -1.f) * CLAMP(-0.08f, vr_body_step_width.value, 0.25f) * gait.amount;
    return (gait.dir * (along * gait.stride * gait.amount) + b.left * apart +
            UP * (lift * gait.lift * gait.amount + 0.18f * gait.air)) *
           b.m2w;
}

// The walk and run cycle (legs, his words 2026-12-07: "the feet appear more to be "skating" than walking ... use more
// realistic movement of the knee, feet, and leg limbs"; vr_body_gait 1; archive/ROUND26.md "legs"). A foot's cycle is
// its stance, planted where it landed in the world (locked: it never slides however fast the body goes), then its
// swing, an arc from where it lifted off to half the stance's ground ahead of where it stands under the body. The
// stance's share of the cycle (the duty) is a person's: 0.6 walking, about a third jogging, less sprinting; walk and
// run blend by the speed. The cadence is a person's at the speed (the bloody footprints' steps), more where the ground
// a planted foot passes under the body (the speed over the time it stands) would be more than the leg reaches
// (vr_body_gait_reach): a shorter stance down to a sprint's first, then quicker steps. The foot rolls heel to toe
// through the stance (landing on the heel walking, the midfoot running; pushing off the ball), the ankle moving about
// the heel or the ball so the sole stays put. Running, the heel kicks up behind early in the swing and the hips sink a
// little so the planted leg reaches the stance's ends bent. Stopping, the swinging foot finishes its step; then the
// standing feet (updateStance) carry on from where they are.
[[nodiscard]] bool newGait()
{
    return vr_body_gait.value != 0.f;
}

using geom::smooth01;

// Suppress the very first step of a slide too. The viewer already has this
// player's authoritative slide bit or the local seat's predicted state.
[[nodiscard]] bool slidingNow()
{
    const auto& pitch = activeMotion().bodyPitch;
    if (pitch.sliding > 0.5f)
        return true;
    if (const auto* subject = activeSubject())
        return subject->sliding;
    return flatplay::active() ? flatmove::slidePose() : slide::headsetPose();
}

// The leg from the hip to the ankle, metres of the body.
[[nodiscard]] float legMetres(const Body& b)
{
    return (boneLength(ThighL, CalfL) + boneLength(CalfL, FootL)) * b.legM2w / za::max(b.m2w, 1e-3f);
}

// (gaitfix) A step back's stance reaches this share of the leg at most (gaitCycle; crouched 0.45).
constexpr float backReach = 0.96f;

// The duty, cadence and stance's ground at `speed` (metres a second of the body) going `sideways` / `backwards` (0..1),
// wading `wade`; the hips' sink; starts the cycle from where the feet stand. The phase after `dt`.
// (legs3, his note 2026-12-07: "the default settings were causing footsteps to be way more frequent ... it looks like
// the player is skipping rather than naturally running") Steps a second at `speed` (metres a second of the body): a
// person's, walking 1.75 at 1 m/s to 2 at 2 (Grieve and Gear 1966; Dean 1965), running from 2.6 at a jog, slowly more
// with the speed (Cavanagh and Kram 1989: runners lengthen the step far more than they quicken it; Weyand 2000: about
// 3.2 at 9 m/s), so that Quake's walk (6.5) takes about 2.9 a second and its run (10.8) 3.2 -- the 5 the footprints'
// step length gave was a sprinter's. (vr_body_gait_cadence scales it; the reach can ask for more below.)
[[nodiscard]] float gaitCadence(float speed, float runShare)
{
    const float walking = 1.5f + 0.25f * za::clamp(speed, 0.f, 2.f);
    const float running = 2.6f + 0.075f * za::clamp(speed - 2.5f, 0.f, 12.f);
    return glm::mix(walking, running, runShare);
}

// (legs3) The legs' frame on a diagonal: turned towards the way, a share of the way's angle off the body's forward or
// back (vr_body_gait_hip_turn at most, about 45 degrees off), back to square going straight sideways (side steps) or
// straight along. Degrees, to the left.
[[nodiscard]] float hipTurnFor(const Body& b, const glm::vec3& dir)
{
    const float theta = glm::degrees(za::atan2(glm::dot(dir, b.left), glm::dot(dir, b.fwd)));
    const float off   = theta > 90.f ? theta - 180.f : theta < -90.f ? theta + 180.f : theta; // (off the nearer)
    const float most  = za::clamp(vr_body_gait_hip_turn.value, 0.f, 45.f);
    return za::clamp(0.6f * off, -most, most) * (1.f - smooth01((za::abs(off) - 45.f) / 40.f));
}

[[nodiscard]] float gaitCycle(const Body& b, float speed, float wade, float dt)
{
    auto&       motionState = qvr::avatar::detail::activeMotion();
    auto&       bodyLean    = motionState.bodyLean;
    auto&       gait        = motionState.gait;
    const float leg         = legMetres(b);
    const float from        = za::clamp(vr_body_gait_run_speed.value, 0.5f, 6.f);
    const bool  starting    = gait.legs <= 0.f;
    const float ease        = starting ? 1.f : 1.f - za::exp(-6.f * dt);
    // (legs3) The way in the legs' frame: turned towards a diagonal, the rest of it sideways or back (quickly: a run
    // turned into a strafe reaches across as a strafe within a few steps). (gaitfix: always smoothed, never 1-frame snap)
    const float turnEase = 1.f - za::exp(-14.f * dt);
    gait.hipTurn += (hipTurnFor(b, gait.dir) - gait.hipTurn) * turnEase;
    {
        const float rel = za::atan2(glm::dot(gait.dir, b.left), glm::dot(gait.dir, b.fwd)) - glm::radians(gait.hipTurn);
        gait.sideways += (za::abs(za::sin(rel)) - gait.sideways) * turnEase;
        gait.backwards += (za::max(0.f, -za::cos(rel)) - gait.backwards) * turnEase;
    }
    const float sideways  = gait.sideways;
    const float backwards = gait.backwards;
    const float crouch    = b.crouchPose;
    // (legs3) Up or down a slope (a ramp, stairs) the stance reaches less: the leg ahead meets the floor higher, behind
    // lower; at his 1.6 a ramp's planted foot was drawn in along the floor, sliding a third of the ground.
    {
        const glm::vec3 v   = velocity();
        const float     raw = za::clamp(v.z / za::max(glm::length(glm::vec2{v.x, v.y}), 1.f), -1.f, 1.f);
        gait.slope += (za::abs(raw) - gait.slope) * ease;
        gait.slopeSigned += (raw - gait.slopeSigned) * ease;
    }
    gait.runShare = smooth01((speed - from * 0.7f) / (from * 0.6f)) * (1.f - crouch);
    // Running, the stance shortens further with the speed (a sprint's is about two thirds of a jog's).
    const float dutyRun = za::clamp(vr_body_gait_duty_run.value, 0.15f, 0.5f) *
                          za::clamp(1.f - 0.04f * (speed - from * 1.3f), 0.65f, 1.f);
    float       duty    = glm::mix(za::clamp(vr_body_gait_duty_walk.value, 0.5f, 0.8f), dutyRun, gait.runShare);
    duty                = za::min(0.8f, duty + 0.1f * wade);
    // (legs3) Sideways and backwards a person reaches less (physical leg-length fractions, independent of forward
    // vr_body_gait_reach): across the legs 0.48 * leg (a side step's spread), backwards 0.96 * leg (crouched 0.45);
    // crouched much less (a crouch walk's short steps: forward 0.46 * leg, sideways/backwards 0.4 * their standing
    // cap). (avatarikfix) Moderate slope reach penalty (0.35 vs 1.5) so ramps/stairs keep natural stride instead of
    // rapid robotic steps; decouple cadence from extreme reach division so strafing and crouched movement stay in
    // natural human cadence bounds (visual + footSteps[] audio).
    const float fwdReach  = glm::mix(za::clamp(vr_body_gait_reach.value, 0.4f, 2.f), 0.46f, crouch) * leg;
    const float sideReach = 0.48f * (1.f - 0.6f * crouch) * leg / za::max(sideways, 0.01f);
    const float backCap  = glm::mix(backReach, 0.45f, crouch) * (1.f - 0.6f * crouch) * leg / za::max(backwards, 0.01f);
    const float reach    = za::min(fwdReach, za::min(sideReach, backCap)) /
                           (1.f + 0.9f * gait.slope + 1.0f * za::abs(bodyLean.tilt.y));
    const float cadScale = za::clamp(vr_body_gait_cadence.value, 0.4f, 2.f);
    float       cadence  = gaitCadence(speed, gait.runShare) * cadScale * za::max(0.5f, 1.f - 0.3f * wade);
    cadence *= glm::mix(1.f, 0.88f, sideways) * glm::mix(1.f, 0.72f, crouch);
    // Natural human cadence caps (steps/s): forward/diagonal ~3.3 running, backwards ~3.0, strafing ~2.7,
    // crouched ~2.3 across all directions (deliberate, grounded crouched steps).
    const float standCap   = glm::mix(glm::mix(3.3f, 3.0f, backwards), 2.7f, sideways);
    const float crouchCap  = 2.3f;
    const float cadenceCap = glm::mix(standCap, crouchCap, crouch) * cadScale;
    // (never slower than a slow walk's: a foot hanging in the air through a slowing down looks stuck)
    cadence = za::clamp(cadence, 1.2f, cadenceCap);
    // On steep slopes/stairs, shorten stance slightly so the trailing foot lifts off before running out of vertical
    // reach on the lower step, without cranking cadence to robotic speeds.
    duty *= 1.f - 0.25f * gait.slope;
    if (2.f * speed * duty / cadence > reach)
    {
        // First shorten stance duty to keep the planted foot in reach (forward/back/slopes down to 0.10 so normal
        // running and ramps stay 100% world-locked with zero slide); at Quake's superhuman strafe/crouch speeds,
        // keep a natural grounded duty and let smooth excess-speed ground-follow handle the surplus speed.
        const float fwdMin  = glm::mix(0.13f, 0.10f, za::max(gait.slope, backwards));
        const float dutyMin = glm::mix(glm::mix(fwdMin, 0.14f, sideways), 0.16f, crouch);
        duty                = za::min(duty, za::max(dutyMin, cadence * reach / (2.f * speed)));
        cadence             = za::min(cadenceCap, za::max(cadence, 2.f * speed * duty / reach));
    }
    const float dutyEase = starting ? 1.f : 1.f - za::exp(-(duty < gait.duty ? 14.f : 6.f) * dt);
    gait.duty += (duty - gait.duty) * dutyEase;
    gait.rate    = 0.5f * cadence;
    gait.contact = za::min(2.f * speed * gait.duty / cadence, reach);
    gait.stepLen = speed / cadence;
    // The planted leg reaches half the stance's ground before and after the hips: as far as the legs reach (a little
    // longer than straight walking: walkKnee), the hips sink for the rest, up to vr_body_gait_drop of the leg.
    // (avatarikfix) On stairs/ramps (gait.slope), keep a modest hip-sink so knees stay naturally bent climbing and
    // descending instead of locking straight at 0 deg.
    const float half      = 0.5f * gait.contact / za::max(leg, 0.1f) + 0.08f + 0.5f * glm::length(bodyLean.tilt);
    const float most      = 1.f + walkKnee();
    const float slopeSink = 0.06f * gait.slope;
    const float sink      = za::clamp(1.f - za::sqrt(za::max(0.f, most * most - half * half)) + slopeSink,
                                      0.f,
                                      za::clamp(vr_body_gait_drop.value, 0.f, 0.2f));
    gait.drop += (sink * leg - gait.drop) * (1.f - za::exp(-6.f * dt));

    float phase = gait.phase;
    if (starting)
    {
        if (!gait.feet[0].seen || !gait.feet[1].seen)
        {
            return phase; // (not drawn yet: next frame)
        }
        // The foot further behind along the way is late in its stance (it lifts off first), the other half a cycle on.
        const bool  leftBehind = glm::dot(gait.feet[0].drawn - gait.feet[1].drawn, gait.dir) < 0.f;
        const float late       = 0.85f * gait.duty;
        phase                  = glm::two_pi<float>() * za::fmod(leftBehind ? late : late + 0.5f, 1.f);
        gait.prevPhase         = phase;
        for (int side = 0; side < 2; side++)
        {
            Gait::Foot& g = gait.feet[side];
            g.fresh       = true;
            g.landZValid  = false;
            g.planted     = za::fmod(phase / glm::two_pi<float>() + (side == 0 ? 0.f : 0.5f), 1.f) < gait.duty;
        }
        gait.legs = 1.f;
    }
    return za::fmod(phase + gait.rate * dt * glm::two_pi<float>(), glm::two_pi<float>());
}

// The old cycle's (vr_body_gait 0) steps a second at `speed` (metres a second of the body), wading `wade`: vr_body_step_rate
// at a full run, whatever the world's or the body's scale. Below it a share of that: even (70% at the slowest) or a
// person's cadence (the footprints' steps) over a person's at a full run, as far as vr_body_step_run says. Never more than
// it takes to cover the ground. (gemrev4: only for the old cycle, no longer worked out every frame for the new one's)
[[nodiscard]] float oldStepRate(const Body& b, float speed, float wade)
{
    auto&       gait    = qvr::avatar::detail::activeMotion().gait;
    const float fullRun = RUN_UNITS / b.m2w;
    const float even    = 0.7f + 0.3f * za::min(1.f, speed / fullRun);
    const float person  = (speed / personStep(speed)) / (fullRun / personStep(fullRun));
    const float share = glm::mix(even, za::max(person, SLOWEST_STEPS * even), CLAMP(0.f, vr_body_step_run.value, 1.f));
    return za::min(speed / gait.stride,
                   CLAMP(0.5f, vr_body_step_rate.value, 10.f) * share * za::max(0.3f, 1.f - 0.3f * wade));
}

// (terrainik) Downward world + brush-model ground trace with walkable normal check and startsolid retry under low ceilings.
struct GroundHit
{
    bool      valid{false};
    float     z{0.f};
    glm::vec3 normal{0.f, 0.f, 1.f};
    int       brush{};
};

[[nodiscard]] GroundHit rayGround(const glm::vec2& xy, float topZ, float botZ, float minNormalZ)
{
    int     brush{};
    trace_t tr = worldtrace::world({xy.x, xy.y, topZ}, {xy.x, xy.y, botZ}, true, false, 0, 0, &brush);
    if (tr.startsolid && topZ > botZ + 52.f)
    {
        tr = worldtrace::world({xy.x, xy.y, botZ + 52.f}, {xy.x, xy.y, botZ}, true, false, 0, 0, &brush);
    }
    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f || tr.plane.normal[2] < minNormalZ)
    {
        return {};
    }
    return GroundHit{true, tr.endpos[2], safeNormalize({tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]}, UP), brush};
}

// bodysink (his flat note vrstart_2026-12-11_13-45-59: "standing ... inside the hut or on top of the bridge, can make
// the player's body sink down and the head float up"): a ray dropped through a crack between two planks (vrstart's
// decks: 1 to 1.5 units apart) and found the abutment or a beam under the deck (18 units under the bridge's): the feet
// went down into the crack and the pelvis with them (terrainDrop's 12 units, the most a foot's drop may take), the knees
// folded, and the flat-screen eye rode it down into the chest; in a headset the head stayed and the neck fell off it. A
// foot is longer than a crack is wide: when the rays crackSpan either side (along x, then along y) both find a floor
// level with each other and higher than the middle ray's, that floor is the ground. A step's edge (one side higher than
// the other) and a hole wider than a foot keep the middle ray's. Only probed when the middle ray finds nothing or less
// than crackDepth under `floorZ` (the floor the box stands on, or the feet's reference): level floors cost no more rays.
constexpr float crackSpan  = 4.f;  // units either side of the ray: half a foot's length (~0.13 m)
constexpr float crackLevel = 3.f;  // the two sides' floors within this of each other (the bridge's arched planks: ~1.2)
constexpr float crackDepth = 1.5f; // the middle ray at least this under them, and under `floorZ`, to look
// (bodysink) A foot's ground less than this under the box's on a level floor drops the pelvis none (updateGait).
constexpr float flatStepIgnore = 2.f;
// (vrbody) A headset body's reach for ground lower than its trunk can ride down to (solveLeg): its leg's stretch (a
// share of its length), and the toes' point down (degrees) once a foot hangs more than the slack (units).
constexpr float headsetLegReach = 0.1f;
constexpr float headsetToeDown  = 40.f;
constexpr float headsetToeSlack = 0.75f;

[[nodiscard]] GroundHit sampleGround(const glm::vec2& xy, float topZ, float botZ, float minNormalZ = 0.40f, float floorZ = -1e9f)
{
    if (!cl.worldmodel)
    {
        return {};
    }
    const GroundHit hit = rayGround(xy, topZ, botZ, minNormalZ);
    if (hit.valid && hit.z >= floorZ - crackDepth)
    {
        return hit;
    }
    GroundHit       bridged{};
    const glm::vec2 axes[2] = {{crackSpan, 0.f}, {0.f, crackSpan}};
    for (const glm::vec2& axis : axes)
    {
        const GroundHit a = rayGround(xy + axis, topZ, botZ, minNormalZ);
        const GroundHit c = rayGround(xy - axis, topZ, botZ, minNormalZ);
        if (!a.valid || !c.valid || za::abs(a.z - c.z) > crackLevel)
        {
            continue;
        }
        const GroundHit& top = a.z >= c.z ? a : c;
        if ((!hit.valid || hit.z < za::min(a.z, c.z) - crackDepth) && (!bridged.valid || top.z > bridged.z))
        {
            bridged = top;
        }
    }
    return bridged.valid ? bridged : hit;
}

[[nodiscard]] GroundHit sampleFootGround(const Body& b, const glm::vec2& xy, float hipZ, float refZ)
{
    auto&           gait = qvr::avatar::detail::activeMotion().gait;
    const GroundHit hit  = sampleGround(xy, za::max(hipZ, refZ + 28.f), refZ - 48.f, 0.40f, refZ);
    if (!hit.valid)
    {
        return {};
    }
    const float maxReach = 0.85f * legMetres(b) * b.m2w;
    if (za::abs((hit.z + gait.vrFloorOff) - refZ) > maxReach)
    {
        return {};
    }
    return GroundHit{true, hit.z + gait.vrFloorOff, hit.normal, hit.brush};
}

} // namespace

namespace detail
{

void updateGait(const Body& b, const glm::vec3& stand, float dt)
{
    auto&       motionState = qvr::avatar::detail::activeMotion();
    auto&       bodyPitch   = motionState.bodyPitch;
    auto&       climbing    = motionState.climbing;
    auto&       footSteps   = motionState.footSteps;
    auto&       gait        = motionState.gait;
    const auto* subject     = qvr::avatar::detail::activeSubject();
    auto&       water       = motionState.water;
    gait.dt                 = dt;
    const glm::vec3 moving  = velocity();
    const glm::vec3 vel{moving.x, moving.y, 0.f};
    const float     velLen   = glm::length(vel);
    const float     rawSpeed = velLen / b.m2w; // metres per second, of the body
    const float     legWorld = (boneLength(ThighL, CalfL) + boneLength(CalfL, FootL)) * b.legM2w;

    // (terrainik) Geometry-driven grounded state: trace downward under body center so steep Quake slopes (where
    // FL_ONGROUND clears) and descending stairs/ramps (where FL_ONGROUND flickers to 0%) stay smoothly grounded, while
    // genuine jump launches (velocity away from the surface normal >= 120 u/s) transition immediately into airborne.
    const GroundHit centerHit  = sampleGround({stand.x, stand.y},
                                              za::max(b.bones[Pelvis].pos.z, b.footFloorZ + 24.f),
                                              b.footFloorZ - 52.f,
                                              0.40f,
                                              b.footFloorZ);
    const bool      physGround = onGround();
    // (vrlegsfix) In VR mode, the calibrated room floor (b.footFloorZ = head.z - headHeight) can sit slightly above
    // the raw BSP plane on flat ground; preserve that calibration offset on level floors while decaying to 0 on slopes
    // so planted feet stay flush with b.footFloorZ on flat ground and flush with the BSP surface on slopes.
    // (bodysink: standing still in a headset cl.onground is 0 -- the box is moved under the head, not walked -- so the
    // offset never applied and the floor's 2 units over the plane read as a drop: the pelvis 3.5 under the box's,
    // the knees bent, on any level floor; the gait's own grounded state from the last frame counts too)
    const bool  flatBody  = posingOther() ? subject->flat : localFlat();
    const float wantVrOff = (!flatBody && (physGround || gait.ikGrounded) && centerHit.valid &&
                             centerHit.normal.z > 0.96f && za::abs(b.footFloorZ - centerHit.z) < 4.f)
                                ? za::clamp(b.footFloorZ - centerHit.z, -2.0f, 2.0f)
                                : 0.f;
    if (!gait.smoothFloorValid || za::abs(b.footFloorZ - gait.smoothFloorZ) > 48.f)
    {
        gait.vrFloorOff = wantVrOff;
    }
    else
    {
        const float offRate = wantVrOff == 0.f ? 28.f : 14.f;
        gait.vrFloorOff += (wantVrOff - gait.vrFloorOff) * (1.f - za::exp(-offRate * dt));
    }
    const float brushZ     = centerHit.brush ? worldtrace::brushOrigin(centerHit.brush).z : 0.f;
    const float deckTravel = centerHit.brush && centerHit.brush == gait.centerBrush && centerHit.normal.z > 0.96f
                                 ? brushZ - gait.centerBrushZ
                                 : 0.f;
    gait.centerBrush       = centerHit.brush;
    gait.centerBrushZ      = brushZ;
    gait.centerGroundValid = centerHit.valid;
    if (centerHit.valid)
    {
        gait.centerGroundZ = centerHit.z + gait.vrFloorOff;
    }
    // (terrainik2) Only use the generous downward capture distance while already grounded (so steep downhill slopes and
    // stairs stay smoothly grounded when FL_ONGROUND flickers off). Once airborne, require genuine touchdown proximity
    // so jump apexes (~42 u above floor where moving.z crosses 0) never falsely re-ground mid-air.
    const float maxDown = gait.ikGrounded ? (moving.z <= 20.f ? 40.f : 24.f) : 6.f;
    const bool geomGround = centerHit.valid && (b.footFloorZ - centerHit.z) <= maxDown &&
                            (centerHit.z - b.footFloorZ) <= 22.f && (gait.ikGrounded ? moving.z < 120.f : moving.z <= 10.f);
    const bool jumpLaunch = !physGround && moving.z >= 140.f;
    const bool inSpecial  = water.swim > 0.5f || climbing.weight > 0.5f;
    if (inSpecial || jumpLaunch)
    {
        gait.groundGrace = 0.f;
        gait.ikGrounded  = false;
    }
    else if (physGround || geomGround)
    {
        gait.groundGrace = 0.14f;
        gait.ikGrounded  = true;
    }
    else
    {
        gait.groundGrace = za::max(0.f, gait.groundGrace - dt);
        gait.ikGrounded  = gait.groundGrace > 0.f;
    }
    const bool ground = gait.ikGrounded;

    // (terrainik) Airborne tracking, impact-absorbing landing dip, and smooth airborne-to-grounded handoff.
    if (!ground)
    {
        if (gait.air > 0.25f)
        {
            gait.wasAirborne = true;
        }
        gait.airFallSpeed = za::max(gait.airFallSpeed, -moving.z);
        gait.airVelTrail += (vel - gait.airVelTrail) * (1.f - za::exp(-8.f * dt));
        gait.landDipTarget = 0.f;
        gait.landDipTimer  = 0.f;
        gait.landBlend     = 0.f;
    }
    else
    {
        if (gait.wasAirborne)
        {
            const float impact = za::clamp((gait.airFallSpeed - 70.f) / 340.f, 0.f, 1.f);
            gait.landDipTarget = -impact * 0.22f * legWorld;
            gait.landDipTimer  = 0.16f;
            gait.landBlend     = 1.f;
            for (int side = 0; side < 2; side++)
            {
                const glm::vec3 hip           = gait.feet[side].seen ? gait.feet[side].drawnHip
                                                                     : childPos(b, side == 0 ? ThighL : ThighR);
                gait.feet[side].landFromRel   = gait.feet[side].drawn - hip;
                gait.feet[side].landFromValid = gait.feet[side].seen;
            }
            gait.wasAirborne  = false;
            gait.airFallSpeed = 0.f;
        }
        else
        {
            gait.landBlend *= za::exp(-13.f * dt);
            if (gait.landBlend < 0.005f)
            {
                gait.landBlend = 0.f;
            }
        }
        if (gait.landDipTimer > 0.f)
        {
            gait.landDipTimer = za::max(0.f, gait.landDipTimer - dt);
            if (gait.landDipTimer <= 0.f)
            {
                gait.landDipTarget = 0.f;
            }
        }
        gait.airVelTrail *= za::exp(-10.f * dt);
    }
    const float dipRate = gait.landDipTarget < gait.landDip ? 26.f : 9.f;
    gait.landDip += (gait.landDipTarget - gait.landDip) * (1.f - za::exp(-dipRate * dt));

    // (avatarikfix) Smooth the body's reference floor height when grounded so discrete stair-tread snaps and tiny
    // uneven-terrain height changes never jolt footZ or the hips; reset immediately on teleports / large jumps.
    if (!gait.smoothFloorValid || za::abs(b.footFloorZ - gait.smoothFloorZ) > 48.f)
    {
        gait.smoothFloorZ     = b.footFloorZ;
        gait.smoothFloorValid = true;
    }
    else
    {
        const float floorRate = ground ? 16.f : 24.f;
        const bool  onSlope   = centerHit.valid && centerHit.normal.z <= 0.96f;
        if (!ground || onSlope)
        {
            gait.smoothFloorZ += moving.z * dt;
        }
        gait.smoothFloorZ += (b.footFloorZ - gait.smoothFloorZ) * (1.f - za::exp(-floorRate * dt));
    }

    // Carry planted feet with the deck. Smoothing its travel as a step would crouch a
    // stationary rider. Use the brush's motion so stairs on a static brush still work.
    if (ground && za::abs(deckTravel) > 0.01f)
    {
        gait.smoothFloorZ = gait.centerGroundZ;
        for (auto& foot : gait.feet)
            if (foot.groundValid && za::abs(foot.groundZ + deckTravel - gait.centerGroundZ) < flatStepIgnore)
                foot.groundZ += deckTravel;
    }

    // (terrainik6) Pelvis height solver: smoothly lower the pelvis on slopes (compensating for Quake's 32x32 AABB
    // hovering above ramps) and when standing still across uneven steps. While moving on flat-tread brush stairs
    // (flatCenter && gait.amount > 0.25f), smoothFloorZ (stairSmooth) already rides the smooth diagonal of the stairs
    // between treads, so we do NOT chase individual foot/tread steps into terrainDrop (which caused a 16 u vertical
    // sawtooth jolt in both the 1P/3P camera and viewmodel on every stair step).
    if (ground && !inSpecial && bodyPitch.lying < 0.5f && bodyPitch.sliding < 0.5f)
    {
        const float refCenterZ   = gait.centerGroundValid ? gait.centerGroundZ : gait.smoothFloorZ;
        const bool  flatCenter   = centerHit.valid && centerHit.normal.z > 0.96f;
        const bool  movingStairs = flatCenter && gait.amount > 0.25f;
        float       targetDrop   = 0.f;
        if (!movingStairs)
        {
            // (vrbody) On level floors the feet hold the body: with both feet's ground found, the pelvis goes down to
            // the lower foot's, not to the floor under the box's middle (stopped with the middle past a stair step's
            // edge and both feet still on the step, it squatted the step's height, the feet pressed into the step).
            const bool feetHold = flatCenter && gait.feet[0].groundValid && gait.feet[1].groundValid;
            float      lowZ     = feetHold ? gait.smoothFloorZ : za::min(gait.smoothFloorZ, refCenterZ);
            for (int side = 0; side < 2; side++)
            {
                if (gait.feet[side].groundValid)
                {
                    // Ignore sheer cliff drop-offs (> 28 u below a flat ledge) so standing at a platform edge does not
                    // yank the pelvis down toward the pit, while preserving full adaptation on stairs and slopes.
                    const float footDrop = refCenterZ - gait.feet[side].groundZ;
                    if (flatCenter && footDrop > 28.f)
                    {
                        continue;
                    }
                    const float clampedFZ = za::max(gait.feet[side].groundZ, refCenterZ - 0.38f * legWorld);
                    lowZ                  = za::min(lowZ, clampedFZ);
                }
            }
            float rawDrop = za::min(0.f, lowZ - gait.smoothFloorZ);
            // (bodysink) On a level floor a foot a hair lower (vrstart's bridge: its arched planks step about 1.1 units
            // each) is left to the ankle: the pelvis dropped 2.6 units for it (with the 0.06 leg below) and the knees
            // bent 80 degrees standing still. A real step (a stair's riser) is deeper than this.
            if (flatCenter && rawDrop > -flatStepIgnore)
            {
                rawDrop = 0.f;
            }
            if (rawDrop < -0.5f)
            {
                rawDrop -= 0.06f * legWorld;
            }
            targetDrop = za::clamp(rawDrop, -0.55f * legWorld, 0.f);
        }
        const float dropRate = movingStairs ? 8.f : (targetDrop < gait.terrainDrop ? 24.f : 10.f);
        gait.terrainDrop += (targetDrop - gait.terrainDrop) * (1.f - za::exp(-dropRate * dt));
    }
    else
    {
        gait.terrainDrop -= gait.terrainDrop * (1.f - za::exp(-8.f * dt));
    }
    // (vrbody) On a slope, not a stair step's level tread: there groundDrop gives a headset's trunk a little.
    gait.onSlope += ((ground && centerHit.valid && centerHit.normal.z <= 0.96f ? 1.f : 0.f) - gait.onSlope) *
                    (1.f - za::exp(-8.f * dt));
    // (terrainik4) Store terrainShare so solveTorso, restShoulders, and VR_FlatViewDrop compute the exact same
    // clamped drop using the current frame's footFloorZ (immediately absorbing discrete stair snaps on frame 0).
    // (gemrev5: on a rope too, and the leg's fitted length, as solveTorso's)
    gait.terrainShare  = (1.f - bodyPitch.lying) * za::max(0.f, 1.f - 5.f * bodyPitch.sliding) * (1.f - water.swim) *
                         (1.f - climbing.weight) * (1.f - ropeHang());
    gait.legWorld      = legWorld;
    const bool walking = ground && rawSpeed > 0.3f && vr_body_walk.value;
    // (terrainik) ikGrounded already includes groundGrace hysteresis for slope/stair micro-flickers; the gait never
    // runs on into a genuine jump launch.
    gait.stopping = false; // (set below while finishing the step)

    const float ease    = 1.f - za::exp(-8.f * dt);
    const float airEase = 1.f - za::exp(-(ground ? 16.f : 14.f) * dt);
    gait.amount += ((walking ? 1.f : 0.f) - gait.amount) * ease;
    gait.air += ((ground ? 0.f : 1.f) - gait.air) * airEase;
    // tpbody: lying down and moving, the crawl's cycle: vr_flat_crawl_stride metres of ground a stroke of both sides.
    const bool crawling = ground && bodyPitch.lying > 0.5f && rawSpeed > 0.05f;
    gait.crawl += ((crawling ? 1.f : 0.f) - gait.crawl) * ease;
    if (crawling)
    {
        // (crawl2, his words 2026-12-01: "I still want it to be slower -- the stride cvar range should be higher": up to 6.)
        const float stroke = za::clamp(vr_flat_crawl_stride.value, 0.1f, 6.f);
        gait.crawlPhase = za::fmod(gait.crawlPhase + rawSpeed / stroke * dt * glm::two_pi<float>(), glm::two_pi<float>());
    }
    if (walking)
    {
        // (gaitfix) Smooth gait.dir (by angle, so 180-deg reversals never stall at an antiparallel fixed point)
        // and gait.speed so WASD/diagonal/stair velocity jitter never shakes the swing target.
        const glm::vec3 rawDir = vel / za::max(velLen, 1e-5f);
        if (gait.legs <= 0.f)
        {
            gait.dir   = rawDir;
            gait.speed = rawSpeed;
        }
        else
        {
            const float curYaw = glm::degrees(za::atan2(gait.dir.y, gait.dir.x));
            const float rawYaw = glm::degrees(za::atan2(rawDir.y, rawDir.x));
            const float newYaw = glm::radians(curYaw + geom::yawDelta(rawYaw, curYaw) * (1.f - za::exp(-28.f * dt)));
            gait.dir           = {za::cos(newYaw), za::sin(newYaw), 0.f};
            gait.speed += (rawSpeed - gait.speed) * (1.f - za::exp(-14.f * dt));
        }
        const float speed     = newGait() ? gait.speed : rawSpeed;
        const float run       = za::min(1.f, speed / RUN_SPEED);
        gait.run              = run;
        gait.forward          = glm::dot(gait.dir, b.fwd);
        const float sideways  = za::abs(glm::dot(gait.dir, b.left));
        const float backwards = za::max(0.f, -glm::dot(gait.dir, b.fwd));
        // Wading: shorter, higher steps, fewer of them.
        const float wade = water.wade * CLAMP(0.f, vr_body_wade.value, 2.f);
        gait.stride = CLAMP(0.45f, 0.45f + speed * 0.06f, 0.8f) * (1.f - 0.45f * sideways) * (1.f - 0.2f * backwards) *
                      za::max(0.3f, 1.f - 0.2f * wade) * CLAMP(0.3f, vr_body_stride.value, 2.f);
        gait.lift   = 0.07f + 0.07f * run + 0.1f * wade;
        gait.prevPhase = gait.phase;
        gait.phase = newGait()
                         ? gaitCycle(b, speed, wade, dt)
                         : za::fmod(gait.phase + oldStepRate(b, speed, wade) * dt * glm::pi<float>(), glm::two_pi<float>());
        const float before = gait.prevPhase; // (gaitCycle: where a new cycle starts)
        // A foot's swing ends (its cycle wraps: the left's at the phase's wrap, the right's at half of it): a touchdown.
        // (crawl2: none lying down: the feet are on the floor behind, no steps; the crawl slides instead, vr_playersteps.cpp.)
        // (legs, the coordinator's note 2026-12-07 after flatfeel: none sliding either -- the footprints and the steps
        // follow these: his slide on the server, or the drawn body more than half into the slide's pose.)
        if (gait.amount > 0.5f && bodyPitch.lying < 0.5f && !slidingNow())
        {
            if (gait.phase < before)
            {
                footSteps[0]++;
            }
            if (before < glm::pi<float>() && (gait.phase >= glm::pi<float>() || gait.phase < before))
            {
                footSteps[1]++;
            }
        }
    }
    if (!newGait())
    {
        gait.legs      = 0.f;
        gait.legsBlend = 0.f;
        gait.drop      = 0.f;
    }
    else if (!ground || !vr_body_walk.value)
    {
        gait.legs = 0.f; // (in the air: the feet tuck under the body; landing, the cycle starts again from them)
    }
    else if (!walking && gait.legs > 0.f)
    {
        // Stopped: the swinging foot finishes its step (to under the body: the stance's ground shrinks with the speed),
        // then both stand where they are (updateStance). (gemrev4: a planted foot stays down -- gaitFoot, Gait::stopping
        // -- or with the walk's duty at its 0.5 the stances never overlapped, marching in place for ever, and stopping
        // from a sprint, its duty short of the walk's for a moment, took an extra step in place.)
        if (gait.feet[0].planted && gait.feet[1].planted)
        {
            gait.legs = 0.f;
        }
        else
        {
            gait.stopping      = true;
            const float settle = 1.f - za::exp(-8.f * dt);
            gait.duty += (za::clamp(vr_body_gait_duty_walk.value, 0.5f, 0.8f) - gait.duty) * settle;
            gait.contact -= gait.contact * settle;
            gait.speed -= gait.speed * settle;
            gait.prevPhase = gait.phase;
            // (a quick last step: two a second at least)
            gait.phase = za::fmod(gait.phase + za::max(gait.rate, 1.f) * dt * glm::two_pi<float>(), glm::two_pi<float>());
        }
    }
    if (newGait())
    {
        const float blendRate = gait.legs > 0.f ? 14.f : 12.f;
        gait.legsBlend += (gait.legs - gait.legsBlend) * (1.f - za::exp(-blendRate * dt));
        if (gait.legs <= 0.f && gait.legsBlend < 0.005f)
        {
            gait.legsBlend = 0.f;
        }
    }
    if (gait.legs <= 0.f)
    {
        const float calm = 1.f - za::exp(-10.f * dt);
        gait.drop -= gait.drop * (1.f - za::exp(-6.f * dt));
        gait.hipTurn -= gait.hipTurn * calm;
        gait.speed -= gait.speed * calm;
    }
}

// Which bodies a vr_flat_gait_trunk / vr_flat_crawl mode moves: 0 none, 1 flat-screen players' (yours, others'), 2 all.
[[nodiscard]] static bool gaitModeOn(float mode, bool flatBody)
{
    const int m = static_cast<int>(za::round(mode));
    return m >= 2 || (m == 1 && flatBody);
}

[[nodiscard]] static bool posedFlat()
{
    const auto* subject = qvr::avatar::detail::activeSubject();
    return posingOther() ? subject->flat : localFlat();
}

void gaitTrunk(Body& b, const glm::vec3& top, float share, bool flatBody)
{
    auto& gait = qvr::avatar::detail::activeMotion().gait;
    share *= gait.amount;
    // (bodylean: with vr_body_motion every body's trunk moves with the walk, a headset's too, unless it is off: 0)
    if (share < 1e-3f || !gaitModeOn(vr_flat_gait_trunk.value, flatBody || motionOn()))
    {
        return;
    }
    // (a full run: the walk's numbers times vr_flat_gait_run)
    const float k = share * (1.f + (za::clamp(vr_flat_gait_run.value, 0.f, 3.f) - 1.f) * gait.run);
    // (legs2: the turn and the sway on the legs' own timing, trunkPhase; the bob stays on the landings: Gait::phase)
    const float tp = trunkPhase();
    const float c1 = za::cos(tp), s1 = za::sin(tp), c2 = za::cos(2.f * gait.phase);
    // The left foot is ahead at the phase's 0 (gaitOffset, along the walk's way: `forward` turns it to the body's), its
    // hip forward: the hips turned right, the chest left (the right shoulder forward, the arms' swing: flatplay armSwing).
    const float hipYaw   = -glm::radians(za::clamp(vr_flat_gait_hip_yaw.value, 0.f, 30.f)) * c1 * gait.forward * k;
    const float chestYaw = glm::radians(za::clamp(vr_flat_gait_chest_yaw.value, 0.f, 30.f)) * c1 * gait.forward * k;
    // Over the standing foot (the left on the ground for the phase's first half): to its side, about the neck's top.
    const float sway = glm::radians(za::clamp(vr_flat_gait_sway.value, 0.f, 15.f)) * s1 * k * lookDownSway(); // (flatfeel)
    // Lowest as a foot lands (both feet down: the phase's 0 and pi), highest as they pass. (flatbob: with vr_body_motion,
    // down from where it stands, never up, as its hips' own stride: risen as the legs passed, the standing leg went
    // straight under it -- the flat knees locked at a run, 0.3 deg -- the same span, all of it below.)
    const float bob = -za::clamp(vr_flat_gait_bob.value, 0.f, 0.1f) * (c2 + (motionOn() ? 1.f : 0.f)) * k * b.m2w;

    Bone&           p    = b.bones[Pelvis];
    Bone&           sp   = b.bones[Spine];
    Bone&           c    = b.bones[Chest];
    const glm::vec3 axis = safeNormalize(c.pos - p.pos, UP);
    p.rot                = glm::mat3_cast(glm::angleAxis(hipYaw, axis)) * p.rot;
    // (the spine half way between the two turns, the chest about the spine's top with all of its own)
    const glm::mat3 mid            = glm::mat3_cast(glm::angleAxis(0.5f * (hipYaw + chestYaw), axis));
    const glm::vec3 chestFromSpine = c.pos - sp.pos;
    sp.rot                         = mid * sp.rot;
    c.pos                          = sp.pos + mid * chestFromSpine;
    c.rot                          = glm::mat3_cast(glm::angleAxis(chestYaw, axis)) * c.rot;
    const glm::mat3 swayTurn       = glm::mat3_cast(glm::angleAxis(sway, b.fwd));
    for (Bone* bone : {&p, &sp, &c})
    {
        bone->pos = top + swayTurn * (bone->pos - top) + UP * bob;
        bone->rot = swayTurn * bone->rot;
    }
}

float trunkPhase()
{
    auto& gait = qvr::avatar::detail::activeMotion().gait;
    // The left foot stands from the phase's 0 to `duty` of its cycle: its mid-stance at half that, moved to a quarter.
    return newGait() ? gait.phase + glm::pi<float>() * (0.5f - za::clamp(gait.duty, 0.1f, 0.9f)) : gait.phase;
}

float crawlShare()
{
    auto& motionState = qvr::avatar::detail::activeMotion();
    auto& bodyPitch   = motionState.bodyPitch;
    auto& gait        = motionState.gait;
    return gaitModeOn(vr_flat_crawl.value, posedFlat()) ? gait.crawl * bodyPitch.lying : 0.f;
}

} // namespace detail

namespace
{

// Standing, each foot stays planted where it is, turned its own way, while the body turns and
// sways above it. When the body has turned more than vr_body_turn_step degrees from the feet (a
// snap or smooth turn, or turning round in the room; the foot on the side of the turn leads) or
// moved too far from them, a foot steps back under the body, and the other follows to square up:
// one or two small steps, as a person turning on the spot takes. While walking or in the air, the
// feet stay under the body.

} // namespace

namespace detail
{


} // namespace detail

namespace
{

constexpr float STEP_TIME     = 0.3f;  // seconds a step takes
constexpr float STEP_LIFT     = 0.06f; // metres
constexpr float STEP_DISTANCE = 0.25f; // metres the body may move from the feet before they step
// (legs3) The walk and run cycle: a foot at least this far out to its own side of the body's middle (metres: the feet
// never cross), and a crouch walk's swing this high (a share of the leg).
constexpr float footGapHalf = 0.05f;
constexpr float crouchLift  = 0.08f;
// (legs5) Crouched, the feet stand this far ahead of the hips (a share of the leg: homeOf).
constexpr float crouchFeetAhead = 0.1f;
// (legs4) The hip-to-ankle line out to its side at most this far from straight down (degrees; a person's hip abducts
// about 45 from the trunk's line, and the trunk leans into a strafe).
constexpr float spreadMostDeg = 27.f;

// Degrees from `from` to `to`, -180 .. 180.
using geom::yawDelta;

[[nodiscard]] glm::vec3 yawForward(float yaw)
{
    const float r = glm::radians(yaw);
    return {za::cos(r), za::sin(r), 0.f};
}

// Where the foot of `side` stands under the body: under where it stands, the head less its lean (the
// balance point: crouching pushes the hips back and the knees forward; vr_body_legs_back further back,
// to match a posture), as far apart as the hips. (legs3) Crouched, further forward, most of a thigh at a full crouch:
// a squatter's feet are under the knees, ahead of the hips (sat back behind the heels) -- under the hips, the hips a
// quarter metre off the floor, the knees folded past 160 deg and went down to the floor, behind the body.
// (legs5, his note: crouched "the thighs press into the belly") Crouched, from the hips instead: the feet a little ahead
// of them (crouchFeetAhead of the leg), the shins tipped forward and the knees out ahead over the toes, the thighs about
// level -- a squat's (the pelvis higher, the trunk tipped over it: solveTorso's crouchSeat). From the head, with the
// trunk tipped further, the feet were 0.2-0.5 m ahead of the hips, the shins upright, the knees above the hips.
[[nodiscard]] glm::vec2 homeOf(const Body& b, const glm::vec3& stand, int side)
{
    const float     standing = -vr_body_legs_back.value * b.m2w;
    const float     squat    = glm::dot(b.bones[Pelvis].pos - stand, b.fwd) + crouchFeetAhead * legMetres(b) * b.m2w;
    const glm::vec3 centre   = stand + b.fwd * glm::mix(standing, squat, b.crouchPose);
    const glm::vec3 h        = centre + b.left * (bind().pos[side == 0 ? ThighL : ThighR].y * b.m2w);
    return {h.x, h.y};
}

// The walk and run cycle's roll heel to toe: where the ankle goes from its place with the foot flat when the foot turns
// `pitch` degrees, toes up about the heel, toes down about the toes (the heel lifting), so the sole's contact stays put.
[[nodiscard]] glm::vec3 footRoll(const Body& b, int side, const glm::vec3& footFwd, float pitch)
{
    const Bind&     bd   = bind();
    const int       foot = side == 0 ? FootL : FootR;
    const glm::vec3 toe  = bd.toe[side] - bd.pos[foot];
    const float     h    = za::max(0.f, bd.pos[foot].z) * b.m2w; // the ankle over the floor
    const float     len  = za::max(0.02f, toe.x) * b.m2w;        // the ankle to the toes, along the floor
    const float     a    = glm::radians(za::abs(pitch));
    const float     c = za::cos(a), s = za::sin(a);
    float           along = 0.f, up = 0.f;
    // (legs2: the drawn foot is rigid, no toe joint: it rolls about the tips of its toes -- the model's reach 1.3 times
    // the ankle to the toe point, vr_flat_feet_test's lowest vertex -- and the back of its heel; rolled about the ball
    // the toes ahead of it dipped 2.2 units into the floor at the push-off)
    if (pitch < 0.f)
    {
        const float tip = footToeTip * len;
        along           = tip * (1.f - c) + h * s;
        up              = tip * s + h * (c - 1.f);
    }
    else
    {
        const float heel = footHeelBack * len;
        along            = heel * (c - 1.f) - h * s;
        up               = heel * s + h * (c - 1.f);
    }
    return footFwd * along + UP * up;
}

// The walk and run cycle's ankle of `side` (world), its yaw; its lock or swing moved on (vr_avatar_legs.cpp, "The walk
// and run cycle"). `footZ`: the ankle's height with the foot flat on the body's floor.
[[nodiscard]] glm::vec3 gaitFoot(const Body& b, const glm::vec3& stand, int side, float footZ, const glm::vec3& hip, float& yaw)
{
    auto&           motionState = qvr::avatar::detail::activeMotion();
    auto&           gait        = motionState.gait;
    auto&           water       = motionState.water;
    Gait::Foot&     g           = gait.feet[side];
    const float     d           = za::clamp(gait.duty, 0.1f, 0.9f);
    const float     shift       = side == 0 ? 0.f : 0.5f;
    const float     u           = za::fmod(gait.phase / glm::two_pi<float>() + shift, 1.f);
    const float     was         = za::fmod(gait.prevPhase / glm::two_pi<float>() + shift, 1.f);
    const float     bodyYaw     = glm::degrees(za::atan2(b.fwd.y, b.fwd.x));
    const glm::vec2 home        = homeOf(b, stand, side);
    const int       thigh       = side == 0 ? ThighL : ThighR;
    const float     leg         = (boneLength(thigh, thigh + 1) + boneLength(thigh + 1, thigh + 2)) * b.legM2w;
    const float     run         = gait.runShare;
    // (legs3) The legs' frame, turned towards a diagonal's way (Gait::hipTurn); the way across it and back along it.
    const float     legYaw  = bodyYaw + gait.hipTurn;
    const glm::vec3 legLeft = yawForward(legYaw + 90.f);
    const float     back    = gait.backwards;
    const float     across  = gait.sideways;
    const float     crouch  = b.crouchPose;
    const float     sigma   = side == 0 ? 1.f : -1.f;
    // The roll heel to toe forwards; (legs3) backwards the reverse, the toes landing first and the heel coming down,
    // the toes rising about the heel as it leaves (a step back is a step forward played backwards); smaller sideways.
    const float     heel      = za::clamp(vr_body_gait_heel.value, 0.f, 40.f) * (1.f - 0.67f * run) * (1.f - back) *
                                (1.f - 0.6f * across) * (1.f - 0.5f * crouch);
    const float     toe       = za::clamp(vr_body_gait_toe.value, 0.f, 60.f) * (1.f - back) * (1.f - 0.5f * across) *
                                (1.f - 0.4f * crouch);
    const float     backToe   = 0.5f * za::clamp(vr_body_gait_toe.value, 0.f, 60.f) * back;
    const float     backHeel  = 0.5f * za::clamp(vr_body_gait_heel.value, 0.f, 40.f) * back;
    const float     landPitch = heel - backToe; // (toes up: a heel's landing; down: a step back's toes)
    const float     apart     = sigma * CLAMP(-0.08f, vr_body_step_width.value, 0.25f);
    const glm::vec3 lean      = leanFeet(b);
    // (legs3, his note: strafing "it looks like the legs cross each other") Side steps: each foot's stance kept on its
    // own side of the body, out from the middle by footGapHalf at the least -- the leading foot steps out, the trailing
    // one closes towards it, never past it: the stance's spread across the way pushes both stances out.
    const float acrossGround = gait.contact * za::abs(glm::dot(gait.dir, legLeft));
    const float spreadOut = za::max(0.f, 0.5f * acrossGround + footGapHalf - (za::abs(bind().pos[ThighL].y) + sigma * apart));
    // Where it lands, from where it stands under the body: half the stance's ground ahead along the way, out by the
    // step width and with the lean (full sideways lean for banking/strafing; half forward lean so landing & toe-off
    // stay symmetric around the hips). (avatarikfix) On slopes/stairs, shift landing slightly ahead climbing up (so
    // toe-off happens before the trailing leg locks straight behind on a lower step) and closer under the hip going
    // down (so the leading knee bends to absorb the drop instead of locking straight).
    const float     slopeBias = za::clamp(gait.slopeSigned, -0.8f, 0.8f) * 0.04f * leg;
    const glm::vec3 landLean  = b.fwd * (0.5f * glm::dot(lean, b.fwd)) + b.left * glm::dot(lean, b.left);
    const glm::vec3 landRel3  = gait.dir * (0.5f * gait.contact * b.m2w + slopeBias) + b.left * (apart * b.m2w) +
                                legLeft * (sigma * spreadOut * b.m2w) + landLean;
    const glm::vec2 landRel{landRel3.x, landRel3.y};
    // (legs3) How far out to its own side of the body's middle a foot is (metres of the body; under 0: crossed): the
    // middle under the body moved by the lean, which carries both feet alike.
    const glm::vec2 standXY{stand.x + lean.x, stand.y + lean.y};
    const glm::vec2 legLeft2{legLeft.x, legLeft.y};
    const auto      outFromMiddle = [&](const glm::vec2& p) { return sigma * glm::dot(p - standXY, legLeft2) / b.m2w; };
    // (legs3) The knee's bend for a hip-to-ankle distance (degrees; 0 straight).
    const float a          = boneLength(thigh, thigh + 1) * b.legM2w;
    const float l          = boneLength(thigh + 1, thigh + 2) * b.legM2w;
    const auto  kneeBendAt = [&](float dist)
    { return glm::degrees(za::acos(za::clamp((dist * dist - a * a - l * l) / za::max(2.f * a * l, 1e-4f), -1.f, 1.f))); };
    // (legs3) A person's knee folds 150 deg at most (a full squat's 155): a planted foot further under the hip lifts,
    // a swinging one keeps at least this far from the hip.
    const float kneeMost  = glm::mix(150.f, 155.f, crouch);
    const float closeMost = za::sqrt(za::max(0.f, a * a + l * l + 2.f * a * l * za::cos(glm::radians(kneeMost))));
    // (legs4) A person's hip spreads about 45 deg at most (abduction, from the trunk's line, which leans into a strafe
    // or a curve): the hip-to-ankle line no more than spreadMostDeg out to its side of the trunk (the swing's bent knee
    // carries the thigh a little further). A planted foot further out lifts (a side step's trailing foot, left out as
    // the body goes on), a landing or swinging one keeps in.
    const glm::vec3 trunkUp   = glm::normalize(b.bones[Chest].pos - b.bones[Pelvis].pos + UP * 1e-4f);
    const glm::vec3 outward   = b.left * sigma;
    const glm::vec3 outT      = glm::normalize(outward - trunkUp * glm::dot(outward, trunkUp) + outward * 1e-4f);
    const float     spreadTan = za::tan(glm::radians(spreadMostDeg));
    const auto      outOfHip  = [&](const glm::vec3& p)
    { return glm::dot(p - hip, outT) - spreadTan * za::max(glm::dot(hip - p, trunkUp), 0.2f * leg); };
    // (legs4) ... and no further from the hip than the leg reaches, drawn in along the floor: a diagonal's landing
    // ahead and across, the hips sunk, was out of reach, and solveLeg drew the planted ankle in (a slide of 7%).
    const float reachMost = 0.97f * leg * (1.f + walkKnee());
    // (legs5) Drawn in along the floor, never down: the trunk leaning into a curve tips its out line up on the outer
    // side, and moving the foot back along it took the outer foot's toes 0.8-1.8 units into the floor (the circle).
    const glm::vec3 outFlat = glm::normalize(glm::vec3{outT.x, outT.y, 0.f} + outward * 1e-4f);
    const auto      keepIn  = [&](glm::vec3& p)
    {
        for (int i = 0; i < 2; i++)
        {
            const float over = outOfHip(p);
            if (over <= 0.f)
            {
                break;
            }
            // (how fast outOfHip falls as the foot moves in: along the out line, and up the trunk's line where the
            // spread's allowance grows with the depth below the hip)
            const float deep = glm::dot(hip - p, trunkUp) > 0.2f * leg ? spreadTan * glm::dot(outFlat, trunkUp) : 0.f;
            p -= outFlat * (over / za::max(0.3f, glm::dot(outFlat, outT) + deep));
        }
        const glm::vec3 off  = p - hip;
        const float     flat = glm::length(glm::vec2{off.x, off.y});
        const float     most = za::sqrt(za::max(0.f, reachMost * reachMost - off.z * off.z));
        if (flat > most && flat > 1e-4f)
        {
            p.x = hip.x + off.x * (most / flat);
            p.y = hip.y + off.y * (most / flat);
        }
    };

    // (gaitfix) Canonical landing base position so the swing endpoint (s = 1) and stance start (u = 0) match to sub-mm.
    const auto computeLandingBase = [&](const glm::vec2& atXY, float targetZ)
    {
        glm::vec3 base{atXY.x, atXY.y, targetZ};
        keepIn(base); // (legs4: no wider than the hip spreads and within leg reach)
        // (legs3: as the swing, no closer to the hip than the knee folds -- crouched, going backwards)
        if (const glm::vec3 off = base - hip; crouch > 0.05f && glm::length(off) < closeMost)
        {
            const glm::vec3 legFwd3 = yawForward(legYaw);
            const float     flat2   = closeMost * closeMost - off.z * off.z - za::pow(glm::dot(off, legLeft), 2.f);
            base += legFwd3 * za::max(0.f, za::sqrt(za::max(0.f, flat2)) - glm::dot(off, legFwd3));
        }
        return base;
    };

    const float ankleH     = bind().pos[side == 0 ? FootL : FootR].z * b.m2w;
    const float refCenterZ = gait.centerGroundValid ? gait.centerGroundZ : (footZ - ankleH);

    if (g.fresh)
    {
        g.fresh = false;
        // (terrainik) On fresh start or landing from a jump, trace real ground so a planted foot never locks in mid-air;
        // on a momentum landing, place the initial planted foot slightly ahead of the body so it absorbs forward speed.
        const glm::vec2 plantXY = (g.planted && gait.landBlend > 0.25f) ? (home + 0.30f * landRel)
                                                                        : glm::vec2{g.drawn.x, g.drawn.y};
        const GroundHit fHit    = sampleFootGround(b, plantXY, hip.z, refCenterZ);
        const float     exactZ  = (fHit.valid ? fHit.z : (footZ - ankleH)) + ankleH;
        g.lock                  = g.planted ? computeLandingBase(plantXY, exactZ) : g.drawn;
        g.lockYaw               = g.planted && gait.landBlend > 0.25f ? legYaw : g.drawnYaw;
        g.fromRel               = glm::vec2{g.drawn.x, g.drawn.y} - home;
        g.fromZ                 = za::min(g.drawn.z, hip.z - 0.45f * leg);
        g.fromYaw               = g.drawnYaw;
        g.fromPitch             = g.pitch;
        g.fromKnee              = kneeBendAt(glm::distance(hip, g.drawn));
        g.swingAt               = g.planted ? d : u;
        g.landZ                 = exactZ;
        g.lockTargetZ           = exactZ;
        g.landZValid            = false;
        g.groundZ               = fHit.valid ? fHit.z : (footZ - ankleH);
        g.groundValid           = fHit.valid;
        if (fHit.valid)
        {
            g.groundNormal = fHit.normal;
        }
    }
    else if (g.planted && !gait.stopping && (u >= d || (hip.z - g.lock.z) > 0.96f * leg * (1.f + walkKnee())))
    {
        // (gemrev4: never once stopped -- Gait::stopping: the planted foot waits for the swinging one to land)
        // Toe-off: the swing starts where the ankle is, relative to where the foot stands under the body.
        g.planted       = false;
        g.fromRel       = glm::vec2{g.drawn.x, g.drawn.y} - home;
        g.fromZ         = g.drawn.z;
        g.fromYaw       = g.drawnYaw;
        g.fromPitch     = g.pitch;
        g.fromKnee      = kneeBendAt(glm::distance(hip, g.drawn));
        g.swingAt       = u;
        g.landZValid    = false;
        g.swingMidValid = false;
    }
    else if (!g.planted && u < was)
    {
        // Landing: planted where the swing has brought it, flat, on the traced floor there.
        g.planted               = true;
        const glm::vec2 at      = home + landRel;
        const GroundHit landHit = sampleFootGround(b, at, hip.z, refCenterZ);
        const float     exactZ  = (landHit.valid ? landHit.z : (footZ - ankleH)) + ankleH;
        const float     startZ  = g.landZValid ? glm::mix(g.landZ, exactZ, 0.5f) : exactZ;
        g.lock                  = computeLandingBase(at, startZ);
        g.lockTargetZ           = exactZ;
        g.lockYaw               = legYaw; // (legs3: along the legs' frame, turned towards a diagonal)
        g.groundZ               = landHit.valid ? landHit.z : (footZ - ankleH);
        g.groundValid           = landHit.valid;
        if (landHit.valid)
        {
            g.groundNormal = safeNormalize(glm::mix(g.groundNormal, landHit.normal, 0.5f), UP);
        }
    }

    float     pitch = 0.f;
    glm::vec3 ankle;
    if (g.planted)
    {
        g.swingArch = 0.f;
        // Heel strike to foot flat (the first 15% of the stance), flat, then the heel rising from half way to the
        // toe-off. (gemrev4: stopped, held down past its stance's end -- Gait::stopping -- the heel comes down again)
        const float q     = u / d;
        const float lower = 1.f - smooth01((q - 1.f) / 0.5f);
        // (legs3: backwards the toes first, the heel coming down; the toes rising about the heel to leave)
        pitch                = (q < 0.15f  ? (heel - backToe) * (1.f - smooth01(q / 0.15f))
                                : q > 0.5f ? (backHeel - toe) * smooth01((q - 0.5f) / 0.5f) * lower
                                           : 0.f) *
                               gait.legsBlend;
        yaw                  = g.lockYaw;
        const glm::vec3 roll = footRoll(b, side, yawForward(yaw), pitch);

        // (avatarikfix) Smooth velocity-continuous excess-speed ground-follow: on forward walk/run and slopes
        // excess == 0 (100% world-locked feet); only at Quake's superhuman strafe/crouch speeds where natural human
        // cadence cannot cover the ground within physical leg reach, glide smoothly with the surplus speed so feet
        // never cross, snap, or drag abruptly.
        const float stanceDist = 2.f * gait.speed * d / za::max(2.f * gait.rate, 0.5f);
        const float capShare   = smooth01((za::max(across, crouch) - 0.15f) / 0.35f);
        const float excess     = capShare * (stanceDist > gait.contact + 1e-3f ? 1.f - gait.contact / stanceDist : 0.f);
        if (excess > 0.f && !gait.stopping)
        {
            const glm::vec3 v = velocity();
            g.lock.x += v.x * excess * gait.dt;
            g.lock.y += v.y * excess * gait.dt;
        }
        // Keep planted foot on its own side of the body's middle (never cross on strafes or sharp reversals).
        if (const float out = outFromMiddle({g.lock.x, g.lock.y}); out < footGapHalf)
        {
            const glm::vec2 push = legLeft2 * (sigma * (footGapHalf - out) * b.m2w);
            g.lock.x += push.x;
            g.lock.y += push.y;
        }

        // (gaitfix) Only if extreme speed or a sharp turn still pulls the hip past horizontal leg reach (or crouched
        // closeMost), apply a smooth velocity-continuous ground-follow ease.
        glm::vec3       feasible = g.lock + roll;
        const glm::vec2 hCenter  = glm::mix(glm::vec2{hip.x, hip.y}, home, crouch);
        const glm::vec2 hOff     = glm::vec2{feasible.x, feasible.y} - hCenter;
        const float     hFar     = glm::length(hOff);
        const float     hMax     = glm::mix(0.80f, 0.28f, crouch) * leg;
        if (hFar > hMax && hFar > 1e-4f)
        {
            feasible.x = hCenter.x + hOff.x * (hMax / hFar);
            feasible.y = hCenter.y + hOff.y * (hMax / hFar);
        }
        if (const glm::vec3 off = feasible - hip; crouch > 0.05f && glm::length(off) < closeMost)
        {
            const glm::vec3 legFwd3 = yawForward(legYaw);
            const float     flat2   = closeMost * closeMost - off.z * off.z - za::pow(glm::dot(off, legLeft), 2.f);
            feasible += legFwd3 * za::max(0.f, za::sqrt(za::max(0.f, flat2)) - glm::dot(off, legFwd3));
        }
        const glm::vec2 delta{feasible.x - (g.lock.x + roll.x), feasible.y - (g.lock.y + roll.y)};
        const float     over = glm::length(delta);
        if (over > 1e-4f)
        {
            const float follow = 1.f - za::exp(-20.f * gait.dt);
            gait.slid += over * follow / b.m2w; // (diagnostic: vr_legs_test)
            g.lock.x += delta.x * follow;
            g.lock.y += delta.y * follow;
        }
        // (terrainik) Keep planted foot locked to exact traced world surface & normal under its current XY.
        if (const GroundHit stHit = sampleFootGround(b, {g.lock.x, g.lock.y}, hip.z, refCenterZ); stHit.valid)
        {
            g.lockTargetZ  = stHit.z + ankleH;
            g.groundZ      = stHit.z;
            g.groundValid  = true;
            g.groundNormal = safeNormalize(glm::mix(g.groundNormal, stHit.normal, 1.f - za::exp(-16.f * gait.dt)), UP);
        }
        g.lock.z += (g.lockTargetZ - g.lock.z) * (1.f - za::exp(-36.f * gait.dt));

        ankle = g.lock + roll;
    }
    else
    {
        const float s = za::clamp((u - g.swingAt) / za::max(1e-3f, 1.f - g.swingAt), 0.f, 1.f);
        // (terrainik) Velocity-feedforward world-Z smoothing for swing landing height: zero vertical filter lag on
        // continuous slopes (moving.z * dt predicts the slope rise) AND smooth C1 gliding over discrete 16 u stair steps!
        const glm::vec2 landAt  = home + landRel;
        const GroundHit landHit = sampleFootGround(b, landAt, hip.z, refCenterZ);
        const float     rawZ    = (landHit.valid ? landHit.z : (footZ - ankleH)) + ankleH;
        const float     vz      = velocity().z;
        if (!g.landZValid)
        {
            g.landZ      = rawZ;
            g.landZValid = true;
        }
        else
        {
            // (terrainik5) Raise landing height rapidly onto higher stair treads so feet never lag below steps;
            // smooth downward gently when descending.
            const float landRate = rawZ > g.landZ ? 45.f : 18.f;
            if (!gait.ikGrounded || (landHit.valid && landHit.normal.z <= 0.96f))
            {
                g.landZ += vz * gait.dt;
            }
            g.landZ += (rawZ - g.landZ) * (1.f - za::exp(-landRate * gait.dt));
        }
        g.groundZ                = landHit.valid ? landHit.z : (footZ - ankleH);
        g.groundValid            = landHit.valid;
        const glm::vec3 landBase = computeLandingBase(home + landRel, g.landZ);
        const glm::vec3 landed   = landBase + footRoll(b, side, yawForward(legYaw), landPitch);
        // (gaitfix) Clean, monotonic, C2-smooth minimum-jerk (quintic) swing along the ground: zero backwards overshoot
        // past toe-off, zero mid-swing whip, and zero forward overshoot past landing.
        const glm::vec2 to = glm::vec2{landed.x, landed.y} - home;
        const float     e  = s * s * s * (10.f - 15.f * s + 6.f * s * s);
        glm::vec2       at = home + glm::mix(g.fromRel, to, e);
        // (legs3) Never across the body's middle.
        if (const float out = outFromMiddle(at); out < footGapHalf)
        {
            at += legLeft2 * (sigma * (footGapHalf - out) * b.m2w);
        }
        // (gaitfix) Smooth, C2-continuous asymmetric biomechanical foot-clearance arc (zero sqrt vertical cliff):
        // Walking: low natural arch (~0.11..0.14 * leg peaking around s ~ 0.42).
        // Running: athletic rear-kick / heel-recovery arc (~0.28..0.34 * leg peaking early-mid swing s ~ 0.35),
        // scaled cleanly by vr_body_gait_knee_walk / vr_body_gait_knee_run.
        // Backwards: time-reversed peak late (~0.62) and lower; sideways/crouched: cleanly scaled without high knees.
        const float from       = za::clamp(vr_body_gait_run_speed.value, 0.5f, 6.f);
        const float kneeRun    = za::clamp(vr_body_gait_knee_run.value, 40.f, 140.f) *
                                 za::clamp(0.9f + 0.025f * (gait.speed - from), 0.9f, 1.1f);
        const float targetKnee = glm::mix(za::clamp(vr_body_gait_knee_walk.value, 20.f, 100.f), kneeRun, run) *
                                 (1.f - 0.25f * back) * (1.f - 0.35f * across);
        const float bendRise   = za::clamp(0.96f - za::cos(glm::radians(0.5f * targetKnee)), 0.08f, 0.42f);
        // (terrainik) Mid-swing obstacle clearance: trace terrain under the swinging foot's current XY and smooth it
        // with velocity feedforward so it arches smoothly OVER stair risers without 1-frame vertical snaps.
        // (terrainik5) Mid-swing stair & obstacle clearance: trace under both ankle XY and leading toe (+5 u along
        // swing direction), lift early when stepping UP stairs (clearing the stair nosing before advancing over it),
        // hold high until clearing the edge when stepping DOWN, and never let the swinging foot dip below solid steps.
        const glm::vec2 stepDelta = to - g.fromRel;
        const float     stepDist  = glm::length(stepDelta);
        const glm::vec2 stepDir   = stepDist > 1e-3f ? stepDelta / stepDist : glm::vec2{b.fwd.x, b.fwd.y};
        const GroundHit midHit    = sampleFootGround(b, at, hip.z, refCenterZ);
        const GroundHit toeHit    = sampleFootGround(b, at + stepDir * 5.f, hip.z, refCenterZ);
        const float     stepDiff  = landed.z - g.fromZ;
        const float     stepClear = za::max(0.f, stepDiff) * 0.32f;
        const float peakRise = glm::mix(bendRise * leg, crouchLift * leg, crouch) + 0.1f * water.wade * b.m2w + stepClear;
        const float peakAt = glm::mix(glm::mix(0.42f, 0.35f, run), 0.62f, back);
        const float t      = s <= peakAt ? s / za::max(peakAt, 1e-3f) : (1.f - s) / za::max(1.f - peakAt, 1e-3f);
        const float arch   = t * t * t * (10.f - 15.f * t + 6.f * t * t);
        g.swingArch        = arch;
        float baseGround   = glm::mix(g.fromZ, landed.z, e);
        if (stepDiff > 2.f)
        {
            baseGround = glm::mix(g.fromZ, landed.z, smooth01(s / 0.45f));
        }
        else if (stepDiff < -2.f && (!landHit.valid || landHit.normal.z > 0.96f))
        {
            baseGround = glm::mix(g.fromZ, landed.z, smooth01((s - 0.25f) / 0.75f));
        }
        float rawMidZ = baseGround;
        if (midHit.valid)
        {
            rawMidZ = za::max(rawMidZ, midHit.z + ankleH);
        }
        if (toeHit.valid)
        {
            rawMidZ = za::max(rawMidZ, toeHit.z + ankleH);
        }
        if (!g.swingMidValid)
        {
            g.swingMidZ     = rawMidZ;
            g.swingMidValid = true;
        }
        else
        {
            const float midRate = rawMidZ > g.swingMidZ ? 38.f : 16.f;
            g.swingMidZ += (rawMidZ - g.swingMidZ) * (1.f - za::exp(-midRate * gait.dt));
        }
        const float ground      = za::max(baseGround, glm::mix(baseGround, g.swingMidZ, arch));
        const float maxAnkleZ   = hip.z - 0.38f * leg;
        ankle                   = {at.x, at.y, za::min(ground + peakRise * arch, maxAnkleZ)};
        const glm::vec3 targetN = landHit.valid ? safeNormalize(glm::mix(landHit.normal, UP, 0.5f * arch), UP) : UP;
        g.groundNormal          = safeNormalize(glm::mix(g.groundNormal, targetN, 1.f - za::exp(-12.f * gait.dt)), UP);
        keepIn(ankle); // (legs4: no wider than the hip spreads)
        // (terrainik) Keep swinging ankle at least minSwingDist from the hip so steep stairs/ramps never fold the knee
        // past ~122 deg or flip the knee hinge.
        const float minSwingDist = za::sqrt(za::max(0.f, a * a + l * l + 2.f * a * l * za::cos(glm::radians(122.f))));
        if (const glm::vec3 off = ankle - hip; crouch <= 0.05f && glm::length(off) < minSwingDist)
        {
            const float     curLen  = glm::length(off);
            const glm::vec3 pushDir = curLen > 1e-3f ? off / curLen : -UP;
            ankle                   = hip + pushDir * minSwingDist;
        }
        // (no closer to the hip than the knee folds, and crouched never far behind the hips: out along the legs' forward)
        if (const glm::vec3 off = ankle - hip; crouch > 0.05f)
        {
            const glm::vec3 legFwd3 = yawForward(legYaw);
            const float     alongF  = glm::dot(off, legFwd3);
            if (glm::length(off) < closeMost)
            {
                const float flat2 = closeMost * closeMost - off.z * off.z - za::pow(glm::dot(off, legLeft), 2.f);
                ankle += legFwd3 * za::max(0.f, za::sqrt(za::max(0.f, flat2)) - alongF);
            }
            else if (const float minBack = -0.18f * leg; crouch > 0.5f && alongF < minBack)
            {
                ankle += legFwd3 * ((minBack - alongF) * smooth01((crouch - 0.5f) / 0.5f));
            }
        }
        // The toes pushed off, coming up to clear the floor by 60% of the swing, then to the heel's landing.
        const float shortOf = za::max(0.f, toe + g.fromPitch);
        const float clear   = 5.f * (1.f - back);
        pitch               = s < 0.6f ? glm::mix(g.fromPitch, clear, smooth01(s / 0.6f)) -
                                             shortOf * za::sin(glm::pi<float>() * za::min(1.f, s / 0.4f))
                                       : glm::mix(clear, landPitch, smooth01((s - 0.6f) / 0.4f));
        yaw                 = g.fromYaw + yawDelta(legYaw, g.fromYaw) * e;
        // (flatfeetfix) Keep the pitched-down toe tip (at toe-off) or heel (at landing) cleanly above the traced floor
        // during the swing so early-swing toes never dip below the ground while arch is still small.
        const float minSwingAnkleZ = ground + footRoll(b, side, yawForward(yaw), pitch).z;
        if (ankle.z < minSwingAnkleZ)
        {
            ankle.z = za::min(minSwingAnkleZ, maxAnkleZ);
        }
    }
    // (terrainik) Smooth airborne-to-grounded ankle handoff on landing so horizontal momentum never kinks or kicks knees.
    if (gait.landBlend > 1e-3f && g.landFromValid)
    {
        ankle = glm::mix(ankle, hip + g.landFromRel, gait.landBlend);
    }
    g.pitch = pitch;
    return ankle;
}

} // namespace

namespace detail
{

void updateStance(const Body& b, const glm::vec3& stand, float dt)
{
    auto&       motionState = qvr::avatar::detail::activeMotion();
    auto&       bodyPitch   = motionState.bodyPitch;
    auto&       footSteps   = motionState.footSteps;
    auto&       gait        = motionState.gait;
    auto&       stance      = motionState.stance;
    const float bodyYaw     = glm::degrees(za::atan2(b.fwd.y, b.fwd.x));
    if (dt > 0.f)
    {
        const float change = za::abs(yawDelta(bodyYaw, stance.lastYaw));
        const float rate   = change < 20.f ? change / dt : 0.f;
        stance.yawRate += (rate - stance.yawRate) * (1.f - za::exp(-8.f * dt));
    }
    stance.lastYaw = bodyYaw;

    za::Array<glm::vec2, 2> home{};
    for (int side = 0; side < 2; side++)
    {
        home[side] = homeOf(b, stand, side);
    }

    // New, or far away (a teleport, a respawn): stand there.
    bool reset = !stance.valid;
    for (int side = 0; side < 2; side++)
    {
        reset = reset || glm::distance(stance.feet[side].pos, home[side]) > stanceResetMetres * b.m2w;
    }
    if (reset)
    {
        for (int side = 0; side < 2; side++)
        {
            stance.feet[side] = Foot{home[side], bodyYaw};
        }
        stance.follow = -1;
        stance.moving = false;
        stance.valid  = true;
        // (legs4) The walk and run cycle starts again from there too: a teleport while walking (vr_legs_test's setpos
        // from one way to the next) swung a foot from 17 m back across to under the body, kicking it up behind.
        gait.legs          = 0.f;
        gait.legsBlend     = 0.f;
        gait.terrainDrop   = 0.f;
        gait.onSlope       = 0.f;
        gait.landDip       = 0.f;
        gait.landDipTarget = 0.f;
        gait.landDipTimer  = 0.f;
        gait.landBlend     = 0.f;
        gait.wasAirborne   = false;
        gait.airFallSpeed  = 0.f;
        gait.groundGrace   = 0.f;
        gait.airVelTrail   = glm::vec3{0.f};
        for (int side = 0; side < 2; side++)
        {
            gait.feet[side].seen          = false;
            gait.feet[side].groundValid   = false;
            gait.feet[side].groundNormal  = UP;
            gait.feet[side].landFromValid = false;
        }
        return;
    }

    // Walking or in the air: under the body, easing there from where the feet stood (they go with
    // the body, their distance from where they belong shrinking).
    // (legs: the walk and run cycle's feet are its own, planted in the world: standing carries on from where they are.)
    if (newGait() && gait.legs > 0.f)
    {
        for (int side = 0; side < 2; side++)
        {
            Foot&             f = stance.feet[side];
            const Gait::Foot& g = gait.feet[side];
            f.pos               = glm::vec2{g.drawn.x, g.drawn.y};
            f.slack             = f.pos - home[side];
            f.yaw               = g.drawnYaw;
            f.step              = -1.f;
            f.lift              = 0.f;
        }
        stance.moving = true;
        stance.follow = -1;
        return;
    }
    if ((newGait() ? 0.f : gait.amount) > 0.02f || gait.air > 0.02f)
    {
        const float keep = za::exp(-10.f * dt);
        for (int side = 0; side < 2; side++)
        {
            Foot& f = stance.feet[side];
            if (!stance.moving)
            {
                f.slack = f.pos - home[side];
            }
            f.slack *= keep;
            f.pos = home[side] + f.slack;
            f.yaw += yawDelta(bodyYaw, f.yaw) * (1.f - keep);
            f.step = -1.f;
            f.lift = 0.f;
        }
        stance.moving = true;
        stance.follow = -1;
        return;
    }
    stance.moving = false;

    // A planted foot left too far behind a turn pivots round after the body (the rest waits for
    // its step).
    const float turnLimit = CLAMP(10.f, vr_body_turn_step.value, 180.f);
    const float maxLag    = za::min(turnLimit + 25.f, 180.f);
    for (Foot& f : stance.feet)
    {
        const float lag = yawDelta(bodyYaw, f.yaw);
        if (f.step < 0.f && za::abs(lag) > maxLag)
        {
            f.yaw = bodyYaw - za::copysign(maxLag, lag);
        }
    }

    // A step under way (one foot at a time) goes to where the foot belongs now.
    for (int side = 0; side < 2; side++)
    {
        Foot& f = stance.feet[side];
        if (f.step < 0.f)
        {
            continue;
        }
        // Quicker steps while turning quickly (a smooth turn), to keep up.
        const float quicken = CLAMP(1.f, 1.f + stance.yawRate / 200.f, 2.5f);
        f.step              = za::min(1.f, f.step + dt * quicken / STEP_TIME);
        const float e       = f.step * f.step * (3.f - 2.f * f.step);
        f.pos               = glm::mix(f.from, home[side], e);
        f.yaw               = f.fromYaw + yawDelta(bodyYaw, f.fromYaw) * e;
        f.lift              = za::sin(glm::pi<float>() * f.step) * STEP_LIFT;
        if (f.step >= 1.f)
        {
            f.step = -1.f;
            f.lift = 0.f;
            footSteps[side] += bodyPitch.lying < 0.5f ? 1u : 0u; // (crawl2: lying down, no steps)
            stance.follow = stance.follow == side ? -1 : 1 - side;
        }
        return;
    }

    za::Array<float, 2> turned{}, moved{};
    for (int side = 0; side < 2; side++)
    {
        turned[side] = yawDelta(bodyYaw, stance.feet[side].yaw);
        moved[side]  = glm::distance(stance.feet[side].pos, home[side]) / b.m2w;
    }

    int stepping = -1;
    if (stance.follow >= 0)
    {
        // Squaring up after the other foot's step, if there is anything to square.
        const int side = stance.follow;
        stance.follow  = -1;
        if (za::abs(turned[side]) > 5.f || moved[side] > 0.04f)
        {
            stepping = side;
        }
    }
    else if (za::max(za::abs(turned[0]), za::abs(turned[1])) > turnLimit)
    {
        stepping = turned[0] + turned[1] > 0.f ? 0 : 1; // turned left: the left foot leads
    }
    else if (za::max(moved[0], moved[1]) > STEP_DISTANCE)
    {
        stepping = moved[0] > moved[1] ? 0 : 1;
    }

    if (stepping >= 0)
    {
        Foot& f   = stance.feet[stepping];
        f.from    = f.pos;
        f.fromYaw = f.yaw;
        f.step    = 0.f;
    }
}

} // namespace detail

namespace
{

// Swimming: where the foot (the ankle) of `side` goes from the hip, the leg `reach` long (world
// units). The legs trail behind where the stick moves the player, as far as 42 degrees from hanging
// straight down (half that going backwards: the torso stays upright under the head), and kick in
// turn across that, in the plane of the body's forward and the way it goes; the knees bend through
// each kick, more treading water.
[[nodiscard]] glm::vec3 swimFoot(const Body& b, int side, const glm::vec3& hip, float reach)
{
    auto&           motionState = qvr::avatar::detail::activeMotion();
    auto&           bodyPitch   = motionState.bodyPitch;
    auto&           water       = motionState.water;
    const glm::vec3 across{water.dir.x, water.dir.y, 0.f}; // the stick's share, sideways of the body's up
    const float     len       = glm::length(across);
    const float     backwards = len > 1e-3f ? za::max(0.f, -glm::dot(across, b.fwd) / len) : 0.f;
    // The body's pitch (vr_avatar_pitch.cpp: the swimming tilt): the legs trail along the turned trunk, the stick's
    // own trail less as the trunk already lies forward (at 45 degrees, about 30 more at full stick).
    const float     pitched = CLAMP(0.f, bodyPitch.angle * bodyPitch.legs / 60.f, 1.f);
    const glm::mat3 pitch   = bodyPitchTurn(b, bodyPitch.legs);
    const glm::vec3 trail = pitch * safeNormalize(-UP * (1.f + 0.5f * za::min(0.f, water.dir.z)) -
                                                      across * (0.9f * (1.f - 0.5f * backwards) * (1.f - 0.5f * pitched)),
                                                  -UP);

    const glm::vec3 kickDir  = pitch * (b.fwd + across * 0.8f);
    const glm::vec3 kickAxis = safeNormalize(kickDir - trail * glm::dot(kickDir, trail), b.fwd);
    const float     amp      = glm::radians(6.f + 16.f * water.stick) * CLAMP(0.f, vr_body_swim_kick.value, 2.f);
    const float     phase    = water.phase + (side == 0 ? 0.f : glm::pi<float>());
    const float     angle    = amp * za::sin(phase);
    const glm::vec3 dir      = trail * za::cos(angle) + kickAxis * za::sin(angle);
    const float     bent     = 0.97f - 0.08f * (0.5f + 0.5f * za::cos(phase)) - 0.08f * (1.f - water.stick);
    return hip + dir * (reach * bent);
}

// (legs5) A person's hip spreads about 45 deg (abduction) and draws in about 25 (adduction), from the trunk's line. The
// walk's ankle is kept within spreadMostDeg of it (gaitFoot), but the knee's bend towards the legs' front, the foot's
// yaw lagging the body's in a curve and the trunk leaning into it, carried the thigh further: the circle's outer swing
// 46-51 deg, its inner one -36. Turns the knee of `side` about the hip-to-ankle line (the ankle and both bones' lengths
// unchanged) as little as keeps the thigh within these, `weight` of the way; `bend` turns with it.
constexpr float thighSpreadMost = 42.f;
constexpr float thighDrawMost   = 22.f;

void keepThighSpread(const Body&      b,
                     int              side,
                     const glm::vec3& hip,
                     const glm::vec3& ankle,
                     float            weight,
                     glm::vec3&       knee,
                     glm::vec3&       bend)
{
    const glm::vec3 line = ankle - hip;
    const float     len  = glm::length(line);
    const float     a    = glm::length(knee - hip);
    if (weight <= 1e-3f || len < 1e-3f || a < 1e-3f)
    {
        return;
    }
    const glm::vec3 axis    = line / len;
    const glm::vec3 trunkUp = glm::normalize(b.bones[Chest].pos - b.bones[Pelvis].pos + UP * 1e-4f);
    const glm::vec3 outward = side == 0 ? b.left : -b.left;
    const glm::vec3 outT    = glm::normalize(outward - trunkUp * glm::dot(outward, trunkUp) + outward * 1e-4f);
    // The knee on its circle about the line: centre c, radius r, at angle t from e1 (where it is) towards e2.
    const glm::vec3 rel = knee - hip;
    const glm::vec3 c   = axis * glm::dot(rel, axis);
    const glm::vec3 off = rel - c;
    const float     r   = glm::length(off);
    if (r < 1e-4f)
    {
        return;
    }
    const glm::vec3 e1 = off / r;
    const glm::vec3 e2 = glm::cross(axis, e1);
    // The thigh's reach out: base + amp * cos(t - t0).
    const float base = glm::dot(c, outT);
    const float p = r * glm::dot(e1, outT), q = r * glm::dot(e2, outT);
    const float amp = za::sqrt(p * p + q * q);
    const float now = base + p;
    const float hi  = a * za::sin(glm::radians(thighSpreadMost));
    const float lo  = -a * za::sin(glm::radians(thighDrawMost));
    if ((now <= hi && now >= lo) || amp < 1e-5f)
    {
        return;
    }
    const float want = now > hi ? hi : lo;
    const float t0   = za::atan2(q, p);
    const float s    = za::acos(za::clamp((want - base) / amp, -1.f, 1.f));
    // The nearer of t0 + s and t0 - s to 0 (where the knee is).
    const auto  wrap = [](float x) { return za::atan2(za::sin(x), za::cos(x)); };
    const float t1 = wrap(t0 + s), t2 = wrap(t0 - s);
    const float t = weight * (za::abs(t1) < za::abs(t2) ? t1 : t2);
    if (za::abs(t) < 1e-5f)
    {
        return;
    }
    const glm::quat turn = glm::angleAxis(t, axis);
    knee                 = hip + turn * rel;
    bend                 = turn * bend;
}

} // namespace

namespace detail
{

// Legs from the hips to the feet where they stand (updateStance) and walk (the gait), the knees
// over the toes, floating behind the body swimming (swimFoot); collapsed when not shown. `still`
// gets the thigh's rotation with the legs standing still under the body instead (the feet where
// they belong, no step, walk or water), for what the thigh carries (ThighMotion).
void solveLeg(Body& b, const glm::vec3& stand, int side, bool shown, glm::mat3& still)
{
    auto&       motionState = qvr::avatar::detail::activeMotion();
    auto&       bodyPitch   = motionState.bodyPitch;
    auto&       climbing    = motionState.climbing;
    auto&       gait        = motionState.gait;
    auto&       stance      = motionState.stance;
    auto&       water       = motionState.water;
    const Bind& bd          = bind();
    const int   thigh       = side == 0 ? ThighL : ThighR;
    const int   calf        = thigh + 1;
    const int   foot        = thigh + 2;

    Bone& t = b.bones[thigh];
    t       = Bone{};
    t.pos   = childPos(b, thigh);

    Bone& c = b.bones[calf];
    Bone& f = b.bones[foot];
    c       = Bone{};
    f       = Bone{};

    if (!shown)
    {
        for (Bone* bone : {&t, &c, &f})
        {
            bone->pos  = t.pos;
            bone->size = COLLAPSED;
        }
        still                       = t.rot;
        gait.feet[side].seen        = false; // (legs: shown again, the cycle starts from where they are then)
        gait.feet[side].groundValid = false; // (gemrev5: updateGait's drop not from a ground found before they hid)
        gait.legs                   = 0.f;
        gait.legsBlend              = 0.f;
        return;
    }

    const Foot& ft       = stance.feet[side];
    const float refFloor = gait.smoothFloorValid ? gait.smoothFloorZ : b.footFloorZ;
    const float ankleH   = bd.pos[foot].z * b.m2w;
    const float footZ    = refFloor + ankleH;
    const float a        = boneLength(thigh, calf) * b.legM2w;
    const float l        = boneLength(calf, foot) * b.legM2w;
    // legs: walking, the walk and run cycle's foot, planted in the world or swinging (gaitFoot), turned its own way.
    const bool gaitLegs = newGait() && gait.legs > 0.f;
    float      footYaw  = ft.yaw;
    glm::vec3  target{0.f};
    if (gaitLegs)
    {
        target = gaitFoot(b, stand, side, footZ, t.pos, footYaw);
    }
    else
    {
        Gait::Foot& g = gait.feet[side];
        g.swingArch   = 0.f;
        // (terrainik) Standing still on slopes/stairs: trace exact ground height & surface normal under each foot!
        const float     refCenterZ = gait.centerGroundValid ? gait.centerGroundZ : refFloor;
        const GroundHit sHit       = sampleFootGround(b, ft.pos, t.pos.z, refCenterZ);
        if (sHit.valid && gait.ikGrounded)
        {
            const float smoothRate = 1.f - za::exp(-20.f * gait.dt);
            g.groundZ      = (g.groundValid && za::abs(sHit.z - g.groundZ) < 32.f &&
                              !(sHit.brush && sHit.brush == gait.centerBrush && za::abs(sHit.z - refCenterZ) < 0.1f))
                                 ? g.groundZ + (sHit.z - g.groundZ) * smoothRate
                                 : sHit.z;
            g.groundValid  = true;
            g.groundNormal = safeNormalize(glm::mix(g.groundNormal, sHit.normal, 1.f - za::exp(-14.f * gait.dt)), UP);
        }
        else if (!gait.ikGrounded)
        {
            g.groundNormal = safeNormalize(glm::mix(g.groundNormal, UP, 1.f - za::exp(-8.f * gait.dt)), UP);
        }
        const float standAnkleZ = (g.groundValid && gait.ikGrounded ? g.groundZ : refFloor) + ankleH;
        glm::vec3   standTarget = glm::vec3{ft.pos.x, ft.pos.y, standAnkleZ + ft.lift * b.m2w} +
                                  (newGait() ? glm::vec3{0.f} : gaitOffset(b, side) + leanFeet(b));
        if (newGait() && gait.air > 1e-3f)
        {
            // (terrainik) Calm, hip-relative airborne leg pose (immune to falling-speed floor-filter lag):
            // knees gently bent (~30-42 deg), slight natural stagger, gentle velocity trail, zero knee-up spikes.
            const float legLen     = a + l;
            const float riseFactor = za::clamp(velocity().z / 280.f, -1.f, 1.f);
            const float bendDrop   = (side == 0 ? (0.85f - 0.04f * riseFactor) : (0.90f + 0.02f * riseFactor)) * legLen;
            const float stagger    = (side == 0 ? 0.08f : -0.07f) * legLen;
            glm::vec3   velTrail   = -gait.airVelTrail * 0.022f;
            if (const float vLen = glm::length(velTrail); vLen > 0.14f * legLen && vLen > 1e-4f)
            {
                velTrail *= (0.14f * legLen) / vLen;
            }
            const glm::vec3 airTarget = glm::vec3{ft.pos.x, ft.pos.y, t.pos.z - bendDrop} + b.fwd * stagger + velTrail;
            target                    = glm::mix(standTarget, airTarget, gait.air);
        }
        else
        {
            target = standTarget;
        }
        // legs2: a standing step (turning on the spot, squaring up) rolls as the walk's: the heel up as it leaves, the
        // toes up as it lands, half the walk's (a short step), flat at both ends; rolled about the ball or the heel.
        float roll = 0.f;
        if (newGait() && ft.step >= 0.f && gait.air < 0.02f)
        {
            const float s    = ft.step;
            const float most = s < 0.5f ? za::clamp(vr_body_gait_toe.value, 0.f, 60.f)
                                        : za::clamp(vr_body_gait_heel.value, 0.f, 40.f);
            roll = -0.5f * most * za::sin(glm::two_pi<float>() * s); // (the first half heel up, the second toes up)
            target += footRoll(b, side, yawForward(footYaw), roll);
            g.pitch = roll;
        }
        else if (newGait())
        {
            // (terrainik) In flight, gently point toes downward (~-14 deg); on ground, ease smoothly back to 0.
            // Never pin airborne target.z to stale world g.drawn.z (that folded knees to 140 deg on jump launch!).
            const float wantPitch = -14.f * gait.air;
            g.pitch += (wantPitch - g.pitch) * (1.f - za::exp(-12.f * gait.dt));
            if (gait.ikGrounded && gait.legsBlend > 1e-3f && g.seen)
            {
                target.z = glm::mix(target.z, g.drawn.z, gait.legsBlend);
            }
        }
        else
        {
            g.pitch = 0.f;
        }
        if (newGait() && gait.landBlend > 1e-3f && g.landFromValid)
        {
            target = glm::mix(target, t.pos + g.landFromRel, gait.landBlend);
        }
    }
    const glm::vec3 footFwd = yawForward(footYaw);
    const glm::vec3 footLeft{-footFwd.y, footFwd.x, 0.f};
    const glm::vec3 outward = side == 0 ? footLeft : -footLeft;

    // Standing still: the knee over the foot, both straight ahead.
    {
        const glm::vec2 home = homeOf(b, stand, side);
        glm::vec3       bend;
        const glm::vec3
            knee = twoBone(t.pos, {home.x, home.y, footZ}, a, l, b.fwd + (side == 0 ? b.left : -b.left) * 0.1f, b.fwd, bend);
        still = basis(knee - t.pos, bend);
    }

    // The knee points between the body's forward and the foot's (swimming, the body's). (legs3: walking, the legs'
    // forward: turned towards a diagonal's way, Gait::hipTurn, smoothly eased to 0 when standing.)
    const glm::vec3 legFwd = newGait() ? yawForward(glm::degrees(za::atan2(b.fwd.y, b.fwd.x)) + gait.hipTurn) : b.fwd;
    // (legs3, his note: crouched "knees and feet can go behind the player model completely") Crouched, up as well: the
    // hips as low as the knees, the hip-to-ankle line runs forward along the floor, and a forward-only pole has nothing
    // across it to bend towards -- the knee went down or behind. A squatter's knees are up and ahead, over the toes.
    glm::vec3   kneeDir = safeNormalize(legFwd + footFwd + UP * (0.8f * b.crouchPose), b.fwd);
    const float swim    = water.swim;
    // bodylean (vr_body_motion): walking, the legs reach a little longer than straight (the knees bend through the
    // stride instead of locking), and a foot further out than the leg reaches (a stride's ends) comes in along the
    // floor rather than hanging short of it in the air, straight-legged. Less what the other poses below take.
    const float walkLegs = b.motionShare * (1.f - swim) * (1.f - bodyPitch.lying) * (1.f - bodyPitch.sliding) *
                           (1.f - climbing.weight);
    const float kneeLong = 1.f + walkKnee() * walkLegs;
    if (const float pull = walkLegs * gait.amount; pull > 1e-3f)
    {
        const float     reach = 0.985f * (a + l) * kneeLong;
        const glm::vec3 d     = target - t.pos;
        const float     flat  = glm::length(glm::vec2{d.x, d.y});
        if (glm::length(d) > reach && flat > 1e-3f)
        {
            const float     most = za::sqrt(za::max(0.f, reach * reach - d.z * d.z));
            const glm::vec3 in   = t.pos + glm::vec3{d.x * (most / flat), d.y * (most / flat), d.z};
            if (gaitLegs && gait.feet[side].planted)
            {
                gait.pulled += glm::distance(target, in) * pull / b.m2w; // (diagnostic: vr_legs_test)
            }
            target = glm::mix(target, in, pull);
        }
    }
    if (swim > 1e-3f)
    {
        target = glm::mix(target, swimFoot(b, side, t.pos, a + l), swim);
        const glm::vec3 front = bodyPitchTurn(b, bodyPitch.legs) * b.fwd; // (the body's front, tilted: vr_avatar_pitch.cpp)
        kneeDir = safeNormalize(glm::mix(kneeDir, front, swim), b.fwd);
    }
    // Lying down (vr_prone; BodyPitch::lying): the legs straight back along the laid trunk, the feet down on the floor
    // (a little apart), the knees towards the floor; no steps.
    const float lying = bodyPitch.lying * (1.f - swim);
    if (lying > 1e-3f)
    {
        // Straight (vr_prone_leg_reach of the leg from the hip to the foot), back along the floor behind the body's
        // facing, the foot down on the floor however high the hip is (his note 2026-11-08: the legs bent, the feet up).
        const glm::mat3 pitch = bodyPitchTurn(b);
        // (The ankle vr_prone_foot_lift over the floor's: the shin and the foot rest on it, not sunk in.)
        // (liedown2: on the back, dead straight: vr_prone_leg_reach's bend lifts the knee towards the belly, the
        // ceiling face up -- 1.2 units over the hips and the feet, his "my legs are also up".)
        const float reach  = (a + l) * glm::mix(CLAMP(0.85f, vr_prone_leg_reach.value, 1.f), 1.f, backShare());
        const float spread = 0.04f * (a + l);
        // (proneroll: rolled on a side or the back, Body::lieRoll -- the feet apart across the rolled body, so on a side
        // the upper foot rests on the lower one, as high over it as the spread's rise; the knees to the belly's side.)
        const glm::vec3 apart = b.lieRoll * ((side == 0 ? b.left : -b.left) * spread);
        const float     stack = apart.z + za::abs(apart.z);
        const float     dz = CLAMP(0.f, t.pos.z - (footZ + CLAMP(0.f, vr_prone_foot_lift.value, 6.f) + stack), reach);
        const float     acrossLen = glm::length(glm::vec2{apart.x, apart.y});
        const float     along     = za::sqrt(za::max(0.f, reach * reach - dz * dz - acrossLen * acrossLen));
        glm::vec3 lie = t.pos - b.fwd * along +
                        glm::vec3{apart.x,
                                  apart.y,
                                  0.f}; // (out across the body: the foot's own yaw lengthened one leg, shortened the other)
        lie.z             = t.pos.z - dz;
        glm::vec3 lieKnee = safeNormalize(b.lieRoll * (pitch * b.fwd), -UP);
        // tpbody (his words 2026-12-01: "While lying down, legs and arms should crawl while the player is moving"): crawling
        // (crawlShare), each leg in turn drawn up along the floor, its foot towards the hip by vr_flat_crawl_knee of the
        // leg and out to its side by vr_flat_crawl_knee_out, the knee bent out to that side; the other pushed straight. The
        // left leg drawn at the crawl's 0 (the right hand reaching then: vr_flatplay.cpp crawlPose).
        if (const float crawl = crawlShare(); crawl > 1e-3f)
        {
            const float drawn = crawl * (0.5f + 0.5f * za::cos(gait.crawlPhase + (side == 0 ? 0.f : glm::pi<float>())));
            const glm::vec3 side3 = side == 0 ? b.left : -b.left;
            lie += (b.fwd * za::clamp(vr_flat_crawl_knee.value, 0.f, 0.7f) +
                    side3 * za::clamp(vr_flat_crawl_knee_out.value, 0.f, 0.5f)) *
                   (drawn * reach);
            lieKnee = safeNormalize(glm::mix(lieKnee, side3 + b.fwd * 0.3f, drawn), lieKnee);
            // crawl2 (his words 2026-12-01: "I would also like the legs to go out to the sides slightly less, I tried
            // tweaking the knee out variable but it didn't do much"): the drawn leg's spread is its knee's, the bend of
            // a leg whose foot comes towards its hip (the foot out to its side, Knee Out, bends it less: the knee stays
            // put). So the knee comes in to vr_flat_crawl_knee_width of how far out it bends, at the same height (the
            // hip is a few units over the floor: no room to bend it down), the thigh its length further back, the shin
            // on towards the foot.
            const float width = glm::mix(1.f, za::clamp(vr_flat_crawl_knee_width.value, 0.2f, 1.f), crawl);
            if (width < 0.999f)
            {
                glm::vec3       bent;
                const glm::vec3 rel = twoBone(t.pos, lie, a, l, lieKnee + outward * 0.1f, lieKnee, bent) - t.pos;
                const float     out = glm::dot(rel, side3);
                if (out > 0.f)
                {
                    const float     outIn = out * width;
                    const float     back  = za::sqrt(za::max(0.f, a * a - outIn * outIn - rel.z * rel.z));
                    const glm::vec3 knee  = t.pos + b.fwd * za::copysign(back, glm::dot(rel, b.fwd)) + side3 * outIn +
                                            UP * rel.z;
                    lie                   = knee + safeNormalize(lie - knee, -b.fwd) * l;
                    const glm::vec3 axis  = safeNormalize(lie - t.pos, -b.fwd);
                    lieKnee = safeNormalize((knee - t.pos) - axis * glm::dot(knee - t.pos, axis), lieKnee);
                }
            }
        }
        target  = glm::mix(target, lie, lying);
        kneeDir = safeNormalize(glm::mix(kneeDir, lieKnee, lying), b.fwd);
    }
    // Climbing: to its foothold or hanging (updateClimbing), the knee towards the face and a little out (hanging, a
    // little forward).
    const float      climbW = climbing.weight;
    const ClimbFoot& cf     = climbing.feet[side];
    // Sliding (flat-screen play, BodyPitch::sliding): the legs out in front along the floor, the feet down on it a
    // little apart, the knees up a little; no steps.
    const float sliding = bodyPitch.sliding * (1.f - swim);
    if (sliding > 1e-3f)
    {
        // vr_flat_slide_leg_reach of the leg from the hip to the foot on the floor (his note 2026-11-08: straighter).
        // One leg's knee bent up (vr_flat_slide_knee_leg's, its foot drawn in vr_flat_slide_knee_bend of the leg's
        // length: his note 2026-11-10, "a bit too tidy/perfect ... slightly bend one of the knees up").
        const bool  bent   = side == (vr_flat_slide_knee_leg.value != 0.f ? 1 : 0);
        const float drawIn = bent ? CLAMP(0.f, vr_flat_slide_knee_bend.value, 0.6f) : 0.f;
        const float reach  = (a + l) * (CLAMP(0.85f, vr_flat_slide_leg_reach.value, 1.f) - drawIn);
        const float spread = 0.06f * (a + l);
        const float dz     = CLAMP(0.f, t.pos.z - footZ, reach);
        const float along  = za::sqrt(za::max(0.f, reach * reach - dz * dz - spread * spread));
        glm::vec3   out    = t.pos + b.fwd * along + (side == 0 ? b.left : -b.left) * spread;
        out.z              = t.pos.z - dz;
        target             = glm::mix(target, out, sliding);
        kneeDir            = safeNormalize(glm::mix(kneeDir, UP + b.fwd * 0.3f, sliding), b.fwd);
    }
    if (climbW > 1e-3f)
    {
        target               = glm::mix(target, cf.now, climbW);
        const glm::vec3 out  = climbOutward(side);
        const glm::vec3 pole = cf.held ? climbing.in + out * 0.35f + UP * 0.15f
                                       : climbing.in * 0.6f + b.fwd * 0.4f + out * 0.1f;
        kneeDir              = safeNormalize(glm::mix(kneeDir, safeNormalize(pole, b.fwd), climbW), b.fwd);
    }
    // Body tracking's generated legs (vr_bodytrack_legs), less what climbing and swimming take, and (vr_bodytrack_legs_walk)
    // what the walk, the run and the air take: moving, the gait drives the legs; standing still, the tracked legs show.
    const auto trackedFoot = bodytrack::leg(side,
                                            t.pos,
                                            a,
                                            l,
                                            footZ,
                                            (posingOther() ? 0.f : 1.f) * (1.f - climbW) * (1.f - swim) *
                                                (1.f - lying) * (1.f - sliding),
                                            za::max(gait.amount, gait.air),
                                            posedFlat(),
                                            target,
                                            kneeDir);
    // The front kick's leg (flat-screen play, vr_flatkick.cpp): chambered, out at the torso height, back, over all of
    // the above. Every body's, from its player's body action (flatanimsync: yours from your seat's, another's from his
    // avatar's; bodyaction::posingOther): never gated on whose body it is (qvr_checks pose_sync).
    // (flatkick2: the kicking leg's thigh and shin may stretch alike to reach, up to vr_flat_kick_stretch.)
    float kickStretch = 1.f;
    // (sweepkick: crouched, the leg sweep's instead: the leg out on its arc near the floor, the other foot back and out.)
    const bool sweeping = flatlegsweep::leg(side, t.pos, a, l, b.fwd, b.left, target, kneeDir, kickStretch);
    bool       kicking  = sweeping || flatkick::leg(side, t.pos, a, l, target, kneeDir, kickStretch);
    // (walljump: a wall jump's foot out to the wall and pushing off it, flat and headset alike)
    const bool wallKick = !kicking && walljump::leg(side, t.pos, a, l, target, kneeDir, kickStretch);
    kicking             = kicking || wallKick;
    // (vrbody) A body hung from a headset cannot ride down to lower ground (groundDrop: its trunk stays on the head):
    // standing or walking over it (a slope under the box's middle, a lower step), its leg stretches up to
    // headsetLegReach of its length towards a foot's place past its reach, as a kick's leg does.
    float reachLong = 1.f;
    if (!kicking && !posedFlat() && gait.ikGrounded && swim < 0.05f && lying < 0.05f && sliding < 0.05f && climbW < 0.05f)
    {
        reachLong = za::clamp(glm::length(target - t.pos) / za::max((a + l) * kneeLong, 1e-3f), 1.f, 1.f + headsetLegReach);
    }
    // Let an extended tracked ankle take both bones and their meshes
    // beyond bind length. Do not stack this with terrain or gait stretch.
    if (!kicking && trackedFoot.stretch > 1.f)
    {
        const float need = glm::length(target - t.pos) / za::max((a + l) * kneeLong, 1e-3f);
        reachLong        = za::max(reachLong, za::min(need, trackedFoot.stretch / kneeLong));
    }
    const float legLong  = kicking ? 1.f : kneeLong * reachLong; // (a kick's own stretch instead)
    const float thighNow = a * kickStretch * legLong;
    const float shinNow  = l * kickStretch * legLong;

    // (terrainik) Hip-relative ankle & knee-angle slew limiter: runs during swings, landings, airborne, and
    // slope/stair transitions (never dragging a world-locked planted stance foot on flat ground), guaranteeing zero
    // single-frame knee/ankle snaps across discrete stair risers, steep ramp lips, or momentum landings.
    if (trackedFoot.tracking < 0.5f && newGait() && !kicking && swim < 0.05f && lying < 0.05f && sliding < 0.05f &&
        climbW < 0.05f && gait.feet[side].seen && gait.dt > 0.f && gait.dt < 0.1f &&
        glm::distance(t.pos, gait.feet[side].drawnHip) < 1.2f * (a + l))
    {
        const glm::vec3 prevRel       = gait.feet[side].drawn - gait.feet[side].drawnHip;
        glm::vec3       wantRel       = target - t.pos;
        const bool      plantedStance = gaitLegs && gait.feet[side].planted && gait.landBlend <= 0.05f;
        if (!plantedStance)
        {
            const glm::vec3 diff    = wantRel - prevRel;
            const float     step    = glm::length(diff);
            const float     maxStep = 8.5f * (a + l) * gait.dt;
            if (step > maxStep && step > 1e-4f)
            {
                wantRel = prevRel + diff * (maxStep / step);
            }
        }
        const auto kneeOf = [&](float d)
        {
            const float c = za::clamp((d * d - thighNow * thighNow - shinNow * shinNow) /
                                          za::max(2.f * thighNow * shinNow, 1e-4f),
                                      -1.f,
                                      1.f);
            return glm::degrees(za::acos(c));
        };
        const float prevK = kneeOf(glm::length(prevRel));
        const float wantK = kneeOf(glm::length(wantRel));
        // (vrlegsfix) Allow normal planted-stance knee flexion on flat ground (~<=18 deg/frame) without dragging the
        // locked foot, while still capping large discrete stair-step knee snaps (>=21 deg/frame).
        const float maxK    = (plantedStance ? 1500.f : 1150.f) * gait.dt;
        const float dk      = wantK - prevK;
        const float wantLen = glm::length(wantRel);
        if (za::abs(dk) > maxK && wantLen > 1e-4f)
        {
            const float clampedK = za::clamp(prevK + za::copysign(maxK, dk), 0.f, 160.f);
            const float newLen   = za::sqrt(za::max(0.f,
                                                    thighNow * thighNow + shinNow * shinNow +
                                                        2.f * thighNow * shinNow * za::cos(glm::radians(clampedK))));
            wantRel *= newLen / wantLen;
        }
        target = t.pos + wantRel;
    }

    glm::vec3 bend;
    glm::vec3 knee = twoBone(t.pos, target, thighNow, shinNow, kneeDir + outward * 0.1f, kneeDir, bend);
    if (newGait() && gait.legsBlend > 1e-3f && !kicking)
    {
        keepThighSpread(b, side, t.pos, target, walkLegs * gait.amount * gait.legsBlend, knee, bend); // (legs5)
    }
    t.rot = basis(knee - t.pos, bend);

    c.pos                   = knee;
    const glm::vec3 shinDir = safeNormalize(target - knee, -UP);
    c.rot                   = basis(shinDir, bend);

    // The foot keeps its bind direction, turned to its own yaw; swimming, the toes point along the
    // shin, the top of the foot towards the knee's front.
    const glm::vec3 toe = bd.toe[side] - bd.pos[foot];
    f.pos               = knee + shinDir * shinNow;
    // Drawn along the bone, the mesh's thigh and shin lengthen with the chain: with a kick's or a reach's stretch, and
    // (legknee) with the leg fit (legM2w), whose whole difference the few cm of cloth at the knee took otherwise.
    t.stretch = c.stretch = b.legM2w / za::max(b.m2w, 1e-3f) * (kicking ? kickStretch : legLong);
    if (kicking)
    {
        if (sweeping)
        {
            flatlegsweep::legPosed(side, t.pos, knee, f.pos, a, l);
        }
        else if (!wallKick)
        {
            flatkick::legPosed(side, t.pos, knee, f.pos, a, l);
        }
        else
        {
            walljump::footPosed(side, f.pos); // (walljumpdust: the puff of dust at this foot's sole)
        }
    }
    f.rot = basis(footFwd * toe.x + footLeft * toe.y + UP * toe.z, UP);
    // (terrainik) Align each planted/standing foot sole to the traced terrain surface normal (faded during mid-swing
    // and special poses), then layer heel-to-toe gait pitch cleanly on top.
    glm::vec3   surfUp  = UP;
    glm::vec3   surfFwd = footFwd;
    const float alignW  = (1.f - gait.air) * (1.f - swim) * (1.f - lying) * (1.f - sliding) * (1.f - climbW) *
                          (1.f - 0.65f * gait.feet[side].swingArch);
    if (alignW > 1e-3f)
    {
        const glm::vec3 n         = safeNormalize(gait.feet[side].groundNormal, UP);
        const glm::vec3 crossAxis = glm::cross(UP, n);
        if (const float sinA = glm::length(crossAxis); sinA > 1e-4f)
        {
            const float     angle    = za::min(glm::radians(45.f), za::atan2(sinA, za::max(0.f, n.z))) * alignW;
            const glm::mat3 surfTilt = glm::mat3_cast(glm::angleAxis(angle, crossAxis / sinA));
            f.rot                    = surfTilt * f.rot;
            surfUp                   = surfTilt * UP;
            surfFwd                  = surfTilt * footFwd;
        }
    }
    if (gait.feet[side].pitch != 0.f) // (legs2: the walk's, or a standing step's)
    {
        // legs: rolled heel to toe (toes up: about the foot's own left-right line, the toes towards surface up).
        f.rot = glm::mat3_cast(glm::angleAxis(glm::radians(gait.feet[side].pitch), glm::cross(surfFwd, surfUp))) * f.rot;
    }
    // (vrbody) A headset body's standing foot still short of its ground with the leg at its longest: the toes point
    // down to it, as a foot reaching for lower ground does (up to headsetToeDown degrees; the toes touch what the ankle
    // cannot).
    if (!posedFlat() && alignW > 0.5f && gait.ikGrounded && gait.feet[side].groundValid &&
        (!gaitLegs || gait.feet[side].planted))
    {
        const float hang   = f.pos.z - ankleH - gait.feet[side].groundZ - headsetToeSlack;
        const float toeLen = glm::length(toe) * b.m2w;
        if (hang > 0.f && toeLen > 1e-3f)
        {
            const float down = za::min(glm::radians(headsetToeDown), za::asin(za::min(1.f, hang / toeLen))) *
                               za::clamp((reachLong - 1.f) / headsetLegReach, 0.f, 1.f);
            f.rot            = glm::mat3_cast(glm::angleAxis(-down, glm::cross(surfFwd, surfUp))) * f.rot;
        }
    }
    if (!kicking && trackedFoot.weight > 0.f)
    {
        const glm::vec3 left = glm::cross(trackedFoot.up, trackedFoot.forward);
        const glm::mat3 turned = basis(trackedFoot.forward * toe.x + left * toe.y + trackedFoot.up * toe.z, trackedFoot.up);
        f.rot = glm::mat3_cast(glm::slerp(glm::quat_cast(f.rot), glm::quat_cast(turned), trackedFoot.weight));
    }
    if (swim > 1e-3f)
    {
        const glm::mat3 pointed = basis(shinDir + bend * 0.35f, bend);
        f.rot                   = glm::mat3_cast(glm::slerp(glm::quat_cast(f.rot), glm::quat_cast(pointed), swim));
    }
    if (sliding > 1e-3f)
    {
        // Sliding: the toes up and ahead, the soles forward (feet first).
        // Then both rolled vr_flat_slide_foot_roll degrees to the right about the slide's way (his note 2026-11-10:
        // "roll the feet a bit to the right"; + about the body's forward tips the toes from up toward his right).
        const glm::mat3 pointed = basis(safeNormalize(shinDir + UP * 0.9f, UP), bend);
        const glm::mat3 rolled  = glm::mat3_cast(
                                      glm::angleAxis(glm::radians(CLAMP(-60.f, vr_flat_slide_foot_roll.value, 60.f)), b.fwd)) *
                                  pointed;
        f.rot                   = glm::mat3_cast(glm::slerp(glm::quat_cast(f.rot), glm::quat_cast(rolled), sliding));
    }
    if (lying > 1e-3f)
    {
        // Lying down: the toes along the shin, the top of the foot to the floor's side away from the knee's bend.
        const glm::mat3 pointed = basis(shinDir + bend * 0.35f, bend);
        f.rot                   = glm::mat3_cast(glm::slerp(glm::quat_cast(f.rot), glm::quat_cast(pointed), lying));
    }
    if (climbW > 1e-3f)
    {
        // On a hold: flat, the toes into the face; hanging: the toes half pointed along the shin.
        const glm::vec3 cFwd = cf.fwd;
        const glm::vec3 cLeft{-cFwd.y, cFwd.x, 0.f};
        const glm::mat3 held     = basis(cFwd * toe.x + cLeft * toe.y + UP * toe.z, UP);
        const glm::mat3 hanging  = basis(safeNormalize(climbing.in + shinDir, climbing.in) + bend * 0.2f, bend);
        const glm::mat3 climbRot = glm::mat3_cast(glm::slerp(glm::quat_cast(hanging), glm::quat_cast(held), cf.flat));
        f.rot                    = glm::mat3_cast(glm::slerp(glm::quat_cast(f.rot), glm::quat_cast(climbRot), climbW));
    }
    glm::vec3 kickToes;
    if (const float kickShare = sweeping   ? flatlegsweep::footToes(side, shinDir, kickToes)
                                : wallKick ? walljump::footToes(side, kickToes)
                                : kicking  ? flatkick::footToes(side, shinDir, kickToes)
                                           : 0.f;
        kickShare > 0.f)
    {
        // The kicking foot: the sole to the target, the toes up.
        glm::mat3 kicked = basis(kickToes, bend);
        flatkick::footTurn(side, toe, c.rot, kicked); // (jumpkick: a jumping kick's own foot turn, the heel in; stomp2: a stomp's)
        f.rot = glm::mat3_cast(glm::slerp(glm::quat_cast(f.rot), glm::quat_cast(kicked), kickShare));
    }
    if (kicking && !sweeping && !wallKick)
    {
        flatkick::footPosed(side, toe, c.rot, f.rot, f.pos); // (stomp2: the stomping foot as drawn: the test, the debug's axes)
    }
    // legs: where the ankle was drawn, where the walk and run cycle's next swing or start takes it from.
    Gait::Foot& drawn = gait.feet[side];
    drawn.drawn       = f.pos;
    drawn.drawnHip    = t.pos;
    drawn.drawnYaw    = footYaw;
    drawn.seen        = true;
}

} // namespace detail

WalkState walkState()
{
    auto&     motionState = qvr::avatar::detail::activeMotion();
    auto&     climbing    = motionState.climbing;
    auto&     gait        = motionState.gait;
    auto&     water       = motionState.water;
    WalkState w;
    w.onFeet      = gait.air < 0.5f && water.swim < 0.5f && climbing.weight < 0.5f;
    w.walking     = gait.amount > 0.5f;
    const float u = za::fmod(gait.phase / glm::two_pi<float>(), 1.f);
    w.planted[0]  = u < 0.5f;
    w.planted[1]  = u >= 0.5f;
    w.stride      = gait.stride;
    if (newGait() && gait.legs > 0.f)
    {
        // legs: the walk and run cycle's own (both planted walking between steps, neither in a run's flight)
        w.walking    = true;
        w.planted[0] = gait.feet[0].planted;
        w.planted[1] = gait.feet[1].planted;
        w.stride     = gait.stepLen;
    }
    w.dir = gait.dir;
    return w;
}

} // namespace qvr::avatar
