// vr_alloc_sites [frames] [lines] [peak]: main-thread heap events and optional busiest-frame stacks.
// Stack capture distorts timing; use ordinary profiling for performance comparisons.

// vr_heap [stats | collect | live [rows] | test | stress [threads] [ms]]: the process's C heap (mimalloc, vr_crtheap.c).

#include "vr_process.hpp"
#include "cvar_type.h"
#include "vr_random.hpp"
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strdup.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "vr_alloccount.hpp"
#include "vr_alloccount.h"
#include "vr_crtheap.h"
#include "cvars/vr_cvars_misc_h.hpp"
#include "vr_jobs.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/FwdStdNew.hpp" // za::AlignValT (std::align_val_t; not <new>)

#include <stdlib.h>
#ifdef _WIN32
    #include <malloc.h>
#endif

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Chrono/Time.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/AtomicMutex.hpp"
#include "Zancle/Concurrency/LockGuard.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::allocsites
{
namespace
{

constexpr int liveRowsMax = 1024;
struct HeapSampling
{
    int                 framesLeft   = 0; // of the trace under way (0: none)
    int                 framesTraced = 0;
    int                 linesShown   = 25;
    alloccount::Stats   started{}, last{}, finished{};
    za::U64             peakRequests = 0, peakBytes = 0;
    int                 peakFrame     = 0;
    int                 peakHostFrame = 0;
    bool                showPeak      = false;
    VR_CrtHeapSizeRow_t liveRows[liveRowsMax]{};
};
constinit qvr::mem::Process<HeapSampling> sampling;

void report()
{
    za::U64                            total = 0, dropped = 0;
    const za::Vector<alloccount::Site> sites  = alloccount::traceSites(total, dropped);
    const double                       frames = static_cast<double>(za::max(sampling.framesTraced, 1));
    Con_Printf("vr_alloc_sites: %llu heap events in %d frames (%.2f a frame), %d sites%s\n",
               static_cast<unsigned long long>(total),
               sampling.framesTraced,
               static_cast<double>(total) / frames,
               static_cast<int>(sites.size()),
               dropped ? va(" (%llu not placed: the table was full)", static_cast<unsigned long long>(dropped)) : "");
    for (int i = 0; i < 6; ++i)
    {
        const auto    kind  = static_cast<alloccount::Kind>(i);
        const za::U64 calls = sampling.finished.calls[i] - sampling.started.calls[i];
        Con_Printf("vr_alloc_sites totals: %-7s %llu (%.3f/frame)\n",
                   alloccount::kindName(kind),
                   static_cast<unsigned long long>(calls),
                   static_cast<double>(calls) / frames);
    }
    Con_Printf("vr_alloc_sites requests: %llu bytes; peak %llu requests, %llu bytes at trace frame %d\n",
               static_cast<unsigned long long>(sampling.finished.requestedBytes - sampling.started.requestedBytes),
               static_cast<unsigned long long>(sampling.peakRequests),
               static_cast<unsigned long long>(sampling.peakBytes),
               sampling.peakFrame);
    Con_Printf("vr_alloc_sites peak_host_frame: %d\n", sampling.peakHostFrame);
    if (sampling.showPeak)
    {
        const auto peakSites = alloccount::traceSites(total, dropped, true);
        for (const auto& s : peakSites)
        {
            Con_Printf("peak_site %-7s %llu bytes=%llu %s\n          <- %s\n",
                       alloccount::kindName(s.kind),
                       static_cast<unsigned long long>(s.count),
                       static_cast<unsigned long long>(s.bytes),
                       s.where.cStr(),
                       s.via.empty() ? "?" : s.via.cStr());
        }
    }
    int shown = 0;
    for (const alloccount::Site& s : sites)
    {
        if (shown++ >= sampling.linesShown)
        {
            break;
        }
        Con_Printf("%8.2f/frame %6llu  %-7s %llu bytes  %s\n                  <- %s\n",
                   static_cast<double>(s.count) / frames,
                   static_cast<unsigned long long>(s.count),
                   alloccount::kindName(s.kind),
                   static_cast<unsigned long long>(s.bytes),
                   s.where.cStr(),
                   s.via.empty() ? "?" : s.via.cStr());
    }
}

void allocsitesTest_f()
{
    const auto before = alloccount::statsThisThread();
    auto*      p      = static_cast<unsigned char*>(VR_HeapMalloc(19));
    auto*      z      = static_cast<unsigned char*>(VR_HeapCalloc(4, 5));
    bool       ok     = p && z;
    if (p)
        p[0] = 73;
    if (z)
        for (int i = 0; i < 20; ++i)
            ok = ok && z[i] == 0;
    auto* grown = static_cast<unsigned char*>(VR_HeapRealloc(p, 41));
    ok          = ok && grown && grown[0] == 73;
    VR_HeapFree(grown ? grown : p);
    VR_HeapFree(z);
    VR_HeapFree(nullptr);
    void* a = VR_HeapAlignedAlloc(32, 64);
    ok      = ok && a && reinterpret_cast<za::UIntPtrT>(a) % 64 == 0;
    VR_HeapAlignedFree(a);
    void* n = ::operator new(12);
    ::operator delete(n);
    void* an = ::operator new(16, za::AlignValT{64});
    ok       = ok && reinterpret_cast<za::UIntPtrT>(an) % 64 == 0;
    ::operator delete(an, za::AlignValT{64});
    const auto        after      = alloccount::statsThisThread();
    constexpr za::U64 expected[] = {2, 2, 2, 1, 1, 3};
    for (int i = 0; i < 6; ++i)
        ok = ok && after.calls[i] - before.calls[i] == expected[i];
    ok = ok && after.requestedBytes - before.requestedBytes == 140;
    Con_Printf("vr_alloc_test: %s (CRT semantics, zeroing, realloc contents, alignment, counters, no double count)\n",
               ok ? "PASS" : "FAIL");
    testkit::verdict("vr_alloc_test", ok ? 1 : 0, ok ? 0 : 1);
}

// ---- vr_heap ------------------------------------------------------------------------------------------------------

void heapSummary()
{
    const VR_CrtHeapStats_t s = VR_CrtHeapStats();
    Con_Printf("vr_heap: %s; %llu calls on blocks the C runtime's own functions allocated\n",
               VR_CrtHeapName(),
               VR_CrtHeapForeignCalls());
    unsigned long long messages = 0, errors = 0;
    int                lastError = 0;
    const char*        text      = "";
    VR_CrtHeapMessages(&messages, &errors, &lastError, &text);
    Con_Printf("vr_heap: mimalloc's messages %llu, errors %llu%s%s",
               messages,
               errors,
               errors ? va(" (the last: errno %d)", lastError) : "",
               messages ? ", the first ones:\n" : "\n");
    if (messages)
    {
        Con_Printf("%s\n", text);
    }
    if (VR_CrtHeapIsMimalloc())
    {
        Con_Printf(
            "vr_heap: process working set %.1f MB (peak %.1f), commit %.1f MB (peak %.1f); mimalloc reserved %.1f MB, "
            "committed %.1f MB (peak %.1f), %lld threads, %lld arenas\n",
            s.rssMb,
            s.peakRssMb,
            s.commitMb,
            s.peakCommitMb,
            s.reservedMb,
            s.committedMb,
            s.peakCommittedMb,
            s.threads,
            s.arenas);
    }
}

// Every way the code allocates gives mimalloc's blocks (or, with it off, none does), and a block the C runtime
// allocated itself goes back to it.
void heapTest()
{
    const bool mi     = VR_CrtHeapIsMimalloc();
    bool       ok     = true;
    int        checks = 0;
    const auto expect = [&](const void* p, const char* what)
    {
        checks++;
        if (!p || (VR_CrtHeapOwns(p) != 0) != mi)
        {
            ok = false;
            Con_Printf("vr_heap test: %s: %p %s\n", what, p, p ? (mi ? "not mimalloc's" : "mimalloc's") : "null");
        }
    };
    void* m = malloc(24);
    expect(m, "malloc");
    void* c = calloc(3, 40);
    expect(c, "calloc");
    for (int i = 0; c && i < 120; i++)
        ok = ok && static_cast<unsigned char*>(c)[i] == 0;
    if (m)
        ZA_MEMCPY(m, "mimalloc", 9);
    m = realloc(m, 5000);
    expect(m, "realloc");
    ok      = ok && m && ZA_MEMCMP(m, "mimalloc", 9) == 0;
    ok      = ok && realloc(c, 0) == nullptr; // frees it (the C runtime's semantics)
    char* d = ZA_STRDUP("quake");
    expect(d, "strdup");
    ok       = ok && d && ZA_STRCMP(d, "quake") == 0;
    void* hm = VR_HeapMalloc(100);
    expect(hm, "VR_HeapMalloc");
    int* n = new int(7);
    expect(n, "new");
    double* na = new double[33];
    expect(na, "new[]");
    void* an = ::operator new(48, za::AlignValT{256});
    expect(an, "aligned new");
    ok = ok && reinterpret_cast<za::UIntPtrT>(an) % 256 == 0;
#ifdef _WIN32
    void* am = _aligned_malloc(100, 128);
    expect(am, "_aligned_malloc");
    ok = ok && reinterpret_cast<za::UIntPtrT>(am) % 128 == 0;
    am = _aligned_realloc(am, 3000, 128);
    expect(am, "_aligned_realloc");
    ok = ok && reinterpret_cast<za::UIntPtrT>(am) % 128 == 0;
    ok = ok && m && _msize(m) >= 5000;
    _aligned_free(am);
    // _fullpath may use either allocator, depending on the linked CRT. Exercise both its result and a
    // known CRT block. Realloc must preserve the allocation's owner and contents in either case.
    const auto grow = [](char* p)
    {
        if (!p)
        {
            return false;
        }
        const int owner  = VR_CrtHeapOwns(p);
        p[0]             = 'q';
        char*      grown = static_cast<char*>(realloc(p, 4096));
        const bool kept  = grown && grown[0] == 'q' && VR_CrtHeapOwns(grown) == owner;
        free(grown ? grown : p);
        return kept;
    };
    const bool               pathOk  = grow(_fullpath(nullptr, ".", 0));
    const unsigned long long before  = VR_CrtHeapForeignCalls();
    auto* const              crt     = static_cast<char*>(VR_CrtHeapTestBlock(32));
    const bool               fromCrt = crt && !VR_CrtHeapOwns(crt);
    const bool               kept    = grow(crt);
    const unsigned long long foreign = VR_CrtHeapForeignCalls() - before;
    checks += 2;
    if (!pathOk || !fromCrt || !kept || (mi && foreign < 2)) // other threads may add theirs
    {
        Con_Printf("vr_heap test: path %d, CRT owner %d, preserved %d, foreign calls %llu\n",
                   int(pathOk),
                   int(fromCrt),
                   int(kept),
                   foreign);
        ok = false;
    }
#endif
    free(m);
    free(d);
    VR_HeapFree(hm);
    delete n;
    delete[] na;
    ::operator delete(an, za::AlignValT{256});
    free(nullptr);
    Con_Printf(
        "vr_heap test: %s (%d allocation checks %s mimalloc; contents, zeroing, alignment, realloc(p, 0), the C "
        "runtime's own blocks freed by it)\n",
        ok ? "PASS" : "FAIL",
        checks,
        mi ? "with" : "without");
}

// The temporary stack (zone.h, Temp_Alloc): nested marks across chunks, a chunk remade larger, contents kept below a
// mark, and no heap call once its chunks exist.
void tempTest()
{
    const int base = Temp_Mark();
    bool      ok   = true;
    auto*     a    = static_cast<unsigned char*>(Temp_Alloc(200 * 1024));
    ZA_MEMSET(a, 0x11, 200 * 1024);
    const int m1 = Temp_Mark();
    ok           = ok && m1 >= base + 200 * 1024 && reinterpret_cast<za::UIntPtrT>(a) % 16 == 0;
    auto* b      = static_cast<unsigned char*>(Temp_Alloc(200 * 1024)); // past the first chunk: the next one
    ZA_MEMSET(b, 0x22, 200 * 1024);
    const int m2  = Temp_Mark();
    auto*     big = static_cast<unsigned char*>(Temp_Alloc(3 * 1024 * 1024)); // larger than the next chunk would be
    ZA_MEMSET(big, 0x33, 3 * 1024 * 1024);
    ok = ok && Temp_Mark() > m2 && reinterpret_cast<za::UIntPtrT>(big) % 16 == 0;
    Temp_FreeToMark(m2);
    ok = ok && Temp_Mark() == m2 && b[0] == 0x22 && b[200 * 1024 - 1] == 0x22 && a[0] == 0x11;
    Temp_FreeToMark(m1);
    ok = ok && Temp_Mark() == m1 && a[200 * 1024 - 1] == 0x11;
    Temp_FreeToMark(base);
    // warm: the same pattern again takes no heap call and gives the same blocks
    const auto     before = alloccount::statsThisThread();
    unsigned char* again[3];
    for (int k = 0; k < 50; k++)
    {
        const int m = Temp_Mark();
        again[0]    = static_cast<unsigned char*>(Temp_Alloc(200 * 1024));
        again[1]    = static_cast<unsigned char*>(Temp_Alloc(200 * 1024));
        again[2]    = static_cast<unsigned char*>(Temp_Alloc(3 * 1024 * 1024));
        Temp_FreeToMark(m);
    }
    const auto after = alloccount::statsThisThread();
    za::U64    calls = 0;
    for (int i = 0; i < 6; ++i)
        calls += after.calls[i] - before.calls[i];
    ok = ok && calls == 0 && again[0] == a && again[1] == b && again[2] == big && Temp_Mark() == base;
    Con_Printf("vr_temp test: %s (nested marks over chunks, a larger chunk, contents below a mark, %llu heap calls warm)\n",
               ok ? "PASS" : "FAIL",
               static_cast<unsigned long long>(calls));
}

// Threads allocating and freeing at once (malloc, calloc, realloc, new, aligned), a quarter of the blocks freed by
// another thread; each block's contents checked before it goes. Million operations a second: the heap's contention.
struct HeapStressShared
{
    za::AtomicMutex     lock;
    za::Vector<void*>   handoff; // blocks one thread made and another frees (malloc'd)
    za::Atomic<bool>    stop{false};
    za::Atomic<za::U64> ops{0}, errors{0};
};

void heapStressThread(HeapStressShared& shared, za::U32 seed)
{
    constexpr int slots = 256;
    struct Slot
    {
        unsigned char* p;
        za::U32        size;
        za::U8         tag, kind;
    };
    Slot       held[slots] = {};
    za::U32    x           = seed * 2654435761u + 1;
    const auto next        = [&] { return vrand::xorshift32(x); };
    za::U64    ops = 0, errors = 0;
    const auto release = [&](Slot& s)
    {
        if (s.p[0] != s.tag || s.p[s.size - 1] != s.tag)
            errors++;
        if (s.kind == 2)
            delete[] s.p;
        else if (s.kind == 3)
            ::operator delete(s.p, za::AlignValT{64});
        else
            free(s.p);
        s.p = nullptr;
    };
    while (!shared.stop.loadRelaxed())
    {
        for (int burst = 0; burst < 256; burst++, ops++)
        {
            Slot& s = held[next() % slots];
            if (s.p)
            {
                const za::U32 r = next();
                if (s.kind == 0 && r % 8 == 0) // grown or shrunk in place of a free
                {
                    const za::U32 size = 1 + next() % 2048;
                    auto*         p    = static_cast<unsigned char*>(realloc(s.p, size));
                    if (!p || p[0] != s.tag)
                        errors++;
                    s.p    = p;
                    s.size = size;
                    ZA_MEMSET(p, s.tag, size);
                }
                else if (s.kind <= 1 && r % 4 == 1) // to another thread
                {
                    if (s.p[0] != s.tag || s.p[s.size - 1] != s.tag)
                        errors++;
                    za::LockGuard guard{shared.lock};
                    shared.handoff.emplaceBack(s.p);
                    s.p = nullptr;
                }
                else
                {
                    release(s);
                }
                continue;
            }
            const za::U32 r    = next();
            const za::U32 size = r % 64 == 0 ? 4096 + next() % 200000 : 1 + next() % 512;
            s.kind             = static_cast<za::U8>(r % 4);
            s.tag              = static_cast<za::U8>(next() | 1);
            s.size             = size;
            s.p                = s.kind == 0   ? static_cast<unsigned char*>(malloc(size))
                                 : s.kind == 1 ? static_cast<unsigned char*>(calloc(1, size))
                                 : s.kind == 2 ? new unsigned char[size]
                                               : static_cast<unsigned char*>(::operator new(size, za::AlignValT{64}));
            if (s.kind == 1 && (s.p[0] != 0 || s.p[size - 1] != 0))
                errors++;
            ZA_MEMSET(s.p, s.tag, size);
        }
        // Another thread's blocks freed here.
        void* theirs[64];
        int   taken = 0;
        {
            za::LockGuard guard{shared.lock};
            while (taken < 64 && !shared.handoff.empty())
            {
                theirs[taken++] = shared.handoff.back();
                shared.handoff.popBack();
            }
        }
        for (int i = 0; i < taken; i++)
            free(theirs[i]);
    }
    for (Slot& s : held)
    {
        if (s.p)
            release(s);
    }
    shared.ops.fetchAddRelaxed(ops);
    shared.errors.fetchAddRelaxed(errors);
}

void heapStress(int threads, int ms)
{
    HeapStressShared       shared;
    za::Vector<za::Thread> workers;
    const za::Clock        clock;
    for (int t = 0; t < threads; t++)
    {
        workers.emplaceBack([&shared, t] { heapStressThread(shared, static_cast<za::U32>(t + 1)); });
    }
    while (clock.getElapsedTime().asMilliseconds() < ms)
    {
        Sys_Sleep(5);
    }
    shared.stop.storeRelease(true);
    for (za::Thread& w : workers)
        w.join();
    const double seconds = static_cast<double>(clock.getElapsedTime().asMicroseconds()) / 1e6;
    for (void* p : shared.handoff)
        free(p);
    const za::U64 ops = shared.ops.loadRelaxed(), errors = shared.errors.loadRelaxed();
    Con_Printf("vr_heap stress: %s, %d threads, %.2f s: %.2f million operations a second (%llu), %llu bad blocks: %s\n",
               VR_CrtHeapName(),
               threads,
               seconds,
               static_cast<double>(ops) / seconds / 1e6,
               static_cast<unsigned long long>(ops),
               static_cast<unsigned long long>(errors),
               errors ? "FAIL" : "PASS");
}

void heapPrint(const char* text, void*)
{
    Con_Printf("%s", text);
}

// vr_heap live [rows]: the live blocks by block size, the most bytes first (VR_CrtHeapLiveBySize). A leak shows as a
// size whose live bytes keep growing between two of these.


void heapLive(int shown)
{
    const int          n    = VR_CrtHeapLiveBySize(sampling.liveRows, liveRowsMax);
    unsigned long long live = 0, committed = 0, blocks = 0, reserved = 0, pages = 0, emptyPages = 0, empty = 0;
    unsigned long long emptyAbandoned = 0, emptyOther = 0;
    for (int i = 0; i < n; ++i)
    {
        live += sampling.liveRows[i].liveBytes;
        committed += sampling.liveRows[i].committedBytes;
        blocks += sampling.liveRows[i].blocks;
        reserved += sampling.liveRows[i].reservedBytes;
        pages += sampling.liveRows[i].pages;
        emptyPages += sampling.liveRows[i].emptyPages;
        empty += sampling.liveRows[i].emptyBytes;
        emptyAbandoned += sampling.liveRows[i].emptyAbandonedBytes;
        emptyOther += sampling.liveRows[i].emptyOtherBytes;
    }
    za::insertionSort(sampling.liveRows,
                      sampling.liveRows + za::max(n, 0),
                      [](const VR_CrtHeapSizeRow_t& a, const VR_CrtHeapSizeRow_t& b)
    { return a.liveBytes > b.liveBytes; }); // (n is small)
    constexpr double mb = 1024.0 * 1024.0;
    Con_Printf(
        "vr_heap live: %.1f MB in %llu blocks of %d sizes; %llu pages of %.1f MB (%.1f MB of blocks made), "
        "%llu of them empty (%.1f MB: abandoned %.1f, other threads' %.1f); workers' tidies %llu after jobs (%.3f ms each), %llu idle (%.3f ms each)\n",
        static_cast<double>(live) / mb,
        blocks,
        n,
        pages,
        static_cast<double>(reserved) / mb,
        static_cast<double>(committed) / mb,
        emptyPages,
        static_cast<double>(empty) / mb,
        static_cast<double>(emptyAbandoned) / mb,
        static_cast<double>(emptyOther) / mb,
        VR_CrtHeapThreadTidies(0),
        static_cast<double>(VR_CrtHeapThreadTidyMicroseconds(0)) / 1000.0 /
            static_cast<double>(za::max(VR_CrtHeapThreadTidies(0), 1ull)),
        VR_CrtHeapThreadTidies(1),
        static_cast<double>(VR_CrtHeapThreadTidyMicroseconds(1)) / 1000.0 /
            static_cast<double>(za::max(VR_CrtHeapThreadTidies(1), 1ull)));
    for (int i = 0; i < za::min(n, shown); ++i)
    {
        const VR_CrtHeapSizeRow_t& r = sampling.liveRows[i];
        Con_Printf(
            "vr_heap_live: size=%llu pages=%llu blocks=%llu live_kb=%llu committed_kb=%llu reserved_kb=%llu "
            "empty=%llu\n",
            r.blockSize,
            r.pages,
            r.blocks,
            r.liveBytes / 1024,
            r.committedBytes / 1024,
            r.reservedBytes / 1024,
            r.emptyPages);
    }
}

void heap_f()
{
    const char* const what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(what, "live"))
    {
        heapLive(Cmd_Argc() > 2 ? za::clamp(Q_atoi(Cmd_Argv(2)), 0, liveRowsMax) : 20);
        return;
    }
    if (!q_strcasecmp(what, "stats"))
    {
        VR_CrtHeapPrintStats(heapPrint, nullptr);
    }
    else if (!q_strcasecmp(what, "collect"))
    {
        VR_CrtHeapCollect();
    }
    else if (!q_strcasecmp(what, "test"))
    {
        heapTest();
        tempTest();
        return;
    }
    else if (!q_strcasecmp(what, "stress"))
    {
        heapStress(za::clamp(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 8, 1, 64),
                   za::clamp(Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 1000, 10, 60000));
        return;
    }
    else if (what[0])
    {
        Con_Printf("vr_heap [stats | collect | live [rows] | test | stress [threads] [ms]]\n");
        return;
    }
    heapSummary();
}

// vr_heap_sites <min bytes> [max bytes] | stop [lines]: every thread's blocks of that size from now to the stop, by the
// call stack that allocated them; the stop lists the sites whose blocks are still live, the most bytes first (a leak:
// the site whose live bytes grow with the time traced).
void heapSites_f()
{
    const char* const what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(what, "stop"))
    {
        if (!alloccount::liveTracing())
        {
            Con_Printf("vr_heap_sites: not tracing\n");
            return;
        }
        za::U64 allocs = 0, live = 0, dropped = 0, total = 0, full = 0;
        alloccount::liveEnd(allocs, live, dropped);
        za::Vector<alloccount::Site> sites = alloccount::traceSites(total, full);
        za::quickSort(sites.begin(), sites.end(), [](const alloccount::Site& a, const alloccount::Site& b) {
            return a.bytes > b.bytes;
        });
        za::U64 bytes = 0;
        for (const alloccount::Site& s : sites)
            bytes += s.bytes;
        Con_Printf("vr_heap_sites: %llu blocks traced, %llu still live (%.2f MB) at %d sites, %llu not placed\n",
                   static_cast<unsigned long long>(allocs),
                   static_cast<unsigned long long>(live),
                   static_cast<double>(bytes) / (1024.0 * 1024.0),
                   static_cast<int>(sites.size()),
                   static_cast<unsigned long long>(dropped));
        const int lines = Cmd_Argc() > 2 ? za::max(Q_atoi(Cmd_Argv(2)), 1) : 15;
        for (int i = 0; i < za::min(lines, static_cast<int>(sites.size())); ++i)
        {
            const alloccount::Site& s = sites[static_cast<za::SizeT>(i)];
            Con_Printf("vr_heap_site: live=%llu kb=%llu %s\n              <- %s\n",
                       static_cast<unsigned long long>(s.count),
                       static_cast<unsigned long long>(s.bytes / 1024),
                       s.where.cStr(),
                       s.via.empty() ? "?" : s.via.cStr());
        }
        return;
    }
    if (!what[0])
    {
        Con_Printf("vr_heap_sites <min bytes> [max bytes] | stop [lines]\n");
        return;
    }
    if (sampling.framesLeft > 0 || alloccount::liveTracing())
    {
        Con_Printf("vr_heap_sites: a trace is already under way\n");
        return;
    }
    const za::U64 lo = static_cast<za::U64>(za::max(Q_atoi(what), 1));
    const za::U64 hi = Cmd_Argc() > 2 ? static_cast<za::U64>(za::max(Q_atoi(Cmd_Argv(2)), 1)) : ~za::U64{0};
    Con_Printf(alloccount::liveBegin(lo, hi) ? "vr_heap_sites: tracing every thread's blocks of %llu..%llu bytes\n"
                                             : "vr_heap_sites: not on this platform (%llu..%llu)\n",
               static_cast<unsigned long long>(lo),
               static_cast<unsigned long long>(hi));
}

void command_f()
{
    if (sampling.framesLeft > 0 || alloccount::liveTracing())
    {
        Con_Printf("vr_alloc_sites: already tracing (%d frames left)\n", sampling.framesLeft);
        return;
    }
    sampling.framesTraced = Cmd_Argc() > 1 ? za::max(Q_atoi(Cmd_Argv(1)), 1) : 300;
    sampling.linesShown   = Cmd_Argc() > 2 ? za::max(Q_atoi(Cmd_Argv(2)), 1) : 25;
    sampling.framesLeft   = sampling.framesTraced;
    sampling.showPeak     = Cmd_Argc() > 3 && Q_atoi(Cmd_Argv(3)) != 0;
    Con_Printf("vr_alloc_sites: tracing the main thread's heap events for %d frames\n", sampling.framesTraced);
    sampling.started = sampling.last = sampling.finished = alloccount::statsThisThread();
    sampling.peakRequests = sampling.peakBytes = 0;
    sampling.peakFrame = sampling.peakHostFrame = 0;
    alloccount::traceBegin();
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_alloc_sites", command_f);
    Cmd_AddCommand("vr_alloc_test", allocsitesTest_f);
    Cmd_AddCommand("vr_heap", heap_f);
    Cmd_AddCommand("vr_heap_sites", heapSites_f);
    VR_CrtHeapHooks(); // (again: on Windows the first allocation installed them; elsewhere this does)
    // A change applies at once (the start-up value: vr_crtheap.c, 0, or MIMALLOC_PURGE_DELAY).
    Cvar_SetCallback(&vr_heap_purge_delay, [](cvar_t* var) { VR_CrtHeapSetPurgeDelay(static_cast<long>(var->value)); });
    Cvar_SetCallback(&vr_heap_thread_tidy, [](cvar_t* var) { jobs::setHeapTidy(static_cast<int>(var->value)); });
}

extern "C" void VR_AllocationFrameEnd()
{
    if (sampling.framesLeft <= 0)
        return;
    const auto now      = alloccount::statsThisThread();
    za::U64    requests = 0;
    for (const auto k :
         {alloccount::Kind::New, alloccount::Kind::Malloc, alloccount::Kind::Calloc, alloccount::Kind::Realloc})
    {
        const int i = static_cast<int>(k);
        requests += now.calls[i] - sampling.last.calls[i];
    }
    const bool retainPeak = requests > sampling.peakRequests;
    if (retainPeak)
    {
        sampling.peakRequests  = requests;
        sampling.peakBytes     = now.requestedBytes - sampling.last.requestedBytes;
        sampling.peakFrame     = sampling.framesTraced - sampling.framesLeft + 1;
        sampling.peakHostFrame = host_framecount;
    }
    alloccount::traceFrameEnd(retainPeak);
    sampling.last = sampling.finished = now;
    if (--sampling.framesLeft > 0)
    {
        return;
    }
    alloccount::traceEnd();
    report();
}

} // namespace qvr::allocsites
