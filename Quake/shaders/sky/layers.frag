#include "common/framedata.glsl"
#include "common/noise.glsl"
#include "sky/flash.glsl" // lightning

layout(location=0) in vec3 in_dir;
layout(location=1) flat in uvec2 in_textures; // the solid layer, the clouds
#define SolidLayer QVR_2D(in_textures.x)
#define AlphaLayer QVR_2D(in_textures.y)

layout(location=0) out vec4 out_fragcolor;

void main()
{
	vec2 uv = normalize(in_dir).xy * (189.0 / 64.0);
	vec4 result = texture(SolidLayer, uv + Time / 16.0);
	vec4 layer = texture(AlphaLayer, uv + Time / 8.0);
	result.rgb = mix(result.rgb, layer.rgb, layer.a);
	result.rgb = mix(result.rgb, SkyFog.rgb, SkyFog.a);
	result.rgb = QvrSkyFlash(result.rgb, normalize(vec3(in_dir.xy, in_dir.z / 3.0))); // QVR: lightning (the way there, not flattened)
	out_fragcolor = result;
	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0
}
