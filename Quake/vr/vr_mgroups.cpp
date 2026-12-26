// vr_mgroups.cpp -- monster groups (vr_mgroups.hpp; the groups: vr_mgroups.inc; their values: quakevr/data/groups.txt).

#include "vr_mgroups.hpp"
#include "cvar_type.h"
#include "q_defs.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_edictindex.hpp"
#include "vr_entclass.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "vr_progs.hpp"
#include "vr_api_progs.h"
#include "vr_api_phys.h"
#include "../game/vr_armedkinds.h"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"

namespace qvr::mgroups
{

namespace
{
// "vr_mgroup_list": every classname's group, then this map's monsters' (each its edict, classname, group, and whether
// its classname is in the table).
void list_f()
{
    printGroups();
    if (!sv.active)
    {
        return;
    }
    progs::ServerVm vm;
    int             count = 0;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (!(static_cast<int>(e->v.flags) & FL_MONSTER))
        {
            return;
        }
        const char* c     = PR_GetString(e->v.classname);
        const int   group = findGroup(c);
        Con_Printf("mgroup live %d %s -> %s%s\n", NUM_FOR_EDICT(e), c, id(groupOf(e)), group >= 0 ? "" : " (not in the table)");
        ++count;
    });
    Con_Printf("mgroup live: %d monsters\n", count);
}
} // namespace
int groupOf(edict_t* m)
{
    if (!m)
    {
        return otherGroup;
    }
    const int group = groupOfClass(PR_GetString(m->v.classname));
    if (group == ogreGroup)
    {
        // (An armed ogre is a monster_ogre by classname: its armed row tells it, its weapon lost too.)
        const progs::FieldOffsets& f = progs::fields();
        if (f.vr_ag >= 0 && f.vr_ag_kind >= 0 && progs::fieldFloat(m, f.vr_ag) != 0.f &&
            progs::fieldFloat(m, f.vr_ag_kind) == armed::ogre)
        {
            return armedogreGroup;
        }
    }
    return group;
}

float value(edict_t* m, Param p)
{
    return setting(groupOf(m), p).value;
}

bool on(edict_t* m, Param p)
{
    return value(m, p) != 0.f;
}

void PF_monstergroup()
{
    G_FLOAT(OFS_RETURN) = static_cast<float>(groupOf(G_EDICT(OFS_PARM0)));
}

void PF_monstergroupget()
{
    const int p         = static_cast<int>(G_FLOAT(OFS_PARM1));
    G_FLOAT(OFS_RETURN) = p >= 0 && p < paramCount ? value(G_EDICT(OFS_PARM0), static_cast<Param>(p)) : 0.f;
}

void registerCommands()
{
    Cmd_AddCommand("vr_mgroup_list", list_f);
}

} // namespace qvr::mgroups

// SV_Physics, after every entity has thought: each monster seen for the first time (FL_MONSTER, alive, its QC
// .vr_hpscale still 0) gets Monster Health's multiplier on its health and full health (.max_health), and .vr_hpscale
// the multiplier (1 unchanged): once, saved with it (a loaded game's monsters are not cut again; an older save's are,
// by their full health). Its full health sets the cut (its health where it has none).
extern "C" void VR_MonsterHealth_Frame(void)
{
    using namespace qvr;
    const int ofs = progs::fields().vr_hpscale;
    if (ofs < 0 || qcvm != &sv.qcvm)
    {
        return;
    }
    const auto visit = [&](edict_t* e)
    {
        if (!(static_cast<int>(e->v.flags) & FL_MONSTER) || e->v.health <= 0.f)
        {
            return;
        }
        float& done = progs::fieldFloat(e, ofs);
        if (done != 0.f)
        {
            return;
        }
        const char* classname = PR_GetString(e->v.classname);
        const float full      = e->v.max_health >= e->v.health ? e->v.max_health : e->v.health;
        const float m = progs::isTrainingDummy(e) ? 1.f : mgroups::healthMultiplier(classname, mgroups::groupOf(e), full);
        done               = m;
        const float before = e->v.health;
        if (m != 1.f)
        {
            e->v.health = za::max(1.f, za::round(e->v.health * m));
            if (e->v.max_health > 0.f)
            {
                e->v.max_health = za::max(1.f, za::round(e->v.max_health * m));
            }
        }
        if (vr_monster_health_debug.value != 0.f)
        {
            Con_Printf("mhealth %d %s %s: %g -> %g (full %g, x%.3f)\n",
                       NUM_FOR_EDICT(e),
                       classname,
                       mgroups::id(mgroups::groupOf(e)),
                       before,
                       e->v.health,
                       e->v.max_health,
                       m);
        }
    };
    if (static_cast<int>(sv_perf_off.value) & 16)
    {
        progs::forEachEdict(svs.maxclients + 1, visit);
        return;
    }
    // (questopt5-3: the monsters stepped through the edict index's FL_MONSTER bit, not a walk of every edict)
    for (int n = edictindex::nextFlagged(svs.maxclients, FL_MONSTER); n > 0; n = edictindex::nextFlagged(n, FL_MONSTER))
    {
        visit(EDICT_NUM(n));
    }
}

// ChangeYaw turns these once a think, however often one asks (PF_TurnFrom in pr_cmds.c); every other monster as Quake does.
extern "C" int VR_TurnsOnce(edict_t* ent)
{
    return qvr::entclass::isOgre(ent) || qvr::progs::fieldFloatOr(ent, qvr::progs::fields().vr_ag, 0.f) != 0.f ? 1 : 0;
}
