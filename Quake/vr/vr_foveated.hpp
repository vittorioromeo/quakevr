// vr_foveated.hpp -- per-eye variable-rate shading for the scene, in tiles of the driver's size: the PC's (vr_foveated) and
// the Quest 3's (vr_xr_foveation). A Quest without a rate image has the runtime's density maps (vr_backend_openxr_quest.cpp).

#pragma once

#include "vk/qvk.h"

namespace qvr::foveated
{
// Level 5 tightens the central zone of our shading rate map. Runtime density maps only offer High.
inline constexpr int        performanceLevel = 5;
[[nodiscard]] constexpr int runtimeLevel(int level)
{
    return level == performanceLevel ? 3 : level;
}

[[nodiscard]] bool supported();
[[nodiscard]] bool layered(int samples);
// A distinct map per eye or two layers in one map for multiview. The attachment must
// cover the whole framebuffer even if dynamic resolution draws only part of it.
[[nodiscard]] qvk_image rateImage(int eye, int views, int width, int height, int allocatedWidth, int allocatedHeight, int samples);
// The same for a pass drawn flipped into a runtime's image of width x height, of which the view has `part` (from the bottom).
[[nodiscard]] qvk_image rateImageFlipped(int eye, int views, const qvk_rect& part, int width, int height, int samples);
void                    release();

// A model of the runtime's fixed foveation for the debug overlay.
struct DensityZones
{
    float focalX = 0.f, focalY = 0.f;
    float gain = 0.f; // 0: no zones
    float area = 0.f;
};

// The runtime's fixed foveation at `level` (vr_xr_foveation: 1 low, 2 medium, 3 high, 4 high (top), 5 as high) as
// modelled: centred on the part drawn (the runtime centres it on the rect submitted: ROUND25 "qfov4"), High (Top)
// lower, shifted `offsetDegrees` up (vr_xr_foveation_offset), the density falling off as each level's pattern, in whole
// 2x1 / 2x2 steps; the driver reduces whole bins, so the true edges fall on bin edges.
[[nodiscard]] DensityZones runtimeZones(int level, float offsetDegrees = 0.f);

// Draw the debug overlay at full resolution after the scene has been resampled.
void drawDebug(qvk_cmd* c, int eye, int width, int height, int sceneWidth, int sceneHeight, const DensityZones& quest = {});

// vr_foveated_gaze_test: the rates around a gaze off the lens centre, and the mock's gaze (vr_mock_gaze) followed
// (vr_foveated_gaze); "vr_foveated_gaze_test: N passed, M failed".
void gazeTest_f();

// What the foveation's full-rate centre follows now (Options > Graphics' line under Eye-Tracked Foveation): the
// eyes while the eye tracker tracks them, else the lens centre and why (no tracker, off, from the next VR start...).
[[nodiscard]] const char* gazeStatus();

} // namespace qvr::foveated
