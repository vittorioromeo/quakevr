// vr_poselineup.cpp -- the Pose Line-up: see vr_poselineup.hpp.

#include "vr_poselineup.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "server.h"
#include "strl_fn.h"
#include "vr_agpose.hpp"
#include "pr_comp.h"
#include "progs.h"
#include "vr_progs.hpp"
#include "vr_posestudio.hpp"
#include "vr_scenario.hpp"
#include "vr_testkit.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "vr_toolgun.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::rigstudio::detail
{
[[nodiscard]] bool weaponsForClass(int kind, int klass, int& code, int& code2); // (vr_rigstudio_qol.cpp)
}

namespace qvr::poselineup
{
namespace
{
constexpr const char* lineupMap = "vrragtriggers";
constexpr const char* lineupId  = "poselineup"; // (names no scene file: scenario::startText)
constexpr int         maxKinds  = 16;
constexpr float       spacing   = 112.f; // between two humanoids' centres: room to walk between and pose each
constexpr float       ahead     = 220.f; // the line's distance from the start

char kindCommands[maxKinds][40]{}; // seat-shared: the page's rows' commands (the menu keeps pointers)

// One member of the line.
struct Member
{
    int         code{0}, code2{0};
    int         klass{0};
    const char* title{""};
};

// The kind named `what` (its number, its name or its spawn function, any case), -1 none.
[[nodiscard]] int findKind(const char* what)
{
    const int n = toolgun::armed::kindCount();
    if (what[0] >= '0' && what[0] <= '9')
    {
        const int k = Q_atoi(what);
        return k < n ? k : -1;
    }
    for (int k = 0; k < n; k++)
    {
        if (!q_strcasecmp(what, toolgun::armed::kindName(k)) || !q_strcasecmp(what, toolgun::armed::kindSpawn(k)))
        {
            return k;
        }
    }
    return -1;
}

// The line for `kind`: one member for each pose category the kind holds a weapon in (the Rig Studio's picker finds them:
// the fists, melee, two-handed melee, ..., a pair of melee weapons, a pair of guns), in the category numbers' order.
int members(int kind, Member* out, int cap)
{
    int n = 0;
    for (int klass = 0; klass < agpose::NumClasses && n < cap; klass++)
    {
        Member m;
        if (agpose::isClass(klass) && rigstudio::detail::weaponsForClass(kind, klass, m.code, m.code2))
        {
            m.klass  = klass;
            m.title  = agpose::classTitle(klass);
            out[n++] = m;
        }
    }
    return n;
}

// The scene (quakevr/scenarios' format) for `kind`.
za::String sceneFor(int kind)
{
    namespace A = toolgun::armed;
    Member      line[24];
    const int   n = members(kind, line, 24);
    za::String  t;
    const char* name = A::kindName(kind);
    t += va("title Pose Line-up: %s, one per weapon category\n", name);
    t += va("map %s\n", lineupMap);
    t += "god\nnotarget\ncvar vr_agrunt_freeze 1\ncvar vr_agrunt_grip_scope 0\ncvar vr_agrunt_dual_chance 0\n";
    za::String list;
    for (int i = 0; i < n; i++)
    {
        const float left = (static_cast<float>(n - 1) * 0.5f - static_cast<float>(i)) * spacing;
        t += va("# %s\n", line[i].title);
        t += va("spawnarmed %s %d %d %.0f %.0f\n", A::kindSpawn(kind), line[i].code, line[i].code2, ahead, left);
        list += va("%s%s", i ? ", " : "", line[i].title);
    }
    t += "cmd vr_posestudio\n";
    t += va(
        "hint Pose Line-up, %s: from your right to left: %s. Frozen; walk along the line with the Pose Studio on and pose each "
        "hold (grip a weapon's or a hand's box; Every Weapon / This Weapon on the panel).\n",
        name,
        list.cStr());
    return t;
}

// vr_pose_lineup [<kind>]: the kind's line-up on vrragtriggers (the kind: its number, name or spawn function; none: the
// Debug page's last, kind 0 at first). Without a game running the map is loaded first (the kinds come from its progs).
void lineup_f()
{
    if (!sv.active)
    {
        Cbuf_InsertText(va("map %s\nwait\nwait\nwait\nwait\nwait\nwait\nwait\nwait\nvr_pose_lineup %s\n",
                           lineupMap,
                           Cmd_Argc() > 1 ? Cmd_Argv(1) : "0"));
        return;
    }
    toolgun::armed::refresh();
    const int kind = Cmd_Argc() > 1 ? findKind(Cmd_Argv(1)) : 0;
    if (kind < 0 || kind >= toolgun::armed::kindCount())
    {
        Con_Printf("vr_pose_lineup: no armed humanoid kind \"%s\" (Debug > Pose Line-up lists them)\n",
                   Cmd_Argc() > 1 ? Cmd_Argv(1) : "");
        return;
    }
    Con_Printf("vr_pose_lineup: %s\n", toolgun::armed::kindName(kind));
    (void)scenario::startText(lineupId, sceneFor(kind).cStr(), "");
}

// The self-test's state (vr_pose_lineup_check): what vr_pose_lineup_check mark saw, and the verdict's counts.
struct Mark
{
    int       count{0};
    glm::vec3 at[24]{};
};
Mark           markState; // seat-shared: the self-test's
testkit::Tally tally;     // seat-shared: the self-test's counts

void checkResult(bool ok, const char* what)
{
    (void)tally.check(ok, "pose_lineup", what);
}

// vr_pose_lineup_check mark|verify <kind>: `mark` notes where the kind's humanoids stand; `verify` (some frames later)
// says each stands where it did, that there is one for each pose category of the kind with its weapon, and that the
// Pose Studio is on. `verdict` prints "pose_lineup: N passed, M failed" (the test's end).
void lineupCheck_f()
{
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "verdict"))
    {
        tally.verdict("pose_lineup");
        return;
    }
    toolgun::armed::refresh();
    const progs::ServerVm vm; // (qcvm: the server's)
    const int             kind = Cmd_Argc() >= 3 ? findKind(Cmd_Argv(2)) : -1;
    if (Cmd_Argc() < 3 || kind < 0)
    {
        Con_Printf("vr_pose_lineup_check mark|verify|verdict <kind>\n");
        return;
    }
    const bool  verify = !q_strcasecmp(Cmd_Argv(1), "verify");
    Member      line[24];
    const int   n     = members(kind, line, 24);
    const char* spawn = toolgun::armed::kindModel(kind);
    int         found = 0, moved = 0;
    glm::vec3   now[24];
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || ZA_STRCMP(PR_GetString(e->v.model), spawn) != 0 || found >= 24)
        {
            continue;
        }
        now[found] = glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        found++;
    }
    // The weapons held: QC's vr_ag_weapon entities, owned by one of these humanoids (the models were compared to find them).
    int weaponsHeld = 0, weaponsWanted = 0;
    for (int m = 0; m < n; m++)
    {
        weaponsWanted += (line[m].code != -1 ? 1 : 0) + (line[m].code2 != 0 ? 1 : 0);
    }
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (!e->free && ZA_STRCMP(PR_GetString(e->v.classname), "vr_ag_weapon") == 0)
        {
            const edict_t* o = PROG_TO_EDICT(e->v.owner);
            weaponsHeld += static_cast<int>(o != qcvm->edicts && !o->free && !ZA_STRCMP(PR_GetString(o->v.model), spawn));
        }
    }
    if (!verify)
    {
        markState.count = found;
        for (int i = 0; i < found; i++)
        {
            markState.at[i] = now[i];
        }
        Con_Printf("pose_lineup: marked %d %s\n", found, toolgun::armed::kindName(kind));
        return;
    }
    for (int i = 0; i < found && i < markState.count; i++)
    {
        moved += static_cast<int>(glm::distance(now[i], markState.at[i]) > 1.f);
    }
    const char* name = toolgun::armed::kindName(kind);
    checkResult(found == n && n >= 10, va("%s: %d humanoids for %d weapon categories", name, found, n));
    checkResult(found == markState.count && moved == 0, va("%s: %d of %d moved", name, moved, found));
    checkResult(weaponsHeld == weaponsWanted, va("%s: %d weapons held, %d wanted", name, weaponsHeld, weaponsWanted));
    checkResult(posestudio::active(), va("%s: the Pose Studio is on", name));
}

void lineupText_f()
{
    toolgun::armed::refresh();
    const int kind = Cmd_Argc() > 1 ? findKind(Cmd_Argv(1)) : 0;
    if (kind >= 0)
    {
        Con_Printf("%s", sceneFor(kind).cStr());
    }
}
} // namespace

void init()
{
    Cmd_AddCommand("vr_pose_lineup", lineup_f);
    Cmd_AddCommand("vr_pose_lineup_text", lineupText_f);
    Cmd_AddCommand("vr_pose_lineup_check", lineupCheck_f);
}

int kindCount()
{
    toolgun::armed::refresh();
    return za::min(toolgun::armed::kindCount(), maxKinds);
}

const char* kindLabel(int k)
{
    return toolgun::armed::kindName(k);
}

const char* kindCommand(int k)
{
    q_snprintf(kindCommands[k], sizeof(kindCommands[k]), "vr_pose_lineup %d", k);
    return kindCommands[k];
}

} // namespace qvr::poselineup
