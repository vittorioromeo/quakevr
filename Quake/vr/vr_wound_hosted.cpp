#include "vr_selfshot.hpp"
#include "vr_progs.hpp"
#include "vr_wound_hosted.hpp"
#include "vr_engine_server.hpp"
#include "console.h"
namespace qvr::wounds
{
int visitDummies(int maxEntities, za::FunctionRef<void(int)> f)
{
    if (!sv.active)
        return -1;
    const progs::ServerVm vm;
    int                   found = 0;
    for (int i = 1; i < qcvm->num_edicts && i < maxEntities; ++i)
    {
        auto* ed = EDICT_NUM(i);
        if (!ed->free && progs::isTrainingDummy(ed))
        {
            ++found;
            f(i);
        }
    }
    return found;
}
void spawnRestGib(int seat)
{
    const auto* p  = progs::loopbackPlayer(seat);
    const int   mi = sv.active ? SV_ModelIndex("progs/gib1.mdl") : 0;
    if (!mi || !p)
    {
        Con_Printf("gib_rest_test: no game or no gib model\n");
        return;
    }

    const progs::ServerVm vm;
    edict_t*              g = ED_Alloc();
    g->v.classname          = PR_SetConstEngineString("gib");
    g->v.model              = PR_SetEngineString(sv.model_precache[mi]);
    g->v.modelindex         = static_cast<float>(mi);
    g->v.movetype           = MOVETYPE_NONE;
    g->v.solid              = SOLID_NOT;
    for (int k = 0; k < 3; k++)
    {
        g->v.origin[k] = p->v.origin[k];
    }
    SV_LinkEdict(g, false);
    Con_Printf("gib_rest_test: a gib (entity %d) at %.0f %.0f %.0f\n",
               NUM_FOR_EDICT(g),
               static_cast<double>(g->v.origin[0]),
               static_cast<double>(g->v.origin[1]),
               static_cast<double>(g->v.origin[2]));
}
} // namespace qvr::wounds
namespace qvr::drips
{
[[nodiscard]] bool onServer(int num)
{
    return sv.active && num > 0 && num < sv.qcvm.num_edicts;
}


Wound sampleWound(int num)
{
    if (!onServer(num))
        return {};
    const progs::ServerVm vm;
    const auto*           ed    = EDICT_NUM(num);
    const bool            alive = !ed->free && (static_cast<int>(ed->v.flags) & FL_MONSTER) && ed->v.health > 0.f;
    return {alive ? ed->v.health : 0.f, ed->free || !ed->v.model};
}
// (The test's: QC's test aids (vr_test_hurt) aim at entity `num` alone; 0 the nearest again.)
void testOnly(int num)
{
    if (!sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    if (const func_t fn = progs::findFunction("VR_TestOnly"))
    {
        G_INT(OFS_PARM0) = EDICT_TO_PROG(EDICT_NUM(onServer(num) ? num : 0));
        PR_ExecuteProgram(fn);
    }
}

// (The test's: a monster hurt without a blow.)
void setHealth(int num, float health)
{
    if (onServer(num))
    {
        progs::ServerVm serverVm;
        EDICT_NUM(num)->v.health = health;
    }
}

} // namespace qvr::drips

namespace qvr::wounds
{
extern constexpr Host operations{.sample       = drips::sampleWound,
                                 .visitDummies = visitDummies,
                                 .spawnRestGib = spawnRestGib,
                                 .testOnly     = drips::testOnly,
                                 .setHealth    = drips::setHealth,
                                 .notePrecise  = selfshot::notePreciseWound};
}
