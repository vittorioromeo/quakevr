// vr_diskcache.cpp -- the derived-data cache (vr_diskcache.hpp, docs/vr-port/CACHES.md). Until 2026-10-16 each
// product kept its own folders under each game folder (`<gamedir>/cache/<kind>`) with its own pruning and writes; one
// root now, one way to make a folder, prune it, write a file and count.

#include "vr_diskcache.hpp"
#include "vr_process.hpp"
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
#include "vr_testkit.hpp"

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

// The framed files' layout: 2 writes a trailer after the data, its hash (8 bytes: wideHash of the data), checked at
// every read (questcache, 2026-12-18: a file cut short or damaged is made again, never handed to its parser); 1, the
// shipped cache's and older files, is read as before (its length the file's).
constexpr unsigned version          = 2;
constexpr unsigned versionPlain     = 1;
constexpr double   staleTempSeconds = 10.0 * 60.0; // a temp file older than this is a write that never finished (swept)

struct ProductInfo
{
    const char*        kind;
    const char*        what;
    unsigned long long budget; // bytes kept in its build's folder (0: no limit)
    cvar_t*            mode;   // (nullptr: always on, no setting)
};

constexpr ProductInfo products[] = {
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
    {"gatepictures", "pictures of the places the hub's gate leads to", 192ull << 20, nullptr},
};
static_assert(sizeof(products) / sizeof(products[0]) == static_cast<za::SizeT>(Product::Count));

const ProductInfo& infoOf(Product p)
{
    return products[static_cast<int>(p)];
}

struct Counts
{
    za::Atomic<long long> hits{0}, misses{0}, written{0}, rejected{0}, same{0}, differed{0}, missesInPlay{0};
    za::Atomic<long long> rejectedTold{0}; // rejected files said at a load's end (rejectedTell)
    za::Atomic<long long> shippedHits{0};  // (of hits: read from the shipped cache)
    za::Atomic<long long> shippedMissed{0},
        shippedTold{0}; // misses the shipped cache had no file for; said at a load's end
    za::Atomic<long long> bytesRead{0}, bytesWritten{0}, readUs{0};
};
// Models loaded from their files while a map is in play (VR_NoteModelLoad: the main thread's): a first use the map's
// load didn't precache, its load the frame's hitch. vr_cache_info counts them; developer 1 prints each.
struct ModelLoadsInPlay
{
    long long count{0};
    double    ms{0.0};
    double    worstMs{0.0};
};
// Preparing a product already serializes pruning and folder creation. Keep its directory
// list under that same lock so independent products do not block one another.
struct ProductFolders
{
    za::AtomicMutex        lock;
    za::Vector<za::String> prepared;
};
struct DiskCache
{
    Counts                counts[static_cast<int>(Product::Count)];
    ProductFolders        folders[static_cast<int>(Product::Count)];
    za::Atomic<bool>      playing{false};
    ModelLoadsInPlay      loads;
    za::Atomic<long long> syncs{0}, syncUs{0}; // writeAtomic's syncs this session and their time (vr_cache_info)
};
qvr::mem::Process<DiskCache> disk;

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

// The hash of a framed file's caller's numbers and data (version 2's trailer), from its start: the numbers'.
unsigned long long framedStart(unsigned a, unsigned b)
{
    const unsigned ab[2] = {a, b};
    return qvr::diskcache::fnv(qvr::diskcache::fnvStart, ab, sizeof(ab));
}
unsigned long long framedHash(unsigned a, unsigned b, const void* data, za::SizeT length)
{
    return qvr::diskcache::wideHash(framedStart(a, b), data, length);
}

// A framed file: 4 bytes of magic, the version, two numbers of the caller's, then the data (`take` reads it: readPieces).
bool readFile(const za::String& path,
              const char (&magic)[5],
              unsigned&                                           a,
              unsigned&                                           b,
              za::FunctionRef<bool(qvr::diskcache::Source& from)> take,
              bool&                                               there)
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
    constexpr qfileofs_t hashSize   = sizeof(unsigned long long);
    char                 m[4];
    unsigned             header[3];
    bool                 ok = size >= headerSize && fread(m, 1, sizeof(m), in) == sizeof(m) &&
                              fread(header, 1, sizeof(header), in) == sizeof(header) && ZA_MEMCMP(m, magic, 4) == 0 &&
                              (header[0] == versionPlain || (header[0] == version && size >= headerSize + hashSize));
    if (ok)
    {
        const bool hashed = header[0] == version;
        a                 = header[1];
        b                 = header[2];
        qvr::diskcache::Source from{in,
                                    static_cast<za::SizeT>(size - headerSize - (hashed ? hashSize : 0)),
                                    framedStart(a, b)};
        ok                        = take(from) && from.left() == 0;
        unsigned long long stored = 0;
        if (ok && hashed)
        {
            ok = fread(&stored, 1, sizeof(stored), in) == sizeof(stored) && stored == from.hash();
        }
    }
    fclose(in);
    if (!ok)
    {
        Con_DPrintf("disk cache: %s cut short or damaged: made again\n", path.cStr());
    }
    return ok;
}

// Its data whole.
bool readFile(const za::String& path, const char (&magic)[5], unsigned& a, unsigned& b, za::Vector<char>& data, bool& there)
{
    const bool ok = readFile(path,
                             magic,
                             a,
                             b,
                             [&data](qvr::diskcache::Source& from)
    {
        data.resize(from.left());
        return from.read(data.data(), data.size());
    },
                             there);
    if (!ok)
    {
        data.clear();
    }
    return ok;
}

// A framed file's bytes (write; vr_disk_cache_test): magic, the version, a, b, the data, its hash (framedHash).
za::Vector<unsigned char> framedBytes(const char (&magic)[5], unsigned a, unsigned b, const void* data, za::SizeT length)
{
    za::Vector<unsigned char> bytes;
    const unsigned            header[3] = {version, a, b};
    const unsigned long long  hash      = framedHash(a, b, data, length); // (readFile checks it)
    bytes.resize(4 + sizeof(header) + length + sizeof(hash));
    ZA_MEMCPY(bytes.data(), magic, 4);
    ZA_MEMCPY(bytes.data() + 4, header, sizeof(header));
    if (length)
    {
        ZA_MEMCPY(bytes.data() + 4 + sizeof(header), data, length);
    }
    ZA_MEMCPY(bytes.data() + 4 + sizeof(header) + length, &hash, sizeof(hash));
    return bytes;
}

// The files being written on the game's pool (write; main thread and parallel model preparation): finished at the
// latest by VR_TexCacheFinishWrites (the game's shutdown), the oldest waited for when too many are under way (each
// holds its bytes). Until a file is renamed into place it is not there: the same key asked for meanwhile is made again
// (the same bytes), as before its first write.
struct Writes
{
    static constexpr za::SizeT capacity = 64;
    qvr::jobs::Future<void>    queue[capacity];
    za::SizeT                  first{}, count{};

    za::AtomicMutex lock;
    using Write = qvr::jobs::Future<void>;

    // Producers include the parallel mesh builders. Transfer ownership while locked,
    // then wait outside the lock. A waiter may itself execute the queued write.
    Write pop()
    {
        Write oldest = ZA_MOVE(queue[first]);
        first        = (first + 1) % capacity;
        --count;
        return oldest;
    }

    template <class F>
    void submit(F&& fn)
    {
        if (!qvr::jobs::pool())
        {
            fn();
            return;
        }
        for (;;)
        {
            Write oldest;
            {
                za::LockGuard guard{lock};
                while (count && queue[first].ready())
                    pop().get();
                if (count < capacity)
                {
                    QVR_TRACY_SCOPE(scope, "disk cache submit");
                    queue[(first + count) % capacity] = qvr::jobs::async(ZA_MOVE(fn));
                    ++count;
                    return;
                }
                oldest = pop();
            }
            QVR_TRACY_SCOPE(scope, "disk cache oldest wait");
            const double t0 = Sys_DoubleTime();
            oldest.get();
            if (VR_OnMainThread())
                VR_TimeAdd("disk cache: a write waited for (64 under way)", Sys_DoubleTime() - t0);
        }
    }

    void finish()
    {
        for (;;)
        {
            Write oldest;
            {
                za::LockGuard guard{lock};
                if (!count)
                    return;
                oldest = pop();
            }
            oldest.get();
        }
    }
};
qvr::mem::Process<Writes> writes;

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
qvr::mem::Process<Shipped> shipped;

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
        Counts&         c      = disk.counts[i];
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

// Exercise the real submission path with parallel producers and more jobs than ring slots,
// without writing files or draining another subsystem's pending writes.
bool testWriteQueue()
{
    auto* pool = jobs::pool();
    if (!pool)
        return false;
    constexpr za::SizeT  n = 8 * Writes::capacity;
    za::Atomic<unsigned> visits[n]{};
    Writes               local;
    pool->parallelFor(n,
                      4,
                      [&](za::SizeT first, za::SizeT end)
    {
        for (auto i = first; i < end; ++i)
            local.submit([&, i] { visits[i].fetchAddRelaxed(1); });
    });
    local.finish();
    for (auto& visit : visits)
        if (visit.loadRelaxed() != 1)
            return false;
    return true;
}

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
    auto&         folders = disk.folders[static_cast<int>(p)];
    za::LockGuard folderGuard(folders.lock);
    auto&         prepared = folders.prepared;
    if (za::find(prepared.begin(), prepared.end(), dir) != prepared.end())
        return dir;
    prune(p, kindDir, build);
    {
        QVR_TRACY_SCOPE(tracyScope, "disk cache directories");
        files::createDirectories(dir.cStr());
    }
    (void)sweepTemps(dir); // (a write a killed session never finished)
    prepared.pushBack(dir);
    return dir;
}

bool writeAtomic(const za::String& path, const Part* parts, int count)
{
    const za::String temp = writeTemp(path,
                                      [parts, count](FILE* out)
    {
        bool ok = true;
        for (int i = 0; i < count && ok; i++)
        {
            ok = !parts[i].size || fwrite(parts[i].data, 1, parts[i].size, out) == parts[i].size;
        }
        return ok;
    });
    return !temp.empty() && putInPlace(temp, path);
}

bool putInPlace(const za::String& temp, const za::String& path)
{
    if (!files::rename(temp.cStr(), path.cStr()))
    {
        files::remove(temp.cStr());
        return false;
    }
    return true;
}

za::String writeTemp(const za::String& path, za::FunctionRef<bool(FILE* out)> fill)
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
        return {};
    }
    bool ok = fill(out);
    if (ok)
    {
        const double s0 = Sys_DoubleTime();
        ok              = files::syncFile(out); // (on the disk before the rename: never a short file by the final name)
        disk.syncs.fetchAddRelaxed(1);
        disk.syncUs.fetchAddRelaxed(static_cast<long long>((Sys_DoubleTime() - s0) * 1e6));
    }
    ok = fclose(out) == 0 && ok;
    if (!ok)
    {
        files::remove(tmp.cStr());
        return {};
    }
    return tmp;
}

void discard(const za::String& path)
{
    if (files::remove(path.cStr()))
    {
        Con_DPrintf("disk cache: %s amiss: removed (made again)\n", path.cStr());
    }
}

int sweepTemps(const za::String& dir)
{
    za::Vector<za::String> stale;
    files::forEachEntry(dir.cStr(),
                        [&](const char* name, bool isDirectory)
    {
        const za::SizeT n = ZA_STRLEN(name);
        if (isDirectory || n <= 4 || ZA_STRCMP(name + n - 4, ".tmp") != 0)
        {
            return;
        }
        za::String path = dir + "/" + name;
        if (files::secondsSinceWrite(path.cStr()) > staleTempSeconds)
        {
            stale.pushBack(ZA_MOVE(path));
        }
    });
    int removed = 0;
    for (const za::String& path : stale)
    {
        removed += files::remove(path.cStr()) ? 1 : 0;
    }
    if (removed)
    {
        Con_DPrintf("disk cache: %d unfinished write(s) swept from %s\n", removed, dir.cStr());
    }
    return removed;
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
    Counts& c = disk.counts[static_cast<int>(p)];
    c.hits.fetchAddSeqCst(1);
    c.bytesRead.fetchAddSeqCst(static_cast<long long>(bytes));
    c.readUs.fetchAddSeqCst(static_cast<long long>(seconds * 1e6));
}

void noteMiss(Product p, const char* what)
{
    Counts& c = disk.counts[static_cast<int>(p)];
    c.misses.fetchAddSeqCst(1);
    if (disk.playing.loadRelaxed())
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
    Counts& c = disk.counts[static_cast<int>(p)];
    c.written.fetchAddSeqCst(1);
    c.bytesWritten.fetchAddSeqCst(static_cast<long long>(bytes));
}

void noteRejected(Product p)
{
    disk.counts[static_cast<int>(p)].rejected.fetchAddSeqCst(1);
}

void noteChecked(Product p, bool same, const char* what)
{
    Counts& c = disk.counts[static_cast<int>(p)];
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
    if (!disk.playing.exchangeRelaxed(inPlay) && inPlay)
    {
        flushPacks(false); // (a load's new packed records written on the pool)
        shippedTell(map);  // (the shipped cache's misses of the load, and why)
        for (int i = 0; i < static_cast<int>(Product::Count); i++)
        {
            // (files cut short or damaged, e.g. by a session killed in an older build's write: made again, said once)
            Counts&         c   = disk.counts[i];
            const long long now = c.rejected.loadSeqCst() - c.rejectedTold.loadSeqCst();
            if (now > 0)
            {
                c.rejectedTold.fetchAddSeqCst(now);
                Con_SafePrintf("VR: %lld damaged %s cache file(s) made again\n", now, products[i].kind);
            }
        }
    }
}

bool inPlay()
{
    return disk.playing.loadRelaxed();
}

bool Source::read(void* out, za::SizeT size)
{
    if (size > left_ || fread(out, 1, size, file_) != size)
    {
        return false;
    }
    left_ -= size;
    hash_.add(out, size);
    return true;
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
    const auto take = [&data](Source& from)
    {
        data.resize(from.left());
        return from.read(data.data(), data.size());
    };
    if (!readPieces(p, build, key, ext, magic, a, b, take, what))
    {
        data.clear();
        return false;
    }
    return true;
}

bool readPieces(Product            p,
                const char*        build,
                unsigned long long key,
                const char*        ext,
                const char (&magic)[5],
                unsigned&                           a,
                unsigned&                           b,
                za::FunctionRef<bool(Source& from)> take,
                const char*                         what)
{
    const double t0    = Sys_DoubleTime();
    bool         there = false;
    za::SizeT    bytes = 0;
    const auto   taken = [&take, &bytes](Source& from)
    {
        bytes = from.left();
        return take(from);
    };
    if (!readFile(fileFor(p, build, key, ext), magic, a, b, taken, there))
    {
        if (there)
        {
            noteRejected(p);
            discard(fileFor(p, build, key, ext));
        }
        // (the player's cache has none, or one amiss: the shipped cache's, when it has this very name)
        const za::String ship      = shippedFile(p, build, nameOf(key, ext));
        bool             shipThere = false;
        if (ship.empty())
        {
            noteShippedMiss(p, build);
        }
        if (ship.empty() || !readFile(ship, magic, a, b, taken, shipThere))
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
    noteHit(p, bytes, Sys_DoubleTime() - t0);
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
    disk.counts[static_cast<int>(p)].shippedMissed.fetchAddSeqCst(1);
}

void noteShippedHit(Product p)
{
    disk.counts[static_cast<int>(p)].shippedHits.fetchAddSeqCst(1);
}

int readRgbaAt(const za::String& folder, unsigned long long key, unsigned char* rgba, int width, int height, double& seconds)
{
    const double     t0 = Sys_DoubleTime();
    unsigned         w = 0, h = 0;
    bool             there = false;
    za::Vector<char> data;
    if (!readFile(folder + nameOf(key, "nrm"), normalMagic, w, h, data, there))
    {
        if (there)
        {
            discard(folder + nameOf(key, "nrm"));
        }
        return there ? 3 : 2;
    }
    if (w != static_cast<unsigned>(width) || h != static_cast<unsigned>(height) ||
        data.size() != static_cast<za::SizeT>(width) * height * 4)
    {
        discard(folder + nameOf(key, "nrm"));
        return 3;
    }
    ZA_MEMCPY(rgba, data.data(), data.size());
    seconds = Sys_DoubleTime() - t0;
    return 1;
}

bool peekAt(const za::String& folder, unsigned long long key, const char* ext, const char (&magic)[5], unsigned& a, unsigned& b)
{
    FILE* in = Sys_fopen((folder + nameOf(key, ext)).cStr(), "rb");
    if (!in)
    {
        return false;
    }
    char       m[4];
    unsigned   header[3];
    const bool ok = fread(m, 1, sizeof(m), in) == sizeof(m) && fread(header, 1, sizeof(header), in) == sizeof(header) &&
                    ZA_MEMCMP(m, magic, 4) == 0 && header[0] == version;
    fclose(in);
    if (ok)
    {
        a = header[1];
        b = header[2];
    }
    return ok;
}

bool readAt(const za::String&  folder,
            unsigned long long key,
            const char*        ext,
            const char (&magic)[5],
            unsigned&         a,
            unsigned&         b,
            za::Vector<char>& data)
{
    const za::String path  = folder + nameOf(key, ext);
    bool             there = false;
    if (readFile(path, magic, a, b, data, there))
    {
        return true;
    }
    if (there)
    {
        discard(path);
    }
    return false;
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
    const za::String          path  = fileFor(p, build, key, ext);
    za::Vector<unsigned char> bytes = framedBytes(magic, a, b, data, length);
    writes.submit([p, path, buildName = za::String{build}, bytes = ZA_MOVE(bytes)]
    {
        QVR_TRACY_SCOPE(tracyScope, "disk cache write async");
        (void)prepare(p, buildName.cStr());
        const Part part{bytes.data(), bytes.size()};
        if (writeAtomic(path, &part, 1))
        {
            noteWrite(p, bytes.size());
        }
    });
}

void forget(Product p, const char* build, unsigned long long key, const char* ext)
{
    (void)files::remove(fileFor(p, build, key, ext).cStr());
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
        const Counts&      c     = disk.counts[i];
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
    Con_Printf("  synced to disk this session: %lld files, %.1f ms (on the writers' threads)\n",
               disk.syncs.loadRelaxed(),
               static_cast<double>(disk.syncUs.loadRelaxed()) / 1000.0);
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
               disk.loads.count,
               disk.loads.ms,
               disk.loads.worstMs);
}

} // namespace qvr::diskcache

using qvr::diskcache::Product;

extern "C" int VR_NormalCacheMode(void)
{
    return qvr::diskcache::modeOf(Product::NormalMaps) != 0;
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
    ++disk.loads.count;
    disk.loads.ms += ms;
    disk.loads.worstMs = ms > disk.loads.worstMs ? ms : disk.loads.worstMs;
    Con_DPrintf("model loaded in play: %s, %.1f ms\n", name, ms);
}

// The files still being written finished (VR_ServerShutdown, before the pool goes).
extern "C" void VR_TexCacheFinishWrites(void)
{
    writes.finish();
    qvr::diskcache::closePacks(); // (the packed products' new records)
}

// vr_disk_cache_test (questcache, 2026-12-18): the framed files in a private test folder: a file read back
// the same, an older layout's (no hash) still read, each kind of damage a killed or interrupted write leaves (cut in
// its data, cut to its header, empty, its data or hash changed, another file) refused, never handed on, and written
// again read back; an hour-old unfinished write swept, a young one kept. Ends on "disk_cache_test: N passed, M failed".
extern "C" void VR_DiskCacheTest_f(void)
{
    constexpr const char* testName = "disk_cache_test";
    constexpr char        magic[5] = "QVRT";
    qvr::testkit::Tally   tally;
    auto                  check = [&](bool ok, const char* what)
    {
        Con_Printf("%s: %s: %s\n", testName, ok ? "PASS" : "FAIL", what);
        tally.check(ok);
    };
    // Other instances may corrupt, sweep and remove their own fixtures under the same cache root.
    const za::String dir = qvr::files::createUniqueDirectory(qvr::diskcache::root(), "cachetest");
    if (dir.empty())
    {
        check(false, "create a private cache test directory");
        tally.verdict(testName);
        return;
    }
    const za::String path = dir + "/0000000000000001.tst";
    za::Vector<char> want;
    want.resize(5000);
    for (za::SizeT i = 0; i < want.size(); i++)
    {
        want[i] = static_cast<char>((i * 31u + 7u) & 0xffu);
    }
    const za::Vector<unsigned char> good = framedBytes(magic, 3u, 4u, want.data(), want.size());
    auto                            put  = [&](const void* bytes, za::SizeT n)
    {
        const qvr::diskcache::Part part{bytes, n};
        return qvr::diskcache::writeAtomic(path, &part, 1);
    };
    auto readBack = [&](bool& there)
    {
        unsigned         a = 0, b = 0;
        za::Vector<char> data;
        const bool       ok = readFile(path, magic, a, b, data, there);
        return ok && a == 3u && b == 4u && data.size() == want.size() &&
               ZA_MEMCMP(data.data(), want.data(), want.size()) == 0;
    };
    bool there = false;
    check(put(good.data(), good.size()) && readBack(there), "a file read back the same");
    check(!qvr::diskcache::putInPlace(path + ".missing.tmp", path) && readBack(there),
          "a failed replacement leaves the original file readable");

    // the older layout (version 1, no hash: the shipped cache's, a file from before): read as before
    za::Vector<unsigned char> plain = good;
    plain.resize(good.size() - 8);
    const unsigned v1 = versionPlain;
    ZA_MEMCPY(plain.data() + 4, &v1, sizeof(v1));
    check(put(plain.data(), plain.size()) && readBack(there), "the older layout (no hash) read");

    struct Damage
    {
        const char* name;
        za::SizeT   keep;  // bytes kept (the rest cut)
        za::SizeT   flip;  // a byte changed at this offset (past the end: none)
        bool        other; // another file's bytes
    };
    const za::SizeT head    = 16;
    const Damage    cases[] = {
        {"cut in its data", head + 2000, ~za::SizeT{0}, false},
        {"cut to its header", head, ~za::SizeT{0}, false},
        {"cut in its header", 7, ~za::SizeT{0}, false},
        {"empty", 0, ~za::SizeT{0}, false},
        {"a byte of its data changed", good.size(), head + 1234, false},
        {"its hash changed", good.size(), good.size() - 3, false},
        {"its caller's number changed", good.size(), 9, false},
        {"another file in its place", good.size(), ~za::SizeT{0}, true},
    };
    for (const Damage& d : cases)
    {
        za::Vector<unsigned char> bad = good;
        if (d.other)
        {
            for (za::SizeT i = 0; i < bad.size(); i++)
            {
                bad[i] = static_cast<unsigned char>(i * 13u);
            }
        }
        bad.resize(d.keep);
        if (d.flip < bad.size())
        {
            bad[d.flip] = static_cast<unsigned char>(bad[d.flip] ^ 0x41);
        }
        const bool       written = put(bad.data(), bad.size());
        unsigned         a = 0, b = 0;
        za::Vector<char> data;
        const bool       read = readFile(path, magic, a, b, data, there);
        check(written && there && !read && data.empty(), va("%s: refused", d.name));
        bool again = false;
        check(put(good.data(), good.size()) && readBack(again), va("%s: written again, read back", d.name));
    }

    // a killed write's temp file: swept when an hour old; a young one (another copy's write under way) kept
    const za::String oldTemp   = path + ".1.test.tmp";
    const za::String youngTemp = path + ".2.test.tmp";
    const bool made = put(good.data(), 10) && qvr::files::rename(path.cStr(), oldTemp.cStr()) && put(good.data(), 10) &&
                      qvr::files::rename(path.cStr(), youngTemp.cStr()) &&
                      qvr::files::setLastWriteTime(oldTemp.cStr(), qvr::files::stampSecondsAgo(3600.0));
    const int  swept = qvr::diskcache::sweepTemps(dir);
    check(made && swept == 1 && !qvr::files::exists(oldTemp.cStr()) && qvr::files::exists(youngTemp.cStr()),
          "an hour-old unfinished write swept, a young one kept");
    // A second test sharing this cache root must be able to clean up without disturbing the first.
    const za::String other = qvr::files::createUniqueDirectory(qvr::diskcache::root(), "cachetest");
    check(!other.empty() && other != dir && qvr::files::isDirectory(other.cStr()) &&
              qvr::files::removeAll(other.cStr()) && qvr::files::exists(youngTemp.cStr()),
          "cleaning up a second test leaves this test's files intact");
    qvr::files::removeAll(dir.cStr());
    tally.verdict(testName);
}
