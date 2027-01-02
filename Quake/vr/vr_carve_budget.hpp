#pragma once

#include "vr_jobs.hpp"
#include "vr_brushes.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "vr_carveperf.hpp"
#include "host.h"
#include "sys.h"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::carve
{
// Avoid polling for large batches. They can run while the frame renders.
inline constexpr int smallBatch = 16;

// Share the tick's remaining time across preparation steps, including any worker waits.
// A zero deadline keeps the ordinary per-step budget (also used by saves and drills).
[[nodiscard]] inline double remaining(double budgetMs, double until, double now)
{
    return until > 0.0 ? za::min(budgetMs, za::max(0.0, (until - now) * 1000.0)) : budgetMs;
}

// What a step of the carve may take of a frame: `most` ms, and no more than `part` of the frames' length as they come
// (but `least`). At 360 a second a crater takes a frame or two longer (3 ms each) and none of them is missed for it.
[[nodiscard]] inline double share(double most, double part = 0.15, double least = 0.3)
{
    return za::min(most, za::max(least, host_rawframetime * 1000.0 * part));
}

// ... and a part of what goes on beside it, or a wait for the pool: all of `most` at a headset's rates, 0.11 ms at 360 frames a second.
[[nodiscard]] inline double smallShare(double most)
{
    return share(most, 0.04, 0.0);
}

// The carve runs in a frame between two server ticks: nothing waits for the pool there, the next frame comes soon.
[[nodiscard]] bool betweenTicks();
void               leaveToTick();

// Whether what changes (a swap, ids of hidden pieces) can show in this frame; if not, its step is left to the tick.
template <typename Changed>
[[nodiscard]] bool showsNow(const Changed& changed)
{
    if (!betweenTicks() || brushes::drawnNow(changed))
    {
        return true;
    }
    leaveToTick();
    return false;
}

// A short opportunity to consume a freshly dispatched job before returning to the frame.
// Never claim the job here. A busy pool must leave the work for the next tick.
[[nodiscard]] inline bool ready(const jobs::Future<void>& job, double until)
{
    if (job.ready())
    {
        return true;
    }
    if (until <= 0.0 || betweenTicks())
    {
        return false;
    }
    const double left = za::min((until - Sys_DoubleTime()) * 1000.0, static_cast<double>(vr_brush_sync_ms.value));
    if (left <= 0.0)
    {
        return false;
    }
    QVR_CARVE_PERF(Wait);
    const auto by = jobs::deadlineIn(za::min(left, smallShare(0.3)));
    while (jobs::pauseBefore(by))
    {
        if (job.ready())
        {
            return true;
        }
    }
    return false;
}
} // namespace qvr::carve
