// vr_diskcache.cpp -- the derived-data cache (vr_diskcache.hpp, docs/vr-port/CACHES.md). Until 2026-10-16 each
// product kept its own folders under each game folder (`<gamedir>/cache/<kind>`) with its own pruning and writes; one
// root now, one way to make a folder, prune it, write a file and count.

#include "vr_diskcache.hpp"
#include "cvar_type.h"
#include <stdio.h>
#include "q_stdinc.h"
#include "sys.h"
#include "cvar.h"
#include "console.h"
#include "host.h"
#include "common.h"
#include "vr_api_fs.h"
#include "vr_gamepaths.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "cvars/vr_cvars_hull.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "vr_files.hpp"
#include "vr_jobs.hpp"
#include "vr_tracy.h"
#include "vr_warmup.hpp"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Concurrency/AtomicMutex.hpp"
#include "Zancle/Concurrency/LockGuard.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_runtime.h"
#include "vr_api_content.h"

#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"

namespace
{

using qvr::diskcache::Product;

constexpr unsigned version = 1; // the framed files' layout (read / write)

struct ProductInfo
{
    const char*        kind;
    const char*        what;
    unsigned long long budget; // bytes kept in its build's folder (0: no limit)
    cvar_t*            mode;   // (nullptr: always on, no setting)
};

const ProductInfo products[] = {
    {"normalmaps", "skins' normal maps", 0, &qvr::vr_normalmap_cache},
    {"gunpieces", "guns' convex pieces", 0, &qvr::vr_gun_pieces_cache},
    {"hulls", "compiled hull trees", 1024ull << 20, &qvr::vr_hull_cache},
    {"ao", "models' occlusion bakes", 64ull << 20, &qvr::vr_ao_cache},
    {"dequant", "dequantised poses", 256ull << 20, &qvr::vr_mdl_dequant_cache},
    {"rigs", "ragdoll rigs", 0, &qvr::vr_ragdoll_rig_cache},
    {"reliefmaps", "weapons' relief maps", 0, &qvr::vr_normalmap_cache},
    {"lightgrid", "big maps' model light grids", 256ull << 20, nullptr},
    {"navmesh", "monsters' navmeshes", 256ull << 20, &qvr::vr_nav_cache},
    {"skinedges", "skins' edge texels (packed)", 64ull << 20, &qvr::vr_model_cache},
};
static_assert(sizeof(products) / sizeof(products[0]) == static_cast<za::SizeT>(Product::Count));

const ProductInfo& infoOf(Product p)
{
    return products[static_cast<int>(p)];
}

struct Counts
{
    za::Atomic<long long> hits{0}, misses{0}, written{0}, rejected{0}, same{0}, differed{0}, missesInPlay{0};
    za::Atomic<long long> shippedHits{0}; // (of hits: read from the shipped cache)
    za::Atomic<long long> shippedMissed{0},
        shippedTold{0}; // misses the shipped cache had no file for; said at a load's end
    za::Atomic<long long> bytesRead{0}, bytesWritten{0}, readUs{0};
};
Counts counts[static_cast<int>(Product::Count)];

za::Atomic<bool> playing{false};

// Models loaded from their files while a map is in play (VR_NoteModelLoad: the main thread's): a first use the map's
// load didn't precache, its load the frame's hitch. vr_cache_info counts them; developer 1 prints each.
struct ModelLoadsInPlay
{
    long long count{0};
    double    ms{0.0};
    double    worstMs{0.0};
};
ModelLoadsInPlay modelLoadsInPlay;

// The folders made ready this session (prepare), by their whole path: any thread.
za::AtomicMutex        preparedLock;
za::Vector<za::String> prepared;
za::AtomicMutex prepareLocks[static_cast<int>(Product::Count)]; // held through a product's prune and folder making

za::String rootDir()
{
    if (qvr::vr_cache_dir.string && qvr::vr_cache_dir.string[0])
    {
        return za::String{qvr::vr_cache_dir.string};
    }
    return qvr::files::baseCacheDir();
}

// The product's other builds' folders (and stray files) removed, then its oldest files (by their last write) until its
// build's folder is within its budget.
void prune(Product p, const za::String& kindDir, const char* build)
{
    QVR_TRACY_SCOPE(tracyScope, "disk cache prune");
    za::Vector<za::String> others;
    qvr::files::forEachEntry(kindDir.cStr(),
                             [&](const char* name, bool)
    {
        if (ZA_STRCMP(name, build) != 0)
        {
            others.pushBack(kindDir + "/" + name);
        }
    });
    for (const za::String& other : others)
    {
        qvr::files::removeAll(other.cStr());
    }
    const unsigned long long budget = infoOf(p).budget;
    if (!budget)
    {
        return;
    }
    struct Entry
    {
        za::String path;
        za::I64    time;
        za::U64    bytes;
    };
    za::Vector<Entry> entries;
    za::U64           total = 0;
    const za::String  dir   = kindDir + "/" + build;
    qvr::files::forEachEntry(dir.cStr(),
                             [&](const char* name, bool isDirectory)
    {
        if (!isDirectory)
        {
            Entry e{dir + "/" + name, 0, 0};
            e.time  = qvr::files::lastWriteTime(e.path.cStr());
            e.bytes = qvr::files::fileSize(e.path.cStr());
            total += e.bytes;
            entries.pushBack(ZA_MOVE(e));
        }
    });
    if (total <= budget)
    {
        return;
    }
    za::quickSort(entries.begin(), entries.end(), [](const Entry& a, const Entry& b) { return a.time < b.time; });
    for (const Entry& e : entries)
    {
        if (total <= budget * 3 / 4)
        {
            break;
        }
        if (qvr::files::remove(e.path.cStr()))
        {
            total -= e.bytes;
        }
    }
}

// A key's file in its build's folder: `/<key 16 hex>.<ext>`.
za::String nameOf(unsigned long long key, const char* ext)
{
    char name[40];
    snprintf(name, sizeof(name), "/%016llx.%s", key, ext);
    return name;
}

za::String fileFor(Product p, const char* build, unsigned long long key, const char* ext)
{
    return qvr::diskcache::folderOf(p, build) + nameOf(key, ext);
}

// A framed file: 4 bytes of magic, the version, two numbers of the caller's, then the data.
bool readFile(const za::String& path, const char (&magic)[5], unsigned& a, unsigned& b, za::Vector<char>& data, bool& there)
{
    QVR_TRACY_SCOPE(tracyScope, "disk cache read");
    FILE* in = Sys_fopen(path.cStr(), "rb");
    there    = in != nullptr;
    if (!in)
    {
        return false;
    }
    Sys_fseek(in, 0, SEEK_END);
    const qfileofs_t size = Sys_ftell(in);
    Sys_fseek(in, 0, SEEK_SET);
    constexpr qfileofs_t headerSize = 4 + 3 * sizeof(unsigned);
    char                 m[4];
    unsigned             header[3];
    bool ok = size >= headerSize && fread(m, 1, sizeof(m), in) == sizeof(m) &&
              fread(header, 1, sizeof(header), in) == sizeof(header) && ZA_MEMCMP(m, magic, 4) == 0 && header[0] == version;
    if (ok)
    {
        a = header[1];
        b = header[2];
        data.resize(static_cast<za::SizeT>(size - headerSize));
        ok = fread(data.data(), 1, data.size(), in) == data.size();
    }
    fclose(in);
    return ok;
}

// The files being written on the game's pool (write; the main thread's list): finished at the latest by
// VR_TexCacheFinishWrites (the game's shutdown), the oldest waited for when too many are under way (each holds its
// bytes). Until a file is renamed into place it is not there: the same key asked for meanwhile is made again (the same
// bytes), as before its first write.
za::Vector<qvr::jobs::Future<void>> writes;
constexpr za::SizeT                 writesMost = 64;
// The program pack's write under way (progWrite): one at a time, each waiting for the last (two on the pool at once,
// the older renamed into place after the newer would win). Finished with the others (VR_TexCacheFinishWrites).
qvr::jobs::Future<void> progWriting;
za::Atomic<bool> progWriteFailed{false}; // (a worker's failure, said on the main thread: the console isn't a worker's)

constexpr char normalMagic[5] = "QVRN";

// The shipped cache (CACHES.md, "The shipped cache"): files made at release time for Quake VR's own maps
// (Misc/release/make_shipped_cache.py), in `<quakevr's base dir>/quakevr/cache_shipped`, never written nor pruned. Its
// index.txt names each file by the player's cache's own name, `<kind>/<build>/<key>.<ext>` (the same hash keys and
// builds: a file is read only for exactly what it was made from), then the file's path in the folder (`hulls/
// vrstart_8_8_28.hul`: one name a map and box, so an update replaces it in place; Setup's Quest copy never deletes, and
// keyed names would pile up there). Read on the main thread at its first lookup (quakeRoot's va()).
constexpr const char* shippedFolder = "cache_shipped";
struct Shipped
{
    za::AtomicMutex        lock;
    bool                   loaded{false};
    za::String             dir;                             // the folder ("": no index)
    za::Vector<za::String> names;                           // the cache names (`<kind>/<build>/<key>.<ext>`)
    za::Vector<za::String> paths;                           // their files (the folder's)
    char missBuild[static_cast<int>(Product::Count)][32]{}; // the build a product's last shipped miss asked for
};
Shipped shipped; // seat-shared: one disk cache, the shipped files

void shippedLoad()
{
    shipped.loaded   = true;
    const char* base = qvr::files::quakeRoot();
    if (!base || !base[0])
    {
        return;
    }
    const za::String dir = za::String{base} + "/quakevr/" + shippedFolder;
    FILE*            in  = Sys_fopen((dir + "/index.txt").cStr(), "rb");
    if (!in)
    {
        return;
    }
    char text[512];
    while (fgets(text, sizeof(text), in))
    {
        char name[256], path[256];
        if (text[0] != '#' && sscanf(text, "%255s %255s", name, path) == 2 && !ZA_STRSTR(path, ".."))
        {
            shipped.names.pushBack(za::String{name});
            shipped.paths.pushBack(dir + "/" + path);
        }
    }
    fclose(in);
    shipped.dir = dir;
}

// The shipped file for `<kind>/<build><name>` (name: `/<key>.<ext>`, as fileFor's), or "" (none, vr_cache_shipped 0).
za::String shippedFile(Product p, const char* build, const za::String& name)
{
    if (qvr::vr_cache_shipped.value == 0.f)
    {
        return {};
    }
    za::LockGuard guard(shipped.lock);
    if (!shipped.loaded)
    {
        shippedLoad();
    }
    if (shipped.names.empty())
    {
        return {};
    }
    const za::String full = za::String{infoOf(p).kind} + "/" + build + name;
    for (za::SizeT i = 0; i < shipped.names.size(); i++)
    {
        if (shipped.names[i] == full)
        {
            return shipped.paths[i];
        }
    }
    return {};
}

// A load's end (the main thread): the shipped cache's misses for `map`, when it ships files of that product for it
// (a map it doesn't ship, an id map, says nothing), and why: its files' build (the product's format) or their keys (the
// data they were made from: the map, or a setting or file the product reads) differ from this game's. Either way a
// cache from another release (make_release.ps1 makes it again for each one, from the release's own files).
void shippedTell(const char* map)
{
    if (!map || !map[0])
    {
        return;
    }
    za::LockGuard guard(shipped.lock);
    for (int i = 0; i < static_cast<int>(Product::Count); i++)
    {
        Counts&         c      = counts[i];
        const long long missed = c.shippedMissed.loadSeqCst() - c.shippedTold.loadSeqCst();
        if (missed <= 0)
        {
            continue;
        }
        c.shippedTold.fetchAddSeqCst(missed);
        const char*      kind   = products[i].kind;
        const za::String ofMap  = za::String{shipped.dir} + "/" + kind + "/" + map; // (`hulls/vrstart_8_8_28.hul`)
        const za::String sameAs = za::String{kind} + "/" + shipped.missBuild[i] + "/";
        int              files = 0, sameBuild = 0;
        for (za::SizeT j = 0; j < shipped.names.size(); j++)
        {
            if (shipped.paths[j].size() <= ofMap.size()) // (rest past its end otherwise: gemrev5)
            {
                continue;
            }
            const char* rest = shipped.paths[j].cStr() + ofMap.size();
            if (!ZA_STRNCMP(shipped.paths[j].cStr(), ofMap.cStr(), ofMap.size()) && (rest[0] == '.' || rest[0] == '_'))
            {
                files++;
                sameBuild += !ZA_STRNCMP(shipped.names[j].cStr(), sameAs.cStr(), sameAs.size());
            }
        }
        if (files == 0)
        {
            continue;
        }
        Con_SafePrintf(
            "VR: the shipped cache's %s for %s missed (%lld looked up, %d shipped): %s (a cache from another release); "
            "made now and kept in the player's cache\n",
            kind,
            map,
            missed,
            files,
            sameBuild > 0 ? "made from other data (the map, or a setting or file they are made from, changed)"
                          : "made by another version of the game (their format changed)");
    }
}

} // namespace

namespace qvr::diskcache
{

za::String root()
{
    return rootDir();
}

const char* kindOf(Product p)
{
    return infoOf(p).kind;
}

za::String folderOf(Product p, const char* build)
{
    return rootDir() + "/" + kindOf(p) + "/" + build;
}

za::String prepare(Product p, const char* build)
{
    const za::String kindDir = rootDir() + "/" + kindOf(p);
    za::String       dir     = kindDir + "/" + build;
    // One thread prunes and makes the product's folder; any other asking meanwhile (a write's job, the main thread)
    // waits for it: no file is written before its folder is made, none while the prune runs (it never removes one that
    // is being written).
    za::LockGuard folderGuard(prepareLocks[static_cast<int>(p)]);
    {
        za::LockGuard guard(preparedLock);
        if (za::find(prepared.begin(), prepared.end(), dir) != prepared.end())
        {
            return dir;
        }
    }
    prune(p, kindDir, build);
    {
        QVR_TRACY_SCOPE(tracyScope, "disk cache directories");
        files::createDirectories(dir.cStr());
    }
    za::LockGuard guard(preparedLock);
    prepared.pushBack(dir);
    return dir;
}

bool writeAtomic(const za::String& path, const Part* parts, int count)
{
    char suffix[48];
    snprintf(suffix,
             sizeof(suffix),
             ".%llx.%x.tmp",
             static_cast<unsigned long long>(Sys_DoubleTime() * 1e6),
             static_cast<unsigned>(reinterpret_cast<za::UIntPtrT>(&suffix) >> 4));
    const za::String tmp = path + suffix;
    FILE*            out = Sys_fopen(tmp.cStr(), "wb");
    if (!out)
    {
        return false;
    }
    bool ok = true;
    for (int i = 0; i < count && ok; i++)
    {
        ok = !parts[i].size || fwrite(parts[i].data, 1, parts[i].size, out) == parts[i].size;
    }
    ok = fclose(out) == 0 && ok;
    if (!ok || !files::rename(tmp.cStr(), path.cStr()))
    {
        files::remove(tmp.cStr());
        return false;
    }
    return true;
}

int modeOf(Product p)
{
    const cvar_t* mode = infoOf(p).mode;
    if (!mode)
    {
        return 1;
    }
    const float v = mode->value;
    return v <= 0.f ? 0 : v >= 2.f ? 2 : 1;
}

void noteHit(Product p, za::SizeT bytes, double seconds)
{
    Counts& c = counts[static_cast<int>(p)];
    c.hits.fetchAddSeqCst(1);
    c.bytesRead.fetchAddSeqCst(static_cast<long long>(bytes));
    c.readUs.fetchAddSeqCst(static_cast<long long>(seconds * 1e6));
}

void noteMiss(Product p, const char* what)
{
    Counts& c = counts[static_cast<int>(p)];
    c.misses.fetchAddSeqCst(1);
    if (playing.loadRelaxed())
    {
        c.missesInPlay.fetchAddSeqCst(1);
        if (developer.value)
        {
            Con_DPrintf("cache miss in play: %s %s (made now)\n", kindOf(p), what ? what : "");
        }
    }
}

void noteWrite(Product p, za::SizeT bytes)
{
    Counts& c = counts[static_cast<int>(p)];
    c.written.fetchAddSeqCst(1);
    c.bytesWritten.fetchAddSeqCst(static_cast<long long>(bytes));
}

void noteRejected(Product p)
{
    counts[static_cast<int>(p)].rejected.fetchAddSeqCst(1);
}

void noteChecked(Product p, bool same, const char* what)
{
    Counts& c = counts[static_cast<int>(p)];
    (same ? c.same : c.differed).fetchAddSeqCst(1);
    if (!same)
    {
        Con_Warning("%s cache check: %s differs from its file (%lld of %lld so far)\n",
                    kindOf(p),
                    what ? what : "",
                    c.differed.loadSeqCst(),
                    c.same.loadSeqCst() + c.differed.loadSeqCst());
    }
}

unsigned long long budgetOf(Product p)
{
    return infoOf(p).budget;
}

void setInPlay(bool inPlay, const char* map)
{
    if (!playing.exchangeRelaxed(inPlay) && inPlay)
    {
        flushPacks(false); // (a load's new packed records written on the pool)
        shippedTell(map);  // (the shipped cache's misses of the load, and why)
    }
}

bool inPlay()
{
    return playing.loadRelaxed();
}

bool read(Product            p,
          const char*        build,
          unsigned long long key,
          const char*        ext,
          const char (&magic)[5],
          unsigned&         a,
          unsigned&         b,
          za::Vector<char>& data,
          const char*       what)
{
    const double t0    = Sys_DoubleTime();
    bool         there = false;
    if (!readFile(fileFor(p, build, key, ext), magic, a, b, data, there))
    {
        if (there)
        {
            noteRejected(p);
        }
        // (the player's cache has none, or one amiss: the shipped cache's, when it has this very name)
        const za::String ship      = shippedFile(p, build, nameOf(key, ext));
        bool             shipThere = false;
        if (ship.empty())
        {
            noteShippedMiss(p, build);
        }
        if (ship.empty() || !readFile(ship, magic, a, b, data, shipThere))
        {
            if (shipThere)
            {
                noteRejected(p);
            }
            noteMiss(p, what);
            return false;
        }
        noteShippedHit(p);
    }
    noteHit(p, data.size(), Sys_DoubleTime() - t0);
    return true;
}

za::String shippedFileOf(Product p, const char* build, const char* name)
{
    return shippedFile(p, build, za::String{name});
}

void noteShippedMiss(Product p, const char* build)
{
    if (qvr::vr_cache_shipped.value == 0.f)
    {
        return;
    }
    {
        za::LockGuard guard(shipped.lock);
        if (shipped.names.empty())
        {
            return; // (no shipped cache: nothing to say)
        }
        q_strlcpy(shipped.missBuild[static_cast<int>(p)], build, sizeof(shipped.missBuild[0]));
    }
    counts[static_cast<int>(p)].shippedMissed.fetchAddSeqCst(1);
}

void noteShippedHit(Product p)
{
    counts[static_cast<int>(p)].shippedHits.fetchAddSeqCst(1);
}

int readRgbaAt(const za::String& folder, unsigned long long key, unsigned char* rgba, int width, int height, double& seconds)
{
    const double     t0 = Sys_DoubleTime();
    unsigned         w = 0, h = 0;
    bool             there = false;
    za::Vector<char> data;
    if (!readFile(folder + nameOf(key, "nrm"), normalMagic, w, h, data, there))
    {
        return there ? 3 : 2;
    }
    if (w != static_cast<unsigned>(width) || h != static_cast<unsigned>(height) ||
        data.size() != static_cast<za::SizeT>(width) * height * 4)
    {
        return 3;
    }
    ZA_MEMCPY(rgba, data.data(), data.size());
    seconds = Sys_DoubleTime() - t0;
    return 1;
}

void noteRgbaRead(Product p, int status, za::SizeT bytes, double seconds, const char* what)
{
    if (status == 1)
    {
        noteHit(p, bytes, seconds);
        return;
    }
    if (status == 3)
    {
        noteRejected(p);
    }
    noteMiss(p, what);
}

bool has(Product p, const char* build, unsigned long long key, const char* ext)
{
    return files::isFile(fileFor(p, build, key, ext).cStr());
}

void write(Product            p,
           const char*        build,
           unsigned long long key,
           const char*        ext,
           const char (&magic)[5],
           unsigned    a,
           unsigned    b,
           const void* data,
           za::SizeT   length)
{
    QVR_TRACY_SCOPE(tracyScope, "disk cache write prepare");
    // (The folder made ready, its first time a session pruned too, in the job: off the main thread.)
    const za::String          path = fileFor(p, build, key, ext);
    za::Vector<unsigned char> bytes;
    const unsigned            header[3] = {version, a, b};
    bytes.resize(4 + sizeof(header) + length);
    ZA_MEMCPY(bytes.data(), magic, 4);
    ZA_MEMCPY(bytes.data() + 4, header, sizeof(header));
    if (length)
    {
        ZA_MEMCPY(bytes.data() + 4 + sizeof(header), data, length);
    }
    while (!writes.empty() && writes.front().ready())
    {
        writes.erase(writes.begin());
    }
    if (writes.size() >= writesMost)
    {
        QVR_TRACY_SCOPE(tracyScope, "disk cache oldest wait");
        const double t0 = Sys_DoubleTime();
        writes.front().wait();
        VR_TimeAdd("disk cache: a write waited for (64 under way)", Sys_DoubleTime() - t0); // load timing (vr_startup_times)
        writes.erase(writes.begin());
    }
    QVR_TRACY_SCOPE(submitScope, "disk cache submit");
    writes.pushBack(jobs::async([p, path, buildName = za::String{build}, bytes = ZA_MOVE(bytes)]
    {
        QVR_TRACY_SCOPE(tracyScope, "disk cache write async");
        (void)prepare(p, buildName.cStr());
        const Part part{bytes.data(), bytes.size()};
        if (writeAtomic(path, &part, 1))
        {
            noteWrite(p, bytes.size());
        }
    }));
}

za::String buildOf(const unsigned* parts, za::SizeT count)
{
    char text[24];
    snprintf(text, sizeof(text), "%016llx", fnv(fnvStart, parts, count * sizeof(unsigned)));
    return text;
}

void info_f()
{
    Con_Printf("vr_cache_info: the derived-data cache, %s (vr_cache_dir)\n", rootDir().cStr());
    long long allFiles = 0, allBytes = 0;
    for (int i = 0; i < static_cast<int>(Product::Count); i++)
    {
        const Product      p     = static_cast<Product>(i);
        const ProductInfo& info  = infoOf(p);
        const Counts&      c     = counts[i];
        long long          files = 0, bytes = 0;
        const za::String   kindDir = rootDir() + "/" + info.kind;
        files::forEachEntry(kindDir.cStr(),
                            [&](const char* name, bool isDirectory)
        {
            if (!isDirectory)
            {
                return;
            }
            const za::String dir = kindDir + "/" + name;
            files::forEachEntry(dir.cStr(),
                                [&](const char* file, bool sub)
            {
                if (!sub)
                {
                    files++;
                    bytes += static_cast<long long>(files::fileSize((dir + "/" + file).cStr()));
                }
            });
        });
        allFiles += files;
        allBytes += bytes;
        Con_Printf(
            "  %-10s %-24s %s %g: %lld files, %.1f MB on disk; this session %lld read (%lld shipped, %.1f MB, %.1f ms), %lld "
            "missed (%lld in play), %lld written (%.1f MB), %lld rejected, checked %lld same %lld differed\n",
            info.kind,
            info.what,
            info.mode ? info.mode->name : "(always)",
            info.mode ? info.mode->value : 1.f,
            files,
            static_cast<double>(bytes) / 1048576.0,
            c.hits.loadSeqCst(),
            c.shippedHits.loadSeqCst(),
            static_cast<double>(c.bytesRead.loadSeqCst()) / 1048576.0,
            static_cast<double>(c.readUs.loadSeqCst()) / 1000.0,
            c.misses.loadSeqCst(),
            c.missesInPlay.loadSeqCst(),
            c.written.loadSeqCst(),
            static_cast<double>(c.bytesWritten.loadSeqCst()) / 1048576.0,
            c.rejected.loadSeqCst(),
            c.same.loadSeqCst(),
            c.differed.loadSeqCst());
    }
    Con_Printf("  all: %lld files, %.1f MB\n", allFiles, static_cast<double>(allBytes) / 1048576.0);
    packsInfo();
    {
        za::LockGuard guard(shipped.lock);
        if (!shipped.loaded)
        {
            shippedLoad();
        }
        long long shippedBytes = 0;
        for (const za::String& path : shipped.paths)
        {
            shippedBytes += static_cast<long long>(files::fileSize(path.cStr()));
        }
        Con_Printf("  shipped (read-only, vr_cache_shipped %g): %s, %d files, %.1f MB\n",
                   vr_cache_shipped.value,
                   shipped.dir.empty() ? "none" : shipped.dir.cStr(),
                   static_cast<int>(shipped.paths.size()),
                   static_cast<double>(shippedBytes) / 1048576.0);
    }
    Con_Printf("  models loaded in play: %lld (%.1f ms, the worst %.1f ms)\n",
               modelLoadsInPlay.count,
               modelLoadsInPlay.ms,
               modelLoadsInPlay.worstMs);
    warmup::printProgress();
}

} // namespace qvr::diskcache

using qvr::diskcache::Product;

extern "C" int VR_NormalCacheMode(void)
{
    return qvr::diskcache::modeOf(Product::NormalMaps);
}

namespace
{

[[nodiscard]] int rgbaCacheLoad(
    Product            p,
    const char*        build,
    unsigned long long key,
    unsigned char*     rgba,
    int                width,
    int                height,
    const char*        what)
{
    unsigned         w = 0, h = 0;
    za::Vector<char> data;
    if (!qvr::diskcache::read(p, build, key, "nrm", normalMagic, w, h, data, what))
    {
        return 0;
    }
    if (w != static_cast<unsigned>(width) || h != static_cast<unsigned>(height) ||
        data.size() != static_cast<za::SizeT>(width) * height * 4)
    {
        qvr::diskcache::noteRejected(p);
        return 0;
    }
    ZA_MEMCPY(rgba, data.data(), data.size());
    return 1;
}

void rgbaCacheStore(Product p, const char* build, unsigned long long key, const unsigned char* rgba, int width, int height)
{
    qvr::diskcache::write(p,
                          build,
                          key,
                          "nrm",
                          normalMagic,
                          static_cast<unsigned>(width),
                          static_cast<unsigned>(height),
                          rgba,
                          static_cast<za::SizeT>(width) * height * 4);
}

} // namespace

extern "C" int VR_NormalCacheLoad(const char* build, unsigned long long key, unsigned char* rgba, int width, int height)
{
    return rgbaCacheLoad(Product::NormalMaps, build, key, rgba, width, height, "(a skin)");
}

extern "C" void VR_NormalCacheStore(const char* build, unsigned long long key, const unsigned char* rgba, int width, int height)
{
    rgbaCacheStore(Product::NormalMaps, build, key, rgba, width, height);
}

extern "C" int VR_ReliefCacheLoad(const char* build, unsigned long long key, unsigned char* rgba, int width, int height)
{
    return rgbaCacheLoad(Product::ReliefMaps, build, key, rgba, width, height, "(a weapon's relief)");
}

extern "C" void VR_ReliefCacheStore(const char* build, unsigned long long key, const unsigned char* rgba, int width, int height)
{
    rgbaCacheStore(Product::ReliefMaps, build, key, rgba, width, height);
}

extern "C" void VR_NoteModelLoad(const char* name, double seconds)
{
    if (!qvr::diskcache::inPlay())
    {
        return;
    }
    const double ms = seconds * 1000.0;
    ++modelLoadsInPlay.count;
    modelLoadsInPlay.ms += ms;
    modelLoadsInPlay.worstMs = ms > modelLoadsInPlay.worstMs ? ms : modelLoadsInPlay.worstMs;
    Con_DPrintf("model loaded in play: %s, %.1f ms\n", name, ms);
}

// The files still being written finished (VR_Shutdown, before the pool goes).
extern "C" void VR_TexCacheFinishWrites(void)
{
    writes.clear();               // (each Future waits for its write)
    progWriting.wait();           // (the program pack's)
    qvr::diskcache::closePacks(); // (the packed products' new records)
}

extern "C" void VR_NormalCacheChecked(int same, const char* name)
{
    qvr::diskcache::noteChecked(Product::NormalMaps, same != 0, name);
}

// The GL programs' binaries (vr_api.h VR_ProgCache*; gl_shaders.c; QUEST_OPTIMISATIONS.md, C4d): the Quest's Adreno
// compiles the start's ~120 programs in ~51 s at every start (its EGL blob cache keeps nothing: no shaders_cache file
// in the app's cache folder); the driver gives each one back (glProgramBinary) from one pack file per driver identity
// (vendor, renderer, version: another driver, or an update of it, never reads it), read once a session. A program's key
// hashes the very text the driver compiles (VR_GLShaderHash: the ES rewrite and its switches included). Pack: "QVPB",
// its layout's version, the count, the session's number (version 2), then each program's key (8 bytes), format, length,
// the last session that used it (version 2) and binary. Main thread only (GL).
// Several shader sets live side by side (2026-11-17, his adb session: safe mode on and off, vr_shadow_dlights, MSAA
// each a set of ~120 programs, 45-75 s to compile on the Quest 3): a program is dropped only when no session used it
// for progKeepSessions sessions, or the oldest first past progMaxBytes (a version 1 pack is read: its programs as
// last used by the session before).
// (From harness4's stash: on the PC it saved nothing, 273 vs 296 ms, so it was off there by default. startupcache,
// 2026-12-06: on there too, as 1.2.0's Intel players wait ~100 s for the set at every start (ROUND26 "startupcache"),
// except under -glescompat and GL safe mode; never where the driver has no binary format.)
// Not keyed by the build: a program has no state from the engine but its text (no glBindAttribLocation, no
// transform feedback, no separable programs), which the key hashes; so an update compiles only the shaders it changed.
// Other drivers' packs: the newest progKeepPacks kept (a laptop's two GPUs, a driver rolled back), the rest go when a
// new driver's pack is made (a driver update).
namespace
{

constexpr char      progMagic[4]     = {'Q', 'V', 'P', 'B'};
constexpr unsigned  progVersion      = 2;
constexpr unsigned  progKeepSessions = 24;                        // a set unused this many sessions goes
constexpr za::SizeT progMaxBytes  = za::SizeT{128} * 1024 * 1024; // the pack's binaries at most (the oldest go first)
constexpr za::SizeT progKeepPacks = 3;                            // other drivers' packs kept (the newest)

struct ProgEntry
{
    unsigned long long key;
    unsigned           format;
    za::Vector<char>   data;
    bool               used;    // asked for, or made, this session
    unsigned           session; // the last session that used it
};

struct ProgCache
{
    za::Vector<ProgEntry> entries;
    unsigned long long    driver   = 0; // the pack's driver identity (its file's name)
    unsigned              session  = 1; // this session's number (the pack's, plus one)
    bool                  loaded   = false;
    bool                  batch    = false; // inside GL_CreateShaders: written at its end
    bool                  dirty    = false;
    const char*           loadNote = ""; // the pack's read, for the start-up trace (VR_StepNote)
    int  hits = 0, misses = 0;           // this batch's programs given back / not in the pack (VR_ProgCacheEnd's note)
    int  rejects   = 0;                  // this batch's binaries the driver refused (counted in misses: compiled)
    bool noFormats = false;              // the driver has no binary format (GL_NUM_PROGRAM_BINARY_FORMATS 0): off
};
ProgCache progCache;

za::String progDir()
{
    return rootDir() + "/programs";
}

za::String progPath(unsigned long long driver)
{
    char name[48];
    snprintf(name, sizeof(name), "/programs/%016llx.bin", driver);
    return rootDir() + name;
}

bool progIsPackName(const char* name)
{
    const za::SizeT n = ZA_STRLEN(name);
    return n > 4 && ZA_STRCMP(name + n - 4, ".bin") == 0;
}

// Other drivers' packs past the newest progKeepPacks removed (called when this driver had none: a new driver).
void progPruneOthers()
{
    struct Pack
    {
        za::String path;
        za::I64    stamp;
    };
    const za::String dir = progDir();
    char             mine[32];
    snprintf(mine, sizeof(mine), "%016llx.bin", progCache.driver);
    za::Vector<Pack> others;
    qvr::files::forEachEntry(dir.cStr(),
                             [&](const char* name, bool isDirectory)
    {
        if (!isDirectory && progIsPackName(name) && ZA_STRCMP(name, mine) != 0)
        {
            const za::String path = dir + "/" + name;
            others.pushBack(Pack{path, qvr::files::lastWriteTime(path.cStr())});
        }
    });
    while (others.size() > progKeepPacks)
    {
        za::SizeT oldest = 0;
        for (za::SizeT i = 1; i < others.size(); i++)
        {
            oldest = others[i].stamp < others[oldest].stamp ? i : oldest;
        }
        Con_DPrintf("vr_program_cache: an older driver's pack removed: %s\n", others[oldest].path.cStr());
        qvr::files::remove(others[oldest].path.cStr());
        others.erase(others.begin() + oldest);
    }
}

void progLoad()
{
    progCache.entries.clear();
    progCache.session = 1;
    za::Vector<char> bytes;
    if (!qvr::files::readBytes(progPath(progCache.driver).cStr(), bytes))
    {
        progCache.loadNote = "no pack for this driver yet (the first start, a new driver or a cleared cache)";
        return;
    }
    if (bytes.size() < 12 || ZA_MEMCMP(bytes.data(), progMagic, 4) != 0)
    {
        progCache.loadNote = "the pack is not one (cut short or damaged): every program made again";
        return;
    }
    unsigned header[2];
    ZA_MEMCPY(header, bytes.data() + 4, sizeof(header));
    if (header[0] != progVersion && header[0] != 1)
    {
        progCache.loadNote = "the pack is an older layout: every program made again";
        return;
    }
    const bool stamped     = header[0] >= 2; // version 2: the session's number, and each program's last session
    unsigned   packSession = 0;
    za::SizeT  at          = 12;
    if (stamped)
    {
        if (bytes.size() < 16)
        {
            progCache.loadNote = "the pack is not one (cut short or damaged): every program made again";
            return;
        }
        ZA_MEMCPY(&packSession, bytes.data() + 12, 4);
        at = 16;
    }
    progCache.session         = packSession + 1;
    progCache.loadNote        = stamped ? "read" : "read (version 1: its programs kept as the last session's)";
    const za::SizeT entryHead = stamped ? 20 : 16;
    for (unsigned i = 0; i < header[1]; i++)
    {
        ProgEntry e{};
        unsigned  length = 0;
        if (at + entryHead > bytes.size())
        {
            break;
        }
        ZA_MEMCPY(&e.key, bytes.data() + at, 8);
        ZA_MEMCPY(&e.format, bytes.data() + at + 8, 4);
        ZA_MEMCPY(&length, bytes.data() + at + 12, 4);
        e.session = packSession;
        if (stamped)
        {
            ZA_MEMCPY(&e.session, bytes.data() + at + 16, 4);
        }
        at += entryHead;
        if (length > bytes.size() - at)
        {
            break;
        }
        e.data.resize(length);
        ZA_MEMCPY(e.data.data(), bytes.data() + at, length);
        at += length;
        progCache.entries.pushBack(static_cast<ProgEntry&&>(e));
    }
}

// The programs kept: those used in the last progKeepSessions sessions (each shader set a session used: safe mode on
// and off, the lite forms, MSAA), then the most recently used first up to progMaxBytes. Returns how many went.
int progPrune()
{
    const unsigned        now = progCache.session;
    za::Vector<ProgEntry> kept;
    int                   dropped = 0;
    for (ProgEntry& e : progCache.entries)
    {
        if (e.used || now - e.session < progKeepSessions)
        {
            kept.pushBack(static_cast<ProgEntry&&>(e));
        }
        else
        {
            dropped++;
        }
    }
    za::SizeT total = 0;
    for (const ProgEntry& e : kept)
    {
        total += e.data.size();
    }
    while (total > progMaxBytes)
    {
        za::SizeT oldest = kept.size();
        for (za::SizeT i = 0; i < kept.size(); i++)
        {
            if (!kept[i].used && (oldest == kept.size() || kept[i].session < kept[oldest].session))
            {
                oldest = i;
            }
        }
        if (oldest == kept.size())
        {
            break; // (this session's own: all kept)
        }
        total -= kept[oldest].data.size();
        kept.erase(kept.begin() + oldest);
        dropped++;
    }
    progCache.entries = static_cast<za::Vector<ProgEntry>&&>(kept);
    return dropped;
}

void progWrite()
{
    progPrune();
    za::Vector<char> bytes;
    const unsigned   header[3] = {progVersion, static_cast<unsigned>(progCache.entries.size()), progCache.session};
    bytes.resize(16);
    ZA_MEMCPY(bytes.data(), progMagic, 4);
    ZA_MEMCPY(bytes.data() + 4, header, sizeof(header));
    for (const ProgEntry& e : progCache.entries)
    {
        const za::SizeT at      = bytes.size();
        const unsigned  length  = static_cast<unsigned>(e.data.size());
        const unsigned  session = e.used ? progCache.session : e.session;
        bytes.resize(at + 20 + length);
        ZA_MEMCPY(bytes.data() + at, &e.key, 8);
        ZA_MEMCPY(bytes.data() + at + 8, &e.format, 4);
        ZA_MEMCPY(bytes.data() + at + 12, &length, 4);
        ZA_MEMCPY(bytes.data() + at + 16, &session, 4);
        if (length)
        {
            ZA_MEMCPY(bytes.data() + at + 20, e.data.data(), length);
        }
    }
    // The file written on the game's pool (the pack is up to 128 MB: a program made in play, or a queued set's
    // every-10-s save, waited for it on the main thread); its bytes made here, from the entries the main thread changes.
    const za::String dir  = progDir();
    const za::String path = progPath(progCache.driver);
    if (progWriteFailed.exchangeSeqCst(false))
    {
        Con_DPrintf("vr_program_cache: %s not written (the last time)\n", path.cStr());
    }
    progWriting.wait(); // (the last pack's write done first)
    progWriting     = qvr::jobs::async([dir, path, bytes = ZA_MOVE(bytes)]
    {
        QVR_TRACY_SCOPE(tracyScope, "program pack write async");
        qvr::files::createDirectories(dir.cStr()); // (thread-safe: the map installer's workers call it)
        const qvr::diskcache::Part part{bytes.data(), bytes.size()};
        if (!qvr::diskcache::writeAtomic(path, &part, 1))
        {
            progWriteFailed.storeSeqCst(true);
        }
    });
    progCache.dirty = false;
}

ProgEntry* progFind(unsigned long long key)
{
    for (ProgEntry& e : progCache.entries)
    {
        if (e.key == key)
        {
            return &e;
        }
    }
    return nullptr;
}

} // namespace

extern "C" int VR_ProgCacheOn(void)
{
    if (progCache.noFormats)
    {
        return 0;
    }
#if defined(__ANDROID__)
    return qvr::vr_program_cache.value >= 1.f;
#else
    // 1: not under -glescompat (the Quest's shaders tried on the PC: their tests as before) nor GL safe mode (the most
    // careful start: a binary that crashed the driver is not given back again); 2: there too.
    if (qvr::vr_program_cache.value >= 2.f)
    {
        return 1;
    }
    return qvr::vr_program_cache.value >= 1.f && !VR_GLESCompat() && !VR_GLSafeMode() ? 1 : 0;
#endif
}

extern "C" void VR_ProgCacheFormats(int formats)
{
    if (formats <= 0 && !progCache.noFormats)
    {
        progCache.noFormats = true;
        VR_StepNote("program cache: off (the driver has no program binary format)");
        Con_DPrintf("vr_program_cache: off, the driver offers no program binary format\n");
    }
}

extern "C" unsigned long long VR_ProgCacheKey(unsigned long long h, const char* text)
{
    const za::SizeT n = text ? ZA_STRLEN(text) : 0;
    h = qvr::diskcache::wideHash(h ? h : qvr::diskcache::fnvStart, &n, sizeof(n)); // (each part's length first: no run-ons)
    return qvr::diskcache::wideHash(h, text ? text : "", n);
}

extern "C" void VR_ProgCacheBegin(const char* vendor, const char* renderer, const char* version)
{
    unsigned long long driver = VR_ProgCacheKey(0, vendor);
    driver                    = VR_ProgCacheKey(driver, renderer);
    driver                    = VR_ProgCacheKey(driver, version);
    if (!progCache.loaded || driver != progCache.driver)
    {
        progCache.driver = driver;
        progCache.loaded = true;
        const double t0  = Sys_DoubleTime();
        progLoad();
        if (progCache.entries.empty())
        {
            progPruneOthers(); // (a new driver, or a cleared cache: the old drivers' packs past the newest few go)
        }
        VR_TimeAdd(progCache.entries.empty() ? "  the program cache's pack: none" : "  the program cache's pack read",
                   Sys_DoubleTime() - t0); // load timing (vr_startup_times)
        Con_DPrintf("vr_program_cache: %d programs in %s\n",
                    static_cast<int>(progCache.entries.size()),
                    progPath(driver).cStr());
        VR_StepNote("program cache: %s (%d programs, %s)",
                    progCache.loadNote,
                    static_cast<int>(progCache.entries.size()),
                    progPath(driver).cStr());
    }
    progCache.batch = true;
    progCache.hits = progCache.misses = progCache.rejects = 0;
}

extern "C" const void* VR_ProgCacheFind(unsigned long long key, unsigned* format, int* length)
{
    ProgEntry* e = progCache.loaded ? progFind(key) : nullptr;
    if (!e || e->data.empty())
    {
        progCache.misses++;
        return nullptr;
    }
    progCache.hits++;
    e->used = true;
    *format = e->format;
    *length = static_cast<int>(e->data.size());
    return e->data.data();
}

extern "C" void VR_ProgCacheReject(unsigned long long key)
{
    // (counted as compiled: a damaged pack, or a driver that changed under the same version string)
    progCache.hits--;
    progCache.misses++;
    progCache.rejects++;
    for (za::SizeT i = 0; i < progCache.entries.size(); i++)
    {
        if (progCache.entries[i].key == key)
        {
            progCache.entries.erase(progCache.entries.begin() + i);
            progCache.dirty = true;
            return;
        }
    }
}

extern "C" void VR_ProgCacheAdd(unsigned long long key, unsigned format, const void* data, int length)
{
    if (!progCache.loaded || length <= 0)
    {
        return;
    }
    ProgEntry* e = progFind(key);
    if (!e)
    {
        progCache.entries.pushBack(ProgEntry{key, 0, {}, true, progCache.session});
        e = &progCache.entries.back();
    }
    e->format = format;
    e->used   = true;
    e->data.resize(static_cast<za::SizeT>(length));
    ZA_MEMCPY(e->data.data(), data, static_cast<za::SizeT>(length));
    progCache.dirty = true;
    if (!progCache.batch)
    {
        progWrite(); // (a program made in play: rare, the decals' retro ones)
    }
}

extern "C" void VR_ProgCacheEnd(void)
{
    progCache.batch = false;
    if (progCache.misses)
    {
        // (a pack read but programs missing from it: their text changed since it was written, a new build's shaders or
        // switches: those are compiled from their sources, the slow start, and added)
        VR_StepNote("program cache: %d from their binaries, %d compiled (%s; %d binaries the driver refused)",
                    progCache.hits,
                    progCache.misses,
                    progCache.hits ? "not in the pack: their shaders changed since (a new build) or are new"
                                   : "none in the pack matched: a new build's shaders, or no pack",
                    progCache.rejects);
    }
    else
    {
        VR_StepNote("program cache: all %d from their binaries", progCache.hits);
    }
    if (progCache.dirty)
    {
        progWrite();
    }
}

// A queued set's programs (gl_shaders.c GL_ShadersPump): those done so far written every few seconds while it is
// pending, so a start stopped mid-set keeps them.
extern "C" void VR_ProgCacheFlush(void)
{
    if (progCache.dirty)
    {
        progWrite();
    }
}

extern "C" void VR_ProgCacheCounts(int* hits, int* misses)
{
    *hits   = progCache.hits;
    *misses = progCache.misses;
}

// vr_program_cache_clear (Debug > Startup): every driver's pack removed; the next start compiles every program.
extern "C" void VR_ProgCacheClear_f(void)
{
    progWriting.wait();
    const za::String       dir = progDir();
    za::Vector<za::String> packs;
    qvr::files::forEachEntry(dir.cStr(),
                             [&](const char* name, bool isDirectory)
    {
        if (!isDirectory && progIsPackName(name))
        {
            packs.pushBack(dir + "/" + name);
        }
    });
    int removed = 0;
    for (const za::String& pack : packs)
    {
        removed += qvr::files::remove(pack.cStr()) ? 1 : 0;
    }
    progCache.entries.clear();
    progCache.dirty = false;
    Con_Printf("vr_program_cache_clear: %d of %d packs removed from %s; the next start compiles every program\n",
               removed,
               static_cast<int>(packs.size()),
               dir.cStr());
}

namespace
{

enum class ProgDamage
{
    Truncate, // cut in the middle of a program's binary (a write stopped short)
    Garble,   // the layout whole, every binary's bytes changed (the driver must refuse them)
    NotAPack, // another file's bytes
    Empty,    // nothing
};

// The pack on disk damaged as `how`; the next GL_CreateShaders reads it again. False: no pack to damage.
bool progDamage(ProgDamage how)
{
    progWriting.wait();
    const za::String path = progPath(progCache.driver);
    za::Vector<char> bytes;
    if (!qvr::files::readBytes(path.cStr(), bytes) || bytes.size() < 16)
    {
        return false;
    }
    if (how == ProgDamage::Truncate)
    {
        bytes.resize(bytes.size() / 2);
    }
    else if (how == ProgDamage::Garble)
    {
        unsigned count = 0;
        ZA_MEMCPY(&count, bytes.data() + 8, 4);
        za::SizeT at = 16;
        for (unsigned i = 0; i < count && at + 20 <= bytes.size(); i++)
        {
            unsigned length = 0;
            ZA_MEMCPY(&length, bytes.data() + at + 12, 4);
            at += 20;
            for (za::SizeT b = 0; b < length && at + b < bytes.size(); b++)
            {
                bytes[at + b] = static_cast<char>(bytes[at + b] ^ 0x5a);
            }
            at += length;
        }
    }
    else if (how == ProgDamage::NotAPack)
    {
        static constexpr char text[] = "not a program pack: a stray file in its place\n";
        bytes.resize(sizeof(text));
        ZA_MEMCPY(bytes.data(), text, sizeof(text));
    }
    else
    {
        bytes.clear();
    }
    if (!qvr::files::writeBytes(path.cStr(), bytes.data(), bytes.size()))
    {
        return false;
    }
    progCache.loaded = false; // (read again at the next GL_CreateShaders)
    return true;
}

int progPackCount()
{
    progWriting.wait();
    za::Vector<char> bytes;
    unsigned         count = 0;
    if (qvr::files::readBytes(progPath(progCache.driver).cStr(), bytes) && bytes.size() >= 16 &&
        ZA_MEMCMP(bytes.data(), progMagic, 4) == 0)
    {
        ZA_MEMCPY(&count, bytes.data() + 8, 4);
    }
    return static_cast<int>(count);
}

} // namespace

// vr_program_cache_test (ROUND26 "startupcache"): the engine's set made again from a pack damaged each way (cut short,
// its binaries garbled, another file, empty): every program made (from its sources), the pack written whole again, the
// next set all from their binaries. Ends on "program_cache_test: N passed, M failed".
extern "C" void VR_ProgCacheTest_f(void)
{
    constexpr const char* testName = "program_cache_test";
    qvr::testkit::Tally   tally;
    auto                  check = [&](bool ok, const char* what)
    {
        Con_Printf("%s: %s: %s (%d from binaries, %d compiled, %d refused)\n",
                   testName,
                   ok ? "PASS" : "FAIL",
                   what,
                   progCache.hits,
                   progCache.misses,
                   progCache.rejects);
        tally.check(ok);
    };
    if (!VR_ProgCacheOn())
    {
        check(false, "the program cache is off (vr_program_cache 0, -glescompat, GL safe mode or no binary format)");
        tally.verdict(testName);
        return;
    }
    GL_ReloadShadersFor("vr_program_cache_test");
    const int total = progCache.hits + progCache.misses;
    check(total > 0 && progPackCount() >= total, "the set made, every program in the pack");
    auto warm = [&](const char* what)
    {
        progWriting.wait();
        progCache.loaded = false;
        GL_ReloadShadersFor("vr_program_cache_test");
        check(progCache.hits == total && progCache.misses == 0, what);
    };
    warm("warm: every program from its binary");
    struct Case
    {
        ProgDamage  how;
        const char* name;
        bool        refused; // the driver refuses binaries (the rest: the pack's read drops them)
    };
    const Case cases[] = {
        {ProgDamage::Truncate, "cut short", false},
        {ProgDamage::Garble, "binaries garbled", true},
        {ProgDamage::NotAPack, "not a pack", false},
        {ProgDamage::Empty, "empty", false},
    };
    for (const Case& c : cases)
    {
        if (!progDamage(c.how))
        {
            check(false, va("%s: no pack to damage", c.name));
            continue;
        }
        GL_ReloadShadersFor("vr_program_cache_test");
        const bool made = progCache.hits + progCache.misses == total && progCache.misses > 0;
        check(made && (c.refused ? progCache.rejects == total : progCache.rejects == 0),
              va("%s: every program made, the damaged ones from their sources", c.name));
        check(progPackCount() >= total, va("%s: the pack written whole again", c.name));
        char what[128]; // (not va's: the set's own messages reuse its buffers)
        q_snprintf(what, sizeof(what), "%s: then every program from its binary", c.name);
        warm(what);
    }
    tally.verdict(testName);
}
