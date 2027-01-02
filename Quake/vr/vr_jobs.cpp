// vr_jobs.cpp -- see vr_jobs.hpp. No engine headers here.

#include "vr_jobs.hpp"
#include "Zancle/Base/Assert.hpp"
#include "Zancle/Base/SourceLocation.hpp"
#include "vr_crtheap.h"
#include "vr_platform.h"
#include "vr_tracy.h"
#include "vr_process.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/ParallelFor.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Concurrency/ThreadPool.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <stdio.h> // (snprintf: describeNow, the stall line)
#if defined(__linux__)
    #include <sys/prctl.h>    // (adoptThread: the workers' names)
    #include <sys/resource.h> // (adoptThread: setpriority)
    #include <unistd.h>       // (gettid)
#endif

namespace qvr::jobs
{
namespace
{

struct Counters
{
    za::Atomic<za::SizeT> tasks, claimedByWaiter, loops, serialLoops, chunksCaller, chunksHelpers;
};
using MO = za::MemoryOrder;

// What each worker runs now (describeNow): where its job was posted (line > 0) or its parallelFor's site (line 0),
// and since when. A worker takes its slot with its first job (the pool's workers, and a thread that ran queued jobs
// while the pool was destroyed). Return the slot when the thread exits, including on pool replacement.
constexpr int maxBusy = 64;
struct Busy
{
    za::Atomic<int>         owned{0};
    za::Atomic<const char*> what{nullptr};
    za::Atomic<unsigned>    line{0};
    za::Atomic<za::I64>     since{0};
};
struct Pools
{
    Counters                          counters;
    za::Atomic<Pool*>                 game{nullptr};
    za::Atomic<bool>                  parallelOn{true};
    Busy                              busy[maxBusy];
    za::Atomic<za::SizeT>             pendingTasks{0};
    za::Atomic<void (*)(const char*)> stallReport{nullptr};
    Site*                             siteList{}; // constant initialization before any registered site's constructor
#ifdef QVR_TRACY
    za::Atomic<unsigned> tracyQueued{0};
#endif
};
constinit mem::Process<Pools> pools;
struct BusySlot
{
    Busy* slot{nullptr};

    BusySlot()
    {
        for (Busy& entry : pools.busy)
        {
            int free = 0;
            if (entry.owned.compareExchangeStrong<MO::Acquire, MO::Relaxed>(free, 1))
            {
                slot = &entry;
                break;
            }
        }
    }

    ~BusySlot()
    {
        if (slot)
        {
            slot->owned.storeRelease(0);
        }
    }
};

thread_local BusySlot worker; // seat-shared: one diagnostic slot per worker thread

// Marks this worker busy with `what` while it lives (then puts back what it was busy with: a nested call's chunk).
class BusyScope
{
public:
    BusyScope(const char* what, unsigned line) noexcept
    {
        b = worker.slot;
        if (!b)
        {
            return;
        }
        prevWhat  = b->what.loadRelaxed();
        prevLine  = b->line.loadRelaxed();
        prevSince = b->since.loadRelaxed();
        b->since.storeRelaxed(za::Clock::nowNanoseconds());
        b->line.storeRelaxed(line);
        b->what.storeRelease(what ? what : "?");
    }
    ~BusyScope()
    {
        if (b)
        {
            b->since.storeRelaxed(prevSince);
            b->line.storeRelaxed(prevLine);
            b->what.storeRelease(prevWhat);
        }
    }
    BusyScope(const BusyScope&)            = delete;
    BusyScope& operator=(const BusyScope&) = delete;

private:
    Busy*       b{nullptr};
    const char* prevWhat{nullptr};
    unsigned    prevLine{0};
    za::I64     prevSince{0};
};

} // namespace

struct Pool::Impl
{
    int                          workers{1};
    za::ParallelForSlots         loops; // parallelFor's gates (Zancle's: a helper that starts late finds its gate shut)
    za::Optional<za::ThreadPool> threads; // reset first (~Pool): every task run, the workers joined
};

// ----------------------------------------------------------------------------

bool detail::Job::claimAndRun() noexcept
{
    int expected = 0;
    if (!phase.compareExchangeStrong<MO::Acquire, MO::Relaxed>(expected, 1))
    {
        return false;
    }
    QVR_TRACY_SCOPE(scope, "Job execute");
#ifdef QVR_TRACY
    if (file)
    {
        VR_TracyJobText(tracyFrom, file, line); // where it was posted (the viewer groups by it: Find Zone)
    }
#endif
    execute();
    pools.counters.tasks.fetchAddRelaxed(1u);
    phase.storeRelease(2);
    phase.notifyAll();
    return true;
}

void detail::Job::wait() noexcept
{
    QVR_TRACY_SCOPE(scope, "Job wait or claim");
    if (claimAndRun())
    {
        pools.counters.claimedByWaiter.fetchAddRelaxed(1u);
        return;
    }
    for (int p; (p = phase.loadAcquire()) != 2;)
    {
        QVR_TRACY_SCOPE(scope, "Job blocking wait");
        phase.waitOnceAcquire(p);
    }
}

// ----------------------------------------------------------------------------

Pool::Pool(int workers) : impl{za::makeUnique<Impl>()}
{
    impl->workers = za::max(workers, 1);
    impl->threads.emplace(static_cast<za::SizeT>(impl->workers));
}

Pool::~Pool()
{
    impl->threads.reset(); // (the helpers still queued run here: they find their gates shut; then the gates go)
}

int Pool::workers() const noexcept
{
    return impl->workers;
}

za::SizeT Pool::helpersQueued() const noexcept
{
    return static_cast<za::SizeT>(impl->loops.getOutstandingHelpers());
}

za::SizeT Pool::gatesInUse() const noexcept
{
    return impl->loops.getSlotsInUse();
}

void Pool::post(detail::JobPtr<detail::Job> job)
{
    QVR_TRACY_SCOPE(scope, "Job enqueue");
#ifdef QVR_TRACY
    VR_TracyPlot("Job queue entries", pools.tracyQueued.fetchAddRelaxed(1) + 1);
#endif
    pools.pendingTasks.fetchAddRelaxed(1u);
    impl->threads->post([job = ZA_MOVE(job)]
    {
        VR_TracyThreadName("Quake VR worker");
#ifdef QVR_TRACY
        VR_TracyPlot("Job queue entries", pools.tracyQueued.fetchSubRelaxed(1) - 1);
#endif
        const BusyScope busyNow{job->file, job->line};
        job->claimAndRun();
        pools.pendingTasks.fetchSubRelease(1u);
        VR_CrtHeapThreadTidy(); // (the worker's own heap, at most once a vr_heap_thread_tidy: vr_crtheap.h)
    });
}

// ----------------------------------------------------------------------------

// The Task's job, kept by the Task's own reference (never deleted by the pool). A post whose job the waiter ran leaves
// its pool task queued: it finds the job claimed and does nothing, or, if the Task was posted again meanwhile, runs
// that post (the later pool task then finds it claimed): one run a post either way.
struct Task::Job final : detail::Job
{
    void (*fn)(void*){nullptr};
    void* context{nullptr};

    void execute() noexcept override
    {
        fn(context);
    }
};

Task::Task() : job{new Job}
{
    job->phase.storeRelaxed(2); // (idle: nothing posted)
}

Task::~Task()
{
    wait();
}

void detail::Job::note(const char* fileName, unsigned lineNumber) noexcept
{
#ifdef QVR_TRACY
    tracyFrom = VR_TracyCurrentName();
#endif
    file = fileName;
    line = lineNumber;
}

void Task::post(Pool& pool, void (*fn)(void*), void* context, const za::SourceLocation where)
{
    ZA_ASSERT(job->phase.loadAcquire() == 2);
    QVR_JOBS_NOTE(job);
    job->fn      = fn;
    job->context = context;
    job->phase.storeRelease(0);
    pool.post(detail::JobPtr<detail::Job>{job});
}

bool Task::ready() const noexcept
{
    return job->phase.loadAcquire() == 2;
}

void Task::wait() noexcept
{
    job->wait();
}

// ----------------------------------------------------------------------------

namespace
{

// What a call adds to its site's counters (vr_jobs_sites).
void record(Site* site, za::SizeT items, bool split, za::SizeT caller, za::SizeT helpers, za::I64 since)
{
    if (!site)
    {
        return;
    }
    const za::U64 ns = static_cast<za::U64>(za::max<za::I64>(za::Clock::nowNanoseconds() - since, 0));
    site->calls.fetchAddRelaxed(1u);
    site->split.fetchAddRelaxed(split ? 1u : 0u);
    site->items.fetchAddRelaxed(items);
    site->chunksCaller.fetchAddRelaxed(caller);
    site->chunksHelpers.fetchAddRelaxed(helpers);
    site->nanoseconds.fetchAddRelaxed(ns);
    for (za::U64 worst = site->worstNanoseconds.loadRelaxed();
         ns > worst && !site->worstNanoseconds.compareExchangeWeak<MO::Relaxed, MO::Relaxed>(worst, ns);)
    {
    }
}

// jobpool3: a split call's join wait and its first helper's start (vr_jobs_sites' "wait" and "wake" columns).
void recordJoin(Site* site, za::I64 since, za::I64 callerDone, za::I64 firstHelper, za::SizeT mine)
{
    if (!site)
    {
        return;
    }
    site->callerNone.fetchAddRelaxed(mine == 0 ? 1u : 0u);
    const za::U64 wait = static_cast<za::U64>(za::max<za::I64>(za::Clock::nowNanoseconds() - callerDone, 0));
    site->waitNanoseconds.fetchAddRelaxed(wait);
    for (za::U64 worst = site->worstWaitNanoseconds.loadRelaxed();
         wait > worst && !site->worstWaitNanoseconds.compareExchangeWeak<MO::Relaxed, MO::Relaxed>(worst, wait);)
    {
    }
    if (firstHelper != 0)
    {
        site->woken.fetchAddRelaxed(1u);
        site->wakeNanoseconds.fetchAddRelaxed(static_cast<za::U64>(za::max<za::I64>(firstHelper - since, 0)));
    }
}


constexpr za::I64 stallNanoseconds = 1'000'000'000; // a split call's caller alone this long: stallReport

// The stall line (stallReport): the call's caller has run alone over a second (`during`), or the call has ended.
void reportStall(const char* name, za::SizeT mine, za::SizeT chunks, za::I64 start, za::SizeT gatesAtStart, bool during) noexcept
{
    void (*const report)(const char*) = pools.stallReport.loadAcquire();
    if (!report)
    {
        return;
    }
    char         now[1024];
    char         line[1280];
    const double s = static_cast<double>(za::Clock::nowNanoseconds() - start) * 1e-9;
    if (during)
    {
        describeNow(now, sizeof(now));
        snprintf(line,
                 sizeof(line),
                 "parallelFor \"%s\": %.1f s with no helper (%zu of %zu chunks run by its caller; %zu of 64 gates in use at its "
                 "start); %s",
                 name,
                 s,
                 mine,
                 chunks,
                 gatesAtStart,
                 now);
    }
    else
    {
        snprintf(line,
                 sizeof(line),
                 "parallelFor \"%s\": ended after %.1f s, %zu of %zu chunks by helpers",
                 name,
                 s,
                 chunks - mine,
                 chunks);
    }
    report(line);
}

} // namespace

Site::Site(const char* name) noexcept : name{name}, next{pools.siteList}
{
    pools.siteList = this;
}

Site* sites() noexcept
{
    return pools.siteList;
}

void Pool::parallelFor(za::SizeT count, za::SizeT chunk, FunctionRef<void(za::SizeT, za::SizeT)> body, bool parallel, Site* site) noexcept
{
    QVR_TRACY_SCOPE(scope, "Job parallel dispatch and join");
    if (site)
        VR_TracyText(site->name);
    if (count == 0)
    {
        return;
    }
    const za::I64   since   = site ? za::Clock::nowNanoseconds() : 0;
    const za::SizeT threads = static_cast<za::SizeT>(impl->workers) + 1;
    if (chunk == 0)
    {
        // (za::parallelFor's default until upstream #57; its own now aims at ~4096-item chunks, 4-16 per thread, for
        // cheap items: ours are few and costly, so a quarter of an even share stays, and za::parallelFor gets it)
        chunk = za::max<za::SizeT>(count / (threads * 4), 1);
    }
    const za::SizeT chunks = (count - 1) / chunk + 1;

    if (!parallel || chunks == 1)
    {
        // The same chunks, in order, on this thread.
        pools.counters.serialLoops.fetchAddRelaxed(1u);
        pools.counters.chunksCaller.fetchAddRelaxed(chunks);
        QVR_TRACY_SCOPE(serialScope, "Job serial chunks"); // (the work itself, apart from the dispatch's self time)
        for (za::SizeT begin = 0; begin < count; begin += chunk)
        {
            body(begin, za::min(begin + chunk, count));
        }
        record(site, count, false, chunks, 0, since);
        return;
    }

    // Zancle's (B4, upstream bef08e826): the caller takes chunks too and, once none is left, waits only for the helpers
    // running one; a helper that starts later (queued behind other work) finds its gate shut and returns. The caller
    // never runs anyone else's task. With every gate taken (64 calls under way at once), the caller runs it alone.
    // The helpers' chunks are the rest: every chunk runs exactly once, and za::parallelFor makes `chunks` of them (the
    // same (count - 1) / chunk + 1 for the explicit chunk passed; with every gate taken the caller runs all of them).
    // Only the caller writes `mine` (no atomic per chunk: most calls have chunk 1); a helper only reads the id.
    pools.counters.loops.fetchAddRelaxed(1u);
    const za::ThreadId  caller = za::ThisThread::getId();
    const char* const   name   = site ? site->name : "parallelFor";
    const za::I64       start  = site ? since : za::Clock::nowNanoseconds();
    za::SizeT           mine   = 0;
    za::Atomic<bool>    helped{false};        // (a helper ran a chunk)
    bool                stalled      = false; // (the caller said it ran alone over a second: stallReport)
    const za::SizeT     gatesAtStart = impl->loops.getSlotsInUse();
    za::I64             callerDone   = start; // (the caller's last chunk's end: recordJoin)
    za::Atomic<za::I64> firstHelper{0};       // (the first helper chunk's start, sites only: recordJoin)
    za::parallelFor(*impl->threads,
                    impl->loops,
                    count,
                    [&](za::SizeT begin, za::SizeT end)
    {
        VR_TracyThreadName("Quake VR worker");
        QVR_TRACY_SCOPE(scope, "Job parallel chunk");
        VR_TracyText(name);
        if (za::ThisThread::getId() == caller)
        {
            body(begin, end);
            mine++;
            // (the clock read only for a site's join time or a stall still to report: gemrev4 4.7)
            const bool stallOpen = !stalled && !helped.loadRelaxed();
            if (site || stallOpen)
            {
                callerDone = za::Clock::nowNanoseconds();
            }
            if (stallOpen && callerDone - start > stallNanoseconds)
            {
                stalled = true;
                reportStall(name, mine, chunks, start, gatesAtStart, true);
            }
        }
        else
        {
            {
                const BusyScope busyNow{name, 0};
                if (site && !helped.loadRelaxed())
                {
                    za::I64 none = 0;
                    firstHelper.compareExchangeStrong<MO::Relaxed, MO::Relaxed>(none, za::Clock::nowNanoseconds());
                }
                helped.storeRelaxed(true);
                body(begin, end);
            }
            VR_CrtHeapThreadTidy(); // (a helper's own heap, at most once a vr_heap_thread_tidy)
        }
    },
                    chunk);
    ZA_ASSERT(mine <= chunks);
    if (stalled)
    {
        reportStall(name, mine, chunks, start, gatesAtStart, false);
    }
    pools.counters.chunksCaller.fetchAddRelaxed(mine);
    pools.counters.chunksHelpers.fetchAddRelaxed(chunks - mine);
    record(site, count, true, mine, chunks - mine, since);
    recordJoin(site, since, callerDone, firstHelper.loadRelaxed(), mine);
}

// ----------------------------------------------------------------------------

za::I64 deadlineIn(double ms) noexcept
{
    return za::Clock::nowNanoseconds() + static_cast<za::I64>(ms * 1e6);
}

bool pauseBefore(za::I64 deadlineNs) noexcept
{
    if (za::Clock::nowNanoseconds() >= deadlineNs)
    {
        return false;
    }
    za::ThisThread::yield();
    return true;
}

int hardwareThreads() noexcept
{
    return static_cast<int>(za::ThreadPool::getOptimalThreadCount());
}

namespace
{
// audit_questcpu: the workers' kernel thread ids (noteWorkers), read on the main thread once their tasks are joined.
struct WorkerIds
{
    za::Atomic<int>     arrived{0};
    za::Atomic<za::U32> generation{0};
    int                 count{0};
    za::U32             tids[64]{};
};
mem::Process<WorkerIds> workerIds;

#if defined(__linux__)
// One task a worker, each held until every worker has taken one (at most 200 ms), so no worker takes two: each names
// its thread and notes its id. The caller waits for all of them to start before joining (a join would run a task
// not yet started on this thread).
void noteWorkers(Pool& p, int n)
{
    n = za::min(n, 64);
    workerIds.arrived.storeSeqCst(0);
    workerIds.count                       = 0;
    const auto                    mainTid = static_cast<za::U32>(gettid());
    za::Optional<Future<za::U32>> started[64];
    for (int k = 0; k < n; k++)
    {
        started[k].emplace(p.async([n]
        {
            const auto tid = static_cast<za::U32>(gettid());
            const int  k   = workerIds.arrived.fetchAddSeqCst(1);
            char       name[16];
            snprintf(name, sizeof(name), "qvr job %d", k);
            adoptThread(name, workerNice);
            const za::I64 until = za::Clock::nowNanoseconds() + 200'000'000;
            while (workerIds.arrived.loadSeqCst() < n && za::Clock::nowNanoseconds() < until)
            {
                za::ThisThread::yield();
            }
            return tid;
        }));
    }
    const za::I64 until = za::Clock::nowNanoseconds() + 400'000'000;
    while (workerIds.arrived.loadSeqCst() < n && za::Clock::nowNanoseconds() < until)
    {
        za::ThisThread::yield();
    }
    for (int k = 0; k < n; k++)
    {
        const za::U32 tid  = started[k]->get();
        bool          seen = tid == mainTid;
        for (int i = 0; i < workerIds.count && !seen; i++)
        {
            seen = workerIds.tids[i] == tid;
        }
        if (!seen)
        {
            workerIds.tids[workerIds.count++] = tid;
        }
    }
    workerIds.generation.fetchAddSeqCst(1);
}
#endif
} // namespace

int workerThreadIds(za::U32* out, int max) noexcept
{
    const int n = za::min(workerIds.count, max);
    for (int i = 0; i < n; i++)
    {
        out[i] = workerIds.tids[i];
    }
    return n;
}

za::U32 poolGeneration() noexcept
{
    return workerIds.generation.loadSeqCst();
}

void init(int workers)
{
    if (pools.game.loadSeqCst())
    {
        return;
    }
    const int n = workers > 0 ? workers : za::min(static_cast<int>(za::ThreadPool::getOptimalWorkerCount()), 31);
    setHeapTidy(VR_CrtHeapThreadTidyPeriod()); // (before the workers start: they take the idle hook from the first wait)
    pools.game.storeSeqCst(new Pool{n});
#if defined(__linux__)
    noteWorkers(*pools.game.loadSeqCst(), n);
#endif
}

void shutdown()
{
    // Null first: a task still running during the join finds no pool (its parallelFor runs on its own thread).
    delete pools.game.exchangeSeqCst(nullptr);
}

void restart(int workers)
{
    shutdown();
    init(workers);
}

bool idleNow() noexcept
{
    // BusyScope is diagnostic only. After pool restarts a worker may have no slot, and
    // a task must stay visible even between leaving the queue and starting its work.
    if (pools.pendingTasks.loadAcquire() != 0)
    {
        return false;
    }
    const Pool* p = pool();
    return !p || (p->helpersQueued() == 0 && p->gatesInUse() == 0);
}

void adoptThread(const char* name, int nice) noexcept
{
#if defined(__linux__)
    prctl(PR_SET_NAME, name, 0, 0, 0);
    setpriority(PRIO_PROCESS, static_cast<id_t>(gettid()), nice); // (refused: it keeps its maker's)
#else
    (void)name;
    if (nice < workerNice)
    {
        plat::aheadOfWorkers();
    }
#endif
}

za::UniquePtr<Pool> makeLane(const char* name, int nice)
{
    za::UniquePtr<Pool> lane = za::makeUnique<Pool>(1);
    // (only posted: nobody waits for it, so only the lane's thread runs it, before anything posted after it)
    auto adopt = [name, nice] { adoptThread(name, nice); };
    lane->post(detail::JobPtr<detail::Job>{new detail::JobOf<void, decltype(adopt)>(ZA_MOVE(adopt))});
    return lane;
}

void setHeapTidy(int milliseconds)
{
    VR_CrtHeapSetThreadTidy(milliseconds);
    za::ThreadPool::setIdleHook(milliseconds > 0 ? &VR_CrtHeapIdleTidy : nullptr, milliseconds);
}

Pool* pool() noexcept
{
    return pools.game.loadAcquire();
}

int workers() noexcept
{
    const Pool* p = pool();
    return p ? p->workers() : 0;
}

void setParallel(bool on) noexcept
{
    pools.parallelOn.storeRelaxed(on);
}

const char* describeNow(char* out, za::SizeT size) noexcept
{
    const Pool*   p   = pool();
    const za::I64 now = za::Clock::nowNanoseconds();
    // The busy workers grouped by what they run (where a job was posted is its file's name and line).
    struct Group
    {
        const char* what;
        unsigned    line;
        int         count;
        za::I64     longest;
    };
    Group groups[maxBusy];
    int   nGroups = 0, nBusy = 0;
    for (int i = 0; i < maxBusy; i++)
    {
        const char* what = pools.busy[i].what.loadAcquire();
        if (!what)
        {
            continue;
        }
        const unsigned line = pools.busy[i].line.loadRelaxed();
        const za::I64  took = now - pools.busy[i].since.loadRelaxed();
        nBusy++;
        int g = 0;
        while (g < nGroups && !(groups[g].what == what && groups[g].line == line))
        {
            g++;
        }
        if (g == nGroups)
        {
            groups[nGroups++] = Group{what, line, 0, 0};
        }
        groups[g].count++;
        groups[g].longest = za::max(groups[g].longest, took);
    }
    za::SizeT used = static_cast<za::SizeT>(
        snprintf(out,
                 size,
                 "pool: %zu tasks pending and %zu helpers queued, %zu of 64 gates, %d of %d workers busy",
                 pools.pendingTasks.loadRelaxed(),
                 p ? p->helpersQueued() : 0,
                 p ? p->gatesInUse() : 0,
                 nBusy,
                 p ? p->workers() : 0));
    for (int g = 0; g < nGroups && used < size; g++)
    {
        const char* what = groups[g].what;
        for (const char* c = what; *c; c++)
        {
            if (*c == '/' || *c == '\\')
            {
                what = c + 1; // (a file's name without its folders)
            }
        }
        char at[16] = "";
        if (groups[g].line)
        {
            snprintf(at, sizeof(at), ":%u", groups[g].line);
        }
        used += static_cast<za::SizeT>(
            snprintf(out + used,
                     size - used,
                     "%s %s%s x%d (%.1f s)",
                     g ? "," : ":",
                     what,
                     at,
                     groups[g].count,
                     static_cast<double>(groups[g].longest) * 1e-9));
    }
    return out;
}

void setStallReport(void (*report)(const char* line)) noexcept
{
    pools.stallReport.storeRelease(report);
}

bool parallel() noexcept
{
    return pools.parallelOn.loadRelaxed();
}

Stats stats() noexcept
{
    Stats s;
    s.tasks           = pools.counters.tasks.loadRelaxed();
    s.claimedByWaiter = pools.counters.claimedByWaiter.loadRelaxed();
    s.loops           = pools.counters.loops.loadRelaxed();
    s.serialLoops     = pools.counters.serialLoops.loadRelaxed();
    s.chunksCaller    = pools.counters.chunksCaller.loadRelaxed();
    s.chunksHelpers   = pools.counters.chunksHelpers.loadRelaxed();
    return s;
}

void parallelFor(Site& site, za::SizeT count, za::SizeT chunk, FunctionRef<void(za::SizeT, za::SizeT)> body, bool split) noexcept
{
    if (Pool* p = pool())
    {
        p->parallelFor(count, chunk, body, split && parallel(), &site);
        return;
    }
    // No pool (before VR_ServerInit, after VR_ServerShutdown): the caller alone, as Pool's serial path.
    if (count == 0)
    {
        return;
    }
    const za::I64 since = za::Clock::nowNanoseconds();
    if (chunk == 0)
    {
        chunk = count;
    }
    pools.counters.serialLoops.fetchAddRelaxed(1u);
    for (za::SizeT begin = 0; begin < count; begin += chunk)
    {
        body(begin, za::min(begin + chunk, count));
    }
    record(&site, count, false, (count - 1) / chunk + 1, 0, since);
}

} // namespace qvr::jobs
