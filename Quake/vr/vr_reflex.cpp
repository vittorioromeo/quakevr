// vr_reflex.cpp -- NVIDIA Reflex + Boost in flat-screen play (vr_reflex.hpp; docs/vr-port/TEMPORAL.md 9a.2).

#include "vr_reflex.hpp"
#include "vr_d3dbridge.hpp"
#include "vr_dlssfg.hpp"
#include "vr_flathdr.hpp"

#if defined(_WIN32) && !defined(__ANDROID__)
    #include "q_windows.h"
    #include "external/nvapi/nvapi_reflex.h"
    #define QVR_REFLEX 1
#endif

#include "q_defs.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "sys.h"
#include "vr_testkit.hpp"
#include "vr_flatplay.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_n.hpp"

#include <string.h>
#include <stdlib.h>

namespace qvr::reflex
{

namespace
{

constexpr const char* kNoNvapi     = "nvapi64.dll not found (it comes with the NVIDIA driver).";
constexpr const char* kNvapiFailed = "NVAPI failed to start (update the NVIDIA driver).";

struct Latency
{
    int    frames       = 0; // reports with every time set
    double simToPresent = 0; // ms, averaged
    double simToGpuEnd  = 0; // ms (PC latency without an LDAT: the simulation's start to the GPU's end)
    double gpuRender    = 0; // ms, the GPU's active time
};

struct ReflexTest
{
    int      left       = 0; // frames to go (0: no test)
    int      total      = 0;
    unsigned firstFrame = 0;
};

struct Reflex
{
#ifdef QVR_REFLEX
    HMODULE                   dll            = nullptr;
    nvapi::SetSleepModeFn     setSleepMode   = nullptr;
    nvapi::GetSleepStatusFn   getSleepStatus = nullptr;
    nvapi::SleepFn            sleep          = nullptr;
    nvapi::SetLatencyMarkerFn setMarker      = nullptr;
    nvapi::GetLatencyFn       getLatency     = nullptr;
#endif
    bool        loaded          = false;
    const char* loadWhy         = nullptr;
    char        refused[128]    = {}; // the driver refused the sleep mode
    int         appliedMode     = 0;  // the sleep mode set: 0 off, 1 on, 2 on + boost
    unsigned    appliedInterval = 0;
    double      interval        = 0.0; // the frame cap's interval (Host_GetFrameInterval; 0: none)
    unsigned    frameId         = 0;
    bool        frameOpen       = false; // this frame slept and marks
    unsigned    markersOk       = 0;
    unsigned    markersFailed   = 0;
    unsigned    sleeps          = 0;
    double      sleepSeconds    = 0.0; // the sleeps' total wall time (vr_dlssfg_bench)
    double      frameStart      = 0.0; // when this frame began, after the sleep (vr_dlssfg_bench's lag)
    double      statsTime       = -1.0;
    char        status[160]     = {};
    ReflexTest  test;
};
Reflex rx; // seat-shared: the one window's present and the driver's sleep mode

[[nodiscard]] int force()
{
    return static_cast<int>(vr_nvidia_force_unavailable.value);
}

#ifdef QVR_REFLEX
void load()
{
    if (rx.loaded || rx.loadWhy)
    {
        return;
    }
    rx.dll = LoadLibraryA("nvapi64.dll");
    const auto query = rx.dll ? reinterpret_cast<nvapi::QueryInterfaceFn>(GetProcAddress(rx.dll, "nvapi_QueryInterface"))
                              : nullptr;
    if (!query)
    {
        rx.loadWhy = kNoNvapi;
        return;
    }
    const auto initialize = reinterpret_cast<nvapi::InitializeFn>(query(nvapi::kInitialize));
    rx.setSleepMode       = reinterpret_cast<nvapi::SetSleepModeFn>(query(nvapi::kD3DSetSleepMode));
    rx.getSleepStatus     = reinterpret_cast<nvapi::GetSleepStatusFn>(query(nvapi::kD3DGetSleepStatus));
    rx.sleep              = reinterpret_cast<nvapi::SleepFn>(query(nvapi::kD3DSleep));
    rx.setMarker          = reinterpret_cast<nvapi::SetLatencyMarkerFn>(query(nvapi::kD3DSetLatencyMarker));
    rx.getLatency         = reinterpret_cast<nvapi::GetLatencyFn>(query(nvapi::kD3DGetLatency));
    if (!initialize || initialize() != nvapi::kOk || !rx.setSleepMode || !rx.sleep || !rx.setMarker || !rx.getLatency)
    {
        rx.loadWhy = kNvapiFailed;
        return;
    }
    rx.loaded = true;
}
#endif

// Why not (before the bridge starts: the cheap checks; after, its failure too).
[[nodiscard]] const char* reason()
{
    if (force() == 3)
    {
        return kNoNvapi;
    }
    if (force() == 4)
    {
        return kNvapiFailed;
    }
    if (const char* why = d3dbridge::probe())
    {
        return why;
    }
#ifdef QVR_REFLEX
    load();
#else
    rx.loadWhy = "Windows only.";
#endif
    if (rx.loadWhy)
    {
        return rx.loadWhy;
    }
    if (const char* why = d3dbridge::failure())
    {
        return why;
    }
    return rx.refused[0] ? rx.refused : nullptr;
}

// (-flatscreenmode, no headset: never the VR game's window; frame generation forces it on)
[[nodiscard]] bool wanted()
{
    return (vr_flat_reflex.value >= 1.f || vr_flat_dlss_fg.value >= 1.f) && flatplay::active() &&
           (vr_flat_reflex.value >= 1.f || dlssfg::wanted());
}

[[nodiscard]] int wantedMode()
{
    return wanted() ? (vr_flat_reflex.value >= 2.f ? 2 : 1) : 0;
}

#ifdef QVR_REFLEX
// The sleep mode as the setting and the frame cap want it (off: once, when it was on).
void applySleepMode()
{
    const int mode = wantedMode();
    // (with frame generation no limit here: the main loop's own wait caps the real frames (VR_ReflexPaces). The
    // driver's limit counts the present thread's presents, generated ones included, and held them unevenly: the cap x
    // the multiplier gave 25 real frames a second at 120, the cap / the multiplier 180 at 120 and 99 at 200; fgperf
    // 2026-12-01, TEMPORAL.md 9b.5.)
    const unsigned interval = rx.interval > 0.0 && dlssfg::multiplier() == 1 ? static_cast<unsigned>(1e6 * rx.interval) : 0u;
    if (mode == rx.appliedMode && (mode == 0 || interval == rx.appliedInterval))
    {
        return;
    }
    nvapi::SleepModeParams p = {};
    p.version                = nvapi::version<nvapi::SleepModeParams>(1);
    p.lowLatencyMode         = mode >= 1 ? 1 : 0;
    p.lowLatencyBoost        = mode >= 2 ? 1 : 0;
    p.minimumIntervalUs      = mode >= 1 ? interval : 0u;
    p.useMarkersToOptimize   = 0;
    const nvapi::Status s    = rx.setSleepMode(d3dbridge::device(), &p);
    if (s != nvapi::kOk && mode != 0)
    {
        q_snprintf(rx.refused,
                   sizeof(rx.refused),
                   "The driver refused Reflex (NvAPI_D3D_SetSleepMode: %d).",
                   static_cast<int>(s));
        Con_Printf("reflex: %s\n", rx.refused);
    }
    rx.appliedMode     = mode;
    rx.appliedInterval = interval;
    Con_DPrintf("reflex: sleep mode %s%s, limit %u us\n", mode ? "on" : "off", mode == 2 ? " + boost" : "", interval);
}

void mark(int marker)
{
    if (!rx.frameOpen)
    {
        return;
    }
    nvapi::MarkerParams p = {};
    p.version             = nvapi::version<nvapi::MarkerParams>(1);
    p.frameID             = rx.frameId;
    p.markerType          = marker;
    if (rx.setMarker(d3dbridge::device(), &p) == nvapi::kOk)
    {
        rx.markersOk++;
    }
    else
    {
        rx.markersFailed++;
    }
}

[[nodiscard]] Latency latency(unsigned sinceFrame)
{
    Latency out;
    if (!d3dbridge::device())
    {
        return out;
    }
    // (15 KB: a file-scope struct would do as well; it is filled at most a few times a second)
    nvapi::LatencyResultParams* p = static_cast<nvapi::LatencyResultParams*>(calloc(1, sizeof(nvapi::LatencyResultParams)));
    if (!p)
    {
        return out;
    }
    p->version = nvapi::version<nvapi::LatencyResultParams>(1);
    if (rx.getLatency(d3dbridge::device(), p) == nvapi::kOk)
    {
        for (const nvapi::LatencyResultParams::FrameReport& r : p->frameReport)
        {
            if (r.frameID < sinceFrame || r.frameID == 0 || r.simStartTime == 0 || r.presentEndTime < r.simStartTime ||
                r.gpuRenderEndTime < r.simStartTime)
            {
                continue;
            }
            out.frames++;
            out.simToPresent += static_cast<double>(r.presentEndTime - r.simStartTime);
            out.simToGpuEnd += static_cast<double>(r.gpuRenderEndTime - r.simStartTime);
            out.gpuRender += static_cast<double>(r.gpuActiveRenderTimeUs);
        }
    }
    free(p);
    if (out.frames)
    {
        out.simToPresent /= 1000.0 * out.frames;
        out.simToGpuEnd /= 1000.0 * out.frames;
        out.gpuRender /= 1000.0 * out.frames;
    }
    return out;
}

[[nodiscard]] bool sleepModeReadsBack()
{
    if (!rx.getSleepStatus)
    {
        return false;
    }
    nvapi::SleepStatusParams p = {};
    p.version                  = nvapi::version<nvapi::SleepStatusParams>(1);
    return rx.getSleepStatus(d3dbridge::device(), &p) == nvapi::kOk && p.lowLatencyMode;
}
#else
void mark(int)
{
}
[[nodiscard]] Latency latency(unsigned)
{
    return {};
}
[[nodiscard]] bool sleepModeReadsBack()
{
    return false;
}
#endif

// vr_reflex_test's verdict (its last frame): with a forced reason, Reflex off for that reason and the window still on
// GL's present; else Reflex on, the driver's sleep mode read back, the markers taken, the latency reports carrying our
// frames, and the bridge's image GL's.
void finishTest()
{
    testkit::Tally t;
    if (force() > 0)
    {
        const char* why = reason();
        Con_Printf("reflex_test: forced %d: %s, bridge %s\n",
                   force(),
                   why ? why : "(no reason)",
                   d3dbridge::running() ? "running" : "not started");
        t.check(!active() && why && !d3dbridge::running(), "reflex_test", "on, or no reason, or the bridge started");
        // each forced reason in turn: off, its own reason (the menu row's help)
        const float       was        = vr_nvidia_force_unavailable.value;
        const char* const expected[] = {"Not an NVIDIA", "GL_EXT_memory_object_win32", "nvapi64.dll", "NVAPI failed"};
        for (int k = 1; k <= 4; k++)
        {
            Cvar_SetValueQuick(&vr_nvidia_force_unavailable, static_cast<float>(k));
            const char* r = reason();
            Con_Printf("reflex_test: forced %d: %s\n", k, r ? r : "(none)");
            t.check(!active() && r && strstr(r, expected[k - 1]), "reflex_test", "a forced reason not reported");
        }
        Cvar_SetValueQuick(&vr_nvidia_force_unavailable, was);
    }
    else
    {
        const Latency l  = latency(rx.test.firstFrame);
        const bool    on = active() && sleepModeReadsBack();
        Con_Printf(
            "reflex: %d frames reported, sim-to-present %.2f ms, sim-to-gpu-end %.2f ms, gpu render %.2f ms, "
            "markers %u ok %u failed, sleeps %u, presents %u, mode %d\n",
            l.frames,
            l.simToPresent,
            l.simToGpuEnd,
            l.gpuRender,
            rx.markersOk,
            rx.markersFailed,
            rx.sleeps,
            d3dbridge::presents(),
            rx.appliedMode);
        if (!on)
        {
            const char* why = reason();
            Con_Printf("reflex_test: not on (%s)\n", why ? why : "sleep mode not read back");
        }
        t.check(on, "reflex_test", "the sleep mode not on");
        t.check(rx.markersOk > 0 && rx.markersFailed == 0, "reflex_test", "markers failed or none");
        t.check(l.frames > 0 && l.simToPresent > 0.0 && l.simToPresent < 1000.0, "reflex_test", "no plausible latency reports");
        t.check(d3dbridge::checked() && d3dbridge::differing() == 0,
                "reflex_test",
                "the presented image isn't GL's (or not checked)");
    }
    t.verdict("reflex_test");
}

void testFrame()
{
    if (rx.test.left <= 0)
    {
        return;
    }
    rx.test.left--;
    if (rx.test.left == 2)
    {
        d3dbridge::requestCheck(); // (the next present compares)
    }
    if (rx.test.left == 0)
    {
        finishTest();
    }
}

} // namespace

const char* unavailableReason()
{
    return reason();
}

bool active()
{
    return wanted() && !reason() && d3dbridge::running();
}

const char* statusLine()
{
    const char* why = reason();
    if (why)
    {
        q_snprintf(rx.status, sizeof(rx.status), "Reflex: unavailable: %s", why);
        return rx.status;
    }
    if (!active())
    {
        return "Reflex: off";
    }
    const double now = Sys_DoubleTime();
    if (now - rx.statsTime > 0.25 || rx.statsTime < 0.0)
    {
        rx.statsTime      = now;
        const Latency l   = latency(0);
        const int     fgx = dlssfg::multiplier();
        q_snprintf(rx.status,
                   sizeof(rx.status),
                   "Reflex: %s, latency %.1f ms (to present %.1f), GPU %.1f ms%s",
                   rx.appliedMode == 2 ? "on + boost" : "on",
                   l.simToGpuEnd,
                   l.simToPresent,
                   l.gpuRender,
                   fgx > 1 ? (fgx == 2   ? ", Frame Generation 2x"
                              : fgx == 3 ? ", Frame Generation 3x"
                                         : ", Frame Generation 4x")
                           : "");
    }
    return rx.status;
}

double gpuRenderMs()
{
    return active() ? latency(0).gpuRender : 0.0;
}

double sleepSeconds()
{
    return rx.sleepSeconds;
}

double frameStart()
{
    return rx.frameStart;
}

void registerCommands()
{
    Cmd_AddCommand("vr_reflex_stats", [] { Con_Printf("%s\n", statusLine()); });
    // vr_reflex_test <frames>: runs that many frames as they are, then prints the verdict line (see finishTest)
    Cmd_AddCommand("vr_reflex_test",
                   []
    {
        rx.test.total      = Cmd_Argc() > 1 ? q_max(8, atoi(Cmd_Argv(1))) : 120;
        rx.test.left       = rx.test.total;
        rx.test.firstFrame = rx.frameId + 1;
        rx.markersOk       = 0;
        rx.markersFailed   = 0;
        rx.sleeps          = 0;
        Con_Printf("reflex_test: %d frames, vr_flat_reflex %g, forced %d\n", rx.test.total, vr_flat_reflex.value, force());
    });
    d3dbridge::registerCommands();
    dlssfg::registerCommands();
}

} // namespace qvr::reflex

using namespace qvr;

// Host_GetFrameInterval: the frame cap's interval; nonzero while Reflex paces the frames itself (its sleep mode's
// minimum interval), the main loop's own wait off then.
extern "C" int VR_ReflexPaces(double interval)
{
    reflex::rx.interval = interval;
    return reflex::active() && qvr::dlssfg::multiplier() == 1 ? 1 : 0; // (frame generation: the loop's wait, applySleepMode)
}

// _Host_Frame's top, before the input: Reflex's sleep (it waits so that the frame's input is read as late as the GPU
// allows) and the simulation's start.
extern "C" void VR_ReflexFrameBegin(void)
{
    reflex::testFrame();
    reflex::rx.frameOpen = false;
#ifdef QVR_REFLEX
    if (!d3dbridge::running() || reflex::reason())
    {
        return;
    }
    reflex::applySleepMode();
    if (!reflex::active())
    {
        return;
    }
    reflex::rx.frameId++;
    const double sleepStart = Sys_DoubleTime();
    if (reflex::rx.sleep(d3dbridge::device()) == nvapi::kOk)
    {
        reflex::rx.sleeps++;
    }
    reflex::rx.frameStart = Sys_DoubleTime();
    reflex::rx.sleepSeconds += reflex::rx.frameStart - sleepStart;
    reflex::rx.frameOpen = true;
    reflex::mark(nvapi::kSimulationStart);
#endif
}

// The frame's latency markers (NV_LATENCY_MARKER_TYPE: 1 the simulation's end, 2 the render submission's start, 6 the
// input sample); the present's own are VR_ReflexPresent's.
extern "C" void VR_ReflexMark(int marker)
{
    reflex::mark(marker);
}

// GL_EndRendering, VID_LoadingSwap: the window's present through the D3D12 bridge (started the first time Reflex is
// wanted; once started it presents to the session's end). 0: not presented (GL's own present then).
namespace
{
[[nodiscard]] int reflexPresent(int interval)
{
    d3dbridge::setHdr(flathdr::wantsBridge()); // (flathdr: scRGB while HDR output is on; the swapchain follows)
    if (!d3dbridge::running())
    {
        (void)d3dbridge::letGo(); // (splitfix: failed with the window held: GL's present below shows it again)
        const bool reflexWanted = reflex::wanted() && !reflex::reason();
        if ((!reflexWanted && !flathdr::wantsBridge()) || !d3dbridge::start())
        {
            return 0;
        }
    }
#ifdef QVR_REFLEX
    reflex::mark(nvapi::kRenderSubmitEnd);
    reflex::mark(nvapi::kPresentStart);
#endif
    // (frame generation: the generated frames and the real one to the present thread; else the frame as it is)
    const bool ok = dlssfg::present(interval) || d3dbridge::present(interval);
#ifdef QVR_REFLEX
    reflex::mark(nvapi::kPresentEnd);
#endif
    reflex::rx.frameOpen = false;
    return ok ? 1 : 0;
}
} // namespace

extern "C" int VR_ReflexPresent(int interval)
{
    const double start     = Sys_DoubleTime();
    const int    presented = reflexPresent(interval);
    dlssfg::benchPresent(Sys_DoubleTime() - start);
    return presented;
}
