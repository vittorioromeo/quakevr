// vr_meleeaudit.cpp -- the melee audit's logger (vr_meleeaudit.hpp): reads the armed humanoids' acts and drawn
// weapons, writes "MA|" lines; changes nothing in the game. Its vr_unarmedtell_test ("meleeunarmed") times the
// humanoids' punches and shoves against the unarmed attacks' phase multipliers, which it sets while it runs.

#include "vr_meleeaudit.hpp"
#include "vr_agpose.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "quakedef.h"
#include "vr_agarms.hpp"
#include "vr_backend.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "vr_held.hpp"
#include "vr_hitreact.hpp"
#include "vr_meleetell.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_tunables_api.hpp"
#include "tunables/vr_tunables_misc_u.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_geom.hpp"

namespace qvr::meleeaudit
{
namespace
{
struct State
{
    int       logMode = 0;     // vr_meleeaudit_log's: 0 off, 1 the armed humanoids' lines
    bool      trail   = false; // vr_meleeaudit_trail's: each armed humanoid's blade tip leaves a trail
    glm::vec3 tipWas[256]{};   // ... each one's tip the frame before (by edict number)
    int       tipFrame[256]{}; // ... and that frame (host_framecount)
    double    shotEvery = 0.0; // vr_meleeaudit_shots's period (game seconds; 0 none)
    double    shotNext  = 0.0;
    int       shotCount = 0;
};
State st; // seat-shared: a debug log of the server's armed humanoids (one game, one log), not a seat's view

// ---- The arms' motion (meleesmooth): vr_armjitter_log, vr_armjitter_test ----
constexpr int   ajEnts = 16;
constexpr int   ajBins = 64;    // the histogram's bins (0.05 units each: to 3.2)
constexpr float ajBin  = 0.05f; // units at 72 Hz
// The test's bounds, the wrist's and the tip's (the tip carries the weapon's turn too): the change of step a frame,
constexpr float ajRmsMost[2] = {0.10f, 0.13f}; // ... rms (after: 0.06-0.08, 0.09-0.11; the old ways 0.12-0.17, 0.14-0.16),
constexpr float ajP99Most[2] = {0.40f, 0.60f}; // ... 99 of 100 frames under this (after 0.20-0.25, 0.40-0.45; old 0.50-0.75),
constexpr float       ajMaxMost = 0.9f;        // ... none over this (units at 72 Hz, the humanoid's own space)
constexpr const char* ajName    = "armjitter_test";

struct ArmTrack
{
    int       ent{0};
    int       n{0};       // samples in a row (drawn on consecutive frames, moving, not striking)
    int       frame{-1};  // host_framecount of the last
    double    t[2]{};     // the last two samples' times
    glm::vec3 wrist[2]{}; // ... its wrist and tip then (model space)
    glm::vec3 tip[2]{};
    glm::vec3 origin{0.f};
};

struct ArmJitter
{
    bool     log{false};
    bool     test{false};
    double   testEnds{0.0};
    ArmTrack track[ajEnts];
    int      n{0};
    double   sum2[2]{};         // the wrist's, the tip's squared second differences
    float    most[2]{};         // ... the most
    int      hist[2][ajBins]{}; // ... their counts by size
};
ArmJitter aj; // seat-shared: a debug measure of the humanoids as the first seat drew them

// vr_swingdrawn_cam (ROUND28 "swings5"): the mock's two eyes close on one humanoid's right hand over a window of the
// client's clock, an eyeshot each drawn frame of it (the left eye from its front, the right from its right side).
struct HandCam
{
    int    ent{0};
    double from{0.0}, to{0.0};
    float  dist{22.f};
};
constexpr int handCamMost = 8;
struct HandCams
{
    HandCam win[handCamMost];
    int     n{0};
    bool    on{false}; // the eyes are the cameras now
};
HandCams handCams; // seat-shared: a picture aid of the mock headset's own eyes

void handCam(const ArmsDrawn& a)
{
    for (int i = 0; i < handCams.n; i++)
    {
        const HandCam& w = handCams.win[i];
        // (the eyes take a camera set this frame on the next: placed from two frames before the window)
        if (w.ent != a.ent || cl.time < w.from - 0.03 || cl.time > w.to + 1e-4)
        {
            continue;
        }
        const float     yaw = a.yawDeg * (3.14159265f / 180.f);
        const glm::vec3 fw{za::cos(yaw), za::sin(yaw), 0.f}, left{-za::sin(yaw), za::cos(yaw), 0.f}, up{0.f, 0.f, 1.f};
        const auto world = [&](const glm::vec3& m) { return a.origin + (fw * m.x + left * m.y + up * m.z) * a.scale; };
        const glm::vec3 wrist = world(a.wrist), grip = world(a.grip), elbow = world(a.elbow);
        // (the left eye across the plane of the forearm and the weapon wanted, where the wrist's bend shows; the right
        // eye in that plane, square to the forearm; each from the side away from the chest. The same for any way of
        // placing the hand: the elbow, the wrist and the weapon wanted do not depend on it.)
        const glm::vec3 fore = wrist - elbow, aim = world(a.targetTip) - world(a.target), out = wrist - world(a.chest);
        glm::vec3       dirs[2];
        dirs[0] = glm::cross(fore, aim);
        if (glm::dot(dirs[0], dirs[0]) < 1e-4f)
        {
            dirs[0] = glm::cross(fore, up);
        }
        dirs[1] = glm::cross(dirs[0], fore);
        glm::vec3 at[2];
        float     pitch[2], yaws[2];
        for (int k = 0; k < 2; k++)
        {
            const float len = glm::length(dirs[k]);
            dirs[k]         = len > 1e-4f ? dirs[k] / len : fw;
            if (glm::dot(dirs[k], out) < 0.f)
            {
                dirs[k] = -dirs[k];
            }
            at[k]    = wrist + dirs[k] * w.dist;
            pitch[k] = za::asin(za::clamp(dirs[k].z, -1.f, 1.f)) * (180.f / 3.14159265f);
            yaws[k]  = za::atan2(-dirs[k].y, -dirs[k].x) * (180.f / 3.14159265f);
        }
        setMockEyeCameras(true, at, pitch, yaws);
        handCams.on = true;
        if (cl.time >= w.from - 1e-4 && vr_eyeshot.value <= 0.f)
        {
            Cvar_SetQuick(&vr_eyeshot, "1");
            Con_Printf("SWC|%.5f|%d|%d|%.3f %.3f %.3f|%.3f %.3f %.3f|%.3f %.3f %.3f|%.1f\n",
                       cl.time,
                       host_framecount,
                       a.ent,
                       static_cast<double>(wrist.x),
                       static_cast<double>(wrist.y),
                       static_cast<double>(wrist.z),
                       static_cast<double>(grip.x),
                       static_cast<double>(grip.y),
                       static_cast<double>(grip.z),
                       static_cast<double>(elbow.x),
                       static_cast<double>(elbow.y),
                       static_cast<double>(elbow.z),
                       static_cast<double>(a.why[4]));
        }
        return;
    }
}

// (no window is open any more: the eyes back in the head)
void handCamFrame()
{
    if (!handCams.on)
    {
        return;
    }
    for (int i = 0; i < handCams.n; i++)
    {
        if (cl.time >= handCams.win[i].from - 0.03 && cl.time <= handCams.win[i].to + 0.03)
        {
            return;
        }
    }
    setMockEyeCameras(false);
    handCams.on = false;
}

void handCam_f()
{
    if (Cmd_Argc() < 4)
    {
        handCams.n = 0;
        Con_Printf("vr_swingdrawn_cam <entity> <from> <to> [<distance>]: none now\n");
        return;
    }
    if (handCams.n >= handCamMost)
    {
        Con_Printf("vr_swingdrawn_cam: %d windows at most\n", handCamMost);
        return;
    }
    HandCam& w = handCams.win[handCams.n++];
    w.ent      = Q_atoi(Cmd_Argv(1));
    w.from     = static_cast<double>(Q_atof(Cmd_Argv(2)));
    w.to       = static_cast<double>(Q_atof(Cmd_Argv(3)));
    w.dist     = Cmd_Argc() >= 5 ? za::clamp(Q_atof(Cmd_Argv(4)), 8.f, 200.f) : 22.f;
}

void armLog_f()
{
    if (Cmd_Argc() >= 2)
    {
        aj.log = Q_atoi(Cmd_Argv(1)) != 0;
    }
    Con_Printf("vr_armjitter_log %d\n", aj.log ? 1 : 0);
}

void armTest_f()
{
    const bool keep = aj.log;
    aj              = ArmJitter{};
    aj.log          = keep;
    aj.test         = true;
    aj.testEnds     = cl.time + (Cmd_Argc() >= 2 ? Q_atof(Cmd_Argv(1)) : 6.0);
}

[[nodiscard]] float ajShare(int which, float share)
{
    int total = 0;
    for (int i = 0; i < ajBins; i++)
    {
        total += aj.hist[which][i];
    }
    int seen = 0;
    for (int i = 0; i < ajBins; i++)
    {
        seen += aj.hist[which][i];
        if (static_cast<float>(seen) >= share * static_cast<float>(total))
        {
            return static_cast<float>(i + 1) * ajBin;
        }
    }
    return static_cast<float>(ajBins) * ajBin;
}

void armTestEnd()
{
    aj.test = false;
    testkit::Tally tally;
    const char*    names[2] = {"wrist", "tip"};
    tally.check(aj.n >= 100, ajName, "fewer than 100 frames of a moving armed humanoid measured");
    for (int w = 0; w < 2; w++)
    {
        const float rms = aj.n > 0 ? static_cast<float>(za::sqrt(aj.sum2[w] / static_cast<double>(aj.n))) : 0.f;
        const float p99 = ajShare(w, 0.99f);
        Con_Printf("armjitter: %s: %d frames, change of step a frame rms %.3f, p50 %.2f, p99 %.2f, most %.2f (units at 72 Hz)\n",
                   names[w],
                   aj.n,
                   static_cast<double>(rms),
                   static_cast<double>(ajShare(w, 0.5f)),
                   static_cast<double>(p99),
                   static_cast<double>(aj.most[w]));
        tally.check(rms <= ajRmsMost[w],
                    ajName,
                    va("the %s's change of step a frame, rms, over %.2f", names[w], static_cast<double>(ajRmsMost[w])));
        tally.check(p99 <= ajP99Most[w],
                    ajName,
                    va("the %s's change of step a frame, 99 of 100, over %.2f", names[w], static_cast<double>(ajP99Most[w])));
        tally.check(aj.most[w] <= ajMaxMost,
                    ajName,
                    va("the %s's change of step a frame, most, over %.2f", names[w], static_cast<double>(ajMaxMost)));
    }
    tally.verdict(ajName);
}

void armMeasure(const ArmsDrawn& a)
{
    ArmTrack* tr = nullptr;
    for (ArmTrack& x : aj.track)
    {
        if (x.ent == a.ent)
        {
            tr = &x;
            break;
        }
        if (!tr && x.ent == 0)
        {
            tr = &x;
        }
    }
    if (!tr)
    {
        return;
    }
    const bool   next = tr->ent == a.ent && tr->frame == host_framecount - 1 && cl.time > tr->t[1];
    const double dt   = next ? cl.time - tr->t[1] : 0.0;
    const bool moving = next && glm::length(a.origin - tr->origin) > static_cast<float>(dt) * 40.f; // (units a second)
    if (!next || !moving || a.striking)
    {
        tr->n = 0;
    }
    if (tr->n >= 2)
    {
        // (the second difference at uneven steps, as units at 72 Hz: the acceleration times a 72 Hz frame squared)
        const double    dt0 = tr->t[1] - tr->t[0];
        const float     k   = static_cast<float>((1.0 / 72.0) * (1.0 / 72.0) / (0.5 * (dt + dt0)));
        const float     f1 = static_cast<float>(dt), f0 = static_cast<float>(dt0);
        const glm::vec3 d[2] = {((a.wrist - tr->wrist[1]) / f1 - (tr->wrist[1] - tr->wrist[0]) / f0) * k,
                                ((a.tip - tr->tip[1]) / f1 - (tr->tip[1] - tr->tip[0]) / f0) * k};
        aj.n++;
        for (int w = 0; w < 2; w++)
        {
            const float l = glm::length(d[w]);
            aj.sum2[w] += static_cast<double>(l) * static_cast<double>(l);
            aj.most[w] = za::max(aj.most[w], l);
            aj.hist[w][za::clamp(static_cast<int>(l / ajBin), 0, ajBins - 1)]++;
        }
    }
    tr->ent      = a.ent;
    tr->frame    = host_framecount;
    tr->t[0]     = tr->t[1];
    tr->wrist[0] = tr->wrist[1];
    tr->tip[0]   = tr->tip[1];
    tr->t[1]     = cl.time;
    tr->wrist[1] = a.wrist;
    tr->tip[1]   = a.tip;
    tr->origin   = a.origin;
    tr->n++;
}

void log_f()
{
    if (Cmd_Argc() >= 2)
    {
        st.logMode = Q_atoi(Cmd_Argv(1));
    }
    Con_Printf("vr_meleeaudit_log %d\n", st.logMode);
}

// vr_meleeaudit_shots <seconds>: a screenshot (jpg) every that many game seconds while logging, each named in a
// "MASHOT|<time>|<n>" line, saved as screenshots/meleeaudit_<n>.jpg (n from 0); 0 stops (and puts the default
// cl_screenshotname back).
void shots_f()
{
    if (Cmd_Argc() >= 2)
    {
        st.shotEvery = Q_atof(Cmd_Argv(1));
        st.shotNext  = 0.0;
        if (st.shotEvery <= 0.0)
        {
            Cbuf_InsertText("cl_screenshotname screenshots/%map%_%date%_%time%\n");
        }
    }
    Con_Printf("vr_meleeaudit_shots %g\n", st.shotEvery);
}

// Point `p`'s distance from segment a..b.
[[nodiscard]] float pointSegment(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 ab  = b - a;
    const float     len = glm::dot(ab, ab);
    const float     t   = len > 0.f ? za::clamp(glm::dot(p - a, ab) / len, 0.f, 1.f) : 0.f;
    return glm::distance(p, a + ab * t);
}

// The gap (units) between the blade a..b and the player's box taken as an upright capsule (radius 16, its height).
[[nodiscard]] float gapToPlayer(const glm::vec3& a, const glm::vec3& b, const edict_t* player)
{
    const glm::vec3 o    = geom::vec(player->v.origin);
    const glm::vec3 low  = o + glm::vec3{0.f, 0.f, player->v.mins[2] + 16.f};
    const glm::vec3 high = o + glm::vec3{0.f, 0.f, player->v.maxs[2] - 16.f};
    float           best = 1e9f;
    for (int i = 0; i <= 16; i++)
    {
        const glm::vec3 p = a + (b - a) * (static_cast<float>(i) / 16.f);
        best              = za::min(best, pointSegment(p, low, high));
    }
    return best - 16.f;
}

// ---- vr_unarmedtell_test (ROUND28 "meleeunarmed"): the unarmed attacks' phase multipliers in a running game ----
// Scene unarmed_phases: a fist grunt at you (god), vr_agrunt_shove 2 so it shoves you too. Each punch and shove of a
// humanoid, from its start:
//  - probed: the game's own length of the act (QC VR_AGP_Length) with every multiplier at 1, then with each at 2
//    alone. Each makes the act longer by its own phase, the four phases are the whole act, and the act's length at
//    the stage's multipliers is each phase times its own;
//  - watched: its blow (vr_ag_act_hit) lands at the stage's wind-up and strike, and the act ends at its length (its
//    think's next tenth of a second).
// Stage 0 runs the multipliers at 1, stage 1 Wind-Up 2, Strike 2, Follow-Through 0.5, Recovery 2 (the blow twice as
// late). Each stage needs 3 punches and a shove. Ends `unarmedtell_test: N passed, M failed`.
constexpr int         utPhases             = meleetell::NumUnarmedMuls;
constexpr float       utStage[2][utPhases] = {{1.f, 1.f, 1.f, 1.f}, {2.f, 2.f, 0.5f, 2.f}};
constexpr float       utPunch = 1.f, utShove = 4.f; // QC VR_AGP_PUNCH, VR_AGP_SHOVE
constexpr int         utPunchesNeeded = 3, utShovesNeeded = 1;
constexpr double      utStageTime = 90.0; // game seconds a stage may take
constexpr int         utTracked   = 8;
constexpr const char* utName      = "unarmedtell_test";

struct UnarmedAct
{
    int   num    = 0;     // its humanoid's edict (0: a free slot)
    float seenAt = -1.f;  // the last act of it looked at (its vr_ag_act_at)
    bool  active = false; // that act is being watched
    bool  shove  = false;
    bool  blow   = false;    // its blow seen
    float phase[utPhases]{}; // its phases' lengths with every multiplier at 1 (s)
    float length = 0.f;      // its length at the stage's multipliers
    float blowAt = 0.f;      // ... and its blow, from its start
};
struct UnarmedTest
{
    bool           on        = false;
    int            stage     = 0;
    double         stageEnds = 0.0;
    int            punches = 0, shoves = 0; // this stage's, watched to their end
    float          kept[utPhases]{};
    UnarmedAct     acts[utTracked];
    testkit::Tally t;
};
UnarmedTest ut; // seat-shared: one test of the server's humanoids

[[nodiscard]] const Tunable& utTunable(int phase)
{
    const Tunable* t[utPhases] = {&vr_unarmed_tell_mul_windup,
                                  &vr_unarmed_tell_mul_strike,
                                  &vr_unarmed_tell_mul_follow,
                                  &vr_unarmed_tell_mul_recover};
    return *t[phase];
}

void utSet(const float m[utPhases]) // (a development build's live values)
{
    for (int p = 0; p < utPhases; p++)
    {
        tunableSet(tunableIndex(utTunable(p).name), va("%g", static_cast<double>(m[p])));
    }
}

void utFinish()
{
    utSet(ut.kept);
    ut.on = false;
    ut.t.verdict(utName);
}

// The game's length of humanoid `e`'s act now (QC VR_AGP_Length), the multipliers `m`
[[nodiscard]] float utLength(edict_t* e, func_t fn, const float m[utPhases])
{
    utSet(m);
    pr_global_struct->time = static_cast<float>(qcvm->time);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    PR_ExecuteProgram(fn);
    return G_FLOAT(OFS_RETURN);
}

void utProbe(edict_t* e, func_t fn, UnarmedAct& a, float kind)
{
    const float one[utPhases] = {1.f, 1.f, 1.f, 1.f};
    const float base          = utLength(e, fn, one);
    float       sum           = 0.f;
    bool        each          = true;
    for (int p = 0; p < utPhases; p++)
    {
        float m[utPhases] = {1.f, 1.f, 1.f, 1.f};
        m[p]              = 2.f;
        a.phase[p]        = utLength(e, fn, m) - base;
        sum += a.phase[p];
        each = each && a.phase[p] > 0.001f;
    }
    // (a punch's blow at 0.8 of its strike: the strike to it four times its follow-through)
    const bool split = a.shove ||
                       za::fabs(a.phase[meleetell::UnarmedStrike] - 4.f * a.phase[meleetell::UnarmedFollow]) < 1e-4f;
    char       what[32];
    q_snprintf(what, sizeof(what), a.shove ? "shove" : "punch (kind %g)", static_cast<double>(kind));
    ut.t.check(each && split && za::fabs(sum - base) < 1e-4f,
               utName,
               va("a %s: each multiplier at 2 makes the act longer by its own phase, the four the whole act (%.3f + %.3f + "
                  "%.3f + %.3f = %.3f s, the act %.3f s)",
                  what,
                  a.phase[0],
                  a.phase[1],
                  a.phase[2],
                  a.phase[3],
                  sum,
                  base));
    const float* m = utStage[ut.stage];
    a.length       = utLength(e, fn, m);
    a.blowAt       = m[0] * a.phase[0] + m[1] * a.phase[1];
    float want     = 0.f;
    for (int p = 0; p < utPhases; p++)
    {
        want += m[p] * a.phase[p];
    }
    ut.t.check(za::fabs(a.length - want) < 1e-4f,
               utName,
               va("stage %d, a %s: the act's length each phase times its multiplier (%.3f s, %.3f wanted)",
                  ut.stage,
                  what,
                  a.length,
                  want));
    Con_Printf("%s: stage %d, a %s: phases %.3f %.3f %.3f %.3f s, the act %.3f s, its blow at %.3f s\n",
               utName,
               ut.stage,
               what,
               a.phase[0],
               a.phase[1],
               a.phase[2],
               a.phase[3],
               a.length,
               a.blowAt);
}

void utFrame()
{
    if (!sv.active || cls.state != ca_connected)
    {
        ut.t.check(false, utName, "the game ended under the test");
        utFinish();
        return;
    }
    const progs::ServerVm      vm;
    const progs::FieldOffsets& f  = progs::fields();
    const func_t               fn = progs::findFunction("VR_AGP_Length");
    if (!fn || f.vr_ag_act < 0 || f.vr_ag_act_at < 0 || f.vr_ag_act_hit < 0)
    {
        ut.t.check(false, utName, "no VR_AGP_Length or act fields in this game");
        utFinish();
        return;
    }
    const float now = static_cast<float>(qcvm->time);
    for (int i = 2; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || e->v.health <= 0.f)
        {
            continue;
        }
        const float act = progs::fieldFloat(e, f.vr_ag_act);
        const float at  = progs::fieldFloatOr(e, f.vr_ag_act_at, 0.f);
        UnarmedAct* a   = nullptr;
        for (UnarmedAct& s : ut.acts)
        {
            a = s.num == i ? &s : a;
        }
        const bool unarmed = act == utPunch || act == utShove;
        if (a && a->active && (!unarmed || at != a->seenAt))
        {
            // The watched act over: at its length, or the tenth of a second of its think after it
            a->active     = false;
            const float s = now - a->seenAt;
            const char* w = a->shove ? "shove" : "punch";
            if (s < a->length - 0.05f)
            {
                Con_Printf("%s: a %s broken off %.3f s in (not counted)\n", utName, w, s);
            }
            else
            {
                ut.t.check(a->blow, utName, va("stage %d, a %s: its blow seen", ut.stage, w));
                ut.t.check(s >= a->length - 0.002f && s <= a->length + 0.135f,
                           utName,
                           va("stage %d, a %s: over %.3f s after its start (its length %.3f s)", ut.stage, w, s, a->length));
                (a->shove ? ut.shoves : ut.punches)++;
            }
        }
        if (unarmed && now - at <= 0.03f && (!a || at != a->seenAt))
        {
            for (UnarmedAct& s : ut.acts)
            {
                a = !a && s.num == 0 ? &s : a;
            }
            if (!a)
            {
                continue; // (more humanoids than the test follows)
            }
            *a        = UnarmedAct{};
            a->num    = i;
            a->seenAt = at;
            a->active = true;
            a->shove  = act == utShove;
            utProbe(e, fn, *a, progs::fieldFloatOr(e, f.vr_ag_act_kind, 0.f)); // (leaves the stage's multipliers set)
        }
        if (a && a->active && !a->blow && progs::fieldFloat(e, f.vr_ag_act_hit) != 0.f)
        {
            a->blow       = true;
            const float s = now - a->seenAt;
            ut.t.check(s >= a->blowAt - 0.002f && s <= a->blowAt + 0.04f,
                       utName,
                       va("stage %d, a %s: its blow %.3f s after its start (%.3f s by its wind-up and strike)",
                          ut.stage,
                          a->shove ? "shove" : "punch",
                          s,
                          a->blowAt));
        }
    }
    const bool enough = ut.punches >= utPunchesNeeded && ut.shoves >= utShovesNeeded;
    if (!enough && qcvm->time < ut.stageEnds)
    {
        return;
    }
    ut.t.check(enough,
               utName,
               va("stage %d: %d punches and %d shove watched to their end in %.0f s (%d, %d seen)",
                  ut.stage,
                  utPunchesNeeded,
                  utShovesNeeded,
                  utStageTime,
                  ut.punches,
                  ut.shoves));
    if (!enough || ut.stage == 1)
    {
        utFinish();
        return;
    }
    ut.stage   = 1;
    ut.punches = ut.shoves = 0;
    ut.stageEnds           = qcvm->time + utStageTime;
    for (UnarmedAct& s : ut.acts)
    {
        s.active = false; // (begun at the first stage's multipliers: not watched on)
    }
    utSet(utStage[1]);
}

void unarmedTest_f()
{
    if (ut.on)
    {
        return;
    }
    if (!sv.active || tunableIndex(utTunable(0).name) < 0)
    {
        Con_Printf("%s: needs a running game and a development build (the tunables live)\n", utName);
        testkit::Tally none;
        none.check(false);
        none.verdict(utName);
        return;
    }
    ut    = UnarmedTest{};
    ut.on = true;
    for (int p = 0; p < utPhases; p++)
    {
        ut.kept[p] = utTunable(p).value;
    }
    {
        const progs::ServerVm vm;
        ut.stageEnds = qcvm->time + utStageTime;
    }
    utSet(utStage[0]);
}
} // namespace

// vr_meleeaudit_trail 0|1: each armed humanoid's blade tip leaves a short trail (scene meleeswings: the arc's shape
// and speed: dots spaced by its speed).
void trail_f()
{
    if (Cmd_Argc() > 1)
    {
        st.trail = Q_atoi(Cmd_Argv(1)) != 0;
    }
    Con_Printf("vr_meleeaudit_trail %d\n", st.trail ? 1 : 0);
}

void init()
{
    Cmd_AddCommand("vr_meleeaudit_trail", trail_f);
    Cmd_AddCommand("vr_meleeaudit_log", log_f);
    Cmd_AddCommand("vr_meleeaudit_shots", shots_f);
    Cmd_AddCommand("vr_unarmedtell_test", unarmedTest_f);
    Cmd_AddCommand("vr_armjitter_log", armLog_f);
    Cmd_AddCommand("vr_armjitter_test", armTest_f);
    // vr_swingdrawn_cam <entity> <from> <to> [<distance>]: over that window of the client's clock (seconds) the mock
    // headset's eyes are drawn close on that armed humanoid's right hand (the left eye from its front, the right eye
    // from its right side, `distance` units off, 22) and each frame is written as an eyeshot, with an `SWC|` line (its
    // time, frame, the wrist, grip and elbow in the world, the wrist's turn past its most). Up to 8 windows; alone:
    // none. Misc/quakevr/meleeaudit/wriststrip.py makes the old-against-new strip (ROUND28 "swings5").
    Cmd_AddCommand("vr_swingdrawn_cam", handCam_f);
#ifndef QVR_NO_TESTS
    // vr_armjitter_old <bits>: the old ways for a before and after (agarms::setOldWays: 1 the elbow, 2 the turn out,
    // 4 the anchor, 8 the turn out's rate, 16 the waist at its origin; 31 all of meleesmooth's; 32 a strike's hands
    // eased and its wrist turned back as before swings4; 64 its wrist turned back alone; 0 as shipped). Not kept: a
    // comparison's aid.
    Cmd_AddCommand("vr_armjitter_old",
                   []()
    {
        if (Cmd_Argc() >= 2)
        {
            agarms::setOldWays(Q_atoi(Cmd_Argv(1)));
        }
        Con_Printf("vr_armjitter_old %d\n", agarms::oldWays());
    });
    // vr_swingpath_old 0|1: a swing's weapon between its keys as it was (the keys' numbers mixed on the swing: the
    // path left the plane of the two posed poses) for a before and after (ROUND28 "swings"). Not kept.
    Cmd_AddCommand("vr_swingpath_old",
                   []()
    {
        if (Cmd_Argc() >= 2)
        {
            agpose::setSwingOld(Q_atoi(Cmd_Argv(1)) != 0);
        }
        Con_Printf("vr_swingpath_old %d\n", agpose::swingOld() ? 1 : 0);
    });
    // vr_swingpath_cost [frames] [n]: what the straight way costs the server: the pose builtin's time a server frame
    // and, of it, the two ends' (the two keys' poses made for each humanoid inside a swing), over `frames` server
    // frames (720), the frames with exactly `n` (16) inside a swing apart. Prints `swingcost: ...` lines, the last
    // `swingcost: done`. Scene swingcost_16; with vr_swingpath_old 1 the ends are not made (ROUND28 "swings3").
    Cmd_AddCommand("vr_swingpath_cost",
                   []()
    {
        agpose::SwingCost& c = agpose::swingCost();
        c                    = agpose::SwingCost{};
        c.left               = Cmd_Argc() >= 2 ? za::max(1, Q_atoi(Cmd_Argv(1))) : 720;
        c.want               = Cmd_Argc() >= 3 ? za::max(1, Q_atoi(Cmd_Argv(2))) : 16;
        Con_Printf("vr_swingpath_cost: %d server frames, full at %d inside a swing\n", c.left, c.want);
    });
#endif
}

bool wantsArms()
{
    return aj.log || aj.test || handCams.n > 0;
}

void arms(const ArmsDrawn& drawn)
{
    ArmsDrawn a = drawn;
    // (the right weapon in the world: its grip and 30 units along it, as drawn and as the game has it this frame)
    glm::vec3 world[4]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}};
    bool      haveWorld = false;
    if (sv.active && a.ent > 0 && a.ent < sv.qcvm.num_edicts)
    {
        // (in an act, by the game's own word where this is its server: a strike's keys move the arms on purpose)
        const progs::ServerVm      vm;
        const progs::FieldOffsets& f = progs::fields();
        a.striking                   = f.vr_ag_act >= 0 && progs::fieldFloat(EDICT_NUM(a.ent), f.vr_ag_act) != 0.f;
        if (a.prop > 0 && a.prop < sv.qcvm.num_edicts && a.prop < cl.num_entities && !EDICT_NUM(a.prop)->free)
        {
            const auto along = [](const float* origin, const float* angles, glm::vec3& at, glm::vec3& tip)
            {
                vec3_t ang{-angles[0], angles[1], angles[2]}, fw, right, up;
                AngleVectors(ang, fw, right, up);
                at  = geom::vec(origin);
                tip = at + geom::vec(fw) * 30.f;
            };
            const edict_t*  p = EDICT_NUM(a.prop);
            const entity_t& c = cl_entities[a.prop];
            along(c.origin, c.angles, world[0], world[1]);
            along(p->v.origin, p->v.angles, world[2], world[3]);
            haveWorld = true;
        }
    }
    if (aj.test)
    {
        armMeasure(a);
    }
    if (handCams.n > 0)
    {
        handCam(a);
    }
    if (!aj.log)
    {
        return;
    }
    // (one line, made whole: the console's log takes a line a print)
    char             line[800];
    int              at       = q_snprintf(line,
                                           sizeof(line),
                                           "MJ|%.5f|%d|%d|%d|%d|%d|%.4f|%d|%.5f|%.5f|%.3f %.3f %.3f %.3f %.3f",
                                           cl.time,
                                           host_framecount,
                                           a.ent,
                                           a.frame,
                                           a.pose1,
                                           a.pose2,
                                           static_cast<double>(a.blend),
                                           a.striking ? 1 : 0,
                                           a.msgTime,
                                           a.msgPrev,
                                           static_cast<double>(a.origin.x),
                                           static_cast<double>(a.origin.y),
                                           static_cast<double>(a.origin.z),
                                           static_cast<double>(a.yawDeg),
                                           static_cast<double>(a.scale));
    const glm::vec3* points[] = {&a.anchor, &a.chest, &a.target, &a.grip, &a.tip, &a.wrist, &a.elbow, &a.wristL};
    auto             append   = [&](int n)
    {
        if (n < 0 || at < 0)
        {
            at = static_cast<int>(sizeof(line));
            return;
        }
        at += n;
        if (static_cast<size_t>(at) >= sizeof(line))
        {
            at = static_cast<int>(sizeof(line)) - 1;
        }
    };
    if (at < 0 || static_cast<size_t>(at) >= sizeof(line))
    {
        at = static_cast<int>(sizeof(line)) - 1;
    }
    for (const glm::vec3* v : points)
    {
        if (static_cast<size_t>(at) + 1 >= sizeof(line))
        {
            break;
        }
        append(q_snprintf(line + at,
                          sizeof(line) - static_cast<size_t>(at),
                          "|%.3f %.3f %.3f",
                          static_cast<double>(v->x),
                          static_cast<double>(v->y),
                          static_cast<double>(v->z)));
    }
    if (static_cast<size_t>(at) + 1 < sizeof(line))
    {
        append(q_snprintf(line + at,
                          sizeof(line) - static_cast<size_t>(at),
                          "|%.2f %.2f %.2f %.2f %.1f %g %g %.3f %.2f %.2f %.2f",
                          static_cast<double>(a.why[0]),
                          static_cast<double>(a.why[1]),
                          static_cast<double>(a.why[2]),
                          static_cast<double>(a.why[3]),
                          static_cast<double>(a.why[4]),
                          static_cast<double>(a.why[5]),
                          static_cast<double>(a.why[6]),
                          static_cast<double>(a.why[7]),
                          static_cast<double>(a.why[8]),
                          static_cast<double>(a.why[9]),
                          static_cast<double>(a.why[10])));
    }
    for (int i = 0; haveWorld && i < 4 && static_cast<size_t>(at) + 1 < sizeof(line); i++)
    {
        append(q_snprintf(line + at,
                          sizeof(line) - static_cast<size_t>(at),
                          "|%.3f %.3f %.3f",
                          static_cast<double>(world[i].x),
                          static_cast<double>(world[i].y),
                          static_cast<double>(world[i].z)));
    }
    Con_Printf("%s\n", line);
}

bool blade(int edictNum, glm::vec3& hilt, glm::vec3& tip, glm::vec3* hand)
{
    const progs::ServerVm      vm; // (the Rig Studio asks from its frames too)
    const progs::FieldOffsets& f = progs::fields();
    if (!sv.active || f.vr_ag_prop < 0 || edictNum < 1 || edictNum >= sv.qcvm.num_edicts)
    {
        return false;
    }
    edict_t* e = EDICT_NUM(edictNum);
    if (e->free || progs::fieldInt(e, f.vr_ag_prop) == 0)
    {
        return false;
    }
    edict_t*  w = PROG_TO_EDICT(progs::fieldInt(e, f.vr_ag_prop));
    glm::vec3 at{0.f}, fw{0.f}, up{0.f}, back{0.f}, front{0.f};
    float     radius = 0.f;
    if (!hitreact::drawnWeapon(NUM_FOR_EDICT(w), at, fw, up) || !held::drawnExtent(w, back, front, radius))
    {
        return false;
    }
    const glm::vec3 left = glm::cross(up, fw);
    hilt                 = at + fw * back.x + left * back.y + up * back.z;
    tip                  = at + fw * front.x + left * front.y + up * front.z;
    if (hand)
    {
        *hand = at;
    }
    return true;
}

void frame()
{
    if (ut.on)
    {
        utFrame();
    }
    if (aj.test && cl.time >= aj.testEnds)
    {
        armTestEnd();
    }
    handCamFrame();
    if ((st.logMode == 0 && !st.trail) || !sv.active || cls.state != ca_connected || sv.qcvm.num_edicts < 2)
    {
        return;
    }
    const progs::ServerVm      vm;
    const progs::FieldOffsets& f = progs::fields();
    if (f.vr_ag_prop < 0 || f.vr_ag_act < 0)
    {
        return;
    }
    if (st.shotEvery > 0.0 && qcvm->time >= st.shotNext)
    {
        st.shotNext = qcvm->time + st.shotEvery;
        Cbuf_InsertText(va("cl_screenshotname screenshots/meleeaudit_%04d\nscreenshot jpg 85\n", st.shotCount));
        Con_Printf("MASHOT|%.4f|%d\n", qcvm->time, st.shotCount++);
    }
    const edict_t* player = progs::localPlayer();
    if (!player)
    {
        return;
    }
    for (int i = 2; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || e->v.health <= 0.f || progs::fieldInt(e, f.vr_ag_prop) == 0)
        {
            continue;
        }
        glm::vec3 at{0.f}, a{0.f}, b{0.f};
        if (!blade(i, a, b, &at))
        {
            continue;
        }
        if (st.trail && i < 256)
        {
            if (st.tipFrame[i] == host_framecount - 1)
            {
                vec3_t s0{st.tipWas[i].x, st.tipWas[i].y, st.tipWas[i].z}, s1{b.x, b.y, b.z};
                R_RocketTrail(s0, s1, 3);
            }
            st.tipWas[i]   = b;
            st.tipFrame[i] = host_framecount;
        }
        if (st.logMode == 0)
        {
            continue;
        }
        Con_Printf("MA|%.4f|%d|%s|%g|%.4f|%g|%g|%g|%.2f %.2f %.2f %.1f|%.2f %.2f %.2f|%.2f %.2f %.2f|%.2f|%.2f %.2f %.2f\n",
                   qcvm->time,
                   i,
                   PR_GetString(e->v.classname),
                   static_cast<double>(progs::fieldFloat(e, f.vr_ag_act)),
                   static_cast<double>(progs::fieldFloatOr(e, f.vr_ag_act_at, 0.f)),
                   static_cast<double>(progs::fieldFloatOr(e, f.vr_ag_act_kind, 0.f)),
                   static_cast<double>(progs::fieldFloatOr(e, f.vr_ag_act_hit, 0.f)),
                   static_cast<double>(progs::fieldFloatOr(e, f.vr_ag_act_speed, 0.f)),
                   static_cast<double>(e->v.origin[0]),
                   static_cast<double>(e->v.origin[1]),
                   static_cast<double>(e->v.origin[2]),
                   static_cast<double>(e->v.angles[1]),
                   static_cast<double>(at.x),
                   static_cast<double>(at.y),
                   static_cast<double>(at.z),
                   static_cast<double>(b.x),
                   static_cast<double>(b.y),
                   static_cast<double>(b.z),
                   static_cast<double>(gapToPlayer(a, b, player)),
                   static_cast<double>(player->v.origin[0] + player->v.view_ofs[0]),
                   static_cast<double>(player->v.origin[1] + player->v.view_ofs[1]),
                   static_cast<double>(player->v.origin[2] + player->v.view_ofs[2]));
    }
}
} // namespace qvr::meleeaudit
