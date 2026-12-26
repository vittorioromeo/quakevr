// vr_dlss.cpp -- NVIDIA DLSS in flat-screen play (vr_dlss.hpp; docs/vr-port/TEMPORAL.md 9a.7).

#include "vr_api_runtime.h" // (VR_StartupTracing: NGX's start waited for only after the start-up)
#include "vr_dlss.hpp"
#include "vr_d3dbridge.hpp"

#if defined(_WIN32) && !defined(__ANDROID__)
    #include "q_windows.h"
    #include <d3d12.h>
    #include "dlss/qvr_dlss_abi.h"
    #define QVR_DLSS 1
#endif

#include "q_types.h"
#include "cvar_type.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "q_gl.h"
#include "console.h"
#include "screen.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "vr_glutil.hpp"
#include "vr_profile.hpp" // (the evaluation's parts: dlss inputs, d3d, output)
#include "vr_flatplay.hpp"
#include "vr_temporal.hpp"
#include "vr_testkit.hpp"
#include "vr_upscale.hpp" // (vr_dlss_test: the sharpen passes after DLSS)
#include "vr_api_render.h"
#include "vr_api_fs.h"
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

// DLSS's inputs into its shared textures: the depth (the depth/stencil texture's) into the R32F one, the scene's colour
// and the motion with every texel that is not a number made 0. One such texel stays in DLSS's own history and spreads
// over the view, black until its feature is made again (vid_restart); the TAA's resolve drops them the same way.
constexpr const char* depthCopyCs = R"(#version 430
layout(local_size_x = 16, local_size_y = 16) in;
layout(binding = 0) uniform sampler2D Depth;
layout(binding = 1) uniform sampler2D Color;
layout(binding = 2) uniform sampler2D Motion;
layout(binding = 0, r32f) uniform writeonly image2D DepthOut;
layout(binding = 1, rgba16f) uniform writeonly image2D ColorOut;
layout(binding = 2, rg16f) uniform writeonly image2D MotionOut;
void main()
{
    ivec2 p = ivec2(gl_GlobalInvocationID.xy);
    if (any(greaterThanEqual(p, imageSize(DepthOut))))
        return;
    imageStore(DepthOut, p, vec4(texelFetch(Depth, p, 0).r));
    vec4 c = texelFetch(Color, p, 0);
    if (any(isnan(c)) || any(isinf(c)))
        c = vec4(0.0, 0.0, 0.0, 1.0);
    imageStore(ColorOut, p, clamp(c, vec4(-65504.0), vec4(65504.0)));
    vec2 m = texelFetch(Motion, p, 0).rg;
    if (any(isnan(m)) || any(isinf(m)))
        m = vec2(0.0);
    imageStore(MotionOut, p, vec4(m, 0.0, 0.0));
}
)";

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
        d3dbridge::Shared color, depth, motion, mask, out;
        int               colorFormat  = 0; // the scene's GL internal format the shared colour was made for
        GLuint            lastColorTex = 0; // scene color texture whose internal format is cached in colorFormat
        int               featureKey   = 0; // its last pass's mode and flags (0: none yet; evaluate)
        bool              blitVerified = false;
        GLuint            outFbo       = 0; // a framebuffer on `out` (VR_DlssOutput)
        ViewStats         stats;
    };
    View   views[kViews];
    GLuint readFbo = 0, drawFbo = 0;
    // This view's result still in its output texture, not in the scene's colour (pendingInto): VR_DlssOutput,
    // VR_DlssSettle (R_WarpScaleView, right after). Null: it is in the scene, or DLSS drew nothing.
    const View* pending       = nullptr;
    GLuint      pendingInto   = 0;
    GLuint      depthProgram  = 0;
    bool        programFailed = false;
    using CopyImageFn         = void(
        APIENTRY*)(GLuint, GLenum, GLint, GLint, GLint, GLint, GLuint, GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei);
    CopyImageFn copyImage        = nullptr;
    bool        copyImageChecked = false;
    bool        drawn            = false; // DLSS wrote this frame's view
    bool        probe            = false; // vr_dlss_probe: the next evaluation prints a few texels
    unsigned    evals            = 0;
    unsigned    fails            = 0;
    unsigned    resizeIdles = 0; // splitfix: the GPU's work waited for before a view's textures or feature made again
    int         lastRenderW = 0, lastRenderH = 0, lastOutW = 0, lastOutH = 0;
    DlssTest    test;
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
        d.api      = nullptr;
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

[[nodiscard]] bool ensureProgram();

// ... then the device and NGX (once, the first time DLSS is chosen). NGX's own start (about 2 s: most of the game's
// start-up when the config chooses DLSS, at its first redraw; startupfast) runs on a job thread: while the start-up
// trace runs DLSS is "starting" (the loading frames drawn without it); after it, the first ask waits for it.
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
    if (!d3dbridge::startDevice())
    {
        return; // (d3dbridge::failure() says why)
    }
    (void)ensureProgram();                    // (here and not at the first view: that is a frame in play)
    void* const device = d3dbridge::device(); // (the D3D12 device is free-threaded; NGX's other calls wait for this)
    d.initPending      = true;
    d.initDone.storeRelease(false);
    d.initThread = za::Thread{[device]
    {
        d.initResult = d.api->init(device, d.initDir, d.why, sizeof(d.why));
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
        case 5:
            return kNoDll;
        case 6:
            return kNoModule;
        default:
            break;
    }
    if (const char* why = d3dbridge::probe())
    {
        return why;
    }
#ifdef QVR_DLSS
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
    if (const char* why = d3dbridge::failure())
    {
        return why;
    }
    return d.failed ? d.why : nullptr;
}

[[nodiscard]] bool ensureProgram()
{
    if (!d.depthProgram && !d.programFailed)
    {
        const GLuint cs = GL_CreateShaderFunc(GL_COMPUTE_SHADER);
        VR_GLShaderSource(cs, 1, &depthCopyCs);
        GL_CompileShaderFunc(cs);
        if (gfx::compiled(cs, "vr dlss depth copy"))
        {
            d.depthProgram = gfx::linkProgram(0, cs, "vr dlss depth copy");
        }
        else
        {
            GL_DeleteShaderFunc(cs);
        }
        d.programFailed = !d.depthProgram;
    }
    return d.depthProgram != 0;
}

#ifdef QVR_DLSS
void fail(const char* what)
{
    q_snprintf(d.why, sizeof(d.why), "%s", what);
    d.failed = true;
    d.fails++;
    Con_Printf("dlss: %s\n", d.why);
}

// A view's shared inputs at the render size, the output at the view's (made again on a change)
[[nodiscard]] bool ensureTargets(Dlss::View& v, int rw, int rh, int ow, int oh, int colorFormat)
{
    if (v.color.w == rw && v.color.h == rh && v.out.w == ow && v.out.h == oh && v.colorFormat == colorFormat && v.out.d3d)
    {
        return true;
    }
    v.colorFormat  = colorFormat;
    v.blitVerified = false;
    // splitfix: the old ones may still be in the GPU's work: this view's last DLSS pass (its NGX feature, which the
    // module makes again at the new sizes), frame generation's (the depth and motion) or the present thread's. A
    // texture released under them was the device removed (0x887A0005) as a third seat joined his splitscreen game (the
    // tiles' sizes changed under DLSS and frame generation): the window's present then stopped (frozen, sound going
    // on). A resize is rare (a seat joining or leaving, the window or the mode changed): the GPU's work finished first.
    if (v.color.d3d || v.out.d3d)
    {
        d3dbridge::idle();
        d.resizeIdles++;
    }
    // (the inputs are written by GL's compute passes, the output by DLSS: unordered-access)
    const bool ok = d3dbridge::makeShared(v.color, rw, rh, DXGI_FORMAT_R16G16B16A16_FLOAT, true) &&
                    d3dbridge::makeShared(v.depth, rw, rh, DXGI_FORMAT_R32_FLOAT, true) &&
                    d3dbridge::makeShared(v.motion, rw, rh, DXGI_FORMAT_R16G16_FLOAT, true) &&
                    d3dbridge::makeShared(v.mask, rw, rh, DXGI_FORMAT_R8_UNORM, true) &&
                    d3dbridge::makeShared(v.out, ow, oh, DXGI_FORMAT_R16G16B16A16_FLOAT, true);
    if (!ok)
    {
        fail("Couldn't make DLSS's shared textures.");
        return false;
    }
    if (!d.readFbo)
    {
        GL_GenFramebuffersFunc(1, &d.readFbo);
        GL_GenFramebuffersFunc(1, &d.drawFbo);
    }
    if (!v.outFbo)
    {
        GL_GenFramebuffersFunc(1, &v.outFbo);
    }
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, v.outFbo);
    GL_FramebufferTexture2DFunc(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, v.out.gl, 0);
    return true;
}

// src (a texture, or the read framebuffer as bound) into a shared texture, the same rows (both APIs see the same
// memory: GL's bottom-up v and D3D's top-down y agree there)
void blitInto(GLuint srcTex, GLuint srcFbo, GLuint dstTex, int w, int h)
{
    if (srcTex)
    {
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, d.readFbo);
        GL_FramebufferTexture2DFunc(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, srcTex, 0);
    }
    else
    {
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, srcFbo);
    }
    glReadBuffer(GL_COLOR_ATTACHMENT0);
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, d.drawFbo);
    GL_FramebufferTexture2DFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, dstTex, 0);
    GL_BlitFramebufferFunc(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
}
#endif

void testFrame();

} // namespace

const char* unavailableReason()
{
    // (only the cheap checks: building a menu row (the Scaling page, Search, the Save Default warm-up) never starts NGX,
    // about 3 s, also in a headset session; flat-screen rendering starts it (active()), then its result shows here)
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
    return picked() && !reason(full);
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
    d.drawn   = false;
    d.pending = nullptr;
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
    if (d.initPending || ow <= 0 || oh <= 0 || rw <= 0 || rh <= 0 || in.view < 0 || in.view >= kViews || !ensureProgram())
    {
        return false;
    }
    // (in.target's, by OpenGL's names while the scene has them; the motion vectors and the reactive marks have none)
    const GLuint sceneFbo = framebufs.scene.fbo, colorTex = framebufs.scene.color_tex,
                 depthTex  = framebufs.scene.depth_stencil_tex;
    const GLuint motionTex = 0, maskTex = 0, maskProgram = 0;
    Dlss::View&  v           = d.views[in.view];
    GLint        colorFormat = v.colorFormat;
    // Query internal format only when the scene colour texture handle or dimensions change (avoids a synchronous GL
    // query stalling the driver thread every frame).
    if (colorTex != v.lastColorTex || colorFormat == 0 || v.color.w != rw || v.color.h != rh || v.out.w != ow ||
        v.out.h != oh)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, colorTex);
        glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_INTERNAL_FORMAT, &colorFormat);
        v.lastColorTex = colorTex;
    }
    if (!ensureTargets(v, rw, rh, ow, oh, colorFormat))
    {
        return false;
    }
    const bool hdr = colorFormat == GL_RGBA16F || colorFormat == GL_RGBA32F || colorFormat == GL_R11F_G11F_B10F;
    // (splitfix: the module makes the view's feature again on another mode or flags: the GPU done with the old one)
    const int featureKey = mode() * 8 + (hdr ? 1 : 0) + (in.reversedZ ? 2 : 0) + 4;
    if (v.featureKey != 0 && v.featureKey != featureKey)
    {
        d3dbridge::idle();
        d.resizeIdles++;
    }
    v.featureKey = featureKey;

    if (!d.copyImageChecked)
    {
        d.copyImageChecked = true;
        d.copyImage        = reinterpret_cast<Dlss::CopyImageFn>(wglGetProcAddress("glCopyImageSubData"));
    }
    const bool canCopyColor = d.copyImage && colorFormat == GL_RGBA16F;

    // the inputs into the shared textures (GL's turn)
    {
        QVR_PROFILE("dlss inputs");
        if (!d3dbridge::lockForGL())
        {
            fail("Couldn't lock DLSS's inputs for GL.");
            return false;
        }
        const GLuint groupsX = static_cast<GLuint>((rw + 15) / 16), groupsY = static_cast<GLuint>((rh + 15) / 16);
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, depthTex);
        if (maskProgram)
        {
            // Write the reactive mask directly into DLSS's shared R8 texture (skips intermediate maskTex + blit).
            GL_UseProgram(maskProgram);
            glTexParameteri(GL_TEXTURE_2D, GL_DEPTH_STENCIL_TEXTURE_MODE, GL_STENCIL_INDEX);
            GL_BindImageTextureFunc(3, v.mask.gl, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_R8);
            GL_DispatchComputeFunc(groupsX, groupsY, 1);
            glTexParameteri(GL_TEXTURE_2D, GL_DEPTH_STENCIL_TEXTURE_MODE, GL_DEPTH_COMPONENT);
        }
        else if (maskTex)
        {
            if (d.copyImage)
            {
                d.copyImage(maskTex, GL_TEXTURE_2D, 0, 0, 0, 0, v.mask.gl, GL_TEXTURE_2D, 0, 0, 0, 0, rw, rh, 1);
            }
            else
            {
                blitInto(maskTex, 0, v.mask.gl, rw, rh);
            }
        }
        GL_UseProgram(d.depthProgram);
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, colorTex);
        GL_BindNative(GL_TEXTURE2, GL_TEXTURE_2D, motionTex);
        GL_BindImageTextureFunc(0, v.depth.gl, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_R32F);
        GL_BindImageTextureFunc(1, v.color.gl, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA16F);
        GL_BindImageTextureFunc(2, v.motion.gl, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RG16F);
        GL_DispatchComputeFunc(groupsX, groupsY, 1);
        GL_MemoryBarrierFunc(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_TEXTURE_FETCH_BARRIER_BIT);
        GL_BindImageTextureFunc(0, 0, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_R32F);
        GL_BindImageTextureFunc(1, 0, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA16F);
        GL_BindImageTextureFunc(2, 0, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RG16F);
        if (maskProgram)
        {
            GL_BindImageTextureFunc(3, 0, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_R8);
        }
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
        QVR_PROFILE("dlss unlock");
        d3dbridge::unlockForD3D();
    }

    // DLSS (D3D's turn)
    {
        QVR_PROFILE("dlss d3d");
        void* list = d3dbridge::commands();
        if (!list)
        {
            fail("Couldn't record DLSS's Direct3D 12 commands.");
            return false;
        }
        QvrDlssEval e        = {};
        e.commandList        = list;
        e.color              = v.color.d3d;
        e.depth              = v.depth.d3d;
        e.motion             = v.motion.d3d;
        e.mask               = (maskProgram != 0 || maskTex != 0) ? v.mask.d3d : nullptr;
        e.output             = v.out.d3d;
        e.renderWidth        = rw;
        e.renderHeight       = rh;
        e.outputWidth        = ow;
        e.outputHeight       = oh;
        const float sign     = vr_flat_dlss_jitter_sign.value < 0.f ? -1.f : 1.f;
        e.jitterX            = sign * in.jitterX;
        e.jitterY            = sign * in.jitterY;
        e.mvScaleX           = static_cast<float>(rw);
        e.mvScaleY           = static_cast<float>(rh);
        e.reset              = in.reset ? 1 : 0;
        e.mode               = mode();
        e.hdr                = hdr ? 1 : 0;
        e.depthInverted      = in.reversedZ ? 1 : 0;
        e.view               = in.view;
        char       why[192]  = {};
        const bool evaluated = d.api->evaluate(&e, why, sizeof(why)) == 0;
        if (!d3dbridge::submit() || !evaluated)
        {
            fail(evaluated ? "Couldn't submit DLSS's Direct3D 12 commands." : why);
            return false;
        }
    }

    // the result into the scene, at the view's size (GL's turn): copied only if the warp needs it there (pending; the
    // first one after the textures are made is, and checked)
    QVR_PROFILE("dlss output");
    if (!d3dbridge::lockForGL())
    {
        fail("Couldn't lock DLSS's output for GL.");
        return false;
    }
    const bool checkBlit = !v.blitVerified;
    if (checkBlit)
    {
        while (glGetError() != GL_NO_ERROR)
        {
        }
    }
    if (canCopyColor && !checkBlit && !d.probe)
    {
        d.pending     = &v;
        d.pendingInto = colorTex;
    }
    else if (canCopyColor)
    {
        // Direct GPU-to-GPU copy: avoids FBO binds, attachment swaps, and the scissor-state glIsEnabled sync.
        d.copyImage(v.out.gl, GL_TEXTURE_2D, 0, 0, 0, 0, colorTex, GL_TEXTURE_2D, 0, 0, 0, 0, ow, oh, 1);
    }
    else
    {
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, d.readFbo);
        GL_FramebufferTexture2DFunc(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, v.out.gl, 0);
        glReadBuffer(GL_COLOR_ATTACHMENT0);
        // (into the scene's colour alone: the scene framebuffer also holds the motion target, made at the render size,
        // which limits a draw into it to that size)
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, d.drawFbo);
        GL_FramebufferTexture2DFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorTex, 0);
        const GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST); // (a blit is scissored: the view's render-size scissor)
        glDisable(GL_SCISSOR_TEST);
        GL_BlitFramebufferFunc(0, 0, ow, oh, 0, 0, ow, oh, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        if (scissor)
        {
            glEnable(GL_SCISSOR_TEST);
        }
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
    }
    const GLenum err = checkBlit ? glGetError() : GL_NO_ERROR;
    if (checkBlit && err == GL_NO_ERROR)
    {
        v.blitVerified = true;
    }
    if (d.probe)
    {
        // (vr_dlss_probe: DLSS's output and the scene after the copy, near the top right corner and the middle)
        d.probe            = false;
        float     px[4][4] = {};
        const int xs[2]    = {ow - 8, ow / 2};
        const int ys[2]    = {oh - 8, oh / 2};
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, d.readFbo);
        GL_FramebufferTexture2DFunc(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, v.out.gl, 0);
        glReadBuffer(GL_COLOR_ATTACHMENT0);
        for (int i = 0; i < 2; i++)
        {
            GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, d.readFbo);
            glReadPixels(xs[i], ys[i], 1, 1, GL_RGBA, GL_FLOAT, px[i]);
            GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, sceneFbo);
            glReadBuffer(GL_COLOR_ATTACHMENT0);
            glReadPixels(xs[i], ys[i], 1, 1, GL_RGBA, GL_FLOAT, px[i + 2]);
        }
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
        Con_Printf(
            "dlss_probe: out top-right %.3f %.3f %.3f, middle %.3f %.3f %.3f; scene top-right %.3f %.3f %.3f, "
            "middle %.3f %.3f %.3f\n",
            px[0][0],
            px[0][1],
            px[0][2],
            px[1][0],
            px[1][1],
            px[1][2],
            px[2][0],
            px[2][1],
            px[2][2],
            px[3][0],
            px[3][1],
            px[3][2]);
    }
    // Note: no unlockForD3D() needed here; nothing on D3D12 reads v.out.d3d until next frame's evaluate(), which
    // already calls unlockForD3D() after copying inputs. Skipping it avoids an unnecessary mid-frame glFlush().
    if (err != GL_NO_ERROR)
    {
        char what[64];
        q_snprintf(what, sizeof(what), "DLSS's result not copied back (GL error 0x%04X).", err);
        fail(what);
        return false;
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
    f.depth        = v.depth.d3d;
    f.motion       = v.motion.d3d;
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
        const char* const expected[] = {"Not an NVIDIA", "GL_EXT_memory_object_win32", "nvngx_dlss.dll", "qvr_dlss.dll"};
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

} // namespace qvr::dlss

// R_SceneDrawnSize: DLSS wrote this frame's view at the window view's size (the warp takes it as native).
extern "C" int VR_DlssDrawn(void)
{
    return qvr::dlss::d.drawn ? 1 : 0;
}

// R_WarpScaleView: this view's DLSS result where DLSS wrote it, a texture of the view's size (GL's until the next
// view's inputs are handed over). 0: the scene's colour holds the view.
extern "C" qvk_tex VR_DlssOutput(void)
{
    const qvr::dlss::Dlss::View* v = qvr::dlss::d.pending;

    return v ? v->out.gl : 0u;
}

// ... copied into the scene's colour, for what reads it there.
extern "C" void VR_DlssSettle(void)
{
    qvr::dlss::Dlss& d = qvr::dlss::d;
    if (const qvr::dlss::Dlss::View* v = d.pending)
    {
        d.copyImage(v->out.gl, GL_TEXTURE_2D, 0, 0, 0, 0, d.pendingInto, GL_TEXTURE_2D, 0, 0, 0, 0, v->out.w, v->out.h, 1);
        d.pending = nullptr;
    }
}
