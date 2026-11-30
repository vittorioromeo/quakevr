// nvapi_reflex.h -- the few NVAPI declarations NVIDIA Reflex needs (vr_reflex.cpp; docs/vr-port/TEMPORAL.md 9a).
//
// The interface IDs and struct layouts of NVIDIA's NVAPI (nvapi.h, R5xx: NvAPI_D3D_SetSleepMode, _Sleep,
// _SetLatencyMarker, _GetLatency, _GetSleepStatus), declared here so the engine needs no SDK: the implementation is the
// driver's nvapi64.dll, found through its one export nvapi_QueryInterface. Checked at run time on an RTX 4090 (the
// calls return NVAPI_OK, the sleep status reads back, the latency reports carry the frame IDs we set).
//
// NVAPI SDK: Copyright (c) 2019-2025 NVIDIA Corporation & Affiliates. MIT License:
// Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
// documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
// rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
// persons to whom the Software is furnished to do so, subject to the following conditions: The above copyright notice
// and this permission notice shall be included in all copies or substantial portions of the Software.
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
// WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
// COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
// OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

#pragma once

#include <stdint.h>

namespace nvapi
{

using Status = int32_t; // NvAPI_Status: 0 NVAPI_OK, negative an error
inline constexpr Status kOk = 0;

// nvapi_QueryInterface's IDs (nvapi_interface.h)
inline constexpr uint32_t kInitialize = 0x0150E828u;
inline constexpr uint32_t kUnload = 0xD22BDD7Eu;
inline constexpr uint32_t kD3DSetSleepMode = 0xAC1CA9E0u;
inline constexpr uint32_t kD3DGetSleepStatus = 0xAEF96CA1u;
inline constexpr uint32_t kD3DSleep = 0x852CD1D2u;
inline constexpr uint32_t kD3DSetLatencyMarker = 0xD9984C05u;
inline constexpr uint32_t kD3DGetLatency = 0x1A587F9Cu;

// MAKE_NVAPI_VERSION
template <typename T>
[[nodiscard]] constexpr uint32_t version(uint32_t v)
{
    return static_cast<uint32_t>(sizeof(T)) | (v << 16);
}

// NV_SET_SLEEP_MODE_PARAMS_V1
struct SleepModeParams
{
    uint32_t version;
    uint8_t lowLatencyMode;        // bLowLatencyMode
    uint8_t lowLatencyBoost;       // bLowLatencyBoost
    uint32_t minimumIntervalUs;    // the frame limit's interval (0: none)
    uint8_t useMarkersToOptimize;  // bUseMarkersToOptimize
    uint8_t rsvd[31];
};
static_assert(sizeof(SleepModeParams) == 44);

// NV_GET_SLEEP_STATUS_PARAMS_V1
struct SleepStatusParams
{
    uint32_t version;
    uint8_t lowLatencyMode; // bLowLatencyMode
    uint8_t rsvd[128];
};
static_assert(sizeof(SleepStatusParams) == 136);

// NV_LATENCY_MARKER_TYPE
enum Marker : int32_t
{
    kSimulationStart = 0,
    kSimulationEnd = 1,
    kRenderSubmitStart = 2,
    kRenderSubmitEnd = 3,
    kPresentStart = 4,
    kPresentEnd = 5,
    kInputSample = 6,
};

// NV_LATENCY_MARKER_PARAMS_V1
struct MarkerParams
{
    uint32_t version;
    uint64_t frameID;
    int32_t markerType;
    uint8_t rsvd[64];
};
static_assert(sizeof(MarkerParams) == 88);

// NV_LATENCY_RESULT_PARAMS_V1: the last 64 frames' marker times, in microseconds
struct LatencyResultParams
{
    struct FrameReport
    {
        uint64_t frameID;
        uint64_t inputSampleTime;
        uint64_t simStartTime;
        uint64_t simEndTime;
        uint64_t renderSubmitStartTime;
        uint64_t renderSubmitEndTime;
        uint64_t presentStartTime;
        uint64_t presentEndTime;
        uint64_t driverStartTime;
        uint64_t driverEndTime;
        uint64_t osRenderQueueStartTime;
        uint64_t osRenderQueueEndTime;
        uint64_t gpuRenderStartTime;
        uint64_t gpuRenderEndTime;
        uint32_t gpuActiveRenderTimeUs;
        uint32_t gpuFrameTimeUs;
        uint8_t rsvd[120];
    };
    uint32_t version;
    FrameReport frameReport[64];
    uint8_t rsvd[32];
};
static_assert(sizeof(LatencyResultParams::FrameReport) == 240);
static_assert(sizeof(LatencyResultParams) == 15400);

using QueryInterfaceFn = void*(__cdecl*)(uint32_t id);
using InitializeFn = Status(__cdecl*)();
using SetSleepModeFn = Status(__cdecl*)(void* device, SleepModeParams* params);
using GetSleepStatusFn = Status(__cdecl*)(void* device, SleepStatusParams* params);
using SleepFn = Status(__cdecl*)(void* device);
using SetLatencyMarkerFn = Status(__cdecl*)(void* device, MarkerParams* params);
using GetLatencyFn = Status(__cdecl*)(void* device, LatencyResultParams* params);

} // namespace nvapi
