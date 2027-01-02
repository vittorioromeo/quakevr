// vr_profile.cpp -- see vr_profile.hpp.
//
// Each scope is a node of a call tree, keyed by its parent and its name (the eyes' scopes are
// apart, under "eye L" and "eye R"). A frame adds up each node's CPU time and calls; at the frame's
// end they are folded into the interval's sums and maxima.
//
// The GPU: every pass is a node too, under the scope that began it, with its two timestamps, which the core takes at a
// pass's begin and end and nowhere else (a tiler's others mean nothing). They cost the profiler no query and are there
// for every frame. A scope's GPU time is the passes' begun inside it. A scope inside a pass (the world's draws, the
// models') is timed by two timestamps of its own, on a desktop GPU alone and on the sampled frames alone; on a tiler
// such a scope has no GPU time and the pass has all of it. Work outside passes (dispatches, copies, mips) has a name
// and two timestamps where its caller gave them (VR_ProfileWorkBegin; not on a tiler either); the rest lies between:
// GpuTimes. A frame's records wait in a ring until the core says that this frame is done; never waited for.

#include "q_types.h"
#include "cvar_type.h"
#include "vr_strings.hpp"
#include "vr_profile_view.hpp"
#include "vr_platform.h"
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
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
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
}

namespace
{
struct ProfilerHost
{
    qvr::profile::Sample      sample{};
    const qvr::profile::View* graphics{};
    double                    cyclesPerNs{0.0}; // vr_profile_thread: the processor time counter's rate
};
qvr::mem::Process<ProfilerHost> profiler;
} // namespace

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
// The core's frames whose records are kept: more than are in flight (three).
constexpr int gpuSlots = 8;
// Scopes inside passes timed at once: fewer than the core lets be open (vk_query.c).
constexpr int mostTimed = 8;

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
};


// A scope begun and not ended. (VR_GPUMarkerBegin's: a name alone.)
struct Open
{
    const char* name;
    int         node{-1};  // in the call tree (vr_profile on), or -1
    int         phase{-1}; // or -1: none
    int         tag{-1};   // the perf recorder's event kind timed by it (the outermost of its kind), or -1
    za::I64     start{0};
    int         draws0{0};    // vr_profcounts.drawcalls at its start
    qvk_cmd*    cmd{nullptr}; // where its label and its timestamps are, until the pass ends
    bool        label{false};
    int         timed{-1}; // index in its frame's scopes, or -1
    int         slot{0};   // that frame's
};

// A pass begun and not ended: at most one a stream.
struct OpenPass
{
    qvk_cmd*  cmd;
    int       node;
    za::SizeT depth; // the scopes open at its begin
    za::I64   start;
    int       draws0;
    int       eyes;
};

struct PassRec
{
    int        name; // Capture::passNames
    qvk_stream stream;
    za::U64    phases; // bits: those open at its begin
    int        eyes;
    int        node;
    double     ms;     // under 0: not known (yet)
    qvk_query  work{}; // no pass: work outside of them, timed by this
};

struct ScopeRec
{
    qvk_query query;
    int       phase;  // to which its time goes, or -1: the pass has it already, or an outer scope
    int       node;   // or -1
    int       parent; // the pass's or the timed scope's node that it is in: its time is off that one's own
    int       eyes;
};

// What was recorded in one frame of the core's.
struct GpuFrame
{
    za::U64              number{0};
    za::U64              serial{0}; // the host frame's, or zero until there is one
    za::Vector<PassRec>  passes;
    za::Vector<ScopeRec> scopes;
    bool                 pending{false};
    bool kept{false}; // its host frame in the sums (no hitch); else read back for the perf recorder alone
    bool all{false};  // the phases' scopes inside passes timed too
    bool tree{false}; // and those of the call tree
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
    {"drips", false}, {"bloodstreams", false}, {"reflex sleep", false}};
// clang-format on

// A scope name's phase (-1: none) and its perf recorder event kind (vr_perfrec.hpp's tagOf; -1: none).
struct PhaseTag
{
    int phase;
    int tag;
};

static_assert(PhaseCount <= 64, "a bit a phase (PassRec::phases)");

// The phases' scopes inside passes timed in 1 frame in this many; every frame while the perf recorder or vr_bench
// records. The passes', and so the eyes' (dynamic resolution's input), are there in every one.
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
    za::Vector<Node>                           nodes; // [0]: the frame
    za::Vector<int>                            cpuTouched;
    za::Vector<int>                            gpuTouched;
    za::Vector<Open>                           stack;
    za::Vector<OpenPass>                       openPasses;   // innermost last
    int                                        passEyes = 0; // VR_ProfileEyes
    qvk_query                                  work{};       // VR_ProfileWorkBegin's
    GpuFrame                                   gpuFrames[gpuSlots];
    za::Vector<PassMs>                         passMs; // resolve's: the frame's passes, each name once
    za::Vector<GpuPiece>                       pieces; // and each where it lay
    za::U64                                    piecesFrame{0};
    za::Vector<char*>                          passNames;  // each name that a pass had, once, for good
    ankerl::unordered_dense::map<za::U64, int> passNameOf; // its hash -> its place in passNames
    int        labels = 0, labelsDeepest = 0;              // this frame's labels in passes, and their deepest nesting
    int        lastLabels = 0, lastLabelsDeepest = 0;      // the last whole frame's (vr_gl_markers_report)
    int        lastLeftOpen      = 0; // scopes still open at the frame's start (a modal dialog's frames): closed then
    bool       gpuOk             = false; // vr_profile_gpu: this frame's (latched at its start)
    za::I64    frameStart        = 0;
    za::I64    frameEnd          = 0; // VR_ProfileFrameEnd, when called (else the next frame's start)
    bool       frameEnded        = false;
    bool       threadClock       = false; // vr_profile_thread: this frame's (latched at its start)
    za::I64    threadStart       = 0;     // ... the main thread's time then, and at VR_ProfileFrameEnd
    za::I64    threadEnd         = 0;
    double     periodSum         = 0.0; // ms from a frame's start to the next's, idle time included
    double     periodMax         = 0.0;
    za::I64    intervalStart     = 0;
    int        intervalFrames    = 0;
    int        intervalGpuFrames = 0;
    int        intervalHitches   = 0;
    int        intervalDropped   = 0;
    int        intervalNumber    = 0;
    za::String path; // this capture's file (empty: none written yet)
    za::String mapAtStart;
    za::String lastContext;
    za::String mapName = "none";
    bool recording = false; // the call tree's CSV (vr_profile), apart from the systems' (collecting: `vr_profile_on`)
    ankerl::unordered_dense::map<const void*, PhaseTag> phaseOfName; // a name literal's address -> its phase and tag
    za::I64                                             phaseFrameNs[PhaseCount]{};
    PhaseSums                                           phaseSums;
    int                                                 phaseGpuFrames = 0;
    bool                                                phaseAll       = true; // this host frame's GpuFrame::all
    PhaseCacheEntry                                     phaseCache[256]{};
    unsigned gpuFrameCount = 0; // VR_ProfileFrame's frames: the GPU is timed on one in vr_profile_gpu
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

// A pass's name, kept for good: the caller's may be made up for the moment (a helper's targets name theirs).
[[nodiscard]] int passName(const char* name)
{
    za::U64 hash = 0xCBF29CE484222325ull;
    for (const char* c = name; *c; c++)
    {
        hash = (hash ^ static_cast<unsigned char>(*c)) * 0x100000001B3ull;
    }
    const auto it = capture.passNameOf.find(hash);
    if (it != capture.passNameOf.end())
    {
        return it->second;
    }
    const za::SizeT size = ZA_STRLEN(name) + 1;
    char*           kept = new char[size]; // (never freed: the tree's nodes and the reports point to it)
    q_strlcpy(kept, name, size);
    const int index = static_cast<int>(capture.passNames.size());
    capture.passNames.pushBack(kept);
    capture.passNameOf.emplace(hash, index);
    return index;
}

[[nodiscard]] bool phaseOpen(int phase)
{
    for (const Open& o : capture.stack)
    {
        if (o.phase == phase)
        {
            return true;
        }
    }
    return false;
}

void dropGpuFrame(GpuFrame& f)
{
    if (f.pending && f.serial)
    {
        capture.phaseSums.gpuDropped += f.kept ? 1 : 0;
        capture.intervalDropped += f.kept && f.tree ? 1 : 0;
        profiler.graphics->gpuFrame(f.serial, nullptr);
    }
    f.pending = false;
}

// The records of the core's frame that is open now.
[[nodiscard]] int gpuFrameNow()
{
    const za::U64 number = profiler.graphics->frameNumber();
    const int     slot   = static_cast<int>(number % gpuSlots);
    GpuFrame&     f      = capture.gpuFrames[slot];
    if (f.number != number)
    {
        dropGpuFrame(f);
        f.number = number;
        f.serial = 0;
        f.passes.clear();
        f.scopes.clear();
        f.pending = true;
        f.kept    = false;
        f.all     = capture.phaseAll;
        f.tree    = capture.gpuOk && vr_profile_on;
    }
    return slot;
}

void touchGpu(int node, double ms);

// One pass's or scope's time to its node's system; an eye's work to its eye.
void systemGpu(int node, int eyes, double ms)
{
    const Node& n = capture.nodes[node];
    if (!eyes || n.view != systems::rootView())
    {
        systems::gpu(n.system, n.view, ms);
        return;
    }
    for (int eye = 0; eye < 2; eye++)
    {
        if (eyes & (1 << eye))
        {
            systems::gpu(n.system, systems::eyeView(eye), eyes == 3 ? ms * 0.5 : ms);
        }
    }
}

// The finished frame's times into the call tree.
void resolveTree(const GpuFrame& f)
{
    for (const PassRec& r : f.passes)
    {
        if (r.node < 0 || r.ms < 0.0)
        {
            continue;
        }
        for (int n = r.node; n >= 0; n = capture.nodes[n].parent)
        {
            touchGpu(n, r.ms);
        }
        systemGpu(r.node, r.eyes, r.ms);
    }
    for (const ScopeRec& s : f.scopes)
    {
        double  ms   = 0.0;
        za::U64 from = 0;
        if (s.node < 0 || !profiler.graphics->timeDone(s.query, ms, from))
        {
            continue;
        }
        touchGpu(s.node, ms);
        systemGpu(s.node, s.eyes, ms);
        systemGpu(s.parent, s.eyes, -ms);
    }
    systems::gpuFrameDone(static_cast<int>(f.scopes.size()) * 2);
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
}

// The core's passes of a finished frame, in the order of their begins, as they were recorded here.
struct PassReader
{
    GpuFrame* f;
    za::SizeT at{0};
    double    sum{0.0};

    void add(int name, double ms, za::U64 from, za::U64 to, bool present = false)
    {
        capture.pieces.pushBack({capture.passNames[name], from, to, present});
        sum += ms;
        for (PassMs& p : capture.passMs)
        {
            if (p.name == capture.passNames[name])
            {
                p.ms += ms;
                return;
            }
        }
        capture.passMs.pushBack({capture.passNames[name], ms});
    }
};

void readPass(void* ctx, const char* name, qvk_stream stream, uint64_t from, uint64_t to)
{
    PassReader&  r  = *static_cast<PassReader*>(ctx);
    const double ms = to > from ? static_cast<double>(to - from) / 1e6 : 0.0;
    for (za::SizeT i = r.at; i < r.f->passes.size(); i++)
    {
        PassRec& p = r.f->passes[i];
        // (The core keeps 47 characters of a name.)
        if (!p.work.id && p.stream == stream && ZA_STRNCMP(capture.passNames[p.name], name, 47) == 0)
        {
            p.ms = ms;
            r.at = i + 1;
            r.add(p.name, ms, from, to);
            return;
        }
    }
    // A core-owned storage barrier can precede VIEWS. Only a presentation
    // pass can spend the preceding interval waiting for a display image.
    r.add(passName(name), ms, from, to, stream == QVK_WINDOW && ZA_STRNCMP(name, "stream storage barrier", 47) != 0);
}

// The frame from its first piece's begin to its last one's end, and the wait for the display in it.
void frameSpan(double& spanMs, double& waitMs)
{
    za::quickSort(capture.pieces.begin(), capture.pieces.end(), [](const GpuPiece& a, const GpuPiece& b) {
        return a.from < b.from;
    });
    za::U64 last = capture.pieces.empty() ? 0 : capture.pieces[0].from, wait = 0;
    for (const GpuPiece& p : capture.pieces)
    {
        wait += p.present && p.from > last ? p.from - last : 0;
        last = za::max(last, p.to);
    }
    waitMs = static_cast<double>(wait) / 1e6;
    spanMs = capture.pieces.empty() ? 0.0 : static_cast<double>(last - capture.pieces[0].from - wait) / 1e6;
}

// Reads the newest frame that the GPU is done with (never waits); the older ones are lost.
void resolveGpu()
{
    const za::U64 done = profiler.graphics->passTimes(nullptr, nullptr);
    for (int k = 0; k < gpuSlots; k++)
    {
        GpuFrame& f = capture.gpuFrames[k];
        if (f.pending && f.number < done)
        {
            dropGpuFrame(f);
        }
    }
    GpuFrame& f = capture.gpuFrames[done % gpuSlots];
    if (!f.pending || f.number != done)
    {
        return;
    }
    f.pending = false;
    capture.passMs.clear();
    capture.pieces.clear();
    capture.piecesFrame = done;
    PassReader r{&f};
    profiler.graphics->passTimes(readPass, &r);
    for (PassRec& p : f.passes)
    {
        double  ms   = 0.0;
        za::U64 from = 0;
        if (p.work.id && profiler.graphics->timeDone(p.work, ms, from))
        {
            p.ms = ms;
            r.add(p.name, ms, from, from + static_cast<za::U64>(ms * 1e6));
        }
    }
    if (!f.serial)
    {
        return; // (no host frame's: a loading panel's)
    }

    double ms[PhaseCount]{};
    for (const PassRec& p : f.passes)
    {
        if (p.ms < 0.0)
        {
            continue;
        }
        const za::U64 eyesOpen = p.phases & ((za::U64{1} << EyeL) | (za::U64{1} << EyeR));
        for (int i = 0; i < PhaseCount; i++)
        {
            ms[i] += (p.phases >> i) & 1u ? p.ms : 0.0;
        }
        if (!eyesOpen && p.eyes)
        {
            ms[EyeL] += p.eyes == 3 ? p.ms * 0.5 : p.eyes == 1 ? p.ms : 0.0;
            ms[EyeR] += p.eyes == 3 ? p.ms * 0.5 : p.eyes == 2 ? p.ms : 0.0;
        }
    }
    for (const ScopeRec& s : f.scopes)
    {
        double  scope = 0.0;
        za::U64 from  = 0;
        if (s.phase >= 0 && profiler.graphics->timeDone(s.query, scope, from))
        {
            ms[s.phase] += scope;
        }
    }
    const double eyes = eyesGpuMs(ms);
    double       span = 0.0, wait = 0.0;
    frameSpan(span, wait);
    const double   idle = static_cast<double>(profiler.graphics->submissionIdle()) / 1e6;
    const GpuTimes times{ms, za::max(0.0, span - idle), wait, idle, r.sum, eyes, capture.passMs, f.kept};
    profiler.graphics->gpuFrame(f.serial, &times);
    if (!f.kept)
    {
        return; // (a hitch's: the perf recorder's alone)
    }
    for (int i = 0; i < PhaseCount; i++)
    {
        capture.phaseSums.gpuMs[i] += f.all || eyesPhase(i) ? ms[i] : 0.0;
    }
    ++capture.phaseSums.gpuFrames;
    capture.phaseSums.gpuFramesAll += f.all ? 1 : 0;
    recordGpuTime(f.serial, static_cast<float>(eyes));
    if (f.tree && vr_profile_on)
    {
        resolveTree(f);
    }
}

// The host frame that ends has drawn the core's frames up to the open one: the last of them with passes is its own (the
// window's or the headset's), one before it a loading panel's or a load's.
[[nodiscard]] GpuFrame* closeGpuFrames()
{
    const za::U64 now  = profiler.graphics->frameNumber();
    GpuFrame*     mine = nullptr;
    for (GpuFrame& f : capture.gpuFrames)
    {
        if (f.pending && !f.serial && f.number < now && !f.passes.empty() && (!mine || f.number > mine->number))
        {
            mine = &f;
        }
    }
    return mine;
}

// The frame's end for the phases (VR_ProfileFrame): its times into the sums, its GPU slot sent off,
// the finished slots read back.
void endPhaseFrame(za::I64 now, za::I64 start, za::I64 end)
{
    const double period = start > 0 ? static_cast<double>(now - start) / 1e6 : 0.0;
    const bool   keep   = start > 0 && period <= hitchMs();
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
    if (start > 0)
    {
        const za::I64 waits  = capture.phaseFrameNs[XrWait] + capture.phaseFrameNs[XrAcquire] +
                               capture.phaseFrameNs[XrRelease] + capture.phaseFrameNs[XrSubmit] +
                               capture.phaseFrameNs[Swap] + capture.phaseFrameNs[ReflexSleep];
        const za::U64 serial = recordFrame(
            {static_cast<double>(start) / 1e9,
             static_cast<float>(period),
             static_cast<float>(za::max<za::I64>(0, end - start - waits)) / 1e6f,
             -1.f});
        if (profiler.graphics)
        {
            GpuFrame* mine = keep || profiler.graphics->recording() ? closeGpuFrames() : nullptr;
            if (mine)
            {
                mine->serial = serial;
                mine->kept   = keep;
            }
            profiler.graphics->cpuFrame(serial,
                                        static_cast<double>(start) / 1e9,
                                        period,
                                        static_cast<double>(end - start) / 1e6,
                                        static_cast<double>(za::max<za::I64>(0, end - start - waits)) / 1e6,
                                        capture.phaseFrameNs,
                                        mine != nullptr);
        }
    }
    za::fill(capture.phaseFrameNs, za::I64{0});
    if (profiler.graphics)
    {
        resolveGpu();
    }
    capture.phaseAll = ++capture.phaseGpuFrames % phaseGpuEvery == 0 ||
                       (profiler.graphics && profiler.graphics->sampleAll());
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

void resetInterval(za::I64 now)
{
    for (Node& n : capture.nodes)
    {
        n.cpuSum = n.cpuMax = n.gpuSum = n.gpuMax = 0.0;
        n.calls                                   = 0;
        n.draws                                   = 0;
    }
    capture.intervalStart  = now;
    capture.intervalFrames = capture.intervalGpuFrames = capture.intervalHitches = capture.intervalDropped = 0;
    capture.periodSum = capture.periodMax = 0.0;
}

// The calling thread's own processor time (ns), other programs' share and its waits left out (vr_profile_thread).
[[nodiscard]] za::I64 threadNow()
{
    return profiler.cyclesPerNs > 0.0
               ? static_cast<za::I64>(static_cast<double>(plat::threadCycles()) / profiler.cyclesPerNs)
               : za::Clock::nowNanoseconds();
}

// Its counter's rate isn't told: the fastest of a few spins is (the others were interrupted).
void threadRate()
{
    for (int i = 0; i < 8; ++i)
    {
        const za::U64 c0 = plat::threadCycles();
        const za::I64 t0 = za::Clock::nowNanoseconds();
        za::I64       t1 = t0;
        while (t1 - t0 < 400'000)
        {
            t1 = za::Clock::nowNanoseconds();
        }
        profiler.cyclesPerNs = za::max(profiler.cyclesPerNs,
                                       static_cast<double>(plat::threadCycles() - c0) / static_cast<double>(t1 - t0));
    }
}

// The scopes' clock.
[[nodiscard]] za::I64 scopeNow()
{
    return capture.threadClock ? threadNow() : za::Clock::nowNanoseconds();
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
    const bool all = systems::frameLogOn(); // (vr_frame_log: every scope over 0.015 ms)
    for (za::SizeT k = 0; k < self.size() && k < (all ? 48u : 3u) && (k < 3 || self[k].ns > 15'000); k++)
    {
        za::String p = capture.nodes[self[k].node].name;
        for (int n = capture.nodes[self[k].node].parent; n > 0; n = capture.nodes[n].parent)
        {
            p = za::String{capture.nodes[n].name} + "/" + p;
        }
        char buf[32];
        q_snprintf(buf, sizeof(buf), systems::frameLogOn() ? " %.2f" : " %.1f", static_cast<double>(self[k].ns) / 1e6);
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
        }
        n.frameNs    = 0;
        n.frameCalls = 0;
        n.frameDraws = 0;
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

// (The capture begins or ends: what is under way isn't the tree's.)
void dropGpu()
{
    for (GpuFrame& f : capture.gpuFrames)
    {
        f.tree = false;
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

// The eyes' GPU time: the frame's GPU work in VR (the passes that draw an eye or were begun in its scope).
[[nodiscard]] double gpuEyes()
{
    double ms = 0.0;
    for (int i = 0; i < PhaseCount; i++)
    {
        ms += eyesPhase(i) ? gpuNamed(phaseInfo[i].name) : 0.0;
    }
    return ms;
}

// _Host_Frame's CPU time, less the waits in it (the runtime's frame pacing, the window's buffer swap, Reflex).
[[nodiscard]] double cpuBusy()
{
    return za::max(0.0, stats(0).cpuAvg - sumNamed("xr wait") - sumNamed("swap") - sumNamed("reflex sleep"));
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
                "interval,seconds,frames,gpu_frames,hitches,gpu_dropped,depth,scope,path,calls,cpu_avg_ms,"
                "cpu_max_ms,cpu_self_ms,gpu_avg_ms,gpu_max_ms,gpu_self_ms\n");
    }
    else if (ctx != capture.lastContext)
    {
        fprintf(f, "# settings changed before interval %d:\n", capture.intervalNumber);
        fputs(ctx.cStr(), f);
    }
    capture.lastContext = ctx;

    // The frame period (a frame's start to the next's, the frame rate cap's idle time included), then
    // the scopes and passes depth first, in the order they were first seen ("frame": _Host_Frame's time; its GPU
    // time is its passes').
    fprintf(f,
            "%d,%.2f,%d,%d,%d,%d,0,frame period,frame period,1.00,%.3f,%.3f,,,,\n",
            capture.intervalNumber,
            seconds,
            capture.intervalFrames,
            capture.intervalGpuFrames,
            capture.intervalHitches,
            capture.intervalDropped,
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
                capture.intervalDropped,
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
        if (capture.intervalHitches || capture.intervalDropped)
        {
            Con_Printf("%d hitches (frames over %.0f ms, left out), %d frames' GPU times lost\n",
                       capture.intervalHitches,
                       hitchMs(),
                       capture.intervalDropped);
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

namespace
{
// The node that what begins now is a child of: the innermost scope's, or a pass's that was begun since.
[[nodiscard]] int parentNode()
{
    za::SizeT k = capture.stack.size();
    while (k > 0 && capture.stack[k - 1].node < 0) // (a label alone, or begun with vr_profile off)
    {
        k--;
    }
    if (!capture.openPasses.empty() && capture.openPasses.back().node >= 0 && capture.openPasses.back().depth >= k)
    {
        return capture.openPasses.back().node;
    }
    return k > 0 ? capture.stack[k - 1].node : 0;
}

// The GPU's side of a scope that begins: its label, and its timestamps when they mean something here.
void beginGpu(Open& o)
{
    const OpenPass* pass = capture.openPasses.empty() ? nullptr : &capture.openPasses.back();
    if (pass && vr_gl_markers_on)
    {
        profiler.graphics->labelBegin(pass->cmd, o.name);
        o.cmd      = pass->cmd;
        o.label    = true;
        int nested = 1;
        for (const Open& s : capture.stack)
        {
            nested += s.label ? 1 : 0;
        }
        ++capture.labels;
        capture.labelsDeepest = za::max(capture.labelsDeepest, nested);
    }
    if (!pass || !(capture.phaseAll || (vr_profile_on && capture.gpuOk)) || !profiler.graphics->scopeTimers())
    {
        return;
    }
    const int slot  = gpuFrameNow();
    GpuFrame& f     = capture.gpuFrames[slot];
    const int phase = f.all && o.phase >= 0 && phaseInfo[o.phase].gpu && !phaseOpen(o.phase) ? o.phase : -1;
    const int node  = f.tree ? o.node : -1;
    int       timed = 0, parent = pass->node;
    for (const Open& s : capture.stack)
    {
        timed += s.timed >= 0 ? 1 : 0;
        parent = s.timed >= 0 && s.cmd == pass->cmd && s.node >= 0 ? s.node : parent;
    }
    if ((phase < 0 && node < 0) || timed >= mostTimed)
    {
        return;
    }
    const qvk_query q = profiler.graphics->timeBegin(pass->cmd, o.name);
    if (!q.id)
    {
        return;
    }
    o.cmd   = pass->cmd;
    o.slot  = slot;
    o.timed = static_cast<int>(f.scopes.size());
    f.scopes.pushBack({q, phase, node, parent, pass->eyes});
}

// Its end, or the pass's that it is in.
void endGpu(Open& o)
{
    if (o.timed >= 0)
    {
        profiler.graphics->timeEnd(o.cmd, capture.gpuFrames[o.slot].scopes[o.timed].query);
    }
    if (o.label)
    {
        profiler.graphics->labelEnd(o.cmd);
    }
    o.timed = -1;
    o.label = false;
    o.cmd   = nullptr;
}

// A scope's or a pass's CPU time to its node, its own to its system, its parent's (whose time holds it) less.
void foldTime(int node, za::I64 ns, int draws)
{
    Node& n = capture.nodes[node];
    n.frameNs += ns;
    ++n.frameCalls;
    n.frameDraws += draws;
    const Node& p = capture.nodes[n.parent];
    if (n.system != p.system || n.view != p.view)
    {
        systems::cpu(n.system, n.view, ns);
        systems::cpu(p.system, p.view, -ns);
    }
    if (!n.cpuTouched)
    {
        n.cpuTouched = true;
        capture.cpuTouched.pushBack(node);
    }
}

void endScope()
{
    if (capture.stack.empty())
    {
        return;
    }
    Open o = capture.stack.back();
    capture.stack.popBack();
    endGpu(o);
    if (o.start == 0)
    {
        return;
    }
    const za::I64 ns = scopeNow() - o.start;
    if (o.tag >= 0)
    {
        profiler.graphics->scopeEnd(o.tag, ns);
    }
    if (o.phase >= 0)
    {
        capture.phaseFrameNs[o.phase] += ns;
    }
    if (o.node >= 0 && vr_profile_on)
    {
        foldTime(o.node, ns, vr_profcounts.drawcalls - o.draws0);
    }
}

void glMarkersReport_f()
{
    Con_Printf("vr_gl_markers %d (%s): the last frame's labels inside passes %d, nested %d deep; scopes left open at its start %d\n",
               static_cast<int>(vr_gl_markers.value),
               vr_gl_markers_on ? "on" : "off",
               capture.lastLabels,
               capture.lastLabelsDeepest,
               capture.lastLeftOpen);
}

} // namespace

void begin(const char* name, bool gpu)
{
    VR_TracyBegin(name, gpu);
    if (!VR_OnMainThread())
    {
        // A scope on the thread pool (the sound mix: S_MixKick): Tracy's alone (each thread has its own); the tree, the
        // phases and the GPU's times are the main thread's.
        return;
    }
    const PhaseTag pt = phaseOf(name);
    Open           o{name};
    o.phase = pt.phase;
    o.tag   = pt.tag >= 0 && profiler.graphics->scopeBegin(pt.tag) ? pt.tag : -1;
    if (vr_profile_on)
    {
        o.node   = child(parentNode(), name);
        o.draws0 = vr_profcounts.drawcalls;
    }
    if (o.tag >= 0 || o.phase >= 0 || o.node >= 0)
    {
        o.start = scopeNow();
    }
    if (gpu && profiler.graphics)
    {
        beginGpu(o);
    }
    capture.stack.pushBack(o);
}

void end()
{
    VR_TracyEnd();
    if (!VR_OnMainThread())
    {
        return; // (as begin)
    }
    endScope();
}

int openScopes()
{
    return static_cast<int>(capture.stack.size());
}

int onHostError()
{
    const int open = openScopes();
    while (!capture.stack.empty()) // (as end, each: Tracy's own stack is VR_TracyAbort's, after the longjmp)
    {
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
    Cmd_AddCommand("vr_profile_dump", [] { report(za::Clock::nowNanoseconds(), true); });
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
    return capture.stack.empty() ? nullptr : capture.stack.back().name;
}
const char* currentScope()
{
    return currentMarker();
}

const za::Vector<GpuPiece>& gpuPieces()
{
    return capture.pieces;
}
za::U64 gpuPiecesFrame()
{
    return capture.piecesFrame;
}
} // namespace qvr::profile

extern "C" void VR_GPUMarkerBegin(const char* name)
{
    profile::Open o{name};
    if (profiler.graphics && vr_gl_markers_on && !profile::capture.openPasses.empty())
    {
        profile::beginGpu(o);
    }
    profile::capture.stack.pushBack(o);
}

extern "C" void VR_GPUMarkerEnd()
{
    profile::endScope();
}

extern "C" int VR_ProfileEyes(int eyes)
{
    const int was             = profile::capture.passEyes;
    profile::capture.passEyes = eyes;
    return was;
}

namespace qvr::profile
{
namespace
{
// A pass's record, or work's (`work` is its query then).
[[nodiscard]] PassRec passRec(const char* name, int stream, int eyes, qvk_query work)
{
    const int id   = passName(name);
    const int node = vr_profile_on ? child(parentNode(), capture.passNames[id]) : -1;
    za::U64   bits = 0;
    for (const Open& o : capture.stack)
    {
        bits |= o.phase >= 0 && phaseInfo[o.phase].gpu ? za::U64{1} << o.phase : za::U64{0};
    }
    // (A gate's view in the spectator camera's picture is no eye's. Outside VR there are none.)
    eyes = (bits >> Spectator) & 1u || !profiler.graphics->inVR() ? 0 : eyes ? eyes : capture.passEyes;
    return {id, static_cast<qvk_stream>(stream), bits, eyes, node, -1.0, work};
}
} // namespace
} // namespace qvr::profile

extern "C" void VR_ProfilePassBegin(qvk_cmd* c, const char* name, int stream, int eyes)
{
    using namespace qvr::profile;
    if (!profiler.graphics)
    {
        return;
    }
    const PassRec r = passRec(name, stream, eyes, {});
    capture.gpuFrames[gpuFrameNow()].passes.pushBack(r);
    capture.openPasses.pushBack(
        {c, r.node, capture.stack.size(), r.node >= 0 ? scopeNow() : 0, vr_profcounts.drawcalls, r.eyes});
}

extern "C" void VR_ProfileWorkBegin(qvk_cmd* c, const char* name)
{
    using namespace qvr::profile;
    capture.work = {};
    if (!profiler.graphics || !VR_OnMainThread() || !profiler.graphics->scopeTimers())
    {
        return;
    }
    capture.work = profiler.graphics->timeBegin(c, name);
    if (capture.work.id)
    {
        capture.gpuFrames[gpuFrameNow()].passes.pushBack(passRec(name, -1, 0, capture.work));
    }
}

extern "C" void VR_ProfileWorkEnd(qvk_cmd* c)
{
    using namespace qvr::profile;
    if (capture.work.id)
    {
        profiler.graphics->timeEnd(c, capture.work);
    }
    capture.work = {};
}

extern "C" void VR_ProfilePassEnd(qvk_cmd* c)
{
    using namespace qvr::profile;
    for (za::SizeT k = capture.stack.size(); k-- > 0;) // (a label or a timestamp outlives no pass)
    {
        if (capture.stack[k].cmd == c)
        {
            endGpu(capture.stack[k]);
        }
    }
    for (za::SizeT k = capture.openPasses.size(); k-- > 0;)
    {
        const OpenPass p = capture.openPasses[k];
        if (p.cmd != c)
        {
            continue;
        }
        if (p.node >= 0 && vr_profile_on)
        {
            foldTime(p.node, scopeNow() - p.start, vr_profcounts.drawcalls - p.draws0);
        }
        capture.openPasses.erase(capture.openPasses.begin() + static_cast<za::PtrDiffT>(k));
        return;
    }
}

extern "C" void VR_ProfilePassesAbort() // (the core ends what is open in them itself)
{
    using namespace qvr::profile;
    capture.openPasses.clear();
    capture.passEyes = 0;
    for (Open& o : capture.stack)
    {
        o.cmd   = nullptr;
        o.label = false;
        o.timed = -1;
    }
}

extern "C" void VR_ProfileFrame()
{
    profile::systems::Counts frameCounts{};
    if (vr_profile_on && profiler.sample)
        profiler.sample(frameCounts);
    VR_TracyFrame();
    using namespace qvr::profile;
    // Left open: a modal dialog's frame inside them (a Host_Error's were ended before its longjmp: onHostError).
    capture.lastLeftOpen = openScopes();
    while (!capture.stack.empty())
    {
        endScope();
    }
    capture.lastLabels        = capture.labels;
    capture.lastLabelsDeepest = capture.labelsDeepest;
    capture.labels = capture.labelsDeepest = 0;
    vr_gl_markers_on                       = 0;
    const char* map                        = profiler.graphics ? profiler.graphics->beginFrame()
                                             : VR_HostsWorld() ? VR_HostMapName()
                                                               : nullptr;
    if (capture.nodes.empty())
    {
        return; // (B13: a dedicated server's frames too -- the CPU of many players; no GPU there: capture.gpuOk stays false)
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
        Node&         root   = capture.nodes[0];
        const za::I64 hostNs = (capture.frameEnded ? capture.frameEnd : now) - capture.frameStart;
        root.frameNs = capture.threadClock ? (capture.frameEnded ? capture.threadEnd : threadNow()) - capture.threadStart
                                           : hostNs;
        root.frameCalls = 1;
        root.cpuTouched = true;
        capture.cpuTouched.pushBack(0);
        const double  period  = static_cast<double>(now - capture.frameStart) / 1e6;
        const bool    hitch   = period > hitchMs();
        const double  budget  = budgetMs();
        const double  hitchAt = systems::hitchMs(budget);
        const za::I64 ownNs   = root.frameNs; // (foldCpu clears it)
        const za::String hitchScopes = (hitchAt > 0.0 && static_cast<double>(hostNs) / 1e6 > hitchAt) || systems::frameLogOn()
                                           ? frameTopScopes()
                                           : "";
        foldCpu(!hitch);
        if (hitch)
        {
            ++capture.intervalHitches;
        }
        else
        {
            ++capture.intervalFrames;
            capture.periodSum += period;
            capture.periodMax = za::max(capture.periodMax, period);
        }
        frameCounts.traces     = counts.traces;
        frameCounts.hullChecks = counts.hullchecks;
        frameCounts.drawCalls  = counts.drawcalls;
        frameCounts.aliasDrawn = counts.aliasdrawn;
        frameCounts.budget     = budget;
        systems::frameEnd(now,
                          now - capture.frameStart,
                          hostNs,
                          frameCounts,
                          hitchMs(),
                          capture.mapName.cStr(),
                          hitchScopes,
                          capture.threadClock ? ownNs : -1);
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
    // The scopes inside passes timed on one frame in vr_profile_gpu: their timestamps cost the GPU a little.
    const int gpuEvery = static_cast<int>(vr_profile_gpu.value);
    capture.gpuOk = profiler.graphics && gpuEvery >= 1 && capture.gpuFrameCount++ % static_cast<unsigned>(gpuEvery) == 0;
    if (vr_profile_on)
    {
        systems::profilerTime(
            za::Clock::nowNanoseconds() - now); // this frame's share of the profiler's own work (its files, its panel)
    }
    capture.frameStart  = now;
    capture.frameEnded  = false;
    capture.threadClock = vr_profile_on && vr_profile_thread.value != 0.f;
    if (capture.threadClock && profiler.cyclesPerNs == 0.0)
    {
        threadRate();
    }
    capture.threadStart = capture.threadClock ? threadNow() : 0;
}

extern "C" void VR_ProfileFrameEnd()
{
    if (!profile::capture.frameEnded)
    {
        profile::capture.frameEnd   = za::Clock::nowNanoseconds();
        profile::capture.frameEnded = true;
        profile::capture.threadEnd  = profile::capture.threadClock ? profile::threadNow() : 0;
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
