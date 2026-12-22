// vr_avatar_pitch.cpp -- the body's pitch (vr_avatar_internal.hpp, BodyPitch): one pose state that turns the trunk
// forward about the top of the neck, eased both ways; solveTorso (vr_avatar.cpp) applies it, the swimming legs
// (vr_avatar_legs.cpp, swimFoot) trail along it. Its first source is swimming: fully under water (Quake's
// waterlevel 3) and not standing on the bottom, the trunk tips forward vr_body_swim_tilt_angle degrees, the legs
// trailing behind and up (archive/ROUND24.md, "Swimming tilt"). Close to a ledge you can climb out of the water at (the
// ledge map, vr_ledges.hpp: a lip with water in the drop below it and its top above the water), it straightens again,
// so that the legs are already under the body when the hands take the ledge (the climbing feet, vr_avatar_climb.cpp,
// step onto the wall from there). VR and flat-screen play pose the body through the same avatar::pose, so both tilt.
//
// Lying down (vr_prone; archive/ROUND24.md, "Lying down and crawling") is the second source: while the server has the
// local player lying down (vr_hull.cpp: his eyes under vr_prone_eye, his box low) the target turns the trunk until the
// hips rest vr_prone_hip_floor over the floor (pronePitchTarget; at most vr_prone_body_angle), eased over
// vr_prone_body_time; the same pivot (the head stays where the headset or the flat-screen eye is). BodyPitch::lying,
// its share, straightens the crouched trunk (solveTorso) and lays the legs on the floor behind (solveLeg); the arms
// follow the controllers from wherever the turned chest puts the shoulders.

#include "vr_local_motion.hpp"
#include "vr_map_resources.hpp"
#include "vr_mem.hpp"
#include "q_types.h"
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "vr_climb.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "vr_hands.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatmove.hpp"
#include "vr_geom.hpp"
#include "vr_hull.hpp"
#include "vr_ledges.hpp"
#include <stdio.h>
#include "vr_testkit.hpp"
#include "vr_proneroll.hpp"
#include "vr_seat.hpp"
#include "vr_slide.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Sin.hpp"


namespace qvr::avatar
{

namespace detail
{

// A critically damped spring towards `target` (the exact step: no overshoot, any dt): `angle` and its `rate` both
// continuous, so a target that jumps (under water, out again, a ledge come close) starts and stops the turn smoothly.
// `easeTime`: seconds to cover 95% of a step.
void easePitch(float& angle, float& rate, float target, float easeTime, float dt)
{
    geom::easeCritical(angle, rate, target, za::max(0.05f, easeTime), dt);
}

float swimPitchTarget(const SwimPitchIn& in)
{
    if (!in.on || in.waterlevel < 3 || in.onGround)
    {
        return 0.f;
    }
    float share = 1.f;
    if (in.ledgeRange > 0.f && in.ledgeDist >= 0.f)
    {
        // Upright within a third of the range, all of the tilt from its end.
        share = geom::smoothstep(in.ledgeRange * 0.35f, in.ledgeRange, in.ledgeDist);
    }
    return CLAMP(0.f, in.angle, 80.f) * share * (1.f - CLAMP(0.f, in.climb, 1.f));
}

void easeGearUpright(BodyPitch& p, bool on, float dt)
{
    const float target = on ? 1.f : 0.f;
    const float time   = on ? vr_gear_swim_upright_in.value : vr_gear_swim_upright_out.value;
    if (time <= 0.f)
    {
        p.gearUpright     = target;
        p.gearUprightRate = 0.f;
        return;
    }
    geom::easeCritical(p.gearUpright, p.gearUprightRate, target, CLAMP(0.05f, time, 3.f), dt);
    if (za::abs(p.gearUpright - target) < 1e-4f && za::abs(p.gearUprightRate) < 1e-3f)
    {
        p.gearUpright     = target; // settled: exactly there
        p.gearUprightRate = 0.f;
    }
    p.gearUpright = CLAMP(0.f, p.gearUpright, 1.f);
}

float pronePitchTarget(float most, float drop, float torso, float torsoBack)
{
    const float cap = CLAMP(0.f, most, 100.f);
    if (torso <= 1.f || cap <= 0.f)
    {
        return cap;
    }
    // The straight trunk hangs from the neck's top: the pelvis `torso` under it and `torsoBack` behind. Turned forward
    // by a about the body's left, the pelvis comes torsoBack sin a - torso cos a above the neck (Ry: z' = -x sin a + z
    // cos a); that is -drop at a = phi + asin(-drop / r), phi = atan2(torso, torsoBack). (Until 2026-11-08 the target
    // went past 90 as the eyes stood higher, which lifted the hips off the floor: the body floated, his note.)
    const float r   = za::sqrt(torso * torso + torsoBack * torsoBack);
    const float phi = glm::atan(torso, torsoBack);
    const float a   = glm::degrees(phi + za::asin(CLAMP(-1.f, -drop / r, 1.f)));
    return CLAMP(0.f, a, cap);
}

float slidePitchTarget(float most, float drop, float torso, float torsoBack)
{
    const float cap = CLAMP(0.f, most, 80.f);
    if (torso <= 1.f || cap <= 0.f)
    {
        return cap;
    }
    // Leant back by b (the pitch -b), the pelvis comes -(torsoBack sin b + torso cos b) = -r cos(b - psi) under the
    // neck, psi = atan2(torsoBack, torso): lowest at b = psi, rising past it; -drop at b = psi + acos(drop / r). (Until
    // 2026-11-08 the lean was vr_flat_slide_body_angle itself: at his 80 the hips rose to the neck's height, the legs
    // reaching down to the floor, the whole body floating: his note.)
    const float r   = za::sqrt(torso * torso + torsoBack * torsoBack);
    const float psi = glm::atan(torsoBack, torso);
    const float b   = glm::degrees(psi + glm::acos(CLAMP(-1.f, drop / r, 1.f)));
    return CLAMP(0.f, b, cap);
}

} // namespace detail

namespace
{

using namespace detail;

constexpr float LEDGE_WATER_BELOW = 40.f; // units under the lip the water may start (higher, the top is out of reach)

[[nodiscard]] bool liquidAt(const glm::vec3& p)
{
    if (!cl.worldmodel)
    {
        return false;
    }
    return worldtrace::compiledLiquid(cl.worldmodel, p) != 0;
}
struct ExitScratch
{
    za::Vector<int> edges;
    auto            members()
    {
        return mem::list(edges);
    }
};
// seat-shared: one non-recursive lookup, reused on the main thread.
mem::Scratch<ExitScratch> exits{"avatar exits"};


// The nearest ledge of the world's ledge map (units from `head`, within `range`) you can climb out of the water at: its
// top out of the water, water in the drop in front of it no more than LEDGE_WATER_BELOW under the lip. -1: none.
[[nodiscard]] float nearestExitLedge(const glm::vec3& head, float range, glm::vec3* at = nullptr, glm::vec3* out = nullptr)
{
    if (range <= 0.f)
    {
        return -1.f;
    }
    const ledges::Map* m = ledges::of(mapresources::world());
    if (!m)
    {
        return -1.f;
    }
    auto& near = exits.edges;
    near.clear();
    m->nearby(head - glm::vec3{range}, head + glm::vec3{range}, near);
    float best = -1.f;
    for (const int i : near)
    {
        const ledges::Edge& e   = m->edges[static_cast<za::SizeT>(i)];
        const float         t   = CLAMP(0.f, glm::dot(head - e.a, e.dir), e.len);
        const glm::vec3     lip = e.point(t);
        const float         d   = glm::distance(head, lip);
        if (d > range || (best >= 0.f && d >= best) || ledges::carvedAway(*m, lip))
        {
            continue;
        }
        const ledges::Sample& sm = m->sampleAt(e, t);
        if (liquidAt(lip + UP * 2.f - e.out * 2.f))
        {
            continue; // the top is under water: no way out there
        }
        const glm::vec3 drop  = lip + e.out * (sm.dropOut + 4.f);
        bool            water = false;
        // NOLINTNEXTLINE(bugprone-float-loop-counter): exact: k/16 start and step, no drift
        for (float below = 8.f; below <= LEDGE_WATER_BELOW && !water; below += 16.f)
        {
            water = liquidAt(drop - UP * below);
        }
        if (water)
        {
            best = d;
            if (at)
            {
                *at = lip;
                if (out)
                {
                    *out = e.out;
                }
            }
        }
    }
    return best;
}

void bodyPitch_f()
{
    auto&            bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    const BodyPitch& p         = bodyPitch;
    Con_Printf(
        "body_pitch: angle %.2f target %.2f rate %.2f source %s waterlevel %d ground %d ledge %.1f frames %u "
        "lying %.2f\n",
        p.angle,
        p.target,
        p.rate,
        p.source == PitchSource::Swim     ? "swim"
        : p.source == PitchSource::Prone  ? "prone"
        : p.source == PitchSource::Slide  ? "slide"
        : p.source == PitchSource::Mantle ? "mantle"
                                          : "none",
        p.waterlevel,
        p.onGround ? 1 : 0,
        p.ledgeDist,
        p.updates,
        p.lying);
    // vr_body_pitch <range>: also the nearest ledge out of the water within that many units of the eyes (finding one).
    if (Cmd_Argc() >= 2)
    {
        const float     range = CLAMP(0.f, static_cast<float>(Q_atof(Cmd_Argv(1))), 4096.f);
        const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
        glm::vec3       at{0.f};
        glm::vec3       out{0.f};
        const float     d = nearestExitLedge(eye, range, &at, &out);
        Con_Printf("body_pitch: exit ledge within %.0f: %s %.0f %.0f %.0f (%.0f units), towards the water %.2f %.2f\n",
                   range,
                   d >= 0.f ? "at" : "none",
                   at.x,
                   at.y,
                   at.z,
                   d,
                   out.x,
                   out.y);
    }
}

// vr_body_pitch_test: the pose's angle states through the ease and the swimming source, at 72 frames a second (the
// headset's, the fixed frames'): out of the water, half in, under, on the bottom, by a ledge, holding on, turned off,
// out again; each start and stop smooth (no frame's turn larger than the fastest the spring makes, the first frame
// after a change hardly moving). Prints "body_pitch_test: N passed, M failed".
void bodyPitchTest_f()
{
    constexpr const char* NAME  = "body_pitch_test";
    constexpr float       DT    = 1.f / 72.f;
    constexpr float       ANGLE = 45.f, EASE = 0.8f, RANGE = 64.f;
    testkit::Tally        t;
    char                  what[256];
    float                 angle = 0.f, rate = 0.f, maxStep = 0.f, firstStep = 0.f, lowest = 0.f;
    const auto            run = [&](const SwimPitchIn& in, float seconds)
    {
        maxStep          = 0.f;
        lowest           = angle;
        const int frames = static_cast<int>(seconds * 72.f + 0.5f);
        for (int f = 0; f < frames; f++)
        {
            const float before = angle;
            easePitch(angle, rate, swimPitchTarget(in), EASE, DT);
            const float step = za::abs(angle - before);
            maxStep          = za::max(maxStep, step);
            lowest           = za::min(lowest, angle);
            if (f == 0)
            {
                firstStep = step;
            }
        }
    };
    const auto check = [&](bool ok, const char* fmt, auto... args)
    {
        snprintf(what, sizeof(what), fmt, args...);
        if (t.check(ok, NAME, what))
        {
            Con_Printf("%s: PASS %s\n", NAME, what);
        }
    };
    // The fastest a 45-degree step turns at 72 Hz: its peak rate is 45 omega / e (omega 4.74 / EASE), a frame of it.
    const float fastest = ANGLE * (4.74f / EASE) / 2.71828f * DT * 1.05f;
    SwimPitchIn in;
    in.on         = true;
    in.angle      = ANGLE;
    in.ledgeRange = RANGE;

    in.waterlevel = 0;
    run(in, 2.f);
    check(angle == 0.f, "dry: angle %.3f (0)", angle);
    in.waterlevel = 2;
    run(in, 2.f);
    check(angle == 0.f, "half under (waterlevel 2): angle %.3f (0)", angle);

    in.waterlevel = 3;
    run(in, EASE);
    check(angle >= 0.94f * ANGLE && angle <= ANGLE + 0.01f, "under: after the ease time %.3f (95%% of %.0f)", angle, ANGLE);
    check(firstStep < 0.25f, "under: the first frame turns %.4f (a smooth start, < 0.25)", firstStep);
    check(maxStep <= fastest, "under: largest frame step %.3f (<= %.3f)", maxStep, fastest);
    run(in, 2.f);
    check(za::abs(angle - ANGLE) < 0.05f, "swimming: angle %.3f (%.0f)", angle, ANGLE);

    in.ledgeDist = 0.2f * RANGE;
    run(in, 2.f * EASE);
    check(angle < 0.5f && lowest > -0.5f,
          "by a ledge (%.0f units): angle %.3f, lowest %.3f (upright, no overshoot)",
          in.ledgeDist,
          angle,
          lowest);
    in.ledgeDist = 0.675f * RANGE;
    run(in, 3.f * EASE);
    check(za::abs(angle - 0.5f * ANGLE) < 1.f,
          "half the ledge range (%.0f units): angle %.3f (about %.1f)",
          in.ledgeDist,
          angle,
          0.5f * ANGLE);
    in.ledgeDist = 2.f * RANGE;
    run(in, 3.f * EASE);
    check(za::abs(angle - ANGLE) < 0.1f, "past the ledge range: angle %.3f (%.0f)", angle, ANGLE);
    in.ledgeDist = -1.f;

    in.climb = 1.f;
    run(in, 3.f * EASE);
    check(angle < 0.1f, "holding on (climbing): angle %.3f (0)", angle);
    in.climb = 0.f;
    run(in, 3.f * EASE);
    in.onGround = true;
    run(in, 3.f * EASE);
    check(angle < 0.1f, "under, standing on the bottom: angle %.3f (0)", angle);
    in.onGround = false;
    run(in, 3.f * EASE);
    in.on = false;
    run(in, 3.f * EASE);
    check(angle < 0.1f, "turned off: angle %.3f (0)", angle);
    in.on = true;
    run(in, 3.f * EASE);

    in.waterlevel = 2;
    run(in, EASE);
    check(angle <= 0.06f * ANGLE && lowest > -0.5f, "out to waterlevel 2: after the ease time %.3f, lowest %.3f", angle, lowest);
    check(firstStep < 0.25f, "out: the first frame turns %.4f (a smooth start, < 0.25)", firstStep);
    check(maxStep <= fastest, "out: largest frame step %.3f (<= %.3f)", maxStep, fastest);
    // In and out every half second (bobbing at the surface): never past the angle, never below upright.
    float highest = angle;
    for (int i = 0; i < 6; i++)
    {
        in.waterlevel = i % 2 == 0 ? 3 : 2;
        run(in, 0.5f);
        highest = za::max(highest, angle);
        check(maxStep <= fastest && lowest > -0.5f, "bobbing %d: largest step %.3f, lowest %.3f", i, maxStep, lowest);
    }
    check(highest <= ANGLE + 0.01f, "bobbing: highest %.3f (<= %.0f)", highest, ANGLE);

    // Lying down (vr_prone): the neck's top as high as the hips should rest, flat 90; higher, propped up (the trunk
    // slopes down to the hips on the floor: less than 90); never past the most; off at 0; and the ease down to it and
    // back up as smooth as the swimming one's.
    const float flatT    = pronePitchTarget(90.f, 0.f, 20.f, 0.f);
    const float proppedT = pronePitchTarget(90.f, 10.f, 20.f, 0.f);
    const float backT    = pronePitchTarget(100.f, 0.f, 20.f, 2.f);
    check(za::abs(flatT - 90.f) < 0.01f, "lying flat: target %.2f (90)", flatT);
    check(za::abs(proppedT - 60.f) < 0.01f,
          "propped up (the neck 10 over the hips' place, a 20 trunk): target %.2f (60)",
          proppedT);
    check(za::abs(backT - (90.f - glm::degrees(za::asin(2.f / za::sqrt(404.f))))) < 0.01f,
          "the pelvis behind the neck: target %.2f (a little short of 90, level)",
          backT);
    const float cappedT = pronePitchTarget(45.f, 0.f, 20.f, 0.f);
    check(za::abs(cappedT - 45.f) < 0.01f, "capped by vr_prone_body_angle: target %.2f (45)", cappedT);
    const float offT = pronePitchTarget(0.f, 10.f, 20.f, 0.f);
    check(offT == 0.f, "lying down's angle 0: target %.2f (0)", offT);
    angle = rate     = 0.f;
    const auto runTo = [&](float target, float seconds)
    {
        maxStep          = 0.f;
        const int frames = static_cast<int>(seconds * 72.f + 0.5f);
        for (int f = 0; f < frames; f++)
        {
            const float before = angle;
            easePitch(angle, rate, target, 0.6f, DT);
            maxStep = za::max(maxStep, za::abs(angle - before));
            if (f == 0)
            {
                firstStep = za::abs(angle - before);
            }
        }
    };
    const float fastestProne = proppedT * (4.74f / 0.6f) / 2.71828f * DT * 1.05f;
    runTo(proppedT, 0.6f);
    check(angle >= 0.94f * proppedT && angle <= proppedT + 0.01f, "lying down: after 0.6 s %.2f (95%% of %.2f)", angle, proppedT);
    // (The first frame's turn from rest: about the target times (omega dt)^2 / 2, 0.64 here; a smooth start is under a
    // quarter of the fastest frame's.)
    check(firstStep < 0.25f * fastestProne && maxStep <= fastestProne,
          "lying down: first step %.3f (< %.3f, a smooth start), largest %.3f (<= %.3f)",
          firstStep,
          0.25f * fastestProne,
          maxStep,
          fastestProne);
    runTo(0.f, 0.6f);
    check(angle <= 0.06f * proppedT && maxStep <= fastestProne, "getting up: after 0.6 s %.2f, largest step %.3f", angle, maxStep);
    t.verdict(NAME);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_body_pitch", bodyPitch_f);
    Cmd_AddCommand("vr_body_pitch_test", bodyPitchTest_f);
    initLie();
    initRoll();
    initLieback();
    initSitup();
    initGaitTest();
    initLegsTest();
    initLeanTest();
    initFeelTest();
    initRopeTest();
    initPlankTest();
    initStairsTest();
    proneroll::init();
}

namespace detail
{

glm::mat3 bodyPitchTurn(const Body& b, float share)
{
    auto&       bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    const float angle     = bodyPitch.angle * share;
    if (angle == 0.f)
    {
        return glm::mat3{1.f};
    }
    return glm::mat3_cast(glm::angleAxis(glm::radians(angle), b.left));
}

glm::mat3 bodyLeanRollTurn(const Body& b)
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    // (+ right: about the forward, a positive turn takes the left side up and the right side down. Your own lean: never
    // on another player's lying body.)
    auto*       own  = ownSeat();
    const float roll = own ? flatmove::proneLeanRoll(*own) * bodyPitch.lying : 0.f;
    if (roll == 0.f)
    {
        return glm::mat3{1.f};
    }
    return glm::mat3_cast(glm::angleAxis(glm::radians(roll), b.fwd));
}

float backShare()
{
    if (posingOther())
    {
        return 0.f;
    }
    return za::max(0.f, -za::cos(glm::radians(proneroll::drawnRoll())));
}

glm::vec3 backNeckShift(const glm::vec3& hf, const glm::vec3& hu, float rise, float m2w)
{
    const float len = CLAMP(0.f, vr_prone_back_neck.value, 0.4f) * m2w;
    // Along the body, towards the head (the head's up and the way back from where the face looks, level): the trunk's
    // line rises from the hips that way.
    glm::vec3   h{hu.x - hf.x, hu.y - hf.y, 0.f};
    const float hl = glm::length(h);
    if (len <= 0.f || hl < 1e-3f)
    {
        return glm::vec3{0.f};
    }
    h /= hl;
    // The head's up over that line (0: along the body lying flat, 90: straight up) past the trunk's: the neck's bend,
    // spread over its length (the chord from the trunk's top to the skull's base halfway between): never backwards (a
    // head tipped back on the floor) and never past the straight up.
    const float     up    = glm::degrees(glm::atan(hu.z, glm::dot(hu, h)));
    const float     rise_ = CLAMP(0.f, rise, 89.f);
    const float     flex  = CLAMP(0.f, up - rise_, 2.f * (90.f - rise_));
    const float     t = glm::radians(rise_), c = glm::radians(rise_ + 0.5f * flex);
    const glm::vec3 line  = h * za::cos(t) + UP * za::sin(t);
    const glm::vec3 chord = h * za::cos(c) + UP * za::sin(c);
    return (line - chord) * len;
}

void updateBodyPitch(const hands::State& s, float dt)
{
    auto&       motionState = qvr::avatar::detail::activeMotion();
    auto&       bodyPitch   = motionState.bodyPitch;
    auto&       climbing    = motionState.climbing;
    const auto* subject     = qvr::avatar::detail::activeSubject();
    BodyPitch&  p           = bodyPitch;
    p.updates++;
    // Fully under water: Quake's own waterlevel (the eyes under) and ground, from the server's player; a client of
    // another server: the eyes in a liquid, off the ground as the client knows it. Another player's: as his server has
    // him (avatar::Subject, from his avatar: MP_PLAN.md, B5b).
    const auto* own = ownSeat();
    const auto  pl  = own ? localmotion::host().sample(own->index) : localmotion::Sample{};
    if (!own)
    {
        p.waterlevel = subject->waterlevel;
        p.onGround   = subject->onGround;
    }
    else if (pl.valid)
    {
        p.waterlevel = pl.waterLevel;
        p.onGround   = pl.onGround;
    }
    else
    {
        p.waterlevel = liquidAt(s.head) ? 3 : 0;
        p.onGround   = cl.onground;
    }

    SwimPitchIn in;
    in.on               = vr_body_swim_tilt.value != 0.f;
    in.waterlevel       = p.waterlevel;
    in.onGround         = p.onGround;
    in.angle            = vr_body_swim_tilt_angle.value;
    in.ledgeRange       = za::max(0.f, vr_body_swim_tilt_ledge.value);
    in.climb            = climbing.weight;
    const bool swimming = in.on && in.waterlevel >= 3 && !in.onGround;
    p.ledgeDist         = swimming ? nearestExitLedge(s.head, in.ledgeRange) : -1.f;
    in.ledgeDist        = p.ledgeDist;

    p.target   = swimPitchTarget(in);
    p.source   = swimming ? PitchSource::Swim : PitchSource::None;
    p.easeTime = CLAMP(0.1f, vr_body_swim_tilt_time.value, 3.f);
    p.legs     = 1.f;
    // Lying down (vr_prone): the server's word for the local player (vr_hull.cpp: his eyes under vr_prone_eye, his box
    // low); a client of another server: his eyes that low over the floor. Swimming wins (lying down needs a floor).
    // Another player's: the server's word (his lying box), his eyes over his box's feet (his entity's origin, 24 over them).
    const int served = own ? hull::localProne(own->index) : subject->lying ? 1 : 0;
    // (Flat-screen: the eyes over the box's feet -- his standing eyes are Quake's 46 there, not the calibrated height
    // his head's headHeight is measured from.)
    const float eyeOverFloor = localFlat() || posingOther() ? s.head.z - (s.playerOrigin.z - 24.f)
                                                            : s.headHeight * units::metresToUnits();
    const bool  inWater      = p.waterlevel >= 2;
    const bool  lying        = !inWater && (posingOther() || vr_prone.value != 0.f) &&
                               (served >= 0 ? served == 1 : eyeOverFloor < vr_prone_eye.value);
    // The drawn trunk's own lengths (solveTorso: the pelvis to the head's bind, vr_body_torso_back behind the neck's
    // top, that vr_body_eye_up under the eye) and the neck's top over the floor: lying down and sliding turn the trunk
    // about it until the hips are where they rest.
    const float m2w   = detail::metresToUnits() * detail::bodyScale();
    const float torso = glm::distance(bind().pos[Pelvis], bind().pos[Head]) * m2w;
    // (Over the box's own floor where the server has him: the headset's calibrated height put the hips 2 units up.)
    float eyeOverBox = eyeOverFloor;
    if (pl.valid)
    {
        eyeOverBox = s.head.z - (pl.origin[2] + pl.mins[2]);
    }
    float neckOverFloor = eyeOverBox - vr_body_eye_up.value * m2w;
    // liedown2: a headset's own body, the neck under the eye as solveTorso hangs the trunk from it (standingTop: the
    // head's own forward and up), so the pitch that rests the hips on the floor is the drawn trunk's. (With the upright
    // head's drop, a head nodded down to look along the body on the back stood the drawn neck 1.5 units over the one
    // the pitch was for, the hips off the floor and the sit-up's trunk lower than his.)
    const bool headsetBody = !posingOther() && !localFlat();
    glm::vec3  hf{0.f}, hu{0.f};
    if (headsetBody)
    {
        glm::vec3 hr;
        hands::angleVectors(s.headAngles, hf, hr, hu);
        neckOverFloor = eyeOverBox - (hf.z * vr_body_eye_forward.value + hu.z * vr_body_eye_up.value) * m2w;
    }
    // (Kept while lying down's share eases out after getting up: solveTorso fades it with that share, no jump.)
    if (p.lying <= 0.f)
    {
        p.neckShift = glm::vec3{0.f};
    }
    // On the back (proneroll's drawn roll): the hips rest vr_prone_back_hip_floor over the floor, the trunk flat or
    // raised from them as a sit-up; the lying share full down to a 5 degree pitch (a sit-up past 45 degrees pitches the
    // trunk under 30, which took the crouched pose back in by the rest: "never a crouch").
    const float back = backShare();
    if (lying && !swimming)
    {
        // The hips down to vr_prone_hip_floor over the floor (flat-screen, from the neck vr_flat_prone_neck_drop lower).
        const float hipFloor  = glm::mix(CLAMP(0.f, vr_prone_hip_floor.value, 10.f),
                                         CLAMP(0.f, vr_prone_back_hip_floor.value, 10.f),
                                         back);
        const float drop      = neckOverFloor - (posingOther() ? 0.f : flatplay::proneNeckDrop()) - hipFloor;
        const float torsoBack = vr_body_torso_back.value * m2w;
        p.target              = pronePitchTarget(vr_prone_body_angle.value, drop, torso, torsoBack);
        // liedown3 (his VR note 2026-12-04 20:05: lying flat face up "looking upwards a little bit towards my torso",
        // the drawn torso rose ~45 degrees over his view): a head nodded to the chest bends the neck and the upper back
        // (backNeckShift), the trunk under it lower than the straight one hung from the skull's base -- flat until the
        // shoulders come up as a sit-up. Solved with the trunk's own rise (a few rounds: the bend depends on it a
        // little), and never lower than lying flat takes (the hips through the floor: the trunk lies flat with the
        // neck's top at the hips' rest, a drop of 0). The trunk's rise: the turn short of 90, less the pelvis's lean
        // behind the neck (the turned trunk's axis is `lean` under its pelvis-to-neck line: flat at a 90 - lean turn).
        p.neckShift = glm::vec3{0.f};
        if (headsetBody && back > 0.f)
        {
            const float room = za::min(0.f, -drop);
            const float lean = glm::degrees(glm::atan(torsoBack, torso));
            for (int i = 0; i < 4; i++)
            {
                const glm::vec3 shift = backNeckShift(hf, hu, 90.f - lean - p.target, m2w) * back;
                p.neckShift           = shift * (shift.z < room ? room / shift.z : 1.f);
                p.target = pronePitchTarget(vr_prone_body_angle.value, drop + p.neckShift.z, torso, torsoBack);
            }
        }
        p.source     = PitchSource::Prone;
        p.easeTime   = CLAMP(0.1f, vr_prone_body_time.value, 3.f);
        p.lyingFrom  = 1.f;
        p.swimFrom   = 0.f;
        p.lyingAngle = za::max(glm::mix(30.f, 5.f, back), p.target);
    }
    else if (swimming)
    {
        p.lyingFrom = 0.f;
        p.swimFrom  = 1.f;
    }
    else if (p.lyingFrom > 0.f)
    {
        p.easeTime = CLAMP(0.1f, vr_prone_body_time.value, 3.f); // getting up: lying down's own time
    }
    // Sliding (flat-screen play, vr_flatmove.cpp; a headset's with vr_slide and vr_slide_body, vr_slide.cpp): the trunk
    // leant back about the neck until the hips sit vr_flat_slide_hip_floor over the floor (at most
    // vr_flat_slide_body_angle), so the hips come forward under the lowered eyes, the buttocks and the legs on the
    // floor in front (solveLeg), only the trunk held up. Another player's body: the server's word on his slide
    // (Subject::sliding, his avatar's gear byte), the same pose. (Before mpslide, 2026-11-20, never: his copy stayed
    // crouched while his own client showed the slide.)
    const bool slid = posingOther()        ? subject->sliding
                      : flatplay::active() ? flatmove::slidePose()
                                           : slide::headsetPose();
    if (slid && !swimming && !lying)
    {
        const float drop = neckOverFloor - za::clamp(vr_flat_slide_hip_floor.value, 0.f, 12.f);
        p.target       = -slidePitchTarget(vr_flat_slide_body_angle.value, drop, torso, vr_body_torso_back.value * m2w);
        p.source       = PitchSource::Slide;
        p.easeTime     = CLAMP(0.05f, vr_flat_slide_body_time.value, 1.f);
        p.slidingFrom  = 1.f;
        p.slidingAngle = za::max(10.f, -p.target);
        p.lyingFrom    = 0.f;
        p.swimFrom     = 0.f;
    }
    else if (p.slidingFrom > 0.f)
    {
        p.easeTime = CLAMP(0.05f, vr_flat_slide_body_time.value, 1.f); // up out of it: the slide's own time
        if (swimming || lying)
        {
            p.slidingFrom  = 0.f;
            p.slidingShare = p.slidingRate = 0.f;
        }
    }
    // (mantleanim, his flat note 2026-12-01: the forearms on the ledge) A flat mantle seen in third person, the drawn body
    // leant in over the ledge (climb::mantleLean): the trunk forward by vr_flat_mantle_pitch about the neck, by the lean's
    // share, so the chest and the shoulders go over the top while the hips stay off its face; the legs half with it.
    if (const float share = posingOther() || swimming || lying || slid ? 0.f : climb::mantleLeanShare(); share > 0.f)
    {
        p.target   = za::clamp(vr_flat_mantle_pitch.value, 0.f, 60.f) * share;
        p.source   = PitchSource::Mantle;
        p.easeTime = 0.12f;
        p.legs     = 0.5f;
        p.swimFrom = 0.f;
    }
    easePitch(p.angle, p.rate, p.target, p.easeTime, dt);
    easeGearUpright(p, p.swimFrom > 0.f, dt);
    // (Sliding's share: its own spring, on the angle's clock -- BodyPitch::sliding.)
    easePitch(p.slidingShare, p.slidingRate, p.source == PitchSource::Slide ? 1.f : 0.f, p.easeTime, dt);
    if (p.target == 0.f && za::abs(p.angle) < 0.01f && za::abs(p.rate) < 0.01f)
    {
        p.angle = p.rate = 0.f; // settled upright: exactly as without it
        p.lyingFrom      = 0.f;
        p.slidingFrom    = 0.f;
        p.slidingShare = p.slidingRate = 0.f;
        p.swimFrom                     = 0.f; // (the gear's upright share eases out from the next frame)
    }
    p.lying   = p.lyingFrom * CLAMP(0.f, p.angle / p.lyingAngle, 1.f);
    p.sliding = p.slidingFrom * CLAMP(0.f, p.slidingShare, 1.f);
}

} // namespace detail

// (The slide's lean back is a negative angle; lying down's and swimming's are positive and stay.)
SlideOff::SlideOff(bool want, bool noLean)
{
    auto& motionState = qvr::avatar::detail::activeMotion();
    auto& bodyPitch   = motionState.bodyPitch;
    auto& gait        = motionState.gait;
    on                = want && bodyPitch.slidingFrom > 0.f;
    if (!on)
    {
        return;
    }
    sliding           = bodyPitch.sliding;
    angle             = bodyPitch.angle;
    bodyPitch.sliding = 0.f;
    bodyPitch.angle   = za::max(bodyPitch.angle, 0.f);
    // (flatslidefix: and still, as crouched at the same eye: the run's gait still on through the slide (gait.amount),
    // the trunk's walk motion (tpbody, gaitTrunk) put back into this unslid body moved the slide's guns 1.4 units)
    gaitAmount  = gait.amount;
    gait.amount = 0.f;
    // (The lean into the movement, leanTrunk: gone within the first fifth of the slide's ease, as solveTorso's `unslid`.)
    leanTilt = motionState.bodyLean.tilt;
    if (noLean)
    {
        motionState.bodyLean.tilt *= za::max(0.f, 1.f - 5.f * sliding);
    }
}

void SlideOff::end()
{
    auto& motionState = qvr::avatar::detail::activeMotion();
    auto& bodyPitch   = motionState.bodyPitch;
    auto& gait        = motionState.gait;
    if (on)
    {
        bodyPitch.sliding         = sliding;
        bodyPitch.angle           = angle;
        gait.amount               = gaitAmount;
        motionState.bodyLean.tilt = leanTilt;
        on                        = false;
    }
}

bool slideIn()
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    return bodyPitch.slidingFrom > 0.f;
}

float ownPitchAngle()
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    return bodyPitch.angle;
}

float gearSwimUntilt()
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    if (vr_gear_swim_upright.value == 0.f || posingOther() || localFlat() || bodyPitch.angle <= 0.f)
    {
        return 0.f;
    }
    return bodyPitch.angle * bodyPitch.gearUpright * CLAMP(0.f, vr_gear_swim_upright_share.value, 1.f);
}

float gearSwimLegsOff()
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    if (vr_gear_swim_upright.value == 0.f || posingOther() || localFlat())
    {
        return 0.f;
    }
    return bodyPitch.gearUpright * CLAMP(0.f, vr_gear_swim_upright_legs.value, 1.f);
}

void gearUprightEase(float& share, float& rate, bool on, float dt)
{
    detail::BodyPitch p;
    p.gearUpright     = share;
    p.gearUprightRate = rate;
    detail::easeGearUpright(p, on, dt);
    share = p.gearUpright;
    rate  = p.gearUprightRate;
}

SwimTiltProbe::SwimTiltProbe(float angle, float upright)
{
    auto&              bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    detail::BodyPitch& p         = bodyPitch;
    saved[0]                     = p.angle;
    saved[1]                     = p.rate;
    saved[2]                     = p.swimFrom;
    saved[3]                     = p.gearUpright;
    saved[4]                     = p.gearUprightRate;
    saved[5]                     = p.lying;
    saved[6]                     = p.sliding;
    source                       = static_cast<int>(p.source);
    p.angle                      = angle;
    p.rate                       = 0.f;
    p.swimFrom                   = 1.f;
    p.gearUpright                = upright;
    p.gearUprightRate            = 0.f;
    p.lying                      = 0.f;
    p.sliding                    = 0.f;
    p.source                     = detail::PitchSource::Swim;
}

SwimTiltProbe::~SwimTiltProbe()
{
    auto&              bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    detail::BodyPitch& p         = bodyPitch;
    p.angle                      = saved[0];
    p.rate                       = saved[1];
    p.swimFrom                   = saved[2];
    p.gearUpright                = saved[3];
    p.gearUprightRate            = saved[4];
    p.lying                      = saved[5];
    p.sliding                    = saved[6];
    p.source                     = static_cast<detail::PitchSource>(source);
}

} // namespace qvr::avatar
