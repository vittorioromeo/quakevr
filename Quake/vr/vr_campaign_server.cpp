#include "Zancle/Math/MinMax.hpp"
#include "vr_files.hpp"
#include "vr_save_context.hpp"
#include "vr_active_package.hpp"
#include "vr_runsetup.hpp"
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

extern "C" void VR_SaveContext(char* out, za::SizeT size, const char* title, double mapTime)
{
    const za::String& sha = qvr::mapinstall::active();
    char              packageTitle[64];
    qvr::saves::packageTitleNow(sha.cStr(), packageTitle, sizeof(packageTitle));
    char mapTitle[64];
    q_strlcpy(mapTitle, title, sizeof(mapTitle));
    for (char* p = mapTitle; *p; ++p)
    {
        if (*p == '\n' || *p == '\r')
        {
            *p = ' ';
        }
    }
    for (char* p = packageTitle; *p; ++p)
    {
        if (*p == '\n' || *p == '\r')
        {
            *p = ' ';
        }
    }
    // (the player's health, armor and time into the level: the Load Autosave menu's second line)
    // Quake records the host character regardless of which local seat opened the menu.
    const auto* host = qvr::progs::playerBySlot(0);
    q_snprintf(out,
               size,
               "// qvr_campaign %d\n// qvr_package%s%s\n// qvr_package_title%s%s\n// qvr_map_title %s\n// qvr_player %d %d %.1f\n",
               VR_ActiveCampaign(),
               sha.size() ? " " : "",
               sha.cStr(),
               packageTitle[0] ? " " : "",
               packageTitle,
               mapTitle,
               host ? static_cast<int>(host->v.health) : 0,
               host ? static_cast<int>(host->v.armorvalue) : 0,
               mapTime);
    q_strlcat(out, qvr::runsetup::saveLine(), size); // the run's choices (// qvr_run: vr_runsetup.cpp, read on its load)
    q_strlcat(out, qvr::runsetup::settingsLine(), size); // ... and the settings changed since (// qvr_settings)
}

extern "C" void VR_AutosaveRotate(const char* path)
{
    const int slots = za::max(1, za::min(9, static_cast<int>(qvr::vr_autosave_slots.value)));
    char      base[MAX_OSPATH];
    COM_StripExtension(path, base, sizeof(base));
    const auto slotPath = [&base](int k) -> za::String
    {
        char out[MAX_OSPATH];
        if (k == 1)
        {
            q_snprintf(out, sizeof(out), "%s.sav", base);
        }
        else
        {
            q_snprintf(out, sizeof(out), "%s@%d.sav", base, k);
        }
        return za::String{out};
    };
    // The newest is not there (the autosave before could not be written: a full disk): its place is free, and moving
    // the older ones on at each failure would drop them all.
    if (!qvr::files::exists(slotPath(1).cStr()))
    {
        return;
    }
    // The oldest kept replaced, those past the slots too (vr_autosave_slots lowered); then each one a slot older (the
    // <save>.addon with it; the file's time kept: the newest is still Continue's).
    for (int k = 9; k >= za::max(2, slots); --k)
    {
        const za::String old = slotPath(k);
        if (qvr::files::exists(old.cStr()))
        {
            qvr::files::remove(old.cStr());
        }
        if (qvr::files::exists((old + ".addon").cStr()))
        {
            qvr::files::remove((old + ".addon").cStr());
        }
    }
    for (int k = slots - 1; k >= 1; --k)
    {
        const za::String from = slotPath(k);
        if (!qvr::files::exists(from.cStr()))
        {
            continue;
        }
        const za::String to = slotPath(k + 1);
        if (!qvr::files::rename(from.cStr(), to.cStr()))
        {
            Con_Printf("Autosave: %s could not be moved to %s\n", from.cStr(), to.cStr());
            continue;
        }
        if (qvr::files::exists((to + ".addon").cStr()))
        {
            qvr::files::remove((to + ".addon").cStr());
        }
        if (qvr::files::exists((from + ".addon").cStr()))
        {
            (void)qvr::files::rename((from + ".addon").cStr(), (to + ".addon").cStr());
        }
    }
}
