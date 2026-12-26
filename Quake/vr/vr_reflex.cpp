// vr_reflex.cpp -- NVIDIA Reflex + Boost in flat-screen play (vr_reflex.hpp; docs/vr-port/TEMPORAL.md 9a.2).

#include "vr_reflex.hpp"
#include "vk/vk_reflex.h"
#include "vr_dlssfg.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"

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

struct Latency
{
    int    frames       = 0; // reports with every time set
    double simToPresent = 0; // ms, averaged
    double simToGpuEnd  = 0; // ms (PC latency without an LDAT: the simulation's start to the GPU's end)
    double gpuRender    = 0; // ms, the GPU's active time
};

struct ReflexTest
{
    int               left       = 0; // frames to go (0: no test)
    int               total      = 0;
    uint64_t          firstFrame = 0;
    int               width = 0, height = 0;
    bool              watched = false;
    za::Vector<float> source;
};

struct Reflex
{
    int        appliedMode     = 0; // the sleep mode set: 0 off, 1 on, 2 on + boost
    unsigned   appliedInterval = 0;
    double     interval        = 0.0; // the frame cap's interval (Host_GetFrameInterval; 0: none)
    uint64_t   frameId         = 0;
    bool       frameOpen       = false; // this frame slept and marks
    unsigned   markersOk       = 0;
    unsigned   markersFailed   = 0;
    unsigned   sleeps          = 0;
    double     sleepSeconds    = 0.0; // the sleeps' total wall time (vr_dlssfg_bench)
    double     frameStart      = 0.0; // when this frame began, after the sleep (vr_dlssfg_bench's lag)
    double     statsTime       = -1.0;
    char       status[160]     = {};
    ReflexTest test;
};
Reflex rx; // seat-shared: the one window's present and the driver's sleep mode

[[nodiscard]] int force()
{
    return static_cast<int>(vr_nvidia_force_unavailable.value);
}

[[nodiscard]] const char* reason()
{
    switch (force())
    {
        case 1:
            return "Not an NVIDIA GPU.";
        case 2:
            return "VK_KHR_present_id unavailable.";
        case 3:
            return "VK_NV_low_latency2 unavailable.";
        case 4:
            return "Driver refused low latency mode.";
        default:
            return qvk_reflex_reason();
    }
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

void applySleepMode()
{
    const int mode = force() ? 0 : wantedMode();
    const unsigned interval = rx.interval > 0.0 && dlssfg::multiplier() == 1 ? static_cast<unsigned>(1e6 * rx.interval) : 0u;
    qvk_reflex_set(static_cast<unsigned>(mode), interval);
    rx.appliedMode     = static_cast<int>(qvk_reflex_active());
    rx.appliedInterval = interval;
}

void mark(int marker)
{
    if (!rx.frameOpen)
        return;
    if (qvk_reflex_mark(marker))
        rx.markersOk++;
    else
        rx.markersFailed++;
}

[[nodiscard]] Latency latency(uint64_t first)
{
    const qvk_latency sample = qvk_reflex_timings(first);
    return {sample.frames, sample.sim_to_present, sample.sim_to_gpu_end, sample.gpu_render};
}

// For the resize and Boost tests, read back a single SDR present. The engine's
// offscreen copy and the flipped surface must represent the very same frame.
void checkPicture(testkit::Tally& t)
{
    qvk_window_watch(false);
    const auto screen = qvk_window_take();
    if (!t.check(screen.ticket != 0, "reflex_test", "missing swapchain copy"))
        return;
    const auto* rows = static_cast<const float*>(qvk_read_map(screen.ticket));
    const auto& test = rx.test;
    bool        same = rows && screen.output == QVK_SDR && screen.width == test.width && screen.height == test.height;
    if (same)
    {
        for (size_t i = 0; i < test.source.size(); ++i)
            if ((i & 3) != 3 && !(za::fabs(rows[i] - test.source[i]) <= 0.5f / 255.f))
            {
                same = false;
                break;
            }
    }
    t.check(same, "reflex_test", "Vulkan presentation changed the picture");
    qvk_read_free(screen.ticket);
}
void finishTest()
{
    testkit::Tally t;
    if (force() > 0)
    {
        const char* why = reason();
        Con_Printf("reflex_test: forced %d: %s\n", force(), why ? why : "(no reason)");
        t.check(!active() && why && !qvk_reflex_active(), "reflex_test", "forced unavailability ignored");
        const float       was        = vr_nvidia_force_unavailable.value;
        const char* const expected[] = {"Not an NVIDIA", "VK_KHR_present_id", "VK_NV_low_latency2", "Driver refused"};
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
        const bool    on = active() && rx.appliedMode == wantedMode() && rx.sleeps > 0;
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
            qvk_window_shown(),
            rx.appliedMode);
        if (!on)
        {
            const char* why = reason();
            Con_Printf("reflex_test: not on (%s)\n", why ? why : "sleep mode not read back");
        }
        t.check(on, "reflex_test", "the sleep mode not on");
        t.check(rx.markersOk > 0 && rx.markersFailed == 0, "reflex_test", "markers failed or none");
        t.check(l.frames > 0 && l.simToPresent > 0.0 && l.simToPresent < 1000.0, "reflex_test", "no plausible latency reports");
        checkPicture(t);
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
    return wanted() && !reason() && qvk_reflex_active() != 0;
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
        rx.test.watched    = false;
        rx.markersOk       = 0;
        rx.markersFailed   = 0;
        rx.sleeps          = 0;
        Con_Printf("reflex_test: %d frames, vr_flat_reflex %g, forced %d\n", rx.test.total, vr_flat_reflex.value, force());
    });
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
    reflex::applySleepMode();
    if (!reflex::active())
        return;
    const double sleepStart = Sys_DoubleTime();
    if (!qvk_reflex_wait(++reflex::rx.frameId))
        return;
    reflex::rx.sleeps++;
    reflex::rx.frameStart = Sys_DoubleTime();
    reflex::rx.sleepSeconds += reflex::rx.frameStart - sleepStart;
    reflex::rx.frameOpen = true;
    reflex::mark(0);
}

// Render submit end and the present markers are sent by the Vulkan surface.
extern "C" void VR_ReflexMark(int marker)
{
    reflex::mark(marker);
}

extern "C" void VR_ReflexAfterPresent(double seconds)
{
    qvr::dlssfg::benchPresent(seconds);
}

extern "C" void VR_ReflexBeforePresent()
{
    (void)qvr::dlssfg::present();
    auto& test = reflex::rx.test;
    if (test.left <= 0 || test.watched || reflex::force() || !reflex::active())
        return;
    const qvk_image image = qvk_window_image();
    const auto&     d     = *qvk_image_info(image);
    test.width            = d.width;
    test.height           = d.height;
    test.source.resize(static_cast<size_t>(d.width) * d.height * 4);
    if (qvk_read(image, 0, 0, {0, 0, d.width, d.height}, QVK_RGBA32F, test.source.data()))
    {
        test.watched = true;
        qvk_window_watch(true);
    }
}
