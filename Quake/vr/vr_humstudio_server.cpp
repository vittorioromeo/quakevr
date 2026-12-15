#include "vr_humstudio_lineup.hpp"
#include "vr_progs.hpp"
#include "console.h"
namespace qvr::humlook
{
bool arrangeLineup(int seat, const char* name, int kind, int options, float turn)
{
    const progs::ServerVm vm;
    const func_t          fn     = progs::findFunction(name);
    edict_t*              player = progs::loopbackPlayer(seat);
    if (!fn || !player)
    {
        Con_Printf("humstudio: no lineup (QC %s)\n", name);
        return false;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(player);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(player);
    G_FLOAT(OFS_PARM1)     = static_cast<float>(kind);
    G_FLOAT(OFS_PARM2)     = static_cast<float>(options);
    G_FLOAT(OFS_PARM3)     = turn;
    PR_ExecuteProgram(fn);
    return true;
}

} // namespace qvr::humlook
