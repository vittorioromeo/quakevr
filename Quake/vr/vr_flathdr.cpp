// vr_flathdr.cpp -- see vr_flathdr.hpp.

#include "vr_flathdr.hpp"
#include "qvk_programs.h"
#include "r_passes.h"
#include "vr_flatlook.hpp"
#include "vr_gfx.hpp" // (gfx::glProgram)
#include "vr_glutil.hpp"
#include "vr_testkit.hpp"
#include "vr_tonemap.hpp" // its knee and white point: the SDR picture's curve
#include "cvars/vr_cvars_flat.hpp"
#include "tunables/vr_tunables_flat.hpp"

#include "q_defs.h"
#include "cvar.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "image.h"
#include "sys.h"
#include "vid.h"
#include "SDL_video.h"

#include <string.h>

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Pow.hpp"

#if defined(_WIN32) && !defined(__ANDROID__)
    #include "q_windows.h"
    #include <dxgi1_6.h>
    #include "SDL_syswm.h"
    #define QVR_FLATHDR_DXGI 1
#endif

namespace qvr::flathdr
{
namespace
{

// The SDR picture's curve (resolve): the eyes' tone curve with its knee near 1, so the HUD, menus and console keep
// their colours in screenshots (a knee of 0.8 dimmed their white to 0.9) while the scene's highlights still roll off.
constexpr float sdrKnee = 0.98f;
// scRGB's 1.0 (nits)
constexpr float scRgbNits = 80.f;
// A screen that reports no peak (or a nonsense one): this many nits.
constexpr float fallbackPeak = 1000.f;
struct Display
{
    bool  known    = false; // a query found the window's screen
    bool  hdr      = false; // Windows HDR on for it (its colour space ST.2084 / BT.2020)
    float maxNits  = 0.f;
    float fullNits = 0.f; // its full-frame peak
    void* monitor  = nullptr;
};

struct Test
{
    bool              running    = false;
    int               frames     = 0;
    int               phase      = 0;
    uint32_t          presentsAt = 0;
    qvk_screen        screen{};
    za::Vector<float> source;
    bool              thenOff = false; // (vr_flathdr_test switch: HDR turned off after, the SDR present checked)
    testkit::Tally    tally;
    // vr_flathdr_test match: the SDR frame's back buffer (RGBA8, rows bottom-up), then the HDR frame's resolves counted
    za::Vector<unsigned char> sdr;
    int                       sdrW       = 0;
    int                       sdrH       = 0;
    long long                 resolvesAt = 0;
    char                      shots[32]{}; // the images' name (vr_flathdr_test match <name>: flathdr_<name>_*.png)
};

// Poll completed timestamps without waiting for the current frame.
struct GpuTimer
{
    qvk_query slots[4]{};
    int       next{};
    long long count{};
    double    sumMs{};
    bool      issued{};

    void begin(qvk_cmd* cmd)
    {
        qvk_query& slot = slots[next];
        issued          = false;
        uint64_t ns[4]{};
        if (slot.id)
        {
            if (!qvk_query_done(slot, ns))
                return;
            count++;
            sumMs += static_cast<double>(ns[0]) * 1e-6;
        }
        slot   = qvk_query_begin(cmd, QVK_Q_TIME, "HDR resolve");
        issued = slot.id != 0;
    }
    void end(qvk_cmd* cmd)
    {
        if (issued)
        {
            qvk_query_end(cmd, slots[next]);
            next = (next + 1) % 4;
        }
    }
    [[nodiscard]] double meanMs() const
    {
        return count ? sumMs / static_cast<double>(count) : 0.;
    }
};

struct State
{
    GpuTimer          resolveTime;
    qvk_output        available = QVK_SDR;
    Display           display;
    double            nextQuery = 0.0;
    bool              frameOn   = false; // this frame's choice
    bool              written   = false; // R_PostProcess drew into the target this frame
    bool              fresh     = false; // resolve()d: the target holds the frame the next present shows
    gfx::RenderTarget target;            // the window's float target
    long long         resolves     = 0;
    long long         presentDraws = 0;
    float             testPaper    = 0.f; // vr_flathdr_test's own paper white and peak (0: the settings')
    float             testPeak     = 0.f;
    Test              test;
#ifdef QVR_FLATHDR_DXGI
    IDXGIFactory1* factory = nullptr;
#endif
};
State st; // seat-shared: the one window's

#ifdef QVR_FLATHDR_DXGI
// The screen the window is on (null: no window).
[[nodiscard]] HMONITOR windowScreen()
{
    SDL_SysWMinfo info{};
    SDL_VERSION(&info.version);
    auto* const w    = static_cast<SDL_Window*>(VID_GetWindow());
    HWND        hwnd = w && SDL_GetWindowWMInfo(w, &info) == SDL_TRUE ? info.info.win.window : nullptr;
    return hwnd ? MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) : nullptr;
}

// What was asked last still holds: the window on the same screen, and no display change since (Windows HDR switched, a
// screen plugged: the factory goes stale). Takes microseconds.
[[nodiscard]] bool displayCurrent()
{
    return st.factory && st.display.known && st.display.monitor == windowScreen() && st.factory->IsCurrent();
}

// The window's screen's HDR state from DXGI (IDXGIOutput6::GetDesc1).
void queryDisplay()
{
    const HMONITOR monitor = windowScreen();
    if (!monitor)
    {
        st.display = Display{};
        return;
    }
    if (displayCurrent())
    {
        return;
    }
    if (st.factory)
    {
        st.factory->Release();
        st.factory = nullptr;
    }
    using CreateFactoryFn = HRESULT(WINAPI*)(REFIID, void**);
    HMODULE dxgi          = GetModuleHandleA("dxgi.dll");
    if (!dxgi)
    {
        dxgi = LoadLibraryA("dxgi.dll");
    }
    const auto create = dxgi ? reinterpret_cast<CreateFactoryFn>(GetProcAddress(dxgi, "CreateDXGIFactory1")) : nullptr;
    if (!create || FAILED(create(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(&st.factory))))
    {
        st.factory = nullptr;
        st.display = Display{};
        return;
    }
    Display found;
    found.monitor          = monitor;
    IDXGIAdapter1* adapter = nullptr;
    for (UINT a = 0; !found.known && SUCCEEDED(st.factory->EnumAdapters1(a, &adapter)); a++)
    {
        IDXGIOutput* output = nullptr;
        for (UINT o = 0; !found.known && SUCCEEDED(adapter->EnumOutputs(o, &output)); o++)
        {
            IDXGIOutput6*     output6 = nullptr;
            DXGI_OUTPUT_DESC1 desc    = {};
            if (SUCCEEDED(output->QueryInterface(__uuidof(IDXGIOutput6), reinterpret_cast<void**>(&output6))) &&
                SUCCEEDED(output6->GetDesc1(&desc)) && desc.Monitor == monitor)
            {
                found.known    = true;
                found.hdr      = desc.ColorSpace == DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020;
                found.maxNits  = desc.MaxLuminance;
                found.fullNits = desc.MaxFullFrameLuminance;
            }
            if (output6)
            {
                output6->Release();
            }
            output->Release();
        }
        adapter->Release();
    }
    if (found.known != st.display.known || found.hdr != st.display.hdr || found.maxNits != st.display.maxNits)
    {
        Con_DPrintf("flathdr: the window's screen: %s, peak %.0f nits (full frame %.0f)\n",
                    found.known ? (found.hdr ? "Windows HDR on" : "SDR") : "not found",
                    found.maxNits,
                    found.fullNits);
    }
    st.display = found;
}
#else
[[nodiscard]] bool displayCurrent()
{
    return false;
}
void queryDisplay()
{
    // On systems without DXGI, use the compositor's advertised color spaces.
    st.display.known = st.available != QVK_SDR;
    st.display.hdr   = st.display.known;
}
#endif

[[nodiscard]] bool windowShown()
{
    auto* window = static_cast<SDL_Window*>(VID_GetWindow());
    return window && !(SDL_GetWindowFlags(window) & (SDL_WINDOW_HIDDEN | SDL_WINDOW_MINIMIZED));
}

[[nodiscard]] int force()
{
    return static_cast<int>(vr_flat_hdr_force.value);
}

[[nodiscard]] bool wanted()
{
    if (vr_flat_hdr.value <= 0.f || !flatlook::floatScene())
    {
        return false;
    }
    if (force() == 2)
        return true;
    if (st.test.running && (st.test.phase == 20 || st.test.phase == 6 || st.test.phase == 7 || st.test.phase == 8))
        return false;
    return st.available != QVK_SDR && (force() == 1 || (st.display.hdr && windowShown()));
}

// The present's mapping: m paper white / 80, top the curve's top (sceneTop), g the decode gamma, w the whitening
// towards the peak (vr_flat_hdr_whiten).
struct Mapping
{
    float m, top, g, w;
};
[[nodiscard]] float decodeGamma()
{
    return za::clamp(vr_flat_hdr_gamma.value, 1.f, 3.f);
}
[[nodiscard]] Mapping mapping()
{
    // (a peak under paper white: paper white lowered to it, the SDR picture's curve as it is)
    return {za::min(paperWhite(), peak()) / scRgbNits,
            sceneTop(),
            decodeGamma(),
            za::clamp(vr_flat_hdr_whiten.value, 0.f, 1.f)};
}

// QvrTonemapTo (shaders/common/tone.glsl) on the CPU: the curve with its knee k and white point wp, reaching hi.
void toneTo(const float in[3], float out[3], float k, float wp, float hi)
{
    const float c[3] = {za::max(in[0], 0.f), za::max(in[1], 0.f), za::max(in[2], 0.f)};
    const float m    = za::max(c[0], za::max(c[1], c[2]));
    if (m <= k)
    {
        for (int i = 0; i < 3; i++)
        {
            out[i] = c[i];
        }
        return;
    }
    const float t    = (m - k) / (hi - k);
    const float w    = (wp - k) / (hi - k);
    const float top  = k + (hi - k) * za::min(t * (1.f + t / (w * w)) / (1.f + t), 1.f);
    const float over = za::clamp((m - hi) / za::max(wp - hi, 1e-4f), 0.f, 1.f) * 0.8f;
    for (int i = 0; i < 3; i++)
    {
        out[i] = c[i] * (top / m) * (1.f - over) + top * over;
    }
}

// One pixel through the present's mapping (the shader's, on the CPU).
void mapPixel(const float in[3], float out[3], const Mapping& mp)
{
    float c[3];
    toneTo(in, c, sdrKnee, tonemap::white, mp.top);
    if (mp.w > 0.f)
    {
        const float m = za::max(c[0], za::max(c[1], c[2]));
        const float w = mp.w * za::clamp((m - 1.f) / za::max(mp.top - 1.f, 1e-3f), 0.f, 1.f);
        for (float& v : c)
        {
            v += (m - v) * w;
        }
    }
    for (int i = 0; i < 3; i++)
    {
        out[i] = za::pow(c[i], mp.g) * mp.m;
    }
}

[[nodiscard]] qvk_hdr presentation(qvk_image image, float gain = 1.f)
{
    const Mapping mp = mapping();
    return {image, mp.m * gain, mp.top, mp.g, mp.w, sdrKnee, tonemap::white, peak(), st.display.fullNits};
}
void drawPresentPass(qvk_cmd* c, qvk_image source, float gain = 1.f, bool pq = false)
{
    if (!c || !source.id)
        return;
    constexpr qvk_state state{.program = QVK_FLAT_HDR_PRESENT, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};
    const qvk_hdr       h = presentation(source, gain);
    const qvk_block_flat_hdr_present b{.Map   = {h.paper, h.top, pq ? 1.f : 0.f, 0.f},
                                       .Curve = {h.gamma, h.whiten, h.knee, h.white},
                                       .Src_  = qvk_sample(source, QVK_NEAREST)};
    gfx::fullscreen(c, state, b);
}

bool mapped(qvk_image src, const gfx::RenderTarget& dst, float* rgba, bool pq = false)
{
    qvk_cmd* c = gfx::beginTarget(dst, QVK_WINDOW, "HDR test");
    if (!c)
        return false;
    drawPresentPass(c, src, 1.f, pq);
    R_EndPass(c);
    return qvk_read(dst.image, 0, 0, {0, 0, dst.width, dst.height}, QVK_RGBA32F, rgba);
}

// The SDR curve on the CPU (QvrTonemap at sdrKnee, the white point), for the test's check of the back buffer.
void sdrPixel(const float in[3], float out[3])
{
    toneTo(in, out, sdrKnee, tonemap::white, 1.f);
    for (int i = 0; i < 3; i++)
    {
        out[i] = za::clamp(out[i], 0.f, 1.f);
    }
}

// --- vr_flathdr_test --------------------------------------------------------------------------------------------------

constexpr const char* testName = "flathdr_test";

// The mapping's values through the present's shader (GPU) against scRgb (CPU), and the brief's three numbers: the
// scene's 1.0 (and the UI's white) at paper white, the brightest clamped to the peak, a mid grey decoded to linear.
QVR_DEBUG_CMD void testMapping(testkit::Tally& t)
{
    st.testPaper               = 200.f;
    st.testPeak                = 1000.f;
    constexpr int     n        = 6;
    const float       in[n][4] = {{1.f, 1.f, 1.f, 1.f},
                                  {0.5f, 0.5f, 0.5f, 1.f},
                                  {8.f, 4.f, 2.f, 1.f},
                                  {100.f, 100.f, 100.f, 1.f},
                                  {0.f, 0.f, 0.f, 1.f},
                                  {1.5f, 0.6f, 0.2f, 1.f}};
    gfx::RenderTarget src;
    gfx::RenderTarget dst;
    bool              ok = src.ensure(n, 1, gfx::RenderTargetFormat{.format = QVK_RGBA32F}, "vr flat hdr test in") &&
                           dst.ensure(n, 1, gfx::RenderTargetFormat{.format = QVK_RGBA32F}, "vr flat hdr test out");
    float             out[n][4] = {};
    if (ok)
    {
        qvk_image_write(src.image, 0, 0, {0, 0, n, 1}, in, sizeof(in));
        ok = mapped(src.image, dst, &out[0][0]);
    }
    t.check(ok, testName, "the mapping's test targets");
    float worst = 0.f;
    for (int i = 0; i < n; i++)
    {
        float cpu[3];
        scRgb(in[i], cpu);
        for (int c = 0; c < 3; c++)
        {
            worst = za::max(worst, za::fabs(out[i][c] - cpu[c]) / (0.01f + cpu[c]));
        }
    }
    Con_Printf("%s: GPU 1.0 -> %.4f, 0.5 -> %.4f, 100 -> %.4f, (8,4,2) -> (%.3f %.3f %.3f); worst GPU/CPU %.5f\n",
               testName,
               out[0][0],
               out[1][0],
               out[3][0],
               out[2][0],
               out[2][1],
               out[2][2],
               worst);
    t.check(worst < 2e-3f, testName, "the present's shader differs from scRgb()");
    const float paper = 200.f / scRgbNits;  // 2.5
    const float top   = 1000.f / scRgbNits; // 12.5
    // (1.0 is just past the resolve's knee, 0.98: within 0.1%)
    t.check(za::fabs(out[0][0] - paper) < 3e-3f && za::fabs(out[0][1] - paper) < 3e-3f,
            testName,
            "the scene's (and the UI's) 1.0 is not paper white (200 nits: 2.5)");
    t.check(za::fabs(out[1][0] - za::pow(0.5f, 2.2f) * paper) < 2e-3f, testName, "0.5 is not decoded with gamma 2.2");
    t.check(out[3][0] <= top + 1e-3f && out[3][0] > 0.97f * top, testName, "100 is not just under the peak (12.5)");
    t.check(out[2][0] <= top + 1e-3f && out[2][0] > out[2][1] && out[2][1] > out[2][2],
            testName,
            "a bright orange is not kept orange under the peak");
    t.check(out[4][0] == 0.f && out[4][1] == 0.f, testName, "black is not black");
    t.check(out[5][0] > paper && out[5][0] < top, testName, "1.5 is not past paper white");
    float pq[n][4]{};
    t.check(ok && mapped(src.image, dst, &pq[0][0], true) && za::fabs(pq[0][0] - 0.579133f) < 0.001f &&
                za::fabs(pq[3][0] - 0.751827f) < 0.003f && pq[4][1] < 0.001f && pq[2][0] > pq[2][1] && pq[2][1] > pq[2][2],
            testName,
            "HDR10 transfer and gamut");
    // With enough headroom the display peak can meet or exceed the curve's white point.
    // A red pixel at that white point must stay red, with no division by a zero or negative interval.
    const float red[3] = {tonemap::white, 0.f, 0.f};
    for (float hi : {tonemap::white, tonemap::white + 1.f})
    {
        float c[3];
        toneTo(red, c, sdrKnee, tonemap::white, hi);
        t.check(za::fabs(c[0] - hi) < 1e-4f && c[1] == 0.f && c[2] == 0.f, testName, "white point at or below peak");
    }
    st.testPeak = st.testPaper * za::pow(tonemap::white + 1.f, decodeGamma());
    float expected[3];
    scRgb(in[5], expected);
    t.check(ok && mapped(src.image, dst, &out[0][0]) && za::fabs(out[5][2] - expected[2]) < 2e-3f,
            testName,
            "high peak whitens colours below the white point");
    src.destroy();
    dst.destroy();
    st.testPaper = 0.f;
    st.testPeak  = 0.f;
}

// Check the float scene, its SDR capture and the actual presented image against the CPU mapping.
QVR_DEBUG_CMD void testChain(testkit::Tally& t)
{
    t.check(on(), testName, "HDR output is not on (vr_flat_hdr_force 1 or 2, in flat-screen play with Tone Mapping)");
    if (!on())
    {
        return;
    }
    t.check(qvk_image_info(st.target.image)->format == QVK_RGBA16F, testName, "the window's target is not RGBA16F");
    t.check(flatlook::floatScene(), testName, "the scene is not float");
    t.check(st.resolves > 0, testName, "no frame resolved");
    const int                 w = st.target.width;
    const int                 h = st.target.height;
    za::Vector<float>         hdr;
    za::Vector<unsigned char> sdr;
    hdr.resize(static_cast<size_t>(w) * h * 4);
    sdr.resize(static_cast<size_t>(w) * h * 4);
    const qvk_rect area{0, 0, w, h};
    if (!t.check(qvk_read(st.target.image, 0, 0, area, QVK_RGBA32F, hdr.data()) &&
                     qvk_read(qvk_window_image(), 0, 0, area, QVK_RGBA8, sdr.data()),
                 testName,
                 "the HDR and SDR images could not be read"))
        return;
    float maxV   = 0.f;
    int   over1  = 0;
    int   badSdr = 0;
    for (size_t i = 0; i < static_cast<size_t>(w) * h; i++)
    {
        const float* c = &hdr[i * 4];
        const float  m = za::max(c[0], za::max(c[1], c[2]));
        maxV           = za::max(maxV, m);
        over1 += m > 1.001f ? 1 : 0;
        float s[3];
        sdrPixel(c, s);
        for (int k = 0; k < 3; k++)
        {
            if (za::fabs(s[k] * 255.f - sdr[i * 4 + k]) > 1.6f)
            {
                badSdr++;
                break;
            }
        }
    }
    Con_Printf("%s: target %dx%d, brightest %.2f, %d pixels past 1 (the scene's highlights kept), %d SDR pixels off\n",
               testName,
               w,
               h,
               maxV,
               over1,
               badSdr);
    t.check(maxV > 0.1f && maxV <= tonemap::sceneMax * 4.f, testName, "the target is black or out of range");
    t.check(badSdr == 0, testName, "the back buffer is not the target's SDR picture");
}

// Compare SDR to the same view rendered into an HDR image and mapped back at paper white.
// This uses the inverse of the scRGB transfer function, (scRGB * 80 / paper white)^(1 / gamma). What is under
// paper white in the SDR picture (its brightest channel under 0.9) must keep its colour: the error per channel (8-bit
// steps, mean and 99th percentile) and the hue (each channel over the brightest, mean). What is near white keeps its
// saturation (not whitened). The images (flathdr_<name>_sdr.png, _hdr.png: mapped back, clipped at paper white,
// _hdrpeak.png: the whole range down to the peak) for a contact sheet. (Pause the game first: torches and particles.)
void matchSdr()
{
    Test& ts = st.test;
    if (!ts.running || ts.phase != 20 || ts.frames < 20 || st.frameOn)
    {
        return;
    }
    ts.sdrW = vid.width;
    ts.sdrH = vid.height;
    ts.sdr.resize(static_cast<size_t>(ts.sdrW) * ts.sdrH * 4);
    ts.tally.check(qvk_read(qvk_window_image(), 0, 0, {0, 0, ts.sdrW, ts.sdrH}, QVK_RGBA8, ts.sdr.data()),
                   testName,
                   "SDR reference read");
    Cvar_SetValueQuick(&vr_flat_hdr_force, 2.f);
    ts.resolvesAt = st.resolves;
    ts.phase      = 21;
}

QVR_DEBUG_CMD void testMatch(testkit::Tally& t)
{
    Test&     ts = st.test;
    const int w  = st.target.width;
    const int h  = st.target.height;
    if (!t.check(w == ts.sdrW && h == ts.sdrH, testName, "the SDR and HDR frames differ in size"))
    {
        return;
    }
    gfx::RenderTarget img;
    if (!t.check(img.ensure(w, h, gfx::RenderTargetFormat{.format = QVK_RGBA32F}, "vr flat hdr match"),
                 testName,
                 "the match's target"))
    {
        return;
    }
    const size_t      n = static_cast<size_t>(w) * h;
    za::Vector<float> hdr;
    hdr.resize(n * 4);
    t.check(mapped(st.target.image, img, hdr.data()), testName, "read of scRGB mapping");
    img.destroy();

    const Mapping             mp     = mapping();
    const float               inv    = 1.f / mp.g;
    const float               hiGam  = mp.top; // the peak in SDR's gamma-encoded units
    long long                 below  = 0;
    double                    errSum = 0.0;
    double                    hueSum = 0.0;
    long long                 hueN   = 0;
    long long                 hist[256]{};
    long long                 knee    = 0; // (of those, under the scene curve's knee, 0.8: the same curve in both)
    double                    kneeSum = 0.0;
    long long                 kneeHist[256]{};
    long long                 bright = 0;
    double                    satSdr = 0.0;
    double                    satHdr = 0.0;
    long long                 past   = 0;
    za::Vector<unsigned char> back;
    za::Vector<unsigned char> peakImg;
    back.resize(n * 4);
    peakImg.resize(n * 4);
    for (size_t i = 0; i < n; i++)
    {
        float b[3];
        float s[3];
        for (int c = 0; c < 3; c++)
        {
            b[c]               = za::pow(za::max(hdr[i * 4 + c] / mp.m, 0.f), inv);
            s[c]               = static_cast<float>(ts.sdr[i * 4 + c]) / 255.f;
            back[i * 4 + c]    = static_cast<unsigned char>(za::clamp(b[c], 0.f, 1.f) * 255.f + 0.5f);
            peakImg[i * 4 + c] = static_cast<unsigned char>(za::clamp(b[c] / hiGam, 0.f, 1.f) * 255.f + 0.5f);
        }
        back[i * 4 + 3]    = 255;
        peakImg[i * 4 + 3] = 255;
        const float sm     = za::max(s[0], za::max(s[1], s[2]));
        const float bm     = za::max(b[0], za::max(b[1], b[2]));
        past += bm > 1.02f ? 1 : 0;
        if (sm < 0.9f)
        {
            below++;
            float worst = 0.f;
            for (int c = 0; c < 3; c++)
            {
                const float e = za::fabs(b[c] - s[c]) * 255.f;
                errSum += e;
                worst = za::max(worst, e);
            }
            hist[za::min(static_cast<int>(worst), 255)]++;
            if (sm < tonemap::knee)
            {
                knee++;
                kneeSum += za::fabs(b[0] - s[0]) + za::fabs(b[1] - s[1]) + za::fabs(b[2] - s[2]);
                kneeHist[za::min(static_cast<int>(worst), 255)]++;
            }
            if (sm >= 0.2f && bm > 0.f) // (darker: 8-bit steps alone move the hue)
            {
                float hue = 0.f;
                for (int c = 0; c < 3; c++)
                {
                    hue = za::max(hue, za::fabs(b[c] / bm - s[c] / sm));
                }
                hueSum += hue;
                hueN++;
            }
        }
        else
        {
            bright++;
            const float bmin = za::min(b[0], za::min(b[1], b[2]));
            const float smin = za::min(s[0], za::min(s[1], s[2]));
            satSdr += 1.f - smin / sm;
            satHdr += bm > 0.f ? 1.f - bmin / bm : 0.f;
        }
    }
    const auto percentile99 = [](const long long* hs, long long count)
    {
        int       p    = 0;
        long long seen = 0;
        while (p < 255 && (seen += hs[p]) < count * 99 / 100)
        {
            p++;
        }
        return p;
    };
    const int    p99      = percentile99(hist, below);
    const int    kneeP99  = percentile99(kneeHist, knee);
    const double kneeMean = knee ? kneeSum * 255.0 / static_cast<double>(knee * 3) : 0.0;
    const double meanErr  = below ? errSum / static_cast<double>(below * 3) : 0.0;
    const double meanHue  = hueN ? hueSum / static_cast<double>(hueN) : 0.0;
    const double sSdr     = bright ? satSdr / static_cast<double>(bright) : 0.0;
    const double sHdr     = bright ? satHdr / static_cast<double>(bright) : 0.0;
    Con_Printf(
        "%s: match %s %dx%d, paper white %.0f, peak %.0f nits: under paper white %lld px: error mean %.2f, p99 %d "
        "(8-bit steps), hue %.4f; under the knee %lld px: mean %.2f, p99 %d; near white %lld px: saturation SDR %.3f, HDR %.3f; %lld px past paper white\n",
        testName,
        ts.shots[0] ? ts.shots : "-",
        w,
        h,
        paperWhite(),
        peak(),
        below,
        meanErr,
        p99,
        meanHue,
        knee,
        kneeMean,
        kneeP99,
        bright,
        sSdr,
        sHdr,
        past);
    if (ts.shots[0])
    {
        (void)Image_WritePNG(va("flathdr_%s_sdr.png", ts.shots), ts.sdr.data(), w, h, 32, false);
        (void)Image_WritePNG(va("flathdr_%s_hdr.png", ts.shots), back.data(), w, h, 32, false);
        (void)Image_WritePNG(va("flathdr_%s_hdrpeak.png", ts.shots), peakImg.data(), w, h, 32, false);
    }
    t.check(below > static_cast<long long>(n) / 4, testName, "too little of the frame is under paper white");
    t.check(meanErr < 1.5, testName, "the HDR picture's colours under paper white are not the SDR picture's (mean)");
    t.check(kneeMean < 0.75 && kneeP99 <= 3,
            testName,
            "the HDR picture under the curve's knee is not the SDR picture (mean, 99th percentile)");
    t.check(meanHue < 0.02, testName, "the HDR picture's hues under paper white are not the SDR picture's");
    t.check(sHdr >= 0.85 * sSdr, testName, "the HDR picture's near-white colours are washed out (whitened)");
}

// Match the exact frame that was sent to the swapchain. Only this test requests
// transfer source usage and a host copy. Readback is asynchronous for the screen.
void watch(Test& ts, qvk_image image)
{
    const auto& d = *qvk_image_info(image);
    ts.sdrW       = d.width;
    ts.sdrH       = d.height;
    ts.source.resize(static_cast<size_t>(d.width) * d.height * 4);
    ts.tally.check(qvk_read(image, 0, 0, {0, 0, d.width, d.height}, QVK_RGBA32F, ts.source.data()),
                   testName,
                   "the source of the present");
    qvk_window_watch(true);
    ts.phase = ts.phase == 1 ? 2 : 8;
}

float pqEncode(float v)
{
    const float a = za::pow(za::clamp(v * 0.008f, 0.f, 1.f), 2610.f / 16384.f);
    return za::pow((3424.f / 4096.f + 2413.f / 128.f * a) / (1.f + 2392.f / 128.f * a), 2523.f / 32.f);
}

bool checkScreen(Test& ts)
{
    if (!ts.screen.ticket)
        ts.screen = qvk_window_take();
    if (!ts.screen.ticket)
        return false;
    const auto* actual = static_cast<const float*>(qvk_read_map(ts.screen.ticket));
    if (!actual)
        return false;
    const bool       output = ts.phase == 2;
    const qvk_output format = ts.screen.output;
    ts.tally.check((format != QVK_SDR) == output, testName, "unexpected swapchain after HDR transition");
    const int w = ts.screen.width, h = ts.screen.height;
    if (ts.tally.check(ts.sdrW == w && ts.sdrH == h, testName, "unexpected swapchain size"))
    {
        const auto mp    = mapping();
        int        wrong = 0;
        for (int i = 0; i < w * h; ++i)
        {
            const float* src = &ts.source[i * 4];
            float        ref[3]{src[0], src[1], src[2]};
            if (output)
            {
                mapPixel(src, ref, mp);
                if (format == QVK_HDR10)
                {
                    const float r = ref[0], g = ref[1], b = ref[2];
                    ref[0] = pqEncode(0.627404f * r + 0.329283f * g + 0.043313f * b);
                    ref[1] = pqEncode(0.069097f * r + 0.919540f * g + 0.011363f * b);
                    ref[2] = pqEncode(0.016391f * r + 0.088013f * g + 0.895596f * b);
                }
            }
            for (int j = 0; j < 3; j++)
            {
                const float allowed = output ? 0.0015f * za::max(1.f, ref[j]) : 0.5f / 255.f;
                if (!(za::fabs(actual[i * 4 + j] - ref[j]) <= allowed))
                {
                    ++wrong;
                    break;
                }
            }
        }
        Con_Printf("%s: %dx%d, %d pixels off in the %s present\n", testName, w, h, wrong, output ? "HDR" : "SDR");
        ts.tally.check(wrong == 0, testName, "swapchain picture differs from source");
    }
    qvk_read_free(ts.screen.ticket);
    ts.screen = {};
    return true;
}

void testStep()
{
    Test& ts = st.test;
    if (!ts.running)
        return;
    ts.frames++;
    if (ts.phase == 0 && on() && st.resolves >= ts.resolvesAt + 3)
        ts.phase = 3;
    else if (ts.phase == 5 && ts.frames >= 10)
    {
        ts.tally.check(!on(), testName, "HDR output is on");
        ts.tally.check(!st.target.image.id, testName, "the float target was made");
        ts.tally.check(qvk_window_output() == QVK_SDR, testName, "HDR swapchain active");
        ts.tally.check(st.resolves == ts.resolvesAt, testName, "HDR passes ran");
        ts.running = false;
    }
    else if ((ts.phase == 2 || ts.phase == 8) && checkScreen(ts))
    {
        if (ts.thenOff && ts.phase == 2)
        {
            Cvar_SetValueQuick(&vr_flat_hdr_force, 0.f);
            ts.phase      = 6;
            ts.presentsAt = qvk_window_shown();
        }
        else
            ts.running = false;
    }
    else if (ts.phase == 6 && !on() && qvk_window_output() == QVK_SDR && qvk_window_shown() >= ts.presentsAt + 2)
        ts.phase = 7;
    if (ts.frames > 600)
    {
        qvk_window_watch(false);
        if (ts.screen.ticket)
            qvk_read_free(ts.screen.ticket);
        ts.screen = {};
        ts.tally.check(false, testName, "timed out waiting for the Vulkan window");
        ts.running = false;
    }
    if (!ts.running)
        ts.tally.verdict(testName);
}
QVR_DEBUG_CMD void test_f()
{
    if (st.test.screen.ticket)
        qvk_read_free(st.test.screen.ticket);
    st.test            = Test{};
    st.test.resolvesAt = st.resolves;
    testMapping(st.test.tally);
    const char* arg = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!strcmp(arg, "0")) // (vr_flathdr_test 0: the mapping alone)
    {
        st.test.tally.verdict(testName);
        return;
    }
    st.test.running = true;
    st.test.phase   = !strcmp(arg, "off") ? 5 : 0; // (off: HDR output must stay off, today's present kept)
    st.test.thenOff = !strcmp(arg, "switch");
    if (!strcmp(arg, "match")) // (match [name]: the SDR frame first, HDR off; then vr_flat_hdr_force 2's)
    {
        st.test.phase = 20;
        Cvar_SetValueQuick(&vr_flat_hdr_force, 0.f);
        q_strlcpy(st.test.shots, Cmd_Argc() > 2 ? Cmd_Argv(2) : "", sizeof(st.test.shots));
    }
}

QVR_DEBUG_CMD void info_f()
{
    st.available = qvk_window_available();
    queryDisplay();
    const qvk_output output = qvk_window_output();
    Con_Printf(
        "vr_flathdr_info: screen %s (peak %.0f nits, full frame %.0f), window %s, HDR output %s (vr_flat_hdr %g, force %d), "
        "paper white %.0f, peak %.0f nits, presenting %s, resolves %lld, present draws %lld%s%s\n",
        st.display.known ? (st.display.hdr ? "HDR on" : "SDR") : "unknown",
        st.display.maxNits,
        st.display.fullNits,
        windowShown() ? "shown" : "hidden",
        on() ? "on" : "off",
        vr_flat_hdr.value,
        force(),
        paperWhite(),
        peak(),
        output == QVK_SCRGB   ? "scRGB"
        : output == QVK_HDR10 ? "HDR10"
                              : "SDR",
        st.resolves,
        st.presentDraws,
        unavailableReason() ? ", " : "",
        unavailableReason() ? unavailableReason() : "");
    Con_Printf("vr_flathdr_info: GPU per frame, SDR resolve %.3f ms (mean of %lld)\n",
               st.resolveTime.meanMs(),
               st.resolveTime.count);
}

} // namespace

bool on()
{
    return st.frameOn;
}

qvk_image windowTarget()
{
    return on() ? st.target.image : qvk_image{};
}

qvk_image postTarget()
{
    st.written = st.written || st.frameOn;
    return windowTarget();
}

bool presentsHdr()
{
    return st.frameOn && force() != 2 && st.available != QVK_SDR;
}

float paperWhite()
{
    return st.testPaper > 0.f ? st.testPaper : za::clamp(vr_flat_hdr_paperwhite.value, 40.f, 1000.f);
}

float peak()
{
    if (st.testPeak > 0.f)
    {
        return st.testPeak;
    }
    if (vr_flat_hdr_peak.value > 0.f)
    {
        return za::clamp(vr_flat_hdr_peak.value, 100.f, 10000.f);
    }
    return st.display.maxNits >= 100.f ? st.display.maxNits : fallbackPeak;
}

float sceneTop()
{
    return za::max(1.f, za::pow(peak() / paperWhite(), 1.f / decodeGamma()));
}

void scRgb(const float in[3], float out[3])
{
    mapPixel(in, out, mapping());
}

qvk_image source()
{
    return st.fresh ? st.target.image : qvk_image{};
}

const char* unavailableReason()
{
    if (vr_flat_tonemap.value <= 0.f)
        return "Needs Tone Mapping (Graphics).";
    return st.available == QVK_SDR ? "This Vulkan surface offers no HDR format." : nullptr;
}

void drawTarget(qvk_cmd* c, int, int, float gain)
{
    drawPresentPass(c, st.target.image, gain);
}
float brightest()
{
    const Mapping mp = mapping();
    return za::pow(mp.top, mp.g) * mp.m;
}

void drawSdr(qvk_cmd* c)
{
    if (!c || !st.target.image.id)
        return;
    constexpr qvk_state          state{.program = QVK_FLAT_HDR_SDR, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};
    const qvk_block_flat_hdr_sdr b{.Tone = {sdrKnee, tonemap::white, 0.f, 0.f},
                                   .Src_ = qvk_sample(st.target.image, QVK_NEAREST)};
    gfx::fullscreen(c, state, b);
}

void init()
{
    Cmd_AddCommand("vr_flathdr_info", info_f);
    Cmd_AddCommand("vr_flathdr_test", test_f);
}

} // namespace qvr::flathdr

using namespace qvr;

// VID_BeginRendering: this frame's choice (the window's screen asked again now and then), the float target made.
extern "C" qvk_output VR_FlatHdrOutput()
{
    return flathdr::presentsHdr() ? flathdr::st.available : QVK_SDR;
}

extern "C" void VR_FlatHdrFrame(void)
{
    flathdr::testStep();
    auto&        st  = flathdr::st;
    const double now = Sys_DoubleTime();
    if (vr_flat_hdr.value > 0.f && now >= st.nextQuery)
    {
        st.nextQuery = now + 1.0;
        // The driver takes about a millisecond to say what the window's surface offers: asked after a display change,
        // or while Windows says HDR and it doesn't yet.
        if (!flathdr::displayCurrent() || (st.display.hdr && st.available == QVK_SDR))
        {
            st.available = qvk_window_available();
            flathdr::queryDisplay();
        }
    }
    st.fresh = st.written = false;
    if (st.target.image.id && (st.target.width != vid.width || st.target.height != vid.height))
        qvk_window_hdr(nullptr);
    st.frameOn = flathdr::wanted() &&
                 st.target.ensure(vid.width, vid.height, gfx::RenderTargetFormat{.format = QVK_RGBA16F}, "vr flat hdr target");
    if (!st.frameOn)
    {
        qvk_window_hdr(nullptr);
        if (st.target.image.id)
            st.target.destroy();
    }
}

extern "C" void VR_FlatHdrResolve(void)
{
    auto& st = flathdr::st;
    auto& ts = st.test;
    if (!st.frameOn || !st.written)
    {
        qvk_window_hdr(nullptr);
        flathdr::matchSdr();
        if (ts.running && ts.phase == 7)
            flathdr::watch(ts, qvk_window_image());
        return;
    }
    qvk_pass pass{};
    pass.name        = "HDR to SDR";
    pass.color[0]    = {.image = qvk_window_image(), .load = QVK_DISCARD};
    qvk_cmd* const c = R_BeginPass(QVK_WINDOW, &pass, 1, nullptr);
    if (!c)
        return;
    const qvk_view none{};
    qvk_set_view(c, &none);
    st.resolveTime.begin(c);
    flathdr::drawSdr(c);
    st.resolveTime.end(c);
    R_EndPass(c);
    st.fresh = true;
    st.resolves++;
    const auto source = flathdr::presentation(st.target.image);
    if (flathdr::presentsHdr())
    {
        qvk_window_hdr(&source);
        st.presentDraws++;
    }
    else
        qvk_window_hdr(nullptr);
    if (!ts.running)
        return;
    if (ts.phase == 21 && st.resolves >= ts.resolvesAt + 3)
    {
        flathdr::testMatch(ts.tally);
        ts.running = false;
        ts.tally.verdict(flathdr::testName);
    }
    else if (ts.phase == 3)
    {
        flathdr::testChain(ts.tally);
        if (!flathdr::presentsHdr())
        {
            ts.running = false;
            ts.tally.verdict(flathdr::testName);
            return;
        }
        ts.phase      = 1;
        ts.presentsAt = qvk_window_shown();
    }
    else if (ts.phase == 1 && qvk_window_output() != QVK_SDR && qvk_window_shown() >= ts.presentsAt + 2)
        flathdr::watch(ts, st.target.image);
}
