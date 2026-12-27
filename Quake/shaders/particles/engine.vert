#include "common/framedata.glsl"

layout(location=0) in vec3 in_pos;
layout(location=1) in vec4 in_color;

layout(location=0) out vec2 out_uv;
layout(location=1) out vec4 out_color;
layout(location=2) out vec3 out_pos;

#include "particles/engine_block.glsl"
#define ProjScale	(QVR_VIEW == 0 ? Params.xy : RightScale)
#define UVScale	Params.z

#include "common/behind_gate.glsl" // behind a teleporter shown in this view
void main()
{
	// figure the current corner: (-1, -1), (-1, 1), (1, -1) or (1, 1)
	uvec2 flipsign = uvec2(gl_VertexIndex, gl_VertexIndex >> 1) << 31;
	vec2 corner = uintBitsToFloat(floatBitsToUint(-1.0) ^ flipsign);

	// project the center of the particle
	gl_Position = ViewProj * vec4(in_pos, 1.0);

	// hack a scale up to keep particles from disappearing
	float depthscale = max(1.0 + gl_Position.w * 0.004, 1.08);

	// perform the billboarding
	gl_Position.xy += ProjScale * uintBitsToFloat(floatBitsToUint(vec2(depthscale)) ^ flipsign);

	out_pos = in_pos - EyePos; // FIXME: use corner position
	out_uv = corner * UVScale;
	out_color = in_color;
#if OIT
	out_color.a *= 0.9;
#endif
	// QVR: hidden by the view through a shown gate (a see-through surface: no depth): the whole particle, tested once
	// a corner (in_pos is its centre at every corner: the fragments' test was the same for all), its quad outside the
	// clip volume; no discard in the fragment shader (its fwidth after one was undefined)
	if (BehindShownGate(in_pos))
		gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
}
