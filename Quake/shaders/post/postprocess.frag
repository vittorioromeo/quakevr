#include "common/palette.glsl"
#include "common/noise.glsl"

#include "post/postprocess.glsl" // the eyes' bloom (vr_bloom.cpp), under-water view (vr/vr_water.cpp), tone curve, grade and dither (vr/vr_tonemap.cpp)

layout(location=0) out vec4 out_fragcolor;

void main()
{
	vec2 pixel = QVR_FRAGCOORD.xy;
	float gamma = Params.x;
	float contrast = Params.y;
	float scale = Params.z;
	float dither = Params.w;
#if PALETTIZE // the Quake VR underwater taps below only without PALETTIZE
	out_fragcolor = texelFetch(GammaTexture, ivec3(ivec2(pixel), QVR_VIEW), 0);
#else
	if (!(WaterParams[QVR_VIEW].y + WaterParams[QVR_VIEW].z > 0.0)) // QVR: under water the four taps below are the colour (alpha: 1 below)
		out_fragcolor = texelFetch(GammaTexture, ivec3(ivec2(pixel), QVR_VIEW), 0);
#endif
// under water, the view wobbled and blurred; the bloom added
	vec2 pp_size = PostView.xy; // QVR: the view's size, its drawn part (QVR_POSTPROCESS_GRADE_DITHER's too: its targets may be larger)
	vec2 buv = pixel / pp_size;
	if (WaterParams[QVR_VIEW].y + WaterParams[QVR_VIEW].z > 0.0) // QVR: under water: a slow wobble of the direction looked in, in the world
	{ // (the same in both eyes, fixed to the world as the head turns), and a little blur
		vec2 buv0 = buv; // (the UI mask is read here: unwarped)
		vec4 tile = WaterTile.z > 0.0 ? WaterTile / pp_size.xyxy : vec4(0.0, 0.0, 1.0, 1.0); // QVR: the view's part warped (uv)
		vec2 lo = WaterTile.z > 0.0 ? vec2(0.0) : vec2(-1.0); // QVR: a tile's taps kept in it (the whole view's: as they were)
		vec2 tuv = (buv - tile.xy) / tile.zw;
		vec2 size = pp_size * tile.zw;
		vec2 ndc = tuv * 2.0 - 1.0;
		vec3 dir = normalize(WaterFwd[QVR_VIEW] + WaterLeft[QVR_VIEW] * ((ndc.x - WaterProj[QVR_VIEW].x) / WaterProj[QVR_VIEW].y) + WaterUp[QVR_VIEW] * ((ndc.y - WaterProj[QVR_VIEW].z) / WaterProj[QVR_VIEW].w));
		float t = WaterParams[QVR_VIEW].x;
		vec2 w = vec2(sin(dot(dir, vec3(6.1, 2.3, 4.7)) + t * 1.1) + 0.5 * sin(dot(dir, vec3(-3.7, 8.3, 2.9)) - t * 1.6),
			sin(dot(dir, vec3(2.9, -5.9, 6.3)) + t * 0.9) + 0.5 * sin(dot(dir, vec3(7.7, 1.9, -4.9)) + t * 1.4));
		vec2 aspect = vec2(size.y / size.x, 1.0);
		tuv = clamp(tuv + w * (WaterParams[QVR_VIEW].y * aspect), vec2(0.0), vec2(1.0));
		buv = tile.xy + tuv * tile.zw;
		vec2 b = max(WaterParams[QVR_VIEW].z, 0.5 / size.y) * aspect;
		out_fragcolor.rgb = (texture(WaterScene, vec3(QvrViewUV(tile.xy + clamp(tuv + b, lo, 1.0 - lo) * tile.zw, SceneMap), QVR_VIEW)).rgb +
			texture(WaterScene, vec3(QvrViewUV(tile.xy + clamp(tuv - b, lo, 1.0 - lo) * tile.zw, SceneMap), QVR_VIEW)).rgb +
			texture(WaterScene, vec3(QvrViewUV(tile.xy + clamp(tuv + vec2(b.x, -b.y), lo, 1.0 - lo) * tile.zw, SceneMap), QVR_VIEW)).rgb +
			texture(WaterScene, vec3(QvrViewUV(tile.xy + clamp(tuv + vec2(-b.x, b.y), lo, 1.0 - lo) * tile.zw, SceneMap), QVR_VIEW)).rgb) * 0.25;
		if (WaterParams[QVR_VIEW].w > 0.0) // QVR: flat: the 2D layer (menu, console, HUD) over the scene: any pixel it covers (alpha, 2 bits: a fade too) stays unwarped
		{
			vec4 ui = texture(WaterScene, vec3(QvrViewUV(buv0, SceneMap), QVR_VIEW));
			out_fragcolor.rgb = mix(out_fragcolor.rgb, ui.rgb, smoothstep(0.0, 0.34, ui.a));
		}
	}
	if (BloomStrength > 0.0) // QVR: by one bilinear tap, the smoothing done at the quarter (vr_bloom.cpp)
		out_fragcolor.rgb += texture(BloomTexture, vec3(QvrViewUV(buv, BloomMap), QVR_VIEW)).rgb * BloomStrength; // under water, the view wobbled and blurred; the bloom added
#if PALETTIZE == 1
	vec2 noiseuv = floor(pixel * scale) + 0.5;
	out_fragcolor.rgb = sqrt(out_fragcolor.rgb);
	out_fragcolor.rgb += DITHER_NOISE(noiseuv) * dither;
	out_fragcolor.rgb *= out_fragcolor.rgb;
#endif // PALETTIZE == 1
#if PALETTIZE
	ivec3 clr = ivec3(clamp(out_fragcolor.rgb, 0., 1.) * 127. + 0.5);
	uint remap = Palette[texelFetch(PaletteLUT, clr, 0).x & 255u];
	out_fragcolor.rgb = vec3(UnpackRGB8(remap)) * (1./255.);
#else
	out_fragcolor.rgb *= contrast;
	if (Tone.x > 0.0) // QVR: the eye's float scene rolled off instead of clipped (vr_tonemap)
		out_fragcolor.rgb = QvrTonemap(out_fragcolor.rgb * Tone.x, Tone.yz);
	if (gamma != 1.0) // QVR: the eyes' (vr_gamma) is 1: no pow for every pixel
		out_fragcolor.rgb = pow(max(out_fragcolor.rgb, 0.0), vec3(gamma));
	out_fragcolor.a = 1.0;
#include "post/grade_dither.glsl" // graded (vr_grade) and dithered into the 8-bit image
#endif // PALETTIZE
}
