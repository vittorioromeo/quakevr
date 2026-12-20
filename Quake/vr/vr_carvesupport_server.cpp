#include "vr_carvesupport.hpp"
#include "vr_carvesupport_view.hpp"
#include "vr_map_authority.h"
#include "vr_progs.hpp"
#include "cmd.h"

namespace qvr::carvesupport
{
void serverFrame()
{
    if (!VR_HostsWorld())
    {
        return;
    }
    auto* changes = takeChanges();
    if (!changes)
        return;
    const progs::ServerVm vm;
    const func_t          fn = progs::bindings().FireSupportGone;
    for (Item& it : changes->items)
    {
        if (!it.gone || it.served || !fn)
        {
            continue;
        }
        it.served            = true;
        const int       self = pr_global_struct->self, other = pr_global_struct->other;
        const glm::vec3 away = it.wall ? -it.into : glm::vec3{0.f};
        progs::syncGameTime();
        pr_global_struct->self = 0; // world entity
        for (int k = 0; k < 3; k++)
        {
            G_VECTOR(OFS_PARM0)[k] = it.origin[k];
            G_VECTOR(OFS_PARM1)[k] = away[k];
        }
        PR_ExecuteProgram(fn);
        changes->burning        = static_cast<int>(G_FLOAT(OFS_RETURN));
        pr_global_struct->self  = self;
        pr_global_struct->other = other;
    }
}

namespace
{
void support_f()
{
    const float* spots = VR_HostsWorld() ? progs::bindings().fireSpots : nullptr;
    report(spots ? static_cast<int>(*spots) : -1);
}
} // namespace
void registerCommands()
{
    Cmd_AddCommand("vr_carve_support", support_f);
}

} // namespace qvr::carvesupport
