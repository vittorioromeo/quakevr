#include "vr_progs.hpp"
#include "vr_weaponwheel.hpp"
#include "vr_flatholster.hpp"
#include "vr_weaponwheel_pick.hpp"
#include "cmd.h"
#include <stdlib.h>
namespace qvr::weaponwheel
{
// What the first player's hand `hand` holds from the pouch (QC VR_Wheel_TestHeld: 0 nothing, 1 a grenade, 2 a
// multi-grenade; + 10 armed; + 100 x the quick grenade's phase). Single player.
[[nodiscard]] int heldCode(int hand)
{
    if (!sv.active)
    {
        return -1;
    }
    const progs::ServerVm vm;
    return static_cast<int>(progs::qcFloat(progs::findFunction("VR_Wheel_TestHeld"), static_cast<float>(hand)));
}

// The hand grenades a pick put back, + 1000 x the put-backs refused (QC VR_Wheel_TestStow; grenhold). Single player.
[[nodiscard]] int stowCode()
{
    if (!sv.active)
    {
        return -1;
    }
    const progs::ServerVm vm;
    return static_cast<int>(progs::qcFloat(progs::findFunction("VR_Wheel_TestStow")));
}

// "vr_wheel_pick <hand> <slot>": a client's pick (the holsters' provider), on the server: QC VR_Wheel_Pick with `self`
// his player.
void serverPick_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || !host_client->edict || Cmd_Argc() != 3)
    {
        return;
    }
    const int hand = atoi(Cmd_Argv(1)), slot = atoi(Cmd_Argv(2));
    if ((hand != 0 && hand != 1) || slot < keyMultiGrenade || slot >= flatholster::holsterSlots)
    {
        return;
    }
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("VR_Wheel_Pick");
    if (!fn)
    {
        return;
    }
    const int   self = pr_global_struct->self;
    const float parm[2]{G_FLOAT(OFS_PARM0), G_FLOAT(OFS_PARM1)};
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(host_client->edict);
    G_FLOAT(OFS_PARM0)     = static_cast<float>(hand);
    G_FLOAT(OFS_PARM1)     = static_cast<float>(slot);
    PR_ExecuteProgram(fn);
    pr_global_struct->self = self;
    G_FLOAT(OFS_PARM0) = parm[0], G_FLOAT(OFS_PARM1) = parm[1];
}


void registerPick()
{
    Cmd_AddCommand_ClientCommand("vr_wheel_pick", serverPick_f);
}
} // namespace qvr::weaponwheel
