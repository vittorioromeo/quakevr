#include "vr_fixedclock.h"
#include "vr_process.hpp"
#include "host.h"
#include "cvars/vr_cvars_misc_f.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::fixedclock
{
namespace
{
struct Clock
{
    za::U64 count{};
    bool    started{};
};
mem::Process<Clock> fixed;

// vr_fixed_frames' host frame (vr_fixed_frames_rate: 72, a server frame with each; 90, a headset's frames over the
// server's 72 Hz, the drawn motion's smoothness tests).
[[nodiscard]] double fixedFrameDt()
{
    const float rate = vr_fixed_frames_rate.value;
    return rate == 72.f || rate < 10.f ? tick : 1.0 / static_cast<double>(za::min(rate, 1000.f));
}

} // namespace

// A repeatable jitter: frame k's time off by up to `amount` frames (a hash of k: the same every run), none for frame 0.
[[nodiscard]] double jitter(za::U64 k, double amount)
{
    if (k == 0 || amount <= 0.0)
    {
        return 0.0;
    }
    za::U64 x = k * 0x9E3779B97F4A7C15ull;
    x ^= x >> 30;
    x *= 0xBF58476D1CE4E5B9ull;
    x ^= x >> 27;
    x *= 0x94D049BB133111EBull;
    x ^= x >> 31;
    const double u = static_cast<double>(x >> 11) / 9007199254740992.0; // [0, 1)
    return (u * 2.0 - 1.0) * amount;
}

double displayTime()
{
    return static_cast<double>(fixed.count) * fixedFrameDt();
}

extern "C" double VR_StartFixedClock()
{
    if (fixed.started || vr_fixed_frames.value == 0.f)
        return 0.0;
    fixed.started = true;
    return fixedFrameDt();
}

extern "C" double VR_FixedFrameTime(double elapsed)
{
    if (vr_fixed_frames.value == 0.f)
        return elapsed;
    // vr_fixed_frames_jitter: each frame's time off by up to that fraction of a frame, as a headset's (the
    // frames' times jittered, not their lengths: no drift).
    const double jitter = za::clamp(static_cast<double>(vr_fixed_frames_jitter.value), 0.0, 0.45);
    fixed.count++;
    // vr_fixed_frames_stutter: every this many frames one dropped (this one twice as long).
    const za::U64 stutter = static_cast<za::U64>(za::max(vr_fixed_frames_stutter.value, 0.f));
    const double  frames  = stutter > 1 && fixed.count % stutter == 0 ? 2.0 : 1.0;
    return fixedFrameDt() *
           (frames + fixedclock::jitter(fixed.count, jitter) - fixedclock::jitter(fixed.count - 1, jitter));
}

extern "C" int VR_FixedServerFrame(double* frameTime)
{
    // Let the host schedule ticks for independently paced views or jitter tests.
    if (vr_fixed_frames.value == 0.f || fixedFrameDt() != tick || host_fixedtick.value != 0.f ||
        vr_fixed_frames_jitter.value > 0.f)
        return -1;
    *frameTime = tick;
    return 1;
}
} // namespace qvr::fixedclock
