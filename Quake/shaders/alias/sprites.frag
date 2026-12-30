#include "common/constants.glsl"
#include "common/framedata.glsl"
#include "common/noise.glsl"

QVR_BLOCK
{
	vec4 Soft; // QVR: x the fade distance (0: none), y 1: soft (premultiplied, after the translucent pass: r_sprite.c)
	vec4 RetroSprite; // QVR: retro textures (common/retro.glsl): x the set (0 none), yz the texture's Quake size
	QVR_TEX Tex_;
};
#define Tex QVR_2D(Tex_)
QVR_VIEW_IMAGE(QVR_VI_DISTANCES) sampler2DArray SceneDistances; // QVR: soft sprites (vr/vr_water.cpp's opaqueSceneDistances)
#include "common/retro.glsl" // retro textures (RetroBegin)

layout(location=0) in vec2 in_uv;
layout(location=1) in vec3 in_pos;
layout(location=2) in float in_depth; // QVR

layout(location=0) out vec4 out_fragcolor;

#include "common/behind_gate.glsl" // behind a teleporter shown in this view
void main()
{
	vec4 result;
	if (RetroInfo.x > 0.0 && RetroSprite.x >= 0.5)
	{
		vec2 duvdx = dFdx(in_uv), duvdy = QVR_DFDY(in_uv);
		vec3 dpdx = dFdx(in_pos), dpdy = QVR_DFDY(in_pos);
		RetroBegin(RetroSprite.x, RetroSprite.yz, duvdx, duvdy, dpdx, dpdy, normalize(cross(dpdx, dpdy)));
		result = Retro > 0 ? RetroSample(Tex_, in_uv, duvdx, duvdy, true) : textureGrad(Tex, in_uv, duvdx, duvdy);
	}
	else
		result = texture(Tex, in_uv);
	// QVR: hidden by the view through the gate (a see-through surface: no depth); after the derivatives and the
	// texture read, which a discard before them leaves undefined
	if (result.a < 0.666 || BehindShownGate(in_pos + EyePos))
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
			ivec2 p = min(ivec2(QVR_FRAGCOORD.xy) >> 1, textureSize(SceneDistances, 0).xy - 1);
			f = clamp((texelFetch(SceneDistances, ivec3(p, QVR_VIEW), 0).r - in_depth) / Soft.x, 0.0, 1.0);
			f = f * f * (3.0 - 2.0 * f);
			if (f < 0.004)
				discard; // nor its depth
		}
		f *= Soft.z; // its entity's alpha (r_sprite.c: AD's see-through flames)
		out_fragcolor = vec4(out_fragcolor.rgb * f, f);
	} // soft sprites, fading out close in front of the scene
}
