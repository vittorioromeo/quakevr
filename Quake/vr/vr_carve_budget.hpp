#pragma once

#include "vr_jobs.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "vr_carveperf.hpp"
#include "host.h"
#include "sys.h"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::carve
{
// Avoid polling for large batches. They can run while the frame renders.
inline constexpr int smallBatch = 16;

// What a frame may give one part of a carve's work on the main thread, `most` ms at the most: a twenty-fifth of it. All
// of `most` at a headset's rates, 0.11 ms at 360 frames a second, where the same work takes more frames but no longer.
[[nodiscard]] inline double frameShare(double most)
{
    return za::min(most, host_rawframetime * 1000.0 * 0.04);
}

// Share the tick's remaining time across preparation steps, including any worker waits.
// A zero deadline keeps the ordinary per-step budget (also used by saves and drills).
[[nodiscard]] inline double remaining(double budgetMs, double until, double now)
{
    return until > 0.0 ? za::min(budgetMs, za::max(0.0, (until - now) * 1000.0)) : budgetMs;
}

// A short opportunity to consume a freshly dispatched job before returning to the frame.
// Never claim the job here. A busy pool must leave the work for the next tick.
[[nodiscard]] inline bool ready(const jobs::Future<void>& job, double until)
{
    if (job.ready())
    {
        return true;
    }
    if (until <= 0.0)
    {
        return false;
    }
    const double left = za::min((until - Sys_DoubleTime()) * 1000.0, static_cast<double>(vr_brush_sync_ms.value));
    if (left <= 0.0)
    {
        return false;
    }
    QVR_CARVE_PERF(Wait);
    const auto by = jobs::deadlineIn(za::min(left, frameShare(0.3)));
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
