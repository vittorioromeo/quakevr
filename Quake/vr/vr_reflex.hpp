#pragma once

// NVIDIA Reflex in flat-screen play. The Vulkan swapchain owns low latency
// mode and the timeline semaphore that paces the host.

namespace qvr::reflex
{

// Driver or device limitation shown in the menu, null when supported.
[[nodiscard]] const char* unavailableReason();

// Reflex is on and working this frame.
[[nodiscard]] bool active();

// The Debug menu's readout: on/off and latency from the most recent Vulkan timing reports.
[[nodiscard]] const char* statusLine();

// The GPU's active render time over the driver's last reports (ms; 0 while off) and the sleeps' total wall time (s):
// vr_dlssfg_bench's numbers.
[[nodiscard]] double gpuRenderMs();
[[nodiscard]] double sleepSeconds();
// When this frame began (Sys_DoubleTime, after the sleep, before its input is read; 0: no frame with Reflex on yet).
[[nodiscard]] double frameStart();
void                 registerCommands();

} // namespace qvr::reflex
