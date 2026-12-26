// vr_flathdr.cpp -- see vr_flathdr.hpp.

#include "vr_flathdr.hpp"
#include "vr_d3dbridge.hpp"
#include "vr_flatlook.hpp"
#include "vr_gfx.hpp" // (gfx::glProgram)
#include "vr_glutil.hpp"
#include "vr_testkit.hpp"
#include "vr_tonemap.h"
#include "vr_tonemap.hpp" // its knee and white point: the SDR picture's curve
#include "cvars/vr_cvars_flat.hpp"
#include "tunables/vr_tunables_flat.hpp"

#include "q_defs.h"
#include "cvar.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "glquake.h"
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

// The float target's SDR picture into GL's back buffer.
constexpr const char* sdrFs = R"(#version 430
layout(binding = 0) uniform sampler2D Src;
layout(location = 0) uniform vec4 Tone; // knee, white point
layout(location = 0) out vec4 Out;
)" QVR_TONE_GLSL R"(
void main()
{
    Out = vec4(clamp(QvrTonemap(max(texelFetch(Src, ivec2(gl_FragCoord.xy), 0).rgb, 0.0), Tone.xy), 0.0, 1.0), 1.0);
}
)";

// The float target into the bridge's scRGB image, its rows top-down (Map.w 1: flipped). Kept equal to scRgb() below.
// The SDR resolve's curve (its knee, the white point) with its top at the peak instead of 1 (Map.y: in Quake's gamma-
// encoded units), on the brightest channel with the hue kept; optionally whiter towards the peak (Curve.y,
// vr_flat_hdr_whiten: 0); then decoded to linear light (Curve.x) at paper white.
constexpr const char* presentFs = R"(#version 430
layout(binding = 0) uniform sampler2D Src;
layout(location = 0) uniform vec4 Map;   // paper white / 80, the top (sceneTop), -, 1: flip
layout(location = 1) uniform vec4 Curve; // decode gamma, whiten, knee, white point
layout(location = 0) out vec4 Out;
)" QVR_TONE_GLSL R"(
void main()
{
    ivec2 size = textureSize(Src, 0);
    ivec2 p = ivec2(gl_FragCoord.xy);
    if (Map.w > 0.0)
        p.y = size.y - 1 - p.y;
    p = clamp(p, ivec2(0), size - 1);
    vec3 c = QvrTonemapTo(max(texelFetch(Src, p, 0).rgb, 0.0), Curve.zw, Map.y);
    if (Curve.y > 0.0)
    {
        float m = max(c.r, max(c.g, c.b));
        c = mix(c, vec3(m), Curve.y * clamp((m - 1.0) / max(Map.y - 1.0, 1e-3), 0.0, 1.0));
    }
    Out = vec4(pow(c, vec3(Curve.x)) * Map.x, 1.0);
}
)";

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
    bool           running    = false;
    int            frames     = 0;
    int            phase      = 0;
    unsigned       presentsAt = 0;
    bool           thenOff    = false; // (vr_flathdr_test switch: HDR turned off after, the SDR present checked)
    testkit::Tally tally;
    // vr_flathdr_test match: the SDR frame's back buffer (RGBA8, rows bottom-up), then the HDR frame's resolves counted
    za::Vector<unsigned char> sdr;
    int                       sdrW       = 0;
    int                       sdrH       = 0;
    long long                 resolvesAt = 0;
    char                      shots[32]{}; // the images' name (vr_flathdr_test match <name>: flathdr_<name>_*.png)
};

// A pass's GPU time (vr_flathdr_info: the cost while on; the profiler's frame closes before the window's last passes):
// timestamp pairs in a ring of three, each read once its result is there, summed.
struct GpuTimer
{
    static constexpr int slots = 3;
    GLuint               queries[slots * 2]{};
    bool                 issued[slots]{};
    int                  next  = 0;
    double               sumMs = 0.0;
    long long            count = 0;

    void begin()
    {
        if (!GL_GenQueriesFunc || !GL_QueryCounterFunc || !GL_GetQueryObjectui64vFunc || !GL_GetQueryObjectivFunc)
        {
            return;
        }
        if (!queries[0])
        {
            GL_GenQueriesFunc(slots * 2, queries);
        }
        if (issued[next]) // (three frames old: read it if it's there, else drop it)
        {
            GLint ready = 0;
            GL_GetQueryObjectivFunc(queries[next * 2 + 1], GL_QUERY_RESULT_AVAILABLE, &ready);
            if (ready)
            {
                GLuint64 b = 0;
                GLuint64 e = 0;
                GL_GetQueryObjectui64vFunc(queries[next * 2], GL_QUERY_RESULT, &b);
                GL_GetQueryObjectui64vFunc(queries[next * 2 + 1], GL_QUERY_RESULT, &e);
                sumMs += static_cast<double>(e - b) * 1e-6;
                count++;
            }
        }
        GL_QueryCounterFunc(queries[next * 2], GL_TIMESTAMP);
    }
    void end()
    {
        if (!queries[0])
        {
            return;
        }
        GL_QueryCounterFunc(queries[next * 2 + 1], GL_TIMESTAMP);
        issued[next] = true;
        next         = (next + 1) % slots;
    }
    [[nodiscard]] double meanMs() const
    {
        return count ? sumMs / static_cast<double>(count) : 0.0;
    }
};

struct State
{
    GpuTimer          resolveTime;
    GpuTimer          presentTime;
    Display           display;
    double            nextQuery = 0.0;
    bool              frameOn   = false; // this frame's choice
    bool              written   = false; // GL_PostProcess drew into the target this frame
    bool              fresh     = false; // resolve()d: the target holds the frame the next present shows
    gfx::RenderTarget target;            // the window's float target
    GLuint            sdrProgram     = 0;
    GLuint            presentProgram = 0;
    bool              failed         = false;
    long long         resolves       = 0;
    long long         presentDraws   = 0;
    float             testPaper      = 0.f; // vr_flathdr_test's own paper white and peak (0: the settings')
    float             testPeak       = 0.f;
    Test              test;
#ifdef QVR_FLATHDR_DXGI
    IDXGIFactory1* factory = nullptr;
#endif
};
State st; // seat-shared: the one window's

[[nodiscard]] bool ensurePrograms()
{
    if (st.failed)
    {
        return false;
    }
    if (!st.sdrProgram)
    {
        st.sdrProgram = gfx::glProgram(gfx::fullscreenTriangleVs, sdrFs, "vr flat hdr sdr");
    }
    if (!st.presentProgram)
    {
        st.presentProgram = gfx::glProgram(gfx::fullscreenTriangleVs, presentFs, "vr flat hdr present");
    }
    st.failed = !st.sdrProgram || !st.presentProgram;
    return !st.failed;
}

#ifdef QVR_FLATHDR_DXGI
// The window's screen's HDR state from DXGI (IDXGIOutput6::GetDesc1): asked again when the window moved to another
// screen or the factory went stale (a display change: Windows HDR switched, a screen plugged).
void queryDisplay()
{
    HWND hwnd = static_cast<HWND>(d3dbridge::nativeWindow());
    if (!hwnd)
    {
        st.display = Display{};
        return;
    }
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (st.factory && st.factory->IsCurrent() && st.display.known && st.display.monitor == monitor)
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
    for (UINT a = 0; !found.known && st.factory->EnumAdapters1(a, &adapter) != DXGI_ERROR_NOT_FOUND; a++)
    {
        IDXGIOutput* output = nullptr;
        for (UINT o = 0; !found.known && adapter->EnumOutputs(o, &output) != DXGI_ERROR_NOT_FOUND; o++)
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
void queryDisplay()
{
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

// The bridge can present (an NVIDIA card with the interop extensions, and it hasn't failed).
[[nodiscard]] bool bridgeAble()
{
    return d3dbridge::probe() == nullptr && d3dbridge::failure() == nullptr;
}

[[nodiscard]] bool wanted()
{
    if (vr_flat_hdr.value <= 0.f || !flatlook::floatScene())
    {
        return false;
    }
    if (force() == 2)
    {
        return true; // (the GL chain alone: any card)
    }
    if (!bridgeAble())
    {
        return false;
    }
    return force() == 1 || (st.display.hdr && windowShown());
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

// QvrTonemapTo (vr_tonemap.h) on the CPU: the curve with its knee k and white point wp, reaching hi.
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
    const float over = za::clamp((m - hi) / (wp - hi), 0.f, 1.f) * 0.8f;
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

void drawPresentPass(GLuint srcTex, GLuint fbo, int w, int h, bool flip, float gain = 1.f)
{
    const Mapping mp = mapping();
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, w, h);
    GL_UseProgram(st.presentProgram);
    GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, srcTex);
    GL_Uniform4fFunc(0, mp.m * gain, mp.top, 0.f, flip ? 1.f : 0.f);
    GL_Uniform4fFunc(1, mp.g, mp.w, sdrKnee, tonemap::white);
    glDrawArrays(GL_TRIANGLES, 0, 3);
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
    bool  ok        = src.ensure(n, 1, gfx::RenderTargetFormat{.internalFormat = GL_RGBA16F}, "vr flat hdr test in") &&
                      dst.ensure(n, 1, gfx::RenderTargetFormat{.internalFormat = GL_RGBA32F}, "vr flat hdr test out");
    float out[n][4] = {};
    if (ok)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, src.tex);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, n, 1, GL_RGBA, GL_FLOAT, in);
        drawPresentPass(src.tex, dst.fbo, n, 1, false);
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, dst.fbo);
        glReadPixels(0, 0, n, 1, GL_RGBA, GL_FLOAT, out);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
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
    src.destroy();
    dst.destroy();
    st.testPaper = 0.f;
    st.testPeak  = 0.f;
}

// The frame's chain, a few frames in (vr_flat_hdr_force 1 or 2, in a map): the float target, the SDR picture in the
// back buffer from it, and through the bridge (force 1) the scRGB image presented, compared pixel for pixel
// (vr_d3dbridge_check: GL's float target mapped on the CPU).
QVR_DEBUG_CMD void testChain(testkit::Tally& t)
{
    t.check(on(), testName, "HDR output is not on (vr_flat_hdr_force 1 or 2, in flat-screen play with Tone Mapping)");
    if (!on())
    {
        return;
    }
    GLint format = 0;
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, st.target.tex);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_INTERNAL_FORMAT, &format);
    t.check(format == GL_RGBA16F, testName, "the window's target is not RGBA16F");
    t.check(flatlook::floatScene(), testName, "the scene is not float");
    t.check(st.resolves > 0, testName, "no frame resolved");
    const int                 w = st.target.width;
    const int                 h = st.target.height;
    za::Vector<float>         hdr;
    za::Vector<unsigned char> sdr;
    hdr.resize(static_cast<size_t>(w) * h * 4);
    sdr.resize(static_cast<size_t>(w) * h * 4);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, st.target.fbo);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_FLOAT, hdr.data());
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, sdr.data());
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

// vr_flathdr_test match: the frame's SDR picture (HDR off: GL's back buffer, as the game shows it on an SDR screen)
// against the same view's HDR output (vr_flat_hdr_force 2: the present's mapping into a float image, as the bridge's
// scRGB swapchain gets it) mapped back to SDR at paper white: (scRGB * 80 / paper white)^(1 / gamma). What is under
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
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);
    glReadPixels(0, 0, ts.sdrW, ts.sdrH, GL_RGBA, GL_UNSIGNED_BYTE, ts.sdr.data());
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
    if (!t.check(img.ensure(w, h, gfx::RenderTargetFormat{.internalFormat = GL_RGBA32F}, "vr flat hdr match"),
                 testName,
                 "the match's target"))
    {
        return;
    }
    drawPresentPass(st.target.tex, img.fbo, w, h, false);
    const size_t      n = static_cast<size_t>(w) * h;
    za::Vector<float> hdr;
    hdr.resize(n * 4);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, img.fbo);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_FLOAT, hdr.data());
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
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

void testStep()
{
    Test& ts = st.test;
    if (!ts.running)
    {
        return;
    }
    ts.frames++;
    if (ts.phase == 0)
    {
        if (on() && st.resolves >= 3)
        {
            ts.phase = 3; // (the chain checked at this frame's resolve: GL's back buffer before any swap)
        }
    }
    else if (ts.phase == 1)
    {
        if (d3dbridge::hdr() && d3dbridge::presents() >= ts.presentsAt + 2)
        {
            d3dbridge::requestCheck();
            ts.phase = 2;
        }
    }
    else if (ts.phase == 5 && ts.frames >= 10)
    {
        // (vr_flathdr_test off: vr_flat_hdr 0, or Auto on a hidden window or an SDR screen: nothing of HDR runs)
        ts.tally.check(!on(), testName, "HDR output is on");
        ts.tally.check(!st.target.fbo, testName, "the float target was made");
        ts.tally.check(!d3dbridge::running() && !d3dbridge::hdr(), testName, "the bridge presents");
        ts.tally.check(st.resolves == 0 && st.presentDraws == 0, testName, "HDR passes ran");
        ts.running = false;
        ts.tally.verdict(testName);
        return;
    }
    else if (ts.phase == 2 && d3dbridge::checked())
    {
        ts.tally.check(d3dbridge::hdr(), testName, "the bridge's swapchain is not scRGB");
        ts.tally.check(d3dbridge::differing() == 0, testName, "the presented scRGB image is not GL's target mapped");
        if (ts.thenOff)
        {
            // (switch: Windows HDR turned off while the bridge presents: back to the SDR swapchain, GL's image)
            Cvar_SetValueQuick(&vr_flat_hdr_force, 0.f);
            ts.phase = 6;
            return;
        }
        ts.running = false;
        ts.tally.verdict(testName);
        return;
    }
    else if (ts.phase == 6 && !on() && d3dbridge::running() && !d3dbridge::hdr())
    {
        ts.presentsAt = d3dbridge::presents();
        ts.phase      = 7;
    }
    else if (ts.phase == 7 && d3dbridge::presents() >= ts.presentsAt + 2)
    {
        d3dbridge::requestCheck();
        ts.phase = 8;
    }
    else if (ts.phase == 8 && d3dbridge::checked())
    {
        ts.tally.check(!d3dbridge::hdr(), testName, "the swapchain stayed scRGB after HDR went off");
        ts.tally.check(d3dbridge::differing() == 0, testName, "the SDR present after HDR is not GL's image");
        ts.running = false;
        ts.tally.verdict(testName);
        return;
    }
    if (ts.frames > 600)
    {
        ts.tally.check(false, testName, ts.phase == 0 ? "timed out waiting for HDR frames" : "timed out waiting for the bridge");
        ts.running = false;
        ts.tally.verdict(testName);
    }
}

QVR_DEBUG_CMD void test_f()
{
    st.test = Test{};
    if (!ensurePrograms())
    {
        st.test.tally.check(false, testName, "the programs failed");
        st.test.tally.verdict(testName);
        return;
    }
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
    queryDisplay();
    Con_Printf(
        "vr_flathdr_info: screen %s (peak %.0f nits, full frame %.0f), window %s; HDR output %s (vr_flat_hdr %g, "
        "force %d); paper white %.0f, peak %.0f nits; bridge %s, presenting %s; resolves %lld, present draws %lld%s%s\n",
        st.display.known ? (st.display.hdr ? "Windows HDR on" : "SDR") : "unknown",
        st.display.maxNits,
        st.display.fullNits,
        windowShown() ? "shown" : "hidden",
        on() ? "on" : "off",
        vr_flat_hdr.value,
        force(),
        paperWhite(),
        peak(),
        d3dbridge::running() ? "running" : "not running",
        d3dbridge::hdr() ? "scRGB" : "SDR",
        st.resolves,
        st.presentDraws,
        unavailableReason() ? "; " : "",
        unavailableReason() ? unavailableReason() : "");
    Con_Printf("vr_flathdr_info: GPU per frame: SDR resolve %.3f ms, scRGB present pass %.3f ms (means of %lld, %lld)\n",
               st.resolveTime.meanMs(),
               st.presentTime.meanMs(),
               st.resolveTime.count,
               st.presentTime.count);
}

} // namespace

bool on()
{
    return st.frameOn;
}

qvk_image windowTarget()
{
    return {}; // (st.target: OpenGL's still)
}

qvk_image postTarget()
{
    st.written = st.written || st.frameOn;
    return windowTarget();
}

bool wantsBridge()
{
    return st.frameOn && force() != 2;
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
    return {}; // (st.target: OpenGL's still)
}

const char* unavailableReason()
{
#ifndef QVR_FLATHDR_DXGI
    return "Only on Windows.";
#else
    if (const char* why = d3dbridge::probe())
    {
        return why;
    }
    if (const char* why = d3dbridge::failure())
    {
        return why;
    }
    if (vr_flat_tonemap.value <= 0.f)
    {
        return "Needs Tone Mapping (Graphics).";
    }
    return nullptr;
#endif
}

void drawTarget(qvk_cmd* /* c */, int w, int h, float gain)
{
    if (!ensurePrograms() || !st.target.fbo)
    {
        return;
    }
    drawPresentPass(st.target.tex, GL_BoundDrawFramebuffer(), w, h, false, gain);
    st.presentDraws++;
}

float brightest()
{
    const Mapping mp = mapping();
    return za::pow(mp.top, mp.g) * mp.m;
}

void drawSdr(qvk_cmd* /* c */)
{
    if (!ensurePrograms() || !st.target.fbo)
    {
        return;
    }
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, GL_BoundDrawFramebuffer());
    glViewport(0, 0, st.target.width, st.target.height);
    GL_UseProgram(st.sdrProgram);
    GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, st.target.tex);
    GL_Uniform4fFunc(0, sdrKnee, tonemap::white, 0.f, 0.f);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void drawForPresent(qvk_cmd* /* c */, int w, int h)
{
    const GLuint fbo = GL_BoundDrawFramebuffer();
    if (!ensurePrograms())
    {
        return;
    }
    if (!st.fresh || !st.target.fbo)
    {
        // (a frame drawn into GL's back buffer, the loading panel's: its SDR colours at paper white)
        if (!st.target.ensure(w, h, gfx::RenderTargetFormat{.internalFormat = GL_RGBA16F}, "vr flat hdr target"))
        {
            return;
        }
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, st.target.fbo);
        GL_BlitFramebufferFunc(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }
    st.fresh = false;
    st.presentTime.begin();
    drawPresentPass(st.target.tex, fbo, w, h, true);
    st.presentTime.end();
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
    st.presentDraws++;
}

void init()
{
    Cmd_AddCommand("vr_flathdr_info", info_f);
    Cmd_AddCommand("vr_flathdr_test", test_f);
}

} // namespace qvr::flathdr

using namespace qvr;

// GL_BeginRendering: this frame's choice (the window's screen asked again now and then), the float target made.
extern "C" void VR_FlatHdrFrame(void)
{
    flathdr::testStep();
    const double now = Sys_DoubleTime();
    // (a hidden window, a test run's, never asks unless forced: Auto is off there)
    if (vr_flat_hdr.value > 0.f && (flathdr::windowShown() || flathdr::force()) && now >= flathdr::st.nextQuery)
    {
        flathdr::st.nextQuery = now + 1.0;
        flathdr::queryDisplay();
    }
    flathdr::st.written = false;
    flathdr::st.frameOn = flathdr::wanted() && flathdr::ensurePrograms() &&
                          flathdr::st.target.ensure(vid.width,
                                                    vid.height,
                                                    gfx::RenderTargetFormat{.internalFormat = GL_RGBA16F},
                                                    "vr flat hdr target");
    if (!flathdr::st.frameOn && flathdr::st.target.fbo && !d3dbridge::hdr())
    {
        flathdr::st.target.destroy(); // (off: its memory back; kept while the bridge still presents scRGB)
    }
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
}

// GL_EndRendering, after the post-process and the tools' windows: the SDR picture into GL's back buffer (screenshots,
// GL's own present when the bridge can't).
extern "C" void VR_FlatHdrResolve(void)
{
    flathdr::State& st = flathdr::st;
    if (!st.frameOn || !st.written)
    {
        flathdr::matchSdr(); // (vr_flathdr_test match: the SDR frame's back buffer)
        return;
    }
    st.resolveTime.begin();
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
    flathdr::drawSdr(nullptr);
    st.resolveTime.end();
    st.fresh = true;
    st.resolves++;
    flathdr::Test& ts = st.test;
    if (ts.running && ts.phase == 21 && st.resolves >= ts.resolvesAt + 3)
    {
        flathdr::testMatch(ts.tally);
        ts.running = false;
        ts.tally.verdict(flathdr::testName);
        return;
    }
    if (ts.running && ts.phase == 3)
    {
        flathdr::testChain(ts.tally);
        if (!flathdr::wantsBridge())
        {
            ts.running = false;
            ts.tally.verdict(flathdr::testName);
            return;
        }
        ts.phase      = 1;
        ts.presentsAt = d3dbridge::presents();
    }
}
