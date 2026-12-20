#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
// Campaign identity, mounted package and save names share the process filesystem lifetime.
#include "vr_campaign_registry.hpp"
#include "vr_active_package.hpp"
#include "vr_gamepaths.hpp"
#include "vr_campaign_files.hpp"
#include "vr_campaign_hosted.hpp"
#include "vr_host_status.h"
#include "vr_game_settings.h"
#include "cvar.h"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "vr_process.hpp"
#include "vr_ad.hpp"
#include "vr_dwell.hpp"
#include "vr_quoth.hpp"
#include "vr_api_fs.h"
#include "vr_api_content.h"
#include "common.h"
#include "sys.h"

namespace qvr::catalog
{
namespace
{
constexpr const char* dopaResources[] = {
#include "vr_pack_dopa.inc"
};
constexpr const char* mg1Resources[] = {
#include "vr_pack_mg1.inc"
};
constexpr const char* mg3Resources[] = {
#include "vr_pack_mg3.inc"
};
constexpr const char* adResources[] = {
#include "vr_pack_ad.inc"
};
constexpr const char* dwellResources[] = {
#include "vr_pack_dwell.inc"
};
constexpr const char* quothResources[] = {
#include "vr_pack_quoth.inc"
};

struct Registry
{
    int        active{};
    za::String package;
    // The installer mirrors nativeReady and soloOnly() (Installer/.../ExpansionDetector.cs, its "ready" labels); its
    // self-test "expansions: readiness matches the engine" fails until both agree.
    Campaign campaigns[count] = {
        {"id1", "Quake", "start", 0, true, nullptr, 0, 1, {}, {}, {}},
        {"hipnotic", "Scourge of Armagon", "start", 1, true, nullptr, 0, 0, {}, {}, {}},
        {"rogue", "Dissolution of Eternity", "start", 2, true, nullptr, 0, 0, {}, {}, {}},
        {"dopa", "Dimension of the Past", "e5start", 3, true, dopaResources, countof(dopaResources), 0, {}, {}, {}},
        {"mg1", "Dimension of the Machine", "start", 4, true, mg1Resources, countof(mg1Resources), 0, {}, {}, {}},
        {"mg3", "Dawn of the Machine", "start", 5, true, mg3Resources, countof(mg3Resources), 0, {}, {}, {}},
        // AD support: Arcane Dimensions, the latest release only (vr_ad_files.cpp; status 3: another version, refused);
        // its native support in progress (ARCANE_DIMENSIONS.md P1b): developer launch, vr_campaign_native ad
        // clang-format off
        {"ad", "Arcane Dimensions", "start", 6, false, adResources, countof(adResources), 0, {},
            {nullptr, qvr::ad::versionStatus, qvr::ad::skipInFolder, true, qvr::ad::skipOutside, "the latest (1.80 patch 1)"},
            {}},
        // clang-format on
        // Dwell v2.2 (DWELL.md P1b; vr_dwell.cpp), played by Copper's rules (vr_rules.cpp); the installer's
        // <base>/dwell or an owned root's dwell or dwellv2p2 folder. Experimental, like AD's: vr_campaign_native dwell
        {"dwell",
         "Dwell",
         "start",
         7,
         false,
         dwellResources,
         countof(dwellResources),
         0,
         {},
         {"dwellv2p2", qvr::dwell::versionStatus, qvr::dwell::skipInFolder, true, qvr::dwell::skipOutside, "v2.2"},
         {}},
        // Quoth 2.2 (QUOTH.md; vr_quoth.cpp), played by Arcane Dimensions' rules (vr_rules.cpp): its own maps (start,
        // its test maps) as a campaign, its models, sprites, sounds and skies in every campaign while installed (the
        // Map Library's Quoth maps). The installer's <base>/quoth. Experimental: vr_campaign_native quoth
        {"quoth",
         "Quoth",
         "start",
         8,
         false,
         quothResources,
         countof(quothResources),
         0,
         {},
         {nullptr, qvr::quoth::versionStatus, qvr::quoth::skipInFolder, true, qvr::quoth::skipOutside, "2.2"},
         {}},
    };
    static_assert(qvr::ad::campaignIndex == 6, "vr_ad.hpp's campaign index is campaigns[]'s AD row");
    static_assert(qvr::dwell::campaignIndex == 7, "vr_dwell.hpp's campaign index is campaigns[]'s Dwell row");
    static_assert(qvr::quoth::campaignIndex == 8 && count == 9, "vr_quoth.hpp's campaign index is campaigns[]'s Quoth row");
};
mem::Process<Registry> registry;
// A map's name as part of a file name: letters, digits, '_', '-' and '.' kept, anything else '_'.
void safeName(const char* in, char* out, za::SizeT size)
{
    za::SizeT i = 0;
    for (; in[i] && i + 1 < size; ++i)
    {
        const char c    = in[i];
        const bool keep = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' ||
                          c == '-' || c == '.';
        out[i]          = keep ? c : '_';
    }
    out[i] = 0;
}

// The autosave of `map` played in `campaign`, from the map package `sha` ("": none).
void autosaveName(const char* map, int campaign, const char* sha, char* out, za::SizeT size)
{
    char safe[MAX_QPATH];
    safeName(map, safe, sizeof(safe));
    if (sha[0])
    {
        q_snprintf(out, size, "autosave/%.16s~%s", sha, safe);
    }
    else if (campaign <= 0)
    {
        q_snprintf(out, size, "autosave/%s", map);
    } // (Ironwail's own name, unchanged)
    else
    {
        q_snprintf(out, size, "autosave/%s~%s", VR_CampaignFolder(campaign), safe);
    }
}


} // namespace
Campaign& campaignAt(int index)
{
    return registry.campaigns[index];
}
void select(int index)
{
    if (static_cast<unsigned>(index) >= count)
        Sys_Error("Invalid campaign %d", index);
    registry.active = index;
}
extern "C" int VR_CampaignIndexOf(const char* name)
{
    if (!name || !*name)
        return -1;
    for (int i = 0; i < count; ++i)
    {
        if (!q_strcasecmp(name, registry.campaigns[i].folder) ||
            (registry.campaigns[i].checks.alias && !q_strcasecmp(name, registry.campaigns[i].checks.alias)))
        {
            return i;
        }
    }
    return -1;
}

// Another campaign's data a campaign needs to start (null: none, or there): Quoth plays by Arcane Dimensions' rules
// (QUOTH.md), whose QuakeC precaches AD's own files. Without AD's data its start failed "Mod_LoadModel:
// progs/s_exp_small.spr not found" (questmods, 2026-11-24: AD's folder unreadable on his Quest), now refused as missing AD.
const char* missingRequirement(int index)
{
    return index == qvr::quoth::campaignIndex && registry.campaigns[qvr::ad::campaignIndex].status != 1
               ? registry.campaigns[qvr::ad::campaignIndex].title
               : nullptr;
}

// The ready native campaigns accepted for single player only: Dimension of the Past, Dimension of the Machine
// (its Horde coop passed two-process tests, not yet a session with two headsets) and Dawn of the Machine (MG3.md
// decision 6: single player first; its co-op and dm1 later). Their multiplayer stays on the developer path
// (vr_campaign_native).
[[nodiscard]] bool soloOnly(int index)
{
    return index == 3 || index == 4 || index == 5 || index == 6;
}

// AD's, Dwell's: played from Select Campaign after a notice, by their developer launch (vr_menu.cpp).
extern "C" int VR_CampaignExperimental(int index)
{
    return index >= 0 && index < count && registry.campaigns[index].checks.experimental;
}
extern "C" int VR_CampaignInstalled(int index)
{
    return index >= 0 && index < count && registry.campaigns[index].status == 1 && !missingRequirement(index);
}
// Setup's preparation (vr_prepare.cpp) goes through the campaigns: each one's folder, start map, whether its folder is
// on the search path only while it is the active one (Dimension of the Past, of the Machine, Dawn of the Machine: the
// mission packs' folders are on Quake's too), and the campaign made the active one without a map (the selector's way:
// the game folders rebuilt, the server shut down; false, and nothing changed, when it cannot be played).
extern "C" int VR_CampaignCount()
{
    return count;
}
extern "C" const char* VR_CampaignFolder(int index)
{
    return index >= 0 && index < count ? registry.campaigns[index].folder : "";
}
extern "C" const char* VR_CampaignStartMap(int index)
{
    return index >= 0 && index < count ? registry.campaigns[index].start : "";
}
extern "C" int VR_CampaignFolderOnlyWhenActive(int index)
{
    return index >= 3 && index < count;
}

extern "C" int VR_QuakeVRMounted()
{
    return files::gameDirAlreadyAdded(files::vrGameDir) ? 1 : 0;
}

extern "C" const char* VR_CampaignTitle(int index)
{
    return index >= 0 && index < count ? registry.campaigns[index].title : "";
}

extern "C" int VR_ActiveCampaign()
{
    return registry.active;
}
// Read-in-place sources for vr_music.cpp. The active campaign's folder while the quakevr folder is mounted (its music
// is chosen per campaign, though Quake's and the two mission packs' folders are mounted together), else null.
extern "C" const char* VR_ActiveCampaignFolder()
{
    return files::gameDirAlreadyAdded(files::vrGameDir) ? registry.campaigns[registry.active].folder : nullptr;
}

extern "C" void VR_AutosaveName(const char* map, char* out, za::SizeT size)
{
    autosaveName(map, registry.active, registry.package.cStr(), out, size);
}

// None on Quake VR's own maps ("vr..."): the hub, the tutorial, and the arena (Select Campaign's Arena Mode never
// autosaves, and an old autosave of vrarena is never offered as a Continue: inspect's check).
extern "C" int VR_AutosaveAllowed(const char* map)
{
    return q_strncasecmp(map, "vr", 2) != 0;
}


} // namespace qvr::catalog

namespace qvr::mapinstall
{
const za::String& active()
{
    return catalog::registry.package;
}
void setActive(const za::String& sha)
{
    catalog::registry.package = sha;
}
} // namespace qvr::mapinstall

namespace
{
using qvr::catalog::campaignAt;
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

extern "C" int VR_CampaignForMap(const char* map)
{
    return qvr::files::gameDirAlreadyAdded(qvr::files::vrGameDir)
               ? campaignForMap(map, VR_ActiveCampaign())
               : VR_ActiveCampaign();
}

// Shared policy for menu availability and save headers. Nothing here mounts
// data or changes the live server's campaign.
namespace qvr::campaign
{
bool campaignMultiplayerRequested()
{
    return Cvar_VariableValue("coop") || Cvar_VariableValue("deathmatch") || VR_HostCapacity() > 1;
}
bool loadNeedsDisconnect()
{
    return VR_HostCapacity() != 1 || coop.value != 0.f || deathmatch.value != 0.f;
}
} // namespace qvr::campaign
extern "C" int VR_CampaignUnavailable(int index)
{
    using namespace qvr::catalog;
    using qvr::campaign::campaignMultiplayerRequested;
    return index < 0 || index >= qvr::catalog::count || campaignAt(index).status != 1 || missingRequirement(index) ||
           !campaignAt(index).nativeReady || (index >= 3 && missingLanguage(index)) ||
           (soloOnly(index) && campaignMultiplayerRequested());
}
extern "C" int VR_SaveCampaign(const char* text)
{
    using qvr::catalog::campaignAt;
    using qvr::files::gameDirAlreadyAdded;
    using qvr::files::vrGameDir;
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
