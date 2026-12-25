// The Quake VR draws' (vr_gfx_gl.cpp flatFovUniforms): FlatFovNumbers.x 0, as they are linked: the position as it came.
layout(location = 94) uniform vec3 FlatFovEye;
layout(location = 95) uniform vec3 FlatFovAxis;
layout(location = 96) uniform vec3 FlatFovNumbers;
#include "common/flatfov_point.glsl"
vec3 FlatFovDrawn(vec3 p)
{
	return FlatFovNumbers.x > 0.0 ? FlatFovPoint(p, FlatFovEye, FlatFovAxis, FlatFovNumbers) : p;
}
