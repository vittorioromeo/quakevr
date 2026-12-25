#include "common/constants.glsl"
#include "common/framedata.glsl"
#include "common/noise.glsl"

layout(location=0) in vec2 in_uv;
layout(location=1) in vec4 in_color;
layout(location=2) in vec3 in_pos;

layout(location=1) uniform float RetroParticles; // QVR: retro textures' Particles set (vr/vr_retro.h; 0 none)
#define QVR_RETRO_LUT QVR_RETRO_LUT_UNIT_SPRITE
#include "common/retro.glsl" // retro textures (vr/vr_retro.h)

#define OIT_OUTPUT_OUTPUT_NAME out_fragcolor
#include "common/oit_output.glsl"

void main()
{
	out_fragcolor = in_color; // (QVR: a particle behind a shown gate isn't drawn: its vertex shader)
	float radius = length(in_uv);
	int rs = int(RetroParticles + 0.5); // QVR: retro textures: snapped, a square (as Quake drew them); its colour in
	if (rs > 0 && rs < 64 && RetroInfo.x > 0.0 && RetroSets[rs * 3 + 2].w < 0.5) // the palette, dithered by where it is
	{
		RetroP0 = RetroSets[rs * 3];
		RetroP1 = RetroSets[rs * 3 + 1];
		RetroFar = 0.0;
		if (RetroP0.w > 0.0)
			radius = max(abs(in_uv.x), abs(in_uv.y));
		vec3 at = (in_pos + EyePos) / max(RetroP0.x, 0.0625);
		out_fragcolor.rgb = RetroQuant(out_fragcolor.rgb, floor(at.xy + at.zz));
	}
	out_fragcolor.rgb = ApplyFog(out_fragcolor.rgb, in_pos);
	float pixel = fwidth(radius);
	out_fragcolor.a *= clamp((1. - radius) / pixel, 0., 1.);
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
