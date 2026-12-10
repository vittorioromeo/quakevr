// vr_carveperf.cpp -- the carved world's cost a frame; see vr_carveperf.hpp.

#include "q_types.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"
#include "vr_carveperf.hpp"

namespace qvr::carveperf
{
namespace
{

constexpr int    kept   = 256;  // frames with carve work kept
constexpr double idleMs = 0.02; // a frame whose scopes took less: no work (the per-frame upload and bake checks)

// clang-format off
constexpr const char* names[static_cast<int>(Step::Count)]      = {"promote", "merge", "cut", "create", "upload", "light", "lightmap", "bake", "rubble", "blast", "classify", "relight", "wait"};
constexpr const char* scopeNames[static_cast<int>(Step::Count)] = {"carve promote", "carve merge", "carve cut", "carve create",
                                                                   "carve upload", "carve light", "carve lightmap", "carve bake", "carve rubble", "carve blast", "carve classify", "carve relight", "carve wait"};
// clang-format on

struct State
{
    Frame ring[kept];
    int   newest{-1}; // ring's index of the newest frame, -1: none yet
    int   count{0};
    int   depth{0}; // scopes open
};
State state; // seat-shared: the host's frames (one host)

Frame& current()
{
    const unsigned long long serial = profile::nextFrameSerial();
    if (state.newest < 0 || state.ring[state.newest].serial != serial)
    {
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

QVR_DEBUG_CMD void perf_f()
{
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
