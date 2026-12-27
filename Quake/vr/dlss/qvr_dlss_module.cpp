// qvr_dlss_module.cpp -- qvr_dlss.dll: NVIDIA DLSS and DLSS Frame Generation (NGX, Vulkan) behind qvr_dlss_abi.h
// (docs/vr-port/TEMPORAL.md 3.3, 9a.7, 9b). SPDX-License-Identifier: MIT (Quake VR's own code, not the engine's GPL).
//
// Only our code: no NVIDIA header, library or object is built in (qvr_ngx_abi.h holds our own declarations of the NGX
// interface). At run time the module loads the NGX core that the NVIDIA display driver installs (_nvngx.dll, in the
// folder the driver names in HKLM\SOFTWARE\NVIDIA Corporation\Global\NGXCore, value FullPath) and calls its exports;
// the core then loads NVIDIA's feature DLLs, nvngx_dlss.dll and nvngx_dlssg.dll, from the folder the engine passes
// (next to the exe: never shipped by us; Setup's optional "NVIDIA DLSS" component downloads them from NVIDIA).

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "qvr_dlss_abi.h"
#include "qvr_ngx_abi.h"

namespace
{

using namespace qvr_ngx;

// Quake VR's NGX project ID (any GUID of ours; NVIDIA's custom-engine path)
constexpr const char* kProjectId = "5b3e8f61-2c47-4d9a-9e15-7a0c6d2b4f38";

// The NGX core's exports we call
struct Core
{
    HMODULE dll = nullptr;
    InitProjectIdFn initProjectId = nullptr;
    GetCapabilityParametersFn allocateParameters = nullptr;
    GetCapabilityParametersFn getCapabilityParameters = nullptr;
    DestroyParametersFn destroyParameters = nullptr;
    CreateFeatureFn createFeature = nullptr;
    EvaluateFeatureFn evaluateFeature = nullptr;
    ReleaseFeatureFn releaseFeature = nullptr;
    ShutdownFn shutdown = nullptr;
};

// The Vulkan runtime expects an image description followed by the resource
// kind (zero for an image view) and whether this use writes to it.
struct Resource
{
    QvrDlssImage image;
    unsigned int kind = 0;
    bool writable = false;

    void* parameter() { return image.image ? this : nullptr; }
};
static_assert(sizeof(QvrDlssImage) == 48 && sizeof(Resource) == 56);

// The parameter map holds pointers to these descriptors. Keep them at stable
// addresses for the entire feature lifetime, including across seat changes.
struct Feature
{
    Parameter* params = nullptr;
    Resource color{}, depth{}, motion{}, mask{}, out{};
    Handle* handle = nullptr;
    int renderW = 0, renderH = 0, outW = 0, outH = 0, mode = -1, flags = 0;
};

struct FgFeature
{
    Parameter* params = nullptr;
    Resource color{}, hudless{}, depth{}, motion{}, out{};
    Handle* handle = nullptr;
    int w = 0, h = 0, renderW = 0, renderH = 0;
    int hdr = 0; // its backbuffer's format (QvrDlssFgEval.hdr)
};

struct Module
{
    Core core;
    void* device = nullptr;
    FeatureCommonInfo info{};
    const wchar_t* path = nullptr;
    Parameter* params = nullptr; // capabilities and optimal size only
    Feature features[QVR_DLSS_MAX_VIEWS]; // a view's each (splitscreen: each seat's tile its own history)
    FgFeature fg;
    // Frame generation's matrices: view to clip, clip to view, clip to lens clip, clip to previous clip, previous clip
    // to clip (NGX reads them through pointers while the evaluation is recorded)
    float fgMatrices[5][16] = {};
};
Module m; // seat-shared: the one window's DLSS

void say(char* why, int len, const char* what, Result r)
{
    if(why && len > 0)
    {
        snprintf(why, static_cast<size_t>(len), "%s (NGX 0x%08X)", what, r);
    }
}

void sayPlain(char* why, int len, const char* what)
{
    if(why && len > 0)
    {
        snprintf(why, static_cast<size_t>(len), "%s", what);
    }
}

template <typename Fn>
bool bind(Fn& fn, const char* name)
{
    fn = reinterpret_cast<Fn>(reinterpret_cast<void*>(GetProcAddress(m.core.dll, name)));
    return fn != nullptr;
}

// The driver's NGX core: its folder from the registry (machine-wide, written by the driver's installer), which must be
// inside Windows' own folder (the driver store, or System32 under Wine/Proton) as the driver puts it
bool loadCore(char* why, int whyLen)
{
    if(m.core.dll)
    {
        return true;
    }
    wchar_t dir[MAX_PATH] = {};
    DWORD bytes = sizeof(dir);
    if(RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\NVIDIA Corporation\\Global\\NGXCore", L"FullPath", RRF_RT_REG_SZ,
           nullptr, dir, &bytes) != ERROR_SUCCESS ||
        !dir[0])
    {
        sayPlain(why, whyLen, "no NVIDIA NGX in the driver (an RTX card and a current NVIDIA driver needed)");
        return false;
    }
    wchar_t windows[MAX_PATH] = {};
    const UINT wlen = GetSystemWindowsDirectoryW(windows, MAX_PATH);
    if(!wlen || wlen >= MAX_PATH || _wcsnicmp(dir, windows, wlen) != 0 || (dir[wlen] != L'\\' && dir[wlen] != 0))
    {
        sayPlain(why, whyLen, "NVIDIA NGX's registered folder is outside Windows' folder (not loaded)");
        return false;
    }
    wchar_t path[MAX_PATH + 16];
    const size_t len = wcslen(dir);
    swprintf(path, MAX_PATH + 16, L"%ls%ls_nvngx.dll", dir, (len && dir[len - 1] == L'\\') ? L"" : L"\\");
    m.core.dll = LoadLibraryExW(path, nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(!m.core.dll)
    {
        sayPlain(why, whyLen, "NVIDIA NGX's core (_nvngx.dll) failed to load (update the NVIDIA driver)");
        return false;
    }
    const bool all = bind(m.core.initProjectId, "NVSDK_NGX_VULKAN_Init_ProjectID_Ext") &&
                     bind(m.core.allocateParameters, "NVSDK_NGX_VULKAN_AllocateParameters") &&
                     bind(m.core.getCapabilityParameters, "NVSDK_NGX_VULKAN_GetCapabilityParameters") &&
                     bind(m.core.destroyParameters, "NVSDK_NGX_VULKAN_DestroyParameters") &&
                     bind(m.core.createFeature, "NVSDK_NGX_VULKAN_CreateFeature") &&
                     bind(m.core.evaluateFeature, "NVSDK_NGX_VULKAN_EvaluateFeature") &&
                     bind(m.core.releaseFeature, "NVSDK_NGX_VULKAN_ReleaseFeature") &&
                     bind(m.core.shutdown, "NVSDK_NGX_VULKAN_Shutdown");
    if(!all)
    {
        FreeLibrary(m.core.dll);
        m.core = Core{};
        sayPlain(why, whyLen, "NVIDIA NGX's core lacks a Vulkan entry point (update the NVIDIA driver)");
        return false;
    }
    return true;
}

int perfOf(int mode)
{
    switch(mode)
    {
        case QVR_DLSS_DLAA: return kPerfDlaa;
        case QVR_DLSS_QUALITY: return kPerfMaxQuality;
        case QVR_DLSS_BALANCED: return kPerfBalanced;
        case QVR_DLSS_PERFORMANCE: return kPerfMaxPerf;
        default: return kPerfUltraPerformance;
    }
}

void releaseFeature(Feature& f)
{
    if(f.handle)
    {
        m.core.releaseFeature(f.handle);
    }
    if(f.params)
    {
        m.core.destroyParameters(f.params);
    }
    f = Feature{};
}

void releaseFg()
{
    if(m.fg.handle)
    {
        m.core.releaseFeature(m.fg.handle);
    }
    if(m.fg.params)
    {
        m.core.destroyParameters(m.fg.params);
    }
    m.fg = FgFeature{};
}

int getInt(const char* name)
{
    int v = 0;
    m.params->Get(name, &v);
    return v;
}

int init(const QvrDlssDevice* device, const wchar_t* dllDir, char* why, int whyLen)
{
    if(!loadCore(why, whyLen))
    {
        return 1;
    }
    m.device = device->device;
    m.path = dllDir;
    m.info.pathList.paths = &m.path;
    m.info.pathList.count = 1;
    Result r = m.core.initProjectId(kProjectId, kEngineTypeCustom, "1.2", dllDir, device->instance, device->physical,
                                    m.device, device->instanceProcAddr, device->deviceProcAddr, kApiVersion, &m.info);
    if(failed(r))
    {
        m.device = nullptr;
        say(why, whyLen, "NGX failed to start (update the NVIDIA driver)", r);
        return 1;
    }
    r = m.core.getCapabilityParameters(&m.params);
    if(failed(r) || !m.params)
    {
        m.params = nullptr;
        say(why, whyLen, "NGX's capabilities unreadable", r);
        return 1;
    }
    if(!getInt("SuperSampling.Available"))
    {
        say(why, whyLen,
            getInt("SuperSampling.NeedsUpdatedDriver") ? "DLSS needs a newer NVIDIA driver"
                                                        : "DLSS unsupported here (an RTX card and nvngx_dlss.dll needed)",
            static_cast<Result>(getInt("SuperSampling.FeatureInitResult")));
        return 1;
    }
    return 0;
}

int renderSize(int outW, int outH, int mode, int* renderW, int* renderH)
{
    if(!m.params)
    {
        return 1;
    }
    void* callback = nullptr;
    m.params->Get("DLSSOptimalSettingsCallback", &callback);
    if(!callback)
    {
        return 1; // (a DLSS runtime too old for it)
    }
    m.params->Set("Width", static_cast<unsigned>(outW));
    m.params->Set("Height", static_cast<unsigned>(outH));
    m.params->Set("PerfQualityValue", perfOf(mode));
    m.params->Set("RTXValue", 0); // (older runtimes read it)
    const Result r = reinterpret_cast<OptimalSettingsFn>(callback)(m.params);
    unsigned w = 0, h = 0;
    m.params->Get("OutWidth", &w);
    m.params->Get("OutHeight", &h);
    if(failed(r) || !w || !h)
    {
        return 1;
    }
    *renderW = static_cast<int>(w);
    *renderH = static_cast<int>(h);
    return 0;
}

int evaluate(const QvrDlssEval* e, char* why, int whyLen)
{
    if(!m.params)
    {
        say(why, whyLen, "NGX not started", kFail);
        return 1;
    }
    void* cl = e->commandList;
    const int flags = kFlagMvLowRes | kFlagAutoExposure | (e->hdr ? kFlagIsHdr : 0) | (e->depthInverted ? kFlagDepthInverted : 0);
    if(e->view < 0 || e->view >= QVR_DLSS_MAX_VIEWS)
    {
        say(why, whyLen, "DLSS asked for a view it doesn't have", kFailInvalidParameter);
        return 1;
    }
    Feature& f = m.features[e->view];
    const bool remake = !f.handle || f.renderW != e->renderWidth || f.renderH != e->renderHeight ||
                        f.outW != e->outputWidth || f.outH != e->outputHeight || f.mode != e->mode || f.flags != flags;
    if(remake)
    {
        releaseFeature(f);
        const Result allocation = m.core.allocateParameters(&f.params);
        if(failed(allocation) || !f.params)
        {
            f.params = nullptr;
            say(why, whyLen, "Could not allocate DLSS parameters", allocation);
            return 1;
        }
        f.params->Set("CreationNodeMask", 1u);
        f.params->Set("VisibilityNodeMask", 1u);
        f.params->Set("Width", static_cast<unsigned>(e->renderWidth));
        f.params->Set("Height", static_cast<unsigned>(e->renderHeight));
        f.params->Set("OutWidth", static_cast<unsigned>(e->outputWidth));
        f.params->Set("OutHeight", static_cast<unsigned>(e->outputHeight));
        f.params->Set("PerfQualityValue", perfOf(e->mode));
        f.params->Set("DLSS.Feature.Create.Flags", flags);
        f.params->Set("DLSS.Enable.Output.Subrects", 0);
        const Result r = m.core.createFeature(cl, kFeatureSuperSampling, f.params, &f.handle);
        if(failed(r) || !f.handle)
        {
            releaseFeature(f);
            say(why, whyLen, "DLSS's feature not made", r);
            return 1;
        }
        f.renderW = e->renderWidth;
        f.renderH = e->renderHeight;
        f.outW = e->outputWidth;
        f.outH = e->outputHeight;
        f.mode = e->mode;
        f.flags = flags;
    }
    f.color = Resource{e->color};
    f.depth = Resource{e->depth};
    f.motion = Resource{e->motion};
    f.mask = Resource{e->mask};
    f.out = Resource{e->output, 0, true};
    f.params->Set("Color", f.color.parameter());
    f.params->Set("Output", f.out.parameter());
    f.params->Set("Depth", f.depth.parameter());
    f.params->Set("MotionVectors", f.motion.parameter());
    f.params->Set("DLSS.Input.Bias.Current.Color.Mask", f.mask.parameter());
    f.params->Set("TransparencyMask", static_cast<void*>(nullptr));
    f.params->Set("ExposureTexture", static_cast<void*>(nullptr));
    f.params->Set("Jitter.Offset.X", e->jitterX);
    f.params->Set("Jitter.Offset.Y", e->jitterY);
    f.params->Set("Sharpness", 0.f);
    f.params->Set("Reset", remake || e->reset ? 1 : 0);
    f.params->Set("MV.Scale.X", e->mvScaleX == 0.f ? 1.f : e->mvScaleX);
    f.params->Set("MV.Scale.Y", e->mvScaleY == 0.f ? 1.f : e->mvScaleY);
    f.params->Set("DLSS.Render.Subrect.Dimensions.Width", static_cast<unsigned>(e->renderWidth));
    f.params->Set("DLSS.Render.Subrect.Dimensions.Height", static_cast<unsigned>(e->renderHeight));
    f.params->Set("DLSS.Pre.Exposure", 1.f);
    f.params->Set("DLSS.Exposure.Scale", 1.f);
    const Result r = m.core.evaluateFeature(cl, f.handle, f.params, nullptr);
    if(failed(r))
    {
        say(why, whyLen, "DLSS's evaluation failed", r);
        return 1;
    }
    return 0;
}

int fgAvailable(int* maxCount, char* why, int whyLen)
{
    if(!m.params)
    {
        say(why, whyLen, "NGX not started", kFail);
        return 1;
    }
    if(!getInt("FrameGeneration.Available"))
    {
        say(why, whyLen,
            getInt("FrameGeneration.NeedsUpdatedDriver")
                ? "Frame Generation needs a newer NVIDIA driver"
                : "Frame Generation unsupported here (an RTX 40-series card or newer and nvngx_dlssg.dll needed)",
            static_cast<Result>(getInt("FrameInterpolation.FeatureInitResult")));
        return 1;
    }
    unsigned most = 1;
    if(failed(m.params->Get("DLSSG.MultiFrameCountMax", &most)) || most < 1)
    {
        most = 1;
    }
    *maxCount = static_cast<int>(most > 3 ? 3 : most);
    return 0;
}

// One frame generation parameter of each kind (the values NVIDIA's own Vulkan helper would set from our inputs)
void setUi(const char* name, unsigned v)
{
    m.fg.params->Set(name, v);
}

void setF(const char* name, float v)
{
    m.fg.params->Set(name, v);
}

void setSubrect(const char* prefix, unsigned w, unsigned h)
{
    char name[96];
    snprintf(name, sizeof(name), "DLSSG.%sSubrectBaseX", prefix);
    setUi(name, 0);
    snprintf(name, sizeof(name), "DLSSG.%sSubrectBaseY", prefix);
    setUi(name, 0);
    snprintf(name, sizeof(name), "DLSSG.%sSubrectWidth", prefix);
    setUi(name, w);
    snprintf(name, sizeof(name), "DLSSG.%sSubrectHeight", prefix);
    setUi(name, h);
}


int fgEvaluate(const QvrDlssFgEval* e, char* why, int whyLen)
{
    if(!m.params)
    {
        say(why, whyLen, "NGX not started", kFail);
        return 1;
    }
    void* cl = e->commandList;
    FgFeature& f = m.fg;
    const bool remake = !f.handle || f.w != e->width || f.h != e->height || f.renderW != e->renderWidth ||
                        f.renderH != e->renderHeight || f.hdr != e->hdr;
    if(remake)
    {
        releaseFg();
        const Result allocation = m.core.allocateParameters(&f.params);
        if(failed(allocation) || !f.params)
        {
            f.params = nullptr;
            say(why, whyLen, "Could not allocate Frame Generation parameters", allocation);
            return 1;
        }
        setUi("CreationNodeMask", 1);
        setUi("VisibilityNodeMask", 1);
        setUi("Width", static_cast<unsigned>(e->width));
        setUi("Height", static_cast<unsigned>(e->height));
        setUi("DLSSG.BackbufferFormat", e->backbuffer.format);
        setUi("DLSSG.InternalWidth", static_cast<unsigned>(e->renderWidth));
        setUi("DLSSG.InternalHeight", static_cast<unsigned>(e->renderHeight));
        setUi("DLSSG.DynamicResolution", 0);
        const Result r = m.core.createFeature(cl, kFeatureFrameGeneration, f.params, &f.handle);
        if(failed(r) || !f.handle)
        {
            releaseFg();
            say(why, whyLen, "Frame Generation's feature not made", r);
            return 1;
        }
        f.w = e->width;
        f.h = e->height;
        f.renderW = e->renderWidth;
        f.renderH = e->renderHeight;
        f.hdr = e->hdr;
    }
    f.color = Resource{e->backbuffer};
    f.hudless = Resource{e->hudless};
    f.depth = Resource{e->depth};
    f.motion = Resource{e->motion};
    f.out = Resource{e->output, 0, true};
    void* const none = nullptr;
    f.params->Set("DLSSG.Backbuffer", f.color.parameter());
    f.params->Set("DLSSG.MVecs", f.motion.parameter());
    f.params->Set("DLSSG.Depth", f.depth.parameter());
    f.params->Set("DLSSG.HUDLess", f.hudless.parameter());
    f.params->Set("DLSSG.UI", none);
    f.params->Set("DLSSG.UIAlpha", none);
    f.params->Set("DLSSG.BidirectionalDistortionField", none);
    f.params->Set("DLSSG.OutputInterpolated", f.out.parameter());
    f.params->Set("DLSSG.OutputReal", none);
    f.params->Set("DLSSG.OutputDisableInterpolation", none);

    setUi("DLSSG.MultiFrameCount", static_cast<unsigned>(e->count));
    setUi("DLSSG.MultiFrameIndex", static_cast<unsigned>(e->index));
    float(*mats)[16] = m.fgMatrices;
    memcpy(mats[0], e->viewToClip, sizeof(mats[0]));
    memcpy(mats[1], e->clipToView, sizeof(mats[1]));
    memset(mats[2], 0, sizeof(mats[2]));
    for(int i = 0; i < 4; i++)
    {
        mats[2][i * 5] = 1.f;
    }
    memcpy(mats[3], e->clipToPrevClip, sizeof(mats[3]));
    memcpy(mats[4], e->prevClipToClip, sizeof(mats[4]));
    f.params->Set("DLSSG.CameraViewToClip", static_cast<void*>(mats[0]));
    f.params->Set("DLSSG.ClipToCameraView", static_cast<void*>(mats[1]));
    f.params->Set("DLSSG.ClipToLensClip", static_cast<void*>(mats[2]));
    f.params->Set("DLSSG.ClipToPrevClip", static_cast<void*>(mats[3]));
    f.params->Set("DLSSG.PrevClipToClip", static_cast<void*>(mats[4]));

    setF("DLSSG.JitterOffsetX", e->jitterX);
    setF("DLSSG.JitterOffsetY", e->jitterY);
    setF("DLSSG.MvecScaleX", e->mvScaleX);
    setF("DLSSG.MvecScaleY", e->mvScaleY);
    setF("DLSSG.CameraPinholeOffsetX", 0.f);
    setF("DLSSG.CameraPinholeOffsetY", 0.f);
    setF("DLSSG.CameraPosX", e->pos[0]);
    setF("DLSSG.CameraPosY", e->pos[1]);
    setF("DLSSG.CameraPosZ", e->pos[2]);
    setF("DLSSG.CameraUpX", e->up[0]);
    setF("DLSSG.CameraUpY", e->up[1]);
    setF("DLSSG.CameraUpZ", e->up[2]);
    setF("DLSSG.CameraRightX", e->right[0]);
    setF("DLSSG.CameraRightY", e->right[1]);
    setF("DLSSG.CameraRightZ", e->right[2]);
    setF("DLSSG.CameraFwdX", e->fwd[0]);
    setF("DLSSG.CameraFwdY", e->fwd[1]);
    setF("DLSSG.CameraFwdZ", e->fwd[2]);
    setF("DLSSG.CameraNear", e->nearPlane);
    setF("DLSSG.CameraFar", e->farPlane);
    setF("DLSSG.CameraFOV", e->fovY);
    setF("DLSSG.CameraAspectRatio", e->aspect);
    setUi("DLSSG.ColorBuffersHDR", e->hdr ? 1 : 0); // (scRGB: linear, past 1)
    setUi("DLSSG.DepthInverted", e->depthInverted ? 1 : 0);
    setUi("DLSSG.CameraMotionIncluded", 1);
    setUi("DLSSG.Reset", remake || e->reset ? 1 : 0);
    setUi("DLSSG.AutomodeOverrideReset", 0);
    setUi("DLSSG.NotRenderingGameFrames", 0);
    setUi("DLSSG.OrthoProjection", 0);
    setF("DLSSG.MvecInvalidValue", 0.f);
    setUi("DLSSG.MvecDilated", 0);
    setUi("DLSSG.MenuDetectionEnabled", 0);

    const unsigned rw = static_cast<unsigned>(e->renderWidth), rh = static_cast<unsigned>(e->renderHeight);
    const unsigned w = static_cast<unsigned>(e->width), h = static_cast<unsigned>(e->height);
    setSubrect("MVecs", rw, rh);
    setSubrect("Depth", rw, rh);
    setSubrect("HUDLess", e->hudless.image ? w : 0, e->hudless.image ? h : 0);
    setSubrect("UI", 0, 0);
    setSubrect("UIAlpha", 0, 0);
    setSubrect("BidirectionalDistortionField", 0, 0);
    setUi("DLSSG.BidirectionalDistortionFieldLowPrecision.IsLowPrecision", 0);
    setF("DLSSG.BidirectionalDistortionFieldLowPrecision.Bias", 0.f);
    setF("DLSSG.BidirectionalDistortionFieldLowPrecision.Scale", 0.f);
    setF("DLSSG.MinRelativeLinearDepthObjectSeparation", 40.f);
    setSubrect("InputBackbuffer", w, h);
    setSubrect("OutputInterpolated", w, h);
    setSubrect("OutputReal", 0, 0);

    const Result r = m.core.evaluateFeature(cl, f.handle, f.params, nullptr);
    if(failed(r))
    {
        say(why, whyLen, "Frame Generation's evaluation failed", r);
        return 1;
    }
    return 0;
}

void shutdown()
{
    if(!m.core.dll)
    {
        return;
    }
    for(Feature& f : m.features)
    {
        releaseFeature(f);
    }
    releaseFg();
    if(m.params)
    {
        m.core.destroyParameters(m.params);
        m.params = nullptr;
    }
    if(m.device)
    {
        // One NGX instance serves every seat on the renderer's sole VkDevice.
        m.core.shutdown();
        m.device = nullptr;
    }
    // (the core stays loaded: NGX may still hold worker threads in it)
}

constexpr QvrDlssApi kApi = {QVR_DLSS_ABI_VERSION, init, renderSize, evaluate, shutdown, fgAvailable, fgEvaluate};

} // namespace

extern "C" __declspec(dllexport) const QvrDlssApi* QvrDlssGetApi(void)
{
    return &kApi;
}
