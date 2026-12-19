// Authoritative map transitions, including save loads and hub portals.
#include "vr_campaign_hosted.hpp"
#include "vr_campaign_files.hpp"
#include "vr_campaign_registry.hpp"
#include "vr_clientworld.hpp"
#include "vr_gamepaths.hpp"
#include "vr_runsetup.hpp"
#include "vr_shared_world.hpp"
#include "vr_svstatus.hpp"
#include "vr_ad.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "host.h"
#include "server.h"
#include "cvars/vr_cvars_misc_a.hpp"
#include "vr_api_fs.h"
#include "vr_api_content.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
namespace
{
using qvr::catalog::Campaign;
using qvr::catalog::campaignAt;
using qvr::catalog::campaignStatus;
using qvr::catalog::missingLanguage;
using qvr::catalog::missingRequirement;
using qvr::catalog::publishCampaign;
using qvr::catalog::soloOnly;
using qvr::files::gameDirAlreadyAdded;
using qvr::files::vrGameDir;
struct HubSelection
{
    double lastAttempt = -10.0;
};
qvr::seat::SharedWorld<HubSelection, qvr::seat::Replication::Authoritative> hubSelection{"campaign portal cooldown"};
void                                                                        updateMapContext(const char* map)
{
    char source[MAX_OSPATH] = {};
    if (COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        VR_GameFolderName(com_filesource, source, sizeof(source));
    }
    Cvar_SetROM("vr_honey_context", !q_strcasecmp(source, "honey") ? "1" : "0");
}
} // namespace
namespace qvr::campaign
{
bool campaignMultiplayerRequested()
{
    return Cvar_VariableValue("coop") || Cvar_VariableValue("deathmatch") || qvr::svstatus::local().capacity > 1;
}

bool selectCampaign(int selected, bool developer, bool start, bool syncHub)
{
    if (selected < 0 || selected >= qvr::catalog::count)
    {
        return false;
    }
    Campaign& c = campaignAt(selected);
    if (c.status != 1)
    {
        Con_Printf("VR: %s is %s. Supply its complete owned data in <basedir>/%s; detected source %s.\n",
                   c.folder,
                   campaignStatus(selected),
                   c.folder,
                   c.root[0] ? c.root : "none");
        return false;
    }
    if (const char* need = missingRequirement(selected))
    {
        Con_Printf("VR: %s needs %s too (it plays by its rules): %s is %s here (<basedir>/%s).\n",
                   c.title,
                   need,
                   need,
                   campaignStatus(qvr::ad::campaignIndex),
                   campaignAt(qvr::ad::campaignIndex).folder);
        return false;
    }
    if (soloOnly(selected) && campaignMultiplayerRequested())
    {
        Con_Printf("VR: %s native readiness covers single-player. Multiplayer context/join/respawn behavior is not accepted; set coop 0, deathmatch 0 and maxplayers 1 before starting.\n",
                   c.title);
        if (!developer)
        {
            return false;
        }
    }
    const char* firstMissing    = "none";
    const int   languageMissing = selected >= 3 ? missingLanguage(selected, &firstMissing) : 0;
    if (languageMissing)
    {
        Con_Printf("VR: %s language data incomplete: %d missing identifiers (first %s). Supply updated owned rerelease id1/pak*.pak via -basedir, or enable store discovery. Local translations override supplied strings.\n",
                   c.folder,
                   languageMissing,
                   firstMissing);
        if (!developer)
        {
            return false;
        }
    }
    if (!c.nativeReady && !developer)
    {
        Con_Printf("VR: %s native support in progress; campaign play is not ready. Developer testing: vr_campaign_native %s.\n",
                   c.folder,
                   c.folder);
        return false;
    }
    if (!c.nativeReady)
    {
        Con_Printf("VR: developer native launch of %s: support in progress, gameplay/progression incomplete.\n", c.folder);
    }
    const bool changed = VR_ActiveCampaign() != selected;
    qvr::catalog::select(selected);
    qvr::catalog::setDeveloperNative(developer && selected >= 3); // (only the native campaigns have gates it opens)
    publishCampaign(syncHub);
    if (changed || !gameDirAlreadyAdded(vrGameDir))
    {
        VR_ReloadVRGameKeepCampaign();
    }
    if (start)
    {
        Cbuf_InsertText(va("map %s\n", c.start));
    }
    return true;
}

} // namespace qvr::campaign
using qvr::campaign::campaignMultiplayerRequested;
using qvr::campaign::selectCampaign;
extern "C" int VR_CampaignUnavailable(int index)
{
    return index < 0 || index >= qvr::catalog::count || campaignAt(index).status != 1 || missingRequirement(index) ||
           !campaignAt(index).nativeReady || (index >= 3 && missingLanguage(index)) ||
           (soloOnly(index) && campaignMultiplayerRequested());
}

extern "C" void VR_SelectCampaign(int index)
{
    selectCampaign(index, false, true);
}
extern "C" int VR_SelectCampaignNoMap(int index)
{
    return !VR_CampaignUnavailable(index) && selectCampaign(index, false, false, false) ? 1 : 0;
}
// (vr_scenario's add-on maps: an experimental campaign is selected the developer's way, as `vr_campaign_native` and a
// -game start do; VR_SelectCampaignNoMap refuses it, so once another campaign was selected AD's maps were never found.)
extern "C" int VR_SelectCampaignNoMapNative(int index)
{
    return VR_CampaignInstalled(index) && selectCampaign(index, index >= 3 && !campaignAt(index).nativeReady, false, false)
               ? 1
               : 0;
}
extern "C" int VR_CanLoadCampaignMap(const char* map)
{
    if (!gameDirAlreadyAdded(vrGameDir))
    {
        return 1;
    }
    if (VR_IsVrMap(map))
    {
        return VR_ActiveCampaign() == 0 || selectCampaign(0, false, false, false);
    }
    int requested = VR_CampaignForMap(map);
    if (!ZA_STRCMP(map, "start") && VR_ActiveCampaign() <= 2)
    {
        const int legacy = static_cast<int>(qvr::vr_activestartpaknameidx.value);
        if ((legacy < 0 || legacy >= qvr::catalog::count) && legacy != VR_HUB_ARENA)
        {
            Con_Printf("VR: invalid campaign index %d; choose a campaign first.\n", legacy);
            return 0;
        }
        // (3 and over: the hub's choice of a campaign with a game folder of its own, which only its teleporter starts:
        // VR_CanChangeCampaignMap; "start" is then the running campaign's)
        requested = legacy <= 2 ? legacy : VR_ActiveCampaign();
    }
    if (campaignAt(requested).status != 1 || requested != VR_ActiveCampaign() ||
        (requested >= 3 && !qvr::catalog::developerNative() &&
         (!campaignAt(requested).nativeReady || missingLanguage(requested) ||
          (soloOnly(requested) && campaignMultiplayerRequested()))))
    {
        return selectCampaign(requested, qvr::catalog::developerNative(), false);
    }
    updateMapContext(map);
    return 1;
}

namespace
{
// A save's campaign (its vr_save_campaign global, world.qc), -1 when it has none.
int savedCampaignKey(const char* text)
{
    const char* context = ZA_STRSTR(text, "\"vr_save_campaign\"");
    if (!context)
    {
        return -1;
    }
    COM_Parse(context + ZA_STRLEN("\"vr_save_campaign\""));
    const int saved = Q_atoi(com_token);
    return saved >= 0 && saved < qvr::catalog::count ? saved : -1;
}

} // namespace

// `load`: the save's map in the save's campaign (VR_CanLoadCampaignSave made it the active one): a save belongs to the
// campaign it was played in, never to the one its map's name suggests. A save without the key: the map's own check.
extern "C" int VR_CanLoadSaveMap(const char* map, const char* text, int* spawnCampaign)
{
    *spawnCampaign  = -1;
    const int saved = savedCampaignKey(text);
    if (!gameDirAlreadyAdded(vrGameDir) || VR_IsVrMap(map) || saved < 0)
    {
        return VR_CanLoadCampaignMap(map);
    }
    if (saved != VR_ActiveCampaign() && !selectCampaign(saved, saved >= 3 && !campaignAt(saved).nativeReady, false))
    {
        return 0;
    }
    updateMapContext(map);
    *spawnCampaign = saved;
    return 1;
}

// SV_SpawnServer (every spawn: map, changelevel, restart, load): the map against the campaign already chosen, never a
// switch. A switch rebuilds the game folders and shuts the server down, which cannot happen inside a spawn (the
// server's progs are switched in: PR_SwitchQCVM's "already active"); map and load choose the campaign before they
// disconnect (VR_CanLoadCampaignMap), changelevel within the campaigns that share their folders
// (VR_CanChangeCampaignMap). Quake, Scourge of Armagon and Dissolution of Eternity share theirs, so a mismatch among
// them is only bookkeeping; any other is refused with a Host_Error (a spawn skipped silently would leave the old server
// running, its player dead or stuck).
extern "C" void VR_CheckSpawnCampaignMap(const char* map, int savedCampaign)
{
    if (!gameDirAlreadyAdded(vrGameDir))
    {
        return;
    }
    int requested = VR_CampaignForMap(map);
    if (!ZA_STRCMP(map, "start") && VR_ActiveCampaign() <= 2)
    {
        const int legacy = static_cast<int>(qvr::vr_activestartpaknameidx.value);
        requested        = legacy >= 0 && legacy <= 2 ? legacy : VR_ActiveCampaign();
    }
    if (VR_IsVrMap(map))
    {
        requested = 0;
    }
    else if (savedCampaign >= 0)
    {
        requested = savedCampaign;
    } // (a load's)
    if (requested != VR_ActiveCampaign())
    {
        if (requested <= 2 && VR_ActiveCampaign() <= 2 && campaignAt(requested).status == 1)
        {
            qvr::catalog::select(requested);
            publishCampaign(!VR_IsVrMap(map));
        }
        else
        {
            Host_Error("VR: %s belongs to %s, not the campaign now running (%s); choose it in Official Campaigns",
                       map,
                       campaignAt(requested).title,
                       campaignAt(VR_ActiveCampaign()).title);
        }
    }
    if (soloOnly(VR_ActiveCampaign()) && !qvr::catalog::developerNative() && campaignMultiplayerRequested())
    {
        Host_Error("VR: %s is single-player only; set coop 0, deathmatch 0 and maxplayers 1",
                   campaignAt(VR_ActiveCampaign()).title);
    }
    // A campaign's map running (a save loaded in the campaign already active too): the hub's choice is the campaign
    // last played (publishCampaign), Arena Mode as well (hubmode: its arena, not a deathmatch there).
    const int played = !ZA_STRCMP(map, "vrarena") && deathmatch.value == 0.f
                           ? static_cast<int>(VR_HUB_ARENA)
                           : VR_ActiveCampaign();
    if (!VR_IsVrMap(map) && static_cast<int>(qvr::vr_activestartpaknameidx.value) != played)
    {
        Cvar_SetValueQuick(&qvr::vr_activestartpaknameidx, static_cast<float>(played));
    }
    // The hub's Continue button (QC buttons.qc: shown only when there is a save to continue) reads it as it spawns.
    if (VR_IsVrMap(map))
    {
        VR_ContinueRefresh();
    }
    updateMapContext(map);
}

// Entity model indices in a save refer to the original map's precache order. Refuse a
// different installation before disconnecting, instead of restoring wrong/missing models.
extern "C" int VR_CanLoadCampaignSave(const char* text)
{
    if (!gameDirAlreadyAdded(vrGameDir))
    {
        return 1;
    }
    constexpr const char* key     = "\"vr_save_packmask\"";
    const char*           marker  = ZA_STRSTR(text, key);
    const char*           context = ZA_STRSTR(text, "\"vr_save_campaign\"");
    if (!marker || !context)
    {
        // (world.qc has written both since 2026-10-05: an older save's or another game's.)
        Con_Printf(
            "VR: this save lacks the mission-pack and campaign keys every Quake VR save has had since 2026-10-05 "
            "(vr_save_packmask, vr_save_campaign): an older build's or another game's save, not loaded.\n");
        qvr::clientworld::loadError("Saved game from an older build\nor another game: not loaded\n(see the console)");
        return 0;
    }
    COM_Parse(marker + ZA_STRLEN(key));
    const int saved     = Q_atoi(com_token);
    const int installed = 1 + (campaignAt(1).status == 1) + 2 * (campaignAt(2).status == 1);
    if (saved != installed)
    {
        Con_Printf(
            "VR: save uses a different mission-pack installation (saved mask %d, installed %d). "
            "Restore the same owned packs before loading; start a new game to use this installation.\n",
            saved,
            installed);
        return 0;
    }
    {
        COM_Parse(context + ZA_STRLEN("\"vr_save_campaign\""));
        const int savedCampaign = Q_atoi(com_token);
        if (savedCampaign < 0 || savedCampaign >= qvr::catalog::count)
        {
            Con_Printf("VR: save has an invalid campaign context.\n");
            return 0;
        }
        // Ready campaign saves obey ordinary data/solo readiness, including when already active.
        // Keep unfinished developer-save behavior for the campaigns still being ported.
        if (savedCampaign >= 3 && campaignAt(savedCampaign).nativeReady)
        {
            if (!selectCampaign(savedCampaign, false, false))
            {
                qvr::clientworld::loadError(
                    va("This save is of %s,\nwhich can't be started now:\nnot loaded (see the console)",
                       campaignAt(savedCampaign).title));
                return 0;
            }
        }
        else if (savedCampaign != VR_ActiveCampaign() &&
                 !selectCampaign(savedCampaign, savedCampaign >= 3 && !campaignAt(savedCampaign).nativeReady, false))
        {
            qvr::clientworld::loadError(va("This save is of %s,\nwhich can't be started now:\nnot loaded (see the console)",
                                           campaignAt(savedCampaign).title));
            return 0;
        }
    }
    return 1;
}

// VR_CanLoadCampaignSave's checks, quietly and changing nothing (Continue, vr_continue.cpp: which save it offers): the
// save's campaign (vr_save_campaign), or -1 when it would be refused (no keys, another mission-pack installation, a
// campaign this game can't start now).
extern "C" int VR_SaveCampaign(const char* text)
{
    const char* marker  = ZA_STRSTR(text, "\"vr_save_packmask\"");
    const char* context = ZA_STRSTR(text, "\"vr_save_campaign\"");
    if (!marker || !context)
    {
        return -1;
    }
    if (!gameDirAlreadyAdded(vrGameDir))
    {
        return 0;
    }
    COM_Parse(marker + ZA_STRLEN("\"vr_save_packmask\""));
    if (Q_atoi(com_token) != 1 + (campaignAt(1).status == 1) + 2 * (campaignAt(2).status == 1))
    {
        return -1;
    }
    COM_Parse(context + ZA_STRLEN("\"vr_save_campaign\""));
    const int saved = Q_atoi(com_token);
    if (saved < 0 || saved >= qvr::catalog::count || VR_CampaignUnavailable(saved))
    {
        return -1;
    }
    return saved;
}

// Hub portals use changelevel, which preserves spawn parms. Stock selections need
// only context changes; changing the mounted expansion starts a fresh map instead.
extern "C" int VR_CanChangeCampaignMap(const char* map)
{
    if (!gameDirAlreadyAdded(vrGameDir))
    {
        return 1;
    }
    if (VR_IsVrMap(map) && VR_ActiveCampaign() != 0)
    {
        Cbuf_InsertText(va("vr_campaign_hub %s\n", map));
        return 0;
    }
    int requested = VR_ActiveCampaign();
    if (!ZA_STRCMP(map, "start") && VR_ActiveCampaign() <= 2)
    {
        requested = static_cast<int>(qvr::vr_activestartpaknameidx.value);
        // Arena Mode (hubmode), the teleporter touched with no Run Setup in between (vr_runsetup_ask 0, a co-op game:
        // QC VR_Run_HubAsks): the arena with its choices as they are. Its guests come along (a changelevel); alone, as
        // Select Campaign starts it.
        if (requested == VR_HUB_ARENA)
        {
            if (VR_IsVrMap(qvr::svstatus::local().mapName))
            {
                if (realtime - hubSelection.get().lastAttempt > 2.0)
                {
                    hubSelection.get().lastAttempt = realtime;
                    qvr::runsetup::startArena();
                    Cbuf_InsertText(svs.maxclients > 1 ? "changelevel vrarena\n" : "vr_campaign_hub vrarena\n");
                }
                return 0;
            }
            requested = VR_ActiveCampaign();
        }
        // The hub's choice of a campaign with a game folder of its own (vrstart's lecterns 3-8: Dimension of
        // the Past, of the Machine, Dawn of the Machine, AD, Dwell, Quoth): its teleporter runs the selector, which
        // rebuilds the folders and starts the campaign's first map (a changelevel can't). From any other map such a
        // choice is stale: "start" stays the running campaign's.
        if (requested >= 3 && requested < qvr::catalog::count)
        {
            if (VR_IsVrMap(qvr::svstatus::local().mapName))
            {
                // (once in 2 s: a campaign that can't start says why, not every frame its teleporter is touched)
                if (realtime - hubSelection.get().lastAttempt > 2.0)
                {
                    hubSelection.get().lastAttempt = realtime;
                    // (the mods' lecterns, 6-8: Arcane Dimensions, Dwell, Quoth, experimental: their developer launch,
                    // as Select Campaign's rows after their notice; vrnotes1122c2)
                    Cbuf_InsertText(
                        va("%s %s\n",
                           campaignAt(requested).checks.experimental ? "vr_campaign_native" : "vr_campaign_select",
                           campaignAt(requested).folder));
                }
                return 0;
            }
            requested = VR_ActiveCampaign();
        }
    }
    else
    {
        requested = VR_CampaignForMap(map);
    }
    if (requested < 0 || requested >= qvr::catalog::count || campaignAt(requested).status != 1)
    {
        Con_Printf("VR: campaign unavailable; choose an installed campaign in Official Campaigns.\n");
        return 0;
    }
    if (requested != VR_ActiveCampaign() && (requested >= 3 || VR_ActiveCampaign() >= 3))
    {
        Con_Printf("VR: use the campaign selector to change expansion paths before starting a new campaign.\n");
        return 0;
    }
    qvr::catalog::select(requested);
    publishCampaign(true);
    updateMapContext(map);
    return 1;
}
