// vr_bench.cpp -- see vr_bench.hpp.

#include "vr_bench.hpp"
#include "cvar_type.h"
#include "vr_tracy.h"
#include "cvars/vr_cvars_misc_b.hpp"
#include "vr_alloccount.hpp"
#include "vr_box3d.hpp"
#include "vr_decals.hpp"
#include "vr_dynres.hpp"
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "glquake.h"
#include "host.h"
#include "vr_backend.hpp"
#include "vr_profile.h"
#include "vr_profile.hpp"
#include "vr_files.hpp"
#include "vr_lighting.hpp"
#include "vr_main.hpp"
#include "vr_particles.hpp"
#include "vr_progs.hpp"
#include "vr_srvrandom.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "vr_platform.h" // (includes10: no <windows.h>)

extern "C" int r_numactiveparticles; // r_part.c

namespace qvr::bench
{

bool recording = false;

namespace
{

// An external CPU profiler's collection (VTune started with -start-paused): resumed and paused through the ITT
// collector the profiler loads into the game (its path in INTEL_LIBITTNOTIFY64; it exports __itt_resume and
// __itt_pause). Without it, nothing happens. Nothing linked, no SDK needed.
struct Collector
{
    bool looked      = false;
    void (*resume)() = nullptr;
    void (*pause)()  = nullptr;
    bool on          = false;
};
Collector collector;

bool collectorFound()
{
    Collector& k = collector;
    if (!k.looked)
    {
        k.looked = true;
#ifdef _WIN32
        if (const char* path = getenv("INTEL_LIBITTNOTIFY64"); path && *path)
        {
            if (void* lib = qvr::plat::libOpen(path))
            {
                k.resume = reinterpret_cast<void (*)()>(qvr::plat::libSymbol(lib, "__itt_resume"));
                k.pause  = reinterpret_cast<void (*)()>(qvr::plat::libSymbol(lib, "__itt_pause"));
            }
        }
#endif
        if (!k.resume || !k.pause)
        {
            k.resume = k.pause = nullptr;
        }
    }
    return k.resume != nullptr;
}

void collect(bool on, const char* why)
{
    Collector& k = collector;
    if (on == k.on || !collectorFound())
    {
        return;
    }
    k.on = on;
    (on ? k.resume : k.pause)();
    Con_Printf("vr_bench: the profiler's collection %s (%s)\n", on ? "resumed" : "paused", why);
}

using profile::PhaseCount;

// Each frame's numbers (ms, or a count).
enum Series
{
    Period,
    Host,
    Busy,
    Traces,
    DrawCalls,
    AliasDrawn,
    HeapEvents, // the main thread's new/malloc/calloc/realloc
    MainCycles, // the main thread's CPU cycles (millions: QueryThreadCycleTime; its waits that spin count, its sleeps not)
    SeriesCount
};
constexpr const char* seriesNames[SeriesCount] =
    {"frame_ms", "host_ms", "cpu_busy_ms", "traces", "draw_calls", "alias_drawn", "heap_allocs", "main_mcycles"};

// The main thread's CPU cycles so far (0 where not known).
[[nodiscard]] za::U64 mainCycles()
{
    return qvr::plat::threadCycles();
}

// What there is, every 16th frame and at the start and end.
enum Count
{
    Edicts,
    Monsters,
    Bodies,
    BodiesAwake,
    Contacts,
    Particles,   // Ironwail's (r_numactiveparticles)
    VrParticles, // Quake VR's
    Decals,
    Dlights,
    ShadowDlights,
    ShadowMapLights,
    RagdollsLiving, // box3d::AwakeKinds: the awake bodies by what they are
    RagdollsDead,
    RagLivingAwake,
    RagDeadAwake,
    GibsAwake,
    PropsAwake,
    CountCount
};
constexpr const char* countNames[CountCount] =
    {"edicts",
     "monsters_alive",
     "box3d_bodies",
     "box3d_awake",
     "box3d_contacts",
     "particles",
     "vr_particles",
     "decals",
     "dlights",
     "shadow_dlights",
     "shadow_maplights",
     "ragdolls_living",
     "ragdolls_dead",
     "awake_rag_living",
     "awake_rag_dead",
     "awake_gibs",
     "awake_props"};
constexpr int countEvery = 16;
// GPU read-backs dropped at the start: the slots in flight then are the frames before it (vr_profile.cpp's ring).
constexpr int gpuSkip = 6;
// vr_bench_mark: the window's parts (fixed storage: a mark costs no allocation while recording).
constexpr int maxMarks      = 128;
constexpr int markLabelSize = 40;
// A load's "after": the frames of the second after its first frame drawn (at 90 Hz).
constexpr int afterLoadFrames = 90;

struct Mark
{
    char label[markLabelSize]{};
    int  frame{0}; // the first recorded frame it covers
};

struct LoadItem
{
    za::String name;
    double     ms{0.0};
    int        count{0};
};

struct LoadRecord
{
    za::String           what;
    za::String           map;
    double               totalMs{0.0};
    int                  framesToSignon{0};
    int                  frame{0}; // the recorded frame it ended in (its first frame drawn)
    za::Vector<LoadItem> stages;
    za::Vector<LoadItem> work;
};

struct Capture
{
    za::String        name;
    za::String        map;
    int               targetFrames{0}; // 0: until vr_bench_end (or the seconds)
    double            targetSeconds{0.0};
    za::I64           startNs{0};
    int               frames{0};
    int               skip{0}; // the frame vr_bench_begin ran in (its rest only): not recorded
    int               gpuSkipLeft{0};
    za::Vector<float> series[SeriesCount];
    za::Vector<float> gpuEyes;
    za::Vector<float> gpu3d;       // the whole 3D refresh (flat mode's view too)
    za::Vector<float> renderScale; // dynamic resolution's scale when each GPU frame was read back (1: dynres off)
    // The latency's proxy: a frame's pose (the tracking sampled, xrWaitFrame and xrLocateViews returned) to its submit
    // (xrEndFrame returned), ms; frames that submitted only.
    za::Vector<float>      poseToSubmit;
    za::I64                poseNs{0};
    za::U64                cyclesBefore{0};
    double                 cpuPhaseSum[PhaseCount]{};
    double                 gpuPhaseSum[PhaseCount]{};
    int                    gpuFrames{0};
    double                 countSum[CountCount]{};
    int                    countMax[CountCount]{};
    int                    countSamples{0};
    int                    startCounts[CountCount]{};
    za::U64                heapBefore{0};
    za::U64                heapRequestedStart{0};
    za::U64                heapRequestedBefore{0};
    Mark                   marks[maxMarks];
    int                    markCount{0};
    za::Vector<LoadRecord> loads;
};
Capture capture;

[[nodiscard]] za::U64 heapEvents(const alloccount::Stats& s)
{
    using alloccount::Kind;
    return s.calls[static_cast<int>(Kind::New)] + s.calls[static_cast<int>(Kind::Malloc)] +
           s.calls[static_cast<int>(Kind::Calloc)] + s.calls[static_cast<int>(Kind::Realloc)];
}

void takeCounts(int (&n)[CountCount])
{
    for (int& c : n)
    {
        c = 0;
    }
    if (sv.active && sv.qcvm.progs)
    {
        progs::ServerVm serverVm;
        progs::forEachEdict(1,
                            [&](edict_t* ent)
        {
            n[Edicts]++;
            if (!ZA_STRNCMP(PR_GetString(ent->v.classname), "monster_", 8) && ent->v.deadflag == 0.f && ent->v.health > 0.f)
            {
                n[Monsters]++;
            }
        });
    }
    box3d::profileCounts(n[Bodies], n[BodiesAwake], n[Contacts]);
    box3d::AwakeKinds k;
    box3d::profileAwakeKinds(k);
    n[RagdollsLiving] = k.ragdollsLiving;
    n[RagdollsDead]   = k.ragdollsDead;
    n[RagLivingAwake] = k.ragLivingAwake;
    n[RagDeadAwake]   = k.ragDeadAwake;
    n[GibsAwake]      = k.gibsAwake;
    n[PropsAwake]     = k.propsAwake;
    n[Particles]      = r_numactiveparticles;
    n[VrParticles]    = particles::liveCount();
    n[Decals]         = decals::liveCount();
    for (const dlight_t& l : cl_dlights)
    {
        n[Dlights] += l.die >= cl.time && l.radius > 0.f ? 1 : 0;
    }
    lighting::shadowCounts(n[ShadowDlights], n[ShadowMapLights]);
}

void printCounts(const char* when, const int (&n)[CountCount])
{
    Con_Printf("vr_bench: %s counts", when);
    for (int c = 0; c < CountCount; c++)
    {
        Con_Printf(" %s=%d", countNames[c], n[c]);
    }
    Con_Printf("\n");
}

struct Stats
{
    int    n{0};
    double avg{0.0}, p50{0.0}, p95{0.0}, p99{0.0}, max{0.0};
};

// Nearest-rank percentiles of a copy (the series stays in frame order).
[[nodiscard]] Stats stats(const za::Vector<float>& v)
{
    Stats s;
    s.n = static_cast<int>(v.size());
    if (s.n == 0)
    {
        return s;
    }
    za::Vector<float> sorted;
    sorted.reserve(v.size());
    double sum = 0.0;
    for (const float x : v)
    {
        sorted.pushBack(x);
        sum += x;
    }
    za::quickSort(sorted.begin(), sorted.end());
    const auto at = [&](double q)
    {
        const int k = za::min(s.n - 1, za::max(0, static_cast<int>(q * s.n + 0.999999) - 1));
        return static_cast<double>(sorted[static_cast<za::SizeT>(k)]);
    };
    s.avg = sum / s.n;
    s.p50 = at(0.50);
    s.p95 = at(0.95);
    s.p99 = at(0.99);
    s.max = sorted[sorted.size() - 1];
    return s;
}

void writeStats(FILE* f, const char* name, const Stats& s, bool last = false)
{
    fprintf(f,
            "    \"%s\": {\"n\": %d, \"avg\": %.4f, \"p50\": %.4f, \"p95\": %.4f, \"p99\": %.4f, \"max\": %.4f}%s\n",
            name,
            s.n,
            s.avg,
            s.p50,
            s.p95,
            s.p99,
            s.max,
            last ? "" : ",");
}

[[nodiscard]] za::String jsonEscaped(const char* text)
{
    za::String out;
    for (const char* c = text; *c; c++)
    {
        if (*c == '"' || *c == '\\')
        {
            out += '\\';
        }
        if (static_cast<unsigned char>(*c) >= 32)
        {
            out += *c;
        }
    }
    return out;
}

// The worst, the mean and the first frame of the frames [from, to) (period and work), as JSON fields.
void writeSpan(FILE* f, const Capture& c, int from, int to)
{
    const za::Vector<float>& period = c.series[Period];
    const za::Vector<float>& busy   = c.series[Busy];
    const int                size   = static_cast<int>(period.size());
    from                            = za::max(0, za::min(from, size));
    to                              = za::max(from, za::min(to, size));
    double maxMs = 0.0, sum = 0.0, maxBusy = 0.0;
    int    over33 = 0;
    for (int i = from; i < to; i++)
    {
        const double p = period[static_cast<za::SizeT>(i)];
        maxMs          = za::max(maxMs, p);
        sum += p;
        maxBusy = za::max(maxBusy, static_cast<double>(busy[static_cast<za::SizeT>(i)]));
        over33 += p > 33.333 ? 1 : 0;
    }
    fprintf(f,
            "\"frames\": %d, \"first_ms\": %.4f, \"max_ms\": %.4f, \"avg_ms\": %.4f, \"max_busy_ms\": %.4f, "
            "\"over_33ms\": %d",
            to - from,
            to > from ? static_cast<double>(period[static_cast<za::SizeT>(from)]) : 0.0,
            maxMs,
            to > from ? sum / (to - from) : 0.0,
            maxBusy,
            over33);
}

void writeMarks(FILE* f, const Capture& c)
{
    fprintf(f, "  \"marks\": [");
    for (int i = 0; i < c.markCount; i++)
    {
        const int to = i + 1 < c.markCount ? c.marks[i + 1].frame : c.frames;
        fprintf(f,
                "%s\n    {\"label\": \"%s\", \"frame\": %d, ",
                i ? "," : "",
                jsonEscaped(c.marks[i].label).cStr(),
                c.marks[i].frame);
        writeSpan(f, c, c.marks[i].frame, to);
        fprintf(f, "}");
    }
    fprintf(f, "%s],\n", c.markCount ? "\n  " : "");
}

void writeLoads(FILE* f, const Capture& c)
{
    fprintf(f, "  \"loads\": [");
    bool firstLoad = true;
    for (const LoadRecord& l : c.loads)
    {
        fprintf(f,
                "%s\n    {\"what\": \"%s\", \"map\": \"%s\", \"total_ms\": %.3f, \"frames_to_signon\": %d, "
                "\"frame\": %d,\n     \"first_frame\": {",
                firstLoad ? "" : ",",
                jsonEscaped(l.what.cStr()).cStr(),
                jsonEscaped(l.map.cStr()).cStr(),
                l.totalMs,
                l.framesToSignon,
                l.frame);
        firstLoad = false;
        writeSpan(f, c, l.frame, l.frame + 1);
        fprintf(f, "},\n     \"after\": {");
        writeSpan(f, c, l.frame + 1, l.frame + 1 + afterLoadFrames);
        fprintf(f, "},\n     \"stages\": [");
        for (za::SizeT i = 0; i < l.stages.size(); i++)
        {
            fprintf(f, "%s[\"%s\", %.3f]", i ? ", " : "", jsonEscaped(l.stages[i].name.cStr()).cStr(), l.stages[i].ms);
        }
        fprintf(f, "],\n     \"work\": [");
        for (za::SizeT i = 0; i < l.work.size(); i++)
        {
            fprintf(f,
                    "%s[\"%s\", %.3f, %d]",
                    i ? ", " : "",
                    jsonEscaped(l.work[i].name.cStr()).cStr(),
                    l.work[i].ms,
                    l.work[i].count);
        }
        fprintf(f, "]}");
    }
    fprintf(f, "%s]\n", c.loads.empty() ? "" : "\n  ");
}

void finish()
{
    recording = false;
    if (vr_bench_profiler.value == 1.f)
    {
        collect(false, "the window's end");
    }
    Capture& c = capture;
    int      endCounts[CountCount]{};
    takeCounts(endCounts);
    const double     seconds  = static_cast<double>(za::Clock::nowNanoseconds() - c.startNs) / 1e9;
    const za::String benchDir = files::profileDir() + "/bench";
    Sys_mkdir(benchDir.cStr());
    const za::String path = benchDir + "/" + c.name + ".json";
    FILE*            f    = fopen(path.cStr(), "w");
    if (!f)
    {
        Con_Printf("vr_bench: can't write %s\n", path.cStr());
        return;
    }
    Stats s[SeriesCount];
    for (int i = 0; i < SeriesCount; i++)
    {
        s[i] = stats(c.series[i]);
    }
    const Stats              eyes   = stats(c.gpuEyes);
    const Stats              view3d = stats(c.gpu3d);
    const za::Vector<float>& period = c.series[Period];
    // Hitches: over fixed limits (a refresh at 90 and 72 Hz, two at 60, a tenth and a quarter of a second) and over
    // twice the median frame.
    constexpr double limits[] = {11.111, 13.889, 33.333, 100.0, 250.0};
    int              over[5]{};
    int              overMedian = 0;
    for (const float p : period)
    {
        for (int k = 0; k < 5; k++)
        {
            over[k] += p > limits[k] ? 1 : 0;
        }
        overMedian += p > 2.0 * s[Period].p50 ? 1 : 0;
    }
    const time_t now = time(nullptr);
    char         when[32];
    strftime(when, sizeof(when), "%Y-%m-%d %H:%M:%S", localtime(&now));
    int w = 0, h = 0;
    if (Backend* be = backend())
    {
        be->eyeResolution(w, h);
    }
    const double frames = za::max(c.frames, 1);

    fprintf(f,
            "{\n  \"name\": \"%s\",\n  \"map\": \"%s\",\n  \"date\": \"%s\",\n",
            c.name.cStr(),
            jsonEscaped(c.map.cStr()).cStr(),
            when);
    fprintf(f, "  \"frames\": %d,\n  \"seconds\": %.3f,\n  \"eye_resolution\": [%d, %d],\n", c.frames, seconds, w, h);
    fprintf(f, "  \"gl_renderer\": \"%s\",\n", jsonEscaped(gl_renderer ? gl_renderer : "?").cStr());
    fprintf(f, "  \"settings\": {");
    bool first = true;
    for (const char* name : profile::settingCvars)
    {
        if (const cvar_t* v = Cvar_FindVar(name))
        {
            fprintf(f, "%s\"%s\": \"%s\"", first ? "" : ", ", name, jsonEscaped(v->string).cStr());
            first = false;
        }
    }
    fprintf(f, "},\n  \"frame\": {\n");
    for (int i = 0; i < SeriesCount; i++)
    {
        writeStats(f, seriesNames[i], s[i]);
    }
    writeStats(f, "gpu_eyes_ms", eyes);
    writeStats(f, "pose_to_submit_ms", stats(c.poseToSubmit));
    writeStats(f, "render_scale", stats(c.renderScale));
    writeStats(f, "gpu_3d_ms", view3d, true);
    fprintf(f,
            "  },\n  \"hitches\": {\"over_11ms\": %d, \"over_14ms\": %d, \"over_33ms\": %d, \"over_100ms\": %d, "
            "\"over_250ms\": %d, \"over_2x_median\": %d},\n",
            over[0],
            over[1],
            over[2],
            over[3],
            over[4],
            overMedian);
    fprintf(f, "  \"cpu_phase_ms\": {");
    for (int i = 0; i < PhaseCount; i++)
    {
        fprintf(f, "%s\"%s\": %.4f", i ? ", " : "", profile::phaseName(static_cast<profile::Phase>(i)), c.cpuPhaseSum[i] / frames);
    }
    fprintf(f, "},\n  \"gpu_frames\": %d,\n  \"gpu_phase_ms\": {", c.gpuFrames);
    first = true;
    for (int i = 0; i < PhaseCount; i++)
    {
        if (profile::phaseGpu(static_cast<profile::Phase>(i)))
        {
            fprintf(f,
                    "%s\"%s\": %.4f",
                    first ? "" : ", ",
                    profile::phaseName(static_cast<profile::Phase>(i)),
                    c.gpuPhaseSum[i] / za::max(c.gpuFrames, 1));
            first = false;
        }
    }
    fprintf(f,
            "},\n  \"heap_requested_kib\": %.1f,\n",
            static_cast<double>(c.heapRequestedBefore - c.heapRequestedStart) / 1024.0);
    fprintf(f, "  \"counts\": {");
    for (int k = 0; k < CountCount; k++)
    {
        fprintf(f,
                "%s\"%s\": {\"start\": %d, \"avg\": %.1f, \"max\": %d, \"end\": %d}",
                k ? ", " : "",
                countNames[k],
                c.startCounts[k],
                c.countSum[k] / za::max(c.countSamples, 1),
                c.countMax[k],
                endCounts[k]);
    }
    fprintf(f, "},\n");
    writeMarks(f, c);
    writeLoads(f, c);
    fprintf(f, "}\n");
    fclose(f);

    printCounts("end", endCounts);
    for (const LoadRecord& l : c.loads)
    {
        Con_Printf("vr_bench: load %s (%s): %.1f ms, %d frames to the signon\n",
                   l.what.cStr(),
                   l.map.cStr(),
                   l.totalMs,
                   l.framesToSignon);
    }
    Con_Printf(
        "vr_bench: %s %d frames %.1f s: frame avg %.3f p50 %.3f p95 %.3f p99 %.3f max %.2f ms; cpu busy avg %.3f "
        "p99 %.3f; gpu eyes avg %.3f p99 %.3f, 3D avg %.3f (%d); hitches >33ms %d; heap %.1f/frame -> %s\n",
        c.name.cStr(),
        c.frames,
        seconds,
        s[Period].avg,
        s[Period].p50,
        s[Period].p95,
        s[Period].p99,
        s[Period].max,
        s[Busy].avg,
        s[Busy].p99,
        eyes.avg,
        eyes.p99,
        view3d.avg,
        eyes.n,
        over[2],
        s[HeapEvents].avg,
        path.cStr());
}

void begin_f()
{
    QVR_TRACY_SCOPE(tracyScope, "Benchmark begin");
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "vr_bench_begin <name> [frames | <seconds>s]: records each frame's times until vr_bench_end (or the "
            "count), into <gamedir>/profile/bench/<name>.json\n");
        return;
    }
    if (recording)
    {
        Con_Printf("vr_bench: %s ended by a new capture\n", capture.name.cStr());
        finish();
    }
    Capture& c = capture;
    c.name.clear();
    for (const char* p = Cmd_Argv(1); *p; p++) // (a file name)
    {
        const char ch = *p;
        const bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_' ||
                        ch == '-' || ch == '.';
        c.name += ok ? ch : '_';
    }
    VR_TracyText(c.name.cStr());
    c.map           = cl.mapname;
    c.targetFrames  = 0;
    c.targetSeconds = 0.0;
    if (Cmd_Argc() > 2)
    {
        const char*     arg = Cmd_Argv(2);
        const za::SizeT len = za::String{arg}.size();
        if (len > 0 && arg[len - 1] == 's')
        {
            c.targetSeconds = atof(arg);
        }
        else
        {
            c.targetFrames = atoi(arg);
        }
    }
    const za::SizeT reserve = static_cast<za::SizeT>(c.targetFrames > 0 ? c.targetFrames + 8 : 1 << 16);
    for (za::Vector<float>& v : c.series)
    {
        v.clear();
        v.reserve(reserve); // (no allocation while recording: the heap counts are the game's)
    }
    c.gpuEyes.clear();
    c.gpuEyes.reserve(reserve);
    c.gpu3d.clear();
    c.gpu3d.reserve(reserve);
    c.renderScale.clear();
    c.renderScale.reserve(reserve);
    c.poseToSubmit.clear();
    c.poseToSubmit.reserve(reserve);
    c.poseNs = 0;
    for (int i = 0; i < PhaseCount; i++)
    {
        c.cpuPhaseSum[i] = 0.0;
        c.gpuPhaseSum[i] = 0.0;
    }
    for (int k = 0; k < CountCount; k++)
    {
        c.countSum[k] = 0.0;
        c.countMax[k] = 0;
    }
    c.countSamples = 0;
    c.markCount    = 0;
    c.loads.clear();
    c.gpuFrames   = 0;
    c.frames      = 0;
    c.skip        = 1;
    c.gpuSkipLeft = gpuSkip;
    takeCounts(c.startCounts);
    printCounts("start", c.startCounts);
    const alloccount::Stats heap = alloccount::statsThisThread();
    c.heapBefore                 = heapEvents(heap);
    c.heapRequestedStart = c.heapRequestedBefore = heap.requestedBytes;
    c.startNs                                    = za::Clock::nowNanoseconds();
    recording                                    = true;
}

void end_f()
{
    if (!recording)
    {
        Con_Printf("vr_bench_end: no capture (vr_bench_begin)\n");
        return;
    }
    finish();
}

void mark_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "vr_bench_mark <label>: the window's frames from the next one on are a part of their own in the JSON's "
            "\"marks\" (its worst and mean frame), until the next mark\n");
        return;
    }
    Capture& c = capture;
    if (!recording)
    {
        Con_Printf("vr_bench_mark: no capture (vr_bench_begin)\n");
        return;
    }
    if (c.markCount >= maxMarks)
    {
        Con_Printf("vr_bench_mark: at most %d marks\n", maxMarks);
        return;
    }
    Mark&     m = c.marks[c.markCount++];
    za::SizeT n = 0;
    for (const char* p = Cmd_Argv(1); *p && n + 1 < sizeof(m.label); p++)
    {
        m.label[n++] = *p;
    }
    m.label[n] = '\0';
    m.frame    = c.frames;
}

void seed_f()
{
    const unsigned seed = Cmd_Argc() > 1 ? static_cast<unsigned>(atoi(Cmd_Argv(1))) : 1u;
    srand(seed);                       // (the engine's rand(): the client's effects)
    qvr::srvrandom::seedNow(seed);     // QuakeC's random(), now
    qvr::srvrandom::seedNextMap(seed); // and from the next map load (a "vr_bench_seed; map")
    Con_Printf("vr_bench_seed %u\n", seed);
}

// vr_bench_statehash: one FNV-1a hash of the server's whole entity state (every edict's free flag and, in use, all its
// QuakeC fields) and the edict count, for checking that an optimisation leaves the game the same: the same script on
// two builds, the hashes compared (BENCHMARKS.md "Dawn of the Machine"; Debug > Profiling and Memory).
void stateHash_f()
{
    if (!sv.active || !sv.qcvm.progs)
    {
        Con_Printf("vr_bench_statehash: no server\n");
        return;
    }
    progs::ServerVm serverVm;
    za::U64         h   = 1469598103934665603ull;
    const auto      mix = [&h](const void* data, za::SizeT size)
    {
        const auto* bytes = static_cast<const unsigned char*>(data);
        for (za::SizeT i = 0; i < size; i++)
        {
            h = (h ^ bytes[i]) * 1099511628211ull;
        }
    };
    const za::SizeT fieldBytes = static_cast<za::SizeT>(qcvm->progs->entityfields) * 4u;
    int             used       = 0;
    for (int i = 0; i < qcvm->num_edicts; i++)
    {
        edict_t*            ent    = EDICT_NUM(i);
        const unsigned char isFree = ent->free ? 1 : 0;
        mix(&isFree, 1);
        if (!ent->free)
        {
            mix(&ent->v, fieldBytes);
            used++;
        }
    }
    Con_Printf("vr_bench_statehash: %d edicts (%d in use), time %.3f, %016llx\n",
               qcvm->num_edicts,
               used,
               qcvm->time,
               static_cast<unsigned long long>(h));
    // vr_bench_statehash fields: also a hash per QuakeC field (over the edicts in use), to find what two runs differ in.
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "fields"))
    {
        for (int f = 1; f < qcvm->progs->numfielddefs; f++)
        {
            const ddef_t& def = qcvm->fielddefs[f];
            za::U64       fh  = 1469598103934665603ull;
            progs::forEachEdict(0,
                                [&](edict_t* ent)
            {
                const auto* bytes = reinterpret_cast<const unsigned char*>(&ent->v) + def.ofs * 4;
                for (int k = 0; k < 4; k++)
                {
                    fh = (fh ^ bytes[k]) * 1099511628211ull;
                }
            });
            Con_Printf("statefield %s %016llx\n", PR_GetString(def.s_name), static_cast<unsigned long long>(fh));
        }
    }
    // vr_bench_statehash values <prefix> <ent>...: those edicts' fields named <prefix>... each as its float, %.9g (what
    // two runs' differing fields hold: mp_test.py lockstep, B14c)
    if (Cmd_Argc() > 3 && !q_strcasecmp(Cmd_Argv(1), "values"))
    {
        const char*     prefix = Cmd_Argv(2);
        const za::SizeT n      = ZA_STRLEN(prefix);
        for (int a = 3; a < Cmd_Argc(); a++)
        {
            const int e = atoi(Cmd_Argv(a));
            if (e <= 0 || e >= qcvm->num_edicts || EDICT_NUM(e)->free)
            {
                continue;
            }
            const auto* v = reinterpret_cast<const float*>(&EDICT_NUM(e)->v);
            for (int f = 1; f < qcvm->progs->numfielddefs; f++)
            {
                const ddef_t& def  = qcvm->fielddefs[f];
                const char*   name = PR_GetString(def.s_name);
                if (!ZA_STRNCMP(name, prefix, n))
                {
                    Con_Printf("statevalue %d %s %.9g\n", e, name, static_cast<double>(v[def.ofs]));
                }
            }
        }
        Con_Printf("statevalue end\n");
    }
}

// vr_bench_statetrace <file> | stop: after every server tick, one record of the whole QuakeC state into <file> (two
// runs of a script compared tick by tick: Misc/quakevr/statetrace_diff.py names the first tick, field and edict that
// differ; qcleak, ROUND26). First "n" and the fields' names; each tick: "t <host frame> <server time> <tick length>
// <realtime> <edicts> <hash>" (times as %a: exact), then "f" and each field's hash over the edicts in use (field
// order), then "e" and each edict's hash (0 free). The clocks are on the line for reading, not in the hashes.
struct StateTrace
{
    FILE*   file{nullptr};
    za::U64 ticks{0};
};
StateTrace stateTrace; // seat-shared: the server's state, one trace a process

void stateTrace_f()
{
    StateTrace& t = stateTrace;
    if (t.file)
    {
        fclose(t.file);
        Con_Printf("vr_bench_statetrace: %llu ticks written\n", static_cast<unsigned long long>(t.ticks));
        t.file = nullptr;
    }
    if (Cmd_Argc() < 2 || !q_strcasecmp(Cmd_Argv(1), "stop"))
    {
        if (Cmd_Argc() < 2)
        {
            Con_Printf("vr_bench_statetrace <file> | stop: the QuakeC state after every server tick, into <file>\n");
        }
        return;
    }
    t.file  = fopen(Cmd_Argv(1), "w");
    t.ticks = 0;
    Con_Printf("vr_bench_statetrace: %s %s\n", Cmd_Argv(1), t.file ? "started" : "could not be opened");
}

void stateTraceTick()
{
    StateTrace& t = stateTrace;
    if (!t.file || !sv.active || !qcvm || !qcvm->progs)
    {
        return;
    }
    constexpr za::U64 basis = 1469598103934665603ull;
    const auto        mix   = [](za::U64 h, const unsigned char* bytes, za::SizeT size)
    {
        for (za::SizeT i = 0; i < size; i++)
        {
            h = (h ^ bytes[i]) * 1099511628211ull;
        }
        return h;
    };
    const za::SizeT fieldBytes = static_cast<za::SizeT>(qcvm->progs->entityfields) * 4u;
    za::U64         whole      = basis;
    for (int i = 0; i < qcvm->num_edicts; i++)
    {
        edict_t*            ent    = EDICT_NUM(i);
        const unsigned char isFree = ent->free ? 1 : 0;
        whole                      = mix(whole, &isFree, 1);
        if (!ent->free)
        {
            whole = mix(whole, reinterpret_cast<const unsigned char*>(&ent->v), fieldBytes);
        }
    }
    if (t.ticks == 0) // the fields' names, once: "n" and each name in the "f" lines' order
    {
        fputc('n', t.file);
        for (int f = 1; f < qcvm->progs->numfielddefs; f++)
        {
            fprintf(t.file, " %s", PR_GetString(qcvm->fielddefs[f].s_name));
        }
        fputc('\n', t.file);
    }
    fprintf(t.file,
            "t %d %a %a %a %d %016llx\nf",
            host_framecount,
            qcvm->time,
            host_frametime,
            realtime,
            qcvm->num_edicts,
            static_cast<unsigned long long>(whole));
    for (int f = 1; f < qcvm->progs->numfielddefs; f++)
    {
        const ddef_t& def = qcvm->fielddefs[f];
        za::U64       fh  = basis;
        for (int i = 0; i < qcvm->num_edicts; i++)
        {
            edict_t* ent = EDICT_NUM(i);
            if (!ent->free)
            {
                fh = mix(fh, reinterpret_cast<const unsigned char*>(&ent->v) + def.ofs * 4, 4);
            }
        }
        fprintf(t.file, " %llx", static_cast<unsigned long long>(fh));
    }
    fputs("\ne", t.file);
    for (int i = 0; i < qcvm->num_edicts; i++)
    {
        edict_t*      ent = EDICT_NUM(i);
        const za::U64 eh  = ent->free ? 0 : mix(basis, reinterpret_cast<const unsigned char*>(&ent->v), fieldBytes);
        fprintf(t.file, " %llx", static_cast<unsigned long long>(eh));
    }
    fputc('\n', t.file);
    t.ticks++;
}

} // namespace

// host.c, after each server tick (the server's QuakeC VM current). (C linkage: the namespace doesn't name it.)
extern "C" void VR_BenchStateTraceTick(void)
{
    stateTraceTick();
}

void poseSampled()
{
    if (recording)
    {
        capture.poseNs = za::Clock::nowNanoseconds();
    }
}

void submitted()
{
    Capture& c = capture;
    if (recording && c.poseNs != 0 && c.skip == 0)
    {
        c.poseToSubmit.pushBack(static_cast<float>(static_cast<double>(za::Clock::nowNanoseconds() - c.poseNs) / 1e6));
    }
    c.poseNs = 0;
}

void frame(double periodMs, double hostMs, double busyMs, const za::I64 (&phaseNs)[profile::PhaseCount])
{
    Capture&                c      = capture;
    const alloccount::Stats heap   = alloccount::statsThisThread();
    const za::U64           events = heapEvents(heap);
    if (c.skip > 0)
    {
        c.skip--;
        c.heapBefore         = events;
        c.heapRequestedStart = c.heapRequestedBefore = heap.requestedBytes;
        c.startNs                                    = za::Clock::nowNanoseconds();
        c.cyclesBefore                               = mainCycles();
        if (c.skip == 0 && vr_bench_profiler.value == 1.f)
        {
            collect(true, "the window");
        }
        return;
    }
    const za::U64 cycles = mainCycles();
    const float   values[SeriesCount] =
        {static_cast<float>(periodMs),
         static_cast<float>(hostMs),
         static_cast<float>(busyMs),
         static_cast<float>(vr_profcounts.traces),
         static_cast<float>(vr_profcounts.drawcalls),
         static_cast<float>(vr_profcounts.aliasdrawn),
         static_cast<float>(events - c.heapBefore),
         static_cast<float>(static_cast<double>(cycles - c.cyclesBefore) / 1e6)};
    c.cyclesBefore        = cycles;
    c.heapBefore          = events;
    c.heapRequestedBefore = heap.requestedBytes;
    for (int i = 0; i < SeriesCount; i++)
    {
        c.series[i].pushBack(values[i]);
    }
    for (int i = 0; i < PhaseCount; i++)
    {
        c.cpuPhaseSum[i] += static_cast<double>(phaseNs[i]) / 1e6;
    }
    if (c.frames % countEvery == 0)
    {
        int n[CountCount];
        takeCounts(n);
        for (int k = 0; k < CountCount; k++)
        {
            c.countSum[k] += n[k];
            c.countMax[k] = za::max(c.countMax[k], n[k]);
        }
        c.countSamples++;
    }
    c.frames++;
    const bool framesDone  = c.targetFrames > 0 && c.frames >= c.targetFrames;
    const bool secondsDone = c.targetSeconds > 0.0 &&
                             static_cast<double>(za::Clock::nowNanoseconds() - c.startNs) / 1e9 >= c.targetSeconds;
    if (framesDone || secondsDone)
    {
        finish();
    }
}

void gpuFrame(const double (&phaseMs)[profile::PhaseCount])
{
    Capture& c = capture;
    if (c.gpuSkipLeft > 0)
    {
        c.gpuSkipLeft--;
        return;
    }
    for (int i = 0; i < PhaseCount; i++)
    {
        c.gpuPhaseSum[i] += phaseMs[i];
    }
    c.gpuEyes.pushBack(static_cast<float>(phaseMs[profile::EyeL] + phaseMs[profile::EyeR]));
    c.gpu3d.pushBack(static_cast<float>(phaseMs[profile::View3D]));
    c.renderScale.pushBack(dynres::scale());
    c.gpuFrames++;
}

void loadDone(const char*      what,
              const char*      map,
              double           totalMs,
              int              frames,
              const LoadStage* stages,
              int              stageCount,
              const LoadStage* work,
              int              workCount)
{
    if (!recording)
    {
        return;
    }
    Capture&   c = capture;
    LoadRecord r;
    r.what           = what;
    r.map            = map;
    r.totalMs        = totalMs;
    r.framesToSignon = frames;
    r.frame          = c.frames; // (the frame ending now: bench::frame records it next, at this index)
    r.stages.reserve(static_cast<za::SizeT>(stageCount));
    for (int i = 0; i < stageCount; i++)
    {
        r.stages.pushBack({stages[i].name, stages[i].ms, stages[i].count});
    }
    r.work.reserve(static_cast<za::SizeT>(workCount));
    for (int i = 0; i < workCount; i++)
    {
        r.work.pushBack({work[i].name, work[i].ms, work[i].count});
    }
    c.loads.pushBack(static_cast<LoadRecord&&>(r));
}

void loadCommand()
{
    if (vr_bench_profiler.value == 2.f)
    {
        collect(true, "a map load's command");
    }
}

void loadEnded()
{
    if (vr_bench_profiler.value == 2.f)
    {
        collect(false, "the load's first frame drawn");
    }
}

namespace
{
void profilerCollect_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "vr_profiler_collect 0|1: pauses or resumes an external profiler's collection (VTune started with "
            "-start-paused: its ITT collector); now %s%s\n",
            collector.on ? "on" : "off",
            collectorFound() ? "" : " (no profiler attached)");
        return;
    }
    if (!collectorFound())
    {
        Con_Printf("vr_profiler_collect: no profiler attached (no ITT collector: INTEL_LIBITTNOTIFY64)\n");
        return;
    }
    collect(atoi(Cmd_Argv(1)) != 0, "vr_profiler_collect");
}
} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_profiler_collect", profilerCollect_f);
    Cmd_AddCommand("vr_bench_begin", begin_f);
    Cmd_AddCommand("vr_bench_end", end_f);
    Cmd_AddCommand("vr_bench_mark", mark_f);
    Cmd_AddCommand("vr_bench_seed", seed_f);
    Cmd_AddCommand("vr_bench_statehash", stateHash_f);
    Cmd_AddCommand("vr_bench_statetrace", stateTrace_f);
}

} // namespace qvr::bench
