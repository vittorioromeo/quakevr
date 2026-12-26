// vr_glsl_gatepicture.h -- following a ray into the hub gate's picture (vr_gatepicture.cpp: the half sphere ahead of its
// eye, equal areas, x ahead, y right, z up; a: how far each texel is): for the gate's faces (vr_glsl_surface.h,
// LiquidGatePicture) and the step through it (vr_gatetransition.cpp). Needs `uniform sampler2D GatePictureTex`.
#pragma once

// clang-format off
#define QVR_GATE_PICTURE_GLSL "" // Quake/shaders/common/gate_picture.glsl
// clang-format on
