// vr_proneroll.cpp -- lying down in a headset: on the belly, a side or the back (vr_proneroll.hpp).

#include "vr_proneroll.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "vr_geom.hpp"
#include "vr_hands.hpp"
#include "vr_hull.hpp"
#include "vr_main.hpp"
#include "vr_progs.hpp"
#include "vr_units.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "tunables/vr_tunables_misc_p.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

namespace qvr::proneroll
{

namespace
{

using geom::up;

// The neck's middle bend (degrees, the face's way from the top of the head): the body's length is signed so that the bend
// stays within about 90 of it (lying on the belly looking ahead, the head bent back 90; chin to chest, 70 the other way).
constexpr float NECK_MID = 20.f;
// The hands' offset (metres) square to the body's length that counts fully, and how far past the arm's reach they fade.
constexpr float HANDS_FULL = 0.15f;
constexpr float HANDS_FADE = 0.25f;
// Lying down's share: its ease (seconds).
constexpr float SHARE_TIME = 0.25f;

struct Local
{
    Filter filter;
    Cue cue;
    bool lying{false};
    float headYaw{0.f}; // the torso's yaw from the head, last (the report's)
    float bodyYaw{0.f}; // the yaw given
    int watch{0};       // vr_prone_roll_report watch: frames to the next line (-1: off)
    bool watching{false};
};

Local local; // seat-shared: the headset's (one headset: seat 1 alone plays in VR)

[[nodiscard]] float angleOf(float x, float y)
{
    return glm::degrees(za::atan2(y, x));
}

// The side whose middle `roll` is within 45 less the margin of; `from` otherwise.
[[nodiscard]] Side sideFor(float roll, Side from, float margin)
{
    constexpr float middle[4] = {0.f, 90.f, 180.f, -90.f};
    for(int i = 0; i < 4; i++)
    {
        if(za::abs(geom::wrap180(roll - middle[i])) <= 45.f - margin)
        {
            return static_cast<Side>(i);
        }
    }
    return from;
}

// Lying down as the body's pitch has it (vr_avatar_pitch.cpp updateBodyPitch): the server's word, or the eyes under
// vr_prone_eye with no server here; not in water.
[[nodiscard]] bool lyingNow(const hands::State& s)
{
    if(vr_prone.value == 0.f)
    {
        return false;
    }
    if(const edict_t* pl = progs::localPlayer(); pl && pl->v.waterlevel >= 2)
    {
        return false;
    }
    const int served = hull::localProne();
    return served >= 0 ? served == 1 : s.headHeight * units::metresToUnits() < vr_prone_eye.value;
}

void report()
{
    const Filter& f = local.filter;
    const Cue& c = local.cue;
    Con_Printf("proneroll: lying %d share %.2f roll %.1f target %.1f confidence %.2f side %s pouch %s (blocked %d) "
               "axis %.1f (sure %.2f) body yaw %.1f (head's %.1f); head %.1f, hands %.1f (weight %.2f), changes %u\n",
        local.lying ? 1 : 0, f.share, f.roll, f.target, f.confidence, sideName(f.side), f.pouch ? "reachable" : "out of reach",
        pouchBlocked() ? 1 : 0, f.axisYaw, c.axisSure, local.bodyYaw, local.headYaw, c.headRoll, c.handRoll, c.handWeight,
        f.sideChanges);
}

// vr_prone_roll_report [watch]: the estimate now (Debug > Reports: Lying Roll); "watch" toggles a line every quarter
// second while lying down.
void report_f()
{
    if(Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "watch"))
    {
        local.watching = !local.watching;
        local.watch = 0;
        Con_Printf("proneroll: watch %s\n", local.watching ? "on" : "off");
        return;
    }
    report();
}

} // namespace

const char* sideName(Side s)
{
    switch(s)
    {
        case Side::Belly: return "belly";
        case Side::Right: return "right side";
        case Side::Back: return "back";
        case Side::Left: return "left side";
    }
    return "?";
}

Cue read(const glm::vec3& headFwd, const glm::vec3& headRight, const glm::vec3& headUp, const glm::vec3& handOffset,
    float handsCount, float armUnits)
{
    Cue c;
    // The body's length: square to the head's right on the floor, the neck bent within its range. A head on its side (its
    // right up) leaves it anywhere in the floor's plane: how sure is how level the right is (the filter holds the line
    // it had, rolling over keeps the right square to it all the way); the top of the head's way only as a first guess.
    glm::vec3 across = glm::cross(up, headRight);
    const glm::vec3 mid = headUp * za::cos(glm::radians(NECK_MID)) + headFwd * za::sin(glm::radians(NECK_MID));
    if(glm::dot(across, mid) < 0.f)
    {
        across = -across;
    }
    const float level = glm::length(across); // the head's right off straight up
    const glm::vec3 top{headUp.x, headUp.y, 0.f};
    glm::vec3 length = across + top * (1.f - level);
    c.axisSure = za::min(1.f, level);
    length = geom::safeNormalize(length, glm::vec3{1.f, 0.f, 0.f});
    c.axisYaw = geom::yawOf(length);
    // The plane square to it: the body's right lying on the belly (r0), and up. The belly's way at roll a is
    // -up cos a - r0 sin a; the body's right r0 cos a - up sin a.
    const glm::vec3 r0 = geom::safeNormalize(glm::cross(length, up), glm::vec3{0.f, -1.f, 0.f});
    const float rx = glm::dot(headRight, r0) - glm::dot(headFwd, up);
    const float ry = -glm::dot(headRight, up) - glm::dot(headFwd, r0);
    c.headRoll = angleOf(rx, ry);
    float sx = rx, sy = ry;
    // The hands: the arms reach out of the belly's side.
    const float m2u = units::metresToUnits();
    const glm::vec3 across2 = handOffset - length * glm::dot(handOffset, length);
    const float side = glm::length(across2);
    const float reachFade = armUnits > 0.f ? za::clamp(1.f - (glm::length(handOffset) - armUnits) / (HANDS_FADE * m2u), 0.f, 1.f) : 1.f;
    c.handWeight = za::clamp(handsCount, 0.f, 2.f) * za::min(1.f, side / (HANDS_FULL * m2u)) * reachFade;
    if(c.handWeight > 0.f && side > 1e-3f)
    {
        const float hx = -glm::dot(across2, up) / side, hy = -glm::dot(across2, r0) / side;
        c.handRoll = angleOf(hx, hy);
        sx += hx * c.handWeight;
        sy += hy * c.handWeight;
    }
    c.roll = angleOf(sx, sy);
    c.strength = za::min(1.f, za::sqrt(sx * sx + sy * sy) / (2.f + c.handWeight));
    return c;
}

void step(Filter& f, const Cue& c, bool lying, float dt, const Tuning& t)
{
    f.share += ((lying ? 1.f : 0.f) - f.share) * (1.f - za::exp(-dt / SHARE_TIME));
    const float ease = 1.f - za::exp(-dt / za::max(0.02f, t.time));
    if(!lying)
    {
        // Up again: back to lying on the belly (the next lying down starts there), the pouch where it always is.
        f.roll -= geom::wrap180(f.roll) * ease;
        f.target = 0.f;
        f.confidence -= f.confidence * ease;
        f.axisKnown = false;
        f.side = Side::Belly;
        f.pouch = true;
        return;
    }
    f.target = c.roll;
    f.confidence += (c.strength - f.confidence) * ease;
    // As fast as the reading is sure: under minSure, the roll holds (its history).
    const float sure = za::clamp((c.strength - t.minSure) / za::max(1e-3f, 1.f - t.minSure), 0.f, 1.f);
    f.roll = geom::wrap180(f.roll + geom::wrap180(c.roll - f.roll) * ease * sure);
    if(!f.axisKnown)
    {
        f.axisYaw = c.axisYaw;
        f.axisKnown = true;
    }
    else
    {
        f.axisYaw = geom::wrap180(f.axisYaw + geom::wrap180(c.axisYaw - f.axisYaw) * ease * za::clamp(c.axisSure, 0.f, 1.f));
    }
    const Side was = f.side;
    f.side = sideFor(f.roll, f.side, za::clamp(t.hyst, 0.f, 40.f));
    f.sideChanges += f.side != was ? 1u : 0u;
    const float off = za::abs(geom::wrap180(f.roll));
    if(off >= t.pouch + t.hyst)
    {
        f.pouch = true;
    }
    else if(off <= t.pouch - t.hyst)
    {
        f.pouch = false;
    }
}

Tuning tuning()
{
    Tuning t;
    t.time = za::clamp(vr_prone_roll_time.value, 0.02f, 3.f);
    t.hyst = za::clamp(vr_prone_roll_hyst.value, 0.f, 40.f);
    t.pouch = za::clamp(vr_prone_roll_pouch.value, 0.f, 180.f);
    t.minSure = za::clamp(vr_prone_roll_min_sure.value, 0.f, 0.95f);
    return t;
}

float update(const hands::State& s, float headBodyYaw, float dt)
{
    local.headYaw = headBodyYaw;
    local.lying = lyingNow(s);
    glm::vec3 fwd, right, upv;
    hands::angleVectors(s.headAngles, fwd, right, upv);
    const glm::vec3 hands = (s.pos[0] + s.pos[1]) * 0.5f - s.head;
    const float arm = 0.85f * units::metresToUnits();
    local.cue = read(fwd, right, upv, hands, za::clamp(vr_prone_roll_hands.value, 0.f, 2.f), arm);
    step(local.filter, local.cue, local.lying && vr_prone_roll.value != 0.f, dt, tuning());
    const Filter& f = local.filter;
    float yaw = headBodyYaw;
    if(vr_prone_roll.value != 0.f && f.axisKnown)
    {
        yaw = headBodyYaw + geom::wrap180(f.axisYaw - headBodyYaw) * f.share * za::clamp(vr_prone_roll_yaw.value, 0.f, 1.f);
    }
    local.bodyYaw = yaw;
    if(local.watching && local.lying && --local.watch <= 0)
    {
        local.watch = 18;
        report();
    }
    return yaw;
}

float drawnRoll()
{
    return vr_prone_roll.value != 0.f && vrActive() ? local.filter.roll : 0.f;
}

bool pouchBlocked()
{
    return vr_prone_roll.value != 0.f && vrActive() && local.lying && local.filter.share > 0.5f && !local.filter.pouch;
}

const Filter& now()
{
    return local.filter;
}

const Cue& lastCue()
{
    return local.cue;
}

void reset()
{
    local.filter = Filter{};
    local.cue = Cue{};
}

void init()
{
    Cmd_AddCommand("vr_prone_roll_report", report_f);
}

} // namespace qvr::proneroll
