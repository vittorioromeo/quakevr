#include "common/framedata.glsl"

#include "ambient/grass.glsl"

layout(location=0) in vec3 in_color;
layout(location=1) in vec3 in_viewVec;
layout(location=2) in vec4 in_blade; // x: across (units), y: along (units), z: its length, w: its seed
layout(location=3) in vec4 in_fire;  // grassfire: x: the blade's burn 0..1, y: its embers 1..0, z: the glow (0: not alight), w: across, -1..1

layout(location=0) out vec4 out_fragcolor;

#define QVR_HASH12_NAME GrassHash
#include "common/hash12.glsl"

#include "ambient/fire_light.glsl"

void main()
{
	// A low-res texture on the blade: texels GrassParams3.y units square in the blade's own space (they bend with it),
	// nearest-sampled: each texel one mottled step, a few dark specks; the root-to-tip shade stepped per texel row
	float texel = GrassParams3.y;
	bool pixels = texel > 0.001;
	vec2 cell = pixels ? floor(in_blade.xy / texel) : vec2(0.0);
	float along = pixels ? (cell.y + 0.5) * texel : in_blade.y;
	float tq = clamp(along / max(in_blade.z, 0.01), 0.0, 1.0);
	float grad = (tq < 0.5) ? mix(GrassLook0.w, 1.0, tq * 2.0) : mix(1.0, GrassLook0.z, (tq - 0.5) * 2.0);
	vec3 col = in_color * grad * mix(vec3(1.0), vec3(1.06, 1.0, 0.82), tq); // (tips toward dead straw)
	if (pixels)
	{
		vec2 sc = cell + vec2(in_blade.w * 517.0, in_blade.w * 291.0);
		float n1 = GrassHash(sc);
		float n2 = GrassHash(sc + vec2(71.3, 19.7));
		col *= 1.0 + GrassLook1.y * (floor(n1 * 4.0) / 3.0 - 0.5) * 1.4;
		if (n2 < GrassLook1.z)
			col *= 0.5;
	}
	// grassfire: a blade alight. The fire's line goes from the tip down past the root as the blade burns (in_fire.x), bright
	// and uneven by texel; behind it the charred blade glows on its edges and tip, cooling with the distance; then the
	// embers left: single texels, each out at its own moment (in_fire.y). Added light: the same in the dark and by day.
	if (in_fire.z > 0.001)
	{
		vec2 fc = (pixels ? cell : floor(in_blade.xy / 0.4)) + vec2(in_blade.w * 317.0, in_blade.w * 733.0);
		float f1 = GrassHash(fc + vec2(13.1, 57.9));
		float f2 = GrassHash(fc + vec2(91.7, 3.3));
		float across = in_fire.w;
		if (pixels && abs(in_blade.x) > 0.0001)
			across = clamp(across * (cell.x + 0.5) * texel / in_blade.x, -1.0, 1.0); // (at the texel's middle)
		float front = 1.05 - 1.3 * in_fire.x;
		float flick = 0.7 + 0.3 * sin(GrassParams0.x * 23.0 + in_blade.w * 41.0 + fc.y * 2.3);
		// (tq - front over 0: the fire has passed here. burnall: the light itself is the moss's and the webs' too)
		col += QvrFireLight(tq - front, QvrFireRim(across, tq), in_fire.xy, f1, f2, flick, in_fire.z);
	}
	col = ApplyFog(col, in_viewVec);
	out_fragcolor = vec4(QvrSceneTone(col), 1.0);
}
