// vr_avatar_legstest.cpp -- vr_legs_test (legs, his note 2026-12-07: the feet "skating" rather than walking; ROUND26.md
// "legs"): the local body's walk and run cycle measured on the posed body (from pose(), a phase at a time, each ended
// by its own condition: a counted number of frames once the walk has settled, or the body past a place). For each
// phase: how far each planted foot's ankle moves in the world through the middle of its stance (should be about
// nothing: the "skating"), and through all of it (the roll heel to toe moves the ankle a little about the heel and the
// ball), against the ground the body covers then; the step length and the cadence (counted landings); the knee's bend
// planted and swinging; the swinging ankle's rise; the foot's pitch. `vr_legs_test` on vrarena's open floor: walking,
// running, strafing, running backwards, a running circle, turning on the spot, stopping. `vr_legs_test slopes` on
// vrtesthall: walking up its stairs and running up its ramp. `strip` after either prints `legstrip` lines (the legs'
// joints, every second frame, walking and running) for Misc/quakevr/legs_strip.py. With vr_body_gait 0 (the old cycle)
// the numbers only, no checks. `vr_legs_test stops` (gemrev4) on vrarena: stopping only, from a run at a few points of
// the cycle and with vr_body_gait_duty_walk 0.5 (restored after): once stopped no foot lifts off, one step. Verdict legs.
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "vr_testkit.hpp"
#include "vr_flatplay.hpp"
#include "vr_api_host.h"
#include "cvars/vr_cvars_body.hpp"
#include "tunables/vr_tunables_body.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/constants.hpp>

#include <cstdarg>

namespace qvr::avatar::detail
{

namespace
{

enum Phase : int
{
    Off,
    Still,
    Walk,
    Run,
    Strafe,
    Back,
    Circle,
    Turn,
    StopRun,
    Stop,
    Stairs,
    Ramp,
    Done = 99
};

[[nodiscard]] const char* phaseName(int p)
{
    switch (p)
    {
        case Walk:
            return "walk";
        case Run:
            return "run";
        case Strafe:
            return "strafe";
        case Back:
            return "back";
        case Circle:
            return "circle";
        case Turn:
            return "turn";
        case Stop:
            return "stop";
        case Stairs:
            return "stairs";
        case Ramp:
            return "ramp";
        default:
            return "still";
    }
}

constexpr int    settleFrames = 24;  // walking steadily this long before sampling
constexpr int    sampleFrames = 96;  // 1.33 s at 72 a second: three or more steps at any pace
constexpr int    turnFrames   = 144; // 2 s turning on the spot
constexpr int    stopFrames   = 216; // 3 s after letting go at most (a headset game slows to a stop over a second)
constexpr int    stoodFrames  = 36;  // ... and half a second standing once stood
constexpr double phaseTimeout = 12.0;

// (gemrev4) The stops: from a run at his walk's duty (the run's, a sprint's two thirds of a jog's, short of the walk's
// for a moment as it settles), then with vr_body_gait_duty_walk at its lowest, 0.5 (the two stances never overlapping),
// from a walk and from a run; each let go at a few points of the cycle (`later` frames on). `vr_legs_test stops`: these
// only; the whole test: the first.
struct StopCase
{
    const char* name;
    int         run;      // cl_alwaysrun
    const char* dutyWalk; // nullptr: his
    int         later;    // frames running steadily before letting go, past settleFrames
};
// clang-format off
constexpr StopCase stopCases[]{
    {"run",                 1, nullptr, 0},  {"run, 10 frames on",   1, nullptr, 10},
    {"run, 20 frames on",   1, nullptr, 20}, {"run, 30 frames on",   1, nullptr, 30},
    {"walk, duty 0.5",      0, "0.5",   0},  {"walk, duty 0.5, 20 on", 0, "0.5", 20},
    {"run, duty 0.5",       1, "0.5",   0},  {"run, duty 0.5, 20 on",  1, "0.5", 20},
};
// clang-format on
constexpr int stopCaseCount = sizeof(stopCases) / sizeof(stopCases[0]);

// One phase's numbers (metres of the body, degrees).
struct Acc
{
    int       n{0};
    double    ground{0.0};                   // the body's ground covered
    double    midSlide{0.0}, midGround{0.0}; // the planted ankles' moves mid-stance, and the ground then
    double    allSlide{0.0}, allGround{0.0}; // ... through the whole stance
    float     kneeStanceLo{999.f}, kneeStanceHi{0.f}, kneeSwingHi{0.f};
    float     liftHi{0.f};
    float     pitchLo{999.f}, pitchHi{-999.f};
    float     soleLo{999.f}; // (legs2) the toes' tips' and heels' backs' lowest over the floor, units
    float     soleLoQ{0.f};  // ... where: the foot's stance share (0..1), -1 swinging
    float     soleLoPitch{0.f};
    bool      soleLoToe{false};
    int       landings{0};
    double    stepSum{0.0};
    int       steps{0};
    glm::vec3 lastLanding{0.f};
    int       lastSide{-1};
    bool      wasPlanted[2]{true, true};
    bool      havePrev[2]{false, false};
    glm::vec2 prev[2]{};
    // (gemrev4) stopping: from the frame the cycle finishes its step (Gait::stopping), the feet lifting off and landing
    int   stopAt{-1};
    int   stopToeOffs{0}, stopLandings{0};
    bool  stopPlanted[2]{true, true};
    float stopDuty{0.f}, stoppedDuty{0.f};
};

struct LegsTest
{
    int            phase{Off};
    double         phaseAt{0.0};
    int            settle{0};
    int            frames{0};
    bool           slopes{false};
    bool           strip{false};
    bool           old{false};   // vr_body_gait 0: numbers only
    bool           stops{false}; // (gemrev4) `stops`: only the stops, each case of stopCases
    int            stopCase{0};
    char           dutyWalk[16]{};             // vr_body_gait_duty_walk as it was
    unsigned       stepsAt{0u};                // turning: the steps before
    float          slidAt{0.f}, pulledAt{0.f}; // Gait::slid, Gait::pulled as the phase began
    float          restPitch[2]{0.f, 0.f};
    glm::vec3      start{0.f};
    Acc            a;
    testkit::Tally tally;
    char           turnCmd[96]{};
    char           snapTurn[16]{};
};
LegsTest lt; // seat-shared: a test's own (one at a time, the local body)

void ltCheck(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (lt.old)
    {
        return; // (the old cycle: its numbers only)
    }
    if (ok)
    {
        Con_Printf("legs: PASS %s\n", line);
    }
    lt.tally.check(ok, "legs", line);
}

[[nodiscard]] float kneeFlex(const Body& b, int thigh)
{
    const glm::vec3 up = b.bones[thigh + 1].pos - b.bones[thigh].pos, low = b.bones[thigh + 2].pos - b.bones[thigh + 1].pos;
    const float la = glm::length(up), lb = glm::length(low);
    return la > 1e-5f && lb > 1e-5f ? glm::degrees(za::acos(za::clamp(glm::dot(up, low) / (la * lb), -1.f, 1.f))) : 0.f;
}

// The foot's pitch: its bone's forward (the toes' way) above the floor's plane, degrees.
[[nodiscard]] float footPitch(const Body& b, int side)
{
    const glm::vec3 x = b.bones[side == 0 ? FootL : FootR].rot[0];
    return glm::degrees(za::asin(za::clamp(x.z / za::max(glm::length(x), 1e-5f), -1.f, 1.f)));
}

// Where the foot of `side` is in its stance (0 landing .. 1 toe-off), or -1 swinging.
[[nodiscard]] float stanceShare(int side)
{
    const WalkState w = walkState();
    if (!w.planted[side])
    {
        return -1.f;
    }
    const float u = za::fmod(gait.phase / glm::two_pi<float>() + (side == 0 ? 0.f : 0.5f), 1.f);
    const float d = lt.old || gait.legs <= 0.f ? 0.5f : za::max(gait.duty, 0.05f);
    return za::clamp(u / d, 0.f, 1.f);
}

void sample(const Body& b, float dt)
{
    Acc&            a     = lt.a;
    const float     k     = za::max(b.m2w, 1e-3f);
    const glm::vec3 v     = velocity();
    const float     moved = glm::length(glm::vec2{v.x, v.y}) * dt / k;
    a.n++;
    a.ground += moved;
    for (int side = 0; side < 2; side++)
    {
        const int       thigh = side == 0 ? ThighL : ThighR;
        const glm::vec3 ankle = b.bones[thigh + 2].pos;
        const glm::vec2 at{ankle.x, ankle.y};
        const float     q     = stanceShare(side);
        const float     knee  = kneeFlex(b, thigh);
        const float     pitch = footPitch(b, side) - lt.restPitch[side];
        a.pitchLo             = za::min(a.pitchLo, pitch);
        a.pitchHi             = za::max(a.pitchHi, pitch);
        {
            // (legs2) The drawn foot's ends: the toes' tips and the heel's back along the bone (the skeleton's toe
            // point is toeLength ahead of the ankle on it), over the floor.
            const glm::vec3 along = b.bones[thigh + 2].rot[0] * (toeLength(side) * b.m2w);
            const float     tip   = (ankle + along * footToeTip).z - b.footFloorZ;
            const float     heel  = (ankle - along * footHeelBack).z - b.footFloorZ - bind().pos[thigh + 2].z * b.m2w;
            const float     low   = za::min(tip, heel);
            if (low < a.soleLo)
            {
                a.soleLo      = low;
                a.soleLoQ     = q;
                a.soleLoPitch = pitch;
                a.soleLoToe   = tip <= heel;
            }
        }
        if (q >= 0.f)
        {
            a.kneeStanceLo = za::min(a.kneeStanceLo, knee);
            a.kneeStanceHi = za::max(a.kneeStanceHi, knee);
            if (!a.wasPlanted[side])
            {
                // A landing: the step from the other foot's last.
                a.landings++;
                if (a.lastSide == 1 - side)
                {
                    a.stepSum += glm::length(glm::vec2{ankle.x - a.lastLanding.x, ankle.y - a.lastLanding.y}) / k;
                    a.steps++;
                }
                a.lastLanding = ankle;
                a.lastSide    = side;
            }
            else if (a.havePrev[side])
            {
                const float slide = glm::length(at - a.prev[side]) / k;
                a.allSlide += slide;
                a.allGround += moved;
                if (q > 0.2f && q < 0.55f)
                {
                    a.midSlide += slide;
                    a.midGround += moved;
                }
            }
        }
        else
        {
            a.kneeSwingHi = za::max(a.kneeSwingHi, knee);
            const float h = (ankle.z - b.footFloorZ) / k - bind().pos[thigh + 2].z;
            a.liftHi      = za::max(a.liftHi, h);
        }
        a.wasPlanted[side] = q >= 0.f;
        a.havePrev[side]   = true;
        a.prev[side]       = at;
    }
    if (lt.strip && (lt.phase == Walk || lt.phase == Run) && a.n % 2 == 0)
    {
        // The joints from where the sample began, metres of the body: hips, knees, ankles, toes (left then right).
        char line[512];
        int  len = q_snprintf(line, sizeof(line), "legstrip %s %d", phaseName(lt.phase), a.n);
        for (int side = 0; side < 2; side++)
        {
            const int       thigh = side == 0 ? ThighL : ThighR;
            const glm::vec3 toe   = b.bones[thigh + 2].pos + b.bones[thigh + 2].rot[0] * (0.14f * k);
            const glm::vec3 pts[4]{b.bones[thigh].pos, b.bones[thigh + 1].pos, b.bones[thigh + 2].pos, toe};
            for (const glm::vec3& p : pts)
            {
                const glm::vec3 r = (p - lt.start) / k;
                len += q_snprintf(line + len, sizeof(line) - len, " %.3f %.3f %.3f", r.x, r.y, r.z);
            }
        }
        Con_Printf("%s %.3f\n", line, (b.footFloorZ - lt.start.z) / k);
    }
}

void report(const char* name, bool checkSlide, float slideMost, float wholeMost = 20.f)
{
    const Acc&  a       = lt.a;
    const float mid     = a.midGround > 1e-3 ? static_cast<float>(100.0 * a.midSlide / a.midGround) : 0.f;
    const float all     = a.allGround > 1e-3 ? static_cast<float>(100.0 * a.allSlide / a.allGround) : 0.f;
    const float secs    = a.n / 72.f;
    const float speed   = secs > 0.f ? static_cast<float>(a.ground) / secs : 0.f;
    const float step    = a.steps ? static_cast<float>(a.stepSum / a.steps) : 0.f;
    const float cadence = secs > 0.f ? a.landings / secs : 0.f;
    Con_Printf(
        "legs: %s (%s cycle): speed %.2f m/s, planted ankle slide mid-stance %.1f%% of the ground, whole stance "
        "%.1f%%; step %.2f m, cadence %.2f steps/s; knee planted %.0f..%.0f deg, swinging up to %.0f deg; ankle "
        "rise %.2f m; foot pitch %.0f..%.0f deg; duty %.2f, hips sunk %.3f m; dragged %.3f m, drawn in %.3f m a frame\n",
        name,
        lt.old ? "old" : "new",
        speed,
        mid,
        all,
        step,
        cadence,
        a.kneeStanceLo < 900.f ? a.kneeStanceLo : 0.f,
        a.kneeStanceHi,
        a.kneeSwingHi,
        a.liftHi,
        a.pitchLo < 900.f ? a.pitchLo : 0.f,
        a.pitchHi > -900.f ? a.pitchHi : 0.f,
        lt.old ? 0.5f : gait.duty,
        gait.drop,
        gait.slid - lt.slidAt,
        a.n ? (gait.pulled - lt.pulledAt) / a.n : 0.f);
    Con_Printf("legs: %s: the feet's ends over the floor at least %.2f units (the %s, %s %.2f, pitch %.0f deg)\n",
               name,
               a.soleLo < 900.f ? a.soleLo : 0.f,
               a.soleLoToe ? "toes" : "heel",
               a.soleLoQ >= 0.f ? "planted" : "swinging",
               a.soleLoQ,
               a.soleLoPitch);
    if (!lt.slopes && a.n > 0)
    {
        // (legs2: a rigid foot rolled about its ball sank its toes 2.2 units into the floor: vr_flat_feet_test)
        ltCheck(a.soleLo > -0.5f, "%s: no toes or heel into the floor (%.2f units at the lowest, -0.5)", name, a.soleLo);
    }
    if (checkSlide)
    {
        ltCheck(mid <= slideMost,
                "%s: the planted foot holds mid-stance (%.1f%% of the ground, at most %.0f%%)",
                name,
                mid,
                slideMost);
        ltCheck(all <= wholeMost, "%s: and through its roll heel to toe (%.1f%%, at most %.0f%%)", name, all, wholeMost);
        ltCheck(a.landings >= 3, "%s: steps taken (%d landings)", name, a.landings);
    }
}

[[nodiscard]] const char* turnOn()
{
    return flatplay::active() ? "+left\n" : "vr_snap_turn 0\nvr_mock_stick main -1 0\n";
}

[[nodiscard]] const char* turnOff()
{
    q_snprintf(lt.turnCmd, sizeof(lt.turnCmd), "vr_mock_stick main 0 0\nvr_snap_turn \"%s\"\n", lt.snapTurn);
    return flatplay::active() ? "-left\n" : lt.turnCmd;
}

// vrarena's open floor (as vr_bodylean_test's): each moving phase from its own place, setpos's angles its facing
// (setpos turns noclip on: `noclip` turns it off again). vrtesthall's stairs (x 96.., rising east, y 544..640) and its
// 22 degree ramp (x -240..-80, y 460..620, rising north), as vr_flatslide_rough_test's.
constexpr const char* runAt    = "-550 -700 24 0 0 0";
constexpr const char* strafeAt = "-550 -700 24 0 90 0"; // (facing north, strafing east along the run's line)
constexpr const char* backAt   = "-550 -700 24 0 180 0";
constexpr const char* circleAt = "-250 -761 24 0 0 0";
constexpr const char* stairsAt = "-50 592 24 0 0 0";
constexpr const char* rampAt   = "-160 300 24 0 90 0";

void next(int p)
{
    lt.phase    = p;
    lt.phaseAt  = vr_gametime;
    lt.settle   = 0;
    lt.frames   = 0;
    lt.a        = Acc{};
    lt.slidAt   = gait.slid;
    lt.pulledAt = gait.pulled;
    switch (p)
    {
        case Walk:
            Cbuf_InsertText(va("cl_alwaysrun 0\nsetpos %s\nnoclip\n+forward\n", runAt));
            break;
        case Run:
            Cbuf_InsertText(va("-forward\ncl_alwaysrun 1\nsetpos %s\nnoclip\n+forward\n", runAt));
            break;
        case Strafe:
            Cbuf_InsertText(va("-forward\nsetpos %s\nnoclip\n+moveright\n", strafeAt));
            break;
        case Back:
            Cbuf_InsertText(va("-moveright\nsetpos %s\nnoclip\n+back\n", backAt));
            break;
        case Circle:
            Cbuf_InsertText(va("-back\nsetpos %s\nnoclip\n+forward\n%s", circleAt, turnOn()));
            break;
        case Turn:
            Cbuf_InsertText(va("-forward\n"));
            break; // (still turning: once stood, on the spot)
        case StopRun:
            if (lt.stops)
            {
                const StopCase& c = stopCases[lt.stopCase];
                Cbuf_InsertText(va("cl_alwaysrun %d\nvr_body_gait_duty_walk %s\n%ssetpos %s\nnoclip\n+forward\n",
                                   c.run,
                                   c.dutyWalk ? c.dutyWalk : lt.dutyWalk,
                                   turnOff(),
                                   runAt));
                break;
            }
            Cbuf_InsertText(va("%ssetpos %s\nnoclip\n+forward\n", turnOff(), runAt));
            break;
        case Stop:
            Cbuf_InsertText("-forward\n");
            break;
        case Stairs:
            Cbuf_InsertText(va("cl_alwaysrun 0\nsetpos %s\nnoclip\n+forward\n", stairsAt));
            break;
        case Ramp:
            Cbuf_InsertText(va("-forward\ncl_alwaysrun 1\nsetpos %s\nnoclip\n+forward\n", rampAt));
            break;
        case Done:
            Cbuf_InsertText(va("-forward\n-back\n-moveright\n%s", turnOff()));
            if (lt.stops)
            {
                Cbuf_InsertText(va("vr_body_gait_duty_walk %s\n", lt.dutyWalk));
            }
            break;
        default:
            break;
    }
}

// Walking steadily (settled), then sampled for sampleFrames.
[[nodiscard]] bool steady()
{
    if (lt.settle < settleFrames)
    {
        lt.settle = gait.amount > 0.95f && (lt.old || gait.legs > 0.f) ? lt.settle + 1 : 0;
        return false;
    }
    return true;
}

void frame(const Body& b)
{
    if (lt.phase == Off)
    {
        return;
    }
    const float dt = 1.f / 72.f;
    if (lt.phase != Done && vr_gametime - lt.phaseAt > phaseTimeout)
    {
        lt.old = false; // (a time-out fails either cycle)
        ltCheck(false, "timed out in %s (walk %.2f, legs %.0f)", phaseName(lt.phase), gait.amount, gait.legs);
        next(Done);
    }
    switch (lt.phase)
    {
        case Still:
            if (++lt.frames >= 40)
            {
                lt.restPitch[0] = footPitch(b, 0);
                lt.restPitch[1] = footPitch(b, 1);
                next(lt.slopes ? Stairs : lt.stops ? StopRun : Walk);
            }
            break;
        case Walk:
        case Run:
        case Strafe:
        case Back:
        case Circle:
            if (!steady())
            {
                break;
            }
            if (lt.a.n == 0)
            {
                lt.start   = b.bones[Pelvis].pos;
                lt.start.z = b.footFloorZ;
            }
            sample(b, dt);
            if (lt.a.n >= sampleFrames)
            {
                const int p = lt.phase;
                report(phaseName(p), true, 5.f);
                if (p == Walk)
                {
                    ltCheck(lt.a.kneeSwingHi >= 45.f,
                            "walk: the swinging knee bends (%.0f deg, at least 45)",
                            lt.a.kneeSwingHi);
                    ltCheck(lt.a.pitchHi - lt.a.pitchLo >= 25.f,
                            "walk: the foot rolls heel to toe (%.0f deg of pitch, at least 25)",
                            lt.a.pitchHi - lt.a.pitchLo);
                }
                if (p == Run)
                {
                    ltCheck(lt.a.kneeSwingHi >= 85.f,
                            "run: the heel kicks up (swinging knee %.0f deg, at least 85)",
                            lt.a.kneeSwingHi);
                    ltCheck(lt.a.kneeStanceHi >= 10.f && lt.a.kneeStanceHi <= 70.f,
                            "run: the planted knee bent, not folded (%.0f deg, 10..70)",
                            lt.a.kneeStanceHi);
                }
                next(p == Walk ? Run : p == Run ? Strafe : p == Strafe ? Back : p == Back ? Circle : Turn);
            }
            break;
        case Turn:
            if (gait.amount > 0.05f)
            {
                break; // (slowing to a stand first)
            }
            if (lt.a.n == 0)
            {
                lt.stepsAt = footSteps[0] + footSteps[1];
            }
            lt.a.n++;
            for (int side = 0; side < 2; side++)
            {
                const glm::vec3 p = b.bones[side == 0 ? FootL : FootR].pos;
                if (lt.a.havePrev[side])
                {
                    lt.a.allSlide += glm::length(glm::vec2{p.x, p.y} - lt.a.prev[side]) / za::max(b.m2w, 1e-3f);
                }
                lt.a.prev[side]     = {p.x, p.y};
                lt.a.havePrev[side] = true;
            }
            if (lt.a.n >= turnFrames)
            {
                const Acc& a = lt.a;
                Con_Printf("legs: turn on the spot: the ankles moved %.2f m in %d frames, %u steps\n",
                           a.allSlide,
                           a.n,
                           footSteps[0] + footSteps[1] - lt.stepsAt);
                next(StopRun);
            }
            break;
        case StopRun:
            // (stops: a frame count on to let go at another point of the cycle)
            if (steady() && lt.frames++ >= (lt.stops ? stopCases[lt.stopCase].later : 0))
            {
                next(Stop);
            }
            break;
        case Stop:
        {
            sample(b, dt);
            Acc& a = lt.a;
            if (a.n == 1)
            {
                a.stopDuty = gait.duty; // (running still: the run's)
            }
            // (gemrev4) Once the cycle is finishing its step: the feet lifting off (none should) and landing.
            if (gait.stopping && a.stopAt < 0)
            {
                a.stopAt      = a.n;
                a.stoppedDuty = gait.duty;
            }
            for (int side = 0; side < 2; side++)
            {
                const bool p = gait.feet[side].planted;
                if (gait.stopping && a.stopPlanted[side] != p)
                {
                    (p ? a.stopLandings : a.stopToeOffs)++;
                }
                a.stopPlanted[side] = p;
            }
            if (lt.strip && lt.a.n % 6 == 0 && lt.frames == 0)
            {
                Con_Printf("legs: stopping: frame %d phase %.2f was %.2f rate %.2f planted %d %d legs %.0f walk %.2f\n",
                           lt.a.n,
                           gait.phase,
                           gait.prevPhase,
                           gait.rate,
                           gait.feet[0].planted ? 1 : 0,
                           gait.feet[1].planted ? 1 : 0,
                           gait.legs,
                           gait.amount);
            }
            if (gait.legs <= 0.f && lt.frames == 0)
            {
                lt.frames = lt.a.n;
            }
            if (lt.a.n >= stopFrames || (lt.frames > 0 && lt.a.n >= lt.frames + stoodFrames))
            {
                Con_Printf(
                    "legs: stop: standing after %d frames, the planted ankles slid %.3f m (walk %.2f, cycle %.0f, "
                    "planted %d %d, duty %.2f)\n",
                    lt.frames,
                    lt.a.allSlide,
                    gait.amount,
                    gait.legs,
                    gait.feet[0].planted ? 1 : 0,
                    gait.feet[1].planted ? 1 : 0,
                    gait.duty);
                ltCheck(lt.old || (lt.frames > 0 && lt.frames < 150),
                        "stop: the swinging foot finishes its step, then both stand (%d frames)",
                        lt.frames);
                const char* name  = stopCases[lt.stopCase].name;
                const int   steps = a.stopAt >= 0 && lt.frames > 0 ? lt.frames - a.stopAt : -1;
                Con_Printf("legs: stop (%s): duty %.2f running, %.2f stopped; finishing the step %d frames, %d lift-offs, %d landings\n",
                           name,
                           a.stopDuty,
                           a.stoppedDuty,
                           steps,
                           a.stopToeOffs,
                           a.stopLandings);
                ltCheck(lt.old || (lt.frames > 0 && a.stopToeOffs == 0 && a.stopLandings <= 2 && steps < 72),
                        "stop (%s): one step: no foot lifts off once stopped (%d lift-offs, %d landings, %d frames, "
                        "under 72)",
                        name,
                        a.stopToeOffs,
                        a.stopLandings,
                        steps);
                if (lt.stops && lt.stopCase + 1 < stopCaseCount)
                {
                    lt.stopCase++;
                    next(StopRun);
                }
                else
                {
                    next(Done);
                }
            }
            break;
        }
        case Stairs:
        case Ramp:
        {
            if (!steady())
            {
                break;
            }
            if (lt.a.n == 0)
            {
                lt.start   = b.bones[Pelvis].pos;
                lt.start.z = b.footFloorZ;
            }
            sample(b, dt);
            const glm::vec3 o{cl_entities[cl.viewentity].origin[0], cl_entities[cl.viewentity].origin[1], 0.f};
            const bool      past = lt.phase == Stairs ? o.x > 260.f : o.y > 640.f;
            if (past || lt.a.n >= 2 * sampleFrames)
            {
                // (the ramp slow, about 3 m/s: the roll heel to toe is most of the ankle's move through a stance)
                report(phaseName(lt.phase), true, 10.f, lt.phase == Stairs ? 20.f : 40.f);
                next(lt.phase == Stairs ? Ramp : Done);
            }
            break;
        }
        case Done:
            lt.tally.verdict("legs");
            lt.phase = Off;
            break;
        default:
            break;
    }
}

void test_f()
{
    lt = LegsTest{};
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        lt.slopes = lt.slopes || !q_strcasecmp(Cmd_Argv(i), "slopes");
        lt.strip  = lt.strip || !q_strcasecmp(Cmd_Argv(i), "strip");
        lt.stops  = lt.stops || !q_strcasecmp(Cmd_Argv(i), "stops");
    }
    q_snprintf(lt.dutyWalk, sizeof(lt.dutyWalk), "%s", Cvar_VariableString("vr_body_gait_duty_walk"));
    lt.old = vr_body_gait.value == 0.f;
    q_snprintf(lt.snapTurn, sizeof(lt.snapTurn), "%s", Cvar_VariableString("vr_snap_turn"));
    Cbuf_InsertText("-forward\n-back\n-moveright\n-left\n");
    next(Still);
}

} // namespace

void legsTestFrame(const Body& b, const hands::State&)
{
    if (!posingOther())
    {
        frame(b);
    }
}

void initLegsTest()
{
    Cmd_AddCommand("vr_legs_test", test_f);
}

} // namespace qvr::avatar::detail
