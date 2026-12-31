#pragma once

#include "vr_netmove.hpp"
#include "Zancle/Container/Array.hpp"

namespace qvr::netmove
{
// Only fill gaps within the retained history. A delayed packet can be a whole
// ring behind a pending move and still be close to the last executed move.
constexpr bool mayStoreMove(za::U32 seq, za::U32 resident, za::U32 last)
{
    return seq >= resident && (seq > last || last - seq < ring);
}

static_assert(!mayStoreMove(1, ring + 1, ring));
static_assert(mayStoreMove(ring + 1, 1, ring));
static_assert(mayStoreMove(3, 0, 4));

// A slot owns both the delta base and its timing. Zero denotes no base, even after clear().
template <class Timing>
class MoveHistory
{
public:
    struct Sample
    {
        MoveSeq seq;
        Timing  time;
        Quant   move;
    };
    enum class Admission
    {
        Stale,
        Repeat,
        New
    };

    [[nodiscard]] const Sample* find(MoveSeq seq) const
    {
        const auto& s = slots[seq.value % ring];
        return seq.value && s.seq == seq ? &s : nullptr;
    }

    // Locally generated moves are consecutive. Quantize straight into the outgoing slot.
    void record(MoveSeq seq, const WireMove& move, Timing time)
    {
        const Sample* prev = find({seq.value - 1});
        auto&         s    = slots[seq.value % ring];
        quantize(move, s.move, prev ? &prev->move : nullptr);
        s.seq  = seq;
        s.time = time;
    }

    [[nodiscard]] Admission receive(MoveSeq seq, MoveSeq last, const Quant& move, Timing time)
    {
        auto& s = slots[seq.value % ring];
        if (!seq.value || !mayStoreMove(seq.value, s.seq.value, last.value))
            return Admission::Stale;
        const bool repeat = s.seq == seq;
        if (!repeat)
            s.time = time;
        s.seq  = seq;
        s.move = move;
        return repeat ? Admission::Repeat : Admission::New;
    }

    void clear()
    {
        for (auto& s : slots)
            s.seq = {};
    }

private:
    za::Array<Sample, ring> slots{};
};
} // namespace qvr::netmove
