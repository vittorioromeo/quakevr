#pragma once

// vr_jobs.hpp -- the game's thread pool: Zancle's (external/zancle, its README), made at start-up (VR_ServerInit)
// and joined at shutdown (VR_ServerShutdown, in a dedicated server too).
//
// Two ways in, both from any thread:
// - parallelFor(count, chunk, body): body(begin, end) over [0, count) in chunks; the calling thread takes chunks too and
//   returns once every chunk ran. Zancle's za::parallelFor (Concurrency/ParallelFor.hpp): only workers that are free
//   help; a helper still queued when the caller has run out of chunks finds its gate shut and returns, so the caller
//   never waits for a task that has not started, and never runs anyone else's (a long bake queued ahead of it can't
//   take a frame's time). Nested calls are safe (64 under way at once split; more run on their caller alone).
// - async(f): f on a worker; Future::get() waits for it (running f itself if no worker has taken it yet), and a Future
//   destroyed unfinished waits too (as std::async's).
// Nothing here throws, and neither may a chunk or f: the engine is built without exceptions, and everything the pool
// runs is called from noexcept functions (an exception escaping one, were it ever built with them, ends the game with
// the crash report: std::terminate's abort, vr_crash).
//
// Results never depend on the number of workers or on which thread ran what, as long as each chunk writes only its own
// items: reduce them in a fixed order after the call.
//
// Zancle's own sources are built optimised, without its asserts, except in Debug (QVR_ZANCLE_DEBUG; its README); this
// header keeps it out of its users' includes (vr_jobs.cpp has the pool).

#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Trait/Decay.hpp"
#include "Zancle/Trait/DeclVal.hpp"
#include "Zancle/Trait/IsVoid.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

// Each job keeps where it was posted (the file and line): what a worker is busy with (vr_jobs_info, the stall line);
// profiling builds also name its "Job execute" zone by it (and by the posting zone).
#include "Zancle/Base/SourceLocation.hpp"
#define QVR_JOBS_WHERE     , const za::SourceLocation where = za::SourceLocation::current()
#define QVR_JOBS_NOTE(job) (job)->note(where.fileName(), where.line())

namespace qvr::jobs
{

// A reference to a callable (not owned: valid while the call that takes it lasts).
template <typename Signature>
using FunctionRef = za::FunctionRef<Signature>;

namespace detail
{

// What a Future and its queued task share: whoever claims it first (a worker, or get()) runs it.
struct Job
{
    za::Atomic<int>     phase{0}; // 0 queued, 1 running, 2 done
    za::Atomic<za::U32> refs;     // the JobPtrs to it (the Future's, the queued task's)

    virtual ~Job()                  = default;
    virtual void execute() noexcept = 0;

    // Runs it here if nobody has claimed it yet; returns whether it did.
    bool claimAndRun() noexcept;
    // Returns once it is done (run here if nobody has claimed it yet).
    void wait() noexcept;

    const char* file{}; // where it was posted
    unsigned    line{};
#ifdef QVR_TRACY
    const char* tracyFrom{}; // the posting thread's innermost zone (VR_TracyCurrentName)
#endif
    void note(const char* file, unsigned line) noexcept;
};

// A counted reference to a job (the queued task's and the Future's: std::shared_ptr's role, the count in the job): the
// job is deleted with the last one.
template <typename J>
class JobPtr
{
public:
    JobPtr() = default;
    explicit JobPtr(J* j) noexcept : p{j}
    {
        if (p)
        {
            p->refs.fetchAddRelaxed(1u);
        }
    }
    JobPtr(const JobPtr& o) noexcept : JobPtr{o.p}
    {
    }
    template <typename U>
    JobPtr(const JobPtr<U>& o) noexcept : JobPtr{o.get()} // (a Result<T>'s as a Job's)
    {
    }
    JobPtr(JobPtr&& o) noexcept : p{za::exchange(o.p, nullptr)}
    {
    }
    JobPtr& operator=(JobPtr o) noexcept
    {
        za::genericSwap(p, o.p);
        return *this;
    }
    ~JobPtr()
    {
        reset();
    }

    void reset() noexcept
    {
        if (p && p->refs.fetchSubAcqRel(1u) == 1u)
        {
            delete p;
        }
        p = nullptr;
    }
    [[nodiscard]] J* get() const noexcept
    {
        return p;
    }
    [[nodiscard]] J* operator->() const noexcept
    {
        return p;
    }
    [[nodiscard]] explicit operator bool() const noexcept
    {
        return p != nullptr;
    }

private:
    J* p{nullptr};
};

template <typename T>
struct Result : Job
{
    za::Optional<T> value;
};

template <>
struct Result<void> : Job
{
};

template <typename T, typename F>
struct JobOf final : Result<T>
{
    F f;
    explicit JobOf(F&& fn) : f{ZA_MOVE(fn)}
    {
    }
    explicit JobOf(const F& fn) : f{fn}
    {
    }
    void execute() noexcept override
    {
        if constexpr (ZA_IS_VOID(T))
        {
            f();
        }
        else
        {
            this->value.emplace(f());
        }
    }
};

// f's result type (std::invoke_result_t<std::decay_t<F>&>).
template <typename F>
using ResultOf = decltype(za::declVal<ZA_DECAY(F) &>()());

} // namespace detail

// A result on its way (async).
template <typename T>
class Future
{
public:
    Future() = default;
    explicit Future(detail::JobPtr<detail::Result<T>> j) : job{ZA_MOVE(j)}
    {
    }
    Future(Future&&) noexcept = default;
    Future& operator=(Future&& o) noexcept
    {
        if (this != &o)
        {
            finish();
            job = ZA_MOVE(o.job);
        }
        return *this;
    }
    Future(const Future&)            = delete;
    Future& operator=(const Future&) = delete;
    ~Future()
    {
        finish();
    }

    [[nodiscard]] bool valid() const noexcept
    {
        return static_cast<bool>(job);
    }
    [[nodiscard]] bool ready() const noexcept
    {
        return job && job->phase.loadAcquire() == 2;
    }
    void wait() const noexcept
    {
        if (job)
        {
            job->wait();
        }
    }
    // carvefast5: true once it is done, run here if no worker has taken it yet; false while a worker runs it (never a
    // wait: doneBy).
    [[nodiscard]] bool readyOrRun() const noexcept
    {
        return job && (job->claimAndRun() || job->phase.loadAcquire() == 2);
    }
    // Waits, then returns the result. The Future is empty after.
    T get() noexcept
    {
        detail::JobPtr<detail::Result<T>> j = ZA_MOVE(job);
        j->wait();
        if constexpr (!ZA_IS_VOID(T))
        {
            return ZA_MOVE(*j->value);
        }
    }

private:
    void finish() noexcept
    {
        if (job)
        {
            job->wait();
            job.reset();
        }
    }
    detail::JobPtr<detail::Result<T>> job;
};

// Counters since start-up, every pool's (vr_jobs_info).
struct Stats
{
    za::SizeT tasks{0};           // async tasks run (by workers or claimed by their waiter)
    za::SizeT claimedByWaiter{0}; // ... of them, run by the thread that waited
    za::SizeT loops{0};           // parallelFor calls split between threads
    za::SizeT serialLoops{0};   // parallelFor calls run on the caller alone (one chunk, no pool, or vr_jobs_parallel 0)
    za::SizeT chunksCaller{0};  // chunks run by the calling thread
    za::SizeT chunksHelpers{0}; // chunks run by helpers
};

// A parallelFor call site (one at namespace scope per call, named): its counters since start-up or the last
// `vr_jobs_sites reset` (`vr_jobs_sites` lists every site's). A split costs the caller a few microseconds to post its
// helpers, and a sleeping helper starts 20-40 microseconds later (`vr_jobs_bench`): a loop of under about 50
// microseconds in all is faster on the caller alone (every site's is far over that: archive/ROUND21.md, "parallelFor sites").
struct Site
{
    explicit Site(const char* name) noexcept;
    Site(const Site&)            = delete;
    Site& operator=(const Site&) = delete;

    const char* const     name;
    Site* const           next; // (every site, newest first: sites())
    za::Atomic<za::SizeT> calls{0}, split{0}, items{0}, chunksCaller{0}, chunksHelpers{0};
    za::Atomic<za::U64>   nanoseconds{0}, worstNanoseconds{0}; // the caller's wall time in the call
    // jobpool3, split calls only: the caller idle at the join (from its last chunk's end, or from posting when it ran
    // none, to the return: the helpers' last chunks), and the first helper chunk's start after the call's start
    za::Atomic<za::U64>   waitNanoseconds{0}, worstWaitNanoseconds{0}, wakeNanoseconds{0};
    za::Atomic<za::SizeT> woken{0};      // split calls a helper ran a chunk in (wakeNanoseconds' count)
    za::Atomic<za::SizeT> callerNone{0}; // split calls the caller ran no chunk in (the helpers took them all first)
};
[[nodiscard]] Site* sites() noexcept;

// carvefast5: a wait with an end. deadlineIn: `ms` milliseconds from now (the clock's nanoseconds); pauseBefore: this
// thread yields once, false once the deadline has passed. doneBy: whether every Future of `futures` (valid ones) is
// done by the deadline -- one no worker has taken yet is run here, one a worker runs is looked at until then. For
// tasks that end soon after being asked to (the light's slices): a worker the OS has not scheduled for milliseconds
// (seen: 1-8 ms, any thread of the pool, ~200 times a sweep of craters) no longer holds the main thread; the caller
// leaves its change for the next frame.
[[nodiscard]] za::I64 deadlineIn(double ms) noexcept;
[[nodiscard]] bool    pauseBefore(za::I64 deadlineNs) noexcept;
template <typename Futures>
[[nodiscard]] bool doneBy(Futures& futures, za::I64 deadlineNs) noexcept
{
    for (;;)
    {
        bool all = true;
        for (auto& f : futures)
        {
            all = f.readyOrRun() && all;
        }
        if (all || !pauseBefore(deadlineNs))
        {
            return all;
        }
    }
}

class Pool
{
public:
    // Starts `workers` threads (at least one).
    explicit Pool(int workers);
    // Runs every task still queued, then joins the workers.
    ~Pool();
    Pool(const Pool&)            = delete;
    Pool& operator=(const Pool&) = delete;

    [[nodiscard]] int workers() const noexcept;
    // parallelFor helpers posted and not yet run (a snapshot: describeNow).
    [[nodiscard]] za::SizeT helpersQueued() const noexcept;
    // parallelFor calls under way with helpers (of the 64 gates: describeNow).
    [[nodiscard]] za::SizeT gatesInUse() const noexcept;

    // body(begin, end) over [0, count) in chunks of `chunk` (0: about a quarter of an even share per thread), the
    // calling thread taking part; `parallel` false: every chunk on the calling thread (the same results).
    void parallelFor(za::SizeT                               count,
                     za::SizeT                               chunk,
                     FunctionRef<void(za::SizeT, za::SizeT)> body,
                     bool                                    parallel = true,
                     Site*                                   site     = nullptr) noexcept;

    template <typename F>
    [[nodiscard]] auto async(F&& f QVR_JOBS_WHERE) -> Future<detail::ResultOf<F>>
    {
        using T = detail::ResultOf<F>;
        detail::JobPtr<detail::Result<T>> job{new detail::JobOf<T, ZA_DECAY(F)>(ZA_FORWARD(f))};
        QVR_JOBS_NOTE(job);
        post(job);
        return Future<T>{ZA_MOVE(job)};
    }

    void post(detail::JobPtr<detail::Job> job);

    struct Impl;

private:
    za::UniquePtr<Impl> impl;
};

// A task made once and posted again and again without an allocation (Box3D's step tasks: vr_box3d.cpp, "Box3D on the
// pool"): post(pool, fn, context) queues fn(context); wait() returns once it ran, running it on the waiting thread if
// no worker has started it yet (as Future::get). Posted again only after ready() or wait(). Destruction waits.
class Task
{
public:
    Task();
    ~Task();
    Task(const Task&)            = delete;
    Task& operator=(const Task&) = delete;

    void               post(Pool& pool, void (*fn)(void*), void* context QVR_JOBS_WHERE);
    [[nodiscard]] bool ready() const noexcept;
    void               wait() noexcept;

    struct Job;

private:
    detail::JobPtr<Job> job;
};

// The game's pool (VR_ServerInit .. VR_ServerShutdown): `workers` 0 is the hardware's threads less one (at most 31).
void init(int workers = 0);
void shutdown();
// Made again with that many workers (vr_jobs_threads): whatever is queued runs first.
void restart(int workers);
// vr_heap_thread_tidy (B22): each worker tidies its own heap (vr_crtheap.h) after a job at most once in `milliseconds`,
// and once when it has had no job for that long (Zancle's idle hook); 0: never.
void                setHeapTidy(int milliseconds);
[[nodiscard]] Pool* pool() noexcept;    // null outside init .. shutdown
[[nodiscard]] int   workers() noexcept; // the game pool's (0 without one)
[[nodiscard]] int   hardwareThreads() noexcept;
// audit_questcpu (Linux/Android): the pool's workers' kernel thread ids (gettid), each worker named "qvr job <n>" as
// the pool is made (vr_threads_info, the Quest's thread roles: vr_xr_thread_hints); at most `max` into `out`, the count
// returned (0 elsewhere). poolGeneration() changes each time the pool is made (vr_jobs_threads).
int                   workerThreadIds(za::U32* out, int max) noexcept;
[[nodiscard]] za::U32 poolGeneration() noexcept;
// vr_jobs_parallel: parallelFor splits between threads (else the caller runs every chunk: the reference).
void                setParallel(bool on) noexcept;
[[nodiscard]] bool  parallel() noexcept;
[[nodiscard]] Stats stats() noexcept;
// The pool now, in one line (vr_jobs_info, the stall line): tasks pending, parallelFor helpers posted and not yet run,
// and what each busy worker runs (where its job was posted, or its parallelFor's site) and for how long. Returns `out`.
const char* describeNow(char* out, za::SizeT size) noexcept;
// Whether no task is queued or running on any pool and no parallelFor is under way on the game's: a look. True on the
// main thread, it stays true until the main thread posts something itself as long as only the main thread and the
// pools' own jobs post (an idle worker posts nothing): what fitCpus needs before it makes the pool again.
[[nodiscard]] bool idleNow() noexcept;
// The calling thread named and given its priority (Linux/Android: its nice value, kept as it is where the system
// refuses; Windows: waitedNice's ahead of the normal threads, as the frame's own are). A pool's thread is made with its
// maker's priority, which is whatever the system gave the main thread by then (a Quest: -4 at the start, -16 once its
// session runs: the first pool's workers ran at -4, one made again at -16), so each sets its own. Measured on the Quest
// 3 (ROUND28 "mixstall", pass 2):
// - workerNice, the game pool's workers: below the main thread, so a burst of jobs (a blast's carve) never takes a
//   core from the frame or from a lane the frame waits for (at -16 beside the mix's lane the join waited 3.2 ms
//   again in a grenade's blast frames, at -4 0.01 ms; frame CPU 22.3 against 19.6 ms).
// - waitedNice, a lane the main thread waits for every frame: the main thread's own once its session runs.
inline constexpr int workerNice = -4;
inline constexpr int waitedNice = -16;
void                 adoptThread(const char* name, int nice) noexcept;
// A pool of one thread for work the main thread waits for every frame (the sound's mix: vr_audio.cpp), which must not
// queue behind a long burst of the game pool's jobs (a blast's carve): named `name` (a literal), at `nice`.
[[nodiscard]] za::UniquePtr<Pool> makeLane(const char* name, int nice);
// Called with a line when a split parallelFor's caller has run alone for over a second (no helper joined yet), and
// again when that call ends; from the calling thread (any). Null: none (the engine's prints it: vr_jobs_engine.cpp).
void setStallReport(void (*report)(const char* line)) noexcept;

// On the game's pool; without one, on the calling thread (async: at once). Counted at `site`; `split` false: the same
// chunks in order on the caller alone (a call its site knows is small: the same results).
void parallelFor(Site& site, za::SizeT count, za::SizeT chunk, FunctionRef<void(za::SizeT, za::SizeT)> body, bool split = true) noexcept;

template <typename F>
[[nodiscard]] auto async(F&& f QVR_JOBS_WHERE) -> Future<detail::ResultOf<F>>
{
    using T = detail::ResultOf<F>;
    detail::JobPtr<detail::Result<T>> job{new detail::JobOf<T, ZA_DECAY(F)>(ZA_FORWARD(f))};
    QVR_JOBS_NOTE(job);
    if (Pool* p = pool())
    {
        p->post(job);
    }
    else
    {
        job->claimAndRun();
    }
    return Future<T>{ZA_MOVE(job)};
}

// The engine's side (vr_jobs_engine.cpp).
void start();                 // VR_ServerInit: the game's pool made
void fitCpus(unsigned frame); // every frame (the main thread): the pool made again when the CPUs the game may run on
                              // changed in number (a Quest's cpuset, set once its session runs)
// fitCpus's look, with the workers the CPUs would have now (its own, every 64th frame; vr_jobs_test's with counts of
// its choosing): true when it made the pool again. See fitCpus for when it does.
bool              fitCpusLook(int usableWorkers);
[[nodiscard]] int askedWorkerCount() noexcept; // the pool's size asked for by name (vr_jobs_threads), 0: the CPUs'
void              registerCommands(); // vr_jobs_threads, vr_jobs_parallel; vr_jobs_info, vr_jobs_sites, vr_jobs_bench,
                                      // vr_jobs_test
void registerDiagCommands();          // vr_jobs_info, vr_jobs_sites, vr_jobs_bench, vr_jobs_test (vr_jobs_diag.cpp)

} // namespace qvr::jobs
