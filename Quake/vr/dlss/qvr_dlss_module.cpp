// qvr_dlss_module.cpp -- qvr_dlss.dll: NVIDIA DLSS (NGX, D3D11) behind qvr_dlss_abi.h (docs/vr-port/TEMPORAL.md 9a.7).
//
// Built only against NVIDIA's DLSS SDK (Windows/VisualStudio/qvr_dlss.vcxproj, DLSS_SDK_DIR): its headers and the NGX
// static library (nvsdk_ngx_d.lib). This file: SPDX-License-Identifier: MIT (Quake VR's own code, not the engine's GPL).
// NVIDIA's nvngx_dlss.dll is not ours to ship: NGX looks for it next to the exe (the path the engine passes).

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <stdio.h>

#include "nvsdk_ngx.h"
#include "nvsdk_ngx_helpers.h"
#include "nvsdk_ngx_helpers_d3d.h"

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

struct Module
{
    ID3D11Device* device = nullptr;
    NVSDK_NGX_Parameter* params = nullptr;
    Feature feature;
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

void releaseFeature()
{
    if(m.feature.handle)
    {
        NVSDK_NGX_D3D11_ReleaseFeature(m.feature.handle);
    }
    m.feature = Feature{};
}

int init(void* device, const wchar_t* dllDir, char* why, int whyLen)
{
    m.device = static_cast<ID3D11Device*>(device);
    NVSDK_NGX_FeatureCommonInfo info = {};
    const wchar_t* paths[] = {dllDir};
    info.PathListInfo.Path = paths;
    info.PathListInfo.Length = 1;
    NVSDK_NGX_Result r = NVSDK_NGX_D3D11_Init_with_ProjectID(kProjectId, NVSDK_NGX_ENGINE_TYPE_CUSTOM, "1.2", dllDir,
        m.device, &info);
    if(NVSDK_NGX_FAILED(r))
    {
        say(why, whyLen, "NGX failed to start (update the NVIDIA driver)", r);
        return 1;
    }
    r = NVSDK_NGX_D3D11_GetCapabilityParameters(&m.params);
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
    auto* ctx = static_cast<ID3D11DeviceContext*>(e->context);
    const int flags = NVSDK_NGX_DLSS_Feature_Flags_MVLowRes | NVSDK_NGX_DLSS_Feature_Flags_AutoExposure |
                      (e->hdr ? NVSDK_NGX_DLSS_Feature_Flags_IsHDR : 0) |
                      (e->depthInverted ? NVSDK_NGX_DLSS_Feature_Flags_DepthInverted : 0);
    Feature& f = m.feature;
    const bool remake = !f.handle || f.renderW != e->renderWidth || f.renderH != e->renderHeight ||
                        f.outW != e->outputWidth || f.outH != e->outputHeight || f.mode != e->mode || f.flags != flags;
    if(remake)
    {
        releaseFeature();
        NVSDK_NGX_DLSS_Create_Params cp = {};
        cp.Feature.InWidth = static_cast<unsigned>(e->renderWidth);
        cp.Feature.InHeight = static_cast<unsigned>(e->renderHeight);
        cp.Feature.InTargetWidth = static_cast<unsigned>(e->outputWidth);
        cp.Feature.InTargetHeight = static_cast<unsigned>(e->outputHeight);
        cp.Feature.InPerfQualityValue = perfOf(e->mode);
        cp.InFeatureCreateFlags = flags;
        const NVSDK_NGX_Result r = NGX_D3D11_CREATE_DLSS_EXT(ctx, &f.handle, m.params, &cp);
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
    NVSDK_NGX_D3D11_DLSS_Eval_Params ep = {};
    ep.Feature.pInColor = static_cast<ID3D11Resource*>(e->color);
    ep.Feature.pInOutput = static_cast<ID3D11Resource*>(e->output);
    ep.Feature.InSharpness = 0.f;
    ep.pInDepth = static_cast<ID3D11Resource*>(e->depth);
    ep.pInMotionVectors = static_cast<ID3D11Resource*>(e->motion);
    ep.pInBiasCurrentColorMask = static_cast<ID3D11Resource*>(e->mask);
    ep.InJitterOffsetX = e->jitterX;
    ep.InJitterOffsetY = e->jitterY;
    ep.InRenderSubrectDimensions.Width = static_cast<unsigned>(e->renderWidth);
    ep.InRenderSubrectDimensions.Height = static_cast<unsigned>(e->renderHeight);
    ep.InReset = remake || e->reset ? 1 : 0;
    ep.InMVScaleX = e->mvScaleX;
    ep.InMVScaleY = e->mvScaleY;
    const NVSDK_NGX_Result r = NGX_D3D11_EVALUATE_DLSS_EXT(ctx, f.handle, m.params, &ep);
    if(NVSDK_NGX_FAILED(r))
    {
        say(why, whyLen, "DLSS's evaluation failed", r);
        return 1;
    }
    return 0;
}

void shutdown()
{
    releaseFeature();
    if(m.params)
    {
        NVSDK_NGX_D3D11_DestroyParameters(m.params);
        m.params = nullptr;
    }
    if(m.device)
    {
        NVSDK_NGX_D3D11_Shutdown1(m.device);
        m.device = nullptr;
    }
}

constexpr QvrDlssApi kApi = {QVR_DLSS_ABI_VERSION, init, renderSize, evaluate, shutdown};

} // namespace

extern "C" __declspec(dllexport) const QvrDlssApi* QvrDlssGetApi(void)
{
    return &kApi;
}
