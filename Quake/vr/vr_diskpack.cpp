// vr_diskpack.cpp -- the disk cache's packed products (vr_diskcache.hpp readPacked / writePacked; docs/vr-port/CACHES.md,
// "Packs"; ROUND26 "diskcache", 2026-12-07). A product with hundreds of small files a load (the dequantised poses: 285
// opens on e1m1, 0.15 ms each on Windows) keeps them as a few pack files ("segments") in its build's folder instead:
// - A segment, `seg-<16 hex: microseconds>-<8 hex>.qpk`, is written once (writeAtomic) and never changed: its header
//   (magic "QVPK", the layout's version, its records' count, the index's hash), its index (per record: the key, the
//   record's magic, the caller's two numbers, its data's offset, size and hash), then the data. Its name sorts by age:
//   the microseconds are the wall clock's since 1970, above any in the folder already (gemrev4 1.1). An older build's
//   names counted the uptime (restarted at a boot): below 2001's, they come first, by their files' write times.
// - A session opens its product's segments at its first read (the index read and checked: a damaged or short segment
//   is removed, its records made again), and keeps them open for the session: a read is a seek and a read, its data's
//   hash checked (a damaged record is a miss: made again, and written to a newer segment, read first).
// - The session's new records wait in memory and are written as one new segment on the pool: when a map's load ends
//   (setInPlay), past 32 MB of them, and at shutdown. Any number of game copies write their own segments: no lock.
// - Past 8 segments at a session's first read, they are merged into one (the newest record of a key kept, within the
//   product's budget) and the old ones removed (one another copy of the game holds open stays: merged again later).
// - Records of the older loose files (`<key>.<ext>`, diskcache::read) are read once and moved into the next segment.
// The main thread and the pool both may read: one lock a product.

#include "vr_diskcache.hpp"
#include "vr_process.hpp"
#include "cvar_type.h"
#include <stdio.h>
#include "q_stdinc.h"
#include "sys.h"
#include "cvar.h"
#include "console.h"
#include "common.h"
#include "vr_api_runtime.h"
#include "vr_files.hpp"
#include "vr_jobs.hpp"
#include "vr_testkit.hpp"
#include "vr_tracy.h"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Concurrency/AtomicMutex.hpp"
#include "Zancle/Concurrency/LockGuard.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

namespace
{

using qvr::diskcache::Product;

constexpr char      packMagic[4] = {'Q', 'V', 'P', 'K'};
constexpr unsigned  packVersion  = 1;
constexpr za::SizeT headerBytes  = 24; // magic, version, count, 0, the index's hash (8)
constexpr za::SizeT recordBytes  = 48; // key (8), magic (4), a, b, 0, offset (8), size (8), the data's hash (8)
constexpr za::SizeT flushBytes   = za::SizeT{32} << 20; // new records past this written at once
constexpr za::SizeT mergeAt      = 8;                   // segments at a first read past which they are merged

struct Record
{
    za::U64 key{0};
    char    magic[4]{};
    za::U32 a{0}, b{0};
    za::U64 offset{0}, size{0}, hash{0};
    za::U32 order{0};   // its place in the segment's index (a key's later record the newer)
    bool    bad{false}; // its data's hash didn't match (read again never)
};

struct Segment
{
    za::String         path;
    FILE*              file{nullptr};
    za::Vector<Record> records; // by key
    za::U64            bytes{0};
};

struct Item
{
    za::U64          key{0};
    char             magic[4]{};
    za::U32          a{0}, b{0};
    za::Vector<char> data;
    za::String       loose; // an older loose file of the same record, removed once this is written
};

struct Batch
{
    za::Vector<Item>        items;
    za::String              dir, path;
    qvr::jobs::Future<bool> done;
};

// One product's packs (or a test's): the folder open ("" none), its segments (oldest first), the new records.
struct Store
{
    za::AtomicMutex                  lock;
    Product                          product{Product::Dequant};
    bool                             counted{true}; // a product's (a test's: no counts, no prune)
    za::String                       build, dir;
    za::Vector<Segment>              segments;
    za::Vector<Item>                 pending;
    za::SizeT                        pendingBytes{0};
    za::Vector<za::UniquePtr<Batch>> batches;
    int                              rejected{0}, merged{0}; // this session's (the test's checks)
    za::U64                          lastStamp{0}; // the newest segment name's stamp in the folder (read or given)
};
struct Packs
{
    Store products[static_cast<int>(Product::Count)];
};
qvr::mem::Process<Packs> packs;

// Segment names' stamps (gemrev4 1.1): microseconds since 1970 (no older build's uptime stamp reaches 2001's).
constexpr za::U64 wallStampFloor = 978307200000000ull; // 2001-01-01

// A (key, magic) once in a merge (gemrev4 cleanup: a hash set, not a list of 64-bit hashes scanned).
struct RecordId
{
    za::U64 key{0};
    za::U32 magic{0};
    bool    operator==(const RecordId&) const = default;
};
struct RecordIdHash
{
    using is_avalanching = void;
    [[nodiscard]] za::U64 operator()(const RecordId& r) const noexcept
    {
        return ankerl::unordered_dense::hash<za::U64>{}(r.key ^ (static_cast<za::U64>(r.magic) * 0x9e3779b97f4a7c15ull));
    }
};

void put32(za::Vector<unsigned char>& out, za::U32 v)
{
    unsigned char b[4];
    ZA_MEMCPY(b, &v, 4);
    for (unsigned char c : b)
    {
        out.pushBack(c);
    }
}

void put64(za::Vector<unsigned char>& out, za::U64 v)
{
    unsigned char b[8];
    ZA_MEMCPY(b, &v, 8);
    for (unsigned char c : b)
    {
        out.pushBack(c);
    }
}

[[nodiscard]] za::U32 get32(const unsigned char* p)
{
    za::U32 v;
    ZA_MEMCPY(&v, p, 4);
    return v;
}

[[nodiscard]] za::U64 get64(const unsigned char* p)
{
    za::U64 v;
    ZA_MEMCPY(&v, p, 8);
    return v;
}

[[nodiscard]] za::U64 hashOf(const void* data, za::SizeT size)
{
    return qvr::diskcache::wideHash(qvr::diskcache::fnvStart, data, size);
}

[[nodiscard]] bool isSegmentName(const char* name)
{
    const za::SizeT n = ZA_STRLEN(name);
    return n > 8 && ZA_MEMCMP(name, "seg-", 4) == 0 && ZA_STRCMP(name + n - 4, ".qpk") == 0;
}

// A header and `count` records' index within a file `end` bytes long (Sys_ftell's: below 0 its error, never cast to a
// huge size: gemrev4 low).
[[nodiscard]] bool indexFits(qfileofs_t end, za::U64 count)
{
    return end >= 0 && headerBytes + count * recordBytes <= static_cast<za::U64>(end);
}

// A segment name's stamp (`seg-<16 hex>-...`; 0 none).
[[nodiscard]] za::U64 stampOf(const char* name)
{
    za::U64 v = 0;
    for (int i = 4; i < 20; i++)
    {
        const char c = name[i];
        const int  d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
        if (d < 0)
        {
            return 0;
        }
        v = (v << 4) | static_cast<za::U64>(d);
    }
    return v;
}

// A new segment's stamp in the store's folder (its lock held): the wall clock's microseconds, past the folder's newest
// (a clock set back; two in one microsecond) and past 2001 (a clock not set).
[[nodiscard]] za::U64 nextStamp(Store& st)
{
    const za::I64 ns  = za::Clock::nowUnixNanoseconds();
    const za::U64 now = za::max(ns > 0 ? static_cast<za::U64>(ns) / 1000u : za::U64{0}, wallStampFloor);
    st.lastStamp      = now > st.lastStamp ? now : st.lastStamp + 1;
    return st.lastStamp;
}

// A segment's header and index read and checked (false: not one, short or damaged; nothing kept open).
[[nodiscard]] bool openSegment(const za::String& path, Segment& out)
{
    QVR_TRACY_SCOPE(tracyScope, "disk pack open");
    FILE* in = Sys_fopen(path.cStr(), "rb");
    if (!in)
    {
        return false;
    }
    Sys_fseek(in, 0, SEEK_END);
    const qfileofs_t end = Sys_ftell(in);
    Sys_fseek(in, 0, SEEK_SET);
    unsigned char header[headerBytes];
    bool          ok               = indexFits(end, 0) && fread(header, 1, headerBytes, in) == headerBytes &&
                                     ZA_MEMCMP(header, packMagic, 4) == 0 && get32(header + 4) == packVersion;
    const za::U64 count            = ok ? get32(header + 8) : 0;
    ok                             = ok && indexFits(end, count);
    const za::U64             size = ok ? static_cast<za::U64>(end) : 0;
    za::Vector<unsigned char> index;
    if (ok)
    {
        index.resize(static_cast<za::SizeT>(count * recordBytes));
        ok = (index.empty() || fread(index.data(), 1, index.size(), in) == index.size()) &&
             hashOf(index.data(), index.size()) == get64(header + 16);
    }
    if (!ok)
    {
        fclose(in);
        return false;
    }
    const za::U64 dataStart = headerBytes + count * recordBytes;
    out.path                = path;
    out.records.clear();
    out.bytes = size;
    for (za::U64 i = 0; i < count && ok; i++)
    {
        const unsigned char* p = index.data() + i * recordBytes;
        Record               r;
        r.key = get64(p);
        ZA_MEMCPY(r.magic, p + 8, 4);
        r.a      = get32(p + 12);
        r.b      = get32(p + 16);
        r.offset = get64(p + 24);
        r.size   = get64(p + 32);
        r.hash   = get64(p + 40);
        r.order  = static_cast<za::U32>(i);
        ok       = r.offset >= dataStart && r.offset <= size && r.size <= size - r.offset;
        out.records.pushBack(r);
    }
    if (!ok)
    {
        fclose(in);
        out.records.clear();
        return false;
    }
    // (by key; a key's newest first: a session's record written twice, findRecord and merge take the later)
    za::quickSort(out.records.begin(), out.records.end(), [](const Record& x, const Record& y) {
        return x.key != y.key ? x.key < y.key : x.order > y.order;
    });
    out.file = in;
    return true;
}

[[nodiscard]] Record* findRecord(Segment& s, za::U64 key, const char (&magic)[5])
{
    za::SizeT lo = 0, hi = s.records.size();
    while (lo < hi)
    {
        const za::SizeT mid = lo + (hi - lo) / 2;
        if (s.records[mid].key < key)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }
    for (; lo < s.records.size() && s.records[lo].key == key; lo++)
    {
        if (ZA_MEMCMP(s.records[lo].magic, magic, 4) == 0)
        {
            return &s.records[lo];
        }
    }
    return nullptr;
}

// A record's data read and its hash checked.
[[nodiscard]] bool readRecord(Segment& s, const Record& r, za::Vector<char>& data)
{
    data.resize(static_cast<za::SizeT>(r.size));
    if (Sys_fseek(s.file, static_cast<qfileofs_t>(r.offset), SEEK_SET) != 0)
    {
        return false;
    }
    if (r.size && fread(data.data(), 1, data.size(), s.file) != data.size())
    {
        return false;
    }
    return hashOf(data.data(), data.size()) == r.hash;
}

void closeAll(Store& st)
{
    for (Segment& s : st.segments)
    {
        if (s.file)
        {
            fclose(s.file);
        }
    }
    st.segments.clear();
    st.dir.clear();
}

// The segment's bytes from `items` (header and index; the data are the items' own).
void segmentHeader(const za::Vector<Item>& items, za::Vector<unsigned char>& head)
{
    za::Vector<unsigned char> index;
    za::U64                   offset = headerBytes + items.size() * recordBytes;
    for (const Item& it : items)
    {
        put64(index, it.key);
        for (char c : it.magic)
        {
            index.pushBack(static_cast<unsigned char>(c));
        }
        put32(index, it.a);
        put32(index, it.b);
        put32(index, 0);
        put64(index, offset);
        put64(index, it.data.size());
        put64(index, hashOf(it.data.data(), it.data.size()));
        offset += it.data.size();
    }
    head.clear();
    for (char c : packMagic)
    {
        head.pushBack(static_cast<unsigned char>(c));
    }
    put32(head, packVersion);
    put32(head, static_cast<za::U32>(items.size()));
    put32(head, 0);
    put64(head, hashOf(index.data(), index.size()));
    for (unsigned char c : index)
    {
        head.pushBack(c);
    }
}

[[nodiscard]] bool writeSegment(const za::String& path, const za::Vector<Item>& items)
{
    za::Vector<unsigned char> head;
    segmentHeader(items, head);
    za::Vector<qvr::diskcache::Part> parts;
    parts.pushBack(qvr::diskcache::Part{head.data(), head.size()});
    for (const Item& it : items)
    {
        parts.pushBack(qvr::diskcache::Part{it.data.data(), it.data.size()});
    }
    return qvr::diskcache::writeAtomic(path, parts.data(), static_cast<int>(parts.size()));
}

// (the store's lock held, on any thread: no rand(); the suffix tells apart two game copies' segments of one microsecond)
[[nodiscard]] za::String newSegmentPath(Store& st, const za::String& dir, const void* salt)
{
    const za::U64 stamp  = nextStamp(st);
    const za::I64 tag[2] = {static_cast<za::I64>(reinterpret_cast<za::UIntPtrT>(salt)), za::Clock::nowNanoseconds()};
    char          name[64];
    snprintf(name,
             sizeof(name),
             "/seg-%016llx-%08x.qpk",
             static_cast<unsigned long long>(stamp),
             static_cast<unsigned>(hashOf(tag, sizeof(tag))));
    return dir + name;
}

// Every segment's newest record of each key (within `budget` bytes: 0 none) written as one, the old ones removed.
void merge(Store& st)
{
    QVR_TRACY_SCOPE(tracyScope, "disk pack merge");
    const double                                         t0     = Sys_DoubleTime();
    const unsigned long long                             budget = st.counted ? qvr::diskcache::budgetOf(st.product) : 0;
    za::Vector<Item>                                     items;
    ankerl::unordered_dense::set<RecordId, RecordIdHash> seen; // (key, magic) taken
    za::U64                                              total = 0;
    for (za::SizeT i = st.segments.size(); i-- > 0;)
    {
        Segment& s = st.segments[i];
        for (const Record& r : s.records)
        {
            RecordId id;
            id.key = r.key;
            ZA_MEMCPY(&id.magic, r.magic, 4);
            if (seen.contains(id) || (budget && total + r.size > budget))
            {
                continue;
            }
            Item it;
            it.key = r.key;
            ZA_MEMCPY(it.magic, r.magic, 4);
            it.a = r.a;
            it.b = r.b;
            if (!readRecord(s, r, it.data))
            {
                continue;
            }
            seen.insert(id);
            total += r.size;
            items.pushBack(ZA_MOVE(it));
        }
    }
    const za::String path = newSegmentPath(st, st.dir, &st);
    if (!writeSegment(path, items))
    {
        return;
    }
    za::Vector<za::String> old;
    for (const Segment& s : st.segments)
    {
        old.pushBack(s.path);
    }
    const za::String dir = st.dir;
    closeAll(st);
    st.dir = dir;
    for (const za::String& o : old)
    {
        qvr::files::remove(o.cStr()); // (one another game holds open stays: merged again at a later first read)
    }
    Segment s;
    if (openSegment(path, s))
    {
        st.segments.pushBack(ZA_MOVE(s));
    }
    st.merged++;
    VR_TimeAdd("disk cache: a product's packs merged", Sys_DoubleTime() - t0); // load timing (vr_startup_times)
}

// The store's folder open (its segments read), once a session (again after a clear or another folder).
void openStore(Store& st, const za::String& dir, const char* build)
{
    if (st.dir == dir && st.build == build)
    {
        return;
    }
    closeAll(st);
    st.dir       = dir;
    st.build     = za::String{build};
    st.lastStamp = 0;
    // Oldest first: an older build's (an uptime's stamp: wrong across a boot) by their write times, then ours by name.
    struct Found
    {
        za::String path;
        za::U64    stamp{0};
        za::I64    written{0}; // (older builds' only)
    };
    za::Vector<Found> found;
    qvr::files::forEachEntry(dir.cStr(),
                             [&](const char* name, bool isDirectory)
    {
        if (!isDirectory && isSegmentName(name))
        {
            Found& f = found.emplaceBack();
            f.path   = dir + "/" + name;
            f.stamp  = stampOf(name);
            if (f.stamp < wallStampFloor)
            {
                f.written = qvr::files::lastWriteTime(f.path.cStr());
            }
            else
            {
                st.lastStamp = za::max(st.lastStamp, f.stamp);
            }
        }
    });
    za::quickSort(found.begin(),
                  found.end(),
                  [](const Found& x, const Found& y)
    {
        const bool xOld = x.stamp < wallStampFloor, yOld = y.stamp < wallStampFloor;
        if (xOld != yOld)
        {
            return xOld;
        }
        if (xOld && x.written != y.written)
        {
            return x.written < y.written;
        }
        return ZA_STRCMP(x.path.cStr(), y.path.cStr()) < 0;
    });
    for (const Found& f : found)
    {
        Segment           s;
        const za::String& path = f.path;
        if (openSegment(path, s))
        {
            st.segments.pushBack(ZA_MOVE(s));
            continue;
        }
        st.rejected++;
        if (st.counted)
        {
            qvr::diskcache::noteRejected(st.product);
        }
        qvr::files::remove(path.cStr()); // (damaged: its records made again)
    }
    if (st.segments.size() > mergeAt)
    {
        merge(st);
    }
}

// Batches written since, oldest first up to one still being written: their segments opened (read from now on, after
// the older ones: segments stay oldest first, gemrev4 low), the batches let go.
void reap(Store& st)
{
    za::SizeT done = 0;
    for (; done < st.batches.size() && st.batches[done]->done.ready(); done++)
    {
        Batch&  b = *st.batches[done];
        Segment s;
        if (b.done.get() && b.dir == st.dir && openSegment(b.path, s)) // (not if the store opened another folder since)
        {
            st.segments.pushBack(ZA_MOVE(s));
        }
    }
    if (done)
    {
        st.batches.erase(st.batches.begin(), st.batches.begin() + static_cast<za::PtrDiffT>(done));
    }
}

void flushLocked(Store& st)
{
    if (st.pending.empty() || st.dir.empty())
    {
        return;
    }
    za::UniquePtr<Batch> batch{new Batch};
    batch->items = ZA_MOVE(st.pending);
    st.pending.clear();
    st.pendingBytes          = 0;
    batch->dir               = st.dir;
    batch->path              = newSegmentPath(st, st.dir, batch.get());
    Batch*           b       = batch.get();
    const Product    p       = st.product;
    const bool       counted = st.counted;
    const za::String build   = st.build;
    const za::String dir     = st.dir;
    b->done                  = qvr::jobs::async([b, p, counted, build, dir]
    {
        QVR_TRACY_SCOPE(tracyScope, "disk pack write async");
        if (counted)
        {
            (void)qvr::diskcache::prepare(p, build.cStr()); // (the folder made; the product's other builds pruned)
        }
        else
        {
            qvr::files::createDirectories(dir.cStr());
        }
        if (!writeSegment(b->path, b->items))
        {
            return false;
        }
        za::SizeT bytes = 0;
        for (const Item& it : b->items)
        {
            bytes += it.data.size();
            if (!it.loose.empty())
            {
                qvr::files::remove(it.loose.cStr());
            }
        }
        if (counted)
        {
            qvr::diskcache::noteWrite(p, bytes);
        }
        return true;
    });
    st.batches.pushBack(ZA_MOVE(batch));
}

[[nodiscard]] bool takeItem(const Item& it, za::U64 key, const char (&magic)[5], unsigned& a, unsigned& b, za::Vector<char>& data)
{
    if (it.key != key || ZA_MEMCMP(it.magic, magic, 4) != 0)
    {
        return false;
    }
    a    = it.a;
    b    = it.b;
    data = it.data;
    return true;
}

// The record from the store, newest first (its new records, those being written, its segments); false: none there.
[[nodiscard]] bool readStore(Store& st, za::U64 key, const char (&magic)[5], unsigned& a, unsigned& b, za::Vector<char>& data)
{
    reap(st);
    for (za::SizeT i = st.pending.size(); i-- > 0;)
    {
        if (takeItem(st.pending[i], key, magic, a, b, data))
        {
            return true;
        }
    }
    for (za::SizeT j = st.batches.size(); j-- > 0;)
    {
        const za::Vector<Item>& items = st.batches[j]->items;
        for (za::SizeT i = items.size(); i-- > 0;)
        {
            if (takeItem(items[i], key, magic, a, b, data))
            {
                return true;
            }
        }
    }
    for (za::SizeT i = st.segments.size(); i-- > 0;)
    {
        Record* r = findRecord(st.segments[i], key, magic);
        if (!r || r->bad)
        {
            continue;
        }
        if (readRecord(st.segments[i], *r, data))
        {
            a = r->a;
            b = r->b;
            return true;
        }
        r->bad = true;
        st.rejected++;
        if (st.counted)
        {
            qvr::diskcache::noteRejected(st.product);
        }
    }
    return false;
}

void addItem(Store& st, za::U64 key, const char (&magic)[5], unsigned a, unsigned b, const void* data, za::SizeT length, za::String loose)
{
    Item it;
    it.key = key;
    ZA_MEMCPY(it.magic, magic, 4);
    it.a = a;
    it.b = b;
    it.data.resize(length);
    if (length)
    {
        ZA_MEMCPY(it.data.data(), data, length);
    }
    it.loose = ZA_MOVE(loose);
    st.pendingBytes += length;
    st.pending.pushBack(ZA_MOVE(it));
    if (st.pendingBytes > flushBytes)
    {
        flushLocked(st);
    }
}

// End of loading, on the main thread. The AO worker may hold this lock across a disk
// read. A busy store keeps its records until the next flush, size threshold or shutdown.
bool flushIfIdle(Store& st)
{
    if (!st.lock.tryLock())
        return false;
    flushLocked(st);
    st.lock.unlock();
    return true;
}

void finishStore(Store& st)
{
    flushLocked(st);
    for (za::UniquePtr<Batch>& batch : st.batches)
    {
        batch->done.wait();
    }
    reap(st);
}

} // namespace

namespace qvr::diskcache
{

bool lookupPacked(Product            p,
                  const char*        build,
                  unsigned long long key,
                  const char (&magic)[5],
                  unsigned&         a,
                  unsigned&         b,
                  za::Vector<char>& data)
{
    QVR_TRACY_SCOPE(tracyScope, "disk pack read");
    Store&        st = packs.products[static_cast<int>(p)];
    za::LockGuard guard(st.lock);
    st.product = p;
    openStore(st, folderOf(p, build), build);
    return readStore(st, key, magic, a, b, data);
}

bool readPacked(Product            p,
                const char*        build,
                unsigned long long key,
                const char (&magic)[5],
                unsigned&         a,
                unsigned&         b,
                za::Vector<char>& data,
                const char*       looseExt,
                const char*       what)
{
    const double t0 = Sys_DoubleTime();
    if (lookupPacked(p, build, key, magic, a, b, data))
    {
        noteHit(p, data.size(), Sys_DoubleTime() - t0);
        return true;
    }
    if (!looseExt)
    {
        noteMiss(p, what);
        return false;
    }
    // (an older loose file: read (counted there) and moved into the next segment)
    if (!read(p, build, key, looseExt, magic, a, b, data, what))
    {
        return false;
    }
    char name[40];
    snprintf(name, sizeof(name), "/%016llx.%s", key, looseExt);
    za::String loose = folderOf(p, build) + name;
    if (!files::isFile(loose.cStr()))
    {
        return true; // (the shipped cache's)
    }
    writePacked(p, build, key, magic, a, b, data.data(), data.size(), ZA_MOVE(loose));
    return true;
}

void writePacked(Product            p,
                 const char*        build,
                 unsigned long long key,
                 const char (&magic)[5],
                 unsigned    a,
                 unsigned    b,
                 const void* data,
                 za::SizeT   length,
                 za::String  loose)
{
    Store&        st = packs.products[static_cast<int>(p)];
    za::LockGuard guard(st.lock);
    st.product = p;
    openStore(st, folderOf(p, build), build);
    addItem(st, key, magic, a, b, data, length, ZA_MOVE(loose));
}

void flushPacks(bool wait)
{
    for (Store& st : packs.products)
    {
        if (wait)
        {
            za::LockGuard guard(st.lock);
            finishStore(st);
        }
        else
        {
            flushIfIdle(st);
        }
    }
}

void closePacks()
{
    for (Store& st : packs.products)
    {
        za::LockGuard guard(st.lock);
        finishStore(st);
        closeAll(st);
    }
}

void packsInfo()
{
    for (Store& st : packs.products)
    {
        za::LockGuard guard(st.lock);
        if (st.dir.empty())
        {
            continue;
        }
        za::U64   bytes   = 0;
        za::SizeT records = 0;
        for (const Segment& s : st.segments)
        {
            bytes += s.bytes;
            records += s.records.size();
        }
        Con_Printf("  %-10s packs: %d segments, %d records, %.1f MB; %d new records waiting, %d being written\n",
                   kindOf(st.product),
                   static_cast<int>(st.segments.size()),
                   static_cast<int>(records),
                   static_cast<double>(bytes) / 1048576.0,
                   static_cast<int>(st.pending.size()),
                   static_cast<int>(st.batches.size()));
    }
}

void clearPacked(Product p)
{
    Store&        st = packs.products[static_cast<int>(p)];
    za::LockGuard guard(st.lock);
    finishStore(st);
    st.pending.clear();
    st.pendingBytes = 0;
    closeAll(st);
    st.build.clear();
    files::removeAll((root() + "/" + kindOf(p)).cStr());
}

} // namespace qvr::diskcache

// vr_model_cache_clear (Debug > Profiling and Memory): the packed products' folders removed (the models' dequantised
// poses and skin edges): the next loads make them again, as a first start does.
extern "C" void VR_ModelCacheClear_f(void)
{
    const Product packed[] = {Product::Dequant, Product::SkinEdges};
    for (const Product p : packed)
    {
        qvr::diskcache::clearPacked(p);
        Con_Printf("vr_model_cache_clear: %s removed from %s\n", qvr::diskcache::kindOf(p), qvr::diskcache::root().cStr());
    }
}

namespace qvr::diskcache
{
bool testWriteQueue();
}

// vr_disk_pack_test (ROUND26 "diskcache"): the packs' layer in a private test folder, removed at the end:
// records written and read back the same (in the session, from the next session's segment), a
// damaged record, index, short and other-version segment each read as missing and made again, a stale build's folder
// not read, many segments merged into one; newest first (gemrev4: a key written twice in the new records, the batches
// being written and one segment; an older build's uptime names across a boot (write times); ours after them, and
// after a folder's newest when the clock was set back), a failed Sys_ftell's size refused. Ends on
// "disk_pack_test: N passed, M failed".
extern "C" void VR_DiskPackTest_f(void)
{
    using namespace qvr::diskcache;
    constexpr const char* testName = "disk_pack_test";
    constexpr char        magic[5] = "QVRT";
    qvr::testkit::Tally   tally;
    auto                  check = [&](bool ok, const char* what)
    {
        Con_Printf("%s: %s: %s\n", testName, ok ? "PASS" : "FAIL", what);
        tally.check(ok);
    };
    check(testWriteQueue(), "parallel producers, every queued write completes once across ring wraparounds");
    const za::String top = qvr::files::createUniqueDirectory(root(), "packtest");
    if (top.empty())
    {
        check(false, "create a private pack test directory");
        tally.verdict(testName);
        return;
    }
    Store st;
    {
        za::LockGuard busy(st.lock);
        check(!flushIfIdle(st), "the end of loading skips a busy pack");
    }
    check(flushIfIdle(st), "an idle pack can be flushed on the next attempt");
    st.counted   = false;
    auto dirOf   = [&](const char* build) { return top + "/" + build; };
    auto bytesOf = [](int k, za::SizeT n)
    {
        za::Vector<char> v;
        v.resize(n);
        for (za::SizeT i = 0; i < n; i++)
        {
            v[i] = static_cast<char>((i * 31u + static_cast<unsigned>(k) * 7u) & 0xffu);
        }
        return v;
    };
    const za::SizeT sizes[4] = {0, 1, 1000, 300000};
    auto            writeAll = [&](const char* build)
    {
        openStore(st, dirOf(build), build);
        for (int k = 0; k < 4; k++)
        {
            const za::Vector<char> v = bytesOf(k, sizes[k]);
            addItem(st, 100u + static_cast<unsigned>(k), magic, static_cast<unsigned>(k), 7u, v.data(), v.size(), za::String{});
        }
    };
    auto readAll = [&](const char* build)
    {
        openStore(st, dirOf(build), build);
        int same = 0;
        for (int k = 0; k < 4; k++)
        {
            unsigned               a = 0, b = 0;
            za::Vector<char>       v;
            const za::Vector<char> want = bytesOf(k, sizes[k]);
            if (readStore(st, 100u + static_cast<unsigned>(k), magic, a, b, v) && a == static_cast<unsigned>(k) &&
                b == 7u && v.size() == want.size() && (v.empty() || ZA_MEMCMP(v.data(), want.data(), v.size()) == 0))
            {
                same++;
            }
        }
        return same;
    };
    auto newSession = [&]
    {
        finishStore(st);
        closeAll(st);
        st.build.clear();
        st.rejected = 0;
        st.merged   = 0;
    };
    auto onlySegment = [&](const char* build)
    {
        za::String found;
        int        n = 0;
        qvr::files::forEachEntry(dirOf(build).cStr(),
                                 [&](const char* name, bool isDirectory)
        {
            if (!isDirectory && isSegmentName(name))
            {
                found = dirOf(build) + "/" + name;
                n++;
            }
        });
        return n == 1 ? found : za::String{};
    };
    auto damage = [&](const za::String& path, za::SizeT at, int how) // 0 flip a byte, 1 cut short, 2 another version
    {
        za::Vector<char> bytes;
        if (path.empty() || !qvr::files::readBytes(path.cStr(), bytes) || bytes.size() <= at)
        {
            return false;
        }
        if (how == 0)
        {
            bytes[at] = static_cast<char>(bytes[at] ^ 0x5a);
        }
        else if (how == 1)
        {
            bytes.resize(at);
        }
        else
        {
            bytes[4] = static_cast<char>(packVersion + 1);
        }
        return qvr::files::writeBytes(path.cStr(), bytes.data(), bytes.size());
    };

    writeAll("b1");
    check(readAll("b1") == 4, "the new records read back before they are written");
    newSession();
    check(readAll("b1") == 4 && st.segments.size() == 1, "the next session: every record from one segment, the same bytes");
    newSession();
    const za::String seg = onlySegment("b1");
    // the last record's data starts at the end less its size: a byte in it flipped
    check(damage(seg, static_cast<za::SizeT>(qvr::files::fileSize(seg.cStr())) - 10, 0), "a record's byte flipped");
    check(readAll("b1") == 3 && st.rejected == 1, "the damaged record read as missing (its hash), the others the same");
    writeAll("b1");
    newSession();
    check(readAll("b1") == 4, "made again: the next session reads every record (the newer segment first)");
    newSession();
    struct Case
    {
        int         how;
        za::SizeT   at;
        const char* what;
    };
    const Case cases[] = {
        {0, headerBytes + 5, "the index damaged"},
        {1, headerBytes + recordBytes, "cut short"},
        {2, 0, "another layout's version"},
    };
    for (const Case& c : cases)
    {
        newSession();
        qvr::files::removeAll(dirOf("b2").cStr());
        writeAll("b2");
        newSession();
        const za::String s2 = onlySegment("b2");
        char             what[128];
        q_snprintf(what, sizeof(what), "%s: damaged", c.what);
        check(damage(s2, c.at, c.how), what);
        q_snprintf(what, sizeof(what), "%s: no record read, the segment refused and removed", c.what);
        check(readAll("b2") == 0 && st.rejected == 1 && !qvr::files::isFile(s2.cStr()), what);
        writeAll("b2");
        newSession();
        q_snprintf(what, sizeof(what), "%s: made again, read the next session", c.what);
        check(readAll("b2") == 4, what);
    }
    newSession();
    check(readAll("b3") == 0, "stale: another build's folder has none of them");
    newSession();
    // (segments written straight: a session's first read merges)
    qvr::files::createDirectories(dirOf("b4").cStr());
    for (int i = 0; i <= static_cast<int>(mergeAt); i++)
    {
        za::Vector<Item> items;
        for (int k = 0; k < 4; k++)
        {
            Item& it = items.emplaceBack();
            it.key   = 100u + static_cast<unsigned>(k);
            ZA_MEMCPY(it.magic, magic, 4);
            it.a    = static_cast<unsigned>(k);
            it.b    = 7u;
            it.data = bytesOf(k, sizes[k]);
        }
        (void)writeSegment(newSegmentPath(st, dirOf("b4"), &items), items);
    }
    const int read4 = readAll("b4");
    check(st.merged == 1 && st.segments.size() == 1 && read4 == 4, "past 8 segments: merged into one, every record read");

    // gemrev4: newest first everywhere (a key's version k in its record's `a`, its `b` 9: -1 none read).
    auto readKey = [&](const char* build, za::U64 key)
    {
        openStore(st, dirOf(build), build);
        unsigned         a = 0, b = 0;
        za::Vector<char> v;
        return readStore(st, key, magic, a, b, v) && b == 9u ? static_cast<int>(a) : -1;
    };
    auto addVersion = [&](za::U64 key, int k)
    {
        const za::Vector<char> v = bytesOf(k, 64);
        addItem(st, key, magic, static_cast<unsigned>(k), 9u, v.data(), v.size(), za::String{});
    };
    auto segmentAt = [&](const char* build, za::U64 stamp, za::U64 key, int k, za::I64 written) // (written 0: now)
    {
        za::Vector<Item> items;
        Item&            it = items.emplaceBack();
        it.key              = key;
        ZA_MEMCPY(it.magic, magic, 4);
        it.a    = static_cast<unsigned>(k);
        it.b    = 9u;
        it.data = bytesOf(k, 64);
        char name[64];
        snprintf(name, sizeof(name), "/seg-%016llx-%08x.qpk", static_cast<unsigned long long>(stamp), 0x1234u);
        const za::String path = dirOf(build) + name;
        qvr::files::createDirectories(dirOf(build).cStr());
        const bool ok = writeSegment(path, items) && (written == 0 || qvr::files::setLastWriteTime(path.cStr(), written));
        return ok ? path : za::String{};
    };
    check(!indexFits(-1, 0) && !indexFits(-1, 1) && indexFits(headerBytes, 0) &&
              !indexFits(headerBytes + recordBytes - 1, 1) && !indexFits(headerBytes, 0xffffffffull),
          "a size Sys_ftell failed on (-1) refused, never taken as a huge one");
    newSession();
    openStore(st, dirOf("b5"), "b5");
    addVersion(200, 1);
    addVersion(200, 2);
    check(readKey("b5", 200) == 2, "a key written twice: the newer new record read");
    flushLocked(st);
    addVersion(200, 3);
    flushLocked(st);
    check(readKey("b5", 200) == 3, "a key in two batches being written: the newer batch's read");
    finishStore(st);
    check(st.batches.empty() && st.segments.size() == 2 && readKey("b5", 200) == 3,
          "written: the newer batch's segment read first");
    addVersion(200, 4);
    addVersion(200, 5);
    newSession();
    check(readKey("b5", 200) == 5, "the next session: a key twice in one segment, the later read (segments by name)");
    newSession();
    // an older build's segments named by the uptime: one after a boot (1 s of uptime) newer than one before (~13 days)
    const za::String beforeBoot = segmentAt("b6", 0x10000000000ull, 300, 1, 0);
    const za::String afterBoot = segmentAt("b6", 0x100000ull, 300, 2, qvr::files::lastWriteTime(beforeBoot.cStr()) + 10000000);
    check(!beforeBoot.empty() && !afterBoot.empty() && readKey("b6", 300) == 2,
          "an older build's: the segment from after a boot (a smaller uptime) read first (its write time)");
    addVersion(300, 3);
    newSession();
    check(readKey("b6", 300) == 3 && st.segments.size() == 3 && st.lastStamp >= wallStampFloor,
          "ours after an older build's: read first the next session (a wall clock name)");
    newSession();
    // ours from a clock 10 years ahead, set back since: the next segment still named after it
    const za::U64 ahead = static_cast<za::U64>(za::Clock::nowUnixNanoseconds() / 1000) + 315360000000000ull;
    check(!segmentAt("b7", ahead, 301, 1, 0).empty() && readKey("b7", 301) == 1, "a segment of a clock ahead read");
    addVersion(301, 2);
    newSession();
    check(readKey("b7", 301) == 2 && st.segments.size() == 2 && st.lastStamp > ahead,
          "a clock set back: the new segment named after the folder's newest, read first");
    newSession();
    qvr::files::removeAll(top.cStr());
    tally.verdict(testName);
}
