// vr_profile.cpp -- see vr_profile.hpp.
//
// Each scope is a node of a call tree, keyed by its parent and its name (the eyes' scopes are
// apart, under "eye L" and "eye R"). A frame adds up each node's CPU time and calls; at the frame's
// end they are folded into the interval's sums and maxima. GPU scopes also record a timestamp
// query at each end, into the frame's slot of a ring: a slot is read back once its last query
// is available (a few frames later), so the CPU never waits for the GPU; only when the ring comes
// round to a slot still pending is it read waiting (counted as a stall in the report).

#include "q_types.h"
#include "cvar_type.h"
#include "vr_strings.hpp"
#include "vr_profile_view.hpp"
#include "vr_process.hpp"
#include "vr_api_runtime.h"
#include "vr_tracy.h"
#include "vr_profile_systems.hpp"
#include "vr_host_status.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "vr_profile.h"
#include "vr_files.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_g.hpp"

#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <stdarg.h>
#include <stdio.h>
#include <time.h>

extern "C" cvar_t host_maxfps;
extern "C"
{
    int             vr_profile_on     = 0;
    int             vr_profile_fine   = 0;
    int             vr_profile_render = 0; // seat-shared: the profiler's frame flag (vr_profile_detail 3)
    int             vr_profile_inqc   = 0;
    vr_profcounts_t vr_profcounts;
    int             vr_gl_markers_on = 0;
    int       vr_glct_on = 0; // seat-shared: the GL context's timing flag (qeyeprof, vr_profile_glcalls; vr_profile.h)
    long long vr_glct_t0 = 0; // seat-shared: the GL context's (one GL call at a time)
    vr_glct_t vr_glct;        // seat-shared: the GL context's totals
}

#if !defined(__aarch64__)
extern "C" long long VR_GLCTNow()
{
    return za::Clock::nowNanoseconds();
}
#endif

extern "C" double VR_GLCTHz()
{
#if defined(__aarch64__)
    long long f;
    __asm__ volatile("mrs %0, cntfrq_el0" : "=r"(f));
    return f > 0 ? static_cast<double>(f) : 1e9;
#else
    return 1e9;
#endif
}

namespace
{

// The GPU scopes' GL debug groups (vr_gl_markers): bit k set while the main thread's scope at depth k pushed one.
// Scopes deeper than 64 push none; a Host_Error's are closed before its longjmp (onHostError), what else is left open
// at a frame's start then (VR_ProfileFrame).
struct GlMarkerStack
{
    za::U64     pushed       = 0;
    int         depth        = 0;
    int         frameGroups  = 0; // this frame's groups pushed so far, and their deepest nesting
    int         frameDeepest = 0;
    int         lastGroups   = 0; // the last whole frame's (vr_gl_markers_report)
    int         lastDeepest  = 0;
    int         lastLeftOpen = 0;  // scopes still open at the frame's start (a modal dialog's frames): closed then
    const char* names[64]    = {}; // each depth's scope or group (vr_gl_passes' breakers: where they are)
};
struct ProfilerHost
{
    qvr::profile::Sample      sample{};
    const qvr::profile::View* graphics{};
    GlMarkerStack             markers{};
};
qvr::mem::Process<ProfilerHost> profiler;
void                            glMarkerPush(const char* name, bool gpu)
{
    const int d = profiler.markers.depth++;
    if (d >= 64)
    {
        return;
    }
    profiler.markers.names[d] = name;
    const za::U64 bit         = za::U64{1} << d;
    if (gpu && vr_gl_markers_on)
    {
        profiler.graphics->push(name);
        profiler.markers.pushed |= bit;
        ++profiler.markers.frameGroups;
        profiler.markers.frameDeepest = za::max(profiler.markers.frameDeepest, d + 1);
    }
    else
    {
        profiler.markers.pushed &= ~bit;
    }
}

void glMarkerPop()
{
    if (profiler.markers.depth <= 0)
    {
        return;
    }
    const int d = --profiler.markers.depth;
    if (d < 64 && ((profiler.markers.pushed >> d) & 1u))
    {
        profiler.markers.pushed &= ~(za::U64{1} << d);
        profiler.graphics->pop();
    }
}

void glMarkerFrame()
{
    profiler.markers.lastLeftOpen = profiler.markers.depth;
    while (profiler.markers.depth > 0)
    {
        glMarkerPop();
    }
    profiler.markers.lastGroups   = profiler.markers.frameGroups;
    profiler.markers.lastDeepest  = profiler.markers.frameDeepest;
    profiler.markers.frameGroups  = 0;
    profiler.markers.frameDeepest = 0;
    vr_gl_markers_on              = 0;
}

void glMarkersReport_f()
{
    const int glDepth = profiler.graphics ? profiler.graphics->depth() : -1;
    Con_Printf(
        "vr_gl_markers %d (%s): the last frame's GL debug groups %d, nested %d deep; scopes left open at its "
        "start %d; the GL's group stack now %d (1: none open)\n",
        static_cast<int>(qvr::vr_gl_markers.value),
        vr_gl_markers_on ? "on" : "off",
        profiler.markers.lastGroups,
        profiler.markers.lastDeepest,
        profiler.markers.lastLeftOpen,
        static_cast<int>(glDepth));
}

} // namespace

extern "C" void VR_GLMarkerBegin(const char* name)
{
    glMarkerPush(name, true);
}

extern "C" void VR_GLMarkerEnd()
{
    glMarkerPop();
}

namespace qvr::profile
{


namespace
{

// The frame budget: the headset's refresh period, else (the mock, which does not tell it) 90 Hz; the flat screen's
// host_maxfps.
[[nodiscard]] double budgetMs()
{
    const double display = displayPeriodMs();
    if (display > 0.0)
    {
        return display;
    }
    if ((!profiler.graphics || !profiler.graphics->inVR()) && host_maxfps.value > 0.f)
    {
        return 1000.0 / host_maxfps.value;
    }
    return 1000.0 / 90.0;
}

// Frames over this threshold are counted separately from the averages.
double hitchMs()
{
    return vr_profile_slow_ms.value > 0.f ? static_cast<double>(vr_profile_slow_ms.value) : 250.0;
}
// GPU frames in flight before a slot is read waiting.
constexpr int gpuSlots = 6;

struct Node
{
    const char*     name{nullptr};
    int             parent{-1};
    int             depth{0};
    za::Vector<int> children;
    int             system{0}; // vr_profile_systems.hpp: what its own time is
    int             view{0};

    // This frame.
    za::I64 frameNs{0};
    int     frameCalls{0};
    int     frameDraws{0}; // the draw calls made inside it (vr_profcounts.drawcalls), its children's included
    za::I64 frameGl[VR_GLCT_KINDS]{}; // qeyeprof (vr_profile_glcalls): ticks inside GL calls, by kind, children's in
    za::I64 frameGlCalls[VR_GLCT_KINDS]{}; // and the calls
    bool    cpuTouched{false};
    double  gpuFrameMs{0.0};
    bool    gpuTouched{false};

    // This interval.
    double  cpuSum{0.0}; // ms
    double  cpuMax{0.0};
    za::I64 calls{0};
    za::I64 draws{0};
    double  gpuSum{0.0};
    double  gpuMax{0.0};
    bool    gpu{false};
    za::I64 glTicks[VR_GLCT_KINDS]{}; // qeyeprof: this interval's (kept frames only)
    za::I64 glCalls[VR_GLCT_KINDS]{};
};


struct Open
{
    int       node;
    za::I64   start;
    int       gpuRec; // -1: CPU only
    int       draws0; // vr_profcounts.drawcalls at its start
    bool      gl;     // qeyeprof: vr_glct at its start in glAt (vr_glct_on)
    vr_glct_t glAt;
};


// Adds what vr_glct gained since `at` to a node's frame (by kind).
void glFold(za::I64* ticks, za::I64* calls, const vr_glct_t& at)
{
    for (int k = 0; k < VR_GLCT_KINDS; k++)
    {
        ticks[k] += vr_glct.ticks[k] - at.ticks[k];
        calls[k] += vr_glct.calls[k] - at.calls[k];
    }
}

struct GpuRec
{
    int node;
    int begin;
    int end;
    int parent; // the GPU scope it is in (a node), or -1: its time adds to the frame's GPU time
};

struct GpuSlot
{
    za::Vector<unsigned> queries;
    int                  used{0};
    za::Vector<GpuRec>   recs;
    bool                 pending{false};
};


// ---- The always-on phases (vr_profile.hpp) ----

struct PhaseInfo
{
    const char* name;
    bool        gpu;
};
constexpr PhaseInfo phaseInfo[PhaseCount] =
    {{"xr wait", false},
     {"xrWaitFrame", false},
     {"commands", false},
     // clang-format off
    {"server", false}, {"SV_Physics", false}, {"client read", false}, {"view entities", false}, {"screen", false},
    {"eye L", true}, {"eye R", true}, {"xr acquire", true}, {"xr release", true}, {"xr submit", true}, {"swap", false},
    {"run particles", false}, {"sound", false}, {"rigid bodies", false}, {"shadow maps", true}, {"world+brush", true},
    {"alias", true}, {"particles", true}, {"vr particles", true}, {"vr scene effects", true}, {"decals", true},
    {"sky", true}, {"water", true}, {"translucent", true}, {"lights", true}, {"view model", true}, {"heat haze", true}, {"blob shadows", true},
    {"env cube", true}, {"bloom", true}, {"postprocess", true}, {"upscale", true}, {"ui", true}, {"hidden area", true},
    {"mirror", true}, {"spectator", true}, {"window view", true}, {"3D", true},
    {"particle sim", false}, {"particle light", false}, {"particle verts", false}, {"particle lying", false},
    {"drips", false}, {"bloodstreams", false}};
// clang-format on

// A scope name's phase (-1: none) and its perf recorder event kind (vr_perfrec.hpp's tagOf; -1: none).
struct PhaseTag
{
    int phase;
    int tag;
};

struct PhaseOpen
{
    int     phase; // -1: not a phase
    za::I64 start;
    int     gpuRec; // -1: none
    int     tag;    // the perf recorder's event kind timed by it (the outermost of its kind), or -1
};
constexpr int phaseGpuSlots = 6;
// A frame's at most: each view a teleporter shows draws the scene's phases again (vr_portals_recursion 2: about 120
// timestamps a frame; 96 left the eyes' and the 3D's ends out, read as 0).
constexpr int phaseGpuQueries = 512;
struct PhaseGpuRec
{
    int phase;
    int begin;
    int end;
};
struct PhaseGpuSlot
{
    unsigned    queries[phaseGpuQueries]{};
    int         used{0};
    PhaseGpuRec recs[phaseGpuQueries / 2]{};
    int         recCount{0};
    bool        pending{false};
    bool        kept{false}; // its frame in the sums (no hitch); else read back for the perf recorder alone
    bool        all{true};   // eyerepeat: every phase timed in its frame; else the eyes' alone (phaseGpuEvery)
    za::U64     serial{0};   // zero until this frame has a sample
};
// eyerepeat: the phases other than the eyes timed on the GPU in 1 frame in this many (about 190 GL calls a frame each:
// a timestamp at each end and both read back; the Quest's driver ~1 us a call), the eyes in every frame (dynamic
// resolution's input); every frame while the perf recorder or vr_bench records, or r_perf_off 268435456 (as before).
constexpr int phaseGpuEvery = 8;


// In front of the map: the last name seen in each of a few slots (by its address), since every
// scope's begin asks, vr_profile off too.
struct PhaseCacheEntry
{
    const char* name;
    PhaseTag    phaseTag;
};

struct Capture
{
    za::Vector<Node> nodes; // [0]: the frame
    za::Vector<int>  cpuTouched;
    za::Vector<int>  gpuTouched;
    za::Vector<Open> stack;
    vr_glct_t        glFrameAt;
    bool             glFrameOn        = false;
    int              intervalGlFrames = 0;
    GpuSlot          slots[gpuSlots];
    int              slotIndex         = 0; // this frame's
    int              gpuDepth          = 0;
    bool             gpuOk             = false; // the GL calls there, and vr_profile_gpu (latched at the frame's start)
    za::I64          frameStart        = 0;
    za::I64          frameEnd          = 0; // VR_ProfileFrameEnd, when called (else the next frame's start)
    bool             frameEnded        = false;
    double           periodSum         = 0.0; // ms from a frame's start to the next's, idle time included
    double           periodMax         = 0.0;
    za::I64          intervalStart     = 0;
    int              intervalFrames    = 0;
    int              intervalGpuFrames = 0;
    int              intervalHitches   = 0;
    int              intervalStalls    = 0;
    int              intervalNumber    = 0;
    za::String       path; // this capture's file (empty: none written yet)
    za::String       mapAtStart;
    za::String       lastContext;
    za::String       mapName = "none";
    bool recording = false; // the call tree's CSV (vr_profile), apart from the systems' (collecting: `vr_profile_on`)
    ankerl::unordered_dense::map<const void*, PhaseTag> phaseOfName; // a name literal's address -> its phase and tag
    za::Vector<PhaseOpen>                               phaseStack;
    int             phaseGpuOpen = 0; // GPU records begun and not ended: each keeps room for its end
    za::I64         phaseFrameNs[PhaseCount]{};
    PhaseSums       phaseSums;
    PhaseGpuSlot    phaseSlots[phaseGpuSlots];
    int             phaseGpuFrames = 0;
    int             phaseSlot      = 0;
    bool            phaseGpuMade   = false;
    PhaseCacheEntry phaseCache[256]{};
    unsigned        gpuFrameCount = 0; // VR_ProfileFrame's frames: the GPU is timed on one in vr_profile_gpu
};
mem::Process<Capture> capture;

[[nodiscard]] PhaseTag phaseOf(const char* name)
{
    PhaseCacheEntry& cached = capture.phaseCache[(reinterpret_cast<za::UIntPtrT>(name) * 0x9E3779B97F4A7C15ull) >> 56];
    if (cached.name == name)
    {
        return cached.phaseTag;
    }
    const auto it = capture.phaseOfName.find(name);
    if (it != capture.phaseOfName.end())
    {
        cached = {name, it->second};
        return it->second;
    }
    PhaseTag pt{-1, profiler.graphics ? profiler.graphics->tagOf(name) : -1};
    for (int i = 0; i < PhaseCount; i++)
    {
        if (ZA_STRCMP(phaseInfo[i].name, name) == 0)
        {
            pt.phase = i;
            break;
        }
    }
    capture.phaseOfName.emplace(name, pt);
    cached = {name, pt};
    return pt;
}

// A GPU scope's time from its two timestamps, 0 for an impossible one. The Quest's tiler (questopt5) gave the eye's
// "scene setup" ~8,900 ms now and then: its begin, taken before the eye's render pass opens, and its end, inside it,
// came from timers that disagree there (or a query never written: 0). No scope of one frame spans a second.
constexpr double     maxGpuScopeMs = 1000.0;
[[nodiscard]] double gpuScopeMs(za::U64 b, za::U64 e)
{
    const double ms = b && e > b ? static_cast<double>(e - b) / 1e6 : 0.0;
    return ms < maxGpuScopeMs ? ms : 0.0;
}

void beginPhase(const char* name, bool gpu)
{
    const PhaseTag pt = phaseOf(name);
    PhaseOpen      o{pt.phase, 0, -1, pt.tag >= 0 && profiler.graphics->scopeBegin(pt.tag) ? pt.tag : -1};
    if (o.tag >= 0 || o.phase >= 0)
    {
        o.start = za::Clock::nowNanoseconds();
    }
    if (o.phase >= 0)
    {
        PhaseGpuSlot& s = capture.phaseSlots[capture.phaseSlot];
        if (gpu && phaseInfo[o.phase].gpu && (s.all || eyesPhase(o.phase)) && capture.phaseGpuMade &&
            s.used + 2 + capture.phaseGpuOpen <= phaseGpuQueries)
        {
            profiler.graphics->stamp(s.queries[s.used]);
            ++capture.phaseGpuOpen;
            o.gpuRec         = s.recCount++;
            s.recs[o.gpuRec] = {o.phase, s.used++, -1};
        }
    }
    capture.phaseStack.pushBack(o);
}

void endPhase()
{
    if (capture.phaseStack.empty())
    {
        return;
    }
    const PhaseOpen o = capture.phaseStack.back();
    capture.phaseStack.popBack();
    if (o.tag >= 0)
    {
        profiler.graphics->scopeEnd(o.tag, za::Clock::nowNanoseconds() - o.start);
    }
    if (o.phase < 0)
    {
        return;
    }
    capture.phaseFrameNs[o.phase] += za::Clock::nowNanoseconds() - o.start;
    PhaseGpuSlot& s = capture.phaseSlots[capture.phaseSlot];
    // A begin keeps room for its own end and every open one's (phaseGpuOpen): scopes nested inside it never take it.
    if (o.gpuRec >= 0)
    {
        --capture.phaseGpuOpen;
    }
    if (o.gpuRec >= 0 && s.used < phaseGpuQueries)
    {
        profiler.graphics->stamp(s.queries[s.used]);
        s.recs[o.gpuRec].end = s.used++;
    }
}

// Reads a slot's timestamps if the GPU is done with them (never waits); false if not yet.
bool resolvePhases(PhaseGpuSlot& s)
{
    if (!s.pending)
    {
        return true;
    }
    if (!profiler.graphics->ready(s.queries[s.used - 1]))
    {
        return false;
    }
    double  frameMs[PhaseCount]{};         // (vr_bench)
    za::U64 first = ~za::U64{0}, last = 0; // (the perf recorder's GPU span)
    za::U64 eyesEnd = 0, submitBegin = 0;  // (submitFromEyes)
    for (int i = 0; i < s.recCount; i++)
    {
        const PhaseGpuRec& r = s.recs[i];
        if (r.end < 0)
        {
            continue;
        }
        za::U64 b = 0, e = 0;
        b               = profiler.graphics->result(s.queries[r.begin]);
        e               = profiler.graphics->result(s.queries[r.end]);
        const double ms = gpuScopeMs(b, e);
        eyesEnd         = (r.phase == EyeL || r.phase == EyeR) && e > eyesEnd ? e : eyesEnd;
        submitBegin     = r.phase == XrSubmit ? b : submitBegin;
        if (ms <= 0.0)
        {
            continue; // (an impossible span: none of the GPU span's ends either)
        }
        frameMs[r.phase] += ms;
        first = b < first ? b : first;
        last  = e > last ? e : last;
    }
    if constexpr (submitFromEyes)
    {
        frameMs[XrSubmit] += eyesEnd ? gpuScopeMs(eyesEnd, submitBegin) : 0.0;
    }
    const double eyes = eyesGpuMs(frameMs);
    profiler.graphics->gpuFrame(s.serial, &frameMs, last > first ? static_cast<double>(last - first) / 1e6 : 0.0, eyes, s.kept);
    s.pending = false;
    if (!s.kept)
    {
        return true; // (a hitch's: the perf recorder's alone)
    }
    for (int i = 0; i < PhaseCount; i++)
    {
        capture.phaseSums.gpuMs[i] += s.all || eyesPhase(i) ? frameMs[i] : 0.0;
    }
    ++capture.phaseSums.gpuFrames;
    capture.phaseSums.gpuFramesAll += s.all ? 1 : 0;
    recordGpuTime(s.serial, static_cast<float>(eyes));
    return true;
}

// The frame's end for the phases (VR_ProfileFrame): its times into the sums, its GPU slot sent off,
// the finished slots read back.
void endPhaseFrame(za::I64 now, za::I64 start, za::I64 end)
{
    capture.phaseGpuOpen = 0;
    capture.phaseStack.clear(); // a dialog's frame inside one (a Host_Error's were ended before its longjmp: onHostError)
    const double  period = start > 0 ? static_cast<double>(now - start) / 1e6 : 0.0;
    const bool    keep   = start > 0 && period <= hitchMs();
    PhaseGpuSlot& s      = capture.phaseSlots[capture.phaseSlot];
    if (keep)
    {
        ++capture.phaseSums.frames;
        capture.phaseSums.periodMs += period;
        capture.phaseSums.periodMaxMs = za::max(capture.phaseSums.periodMaxMs, period);
        const double displayPeriod    = displayPeriodMs();
        if (displayPeriod > 0.0 && period > 1.25 * displayPeriod)
        {
            ++capture.phaseSums.slowFrames;
        }
        capture.phaseSums.hostMs += static_cast<double>(end - start) / 1e6;
        for (int i = 0; i < PhaseCount; i++)
        {
            capture.phaseSums.cpuMs[i] += static_cast<double>(capture.phaseFrameNs[i]) / 1e6;
        }
    }
    else if (start > 0)
    {
        ++capture.phaseSums.hitches;
    }
    s.serial = 0;
    if (start > 0)
    {
        const za::I64 waits = capture.phaseFrameNs[XrWait] + capture.phaseFrameNs[XrAcquire] +
                              capture.phaseFrameNs[XrRelease] + capture.phaseFrameNs[XrSubmit] + capture.phaseFrameNs[Swap];
        s.serial = recordFrame({static_cast<double>(start) / 1e9,
                                static_cast<float>(period),
                                static_cast<float>(za::max<za::I64>(0, end - start - waits)) / 1e6f,
                                -1.f});
        if (profiler.graphics)
        {
            s.pending = (keep || profiler.graphics->recording()) && s.recCount > 0;
            profiler.graphics->cpuFrame(s.serial,
                                        static_cast<double>(start) / 1e9,
                                        period,
                                        static_cast<double>(end - start) / 1e6,
                                        static_cast<double>(za::max<za::I64>(0, end - start - waits)) / 1e6,
                                        capture.phaseFrameNs,
                                        s.pending);
        }
    }
    s.kept = keep;
    za::fill(capture.phaseFrameNs, za::I64{0});

    if (!capture.phaseGpuMade && profiler.graphics && profiler.graphics->timers())
    {
        for (PhaseGpuSlot& slot : capture.phaseSlots)
        {
            profiler.graphics->generate(phaseGpuQueries, slot.queries);
        }
        capture.phaseGpuMade = true;
    }
    capture.phaseSlot = (capture.phaseSlot + 1) % phaseGpuSlots;
    for (int k = 0; k < phaseGpuSlots; k++) // oldest first: the ring's next slot is the oldest
    {
        if (!resolvePhases(capture.phaseSlots[(capture.phaseSlot + k) % phaseGpuSlots]))
        {
            break;
        }
    }
    PhaseGpuSlot& next = capture.phaseSlots[capture.phaseSlot];
    if (next.pending)
    {
        next.pending = false; // not done after this many frames: dropped, not waited for
        capture.phaseSums.gpuDropped += next.kept ? 1 : 0;
        profiler.graphics->gpuFrame(next.serial, nullptr, 0.0, 0.0, false);
    }
    next.used     = 0;
    next.recCount = 0;
    next.all = ++capture.phaseGpuFrames % phaseGpuEvery == 0 || (profiler.graphics && profiler.graphics->sampleAll());
}

[[nodiscard]] int child(int parent, const char* name)
{
    // By the name's address first (the same literal: nearly always), then by its text.
    for (int c : capture.nodes[parent].children)
    {
        if (capture.nodes[c].name == name)
        {
            return c;
        }
    }
    for (int c : capture.nodes[parent].children)
    {
        if (ZA_STRCMP(capture.nodes[c].name, name) == 0)
        {
            return c;
        }
    }
    Node n;
    n.name   = name;
    n.parent = parent;
    n.depth  = capture.nodes[parent].depth + 1;
    systems::classify(name, capture.nodes[parent].system, capture.nodes[parent].view, n.system, n.view);
    capture.nodes.pushBack(n);
    const int index = static_cast<int>(capture.nodes.size()) - 1;
    capture.nodes[parent].children.pushBack(index);
    return index;
}

[[nodiscard]] int query(GpuSlot& s)
{
    if (s.used == static_cast<int>(s.queries.size()))
    {
        const za::SizeT old = s.queries.size();
        s.queries.resize(old + 64);
        profiler.graphics->generate(64, s.queries.data() + old);
    }
    profiler.graphics->stamp(s.queries[s.used]);
    return s.used++;
}

void resetInterval(za::I64 now)
{
    for (Node& n : capture.nodes)
    {
        n.cpuSum = n.cpuMax = n.gpuSum = n.gpuMax = 0.0;
        n.calls                                   = 0;
        n.draws                                   = 0;
        za::fill(n.glTicks, n.glTicks + VR_GLCT_KINDS, za::I64{0});
        za::fill(n.glCalls, n.glCalls + VR_GLCT_KINDS, za::I64{0});
    }
    capture.intervalGlFrames = 0;
    capture.intervalStart    = now;
    capture.intervalFrames = capture.intervalGpuFrames = capture.intervalHitches = capture.intervalStalls = 0;
    capture.periodSum = capture.periodMax = 0.0;
}

// This frame's costliest scopes by their own time (less their child scopes'), with their paths: the hitch log's detail.
[[nodiscard]] za::String frameTopScopes()
{
    struct Self
    {
        za::I64 ns;
        int     node;
    };
    za::Vector<Self> self;
    for (int i : capture.cpuTouched)
    {
        za::I64 ns = capture.nodes[i].frameNs;
        for (int c : capture.nodes[i].children)
        {
            ns -= capture.nodes[c].frameNs; // (0 for those not run this frame)
        }
        self.pushBack({ns, i});
    }
    za::quickSort(self.begin(), self.end(), [](const Self& a, const Self& b) { return a.ns > b.ns; });
    za::String out;
    for (za::SizeT k = 0; k < self.size() && k < 3; k++)
    {
        za::String p = capture.nodes[self[k].node].name;
        for (int n = capture.nodes[self[k].node].parent; n > 0; n = capture.nodes[n].parent)
        {
            p = za::String{capture.nodes[n].name} + "/" + p;
        }
        char buf[32];
        q_snprintf(buf, sizeof(buf), " %.1f", static_cast<double>(self[k].ns) / 1e6);
        out += (k ? ", " : "") + p + buf;
    }
    return out;
}

// Adds this frame's CPU times to the interval (or drops them, for a hitch).
void foldCpu(bool keep)
{
    for (int i : capture.cpuTouched)
    {
        Node& n = capture.nodes[i];
        if (keep)
        {
            const double ms = static_cast<double>(n.frameNs) / 1e6;
            n.cpuSum += ms;
            n.cpuMax = za::max(n.cpuMax, ms);
            n.calls += n.frameCalls;
            n.draws += n.frameDraws;
            for (int k = 0; k < VR_GLCT_KINDS; k++)
            {
                n.glTicks[k] += n.frameGl[k];
                n.glCalls[k] += n.frameGlCalls[k];
            }
        }
        n.frameNs    = 0;
        n.frameCalls = 0;
        n.frameDraws = 0;
        za::fill(n.frameGl, n.frameGl + VR_GLCT_KINDS, za::I64{0});
        za::fill(n.frameGlCalls, n.frameGlCalls + VR_GLCT_KINDS, za::I64{0});
        n.cpuTouched = false;
    }
    capture.cpuTouched.clear();
}

void touchGpu(int node, double ms)
{
    Node& n = capture.nodes[node];
    n.gpuFrameMs += ms;
    if (!n.gpuTouched)
    {
        n.gpuTouched = true;
        capture.gpuTouched.pushBack(node);
    }
}

// Reads a slot's queries (waiting for them if `wait`); false if they are not available yet.
bool resolve(GpuSlot& s, bool wait)
{
    if (!s.pending)
    {
        return true;
    }
    if (!wait)
    {
        if (!profiler.graphics->ready(s.queries[s.used - 1]))
        {
            return false;
        }
    }
    for (const GpuRec& r : s.recs)
    {
        if (r.end < 0)
        {
            continue;
        }
        za::U64 b = 0, e = 0;
        b               = profiler.graphics->result(s.queries[r.begin]);
        e               = profiler.graphics->result(s.queries[r.end]);
        const double ms = gpuScopeMs(b, e);
        touchGpu(r.node, ms);
        systems::gpu(capture.nodes[r.node].system, capture.nodes[r.node].view, ms);
        if (r.parent < 0)
        {
            touchGpu(0, ms);
        }
        else
        {
            systems::gpu(capture.nodes[r.parent].system, capture.nodes[r.parent].view, -ms);
        }
    }
    systems::gpuFrameDone(s.used);
    for (int i : capture.gpuTouched)
    {
        Node& n = capture.nodes[i];
        n.gpuSum += n.gpuFrameMs;
        n.gpuMax     = za::max(n.gpuMax, n.gpuFrameMs);
        n.gpu        = true;
        n.gpuFrameMs = 0.0;
        n.gpuTouched = false;
    }
    capture.gpuTouched.clear();
    ++capture.intervalGpuFrames;
    s.pending = false;
    return true;
}

void dropGpu()
{
    for (GpuSlot& s : capture.slots)
    {
        s.pending = false;
        s.used    = 0;
        s.recs.clear();
    }
}

// ---- Reporting ----

struct Stats
{
    double cpuAvg, cpuMax, gpuAvg, gpuMax, cpuSelf, gpuSelf, calls;
};

[[nodiscard]] Stats stats(int i)
{
    const Node&  n         = capture.nodes[i];
    const double frames    = za::max(capture.intervalFrames, 1);
    const double gpuFrames = za::max(capture.intervalGpuFrames, 1);
    Stats        s{};
    s.cpuAvg           = n.cpuSum / frames;
    s.cpuMax           = n.cpuMax;
    s.gpuAvg           = n.gpuSum / gpuFrames;
    s.gpuMax           = n.gpuMax;
    s.calls            = static_cast<double>(n.calls) / frames;
    double cpuChildren = 0.0, gpuChildren = 0.0;
    for (int c : n.children)
    {
        cpuChildren += capture.nodes[c].cpuSum / frames;
        gpuChildren += capture.nodes[c].gpuSum / gpuFrames;
    }
    s.cpuSelf = za::max(0.0, s.cpuAvg - cpuChildren);
    s.gpuSelf = n.gpu ? za::max(0.0, s.gpuAvg - gpuChildren) : 0.0;
    if (i == 0)
    {
        s.calls = 1.0;
    }
    return s;
}

[[nodiscard]] double sumNamed(const char* name)
{
    double sum = 0.0;
    for (za::SizeT i = 1; i < capture.nodes.size(); i++)
    {
        if (ZA_STRCMP(capture.nodes[i].name, name) == 0)
        {
            sum += capture.nodes[i].cpuSum;
        }
    }
    return sum / za::max(capture.intervalFrames, 1);
}

// GPU time of the scopes so named (summed over the tree), per frame.
[[nodiscard]] double gpuNamed(const char* name)
{
    double sum = 0.0;
    for (za::SizeT i = 1; i < capture.nodes.size(); i++)
    {
        if (ZA_STRCMP(capture.nodes[i].name, name) == 0)
        {
            sum += capture.nodes[i].gpuSum;
        }
    }
    return sum / za::max(capture.intervalGpuFrames, 1);
}

// The eyes' GPU time: the frame's GPU work in VR. The frame's GPU time (its outermost GPU scopes',
// each from its first timestamp to its last) also holds the gaps between the eyes: the runtime's
// calls ("xr acquire", "xr release", "xr submit"), where the GPU idles while the CPU waits in the
// runtime, or runs the runtime's and other processes' work (the compositor, a streaming encoder).
[[nodiscard]] double gpuEyes()
{
    double ms = 0.0;
    for (int i = 0; i < PhaseCount; i++)
    {
        ms += eyesPhase(i) ? gpuNamed(phaseInfo[i].name) : 0.0;
    }
    return ms;
}

// _Host_Frame's CPU time, less the waits in it (the runtime's frame pacing, the window's buffer swap).
[[nodiscard]] double cpuBusy()
{
    return za::max(0.0, stats(0).cpuAvg - sumNamed("xr wait") - sumNamed("swap"));
}

struct Top
{
    const char* name;
    double      ms;
};

// Scopes by self time (the same name summed over the tree: both eyes), costliest first.
[[nodiscard]] za::Vector<Top> top(bool gpu, za::SizeT count)
{
    za::Vector<Top> all;
    for (za::SizeT i = 1; i < capture.nodes.size(); i++)
    {
        const Stats  s  = stats(static_cast<int>(i));
        const double ms = gpu ? s.gpuSelf : s.cpuSelf;
        if (ms <= 0.0)
        {
            continue;
        }
        auto it = za::findIf(all.begin(), all.end(), [&](const Top& t) {
            return ZA_STRCMP(t.name, capture.nodes[i].name) == 0;
        });
        if (it != all.end())
        {
            it->ms += ms;
        }
        else
        {
            all.pushBack({capture.nodes[i].name, ms});
        }
    }
    za::quickSort(all.begin(), all.end(), [](const Top& a, const Top& b) { return a.ms > b.ms; });
    if (all.size() > count)
    {
        all.resize(count);
    }
    return all;
}

[[nodiscard]] za::String path(int i)
{
    za::String p = capture.nodes[i].name;
    for (int n = capture.nodes[i].parent; n >= 0; n = capture.nodes[n].parent)
    {
        p = za::String{capture.nodes[n].name} + "/" + p;
    }
    return p;
}

// Map, resolution and the graphics settings: "# key,value" lines.
[[nodiscard]] za::String context()
{
    za::String c;
    qvr::strings::appendf(c, "# map,%s\n", capture.mapAtStart.cStr());
    if (profiler.graphics)
        profiler.graphics->appendContext(c);
    for (const char* name : settingCvars)
    {
        if (const cvar_t* v = Cvar_FindVar(name))
        {
            qvr::strings::appendf(c, "# cvar,%s,%s\n", name, v->string);
        }
    }
    return c;
}

void writeFile(double seconds)
{
    const bool created = capture.path.empty();
    if (created)
    {
        capture.path = files::profileFile((za::String{"profile_"} + capture.mapAtStart + "_").cStr(), time(nullptr));
    }

    FILE* f = fopen(capture.path.cStr(), "a");
    if (!f)
    {
        Con_Warning("vr_profile: can't write %s\n", capture.path.cStr());
        return;
    }

    const za::String ctx = context();
    if (created)
    {
        const time_t now = time(nullptr);
        char         when[64];
        strftime(when, sizeof(when), "%Y-%m-%d %H:%M:%S", localtime(&now));
        fprintf(f, "# Quake VR profile (vr_profile), %s\n", when);
        fprintf(f,
                "# per interval and scope: calls and milliseconds per frame, averaged over its frames; "
                "max is the worst frame; self excludes the child scopes\n");
        fputs(ctx.cStr(), f);
        fprintf(f,
                "interval,seconds,frames,gpu_frames,hitches,gpu_stalls,depth,scope,path,calls,cpu_avg_ms,"
                "cpu_max_ms,cpu_self_ms,gpu_avg_ms,gpu_max_ms,gpu_self_ms\n");
    }
    else if (ctx != capture.lastContext)
    {
        fprintf(f, "# settings changed before interval %d:\n", capture.intervalNumber);
        fputs(ctx.cStr(), f);
    }
    capture.lastContext = ctx;

    // The frame period (a frame's start to the next's, the frame rate cap's idle time included), then
    // the scopes depth first, in the order they were first seen ("frame": _Host_Frame's time; its GPU
    // time is its outermost GPU scopes').
    fprintf(f,
            "%d,%.2f,%d,%d,%d,%d,0,frame period,frame period,1.00,%.3f,%.3f,,,,\n",
            capture.intervalNumber,
            seconds,
            capture.intervalFrames,
            capture.intervalGpuFrames,
            capture.intervalHitches,
            capture.intervalStalls,
            capture.periodSum / za::max(capture.intervalFrames, 1),
            capture.periodMax);
    za::Vector<int> todo{0};
    while (!todo.empty())
    {
        const int i = todo.back();
        todo.popBack();
        const Node& n = capture.nodes[i];
        for (za::SizeT k = n.children.size(); k-- > 0;) // (the last first)
        {
            todo.pushBack(n.children[k]);
        }
        if (i != 0 && n.calls == 0 && n.gpuSum == 0.0)
        {
            continue;
        }
        const Stats s = stats(i);
        fprintf(f,
                "%d,%.2f,%d,%d,%d,%d,%d,%s,%s,%.2f,%.3f,%.3f,%.3f,",
                capture.intervalNumber,
                seconds,
                capture.intervalFrames,
                capture.intervalGpuFrames,
                capture.intervalHitches,
                capture.intervalStalls,
                n.depth,
                n.name,
                path(i).cStr(),
                s.calls,
                s.cpuAvg,
                s.cpuMax,
                s.cpuSelf);
        if (n.gpu)
        {
            fprintf(f, "%.3f,%.3f,%.3f\n", s.gpuAvg, s.gpuMax, s.gpuSelf);
        }
        else
        {
            fprintf(f, ",,\n");
        }
    }
    fclose(f);
}

[[nodiscard]] za::String topLine(bool gpu, za::SizeT count)
{
    za::String line;
    for (const Top& t : top(gpu, count))
    {
        qvr::strings::appendf(line, "%s%s %.2f", line.empty() ? "" : ", ", t.name, t.ms);
    }
    return line;
}

void printTree()
{
    Con_Printf("%-30s %6s %6s %6s %6s %6s\n", "scope (ms/frame)", "cpu", "max", "gpu", "max", "draws");
    const double    frames = za::max(capture.intervalFrames, 1);
    za::Vector<int> todo{0};
    while (!todo.empty())
    {
        const int i = todo.back();
        todo.popBack();
        const Node& n = capture.nodes[i];
        for (za::SizeT k = n.children.size(); k-- > 0;) // (the last first)
        {
            todo.pushBack(n.children[k]);
        }
        const Stats s = stats(i);
        if (i != 0 && s.cpuAvg < 0.02 && s.gpuAvg < 0.02)
        {
            continue;
        }
        char name[64];
        q_snprintf(name, sizeof(name), "%*s%s", 2 * n.depth, "", n.name);
        if (n.gpu)
        {
            Con_Printf("%-30s %6.2f %6.2f %6.2f %6.2f %6.0f\n",
                       name,
                       s.cpuAvg,
                       s.cpuMax,
                       s.gpuAvg,
                       s.gpuMax,
                       static_cast<double>(n.draws) / frames);
        }
        else
        {
            Con_Printf("%-30s %6.2f %6.2f\n", name, s.cpuAvg, s.cpuMax);
        }
    }
}

// qeyeprof (vr_profile_glcalls): each scope's time inside GL calls by kind, ms a frame (the timer's own cost per call
// taken off), beside its CPU time; then the frame's calls by kind. Only the frames timed so (intervalGlFrames).
void printGl()
{
    if (capture.intervalGlFrames == 0)
    {
        return;
    }
    // The timer pair's own ticks (an empty wrapped section), measured now: a wrapped call's ticks hold it once.
    constexpr int pairs = 2000;
    za::I64       empty = 0;
    for (int i = 0; i < pairs; i++)
    {
        const long long t0 = VR_GLCTNow();
        empty += VR_GLCTNow() - t0;
    }
    const double hz     = VR_GLCTHz();
    const double pairT  = static_cast<double>(empty) / pairs;
    const double frames = static_cast<double>(capture.intervalGlFrames);
    const char* kinds[] = {"draw", "texbind", "texup", "bufbind", "bufup", "program", "uniform", "vertex", "state", "fb", "sync"};
    static_assert(sizeof(kinds) / sizeof(kinds[0]) == VR_GLCT_KINDS, "a name per kind");
    auto ms = [&](za::I64 ticks, za::I64 calls)
    { return za::max(0.0, (static_cast<double>(ticks) - pairT * static_cast<double>(calls)) * 1000.0 / hz / frames); };
    Con_Printf("vr_profile_glcalls: %d frames, timer %.0f Hz, pair %.1f ticks (%.0f ns) taken off each call\n",
               capture.intervalGlFrames,
               hz,
               pairT,
               pairT * 1e9 / hz);
    za::String head;
    for (const char* k : kinds)
    {
        qvr::strings::appendf(head, " %7s", k);
    }
    Con_Printf("GLT %-40s %6s %6s %6s%s\n", "scope (ms/frame)", "cpu", "gl", "own", head.cStr());
    za::Vector<int> todo{0};
    while (!todo.empty())
    {
        const int i = todo.back();
        todo.popBack();
        const Node& n = capture.nodes[i];
        for (za::SizeT k = n.children.size(); k-- > 0;)
        {
            todo.pushBack(n.children[k]);
        }
        const double cpu = n.cpuSum / za::max(capture.intervalFrames, 1);
        double       gl  = 0.0;
        za::String   row;
        for (int k = 0; k < VR_GLCT_KINDS; k++)
        {
            const double m = ms(n.glTicks[k], n.glCalls[k]);
            gl += m;
            qvr::strings::appendf(row, " %7.3f", m);
        }
        if (i != 0 && cpu < 0.02 && gl < 0.005)
        {
            continue;
        }
        Con_Printf("GLT %-40s %6.2f %6.3f %6.2f%s\n", path(i).cStr(), cpu, gl, za::max(0.0, cpu - gl), row.cStr());
    }
    za::String calls;
    for (int k = 0; k < VR_GLCT_KINDS; k++)
    {
        qvr::strings::appendf(calls, " %7.0f", static_cast<double>(capture.nodes[0].glCalls[k]) / frames);
    }
    Con_Printf("GLT %-40s %6s %6s %6s%s\n", "calls a frame", "", "", "", calls.cStr());
}

void report(za::I64 now, bool full)
{
    if (capture.intervalFrames == 0)
    {
        if (full)
        {
            Con_Printf("vr_profile: no frames collected%s\n", vr_profile_on ? " yet" : " (set vr_profile 1)");
        }
        return;
    }
    ++capture.intervalNumber;
    const double seconds = static_cast<double>(now - capture.intervalStart) / 1e9;
    writeFile(seconds);

    const Stats  frame  = stats(0);
    const double period = capture.periodSum / capture.intervalFrames;
    Con_Printf(
        "vr_profile: %s, %d frames in %.1f s, %.2f ms apart (%.0f fps): host frame %.2f ms, CPU busy %.2f, GPU %.2f "
        "(max %.2f; eyes %.2f, runtime's calls %.2f)\n",
        capture.mapAtStart.cStr(),
        capture.intervalFrames,
        seconds,
        period,
        period > 0.0 ? 1000.0 / period : 0.0,
        frame.cpuAvg,
        cpuBusy(),
        frame.gpuAvg,
        frame.gpuMax,
        gpuEyes(),
        gpuNamed("xr acquire") + gpuNamed("xr submit"));
    if (full)
    {
        printTree();
        printGl();
        if (capture.intervalHitches || capture.intervalStalls)
        {
            Con_Printf("%d hitches (frames over %.0f ms, left out), %d GPU read stalls\n",
                       capture.intervalHitches,
                       hitchMs(),
                       capture.intervalStalls);
        }
    }
    Con_Printf("  top GPU: %s\n  top CPU: %s\n  -> %s\n",
               topLine(true, 6).cStr(),
               topLine(false, 6).cStr(),
               capture.path.cStr());
    resetInterval(now);
}

void startCapture(za::I64 now)
{
    capture.path.clear();
    capture.lastContext.clear();
    capture.intervalNumber = 0;
    capture.mapAtStart     = capture.mapName;
    resetInterval(now);
    dropGpu();
}

void dump_f()
{
    report(za::Clock::nowNanoseconds(), true);
}

} // namespace

const char* phaseName(Phase phase)
{
    return phaseInfo[phase].name;
}

bool phaseGpu(Phase phase)
{
    return phaseInfo[phase].gpu;
}

PhaseSums takePhases()
{
    PhaseSums s       = capture.phaseSums;
    s.displayPeriodMs = displayPeriodMs();
    capture.phaseSums = PhaseSums{};
    return s;
}

void begin(const char* name, bool gpu)
{
    VR_TracyBegin(name, gpu);
    if (!VR_OnMainThread())
    {
        // A scope on the thread pool (the sound mix: S_MixKick): Tracy's alone (each thread has its own); the tree, the
        // phases and their GPU queries are the main thread's.
        return;
    }
    glMarkerPush(name, gpu); // (each scope a level, so that end pops the group its begin pushed)
    beginPhase(name, gpu);
    if (!vr_profile_on)
    {
        return;
    }
    const int parent = capture.stack.empty() ? 0 : capture.stack.back().node;
    Open      o{child(parent, name), za::Clock::nowNanoseconds(), -1, vr_profcounts.drawcalls, vr_glct_on != 0, {}};
    if (o.gl)
    {
        o.glAt = vr_glct;
    }
    if (gpu && capture.gpuOk)
    {
        GpuSlot& s         = capture.slots[capture.slotIndex];
        int      gpuParent = -1;
        for (za::SizeT k = capture.stack.size(); k-- > 0;) // (the innermost first)
        {
            const auto it = &capture.stack[k];
            if (it->gpuRec >= 0)
            {
                gpuParent = it->node;
                break;
            }
        }
        o.gpuRec = static_cast<int>(s.recs.size());
        s.recs.pushBack({o.node, query(s), -1, gpuParent});
        ++capture.gpuDepth;
    }
    capture.stack.pushBack(o);
}

namespace
{

void endScope()
{
    if (!vr_profile_on || capture.stack.empty())
    {
        return;
    }
    const Open o = capture.stack.back();
    capture.stack.popBack();
    Node&         n  = capture.nodes[o.node];
    const za::I64 ns = za::Clock::nowNanoseconds() - o.start;
    n.frameNs += ns;
    ++n.frameCalls;
    n.frameDraws += vr_profcounts.drawcalls - o.draws0;
    if (o.gl)
    {
        glFold(n.frameGl, n.frameGlCalls, o.glAt);
    }
    // Its own time to its system; its parent's (whose time holds it) less.
    const Node& p = capture.nodes[n.parent];
    if (n.system != p.system || n.view != p.view)
    {
        systems::cpu(n.system, n.view, ns);
        systems::cpu(p.system, p.view, -ns);
    }
    if (!n.cpuTouched)
    {
        n.cpuTouched = true;
        capture.cpuTouched.pushBack(o.node);
    }
    if (o.gpuRec >= 0)
    {
        GpuSlot& s           = capture.slots[capture.slotIndex];
        s.recs[o.gpuRec].end = query(s);
        --capture.gpuDepth;
    }
}

} // namespace

void end()
{
    VR_TracyEnd();
    if (!VR_OnMainThread())
    {
        return; // (as begin)
    }
    glMarkerPop();
    endPhase();
    endScope();
}

int openScopes()
{
    return profiler.markers.depth; // (each main-thread begin pushes a level, whatever vr_profile is)
}

int onHostError()
{
    const int open = profiler.markers.depth;
    while (profiler.markers.depth > 0) // (as end, each: Tracy's own capture.stack is VR_TracyAbort's, after the longjmp)
    {
        glMarkerPop();
        endPhase();
        endScope();
    }
    vr_profile_inqc = 0; // (PR_ExecuteProgram's "quakec" scope among them)
    return open;
}

void initCapture(Sample sample)
{
    profiler.sample = sample;
    VR_TracyInit();

    capture.nodes.clear();
    Node root;
    root.name   = "frame";
    root.system = systems::rootSystem();
    root.view   = systems::rootView();
    capture.nodes.pushBack(root);
    Cmd_AddCommand("vr_profile_dump", dump_f);
    Cmd_AddCommand("vr_gl_markers_report", glMarkersReport_f);
    systems::init();
}

} // namespace qvr::profile

using namespace qvr;

namespace qvr::profile
{
void attachView(const View& view)
{
    profiler.graphics = &view;
}
const char* currentMarker()
{
    const int d = za::min(profiler.markers.depth, 64);
    return d > 0 ? profiler.markers.names[d - 1] : nullptr;
}
const char* currentScope()
{
    return capture.stack.empty() ? nullptr : capture.nodes[capture.stack.back().node].name;
}
} // namespace qvr::profile
extern "C" void VR_ProfileFrame()
{
    profile::systems::Counts frameCounts{};
    if (vr_profile_on && profiler.sample)
        profiler.sample(frameCounts);
    VR_TracyFrame();
    glMarkerFrame();
    using namespace qvr::profile;
    const char* map = profiler.graphics ? profiler.graphics->beginFrame()
                      : VR_HostsWorld() ? VR_HostMapName()
                                        : nullptr;
    if (capture.nodes.empty())
    {
        return; // (B13: a dedicated server's frames too -- the CPU of many players; no GL there: capture.gpuOk stays false)
    }
    const za::I64 now = za::Clock::nowNanoseconds();
    endPhaseFrame(now, capture.frameStart, capture.frameEnded ? capture.frameEnd : now);
    const vr_profcounts_t counts = vr_profcounts; // the frame's (counted whatever vr_profile is)
    vr_profcounts                = vr_profcounts_t{};
    vr_profile_inqc = 0; // (a Host_Error's jump out of a timed PR_ExecuteProgram: onHostError cleared it already)

    if (map && map[0])
        capture.mapName = map;

    if (vr_profile_on)
    {
        while (!capture.stack.empty()) // left open (a Host_Error's were ended before its longjmp: onHostError)
        {
            endScope();
        }
        Node&         root   = capture.nodes[0];
        const za::I64 hostNs = (capture.frameEnded ? capture.frameEnd : now) - capture.frameStart;
        root.frameNs         = hostNs;
        root.frameCalls      = 1;
        if (capture.glFrameOn)
        {
            glFold(root.frameGl, root.frameGlCalls, capture.glFrameAt);
        }
        root.cpuTouched = true;
        capture.cpuTouched.pushBack(0);
        const double period  = static_cast<double>(now - capture.frameStart) / 1e6;
        const bool   hitch   = period > hitchMs();
        const double budget  = budgetMs();
        const double hitchAt = systems::hitchMs(budget);
        const za::String hitchScopes = (hitchAt > 0.0 && static_cast<double>(hostNs) / 1e6 > hitchAt) || systems::frameLogOn()
                                           ? frameTopScopes()
                                           : "";
        foldCpu(!hitch);
        GpuSlot& s = capture.slots[capture.slotIndex];
        if (hitch)
        {
            ++capture.intervalHitches;
            s.recs.clear();
        }
        else
        {
            ++capture.intervalFrames;
            capture.intervalGlFrames += capture.glFrameOn ? 1 : 0;
            capture.periodSum += period;
            capture.periodMax = za::max(capture.periodMax, period);
        }
        s.pending         = !s.recs.empty();
        capture.slotIndex = (capture.slotIndex + 1) % gpuSlots;

        // Read back what the GPU finished (oldest first; the ring's next slot is the oldest).
        for (int k = 0; k < gpuSlots; k++)
        {
            if (!resolve(capture.slots[(capture.slotIndex + k) % gpuSlots], false))
            {
                break;
            }
        }
        GpuSlot& next = capture.slots[capture.slotIndex];
        if (next.pending)
        {
            resolve(next, true);
            ++capture.intervalStalls;
        }
        next.used = 0;
        next.recs.clear();
        capture.gpuDepth = 0;

        frameCounts.traces     = counts.traces;
        frameCounts.hullChecks = counts.hullchecks;
        frameCounts.drawCalls  = counts.drawcalls;
        frameCounts.aliasDrawn = counts.aliasdrawn;
        frameCounts.budget     = budget;
        systems::frameEnd(now, now - capture.frameStart, hostNs, frameCounts, hitchMs(), capture.mapName.cStr(), hitchScopes);
    }

    // Collecting: for the call tree's CSV (vr_profile), the panel or the systems' CSV. The call tree's capture starts
    // with vr_profile, and anew at each map (a file each).
    const bool record = vr_profile.value != 0.f;
    const bool want = record || vr_profile_overlay.value != 0.f || vr_profile_csv.value != 0.f || systems::frameLogOn();
    const bool longEnough = now - capture.intervalStart > 500'000'000; // not just what followed a vr_profile_dump
    if (capture.recording && (!record || !want || capture.mapName != capture.mapAtStart))
    {
        if (capture.mapAtStart != "none" && longEnough)
        {
            report(now, false); // the last map's, or the capture's end
        }
        capture.recording = false;
    }
    else if (capture.recording && vr_profile_interval.value > 0.f &&
             static_cast<double>(now - capture.intervalStart) / 1e9 >= vr_profile_interval.value)
    {
        report(now, false);
    }
    if (want != (vr_profile_on != 0))
    {
        if (want)
        {
            systems::start(now);
        }
        else
        {
            systems::stop();
        }
        resetInterval(now);
        dropGpu();
    }
    if (record && want && !capture.recording)
    {
        startCapture(now);
        capture.recording = true;
    }
    vr_profile_on     = want ? 1 : 0;
    vr_profile_fine   = want && vr_profile_detail.value >= 2.f ? 1 : 0;
    vr_profile_render = !want ? 0 : vr_profile_detail.value >= 4.f ? 2 : vr_profile_detail.value >= 3.f ? 1 : 0;
    vr_glct_on        = want && vr_profile_glcalls.value != 0.f ? 1 : 0; // qeyeprof
    capture.glFrameOn = vr_glct_on != 0;
    capture.glFrameAt = vr_glct;
    // The GPU's times on one frame in vr_profile_gpu: each timer query stalls the GPU's pipeline a little (about 0.12
    // ms of the mock's eyes a frame for all the scopes' queries), so by default one frame in 4 is timed, and averaged.
    const int gpuEvery = static_cast<int>(vr_profile_gpu.value);
    capture.gpuOk      = profiler.graphics && profiler.graphics->timers() && gpuEvery >= 1 &&
                         capture.gpuFrameCount++ % static_cast<unsigned>(gpuEvery) == 0;
    if (vr_profile_on)
    {
        systems::profilerTime(
            za::Clock::nowNanoseconds() - now); // this frame's share of the profiler's own work (its files, its panel)
    }
    capture.frameStart = now;
    capture.frameEnded = false;
}

extern "C" void VR_ProfileFrameEnd()
{
    if (!profile::capture.frameEnded)
    {
        profile::capture.frameEnd   = za::Clock::nowNanoseconds();
        profile::capture.frameEnded = true;
    }
}

extern "C" void VR_ProfileBegin(const char* name)
{
    profile::begin(name, false);
}

extern "C" void VR_ProfileBeginGPU(const char* name)
{
    profile::begin(name, true);
}

extern "C" void VR_ProfileEnd()
{
    profile::end();
}
