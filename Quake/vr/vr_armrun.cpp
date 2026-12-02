// vr_armrun.cpp -- see vr_armrun.hpp.
//
// The detector: each hand's velocity against the head's (the controller's own: the same real motion in bullet time),
// along the head's level forward. A pump starts when that turns (past pumpTurnSpeed the other way) and is judged as the
// next one starts: its top speed, its travel, its time (half a swing: 0.5 / vr_armrun_maxhz .. 0.5 / vr_armrun_minhz),
// its forward-back share (forward-back motion over all its motion) and the hands' correlation (their forward
// velocities' products over their squares, averaged over correlationSeconds: -1 exactly in turn, +1 together). A good
// pump of either hand counts one; vr_armrun_swings in a row with both hands among them, the last no more than
// vr_armrun_grace ago, is running. Two hands together resets the count (aiming a gun, one gun's two-handed bob). The
// intensity (0 the base speed, 1 the sprint) eases towards running's 1 or 0 over vr_armrun_rampup / vr_armrun_rampdown.

#include "vr_armrun.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_flatplay.hpp"
#include "vr_climb.hpp"
#include "vr_client.hpp"
#include "vr_foegrab.hpp"
#include "vr_twohand.hpp"
#include "vr_setup.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_mock.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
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
#include "server.h"
#include "world.h"

namespace qvr::armrun
{
namespace
{

constexpr float pumpTurnSpeed      = 0.15f; // m/s the other way: a hand's pump turns (under it, jitter, no turn)
constexpr float correlationSeconds = 0.6f;  // the hands' correlation's averaging time
constexpr float correlationLeast   = 0.01f; // (m/s)^2: a hand moving less (its mean square) has no correlation (0)

// A hand's pump: forward (+1) or back (-1) since its last turn.
struct Pump
{
    float sign{0.f};   // 0: none yet
    float time{0.f};   // seconds
    float travel{0.f}; // metres its way
    float peak{0.f};   // m/s its way, at most
    float along{0.f};  // metres forward or back, either way
    float total{0.f};  // metres in all
};

// The last pump judged (the readout's).
struct Judged
{
    int         hand{-1};
    float       time{0.f};
    float       travel{0.f};
    float       peak{0.f};
    float       share{0.f};
    float       correlation{0.f};
    const char* why{nullptr}; // null: a good pump
};

struct Detector
{
    Pump        pumps[HAND_COUNT];
    float       cov{0.f}; // the averaged products and squares of the hands' forward velocities
    float       sq[HAND_COUNT]{0.f, 0.f};
    float       correlation{0.f};
    int         good{0};            // good pumps in a row
    bool        both[HAND_COUNT]{}; // each hand among them
    float       sinceGood{1e9f};    // seconds since the last good pump
    bool        swinging{false};
    float       intensity{0.f}; // 0 the base speed, 1 the sprint
    const char* busy{nullptr};  // why nothing is detected now (null: watching)
    float       fwd[HAND_COUNT]{0.f, 0.f};
    Judged      last;
    int         goodPumps{0}; // since the report
    int         badPumps{0};
    float       topIntensity{0.f};
    double      lastRealtime{-1.0};
    float       speed{0.f}; // the stick's asked speed, last move with it
    float       walk{0.f};  // the full push's walking and running speeds, last asked
    float       run{0.f};
};
Detector detector; // seat-shared: the headset's hands (one headset, one VR player)

// vr_armrun_test's state.
struct ArmrunTest
{
    bool           active{false};
    int            phase{0};
    int            frames{0};
    testkit::Tally tally;
    float          most{0.f};     // the phase's highest asked speed
    float          least{1e9f};   // and lowest
    int            reachedAt{-1}; // the frame it reached its goal
    bool           falls{false};  // the asked speed fell while it should rise
    float          prev{0.f};
    glm::vec3      start{0.f};
    // Put back at the end.
    float armrun{0.f};
    float alwaysrun{0.f};
};
ArmrunTest test; // seat-shared: a console test of the headset's player

[[nodiscard]] float rampSeconds(float s)
{
    return za::max(s, 0.001f);
}

// Why no hand can swing now (null: they can).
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
        if (client::reloadHeld(h))
        {
            return "reloading";
        }
        if (client::attacking(h))
        {
            return "firing";
        }
        if (foegrab::holding(h))
        {
            return "holding a foe";
        }
        if (client::grabbing(h))
        {
            return "grabbing";
        }
    }
    return nullptr;
}

void resetSwing(Detector& d)
{
    for (Pump& p : d.pumps)
    {
        p = Pump{};
    }
    d.cov   = 0.f;
    d.sq[0] = d.sq[1] = 0.f;
    d.correlation     = 0.f;
    d.good            = 0;
    d.both[0] = d.both[1] = false;
    d.sinceGood           = 1e9f;
    d.swinging            = false;
}

// A pump of `hand` ended: good or why not.
void judge(Detector& d, int hand, const Pump& p)
{
    const float shortest = 0.5f / za::max(vr_armrun_maxhz.value, 0.1f);
    const float longest  = 0.5f / za::max(vr_armrun_minhz.value, 0.05f);
    const float share    = p.total > 1e-4f ? p.along / p.total : 0.f;
    const float c        = d.correlation;
    const char* why      = p.peak < vr_armrun_minspeed.value   ? "too slow a pump"
                           : p.travel < vr_armrun_minamp.value ? "too short a pump"
                           : p.time < shortest                 ? "too quick"
                           : p.time > longest                  ? "too slow a swing"
                           : share < vr_armrun_axis.value      ? "not forward and back"
                           : c > 0.f                           ? "hands together"
                           : c > -vr_armrun_alt.value          ? "hands not in turn"
                                                               : nullptr;
    d.last               = Judged{hand, p.time, p.travel, p.peak, share, c, why};
    if (why)
    {
        ++d.badPumps;
        if (c > 0.f && p.peak >= vr_armrun_minspeed.value)
        {
            d.good    = 0; // hands together: aiming
            d.both[0] = d.both[1] = false;
        }
        return;
    }
    ++d.goodPumps;
    ++d.good;
    d.both[hand] = true;
    d.sinceGood  = 0.f;
}

// One frame of the hands' forward velocities `fwd` (m/s) and their whole speeds `speed`, `busy` why none count.
void detect(Detector& d, const float* fwd, const float* speed, const char* busy, float dt)
{
    d.busy   = busy;
    d.fwd[0] = fwd[0];
    d.fwd[1] = fwd[1];
    if (busy)
    {
        resetSwing(d);
    }
    else
    {
        const float a = za::min(1.f, dt / correlationSeconds);
        d.cov += a * (fwd[0] * fwd[1] - d.cov);
        for (int h = 0; h < HAND_COUNT; h++)
        {
            d.sq[h] += a * (fwd[h] * fwd[h] - d.sq[h]);
        }
        d.correlation = d.sq[0] > correlationLeast && d.sq[1] > correlationLeast ? d.cov / za::sqrt(d.sq[0] * d.sq[1]) : 0.f;
        d.sinceGood += dt;
        for (int h = 0; h < HAND_COUNT; h++)
        {
            Pump&       p   = d.pumps[h];
            const float v   = fwd[h];
            const float way = v >= pumpTurnSpeed ? 1.f : v <= -pumpTurnSpeed ? -1.f : 0.f;
            if (way != 0.f && way != p.sign)
            {
                if (p.sign != 0.f)
                {
                    judge(d, h, p);
                }
                p = Pump{way};
            }
            if (p.sign != 0.f)
            {
                p.time += dt;
                p.travel += za::max(0.f, v * p.sign) * dt;
                p.peak = za::max(p.peak, v * p.sign);
                p.along += za::fabs(v) * dt;
                p.total += speed[h] * dt;
            }
        }
        if (d.sinceGood > vr_armrun_grace.value)
        {
            d.good    = 0;
            d.both[0] = d.both[1] = false;
        }
        d.swinging = d.good >= static_cast<int>(vr_armrun_swings.value) && d.both[0] && d.both[1];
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
    char            last[160];
    if (j.hand < 0)
    {
        q_strlcpy(last, "no pump yet", sizeof(last));
    }
    else
    {
        q_snprintf(last,
                   sizeof(last),
                   "last pump: %s hand, %.2f s, %.2f m, %.1f m/s, fwd share %.2f: %s",
                   j.hand == HAND_OFF ? "off" : "main",
                   static_cast<double>(j.time),
                   static_cast<double>(j.travel),
                   static_cast<double>(j.peak),
                   static_cast<double>(j.share),
                   j.why ? j.why : "GOOD");
    }
    q_snprintf(out,
               size,
               "Arm-swing sprint: %s%s%s\n"
               "speed %.2f of the way walk to run (intensity %.2f), stick %.0f u/s\n"
               "pumps in a row %d of %d (%s%s), last good %.1f s ago\n"
               "hands' correlation %.2f (needs %.2f or less), fwd m/s off %.1f main %.1f\n"
               "%s\n"
               "since the report: %d good pumps, %d not, top intensity %.2f",
               !on()        ? "OFF"
               : d.busy     ? "paused: "
               : d.swinging ? "SPRINTING"
                            : "watching",
               d.busy && on() ? d.busy : "",
               "",
               static_cast<double>(speedShare(d.intensity)),
               static_cast<double>(d.intensity),
               static_cast<double>(d.speed),
               d.good,
               static_cast<int>(vr_armrun_swings.value),
               d.both[HAND_OFF] ? "off" : "-",
               d.both[HAND_MAIN] ? " main" : " -",
               static_cast<double>(za::min(d.sinceGood, 99.f)),
               static_cast<double>(d.correlation),
               static_cast<double>(-vr_armrun_alt.value),
               static_cast<double>(d.fwd[HAND_OFF]),
               static_cast<double>(d.fwd[HAND_MAIN]),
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
// put back where he started whenever he has gone 256 units. Phases, each ended by its condition or its frames:
//   0 still hands: the stick asks the base speed (walk + base share of the way to the run);
//   1 the hands pumping in turn (vr_mock_armpump 0.7 s, 0.2 m): the speed rises (never falling) to the sprint within 3 s,
//     and stays there a second;
//   2 the pumping stopped: the speed holds through the grace time (from the last good pump: up to half a swing before
//     the stop), then eases down over the ramp down (no cliff), back at the base within the grace, the ramp down and
//     half a second; then 7 checks the reload paused the detector;
//   3..7 none of these lifts it over the base speed: the main hand swung alone (vr_mock_swing 0.8, an overhand chop); both
//     hands swung together (vr_mock_swing_both: one weapon); both hands bobbing together (vr_mock_armpump_sync 1: a
//     gun's two-handed aim); slow sweeps in turn (vr_mock_armpump 3 s, 0.15 m: aiming about); the pump of phase 1 with
//     the main hand's reload button held (+reloadmain);
//   8 vr_armrun 0, the hands pumping: the stick asks the plain walk.
// Each later phase waits (up to 3 s) for the speed to be back at the base first. Ends "armrun test: N passed, M failed".
constexpr int   testFps          = 72;
constexpr int   testSettleFrames = 3 * testFps;
constexpr float testRoom         = 256.f;
constexpr float testTolerance    = 1.5f; // u/s

const char* const testPhaseNames[] =
    {"still hands: the base speed",
     "pumping in turn: up to the sprint",
     "pumping stopped: back to the base",
     "one hand swinging (a chop)",
     "both hands swinging one weapon",
     "both hands bobbing together (a two-handed aim)",
     "slow sweeps in turn (aiming about)",
     "pumping while reloading",
     "vr_armrun 0: the plain walk"};
constexpr int testPhases = static_cast<int>(sizeof(testPhaseNames) / sizeof(testPhaseNames[0]));

void testCheck(bool ok, const char* what)
{
    Con_Printf("armrun test: %s %s\n", ok ? "PASS" : "FAIL", what);
    test.tally.check(ok);
}

void testMotion(float pump, float amp, bool sync, float swing, bool swingBoth, bool reload)
{
    Cvar_SetValueQuick(&vr_mock_armpump, pump);
    Cvar_SetValueQuick(&vr_mock_armpump_amp, amp);
    Cvar_SetValueQuick(&vr_mock_armpump_sync, sync ? 1.f : 0.f);
    Cvar_SetValueQuick(&vr_mock_swing, swing);
    Cvar_SetValueQuick(&vr_mock_swing_both, swingBoth ? 1.f : 0.f);
    Cbuf_AddText(reload ? "+reloadmain\n" : "-reloadmain\n");
}

void testEnd()
{
    ArmrunTest& t = test;
    testMotion(0.f, 0.2f, false, 0.f, false, false);
    Cbuf_AddText("vr_mock_stick off 0 0\n");
    Cvar_SetValueQuick(&vr_armrun, t.armrun);
    Cvar_SetValueQuick(&cl_alwaysrun, t.alwaysrun);
    t.active = false;
    t.tally.verdict("armrun test");
}

void testStartPhase(int phase)
{
    ArmrunTest& t = test;
    t.phase       = phase;
    t.frames      = 0;
    t.most        = 0.f;
    t.least       = 1e9f;
    t.reachedAt   = -1;
    t.falls       = false;
    t.prev        = detector.speed;
    switch (phase)
    {
        case 1:
            testMotion(0.7f, 0.2f, false, 0.f, false, false);
            break;
        case 3:
            testMotion(0.f, 0.2f, false, 0.8f, false, false);
            break;
        case 4:
            testMotion(0.f, 0.2f, false, 0.8f, true, false);
            break;
        case 5:
            testMotion(0.7f, 0.2f, true, 0.f, false, false);
            break;
        case 6:
            testMotion(3.f, 0.15f, false, 0.f, false, false);
            break;
        case 7:
            testMotion(0.7f, 0.2f, false, 0.f, false, true);
            break;
        case 8:
            Cvar_SetValueQuick(&vr_armrun, 0.f);
            testMotion(0.7f, 0.2f, false, 0.f, false, false);
            break;
        default:
            testMotion(0.f, 0.2f, false, 0.f, false, false);
            break;
    }
    Con_Printf("armrun test: phase %d, %s\n", phase, testPhaseNames[phase]);
}

// The test's start, once a player is in the game in a headset.
void testBegin(edict_t* p)
{
    ArmrunTest& t = test;
    t.start       = glm::vec3{p->v.origin[0], p->v.origin[1], p->v.origin[2]};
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
}

void testKeepInRoom()
{
    edict_t* p = progs::localPlayer();
    if (!p)
    {
        return;
    }
    const float dx = p->v.origin[0] - test.start.x;
    const float dy = p->v.origin[1] - test.start.y;
    if (dx * dx + dy * dy > testRoom * testRoom)
    {
        p->v.origin[0] = test.start.x;
        p->v.origin[1] = test.start.y;
        p->v.origin[2] = test.start.z;
        progs::ServerVm serverVm;
        SV_LinkEdict(p, false);
    }
}

void testTick()
{
    ArmrunTest& t = test;
    if (t.phase == -2)
    {
        edict_t* p = progs::localPlayer();
        if (p && vrActive() && cls.signon == SIGNONS && hands::current().valid)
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
    if (!progs::localPlayer() || !vrActive())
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
    ++t.frames;
    // Later phases start once the speed is back at the base (vr_armrun 0: a few frames for the plain walk).
    if (t.phase == 8 && t.reachedAt < 0)
    {
        t.reachedAt = testFps / 8;
    }
    if (t.phase == 8 && t.frames < t.reachedAt)
    {
        return;
    }
    if (t.phase >= 3 && t.phase < 8 && t.reachedAt < 0)
    {
        if (za::fabs(speed - base) <= testTolerance && d.intensity == 0.f)
        {
            t.reachedAt = t.frames;
        }
        else if (t.frames > testSettleFrames)
        {
            testCheck(false,
                      va("phase %d: never back at the base speed first (%.1f)", t.phase, static_cast<double>(speed)));
            t.reachedAt = t.frames;
        }
        if (t.reachedAt < 0)
        {
            return;
        }
    }
    t.most  = za::max(t.most, speed);
    t.least = za::min(t.least, speed);
    char what[200];
    switch (t.phase)
    {
        case 0:
            if (t.frames >= testFps)
            {
                q_snprintf(what,
                           sizeof(what),
                           "still hands: %.1f u/s, the base %.1f (walk %.0f, run %.0f)",
                           static_cast<double>(speed),
                           static_cast<double>(base),
                           static_cast<double>(d.walk),
                           static_cast<double>(d.run));
                testCheck(za::fabs(speed - base) <= testTolerance && base > d.walk + 1.f && base < d.run - 1.f, what);
                testStartPhase(1);
            }
            return;
        case 1:
            t.falls = t.falls || (t.reachedAt < 0 && speed < t.prev - 0.01f);
            t.prev  = speed;
            if (t.reachedAt < 0 && speed >= sprint - testTolerance)
            {
                t.reachedAt = t.frames;
                t.least     = speed;
            }
            if (t.reachedAt >= 0 && t.frames >= t.reachedAt + testFps)
            {
                q_snprintf(what,
                           sizeof(what),
                           "pumping: the sprint %.1f reached after %.2f s, never falling on the way: %s; held at %.1f..%.1f",
                           static_cast<double>(sprint),
                           static_cast<double>(t.reachedAt) / testFps,
                           t.falls ? "no" : "yes",
                           static_cast<double>(t.least),
                           static_cast<double>(t.most));
                testCheck(t.reachedAt <= 3 * testFps && !t.falls && t.least >= sprint - testTolerance, what);
                testStartPhase(2);
            }
            else if (t.reachedAt < 0 && t.frames > 3 * testFps)
            {
                q_snprintf(what,
                           sizeof(what),
                           "pumping: the sprint %.1f never reached in 3 s (at most %.1f; %s)",
                           static_cast<double>(sprint),
                           static_cast<double>(t.most),
                           d.last.why ? d.last.why : "-");
                testCheck(false, what);
                testStartPhase(2);
            }
            return;
        case 2:
        {
            // The grace counts from the last good pump, up to half a swing (0.35 s) before the stop: the speed holds at
            // least the grace less that, then eases down over the ramp down (no cliff), back at the base in time.
            const float seconds = static_cast<float>(t.frames) / testFps;
            if (t.reachedAt < 0 && speed < sprint - testTolerance)
            {
                t.reachedAt = t.frames; // the first drop
            }
            if (speed <= base + testTolerance)
            {
                const float held  = static_cast<float>(t.reachedAt) / testFps;
                const float eased = seconds - held;
                const float most  = vr_armrun_grace.value + vr_armrun_rampdown.value + 0.5f;
                q_snprintf(what,
                           sizeof(what),
                           "stopped: held %.2f s (grace %.2f s), eased down over %.2f s (ramp down %.2f s), "
                           "back at the base after %.2f s (at most %.2f s)",
                           static_cast<double>(held),
                           static_cast<double>(vr_armrun_grace.value),
                           static_cast<double>(eased),
                           static_cast<double>(vr_armrun_rampdown.value),
                           static_cast<double>(seconds),
                           static_cast<double>(most));
                testCheck(held >= vr_armrun_grace.value - 0.4f && eased >= 0.8f * vr_armrun_rampdown.value && seconds <= most,
                          what);
                testStartPhase(3);
            }
            else if (t.frames > 4 * testFps)
            {
                testCheck(false, va("stopped: still %.1f after 4 s", static_cast<double>(speed)));
                testStartPhase(3);
            }
            return;
        }
        default:
        {
            const int length = t.phase == 6 ? 6 * testFps : 4 * testFps;
            if (t.frames < t.reachedAt + length)
            {
                return;
            }
            const float goal = t.phase == 8 ? d.walk : base;
            if (t.phase == 7)
            {
                testCheck(d.busy && !q_strcasecmp(d.busy, "reloading"),
                          va("pumping while reloading: paused for %s", d.busy ? d.busy : "nothing"));
            }
            q_snprintf(what,
                       sizeof(what),
                       "%s: at most %.1f u/s (%s %.1f; the last pump: %s)",
                       // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): phase < testPhases (testStartPhase's)
                       testPhaseNames[t.phase],
                       static_cast<double>(t.most),
                       t.phase == 8 ? "the walk" : "the base",
                       static_cast<double>(goal),
                       d.last.why ? d.last.why : "good");
            testCheck(t.most <= goal + testTolerance, what);
            if (t.phase + 1 < testPhases)
            {
                testStartPhase(t.phase + 1);
            }
            else
            {
                testEnd();
            }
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
    float               fwd[HAND_COUNT]{0.f, 0.f};
    float               speed[HAND_COUNT]{0.f, 0.f};
    if (!busy)
    {
        const float     yaw = glm::radians(s.headAngles.y);
        const glm::vec3 ahead{za::cos(yaw), za::sin(yaw), 0.f};
        for (int h = 0; h < HAND_COUNT; h++)
        {
            const glm::vec3 rel = s.ownVel[h] - s.headVel;
            fwd[h]              = glm::dot(rel, ahead);
            speed[h]            = glm::length(rel);
        }
    }
    detect(d, fwd, speed, busy, dt);
}

float topSpeed(float walk, float run)
{
    detector.walk = walk;
    detector.run  = run;
    return walk + (run - walk) * speedShare(detector.intensity);
}

void noteSpeed(float speed)
{
    detector.speed = speed;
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
