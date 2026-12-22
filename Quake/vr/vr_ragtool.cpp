#include "vr_lines.hpp"
#include "vr_ragtool_session.hpp"
#include "vr_ragtool_script.hpp"
#include "vr_seat_observations.hpp"
// vr_ragtool.cpp -- the ragdoll tool: see vr_ragtool.hpp and docs/vr-port/RAGTOOL.md.
//
#include "vr_ragtool.hpp"
#include "vr_deathstudio.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_defs.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"

#include "vr_box3d.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_enemy.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "vr_tunables_api.hpp"
#include "vr_progs.hpp"
#include "vr_ragdoll.hpp"
#include "vr_toolgun_catalog.hpp"
#include "vr_toolgun_server.hpp"
#include "vr_geom.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <stdio.h>

using namespace qvr;

namespace
{
namespace physics = qvr::ragtool::physics;

using geom::vec;
using namespace ragtool::script;

constexpr float  placeGap    = 64.f;  // units: the player this far off the subject when a push comes from him
constexpr float  handSpeed   = 90.f;  // units/s: the virtual hand towards its goal
constexpr float  stageAhead  = 160.f; // units: the subject this far ahead of where the player starts
constexpr double settleFirst = 0.5;   // s: a fresh subject stands this long before its behaviour's steps begin

// ---- The tool's state ----

using ragtool::mostModels;

struct Run
{
    int    behaviour{-1};
    int    next{0};    // its next step
    double begun{0.0}; // server time
    bool   on{false};
    int    count{0}; // runs so far (the log's)
    // The log's measures over the run.
    double    nextSample{0.0};
    float     errorSum{0.f}, errorMost{0.f};
    int       errorN{0};
    float     strengthSum{0.f};
    float     travel{0.f};
    glm::vec3 last{0.f};
    bool      haveLast{false};
    float     lowest{1e30f};
    int       ragdollFrames{0}, frames{0};
};

struct Tool : ragtool::Panel
{
    bool      wantMap{false}; // waiting for vr_ragtool_map to load
    bool      staged{false};  // the stage found (in this map)
    glm::vec3 home{0.f};      // the player's start
    float     homeYaw{0.f};
    glm::vec3 stage{0.f}; // the subject's feet
    float     stageYaw{0.f};
    int       subject{0};         // its entity (0: none)
    int       subjectModel{-1};   // the vr_ragtool_models row it is
    double    spawnAt{-1.0};      // server time to make it (after the clean-up); < 0: none pending
    int       playAfterSpawn{-1}; // the behaviour to run once made
    bool      paused{false};
    int       steps{0}; // frames to run while paused
    bool      holding{false};
    glm::vec3 hand{0.f}, handGoal{0.f};
    bool      timescaleSet{false};
    bool      flagsSet{false};
    Run       run;
    char      status[256]{};
};
Tool tool;

[[nodiscard]] bool inGame()
{
    return seatobs::signedOn(tool.seat) && progs::loopbackPlayer(tool.seat);
}

static_assert(physics::springHolder >= MAX_SCOREBOARD, "the ragdoll tool's spring holder is no client slot's");

// (systool, sysaudit Toolgun 13) The acting player: the seat's who started the tool (before: always player 1).
[[nodiscard]] edict_t* player()

{
    return progs::loopbackPlayer(tool.seat);
}
[[nodiscard]] edict_t* subjectEnt()
{
    if (tool.subject <= 0 || tool.subject >= sv.qcvm.num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(tool.subject);
    return e->free ? nullptr : e;
}

void listModels()
{
    if (tool.listed)
    {
        return;
    }
    tool.listed     = true;
    tool.modelCount = 0;
    tool.listings++;
    for (int i = 0; i < toolgun::spawnableCount() && tool.modelCount < mostModels; i++)
    {
        if (ZA_STRCMP(toolgun::spawnableSection(i), "Monsters") != 0 || !toolgun::spawnableAvailable(i))
        {
            continue;
        }
        qmodel_t* m = Mod_ForName(toolgun::spawnableModel(i), false);
        if (!m || !ragdoll::eligible(m) || !ragdoll::rigFor(m))
        {
            continue;
        }
        tool.models[static_cast<za::SizeT>(tool.modelCount++)] = i;
    }
}

[[nodiscard]] int modelRow()
{
    return za::clamp(static_cast<int>(vr_ragtool_model.value), 0, za::max(tool.modelCount - 1, 0));
}

[[nodiscard]] int behaviourRow()
{
    return za::clamp(static_cast<int>(vr_ragtool_behaviour.value), 0, ragtool::behaviourCount() - 1);
}

// Where a push comes from: the subject's facing turned by vr_ragtool_dir (and `extra`) degrees, flat.
[[nodiscard]] glm::vec3 pushSide(const edict_t* e, float extra)
{
    const float a = glm::radians(e->v.angles[1] + vr_ragtool_dir.value + extra);
    return glm::vec3{za::cos(a), za::sin(a), 0.f};
}

void movePlayer(const glm::vec3& at)
{
    edict_t* p       = player();
    p->v.origin[0]   = at.x;
    p->v.origin[1]   = at.y;
    p->v.origin[2]   = at.z;
    p->v.velocity[0] = p->v.velocity[1] = p->v.velocity[2] = 0.f;
    SV_LinkEdict(p, false);
}

void releaseHand()
{
    if (tool.holding)
    {
        box3d::physgunRagdollRelease(physics::springHolder, glm::vec3{0.f});
    }
    tool.holding = false;
}

bool callParry(edict_t* m)
{
    const func_t fn = progs::findFunction("VR_Parry_Ragdoll");
    if (!fn)
    {
        Con_Printf("ragtool: no VR_Parry_Ragdoll in the progs\n");
        return false;
    }
    const int oldSelf = pr_global_struct->self, oldOther = pr_global_struct->other;
    pr_global_struct->time = sv.qcvm.time;
    pr_global_struct->self = EDICT_TO_PROG(player());
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(m);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(player());
    G_FLOAT(OFS_PARM2)     = vr_parry_stagger.value;
    PR_ExecuteProgram(fn);
    const float ok          = G_FLOAT(OFS_RETURN);
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
    return ok != 0.f;
}

// The run's summary on the console (vr_ragtool_log).
void logRun(const char* why)
{
    Run& r = tool.run;
    if (r.behaviour < 0 || vr_ragtool_log.value <= 0.f)
    {
        return;
    }
    const physics::Sample s = physics::sample(tool.subject);
    Con_Printf(
        "ragtool: run %d %s on %s (%s): %.2f s, ragdoll %d%% of frames, tracking error mean %.2f most %.2f deg, "
        "strength %.2f, pelvis travel %.1f u, lowest %.1f u over the floor, end %.1f u over it\n",
        r.count,
        behaviours[r.behaviour].name,
        ragtool::modelLabel(tool.subjectModel),
        why,
        sv.qcvm.time - r.begun,
        r.frames ? r.ragdollFrames * 100 / r.frames : 0,
        r.errorN ? r.errorSum / static_cast<float>(r.errorN) : 0.f,
        r.errorMost,
        r.errorN ? r.strengthSum / static_cast<float>(r.errorN) : 0.f,
        r.travel,
        r.lowest < 1e29f ? r.lowest : 0.f,
        s.ragdoll ? s.pelvis.z - s.floor : 0.f);
}

void endRun(const char* why)
{
    if (!tool.run.on)
    {
        return;
    }
    logRun(why);
    tool.run.on = false;
}

void respawn(int playAfter)
{
    const progs::ServerVm vm; // (from a command too)
    endRun("respawned");
    releaseHand();
    if (!inGame() || !tool.staged)
    {
        return;
    }
    // (Every monster removed, and what lay about: QC's own clean slate; the new one made a moment later.)
    Cbuf_InsertText("vr_knockdown_test 20\nvr_scene_clean all\n"); // (next, ahead of a script's waits)
    tool.subject        = 0;
    tool.spawnAt        = sv.qcvm.time + 0.25;
    tool.playAfterSpawn = playAfter;
}

void makeSubject()
{
    listModels();
    tool.spawnAt = -1.0;
    if (tool.modelCount == 0)
    {
        Con_Printf("ragtool: no monster with a rig to spawn\n");
        return;
    }
    const int row = modelRow();
    movePlayer(tool.home);
    const progs::ToolSpawn plain; // (its subject the plain monster)
    edict_t* e = toolgun::spawnEntryAt(player(), tool.models[static_cast<za::SizeT>(row)], tool.stage, tool.stageYaw);
    if (!e)
    {
        Con_Printf("ragtool: %s could not be spawned\n", ragtool::modelLabel(row));
        return;
    }
    tool.subject      = NUM_FOR_EDICT(e);
    tool.subjectModel = row;
    Con_Printf("ragtool: %s spawned (entity %d, %s)\n", ragtool::modelLabel(row), tool.subject, PR_GetString(e->v.classname));
    if (tool.playAfterSpawn >= 0)
    {
        Run&      r     = tool.run;
        const int count = r.count + 1;
        r               = Run{};
        r.count         = count;
        r.behaviour     = tool.playAfterSpawn;
        r.begun = sv.qcvm.time + settleFirst; // (settled on its feet first: a fresh AD monster may refuse a knockdown)
        r.on    = true;
        tool.playAfterSpawn = -1;
    }
}

// The stage: ahead of the player's start, on the floor.
void findStage()
{
    edict_t* p        = player();
    tool.home         = vec(p->v.origin);
    tool.homeYaw      = p->v.angles[1];
    const float     a = glm::radians(tool.homeYaw);
    const glm::vec3 fwd{za::cos(a), za::sin(a), 0.f};
    vec3_t          start{tool.home.x, tool.home.y, tool.home.z}, zero{0.f, 0.f, 0.f};
    const glm::vec3 ahead = tool.home + fwd * stageAhead;
    vec3_t          end{ahead.x, ahead.y, ahead.z};
    trace_t         tr = SV_Move(start, zero, zero, end, MOVE_NOMONSTERS, p);
    const glm::vec3 at = tr.fraction < 1.f ? tool.home + fwd * za::max(stageAhead * tr.fraction - 40.f, 48.f) : ahead;
    vec3_t          from{at.x, at.y, at.z}, down{at.x, at.y, at.z - 256.f};
    tr            = SV_Move(from, zero, zero, down, MOVE_NOMONSTERS, p);
    tool.stage    = glm::vec3{at.x, at.y, tr.fraction < 1.f ? tr.endpos[2] : at.z + p->v.mins[2]};
    tool.stageYaw = tool.homeYaw + 180.f;
    tool.staged   = true;
    tool.listed   = false; // (AD's monsters are there once its folder is mounted, as a map loads: vr_ad_mounted)
    listModels();
    // (The camera's start: facing the stage, a little down on it.)
    p->v.angles[0]  = 15.f;
    p->v.v_angle[0] = 15.f;
    p->v.fixangle   = 1.f;
}

void stepRun()
{
    Run&     r = tool.run;
    edict_t* e = subjectEnt();
    if (!r.on || r.behaviour < 0)
    {
        return;
    }
    if (!e)
    {
        endRun("its entity gone");
        return;
    }
    const Behaviour& b = behaviours[r.behaviour];
    const float      t = static_cast<float>(sv.qcvm.time - r.begun);
    while (r.next < mostSteps && b.steps[r.next].op != Op::End && t >= b.steps[r.next].at)
    {
        const Step& s = b.steps[r.next++];
        switch (s.op)
        {
            case Op::Cmd:
            {
                char text[160];
                q_snprintf(text, sizeof(text), s.text, tool.subject);
                q_strlcat(text, "\n", sizeof(text));
                Cbuf_InsertText(text);
                break;
            }
            case Op::Place:
                movePlayer(vec(e->v.origin) + pushSide(e, s.arg) * placeGap);
                break;
            case Op::Hold:
            {
                const int kind = s.arg >= 0.f ? static_cast<int>(s.arg) : static_cast<int>(vr_ragtool_hold.value);
                const auto h = static_cast<physics::Hold>(za::clamp(kind, 0, static_cast<int>(physics::Hold::Count) - 1));
                glm::vec3 grip{0.f};
                releaseHand();
                if (physics::takeHold(tool.subject, h, grip))
                {
                    tool.holding = true;
                    tool.hand = tool.handGoal = grip;
                    Con_Printf("ragtool: the hand holds his %s\n", physics::holdName(h));
                }
                else
                {
                    Con_Printf("ragtool: no %s to hold (not a ragdoll yet?)\n", physics::holdName(h));
                }
                break;
            }
            case Op::Lift:
                tool.handGoal.z += s.arg;
                break;
            case Op::Drag:
                tool.handGoal += pushSide(e, 0.f) * s.arg;
                break;
            case Op::Flail:
                Con_Printf("ragtool: flail %s\n", box3d::ragdollFlail(e, true) ? "begun" : "refused");
                break;
            case Op::Release:
                releaseHand();
                break;
            case Op::Parry:
                Con_Printf("ragtool: parry stagger %s\n", callParry(e) ? "begun" : "refused");
                break;
            default:
                break;
        }
    }
    // The log's measures.
    const physics::Sample s = physics::sample(tool.subject);
    r.frames++;
    if (s.ragdoll)
    {
        r.ragdollFrames++;
        if (r.haveLast)
        {
            r.travel += glm::distance(s.pelvis, r.last);
        }
        r.last     = s.pelvis;
        r.haveLast = true;
        r.lowest   = za::min(r.lowest, s.pelvis.z - s.floor);
    }
    if (s.driven)
    {
        r.errorSum += s.error;
        r.errorMost = za::max(r.errorMost, s.error);
        r.strengthSum += s.strength;
        r.errorN++;
    }
    if (vr_ragtool_log.value >= 2.f && sv.qcvm.time >= r.nextSample)
    {
        r.nextSample = sv.qcvm.time + 0.5;
        Con_Printf("ragtool: %.2f s pelvis %.0f %.0f %.0f (%.1f over the floor) error %.2f deg strength %.2f%s\n",
                   t,
                   s.pelvis.x,
                   s.pelvis.y,
                   s.pelvis.z,
                   s.pelvis.z - s.floor,
                   s.error,
                   s.strength,
                   s.driven ? "" : " (not driven)");
    }
    const float length = b.length > 0.f ? b.length : za::max(vr_ragtool_length.value, 0.5f);
    if (t >= length)
    {
        endRun("done");
        releaseHand();
        if (vr_ragtool_loop.value != 0.f)
        {
            respawn(r.behaviour);
        }
    }
}

void setStatus()
{
    const Run& r = tool.run;
    q_snprintf(tool.status,
               sizeof(tool.status),
               "%s%s | %s %s | %s x%.2f%s",
               ragtool::modelLabel(tool.subjectModel),
               tool.subject ? "" : " (none)",
               r.on ? behaviours[r.behaviour].label : behaviours[behaviourRow()].label,
               r.on ? va("%.1f s", sv.qcvm.time - r.begun) : "(ready)",
               tool.paused ? "PAUSED" : "running",
               za::max(vr_ragtool_speed.value, 0.01f),
               tool.holding ? " | holding" : "");
}

// ---- Presets ----

[[nodiscard]] const char* presetPath(const char* name)
{
    return va("%s/ragtool/%s.cfg", com_gamedir, name && *name ? name : "preset");
}

void save_f()
{
    const char* name = Cmd_Argc() > 1 ? Cmd_Argv(1) : "preset";
    char        dir[MAX_OSPATH];
    q_snprintf(dir, sizeof(dir), "%s/ragtool", com_gamedir);
    Sys_mkdir(dir);
    char path[MAX_OSPATH];
    q_strlcpy(path, presetPath(name), sizeof(path));
    FILE* f = fopen(path, "w");
    if (!f)
    {
        Con_Printf("ragtool: could not write %s\n", path);
        return;
    }
    fprintf(f,
            "// Ragdoll tool preset (vr_ragtool_save %s): every registry setting; `// default` marks the changed ones.\n",
            name);
    int changed = 0;
    for (int i = 0; i < ragtool::paramCount(); i++)
    {
        const auto&   p = ragtool::param(i);
        const cvar_t* v = settingByName(p.cvar); // (a setting or a tuning constant)
        if (!v)
        {
            continue;
        }
        const bool differs = v->default_string && ZA_STRCMP(v->string, v->default_string) != 0;
        changed += differs ? 1 : 0;
        fprintf(f,
                "%s \"%s\"%s%s%s\n",
                p.cvar,
                v->string,
                differs ? " // default \"" : "",
                differs ? v->default_string : "",
                differs ? "\"" : "");
    }
    fclose(f);
    Con_Printf("ragtool: saved %d settings (%d changed) to %s\n", ragtool::paramCount(), changed, path);
}

void load_f()
{
    const char* name = Cmd_Argc() > 1 ? Cmd_Argv(1) : "preset";
    char        path[MAX_OSPATH];
    q_strlcpy(path, presetPath(name), sizeof(path));
    FILE* f = fopen(path, "r");
    if (!f)
    {
        Con_Printf("ragtool: no preset %s\n", path);
        return;
    }
    char line[512];
    int  set = 0;
    while (fgets(line, sizeof(line), f))
    {
        char cvar[128], value[256];
        if (sscanf(line, "%127s \"%255[^\"]\"", cvar, value) == 2 && cvar[0] != '/')
        {
            if (cvar_t* v = settingByName(cvar))
            {
                Cvar_SetQuick(v, value);
                set++;
            }
        }
    }
    fclose(f);
    Con_Printf("ragtool: loaded %d settings from %s\n", set, path);
}

void params_f()
{
    const int only    = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : -1;
    int       missing = 0, changed = 0;
    for (int i = 0; i < ragtool::paramCount(); i++)
    {
        const auto&   p = ragtool::param(i);
        const cvar_t* v = settingByName(p.cvar); // (a setting or a tuning constant)
        missing += v ? 0 : 1;
        const bool differs = v && v->default_string && ZA_STRCMP(v->string, v->default_string) != 0;
        changed += differs ? 1 : 0;
        if (only < 0 || only == p.group)
        {
            Con_Printf("  [%d %s] %s = %s%s%s%s\n",
                       p.group,
                       ragtool::groupName(p.group),
                       p.cvar,
                       v ? v->string : "(missing)",
                       differs ? " (default " : "",
                       differs ? v->default_string : "",
                       differs ? ")" : "");
        }
    }
    Con_Printf("ragtool: %d settings in %d groups, %d changed, %d missing\n",
               ragtool::paramCount(),
               ragtool::groupCount(),
               changed,
               missing);
}

void reset_f()
{
    const int only = Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "all") != 0 ? Q_atoi(Cmd_Argv(1)) : -1;
    int       n    = 0;
    for (int i = 0; i < ragtool::paramCount(); i++)
    {
        const auto& p = ragtool::param(i);
        cvar_t*     v = settingByName(p.cvar);
        if (v && v->default_string && (only < 0 || only == p.group))
        {
            Cvar_SetQuick(v, v->default_string);
            n++;
        }
    }
    Con_Printf("ragtool: %d settings reset to their defaults\n", n);
}

// ---- Commands ----

void start_f()
{
    tool.on            = true;
    tool.pendingLaunch = false;

    tool.seat = Cmd_LocalSeat();
    listModels();
    const bool here = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "here");
    if (here && inGame())
    {
        tool.staged  = false; // (found on the next server frame, where the player stands)
        tool.wantMap = false;
    }
    else
    {
        tool.staged  = false;
        tool.wantMap = true;
        tool.subject = 0;
        Cbuf_InsertText(va("map %s\n", Cmd_Quote(vr_ragtool_map.string))); // (next: ahead of what a script still has waiting)
    }
    Con_Printf("ragtool: on (%d monsters with a rig; Tab: its menu page)\n", tool.modelCount);
}

void exit_f()
{
    if (!tool.on)
    {
        return;
    }
    const progs::ServerVm vm;
    endRun("the tool closed");
    releaseHand();
    if (tool.timescaleSet)
    {
        Cvar_Set("host_timescale", "0");
        tool.timescaleSet = false;
    }
    if (tool.flagsSet && inGame())
    {
        edict_t* p = player();
        p->v.flags = static_cast<float>(static_cast<int>(p->v.flags) & ~(FL_GODMODE | FL_NOTARGET));
    }
    tool.flagsSet = false;
    tool.on       = false;
    tool.paused   = false;
    Con_Printf("ragtool: off\n");
}

void models_f()
{
    listModels();
    for (int i = 0; i < tool.modelCount; i++)
    {
        const int e = tool.models[static_cast<za::SizeT>(i)];
        Con_Printf("  %d: %s (%s, %s%s)\n",
                   i,
                   toolgun::spawnableName(e),
                   toolgun::spawnableClass(e),
                   toolgun::spawnableModel(e),
                   *toolgun::spawnablePack(e) ? va(", %s", toolgun::spawnablePack(e)) : "");
    }
    Con_Printf("ragtool: %d models\n", tool.modelCount);
}

void behaviours_f()
{
    for (int i = 0; i < ragtool::behaviourCount(); i++)
    {
        Con_Printf("  %d: %s - %s\n", i, behaviours[i].name, behaviours[i].label);
    }
}

[[nodiscard]] int findBehaviour(const char* name)
{
    for (int i = 0; i < ragtool::behaviourCount(); i++)
    {
        if (!ZA_STRCMP(behaviours[i].name, name))
        {
            return i;
        }
    }
    return name[0] >= '0' && name[0] <= '9' ? za::clamp(Q_atoi(name), 0, ragtool::behaviourCount() - 1) : -1;
}

void play_f()
{
    if (!tool.on)
    {
        Con_Printf("ragtool: not on (vr_ragtool)\n");
        return;
    }
    int b = behaviourRow();
    if (Cmd_Argc() > 1)
    {
        b = findBehaviour(Cmd_Argv(1));
        if (b < 0)
        {
            Con_Printf("ragtool: no behaviour %s (vr_ragtool_behaviours)\n", Cmd_Argv(1));
            return;
        }
        Cvar_SetValueQuick(&vr_ragtool_behaviour, static_cast<float>(b));
    }
    respawn(b);
}

void spawn_f()
{
    if (Cmd_Argc() > 1)
    {
        listModels();
        int row = -1;
        for (int i = 0; i < tool.modelCount && row < 0; i++)
        {
            const int e = tool.models[static_cast<za::SizeT>(i)];
            row         = !q_strcasecmp(toolgun::spawnableClass(e), Cmd_Argv(1)) ||
                                  !q_strcasecmp(toolgun::spawnableName(e), Cmd_Argv(1))
                              ? i
                              : -1;
        }
        Cvar_SetValueQuick(&vr_ragtool_model, static_cast<float>(row >= 0 ? row : Q_atoi(Cmd_Argv(1))));
    }
    respawn(-1);
}

void pause_f()
{
    tool.paused = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) != 0 : !tool.paused;
    tool.steps  = 0;
    Con_Printf("ragtool: %s\n", tool.paused ? "paused" : "running");
}

void step_f()
{
    tool.paused = true;
    tool.steps += za::max(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 1, 1);
}

void hand_f()
{
    if (Cmd_Argc() < 4)
    {
        Con_Printf("usage: vr_ragtool_hand <dx> <dy> <dz> (units, world; the hand's goal moved)\n");
        return;
    }
    tool.handGoal += glm::vec3{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
}

void grab_f()
{
    if (tool.holding)
    {
        releaseHand();
        Con_Printf("ragtool: the hand lets go\n");
        return;
    }
    if (!inGame())
    {
        return;
    }
    const progs::ServerVm vm;
    const auto            h = static_cast<physics::Hold>(
        za::clamp(static_cast<int>(vr_ragtool_hold.value), 0, static_cast<int>(physics::Hold::Count) - 1));
    glm::vec3 grip{0.f};
    if (physics::takeHold(tool.subject, h, grip))
    {
        tool.holding = true;
        tool.hand = tool.handGoal = grip;
        Con_Printf("ragtool: the hand holds his %s\n", physics::holdName(h));
    }
    else
    {
        Con_Printf("ragtool: no %s to hold (a ragdoll only: knock him down first)\n", physics::holdName(h));
    }
}

void ragtoolStatus_f()
{
    setStatus();
    Con_Printf("ragtool: %s, %s\n", tool.on ? "on" : "off", tool.status);
    if (inGame() && tool.subject)
    {
        const progs::ServerVm vm;
        const physics::Sample s = physics::sample(tool.subject);
        Con_Printf("ragtool: subject %d ragdoll %d driven %d error %.2f deg strength %.2f pelvis %.1f over the floor\n",
                   tool.subject,
                   s.ragdoll ? 1 : 0,
                   s.driven ? 1 : 0,
                   s.error,
                   s.strength,
                   s.pelvis.z - s.floor);
    }
}

} // namespace

namespace qvr::ragtool
{
int ownerSeat()
{
    return tool.on ? tool.seat : -1;
}

void serverFrame()
{
    if (!tool.on || !inGame())
    {
        return;
    }
    if (tool.wantMap && ZA_STRCMP(sv.name, vr_ragtool_map.string) != 0)
    {
        return; // (the room not loaded yet)
    }
    tool.wantMap = false;
    edict_t* p   = player();
    if (!tool.flagsSet || !(static_cast<int>(p->v.flags) & FL_NOTARGET))
    {
        p->v.flags    = static_cast<float>(static_cast<int>(p->v.flags) | FL_GODMODE | FL_NOTARGET);
        tool.flagsSet = true;
    }
    if (!tool.staged)
    {
        findStage();
        respawn(-1);
        return;
    }
    if (tool.spawnAt >= 0.0 && sv.qcvm.time >= tool.spawnAt)
    {
        makeSubject();
    }
    else if (tool.spawnAt < 0.0 && tool.subject && tool.modelCount > 0 && modelRow() != tool.subjectModel)
    {
        respawn(-1); // (another Model picked on the page: made at once)
    }
    if (tool.holding)
    {
        const glm::vec3 d    = tool.handGoal - tool.hand;
        const float     most = handSpeed * static_cast<float>(host_frametime);
        const float     len  = glm::length(d);
        tool.hand += len > most ? d * (most / len) : d;
        if (!box3d::physgunRagdollMove(physics::springHolder, tool.hand))
        {
            tool.holding = false;
        }
        // (Kept down while the hand holds him, as a player's hand keeps him: QC's VR_Knockdown_Keep, which sees only
        // players' hands, not this one: its timer pushed on.)
        edict_t*  e  = subjectEnt();
        const int kd = progs::fields().vr_knockdown, until = progs::fields().vr_kd_until;
        if (e && tool.holding && kd >= 0 && until >= 0 && progs::fieldFloat(e, kd) == 1.f && e->v.health > 0.f)
        {
            float& t = progs::fieldFloat(e, until);
            t        = za::max(t, static_cast<float>(sv.qcvm.time) + 0.5f);
        }
    }
    stepRun();
}

static void showSubject(int seat, float scale)
{
    if (!owns(seat) || !inGame())
    {
        return;
    }
    physics::Show show;
    show.bones    = vr_ragtool_show_bones.value != 0.f;
    show.limits   = vr_ragtool_show_limits.value != 0.f;
    show.targets  = vr_ragtool_show_targets.value != 0.f;
    show.contacts = vr_ragtool_show_contacts.value != 0.f;
    show.balance  = vr_ragtool_show_balance.value != 0.f;
    show.scale    = scale;
    {
        const progs::ServerVm vm;
        physics::draw(tool.subject, show);
    }
    if (tool.holding)
    {
        const glm::vec4 yellow{1.f, 0.9f, 0.1f, 1.f};
        lines::point(tool.hand, 3.f, yellow);
        lines::line(tool.hand, tool.handGoal, 0.15f, yellow, glm::vec4{1.f, 0.9f, 0.1f, 0.3f});
    }
}


static bool cameraFocus(int seat, glm::vec3& focus)
{
    if (!owns(seat) || !inGame())
        return false;
    // (The speed, each frame: host_timescale while the tool runs.)
    const float speed = za::clamp(vr_ragtool_speed.value, 0.02f, 4.f);
    if (speed != 1.f || tool.timescaleSet)
    {
        if (Cvar_VariableValue("host_timescale") != (speed == 1.f ? 0.f : speed))
        {
            Cvar_SetValue("host_timescale", speed == 1.f ? 0.f : speed);
        }
        tool.timescaleSet = speed != 1.f;
    }
    bool got = false;
    {
        const progs::ServerVm vm;
        got = physics::focus(tool.subject, focus);
    }
    if (!got)
    {
        focus = tool.stage + glm::vec3{0.f, 0.f, 24.f};
    }

    return true;
}
static void moveGoal(int seat, const glm::vec3& delta)
{
    if (owns(seat))
        tool.handGoal += delta;
}
static const char* status()
{
    setStatus();
    return tool.status;
}
static void launch()
{
    tool.pendingLaunch = false;
    Cbuf_InsertText("vr_ragtool\n");
}

void init()
{
    tool.pendingLaunch = COM_CheckParm("-ragtool") != 0;
    install({&tool, launch, start_f, cameraFocus, moveGoal, showSubject, status});
    if (isDedicated)
        Cmd_AddCommand("vr_ragtool", start_f);
    Cmd_AddCommand("vr_ragtool_exit", exit_f);
    Cmd_AddCommand("vr_ragtool_models", models_f);
    Cmd_AddCommand("vr_ragtool_behaviours", behaviours_f);
    Cmd_AddCommand("vr_ragtool_play", play_f);
    Cmd_AddCommand("vr_ragtool_spawn", spawn_f);
    Cmd_AddCommand("vr_ragtool_pause", pause_f);
    Cmd_AddCommand("vr_ragtool_step", step_f);
    Cmd_AddCommand("vr_ragtool_hand", hand_f);
    Cmd_AddCommand("vr_ragtool_grab", grab_f);
    Cmd_AddCommand("vr_ragtool_params", params_f);
    Cmd_AddCommand("vr_ragtool_reset", reset_f);
    Cmd_AddCommand("vr_ragtool_save", save_f);
    Cmd_AddCommand("vr_ragtool_load", load_f);
    Cmd_AddCommand("vr_ragtool_status", ragtoolStatus_f);
}

} // namespace qvr::ragtool

// Host_ServerFrame: nonzero while the tool holds the game still (paused, no step left to run).
extern "C" int VR_RagtoolHolds(void)
{
    if (qvr::deathstudio::holds())
    {
        return 1; // (the Death Studio's pause: its steps run)
    }
    if (!tool.on || !tool.paused)
    {
        return 0;
    }
    if (tool.steps > 0)
    {
        tool.steps--;
        return 0;
    }
    return 1;
}
