// vr_carveperf.cpp -- the carved world's cost a frame; see vr_carveperf.hpp.

#include "q_types.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"
#include "vr_carveperf.hpp"
#include "host.h"

#include "vr_process.hpp"
#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Macros.hpp"

namespace qvr::carveperf
{
namespace
{

constexpr int    kept   = 256;  // frames with carve work kept
constexpr double idleMs = 0.02; // a frame whose scopes took less: no work (the per-frame upload and bake checks)

// clang-format off
constexpr const char* names[static_cast<int>(Step::Count)]      = {"promote", "merge", "cut", "create", "upload", "light", "lightmap", "bake", "rubble", "blast", "classify", "relight", "wait", "body"};
constexpr const char* scopeNames[static_cast<int>(Step::Count)] = {"carve promote", "carve merge", "carve cut", "carve create",
                                                                   "carve upload", "carve light", "carve lightmap", "carve bake", "carve rubble", "carve blast", "carve classify", "carve relight", "carve wait", "carve body"};
// clang-format on

struct State
{
    Frame ring[kept];
    int   newest{-1}; // ring's index of the newest frame, -1: none yet
    int   count{0};
    int   depth{0};       // scopes open
    bool  between{false}; // the carve runs in a frame between two server ticks now (carve::BetweenTicks)
    bool  due{false};     // ... a step of it has to wait for the tick
    int   spare{-1000};   // the last frame without a server tick (host_framecount)
};
mem::Process<State> state;

// carvefast: a window's sums (`vr_geomod_perf reset` to `vr_geomod_perf sum`): every frame with carve work folded in
// when the next one begins; the pool's time summed as its jobs end.
constexpr const char* poolNames[static_cast<int>(Pool::Count)] =
    {"promote", "merge", "cut", "layout", "bake", "relight", "hull", "box3d", "group"};
// Ordinary play retains recent samples without growing a vector for the entire session.
// Explicit benchmark windows keep all samples from reset until the summary.
struct Samples
{
    float             recent[kept]{};
    unsigned          count{};
    float             worst{};
    za::Vector<float> capture;

    void add(float value, bool recording)
    {
        recent[count++ % kept] = value;
        worst                  = za::max(worst, value);
        if (recording)
            capture.pushBack(value);
    }

    void takeSorted(za::Vector<float>& out)
    {
        if (!capture.empty())
            out = ZA_MOVE(capture);
        else
        {
            out.reserve(za::min(count, static_cast<unsigned>(kept)));
            for (unsigned i = 0; i < za::min(count, static_cast<unsigned>(kept)); ++i)
                out.pushBack(recent[i]);
        }
        if (out.size() > 1)
            za::quickSort(out.begin(), out.end());
    }
};
struct Window
{
    double total{};
    bool   recording{};

    double             sum[static_cast<int>(Step::Count)]{};
    double             worst[static_cast<int>(Step::Count)]{};
    Samples            totals; // each carve frame's total
    Samples            cpus;   // and that frame's own CPU time (the profiler's), where kept
    unsigned long long foldedSerial{0};
    unsigned long long sinceSerial{0};
    Frame worstFrame{}; // carvefast4: the carve frame with the most work (its steps: what a worst frame is)
};
mem::Process<Window> window;
struct Counters
{
    za::Atomic<za::I64> poolNs[static_cast<int>(Pool::Count)]{};    // seat-shared: any thread's jobs
    za::Atomic<za::I64> poolCalls[static_cast<int>(Pool::Count)]{}; // seat-shared: any thread's jobs
    int                 putOffs[static_cast<int>(PutOff::Count)]{}; // seat-shared: the one world's carve (main thread)
    int                 islandCounts[3]{}; // seat-shared: the one world's carve (main thread): taken, pieces, left
};
mem::Process<Counters> counters;

[[nodiscard]] double frameCpuMs(unsigned long long serial);

void fold(const Frame& f)
{
    if (f.serial < window.sinceSerial || (window.foldedSerial && f.serial <= window.foldedSerial))
    {
        return;
    }
    window.foldedSerial = f.serial;
    for (int i = 0; i < static_cast<int>(Step::Count); ++i)
    {
        window.sum[i] += f.ms[i];
        window.worst[i] = za::max(window.worst[i], f.ms[i]);
    }
    window.total += f.totalMs;
    window.totals.add(static_cast<float>(f.totalMs), window.recording);
    if (f.totalMs > window.worstFrame.totalMs)
    {
        window.worstFrame = f;
    }
    const double cpu = frameCpuMs(f.serial);
    if (cpu >= 0.0)
    {
        window.cpus.add(static_cast<float>(cpu), window.recording);
    }
}

Frame& current()
{
    const unsigned long long serial = profile::nextFrameSerial();
    if (state.newest < 0 || state.ring[state.newest].serial != serial)
    {
        if (state.newest >= 0)
        {
            fold(state.ring[state.newest]);
        }
        state.newest                    = (state.newest + 1) % kept;
        state.ring[state.newest]        = Frame{};
        state.ring[state.newest].serial = serial;
        state.count                     = za::min(state.count + 1, kept);
    }
    return state.ring[state.newest];
}

// The frame's own CPU time (the profiler's history), -1 when not kept.
[[nodiscard]] double frameCpuMs(unsigned long long serial)
{
    const unsigned long long recorded = profile::nextFrameSerial() - 1;
    profile::FrameSample     s;
    if (serial > recorded || recorded - serial >= static_cast<unsigned long long>(profile::frameHistorySize) ||
        !profile::frameSample(static_cast<int>(recorded - serial), s))
    {
        return -1.0;
    }
    return static_cast<double>(s.cpuMs);
}

[[nodiscard]] float at(const za::Vector<float>& v, double q)
{
    if (v.empty())
    {
        return 0.f;
    }
    return v[za::min(v.size() - 1, static_cast<za::SizeT>(q * static_cast<double>(v.size())))];
}

// vr_geomod_perf reset | sum [label]: the window's carve frames (count, their carve work's sum, mean, p50, p99 and
// worst, their own CPU's p50, p99 and worst), each step's sum and worst frame, the pool's time by job.
void windowReset()
{
    window             = Window{};
    window.sinceSerial = profile::nextFrameSerial();
    window.recording   = true;
    for (int i = 0; i < static_cast<int>(Pool::Count); ++i)
    {
        counters.poolNs[i].storeRelaxed(0);
        counters.poolCalls[i].storeRelaxed(0);
    }
    for (int& n : counters.putOffs)
    {
        n = 0;
    }
    for (int& n : counters.islandCounts)
    {
        n = 0;
    }
}

void windowSum(const char* label)
{
    if (state.newest >= 0 && state.ring[state.newest].serial < profile::nextFrameSerial())
    {
        fold(state.ring[state.newest]);
    }
    const double      total = window.total;
    const int         n     = static_cast<int>(window.totals.count);
    za::Vector<float> totals, cpus;
    window.totals.takeSorted(totals);
    window.cpus.takeSorted(cpus);
    if (!window.recording && n > kept)
        Con_Printf("carveperf: percentiles cover the last %d samples. Use reset before a full capture.\n", kept);
    window.recording = false;
    Con_Printf(
        "carveperf_sum %s: frames %llu, carve frames %d, carve ms sum %.2f mean %.3f p50 %.3f p99 %.3f worst "
        "%.3f; those frames' cpu p50 %.3f p99 %.3f worst %.3f\n",
        label,
        profile::nextFrameSerial() - window.sinceSerial,
        n,
        total,
        n ? total / n : 0.0,
        static_cast<double>(at(totals, 0.5)),
        static_cast<double>(at(totals, 0.99)),
        static_cast<double>(window.totals.worst),
        static_cast<double>(at(cpus, 0.5)),
        static_cast<double>(at(cpus, 0.99)),
        static_cast<double>(window.cpus.worst));
    Con_Printf("carveperf_steps %s (sum/worst ms):", label);
    for (int i = 0; i < static_cast<int>(Step::Count); ++i)
    {
        if (window.sum[i] > 0.0)
        {
            Con_Printf(" %s %.2f/%.2f", names[i], window.sum[i], window.worst[i]);
        }
    }
    Con_Printf("\ncarveperf_worst %s (the worst carve frame's steps, ms):", label);
    for (int i = 0; i < static_cast<int>(Step::Count); ++i)
    {
        if (window.worstFrame.ms[i] >= 0.005)
        {
            Con_Printf(" %s %.2f", names[i], window.worstFrame.ms[i]);
        }
    }
    Con_Printf("\ncarveperf_pool %s (ms/calls):", label);
    double pool = 0.0;
    for (int i = 0; i < static_cast<int>(Pool::Count); ++i)
    {
        const double ms = static_cast<double>(counters.poolNs[i].loadRelaxed()) / 1e6;
        pool += ms;
        Con_Printf(" %s %.2f/%lld", poolNames[i], ms, static_cast<long long>(counters.poolCalls[i].loadRelaxed()));
    }
    Con_Printf(" total %.2f\n", pool);
    Con_Printf(
        "carveperf_put_off %s (frames a step was left for the next: the light's slices not stopped in time): light "
        "%d carve %d\n",
        label,
        counters.putOffs[static_cast<int>(PutOff::Light)],
        counters.putOffs[static_cast<int>(PutOff::Carve)]);
    Con_Printf("carveperf_islands %s (pieces a cut left hanging in the air): taken %d pieces %d left %d\n",
               label,
               counters.islandCounts[0],
               counters.islandCounts[1],
               counters.islandCounts[2]);
}

QVR_DEBUG_CMD void perf_f()
{
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "reset"))
    {
        windowReset();
        return;
    }
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "sum"))
    {
        windowSum(Cmd_Argc() > 2 ? Cmd_Argv(2) : "window");
        return;
    }
    const int want  = Cmd_Argc() > 1 ? za::max(1, Q_atoi(Cmd_Argv(1))) : 16;
    int       shown = 0;
    Frame     f;
    for (int back = 0; back < want && frame(back, f); ++back)
    {
        Con_Printf("carveperf: frame %llu (%llu ago): carve %.2f ms, the frame's CPU %.2f ms:",
                   f.serial,
                   profile::nextFrameSerial() - f.serial,
                   f.totalMs,
                   frameCpuMs(f.serial));
        for (int i = 0; i < static_cast<int>(Step::Count); ++i)
        {
            if (f.ms[i] > 0.0)
            {
                Con_Printf(" %s %.2f", names[i], f.ms[i]);
            }
        }
        Con_Printf("\n");
        ++shown;
    }
    if (!shown)
    {
        Con_Printf("carveperf: no frame with carve work yet\n");
    }
}

} // namespace

void putOff(PutOff what)
{
    counters.putOffs[static_cast<int>(what)]++;
}

void islands(int taken, int pieces, int left)
{
    counters.islandCounts[0] += taken;
    counters.islandCounts[1] += pieces;
    counters.islandCounts[2] += left;
}

Scope::Scope(Step step) : start_{za::Clock::nowNanoseconds()}, step_{step}
{
    profile::begin(scopeNames[static_cast<int>(step)], false);
    ++state.depth;
}

Scope::~Scope()
{
    profile::end();
    --state.depth;
    const double ms = static_cast<double>(za::Clock::nowNanoseconds() - start_) / 1e6;
    if (ms < idleMs && (state.newest < 0 || state.ring[state.newest].serial != profile::nextFrameSerial()))
    {
        return; // (a frame's idle check: no work, not kept)
    }
    Frame& f = current();
    f.ms[static_cast<int>(step_)] += ms;
    if (state.depth == 0)
    {
        f.totalMs += ms;
    }
}

PoolScope::PoolScope(Pool pool) : start_{za::Clock::nowNanoseconds()}, pool_{pool}
{
}

PoolScope::~PoolScope()
{
    (void)counters.poolNs[static_cast<int>(pool_)].fetchAddRelaxed(za::Clock::nowNanoseconds() - start_);
    (void)counters.poolCalls[static_cast<int>(pool_)].fetchAddRelaxed(1);
}

const char* stepName(Step step)
{
    return names[static_cast<int>(step)];
}

bool frame(int back, Frame& out)
{
    if (back < 0 || back >= state.count)
    {
        return false;
    }
    out = state.ring[(state.newest - back + kept) % kept];
    return true;
}

double worstSince(unsigned long long since, Frame* worst)
{
    double most = 0.0;
    Frame  f;
    for (int back = 0; frame(back, f) && f.serial >= since; ++back)
    {
        if (f.totalMs > most)
        {
            most = f.totalMs;
            if (worst)
            {
                *worst = f;
            }
        }
    }
    return most;
}

double frameCpu(unsigned long long serial)
{
    return frameCpuMs(serial);
}

void registerCommands()
{
    Cmd_AddCommand("vr_geomod_perf", perf_f);
}

} // namespace qvr::carveperf

namespace qvr::carve
{

BetweenTicks::BetweenTicks()
{
    carveperf::state.between = true;
    carveperf::state.due     = false;
}

BetweenTicks::~BetweenTicks()
{
    carveperf::state.between = false;
}

bool betweenTicks()
{
    return carveperf::state.between;
}

void leaveToTick()
{
    carveperf::state.due = true;
}

bool tickIsDue()
{
    return za::exchange(carveperf::state.due, false);
}

void noteSpareFrame()
{
    carveperf::state.spare = host_framecount;
}

bool tickFrame()
{
    const int since = host_framecount - carveperf::state.spare;
    return since > 0 && since <= 2;
}

} // namespace qvr::carve
