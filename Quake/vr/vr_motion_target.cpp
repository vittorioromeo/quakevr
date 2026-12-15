#include "vr_motion_target.hpp"
#include "vr_progs.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include <glm/geometric.hpp>
namespace qvr::motion::review
{
bool ghostTarget(int seat, const char* wanted, glm::vec3& target)
{
    const auto* player = progs::loopbackPlayer(seat);
    if (!player)
        return false;
    const progs::ServerVm vm;
    const glm::vec3       from{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    float                 best  = 1e9f;
    bool                  found = false;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (ZA_STRCMP(wanted, progs::targetClass(e)) != 0)
        {
            return;
        }
        const glm::vec3 o{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        if (const float d = glm::distance(o, from); d < best)
        {
            best   = d;
            target = o;
            found  = true;
        }
    });
    return found;
}

} // namespace qvr::motion::review
