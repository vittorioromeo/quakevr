#include "vr_pose_hosts.hpp"
// vr_avatar_legstest.cpp -- vr_legs_test (legs, his note 2026-12-07: the feet "skating" rather than walking;
// archive/ROUND26.md "legs"): the local body's walk and run cycle measured on the posed body (from pose(), a phase at a
// time, each ended by its own condition: a counted number of frames once the walk has settled, or the body past a
// place). For each phase: how far each planted foot's ankle moves in the world through the middle of its stance (should
// be about nothing: the "skating"), and through all of it (the roll heel to toe moves the ankle a little about the heel
// and the ball), against the ground the body covers then; the step length and the cadence (counted landings); the
// knee's bend planted and swinging; the swinging ankle's rise; the foot's pitch. `vr_legs_test` on vrarena's open
// floor: walking, running, strafing, running backwards, a running circle, turning on the spot, stopping. `vr_legs_test
// slopes` on vrtesthall: walking up its stairs and running up its ramp. `strip` after either prints `legstrip` lines
// (the legs' joints, every second frame, walking and running) for Misc/quakevr/legs_strip.py. With vr_body_gait 0 (the
// old cycle) the numbers only, no checks. `vr_legs_test stops` (gemrev4) on vrarena: stopping only, from a run at a few
// points of the cycle and with vr_body_gait_duty_walk 0.5 (restored after): once stopped no foot lifts off, one step.
// (legs3) Every sampled phase also checks a person's joints: the knee bent 0..150 deg and hinging forward (its bend
// towards the leg's front, never backwards), the hip's flexion, abduction and adduction in a person's range; and prints
// the ankles' least gap across the body, the knees' and ankles' place along the body's forward, the hips' bounce and
// the share of frames in the air. `vr_legs_test dirs` (vrarena, flat-screen for the crouched cases): every way and
// speed (dirCases: walking and running forward, backwards, strafing, the four diagonals, crouch walking forward,
// sideways and backwards), each checked as above and for its own: the feet never cross (the gap across the body), a
// run's bounce small and level, crouched the knees ahead of the hips and the feet under the body. `shots` with it: one
// cycle of screenshots from the side and from the front for each (vr_body_legs_cam's camera following the body; a
// `legshot` line each), for Misc/quakevr/legs_shots.py. Verdict legs.
#include "vr_avatar_hosted.hpp"
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "vr_trace_client.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "vr_testkit.hpp"
#include "vr_flatplay.hpp"
#include "vr_flycam.hpp"
#include "vr_api_host.h"
#include "vr_api_runtime.h"
#include "cvars/vr_cvars_body.hpp"
#include "tunables/vr_tunables_body.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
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
    Dirs, // (legs3) dirCases, each in turn
    Shots,
    Watch, // (vrfeel) `watch`: whatever the body does (a take's replay, a player), sampled until `report`
    // (vrfeel, his note 2026-12-12 "baby steps") A headset player watching his own legs: the head pitched 60 degrees
    // down, the eyes forward and down about the neck's top as a real head's go (not turned in place, as vr_mock_look
    // turns it), stood so for 6 s, then walked: the steps as long and the knees as high as looking ahead.
    LookWait,
    LookWalk,
    Done = 99
};

// (legs3) The ways and speeds `vr_legs_test dirs` walks, each from the run's place travelling east (the body faced so
// that its keys take it east), crouched with the flat-screen crouch (a headset game skips those).
struct DirCase
{
    const char* name;
    const char* keys;
    int         run; // cl_alwaysrun
    bool        crouch;
    bool        straight; // the feet must never cross
    int         along;    // the keys' way: 1 forward, -1 back
    int         side;     // ... 1 left, -1 right
};
// clang-format off
constexpr DirCase dirCases[]{
    {"walk forward",            "+forward\n",             0, false, true,  1,  0},
    {"run forward",             "+forward\n",             1, false, true,  1,  0},
    {"walk backwards",          "+back\n",                0, false, true, -1,  0},
    {"run backwards",           "+back\n",                1, false, true, -1,  0},
    {"walk strafe right",       "+moveright\n",           0, false, true,  0, -1},
    {"run strafe right",        "+moveright\n",           1, false, true,  0, -1},
    {"run strafe left",         "+moveleft\n",            1, false, true,  0,  1},
    {"walk diagonal fwd right", "+forward\n+moveright\n", 0, false, true,  1, -1},
    {"run diagonal fwd left",   "+forward\n+moveleft\n",  1, false, true,  1,  1},
    {"run diagonal back left",  "+back\n+moveleft\n",     1, false, true, -1,  1},
    {"walk diagonal back right","+back\n+moveright\n",    0, false, true, -1, -1},
    {"crouch walk forward",     "+forward\n",             0, true,  true,  1,  0},
    {"crouch strafe right",     "+moveright\n",           0, true,  true,  0, -1},
    {"crouch walk backwards",   "+back\n",                0, true,  true, -1,  0},
};
// clang-format on
constexpr int dirCaseCount = sizeof(dirCases) / sizeof(dirCases[0]);
constexpr int shotsACycle  = 8;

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
        case Watch:
            return "watch";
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
constexpr int    lookFrames   = 432;  // (vrfeel) LookWait: 6 s looking down before the walk
constexpr float  lookPitch    = 60.f; // ... this far down (his take's: 54..63 degrees)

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
    // (legs3) a person's joints, every frame (degrees; metres of the body along the body's own axes)
    float kneeHi{0.f};                         // the most either knee bends
    float hingeLo{1.f};                        // the least cosine of a bent knee's bend with the leg's front
    float hipFlexLo{999.f}, hipFlexHi{-999.f}; // the thigh forward of straight down (back: negative)
    float abductLo{999.f}, abductHi{-999.f};   // ... out to its own side (in: negative)
    float gapLo{999.f};                        // the ankles' least gap across the body (left's less right's)
    float kneeFwdLo{999.f}, kneeFwdHi{-999.f}; // the knees along the body's forward from their hips
    float ankleFwdLo{999.f}, ankleFwdHi{-999.f};
    float pelvisLo{999.f}, pelvisHi{-999.f}; // the pelvis over the floor
    float trunkTipHi{-999.f};                // (legs5) the trunk tipped forward, degrees at the most
    int   flight{0};                         // frames neither foot planted
    // (gaitfix) Frame-to-frame smoothness: body-relative ankle displacement, velocity-jump (accel), vertical jump, knee angle jump.
    glm::vec3 prevRel[2]{};
    glm::vec3 prevRelVel[2]{};
    float     prevAnkleZ[2]{0.f, 0.f};
    float     prevKnee[2]{0.f, 0.f};
    bool      haveSmooth[2]{false, false};
    bool      haveSmoothVel[2]{false, false};
    float     ankleStepHi{0.f};  // max single-frame body-relative ankle displacement (m)
    float     ankleAccelHi{0.f}; // max single-frame body-relative ankle velocity jump (m/frame^2)
    float     ankleZJumpHi{0.f}; // max single-frame ankle height jump over floor (m)
    float     kneeJumpHi{0.f};   // max single-frame knee angle jump (deg)
};

struct LegsTest
{
    int       phase{Off};
    double    phaseAt{0.0};
    int       settle{0};
    int       frames{0};
    bool      slopes{false};
    bool      strip{false};
    bool      old{false};                   // vr_body_gait 0: numbers only
    bool      watch{false};                 // (vrfeel) `watch`: numbers only, nothing driven
    float     walkSpan{0.f}, walkKnee{0.f}; // (vrfeel) the level walk's ankle reach along the way and swinging knee
    bool      stops{false};                 // (gemrev4) `stops`: only the stops, each case of stopCases
    int       stopCase{0};
    bool      dirs{false};  // (legs3) `dirs`: the ways and speeds of dirCases
    bool      shots{false}; // ... and a cycle of screenshots from each side
    int       dirCase{0};
    int       dirFirst{0}, dirLast{0}; // dirs' first and last case, plus one (0: all)
    int       cleared{0};              // (legs4) monsters removed from the field (clearField)
    int       shotView{0};             // Shots: 1 the side's, 2 the front's
    int       shotFrame{-1};           // ... frames since the left foot landed (-1: waiting for it)
    float     shotCycle{0.f};          // ... frames a cycle
    int       shotsTaken{0};
    char      legsCam[16]{};              // vr_body_legs_cam as it was
    char      dutyWalk[16]{};             // vr_body_gait_duty_walk as it was
    unsigned  stepsAt{0u};                // turning: the steps before
    float     slidAt{0.f}, pulledAt{0.f}; // Gait::slid, Gait::pulled as the phase began
    float     restPitch[2]{0.f, 0.f};
    glm::vec3 start{0.f};
    Acc       a;
    testkit::Tally tally;
    char           turnCmd[96]{};
    char           snapTurn[16]{};
};
LegsTest lt; // seat-shared: a test's own (one at a time, the local body)

} // namespace

// (legs3) vr_body_legs_cam's subject: the local body as last posed.
struct LegsCam
{
    glm::vec3 pelvis{0.f};
    glm::vec3 fwd{1.f, 0.f, 0.f};
    float     floor{0.f};
    float     headHeight{0.f}; // (vrfeel) the eyes over the floor, metres (hands::State::headHeight)
    bool      valid{false};
};
LegsCam legsCam; // seat-shared: the local body's (one camera)

namespace
{

void ltCheck(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (lt.old || lt.watch)
    {
        return; // (the old cycle, a watched body: the numbers only)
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
    auto&           gait = qvr::avatar::detail::activeMotion().gait;
    const WalkState w    = walkState();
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
    auto&           gait  = qvr::avatar::detail::activeMotion().gait;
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
        {
            // (gaitfix) Frame-to-frame ankle & knee smoothness in body-relative metres.
            const glm::vec3 rel    = (ankle - b.bones[Pelvis].pos) / k;
            const float     ankleZ = (ankle.z - b.footFloorZ) / k;
            if (a.haveSmooth[side])
            {
                const glm::vec3 dv = rel - a.prevRel[side];
                a.ankleStepHi      = za::max(a.ankleStepHi, glm::length(dv));
                a.ankleZJumpHi     = za::max(a.ankleZJumpHi, za::abs(ankleZ - a.prevAnkleZ[side]));
                a.kneeJumpHi       = za::max(a.kneeJumpHi, za::abs(knee - a.prevKnee[side]));
                if (a.haveSmoothVel[side])
                {
                    a.ankleAccelHi = za::max(a.ankleAccelHi, glm::length(dv - a.prevRelVel[side]));
                }
                a.prevRelVel[side]    = dv;
                a.haveSmoothVel[side] = true;
            }
            a.prevRel[side]    = rel;
            a.prevAnkleZ[side] = ankleZ;
            a.prevKnee[side]   = knee;
            a.haveSmooth[side] = true;
        }
        {
            // (legs3) A person's joints: the knee's bend and its way (from the hip-to-ankle line towards the leg's
            // front: between the body's and the foot's, as solveLeg's kneeDir), the thigh's flexion and abduction.
            const glm::vec3 hip = b.bones[thigh].pos, kn = b.bones[thigh + 1].pos;
            const glm::vec3 thighV = kn - hip, line = ankle - hip;
            const glm::vec3 toes = b.bones[thigh + 2].rot[0];
            const glm::vec3 legFwd = glm::normalize(b.fwd + glm::normalize(glm::vec3{toes.x, toes.y, 0.f} + b.fwd * 1e-3f));
            a.kneeHi = za::max(a.kneeHi, knee);
            if (knee > 20.f && glm::length(line) > 1e-3f)
            {
                const glm::vec3 l1 = glm::normalize(line);
                const glm::vec3 n  = thighV - l1 * glm::dot(thighV, l1);
                if (glm::length(n) > 1e-4f)
                {
                    a.hingeLo = za::min(a.hingeLo,
                                        glm::dot(glm::normalize(n), glm::normalize(legFwd + UP * (0.8f * b.crouchPose))));
                }
            }
            const glm::vec3 outward = side == 0 ? b.left : -b.left;
            // (the hip's flexion from the trunk's line, as a person's is measured: a crouch tips the trunk forward)
            const glm::vec3 trunkUp  = glm::normalize(b.bones[Chest].pos - b.bones[Pelvis].pos + UP * 1e-4f);
            const glm::vec3 trunkFwd = glm::normalize(b.fwd - trunkUp * glm::dot(b.fwd, trunkUp) + b.fwd * 1e-4f);
            const float     flex     = glm::degrees(za::atan2(glm::dot(thighV, trunkFwd), -glm::dot(thighV, trunkUp)));
            // (off the trunk's front-to-back plane: a thigh drawn up past level in a squat is still in it, and leaning
            // into a curve or a strafe the trunk leans with the legs)
            const glm::vec3 outT   = glm::normalize(outward - trunkUp * glm::dot(outward, trunkUp) + outward * 1e-4f);
            const float     abduct = glm::degrees(
                za::asin(za::clamp(glm::dot(thighV, outT) / za::max(glm::length(thighV), 1e-5f), -1.f, 1.f)));
            a.hipFlexLo  = za::min(a.hipFlexLo, flex);
            a.hipFlexHi  = za::max(a.hipFlexHi, flex);
            a.abductLo   = za::min(a.abductLo, abduct);
            a.abductHi   = za::max(a.abductHi, abduct);
            a.kneeFwdLo  = za::min(a.kneeFwdLo, glm::dot(thighV, b.fwd) / k);
            a.kneeFwdHi  = za::max(a.kneeFwdHi, glm::dot(thighV, b.fwd) / k);
            a.ankleFwdLo = za::min(a.ankleFwdLo, glm::dot(line, b.fwd) / k);
            a.ankleFwdHi = za::max(a.ankleFwdHi, glm::dot(line, b.fwd) / k);
        }
    }
    {
        // (across the legs' own frame: turned towards a diagonal's way, Gait::hipTurn, the stride follows the hips)
        const float     legYaw  = glm::radians(gait.legs > 0.f ? gait.hipTurn : 0.f);
        const glm::vec3 legLeft = b.left * za::cos(legYaw) -
                                  b.fwd * za::sin(legYaw); // (the body's left turned by legYaw to the left)
        const glm::vec3 across  = b.bones[FootL].pos - b.bones[FootR].pos;
        a.gapLo                 = za::min(a.gapLo, glm::dot(across, legLeft) / k);
        const float pelvis      = (b.bones[Pelvis].pos.z - b.footFloorZ) / k;
        a.pelvisLo              = za::min(a.pelvisLo, pelvis);
        a.pelvisHi              = za::max(a.pelvisHi, pelvis);
        // (legs5) The trunk's tip forward from upright, degrees (the pelvis to the chest).
        const glm::vec3 trunk = b.bones[Chest].pos - b.bones[Pelvis].pos;
        a.trunkTipHi = za::max(a.trunkTipHi, glm::degrees(za::atan2(glm::dot(trunk, b.fwd), za::max(trunk.z, 1e-4f))));
        const WalkState w = walkState();
        a.flight += !w.planted[0] && !w.planted[1] ? 1 : 0;
    }
    if (lt.strip && (lt.phase == Walk || lt.phase == Run || lt.phase == Dirs || lt.phase == Circle || lt.phase == Watch) &&
        a.n % 2 == 0)
    {
        // The joints from where the sample began, metres of the body: hips, knees, ankles, toes (left then right); the
        // floor; (legs4) the body's yaw and the trunk's up (pelvis to chest).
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
        const glm::vec3 trunkUp = glm::normalize(b.bones[Chest].pos - b.bones[Pelvis].pos + UP * 1e-4f);
        Con_Printf("%s %.3f %.1f %.3f %.3f %.3f\n",
                   line,
                   (b.footFloorZ - lt.start.z) / k,
                   glm::degrees(za::atan2(b.fwd.y, b.fwd.x)),
                   trunkUp.x,
                   trunkUp.y,
                   trunkUp.z);
    }
}

void report(const char* name, bool checkSlide, float slideMost, float wholeMost = 20.f)
{
    auto&       gait    = qvr::avatar::detail::activeMotion().gait;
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
    }
    if (a.n > 0)
    {
        ltCheck(a.landings >= 3, "%s: steps taken (%d landings)", name, a.landings);
    }
}

// (legs3) A person's joints through the phase (every sampled phase), the feet never crossing (`straight`: the ways
// with no turn), crouched the knees ahead and the feet under the body, running the hips' bounce small.
void reportJoints(const char* name, bool straight, bool crouch, bool running)
{
    auto&       gait   = qvr::avatar::detail::activeMotion().gait;
    const Acc&  a      = lt.a;
    const float flight = a.n ? static_cast<float>(a.flight) / a.n : 0.f;
    const float bounce = a.pelvisHi - a.pelvisLo;
    Con_Printf(
        "legs: %s: joints: knee up to %.0f deg, its bend with the leg's front at least %.2f; hip flexion %.0f..%.0f "
        "deg, abduction %.0f..%.0f deg; the ankles' gap across %.2f m at the least; knees %.2f..%.2f m and ankles "
        "%.2f..%.2f m ahead of the hips; pelvis %.2f..%.2f m (bounce %.3f), the trunk tipped %.0f deg; in the air %.0f%% of the frames; the "
        "cycle's cadence %.2f steps/s, stance ground %.2f m\n",
        name,
        a.kneeHi,
        a.hingeLo,
        a.hipFlexLo,
        a.hipFlexHi,
        a.abductLo,
        a.abductHi,
        a.gapLo,
        a.kneeFwdLo,
        a.kneeFwdHi,
        a.ankleFwdLo,
        a.ankleFwdHi,
        a.pelvisLo,
        a.pelvisHi,
        bounce,
        a.trunkTipHi,
        100.f * flight,
        2.f * gait.rate,
        gait.contact);
    Con_Printf("legs: %s: smoothness: max ankle step %.3f m/f, accel %.3f m/f^2, vertical jump %.3f m/f, knee jump %.1f deg/f\n",
               name,
               a.ankleStepHi,
               a.ankleAccelHi,
               a.ankleZJumpHi,
               a.kneeJumpHi);
    if (a.n == 0)
    {
        return;
    }
    // (a full squat -- the flat crouch sits the pelvis a quarter metre off the floor -- folds a person's knee to about
    // 160: Hemmerich 2006)
    const float kneeMost = crouch ? 160.f : 150.f;
    ltCheck(a.kneeHi <= kneeMost, "%s: the knees bend at most %.0f deg (%.0f)", name, kneeMost, a.kneeHi);
    ltCheck(a.hingeLo >= 0.2f, "%s: the knees hinge forward, never backwards (%.2f, at least 0.20)", name, a.hingeLo);
    // (legs5) Crouched, a deep squat's: to 145 (the pelvis at a quarter metre off the floor, legs3-4, folded the thighs
    // up along the trunk, 140-180 deg and past it: the readout's -180..179; ROUND26 "legs5").
    const float flexMost = crouch ? 145.f : 120.f;
    ltCheck(a.hipFlexLo >= -35.f && a.hipFlexHi <= flexMost,
            "%s: the hips flex in a person's range (%.0f..%.0f deg from the trunk, -35..%.0f)",
            name,
            a.hipFlexLo,
            a.hipFlexHi,
            flexMost);
    ltCheck(a.abductLo >= -25.f && a.abductHi <= 45.f,
            "%s: the hips spread in a person's range (%.0f..%.0f deg, -25..45)",
            name,
            a.abductLo,
            a.abductHi);
    if (straight)
    {
        ltCheck(a.gapLo >= 0.04f, "%s: the feet never cross (the ankles %.2f m apart at the least, 0.04)", name, a.gapLo);
    }
    if (crouch)
    {
        ltCheck(a.kneeFwdLo >= -0.05f,
                "%s: crouched, the knees never behind the hips (%.2f m, at least -0.05)",
                name,
                a.kneeFwdLo);
        ltCheck(a.ankleFwdLo >= -0.3f && a.ankleFwdHi <= 0.6f,
                "%s: crouched, the feet under the knees and the body (%.2f..%.2f m ahead of the hips, -0.3..0.6: a squat sits back)",
                name,
                a.ankleFwdLo,
                a.ankleFwdHi);
    }
    if (running)
    {
        ltCheck(bounce <= 0.08f, "%s: the hips' bounce small (%.3f m, at most 0.08)", name, bounce);
    }
    if (!lt.slopes)
    {
        // (gaitfix) Smoothness: no vertical ankle cliffs/teleports or knee angle snaps on flat ground.
        ltCheck(a.ankleZJumpHi <= 0.085f,
                "%s: smooth vertical ankle motion (max %.3f m/frame, at most 0.085)",
                name,
                a.ankleZJumpHi);
        ltCheck(a.kneeJumpHi <= 28.f, "%s: smooth knee angle motion (max %.1f deg/frame, at most 28)", name, a.kneeJumpHi);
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
constexpr float       dirsAt[3]{-550.f, -700.f, 24.f}; // (legs3: the run's place, each way facing so that it goes east)

void next(int p);

// (legs3) dirs: the next of dirCases (a headset game skips the crouched ones: the crouch is flat-screen's), or done.
void nextDir()
{
    while (++lt.dirCase < dirCaseCount && dirCases[lt.dirCase].crouch && !flatplay::active())
    {
    }
    const bool past = lt.dirLast > 0 && lt.dirCase > lt.dirLast - 1;
    next(lt.dirCase < dirCaseCount && !past ? Dirs : Done);
}

void next(int p)
{
    auto& gait  = qvr::avatar::detail::activeMotion().gait;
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
        case LookWait:
        {
            // The eyes about the neck's top (lookAboutNeck).
            const glm::vec2 eyes = lookAboutNeck(lookPitch);
            Cbuf_InsertText(va("-forward\ncl_alwaysrun 0\n%ssetpos %s\nnoclip\nvr_mock_hand head 0 %.4f %.4f %.1f 0 0\n",
                               turnOff(),
                               runAt,
                               legsCam.headHeight + eyes.x,
                               -eyes.y,
                               -lookPitch));
            break;
        }
        case LookWalk:
            Cbuf_InsertText("+forward\n");
            break;
        case Stairs:
            Cbuf_InsertText(va("cl_alwaysrun 0\nsetpos %s\nnoclip\n+forward\n", stairsAt));
            break;
        case Ramp:
            Cbuf_InsertText(va("-forward\ncl_alwaysrun 1\nsetpos %s\nnoclip\n+forward\n", rampAt));
            break;
        case Dirs:
        {
            const DirCase& c = dirCases[lt.dirCase];
            // Facing so that the keys' move goes east: Quake's side speed is not its forward one (a diagonal's way
            // is not 45 degrees off).
            const float along = c.along > 0   ? Cvar_VariableValue("cl_forwardspeed")
                                : c.along < 0 ? -Cvar_VariableValue("cl_backspeed")
                                              : 0.f;
            const float side  = static_cast<float>(c.side) * Cvar_VariableValue("cl_sidespeed");
            const float yaw   = -glm::degrees(za::atan2(side, along));
            Cbuf_InsertText(
                va("-forward\n-back\n-moveright\n-moveleft\n%scl_alwaysrun %d\nsetpos %.0f %.0f %.0f 0 %.1f 0\n"
                   "noclip\n%s%s",
                   c.crouch ? "" : "-flatcrouch\n",
                   c.run,
                   dirsAt[0],
                   dirsAt[1],
                   dirsAt[2],
                   yaw,
                   c.crouch ? "+flatcrouch\n" : "",
                   c.keys));
            break;
        }
        case Shots:
            lt.shotView   = 1;
            lt.shotFrame  = -1;
            lt.shotsTaken = 0;
            Cbuf_InsertText("vr_body_legs_cam 1\n");
            break;
        case Done:
            if (lt.dirs)
            {
                Cbuf_InsertText(va("-moveleft\n-flatcrouch\nvr_body_legs_cam \"%s\"\n", lt.legsCam));
            }
            Cbuf_InsertText(va("-forward\n-back\n-moveright\n%s", turnOff()));
            if (!lt.stops && !lt.slopes && !lt.dirs && !flatplay::active())
            {
                Cbuf_InsertText("vr_mock_hand head\nvr_mock_look 0 0\n"); // (LookWait's head back as it stands)
            }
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
    auto& gait = qvr::avatar::detail::activeMotion().gait;
    if (lt.settle < settleFrames)
    {
        lt.settle = gait.amount > 0.95f && (lt.old || gait.legs > 0.f) ? lt.settle + 1 : 0;
        return false;
    }
    return true;
}

// (legs4) vrarena is an arena map: its waves run on their own (arenawaves::isArenaMap, vr_arena 0 or not), by rolls
// different every run (vr_arena_seed 0). A grunt walking into the run's line slowed and stopped the body mid-case (a
// diagonal at 0 m/s for a frame, the planted feet "sliding" 16%): the numbers moved run to run. The test keeps the
// field clear: every monster is removed while it runs (QC's remove()).
void clearField()
{
    lt.cleared += qvr::localpose::host().avatar.clearField();
}

void frame(const Body& b)
{
    auto& motionState = qvr::avatar::detail::activeMotion();
    auto& footSteps   = motionState.footSteps;
    auto& gait        = motionState.gait;
    if (lt.phase == Off)
    {
        return;
    }
    if (lt.phase == Watch)
    {
        // (vrfeel) Only while the body walks: a take's standing lead-in and pauses are not its walk.
        if (gait.amount > 0.5f)
        {
            if (lt.a.n == 0)
            {
                lt.start   = b.bones[Pelvis].pos;
                lt.start.z = b.footFloorZ;
            }
            sample(b, gait.dt > 0.f ? gait.dt : 1.f / 72.f);
            if (lt.strip && lt.a.n % 6 == 0)
            {
                // (the cycle's own state beside the strip's rows: why the legs do what the rows show)
                Con_Printf(
                    "legswatch %d walk %.2f air %.2f legs %.0f blend %.2f speed %.2f step %.2f contact %.2f rate %.2f "
                    "run %.2f fwd %.2f side %.2f back %.2f hipturn %.0f stop %d ground %d planted %d %d duty %.2f\n",
                    lt.a.n,
                    gait.amount,
                    gait.air,
                    gait.legs,
                    gait.legsBlend,
                    gait.speed,
                    gait.stepLen,
                    gait.contact,
                    gait.rate,
                    gait.runShare,
                    gait.forward,
                    gait.sideways,
                    gait.backwards,
                    gait.hipTurn,
                    gait.stopping ? 1 : 0,
                    gait.ikGrounded ? 1 : 0,
                    gait.feet[0].planted ? 1 : 0,
                    gait.feet[1].planted ? 1 : 0,
                    gait.duty);
            }
        }
        return;
    }
    if (lt.phase != Done)
    {
        clearField();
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
                next(lt.slopes ? Stairs : lt.stops ? StopRun : lt.dirs ? Dirs : Walk);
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
                const int  p          = lt.phase;
                const bool checkSlide = p != Strafe && p != Circle;
                report(phaseName(p), checkSlide, 5.f);
                reportJoints(phaseName(p), p != Circle, false, p == Run);
                if (p == Strafe)
                {
                    const float cycCad = 2.f * gait.rate;
                    ltCheck(cycCad <= 3.2f, "strafe: natural cadence (%.2f steps/s, at most 3.2)", cycCad);
                }
                else if (p == Circle)
                {
                    const float cycCad = 2.f * gait.rate;
                    ltCheck(cycCad <= 3.5f, "circle: natural cadence (%.2f steps/s, at most 3.5)", cycCad);
                }
                if (p == Walk)
                {
                    lt.walkSpan = lt.a.ankleFwdHi - lt.a.ankleFwdLo; // (LookWalk compares with these)
                    lt.walkKnee = lt.a.kneeSwingHi;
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
                    "planted %d %d, duty %.2f); smoothness: max ankle step %.3f m/f, accel %.3f m/f^2, vertical jump "
                    "%.3f m/f, knee jump %.1f deg/f\n",
                    lt.frames,
                    lt.a.allSlide,
                    gait.amount,
                    gait.legs,
                    gait.feet[0].planted ? 1 : 0,
                    gait.feet[1].planted ? 1 : 0,
                    gait.duty,
                    lt.a.ankleStepHi,
                    lt.a.ankleAccelHi,
                    lt.a.ankleZJumpHi,
                    lt.a.kneeJumpHi);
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
                ltCheck(lt.old || (a.ankleZJumpHi <= 0.085f && a.kneeJumpHi <= 35.f),
                        "stop (%s): smooth stop transition (vertical jump %.3f m/f <= 0.085, knee jump %.1f deg/f <= 35)",
                        name,
                        a.ankleZJumpHi,
                        a.kneeJumpHi);
                if (lt.stops && lt.stopCase + 1 < stopCaseCount)
                {
                    lt.stopCase++;
                    next(StopRun);
                }
                else
                {
                    // (vrfeel) A headset's walk watched from its own eyes, after the whole run (not `stops`).
                    next(!lt.stops && !flatplay::active() ? LookWait : Done);
                }
            }
            break;
        }
        case LookWait:
            // (the old standing height settled to the lowered eyes with a 4 s time: most of it by 6 s)
            if (++lt.frames >= lookFrames)
            {
                next(LookWalk);
            }
            break;
        case LookWalk:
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
            if (lt.a.n >= sampleFrames)
            {
                report("walk looking down", true, 5.f);
                reportJoints("walk looking down", true, false, false);
                const float span = lt.a.ankleFwdHi - lt.a.ankleFwdLo;
                Con_Printf(
                    "legs: walk looking down: the ankles' reach along the way %.2f m (the level walk's %.2f m), the "
                    "swinging knee %.0f deg (%.0f)\n",
                    span,
                    lt.walkSpan,
                    lt.a.kneeSwingHi,
                    lt.walkKnee);
                ltCheck(span >= 0.85f * lt.walkSpan,
                        "walk looking down: the steps as long as looking ahead (%.2f m of reach, the level walk's %.2f)",
                        span,
                        lt.walkSpan);
                ltCheck(lt.a.kneeSwingHi >= lt.walkKnee - 15.f,
                        "walk looking down: the swinging knee bends as much (%.0f deg, the level walk's %.0f)",
                        lt.a.kneeSwingHi,
                        lt.walkKnee);
                next(Done);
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
                reportJoints(phaseName(lt.phase), false, false, false);
                next(lt.phase == Stairs ? Ramp : Done);
            }
            break;
        }
        case Dirs:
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
            if (lt.a.n >= sampleFrames)
            {
                const DirCase& c          = dirCases[lt.dirCase];
                const bool     checkSlide = !c.crouch && c.side == 0 && !(c.along < 0 && c.run != 0);
                report(c.name, checkSlide, 5.f);
                reportJoints(c.name, c.straight, c.crouch, c.run != 0 && !c.crouch);
                const float cycCad = 2.f * gait.rate;
                if (c.crouch)
                {
                    ltCheck(cycCad <= 2.5f, "%s: natural crouched cadence (%.2f steps/s, at most 2.5)", c.name, cycCad);
                }
                else if (c.side != 0)
                {
                    ltCheck(cycCad <= 3.2f, "%s: natural strafe/diagonal cadence (%.2f steps/s, at most 3.2)", c.name, cycCad);
                }
                if (lt.shots)
                {
                    next(Shots);
                }
                else
                {
                    nextDir();
                }
            }
            break;
        }
        case Shots:
        {
            // One cycle from the left foot's landing (the phase's wrap), shotsACycle screenshots evenly through it,
            // from the side, then the next cycle from the front.
            if (lt.shotFrame < 0)
            {
                if (gait.legs > 0.f && gait.phase < gait.prevPhase)
                {
                    lt.shotFrame  = 0;
                    lt.shotCycle  = 72.f / za::max(gait.rate, 0.2f);
                    lt.shotsTaken = 0;
                }
                else
                {
                    break;
                }
            }
            if (lt.shotsTaken < shotsACycle &&
                lt.shotFrame >= static_cast<int>(static_cast<float>(lt.shotsTaken) * lt.shotCycle / shotsACycle))
            {
                Con_Printf("legshot %d %s %d %s\n",
                           lt.dirCase,
                           lt.shotView == 1 ? "side" : "front",
                           lt.shotsTaken,
                           dirCases[lt.dirCase].name);
                Cbuf_InsertText("screenshot\n");
                lt.shotsTaken++;
            }
            lt.shotFrame++;
            if (lt.shotsTaken >= shotsACycle)
            {
                if (lt.shotView == 1)
                {
                    lt.shotView   = 2;
                    lt.shotFrame  = -1;
                    lt.shotsTaken = 0;
                    Cbuf_InsertText("vr_body_legs_cam 2\n");
                }
                else
                {
                    Cbuf_InsertText("vr_body_legs_cam 0\n");
                    nextDir();
                }
            }
            break;
        }
        case Done:
            Con_Printf("legs: %d monsters kept off the field (an arena map's waves)\n", lt.cleared);
            lt.tally.verdict("legs");
            lt.phase = Off;
            break;
        default:
            break;
    }
}

void test_f()
{
    auto& gait = qvr::avatar::detail::activeMotion().gait;
    // (vrfeel) `vr_legs_test watch [strip]`: the body sampled as it walks, whatever moves it (vr_motion_play of one
    // of his takes, a player in the headset), until `vr_legs_test report`: the same lines, named watch, no checks.
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "report"))
    {
        if (lt.phase == Watch)
        {
            report("watch", false, 0.f);
            reportJoints("watch", false, false, false);
            Con_Printf("legs: watch: %d frames walking sampled\n", lt.a.n);
            lt.phase = Off;
        }
        return;
    }
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "watch"))
    {
        lt          = LegsTest{};
        lt.watch    = true;
        lt.strip    = Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(2), "strip");
        lt.phase    = Watch;
        lt.phaseAt  = vr_gametime;
        lt.slidAt   = gait.slid;
        lt.pulledAt = gait.pulled;
        return;
    }
    lt = LegsTest{};
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        lt.slopes = lt.slopes || !q_strcasecmp(Cmd_Argv(i), "slopes");
        lt.strip  = lt.strip || !q_strcasecmp(Cmd_Argv(i), "strip");
        lt.stops  = lt.stops || !q_strcasecmp(Cmd_Argv(i), "stops");
        lt.shots  = lt.shots || !q_strcasecmp(Cmd_Argv(i), "shots");
        lt.dirs   = lt.dirs || lt.shots || !q_strcasecmp(Cmd_Argv(i), "dirs");
        if (Cmd_Argv(i)[0] >= '0' && Cmd_Argv(i)[0] <= '9')
        {
            // (dirs: from this case on, and up to the next number's: a long run split in parts)
            (lt.dirFirst ? lt.dirLast : lt.dirFirst) = 1 + Q_atoi(Cmd_Argv(i));
        }
    }
    lt.dirCase = lt.dirFirst > 0 ? za::min(lt.dirFirst - 1, dirCaseCount - 1) : 0;
    q_snprintf(lt.legsCam, sizeof(lt.legsCam), "%s", vr_body_legs_cam.string);
    q_snprintf(lt.dutyWalk, sizeof(lt.dutyWalk), "%s", Cvar_VariableString("vr_body_gait_duty_walk"));
    lt.old = vr_body_gait.value == 0.f;
    q_snprintf(lt.snapTurn, sizeof(lt.snapTurn), "%s", Cvar_VariableString("vr_snap_turn"));
    Cbuf_InsertText("-forward\n-back\n-moveright\n-left\n");
    next(Still);
}

// (avatarikfix) Targeted quantitative verification for look-down stride invariance, 3P neck length invariance
// during run/bob & crouch, 3P crouched head-above-shoulders clearance, and 1P crouched look-straight-up eye clearance.
struct AvatarIkTest
{
    int            stage{0}; // 0 off, 1 tp run level, 2 tp run down, 3 tp crouch level, 4 tp crouch up, 5 fp crouch up
    int            frames{0};
    float          levelPelvisZ{0.f};
    float          levelAnkleLo{1e9f}, levelAnkleHi{-1e9f};
    float          downPelvisZ{0.f};
    float          downAnkleLo{1e9f}, downAnkleHi{-1e9f};
    float          neckLo{1e9f}, neckHi{-1e9f};
    float          crouchNeckLo{1e9f}, crouchNeckHi{-1e9f};
    float          crouchHeadClearLo{1e9f};
    float          fpEyeClearLo{1e9f};
    testkit::Tally tally{};
};
AvatarIkTest ikt; // seat-shared: test harness, one at a time

void ikTestStage(int st)
{
    ikt.stage  = st;
    ikt.frames = 0;
    if (st == 1)
    {
        Cbuf_InsertText("vr_flat_tp 1\n-flatcrouch\ncl_alwaysrun 1\nsetpos -700 0 88 0 0 0\nnoclip\n+forward\n");
    }
    else if (st == 2)
    {
        Cbuf_InsertText("vr_flat_tp 1\n-flatcrouch\ncl_alwaysrun 1\nsetpos -700 0 88 80 0 0\nnoclip\n+forward\n");
    }
    else if (st == 3)
    {
        Cbuf_InsertText("-forward\nvr_flat_tp 1\nsetpos 0 0 88 0 0 0\nnoclip\n+flatcrouch\n");
    }
    else if (st == 4)
    {
        Cbuf_InsertText("vr_flat_tp 1\nsetpos 0 0 88 -85 0 0\nnoclip\n+flatcrouch\n");
    }
    else if (st == 5)
    {
        Cbuf_InsertText("vr_flat_tp 0\nsetpos 0 0 88 -85 0 0\nnoclip\n+flatcrouch\n");
    }
    else
    {
        Cbuf_InsertText("-forward\n-flatcrouch\n");
    }
}

void ikTestFrame(const Body& b, const hands::State& s)
{
    if (ikt.stage == 0)
    {
        return;
    }
    ikt.frames++;
    const float neckLen = glm::distance(b.bones[Head].pos, b.bones[Neck].pos);
    const float clavZ   = 0.5f * (b.bones[ClavicleL].pos.z + b.bones[ClavicleR].pos.z);
    if (ikt.stage == 1)
    {
        cl.viewangles[PITCH] = 0.f;
        if (ikt.frames > 35)
        {
            ikt.levelPelvisZ += b.bones[Pelvis].pos.z - b.footFloorZ;
            const float ax   = glm::dot(b.bones[FootL].pos - b.bones[Pelvis].pos, b.fwd);
            ikt.levelAnkleLo = za::min(ikt.levelAnkleLo, ax);
            ikt.levelAnkleHi = za::max(ikt.levelAnkleHi, ax);
            ikt.neckLo       = za::min(ikt.neckLo, neckLen);
            ikt.neckHi       = za::max(ikt.neckHi, neckLen);
        }
        if (ikt.frames >= 115)
        {
            ikt.levelPelvisZ /= 80.f;
            ikTestStage(2);
        }
    }
    else if (ikt.stage == 2)
    {
        cl.viewangles[PITCH] = 80.f;
        if (ikt.frames > 35)
        {
            ikt.downPelvisZ += b.bones[Pelvis].pos.z - b.footFloorZ;
            const float ax  = glm::dot(b.bones[FootL].pos - b.bones[Pelvis].pos, b.fwd);
            ikt.downAnkleLo = za::min(ikt.downAnkleLo, ax);
            ikt.downAnkleHi = za::max(ikt.downAnkleHi, ax);
        }
        if (ikt.frames >= 115)
        {
            ikt.downPelvisZ /= 80.f;
            ikTestStage(3);
        }
    }
    else if (ikt.stage == 3)
    {
        cl.viewangles[PITCH] = 0.f;
        if (ikt.frames > 30)
        {
            ikt.crouchNeckLo      = za::min(ikt.crouchNeckLo, neckLen);
            ikt.crouchNeckHi      = za::max(ikt.crouchNeckHi, neckLen);
            ikt.crouchHeadClearLo = za::min(ikt.crouchHeadClearLo, b.bones[Head].pos.z - clavZ);
        }
        if (ikt.frames >= 55)
        {
            ikTestStage(4);
        }
    }
    else if (ikt.stage == 4)
    {
        cl.viewangles[PITCH] = -85.f;
        if (ikt.frames > 15)
        {
            ikt.crouchNeckLo      = za::min(ikt.crouchNeckLo, neckLen);
            ikt.crouchNeckHi      = za::max(ikt.crouchNeckHi, neckLen);
            ikt.crouchHeadClearLo = za::min(ikt.crouchHeadClearLo, b.bones[Head].pos.z - clavZ);
        }
        if (ikt.frames >= 40)
        {
            ikTestStage(5);
        }
    }
    else if (ikt.stage == 5)
    {
        cl.viewangles[PITCH] = -85.f;
        if (ikt.frames > 15)
        {
            const glm::vec3 eyePos = s.head + flatplay::eyeNudge(s.headAngles);
            ikt.fpEyeClearLo = za::min(ikt.fpEyeClearLo, (eyePos.z - b.bones[Neck].pos.z) / za::max(b.m2w, 1e-3f));
        }
        if (ikt.frames >= 40)
        {
            const float levelSpan = ikt.levelAnkleHi - ikt.levelAnkleLo;
            const float downSpan  = ikt.downAnkleHi - ikt.downAnkleLo;
            const float ratio     = levelSpan > 1e-3f ? downSpan / levelSpan : 0.f;
            const float pelvDiff  = za::abs(ikt.downPelvisZ - ikt.levelPelvisZ);
            const float runNeckSp = ikt.neckHi - ikt.neckLo;
            const float crNeckSp  = ikt.crouchNeckHi - ikt.crouchNeckLo;
            auto        check     = [&](bool ok, const char* fmt, ...)
            {
                char    line[256];
                va_list ap;
                va_start(ap, fmt);
                q_vsnprintf(line, sizeof(line), fmt, ap);
                va_end(ap);
                ikt.tally.check(ok, "avatarik", line);
            };
            check(pelvDiff < 1.0f,
                  "look-down pelvis height invariant (diff %.2f u, level %.2f down %.2f; < 1.0)",
                  pelvDiff,
                  ikt.levelPelvisZ,
                  ikt.downPelvisZ);
            check(ratio >= 0.85f,
                  "look-down stride invariant (ratio %.2f, down %.1f vs level %.1f u; >= 0.85)",
                  ratio,
                  downSpan,
                  levelSpan);
            check(runNeckSp < 0.25f,
                  "3P running neck length invariant (span %.3f u, %.2f..%.2f; < 0.25)",
                  runNeckSp,
                  ikt.neckLo,
                  ikt.neckHi);
            check(crNeckSp < 0.25f,
                  "3P crouched neck length invariant (span %.3f u, %.2f..%.2f; < 0.25)",
                  crNeckSp,
                  ikt.crouchNeckLo,
                  ikt.crouchNeckHi);
            check(ikt.crouchHeadClearLo > 2.0f,
                  "3P crouched head cleanly above shoulders (min %.2f u; > 2.0)",
                  ikt.crouchHeadClearLo);
            check(ikt.fpEyeClearLo >= 0.13f, "1P crouched look-up eye clear of chest (min %.3f m; >= 0.13)", ikt.fpEyeClearLo);
            ikt.tally.verdict("avatarik");
            ikTestStage(0);
        }
    }
}

void ikTest_f()
{
    ikt = AvatarIkTest{};
    ikTestStage(1);
}

// (terrainik) Automated verification on vrragtriggers: UP 30-deg slope, DOWN 30-deg slope, UP stairs (tread 24),
// DOWN stairs (tread 24), JUMP + LAND with full horizontal momentum, and STAND STILL on 30-deg slope.
// Optional `shots` argument captures side-view frames via vr_body_legs_cam for filmstrip visual verification.
struct TerrainStageAcc
{
    int       n{0};
    int       clOnGround{0};
    int       ikGrounded{0};
    int       gaitActive{0};
    int       landings{0};
    float     airMax{0.f};
    float     kneeLo{999.f};
    float     kneeHi{0.f};
    float     kneeJumpHi{0.f};
    float     hingeLo{1.f};
    float     ankleStepHi{0.f};
    float     ankleZJumpHi{0.f};
    float     floatMax{-999.f};
    float     floatSum{0.f};
    int       floatSamples{0};
    float     neckRatioHi{0.f};
    float     camZJumpHi{0.f};
    bool      havePrevCamZ{false};
    float     prevCamZ{0.f};
    bool      wasPlanted[2]{true, true};
    bool      havePrev[2]{false, false};
    float     prevKnee[2]{0.f, 0.f};
    float     prevAnkleZ[2]{0.f, 0.f};
    glm::vec3 prevRel[2]{};
};

struct TerrainIkTest
{
    int             stage{0}; // 0 off, 1 up slope, 2 down slope, 3 up stairs, 4 down stairs, 5 jump+land, 6 stand slope
    int             frames{0};
    bool            shots{false};
    int             shotCount{0};
    bool            jumpLaunched{false};
    bool            jumpLanded{false};
    int             jumpApexFalseGround{0};
    int             postLandFrames{0};
    float           airKneeHi{0.f};
    float           landKneeJumpHi{0.f};
    float           landAnkleStepHi{0.f};
    float           landHingeLo{1.f};
    TerrainStageAcc acc[7]{};
    testkit::Tally  tally{};
};
TerrainIkTest tit; // seat-shared: test harness, one at a time

[[nodiscard]] float traceTerrainZ(const glm::vec2& xy, float topZ, float botZ, float fallbackZ)
{
    const trace_t tr = worldtrace::world({xy.x, xy.y, topZ}, {xy.x, xy.y, botZ}, true);
    if (!tr.startsolid && !tr.allsolid && tr.fraction < 1.f)
    {
        return tr.endpos[2];
    }
    return fallbackZ;
}

void terrainIkStage(int st)
{
    tit.stage       = st;
    tit.frames      = 0;
    const char* cam = tit.shots ? (st == 2 || st == 4 ? "vr_body_legs_cam 3" : "vr_body_legs_cam 1") : "vr_flat_tp 1";
    if (st == 1)
    {
        // UP 30-deg slope: X=1044, Y=120..440, Z=0..185 (facing north, yaw 90)
        Cbuf_InsertText(
            va("-forward\n-back\n-jump\n-flatcrouch\n%s\ncl_alwaysrun 1\nsetpos 1044 60 28 0 90 0\nnoclip\n+forward\n",
               cam));
    }
    else if (st == 2)
    {
        // DOWN 30-deg slope: from top platform Y=490 south to Y=120 (facing south, yaw -90)
        Cbuf_InsertText(
            va("-forward\n-back\n-jump\n-flatcrouch\n%s\ncl_alwaysrun 1\nsetpos 1044 490 212 0 -90 0\nnoclip\n+forward\n",
               cam));
    }
    else if (st == 3)
    {
        // UP wide stairs (tread 24): Y=784, X=-1008..-1152, Z=0..112 (facing west, yaw 180)
        Cbuf_InsertText(
            va("-forward\n-back\n-jump\n-flatcrouch\n%s\ncl_alwaysrun 1\nsetpos -940 784 28 0 180 0\nnoclip\n+forward\n",
               cam));
    }
    else if (st == 4)
    {
        // DOWN wide stairs (tread 24): from top platform X=-1220 east to X=-1008 (facing east, yaw 0)
        Cbuf_InsertText(
            va("-forward\n-back\n-jump\n-flatcrouch\n%s\ncl_alwaysrun 1\nsetpos -1220 784 140 0 0 0\nnoclip\n+forward\n",
               cam));
    }
    else if (st == 5)
    {
        // JUMP + LAND with full horizontal momentum on flat arena
        tit.jumpLaunched    = false;
        tit.jumpLanded      = false;
        tit.postLandFrames  = 0;
        tit.airKneeHi       = 0.f;
        tit.landKneeJumpHi  = 0.f;
        tit.landAnkleStepHi = 0.f;
        tit.landHingeLo     = 1.f;
        Cbuf_InsertText(
            va("-forward\n-back\n-jump\n-flatcrouch\n%s\ncl_alwaysrun 1\nsetpos -260 -420 28 0 0 0\nnoclip\n+forward\n",
               cam));
    }
    else if (st == 6)
    {
        // STAND STILL on 30-deg slope
        Cbuf_InsertText(
            va("-forward\n-back\n-jump\n-flatcrouch\n%s\ncl_alwaysrun 0\nsetpos 1044 280 120 0 90 0\nnoclip\n", cam));
    }
    else
    {
        Cbuf_InsertText("-forward\n-back\n-jump\n-flatcrouch\nvr_body_legs_cam 0\n");
    }
}

void terrainIkSample(const Body& b, TerrainStageAcc& a, bool recordFloat)
{
    auto& gait = qvr::avatar::detail::activeMotion().gait;
    a.n++;
    if (cl.onground)
    {
        a.clOnGround++;
    }
    if (gait.air < 0.05f)
    {
        a.ikGrounded++;
    }
    if (gait.legs > 0.f)
    {
        a.gaitActive++;
    }
    a.airMax                = za::max(a.airMax, gait.air);
    const float restNeckLen = boneLength(Neck, Head) * b.m2w;
    if (restNeckLen > 1e-3f)
    {
        const float neckLen = glm::distance(b.bones[Head].pos, b.bones[Neck].pos);
        a.neckRatioHi       = za::max(a.neckRatioHi, neckLen / restNeckLen);
    }
    if (a.havePrevCamZ)
    {
        a.camZJumpHi = za::max(a.camZJumpHi, za::abs(r_refdef.vieworg[2] - a.prevCamZ));
    }
    a.prevCamZ     = r_refdef.vieworg[2];
    a.havePrevCamZ = true;

    const float     ankleH = bind().pos[FootL].z * b.m2w;
    const glm::vec3 pelv   = b.bones[Pelvis].pos;
    const glm::vec3 legFwd = b.fwd;
    for (int side = 0; side < 2; side++)
    {
        const int       thigh = side == 0 ? ThighL : ThighR;
        const glm::vec3 hip   = b.bones[thigh].pos;
        const glm::vec3 knee  = b.bones[thigh + 1].pos;
        const glm::vec3 ankle = b.bones[thigh + 2].pos;
        const glm::vec3 u     = safeNormalize(knee - hip, -UP);
        const glm::vec3 v     = safeNormalize(ankle - knee, -UP);
        const float     bend  = glm::degrees(za::acos(za::clamp(glm::dot(u, v), -1.f, 1.f)));
        a.kneeLo              = za::min(a.kneeLo, bend);
        a.kneeHi              = za::max(a.kneeHi, bend);
        if (bend > 5.f)
        {
            const glm::vec3 axis = safeNormalize(ankle - hip, -UP);
            const glm::vec3 off  = safeNormalize((knee - hip) - axis * glm::dot(knee - hip, axis), legFwd);
            a.hingeLo            = za::min(a.hingeLo, glm::dot(off, legFwd));
        }
        const glm::vec3 rel = (ankle - pelv) / za::max(b.m2w, 1e-3f);
        if (a.havePrev[side])
        {
            a.kneeJumpHi   = za::max(a.kneeJumpHi, za::abs(bend - a.prevKnee[side]));
            a.ankleStepHi  = za::max(a.ankleStepHi, glm::distance(rel, a.prevRel[side]));
            a.ankleZJumpHi = za::max(a.ankleZJumpHi, za::abs(ankle.z - a.prevAnkleZ[side]) / za::max(b.m2w, 1e-3f));
        }
        a.prevKnee[side]   = bend;
        a.prevRel[side]    = rel;
        a.prevAnkleZ[side] = ankle.z;
        a.havePrev[side]   = true;

        const bool planted = gait.legs > 0.f ? gait.feet[side].planted : true;
        if (planted && !a.wasPlanted[side])
        {
            a.landings++;
        }
        a.wasPlanted[side] = planted;

        if (recordFloat && planted)
        {
            const float gz  = traceTerrainZ({ankle.x, ankle.y}, hip.z, ankle.z - 48.f, ankle.z - ankleH);
            const float flt = (ankle.z - ankleH) - (gz + gait.vrFloorOff);
            a.floatMax      = za::max(a.floatMax, flt);
            a.floatSum += za::abs(flt);
            a.floatSamples++;
        }
    }
}

void terrainIkTestFrame(const Body& b, const hands::State& s)
{
    auto& gait = qvr::avatar::detail::activeMotion().gait;
    if (tit.stage == 0)
    {
        return;
    }
    tit.frames++;
    const glm::vec3 pos = s.playerOrigin;

    if (tit.stage == 1)
    {
        // UP 30-deg slope (Y in [165, 415])
        if (pos.y >= 165.f && pos.y <= 415.f)
        {
            terrainIkSample(b, tit.acc[1], true);
            if (tit.shots && (tit.acc[1].n == 6 || tit.acc[1].n == 16 || tit.acc[1].n == 26 || tit.acc[1].n == 36))
            {
                Con_Printf("terrainshot up_slope %d\n", ++tit.shotCount);
                Cbuf_InsertText("screenshot\n");
            }
        }
        if (pos.y > 425.f || tit.frames > 240)
        {
            terrainIkStage(2);
        }
    }
    else if (tit.stage == 2)
    {
        // DOWN 30-deg slope (Y in [165, 415])
        if (pos.y >= 165.f && pos.y <= 415.f)
        {
            terrainIkSample(b, tit.acc[2], true);
            if (tit.shots && (tit.acc[2].n == 6 || tit.acc[2].n == 16 || tit.acc[2].n == 26 || tit.acc[2].n == 36))
            {
                Con_Printf("terrainshot down_slope %d\n", ++tit.shotCount);
                Cbuf_InsertText("screenshot\n");
            }
        }
        if (pos.y < 140.f || tit.frames > 240)
        {
            terrainIkStage(3);
        }
    }
    else if (tit.stage == 3)
    {
        // UP stairs tread 24 (X in [-1145, -1010])
        if (pos.x <= -1010.f && pos.x >= -1145.f)
        {
            terrainIkSample(b, tit.acc[3], true);
            if (tit.shots && (tit.acc[3].n == 4 || tit.acc[3].n == 12 || tit.acc[3].n == 20 || tit.acc[3].n == 28))
            {
                Con_Printf("terrainshot up_stairs %d\n", ++tit.shotCount);
                Cbuf_InsertText("screenshot\n");
            }
        }
        if (pos.x < -1160.f || tit.frames > 240)
        {
            terrainIkStage(4);
        }
    }
    else if (tit.stage == 4)
    {
        // DOWN stairs tread 24 (X in [-1145, -1010])
        if (pos.x <= -1010.f && pos.x >= -1145.f)
        {
            terrainIkSample(b, tit.acc[4], true);
            if (tit.shots && (tit.acc[4].n == 4 || tit.acc[4].n == 12 || tit.acc[4].n == 20 || tit.acc[4].n == 28))
            {
                Con_Printf("terrainshot down_stairs %d\n", ++tit.shotCount);
                Cbuf_InsertText("screenshot\n");
            }
        }
        if (pos.x > -995.f || tit.frames > 240)
        {
            terrainIkStage(5);
        }
    }
    else if (tit.stage == 5)
    {
        // JUMP + LAND with full horizontal momentum
        if (tit.frames == 28)
        {
            Cbuf_InsertText("+jump\n");
        }
        if (tit.frames == 34)
        {
            Cbuf_InsertText("-jump\n");
        }
        if (tit.frames > 28 && !cl.onground && !tit.jumpLaunched)
        {
            tit.jumpLaunched = true;
        }
        if (tit.jumpLaunched && !tit.jumpLanded)
        {
            terrainIkSample(b, tit.acc[5], false);
            tit.airKneeHi = za::max(tit.airKneeHi, tit.acc[5].kneeHi);
            if (!cl.onground && tit.acc[5].n >= 4 && pos.z > 40.f && gait.ikGrounded)
            {
                tit.jumpApexFalseGround++;
            }
            if (tit.shots && (tit.acc[5].n == 8 || tit.acc[5].n == 22))
            {
                Con_Printf("terrainshot jump_air %d\n", ++tit.shotCount);
                Cbuf_InsertText("screenshot\n");
            }
            if (cl.onground && tit.acc[5].n > 10)
            {
                tit.jumpLanded = true;
            }
        }
        else if (tit.jumpLanded)
        {
            tit.postLandFrames++;
            TerrainStageAcc& a        = tit.acc[5];
            const float      prevJump = a.kneeJumpHi;
            const float      prevStep = a.ankleStepHi;
            a.kneeJumpHi              = 0.f;
            a.ankleStepHi             = 0.f;
            terrainIkSample(b, a, true);
            tit.landKneeJumpHi  = za::max(tit.landKneeJumpHi, a.kneeJumpHi);
            tit.landAnkleStepHi = za::max(tit.landAnkleStepHi, a.ankleStepHi);
            tit.landHingeLo     = za::min(tit.landHingeLo, a.hingeLo);
            a.kneeJumpHi        = za::max(prevJump, a.kneeJumpHi);
            a.ankleStepHi       = za::max(prevStep, a.ankleStepHi);
            if (tit.shots && (tit.postLandFrames == 2 || tit.postLandFrames == 12))
            {
                Con_Printf("terrainshot jump_land %d\n", ++tit.shotCount);
                Cbuf_InsertText("screenshot\n");
            }
        }
        if (tit.postLandFrames >= 40 || tit.frames > 220)
        {
            terrainIkStage(6);
        }
    }
    else if (tit.stage == 6)
    {
        // STAND STILL on 30-deg slope
        if (tit.frames > 30)
        {
            terrainIkSample(b, tit.acc[6], true);
        }
        if (tit.frames >= 55)
        {
            const char* names[7] = {"", "up_slope", "down_slope", "up_stairs", "down_stairs", "jump_land", "stand_slope"};
            for (int i = 1; i <= 6; i++)
            {
                const TerrainStageAcc& a       = tit.acc[i];
                const float            clPct   = a.n ? 100.f * a.clOnGround / a.n : 0.f;
                const float            ikPct   = a.n ? 100.f * a.ikGrounded / a.n : 0.f;
                const float            gaitPct = a.n ? 100.f * a.gaitActive / a.n : 0.f;
                const float            fltMean = a.floatSamples ? a.floatSum / a.floatSamples : 0.f;
                Con_Printf(
                    "terrainik %s: n=%d clGnd=%.0f%% ikGnd=%.0f%% gait=%.0f%% airMax=%.2f land=%d "
                    "knee=%.1f..%.1f kJump=%.1f hinge=%.2f fltMax=%.2f fltMean=%.2f aStep=%.3f camZJump=%.2f\n",
                    names[i],
                    a.n,
                    clPct,
                    ikPct,
                    gaitPct,
                    a.airMax,
                    a.landings,
                    a.kneeLo,
                    a.kneeHi,
                    a.kneeJumpHi,
                    a.hingeLo,
                    a.floatSamples ? a.floatMax : 0.f,
                    fltMean,
                    a.ankleStepHi,
                    a.camZJumpHi);
            }
            Con_Printf("terrainik jump_detail: airKneeHi=%.1f landKneeJump=%.1f landAnkleStep=%.3f landHinge=%.2f\n",
                       tit.airKneeHi,
                       tit.landKneeJumpHi,
                       tit.landAnkleStepHi,
                       tit.landHingeLo);

            auto check = [&](bool ok, const char* fmt, ...)
            {
                char    line[256];
                va_list ap;
                va_start(ap, fmt);
                q_vsnprintf(line, sizeof(line), fmt, ap);
                va_end(ap);
                tit.tally.check(ok, "terrainik", line);
            };
            // (vrbody) A flat-screen body rides down onto a slope with its view (the gait's terrainDrop) and plants its
            // feet. A headset's trunk stays fitted to the head (groundDrop), so over a 30-degree slope its feet hang by
            // what the box's middle stands over the slope: the box's corner holds it up, 16 tan 30 = 9.2 units at most.
            const float slopeFloat = localFlat() ? 3.0f : 10.5f;
            // UP 30-deg slope
            {
                const TerrainStageAcc& a = tit.acc[1];
                check(a.n >= 20, "up_slope sampled (%d frames; >= 20)", a.n);
                check(a.airMax < 0.05f, "up_slope ikGrounded no air flicker (airMax %.2f; < 0.05)", a.airMax);
                check(a.n > 0 && a.gaitActive == a.n, "up_slope legs actively cycling (%d/%d)", a.gaitActive, a.n);
                check(a.kneeHi >= 30.f && a.hingeLo >= 0.f,
                      "up_slope natural bent knees (kneeHi %.1f >= 30, hinge %.2f >= 0)",
                      a.kneeHi,
                      a.hingeLo);
                const float fltMean = a.floatSamples ? a.floatSum / a.floatSamples : 99.f;
                check(fltMean <= slopeFloat, "up_slope planted feet on slope (mean |float| %.2f u; <= %.1f)", fltMean, slopeFloat);
            }
            // DOWN 30-deg slope
            {
                const TerrainStageAcc& a = tit.acc[2];
                check(a.n >= 20, "down_slope sampled (%d frames; >= 20)", a.n);
                check(a.airMax < 0.05f, "down_slope ikGrounded no air flicker (airMax %.2f; < 0.05)", a.airMax);
                check(a.n > 0 && a.gaitActive == a.n, "down_slope legs actively cycling (%d/%d)", a.gaitActive, a.n);
                check(a.kneeJumpHi < 22.f && a.hingeLo >= 0.f,
                      "down_slope smooth knees no jitter (kJump %.1f < 22, hinge %.2f >= 0)",
                      a.kneeJumpHi,
                      a.hingeLo);
                const float fltMean = a.floatSamples ? a.floatSum / a.floatSamples : 99.f;
                check(fltMean <= slopeFloat,
                      "down_slope planted feet on slope (mean |float| %.2f u; <= %.1f)",
                      fltMean,
                      slopeFloat);
            }
            // UP stairs
            {
                const TerrainStageAcc& a = tit.acc[3];
                check(a.n >= 15, "up_stairs sampled (%d frames; >= 15)", a.n);
                check(a.airMax < 0.05f, "up_stairs no air flicker (airMax %.2f; < 0.05)", a.airMax);
                check(a.kneeHi >= 35.f && a.kneeJumpHi < 24.f && a.hingeLo >= 0.f,
                      "up_stairs smooth bent knees (kneeHi %.1f >= 35, kJump %.1f < 24, hinge %.2f >= 0)",
                      a.kneeHi,
                      a.kneeJumpHi,
                      a.hingeLo);
                check(a.camZJumpHi <= 6.0f, "up_stairs smooth camera Z (camZJump %.2f u; <= 6.0)", a.camZJumpHi);
            }
            // DOWN stairs
            {
                const TerrainStageAcc& a = tit.acc[4];
                check(a.n >= 15, "down_stairs sampled (%d frames; >= 15)", a.n);
                check(a.airMax < 0.05f, "down_stairs no air flicker (airMax %.2f; < 0.05)", a.airMax);
                check(a.kneeHi >= 25.f && a.kneeJumpHi < 24.f && a.hingeLo >= 0.f,
                      "down_stairs smooth knees (kneeHi %.1f >= 25, kJump %.1f < 24, hinge %.2f >= 0)",
                      a.kneeHi,
                      a.kneeJumpHi,
                      a.hingeLo);
                check(a.camZJumpHi <= 6.0f, "down_stairs smooth camera Z (camZJump %.2f u; <= 6.0)", a.camZJumpHi);
            }
            // JUMP + LAND with momentum
            {
                check(tit.jumpLaunched && tit.jumpLanded,
                      "jump_land completed jump & landing (launched=%d landed=%d)",
                      tit.jumpLaunched ? 1 : 0,
                      tit.jumpLanded ? 1 : 0);
                check(tit.landKneeJumpHi < 22.f && tit.landHingeLo >= 0.f,
                      "jump_land no erratic knee kick (landKneeJump %.1f < 22, hinge %.2f >= 0)",
                      tit.landKneeJumpHi,
                      tit.landHingeLo);
                check(tit.landAnkleStepHi < 0.16f,
                      "jump_land smooth ankle handoff (landAnkleStep %.3f m; < 0.16)",
                      tit.landAnkleStepHi);
                check(tit.jumpApexFalseGround == 0,
                      "jump_land stays airborne through apex (%d false grounded frames; == 0)",
                      tit.jumpApexFalseGround);
            }
            // STAND STILL on 30-deg slope
            {
                const TerrainStageAcc& a       = tit.acc[6];
                const float            fltMean = a.floatSamples ? a.floatSum / a.floatSamples : 99.f;
                check(fltMean <= 2.5f && a.floatMax <= 3.5f,
                      "stand_slope feet grounded on slope (mean %.2f <= 2.5, max %.2f <= 3.5)",
                      fltMean,
                      a.floatMax);
            }
            // Anatomical neck length across ALL stages (no giraffe neck on slopes, stairs, or jump apex)
            {
                float maxNeck = 0.f;
                for (int i = 1; i <= 6; i++)
                {
                    maxNeck = za::max(maxNeck, tit.acc[i].neckRatioHi);
                }
                check(maxNeck <= 1.35f, "all stages anatomical neck length (max ratio %.2fx; <= 1.35x)", maxNeck);
            }
            tit.tally.verdict("terrainik");
            terrainIkStage(0);
        }
    }
}

void terrainIkTest_f()
{
    tit = TerrainIkTest{};
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        if (!q_strcasecmp(Cmd_Argv(i), "shots"))
        {
            tit.shots = true;
        }
    }
    terrainIkStage(1);
}

} // namespace

glm::vec2 lookAboutNeck(const float pitch)
{
    const float c = za::cos(glm::radians(pitch)), s = za::sin(glm::radians(pitch));
    const float fwd = vr_body_eye_forward.value, up = vr_body_eye_up.value, k = units::bodyScale();
    return {(up * (c - 1.f) - fwd * s) * k, (up * s - fwd * (1.f - c)) * k};
}

void legsTestFrame(const Body& b, const hands::State& s)
{
    if (!posingOther())
    {
        frame(b);
        ikTestFrame(b, s);
        terrainIkTestFrame(b, s);
        legsCam.pelvis     = b.bones[Pelvis].pos;
        legsCam.fwd        = b.fwd;
        legsCam.floor      = b.footFloorZ;
        legsCam.headHeight = s.headHeight;
        legsCam.valid      = true;
    }
}

void initLegsTest()
{
    Cmd_AddCommand("vr_legs_test", test_f);
    Cmd_AddCommand("vr_avatarik_test", ikTest_f);
    Cmd_AddCommand("vr_terrainik_test", terrainIkTest_f);
}

} // namespace qvr::avatar::detail

// V_CalcRefdef, last (vr_api_runtime.h): vr_body_legs_cam (legs3; Debug > Body; `vr_legs_test shots`), flat-screen: a
// camera following the body at its hips' height, 80 units out to its right (1), in front (2), to its left (3) or behind
// (4), looking at its legs; the body posed from his own eye (flycam::borrowView), as the fly camera's view.
extern "C" void VR_LegsCamView(float* vieworg, float* viewangles)
{
    using namespace qvr;
    const int mode = static_cast<int>(vr_body_legs_cam.value);
    if (mode < 1 || mode > 4 || !flatplay::active() || cls.state != ca_connected || cl.viewentity <= 0)
    {
        return;
    }
    const avatar::detail::LegsCam& lc = avatar::detail::legsCam;
    if (!lc.valid)
    {
        return;
    }
    constexpr float dist = 60.f;
    const glm::vec3 fwd  = glm::normalize(glm::vec3{lc.fwd.x, lc.fwd.y, 0.f} + glm::vec3{1e-4f, 0.f, 0.f});
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    const glm::vec3 out = mode == 1 ? -left : mode == 2 ? fwd : mode == 3 ? left : -fwd;
    // (the legs and the hips: a little below the pelvis, as posed the frame before)
    const glm::vec3 focus{lc.pelvis.x, lc.pelvis.y, glm::mix(lc.floor, lc.pelvis.z, 0.75f)};
    const glm::vec3 at   = focus + out * dist + glm::vec3{0.f, 0.f, 6.f};
    const glm::vec3 look = focus - at;
    for (int i = 0; i < 3; i++)
    {
        vieworg[i] = at[i];
    }
    viewangles[PITCH] = glm::degrees(za::atan2(-look.z, glm::length(glm::vec2{look.x, look.y})));
    viewangles[YAW]   = glm::degrees(za::atan2(look.y, look.x));
    viewangles[ROLL]  = 0.f;
    flycam::borrowView();
}
