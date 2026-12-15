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
#include "vr_profile.hpp"
#include "vr_tracy.h"
#include "vr_profile_systems.hpp"
#include "vr_bench.hpp"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "vr_svstatus.hpp"
#include "console.h"
#include "vid.h"
#include "client.h"
#include "glquake.h"
#include "vr_backend.hpp"
#include "vr_profile.h"
#include "vr_files.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "vr_main.hpp"
#include "vr_dynres.hpp"
#include "vr_perfrec.hpp"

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
#include "vr_api_runtime.h"
#include "q_gltypes.h"

#include <stdarg.h>
#include <stdio.h>
#include <time.h>

extern "C"
{
    int             vr_profile_on     = 0;
    int             vr_profile_fine   = 0;
    int             vr_profile_render = 0; // seat-shared: the profiler's frame flag (vr_profile_detail 3)
    int             vr_profile_inqc   = 0;
    vr_profcounts_t vr_profcounts;
    int             vr_gl_markers_on = 0;
    extern qboolean glmarkers; // gl_vidsdl.c: -glmarkers, -gldebug
    int       vr_glct_on = 0;  // seat-shared: the GL context's timing flag (qeyeprof, vr_profile_glcalls; vr_profile.h)
    long long vr_glct_t0 = 0;  // seat-shared: the GL context's (one GL call at a time)
    vr_glct_t vr_glct;         // seat-shared: the GL context's totals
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
GlMarkerStack glMarkerStack;
int glMarkerTool = -1; // a graphics debugger or a debugger in the process (vr_gl_markers 2), checked once with the GL

void glMarkerPush(const char* name, bool gpu)
{
    const int d = glMarkerStack.depth++;
    if (d >= 64)
    {
        return;
    }
    glMarkerStack.names[d] = name;
    const za::U64 bit      = za::U64{1} << d;
    if (gpu && vr_gl_markers_on)
    {
        GL_PushDebugGroupFunc(GL_DEBUG_SOURCE_APPLICATION, 0, -1, name);
        glMarkerStack.pushed |= bit;
        ++glMarkerStack.frameGroups;
        glMarkerStack.frameDeepest = za::max(glMarkerStack.frameDeepest, d + 1);
    }
    else
    {
        glMarkerStack.pushed &= ~bit;
    }
}

void glMarkerPop()
{
    if (glMarkerStack.depth <= 0)
    {
        return;
    }
    const int d = --glMarkerStack.depth;
    if (d < 64 && ((glMarkerStack.pushed >> d) & 1u))
    {
        glMarkerStack.pushed &= ~(za::U64{1} << d);
        GL_PopDebugGroupFunc();
    }
}

void glMarkerFrame()
{
    glMarkerStack.lastLeftOpen = glMarkerStack.depth;
    while (glMarkerStack.depth > 0)
    {
        glMarkerPop();
    }
    glMarkerStack.lastGroups   = glMarkerStack.frameGroups;
    glMarkerStack.lastDeepest  = glMarkerStack.frameDeepest;
    glMarkerStack.frameGroups  = 0;
    glMarkerStack.frameDeepest = 0;
    const int mode             = static_cast<int>(qvr::vr_gl_markers.value);
    if (mode == 2 && glMarkerTool < 0 && GL_PushDebugGroupFunc)
    {
        glMarkerTool = Sys_IsDebuggerPresent() || Sys_GraphicsDebuggerPresent() ? 1 : 0;
    }
    vr_gl_markers_on = GL_PushDebugGroupFunc && GL_PopDebugGroupFunc && cls.state != ca_dedicated &&
                       (mode == 1 || (mode == 2 && glMarkerTool == 1) || glmarkers);
}

void glMarkersReport_f()
{
    GLint glDepth = -1;
    if (GL_PushDebugGroupFunc)
    {
        glGetIntegerv(GL_DEBUG_GROUP_STACK_DEPTH, &glDepth);
    }
    Con_Printf(
        "vr_gl_markers %d (%s): the last frame's GL debug groups %d, nested %d deep; scopes left open at its "
        "start %d; the GL's group stack now %d (1: none open)\n",
        static_cast<int>(qvr::vr_gl_markers.value),
        vr_gl_markers_on ? "on" : "off",
        glMarkerStack.lastGroups,
        glMarkerStack.lastDeepest,
        glMarkerStack.lastLeftOpen,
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

bool active = false;

namespace
{

// Frames longer than this (a map loading, a hitch) are counted apart, not in the averages (250 ms; vr_profile_slow_ms
// raises it for a device whose every frame is slower, the Quest's first boots).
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

za::Vector<Node> nodes; // [0]: the frame
za::Vector<int>  cpuTouched;
za::Vector<int>  gpuTouched;

struct Open
{
    int       node;
    za::I64   start;
    int       gpuRec; // -1: CPU only
    int       draws0; // vr_profcounts.drawcalls at its start
    bool      gl;     // qeyeprof: vr_glct at its start in glAt (vr_glct_on)
    vr_glct_t glAt;
};
za::Vector<Open> stack;

// qeyeprof (vr_profile_glcalls): vr_glct at this frame's start (the root's), the interval's frames timed so, and the
// cost of the timer's pair (measured at each report: an empty wrapped call's ticks).
vr_glct_t glFrameAt;                // seat-shared: the profiler's frame (one for all seats)
bool      glFrameOn        = false; // seat-shared: as glFrameAt
int       intervalGlFrames = 0;     // seat-shared: as glFrameAt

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
    za::Vector<GLuint> queries;
    int                used{0};
    za::Vector<GpuRec> recs;
    bool               pending{false};
};
GpuSlot slots[gpuSlots];
int     slotIndex = 0; // this frame's
int     gpuDepth  = 0;
bool    gpuOk     = false; // the GL calls there, and vr_profile_gpu (latched at the frame's start)

za::I64 frameStart        = 0;
za::I64 frameEnd          = 0; // VR_ProfileFrameEnd, when called (else the next frame's start)
bool    frameEnded        = false;
double  periodSum         = 0.0; // ms from a frame's start to the next's, idle time included
double  periodMax         = 0.0;
za::I64 intervalStart     = 0;
int     intervalFrames    = 0;
int     intervalGpuFrames = 0;
int     intervalHitches   = 0;
int     intervalStalls    = 0;
int     intervalNumber    = 0;

za::String capturePath; // this capture's file (empty: none written yet)
za::String captureMap;
za::String lastContext;
za::String mapName = "none";

bool recording = false; // the call tree's CSV (vr_profile), apart from the systems' (collecting: `active`)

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
    {"mirror", true}, {"spectator", true}, {"window view", true}, {"3D", true}};
// clang-format on

// A scope name's phase (-1: none) and its perf recorder event kind (vr_perfrec.hpp's tagOf; -1: none).
struct PhaseTag
{
    int phase;
    int tag;
};
ankerl::unordered_dense::map<const void*, PhaseTag> phaseOfName; // a name literal's address -> its phase and tag

struct PhaseOpen
{
    int     phase; // -1: not a phase
    za::I64 start;
    int     gpuRec; // -1: none
    int     tag;    // the perf recorder's event kind timed by it (the outermost of its kind), or -1
};
za::Vector<PhaseOpen> phaseStack;
int                   phaseGpuOpen = 0; // GPU records begun and not ended: each keeps room for its end
za::I64               phaseFrameNs[PhaseCount]{};
PhaseSums             phaseSums;
double                displayPeriod = 0.0; // ms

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
    GLuint      queries[phaseGpuQueries]{};
    int         used{0};
    PhaseGpuRec recs[phaseGpuQueries / 2]{};
    int         recCount{0};
    bool        pending{false};
    bool        kept{false}; // its frame in the sums (no hitch); else read back for the perf recorder alone
    bool        all{true};   // eyerepeat: every phase timed in its frame; else the eyes' alone (phaseGpuEvery)
    int         sample{-1};  // its frame's place in the history (frameSample), if kept there,
    za::U64     serial{0};   // and that frame's serial (the place may have been reused since)
};
PhaseGpuSlot phaseSlots[phaseGpuSlots];
// eyerepeat: the phases other than the eyes timed on the GPU in 1 frame in this many (about 190 GL calls a frame each:
// a timestamp at each end and both read back; the Quest's driver ~1 us a call), the eyes in every frame (dynamic
// resolution's input); every frame while the perf recorder or vr_bench records, or r_perf_off 268435456 (as before).
constexpr int phaseGpuEvery  = 8;
int           phaseGpuFrames = 0; // seat-shared: the GL context's frames begun (the sampling's count)

// The frames' history (frameSample): a ring, with each place's frame serial.
FrameSample history[frameHistorySize];
za::U64     historySerial[frameHistorySize]{};
za::U64     frameSerial  = 0; // the frames recorded so far
int         phaseSlot    = 0;
bool        phaseGpuMade = false;

// In front of the map: the last name seen in each of a few slots (by its address), since every
// scope's begin asks, vr_profile off too.
struct PhaseCacheEntry
{
    const char* name;
    PhaseTag    phaseTag;
};
PhaseCacheEntry phaseCache[256]{};

[[nodiscard]] PhaseTag phaseOf(const char* name)
{
    PhaseCacheEntry& cached = phaseCache[(reinterpret_cast<za::UIntPtrT>(name) * 0x9E3779B97F4A7C15ull) >> 56];
    if (cached.name == name)
    {
        return cached.phaseTag;
    }
    const auto it = phaseOfName.find(name);
    if (it != phaseOfName.end())
    {
        cached = {name, it->second};
        return it->second;
    }
    PhaseTag pt{-1, perfrec::tagOf(name)};
    for (int i = 0; i < PhaseCount; i++)
    {
        if (ZA_STRCMP(phaseInfo[i].name, name) == 0)
        {
            pt.phase = i;
            break;
        }
    }
    phaseOfName.emplace(name, pt);
    cached = {name, pt};
    return pt;
}

// A GPU scope's time from its two timestamps, 0 for an impossible one. The Quest's tiler (questopt5) gave the eye's
// "scene setup" ~8,900 ms now and then: its begin, taken before the eye's render pass opens, and its end, inside it,
// came from timers that disagree there (or a query never written: 0). No scope of one frame spans a second.
constexpr double     maxGpuScopeMs = 1000.0;
[[nodiscard]] double gpuScopeMs(GLuint64 b, GLuint64 e)
{
    const double ms = b && e > b ? static_cast<double>(e - b) / 1e6 : 0.0;
    return ms < maxGpuScopeMs ? ms : 0.0;
}

void beginPhase(const char* name, bool gpu)
{
    const PhaseTag pt = phaseOf(name);
    PhaseOpen      o{pt.phase, 0, -1, pt.tag >= 0 && perfrec::scopeBegin(pt.tag) ? pt.tag : -1};
    if (o.tag >= 0 || o.phase >= 0)
    {
        o.start = za::Clock::nowNanoseconds();
    }
    if (o.phase >= 0)
    {
        PhaseGpuSlot& s = phaseSlots[phaseSlot];
        if (gpu && phaseInfo[o.phase].gpu && (s.all || o.phase == EyeL || o.phase == EyeR) && phaseGpuMade &&
            s.used + 2 + phaseGpuOpen <= phaseGpuQueries)
        {
            GL_QueryCounterFunc(s.queries[s.used], GL_TIMESTAMP);
            ++phaseGpuOpen;
            o.gpuRec         = s.recCount++;
            s.recs[o.gpuRec] = {o.phase, s.used++, -1};
        }
    }
    phaseStack.pushBack(o);
}

void endPhase()
{
    if (phaseStack.empty())
    {
        return;
    }
    const PhaseOpen o = phaseStack.back();
    phaseStack.popBack();
    if (o.tag >= 0)
    {
        perfrec::scopeEnd(o.tag, za::Clock::nowNanoseconds() - o.start);
    }
    if (o.phase < 0)
    {
        return;
    }
    phaseFrameNs[o.phase] += za::Clock::nowNanoseconds() - o.start;
    PhaseGpuSlot& s = phaseSlots[phaseSlot];
    // A begin keeps room for its own end and every open one's (phaseGpuOpen): scopes nested inside it never take it.
    if (o.gpuRec >= 0)
    {
        --phaseGpuOpen;
    }
    if (o.gpuRec >= 0 && s.used < phaseGpuQueries)
    {
        GL_QueryCounterFunc(s.queries[s.used], GL_TIMESTAMP);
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
    GLint available = 0;
    GL_GetQueryObjectivFunc(s.queries[s.used - 1], GL_QUERY_RESULT_AVAILABLE, &available);
    if (!available)
    {
        return false;
    }
    double   eyes = 0.0;
    double   frameMs[PhaseCount]{};          // (vr_bench)
    GLuint64 first = ~GLuint64{0}, last = 0; // (the perf recorder's GPU span)
    for (int i = 0; i < s.recCount; i++)
    {
        const PhaseGpuRec& r = s.recs[i];
        if (r.end < 0)
        {
            continue;
        }
        GLuint64 b = 0, e = 0;
        GL_GetQueryObjectui64vFunc(s.queries[r.begin], GL_QUERY_RESULT, &b);
        GL_GetQueryObjectui64vFunc(s.queries[r.end], GL_QUERY_RESULT, &e);
        const double ms = gpuScopeMs(b, e);
        if (ms <= 0.0)
        {
            continue; // (an impossible span: none of the GPU span's ends either)
        }
        frameMs[r.phase] += ms;
        eyes += r.phase == EyeL || r.phase == EyeR ? ms : 0.0;
        first = b < first ? b : first;
        last  = e > last ? e : last;
    }
    if (perfrec::on)
    {
        perfrec::gpu(s.serial, frameMs, last > first ? static_cast<double>(last - first) / 1e6 : 0.0);
    }
    s.pending = false;
    if (!s.kept)
    {
        return true; // (a hitch's: the perf recorder's alone)
    }
    for (int i = 0; i < PhaseCount; i++)
    {
        phaseSums.gpuMs[i] += s.all || i == EyeL || i == EyeR ? frameMs[i] : 0.0;
    }
    ++phaseSums.gpuFrames;
    phaseSums.gpuFramesAll += s.all ? 1 : 0;
    if (bench::recording)
    {
        bench::gpuFrame(frameMs);
    }
    if (s.sample >= 0 && historySerial[s.sample] == s.serial)
    {
        history[s.sample].gpuMs = static_cast<float>(eyes);
    }
    dynres::gpuFrame(s.serial, eyes); // dynamic resolution's input (vr_dynres.cpp)
    s.pending = false;
    return true;
}

// The frame's end for the phases (VR_ProfileFrame): its times into the sums, its GPU slot sent off,
// the finished slots read back.
void endPhaseFrame(za::I64 now, za::I64 start, za::I64 end)
{
    phaseGpuOpen = 0;
    phaseStack.clear(); // a dialog's frame inside one (a Host_Error's were ended before its longjmp: onHostError)
    const double  period = start > 0 ? static_cast<double>(now - start) / 1e6 : 0.0;
    const bool    keep   = start > 0 && period <= hitchMs();
    PhaseGpuSlot& s      = phaseSlots[phaseSlot];
    if (keep)
    {
        ++phaseSums.frames;
        phaseSums.periodMs += period;
        phaseSums.periodMaxMs = za::max(phaseSums.periodMaxMs, period);
        if (displayPeriod > 0.0 && period > 1.25 * displayPeriod)
        {
            ++phaseSums.slowFrames;
        }
        phaseSums.hostMs += static_cast<double>(end - start) / 1e6;
        for (int i = 0; i < PhaseCount; i++)
        {
            phaseSums.cpuMs[i] += static_cast<double>(phaseFrameNs[i]) / 1e6;
        }
    }
    else if (start > 0)
    {
        ++phaseSums.hitches;
    }
    s.sample = -1;
    if (start > 0)
    {
        const za::I64 waits = phaseFrameNs[XrWait] + phaseFrameNs[XrAcquire] + phaseFrameNs[XrRelease] +
                              phaseFrameNs[XrSubmit] + phaseFrameNs[Swap];
        const int     at    = static_cast<int>(frameSerial % frameHistorySize);
        history[at]         = {static_cast<double>(start) / 1e9,
                               static_cast<float>(period),
                               static_cast<float>(za::max<za::I64>(0, end - start - waits)) / 1e6f,
                               -1.f};
        historySerial[at]   = ++frameSerial;
        s.sample            = at;
        s.serial            = frameSerial;
        if (bench::recording)
        {
            bench::frame(period,
                         static_cast<double>(end - start) / 1e6,
                         static_cast<double>(za::max<za::I64>(0, end - start - waits)) / 1e6,
                         phaseFrameNs);
        }
    }
    const bool record = start > 0 && (perfrec::on || vr_perf_record.value != 0.f);
    s.pending         = (keep || (record && perfrec::on)) && s.recCount > 0;
    s.kept            = keep;
    if (record) // (also begins or ends its file)
    {
        const za::I64 waits = phaseFrameNs[XrWait] + phaseFrameNs[XrAcquire] + phaseFrameNs[XrRelease] +
                              phaseFrameNs[XrSubmit] + phaseFrameNs[Swap];
        perfrec::frame(frameSerial,
                       static_cast<double>(start) / 1e9,
                       period,
                       static_cast<double>(end - start) / 1e6,
                       static_cast<double>(za::max<za::I64>(0, end - start - waits)) / 1e6,
                       phaseFrameNs,
                       vr_profcounts.drawcalls,
                       s.pending);
    }
    za::fill(phaseFrameNs, za::I64{0});

    if (!phaseGpuMade && GL_QueryCounterFunc && GL_GetQueryObjectui64vFunc && GL_GetQueryObjectivFunc && GL_GenQueriesFunc)
    {
        for (PhaseGpuSlot& slot : phaseSlots)
        {
            GL_GenQueriesFunc(phaseGpuQueries, slot.queries);
        }
        phaseGpuMade = true;
    }
    phaseSlot = (phaseSlot + 1) % phaseGpuSlots;
    for (int k = 0; k < phaseGpuSlots; k++) // oldest first: the ring's next slot is the oldest
    {
        if (!resolvePhases(phaseSlots[(phaseSlot + k) % phaseGpuSlots]))
        {
            break;
        }
    }
    PhaseGpuSlot& next = phaseSlots[phaseSlot];
    if (next.pending)
    {
        next.pending = false; // not done after this many frames: dropped, not waited for
        phaseSums.gpuDropped += next.kept ? 1 : 0;
        perfrec::gpu(next.serial, nullptr, 0.0);
    }
    next.used     = 0;
    next.recCount = 0;
    next.all      = ++phaseGpuFrames % phaseGpuEvery == 0 || perfrec::on || vr_perf_record.value != 0.f ||
                    bench::recording || (static_cast<int>(r_perf_off.value) & 268435456);
}

[[nodiscard]] int child(int parent, const char* name)
{
    // By the name's address first (the same literal: nearly always), then by its text.
    for (int c : nodes[parent].children)
    {
        if (nodes[c].name == name)
        {
            return c;
        }
    }
    for (int c : nodes[parent].children)
    {
        if (ZA_STRCMP(nodes[c].name, name) == 0)
        {
            return c;
        }
    }
    Node n;
    n.name   = name;
    n.parent = parent;
    n.depth  = nodes[parent].depth + 1;
    systems::classify(name, nodes[parent].system, nodes[parent].view, n.system, n.view);
    nodes.pushBack(n);
    const int index = static_cast<int>(nodes.size()) - 1;
    nodes[parent].children.pushBack(index);
    return index;
}

[[nodiscard]] int query(GpuSlot& s)
{
    if (s.used == static_cast<int>(s.queries.size()))
    {
        const za::SizeT old = s.queries.size();
        s.queries.resize(old + 64);
        GL_GenQueriesFunc(64, s.queries.data() + old);
    }
    GL_QueryCounterFunc(s.queries[s.used], GL_TIMESTAMP);
    return s.used++;
}

void resetInterval(za::I64 now)
{
    for (Node& n : nodes)
    {
        n.cpuSum = n.cpuMax = n.gpuSum = n.gpuMax = 0.0;
        n.calls                                   = 0;
        n.draws                                   = 0;
        za::fill(n.glTicks, n.glTicks + VR_GLCT_KINDS, za::I64{0});
        za::fill(n.glCalls, n.glCalls + VR_GLCT_KINDS, za::I64{0});
    }
    intervalGlFrames = 0;
    intervalStart    = now;
    intervalFrames = intervalGpuFrames = intervalHitches = intervalStalls = 0;
    periodSum = periodMax = 0.0;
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
    for (int i : cpuTouched)
    {
        za::I64 ns = nodes[i].frameNs;
        for (int c : nodes[i].children)
        {
            ns -= nodes[c].frameNs; // (0 for those not run this frame)
        }
        self.pushBack({ns, i});
    }
    za::quickSort(self.begin(), self.end(), [](const Self& a, const Self& b) { return a.ns > b.ns; });
    za::String out;
    for (za::SizeT k = 0; k < self.size() && k < 3; k++)
    {
        za::String p = nodes[self[k].node].name;
        for (int n = nodes[self[k].node].parent; n > 0; n = nodes[n].parent)
        {
            p = za::String{nodes[n].name} + "/" + p;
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
    for (int i : cpuTouched)
    {
        Node& n = nodes[i];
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
    cpuTouched.clear();
}

void touchGpu(int node, double ms)
{
    Node& n = nodes[node];
    n.gpuFrameMs += ms;
    if (!n.gpuTouched)
    {
        n.gpuTouched = true;
        gpuTouched.pushBack(node);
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
        GLint available = 0;
        GL_GetQueryObjectivFunc(s.queries[s.used - 1], GL_QUERY_RESULT_AVAILABLE, &available);
        if (!available)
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
        GLuint64 b = 0, e = 0;
        GL_GetQueryObjectui64vFunc(s.queries[r.begin], GL_QUERY_RESULT, &b);
        GL_GetQueryObjectui64vFunc(s.queries[r.end], GL_QUERY_RESULT, &e);
        const double ms = gpuScopeMs(b, e);
        touchGpu(r.node, ms);
        systems::gpu(nodes[r.node].system, nodes[r.node].view, ms);
        if (r.parent < 0)
        {
            touchGpu(0, ms);
        }
        else
        {
            systems::gpu(nodes[r.parent].system, nodes[r.parent].view, -ms);
        }
    }
    systems::gpuFrameDone(s.used);
    for (int i : gpuTouched)
    {
        Node& n = nodes[i];
        n.gpuSum += n.gpuFrameMs;
        n.gpuMax     = za::max(n.gpuMax, n.gpuFrameMs);
        n.gpu        = true;
        n.gpuFrameMs = 0.0;
        n.gpuTouched = false;
    }
    gpuTouched.clear();
    ++intervalGpuFrames;
    s.pending = false;
    return true;
}

void dropGpu()
{
    for (GpuSlot& s : slots)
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
    const Node&  n         = nodes[i];
    const double frames    = za::max(intervalFrames, 1);
    const double gpuFrames = za::max(intervalGpuFrames, 1);
    Stats        s{};
    s.cpuAvg           = n.cpuSum / frames;
    s.cpuMax           = n.cpuMax;
    s.gpuAvg           = n.gpuSum / gpuFrames;
    s.gpuMax           = n.gpuMax;
    s.calls            = static_cast<double>(n.calls) / frames;
    double cpuChildren = 0.0, gpuChildren = 0.0;
    for (int c : n.children)
    {
        cpuChildren += nodes[c].cpuSum / frames;
        gpuChildren += nodes[c].gpuSum / gpuFrames;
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
    for (za::SizeT i = 1; i < nodes.size(); i++)
    {
        if (ZA_STRCMP(nodes[i].name, name) == 0)
        {
            sum += nodes[i].cpuSum;
        }
    }
    return sum / za::max(intervalFrames, 1);
}

// GPU time of the scopes so named (summed over the tree), per frame.
[[nodiscard]] double gpuNamed(const char* name)
{
    double sum = 0.0;
    for (za::SizeT i = 1; i < nodes.size(); i++)
    {
        if (ZA_STRCMP(nodes[i].name, name) == 0)
        {
            sum += nodes[i].gpuSum;
        }
    }
    return sum / za::max(intervalGpuFrames, 1);
}

// The eyes' GPU time: the frame's GPU work in VR. The frame's GPU time (its outermost GPU scopes',
// each from its first timestamp to its last) also holds the gaps between the eyes: the runtime's
// calls ("xr acquire", "xr release", "xr submit"), where the GPU idles while the CPU waits in the
// runtime, or runs the runtime's and other processes' work (the compositor, a streaming encoder).
[[nodiscard]] double gpuEyes()
{
    return gpuNamed("eye L") + gpuNamed("eye R");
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
    for (za::SizeT i = 1; i < nodes.size(); i++)
    {
        const Stats  s  = stats(static_cast<int>(i));
        const double ms = gpu ? s.gpuSelf : s.cpuSelf;
        if (ms <= 0.0)
        {
            continue;
        }
        auto it = za::findIf(all.begin(), all.end(), [&](const Top& t) { return ZA_STRCMP(t.name, nodes[i].name) == 0; });
        if (it != all.end())
        {
            it->ms += ms;
        }
        else
        {
            all.pushBack({nodes[i].name, ms});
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
    za::String p = nodes[i].name;
    for (int n = nodes[i].parent; n >= 0; n = nodes[n].parent)
    {
        p = za::String{nodes[n].name} + "/" + p;
    }
    return p;
}

// Map, resolution and the graphics settings: "# key,value" lines.
[[nodiscard]] za::String context()
{
    za::String c;
    qvr::strings::appendf(c, "# map,%s\n", captureMap.cStr());
    int w = 0, h = 0;
    if (Backend* be = backend())
    {
        be->eyeResolution(w, h);
        qvr::strings::appendf(c, "# vr_backend,%s\n", be->name());
        qvr::strings::appendf(c, "# xr_runtime,%s\n", be->runtimeName());
    }
    else
    {
        qvr::strings::appendf(c, "# vr_backend,off\n");
    }
    qvr::strings::appendf(c, "# eye_resolution,%dx%d\n", w, h);
    qvr::strings::appendf(c, "# window,%dx%d\n", vid.width, vid.height);
    qvr::strings::appendf(c, "# gl_renderer,%s\n", gl_renderer ? gl_renderer : "?");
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
    const bool created = capturePath.empty();
    if (created)
    {
        capturePath = files::profileFile((za::String{"profile_"} + captureMap + "_").cStr(), time(nullptr));
    }

    FILE* f = fopen(capturePath.cStr(), "a");
    if (!f)
    {
        Con_Warning("vr_profile: can't write %s\n", capturePath.cStr());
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
    else if (ctx != lastContext)
    {
        fprintf(f, "# settings changed before interval %d:\n", intervalNumber);
        fputs(ctx.cStr(), f);
    }
    lastContext = ctx;

    // The frame period (a frame's start to the next's, the frame rate cap's idle time included), then
    // the scopes depth first, in the order they were first seen ("frame": _Host_Frame's time; its GPU
    // time is its outermost GPU scopes').
    fprintf(f,
            "%d,%.2f,%d,%d,%d,%d,0,frame period,frame period,1.00,%.3f,%.3f,,,,\n",
            intervalNumber,
            seconds,
            intervalFrames,
            intervalGpuFrames,
            intervalHitches,
            intervalStalls,
            periodSum / za::max(intervalFrames, 1),
            periodMax);
    za::Vector<int> todo{0};
    while (!todo.empty())
    {
        const int i = todo.back();
        todo.popBack();
        const Node& n = nodes[i];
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
                intervalNumber,
                seconds,
                intervalFrames,
                intervalGpuFrames,
                intervalHitches,
                intervalStalls,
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
    const double    frames = za::max(intervalFrames, 1);
    za::Vector<int> todo{0};
    while (!todo.empty())
    {
        const int i = todo.back();
        todo.popBack();
        const Node& n = nodes[i];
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
    if (intervalGlFrames == 0)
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
    const double frames = static_cast<double>(intervalGlFrames);
    const char* kinds[] = {"draw", "texbind", "texup", "bufbind", "bufup", "program", "uniform", "vertex", "state", "fb", "sync"};
    static_assert(sizeof(kinds) / sizeof(kinds[0]) == VR_GLCT_KINDS, "a name per kind");
    auto ms = [&](za::I64 ticks, za::I64 calls)
    { return za::max(0.0, (static_cast<double>(ticks) - pairT * static_cast<double>(calls)) * 1000.0 / hz / frames); };
    Con_Printf("vr_profile_glcalls: %d frames, timer %.0f Hz, pair %.1f ticks (%.0f ns) taken off each call\n",
               intervalGlFrames,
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
        const Node& n = nodes[i];
        for (za::SizeT k = n.children.size(); k-- > 0;)
        {
            todo.pushBack(n.children[k]);
        }
        const double cpu = n.cpuSum / za::max(intervalFrames, 1);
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
        qvr::strings::appendf(calls, " %7.0f", static_cast<double>(nodes[0].glCalls[k]) / frames);
    }
    Con_Printf("GLT %-40s %6s %6s %6s%s\n", "calls a frame", "", "", "", calls.cStr());
}

void report(za::I64 now, bool full)
{
    if (intervalFrames == 0)
    {
        if (full)
        {
            Con_Printf("vr_profile: no frames collected%s\n", active ? " yet" : " (set vr_profile 1)");
        }
        return;
    }
    ++intervalNumber;
    const double seconds = static_cast<double>(now - intervalStart) / 1e9;
    writeFile(seconds);

    const Stats  frame  = stats(0);
    const double period = periodSum / intervalFrames;
    Con_Printf(
        "vr_profile: %s, %d frames in %.1f s, %.2f ms apart (%.0f fps): host frame %.2f ms, CPU busy %.2f, GPU %.2f "
        "(max %.2f; eyes %.2f, runtime's calls %.2f)\n",
        captureMap.cStr(),
        intervalFrames,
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
        if (intervalHitches || intervalStalls)
        {
            Con_Printf("%d hitches (frames over %.0f ms, left out), %d GPU read stalls\n",
                       intervalHitches,
                       hitchMs(),
                       intervalStalls);
        }
    }
    Con_Printf("  top GPU: %s\n  top CPU: %s\n  -> %s\n",
               topLine(true, 6).cStr(),
               topLine(false, 6).cStr(),
               capturePath.cStr());
    resetInterval(now);
}

void startCapture(za::I64 now)
{
    capturePath.clear();
    lastContext.clear();
    intervalNumber = 0;
    captureMap     = mapName;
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
    PhaseSums s       = phaseSums;
    s.displayPeriodMs = displayPeriod;
    phaseSums         = PhaseSums{};
    return s;
}

void noteDisplayPeriod(double ms)
{
    displayPeriod = ms;
}

double displayPeriodMs()
{
    return displayPeriod;
}

unsigned long long nextFrameSerial()
{
    return static_cast<unsigned long long>(frameSerial) + 1;
}

bool frameSample(int back, FrameSample& out)
{
    if (back < 0 || back >= frameHistorySize || static_cast<za::U64>(back) >= frameSerial)
    {
        return false;
    }
    out = history[(frameSerial - 1 - static_cast<za::U64>(back)) % frameHistorySize];
    return true;
}

double nowSeconds()
{
    return static_cast<double>(za::Clock::nowNanoseconds()) / 1e9;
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
    if (!active)
    {
        return;
    }
    const int parent = stack.empty() ? 0 : stack.back().node;
    Open      o{child(parent, name), za::Clock::nowNanoseconds(), -1, vr_profcounts.drawcalls, vr_glct_on != 0, {}};
    if (o.gl)
    {
        o.glAt = vr_glct;
    }
    if (gpu && gpuOk)
    {
        GpuSlot& s         = slots[slotIndex];
        int      gpuParent = -1;
        for (za::SizeT k = stack.size(); k-- > 0;) // (the innermost first)
        {
            const auto it = &stack[k];
            if (it->gpuRec >= 0)
            {
                gpuParent = it->node;
                break;
            }
        }
        o.gpuRec = static_cast<int>(s.recs.size());
        s.recs.pushBack({o.node, query(s), -1, gpuParent});
        ++gpuDepth;
    }
    stack.pushBack(o);
}

namespace
{

void endScope()
{
    if (!active || stack.empty())
    {
        return;
    }
    const Open o = stack.back();
    stack.popBack();
    Node&         n  = nodes[o.node];
    const za::I64 ns = za::Clock::nowNanoseconds() - o.start;
    n.frameNs += ns;
    ++n.frameCalls;
    n.frameDraws += vr_profcounts.drawcalls - o.draws0;
    if (o.gl)
    {
        glFold(n.frameGl, n.frameGlCalls, o.glAt);
    }
    // Its own time to its system; its parent's (whose time holds it) less.
    const Node& p = nodes[n.parent];
    if (n.system != p.system || n.view != p.view)
    {
        systems::cpu(n.system, n.view, ns);
        systems::cpu(p.system, p.view, -ns);
    }
    if (!n.cpuTouched)
    {
        n.cpuTouched = true;
        cpuTouched.pushBack(o.node);
    }
    if (o.gpuRec >= 0)
    {
        GpuSlot& s           = slots[slotIndex];
        s.recs[o.gpuRec].end = query(s);
        --gpuDepth;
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
    return glMarkerStack.depth; // (each main-thread begin pushes a level, whatever vr_profile is)
}

int onHostError()
{
    const int open = glMarkerStack.depth;
    while (glMarkerStack.depth > 0) // (as end, each: Tracy's own stack is VR_TracyAbort's, after the longjmp)
    {
        glMarkerPop();
        endPhase();
        endScope();
    }
    vr_profile_inqc = 0; // (PR_ExecuteProgram's "quakec" scope among them)
    return open;
}

void init()
{
    VR_TracyInit();
    perfrec::init();
    nodes.clear();
    Node root;
    root.name   = "frame";
    root.system = systems::rootSystem();
    root.view   = systems::rootView();
    nodes.pushBack(root);
    Cmd_AddCommand("vr_profile_dump", dump_f);
    Cmd_AddCommand("vr_gl_markers_report", glMarkersReport_f);
    systems::init();
}

void overlay()
{
    systems::overlay();
}

} // namespace qvr::profile

using namespace qvr;

namespace
{
unsigned gpuFrameCount = 0; // VR_ProfileFrame's frames: the GPU is timed on one in vr_profile_gpu

// vr_gl_passes (Debug > Profiling): one frame's draw framebuffer binds in order, each with the draws made into it and
// the profiler's innermost scope at the bind (vr_profile on), and each alias batch drawn (R_FlushAliasInstances): its
// model, instances, draws, depth or shading pass, first entity's number (-1: not a network entity), skin and
// triangles (from agent/quest: a tiler's render passes, the monsters' draws per model).
struct PassBind
{
    unsigned    fbo;
    int         draws0;
    const char* scope;
    const char* breaker; // not a bind: a call a tiler may end its render pass at (VR_GLPassBreak), in `scope`
};
struct AliasBatch
{
    const char* model;
    int         instances;
    int         draws;
    int         depth;
    int         ent;
    int         skin;
    int         form; // the program (the Quest's lite forms)
    int         needs;
    int         tris;
    int         lrz; // VR_LRZ_* (qlrz2)
    int         brk; // why it was drawn (r_alias.c ALIASBREAK_*: the next model differed in; 0 the list ended)
};
struct DrawNote // drawcalls: a draw (VR_GLDrawNote): the innermost scope or GL group there, the program bound
{
    const char* scope;
    unsigned    program;
    int         count; // 1, a multi-draw's commands (each a driver draw under OpenGL ES: vr_glsafe.cpp)
    const char* file;  // its site
    int         line;
};
struct GlPasses
{
    za::Vector<PassBind>   binds;
    za::Vector<AliasBatch> batches;
    za::Vector<DrawNote>   draws;
} glPasses;

// drawcalls: the frame's draws by scope, program and site (the most first): draws, the runs they came in (a run: draws
// in a row with that scope, program and site; more runs than one: something else drawn between), the program's name
// (to its macros' '|') and the site (file:line)
void printDraws()
{
    struct Row
    {
        const char* scope;
        unsigned    program;
        const char* file;
        int         line;
        int         draws;
        int         runs;
    };
    za::Vector<Row> rows;
    int             switches = 0;
    int             total    = 0;
    for (za::SizeT i = 0; i < glPasses.draws.size(); i++)
    {
        const DrawNote& d = glPasses.draws[i];
        const DrawNote* p = i > 0 ? &glPasses.draws[i - 1] : nullptr;
        const bool run = !p || p->scope != d.scope || p->program != d.program || p->file != d.file || p->line != d.line;
        switches += p && p->program != d.program;
        total += d.count;
        Row* r = za::findIf(rows.begin(), rows.end(), [&](const Row& x) {
            return x.scope == d.scope && x.program == d.program && x.file == d.file && x.line == d.line;
        });
        if (r == rows.end())
        {
            rows.pushBack({d.scope, d.program, d.file, d.line, 0, 0});
            r = &rows.back();
        }
        r->draws += d.count;
        r->runs += run;
    }
    za::insertionSort(rows.begin(), rows.end(), [](const Row& a, const Row& b) { return a.draws > b.draws; });
    Con_Printf(
        "vr_gl_passes: %d draws (%d calls) in %d scope/program/site rows, %d program switches between draws (draws, "
        "runs in a row, scope, program, site)\n",
        total,
        static_cast<int>(glPasses.draws.size()),
        static_cast<int>(rows.size()),
        switches);
    for (const Row& r : rows)
    {
        const char* name = GL_ProgramName(r.program);
        int         n    = 0;
        while (name[n] && name[n] != '|')
        {
            n++;
        }
        const char* file = r.file;
        for (const char* c = r.file; *c; c++)
        {
            if (*c == '/' || *c == '\\')
            {
                file = c + 1;
            }
        }
        Con_Printf("  draws %4d runs %4d  %-28s %-24.*s %s:%d\n", r.draws, r.runs, r.scope ? r.scope : "-", n, name, file, r.line);
    }
}

void printPasses()
{
    Con_Printf(
        "vr_gl_passes: %d alias batches (model, instances, draws, pass, first entity, skin, program, needs, "
        "triangles each; lrz: B blended depth writes, C depth clamp, P depth pre-pass, D a program that may discard, "
        "T no culling; break: what the next model differed in, end: the list ended)\n",
        static_cast<int>(glPasses.batches.size()));
    static constexpr const char* breaks[] =
        {"end", "full", "model", "skin", "colors", "mirror", "posed", "prepass", "form", "near", "portal"}; // (r_alias.c ALIASBREAK_*)
    static constexpr const char* forms[]    = {"depth", "full", "opaque", "plain", "gore", "skin", "body", "lean"};
    static constexpr const char* variants[] = {"", "_nofb", "_flat", "_nofb_flat"}; // (r_alias.c: ALIASVAR_* << 3)
    for (const AliasBatch& a : glPasses.batches)
    {
        char                  lrz[8]    = {};
        int                   n         = 0;
        static constexpr char letters[] = "BCPDT";
        for (int b = 0; b < 5; b++)
        {
            if (a.lrz & (1 << b))
            {
                lrz[n++] = letters[b];
            }
        }
        Con_Printf("  alias %-28s %3d inst %2d draws %s ent %d skin %d %s%s needs %d tris %d lrz %s break %s\n",
                   a.model,
                   a.instances,
                   a.draws,
                   a.depth ? "depth" : "shade",
                   a.ent,
                   a.skin,
                   forms[a.form & 7],
                   variants[(a.form >> 3) & 3],
                   a.needs,
                   a.tris,
                   n ? lrz : "-",
                   breaks[za::min(za::max(a.brk, 0), 10)]);
    }
    Con_Printf(
        "vr_gl_passes: %d draw framebuffer binds and render pass breakers in the frame (fbo, draws after it, the "
        "scope there; a breaker: what, in the bound fbo, and the GL group or scope it is in)\n",
        static_cast<int>(glPasses.binds.size()));
    unsigned bound = 0;
    for (za::SizeT i = 0; i < glPasses.binds.size(); i++)
    {
        const PassBind& b   = glPasses.binds[i];
        const int       end = i + 1 < glPasses.binds.size() ? glPasses.binds[i + 1].draws0 : vr_profcounts.drawcalls;
        if (b.breaker)
        {
            Con_Printf("  %3d  break %-20s in fbo %3u %5d draws  %s\n",
                       static_cast<int>(i),
                       b.breaker,
                       bound,
                       end - b.draws0,
                       b.scope ? b.scope : "-");
            continue;
        }
        bound = b.fbo;
        Con_Printf("  %3d fbo %3u %5d draws  %s\n", static_cast<int>(i), b.fbo, end - b.draws0, b.scope ? b.scope : "-");
    }
}
} // namespace

extern "C" int vr_glpass_trace = 0;

extern "C" void VR_GLPassBind(unsigned fbo)
{
    using namespace qvr::profile;
    glPasses.binds.pushBack(
        {fbo, vr_profcounts.drawcalls, stack.empty() ? nullptr : nodes[stack.back().node].name, nullptr});
}

extern "C" void VR_GLDrawNote(int multi, const char* file, int line)
{
    const int d = za::min(glMarkerStack.depth, 64);
    glPasses.draws.pushBack(
        {d > 0 ? glMarkerStack.names[d - 1] : nullptr, GL_CurrentProgram(), za::max(multi, 1), file, line});
}

extern "C" void VR_GLPassBreak(const char* what)
{
    const int d = za::min(glMarkerStack.depth, 64);
    glPasses.binds.pushBack({0u, vr_profcounts.drawcalls, d > 0 ? glMarkerStack.names[d - 1] : nullptr, what});
}

extern "C" void VR_GLAliasBatch(
    const char* model,
    int         instances,
    int         draws0,
    int         depth,
    int         ent,
    int         skin,
    int         form,
    int         needs,
    int         tris,
    int         lrz,
    int         brk)
{
    glPasses.batches.pushBack(
        {model, instances, vr_profcounts.drawcalls - draws0, depth, ent, skin, form, needs, tris, lrz, brk});
}

extern "C" void VR_ProfileFrame()
{
    VR_TracyFrame();
    glMarkerFrame();
    using namespace qvr::profile;
    if (vr_glpass_trace)
    {
        printPasses(); // (before the frame's draw count is reset)
        printDraws();
        vr_glpass_trace = 0;
    }
    else if (vr_gl_passes.value != 0.f)
    {
        Cvar_SetValueQuick(&vr_gl_passes, 0.f);
        glPasses.binds.clear();
        glPasses.batches.clear();
        glPasses.draws.clear();
        vr_glpass_trace = 1;
    }
    if (nodes.empty())
    {
        return; // (B13: a dedicated server's frames too -- the CPU of many players; no GL there: gpuOk stays false)
    }
    const za::I64 now = za::Clock::nowNanoseconds();
    endPhaseFrame(now, frameStart, frameEnded ? frameEnd : now);
    const vr_profcounts_t counts = vr_profcounts; // the frame's (counted whatever vr_profile is)
    vr_profcounts                = vr_profcounts_t{};
    vr_profile_inqc = 0; // (a Host_Error's jump out of a timed PR_ExecuteProgram: onHostError cleared it already)

    const auto hostStatus = qvr::svstatus::local();
    if (cl.mapname[0])
    {
        mapName = cl.mapname;
    }
    else if (cls.state == ca_dedicated && hostStatus.active)
    {
        mapName = hostStatus.mapName; // (B13: a dedicated server's)
    }

    if (active)
    {
        while (!stack.empty()) // left open (a Host_Error's were ended before its longjmp: onHostError)
        {
            endScope();
        }
        Node&         root   = nodes[0];
        const za::I64 hostNs = (frameEnded ? frameEnd : now) - frameStart;
        root.frameNs         = hostNs;
        root.frameCalls      = 1;
        if (glFrameOn)
        {
            glFold(root.frameGl, root.frameGlCalls, glFrameAt);
        }
        root.cpuTouched = true;
        cpuTouched.pushBack(0);
        const double period  = static_cast<double>(now - frameStart) / 1e6;
        const bool   hitch   = period > hitchMs();
        const double hitchAt = systems::hitchMs();
        const za::String hitchScopes = (hitchAt > 0.0 && static_cast<double>(hostNs) / 1e6 > hitchAt) || systems::frameLogOn()
                                           ? frameTopScopes()
                                           : "";
        foldCpu(!hitch);
        GpuSlot& s = slots[slotIndex];
        if (hitch)
        {
            ++intervalHitches;
            s.recs.clear();
        }
        else
        {
            ++intervalFrames;
            intervalGlFrames += glFrameOn ? 1 : 0;
            periodSum += period;
            periodMax = za::max(periodMax, period);
        }
        s.pending = !s.recs.empty();
        slotIndex = (slotIndex + 1) % gpuSlots;

        // Read back what the GPU finished (oldest first; the ring's next slot is the oldest).
        for (int k = 0; k < gpuSlots; k++)
        {
            if (!resolve(slots[(slotIndex + k) % gpuSlots], false))
            {
                break;
            }
        }
        GpuSlot& next = slots[slotIndex];
        if (next.pending)
        {
            resolve(next, true);
            ++intervalStalls;
        }
        next.used = 0;
        next.recs.clear();
        gpuDepth = 0;

        systems::frameEnd(now,
                          now - frameStart,
                          hostNs,
                          systems::Counts{counts.traces, counts.hullchecks, counts.drawcalls, counts.aliasdrawn},
                          hitchMs(),
                          mapName.cStr(),
                          hitchScopes);
    }

    // Collecting: for the call tree's CSV (vr_profile), the panel or the systems' CSV. The call tree's capture starts
    // with vr_profile, and anew at each map (a file each).
    const bool record = vr_profile.value != 0.f;
    const bool want = record || vr_profile_overlay.value != 0.f || vr_profile_csv.value != 0.f || systems::frameLogOn();
    const bool longEnough = now - intervalStart > 500'000'000; // not just what followed a vr_profile_dump
    if (recording && (!record || !want || mapName != captureMap))
    {
        if (captureMap != "none" && longEnough)
        {
            report(now, false); // the last map's, or the capture's end
        }
        recording = false;
    }
    else if (recording && vr_profile_interval.value > 0.f &&
             static_cast<double>(now - intervalStart) / 1e9 >= vr_profile_interval.value)
    {
        report(now, false);
    }
    if (want != active)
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
    if (record && want && !recording)
    {
        startCapture(now);
        recording = true;
    }
    active            = want;
    vr_profile_on     = want ? 1 : 0;
    vr_profile_fine   = want && vr_profile_detail.value >= 2.f ? 1 : 0;
    vr_profile_render = !want ? 0 : vr_profile_detail.value >= 4.f ? 2 : vr_profile_detail.value >= 3.f ? 1 : 0;
    vr_glct_on        = want && vr_profile_glcalls.value != 0.f ? 1 : 0; // qeyeprof
    glFrameOn         = vr_glct_on != 0;
    glFrameAt         = vr_glct;
    // The GPU's times on one frame in vr_profile_gpu: each timer query stalls the GPU's pipeline a little (about 0.12
    // ms of the mock's eyes a frame for all the scopes' queries), so by default one frame in 4 is timed, and averaged.
    const int gpuEvery = static_cast<int>(vr_profile_gpu.value);
    gpuOk = GL_QueryCounterFunc && GL_GetQueryObjectui64vFunc && GL_GetQueryObjectivFunc && GL_GenQueriesFunc &&
            gpuEvery >= 1 && gpuFrameCount++ % static_cast<unsigned>(gpuEvery) == 0;
    if (active)
    {
        systems::profilerTime(
            za::Clock::nowNanoseconds() - now); // this frame's share of the profiler's own work (its files, its panel)
    }
    frameStart = now;
    frameEnded = false;
}

extern "C" void VR_ProfileFrameEnd()
{
    if (!profile::frameEnded)
    {
        profile::frameEnd   = za::Clock::nowNanoseconds();
        profile::frameEnded = true;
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
