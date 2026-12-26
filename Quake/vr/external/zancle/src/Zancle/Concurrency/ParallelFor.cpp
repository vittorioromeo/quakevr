// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/Concurrency/ParallelFor.hpp"

#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Concurrency/ThreadPool.hpp"

#include "Zancle/Chrono/Clock.hpp"

#include "Zancle/Base/Assert.hpp"
#include "Zancle/Base/CpuRelax.hpp"
#include "Zancle/Base/Ctzll.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/InterferenceSize.hpp"
#include "Zancle/Base/SizeT.hpp"


namespace
{
////////////////////////////////////////////////////////////
// How long a caller waiting for the helpers inside spins, then yields, before sleeping
constexpr za::I64 spinNanoseconds  = 50'000;
constexpr za::I64 yieldNanoseconds = 1'000'000;

} // namespace


namespace za
{
////////////////////////////////////////////////////////////
// `finishHelper` notifies through the address of the `Atomic` itself
static_assert(sizeof(Atomic<U64>) == sizeof(U64));


////////////////////////////////////////////////////////////
struct ParallelForSlots::Engine
{
    ////////////////////////////////////////////////////////////
    // Gate word layout: [ generation (32 bits) | closed | waiting | helpers inside (30 bits) ]
    static constexpr U64 insideMask   = (U64{1} << 30u) - 1u;
    static constexpr U64 waitingBit   = U64{1} << 30u;
    static constexpr U64 closedBit    = U64{1} << 31u;
    static constexpr U64 allSlotsBits = ~U64{0};


    ////////////////////////////////////////////////////////////
    /// \brief A call's state, shared with the helpers (which only touch it after entering the gate)
    ///
    ////////////////////////////////////////////////////////////
    struct Frame
    {
        alignas(hardwareDestructiveInterferenceSize) Atomic<SizeT> nextChunk{0u};

        ThreadPool*              pool;
        void*                    f;
        priv::ParallelForChunkFn chunkFn;
        SizeT                    count;
        SizeT                    chunkSize;
        SizeT                    nChunks;
        SizeT                    nHelpers;

        [[nodiscard, gnu::always_inline]] bool hasChunksLeft() const noexcept
        {
            return nextChunk.loadRelaxed() < nChunks;
        }

        [[nodiscard]] SizeT getHelperBudget() const noexcept // see `reserveHelpers`
        {
            return outstandingHelpersPerWorker * pool->getWorkerCount();
        }

        void processChunks() noexcept
        {
            // Copies: the members share a cache line with `nextChunk`, which every other thread keeps writing
            void* const                    fn   = f;
            const priv::ParallelForChunkFn call = chunkFn;
            const SizeT                    n    = count;
            const SizeT                    size = chunkSize;
            const SizeT                    last = nChunks;

            for (SizeT chunk = nextChunk.fetchAddRelaxed(1u); chunk < last; chunk = nextChunk.fetchAddRelaxed(1u))
            {
                const SizeT begin = chunk * size;
                call(fn, begin, n - begin > size ? begin + size : n);
            }
        }
    };


    ////////////////////////////////////////////////////////////
    /// \brief Claim a free gate; `slotCount` if none is free
    ///
    ////////////////////////////////////////////////////////////
    [[nodiscard, gnu::always_inline]] static SizeT acquireSlot(ParallelForSlots& slots) noexcept
    {
        U64 used = slots.m_usedMask.loadRelaxed();

        while (used != allSlotsBits)
        {
            const auto slot = static_cast<SizeT>(ZA_CTZLL(~used));

            if (slots.m_usedMask.compareExchangeWeak<MemoryOrder::Acquire, MemoryOrder::Relaxed>(used, used | (U64{1} << slot)))
                return slot;
        }

        return slotCount;
    }


    ////////////////////////////////////////////////////////////
    /// \brief Account for up to `wanted` new helper tasks, keeping the helpers not yet finished within `budget`
    ///
    /// \return How many helpers to post (`0` once the budget is used up)
    ///
    ////////////////////////////////////////////////////////////
    [[nodiscard, gnu::always_inline]] static SizeT reserveHelpers(ParallelForSlots& slots, const SizeT wanted, const SizeT budget) noexcept
    {
        U64 outstanding = slots.m_outstanding.loadRelaxed();

        while (outstanding < budget)
        {
            const auto  available = static_cast<SizeT>(budget - outstanding);
            const SizeT reserved  = wanted < available ? wanted : available;

            if (slots.m_outstanding.compareExchangeWeak<MemoryOrder::Relaxed, MemoryOrder::Relaxed>(outstanding,
                                                                                                    outstanding + reserved))
                return reserved;
        }

        return 0u;
    }


    ////////////////////////////////////////////////////////////
    /// \brief Generation of a gate just acquired (open, nobody inside)
    ///
    ////////////////////////////////////////////////////////////
    [[nodiscard, gnu::always_inline]] static U32 getGeneration(const ParallelForSlots& slots, const SizeT slot) noexcept
    {
        return static_cast<U32>(slots.m_gates[slot].word.loadRelaxed() >> 32u);
    }


    ////////////////////////////////////////////////////////////
    /// \brief Helper side: enter the gate, unless it was closed or reused since the helper was posted
    ///
    /// A helper that fails to enter touches nothing else of its `parallelFor`
    /// call, which may have returned long ago.
    ///
    ////////////////////////////////////////////////////////////
    [[nodiscard, gnu::always_inline]] static bool tryEnter(ParallelForSlots& slots, const SizeT slot, const U32 generation) noexcept
    {
        Atomic<U64>& word     = slots.m_gates[slot].word;
        U64          expected = word.loadRelaxed();

        while (static_cast<U32>(expected >> 32u) == generation && (expected & closedBit) == 0u)
            if (word.compareExchangeWeak<MemoryOrder::Acquire, MemoryOrder::Relaxed>(expected, expected + 1u))
                return true;

        return false;
    }


    ////////////////////////////////////////////////////////////
    /// \brief Helper side: leave the gate, waking the caller if it sleeps waiting for the last helper
    ///
    ////////////////////////////////////////////////////////////
    [[gnu::always_inline]] static void leave(ParallelForSlots& slots, const SizeT slot) noexcept
    {
        Atomic<U64>& word = slots.m_gates[slot].word;
        const U64    prev = word.fetchSubRelease(1u);

        if ((prev & insideMask) == 1u && (prev & waitingBit) != 0u)
            word.notifyOne();
    }


    ////////////////////////////////////////////////////////////
    /// \brief Helper side: account for a helper task that has run (the last thing a helper does)
    ///
    ////////////////////////////////////////////////////////////
    [[gnu::always_inline]] static void finishHelper(ParallelForSlots& slots) noexcept
    {
        // Only the address is used after the decrement: the destructor may already be done
        const void* const address = &slots.m_outstanding;

        if (slots.m_outstanding.fetchSubAcqRel(1u) == (destroyBit | 1u))
            priv::atomicNotify64(address, /* wakeAll */ false);
    }


    ////////////////////////////////////////////////////////////
    /// \brief Caller side: close the gate (no helper can enter any more) and wait for the helpers inside
    ///
    ////////////////////////////////////////////////////////////
    [[gnu::always_inline]] static void closeAndWait(ParallelForSlots& slots, const SizeT slot) noexcept
    {
        if ((slots.m_gates[slot].word.fetchOrAcqRel(closedBit) & insideMask) != 0u) [[unlikely]]
            waitForHelpersInside(slots, slot);
    }


    ////////////////////////////////////////////////////////////
    /// \brief Caller side: reopen the gate under a new generation (stale helpers can no longer enter), and free it
    ///
    ////////////////////////////////////////////////////////////
    [[gnu::always_inline]] static void releaseSlot(ParallelForSlots& slots, const SizeT slot) noexcept
    {
        const U64 nextGeneration = U64{static_cast<U32>(getGeneration(slots, slot) + 1u)} << 32u;

        slots.m_gates[slot].word.storeRelease(nextGeneration);
        slots.m_usedMask.fetchAndRelease(~(U64{1} << slot));
    }


    ////////////////////////////////////////////////////////////
    static void waitForHelpersInside(ParallelForSlots& slots, const SizeT slot) noexcept
    {
        Atomic<U64>& word = slots.m_gates[slot].word;

        const auto helpersInside = [&word] { return (word.loadAcquire() & insideMask) != 0u; };

        // Every chunk is claimed: the helpers inside are finishing their last one. Stay awake for a while,
        // as waking up from a sleep can take far longer than a chunk (e.g. milliseconds on a busy machine).
        // First spin (the common case: chunks of microseconds), then yield the core to other threads.
        const I64 start = Clock::nowNanoseconds();

        for (I64 elapsed = 0; elapsed < spinNanoseconds; elapsed = Clock::nowNanoseconds() - start)
            for (int i = 0; i < 64; ++i)
            {
                if (!helpersInside())
                    return;

                ZA_CPU_RELAX();
            }

        while (Clock::nowNanoseconds() - start < yieldNanoseconds)
        {
            if (!helpersInside())
                return;

            ThisThread::yield();
        }

        // Long chunks: sleep until the last helper leaves (it only notifies when this bit is set)
        if ((word.fetchOrAcqRel(waitingBit) & insideMask) == 0u)
            return;

        word.waitUntilAcquire([](const U64 value) { return (value & insideMask) == 0u; });
    }


    ////////////////////////////////////////////////////////////
    /// \brief Post helpers `[first, first + count)` of a call (`count` is 1 or 2), as part of a tree wake
    ///
    /// The caller posts helpers 0 and 1, and helper `i` posts helpers `2i + 2`
    /// and `2i + 3` (see `priv::parallelForTreeWake`). Posts fewer, or none,
    /// once the helper budget is used up (see `reserveHelpers`).
    ///
    ////////////////////////////////////////////////////////////
    static SizeT postHelpers(ParallelForSlots& slots,
                             const SizeT       slot,
                             const U32         generation,
                             Frame* const      frame,
                             const SizeT       first,
                             const SizeT       count) noexcept
    {
        const SizeT reserved = reserveHelpers(slots, count, frame->getHelperBudget());

        ThreadPool::Task tasks[2];
        for (SizeT i = 0u; i < reserved; ++i)
            tasks[i] = ThreadPool::Task{[&slots, slot, generation, frame, index = first + i]
            { runHelper(slots, slot, generation, frame, index); }};

        frame->pool->postBulk(tasks, reserved);
        return reserved;
    }

    ////////////////////////////////////////////////////////////
    /// \brief Caller side: post up to `count` more of its own helpers, from index `first`
    ///
    /// Tree wake: helpers `first` and `first + 1` at most (each wakes its
    /// children). Flat: `count` helpers at once, with an index that has no
    /// children. Returns how many it posted (fewer, or none, once the helper
    /// budget is used up).
    ///
    ////////////////////////////////////////////////////////////
    static SizeT postCallerHelpers(
        ParallelForSlots& slots,
        const SizeT       slot,
        const U32         generation,
        Frame* const      frame,
        const SizeT       first,
        const SizeT       count,
        const bool        treeWake) noexcept
    {
        if (treeWake)
            return postHelpers(slots, slot, generation, frame, first, count);

        const SizeT reserved = reserveHelpers(slots, count, frame->getHelperBudget());

        if (reserved > 0u)
            frame->pool->postCopies(ThreadPool::Task{[&slots, slot, generation, frame, index = frame->nHelpers]
            { runHelper(slots, slot, generation, frame, index); }},
                                    reserved);

        return reserved;
    }

    ////////////////////////////////////////////////////////////
    /// \brief Body of helper `index`: enter the gate, wake its own children, process chunks
    ///
    /// The frame (on the caller's stack) is only touched after entering the gate.
    ///
    ////////////////////////////////////////////////////////////
    static void runHelper(ParallelForSlots& slots, const SizeT slot, const U32 generation, Frame* const frame, const SizeT index) noexcept
    {
        if (tryEnter(slots, slot, generation))
        {
            // Wake the children first, but only if there may be work left for them
            const SizeT firstChild = index * 2u + 2u;

            if (firstChild < frame->nHelpers && frame->hasChunksLeft())
                postHelpers(slots,
                            slot,
                            generation,
                            frame,
                            firstChild,
                            frame->nHelpers - firstChild < 2u ? frame->nHelpers - firstChild : 2u);

            frame->processChunks();
            leave(slots, slot);
        }

        finishHelper(slots);
    }
};


////////////////////////////////////////////////////////////
ParallelForSlots::ParallelForSlots() noexcept = default;


////////////////////////////////////////////////////////////
ParallelForSlots::~ParallelForSlots()
{
    ZA_ASSERT(m_usedMask.loadRelaxed() == 0u &&
              "ParallelForSlots destroyed while a parallelFor using it is in progress");

    // Helper tasks still queued in a pool will look at the gates: wait until all of them have run
    if (m_outstanding.fetchOrAcqRel(destroyBit) == 0u)
        return;

    m_outstanding.waitUntilAcquire([](const U64 outstanding) { return outstanding == destroyBit; });
}

} // namespace za


namespace za::priv
{
////////////////////////////////////////////////////////////
void parallelForErased(ThreadPool&              pool,
                       ParallelForSlots&        slots,
                       const SizeT              count,
                       void* const              f,
                       const ParallelForChunkFn chunkFn,
                       SizeT                    chunkSize,
                       const bool               treeWake) noexcept
{
    using Engine = ParallelForSlots::Engine;

    if (count == 0u)
        return;

    const SizeT nThreads = pool.getWorkerCount() + 1u; // workers and the calling thread

    // Default: equal chunks, about a multiple of `nThreads` of them (so threads on equal cores end together), of about
    // `targetChunkSize` items but 4 to 16 per thread. Short loops of cheap items (e.g. 256K-element array operations)
    // keep few chunks: all threads claim them from one counter, which caps how many a loop can go through.
    if (chunkSize == 0u)
    {
        constexpr SizeT targetChunkSize = 4096u;

        const SizeT perThread = count / (nThreads * targetChunkSize);
        const SizeT nWanted   = nThreads * (perThread < 4u ? 4u : perThread > 16u ? 16u : perThread);

        chunkSize = (count - 1u) / nWanted + 1u;
    }

    const SizeT nChunks  = (count - 1u) / chunkSize + 1u;
    const SizeT nHelpers = nChunks - 1u < nThreads - 1u ? nChunks - 1u : nThreads - 1u;

    Engine::Frame frame{.pool      = &pool,
                        .f         = f,
                        .chunkFn   = chunkFn,
                        .count     = count,
                        .chunkSize = chunkSize,
                        .nChunks   = nChunks,
                        .nHelpers  = nHelpers};

    // No helpers needed: do everything on the calling thread
    if (nHelpers == 0u)
    {
        frame.processChunks();
        return;
    }

    // The caller's own helpers: helpers 0 and 1 (tree wake: they wake the rest), else every helper at once
    const SizeT wanted = treeWake ? (nHelpers < 2u ? nHelpers : 2u) : nHelpers;

    SizeT slot       = ParallelForSlots::slotCount;
    U32   generation = 0u;
    SizeT posted     = 0u;

    // Helpers only touch the frame after entering the gate, which the caller closes and drains before returning
    const auto postMore = [&]() noexcept
    {
        if (slot == ParallelForSlots::slotCount)
        {
            slot = Engine::acquireSlot(slots);

            if (slot == ParallelForSlots::slotCount)
                return; // every gate in use

            generation = Engine::getGeneration(slots, slot);
        }

        posted += Engine::postCallerHelpers(slots, slot, generation, &frame, posted, wanted - posted, treeWake);
    };

    postMore();

    // The caller's chunks. While some of its helpers are missing (every gate was in use, or the helper budget was
    // used up), it tries again after each chunk: a call made at such a moment (e.g. while nested calls on every
    // worker held every gate) gets its helpers as soon as a gate or the budget frees up, instead of running all
    // of its chunks alone however long they take. (The check is a load or two, and only while some are missing.)
    for (SizeT chunk = frame.nextChunk.fetchAddRelaxed(1u); chunk < nChunks; chunk = frame.nextChunk.fetchAddRelaxed(1u))
    {
        const SizeT begin = chunk * chunkSize;
        chunkFn(f, begin, count - begin > chunkSize ? begin + chunkSize : count);

        if (posted < wanted && frame.hasChunksLeft())
            postMore();
    }

    if (slot == ParallelForSlots::slotCount)
        return;

    Engine::closeAndWait(slots, slot); // every chunk is claimed: only wait for the helpers still finishing one
    Engine::releaseSlot(slots, slot);
}

} // namespace za::priv
