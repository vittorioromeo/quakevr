// The profiler's Vulkan side (vr_profile_view.hpp) and the draw diagnostics, for the interactive host.
#include "q_types.h"
#include "cvar_type.h"
#include "vr_strings.hpp"
#include "vr_bench.hpp"
#include "vr_tracy.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "console.h"
#include "vid.h"
#include "client.h"
#include "glquake.h"
#include "vr_backend.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "vr_main.hpp"
#include "vr_dynres.hpp"
#include "vr_perfrec.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_lighting.hpp"
#include "vr_api_proto.h"
#include "cmd.h"
#include "Zancle/Math/Clamp.hpp"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Chrono/Clock.hpp"

#include "vr_profile_view.hpp"
#include "vr_device.hpp"
#include "vk/qvk.h"
#include "r_passes.h"

extern "C" qboolean glmarkers;
using namespace qvr;
namespace
{
// vr_gl_passes (Debug > Profiling): one frame's passes in order, each with the draws made into it and the profiler's
// innermost scope at its begin, and each alias batch drawn (R_FlushAliasInstances): its model, instances, draws, depth
// or shading pass, first entity's number (-1: not a network entity), skin and triangles.
struct PassNote
{
    za::String  name;
    int         stream;
    int         draws0;
    int         draws; // under 0: not ended yet
    const char* scope;
    qvk_cmd*    cmd;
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
struct GlPasses
{
    za::Vector<PassNote>   passes;
    za::Vector<AliasBatch> batches;
    int                    tool = -1;  // debugger detection, once
    za::U64                timesOf{0}; // vr_gl_passes: the core's frame whose times are still to print, or zero
};
mem::Device<GlPasses> glPasses;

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
    static constexpr const char* streams[QVK_STREAMS] = {"before", "views", "eyes", "window"};
    Con_Printf("vr_gl_passes: %d passes and %d draws in the frame (stream, name, draws, the scope there)\n",
               static_cast<int>(glPasses.passes.size()),
               vr_profcounts.drawcalls);
    for (za::SizeT i = 0; i < glPasses.passes.size(); i++)
    {
        const PassNote& p = glPasses.passes[i];
        Con_Printf("  %3d %-6s %-32s %5d draws  %s\n",
                   static_cast<int>(i),
                   streams[p.stream & 3],
                   p.name.cStr(),
                   p.draws,
                   p.scope ? p.scope : "-");
    }
}
} // namespace

extern "C" int vr_glpass_trace = 0;

extern "C" void VR_GLPassNote(qvk_cmd* c, const char* name, int stream)
{
    glPasses.passes.pushBack({name, stream, vr_profcounts.drawcalls, -1, profile::currentScope(), c});
}

extern "C" void VR_GLPassNoteEnd(qvk_cmd* c)
{
    for (za::SizeT k = glPasses.passes.size(); k-- > 0;)
    {
        PassNote& p = glPasses.passes[k];
        if (p.cmd == c && p.draws < 0)
        {
            p.draws = vr_profcounts.drawcalls - p.draws0;
            return;
        }
    }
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


namespace qvr::profile
{
namespace
{
// The newest finished frame's passes, as they run through Tracy's lane too.
struct TracyLane
{
    za::U64   frame{0};
    long long end{0}; // the newest pass's end, the lane's clock
};
mem::Device<TracyLane> tracyLane;

void tracyPass(void*, const char* name, qvk_stream, uint64_t from, uint64_t to)
{
    tracyLane.end = za::max(tracyLane.end, static_cast<long long>(to));
    VR_TracyGpuZone(name, static_cast<long long>(from), static_cast<long long>(to));
}

// Tracy's Vulkan lane (vr_tracy.cpp): every pass with the times that the core has of it anyway. The core has no clock
// of the GPU's to ask, so the lane's "now" is the newest pass's end and it lies some three frames early beside the
// CPU's. Scopes inside a pass have no zone there: their timestamps are durations (qvk_query_done), not places in time.
void tracyPasses()
{
    const za::U64 done = qvk_pass_times(nullptr, nullptr);
    if (done == tracyLane.frame)
    {
        return;
    }
    tracyLane.frame = done;
    if (tracyLane.end)
    {
        VR_TracyGpuLane("Quake VR Vulkan", [] { return tracyLane.end; });
    }
    qvk_pass_times(tracyPass, nullptr);
}

// vr_gl_passes' second half, a few frames later: what the GPU took for each, and between them.
void printTimes()
{
    if (!glPasses.timesOf || profile::gpuPiecesFrame() < glPasses.timesOf)
    {
        return;
    }
    glPasses.timesOf = 0;
    Con_Printf(
        "vr_gl_passes: the frame's GPU times (each pass and named work, and what lay between it and the one before)\n");
    za::U64 last = 0;
    for (const profile::GpuPiece& p : profile::gpuPieces())
    {
        Con_Printf("  %8.4f ms after %8.4f ms of %s  %s\n",
                   static_cast<double>(p.to - p.from) / 1e6,
                   last && p.from > last ? static_cast<double>(p.from - last) / 1e6 : 0.0,
                   p.present ? "waiting" : "none",
                   p.name);
        last = p.to;
    }
}

const char* beginFrame()
{
    const int mode = static_cast<int>(qvr::vr_gl_markers.value);
    if (mode == 2 && glPasses.tool < 0)
    {
        glPasses.tool = Sys_IsDebuggerPresent() || Sys_GraphicsDebuggerPresent() ? 1 : 0;
    }
    vr_gl_markers_on = mode == 1 || (mode == 2 && glPasses.tool == 1) || glmarkers;
    if (vr_glpass_trace)
    {
        printPasses(); // (before the frame's draw count is reset)
        glPasses.timesOf = qvk_frame_number() - 1;
        vr_glpass_trace  = 0;
    }
    else if (vr_gl_passes.value != 0.f)
    {
        Cvar_SetValueQuick(&vr_gl_passes, 0.f);
        glPasses.passes.clear();
        glPasses.batches.clear();
        vr_glpass_trace = 1;
    }

    tracyPasses();
    printTimes();
    return bench::captureMapName();
}
void appendContext(za::String& c)
{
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
    qvr::strings::appendf(c, "# gl_renderer,%s\n", qvk_device()->name);
    qvr::strings::appendf(c, "# driver,%s\n", qvk_device()->driver);
}
// vr_test_dlights [<count> [<radius> [<distance>]]]: lasting dynamic lights as big as an explosion's, in a row before
// the eyes, so the cost of big lights is measured on a still scene (a fight's explosions come and go); 0 removes them
// (from agent/quest).
void testDlights(const SeatCtx& ctx)
{
    constexpr int key       = -0x5E00;
    constexpr int maxLights = 8;
    const int     count     = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 0, maxLights) : 1;
    const float   radius    = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 350.f;
    const float   dist      = Cmd_Argc() > 3 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : 160.f;
    if (!ctx.hasWorld())
    {
        Con_Printf("vr_test_dlights: no map\n");
        return;
    }
    const seat::Scope scope{ctx.mutableSeat()};
    for (dlight_t& d :
         seat::netOf(ctx.mutableSeat()).dlights) // (the last ones out: only ours, never another light's slot taken to clear it)
    {
        if (d.key <= key && d.key > key - maxLights)
        {
            d.die    = 0.f;
            d.radius = 0.f;
        }
    }
    vec3_t fwd, right, up;
    vec3_t angles;
    VectorCopy(ctx.client().viewangles, angles);
    AngleVectors(angles, fwd, right, up);
    for (int i = 0; i < count; i++)
    {
        dlight_t* dl = CL_AllocDlight(key - i);
        VectorMA((&ctx.eye().x), dist, fwd, dl->origin);
        VectorMA(dl->origin, (static_cast<float>(i) - static_cast<float>(count - 1) * 0.5f) * 48.f, right, dl->origin);
        dl->radius = radius;
        dl->die    = static_cast<float>(ctx.client().time + 100000.0);
        dl->decay  = 0.f;
        VR_TuneDlight(QVR_DLIGHT_EXPLOSION, 0, dl);
    }
    Con_Printf("vr_test_dlights: %d of radius %.0f, %.0f ahead\n",
               count,
               static_cast<double>(radius),
               static_cast<double>(dist));
}

// vr_dlights_list: the live dynamic lights, to tell whose lights a scene pays for (a negative key is the VR code's:
// vr_emissive.cpp's kinds, the hands' screens, the flashlight; 0 an effect's; a positive one an entity's).
void dlightsList(const SeatCtx& ctx)
{
    int n = 0;
    for (int i = 0; i < MAX_DLIGHTS; ++i)
    {
        const auto& d = ctx.lights()[i];
        if (d.die < ctx.client().time || d.radius <= 0.f)
        {
            continue;
        }
        vec3_t to;
        VectorSubtract(d.origin, (&ctx.eye().x), to);
        Con_Printf("vr_dlights_list: key %d radius %.0f distance %.0f colour %.2f %.2f %.2f\n",
                   d.key,
                   static_cast<double>(d.radius),
                   static_cast<double>(VectorLength(to)),
                   static_cast<double>(d.color[0]),
                   static_cast<double>(d.color[1]),
                   static_cast<double>(d.color[2]));
        n++;
    }
    Con_Printf("vr_dlights_list: %d live\n", n);
}

void cpuFrame(za::U64 serial, double start, double period, double host, double busy, const za::I64 (&ns)[PhaseCount], bool pending)
{
    if (bench::recording)
        bench::frame(period, host, busy, ns);
    const bool active = perfrec::recording();
    if (!active && vr_perf_record.value == 0.f)
        return;
    perfrec::FrameView view;
    view.renderer = qvk_device()->name;
    if (active)
    {
        view.scale     = dynres::scale();
        view.drawcalls = vr_profcounts.drawcalls;
        view.unlit     = lighting::takeWorldUnlitViews();
        view.split     = lighting::takeWorldSplitViews();
        seat::forEachLocalSeat([&](const SeatCtx& ctx)
        {
            if (!view.map)
                view.map = ctx.client().mapname;
            for (int i = 0; i < MAX_DLIGHTS; ++i)
            {
                const auto& d = ctx.lights()[i];
                view.lights += d.die >= ctx.client().time && d.radius > 0.f ? 1 : 0;
            }
        });
    }
    perfrec::frame(serial, start, period, host, busy, ns, view, pending);
}
void gpuFrame(za::U64 serial, const GpuTimes* t)
{
    if (!t || perfrec::recording())
        perfrec::gpu(serial, t ? t->phases : nullptr, t ? t->spanMs : 0.0);
    if (!t || !t->kept)
        return;
    if (bench::recording)
        bench::gpuFrame(*t);
    dynres::gpuFrame(serial, t->eyesMs);
}

bool timeDone(qvk_query q, double& ms, za::U64& from)
{
    uint64_t   out[4];
    const bool done = qvk_query_done(q, out);
    ms              = done ? static_cast<double>(out[0]) / 1e6 : 0.0;
    from            = done ? out[1] : 0;
    return done;
}

bool inVR()
{
    return vrActive();
}
bool scopeTimers()
{
    return !qvk_device()->tiler;
}
qvk_query timeBegin(qvk_cmd* c, const char* name)
{
    return qvk_query_begin(c, QVK_Q_TIME, name);
}
za::U64 submissionIdle()
{
    return qvk_submission_idle();
}

za::U64 frameNumber()
{
    return qvk_frame_number();
}
za::U64 passTimes(PassTimeLine line, void* ctx)
{
    return qvk_pass_times(line, ctx);
}
bool recordingFrames()
{
    return perfrec::recording();
}
bool sampleAll()
{
    return perfrec::recording() || vr_perf_record.value != 0.f || bench::recording || (r_perf_mask & 268435456);
}

// vr_profile_cost [<rounds>]: what a frame's timers cost the CPU, in pairs: a frame of the core's with 40 passes' worth
// of timestamps (the core's own, there whether anybody asks or not) and 40 of the profiler's records, beside one
// without. The middle one of the differences.
void cost_f()
{
    constexpr int passes = 40;
    const int     rounds = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 3, 2000) : 200;
    if (VID_FrameBegun() || R_OpenPass(nullptr))
    {
        Con_Printf("vr_profile_cost: not inside a frame\n");
        return;
    }
    auto middle = [](za::Vector<double>& v)
    {
        za::quickSort(v.begin(), v.end(), [](double a, double b) { return a < b; });
        return v[v.size() / 2];
    };
    auto frame = [](int stamps, int records)
    {
        const za::I64 t0 = za::Clock::nowNanoseconds();
        for (int k = 0; k < records; k++) // (nobody ends this frame but us: its records are matched with no pass)
        {
            VR_ProfilePassBegin(nullptr, "cost", QVK_WINDOW, 0);
            VR_ProfilePassEnd(nullptr);
        }
        qvk_cmd* const c = qvk_stream_cmd(QVK_BEFORE);
        for (int k = 0; k < stamps; k++)
        {
            qvk_query_end(c, qvk_query_begin(c, QVK_Q_TIME, "cost"));
        }
        qvk_frame_end();
        return static_cast<double>(za::Clock::nowNanoseconds() - t0) / 1e3;
    };
    za::Vector<double> stamps, records, bare;
    for (int k = 0; k < rounds; k++)
    {
        const double before = frame(0, 0), stamped = frame(passes, 0), between = frame(0, 0);
        const double recorded = frame(0, passes), after = frame(0, 0);
        stamps.pushBack(stamped - (before + between) / 2.0); // (each beside the two bare ones around it)
        records.pushBack(recorded - (between + after) / 2.0);
        bare.pushBack(between);
    }
    Con_Printf(
        "vr_profile_cost: %d pairs, %d passes a frame: their timestamps %.2f us of the CPU's, the profiler's records "
        "%.2f us, an empty frame %.2f us\n",
        rounds,
        passes,
        middle(stamps),
        middle(records),
        middle(bare));
}
} // namespace
void initView()
{
    perfrec::init();
    Cmd_AddCommand("vr_test_dlights", [] { seat::withLocalSeat(Cmd_LocalSeat(), testDlights); });
    Cmd_AddCommand("vr_dlights_list", [] { seat::withLocalSeat(Cmd_LocalSeat(), dlightsList); });
    Cmd_AddCommand("vr_profile_cost", cost_f);
    static constexpr View view{
        .beginFrame     = beginFrame,
        .inVR           = inVR,
        .appendContext  = appendContext,
        .labelBegin     = qvk_label_begin,
        .labelEnd       = qvk_label_end,
        .scopeTimers    = scopeTimers,
        .timeBegin      = timeBegin,
        .timeEnd        = qvk_query_end,
        .timeDone       = timeDone,
        .frameNumber    = frameNumber,
        .submissionIdle = submissionIdle,
        .passTimes      = passTimes,
        .tagOf          = perfrec::tagOf,
        .scopeBegin     = perfrec::scopeBegin,
        .scopeEnd       = perfrec::scopeEnd,
        .recording      = recordingFrames,
        .sampleAll      = sampleAll,
        .cpuFrame       = cpuFrame,
        .gpuFrame       = gpuFrame,
    };
    attachView(view);
}
} // namespace qvr::profile
