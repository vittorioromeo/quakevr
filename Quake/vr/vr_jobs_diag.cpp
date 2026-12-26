// vr_jobs_diag.cpp -- the thread pool's commands: vr_jobs_info, vr_jobs_sites (each parallelFor site's counters),
// vr_jobs_bench (a small parallelFor split against the caller alone) and vr_jobs_test (its self-test).
// Split from vr_jobs_engine.cpp (a pure move).

#include "common.h"
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "sys.h"
#include "Zancle/Trait/Decay.hpp"
#include "vr_filestamp.hpp"
#include "vr_jobs.hpp"
#include "vr_process.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Algorithm/Count.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Chrono/Time.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Optional.hpp"

#if defined(__linux__)
    #include <dirent.h> // (vr_threads_info: /proc/self/task)
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
#endif

namespace qvr::jobs
{
namespace
{

// A task that is only posted (nobody waits for it): the pool's destructor must run it.
template <typename F>
void postOnly(Pool& p, F&& f)
{
    p.post(detail::JobPtr<detail::Job>{new detail::JobOf<void, ZA_DECAY(F)>(ZA_FORWARD(f))});
}

jobs::Site testSite{"vr_jobs_test"}; // (the self-test's chunks counted)

void sleepMs(int ms)
{
    za::ThisThread::sleepFor(za::milliseconds(ms));
}

// How many different threads ran the items (and whether `self` was one).
[[nodiscard]] za::SizeT distinctThreads(const za::Vector<za::ThreadId>& by)
{
    ankerl::unordered_dense::set<za::U64> ids;
    for (const za::ThreadId id : by)
    {
        ids.insert(id.value());
    }
    return ids.size();
}

} // namespace

void info_f()
{
    const Stats s = stats();
    Con_Printf("vr_jobs: %d workers (%d hardware threads), parallelFor %s\n",
               workers(),
               hardwareThreads(),
               parallel() ? "split between threads" : "on the caller alone (vr_jobs_parallel 0)");
    Con_Printf("  async tasks %zu (%zu run by their waiter); parallelFor %zu split, %zu on the caller alone\n",
               s.tasks,
               s.claimedByWaiter,
               s.loops,
               s.serialLoops);
    Con_Printf("  chunks: %zu by callers, %zu by helpers\n", s.chunksCaller, s.chunksHelpers);
    char now[1024];
    Con_Printf("  %s\n", describeNow(now, sizeof(now)));
}

#if defined(__linux__)
// vr_threads_info [reset] (audit_questcpu; Linux/Android): every thread of the game's process from /proc/self/task: its
// name, the CPU it last ran on, its scheduling policy (0 normal, 1 FIFO, 2 RR), real-time priority and nice, and the
// CPU time it used since the last reset (ms, and % of the wall time since): where the frame's work runs on the Quest.
namespace
{
struct ThreadTimes
{
    za::U32 tid{0};
    za::U64 ticks{0};
};
struct ThreadsInfo
{
    za::Vector<ThreadTimes> base;
    double                  since{0.0};
};
mem::Process<ThreadsInfo> threadsInfo;

struct ThreadStat
{
    za::U32 tid{0};
    char    name[20]{};
    int     cpu{-1}, policy{0}, rtprio{0}, nice{0};
    za::U64 ticks{0};
};

// /proc/self/task/<tid>/stat's fields: (2) the name in parentheses, then (14) utime, (15) stime, (19) nice,
// (39) processor, (40) rt_priority, (41) policy.
[[nodiscard]] bool readThreadStat(za::U32 tid, ThreadStat& out)
{
    char path[64];
    snprintf(path, sizeof(path), "/proc/self/task/%u/stat", static_cast<unsigned>(tid));
    FILE* f = fopen(path, "r");
    if (!f)
    {
        return false;
    }
    char       line[1024];
    const bool got = fgets(line, sizeof(line), f) != nullptr;
    fclose(f);
    const char* open  = got ? strchr(line, '(') : nullptr;
    const char* close = got ? strrchr(line, ')') : nullptr;
    if (!open || !close || close < open)
    {
        return false;
    }
    out.tid = tid;
    q_strlcpy(out.name, open + 1, za::min(sizeof(out.name), static_cast<size_t>(close - open)));
    // fields from (3) on, after ") "
    long long v[40]{};
    int       n = 0;
    for (const char* p = close + 2; *p && n < 40;)
    {
        char* end = nullptr;
        if (n == 0)
        {
            ++n; // (3) the state, a letter
            p = strchr(p, ' ');
            p = p ? p + 1 : "";
            continue;
        }
        v[n++] = strtoll(p, &end, 10);
        if (end == p)
        {
            break;
        }
        p = *end ? end + 1 : end;
    }
    // v[k] is field k + 3
    out.ticks  = static_cast<za::U64>(v[14 - 3] + v[15 - 3]);
    out.nice   = static_cast<int>(v[19 - 3]);
    out.cpu    = static_cast<int>(v[39 - 3]);
    out.rtprio = static_cast<int>(v[40 - 3]);
    out.policy = static_cast<int>(v[41 - 3]);
    return true;
}

[[nodiscard]] za::Vector<ThreadStat> readThreads()
{
    za::Vector<ThreadStat> all;
    if (DIR* d = opendir("/proc/self/task"))
    {
        while (const dirent* e = readdir(d))
        {
            ThreadStat s;
            const long tid = strtol(e->d_name, nullptr, 10);
            if (tid > 0 && readThreadStat(static_cast<za::U32>(tid), s))
            {
                all.pushBack(s);
            }
        }
        closedir(d);
    }
    return all;
}

void threads_f()
{
    const za::Vector<ThreadStat> all  = readThreads();
    const double                 now  = static_cast<double>(za::Clock::nowNanoseconds()) * 1e-9;
    const double                 tick = 1000.0 / static_cast<double>(sysconf(_SC_CLK_TCK)); // ms
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "reset"))
    {
        threadsInfo.base.clear();
        for (const ThreadStat& s : all)
        {
            threadsInfo.base.pushBack(ThreadTimes{s.tid, s.ticks});
        }
        threadsInfo.since = now;
        Con_Printf("vr_threads_info: reset (%d threads)\n", static_cast<int>(all.size()));
        return;
    }
    char allowed[128] = "?";
    if (FILE* f = fopen("/proc/self/status", "r"))
    {
        char line[256];
        while (fgets(line, sizeof(line), f))
        {
            if (!strncmp(line, "Cpus_allowed_list:", 18))
            {
                q_strlcpy(allowed, line + 18 + strspn(line + 18, " \t"), sizeof(allowed));
                allowed[strcspn(allowed, "\r\n")] = 0;
            }
        }
        fclose(f);
    }
    za::U32      ids[64];
    const int    nIds = workerThreadIds(ids, 64);
    const double wall = threadsInfo.since > 0.0 ? now - threadsInfo.since : 0.0;
    Con_Printf("vr_threads_info: %d threads, CPUs allowed %s, main tid %d, %d pool workers, %.2f s since the reset\n",
               static_cast<int>(all.size()),
               allowed,
               static_cast<int>(gettid()),
               nIds,
               wall);
    struct Row
    {
        const ThreadStat* s;
        double            ms;
    };
    za::Vector<Row> rows;
    for (const ThreadStat& s : all)
    {
        za::U64 base = 0;
        for (const ThreadTimes& b : threadsInfo.base)
        {
            base = b.tid == s.tid ? b.ticks : base;
        }
        rows.pushBack(Row{&s, static_cast<double>(s.ticks - za::min(base, s.ticks)) * tick});
    }
    za::quickSort(rows.begin(), rows.end(), [](const Row& a, const Row& b) { return a.ms > b.ms; });
    Con_Printf("  %7s %-16s %3s %3s %5s %4s %9s %6s\n", "tid", "name", "cpu", "pol", "rtpri", "nice", "cpu ms", "% wall");
    for (za::SizeT i = 0; i < rows.size() && i < 24; i++)
    {
        const ThreadStat& s = *rows[i].s;
        if (rows[i].ms <= 0.0 && i >= 8)
        {
            break;
        }
        Con_Printf("  %7u %-16s %3d %3d %5d %4d %9.0f %6.1f\n",
                   static_cast<unsigned>(s.tid),
                   s.name,
                   s.cpu,
                   s.policy,
                   s.rtprio,
                   s.nice,
                   rows[i].ms,
                   wall > 0.0 ? rows[i].ms / (wall * 10.0) : 0.0);
    }
}
} // namespace
#endif

// vr_jobs_sites [reset]: each parallelFor site's counters (vr_jobs.hpp, Site), or every one zeroed.
void sites_f()
{
    const bool reset = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "reset");
    if (!reset)
    {
        Con_Printf("vr_jobs_sites: %d workers, parallelFor %s\n", workers(), parallel() ? "on" : "off");
        Con_Printf("  %-22s %7s %7s %7s %9s %9s %8s %8s %8s %8s %8s %9s %7s\n",
                   "site",
                   "calls",
                   "split",
                   "items",
                   "chk-call",
                   "chk-help",
                   "avg us",
                   "max us",
                   "wait us",
                   "wmax us",
                   "wake us",
                   "wait ms",
                   "c-none");
    }
    for (Site* s = sites(); s; s = s->next)
    {
        if (reset)
        {
            s->calls.storeRelaxed(0u);
            s->split.storeRelaxed(0u);
            s->items.storeRelaxed(0u);
            s->chunksCaller.storeRelaxed(0u);
            s->chunksHelpers.storeRelaxed(0u);
            s->nanoseconds.storeRelaxed(0u);
            s->worstNanoseconds.storeRelaxed(0u);
            s->waitNanoseconds.storeRelaxed(0u);
            s->worstWaitNanoseconds.storeRelaxed(0u);
            s->wakeNanoseconds.storeRelaxed(0u);
            s->woken.storeRelaxed(0u);
            s->callerNone.storeRelaxed(0u);
            continue;
        }
        const za::SizeT calls = s->calls.loadRelaxed();
        const za::SizeT split = s->split.loadRelaxed();
        const za::SizeT woken = s->woken.loadRelaxed();
        const double    per   = calls ? 1.0 / static_cast<double>(calls) : 0.0;
        const double    wait  = static_cast<double>(s->waitNanoseconds.loadRelaxed());
        // (wait: per split call; wake: per call a helper ran in; wait ms: the caller's whole wait since the reset)
        Con_Printf("  %-22s %7zu %7zu %7.1f %9zu %9zu %8.1f %8.1f %8.1f %8.1f %8.1f %9.2f %7zu\n",
                   s->name,
                   calls,
                   s->split.loadRelaxed(),
                   static_cast<double>(s->items.loadRelaxed()) * per,
                   s->chunksCaller.loadRelaxed(),
                   s->chunksHelpers.loadRelaxed(),
                   static_cast<double>(s->nanoseconds.loadRelaxed()) * per / 1e3,
                   static_cast<double>(s->worstNanoseconds.loadRelaxed()) / 1e3,
                   split ? wait / static_cast<double>(split) / 1e3 : 0.0,
                   static_cast<double>(s->worstWaitNanoseconds.loadRelaxed()) / 1e3,
                   woken ? static_cast<double>(s->wakeNanoseconds.loadRelaxed()) / static_cast<double>(woken) / 1e3 : 0.0,
                   wait / 1e6,
                   s->callerNone.loadRelaxed());
    }
    if (reset)
    {
        Con_Printf("vr_jobs_sites: reset\n");
    }
}

void test_f()
{
    // fitCpus replaces the game pool. In particular a map's background AO reads can still be running.
    // Retry between frames so sign-on and rendering can continue, even during a slow disk read.
    if (jobs::pool() && jobs::askedWorkerCount() == 0 && !jobs::idleNow())
    {
        const int now      = static_cast<int>(Sys_DoubleTime());
        const int deadline = Cmd_Argc() == 2 ? Q_atoi(Cmd_Argv(1)) : now + 120;
        if (now < deadline && deadline <= now + 120)
        {
            Cbuf_InsertText(va("wait\nvr_jobs_test %d\n", deadline));
        }
        else
        {
            char state[1024];
            Con_Printf("vr_jobs_test: FAIL game pool did not become idle (%s)\n", jobs::describeNow(state, sizeof(state)));
            testkit::verdict("vr_jobs_test", 0, 1);
        }
        return;
    }
    int        passed = 0, failed = 0;
    const auto check = [&](bool ok, const za::String& what)
    {
        Con_Printf("vr_jobs_test: %s %s\n", ok ? "ok  " : "FAIL", what.cStr());
        (ok ? passed : failed)++;
    };
    const za::ThreadId self = za::ThisThread::getId();
    const za::Clock    clock;

    {
        Pool p{2};
        int  runs = 0;
        Task task;
        bool ok = task.ready();
        for (int i = 1; i <= 128; ++i)
        {
            task.post(p, [](void* context) { ++*static_cast<int*>(context); }, &runs);
            if (!task.ready())
                task.wait();
            ok = ok && task.ready() && runs == i;
        }
        check(ok, "a completed reusable task publishes its result before the next post");
    }

    {
        files::StampAsk ask;
        za::I64         stamp   = -1;
        const auto      receive = [&]
        {
            const za::Clock timer;
            while (!ask.take(stamp))
            {
                if (timer.getElapsedTime().asMicroseconds() > 5000000)
                    return false;
                za::ThisThread::yield();
            }
            return !ask.take(stamp);
        };
        bool          ok       = !ask.take(stamp);
        const za::I64 expected = files::lastWriteTime(".");
        char          path[]   = ".";
        ask.ask(path);
        path[0] = 0;
        ask.ask(path); // ignore until the first result is consumed
        ok = ok && receive() && stamp == expected && expected != 0;
        ask.ask(path);
        check(ok && receive() && stamp == 0, "a reused timestamp query owns its path and publishes each answer once");
    }

    // Start and shutdown: every posted task run before the destructor returns, by more than one worker.
    for (const int n : {1, 2, 3, 8})
    {
        za::Atomic<int>          ran{0};
        za::Vector<za::ThreadId> by(64);
        {
            Pool p{n};
            for (int i = 0; i < 64; i++)
            {
                postOnly(p,
                         [&ran, &by, i]
                {
                    sleepMs(1);
                    by[static_cast<za::SizeT>(i)] = za::ThisThread::getId();
                    ran.fetchAddSeqCst(1);
                });
            }
        }
        const za::SizeT threads = distinctThreads(by);
        check(ran.loadSeqCst() == 64 && (n == 1 ? threads == 1 : threads >= 2) && za::count(by.begin(), by.end(), self) == 0,
              va("%d workers: 64 posted tasks all run by the join, on %d worker threads", n, static_cast<int>(threads)));
    }
    {
        bool ok = true;
        for (int i = 0; i < 50; i++)
        {
            za::Atomic<int> ran{0};
            {
                Pool p{1 + i % 4};
                for (int k = 0; k < i; k++)
                {
                    postOnly(p, [&ran] { ran.fetchAddSeqCst(1); });
                }
            }
            ok = ok && ran.loadSeqCst() == i;
        }
        check(ok, "50 pools made and destroyed at once, with 0..49 tasks queued: every task run");
    }

    Pool pool{4};

    // Every index covered exactly once, whatever the count and the chunk; the chunks counted by the caller and by the
    // helpers (the helpers' as the rest) are exactly the chunks run.
    {
        bool                  ok     = true;
        const za::SizeT       before = testSite.chunksCaller.loadRelaxed() + testSite.chunksHelpers.loadRelaxed();
        za::Atomic<za::SizeT> ran{0};
        for (const za::SizeT count :
             {za::SizeT{0}, za::SizeT{1}, za::SizeT{2}, za::SizeT{7}, za::SizeT{100}, za::SizeT{1000}, za::SizeT{100003}})
        {
            for (const za::SizeT chunk : {za::SizeT{0}, za::SizeT{1}, za::SizeT{3}, za::SizeT{64}, za::SizeT{1000000}})
            {
                za::Vector<za::Atomic<unsigned char>> seen(count + 1); // (each 0)
                za::Atomic<bool>                      bad{false};
                pool.parallelFor(count,
                                 chunk,
                                 [&](za::SizeT b, za::SizeT e)
                {
                    if (b >= e || e > count)
                    {
                        bad.storeSeqCst(true);
                    }
                    for (za::SizeT i = b; i < e; i++)
                    {
                        seen[i].fetchAddSeqCst(1);
                    }
                    ran.fetchAddSeqCst(1u);
                },
                                 true,
                                 &testSite);
                for (za::SizeT i = 0; i < count; i++)
                {
                    ok = ok && seen[i].loadSeqCst() == 1;
                }
                ok = ok && !bad.loadSeqCst() && seen[count].loadSeqCst() == 0;
            }
        }
        const za::SizeT counted = testSite.chunksCaller.loadRelaxed() + testSite.chunksHelpers.loadRelaxed() - before;
        check(ok && counted == ran.loadSeqCst(),
              va("parallelFor: counts 0..100003, chunks auto..1000000: every index once, every range in bounds; %zu chunks "
                 "run, %zu counted",
                 ran.loadSeqCst(),
                 counted));
    }

    // The calling thread takes part, and so do the workers.
    {
        za::Vector<za::ThreadId> by(64);
        pool.parallelFor(64,
                         1,
                         [&](za::SizeT b, za::SizeT e)
        {
            for (za::SizeT i = b; i < e; i++)
            {
                sleepMs(1);
                by[i] = za::ThisThread::getId();
            }
        });
        const za::SizeT mine    = static_cast<za::SizeT>(za::count(by.begin(), by.end(), self));
        const za::SizeT threads = distinctThreads(by);
        check(mine > 0 && mine < 64 && threads >= 3,
              va("the calling thread ran %d of 64 chunks, %d threads in all",
                 static_cast<int>(mine),
                 static_cast<int>(threads)));
    }

    // Every worker busy (blocked): parallelFor still returns, the caller having run every chunk and no other task; its
    // helpers, run later, find their gate shut.
    {
        za::Atomic<int> gate{0};
        za::Atomic<int> blocked{0};
        // Every waiter must leave the gate before this scope ends. The unrelated task
        // can finish on the first worker released while others are still waking up.
        za::Vector<Future<void>> waiters;
        for (int i = 0; i < pool.workers(); i++)
        {
            waiters.pushBack(pool.async([&]
            {
                blocked.fetchAddSeqCst(1);
                while (gate.loadSeqCst() == 0)
                {
                    gate.waitOnceSeqCst(0);
                }
            }));
        }
        while (blocked.loadSeqCst() < pool.workers())
        {
            za::ThisThread::yield();
        }
        // An unrelated task queued behind the blocked ones: the caller must not run it while it waits (B4).
        za::Atomic<int> unrelated{0}; // 1: run by a worker, 2: by the caller
        auto            queued = pool.async([&] { unrelated.storeSeqCst(za::ThisThread::getId() == self ? 2 : 1); });
        const Stats     before = stats();
        za::Atomic<int> mine{0}, total{0};
        pool.parallelFor(1000,
                         10,
                         [&](za::SizeT b, za::SizeT e)
        {
            total.fetchAddSeqCst(static_cast<int>(e - b));
            if (za::ThisThread::getId() == self)
            {
                mine.fetchAddSeqCst(static_cast<int>(e - b));
            }
        });
        const Stats after     = stats();
        const bool  returned  = total.loadSeqCst() == 1000 && mine.loadSeqCst() == 1000;
        const bool  untouched = unrelated.loadSeqCst() == 0;
        gate.storeSeqCst(1);
        gate.notifyAll();
        waiters.clear();
        for (int i = 0; i < 1000 && unrelated.loadSeqCst() == 0; i++)
        {
            sleepMs(1); // (the workers free again: the queued task and the stale helpers run now)
        }
        // The stale helpers found their gate shut: the next call (the gate reused) still covers every item once.
        za::Atomic<int> again{0};
        pool.parallelFor(1000, 10, [&](za::SizeT b, za::SizeT e) { again.fetchAddSeqCst(static_cast<int>(e - b)); });
        check(returned && untouched && unrelated.loadSeqCst() == 1 && again.loadSeqCst() == 1000 &&
                  after.chunksCaller - before.chunksCaller == 100 && after.chunksHelpers == before.chunksHelpers,
              va("every worker blocked: the caller ran all 1000 items (%d chunks) and not the task queued behind (%s); then "
                 "%d of 1000 once freed",
                 static_cast<int>(after.chunksCaller - before.chunksCaller),
                 untouched ? "not run" : "RUN",
                 again.loadSeqCst()));
    }

    // Nested waits: parallelFor in parallelFor (three deep), async waited for inside chunks and tasks, every worker
    // waiting for a task queued behind it (the waiter runs it).
    {
        za::Atomic<long long> sum{0};
        pool.parallelFor(8,
                         1,
                         [&](za::SizeT, za::SizeT)
        {
            pool.parallelFor(8,
                             1,
                             [&](za::SizeT, za::SizeT)
            {
                Future<int> inner = pool.async([&]
                {
                    int s = 0;
                    pool.parallelFor(10, 1, [&](za::SizeT b, za::SizeT e) {
                        sum.fetchAddSeqCst(static_cast<long long>(e - b));
                    });
                    return s + 1;
                });
                sum.fetchAddSeqCst(inner.get());
            });
        });
        check(sum.loadSeqCst() == 8 * 8 * 11,
              va("nested parallelFor x3 with async waits inside: %lld of 704", sum.loadSeqCst()));
    }

    // Every gate taken: calls nested 80 deep (each waits for the one inside), the innermost past Zancle's 64 gates run
    // on their callers alone; the chunks counted (caller's, helpers' as the rest) are still the chunks run.
    {
        struct Deep
        {
            Pool&                 pool;
            za::Atomic<za::SizeT> ran{0};
            void                  go(int depth)
            {
                pool.parallelFor(2,
                                 1,
                                 [&](za::SizeT b, za::SizeT)
                {
                    ran.fetchAddSeqCst(1u);
                    if (b == 0 && depth > 0)
                    {
                        go(depth - 1);
                    }
                },
                                 true,
                                 &testSite);
            }
        };
        Deep            deep{pool};
        const za::SizeT before = testSite.chunksCaller.loadRelaxed() + testSite.chunksHelpers.loadRelaxed();
        deep.go(79);
        const za::SizeT counted = testSite.chunksCaller.loadRelaxed() + testSite.chunksHelpers.loadRelaxed() - before;
        check(deep.ran.loadSeqCst() == 160 && counted == 160,
              va("parallelFor nested 80 deep (past the 64 gates): %zu of 160 chunks run, %zu counted",
                 deep.ran.loadSeqCst(),
                 counted));
    }

    // Every gate taken when a call starts (gridstall: the light grid's probes ran 46 s on the main thread alone while
    // the hull's nested calls held all 64): it starts alone, and its helpers join once a gate is free (it tries again
    // after each of its chunks). Here a worker's calls nested 64 deep hold every gate until the caller's first chunk.
    {
        struct Hold
        {
            Pool&            pool;
            za::Atomic<int>& release;
            void             go(int depth)
            {
                pool.parallelFor(2,
                                 1,
                                 [&](za::SizeT b, za::SizeT)
                {
                    if (b != 0)
                    {
                        return;
                    }
                    if (depth > 0)
                    {
                        go(depth - 1);
                        return;
                    }
                    while (release.loadSeqCst() == 0)
                    {
                        release.waitOnceSeqCst(0);
                    }
                },
                                 true,
                                 &testSite);
            }
        };
        za::Atomic<int> release{0};
        za::Atomic<int> held{0};
        Hold            hold{pool, release};
        auto            holder = pool.async([&]
        {
            hold.go(63);
            held.storeSeqCst(1);
        });
        bool            full   = false;
        for (int i = 0; i < 2000 && !(full = pool.gatesInUse() == 64); i++)
        {
            sleepMs(1);
        }
        za::Atomic<int> mine{0}, total{0};
        pool.parallelFor(100,
                         1,
                         [&](za::SizeT b, za::SizeT e)
        {
            sleepMs(2);
            total.fetchAddSeqCst(static_cast<int>(e - b));
            if (za::ThisThread::getId() == self)
            {
                mine.fetchAddSeqCst(static_cast<int>(e - b));
                release.storeSeqCst(1); // (the gates free after this caller's first chunk)
                release.notifyAll();
            }
        });
        release.storeSeqCst(1);
        release.notifyAll();
        for (int i = 0; i < 2000 && held.loadSeqCst() == 0; i++)
        {
            sleepMs(1);
        }
        check(full && total.loadSeqCst() == 100 && mine.loadSeqCst() < 100 && held.loadSeqCst() == 1,
              va("a call made with every gate taken (%s): %d of 100 chunks by helpers once one was free",
                 full ? "64 of 64" : "timed out",
                 total.loadSeqCst() - mine.loadSeqCst()));
    }
    {
        Pool                    two{2};
        const Stats             before = stats();
        za::Atomic<int>         started{0};
        za::Vector<Future<int>> outer;
        for (int i = 0; i < 2; i++)
        {
            outer.pushBack(two.async([&two, &started, i]
            {
                started.fetchAddSeqCst(1);
                while (started.loadSeqCst() < 2)
                {
                    za::ThisThread::yield(); // both workers taken
                }
                Future<int> inner = two.async([i] { return 10 + i; }); // queued: no worker free
                return inner.get();
            }));
        }
        const int   a = outer[0].get(), b = outer[1].get();
        const Stats s = stats();
        check(a == 10 && b == 11 && s.claimedByWaiter >= before.claimedByWaiter + 2,
              "every worker waiting for a task queued behind it: each ran its own");
    }

    // The same results whatever the thread count (partial sums per item, reduced in order).
    {
        const auto run = [](Pool* p, bool par)
        {
            za::Vector<float> part(997);
            const auto        body = [&](za::SizeT b, za::SizeT e)
            {
                for (za::SizeT i = b; i < e; i++)
                {
                    float s = 0.f;
                    for (int k = 1; k < 2000; k++)
                    {
                        s += za::sin(static_cast<float>(i * 7919 + static_cast<za::SizeT>(k))) / static_cast<float>(k);
                    }
                    part[i] = s;
                }
            };
            if (p)
            {
                p->parallelFor(part.size(), 0, body, par);
            }
            else
            {
                body(0, part.size());
            }
            float total = 0.f;
            for (const float v : part)
            {
                total += v;
            }
            return total;
        };
        const float serial = run(nullptr, false);
        bool        same   = true;
        for (const int n : {1, 2, 5, 16})
        {
            Pool p{n};
            same = same && run(&p, true) == serial && run(&p, false) == serial;
        }
        check(same,
              va("float reductions with 1, 2, 5, 16 workers, parallel or not: bit for bit the serial one (%.9g)", serial));
    }

    // A pool destroyed with work queued: all of it run, a Future made before still gives its value.
    {
        za::Atomic<int> ran{0};
        Future<int>     kept;
        {
            Pool p{2};
            for (int i = 0; i < 100; i++)
            {
                postOnly(p,
                         [&ran]
                {
                    sleepMs(1);
                    ran.fetchAddSeqCst(1);
                });
            }
            kept = p.async([] { return 42; });
        }
        check(ran.loadSeqCst() == 100 && kept.ready() && kept.get() == 42,
              "destroyed with 100 tasks queued: every one run, its Future ready");
    }

    // The game's pool.
    {
        Pool* g = jobs::pool();
        int   v = 0;
        if (g)
        {
            v = jobs::async([] { return 7; }).get();
        }
        check(g && jobs::workers() > 0 && v == 7,
              va("the game's pool: %d workers (%d hardware threads)", jobs::workers(), jobs::hardwareThreads()));
    }

    // fitCpus (mixstall): the game's pool follows the CPUs' count only once it has held and the pool is idle, and a
    // pool sized by name is left alone. (The counts here are the test's own: fitCpusLook.)
    if (jobs::pool() && jobs::askedWorkerCount() == 0)
    {
        const int  w0    = jobs::workers();
        const int  other = w0 > 1 ? w0 - 1 : w0 + 1;
        const int  third = other + 1 == w0 ? w0 + 1 : other + 1;
        const auto looks = [](int usable, int times)
        {
            int made = 0;
            for (int i = 0; i < times; i++)
            {
                made += jobs::fitCpusLook(usable) ? 1 : 0;
            }
            return made;
        };
        const auto settle = []
        {
            for (int i = 0; i < 500 && !jobs::idleNow(); i++)
            {
                sleepMs(1);
            }
            return jobs::idleNow();
        };
        const bool idle0 = settle();
        int made = looks(other, 2) + looks(w0, 1) + looks(other, 2) + looks(w0, 1) + looks(other, 1) + looks(third, 2) +
                   looks(w0, 1);
        check(idle0 && made == 0 && jobs::workers() == w0,
              va("fitCpus: a CPU count that flickers (%d, %d, %d: never the same in 3 looks) makes no new pool",
                 w0,
                 other,
                 third));

        {
            za::Atomic<int>           go{0};
            constexpr int             maxHeld = 40;
            za::Optional<Future<int>> held[maxHeld];
            const int                 n = za::min(w0 + 2, maxHeld);
            for (int i = 0; i < n; i++)
            {
                held[i].emplace(jobs::async([&go]
                {
                    while (!go.loadSeqCst())
                    {
                        sleepMs(1);
                    }
                    return 1;
                }));
            }
            sleepMs(5);
            const bool busy = !jobs::idleNow();
            made            = looks(other, 8);
            const bool left = made == 0 && jobs::workers() == w0;
            go.storeSeqCst(1);
            int sum = 0;
            for (int i = 0; i < n; i++)
            {
                sum += held[i]->get();
            }
            const bool idle = settle();
            made            = looks(other, 1);
            const int v     = jobs::async([] { return 7; }).get();
            check(busy && left && sum == n && idle && made == 1 && jobs::workers() == other && v == 7,
                  va("fitCpus: with %d jobs running and queued the pool is left as it is (8 looks); once idle it is made "
                     "again, %d workers, and runs a job",
                     n,
                     other));
        }

        settle();
        made             = looks(w0, 2);
        const bool early = made == 0 && jobs::workers() == other;
        made             = looks(w0, 1);
        check(early && made == 1 && jobs::workers() == w0,
              va("fitCpus: a count that holds for 3 looks is followed, once (%d workers again)", w0));

        Cvar_SetValue("vr_jobs_threads", static_cast<float>(other));
        const bool asked = jobs::askedWorkerCount() == other && jobs::workers() == other;
        made             = looks(w0, 8);
        const bool kept  = made == 0 && jobs::workers() == other;
        Cvar_SetValue("vr_jobs_threads", 0.f);
        check(asked && kept && jobs::askedWorkerCount() == 0 && jobs::workers() > 0,
              va("fitCpus: a pool sized by name (vr_jobs_threads %d) is left alone (8 looks); 0 again: %d workers",
                 other,
                 jobs::workers()));

        // After repeated pool changes workers can be past the diagnostic slot limit. With just one
        // running job the queue is empty, but the pool must still be busy.
        za::Atomic<int> started{0}, release{0};
        auto            running = jobs::async([&]
        {
            started.storeSeqCst(1);
            while (!release.loadSeqCst())
            {
                sleepMs(1);
            }
            return 1;
        });
        for (int i = 0; i < 500 && !started.loadSeqCst(); i++)
        {
            sleepMs(1);
        }
        const bool active = started.loadSeqCst() && !jobs::idleNow();
        char       snapshot[2048];
        const bool traced = q_strcasestr(jobs::describeNow(snapshot, sizeof(snapshot)), "vr_jobs_diag.cpp") != nullptr;
        release.storeSeqCst(1);
        const int result = running.get();
        check(traced, "fitCpus: worker site visible after pool replacements");
        check(active && result == 1 && settle(), "fitCpus: a single running job prevents a pool restart");
    }
    else
    {
        Con_Printf("vr_jobs_test: fitCpus's checks left out (the pool is sized by name: vr_jobs_threads)\n");
    }

    Con_Printf("vr_jobs_test: took %.0f ms\n", static_cast<double>(clock.getElapsedTime().asMicroseconds()) / 1e3);
    testkit::verdict("vr_jobs_test", passed, failed);
}

// vr_jobs_bench [reps]: what a small parallelFor costs against the caller alone. For n items of w microseconds each
// (busy work, chunks of one), the median wall time of a call, serial and split, with a 2 ms sleep between calls (the
// workers asleep, as between a frame's calls); n and w as the game's small loops have them (vr_jobs_sites).
void bench_f()
{
    Pool* const p = pool();
    if (!p)
    {
        Con_Printf("vr_jobs_bench: no pool\n");
        return;
    }
    const int  reps = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 5, 2000) : 60;
    const auto spin = [](int us)
    {
        const za::I64 until = za::Clock::nowNanoseconds() + static_cast<za::I64>(us) * 1000;
        while (za::Clock::nowNanoseconds() < until)
        {
        }
    };
    za::Vector<double> times;
    const auto         median = [&](int n, int w, bool split)
    {
        times.clear();
        for (int r = 0; r < reps; r++)
        {
            sleepMs(2);
            const za::I64 t0 = za::Clock::nowNanoseconds();
            p->parallelFor(static_cast<za::SizeT>(n),
                           1,
                           [&](za::SizeT b, za::SizeT e)
            {
                for (za::SizeT i = b; i < e; i++)
                {
                    spin(w);
                }
            },
                           split);
            times.pushBack(static_cast<double>(za::Clock::nowNanoseconds() - t0) / 1e3);
        }
        za::quickSort(times.begin(), times.end(), [](double a, double b) { return a < b; });
        return times[times.size() / 2];
    };
    Con_Printf("vr_jobs_bench: %d workers, median of %d calls (us)\n", p->workers(), reps);
    Con_Printf("  %5s %5s %9s %9s %7s\n", "items", "w us", "serial", "split", "gain");
    for (const int n : {2, 3, 4, 8, 21})
    {
        for (const int w : {0, 1, 2, 5, 10, 20, 50})
        {
            const double serial = median(n, w, false), split = median(n, w, true);
            Con_Printf("  %5d %5d %9.1f %9.1f %+7.1f\n", n, w, serial, split, serial - split);
        }
    }
}


void registerDiagCommands()
{
    Cmd_AddCommand("vr_jobs_info", info_f);
    Cmd_AddCommand("vr_jobs_test", test_f);
    Cmd_AddCommand("vr_jobs_sites", sites_f);
    Cmd_AddCommand("vr_jobs_bench", bench_f);
#if defined(__linux__)
    Cmd_AddCommand("vr_threads_info", threads_f); // (audit_questcpu)
#endif
}

} // namespace qvr::jobs
