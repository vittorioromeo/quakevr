#include "vr_teleport_fixture.hpp"
#include "vr_progs.hpp"
#include "world.h"
#include "mathlib.h"
#include "strl_fn.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
namespace qvr::teleportfixture
{
void triggers(za::Vector<Trigger>& out)
{
    progs::ServerVm vm;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (static_cast<int>(e->v.solid) != SOLID_TRIGGER)
            return;
        const char* name = PR_GetString(e->v.classname);
        if (ZA_STRNCMP(name, "trigger_", 8))
            return;
        Trigger t{};
        t.index      = NUM_FOR_EDICT(e);
        t.teleporter = !ZA_STRCMP(name, "trigger_teleport") && PR_GetString(e->v.target)[0];
        q_strlcpy(t.name, name, sizeof(t.name));
        for (int k = 0; k < 3; ++k)
        {
            t.mins[k] = e->v.absmin[k];
            t.maxs[k] = e->v.absmax[k];
        }
        out.pushBack(t);
    });
}

void place(int seat, const glm::vec3& at, float yaw, bool touch)
{
    auto* p = progs::loopbackPlayer(seat);
    if (!p)
        return;
    progs::ServerVm serverVm;
    for (int k = 0; k < 3; k++)
    {
        p->v.origin[k] = p->v.oldorigin[k] = at[k];
        p->v.velocity[k]                   = 0.f;
    }
    p->v.angles[PITCH] = p->v.angles[ROLL] = p->v.v_angle[PITCH] = p->v.v_angle[ROLL] = 0.f;
    p->v.angles[YAW] = p->v.v_angle[YAW] = yaw;
    p->v.fixangle                        = 1;
    SV_LinkEdict(p, touch);
}


extern const Fixture serverFixture{triggers, place};
} // namespace qvr::teleportfixture
