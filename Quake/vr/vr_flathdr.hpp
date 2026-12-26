#pragma once

// The float scene, tools and HUD are graded once into a window-sized target.
// The presentation pass maps it to the surface color space. Screenshots, video
// and the SDR fallback share the tone-mapped window image.

#include "vk/qvk.h"

namespace qvr::flathdr
{

// The frame chooses its output before the window pass.
[[nodiscard]] bool on();
// The window-sized HDR target for tools and post-processing. postTarget marks it written.
[[nodiscard]] qvk_image windowTarget();
[[nodiscard]] qvk_image postTarget();
// The window surface will receive HDR this frame.
[[nodiscard]] bool presentsHdr();
// Draw a top-down scRGB presentation image in the supplied pass.
void drawForPresent(qvk_cmd* c, int w, int h);
// The frame's float target as it is now mapped to scRGB (w x h, its own rows): DLSS frame generation's images
// (vr_dlssfg.cpp: the HUD-less copy, the finished frame) while HDR output is on; `gain` scales the scRGB values (frame
// generation's inputs: down to brightest() at 1).
void drawTarget(qvk_cmd* c, int w, int h, float gain = 1.f);
// The present's brightest scRGB value (the peak over 80 nits; paper white's when the peak is under it).
[[nodiscard]] float brightest();
// Tone-map the same target to the SDR window image for capture and fallback.
void drawSdr(qvk_cmd* c);
// The mapping (the present's shader's, on the CPU): one pixel of the float target (Quake's gamma-encoded colour) to scRGB.
void scRgb(const float in[3], float out[3]);
// The float image used by the CPU verification path, or an empty handle.
[[nodiscard]] qvk_image source();
// Paper white and the shoulder's peak in use (nits).
[[nodiscard]] float paperWhite();
[[nodiscard]] float peak();
// The tone curves' top while on: the peak over paper white in Quake's gamma-encoded units ((peak / paper)^(1 / gamma),
// at least 1; 1 is the SDR picture's own curve).
[[nodiscard]] float sceneTop();
// Why HDR output can't run here (the menu row's), or nullptr.
[[nodiscard]] const char* unavailableReason();

void init();

} // namespace qvr::flathdr
