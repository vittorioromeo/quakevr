// vr_legstrike.cpp -- see vr_legstrike.hpp. Judged by Misc/quakevr/slimelegs_replay.py on recorded takes.

#include "vr_legstrike.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec2.hpp>

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::legstrike
{
namespace
{

using V = glm::vec3;

constexpr V down{0.f, 0.f, -1.f};

// Rest: any stance will do, crouched or split, so it is where the foot stops near the floor, not the aligned pose.
constexpr float restSpeed  = 0.70f; // m/s
constexpr float restTime   = 0.07f; // s
constexpr float restHeight = 0.30f; // over the standing foot, m

// Near the floor a step is as fast as a slow kick: a strike there has to be this much faster, m/s. In slow motion a
// step still takes its real time, so there it is measured in the player's own time too.
constexpr float floorExtra  = 3.0f;
constexpr float stepSpeed   = 3.2f;
constexpr float floorTop    = 0.15f; // up to here in full, m
constexpr float floorFree   = 0.35f; // from here on not at all
constexpr float kneeOpen    = 0.35f; // cosine between thigh and shin: below it the leg is still folded, not striking
constexpr float reachFull   = 0.68f; // m: the leg is as good as stretched, the foot at its target
constexpr float extendTime  = 0.05f; // s a strike may still gain height
constexpr float gainTime    = 0.12f; // and speed
constexpr float slowing     = 0.85f; // or till it is down to this share of its best speed
constexpr float heightAhead = 0.03f; // s: the height is judged where the foot will be
constexpr float landAhead   = 0.05f; // s: and a kick lands there, still on its way out and up as it is recognised

constexpr float stompTop  = 0.22f; // a stomp's foot was up at least this far over the standing foot, m
constexpr float stompKnee = 0.18f; // by its knee, up so far: a heel flicked back and let down is none
constexpr float stompLand = 0.20f; // it strikes this far over the standing foot
constexpr float stompKeep = 0.30f; // s its best speed counts through the landing

} // namespace

V ankle(const V& thigh, const V& shin)
{
    return (thigh + shin - 2.f * down) * boneLength;
}

V turned(const V& v, float yaw)
{
    const float r = glm::radians(yaw);
    return {v.x * za::cos(r) - v.y * za::sin(r), v.x * za::sin(r) + v.y * za::cos(r), v.z};
}

V guessedThigh(const V& shin, const V& calfForward)
{
    const V     flat{calfForward.x, calfForward.y, 0.f};
    const float n       = glm::length(flat);
    const V     forward = n > 1e-3f ? flat / n : V{1.f, 0.f, 0.f};
    return shin - 2.f * za::min(0.f, glm::dot(forward, shin)) * forward;
}

bool feed(Foot& foot, const Sample& in, const Settings& settings, Strike& out)
{
    const float clock = za::clamp(in.clock, 0.05f, 1.f);
    const V     at    = ankle(in.thigh, in.shin);
    const V     moved = at - foot.at;
    foot.at           = at;
    foot.swinging     = false;
    // A tracking jump, not a fast roundhouse between two updates.
    if (in.dt <= 0.f || in.dt > 0.10f || glm::length(moved) > za::min(0.80f, 0.12f + in.dt * 22.f))
    {
        foot    = Foot{};
        foot.at = at;
        return false;
    }
    foot.velocity      = glm::mix(foot.velocity, moved / in.dt, 1.f - za::exp(-in.dt / 0.016f));
    const float height = at.z - in.standing;
    const float bend   = in.thighs ? glm::dot(in.thigh, in.shin) : 1.f;

    if (glm::length(foot.velocity) < restSpeed && height < restHeight)
    {
        if (foot.quiet < 0.)
            foot.quiet = in.now;
        if (in.now - foot.quiet > restTime)
        {
            foot.armed = true;
            foot.top   = height;
            foot.knee  = 0.f;
            foot.fast = foot.fallSpeed = foot.elapsed = 0.f;
        }
    }
    else
        foot.quiet = -1.;
    if (!in.allowed)
    {
        foot.fast = foot.fallSpeed = foot.elapsed = 0.f;
        if (foot.quiet < 0.)
            foot.armed = false;
        return false;
    }
    if (!foot.armed)
        return false;

    foot.top         = za::max(foot.top, height);
    foot.knee        = za::max(foot.knee, (in.thigh.z + 1.f) * boneLength);
    const V     pos  = turned(at, in.toHead);
    const V     v    = turned(foot.velocity, in.toHead) / clock;
    const float r    = za::max(glm::length(glm::vec2{at}), 0.01f);
    const float fast = glm::length(glm::vec2{v});
    const float side = (pos.x * v.y - pos.y * v.x) / r;

    if (v.z <= -settings.speed && -v.z >= 0.7f * fast && -v.z > foot.fallSpeed)
    {
        foot.fallSpeed = -v.z;
        foot.fallAt    = in.now;
        foot.fall      = v;
    }
    if ((in.now - foot.fallAt) * clock > stompKeep || v.z > 0.4f)
        foot.fallSpeed = 0.f;

    const auto strike = [&](StrikeImpulse kind, const V& velocity, float speed)
    {
        const float full  = za::max(settings.fullSpeed, settings.speed + 0.1f);
        const float power = 0.55f + za::clamp((speed - settings.speed) / (full - settings.speed), 0.f, 1.f);
        // A kick's foot still goes on, no further from the hip than the leg is long.
        V lead{0.f};
        if (kind == StrikeImpulse::kick)
        {
            constexpr V hip{0.f, 0.f, 2.f * boneLength};
            lead = turned(V{foot.velocity.x, foot.velocity.y, za::max(0.f, foot.velocity.z)}, in.toHead) * landAhead;
            const V     leg  = pos + lead - hip;
            const float most = za::max(2.f * boneLength, glm::length(pos - hip));
            lead             = hip + leg * za::min(1.f, most / za::max(glm::length(leg), 0.01f)) - pos;
        }
        out           = Strike{.kind     = kind,
                               .at       = pos,
                               .lead     = lead,
                               .velocity = velocity,
                               .speed    = speed,
                               .power    = power,
                               .lateral  = foot.fastLateral,
                               .height   = height};
        foot.armed    = false;
        foot.swinging = true;
        return true;
    };

    if (foot.fallSpeed > 0.f && foot.top >= stompTop && (!in.thighs || foot.knee >= stompKnee) && height < stompLand)
        return strike(StrikeImpulse::stomp, foot.fall, foot.fallSpeed);

    // The fastest of the swing, from before the knee opens too.
    const bool falling = foot.fallSpeed > 0.f || (-v.z > 0.6f * settings.speed && -v.z > fast);
    if (falling || r < settings.reach * 0.75f || pos.x < -0.55f * r)
    {
        foot.fast = foot.elapsed = 0.f;
        foot.wide                = false;
        return false;
    }
    // (Not while a strike builds up: a foot can stop between two samples.)
    if (fast < 0.5f * foot.fast && foot.elapsed <= 0.f)
        foot.fast = 0.f;
    const bool gaining = fast > foot.fast;
    if (gaining)
    {
        foot.fast         = fast;
        foot.fastVelocity = v;
        foot.fastLateral  = side;
    }
    // Over the floor: the standing leg bends too, which the headset's height tells, and in a crouch the other way round.
    const float ahead = za::max(0.f, at.z - za::max(in.standing, in.drop) + foot.velocity.z * heightAhead);
    const V&    best  = foot.fastVelocity;
    foot.wide |= za::abs(foot.fastLateral) > 0.7f * foot.fast || za::abs(best.y) > 0.65f * za::abs(best.x) ||
                 (r >= settings.reach && za::abs(pos.y) > 0.65f * za::abs(pos.x));
    const bool  sweep  = foot.wide && ahead < settings.sweepHeight;
    const float low    = sweep ? 1.f : 1.f - za::clamp((ahead - floorTop) / (floorFree - floorTop), 0.f, 1.f);
    const float enough = glm::mix(settings.speed, za::max(settings.speed + floorExtra, stepSpeed / clock), low);
    if (r < settings.reach || bend < kneeOpen || foot.fast < enough)
    {
        foot.elapsed = 0.f;
        return false;
    }
    foot.swinging = true;
    foot.elapsed += in.dt * clock;
    if (r < reachFull && foot.elapsed < (gaining ? gainTime : extendTime) && fast > slowing * foot.fast)
        return false;
    return strike(sweep ? StrikeImpulse::sweep : StrikeImpulse::kick, best, foot.fast);
}

} // namespace qvr::legstrike
