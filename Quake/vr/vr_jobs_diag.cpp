// vr_jobs_diag.cpp -- the thread pool's commands: vr_jobs_info, vr_jobs_sites (each parallelFor site's counters),
// vr_jobs_bench (a small parallelFor split against the caller alone) and vr_jobs_test (its self-test).
// Split from vr_jobs_engine.cpp (a pure move).

#include "common.h"
#include "cmd.h"
#include "console.h"
#include "Zancle/Trait/Decay.hpp"
#include "vr_jobs.hpp"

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
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"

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

Site testSite{"vr_jobs_test"}; // (the self-test's chunks counted)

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
    int        passed = 0, failed = 0;
    const auto check = [&](bool ok, const za::String& what)
    {
        Con_Printf("vr_jobs_test: %s %s\n", ok ? "ok  " : "FAIL", what.cStr());
        (ok ? passed : failed)++;
    };
    const za::ThreadId self = za::ThisThread::getId();
    const za::Clock    clock;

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
        for (int i = 0; i < pool.workers(); i++)
        {
            postOnly(pool,
                     [&]
            {
                blocked.fetchAddSeqCst(1);
                while (gate.loadSeqCst() == 0)
                {
                    gate.waitOnceSeqCst(0);
                }
            });
        }
        while (blocked.loadSeqCst() < pool.workers())
        {
            za::ThisThread::yield();
        }
        // An unrelated task queued behind the blocked ones: the caller must not run it while it waits (B4).
        za::Atomic<int> unrelated{0}; // 1: run by a worker, 2: by the caller
        postOnly(pool, [&] { unrelated.storeSeqCst(za::ThisThread::getId() == self ? 2 : 1); });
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
        postOnly(pool,
                 [&]
        {
            hold.go(63);
            held.storeSeqCst(1);
        });
        bool full = false;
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

    Con_Printf("vr_jobs_test: %d passed, %d failed (%.0f ms)\n",
               passed,
               failed,
               static_cast<double>(clock.getElapsedTime().asMicroseconds()) / 1e3);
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
}

} // namespace qvr::jobs
