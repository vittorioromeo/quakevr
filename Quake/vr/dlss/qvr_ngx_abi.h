// qvr_ngx_abi.h -- Quake VR's own declarations of the NVIDIA NGX runtime interface that qvr_dlss.dll calls
// (docs/vr-port/TEMPORAL.md 3.3, 9a.7). SPDX-License-Identifier: MIT (Quake VR's own code).
//
// Written by us for interoperability: only the names, numbers and layouts needed to call the NGX core that the NVIDIA
// display driver installs (its _nvngx.dll, found at run time). This is not NVIDIA's SDK: no NVIDIA header, library or
// object is needed to build qvr_dlss.dll, and none is in it (the same approach as our Reflex declarations,
// vr_reflex.cpp). The values are the documented ones of NGX API version 1.5 (DLSS 3.x/4.x runtimes).

#pragma once

struct ID3D11Resource;
struct ID3D12Resource;
struct ID3D12Device;
struct ID3D12GraphicsCommandList;

namespace qvr_ngx
{

// Results: success is 1; failures have 0xBAD in the top 12 bits
using Result = unsigned int;
constexpr Result kFail = 0xBAD00000u;
constexpr Result kFailInvalidParameter = kFail | 5;
constexpr bool failed(Result r)
{
    return (r & 0xFFF00000u) == kFail;
}

constexpr int kApiVersion = 0x15;        // the NGX API version the core is told we speak
constexpr int kEngineTypeCustom = 0;     // our own engine (with a project ID of ours)
constexpr int kFeatureSuperSampling = 1; // DLSS Super Resolution / DLAA
constexpr int kFeatureFrameGeneration = 11;

// DLSS's quality modes
constexpr int kPerfMaxPerf = 0;
constexpr int kPerfBalanced = 1;
constexpr int kPerfMaxQuality = 2;
constexpr int kPerfUltraPerformance = 3;
constexpr int kPerfDlaa = 5;

// DLSS's creation flags
constexpr int kFlagIsHdr = 1 << 0;
constexpr int kFlagMvLowRes = 1 << 1;
constexpr int kFlagDepthInverted = 1 << 3;
constexpr int kFlagAutoExposure = 1 << 6;

// The core's parameter block: a name -> value map behind a C++ interface. Declared exactly as the core implements it
// (the same members in the same order, so the compiler gives the same vtable).
struct Parameter
{
    virtual void Set(const char* name, unsigned long long value) = 0;
    virtual void Set(const char* name, float value) = 0;
    virtual void Set(const char* name, double value) = 0;
    virtual void Set(const char* name, unsigned int value) = 0;
    virtual void Set(const char* name, int value) = 0;
    virtual void Set(const char* name, ID3D11Resource* value) = 0;
    virtual void Set(const char* name, ID3D12Resource* value) = 0;
    virtual void Set(const char* name, void* value) = 0;

    virtual Result Get(const char* name, unsigned long long* value) const = 0;
    virtual Result Get(const char* name, float* value) const = 0;
    virtual Result Get(const char* name, double* value) const = 0;
    virtual Result Get(const char* name, unsigned int* value) const = 0;
    virtual Result Get(const char* name, int* value) const = 0;
    virtual Result Get(const char* name, ID3D11Resource** value) const = 0;
    virtual Result Get(const char* name, ID3D12Resource** value) const = 0;
    virtual Result Get(const char* name, void** value) const = 0;

    virtual void Reset() = 0;
};

struct Handle; // a feature instance (opaque)

struct PathList
{
    const wchar_t* const* paths;
    unsigned int count;
};

struct LoggingInfo
{
    void* callback; // none
    int minimumLevel;
    bool disableOtherSinks;
};

// Where the core looks for the feature DLLs (nvngx_dlss.dll, nvngx_dlssg.dll) besides the application's folder
struct FeatureCommonInfo
{
    PathList pathList;
    void* internalData;
    LoggingInfo logging;
};

// The core's exports (_nvngx.dll), resolved with GetProcAddress
using InitProjectIdFn = Result (*)(const char* projectId, int engineType, const char* engineVersion,
    const wchar_t* dataPath, ID3D12Device* device, int apiVersion, const FeatureCommonInfo* info);
using GetCapabilityParametersFn = Result (*)(Parameter** out);
using DestroyParametersFn = Result (*)(Parameter* params);
using CreateFeatureFn = Result (*)(ID3D12GraphicsCommandList* cl, int feature, Parameter* params, Handle** out);
using EvaluateFeatureFn = Result (*)(ID3D12GraphicsCommandList* cl, const Handle* handle, const Parameter* params,
    void* progressCallback);
using ReleaseFeatureFn = Result (*)(Handle* handle);
using Shutdown1Fn = Result (*)(ID3D12Device* device);

// DLSS's optimal-settings callback (a void* parameter the core sets in the capability parameters)
using OptimalSettingsFn = Result (*)(Parameter* params);

} // namespace qvr_ngx
