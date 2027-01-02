// vr_profile_systems.cpp -- see vr_profile_systems.hpp.
//
// Each frame's time is kept per system and view (nanoseconds, CPU; milliseconds, GPU), then added into three sums: the
// current second (a row of the CSV, and of the ring of the last minute that vr_profile_report reads), the current half
// second (the panel shows the last two), and, for a frame over budget, the hitch log's line. A sum keeps each system's
// total and its worst frame.

#include "q_types.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_p.hpp"
#include "vr_process.hpp"
#include "vr_profile_panel.hpp"
#include <stdlib.h>
#include "vr_strings.hpp"
#include "vr_profile_systems.hpp"
#include "vr_frame_history.hpp"
#include "vr_alloccount.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "vr_files.hpp"

#include "Zancle/Algorithm/Count.hpp"
#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>


namespace qvr::profile::systems
{
namespace
{

// ---- The systems ----

enum Group
{
    Waiting, // the headset's pacing, the swap chain, the window's swap, the frame rate cap: idle, not work
    Input,
    Server,
    Client,
    Render, // the CPU's side of drawing: issuing the GL commands
    Misc,
    GroupCount
};
constexpr const char* groupNames[GroupCount] = {"waiting", "input", "server", "client", "render", "other"};
constexpr const char* groupShort[GroupCount] = {"idle", "in", "sv", "cl", "draw", "etc"};

struct Def
{
    const char* name; // at most 16 characters (the panel's column)
    Group       group;
    const char* scopes; // the scopes' names that are this system, '|' between them
};

// The report's order within each group. A scope not named here is its parent's system.
constexpr Def defs[] = {
    // clang-format off
    {"xr wait frame", Waiting, "xr wait|xrWaitFrame|xrBeginFrame"},
    {"xr swapchain", Waiting, "xr acquire|xr release"},
    {"xr end frame", Waiting, "xr submit|xr end wait"},
    {"window swap", Waiting, "swap"},
    {"reflex sleep", Waiting, "reflex sleep"},
    {"frame cap", Waiting, ""}, // the frame's period past _Host_Frame (host_maxfps's sleep)
    {"input/tracking", Input, "input|tracking|vr frame setup"},
    {"console cmds", Input, "commands"},
    {"quakec", Server, "quakec"},
    {"qc builtins", Server, "qc builtin"},
    {"quake physics", Server, "SV_Physics|run clients"},
    {"traces", Server, "trace"},
    {"box3d", Server, "box3d|box3d sync|box3d hands|box3d water and hits|box3d step|box3d write|rigid bodies"},
    {"vr gameplay", Server, "climb|vr hand touches|vr swim|carry2h"},
    {"grapple rope sim", Server, "grapple rope sim"}, // vr_ropesim.cpp: the physical rope's chain and its taut path
    {"carved world", Server, "carve promote|carve merge|carve cut|carve create|carve upload|carve bake|carve rubble|carve blast|carve classify"}, // vr_carveperf.hpp: the craters' steps, the brushes made, uploaded, baked
    {"server send", Server, "send"},
    {"server other", Server, "server"},
    {"net parse", Client, "parse"},
    {"cl entities", Client, "relink|temp entities|wall torches|gore|held"},
    {"vr view setup", Client, "view entities|hands"},
    {"particle sim", Client, "run particles|particle sim|particle spawn|particle lying"},
    {"sound", Client, "sound"},
    {"client other", Client, "client read|client send"},
    {"world", Render, "world+brush|brush|mark surfaces"},
    {"models", Render, "alias|sprite models|view model|shells|blob shadows"},
    {"light setup", Render, "lights|shadow select|torch lights|flashlight beam|model ambient|ao occluders"},
    {"shadows dlight", Render, "dlight shadows|dlight casters"},
    {"shadows maplight", Render, "map light shadows|map light world"},
    {"shadows other", Render, "shadow maps|atlas clear"},
    {"particles", Render, "particles|vr particles|particle verts|particle upload|vr scene distances|sprites"},
    {"decals", Render, "decals|decal verts|gib trail"},
    {"water", Render, "water|water mesh pick"},
    {"heat haze", Render, "heat haze|haze"},
    {"sky", Render, "sky"},
    {"translucent", Render, "translucent"},
    {"env cubes", Render, "env cube|env cube build"},
    {"post-process", Render, "postprocess|bloom|upscale|resolve/warp|refraction resolve"},
    {"ui/hud/menu", Render, "ui|hud panel|2D|gadget hologram|gadget fps|gadget screen|lines|vr opaque (text3d)|seat hud"},
    {"sight colours", Render, "sight colours"}, // splitprof: a splitscreen seat's iron sights' colour given to the sighted skins (vr_sights.cpp)
    {"wound paint", Render, "wounds"},
    {"flashlight cord", Render, "flashlight cord|flashlight cord draw"},
    {"grapple rope", Render, "grapple rope|grapple rope upload|grapple rope draw"}, // vr_rope.cpp: its curve (made with the temp entities), its links bent on the GPU
    {"magholster chains", Render, "magnetic holsters|magnetic holsters tether sim|magnetic holsters build|magnetic holsters draw"}, // vr_magholster.cpp: the chains' simulation (the tether's world traces), their links built and drawn
    {"grass", Render, "grass stream|grass carved|grass frame|grass bends|grass bends: entities|grass bends: bodies|grass bends: map (frameEnd)|grass burns|vr grass|vr grass shadow|vr grass contact"}, // vr_grass.cpp: its chunks streamed and checked against the carves, its bends, its draws
    {"moss", Render, "moss frame|vr moss"}, // burncost: vr_amb_moss.cpp: its chunks streamed, its burns and cuts, its draws ("vr moss" was in no row's list: its time was "render other"'s)
    {"cobwebs", Render, "cobwebs frame|vr cobwebs|vr flies"}, // burncost: vr_amb_webs.cpp, vr_amb_flies.cpp: the webs' vertices made for the view, their draw, the flies'
    {"mirror/spectator", Render, "mirror|spectator|window view"},
    {"render other", Render, "screen|3D|eye L|eye R|scene|scene setup|setup view|hidden area"},
    {"map loading", Misc, "map spawn|map load"},
    {"memory log", Misc, "memory log"}, // vr_memstats_log's row (a minute apart)
    {"profiler", Misc, ""}, // its own frame processing (the panel's text, the files)
    {"other", Misc, ""},    // the frame's own: what no scope covers
    // clang-format on
};
constexpr int SysCount = static_cast<int>(sizeof(defs) / sizeof(defs[0]));

[[nodiscard]] constexpr int sysIndex(const char* name)
{
    for (int i = 0; i < SysCount; i++)
    {
        const char* a = defs[i].name;
        const char* b = name;
        while (*a && *a == *b)
        {
            ++a;
            ++b;
        }
        if (*a == *b)
        {
            return i;
        }
    }
    return -1;
}
constexpr int FrameCap = sysIndex("frame cap");
constexpr int Profiler = sysIndex("profiler");
constexpr int Other    = sysIndex("other");
static_assert(FrameCap >= 0 && Profiler >= 0 && Other >= 0);

// The views: each scope's time is also one view's (the eyes' scopes, the window's; the rest is shared: the simulation,
// the shadow maps drawn in the left eye's setup are the left eye's). Splitscreen's seats each a view (splitprof: their
// passes' scopes "seat 1".."seat 4", gl_screen_drawsbar.c).
enum View
{
    Shared,
    EyeL,
    EyeR,
    Window,
    Seat1,
    Seat2,
    Seat3,
    Seat4,
    ViewCount
};
constexpr const char* viewNames[ViewCount] = {"shared", "eye L", "eye R", "window", "seat 1", "seat 2", "seat 3", "seat 4"};

// Counts a frame.
enum Count
{
    Traces,
    HullChecks,
    DrawCalls,
    AliasDrawn,
    Box3dBodies,
    Box3dAwake,
    Box3dContacts,
    Edicts,
    Allocations,
    CppDeletes,
    HeapAllocs,
    HeapFrees,
    HeapRequestKiB,
    CountCount
};
constexpr const char* countNames[CountCount] =
    {"traces",
     "hull traces",
     "draw calls",
     "alias models",
     "box3d bodies",
     "box3d awake",
     "box3d contacts",
     "edicts",
     "allocations",
     "C++ deletes",
     "C heap requests",
     "C heap frees",
     "heap requested KiB"};
constexpr const char* countColumns[CountCount] =
    {"traces",
     "hull_traces",
     "draw_calls",
     "alias_models",
     "box3d_bodies",
     "box3d_awake",
     "box3d_contacts",
     "edicts",
     "allocations",
     "cpp_deletes",
     "c_heap_requests",
     "c_heap_frees",
     "heap_requested_kib"};

[[nodiscard]] bool inList(const char* list, const char* name)
{
    const za::SizeT n = ZA_STRLEN(name);
    for (const char* p = list; *p;)
    {
        const char*     bar = ZA_STRCHR(p, '|');
        const za::SizeT len = bar ? static_cast<za::SizeT>(bar - p) : ZA_STRLEN(p);
        if (len == n && ZA_STRNCMP(p, name, n) == 0)
        {
            return true;
        }
        if (!bar)
        {
            break;
        }
        p = bar + 1;
    }
    return false;
}

// ---- This frame ----

// ---- Sums ----

struct Sum
{
    double seconds{0.0};
    int    frames{0};
    int    gpuFrames{0};
    int    longFrames{0}; // over the long-frame limit: left out
    int    slowFrames{0}; // over 1.25 budgets: a refresh missed
    int    hitches{0};    // over vr_profile_hitch budgets (long ones too)
    double budgetMs{0.0};
    double periodSum{0.0}, periodMax{0.0};
    double busySum{0.0}, busyMax{0.0}; // the period less the waiting
    double cpuSum[SysCount]{}, cpuMax[SysCount]{};
    double groupSum[GroupCount]{}, groupMax[GroupCount]{};
    double viewSum[ViewCount]{}, viewMax[ViewCount]{};
    double gpuTotalSum{0.0}, gpuTotalMax{0.0};
    double gpuQueries{0.0}; // the timer queries read (vr_profile_gpu)
    double gpuSum[SysCount]{}, gpuMax[SysCount]{};
    double gpuGroupSum[GroupCount]{}, gpuGroupMax[GroupCount]{};
    double gpuViewSum[ViewCount]{}, gpuViewMax[ViewCount]{};
    bool   gpuSeen[SysCount]{};
    double countSum[CountCount]{}, countMax[CountCount]{};
};

void addMax(double& sum, double& max, double v)
{
    sum += v;
    max = za::max(max, v);
}

void merge(Sum& into, const Sum& s)
{
    into.seconds += s.seconds;
    into.frames += s.frames;
    into.gpuFrames += s.gpuFrames;
    into.longFrames += s.longFrames;
    into.slowFrames += s.slowFrames;
    into.hitches += s.hitches;
    into.gpuQueries += s.gpuQueries;
    into.budgetMs   = s.budgetMs > 0.0 ? s.budgetMs : into.budgetMs;
    const auto both = [](double& sum, double& max, double s2, double m2)
    {
        sum += s2;
        max = za::max(max, m2);
    };
    both(into.periodSum, into.periodMax, s.periodSum, s.periodMax);
    both(into.busySum, into.busyMax, s.busySum, s.busyMax);
    both(into.gpuTotalSum, into.gpuTotalMax, s.gpuTotalSum, s.gpuTotalMax);
    for (int i = 0; i < SysCount; i++)
    {
        both(into.cpuSum[i], into.cpuMax[i], s.cpuSum[i], s.cpuMax[i]);
        both(into.gpuSum[i], into.gpuMax[i], s.gpuSum[i], s.gpuMax[i]);
        into.gpuSeen[i] = into.gpuSeen[i] || s.gpuSeen[i];
    }
    for (int g = 0; g < GroupCount; g++)
    {
        both(into.groupSum[g], into.groupMax[g], s.groupSum[g], s.groupMax[g]);
        both(into.gpuGroupSum[g], into.gpuGroupMax[g], s.gpuGroupSum[g], s.gpuGroupMax[g]);
    }
    for (int v = 0; v < ViewCount; v++)
    {
        both(into.viewSum[v], into.viewMax[v], s.viewSum[v], s.viewMax[v]);
        both(into.gpuViewSum[v], into.gpuViewMax[v], s.gpuViewSum[v], s.gpuViewMax[v]);
    }
    for (int c = 0; c < CountCount; c++)
    {
        both(into.countSum[c], into.countMax[c], s.countSum[c], s.countMax[c]);
    }
}

struct Second
{
    Sum        sum;
    za::String map;
};

constexpr int ringSize = 120; // seconds kept for vr_profile_report
struct Reports
{
    za::I64           frameCpu[SysCount]{};
    alloccount::Stats heapBefore{};
    za::U64           allocationsBefore = 0;  // the main thread's allocation count at the last frame collected's end
    int               allocationsFrame  = -1; // and that frame's host_framecount
    za::I64           frameViewCpu[ViewCount]{};
    double            frameGpu[SysCount]{};
    double            frameViewGpu[ViewCount]{};

    Second ring[ringSize];
    int    ringCount = 0; // filled so far
    int    ringNext  = 0;

    Sum        second;   // the current second's
    Sum        half;     // the current half second's (the panel)
    Sum        lastHalf; // the one before
    za::I64    secondStart  = 0;
    za::I64    halfStart    = 0;
    za::I64    captureStart = 0; // the CSV capture's first second's start
    za::String mapNow       = "none";

    // ---- Files ----

    // Kept open while in use (a row flushed at a time): opening and closing a file each second cost up to 2 ms, a hitch
    // of its own.
    za::String csvPath; // this capture's (empty: none)
    FILE*      csvFile = nullptr;
    za::String hitchPath; // this session's hitch log (made at the first hitch)
    FILE*      hitchFile  = nullptr;
    int        hitchLines = 0; // console lines this second (at most a few a second: the file has every one)
    int        hitchQuiet = 0; // those not printed

    int frameLogUntil = -1;


    FILE* frameLogFile = nullptr; // each vr_frame_log's lines also in profile/framelog_<date>_<time>.txt (read after a VR session)

    bool  collecting = false;
    Panel panel;
};
mem::Process<Reports> reportData;

[[nodiscard]] za::String stamp(const char* fmt)
{
    return files::timestamp(time(nullptr), fmt);
}

// A system's name as a CSV column: letters and digits, '_' for the rest.
[[nodiscard]] za::String column(const char* name)
{
    za::String c;
    for (const char* p = name; *p; ++p)
    {
        const bool alnum = (*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9');
        if (alnum)
        {
            c += *p;
        }
        else if (!c.empty() && c.back() != '_')
        {
            c += '_';
        }
    }
    while (!c.empty() && c.back() == '_')
    {
        c.popBack();
    }
    return c;
}

// ---- The CSV capture (vr_profile_csv) ----

void csvHeader(FILE* f)
{
    fprintf(f,
            "# Quake VR profile by system (vr_profile_csv), %s: a row a second; ms a frame, averaged over its "
            "frames (max: its worst frame); each system's own time, so they add up to period_ms; gpu_*: the GPU's "
            "time; counts a frame\n",
            stamp("%Y-%m-%d %H:%M:%S").cStr());
    fprintf(f,
            "time_s,clock,map,frames,fps,period_ms,period_max_ms,budget_ms,slow_frames,long_frames,hitches,busy_ms,"
            "busy_max_ms,gpu_ms,gpu_max_ms");
    for (const char* g : groupNames)
    {
        fprintf(f, ",group_%s_ms", column(g).cStr());
    }
    for (const Def& d : defs)
    {
        fprintf(f, ",%s_ms", column(d.name).cStr());
    }
    for (const Def& d : defs)
    {
        fprintf(f, ",%s_max_ms", column(d.name).cStr());
    }
    for (const Def& d : defs)
    {
        fprintf(f, ",gpu_%s_ms", column(d.name).cStr());
    }
    for (const char* v : viewNames)
    {
        fprintf(f, ",view_%s_ms,view_%s_gpu_ms", column(v).cStr(), column(v).cStr());
    }
    for (const char* c : countColumns)
    {
        fprintf(f, ",%s,%s_max", c, c);
    }
    fprintf(f, "\n");
}

void csvRow(const Second& s, double time)
{
    if (reportData.csvPath.empty())
    {
        reportData.csvPath = files::profileFile("systems_", ::time(nullptr));
        reportData.csvFile = fopen(reportData.csvPath.cStr(), "w");
        if (!reportData.csvFile)
        {
            Con_Warning("vr_profile_csv: can't write %s\n", reportData.csvPath.cStr());
            return;
        }
        csvHeader(reportData.csvFile);
        Con_Printf("vr_profile_csv: writing %s\n", reportData.csvPath.cStr());
    }
    FILE* f = reportData.csvFile;
    if (!f)
    {
        return;
    }
    const Sum&   m         = s.sum;
    const double frames    = za::max(m.frames, 1);
    const double gpuFrames = za::max(m.gpuFrames, 1);
    const double period    = m.periodSum / frames;
    fprintf(f,
            "%.2f,%s,%s,%d,%.1f,%.3f,%.2f,%.3f,%d,%d,%d,%.3f,%.2f,%.3f,%.2f",
            time,
            stamp("%H:%M:%S").cStr(),
            s.map.cStr(),
            m.frames,
            period > 0.0 ? 1000.0 / period : 0.0,
            period,
            m.periodMax,
            m.budgetMs,
            m.slowFrames,
            m.longFrames,
            m.hitches,
            m.busySum / frames,
            m.busyMax,
            m.gpuTotalSum / gpuFrames,
            m.gpuTotalMax);
    for (int g = 0; g < GroupCount; g++)
    {
        fprintf(f, ",%.3f", m.groupSum[g] / frames);
    }
    for (int i = 0; i < SysCount; i++)
    {
        fprintf(f, ",%.3f", m.cpuSum[i] / frames);
    }
    for (int i = 0; i < SysCount; i++)
    {
        fprintf(f, ",%.3f", m.cpuMax[i]);
    }
    for (int i = 0; i < SysCount; i++)
    {
        fprintf(f, ",%.3f", m.gpuSum[i] / gpuFrames);
    }
    for (int v = 0; v < ViewCount; v++)
    {
        fprintf(f, ",%.3f,%.3f", m.viewSum[v] / frames, m.gpuViewSum[v] / gpuFrames);
    }
    for (int c = 0; c < CountCount; c++)
    {
        fprintf(f, ",%.1f,%.0f", m.countSum[c] / frames, m.countMax[c]);
    }
    fprintf(f, "\n");
    fflush(f);
}

void closeCsv()
{
    if (reportData.csvFile)
    {
        fclose(reportData.csvFile);
        reportData.csvFile = nullptr;
    }
    if (!reportData.csvPath.empty())
    {
        Con_Printf("vr_profile_csv: closed %s\n", reportData.csvPath.cStr());
        reportData.csvPath.clear();
    }
}

// ---- The hitch log (vr_profile_hitch) ----

void hitch(double periodMs, double hostMs, double budget, const int counts[CountCount], const za::String& scopes)
{
    struct Part
    {
        double ms;
        int    system;
    };
    za::Vector<Part> parts;
    for (int i = 0; i < SysCount; i++)
    {
        const double ms = static_cast<double>(reportData.frameCpu[i]) / 1e6;
        if (ms >= 0.05)
        {
            parts.pushBack({ms, i});
        }
    }
    za::quickSort(parts.begin(), parts.end(), [](const Part& a, const Part& b) { return a.ms > b.ms; });

    if (reportData.hitchLines < 5)
    {
        za::String line;
        for (za::SizeT k = 0; k < parts.size() && k < 5; k++)
        {
            qvr::strings::appendf(line, "%s%s %.1f", k ? ", " : "", defs[parts[k].system].name, parts[k].ms);
        }
        Con_Printf("vr_profile: hitch %.1f ms (%.1f budgets), %s: %s\n",
                   periodMs,
                   periodMs / budget,
                   reportData.mapNow.cStr(),
                   line.cStr());
        if (!scopes.empty())
        {
            Con_Printf("  scopes: %s\n", scopes.cStr());
        }
        ++reportData.hitchLines;
    }
    else
    {
        ++reportData.hitchQuiet;
    }

    const bool created = reportData.hitchPath.empty();
    if (created)
    {
        reportData.hitchPath = files::profileFile("hitches_", ::time(nullptr));
    }
    if (!reportData.hitchFile)
    {
        reportData.hitchFile = fopen(reportData.hitchPath.cStr(), "a"); // (again after a stop: the session's one file)
    }
    FILE* f = reportData.hitchFile;
    if (!f)
    {
        return;
    }
    if (created)
    {
        fprintf(f,
                "# Quake VR hitches (vr_profile_hitch): frames over %.2f budgets, each with its systems' own time "
                "(ms), which add up to period_ms\nclock,map,period_ms,budget_ms,host_ms",
                vr_profile_hitch.value);
        for (const Def& d : defs)
        {
            fprintf(f, ",%s_ms", column(d.name).cStr());
        }
        for (const char* c : countColumns)
        {
            fprintf(f, ",%s", c);
        }
        fprintf(f, ",scopes\n");
    }
    fprintf(f, "%s,%s,%.2f,%.2f,%.2f", stamp("%H:%M:%S").cStr(), reportData.mapNow.cStr(), periodMs, budget, hostMs);
    for (int i = 0; i < SysCount; i++)
    {
        fprintf(f, ",%.3f", static_cast<double>(reportData.frameCpu[i]) / 1e6);
    }
    for (int c = 0; c < CountCount; c++)
    {
        fprintf(f, ",%d", counts[c]);
    }
    fprintf(f, ",\"%s\"\n", scopes.cStr()); // (quoted: commas in it)
    fflush(f);
}

// ---- Reading the sums ----

// The last `seconds` seconds (the ring's, and the current second's so far).
[[nodiscard]] Sum lastSeconds(double seconds, za::String& map)
{
    Sum s;
    Sum current     = reportData.second; // this second so far
    current.seconds = za::max(0.0, nowSeconds() - static_cast<double>(reportData.secondStart) / 1e9);
    merge(s, current);
    map = reportData.mapNow;
    for (int k = 0; k < reportData.ringCount && s.seconds < seconds - 0.25; k++)
    {
        const Second& r = reportData.ring[(reportData.ringNext - 1 - k + ringSize) % ringSize];
        merge(s, r.sum);
    }
    return s;
}

struct Row
{
    int    index;
    double avg;
};

// The systems of a group (or all, group -1), costliest first, down to `least` ms (or their max to 10 times that).
[[nodiscard]] za::Vector<Row> rows(const Sum& s, int group, bool gpuSide, double least)
{
    const double    frames = za::max(gpuSide ? s.gpuFrames : s.frames, 1);
    za::Vector<Row> out;
    for (int i = 0; i < SysCount; i++)
    {
        if (group >= 0 && defs[i].group != group)
        {
            continue;
        }
        const double avg = (gpuSide ? s.gpuSum[i] : s.cpuSum[i]) / frames;
        const double max = gpuSide ? s.gpuMax[i] : s.cpuMax[i];
        if (avg >= least || max >= 10.0 * least)
        {
            out.pushBack({i, avg});
        }
    }
    za::quickSort(out.begin(), out.end(), [](const Row& a, const Row& b) { return a.avg > b.avg; });
    return out;
}

void profileSystemsReport_f()
{
    if (!reportData.collecting)
    {
        Con_Printf("vr_profile_report: not collecting (vr_profile 1, vr_profile_overlay 1 or vr_profile_csv 1)\n");
        return;
    }
    const double seconds = Cmd_Argc() > 1 ? za::max(0.5, atof(Cmd_Argv(1))) : 5.0;
    za::String   map;
    const Sum    s = lastSeconds(seconds, map);
    if (s.frames == 0)
    {
        Con_Printf("vr_profile_report: no frames yet\n");
        return;
    }
    const double frames    = s.frames;
    const double gpuFrames = za::max(s.gpuFrames, 1);
    const double period    = s.periodSum / frames;
    Con_Printf(
        "vr_profile_report: %s, the last %.1f s: %d frames, %.2f ms apart (%.1f fps; worst %.2f), budget %.2f ms; "
        "%d missed a refresh, %d hitches, %d long (over 250 ms, left out)\n",
        map.cStr(),
        s.seconds,
        s.frames,
        period,
        period > 0.0 ? 1000.0 / period : 0.0,
        s.periodMax,
        s.budgetMs,
        s.slowFrames,
        s.hitches,
        s.longFrames);
    Con_Printf("%-22s %7s %7s %6s %7s %7s\n", "ms a frame", "cpu", "max", "share", "gpu", "max");
    Con_Printf("%-22s %7.3f %7.2f %5.1f%% %7.3f %7.2f\n", "frame", period, s.periodMax, 100.0, s.gpuTotalSum / gpuFrames, s.gpuTotalMax);
    double total = 0.0;
    for (int g = 0; g < GroupCount; g++)
    {
        const double avg = s.groupSum[g] / frames;
        total += avg;
        Con_Printf("%-22s %7.3f %7.2f %5.1f%% %7.3f %7.2f\n",
                   groupNames[g],
                   avg,
                   s.groupMax[g],
                   period > 0.0 ? 100.0 * avg / period : 0.0,
                   s.gpuGroupSum[g] / gpuFrames,
                   s.gpuGroupMax[g]);
        for (const Row& r : rows(s, g, false, 0.005))
        {
            char name[40];
            q_snprintf(name, sizeof(name), "  %s", defs[r.index].name);
            if (s.gpuSeen[r.index])
            {
                Con_Printf("%-22s %7.3f %7.2f %5.1f%% %7.3f %7.2f\n",
                           name,
                           r.avg,
                           s.cpuMax[r.index],
                           period > 0.0 ? 100.0 * r.avg / period : 0.0,
                           s.gpuSum[r.index] / gpuFrames,
                           s.gpuMax[r.index]);
            }
            else
            {
                Con_Printf("%-22s %7.3f %7.2f %5.1f%%\n",
                           name,
                           r.avg,
                           s.cpuMax[r.index],
                           period > 0.0 ? 100.0 * r.avg / period : 0.0);
            }
        }
        // GPU-only rows (a system with GPU time and next to no CPU time).
        for (const Row& r : rows(s, g, true, 0.005))
        {
            if (s.cpuSum[r.index] / frames < 0.005 && s.cpuMax[r.index] < 0.05)
            {
                char name[40];
                q_snprintf(name, sizeof(name), "  %s", defs[r.index].name);
                Con_Printf("%-22s %7s %7s %6s %7.3f %7.2f\n", name, "", "", "", r.avg, s.gpuMax[r.index]);
            }
        }
    }
    Con_Printf("the parts add up to %.3f ms (the frame: %.3f); CPU busy (less waiting) %.3f, worst %.2f\n",
               total,
               period,
               s.busySum / frames,
               s.busyMax);
    // (splitprof: the views drawn, the shared rest; the eyes and the window always, as before)
    Con_Printf("views:");
    for (int v = 0; v < ViewCount; v++)
    {
        if (v >= Seat1 && s.viewSum[v] <= 0.0 && s.gpuViewSum[v] <= 0.0)
        {
            continue;
        }
        Con_Printf("  %s %.3f (gpu %.3f)", viewNames[v], s.viewSum[v] / frames, s.gpuViewSum[v] / gpuFrames);
    }
    Con_Printf("\ncounts a frame (avg/max):");
    for (int c = 0; c < CountCount; c++)
    {
        Con_Printf(" %s %.0f/%.0f%s", countNames[c], s.countSum[c] / frames, s.countMax[c], c + 1 < CountCount ? "," : "\n");
    }
    if (vr_profile_gpu.value == 0.f)
    {
        Con_Printf("(no GPU times: vr_profile_gpu 0)\n");
    }
    else
    {
        Con_Printf(
            "GPU: %d frames timed, one in %d (vr_profile_gpu), %.0f timer queries each "
            "(vr_profile_gpu 0: none, the CPU's times alone)\n",
            s.gpuFrames,
            static_cast<int>(vr_profile_gpu.value),
            s.gpuQueries / gpuFrames);
    }
    if (vr_profile_detail.value < 2.f)
    {
        Con_Printf("(traces and builtins are timed as their callers' time: vr_profile_detail 2 times them apart)\n");
    }
}

// ---- The panel ----

constexpr float barCells  = 12.f; // the bar's track: the frame budget
constexpr int   barColumn = 29;   // after "%-16.16s %5.2f %5.2f "

// A table row with its bar: a system's average (the bar), its worst frame.
void panelRow(za::Vector<za::String>& lines, const char* name, double avg, double max, double budget, glm::vec4 color, bool waiting)
{
    za::String l;
    qvr::strings::appendf(l, "%-16.16s %5.2f %5.2f ", name, avg, max);
    l.resize(l.size() + static_cast<za::SizeT>(barCells) + 1, ' ');
    const float cells = static_cast<float>(avg / budget) * barCells;
    if (avg > budget && !waiting)
    {
        color = glm::vec4{1.f, 0.3f, 0.25f, 0.9f}; // work over the whole budget by itself
    }
    reportData.panel.bars.pushBack({static_cast<int>(lines.size()), static_cast<float>(barColumn), cells, barCells, color});
    lines.pushBack(ZA_MOVE(l));
}

void buildPanel()
{
    Sum s;
    merge(s, reportData.lastHalf);
    merge(s, reportData.half);
    reportData.panel.text.clear();
    reportData.panel.bars.clear();
    if (s.frames == 0)
    {
        return;
    }
    const double           frames    = s.frames;
    const double           gpuFrames = za::max(s.gpuFrames, 1);
    const double           period    = s.periodSum / frames;
    const double           budget    = s.budgetMs > 0.0 ? s.budgetMs : 1000.0 / 90.0;
    za::Vector<za::String> lines;
    za::String             l;
    qvr::strings::appendf(l,
                          "PROFILE %-12.12s %5.1f fps %6.2f ms, worst %6.2f",
                          reportData.mapNow.cStr(),
                          period > 0.0 ? 1000.0 / period : 0.0,
                          period,
                          s.periodMax);
    lines.pushBack(l);
    l.clear();
    qvr::strings::appendf(l, "budget %5.2f   CPU busy %5.2f   GPU %5.2f", budget, s.busySum / frames, s.gpuTotalSum / gpuFrames);
    lines.pushBack(l);
    l.clear();
    for (int g = 0; g < GroupCount; g++)
    {
        qvr::strings::appendf(l, "%s%s %.2f", g ? "  " : "", groupShort[g], s.groupSum[g] / frames);
    }
    lines.pushBack(l);
    lines.emplaceBack("CPU               avg   max  (bar: the budget)");
    constexpr glm::vec4 cpuColor{0.45f, 0.8f, 1.f, 0.85f}, waitColor{0.55f, 0.55f, 0.6f, 0.7f},
        gpuColor{1.f, 0.72f, 0.3f, 0.85f};
    int shown = 0;
    for (const Row& r : rows(s, -1, false, 0.01))
    {
        if (++shown > 13)
        {
            break;
        }
        const bool waiting = defs[r.index].group == Waiting;
        panelRow(lines, defs[r.index].name, r.avg, s.cpuMax[r.index], budget, waiting ? waitColor : cpuColor, waiting);
    }
    lines.emplaceBack("GPU               avg   max");
    shown = 0;
    for (const Row& r : rows(s, -1, true, 0.01))
    {
        if (++shown > 7)
        {
            break;
        }
        panelRow(lines, defs[r.index].name, r.avg, s.gpuMax[r.index], budget, gpuColor, false);
    }
    l.clear();
    qvr::strings::appendf(l,
                          "traces %.0f  draw calls %.0f  models %.0f",
                          s.countSum[Traces] / frames,
                          s.countSum[DrawCalls] / frames,
                          s.countSum[AliasDrawn] / frames);
    lines.pushBack(l);
    l.clear();
    qvr::strings::appendf(l,
                          "box3d %.0f (%.0f awake, %.0f contacts)  edicts %.0f",
                          s.countSum[Box3dBodies] / frames,
                          s.countSum[Box3dAwake] / frames,
                          s.countSum[Box3dContacts] / frames,
                          s.countSum[Edicts] / frames);
    lines.pushBack(l);
    if (s.hitches || s.slowFrames)
    {
        l.clear();
        qvr::strings::appendf(l, "hitches %d  missed refreshes %d", s.hitches, s.slowFrames);
        lines.pushBack(l);
    }

    // The lines are drawn centred: padded to one width, they line up.
    za::SizeT width = 0;
    for (const za::String& line : lines)
    {
        width = za::max(width, line.size());
    }
    for (const za::String& line : lines)
    {
        reportData.panel.text += line;
        reportData.panel.text.resize(reportData.panel.text.size() + (width - line.size()), ' ');
        reportData.panel.text += '\n';
    }
}

// ---- Commands ----

void csvToggle_f()
{
    Cvar_SetValueQuick(&vr_profile_csv, vr_profile_csv.value != 0.f ? 0.f : 1.f);
    Con_Printf("vr_profile_csv %s\n",
               vr_profile_csv.value != 0.f ? "on: a row a second into quakevr/profile/systems_*.csv" : "off");
}

} // namespace

void classify(const char* name, int parentSystem, int parentView, int& system, int& view)
{
    system = parentSystem;
    for (int i = 0; i < SysCount; i++)
    {
        if (defs[i].scopes[0] && inList(defs[i].scopes, name))
        {
            system = i;
            break;
        }
    }
    view = parentView;
    if (ZA_STRCMP(name, "eye L") == 0)
    {
        view = EyeL;
    }
    else if (ZA_STRCMP(name, "eye R") == 0)
    {
        view = EyeR;
    }
    else if (inList("mirror|spectator|window view", name))
    {
        view = Window;
    }
    else
    {
        for (int v = Seat1; v <= Seat4; v++)
        {
            if (ZA_STRCMP(name, viewNames[v]) == 0)
            {
                view = v;
            }
        }
    }
}

int rootSystem()
{
    return Other;
}

int rootView()
{
    return Shared;
}

int eyeView(int eye)
{
    return eye ? EyeR : EyeL;
}

void cpu(int system, int view, za::I64 ns)
{
    reportData.frameCpu[system] += ns;
    reportData.frameViewCpu[view] += ns;
}

void gpu(int system, int view, double ms)
{
    reportData.frameGpu[system] += ms;
    reportData.frameViewGpu[view] += ms;
}

// vr_frame_log: the frames logged (to host_framecount), the GPU's lagging a few frames behind.
constexpr int frameLogGpuLag = 4;
bool          frameLogOn()
{
    return host_framecount <= reportData.frameLogUntil;
}

void frameLogLine(const char* text)
{
    // (the console's own line is cut short: a print is at most 1024 characters. The file has it whole.)
    Con_Printf("%.700s%s", text, strlen(text) > 700 ? "...\n" : "");
    if (!reportData.frameLogFile)
    {
        const za::String path   = files::profileFile("framelog_", ::time(nullptr));
        reportData.frameLogFile = fopen(path.cStr(), "a");
        Con_Printf("vr_frame_log: %s\n", path.cStr());
    }
    if (reportData.frameLogFile)
    {
        fputs(text, reportData.frameLogFile);
        fflush(reportData.frameLogFile);
    }
}

void frameLog_f()
{
    reportData.frameLogUntil = host_framecount + (Cmd_Argc() > 1 ? za::max(1, atoi(Cmd_Argv(1))) : 30);
    if (reportData.frameLogFile)
    {
        fclose(reportData.frameLogFile); // (a new file for each)
        reportData.frameLogFile = nullptr;
    }
}

// A GPU frame's line (vr_frame_log): its total and its four largest systems.
void frameLogGpu(double total)
{
    if (host_framecount > reportData.frameLogUntil + frameLogGpuLag)
    {
        return;
    }
    int top[4] = {-1, -1, -1, -1};
    for (int i = 0; i < SysCount; i++)
    {
        for (int k = 0; k < 4; k++)
        {
            if (top[k] < 0 || reportData.frameGpu[i] > reportData.frameGpu[top[k]])
            {
                for (int j = 3; j > k; j--)
                {
                    top[j] = top[j - 1];
                }
                top[k] = i;
                break;
            }
        }
    }
    za::String line;
    for (const int i : top)
    {
        if (i >= 0 && reportData.frameGpu[i] >= 0.01)
        {
            qvr::strings::appendf(line, ", %s %.2f", defs[i].name, reportData.frameGpu[i]);
        }
    }
    for (int i = 0; i < SysCount; i++)
    {
        if (!ZA_STRCMP(defs[i].name, "particles"))
        {
            qvr::strings::appendf(line,
                                  " (particles %.2f)",
                                  reportData.frameGpu[i]); // (always: the system these lines were made for)
        }
    }
    frameLogLine(va("framelog: %d gpu %.2f ms%s\n", host_framecount, total, line.cStr()));
}

void gpuFrameDone(int queries)
{
    double total = 0.0;
    double groups[GroupCount]{};
    for (int i = 0; i < SysCount; i++)
    {
        total += reportData.frameGpu[i];
        groups[defs[i].group] += reportData.frameGpu[i];
    }
    frameLogGpu(total);
    for (Sum* s : {&reportData.second, &reportData.half})
    {
        ++s->gpuFrames;
        s->gpuQueries += queries;
        addMax(s->gpuTotalSum, s->gpuTotalMax, total);
        for (int i = 0; i < SysCount; i++)
        {
            if (reportData.frameGpu[i] != 0.0)
            {
                addMax(s->gpuSum[i], s->gpuMax[i], reportData.frameGpu[i]);
                s->gpuSeen[i] = true;
            }
        }
        for (int g = 0; g < GroupCount; g++)
        {
            addMax(s->gpuGroupSum[g], s->gpuGroupMax[g], groups[g]);
        }
        for (int v = 0; v < ViewCount; v++)
        {
            addMax(s->gpuViewSum[v], s->gpuViewMax[v], reportData.frameViewGpu[v]);
        }
    }
    za::fill(reportData.frameGpu, 0.0);
    za::fill(reportData.frameViewGpu, 0.0);
}

void profilerTime(za::I64 ns)
{
    cpu(Profiler, Shared, ns);
    cpu(Other, Shared, -ns);
}

double hitchMs(double budget)
{
    return vr_profile_hitch.value > 0.f ? vr_profile_hitch.value * budget : 0.0;
}

void frameEnd(za::I64           now,
              za::I64           periodNs,
              za::I64           hostNs,
              const Counts&     counts,
              double            longMs,
              const char*       map,
              const za::String& scopes,
              za::I64           threadNs)
{
    reportData.mapNow = map;
    // The frame's own time (the root scope's), and the idle time after it.
    cpu(Other, Shared, hostNs);
    cpu(FrameCap, Shared, za::max<za::I64>(0, periodNs - hostNs));

    int n[CountCount]{counts.traces, counts.hullChecks, counts.drawCalls, counts.aliasDrawn, 0, 0, 0, 0, 0};
    n[Box3dBodies]   = counts.bodies;
    n[Box3dAwake]    = counts.awake;
    n[Box3dContacts] = counts.contacts;
    n[Edicts]        = counts.edicts;
    // The main thread's C++ allocations since the last frame's end (vr_alloccount.cpp); none counted for the first
    // frame collected (its delta would span the frames before).
    const za::U64 allocationsNow = alloccount::thisThread();
    n[Allocations]               = reportData.allocationsFrame == host_framecount - 1
                                       ? static_cast<int>(allocationsNow - reportData.allocationsBefore)
                                       : 0;
    const auto heapNow           = alloccount::statsThisThread();
    if (reportData.allocationsFrame == host_framecount - 1)
    {
        const auto delta = [&](alloccount::Kind k)
        {
            const int i = static_cast<int>(k);
            return heapNow.calls[i] - reportData.heapBefore.calls[i];
        };
        n[CppDeletes] = static_cast<int>(delta(alloccount::Kind::Delete));
        n[HeapAllocs] = static_cast<int>(
            delta(alloccount::Kind::Malloc) + delta(alloccount::Kind::Calloc) + delta(alloccount::Kind::Realloc));
        n[HeapFrees]      = static_cast<int>(delta(alloccount::Kind::Free));
        n[HeapRequestKiB] = static_cast<int>((heapNow.requestedBytes - reportData.heapBefore.requestedBytes) / 1024);
    }
    reportData.heapBefore        = heapNow;
    reportData.allocationsBefore = allocationsNow;
    reportData.allocationsFrame  = host_framecount;

    const double period = static_cast<double>(periodNs) / 1e6;
    const double budget = counts.budget;
    // The frame rate cap's sleep (host_maxfps's, after _Host_Frame: the flat screen's and the mock's; the headset's frames
    // are paced by the runtime, in the frame) is left out: Windows' timer oversleeping it is not the game's doing.
    const double host    = static_cast<double>(hostNs) / 1e6;
    const bool   isHitch = vr_profile_hitch.value > 0.f && host > vr_profile_hitch.value * budget;
    if (frameLogOn())
    {
        za::String line;
        strings::appendf(line, "framelog: %d cpu %.2f ms", host_framecount, host);
        if (threadNs >= 0)
        {
            strings::appendf(line, ", its own %.2f", static_cast<double>(threadNs) / 1e6);
        }
        line += ": ";
        line += scopes.empty() ? za::String{"-"} : scopes;
        line += "\n";
        frameLogLine(line.cStr());
    }
    if (isHitch)
    {
        hitch(period, host, budget, n, scopes);
    }

    const bool keep = period <= longMs;
    double     groups[GroupCount]{};
    for (int i = 0; i < SysCount; i++)
    {
        groups[defs[i].group] += static_cast<double>(reportData.frameCpu[i]) / 1e6;
    }
    for (Sum* s : {&reportData.second, &reportData.half})
    {
        s->budgetMs = budget;
        s->hitches += isHitch ? 1 : 0;
        if (!keep)
        {
            ++s->longFrames;
            continue;
        }
        ++s->frames;
        s->slowFrames += period > 1.25 * budget ? 1 : 0;
        addMax(s->periodSum, s->periodMax, period);
        addMax(s->busySum, s->busyMax, period - groups[Waiting]);
        for (int i = 0; i < SysCount; i++)
        {
            addMax(s->cpuSum[i], s->cpuMax[i], static_cast<double>(reportData.frameCpu[i]) / 1e6);
        }
        for (int g = 0; g < GroupCount; g++)
        {
            addMax(s->groupSum[g], s->groupMax[g], groups[g]);
        }
        for (int v = 0; v < ViewCount; v++)
        {
            addMax(s->viewSum[v], s->viewMax[v], static_cast<double>(reportData.frameViewCpu[v]) / 1e6);
        }
        for (int c = 0; c < CountCount; c++)
        {
            addMax(s->countSum[c], s->countMax[c], n[c]);
        }
    }
    za::fill(reportData.frameCpu, za::I64{0});
    za::fill(reportData.frameViewCpu, za::I64{0});

    // A second's end: into the ring (and a row of the CSV).
    if (now - reportData.secondStart >= 1'000'000'000)
    {
        reportData.second.seconds = static_cast<double>(now - reportData.secondStart) / 1e9;
        Second& r                 = reportData.ring[reportData.ringNext];
        r.sum                     = reportData.second;
        r.map                     = reportData.mapNow;
        if (vr_profile_csv.value != 0.f)
        {
            if (reportData.csvPath.empty())
            {
                reportData.captureStart = reportData.secondStart; // a new capture: its time from this second's start
            }
            csvRow(r, static_cast<double>(now - reportData.captureStart) / 1e9);
        }
        else
        {
            closeCsv();
        }
        reportData.ringNext    = (reportData.ringNext + 1) % ringSize;
        reportData.ringCount   = za::min(reportData.ringCount + 1, ringSize);
        reportData.second      = Sum{};
        reportData.secondStart = now;
        if (reportData.hitchQuiet)
        {
            Con_Printf("vr_profile: %d more hitches (in %s)\n", reportData.hitchQuiet, reportData.hitchPath.cStr());
        }
        reportData.hitchLines = reportData.hitchQuiet = 0;
    }
    // Half a second's end: the panel's text.
    if (now - reportData.halfStart >= 500'000'000)
    {
        reportData.half.seconds = static_cast<double>(now - reportData.halfStart) / 1e9;
        if (vr_profile_overlay.value != 0.f || vr_profile.value >= 2.f)
        {
            buildPanel();
        }
        reportData.lastHalf  = reportData.half;
        reportData.half      = Sum{};
        reportData.halfStart = now;
    }
}

void start(za::I64 now)
{
    reportData.collecting = true;
    reportData.second = reportData.half = reportData.lastHalf = Sum{};
    reportData.secondStart = reportData.halfStart = now;
    reportData.ringCount = reportData.ringNext = 0;
    za::fill(reportData.frameCpu, za::I64{0});
    za::fill(reportData.frameViewCpu, za::I64{0});
    za::fill(reportData.frameGpu, 0.0);
    za::fill(reportData.frameViewGpu, 0.0);
    reportData.panel.text.clear();
    reportData.panel.bars.clear();
    ++reportData.panel.generation;
}

void stop()
{
    reportData.collecting = false;
    closeCsv();
    if (reportData.hitchFile)
    {
        fclose(reportData.hitchFile);
        reportData.hitchFile = nullptr;
    }
    reportData.panel.text.clear();
    reportData.panel.bars.clear();
}

void init()
{
    Cmd_AddCommand("vr_profile_report", profileSystemsReport_f);
    Cmd_AddCommand("vr_profile_csv_toggle", csvToggle_f);
    Cmd_AddCommand("vr_frame_log", frameLog_f);
}

const Panel& latestPanel()
{
    return reportData.panel;
}
} // namespace qvr::profile::systems
