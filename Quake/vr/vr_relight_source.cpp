// Source identity and selection are shared by map loading and the relighting UI.
#include "vr_model_file.h"
#include "vr_relight_source.hpp"
#include "q_types.h"
#include "common.h"
#include "console.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_relight.hpp"
#include "vr_api_content.h"
#include "vr_api_runtime.h"
#include "vr_alloccount.h"
#include "vr_files.hpp"
#include "vr_asset_cache.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::relight
{
namespace detail
{
// A map file's identity: its size and its bytes' wyhash ("<size> <hash>"). A relit copy's .relight says the one it was
// made from ("source <game>/maps/<map>.bsp <size> <hash>"): the copy is used only while the game finds that same file
// (customCurrent), and a batch skips it only then (relitAlready).
[[nodiscard]] za::String sourceId(const unsigned char* data, za::SizeT size)
{
    namespace wy = ankerl::unordered_dense::detail::wyhash;
    return za::String{va("%llu %016llx",
                         static_cast<unsigned long long>(size),
                         static_cast<unsigned long long>(size ? wy::hash(data, size) : 0))};
}

// Whether a .relight's source line names the file `id` (sourceId): an old .relight (none) never does.
[[nodiscard]] bool noteHasSource(za::StringView note, const za::String& id)
{
    if (id.empty())
    {
        return false;
    }
    bool same = false;
    files::forLines(note,
                    [&](za::StringView line)
    {
        while (!line.empty() && (line[line.size() - 1] == '\r' || line[line.size() - 1] == ' '))
        {
            line = line.substrByPosLen(0, line.size() - 1);
        }
        const za::SizeT n = id.size();
        same = same || (line.size() > 7 + n && !ZA_STRNCMP(line.data(), "source ", 7) && line[line.size() - n - 1] == ' ' &&
                        line.substrByPosLen(line.size() - n, n) == za::StringView{id});
    });
    return same;
}

} // namespace detail
using detail::noteHasSource;
using detail::sourceId;
namespace
{
// customCurrent's answers, by the copy's stem: kept while the original, the copy and its .relight are as they were.
struct CustomCheck
{
    za::String stamp; // the original's place, size and write time; the copy's and its .relight's write times
    bool       current{false};
    auto       members()
    {
        return mem::list(stamp);
    }
};
struct Checks
{
    ankerl::unordered_dense::map<za::String, CustomCheck> byStem;
    auto                                                  members()
    {
        return mem::list(byStem);
    }
};
mem::AssetCache<Checks> customChecks{"relit map source checks"};

// A stale copy's files moved into relit_custom/_stale/<game>/maps/ (an older stale copy there replaced): kept, not
// loaded (VR_ModelFile looks in relit_custom/<game>/ only).
void moveAside(const za::String& dir, const char* game, const char* map)
{
    const za::String from = files::join(dir, za::StringView{va("relit_custom/%s/maps/%s", game, map)});
    const za::String to   = files::join(dir, za::StringView{va("relit_custom/_stale/%s/maps/%s", game, map)});
    files::createDirectories(za::String{files::parentPath(za::StringView{to})}.cStr());
    for (const char* ext : {".bsp", ".lit", ".lux", ".relight"})
    {
        const za::String f = from + ext;
        if (files::isFile(f.cStr()) && !files::rename(f.cStr(), (to + ext).cStr()))
        {
            Con_Printf("Relight: can't move %s aside\n", f.cStr());
        }
    }
    VR_FileCacheForget();
}
} // namespace

// VR_ModelFile (vr_relight_source.cpp): whether the in-game relit copy relit_custom/<game>/<name> ("maps/e1m1.bsp") was
// made from the map the game finds now as `name` (its .relight's source line: the original's size and hash). A copy of
// another version of the map (a map rebuilt, a package or an expansion updated), or one whose .relight predates the
// source line or is missing, is moved aside into relit_custom/_stale/<game>/maps/ with a console line, and false:
// the original is loaded. The answer is kept while neither file changes (a map's load asks several times).
static bool customCurrent(const char* game, const char* name)
{
    // The original: what the game loads without the copy.
    if (!COM_FileExists(name, nullptr) || !com_filesource[0])
    {
        return true; // (nothing to compare with)
    }
    // (com_filesize is a .pak's file's size; a loose file's is not looked up by COM_FileExists)
    const qfileofs_t inPak = com_filesize;
    const za::String origin{com_filesource};
    const bool       loose      = !files::isFile(origin.cStr()); // (a game folder; else a .pak)
    const za::String originFile = loose ? files::join(origin, za::StringView{name}) : origin;
    const za::I64 size = loose ? static_cast<za::I64>(files::fileSize(originFile.cStr())) : static_cast<za::I64>(inPak);
    const za::I64 originTime = files::lastWriteTime(originFile.cStr());
    // The copy: relit_custom/ in a game folder (never in a .pak: written by the game).
    const char* relit = va("relit_custom/%s/%s", game, name);
    if (!COM_FileExists(relit, nullptr) || !com_filesource[0] || files::isFile(com_filesource))
    {
        return true;
    }
    const za::String dir{com_filesource};
    char             map[MAX_QPATH];
    COM_StripExtension(name + 5, map, sizeof(map)); // ("maps/")
    const za::String stem = files::join(dir, za::StringView{va("relit_custom/%s/maps/%s", game, map)});
    const za::String note = stem + ".relight";
    const za::String stamp{
        va("%s|%lld|%lld|%lld|%lld",
           origin.cStr(),
           static_cast<long long>(size),
           static_cast<long long>(originTime),
           static_cast<long long>(files::lastWriteTime((stem + ".bsp").cStr())),
           static_cast<long long>(files::lastWriteTime(note.cStr())))};
    const auto known = customChecks.byStem.find(stem);
    if (known != customChecks.byStem.end() && known->second.stamp == stamp)
    {
        return known->second.current;
    }
    za::String text;
    bool       current = false;
    // (an old .relight, with no source line: no read)
    if (files::readText(note.cStr(), text) && za::StringView{text}.find(za::StringView{"\nsource "}) != za::StringView::nPos)
    {
        if (byte* bytes = COM_LoadMallocFile(name, nullptr))
        {
            current = noteHasSource(za::StringView{text},
                                    sourceId(bytes, static_cast<za::SizeT>(za::max<qfileofs_t>(com_filesize, 0))));
            VR_HeapFree(bytes);
        }
    }
    customChecks.byStem[stem] = CustomCheck{stamp, current};
    if (!current)
    {
        moveAside(dir, game, map);
        Con_Printf(
            "Relight: the relit copy of %s is out of date (made from another version of the map, or before "
            "relit copies recorded it): using the original; relight it again in Graphics > Relighting (the old "
            "copy is in relit_custom/_stale/)\n",
            map);
    }
    return current;
}

} // namespace qvr::relight

// Relit maps (Misc/quakevr/relight_maps.py, vr_relit_maps): relit/<game>/maps/<map>.bsp, found
// in any game folder (the script writes into quakevr), replaces maps/<map>.bsp when that comes
// from <game>; its .lit sits next to it. A map relit in the game (vr_relight.cpp, vr_relight_use) is in
// relit_custom/<game>/maps/ instead, and wins. Per game, since id1, hipnotic and rogue all have a
// start.bsp and an end.bsp; a mod's own version of a map is left alone.
extern "C" const char* VR_ModelFile(const char* name, char relit[MAX_QPATH * 2])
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
    // Relit in the game (vr_relight.cpp: relit_custom/<game>/maps/), over relight_maps.py's.
    q_snprintf(relit, MAX_QPATH * 2, "relit_custom/%s/%s", game, name);
    // (only while it was made from the map the game finds now: a stale one is moved aside, vr_relight.cpp)
    if (qvr::vr_relight_use.value && COM_FileExists(relit, nullptr) && qvr::relight::customCurrent(game, name))
    {
        return relit;
    }
    q_snprintf(relit, MAX_QPATH * 2, "relit/%s/%s", game, name);
    return COM_FileExists(relit, nullptr) ? relit : name;
}
