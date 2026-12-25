layout(binding=0) uniform sampler2D Tex;

#include "common/framedata.glsl" // lightning; its own Fog and ScreenDither under other names for it
#include "common/noise.glsl"
#include "sky/flash.glsl"

layout(location=2) uniform vec4 BoxFog; // QVR: was Fog
layout(location=3) uniform float BoxDither; // QVR: was ScreenDither
#define ScreenDither BoxDither // QVR

layout(location=0) in vec3 in_dir;
layout(location=1) in vec2 in_uv;

layout(location=0) out vec4 out_fragcolor;

void main()
{
	out_fragcolor = texture(Tex, in_uv);
	out_fragcolor.rgb = mix(out_fragcolor.rgb, BoxFog.rgb, BoxFog.w); // QVR: was Fog
	out_fragcolor.rgb = QvrSkyFlash(out_fragcolor.rgb, normalize(in_dir)); // QVR: lightning
#if DITHER
	out_fragcolor.rgb = sqrt(out_fragcolor.rgb);
	if (ScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * ScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0
	out_fragcolor.rgb *= out_fragcolor.rgb;
#else
	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0
#endif
}
