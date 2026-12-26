#if BINDLESS
	#extension GL_ARB_bindless_texture : require
#else
	layout(binding=0) uniform sampler2D Tex;
#endif

#include "common/framedata.glsl"
#define OIT_MAX SceneTone.x // QVR: as the world shader's (above 1 in the eyes' float scene: lava's glow)
#include "common/noise.glsl"
#include "world/liquid.glsl"
// What a liquid's own shader needs of it.
#include "ambient/rainmap.glsl"
#include "ambient/flash_open.glsl"
#include "world/flash_liquid.glsl" // lightning on it (vr/vr_glsl_flash.h)

layout(location=0) flat in float in_alpha;
layout(location=1) in vec2 in_uv;
layout(location=2) in vec3 in_pos;
#if BINDLESS
	layout(location=3) flat in uvec2 in_sampler;
#endif
layout(location=4) flat in uint in_flags; // QVR
layout(location=20) in float in_rim; // QVR: the shoreline foam's distance (LiquidFoam)

#define OIT_OUTPUT_OUTPUT_NAME out_fragcolor
#include "common/oit_output.glsl"
#include "common/temporal.glsl" // temporal AA's motion vectors (vr/vr_temporal.cpp): a liquid's, flagged
#include "common/temporal_out.glsl"

void main()
{
	QVR_TEMPORAL_WRITE(0.5); // QVR
	vec3 pos = in_pos + EyePos; // QVR: the liquid's look (vr_water_*), in the world
	vec3 facing = normalize(cross(dFdx(pos), dFdy(pos)));
	facing = dot(facing, in_pos) > 0. ? -facing : facing;
	uint liquid = LiquidKind(in_flags);
	vec3 waves = LiquidWaves(pos, facing, liquid);
	vec2 uv = LiquidWarp(in_uv, liquid) + waves.xy * vec2(0.02, -0.02);
#if BINDLESS
	sampler2D Tex = sampler2D(in_sampler);
#endif
	vec4 result = texture(Tex, uv);
	vec3 n = LiquidNormal(waves, facing); // QVR
	float alpha = in_alpha;
	vec3 liquid_tex = result.rgb; // QVR
	result.rgb = QvrSceneTone(LiquidShade(result.rgb, result.rgb, vec3(1.0), pos, n, facing, waves.z, liquid, alpha)); // QVR: lava's glow above 1 in the eyes' float scene (vr_tonemap)
	result.rgb = min(LiquidFoam(result.rgb, liquid_tex, vec3(1.0), pos, facing, waves.z, in_rim, liquid, false, alpha), vec3(max(SceneTone.x, 1.0))); // QVR
	result.rgb = QvrLiquidFlash(result.rgb, pos, n); // QVR: lightning on it
	result.rgb = ApplyFog(result.rgb, in_pos);
	result.a *= alpha; // QVR
	result = LiquidRefract(result, pos, n, facing, liquid); // QVR
	result = LiquidBlood(result, pos, facing, liquid, clamp(dot(liquid_tex, vec3(0.3, 0.59, 0.11)) * 3.0 + 0.2, 0.4, 1.0)); // QVR: blood in it (vr_water_blood)
	result.a *= LiquidEdge; // QVR: the wavy edge (LiquidFoam): what is behind seen past it
	out_fragcolor = result;
#if DITHER
	if (Fog.w > 0.)
	{
		out_fragcolor.rgb = sqrt(out_fragcolor.rgb);
		if (ScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * ScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0
		out_fragcolor.rgb *= out_fragcolor.rgb;
	}
#else
	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0
#endif
}
