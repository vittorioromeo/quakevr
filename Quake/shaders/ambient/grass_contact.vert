// grassshade: contact shading (vr_grass_contact, a cheap fake beside the flashlight's grass shadows): a soft dark disc
// on the floor round each land blade's root, multiplied over the floor; the discs overlap, so dense grass darkens the
// floor more. vr_grass.cpp drawContact (GLS_BLEND_MULTIPLY, no depth write), the blades' own instanced attributes.
#include "common/framedata.glsl"

#include "ambient/grass.glsl"

layout(location=0) in vec4 in_posHeight;
layout(location=1) in vec4 in_normYaw;
layout(location=2) in vec4 in_lightWidth;
layout(location=3) in vec4 in_floorSeed;

#include "ambient/grass_thin.glsl"

layout(location=0) out vec3 out_disc; // xy: across the disc (-1..1), z: its darkness

void main()
{
	vec3 root = in_posHeight.xyz;
	float dist = length(root - EyePos);
	float wide;
	float fade = GrassSize(in_floorSeed.a, dist, wide);
	if (in_lightWidth.a < 0.0 || fade <= 0.001 || GrassLook1.w <= 0.0)
	{
		gl_Position = vec4(2.0, 2.0, 2.0, 1.0); // (under water, too far, off: none)
		out_disc = vec3(0.0);
		return;
	}
	vec3 n = normalize(in_normYaw.xyz);
	vec3 u = normalize(cross(n, abs(n.z) < 0.9 ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0)));
	vec3 v = cross(n, u);
	vec2 c = vec2((gl_VertexIndex & 1) == 0 ? -1.0 : 1.0, (gl_VertexIndex & 2) == 0 ? -1.0 : 1.0);
	float r = clamp(in_posHeight.w * GrassParams0.w * 0.45, 2.0, 7.0) * sqrt(wide); // (a tall blade's a wider disc)
	// (the root sunk 0.35 into the floor: the disc just over it, a little more far off against z-fighting)
	vec3 p = root + n * (0.45 + dist * 0.0015) + (u * c.x + v * c.y) * r;
	out_disc = vec3(c, GrassLook1.w * fade);
	gl_Position = ViewProj * vec4(p, 1.0);
}
