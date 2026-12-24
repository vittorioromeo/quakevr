// Copyright (c) 2013-2020 Vittorio Romeo
// License: Academic Free License ("AFL") v. 3.0
// AFL License page: https://opensource.org/licenses/AFL-3.0

#include "Zancle/Concurrency/ThreadPool.hpp"

#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/Thread.hpp"

#include "Zancle/Container/Vector.hpp"

#include "Zancle/Chrono/Clock.hpp"

#include "Zancle/Base/Abort.hpp"
#include "Zancle/Base/Assert.hpp"
#include "Zancle/Base/CpuRelax.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/ScopeGuard.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/StackTrace.hpp"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnull-dereference"

#include <blockingconcurrentqueue.h>
#include <concurrentqueue.h>

#pragma GCC diagnostic pop

#include <cstdio>


namespace za
{
namespace
{
////////////////////////////////////////////////////////////
using TaskQueue = moodycamel::BlockingConcurrentQueue<ThreadPool::Task>;


////////////////////////////////////////////////////////////
/// \brief `ThreadPool::setIdleHook`'s (read with each wait)
///
////////////////////////////////////////////////////////////
Atomic<void (*)()> idleHook{nullptr};
Atomic<int>        idleHookMs{0};


////////////////////////////////////////////////////////////
/// \brief `ThreadPool::setWorkerSpin`'s (read each time a worker runs out of tasks)
///
////////////////////////////////////////////////////////////
Atomic<I64> workerSpinNanoseconds{I64{ThreadPool::defaultWorkerSpinMicroseconds} * 1000};
Atomic<int> maxSpinningWorkers{ThreadPool::defaultMaxSpinningWorkers};


////////////////////////////////////////////////////////////
/// \brief Abort if a task could not be queued, in every build
///
/// The queue only fails when it cannot allocate memory. Posting cannot
/// report that (it returns `void`), and carrying on would silently lose the
/// task, and with it whatever waits for it: a `parallelFor` helper keeps its
/// `ParallelForSlots` waiting forever, a lost stop task keeps the destructor
/// waiting for its worker. So fail fast, like a thread that cannot be spawned.
///
////////////////////////////////////////////////////////////
[[noreturn, gnu::cold, gnu::noinline]] void onEnqueueFailure() noexcept
{
    std::fflush(stdout);
    std::fputs("\n[[ZANCLE THREADPOOL FAILURE]]: out of memory while queuing a task\n", stderr);
    priv::printStackTrace();
    za::abort();
}


////////////////////////////////////////////////////////////
[[gnu::always_inline]] inline void checkEnqueued(const bool enqueued) noexcept
{
    if (!enqueued) [[unlikely]]
        onEnqueueFailure();
}


////////////////////////////////////////////////////////////
/// \brief Enqueue `count` copies of `task`, waking consumers with a single signal
///
////////////////////////////////////////////////////////////
void enqueueCopies(TaskQueue& queue, const ThreadPool::Task& task, const SizeT count)
{
    // Minimal iterator for `enqueue_bulk` that yields `task` over and over
    struct RepeatIterator
    {
        const ThreadPool::Task* ptr;

        [[nodiscard]] const ThreadPool::Task& operator*() const noexcept
        {
            return *ptr;
        }

        RepeatIterator& operator++() noexcept
        {
            return *this;
        }

        RepeatIterator operator++(int) noexcept
        {
            return *this;
        }
    };

    if (count == 0u)
        return;

    checkEnqueued(queue.enqueue_bulk(RepeatIterator{&task}, count));
}

} // namespace


////////////////////////////////////////////////////////////
/// Shutdown protocol:
///
/// - An empty task is a "stop task". Users cannot post one (asserted).
/// - The destructor posts one stop task per worker (and so does a
///   constructor that fails to start them all, for the workers it started,
///   before rethrowing). A worker exits as soon
///   as its main loop dequeues one, so each worker consumes exactly one,
///   no matter how the tasks are distributed.
/// - Stop tasks dequeued elsewhere (by `tryRunPendingTask`, e.g. from a
///   task that runs during destruction) are put back.
/// - After joining the workers, the destructor runs any remaining task
///   (queued by other threads behind the stop tasks, or posted by tasks
///   during shutdown) on the destroying thread.
///
////////////////////////////////////////////////////////////
struct ThreadPool::Impl
{
    TaskQueue              queue;
    za::Vector<za::Thread> workers;
    Atomic<int>            spinningWorkers{0}; //!< Workers polling the queue before they block

    ////////////////////////////////////////////////////////////
    /// \brief Take one of the `maxSpinningWorkers` slots, if one is free
    ///
    ////////////////////////////////////////////////////////////
    [[nodiscard]] bool tryTakeSpinnerSlot() noexcept
    {
        for (int spinners = spinningWorkers.loadRelaxed(); spinners < maxSpinningWorkers.loadRelaxed();)
            if (spinningWorkers.compareExchangeWeak<MemoryOrder::Relaxed, MemoryOrder::Relaxed>(spinners, spinners + 1))
                return true;

        return false;
    }

    ////////////////////////////////////////////////////////////
    /// \brief Dequeue a task, waiting up to `timeoutMicroseconds` for one (forever if negative)
    ///
    /// A worker that still finds the queue empty after the semaphore's own
    /// brief spin keeps polling it for up to `workerSpinNanoseconds` before
    /// it blocks, if fewer than `maxSpinningWorkers` already do (see
    /// `setWorkerSpin`). It polls as a registered waiter of the semaphore:
    /// a task posted while other workers block goes to whichever takes it
    /// first, usually the poller (a blocked worker woken for it finds
    /// nothing and blocks again).
    ///
    ////////////////////////////////////////////////////////////
    [[nodiscard]] bool waitForTask(moodycamel::ConsumerToken& token, Task& task, const I64 timeoutMicroseconds)
    {
        bool spinning = false; // holding a spinner slot
        I64  deadline = 0;
        U64  polls    = 0u; // a window longer than about a minute has more than 2^31 polls

        // Only called once this worker is a registered waiter (the queue is empty), until it returns `false`
        const auto keepPolling = [&]
        {
            if (polls == 0u) // first call: take a slot, if one is free
            {
                const I64 spinNanoseconds = workerSpinNanoseconds.loadRelaxed();
                if (spinNanoseconds <= 0 || !tryTakeSpinnerSlot())
                    return false;

                spinning = true;
                deadline = Clock::nowNanoseconds() + spinNanoseconds;
            }

            ZA_CPU_RELAX();

            if (++polls % 64u != 0u || Clock::nowNanoseconds() < deadline)
                return true;

            spinningWorkers.fetchSubRelaxed(1); // before blocking
            spinning = false;
            return false;
        };

        const bool dequeued = queue.wait_dequeue_polling(token, task, timeoutMicroseconds, keepPolling);

        if (spinning)
            spinningWorkers.fetchSubRelaxed(1);

        return dequeued;
    }

    ////////////////////////////////////////////////////////////
    /// \brief Post one stop task per worker, and join them all
    ///
    ////////////////////////////////////////////////////////////
    void stopAndJoinWorkers()
    {
        enqueueCopies(queue, Task{}, workers.size());

        for (za::Thread& worker : workers)
            worker.join();
    }
};


////////////////////////////////////////////////////////////
ThreadPool::ThreadPool(const SizeT workerCount)
{
    ZA_ASSERT(workerCount > 0u);

    // If starting a worker throws (e.g. `std::bad_alloc` from its thread
    // entry, with exceptions enabled), stop and join the workers already
    // started before the exception leaves: the destructor does not run for
    // a failed construction, and destroying a worker joins it, which would
    // wait forever for a worker blocked on the empty queue. (If queuing the
    // stop tasks fails as well, `checkEnqueued` aborts instead of hanging.)
    bool allStarted = false;

    ZA_SCOPE_GUARD({
        if (!allStarted) [[unlikely]]
            m_impl->stopAndJoinWorkers();
    });

    m_impl->workers.reserve(workerCount);

    for (SizeT i = 0u; i < workerCount; ++i)
        // `noexcept`: a task that throws terminates the program (see the class documentation)
        m_impl->workers.emplaceBack([&impl = *m_impl]() noexcept
        {
            moodycamel::ConsumerToken token{impl.queue};
            bool                      idleHookRan = false; // (since this worker's last task)

            while (true)
            {
                Task task; // destroyed right after running, releasing whatever it captured

                void (*const hook)() = idleHookRan ? nullptr : idleHook.loadAcquire();
                const I64 timeoutUs  = hook != nullptr ? static_cast<I64>(idleHookMs.loadRelaxed()) * 1000 : -1;

                if (!impl.waitForTask(token, task, timeoutUs))
                {
                    if (hook != nullptr)
                    {
                        hook(); // idle that long: its housekeeping, once
                        idleHookRan = true;
                    }
                    continue;
                }
                idleHookRan = false;

                if (!task) [[unlikely]] // stop task
                    return;

                task();
            }
        });

    allStarted = true;
}


////////////////////////////////////////////////////////////
void ThreadPool::setIdleHook(void (*hook)(), int idleMilliseconds) noexcept
{
    idleHookMs.storeRelaxed(idleMilliseconds > 0 ? idleMilliseconds : 0);
    idleHook.storeRelease(hook);
}


////////////////////////////////////////////////////////////
void ThreadPool::setWorkerSpin(const int microseconds, const int maxWorkers) noexcept
{
    workerSpinNanoseconds.storeRelaxed(microseconds > 0 ? static_cast<I64>(microseconds) * 1000 : 0);
    maxSpinningWorkers.storeRelaxed(maxWorkers > 0 ? maxWorkers : 0);
}


////////////////////////////////////////////////////////////
ThreadPool::~ThreadPool()
{
    m_impl->stopAndJoinWorkers();

    while (tryRunPendingTask())
        ;
}


////////////////////////////////////////////////////////////
void ThreadPool::post(Task&& f)
{
    ZA_ASSERT(static_cast<bool>(f) && "cannot post an empty task");

    checkEnqueued(m_impl->queue.enqueue(ZA_MOVE(f)));
}


////////////////////////////////////////////////////////////
void ThreadPool::postBulk(Task* const tasks, const SizeT count)
{
    ZA_ASSERT(count == 0u || tasks != nullptr);

    // Minimal iterator for `enqueue_bulk` that moves from `tasks`
    struct MoveIterator
    {
        Task* ptr;

        [[nodiscard]] Task&& operator*() const noexcept
        {
            return static_cast<Task&&>(*ptr);
        }

        MoveIterator& operator++() noexcept
        {
            ++ptr;
            return *this;
        }

        MoveIterator operator++(int) noexcept
        {
            return MoveIterator{ptr++};
        }
    };

    if (count == 0u)
        return;

#ifdef ZA_DEBUG
    for (SizeT i = 0u; i < count; ++i)
        ZA_ASSERT(static_cast<bool>(tasks[i]) && "cannot post an empty task");
#endif

    checkEnqueued(m_impl->queue.enqueue_bulk(MoveIterator{tasks}, count));
}


////////////////////////////////////////////////////////////
void ThreadPool::postCopies(const Task& task, const SizeT count)
{
    ZA_ASSERT((count == 0u || static_cast<bool>(task)) && "cannot post an empty task");
    enqueueCopies(m_impl->queue, task, count);
}


////////////////////////////////////////////////////////////
bool ThreadPool::tryRunPendingTask() noexcept
{
    Task task;

    if (!m_impl->queue.try_dequeue(task))
        return false;

    if (!task) [[unlikely]]
    {
        // Stop task: it belongs to a worker's main loop (the pool is being destroyed)
        checkEnqueued(m_impl->queue.enqueue(ZA_MOVE(task)));
        return false;
    }

    task();
    return true;
}


////////////////////////////////////////////////////////////
SizeT ThreadPool::getWorkerCount() const noexcept
{
    return m_impl->workers.size();
}


////////////////////////////////////////////////////////////
SizeT ThreadPool::getOptimalThreadCount() noexcept
{
    const SizeT hardwareThreads = za::Thread::usableHardwareConcurrency(); // `0` if unknown
    return hardwareThreads > 0u ? hardwareThreads : 1u;
}


////////////////////////////////////////////////////////////
SizeT ThreadPool::getOptimalWorkerCount() noexcept
{
    const SizeT threads = getOptimalThreadCount();
    return threads > 1u ? threads - 1u : 1u;
}

} // namespace za
