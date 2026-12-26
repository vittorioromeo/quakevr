#pragma once

// DLSS-G uses the Vulkan depth and motion from the real frame, the
// HUD-less scene and the finished window image. The presentation pass
// restores the current HUD over every interpolated image. Flat play only.
namespace qvr::dlssfg
{

// Why frame generation can't run here (the menu row's help; nullptr: it can): DLSS's reasons, Upscaling not DLSS, no
// nvngx_dlssg.dll, NGX refusing (not an RTX 40-series card or newer, an old driver) (vr_nvidia_force_unavailable 7, 8).
[[nodiscard]] const char* unavailableReason();
// Chosen (vr_flat_dlss_fg) in flat-screen play and nothing known stops it: Reflex is then forced on.
[[nodiscard]] bool wanted();
// Frames presented per real frame while it runs (2..4; 1: off).
[[nodiscard]] int multiplier();
// Prepare a sequence for the next window present.
[[nodiscard]] bool present();
void               shutdown();
// The Debug readout's line ("Frame Generation: 2x, 120 presents/s ...").
[[nodiscard]] const char* statusLine();
// Every window present (the frame's present, `presentSeconds` its time): vr_dlssfg_bench's count.
void benchPresent(double presentSeconds);
void registerCommands();

} // namespace qvr::dlssfg
