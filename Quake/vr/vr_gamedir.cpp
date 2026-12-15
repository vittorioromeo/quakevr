// Campaign selection, joining a host, loading maps and saves, and changing the local view.
#include "vr_campaign_hosted.hpp"
#include "cvar_type.h"
#include "keys_seat.h"
#include <stdlib.h>
#include "vr_ambient.hpp"
#include "vr_anchor.hpp"
#include "vr_ao.hpp"
#include "vr_bigfont.hpp"
#include "vr_gadget.hpp"
#include "vr_bodyblood.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_mp.hpp"
#include "cvars/vr_cvars_relight.hpp"
#include "vr_detail.hpp"
#include "vr_emissive.hpp"
#include "q_stdinc.h"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "screen.h"
#include "client.h"
#include "keys.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/String/StringView.hpp"
#include "vr_engine_console.hpp"
#include "vr_files.hpp"
#include "vr_gamepaths.hpp"
#include "vr_campaign_registry.hpp"
#include "vr_campaign_files.hpp"
#include "vr_walltorch.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_modellight.hpp"
#include "vr_relight.hpp"
#include "vr_avatar.hpp"
#include "vr_flashlight.hpp"
#include "vr_sightalign.hpp"
#include "vr_toolgun_icons.hpp"
#include "vr_menu.hpp"
#include "vr_view.hpp"
#include "vr_wounds.hpp"
#include "vr_ad.hpp"
#include "vr_dwell.hpp"
#include "vr_quoth.hpp"
#include "vr_scenario.hpp"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "vr_api_content.h"

#include <cstdio>
namespace
{

using qvr::campaign::campaignMultiplayerRequested;
using qvr::campaign::selectCampaign;
using qvr::catalog::Campaign;
using qvr::catalog::campaignAt;
using qvr::catalog::campaignStatus;
using qvr::catalog::missingLanguage;
using qvr::catalog::missingRequirement;
using qvr::catalog::publishCampaign;
using qvr::catalog::reportPackStatus;
using qvr::catalog::soloOnly;
using qvr::files::gameDirAlreadyAdded;
using qvr::files::quakeRoot;
using qvr::files::vrGameDir;
void reportCampaigns()
{
    for (int i = 0; i < qvr::catalog::count; ++i)
    {
        const Campaign& c = campaignAt(i);
        Con_Printf("VR campaign %d %s: %s; start %s; schema %d; source %s\n",
                   i,
                   c.folder,
                   campaignStatus(i),
                   c.start,
                   c.schema,
                   c.root[0] ? c.root : "configured basedirs");
    }
    for (int i = 3; i < qvr::catalog::count; ++i)
    {
        const char* first   = "none";
        const int   missing = missingLanguage(i, &first);
        Con_Printf("VR language %s: %d missing identifiers; first %s. Missing translations use owned English when available.\n",
                   campaignAt(i).folder,
                   missing,
                   first);
    }
    Con_Printf("VR active campaign: %s (%d), VR progs highest.\n",
               campaignAt(VR_ActiveCampaign()).folder,
               VR_ActiveCampaign());
}

} // namespace

namespace
{
void campaignProbeCommand()
{
    if (Cmd_Argc() != 2)
    {
        for (const char* name : {"progs.dat", "maps/start.bsp", "maps/hub.bsp", "maps/end.bsp", "maps/dm1.bsp"})
        {
            const bool exists = COM_FileExists(name, nullptr);
            Con_Printf("VR campaign source: %s -> %s; campaign %s\n",
                       name,
                       exists ? com_filesource : "missing",
                       campaignAt(VR_ActiveCampaign()).folder);
        }
        return;
    }
    const char* file   = Cmd_Argv(1);
    const bool  exists = COM_FileExists(file, nullptr);
    Con_Printf("VR campaign source: %s -> %s; campaign %s\n",
               file,
               exists ? com_filesource : "missing",
               campaignAt(VR_ActiveCampaign()).folder);
    if (!ZA_STRNCMP(file, "maps/", 5))
    {
        Con_Printf("VR campaign relit: %s -> %s\n", file, VR_ModelFile(file));
    }
}

void campaignSelectCommand()
{
    if (Cmd_Argc() != 2)
    {
        reportCampaigns();
        return;
    }
    const int i = VR_CampaignIndexOf(Cmd_Argv(1));
    if (i < 0)
    {
        Con_Printf("VR: campaign must be id1, hipnotic, rogue, dopa, mg1, mg3, ad, dwell or quoth.\n");
        return;
    }
    selectCampaign(i, !q_strcasecmp(Cmd_Argv(0), "vr_campaign_native"), true);
}

// vr_campaign_hub [vrstart|vrtutorial|vrfiringrange|vrarena]: Quake's campaign, then that VR map (the hub, vrstart, by
// default; vrarena: Select Campaign's Arena Mode, vr_menu_runsetup.inc). A command of its own: a changelevel there from
// another campaign cannot rebuild the game folders mid-spawn.
void campaignHubCommand()
{
    const char* map = Cmd_Argc() > 1 ? Cmd_Argv(1) : VR_HubMap();
    if (!VR_IsVrMap(map) && q_strcasecmp(map, "vrarena"))
    {
        map = VR_HubMap();
    }
    if (selectCampaign(0, false, false, false))
    {
        Cbuf_InsertText(va("map %s\n", map));
    }
}
} // namespace

extern "C" const char* VR_CampaignLabel(int index)
{
    if (index < 0 || index >= qvr::catalog::count)
        return "";
    const Campaign& c = campaignAt(index);
    const char* status = c.status == 1 && !c.nativeReady ? (c.checks.experimental ? "experimental" : "native in progress")
                                                         : campaignStatus(index);
    return va("%s: %s", c.title, status);
}
// Select Campaign's tag right of a campaign's title (archive/ROUND25.md, "campvis"): only the exceptions, in a word or
// two (the help line has the whole status); "" while it is just ready to play.
extern "C" const char* VR_CampaignTag(int index)
{
    if (index < 0 || index >= qvr::catalog::count)
    {
        return "";
    }
    const Campaign& c = campaignAt(index);
    if (c.status == 0)
    {
        return "missing";
    }
    if (c.status == 2)
    {
        return "incomplete";
    }
    if (c.status == 3)
    {
        return "old version";
    }
    if (missingRequirement(index))
    {
        return "needs AD";
    }
    if (!c.nativeReady)
    {
        return c.checks.experimental ? "experimental" : "in progress";
    }
    if (index >= 3 && missingLanguage(index))
    {
        return "language data";
    }
    if (soloOnly(index) && campaignMultiplayerRequested())
    {
        return "single-player";
    }
    return "";
}
extern "C" const char* VR_CampaignHelp(int index)
{
    if (index < 0 || index >= qvr::catalog::count)
    {
        return "";
    }
    const Campaign& c      = campaignAt(index);
    const bool      tagged = VR_CampaignTag(index)[0] != 0; // (its row shows a short tag: its whole status here)
    return va("%s%s%s. Data: %s. %s",
              c.title,
              tagged ? ": " : "",
              tagged ? campaignStatus(index) : "",
              c.root[0] ? c.root : "configured basedirs",
              c.status != 1 ? "Supply complete owned campaign files to play."
              : missingRequirement(index)
                  ? va("It plays by %s's rules: install %s too.", missingRequirement(index), missingRequirement(index))
              : soloOnly(index) && campaignMultiplayerRequested()
                  ? "Accepted for single-player: set coop 0, deathmatch 0, maxplayers 1; multiplayer context/join/respawn is not accepted."
              : index >= 3 && missingLanguage(index)
                  ? "Language data incomplete: supply updated owned rerelease id1 tables, or enable store discovery."
              : c.nativeReady
                  ? "Starts a new single-player campaign and resets level progress."
                  :
                  // AD's, Dwell's: playable from Official Campaigns as an experiment (it asks first; vr_menu.cpp selectCampaignRow)
                  c.checks.experimental
                  ? va("Experimental: starts a new single-player %s game (asks first). It may have bugs.", c.title)
                  : "Native gameplay is being ported; campaign play is unavailable.");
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
// Multiplayer (mpcampaign; vr_mpdownload.cpp): a remote client plays the campaign of the server it joins (QVR_SVC_CAMPAIGN,
// before each svc_serverinfo), made the active one as the selector makes it (no map started), and its own campaign
// comes back once it left. Before, a client kept its own: one on Dissolution joining a Quake coop server read rogue's
// start.bsp ("Model *43 not found") and its Load Autosave list hid the server's coop saves as another game's.
namespace
{
// seat-shared: the one game folder (every seat's client plays the same server)
int  joinedOwnCampaign  = -1;    // the client's own campaign while it plays a server's (-1: its own is the active one)
bool joinedOwnDeveloper = false; // seat-shared: and its qvr::catalog::developerNative() then
} // namespace

// Why this game can't play campaign `index` a server runs ("" when it can): data missing, incomplete or another
// version, language data incomplete. The server checked its own gates (single-player only, native in progress): a
// client follows it. vr_mp_test_campaign_missing <folder> (tests): that campaign taken for one this game lacks.
extern "C" const char* VR_CampaignMissingForJoin(int index)
{
    if (index < 0 || index >= qvr::catalog::count)
    {
        return "it is not a campaign this version of Quake VR knows";
    }
    const Campaign& c = campaignAt(index);
    if (qvr::vr_mp_test_campaign_missing.string[0] && VR_CampaignIndexOf(qvr::vr_mp_test_campaign_missing.string) == index)
    {
        return va("its data is missing here (<basedir>/%s; vr_mp_test_campaign_missing)", c.folder);
    }
    if (c.status != 1)
    {
        return va("its data is %s here (<basedir>/%s)", campaignStatus(index), c.folder);
    }
    if (const char* need = missingRequirement(index))
    {
        return va("it needs %s, missing here", need);
    }
    if (index >= 3 && missingLanguage(index))
    {
        return "its language data is incomplete here (supply updated owned rerelease id1 tables)";
    }
    return "";
}

// The server's campaign made the active one: in place among Quake and its mission packs (their folders are all
// mounted: only which start.bsp is read changes, VR_CheckSpawnCampaignMap's way), returning 1; another one needs the
// game folders rebuilt, which ends any connection: 0 unless `rebuild` (the client left first), then the selector's
// switch. The client's own campaign is kept for VR_LeaveJoinedCampaign.
extern "C" int VR_JoinCampaign(int index, int rebuild)
{
    if (!gameDirAlreadyAdded(vrGameDir) || index < 0 || index >= qvr::catalog::count || campaignAt(index).status != 1)
    {
        return 0;
    }
    if (index == VR_ActiveCampaign())
    {
        return 1;
    }
    const bool inPlace = index <= 2 && VR_ActiveCampaign() <= 2;
    if (!inPlace && !rebuild)
    {
        return 0;
    }
    const int  own          = VR_ActiveCampaign();
    const bool ownDeveloper = qvr::catalog::developerNative();
    if (inPlace)
    {
        qvr::catalog::select(index);
        publishCampaign(false); // (never the hub's choice: the player's own)
    }
    else if (!selectCampaign(index, index >= 3, false, false))
    {
        return 0;
    } // (the server's gates are its own)
    if (joinedOwnCampaign < 0)
    {
        joinedOwnCampaign  = own;
        joinedOwnDeveloper = ownDeveloper;
    }
    return 1;
}

// After leaving the server (vr_mpdownload.cpp's poll: disconnected, no joining again pending): the client's own
// campaign the active one again. Returns its index, -1 when it was already (nothing changed).
extern "C" int VR_LeaveJoinedCampaign(void)
{
    const int own     = joinedOwnCampaign;
    joinedOwnCampaign = -1;
    if (own < 0 || own == VR_ActiveCampaign() || !gameDirAlreadyAdded(vrGameDir))
    {
        return -1;
    }
    if (own <= 2 && VR_ActiveCampaign() <= 2)
    {
        qvr::catalog::select(own);
        publishCampaign(false);
    }
    else if (!selectCampaign(own, joinedOwnDeveloper, false, false))
    {
        return -1;
    }
    qvr::catalog::setDeveloperNative(joinedOwnDeveloper);
    return own;
}
extern "C" int VR_JoinedCampaignHeld(void)
{
    return joinedOwnCampaign >= 0;
}
extern "C" void VR_ForgetJoinedCampaign(void)
{
    joinedOwnCampaign = -1;
}

extern "C" void VR_MusicWhich_f(); // vr_music.cpp
namespace
{
void gameDataNoticeCommand(); // (below)
} // namespace
extern "C" void VR_RegisterPackStatus()
{
    Cmd_AddCommand("vr_music_which", VR_MusicWhich_f);
    Cvar_SetROM("vr_hipnotic_status", va("%d", campaignAt(1).status));
    Cvar_SetROM("vr_rogue_status", va("%d", campaignAt(2).status));
    Cmd_AddCommand("vr_pack_status", reportPackStatus);
    Cmd_AddCommand("vr_campaign_menu", VR_OpenCampaignSelector);
    Cmd_AddCommand("vr_campaign_status", reportCampaigns);
    Cmd_AddCommand("vr_campaign_probe", campaignProbeCommand);
    Cmd_AddCommand("vr_campaign_select", campaignSelectCommand);
    Cmd_AddCommand("vr_campaign_native", campaignSelectCommand);
    Cmd_AddCommand("vr_campaign_hub", campaignHubCommand);
    Cmd_AddCommand("vr_gamedata_notice", gameDataNoticeCommand);
    publishCampaign();
    Con_Printf("VR active campaign: %s (%d); schema %d; %s.\n",
               campaignAt(VR_ActiveCampaign()).folder,
               VR_ActiveCampaign(),
               campaignAt(VR_ActiveCampaign()).schema,
               campaignStatus(VR_ActiveCampaign()));
    reportPackStatus();
}

// Relit maps (Misc/quakevr/relight_maps.py, vr_relit_maps): relit/<game>/maps/<map>.bsp, found
// in any game folder (the script writes into quakevr), replaces maps/<map>.bsp when that comes
// from <game>; its .lit sits next to it. A map relit in the game (vr_relight.cpp, vr_relight_use) is in
// relit_custom/<game>/maps/ instead, and wins. Per game, since id1, hipnotic and rogue all have a
// start.bsp and an end.bsp; a mod's own version of a map is left alone.
namespace
{
char relitPath[MAX_QPATH * 2]; // VR_ModelFile's answer: valid until its next call (the main thread)
} // namespace

extern "C" const char* VR_ModelFile(const char* name)
{
    if (!qvr::vr_relit_maps.value || ZA_STRNCMP(name, "maps/", 5) != 0)
    {
        return name;
    }

    unsigned int pathId = 0;
    if (!COM_FileExists(name, &pathId))
    {
        return name;
    }
    const char* folder = com_filesource;
    if (!folder[0])
    {
        return name;
    }

    char game[MAX_OSPATH];
    VR_GameFolderName(folder, game, sizeof(game));
    char (&relit)[MAX_QPATH * 2] = relitPath;
    // Relit in the game (vr_relight.cpp: relit_custom/<game>/maps/), over relight_maps.py's.
    q_snprintf(relit, sizeof(relit), "relit_custom/%s/%s", game, name);
    // (only while it was made from the map the game finds now: a stale one is moved aside, vr_relight.cpp)
    if (qvr::vr_relight_use.value && COM_FileExists(relit, nullptr) && qvr::relight::customCurrent(game, name))
    {
        return relit;
    }
    q_snprintf(relit, sizeof(relit), "relit/%s/%s", game, name);
    return COM_FileExists(relit, nullptr) ? relit : name;
}

// The game folder a file comes from, as relit/ names it ("maps/e1m1.bsp": id1; a map package's folder name): false
// if there is no such file (vr_relight.cpp).
extern "C" int VR_MapGameFolder(const char* name, char* out, za::SizeT size)
{
    if (!COM_FileExists(name, nullptr) || !com_filesource[0])
    {
        return 0;
    }
    VR_GameFolderName(com_filesource, out, size);
    return out[0] != 0;
}

// COM_SwitchGame, after Mod_ResetAll and the renderer's reload: the caches that hold models' pointers (their slots are
// reused for other models), other games' models by name, or files read from the game folders, emptied. (The ones
// kept per map are emptied at the next map anyway: VR_NewMap's generation, VR_OnClientClearState.)
extern "C" void VR_OnGameDirChanged()
{
    qvr::ao::onGameDirChanged();
    qvr::anchor::onGameDirChanged();
    qvr::detail::onGameDirChanged();
    qvr::emissive::onGameDirChanged();
    qvr::walltorch::onGameDirChanged();
    qvr::ambient::onGameDirChanged();
    qvr::modellight::onGameDirChanged();
    qvr::gfx::onGameDirChanged();
    qvr::bodyblood::clear();
    qvr::wounds::clear();
    qvr::view::resetCaches(); // the view models (the missing ones too), clip sizes, the jointed hand's check, grasp shapes
    qvr::sightalign::resetCaches(); // the sight lines (a mod's own guns)
    qvr::avatar::reset();
    qvr::flashlight::onGameDirChanged();
    qvr::bigfont::onGameDirChanged();
    qvr::gadget::onGameDirChanged();
    qvr::toolgun::icons::onGameDirChanged(); // (the toolgun panel's thumbnails, made again from the new files)
    qvr::menu::iconsGameDirChanged();        // (the menu's icon pickers' copies of them)
}

namespace
{
// Quake VR's game data not found at start (COM_AddVRGameArg: a broken install): the folder it should be in (the
// exe's), said in the menus' status box (VR_MenuDrawStatus) and once in the game (VR_ShowLoadNotice).
// vr_gamedata_notice 1 previews both on a good install.
bool gameDataNoticePending = true;  // seat-shared: said once in the game, whichever seat draws first
bool gameDataPreview       = false; // seat-shared: a debug preview of the install's notice
char gameDataNoticeText[512];       // seat-shared: the install's notice text

void gameDataNoticeCommand()
{
    if (Cmd_Argc() > 1)
    {
        gameDataPreview       = Q_atoi(Cmd_Argv(1)) != 0;
        gameDataNoticePending = VR_GameDataMissingFolder() != nullptr;
        if (gameDataNoticePending && cls.state == ca_connected && key_dest == key_game)
        {
            SCR_CenterPrintFor(VR_GameDataMissingNotice(), 8.f);
        }
    }
    if (const char* missing = qvr::catalog::missingDataRoot())
    {
        Con_Printf("vr_gamedata_notice: Quake VR's game data wasn't found at start (looked in %s)\n", missing);
    }
    else
    {
        Con_Printf("vr_gamedata_notice: Quake VR's game data found (game dirs %s)%s\n",
                   com_gamenames,
                   gameDataPreview ? "; its missing notice previewed (vr_gamedata_notice 0 ends it)" : "");
    }
}
} // namespace

extern "C" const char* VR_GameDataMissingFolder()
{
    if (const char* missing = qvr::catalog::missingDataRoot())
    {
        return missing;
    }
    return gameDataPreview ? (host_parms->exedir && *host_parms->exedir ? host_parms->exedir : com_basedirs[0]) : nullptr;
}

extern "C" const char* VR_GameDataMissingNotice()
{
    const char* folder = VR_GameDataMissingFolder();
    if (!gameDataNoticePending || !folder)
    {
        return nullptr;
    }
    gameDataNoticePending = false;
    q_snprintf(gameDataNoticeText,
               sizeof(gameDataNoticeText),
               "Quake VR's game data wasn't found\n(looked for quakevr in %s)\nReinstall with QuakeVR-Setup\nor start from its shortcut",
               folder);
    return gameDataNoticeText;
}
