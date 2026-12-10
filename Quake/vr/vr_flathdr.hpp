#pragma once

// vr_flathdr.hpp -- HDR output in flat-screen play (flathdr, docs/vr-port/ROUND28.md "flathdr"; vr_flat_hdr: Auto/Off).
// While Windows HDR is on for the window's screen, the window presents scRGB (R16G16B16A16_FLOAT, linear Rec.709, 1.0 =
// 80 nits) through the D3D12 bridge's flip swapchain (vr_d3dbridge.cpp). The frame's chain then: the float scene
// (vr_flat_tonemap) graded without the SDR tone curve's knee (vr_flatlook.cpp), the HUD, menus and console drawn over
// it as always, GL_PostProcess (gamma, contrast) into this module's float window target instead of GL's back buffer,
// the flat-screen tools' windows (vr_imgui.cpp) over that; then resolve(): the SDR picture (the eyes' tone curve, as
// without HDR) into GL's back buffer for screenshots and the bridge's check, and at the present drawForPresent(): the
// target decoded to linear light (vr_flat_hdr_gamma), times paper white (vr_flat_hdr_paperwhite), with a smooth
// shoulder up to the screen's peak (vr_flat_hdr_peak, else Windows'), into the bridge's float image. Off (or Windows
// HDR off, another card, the VR headset, DLSS frame generation): nothing of this runs and the present is today's.

namespace qvr::flathdr
{

// This frame's choice (made at GL_BeginRendering: VR_FlatHdrFrame): HDR output on.
[[nodiscard]] bool on();
// The window's float target's framebuffer while on (GL_PostProcess's output and the tools' windows'), else 0. The
// post-process's call marks the frame as written there (postTarget).
[[nodiscard]] unsigned windowTarget();
[[nodiscard]] unsigned postTarget();
// The present goes through the D3D12 bridge for HDR (on, and not vr_flat_hdr_force 2's GL-only chain).
[[nodiscard]] bool wantsBridge();
// The bridge's present (its image's framebuffer `fbo`, w x h, rows top-down): the frame's float target mapped to scRGB;
// a frame drawn elsewhere (the loading panel's: GL's back buffer) taken from the back buffer first.
void drawForPresent(unsigned fbo, int w, int h);
// The mapping (the present's shader's, on the CPU): one pixel of the float target (Quake's gamma-encoded colour) to scRGB.
void scRgb(const float in[3], float out[3]);
// The float target's framebuffer and size, for the bridge's check (vr_d3dbridge_check): 0 when there is none.
[[nodiscard]] unsigned sourceFbo(int& w, int& h);
// Paper white and the shoulder's peak in use (nits).
[[nodiscard]] float paperWhite();
[[nodiscard]] float peak();
// Why HDR output can't run here (the menu row's), or nullptr.
[[nodiscard]] const char* unavailableReason();

void init();

} // namespace qvr::flathdr
