// vr_sleep.cpp -- the frame cap and generated frames share the same wait routine (Windows 10 1803 and later).
// Each thread sleeps on its own high-resolution timer. It keeps its precision (tenths of a millisecond) whatever the system
// timer's resolution: SDL_Delay (Sleep) wakes at the system timer's ticks, and Windows 11 ignores a process's
// timeBeginPeriod (which SDL makes, 1 ms) while its window is hidden or covered (a headset player's desktop window, a
// test run in the background): then each 1 ms sleep took 15.6 ms and a 90 fps cap ran at 64. One sleep up to the
// timer's expected lateness before the end (learnt as Sys_WaitUntil learns SDL_Delay's: Welford's mean and variance),
// then Sys_WaitUntil's short spin. The timer itself is vr_platform_win.cpp's (plat::hiResSleep; includes10).


#ifdef _WIN32
    #include "Zancle/Math/Clamp.hpp"
    #include "Zancle/Math/MinMax.hpp"
    #include "Zancle/Math/Sqrt.hpp"
    #include "vr_api_host.h"
    #include "vr_platform.h"
#endif

extern "C" double Sys_DoubleTime(void);

namespace
{

#ifdef _WIN32
// Learn lateness separately for the frame limiter and the presentation worker.
struct HiResTimer
{
    double estimate = 2e-4; // the lateness allowed for: the mean + 1.5 standard deviations
    double mean     = 2e-4;
    double m2       = 0.0;
    double count    = 1.0;
};
constinit thread_local HiResTimer hr; // seat-shared: per waiting thread

using qvr::plat::hiResSleep;
#endif

} // namespace

// Sleep on the high-resolution timer until its expected lateness before `endtime` (*now: the time, on
// entry and after). Return 0 if that timer is unavailable so the caller can fall back to SDL_Delay.
extern "C" int VR_HiResSleepUntil(double endtime, double* now)
{
#ifdef _WIN32
    if (!hiResSleep(0.0)) // the timer exists
    {
        return 0;
    }
    while (*now + hr.estimate < endtime)
    {
        const double before = *now;
        const double asked  = endtime - *now - hr.estimate;
        if (!hiResSleep(asked))
        {
            return 0; // the timer failed: SDL_Delay's sleeps cover the rest (not the caller's busy-wait)
        }
        *now = Sys_DoubleTime();

        if (hr.count < 1e6)
        {
            ++hr.count;
            const double observed = za::max(0.0, *now - before - asked);
            const double delta    = observed - hr.mean;
            hr.mean += delta / hr.count;
            hr.m2 += delta * (observed - hr.mean);
            const double stddev = za::sqrt(hr.m2 / (hr.count - 1.0));
            hr.estimate         = za::clamp(hr.mean + 1.5 * stddev, 5e-5, 2e-3);
        }
    }
    return 1;
#else
    (void)endtime;
    (void)now;
    return 0;
#endif
}
