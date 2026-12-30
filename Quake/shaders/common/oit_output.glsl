#include "common/constants.glsl"
#define OUT_COLOR OIT_OUTPUT_OUTPUT_NAME
#ifndef OIT_MAX // QVR: the brightest it keeps (the world's and the liquids' shaders: SceneTone.x, above 1 in the eyes' float scene)
#define OIT_MAX 1.0
#endif
#if OIT
	vec4 OUT_COLOR;
	layout(location=0) out vec4 out_accum;
	layout(location=1) out float out_reveal;

	vec3 GammaToLinear(vec3 v)
	{
#if LINEAR_SPACE_OIT
		return v*v;
#else
		return v;
#endif
	}

	void main_body();

	void main()
	{
		main_body();
		OUT_COLOR = clamp(OUT_COLOR, vec4(0.0), vec4(vec3(max(OIT_MAX, 1.0)), 1.0)); // OIT keeps colours above 1 (OIT_MAX: the eyes' float scene)
		vec4 color = vec4(GammaToLinear(OUT_COLOR.rgb), OUT_COLOR.a);
		float z = 1./QVR_FRAGCOORD.w;
#if LINEAR_SPACE_OIT
		float d = z / 2e5;
		float falloff = d * d;
#else
		float falloff = z / 1e7;
#endif
		float weight = clamp(color.a * color.a * 0.03 / (1e-5 + falloff), 1e-2, 3e3);
		out_accum = vec4(color.rgb, color.a * (weight * OIT_WEIGHT_SCALE));
		out_accum.rgb *= out_accum.a;
		out_reveal = color.a;
	}

	#define main main_body
#else
	layout(location=0) out vec4 OUT_COLOR;
#endif // OIT
