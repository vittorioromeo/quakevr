#include "common/constants.glsl"
layout(early_fragment_tests) in;

QVR_BLOCK
{
	QVR_TEX TexAccum_;
	QVR_TEX TexReveal_;
	QVR_TEX TexAccumSamples_; // MSAA
	QVR_TEX TexRevealSamples_;
};
#if MSAA
	#define TexAccum			QVR_MS_ARRAY(TexAccumSamples_)
	#define TexReveal			QVR_MS_ARRAY(TexRevealSamples_)
	#define FetchSample(s, c)	texelFetch(s, ivec3(c, QVR_VIEW), gl_SampleID)
#else
	#define TexAccum			QVR_ARRAY(TexAccum_)
	#define TexReveal			QVR_ARRAY(TexReveal_)
	#define FetchSample(s, c)	texelFetch(s, ivec3(c, QVR_VIEW), 0)
#endif

layout(location=0) out vec4 out_fragcolor;

vec3 LinearToGamma(vec3 v)
{
#if LINEAR_SPACE_OIT
	return sqrt(max(v, 0.0)); // QVR: above 1 kept for the eyes' float scene (OIT_MAX; a unorm target clamps)
#else
	return max(v, 0.0); // QVR: above 1 kept for the eyes' float scene (OIT_MAX; a unorm target clamps)
#endif
}

// get the max value between three values
float max3(vec3 v)
{
	return max(max(v.x, v.y), v.z);
}

void main()
{
	ivec2 coords = ivec2(QVR_FRAGCOORD.xy);
	float revealage = FetchSample(TexReveal, coords).r;
	// Note: we're using the stencil buffer to discard pixels with no contribution
	//if (revealage >= 0.999)
	//	discard;

	vec4 accumulation = FetchSample(TexAccum, coords);
	// suppress overflow
	if (isinf(max3(abs(accumulation.rgb))))
		accumulation.rgb = vec3(accumulation.a);

	vec3 average_color = accumulation.rgb / max(accumulation.a, 1e-5);
	out_fragcolor = vec4(LinearToGamma(average_color), 1.0 - revealage);
}
