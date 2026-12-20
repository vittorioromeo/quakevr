#include "console.h"
#include "vr_hull.hpp"
#include "vr_local_motion.hpp"
#include "vr_progs.hpp"
#include "net.h"
#include "vr_geom.hpp"
#include "host.h"
namespace qvr::seat
{
// The server slot seat s's loopback has (-1: none).
[[nodiscard]] int serverSlot(const int s)
{
    if (s < 0 || !sv.active || !svs.clients)
    {
        return -1;
    }
    for (int i = 0; i < svs.maxclients; i++)
    {
        if (svs.clients[i].netconnection && NET_QSocketLocalSeat(svs.clients[i].netconnection) == s)
        {
            return i;
        }
    }
    return -1;
}

} // namespace qvr::seat
namespace qvr::localmotion
{
void printStance(int seat)
{
    const progs::ServerVm vm; // hull stance queries resolve the edict in the active VM
    if (auto* pl = progs::loopbackPlayer(seat))
        Con_Printf("seated: server stand %.2f, crouched %d, prone %d, view height %.1f\n",
                   progs::fieldFloatOr(pl, progs::fields().vr_stand, -1.f),
                   hull::isCrouched(pl) ? 1 : 0,
                   hull::isProne(pl) ? 1 : 0,
                   pl->v.view_ofs[2]);
}
int activeEntity(int seat)
{
    return progs::clientSlot(progs::loopbackPlayer(seat)) + 1;
}
float shoveSpeed(int seat)
{
    auto* player = progs::loopbackPlayer(seat);
    return player ? progs::fieldFloatOr(player, progs::fields().vr_eshove_speed, 0.f) : 0.f;
}
Sample hosted(int seat)
{
    const auto* player = progs::loopbackPlayer(seat);
    if (!player)
        return {};
    const auto& v = player->v;
    return {geom::vec(v.origin),
            geom::vec(v.velocity),
            geom::vec(v.mins),
            geom::vec(v.maxs),
            static_cast<int>(v.waterlevel),
            (static_cast<int>(v.flags) & FL_ONGROUND) != 0,
            v.health > 0.f,
            static_cast<int>(v.movetype) == MOVETYPE_NOCLIP,
            true,
            static_cast<int>(v.movetype) == MOVETYPE_WALK};
}
void registerHost()
{
    attachHost({seat::serverSlot, hosted, shoveSpeed, activeEntity, printStance});
}
} // namespace qvr::localmotion
