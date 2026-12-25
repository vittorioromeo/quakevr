#include "common/framedata.glsl"
#include "common/noise.glsl"
#include "sky/flash.glsl" // lightning

layout(binding=2) uniform samplerCube Skybox;

layout(location=0) in vec3 in_dir;

layout(location=0) out vec4 out_fragcolor;

void main()
{
#if ANIM
	float t1 = WindPhase;
	float t2 = fract(t1) - 0.5;
	float blend = abs(t1 * 2.0);
	vec3 dir = normalize(in_dir);
	vec4 base = texture(Skybox, in_dir);
	vec4 layer1 = texture(Skybox, dir + t1 * WindDir);
	vec4 layer2 = texture(Skybox, dir + t2 * WindDir);
	layer1.a *= 1.0 - blend;
	layer2.a *= blend;
	layer1.rgb *= layer1.a;
	layer2.rgb *= layer2.a;
	vec4 combined = layer1 + layer2;
	out_fragcolor = vec4(base.rgb * (1.0 - combined.a) + combined.rgb, 1);
#else
	out_fragcolor = texture(Skybox, in_dir);
#endif
	out_fragcolor.rgb = mix(out_fragcolor.rgb, SkyFog.rgb, SkyFog.a);
	out_fragcolor.rgb = QvrSkyFlash(out_fragcolor.rgb, normalize(vec3(in_dir.z, -in_dir.x, in_dir.y))); // QVR: lightning
#if DITHER
	out_fragcolor.rgb = sqrt(out_fragcolor.rgb);
	if (ScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * ScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0
	out_fragcolor.rgb *= out_fragcolor.rgb;
#else
	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0
#endif
}
