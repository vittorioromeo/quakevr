#include "net.h"
#include "vr_menu_server.hpp"
#include "vr_progs.hpp"
#include "Zancle/Base/Strcmp.hpp"
namespace qvr::menuserver
{
bool cheatEnabled(int seat, const char* command)
{
    const edict_t* player = progs::loopbackPlayer(seat);
    if (!command || !player)
    {
        return false;
    }
    const int flags = static_cast<int>(player->v.flags);
    if (!ZA_STRCMP(command, "god"))
    {
        return (flags & FL_GODMODE) != 0;
    }
    if (!ZA_STRCMP(command, "notarget"))
    {
        return (flags & FL_NOTARGET) != 0;
    }
    if (!ZA_STRCMP(command, "noclip"))
    {
        return static_cast<int>(player->v.movetype) == MOVETYPE_NOCLIP;
    }
    if (!ZA_STRCMP(command, "fly"))
    {
        return static_cast<int>(player->v.movetype) == MOVETYPE_FLY;
    }
    return false;
}
bool stationaryInput(int seatIndex)
{
    const int slot = seat::serverSlot(seatIndex);
    if (slot < 0)
        return false;
    const auto& cmd = svs.clients[slot].cmd;
    return cmd.forwardmove == 0.f && cmd.sidemove == 0.f;
}
bool allLocal()
{
    if (!svs.clients)
        return false;
    for (int i = 0; i < svs.maxclients; ++i)
    {
        const auto& c = svs.clients[i];
        if (c.active && c.netconnection && !NET_QSocketIsLocal(c.netconnection))
            return false;
    }
    return true;
}
bool deathmatchGame()
{
    return deathmatch.value != 0.f;
}
bool noMonsters()
{
    return sv.nomonsters;
}
bool qcTestsPresent()
{
    return progs::qcTestsPresent();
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


} // namespace qvr::menuserver
