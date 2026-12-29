// vr_dlss.cpp -- NVIDIA DLSS in flat-screen play (vr_dlss.hpp; docs/vr-port/TEMPORAL.md 9a.7).

#include "vr_api_runtime.h" // (VR_StartupTracing: NGX's start waited for only after the start-up)
#include "vr_dlss.hpp"
#include "sys.h"
#include "Zancle/Base/Memcpy.hpp"
#include "vk/vk_ngx.hpp"

#if defined(_WIN32) && !defined(__ANDROID__)
    #include "q_windows.h"
    #define QVR_DLSS 1
#endif

#include "q_types.h"
#include "cvar_type.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "screen.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "vr_profile.hpp"
#include "vr_flatplay.hpp"
#include "vr_temporal.hpp"
#include "vr_testkit.hpp"
#include "vr_upscale.hpp" // (vr_dlss_test: the sharpen passes after DLSS)
#include "vr_api_render.h"
#include "vr_engine_render.hpp" // (vid_fsaa: vr_dlss_test's MSAA checks)
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_n.hpp"

#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"

#include <string.h>
#include <stdlib.h>
#include <wchar.h>

namespace qvr::dlss
{

namespace
{

constexpr int kUpscaleDlss = 4;              // vr_flat_upscale's DLSS
constexpr int kViews       = MAX_SPLITSEATS; // the views DLSS keeps apart: splitscreen's seats' tiles
#ifdef QVR_DLSS
static_assert(kViews == QVR_DLSS_MAX_VIEWS, "the module's views: the seats");
#endif
constexpr float kScales[] = {1.f, 0.667f, 0.58f, 0.5f, 0.333f}; // DLAA, Quality, Balanced, Performance, Ultra Performance
constexpr const char* kNoModule = "The DLSS module (qvr_dlss.dll) isn't installed next to the game's exe (reinstall Quake VR).";
constexpr const char* kNoDll =
    "NVIDIA's nvngx_dlss.dll isn't next to the game's exe (Quake VR doesn't ship it): run Setup again and tick "
    "NVIDIA DLSS, which downloads it from NVIDIA.";
constexpr const char* kStarting = "NVIDIA DLSS is starting (a few seconds after the game starts).";
struct DlssTest
{
    int      left            = 0;
    int      total           = 0;
    unsigned evalsAtStart    = 0;
    unsigned taaAtStart      = 0; // temporal::flatTaaResolves then (none while DLSS resolves in TAA's place)
    unsigned sharpensAtStart = 0; // upscale::flatResolveStats(0).sharpens then (dlsssharpen)
};

struct Dlss
{
#ifdef QVR_DLSS
    HMODULE           module = nullptr;
    const QvrDlssApi* api    = nullptr;
#endif
#ifdef QVR_DLSS
    // NGX's start on a job thread (start): its result once done (finishStart joins it, reads them after)
    za::Thread       initThread;
    za::Atomic<bool> initDone{false};
    bool             initPending = false;
    int              initResult  = 0;
    wchar_t          initDir[MAX_PATH]{};
#endif
    FrameInputs frame; // this frame's, for frame generation (valid while `drawn`)
    bool        locateTried = false;
    bool        startTried  = false;
    const char* startWhy    = nullptr; // a constant reason
    char        why[224]    = {};      // NGX's reason, or the last evaluation's failure
    bool        failed      = false;
    // A view's shared textures (splitscreen: each seat's tile its own, at its sizes: none made again tile by tile)
    struct View
    {
        qvk_image out{};
        int       featureKey = 0;
        ViewStats stats;
    };
    View      views[kViews];
    qvk_image result{};
    bool      drawn       = false; // DLSS wrote this frame's view
    bool      probe       = false; // vr_dlss_probe: the next evaluation prints a few texels
    unsigned  evals       = 0;
    unsigned  fails       = 0;
    unsigned  resizeIdles = 0; // splitfix: the GPU's work waited for before a view's textures or feature made again
    int       lastRenderW = 0, lastRenderH = 0, lastOutW = 0, lastOutH = 0;
    DlssTest  test;
};
Dlss d; // seat-shared: the one window's DLSS

[[nodiscard]] int force()
{
    return static_cast<int>(vr_nvidia_force_unavailable.value);
}

[[nodiscard]] int mode()
{
    return za::clamp(static_cast<int>(vr_flat_dlss_mode.value), 0, 4);
}

#ifdef QVR_DLSS
// The exe's folder (the module and nvngx_dlss.dll are looked for there), with its trailing backslash.
void exeDir(wchar_t* out, DWORD len)
{
    const DWORD n        = GetModuleFileNameW(nullptr, out, len);
    out[n < len ? n : 0] = 0;
    for (wchar_t* p = out + wcslen(out); p > out; p--)
    {
        if (p[-1] == L'\\' || p[-1] == L'/')
        {
            *p = 0;
            return;
        }
    }
}

// The module and the DLL found (once; cheap: the menu asks without DLSS chosen) ...
void locate()
{
    if (d.locateTried)
    {
        return;
    }
    d.locateTried = true;
    wchar_t dir[MAX_PATH];
    wchar_t path[MAX_PATH + 32];
    exeDir(dir, MAX_PATH);
    _snwprintf(path, MAX_PATH + 32, L"%lsqvr_dlss.dll", dir);
    d.module = LoadLibraryW(path);
    const auto getApi = d.module ? reinterpret_cast<QvrDlssGetApiFn>(GetProcAddress(d.module, "QvrDlssGetApi")) : nullptr;
    d.api = getApi ? getApi() : nullptr;
    if (!d.api || d.api->version != QVR_DLSS_ABI_VERSION)
    {
        d.api = nullptr;
        if (d.module)
        {
            FreeLibrary(d.module);
            d.module = nullptr;
        }
        d.startWhy = kNoModule;
        return;
    }
    _snwprintf(path, MAX_PATH + 32, L"%lsnvngx_dlss.dll", dir);
    if (GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES)
    {
        d.startWhy = kNoDll;
    }
}

// NGX's start on its job thread done (once): its result taken. `wait`: until it is (else only when it is already).
void finishStart(bool wait)
{
    if (!d.initPending || (!wait && !d.initDone.loadAcquire()))
    {
        return;
    }
    d.initThread.join();
    d.initPending = false;
    if (d.initResult != 0)
    {
        d.failed = true;
        Con_Printf("dlss: %s\n", d.why);
        return;
    }
    Con_DPrintf("dlss: NGX started, DLSS available\n");
}

// Start NGX on a worker during the startup redraw. The first game view
// joins that job before reading the API or requesting an evaluation.
void dlssStart()
{
    locate();
    if (d.startWhy || d.startTried)
    {
        finishStart(!VR_StartupTracing());
        return;
    }
    d.startTried = true;
    exeDir(d.initDir, MAX_PATH);
    const QvrDlssDevice device = ngx::device();
    d.initPending              = true;
    d.initDone.storeRelease(false);
    d.initThread = za::Thread{[device]
    {
        d.initResult = d.api->init(&device, d.initDir, d.why, sizeof(d.why));
        d.initDone.storeRelease(true);
    }};
    finishStart(!VR_StartupTracing());
}
#endif

// Why not; `full`: NGX started to know (else only the cheap checks, until DLSS is chosen)
[[nodiscard]] const char* reason(bool full = true)
{
    switch (force())
    {
        case 1:
            return "Not an NVIDIA GPU.";
        case 2:
            return "VK_KHR_buffer_device_address unavailable.";
        case 5:
            return kNoDll;
        case 6:
            return kNoModule;
        default:
            break;
    }
#ifdef QVR_DLSS
    if (const char* why = ngx::unavailable())
        return why;
    if (full)
    {
        dlssStart();
    }
    else
    {
        locate();
    }
#else
    d.startWhy = "Windows only.";
#endif
    if (d.startWhy)
    {
        return d.startWhy;
    }
#ifdef QVR_DLSS
    if (d.initPending)
    {
        return kStarting;
    }
#endif
    return d.failed ? d.why : nullptr;
}

#ifdef QVR_DLSS
void fail(const char* what)
{
    q_snprintf(d.why, sizeof(d.why), "%s", what);
    d.failed = true;
    d.fails++;
    Con_Printf("dlss: %s\n", d.why);
}

// A view has one full-resolution result. No copies of the motion, mask,
// scene or depth are needed. Do not release an NGX feature in flight.
void ensureTarget(Dlss::View& v, int rw, int rh, int ow, int oh, int key)
{
    const bool resized = v.stats.outWidth != ow || v.stats.outHeight != oh;
    if (v.out.id && (resized || v.stats.renderWidth != rw || v.stats.renderHeight != rh || v.featureKey != key))
    {
        qvk_submit(QVK_WINDOW);
        qvk_wait_idle();
        ++d.resizeIdles;
        if (resized)
            qvk_image_destroy(&v.out);
    }
    v.featureKey = key;
    if (!v.out.id)
    {
        const qvk_image_desc desc{.name   = "DLSS output",
                                  .format = QVK_RGBA16F,
                                  .kind   = QVK_2D_ARRAY,
                                  .width  = ow,
                                  .height = oh,
                                  .use    = QVK_STORED | QVK_DRAWN | QVK_COPIED};
        v.out = qvk_image_create(&desc);
    }
}
#endif

void testFrame();

} // namespace

const char* unavailableReason()
{
    // (only the cheap checks: building a menu row (the Scaling page, Search, the Save Default warm-up) never starts NGX,
    // about 3 s, also in a headset session; flat-screen rendering starts it (active()), then its result shows here)
    if (!temporal::flatViewsCollect())
    {
        return "DLSS is off for the desktop player sharing a game with a headset. Choosing DLSS uses FSR for upscaling.";
    }
    return reason(false);
}

bool active()
{
    return static_cast<int>(vr_flat_upscale.value) == kUpscaleDlss && flatplay::active() &&
           temporal::flatViewsCollect() && !VR_RenderingEye() && !reason();
}

ViewStats viewStats(int view)
{
    return view >= 0 && view < kViews ? d.views[view].stats : ViewStats{};
}

unsigned resizeIdles()
{
    return d.resizeIdles;
}

bool chosen(bool full)
{
    return picked() && temporal::flatViewsCollect() && !reason(full);
}

bool picked()
{
    return static_cast<int>(vr_flat_upscale.value) == kUpscaleDlss;
}

float scale()
{
    return kScales[mode()];
}

int jitterPhases()
{
    const float s = scale();
    return za::clamp(static_cast<int>(8.f / (s * s) + 0.5f), 8, 72);
}

void frameBegin()
{
    d.drawn  = false;
    d.result = {};
    testFrame();
}

const FrameInputs* frameInputs()
{
    return d.drawn ? &d.frame : nullptr;
}

const void* moduleApi(bool start)
{
#ifdef QVR_DLSS
    if (!start)
    {
        return d.startTried && !reason(false) ? d.api : nullptr; // (NGX already started, done and fine)
    }
    return !reason() ? d.api : nullptr;
#else
    return nullptr;
#endif
}

bool evaluate(const Inputs& in)
{
#ifdef QVR_DLSS
    const int ow = r_refdef.vrect.width;
    const int oh = r_refdef.vrect.height;
    const int rw = in.renderWidth;
    const int rh = in.renderHeight;
    if (d.initPending || !d.api || ow <= 0 || oh <= 0 || rw <= 0 || rh <= 0 || in.view < 0 || in.view >= kViews)
        return false;
    const auto& target = *in.target;
    if (!target.composite.id || !target.depth1x.id || !in.motion.id)
        return false;
    auto&            v      = d.views[in.view];
    const qvk_format format = qvk_image_info(target.composite)->format;
    const bool       hdr    = format == QVK_RGBA16F || format == QVK_RGBA32F || format == QVK_RG11B10F;
    ensureTarget(v, rw, rh, ow, oh, mode() * 4 + (hdr ? 1 : 0) + (in.reversedZ ? 2 : 0));
    if (!v.out.id)
        return false;
    {
        QVR_PROFILE("dlss evaluate");
        QvrDlssEval e{};
        e.renderWidth    = rw;
        e.renderHeight   = rh;
        e.outputWidth    = ow;
        e.outputHeight   = oh;
        const float sign = vr_flat_dlss_jitter_sign.value < 0.f ? -1.f : 1.f;
        e.jitterX        = sign * in.jitterX;
        e.jitterY        = sign * in.jitterY;
        e.mvScaleX       = static_cast<float>(rw);
        e.mvScaleY       = static_cast<float>(rh);
        e.reset          = in.reset ? 1 : 0;
        e.mode           = mode();
        e.hdr            = hdr ? 1 : 0;
        e.depthInverted  = in.reversedZ ? 1 : 0;
        e.view           = in.view;
        char why[192]    = {};
        if (!ngx::evaluate(*d.api,
                           e,
                           qvk_stream_cmd(target.stream),
                           target.composite,
                           target.depth1x,
                           in.motion,
                           in.reactive,
                           v.out,
                           why,
                           sizeof(why)))
        {
            fail(why[0] ? why : "Unable to evaluate Vulkan DLSS.");
            return false;
        }
    }
    d.result = v.out;
    if (d.probe)
    {
        d.probe = false;
        float px[2][4]{};
        if (qvk_read(v.out, 0, 0, {ow - 1, oh - 1, 1, 1}, QVK_RGBA32F, px[0]) &&
            qvk_read(v.out, 0, 0, {ow / 2, oh / 2, 1, 1}, QVK_RGBA32F, px[1]))
            Con_Printf("dlss_probe: output top-right %.3f %.3f %.3f, middle %.3f %.3f %.3f\n",
                       px[0][0],
                       px[0][1],
                       px[0][2],
                       px[1][0],
                       px[1][1],
                       px[1][2]);
    }
    d.drawn = true;
    d.evals++;
    d.lastRenderW = rw;
    d.lastRenderH = rh;
    d.lastOutW    = ow;
    d.lastOutH    = oh;
    v.stats.evals++;
    v.stats.renderWidth  = rw;
    v.stats.renderHeight = rh;
    v.stats.outWidth     = ow;
    v.stats.outHeight    = oh;
    // (frame generation's inputs, later this frame: vr_dlssfg.cpp)
    FrameInputs& f = d.frame;
    f.depth        = target.depth1x;
    f.motion       = in.motion;
    f.renderWidth  = rw;
    f.renderHeight = rh;
    f.jitterX      = in.jitterX;
    f.jitterY      = in.jitterY;
    f.reset        = in.reset;
    f.reversedZ    = in.reversedZ;
    ZA_MEMCPY(f.proj, in.proj, sizeof(f.proj));
    ZA_MEMCPY(f.viewProj, in.viewProj, sizeof(f.viewProj));
    ZA_MEMCPY(f.prevViewProj, in.prevViewProj, sizeof(f.prevViewProj));
    VectorCopy(in.origin, f.origin);
    VectorCopy(in.angles, f.angles);
    f.nearUnits = in.nearUnits;
    f.farUnits  = in.farUnits;
    return true;
#else
    (void)in;
    return false;
#endif
}

namespace
{

// vr_dlss_test's verdict: forced, DLSS off with that reason and Upscaling falling back; else DLSS on, every frame's
// view through it at the window view's size, no failure.
void finishTest()
{
    testkit::Tally t;
    if (force() > 0)
    {
        const char* why = reason();
        Con_Printf("dlss_test: forced %d: %s\n", force(), why ? why : "(none)");
        t.check(!active() && why, "dlss_test", "on despite the forced reason");
        t.check(d.evals == d.test.evalsAtStart, "dlss_test", "evaluated while unavailable");
        // each forced reason in turn (the DLSS Mode row's help)
        const float was      = vr_nvidia_force_unavailable.value;
        const int   forced[] = {1, 2, 5, 6};
        const char* const expected[] = {"Not an NVIDIA", "VK_KHR_buffer_device_address", "nvngx_dlss.dll", "qvr_dlss.dll"};
        for (int k = 0; k < 4; k++)
        {
            Cvar_SetValueQuick(&vr_nvidia_force_unavailable, static_cast<float>(forced[k]));
            const char* r = reason();
            Con_Printf("dlss_test: forced %d: %s\n", forced[k], r ? r : "(none)");
            t.check(!active() && r && strstr(r, expected[k]), "dlss_test", "a forced reason not reported");
        }
        Cvar_SetValueQuick(&vr_nvidia_force_unavailable, was);
        // (dlssopts) DLSS that can't run leaves Antialiasing (MSAA) as set: Upscaling acts as FSR, nothing else smooths
        Con_Printf("dlss_test: window samples %d (vid_fsaa %g, vr_flat_taa %g)\n",
                   framebufs.scene.samples,
                   vid_fsaa.value,
                   vr_flat_taa.value);
        t.check(vid_fsaa.value < 2.f || vr_flat_taa.value != 0.f || framebufs.scene.samples > 1,
                "dlss_test",
                "MSAA dropped though DLSS can't run");
    }
    else
    {
        const unsigned evals = d.evals - d.test.evalsAtStart;
        const char*    why   = reason();
        Con_Printf("dlss: mode %d, %u evaluations in %d frames, %dx%d -> %dx%d, %u failures%s%s\n",
                   mode(),
                   evals,
                   d.test.total,
                   d.lastRenderW,
                   d.lastRenderH,
                   d.lastOutW,
                   d.lastOutH,
                   d.fails,
                   why ? ": " : "",
                   why ? why : "");
        t.check(active(), "dlss_test", "not active");
        t.check(evals + 4 >= static_cast<unsigned>(d.test.total), "dlss_test", "frames not through DLSS");
        t.check(d.fails == 0, "dlss_test", "failures");
        t.check(d.lastOutW == r_refdef.vrect.width && d.lastOutH == r_refdef.vrect.height,
                "dlss_test",
                "the output isn't the view's size");
        const float s = scale();
        t.check(za::abs(d.lastRenderW - static_cast<int>(r_refdef.vrect.width * s + 0.5f)) <= 2,
                "dlss_test",
                "the render size isn't the mode's");
        // (dlssopts) DLSS does the antialiasing: no MSAA under it and no TAA resolve on top, whatever those rows say
        const unsigned taa = temporal::flatTaaResolves() - d.test.taaAtStart;
        Con_Printf("dlss_test: window samples %d (vid_fsaa %g), %u TAA resolves (vr_flat_taa %g)\n",
                   framebufs.scene.samples,
                   vid_fsaa.value,
                   taa,
                   vr_flat_taa.value);
        t.check(framebufs.scene.samples == 1, "dlss_test", "MSAA under DLSS");
        t.check(taa == 0, "dlss_test", "TAA resolved as well as DLSS");
        // (dlsssharpen) Sharpening above 0: DLSS's output sharpened every frame (RCAS at its size); at 0 never
        const unsigned sharpens   = upscale::flatResolveStats(0).sharpens - d.test.sharpensAtStart;
        const bool     sharpening = vr_flat_upscale_sharpness.value > 0.f;
        Con_Printf("dlss_test: %u sharpen passes after DLSS (vr_flat_upscale_sharpness %g)\n",
                   sharpens,
                   vr_flat_upscale_sharpness.value);
        t.check(sharpening ? sharpens + 4 >= static_cast<unsigned>(d.test.total) : sharpens == 0,
                "dlss_test",
                sharpening ? "DLSS's output not sharpened" : "sharpened at Sharpening 0");
    }
    t.verdict("dlss_test");
}

void testFrame()
{
    if (d.test.left <= 0)
    {
        return;
    }
    if (--d.test.left == 0)
    {
        finishTest();
    }
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_dlss_stats",
                   []
    {
        const char* why = reason();
        Con_Printf("dlss: %s, mode %d, %u evaluations, %dx%d -> %dx%d, %u failures\n",
                   why ? why : (active() ? "on" : "off"),
                   mode(),
                   d.evals,
                   d.lastRenderW,
                   d.lastRenderH,
                   d.lastOutW,
                   d.lastOutH,
                   d.fails);
    });
    Cmd_AddCommand("vr_dlss_probe", [] { d.probe = true; });
    // vr_dlss_started: whether NGX's start was tried yet ("dlss_started: 0|1"; never for a menu row's look:
    // dlssrows_test.sh, leftovers1203)
    Cmd_AddCommand("vr_dlss_started", [] { Con_Printf("dlss_started: %d\n", d.startTried ? 1 : 0); });
    // vr_dlss_test <frames>: that many views, then the verdict (finishTest)
    Cmd_AddCommand("vr_dlss_test",
                   []
    {
        d.test.total           = Cmd_Argc() > 1 ? q_max(8, atoi(Cmd_Argv(1))) : 60;
        d.test.left            = d.test.total;
        d.test.evalsAtStart    = d.evals;
        d.test.taaAtStart      = temporal::flatTaaResolves();
        d.test.sharpensAtStart = upscale::flatResolveStats(0).sharpens;
        Con_Printf("dlss_test: %d frames, vr_flat_upscale %g, mode %d, forced %d\n",
                   d.test.total,
                   vr_flat_upscale.value,
                   mode(),
                   force());
    });
}

void shutdown()
{
#ifdef QVR_DLSS
    finishStart(true);
    if (d.api && d.startTried)
    {
        // A failed capability check can still leave an initialized NGX device.
        qvk_wait_idle();
        VR_TimeQuitMark("NGX GPU idle");
        Con_Printf("dlss: GPU idle, releasing NGX features\n");
        const double start = Sys_DoubleTime();
        d.api->shutdown();
        VR_TimeQuitMark("NGX shutdown");
        Con_Printf("dlss: NGX shutdown complete in %.1f ms\n", (Sys_DoubleTime() - start) * 1000.0);
    }
    for (auto& view : d.views)
    {
        qvk_image_destroy(&view.out);
        view = {};
    }
    d.api = nullptr;
    if (d.module)
    {
        // This is the game's wrapper. The vendor core manages its own lifetime.
        FreeLibrary(d.module);
        d.module = nullptr;
    }
    d.startTried  = false;
    d.locateTried = false;
    d.startWhy    = nullptr;
    d.failed      = false;
    d.drawn       = false;
    d.result      = {};
    d.frame       = {};
#endif
}

} // namespace qvr::dlss

// R_SceneDrawnSize: DLSS wrote this frame's view at the window view's size (the warp takes it as native).
extern "C" int VR_DlssDrawn(void)
{
    return qvr::dlss::d.drawn ? 1 : 0;
}

// V6. The result is already a one-layer array. Every downstream pass,
// including warp and the optional sharpen, can use it in place.
extern "C" void VR_Dlss_Between(r_view_t* v)
{
    auto& state = qvr::dlss::d;
    if (v->kind == R_VIEW_FLAT && state.result.id)
    {
        v->composite = state.result;
        v->width     = state.lastOutW;
        v->height    = state.lastOutH;
        v->area      = {0, 0, v->width, v->height};
        state.result = {};
    }
}
