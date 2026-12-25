// vr_framewatch.cpp -- see vr_framewatch.hpp.

#include "vr_framewatch.hpp"
#include "vr_api_host.h"
#include "vr_platform.h"
#include "vr_process.hpp"

#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "console.h"

#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strlen.hpp"

namespace qvr::framewatch
{

namespace
{

constexpr int    maxSteps     = 96;
constexpr double stillSeconds = 0.25;  // a frame this long outside a load is told in the log
constexpr double longSeconds  = 0.001; // a step's long calls, counted for vr_frame_steps

struct Step
{
    const char* name{nullptr};
    double      frame{0.0}; // this frame's seconds
    double      sum{0.0};
    double      most{0.0};
    int         longs{0};
};

struct Watch
{
    Step      steps[maxSteps];
    int       count{0};
    int       at{0}; // where the next step is expected: they come in the same order every frame
    double    start{0.0};
    double    last{0.0};
    za::U64   cycles{0};
    long long frames{0};
    bool      open{false};
    bool      playing{false}; // at the frame's start
};
constinit mem::Process<Watch> watch; // the one host frame

// The step of this name, made at its first call; null when the table is full.
[[nodiscard]] Step* find(const char* name)
{
    for (int k = 0; k < watch.count; k++)
    {
        const int i = (watch.at + k) % watch.count;
        if (watch.steps[i].name == name)
        {
            watch.at = i + 1;
            return &watch.steps[i];
        }
    }
    if (watch.count == maxSteps)
    {
        return nullptr;
    }
    Step& s  = watch.steps[watch.count++];
    s.name   = name;
    watch.at = watch.count;
    return &s;
}

// The frame that stood still, its three longest steps, and the main thread's own cycles: few of them mean that it waited.
void tell(double seconds)
{
    const Step* longest[3]{};
    for (int i = 0; i < watch.count; i++)
    {
        const Step* s = &watch.steps[i];
        for (const Step*& l : longest)
        {
            if (!l || s->frame > l->frame)
            {
                const Step* const was = l;
                l                     = s;
                s                     = was;
                if (!s)
                {
                    break;
                }
            }
        }
    }
    char line[256]{};
    for (const Step* l : longest)
    {
        if (l && l->frame >= longSeconds)
        {
            const za::SizeT used = ZA_STRLEN(line);
            q_snprintf(line + used, sizeof(line) - used, "%s%s %.0f ms", used ? ", " : "", l->name, l->frame * 1000.0);
        }
    }
    Con_SafePrintf("frame watch: a frame took %.0f ms (the main thread worked %.0f million cycles): %s\n",
                   seconds * 1000.0,
                   static_cast<double>(plat::threadCycles() - watch.cycles) / 1e6,
                   line);
}

// vr_frame_steps [reset]: each step's average, longest call and calls over a millisecond since the last reset.
void print()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "reset"))
    {
        for (int i = 0; i < watch.count; i++)
        {
            watch.steps[i] = Step{watch.steps[i].name};
        }
        watch.frames = 0;
        return;
    }
    const double frames = static_cast<double>(za::max(watch.frames, 1ll));
    Con_Printf("frame steps: %lld frames in play; average, longest (ms), calls over %.0f ms\n",
               watch.frames,
               longSeconds * 1000.0);
    for (int i = 0; i < watch.count; i++)
    {
        const Step& s = watch.steps[i];
        Con_Printf("  %-26s %8.4f %9.3f %5d\n", s.name, s.sum / frames * 1000.0, s.most * 1000.0, s.longs);
    }
    Con_Printf("frame steps: end\n");
}

} // namespace

void step(const char* name)
{
    if (!watch.open)
    {
        return;
    }
    const double now = Sys_DoubleTime();
    if (Step* s = find(name))
    {
        s->frame += now - watch.last;
    }
    watch.last = now;
}

void registerCommands()
{
    Cmd_AddCommand("vr_frame_steps", print);
}

} // namespace qvr::framewatch

using namespace qvr::framewatch;

extern "C" void VR_FrameWatchBegin(int playing)
{
    for (int i = 0; i < watch.count; i++)
    {
        watch.steps[i].frame = 0.0; // (also after a frame that left early: Host_Error, the shaders' panel)
    }
    watch.at      = 0;
    watch.open    = true;
    watch.playing = playing != 0;
    watch.cycles  = qvr::plat::threadCycles();
    watch.start = watch.last = Sys_DoubleTime();
}

extern "C" void VR_FrameWatchStep(const char* name)
{
    step(name);
}

extern "C" void VR_FrameWatchEnd(int playing)
{
    if (!watch.open)
    {
        return;
    }
    watch.open = false;
    if (!watch.playing || !playing) // (a load's frames are long by nature; the start-up trace tells those)
    {
        return;
    }
    watch.frames++;
    for (int i = 0; i < watch.count; i++)
    {
        Step& s = watch.steps[i];
        s.sum += s.frame;
        s.most = za::max(s.most, s.frame);
        s.longs += s.frame > longSeconds ? 1 : 0;
    }
    if (watch.last - watch.start > stillSeconds)
    {
        tell(watch.last - watch.start);
    }
}
