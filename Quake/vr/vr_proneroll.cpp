// vr_proneroll.cpp -- lying down in a headset: on the belly, a side or the back (vr_proneroll.hpp).

#include "vr_proneroll.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "edict.h"
#include "client.h"
#include "vr_geom_closest.hpp"
#include "vr_hands.hpp"
#include "vr_hull.hpp"
#include "vr_main.hpp"
#include "vr_local_motion_client.hpp"
#include "vr_seat_dispatch.hpp"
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
// liedown2: the hands' mean height over the floor (metres) from which their offset under the head starts to count
// (under it they rest on the floor), and over which all of it does.
constexpr float HANDS_REST_LOW  = 0.18f;
constexpr float HANDS_REST_HIGH = 0.33f;
// Lying down's share: its ease (seconds).
constexpr float SHARE_TIME = 0.25f;

struct Local
{
    Filter filter;
    Cue    cue;
    bool   lying{false};
    bool   back{false};  // lieback: on the back (onBack)
    float  headYaw{0.f}; // the torso's yaw from the head, last (the report's)
    float  bodyYaw{0.f}; // the yaw given
    int    watch{0};     // vr_prone_roll_report watch: frames to the next line (-1: off)
    bool   watching{false};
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
    for (int i = 0; i < 4; i++)
    {
        if (za::abs(geom::wrap180(roll - middle[i])) <= 45.f - margin)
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
    if (vr_prone.value == 0.f)
    {
        return false;
    }
    if (localmotion::sample(seat::currentCtx({})).waterLevel >= 2) // (a remote client's too: sysaudit2)
    {
        return false;
    }
    const int served = hull::localProne(CL_SeatIndex());
    return served >= 0 ? served == 1 : s.headHeight * units::metresToUnits() < vr_prone_eye.value;
}

void report()
{
    const Filter& f = local.filter;
    const Cue&    c = local.cue;
    Con_Printf(
        "proneroll: lying %d share %.2f roll %.1f target %.1f confidence %.2f side %s pouch %s (blocked %d) "
        "axis %.1f (sure %.2f) body yaw %.1f (head's %.1f); head %.1f, hands %.1f (weight %.2f), changes %u\n",
        local.lying ? 1 : 0,
        f.share,
        f.roll,
        f.target,
        f.confidence,
        sideName(f.side),
        f.pouch ? "reachable" : "out of reach",
        pouchBlocked() ? 1 : 0,
        f.axisYaw,
        c.axisSure,
        local.bodyYaw,
        local.headYaw,
        c.headRoll,
        c.handRoll,
        c.handWeight,
        f.sideChanges);
}

// vr_prone_roll_report [watch]: the estimate now (Debug > Reports: Lying Roll); "watch" toggles a line every quarter
// second while lying down.
void pronerollReport_f()
{
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "watch"))
    {
        local.watching = !local.watching;
        local.watch    = 0;
        Con_Printf("proneroll: watch %s\n", local.watching ? "on" : "off");
        return;
    }
    report();
}

} // namespace

const char* sideName(Side s)
{
    switch (s)
    {
        case Side::Belly:
            return "belly";
        case Side::Right:
            return "right side";
        case Side::Back:
            return "back";
        case Side::Left:
            return "left side";
    }
    return "?";
}

Cue read(const glm::vec3& headFwd,
         const glm::vec3& headRight,
         const glm::vec3& headUp,
         const glm::vec3& handOffset,
         float            handsCount,
         float            armUnits,
         const float*     knownYaw,
         bool             keepWay)
{
    Cue c;
    // The body's length: square to the head's right on the floor, the neck bent within its range. A head on its side
    // (its right up) leaves it anywhere in the floor's plane: how sure is how level the right is (the filter holds the
    // line it had, rolling over keeps the right square to it all the way); the top of the head's way only as a first
    // guess. (keepWay, on the back: the way the line had, whatever the neck's bend; lieback.)
    glm::vec3       across = glm::cross(up, headRight);
    const glm::vec3 mid    = headUp * za::cos(glm::radians(NECK_MID)) + headFwd * za::sin(glm::radians(NECK_MID));
    const glm::vec3 way    = keepWay && knownYaw
                                 ? glm::vec3{za::cos(glm::radians(*knownYaw)), za::sin(glm::radians(*knownYaw)), 0.f}
                                 : mid;
    if (glm::dot(across, way) < 0.f)
    {
        across = -across;
    }
    const float     level = glm::length(across); // the head's right off straight up
    const glm::vec3 top{headUp.x, headUp.y, 0.f};
    const glm::vec3 own = geom::safeNormalize(level > 0.05f ? across : top, glm::vec3{1.f, 0.f, 0.f});
    c.axisSure          = za::min(1.f, level);
    c.axisYaw           = geom::yawOf(own);
    // The roll is read about the line known so far (the filter's) as much as this frame's is unsure.
    glm::vec3 length = own;
    if (knownYaw)
    {
        const glm::vec3 known{za::cos(glm::radians(*knownYaw)), za::sin(glm::radians(*knownYaw)), 0.f};
        length = geom::safeNormalize(own * c.axisSure + known * (1.f - c.axisSure), known);
    }
    // The plane square to it: the body's right lying on the belly (r0), and up. The belly's way at roll a is
    // -up cos a - r0 sin a; the body's right r0 cos a - up sin a.
    const glm::vec3 r0     = geom::safeNormalize(glm::cross(length, up), glm::vec3{0.f, -1.f, 0.f});
    const float     rightX = glm::dot(headRight, r0), rightY = -glm::dot(headRight, up);
    const float     faceX = -glm::dot(headFwd, up), faceY = -glm::dot(headFwd, r0);
    const float     rx = rightX + faceX, ry = rightY + faceY;
    c.headRoll = angleOf(rx, ry);
    float sx = rx, sy = ry;
    float total = za::sqrt(rightX * rightX + rightY * rightY) + za::sqrt(faceX * faceX + faceY * faceY);
    // The hands: the arms reach out of the belly's side.
    const float     m2u     = units::metresToUnits();
    const glm::vec3 across2 = handOffset - length * glm::dot(handOffset, length);
    const float     side    = glm::length(across2);
    const float reachFade   = armUnits > 0.f
                                  ? za::clamp(1.f - (glm::length(handOffset) - armUnits) / (HANDS_FADE * m2u), 0.f, 1.f)
                                  : 1.f;
    c.handWeight            = za::clamp(handsCount, 0.f, 2.f) * za::min(1.f, side / (HANDS_FULL * m2u)) * reachFade;
    if (c.handWeight > 0.f && side > 1e-3f)
    {
        const float hx = -glm::dot(across2, up) / side, hy = -glm::dot(across2, r0) / side;
        c.handRoll = angleOf(hx, hy);
        sx += hx * c.handWeight;
        sy += hy * c.handWeight;
        total += c.handWeight;
    }
    c.roll = angleOf(sx, sy);
    // Sure as the cues agree (their sum's length over the sum of theirs) and as much as they say (the head's right
    // alone, level, says enough: lying on the belly looking ahead the face says nothing about the roll).
    const float sum = za::sqrt(sx * sx + sy * sy);
    c.strength      = total > 1e-3f ? (sum / total) * za::min(1.f, total / 1.2f) : 0.f;
    return c;
}

void step(Filter& f, const Cue& c, bool lying, float dt, const Tuning& t)
{
    f.share += ((lying ? 1.f : 0.f) - f.share) * (1.f - za::exp(-dt / SHARE_TIME));
    const float ease = 1.f - za::exp(-dt / za::max(0.02f, t.time));
    if (!lying)
    {
        // Up again: back to lying on the belly (the next lying down starts there), the pouch where it always is.
        f.roll -= geom::wrap180(f.roll) * ease;
        f.target = 0.f;
        f.confidence -= f.confidence * ease;
        f.axisKnown = false;
        f.side      = Side::Belly;
        f.pouch     = true;
        return;
    }
    f.target = c.roll;
    f.confidence += (c.strength - f.confidence) * ease;
    // As fast as the reading is sure: under minSure, the roll holds (its history).
    const float sure = za::clamp((c.strength - t.minSure) / za::max(1e-3f, 1.f - t.minSure), 0.f, 1.f);
    f.roll           = geom::wrap180(f.roll + geom::wrap180(c.roll - f.roll) * ease * sure);
    if (!f.axisKnown)
    {
        f.axisYaw   = c.axisYaw;
        f.axisKnown = true;
    }
    else
    {
        f.axisYaw = geom::wrap180(f.axisYaw + geom::wrap180(c.axisYaw - f.axisYaw) * ease * za::clamp(c.axisSure, 0.f, 1.f));
    }
    const Side was = f.side;
    f.side         = sideFor(f.roll, f.side, za::clamp(t.hyst, 0.f, 40.f));
    f.sideChanges += f.side != was ? 1u : 0u;
    const float off = za::abs(geom::wrap180(f.roll));
    if (off >= t.pouch + t.hyst)
    {
        f.pouch = true;
    }
    else if (off <= t.pouch - t.hyst)
    {
        f.pouch = false;
    }
}

Tuning tuning()
{
    Tuning t;
    t.time    = za::clamp(vr_prone_roll_time.value, 0.02f, 3.f);
    t.hyst    = za::clamp(vr_prone_roll_hyst.value, 0.f, 40.f);
    t.pouch   = za::clamp(vr_prone_roll_pouch.value, 0.f, 180.f);
    t.minSure = za::clamp(vr_prone_roll_min_sure.value, 0.f, 0.95f);
    return t;
}

float update(const hands::State& s, float headBodyYaw, float dt)
{
    local.headYaw = headBodyYaw;
    local.lying   = lyingNow(s);
    glm::vec3 fwd, right, upv;
    hands::angleVectors(s.headAngles, fwd, right, upv);
    glm::vec3   hands = (s.pos[0] + s.pos[1]) * 0.5f - s.head;
    const float arm   = 0.85f * units::metresToUnits();
    // liedown2 (his take, belly up: the hands resting on the floor at his sides, 0.13 m over it, under the eyes' 0.24
    // -- the back of the head holds the eyes up): hands resting on the floor do not say the belly is down, however far
    // under the eyes they are. Their offset's downward part counts from HANDS_REST_LOW over the floor, all of it from
    // HANDS_REST_HIGH; the rest of it as before. (It read 24 degrees off the back, the drawn body rolled towards a
    // side: "my torso is a little bit tilted towards the ceiling", the far hip and leg lifted.)
    if (hands.z < 0.f)
    {
        const float m2u   = units::metresToUnits();
        const float floor = s.head.z - s.headHeight * m2u;
        const float over  = ((s.pos[0].z + s.pos[1].z) * 0.5f - floor) / m2u;
        hands.z *= za::clamp((over - HANDS_REST_LOW) / (HANDS_REST_HIGH - HANDS_REST_LOW), 0.f, 1.f);
    }
    const float known = local.filter.axisYaw;
    // lieback: on the back as the head says (looked up at the ceiling while lying), the server's latch's twin
    // (vr_hull.cpp proneBackUpdate): the body's line keeps its way as the head and shoulders come up off the floor.
    const float pitch = s.headAngles.x; // (down +)
    if (!local.lying)
    {
        local.back = false;
    }
    else if (pitch <= -za::clamp(vr_prone_back_pitch.value, 10.f, 89.f))
    {
        local.back = true;
    }
    else if (pitch >= za::clamp(vr_prone_back_clear_pitch.value, 10.f, 89.f))
    {
        local.back = false;
    }
    local.cue = read(fwd,
                     right,
                     upv,
                     hands,
                     za::clamp(vr_prone_roll_hands.value, 0.f, 2.f),
                     arm,
                     local.filter.axisKnown ? &known : nullptr,
                     local.back);
    step(local.filter, local.cue, local.lying && vr_prone_roll.value != 0.f, dt, tuning());
    const Filter& f   = local.filter;
    float         yaw = headBodyYaw;
    if (vr_prone_roll.value != 0.f && f.axisKnown)
    {
        yaw = headBodyYaw + geom::wrap180(f.axisYaw - headBodyYaw) * f.share * za::clamp(vr_prone_roll_yaw.value, 0.f, 1.f);
    }
    local.bodyYaw = yaw;
    if (local.watching && local.lying && --local.watch <= 0)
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

bool onBack()
{
    return local.lying && local.back;
}

void reset()
{
    local.filter = Filter{};
    local.cue    = Cue{};
    local.back   = false;
}

void init()
{
    Cmd_AddCommand("vr_prone_roll_report", pronerollReport_f);
}

} // namespace qvr::proneroll
