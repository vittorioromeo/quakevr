#include "vr_walltorch.hpp"
#include "vr_progs.hpp"
#include "vr_geom.hpp"
#include "vr_engine_server.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "console.h"
#include "host.h"
#include <glm/geometric.hpp>
#include <stdio.h>
#include <stdlib.h>
using namespace qvr;
void walltorch::restoreAfterLoad()
{
    if (vr_walltorch.value == 0.f || !sv.worldmodel || !sv.worldmodel->entities)
    {
        return;
    }
    const func_t spawn = progs::findFunction("light_torch_small_walltorch");
    if (!spawn)
    {
        return;
    }
    // The torches the save has: where they hung.
    za::Vector<glm::vec3> have;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (ZA_STRCMP(PR_GetString(e->v.classname), "light_torch_small_walltorch") != 0)
        {
            return;
        }
        const eval_t* home = GetEdictFieldValueByName(e, "wt_home");
        have.pushBack(home ? geom::vec(home->vector) : geom::vec(e->v.origin));
    });
    // The map's (its entities as they were spawned, the skill's and deathmatch's taken out as ED_LoadFromFile does).
    int         restored = 0;
    const char* data     = sv.worldmodel->entities;
    while ((data = COM_Parse(data)) != nullptr && com_token[0] == '{')
    {
        const char* block = data;
        za::String  classname;
        glm::vec3   origin{0.f};
        int         spawnflags = 0;
        while ((data = COM_Parse(data)) != nullptr && com_token[0] != '}')
        {
            const za::String key = com_token;
            data                 = COM_Parse(data);
            if (!data)
            {
                break;
            }
            if (key == "classname")
            {
                classname = com_token;
            }
            else if (key == "origin")
            {
                sscanf(com_token, "%f %f %f", &origin.x, &origin.y, &origin.z);
            }
            else if (key == "spawnflags")
            {
                spawnflags = atoi(com_token);
            }
        }
        if (!data)
        {
            break;
        }
        if (classname != "light_torch_small_walltorch")
        {
            continue;
        }
        if (deathmatch.value ? (spawnflags & SPAWNFLAG_NOT_DEATHMATCH)
                             : (current_skill == 0 && (spawnflags & SPAWNFLAG_NOT_EASY)) ||
                                   (current_skill == 1 && (spawnflags & SPAWNFLAG_NOT_MEDIUM)) ||
                                   (current_skill >= 2 && (spawnflags & SPAWNFLAG_NOT_HARD)))
        {
            continue;
        }
        const bool found = za::anyOf(have.begin(), have.end(), [&](const glm::vec3& h) {
            return glm::distance(h, origin) < 0.5f;
        });
        if (found)
        {
            continue;
        }
        edict_t* ent = ED_Alloc();
        ED_ParseEdict(block, ent);
        pr_global_struct->self = EDICT_TO_PROG(ent);
        pr_global_struct->time = qcvm->time;
        PR_ExecuteProgram(spawn);
        restored++;
    }
    if (restored > 0)
    {
        Con_DPrintf("wall torch: %d put back on their walls (a save without them)\n", restored);
    }
}
