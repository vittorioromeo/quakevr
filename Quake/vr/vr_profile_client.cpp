// Graphics timer backend and draw diagnostics for the interactive host.
#include "q_types.h"
#include "cvar_type.h"
#include "vr_strings.hpp"
#include "vr_bench.hpp"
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
#include "q_gltypes.h"


#include "vr_profile_view.hpp"
#include "vr_device.hpp"

extern "C" qboolean glmarkers;
using namespace qvr;
namespace
{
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
    int                    tool = -1; // debugger detection, once for this context
};
mem::Device<GlPasses> glPasses;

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
    glPasses.binds.pushBack({fbo, vr_profcounts.drawcalls, currentScope(), nullptr});
}

extern "C" void VR_GLDrawNote(int multi, const char* file, int line)
{
    glPasses.draws.pushBack({profile::currentMarker(), GL_CurrentProgram(), za::max(multi, 1), file, line});
}

extern "C" void VR_GLPassBreak(const char* what)
{
    glPasses.binds.pushBack({0u, vr_profcounts.drawcalls, profile::currentMarker(), what});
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
const char* beginFrame()
{
    const int mode = static_cast<int>(qvr::vr_gl_markers.value);
    if (mode == 2 && glPasses.tool < 0 && GL_PushDebugGroupFunc)
    {
        glPasses.tool = Sys_IsDebuggerPresent() || Sys_GraphicsDebuggerPresent() ? 1 : 0;
    }
    vr_gl_markers_on = GL_PushDebugGroupFunc && GL_PopDebugGroupFunc &&
                       (mode == 1 || (mode == 2 && glPasses.tool == 1) || glmarkers);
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
    qvr::strings::appendf(c, "# gl_renderer,%s\n", gl_renderer ? gl_renderer : "?");
}
int depth()
{
    GLint glDepth = -1;
    if (GL_PushDebugGroupFunc)
    {
        glGetIntegerv(GL_DEBUG_GROUP_STACK_DEPTH, &glDepth);
    }

    return glDepth;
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
    view.renderer = gl_renderer;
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
void gpuFrame(za::U64 serial, const double (*ms)[PhaseCount], double span, double eyes, bool kept)
{
    if (!ms || perfrec::recording())
        perfrec::gpu(serial, ms ? *ms : nullptr, span);
    if (!kept)
        return;
    if (bench::recording)
        bench::gpuFrame(*ms);
    dynres::gpuFrame(serial, eyes);
}
} // namespace
void initView()
{
    perfrec::init();
    Cmd_AddCommand("vr_test_dlights", [] { seat::withLocalSeat(Cmd_LocalSeat(), testDlights); });
    Cmd_AddCommand("vr_dlights_list", [] { seat::withLocalSeat(Cmd_LocalSeat(), dlightsList); });
    static constexpr View
        view{beginFrame,
             [] { return bool(vrActive()); },
             appendContext,
             [](const char* name) { GL_PushDebugGroupFunc(GL_DEBUG_SOURCE_APPLICATION, 0, -1, name); },
             [] { GL_PopDebugGroupFunc(); },
             depth,
             []
    { return GL_QueryCounterFunc && GL_GetQueryObjectui64vFunc && GL_GetQueryObjectivFunc && GL_GenQueriesFunc; },
             [](int count, unsigned* ids) { GL_GenQueriesFunc(count, ids); },
             [](unsigned id) { GL_QueryCounterFunc(id, GL_TIMESTAMP); },
             [](unsigned id)
    {
        GLint available = 0;
        GL_GetQueryObjectivFunc(id, GL_QUERY_RESULT_AVAILABLE, &available);
        return available != 0;
    },
             [](unsigned id) -> za::U64
    {
        GLuint64 result = 0;
        GL_GetQueryObjectui64vFunc(id, GL_QUERY_RESULT, &result);
        return result;
    },
             perfrec::tagOf,
             perfrec::scopeBegin,
             perfrec::scopeEnd,
             [] { return perfrec::recording(); },
             []
    {
        return perfrec::recording() || vr_perf_record.value != 0.f || bench::recording ||
               (static_cast<int>(r_perf_off.value) & 268435456);
    },
             cpuFrame,
             gpuFrame};
    attachView(view);
}
} // namespace qvr::profile
