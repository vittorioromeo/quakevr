// vr_flathdr.cpp -- see vr_flathdr.hpp.

#include "vr_flathdr.hpp"
#include "vr_d3dbridge.hpp"
#include "vr_dlssfg.hpp"
#include "vr_flatlook.hpp"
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
// The shoulder starts at paper white, or lower on a screen whose peak is near it (at most 0.6 of the peak), and turns
// the brightest whiter as it nears the peak (vr_flat_hdr_whiten of the way to white), as the SDR curve does past 1.
constexpr float shoulderShare = 0.6f;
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
constexpr const char* presentFs = R"(#version 430
layout(binding = 0) uniform sampler2D Src;
layout(location = 0) uniform vec4 Map;   // paper white / 80, the peak / paper white, the shoulder's start, 1: flip
layout(location = 1) uniform vec4 Curve; // decode gamma, whiten
layout(location = 0) out vec4 Out;
void main()
{
    ivec2 size = textureSize(Src, 0);
    ivec2 p = ivec2(gl_FragCoord.xy);
    if (Map.w > 0.0)
        p.y = size.y - 1 - p.y;
    p = clamp(p, ivec2(0), size - 1);
    vec3 l = pow(max(texelFetch(Src, p, 0).rgb, 0.0), vec3(Curve.x));
    float m = max(l.r, max(l.g, l.b));
    float s = Map.z;
    if (m > s)
    {
        float span = Map.y - s;
        float top = s + span * (1.0 - exp(-(m - s) / span));
        l = mix(l * (top / m), vec3(top), Curve.y * (top - s) / span);
    }
    Out = vec4(l * Map.x, 1.0);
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
    if (vr_flat_hdr.value <= 0.f || !flatlook::floatScene() || dlssfg::wanted())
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

// The present's mapping: m paper white / 80, p the peak / paper white, s the shoulder's start, g the decode gamma,
// w the whitening at the peak.
struct Mapping
{
    float m, p, s, g, w;
};
[[nodiscard]] Mapping mapping()
{
    const float paper = paperWhite();
    const float p     = za::max(peak() / paper, 0.05f);
    return {paper / scRgbNits,
            p,
            za::min(1.f, shoulderShare * p),
            za::clamp(vr_flat_hdr_gamma.value, 1.f, 3.f),
            za::clamp(vr_flat_hdr_whiten.value, 0.f, 1.f)};
}

// One pixel through the present's mapping (the shader's, on the CPU).
void mapPixel(const float in[3], float out[3], const Mapping& mp)
{
    float l[3];
    for (int i = 0; i < 3; i++)
    {
        l[i] = za::pow(za::max(in[i], 0.f), mp.g);
    }
    const float mx = za::max(l[0], za::max(l[1], l[2]));
    if (mx > mp.s)
    {
        const float span = mp.p - mp.s;
        const float top  = mp.s + span * (1.f - za::exp(-(mx - mp.s) / span));
        const float w    = mp.w * (top - mp.s) / span;
        for (float& c : l)
        {
            c = c * (top / mx) * (1.f - w) + top * w;
        }
    }
    for (int i = 0; i < 3; i++)
    {
        out[i] = l[i] * mp.m;
    }
}

void drawPresentPass(GLuint srcTex, GLuint fbo, int w, int h, bool flip)
{
    const Mapping mp = mapping();
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, w, h);
    GL_UseProgram(st.presentProgram);
    GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, srcTex);
    GL_Uniform4fFunc(0, mp.m, mp.p, mp.s, flip ? 1.f : 0.f);
    GL_Uniform4fFunc(1, mp.g, mp.w, 0.f, 0.f);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

// The SDR curve on the CPU (QvrTonemap at sdrKnee, the white point), for the test's check of the back buffer.
void sdrPixel(const float in[3], float out[3])
{
    const float k    = sdrKnee;
    const float wp   = tonemap::white;
    float       c[3] = {za::max(in[0], 0.f), za::max(in[1], 0.f), za::max(in[2], 0.f)};
    const float m    = za::max(c[0], za::max(c[1], c[2]));
    if (m <= k)
    {
        for (int i = 0; i < 3; i++)
        {
            out[i] = c[i];
        }
        return;
    }
    const float t    = (m - k) / (1.f - k);
    const float w    = (wp - k) / (1.f - k);
    const float top  = k + (1.f - k) * za::min(t * (1.f + t / (w * w)) / (1.f + t), 1.f);
    const float over = za::clamp((m - 1.f) / (wp - 1.f), 0.f, 1.f) * 0.8f;
    for (int i = 0; i < 3; i++)
    {
        out[i] = za::clamp(c[i] * (top / m) * (1.f - over) + top * over, 0.f, 1.f);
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
    t.check(za::fabs(out[0][0] - paper) < 1e-3f && za::fabs(out[0][1] - paper) < 1e-3f,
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

unsigned windowTarget()
{
    return st.frameOn ? st.target.fbo : 0u;
}

unsigned postTarget()
{
    if (!st.frameOn)
    {
        return 0u;
    }
    st.written = true;
    return st.target.fbo;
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

void scRgb(const float in[3], float out[3])
{
    mapPixel(in, out, mapping());
}

unsigned sourceFbo(int& w, int& h)
{
    w = st.target.width;
    h = st.target.height;
    return st.target.fbo;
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
    if (dlssfg::wanted())
    {
        return "Off while DLSS Frame Generation runs.";
    }
    if (vr_flat_tonemap.value <= 0.f)
    {
        return "Needs Tone Mapping (Graphics).";
    }
    return nullptr;
#endif
}

void drawForPresent(unsigned fbo, int w, int h)
{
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
        return;
    }
    st.resolveTime.begin();
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, st.target.width, st.target.height);
    GL_UseProgram(st.sdrProgram);
    GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, st.target.tex);
    GL_Uniform4fFunc(0, flathdr::sdrKnee, tonemap::white, 0.f, 0.f);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    st.resolveTime.end();
    st.fresh = true;
    st.resolves++;
    flathdr::Test& ts = st.test;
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
