#pragma once
#include "vr_game_values.hpp"
#include "vr_move.hpp"
#include "vr_netmove.hpp"

namespace qvr
{
// Server-side equivalent of the seat impulse FIFO. A strike and its yaw
// travel with the command even when multiple moves arrive before a tick.
struct MoveImpulses
{
    struct Event
    {
        int    impulse{};
        VrKick pose{};
        float  yaw{};
    };
    // A move acknowledgement lets the sender refill its entire reliable press window.
    // Leave room for that burst even when previous impulses are still waiting for QC.
    static constexpr int capacity = 2 * netmove::pressesMost;
    [[nodiscard]] bool   canAcknowledge(int buffered) const
    {
        return count + buffered <= capacity - netmove::pressesMost;
    }
    Event waiting[capacity]{}, delivered{};
    int   first{}, count{};
    bool  bindStrike{};

    void add(int impulse)
    {
        bindStrike = isStrikeImpulse(impulse);
        if (!impulse)
            return;
        if (count == capacity)
        {
            first = (first + 1) % capacity;
            --count;
        }
        waiting[(first + count) % capacity] = Event{impulse};
        ++count;
    }
    // Called after the VR block of this same move passes moveguard.
    void attach(const VrMove& move)
    {
        if (bindStrike && count && move.kick.tracked())
        {
            auto& e = waiting[(first + count - 1) % capacity];
            e.pose  = move.kick;
            e.yaw   = move.headAngles.y;
        }
        bindStrike = false;
    }
    void keepNewest()
    {
        if (count <= 1)
            return;
        first = (first + count - 1) % capacity;
        count = 1;
    }
    int take()
    {
        delivered = {};
        if (!count)
            return 0;
        delivered = waiting[first];
        first     = (first + 1) % capacity;
        --count;
        return delivered.impulse;
    }
};
} // namespace qvr
