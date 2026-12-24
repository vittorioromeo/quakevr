// vr_bodytrack.cpp -- the tracked body (vr_bodytrack.hpp; archive/ROUND22.md, "Body tracking"): a source's joints smoothed and
// placed in the world, the regions' blend weights, what the avatar, the torso direction and the lean detection take from
// it, the debug skeleton, vr_bodytrack_status and vr_bodytrack_stats, and the mock's synthetic body.
//
// Everything the body takes is scale-free (directions and angles) and laid on the avatar's own bones, so the player's
// body calibration (heights, arm lengths, the hands' calibration) keeps the avatar's proportions: the spine's tilt from
// the hips to the neck, the chest's twist from the hips (the shoulder line against the hip line), the hips' facing, the
// elbow's side of the shoulder-to-wrist line, the knee's side of the hip-to-ankle line and the ankle from the hip as a
// share of the leg's length.

#include "vr_bodytrack.hpp"
#include "vr_slimelegs.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_hand.hpp"
#include <stdio.h>
#include <stdlib.h>
#include "vr_backend.hpp"
#include "vr_main.hpp"
#include "vr_bodycal.hpp"
#include "vr_cvars.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "vr_hands.hpp"
#include "vr_lines.hpp"
#include "vr_profile.hpp"
#include "vr_seated.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "vr_geom_closest.hpp"

#include "Zancle/Base/InitializerList.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_host.h"

namespace qvr::bodytrack
{

namespace
{

constexpr glm::vec3 UP{0.f, 0.f, 1.f};
constexpr double    SUBMIT_STALE = 0.25; // seconds (the wall clock) without a frame from the source: it stopped

BackendStatus backend;

// Why an arm's tracking is on or easing out (place(); vr_bodytrack_stats, vr_bodytrack_dump).
enum Gate : int
{
    GateOn,
    GateStale,      // no frame from the source for SUBMIT_STALE
    GateInactive,   // vr_bodytrack off, or the source not active
    GateConfidence, // under vr_bodytrack_confidence
    GateDebug,      // vr_bodytrack_debug_bones drawing our untracked IK
    GateJoints,     // the shoulder or the elbow not valid
    GateCount
};
constexpr const char* gateNames[GateCount] = {"on", "stale", "inactive", "confidence", "debug", "joints"};

// The source's last frame, and the joints smoothed (the tracking space) and placed (the world).
struct BodytrackState
{
    Raw       raw{};
    double    submitted{-1.0}; // Sys_DoubleTime of the last submit (< 0: never)
    glm::vec3 smooth[JointCount]{};
    bool      have[JointCount]{};
    glm::vec3 world[JointCount]{};
    bool      placed{false};
    float     m2u{1.f};
    double    lastTime{-1.0}; // vr_gametime of the last place()
    float     torso{0.f};     // the regions' weights now
    float     arm[2]{};
    int       armGate[2]{}; // why each arm's weight is going to 0 (Gate*), or GateOn (vr_bodytrack_stats)
    float     leg[2]{};
    float     legApplied[2]{};   // the legs' weight leg() last laid on (less climbing, swimming and the walk)
    double    placeSeconds{0.0}; // place()'s and the synthetic body's time (vr_bodytrack_stats)
    int       placeCalls{0};
    glm::vec3 placeBase{0.f}, placeFloor{0.f}; // place()'s mapping, the last (the synthetic body's way back)
    float     placeYaw{0.f};
    glm::vec3 posedWrist[2]{}; // the avatar's wrists last posed (world; vr_bodytrack_synth_wrist < 0)
    bool      havePosedWrist{false};
    ArmFit    fit[2]{}; // solveArm's last fit of each arm (armFitted)
};
BodytrackState st;

// Restart Body Tracking (requestRestart): asked by the Body Tracking page's button (vr_bodytrack_restart) or by the
// start-up watch, taken by the source at its next frame (takeRestart). archive/ROUND23.md, "Body tracking at start-up".
struct Restarts
{
    bool pending{false};
    char why[64]{};
    int  done{0};      // taken by a source, this game
    int  automatic{0}; // the watch's asked, this game (at most vr_bodytrack_auto_restart)
    char last[64]{};   // the last one's reason (vr_bodytrack_status)
};
Restarts restarts;

// The start-up watch: the first WATCH_SECONDS of the source's frames after the tracker starts (made, or restarted).
// BROKEN_SECONDS of them looking broken (brokenReason), or none of them active, and it asks for a restart.
struct Watch
{
    bool        on{true};
    float       seen{0.f};   // seconds of the source's frames watched
    float       broken{0.f}; // ... of them broken
    bool        everActive{false};
    const char* reason{nullptr}; // the last broken frame's
    bool        gaveUp{false};   // broken, but no restart left (vr_bodytrack_auto_restart)
};
Watch           watch;
constexpr float WATCH_SECONDS  = 6.f;
constexpr float BROKEN_SECONDS = 1.5f;
constexpr float BROKEN_HEAD_OFF = 0.35f; // metres the tracked head joint from the headset (Meta's is ~10 cm off the eyes)
constexpr float BROKEN_HIPS_HEAD_MIN = 0.3f; // metres from the hips to the head, outside which no body stands (~0.65)
constexpr float BROKEN_HIPS_HEAD_MAX = 1.2f;
constexpr float BROKEN_SPREAD        = 0.1f; // metres: every valid joint this near the hips (all at one point)
constexpr float BROKEN_FEET_OFF      = 0.3f; // metres the lower ankle from the floor, not seated (the legs mis-scaled)

// vr_bodytrack_restart_test: the restart button and the start-up watch on the mock's synthetic body.
struct RestartTest
{
    int            step{-1}; // -1: not running
    int            frames{0};
    testkit::Tally tally;
    int            doneBefore{0};
};
RestartTest restartTest;

// vr_bodytrack_dump: a CSV row a posed frame (the raw joints, the weights, the fit, the avatar's joints) until `until`
// (the wall clock).
struct Dump
{
    FILE*  file{nullptr};
    double until{0.0};
    int    rows{0};
    int    frame{-1};
    char   path[MAX_OSPATH]{};
};
Dump dump;

// vr_bodytrack_stats: each posed frame's errors against the tracked body, and the largest jump.
struct Stats
{
    int    frames{0};
    double lean{0.0}, leanMax{0.0};           // degrees: the avatar's spine against the tracked tilt laid on it
    double tiltAvatar{0.0}, tiltTracked{0.0}; // degrees from upright
    double twist{0.0}, twistMax{0.0};         // degrees: the avatar's shoulder line against the tracked one
    double elbow[2]{}, elbowMax[2]{};         // degrees: the elbows' swivel about the shoulder-to-wrist line
    int    elbowFrames[2]{};
    double elbowCm[2]{}, elbowCmMax[2]{}; // cm: the elbows from the tracked ones
    int    elbowCmFrames[2]{};
    double knee[2]{};
    int    kneeFrames[2]{};
    double hold{0.0};    // the lean detection's hold
    double jumpMax{0.0}; // cm a joint moved against the top of the neck in one frame, at most
    double weightTorso{0.0}, weightArm{0.0}, weightLeg{0.0}, legApplied{0.0};
    double fitShoulder[2]{}, fitUpper[2]{}, fitFore[2]{}; // the arms' stretch (posed): shoulders off cm, bones' shares
    double fitMax[2]{};                                   // the most a bone's share was off 1
    int    fitFrames[2]{};
    // The elbow fit per arm as solveArm went (armFitted): the weight it took, its frames off (weight 0), exact (nothing
    // at a limit) and at each limit, the bones' shares taken; the tracked wrist and shoulder from the avatar's (cm).
    double fitApplied[2]{};
    int    armFrames[2]{}, armOff[2]{}, armExact[2]{}, armTurn[2]{}, armClavicle[2]{}, limUpper[2]{}, limFore[2]{};
    double armUpperShare[2]{}, armForeShare[2]{};
    double wristCm[2]{}, wristCmMax[2]{}, shoulderCm[2]{}, riseTracked[2]{},
        riseOurs[2]{};              // (rise: the elbow over the tracked shoulder, cm)
    int       gate[2][GateCount]{}; // the frames each arm's tracking was on, or why not (Gate)
    double    confidence{0.0}, confidenceMin{1.0};
    glm::vec3 last[10]{};
    bool      haveLast{false};
};
Stats stats;
int   debugFrame = -1;

[[nodiscard]] bool valid(int j)
{
    return (st.raw.flags[j] & POS_VALID) != 0 && st.have[j];
}

using geom::quakeFromTracking;

using geom::safeNormalize;

[[nodiscard]] float yawOfLine(const glm::vec3& left)
{
    const glm::vec3 fwd = glm::cross(left, UP); // +x forward, +y left: forward is left x up
    return glm::degrees(za::atan2(fwd.y, fwd.x));
}

// `v` without its part along unit `axis`.
[[nodiscard]] glm::vec3 across(const glm::vec3& v, const glm::vec3& axis)
{
    return v - axis * glm::dot(v, axis);
}

// The signed angle (radians) from `a` to `b` about unit `axis` (both across it).
[[nodiscard]] float angleAbout(const glm::vec3& a, const glm::vec3& b, const glm::vec3& axis)
{
    return za::atan2(glm::dot(glm::cross(a, b), axis), glm::dot(a, b));
}

[[nodiscard]] float angleBetween(const glm::vec3& a, const glm::vec3& b)
{
    return glm::degrees(za::acos(za::clamp(glm::dot(safeNormalize(a, UP), safeNormalize(b, UP)), -1.f, 1.f)));
}

// The tilt that takes the vertical to unit `dir` (about the horizontal axis across both).
[[nodiscard]] glm::quat tiltFromUp(const glm::vec3& dir)
{
    const glm::vec3 axis = glm::cross(UP, dir);
    const float     s    = glm::length(axis);
    if (s < 1e-6f)
    {
        return glm::quat{1.f, 0.f, 0.f, 0.f};
    }
    return glm::angleAxis(za::atan2(s, glm::dot(UP, dir)), axis / s);
}

constexpr int armUpper(int side)
{
    return side == 0 ? ArmUpperL : ArmUpperR;
}
constexpr int armLower(int side)
{
    return side == 0 ? ArmLowerL : ArmLowerR;
}
constexpr int wrist(int side)
{
    return side == 0 ? WristL : WristR;
}
constexpr int upperLeg(int side)
{
    return side == 0 ? UpperLegL : UpperLegR;
}
constexpr int lowerLeg(int side)
{
    return side == 0 ? LowerLegL : LowerLegR;
}
constexpr int ankle(int side)
{
    return side == 0 ? AnkleL : AnkleR;
}
constexpr int wristTwist(int side)
{
    return side == 0 ? WristTwistL : WristTwistR;
}

// The tracked wrist (world): the hand's wrist joint, or without it (Virtual Desktop sends no hand joints with
// controllers) the forearm's twist joint by it, or else `fallback` (ours). False: neither valid.
bool trackedWrist(int side, const glm::vec3& fallback, glm::vec3& out)
{
    for (int j : {wrist(side), wristTwist(side)})
    {
        if (valid(j))
        {
            out = st.world[j];
            return true;
        }
    }
    out = fallback;
    return false;
}

[[nodiscard]] float ease(float now, float target, float dt)
{
    const float fade = vr_bodytrack_fade.value;
    float       w    = fade > 0.f ? geom::approachExp(now, target, dt, fade) : target;
    if (target <= 0.f && w < 1e-3f)
    {
        w = 0.f;
    }
    if (target >= 1.f && w > 1.f - 1e-4f)
    {
        w = 1.f;
    }
    return w;
}

// The spine (hips to neck) in the world, and its yaws.
[[nodiscard]] glm::vec3 spine()
{
    return st.world[Neck] - st.world[Hips];
}

[[nodiscard]] float chestYaw()
{
    return yawOfLine(st.world[ArmUpperL] - st.world[ArmUpperR]);
}

[[nodiscard]] float hipsYaw()
{
    return yawOfLine(st.world[UpperLegL] - st.world[UpperLegR]);
}

// Two bones from `root` to `target` (lengths a, b), the middle joint bent towards `pole`.
[[nodiscard]] glm::vec3 twoBone(const glm::vec3& root, const glm::vec3& target, float a, float b, const glm::vec3& pole)
{
    const glm::vec3 to   = target - root;
    const float     d    = za::clamp(glm::length(to), 1e-3f, a + b - 1e-4f);
    const glm::vec3 dir  = safeNormalize(to, {0.f, -1.f, 0.f});
    const float     cosA = za::clamp((a * a + d * d - b * b) / (2.f * a * d), -1.f, 1.f);
    const float     sinA = za::sqrt(za::max(0.f, 1.f - cosA * cosA));
    const glm::vec3 bend = safeNormalize(across(pole, dir), {0.f, 0.f, -1.f});
    return root + dir * (a * cosA) + bend * (a * sinA);
}

// vr_bodytrack_debug_bones 1 or 2 (with vr_bodytrack_debug on): our IK's bones drawn, the avatar untracked (3: the
// avatar's bones as posed with the tracking, over the tracked ones).
[[nodiscard]] bool debugUntracked()
{
    const float bones = vr_bodytrack_debug_bones.value;
    return vr_bodytrack_debug.value != 0.f && (bones == 1.f || bones == 2.f);
}

// The avatar's bones as posed (our IK's untracked, orange; or with the tracking, yellow), the spine from the pelvis to
// the top of the neck.
void drawOurs(const Posed& p, const glm::vec3& offset, const glm::vec4& colour)
{
    const auto bone = [&](const glm::vec3& a, const glm::vec3& b)
    { lines::line(a + offset, b + offset, 0.3f, colour, colour); };
    bone(p.pelvis, p.top);
    lines::point(p.pelvis + offset, 1.f, colour);
    lines::point(p.top + offset, 1.f, colour);
    for (int side = 0; side < 2; side++)
    {
        bone(p.top, p.shoulder[side]);
        bone(p.shoulder[side], p.elbow[side]);
        bone(p.elbow[side], p.wrist[side]);
        bone(p.pelvis, p.hip[side]);
        bone(p.hip[side], p.knee[side]);
        bone(p.knee[side], p.ankle[side]);
        for (const glm::vec3& j : {p.elbow[side], p.wrist[side], p.knee[side], p.ankle[side]})
        {
            lines::point(j + offset, 1.f, colour);
        }
    }
}

void drawSkeleton(const glm::vec3& offset)
{
    constexpr int bones[][2] =
        {{Hips, SpineLower},
         {SpineLower, SpineMiddle},
         {SpineMiddle, SpineUpper},
         {SpineUpper, Chest},
         // clang-format off
        {Chest, Neck}, {Neck, Head}, {Chest, ArmUpperL}, {ArmUpperL, ArmLowerL}, {ArmLowerL, WristTwistL},
        {WristTwistL, WristL}, {Chest, ArmUpperR}, {ArmUpperR, ArmLowerR}, {ArmLowerR, WristTwistR}, {WristTwistR, WristR},
        {Hips, UpperLegL}, {UpperLegL, LowerLegL}, {LowerLegL, AnkleL}, {AnkleL, BallL}, {Hips, UpperLegR}, {UpperLegR, LowerLegR}, {LowerLegR, AnkleR}, {AnkleR, BallR}};
    // clang-format on
    // Tracked (the camera saw it): cyan; valid only (inferred, the generated legs): magenta.
    const auto colour = [](int j)
    { return (st.raw.flags[j] & POS_TRACKED) ? glm::vec4{0.2f, 1.f, 1.f, 0.9f} : glm::vec4{1.f, 0.3f, 1.f, 0.9f}; };
    for (const auto& b : bones)
    {
        if (valid(b[0]) && valid(b[1]))
        {
            lines::line(st.world[b[0]] + offset, st.world[b[1]] + offset, 0.3f, colour(b[0]), colour(b[1]));
        }
    }
    for (int j = 0; j < JointCount; j++)
    {
        if (valid(j) && (j <= Head || j == ArmLowerL || j == ArmLowerR || j == WristTwistL || j == WristTwistR ||
                         j == WristL || j == WristR || j == LowerLegL || j == LowerLegR || j == AnkleL || j == AnkleR))
        {
            lines::point(st.world[j] + offset, 1.f, colour(j));
        }
    }
}

void bodytrackStatus_f()
{
    const BackendStatus& b      = backend;
    const Raw&           r      = st.raw;
    int                  valids = 0, tracked = 0;
    for (int j = 0; j < JointCount; j++)
    {
        valids += (r.flags[j] & POS_VALID) ? 1 : 0;
        tracked += (r.flags[j] & POS_TRACKED) ? 1 : 0;
    }
    static constexpr const char* fidelity[]    = {"unknown", "low", "high"};
    static constexpr const char* calibration[] = {"unknown", "valid", "calibrating", "invalid"};
    const bool                   fresh         = st.submitted >= 0.0 && Sys_DoubleTime() - st.submitted < SUBMIT_STALE;
    Con_Printf("bodytrack: extensions fb %d fullbody %d fidelity %d calibration %d; system %d; tracker %d (%s)%s%s\n",
               b.fbExtension,
               b.fullBodyExtension,
               b.fidelityExtension,
               b.calibrationExtension,
               b.systemSupports,
               b.trackerCreated,
               b.fullBodySet ? "full body" : "upper body",
               b.highFidelityRequested ? ", high fidelity asked" : "",
               vr_bodytrack_synth.value != 0.f ? "; synthetic body (mock)" : "");
    Con_Printf("bodytrack: source %s, active %d, confidence %.2f, fidelity %s, calibration %s, joints %d valid %d tracked\n",
               fresh ? "live" : "none",
               r.active,
               r.confidence,
               fidelity[za::clamp(r.fidelity, 0, 2)],
               calibration[za::clamp(r.calibration, 0, 3)],
               valids,
               tracked);
    Con_Printf("bodytrack: weights torso %.2f arms %.2f %.2f legs %.2f %.2f; %.1f us a frame%s%s\n",
               st.torso,
               st.arm[0],
               st.arm[1],
               st.leg[0],
               st.leg[1],
               st.placeCalls > 0 ? st.placeSeconds * 1e6 / st.placeCalls : 0.0,
               b.error[0] ? "; last error " : "",
               b.error);
    Con_Printf("bodytrack: restarts %d (%d automatic of %d allowed)%s%s; start-up watch %s (%.1f s, %.1f s broken%s%s)\n",
               restarts.done,
               restarts.automatic,
               static_cast<int>(vr_bodytrack_auto_restart.value),
               restarts.last[0] ? ", last: " : "",
               restarts.last,
               watch.on       ? "on"
               : watch.gaveUp ? "gave up"
                              : "over",
               watch.seen,
               watch.broken,
               watch.reason ? ": " : "",
               watch.reason ? watch.reason : "");
    if (st.placed && st.m2u > 0.f)
    {
        const auto cm = [](int a, int b) { return glm::distance(st.world[a], st.world[b]) * 100.f / st.m2u; };
        Con_Printf(
            "bodytrack: lengths cm: upper arm L %.1f R %.1f, forearm L %.1f R %.1f, shoulders apart %.1f, hips to neck "
            "%.1f, legs L %.1f R %.1f\n",
            cm(ArmUpperL, ArmLowerL),
            cm(ArmUpperR, ArmLowerR),
            cm(ArmLowerL, WristL),
            cm(ArmLowerR, WristR),
            cm(ArmUpperL, ArmUpperR),
            cm(Hips, Neck),
            cm(UpperLegL, LowerLegL) + cm(LowerLegL, AnkleL),
            cm(UpperLegR, LowerLegR) + cm(LowerLegR, AnkleR));
    }
}

void stats_f()
{
    if (Cmd_Argc() >= 2 && !ZA_STRCMP(Cmd_Argv(1), "reset"))
    {
        stats           = Stats{};
        st.placeSeconds = 0.0;
        st.placeCalls   = 0;
        return;
    }
    const char*  label = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "";
    const Stats& s     = stats;
    const double n     = za::max(1, s.frames);
    Con_Printf(
        "btstats %s: frames %d w %.2f/%.2f/%.2f lean err %.2f max %.2f deg (avatar tilt %.1f, tracked %.1f) twist err "
        "%.1f max %.1f\n",
        label,
        s.frames,
        s.weightTorso / n,
        s.weightArm / n,
        s.weightLeg / n,
        s.lean / n,
        s.leanMax,
        s.tiltAvatar / n,
        s.tiltTracked / n,
        s.twist / n,
        s.twistMax);
    Con_Printf(
        "btstats %s: elbow err L %.1f (max %.1f) R %.1f (max %.1f) knee err L %.1f R %.1f legs applied %.2f hold %.2f "
        "jump max %.2f cm; %.1f us a frame\n",
        label,
        s.elbow[0] / za::max(1, s.elbowFrames[0]),
        s.elbowMax[0],
        s.elbow[1] / za::max(1, s.elbowFrames[1]),
        s.elbowMax[1],
        s.knee[0] / za::max(1, s.kneeFrames[0]),
        s.knee[1] / za::max(1, s.kneeFrames[1]),
        s.legApplied / n,
        s.hold / n,
        s.jumpMax,
        st.placeCalls > 0 ? st.placeSeconds * 1e6 / st.placeCalls : 0.0);
    Con_Printf("btstats %s: elbow off L %.2f (max %.2f) R %.2f (max %.2f) cm from the tracked\n",
               label,
               s.elbowCm[0] / za::max(1, s.elbowCmFrames[0]),
               s.elbowCmMax[0],
               s.elbowCm[1] / za::max(1, s.elbowCmFrames[1]),
               s.elbowCmMax[1]);
    // The arms' stretch while fitted (1: the arm as calibrated fits the tracked one as it is).
    const double fl = za::max(1, s.fitFrames[0]), fr = za::max(1, s.fitFrames[1]);
    Con_Printf(
        "btstats %s: fit stretch L upper %.3f fore %.3f (max off %.3f) shoulder off %.2f cm R upper %.3f fore %.3f "
        "(max off %.3f) shoulder off %.2f cm, %d %d frames\n",
        label,
        s.fitUpper[0] / fl,
        s.fitFore[0] / fl,
        s.fitMax[0],
        s.fitShoulder[0] / fl,
        s.fitUpper[1] / fr,
        s.fitFore[1] / fr,
        s.fitMax[1],
        s.fitShoulder[1] / fr,
        s.fitFrames[0],
        s.fitFrames[1]);
    for (int side = 0; side < 2; side++)
    {
        const double f  = za::max(1, s.armFrames[side]);
        const double on = za::max(1, s.armFrames[side] - s.armOff[side]);
        Con_Printf(
            "btstats %s: fit %s w %.2f off %.0f%% exact %.0f%% limits turn %.0f%% clavicle %.0f%% upper %.0f%% fore "
            "%.0f%% (bones x%.2f x%.2f) wrist off %.1f (max %.1f) shoulder off %.1f cm; elbow rise tracked %.1f ours %.1f "
            "cm\n",
            label,
            side == 0 ? "L" : "R",
            s.fitApplied[side] / f,
            100.0 * s.armOff[side] / f,
            100.0 * s.armExact[side] / f,
            100.0 * s.armTurn[side] / f,
            100.0 * s.armClavicle[side] / f,
            100.0 * s.limUpper[side] / f,
            100.0 * s.limFore[side] / f,
            s.armUpperShare[side] / on,
            s.armForeShare[side] / on,
            s.wristCm[side] / f,
            s.wristCmMax[side],
            s.shoulderCm[side] / f,
            s.riseTracked[side] / f,
            s.riseOurs[side] / f);
        // Why the arm's tracking was on or off (its weight easing to 0), the frames' shares; and the source's confidence.
        char gates[160] = "";
        for (int g = 0; g < GateCount; g++)
        {
            q_snprintf(gates + ZA_STRLEN(gates),
                       sizeof(gates) - ZA_STRLEN(gates),
                       " %s %.0f%%",
                       gateNames[g],
                       100.0 * s.gate[side][g] / n);
        }
        Con_Printf("btstats %s: gate %s%s; confidence mean %.2f min %.2f (vr_bodytrack_confidence %.2f)\n",
                   label,
                   side == 0 ? "L" : "R",
                   gates,
                   s.confidence / n,
                   s.frames > 0 ? s.confidenceMin : 0.0,
                   vr_bodytrack_confidence.value);
    }
}

// vr_bodytrack_dump <seconds> [file]: the CSV's header (one row a posed frame follows: dumpRow).
void dumpHeader(FILE* f)
{
    fprintf(f,
            "frame,time,fresh,active,confidence,fidelity,calibration,m2u,base_x,base_y,base_z,floor_x,floor_y,floor_z,"
            "turn_yaw,w_torso,w_arm_l,w_arm_r,gate_l,gate_r");
    for (const char* side : {"l", "r"})
    {
        fprintf(f,
                ",fit_%s_w,fit_%s_turn,fit_%s_clav,fit_%s_upper,fit_%s_fore,fit_%s_upper_share,fit_%s_fore_share,"
                "fit_%s_miss_cm",
                side,
                side,
                side,
                side,
                side,
                side,
                side,
                side);
    }
    const auto xyz = [&](const char* name) { fprintf(f, ",%s_x,%s_y,%s_z", name, name, name); };
    for (const char* name :
         {"av_pelvis",
          "av_top",
          "av_shoulder_l",
          "av_elbow_l",
          "av_wrist_l",
          "av_shoulder_r",
          "av_elbow_r",
          "av_wrist_r",
          "head",
          "controller_off",
          "controller_main"})
    {
        xyz(name);
    }
    fprintf(f,
            ",controller_off_pitch,controller_off_yaw,controller_off_roll,controller_main_pitch,controller_main_yaw,"
            "controller_main_roll,head_pitch,head_yaw,head_roll");
    for (const char* name :
         {"tw_hips",
          "tw_chest",
          "tw_neck",
          "tw_head",
          "tw_shoulder_l",
          "tw_elbow_l",
          "tw_wrist_l",
          "tw_shoulder_r",
          "tw_elbow_r",
          "tw_wrist_r",
          "tw_twist_l",
          "tw_twist_r"})
    {
        xyz(name);
    }
    for (int j = 0; j < JointCount; j++)
    {
        fprintf(f, ",raw%d_flags,raw%d_x,raw%d_y,raw%d_z", j, j, j, j);
    }
    fprintf(f, "\n");
}

void dumpRow(const Posed& p)
{
    FILE*        f   = dump.file;
    const Raw&   r   = st.raw;
    const double now = Sys_DoubleTime();
    fprintf(f,
            "%d,%.4f,%d,%d,%.3f,%d,%d,%.3f,%.2f,%.2f,%.2f,%.4f,%.4f,%.4f,%.2f,%.3f,%.3f,%.3f,%s,%s",
            host_framecount,
            vr_gametime,
            now - st.submitted < SUBMIT_STALE ? 1 : 0,
            r.active ? 1 : 0,
            r.confidence,
            r.fidelity,
            r.calibration,
            st.m2u,
            st.placeBase.x,
            st.placeBase.y,
            st.placeBase.z,
            st.placeFloor.x,
            st.placeFloor.y,
            st.placeFloor.z,
            st.placeYaw,
            st.torso,
            st.arm[0],
            st.arm[1],
            gateNames[st.armGate[0]],
            gateNames[st.armGate[1]]);
    for (const ArmFit& a : st.fit)
    {
        fprintf(f,
                ",%.3f,%d,%d,%d,%d,%.3f,%.3f,%.2f",
                a.weight,
                a.turnLimited ? 1 : 0,
                a.clavicleClamped ? 1 : 0,
                a.upperClamped ? 1 : 0,
                a.foreClamped ? 1 : 0,
                a.upperShare,
                a.foreShare,
                a.miss * 100.f / za::max(st.m2u, 1e-3f));
    }
    const auto          xyz = [&](const glm::vec3& v) { fprintf(f, ",%.2f,%.2f,%.2f", v.x, v.y, v.z); };
    const hands::State& hs  = hands::current();
    for (const glm::vec3& v :
         {p.pelvis,
          p.top,
          p.shoulder[0],
          p.elbow[0],
          p.wrist[0],
          p.shoulder[1],
          p.elbow[1],
          p.wrist[1],
          hs.head,
          hs.controllerPos[HAND_OFF],
          hs.controllerPos[HAND_MAIN]})
    {
        xyz(v);
    }
    xyz(hs.controllerRot[HAND_OFF]);
    xyz(hs.controllerRot[HAND_MAIN]);
    xyz(hs.headAngles);
    for (int j :
         {Hips, Chest, Neck, Head, ArmUpperL, ArmLowerL, WristL, ArmUpperR, ArmLowerR, WristR, WristTwistL, WristTwistR})
    {
        xyz(st.world[j]);
    }
    for (int j = 0; j < JointCount; j++)
    {
        fprintf(f, ",%u,%.4f,%.4f,%.4f", r.flags[j], r.pos[j].x, r.pos[j].y, r.pos[j].z);
    }
    fprintf(f, "\n");
    if (++dump.rows % 64 == 0)
    {
        fflush(f); // (a crash or a quit keeps what was recorded)
    }
    if (now >= dump.until)
    {
        fclose(f);
        dump.file = nullptr;
        Con_Printf("vr_bodytrack_dump: %d frames to %s\n", dump.rows, dump.path);
    }
}

void dump_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "vr_bodytrack_dump <seconds> [file]: each frame's raw tracked joints (the tracking space, metres), the "
            "weights, the elbow fit and the avatar's joints (the world) to a CSV in the game folder\n");
        return;
    }
    if (dump.file)
    {
        fclose(dump.file);
        dump.file = nullptr;
        Con_Printf("vr_bodytrack_dump: %d frames to %s (stopped)\n", dump.rows, dump.path);
    }
    const double seconds = za::clamp(atof(Cmd_Argv(1)), 0.0, 600.0);
    if (seconds <= 0.0)
    {
        return;
    }
    q_snprintf(dump.path, sizeof(dump.path), "%s/%s", com_gamedir, Cmd_Argc() >= 3 ? Cmd_Argv(2) : "bodytrack_dump.csv");
    dump.file = fopen(dump.path, "wb");
    if (!dump.file)
    {
        Con_Printf("vr_bodytrack_dump: can't write %s\n", dump.path);
        return;
    }
    dumpHeader(dump.file);
    dump.until = Sys_DoubleTime() + seconds;
    dump.rows  = 0;
    dump.frame = -1;
    Con_Printf("vr_bodytrack_dump: %.1f s to %s%s\n",
               seconds,
               dump.path,
               st.submitted < 0.0 ? " (no body tracking source yet)" : "");
}

[[nodiscard]] bool sourceLive()
{
    return st.submitted >= 0.0 && Sys_DoubleTime() - st.submitted < SUBMIT_STALE;
}

char availabilityBuf[160];

// A source's frame that looks broken (the start-up watch), why; nullptr if not, or not active (counted apart). From
// what a broken start can give: the joints all at one point, the skeleton away from the headset, a spine no body has,
// upside down, or the legs mis-scaled (the feet under or over the floor). Tracking space, metres, the floor at y 0.
const char* brokenReason(const Raw& r, const glm::vec3& hmd)
{
    if (!r.active)
    {
        return nullptr;
    }
    const auto ok = [&](int j) { return (r.flags[j] & POS_VALID) != 0u; };
    if (!ok(Hips) || !ok(Head))
    {
        return "no hips or head";
    }
    float spread = 0.f;
    for (int j = 0; j < JointCount; j++)
    {
        if (ok(j))
        {
            spread = za::max(spread, glm::distance(r.pos[j], r.pos[Hips]));
        }
    }
    if (spread < BROKEN_SPREAD)
    {
        return "the joints at one point";
    }
    if (glm::distance(r.pos[Head], hmd) > BROKEN_HEAD_OFF)
    {
        return "the head away from the headset";
    }
    const float spine = glm::distance(r.pos[Hips], r.pos[Head]);
    if (spine < BROKEN_HIPS_HEAD_MIN || spine > BROKEN_HIPS_HEAD_MAX || r.pos[Hips].y > r.pos[Head].y)
    {
        return "the hips and head apart as no body's";
    }
    if (!seated::active() && ok(AnkleL) && ok(AnkleR) &&
        za::fabs(za::min(r.pos[AnkleL].y, r.pos[AnkleR].y)) > BROKEN_FEET_OFF)
    {
        return "the feet off the floor";
    }
    return nullptr;
}

// place(), each frame the source's is fresh: the start-up watch.
void watchFrame(float dt, const glm::vec3& hmd)
{
    if (!watch.on)
    {
        return;
    }
    const Raw& r = st.raw;
    watch.seen += dt;
    watch.everActive = watch.everActive || r.active;
    if (const char* why = brokenReason(r, hmd))
    {
        watch.broken += dt;
        watch.reason = why;
    }
    const char* trigger = watch.broken >= BROKEN_SECONDS                     ? watch.reason
                          : watch.seen >= WATCH_SECONDS && !watch.everActive ? "never active"
                                                                             : nullptr;
    if (!trigger)
    {
        watch.on = watch.seen < WATCH_SECONDS;
        return;
    }
    watch.on          = false;
    const int allowed = static_cast<int>(vr_bodytrack_auto_restart.value);
    if (restarts.automatic < allowed)
    {
        restarts.automatic++;
        requestRestart(va("automatic: %s", trigger));
        return;
    }
    watch.gaveUp = true;
    Con_Printf(
        "Body tracking looks broken (%s); no automatic restart left (%d of %d): Body > Body Tracking > Restart "
        "Body Tracking, or restart Virtual Desktop\n",
        trigger,
        restarts.automatic,
        allowed);
}

void restart_f()
{
    requestRestart("Restart Body Tracking");
}

} // namespace

BackendStatus& backendStatus()
{
    return backend;
}

void submit(const Raw& raw)
{
    st.raw       = raw;
    st.submitted = Sys_DoubleTime();
}

void requestRestart(const char* why)
{
    restarts.pending = true;
    q_strlcpy(restarts.why, why, sizeof(restarts.why));
    Con_Printf("Body tracking: restarting (%s)\n", why);
}

bool takeRestart()
{
    if (!restarts.pending)
    {
        return false;
    }
    restarts.pending = false;
    restarts.done++;
    q_strlcpy(restarts.last, restarts.why, sizeof(restarts.last));
    // The joints start over (none smoothed from the old tracker's), the regions ease out until the new one's come.
    st.raw = Raw{};
    for (bool& have : st.have)
    {
        have = false;
    }
    watch = Watch{};
    return true;
}

void place(const glm::vec3& base, const glm::vec3& floorBelowHead, const glm::vec3& head, float turnYaw, float m2u)
{
    if (st.submitted < 0.0)
    {
        return; // never a source: as today
    }
    QVR_PROFILE("bodytrack");
    const double t0    = Sys_DoubleTime();
    const bool   fresh = t0 - st.submitted < SUBMIT_STALE;
    const double dtRaw = st.lastTime >= 0.0 ? vr_gametime - st.lastTime : 0.0;
    const float  dt    = static_cast<float>(za::clamp(dtRaw, 0.0, 0.1));
    st.lastTime        = vr_gametime;
    st.m2u             = m2u;
    st.placeBase       = base;
    st.placeFloor      = floorBelowHead;
    st.placeYaw        = turnYaw;

    // Smoothed in the room (the play space's turns and the locomotion move it all at once, unsmoothed).
    const float tau = vr_bodytrack_smooth.value;
    const float a   = tau > 0.f ? 1.f - za::exp(-dt / tau) : 1.f;
    for (int j = 0; j < JointCount; j++)
    {
        if (fresh && (st.raw.flags[j] & POS_VALID))
        {
            st.smooth[j] = st.have[j] ? glm::mix(st.smooth[j], st.raw.pos[j], a) : st.raw.pos[j];
            st.have[j]   = true;
        }
        if (st.have[j])
        {
            st.world[j] = base + hands::rotateYaw(quakeFromTracking(st.smooth[j] - floorBelowHead) * m2u, turnYaw);
        }
    }
    st.placed = true;
    if (fresh)
    {
        watchFrame(dt, head);
    }

    // The regions: in while the tracking is good (on, active, confident, the region's joints valid), eased out
    // otherwise (the last joints held meanwhile).
    const Raw& r = st.raw;
    // (Debug: drawing our IK's untracked bones, the avatar ignores the tracking, which is still read and drawn.)
    const bool good = fresh && vr_bodytrack.value != 0.f && r.active && r.confidence >= vr_bodytrack_confidence.value &&
                      !debugUntracked();
    const auto all  = [&](za::InitializerList<int> joints)
    {
        for (int j : joints)
        {
            if (!(r.flags[j] & POS_VALID) || !st.have[j])
            {
                return false;
            }
        }
        return true;
    };
    const float torsoTarget = good && all({Hips, Neck, ArmUpperL, ArmUpperR, UpperLegL, UpperLegR})
                                  ? za::clamp(vr_bodytrack_torso.value, 0.f, 1.f)
                                  : 0.f;
    st.torso                = ease(st.torso, torsoTarget, dt);
    for (int side = 0; side < 2; side++)
    {
        // The arm needs its shoulder and elbow only: the fit takes nothing else, and the swivel our wrist when the
        // tracked one is not valid (archive/ROUND22.md, "Elbow fit: no hand joints through Virtual Desktop").
        const bool  armJoints = all({armUpper(side), armLower(side)});
        const float armTarget = good && armJoints ? za::clamp(vr_bodytrack_arms.value, 0.f, 1.f) : 0.f;
        st.armGate[side]      = !fresh                                         ? GateStale
                                : vr_bodytrack.value == 0.f || !r.active       ? GateInactive
                                : r.confidence < vr_bodytrack_confidence.value ? GateConfidence
                                : debugUntracked()                             ? GateDebug
                                : !armJoints                                   ? GateJoints
                                                                               : GateOn;
        st.arm[side]          = ease(st.arm[side], armTarget, dt);
        // Seated (vr_seated.hpp): never the legs (they sit; the body stands, its legs planted on the floor).
        const float legTarget = good && !seated::active() && all({upperLeg(side), lowerLeg(side), ankle(side)})
                                    ? za::clamp(vr_bodytrack_legs.value, 0.f, 1.f)
                                    : 0.f;
        st.leg[side]          = ease(st.leg[side], legTarget, dt);
    }
    st.placeSeconds += Sys_DoubleTime() - t0;
    st.placeCalls++;
}

float torsoWeight()
{
    return st.torso;
}

float legWeight(int side)
{
    return st.leg[side & 1];
}

static Trunk questTrunk()
{
    Trunk t;
    if (st.torso <= 0.f)
    {
        return t;
    }
    const glm::vec3 s   = spine();
    const float     len = glm::length(s);
    if (len < 1e-3f)
    {
        return t;
    }
    t.weight = st.torso;
    t.tilt   = za::acos(za::clamp(s.z / len, -1.f, 1.f));
    const glm::vec3 h{s.x, s.y, 0.f};
    t.dir     = glm::length(h) > 1e-4f ? glm::normalize(h) : glm::vec3{0.f};
    t.hipsYaw = hipsYaw();
    t.twist   = geom::wrap180(chestYaw() - t.hipsYaw);
    return t;
}

static Trunk externalTorso()
{
    if (vr_bodytrack_slime.value <= 0.f || vr_bodytrack_slime_torso.value <= 0.f || !vrActive() || seated::active() ||
        debugUntracked())
        return {};
    return slimelegs::torso();
}

Trunk trunk()
{
    Trunk       t   = questTrunk();
    const Trunk ext = externalTorso();
    if (ext.weight <= 0.f)
        return t;
    // The headset still owns the neck and hands. Combine spine directions
    // and wrap each yaw independently so +/-180 does not average to zero.
    const float     weight   = ext.weight + (1.f - ext.weight) * t.weight;
    const float     share    = ext.weight / weight;
    const auto      spineDir = [](const Trunk& a) { return a.dir * za::sin(a.tilt) + UP * za::cos(a.tilt); };
    const glm::vec3 axis     = safeNormalize(glm::mix(spineDir(t), spineDir(ext), share), UP);
    t.tilt                   = za::acos(za::clamp(axis.z, -1.f, 1.f));
    t.dir                    = safeNormalize(glm::vec3{axis.x, axis.y, 0.f}, glm::vec3{0.f});
    t.hipsYaw += share * geom::wrap180(ext.hipsYaw - t.hipsYaw);
    t.twist  = geom::wrap180(t.twist + share * geom::wrap180(ext.twist - t.twist));
    t.weight = weight;
    return t;
}

float bodyYaw(float estimated)
{
    const float base = st.torso > 0.f ? estimated + st.torso * geom::wrap180(hipsYaw() - estimated) : estimated;
    const Trunk ext  = externalTorso();
    return ext.weight > 0.f ? base + ext.weight * geom::wrap180(ext.hipsYaw - base) : base;
}

float leanSure(float estimated, const glm::vec2& offMetres)
{
    if (st.torso <= 0.f)
    {
        return estimated;
    }
    // How far the spine's top went the head's way, as a share of the head's offset: a lean about 0.7 (the head is
    // further up the same tilt), a step or a neck bend about none. The head about over the box's middle: whether the
    // spine is tilted at all (3 to 10 cm off over the hips).
    const glm::vec3 s = spine() / za::max(st.m2u, 1e-3f);
    const glm::vec2 sh{s.x, s.y};
    const float     offLen    = glm::length(offMetres);
    const float     went      = offLen > 1e-3f ? glm::dot(sh, offMetres / offLen) / offLen : 0.f;
    const float     offWeight = geom::smoothstep(0.01f, 0.03f, offLen);
    const float tracked = glm::mix(geom::smoothstep(0.03f, 0.1f, glm::length(sh)), geom::smoothstep(0.15f, 0.5f, went), offWeight);
    return estimated + (tracked - estimated) * st.torso;
}

void swivelElbow(int side, const glm::vec3& shoulder, const glm::vec3& wristPos, glm::vec3& elbow, glm::vec3& bend)
{
    const float w = st.arm[side & 1];
    if (w <= 0.f)
    {
        return;
    }
    const glm::vec3 ts = st.world[armUpper(side)], te = st.world[armLower(side)];
    glm::vec3       tw;
    trackedWrist(side, wristPos, tw);
    const glm::vec3 tAxis = safeNormalize(tw - ts, -UP);
    const glm::vec3 tOut  = across(te - ts, tAxis);
    const glm::vec3 axis  = safeNormalize(wristPos - shoulder, -UP);
    const glm::vec3 want  = across(tOut, axis);
    const glm::vec3 now   = across(elbow - shoulder, axis);
    // A straight tracked arm says nothing of its swivel: none taken (2 to 6 cm off the line, eased in).
    const float sure = geom::smoothstep(0.02f, 0.06f, glm::length(tOut) / za::max(st.m2u, 1e-3f));
    if (sure <= 0.f || glm::length(want) < 1e-4f || glm::length(now) < 1e-4f)
    {
        return;
    }
    const float     angle  = angleAbout(now, want, axis) * w * sure;
    const glm::quat q      = glm::angleAxis(angle, axis);
    const glm::vec3 centre = shoulder + axis * glm::dot(elbow - shoulder, axis);
    elbow                  = centre + q * (elbow - centre);
    bend                   = q * bend;
}

void armFitted(int side, const ArmFit& fit)
{
    st.fit[side & 1] = fit;
}

bool trackedArm(int side, glm::vec3& shoulder, glm::vec3& elbow, float& weight)
{
    weight = st.arm[side & 1] * za::clamp(vr_bodytrack_arm_fit.value, 0.f, 1.f);
    if (weight <= 0.f)
    {
        weight = 0.f;
        return false;
    }
    shoulder = st.world[armUpper(side)];
    elbow    = st.world[armLower(side)];
    return true;
}

static void generatedLeg(int side, const glm::vec3& hip, float reach, float floorZ, float keep, glm::vec3& target, glm::vec3& kneeDir)
{
    const float w           = st.leg[side & 1] * za::clamp(keep, 0.f, 1.f);
    st.legApplied[side & 1] = w;
    if (w <= 0.f)
    {
        return;
    }
    const glm::vec3 th = st.world[upperLeg(side)], tk = st.world[lowerLeg(side)], ta = st.world[ankle(side)];
    const float     tracked = glm::distance(th, tk) + glm::distance(tk, ta);
    if (tracked < 1e-3f)
    {
        return;
    }
    glm::vec3 foot      = hip + (ta - th) * (reach / tracked);
    foot.z              = za::max(foot.z, floorZ);
    target              = glm::mix(target, foot, w);
    const glm::vec3 out = across(tk - th, safeNormalize(ta - th, -UP));
    if (glm::length(out) > 1e-3f)
    {
        kneeDir = safeNormalize(glm::mix(kneeDir, glm::normalize(out), w), kneeDir);
    }
}

FootAxes leg(int              side,
             const glm::vec3& hip,
             float            thigh,
             float            shin,
             float            floorZ,
             float            keep,
             float            gait,
             bool             flat,
             glm::vec3&       target,
             glm::vec3&       kneeDir)
{
    const float generated = vr_bodytrack_legs_walk.value != 0.f ? keep * (1.f - gait) : keep;
    generatedLeg(side, hip, thigh + shin, floorZ, generated, target, kneeDir);
    if (!flat && keep > 0.f && vr_bodytrack_slime.value > 0.f)
        return slimelegs::leg(side, hip, thigh, shin, floorZ, gait, keep, target, kneeDir);
    return {};
}

void posed(const Posed& p)
{
    if (!st.placed)
    {
        return;
    }
    st.posedWrist[0]  = p.wrist[0];
    st.posedWrist[1]  = p.wrist[1];
    st.havePosedWrist = true;
    if (dump.file && dump.frame != host_framecount)
    {
        dump.frame = host_framecount;
        dumpRow(p);
    }
    if (vr_bodytrack_debug.value != 0.f && debugFrame != host_framecount)
    {
        debugFrame = host_framecount;
        const glm::vec3 right{p.fwd.y, -p.fwd.x, 0.f};
        const glm::vec3 offset = vr_bodytrack_debug.value >= 2.f ? right * (0.6f * st.m2u) : glm::vec3{0.f};
        const int       bones  = static_cast<int>(vr_bodytrack_debug_bones.value);
        if (bones != 1)
        {
            drawSkeleton(offset); // the tracked
        }
        if (bones >= 1)
        {
            // Our IK's, untracked (orange); or the avatar's with the tracking (3: yellow).
            drawOurs(p, offset, bones >= 3 ? glm::vec4{1.f, 1.f, 0.1f, 0.9f} : glm::vec4{1.f, 0.6f, 0.1f, 0.9f});
        }
    }

    // The largest jump of a joint against the top of the neck (the head's own motion taken out), the tracking valid or
    // not (its fallback must not pop).
    Stats&          s = stats;
    const glm::vec3 joints[9] =
        {p.pelvis, p.elbow[0], p.elbow[1], p.knee[0], p.knee[1], p.ankle[0], p.ankle[1], p.shoulder[0], p.shoulder[1]};
    for (int i = 0; i < 9; i++)
    {
        const glm::vec3 rel = joints[i] - p.top;
        if (s.haveLast)
        {
            s.jumpMax = za::max(s.jumpMax, static_cast<double>(glm::distance(rel, s.last[i])) * 100.0 / st.m2u);
        }
        s.last[i] = rel;
    }
    s.haveLast = true;

    // The arms' stretch (Elbow Fit's, and any reach's): each drawn bone's length over the calibrated one (Body
    // Calibration's, the tweaks on), and the drawn shoulders from the tracked ones; while the elbows are fitted.
    if (bodycal::calibrated() && st.m2u > 0.f)
    {
        const float upperCm = bodycal::measuredArmCm(0) + bodycal::armTweakCm(0);
        const float foreCm  = bodycal::measuredArmCm(1) + bodycal::armTweakCm(1);
        for (int side = 0; side < 2; side++)
        {
            if (st.arm[side] * za::clamp(vr_bodytrack_arm_fit.value, 0.f, 1.f) <= 0.f || upperCm <= 1.f || foreCm <= 1.f)
            {
                continue;
            }
            const float k = 100.f / st.m2u;
            const float u = glm::distance(p.shoulder[side], p.elbow[side]) * k / upperCm;
            const float f = glm::distance(p.elbow[side], p.wrist[side]) * k / foreCm;
            s.fitShoulder[side] += glm::distance(p.shoulder[side], st.world[armUpper(side)]) * k;
            s.fitUpper[side] += u;
            s.fitFore[side] += f;
            s.fitMax[side] = za::max(s.fitMax[side], static_cast<double>(za::max(za::fabs(u - 1.f), za::fabs(f - 1.f))));
            s.fitFrames[side]++;
        }
    }

    // The errors: against the tracked body (the synthetic one's is exact).
    if (!valid(Hips) || !valid(Neck))
    {
        return;
    }
    s.frames++;
    s.weightTorso += st.torso;
    s.confidence += st.raw.confidence;
    s.confidenceMin = za::min(s.confidenceMin, static_cast<double>(st.raw.confidence));
    for (int side = 0; side < 2; side++)
    {
        s.gate[side][za::clamp(st.armGate[side], 0, GateCount - 1)]++;
    }
    s.weightArm += 0.5 * (st.arm[0] + st.arm[1]);
    s.weightLeg += 0.5 * (st.leg[0] + st.leg[1]);
    s.legApplied += 0.5 * (st.legApplied[0] + st.legApplied[1]);
    const glm::vec3 avatar  = safeNormalize(p.top - p.pelvis, UP);
    const glm::vec3 tracked = safeNormalize(spine(), UP);
    const glm::vec3 expected = tiltFromUp(tracked) * glm::normalize(p.neutral); // the tracked tilt on the avatar's spine
    const double lean = angleBetween(avatar, expected);
    s.lean += lean;
    s.leanMax = za::max(s.leanMax, lean);
    s.tiltAvatar += angleBetween(avatar, p.neutral);
    s.tiltTracked += angleBetween(tracked, UP);
    s.hold += p.leanHold;
    if (valid(ArmUpperL) && valid(ArmUpperR))
    {
        const double twist = za::fabs(geom::wrap180(yawOfLine(p.shoulder[0] - p.shoulder[1]) - chestYaw()));
        s.twist += twist;
        s.twistMax = za::max(s.twistMax, twist);
    }
    for (int side = 0; side < 2; side++)
    {
        // (Measured with the shoulder and the elbow valid: the tracked wrist may not be, as through Virtual Desktop.)
        if (valid(armUpper(side)) && valid(armLower(side)))
        {
            const glm::vec3 ts = st.world[armUpper(side)];
            glm::vec3       tw;
            const bool      haveWrist = trackedWrist(side, p.wrist[side], tw);
            const glm::vec3 tOut      = across(st.world[armLower(side)] - ts, safeNormalize(tw - ts, -UP));
            const glm::vec3 axis      = safeNormalize(p.wrist[side] - p.shoulder[side], -UP);
            const glm::vec3 a = across(p.elbow[side] - p.shoulder[side], axis), b = across(tOut, axis);
            if (glm::length(tOut) > 0.04f * st.m2u && glm::length(a) > 1e-3f && glm::length(b) > 1e-3f)
            {
                const double e = za::fabs(glm::degrees(angleAbout(a, b, axis)));
                s.elbow[side] += e;
                s.elbowMax[side] = za::max(s.elbowMax[side], e);
                s.elbowFrames[side]++;
            }
            const double cm = glm::distance(p.elbow[side], st.world[armLower(side)]) / za::max(st.m2u, 1e-3f) * 100.0;
            s.elbowCm[side] += cm;
            s.elbowCmMax[side] = za::max(s.elbowCmMax[side], cm);
            s.elbowCmFrames[side]++;

            // The fit as it went, and how far the tracked wrist and shoulder are from ours.
            const ArmFit& fit = st.fit[side];
            s.armFrames[side]++;
            s.fitApplied[side] += fit.weight;
            if (fit.weight <= 0.f)
            {
                s.armOff[side]++;
            }
            else
            {
                s.armExact[side] += !fit.turnLimited && !fit.clavicleClamped && !fit.upperClamped && !fit.foreClamped ? 1 : 0;
                s.armTurn[side] += fit.turnLimited ? 1 : 0;
                s.armClavicle[side] += fit.clavicleClamped ? 1 : 0;
                s.limUpper[side] += fit.upperClamped ? 1 : 0;
                s.limFore[side] += fit.foreClamped ? 1 : 0;
                s.armUpperShare[side] += fit.upperShare;
                s.armForeShare[side] += fit.foreShare;
            }
            const double toCm    = 100.0 / za::max(st.m2u, 1e-3f);
            const double wristCm = haveWrist ? glm::distance(p.wrist[side], tw) * toCm : 0.0; // (or its twist joint)
            s.wristCm[side] += wristCm;
            s.wristCmMax[side] = za::max(s.wristCmMax[side], wristCm);
            s.shoulderCm[side] += glm::distance(p.shoulder[side], ts) * toCm;
            s.riseTracked[side] += (st.world[armLower(side)].z - ts.z) * toCm;
            s.riseOurs[side] += (p.elbow[side].z - ts.z) * toCm;
        }
        if (valid(upperLeg(side)) && valid(lowerLeg(side)) && valid(ankle(side)))
        {
            const glm::vec3 th = st.world[upperLeg(side)];
            const glm::vec3 tOut = across(st.world[lowerLeg(side)] - th, safeNormalize(st.world[ankle(side)] - th, -UP));
            const glm::vec3 axis = safeNormalize(p.ankle[side] - p.hip[side], -UP);
            const glm::vec3 a = across(p.knee[side] - p.hip[side], axis), b = across(tOut, axis);
            if (glm::length(tOut) > 0.02f * st.m2u && glm::length(a) > 1e-3f && glm::length(b) > 1e-3f)
            {
                s.knee[side] += za::fabs(glm::degrees(angleAbout(a, b, axis)));
                s.kneeFrames[side]++;
            }
        }
    }
}

bool available()
{
    return sourceLive() && st.raw.active && st.placed;
}

bool sample(Sample& out)
{
    out = Sample{};
    if (!available())
    {
        return false;
    }
    static constexpr int joints[CalJointCount] =
        {ArmUpperL, ArmUpperR, ArmLowerL, ArmLowerR, WristL, WristR, Hips, Neck, UpperLegL, UpperLegR, LowerLegL, LowerLegR, AnkleL, AnkleR};
    const float conf = za::clamp(st.raw.confidence, 0.f, 1.f);
    // The upper body (the torso and the arms: Quest 3's cameras follow it) at full weight when valid: Virtual Desktop
    // flags none of it tracked, only the head (archive/ROUND22.md, "Elbow fit: no hand joints through Virtual
    // Desktop"). The legs, generated, stay a weak prior unless flagged tracked.
    const auto weightOf = [&](int calJoint, int j)
    {
        if (!valid(j))
        {
            return 0.f;
        }
        const bool leg = calJoint >= CalHipL;
        return conf * (!leg || (st.raw.flags[j] & POS_TRACKED) ? 1.f : GUESSED_WEIGHT);
    };
    bool any = false;
    for (int i = 0; i < CalJointCount; i++)
    {
        const int j   = joints[i];
        out.pos[i]    = st.world[j];
        out.weight[i] = weightOf(i, j);
        any           = any || out.weight[i] > 0.f;
    }
    // No hand joints (Virtual Desktop with controllers): the forearm's twist joint by the wrist instead.
    for (int side = 0; side < 2; side++)
    {
        const int j = wristTwist(side);
        if (out.weight[CalWristL + side] <= 0.f && valid(j))
        {
            out.pos[CalWristL + side]    = st.world[j];
            out.weight[CalWristL + side] = weightOf(CalWristL + side, j);
        }
    }
    return any;
}

const char* availabilityLine()
{
    const BackendStatus&         b          = backend;
    static constexpr const char* fidelity[] = {"fidelity unknown", "low fidelity", "high fidelity"};
    if (available())
    {
        const bool synth = vr_bodytrack_synth.value != 0.f;
        q_snprintf(availabilityBuf,
                   sizeof(availabilityBuf),
                   "Body Tracking Data: Available (%s, %s)",
                   synth           ? "synthetic"
                   : b.fullBodySet ? "full body"
                                   : "upper body",
                   fidelity[za::clamp(st.raw.fidelity, 0, 2)]);
    }
    else if (sourceLive())
    {
        q_snprintf(availabilityBuf, sizeof(availabilityBuf), "Body Tracking Data: Not available (tracking lost)");
    }
    else if (b.trackerCreated)
    {
        q_snprintf(availabilityBuf,
                   sizeof(availabilityBuf),
                   "Body Tracking Data: Not available (no data yet%s)",
                   b.error[0] ? ": see vr_bodytrack_status" : "");
    }
    else if (b.fbExtension && !b.systemSupports)
    {
        q_snprintf(availabilityBuf, sizeof(availabilityBuf), "Body Tracking Data: Not available (headset doesn't offer it)");
    }
    else
    {
        q_snprintf(availabilityBuf, sizeof(availabilityBuf), "Body Tracking Data: Not available (enable in Virtual Desktop)");
    }
    return availabilityBuf;
}

namespace
{

// vr_bodytrack_replay: a dump's frames (vr_bodytrack_dump's CSV), as the mock replays them.
struct ReplayRow
{
    bool      active{false};
    float     confidence{0.f};
    int       fidelity{0}, calibration{0};
    glm::vec3 pos[JointCount]{};
    unsigned  flags[JointCount]{};
    glm::vec3 base{0.f}, floor{0.f};
    float     yaw{0.f}, m2u{1.f};
    glm::vec3 head{0.f}, headAngles{0.f}, controller[2]{}, controllerAngles[2]{}; // [0] off, [1] main (world)
    bool      haveHeadAngles{false};
};
struct Replay
{
    za::Vector<ReplayRow> rows;
    char                  loaded[MAX_OSPATH]{}; // vr_bodytrack_replay's value they were read for
    int                   next{0};
};
Replay replay;

void loadReplay(const char* name)
{
    q_strlcpy(replay.loaded, name, sizeof(replay.loaded));
    replay.rows.clear();
    replay.next = 0;
    char path[MAX_OSPATH];
    q_snprintf(path, sizeof(path), "%s/%s", com_gamedir, name);
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        Con_Printf("vr_bodytrack_replay: can't read %s\n", path);
        return;
    }
    fseek(f, 0, SEEK_END);
    const long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    za::Vector<char> text(static_cast<za::SizeT>(za::max(0L, size)) + 1, '\0');
    const za::SizeT  got = fread(text.data(), 1, static_cast<za::SizeT>(za::max(0L, size)), f);
    fclose(f);
    text[got] = '\0';

    // Each line's fields (split in place), the header's names to their columns.
    za::Vector<char*> fields;
    const auto        split = [&](char*& at)
    {
        fields.clear();
        char* line = at;
        char* end  = ZA_STRCHR(line, '\n');
        at         = end ? end + 1 : line + ZA_STRLEN(line);
        if (end)
        {
            *end = '\0';
        }
        for (char* p = line;;)
        {
            fields.pushBack(p);
            char* comma = ZA_STRCHR(p, ',');
            if (!comma)
            {
                break;
            }
            *comma = '\0';
            p      = comma + 1;
        }
    };
    char* at = text.data();
    split(at);
    za::Vector<char*> header = fields;
    const auto        col    = [&](const char* name)
    {
        for (za::SizeT i = 0; i < header.size(); i++)
        {
            if (!ZA_STRCMP(header[i], name))
            {
                return static_cast<int>(i);
            }
        }
        return -1;
    };
    const auto xyzCol = [&](const char* name)
    {
        char n[64];
        q_snprintf(n, sizeof(n), "%s_x", name);
        return col(n);
    };
    const int cActive = col("active"), cConfidence = col("confidence"), cFidelity = col("fidelity"),
              cCalibration = col("calibration"), cM2u = col("m2u"), cYaw = col("turn_yaw"), cBase = col("base_x"),
              cFloor = col("floor_x"), cHead = xyzCol("head"), cOff = xyzCol("controller_off"),
              cMain = xyzCol("controller_main"), cOffAng = col("controller_off_pitch"),
              cMainAng = col("controller_main_pitch"), cHeadAng = col("head_pitch"), cRaw = col("raw0_flags");
    if (cActive < 0 || cM2u < 0 || cBase < 0 || cFloor < 0 || cHead < 0 || cOff < 0 || cMain < 0 || cOffAng < 0 ||
        cMainAng < 0 || cRaw < 0)
    {
        Con_Printf("vr_bodytrack_replay: %s is not a vr_bodytrack_dump CSV\n", path);
        return;
    }
    while (*at)
    {
        split(at);
        if (static_cast<int>(fields.size()) < cRaw + 4 * JointCount)
        {
            continue;
        }
        const auto num        = [&](int c) { return static_cast<float>(atof(fields[c])); };
        const auto vec        = [&](int c) { return glm::vec3{num(c), num(c + 1), num(c + 2)}; };
        ReplayRow& r          = replay.rows.emplaceBack();
        r.active              = atoi(fields[cActive]) != 0;
        r.confidence          = num(cConfidence);
        r.fidelity            = atoi(fields[cFidelity]);
        r.calibration         = atoi(fields[cCalibration]);
        r.m2u                 = za::max(1e-3f, num(cM2u));
        r.yaw                 = num(cYaw);
        r.base                = vec(cBase);
        r.floor               = vec(cFloor);
        r.head                = vec(cHead);
        r.controller[0]       = vec(cOff);
        r.controller[1]       = vec(cMain);
        r.controllerAngles[0] = vec(cOffAng);
        r.controllerAngles[1] = vec(cMainAng);
        r.haveHeadAngles      = cHeadAng >= 0;
        r.headAngles          = r.haveHeadAngles ? vec(cHeadAng) : glm::vec3{0.f};
        for (int j = 0; j < JointCount; j++)
        {
            r.flags[j] = static_cast<unsigned>(atoi(fields[cRaw + 4 * j]));
            r.pos[j]   = vec(cRaw + 4 * j + 1);
        }
    }
    Con_Printf("vr_bodytrack_replay: %d frames from %s\n", static_cast<int>(replay.rows.size()), path);
}

// A recorded world point back into the tracking space (place()'s and hands.cpp's mapping undone).
[[nodiscard]] glm::vec3 trackingOf(const ReplayRow& r, const glm::vec3& world)
{
    const glm::vec3 q = hands::rotateYaw(world - r.base, -r.yaw) / r.m2u;
    return glm::vec3{-q.y, q.z, -q.x} + r.floor; // (quakeFromTracking undone)
}

// Recorded Quake angles (the world's, the play space's turn in them) back into a tracking-space orientation.
[[nodiscard]] glm::quat trackingOrientation(const ReplayRow& r, const glm::vec3& angles)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(angles, fwd, right, up);
    const auto toTracking = [&](const glm::vec3& v)
    {
        const glm::vec3 q = hands::rotateYaw(v, -r.yaw);
        return glm::vec3{-q.y, q.z, -q.x};
    };
    const glm::vec3 z = -safeNormalize(toTracking(fwd), {0.f, 0.f, -1.f});
    const glm::vec3 y = safeNormalize(across(toTracking(up), z), {0.f, 1.f, 0.f});
    return glm::normalize(glm::quat_cast(glm::mat3{glm::cross(y, z), y, z}));
}

// The mock's frame from the replay's next row: the head, the controllers, the tracked joints.
void replayFrame(TrackingState& t)
{
    if (ZA_STRCMP(replay.loaded, vr_bodytrack_replay.string) != 0)
    {
        loadReplay(vr_bodytrack_replay.string);
    }
    if (replay.rows.empty())
    {
        return;
    }
    const ReplayRow& row = replay.rows[static_cast<za::SizeT>(replay.next) % replay.rows.size()];
    replay.next          = (replay.next + 1) % static_cast<int>(replay.rows.size());
    t.head.position      = trackingOf(row, row.head);
    t.head.valid         = true;
    if (row.haveHeadAngles)
    {
        t.head.orientation = trackingOrientation(row, row.headAngles);
    }
    for (int k = 0; k < 2; k++)
    {
        Pose& hand       = t.hands[k == 0 ? HAND_OFF : HAND_MAIN];
        hand.position    = trackingOf(row, row.controller[k]);
        hand.orientation = trackingOrientation(row, row.controllerAngles[k]);
        hand.valid       = true;
    }
    Raw raw;
    raw.active      = row.active;
    raw.confidence  = row.confidence;
    raw.fidelity    = row.fidelity;
    raw.calibration = row.calibration;
    for (int j = 0; j < JointCount; j++)
    {
        raw.pos[j]   = row.pos[j];
        raw.flags[j] = row.flags[j];
    }
    submit(raw);
}

// vr_bodytrack_restart_test, once a mock frame: a game start healthy (no restart), the button (the source restarts, the
// tracking comes back), a broken start (restarted once by itself, then fine), one never fixed
// (vr_bodytrack_auto_restart restarts, then it gives up), and the automatic restart off. Each step waits on its
// condition (TEST_STEP_FRAMES at most: FAIL "timed out"); ends on "bodytrack_restart_test: P passed, F failed".
constexpr int TEST_STEP_FRAMES = 72 * 30;

void testCheck(bool ok, const char* what)
{
    if (restartTest.tally.check(ok, "bodytrack_restart_test", what))
    {
        Con_Printf("bodytrack_restart_test: PASS %s\n", what);
    }
}

// A game start as the watch sees it: the watch from the beginning, no automatic restart yet.
void testStart(float broken, float allowed)
{
    Cvar_SetValueQuick(&vr_bodytrack_synth_broken, broken);
    Cvar_SetValueQuick(&vr_bodytrack_auto_restart, allowed);
    watch                  = Watch{};
    restarts.automatic     = 0;
    restartTest.doneBefore = restarts.done;
}

void testNext(int step)
{
    restartTest.step   = step;
    restartTest.frames = 0;
}

void testFinish()
{
    restartTest.tally.verdict("bodytrack_restart_test");
    Cvar_SetQuick(&vr_bodytrack_synth_broken, vr_bodytrack_synth_broken.default_string);
    Cvar_SetQuick(&vr_bodytrack_auto_restart, vr_bodytrack_auto_restart.default_string);
    restartTest.step = -1;
}

void testFrame()
{
    RestartTest& T = restartTest;
    if (T.step < 0)
    {
        return;
    }
    if (++T.frames > TEST_STEP_FRAMES)
    {
        testCheck(false, va("step %d timed out", T.step));
        testFinish();
        return;
    }
    const bool tracking = st.torso >= 0.99f;
    switch (T.step)
    {
        case 0: // set up: a healthy synthetic body, a game start
            Cvar_SetValueQuick(&vr_bodytrack, 1.f);
            Cvar_SetValueQuick(&vr_bodytrack_synth, 1.f);
            testStart(0.f, 2.f);
            testNext(1);
            break;
        case 1: // a healthy start: the watch over with no restart
            if (!watch.on && tracking)
            {
                testCheck(restarts.done == T.doneBefore && !watch.gaveUp, "a healthy start: no automatic restart");
                T.doneBefore = restarts.done;
                Cbuf_AddText("vr_bodytrack_restart\n"); // (the Body Tracking page's button)
                testNext(2);
            }
            break;
        case 2: // the button: taken by the source
            if (restarts.done > T.doneBefore)
            {
                testCheck(restarts.done == T.doneBefore + 1 && !ZA_STRCMP(restarts.last, "Restart Body Tracking"),
                          "Restart Body Tracking restarts the tracker");
                testNext(3);
            }
            break;
        case 3: // ... and the tracking comes back, the watch over with no automatic restart
            if (!watch.on && tracking)
            {
                testCheck(restarts.automatic == 0 && !watch.gaveUp, "tracking back after the restart, none automatic");
                testStart(1.f, 2.f); // a broken start that one restart fixes
                testNext(4);
            }
            break;
        case 4:
            if (!watch.on && restarts.automatic == 1 && vr_bodytrack_synth_broken.value == 0.f && tracking)
            {
                testCheck(restarts.done == T.doneBefore + 1 && !watch.gaveUp &&
                              !ZA_STRNCMP(restarts.last, "automatic: ", 11),
                          va("a broken start restarted once by itself, then fine (%s)", restarts.last));
                testStart(5.f, 2.f); // never fixed
                testNext(5);
            }
            break;
        case 5:
            if (watch.gaveUp)
            {
                testCheck(restarts.automatic == 2 && restarts.done == T.doneBefore + 2,
                          va("never fixed: %d automatic restarts, then it gives up", restarts.automatic));
                testStart(1.f, 0.f); // the automatic restart off
                testNext(6);
            }
            break;
        case 6:
            if (watch.gaveUp)
            {
                testCheck(restarts.automatic == 0 && restarts.done == T.doneBefore,
                          "vr_bodytrack_auto_restart 0: broken, no restart");
                testFinish();
            }
            break;
    }
}

void restartTest_f()
{
    if (!vr_backend.string[0] || ZA_STRCMP(vr_backend.string, "mock") != 0)
    {
        Con_Printf("vr_bodytrack_restart_test: the mock headset only (vr_backend mock)\n");
        return;
    }
    restartTest = RestartTest{};
    testNext(0);
}

void synthBody(TrackingState& t, bool under);

} // namespace

void synthesize(TrackingState& t)
{
    testFrame();
    // A restart asked (the button, the start-up watch): the synthetic body's broken starts one fewer.
    if (takeRestart() && vr_bodytrack_synth_broken.value > 0.f)
    {
        Cvar_SetValueQuick(&vr_bodytrack_synth_broken, vr_bodytrack_synth_broken.value - 1.f);
    }
    if (vr_bodytrack_replay.string[0])
    {
        replayFrame(t);
        return;
    }
    if (vr_bodytrack_synth.value == 0.f || vr_bodytrack_synth.value >= 2.f)
    {
        return; // (2: synthesizeUnderHead, after a take's poses)
    }
    synthBody(t, false);
}

void synthesizeUnderHead(TrackingState& t)
{
    const Backend* be = qvr::backend();
    if (vr_bodytrack_synth.value >= 2.f && !vr_bodytrack_replay.string[0] && be && ZA_STRCMP(be->name(), "mock") == 0)
    {
        synthBody(t, true);
    }
}

namespace
{

void synthBody(TrackingState& t, bool under)
{
    const double t0 = Sys_DoubleTime();
    // A body standing where the mock's head stands (its eyes at the head's height), facing -z: forward f, right r, up u.
    const glm::vec3 f{0.f, 0.f, -1.f}, r{1.f, 0.f, 0.f}, u{0.f, 1.f, 0.f};
    // liedown4: 2, the body hung under the head as it is, the head left where the take or the mock puts it
    // (vr_motion_play drives it): the head's own axes are the whole body's, standing's lengths (vr_height_calibration).
    // Lying face up, the body laid flat behind the head, as a tracker that reads it right would report it (Quest 3's
    // through Virtual Desktop: the lying solve's case with a tracked body, vr_prone_situp_test's "tracked" steps).
    const glm::quat hang = under ? t.head.orientation : glm::quat{1.f, 0.f, 0.f, 0.f};
    const float     eye  = za::max(1.f, under ? vr_height_calibration.value : t.head.position.y);
    glm::vec3       floor{t.head.position.x, 0.f, t.head.position.z};
    const float     scale  = units::bodyScale();
    const float     eyeFwd = vr_body_eye_forward.value * scale, eyeUp = vr_body_eye_up.value * scale;
    const float     hipH = 0.52f * eye, neckLen = 0.06f * eye;
    const float     spineLen = eye - hipH - neckLen - eyeUp; // the eyes at `eye` standing upright

    const glm::quat tilt  = hang * glm::angleAxis(glm::radians(vr_bodytrack_synth_roll.value), glm::cross(u, r)) *
                            glm::angleAxis(glm::radians(vr_bodytrack_synth_pitch.value), glm::cross(u, f));
    const glm::quat chest = tilt * glm::angleAxis(glm::radians(vr_bodytrack_synth_twist.value), u);
    const glm::quat head  = chest * glm::angleAxis(glm::radians(vr_bodytrack_synth_neck.value), glm::cross(u, f));

    Raw raw;
    raw.active      = vr_bodytrack_synth_active.value != 0.f;
    raw.confidence  = vr_bodytrack_synth_confidence.value;
    raw.fidelity    = 2;
    raw.calibration = 1;
    const auto set  = [&](int j, const glm::vec3& p, bool trackedJoint)
    {
        raw.pos[j] = p;
        // (Virtual Desktop flags only the head tracked, every other joint valid: vr_bodytrack_synth_tracked 0.)
        const bool seen = trackedJoint && (j == Head || vr_bodytrack_synth_tracked.value != 0.f);
        raw.flags[j]    = raw.active ? POS_VALID | ROT_VALID | (seen ? POS_TRACKED | ROT_TRACKED : 0u) : 0u;
    };

    const glm::vec3 up = tilt * u;
    // (Under the head: the neck under the eyes by the head's own offsets, the hips the spine's length down the body.)
    const glm::vec3 hips = under ? t.head.position - head * (f * eyeFwd + u * eyeUp) - head * (u * neckLen) - up * spineLen
                                 : floor + u * (hipH - za::max(0.f, vr_bodytrack_synth_crouch.value));
    if (under)
    {
        floor = hips - hang * (u * hipH); // (the standing floor in the body's frame: the generated legs reach it)
    }
    set(Hips, hips, true);
    set(SpineLower, hips + up * (0.15f * spineLen), true);
    set(SpineMiddle, hips + up * (0.35f * spineLen), true);
    set(SpineUpper, hips + up * (0.6f * spineLen), true);
    set(Chest, hips + up * (0.8f * spineLen), true);
    const glm::vec3 neck = hips + up * spineLen;
    set(Neck, neck, true);
    const glm::vec3 top = neck + head * (u * neckLen);
    set(Head, top + head * (u * 0.05f * eye), true);
    if (!under)
    {
        const glm::vec3 eyes = top + head * (f * eyeFwd + u * eyeUp);
        t.head.position      = eyes;
        t.head.orientation   = head * t.head.orientation;
    }

    // The arms, as Meta's are: its own skeleton (vr_bodytrack_synth_shoulders, _upper_arm, _forearm times this body's
    // proportions: wider shoulders, longer arms than the avatar's), the shoulders off ours
    // (vr_bodytrack_synth_shoulder_forward), the wrists where it puts them: vr_bodytrack_synth_wrist cm behind the
    // controller's grip (vr_bodytrack_synth_wrist_from 1), or behind the avatar's last posed wrists (0: with the other
    // settings at 1 and 0, a self-check only), along the controller; the elbows by its own bones, bent towards the pole.
    const float out      = za::clamp(vr_bodytrack_synth_elbows.value, 0.f, 1.f);
    const bool  fromGrip = vr_bodytrack_synth_wrist_from.value != 0.f;
    for (int side = 0; side < 2; side++)
    {
        const float     sgn       = side == 0 ? -1.f : 1.f;
        const float     halfWidth = 0.11f * eye * za::max(0.1f, vr_bodytrack_synth_shoulders.value);
        const glm::vec3 shoulder  = hips + up * (0.8f * spineLen) +
                                    chest * (r * (sgn * halfWidth) + u * (0.03f * eye) +
                                             f * vr_bodytrack_synth_shoulder_forward.value);
        set(armUpper(side), shoulder, true);
        const Pose& hand = t.hands[side == 0 ? HAND_OFF : HAND_MAIN];
        glm::vec3   w    = hand.valid ? hand.position : shoulder - u * (0.3f * eye);
        if (!fromGrip && hand.valid && st.havePosedWrist && st.m2u > 0.f)
        {
            const glm::vec3 q = hands::rotateYaw((st.posedWrist[side] - st.placeBase) / st.m2u, -st.placeYaw);
            w                 = glm::vec3{-q.y, q.z, -q.x} + st.placeFloor; // (quakeFromTracking undone)
        }
        if (hand.valid && vr_bodytrack_synth_wrist.value != 0.f)
        {
            w += hand.orientation * glm::vec3{0.f, 0.f, vr_bodytrack_synth_wrist.value * 0.01f}; // (behind: +z)
        }
        set(wrist(side), w, true);
        const glm::vec3 pole = glm::mix(-u - f * 0.3f, chest * (r * sgn) - u * 0.2f, out) +
                               chest * (u * vr_bodytrack_synth_elbows_up.value);
        set(armLower(side),
            twoBone(shoulder,
                    w,
                    0.175f * eye * za::max(0.1f, vr_bodytrack_synth_upper_arm.value),
                    0.16f * eye * za::max(0.1f, vr_bodytrack_synth_forearm.value),
                    pole),
            true);
        // The forearm's twist joint a little short of the wrist (as Meta's: 23 of the forearm's 25 cm in his capture).
        set(wristTwist(side), glm::mix(raw.pos[armLower(side)], w, 0.92f), true);
        if (vr_bodytrack_synth_hands.value == 0.f)
        {
            raw.flags[wrist(side)] = 0u; // (as Virtual Desktop sends them with controllers: no hand joints)
        }

        // The legs (generated: valid, not tracked): the feet under the hips, the knees forward, turned out.
        // (Under the head: in the body's frame, the head's.)
        const glm::vec3 hip      = hips + hang * (r * (sgn * 0.055f * eye) - u * (0.03f * eye));
        const glm::vec3 ankleAt  = floor + hang * (r * (sgn * 0.07f * eye) + u * (0.045f * eye));
        const glm::vec3 kneePole = hang * (glm::angleAxis(glm::radians(-sgn * vr_bodytrack_synth_knees.value), u) * f);
        set(upperLeg(side), hip, false);
        set(lowerLeg(side), twoBone(hip, ankleAt, 0.245f * eye, 0.245f * eye, kneePole), false);
        set(ankle(side), ankleAt, false);
        set(side == 0 ? BallL : BallR, ankleAt + hang * (f * (0.08f * eye) - u * (0.035f * eye)), false);
    }
    if (vr_bodytrack_synth_broken.value > 0.f)
    {
        // A broken start (as a wrong calibration gives): the whole skeleton half a metre down, the head under the
        // headset, the feet under the floor.
        for (glm::vec3& p : raw.pos)
        {
            p.y -= 0.5f;
        }
    }
    submit(raw);
    st.placeSeconds += Sys_DoubleTime() - t0;
}

} // namespace

void registerCommands()
{
    slimelegs::init();
    Cmd_AddCommand("vr_bodytrack_status", bodytrackStatus_f);
    Cmd_AddCommand("vr_bodytrack_stats", stats_f);
    Cmd_AddCommand("vr_bodytrack_dump", dump_f);
    Cmd_AddCommand("vr_bodytrack_restart", restart_f);
    Cmd_AddCommand("vr_bodytrack_restart_test", restartTest_f);
}

} // namespace qvr::bodytrack
