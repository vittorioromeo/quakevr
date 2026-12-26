QVR_BLOCK
{
	vec4 UVScaleWarpTime; // xy=Scale z=Warp w=Time
	vec4 BlendColor;
	vec4 Blood; // hit floor, hit horizontal/vertical bias, health pulse
	vec4 BloodViewport; // origin and reciprocal size
	vec4 BloodSize; // independent hit and health coverage, 0..1
	QVR_TEX Tex_;
};
#define Tex QVR_ARRAY(Tex_)
#include "common/blood.glsl"

layout(location=0) in vec2 in_uv;

layout(location=0) out vec4 out_fragcolor;

void main()
{
	vec2 uv = in_uv;
	vec2 uv_scale = UVScaleWarpTime.xy;

#if WARP
	float time = UVScaleWarpTime.w;
	float aspect = QVR_DFDY(uv.y) / dFdx(uv.x);
	vec2 warp_amp = UVScaleWarpTime.zz;
	warp_amp.y *= aspect;
	uv = warp_amp + uv * (1.0 - 2.0 * warp_amp); // remap to safe area
	uv += warp_amp * sin(vec2(uv.y / aspect, uv.x) * (3.14159265 * 8.0) + time);
#endif // WARP

	out_fragcolor = texture(Tex, vec3(uv * uv_scale, QVR_VIEW));
	out_fragcolor.rgb = mix(out_fragcolor.rgb, vec3(0.42, 0.008, 0.015), QvrBloodAlpha()); // blood on the screen (QvrBloodAlpha)
	out_fragcolor.rgb = mix(out_fragcolor.rgb, BlendColor.rgb, BlendColor.a);
}
