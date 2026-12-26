#pragma once

// vr_flathdr.hpp -- HDR output in flat-screen play (flathdr, docs/vr-port/archive/ROUND28.md "flathdr"; vr_flat_hdr:
// Auto/Off). While Windows HDR is on for the window's screen, the window presents scRGB (R16G16B16A16_FLOAT, linear
// Rec.709, 1.0 = 80 nits) through the D3D12 bridge's flip swapchain (vr_d3dbridge.cpp). The frame's chain then: the
// float scene (vr_flat_tonemap) graded with the SDR picture's own tone curve, only reaching the screen's peak
// (sceneTop) instead of 1 (vr_flatlook.cpp: QvrTonemapTo; everything under the curve's knee exactly the SDR picture's,
// the colours above it rolled off with their hue kept), the HUD, menus and console drawn over it as always,
// GL_PostProcess (gamma, contrast) into this module's float window target instead of GL's back buffer, the flat-screen
// tools' windows (vr_imgui.cpp) over that; then resolve(): the SDR picture (the eyes' tone curve, as without HDR) into
// GL's back buffer for screenshots and the bridge's check, and at the present drawForPresent(): the same curve as the
// SDR window's last one (its knee near 1) up to the peak, then decoded to linear light (vr_flat_hdr_gamma), times paper
// white (vr_flat_hdr_paperwhite) into the bridge's float image. The SDR picture's colours at paper white, its
// highlights up to the screen's peak (vr_flat_hdr_peak, else Windows'). Off (or Windows HDR off, another card, the VR
// headset): nothing of this runs and the present is today's.

#include "vk/qvk.h"

namespace qvr::flathdr
{

// This frame's choice (made at GL_BeginRendering: VR_FlatHdrFrame): HDR output on.
[[nodiscard]] bool on();
// The window's float target while on (GL_PostProcess's output and the tools' windows'), else 0. The post-process's call
// marks the frame as written there (postTarget).
[[nodiscard]] qvk_image windowTarget();
[[nodiscard]] qvk_image postTarget();
// The present goes through the D3D12 bridge for HDR (on, and not vr_flat_hdr_force 2's GL-only chain).
[[nodiscard]] bool wantsBridge();
// The three below draw into the pass `c` (OpenGL: null, into the framebuffer bound for drawing).
// The bridge's present (its image, w x h, rows top-down): the frame's float target mapped to scRGB; a frame drawn
// elsewhere (the loading panel's: GL's back buffer) taken from the back buffer first.
void drawForPresent(qvk_cmd* c, int w, int h);
// The frame's float target as it is now mapped to scRGB (w x h, its own rows): DLSS frame generation's images
// (vr_dlssfg.cpp: the HUD-less copy, the finished frame) while HDR output is on; `gain` scales the scRGB values (frame
// generation's inputs: down to brightest() at 1).
void drawTarget(qvk_cmd* c, int w, int h, float gain = 1.f);
// The present's brightest scRGB value (the peak over 80 nits; paper white's when the peak is under it).
[[nodiscard]] float brightest();
// The float target's SDR picture (resolve()'s: GL's rows): GL's back buffer at the frame's end; frame generation's
// HUD-less copy under vr_flat_hdr_force 2 (HDR output on, the present SDR).
void drawSdr(qvk_cmd* c);
// The mapping (the present's shader's, on the CPU): one pixel of the float target (Quake's gamma-encoded colour) to scRGB.
void scRgb(const float in[3], float out[3]);
// The float target (its size: qvk_image_info), for the bridge's check (vr_d3dbridge_check): 0 when there is none.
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
