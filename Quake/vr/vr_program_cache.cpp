#include "vr_program_cache.hpp"
#include "vr_tracy.h"
#include "vr_device.hpp"
#include "vr_diskcache.hpp"
#include "vr_files.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_testkit.hpp"
#include "vr_api_fs.h"
#include "vr_api_runtime.h"
#include "vr_api_content.h"
#include "cvars/vr_cvars_misc_p.hpp"
#include "sys.h"
#include "common.h"
#include "console.h"
#include <stdio.h>
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/AtomicMutex.hpp"
#include "Zancle/Concurrency/LockGuard.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

// The GL programs' binaries (vr_api.h VR_ProgCache*; gl_shaders.c; QUEST_OPTIMISATIONS.md, C4d): the Quest's Adreno
// compiles the start's ~120 programs in ~51 s at every start (its EGL blob cache keeps nothing: no shaders_cache file
// in the app's cache folder); the driver gives each one back (glProgramBinary) from one pack file per driver identity
// (vendor, renderer, version: another driver, or an update of it, never reads it). The pack holds every set of the last
// sessions (up to 128 MB) and a session uses one: only the programs' heads are read at the start and kept, a program's
// binary is read from its place in the file when it is asked for (its hash checked there), and a write of the pack
// copies the others from the old file. A program's key hashes the very text the driver compiles (VR_GLShaderHash: the
// ES rewrite and its switches included). Pack: "QVPB", its layout's version, the count, the session's number (version
// 2), then each program's key (8 bytes), format, length, the last session that used it (version 2) and binary. Main
// thread only (GL). Several shader sets live side by side (2026-11-17, his adb session: safe mode on and off,
// vr_shadow_dlights, MSAA each a set of ~120 programs, 45-75 s to compile on the Quest 3): a program is dropped only
// when no session used it for progKeepSessions sessions, or the oldest first past progMaxBytes (a version 1 pack is
// read: its programs as last used by the session before). (From harness4's stash: on the PC it saved nothing, 273 vs
// 296 ms, so it was off there by default. startupcache, 2026-12-06: on there too, as 1.2.0's Intel players wait ~100 s
// for the set at every start (ROUND26 "startupcache"), except under -glescompat and GL safe mode; never where the
// driver has no binary format.) Not keyed by the build: a program has no state from the engine but its text (no
// glBindAttribLocation, no transform feedback, no separable programs), which the key hashes; so an update compiles only
// the shaders it changed. Other drivers' packs: the newest progKeepPacks kept (a laptop's two GPUs, a driver rolled
// back), the rest go when a new driver's pack is made (a driver update).
namespace
{

// Version 3 (questcache, 2026-12-18): each program's head carries its hash (8 bytes after the session: wideHash of its
// key, format, length and binary), checked when its binary is read: a program whose bytes changed on disk is dropped there
// (made from its sources), never handed to the driver (an Adreno given a damaged binary may accept it and crash drawing).
constexpr char      progMagic[4]     = {'Q', 'V', 'P', 'B'};
constexpr unsigned  progVersion      = 3;
constexpr unsigned  progKeepSessions = 24;                        // a set unused this many sessions goes
constexpr za::SizeT progMaxBytes  = za::SizeT{128} * 1024 * 1024; // the pack's binaries at most (the oldest go first)
constexpr za::SizeT progKeepPacks = 3;                            // other drivers' packs kept (the newest)

struct ProgEntry
{
    unsigned long long key;
    unsigned           format;
    unsigned           length;  // its binary's
    unsigned           session; // the last session that used it
    unsigned long long hash;    // progHash (version 3's check)
    bool               used;    // asked for, or made, this session
    long long          at;      // its binary's place in the pack's file (-1: not there)
    za::Vector<char>   data;    // its binary, made this session and not in the file yet; else empty
};

struct ProgCache
{
    // `entries`, `file`, `damaged` and the pack's file itself: the main thread's and the write's (progWriteJob)
    za::AtomicMutex       lock;
    za::Vector<ProgEntry> entries;
    qvr::files::Identity  file; // the file `at` counts in (another copy of the game may have written it anew since)
    int                   damaged = 0; // programs dropped for their bytes, not told yet (progTell)
    za::Atomic<bool>      writeFailed{false};
    za::Vector<char>      given;        // the binary VR_ProgCacheFind gave last (good until the next)
    unsigned long long    driver   = 0; // the pack's driver identity (its file's name)
    unsigned              session  = 1; // this session's number (the pack's, plus one)
    bool                  loaded   = false;
    bool                  batch    = false; // inside GL_CreateShaders: written at its end
    bool                  dirty    = false;
    const char*           loadNote = ""; // the pack's read, for the start-up trace (VR_StepNote)
    int  hits = 0, misses = 0;           // this batch's programs given back / not in the pack (VR_ProgCacheEnd's note)
    int  rejects   = 0;                  // this batch's binaries the driver refused (counted in misses: compiled)
    bool noFormats = false;              // the driver has no binary format (GL_NUM_PROGRAM_BINARY_FORMATS 0): off
    // One writer per device. A second pack waits for the previous rename. (Last: ended before the rest goes.)
    qvr::jobs::Future<void> writing;
};
qvr::mem::Device<ProgCache> progCache;

za::String progDir()
{
    return qvr::diskcache::root() + "/programs";
}

za::String progPath(unsigned long long driver)
{
    char name[48];
    q_snprintf(name, sizeof(name), "/programs/%016llx.bin", driver);
    return qvr::diskcache::root() + name;
}

bool progIsPackName(const char* name)
{
    const za::SizeT n = ZA_STRLEN(name);
    return n > 4 && ZA_STRCMP(name + n - 4, ".bin") == 0;
}

// A program's hash in the pack (version 3): its key, format, length and binary.
unsigned long long progHash(const ProgEntry& e, const char* binary)
{
    unsigned long long h = qvr::diskcache::fnv(qvr::diskcache::fnvStart, &e.key, sizeof(e.key));
    h                    = qvr::diskcache::fnv(h, &e.format, sizeof(e.format));
    h                    = qvr::diskcache::fnv(h, &e.length, sizeof(e.length));
    return qvr::diskcache::wideHash(h, binary, e.length);
}

// The binary of `e` at its place in the pack's file; false: not there, or its bytes changed.
bool progReadAt(FILE* in, const ProgEntry& e, za::Vector<char>& out)
{
    out.resize(e.length);
    return e.at >= 0 && Sys_fseek(in, e.at, SEEK_SET) == 0 && fread(out.data(), 1, e.length, in) == e.length &&
           progHash(e, out.data()) == e.hash;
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
    q_snprintf(mine, sizeof(mine), "%016llx.bin", progCache.driver);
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

// The programs' heads in a pack's file, each with its binary's place there; what the read says of it, or null (none of it
// is a pack's). `damaged`: 1 if it is cut short. `current`: this layout (an older one's binaries are read for their hashes).
struct ProgHeads
{
    za::Vector<ProgEntry> entries;
    unsigned              session = 0;
    int                   damaged = 0;
    bool                  current = false;
    const char*           note    = "";
};
ProgHeads progReadHeads(FILE* in)
{
    ProgHeads out;
    Sys_fseek(in, 0, SEEK_END);
    const long long size = static_cast<long long>(Sys_ftell(in));
    Sys_fseek(in, 0, SEEK_SET);
    char     magic[4];
    unsigned header[2]; // the layout's version, the count
    if (fread(magic, 1, 4, in) != 4 || fread(header, 1, 8, in) != 8 || ZA_MEMCMP(magic, progMagic, 4) != 0)
    {
        out.note = "the pack is not one (cut short or damaged): every program made again";
        return out;
    }
    if (header[0] < 1 || header[0] > progVersion)
    {
        out.note = "the pack is another layout (a newer game's, or damaged): every program made again";
        return out;
    }
    const bool stamped = header[0] >= 2; // version 2: the session's number, and each program's last session
    out.current        = header[0] >= 3; // version 3: each program's hash
    if (stamped && fread(&out.session, 1, 4, in) != 4)
    {
        out.note = "the pack is not one (cut short or damaged): every program made again";
        return out;
    }
    out.note              = stamped ? "read" : "read (version 1: its programs kept as the last session's)";
    long long        at   = stamped ? 16 : 12;
    const long long  head = out.current ? 28 : stamped ? 20 : 16;
    za::Vector<char> binary;
    for (unsigned i = 0; i < header[1]; i++)
    {
        ProgEntry e{};
        e.session = out.session;
        const bool ok = Sys_fseek(in, at, SEEK_SET) == 0 && fread(&e.key, 1, 8, in) == 8 &&
                        fread(&e.format, 1, 4, in) == 4 && fread(&e.length, 1, 4, in) == 4 &&
                        (!stamped || fread(&e.session, 1, 4, in) == 4) && (!out.current || fread(&e.hash, 1, 8, in) == 8);
        e.at = at + head;
        if (!ok || e.length > size - e.at)
        {
            out.damaged = 1; // (cut short: the rest made again)
            break;
        }
        at = e.at + e.length;
        if (!out.current)
        {
            binary.resize(e.length);
            if (fread(binary.data(), 1, e.length, in) != e.length)
            {
                out.damaged = 1;
                break;
            }
            e.hash = progHash(e, binary.data());
        }
        out.entries.pushBack(static_cast<ProgEntry&&>(e));
    }
    return out;
}

// `list`'s places made the ones of `in`, when it is not the file they count in (another copy of the game wrote the pack
// since): the same program's by its key and hash.
void progPlaces(FILE* in, qvr::files::Identity& file, za::Vector<ProgEntry>& list)
{
    qvr::files::Identity now;
    if (!qvr::files::identity(in, now) || now == file)
    {
        return;
    }
    file                  = now;
    const ProgHeads heads = progReadHeads(in);
    for (ProgEntry& e : list)
    {
        e.at = -1;
        for (const ProgEntry& h : heads.entries)
        {
            if (h.key == e.key && h.hash == e.hash)
            {
                e.at = h.at;
                break;
            }
        }
    }
}

void progLoad()
{
    za::LockGuard guard(progCache.lock);
    progCache.entries.clear();
    progCache.session = 1;
    progCache.file    = {};
    FILE* in          = Sys_fopen(progPath(progCache.driver).cStr(), "rb");
    if (!in)
    {
        progCache.loadNote = "no pack for this driver yet (the first start, a new driver or a cleared cache)";
        return;
    }
    (void)qvr::files::identity(in, progCache.file);
    ProgHeads heads = progReadHeads(in);
    fclose(in);
    progCache.entries  = static_cast<za::Vector<ProgEntry>&&>(heads.entries);
    progCache.session  = heads.session + 1;
    progCache.loadNote = heads.damaged ? "read, cut short (the rest made again from their sources)" : heads.note;
    progCache.damaged += heads.damaged;
    // (an older layout written again as this one, with its hashes, at the set's end)
    progCache.dirty = heads.damaged || (!heads.current && !progCache.entries.empty());
}

// The programs whose bytes were amiss, said (the main thread; the write finds some too).
void progTell()
{
    int damaged = 0;
    {
        za::LockGuard guard(progCache.lock);
        damaged           = progCache.damaged;
        progCache.damaged = 0;
    }
    if (damaged)
    {
        Con_SafePrintf("vr_program_cache: %d damaged program(s) in %s dropped: made again from their sources\n",
                       damaged,
                       progPath(progCache.driver).cStr());
    }
}

// The programs kept: those used in the last progKeepSessions sessions (each shader set a session used: safe mode on
// and off, the lite forms, MSAA), then the most recently used first up to progMaxBytes. Returns how many went (locked
// by the caller).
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
        total += e.length;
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
        total -= kept[oldest].length;
        kept.erase(kept.begin() + oldest);
        dropped++;
    }
    progCache.entries = static_cast<za::Vector<ProgEntry>&&>(kept);
    return dropped;
}

// The pack written anew on the game's pool (up to 128 MB: a program made in play, or a queued set's every-10-s save,
// waited for it on the main thread): `list` in order, a program made this session from its bytes, the others copied
// from the old file (one whose bytes changed there is left out). The new file is put in place and the entries' places
// made its own in one step for the main thread (the lock); a write that fails leaves both as they were.
void progWriteJob(const za::String& path, za::Vector<ProgEntry>& list, qvr::files::Identity file, unsigned session)
{
    QVR_TRACY_SCOPE(tracyScope, "program pack write async");
    qvr::files::createDirectories(progDir().cStr()); // (thread-safe: the map installer's workers call it)
    int        damaged = 0;
    const auto fill    = [&](FILE* out)
    {
        FILE* old = Sys_fopen(path.cStr(), "rb");
        if (!old && qvr::files::exists(path.cStr()))
        {
            return false; // (there but not to be opened now, a scanner's lock: kept, never replaced without its programs)
        }
        if (old)
        {
            progPlaces(old, file, list);
        }
        unsigned       count     = 0;
        const unsigned header[3] = {progVersion, count, session};
        bool      ok = fwrite(progMagic, 1, 4, out) == 4 && fwrite(header, 1, sizeof(header), out) == sizeof(header);
        long long at = 16;
        za::Vector<char> copied;
        for (ProgEntry& e : list)
        {
            const bool made = !e.data.empty();
            if (!made && (!old || !progReadAt(old, e, copied)))
            {
                damaged++;
                e.at = -1;
                continue;
            }
            const za::Vector<char>& binary = made ? e.data : copied;
            ok   = ok && fwrite(&e.key, 1, 8, out) == 8 && fwrite(&e.format, 1, 4, out) == 4 &&
                   fwrite(&e.length, 1, 4, out) == 4 && fwrite(&e.session, 1, 4, out) == 4 &&
                   fwrite(&e.hash, 1, 8, out) == 8 && fwrite(binary.data(), 1, e.length, out) == e.length;
            e.at = at + 28;
            at   = e.at + e.length;
            count++;
        }
        if (old)
        {
            fclose(old); // (before the new one takes its name: Windows)
        }
        return ok && Sys_fseek(out, 8, SEEK_SET) == 0 && fwrite(&count, 1, 4, out) == 4;
    };
    const za::String temp = qvr::diskcache::writeTemp(path, fill);
    za::LockGuard    guard(progCache.lock);
    progCache.damaged += damaged;
    if (temp.empty() || !qvr::diskcache::putInPlace(temp, path))
    {
        progCache.writeFailed.storeSeqCst(true);
        return;
    }
    if (FILE* in = Sys_fopen(path.cStr(), "rb"))
    {
        (void)qvr::files::identity(in, progCache.file);
        fclose(in);
    }
    za::SizeT next = 0; // (the lists are in the same order: the main thread drops programs, or adds them at the end)
    for (ProgEntry& e : progCache.entries)
    {
        za::SizeT k = next;
        while (k < list.size() && (list[k].key != e.key || list[k].hash != e.hash))
        {
            k++;
        }
        e.at = k < list.size() ? list[k].at : -1;
        if (k < list.size())
        {
            next = k + 1;
            qvr::mem::release(e.data);
        }
    }
}

void progWrite()
{
    const za::String path = progPath(progCache.driver);
    if (progCache.writeFailed.exchangeSeqCst(false))
    {
        Con_DPrintf("vr_program_cache: %s not written (the last time)\n", path.cStr());
    }
    progCache.writing.wait(); // (the last pack's write done first)
    za::Vector<ProgEntry> list;
    qvr::files::Identity  file;
    {
        za::LockGuard guard(progCache.lock);
        progPrune();
        list = progCache.entries; // (a copy: the main thread changes them meanwhile)
        file = progCache.file;
    }
    for (ProgEntry& e : list)
    {
        e.session = e.used ? progCache.session : e.session;
    }
    progCache.writing = qvr::jobs::async([path, list = ZA_MOVE(list), file, session = progCache.session]() mutable
    { progWriteJob(path, list, file, session); });
    progCache.dirty   = false;
}

// (Locked by the caller, as the two below.)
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

// The binaries in memory (those made this session, until they are written).
za::SizeT progHeld()
{
    za::SizeT bytes = 0;
    for (const ProgEntry& e : progCache.entries)
    {
        bytes += qvr::mem::heldBytes(e.data);
    }
    return bytes;
}

void progDrop(const ProgEntry* e)
{
    progCache.entries.erase(progCache.entries.begin() + (e - progCache.entries.data()));
    progCache.dirty = true;
}

// The binary of `e` into `out`, from memory or from the pack's file; false: gone, or its bytes changed.
bool progRead(ProgEntry& e, za::Vector<char>& out)
{
    if (!e.data.empty())
    {
        out = e.data;
        return true;
    }
    FILE* in = Sys_fopen(progPath(progCache.driver).cStr(), "rb");
    if (!in)
    {
        return false;
    }
    progPlaces(in, progCache.file, progCache.entries);
    const bool ok = progReadAt(in, e, out);
    fclose(in);
    return ok;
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
        (void)qvr::diskcache::sweepTemps(progDir()); // (a pack write a killed session never finished: up to 128 MB)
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
    za::LockGuard guard(progCache.lock);
    ProgEntry*    e = progCache.loaded ? progFind(key) : nullptr;
    if (e && !progRead(*e, progCache.given))
    {
        progCache.damaged++; // (its bytes changed on disk: made from its sources, the pack written again)
        progDrop(e);
        e = nullptr;
    }
    if (!e)
    {
        progCache.misses++;
        return nullptr;
    }
    progCache.hits++;
    e->used = true;
    *format = e->format;
    *length = static_cast<int>(e->length);
    return progCache.given.data();
}

extern "C" void VR_ProgCacheReject(unsigned long long key)
{
    // (counted as compiled: a damaged pack, or a driver that changed under the same version string)
    progCache.hits--;
    progCache.misses++;
    progCache.rejects++;
    za::LockGuard guard(progCache.lock);
    if (const ProgEntry* e = progFind(key))
    {
        progDrop(e);
    }
}

extern "C" void VR_ProgCacheAdd(unsigned long long key, unsigned format, const void* data, int length)
{
    if (!progCache.loaded || length <= 0)
    {
        return;
    }
    {
        za::LockGuard guard(progCache.lock);
        if (const ProgEntry* e = progFind(key))
        {
            progDrop(e); // (made anew: at the list's end, as progWriteJob has it)
        }
        progCache.entries.pushBack(
            ProgEntry{key, format, static_cast<unsigned>(length), progCache.session, 0, true, -1, {}});
        ProgEntry& e = progCache.entries.back();
        e.data.resize(static_cast<za::SizeT>(length));
        ZA_MEMCPY(e.data.data(), data, static_cast<za::SizeT>(length));
        e.hash = progHash(e, e.data.data());
    }
    progCache.dirty = true;
    if (!progCache.batch)
    {
        progWrite(); // (a program made in play: rare, the decals' retro ones)
    }
}

extern "C" void VR_ProgCacheEnd(void)
{
    progCache.batch = false;
    qvr::mem::release(progCache.given);
    progTell();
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

// vr_program_cache_clear (Debug > Profiling and Memory): every driver's pack removed; the next start compiles every program.
extern "C" void VR_ProgCacheClear_f(void)
{
    progCache.writing.wait();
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

extern "C" void VR_ProgCacheSetAside(const char* why)
{
    progCache.writing.wait();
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
    int moved = 0;
    for (const za::String& pack : packs)
    {
        moved += qvr::files::rename(pack.cStr(), (pack + ".bad").cStr()) ? 1 : 0;
    }
    progCache.entries.clear();
    progCache.loaded = false;
    progCache.dirty  = false;
    if (moved)
    {
        VR_StepNote("program cache: %d pack(s) set aside (%s): every program compiled again", moved, why);
        Con_SafePrintf("vr_program_cache: %d pack(s) set aside as .bad (%s): every program compiled again\n", moved, why);
    }
}

namespace
{

enum class ProgDamage
{
    Truncate,  // cut in the middle of a program's binary (a write stopped short)
    Garble,    // the layout whole, every binary's bytes changed (their hashes no longer match: dropped at the read)
    GarbleOne, // as Garble, the first program's alone
    Rehash,    // as Garble, their hashes made again to match (the driver must refuse them)
    NotAPack,  // another file's bytes
    Empty,     // nothing
};

// The pack on disk damaged as `how`; the next GL_CreateShaders reads it again. False: no pack to damage.
bool progDamage(ProgDamage how)
{
    progCache.writing.wait();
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
    else if (how == ProgDamage::Garble || how == ProgDamage::GarbleOne || how == ProgDamage::Rehash)
    {
        unsigned count = 0;
        ZA_MEMCPY(&count, bytes.data() + 8, 4);
        count        = how == ProgDamage::GarbleOne ? 1 : count;
        za::SizeT at = 16;
        for (unsigned i = 0; i < count && at + 28 <= bytes.size(); i++)
        {
            ProgEntry       e{};
            const za::SizeT head = at;
            ZA_MEMCPY(&e.key, bytes.data() + at, 8);
            ZA_MEMCPY(&e.format, bytes.data() + at + 8, 4);
            ZA_MEMCPY(&e.length, bytes.data() + at + 12, 4);
            const unsigned length = e.length;
            at += 28;
            for (za::SizeT b = 0; b < length && at + b < bytes.size(); b++)
            {
                bytes[at + b] = static_cast<char>(bytes[at + b] ^ 0x5a);
            }
            if (how == ProgDamage::Rehash && at + length <= bytes.size())
            {
                const unsigned long long hash = progHash(e, bytes.data() + at);
                ZA_MEMCPY(bytes.data() + head + 20, &hash, 8);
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
    progCache.writing.wait();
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
        progCache.writing.wait();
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
        {ProgDamage::Garble, "binaries garbled (their hashes amiss)", false},
        {ProgDamage::Rehash, "binaries garbled, hashes made to match", true},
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

    // The binaries stay in the file: after a warm start none is in memory, and a pack with one program damaged gives the
    // others back; written again, the programs this session did not ask for are copied from the old file as they were.
    {
        const auto inMemory = []
        {
            za::LockGuard guard(progCache.lock);
            za::SizeT     bytes = 0;
            for (const ProgEntry& e : progCache.entries)
            {
                bytes += e.data.size();
            }
            return bytes;
        };
        check(inMemory() == 0, "warm: no binary kept in memory");
        // (another session's programs: the set's own under other keys, never asked for)
        constexpr unsigned long long otherKeys = 0x5555555555555555ull;
        int                          others    = 0;
        {
            za::LockGuard         guard(progCache.lock);
            za::Vector<ProgEntry> added;
            for (ProgEntry& e : progCache.entries)
            {
                ProgEntry o{e.key ^ otherKeys, e.format, e.length, progCache.session, 0, false, -1, {}};
                if (progRead(e, o.data))
                {
                    o.hash = progHash(o, o.data.data());
                    added.pushBack(static_cast<ProgEntry&&>(o));
                }
            }
            for (ProgEntry& o : added)
            {
                progCache.entries.pushBack(static_cast<ProgEntry&&>(o));
                others++;
            }
        }
        progWrite();
        const int both = progPackCount();
        check(others >= total && both == others * 2 && inMemory() == 0, "another set beside it, written and let go");
        const bool damaged = progDamage(ProgDamage::GarbleOne);
        GL_ReloadShadersFor("vr_program_cache_test");
        progCache.writing.wait();
        check(damaged && progCache.hits + progCache.misses == total && progCache.misses <= 1 && progCache.rejects == 0,
              "one program damaged: the others from their binaries");
        progWrite(); // (whatever was damaged, asked for or not: left out or made again)
        check(progPackCount() >= both - 1, "one program damaged: the rest copied to the new pack");
        int good = 0;
        {
            za::Vector<char> binary;
            za::LockGuard    guard(progCache.lock);
            for (ProgEntry& e : progCache.entries)
            {
                good += !e.used && progRead(e, binary) ? 1 : 0;
            }
            for (za::SizeT i = progCache.entries.size(); i-- > 0;)
            {
                if (!progCache.entries[i].used) // (the test's own: out of the player's pack again)
                {
                    progDrop(&progCache.entries[i]);
                }
            }
        }
        check(good >= others - 1, "one program damaged: the other set's read whole from the new pack");
        progWrite();
        warm("the other set dropped: then every program from its binary");
    }

    // questcache: a killed pack write's temp file swept (an old one; a young one may be another copy's write)
    {
        const za::String oldTemp   = progPath(progCache.driver) + ".1.test.tmp";
        const za::String youngTemp = progPath(progCache.driver) + ".2.test.tmp";
        const char       junk[]    = "half a pack";
        const bool       made      = qvr::files::writeBytes(oldTemp.cStr(), junk, sizeof(junk)) &&
                                     qvr::files::writeBytes(youngTemp.cStr(), junk, sizeof(junk)) &&
                                     qvr::files::setLastWriteTime(oldTemp.cStr(), qvr::files::stampSecondsAgo(3600.0));
        const int        swept     = qvr::diskcache::sweepTemps(progDir());
        check(made && swept >= 1 && !qvr::files::exists(oldTemp.cStr()) && qvr::files::exists(youngTemp.cStr()),
              "an hour-old unfinished write swept, a young one kept");
        (void)qvr::files::remove(youngTemp.cStr());
    }

    // questcache: the packs set aside (the last start crashed after binaries): every program compiled, a new pack
    // written whole, the old one kept as .bad; then every program from its binary again
    {
        const za::String bad = progPath(progCache.driver) + ".bad";
        VR_ProgCacheSetAside("vr_program_cache_test");
        const bool aside = qvr::files::exists(bad.cStr()) && !qvr::files::exists(progPath(progCache.driver).cStr());
        GL_ReloadShadersFor("vr_program_cache_test");
        check(aside && progCache.hits == 0 && progCache.misses == total, "set aside: every program compiled");
        check(progPackCount() >= total, "set aside: the pack written whole again");
        warm("set aside: then every program from its binary");
        (void)qvr::files::remove(bad.cStr());
    }
    tally.verdict(testName);
}

za::SizeT qvr::diskcache::programPackBytes()
{
    za::LockGuard guard(progCache.lock);
    return qvr::mem::heldBytes(progCache.given) + progCache.entries.capacity() * sizeof(ProgEntry) + progHeld();
}

void qvr::diskcache::finishProgramWrites()
{
    progCache.writing.wait();
}
