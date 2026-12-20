#pragma once

// NVIDIA Reflex in flat-screen play (vr_flat_reflex: Off, On, On + Boost; docs/vr-port/TEMPORAL.md 9a.2): NVAPI's low
// latency sleep mode, its sleep at the top of each frame and the latency markers, on the D3D12 bridge's device
// (vr_d3dbridge.cpp: the window presents through its DXGI swapchain while Reflex runs). Reflex's own frame limit
// replaces host_maxfps's sleep while on. Not in VR (the runtime paces the frames). The frame loop's hooks are
// vr_api_host.h's VR_Reflex* (host.c, gl_vidsdl.c).

namespace qvr::reflex
{

// Why Reflex can't run here (the menu row's help; nullptr: it can): not an NVIDIA card, no WGL_NV_DX_interop2,
// nvapi64.dll missing, NVAPI failing, the bridge or the driver refusing (vr_nvidia_force_unavailable 1..4 force each).
[[nodiscard]] const char* unavailableReason();

// Reflex is on and working this frame.
[[nodiscard]] bool active();

// The Debug menu's readout: on/off and NVAPI's measured latency (GetLatency over the last 64 frames).
[[nodiscard]] const char* statusLine();

// The GPU's active render time over the driver's last reports (ms; 0 while off) and the sleeps' total wall time (s):
// vr_dlssfg_bench's numbers.
[[nodiscard]] double gpuRenderMs();
[[nodiscard]] double sleepSeconds();
// When this frame began (Sys_DoubleTime, after the sleep, before its input is read; 0: no frame with Reflex on yet).
[[nodiscard]] double frameStart();
void                 registerCommands();

} // namespace qvr::reflex
