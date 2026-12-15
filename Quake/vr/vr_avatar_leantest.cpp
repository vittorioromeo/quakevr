// vr_avatar_leantest.cpp -- vr_bodylean_test (bodylean; vr_avatar_motion.cpp): the local body's lean and stride while it
// stands, turns on the spot, starts running, runs, stops, strafes and runs a circle, measured on the posed body (from
// pose(), a phase at a time, each phase as many frames as the movement needs to reach its state). With vr_body_motion
// on: no lean standing or turning on the spot; forward starting and running, back braking, to the right strafing right,
// to the left (the centre) on a left circle; steady while steady (no jitter); none once settled. `vr_bodylean_test off`
// (vr_body_motion 0): no lean at all. Every phase prints its numbers and a `view` line (the camera's origin and angles
// summed over the phase): the same with the motion on and off (the view never moves with the body). Running, flat-screen
// too (flatbob): the knees bent, the standing foot on the floor, the hips over it with the stride. Verdict bodylean.
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "render.h"
#include "host.h"
#include "vr_testkit.hpp"
#include "vr_flatplay.hpp"
#include "vr_api_host.h"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_holster.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_body.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include <cstdarg>

namespace qvr::avatar::detail
{

namespace
{

enum Phase
{
    Idle,
    Settle,
    Still,
    Turn,
    Start,
    Run,
    Stop,
    Strafe,
    StrafeStop,
    Circle,
    CircleStop,
    Done
};
constexpr const char* phaseNames[] =
    {"idle", "settle", "still", "turn", "start", "run", "stop", "strafe", "strafestop", "circle", "circlestop", "done"};
// Frames each phase runs (1/72 s each in the tests' fixed frames: the movement's own time to its state) and from which
// frame on it is sampled for its steady numbers.
constexpr int phaseFrames[] = {0, 40, 40, 60, 30, 90, 90, 60, 60, 160, 120, 0};
constexpr int steadyFrom[]  = {0, 0, 0, 0, 0, 30, 0, 30, 0, 70, 0, 0};

struct Stats
{
    int    n{0}, steadyN{0};
    float  fwdMax{-1e9f}, fwdMin{1e9f}, sideMax{-1e9f}, sideMin{1e9f}, absMax{0.f};
    double fwdSum{0.0}, fwdSq{0.0}, sideSum{0.0}, sideSq{0.0}, kneeSum{0.0};
    float  kneeMin{1e9f}, hipLo{1e9f}, hipHi{-1e9f}, pelvisLo{1e9f}, pelvisHi{-1e9f};
    float  floorLo{1e9f}, floorHi{-1e9f}, footLo{1e9f},
        footHi{-1e9f}; // (flatbob) the pelvis, the lower ankle over the floor
    // (legs2) the planted foot's ankle over the floor, the foot flat (its stance between heel strike and heel lift)
    float plantLo{1e9f}, plantHi{-1e9f};
    int   plantN{0};
    float rollLo{0.f}, rollHi{0.f}; // (legs2) the feet's roll heel to toe (degrees, toes up), turning on the spot's steps
    int    steps{0};                // ... and the feet's touchdowns
    float  last{0.f};
    double view[6]{};
    // (vrbody) A hip holster's spot: as the gear is drawn with no hand near, off the same spot on the drawn hips
    // (units, most); with a hand at its rest place (where it is with the body standing still under the head), how far
    // the spot is from that hand: frames, those within the holster's handle zone, the sum, the most; and the mock's
    // hands' nearest to it.
    float  gearGap{0.f};
    int    grabN{0}, grabOk{0};
    double grabSum{0.0};
    float  grabMost{0.f}, handNear{1e9f};
    float steadyOff{0.f}, ownGap{0.f}; // the steady spot off the body's; the spot with the mock's own hands off the hips
};

struct LeanTest
{
    Phase          phase{Idle};
    int            frame{0};
    int            hostFrame{-1};
    unsigned       stepsSeen{0u}; // (legs2) footSteps' total last frame
    bool           off{false};
    float          gearGap{0.f};        // (vrbody) the whole test's widest Stats::gearGap
    int            grabN{0}, grabOk{0}; // ... and its grabs at the rest place (the moving phases)
    double         grabSum{0.0};
    float          grabMost{0.f}, handNear{1e9f}, steadyOff{0.f}, ownGap{0.f};
    bool           shots{false};   // a screenshot running, strafing and on the circle
    char           snapTurn[32]{}; // vr_snap_turn as it was (a headset's turns: turnOn)
    char           turnCmd[96]{};  // turnOff's commands
    Stats          st;
    testkit::Tally tally;
};
LeanTest lt; // seat-shared: a test's own (one at a time, the local body)

void ltCheck(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("bodylean: PASS %s\n", line);
    }
    lt.tally.check(ok, "bodylean", line);
}

[[nodiscard]] float kneeFlex(const Body& b, int thigh)
{
    const glm::vec3 up = b.bones[thigh + 1].pos - b.bones[thigh].pos, low = b.bones[thigh + 2].pos - b.bones[thigh + 1].pos;
    const float la = glm::length(up), lb = glm::length(low);
    return la > 1e-5f && lb > 1e-5f ? glm::degrees(za::acos(za::clamp(glm::dot(up, low) / (la * lb), -1.f, 1.f))) : 0.f;
}

[[nodiscard]] float stdOf(double sum, double sq, int n)
{
    if (n < 2)
    {
        return 0.f;
    }
    const double m = sum / n;
    return static_cast<float>(za::sqrt(za::max(0.0, sq / n - m * m)));
}

// vrarena's open floor (Misc/quakevr/maps/vrarena_gen.py: the ring between the dais and the walls): each moving phase
// starts at its own place there, setpos's angles its facing (setpos turns noclip on: `noclip` turns it off again). The
// run east along the south wall (y -700), the strafe right facing west from (-150, -700) north past the south cover,
// the left circle (a full-speed turn's radius, ~130) round (-250, -630), clear of the wall, the covers and the dais.
constexpr const char* startAt  = "-550 -700 24 0 0 0";
constexpr const char* strafeAt = "-150 -700 24 0 180 0";
constexpr const char* circleAt = "-250 -761 24 0 0 0";

// Turning left at the full turn rate: flat-screen, the keyboard's (+left); a headset's, the mock's right stick to the
// left with smooth turning (vr_snap_turn 0, put back after).
[[nodiscard]] const char* turnOn()
{
    return flatplay::active() ? "+left\n" : "vr_snap_turn 0\nvr_mock_stick main -1 0\n";
}

[[nodiscard]] const char* turnOff()
{
    q_snprintf(lt.turnCmd, sizeof(lt.turnCmd), "vr_mock_stick main 0 0\nvr_snap_turn \"%s\"\n", lt.snapTurn);
    return flatplay::active() ? "-left\n" : lt.turnCmd;
}

void begin(Phase p)
{
    lt.phase = p;
    lt.frame = 0;
    lt.st    = Stats{};
    switch (p)
    {
        case Turn:
            Cbuf_InsertText(turnOn());
            break;
        case Start:
            Cbuf_InsertText(va("%scl_alwaysrun 1\nsetpos %s\nnoclip\n+forward\n", turnOff(), startAt));
            break;
        case Stop:
            Cbuf_InsertText("-forward\n");
            break;
        case Strafe:
            Cbuf_InsertText(va("setpos %s\nnoclip\n+moveright\n", strafeAt));
            break;
        case StrafeStop:
            Cbuf_InsertText("-moveright\n");
            break;
        case Circle:
            Cbuf_InsertText(va("setpos %s\nnoclip\n+forward\n%s", circleAt, turnOn()));
            break;
        case CircleStop:
            Cbuf_InsertText(va("-forward\n%s", turnOff()));
            break;
        default:
            break;
    }
}

// The phase's numbers and checks, as it ends.
void finish()
{
    const Stats& s     = lt.st;
    const char*  name  = phaseNames[lt.phase];
    const int    m     = za::max(1, s.steadyN);
    const float  fwd   = static_cast<float>(s.fwdSum / m);
    const float  side  = static_cast<float>(s.sideSum / m);
    const float  fwdSd = stdOf(s.fwdSum, s.fwdSq, s.steadyN);
    const float  sdSd  = stdOf(s.sideSum, s.sideSq, s.steadyN);
    Con_Printf(
        "bodylean: %s lean along %.2f (%.2f..%.2f, sd %.2f) side %.2f (%.2f..%.2f, sd %.2f) deg, last %.2f; knee mean "
        "%.1f min %.1f deg; hips side %.2f..%.2f, pelvis-head z %.2f..%.2f, pelvis-floor %.2f..%.2f, lower ankle-floor "
        "%.2f..%.2f units\n",
        name,
        fwd,
        s.fwdMin,
        s.fwdMax,
        fwdSd,
        side,
        s.sideMin,
        s.sideMax,
        sdSd,
        s.last,
        s.n ? s.kneeSum / (2.0 * s.n) : 0.0,
        s.kneeMin,
        s.hipLo,
        s.hipHi,
        s.pelvisLo,
        s.pelvisHi,
        s.floorLo,
        s.floorHi,
        s.footLo,
        s.footHi);
    Con_Printf("bodylean: view %s %.3f %.3f %.3f %.3f %.3f %.3f\n",
               name,
               s.view[0],
               s.view[1],
               s.view[2],
               s.view[3],
               s.view[4],
               s.view[5]);
    if (lt.off)
    {
        ltCheck(s.absMax < 1e-4f, "%s: no lean with vr_body_motion 0 (most %.4f deg)", name, s.absMax);
        return;
    }
    // (vrbody) A headset's body takes its share of the motion (Body Lean and Sway in VR): the leans it must reach, by it.
    const float hm = headsetMotion(localFlat());
    lt.gearGap     = za::max(lt.gearGap, s.gearGap);
    if (!localFlat() && s.grabN > 0 && lt.phase == Still)
    {
        Con_Printf(
            "bodylean: still: the steady spot %.2f units off the body's, the gear with the mock's own hands "
            "%.2f off the drawn hips\n",
            s.steadyOff,
            s.ownGap);
    }
    if (!localFlat() && s.grabN > 0 && lt.phase >= Start)
    {
        lt.steadyOff = za::max(lt.steadyOff, s.steadyOff);
        lt.ownGap    = za::max(lt.ownGap, s.ownGap);
        Con_Printf(
            "bodylean: grab %s: a hand at the hip holster's rest place has it in %d of %d frames (%.0f%%), the "
            "spot %.2f units from it on average, %.2f at most\n",
            name,
            s.grabOk,
            s.grabN,
            100.0 * s.grabOk / s.grabN,
            s.grabSum / s.grabN,
            s.grabMost);
        lt.grabN += s.grabN;
        lt.grabOk += s.grabOk;
        lt.grabSum += s.grabSum;
        lt.grabMost = za::max(lt.grabMost, s.grabMost);
    }
    lt.handNear = za::min(lt.handNear, s.handNear);
    switch (lt.phase)
    {
        case Still:
            ltCheck(s.absMax < 0.05f, "still: no lean standing (most %.3f deg)", s.absMax);
            break;
        case Turn:
            ltCheck(s.absMax < 0.3f, "turn: no lean turning on the spot (most %.3f deg)", s.absMax);
            // (legs2: the standing steps turning on the spot roll as the walk's do: heel up leaving, toes up landing)
            ltCheck(!vr_body_gait.value || (s.steps > 0 && s.rollLo < -3.f && s.rollHi > 3.f),
                    "turn: the feet step, rolling heel to toe (%d steps, the roll %.1f..%.1f deg; beyond -3 and 3)",
                    s.steps,
                    s.rollLo,
                    s.rollHi);
            break;
        case Start:
            ltCheck(s.fwdMax > 4.f * hm, "start: leans forward starting to run (most %.2f deg > %.2f)", s.fwdMax, 4.f * hm);
            break;
        case Run:
            ltCheck(fwd > 3.f * hm && fwd < 16.f * hm,
                    "run: leans forward running (%.2f deg, %.2f..%.2f)",
                    fwd,
                    3.f * hm,
                    16.f * hm);
            ltCheck(za::abs(side) < 1.f, "run: not to a side running straight (%.2f deg)", side);
            ltCheck(fwdSd < 0.5f && sdSd < 0.5f, "run: steady (sd %.2f, %.2f deg < 0.5)", fwdSd, sdSd);
            // (a flat-screen body too since flatbob: posed off the eye without Quake's view bob, vr_flat_body_quake_bob 0)
            ltCheck(s.kneeMin > 5.f, "run: the knees never lock straight (least %.1f deg > 5)", s.kneeMin);
            // (flatbob: the flat body's hips rode the view's 6.4-unit bob, 7.1 units up and down, the foot 3.9 off the
            // floor) (legs2: the planted foot, walkState's, flat: a run's flight has both feet up, its toe-off the heel
            // lifted, and the lower ankle then is a foot in the air or rolling -- 2.4..10 units -- not one standing)
            ltCheck(s.plantN > 0 && s.plantHi - s.plantLo < 0.5f,
                    "run: the standing foot stays on the floor (the planted foot's ankle, flat, %.2f..%.2f over it, "
                    "< 0.5 apart; %d frames)",
                    s.plantLo,
                    s.plantHi,
                    s.plantN);
            ltCheck(s.floorHi - s.floorLo < 2.5f,
                    "run: the hips go up and down with the stride alone (over the floor %.2f..%.2f, < 2.5 apart)",
                    s.floorLo,
                    s.floorHi);
            break;
        case Stop:
            ltCheck(s.fwdMin < -1.f * hm, "stop: leans back braking (most %.2f deg back > %.2f)", -s.fwdMin, hm);
            ltCheck(za::abs(s.last) < 0.5f, "stop: settles (%.2f deg at the end)", s.last);
            break;
        case Strafe:
            ltCheck(fwd > 3.f * hm, "strafe: leans the way it strafes, to the right (%.2f deg > %.2f)", fwd, 3.f * hm);
            break;
        case Circle:
            ltCheck(side > 5.f * hm, "circle: leans to the left, into the curve (%.2f deg > %.2f)", side, 5.f * hm);
            ltCheck(sdSd < 0.6f, "circle: steady (sd %.2f deg < 0.6)", sdSd);
            break;
        case CircleStop:
            ltCheck(za::abs(s.last) < 0.3f, "settled: no lean after stopping (%.3f deg)", s.last);
            if (!localFlat())
            {
                // (vrbody) The gear as drawn with no hand near, against the drawn hips over the whole test: on them
                // (the gear's solve is a frame ahead of the drawn body's: under 1 unit), whatever the sliders.
                const float follow  = holsterFollow();
                const float gapMost = 1.f;
                const float zone    = vr_holster_zone_handle_radius.value;
                Con_Printf(
                    "bodylean: grab moving: a hand at the hip holster's rest place has it in %d of %d frames "
                    "(%.1f%%; the handle zone %.1f units), the spot %.2f units from it on average, %.2f at "
                    "most; the mock's own hands no nearer than %.1f units, with them the gear %.2f units off the "
                    "drawn hips at most (the steady spot %.2f)\n",
                    lt.grabOk,
                    lt.grabN,
                    100.0 * lt.grabOk / za::max(1, lt.grabN),
                    zone,
                    lt.grabSum / za::max(1, lt.grabN),
                    lt.grabMost,
                    lt.handNear,
                    lt.ownGap,
                    lt.steadyOff);
                if (hm * follow <= 0.13f)
                {
                    ltCheck(lt.grabOk == lt.grabN && lt.grabN > 0,
                            "grab: starting, running, braking, strafing and on a circle a hand at the hip holster's "
                            "rest place always has it (%d of %d frames, %.2f units off at most < %.1f)",
                            lt.grabOk,
                            lt.grabN,
                            lt.grabMost,
                            zone);
                }
                Con_Printf(
                    "bodylean: gear gap %.2f units most (a hip holster's spot as drawn, no hand near, off the drawn hips; Body Lean and Sway "
                    "in VR %.2f, Holsters and Pouches Follow the Sway %.2f)\n",
                    lt.gearGap,
                    hm,
                    follow);
                ltCheck(lt.gearGap < (gapMost),
                        "gear: no hand near, the holsters are drawn on the hips (%.2f units off at most < %.1f)",
                        lt.gearGap,
                        gapMost);
            }
            break;
        default:
            break;
    }
}

void ltFrame(const Body& b, const hands::State& st)
{
    auto& motionState = qvr::avatar::detail::activeMotion();
    auto& bodyLean    = motionState.bodyLean;
    auto& footSteps   = motionState.footSteps;
    auto& gait        = motionState.gait;
    if (lt.phase == Idle || lt.phase == Done || lt.hostFrame == host_framecount)
    {
        return;
    }
    lt.hostFrame = host_framecount;
    Stats& s     = lt.st;
    // (in the way of travel's axes, the last one known: along it, and to its left -- a left curve's centre; Quake's
    // velocity trails the view's turn on a circle, so the facing is not the way)
    const glm::vec3 way  = bodyLean.lastDir;
    const float     fwd  = glm::degrees(glm::dot(b.leanTilt, way));
    const float     side = glm::degrees(glm::dot(b.leanTilt, glm::vec3{-way.y, way.x, 0.f}));
    const float     abs  = glm::degrees(glm::length(b.leanTilt));
    if (lt.phase == Run && lt.frame == 50 && !lt.off)
    {
        // The motion's own cost a body a frame (its update, the trunk's lean and stride, both feet's shift), timed on a
        // copy of this body over many rounds, the lean's state put back after.
        constexpr int  rounds = 20000;
        const BodyLean kept   = bodyLean;
        Body           copy   = b;
        glm::vec3      feet{0.f};
        const double   t0 = Sys_DoubleTime();
        for (int i = 0; i < rounds; i++)
        {
            updateLean(copy, 1.f / 72.f);
            leanTrunk(copy, copy.bones[Head].pos, 1.f, 1.f);
            feet += leanFeet(copy) + leanFeet(copy);
        }
        const double us = (Sys_DoubleTime() - t0) * 1e6 / rounds;
        bodyLean        = kept;
        Con_Printf("bodylean: cost %.3f microseconds a body a frame (%.1f)\n", us, feet.x * 0.f);
    }
    s.n++;
    for (int side = 0; side < 2; side++)
    {
        s.rollLo = za::min(s.rollLo, gait.feet[side].pitch);
        s.rollHi = za::max(s.rollHi, gait.feet[side].pitch);
    }
    {
        const unsigned now = footSteps[0] + footSteps[1];
        s.steps += s.n > 1 ? static_cast<int>(now - lt.stepsSeen) : 0;
        lt.stepsSeen = now;
    }
    s.fwdMax  = za::max(s.fwdMax, fwd);
    s.fwdMin  = za::min(s.fwdMin, fwd);
    s.sideMax = za::max(s.sideMax, side);
    s.sideMin = za::min(s.sideMin, side);
    s.absMax  = za::max(s.absMax, abs);
    s.last    = abs;
    if (!localFlat())
    {
        // (vrbody) A hip holster's spot (a hand's width to the left of the standing pelvis) as the gear is carried
        // (Follower: holsterFollow's share of the motion) and as the drawn hips would carry it.
        const Torso ref = torso(standing(st), false);
        const glm::vec3 spot = ref.pelvis.pos + b.left * 6.f; // (its rest place: the body standing still under the head)
        const Bone&     p     = b.bones[Pelvis];
        const glm::vec3 drawn = p.pos + p.rot * (glm::transpose(ref.pelvis.rot) * (spot - ref.pelvis.pos));
        const glm::vec3 far   = spot + glm::vec3{0.f, 0.f, 1000.f};
        Follower        follow{st};
        const glm::vec3 own = follow(Part::Pelvis, spot); // (as it is, the mock's own hands)
        follow.setHands(far, far);                        // no hand near: what is drawn
        s.gearGap = za::max(s.gearGap, glm::distance(follow(Part::Pelvis, spot), drawn));
        s.ownGap  = za::max(s.ownGap, glm::distance(own, drawn));
        follow.setHands(far, spot); // a hand at the rest place: where the spot is for it (the real carrier)
        const float off = glm::distance(follow(Part::Pelvis, spot), spot);
        s.steadyOff     = za::max(s.steadyOff,
                                  glm::distance(follow.carried(Part::Pelvis, spot, true),
                                                follow.carried(Part::Pelvis, spot, false)));
        s.grabN++;
        s.grabOk += off <= vr_holster_zone_handle_radius.value ? 1 : 0;
        s.grabSum += off;
        s.grabMost = za::max(s.grabMost, off);
        s.handNear = za::min(s.handNear, za::min(glm::distance(st.pos[0], own), glm::distance(st.pos[1], own)));
        if (lt.shots && (lt.phase == Run || lt.phase == Strafe || lt.phase == Circle) &&
            lt.frame == steadyFrom[lt.phase] + 12)
        {
            Cbuf_AddText("screenshot\n");
        }
    }
    const float kl = kneeFlex(b, ThighL), kr = kneeFlex(b, ThighR);
    s.kneeSum += kl + kr;
    if (lt.frame >= steadyFrom[lt.phase])
    {
        s.steadyN++;
        s.fwdSum += fwd;
        s.fwdSq += fwd * fwd;
        s.sideSum += side;
        s.sideSq += side * side;
        s.kneeMin       = za::min(s.kneeMin, za::min(kl, kr));
        const float hip = glm::dot(b.bones[Pelvis].pos - st.head, b.left);
        s.hipLo         = za::min(s.hipLo, hip);
        s.hipHi         = za::max(s.hipHi, hip);
        const float pz  = b.bones[Pelvis].pos.z - st.head.z;
        s.pelvisLo      = za::min(s.pelvisLo, pz);
        s.pelvisHi      = za::max(s.pelvisHi, pz);
        // (flatbob) The pelvis over the box's floor (it follows the stride, not the view's bob) and the lower ankle
        // over it (the standing foot on the floor: its ankle at the same height through the stride).
        const float pf    = b.bones[Pelvis].pos.z - b.footFloorZ;
        s.floorLo         = za::min(s.floorLo, pf);
        s.floorHi         = za::max(s.floorHi, pf);
        const float lf    = za::min(b.bones[FootL].pos.z, b.bones[FootR].pos.z) - b.footFloorZ;
        s.footLo          = za::min(s.footLo, lf);
        s.footHi          = za::max(s.footHi, lf);
        const WalkState w = walkState();
        for (int side = 0; side < 2; side++)
        {
            if (w.planted[side] && za::abs(gait.feet[side].pitch) < 0.5f)
            {
                const float pa = b.bones[side == 0 ? FootL : FootR].pos.z - b.footFloorZ;
                s.plantLo      = za::min(s.plantLo, pa);
                s.plantHi      = za::max(s.plantHi, pa);
                s.plantN++;
            }
        }
    }
    for (int k = 0; k < 3; k++)
    {
        s.view[k] += r_refdef.vieworg[k];
        s.view[3 + k] += r_refdef.viewangles[k];
    }
    if (++lt.frame < phaseFrames[lt.phase])
    {
        return;
    }
    if (lt.phase != Settle)
    {
        finish();
    }
    const Phase next = static_cast<Phase>(lt.phase + 1);
    if (next == Done)
    {
        lt.phase = Done;
        Cbuf_InsertText("-forward\n-left\n-moveright\n");
        lt.tally.verdict("bodylean");
        return;
    }
    begin(next);
}

void test_f()
{
    lt = LeanTest{};
    q_strlcpy(lt.snapTurn, vr_snap_turn.string, sizeof(lt.snapTurn));
    lt.off   = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "off");
    lt.shots = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shots");
    Cvar_SetValueQuick(&vr_body_motion, lt.off ? 0.f : 1.f);
    if (!cl.worldmodel || !q_strcasestr(cl.worldmodel->name, "vrarena"))
    {
        Con_Printf("bodylean: FAIL needs map vrarena (its open floor)\n");
        testkit::verdict("bodylean", 0, 1);
        return;
    }
    Cbuf_InsertText("-forward\n-back\n-left\n-moveright\n");
    begin(Settle);
}

} // namespace

void leanTestFrame(const Body& b, const hands::State& s)
{
    if (!posingOther())
    {
        ltFrame(b, s);
    }
}

void initLeanTest()
{
    Cmd_AddCommand("vr_bodylean_test", test_f);
}

} // namespace qvr::avatar::detail
