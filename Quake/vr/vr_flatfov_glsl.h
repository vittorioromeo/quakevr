// vr_flatfov_glsl.h -- flatscreen play's model FOV in the shaders (flatplay::modelFov, vr_flatplay.hpp): a world position to where it is
// drawn. Across the view axis scaled, along it left alone: the view's depth, so its depth against the world, stays exact.
#pragma once

#define QVR_FLATFOV_POINT_GLSL "" // Quake/shaders/common/flatfov_point.glsl

// The Quake VR draws' (vr_gfx_gl.cpp flatFovUniforms): FlatFovNumbers.x 0, as they are linked: the position as it came.
#define QVR_FLATFOV_GFX_GLSL "" // Quake/shaders/gfx/flatfov.glsl
