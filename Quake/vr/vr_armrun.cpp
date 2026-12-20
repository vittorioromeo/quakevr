// vr_armrun.cpp -- see vr_armrun.hpp.
//
// The detector (armsprint2, his note 2026-12-02: "As long as I'm swinging them in an alternate fashion, then he should
// register it as a valid pump"): each hand's velocity against the head's (the controller's own: the same real motion
// in bullet time), in the body's frame (the head's level forward, its right, up). The two hands' motion in the
// forward-up plane splits into the opposite part (half their difference) and the common part (half their sum): arms
// swinging in turn are all opposite, one hand alone half and half, two hands on one gun all common. The alternation is
// the opposite part's share of both (their squares over a pump, the pump's own; the readout's live one averaged over
// correlationSeconds: 1 in turn, 0.5 one hand, 0 together). The swing's line is the opposite part's main direction in
// that plane (its averaged covariance's leading axis: forward-back with the hands at the sides, slanted or up-down
// pumping fists by the chest), wherever the hands are. A pump is a half swing along that line: it starts when the
// opposite motion turns (past pumpTurnSpeed the other way) and is judged as the next one starts: its top speed, its
// travel, its time (half a swing: 0.5 / vr_armrun_maxhz
// .. 0.5 / vr_armrun_minhz), the alternation and its share along the line (not circling or across). vr_armrun_swings
// good pumps in a row, each within chainGap of the last, is running. Hands moving together resets the count (aiming a
// gun, one gun's two-handed bob). The intensity (0 the base speed, 1 the sprint) eases towards running's 1 or 0 over
// vr_armrun_rampup / vr_armrun_rampdown.
//
// armsprint3 (his notes 2026-12-03): "a general leniency multiplier ... a single value that sort of makes it all around
// more lenient or less lenient" (vrtesthall_2026-12-03_00-50-25): vr_armrun_leniency scales every threshold at once
// (limits()); "make this not detect grips, only actual gunfire ... add an option" (vrtesthall_2026-12-03_00-54-25): the
// trigger no longer pauses it; a real shot does (fired, QVR_SVC_FIRED), and only with vr_armrun_firestop (off).

#include "vr_seat_observations.hpp"
#include "vr_local_motion.hpp"
#include "vr_armrun_hosted.hpp"
#include "vr_armrun.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_flatplay.hpp"
#include "vr_climb.hpp"
#include "vr_client.hpp"
#include "vr_foegrab.hpp"
#include "vr_twohand.hpp"
#include "vr_setup.hpp"
#include "vr_testkit.hpp"
#include "vr_weapons.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_mock.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_reload.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_stealth.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "vr_tunables_api.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "q_stdinc.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "keys.h"
#include "host.h"
#include "progs.h"
#include "world.h"

namespace qvr::armrun
{
namespace
{

constexpr float pumpTurnSpeed      = 0.12f; // m/s the other way along the line: a pump turns (under it, jitter)
constexpr float correlationSeconds = 0.6f;  // the alternation's and the line's averaging time
constexpr float correlationLeast   = 0.01f; // (m/s)^2: hands moving less (both parts' mean squares) don't alternate
constexpr float togetherShare      = 0.35f; // an alternation under this: the hands moving together (aiming)
constexpr float axisSeed           = 0.70710678f; // the line's start, half forward, half up (never square to a swing)
constexpr float firingHold         = 0.5f; // seconds after a shot that the hand is still firing (vr_armrun_firestop)
// sprintsnd: the hands swinging in turn right now (armsInTurn): the slower at least this share of the faster's speed,
// the two at least this far apart (cosine; -0.5: 120 degrees), the faster at least mirrorLeast m/s.
constexpr float mirrorShare = 0.5f;
constexpr float mirrorCos   = -0.5f;
constexpr float mirrorLeast = 0.3f;

// The hands' pump along the swing's line: one way (+1) or the other (-1) since its last turn.
struct Pump
{
    float sign{0.f};     // 0: none yet
    float time{0.f};     // seconds
    float travel{0.f};   // metres its way
    float peak{0.f};     // m/s its way, at most
    float along{0.f};    // metres along the line, either way
    float total{0.f};    // metres of the opposite motion in all (across too)
    float anti{0.f};     // the opposite motion's square over it, (m/s)^2 s (forward-up)
    float together{0.f}; // and the common motion's
};

// The last pump judged (the readout's).
struct Judged
{
    bool        any{false};
    float       time{0.f};
    float       travel{0.f};
    float       peak{0.f};
    float       share{0.f};
    float       alternation{0.f};
    float       tilt{0.f};    // the line's degrees from forward-back towards up-down
    const char* why{nullptr}; // null: a good pump
};

struct Detector
{
    int         owner{-1};
    Pump        pump;
    float       anti{0.f};     // the averaged squares of the hands' opposite motion (half their difference), (m/s)^2
    float       together{0.f}; // and of their common motion (half their sum)
    float       cff{0.f};      // the opposite motion's averaged covariance (forward, up)
    float       cfu{0.f};
    float       cuu{0.f};
    float       axisF{axisSeed}; // the swing's line in the body's forward-up plane (a unit vector)
    float       axisU{axisSeed};
    float       alternation{0.f}; // anti / (anti + together): 1 in turn, 0.5 one hand, 0 together
    float       along{0.f};       // the opposite motion along the line now (m/s; the readout)
    int         good{0};          // good pumps in a row
    float       sinceGood{1e9f};  // seconds since the last good pump
    bool        swinging{false};
    float       intensity{0.f}; // 0 the base speed, 1 the sprint
    const char* busy{nullptr};  // why nothing is detected now (null: watching)
    Judged      last;
    int         goodPumps{0}; // since the report
    int         badPumps{0};
    float       topIntensity{0.f};
    double      lastRealtime{-1.0};
    float       speed{0.f}; // the stick's asked speed, last move with it
    float       walk{0.f};  // the full push's walking and running speeds, last asked
    float       run{0.f};
    double      firedAt[HAND_COUNT]{-1.0, -1.0}; // each hand's last shot (cl.time; fired), -1 none
    int         shots{0};                        // the shots seen (the test's)
    int         swishes{0};                      // the melee's swishes and whooshes heard (noteSwish; the test's)
    int         swishesRunning{0};               // ... of them while runningArms (sprintsnd: a blow mid-sprint)
    glm::vec3   rel[HAND_COUNT]{glm::vec3{0.f}, glm::vec3{0.f}}; // this move's hand velocities (detect; 0 busy)
};
Detector detector; // seat-shared: the headset's hands (one headset, one VR player)

// vr_armrun_test's cases, in order (testCases).
enum class TestKind
{
    Base,   // still hands: the base speed
    Rise,   // the motion lifts the speed to the sprint
    Stop,   // the motion stopped: back to the base after the grace, eased
    Stay,   // the motion never lifts it over the base
    Fire,   // the same, paused "firing" (a gun firing with vr_armrun_firestop on)
    Off,    // vr_armrun 0: the plain walk
    Crouch, // the player's ground speed: the stick's, times vr_crouch_speed_scale with the head lowered (armsprint3)
    Punch, // sprintsnd: sprinting 5 s (no swish), then a blow (TestCase::then) heard while the running arms still count
};

constexpr int testPinCount = 20; // testPins

struct ArmrunTest
{
    bool           active{false};
    int            phase{0};
    int            frames{0};
    int            started{-1}; // the frame the case's motion started (-1: waiting for the base speed first)
    testkit::Tally tally;
    float          most{0.f};     // the case's highest asked speed
    float          least{1e9f};   // and lowest
    int            reachedAt{-1}; // the frame it reached its goal (Rise: the sprint; Stop: the first drop)
    bool           falls{false};  // the asked speed fell while it should rise
    float          prev{0.f};
    glm::vec3      start{0.f};
    bool           sawFiring{false};  // paused "firing" seen in the case
    int            shots{0};          // the shots seen before the case (detector.shots)
    int            swishes{0};        // the melee swishes heard before the case (detector.swishes)
    int            swishesRunning{0}; // Punch: those heard while runningArms before the blow (detector.swishesRunning)
    int            stage{0};          // Punch: 0 sprinting, 1 the pumping stopped, 2 the blow
    int            stageAt{0};        // Punch: the frame (ran) its stage began
    bool           runningAtBlow{false}; // Punch: runningArms as the blow began
    float          speedSum{0.f};        // Crouch: the player's ground speed summed over the case's last half second
    int            speedFrames{0};
    float          askedSum{0.f}; // ... and the stick's asked
    // Put back at the end.
    float armrun{0.f};
    float alwaysrun{0.f};
    char  pinned[testPinCount][32]{}; // testPins' values before
};
ArmrunTest test; // seat-shared: a console test of the headset's player

[[nodiscard]] float rampSeconds(float s)
{
    return za::max(s, 0.001f);
}

// What counts as swinging the arms: the tunables scaled by the leniency (vr_armrun_leniency, l: 1 as they are). More
// lenient: the least speed, travel and share along the line over l, the slowest swing l times slower and the fastest l
// times faster, the alternation's margin over one hand alone (0.5) over l (never one hand alone), the pumps to start
// over l (at least 1) and the grace l times longer.
struct Limits
{
    float minSpeed;
    float minAmp;
    float minHz;
    float maxHz;
    float alt;
    float axis;
    float grace;
    int   swings;
};

[[nodiscard]] Limits limits()
{
    const float l   = za::clamp(vr_armrun_leniency.value, 0.25f, 4.f);
    const float alt = vr_armrun_alt.value;
    return Limits{vr_armrun_minspeed.value / l,
                  vr_armrun_minamp.value / l,
                  za::max(vr_armrun_minhz.value, 0.05f) / l,
                  za::max(vr_armrun_maxhz.value, 0.1f) * l,
                  alt > 0.5f ? 0.5f + (alt - 0.5f) / l : alt / l,
                  vr_armrun_axis.value / l,
                  vr_armrun_grace.value * l,
                  za::max(1, static_cast<int>(vr_armrun_swings.value / l + 0.5f))};
}

// The longest pump that counts (half a swing at the slowest).
[[nodiscard]] float longestPump()
{
    return 0.5f / limits().minHz;
}

// The longest a run of good pumps waits for the next: the grace, never less than the longest pump (the slowest swing
// that counts keeps counting).
[[nodiscard]] float chainGap()
{
    return za::max(limits().grace, longestPump());
}

// Whether `hand` fired a gun in the last firingHold (cl.time from a map before: not).
[[nodiscard]] bool firedLately(int hand)
{
    const double at = detector.firedAt[hand];
    return at >= 0.0 && cl.time >= at && cl.time - at < static_cast<double>(firingHold);
}

// Why no hand can swing now (null: they can). (Not the grip: in a headset a held weapon is a held grip. Not the
// trigger: a press that fires nothing, a grab or a melee swing; a real shot only with vr_armrun_firestop.)
[[nodiscard]] const char* busyNow(const hands::State& s)
{
    if (!s.valid)
    {
        return "no hands tracked";
    }
    if (cl.stats[STAT_HEALTH] <= 0 || cl.intermission)
    {
        return "dead or the intermission";
    }
    if (cl.inwater)
    {
        return "swimming";
    }
    if (twohand::aiming())
    {
        return "aiming two-handed";
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        if (climb::holding(h))
        {
            return "climbing";
        }
        if (vr_armrun_firestop.value != 0.f && firedLately(h))
        {
            return "firing";
        }
        if (foegrab::holding(h))
        {
            return "holding a foe";
        }
        // (Not a held prop or melee weapon: his note vrtesthall_2026-12-03_00-54-25, "players might actually want to
        // fire or swing a melee weapon while they run". The hand holding it swings as any other: a prop carried in
        // one hand pumps with its arm; one carried in both moves the hands together, which never counts.)
    }
    return nullptr;
}

void resetSwing(Detector& d)
{
    d.pump     = Pump{};
    d.anti     = 0.f;
    d.together = 0.f;
    d.cff = d.cfu = d.cuu = 0.f;
    d.axisF = d.axisU = axisSeed;
    d.alternation     = 0.f;
    d.along           = 0.f;
    d.good            = 0;
    d.sinceGood       = 1e9f;
    d.swinging        = false;
}

// The line's degrees from forward-back towards up-down (0..90).
[[nodiscard]] float lineTilt(const Detector& d)
{
    return glm::degrees(za::atan2(za::fabs(d.axisU), za::fabs(d.axisF)));
}

// A pump ended: good or why not.
void judge(Detector& d, const Pump& p)
{
    const Limits lim      = limits();
    const float  shortest = 0.5f / lim.maxHz;
    const float  share    = p.total > 1e-4f ? p.along / p.total : 0.f;
    const float  a        = p.anti + p.together > 0.f ? p.anti / (p.anti + p.together) : 0.f; // the pump's own
    const char*  why      = p.peak < lim.minSpeed    ? "too slow a pump"
                            : p.travel < lim.minAmp  ? "too short a pump"
                            : p.time < shortest      ? "too quick"
                            : p.time > longestPump() ? "too slow a swing"
                            : a < togetherShare      ? "hands together"
                            : a < lim.alt            ? "hands not in turn (one hand?)"
                            : share < lim.axis       ? "not along a line (circling or across)"
                                                     : nullptr;
    d.last                = Judged{true, p.time, p.travel, p.peak, share, a, lineTilt(d), why};
    if (test.active)
    {
        Con_DPrintf("armrun test:   pump %.2f s, %.2f m, %.2f m/s, alternation %.2f, line %.0f deg, on it %.2f: %s\n",
                    static_cast<double>(p.time),
                    static_cast<double>(p.travel),
                    static_cast<double>(p.peak),
                    static_cast<double>(a),
                    static_cast<double>(d.last.tilt),
                    static_cast<double>(share),
                    why ? why : "GOOD");
    }
    if (why)
    {
        ++d.badPumps;
        if (a < togetherShare && p.peak >= lim.minSpeed)
        {
            d.good = 0; // hands together: aiming
        }
        return;
    }
    ++d.goodPumps;
    ++d.good;
    d.sinceGood = 0.f;
}

// sprintsnd: the two hands moving in turn this move (rel: the slower at least mirrorShare of the faster, the two at
// least mirrorCos apart, the faster at least mirrorLeast): the sprint's pump, never one hand's blow.
[[nodiscard]] bool mirroredNow(const Detector& d)
{
    const float a    = glm::length(d.rel[0]);
    const float b    = glm::length(d.rel[1]);
    const float fast = za::max(a, b);
    return fast >= mirrorLeast && za::min(a, b) >= mirrorShare * fast && glm::dot(d.rel[0], d.rel[1]) <= mirrorCos * a * b;
}

// One frame of the hands' velocities against the head in the body's frame `rel` (m/s: x forward, y right, z up),
// `busy` why none count.
void detect(Detector& d, const glm::vec3* rel, const char* busy, float dt)
{
    d.busy   = busy;
    d.rel[0] = rel[0];
    d.rel[1] = rel[1];
    if (busy)
    {
        resetSwing(d);
    }
    else
    {
        const float af = 0.5f * (rel[0].x - rel[1].x); // the opposite motion: forward, up, across
        const float au = 0.5f * (rel[0].z - rel[1].z);
        const float ar = 0.5f * (rel[0].y - rel[1].y);
        const float sf = 0.5f * (rel[0].x + rel[1].x); // the common motion
        const float su = 0.5f * (rel[0].z + rel[1].z);
        const float k  = za::min(1.f, dt / correlationSeconds);
        d.anti += k * (af * af + au * au - d.anti);
        d.together += k * (sf * sf + su * su - d.together);
        d.cff += k * (af * af - d.cff);
        d.cfu += k * (af * au - d.cfu);
        d.cuu += k * (au * au - d.cuu);
        d.alternation = d.anti + d.together > correlationLeast ? d.anti / (d.anti + d.together) : 0.f;
        // The line: one power iteration a frame on the covariance (it never flips the line's way: the covariance is
        // positive semi-definite).
        const float nf = d.cff * d.axisF + d.cfu * d.axisU;
        const float nu = d.cfu * d.axisF + d.cuu * d.axisU;
        const float n  = za::sqrt(nf * nf + nu * nu);
        if (n > 1e-6f)
        {
            d.axisF = nf / n;
            d.axisU = nu / n;
        }
        const float v = af * d.axisF + au * d.axisU;
        d.along       = v;
        d.sinceGood += dt;
        Pump&       p   = d.pump;
        const float way = v >= pumpTurnSpeed ? 1.f : v <= -pumpTurnSpeed ? -1.f : 0.f;
        if (way != 0.f && way != p.sign)
        {
            if (p.sign != 0.f)
            {
                judge(d, p);
            }
            p = Pump{way};
        }
        if (p.sign != 0.f)
        {
            p.time += dt;
            p.travel += za::max(0.f, v * p.sign) * dt;
            p.peak = za::max(p.peak, v * p.sign);
            p.along += za::fabs(v) * dt;
            p.total += za::sqrt(af * af + au * au + ar * ar) * dt;
            p.anti += (af * af + au * au) * dt;
            p.together += (sf * sf + su * su) * dt;
        }
        if (d.sinceGood > chainGap())
        {
            d.good = 0;
        }
        d.swinging = d.good >= limits().swings;
    }
    d.intensity    = d.swinging ? za::min(1.f, d.intensity + dt / rampSeconds(vr_armrun_rampup.value))
                                : za::max(0.f, d.intensity - dt / rampSeconds(vr_armrun_rampdown.value));
    d.topIntensity = za::max(d.topIntensity, d.intensity);
}

[[nodiscard]] float speedShare(float intensity)
{
    const float base = vr_armrun_base.value;
    return base + (vr_armrun_sprint.value - base) * intensity;
}

// The detector's state, a line each (the readout and the report).
void describe(char* out, int size)
{
    const Detector& d = detector;
    const Judged&   j = d.last;
    char            last[200];
    if (!j.any)
    {
        q_strlcpy(last, "no pump yet", sizeof(last));
    }
    else
    {
        q_snprintf(last,
                   sizeof(last),
                   "last pump: %.2f s, %.2f m, %.1f m/s, alternation %.2f, line %.0f deg up, on it %.2f: %s",
                   static_cast<double>(j.time),
                   static_cast<double>(j.travel),
                   static_cast<double>(j.peak),
                   static_cast<double>(j.alternation),
                   static_cast<double>(j.tilt),
                   static_cast<double>(j.share),
                   j.why ? j.why : "GOOD");
    }
    q_snprintf(out,
               size,
               "Arm-swing sprint: %s%s\n"
               "speed %.2f of the way walk to run (intensity %.2f), stick %.0f u/s\n"
               "pumps in a row %d of %d, last good %.1f s ago\n"
               "alternation %.2f (needs %.2f), swing %.1f m/s along a line %.0f deg up from forward, leniency %.2f\n"
               "%s\n"
               "since the report: %d good pumps, %d not, top intensity %.2f",
               !on()        ? "OFF"
               : d.busy     ? "paused: "
               : d.swinging ? "SPRINTING"
                            : "watching",
               d.busy && on() ? d.busy : "",
               static_cast<double>(speedShare(d.intensity)),
               static_cast<double>(d.intensity),
               static_cast<double>(d.speed),
               d.good,
               limits().swings,
               static_cast<double>(za::min(d.sinceGood, 99.f)),
               static_cast<double>(d.alternation),
               static_cast<double>(limits().alt),
               static_cast<double>(d.along),
               static_cast<double>(lineTilt(d)),
               static_cast<double>(za::clamp(vr_armrun_leniency.value, 0.25f, 4.f)),
               last,
               d.goodPumps,
               d.badPumps,
               static_cast<double>(d.topIntensity));
}

void armrunReport_f()
{
    char text[1024];
    describe(text, static_cast<int>(sizeof(text)));
    Con_Printf("%s\n", text);
    detector.goodPumps = detector.badPumps = 0;
    detector.topIntensity                  = 0.f;
}

// ---- vr_armrun_test ----------------------------------------------------------------------------------------------
// In a headset (the mock), on a map: the moving stick held fully forward with vr_armrun on (cl_alwaysrun 0), the player
// put back where he started whenever he has gone 256 units. The cases (testCases), each but Stop waiting (up to 3 s,
// still hands at the case's place) for the base speed first, then moving the hands (vr_mock_armpump: period, metres
// either side, the line's tilt up from forward, in turn / together / one hand):
//   Base: still hands ask the base speed (walk + base share of the way to the run);
//   Rise: the speed rises (never falling) to the sprint within 3 s and stays there a second: hands in front, at the
//     sides, by the chest (mostly up and down), low by the legs, slow small swings, fast swings, both grips held;
//   Stop: the pumping stopped: the speed holds through the chain gap (from the last good pump: up to half a swing
//     before the stop), then eases down over the ramp down (no cliff), back at the base within the gap, the ramp down
//     and half a second;
//   Stay: never over the base: one hand pumping alone, a one-handed chop (vr_mock_swing), both hands swinging one
//     weapon, both bobbing together (a two-handed aim), both swinging together at the sides, slow sweeps in turn;
//   Off: vr_armrun 0, the hands pumping: the stick asks the plain walk;
//   Punch (sprintsnd): 5 s sprinting with no melee sound, then a punch (or the axe's swing) heard while the running
//     arms still count: at once, or 0.3 s after the pumping stopped.
// Ends "armrun test: N passed, M failed".
constexpr int   testFps          = 72;
constexpr int   testSettleFrames = 3 * testFps;
constexpr float testRoom         = 256.f;
constexpr float testTolerance    = 1.5f; // u/s

// Where the hands are (tracking space metres: +x right, +y up, -z forward; the mock's head at 1.7 m).
struct TestPlace
{
    const char* name;
    float       x, y, z; // the main hand's (the off hand's mirrored)
};
const TestPlace testPlaces[] = {
    {"in front", 0.f, 0.f, 0.f}, // the standing pose's (chest height, 40 cm ahead)
    {"at the sides", 0.25f, 0.85f, 0.f},
    {"by the chest", 0.12f, 1.35f, -0.15f},
    {"by the legs", 0.18f, 0.7f, -0.12f},
};

struct TestCase
{
    const char* name;
    TestKind    kind;
    int         place;
    float       pump;  // vr_mock_armpump: seconds a swing (0: none)
    float       amp;   // metres either side
    float       tilt;  // the line's degrees up from forward
    bool        sync;  // both hands together
    bool        one;   // the main hand alone
    float       swing; // vr_mock_swing (0: none)
    bool        swingBoth;
    bool        grip;          // both grips held (weapons in hand)
    float       leniency{1.f}; // vr_armrun_leniency
    int trigger{0}; // the main hand's trigger held (+attack): 1 a gun that fires, 2 the axe (no shot), 3 the axe, no trigger
    bool  firestop{false}; // vr_armrun_firestop
    bool  shipped{false};  // the shipped thresholds and speeds (his), not the test's own (testPins)
    float head{0.f};       // Crouch: the mock's head this high (tracking metres; 0: the standing pose's 1.7)
    bool  walk{false};     // Crouch: vr_armrun 0, the plain walk
    bool  shortCal{false}; // Crouch: his shorter calibration (testShortEyes, testShortFloor); head 0 his standing
    bool  punch{false};    // Stay: a blow, its melee swish heard (noteSwish)
    int   then{0}; // Punch: 1 a punch while sprinting, 2 a punch just after the pumping stopped, 3 the axe's swing
};

// The settings the test runs with (put back at the end): its own thresholds and speeds (armsprint2's defaults, so his
// tweaks to the shipped ones never move its cases; `shipped` cases take the shipped ones), the leniency 1, firing not
// stopping it, no reloading (a gun firing on: the nailgun's magazine never runs dry), crouching slowing at 0.75, never
// tired.
struct TestPin
{
    cvar_t*        var;  // a setting's
    const Tunable* tune; // or a tunable's (a shipped case takes its default instead)
    const char*    value;
};
constexpr TestPin testPins[] = {
    {nullptr, &vr_armrun_base, "0.5"},
    {nullptr, &vr_armrun_sprint, "1"},
    {nullptr, &vr_armrun_rampup, "0.6"},
    {nullptr, &vr_armrun_rampdown, "0.8"},
    {nullptr, &vr_armrun_minspeed, "0.3"},
    {nullptr, &vr_armrun_minamp, "0.05"},
    {nullptr, &vr_armrun_minhz, "0.6"},
    {nullptr, &vr_armrun_maxhz, "5"},
    {nullptr, &vr_armrun_alt, "0.6"},
    {nullptr, &vr_armrun_axis, "0.5"},
    {nullptr, &vr_armrun_swings, "2"},
    {nullptr, &vr_armrun_grace, "0.5"},
    {&vr_armrun_leniency, nullptr, "1"},
    {&vr_armrun_firestop, nullptr, "0"},
    {&vr_reload_mode, nullptr, "0"},
    {&vr_crouch_speed, nullptr, "1"},
    {&vr_crouch_speed_scale, nullptr, "0.75"},
    {&vr_stamina_speed, nullptr, "0"}, // (never tired: the sprint's speed stays the run's)
    // (pouchspeed: the shipped calibration, so his own never moves the cases; `shortCal` cases take his)
    {&vr_height_calibration, nullptr, "1.646099"},
    {&vr_floor_offset, nullptr, "-22"},
};
// pouchspeed: his calibration when his standing speed fell (vrtesthall_2026-12-04_00-39-08): eyes 1.5558 m, his floor
// calibrated to -24.45 (eyes 48.5 units over his feet: under the tallest crouched box's top).
constexpr float testShortEyes  = 1.5558f;
constexpr float testShortFloor = -24.448334f;
static_assert(sizeof(testPins) / sizeof(testPins[0]) == testPinCount);

[[nodiscard]] const char* testPinNow(const TestPin& p)
{
    return p.var ? p.var->string : p.tune->string;
}

void testPinSet(const TestPin& p, const char* value)
{
    if (p.var)
    {
        Cvar_SetQuick(p.var, value);
    }
    else
    {
        tunableSet(tunableIndex(p.tune->name), value);
    }
}

// clang-format off
const TestCase testCases[] = {
    {"still hands: the base speed",                      TestKind::Base,   0, 0.f,  0.2f,  0.f,  false, false, 0.f,  false, false},
    {"pumping in turn in front: up to the sprint",       TestKind::Rise,   0, 0.7f, 0.2f,  0.f,  false, false, 0.f,  false, false},
    {"pumping stopped: back to the base",                TestKind::Stop,   0, 0.f,  0.2f,  0.f,  false, false, 0.f,  false, false},
    {"swinging at the sides (arcs from the shoulders)",  TestKind::Rise,   1, 0.8f, 0.18f, 15.f, false, false, 0.f,  false, false},
    {"pumping fists by the chest (mostly up and down)",  TestKind::Rise,   2, 0.6f, 0.1f,  65.f, false, false, 0.f,  false, false},
    {"swinging low by the legs",                         TestKind::Rise,   3, 0.75f,0.12f, 0.f,  false, false, 0.f,  false, false},
    {"slow small swings (lazy jogging arms)",            TestKind::Rise,   1, 1.4f, 0.09f, 10.f, false, false, 0.f,  false, false},
    {"fast swings (a sprint's)",                         TestKind::Rise,   0, 0.4f, 0.15f, 20.f, false, false, 0.f,  false, false},
    {"pumping with both grips held (weapons in hand)",   TestKind::Rise,   0, 0.7f, 0.2f,  0.f,  false, false, 0.f,  false, true},
    {"one hand pumping alone",                           TestKind::Stay,   0, 0.7f, 0.2f,  0.f,  false, true,  0.f,  false, false},
    // pouchspeed: one hand punching fast while the stick moves is a blow: its swish still heard (running arms' never).
    {"one hand punching fast (a punch: swish heard)",    TestKind::Stay,   0, 0.3f, 0.25f, 0.f,  false, true,  0.f,  false, true,  1.f, 0, false, false, 0.f, false, false, true},
    {"one hand swinging (a chop)",                       TestKind::Stay,   0, 0.f,  0.2f,  0.f,  false, false, 0.8f, false, false},
    {"both hands swinging one weapon",                   TestKind::Stay,   0, 0.f,  0.2f,  0.f,  false, false, 0.8f, true, false},
    {"both hands bobbing together (a two-handed aim)",   TestKind::Stay,   0, 0.7f, 0.2f,  0.f,  true,  false, 0.f,  false, false},
    {"both hands swinging together at the sides",        TestKind::Stay,   1, 0.8f, 0.18f, 15.f, true,  false, 0.f,  false, false},
    {"slow sweeps in turn (aiming about)",               TestKind::Stay,   0, 3.f,  0.15f, 0.f,  false, false, 0.f,  false, false},
    // armsprint3: the leniency (vrtesthall_2026-12-03_00-50-25), real shots only (00-54-25), his shipped values.
    {"small slow swings at leniency 1: too slow a pump",  TestKind::Stay,   0, 1.2f, 0.03f, 0.f,  false, false, 0.f,  false, false},
    {"the same at Sprint Leniency 2.5: up to the sprint", TestKind::Rise,   0, 1.2f, 0.03f, 0.f,  false, false, 0.f,  false, false, 2.5f},
    {"pumping, the trigger firing the nailgun (Firing Stops the Sprint off)", TestKind::Rise, 0, 0.7f, 0.2f, 0.f, false, false, 0.f, false, false, 1.f, 1, false},
    {"the same, Firing Stops the Sprint on: paused firing", TestKind::Fire, 0, 0.7f, 0.2f,  0.f,  false, false, 0.f,  false, false, 1.f, 1, true},
    {"pumping, the trigger held on the axe (no shot), Firing Stops the Sprint on", TestKind::Rise, 0, 0.7f, 0.2f, 0.f, false, false, 0.f, false, false, 1.f, 2, true},
    {"his shipped values: a full running swing (0.3 m)",  TestKind::Rise,   0, 0.7f, 0.3f,  0.f,  false, false, 0.f,  false, false, 1.f, 0, false, true},
    {"vr_armrun 0: the plain walk",                      TestKind::Off,    0, 0.7f, 0.2f,  0.f,  false, false, 0.f,  false, false},
    // armsprint3: crouching for real slows every mode (vrtesthall_2026-12-03_00-56-21): the walk, the base, the sprint.
    {"walking, standing",                                TestKind::Crouch, 0, 0.f,  0.2f,  0.f,  false, false, 0.f,  false, false, 1.f, 0, false, false, 0.f,  true},
    {"walking, crouched for real",                       TestKind::Crouch, 0, 0.f,  0.2f,  0.f,  false, false, 0.f,  false, false, 1.f, 0, false, false, 0.9f, true},
    {"arm-swing base, crouched for real",                TestKind::Crouch, 0, 0.f,  0.2f,  0.f,  false, false, 0.f,  false, false, 1.f, 0, false, false, 0.9f},
    {"arm-swing sprint, crouched for real",              TestKind::Crouch, 0, 0.7f, 0.2f,  0.f,  false, false, 0.f,  false, false, 1.f, 0, false, false, 0.9f},
    // pouchspeed: a shorter player (his calibration) standing upright is never slowed; crouched for real he is.
    {"his calibration (eyes 1.56 m): walking, standing", TestKind::Crouch, 0, 0.f,  0.2f,  0.f,  false, false, 0.f,  false, false, 1.f, 0, false, false, 0.f,  true, true},
    {"his calibration: arm-swing base, standing",        TestKind::Crouch, 0, 0.f,  0.2f,  0.f,  false, false, 0.f,  false, false, 1.f, 0, false, false, 0.f,  false, true},
    {"his calibration: walking, crouched for real",      TestKind::Crouch, 0, 0.f,  0.2f,  0.f,  false, false, 0.f,  false, false, 1.f, 0, false, false, 0.9f, true, true},
    // sprintsnd (his note 2026-12-04): a blow while sprinting, or just after, sounds; the sprint's swings never do.
    {"sprinting, then a punch",                          TestKind::Punch,  0, 0.7f, 0.3f,  0.f,  false, false, 0.f,  false, true,  1.f, 0, false, false, 0.f, false, false, false, 1},
    {"sprinting, the pumping stopped, then a punch",     TestKind::Punch,  0, 0.7f, 0.3f,  0.f,  false, false, 0.f,  false, true,  1.f, 0, false, false, 0.f, false, false, false, 2},
    {"sprinting with the axe, then its swing",           TestKind::Punch,  0, 0.7f, 0.3f,  0.f,  false, false, 0.f,  false, false, 1.f, 3, false, false, 0.f, false, false, false, 3},
};
// clang-format on
constexpr int testPhases = static_cast<int>(sizeof(testCases) / sizeof(testCases[0]));

void testCheck(bool ok, const char* what)
{
    Con_Printf("armrun test: %s %s\n", ok ? "PASS" : "FAIL", what);
    test.tally.check(ok);
}

// The hands at `place` (0 the standing pose's).
void testPlace(int place)
{
    if (place <= 0)
    {
        Cbuf_AddText("vr_mock_hand main\nvr_mock_hand off\n");
        return;
    }
    const TestPlace& p = testPlaces[place];
    Cbuf_AddText(va("vr_mock_hand main %g %g %g\nvr_mock_hand off %g %g %g\n",
                    static_cast<double>(p.x),
                    static_cast<double>(p.y),
                    static_cast<double>(p.z),
                    static_cast<double>(-p.x),
                    static_cast<double>(p.y),
                    static_cast<double>(p.z)));
}

// The case's motion (`moving` false: still hands, no buttons).
void testMotion(const TestCase& c, bool moving)
{
    Cvar_SetValueQuick(&vr_mock_armpump, moving ? c.pump : 0.f);
    Cvar_SetValueQuick(&vr_mock_armpump_amp, c.amp);
    Cvar_SetValueQuick(&vr_mock_armpump_tilt, c.tilt);
    Cvar_SetValueQuick(&vr_mock_armpump_sync, c.sync ? 1.f : 0.f);
    Cvar_SetValueQuick(&vr_mock_armpump_one, c.one ? 1.f : 0.f);
    Cvar_SetValueQuick(&vr_mock_swing, moving ? c.swing : 0.f);
    Cvar_SetValueQuick(&vr_mock_swing_both, c.swingBoth ? 1.f : 0.f);
    Cbuf_AddText(moving && c.grip ? "+grabmain\n+graboff\n"
                 : c.trigger      ? "+grabmain\n-graboff\n" // (a trigger case's weapon held all through)
                                  : "-grabmain\n-graboff\n");
    Cbuf_AddText(moving && (c.trigger == 1 || c.trigger == 2) ? "+attack\n" : "-attack\n"); // (3: the axe, no trigger)
}

// The case's settings: the thresholds (the test's or the shipped), the leniency, firing stopping it, the weapon, the
// head, the arm-swing sprint on or off.
void testSettings(const TestCase& c)
{
    for (const TestPin& p : testPins)
    {
        if (p.tune)
        {
            testPinSet(p, c.shipped ? tunableDefault(tunableIndex(p.tune->name)) : p.value);
        }
    }
    Cvar_SetValueQuick(&vr_armrun_leniency, c.leniency);
    Cvar_SetValueQuick(&vr_armrun_firestop, c.firestop ? 1.f : 0.f);
    Cvar_SetValueQuick(&vr_armrun, c.kind == TestKind::Off || c.walk ? 0.f : 1.f);
    if (c.trigger)
    {
        Cbuf_AddText("-grabmain\nwait\nwait\n"); // (what the last case held let go first)
    }
    if (c.kind == TestKind::Punch && !c.trigger)
    {
        // sprintsnd: a fist in the main hand (150 + WID_FIST), whatever gun an earlier case left it.
        Cbuf_AddText("-grabmain\nwait\nwait\n+grabmain\nwait\nwait\nwait\nimpulse 150\n");
    }
    if (c.trigger)
    {
        Cbuf_AddText("+grabmain\n");
        // (Into the gripping main hand: the nailgun, its ammo; the axe. 150 + its weapon id: vr_weapon_ids.h.)
        // (A few frames after the grip's press: a give in its frame reaches the server before the grip. One impulse a
        // move: the ammo's, then the gun's.)
        Cbuf_AddText(c.trigger == 1 ? "wait\nwait\nwait\nimpulse 9\nwait\nwait\nwait\nimpulse 156\n"
                                    : "wait\nwait\nwait\nimpulse 152\n");
    }
    Cvar_SetValueQuick(&vr_height_calibration, c.shortCal ? testShortEyes : 1.646099f);
    Cvar_SetValueQuick(&vr_floor_offset, c.shortCal ? testShortFloor : -22.f);
    if (c.head > 0.f || c.shortCal)
    {
        const float head = c.head > 0.f ? c.head : testShortEyes; // (his standing eyes: where he calibrated them)
        Cbuf_AddText(va("vr_mock_hand head 0 %g 0\n", static_cast<double>(head)));
    }
    else
    {
        Cbuf_AddText("vr_mock_hand head\n");
    }
}

void testEnd()
{
    ArmrunTest& t = test;
    testMotion(testCases[0], false);
    testPlace(0);
    Cvar_SetValueQuick(&vr_mock_armpump_amp, 0.2f);
    Cbuf_AddText("vr_mock_stick off 0 0\nvr_mock_hand head\n");
    Cvar_SetValueQuick(&vr_armrun, t.armrun);
    Cvar_SetValueQuick(&cl_alwaysrun, t.alwaysrun);
    for (int i = 0; i < testPinCount; i++)
    {
        testPinSet(testPins[i], t.pinned[i]);
    }
    t.active = false;
    t.tally.verdict("armrun test");
}

void testStartPhase(int phase)
{
    ArmrunTest&     t = test;
    const TestCase& c = testCases[phase];
    t.phase           = phase;
    t.frames          = 0;
    t.started         = -1;
    t.most            = 0.f;
    t.least           = 1e9f;
    t.reachedAt       = -1;
    t.falls           = false;
    t.prev            = detector.speed;
    t.sawFiring       = false;
    t.shots           = detector.shots;
    t.swishes         = detector.swishes;
    t.stage           = 0;
    t.stageAt         = 0;
    t.runningAtBlow   = false;
    t.speedSum = t.askedSum = 0.f;
    t.speedFrames           = 0;
    testMotion(c, false);
    testSettings(c);
    if (c.kind == TestKind::Stop)
    {
        t.started = 0; // at once: the stop itself
    }
    else
    {
        testPlace(c.place);
    }
    Con_Printf("armrun test: phase %d, %s (%s)\n", phase, c.name, testPlaces[c.place].name);
}

// The test's start, once a player is in the game in a headset.
void testBegin(const localmotion::Sample& p)
{
    ArmrunTest& t = test;
    t.start       = p.origin;
    Cvar_SetValueQuick(&vr_armrun, 1.f);
    Cvar_SetValueQuick(&cl_alwaysrun, 0.f);
    Cbuf_AddText("vr_mock_stick off 0 1\n");
    resetSwing(detector);
    detector.intensity = 0.f;
    t.phase            = -1; // the stick's first frames (a frame for its command)
    t.frames           = 0;
}

// (A map just asked for: waits for its player, up to testSettleFrames * 3.)
void armrunTest_f()
{
    ArmrunTest& t = test;
    if (t.active || flatplay::active())
    {
        Con_Printf(t.active ? "armrun test: already running\n"
                            : "armrun test: not in flatscreen play (a headset or the mock)\n");
        if (!t.active)
        {
            testkit::verdict("armrun test", 0, 1);
        }
        return;
    }
    t           = ArmrunTest{};
    t.active    = true;
    t.armrun    = vr_armrun.value;
    t.alwaysrun = cl_alwaysrun.value;
    t.phase     = -2;
    for (int i = 0; i < testPinCount; i++)
    {
        q_strlcpy(t.pinned[i], testPinNow(testPins[i]), sizeof(t.pinned[i]));
        testPinSet(testPins[i], testPins[i].value);
    }
}

void testKeepInRoom()
{
    const auto p = localmotion::host().sample(CL_SeatIndex());
    if (!p.valid)
    {
        return;
    }
    const float dx = p.origin[0] - test.start.x;
    const float dy = p.origin[1] - test.start.y;
    if (dx * dx + dy * dy > testRoom * testRoom)
    {
        seatobs::fixture().place(CL_SeatIndex(), test.start, false);
    }
}

void testNext()
{
    if (test.phase + 1 < testPhases)
    {
        testStartPhase(test.phase + 1);
    }
    else
    {
        testEnd();
    }
}

void testTick()
{
    ArmrunTest& t = test;
    if (t.phase == -2)
    {
        const auto p = localmotion::host().sample(CL_SeatIndex());
        if (p.valid && vrActive() && cls.signon == SIGNONS && hands::current().valid)
        {
            testBegin(p);
        }
        else if (++t.frames > 3 * testSettleFrames)
        {
            testCheck(false, "no player in a headset (a map, in VR)");
            testEnd();
        }
        return;
    }
    if (!localmotion::host().sample(CL_SeatIndex()).valid || !vrActive())
    {
        testCheck(false, "the map or the headset went away");
        testEnd();
        return;
    }
    testKeepInRoom();
    const Detector& d      = detector;
    const float     speed  = d.speed;
    const float     base   = d.walk + (d.run - d.walk) * vr_armrun_base.value;
    const float     sprint = d.walk + (d.run - d.walk) * vr_armrun_sprint.value;
    if (t.phase < 0)
    {
        if (++t.frames >= 2 * testFps / 10 && speed > 0.f)
        {
            testStartPhase(0);
        }
        else if (t.frames > testSettleFrames)
        {
            testCheck(false, "the stick never moved the player");
            testEnd();
        }
        return;
    }
    const TestCase& c = testCases[t.phase];
    ++t.frames;
    // The case's motion starts once the speed is at the base, the hands still at their place (vr_armrun 0: a few
    // frames for the plain walk).
    if (t.started < 0)
    {
        const bool ready = c.kind == TestKind::Off || (c.kind == TestKind::Crouch && c.walk)
                               ? t.frames >= testFps / 8
                               : t.frames >= testFps / 4 && za::fabs(speed - base) <= testTolerance && d.intensity == 0.f;
        if (!ready && t.frames <= testSettleFrames)
        {
            return;
        }
        if (!ready)
        {
            testCheck(false,
                      va("phase %d: never back at the base speed first (%.1f)", t.phase, static_cast<double>(speed)));
        }
        t.started = t.frames;
        t.prev    = speed;
        t.swishes = d.swishes; // (from the motion's start: the hands taking their place and the last case's gun before)
        testMotion(c, true);
        return;
    }
    const int ran = t.frames - t.started;
    t.most        = za::max(t.most, speed);
    t.least       = za::min(t.least, speed);
    t.sawFiring   = t.sawFiring || (d.busy && !q_strcasecmp(d.busy, "firing"));
    char what[240];
    // A trigger case: the gun fired (shots seen) or the axe did not.
    const auto shotsCheck = [&]()
    {
        if (c.kind == TestKind::Rise)
        {
            // pouchspeed: the arms swinging in turn are running, never a blow: no melee swish or whoosh.
            const int swishes = d.swishes - t.swishes;
            testCheck(swishes == 0, va("%s: %d melee swish(es) heard (none)", c.name, swishes));
        }
        if (c.trigger)
        {
            const int shots = d.shots - t.shots;
            testCheck(c.trigger == 1 ? shots > 0 : shots == 0,
                      va("%s: %d shot(s) seen (%s)", c.name, shots, c.trigger == 1 ? "some" : "none"));
        }
        if (c.trigger == 2)
        {
            // (The axe held all through: a melee weapon in the main hand.)
            const bool held = weapons::heldSlot(HAND_MAIN) >= 0 && weapons::heldSlot(HAND_MAIN) != weapons::fistSlot();
            testCheck(held, va("%s: still held at the end (weapon slot %d)", c.name, weapons::heldSlot(HAND_MAIN)));
        }
    };
    switch (c.kind)
    {
        case TestKind::Base:
            if (ran >= testFps)
            {
                q_snprintf(what,
                           sizeof(what),
                           "still hands: %.1f u/s, the base %.1f (walk %.0f, run %.0f)",
                           static_cast<double>(speed),
                           static_cast<double>(base),
                           static_cast<double>(d.walk),
                           static_cast<double>(d.run));
                testCheck(za::fabs(speed - base) <= testTolerance && base > d.walk + 1.f && base < d.run - 1.f, what);
                testNext();
            }
            return;
        case TestKind::Rise:
            t.falls = t.falls || (t.reachedAt < 0 && speed < t.prev - 0.01f);
            t.prev  = speed;
            if (t.reachedAt < 0 && speed >= sprint - testTolerance)
            {
                t.reachedAt = ran;
                t.least     = speed;
            }
            if (t.reachedAt >= 0 && ran >= t.reachedAt + testFps)
            {
                q_snprintf(what,
                           sizeof(what),
                           "%s: the sprint %.1f reached after %.2f s, never falling on the way: %s; held at %.1f..%.1f",
                           c.name,
                           static_cast<double>(sprint),
                           static_cast<double>(t.reachedAt) / testFps,
                           t.falls ? "no" : "yes",
                           static_cast<double>(t.least),
                           static_cast<double>(t.most));
                testCheck(t.reachedAt <= 3 * testFps && !t.falls && t.least >= sprint - testTolerance, what);
                shotsCheck();
                testNext();
            }
            else if (t.reachedAt < 0 && ran > 3 * testFps)
            {
                q_snprintf(what,
                           sizeof(what),
                           "%s: the sprint %.1f never reached in 3 s (at most %.1f; the last pump: %s)",
                           c.name,
                           static_cast<double>(sprint),
                           static_cast<double>(t.most),
                           d.last.why ? d.last.why : "good");
                testCheck(false, what);
                shotsCheck();
                testNext();
            }
            return;
        case TestKind::Stop:
        {
            // The gap counts from the last good pump, up to half a swing (0.35 s) before the stop: the speed holds at
            // least the grace less that, then eases down over the ramp down (no cliff), back at the base in time.
            const float seconds = static_cast<float>(ran) / testFps;
            if (t.reachedAt < 0 && speed < sprint - testTolerance)
            {
                t.reachedAt = ran; // the first drop
            }
            if (speed <= base + testTolerance)
            {
                const float held  = static_cast<float>(t.reachedAt) / testFps;
                const float eased = seconds - held;
                const float most  = chainGap() + vr_armrun_rampdown.value + 0.5f;
                q_snprintf(what,
                           sizeof(what),
                           "stopped: held %.2f s (grace %.2f s, gap %.2f s), eased down over %.2f s (ramp down %.2f s), "
                           "back at the base after %.2f s (at most %.2f s)",
                           static_cast<double>(held),
                           static_cast<double>(vr_armrun_grace.value),
                           static_cast<double>(chainGap()),
                           static_cast<double>(eased),
                           static_cast<double>(vr_armrun_rampdown.value),
                           static_cast<double>(seconds),
                           static_cast<double>(most));
                testCheck(held >= vr_armrun_grace.value - 0.4f && eased >= 0.8f * vr_armrun_rampdown.value && seconds <= most,
                          what);
                testNext();
            }
            else if (ran > 4 * testFps)
            {
                testCheck(false, va("stopped: still %.1f after 4 s", static_cast<double>(speed)));
                testNext();
            }
            return;
        }
        case TestKind::Stay:
        case TestKind::Fire:
        case TestKind::Off:
        {
            const int length = c.pump >= 2.f ? 6 * testFps : 4 * testFps;
            if (ran < length)
            {
                return;
            }
            const float goal = c.kind == TestKind::Off ? d.walk : base;
            Con_Printf("armrun test: %s: %d melee swish(es) heard\n", c.name, d.swishes - t.swishes);
            if (c.punch)
            {
                testCheck(d.swishes > t.swishes, va("%s: %d melee swish(es) heard (some)", c.name, d.swishes - t.swishes));
            }
            if (c.kind == TestKind::Fire)
            {
                testCheck(t.sawFiring, va("%s: paused \"firing\" seen", c.name));
                shotsCheck();
            }
            q_snprintf(what,
                       sizeof(what),
                       "%s: at most %.1f u/s (%s %.1f; the last pump: %s, alternation %.2f)",
                       c.name,
                       static_cast<double>(t.most),
                       c.kind == TestKind::Off ? "the walk" : "the base",
                       static_cast<double>(goal),
                       d.last.why ? d.last.why : "good",
                       static_cast<double>(d.last.alternation));
            testCheck(t.most <= goal + testTolerance, what);
            testNext();
            return;
        }
        case TestKind::Punch:
        {
            // sprintsnd: 5 s pumping in turn (the sprint reached, no melee sound), [the pumping stopped 0.3 s,] then
            // the main hand alone striking fast (the punch case's motion; the axe in hand for its swing) for a second
            // while the running arms still count (runningArms): its whoosh or swish heard then.
            if (t.stage == 0 && ran >= 5 * testFps)
            {
                const int swishes = d.swishes - t.swishes;
                testCheck(t.most >= sprint - testTolerance,
                          va("%s: the sprint %.1f reached (at most %.1f)",
                             c.name,
                             static_cast<double>(sprint),
                             static_cast<double>(t.most)));
                testCheck(swishes == 0, va("%s: sprinting 5 s, %d melee swish(es) heard (none)", c.name, swishes));
                t.stage   = c.then == 2 ? 1 : 2;
                t.stageAt = ran;
                if (t.stage == 1)
                {
                    Cvar_SetValueQuick(&vr_mock_armpump, 0.f);
                }
            }
            if (t.stage == 1 && ran >= t.stageAt + 3 * testFps / 10)
            {
                t.stage   = 2;
                t.stageAt = ran;
            }
            if (t.stage == 2 && ran == t.stageAt)
            {
                t.runningAtBlow  = hosted::runningArms(CL_SeatIndex());
                t.swishes        = d.swishes;
                t.swishesRunning = d.swishesRunning;
                if (c.then == 3)
                {
                    // (the axe: an overhand chop, vr_mock_swing; a straight jab along its handle is no swing)
                    Cvar_SetValueQuick(&vr_mock_armpump, 0.f);
                    Cvar_SetValueQuick(&vr_mock_swing, 0.4f);
                }
                else
                {
                    Cvar_SetValueQuick(&vr_mock_armpump_one, 1.f);
                    Cvar_SetValueQuick(&vr_mock_armpump_amp, 0.25f);
                    Cvar_SetValueQuick(&vr_mock_armpump, 0.3f);
                }
                return;
            }
            if (t.stage == 2 && ran >= t.stageAt + 3 * testFps / 2)
            {
                const int heard   = d.swishes - t.swishes;
                const int running = d.swishesRunning - t.swishesRunning;
                Con_Printf("armrun test: %s: %d melee swish(es) heard, %d while the running arms counted\n",
                           c.name,
                           heard,
                           running);
                testCheck(t.runningAtBlow, va("%s: the running arms still counted as the blow began", c.name));
                testCheck(running > 0,
                          va("%s: %d melee swish(es) heard while the running arms counted (some)", c.name, running));
                if (c.trigger == 3)
                {
                    const bool held = weapons::heldSlot(HAND_MAIN) >= 0 &&
                                      weapons::heldSlot(HAND_MAIN) != weapons::fistSlot();
                    testCheck(held, va("%s: the axe held (weapon slot %d)", c.name, weapons::heldSlot(HAND_MAIN)));
                }
                testNext();
            }
            return;
        }
        case TestKind::Crouch:
        {
            // The server's ground speed over the last half second of 2.5 s (the crouch eased in, a sprint reached):
            // standing, the stick's asked speed; crouched for real, that times vr_crouch_speed_scale, never over 90%
            // of the stealth AI's footsteps (the run's cap, the scale of sv_maxspeed, is the asked run's times it).
            const auto p = localmotion::host().sample(CL_SeatIndex());
            if (ran >= 2 * testFps && p.valid)
            {
                t.speedSum += za::sqrt(p.velocity[0] * p.velocity[0] + p.velocity[1] * p.velocity[1]);
                t.askedSum += speed;
                ++t.speedFrames;
            }
            if (ran < 5 * testFps / 2)
            {
                return;
            }
            const float got   = t.speedFrames ? t.speedSum / static_cast<float>(t.speedFrames) : 0.f;
            const float asked = t.speedFrames ? t.askedSum / static_cast<float>(t.speedFrames) : 0.f;
            const float scale = vr_crouch_speed_scale.value;
            const float cap   = vr_stealth_run_speed.value * 0.9f;
            const float want  = c.head > 0.f ? za::min(asked * scale, cap) : asked;
            q_snprintf(what,
                       sizeof(what),
                       "%s: ground speed %.1f u/s, the stick asked %.1f, want %.1f (Crouched Speed %.2fx)",
                       c.name,
                       static_cast<double>(got),
                       static_cast<double>(asked),
                       static_cast<double>(want),
                       static_cast<double>(scale));
            testCheck(asked > 1.f && za::fabs(got - want) <= za::max(testTolerance, 0.02f * want), what);
            testNext();
            return;
        }
    }
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_armrun_report", armrunReport_f);
    Cmd_AddCommand("vr_armrun_test", armrunTest_f);
}

bool on()
{
    return vr_armrun.value != 0.f && vrActive() && !flatplay::active();
}

void step(bool live)
{
    Detector& d = detector;
    if (flatplay::active() && d.owner != CL_SeatIndex())
        return;
    if (d.owner != CL_SeatIndex())
    {
        d       = Detector{};
        d.owner = CL_SeatIndex();
    }
    const float dt = d.lastRealtime < 0.0 ? 0.f : za::min(0.1f, za::max(0.f, static_cast<float>(realtime - d.lastRealtime)));
    d.lastRealtime = realtime;
    if (!on())
    {
        resetSwing(d);
        d.intensity = 0.f;
        d.busy      = nullptr;
        return;
    }
    const hands::State& s    = hands::current();
    const char*         busy = !live ? "a menu" : busyNow(s);
    glm::vec3           rel[HAND_COUNT]{glm::vec3{0.f}, glm::vec3{0.f}};
    if (!busy)
    {
        // The body's frame: the head's level forward, its right, up (whatever the hands' height).
        const float     yaw = glm::radians(s.headAngles.y);
        const glm::vec3 ahead{za::cos(yaw), za::sin(yaw), 0.f};
        const glm::vec3 right{za::sin(yaw), -za::cos(yaw), 0.f};
        for (int h = 0; h < HAND_COUNT; h++)
        {
            const glm::vec3 v = s.ownVel[h] - s.headVel;
            rel[h]            = glm::vec3{glm::dot(v, ahead), glm::dot(v, right), v.z};
        }
    }
    detect(d, rel, busy, dt);
}

float topSpeed(float walk, float run)
{
    detector.walk = walk;
    detector.run  = run;
    return walk + (run - walk) * speedShare(detector.intensity);
}

void fired(int hand)
{
    if (hand >= 0 && hand < HAND_COUNT)
    {
        detector.firedAt[hand] = cl.time;
        ++detector.shots;
    }
}

void noteSpeed(float speed)
{
    detector.speed = speed;
}

namespace hosted
{
bool runningArmsImpl(int seat);
bool armsInTurnImpl(int seat);
void noteSwishImpl(int seat);
} // namespace hosted
bool hosted::runningArmsImpl(int seat)
{
    const Detector& d = detector;
    if (seat < 0 || seat != d.owner || vr_armrun.value == 0.f || !vrActive() || d.speed <= 0.f || d.busy)
    {
        return false;
    }
    // (sprintsnd: or the hands mirroring each other this move: the very first swing, before a pump is judged)
    return d.swinging || d.intensity > 0.f || (d.good > 0 && d.sinceGood <= chainGap()) ||
           d.alternation >= limits().alt || mirroredNow(d);
}

bool hosted::armsInTurnImpl(int seat)
{
    return runningArms(seat) && mirroredNow(detector);
}

void hosted::noteSwishImpl(int seat)
{
    if (seat >= 0 && seat == detector.owner)
    {
        ++detector.swishes;
        Con_DPrintf("armrun: a melee sound: running arms %d, in turn %d, hands %.2f %.2f m/s, cos %.2f\n",
                    runningArms(seat) ? 1 : 0,
                    armsInTurn(seat) ? 1 : 0,
                    static_cast<double>(glm::length(detector.rel[0])),
                    static_cast<double>(glm::length(detector.rel[1])),
                    static_cast<double>(glm::dot(detector.rel[0], detector.rel[1]) /
                                        za::max(1e-4f, glm::length(detector.rel[0]) * glm::length(detector.rel[1]))));
        if (runningArms(seat))
        {
            ++detector.swishesRunning;
        }
    }
}

void frame()
{
    if (test.active)
    {
        testTick();
    }
    if (vr_debug_armrun.value != 0.f && vrActive() && key_dest == key_game)
    {
        char text[1024];
        describe(text, static_cast<int>(sizeof(text)));
        setup::drawViewText(za::StringView{text}, 0.5f);
    }
}

} // namespace qvr::armrun
