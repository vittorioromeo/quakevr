#include "vr_scene_fixture.hpp"
#include "vr_progs.hpp"
#include "vr_trace_server.hpp"
#include <glm/geometric.hpp>
namespace qvr::fixture
{
// The monster nearest you on the server, living or dead (its entity number, 0: none), and where it is.
[[nodiscard]] int nearestMonster(int seat, const bool alive, glm::vec3& at)
{
    if (!sv.active)
    {
        return 0;
    }
    const progs::ServerVm vm;
    const edict_t*        me   = progs::loopbackPlayer(seat);
    int                   best = 0;
    float                 bestD{1e9f};
    for (int i = 1; me && i < qcvm->num_edicts; ++i)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || (e->v.health > 0.f) != alive || !e->v.modelindex)
        {
            continue;
        }
        const glm::vec3 p{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        const float     d = glm::length(p - glm::vec3{me->v.origin[0], me->v.origin[1], me->v.origin[2]});
        if (d < bestD)
        {
            bestD = d;
            best  = i;
            at    = p;
        }
    }
    return best;
}

void launchPlayer(int seat, float up)
{
    progs::ServerVm vm;
    edict_t*        pl = progs::loopbackPlayer(seat);
    if (!pl)
    {
        return;
    }
    pl->v.movetype = MOVETYPE_WALK;
    if (up <= 0.f)
    {
        return; // (walking only: you come down on the floor and stand on it)
    }
    pl->v.velocity[2] = up;
    pl->v.flags       = static_cast<float>(static_cast<int>(pl->v.flags) & ~FL_ONGROUND);
}


void damageFlash(int seat, int amount)
{
    if (auto* player = progs::loopbackPlayer(seat))
    {
        const progs::ServerVm vm;
        player->v.dmg_take += static_cast<float>(amount);
        player->v.dmg_inflictor = EDICT_TO_PROG(player);
    }
}
bool inSolid(const glm::vec3& at)
{
    return worldtrace::contents(at) == CONTENTS_SOLID;
}
} // namespace qvr::fixture
