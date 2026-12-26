#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/Config.hpp" // IWYU pragma: keep

#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/ThreadPool.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/InterferenceSize.hpp"
#include "Zancle/Base/Popcountll.hpp"
#include "Zancle/Base/SizeT.hpp"

#include "Zancle/Trait/RemoveReference.hpp"


////////////////////////////////////////////////////////////
// Forward declarations
////////////////////////////////////////////////////////////
namespace za
{
class ParallelForSlots;
} // namespace za


namespace za::priv
{
////////////////////////////////////////////////////////////
/// \brief How `parallelFor` wakes its helpers, depending on the cost of waking sleeping workers
///
/// `ThreadPool` wakes workers through a semaphore: on Windows, waking any
/// number of them is a single call, so the caller posts every helper at
/// once (flat). Elsewhere, waking each worker is a syscall of its own
/// (e.g. ~8us on Linux, ~240us for 31 workers), so the caller only wakes
/// two helpers, and each helper that starts wakes two more (tree): the
/// caller starts working right away, and the wakeups proceed in parallel.
///
////////////////////////////////////////////////////////////
#ifdef ZA_SYSTEM_WINDOWS
inline constexpr bool parallelForTreeWake = false;
#else
inline constexpr bool parallelForTreeWake = true;
#endif


////////////////////////////////////////////////////////////
/// \brief Runs one chunk of a `parallelFor` call: `f` is the address of its callable
///
////////////////////////////////////////////////////////////
using ParallelForChunkFn = void (*)(void* f, SizeT begin, SizeT end) noexcept;


////////////////////////////////////////////////////////////
/// \brief `parallelFor`, compiled once: calls `chunkFn(f, begin, end)` for each chunk
///
/// `treeWake` is `parallelForTreeWake`, except in the tests, which cover both.
///
////////////////////////////////////////////////////////////
ZA_SYSTEM_API void parallelForErased(
    ThreadPool&        pool,
    ParallelForSlots&  slots,
    SizeT              count,
    void*              f,
    ParallelForChunkFn chunkFn,
    SizeT              chunkSize,
    bool               treeWake) noexcept;

} // namespace za::priv


namespace za
{
////////////////////////////////////////////////////////////
/// \brief Bookkeeping storage for `za::parallelFor`, owned by the user
///
/// Holds up to `slotCount` "gates", one per `parallelFor` call in
/// progress (nested calls and calls from other threads included). A call
/// that finds no free gate starts on the calling thread alone, and takes
/// a gate and posts its helpers as soon as one is free (it tries again
/// after each of its chunks).
///
/// Usually one per pool, living as long as it. Any number of pools may
/// share one. Destruction order does not matter: the destructor waits
/// for helper tasks that are still queued in a pool, which only look at
/// the gates (so the pool must still be able to run them, e.g. the
/// destructor must not run inside one of that pool's tasks while it is
/// the only worker). It must not be destroyed while a `parallelFor`
/// using it is in progress.
///
/// It also bounds the helper tasks posted and not finished yet: a helper
/// queued behind busy workers stays queued after its call returned, until
/// a worker gets to it (and finds nothing to do). Once a call's pool has
/// `outstandingHelpersPerWorker` such helpers per worker, calls post no
/// more helpers and run on their calling threads (each posting its own
/// later, after one of its chunks, if the count has fallen by then), so
/// back-to-back calls while every worker is busy cannot grow the queue
/// without bound.
///
////////////////////////////////////////////////////////////
class ZA_SYSTEM_API ParallelForSlots
{
public:
    ////////////////////////////////////////////////////////////
    /// \brief Maximum number of `parallelFor` calls in progress at once that can use helpers
    ///
    ////////////////////////////////////////////////////////////
    static constexpr SizeT slotCount = 64u;


    ////////////////////////////////////////////////////////////
    /// \brief Helper tasks not yet finished, per worker of a call's pool, beyond which calls post no more helpers
    ///
    /// As many as `slotCount` calls in progress at once can use helpers,
    /// each posting up to one per worker.
    ///
    ////////////////////////////////////////////////////////////
    static constexpr SizeT outstandingHelpersPerWorker = slotCount;


    ////////////////////////////////////////////////////////////
    ParallelForSlots() noexcept;


    ////////////////////////////////////////////////////////////
    /// \brief Wait until every helper task posted through these slots has run (see the class documentation)
    ///
    ////////////////////////////////////////////////////////////
    ~ParallelForSlots();


    ////////////////////////////////////////////////////////////
    ParallelForSlots(const ParallelForSlots&)            = delete;
    ParallelForSlots& operator=(const ParallelForSlots&) = delete;


    ////////////////////////////////////////////////////////////
    /// \brief Helper tasks posted through these slots that have not run yet (a snapshot, for diagnostics)
    ///
    ////////////////////////////////////////////////////////////
    [[nodiscard]] U64 getOutstandingHelpers() const noexcept
    {
        return m_outstanding.loadRelaxed() & ~destroyBit;
    }


    ////////////////////////////////////////////////////////////
    /// \brief Gates in use now (a snapshot, for diagnostics)
    ///
    ////////////////////////////////////////////////////////////
    [[nodiscard]] SizeT getSlotsInUse() const noexcept
    {
        return static_cast<SizeT>(ZA_POPCOUNTLL(m_usedMask.loadRelaxed()));
    }

private:
    ////////////////////////////////////////////////////////////
    friend ZA_SYSTEM_API void priv::parallelForErased(
        ThreadPool&              pool,
        ParallelForSlots&        slots,
        SizeT                    count,
        void*                    f,
        priv::ParallelForChunkFn chunkFn,
        SizeT                    chunkSize,
        bool                     treeWake) noexcept;


    ////////////////////////////////////////////////////////////
    static constexpr U64 destroyBit = U64{1} << 63u; // in `m_outstanding`: the destructor is waiting


    ////////////////////////////////////////////////////////////
    static_assert(slotCount == 64u, "the free mask is one 64-bit word");


    ////////////////////////////////////////////////////////////
    struct Engine; //!< The operations on the gates, and the helpers (in `ParallelFor.cpp`)


    ////////////////////////////////////////////////////////////
    // Member data
    ////////////////////////////////////////////////////////////
    struct alignas(hardwareDestructiveInterferenceSize) Gate
    {
        Atomic<U64> word{0u};
    };

    Gate m_gates[slotCount];

    alignas(hardwareDestructiveInterferenceSize) Atomic<U64> m_usedMask{0u};    //!< Bit `i` set: gate `i` in use
    alignas(hardwareDestructiveInterferenceSize) Atomic<U64> m_outstanding{0u}; //!< Helper tasks not yet finished
};


namespace priv
{
////////////////////////////////////////////////////////////
/// \brief `ParallelForChunkFn` of a callable type: all that is compiled per call site
///
/// `noexcept`, so that an exception escaping `f` terminates here, also
/// when `zancle-system` itself is built without exceptions.
///
////////////////////////////////////////////////////////////
template <typename F>
void parallelForChunk(void* const f, const SizeT begin, const SizeT end) noexcept
{
    (*reinterpret_cast<F*>(f))(begin, end); // (not `static_cast`: `F` may be a function type)
}


////////////////////////////////////////////////////////////
/// \brief `parallelFor` with the given wake strategy (a parameter so that the tests cover both on every platform)
///
////////////////////////////////////////////////////////////
template <bool TreeWake, typename F>
void parallelForImpl(ThreadPool& pool, ParallelForSlots& slots, const SizeT count, F&& f, const SizeT chunkSize) noexcept
{
    parallelForErased(pool,
                      slots,
                      count,
                      const_cast<void*>(reinterpret_cast<const volatile void*>(&f)),
                      &parallelForChunk<RemoveReference<F>>,
                      chunkSize,
                      TreeWake);
}

} // namespace priv


////////////////////////////////////////////////////////////
/// \brief Call `f(begin, end)` on chunks covering `[0, count)` in parallel on `pool`, and wait for all of them
///
/// Chunks are claimed dynamically by the calling thread (which always
/// takes part) and by up to `pool.getWorkerCount()` helper tasks, so
/// uneven work balances itself. `chunkSize` defaults to equal chunks of
/// about 4096 items, but at least 4 and at most 16 per thread: large
/// loops get many chunks, so threads on slower cores leave a short tail,
/// and short ones few, as every chunk is claimed from one shared counter.
/// Pass a smaller size, down to `1`, for fewer items of high or very
/// uneven cost (e.g. 100,000 items of a few microseconds each).
///
/// Returns as soon as every chunk is done. The calling thread never runs
/// unrelated tasks while waiting, and does not wait for helper tasks that
/// have not started yet (e.g. queued behind long tasks): those find the
/// work done and return at once whenever they run. So a call takes as
/// long as its own work, not as long as whatever else the pool is busy
/// with. When every worker is busy, the caller simply does all the work
/// (and, once too many helpers are queued or every gate is in use, posts
/// none until that changes: see `ParallelForSlots`).
///
/// `slots` holds the call's bookkeeping (see `ParallelForSlots`). Calls
/// may be nested (e.g. `f` itself calling `parallelFor`) and may be made
/// concurrently from multiple threads.
///
/// `f` is invoked concurrently from multiple threads, and must not assume
/// anything about which thread runs which chunk. `f` must not throw: an
/// exception escaping it terminates the program.
///
////////////////////////////////////////////////////////////
template <typename F>
void parallelFor(ThreadPool& pool, ParallelForSlots& slots, const SizeT count, F&& f, const SizeT chunkSize = 0u) noexcept
{
    priv::parallelForImpl<priv::parallelForTreeWake>(pool, slots, count, static_cast<F&&>(f), chunkSize);
}

} // namespace za
