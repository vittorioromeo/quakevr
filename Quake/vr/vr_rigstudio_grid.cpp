#include "vr_rigstudio_grid.hpp"
#include "vr_progs.hpp"
#include "vr_toolgun_armed.hpp"
#include "vr_box3d.hpp"
#include "console.h"
#include "Zancle/Base/Strncmp.hpp"
#include <glm/geometric.hpp>
namespace qvr::rigstudio::grid
{
namespace
{
[[nodiscard]] edict_t* edictOf(int ent)
{
    if (!sv.active || ent <= svs.maxclients || ent >= sv.qcvm.num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(ent);
    return e->free ? nullptr : e;
}

// A studio's stand-in: a monster the studio holds (its aim target's fields set, never hurt). The subject and the grid's
// are held by number; any other is a stray: one saved with a game, or left by a studio that lost track of it.
[[nodiscard]] bool standIn(edict_t* e)
{
    const progs::FieldOffsets& f = progs::fields();
    if (e->free || e->v.takedamage != 0.f || e->v.health <= 0.f ||
        ZA_STRNCMP(PR_GetString(e->v.classname), "monster_", 8) != 0)
    {
        return false;
    }
    return glm::length(progs::fieldVec(e, f.vr_rs_aim)) > 0.f || progs::fieldFloatOr(e, f.vr_rs_aimon, 0.f) != 0.f;
}


void erase(edict_t* e, edict_t* owner, func_t fn)
{
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(owner);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    PR_ExecuteProgram(fn);
}
} // namespace
bool remove(int ent, int seat)
{
    if (!sv.active)
        return false;
    const progs::ServerVm vm;
    auto*                 e     = edictOf(ent);
    auto*                 owner = progs::loopbackPlayer(seat);
    const auto            fn    = progs::findFunction("VR_RigStudio_Remove");
    if (!e || !owner || !fn)
        return false;
    erase(e, owner, fn);
    return true;
}
int spawn(int seat, int tk, int c1, int c2, const glm::vec3& at, float yaw)
{
    if (!progs::loopbackPlayer(seat))
        return 0;
    const progs::ServerVm vm;
    edict_t*              e = box3d::spawnClass(toolgun::armed::kindSpawn(tk),
                                                at,
                                                glm::vec3{0.f, yaw, 0.f},
                                                nullptr,
                                                "weapon",
                                                static_cast<float>(c1),
                                                false,
                                                0.f,
                                                "weapon2",
                                                static_cast<float>(c2));


    if (!e)
        return 0;
    e->v.takedamage = 0.f;
    return NUM_FOR_EDICT(e);
}
// How many stand-ins the map holds (`strays`: those that are neither the subject nor the grid's).
[[nodiscard]] int countStandIns(int* strays, bool (*ownStandIn)(int))
{
    int n = 0, s = 0;
    if (sv.active)
    {
        const progs::ServerVm vm;
        for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
        {
            if (standIn(EDICT_NUM(i)))
            {
                n++;
                s += ownStandIn(i) ? 0 : 1;
            }
        }
    }
    if (strays)
    {
        *strays = s;
    }
    return n;
}

// Every stray stand-in removed with what it owns; returns how many.
int sweepStrays(int seat, bool (*ownStandIn)(int))
{
    if (!sv.active)
    {
        return 0;
    }


    auto* owner = progs::loopbackPlayer(seat);
    if (!owner)
        return 0;
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("VR_RigStudio_Remove");
    int                   n  = 0;
    for (int i = svs.maxclients + 1; fn && i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (standIn(e) && !ownStandIn(i))
        {

            erase(e, owner, fn);
            n++;
        }
    }
    if (n > 0)
    {
        Con_Printf("rigstudio: %d humanoid%s left by an earlier studio removed\n", n, n == 1 ? "" : "s");
    }

    return n;
}


void hold(const Member* members, int count, float yaw, const glm::vec3& at, bool aim, bool dazzle)
{
    const progs::ServerVm      vm;
    const progs::FieldOffsets& f = progs::fields();
    for (int i = 0; i < count; i++)
    {
        edict_t* e = edictOf(members[i].ent);
        if (!e)
        {
            continue;
        }
        e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
        e->v.angles[1]                                         = yaw;
        e->v.takedamage                                        = 0.f;
        // (rigposes: its own aim target, as far from it as the subject's is from the subject: the same pose judged,
        // not one turned towards the subject's target from the side)
        progs::setFieldVec(e, f.vr_rs_aim, at + members[i].offset);
        progs::setFieldFloat(e, f.vr_rs_aimon, aim ? 1.f : 0.f);
        if (f.vr_ag_dazzle_hold >= 0)
        {
            // (rigposes: a scan's too: its Dazzle Shield rows were the stance's measure under the shield's name)
            progs::setFieldFloat(e, f.vr_ag_dazzle_hold, dazzle ? 1.f : 0.f);
        }
    }
}

} // namespace qvr::rigstudio::grid
