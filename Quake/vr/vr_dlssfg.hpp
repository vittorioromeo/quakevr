#pragma once

// NVIDIA DLSS Frame Generation in flat-screen play (vr_flat_dlss_fg: Off, 2x, 3x, 4x; docs/vr-port/TEMPORAL.md 9b): NGX's
// DLSS-G on the D3D12 bridge (vr_d3dbridge.cpp), fed DLSS's depth and motion vectors (vr_dlss.cpp), the finished frame
// and a HUD-less copy of it (taken before the 2D pass), and presented from the bridge's present thread: the generated
// frame(s) at once, the real one evenly spaced after them. NVIDIA Reflex is forced on while it runs (vr_reflex.cpp), its
// frame cap still the real frames' (the presents at the cap x the multiplier). Paused (the real frames alone) while a menu, the console
// or a loading screen shows, or DLSS didn't draw the frame. Not in VR. The frame loop's hooks: VR_FrameGenHudless
// (gl_screen.c, before the 2D pass) and VR_ReflexPresent's call of present().
namespace qvr::dlssfg
{

// Why frame generation can't run here (the menu row's help; nullptr: it can): DLSS's reasons, Upscaling not DLSS, no
// nvngx_dlssg.dll, NGX refusing (not an RTX 40-series card or newer, an old driver) (vr_nvidia_force_unavailable 7, 8).
[[nodiscard]] const char* unavailableReason();
// Chosen (vr_flat_dlss_fg) in flat-screen play and nothing known stops it: Reflex is then forced on.
[[nodiscard]] bool wanted();
// Frames presented per real frame while it runs (2..4; 1: off).
[[nodiscard]] int multiplier();
// The window's present (VR_ReflexPresent): this frame's generated frames and the real one handed to the present
// thread; false when frame generation didn't take this frame (the bridge's ordinary present then).
[[nodiscard]] bool present(int interval);
// The Debug readout's line ("Frame Generation: 2x, 120 presents/s ...").
[[nodiscard]] const char* statusLine();
// VR_ReflexPresent's every call (the frame's present, `presentSeconds` its time): vr_dlssfg_bench's count.
void benchPresent(double presentSeconds);
void registerCommands();

} // namespace qvr::dlssfg
