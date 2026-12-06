// vr_upscale.hpp -- the resample from the size the eyes are rendered at (vr_render_scale) to the headset's image size:
// bilinear, AMD FidelityFX Super Resolution 1 (EASU, then RCAS sharpening) or NVIDIA Image Scaling (vr_upscale).
//
// It runs after the eye's post-processing (tone curve, grade, gamma, dither: FSR and NIS want display-referred,
// perceptual colours) and before the eye's UI (menus, HUD, lasers, wrist log), which is drawn over the result at the
// image's full size. Like OpenXR Toolkit's foveated FSR, the upscaler only runs within vr_upscale_radius degrees of the
// lens centre (the eye's projection centre, from its asymmetric field of view), fading to bilinear outside it. At
// vr_render_scale 1 nothing runs unless vr_upscale_sharpen_native asks for RCAS alone; above 1 it's the bilinear
// downsample it always was. The shaders are the vendors' own headers (external/fsr1, external/nis; MIT).

#pragma once

#include "q_defs.h"
#include "q_gl.h"

#include <glm/vec2.hpp>

namespace qvr::upscale
{

// An eye's projection centre in a width x height image of its view, and the pixels per unit of tangent (view
// direction x/z, y/z) about it.
struct Lens
{
    glm::vec2 centre{0.f};
    glm::vec2 pixelsPerTangent{1.f};
};
[[nodiscard]] Lens lens(int eye, int width, int height);

// Whether the eyes must be post-processed into a texture even at render scale 1 (vr_upscale_sharpen_native).
[[nodiscard]] bool sharpenAtNative();

// Whether resample would scale an eye of this size into its image bilinearly (no upscaler, no sharpening): what the
// compositor can do instead (vr_eye_subimage).
[[nodiscard]] bool resamplesBilinearly(int width, int height, int imageWidth, int imageHeight);

// The tangent of vr_upscale_radius (0: everywhere), for the debug overlay.
[[nodiscard]] float radiusTangent();

// VR stopped (stereo::releaseTargets): the upscaled image's target freed (made again at its next use).
void releaseTargets();

// flatscale: the window's own (vr_flat_render_scale, vr_flat_upscale, vr_flat_upscale_sharpness; R_WarpScaleView
// calls VR_FlatUpscaling, VR_FlatUpscaleSource, VR_FlatUpscaleResolve; under DLSS, RCAS alone on its full-size output
// at vr_flat_upscale_sharpness: dlsssharpen). init: the scale's callback (the window's
// targets made again when they must grow). sceneTargetFactor: the size over vid's the window's scene targets are made
// at (1, or the scale above 1). flatViewScale: the scale the window's view is drawn at (within its targets).
void                init();
[[nodiscard]] float sceneTargetFactor();
[[nodiscard]] float flatViewScale();

// The window's view's resamples by its upscaler (VR_FlatUpscaleResolve) so far, by splitscreen seat (0 one view), and
// the last one's sizes: from srcW x srcH into its tile's dstW x dstH (vr_split_upscale_test).
struct FlatResolveStats
{
    unsigned count    = 0;
    int      mode     = 0; // upscaling's (0 Bilinear, 1 FSR, 2 NIS)
    int      srcWidth = 0, srcHeight = 0, dstWidth = 0, dstHeight = 0;
    unsigned sharpens    = 0; // of `count`: DLSS's output sharpened at its own size (dlsssharpen; vr_dlss_test)
    unsigned targetsMade = 0; // its upscaled view's target made (again) so far (audit_pc; split_upscale_test)
    unsigned direct = 0; // of `count`: from the scene's own image, no warp copy (vr_flat_upscale_direct; splitshadow)
};
[[nodiscard]] FlatResolveStats flatResolveStats(int seat);

// The eye's post-processed colours, `source` (width x height, its framebuffer `sourceFbo`: the bottom left of a texture
// allocatedWidth x allocatedHeight, larger under dynamic resolution, whose texels past the part it edges with the
// part's last ones), into the framebuffer `target` (imageWidth x imageHeight). Leaves `target` bound.
void resample(int    eye,
              GLuint source,
              GLuint sourceFbo,
              int    width,
              int    height,
              int    allocatedWidth,
              int    allocatedHeight,
              GLuint target,
              int    imageWidth,
              int    imageHeight);

} // namespace qvr::upscale
