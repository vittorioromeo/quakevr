#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "progs.h"
#include "server.h"
#include "vr_progs.hpp"
#include "vr_poselineup_probe.hpp"
#include "Zancle/Base/Strcmp.hpp"

namespace qvr::poselineup
{
int observeLineup(const char* spawn, glm::vec3 (&now)[24], int& weaponsHeld)
{
    const progs::ServerVm vm;
    int                   found = 0;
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
    weaponsHeld = 0;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (!e->free && ZA_STRCMP(PR_GetString(e->v.classname), "vr_ag_weapon") == 0)
        {
            const edict_t* o = PROG_TO_EDICT(e->v.owner);
            weaponsHeld += static_cast<int>(o != qcvm->edicts && !o->free && !ZA_STRCMP(PR_GetString(o->v.model), spawn));
        }
    }
    return found;
}
} // namespace qvr::poselineup
