#include "vr_ragtest.hpp"
#include "net.h"
#include "vr_server.hpp"
#include "vr_menu_server.hpp"
#include "vr_progs.hpp"
#include "vr_cheats_scene.hpp"
namespace qvr::menuserver
{
namespace
{
int playerBits(int seat)
{
    return cheats::playerBits(progs::loopbackPlayer(seat));
}
bool stationaryInput(int seatIndex)
{
    const int slot = seat::serverSlot(seatIndex);
    if (slot < 0)
        return false;
    const auto& cmd = svs.clients[slot].cmd;
    return cmd.forwardmove == 0.f && cmd.sidemove == 0.f;
}
// Only the single player live preview queries this. A menu command can run outside any VM.
bool monsterHunting()
{
    if (!sv.active || svs.maxclients != 1)
        return false;
    const progs::ServerVm vm;
    const edict_t*        player = progs::playerBySlot(0);
    if (!player)
    {
        return false;
    }
    const int target = EDICT_TO_PROG(player);
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (!e->free && (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f && e->v.enemy == target)
        {
            return true;
        }
    }
    return false;
}


} // namespace
void registerQueries()
{
    bind({monsterHunting, playerBits, stationaryInput, server::localContacts, progs::qcTestsPresent, ragtest::rowCount, ragtest::row});
}
} // namespace qvr::menuserver
