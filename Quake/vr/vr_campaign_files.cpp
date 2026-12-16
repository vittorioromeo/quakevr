// vr_campaign_files.cpp -- the "quakevr" game folder.
//
// The Quake VR progs contain the id1, Scourge of Armagon (hipnotic) and Dissolution of
// Eternity (rogue) campaigns in one. When the quakevr folder is added to the search path,
// the installed mission packs are layered underneath it automatically, and the engine is
// kept in standard-Quake mode: the mission-pack HUDs and weapon encodings do not apply
// to the VR progs, which use their own weapon IDs.

#include "vr_campaign_files.hpp"
#include "vr_campaign_registry.hpp"
#include "vr_process.hpp"
#include "vr_gamepaths.hpp"
#include "vr_files.hpp"
#include "vr_active_package.hpp"
#include "vr_mem.hpp"
#include "vr_alloccount.h"
#include "vr_api_fs.h"
#include "vr_api_content.h"
#include "vr_api_runtime.h"
#include "cvars/vr_cvars_misc_a.hpp"
#include "q_stdinc.h"
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "strl_fn.h"
#include "console.h"
#include "zone.h"
#include "cvar.h"
#include "Zancle/Base/Strspn.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Memchr.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
extern "C"
{
#include "steam.h"
#include "json.h" // (the engine's C header: Epic's install manifests)
}


namespace
{
using qvr::catalog::Campaign;
using qvr::catalog::campaignAt;
using qvr::files::gameDirAlreadyAdded;
using qvr::files::quakeRoot;
using qvr::files::vrGameDir;
struct PackEntry
{
    char    name[56];
    za::I32 offset;
    za::I32 length;
};

constexpr const char* missionPacks[] = {"hipnotic", "rogue"};


constexpr const char* hipnoticResources[] = {
#include "vr_pack_hipnotic.inc"
};
constexpr const char* rogueResources[] = {
#include "vr_pack_rogue.inc"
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
struct Mounts
{
    bool                   discoveredCampaigns{};
    bool                   developer{};
    bool                   rebuildingCampaign{};
    bool                   nativeCampaignPaths{};
    bool                   addingMissionPacks{};
    bool                   rootsKnown{};
    za::Vector<za::String> readRoots;
    za::String             missingRoot;

    // What inspectPackCached remembers from one call to the next (main thread, from the campaign scan and
    // VR_OnGameDirChanged): each pack's last file hash, what its files were inspected as, and whether either was
    // recorded. The two mission packs are fixed, so plain arrays feed the two campaign records.
    za::U64                        packSignatureMemo[2] = {};
    int                            packStatusMemo[2]    = {};
    bool                           packMemoValid[2]     = {};
    qvr::mem::Scratch<PackScratch> packScratch{"mission packs"};
};
qvr::mem::Process<Mounts> mounts;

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
    za::Vector<unsigned char>& bytes = mounts.packScratch.resourceBytes;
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
    za::Vector<unsigned char>& found = mounts.packScratch.found;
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
            za::Vector<PackEntry>& entries = mounts.packScratch.entries;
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
    if (!mounts.packMemoValid[which] || mounts.packSignatureMemo[which] != now)
    {
        mounts.packStatusMemo[which]    = inspectPack(game, resources, count);
        mounts.packSignatureMemo[which] = now;
        mounts.packMemoValid[which]     = true;
    }
    return mounts.packStatusMemo[which];
}

// The folder name campaign `c`'s files are under (its own, or its alias where that one was found).
const char* campaignDir(const Campaign& c)
{
    return c.dir[0] ? c.dir : c.folder;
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

void cacheReadRoots(const za::Vector<za::String>& all)
{
    za::Vector<za::String>& roots = mounts.readRoots;
    if (!mounts.rootsKnown)
    {
        mounts.rootsKnown = true;
        for (const za::String& r : all)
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
}

const za::Vector<za::String>& readRoots()
{
    if (!mounts.rootsKnown)
        cacheReadRoots(ownedRoots());
    return mounts.readRoots;
}

void discoverCampaigns()
{
    if (mounts.discoveredCampaigns)
    {
        return;
    }
    mounts.discoveredCampaigns = true;
    // Explicit bases win, last base highest. Never add store roots to com_basedirs:
    // configs, saves and community caches must remain under the writable VR root.
    const auto roots = ownedRoots();
    cacheReadRoots(roots);
    for (int i = 3; i < qvr::catalog::count; ++i)
    {
        Campaign& c     = campaignAt(i);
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

constexpr const char* dopaLanguageKeys[] = {
#include "vr_loc_dopa.inc"
};
constexpr const char* mg1LanguageKeys[] = {
#include "vr_loc_mg1.inc"
};
constexpr const char* mg3LanguageKeys[] = {
#include "vr_loc_mg3.inc"
};

} // namespace

namespace qvr::catalog
{
const char* missingDataRoot()
{
    return mounts.missingRoot.empty() ? nullptr : mounts.missingRoot.cStr();
}

bool developerNative()
{
    return mounts.developer;
}
void setDeveloperNative(bool value)
{
    mounts.developer = value;
}
// `syncHub`: the hub's choice (vr_activestartpaknameidx, archived) made the active campaign's too: when a campaign is
// chosen (the selector, a map or a changelevel that picks one), never when the game folders are only rebuilt (a map
// package mounted, a mission pack re-added): that would undo a choice made at the hub's buttons before its portal.
// Nor when Quake's campaign is made active only for one of Quake VR's own maps (the hub, the tutorial, the calibration
// room: 1.0.1, a player's "after restarting, the hub shows the first campaign"), nor by Setup's preparation: the hub
// shows the campaign last played as the one chosen, across restarts (3, 4 and 5 too: the hub's lecterns name them all).
void publishCampaign(bool syncHub)
{
    VR_FileCacheSearchChanged(); // (another campaign: other folders skipped, VR_SkipSearchPath; the misses known go)
    if (!Cvar_FindVar("vr_campaign"))
    {
        return;
    }
    Cvar_SetROM("vr_honey_context", "0");
    if (syncHub)
    {
        Cvar_SetValueQuick(&qvr::vr_activestartpaknameidx, VR_ActiveCampaign());
    }
    Cvar_SetROM("vr_campaign", va("%d", VR_ActiveCampaign()));
    Cvar_SetROM("vr_campaign_schema", va("%d", campaignAt(VR_ActiveCampaign()).schema));
    for (int i = 3; i < qvr::catalog::count; ++i)
    {
        Cvar_SetROM(va("vr_%s_status", campaignAt(i).folder), va("%d", campaignAt(i).status));
    }
}

void publishPackStatus()
{
    Cvar_SetROM("vr_hipnotic_status", va("%d", campaignAt(1).status));
    Cvar_SetROM("vr_rogue_status", va("%d", campaignAt(2).status));
    publishCampaign();
    Con_Printf("VR active campaign: %s (%d); schema %d; %s.\n",
               campaignAt(VR_ActiveCampaign()).folder,
               VR_ActiveCampaign(),
               campaignAt(VR_ActiveCampaign()).schema,
               campaignStatus(VR_ActiveCampaign()));
    reportPackStatus();
}

int missingLanguage(int index, const char** first)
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
    const auto& c = campaignAt(i);
    return c.status == 0   ? "missing"
           : c.status == 2 ? "incomplete/corrupt"
           : c.status == 3 ? va("another version: only %s is played", c.checks.release)
           : c.nativeReady
               ? (i >= 3 && Cvar_FindVar("language") && missingLanguage(i) ? "installed; language data incomplete" : "ready")
           : c.checks.experimental ? "ready (experimental)"
                                   : "installed; native support in progress";
}

void reportPackStatus()
{
    for (int i = 0; i < 2; ++i)
    {
        Con_Printf("VR: %s %s. %s\n",
                   missionPacks[i],
                   campaignAt(i + 1).status == 1   ? "available"
                   : campaignAt(i + 1).status == 2 ? "incomplete/corrupt"
                                                   : "missing",
                   campaignAt(i + 1).status == 1
                       ? "Campaign and pack resources enabled."
                       : "Optional for Quake; copy the owned pack data into its folder to enable it.");
    }
}

} // namespace qvr::catalog

using qvr::catalog::campaignStatus;
using qvr::catalog::publishCampaign;
using qvr::catalog::reportPackStatus;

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
    const auto& roots  = readRoots();
    char*       result = nullptr;
    za::SizeT   used   = 0;
    const auto  append = [&](FILE* file, long offset, long length, const char* source)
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


extern "C" const char* VR_OwnedReadRoot(int index)
{
    const auto& roots = readRoots();
    return index >= 0 && index < int(roots.size()) ? roots[index].cStr() : nullptr;
}

extern "C" const char* VR_GameDirectoryRoot(const char* dir, int index)
{
    const int i = VR_CampaignIndexOf(dir);
    if (i >= 3 && (mounts.nativeCampaignPaths || mounts.rebuildingCampaign) && mounts.discoveredCampaigns &&
        campaignAt(i).root[0])
    {
        return index == 0 ? campaignAt(i).root : nullptr;
    }
    if (!q_strcasecmp(dir, vrGameDir))
    {
        return index == 0 ? quakeRoot(dir) : nullptr;
    }
    return index >= 0 && index < com_numbasedirs ? com_basedirs[index] : nullptr;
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
    if (mounts.rebuildingCampaign)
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
        const int i = VR_CampaignIndexOf(p);
        if (i > 0)
        {
            selected = i;
        }
    }
    mounts.nativeCampaignPaths = vr;
    if (vr && selected >= 3 && campaignAt(selected).status != 1) // (the packs' status is read when quakevr is added)
    {
        // Its data missing or damaged: nothing of it would be mounted, and its start map (isolated per campaign in
        // VR_SkipSearchPath) found nowhere. Quake instead, said once.
        Con_Printf("VR: %s is %s; starting with Quake. Supply its complete owned data in <basedir>/%s.\n",
                   campaignAt(selected).folder,
                   campaignStatus(selected),
                   campaignAt(selected).folder);
        selected = 0;
    }
    if (vr)
    {
        qvr::catalog::select(selected);
        mounts.developer = selected >= 3 && !campaignAt(selected).nativeReady;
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

extern "C" void VR_BeforeAddGameDirectory(const char* dir)
{
    if (mounts.addingMissionPacks || q_strcasecmp(dir, vrGameDir))
    {
        return;
    }

    mounts.nativeCampaignPaths = true;
    discoverCampaigns();
    campaignAt(1).status      = inspectPackCached(0, "hipnotic", hipnoticResources, countof(hipnoticResources));
    campaignAt(2).status      = inspectPackCached(1, "rogue", rogueResources, countof(rogueResources));
    mounts.addingMissionPacks = true;
    for (int i = 0; i < 2; ++i)
    {
        const char* pack = missionPacks[i];
        if (campaignAt(i + 1).status == 1 && !gameDirAlreadyAdded(pack))
        {
            COM_AddGameDirectory(pack);
        }
    }
    // The campaigns whose content plays in every campaign (a row's skipOutside: Arcane Dimensions' models, sounds and
    // HUD icons, decision 16; Dwell's models and sounds, DWELL.md P2a) while their release is installed, under the
    // active campaign's folder, whose files win (VR_SkipSearchPath: the row's skipOutside).
    for (int i = 3; i < qvr::catalog::count; ++i)
    {
        if (i != VR_ActiveCampaign() && campaignAt(i).checks.skipOutside && campaignAt(i).status == 1 &&
            !gameDirAlreadyAdded(campaignDir(campaignAt(i))))
        {
            COM_AddGameDirectory(campaignDir(campaignAt(i)));
        }
    }
    if (VR_ActiveCampaign() >= 3 && campaignAt(VR_ActiveCampaign()).status == 1 &&
        !gameDirAlreadyAdded(campaignDir(campaignAt(VR_ActiveCampaign()))))
    {
        COM_AddGameDirectory(campaignDir(campaignAt(VR_ActiveCampaign())));
    }
    // The active map package's own folder (vr_mapinstall.cpp), last before quakevr: over the stock game and the
    // packs, under every file of Quake VR's own.
    qvr::mapinstall::mountActive();
    mounts.addingMissionPacks = false;
    publishCampaign();
}

// The game folders rebuilt as they are (quakevr, its packs, the campaign, the map package now active), the selected
// campaign kept: COM_ReloadVRGame alone would read the campaign from its "quakevr" argument (Quake's).
extern "C" void VR_ReloadVRGameKeepCampaign()
{
    mounts.rebuildingCampaign = true;
    COM_ReloadVRGame("quakevr");
    mounts.rebuildingCampaign = false;
}

extern "C" void VR_AfterAddGameDirectory(const char* dir)
{
    if (q_strcasecmp(dir, vrGameDir))
    {
        return;
    }

    if (Cvar_FindVar("vr_hipnotic_status"))
    {
        Cvar_SetROM("vr_hipnotic_status", va("%d", campaignAt(1).status));
        Cvar_SetROM("vr_rogue_status", va("%d", campaignAt(2).status));
        reportPackStatus();
    }
    standard_quake = true;
    hipnotic       = false;
    rogue          = false;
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
    const int       current      = VR_ActiveCampaign();
    const Campaign& mounted      = campaignAt(current);
    const bool      sharedOthers = current >= 3 &&
                                   !mounted.checks.release; // (the third-party
                                                            // ones, AD's, Dwell's, Quoth's: a start of their own only)
    const bool start = ZA_STRNCMP(filename, "maps/start.", 11) == 0 ||
                       (sharedOthers &&
                        (ZA_STRNCMP(filename, "maps/end.", 9) == 0 || ZA_STRNCMP(filename, "maps/hub.", 9) == 0 ||
                         ZA_STRNCMP(filename, "maps/dm1.", 9) == 0));
    char       name[MAX_OSPATH];
    VR_GameFolderName(path, name, sizeof(name));
    const int i = VR_CampaignIndexOf(name);
    if (i < 0)
    {
        return 0;
    }
    if (!ZA_STRCMP(filename, "progs.dat") && i >= 3)
    {
        return 1;
    }
    const auto& checks = campaignAt(i).checks;
    if (checks.skipInFolder && checks.skipInFolder(filename))
    {
        return 1;
    } // (AD's, Dwell's: only their own files)
    if (checks.skipOutside && i != current)
    {
        return checks.skipOutside(filename) ? 1 : 0;
    } // (AD's, Dwell's: and in another campaign, only their models, sounds, icons)
    if (i >= 3)
    {
        return i != current;
    }
    if (start)
    {
        return i != current;
    }
    // Isolate campaign maps and sidecars, while retaining optional pack brush models
    // (e.g. maps/b_explob.bsp) used by VR's global resource precaches.
    if (current >= 3 && !ZA_STRNCMP(filename, "maps/", 5) && i != current)
    {
        char map[MAX_QPATH];
        COM_StripExtension(filename, map, sizeof(map));
        if (!ZA_STRCMP(map, "maps/start") ||
            (sharedOthers && (!ZA_STRCMP(map, "maps/hub") || !ZA_STRCMP(map, "maps/end") || !ZA_STRCMP(map, "maps/dm1"))))
        {
            return 1;
        }
        const Campaign& c = mounted;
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

extern "C" int VR_IsNewCampaignDirectory(const char* dir)
{
    return VR_CampaignIndexOf(dir) >= 3;
}
extern "C" int VR_IsCampaignDirectory(const char* dir)
{
    return VR_CampaignIndexOf(dir) >= 0;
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
    const int i = VR_CampaignIndexOf(dir);
    // Native explicit -game/game pack tokens are represented by context only. The
    // VR hook mounts the selected pack after optional packs, before VR overrides.
    return !mounts.nativeCampaignPaths || i < 3 ||
           (mounts.addingMissionPacks && i == VR_ActiveCampaign() && campaignAt(i).status == 1) ||
           (mounts.addingMissionPacks && i >= 0 && campaignAt(i).checks.skipOutside &&
            campaignAt(i).status == 1); // (AD's, Dwell's: in every campaign)
}

extern "C" int VR_CampaignDataAvailable(const char* dir)
{
    const int i = VR_CampaignIndexOf(dir);
    return i >= 3 && campaignAt(i).status == 1;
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
    OwnedIndex campaign[qvr::catalog::count];
    auto       members()
    {
        return qvr::mem::list(campaign);
    }
};
struct ReadCache
{
    qvr::mem::Cache<OwnedIndexes> indexes{"owned pack files", qvr::mem::GameDirChange};
};
qvr::mem::Process<ReadCache> ownedFiles;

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
    const int c = VR_CampaignIndexOf(folder);
    if (c < 3 || !mounts.discoveredCampaigns || campaignAt(c).status != 1 || !campaignAt(c).root[0])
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
    q_snprintf(path, sizeof(path), "%s/%s/%s", campaignAt(c).root, campaignDir(campaignAt(c)), file);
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
        OwnedIndex& index = ownedFiles.indexes.campaign[c];
        q_snprintf(path, sizeof(path), "%s/%s", campaignAt(c).root, campaignDir(campaignAt(c)));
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
        q_snprintf(path, sizeof(path), "%s/%s/pak%d.pak", campaignAt(c).root, campaignDir(campaignAt(c)), pak);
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
        q_snprintf(path, sizeof(path), "%s/%s/pak%d.pak", campaignAt(c).root, campaignDir(campaignAt(c)), pak);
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

// COM_InitFilesystem, before the base search path is fixed: the reliefs folder Setup made on this machine (Dwell's and
// Quoth's companions, files::reliefsDir), when there is one, at the bottom of the search path (below id1, kept across
// game folder changes): only its textures/pbr names are ever asked for there, and quakevr's bundle stays above it.
extern "C" void VR_AddReliefsPath()
{
    const za::String dir = qvr::files::reliefsDir();
    if (Sys_FileType(dir.cStr()) != FS_ENT_DIRECTORY)
        return;
    searchpath_t* search = static_cast<searchpath_t*>(Z_Malloc(sizeof(searchpath_t)));
    search->path_id      = 1u;
    q_strlcpy(search->filename, dir.cStr(), sizeof(search->filename));
    searchpath_t** tail = &com_searchpaths;
    while (*tail)
        tail = &(*tail)->next;
    *tail = search;
    VR_FileCacheSearchChanged();
    Con_Printf("Reliefs: %s\n", dir.cStr());
}

// COM_AddVRGameArg runs before any local view is initialized.
extern "C" void VR_NoteGameDataMissing(const char* exedir)
{
    mounts.missingRoot = za::String{exedir && *exedir ? exedir : "."};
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
