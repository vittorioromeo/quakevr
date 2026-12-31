#pragma once

#include "q_defs.h"
#include "common.h"
#include "vr_protocol.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::effects
{
// A negative first offset cannot denote the datagram's leading event span.
// Inline spans instead cover the next complete effect (including rest/carry).
// Old readers consume the same two shorts and apply the original payload.
// -1 introduces another counter before the length. Never split the group.
constexpr int header = 6;
struct Span
{
    sizebuf_t& msg;
    int        start;
    Span(sizebuf_t& out, za::U16 generation) : msg{out}, start{out.cursize}
    {
        counter(generation);
    }
    void counter(za::U16 value)
    {
        MSG_WriteByte(&msg, protocol::svc_quakevr);
        MSG_WriteByte(&msg, protocol::QVR_SVC_EVENTS);
        MSG_WriteShort(&msg, -1);
        MSG_WriteShort(&msg, static_cast<short>(value));
    }
    void finish() const
    {
        const auto n        = static_cast<za::U16>(start + header - msg.cursize);
        msg.data[start + 2] = static_cast<byte>(n);
        msg.data[start + 3] = static_cast<byte>(n >> 8);
    }
};

struct Slot
{
    za::U16 wound{}, rope{}, bladeUpdate{}, ropeUpdate{};
    za::U16 broadcastPose{}, broadcastRest{};
    bool    wounded{};
};
struct Slots
{
    za::Vector<Slot> slots;
    Slot&            operator[](int num)
    {
        const auto i = static_cast<za::SizeT>(num);
        if (slots.size() <= i)
            slots.resize(i + 1);
        return slots[i];
    }
};

// A removal announces the next lifetime. A new update can announce it first.
// Thus a delayed clear for that same lifetime does nothing. Wounds within
// one lifetime are additive; rope poses and blade streams are latest-only.
struct Counter
{
    za::U16                      value{};
    bool                         known{};
    [[nodiscard]] constexpr bool older(za::U16 n) const
    {
        return known && static_cast<za::U16>(n - value) >= 0x8000;
    }
    [[nodiscard]] constexpr bool advance(za::U16 n)
    {
        if (known && (value == n || older(n)))
            return false;
        known = true;
        value = n;
        return true;
    }
};
static_assert([]
{
    Counter c;
    return c.advance(65535) && c.advance(0) && !c.advance(65535) && !c.advance(0) && c.advance(3) && c.older(1) &&
           !c.older(3);
}());
} // namespace qvr::effects
