// vr_gamedir.cpp -- the "quakevr" game folder.
//
// The Quake VR progs contain the id1, Scourge of Armagon (hipnotic) and Dissolution of
// Eternity (rogue) campaigns in one. When the quakevr folder is added to the search path,
// the installed mission packs are layered underneath it automatically, and the engine is
// kept in standard-Quake mode: the mission-pack HUDs and weapon encodings do not apply
// to the VR progs, which use their own weapon IDs.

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
#include "server.h"
#include "console.h"
#include "screen.h"
#include "client.h"
#include "keys.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strspn.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/String/StringView.hpp"
#include "vr_engine_console.hpp"
#include "vr_alloccount.h"
#include "vr_files.hpp"
#include "vr_walltorch.hpp"
#include "vr_gfx.hpp"
#include "vr_mapinstall.hpp"
#include "vr_mem.hpp"
#include "vr_modellight.hpp"
#include "vr_relight.hpp"
#include "vr_avatar.hpp"
#include "vr_flashlight.hpp"
#include "vr_sightalign.hpp"
#include "vr_toolgun_icons.hpp"
#include "vr_menu.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "vr_wounds.hpp"
#include "vr_ad.hpp"
#include "vr_dwell.hpp"
#include "vr_quoth.hpp"
#include "vr_scenario.hpp"

#include "Zancle/Base/Memchr.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "vr_api_content.h"

#include <cstdio>
#include <sys/stat.h>
extern "C"
{
#include "steam.h"
#include "json.h" // (the engine's C header: Epic's install manifests)
}


namespace
{

constexpr const char* vrGameDir      = "quakevr";
constexpr const char* missionPacks[] = {"hipnotic", "rogue"};

bool addingMissionPacks = false;

// 0 missing, 1 available, 2 incomplete/corrupt. Inspect the pack's own files, never
// the VR overrides: shipping a view model is not evidence of owning the campaign.
int packStatus[2] = {};

// What inspectPackCached remembers from one call to the next (main thread, from the campaign scan and
// VR_OnGameDirChanged): each pack's last file hash, what its files were inspected as, and whether either was recorded.
// The two mission packs are fixed, so plain arrays beside packStatus, which they feed.
za::U64               packSignatureMemo[2] = {};
int                   packStatusMemo[2]    = {};
bool                  packMemoValid[2]     = {};
constexpr const char* hipnoticResources[]  = {
#include "vr_pack_hipnotic.inc"
};
constexpr const char* rogueResources[] = {
#include "vr_pack_rogue.inc"
};

struct PackEntry
{
    char    name[56];
    za::I32 offset;
    za::I32 length;
};

// Pack inspection runs on the main thread during filesystem setup/switching. Each nested
// operation has its own buffer; capacity is reused during inspection and released on map change.
struct PackScratch
{
    za::Vector<unsigned char> resourceBytes;
    za::Vector<unsigned char> found;
    za::Vector<PackEntry>     entries;
    auto                      members()
    {
        return qvr::mem::list(resourceBytes, found, entries);
    }
};
qvr::mem::Scratch<PackScratch> packScratch{"mission packs"};

// Structural validation accepts different owned releases and replacement assets, while
// rejecting truncated payloads before the model/sound loaders can consume them.
bool validResource(FILE* file, long offset, long length, const char* name)
{
    if (length < 12 || fseek(file, offset, SEEK_SET))
    {
        return false;
    }
    const char* ext = COM_FileGetExtension(name);
    // A map's checks read only its header (124 bytes; its lumps against `length`): not the whole BSP (the packs' maps,
    // tens of MB at every start). Models, sprites and sounds are walked through, so read whole.
    const bool walked = !q_strcasecmp(ext, "mdl") || !q_strcasecmp(ext, "spr") || !q_strcasecmp(ext, "wav");
    za::Vector<unsigned char>& bytes = packScratch.resourceBytes;
    bytes.clear();
    bytes.resize(static_cast<za::SizeT>(walked ? length : (length < 124 ? length : 124l)));
    if (fread(bytes.data(), 1, bytes.size(), file) != bytes.size())
    {
        return false;
    }
    const auto integer = [&](za::SizeT pos) -> za::I32
    {
        za::I32 value = 0;
        // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): analyzer: a [&] capture/reference seen as unset
        if (pos <= bytes.size() && bytes.size() - pos >= 4)
        {
            ZA_MEMCPY(&value, bytes.data() + pos, 4);
        }
        return LittleLong(value);
    };
    za::SizeT  cursor  = 0;
    const auto advance = [&](za::I64 count) -> bool
    {
        if (count < 0 || static_cast<za::U64>(count) > bytes.size() - cursor)
        {
            return false;
        }
        cursor += static_cast<za::SizeT>(count);
        return true;
    };
    if (!q_strcasecmp(ext, "mdl"))
    {
        if (length < 84 || ZA_MEMCMP(bytes.data(), "IDPO", 4) != 0 || integer(4) != 6)
        {
            return false;
        }
        const int skins = integer(48), width = integer(52), height = integer(56);
        const int vertices = integer(60), triangles = integer(64), frames = integer(68);
        if (skins <= 0 || width <= 0 || height <= 0 || vertices <= 0 || triangles <= 0 || frames <= 0)
        {
            return false;
        }
        cursor = 84;
        for (int i = 0; i < skins; ++i)
        {
            const int type = integer(cursor);
            if (!advance(4))
            {
                return false;
            }
            int count = 1;
            if (type == 1)
            {
                count = integer(cursor);
                if (count <= 0 || !advance(4 + za::I64(count) * 4))
                {
                    return false;
                }
            }
            else if (type != 0)
            {
                return false;
            }
            // Check one image first: the following multiplication cannot exceed the file size.
            const za::I64 image = za::I64(width) * height;
            if (image > length || !advance(image * count))
            {
                return false;
            }
        }
        if (!advance(za::I64(vertices) * 12 + za::I64(triangles) * 16))
        {
            return false;
        }
        for (int i = 0; i < frames; ++i)
        {
            const int type = integer(cursor);
            if (!advance(4))
            {
                return false;
            }
            int count = 1;
            if (type == 1)
            {
                count = integer(cursor);
                if (count <= 0 || !advance(12 + za::I64(count) * 4))
                {
                    return false;
                }
            }
            else if (type != 0)
            {
                return false;
            }
            const za::I64 frame = 24 + za::I64(vertices) * 4;
            if (frame > length || !advance(frame * count))
            {
                return false;
            }
        }
        return true;
    }
    if (!q_strcasecmp(ext, "spr"))
    {
        if (length < 36 || ZA_MEMCMP(bytes.data(), "IDSP", 4) != 0 || integer(4) != 1 || integer(24) <= 0)
        {
            return false;
        }
        cursor = 36;
        for (int i = 0; i < integer(24); ++i)
        {
            const int type = integer(cursor);
            if (!advance(4))
            {
                return false;
            }
            int count = 1;
            if (type == 1)
            {
                count = integer(cursor);
                if (count <= 0 || !advance(4 + za::I64(count) * 4))
                {
                    return false;
                }
            }
            else if (type != 0)
            {
                return false;
            }
            for (int j = 0; j < count; ++j)
            {
                const int width = integer(cursor + 8), height = integer(cursor + 12);
                if (width <= 0 || height <= 0 || !advance(16 + za::I64(width) * height))
                {
                    return false;
                }
            }
        }
        return true;
    }
    if (!q_strcasecmp(ext, "wav"))
    {
        if (length < 44 || ZA_MEMCMP(bytes.data(), "RIFF", 4) != 0 || ZA_MEMCMP(bytes.data() + 8, "WAVE", 4) != 0 ||
            integer(4) < 36 || za::I64(integer(4)) + 8 > length)
        {
            return false;
        }
        bool format = false, samples = false;
        cursor              = 12;
        const za::SizeT end = static_cast<za::SizeT>(integer(4)) + 8;
        while (cursor < end)
        {
            if (end - cursor < 8)
            {
                return false;
            }
            const int size = integer(cursor + 4);
            if (size < 0 || static_cast<za::SizeT>(size) > end - cursor - 8)
            {
                return false;
            }
            if (!ZA_MEMCMP(bytes.data() + cursor, "fmt ", 4))
            {
                format = size >= 16;
            }
            if (!ZA_MEMCMP(bytes.data() + cursor, "data", 4))
            {
                samples = size > 0;
            }
            // Original pack WAVs can contain junk LIST metadata or omit the final pad byte.
            // The engine needs the bounded fmt/data chunks; trailing metadata is not consumed.
            if (format && samples)
            {
                return true;
            }
            if (!advance(8 + za::I64(size) + (size & 1)))
            {
                return false;
            }
        }
        return format && samples;
    }
    if (length < 124 || (integer(0) != 29 && integer(0) != 30 && ZA_MEMCMP(bytes.data(), "BSP2", 4) != 0 &&
                         ZA_MEMCMP(bytes.data(), "2PSB", 4) != 0))
    {
        return false;
    }
    for (int i = 0; i < 15; ++i)
    {
        const int pos = integer(4 + i * 8), size = integer(8 + i * 8);
        if (pos < 0 || size < 0 || pos > length || size > length - pos)
        {
            return false;
        }
    }
    return integer(120) >= 64; // at least the world model
}

int inspectPack(const char* game, const char* const* resources, za::SizeT count, const char* onlyRoot = nullptr)
{
    za::Vector<unsigned char>& found = packScratch.found;
    found.assign(count, 0);
    // Whether any of the pack's own data is there (a pak, or one of its listed files): a folder holding only what a
    // texture or music pack extracted into it (textures/, music/) is no installation, so it reads as missing, not
    // incomplete.
    bool gameData = false;
    for (int base = 0; base < (onlyRoot ? 1 : com_numbasedirs); ++base)
    {
        char folder[MAX_OSPATH];
        q_snprintf(folder, sizeof(folder), "%s/%s", onlyRoot ? onlyRoot : com_basedirs[base], game);
        for (int pak = 0;; ++pak)
        {
            char path[MAX_OSPATH];
            q_snprintf(path, sizeof(path), "%s/pak%d.pak", folder, pak);
            Sys_MatchFileCase(path); // or PAK0.PAK (sys.h)
            FILE* file = fopen(path, "rb");
            if (!file)
            {
                break;
            }
            gameData = true;
            fseek(file, 0, SEEK_END);
            const long size = ftell(file);
            rewind(file);
            struct
            {
                char    id[4];
                za::I32 offset;
                za::I32 length;
            } header{};
            bool valid = fread(&header, 1, sizeof(header), file) == sizeof(header) && !ZA_MEMCMP(header.id, "PACK", 4);
            const int offset = LittleLong(header.offset);
            const int length = LittleLong(header.length);
            valid &= offset >= 12 && length > 0 && length % sizeof(PackEntry) == 0 &&
                     length / sizeof(PackEntry) <= 2048 && offset <= size && length <= size - offset;
            za::Vector<PackEntry>& entries = packScratch.entries;
            entries.clear();
            if (valid)
            {
                entries.resize(length / sizeof(PackEntry));
                valid = !fseek(file, offset, SEEK_SET) && fread(entries.data(), 1, length, file) == za::SizeT(length);
            }
            for (const PackEntry& entry : entries)
            {
                const int pos = LittleLong(entry.offset), len = LittleLong(entry.length);
                if (!ZA_MEMCHR(entry.name, 0, sizeof(entry.name)) || pos < 0 || len < 0 || pos > size || len > size - pos)
                {
                    valid = false;
                    break;
                }
                for (za::SizeT i = 0; i < count; ++i)
                {
                    if (!ZA_STRCMP(entry.name, resources[i]))
                    {
                        if (!validResource(file, pos, len, entry.name))
                        {
                            Con_Printf("VR: %s: invalid/truncated resource %s in %s.\n", game, entry.name, path);
                            valid = false;
                        }
                        found[i] = true;
                    }
                }
            }
            fclose(file);
            if (!valid)
            {
                Con_Printf("VR: %s: corrupt archive %s; restore your owned mission-pack data.\n", game, path);
                return 2;
            }
        }
        // An extracted installation is also supported, but every required file must exist.
        for (za::SizeT i = 0; i < count; ++i)
        {
            char path[MAX_OSPATH];
            q_snprintf(path, sizeof(path), "%s/%s", folder, resources[i]);
            if (FILE* file = fopen(path, "rb"))
            {
                fseek(file, 0, SEEK_END);
                const long size  = ftell(file);
                const bool valid = validResource(file, 0, size, resources[i]);
                fclose(file);
                if (!valid)
                {
                    return 2;
                }
                found[i] = true;
                gameData = true;
            }
        }
    }
    for (za::SizeT i = 0; i < count; ++i)
    {
        if (!found[i])
        {
            if (gameData)
            {
                Con_Printf("VR: %s: incomplete installation (missing %s); restore your owned mission-pack data.\n",
                           game,
                           resources[i]);
            }
            return gameData ? 2 : 0;
        }
    }
    return 1;
}


// What a pack's files are now, without reading them: each pak's and each listed loose file's size and time, in every
// base dir. The same signature: the same answer (inspectPack reads every listed model, sound and map whole, which is
// worth doing once, not at every rebuild of the game folders: a campaign or a map package switched).
za::U64 packSignature(const char* game, const char* const* resources, za::SizeT count)
{
    za::U64    h    = 1469598103934665603ull;
    const auto mix  = [&](za::U64 v) { h = (h ^ v) * 1099511628211ull; };
    const auto file = [&](const char* path)
    {
        struct stat st{};
        if (stat(path, &st) == 0)
        {
            mix(static_cast<za::U64>(st.st_size));
            mix(static_cast<za::U64>(st.st_mtime));
        }
        else
        {
            mix(0x9e3779b97f4a7c15ull);
        }
    };
    for (int base = 0; base < com_numbasedirs; ++base)
    {
        char folder[MAX_OSPATH], path[MAX_OSPATH];
        q_snprintf(folder, sizeof(folder), "%s/%s", com_basedirs[base], game);
        mix(Sys_FileType(folder) == FS_ENT_DIRECTORY ? 1 : 2);
        for (int pak = 0; pak < 100; ++pak)
        {
            q_snprintf(path, sizeof(path), "%s/pak%d.pak", folder, pak);
            Sys_MatchFileCase(path); // or PAK0.PAK (sys.h)
            if (Sys_FileType(path) != FS_ENT_FILE)
            {
                break;
            }
            file(path);
        }
        for (za::SizeT i = 0; i < count; ++i)
        {
            q_snprintf(path, sizeof(path), "%s/%s", folder, resources[i]);
            file(path);
        }
    }
    return h;
}

// inspectPack, again only when the pack's files changed since it was last read.
int inspectPackCached(int which, const char* game, const char* const* resources, za::SizeT count)
{
    const za::U64 now = packSignature(game, resources, count);
    if (!packMemoValid[which] || packSignatureMemo[which] != now)
    {
        packStatusMemo[which]    = inspectPack(game, resources, count);
        packSignatureMemo[which] = now;
        packMemoValid[which]     = true;
    }
    return packStatusMemo[which];
}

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
// A third-party campaign's own checks (AD's, Dwell's, Quoth's): which release it is, the files its folder must not supply.
struct CampaignChecks
{
    const char* alias{};                  // a second folder name it is found under ("dwellv2p2": the zip's), or null
    int (*version)(const char* folder){}; // 1: the release played; 3: another version (refused, said once)
    bool (*skipInFolder)(const char* file){}; // its folder does not supply this file (its progs, quake.rc, id's files)
    bool experimental{};                      // played from Select Campaign after a notice (its own developer launch)
    bool (*skipOutside)(const char* file){};  // its content in every campaign while installed: what its folder does not
                                             // supply in another (its models, sounds only); null: mounted as the campaign only
    const char* release = nullptr; // the release played, for "another version" ("v2.2")
};
struct Campaign
{
    const char*        folder{};
    const char*        title{};
    const char*        start{};
    int                schema{};
    bool               nativeReady{};
    const char* const* resources{};
    za::SizeT          resourceCount{};
    int                status{};
    char               root[MAX_OSPATH]{};
    CampaignChecks     checks;
    char               dir[16]{}; // the folder it was found under (folder, or checks.alias): its search path's name
};
// The installer mirrors nativeReady and soloOnly() (Installer/.../ExpansionDetector.cs, its "ready" labels); its
// self-test "expansions: readiness matches the engine" fails until both agree.
Campaign campaigns[] = {
    {"id1", "Quake", "start", 0, true, nullptr, 0, 1, {}, {}, {}},
    {"hipnotic", "Scourge of Armagon", "start", 1, true, nullptr, 0, 0, {}, {}, {}},
    {"rogue", "Dissolution of Eternity", "start", 2, true, nullptr, 0, 0, {}, {}, {}},
    {"dopa", "Dimension of the Past", "e5start", 3, true, dopaResources, countof(dopaResources), 0, {}, {}, {}},
    {"mg1", "Dimension of the Machine", "start", 4, true, mg1Resources, countof(mg1Resources), 0, {}, {}, {}},
    {"mg3", "Dawn of the Machine", "start", 5, true, mg3Resources, countof(mg3Resources), 0, {}, {}, {}},
    // AD support: Arcane Dimensions, the latest release only (vr_ad.cpp; status 3: another version, refused); its
    // native support in progress (ARCANE_DIMENSIONS.md P1b): developer launch, vr_campaign_native ad
    // clang-format off
    {"ad", "Arcane Dimensions", "start", 6, false, adResources, countof(adResources), 0, {},
        {nullptr, qvr::ad::versionStatus, qvr::ad::skipInFolder, true, qvr::ad::skipOutside, "the latest (1.80 patch 1)"},
        {}},
    // clang-format on
    // Dwell v2.2 (DWELL.md P1b; vr_dwell.cpp), played by Copper's rules (vr_rules.cpp); the installer's <base>/dwell or
    // an owned root's dwell or dwellv2p2 folder. Experimental, like AD's: vr_campaign_native dwell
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
    // Quoth 2.2 (QUOTH.md; vr_quoth.cpp), played by Arcane Dimensions' rules (vr_rules.cpp): its own maps (start, its
    // test maps) as a campaign, its models, sprites, sounds and skies in every campaign while installed (the Map
    // Library's Quoth maps). The installer's <base>/quoth. Experimental: vr_campaign_native quoth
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
static_assert(qvr::quoth::campaignIndex == 8, "vr_quoth.hpp's campaign index is campaigns[]'s Quoth row");

// The folder name campaign `c`'s files are under (its own, or its alias where that one was found).
const char* campaignDir(const Campaign& c)
{
    return c.dir[0] ? c.dir : c.folder;
}
int    activeCampaign      = 0;
bool   discoveredCampaigns = false;
bool   developerNative     = false;
bool   rebuildingCampaign  = false;
bool   nativeCampaignPaths = false;
double hubSelectTime = -10.0; // (realtime) when a hub's teleporter last ran the selector (VR_CanChangeCampaignMap)

int campaignIndex(const char* name)
{
    for (int i = 0; i < int(countof(campaigns)); ++i)
    {
        if (!q_strcasecmp(name, campaigns[i].folder) ||
            (campaigns[i].checks.alias && !q_strcasecmp(name, campaigns[i].checks.alias)))
        {
            return i;
        }
    }
    return -1;
}

// The Epic Games Store's Quake (the 2021 release): the launcher's install manifests (<ProgramData>/Epic/
// EpicGamesLauncher/Data/Manifests/*.item, JSON; Windows only), each with its
// DisplayName and InstallLocation. A manifest counts when its name says Quake and its folder holds the rerelease's
// id1/pak0.pak, in rerelease/ (Steam's layout) or at its root (GOG's): that folder is the root. -noepic: none.
void addEpicRoots(za::Vector<za::String>& roots)
{
    za::String dir;
#ifdef _WIN32
    if (const char* programData = getenv("PROGRAMDATA"); programData && *programData)
    {
        dir = za::String{programData} + "/Epic/EpicGamesLauncher/Data/Manifests";
    }
#endif
    if (!dir.cStr()[0] || !qvr::files::isDirectory(dir.cStr()))
    {
        return;
    }
    qvr::files::forEachEntry(dir.cStr(),
                             [&](const char* name, bool isDirectory)
    {
        const za::SizeT n = ZA_STRLEN(name);
        if (isDirectory || n < 5 || q_strcasecmp(name + n - 5, ".item"))
        {
            return;
        }
        za::String text;
        if (!qvr::files::readText(qvr::files::join(dir.cStr(), name).cStr(), text))
        {
            return;
        }
        json_t* json = JSON_Parse(text.cStr());
        if (!json)
        {
            return;
        }
        const char* title    = json->root ? JSON_FindString(json->root, "DisplayName") : nullptr;
        const char* location = json->root ? JSON_FindString(json->root, "InstallLocation") : nullptr;
        if (title && location && *location && q_strcasestr(title, "quake"))
        {
            char path[MAX_OSPATH];
            q_snprintf(path, sizeof(path), "%s/rerelease/id1/pak0.pak", location);
            if (Sys_FileType(path) == FS_ENT_FILE)
            {
                q_snprintf(path, sizeof(path), "%s/rerelease", location);
                roots.pushBack(za::String{path});
            }
            else
            {
                q_snprintf(path, sizeof(path), "%s/id1/pak0.pak", location);
                Sys_MatchFileCase(path); // or PAK0.PAK (sys.h)
                if (Sys_FileType(path) == FS_ENT_FILE)
                {
                    roots.pushBack(za::String{location});
                }
            }
        }
        JSON_Free(json);
    });
}

za::Vector<za::String> ownedRoots()
{
    // Explicit bases win, last base highest. Never add store roots to com_basedirs:
    // configs, saves and community caches must remain under the writable VR root.
    // (on the heap: MAX_BASEDIRS * 3 + 2 paths of PATH_MAX bytes is most of a megabyte of stack on Linux)
    za::Vector<za::String> roots;
    char                   path[MAX_OSPATH];
    const auto             addRoot = [&](const char* p) { roots.pushBack(za::String{p}); };
    if (!COM_CheckParm("-nosteam"))
    {
        steamgame_t owned{};
        char        install[MAX_OSPATH];
        if (Steam_FindGame(&owned, QUAKE_STEAM_APPID) && Steam_ResolvePath(install, sizeof(install), &owned))
        {
            q_snprintf(path, sizeof(path), "%s/rerelease", install);
            addRoot(path);
        }
    }
    if (!COM_CheckParm("-nogog"))
    {
        char install[MAX_OSPATH];
        if (Sys_GetGOGQuakeEnhancedDir(install, sizeof(install)))
        {
            addRoot(install);
        }
    }
    if (!COM_CheckParm("-noepic"))
    {
        addEpicRoots(roots);
    }
    for (int i = 0; i < com_numbasedirs; ++i)
    {
        q_snprintf(path, sizeof(path), "%s/../rerelease", com_basedirs[i]);
        addRoot(path);
        q_snprintf(path, sizeof(path), "%s/rerelease", com_basedirs[i]);
        addRoot(path);
        addRoot(com_basedirs[i]);
    }
    // The same folder by two spellings (Steam's install path and -basedir's "<Quake>/rerelease", their slashes or case)
    // counted once, at its highest place: the language tables were read from it twice (vrlogwarn 2026-11-26: "VR
    // language source" said twice for the rerelease's pak0.pak), the campaigns looked for in it twice.
    za::Vector<za::String> keys, unique;
    for (int r = static_cast<int>(roots.size()) - 1; r >= 0; --r)
    {
        const za::String key  = qvr::files::resolved(roots[static_cast<za::SizeT>(r)]);
        bool             seen = false;
        for (const za::String& k : keys)
        {
#ifdef _WIN32
            seen = seen || !q_strcasecmp(k.cStr(), key.cStr());
#else
            seen = seen || !ZA_STRCMP(k.cStr(), key.cStr());
#endif
        }
        if (seen)
        {
            continue;
        }
        keys.pushBack(key);
        unique.pushBack(roots[static_cast<za::SizeT>(r)]);
    }
    roots.clear();
    for (int u = static_cast<int>(unique.size()) - 1; u >= 0; --u)
    {
        roots.pushBack(unique[static_cast<za::SizeT>(u)]);
    }
    return roots;
}

void discoverCampaigns()
{
    if (discoveredCampaigns)
    {
        return;
    }
    discoveredCampaigns = true;
    // Explicit bases win, last base highest. Never add store roots to com_basedirs:
    // configs, saves and community caches must remain under the writable VR root.
    const auto roots = ownedRoots();
    for (int i = 3; i < int(countof(campaigns)); ++i)
    {
        Campaign& c     = campaigns[i];
        bool      found = false;
        for (int r = int(roots.size()) - 1; r >= 0 && !found; --r)
        {
            for (const char* name : {c.folder, c.checks.alias}) // (its own folder name first, then its alias)
            {
                char folder[MAX_OSPATH];
                if (!name)
                {
                    continue;
                }
                q_snprintf(folder, sizeof(folder), "%s/%s", roots[r].cStr(), name);
                if (Sys_FileType(folder) != FS_ENT_DIRECTORY)
                {
                    continue;
                }
                c.status = inspectPack(name, c.resources, c.resourceCount, roots[r].cStr());
                if (c.status == 0)
                {
                    continue;
                } // none of its data (a texture pack's folder): the next copy counts
                if (c.status == 1 && c.checks.version)
                {
                    c.status = c.checks.version(folder);
                } // (AD's, Dwell's release)
                q_strlcpy(c.root, roots[r].cStr(), sizeof(c.root));
                q_strlcpy(c.dir, name, sizeof(c.dir));
                // A damaged higher-priority owned copy is explicit, never masked by another release.
                found = true;
                break;
            }
        }
    }
}

// `syncHub`: the hub's choice (vr_activestartpaknameidx, archived) made the active campaign's too: when a campaign is
// chosen (the selector, a map or a changelevel that picks one), never when the game folders are only rebuilt (a map
// package mounted, a mission pack re-added): that would undo a choice made at the hub's buttons before its portal.
// Nor when Quake's campaign is made active only for one of Quake VR's own maps (the hub, the tutorial, the calibration
// room: 1.0.1, a player's "after restarting, the hub shows the first campaign"), nor by Setup's preparation: the hub
// shows the campaign last played as the one chosen, across restarts (3, 4 and 5 too: the hub's lecterns name them all).
void publishCampaign(bool syncHub = false)
{
    VR_FileCacheSearchChanged(); // (another campaign: other folders skipped, VR_SkipSearchPath; the misses known go)
    if (!Cvar_FindVar("vr_campaign"))
    {
        return;
    }
    Cvar_SetROM("vr_honey_context", "0");
    if (syncHub)
    {
        Cvar_SetValueQuick(&qvr::vr_activestartpaknameidx, activeCampaign);
    }
    Cvar_SetROM("vr_campaign", va("%d", activeCampaign));
    Cvar_SetROM("vr_campaign_schema", va("%d", campaigns[activeCampaign].schema));
    for (int i = 3; i < int(countof(campaigns)); ++i)
    {
        Cvar_SetROM(va("vr_%s_status", campaigns[i].folder), va("%d", campaigns[i].status));
    }
}

constexpr const char* dopaLanguageKeys[] = {
#include "vr_loc_dopa.inc"
};
constexpr const char* mg1LanguageKeys[] = {
#include "vr_loc_mg1.inc"
};
constexpr const char* mg3LanguageKeys[] = {
#include "vr_loc_mg3.inc"
};

bool campaignMultiplayerRequested()
{
    return Cvar_VariableValue("coop") || Cvar_VariableValue("deathmatch") || svs.maxclients > 1;
}

// The ready native campaigns accepted for single player only: Dimension of the Past, Dimension of the Machine
// (its Horde coop passed two-process tests, not yet a session with two headsets) and Dawn of the Machine (MG3.md
// decision 6: single player first; its co-op and dm1 later). Their multiplayer stays on the developer path
// (vr_campaign_native).
[[nodiscard]] bool soloOnly(int index)
{
    return index == 3 || index == 4 || index == 5 || index == 6;
}

int missingLanguage(int index, const char** first = nullptr)
{
    if (index < 3 || index > 5)
    {
        return 0;
    } // (AD support: Arcane Dimensions has no rerelease language table)
    const char* const* keys    = index == 3 ? dopaLanguageKeys : index == 4 ? mg1LanguageKeys : mg3LanguageKeys;
    const za::SizeT    count   = index == 3   ? countof(dopaLanguageKeys)
                                 : index == 4 ? countof(mg1LanguageKeys)
                                              : countof(mg3LanguageKeys);
    int                missing = 0;
    for (za::SizeT i = 0; i < count; ++i)
    {
        const char* text = LOC_GetRawString(keys[i]);
        if (!text || !*text || !ZA_STRCMP(text, keys[i]))
        {
            if (first && !missing)
            {
                *first = keys[i];
            }
            ++missing;
        }
    }
    return missing;
}

const char* campaignStatus(int i)
{
    return campaigns[i].status == 0   ? "missing"
           : campaigns[i].status == 2 ? "incomplete/corrupt"
           : campaigns[i].status == 3 ? va("another version: only %s is played", campaigns[i].checks.release)
           : campaigns[i].nativeReady
               ? (i >= 3 && Cvar_FindVar("language") && missingLanguage(i) ? "installed; language data incomplete" : "ready")
           : campaigns[i].checks.experimental ? "ready (experimental)"
                                              : "installed; native support in progress";
}

// Another campaign's data a campaign needs to start (null: none, or there): Quoth plays by Arcane Dimensions' rules
// (QUOTH.md), whose QuakeC precaches AD's own files. Without AD's data its start failed "Mod_LoadModel:
// progs/s_exp_small.spr not found" (questmods, 2026-11-24: AD's folder unreadable on his Quest), now refused as missing AD.
const char* missingRequirement(int index)
{
    return index == qvr::quoth::campaignIndex && campaigns[qvr::ad::campaignIndex].status != 1
               ? campaigns[qvr::ad::campaignIndex].title
               : nullptr;
}

void reportCampaigns()
{
    for (int i = 0; i < int(countof(campaigns)); ++i)
    {
        const Campaign& c = campaigns[i];
        Con_Printf("VR campaign %d %s: %s; start %s; schema %d; source %s\n",
                   i,
                   c.folder,
                   campaignStatus(i),
                   c.start,
                   c.schema,
                   c.root[0] ? c.root : "configured basedirs");
    }
    for (int i = 3; i < int(countof(campaigns)); ++i)
    {
        const char* first   = "none";
        const int   missing = missingLanguage(i, &first);
        Con_Printf("VR language %s: %d missing identifiers; first %s. Missing translations use owned English when available.\n",
                   campaigns[i].folder,
                   missing,
                   first);
    }
    Con_Printf("VR active campaign: %s (%d), VR progs highest.\n", campaigns[activeCampaign].folder, activeCampaign);
}

void reportPackStatus()
{
    for (int i = 0; i < 2; ++i)
    {
        Con_Printf("VR: %s %s. %s\n",
                   missionPacks[i],
                   packStatus[i] == 1   ? "available"
                   : packStatus[i] == 2 ? "incomplete/corrupt"
                                        : "missing",
                   packStatus[i] == 1 ? "Campaign and pack resources enabled."
                                      : "Optional for Quake; copy the owned pack data into its folder to enable it.");
    }
}

[[nodiscard]] bool gameDirAlreadyAdded(const char* game)
{
    // com_gamenames is "a;b;c" (without id1).
    const za::SizeT len = ZA_STRLEN(game);
    for (const char* p = com_gamenames; *p;)
    {
        if (!q_strncasecmp(p, game, len) && (p[len] == ';' || p[len] == '\0'))
        {
            return true;
        }

        p = ZA_STRCHR(p, ';');
        if (!p)
        {
            break;
        }
        ++p;
    }

    return false;
}

char* lastSeparator(char* s)
{
    char* slash     = ZA_STRRCHR(s, '/');
    char* backslash = ZA_STRRCHR(s, '\\');
    return slash > backslash ? slash : backslash;
}

// The game folder's name of a search path: its last component, or the folder a pak is in.
void gameFolderName(const char* path, char* out, za::SizeT size)
{
    char dir[MAX_OSPATH];
    q_strlcpy(dir, path, sizeof(dir));
    const char* ext = COM_FileGetExtension(dir);
    if (!q_strcasecmp(ext, "pak") || !q_strcasecmp(ext, "pk3") || !q_strcasecmp(ext, "zip"))
    {
        if (char* cut = lastSeparator(dir))
        {
            *cut = '\0';
        }
    }
    const char* sep = lastSeparator(dir);
    q_strlcpy(out, sep ? sep + 1 : dir, size);
}

} // namespace

// VR_LoadOwnedLocalization's store/rerelease roots, found once (they do not change while the game runs).
static za::Vector<za::String> ownedLocalizationRoots;
static bool                   ownedLocalizationRootsKnown = false;

// The filesystem asks for roots here without changing its writable basedirs.
// Language tables are borrowed individually; this never mounts their maps/models or
// changes com_basedirs (and therefore cannot redirect saves/configs to a store).
extern "C" char* VR_LoadOwnedLocalization(const char* name)
{
    if (ZA_STRNCMP(name, "localization/loc_", 17) != 0 || ZA_STRCHR(name, ':') || ZA_STRSTR(name, ".."))
    {
        return nullptr;
    }
    // The store and rerelease roots only, found once (Steam's, GOG's and Epic's lookups are not free, and the roots do
    // not change while the game runs): a base dir itself is on the search path already, its table read by
    // LOC_ReadFile, and reading it here too parsed and kept every entry twice.
    za::Vector<za::String>& roots = ownedLocalizationRoots;
    if (!ownedLocalizationRootsKnown)
    {
        ownedLocalizationRootsKnown = true;
        for (const za::String& r : ownedRoots())
        {
            bool base = false;
            for (int i = 0; i < com_numbasedirs && !base; ++i)
            {
                base = !q_strcasecmp(r.cStr(), com_basedirs[i]);
            }
            if (!base)
            {
                roots.pushBack(r);
            }
        }
    }
    char*      result = nullptr;
    za::SizeT  used   = 0;
    const auto append = [&](FILE* file, long offset, long length, const char* source)
    {
        constexpr long maxTable = 8 * 1024 * 1024;
        if (length <= 0 || length > maxTable || fseek(file, offset, SEEK_SET))
        {
            return;
        }
        char* buffer = static_cast<char*>(VR_HeapMalloc(static_cast<za::SizeT>(length) + 1));
        if (fread(buffer, 1, static_cast<za::SizeT>(length), file) != static_cast<za::SizeT>(length))
        {
            VR_HeapFree(buffer);
            return;
        }
        // A separate line between tables preserves the final entry of files without a newline.
        char marker[MAX_OSPATH + 32];
        q_snprintf(marker, sizeof(marker), "// vr-language-source %s\n", source);
        const za::SizeT markerLength = ZA_STRLEN(marker); // (not snprintf's count: a long path cut, not read past)
        result = static_cast<char*>(VR_HeapRealloc(result, used + markerLength + static_cast<za::SizeT>(length) + 2));
        ZA_MEMCPY(result + used, marker, markerLength);
        used += markerLength;
        ZA_MEMCPY(result + used, buffer, static_cast<za::SizeT>(length));
        used += static_cast<za::SizeT>(length);
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): result was grown by the marker, the file and 2
        result[used++] = '\n';
        result[used]   = 0;
        VR_HeapFree(buffer);
        Con_Printf("[skipnotify]VR language source: %s -> %s\n", name, source);
    };
    for (int r = int(roots.size()) - 1; r >= 0; --r)
    {
        char path[MAX_OSPATH];
        int  last = -1;
        for (int pak = 0; pak < 2048; ++pak)
        {
            q_snprintf(path, sizeof(path), "%s/id1/pak%d.pak", roots[r].cStr(), pak);
            Sys_MatchFileCase(path); // or PAK0.PAK (sys.h)
            FILE* file = fopen(path, "rb");
            if (!file)
            {
                break;
            }
            fclose(file);
            last = pak;
        }
        for (int pak = last; pak >= 0; --pak)
        {
            q_snprintf(path, sizeof(path), "%s/id1/pak%d.pak", roots[r].cStr(), pak);
            Sys_MatchFileCase(path); // or PAK0.PAK (sys.h)
            FILE* file = fopen(path, "rb");
            if (!file)
            {
                continue;
            }
            fseek(file, 0, SEEK_END);
            const long size = ftell(file);
            rewind(file);
            struct
            {
                char    id[4];
                za::I32 dirofs;
                za::I32 dirlen;
            } header{};
            if (fread(&header, sizeof(header), 1, file) == 1 && !ZA_MEMCMP(header.id, "PACK", 4))
            {
                const int offset = LittleLong(header.dirofs), length = LittleLong(header.dirlen);
                if (offset >= 12 && length >= 0 && length % sizeof(PackEntry) == 0 &&
                    length / sizeof(PackEntry) <= 2048 && offset <= size && length <= size - offset)
                {
                    for (int entry = 0; entry < length / int(sizeof(PackEntry)); ++entry)
                    {
                        PackEntry item{};
                        fseek(file, offset + entry * sizeof(PackEntry), SEEK_SET);
                        if (fread(&item, sizeof(item), 1, file) != 1)
                        {
                            break;
                        }
                        if (!ZA_MEMCHR(item.name, 0, sizeof(item.name)) || ZA_STRCMP(item.name, name) != 0)
                        {
                            continue;
                        }
                        const int pos = LittleLong(item.offset), len = LittleLong(item.length);
                        if (pos >= 12 && len > 0 && pos <= size && len <= size - pos)
                        {
                            append(file, pos, len, path);
                        }
                        break;
                    }
                }
            }
            fclose(file);
        }
        q_snprintf(path, sizeof(path), "%s/id1/%s", roots[r].cStr(), name);
        FILE* loose = fopen(path, "rb");
        if (loose)
        {
            fseek(loose, 0, SEEK_END);
            const long size = ftell(loose);
            append(loose, 0, size, path);
            fclose(loose);
        }
    }
    return result;
}

extern "C" const char* VR_GameDirectoryRoot(const char* dir, int index)
{
    const int i = campaignIndex(dir);
    if (i >= 3 && (nativeCampaignPaths || rebuildingCampaign) && discoveredCampaigns && campaigns[i].root[0])
    {
        return index == 0 ? campaigns[i].root : nullptr;
    }
    // quakevr from one base dir only: the last one that has it (the install's own; the installer's shortcuts pass
    // "-basedir <Quake> -basedir <Quake VR>"). A quakevr folder in the Quake folder too (an old zip install, or the
    // author's link to his checkout) was searched under it: with no saved config of its own, a new install ran that
    // folder's ironwail.cfg (its Menu Detail, voice notes, no first start), and listed its saves and maps.
    // 1.0.1: the last that has the game code (progs.dat, or a pak0.pak), else the last that has the folder. A quakevr
    // folder with a config and saves but no game code, in a later base dir (Ironwail's Saved Games user dir, where a
    // pre-release launched without -basedir saved them: COM_InitBaseDir's store branch adds it last), made every
    // progs.dat searched id's: Quake VR's gameplay off, weapons only props (VR_OnProgsLoaded's game code check).
    if (!q_strcasecmp(dir, vrGameDir) && com_numbasedirs > 1)
    {
        int only   = -1;
        int folder = -1;
        for (int i = com_numbasedirs - 1; i >= 0 && only < 0; --i)
        {
            if (Sys_FileType(va("%s/%s", com_basedirs[i], dir)) != FS_ENT_DIRECTORY)
            {
                continue;
            }
            folder = folder < 0 ? i : folder;
            if (COM_HasVRGameData(com_basedirs[i])) // (progs.dat, data/weapons.txt or pak0.pak: the C++ build has
            {                                       // no progs.dat)
                only = i;
            }
        }
        only = only >= 0 ? only : folder >= 0 ? folder : 0;
        return index == 0 ? com_basedirs[only] : nullptr;
    }
    return index < com_numbasedirs ? com_basedirs[index] : nullptr;
}

// Quake VR's own folder: com_gamedir in the shipped launches (quakevr the last game dir), the mod's under
// "-game quakevr -game <mod>" (an empty mod had no rigs/: the armed grunts' plates, "progs/vrgrunt.mdl#plate0 not
// found", ROUND26 "nogamedir"). com_gamedir when quakevr isn't mounted (a broken install, a test's own folders).
extern "C" void VR_QuakeVRGameDir(char* out, size_t size)
{
    const char* base = gameDirAlreadyAdded(vrGameDir) ? VR_GameDirectoryRoot(vrGameDir, 0) : nullptr;
    if (base && base[0])
    {
        q_snprintf(out, size, "%s/%s", base, vrGameDir);
    }
    else
    {
        q_strlcpy(out, com_gamedir, size);
    }
}

namespace
{
// strtok without its hidden state: the next non-empty token of `cursor` split on `seps`, terminated in place (cursor
// moves past it), or null when none is left.
char* splitNext(char*& cursor, const char* seps)
{
    char* p = cursor + ZA_STRSPN(cursor, seps);
    if (!*p)
    {
        cursor = p;
        return nullptr;
    }
    char* end = p + ZA_STRCSPN(p, seps);
    cursor    = *end ? end + 1 : end;
    *end      = '\0';
    return p;
}
} // namespace

extern "C" void VR_PrepareCampaignDirectories(const char* paths)
{
    discoverCampaigns();
    if (rebuildingCampaign)
    {
        return;
    }
    char copy[1024];
    q_strlcpy(copy, paths, sizeof(copy));
    bool  vr       = false;
    int   selected = 0;
    char* cursor   = copy;
    for (char* p = splitNext(cursor, ";"); p; p = splitNext(cursor, ";"))
    {
        if (!q_strcasecmp(p, vrGameDir))
        {
            vr = true;
        }
        const int i = campaignIndex(p);
        if (i > 0)
        {
            selected = i;
        }
    }
    nativeCampaignPaths = vr;
    if (vr && selected >= 3 && campaigns[selected].status != 1) // (the packs' status is read when quakevr is added)
    {
        // Its data missing or damaged: nothing of it would be mounted, and its start map (isolated per campaign in
        // VR_SkipSearchPath) found nowhere. Quake instead, said once.
        Con_Printf("VR: %s is %s; starting with Quake. Supply its complete owned data in <basedir>/%s.\n",
                   campaigns[selected].folder,
                   campaignStatus(selected),
                   campaigns[selected].folder);
        selected = 0;
    }
    if (vr)
    {
        activeCampaign  = selected;
        developerNative = selected >= 3 && !campaigns[selected].nativeReady;
    }
    publishCampaign();
}

extern "C" void VR_InitCampaignDirectories()
{
    char paths[1024] = {};
    for (int i = 0; i < com_argc - 1; ++i)
    {
        if (!q_strcasecmp(com_argv[i], "-game"))
        {
            q_strlcat(paths, com_argv[++i], sizeof(paths));
            q_strlcat(paths, ";", sizeof(paths));
        }
    }
    VR_PrepareCampaignDirectories(paths);
}

namespace
{
bool selectCampaign(int selected, bool developer, bool start, bool syncHub = true)
{
    if (selected < 0 || selected >= int(countof(campaigns)))
    {
        return false;
    }
    Campaign& c = campaigns[selected];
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
                   campaigns[qvr::ad::campaignIndex].folder);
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
    const bool changed = activeCampaign != selected;
    activeCampaign     = selected;
    developerNative    = developer && selected >= 3; // (only the native campaigns have gates it opens)
    publishCampaign(syncHub);
    if (changed || !gameDirAlreadyAdded(vrGameDir))
    {
        rebuildingCampaign = true;
        COM_ReloadVRGame("quakevr");
        rebuildingCampaign = false;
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
                       campaigns[activeCampaign].folder);
        }
        return;
    }
    const char* file   = Cmd_Argv(1);
    const bool  exists = COM_FileExists(file, nullptr);
    Con_Printf("VR campaign source: %s -> %s; campaign %s\n",
               file,
               exists ? com_filesource : "missing",
               campaigns[activeCampaign].folder);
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
    const int i = campaignIndex(Cmd_Argv(1));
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
    return index >= 0 && index < int(countof(campaigns))
               ? va("%s: %s",
                    campaigns[index].title,
                    campaigns[index].status == 1 && !campaigns[index].nativeReady
                        ? (campaigns[index].checks.experimental ? "experimental" : "native in progress")
                        : campaignStatus(index))
               : "";
}
// Select Campaign's tag right of a campaign's title (archive/ROUND25.md, "campvis"): only the exceptions, in a word or
// two (the help line has the whole status); "" while it is just ready to play.
extern "C" const char* VR_CampaignTag(int index)
{
    if (index < 0 || index >= int(countof(campaigns)))
    {
        return "";
    }
    const Campaign& c = campaigns[index];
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
    if (index < 0 || index >= int(countof(campaigns)))
    {
        return "";
    }
    const Campaign& c      = campaigns[index];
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
// AD's, Dwell's: played from Select Campaign after a notice, by their developer launch (vr_menu.cpp).
extern "C" int VR_CampaignExperimental(int index)
{
    return index >= 0 && index < int(countof(campaigns)) && campaigns[index].checks.experimental;
}
extern "C" int VR_CampaignInstalled(int index)
{
    return index >= 0 && index < int(countof(campaigns)) && campaigns[index].status == 1 && !missingRequirement(index);
}
extern "C" int VR_CampaignUnavailable(int index)
{
    return index < 0 || index >= int(countof(campaigns)) || campaigns[index].status != 1 || missingRequirement(index) ||
           !campaigns[index].nativeReady || (index >= 3 && missingLanguage(index)) ||
           (soloOnly(index) && campaignMultiplayerRequested());
}

// Setup's preparation (vr_prepare.cpp) goes through the campaigns: each one's folder, start map, whether its folder is
// on the search path only while it is the active one (Dimension of the Past, of the Machine, Dawn of the Machine: the
// mission packs' folders are on Quake's too), and the campaign made the active one without a map (the selector's way:
// the game folders rebuilt, the server shut down; false, and nothing changed, when it cannot be played).
extern "C" int VR_CampaignCount()
{
    return int(countof(campaigns));
}
extern "C" const char* VR_CampaignFolder(int index)
{
    return index >= 0 && index < int(countof(campaigns)) ? campaigns[index].folder : "";
}
extern "C" const char* VR_CampaignStartMap(int index)
{
    return index >= 0 && index < int(countof(campaigns)) ? campaigns[index].start : "";
}
extern "C" int VR_CampaignFolderOnlyWhenActive(int index)
{
    return index >= 3 && index < int(countof(campaigns));
}
extern "C" int VR_SelectCampaignNoMap(int index)
{
    return !VR_CampaignUnavailable(index) && selectCampaign(index, false, false, false) ? 1 : 0;
}
// (vr_scenario's add-on maps: an experimental campaign is selected the developer's way, as `vr_campaign_native` and a
// -game start do; VR_SelectCampaignNoMap refuses it, so once another campaign was selected AD's maps were never found.)
extern "C" int VR_SelectCampaignNoMapNative(int index)
{
    return VR_CampaignInstalled(index) && selectCampaign(index, index >= 3 && !campaigns[index].nativeReady, false, false)
               ? 1
               : 0;
}
extern "C" void VR_GameFolderName(const char* path, char* out, za::SizeT size)
{
    gameFolderName(path, out, size);
}

// Multiplayer (mpcampaign; vr_mpdownload.cpp): a remote client plays the campaign of the server it joins (QVR_SVC_CAMPAIGN,
// before each svc_serverinfo), made the active one as the selector makes it (no map started), and its own campaign
// comes back once it left. Before, a client kept its own: one on Dissolution joining a Quake coop server read rogue's
// start.bsp ("Model *43 not found") and its Load Autosave list hid the server's coop saves as another game's.
namespace
{
// seat-shared: the one game folder (every seat's client plays the same server)
int  joinedOwnCampaign  = -1;    // the client's own campaign while it plays a server's (-1: its own is the active one)
bool joinedOwnDeveloper = false; // seat-shared: and its developerNative then
} // namespace

extern "C" int VR_CampaignIndexOf(const char* folder)
{
    return folder && *folder ? campaignIndex(folder) : -1;
}

// Why this game can't play campaign `index` a server runs ("" when it can): data missing, incomplete or another
// version, language data incomplete. The server checked its own gates (single-player only, native in progress): a
// client follows it. vr_mp_test_campaign_missing <folder> (tests): that campaign taken for one this game lacks.
extern "C" const char* VR_CampaignMissingForJoin(int index)
{
    if (index < 0 || index >= int(countof(campaigns)))
    {
        return "it is not a campaign this version of Quake VR knows";
    }
    const Campaign& c = campaigns[index];
    if (qvr::vr_mp_test_campaign_missing.string[0] && campaignIndex(qvr::vr_mp_test_campaign_missing.string) == index)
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
    if (!gameDirAlreadyAdded(vrGameDir) || index < 0 || index >= int(countof(campaigns)) || campaigns[index].status != 1)
    {
        return 0;
    }
    if (index == activeCampaign)
    {
        return 1;
    }
    const bool inPlace = index <= 2 && activeCampaign <= 2;
    if (!inPlace && !rebuild)
    {
        return 0;
    }
    const int  own          = activeCampaign;
    const bool ownDeveloper = developerNative;
    if (inPlace)
    {
        activeCampaign = index;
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
    if (own < 0 || own == activeCampaign || !gameDirAlreadyAdded(vrGameDir))
    {
        return -1;
    }
    if (own <= 2 && activeCampaign <= 2)
    {
        activeCampaign = own;
        publishCampaign(false);
    }
    else if (!selectCampaign(own, joinedOwnDeveloper, false, false))
    {
        return -1;
    }
    developerNative = joinedOwnDeveloper;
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

extern "C" void VR_BeforeAddGameDirectory(const char* dir)
{
    if (addingMissionPacks || q_strcasecmp(dir, vrGameDir))
    {
        return;
    }

    nativeCampaignPaths = true;
    discoverCampaigns();
    packStatus[0]      = inspectPackCached(0, "hipnotic", hipnoticResources, countof(hipnoticResources));
    packStatus[1]      = inspectPackCached(1, "rogue", rogueResources, countof(rogueResources));
    addingMissionPacks = true;
    for (int i = 0; i < 2; ++i)
    {
        const char* pack = missionPacks[i];
        if (packStatus[i] == 1 && !gameDirAlreadyAdded(pack))
        {
            COM_AddGameDirectory(pack);
        }
    }
    // The campaigns whose content plays in every campaign (a row's skipOutside: Arcane Dimensions' models, sounds and
    // HUD icons, decision 16; Dwell's models and sounds, DWELL.md P2a) while their release is installed, under the
    // active campaign's folder, whose files win (VR_SkipSearchPath: the row's skipOutside).
    for (int i = 3; i < static_cast<int>(countof(campaigns)); ++i)
    {
        if (i != activeCampaign && campaigns[i].checks.skipOutside && campaigns[i].status == 1 &&
            !gameDirAlreadyAdded(campaignDir(campaigns[i])))
        {
            COM_AddGameDirectory(campaignDir(campaigns[i]));
        }
    }
    if (activeCampaign >= 3 && campaigns[activeCampaign].status == 1 &&
        !gameDirAlreadyAdded(campaignDir(campaigns[activeCampaign])))
    {
        COM_AddGameDirectory(campaignDir(campaigns[activeCampaign]));
    }
    // The active map package's own folder (vr_mapinstall.cpp), last before quakevr: over the stock game and the
    // packs, under every file of Quake VR's own.
    qvr::mapinstall::mountActive();
    addingMissionPacks  = false;
    campaigns[1].status = packStatus[0];
    campaigns[2].status = packStatus[1];
    publishCampaign();
}

extern "C" int VR_QuakeVRMounted()
{
    return gameDirAlreadyAdded(vrGameDir) ? 1 : 0;
}

// The game folders rebuilt as they are (quakevr, its packs, the campaign, the map package now active), the selected
// campaign kept: COM_ReloadVRGame alone would read the campaign from its "quakevr" argument (Quake's).
extern "C" void VR_ReloadVRGameKeepCampaign()
{
    rebuildingCampaign = true;
    COM_ReloadVRGame("quakevr");
    rebuildingCampaign = false;
}

extern "C" void VR_MusicWhich_f(); // vr_music.cpp
namespace
{
void gameDataNoticeCommand(); // (below)
} // namespace
extern "C" void VR_RegisterPackStatus()
{
    Cmd_AddCommand("vr_music_which", VR_MusicWhich_f);
    Cvar_SetROM("vr_hipnotic_status", va("%d", packStatus[0]));
    Cvar_SetROM("vr_rogue_status", va("%d", packStatus[1]));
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
               campaigns[activeCampaign].folder,
               activeCampaign,
               campaigns[activeCampaign].schema,
               campaignStatus(activeCampaign));
    reportPackStatus();
}

// Quake, Scourge of Armagon and Dissolution of Eternity each have a maps/start.bsp; with all
// three layered the last one would always win. vr_activestartpaknameidx (0 Quake, 1 SoA, 2 DoE,
// set by the vrstart hub's buttons) picks the campaign whose start map "start" loads, as the old
// engine's COM_FindFile did for its paks: the other campaigns' folders are skipped for it.
extern "C" int VR_SkipSearchPath(const char* filename, const char* path)
{
    if (qvr::mapinstall::skipSearchPath(path)) // (a map package's folder, while the stock game alone is asked)
    {
        return 1;
    }
    if (!gameDirAlreadyAdded(vrGameDir))
    {
        return 0;
    }

    // The maps more than one campaign has under the same name: start for Quake and its mission packs (they have no end,
    // hub or dm1 of their own: isolating those would hide Quake's while one of them is active); start, end, hub and
    // dm1 while one of the newer campaigns is active (theirs in place of Quake's).
    // (Arcane Dimensions has a start of its own only: its hub's original slipgates lead to Quake's end, so Quake's end,
    // hub and dm1 stay visible while it runs; round 22, the hub's end slipgate stopped on "cannot find map".)
    const bool sharedOthers = activeCampaign >= 3 &&
                              !campaigns[activeCampaign].checks.release; // (the third-party
                                                                         // ones, AD's, Dwell's, Quoth's: a start of their own only)
    const bool start = ZA_STRNCMP(filename, "maps/start.", 11) == 0 ||
                       (sharedOthers &&
                        (ZA_STRNCMP(filename, "maps/end.", 9) == 0 || ZA_STRNCMP(filename, "maps/hub.", 9) == 0 ||
                         ZA_STRNCMP(filename, "maps/dm1.", 9) == 0));
    char       name[MAX_OSPATH];
    gameFolderName(path, name, sizeof(name));
    const int i = campaignIndex(name);
    if (i < 0)
    {
        return 0;
    }
    if (!ZA_STRCMP(filename, "progs.dat") && i >= 3)
    {
        return 1;
    }
    if (campaigns[i].checks.skipInFolder && campaigns[i].checks.skipInFolder(filename))
    {
        return 1;
    } // (AD's, Dwell's: only their own files)
    if (campaigns[i].checks.skipOutside && i != activeCampaign)
    {
        return campaigns[i].checks.skipOutside(filename) ? 1 : 0;
    } // (AD's, Dwell's: and in another campaign, only their models, sounds, icons)
    if (i >= 3)
    {
        return i != activeCampaign;
    }
    if (start)
    {
        return i != activeCampaign;
    }
    // Isolate campaign maps and sidecars, while retaining optional pack brush models
    // (e.g. maps/b_explob.bsp) used by VR's global resource precaches.
    if (activeCampaign >= 3 && !ZA_STRNCMP(filename, "maps/", 5) && i != activeCampaign)
    {
        char map[MAX_QPATH];
        COM_StripExtension(filename, map, sizeof(map));
        if (!ZA_STRCMP(map, "maps/start") ||
            (sharedOthers && (!ZA_STRCMP(map, "maps/hub") || !ZA_STRCMP(map, "maps/end") || !ZA_STRCMP(map, "maps/dm1"))))
        {
            return 1;
        }
        const Campaign& c = campaigns[activeCampaign];
        for (za::SizeT r = 0; r < c.resourceCount; ++r)
        {
            if (ZA_STRNCMP(c.resources[r], "maps/", 5) != 0)
            {
                continue;
            }
            char owned[MAX_QPATH];
            COM_StripExtension(c.resources[r], owned, sizeof(owned));
            if (!ZA_STRCMP(owned, map))
            {
                return 1;
            }
        }
    }
    return 0;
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
    gameFolderName(folder, game, sizeof(game));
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
    gameFolderName(com_filesource, out, size);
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
    qvr::weapons::resetCaches();
    qvr::sightalign::resetCaches(); // the sight lines (a mod's own guns)
    qvr::avatar::reset();
    qvr::flashlight::onGameDirChanged();
    qvr::bigfont::onGameDirChanged();
    qvr::gadget::onGameDirChanged();
    qvr::toolgun::icons::onGameDirChanged(); // (the toolgun panel's thumbnails, made again from the new files)
    qvr::menu::iconsGameDirChanged();        // (the menu's icon pickers' copies of them)
    qvr::mem::on(qvr::mem::GameDirChange);   // the registered caches that name it (vr_mem.hpp)
    Con_DPrintf("VR: game directory changed: model and game file caches emptied\n");
}

extern "C" void VR_AfterAddGameDirectory(const char* dir)
{
    if (q_strcasecmp(dir, vrGameDir))
    {
        return;
    }

    if (Cvar_FindVar("vr_hipnotic_status"))
    {
        Cvar_SetROM("vr_hipnotic_status", va("%d", packStatus[0]));
        Cvar_SetROM("vr_rogue_status", va("%d", packStatus[1]));
        reportPackStatus();
    }
    standard_quake = true;
    hipnotic       = false;
    rogue          = false;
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
    if (named != current && campaigns[named].status != 1 && COM_FileExists(va("maps/%s.bsp", map), nullptr))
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
        return activeCampaign == 0 || selectCampaign(0, false, false, false);
    }
    int requested = campaignForMap(map, activeCampaign);
    if (!ZA_STRCMP(map, "start") && activeCampaign <= 2)
    {
        const int legacy = static_cast<int>(qvr::vr_activestartpaknameidx.value);
        if (legacy < 0 || legacy >= int(countof(campaigns)))
        {
            Con_Printf("VR: invalid campaign index %d; choose a campaign first.\n", legacy);
            return 0;
        }
        // (3 and over: the hub's choice of a campaign with a game folder of its own, which only its teleporter starts:
        // VR_CanChangeCampaignMap; "start" is then the running campaign's)
        requested = legacy <= 2 ? legacy : activeCampaign;
    }
    if (campaigns[requested].status != 1 || requested != activeCampaign ||
        (requested >= 3 && !developerNative &&
         (!campaigns[requested].nativeReady || missingLanguage(requested) ||
          (soloOnly(requested) && campaignMultiplayerRequested()))))
    {
        return selectCampaign(requested, developerNative, false);
    }
    char source[MAX_OSPATH] = {};
    if (COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        gameFolderName(com_filesource, source, sizeof(source));
    }
    Cvar_SetROM("vr_honey_context", !q_strcasecmp(source, "honey") ? "1" : "0");
    return 1;
}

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
    return saved >= 0 && saved < int(countof(campaigns)) ? saved : -1;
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
    if (saved != activeCampaign && !selectCampaign(saved, saved >= 3 && !campaigns[saved].nativeReady, false))
    {
        return 0;
    }
    char source[MAX_OSPATH] = {};
    if (COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        gameFolderName(com_filesource, source, sizeof(source));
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
    int requested = campaignForMap(map, activeCampaign);
    if (!ZA_STRCMP(map, "start") && activeCampaign <= 2)
    {
        const int legacy = static_cast<int>(qvr::vr_activestartpaknameidx.value);
        requested        = legacy >= 0 && legacy <= 2 ? legacy : activeCampaign;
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
    if (requested != activeCampaign)
    {
        if (requested <= 2 && activeCampaign <= 2 && campaigns[requested].status == 1)
        {
            activeCampaign = requested;
            publishCampaign(!VR_IsVrMap(map));
        }
        else
        {
            Host_Error("VR: %s belongs to %s, not the campaign now running (%s); choose it in Official Campaigns",
                       map,
                       campaigns[requested].title,
                       campaigns[activeCampaign].title);
        }
    }
    if (soloOnly(activeCampaign) && !developerNative && campaignMultiplayerRequested())
    {
        Host_Error("VR: %s is single-player only; set coop 0, deathmatch 0 and maxplayers 1",
                   campaigns[activeCampaign].title);
    }
    // A campaign's map running (a save loaded in the campaign already active too): the hub's choice is the campaign
    // last played (publishCampaign).
    if (!VR_IsVrMap(map) && static_cast<int>(qvr::vr_activestartpaknameidx.value) != activeCampaign)
    {
        Cvar_SetValueQuick(&qvr::vr_activestartpaknameidx, activeCampaign);
    }
    // The hub's Continue button (QC buttons.qc: shown only when there is a save to continue) reads it as it spawns.
    if (VR_IsVrMap(map))
    {
        VR_ContinueRefresh();
    }
    char source[MAX_OSPATH] = {};
    if (COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        gameFolderName(com_filesource, source, sizeof(source));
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
    const int installed = 1 + (packStatus[0] == 1) + 2 * (packStatus[1] == 1);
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
        if (savedCampaign < 0 || savedCampaign >= int(countof(campaigns)))
        {
            Con_Printf("VR: save has an invalid campaign context.\n");
            return 0;
        }
        // Ready campaign saves obey ordinary data/solo readiness, including when already active.
        // Keep unfinished developer-save behavior for the campaigns still being ported.
        if (savedCampaign >= 3 && campaigns[savedCampaign].nativeReady)
        {
            if (!selectCampaign(savedCampaign, false, false))
            {
                SCR_CenterPrint(va("This save is of %s,\nwhich can't be started now:\nnot loaded (see the console)",
                                   campaigns[savedCampaign].title));
                return 0;
            }
        }
        else if (savedCampaign != activeCampaign &&
                 !selectCampaign(savedCampaign, savedCampaign >= 3 && !campaigns[savedCampaign].nativeReady, false))
        {
            SCR_CenterPrint(va("This save is of %s,\nwhich can't be started now:\nnot loaded (see the console)",
                               campaigns[savedCampaign].title));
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
    if (Q_atoi(com_token) != 1 + (packStatus[0] == 1) + 2 * (packStatus[1] == 1))
    {
        return -1;
    }
    COM_Parse(context + ZA_STRLEN("\"vr_save_campaign\""));
    const int saved = Q_atoi(com_token);
    if (saved < 0 || saved >= int(countof(campaigns)) || VR_CampaignUnavailable(saved))
    {
        return -1;
    }
    return saved;
}

extern "C" const char* VR_CampaignTitle(int index)
{
    return index >= 0 && index < int(countof(campaigns)) ? campaigns[index].title : "";
}

extern "C" int VR_ActiveCampaign()
{
    return activeCampaign;
}
extern "C" int VR_CampaignForMap(const char* map)
{
    return gameDirAlreadyAdded(vrGameDir) ? campaignForMap(map, activeCampaign) : activeCampaign;
}

extern "C" int VR_IsNewCampaignDirectory(const char* dir)
{
    return campaignIndex(dir) >= 3;
}
extern "C" int VR_IsCampaignDirectory(const char* dir)
{
    return campaignIndex(dir) >= 0;
}

namespace
{
// Quake VR's game data not found at start (COM_AddVRGameArg: a broken install): the folder it should be in (the
// exe's), said in the menus' status box (VR_MenuDrawStatus) and once in the game (loadNoticeFrame). vr_gamedata_notice
// 1 previews both on a good install.
za::String gameDataMissingIn;             // seat-shared: the install's (one process, one game folder)
bool       gameDataNoticePending = false; // seat-shared: said once in the game, whichever seat draws first
bool       gameDataPreview       = false; // seat-shared: a debug preview of the install's notice
char       gameDataNoticeText[512];       // seat-shared: the install's notice text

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
    if (!gameDataMissingIn.empty())
    {
        Con_Printf("vr_gamedata_notice: Quake VR's game data wasn't found at start (looked in %s)\n",
                   gameDataMissingIn.cStr());
    }
    else
    {
        Con_Printf("vr_gamedata_notice: Quake VR's game data found (game dirs %s)%s\n",
                   com_gamenames,
                   gameDataPreview ? "; its missing notice previewed (vr_gamedata_notice 0 ends it)" : "");
    }
}
} // namespace

extern "C" void VR_NoteGameDataMissing(const char* exedir)
{
    gameDataMissingIn     = za::String{exedir && *exedir ? exedir : "."};
    gameDataNoticePending = true;
}

extern "C" const char* VR_GameDataMissingFolder()
{
    if (!gameDataMissingIn.empty())
    {
        return gameDataMissingIn.cStr();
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
extern "C" int VR_IsNativeCampaignLaunch()
{
    for (int i = 0; i < com_argc - 1; ++i)
    {
        if (!q_strcasecmp(com_argv[i], "-game") && !q_strcasecmp(com_argv[i + 1], vrGameDir))
        {
            return 1;
        }
    }
    return 0;
}

extern "C" int VR_ShouldMountCampaignDirectory(const char* dir)
{
    const int i = campaignIndex(dir);
    // Native explicit -game/game pack tokens are represented by context only. The
    // VR hook mounts the selected pack after optional packs, before VR overrides.
    return !nativeCampaignPaths || i < 3 || (addingMissionPacks && i == activeCampaign && campaigns[i].status == 1) ||
           (addingMissionPacks && i >= 0 && campaigns[i].checks.skipOutside &&
            campaigns[i].status == 1); // (AD's, Dwell's: in every campaign)
}

// Hub portals use changelevel, which preserves spawn parms. Stock selections need
// only context changes; changing the mounted expansion starts a fresh map instead.
extern "C" int VR_CanChangeCampaignMap(const char* map)
{
    if (!gameDirAlreadyAdded(vrGameDir))
    {
        return 1;
    }
    if (VR_IsVrMap(map) && activeCampaign != 0)
    {
        Cbuf_InsertText(va("vr_campaign_hub %s\n", map));
        return 0;
    }
    int requested = activeCampaign;
    if (!ZA_STRCMP(map, "start") && activeCampaign <= 2)
    {
        requested = static_cast<int>(qvr::vr_activestartpaknameidx.value);
        // The hub's choice of a campaign with a game folder of its own (vrstart's lecterns 3-8: Dimension of
        // the Past, of the Machine, Dawn of the Machine, AD, Dwell, Quoth): its teleporter runs the selector, which
        // rebuilds the folders and starts the campaign's first map (a changelevel can't). From any other map such a
        // choice is stale: "start" stays the running campaign's.
        if (requested >= 3 && requested < int(countof(campaigns)))
        {
            if (VR_IsVrMap(sv.name))
            {
                // (once in 2 s: a campaign that can't start says why, not every frame its teleporter is touched)
                if (realtime - hubSelectTime > 2.0)
                {
                    hubSelectTime = realtime;
                    // (the mods' lecterns, 6-8: Arcane Dimensions, Dwell, Quoth, experimental: their developer launch,
                    // as Select Campaign's rows after their notice; vrnotes1122c2)
                    Cbuf_InsertText(
                        va("%s %s\n",
                           campaigns[requested].checks.experimental ? "vr_campaign_native" : "vr_campaign_select",
                           campaigns[requested].folder));
                }
                return 0;
            }
            requested = activeCampaign;
        }
    }
    else
    {
        requested = campaignForMap(map, activeCampaign);
    }
    if (requested < 0 || requested >= int(countof(campaigns)) || campaigns[requested].status != 1)
    {
        Con_Printf("VR: campaign unavailable; choose an installed campaign in Official Campaigns.\n");
        return 0;
    }
    if (requested != activeCampaign && (requested >= 3 || activeCampaign >= 3))
    {
        Con_Printf("VR: use the campaign selector to change expansion paths before starting a new campaign.\n");
        return 0;
    }
    activeCampaign = requested;
    publishCampaign(true);
    char source[MAX_OSPATH] = {};
    if (COM_FileExists(va("maps/%s.bsp", map), nullptr))
    {
        gameFolderName(com_filesource, source, sizeof(source));
    }
    Cvar_SetROM("vr_honey_context", !q_strcasecmp(source, "honey") ? "1" : "0");
    return 1;
}

extern "C" int VR_HasNativeCampaignDirectory(const char* paths)
{
    const za::SizeT length = ZA_STRLEN(vrGameDir);
    for (const char* p = paths; p && *p;)
    {
        if (!q_strncasecmp(p, vrGameDir, length) && (p[length] == ';' || !p[length]))
        {
            return 1;
        }
        p = ZA_STRCHR(p, ';');
        if (p)
        {
            ++p;
        }
    }
    return 0;
}
extern "C" int VR_CampaignDataAvailable(const char* dir)
{
    const int i = campaignIndex(dir);
    return i >= 3 && campaigns[i].status == 1;
}

// A file of an owned pack read in place without mounting it (MG3.md, "Decisions": an expansion's weapons usable
// in any campaign when its data is there): "owned/<folder>/<path>" names <path> in that discovered Dopa/MG1/MG3 folder
// (its loose file, else its highest pak that has it), whichever campaign is active; the pack's own files never shadow
// Quake VR's (its progs/v_hammer.mdl is the Super Axe, Quake VR's the Hipnotic Mjolnir). Nothing is copied or written.
// Returns 0 when `name` is not such a name, -1 when it is but the file is not there, 1 when found: `out` the pak or
// the loose file, `*offset`/`*length` the file inside it, `*packed` whether `out` is a pak. Any thread (a worker's
// image lookups): it reads only what discovery found at startup, never discovering itself. A sound's name is the
// same under sound/ ("sound/owned/mg3/rogre/ogwake.wav": precache_sound("owned/mg3/rogre/ogwake.wav"), as S_LoadSound
// puts sound/ before it): its pack's sound/rogre/ogwake.wav.
namespace
{

// The paks of an owned pack's folder (VR_OwnedFile): their files by name, read once a window of the file system's
// cache (vr_fscache.cpp, VR_FileCacheWindow: the main thread while the game starts or a map loads). A load asks for
// hundreds of an owned pack's optional files that mostly aren't there (owned/mg3/progs/rknight.mdl_0.png, its _norm,
// _bump...), and each lookup listed the paks and read every one's directory: ~0.1 ms, 80 ms of a vrtesthall load
// (2026-10-30). Read again in the next window (a pak added or changed meanwhile is seen as before); other threads and
// lookups outside the windows read the paks as before.
struct OwnedPakFile
{
    int pak;    // OwnedIndex::paks's
    int offset; // in it
    int length;
};
struct OwnedIndex
{
    unsigned long long                                     window{0}; // VR_FileCacheWindow's when read (0: never)
    za::String                                             folder;    // the folder read (root/folder)
    za::Vector<za::String>                                 paks;
    ankerl::unordered_dense::map<za::String, OwnedPakFile> files; // by name in lower case: the highest pak's
};
[[nodiscard]] za::SizeT heldBytes(const OwnedIndex& i)
{
    return qvr::mem::heldBytes(i.folder) + qvr::mem::heldBytes(i.paks) + qvr::mem::heldBytes(i.files);
}
struct OwnedIndexes
{
    OwnedIndex campaign[countof(campaigns)];
    auto       members()
    {
        return qvr::mem::list(campaign);
    }
};
qvr::mem::Cache<OwnedIndexes> ownedIndexes{"owned pack files", qvr::mem::GameDirChange};

// Campaign `c`'s folder's paks, as VR_OwnedFile looked them up: the highest first, each pak's first entry of a name
// (case aside) taken when it is sound, a name whose first entry isn't left to the lower paks.
void readOwnedIndex(OwnedIndex& index, const char* folder)
{
    index.folder = folder;
    index.paks.clear();
    index.files.clear();
    char path[MAX_OSPATH];
    for (int pak = 0; pak < 64; ++pak)
    {
        q_snprintf(path, sizeof(path), "%s/pak%d.pak", folder, pak);
        Sys_MatchFileCase(path); // or PAK0.PAK (sys.h)
        if (Sys_FileType(path) != FS_ENT_FILE)
        {
            break;
        }
        index.paks.pushBack(za::String{path});
    }
    za::Vector<PackEntry>                    entries;
    ankerl::unordered_dense::set<za::String> seen; // (this pak's names)
    char                                     lower[sizeof(PackEntry::name)];
    for (int pak = static_cast<int>(index.paks.size()) - 1; pak >= 0; --pak)
    {
        FILE* f = fopen(index.paks[pak].cStr(), "rb");
        if (!f)
        {
            continue;
        }
        fseek(f, 0, SEEK_END);
        const long fileSize = ftell(f);
        rewind(f);
        struct
        {
            char    id[4];
            za::I32 dirofs;
            za::I32 dirlen;
        } header{};
        if (fread(&header, sizeof(header), 1, f) == 1 && !ZA_MEMCMP(header.id, "PACK", 4))
        {
            const long dirOffset = LittleLong(header.dirofs), dirLength = LittleLong(header.dirlen);
            const long count = dirLength / static_cast<long>(sizeof(PackEntry));
            if (dirOffset >= 12 && dirLength >= 0 && dirLength % static_cast<long>(sizeof(PackEntry)) == 0 &&
                count <= 65536 && dirOffset <= fileSize && dirLength <= fileSize - dirOffset &&
                !fseek(f, dirOffset, SEEK_SET))
            {
                entries.resize(static_cast<za::SizeT>(count));
                if (count > 0 && fread(entries.data(), sizeof(PackEntry), static_cast<za::SizeT>(count), f) ==
                                     static_cast<za::SizeT>(count))
                {
                    seen.clear();
                    for (const PackEntry& e : entries)
                    {
                        if (!ZA_MEMCHR(e.name, 0, sizeof(e.name)))
                        {
                            continue;
                        }
                        q_strlcpy(lower, e.name, sizeof(lower));
                        q_strlwr(lower);
                        za::String key{lower};
                        if (!seen.insert(key).second)
                        {
                            continue;
                        }
                        const long pos = LittleLong(e.offset), len = LittleLong(e.length);
                        if (pos >= 12 && len >= 0 && pos <= fileSize && len <= fileSize - pos &&
                            index.files.find(key) == index.files.end())
                        {
                            index.files.emplace(ZA_MOVE(key),
                                                OwnedPakFile{pak, static_cast<int>(pos), static_cast<int>(len)});
                        }
                    }
                }
            }
        }
        fclose(f);
    }
}

} // namespace

extern "C" int VR_OwnedFile(const char* name, char* out, int size, int* offset, int* length, int* packed)
{
    constexpr char soundPrefix[] = "sound/owned/";
    const bool     sound         = !q_strncasecmp(name, soundPrefix, sizeof(soundPrefix) - 1);
    if (sound)
    {
        name += sizeof("sound/") - 1;
    }
    constexpr char prefix[] = "owned/";
    if (q_strncasecmp(name, prefix, sizeof(prefix) - 1))
    {
        return 0;
    }
    const char* folderStart = name + sizeof(prefix) - 1;
    const char* slash       = ZA_STRCHR(folderStart, '/');
    if (!slash || slash == folderStart || !slash[1] || ZA_STRSTR(name, "..") || ZA_STRCHR(name, ':') ||
        ZA_STRCHR(name, '\\'))
    {
        return -1;
    }
    char            folder[MAX_QPATH];
    const za::SizeT folderLength = static_cast<za::SizeT>(slash - folderStart);
    if (folderLength >= sizeof(folder))
    {
        return -1;
    }
    q_strlcpy(folder, folderStart, folderLength + 1);
    const int c = campaignIndex(folder);
    if (c < 3 || !discoveredCampaigns || campaigns[c].status != 1 || !campaigns[c].root[0])
    {
        return -1;
    }
    char        soundFile[MAX_QPATH];
    const char* file = slash + 1;
    if (sound)
    {
        q_snprintf(soundFile, sizeof(soundFile), "sound/%s", slash + 1);
        file = soundFile;
    }

    char path[MAX_OSPATH];
    q_snprintf(path, sizeof(path), "%s/%s/%s", campaigns[c].root, campaignDir(campaigns[c]), file);
    const unsigned long long window = VR_FileCacheWindow(); // (0: not the main thread's load window: asked as before)
    const int                listed = window ? VR_FileCacheHas(path) : -1;
    if (listed > 0 || (listed < 0 && Sys_FileType(path) == FS_ENT_FILE))
    {
        FILE* loose = fopen(path, "rb");
        if (loose)
        {
            fseek(loose, 0, SEEK_END);
            const long n = ftell(loose);
            fclose(loose);
            if (n >= 0)
            {
                q_strlcpy(out, path, size);
                *offset = 0;
                *length = static_cast<int>(n);
                *packed = 0;
                return 1;
            }
        }
    }
    if (window)
    {
        OwnedIndex& index = ownedIndexes.campaign[c];
        q_snprintf(path, sizeof(path), "%s/%s", campaigns[c].root, campaignDir(campaigns[c]));
        if (index.window != window || za::StringView{index.folder} != za::StringView{path})
        {
            readOwnedIndex(index, path);
            index.window = window;
        }
        char lower[MAX_QPATH];
        q_strlcpy(lower, file, sizeof(lower));
        q_strlwr(lower);
        const auto it = index.files.find(za::String{lower});
        if (ZA_STRLEN(file) >= sizeof(lower) || it == index.files.end())
        {
            return -1;
        }
        q_strlcpy(out, index.paks[it->second.pak].cStr(), size);
        *offset = it->second.offset;
        *length = it->second.length;
        *packed = 1;
        return 1;
    }
    int last = -1;
    for (int pak = 0; pak < 64; ++pak)
    {
        q_snprintf(path, sizeof(path), "%s/%s/pak%d.pak", campaigns[c].root, campaignDir(campaigns[c]), pak);
        Sys_MatchFileCase(path); // or PAK0.PAK (sys.h)
        if (Sys_FileType(path) != FS_ENT_FILE)
        {
            break;
        }
        last = pak;
    }
    za::Vector<PackEntry> entries; // (a few lookups a model: not kept)
    for (int pak = last; pak >= 0; --pak)
    {
        q_snprintf(path, sizeof(path), "%s/%s/pak%d.pak", campaigns[c].root, campaignDir(campaigns[c]), pak);
        Sys_MatchFileCase(path); // or PAK0.PAK (sys.h)
        FILE* f = fopen(path, "rb");
        if (!f)
        {
            continue;
        }
        fseek(f, 0, SEEK_END);
        const long fileSize = ftell(f);
        rewind(f);
        struct
        {
            char    id[4];
            za::I32 dirofs;
            za::I32 dirlen;
        } header{};
        bool found = false;
        if (fread(&header, sizeof(header), 1, f) == 1 && !ZA_MEMCMP(header.id, "PACK", 4))
        {
            const long dirOffset = LittleLong(header.dirofs), dirLength = LittleLong(header.dirlen);
            const long count = dirLength / static_cast<long>(sizeof(PackEntry));
            if (dirOffset >= 12 && dirLength >= 0 && dirLength % static_cast<long>(sizeof(PackEntry)) == 0 &&
                count <= 65536 && dirOffset <= fileSize && dirLength <= fileSize - dirOffset &&
                !fseek(f, dirOffset, SEEK_SET))
            {
                entries.resize(static_cast<za::SizeT>(count));
                if (count > 0 && fread(entries.data(), sizeof(PackEntry), static_cast<za::SizeT>(count), f) ==
                                     static_cast<za::SizeT>(count))
                {
                    for (const PackEntry& e : entries)
                    {
                        if (!ZA_MEMCHR(e.name, 0, sizeof(e.name)) || q_strcasecmp(e.name, file))
                        {
                            continue;
                        }
                        const long pos = LittleLong(e.offset), len = LittleLong(e.length);
                        if (pos >= 12 && len >= 0 && pos <= fileSize && len <= fileSize - pos)
                        {
                            q_strlcpy(out, path, size);
                            *offset = static_cast<int>(pos);
                            *length = static_cast<int>(len);
                            *packed = 1;
                            found   = true;
                        }
                        break;
                    }
                }
            }
        }
        fclose(f);
        if (found)
        {
            return 1;
        }
    }
    return -1;
}

// Read-in-place sources for vr_music.cpp. The active campaign's folder while the quakevr folder is mounted (its music
// is chosen per campaign, though Quake's and the two mission packs' folders are mounted together), else null.
extern "C" const char* VR_ActiveCampaignFolder()
{
    return gameDirAlreadyAdded(vrGameDir) ? campaigns[activeCampaign].folder : nullptr;
}

// The owned store/rerelease roots that are not base dirs (a base dir's folders are on the search path already),
// lowest priority first as ownedRoots lists them, found once (Steam's and GOG's lookups are not free); null past the end.
static za::Vector<za::String> ownedReadRoots;
static bool                   ownedReadRootsKnown = false;
extern "C" const char*        VR_OwnedReadRoot(int index)
{
    if (!ownedReadRootsKnown)
    {
        ownedReadRootsKnown = true;
        for (const za::String& r : ownedRoots())
        {
            bool base = false;
            for (int i = 0; i < com_numbasedirs && !base; ++i)
            {
                base = !q_strcasecmp(r.cStr(), com_basedirs[i]);
            }
            if (!base)
            {
                ownedReadRoots.pushBack(r);
            }
        }
    }
    return index >= 0 && index < int(ownedReadRoots.size()) ? ownedReadRoots[index].cStr() : nullptr;
}
