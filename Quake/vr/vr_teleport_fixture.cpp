#include "vr_teleport_fixture.hpp"
#include "vr_progs.hpp"
#include "world.h"
#include "mathlib.h"
namespace qvr::teleportfixture
{
void place(int seat)
{
    auto* p = progs::loopbackPlayer(seat);
    if (!p)
        return;
    progs::ServerVm serverVm;
    const float     at[3] = {0.f, -288.f, 25.f};
    for (int k = 0; k < 3; k++)
    {
        p->v.origin[k] = p->v.oldorigin[k] = at[k];
        p->v.velocity[k]                   = 0.f;
    }
    p->v.angles[PITCH] = p->v.angles[ROLL] = p->v.v_angle[PITCH] = p->v.v_angle[ROLL] = 0.f;
    p->v.angles[YAW] = p->v.v_angle[YAW] = 90.f;
    p->v.fixangle                        = 1;
    SV_LinkEdict(p, true);
}

} // namespace qvr::teleportfixture
