#pragma once

// NVIDIA DLSS in flat-screen play (vr_flat_upscale 4 "DLSS", vr_flat_dlss_mode; docs/vr-port/TEMPORAL.md 9a.7): flat TAA's
// inputs (the scene at the render size, its depth, the motion vectors, the Halton jitter, the reactive mask) handed to
// NGX on the D3D12 bridge's device (vr_d3dbridge.cpp: shared textures over GL_EXT_memory_object_win32), the result written back
// into the scene target at the window's view size, where the warp, bloom and tone curve take it as a native view. DLSS
// takes TAA's place (the resolve) and the upscaler's (no resample after it). The NVIDIA code lives in the optional
// module qvr_dlss.dll (vr/dlss/qvr_dlss_abi.h); NVIDIA's nvngx_dlss.dll is loaded from next to the exe, never shipped.

#include "r_passes.h"

namespace qvr::dlss
{

// Why DLSS can't run here (the DLSS Mode row's help; nullptr: it can): not NVIDIA, no interop, the module missing,
// nvngx_dlss.dll missing, NGX refusing (vr_nvidia_force_unavailable 1, 2, 5, 6 force the first four). Never starts
// NGX: its refusal shows once flat-screen rendering has started it.
[[nodiscard]] const char* unavailableReason();

// The window's view is upscaled by DLSS this frame (Upscaling DLSS, flat-screen play, available; splitscreen: each
// seat's tile through its own feature; not mixedseats' desk view beside the eyes).
[[nodiscard]] bool active();

// Upscaling is DLSS and nothing known stops it (`full`: NGX started to know; else only the cheap checks, as the
// window's targets are made: temporal::windowSamples). DLSS then does the antialiasing: no MSAA, no TAA resolve, no
// Render Scale (temporal::msaaOffReason, the menu's dimmed rows); the upscaler's Sharpening runs on its output
// (dlsssharpen: RCAS alone at the view's size, vr_upscale.cpp's VR_FlatUpscaling).
[[nodiscard]] bool chosen(bool full = true);
// Upscaling is DLSS (the choice alone: DLSS Mode's row dimmed otherwise; menupause).
[[nodiscard]] bool picked();

// The render scale a side for the chosen mode (DLAA 1, Quality 0.667, Balanced 0.58, Performance 0.5, Ultra
// Performance 0.333), while active.
[[nodiscard]] float scale();

// The Halton jitter's phase count for the mode: 8 x (display/render)^2.
[[nodiscard]] int jitterPhases();

// One frame (VR_TemporalResolve, the flat view): the inputs copied (`target`'s scene, depth, motion vectors and
// reactive marks), DLSS evaluated, its output written into the scene's colour at the window view's size. False: it
// failed (the reason kept; TAA resolves instead this frame).
struct Inputs
{
    r_view_t* target;
    int       renderWidth, renderHeight;
    float     jitterX, jitterY; // render pixels
    bool      reset;
    bool      reversedZ;
    // the camera (frame generation's): GL's column-major projection and view-projections, unjittered
    const float* proj;
    const float* viewProj;
    const float* prevViewProj;
    const float* origin;
    const float* angles;
    float        nearUnits, farUnits;
    int          view; // 0, or splitscreen's seat: its own feature, history and shared targets (splitdlss)
};
[[nodiscard]] bool evaluate(const Inputs& in);

// A view's evaluations so far and its last sizes (vr_split_upscale_test: each seat's tile at its own size).
struct ViewStats
{
    unsigned evals       = 0;
    int      renderWidth = 0, renderHeight = 0, outWidth = 0, outHeight = 0;
};
[[nodiscard]] ViewStats viewStats(int view);
// splitfix: the times a view's textures or feature were made again after the GPU's work finished (vr_split_hotplug_test)
[[nodiscard]] unsigned resizeIdles();

// This frame's DLSS inputs as frame generation takes them (vr_dlssfg.cpp; nullptr: DLSS didn't draw this frame): the
// shared depth and motion (ID3D12Resource*), the render size, the jitter, the camera.
struct FrameInputs
{
    void* depth       = nullptr;
    void* motion      = nullptr;
    int   renderWidth = 0, renderHeight = 0;
    float jitterX = 0.f, jitterY = 0.f;
    bool  reset            = false;
    bool  reversedZ        = false;
    float proj[16]         = {};
    float viewProj[16]     = {};
    float prevViewProj[16] = {};
    float origin[3]        = {};
    float angles[3]        = {};
    float nearUnits = 0.f, farUnits = 0.f;
};
[[nodiscard]] const FrameInputs* frameInputs();
// The DLSS module's table (const QvrDlssApi*) once NGX runs (nullptr: DLSS unavailable). `start`: NGX started first if
// it hasn't been (else nullptr until something else has started it: a menu row's look never starts it).
[[nodiscard]] const void* moduleApi(bool start = true);

// VR_FlatRenderView's start: nothing drawn by DLSS yet this frame.
void frameBegin();

void registerCommands();

} // namespace qvr::dlss
