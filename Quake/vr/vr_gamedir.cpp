// Campaign selection, joining a host, loading maps and saves, and changing the local view.
#include "vr_svstatus.hpp"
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
double hubSelectTime = -10.0; // (realtime) when a hub's teleporter last ran the selector (VR_CanChangeCampaignMap)

bool campaignMultiplayerRequested()
{
    return Cvar_VariableValue("coop") || Cvar_VariableValue("deathmatch") || qvr::svstatus::local().capacity > 1;
}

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
bool selectCampaign(int selected, bool developer, bool start, bool syncHub = true)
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
extern "C" int VR_CampaignUnavailable(int index)
{
    return index < 0 || index >= qvr::catalog::count || campaignAt(index).status != 1 || missingRequirement(index) ||
           !campaignAt(index).nativeReady || (index >= 3 && missingLanguage(index)) ||
           (soloOnly(index) && campaignMultiplayerRequested());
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
// The campaign a map's name says it belongs to (e1m1: Quake, hip1m1: Scourge of Armagon, r1m1: Dissolution of Eternity,
// e5m1: Dimension of the Past), or `current`. A name is only a hint: when that campaign's data is not available and the
// map is found where the game looks now (a map package, the user's own id1/quakevr), it is that map, not the
// campaign's: `current` (a package's hipside, or an e5m1 of one's own, is never refused for a campaign not installed).
int campaignForMap(const char* map, int current)
{
    int named = current;
    // (e1m1..e4m8, exactly: Quoth's e1m1quoth and e1m2quoth are Quoth's own)
    const bool idEpisode = map[0] == 'e' && map[1] >= '1' && map[1] <= '4' && map[2] == 'm' && map[3] >= '1' &&
                           map[3] <= '9' && !map[4];
    if (idEpisode || !ZA_STRCMP(map, "vrtest"))
    {
        named = 0;
    }
    if (!ZA_STRNCMP(map, "hip", 3))
    {
        named = 1;
    }
    if (!ZA_STRNCMP(map, "r1m", 3) || !ZA_STRNCMP(map, "r2m", 3))
    {
        named = 2;
    }
    if (!ZA_STRNCMP(map, "e5", 2))
    {
        named = 3;
    }
    if (named != current && campaignAt(named).status != 1 && COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        return current;
    }
    // Arcane Dimensions plays id's episodes in its own rules: its hub's lower level has the original slipgates
    // (trigger_changelevel to e1m1..e4m1), the maps from id1 under AD's folder. They stay AD's (its progs, its saves),
    // as in AD itself; they were refused ("use the campaign selector"), the slipgates doing nothing (round 22).
    if (current == qvr::ad::campaignIndex && named == 0 && map[0] == 'e' && COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        return current;
    }
    return named;
}
} // namespace

// Quake VR's own maps: they run in Quake's campaign (a map or a changelevel there from another campaign first
// switches back to it). vrstart is the island hub (Misc/quakevr/maps/vrstart_gen.py), vrtutorial the tutorial
// (vrtutorial_gen.py).
extern "C" int VR_IsVrMap(const char* map)
{
    return !ZA_STRCMP(map, "vrstart") || !ZA_STRCMP(map, "vrtutorial") || !ZA_STRCMP(map, "vrfiringrange");
}

// The hub the game starts in and returns to.
extern "C" const char* VR_HubMap()
{
    return "vrstart";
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
    int requested = campaignForMap(map, VR_ActiveCampaign());
    if (!ZA_STRCMP(map, "start") && VR_ActiveCampaign() <= 2)
    {
        const int legacy = static_cast<int>(qvr::vr_activestartpaknameidx.value);
        if (legacy < 0 || legacy >= qvr::catalog::count)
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
    char source[MAX_OSPATH] = {};
    if (COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        VR_GameFolderName(com_filesource, source, sizeof(source));
    }
    Cvar_SetROM("vr_honey_context", !q_strcasecmp(source, "honey") ? "1" : "0");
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

// The load about to spawn its map (VR_CanLoadSaveMap): the map, and the save's campaign it runs in whatever its name
// says (a map package's "start", an "e1m1x"). Taken by that spawn's VR_CheckSpawnCampaignMap, and by any spawn.
int  spawnSaveCampaign       = -1;
char spawnSaveMap[MAX_QPATH] = {};
} // namespace

// `load`: the save's map in the save's campaign (VR_CanLoadCampaignSave made it the active one): a save belongs to the
// campaign it was played in, never to the one its map's name suggests. A save without the key: the map's own check.
extern "C" int VR_CanLoadSaveMap(const char* map, const char* text)
{
    spawnSaveCampaign = -1;
    const int saved   = savedCampaignKey(text);
    if (!gameDirAlreadyAdded(vrGameDir) || VR_IsVrMap(map) || saved < 0)
    {
        return VR_CanLoadCampaignMap(map);
    }
    if (saved != VR_ActiveCampaign() && !selectCampaign(saved, saved >= 3 && !campaignAt(saved).nativeReady, false))
    {
        return 0;
    }
    char source[MAX_OSPATH] = {};
    if (COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        VR_GameFolderName(com_filesource, source, sizeof(source));
    }
    Cvar_SetROM("vr_honey_context", !q_strcasecmp(source, "honey") ? "1" : "0");
    spawnSaveCampaign = saved;
    q_strlcpy(spawnSaveMap, map, sizeof(spawnSaveMap));
    return 1;
}

// SV_SpawnServer (every spawn: map, changelevel, restart, load): the map against the campaign already chosen, never a
// switch. A switch rebuilds the game folders and shuts the server down, which cannot happen inside a spawn (the
// server's progs are switched in: PR_SwitchQCVM's "already active"); map and load choose the campaign before they
// disconnect (VR_CanLoadCampaignMap), changelevel within the campaigns that share their folders
// (VR_CanChangeCampaignMap). Quake, Scourge of Armagon and Dissolution of Eternity share theirs, so a mismatch among
// them is only bookkeeping; any other is refused with a Host_Error (a spawn skipped silently would leave the old server
// running, its player dead or stuck).
extern "C" void VR_CheckSpawnCampaignMap(const char* map)
{
    if (!gameDirAlreadyAdded(vrGameDir))
    {
        return;
    }
    int requested = campaignForMap(map, VR_ActiveCampaign());
    if (!ZA_STRCMP(map, "start") && VR_ActiveCampaign() <= 2)
    {
        const int legacy = static_cast<int>(qvr::vr_activestartpaknameidx.value);
        requested        = legacy >= 0 && legacy <= 2 ? legacy : VR_ActiveCampaign();
    }
    if (VR_IsVrMap(map))
    {
        requested = 0;
    }
    else if (spawnSaveCampaign >= 0 && !ZA_STRCMP(map, spawnSaveMap))
    {
        requested = spawnSaveCampaign;
    } // (a load's)
    spawnSaveCampaign = -1;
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
    // last played (publishCampaign).
    if (!VR_IsVrMap(map) && static_cast<int>(qvr::vr_activestartpaknameidx.value) != VR_ActiveCampaign())
    {
        Cvar_SetValueQuick(&qvr::vr_activestartpaknameidx, VR_ActiveCampaign());
    }
    // The hub's Continue button (QC buttons.qc: shown only when there is a save to continue) reads it as it spawns.
    if (VR_IsVrMap(map))
    {
        VR_ContinueRefresh();
    }
    char source[MAX_OSPATH] = {};
    if (COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        VR_GameFolderName(com_filesource, source, sizeof(source));
    }
    Cvar_SetROM("vr_honey_context", !q_strcasecmp(source, "honey") ? "1" : "0");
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
        SCR_CenterPrint("Saved game from an older build\nor another game: not loaded\n(see the console)");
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
                SCR_CenterPrint(va("This save is of %s,\nwhich can't be started now:\nnot loaded (see the console)",
                                   campaignAt(savedCampaign).title));
                return 0;
            }
        }
        else if (savedCampaign != VR_ActiveCampaign() &&
                 !selectCampaign(savedCampaign, savedCampaign >= 3 && !campaignAt(savedCampaign).nativeReady, false))
        {
            SCR_CenterPrint(va("This save is of %s,\nwhich can't be started now:\nnot loaded (see the console)",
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

extern "C" int VR_CampaignForMap(const char* map)
{
    return gameDirAlreadyAdded(vrGameDir) ? campaignForMap(map, VR_ActiveCampaign()) : VR_ActiveCampaign();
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
        // The hub's choice of a campaign with a game folder of its own (vrstart's lecterns 3-8: Dimension of
        // the Past, of the Machine, Dawn of the Machine, AD, Dwell, Quoth): its teleporter runs the selector, which
        // rebuilds the folders and starts the campaign's first map (a changelevel can't). From any other map such a
        // choice is stale: "start" stays the running campaign's.
        if (requested >= 3 && requested < qvr::catalog::count)
        {
            if (VR_IsVrMap(qvr::svstatus::local().mapName))
            {
                // (once in 2 s: a campaign that can't start says why, not every frame its teleporter is touched)
                if (realtime - hubSelectTime > 2.0)
                {
                    hubSelectTime = realtime;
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
        requested = campaignForMap(map, VR_ActiveCampaign());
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
    char source[MAX_OSPATH] = {};
    if (COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        VR_GameFolderName(com_filesource, source, sizeof(source));
    }
    Cvar_SetROM("vr_honey_context", !q_strcasecmp(source, "honey") ? "1" : "0");
    return 1;
}
