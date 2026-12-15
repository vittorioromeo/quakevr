#include "vr_closeup_stage.hpp"
#include "vr_progs.hpp"
#include "cmd.h"
#include "console.h"
#include "world.h"
#include <glm/vec2.hpp>
#include <glm/trigonometric.hpp>
#include <glm/geometric.hpp>
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::closeup
{
struct Near
{
    int   num;
    float dist;
};

void stage(int seat, int pairs, const glm::vec3& point, float heading)
{
    auto* player = progs::loopbackPlayer(seat);
    if (!sv.active || !player)
    {
        Con_Printf("vr_debug_closeup: no game running\n");
        return;
    }
    const progs::ServerVm vm;
    // The nearest live monsters, as many as pairs given
    const glm::vec3  you{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    za::Vector<Near> nearest;
    for (int i = 1; i < sv.qcvm.num_edicts; i++)
    {
        edict_t* ent = EDICT_NUM(i);
        if (ent->free || ent == player || !(static_cast<int>(ent->v.flags) & FL_MONSTER) || ent->v.health <= 0.f)
        {
            continue;
        }
        const float d = glm::length(glm::vec3{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]} - you);
        nearest.pushBack({i, d});
    }
    // (a few: a selection by repeated minimum)
    za::Vector<int> chosen;
    for (int p = 0; p < pairs && !nearest.empty(); p++)
    {
        za::SizeT best = 0;
        for (za::SizeT k = 1; k < nearest.size(); k++)
        {
            if (nearest[k].dist < nearest[best].dist)
            {
                best = k;
            }
        }
        chosen.pushBack(nearest[best].num);
        nearest[best] = nearest.back();
        nearest.popBack();
    }
    // In the order they were made (the first spawned the first pair)
    for (za::SizeT a = 0; a < chosen.size(); a++)
    {
        for (za::SizeT b = a + 1; b < chosen.size(); b++)
        {
            if (chosen[b] < chosen[a])
            {
                const int t = chosen[a];
                chosen[a]   = chosen[b];
                chosen[b]   = t;
            }
        }
    }
    const float     yaw = glm::radians(heading);
    const glm::vec2 fwd{za::cos(yaw), za::sin(yaw)};
    const glm::vec2 side{fwd.y, -fwd.x}; // (right of the level forward)
    const glm::vec2 head{point.x, point.y};
    for (za::SizeT k = 0; k < chosen.size(); k++)
    {
        edict_t*        ent  = EDICT_NUM(chosen[k]);
        const float     dist = Q_atof(Cmd_Argv(1 + static_cast<int>(k) * 2));
        const float     offs = Q_atof(Cmd_Argv(2 + static_cast<int>(k) * 2));
        const glm::vec2 at   = head + fwd * dist + side * offs;
        ent->v.origin[0]     = at.x;
        ent->v.origin[1]     = at.y;
        ent->v.angles[1]     = glm::degrees(za::atan2(-fwd.y, -fwd.x)); // facing you
        ent->v.velocity[0] = ent->v.velocity[1] = 0.f;
        SV_LinkEdict(ent, false);
        Con_Printf("vr_debug_closeup: %s (%d) at %.0f along, %.0f right: %.0f %.0f %.0f\n",
                   PR_GetString(ent->v.classname),
                   chosen[k],
                   dist,
                   offs,
                   ent->v.origin[0],
                   ent->v.origin[1],
                   ent->v.origin[2]);
    }
}
} // namespace qvr::closeup
