// vr_diskcache.hpp -- the derived-data cache (docs/vr-port/CACHES.md): work the loads would redo every session, kept on
// disk under one root shared by every game folder, `<cache root>/<product>/<build>/<file>`:
// - <cache root>: vr_cache_dir when set (tests: an empty folder is a first-ever session), else `<base>/cache` (the last
//   base directory's, beside the map index's files). The files' names are hashes of everything their maker reads, so
//   one root serves every game (id1's grunt read through hipnotic is the same file). Nothing in it is ever committed.
// - <product>: one folder per kind of work (Product below), each with its own verify setting (0 off, 1 read and write,
//   2 made anyway and compared with the file).
// - the shipped cache: read-only files made at release time for Quake VR's own maps (`quakevr/cache_shipped`, its
//   index.txt naming them by the same `<kind>/<build>/<key>.<ext>`), read where the player's cache has no file
//   (vr_cache_shipped; CACHES.md, "The shipped cache"). Never written nor pruned.
// - <build>: the maker's own version (a constant its owner bumps when the maker changes: a changed maker never reads an
//   old file; a new build of the same maker keeps them). Made once a session at its first use; the product's other
//   builds' folders are removed then, and its oldest files past its budget.
// Files are written beside their place and renamed (writeAtomic: another copy of the game never reads half a file).
// The counts (hits, misses, files written, checks) per product: vr_cache_info. A miss while playing (not in a load) is
// printed with developer 1 ("cache miss in play"), so first uses the loads didn't prepare show.

#pragma once

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"

#include "q_filefwd.h" // FILE without <stdio.h>

namespace qvr::diskcache
{

enum class Product : int
{
    NormalMaps,   // skins' normal maps (vr_normalmaps.cpp; vr_normalmap_cache)
    GunPieces,    // guns' convex pieces (vr_box3d.cpp gunPieces; vr_gun_pieces_cache)
    Hulls,        // the world's compiled trees (vr_hull.cpp; vr_hull_cache)
    AO,           // the models' own occlusion bakes (vr_ao.cpp; vr_ao_cache)
    Dequant,      // .mdl poses dequantised (vr_mdldequant.cpp; vr_mdl_dequant_cache)
    Rigs,         // the monsters' ragdoll rigs (vr_ragdoll.cpp; vr_ragdoll_rig_cache)
    ReliefMaps,   // derived weapons' relief maps (vr_skinrelief.cpp; vr_normalmap_cache): their own folder, as a
                  // product keeps one build (sharing normalmaps/, each removed the other's files every session)
    LightGrid,    // big maps' model light grids (vr_ambient.cpp; always on)
    NavMesh,      // the maps' navmeshes, one per monster size class (vr_nav.cpp; vr_nav_cache)
    SkinEdges,    // .mdl skins' edge texels (vr_skinedge.cpp; vr_model_cache; packed)
    GatePictures, // the places the hub's gate leads to (vr_gatepicture.cpp; always on)
    Count
};

// The cache's root (vr_cache_dir, else `<base>/cache`).
[[nodiscard]] za::String root();

// Its folder's name under the root ("normalmaps").
[[nodiscard]] const char* kindOf(Product p);

// `<cache root>/<kind>/<build>`, nothing made (a read's).
[[nodiscard]] za::String folderOf(Product p, const char* build);

// The same folder made ready for writing (once a session per root and build, any thread: the other builds' folders
// removed, the oldest files past the product's budget, the folder made).
[[nodiscard]] za::String prepare(Product p, const char* build);

// A piece of a file's bytes (writeAtomic).
struct Part
{
    const void* data;
    za::SizeT   size;
};

// `parts` (in order) written beside `path` (`<path>.<stamp>.<n>.tmp`), made durable (files::syncFile) and renamed into
// place; false: not written (nothing left behind). A process killed meanwhile leaves its temp file: sweepTemps.
bool writeAtomic(const za::String& path, const Part* parts, int count);

// Its two halves, for a file whose bytes are not in memory: `fill` writes them to the temp file beside `path`, made
// durable (its name; "": not written, nothing left behind), and it is renamed into place (false: removed).
[[nodiscard]] za::String writeTemp(const za::String& path, za::FunctionRef<bool(FILE* out)> fill);
bool                     putInPlace(const za::String& temp, const za::String& path);

// The temp files of writes that never finished (`*.tmp` in `dir`, older than 10 minutes: another copy of the game
// may be writing a younger one) removed; how many. prepare sweeps its build's folder, the program cache its own.
int sweepTemps(const za::String& dir);

// A file of the player's cache found amiss (cut short, damaged, another layout) removed, so that the next start
// doesn't refuse it again when its product writes no new one (a quick tree, below its bar): never the shipped cache's.
void discard(const za::String& path);

// The product's setting: 0 off, 1 read and write, 2 made anyway and compared.
[[nodiscard]] int modeOf(Product p);

// Counts (any thread). `what`: a name for the miss's line (a model's), or null.
void noteHit(Product p, za::SizeT bytes, double seconds);
void noteMiss(Product p, const char* what);
void noteWrite(Product p, za::SizeT bytes);
void noteRejected(Product p); // a file there but amiss (made again and written over)
void noteChecked(Product p, bool same, const char* what);
void noteShippedHit(Product p); // (with noteHit) the hit's file was the shipped cache's
// (with a miss) the shipped cache had no file for it, asked for with `build`: said, with why, at the load's end
void noteShippedMiss(Product p, const char* build);

// The shipped cache's file named `<kind>/<build><name>` (name `/<key>.<ext>`, the player's cache's), or "" (none, or
// vr_cache_shipped 0). The main thread (its first call reads the index). read() looks there by itself.
[[nodiscard]] za::String shippedFileOf(Product p, const char* build, const char* name);

// The main thread, each frame (VR_HostFrameEnd): whether a map is in play (signed on, not loading): misses from now on
// are "in play". `map`: the map in play (at a load's end the shipped cache's misses for it are said, and why).
void               setInPlay(bool inPlay, const char* map = "");
[[nodiscard]] bool inPlay();

// FNV-1a, 64 bits (the keys' and the builds' hash): `h` 14695981039346656037 to start.
[[nodiscard]] inline unsigned long long fnv(unsigned long long h, const void* p, za::SizeT n)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(p);
    for (za::SizeT i = 0; i < n; i++)
    {
        // NOLINTNEXTLINE(clang-analyzer-core.UndefinedBinaryOperatorResult): hashes bytes the caller filled (the analyzer loses them through the cast)
        h = (h ^ bytes[i]) * 1099511628211ull;
    }
    return h;
}

constexpr unsigned long long fnvStart = 14695981039346656037ull;

// A key's hash of a large buffer (a skin's texels: FNV-1a's one multiply a byte took 38 ms of vrtesthall's load for
// its 345 skins' normal maps): four lanes of xxHash64's round over 8-byte words, ~10x faster, then FNV-1a of the lanes,
// the tail and the length. Another hash than fnv's: a key moved to it is a new key (its product's build bumped).
// In pieces (a file read a part at a time: Source): the hash of all the bytes added, however they were cut up.
class WideHash
{
public:
    explicit WideHash(unsigned long long h) : start_{h}, lanes_{h + p1 + p2, h + p2, h, h - p1}
    {
    }

    void add(const void* p, za::SizeT n)
    {
        const unsigned char* bytes = static_cast<const unsigned char*>(p);
        const za::SizeT      had   = size_ % sizeof(tail_);
        size_ += n;
        if (had != 0)
        {
            const za::SizeT more = n < sizeof(tail_) - had ? n : sizeof(tail_) - had;
            ZA_MEMCPY(tail_ + had, bytes, more);
            bytes += more;
            n -= more;
            if (had + more < sizeof(tail_))
            {
                return;
            }
            rounds(tail_, 1);
        }
        rounds(bytes, n / sizeof(tail_));
        if (const za::SizeT rest = n % sizeof(tail_); rest != 0)
        {
            ZA_MEMCPY(tail_, bytes + (n - rest), rest);
        }
    }
    [[nodiscard]] unsigned long long value() const
    {
        unsigned long long h = fnv(start_, lanes_, sizeof(lanes_));
        h                    = fnv(h, tail_, size_ % sizeof(tail_));
        return fnv(h, &size_, sizeof(size_));
    }

private:
    static constexpr unsigned long long p1 = 0x9E3779B185EBCA87ull, p2 = 0xC2B2AE3D27D4EB4Full;

    void rounds(const unsigned char* bytes, za::SizeT count)
    {
        unsigned long long lanes[4] = {lanes_[0], lanes_[1], lanes_[2], lanes_[3]}; // (in registers)
        for (za::SizeT i = 0; i < count; i++, bytes += 32)
        {
            for (int k = 0; k < 4; k++)
            {
                unsigned long long w;
                ZA_MEMCPY(&w, bytes + 8 * k, 8);
                lanes[k] += w * p2;
                lanes[k] = (lanes[k] << 31) | (lanes[k] >> 33);
                lanes[k] *= p1;
            }
        }
        ZA_MEMCPY(lanes_, lanes, sizeof(lanes_));
    }

    unsigned long long start_;
    unsigned long long lanes_[4];
    unsigned char      tail_[32]{}; // the bytes of the round under way (size_ % 32 of them)
    za::SizeT          size_{0};
};

[[nodiscard]] inline unsigned long long wideHash(unsigned long long h, const void* p, za::SizeT n)
{
    WideHash hash{h};
    hash.add(p, n);
    return hash.value();
}

// The file of `key` (`<folder>/<key 16 hex>.<ext>`): 4 bytes of magic, the layout's version, two numbers of the
// caller's, then the data. read: its two numbers and its data, or false (none, another version, short); a hit or a
// miss is counted (no file in the player's cache, or one amiss: the shipped cache's, when it has one). write: on the
// pool (its folder made here), counted when written.
[[nodiscard]] bool read(
    Product            p,
    const char*        build,
    unsigned long long key,
    const char*        ext,
    const char (&magic)[5],
    unsigned&         a,
    unsigned&         b,
    za::Vector<char>& data,
    const char*       what = nullptr);
// The same file read in pieces, straight to where its data goes (one too large to be in memory twice): `take` is called
// with its numbers in `a` and `b` and reads all of `from`; false from it: not the file wanted. Its bytes' hash is
// checked after it, and a file amiss may be followed by the shipped cache's: `take` starts anew each time it is called,
// and what it filled counts only when readPieces returns true.
class Source
{
public:
    Source(FILE* file, za::SizeT size, unsigned long long hash) : file_{file}, left_{size}, hash_{hash}
    {
    }
    [[nodiscard]] bool      read(void* out, za::SizeT size); // the next `size` bytes; false: not that many
    [[nodiscard]] za::SizeT left() const
    {
        return left_;
    }
    [[nodiscard]] unsigned long long hash() const
    {
        return hash_.value();
    }

private:
    FILE*     file_;
    za::SizeT left_;
    WideHash  hash_;
};
[[nodiscard]] bool readPieces(
    Product            p,
    const char*        build,
    unsigned long long key,
    const char*        ext,
    const char (&magic)[5],
    unsigned&                           a,
    unsigned&                           b,
    za::FunctionRef<bool(Source& from)> take,
    const char*                         what = nullptr);
void write(Product            p,
           const char*        build,
           unsigned long long key,
           const char*        ext,
           const char (&magic)[5],
           unsigned    a,
           unsigned    b,
           const void* data,
           za::SizeT   length);
// Any thread: the player's file of `key` removed, if there (one about to be written anew).
void forget(Product p, const char* build, unsigned long long key, const char* ext);
// Any thread (a skin's normal map job, vr_normalmaps.cpp VR_SkinNormalsPost): the RGBA file of `key` in `folder`
// (folderOf's, taken on the main thread) read into `rgba` (width x height x 4): 1 read, 2 none, 3 there but amiss.
// Counts nothing and reads no cvar: the main thread notes what it found (noteRgbaRead) at the job's join.
[[nodiscard]] int readRgbaAt(const za::String&  folder,
                             unsigned long long key,
                             unsigned char*     rgba,
                             int                width,
                             int                height,
                             double&            seconds);
// Any thread: the player's file of `key` in `folder` (folderOf's), its two numbers alone (peekAt) or with its data
// (readAt; one amiss is removed). Counts nothing; never the shipped cache's.
[[nodiscard]] bool peekAt(const za::String&  folder,
                          unsigned long long key,
                          const char*        ext,
                          const char (&magic)[5],
                          unsigned& a,
                          unsigned& b);
[[nodiscard]] bool readAt(const za::String&  folder,
                          unsigned long long key,
                          const char*        ext,
                          const char (&magic)[5],
                          unsigned&         a,
                          unsigned&         b,
                          za::Vector<char>& data);
void noteRgbaRead(Product p, int status, za::SizeT bytes, double seconds, const char* what); // main thread
// Whether that file is there (no read; the warm-up's and the loads' look-ahead).
[[nodiscard]] bool has(Product p, const char* build, unsigned long long key, const char* ext);

// Packed products (vr_diskpack.cpp; CACHES.md, "Packs"): a product with many small records a load keeps them in a few
// pack files a build, opened once a session, not a file each. readPacked: the record of `key` and `magic` (its two
// numbers and data), or false (none, or damaged: counted as a miss); `looseExt`: an older loose file of that extension
// (diskcache::read) is read when the packs have none, and moved into them. writePacked: kept in memory, written as a
// new pack file on the pool when a map's load ends (flushPacks), past 32 MB, or at shutdown (closePacks). Any thread.
// Custom formats can probe before trying their own loose files and account for hits only after validation.
// A nonempty loose path on write is removed only after the new segment has been published.
[[nodiscard]] bool lookupPacked(
    Product            p,
    const char*        build,
    unsigned long long key,
    const char (&magic)[5],
    unsigned&         a,
    unsigned&         b,
    za::Vector<char>& data);
[[nodiscard]] bool readPacked(
    Product            p,
    const char*        build,
    unsigned long long key,
    const char (&magic)[5],
    unsigned&         a,
    unsigned&         b,
    za::Vector<char>& data,
    const char*       looseExt = nullptr,
    const char*       what     = nullptr);
void                             writePacked(Product            p,
                                             const char*        build,
                                             unsigned long long key,
                                             const char (&magic)[5],
                                             unsigned    a,
                                             unsigned    b,
                                             const void* data,
                                             za::SizeT   length,
                                             za::String  loose = {});
void flushPacks(bool wait);                           // the new records written (wait: and finished)
void closePacks();                                    // shutdown: written, finished and closed
void packsInfo();                                     // vr_cache_info's lines for the open packs
void clearPacked(Product p);                          // its packs closed and its folder removed (vr_model_cache_clear)
[[nodiscard]] unsigned long long budgetOf(Product p); // bytes kept in its build's folder (0: no limit)

// A build folder's name from a product's version numbers (FNV-1a of them, 16 hex digits).
[[nodiscard]] za::String buildOf(const unsigned* parts, za::SizeT count);

// vr_cache_info: each product's build, setting, this session's counts and its files on disk.
void info_f();

} // namespace qvr::diskcache
