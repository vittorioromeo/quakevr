#include "vr_pose_hosts.hpp"
// vr_avatar_roll.cpp -- vr_prone_roll_test (proneroll: vr_proneroll.hpp; archive/ROUND26.md, "proneroll"). First the reading
// and its filter alone (head poses built from a body's length, roll and neck bend; the hands on the belly's side):
// every roll read back, the line along the body, rolling over (smooth, one side change), a jittering pose at a side's
// line (no flicker), getting up. Then a headset game (the mock, any open floor: e1m1's start): the mock's head lowered
// to the floor and turned to each way of lying (belly looking ahead, belly looking down, the right side, the back, the
// left side, the belly again), the hands where they would be; each settled: the estimate, the drawn body's roll (its
// chest's front), the legs (stacked on a side), the ammo pouch's reach (the main hand put on it: the hotspot taken or
// not); then a roll from the belly over onto the right side in a second (the drawn roll's steps, one side change) and a
// head jittering about 45 degrees (no side or pouch flicker). Prints "prone_roll_test: N passed, M failed".

#include "vr_local_motion.hpp"
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "vr_body.hpp"
#include "vr_proneroll.hpp"
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "vr_avatar_hosted.hpp"
#include "vr_seat.hpp"
#include "vr_geom_closest.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include <stdio.h>

namespace qvr::avatar::detail
{

namespace
{

constexpr const char* NAME = "prone_roll_test";
constexpr float       DT   = 1.f / 72.f;

testkit::Tally tally;     // seat-shared: a test's own (one at a time, the local body)
char           what[320]; // seat-shared: a test's own

template <typename... A>
void check(bool ok, const char* fmt, A... args)
{
    snprintf(what, sizeof(what), fmt, args...);
    if (tally.check(ok, NAME, what))
    {
        Con_Printf("%s: PASS %s\n", NAME, what);
    }
}

[[nodiscard]] float off(float a, float b)
{
    return za::abs(geom::wrap180(a - b));
}

// ---- The reading and the filter alone ----

struct Pose
{
    glm::vec3 fwd, right, up, hands;
};

// A head on a body lying along yaw `axis` rolled `roll` (+ left side up), the neck bent `bend` (+ back: the face along
// the body, as lying on the belly looking ahead), the hands `reach` units out of the belly's side and back towards the
// chest.
[[nodiscard]] Pose pose(float axis, float roll, float bend, float reach)
{
    const glm::vec3 up = geom::up;
    const glm::vec3 len{za::cos(glm::radians(axis)), za::sin(glm::radians(axis)), 0.f};
    const glm::vec3 r0 = glm::normalize(glm::cross(len, up));
    const float     a = glm::radians(roll), t = glm::radians(bend);
    const glm::vec3 belly = -up * za::cos(a) - r0 * za::sin(a);
    const glm::vec3 right = r0 * za::cos(a) - up * za::sin(a);
    Pose            p{};
    p.right = right;
    p.fwd   = belly * za::cos(t) + len * za::sin(t);
    p.up    = len * za::cos(t) - belly * za::sin(t);
    p.hands = belly * reach - len * (0.4f * reach);
    return p;
}

void pureChecks()
{
    const float m2u = units::metresToUnits();
    const float arm = 0.85f * m2u;
    // Every roll, a few neck bends and lines: the roll read back; the line where the head's right is not straight up.
    float worstRoll = 0.f, worstAxis = 0.f, worstHands = 0.f;
    for (const float axis : {0.f, 70.f, -135.f})
    {
        for (int r = -180; r < 180; r += 30)
        {
            for (const float bend : {-40.f, 0.f, 45.f, 90.f})
            {
                const Pose           p = pose(axis, static_cast<float>(r), bend, 0.25f * m2u);
                const proneroll::Cue c = proneroll::read(p.fwd, p.right, p.up, p.hands, 0.5f, arm, &axis);
                worstRoll              = za::max(worstRoll, off(c.roll, static_cast<float>(r)));
                worstHands             = za::max(worstHands, off(c.handRoll, static_cast<float>(r)));
                if (c.axisSure > 0.3f)
                {
                    worstAxis = za::max(worstAxis, off(c.axisYaw, axis));
                }
            }
        }
    }
    check(worstRoll < 2.f,
          "reading: every roll (-180..150 by 30, neck -40..90, 3 lines) read back within %.2f deg (< 2)",
          worstRoll);
    check(worstAxis < 2.f, "reading: the body's line from a level head's right within %.2f deg (< 2)", worstAxis);
    check(worstHands < 2.f, "reading: the hands out of the belly's side read the roll within %.2f deg (< 2)", worstHands);

    // The filter: lying on the belly, rolling over onto the right side in a second, on to the back, jittering at the
    // back's line, up again.
    proneroll::Tuning tune;
    proneroll::Filter f;
    const float       axis = 30.f;
    const auto        run  = [&](float roll, float bend, int frames, bool lying, float* maxStep = nullptr)
    {
        for (int i = 0; i < frames; i++)
        {
            const Pose  p      = pose(axis, roll, bend, 0.25f * m2u);
            const float before = f.roll;
            proneroll::step(f,
                            proneroll::read(p.fwd, p.right, p.up, p.hands, 0.5f, arm, f.axisKnown ? &f.axisYaw : nullptr),
                            lying,
                            DT,
                            tune);
            if (maxStep)
            {
                *maxStep = za::max(*maxStep, off(f.roll, before));
            }
        }
    };
    run(0.f, 80.f, 72, true);
    check(f.side == proneroll::Side::Belly && !f.pouch && off(f.roll, 0.f) < 1.f && f.confidence > 0.8f,
          "filter: belly down, looking ahead: %s, roll %.1f, confidence %.2f, pouch %s (out of reach)",
          proneroll::sideName(f.side),
          f.roll,
          f.confidence,
          f.pouch ? "reachable" : "out of reach");
    float          step    = 0.f;
    const unsigned changes = f.sideChanges;
    for (int i = 1; i <= 72; i++)
    {
        run(90.f * static_cast<float>(i) / 72.f, 80.f - 80.f * static_cast<float>(i) / 72.f, 1, true, &step);
    }
    run(90.f, 0.f, 72, true, &step);
    check(f.side == proneroll::Side::Right && f.pouch && off(f.roll, 90.f) < 2.f && f.sideChanges - changes == 1u &&
              step < 3.f && off(f.axisYaw, axis) < 2.f,
          "filter: rolled onto the right side in 1 s: %s (%u change), roll %.1f, largest step %.2f deg (< 3), line %.1f (%.0f), "
          "pouch %s",
          proneroll::sideName(f.side),
          f.sideChanges - changes,
          f.roll,
          step,
          f.axisYaw,
          axis,
          f.pouch ? "reachable" : "out of reach");
    run(180.f, 30.f, 108, true);
    check(f.side == proneroll::Side::Back && f.pouch && off(f.roll, 180.f) < 2.f && off(f.axisYaw, axis) < 2.f,
          "filter: on the back: %s, roll %.1f, line %.1f, pouch %s",
          proneroll::sideName(f.side),
          f.roll,
          f.axisYaw,
          f.pouch ? "reachable" : "out of reach");
    const unsigned before = f.sideChanges;
    for (int i = 0; i < 36; i++)
    {
        run(i % 2 ? 127.f : 143.f, 0.f, 4, true); // (about the back's line at 135, 8 each way, every 4 frames)
    }
    check(f.sideChanges == before && f.side == proneroll::Side::Back,
          "filter: a head jittering 8 deg about the back's line "
          "for 2 s: %u side changes (0), %s",
          f.sideChanges - before,
          proneroll::sideName(f.side));
    run(0.f, 0.f, 144, false);
    check(f.side == proneroll::Side::Belly && f.pouch && off(f.roll, 0.f) < 2.f && f.share < 0.01f,
          "filter: up again: roll %.1f, share %.2f, pouch %s",
          f.roll,
          f.share,
          f.pouch ? "reachable" : "out of reach");
}

// ---- In a headset game (the mock) ----

struct GamePose
{
    const char*     name;
    float           pitch, yaw, roll; // the mock's head (pitch up, yaw left, roll right side up)
    float           main[3], offh[3]; // the mock's hands (tracking space, metres)
    float           expect;           // the roll (+ left side up)
    proneroll::Side side;
};

constexpr float EYE     = 0.28f; // metres over the play space's floor: lying down
const GamePose  poses[] = {
    {"belly, looking ahead", 0.f, 0.f, 0.f, {0.15f, 0.10f, -0.35f}, {-0.15f, 0.10f, -0.35f}, 0.f, proneroll::Side::Belly},
    {"belly, looking down", -40.f, 0.f, 0.f, {0.15f, 0.10f, -0.35f}, {-0.15f, 0.10f, -0.35f}, 0.f, proneroll::Side::Belly},
    {"right side", 0.f, 90.f, -90.f, {-0.25f, 0.20f, 0.05f}, {-0.20f, 0.12f, 0.f}, 90.f, proneroll::Side::Right},
    {"back, looking up", 80.f, 180.f, 0.f, {0.12f, 0.55f, 0.20f}, {-0.12f, 0.55f, 0.20f}, 180.f, proneroll::Side::Back},
    {"left side", 0.f, -90.f, 90.f, {0.25f, 0.20f, 0.05f}, {0.20f, 0.12f, 0.f}, -90.f, proneroll::Side::Left},
    {"belly again", 0.f, 0.f, 0.f, {0.15f, 0.10f, -0.35f}, {-0.15f, 0.10f, -0.35f}, 0.f, proneroll::Side::Belly},
};
constexpr int POSES = sizeof(poses) / sizeof(poses[0]);

enum Phase : int
{
    Off,
    SetPose,
    Settle,
    Reach,
    Sweep,
    Jitter,
    Done,
};

struct Game
{
    Phase    phase{Off};
    int      pose{0};
    int      frames{0};
    int      total{0};
    float    lastDrawn{0.f};
    float    drawnStep{0.f};
    unsigned changesAt{0};
    bool     pouchAt{false};
    int      pouchFlips{0};
    bool     expectReach{false};
    bool     pouchOn{false};
};

Game game; // seat-shared: a test's own (one at a time, the local body)

// The drawn body's roll: its chest's front (the bone's third axis) about the body's length.
[[nodiscard]] float drawnRollOf(const Body& b)
{
    const glm::vec3 front = b.bones[Chest].rot[2];
    const glm::vec3 r0    = geom::safeNormalize(glm::cross(b.fwd, geom::up), -b.left);
    return glm::degrees(za::atan2(-glm::dot(front, r0), -glm::dot(front, geom::up)));
}

void mockPose(float pitch, float yaw, float roll, const float* main, const float* offh)
{
    Cbuf_InsertText(
        va("vr_mock_hand head 0 %g 0 %g %g %g\nvr_mock_hand main %g %g %g\nvr_mock_hand off %g %g %g\n",
           EYE,
           pitch,
           yaw,
           roll,
           main[0],
           main[1],
           main[2],
           offh[0],
           offh[1],
           offh[2]));
}

// The sweep's and the jitter's pose: lying on the belly looking ahead, rolled `roll` by the mock (right side up: the
// drawn roll is its negative), the hands turned with the head about its forward.
void rolledPose(float roll)
{
    const float a = glm::radians(roll);
    float       hands[2][3];
    for (int h = 0; h < 2; h++)
    {
        const float x = h == 0 ? 0.15f : -0.15f, y = -0.18f;
        hands[h][0] = x * za::cos(a) - y * za::sin(a);
        hands[h][1] = EYE + x * za::sin(a) + y * za::cos(a);
        hands[h][2] = -0.35f;
    }
    mockPose(0.f, 0.f, roll, hands[0], hands[1]);
}

void finish(const char* why)
{
    if (why)
    {
        check(false, "%s", why);
    }
    Cbuf_InsertText("vr_mock_hand head\nvr_mock_hand main\nvr_mock_hand off\n");
    game.phase = Off;
    tally.verdict(NAME);
}

void settledChecks(const Body& b, const hands::State& s, const GamePose& p)
{
    auto&                    bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    const proneroll::Filter& f         = proneroll::now();
    check(off(f.roll, p.expect) < 12.f && f.side == p.side && f.confidence > 0.5f,
          "%s: the estimate %.1f (%.0f), %s, confidence %.2f",
          p.name,
          f.roll,
          p.expect,
          proneroll::sideName(f.side),
          f.confidence);
    const float drawn = drawnRollOf(b);
    check(off(drawn, f.roll) < 10.f,
          "%s: the drawn chest rolled %.1f (the estimate %.1f, lying %.2f)",
          p.name,
          drawn,
          f.roll,
          bodyPitch.lying);
    const glm::vec3 org    = s.playerOrigin;
    const float     floorZ = worldtrace::world(org, org - glm::vec3{0.f, 0.f, 256.f}, true).endpos[2];
    const float     f0 = b.bones[FootL].pos.z - floorZ, f1 = b.bones[FootR].pos.z - floorZ;
    const float     stack  = za::abs(f0 - f1);
    const bool      onSide = p.side == proneroll::Side::Right || p.side == proneroll::Side::Left;
    check(za::min(f0, f1) > -1.f && (onSide ? stack > 2.f : stack < 2.f),
          "%s: the feet %.1f and %.1f over the floor (%s: %.1f apart in height)",
          p.name,
          f0,
          f1,
          onSide ? "on a side, stacked: > 2" : "side by side: < 2",
          stack);
    const bool reach = p.side != proneroll::Side::Belly;
    check(proneroll::pouchBlocked() == !reach,
          "%s: the ammo pouch %s",
          p.name,
          proneroll::pouchBlocked() ? "out of reach" : "within reach");
}

void rollFrame(const Body& b, const hands::State& s)
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    Game& g         = game;
    g.frames++;
    g.total++;
    if (g.total > 72 * 90)
    {
        finish("timed out");
        return;
    }
    const proneroll::Filter& f = proneroll::now();
    switch (g.phase)
    {
        case SetPose:
        {
            const GamePose& p = poses[g.pose];
            mockPose(p.pitch, p.yaw, p.roll, p.main, p.offh);
            g.phase     = Settle;
            g.frames    = 0;
            g.drawnStep = 0.f;
            g.lastDrawn = drawnRollOf(b);
            break;
        }
        case Settle:
        {
            const float drawn = drawnRollOf(b);
            if (bodyPitch.lying > 0.9f)
            {
                g.drawnStep = za::max(g.drawnStep, off(drawn, g.lastDrawn));
            }
            g.lastDrawn        = drawn;
            const bool settled = g.frames >= 36 && bodyPitch.lying > 0.99f && za::abs(bodyPitch.rate) < 0.5f &&
                                 off(f.target, f.roll) < 1.f &&
                                 za::abs(f.confidence - proneroll::lastCue().strength) < 0.02f;
            if (g.frames > 72 * 8)
            {
                finish(va("%s: timed out settling (lying %.2f, roll %.1f to %.1f)",
                          poses[g.pose].name,
                          bodyPitch.lying,
                          f.roll,
                          f.target));
                return;
            }
            if (!settled)
            {
                break;
            }
            const GamePose& p = poses[g.pose];
            settledChecks(b, s, p);
            if (g.pose > 0)
            {
                check(g.drawnStep < 8.f,
                      "%s: from the last pose, the drawn roll's largest step %.2f deg a frame (< 8)",
                      p.name,
                      g.drawnStep);
            }
            g.pouchOn = body::ammoPouchEnabled();
            if (!g.pouchOn)
            {
                Con_Printf("%s: the ammo pouch is off (vr_reload_mode 3): its hotspot not tried\n", NAME);
                g.phase  = ++g.pose < POSES ? SetPose : Sweep;
                g.frames = 0;
                break;
            }
            // The main hand on the pouch.
            const glm::vec3 at = body::ammoPouchPosition(s);
            Cbuf_InsertText(va("vr_mock_hand_to main %g %g %g\n", at.x, at.y, at.z));
            g.expectReach = p.side != proneroll::Side::Belly;
            g.phase       = Reach;
            g.frames      = 0;
            break;
        }
        case Reach:
            if (g.frames < 8)
            {
                break;
            }
            check((s.hotspot[HAND_MAIN] == body::HS_AMMO_POUCH) == g.expectReach,
                  "%s: the main hand on the pouch (%.1f from it): %s",
                  poses[g.pose].name,
                  glm::distance(s.pos[HAND_MAIN], body::ammoPouchPosition(s)),
                  s.hotspot[HAND_MAIN] == body::HS_AMMO_POUCH ? "takes from it" : "does not");
            g.phase     = ++g.pose < POSES ? SetPose : Sweep;
            g.frames    = 0;
            g.changesAt = f.sideChanges;
            g.drawnStep = 0.f;
            g.lastDrawn = drawnRollOf(b);
            break;
        case Sweep:
        {
            // Over a second from the belly to the right side (the mock's roll 0 to -90), then held a second.
            const float t = za::min(1.f, static_cast<float>(g.frames) / 72.f);
            rolledPose(-90.f * t);
            const float drawn = drawnRollOf(b);
            g.drawnStep       = za::max(g.drawnStep, off(drawn, g.lastDrawn));
            g.lastDrawn       = drawn;
            if (g.frames == 1)
            {
                g.changesAt = f.sideChanges;
            }
            if (g.frames < 144)
            {
                break;
            }
            check(f.side == proneroll::Side::Right && f.sideChanges - g.changesAt == 1u && g.drawnStep < 5.f &&
                      off(drawn, 90.f) < 12.f,
                  "rolling over onto the right side in 1 s: %s (%u side change), the drawn roll %.1f, its largest step %.2f deg a "
                  "frame (< 5)",
                  proneroll::sideName(f.side),
                  f.sideChanges - g.changesAt,
                  drawn,
                  g.drawnStep);
            g.phase      = Jitter;
            g.frames     = 0;
            g.changesAt  = f.sideChanges;
            g.pouchAt    = proneroll::pouchBlocked();
            g.pouchFlips = 0;
            break;
        }
        case Jitter:
        {
            // About 45 (the belly's and the side's line; the pouch's at 55 with its margin): 38 and 52 every 4 frames, 3 s.
            rolledPose((g.frames / 4) % 2 ? -38.f : -52.f);
            if (proneroll::pouchBlocked() != g.pouchAt)
            {
                g.pouchAt = !g.pouchAt;
                g.pouchFlips++;
            }
            if (g.frames < 216)
            {
                break;
            }
            check(f.sideChanges == g.changesAt && g.pouchFlips <= 1,
                  "a head jittering 7 deg about 45 for 3 s: %u side changes (0), the pouch switched %d times (at most 1), roll %.1f",
                  f.sideChanges - g.changesAt,
                  g.pouchFlips,
                  f.roll);
            finish(nullptr);
            break;
        }
        default:
            break;
    }
}

// vr_prone_roll_test: the reading's checks at once, then the headset game's (vrActive: the mock).
void rollTest_f()
{
    tally.reset();
    pureChecks();
    if (!vrActive() || cls.state != ca_connected || !qvr::localpose::host().avatar.hull(CL_SeatIndex()).active)
    {
        Con_Printf("%s: no headset game here (the mock, a map): the reading's checks only\n", NAME);
        tally.verdict(NAME);
        return;
    }
    proneroll::reset();
    game       = Game{};
    game.phase = SetPose;
}

} // namespace

void rollTestFrame(const Body& b, const hands::State& s)
{
    if (game.phase != Off)
    {
        rollFrame(b, s);
    }
}

void initRoll()
{
    Cmd_AddCommand("vr_prone_roll_test", rollTest_f);
}

} // namespace qvr::avatar::detail
