// vr_stereo.hpp -- per-eye rendering state.

#pragma once

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "refdef.h"
#include "vk/qvk.h"

struct r_view_s; // r_passes.h

namespace qvr
{
class Backend;
}

namespace qvr::stereo
{

void init(); // its commands (vr_stereo_targets_test)

// The map's load (VR_NewMap's prewarm): on a map with teleporters showing where they lead, the views' targets made now
// at the eyes' size, every depth vr_portals_recursion draws, not at the first gate seen (perf2: 47-613 ms then).
void preparePortals();

// VR stopped (vr_main.cpp stopBackend: vr_enabled 0, the session lost, a restart): every eye-sized image freed (the
// eyes' and the spectator camera's scene targets, the resample target, the particles', TAA's, the glow's, the haze's,
// the scene distances', the upscaler's), made again when the eyes are next drawn.
void releaseTargets();

// The view being drawn (an eye, the spectator camera, a view through a gate; outside them, the window's): the size its
// targets are allocated at, and the bottom left part of them this frame draws. They differ under dynamic resolution
// (vr_dynres.hpp: the eyes' targets allocated once at its ceiling, a smaller part drawn below it). While the view is
// drawn the engine holds them in vid.width/vid.height (allocated: the size its framebuffers are made and read at) and
// glwidth/glheight, r_refdef.vrect (drawn: the viewports); a pass reads the one it means here.
struct ViewSize
{
    int allocatedWidth = 0, allocatedHeight = 0;
    int drawnWidth = 0, drawnHeight = 0;
};
[[nodiscard]] ViewSize viewSize();

// QvrViewUV's map (vr_viewuv_glsl.h) of a texture allocatedWidth x allocatedHeight of which the bottom left drawnWidth
// x drawnHeight is read: drawn / allocated (exactly 1 when whole), half a texel, in its uv.
[[nodiscard]] glm::vec4 viewUvMap(int drawnWidth, int drawnHeight, int allocatedWidth, int allocatedHeight);

// Whether a tint, blood or Quake's warp is still drawn over an eye's or the spectator camera's finished scene: its glow
// is made after them (vr_bloom.cpp), as they glow too.
[[nodiscard]] bool bloomAfterFinish(const r_view_s& v);

[[nodiscard]] bool isRenderingEye();
// The eye being drawn straight into its swapchain image (a tiler's, for the fixed foveation: no post-process, the tone
// curve in the scene's shaders): 0 no, 2 with its depth in the tile alone (none to read later: the soft and half-size
// particles and the liquids' distances go without). (1 was a form of OpenGL's.)
[[nodiscard]] int  directEye();
[[nodiscard]] int  eye();        // 0 left, 1 right; valid while rendering an eye
[[nodiscard]] bool isFirstEye(); // the first eye rendered this frame; valid while rendering an eye
// Rendering the desktop window's spectator camera (vr_window.cpp): a third view after the eyes, as an eye (0: its
// per-eye tables are the left eye's) with the camera's own place, angles and projection, the eyes' entities, no hidden
// area, foveation or upscale; isFirstEye is false. Caches sized to the view keep one for it (vr_bloom, vr_haze,
// vr_water).
[[nodiscard]] bool isSpectator();
// A view at the window's size, not an eye's: the spectator camera, or a view drawn while no eye is (flatscreen play's, mixedseats'
// desk seat's after the eyes). Caches sized to the view keep the window's apart from the eyes' by it (vr_bloom,
// vr_haze, vr_water, the portals' targets): sharing the eyes' slot, the desk seat's view remade them every view.
[[nodiscard]] bool isWindowView();
// Stills (vr_gatepicture.cpp): square views 90 degrees wide of the world and cl_visedicts as they are, after the
// frame's views, into targets of their own (made by beginStills, freed by endStills): no HUD, hands, weapon, player or
// view through a teleporter. Each one's textures last until the next.
struct StillView
{
    qvk_tex colour = 0, depth = 0; // (reversed Z)
    float   nearPlane = 0.f, farPlane = 0.f;
};
void                    beginStills(refdef_t& view, int size);
[[nodiscard]] StillView renderStill(refdef_t& view, const glm::vec3& origin, const glm::vec3& angles);
void                    endStills(refdef_t& view);
[[nodiscard]] bool      isStill(); // one is being drawn

// Both eyes' images one plain colour, outside a frame's drawing (a load's panel before it: vr_shaderload.cpp). False:
// the runtime gave none.
bool fillEyes(Backend& be, const glm::vec3& colour);
// The menus' small copy of the spectator camera's image as the window shows it (vr_spectator_preview: made while
// menuui::spectatorPreviewWanted), 0 when there is none current; `aspect` its height over its width.
[[nodiscard]] qvk_tex spectatorPreview(float& aspect);

// A count bumped each time the eyes' targets are made again.
[[nodiscard]] unsigned eyeTargetsGeneration();
// An eye's projection and view matrices, as this frame set it up.
void eyeMatrices(int eye, float proj[16], float view[16]);

// The number the next vr_eyeshot's files take (eyeshots/<map>_<number>_L.png).
[[nodiscard]] int nextEyeshot();

} // namespace qvr::stereo
