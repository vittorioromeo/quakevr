// qvr_dlss_module.cpp -- qvr_dlss.dll: NVIDIA DLSS and DLSS Frame Generation (NGX, D3D12) behind qvr_dlss_abi.h
// (docs/vr-port/TEMPORAL.md 9a.7, 9b).
//
// Built only against NVIDIA's DLSS SDK (Windows/VisualStudio/qvr_dlss.vcxproj, DLSS_SDK_DIR): its headers and the NGX
// static library (nvsdk_ngx_d.lib). This file: SPDX-License-Identifier: MIT (Quake VR's own code, not the engine's GPL).
// NVIDIA's nvngx_dlss.dll and nvngx_dlssg.dll are not ours to ship: NGX looks for them next to the exe (the path the
// engine passes).

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d12.h>
#include <stdio.h>
#include <string.h>

#include "nvsdk_ngx.h"
#include "nvsdk_ngx_helpers.h"
#include "nvsdk_ngx_helpers_d3d.h"
#include "nvsdk_ngx_defs_dlssg.h"
#include "nvsdk_ngx_params_dlssg.h"
#include "nvsdk_ngx_helpers_dlssg_d3d.h"

#include "qvr_dlss_abi.h"

namespace
{

// Quake VR's NGX project ID (any GUID of ours; NVIDIA's custom-engine path)
constexpr const char* kProjectId = "5b3e8f61-2c47-4d9a-9e15-7a0c6d2b4f38";

struct Feature
{
    NVSDK_NGX_Handle* handle = nullptr;
    int renderW = 0, renderH = 0, outW = 0, outH = 0, mode = -1, flags = 0;
};

struct FgFeature
{
    NVSDK_NGX_Handle* handle = nullptr;
    int w = 0, h = 0, renderW = 0, renderH = 0;
};

struct Module
{
    ID3D12Device* device = nullptr;
    NVSDK_NGX_Parameter* params = nullptr;
    Feature features[QVR_DLSS_MAX_VIEWS]; // a view's each (splitscreen: each seat's tile its own history)
    FgFeature fg;
};
Module m; // seat-shared: the one window's DLSS

void say(char* why, int len, const char* what, NVSDK_NGX_Result r)
{
    if(why && len > 0)
    {
        snprintf(why, static_cast<size_t>(len), "%s (NGX 0x%08X)", what, static_cast<unsigned>(r));
    }
}

NVSDK_NGX_PerfQuality_Value perfOf(int mode)
{
    switch(mode)
    {
        case QVR_DLSS_DLAA: return NVSDK_NGX_PerfQuality_Value_DLAA;
        case QVR_DLSS_QUALITY: return NVSDK_NGX_PerfQuality_Value_MaxQuality;
        case QVR_DLSS_BALANCED: return NVSDK_NGX_PerfQuality_Value_Balanced;
        case QVR_DLSS_PERFORMANCE: return NVSDK_NGX_PerfQuality_Value_MaxPerf;
        default: return NVSDK_NGX_PerfQuality_Value_UltraPerformance;
    }
}

// Barriers from/to COMMON for the resources NGX reads (NON_PIXEL_SHADER_RESOURCE) and writes (UNORDERED_ACCESS)
void transition(ID3D12GraphicsCommandList* cl, ID3D12Resource* const* reads, int readCount, ID3D12Resource* write, bool toNgx)
{
    D3D12_RESOURCE_BARRIER b[8] = {};
    int n = 0;
    for(int i = 0; i < readCount && n < 7; i++)
    {
        if(!reads[i])
        {
            continue;
        }
        b[n].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        b[n].Transition.pResource = reads[i];
        b[n].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
        b[n].Transition.StateBefore = toNgx ? D3D12_RESOURCE_STATE_COMMON : D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
        b[n].Transition.StateAfter = toNgx ? D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE : D3D12_RESOURCE_STATE_COMMON;
        n++;
    }
    b[n].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    b[n].Transition.pResource = write;
    b[n].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    b[n].Transition.StateBefore = toNgx ? D3D12_RESOURCE_STATE_COMMON : D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
    b[n].Transition.StateAfter = toNgx ? D3D12_RESOURCE_STATE_UNORDERED_ACCESS : D3D12_RESOURCE_STATE_COMMON;
    n++;
    cl->ResourceBarrier(static_cast<UINT>(n), b);
}

void releaseFeature(Feature& f)
{
    if(f.handle)
    {
        NVSDK_NGX_D3D12_ReleaseFeature(f.handle);
    }
    f = Feature{};
}

void releaseFg()
{
    if(m.fg.handle)
    {
        NVSDK_NGX_D3D12_ReleaseFeature(m.fg.handle);
    }
    m.fg = FgFeature{};
}

int init(void* device, const wchar_t* dllDir, char* why, int whyLen)
{
    m.device = static_cast<ID3D12Device*>(device);
    NVSDK_NGX_FeatureCommonInfo info = {};
    const wchar_t* paths[] = {dllDir};
    info.PathListInfo.Path = paths;
    info.PathListInfo.Length = 1;
    NVSDK_NGX_Result r = NVSDK_NGX_D3D12_Init_with_ProjectID(kProjectId, NVSDK_NGX_ENGINE_TYPE_CUSTOM, "1.2", dllDir,
        m.device, &info);
    if(NVSDK_NGX_FAILED(r))
    {
        say(why, whyLen, "NGX failed to start (update the NVIDIA driver)", r);
        return 1;
    }
    r = NVSDK_NGX_D3D12_GetCapabilityParameters(&m.params);
    if(NVSDK_NGX_FAILED(r) || !m.params)
    {
        say(why, whyLen, "NGX's capabilities unreadable", r);
        return 1;
    }
    int available = 0;
    int needsDriver = 0;
    int initResult = 0;
    NVSDK_NGX_Parameter_GetI(m.params, NVSDK_NGX_Parameter_SuperSampling_Available, &available);
    NVSDK_NGX_Parameter_GetI(m.params, NVSDK_NGX_Parameter_SuperSampling_NeedsUpdatedDriver, &needsDriver);
    NVSDK_NGX_Parameter_GetI(m.params, NVSDK_NGX_Parameter_SuperSampling_FeatureInitResult, &initResult);
    if(!available)
    {
        say(why, whyLen,
            needsDriver ? "DLSS needs a newer NVIDIA driver" : "DLSS unsupported here (an RTX card and nvngx_dlss.dll needed)",
            static_cast<NVSDK_NGX_Result>(initResult));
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
    unsigned w = 0, h = 0, maxW = 0, maxH = 0, minW = 0, minH = 0;
    float sharpness = 0.f;
    const NVSDK_NGX_Result r = NGX_DLSS_GET_OPTIMAL_SETTINGS(m.params, static_cast<unsigned>(outW), static_cast<unsigned>(outH),
        perfOf(mode), &w, &h, &maxW, &maxH, &minW, &minH, &sharpness);
    if(NVSDK_NGX_FAILED(r) || !w || !h)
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
        say(why, whyLen, "NGX not started", NVSDK_NGX_Result_Fail);
        return 1;
    }
    auto* cl = static_cast<ID3D12GraphicsCommandList*>(e->commandList);
    const int flags = NVSDK_NGX_DLSS_Feature_Flags_MVLowRes | NVSDK_NGX_DLSS_Feature_Flags_AutoExposure |
                      (e->hdr ? NVSDK_NGX_DLSS_Feature_Flags_IsHDR : 0) |
                      (e->depthInverted ? NVSDK_NGX_DLSS_Feature_Flags_DepthInverted : 0);
    if(e->view < 0 || e->view >= QVR_DLSS_MAX_VIEWS)
    {
        say(why, whyLen, "DLSS asked for a view it doesn't have", NVSDK_NGX_Result_FAIL_InvalidParameter);
        return 1;
    }
    Feature& f = m.features[e->view];
    const bool remake = !f.handle || f.renderW != e->renderWidth || f.renderH != e->renderHeight ||
                        f.outW != e->outputWidth || f.outH != e->outputHeight || f.mode != e->mode || f.flags != flags;
    if(remake)
    {
        releaseFeature(f);
        NVSDK_NGX_DLSS_Create_Params cp = {};
        cp.Feature.InWidth = static_cast<unsigned>(e->renderWidth);
        cp.Feature.InHeight = static_cast<unsigned>(e->renderHeight);
        cp.Feature.InTargetWidth = static_cast<unsigned>(e->outputWidth);
        cp.Feature.InTargetHeight = static_cast<unsigned>(e->outputHeight);
        cp.Feature.InPerfQualityValue = perfOf(e->mode);
        cp.InFeatureCreateFlags = flags;
        const NVSDK_NGX_Result r = NGX_D3D12_CREATE_DLSS_EXT(cl, 1, 1, &f.handle, m.params, &cp);
        if(NVSDK_NGX_FAILED(r) || !f.handle)
        {
            f = Feature{};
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
    ID3D12Resource* const reads[] = {static_cast<ID3D12Resource*>(e->color), static_cast<ID3D12Resource*>(e->depth),
        static_cast<ID3D12Resource*>(e->motion), static_cast<ID3D12Resource*>(e->mask)};
    auto* out = static_cast<ID3D12Resource*>(e->output);
    transition(cl, reads, 4, out, true);
    NVSDK_NGX_D3D12_DLSS_Eval_Params ep = {};
    ep.Feature.pInColor = reads[0];
    ep.Feature.pInOutput = out;
    ep.Feature.InSharpness = 0.f;
    ep.pInDepth = reads[1];
    ep.pInMotionVectors = reads[2];
    ep.pInBiasCurrentColorMask = reads[3];
    ep.InJitterOffsetX = e->jitterX;
    ep.InJitterOffsetY = e->jitterY;
    ep.InRenderSubrectDimensions.Width = static_cast<unsigned>(e->renderWidth);
    ep.InRenderSubrectDimensions.Height = static_cast<unsigned>(e->renderHeight);
    ep.InReset = remake || e->reset ? 1 : 0;
    ep.InMVScaleX = e->mvScaleX;
    ep.InMVScaleY = e->mvScaleY;
    const NVSDK_NGX_Result r = NGX_D3D12_EVALUATE_DLSS_EXT(cl, f.handle, m.params, &ep);
    transition(cl, reads, 4, out, false);
    if(NVSDK_NGX_FAILED(r))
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
        say(why, whyLen, "NGX not started", NVSDK_NGX_Result_Fail);
        return 1;
    }
    int available = 0;
    int needsDriver = 0;
    int initResult = 0;
    NVSDK_NGX_Parameter_GetI(m.params, NVSDK_NGX_Parameter_FrameGeneration_Available, &available);
    NVSDK_NGX_Parameter_GetI(m.params, NVSDK_NGX_Parameter_FrameGeneration_NeedsUpdatedDriver, &needsDriver);
    NVSDK_NGX_Parameter_GetI(m.params, NVSDK_NGX_Parameter_FrameInterpolation_FeatureInitResult, &initResult);
    if(!available)
    {
        say(why, whyLen,
            needsDriver ? "Frame Generation needs a newer NVIDIA driver"
                        : "Frame Generation unsupported here (an RTX 40-series card or newer and nvngx_dlssg.dll needed)",
            static_cast<NVSDK_NGX_Result>(initResult));
        return 1;
    }
    unsigned most = 1;
    if(NVSDK_NGX_FAILED(NVSDK_NGX_Parameter_GetUI(m.params, NVSDK_NGX_DLSSG_Parameter_MultiFrameCountMax, &most)) || most < 1)
    {
        most = 1;
    }
    *maxCount = static_cast<int>(most > 3 ? 3 : most);
    return 0;
}

int fgEvaluate(const QvrDlssFgEval* e, char* why, int whyLen)
{
    if(!m.params)
    {
        say(why, whyLen, "NGX not started", NVSDK_NGX_Result_Fail);
        return 1;
    }
    auto* cl = static_cast<ID3D12GraphicsCommandList*>(e->commandList);
    FgFeature& f = m.fg;
    const bool remake = !f.handle || f.w != e->width || f.h != e->height || f.renderW != e->renderWidth ||
                        f.renderH != e->renderHeight;
    if(remake)
    {
        releaseFg();
        NVSDK_NGX_DLSSG_Create_Params cp = {};
        cp.Width = static_cast<unsigned>(e->width);
        cp.Height = static_cast<unsigned>(e->height);
        cp.NativeBackbufferFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
        cp.RenderWidth = static_cast<unsigned>(e->renderWidth);
        cp.RenderHeight = static_cast<unsigned>(e->renderHeight);
        cp.DynamicResolutionScaling = false;
        const NVSDK_NGX_Result r = NGX_D3D12_CREATE_DLSSG(cl, 1, 1, &f.handle, m.params, &cp);
        if(NVSDK_NGX_FAILED(r) || !f.handle)
        {
            f = FgFeature{};
            say(why, whyLen, "Frame Generation's feature not made", r);
            return 1;
        }
        f.w = e->width;
        f.h = e->height;
        f.renderW = e->renderWidth;
        f.renderH = e->renderHeight;
    }
    ID3D12Resource* const reads[] = {static_cast<ID3D12Resource*>(e->backbuffer), static_cast<ID3D12Resource*>(e->hudless),
        static_cast<ID3D12Resource*>(e->depth), static_cast<ID3D12Resource*>(e->motion)};
    auto* out = static_cast<ID3D12Resource*>(e->output);
    transition(cl, reads, 4, out, true);

    NVSDK_NGX_D3D12_DLSSG_Eval_Params ep = {};
    ep.pBackbuffer = reads[0];
    ep.pHudless = reads[1];
    ep.pDepth = reads[2];
    ep.pMVecs = reads[3];
    ep.pOutputInterpFrame = out;
    NVSDK_NGX_DLSSG_Opt_Eval_Params op = {};
    op.multiFrameCount = static_cast<unsigned>(e->count);
    op.multiFrameIndex = static_cast<unsigned>(e->index);
    memcpy(op.cameraViewToClip, e->viewToClip, sizeof(op.cameraViewToClip));
    memcpy(op.clipToCameraView, e->clipToView, sizeof(op.clipToCameraView));
    memcpy(op.clipToPrevClip, e->clipToPrevClip, sizeof(op.clipToPrevClip));
    memcpy(op.prevClipToClip, e->prevClipToClip, sizeof(op.prevClipToClip));
    for(int i = 0; i < 4; i++)
    {
        op.clipToLensClip[i][i] = 1.f;
    }
    op.jitterOffset[0] = e->jitterX;
    op.jitterOffset[1] = e->jitterY;
    op.mvecScale[0] = e->mvScaleX;
    op.mvecScale[1] = e->mvScaleY;
    memcpy(op.cameraPos, e->pos, sizeof(op.cameraPos));
    memcpy(op.cameraUp, e->up, sizeof(op.cameraUp));
    memcpy(op.cameraRight, e->right, sizeof(op.cameraRight));
    memcpy(op.cameraFwd, e->fwd, sizeof(op.cameraFwd));
    op.cameraNear = e->nearPlane;
    op.cameraFar = e->farPlane;
    op.cameraFOV = e->fovY;
    op.cameraAspectRatio = e->aspect;
    op.colorBuffersHDR = false;
    op.depthInverted = e->depthInverted != 0;
    op.cameraMotionIncluded = true;
    op.reset = remake || e->reset;
    op.notRenderingGameFrames = false;
    op.orthoProjection = false;
    op.motionVectorsInvalidValue = 0.f;
    op.motionVectorsDilated = false;
    op.menuDetectionEnabled = false;
    op.mvecsSubrectSize = {static_cast<unsigned>(e->renderWidth), static_cast<unsigned>(e->renderHeight)};
    op.depthSubrectSize = op.mvecsSubrectSize;
    if(e->hudless)
    {
        op.hudLessSubrectSize = {static_cast<unsigned>(e->width), static_cast<unsigned>(e->height)};
    }
    op.backbufferSubrectSize = {static_cast<unsigned>(e->width), static_cast<unsigned>(e->height)};
    op.outputInterpSubrectSize = op.backbufferSubrectSize;
    const NVSDK_NGX_Result r = NGX_D3D12_EVALUATE_DLSSG(cl, f.handle, m.params, &ep, &op);
    transition(cl, reads, 4, out, false);
    if(NVSDK_NGX_FAILED(r))
    {
        say(why, whyLen, "Frame Generation's evaluation failed", r);
        return 1;
    }
    return 0;
}

void shutdown()
{
    for(Feature& f : m.features)
    {
        releaseFeature(f);
    }
    releaseFg();
    if(m.params)
    {
        NVSDK_NGX_D3D12_DestroyParameters(m.params);
        m.params = nullptr;
    }
    if(m.device)
    {
        NVSDK_NGX_D3D12_Shutdown1(m.device);
        m.device = nullptr;
    }
}

constexpr QvrDlssApi kApi = {QVR_DLSS_ABI_VERSION, init, renderSize, evaluate, shutdown, fgAvailable, fgEvaluate};

} // namespace

extern "C" __declspec(dllexport) const QvrDlssApi* QvrDlssGetApi(void)
{
    return &kApi;
}
