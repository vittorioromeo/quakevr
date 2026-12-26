// The Quake VR draws' (vr_gfx_gl.cpp flatFovUniforms): FlatFovNumbers.x 0, as they are linked: the position as it came.
#include "common/flatfov_point.glsl"
vec3 FlatFovDrawn(vec3 p)
{
	return FlatFovNumbers.x > 0.0 ? FlatFovPoint(p, FlatFovEye, FlatFovAxis, FlatFovNumbers) : p;
}
