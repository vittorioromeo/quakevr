#pragma once
#include "vr_move.hpp"
#include "vr_impulsequeue.h"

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
    Event waiting[QVR_IMPULSES_MAX]{}, delivered{};
    int   first{}, count{};
    bool  bindStrike{};

    void add(int impulse)
    {
        bindStrike = impulse == 19 || impulse == 113 || impulse == 114;
        if (!impulse)
            return;
        if (count == QVR_IMPULSES_MAX)
        {
            first = (first + 1) % QVR_IMPULSES_MAX;
            --count;
        }
        waiting[(first + count) % QVR_IMPULSES_MAX] = Event{impulse};
        ++count;
    }
    // Called after the VR block of this same move passes moveguard.
    void attach(const VrMove& move)
    {
        if (bindStrike && count && move.kick.tracked())
        {
            auto& e = waiting[(first + count - 1) % QVR_IMPULSES_MAX];
            e.pose  = move.kick;
            e.yaw   = move.headAngles.y;
        }
        bindStrike = false;
    }
    void keepNewest()
    {
        if (count <= 1)
            return;
        first = (first + count - 1) % QVR_IMPULSES_MAX;
        count = 1;
    }
    int take()
    {
        delivered = {};
        if (!count)
            return 0;
        delivered = waiting[first];
        first     = (first + 1) % QVR_IMPULSES_MAX;
        --count;
        return delivered.impulse;
    }
};
} // namespace qvr
