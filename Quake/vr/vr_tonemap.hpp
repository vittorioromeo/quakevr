// vr_tonemap.hpp -- the eyes' tone curve, colour grade and last dither (vr_tonemap, vr_exposure, vr_grade,
// vr_grade_strength, vr_dither; what they are for is said in vr_tonemap.h).

#pragma once

#include <glm/vec4.hpp>
#include "vk/qvk.h"
#include "vr_tonemap.h"

namespace qvr::tonemap
{

// The curve (QvrTonemap): unchanged up to the knee, 1 at the white point. Quake's brightest colours (fullbright
// lamps, lit sky) are about 1 and most of a frame is under 0.6, so a knee of 0.8 leaves nearly all of it as tuned;
// a white point of 4 (the brightest lightmaps doubled, coloured dynamic lights up to 4) keeps what they add apart.
// The eyes' and flat-screen tone mapping's (vr_flatlook.cpp).
inline constexpr float knee  = 0.8f;
inline constexpr float white = 4.f;
// What the world and models may write into the float scene (SceneTone.x): past the white point is white anyway.
inline constexpr float sceneMax = 8.f;

// Whether the eyes' scene is a float target whose brightest the post-process rolls off (vr_tonemap).
[[nodiscard]] bool active();

// The eyes' scene colour format: RGBA16F with vr_tonemap (2: RG11B10F), else Ironwail's RGB10_A2.
[[nodiscard]] qvk_format sceneImageFormat();

// The post-process's (and the mirror's) Tone: exposure (0: no curve), knee, white point, the grade's strength (0:
// none); `grade`: the table of the grade chosen, GradeLUT_ (0: none).
[[nodiscard]] glm::vec4 toneOf(qvk_tex& grade);

// An eye can be drawn straight into its swapchain image (the Quest's fixed foveation) with its look
// kept: the scene's shaders roll their colours off with the tone curve themselves (exposure 1; VR_SceneTone), no
// headset gamma or contrast, and the grade, dither, bullet time's look and comfort vignette, when wanted, in the
// finish that reads the tile (VR_Finish_Draw). The bloom and the underwater wobble: the caller's.
[[nodiscard]] bool postInScene();
// Whether such an eye needs the finish now (r_view_t::finish): the dither alone doesn't when the scene's shaders add it
// (vr_dither_in_scene: VR_SceneDither, sceneDithered).
[[nodiscard]] bool finishWanted();

// Such an eye's scene goes into a float image in the tile (R_TARGET_TILE), which the finish writes into the headset's:
// the scene's shaders write above 1 and don't dither, the curve and the dither are the finish's. Set, like
// sceneDithered, by who sets the eyes' views up (vr_stereo.cpp), before their set-up.
inline bool curveInFinish = false; // seat-shared: the eyes' of the frame

// This eye's scene shaders dithered into its image themselves (VR_SceneDither; false before each eye: vr_stereo.cpp).
inline bool sceneDithered = false;

} // namespace qvr::tonemap
