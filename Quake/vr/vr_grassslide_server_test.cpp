#include "vr_grassslide_hosted.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_geom.hpp"
#include "world.h"
#include <glm/geometric.hpp>
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
namespace qvr::grass::slidetest::fixture
{
namespace
{
[[nodiscard]] glm::vec3 originOf(const edict_t* e)
{
    return glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
}

[[nodiscard]] glm::vec3 bottomOf(const edict_t* e)
{
    return originOf(e) + glm::vec3{0.f, 0.f, e->v.mins[2]};
}


Body readBody(edict_t* e)
{
    if (!e || e->free)
        return {};
    return {NUM_FOR_EDICT(e), originOf(e), geom::vec(e->v.velocity), bottomOf(e), e->v.angles[1]};
}
} // namespace
Body body(int num)
{
    const progs::ServerVm vm;
    return num > 0 && num < qcvm->num_edicts ? readBody(EDICT_NUM(num)) : Body{};
}
Body nearest(const char* classname, const glm::vec3& to, bool alive, int except)
{
    const progs::ServerVm vm;
    edict_t*              best  = nullptr;
    float                 bestD = 1e30f;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (NUM_FOR_EDICT(e) == except || ZA_STRCMP(PR_GetString(e->v.classname), classname) != 0 ||
            (alive && e->v.health <= 0.f))
        {
            return;
        }
        const float d = glm::length(originOf(e) - to);
        if (d < bestD)
        {
            bestD = d;
            best  = e;
        }
    });
    return readBody(best);
}


void damage(int num, float amount)
{
    const progs::ServerVm vm;
    if (num <= 0 || num >= qcvm->num_edicts)
        return;
    auto* e = EDICT_NUM(num);
    if (e->free)
        return;
    const func_t fn = progs::findFunction("T_Damage");
    if (!fn)
    {
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(e);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(qcvm->edicts);
    G_INT(OFS_PARM2)       = EDICT_TO_PROG(qcvm->edicts);
    G_FLOAT(OFS_PARM3)     = amount;
    server::commandBroadcastBegin();
    PR_ExecuteProgram(fn);
    server::commandBroadcastEnd();
}


int placeOther(int player, glm::vec3 at)
{
    const progs::ServerVm vm;
    for (int i = 0; i < svs.maxclients; ++i)
    {
        auto* e = EDICT_NUM(i + 1);
        if (!svs.clients[i].active || i + 1 == player || e->free)
            continue;
        for (int k = 0; k < 3; ++k)
        {
            e->v.origin[k]   = at[k];
            e->v.velocity[k] = 0.f;
        }
        SV_LinkEdict(e, false);
        return i + 1;
    }
    return 0;
}
void gibs(glm::vec3 nearPoint, za::Vector<glm::vec3>& points)
{
    const progs::ServerVm vm;
    progs::forEachEdict(svs.maxclients + 1,
                        [&](edict_t* e)
    {
        const char* m = PR_GetString(e->v.model);
        if ((ZA_STRSTR(m, "gib") || ZA_STRSTR(m, "progs/h_")) && glm::length(originOf(e) - nearPoint) <= 400.f)
            points.pushBack(bottomOf(e));
    });
}
} // namespace qvr::grass::slidetest::fixture
