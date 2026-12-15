#include "vr_progs.hpp"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "server.h"
#include "vr_api_content.h"
#include "vr_scenario.hpp"
#include "vr_campaign_hosted.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
namespace qvr::campaign
{
bool loadNeedsDisconnect()
{
    return svs.maxclients != 1 || coop.value != 0.f || deathmatch.value != 0.f;
}
SaveOwner saveOwner()
{
    // Quake writes the host's character into the save summary, independent of the menu's seat.
    const auto* host = svs.clients ? progs::playerEdict() : nullptr;
    return host ? SaveOwner{static_cast<int>(host->v.health), static_cast<int>(host->v.armorvalue)} : SaveOwner{};
}
} // namespace qvr::campaign
// Host_Map_f, the old server shut down (no game runs): the tutorial is always a single-player game of Quake's campaign,
// however it is started (the start flow, the menus, the hub's button, the console). The author, 2026-11-23: after a
// multiplayer test scene it kept the scene's client slots (maxplayers 4), and it behaved oddly. One player (the network
// closed: MaxPlayers_f's way), no deathmatch, coop or teamplay, FrikBot's coop bots not brought back (scratch1), an mp
// scene's slots not put back later, Quake the hub's chosen campaign (vr_activestartpaknameidx; the game folders are
// Quake's already: VR_CanLoadCampaignMap).
extern "C" void VR_TutorialSinglePlayer(const char* map)
{
    if (q_strcasecmp(map, "vrtutorial") && q_strcasecmp(map, "vrtutorial.bsp"))
    {
        return;
    }
    qvr::scenario::dropSlots();
    cvar_t* const teamplayVar = Cvar_FindVar("teamplay");
    cvar_t* const bots        = Cvar_FindVar("scratch1");
    const bool    multi       = svs.maxclients > 1 || deathmatch.value != 0.f || coop.value != 0.f ||
                                (teamplayVar && teamplayVar->value != 0.f) || (bots && bots->value != 0.f);
    if (multi)
    {
        Con_Printf("VR: the tutorial: a single-player game (was %d players, deathmatch %g, coop %g, teamplay %g)\n",
                   svs.maxclients,
                   deathmatch.value,
                   coop.value,
                   teamplayVar ? teamplayVar->value : 0.f);
    }
    if (svs.maxclients > 1)
    {
        svs.maxclients = 1;
        Cbuf_AddText("listen 0\n"); // (as `maxplayers 1` does; a no-op while nothing listens)
    }
    Cvar_SetQuick(&deathmatch, "0");
    Cvar_SetQuick(&coop, "0");
    if (teamplayVar && teamplayVar->value != 0.f)
    {
        Cvar_SetQuick(teamplayVar, "0");
    }
    if (bots && bots->value != 0.f)
    {
        Cvar_SetQuick(bots, "0");
    }
    if (qvr::vr_activestartpaknameidx.value != 0.f)
    {
        Cvar_SetValueQuick(&qvr::vr_activestartpaknameidx, 0);
    }
}
