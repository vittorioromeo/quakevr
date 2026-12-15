// vr_meleeaudit.cpp -- the melee audit's logger (vr_meleeaudit.hpp): reads the armed humanoids' acts and drawn
// weapons, writes "MA|" lines; changes nothing in the game. Its vr_unarmedtell_test ("meleeunarmed") times the
// humanoids' punches and shoves against the unarmed attacks' phase multipliers, which it sets while it runs.

#include "vr_meleeaudit.hpp"
#include "vr_agpose.hpp"

#include "vr_meleeaudit_view.hpp"
#include "console.h"
#include "host.h"
#include "cmd.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "vr_testkit.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_geom.hpp"
#include "vr_held.hpp"
#include "vr_hitreact.hpp"
#include "vr_meleetell.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_tunables_api.hpp"
#include "tunables/vr_tunables_misc_u.hpp"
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

void utFrame(bool connected)
{
    if (!sv.active || !connected)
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
    initView();
#ifndef QVR_NO_TESTS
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


bool propPose(ArmsDrawn& a, glm::vec3& origin, glm::vec3& angles)
{
    if (sv.active && a.ent > 0 && a.ent < sv.qcvm.num_edicts)
    {
        // (in an act, by the game's own word where this is its server: a strike's keys move the arms on purpose)
        const progs::ServerVm      vm;
        const progs::FieldOffsets& f = progs::fields();
        a.striking                   = f.vr_ag_act >= 0 && progs::fieldFloat(EDICT_NUM(a.ent), f.vr_ag_act) != 0.f;
        if (a.prop > 0 && a.prop < sv.qcvm.num_edicts && !EDICT_NUM(a.prop)->free)
        {
            const auto* prop = EDICT_NUM(a.prop);
            origin           = geom::vec(prop->v.origin);
            angles           = geom::vec(prop->v.angles);
            return true;
        }
    }
    return false;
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

void auditFrame(int seat, bool connected)
{
    if (ut.on)
    {
        utFrame(connected);
    }
    if ((st.logMode == 0 && !st.trail) || !sv.active || !connected || sv.qcvm.num_edicts < 2)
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
    const edict_t* player = progs::loopbackPlayer(seat);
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
                trail(st.tipWas[i], b);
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
