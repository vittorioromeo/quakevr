#include "common/constants.glsl"
#include "common/framedata.glsl"
#include "common/noise.glsl"

layout(binding=0) uniform sampler2D Tex;
layout(binding=1) uniform sampler2D SceneDistances; // QVR: soft sprites (vr/vr_water.cpp's opaqueSceneDistances)
layout(location=0) uniform vec4 Soft; // QVR: x the fade distance (0: none), y 1: soft (premultiplied, after the translucent pass: r_sprite.c)
layout(location=1) uniform vec4 RetroSprite; // QVR: retro textures (vr/vr_retro.h): x the set (0 none), yz the texture's Quake size
#define QVR_RETRO_LUT QVR_RETRO_LUT_UNIT_SPRITE
#include "common/retro.glsl" // retro textures (vr/vr_retro.h)

layout(location=0) in vec2 in_uv;
layout(location=1) in vec3 in_pos;
layout(location=2) in float in_depth; // QVR

layout(location=0) out vec4 out_fragcolor;

#include "common/behind_gate.glsl" // behind a teleporter shown in this view
void main()
{
	vec2 duvdx = dFdx(in_uv), duvdy = dFdy(in_uv); // QVR: retro textures
	vec3 dpdx = dFdx(in_pos), dpdy = dFdy(in_pos);
	if (RetroInfo.x > 0.0 && RetroSprite.x >= 0.5)
		RetroBegin(RetroSprite.x, RetroSprite.yz, duvdx, duvdy, dpdx, dpdy, normalize(cross(dpdx, dpdy)));
	vec4 result = Retro > 0 ? RetroSample(Tex, in_uv, duvdx, duvdy, true) : texture(Tex, in_uv);
	// QVR: hidden by the view through the gate (a see-through surface: no depth); after the derivatives and the
	// texture read, which a discard before them leaves undefined
	if (BehindShownGate(in_pos + EyePos))
		discard;
	if (result.a < 0.666)
		discard;
	result.rgb = ApplyFog(result.rgb, in_pos);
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
// soft sprites, fading out close in front of the scene
	if (Soft.y > 0.0) // QVR: soft: fading out as the opaque scene comes close behind (its distances: half size, the nearest of four)
	{
		float f = 1.0;
		if (Soft.x > 0.0)
		{
			ivec2 p = min(ivec2(gl_FragCoord.xy) >> 1, textureSize(SceneDistances, 0) - 1);
			f = clamp((texelFetch(SceneDistances, p, 0).r - in_depth) / Soft.x, 0.0, 1.0);
			f = f * f * (3.0 - 2.0 * f);
			if (f < 0.004)
				discard; // nor its depth
		}
		f *= Soft.z; // its entity's alpha (r_sprite.c: AD's see-through flames)
		out_fragcolor = vec4(out_fragcolor.rgb * f, f);
	} // soft sprites, fading out close in front of the scene
}
