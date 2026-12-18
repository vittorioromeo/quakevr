#include "vr_api_content.h"
#include "vr_mapindex.hpp"
// Installed package metadata and filesystem selection. No network or UI dependencies.
#include "vr_mapinstall.hpp"
#include "vr_package_registry.hpp"
#include "vr_process.hpp"
#include "vr_files.hpp"
#include "vr_diskcache.hpp"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "vr_local_events.hpp"
#include "common.h"
#include "console.h"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/ToString.hpp"
#include <ctype.h>
#include <stdlib.h>

namespace qvr::mapinstall
{
za::String packageFolder(const za::String& sha)
{
    return addonDir(sha);
}

namespace
{
constexpr char registryMagic[]       = "#quakevr-maps-installed-2"; // paths in the package's own folder
constexpr char registryMagicMerged[] = "#quakevr-maps-installed-1"; // paths in the game dir (moved at load, once)
constexpr char fieldSep              = '\t';
// What is installed, as maps_installed.txt holds it. Main thread only.
struct Registry
{
    za::Vector<InstalledFile> files;
    za::Vector<Installed>     entries;
    auto                      members()
    {
        return mem::list(files, entries);
    }
};
struct Packages
{
    mem::Cache<Registry> registry{"map install registry", mem::Never};
    bool                 registryLoaded = false;
    // The mapindex::generation() the packages' titles were read from: the registry is read at start-up, before any
    // index has arrived, and its titles (the sha's start until then) are read again when one does (poll()).
    za::U32 titlesGeneration = 0;

    // The paths, set at start() (com_basedirs' last: the user's game dir, as vr_mapindex.cpp's cache path).
    za::String gameDirName; // com_gamedir when first asked: where the old layout (registryMagicMerged) put the files
    za::String registryPath;
    // The same as a reference (addonsRoot), built on first use once the base dirs are known: file scope, not hidden in
    // the function (docs/vr-port/CODE_STYLE.md, 'Scratch buffers and caches').
    za::String addonsRootName;

    // The package Play just asked for (its `map` command keeps it whatever the stock game has of the same name).
    za::String playPending;
    bool       baseOnly = false; // VR_SkipSearchPath: the packages' folders skipped (the stock game asked alone)
};
mem::Process<Packages> packages;
} // namespace

// The map packages' own folders: <user base dir>/qvr_addons/<the sha256's first 16>/, each laid out as a game dir
// (maps/, gfx/, sound/, ...). Never on the search path but the active one's (mountActive): one package's files never
// meet another's, nor the stock game's when it is played, and Quake VR's own always come first.
[[nodiscard]] const za::String& addonsRoot()
{
    if (packages.addonsRootName.empty() && com_numbasedirs > 0)
    {
        packages.addonsRootName = za::String{com_basedirs[com_numbasedirs - 1]} + "/qvr_addons";
    }
    return packages.addonsRootName;
}

[[nodiscard]] za::String addonDir(const za::String& sha)
{
    return addonsRoot() + "/" + za::String{za::StringView{sha}.substrByPosLen(0, za::min(sha.size(), za::SizeT{16}))};
}

// A path segment every file system writes as named: no separator, drive colon or character Windows refuses
// (<>:"|?*, a control character), no trailing dot or space (Windows drops them: "maps/.. /x" made a folder ".. " that
// Explorer cannot remove, "x. " was written as "x" and recorded as "x. "), and no device name (CON, NUL, AUX.txt, COM1:
// a file Windows does not write, or one that cannot be removed again).
[[nodiscard]] bool portableSegment(const za::String& part)
{
    for (const char c : part)
    {
        if (static_cast<unsigned char>(c) < ' ' || ZA_STRCHR("<>:\"|?*\\", c))
        {
            return false;
        }
    }
    const char last = part.back();
    if (last == '.' || last == ' ')
    {
        return false;
    }
    const za::SizeT              dot  = part.findFirstOf('.');
    const za::String             stem = dot == za::StringView::nPos ? part : za::String{part.substrByPosLen(0, dot)};
    static constexpr const char* devices[] = {"con", "prn", "aux", "nul", "conin$", "conout$"};
    for (const char* d : devices)
    {
        if (!q_strcasecmp(stem.cStr(), d))
        {
            return false;
        }
    }
    const bool numbered = stem.size() == 4 &&
                          (!q_strncasecmp(stem.cStr(), "com", 3) || !q_strncasecmp(stem.cStr(), "lpt", 3)) &&
                          stem[3] >= '0' && stem[3] <= '9';
    return !numbered;
}

// A zip entry's name as a path inside the game dir (false: it does not belong here). `..`, an absolute path, a drive
// letter, a Windows separator and an empty segment are all refused, so that nothing written here can leave the game dir.
bool safePath(const char* name, za::String& out)
{
    out.clear();
    if (!name || !*name || name[0] == '/' || name[0] == '\\')
    {
        return false;
    }
    const za::SizeT n = static_cast<za::SizeT>(ZA_STRLEN(name));
    if (n > 512)
    {
        return false;
    }
    za::Vector<za::String> segments;
    za::SizeT              i = 0;
    while (i < n)
    {
        za::SizeT j = i;
        while (j < n && name[j] != '/')
        {
            j++;
        }
        const za::String part{name + i, j - i};
        if (part.empty() || part == "." || part == ".." || !portableSegment(part))
        {
            return false;
        }
        segments.pushBack(part);
        i = j + 1;
    }
    if (segments.empty())
    {
        return false;
    }
    for (za::SizeT s = 0; s < segments.size(); s++)
    {
        if (s)
        {
            out += "/";
        }
        out += segments[s];
    }
    return true;
}

// A folder a game dir holds its assets in: a zip's path starting with one is laid out from a game dir already.
[[nodiscard]] bool assetFolder(const za::String& first)
{
    static constexpr const char* names[] =
        {"maps",
         "gfx",
         "sound",
         "progs",
         "textures",
         "music",
         "env",
         "lits",
         "locs",
         "particles",
         "scripts",
         "shaders",
         "sprites",
         "skins",
         "models"};
    for (const char* n : names)
    {
        if (!q_strcasecmp(first.cStr(), n))
        {
            return true;
        }
    }
    return false;
}

namespace
{
bool writeRegistry();
void rebuildPackages();
void migrateMerged();

void loadRegistry()
{
    packages.registryLoaded = true;
    packages.registry.files.clear();
    packages.registry.entries.clear();
    za::String text;
    if (!files::readText(packages.registryPath.cStr(), text))
    {
        return;
    }
    int  line   = 0;
    bool merged = false; // the old layout: every package's files in the game dir itself
    bool known  = false;
    files::forLines(text,
                    [&](za::StringView l)
    {
        if (line++ == 0)
        {
            merged = l == za::StringView{registryMagicMerged};
            known  = merged || l == za::StringView{registryMagic};
            return;
        }
        if (!known || l.empty())
        {
            return;
        }
        // sha \t bytes \t path (the path last: it may hold anything but a tab)
        const za::SizeT a = l.findFirstOf(fieldSep);
        if (a == za::StringView::nPos)
        {
            return;
        }
        const za::SizeT b = l.findFirstOf(fieldSep, a + 1);
        if (b == za::StringView::nPos)
        {
            // Optional "#<sha> TAB mod" record. Older readers ignore lines with only one tab.
            if (a == 65 && l[0] == '#' && l.size() > a + 1 && l.size() <= a + 1 + 64 &&
                mapindex::validSha(l.substrByPosLen(1, 64)))
            {
                auto& metadata = packages.registry.entries;
                metadata.emplaceBack();
                metadata.back().sha = za::String{l.substrByPosLen(1, 64)};
                metadata.back().mod = za::String{l.substrByPosLen(a + 1, l.size() - a - 1)};
            }
            return;
        }
        InstalledFile f;
        f.sha   = za::String{l.substrByPosLen(0, a)};
        f.bytes = static_cast<za::U64>(strtoull(za::String{l.substrByPosLen(a + 1, b - a - 1)}.cStr(), nullptr, 10));
        f.path  = za::String{l.substrByPosLen(b + 1, l.size() - b - 1)};
        // (a line edited by hand, or damaged, is dropped: the sha names a folder uninstall removes, the path a file)
        za::String checked;
        if (mapindex::validSha(f.sha) && safePath(f.path.cStr(), checked) && checked == f.path)
        {
            packages.registry.files.pushBack(ZA_MOVE(f));
        }
    });
    if (merged)
    {
        migrateMerged();
    }
    rebuildPackages();
}

// The old layout (every package's files written into the game dir itself, where they could meet each other's and
// override the stock game's for every map) moved to the packages' own folders, once: each file the list names is
// moved to the same path in its package's folder; one no longer there is dropped from the list.
void migrateMerged()
{
    int                       moved = 0, missing = 0;
    za::Vector<InstalledFile> kept;
    for (InstalledFile& f : packages.registry.files)
    {
        const za::String from = packages.gameDirName + "/" + f.path;
        const za::String to   = addonDir(f.sha) + "/" + f.path;
        if (!files::isFile(from.cStr()))
        {
            missing++;
            continue;
        }
        files::createDirectories(za::String{files::parentPath(to)}.cStr());
        if (files::rename(from.cStr(), to.cStr()))
        {
            moved++;
            kept.pushBack(ZA_MOVE(f));
        }
        else
        {
            Con_Printf("maps: could not move %s to %s\n", from.cStr(), to.cStr());
        }
    }
    packages.registry.files = ZA_MOVE(kept);
    writeRegistry();
    VR_FileCacheForget();
    Con_Printf("maps: the installed maps moved to their own folders in %s (%d file(s); %d were gone already)\n",
               addonsRoot().cStr(),
               moved,
               missing);
}

void rebuildPackages()
{
    packages.titlesGeneration = mapindex::generation();
    // Only installed files can create entries. Match saved metadata by full identity, never map name.
    const auto previous = ZA_MOVE(packages.registry.entries);
    packages.registry.entries.clear();
    for (const InstalledFile& f : packages.registry.files)
    {
        Installed* p = nullptr;
        for (Installed& c : packages.registry.entries)
        {
            if (c.sha == f.sha)
            {
                p = &c;
                break;
            }
        }
        if (!p)
        {
            packages.registry.entries.emplaceBack();
            p      = &packages.registry.entries.back();
            p->sha = f.sha;
            if (const mapindex::Entry* e = mapindex::find(f.sha))
            {
                p->title = za::String{mapindex::index().field(e->title)};
                p->mod   = madeFor(*e);
            }
            else
            {
                for (const Installed& old : previous)
                {
                    if (old.sha == f.sha)
                    {
                        p->mod = old.mod;
                        break;
                    }
                }
                p->title = za::String{za::StringView{f.sha}.substrByPosLen(0, 12)}; // (a package the index no longer has)
            }
        }
        p->bytes += f.bytes;
        p->files++;
    }
}

bool writeRegistry()
{
    za::String out;
    out += registryMagic;
    out += "\n";
    for (const InstalledFile& f : packages.registry.files)
    {
        out += f.sha;
        out += fieldSep;
        out += za::toString(static_cast<unsigned long long>(f.bytes));
        out += fieldSep;
        out += f.path;
        out += "\n";
    }
    for (const Installed& p : packages.registry.entries)
    {
        if (p.mod.empty() || p.mod.size() > 64)
        {
            continue;
        }
        bool printable = true;
        for (const char c : p.mod)
        {
            printable = printable && static_cast<unsigned char>(c) >= 32;
        }
        if (printable)
        {
            out += "#";
            out += p.sha;
            out += fieldSep;
            out += p.mod;
            out += "\n";
        }
    }
    // (atomic: a session killed mid-write left it empty, and the next read lost every installed package for good)
    const diskcache::Part part{out.data(), out.size()};
    return diskcache::writeAtomic(packages.registryPath, &part, 1);
}

} // namespace

void ensureRegistry()
{
    if (packages.gameDirName.size() || com_numbasedirs <= 0)
    {
        return; // (already set, or the game dirs are not known yet)
    }
    // The cache and the installed list stay with the map index's cache, in the user's base dir (as qvr_addons/ does),
    // which does not change when the game dir does. The game dir is only where the old layout's files are moved from.
    packages.gameDirName  = com_gamedir;
    packages.registryPath = files::baseCacheDir() + "/maps_installed.txt";
    loadRegistry();
}

bool installed(const za::String& sha)
{
    ensureRegistry();
    for (const InstalledFile& f : packages.registry.files)
    {
        if (f.sha == sha)
        {
            return true;
        }
    }
    return false;
}

const za::Vector<Installed>& installedList()
{
    ensureRegistry();
    return packages.registry.entries;
}

za::String madeFor(const mapindex::Entry& e)
{
    // install.extract's game folder ("{base}/ad/"), else a mod's tag (a package laid out from the base dir).
    const char* extract = mapindex::index().field(e.extract);
    if (!q_strncasecmp(extract, "{base}", 6))
    {
        extract += 6;
    }
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): it starts with "{base}" (6 chars)
    while (*extract == '/' || *extract == '\\')
    {
        extract++;
    }
    za::String folder;
    while (*extract && *extract != '/' && *extract != '\\')
    {
        folder += static_cast<char>(tolower(static_cast<unsigned char>(*extract++)));
    }
    if (!*extract)
    {
        folder = za::String{}; // ("{base}/maps": no game folder named)
    }
    bool adTag = false, quothTag = false;
    mapindex::forParts(mapindex::index().field(e.themes),
                       [&](const za::String& tag)
    {
        adTag    = adTag || tag == "arcane_dimensions";
        quothTag = quothTag || tag == "quoth";
    });
    // The stock game's and the mission packs' (Quake VR runs those), and no folder at all, need nothing else.
    if (folder.empty() || assetFolder(folder) || folder == "id1" || folder == "hipnotic" || folder == "rogue" ||
        folder == "quakevr")
    {
        folder = adTag ? za::String{"ad"} : quothTag ? za::String{"quoth"} : za::String{};
    }
    if (folder == "ad")
    {
        return za::String{"Arcane Dimensions"};
    }
    if (folder == "quoth")
    {
        return za::String{"Quoth"};
    }
    if (folder == "copper")
    {
        return za::String{"Copper"};
    }
    if (folder == "dwell")
    {
        return za::String{"Dwell"}; // (Copper's code with Dwell's own: vr_rules.cpp plays both by Copper's rules)
    }
    return folder;
}

void mountActive()
{
    if (active().empty())
    {
        return;
    }
    const za::String dir = addonDir(active());
    if (!files::isDirectory(dir.cStr()))
    {
        Con_Printf("maps: %s is missing: no map package mounted\n", dir.cStr());
        setActive({});
        return;
    }
    COM_AddAddonPath(dir.cStr());
}

bool skipSearchPath(const char* path)
{
    const za::String& root = addonsRoot();
    return packages.baseOnly && root.size() && !q_strncasecmp(path, root.cStr(), root.size());
}


// A package's folder has this map (its BSP under the lower-case name it was installed with).
[[nodiscard]] bool packageHas(const za::String& sha, const char* map)
{
    za::String lower{map};
    for (za::SizeT i = 0; i < lower.size(); i++)
    {
        lower[i] = static_cast<char>(tolower(static_cast<unsigned char>(lower[i])));
    }
    return files::isFile((addonDir(sha) + "/maps/" + lower + ".bsp").cStr());
}

// Which package a map is played from: none when the stock game (Quake VR, id1, the packs) has it; else the active
// package if it has it, else the installed one that has it (the last installed first).
za::String packageFor(const char* map)
{
    ensureRegistry();
    packages.baseOnly = true;
    const bool stock  = COM_FileExists(va("maps/%s.bsp", map), nullptr);
    packages.baseOnly = false;
    VR_FileCacheSearchChanged(); // (a miss of the stock game alone is no miss of all the folders)
    if (stock)
    {
        return za::String{};
    }
    if (active().size() && packageHas(active(), map))
    {
        return active();
    }
    const za::Vector<Installed>& list = installedList();
    for (za::SizeT i = list.size(); i-- > 0;)
    {
        if (packageHas(list[i].sha, map))
        {
            return list[i].sha;
        }
    }
    return za::String{};
}


void refreshTitles()
{
    if (packages.registryLoaded && packages.titlesGeneration != mapindex::generation())
    {
        rebuildPackages(); // (the index arrived, or changed: the installed packages' titles from it)
    }
}

za::String activeMapMod(const char* map)
{
    if (active().empty() || packageFor(map) != active())
    {
        return {};
    }
    refreshTitles();
    for (const Installed& p : installedList())
    {
        if (p.sha == active())
        {
            return p.mod;
        }
    }
    return {};
}

const za::Vector<InstalledFile>& installedFiles()
{
    ensureRegistry();
    return packages.registry.files;
}

void recordFiles(const za::Vector<InstalledFile>& added)
{
    for (const InstalledFile& f : added)
    {
        bool listed = false; // (a package installed again: its files listed once)
        for (InstalledFile& r : packages.registry.files)
        {
            if (r.sha == f.sha && r.path == f.path)
            {
                r.bytes = f.bytes;
                listed  = true;
                break;
            }
        }
        if (!listed)
        {
            packages.registry.files.pushBack(f);
        }
    }
    rebuildPackages();
    if (!writeRegistry())
    {
        Con_DPrintf("map install: could not write %s\n", packages.registryPath.cStr());
    }
}

int removePackage(const za::String& sha)
{
    int                       removed = 0;
    za::Vector<InstalledFile> keep;
    for (const InstalledFile& f : packages.registry.files)
    {
        if (f.sha == sha)
        {
            removed++;
        }
        else
        {
            keep.pushBack(f);
        }
    }
    files::removeAll(addonDir(sha).cStr()); // (the package's own folder: nothing in it is another's)
    packages.registry.files = ZA_MOVE(keep);
    rebuildPackages();
    writeRegistry();
    return removed;
}

// ---------------------------------------------------------------- the active package


bool activate(const za::String& sha)
{
    if (sha == active())
    {
        return true;
    }
    if (!VR_QuakeVRMounted())
    {
        Con_Printf("maps: the map packages are played in Quake VR's own game (quakevr) only.\n");
        return false;
    }
    if (sha.size() && !files::isDirectory(addonDir(sha).cStr()))
    {
        Con_Printf("maps: %s is missing; install the package again.\n", addonDir(sha).cStr());
        return false;
    }
    setActive(sha);
    // The game folders rebuilt with it (mountActive, from vr_gamedir.cpp's hook), and every cache of models, sounds,
    // textures and file listings emptied: one package's files never outlive it into another's maps or the stock game.
    VR_ReloadVRGameKeepCampaign();
    VR_FileCacheForget();
    if (sha.size())
    {
        const mapindex::Entry* e = mapindex::find(sha);
        Con_Printf("maps: playing from %s's folder (%s)\n",
                   e ? mapindex::index().field(e->title) : sha.cStr(),
                   addonDir(sha).cStr());
    }
    else
    {
        Con_Printf("maps: no map package mounted (the stock game's folders)\n");
    }
    return true;
}

void keepForNextMap(const za::String& sha)
{
    packages.playPending = sha;
}

static bool playPendingFor(const char* map)
{
    // Play's `map`: the package it mounted is kept for it (the next `map` is decided by the stock game again).
    const bool keep      = packages.playPending.size() && packages.playPending == active() && packageHas(active(), map);
    packages.playPending = za::String{};
    return keep;
}

} // namespace qvr::mapinstall

// `map X` (the console, the menus, Play): the map's package mounted, or none when the stock game has the map (New
// Game's `map start` is Quake's own, whatever package was played last). Play's own `map` keeps its package.
extern "C" int VR_AddonForMapCommand(const char* map)
{
    if (!map || !*map || !VR_QuakeVRMounted())
    {
        return 1;
    }
    if (qvr::mapinstall::playPendingFor(map))
    {
        return 1;
    }
    return qvr::mapinstall::activate(qvr::mapinstall::packageFor(map)) ? 1 : 0;
}

// `load`: the package the save was made in (its `// qvr_package` line, else the <save>.addon beside an older save:
// VR_SavePackage), mounted before the load; none when it was made in none. VR_SavePackageReady refused the load
// already when that package is not installed. A save that doesn't say (before both): the package its map is in.
extern "C" void VR_AddonForSave(const char* text, const char* savepath, const char* map)
{
    if (!VR_QuakeVRMounted())
    {
        return;
    }
    char sha[72];
    if (VR_SavePackage(text, savepath, sha, sizeof(sha)))
    {
        qvr::mapinstall::activate(za::String{sha});
        return;
    }
    qvr::mapinstall::activate(qvr::mapinstall::packageFor(map));
}

// `save`: the package mounted now, noted beside the save (removed when there is none).
extern "C" void VR_AddonOnSave(const char* savepath)
{
    const za::String  note = za::String{savepath} + ".addon";
    const za::String& sha  = qvr::mapinstall::active();
    if (sha.size())
    {
        (void)qvr::files::writeText(note.cStr(), za::StringView{sha});
    }
    else if (qvr::files::exists(note.cStr()))
    {
        qvr::files::remove(note.cStr());
    }
}

// Keep map and package context for crash reports on every host, even without graphics.
extern "C" void VR_NoteMapSpawn(const char* map)
{
    const za::String& sha = qvr::mapinstall::active();
    char              line[512];
    if (sha.size())
    {
        const auto* entry = qvr::mapindex::find(sha);
        const char* title = entry ? qvr::mapindex::index().field(entry->title) : "?";
        q_snprintf(line, sizeof(line), "map %s, map package %s (%.16s)", map ? map : "?", title, sha.cStr());
    }
    else
        q_snprintf(line, sizeof(line), "map %s, no map package", map ? map : "?");
    VR_SetCrashContext(line);
    qvr::localEvents::mapSpawned(map);
}
