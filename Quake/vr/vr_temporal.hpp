#pragma once

// Temporal anti-aliasing in the eyes (docs/vr-port/TEMPORAL.md, stages 2a and 2b): per-eye motion vectors (the camera's
// motion from the depth and the previous frame's view-projection; the models' and the moving brush models' own from a
// motion output of their shading), a reactive mask (translucency, particles, liquids), sub-pixel jitter and a
// per-eye history resolved before the post-processing (vr_taa), with debug views (vr_temporal_debug).

#include "vr_stereo.hpp"

namespace qvr::temporal
{

// Whether the eyes collect motion vectors this frame (vr_taa or vr_temporal_debug, two-pass stereo, no MSAA).
[[nodiscard]] bool wanted();

// Whether a setting may collect motion vectors in some frame of this session's (wanted, flatWanted: this frame's
// answer, off in a menu): the ES shading programs keep their output only then (vr_glsafe.cpp VR_GLESWorldLite).
[[nodiscard]] bool settingsCollect();

// The eyes' MSAA while temporal AA runs: none (the temporal filter replaces it).
[[nodiscard]] float eyeFsaa(float fsaa);

// Flat-screen play's window view takes the same TAA (vr_flat_taa; VR_FlatRenderView): wanted this frame, and the
// window's scene samples (GL_CreateFrameBuffers, VR_SceneSamples, as the window's targets are made): 1 under it (the
// temporal filter replaces MSAA).
[[nodiscard]] bool flatWanted();
[[nodiscard]] int  windowSamples(int samples);

// The window's views can collect: one view, or splitscreen's tiles (each seat's its own history: splitdlss); not
// mixedseats' desk view beside the eyes (flat TAA and DLSS: flatWanted, dlss::active).
[[nodiscard]] bool flatViewsCollect();

// A flat view's TAA or DLSS resolves so far, those with no history (a cut, a jump, the first), and its drawn size
// (vr_split_upscale_test: each splitscreen seat's at its tile's size, never another seat's).
struct FlatViewStats
{
    unsigned resolves = 0, resets = 0;
    int      width = 0, height = 0;
};
[[nodiscard]] FlatViewStats flatViewStats(int seat);

// Why Antialiasing (MSAA, vid_fsaa) does nothing on the views shown, or null: `vr` the eyes' (TAA replaces it: eyeFsaa),
// else the flat window's (DLSS or flat TAA replace it: windowSamples). The menu's Antialiasing rows: dimmed with it.
[[nodiscard]] const char* msaaOffReason(bool vr);

// The flat window's TAA resolves so far (vr_dlss_test: none while DLSS resolves in its place).
[[nodiscard]] unsigned flatTaaResolves();

// VR_RenderView: once a frame before anything is drawn (the frame's slots for the models' positions), with the eye
// targets' framebuffers (the motion target is attached to them while the eyes collect) and `size` (their allocated
// size, at which the textures are made, and the part drawn this frame: another drawn size starts the history anew).
void beginFrame(unsigned sceneFbo, unsigned compositeFbo, const stereo::ViewSize& size, int samples);

// Around each eye's V_RenderView.
void beginEye(int eye);
void endEye();

void registerCommands();

// A gfx draw's own motion (gfx::State::prevFromNow: the wrist gadget's screen): when the bound framebuffer is the eye's
// scene collecting motion vectors, the draws that follow write the motion target alone (attachment 1; true) until
// endOwnMotion. Its texels: QVR_TEMPORAL_WRITE's (vr_glsl.h).
[[nodiscard]] bool beginOwnMotion();
void               endOwnMotion();
// Whether beginOwnMotion would begin now (nothing changed: drawcalls' merged draws, gfx::ownMotionWritten).
[[nodiscard]] bool ownMotionReady();

// VR stopped (stereo::releaseTargets): the eye-sized textures freed (made again, the history anew, at their next use)
// and the motion target detached from the eyes' framebuffers (made again: attached again next frame).
void releaseTargets();

// 4x4 column-major matrices (GL's): out = a * b; the inverse (false: singular).
void               mul4(const float* a, const float* b, float* out);
[[nodiscard]] bool invert4(const float* m, float* out);

} // namespace qvr::temporal

// splitdlss (vr_splitupscale_test.cpp): vr_split_upscale_test, DLSS and FSR in splitscreen's tiles; its per-frame step.
namespace qvr::splitupscale
{
void registerCommands();
void testFrame();
} // namespace qvr::splitupscale
