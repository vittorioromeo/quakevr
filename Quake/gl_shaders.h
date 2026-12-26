/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/

////////////////////////////////////////////////////////////////
//
// Compile-time options
//
////////////////////////////////////////////////////////////////

#define LINEAR_SPACE_OIT			0
#define SHOW_ACTIVE_LIGHT_CLUSTERS	0
#define SHOW_WORLD_NORMALS			0

#include "vr/vr_glsl.h" // QVR: Quake VR's GLSL, spliced into the shaders below by name

////////////////////////////////////////////////////////////////
//
// GUI
//
////////////////////////////////////////////////////////////////

static const char gui_vertex_shader[] =
"layout(location=0) in vec2 in_pos;\n"
"layout(location=1) in vec2 in_uv;\n"
"layout(location=2) in vec4 in_color;\n"
"\n"
"layout(location=0) centroid out vec2 out_uv;\n"
"layout(location=1) centroid out vec4 out_color;\n"
"\n"
"void main()\n"
"{\n"
"	gl_Position = vec4(in_pos, 0.0, 1.0);\n"
"	out_uv = in_uv;\n"
"	out_color = in_color;\n"
"}\n";

////////////////////////////////////////////////////////////////

// QVR BEGIN: MenuRecolor (vr/vr_menubrand.cpp): while the menus draw, their browns, tans, oranges
// and yellows (Oklab hues 40 to 115 degrees, fading out to 10 and 150) have their hue turned towards a target hue,
// in Oklab's lightness, chroma and hue: the lightness kept as it is (highlights stay bright, shadows dark, the
// contrast the same), the chroma times z (less only where the target's hue has no such colour in sRGB). Greys stay
// grey; blues, purples and greens stay as they are; colours near the target hardly move.
// QVR END
static const char gui_fragment_shader[] =
"layout(binding=0) uniform sampler2D Tex;\n"
"\n"
"layout(location=0) uniform vec4 MenuRecolor; // QVR: x strength (0: off), y target hue (Oklab, radians), z chroma scale\n"
"\n"
"layout(location=0) centroid in vec2 in_uv;\n"
"layout(location=1) centroid in vec4 in_color;\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
// QVR BEGIN: Oklab conversions for VR's colour grading
"vec3 LinearToOklab(vec3 c)\n"
"{\n"
"	vec3 lms = mat3(0.4122214708, 0.2119034982, 0.0883024619,\n"
"	                0.5363325363, 0.6806995451, 0.2817188376,\n"
"	                0.0514459929, 0.1073969566, 0.6299787005) * c;\n"
"	lms = sign(lms) * pow(abs(lms), vec3(1.0/3.0));\n"
"	return mat3(0.2104542553, 1.9779984951, 0.0259040371,\n"
"	            0.7936177850, -2.4285922050, 0.7827717662,\n"
"	            -0.0040720468, 0.4505937099, -0.8086757660) * lms;\n"
"}\n"
"\n"
"vec3 OklabToLinear(vec3 lab)\n"
"{\n"
"	vec3 lms = mat3(1.0, 1.0, 1.0,\n"
"	                0.3963377774, -0.1055613458, -0.0894841775,\n"
"	                0.2158037573, -0.0638541728, -1.2914855480) * lab;\n"
"	lms = lms * lms * lms;\n"
"	return mat3(4.0767416621, -1.2684380046, -0.0041960863,\n"
"	            -3.3077115913, 2.6097574011, -0.7034186147,\n"
"	            0.2309699292, -0.3413193965, 1.7076147010) * lms;\n"
"}\n"
"\n"
"bool InGamut(vec3 c)\n"
"{\n"
"	return all(greaterThanEqual(c, vec3(-1e-4))) && all(lessThanEqual(c, vec3(1.0001)));\n"
"}\n"
"\n"
"vec3 Recolor(vec3 c)\n"
"{\n"
"	vec3 lab = LinearToOklab(pow(max(c, vec3(0.0)), vec3(2.2)));\n"
"	float chroma = length(lab.yz);\n"
"	if (chroma < 1e-5)\n"
"		return c;\n"
"	float hue = degrees(atan(lab.z, lab.y));\n"
"	float w = MenuRecolor.x * smoothstep(10.0, 40.0, hue) * (1.0 - smoothstep(115.0, 150.0, hue));\n"
"	if (w <= 0.0)\n"
"		return c;\n"
"	float delta = mod(degrees(MenuRecolor.y) - hue + 540.0, 360.0) - 180.0;\n"
"	float h = radians(hue + delta * w);\n"
"	vec2 dir = vec2(cos(h), sin(h));\n"
"	float l = lab.x;\n"
"	float target = chroma * mix(1.0, MenuRecolor.z, w);\n"
"	vec3 rgb = OklabToLinear(vec3(l, target * dir));\n"
"	if (!InGamut(rgb))\n"
"	{\n"
"		float lo = 0.0, hi = target;\n"
"		for (int i = 0; i < 8; i++)\n"
"		{\n"
"			float mid = 0.5 * (lo + hi);\n"
"			if (InGamut(OklabToLinear(vec3(l, mid * dir))))\n"
"				lo = mid;\n"
"			else\n"
"				hi = mid;\n"
"		}\n"
"		rgb = OklabToLinear(vec3(l, lo * dir));\n"
"	}\n"
"	return pow(clamp(rgb, vec3(0.0), vec3(1.0)), vec3(1.0/2.2));\n"
"}\n"
"\n"
// QVR END
"void main()\n"
"{\n"
"	out_fragcolor = texture(Tex, in_uv) * in_color;\n"
"	if (MenuRecolor.x > 0.0) // QVR\n"
"		out_fragcolor.rgb = Recolor(out_fragcolor.rgb);\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// View blend
//
////////////////////////////////////////////////////////////////

static const char viewblend_vertex_shader[] =
"void main()\n"
"{\n"
"	ivec2 v = ivec2(gl_VertexID & 1, gl_VertexID >> 1);\n"
"	gl_Position = vec4(vec2(v) * 4.0 - 1.0, 0.0, 1.0);\n"
"}\n";

////////////////////////////////////////////////////////////////

static const char viewblend_fragment_shader[] =
QVR_BLOOD_UNIFORMS // QVR: damage and low-health peripheral feedback
"layout(location=0) uniform vec4 Color;\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
"void main()\n"
"{\n"
// QVR BEGIN: blood on the screen (QvrBloodAlpha; was out_fragcolor = Color)
"	float blood = QvrBloodAlpha();\n"
"	if (blood == 0.0) { out_fragcolor = Color; return; }\n"
"	float alpha = 1.0 - (1.0 - blood) * (1.0 - Color.a);\n"
"	vec3 rgb = vec3(0.42, 0.008, 0.015) * blood * (1.0 - Color.a) + Color.rgb * Color.a;\n"
"	out_fragcolor = vec4(rgb / max(alpha, 0.00001), alpha);\n"
// QVR END
"}\n";

////////////////////////////////////////////////////////////////
//
// View warp/scale
//
////////////////////////////////////////////////////////////////

static const char warpscale_vertex_shader[] =
"layout(location=0) out vec2 out_uv;\n"
"\n"
"void main()\n"
"{\n"
"	ivec2 v = ivec2(gl_VertexID & 1, gl_VertexID >> 1);\n"
"	out_uv = vec2(v) * 2.0;\n"
"	gl_Position = vec4(out_uv * 2.0 - 1.0, 0.0, 1.0);\n"
"}\n";

////////////////////////////////////////////////////////////////

static const char warpscale_fragment_shader[] =
QVR_BLOOD_UNIFORMS // QVR
"layout(binding=0) uniform sampler2D Tex;\n"
"\n"
"layout(location=0) uniform vec4 UVScaleWarpTime; // xy=Scale z=Warp w=Time\n"
"layout(location=1) uniform vec4 BlendColor;\n"
"\n"
"layout(location=0) in vec2 in_uv;\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
"void main()\n"
"{\n"
"	vec2 uv = in_uv;\n"
"	vec2 uv_scale = UVScaleWarpTime.xy;\n"
"\n"
"#if WARP\n"
"	float time = UVScaleWarpTime.w;\n"
"	float aspect = dFdy(uv.y) / dFdx(uv.x);\n"
"	vec2 warp_amp = UVScaleWarpTime.zz;\n"
"	warp_amp.y *= aspect;\n"
"	uv = warp_amp + uv * (1.0 - 2.0 * warp_amp); // remap to safe area\n"
"	uv += warp_amp * sin(vec2(uv.y / aspect, uv.x) * (3.14159265 * 8.0) + time);\n"
"#endif // WARP\n"
"\n"
"	out_fragcolor = texture(Tex, uv * uv_scale);\n"
"	out_fragcolor.rgb = mix(out_fragcolor.rgb, vec3(0.42, 0.008, 0.015), QvrBloodAlpha());\n" // QVR: blood on the screen (QvrBloodAlpha)
"	out_fragcolor.rgb = mix(out_fragcolor.rgb, BlendColor.rgb, BlendColor.a);\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Postprocess (dithering, palettization, gamma/contrast)
//
////////////////////////////////////////////////////////////////

#define PALETTE_BUFFER \
"layout(std430, binding=0) restrict readonly buffer PaletteBuffer\n"\
"{\n"\
"	uint Palette[256];\n"\
"};\n"\
"\n"\
"uvec3 UnpackRGB8(uint c)\n"\
"{\n"\
"	return uvec3(c, c >> 8, c >> 16) & 255u;\n"\
"}\n"\
"\n"\

////////////////////////////////////////////////////////////////

#define NOISE_FUNCTIONS \
"// ALU-only 16x16 Bayer matrix\n"\
"float bayer01(ivec2 coord)\n"\
"{\n"\
"	coord &= 15;\n"\
"	coord.y ^= coord.x;\n"\
"	uint v = uint(coord.y | (coord.x << 8));	// 0  0  0  0 | x3 x2 x1 x0 |  0  0  0  0 | y3 y2 y1 y0\n"\
"	v = (v ^ (v << 2)) & 0x3333u;				// 0  0 x3 x2 |  0  0 x1 x0 |  0  0 y3 y2 |  0  0 y1 y0\n" /* QVR: GLSL ES: no implicit int to uint conversion */ \
"	v = (v ^ (v << 1)) & 0x5555u;				// 0 x3  0 x2 |  0 x1  0 x0 |  0 y3  0 y2 |  0 y1  0 y0\n"\
"	v |= v >> 7;								// 0 x3  0 x2 |  0 x1  0 x0 | x3 y3 x2 y2 | x1 y1 x0 y0\n"\
"	v = bitfieldReverse(v) >> 24;				// 0  0  0  0 |  0  0  0  0 | y0 x0 y1 x1 | y2 x2 y3 x3\n"\
"	return float(v) * (1.0/256.0);\n"\
"}\n"\
"\n"\
"float bayer(ivec2 coord)\n"\
"{\n"\
"	return bayer01(coord) - 0.5;\n"\
"}\n"\
"\n"\
"// Hash without Sine\n"\
"// https://www.shadertoy.com/view/4djSRW \n"\
/* Copyright (c)2014 David Hoskins.\
\
Permission is hereby granted, free of charge, to any person obtaining a copy\
of this software and associated documentation files (the "Software"), to deal\
in the Software without restriction, including without limitation the rights\
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell\
copies of the Software, and to permit persons to whom the Software is\
furnished to do so, subject to the following conditions:\
\
The above copyright notice and this permission notice shall be included in all\
copies or substantial portions of the Software.\
\
THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR\
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,\
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE\
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER\
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,\
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE\
SOFTWARE.*/\
"float whitenoise01(vec2 p)\n"\
"{\n"\
"	vec3 p3 = fract(vec3(p.xyx) * .1031);\n"\
"	p3 += dot(p3, p3.yzx + 33.33);\n"\
"	return fract((p3.x + p3.y) * p3.z);\n"\
"}\n"\
"\n"\
"float whitenoise(vec2 p)\n"\
"{\n"\
"	return whitenoise01(p) - 0.5;\n"\
"}\n"\
"\n"\
"// Convert uniform distribution to triangle-shaped distribution\n"\
"// Input in [0..1], output in [-1..1]\n"\
"// Based on https://www.shadertoy.com/view/4t2SDh \n"\
"float tri(float x)\n"\
"{\n"\
"	float orig = x * 2.0 - 1.0;\n"\
"	uint signbit = floatBitsToUint(orig) & 0x80000000u;\n"\
"	x = sqrt(abs(orig)) - 1.;\n"\
"	x = uintBitsToFloat(floatBitsToUint(x) ^ signbit);\n"\
"	return x;\n"\
"}\n"\
"\n"\
"#define DITHER_NOISE(uv) tri(bayer01(ivec2(uv)))\n"\
/* QVR BEGIN: functions, not macros without parameters: the Quest's Adreno compiler refuses those (QUEST_OPTIMISATIONS.md, C */ \
"// QVR: functions, not macros without parameters: the Quest's Adreno compiler refuses those (QUEST_OPTIMISATIONS.md, C4b)\n"\
"float SCREEN_SPACE_NOISE() { return DITHER_NOISE(floor(gl_FragCoord.xy)+0.5); }\n"\
"float SUPPRESS_BANDING() { return bayer(ivec2(gl_FragCoord.xy)); }\n"\
"// QVR: the screen dither added to c: Ironwail's ordered one (sd > 0, its amplitude), or (sd < 0) the eyes' last one drawn by\n"\
"// the scene's shaders straight into an eye's 8-bit image (vr/vr_tonemap.cpp VR_SceneDither; qeye): QVR_POSTPROCESS_GRADE_DITHER's\n"\
"// triangular white noise, 1/255 either way, less on black; sd = -1 - (the right eye's own noise + 2 x the frame's offset)\n"\
"vec3 QvrScreenDither(vec3 c, float sd)\n"\
"{\n"\
"	if (sd > 0.)\n"\
"		return vec3(SUPPRESS_BANDING() * sd);\n"\
"	float seed = -sd - 1.;\n"\
"	vec2 p = floor(gl_FragCoord.xy) + mod(seed, 2.) * vec2(1733.0, 911.0) + floor(seed * 0.5) * vec2(193.0, 97.0);\n"\
"	float n = whitenoise01(p) + whitenoise01(p + vec2(57.0, 113.0)) - 1.0;\n"\
"	return vec3(n * (1.0 / 255.0) * clamp(max(c.r, max(c.g, c.b)) * 255.0, 0.0, 1.0));\n"\
"}\n"\
/* QVR END */ \

////////////////////////////////////////////////////////////////

static const char postprocess_vertex_shader[] =
"void main()\n"
"{\n"
"	ivec2 v = ivec2(gl_VertexID & 1, gl_VertexID >> 1);\n"
"	gl_Position = vec4(vec2(v) * 4.0 - 1.0, 0.0, 1.0);\n"
"}\n";

////////////////////////////////////////////////////////////////

static const char postprocess_fragment_shader[] =
"layout(binding=0) uniform sampler2D GammaTexture;\n"
"layout(binding=1) uniform usampler3D PaletteLUT;\n"
"\n"
PALETTE_BUFFER
NOISE_FUNCTIONS
"\n"
"layout(location=0) uniform vec4 Params;\n"
QVR_POSTPROCESS_UNIFORMS // QVR: the eyes' bloom (vr_bloom.cpp), under-water view (vr/vr_water.cpp), tone curve, grade and dither (vr/vr_tonemap.cpp)
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
"void main()\n"
"{\n"
"	float gamma = Params.x;\n"
"	float contrast = Params.y;\n"
"	float scale = Params.z;\n"
"	float dither = Params.w;\n"
"#if PALETTIZE\n" // QVR: the Quake VR underwater taps below only without PALETTIZE
"	out_fragcolor = texelFetch(GammaTexture, ivec2(gl_FragCoord), 0);\n"
// QVR BEGIN: under water the four taps below are the colour (alpha: 1 below)
"#else\n"
"	if (!(WaterParams.y + WaterParams.z > 0.0)) // QVR: under water the four taps below are the colour (alpha: 1 below)\n"
"		out_fragcolor = texelFetch(GammaTexture, ivec2(gl_FragCoord), 0);\n"
"#endif\n"
QVR_POSTPROCESS_WATER_BLOOM // QVR: under water, the view wobbled and blurred; the bloom added
// QVR END
"#if PALETTIZE == 1\n"
"	vec2 noiseuv = floor(gl_FragCoord.xy * scale) + 0.5;\n"
"	out_fragcolor.rgb = sqrt(out_fragcolor.rgb);\n"
"	out_fragcolor.rgb += DITHER_NOISE(noiseuv) * dither;\n"
"	out_fragcolor.rgb *= out_fragcolor.rgb;\n"
"#endif // PALETTIZE == 1\n"
"#if PALETTIZE\n"
"	ivec3 clr = ivec3(clamp(out_fragcolor.rgb, 0., 1.) * 127. + 0.5);\n"
"	uint remap = Palette[texelFetch(PaletteLUT, clr, 0).x];\n"
"	out_fragcolor.rgb = vec3(UnpackRGB8(remap)) * (1./255.);\n"
"#else\n"
"	out_fragcolor.rgb *= contrast;\n"
// QVR BEGIN: the eye's float scene rolled off instead of clipped (vr_tonemap)
"	if (Tone.x > 0.0) // QVR: the eye's float scene rolled off instead of clipped (vr_tonemap)\n"
"		out_fragcolor.rgb = QvrTonemap(out_fragcolor.rgb * Tone.x, Tone.yz);\n"
"	if (gamma != 1.0) // QVR: the eyes' (vr_gamma) is 1: no pow for every pixel\n"
"		out_fragcolor.rgb = pow(out_fragcolor.rgb, vec3(gamma));\n"
"	out_fragcolor.a = 1.0;\n"
QVR_POSTPROCESS_GRADE_DITHER // QVR: graded (vr_grade) and dithered into the 8-bit image
// QVR END
"#endif // PALETTIZE\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Common shader snippets
//
////////////////////////////////////////////////////////////////

#define FRAMEDATA_BUFFER \
QVR_STEREO_VIEWS /* QVR: single-pass stereo: each view's ViewProj and EyePos (multiview twins only) */ \
"layout(std140, binding=0) uniform FrameDataUBO\n"\
"{\n"\
"#ifdef QVR_MULTIVIEW\n"\
"	mat4	ViewProjMono;\n"\
"#else\n"\
"	mat4	ViewProj;\n"\
"#endif\n" /* QVR: closes the Quake VR #if above */ \
"	vec4	Fog;\n"\
"	vec4	SkyFog;\n"\
"	vec3	WindDir;\n"\
"	float	WindPhase;\n"\
"	float	ScreenDither;\n"\
"	float	TextureDither;\n"\
/* QVR BEGIN: vr/vr_lighting.cpp */ \
"	float	ShadowBias; // QVR: vr/vr_lighting.cpp\n"\
"	float	DlightAngle; // QVR\n"\
"#ifdef QVR_MULTIVIEW\n"\
"	vec3	EyePosMono;\n"\
"#else\n"\
/* QVR END */ \
"	vec3	EyePos;\n"\
"#endif\n" /* QVR: closes the Quake VR #if above */ \
"	float	Time;\n"\
"	float	ZLogScale;\n"\
"	float	ZLogBias;\n"\
"	uint	NumLights;\n"\
QVR_FRAMEDATA_FIELDS /* QVR: the frame data's Quake VR fields (lights, liquids, detail, tone) */ \
"};\n"\
"\n"\
"vec3 ApplyFog(vec3 clr, vec3 p)\n"\
"{\n"\
"	float fog = exp2(-Fog.w * dot(p, p));\n"\
"	fog = clamp(fog, 0.0, 1.0);\n"\
"	return mix(Fog.rgb, clr, fog);\n"\
"}\n"\
"\n"\
QVR_SCENE_TONE_GLSL /* QVR: the scene's colours clamped, or rolled off straight into the eye's image (vr/vr_glsl.h) */ \

////////////////////////////////////////////////////////////////

#define LIGHT_BUFFER \
"#define LIGHT_TILES_X " QS_STRINGIFY (LIGHT_TILES_X) "\n"\
"#define LIGHT_TILES_Y " QS_STRINGIFY (LIGHT_TILES_Y) "\n"\
"#define LIGHT_TILES_Z " QS_STRINGIFY (LIGHT_TILES_Z) "\n"\
"#define MAX_LIGHTS    " QS_STRINGIFY (MAX_DLIGHTS)   "\n"\
"\n"\
"struct Light\n"\
"{\n"\
"	vec3	origin;\n"\
"	float	radius;\n"\
"	vec3	color;\n"\
"	float	minlight;\n"\
/* QVR BEGIN: vr/vr_lighting.cpp */ \
"	vec4	shadow; // QVR: vr/vr_lighting.cpp\n"\
"	vec4	shadow2; // QVR\n"\
"	vec4	spot; // QVR: a spot light's cone (zero: a point light)\n"\
"	vec4 gateplane, gatelo, gatehi, gateinverse[3], gateshadow; // QVR: portal light\n"\
/* QVR END */ \
"};\n"\
"\n"\
"layout(std430, binding=0) restrict readonly buffer LightBuffer\n"\
"{\n"\
"	float	LightStyles[" QS_STRINGIFY (MAX_LIGHTSTYLES) "];\n"\
"	Light	Lights[];\n"\
"};\n"\
"\n"\
"float GetLightStyle(int index)\n"\
"{\n"\
"	float result;\n"\
"	if (index < " QS_STRINGIFY (MAX_LIGHTSTYLES) ")\n"\
"		result = LightStyles[index];\n"\
"	else\n"\
"		result = 1.0;\n"\
"	return result;\n"\
"}\n"\
"\n"\

////////////////////////////////////////////////////////////////

#define LIGHT_CLUSTER_IMAGE(mode) \
/* QVR BEGIN: ES 3.1 has no rg32ui images: the clusters' texture is rgba32ui there (VR_GLESImageFormat) */ \
"#ifdef GL_ES\n" /* QVR: ES 3.1 has no rg32ui images: the clusters' texture is rgba32ui there (VR_GLESImageFormat) */ \
"#define QVR_CLUSTER_FORMAT rgba32ui\n"\
"#else\n"\
"#define QVR_CLUSTER_FORMAT rg32ui\n"\
"#endif\n"\
"layout(QVR_CLUSTER_FORMAT, binding=0) uniform " mode " uimage3D LightClusters;\n"\
"#ifdef QVR_MULTIVIEW\n" /* QVR: single-pass stereo: the right eye's clusters (vr/vr_stereo_single.cpp) */ \
"layout(QVR_CLUSTER_FORMAT, binding=1) uniform " mode " uimage3D LightClustersRight;\n"\
"#define QVR_LOAD_CLUSTER(c) (QVR_VIEW == 0 ? imageLoad(LightClusters, c) : imageLoad(LightClustersRight, c))\n"\
"#else\n"\
"#define QVR_LOAD_CLUSTER(c) imageLoad(LightClusters, c)\n"\
"#endif\n"\
/* QVR END */ \

////////////////////////////////////////////////////////////////

#define DRAW_ELEMENTS_INDIRECT_COMMAND \
"struct DrawElementsIndirectCommand\n"\
"{\n"\
"	uint	count;\n"\
"	uint	instanceCount;\n"\
"	uint	firstIndex;\n"\
"	uint	baseVertex;\n"\
"	uint	baseInstance;\n"\
"};\n"\

////////////////////////////////////////////////////////////////

#define WORLD_DRAW_BUFFER \
DRAW_ELEMENTS_INDIRECT_COMMAND \
"\n"\
"layout(std430, binding=1) buffer DrawIndirectBuffer\n"\
"{\n"\
"	DrawElementsIndirectCommand cmds[];\n"\
"};\n"\

////////////////////////////////////////////////////////////////

#define WORLD_CALLDATA_BUFFER \
"struct Call\n"\
"{\n"\
"	uint	flags;\n"\
"	float	wateralpha;\n"\
"#if BINDLESS\n"\
"	uvec2	txhandle;\n"\
"	uvec2	fbhandle;\n"\
"	uvec2	nmhandle; // QVR: the normal map (vr_normalmaps)\n"\
"	uvec2	sphandle; // QVR: an external pack's specular map (vr/vr_extmaps.cpp; CF_SPECMAP)\n"\
"	uvec2	sppadding;\n"\
"#else\n"\
"	int		baseinstance;\n"\
"	int		layer; // QVR: its textures' layer in their arrays (QVR_WORLD_ARRAYS: vr/vr_worldarrays.cpp)\n"\
"#endif // BINDLESS\n"\
/* QVR BEGIN: parallax mapping's rays stay in s .x to .z, t .y to .w, repeating (none where .z <= .x) */ \
"	vec4	uvclamp; // QVR: parallax mapping's rays stay in s .x to .z, t .y to .w, repeating (none where .z <= .x)\n"\
"	vec4	detail; // QVR: the texture's detail (vr/vr_detail.cpp): s and t scales (s < 0: axes swapped), strength (0 none), layer\n"\
"	vec4	extmat; // QVR: x/w generated normal/height multipliers; y/z external sheen/hardness\n"\
"	vec4	retro; // QVR: retro textures (vr_retro.h): xy the texture's Quake size, z its set (0: the instance's)\n"\
"	vec4	puddle; // QVR: x the water's level on it (0 none), y how much the place noise shifts it (-1: no heights): vr/vr_puddles.cpp\n"\
/* QVR END */ \
"};\n"\
"const uint\n"\
"	CF_USE_POLYGON_OFFSET = 1u,\n"\
"	CF_USE_FULLBRIGHT = 2u,\n"\
/* QVR BEGIN: the calls' Quake VR flags (the world's own faces, a specular map, a carved inside's look) */ \
"	CF_NOLIGHTMAP = 4u,\n"\
"	QVR_CF_WORLD_STATIC = 0x40000000u, // QVR: set by the world vertex shader on the world's own faces, not its brush models' (the carved world's discard: vr/vr_geomod.cpp)\n"\
"	CF_SPECMAP = 64u, // QVR: a specular map (vr/vr_extmaps.cpp; 8 to 32: the liquid's kind)\n"\
"	QVR_CF_LOOK = 0xF00u // QVR: carvetex, a carved inside's tuned look: 1 + its row in CarveLook, from bit 8 (0: any other texture)\n"\
/* QVR END */ \
";\n"\
"\n"\
"#ifndef QVR_NO_CALL_BLOCKS\n" /* QVR: the fragment shader of a GPU with few storage blocks (vr/vr_gllimits.cpp) */ \
"layout(std430, binding=1) restrict readonly buffer CallBuffer\n"\
"{\n"\
"	Call call_data[];\n"\
"};\n"\
"#endif\n" /* QVR */ \
"\n"\
"#if BINDLESS\n"\
"	#define GET_INSTANCE_ID(call) (gl_BaseInstanceARB + gl_InstanceID)\n"\
"#else\n"\
"	#define GET_INSTANCE_ID(call) (call.baseinstance + gl_InstanceID)\n"\
"#endif\n"\

////////////////////////////////////////////////////////////////

#define WORLD_INSTANCEDATA_BUFFER \
"struct Instance\n"\
"{\n"\
"	vec4	mat[3];\n"\
"	float	alpha;\n"\
/* QVR BEGIN: the force grab glow (vr/vr_fgfx.cpp) */ \
"	float	glow; // QVR: the force grab glow (vr/vr_fgfx.cpp)\n"\
"	float	parallax; // QVR: parallax mapping's depth in units (0 off)\n"\
"	float	aoself; // QVR: its own dynamic occlusion group (vr/vr_ao.cpp; 0 none)\n"\
"	vec4	wound; // QVR: a held prop's blood (vr/vr_wounds.cpp, BoxWounds): x its box mask's layer + 1 (0 none), yz its size in texels, w the blood's opacity\n"\
"	vec4	woundbox; // QVR: xyz its box's centre (the model's frame), w 1 / its largest side\n"\
"	vec4	retro; // QVR: retro textures (vr_retro.h): x its set (0 none)\n"\
"	vec4	portalclip; // QVR: split brush prop\n"\
"	vec4	prevmat[3]; // QVR: its matrix one frame ago (temporal AA's motion vectors: vr/vr_temporal.cpp)\n"\
/* QVR END */ \
"};\n"\
"\n"\
"#ifndef QVR_NO_CALL_BLOCKS\n" /* QVR */ \
"layout(std430, binding=2) restrict readonly buffer InstanceBuffer\n"\
"{\n"\
"	Instance instance_data[];\n"\
"};\n"\
"#endif\n" /* QVR */ \
"\n"\
"vec3 Transform(vec3 p, Instance instance)\n"\
"{\n"\
"	mat4x3 world = transpose(mat3x4(instance.mat[0], instance.mat[1], instance.mat[2]));\n"\
"	return mat3(world[0], world[1], world[2]) * p + world[3];\n"\
"}\n"\
"\n"\
/* QVR BEGIN: temporal AA: where an instance was a frame ago (TransformPrev) */ \
"vec3 TransformPrev(vec3 p, Instance instance) // QVR\n"\
"{\n"\
"	mat4x3 world = transpose(mat3x4(instance.prevmat[0], instance.prevmat[1], instance.prevmat[2]));\n"\
"	return mat3(world[0], world[1], world[2]) * p + world[3];\n"\
"}\n"\
"\n"\
/* QVR END */ \

////////////////////////////////////////////////////////////////

#define WORLD_VERTEX_BUFFER \
"layout(location=0) in vec3 in_pos;\n"\
"layout(location=1) in vec4 in_uv;\n"\
"layout(location=2) in float in_lmofs;\n"\
"layout(location=3) in ivec4 in_styles;\n"\
"\n"\

////////////////////////////////////////////////////////////////

#define BINDLESS_VERTEX_HEADER \
"#if BINDLESS\n"\
"	#extension GL_ARB_shader_draw_parameters : require\n"\
"	#define DRAW_ID			gl_DrawIDARB\n"\
"#else\n"\
"	layout(location=0) uniform int DrawID;\n"\
"	#define DRAW_ID			DrawID\n"\
"#endif\n"\
/* QVR BEGIN: vr_gles_define's probe (vr/vr_glsafe.cpp): every call as the first */ \
"#ifdef QVR_PROBE_DRAWID0\n" /* QVR: vr_gles_define's probe (vr/vr_glsafe.cpp): every call as the first */ \
"	#undef DRAW_ID\n"\
"	#define DRAW_ID			0\n"\
"#endif\n"\
/* QVR END */ \
"\n"\

////////////////////////////////////////////////////////////////

#define OIT_OUTPUT(output_name) \
"#define OUT_COLOR " QS_STRINGIFY (output_name) "\n"\
"#ifndef OIT_MAX // QVR: the brightest it keeps (the world's and the liquids' shaders: SceneTone.x, above 1 in the eyes' float scene)\n"\
"#define OIT_MAX 1.0\n"\
"#endif\n"\
"#if OIT\n"\
"	vec4 OUT_COLOR;\n"\
"	layout(location=0) out vec4 out_accum;\n"\
"	layout(location=1) out float out_reveal;\n"\
"\n"\
"	vec3 GammaToLinear(vec3 v)\n"\
"	{\n"\
"#if " QS_STRINGIFY (LINEAR_SPACE_OIT) "\n"\
"		return v*v;\n"\
"#else\n"\
"		return v;\n"\
"#endif\n"\
"	}\n"\
"\n"\
"	void main_body();\n"\
"\n"\
"	void main()\n"\
"	{\n"\
"		main_body();\n"\
"		OUT_COLOR = clamp(OUT_COLOR, vec4(0.0), vec4(vec3(OIT_MAX), 1.0));\n" /* QVR: OIT keeps colours above 1 (OIT_MAX: the eyes' float scene) */ \
"		vec4 color = vec4(GammaToLinear(OUT_COLOR.rgb), OUT_COLOR.a);\n"\
"		float z = 1./gl_FragCoord.w;\n"\
"#if " QS_STRINGIFY (LINEAR_SPACE_OIT) "\n"\
"		float weight = clamp(color.a * color.a * 0.03 / (1e-5 + pow(z/2e5, 2.0)), 1e-2, 3e3);\n"\
"#else\n"\
"		float weight = clamp(color.a * color.a * 0.03 / (1e-5 + pow(z/1e7, 1.0)), 1e-2, 3e3);\n"\
"#endif\n"\
"		out_accum = vec4(color.rgb, color.a * weight);\n"\
"		out_accum.rgb *= out_accum.a;\n"\
"		out_reveal = color.a;\n"\
"	}\n"\
"\n"\
"	#define main main_body\n"\
"#else\n"\
"	layout(location=0) out vec4 OUT_COLOR;\n"\
"#endif // OIT\n"\

////////////////////////////////////////////////////////////////
//
// World
//
////////////////////////////////////////////////////////////////

static const char world_vertex_shader[] =
BINDLESS_VERTEX_HEADER
QVR_WORLD_ARRAYS_VS // QVR: the bound path's array twins: many calls a draw (vr/vr_worldarrays.cpp)
FRAMEDATA_BUFFER
LIGHT_BUFFER
WORLD_CALLDATA_BUFFER
WORLD_INSTANCEDATA_BUFFER
WORLD_VERTEX_BUFFER
// QVR BEGIN: gl_zfix's push back (vr_glsl.h)
LIQUID_SWELL // QVR
QVR_ZFIX_FUNCTION // QVR: gl_zfix's push back (vr_glsl.h)
"layout(location=5) in vec3 in_surfacecentre; // QVR: BSP teleporter visual scaling pivot\n"
"layout(location=4) in float in_swellpin; // QVR: the geometric waves' mesh (vr/vr_water.cpp); 0 elsewhere (unset)\n"
QVR_WORLD_VS_PERMDECALS // QVR: the permanent decals' layer (vr/vr_permdecals.cpp)
QVR_WORLD_VS_DECALREACH_BUFFER // QVR: questopt5-15, the faces a live mark reaches (vr/vr_decals.cpp worldReach)
QVR_TEMPORAL_BLOCK // QVR: temporal AA's motion vectors (vr/vr_temporal.cpp)
QVR_TEMPORAL_VS_OUTPUT
#ifndef __ANDROID__ // QVR: not on the Quest (vr/vr_treesway.hpp)
"#if MODE == " QS_STRINGIFY (WORLDSHADER_ALPHATEST) "\n"
QVR_WIND_GLSL // QVR: the trees' boughs in the wind (vr/vr_treesway.cpp)
QVR_BOUGH_GLSL
"#endif\n" // QVR END
#endif // QVR
QVR_BOUGHS_VS // QVR: the trees' boughs pushed, cut and burnt (vr/vr_treeboughs.cpp)
"\n"
"#ifndef QVR_PROBE_NOINVARIANT // QVR: vr_gles_define's probe (vr/vr_glsafe.cpp)\n"
"invariant gl_Position; // QVR: the opaque world's depth pre-pass (glprogs.world_depth) gives the very same depths\n"
"#endif\n"
// QVR END
"layout(location=0) flat out uint out_flags;\n"
"layout(location=1) flat out float out_alpha;\n"
"layout(location=2) out vec3 out_pos;\n"
"#if MODE == " QS_STRINGIFY (WORLDSHADER_ALPHATEST) "\n"
"	layout(location=3) centroid out vec2 out_uv;\n"
"#else\n"
"	layout(location=3) out vec2 out_uv;\n"
"#endif\n"
"#ifdef QVR_PROBE_NOCENTROID\n" // QVR: vr_gles_define's probe (C4g): the lightmap coordinates not centroid
"layout(location=4) out vec2 out_lmuv;\n"
"#else\n"
"layout(location=4) centroid out vec2 out_lmuv;\n"
"#endif\n" // QVR: closes the Quake VR #if above
"layout(location=5) out float out_depth;\n"
"#ifdef QVR_NOPERSP_W // QVR: ES without NV_shader_noperspective_interpolation: w-multiplied (vr/vr_glsafe.cpp esHeader)\n"
"layout(location=6) out vec2 out_coord;\n"
"#else\n"
"layout(location=6) noperspective out vec2 out_coord;\n"
"#endif\n" // QVR: closes the Quake VR #if above
"layout(location=7) flat out vec4 out_styles;\n"
"layout(location=8) flat out float out_lmofs;\n"
"#ifdef QVR_WORLD_ARRAYS\n" // QVR
"	layout(location=9) flat out float out_layer;\n"
"#endif\n"
"#if BINDLESS\n"
"	layout(location=9) flat out uvec4 out_samplers;\n"
QVR_WORLD_VS_OUTPUTS // QVR: the world vertex shader's Quake VR outputs
"#endif\n"
"\n"
"void main()\n"
"{\n"
"	Call call = call_data[DRAW_ID];\n"
"	int instance_id = GET_INSTANCE_ID(call);\n"
"	Instance instance = instance_data[instance_id];\n"
// QVR BEGIN: teleporters' look: the surface drawn towards its centre (TeleportLook)
"	vec3 position = in_pos;\n"
"#if MODE == " QS_STRINGIFY (WORLDSHADER_WATER) "\n"
"	if (LiquidKind(call.flags) == 3u) position = in_surfacecentre + (in_pos - in_surfacecentre) * TeleportLook.x;\n"
"#endif\n"
"	out_pos = Transform(position, instance);\n"
"	gl_ClipDistance[1] = dot(vec4(out_pos, 1.0), instance.portalclip);\n"
// QVR END
"	gl_Position = ViewProj * vec4(out_pos, 1.0);\n"
// QVR BEGIN: the swells move the surface on screen and in depth; out_pos stays the flat one's, for the shading
"#if MODE == " QS_STRINGIFY (WORLDSHADER_WATER) "\n"
"	if (in_swellpin > 0.) // QVR: the swells move the surface on screen and in depth; out_pos stays the flat one's, for the shading\n"
"		gl_Position = ViewProj * vec4(LiquidDisplace(out_pos, in_swellpin, LiquidKind(call.flags)), 1.0);\n"
"	out_rim = in_swellpin; // QVR\n"
"#endif\n"
#ifndef __ANDROID__ // QVR: not on the Quest (vr/vr_treesway.hpp)
"#if MODE == " QS_STRINGIFY (WORLDSHADER_ALPHATEST) "\n"
"	if (in_swellpin < 0.0) // QVR: a tree's bough (vr/vr_treesway.hpp): only where it is drawn moves, out_pos stays where it hangs at rest\n"
"		gl_Position = ViewProj * vec4(QvrBough(out_pos, Transform(in_surfacecentre, instance), fract(-in_swellpin), 0.0), 1.0);\n"
"#endif\n"
#endif // QVR
// QVR BEGIN: the trees' boughs pushed, cut and burnt (vr/vr_treeboughs.cpp)
"#ifdef QVR_BOUGHS_LIVE\n"
"	out_bough = -1.0;\n"
"	out_boughuv = vec2(0.0);\n"
"	vec3 boughpush = vec3(0.0);\n"
"	if (in_swellpin < 0.0)\n"
"	{\n"
"		int bough = int(-in_swellpin);\n"
"		vec3 boughroot = Transform(in_surfacecentre, instance);\n"
"		boughpush = BoughBend[bough].xyz;\n"
#ifndef __ANDROID__ // QVR: no wind there (vr/vr_treesway.hpp)
"		gl_Position = ViewProj * vec4(QvrBoughBent(QvrBough(out_pos, boughroot, fract(-in_swellpin), 0.0), boughroot, boughpush), 1.0);\n"
#else
"		gl_Position = ViewProj * vec4(QvrBoughBent(out_pos, boughroot, boughpush), 1.0);\n"
#endif
"		out_boughuv = (in_uv.xy - BoughRect[bough].xy) * BoughRect[bough].zw;\n"
"		out_bough = BoughBend[bough].w > 0.0 ? float(bough) : -1.0;\n"
"	}\n"
"#endif\n"
// QVR END
"	if ((call.flags & CF_USE_POLYGON_OFFSET) != 0u)\n" // QVR: pushed back a fixed fraction of its distance (QVR_ZFIX)
"		gl_Position.z = QVR_ZFixDepth(gl_Position.z, gl_Position.w);\n"
	// QVR: the depth write's split (r_world.c R_DrawSolidSplit; GL_CLIP_DISTANCE2 on only there): the programs writing
	// the relief's depth keep what is nearer than Parallax3.y in view depth (gl_Position.w, invariant, linear: exact
	// on any polygon), the plain ones what is further, overlapping by 2 units (no seam; the same depth there)
"#if defined(PDO) && PDO\n"
"	gl_ClipDistance[2] = Parallax3.y + 1.0 - gl_Position.w;\n"
// QVR END
"#else\n"
// QVR BEGIN: temporal AA (vr/vr_temporal.cpp): where it was a frame ago, if it moves by itself or is a liquid
"	gl_ClipDistance[2] = gl_Position.w - (Parallax3.y - 1.0);\n"
"#endif\n"
"	out_prevclip = vec4(0.0); // QVR: temporal AA (vr/vr_temporal.cpp): where it was a frame ago, if it moves by itself or is a liquid\n"
"#ifndef QVR_MULTIVIEW\n"
"	if (TemporalJitter.w > 0.0 && (instance.prevmat[0] != instance.mat[0] || instance.prevmat[1] != instance.mat[1] || instance.prevmat[2] != instance.mat[2]))\n"
"		out_prevclip = PrevViewProj * vec4(TransformPrev(position, instance), 1.0);\n"
"#if MODE == " QS_STRINGIFY (WORLDSHADER_WATER) "\n"
"	if (TemporalJitter.w > 0.0)\n"
"		out_prevclip = PrevViewProj * vec4(in_swellpin > 0. ? LiquidDisplace(TransformPrev(position, instance), in_swellpin, LiquidKind(call.flags)) : TransformPrev(position, instance), 1.0);\n"
"#endif\n"
#ifndef __ANDROID__ // QVR: not on the Quest (vr/vr_treesway.hpp)
"#if MODE == " QS_STRINGIFY (WORLDSHADER_ALPHATEST) "\n"
"	if (TemporalJitter.w > 0.0 && in_swellpin < 0.0) // QVR\n"
"	{\n"
"		vec3 boughwas = QvrBough(out_pos, Transform(in_surfacecentre, instance), fract(-in_swellpin), Wind[0].w);\n"
"#ifdef QVR_BOUGHS_LIVE\n"
"		boughwas = QvrBoughBent(boughwas, Transform(in_surfacecentre, instance), boughpush);\n" // (its push a frame ago: as now, all but)
"#endif\n"
"		out_prevclip = PrevViewProj * vec4(boughwas, 1.0);\n"
"	}\n"
"#endif\n"
#endif // QVR
// QVR END
"#endif\n"
// QVR BEGIN: was the polygon offset here (CF_USE_POLYGON_OFFSET; gl_zfix's push back instead, above); a carved
// inside's size on the faces (carvetex); the lightmap's scale (brushgrow); the permanent decals' layer
"	out_uv = in_uv.xy;\n"
"	if ((call.flags & QVR_CF_LOOK) != 0u) // QVR: carvetex, a carved inside's size on the faces\n"
"		out_uv *= CarveLook[((call.flags & QVR_CF_LOOK) >> 8) - 1u].w;\n"
"	out_lmuv = in_uv.zw * LightmapScale.xy;\n" // QVR (brushgrow): the texture made taller in place since the vertices
"#ifndef QVR_NOMARKS // QVR\n"
"	out_grime = in_grime.xy; // QVR\n"
"	out_grimepages = in_grime.zw; // QVR\n"
"#endif // QVR\n"
// QVR END
"	out_depth = gl_Position.w;\n"
"	out_coord = (gl_Position.xy / gl_Position.w * 0.5 + 0.5) * vec2(LIGHT_TILES_X, LIGHT_TILES_Y);\n"
// QVR BEGIN: w-multiplied coordinates (ES); the world's own faces flagged (the carved world's discard)
"#ifdef QVR_NOPERSP_W // QVR\n"
"	out_coord *= gl_Position.w;\n"
"#endif\n"
"	out_flags = call.flags | (instance.retro.w > 1.5 ? QVR_CF_WORLD_STATIC : 0u);\n" // QVR: the world's own faces (R_InitBModelInstance's retro.w 2): the carved world's discard (QVR_WORLD_HOLES_DISCARD)
// QVR END
"#if MODE == " QS_STRINGIFY (WORLDSHADER_WATER) "\n"
"	out_alpha = instance.alpha < 0.0 ? call.wateralpha : instance.alpha;\n"
"#else\n"
"	out_alpha = instance.alpha < 0.0 ? 1.0 : instance.alpha;\n"
"#endif\n"
// QVR BEGIN: a held prop's blood (BoxWounds)
"	out_glow = instance.glow; // QVR\n"
"	out_pdepth = instance.parallax * call.extmat.w; // QVR\n"
"	out_uvclamp = call.uvclamp; // QVR\n"
"#if !defined(GL_ES) && MODE != 2\n" // QVR: the wet ground's puddles (vr/vr_glsl_wet.h)
"	out_puddle = call.puddle.xy;\n"
"#endif\n"
"	out_detail = call.detail; // QVR\n"
"	out_extmat = call.extmat; // QVR\n"
"	out_aoself = instance.aoself; // QVR\n"
"	out_wound = instance.wound; // QVR: a held prop's blood (BoxWounds)\n"
"	out_boxpos = (in_pos - instance.woundbox.xyz) * instance.woundbox.w; // QVR\n"
"	out_retro = vec4(call.retro.xy, call.retro.z > 0.0 ? call.retro.z - 1.0 : instance.retro.x, instance.retro.w); // QVR: retro textures (vr_retro.h); w 1: the world (its decals)\n"
QVR_WORLD_VS_DECALREACH // QVR: questopt5-15, w 0 on the world's faces no live mark reaches (vr/vr_decals.cpp worldReach)
// QVR END
"	out_styles.x = GetLightStyle(in_styles.x);\n"
"	if (in_styles.y == 255)\n"
"		out_styles.yzw = vec3(-1.);\n"
"	else if (in_styles.z == 255)\n"
"		out_styles.yzw = vec3(GetLightStyle(in_styles.y), -1., -1.);\n"
"	else\n"
"		out_styles.yzw = vec3\n"
"		(\n"
"			GetLightStyle(in_styles.y),\n"
"			GetLightStyle(in_styles.z),\n"
"			GetLightStyle(in_styles.w)\n"
"		);\n"
"	if ((call.flags & CF_NOLIGHTMAP) != 0u)\n"
"		out_styles.xy = vec2(1., -1.);\n"
"	out_lmofs = in_lmofs;\n"
"#ifdef QVR_WORLD_ARRAYS\n" // QVR
"	out_layer = float(call.layer);\n"
"#endif\n"
"#if BINDLESS\n"
"	out_samplers.xy = call.txhandle;\n"
"	if ((call.flags & CF_USE_FULLBRIGHT) != 0u)\n"
"		out_samplers.zw = call.fbhandle;\n"
"	else\n"
"		out_samplers.zw = out_samplers.xy;\n"
// QVR BEGIN: normal maps and the specular map
"	out_nmsampler = uvec4(call.nmhandle, call.sphandle); // QVR: and the specular map\n"
"#endif\n"
"#ifdef QVR_PROBE_VSPOS\n" // QVR: vr_gles_define's probe (vr/vr_glsafe.cpp): the plain transform, nothing clipped
"	gl_Position = ViewProj * vec4(in_pos, 1.0);\n"
"	gl_ClipDistance[1] = 1.0;\n"
"	gl_ClipDistance[2] = 1.0;\n"
"#endif\n"
"#ifdef QVR_PROBE_NOCLIP\n" // QVR: nothing clipped
"	gl_ClipDistance[1] = 1.0;\n"
"	gl_ClipDistance[2] = 1.0;\n"
// QVR END
"#endif\n"
"}\n";

////////////////////////////////////////////////////////////////

// QVR BEGIN: the opaque world's depth pre-pass with pixel depth offset (vr_parallax_depth_write; r_world.c): each pixel's
// depth as far as its parallax hit can be (QVR_WORLD_DEPTH_FS_MAIN)
static const char world_depth_fragment_shader[] =
FRAMEDATA_BUFFER
WORLD_CALLDATA_BUFFER
QVR_WORLD_HOLES_BUFFER // QVR: the carved world's boxes (vr/vr_geomod_draw.cpp): the discard in QVR_WORLD_DEPTH_FS_MAIN
PARALLAX_FUNCTIONS
QVR_PARALLAX_DEPTH_OUT // PDO 1
"\n"
"layout(location=0) flat in uint in_flags;\n"
"layout(location=2) in vec3 in_pos;\n"
"layout(location=12) flat in float in_pdepth;\n"
"\n"
QVR_WORLD_DEPTH_FS_MAIN;
// QVR END

// QVR BEGIN: the opaque world's depth pre-pass while the carved world has boxes (glprogs.world_depth_holes,
// r_world.c; vr/vr_geomod_draw.cpp): the vertex-only glprogs.world_depth kept for when none are (its depthonly form is
// the bound path's fast one, r_world_arrays.c) -- the pre-pass must discard the world's own fragments in a box too,
// else their depth keeps the crater occluded. No gl_FragDepth of its own (the vertex shader's depths, as the vertex-only pass
// gave: the invariant depth matching holds); the one output is written and masked off (the pre-pass draws with the
// colour mask off, r_world.c).
static const char world_depth_holes_fragment_shader[] =
QVR_WORLD_HOLES_BUFFER
"\n"
"const uint QVR_CF_WORLD_STATIC = 0x40000000u; // (WORLD_CALLDATA_BUFFER's: the carved world's boxes, vr/vr_geomod.cpp)\n"
"layout(location=0) flat in uint in_flags;\n"
"layout(location=2) in vec3 in_pos;\n"
"layout(location=0) out vec4 qvr_holes_depth;\n"
"\n"
"void main()\n"
"{\n"
QVR_WORLD_HOLES_DISCARD
"	qvr_holes_depth = vec4(0.0);\n"
"}\n";
// QVR END

static const char world_fragment_shader[] =
// QVR BEGIN: qworld, vr_gles_define's probe: vr_gl_mediump left out of the world's shader
"#ifdef QVR_PROBE_MPNOWORLD\n" // QVR: qworld, vr_gles_define's probe: vr_gl_mediump left out of the world's shader
"#undef QVR_MP\n"
"#define QVR_MP\n"
"#endif\n"
// QVR END
"#if BINDLESS\n"
"	#extension GL_ARB_bindless_texture : require\n"
// QVR BEGIN: the bound path's array twins (vr/vr_worldarrays.cpp): the call's layer in all four
"	#define QVR_WUV(x) (x)\n"
"#elif defined(QVR_WORLD_ARRAYS)\n" // QVR: the bound path's array twins (vr/vr_worldarrays.cpp): the call's layer in all four
"	layout(binding=0) uniform QVR_MP sampler2DArray Tex;\n"
"	layout(binding=1) uniform QVR_MP sampler2DArray FullbrightTex;\n"
"	layout(binding=3) uniform sampler2DArray NormalTex;\n"
"	layout(binding=11) uniform sampler2DArray SpecTex;\n"
"	#define QVR_WLAYER_DECL\n"
"	float WLayer = 0.0;\n"
"	#define QVR_WUV(x) vec3(x, WLayer)\n"
"	layout(location=9) flat in float in_layer;\n"
// QVR END
"#else\n"
// QVR BEGIN: an external pack's specular map (CF_SPECMAP)
"	#define QVR_WUV(x) (x)\n"
"	layout(binding=0) uniform QVR_MP sampler2D Tex;\n"
"	layout(binding=1) uniform QVR_MP sampler2D FullbrightTex;\n"
"	layout(binding=3) uniform sampler2D NormalTex; // QVR\n"
"	layout(binding=11) uniform sampler2D SpecTex; // QVR: an external pack's specular map (CF_SPECMAP)\n"
"#endif\n"
"layout(binding=2) uniform QVR_MP sampler2D LMTex;\n"
"layout(binding=9) uniform sampler2D LuxTex; // QVR: the baked light's directions (deluxemaps: r_brush.c), as LMTex\n"
"#ifdef QVR_NOLIGHTS\n"
"layout(binding=15) uniform QVR_MP sampler2D DlightTex; // QVR: C5g, the dynamic lights summed on the CPU (vr_gl_world_dlmap), as LMTex\n"
// QVR END
"#endif\n"
"\n"
FRAMEDATA_BUFFER
"#define OIT_MAX SceneTone.x // QVR: translucent faces as bright as opaque ones in the eyes' float scene (a teleporter's view through)\n"
LIGHT_BUFFER
LIGHT_CLUSTER_IMAGE("readonly")
QVR_RETRO_GLSL(QS_STRINGIFY (QVR_RETRO_LUT_UNIT_WORLD)) // QVR: retro textures (vr_retro.h)
SHADOW_FUNCTIONS // QVR
AO_FUNCTIONS // QVR
// QVR BEGIN: the calls' and instances' blocks are never read here: not even declared where the driver has few storage
// blocks (std430 blocks count as active by the specification, read or not: with them the lit world has 6)
"#ifdef QVR_FEW_STORAGE_BLOCKS\n"
"#define QVR_NO_CALL_BLOCKS\n"
"#endif\n"
// QVR END
WORLD_CALLDATA_BUFFER
WORLD_INSTANCEDATA_BUFFER
// QVR BEGIN: the carved world's boxes (vr/vr_geomod_draw.cpp): the world's own fragment inside one is discarded
// (QVR_WORLD_HOLES_DISCARD, below in main); the solid forms only (the water's and the fences': later)
"#if MODE == " QS_STRINGIFY (WORLDSHADER_SOLID) "\n"
QVR_WORLD_HOLES_BUFFER
"#endif\n"
// QVR END
NOISE_FUNCTIONS
LIQUID_FUNCTIONS // QVR
"\n"
"layout(location=0) flat in uint in_flags;\n"
"layout(location=1) flat in float in_alpha;\n"
"layout(location=2) in vec3 in_pos;\n"
"#if MODE == " QS_STRINGIFY (WORLDSHADER_ALPHATEST) "\n"
"	layout(location=3) centroid in vec2 in_uv;\n"
"#else\n"
"	layout(location=3) in vec2 in_uv;\n"
"#endif\n"
"#ifdef QVR_PROBE_NOCENTROID\n" // QVR: vr_gles_define's probe (C4g)
"layout(location=4) in vec2 in_lmuv;\n"
"#else\n"
"layout(location=4) centroid in vec2 in_lmuv;\n"
"#endif\n" // QVR: closes the Quake VR #if above
"layout(location=5) in float in_depth;\n"
// QVR BEGIN: ES without NV_shader_noperspective_interpolation: w-multiplied (vr/vr_glsafe.cpp esHeader)
"#ifdef QVR_NOPERSP_W // QVR: ES without NV_shader_noperspective_interpolation: w-multiplied (vr/vr_glsafe.cpp esHeader)\n"
"layout(location=6) in vec2 in_coord_w;\n"
"#define in_coord (in_coord_w * gl_FragCoord.w)\n"
"#else\n"
// QVR END
"layout(location=6) noperspective in vec2 in_coord;\n"
"#endif\n"
"layout(location=7) flat in QVR_MP vec4 in_styles;\n"
"layout(location=8) flat in float in_lmofs;\n"
"#if BINDLESS\n"
"	layout(location=9) flat in uvec4 in_samplers;\n"
QVR_WORLD_FS_INPUTS // QVR: the world fragment shader's Quake VR inputs
"#endif\n"
QVR_WORLD_FS_PERMDECAL_INPUTS // QVR: the permanent decals' layer (vr/vr_permdecals.cpp)
QVR_BOUGHS_FS // QVR: the trees' boughs cut and burnt (vr/vr_treeboughs.cpp)
"\n"
OIT_OUTPUT (out_fragcolor)
QVR_TEMPORAL_BLOCK // QVR: temporal AA's motion vectors (vr/vr_temporal.cpp)
QVR_TEMPORAL_FS_OUTPUT
"\n"
QVR_WORLD_FS_FUNCTIONS // QVR: detail, parallax, specular anti-aliasing, the baked light's bumps
QVR_PARALLAX_DEPTH_OUT // QVR: pixel depth offset (vr_parallax_depth_write): PDO 1 in glprogs.world_pdo only (solid, not OIT)
QVR_WORLD_FS_LITE // QVR: the ES lite world's features compiled out of main (VR_GLESWorldLite; QUEST_OPTIMISATIONS.md 6p)
"void main()\n"
"{\n"
// QVR BEGIN: the Quake VR outputs written first (before any early return)
"#if MODE == " QS_STRINGIFY (WORLDSHADER_WATER) "\n" // QVR: first (before any early return)
"	QVR_TEMPORAL_WRITE(0.5);\n"
"#else\n"
"	QVR_TEMPORAL_WRITE(0.0);\n"
"#endif\n"
"#if QVR_PDO\n"
"	gl_FragDepth = gl_FragCoord.z; // QVR: the surface's own, unless the parallax mapping's hit is further\n"
"#endif\n"
"#ifdef QVR_PROBE_FSCONST\n" // QVR: vr_gles_define's probe (vr/vr_glsafe.cpp): a constant magenta
"	out_fragcolor = vec4(1.0, 0.0, 1.0, 1.0);\n"
"	return;\n"
"#endif\n"
// QVR END
"#if " QS_STRINGIFY (SHOW_WORLD_NORMALS) "\n"
"	out_fragcolor = vec4(0.5 + 0.5 * normalize(cross(dFdx(in_pos), dFdy(in_pos))), 0.75);\n"
"	return;\n"
"#endif\n"
// QVR BEGIN: the bound path's array twins (QVR_WORLD_ARRAYS)
"#ifdef QVR_WORLD_ARRAYS\n"
"	WLayer = in_layer; // QVR\n"
"#endif\n"
"	QVR_MP vec3 fullbright = vec3(0.);\n"
// QVR END
"	vec2 uv = in_uv;\n"
"#if MODE == " QS_STRINGIFY (WORLDSHADER_WATER) "\n"
// QVR BEGIN: the waves (vr_water_waves) bend the texture a little
"	uint liquid = LiquidKind(in_flags); // QVR: the waves (vr_water_waves) bend the texture a little\n"
"	vec3 waves = LiquidWaves(in_pos, cross(dFdx(in_pos), dFdy(in_pos)), liquid);\n"
"	uv = LiquidWarp(uv, liquid) + waves.xy * vec2(0.02, -0.02);\n"
"#endif\n"
"	vec3 dpdx = dFdx(in_pos), dpdy = dFdy(in_pos); // QVR: the surface's frame, for the normal map (before any discard)\n"
"	vec2 duvdx = dFdx(uv), duvdy = dFdy(uv);\n"
"#ifdef QVR_PROBE_WIAO\n" // QVR: vr_gles_define's probe (C4l): the coordinates' derivatives without dFdx (interpolateAtOffset), the colour read by textureGrad
"	duvdx = (interpolateAtOffset(in_uv, vec2(0.25, 0.0)) - interpolateAtOffset(in_uv, vec2(-0.25, 0.0))) * 2.0;\n"
"	duvdy = (interpolateAtOffset(in_uv, vec2(0.0, 0.25)) - interpolateAtOffset(in_uv, vec2(0.0, -0.25))) * 2.0;\n"
// QVR END
"#endif\n"
// QVR BEGIN: the surface's normal, towards the viewer
"	vec3 facing = normalize(cross(dpdx, dpdy)); // QVR: the surface's normal, towards the viewer\n"
"	facing = dot(facing, EyePos - in_pos) < 0. ? -facing : facing;\n"
"	QVR_MP vec3 specular_light = vec3(0.); // QVR: dynamic lights' sheen, added over the texture\n"
"	QVR_MP vec3 specular_map = vec3(1.); // QVR: an external pack's specular map's colour here (QVR_WORLD_FS_LIGHT)\n"
// QVR END
// QVR BEGIN: the carved world's boxes (vr/vr_geomod_draw.cpp): the world's own solid fragment inside one is discarded.
// After the derivatives above (their convention), before any texture read below
"#if MODE == " QS_STRINGIFY (WORLDSHADER_SOLID) "\n"
QVR_WORLD_HOLES_DISCARD
"#endif\n"
// QVR END
"#if BINDLESS\n"
"	sampler2D NormalTex = sampler2D(in_nmsampler.xy); // QVR\n"
"	sampler2D SpecTex = sampler2D(in_nmsampler.zw); // QVR\n"
"	sampler2D Tex = sampler2D(in_samplers.xy);\n"
// QVR BEGIN: parallax occlusion mapping (vr_parallax) moves where the textures are read; their mip level is still
"	sampler2D FullbrightTex = sampler2D(in_samplers.zw); // the texture itself without a fullbright one\n"
"#endif\n"
"	// QVR: parallax occlusion mapping (vr_parallax) moves where the textures are read; their mip level is still\n"
"	// the surface's (the moved coordinates jump where the height field hides itself)\n"
"	vec2 puv = uv;\n"
"#ifdef QVR_PROBE_WNOPF\n" // QVR: vr_gles_define's probe (C4k): the coordinates no longer the input's own (a uniform's branch that never moves them)
"	if (RetroInfo.w > 1e30)\n"
"		puv = uv = uv + 1.0;\n"
"#endif\n"
"#ifndef QVR_PROBE_NORETRO\n" // QVR: vr_gles_define's probe (C4e): no retro textures' start
"	RetroBegin(in_retro.z, in_retro.xy, duvdx, duvdy, dpdx, dpdy, facing);\n" // QVR: retro textures (vr_retro.h; Retro 0: none); before the carved decals (their retro style's blocks)
"#endif\n"
"#ifdef QVR_PROBE_RETRO\n" // QVR: vr_gles_define's probe (C4f): red the pixel's retro set, green the call's, blue retro on (RetroInfo.x)
"	out_fragcolor = vec4(Retro > 0 ? 1.0 : 0.0, in_retro.z > 0.0 ? 1.0 : 0.0, RetroInfo.x > 0.0 ? 1.0 : 0.0, 1.0);\n"
"	return;\n"
"#endif\n"
"#ifdef QVR_PROBE_LUTI\n" // QVR: vr_gles_define's probe (C4f): the palette table's index for the texture's colour (grey), red where it is over 255
// QVR END
"	{\n"
"		uint li = texelFetch(RetroLUT, ivec3(clamp(textureLod(Tex, QVR_WUV(uv), 0.0).rgb, 0.0, 1.0) * 127.0 + 0.5), 0).x;\n"
"		out_fragcolor = li > 255u ? vec4(1.0, 0.0, 0.0, 1.0) : vec4(vec3(float(li) / 255.0), 1.0);\n"
"		return;\n"
"	}\n"
// QVR BEGIN: vr_gles_define's probe (C4f): the texture coordinates (red, green: their fractions), blue retro lighting on
"#endif\n"
"#ifdef QVR_PROBE_UV\n" // QVR: vr_gles_define's probe (C4f): the texture coordinates (red, green: their fractions), blue retro lighting on
"	out_fragcolor = vec4(fract(in_uv), RetroLight[2].w > 0. ? 1.0 : 0.0, 1.0);\n"
"	return;\n"
"#endif\n"
"#ifdef QVR_PROBE_LOD0\n" // QVR: vr_gles_define's probe (C4f): the texture's top level, nothing else
"	out_fragcolor = vec4(textureLod(Tex, QVR_WUV(uv), 0.0).rgb, 1.0);\n"
"	return;\n"
"#endif\n"
"#if MODE == " QS_STRINGIFY (WORLDSHADER_SOLID) "\n"
"#if defined(QVR_PROBE_NOPARALLAX) || defined(QVR_LITE_NOPARALLAX)\n" // QVR: vr_gles_define's probe (C4e); the ES lite world (C4g: VR_GLESWorldLite): no parallax code
"	bool parallax = false;\n" // (a carved decal sets it: its moved coordinates read with textureGrad)
// QVR END
"#else\n"
"	bool parallax = in_pdepth > 0.; // the instance's depth: the world's, an item box's (vr_parallax_items)\n" // QVR: parallax: the instance's depth (was: the fullbright flag test here)
"#endif\n"
// QVR BEGIN: where the polygon sits in the relief (1: its bottom, vr_lighting.cpp)
"	ParallaxPlane = Parallax3.x; // QVR: where the polygon sits in the relief (1: its bottom, vr_lighting.cpp)\n"
"	if (parallax)\n"
"		puv = ParallaxUV(NormalTex, uv, duvdx, duvdy, dpdx, dpdy, facing, in_pos - EyePos, in_pdepth, Parallax.z, in_uvclamp);\n"
"#if QVR_PDO\n"
"	if (ParallaxDist != 0. && Parallax2.w > 0.) // QVR: the hit's depth (bounded by the pre-pass's: glprogs.world_depth_pdo; nearer: raised)\n"
"		gl_FragDepth = ParallaxFragDepth(ViewProj, in_pos, normalize(in_pos - EyePos), ParallaxDist, (in_flags & CF_USE_POLYGON_OFFSET) != 0u);\n"
"#endif\n"
"#if defined(QVR_PROBE_NOCARVE) || defined(QVR_LITE_NOCARVE) || defined(QVR_NOMARKS)\n" // QVR: vr_gles_define's probe (C4e); the ES lite world (C4g): no carved decals' code
"	const bool carve_on = false;\n"
"	const vec3 carve_bend = vec3(0.), carve_light = vec3(0.);\n"
"	const float carve_dark = 1.;\n"
"#else\n"
QVR_WORLD_FS_CARVE // QVR: the carved decals (vr/vr_decals.cpp): their craters move where the textures are read, as parallax does
"#endif\n"
"#else\n"
"	const bool parallax = false;\n" // QVR: no parallax mapping here
"	const bool carve_on = false;\n"
"	const vec3 carve_bend = vec3(0.), carve_light = vec3(0.);\n"
"	const float carve_dark = 1.;\n"
"#endif\n"
"	bool rl_lightmapped = (in_flags & CF_NOLIGHTMAP) == 0u;\n" // QVR: retro lighting (vr_retrolight.h): the face's texel grid (its lightmap's, less 8)
"	if (RetroLight[2].w > 0.)\n"
"	{\n"
"		vec2 rl_t = rl_lightmapped ? in_lmuv * (vec2(textureSize(LMTex, 0).xy) * 16.) - 8.0 : in_uv * in_retro.xy;\n"
"		RetroLightBegin(rl_t, dFdx(rl_t), dFdy(rl_t), dpdx, dpdy, RetroLight[0]);\n"
"	}\n"
"	if ((in_flags & CF_USE_FULLBRIGHT) != 0u)\n" // QVR: parallax: the moved coordinates
"		fullbright = Retro > 0 ? RetroSample(FullbrightTex, puv, duvdx, duvdy, false).rgb : parallax ? textureGrad(FullbrightTex, QVR_WUV(puv), duvdx, duvdy).rgb : texture(FullbrightTex, QVR_WUV(uv)).rgb;\n"
"	QVR_MP vec4 result;\n"
"	if (Retro > 0)\n" // QVR
"		result = RetroSample(Tex, puv, duvdx, duvdy, true);\n"
"	else\n"
"	{\n"
"#if defined(QVR_PROBE_WIAO)\n"
"	result = textureGrad(Tex, QVR_WUV(puv), duvdx, duvdy);\n"
"#elif DITHER >= 2\n"
"	if (parallax)\n"
"		result = textureGrad(Tex, QVR_WUV(puv), duvdx * 0.5, duvdy * 0.5); // QVR: a mip bias of -1\n"
"	else\n"
"		result = texture(Tex, QVR_WUV(uv), -1.0);\n"
// QVR END
"#elif DITHER\n"
// QVR BEGIN: parallax: the relief's texture coordinates
"	if (parallax)\n"
"		result = textureGrad(Tex, QVR_WUV(puv), duvdx * 0.70710678, duvdy * 0.70710678); // QVR: -0.5\n"
"	else\n"
"		result = texture(Tex, QVR_WUV(uv), -0.5);\n"
// QVR END
"#else\n"
// QVR BEGIN: vr_gles_define's probe (C4k): the level from main()'s derivatives, read by textureLod
"	if (parallax)\n"
"		result = textureGrad(Tex, QVR_WUV(puv), duvdx, duvdy); // QVR\n"
"	else\n"
"		result = texture(Tex, QVR_WUV(uv));\n"
"#endif\n"
"	}\n" // QVR
// QVR: carvetex -- a carved inside's tuned look (vr/vr_geomod_rock.cpp VR_GeomodCallLook): its saturation, then its
// contrast about its mean and its brightness as one scale and offset. Only a call that names a look pays for it
// (questr29b: a flat vec3 varying and its compare on every world fragment were 0.4-0.9 ms of the Quest's GPU): its
// flags, a varying the shader had, name the look's row in the frame data
"	if ((in_flags & QVR_CF_LOOK) != 0u)\n"
"	{\n"
"		vec3 look = CarveLook[((in_flags & QVR_CF_LOOK) >> 8) - 1u].xyz;\n"
"		result.rgb = max(mix(vec3(dot(result.rgb, vec3(0.299, 0.587, 0.114))), result.rgb, look.x) * look.y + look.z, 0.0);\n"
"	}\n"
"#ifdef QVR_PROBE_WLOD\n" // QVR: vr_gles_define's probe (C4k): the level from main()'s derivatives, read by textureLod
"	{\n"
"#ifdef QVR_PROBE_WLODFRESH\n" // (the derivatives taken again here)
"		vec2 wts = vec2(textureSize(Tex, 0).xy), wdx = dFdx(in_uv) * wts, wdy = dFdy(in_uv) * wts;\n"
"#else\n"
"		vec2 wts = vec2(textureSize(Tex, 0).xy), wdx = duvdx * wts, wdy = duvdy * wts;\n"
"#endif\n"
"		result = textureLod(Tex, QVR_WUV(uv), max(0.5 * log2(max(dot(wdx, wdx), dot(wdy, wdy))), 0.0));\n"
"	}\n"
"#endif\n"
"#ifdef QVR_PROBE_CUT1\n" // QVR: vr_gles_define's probe (C4e): the world's fragment shader cut here
"	out_fragcolor = result;\n"
"	return;\n"
// QVR END
"#endif\n"
"#if MODE == " QS_STRINGIFY (WORLDSHADER_ALPHATEST) "\n"
"#ifdef QVR_BOUGHS_LIVE\n" // QVR: a tree's bough cut or burnt (vr/vr_treeboughs.cpp)
"	vec3 boughfire = in_bough >= 0.0 ? QvrBoughLook(result, in_uv, vec2(textureSize(Tex, 0).xy)) : vec3(0.0);\n"
"#endif\n"
// QVR BEGIN: alpha to coverage (vr_alpha_coverage with MSAA: ShadowFlags 64; opaque draws): the alpha sharpened to
"	// QVR: alpha to coverage (vr_alpha_coverage with MSAA: ShadowFlags 64; opaque draws): the alpha sharpened to\n"
"	// about a pixel's width round the cutoff gives the samples covered (smooth edges); without it, Quake's test\n"
"	float coverage = (result.a - 0.666) / max(fwidth(result.a), 1e-4) + 0.5;\n"
"	bool a2c = (ShadowFlags & 64u) != 0u && in_alpha >= 1.0;\n"
"	if (coverage < (a2c ? 0.0 : 0.5))\n"
// QVR END
"		discard;\n"
"#endif\n"
// QVR BEGIN: detail textures close by; a liquid's unlit texture
QVR_WORLD_FS_DETAIL // QVR: detail textures close by; a liquid's unlit texture
QVR_WORLD_FS_WOUNDS // QVR: a held prop's blood (vr/vr_wounds.cpp)
QVR_WORLD_FS_DECALS // QVR: the decals on the world (vr/vr_decals.cpp)
"#ifdef QVR_PROBE_CUT2\n" // QVR: vr_gles_define's probe (C4e): the world's fragment shader cut here
"	out_fragcolor = result;\n"
"	return;\n"
"#endif\n"
// QVR END
"\n"
"	vec2 lmuv = in_lmuv;\n"
"#if DITHER\n"
"	vec2 lmsize = vec2(textureSize(LMTex, 0).xy) * 16.;\n"
"	lmuv = (floor(lmuv * lmsize) + 0.5) / lmsize;\n"
"#endif // DITHER\n"
// QVR BEGIN: retro lighting: the lightmap on its blocky grid (vr_retrolight.h)
"	if (rl_lightmapped && RetroLight[1].x > 0.)\n" // QVR: retro lighting: the lightmap on its blocky grid (vr_retrolight.h)
"		lmuv = RetroLightmapUV(lmuv, vec2(textureSize(LMTex, 0).xy) * 16.);\n"
"	QVR_MP vec4 lm0 = textureLod(LMTex, lmuv, 0.);\n"
"#ifdef QVR_PROBE_LM\n" // QVR: vr_gles_define's probe (C4f): the lightmap's first style as read
"	out_fragcolor = vec4(lm0.rgb, 1.0);\n"
"	return;\n"
"#endif\n"
"	QVR_MP vec3 total_light;\n"
// QVR END
"	if (in_styles.y < 0.) // single style fast path\n"
"		total_light = in_styles.x * lm0.xyz;\n"
"	else\n"
"	{\n"
"		QVR_MP vec4 lm1 = textureLod(LMTex, vec2(lmuv.x + in_lmofs, lmuv.y), 0.);\n"
"		if (in_styles.z < 0.) // 2 styles\n"
"		{\n"
"			total_light =\n"
"				in_styles.x * lm0.xyz +\n"
"				in_styles.y * lm1.xyz;\n"
"		}\n"
"		else // 3 or 4 lightstyles\n"
"		{\n"
"			QVR_MP vec4 lm2 = textureLod(LMTex, vec2(lmuv.x + in_lmofs * 2., lmuv.y), 0.);\n"
"			total_light = vec3\n"
"			(\n"
"				dot(in_styles, lm0),\n"
"				dot(in_styles, lm1),\n"
"				dot(in_styles, lm2)\n"
"			);\n"
"		}\n"
"	}\n"
// QVR BEGIN: vr_gles_define's probe (C4e): the world's fragment shader cut here
"#ifdef QVR_PROBE_CUT3\n" // QVR: vr_gles_define's probe (C4e): the world's fragment shader cut here
"	out_fragcolor = vec4(result.rgb * total_light * 2.0, 1.0);\n"
"	return;\n"
"#endif\n"
"#ifdef QVR_PROBE_CUT3T\n" // QVR: vr_gles_define's probe (C4g): the texture alone at CUT3, the light kept live
"	out_fragcolor = vec4(result.rgb, 1.0);\n"
"	if (total_light.r == 12345.678)\n"
"		out_fragcolor.rgb = total_light;\n"
"	return;\n"
"#endif\n"
// QVR END
"\n"
// QVR BEGIN: light contrast, normal maps in the baked light, specular
QVR_WORLD_FS_LIGHT // QVR: light contrast, normal maps in the baked light, specular
"	QVR_MP vec3 dynamic_light = vec3(0.);\n" // QVR: out here, for retro lighting's levels after the lights
"	vec3 rl_pos = RetroLightAt(in_pos, RetroLight[1].w); // QVR: retro lighting: where the dynamic lights are found (their blocks)\n"
"	vec3 rl_spos = RetroShadowAt(in_pos, rl_pos), rl_mpos = RetroShadowAt(in_pos, in_pos); // ... their shadows; the map lights'\n"
"#ifdef QVR_PROBE_CUT5\n" // QVR: vr_gles_define's probe (C4e): the world's fragment shader cut before the lights' loop
"	out_fragcolor = vec4(result.rgb * total_light * 2.0, 1.0);\n"
"	return;\n"
"#endif\n"
"#ifdef QVR_PROBE_LCOUNT\n" // QVR: vr_gles_define's probe (C4e): the lights in the pixel's cluster (red: 8 or more)
"	{\n"
"		ivec3 cc = ivec3(int(floor(in_coord.x)), int(floor(in_coord.y)), max(int(floor(log2(in_depth) * ZLogScale + ZLogBias)), 0));\n"
"		uvec2 cd = NumLights > 0u ? QVR_LOAD_CLUSTER(cc).xy : uvec2(0u);\n"
"		out_fragcolor = vec4(float(bitCount(cd.x) + bitCount(cd.y)) / 8.0, float(NumLights) / 64.0, 0.25, 1.0);\n"
"		return;\n"
"	}\n"
"#endif\n"
"#ifdef QVR_NOLIGHTS\n" // QVR: glprogs.world_unlit (C4t): the cluster's inputs still read, under a branch never taken (Adreno's
"	if (NumLights > 0x7fffffffu)\n" // compiler: its picture broke with them unread, QUEST_OPTIMISATIONS.md 6z)
"		result.rgb += vec3(in_coord, in_depth);\n"
"	dynamic_light = textureLod(DlightTex, lmuv, 0.).rgb * 4.0;\n" // QVR: C5g, vr_gl_world_dlmap's lights (vr_dlightmap.cpp: lightScale; black when off), as the loop's
"#endif\n"
"#if defined(QVR_PROBE_NOLOOP) || defined(QVR_NOLIGHTS)\n" // QVR: vr_gles_define's probe (C4l): the lights' loop compiled out, the rest of the shader kept; glprogs.world_unlit (C4t)
"	if (false)\n"
"#else\n"
// QVR END
"	if (NumLights > 0u)\n"
"#endif\n" // QVR: closes the Quake VR #if above
"	{\n"
"		uint i, ofs;\n"
"		ivec3 cluster_coord;\n"
"		cluster_coord.x = int(floor(in_coord.x));\n"
"		cluster_coord.y = int(floor(in_coord.y));\n"
"		cluster_coord.z = max(int(floor(log2(in_depth) * ZLogScale + ZLogBias)), 0);\n" // QVR: nearer than the first slice (the VR near plane is nearer): in it
"		uvec2 clusterdata = QVR_LOAD_CLUSTER(cluster_coord).xy;\n" // QVR: the view's (single-pass stereo)
"		if ((clusterdata.x | clusterdata.y) != 0u)\n"
"		{\n"
"#if " QS_STRINGIFY (SHOW_ACTIVE_LIGHT_CLUSTERS) "\n"
"			int cluster_idx = cluster_coord.x + cluster_coord.y * LIGHT_TILES_X + cluster_coord.z * LIGHT_TILES_X * LIGHT_TILES_Y;\n"
"			total_light = vec3(ivec3((cluster_idx + 1) * 0x45d9f3b) >> ivec3(0, 8, 16) & 255) / 255.0;\n"
"#endif // SHOW_ACTIVE_LIGHT_CLUSTERS\n"
// QVR BEGIN: no plane made here: facing is made first, in every mode, for the normal map
"#ifdef QVR_LITE_NODLFALLOFF\n" // QVR: the ES lite form (C4l): no DarkPlaces falloff (vr_dlight_falloff 0), its code out
"			const bool darkplaces = false;\n"
"#else\n"
"			bool darkplaces = (ShadowFlags & 16u) != 0u; // QVR\n"
// QVR END
"#endif\n"
"			bool rl_spos_same = rl_spos == rl_pos; // QVR: the shadows' place is the lights' (the cones share their direction)\n"
"			vec3 to_eye = normalize(EyePos - rl_pos); // QVR: once for all lights' sheen\n"
"			for (i = 0u, ofs = 0u; i < 2u; i++, ofs += 32u)\n"
"			{\n"
"				uint mask = clusterdata[i];\n"
"				while (mask != 0u)\n"
"				{\n"
"					int j = findLSB(mask);\n"
"					mask ^= 1u << j;\n"
// QVR BEGIN: vr_gles_define's probe (C4e): a plain point light, its members read in place
"#ifdef QVR_PROBE_SIMPLELOOP\n" // QVR: vr_gles_define's probe (C4e): a plain point light, its members read in place
"					{ uint k = ofs + uint(j); float dd = length(Lights[k].origin - in_pos); dynamic_light += max(0., Lights[k].radius - dd) / 256. * Lights[k].color; continue; }\n"
"#endif\n"
"#if defined(QVR_LITE_PLAINLIGHT) || defined(QVR_PROBE_PLAINLIGHT)\n" // QVR: the ES lite form (C4p, QUEST_OPTIMISATIONS.md 6w): plain lights alone
"					{\n" // (no dynamic lights' or map lights' shadows, portal lights: their code out of the loop; a spot's cone kept; C4q: DarkPlaces' falloff kept, the Quest preset has it)
"						uint pk = ofs + uint(j);\n"
"#ifdef QVR_LITE_RIGNOWORLD\n" // QVR: C4v, the rig's small lights (VR_DlightShadow's mark) on the player's models only
"						if (Lights[pk].shadow2.w < 0.0)\n"
"							continue;\n"
"#endif\n"
"						vec4 po = vec4(Lights[pk].origin, Lights[pk].radius);\n"
"						vec3 ptl = po.xyz - rl_pos;\n"
"						float pml = Lights[pk].minlight;\n"
"						float padd;\n"
"						vec3 pdir;\n"
"						if (darkplaces)\n" // (as QVR_WORLD_FS_LIGHT_SHADOW's)
"						{\n"
"							float pd2 = dot(ptl, ptl);\n"
"							if (pd2 >= po.w * po.w)\n"
"								continue;\n"
"							float pinv = inversesqrt(max(pd2, 1e-12));\n"
"							pdir = ptl * pinv;\n"
"							padd = DarkPlacesAtten(pd2 * pinv, po.w);\n"
"						}\n"
"						else\n"
"						{\n"
"							float pdist = dot(ptl, facing);\n"
"							float prad = po.w - abs(pdist);\n"
"							if (prad < pml)\n"
"								continue;\n"
"							float pmin = prad - pml;\n"
"							pdist = length(rl_pos - (po.xyz - facing * pdist));\n"
"							padd = clamp((pmin - pdist) / 16.0, 0.0, 1.0) * max(0., prad - pdist) / 256.;\n"
"							pdir = normalize(ptl);\n"
"						}\n"
"						if (padd <= 0.)\n"
"							continue;\n"
"						vec4 psp = Lights[pk].spot;\n"
"						padd *= 1.0 - smoothstep(0.0, 1.0, psp.w + dot(psp.xyz, rl_spos_same ? pdir : normalize(po.xyz - rl_spos)));\n" // SpotCone
"						float pndl = dot(bumped, pdir);\n"
"						vec3 pcol = Lights[pk].color;\n"
"						float pamb = darkplaces ? pml : 0.0;\n" // LightAngleDP (halved: the lightmap is doubled), or LightAngle and the sheen doubled
"						float pscale = darkplaces ? 1.0 : 2.0;\n"
"						specular_light += padd * pscale * LightSpecular(bumped, pndl, pdir, to_eye) * pcol;\n"
"						dynamic_light += padd * (darkplaces ? 0.5 : 1.0) * mix(1.0, pamb + (1.0 - pamb) * pscale * max(pndl, 0.0), DlightAngle) * pcol;\n"
"					}\n"
"#else\n"
"					uint lk = ofs + uint(j);\n"
"					vec3 l_origin = Lights[lk].origin;\n"
"					float l_radius = Lights[lk].radius;\n"
"					vec4 l_shadow = Lights[lk].shadow;\n"
QVR_WORLD_FS_LIGHT_SHADOW // QVR: a light's shadow and spot cone
// QVR END
"					// mimics R_AddDynamicLights, up to a point\n"
"					float rad = l_radius;\n" // QVR: lean SSBO light load
"					vec3 tl = l_origin - rl_pos; // QVR: rl_pos: in_pos, or its retro block's\n"
"					float dist = dot(tl, facing); // QVR: the plane's (its normal's sign doesn't matter)\n"
"					rad -= abs(dist);\n"
"					float minlight = Lights[lk].minlight;\n" // QVR: lean SSBO light load
"					if (rad < minlight)\n"
"						continue;\n"
"					vec3 local_pos = l_origin - facing * dist;\n" // QVR: facing (the plane is made first, for the normal map)
"					minlight = rad - minlight;\n"
// QVR BEGIN: the direction to the light once, for its cone, angle and sheen
"					dist = length(rl_pos - local_pos);\n"
"					float add = clamp((minlight - dist) / 16.0, 0.0, 1.0) * max(0., rad - dist) / 256.;\n"
"					if (add <= 0.) // QVR\n"
"						continue;\n"
"					vec3 dir = normalize(tl); // QVR: the direction to the light once, for its cone, angle and sheen\n"
"					add *= LightShadow(lk, l_origin, l_shadow, rl_spos, facing, SpotCone(Lights[lk].spot, rl_spos_same ? dir : normalize(l_origin - rl_spos))); // QVR\n"
"					if (add <= 0.)\n"
"						continue;\n"
"					vec3 l_color = Lights[lk].color;\n"
"					float ndl = dot(bumped, dir); // QVR\n"
"					specular_light += add * 2.0 * LightSpecular(bumped, ndl, dir, to_eye) * l_color; // QVR\n"
"					add *= LightAngle(ndl, 0.0); // QVR\n"
"					dynamic_light += add * l_color;\n"
"#endif\n" // QVR: (the plain form)
// QVR END
"				}\n"
"			}\n"
// QVR: was total_light += max(min(dynamic_light, 1. - total_light), 0.); (the VR lights' loop adds it its own way, above)
"		}\n"
"	}\n"
// QVR BEGIN: vr_gles_define's probe (C4e): the world's fragment shader cut here
"#ifdef QVR_PROBE_CUT4\n" // QVR: vr_gles_define's probe (C4e): the world's fragment shader cut here
"	out_fragcolor = vec4(result.rgb * total_light * 2.0, 1.0);\n"
"	return;\n"
"#endif\n"
"#if MODE == " QS_STRINGIFY (WORLDSHADER_ALPHATEST) "\n" // QVR: retro lighting's levels (vr_retrolight.h; no derivatives after the discard)
"	if (RetroLight[2].w > 0.)\n"
"		RetroLightWorld(total_light, dynamic_light, rl_lightmapped, false);\n"
"#else\n"
"	if (RetroLight[2].w > 0.)\n"
"		RetroLightWorld(total_light, dynamic_light, rl_lightmapped, true);\n"
"#endif\n"
"	if ((ShadowFlags & 20u) != 0u) // QVR: uncapped (DarkPlaces' never are)\n"
"		total_light += dynamic_light;\n"
"	else\n"
"		total_light += max(min(dynamic_light, 1. - total_light), 0.);\n" // QVR: after the lights (0 added where none)

// QVR END
QVR_WORLD_FS_FLASH // QVR: lightning on what the sky reaches (vr/vr_glsl_flash.h)
"#if DITHER >= 2\n"
"	total_light = floor(total_light * 63. + 0.5) * (2./63.);\n"
"#else\n"
"	total_light *= 2.0;\n"
"#endif\n"
"#if MODE != " QS_STRINGIFY (WORLDSHADER_ALPHATEST) "\n"
"	result.rgb = mix(result.rgb, result.rgb * total_light, result.a);\n"
"#else\n"
"	result.rgb *= total_light;\n"
"#endif\n"
// QVR BEGIN
QVR_WORLD_FS_WET_SHEEN // QVR: wet ground's sheen (vr/vr_glsl_wet.h)
QVR_BOUGHS_FS_LIGHT // QVR: a burning bough's light (vr/vr_treeboughs.cpp)
"	result.rgb += specular_light * specular_map * decal_mod; // QVR: (under the decals)\n"
QVR_WORLD_FS_BLOOD_SHEEN // QVR: wet/glossy blood sheen (vr/vr_glsl_world.h)
// QVR END
"	result.rgb += fullbright;\n"
QVR_WORLD_FS_GLOW_LIQUID // QVR: force grab's glow; the liquid's look
QVR_WORLD_FS_FLASH_LIQUID // QVR: lightning on a liquid
"	result = vec4(QvrSceneTone(result.rgb), clamp(result.a, 0.0, 1.0)); // QVR: above 1 in the eyes' float scene (vr_tonemap); rolled off straight into an eye's image\n"
"	result.rgb = ApplyFog(result.rgb, in_pos - EyePos);\n"
"\n"
"	result.a = in_alpha; // FIXME: This will make almost transparent things cut holes though heavy fog\n"
QVR_WORLD_FS_ALPHA // QVR: alpha to coverage; the liquid's alpha and refraction
"	out_fragcolor = result;\n"
"#if DITHER == 1\n"
"	vec3 dpos = fwidth(in_pos);\n"
"	float farblend = clamp(max(dpos.x, max(dpos.y, dpos.z)) * 0.5 - 0.125, 0., 1.);\n"
"	farblend *= farblend;\n"
"	out_fragcolor.rgb = sqrt(out_fragcolor.rgb);\n"
"	float luma = dot(out_fragcolor.rgb, vec3(.25, .625, .125));\n"
"	float nearnoise = tri(whitenoise01(lmuv * lmsize)) * luma * TextureDither;\n"
"	float farnoise = Fog.w > 0. && ScreenDither != 0. ? SCREEN_SPACE_NOISE() * ScreenDither : 0.;\n" // QVR: vr_dither: no screen-space noise where the scene's dither is off
"	out_fragcolor.rgb += mix(nearnoise, farnoise, farblend);\n"
"	out_fragcolor.rgb *= out_fragcolor.rgb;\n"
"#endif // DITHER == 1\n"
"#if DITHER >= 2\n"
"	// nuke extra precision in 10-bit framebuffer\n"
"	out_fragcolor.rgb = floor(out_fragcolor.rgb * 255. + 0.5) * (1./255.);\n"
"#elif DITHER == 0\n"
// QVR BEGIN: vr_dither: the scene's dither (0 in the eyes; negative: the eyes' own dither)
"	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0\n"
"#endif\n"
"#ifdef QVR_PROBE_UVLATE\n" // QVR: vr_gles_define's probe (C4g): the texture coordinates' fractions, the whole shader kept live
"	{\n"
"		vec4 keep = out_fragcolor;\n" // (kept live by a test no colour passes: a NaN fails it too)
"		out_fragcolor = vec4(fract(in_uv), fract(in_lmuv.x * 64.0), 1.0);\n"
"		if (keep.r == 12345.678)\n"
"			out_fragcolor = keep;\n"
"	}\n"
"#endif\n"
"#if QVR_PDO\n"
"	if (Parallax2.w > 1.5) // QVR: vr_parallax_debug 1: red how deep below the surface its depth was written, of the full depth; green how high over it (ParallaxPlane); blue the surface's own (no hit)\n"
"	{\n"
"		float dbg_k = ParallaxDist * dot(facing, normalize(EyePos - in_pos)) / max(in_pdepth, 1e-3);\n"
"		out_fragcolor.rgb = gl_FragDepth != gl_FragCoord.z ? vec3(dbg_k > 0. ? 0.15 + 0.85 * clamp(dbg_k, 0., 1.) : 0., dbg_k < 0. ? 0.15 + 0.85 * clamp(-dbg_k, 0., 1.) : 0., 0.) : vec3(0., 0., 0.25);\n"
"	}\n"
// QVR END
"#endif\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Water
//
////////////////////////////////////////////////////////////////

static const char water_vertex_shader[] =
BINDLESS_VERTEX_HEADER
FRAMEDATA_BUFFER
WORLD_CALLDATA_BUFFER
WORLD_INSTANCEDATA_BUFFER
WORLD_VERTEX_BUFFER
LIQUID_SWELL // QVR
"layout(location=5) in vec3 in_surfacecentre; // QVR: BSP teleporter visual scaling pivot\n"
"layout(location=4) in float in_swellpin; // QVR: the geometric waves' mesh (vr/vr_water.cpp); 0 elsewhere (unset)\n"
"\n"
"layout(location=0) flat out float out_alpha;"
"layout(location=1) out vec2 out_uv;\n"
"layout(location=2) out vec3 out_pos;\n"
"#if BINDLESS\n"
"	layout(location=3) flat out uvec2 out_sampler;\n"
"#endif\n"
// QVR BEGIN: the liquid's kind
"layout(location=4) flat out uint out_flags; // QVR: the liquid's kind\n"
"layout(location=20) out float out_rim; // QVR: 1 + the distance to the shore (the swells' mesh), 0 unknown: the foam\n"
QVR_TEMPORAL_BLOCK // QVR: temporal AA's motion vectors (vr/vr_temporal.cpp)
QVR_TEMPORAL_VS_OUTPUT
// QVR END
"\n"
"void main()\n"
"{\n"
"	Call call = call_data[DRAW_ID];\n"
"	int instance_id = GET_INSTANCE_ID(call);\n"
"	Instance instance = instance_data[instance_id];\n"
// QVR BEGIN: teleporters' look: the surface drawn towards its centre (TeleportLook)
"	vec3 position = LiquidKind(call.flags) == 3u ? in_surfacecentre + (in_pos - in_surfacecentre) * TeleportLook.x : in_pos;\n"
"	vec3 pos = Transform(position, instance);\n"
// QVR END
"	gl_Position = ViewProj * vec4(pos, 1.0);\n"
// QVR BEGIN: the geometric waves (vr/vr_water.cpp); out_pos stays the flat surface's
"	if (in_swellpin > 0.) // QVR: the geometric waves (vr/vr_water.cpp); out_pos stays the flat surface's\n"
"		gl_Position = ViewProj * vec4(LiquidDisplace(pos, in_swellpin, LiquidKind(call.flags)), 1.0);\n"
"	out_prevclip = vec4(0.0); // QVR: temporal AA: where it was a frame ago (the waves as now)\n"
"#ifndef QVR_MULTIVIEW\n"
"	if (TemporalJitter.w > 0.0)\n"
"		out_prevclip = PrevViewProj * vec4(in_swellpin > 0. ? LiquidDisplace(TransformPrev(position, instance), in_swellpin, LiquidKind(call.flags)) : TransformPrev(position, instance), 1.0);\n"
"#endif\n"
"	out_rim = in_swellpin; // QVR\n"
// QVR END
"	out_uv = in_uv.xy;\n"
"	out_pos = pos - EyePos;\n"
"	out_flags = call.flags; // QVR\n"
"	out_alpha = instance.alpha < 0.0 ? call.wateralpha : instance.alpha;\n"
"#if BINDLESS\n"
"	out_sampler = call.txhandle;\n"
"#endif\n"
"}\n";

////////////////////////////////////////////////////////////////

static const char water_fragment_shader[] =
"#if BINDLESS\n"
"	#extension GL_ARB_bindless_texture : require\n"
"#else\n"
"	layout(binding=0) uniform sampler2D Tex;\n"
"#endif\n"
"\n"
FRAMEDATA_BUFFER
"#define OIT_MAX SceneTone.x // QVR: as the world shader's (above 1 in the eyes' float scene: lava's glow)\n"
NOISE_FUNCTIONS
LIQUID_FUNCTIONS // QVR
QVR_FLASH_LIQUID_FUNCTIONS // QVR: lightning on it (vr/vr_glsl_flash.h)
"\n"
"layout(location=0) flat in float in_alpha;\n"
"layout(location=1) in vec2 in_uv;\n"
"layout(location=2) in vec3 in_pos;\n"
"#if BINDLESS\n"
"	layout(location=3) flat in uvec2 in_sampler;\n"
"#endif\n"
"layout(location=4) flat in uint in_flags; // QVR\n"
"layout(location=20) in float in_rim; // QVR: the shoreline foam's distance (LiquidFoam)\n"
"\n"
OIT_OUTPUT (out_fragcolor)
QVR_TEMPORAL_BLOCK // QVR: temporal AA's motion vectors (vr/vr_temporal.cpp): a liquid's, flagged
QVR_TEMPORAL_FS_OUTPUT
"\n"
"void main()\n"
"{\n"
// QVR BEGIN: the liquid's look (vr_water_*), in the world
"	QVR_TEMPORAL_WRITE(0.5); // QVR\n"
"	vec3 pos = in_pos + EyePos; // QVR: the liquid's look (vr_water_*), in the world\n"
"	vec3 facing = normalize(cross(dFdx(pos), dFdy(pos)));\n"
"	facing = dot(facing, in_pos) > 0. ? -facing : facing;\n"
"	uint liquid = LiquidKind(in_flags);\n"
"	vec3 waves = LiquidWaves(pos, facing, liquid);\n"
"	vec2 uv = LiquidWarp(in_uv, liquid) + waves.xy * vec2(0.02, -0.02);\n"
// QVR END
"#if BINDLESS\n"
"	sampler2D Tex = sampler2D(in_sampler);\n"
"#endif\n"
"	vec4 result = texture(Tex, uv);\n"
// QVR BEGIN: lava's glow above 1 in the eyes' float scene (vr_tonemap)
"	vec3 n = LiquidNormal(waves, facing); // QVR\n"
"	float alpha = in_alpha;\n"
"	vec3 liquid_tex = result.rgb; // QVR\n"
"	result.rgb = QvrSceneTone(LiquidShade(result.rgb, result.rgb, vec3(1.0), pos, n, facing, waves.z, liquid, alpha)); // QVR: lava's glow above 1 in the eyes' float scene (vr_tonemap)\n"
"	result.rgb = min(LiquidFoam(result.rgb, liquid_tex, vec3(1.0), pos, facing, waves.z, in_rim, liquid, false, alpha), vec3(max(SceneTone.x, 1.0))); // QVR\n"
"	result.rgb = QvrLiquidFlash(result.rgb, pos, n); // QVR: lightning on it\n"
// QVR END
"	result.rgb = ApplyFog(result.rgb, in_pos);\n"
// QVR BEGIN: blood in it (vr_water_blood)
"	result.a *= alpha; // QVR\n"
"	result = LiquidRefract(result, pos, n, facing, liquid); // QVR\n"
"	result = LiquidBlood(result, pos, facing, liquid, clamp(dot(liquid_tex, vec3(0.3, 0.59, 0.11)) * 3.0 + 0.2, 0.4, 1.0)); // QVR: blood in it (vr_water_blood)\n"
"	result.a *= LiquidEdge; // QVR: the wavy edge (LiquidFoam): what is behind seen past it\n"
// QVR END
"	out_fragcolor = result;\n"
"#if DITHER\n"
"	if (Fog.w > 0.)\n"
"	{\n"
"		out_fragcolor.rgb = sqrt(out_fragcolor.rgb);\n"
"		if (ScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * ScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0\n"
"		out_fragcolor.rgb *= out_fragcolor.rgb;\n"
"	}\n"
"#else\n"
"	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0\n"
"#endif\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Sky stencil mark
//
////////////////////////////////////////////////////////////////

static const char skystencil_vertex_shader[] =
BINDLESS_VERTEX_HEADER
FRAMEDATA_BUFFER
WORLD_CALLDATA_BUFFER
WORLD_INSTANCEDATA_BUFFER
WORLD_VERTEX_BUFFER
"\n"
"void main()\n"
"{\n"
"	Call call = call_data[DRAW_ID];\n"
"	int instance_id = GET_INSTANCE_ID(call);\n"
"	Instance instance = instance_data[instance_id];\n"
"	gl_Position = ViewProj * vec4(Transform(in_pos, instance), 1.0);\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Sky layers
//
////////////////////////////////////////////////////////////////

static const char sky_layers_vertex_shader[] =
BINDLESS_VERTEX_HEADER
FRAMEDATA_BUFFER
WORLD_CALLDATA_BUFFER
WORLD_INSTANCEDATA_BUFFER
WORLD_VERTEX_BUFFER
"\n"
"layout(location=0) out vec3 out_dir;\n"
"#if BINDLESS\n"
"	layout(location=1) flat out uvec4 out_samplers;\n"
"#endif\n"
"\n"
"void main()\n"
"{\n"
"	Call call = call_data[DRAW_ID];\n"
"	int instance_id = GET_INSTANCE_ID(call);\n"
"	Instance instance = instance_data[instance_id];\n"
"	vec3 pos = Transform(in_pos, instance);\n"
"	gl_Position = ViewProj * vec4(pos, 1.0);\n"
"	out_dir = pos - EyePos;\n"
"	out_dir.z *= 3.0; // flatten the sphere\n"
"#if BINDLESS\n"
"	out_samplers.xy = call.txhandle;\n"
"	out_samplers.zw = call.fbhandle;\n"
"#endif\n"
"}\n";

////////////////////////////////////////////////////////////////

static const char sky_layers_fragment_shader[] =
"#if BINDLESS\n"
"	#extension GL_ARB_bindless_texture : require\n"
"#else\n"
"	layout(binding=0) uniform sampler2D SolidLayer;\n"
"	layout(binding=1) uniform sampler2D AlphaLayer;\n"
"#endif\n"
"\n"
FRAMEDATA_BUFFER
NOISE_FUNCTIONS
QVR_FLASH_SKY_GLSL // QVR: lightning
"\n"
"layout(location=0) in vec3 in_dir;\n"
"#if BINDLESS\n"
"	layout(location=1) flat in uvec4 in_samplers;\n"
"#endif\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
"void main()\n"
"{\n"
"#if BINDLESS\n"
"	sampler2D SolidLayer = sampler2D(in_samplers.xy);\n"
"	sampler2D AlphaLayer = sampler2D(in_samplers.zw);\n"
"#endif\n"
"	vec2 uv = normalize(in_dir).xy * (189.0 / 64.0);\n"
"	vec4 result = texture(SolidLayer, uv + Time / 16.0);\n"
"	vec4 layer = texture(AlphaLayer, uv + Time / 8.0);\n"
"	result.rgb = mix(result.rgb, layer.rgb, layer.a);\n"
"	result.rgb = mix(result.rgb, SkyFog.rgb, SkyFog.a);\n"
"	result.rgb = QvrSkyFlash(result.rgb, normalize(vec3(in_dir.xy, in_dir.z / 3.0))); // QVR: lightning (the way there, not flattened)\n"
"	out_fragcolor = result;\n"
"	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Skybox cubemap
//
////////////////////////////////////////////////////////////////

static const char sky_cubemap_vertex_shader[] =
BINDLESS_VERTEX_HEADER
FRAMEDATA_BUFFER
WORLD_CALLDATA_BUFFER
WORLD_INSTANCEDATA_BUFFER
WORLD_VERTEX_BUFFER
"\n"
"layout(location=0) out vec3 out_dir;\n"
"\n"
"void main()\n"
"{\n"
"	Call call = call_data[DRAW_ID];\n"
"	int instance_id = GET_INSTANCE_ID(call);\n"
"	Instance instance = instance_data[instance_id];\n"
"	vec3 pos = Transform(in_pos, instance);\n"
"	gl_Position = ViewProj * vec4(pos, 1.0);\n"
"	out_dir.x = -(pos.y - EyePos.y);\n"
"	out_dir.y =  (pos.z - EyePos.z);\n"
"	out_dir.z =  (pos.x - EyePos.x);\n"
"}\n";

////////////////////////////////////////////////////////////////

static const char sky_cubemap_fragment_shader[] =
FRAMEDATA_BUFFER
NOISE_FUNCTIONS
QVR_FLASH_SKY_GLSL // QVR: lightning
"\n"
"layout(binding=2) uniform samplerCube Skybox;\n"
"\n"
"layout(location=0) in vec3 in_dir;\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
"void main()\n"
"{\n"
"#if ANIM\n"
"	float t1 = WindPhase;\n"
"	float t2 = fract(t1) - 0.5;\n"
"	float blend = abs(t1 * 2.0);\n"
"	vec3 dir = normalize(in_dir);\n"
"	vec4 base = texture(Skybox, in_dir);\n"
"	vec4 layer1 = texture(Skybox, dir + t1 * WindDir);\n"
"	vec4 layer2 = texture(Skybox, dir + t2 * WindDir);\n"
"	layer1.a *= 1.0 - blend;\n"
"	layer2.a *= blend;\n"
"	layer1.rgb *= layer1.a;\n"
"	layer2.rgb *= layer2.a;\n"
"	vec4 combined = layer1 + layer2;\n"
"	out_fragcolor = vec4(base.rgb * (1.0 - combined.a) + combined.rgb, 1);\n"
"#else\n"
"	out_fragcolor = texture(Skybox, in_dir);\n"
"#endif\n"
"	out_fragcolor.rgb = mix(out_fragcolor.rgb, SkyFog.rgb, SkyFog.a);\n"
"	out_fragcolor.rgb = QvrSkyFlash(out_fragcolor.rgb, normalize(vec3(in_dir.z, -in_dir.x, in_dir.y))); // QVR: lightning\n"
"#if DITHER\n"
"	out_fragcolor.rgb = sqrt(out_fragcolor.rgb);\n"
"	if (ScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * ScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0\n"
"	out_fragcolor.rgb *= out_fragcolor.rgb;\n"
"#else\n"
"	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0\n"
"#endif\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Skybox side
//
////////////////////////////////////////////////////////////////

static const char sky_boxside_vertex_shader[] =
"layout(location=0) uniform mat4 MVP;\n"
"layout(location=1) uniform vec3 BoxEye; // QVR: was EyePos, the frame data's name (the fragment shader reads it)\n"
"\n"
"layout(location=0) in vec3 in_dir;\n"
"layout(location=1) in vec2 in_uv;\n"
"\n"
"layout(location=0) out vec3 out_dir;\n"
"layout(location=1) out vec2 out_uv;\n"
"\n"
"void main()\n"
"{\n"
"	gl_Position = MVP * vec4(BoxEye + in_dir, 1.0); // QVR: was EyePos\n"
"	gl_Position.z = gl_Position.w; // map to far plane\n"
"	out_dir = in_dir;\n"
"	out_uv = in_uv;\n"
"}\n";

////////////////////////////////////////////////////////////////

static const char sky_boxside_fragment_shader[] =
"layout(binding=0) uniform sampler2D Tex;\n"
"\n"
FRAMEDATA_BUFFER // QVR: lightning; its own Fog and ScreenDither under other names for it
NOISE_FUNCTIONS
QVR_FLASH_SKY_GLSL // QVR
"\n"
"layout(location=2) uniform vec4 BoxFog; // QVR: was Fog\n"
"layout(location=3) uniform float BoxDither; // QVR: was ScreenDither\n"
"#define ScreenDither BoxDither // QVR\n"
"\n"
"layout(location=0) in vec3 in_dir;\n"
"layout(location=1) in vec2 in_uv;\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
"void main()\n"
"{\n"
"	out_fragcolor = texture(Tex, in_uv);\n"
"	out_fragcolor.rgb = mix(out_fragcolor.rgb, BoxFog.rgb, BoxFog.w); // QVR: was Fog\n"
"	out_fragcolor.rgb = QvrSkyFlash(out_fragcolor.rgb, normalize(in_dir)); // QVR: lightning\n"
"#if DITHER\n"
"	out_fragcolor.rgb = sqrt(out_fragcolor.rgb);\n"
"	if (ScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * ScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0\n"
"	out_fragcolor.rgb *= out_fragcolor.rgb;\n"
"#else\n"
"	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0\n"
"#endif\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Alias models
//
////////////////////////////////////////////////////////////////

#define ALIAS_INSTANCE_BUFFER \
"struct InstanceData\n"\
"{\n"\
"	vec4	WorldMatrix[3];\n"\
"	vec4	LightColor; // xyz=LightColor w=Alpha\n"\
"	int		Pose1;\n"\
"	int		Pose2;\n"\
"	float	Blend;\n"\
"	int		Padding;\n"\
/* QVR BEGIN: xyz towards the model's light, w how much it replaces the fixed direction */ \
"	vec4	LightDir; // QVR: xyz towards the model's light, w how much it replaces the fixed direction\n"\
"	vec4	Glow; // QVR: x the force grab glow (vr/vr_fgfx.cpp), y 1 + the bumps' strength on its own light (vr_normalmap_models), negative unless shaded on a par with the world (vr_model_light_parity), z the fullbright boost (vr/vr_emissive.cpp), w parallax mapping's depth in units\n"\
"	vec4	Ambient[6]; // QVR: the light around it (vr/vr_ambient.cpp): xyz +X -X +Y -Y +Z -Z over the model's own, [0].w how much it applies, [1].w how much of the directional shading stays\n"\
"	vec4	Surface; // QVR: rim light and reflections (vr/vr_envmap.cpp): x the rim light's strength, y the reflections', z the cube's mip level they read\n"\
"	vec4	AO; // QVR: dynamic ambient occlusion (vr/vr_ao.cpp): x its own group (0 none), y how much of its baked per-vertex occlusion applies; z its normal map's strength\n"\
"	vec4	Wound; // QVR: wounds painted on it (vr/vr_wounds.cpp): x its mask's layer + 1 (0 none), yz the mask's size in texels, w the time\n"\
"	vec4	WoundSide; // QVR: (vr/vr_wounds.cpp) xy the bones of its right side (bits 0..23, 24..47, as whole numbers: your body's mask is one a side), z painting only side z - 1 (0: all; drawn, negative: -(the layer + 1) of the blood on yours not yours, chunky), w the blood's opacity\n"\
"	vec4	Retro; // QVR: retro textures (vr_retro.h): x its set (0 none), yz its skin's Quake size (0: the texture's own); w retro lighting's (vr_retrolight.h): a Quake texel's share of the texture's (0: 1)\n"\
"	vec4	PortalClip; // QVR: this instance's teleporter half\n"\
"	vec4	RetroPart; // QVR: your body's parts by bone (vr/vr_retro.cpp bodyParts): xy the low bits of bones 0..23, 24..47, zw the high bits\n"\
"	ivec4	Smooth; // QVR: r_lerpmodels 3 (vr/vr_animsmooth.cpp): x, y the first and fourth poses, z 1 + its bones' first row in SmoothSwing (0 none; -1 - it: rebuilt, vr_anim_smooth_rebuild), w 1 on (2 + its hit reaction's kicked bones' first row: vr/vr_hitreact.cpp)\n"\
"	vec4	SmoothW; // QVR: ... the four poses' weights\n"\
"	vec4	SkinTint; // QVR: bare forearms' ends tinted to the hand's skin (vr/vr_view.cpp skinTint): rgb times the skin, w how much (0 none)\n"\
"	vec4	SkinTintRange; // QVR: ... where in the skin: x below this u, y from this v (none) to z (all), w below this v\n"\
"	vec4	SkinTone; // QVR: skin-only tone, excludes painted wounds\n"\
"	vec4	HotBlade; // QVR: an incandescent blade's glow only on its blade: xyz . pose + w, 0 at the blade's root to 1 (vr/vr_hotblade.cpp; zero: all of it)\n"\
"	vec4	Glove; // QVR: gloves (vr/vr_view.cpp gloveLook): the leather's rgb, w the skin mask's channel (1 fingerless G, 2 full B; 0 none)\n"\
"	vec4	GloveCuff; // QVR: ... a bare forearm's cuff: x below this u, from v y, its hem to v z, below v w (zero: none)\n"\
"	vec4	Dent; // QVR: flesh dents (vr/vr_dents.cpp): x its rows' first in Dents, y their count (0 none), zw xy of its pose's origin in units\n"\
"	vec4	DentScale; // QVR: ... its pose to units: xyz the scale, w z of the origin\n"\
"	vec4	GloveShell; // QVR: a glove's shell (vr/vr_handrig.cpp gloveShells, vr_glove_thickness): x its thickness in the model's units (0: none drawn); y the painted leather's relief's strength (vr_glove_relief)\n"\
"	vec4	Stump; // QVR: a ragdoll's stumps (vr/vr_ragdoll.cpp stumpLook): x its cut bones (bits 0..23), y how far round their joints the cut's flesh reaches (units; StumpFlesh)\n"\
"	vec4	Nails; // QVR: painted nails (vr/vr_view.cpp nailLook): the polish's rgb, w 1 + its gloss (0 none; NailTex its mask)\n"\
"	vec4	Barrel; // QVR: a hot gun barrel's glow (vr/vr_hotblade.cpp barrelInstance): x 1 (no mask) or 2 + its mask's first word in BarrelMasks (0: not a barrel), yz its ramp along the rest pose's x (x * y + z), w 1: the mask shown flat (painted)\n"\
"	vec4	Recolor[4]; // QVR: an armed humanoid's recolour by its weapon (vr/vr_humlook.cpp): [0] the clothes' colour, its strength; [1] the pack's (a player's clothes, clothhue2: [2].y < 0, a hue shift: hue, saturation, lightness, the saturation's floor); [2] their lightness factors and tint shares (clothes xy, pack zw); [3] x 1 + its mask's first word in HumMasks (0: none), yz the mask's size, w the mask shown\n"\
"	vec4	Elite; // QVR: the elite marker (vr/vr_humlook.cpp eliteGlow; ModelRimReflect): rgb its glow times its strength, w its rim power in halves (whole part) and half its fill share (fraction; zero: none)\n"\
"	ivec4	Motion; // QVR: temporal AA (vr/vr_temporal.cpp): x its vertices' slot this frame in MotionCur, y last frame's in MotionPrev (-1 none), z 1: one of the player's own, drawn at the flatscreen model FOV\n"\
/* QVR END */ \
"};\n"\
"\n"\
QVR_STEREO_VIEWS /* QVR: single-pass stereo (multiview twins only) */ \
"layout(std430, binding=1) restrict readonly buffer InstanceBuffer\n"\
"{\n"\
/* QVR BEGIN: single-pass stereo: the mono view's matrices (QVR_MULTIVIEW) */ \
"#ifdef QVR_MULTIVIEW\n"\
"	mat4	ViewProjMono;\n"\
"	vec3	EyePosMono;\n"\
"#else\n"\
/* QVR END */ \
"	mat4	ViewProj;\n"\
"	vec3	EyePos;\n"\
"#endif\n"\
"	float	BatchDlightsFlat; // QVR (C5h): 1 the batch's dynamic lights added flat on the CPU (your body, vr_gl_alias_body 2): ModelDynamicLights skips them\n"\
"	vec4	Fog;\n"\
"	float	ScreenDither;\n"\
/* QVR BEGIN: flatscreen play's model FOV (vr/vr_flatplay.cpp modelFov): x and y's scale round the view axis, 0 none */ \
"	float	FlatFovScale; // QVR: flatscreen play's model FOV (vr/vr_flatplay.cpp modelFov): x and y's scale round the view axis, 0 none\n"\
"	float	FlatFovNear;\n"\
"	float	FlatFovFar;\n"\
"	int		BatchBaseVertex; // QVR (questopt5-12): the draws' base vertex (gl_mesh.c's pools): off gl_VertexID, the model's own vertex\n"\
"	uint	BatchPoseBase; // QVR (questopt5-12): its poses' first element in PackedPosNor (the whole pool bound: gl_mesh.c; 0: its own range)\n"\
"	uint	BatchFracBase; // QVR (questopt5-12): ... and in PoseFrac\n"\
/* QVR END */ \
"	InstanceData instances[];\n"\
"};\n"\

////////////////////////////////////////////////////////////////

static const char alias_vertex_shader[] =
// QVR BEGIN: a shadow map's casters drawn once into all their faces (vr/vr_lighting.cpp, vr_shadow_layered)
"#ifdef LAYERED // QVR: a shadow map's casters drawn once into all their faces (vr/vr_lighting.cpp, vr_shadow_layered)\n"
"#if LAYERED == 1\n"
"#extension GL_ARB_shader_viewport_layer_array : require\n"
"#elif LAYERED == 2\n"
"#extension GL_AMD_vertex_shader_viewport_index : require\n"
"#else\n"
"#extension GL_NV_viewport_array2 : require\n"
"#endif\n"
"#endif\n"
// QVR END
ALIAS_INSTANCE_BUFFER
// QVR BEGIN: each draw's instance (low 16 bits) and face (the rest), the faces' view-projections
"#ifdef LAYERED // QVR: each draw's instance (low 16 bits) and face (the rest), the faces' view-projections\n"
"layout(std430, binding=7) restrict readonly buffer FaceBuffer\n"
"{\n"
"	mat4	FaceViewProj[6];\n"
"	uint	FaceDraws[];\n"
"};\n"
"#define ALIAS_INSTANCE_ID int(FaceDraws[gl_InstanceID] & 0xFFFFu)\n"
"#else\n"
"#define ALIAS_INSTANCE_ID gl_InstanceID\n"
"#endif\n"
"#define ALIAS_VERTEX_ID (gl_VertexID - BatchBaseVertex) // QVR (questopt5-12): the model's own vertex (drawn by base vertex)\n"
"#ifndef QVR_PROBE_NOINVARIANT // QVR: vr_gles_define's probe (vr/vr_glsafe.cpp)\n"
"invariant gl_Position; // QVR: the models' depth pre-pass (glprogs.alias_depth) gives the very same depths\n"
"#endif\n"
// QVR END
"\n"
"struct PoseVertex\n"
"{\n"
"	vec3 pos;\n"
"	vec3 nor;\n"
"};\n"
"\n"
"#if POSEVERTTYPE == 1 // PV_IQM (Skeletal)\n"
"	layout(location=0) in vec3 in_pos;\n"
"	layout(location=1) in vec4 in_nor;\n"
"	layout(location=2) in vec2 in_uv;\n"
"	layout(location=3) in vec4 in_weights;\n"
"	layout(location=4) in ivec4 in_indices;\n"
"\n"
"	layout(std430, binding=2) restrict readonly buffer PoseBuffer\n"
"	{\n"
"		mat3x4 BonePoses[];\n"
"	};\n"
"\n"
"	vec3 bind_pos; // QVR: in_pos, a bare forearm's hand's end inside the arm folded in (QVR_ALIAS_VS_HANDFOLD)\n"
"	PoseVertex GetPoseVertex(uint pose)\n"
"	{\n"
"		mat3x4 blendmat = BonePoses[pose + uint(in_indices.x)] * in_weights.x;\n" // QVR: GLSL ES: no implicit int to uint conversion
"		blendmat += BonePoses[pose + uint(in_indices.y)] * in_weights.y;\n"
"		if (in_weights.z + in_weights.w > 0.0)\n"
"		{\n"
"			blendmat += BonePoses[pose + uint(in_indices.z)] * in_weights.z;\n" // QVR: GLSL ES: no implicit int to uint conversion
"			blendmat += BonePoses[pose + uint(in_indices.w)] * in_weights.w;\n"
"		}\n"
"		mat4x3 anim = transpose(blendmat);\n"
"		return PoseVertex((anim * vec4(bind_pos, 1.0)).xyz, (anim * vec4(in_nor.xyz, 0.0)).xyz);\n" // QVR: the IQM bind pose (bind_pos)
"	}\n"
"\n"
"#else // PV_QUAKE1 || PV_MD3\n"
"	layout (location = 0) in vec2 in_uv;\n"
"\n"
"	layout(std430, binding=2) restrict readonly buffer BlendShapeBuffer\n"
"	{\n"
"		uvec2 PackedPosNor[];\n"
"	};\n"
// QVR BEGIN: each pose's vertex dequantised (vr/vr_mdldequant.cpp): its offset from the stored bytes, in steps (zero: the b
"#if POSEVERTTYPE == 0 // QVR: each pose's vertex dequantised (vr/vr_mdldequant.cpp): its offset from the stored bytes, in steps (zero: the bytes)\n"
"	layout(std430, binding=11) restrict readonly buffer PoseFracBuffer\n"
"	{\n"
"		uint PoseFrac[];\n"
"	};\n"
"	vec3 Dequantised (vec3 pos, uint index) // (none: the bytes exactly, the same instructions after as before)\n"
"	{\n"
"		uint frac = PoseFrac[BatchFracBase + index];\n"
"		return frac == 0u ? pos : pos + unpackSnorm4x8(frac).xyz * 0.5;\n"
"	}\n"
"#endif\n"
// QVR END
"\n"
"	PoseVertex GetPoseVertex (uint pose)\n"
"	{\n"
"		uvec2 data = PackedPosNor[BatchPoseBase + pose + uint(ALIAS_VERTEX_ID)];\n" // QVR: the alias mesh pools' batches (BatchPoseBase, questopt5-12)
"#if POSEVERTTYPE == 2 // PV_MD3\n"
"		PoseVertex ret;\n"
"		ret.pos = vec3((ivec3(data.xxy >> uvec3(0, 16, 0)) & 65535) - 32768);\n"
"		vec2 spherical = vec2((data.yy >> uvec2(16, 24)) & 255u) * (2.0 * 3.14159265 / 255.0);\n" // QVR: GLSL ES: no implicit int to uint conversion
"		float sinlat = sin(spherical.x);\n"
"		float coslat = cos(spherical.x);\n"
"		float sinlng = sin(spherical.y);\n"
"		float coslng = cos(spherical.y);\n"
"		ret.nor.x = coslng * sinlat;\n"
"		ret.nor.y = sinlng * sinlat;\n"
"		ret.nor.z = coslat;\n"
"		return ret;\n"
"#else // PV_QUAKE1\n"
"		return PoseVertex(Dequantised(vec3((data.xxx >> uvec3(0, 8, 16)) & 255u), pose + uint(ALIAS_VERTEX_ID)), unpackSnorm4x8(data.y).xyz); // QVR: dequantised\n"
"#endif // POSEVERTTYPE\n"
"	}\n"
"\n"
"#endif // POSEVERTTYPE check\n"
"\n"
// QVR BEGIN: the recoil steadied (ZeroBlend), the poses' occlusion
QVR_ALIAS_VS_FUNCTIONS // QVR: the recoil steadied (ZeroBlend), the poses' occlusion
QVR_DENT_FUNCTIONS // QVR: flesh dents (vr/vr_dents.cpp)
QVR_FLATFOV_POINT_GLSL // QVR: flatscreen play's model FOV (vr/vr_flatfov_glsl.h)
QVR_ALIAS_VS_VLIGHT_DECL // QVR: the plain forms' light at the vertices (C4y)
// QVR END
"float r_avertexnormal_dot(vec3 vertexnormal, vec3 dir) // from MH \n"
"{\n"
"	float d = dot(vertexnormal, dir);\n"
"	if (d < 0.0)\n"
"		return 1.0 + d * (13.0 / 44.0);\n"
"	else\n"
"		return 1.0 + d;\n"
"}\n"
"\n"
"#if MODE == " QS_STRINGIFY (ALIASSHADER_NOPERSP) " && !defined(QVR_NOPERSP_W) // QVR: ES without the extension: w-multiplied\n"
"	layout(location=0) noperspective out vec2 out_texcoord;\n"
"#else\n"
"	layout(location=0) out vec2 out_texcoord;\n"
"#endif\n"
"layout(location=1) out vec4 out_color;\n"
"layout(location=2) out vec3 out_pos;\n"
// QVR BEGIN: the alias vertex shader's Quake VR outputs
QVR_ALIAS_VS_OUTPUTS // QVR: the alias vertex shader's Quake VR outputs
QVR_TEMPORAL_BLOCK // QVR: temporal AA's motion vectors (vr/vr_temporal.cpp): each vertex's world position kept a frame
QVR_TEMPORAL_VS_OUTPUT
"#if !defined(QVR_MULTIVIEW) && !defined(LAYERED) && !defined(WOUNDPAINT) && !defined(QVR_PROBE_NOMOTION) && !defined(QVR_NOMOTION)\n"
"layout(std430, binding=13) restrict writeonly buffer MotionCurBuffer { vec4 MotionCur[]; };\n"
"layout(std430, binding=14) restrict readonly buffer MotionPrevBuffer { vec4 MotionPrev[]; };\n"
"#endif\n"
// QVR END
"\n"
"layout(location=86) uniform vec4 ShadowClip; // QVR: enabled only for clipped shadow casters\n"
"void main()\n"
"{\n"
// QVR BEGIN: parallax mapping's depth (vr_parallax_models)
"	InstanceData inst = instances[ALIAS_INSTANCE_ID];\n"
"	out_glow = inst.Glow.x; // QVR\n"
"	out_fbboost = inst.Glow.z; // QVR\n"
"	out_pdepth = inst.Glow.w; // QVR: parallax mapping's depth (vr_parallax_models)\n"
// QVR END
"	out_texcoord = in_uv;\n"
QVR_ALIAS_VS_HANDFOLD // QVR: a bare forearm's hand's end inside the arm folded in (vr/vr_view.cpp skinTint)
"	PoseVertex pose1 = GetPoseVertex(uint(inst.Pose1));\n"
"	PoseVertex pose2 = GetPoseVertex(uint(inst.Pose2));\n"
"	mat4x3 worldmatrix = transpose(mat3x4(inst.WorldMatrix[0], inst.WorldMatrix[1], inst.WorldMatrix[2]));\n"
// QVR BEGIN: r_lerpmodels 3: along a spline through four poses, the limbs swung round their joints
"	vec3 lerpedPos = mix(pose1.pos, pose2.pos, inst.Blend);\n"
QVR_ALIAS_VS_SMOOTH // QVR: r_lerpmodels 3: along a spline through four poses, the limbs swung round their joints
QVR_ALIAS_VS_DENTS // QVR: flesh dents (vr/vr_dents.cpp): pushed in round where the blows struck
"	if (inst.GloveShell.x > 0.0 && in_uv.x >= 1.5) // QVR: a glove's shell (vr/vr_handrig.cpp gloveShells): its u + 2 (1 +\n"
"	{ // 15 times its share of the thickness): pushed out along its normal by that share; u 2 along for the fragments\n"
"		float mark = floor(in_uv.x * 0.5);\n"
"		out_texcoord.x = in_uv.x - 2.0 * mark + 2.0;\n"
"		vec3 sn = mix(pose1.nor, pose2.nor, inst.Blend);\n"
"		lerpedPos += sn * (inversesqrt(max(dot(sn, sn), 1e-8)) * inst.GloveShell.x * (mark - 1.0) * (1.0 / 15.0));\n"
"	}\n"
"	lerpedPos = ZeroBlend(lerpedPos, inst); // QVR: blend towards frame 0 (vr/vr_render.cpp)\n"
"	vec3 lerpedVert = (worldmatrix * vec4(lerpedPos, 1.0)).xyz;\n"
"	gl_ClipDistance[0] = dot(vec4(lerpedVert, 1.0), ShadowClip); // QVR: virtual light exit plane\n"
"	gl_ClipDistance[1] = dot(vec4(lerpedVert, 1.0), inst.PortalClip); // QVR: split model\n"
"#ifdef LAYERED // QVR: the face this draw is for\n"
"	uint face = FaceDraws[gl_InstanceID] >> 16;\n"
"	gl_Position = FaceViewProj[face] * vec4(lerpedVert, 1.0);\n"
"	gl_ViewportIndex = int(face);\n"
"#else\n"
"	bool flatfov = inst.Motion.z != 0 && FlatFovScale > 0.0; // QVR: flatscreen play's model FOV: only where it is drawn; its light, fog and motion keep the true place\n"
"	gl_Position = ViewProj * vec4(flatfov ? FlatFovPoint(lerpedVert, EyePos, vec3(ViewProj[0][3], ViewProj[1][3], ViewProj[2][3]), vec3(FlatFovScale, FlatFovNear, FlatFovFar)) : lerpedVert, 1.0);\n"
"#endif\n"
"	out_prevclip = vec4(0.0); // QVR: temporal AA (vr/vr_temporal.cpp): where this vertex was drawn a frame ago\n"
"#if !defined(QVR_MULTIVIEW) && !defined(LAYERED) && !defined(WOUNDPAINT) && !defined(QVR_PROBE_NOMOTION) && !defined(QVR_NOMOTION)\n"
"	if (inst.Motion.x >= 0)\n"
"		MotionCur[inst.Motion.x + ALIAS_VERTEX_ID] = vec4(lerpedVert, 1.0);\n"
"	if (TemporalJitter.w > 0.0)\n"
"		out_prevclip = PrevViewProj * vec4(inst.Motion.y >= 0 ? MotionPrev[inst.Motion.y + ALIAS_VERTEX_ID].xyz : lerpedVert, 1.0);\n"
"#endif\n"
// QVR END
"	out_pos = lerpedVert - EyePos;\n"
// QVR BEGIN: the light tiles are read at its true place
"	out_nor = mat3(worldmatrix) * mix(pose1.nor, pose2.nor, inst.Blend); // QVR\n"
"	out_depth = gl_Position.w; // QVR\n"
"	vec4 lightclip = gl_Position; // QVR: the light tiles are read at its true place\n"
"#ifndef LAYERED\n"
"	if (flatfov)\n"
"		lightclip = ViewProj * vec4(lerpedVert, 1.0);\n"
"#endif\n"
"	out_coord = (lightclip.xy / lightclip.w * 0.5 + 0.5) * vec2(" QS_STRINGIFY (LIGHT_TILES_X) ", " QS_STRINGIFY (LIGHT_TILES_Y) "); // QVR\n"
// QVR END
"	// transform world X and Z axes to local space\n"
"	mat3 orientation = mat3(normalize(worldmatrix[0].xyz), normalize(worldmatrix[1].xyz), normalize(worldmatrix[2].xyz));\n"
"	orientation = transpose(orientation);\n"
QVR_ALIAS_VS_SHADE // QVR: the model's light direction and shade (vr_model_light_parity), its outputs
"	out_color = clamp(inst.LightColor * vec4(vec3(shade), 1.0), 0.0, 1.0);\n"
"	uint overbright = floatBitsToUint(Fog.w) >> 31;\n"
"	out_color.rgb = ldexp(out_color.rgb, ivec3(overbright));\n"
// QVR BEGIN: the models' light worked out at the vertices (C4y)
QVR_ALIAS_VS_VLIGHT // QVR: ... worked out (C4y)
QVR_ALIAS_VS_WOUNDSIDE // QVR: which side's wound mask it reads (your body's: one a side, vr/vr_wounds.cpp)
QVR_ALIAS_VS_RETRO // QVR: its retro textures' set (your body's: by part, vr/vr_retro.cpp)
"#ifdef WOUNDPAINT // QVR: drawn into its wound mask (vr/vr_wounds.cpp), laid out by the skin's coordinates\n"
"	gl_Position = vec4(in_uv * 2.0 - 1.0, 0.0, 1.0);\n"
"	if (inst.WoundSide.z > 0.5 && abs(out_woundside - (inst.WoundSide.z - 1.0)) > 0.5) // the other side's: not in this layer\n"
"		gl_Position = vec4(4.0, 4.0, 0.0, 1.0);\n"
"#endif\n"
"#ifdef QVR_NOPERSP_W // QVR: ES without NV_shader_noperspective_interpolation (vr/vr_glsafe.cpp esHeader)\n"
"	out_coord *= gl_Position.w;\n"
"#if MODE == " QS_STRINGIFY (ALIASSHADER_NOPERSP) "\n"
"	out_texcoord *= gl_Position.w;\n"
"#endif\n"
"#endif\n"
// QVR END
"}\n";

////////////////////////////////////////////////////////////////

// QVR BEGIN: wounds painted on models (vr/vr_wounds.cpp)
static const char wound_paint_fragment_shader[] =
QVR_WOUND_PAINT_FS // QVR: wounds painted on models (vr/vr_wounds.cpp)
;

static const char wound_paint_box_vertex_shader[] =
QVR_BOX_WOUND_PAINT_VS // QVR: a held brush model's blood: its box drawn into its mask (vr/vr_wounds.cpp)
;

////////////////////////////////////////////////////////////////

// QVR END
static const char alias_fragment_shader[] =
// QVR BEGIN: qworld, vr_gles_define's probe: vr_gl_mediump left out of the models' shader
"#ifdef QVR_PROBE_MPNOALIAS\n" // QVR: qworld, vr_gles_define's probe: vr_gl_mediump left out of the models' shader
"#undef QVR_MP\n"
"#define QVR_MP\n"
"#endif\n"
// QVR END
ALIAS_INSTANCE_BUFFER
QVR_ALIAS_FS_HEADER // QVR: the frame data, lights and functions the alias fragment shader uses
NOISE_FUNCTIONS
"\n"
// QVR BEGIN: authored skin only
"layout(binding=0) uniform QVR_MP sampler2D Tex;\n"
"layout(binding=1) uniform QVR_MP sampler2D FullbrightTex;\n"
"layout(binding=2) uniform sampler2D NormalTex; // QVR\n"
"layout(binding=6) uniform sampler2D SkinMaskTex; // QVR: authored skin only\n"
"layout(binding=7) uniform sampler2D GloveTex; // QVR: a glove's painted leather (vr_glove_paint): RGB its detail, A its wear\n"
"layout(binding=8) uniform sampler2D GloveHeightTex; // QVR: ... its relief, made a normal map as it loaded (vr_render.cpp gloveHeightToNormals)\n"
"layout(binding=9) uniform sampler2D NailTex; // QVR: painted nails' mask (vr_nails; make_nail_mask.py): R the polish's cover\n"
"\n"
"#if MODE == " QS_STRINGIFY (ALIASSHADER_NOPERSP) " && defined(QVR_NOPERSP_W) // QVR: ES without the extension: w-multiplied\n"
"	layout(location=0) in vec2 in_texcoord_w;\n"
"	#define in_texcoord (in_texcoord_w * gl_FragCoord.w)\n"
"#elif MODE == " QS_STRINGIFY (ALIASSHADER_NOPERSP) "\n"
// QVR END
"	layout(location=0) noperspective in vec2 in_texcoord;\n"
"#else\n"
"	layout(location=0) in vec2 in_texcoord;\n"
"#endif\n"
"layout(location=1) in QVR_MP vec4 in_color;\n"
"layout(location=2) in vec3 in_pos;\n"
QVR_ALIAS_FS_INPUTS // QVR: the alias fragment shader's Quake VR inputs
"\n"
OIT_OUTPUT (out_fragcolor)
// QVR BEGIN: temporal AA's motion vectors (vr/vr_temporal.cpp)
QVR_TEMPORAL_BLOCK // QVR: temporal AA's motion vectors (vr/vr_temporal.cpp)
QVR_TEMPORAL_FS_OUTPUT
"\n"
QVR_ALIAS_FS_FUNCTIONS // QVR: per-pixel lights, normal maps, ambient, wounds, morphs
QVR_ALIAS_FS_RECOLOR_FUNCTIONS // QVR: HSL for the armed humanoids' recolours (vr/vr_humlook.cpp)
QVR_BEHIND_SHOWN_GATE_ALIAS // QVR: see-through models behind a teleporter shown in this view (QVR_ALIAS_FS_GLOW)
QVR_ALIAS_FS_LITE // QVR: the ES lite form's switches compiled out of main (GL_AliasLiteDefines; QUEST_OPTIMISATIONS.md 6q)
"#ifdef QVR_PROBE_AMEDIUMP\n" // QVR: vr_gles_define's probe (C5f): main's own floats at medium precision (the functions above keep highp)
"precision mediump float;\n"
"#endif\n"
// QVR END
"void main()\n"
"{\n"
// QVR BEGIN: the Quake VR outputs written first (before any early return)
"	QVR_TEMPORAL_WRITE(0.0); // QVR: first (before any early return)\n"
"#if defined(QVR_PROBE_FSCONST) || defined(QVR_PROBE_ALIASCONST)\n" // QVR: vr_gles_define's probe (vr/vr_glsafe.cpp): a constant magenta (ALIASCONST: the models' alone, C4h)
"	out_fragcolor = vec4(1.0, 0.0, 1.0, 1.0);\n"
"	return;\n"
"#endif\n"
// QVR END
"	vec2 uv = in_texcoord;\n"
// QVR BEGIN: the models' plain form (QVR_ALIAS_FS_PLAIN)
"#ifdef QVR_APLAIN_NOSKIN\n" // QVR: the models' plain form (QVR_ALIAS_FS_PLAIN)
"	const bool gloveShell = false;\n"
"#else\n"
"	bool gloveShell = uv.x >= 1.5 && instances[in_instance].GloveShell.x > 0.0; // QVR: a glove's shell (its u 2 along)\n"
"#endif\n"
"	if (gloveShell)\n"
"		uv.x -= 2.0;\n"
"	vec3 dpdx = dFdx(in_pos), dpdy = dFdy(in_pos); // QVR: for the normal map (before any discard)\n"
"	vec3 drdx = dFdx(in_restpos), drdy = dFdy(in_restpos); // QVR: the rest pose's, for the flesh dents' bowls (DentBump)\n"
"	vec2 duvdx = dFdx(uv), duvdy = dFdy(uv);\n"
"	if (RetroLight[5].z > 0.) // QVR: retro lighting (vr_retrolight.h): the skin's grid, in its Quake texels (Retro.w: their share of the texture's)\n"
"	{\n"
"		vec4 rl_r = instances[in_instance].Retro;\n"
"		vec2 rl_size = vec2(textureSize(Tex, 0)) * (rl_r.w > 0.0 ? rl_r.w : 1.0);\n"
"		RetroLightBegin(uv * rl_size, duvdx * rl_size, duvdy * rl_size, dpdx, dpdy, RetroLight[4]);\n"
"	}\n"
"#ifdef QVR_APLAIN_NOMORPH\n" // QVR: the models' plain form (QVR_ALIAS_FS_PLAIN)
"	const vec3 morphSeam = vec3(0.0);\n"
"	const bool morphShown = true;\n"
"#else\n"
"	vec3 morphSeam; // QVR\n"
"	bool morphShown = Morph(morphSeam); // QVR: discarded at the end (after the derivatives)\n"
"#endif\n"
// QVR END
"#if MODE == " QS_STRINGIFY (ALIASSHADER_NOPERSP) "\n"
// QVR BEGIN: no half-texel shift back to the software renderer's texel corners (upstream's `uv -= 0.5 / size`): the skin is
// read at the texel centres the mesh's ST put the vertices on (gl_mesh.c's + 0.5), as the standard path reads it. Quake VR's
// guns map most faces to a line or a point of the skin (1021 of the shotgun's 1576 triangles), so with the shift every
// sample sat exactly on a texel boundary and rounding read the texels either side of it: the glow strips next to
// them showed as red, orange and white specks over the shotgun and the super shotgun (r_softemu_mdl_warp 1;
// archive/ROUND22.md, "Glowing specks, part 3"). A linear gl_texturemode blended them in half.
"	QVR_MP vec4 result = textureLod(Tex, uv, 0.);\n"
// QVR END
"#else\n"
// QVR BEGIN: parallax occlusion mapping on the skin's heights
QVR_ALIAS_FS_PARALLAX // QVR: parallax occlusion mapping on the skin's heights
"	if (RetroInfo.x > 0.0 && in_retroset >= 0.5) // QVR: retro textures (vr_retro.h)\n"
"	{\n"
"		vec4 retro = instances[in_instance].Retro;\n"
"		RetroBegin(in_retroset, retro.y > 0.0 ? retro.yz : vec2(textureSize(Tex, 0)), duvdx, duvdy, dpdx, dpdy, normalize(cross(dpdx, dpdy)));\n"
"	}\n"
"	QVR_MP vec4 result = Retro > 0 ? RetroSample(Tex, uv, duvdx, duvdy, true) : textureGrad(Tex, uv, duvdx, duvdy);\n"
"#endif\n"
QVR_ALIAS_FS_SKINTINT // QVR: bare forearms' ends tinted to the hand's skin
QVR_ALIAS_FS_RECOLOR // QVR: an armed humanoid's recolour by its weapon (vr/vr_humlook.cpp)
"#ifdef QVR_PROBE_AMIN\n" // QVR: vr_gles_define's probe (C4m): the models' floor, the skin times the vertex light
"	out_fragcolor = vec4(result.rgb * in_color.rgb, 1.0);\n"
"	return;\n"
// QVR END
"#endif\n"
"#if ALPHATEST\n"
// QVR BEGIN: alpha to coverage (vr_alpha_coverage with MSAA; opaque draws): the alpha sharpened to about a pixel's
"	// QVR: alpha to coverage (vr_alpha_coverage with MSAA; opaque draws): the alpha sharpened to about a pixel's\n"
"	// width round the cutoff gives the samples covered; without it, Quake's test\n"
"	float coverage = (result.a - 0.666) / max(fwidth(result.a), 1e-4) + 0.5;\n"
"	bool a2c = (ShadowFlags & 64u) != 0u && in_color.a >= 1.0;\n"
"	if (coverage < (a2c ? 0.0 : 0.5))\n"
// QVR END
"		discard;\n"
// QVR BEGIN: wounds, normal maps, occlusion, the model's light
"#endif\n"
QVR_ALIAS_FS_LIGHT // QVR: wounds, normal maps, occlusion, the model's light
"#ifdef QVR_PROBE_ALIGHTEND\n" // QVR: vr_gles_define's probe (C4m): the models' shader ended after their light
"	out_fragcolor = vec4(result.rgb * light + spec, 1.0);\n"
"	return;\n"
"#endif\n"
"#if ALPHATEST\n"
"	result.rgb *= light;\n"
// QVR END
"#else\n"
// QVR BEGIN: light: the model's own (QVR_ALIAS_FS_LIGHT)
"	result.rgb = mix(result.rgb, result.rgb * light, result.a);\n" // QVR: light: the model's own (QVR_ALIAS_FS_LIGHT)
"#endif\n"
"	result.rgb += spec; // QVR\n"
"	result.rgb += WoundSheen(wounds, bumped); // QVR: wet blood and water shine\n"
"	result.rgb += GloveSheen(bumped, leatherGloss * leatherCover); // QVR: a glove's leather's soft sheen\n"
"	result.rgb += NailGloss(bumped, nailCover, nails.w - 1.0); // QVR: painted nails' gloss (vr_nail_gloss)\n"
"	result.rgb += ModelRimReflect(n, bumped, skin, result.a); // QVR: rim light and reflections (vr/vr_envmap.cpp)\n"
"#ifdef QVR_PROBE_ARIMEND\n" // QVR: vr_gles_define's probe (C4m): the models' shader ended before its glows, fog and output
"	out_fragcolor = vec4(result.rgb, 1.0);\n"
"	return;\n"
// QVR END
"#endif\n"
"#if POSEVERTTYPE == 2 \n"
"	result.a *= in_color.a;\n"
"#else\n"
"	result.a = in_color.a;\n"
"#endif\n"
// QVR BEGIN: the samples it covers (GL_SAMPLE_ALPHA_TO_ONE writes 1)
"#if ALPHATEST\n"
"	if (a2c)\n"
"		result.a = clamp(coverage, 0.0, 1.0); // QVR: the samples it covers (GL_SAMPLE_ALPHA_TO_ONE writes 1)\n"
"#endif\n"
// QVR END
"#if MODE == " QS_STRINGIFY (ALIASSHADER_NOPERSP) "\n"
"	QVR_MP vec3 fullbright = textureLod(FullbrightTex, uv, 0.).rgb;\n" // QVR: fullbright: dimmed or boosted (QVR_ALIAS_FS_GLOW)
"#elif defined(QVR_PROBE_ANOFB) || defined(QVR_APLAIN_NOFB)\n" // QVR: vr_gles_define's probe (C5f); qtune: a batch whose skins have no fullbrights (gl_shaders.c ALIASVAR_NOFB): no fullbright fetch
"	QVR_MP vec3 fullbright = vec3(0.0);\n"
"#else\n"
"	QVR_MP vec3 fullbright = Retro > 0 ? RetroSample(FullbrightTex, uv, duvdx, duvdy, false).rgb : textureGrad(FullbrightTex, uv, duvdx, duvdy).rgb; // QVR: uv moved by parallax mapping; retro textures\n"
"#endif\n"
QVR_ALIAS_FS_GLOW // QVR: fullbrights, wounds' glow, force grab's glow, morphs
"	result.rgb = QvrSceneTone(result.rgb); // QVR: above 1 in the eyes' float scene (vr_tonemap); rolled off straight into an eye's image\n"
"#ifndef QVR_PROBE_ANOFOG\n" // QVR: vr_gles_define's probe (C5f): no fog
"	float fog = exp2(abs(Fog.w) * -dot(in_pos, in_pos));\n"\
"	fog = clamp(fog, 0.0, 1.0);\n"
"	result.rgb = mix(Fog.rgb, result.rgb, fog);\n"
"#endif\n" // QVR: closes the Quake VR #if above
"	out_fragcolor = result;\n"
"#if MODE == " QS_STRINGIFY (ALIASSHADER_DITHER) " || MODE == " QS_STRINGIFY (ALIASSHADER_NOPERSP) "\n"
"	// Note: sign bit is used as overbright flag\n"
"	if (abs(Fog.w) > 0.)\n"
"	{\n"
"		out_fragcolor.rgb = sqrt(out_fragcolor.rgb);\n"
"		if (ScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * ScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0\n"
"		out_fragcolor.rgb *= out_fragcolor.rgb;\n"
"	}\n"
"#else\n"
"	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0\n"
"#endif\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Sprites
//
////////////////////////////////////////////////////////////////

static const char sprites_vertex_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(location=0) in vec3 in_pos;\n"
"layout(location=1) in vec2 in_uv;\n"
"\n"
"layout(location=0) out vec2 out_uv;\n"
"layout(location=1) out vec3 out_pos;\n"
"layout(location=2) out float out_depth; // QVR: the distance along the view (soft sprites)\n"
"\n"
"void main()\n"
"{\n"
"	gl_Position = ViewProj * vec4(in_pos, 1.0);\n"
"	out_pos = in_pos - EyePos;\n"
"	out_uv = in_uv;\n"
"	out_depth = gl_Position.w; // QVR\n"
"}\n";

////////////////////////////////////////////////////////////////

static const char sprites_fragment_shader[] =
FRAMEDATA_BUFFER
NOISE_FUNCTIONS
"\n"
"layout(binding=0) uniform sampler2D Tex;\n"
// QVR BEGIN: soft sprites (vr/vr_water.cpp's opaqueSceneDistances)
"layout(binding=1) uniform sampler2D SceneDistances; // QVR: soft sprites (vr/vr_water.cpp's opaqueSceneDistances)\n"
"layout(location=0) uniform vec4 Soft; // QVR: x the fade distance (0: none), y 1: soft (premultiplied, after the translucent pass: r_sprite.c)\n"
"layout(location=1) uniform vec4 RetroSprite; // QVR: retro textures (vr/vr_retro.h): x the set (0 none), yz the texture's Quake size\n"
QVR_RETRO_GLSL(QS_STRINGIFY (QVR_RETRO_LUT_UNIT_SPRITE)) // QVR: retro textures (vr/vr_retro.h)
// QVR END
"\n"
"layout(location=0) in vec2 in_uv;\n"
"layout(location=1) in vec3 in_pos;\n"
"layout(location=2) in float in_depth; // QVR\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
QVR_BEHIND_SHOWN_GATE // QVR: behind a teleporter shown in this view
"void main()\n"
"{\n"
// QVR BEGIN: retro textures
"	vec2 duvdx = dFdx(in_uv), duvdy = dFdy(in_uv); // QVR: retro textures\n"
"	vec3 dpdx = dFdx(in_pos), dpdy = dFdy(in_pos);\n"
"	if (RetroInfo.x > 0.0 && RetroSprite.x >= 0.5)\n"
"		RetroBegin(RetroSprite.x, RetroSprite.yz, duvdx, duvdy, dpdx, dpdy, normalize(cross(dpdx, dpdy)));\n"
"	vec4 result = Retro > 0 ? RetroSample(Tex, in_uv, duvdx, duvdy, true) : texture(Tex, in_uv);\n"
"	// QVR: hidden by the view through the gate (a see-through surface: no depth); after the derivatives and the\n"
"	// texture read, which a discard before them leaves undefined\n"
"	if (BehindShownGate(in_pos + EyePos))\n"
"		discard;\n"
// QVR END
"	if (result.a < 0.666)\n"
"		discard;\n"
"	result.rgb = ApplyFog(result.rgb, in_pos);\n"
"	out_fragcolor = result;\n"
"#if DITHER\n"
"	if (Fog.w > 0.)\n"
"	{\n"
"		out_fragcolor.rgb = sqrt(out_fragcolor.rgb);\n"
"		if (ScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * ScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0\n"
"		out_fragcolor.rgb *= out_fragcolor.rgb;\n"
"	}\n"
"#else\n"
"	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0\n"
"#endif\n"
QVR_SPRITES_FS_SOFT // QVR: soft sprites, fading out close in front of the scene
"}\n";

////////////////////////////////////////////////////////////////
//
// Particles
//
////////////////////////////////////////////////////////////////

static const char particles_vertex_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(location=0) in vec3 in_pos;\n"
"layout(location=1) in vec4 in_color;\n"
"\n"
"layout(location=0) out vec2 out_uv;\n"
"layout(location=1) out vec4 out_color;\n"
"layout(location=2) out vec3 out_pos;\n"
"\n"
"layout(location=0) uniform vec3 Params;\n"
"#define ProjScale	Params.xy\n"
"#define UVScale	Params.z\n"
"\n"
QVR_BEHIND_SHOWN_GATE // QVR: behind a teleporter shown in this view
"void main()\n"
"{\n"
"	// figure the current corner: (-1, -1), (-1, 1), (1, -1) or (1, 1)\n"
"	uvec2 flipsign = uvec2(gl_VertexID, gl_VertexID >> 1) << 31;\n"
"	vec2 corner = uintBitsToFloat(floatBitsToUint(-1.0) ^ flipsign);\n"
"\n"
"	// project the center of the particle\n"
"	gl_Position = ViewProj * vec4(in_pos, 1.0);\n"
"\n"
"	// hack a scale up to keep particles from disappearing\n"
"	float depthscale = max(1.0 + gl_Position.w * 0.004, 1.08);\n"
"\n"
"	// perform the billboarding\n"
"	gl_Position.xy += ProjScale * uintBitsToFloat(floatBitsToUint(vec2(depthscale)) ^ flipsign);\n"
"\n"
"	out_pos = in_pos - EyePos; // FIXME: use corner position\n"
"	out_uv = corner * UVScale;\n"
"	out_color = in_color;\n"
"#if OIT\n"
"	out_color.a *= 0.9;\n"
"#endif\n"
// QVR BEGIN: hidden by the view through a shown gate (a see-through surface: no depth): the whole particle, tested once
"	// QVR: hidden by the view through a shown gate (a see-through surface: no depth): the whole particle, tested once\n"
"	// a corner (in_pos is its centre at every corner: the fragments' test was the same for all), its quad outside the\n"
"	// clip volume; no discard in the fragment shader (its fwidth after one was undefined)\n"
"	if (BehindShownGate(in_pos))\n"
"		gl_Position = vec4(2.0, 2.0, 2.0, 1.0);\n"
// QVR END
"}\n";

////////////////////////////////////////////////////////////////

static const char particles_fragment_shader[] =
FRAMEDATA_BUFFER
NOISE_FUNCTIONS
"\n"
"layout(location=0) in vec2 in_uv;\n"
"layout(location=1) in vec4 in_color;\n"
"layout(location=2) in vec3 in_pos;\n"
"\n"
"layout(location=1) uniform float RetroParticles; // QVR: retro textures' Particles set (vr/vr_retro.h; 0 none)\n"
QVR_RETRO_GLSL(QS_STRINGIFY (QVR_RETRO_LUT_UNIT_SPRITE)) // QVR: retro textures (vr/vr_retro.h)
"\n"
OIT_OUTPUT (out_fragcolor)
"\n"
"void main()\n"
"{\n"
"	out_fragcolor = in_color; // (QVR: a particle behind a shown gate isn't drawn: its vertex shader)\n"
"	float radius = length(in_uv);\n"
// QVR BEGIN: retro textures: snapped, a square (as Quake drew them); its colour in
"	int rs = int(RetroParticles + 0.5); // QVR: retro textures: snapped, a square (as Quake drew them); its colour in\n"
"	if (rs > 0 && rs < 64 && RetroInfo.x > 0.0 && RetroSets[rs * 3 + 2].w < 0.5) // the palette, dithered by where it is\n"
"	{\n"
"		RetroP0 = RetroSets[rs * 3];\n"
"		RetroP1 = RetroSets[rs * 3 + 1];\n"
"		RetroFar = 0.0;\n"
"		if (RetroP0.w > 0.0)\n"
"			radius = max(abs(in_uv.x), abs(in_uv.y));\n"
"		vec3 at = (in_pos + EyePos) / max(RetroP0.x, 0.0625);\n"
"		out_fragcolor.rgb = RetroQuant(out_fragcolor.rgb, floor(at.xy + at.zz));\n"
"	}\n"
"	out_fragcolor.rgb = ApplyFog(out_fragcolor.rgb, in_pos);\n"
// QVR END
"	float pixel = fwidth(radius);\n"
"	out_fragcolor.a *= clamp((1. - radius) / pixel, 0., 1.);\n"
"#if DITHER\n"
"	if (Fog.w > 0.)\n"
"	{\n"
"		out_fragcolor.rgb = sqrt(out_fragcolor.rgb);\n"
"		if (ScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * ScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0\n"
"		out_fragcolor.rgb *= out_fragcolor.rgb;\n"
"	}\n"
"#else\n"
"	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0\n"
"#endif\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Debug 3D
//
////////////////////////////////////////////////////////////////

static const char debug3d_vertex_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(location=0) in vec3 in_pos;\n"
"layout(location=1) in vec4 in_color;\n"
"\n"
"layout(location=0) out vec4 out_color;\n"
"\n"
"void main()\n"
"{\n"
"	gl_Position = ViewProj * vec4(in_pos, 1.0);\n"
"	out_color = in_color;\n"
"}\n";

////////////////////////////////////////////////////////////////

static const char debug3d_fragment_shader[] =
"\n"
"layout(location=0) in vec4 in_color;\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
"void main()\n"
"{\n"
"	out_fragcolor = in_color;\n"
"}\n";

// QVR BEGIN: the ambient effects' cobwebs and flies (vr/vr_amb_webs.cpp, vr/vr_amb_flies.cpp; ambwebs)
// Vertices built on the CPU each frame (a web's small grid, a fly's speck): world position, a uv in the 256 x 64
// atlas, the light on it (rgb, 0.5: Quake's full light) and its alpha; blended, fogged, toned as the scene.
// burnall: a burning web's vertices carry the seconds since the fire's front passed them (in_fire; under 0: still to
// come, far under: nothing burns), and its threads burn as the grass's blades do (QvrFireClock, QvrFireLight): the
// front uneven by patch and by texel, each texel of thread catching at its own moment, bright as the fire's line
// crosses it and gone behind it, a few left as embers that fall and die out.
static const char ambwebs_vertex_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(location=0) in vec3 in_pos;\n"
"layout(location=1) in vec2 in_uv;\n"
"layout(location=2) in vec4 in_color;\n"
"layout(location=3) in float in_fire;\n"
"\n"
"layout(location=0) out vec2 out_uv;\n"
"layout(location=1) out vec4 out_color;\n"
"layout(location=2) out vec3 out_viewVec;\n"
"layout(location=3) out float out_fire;\n"
"\n"
"void main()\n"
"{\n"
"	out_uv = in_uv;\n"
"	out_color = in_color;\n"
"	out_fire = in_fire;\n"
"	out_viewVec = in_pos - EyePos;\n"
"	gl_Position = ViewProj * vec4(in_pos, 1.0);\n"
"}\n";

static const char ambwebs_fragment_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(binding=0) uniform sampler2D Tex;\n"
"\n"
"layout(location=0) uniform vec4 WebFire; // x: the fire's glow (vr_burnfx_glow), y: a thread's fire time (s), z: time (the flicker), w: 0\n"
"\n"
"layout(location=0) in vec2 in_uv;\n"
"layout(location=1) in vec4 in_color;\n"
"layout(location=2) in vec3 in_viewVec;\n"
"layout(location=3) in float in_fire;\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
QVR_HASH12_GLSL(WebHash)
"\n"
QVR_FIRE_CLOCK_GLSL
"\n"
QVR_FIRE_LIGHT_GLSL
"\n"
"void main()\n"
"{\n"
"	vec4 t = texture(Tex, in_uv);\n"
"	float a = t.a * in_color.a;\n"
"	vec3 lit = t.rgb * in_color.rgb * 2.0;\n"
"	if (in_fire > -1.0)\n"
"	{\n"
"		// (the front's unevenness small beside the grass's: a web is a hand or two across, and what the front leaves\n"
"		// behind for a moment hangs in the air)\n"
"		vec2 cell = floor(in_uv * vec2(textureSize(Tex, 0)));\n"
"		float f1 = WebHash(cell + vec2(13.1, 57.9));\n"
"		float f2 = WebHash(cell + vec2(91.7, 3.3));\n"
"		float since = in_fire - 0.07 * WebHash(floor(cell / 3.0) + vec2(41.3, 7.7)) - 0.04 * f2;\n"
"		if (since > 0.0)\n"
"		{\n"
"			vec2 fire = QvrFireClock(min(since / WebFire.y, 1.0), f1);\n"
"			// (a texel of thread is all edge: the line crosses it early in its burn, and it is gone behind the line\n"
"			// but for the embers)\n"
"			float above = (fire.x - 0.12) * 1.4;\n"
"			float flick = 0.7 + 0.3 * sin(WebFire.z * 23.0 + f1 * 41.0 + cell.y * 2.3);\n"
"			// (a thread a texel wide: its fire half again as bright, to be seen against a lit web)\n"
"			vec3 glow = QvrFireLight(above, 0.0, fire, f1, f2, flick, WebFire.x * 1.6);\n"
"			float thread = smoothstep(0.02, 0.3, t.a) * in_color.a / max(in_color.a, 0.35);\n"
"			float left = (1.0 - smoothstep(0.2, 0.65, fire.x)) * step(0.0001, fire.y);\n"
"			float ga = thread * clamp(max(glow.r, glow.g), 0.0, 1.0);\n"
"			float la = a * left;\n"
"			a = max(la, ga);\n"
"			lit = (lit * (1.0 - 0.7 * smoothstep(0.0, 0.2, fire.x)) * la + glow * thread) / max(a, 0.001);\n"
"		}\n"
"	}\n"
"	if (a < 0.004)\n"
"		discard;\n"
"	vec3 c = ApplyFog(lit, in_viewVec);\n"
"	out_fragcolor = vec4(QvrSceneTone(c), a);\n"
"}\n";
// QVR END

// QVR BEGIN: letters cut into signs (vr/vr_carvedtext.cpp): their squares on the surface, multiplying what is drawn there
static const char carvedtext_vertex_shader[] =
FRAMEDATA_BUFFER
"\n"
CARVEDTEXT_UBO
"\n"
CARVEDTEXT_VERTEX_MAIN;

static const char carvedtext_fragment_shader[] =
FRAMEDATA_BUFFER
"\n"
"#define CARVE_SPREAD 12.0 // vr_carvedtext.cpp's spread * grain\n"
"#define CARVE_LOW -11.5 // ... its margin * grain, half a texel in\n"
"#define CARVE_HIGH 59.5\n"
CARVEDTEXT_UBO
"\n"
CARVEDTEXT_FRAGMENT_MAIN;
// QVR END

// QVR BEGIN: procedural 3D grass (vr/vr_grass.cpp)
////////////////////////////////////////////////////////////////
//
// QVR: Procedural 3D Grass (vr/vr_grass.cpp)
//
////////////////////////////////////////////////////////////////

// The grass's uniform block (vr_grass.cpp GrassUbo), in both stages.
#define GRASS_UBO \
"layout(std140, binding=2) uniform GrassUBO\n" \
"{\n" \
"	vec4 GrassParams0; // x: time, y: windStrength, z: maxDist, w: heightScale\n" \
"	vec4 GrassParams1; // x: fadeStart, y: segments, z: the cut map's span (grasscut: the tallest blade, units), w: 0\n" \
"	vec4 GrassParams2; // x: numDlights, y: interactOn, z: bend strength, w: lean scale\n" \
"	vec4 GrassParams3; // x: gust speed, y: texel size, z: most bend (radians), w: 0\n" \
"	vec4 GrassLook0;   // x: desaturation, y: brightness, z: tip brightness, w: root brightness\n" \
"	vec4 GrassLook1;   // x: floor colour mix, y: mottling, z: dark specks, w: contact shading (grassshade)\n" \
"	vec4 GrassThin;    // the far grass: x: thins past this (units), y: how fast (a power), z: the blades left at most this much wider, w: 0\n" \
"	vec4 GrassParams4; // x: crushed blade's angle (radians, 0 off), y: the bend's share at the root, z: a burning blade's glow (vr_burnfx_glow), w: 0\n" \
"	vec4 GrassMap0;    // the bend map (vr_grassbend.cpp): x: texel size (units), y: texels across, zw: the window's centre cell\n" \
"	vec4 GrassMap1;    // x, y: its bends fade out between these distances from its centre, z: spring, w: 1 shows it (Debug)\n" \
"	vec4 GrassBurn0;   // the burn map (vr_grassburn.cpp): x: units its texture spans, y: 1 live (2 shown, Debug), zw: the window's first chunk\n" \
"	vec4 GrassBurn1;   // x: a burnt blade's height share, y: darkness, z: lean (radians), w: stillness (wind and bending taken away)\n" \
"	vec4 GrassDlightPosRad[16];\n" \
"	vec4 GrassDlightColor[16];  // rgb: its colour, w: the share its shadow lets through (fading; 0 a full shadow)\n" \
"	vec4 GrassDlightSpot[16];   // a spot light's cone as the world's (gpulight_t spot: SpotCone); zero: a point light\n" \
"	vec4 GrassDlightShadow[16]; // its shadow map's tile in ShadowAtlas: xy origin, z size (0: none), w a spot's spread (0: six faces)\n" \
"	vec4 GrassLightStyles[" QS_STRINGIFY (MAX_LIGHTSTYLES) " / 4]; // grassshade: the light styles' levels now (1: 'm'), 4 a vec4\n" \
"};\n"

// The far grass (vr_grass.cpp, "Far grass"): a blade's size at `dist` (0: not there), from its rank (0..1, in its seed:
// seedWithRank): past GrassThin.x fewer and fewer ranks stand, each blade shrinking into the ground at its own
// distance, always the same one; `wide`: how much wider the ones left are, to cover the ground as the near ones do. The
// last of them end one by one too, over the outer fifth of the reach.
#define GRASS_THIN_GLSL \
"float GrassSize(float seed, float dist, out float wide)\n" \
"{\n" \
"	float rank = fract(seed * 1024.0);\n" \
"	float share = pow(GrassThin.x / max(dist, 1.0), GrassThin.y);\n" \
"	wide = clamp(1.175 / max(share, 0.001), 1.0, GrassThin.z);\n" \
"	float maxDist = GrassParams0.z;\n" \
"	float fadeStart = GrassParams1.x;\n" \
"	float end = mix(fadeStart, maxDist, 0.4 + 0.6 * fract(seed * 37.31));\n" \
"	return smoothstep(0.0, 0.35, share / max(rank, 0.0001) - 1.0) * (1.0 - smoothstep(end - 0.4 * (maxDist - fadeStart), end, dist));\n" \
"}\n"

static const char grass_vertex_shader[] =
FRAMEDATA_BUFFER
QVR_RAINMAP_GLSL
QVR_FLASH_OPEN_GLSL
QVR_WIND_GLSL
"\n"
GRASS_UBO
"\n"
"// the blades (vr_grass.cpp GrassInstance), instanced vertex attributes (GLES 3.0 safe); the blade's shape by vertex\n"
"layout(location=0) in vec4 in_posHeight;  // xyz: root world pos, w: base blade height\n"
"layout(location=1) in vec4 in_normYaw;    // xyz: floor normal, w: yaw (radians; forward splays out of the tuft)\n"
"layout(location=2) in vec4 in_lightWidth; // rgb: the floor's lightmap, a: +half width (land) or -half width (underwater)\n"
"layout(location=3) in vec4 in_floorSeed;  // rgb: the floor's colour under the tuft, a: the blade's seed [0, 1)\n"
"layout(location=4) in vec4 in_lightStyles; // grassshade: up to 4 light styles, each style * 256 + its share of the light (0-255)\n"
"#ifdef GRASS_SHADOW\n"
"// grassshade: the blades near you into the flashlight's shadow tile (depth only: vr_grass.cpp drawShadow)\n"
"layout(location=0) uniform mat4 GrassShadowViewProj; // the tile's view-projection (vr_lighting.cpp viewProj)\n"
"layout(location=4) uniform vec4 GrassShadowReach;    // xyz: where the reach is from (you), w: its radius (units)\n"
"#endif\n"
"\n"
"// grassshade: the floor's light under the tuft at its light styles' levels now (as the world's lightmap); no styles:\n"
"// the light as it is (a marker's), a style left out (past the table) at its level 1\n"
QVR_STYLED_LIGHT_GLSL(GrassStyledLight, in_lightStyles, GrassLightStyles, 0.06)
"\n"
GRASS_THIN_GLSL
"\n"
"layout(location=0) out vec3 out_color;\n"
"layout(location=1) out vec3 out_viewVec;\n"
"layout(location=2) out vec4 out_blade; // x: across (units), y: along (units), z: its length, w: its seed\n"
"layout(location=3) out vec4 out_fire;  // grassfire: x: the blade's burn 0..1, y: its embers 1..0, z: the glow (0: not alight), w: across, -1..1\n"
"\n"
"// The bend map (vr_grassbend.cpp), a texel a cell: x the push (snorm16 x2, times 8), y the crush and the bottom's\n"
"// height (snorm16 x2, the height times 8192), z when written (float bits; 0 nothing), w its spring-back time and\n"
"// the push's vertical reach (half x2)\n"
"layout(binding=0) uniform usampler2D GrassBendMap;\n"
"// The burn map (vr_grassburn.cpp): RGBA8 (r the burn, g grasscut's cut, b alight: 1 as it catches to 0), a texel a cell of 8 units, a 256-unit chunk a\n"
"// 32x32 tile at its key mod 32\n"
"layout(binding=1) uniform sampler2D GrassBurnMap;\n"
"\n"
"float GrassLuma(vec3 c)\n"
"{\n"
"	return dot(c, vec3(0.299, 0.587, 0.114));\n"
"}\n"
"\n"
QVR_FIRE_CLOCK_GLSL
"\n"
"// The dynamic lights' shadow maps (vr_lighting.cpp; the world's ShadowAtlas, unit 4)\n"
"layout(binding=4) uniform sampler2DShadow ShadowAtlas;\n"
"\n"
"// How much of dynamic light i reaches pos (n: the floor's normal, the receiver's offset), 0..1: its shadow map read as\n"
"// the world reads it (vr_glsl_lighting.h: SpotShadowAt for a spot's one tile, ShadowOffset + ShadowFace for six faces),\n"
"// a 2x2 filter; let through by its fading share as LightShadow\n"
"float GrassShadow(int i, vec3 pos, vec3 n)\n"
"{\n"
"	vec4 sh = GrassDlightShadow[i];\n"
"	float size = sh.z;\n"
"	vec3 d = pos - GrassDlightPosRad[i].xyz;\n"
"	float k = 1.0 - 8.0 / size; // (SHADOW_BORDER 4, SHADOW_NEAR 1)\n"
"	float grazing = 1.0 - clamp(dot(n, -d) / max(length(d), 1e-3), 0.0, 1.0);\n"
"	vec2 texel;\n"
"	float z;\n"
"	if (sh.w > 0.0)\n"
"	{\n"
"		vec3 fwd = normalize(GrassDlightSpot[i].xyz);\n"
"		vec3 right = normalize(cross(fwd, abs(fwd.z) < 0.9 ? vec3(0., 0., 1.) : vec3(1., 0., 0.)));\n"
"		vec3 up = cross(right, fwd);\n"
"		d += n * (2.0 * max(dot(d, fwd), 1.0) * sh.w / max(size - 8.0, 1.0)) * ShadowBias * (1.0 + grazing);\n"
"		z = max(dot(d, fwd), 1.0);\n"
"		vec2 st = clamp(vec2(dot(d, right), dot(d, up)) / (z * sh.w), -1.0, 1.0);\n"
"		texel = sh.xy + (st * (0.5 * k) + 0.5) * size;\n"
"	}\n"
"	else\n"
"	{\n"
"		vec3 a = abs(d);\n"
"		d += n * (2.0 * max(a.x, max(a.y, a.z)) / max(size - 8.0, 1.0)) * ShadowBias * (1.0 + grazing);\n"
"		a = abs(d);\n"
"		bool bx = a.x >= a.y && a.x >= a.z, by = !bx && a.y >= a.z;\n"
"		z = max(bx ? a.x : by ? a.y : a.z, 1.0);\n"
"		bool neg = (bx ? d.x : by ? d.y : d.z) <= 0.;\n"
"		vec2 st = bx ? vec2(d.y, d.z) : by ? vec2(d.x, d.z) : vec2(d.y, d.x);\n"
"		st.x = (bx != neg) ? -st.x : st.x;\n"
"		float cell = (bx ? 0. : by ? 2. : 4.) + (neg ? 1. : 0.);\n"
"		vec2 org = vec2(cell < 3. ? cell : cell - 3., cell < 3. ? 0. : 1.);\n"
"		texel = sh.xy + org * size + (st / z * (0.5 * k) + 0.5) * size;\n"
"	}\n"
"	float ref = 1.0 / z * (1.0 + 0.002 * ShadowBias);\n"
"	vec2 inv = 1.0 / vec2(textureSize(ShadowAtlas, 0));\n"
"	float lit = 0.25 * (texture(ShadowAtlas, vec3((texel + vec2(-0.5, -0.5)) * inv, ref)) + texture(ShadowAtlas, vec3((texel + vec2(0.5, -0.5)) * inv, ref))\n"
"		+ texture(ShadowAtlas, vec3((texel + vec2(-0.5, 0.5)) * inv, ref)) + texture(ShadowAtlas, vec3((texel + vec2(0.5, 0.5)) * inv, ref)));\n"
"	return mix(lit, 1.0, GrassDlightColor[i].w);\n"
"}\n"
"\n"
"// A bend map texel's decay (vr_grassbend.cpp decay): 1 when written and held 0.15 s (HOLD), easing out over dur,\n"
"// swinging past upright\n"
"float GrassDecay(float ageWritten, float dur, float spring)\n"
"{\n"
"	float age = ageWritten - 0.15;\n"
"	if (age <= 0.0)\n"
"		return 1.0;\n"
"	if (age >= dur)\n"
"		return 0.0;\n"
"	float f = age / dur;\n"
"	float rem = 1.0 - f;\n"
"	return rem * rem * (1.0 + 2.0 * f) * (1.0 - spring + spring * cos(f * 9.42477796));\n"
"}\n"
"\n"
"void main()\n"
"{\n"
"	vec3 rootPos = in_posHeight.xyz;\n"
"	vec3 surfNorm = normalize(in_normYaw.xyz);\n"
"	float yaw = in_normYaw.w;\n"
"	bool underwater = (in_lightWidth.a < 0.0);\n"
"	float baseWidth = abs(in_lightWidth.a);\n"
"	float seed = in_floorSeed.a;\n"
"	// grasscut: a clipping falling or lying (vr_grasscut.cpp, its seed + 2): its own length and axis (in_normYaw), no\n"
"	// wind, lean, bending, burn or cut\n"
"	bool clip = (seed >= 2.0);\n"
"	seed = fract(seed);\n"
"\n"
"	float time = GrassParams0.x;\n"
"	float windStrength = GrassParams0.y;\n"
"	float maxDist = GrassParams0.z;\n"
"	float heightScale = GrassParams0.w;\n"
"	int segments = int(GrassParams1.y + 0.5);\n"
"	int numDlights = int(GrassParams2.x + 0.5);\n"
"	bool interactOn = (GrassParams2.y > 0.5);\n"
"	float bendStrength = GrassParams2.z;\n"
"	float leanScale = GrassParams2.w;\n"
"	float tg = time * GrassParams3.x; // (the gusts' time)\n"
"	float maxBend = GrassParams3.z;\n"
"\n"
"#ifdef GRASS_SHADOW\n"
"	float dist = length(rootPos - GrassShadowReach.xyz); // (you: no eye's frame data in a shadow pass)\n"
"#else\n"
"	float dist = length(rootPos - EyePos);\n"
"#endif\n"
"	float wide;\n"
"	float distFade = GrassSize(seed, dist, wide);\n"
"	if (clip)\n"
"	{\n"
"		wide = 1.0;\n"
"		distFade = 1.0 - smoothstep(GrassParams1.x, maxDist, dist);\n"
"	}\n"
"	if (distFade <= 0.001)\n"
"	{\n"
"		gl_Position = vec4(2.0, 2.0, 2.0, 1.0);\n"
"		out_color = vec3(0.0);\n"
"		out_viewVec = vec3(0.0);\n"
"		out_blade = vec4(0.0);\n"
"		out_fire = vec4(0.0);\n"
"		return;\n"
"	}\n"
"#ifdef GRASS_SHADOW\n"
"	// (a blade past the reach left out: past the clip volume, its triangles culled)\n"
"	vec3 fromReach = rootPos - GrassShadowReach.xyz;\n"
"	if (dot(fromReach, fromReach) > GrassShadowReach.w * GrassShadowReach.w)\n"
"	{\n"
"		gl_Position = vec4(2.0, 2.0, 2.0, 1.0);\n"
"		return;\n"
"	}\n"
"#endif\n"
"\n"
"	int numVerts = segments * 2 + 1;\n"
"	bool isTip = (gl_VertexID >= numVerts - 1);\n"
"	int row = isTip ? segments : (gl_VertexID >> 1);\n"
"	float t = float(row) / float(segments);\n"
"	float side = isTip ? 0.0 : ((gl_VertexID & 1) == 0 ? -1.0 : 1.0);\n"
"\n"
"	// Burnt (vr_grassburn.cpp): the burn under the root, if its chunk is in the map's window (filtered: a soft edge);\n"
"	// a burnt blade is shorter, pressed down, barely moved by wind or bending, scorched then charred\n"
"	// grasscut: the cut under the root, in the same texel (g): the stub's height over the floor (uncut reads as the\n"
"	// tallest blade: a cut's edge slopes up to its neighbours over a cell)\n"
"	float burn = 0.0;\n"
"	float cutH = 1.0e4;\n"
"	// grassfire: the fire on this blade. The map's blue is its cell's fire (1 waiting for the front to reach it, falling\n"
"	// to 0 over the cell's burn), its alpha 1 on a cell alight: blue / alpha is the fire among the alight cells only (a\n"
"	// blade at a burn's rim waits with them, not half burnt at once). Each blade then catches and burns down at its\n"
"	// own moment within its cell's time (fireQ 0..1), and its embers die after it (fireE 1..0).\n"
"	float fireQ = 0.0;\n"
"	float fireE = 0.0;\n"
"	float fireOn = 0.0; // (how much of it is in alight cells)\n"
"	if (GrassBurn0.y > 0.5 && !underwater && !clip)\n"
"	{\n"
"		vec2 ch = floor(rootPos.xy / 256.0) - GrassBurn0.zw;\n"
"		if (ch.x >= 0.0 && ch.y >= 0.0 && ch.x < 32.0 && ch.y < 32.0)\n"
"		{\n"
"			vec4 bc = textureLod(GrassBurnMap, rootPos.xy / GrassBurn0.x, 0.0);\n"
"			burn = bc.r;\n"
"			if (bc.g > 0.002)\n"
"				cutH = GrassParams1.z * (1.0 - bc.g);\n"
"			if (bc.a > 0.004)\n"
"			{\n"
"				vec2 fire = QvrFireClock(1.0 - clamp(bc.b / bc.a, 0.0, 1.0), seed); // (burnall: the moss's and the webs' too)\n"
"				fireQ = fire.x;\n"
"				fireE = fire.y;\n"
"				fireOn = min(bc.a, burn);\n"
"			}\n"
"		}\n"
"	}\n"
"	// (as the moss's strands) the fire takes a blade from its tip down: the blade shortens, leans and stills as the\n"
"	// fire leaves it (burnNow: the burn less what the alight cells have yet to burn)\n"
"	float burnNow = burn - fireOn * (1.0 - fireQ);\n"
"	float still = 1.0 - burnNow * GrassBurn1.w;\n"
"	windStrength *= clip ? 0.0 : still;\n"
"\n"
"	float fullH = clip ? in_posHeight.w * distFade\n"
"	                   : in_posHeight.w * heightScale * distFade * (1.0 - burnNow * (1.0 - GrassBurn1.x));\n"
"	float H = min(fullH, cutH * distFade);\n"
"	// a leaf's outline: widest a little above the root, tapering to a point; a cut one its own outline up to the cut\n"
"	float tw = t * H / max(fullH, 0.001);\n"
"	float W = baseWidth * wide * (1.0 - pow(tw, 1.8)) * (0.8 + 0.4 * tw) * (0.5 + 0.5 * distFade);\n"
"\n"
"	// Blade local basis anchored to floor normal\n"
"	float cy = cos(yaw);\n"
"	float sy = sin(yaw);\n"
"	vec3 rawRight = vec3(cy, sy, 0.0);\n"
"	vec3 bladeRight = normalize(rawRight - surfNorm * dot(rawRight, surfNorm));\n"
"	vec3 bladeFwd = normalize(cross(surfNorm, bladeRight));\n"
"\n"
"	// Its own lean (leanXY): splayed out of its tuft (forward), a few drooping, then wind or current, curving toward\n"
"	// the tip; things pushing it (pushXY) tilt it from the root; something on it (crush) lays it nearly flat\n"
"	float lr = fract(seed * 13.73);\n"
"	vec2 bendXY = clip ? vec2(0.0) : bladeFwd.xy * (leanScale * (underwater ? 0.5 : 1.0) * (0.35 + 1.5 * lr * sqrt(lr)));\n"
"	vec2 rawPush = vec2(0.0);\n"
"	vec2 pushXY = vec2(0.0);\n"
"	float crushOn = 0.0;   // (the most crush on it, 0..1)\n"
"	float crushBack = 0.0; // (springing back past upright: the most, <= 0)\n"
"	if (windStrength > 0.001)\n"
"	{\n"
"		if (underwater)\n"
"		{\n"
"			float ph1 = rootPos.x * 0.025 + rootPos.y * 0.018 + tg * 1.15;\n"
"			float ph2 = rootPos.x * 0.015 - rootPos.y * 0.028 + tg * 0.85;\n"
"			bendXY += vec2(sin(ph1), cos(ph2)) * (0.42 * windStrength);\n"
"		}\n"
"		else\n"
"		{\n"
"			float gust = sin(rootPos.x * 0.028 + rootPos.y * 0.019 + tg * 2.0) * 0.55\n"
"			           + sin(rootPos.x * 0.075 - rootPos.y * 0.062 + tg * 3.7) * 0.25;\n"
"			float flutter = sin(rootPos.x * 0.17 + rootPos.y * 0.13 + tg * 5.3) * 0.10;\n"
"			vec2 windDir = GrassParams3.w == 0.0 ? normalize(vec2(0.82, 0.57)) : vec2(cos(GrassParams3.w - 10.0), sin(GrassParams3.w - 10.0));\n"
"			vec2 perpDir = vec2(-windDir.y, windDir.x);\n"
"			bendXY += (windDir * (0.20 + 0.30 * gust) + perpDir * flutter) * windStrength;\n"
"		}\n"
"	}\n"
"	// The map's gusts (vr_wind.hpp): bent over the way they blow, shivering\n"
"	if (Wind[2].z > 0.0 && !underwater && !clip)\n"
"	{\n"
"		vec2 g = QvrGust(rootPos.xy, 0.0) * (Wind[2].z * still);\n"
"		bendXY += g * (1.0 + 0.20 * sin(tg * 9.0 + seed * 6.2831853 + rootPos.x * 0.05))\n"
"		        + vec2(-g.y, g.x) * (0.22 * sin(tg * 7.0 + seed * 17.0 + rootPos.y * 0.06));\n"
"	}\n"
"\n"
"	// Interactive bending (vr_grassbend.cpp): the bend map's texel under the root (you, monsters, props, ragdolls,\n"
"	// shots and blasts splatted into it each frame; what they left springing back by its age), if the root's cell is\n"
"	// in its window; fading out toward the window's edge\n"
"	if (interactOn && !clip)\n"
"	{\n"
"		vec2 cell = floor(rootPos.xy / GrassMap0.x);\n"
"		vec2 off = cell - GrassMap0.zw;\n"
"		float halfCells = GrassMap0.y * 0.5 - 1.0;\n"
"		if (abs(off.x) < halfCells && abs(off.y) < halfCells)\n"
"		{\n"
"			int cells = int(GrassMap0.y + 0.5);\n"
"			ivec2 tc = (ivec2(cell) + 65536) & (cells - 1);\n"
"			uvec4 m = texelFetch(GrassBendMap, tc, 0);\n"
"			vec2 dr = unpackHalf2x16(m.w);\n"
"			float age = time - uintBitsToFloat(m.z);\n"
"			if (m.z != 0u && age >= 0.0 && age < dr.x + 0.15)\n"
"			{\n"
"				vec2 cz = unpackSnorm2x16(m.y);\n"
"				float up = rootPos.z - cz.y * 8192.0; // (the root over the bottom of what did it)\n"
"				float reach = max(abs(dr.y), 8.0);\n"
"				// Negative reach marks a hand or prop. Only the blades it actually grazes move.\n"
"				bool tips = dr.y < 0.0 && up <= 0.0;\n"
"				float limit = tips ? H : reach * (up > 0.0 ? 1.1 : 1.6);\n"
"				if (abs(up) < limit)\n"
"				{\n"
"					vec2 mapMid = (GrassMap0.zw + 0.5) * GrassMap0.x;\n"
"					float k = GrassDecay(age, dr.x, GrassMap1.z)\n"
"					        * (1.0 - smoothstep(GrassMap1.x, GrassMap1.y, length(rootPos.xy - mapMid)));\n"
"					k *= 1.0 - smoothstep(tips ? H * 0.65 : (up > 0.0 ? 0.8 * reach : 1.15 * reach), limit, abs(up));\n"
"					rawPush = unpackSnorm2x16(m.x);\n"
"					pushXY = rawPush * (8.0 * k * bendStrength);\n"
"					float onTop = 1.0 - smoothstep(H * 0.5, H, -up);\n"
"					float c = cz.x * k * onTop;\n"
"					crushOn = max(c, 0.0);\n"
"					crushBack = min(c, 0.0);\n"
"				}\n"
"			}\n"
"		}\n"
"	}\n"
"\n"
"	pushXY *= still;\n"
"	crushOn *= still;\n"
"	crushBack *= still;\n"
"	bendXY += bladeFwd.xy * (burnNow * GrassBurn1.z); // (burnt: pressed down, out of its tuft)\n"
"\n"
"	// The spine (vr_grass.cpp bladeSpine): equal segments, the one at s (its middle: 0 root, 1 tip) tilted by its lean\n"
"	// times s^1.4 (curving to the tip) plus its push times (root share + the rest times s) (leaning over from the root,\n"
"	// curving on up); crushed, toward a line crushAng off upright, splayed out of its tuft. Each at most the most bend\n"
"	// and never past 88 degrees (never into the floor); its length kept.\n"
"	float crushAng = GrassParams4.x;\n"
"	float rootShare = GrassParams4.y;\n"
"	float kOn = (crushAng > 0.0) ? clamp(crushOn, 0.0, 1.0) : 0.0;\n"
"	float kBack = (crushAng > 0.0) ? crushBack : 0.0;\n"
"	// Flatten along the push, keeping the tuft's own splay where pushes cancel.\n"
"	vec2 crushXY = bladeFwd.xy * crushAng;\n"
"	if (kOn > 0.0 || kBack < 0.0)\n"
"	{\n"
"		// Keep the stroke direction even on a weak return. kBack supplies the sign below.\n"
"		vec2 comb = kBack < 0.0 ? rawPush * (8.0 * bendStrength) : pushXY;\n"
"		float p = length(comb);\n"
"		crushXY = mix(crushXY, comb * (crushAng / max(p, 0.001)), smoothstep(0.0, 0.32, p));\n"
"	}\n"
"	float cap = min(max(maxBend, crushAng * kOn), 1.536);\n"
"	float segLen = H / float(segments);\n"
"	vec3 spine = vec3(0.0);\n"
"	for (int k = 0; k < 8; k++)\n"
"	{\n"
"		if (k >= row)\n"
"			break;\n"
"		float s = (float(k) + 0.5) / float(segments);\n"
"		float pushShare = rootShare + (1.0 - rootShare) * s;\n"
"		vec2 tilt = bendXY * pow(s, 1.4) + pushXY * pushShare;\n"
"		tilt = mix(tilt, crushXY, kOn) + crushXY * (kBack * pushShare);\n"
"		float tLen = length(tilt);\n"
"		vec3 bDir = (tLen > 0.0001) ? vec3(tilt / tLen, 0.0) : bladeFwd;\n"
"		bDir = bDir - surfNorm * dot(bDir, surfNorm);\n"
"		bDir = (dot(bDir, bDir) > 0.000001) ? normalize(bDir) : bladeFwd;\n"
"		float ang = min(tLen, cap);\n"
"		spine += (surfNorm * cos(ang) + bDir * sin(ang)) * segLen;\n"
"	}\n"
"	vec3 worldPos = rootPos + spine + bladeRight * (side * W);\n"
"#ifdef GRASS_SHADOW\n"
"	gl_Position = GrassShadowViewProj * vec4(worldPos, 1.0);\n"
"	return;\n"
"#endif\n"
"\n"
"	// Colour: an olive, khaki or dead-straw blade (the floor's own colour mixed in), washed out, lit by the floor's light;\n"
"	// the fragment shader adds the dark root, lighter tip and the blocky mottled texels\n"
"	float ps = fract(seed * 7.31);\n"
"	vec3 pal;\n"
"	if (underwater)\n"
"		pal = mix(vec3(0.10, 0.16, 0.11), vec3(0.19, 0.25, 0.15), ps);\n"
"	else if (ps < 0.18)\n"
"		pal = vec3(0.15, 0.16, 0.08); // dark olive\n"
"	else if (ps < 0.45)\n"
"		pal = vec3(0.20, 0.21, 0.10); // olive\n"
"	else if (ps < 0.72)\n"
"		pal = vec3(0.25, 0.24, 0.12); // khaki\n"
"	else if (ps < 0.90)\n"
"		pal = vec3(0.30, 0.28, 0.14); // pale khaki\n"
"	else\n"
"		pal = vec3(0.36, 0.32, 0.17); // dead straw\n"
"	// (as bright as the floor's own texel under the tuft, times the palette's step: never a lit lawn on a dark floor)\n"
"	vec3 floorCol = in_floorSeed.rgb;\n"
"	float floorL = clamp(GrassLuma(floorCol), 0.05, 0.40);\n"
"	pal *= floorL / 0.22;\n"
"	vec3 floorAtPal = floorCol * (GrassLuma(pal) / max(GrassLuma(floorCol), 0.02));\n"
"	vec3 alb = mix(pal, floorAtPal, GrassLook1.x);\n"
"	alb = mix(alb, vec3(GrassLuma(alb)), GrassLook0.x) * GrassLook0.y;\n"
"	// (the farthest grass toward the ground's own colour: its end is no line)\n"
"	if (!clip)\n"
"		alb = mix(alb, floorCol, smoothstep(0.6, 1.0, dist / maxDist));\n"
"	// Burnt: scorched brown, then charred black (a little each its own)\n"
"	if (burn > 0.0)\n"
"	{\n"
"		vec3 scorched = vec3(0.17, 0.11, 0.05) * (floorL / 0.22) * GrassLook0.y;\n"
"		// (charred above the fire first: its front goes from the tip, 1, down past the root)\n"
"		float front = 1.05 - 1.3 * fireQ;\n"
"		float burnAlb = burn - fireOn * (1.0 - max(fireQ, smoothstep(front, front + 0.2, t)));\n"
"		alb = mix(alb, scorched, smoothstep(0.0, 0.5, burnAlb) * GrassBurn1.y);\n"
"		alb = mix(alb, vec3(0.03, 0.026, 0.022) * (0.7 + 0.6 * ps), smoothstep(0.45, 1.0, burnAlb) * GrassBurn1.y);\n"
"	}\n"
"\n"
"	// Facet contrast across the blade's width + baked lightmap + live dynamic lights, each within its spot cone (the\n"
"	// flashlight's: the world's SpotCone; 1 for a point light) and its shadow map, as the world and models are lit\n"
"	float sideShade = 0.92 + 0.10 * side;\n"
"	vec3 light = GrassStyledLight(in_lightWidth.rgb);\n"
"	for (int i = 0; i < numDlights; i++)\n"
"	{\n"
"		vec4 dl = GrassDlightPosRad[i];\n"
"		vec3 tl = dl.xyz - worldPos;\n"
"		float d = length(tl);\n"
"		if (d < dl.w)\n"
"		{\n"
"			float atten = 1.0 - d / dl.w;\n"
"			vec4 sp = GrassDlightSpot[i];\n"
"			float lit = 1.0 - smoothstep(0.0, 1.0, sp.w + dot(sp.xyz, tl / max(d, 1e-3)));\n"
"			if (lit > 0.0 && GrassDlightShadow[i].z > 0.0)\n"
"				lit *= GrassShadow(i, worldPos, surfNorm);\n"
"			light += GrassDlightColor[i].rgb * (atten * atten * 1.15 * lit);\n"
"		}\n"
"	}\n"
"\n"
QVR_FLASH_PLANT("worldPos + vec3(0.0, 0.0, 2.0)") // QVR: lightning on it
"	out_color = alb * light * sideShade;\n"
"	// grassshade: contact shading (GrassLook1.w, vr_grass_contact): the base darker, down among the other blades\n"
"	out_color *= 1.0 - GrassLook1.w * 0.4 * (1.0 - t) * (1.0 - t);\n"
"	// grassfire: alight (the fragment shader draws the fire: its line, the glowing edges and tip, the embers left)\n"
"	out_fire = (fireQ > 0.0 && fireE > 0.0) ? vec4(fireQ, fireE, min(fireOn * 2.0, 1.0) * GrassParams4.z, side) : vec4(0.0);\n"
"	// Debug > Grass > Show the Bend Map: the blades dimmed, red the crush, green the push, blue springing back\n"
"	if (GrassMap1.w > 0.5)\n"
"		out_color = out_color * 0.3 + vec3(clamp(crushOn, 0.0, 1.0), clamp(length(pushXY) / 1.5, 0.0, 1.0), clamp(-crushBack * 4.0, 0.0, 1.0));\n"
"	// Debug > Grass > Show the Burn Map: the blades dimmed, orange the burn, blue the cuts\n"
"	if (GrassBurn0.y > 1.5)\n"
"		out_color = out_color * 0.3 + vec3(burn, burn * 0.45, cutH < 1.0e3 ? 0.8 : 0.0);\n"
"	out_blade = vec4(side * W, t * H, H, seed);\n"
"	out_viewVec = worldPos - EyePos;\n"
"	gl_Position = ViewProj * vec4(worldPos, 1.0);\n"
"}\n";

// grassshade: contact shading (vr_grass_contact, a cheap fake beside the flashlight's grass shadows): a soft dark disc
// on the floor round each land blade's root, multiplied over the floor; the discs overlap, so dense grass darkens the
// floor more. vr_grass.cpp drawContact (GLS_BLEND_MULTIPLY, no depth write), the blades' own instanced attributes.
static const char grass_contact_vertex_shader[] =
FRAMEDATA_BUFFER
"\n"
GRASS_UBO
"\n"
"layout(location=0) in vec4 in_posHeight;\n"
"layout(location=1) in vec4 in_normYaw;\n"
"layout(location=2) in vec4 in_lightWidth;\n"
"layout(location=3) in vec4 in_floorSeed;\n"
"\n"
GRASS_THIN_GLSL
"\n"
"layout(location=0) out vec3 out_disc; // xy: across the disc (-1..1), z: its darkness\n"
"\n"
"void main()\n"
"{\n"
"	vec3 root = in_posHeight.xyz;\n"
"	float dist = length(root - EyePos);\n"
"	float wide;\n"
"	float fade = GrassSize(in_floorSeed.a, dist, wide);\n"
"	if (in_lightWidth.a < 0.0 || fade <= 0.001 || GrassLook1.w <= 0.0)\n"
"	{\n"
"		gl_Position = vec4(2.0, 2.0, 2.0, 1.0); // (under water, too far, off: none)\n"
"		out_disc = vec3(0.0);\n"
"		return;\n"
"	}\n"
"	vec3 n = normalize(in_normYaw.xyz);\n"
"	vec3 u = normalize(cross(n, abs(n.z) < 0.9 ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0)));\n"
"	vec3 v = cross(n, u);\n"
"	vec2 c = vec2((gl_VertexID & 1) == 0 ? -1.0 : 1.0, (gl_VertexID & 2) == 0 ? -1.0 : 1.0);\n"
"	float r = clamp(in_posHeight.w * GrassParams0.w * 0.45, 2.0, 7.0) * sqrt(wide); // (a tall blade's a wider disc)\n"
"	// (the root sunk 0.35 into the floor: the disc just over it, a little more far off against z-fighting)\n"
"	vec3 p = root + n * (0.45 + dist * 0.0015) + (u * c.x + v * c.y) * r;\n"
"	out_disc = vec3(c, GrassLook1.w * fade);\n"
"	gl_Position = ViewProj * vec4(p, 1.0);\n"
"}\n";

static const char grass_contact_fragment_shader[] =
"layout(location=0) in vec3 in_disc;\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
"void main()\n"
"{\n"
"	float d = 1.0 - smoothstep(0.0, 1.0, length(in_disc.xy));\n"
"	out_fragcolor = vec4(vec3(1.0 - 0.22 * in_disc.z * d * d), 1.0);\n"
"}\n";

static const char grass_fragment_shader[] =
FRAMEDATA_BUFFER
"\n"
GRASS_UBO
"\n"
"layout(location=0) in vec3 in_color;\n"
"layout(location=1) in vec3 in_viewVec;\n"
"layout(location=2) in vec4 in_blade; // x: across (units), y: along (units), z: its length, w: its seed\n"
"layout(location=3) in vec4 in_fire;  // grassfire: x: the blade's burn 0..1, y: its embers 1..0, z: the glow (0: not alight), w: across, -1..1\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
QVR_HASH12_GLSL(GrassHash)
"\n"
QVR_FIRE_LIGHT_GLSL
"\n"
"void main()\n"
"{\n"
"	// A low-res texture on the blade: texels GrassParams3.y units square in the blade's own space (they bend with it),\n"
"	// nearest-sampled: each texel one mottled step, a few dark specks; the root-to-tip shade stepped per texel row\n"
"	float texel = GrassParams3.y;\n"
"	bool pixels = texel > 0.001;\n"
"	vec2 cell = pixels ? floor(in_blade.xy / texel) : vec2(0.0);\n"
"	float along = pixels ? (cell.y + 0.5) * texel : in_blade.y;\n"
"	float tq = clamp(along / max(in_blade.z, 0.01), 0.0, 1.0);\n"
"	float grad = (tq < 0.5) ? mix(GrassLook0.w, 1.0, tq * 2.0) : mix(1.0, GrassLook0.z, (tq - 0.5) * 2.0);\n"
"	vec3 col = in_color * grad * mix(vec3(1.0), vec3(1.06, 1.0, 0.82), tq); // (tips toward dead straw)\n"
"	if (pixels)\n"
"	{\n"
"		vec2 sc = cell + vec2(in_blade.w * 517.0, in_blade.w * 291.0);\n"
"		float n1 = GrassHash(sc);\n"
"		float n2 = GrassHash(sc + vec2(71.3, 19.7));\n"
"		col *= 1.0 + GrassLook1.y * (floor(n1 * 4.0) / 3.0 - 0.5) * 1.4;\n"
"		if (n2 < GrassLook1.z)\n"
"			col *= 0.5;\n"
"	}\n"
"	// grassfire: a blade alight. The fire's line goes from the tip down past the root as the blade burns (in_fire.x), bright\n"
"	// and uneven by texel; behind it the charred blade glows on its edges and tip, cooling with the distance; then the\n"
"	// embers left: single texels, each out at its own moment (in_fire.y). Added light: the same in the dark and by day.\n"
"	if (in_fire.z > 0.001)\n"
"	{\n"
"		vec2 fc = (pixels ? cell : floor(in_blade.xy / 0.4)) + vec2(in_blade.w * 317.0, in_blade.w * 733.0);\n"
"		float f1 = GrassHash(fc + vec2(13.1, 57.9));\n"
"		float f2 = GrassHash(fc + vec2(91.7, 3.3));\n"
"		float across = in_fire.w;\n"
"		if (pixels && abs(in_blade.x) > 0.0001)\n"
"			across = clamp(across * (cell.x + 0.5) * texel / in_blade.x, -1.0, 1.0); // (at the texel's middle)\n"
"		float front = 1.05 - 1.3 * in_fire.x;\n"
"		float flick = 0.7 + 0.3 * sin(GrassParams0.x * 23.0 + in_blade.w * 41.0 + fc.y * 2.3);\n"
"		// (tq - front over 0: the fire has passed here. burnall: the light itself is the moss's and the webs' too)\n"
"		col += QvrFireLight(tq - front, QvrFireRim(across, tq), in_fire.xy, f1, f2, flick, in_fire.z);\n"
"	}\n"
"	col = ApplyFog(col, in_viewVec);\n"
"	out_fragcolor = vec4(QvrSceneTone(col), 1.0);\n"
"}\n";
////////////////////////////////////////////////////////////////
//
// ambmoss: hanging moss and roots under ledges, ceilings, arch lips and beams (vr/vr_amb_moss.cpp)
//
////////////////////////////////////////////////////////////////

#define MOSS_MAX_PUSHERS 24
#define MOSS_MAX_DLIGHTS 8

#define MOSS_UBO \
"layout(std140, binding=2) uniform MossUBO\n" \
"{\n" \
"	vec4 MossParams0; // x: time, y: wind strength (the grass's), z: draw distance, w: its fade's start\n" \
"	vec4 MossParams1; // x: gust speed (the grass's), y: segments, z: push scale, w: pushers\n" \
"	vec4 MossParams2; // x: dynamic lights, y: brightness, z: texel size (units), w: 1 tinted by kind (Debug)\n" \
"	vec4 MossParams3; // x: sway scale, y: cl.time (the burns' clock), z: the fire's glow (vr_burnfx_glow), w: the fire's time (s; vr_burnfx.hpp fireTime)\n" \
"	vec4 MossParams4; // a burning strand far off, its whole length alight: x: from this far (units), y: all in at this far, z: times (0: never)\n" \
"	vec4 MossPusher[" QS_STRINGIFY (MOSS_MAX_PUSHERS) "];  // a body's upright axis: xy, z its bottom, w its radius\n" \
"	vec4 MossPusherB[" QS_STRINGIFY (MOSS_MAX_PUSHERS) "]; // x: its top, y: its strength, zw: sweep\n" \
"	vec4 MossDlightPosRad[" QS_STRINGIFY (MOSS_MAX_DLIGHTS) "];\n" \
"	vec4 MossDlightColor[" QS_STRINGIFY (MOSS_MAX_DLIGHTS) "];\n" \
"	vec4 MossDlightSpot[" QS_STRINGIFY (MOSS_MAX_DLIGHTS) "]; // a spot light's cone (gpulight_t spot); zero: a point light\n" \
"	vec4 MossLightStyles[" QS_STRINGIFY (MAX_LIGHTSTYLES) " / 4]; // the light styles' levels now (1: 'm')\n" \
"};\n"

static const char moss_vertex_shader[] =
FRAMEDATA_BUFFER
QVR_RAINMAP_GLSL
QVR_FLASH_OPEN_GLSL
QVR_WIND_GLSL
"\n"
MOSS_UBO
"\n"
"// a strand (vr_amb_moss.cpp MossInstance), instanced; its ribbon's corners by gl_VertexID (two a row, root to tip)\n"
"layout(location=0) in vec4 in_rootLen;    // xyz: its root on the face, w: its length (units)\n"
"layout(location=1) in vec4 in_lightWidth; // rgb: the face's baked light at the root, w: its half width\n"
"layout(location=2) in vec4 in_colorSeed;  // rgb: its colour, a: its kind (0 moss, 1 root, 2 a cut piece falling) + its seed\n"
"// (in_state. z: when the fire's front reaches it, cl.time: later than now while it waits for it. w: a hanging strand's:\n"
"// where the flame touched it, 0 its root..1 its tip; a falling piece's: its tilt)\n"
"layout(location=3) in vec4 in_state;      // x: the share of its length left (cut), y: burnt 0..1, z: when it catches, w: where / tilt\n"
"layout(location=4) in vec4 in_styles;     // up to 4 light styles, each style * 256 + its share (0-255), as the grass's\n"
"\n"
"layout(location=0) out vec3 out_color;\n"
"layout(location=1) out vec3 out_viewVec;\n"
"layout(location=2) out vec4 out_strand; // x: across (units), y: along (units), z: its length, w: its seed\n"
"layout(location=3) out vec4 out_fire;   // burnall, as the grass's: x: its burn 0..1, y: its embers 1..0, z: the glow (0: not alight), w: across, -1..1\n"
"layout(location=4) out vec3 out_front;  // the fire's two lines along it (0 root..1 tip): x the one going up, y the one going down; z: the far look's share (0 near)\n"
"\n"
QVR_STYLED_LIGHT_GLSL(MossStyledLight, in_styles, MossLightStyles, 0.04)
"\n"
QVR_FIRE_CLOCK_GLSL
"\n"
"void main()\n"
"{\n"
"	vec3 root = in_rootLen.xyz;\n"
"	float dist = length(root - EyePos);\n"
"	float fade = 1.0 - smoothstep(MossParams0.w, MossParams0.z, dist);\n"
"	if (fade <= 0.001 || in_state.x <= 0.0)\n"
"	{\n"
"		gl_Position = vec4(2.0, 2.0, 2.0, 1.0);\n"
"		out_color = vec3(0.0);\n"
"		out_viewVec = vec3(0.0);\n"
"		out_strand = vec4(0.0);\n"
"		out_fire = vec4(0.0);\n"
"		out_front = vec3(0.0);\n"
"		return;\n"
"	}\n"
"	int segs = int(MossParams1.y + 0.5);\n"
"	int row = min(gl_VertexID >> 1, segs);\n"
"	float t = float(row) / float(segs);\n"
"	float side = (gl_VertexID & 1) == 0 ? -1.0 : 1.0;\n"
"	float kind = floor(in_colorSeed.a);\n"
"	float seed = fract(in_colorSeed.a);\n"
"	// burnall: the grass's fire on a strand (QvrFireClock, QvrFireLight). It waits for the fire's front (age under 0: as\n"
"	// it was), then is alight for the fire's time: the fire's line leaves where the flame touched it (in_state.w), up the\n"
"	// strand quickly and down more slowly (out_front), the strand charring behind the two lines, shortening and stilling;\n"
"	// its edges and tip glow, then its embers die out. One burnt long ago (or with the glow at 0) is charred at once.\n"
"	float age = MossParams3.y - in_state.z;\n"
"	vec2 fire = QvrFireClock(clamp(age / MossParams3.w, 0.0, 1.0), seed);\n"
"	float burn = age < 0.0 ? 0.0 : in_state.y * fire.x; // (what it shows of its burn now)\n"
"	float touched = kind > 1.5 ? 1.0 : in_state.w;\n"
"	vec2 front = vec2(touched - 2.6 * fire.x, touched + 1.15 * fire.x);\n"
"	float L = in_rootLen.w * in_state.x * (1.0 - 0.55 * burn) * (0.35 + 0.65 * fade);\n"
"\n"
"	// Hanging straight down (a falling piece tumbling: tilted), a root kinked a little along its length\n"
"	float a = seed * 6.2831853;\n"
"	vec3 down = kind > 1.5 ? vec3(sin(in_state.w) * cos(a), sin(in_state.w) * sin(a), -cos(in_state.w)) : vec3(0.0, 0.0, -1.0);\n"
"	vec3 P = root + down * (L * t);\n"
"	if (kind > 0.5 && kind < 1.5)\n"
"		P.xy += vec2(sin(seed * 41.0 + t * 11.0), cos(seed * 23.0 + t * 9.0)) * (0.9 * t);\n"
"\n"
"	// The grass's wind (its strength and gusts): the strand swings from its root, more toward its tip; a burnt one barely\n"
"	float tg = MossParams0.x * MossParams1.x;\n"
"	float swing = MossParams0.y * MossParams3.x * (1.0 - 0.8 * burn) * t * t * L;\n"
"	if (swing > 0.001)\n"
"	{\n"
"		float gust = sin(root.x * 0.028 + root.y * 0.019 + tg * 2.0) * 0.55 + sin(root.x * 0.075 - root.y * 0.062 + tg * 3.7) * 0.25;\n"
"		float sway = sin(tg * 1.7 + seed * 6.2831853) * 0.35;\n"
"		vec2 windDir = MossParams4.w == 0.0 ? normalize(vec2(0.82, 0.57)) : vec2(cos(MossParams4.w - 10.0), sin(MossParams4.w - 10.0));\n"
"		vec2 perp = vec2(-windDir.y, windDir.x);\n"
"		P.xy += (windDir * (0.10 + 0.16 * gust) + perp * (0.12 * sway)) * swing;\n"
"	}\n"
"	// The map's gusts (vr_wind.hpp): blown out sideways, its length kept\n"
"	if (Wind[2].w > 0.0)\n"
"	{\n"
"		vec2 g = QvrGust(root.xy, 0.0) * (Wind[2].w * MossParams3.x * (1.0 - 0.8 * burn) * (1.0 + 0.2 * sin(tg * 8.0 + seed * 6.2831853)));\n"
"		float k = min(length(g) * t, 0.85);\n"
"		if (k > 0.001)\n"
"		{\n"
"			P.xy += normalize(g) * (k * t * L);\n"
"			P.z += (1.0 - sqrt(1.0 - k * k)) * t * L;\n"
"		}\n"
"	}\n"
"\n"
"	// Pushed aside: out of each body's upright capsule round it (you, monsters, props, your hands and what they hold)\n"
"	int pushers = int(MossParams1.w + 0.5);\n"
"	if (pushers > 0 && t > 0.0)\n"
"	{\n"
"		vec2 push = vec2(0.0);\n"
"		for (int i = 0; i < pushers; i++)\n"
"		{\n"
"			vec4 pa = MossPusher[i];\n"
"			vec4 pb = MossPusherB[i];\n"
"			vec3 d = P - vec3(pa.xy, clamp(P.z, pa.z, pb.x));\n"
"			float d2 = dot(d, d);\n"
"			if (d2 < pa.w * pa.w)\n"
"			{\n"
"				// Continuous across the axis. The near side parts, the middle follows the sweep.\n"
"				float f = 1.0 - sqrt(d2) / pa.w;\n"
"				vec2 dir = d.xy / max(length(d.xy), 0.45 * pa.w) + pb.zw * f;\n"
"				push += dir * (pa.w * f * smoothstep(0.0, 0.35, f) * pb.y);\n"
"			}\n"
"		}\n"
"		push *= MossParams1.z * smoothstep(0.0, 0.4, t);\n"
"		// Fingers and props overlap. Limit their sum to the free length of the strand.\n"
"		float freeLen = max(L * t, 0.001);\n"
"		float pl = length(push);\n"
"		P.xy += push * (freeLen / max(freeLen, pl));\n"
"		P.z += min(pl, freeLen) * 0.3; // (swung aside: its tip rises a little)\n"
"	}\n"
"\n"
"	// A ribbon facing the eye, tapering: moss in uneven clumps, a root to a point\n"
"	vec3 toEye = EyePos - P;\n"
"	vec3 right = cross(down, toEye);\n"
"	float rl = length(right);\n"
"	right = rl > 1e-4 ? right / rl : vec3(1.0, 0.0, 0.0);\n"
"	float W = in_lightWidth.w * (0.6 + 0.4 * fade);\n"
"	W *= kind < 0.5 ? (0.75 + 0.45 * sin(seed * 31.0 + t * 9.0)) * (1.0 - 0.75 * t * t) : (1.0 - 0.8 * t);\n"
"	vec3 worldPos = P + right * (side * W);\n"
"\n"
"	// Lit as the face it hangs from (its light styles now), and by the dynamic lights (a spot light in its cone)\n"
"	vec3 light = MossStyledLight(in_lightWidth.rgb);\n"
"	int nd = int(MossParams2.x + 0.5);\n"
"	for (int i = 0; i < nd; i++)\n"
"	{\n"
"		vec4 dl = MossDlightPosRad[i];\n"
"		vec3 tl = dl.xyz - worldPos;\n"
"		float d = length(tl);\n"
"		if (d < dl.w)\n"
"		{\n"
"			float atten = 1.0 - d / dl.w;\n"
"			vec4 sp = MossDlightSpot[i];\n"
"			float lit = 1.0 - smoothstep(0.0, 1.0, sp.w + dot(sp.xyz, tl / max(d, 1e-3)));\n"
"			light += MossDlightColor[i].rgb * (atten * atten * lit);\n"
"		}\n"
"	}\n"
QVR_FLASH_PLANT("worldPos") // QVR: lightning on it
"	vec3 alb = in_colorSeed.rgb * MossParams2.y;\n"
"	// (charred where the fire's lines have passed, scorched just ahead of them)\n"
"	float passed = age < 0.0 ? 0.0 : smoothstep(-0.12, 0.08, min(t - front.x, front.y - t));\n"
"	alb = mix(alb, vec3(0.035, 0.03, 0.026), smoothstep(0.15, 0.9, in_state.y) * passed);\n"
"	out_fire = (age >= 0.0 && fire.x > 0.0 && fire.y > 0.0) ? vec4(fire, min(in_state.y * 2.0, 1.0) * MossParams3.z, side) : vec4(0.0);\n"
"	// small1213: far off (MossParams4) the fire's line, edges and embers are a thin dotted line: the strand's whole length\n"
"	// alight comes in with the distance (the fragment shader), the near look as it was\n"
"	out_front = vec3(front, smoothstep(MossParams4.x, MossParams4.y, dist) * MossParams4.z);\n"
"	out_color = alb * light * (0.9 + 0.1 * side) * (0.8 + 0.2 * t);\n"
"	if (MossParams2.w > 0.5) // (Debug: moss green, roots orange, a falling piece red)\n"
"		out_color = out_color * 0.3 + (kind < 0.5 ? vec3(0.1, 0.8, 0.1) : kind < 1.5 ? vec3(0.9, 0.45, 0.05) : vec3(1.0, 0.0, 0.0));\n"
"	out_strand = vec4(side * W, t * L, L, seed);\n"
"	out_viewVec = worldPos - EyePos;\n"
"	gl_Position = ViewProj * vec4(worldPos, 1.0);\n"
"}\n";

static const char moss_fragment_shader[] =
FRAMEDATA_BUFFER
"\n"
MOSS_UBO
"\n"
"layout(location=0) in vec3 in_color;\n"
"layout(location=1) in vec3 in_viewVec;\n"
"layout(location=2) in vec4 in_strand; // x: across (units), y: along (units), z: its length, w: its seed\n"
"layout(location=3) in vec4 in_fire;   // burnall, as the grass's: x: its burn 0..1, y: its embers 1..0, z: the glow (0: not alight), w: across, -1..1\n"
"layout(location=4) in vec3 in_front;  // the fire's two lines along it (0 root..1 tip): x the one going up, y the one going down; z: the far look's share (0 near)\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
QVR_HASH12_GLSL(MossHash)
"\n"
QVR_FIRE_LIGHT_GLSL
"\n"
"void main()\n"
"{\n"
"	// Quake's chunky look: texels MossParams2.z units square along the strand, each one mottled step, a few dark\n"
"	vec3 col = in_color;\n"
"	float texel = MossParams2.z;\n"
"	bool pixels = texel > 0.001;\n"
"	vec2 texelAt = pixels ? floor(in_strand.xy / texel) : vec2(0.0);\n"
"	if (pixels)\n"
"	{\n"
"		vec2 cell = texelAt + vec2(in_strand.w * 613.0, in_strand.w * 377.0);\n"
"		float n = MossHash(cell);\n"
"		col *= 0.75 + 0.5 * floor(n * 4.0) / 3.0;\n"
"		if (MossHash(cell + vec2(17.1, 59.3)) < 0.12)\n"
"			col *= 0.5;\n"
"	}\n"
"	// burnall: alight, as a blade of grass (the grass's fragment shader): the fire's lines bright and uneven by texel,\n"
"	// behind them the charred strand glowing on its edges and its tip, then the embers left, each out at its own moment\n"
"	if (in_fire.z > 0.001)\n"
"	{\n"
"		// (the fire's own texels a third of the moss's, about the grass's: a strand is a clump some texels wide, and held\n"
"		// to the eye a whole moss texel alight is a flat yellow block; the strand's seed floored: steady across a texel)\n"
"		float ft = pixels ? texel / 3.0 : 0.4;\n"
"		vec2 fireAt = floor(in_strand.xy / ft);\n"
"		vec2 fc = fireAt + floor(vec2(in_strand.w * 317.0, in_strand.w * 733.0));\n"
"		float f1 = MossHash(fc + vec2(13.1, 57.9));\n"
"		float f2 = MossHash(fc + vec2(91.7, 3.3));\n"
"		float along = (fireAt.y + 0.5) * ft;\n"
"		float tq = clamp(along / max(in_strand.z, 0.01), 0.0, 1.0);\n"
"		float across = in_fire.w;\n"
"		if (abs(in_strand.x) > 0.0001)\n"
"			across = clamp(across * (fireAt.x + 0.5) * ft / in_strand.x, -1.0, 1.0); // (at the texel's middle)\n"
"		float flick = 0.7 + 0.3 * sin(MossParams0.x * 23.0 + in_strand.w * 41.0 + fc.y * 2.3);\n"
"		float above = min(tq - in_front.x, in_front.y - tq);\n"
"		vec3 fireLight = QvrFireLight(above, QvrFireRim(across, tq), in_fire.xy, f1, f2, flick, in_fire.z);\n"
"		// small1213: seen from far off (in_front.z) the strand alight along its whole length between the fire's two lines\n"
"		// and a little ahead of them, one orange light flickering by strand, uneven by texel, dying with its embers: from across a room the\n"
"		// line, the edges and the ember texels are a thin dotted line, and this is what reads (the fire before burnall lit\n"
"		// the whole strand). The more of the two: near (the share 0) the look is as it was.\n"
"		if (in_front.z > 0.001)\n"
"		{\n"
"			float flickS = 0.75 + 0.25 * sin(MossParams0.x * 23.0 + in_strand.w * 41.0);\n"
"			float whole = smoothstep(-0.35, 0.05, above) * smoothstep(0.0, 0.06, in_fire.x) * in_fire.y * flickS * (0.7 + 0.6 * f1);\n"
"			vec3 hot = mix(vec3(1.0, 0.42, 0.06), vec3(1.0, 0.8, 0.34), smoothstep(0.8, 1.2, whole));\n"
"			fireLight = max(fireLight, hot * (whole * in_fire.z * 1.5 * in_front.z));\n"
"		}\n"
"		col += fireLight;\n"
"	}\n"
"	col = ApplyFog(col, in_viewVec);\n"
"	out_fragcolor = vec4(QvrSceneTone(col), 1.0);\n"
"}\n";
// QVR END

// QVR BEGIN: ambient light shafts and dust motes (vr/vr_amb_shafts.cpp, vr/vr_amb_motes.cpp; ambshafts): drawn in
// each eye's translucent pass (the frame data's ViewProj and EyePos); multiview twins made and checked.
static const char amb_shafts_vertex_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(location = 0) in vec4 InPos;\n"
"layout(location = 1) in vec4 InNormal;\n"
"layout(location = 2) in vec4 InColor;\n"
"layout(location = 3) in vec4 InExtra;\n"
"layout(location = 1) uniform vec4 Eye; // w: the clock (s);        // xyz, w the clock (s)\n"
"layout(location = 4) uniform vec4 GlowParams; // x size, y pulled toward the eye (of its radius)\n"
"layout(location = 8) uniform vec4 Styles[16]; // the light styles' levels (1: 'm')\n"
"layout(location = 0) out vec3 vWorld;\n"
"layout(location = 1) out vec4 vAlong;  // x along, y around, z kind, w end fade start\n"
"layout(location = 2) out vec3 vColor;\n"
"layout(location = 3) out vec3 vNormal;\n"
"layout(location = 4) out vec4 vGlow;   // xy the glow's corner, z softness share\n"
"void main()\n"
"{\n"
"    float kind = InNormal.w;\n"
"    vec3 p = InPos.xyz;\n"
"    vec2 corner = vec2(0.0);\n"
"    float level = 1.0;\n"
"    if (InExtra.x >= 0.0)\n"
"    {\n"
"        int s = int(InExtra.x);\n"
"        level = Styles[s >> 2][s & 3];\n"
"    }\n"
"    if (kind > 1.5)\n"
"    {\n"
"        corner = vec2(InPos.w, InColor.w);\n"
"        vec3 d = EyePos - p;\n"
"        float len = length(d);\n"
"        vec3 fwd = len > 0.001 ? d / len : vec3(1.0, 0.0, 0.0);\n"
"        vec3 right = normalize(cross(abs(fwd.z) > 0.99 ? vec3(1.0, 0.0, 0.0) : vec3(0.0, 0.0, 1.0), fwd));\n"
"        vec3 up = cross(fwd, right);\n"
"        float r = InExtra.z * GlowParams.x;\n"
"        p += fwd * min(r * GlowParams.y, len * 0.5) + (right * corner.x + up * corner.y) * r;\n"
"        if (InExtra.w > 0.0)\n"
"            level *= 0.86 + 0.14 * sin(Eye.w * 9.0 + InExtra.w * 37.0) * sin(Eye.w * 3.7 + InExtra.w * 11.0);\n"
"    }\n"
"    vWorld = p;\n"
"    vAlong = vec4(InPos.w, InColor.w, kind, InExtra.w);\n"
"    vColor = InColor.rgb * level;\n"
"    vNormal = InNormal.xyz;\n"
"    vGlow = vec4(corner, InExtra.y, 0.0);\n"
"    gl_Position = ViewProj * vec4(p, 1.0);\n"
"}\n";

// The shafts' dust (amb_shafts, amb_sunvol): a 3D hash and its value noise.
#define AMB_NOISE_GLSL \
"float AmbHash(vec3 p)\n" \
"{\n" \
"    p = fract(p * 0.1031);\n" \
"    p += dot(p, p.zyx + 31.32);\n" \
"    return fract((p.x + p.y) * p.z);\n" \
"}\n" \
"\n" \
"float AmbNoise(vec3 p)\n" \
"{\n" \
"    vec3 i = floor(p);\n" \
"    vec3 f = fract(p);\n" \
"    f = f * f * (3.0 - 2.0 * f);\n" \
"    float a = mix(AmbHash(i), AmbHash(i + vec3(1.0, 0.0, 0.0)), f.x);\n" \
"    float b = mix(AmbHash(i + vec3(0.0, 1.0, 0.0)), AmbHash(i + vec3(1.0, 1.0, 0.0)), f.x);\n" \
"    float c = mix(AmbHash(i + vec3(0.0, 0.0, 1.0)), AmbHash(i + vec3(1.0, 0.0, 1.0)), f.x);\n" \
"    float d = mix(AmbHash(i + vec3(0.0, 1.0, 1.0)), AmbHash(i + vec3(1.0, 1.0, 1.0)), f.x);\n" \
"    return mix(mix(a, b, f.y), mix(c, d, f.y), f.z);\n" \
"}\n"

static const char amb_shafts_fragment_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(binding = 8) uniform sampler2D Distances; // how far the opaque scene is along the view (half size)\n"
"layout(location = 1) uniform vec4 Eye; // w: the clock (s);      // xyz, w the clock (s)\n"
"layout(location = 2) uniform vec4 Params;   // x brightness, y the scene's distances (1) or none, z far, w noise\n"
"layout(location = 3) uniform vec4 Params2;  // x drift speed (u/s), y dither, z near fade (units), w softness (units)\n"
"layout(location = 0) in vec3 vWorld;\n"
"layout(location = 1) in vec4 vAlong;\n"
"layout(location = 2) in vec3 vColor;\n"
"layout(location = 3) in vec3 vNormal;\n"
"layout(location = 4) in vec4 vGlow;\n"
"layout(location = 0) out vec4 Out;\n"
"\n"
AMB_NOISE_GLSL
"\n"
"float AmbSceneDistance(vec2 p) // along the view\n"
"{\n"
"    ivec2 last = min(textureSize(Distances, 0), ivec2((SceneViewport.xy + SceneViewport.zw + 1.0) * 0.5)) - 1;\n"
"    return texelFetch(Distances, clamp(ivec2(p * 0.5), ivec2(0), last), 0).r;\n"
"}\n"
"\n"
"void main()\n"
"{\n"
"    vec3 toEye = EyePos - vWorld;\n"
"    float dist = length(toEye);\n"
"    float kind = vAlong.z;\n"
"    float f;\n"
"    if (kind > 1.5)\n"
"    {\n"
"        float r2 = dot(vGlow.xy, vGlow.xy);\n"
"        if (r2 >= 1.0)\n"
"            discard;\n"
"        f = 1.0 - r2;\n"
"        f *= f;\n"
"    }\n"
"    else\n"
"    {\n"
"        // Seen face-on a face stands for a long way through the lit air, edge-on for none: soft edges.\n"
"        float facing = abs(dot(normalize(vNormal), toEye / max(dist, 0.001)));\n"
"        f = facing * facing;\n"
"        if (kind < 0.5)\n"
"        {\n"
"            float t = clamp(vAlong.x, 0.0, 1.0);\n"
"            f *= smoothstep(0.0, 0.08, t) * (1.0 - smoothstep(vAlong.w, 1.0, t));\n"
"        }\n"
"    }\n"
"    f *= smoothstep(Params2.z * 0.2, Params2.z, dist);      // none at the eye (walking through a shaft)\n"
"    f *= 1.0 - smoothstep(Params.z * 0.75, Params.z, dist); // nor far off\n"
"    if (Params.w > 0.0)\n"
"    {\n"
"        // Dust drifting through the light: 3D value noise anchored in the world, drifting down and along.\n"
"        vec3 q = vWorld * (1.0 / 36.0) + vec3(0.3, 0.1, -1.0) * (Eye.w * Params2.x / 36.0);\n"
"        float n = AmbNoise(q) * 0.65 + AmbNoise(q * 2.6 + vec3(17.0)) * 0.35;\n"
"        f *= mix(1.0, 0.2 + 1.45 * n, Params.w);\n"
"    }\n"
"    if (Params.y > 0.5 && vGlow.z > 0.0 && Params2.w > 0.0)\n"
"    {\n"
"        float ahead = AmbSceneDistance(gl_FragCoord.xy) - 1.0 / gl_FragCoord.w;\n"
"        f *= clamp(ahead / (Params2.w * vGlow.z), 0.0, 1.0);\n"
"    }\n"
"    vec3 col = vColor * (f * Params.x);\n"
"    if (max(col.r, max(col.g, col.b)) < 0.0004)\n"
"        discard;\n"
"    col += (AmbHash(vec3(gl_FragCoord.xy, fract(Eye.w) * 97.0)) - 0.5) * (Params2.y / 255.0);\n"
"    Out = vec4(max(col, vec3(0.0)), 0.0); // (added: premultiplied, no alpha)\n"
"}\n";

// shafts3: the sky's shafts as a baked sun volume (vr/vr_amb_sunvol.cpp), one full-screen ray march an eye: the view ray
// from the eye to the opaque scene (its distances, half size), clipped to the volume's box, sampled in dithered steps.
static const char amb_sunvol_vertex_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(location = 0) out vec3 vRay; // to a point at one view depth (linear across the screen)\n"
"void main()\n"
"{\n"
"    vec2 p = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2)) * 2.0 - 1.0;\n"
"    vec4 h = inverse(ViewProj) * vec4(p, 0.5, 1.0);\n"
"    vRay = h.xyz / h.w - EyePos;\n"
"    gl_Position = vec4(p, 0.0, 1.0);\n"
"}\n";

// questcrash: SUNVOL_FETCH (the ES profile's eyes drawn straight into their swapchain: a depth renderbuffer, no scene
// distances) reads the scene's depth where the pixel is, in the tile (GL_ARM_shader_framebuffer_fetch_depth_stencil).
static const char amb_sunvol_fragment_shader[] =
"#ifdef SUNVOL_FETCH\n"
"#extension GL_ARM_shader_framebuffer_fetch_depth_stencil : require\n"
"#endif\n"
FRAMEDATA_BUFFER
"\n"
"#ifndef SUNVOL_FETCH\n"
"layout(binding = 8) uniform sampler2D Distances; // how far the opaque scene is along the view (half size)\n"
"#endif\n"
"layout(binding = 9) uniform sampler3D SunVolume; // the baked light (0..1)\n"
"layout(location = 1) uniform vec4 Color;  // rgb the light's (strength in it), w far (units)\n"
"layout(location = 2) uniform vec4 March;  // x steps, y dither\n"
"layout(location = 3) uniform vec4 TexU;   // world to the volume's 0..1: a row each\n"
"layout(location = 4) uniform vec4 TexV;\n"
"layout(location = 5) uniform vec4 TexW;\n"
"layout(location = 6) uniform vec4 Noise;  // x Dust Noise (0..1), y its drift (u/s), z the clock (s)\n"
"layout(location = 7) uniform vec4 LitLo;  // xyz the march's box in the volume's 0..1: the lit cells' (questdefaults) or 0..1\n"
"layout(location = 8) uniform vec4 LitHi;\n"
"layout(location = 0) in vec3 vRay;\n"
"layout(location = 0) out vec4 Out;\n"
"\n"
AMB_NOISE_GLSL
"\n"
"#ifdef SUNVOL_FETCH\n"
"float SunSceneS(vec2 p, vec3 r, float d0) // the opaque scene along r (units of r), from its depth here\n"
"{\n"
"#if REVERSED_Z\n"
"    float z = gl_LastFragDepthARM;\n"
"#else\n"
"    float z = gl_LastFragDepthARM * 2.0 - 1.0;\n"
"#endif\n"
"    vec3 zRow = vec3(ViewProj[0][2], ViewProj[1][2], ViewProj[2][2]);\n"
"    vec3 wRow = vec3(ViewProj[0][3], ViewProj[1][3], ViewProj[2][3]);\n"
"    float zc = dot(zRow, EyePos) + ViewProj[3][2], wc = dot(wRow, EyePos) + ViewProj[3][3];\n"
"    float den = z * d0 - dot(zRow, r);\n"
"    float s = (zc - z * wc) / den;\n"
"    return den != 0.0 && s > 0.0 ? s : 1e9; // (the far plane, the sky: nothing)\n"
"}\n"
"#else\n"
// QVR BEGIN: half-resolution sun volume support (March.z > 0.5: gl_FragCoord is already in half-res Distances space)
"float SunSceneS(vec2 p, vec3 r, float d0) // the opaque scene along r (units of r), from its distances (half size)\n"
"{\n"
"    ivec2 last = min(textureSize(Distances, 0), ivec2((SceneViewport.xy + SceneViewport.zw + 1.0) * 0.5)) - 1;\n"
"    ivec2 tc = March.z > 0.5 ? ivec2(p + SceneViewport.xy * 0.5) : ivec2(p * 0.5);\n"
"    return texelFetch(Distances, clamp(tc, ivec2(0), last), 0).r / d0;\n"
"}\n"
// QVR END
"#endif\n"
"\n"
"#ifdef SUN_DUST_CACHE\n"
"layout(binding = 6) uniform sampler3D SunDust;\n"
// QVR: the same smoothstep weights, with the eight corner values filtered by the texture unit.
"float SunNoise(vec3 p, float invSize)\n"
"{\n"
"    vec3 f = fract(p);\n"
"    vec3 coord = floor(p) + f * f * (3.0 - 2.0 * f) + 0.5;\n"
"    return textureLod(SunDust, coord * invSize, 0.0).r;\n"
"}\n"
"\n"
"#else\n"
"// particlegpu: AmbNoise's value, cheaper. Its 8 corner hashes (AmbHash's, the first line's fract a value an axis,\n"
"// shared) kept while a ray's samples stay in one cell: lo the corners at x, hi at x + 1, (y, z) 00, 10, 01, 11 each.\n"
"float SunHashRest(vec3 p) // AmbHash after its first line\n"
"{\n"
"    p += dot(p, p.zyx + 31.32);\n"
"    return fract((p.x + p.y) * p.z);\n"
"}\n"
"\n"
"float SunNoise(vec3 p, inout vec3 cell, inout vec4 lo, inout vec4 hi)\n"
"{\n"
"    vec3 i = floor(p);\n"
"    if (any(notEqual(i, cell)))\n"
"    {\n"
"        cell = i;\n"
"        vec3 a = fract(i * 0.1031), b = fract((i + 1.0) * 0.1031);\n"
"        lo = vec4(SunHashRest(a), SunHashRest(vec3(a.x, b.y, a.z)), SunHashRest(vec3(a.x, a.y, b.z)), SunHashRest(vec3(a.x, b.yz)));\n"
"        hi = vec4(SunHashRest(vec3(b.x, a.yz)), SunHashRest(vec3(b.xy, a.z)), SunHashRest(vec3(b.x, a.y, b.z)), SunHashRest(b));\n"
"    }\n"
"    vec3 f = fract(p);\n"
"    f = f * f * (3.0 - 2.0 * f);\n"
"    vec4 m = mix(lo, hi, f.x); // AmbNoise's a, b, c, d\n"
"    return mix(mix(m.x, m.y, f.y), mix(m.z, m.w, f.y), f.z);\n"
"}\n"
"\n"
"#endif\n"
"float SunIgn(vec2 p) // interleaved gradient noise (Jimenez 2014)\n"
"{\n"
"    return fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715))));\n"
"}\n"
"\n"
"void main()\n"
"{\n"
"    vec3 r = vRay;\n"
"    vec3 wRow = vec3(ViewProj[0][3], ViewProj[1][3], ViewProj[2][3]);\n"
"    float d0 = dot(wRow, r); // view depth per unit of r\n"
"    float len = length(r);\n"
"    if (d0 <= 0.0 || len <= 0.0)\n"
"        discard;\n"
"    float s1 = min(SunSceneS(gl_FragCoord.xy, r, d0), Color.w / len);\n"
"    // The volume's box, 0..1 each way (slabs): the ray's span in it, over which March.x samples are spread.\n"
"    vec3 t0 = vec3(dot(TexU.xyz, EyePos) + TexU.w, dot(TexV.xyz, EyePos) + TexV.w, dot(TexW.xyz, EyePos) + TexW.w);\n"
"    vec3 td = vec3(dot(TexU.xyz, r), dot(TexV.xyz, r), dot(TexW.xyz, r));\n"
"    vec3 inv = 1.0 / mix(td, vec3(1e-9), lessThan(abs(td), vec3(1e-9)));\n"
"    vec3 a = (vec3(0.0) - t0) * inv, b = (vec3(1.0) - t0) * inv;\n"
"    vec3 lo = min(a, b), hi = max(a, b);\n"
"    float f0 = max(0.0, max(lo.x, max(lo.y, lo.z)));\n"
"    float f1 = min(s1, min(hi.x, min(hi.y, hi.z)));\n"
"    // questdefaults: the march only over the lit cells' box (LitLo..LitHi: outside it every sample adds 0) at the\n"
"    // same spacing, fewer samples for a shorter span (0..1 there: the whole span, as before).\n"
"    a = (LitLo.xyz - t0) * inv;\n"
"    b = (LitHi.xyz - t0) * inv;\n"
"    lo = min(a, b);\n"
"    hi = max(a, b);\n"
"    float s0 = max(f0, max(lo.x, max(lo.y, lo.z)));\n"
"    s1 = min(f1, min(hi.x, min(hi.y, hi.z)));\n"
"    if (s1 <= s0)\n"
"        discard;\n"
"    int steps = clamp(int(ceil(March.x * (s1 - s0) / max(f1 - f0, 1e-9) - 1e-3)), 1, int(March.x));\n"
"    float ds = (s1 - s0) / float(steps);\n"
"    float j = SunIgn(gl_FragCoord.xy);\n"
"    float fadeFrom = Color.w * 0.75 / len, invFadeSpan = 1.0 / max(Color.w * 0.25 / len, 1e-6);\n"
"    float sum = 0.0;\n"
"    bool hasNoise = Noise.x > 0.0;\n"
"    float noiseBias = 1.0 - 0.8 * Noise.x, noiseScale = 1.45 * Noise.x;\n"
"    vec3 q0 = EyePos * (1.0 / 36.0) + vec3(0.3, 0.1, -1.0) * (Noise.z * Noise.y / 36.0);\n"
"    vec3 qdir = r * (1.0 / 36.0);\n"
"#ifdef SUN_DUST_CACHE\n"
"    float invDust = hasNoise ? 1.0 / float(textureSize(SunDust, 0).x) : 0.0;\n"
"#else\n"
"    vec3 cell1 = vec3(-1e30), cell2 = vec3(-1e30); // (no cell yet)\n"
"    vec4 lo1 = vec4(0.0), hi1 = vec4(0.0), lo2 = vec4(0.0), hi2 = vec4(0.0);\n"
"#endif\n"
"    float s = s0 + j * ds;\n"
"    vec3 tpos = t0 + td * s, tstep = td * ds;\n"
"    for (int k = 0; k < steps; ++k, s += ds, tpos += tstep)\n"
"    {\n"
"        float l = textureLod(SunVolume, tpos, 0.0).r * (1.0 - clamp((s - fadeFrom) * invFadeSpan, 0.0, 1.0));\n"
"        if (l > 0.002 && hasNoise)\n"
"        {\n"
"            // Dust drifting through the light: 3D value noise anchored in the world, drifting down and along.\n"
"            vec3 q = q0 + qdir * s;\n"
"#ifdef SUN_DUST_CACHE\n"
"            float n = SunNoise(q, invDust) * 0.65 + SunNoise(q * 2.6 + vec3(17.0), invDust) * 0.35;\n"
"#else\n"
"            float n = SunNoise(q, cell1, lo1, hi1) * 0.65 + SunNoise(q * 2.6 + vec3(17.0), cell2, lo2, hi2) * 0.35;\n"
"#endif\n"
"            l *= noiseBias + noiseScale * n;\n"
"        }\n"
"        sum += l;\n"
"    }\n"
"    float x = sum * ds * len; // units of full light crossed\n"
"    if (x <= 0.0)\n"
"        discard;\n"
"    vec3 col = vec3(1.0) - exp(-Color.rgb * x);\n"
"    col += (SunIgn(gl_FragCoord.xy + vec2(17.0, 5.0)) - 0.5) * (March.y / 255.0);\n"
"    Out = vec4(max(col, vec3(0.0)), 0.0); // (added: premultiplied, no alpha)\n"
"}\n";

// QVR BEGIN: half-resolution sun volume additive composite (vr/vr_amb_sunvol.cpp)
static const char amb_sunvol_composite_vertex_shader[] =
"void main()\n"
"{\n"
"    vec2 p = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2)) * 2.0 - 1.0;\n"
"    gl_Position = vec4(p, 0.0, 1.0);\n"
"}\n";

static const char amb_sunvol_composite_fragment_shader[] =
"layout(binding = 0) uniform sampler2D HalfSun;\n"
"layout(location = 0) uniform vec4 InvViewport;\n"
"layout(location = 0) out vec4 Out;\n"
"void main()\n"
"{\n"
"    vec2 uv = (gl_FragCoord.xy - InvViewport.xy) * InvViewport.zw;\n"
"    Out = vec4(texture(HalfSun, uv).rgb, 0.0);\n"
"}\n";
// QVR END

static const char amb_motes_vertex_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(location = 1) uniform vec4 Eye;      // xyz, w the clock (s)\n"
"layout(location = 2) uniform vec4 Look;     // x half size (units), y brightness, z twinkle, w far\n"
"layout(location = 3) uniform vec4 Vol0;     // xyz base, w kind (0 column, 1 cone, 2 ball, 3 the sun volume's lit air)\n"
"layout(location = 4) uniform vec4 Vol1;     // xyz axis, w length\n"
"layout(location = 5) uniform vec4 Vol2;     // rgb light, w radius\n"
"layout(location = 6) uniform vec4 Vol3;     // x seed, y ash share, z ash rise (u/s), w fade\n"
"layout(location = 7) uniform vec4 Drift;    // xyz the wind's drift (u/s), w wander (units)\n"
"layout(location = 8) uniform vec4 Tiles;    // a moving light's: xyz its first world tile, w motes a tile (0: none)\n"
"layout(location = 9) uniform vec4 TileDims; // xyz its tiles each way, w a tile's size (units)\n"
"layout(location = 10) uniform vec4 Pixels;  // x a mote's most pixels across, y an ash flake's\n"
"layout(location = 11) uniform vec4 SunTexU; // kind 3: world to the sun volume's 0..1, a row each\n"
"layout(location = 12) uniform vec4 SunTexV;\n"
"layout(location = 13) uniform vec4 SunTexW;\n"
"layout(location = 14) uniform vec4 SunLit;  // kind 3: x, y the light (0..1) a mote fades in over\n"
"layout(binding = 9) uniform sampler3D SunVolume; // kind 3: the baked sun light (vr_amb_sunvol.cpp)\n"
"layout(location = 0) out vec4 vColor;       // premultiplied\n"
"\n"
"uint AmbPcg(uint v)\n"
"{\n"
"    uint s = v * 747796405u + 2891336453u;\n"
"    uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u;\n"
"    return (w >> 22u) ^ w;\n"
"}\n"
"\n"
"vec4 AmbRand4(uint i)\n"
"{\n"
"    uint a = AmbPcg(i);\n"
"    uint b = AmbPcg(a);\n"
"    uint c = AmbPcg(b);\n"
"    uint d = AmbPcg(c);\n"
"    return vec4(uvec4(a, b, c, d) >> 8u) * (1.0 / 16777216.0);\n"
"}\n"
"\n"
"// The volume's light at q (along its axis, across it): 0 outside.\n"
"float AmbLight(vec3 q, float L, float R)\n"
"{\n"
"    float s = q.x / L;\n"
"    float across = length(q.yz);\n"
"    if (Vol0.w < 0.5)\n"
"        return (1.0 - smoothstep(0.55 * R, R, across)) * smoothstep(0.0, 0.1, s) * (1.0 - smoothstep(0.6, 1.0, s));\n"
"    if (Vol0.w < 1.5)\n"
"    {\n"
"        if (s <= 0.0)\n"
"            return 0.0;\n"
"        float rc = R * s;\n"
"        return (1.0 - smoothstep(0.6 * rc, rc, across)) * (1.0 - smoothstep(0.7, 1.0, s)) * 2.0 / (1.0 + 4.0 * s);\n"
"    }\n"
"    float b = max(1.0 - length(q - vec3(L * 0.5, 0.0, 0.0)) / R, 0.0);\n"
"    return b * b;\n"
"}\n"
"\n"
"void main()\n"
"{\n"
"    float L = Vol1.w;\n"
"    float R = Vol2.w;\n"
"    vec3 ax = Vol1.xyz;\n"
"    vec3 side = normalize(cross(ax, abs(ax.z) < 0.9 ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0)));\n"
"    vec3 up2 = cross(ax, side);\n"
"    float t = Eye.w;\n"
"    uint inst = uint(gl_InstanceID);\n"
"    uint perTile = uint(Tiles.w);\n"
"    ivec3 tile = ivec3(0);\n"
"    uint id;\n"
"    if (perTile > 0u)\n"
"    {\n"
"        uint ti = inst / perTile;\n"
"        uvec3 dims = uvec3(TileDims.xyz);\n"
"        tile = ivec3(Tiles.xyz) + ivec3(uvec3(ti % dims.x, (ti / dims.x) % dims.y, ti / (dims.x * dims.y)));\n"
"        id = AmbPcg(uint(tile.x) * 73856093u ^ uint(tile.y) * 19349663u ^ uint(tile.z) * 83492791u) +\n"
"             (inst % perTile) * 2654435761u + uint(Vol3.x) * 40503u;\n"
"    }\n"
"    else\n"
"        id = inst * 2654435761u + uint(Vol3.x) * 40503u;\n"
"    vec4 r = AmbRand4(id);\n"
"    vec4 r2 = AmbRand4(id ^ 0x9e3779b9u);\n"
"    bool ash = r2.x < Vol3.y;\n"
"    vec3 off = (Drift.xyz * t + vec3(Wind[5].xy, 0.0)) * (ash ? 0.6 : 1.0); // (Wind: what the map's gusts carried it)\n"
"    off += Drift.w * vec3(sin(t * 0.31 + r2.y * 6.283), sin(t * 0.27 + r2.z * 6.283), 0.6 * sin(t * 0.23 + r2.w * 6.283));\n"
"    if (ash)\n"
"        off.z += Vol3.z * t + 2.0 * sin(t * 1.3 + r.w * 6.283);\n"
"    vec3 p;\n"
"    vec3 q;\n"
"    float f = Vol3.w;\n"
"    if (perTile > 0u)\n"
"    {\n"
"        // A moving light's (your torch's beam): its motes stay put in the world and the light sweeps over them. Each\n"
"        // world tile has its own, wrapped in it as they drift (faded at its faces, where one wraps).\n"
"        float B = TileDims.w;\n"
"        vec3 local = mod(r.xyz * B + off, B);\n"
"        vec3 e = min(local, B - local);\n"
"        f *= smoothstep(0.0, 4.0, min(e.x, min(e.y, e.z)));\n"
"        p = vec3(tile) * B + local;\n"
"        vec3 d = p - Vol0.xyz;\n"
"        q = vec3(dot(d, ax), dot(d, side), dot(d, up2));\n"
"    }\n"
"    else\n"
"    {\n"
"        // A still light's: in its own box, wrapped in it.\n"
"        q = vec3(r.x * L, (r.y * 2.0 - 1.0) * R, (r.z * 2.0 - 1.0) * R);\n"
"        q += vec3(dot(off, ax), dot(off, side), dot(off, up2));\n"
"        q.x = mod(q.x, L);\n"
"        q.yz = mod(q.yz + R, 2.0 * R) - R;\n"
"        p = Vol0.xyz + ax * q.x + side * q.y + up2 * q.z;\n"
"    }\n"
"    if (Vol0.w > 2.5)\n"
"    {\n"
"        // The sun volume's lit air (shaftsold): a mote shows as much as the baked light where it is.\n"
"        vec3 tc = vec3(dot(SunTexU.xyz, p) + SunTexU.w, dot(SunTexV.xyz, p) + SunTexV.w, dot(SunTexW.xyz, p) + SunTexW.w);\n"
"        f *= smoothstep(SunLit.x, SunLit.y, textureLod(SunVolume, tc, 0.0).r);\n"
"    }\n"
"    else\n"
"        f *= AmbLight(q, L, R);\n"
"    vec3 toEye = EyePos - p;\n"
"    float dist = length(toEye);\n"
"    f *= smoothstep(4.0, 12.0, dist) * (1.0 - smoothstep(Look.w * 0.7, Look.w, dist));\n"
"    // Quake's particles: a square of whole pixels, as large as the mote seen from here, at most Pixels.\n"
"    vec4 c = ViewProj * vec4(p, 1.0);\n"
"    vec3 fwd = toEye / max(dist, 0.001);\n"
"    vec3 up = normalize(cross(fwd, normalize(cross(abs(fwd.z) > 0.99 ? vec3(1.0, 0.0, 0.0) : vec3(0.0, 0.0, 1.0), fwd))));\n"
"    float hs = Look.x * (0.6 + 0.8 * r2.y) * (ash ? 2.0 : 1.0);\n"
"    vec4 c1 = ViewProj * vec4(p + up * hs, 1.0);\n"
"    float px = 0.0;\n"
"    if (c.w > 0.01 && c1.w > 0.01)\n"
"        px = 2.0 * length((c1.xy / c1.w - c.xy / c.w) * 0.5 * SceneViewport.zw);\n"
"    if (px < 1.0)\n"
"    {\n"
"        f *= px * px; // (smaller than a pixel: a pixel, dimmer for it)\n"
"        px = 1.0;\n"
"    }\n"
"    px = min(floor(px + 0.5), max(1.0, ash ? Pixels.y : Pixels.x));\n"
"    if (f < 0.003 || c.w <= 0.01)\n"
"    {\n"
"        gl_Position = vec4(2.0, 2.0, 2.0, 1.0);\n"
"        vColor = vec4(0.0);\n"
"        return;\n"
"    }\n"
"    float glint = 1.0 - Look.z + Look.z * (0.5 + 0.5 * sin(t * (0.5 + 1.0 * r.w) + r.w * 50.0));\n"
"    vec3 lit = Vol2.rgb * Look.y;\n"
"    vColor = ash ? vec4(lit * 0.22 + vec3(0.025), 0.6) * f : vec4(lit * (f * glint), 0.0);\n"
"    int v = gl_VertexID;\n"
"    vec2 k = vec2((v == 1 || v == 2 || v == 4) ? 1.0 : -1.0, (v == 2 || v == 4 || v == 5) ? 1.0 : -1.0);\n"
"    gl_Position = c + vec4(k * (px / SceneViewport.zw) * c.w, 0.0, 0.0);\n"
"}\n";

static const char amb_motes_fragment_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(location = 0) in vec4 vColor;\n"
"layout(location = 0) out vec4 Out;\n"
"void main()\n"
"{\n"
"    Out = vColor; // (a solid square, as Quake's particles)\n"
"}\n";
// QVR END

// QVR BEGIN: the rain (vr/vr_rain.cpp): drawn per eye in the translucent pass, as the dust motes
static const char rain_vertex_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(location = 1) uniform vec4 Box;    // x half the box's side, y its height, z gone this near the eye, w seed\n"
"layout(location = 2) uniform vec4 Part;   // each speed's fall: the share of a box since the last whole one (splashes: x)\n"
"layout(location = 3) uniform vec4 Whole;  // ... and the whole boxes (16 bits)\n"
"layout(location = 4) uniform vec4 Fall;   // xy units across for each unit down, z a streak's length, w half its width\n"
"layout(location = 5) uniform vec4 Map;    // xy the rain map's corner, z one over a cell, w units a height step\n"
"layout(location = 6) uniform vec4 MapDim; // xy its cells, zw the light's points\n"
"layout(location = 7) uniform vec4 Look;   // x brightness, y the light left in the dark, z opacity, w most pixels across\n"
"layout(location = 8) uniform vec4 Mode;   // xy the gusts' sway (units), z 1: splashes, w how plain (1; more seen from under a roof)\n"
"layout(location = 9) uniform vec4 Tint;   // rgb, w dynamic lights\n"
"layout(location = 10) uniform vec4 Gust;  // xy a gust's slant: units further across for each unit down (vr_wind.hpp)\n"
"layout(location = 16) uniform vec4 Dl[18]; // each: xyz radius, rgb, the spot's cone\n"
"layout(binding = 19) uniform isampler2D RainMap;\n" // (QVR_WET_UNIT)
"layout(binding = 6) uniform sampler2D RainLight;\n"
"layout(location = 0) flat out vec4 vColor; // premultiplied\n"
"layout(location = 1) out vec3 vRing;       // xy over a ring's square (-1..1), z its radius (0: a solid streak)\n"
"\n"
"uint RainPcg(uint v)\n"
"{\n"
"    uint s = v * 747796405u + 2891336453u;\n"
"    uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u;\n"
"    return (w >> 22u) ^ w;\n"
"}\n"
"\n"
"vec4 RainRand4(uint i)\n"
"{\n"
"    uint a = RainPcg(i);\n"
"    uint b = RainPcg(a);\n"
"    uint c = RainPcg(b);\n"
"    uint d = RainPcg(c);\n"
"    return vec4(uvec4(a, b, c, d) >> 8u) * (1.0 / 16777216.0);\n"
"}\n"
"\n"
"// The stretches of rain of map place c: x its top, y its end, z 1 on a liquid; false: none.\n"
"bool RainColumn(vec2 c, float z, out vec3 f)\n"
"{\n"
"    f = vec3(0.0);\n"
"    vec2 g = floor((c - Map.xy) * Map.z);\n"
"    if (any(lessThan(g, vec2(0.0))) || any(greaterThanEqual(g, MapDim.xy)))\n"
"        return false;\n"
"    ivec4 q = texelFetch(RainMap, ivec2(g), 0);\n"
"    if (q.x == -32768)\n"
"        return false;\n"
"    bool second = q.z != -32768 && z < float(q.y) * Map.w - 1.0 && z < float(q.z) * Map.w;\n"
"    ivec2 s = second ? q.zw : q.xy;\n"
"    f = vec3(float(s.x) * Map.w, float(s.y & ~1) * Map.w, float(s.y & 1));\n"
"    return true;\n"
"}\n"
"\n"
"vec3 RainLitPoint(ivec2 p, int row)\n"
"{\n"
"    ivec2 n = ivec2(MapDim.zw);\n"
"    return texelFetch(RainLight, clamp(p, ivec2(0), n - 1) + ivec2(0, row * n.y), 0).rgb * 2.0;\n"
"}\n"
"\n"
"vec3 RainLit(vec3 p, vec2 c, float ground)\n"
"{\n"
"    vec2 g = (c - Map.xy) * Map.z / MapDim.xy * MapDim.zw - 0.5;\n"
"    ivec2 i = ivec2(floor(g));\n"
"    vec2 t = g - floor(g);\n"
"    float h = clamp((p.z - ground - 24.0) / 136.0, 0.0, 1.0);\n"
"    vec3 low = mix(mix(RainLitPoint(i, 0), RainLitPoint(i + ivec2(1, 0), 0), t.x),\n"
"                   mix(RainLitPoint(i + ivec2(0, 1), 0), RainLitPoint(i + ivec2(1, 1), 0), t.x), t.y);\n"
"    vec3 high = mix(mix(RainLitPoint(i, 1), RainLitPoint(i + ivec2(1, 0), 1), t.x),\n"
"                    mix(RainLitPoint(i + ivec2(0, 1), 1), RainLitPoint(i + ivec2(1, 1), 1), t.x), t.y);\n"
"    vec3 l = mix(low, high, h);\n"
"    int n = int(Tint.w);\n"
"    for (int k = 0; k < n; k++)\n"
"    {\n"
"        vec4 at = Dl[k * 3];\n"
"        vec4 cone = Dl[k * 3 + 2];\n"
"        vec3 d = p - at.xyz;\n"
"        float r = length(d);\n"
"        float a = max(1.0 - r / at.w, 0.0);\n"
"        if (cone.w != 0.0 || cone.xyz != vec3(0.0))\n"
"            a *= 1.0 - smoothstep(0.0, 1.0, cone.w - dot(cone.xyz, d / max(r, 0.001)));\n"
"        l += Dl[k * 3 + 1].rgb * (a * at.w * (1.0 / 256.0));\n"
"    }\n"
"    return l + Flash[0].rgb * 1.2; // (and lightning: it falls from an open sky)\n"
"}\n"
"\n"
"void main()\n"
"{\n"
"    gl_Position = vec4(2.0, 2.0, 2.0, 1.0);\n"
"    vColor = vec4(0.0);\n"
"    vRing = vec3(0.0);\n"
"    uint id = uint(gl_InstanceID) * 2654435761u + uint(Box.w);\n"
"    vec4 r = RainRand4(id);\n"
"    float B = 2.0 * Box.x;\n"
"    int vert = gl_VertexID % 6;\n"
"    vec2 k = vec2((vert == 1 || vert == 2 || vert == 4) ? 1.0 : -1.0, (vert == 2 || vert == 4 || vert == 5) ? 1.0 : -1.0);\n"
"    vec3 f;\n"
"    vec3 low;\n"
"    vec3 high;\n"
"    vec2 c;\n"
"    float fade = 1.0;\n"
"    float wide = Fall.w;\n"
"    if (Mode.z < 0.5)\n"
"    {\n"
"        // A drop: its fall wrapped in the box's height, each time in another place across.\n"
"        int cls = gl_InstanceID & 3;\n"
"        float z0 = (r.x - Part[cls]) * Box.y;\n"
"        float m = floor((EyePos.z - Box.y * 0.4 - z0) / Box.y) + 1.0;\n"
"        float z = z0 + m * Box.y;\n"
"        uint cyc = uint(int(m) + int(Whole[cls])) & 0xffffu;\n"
"        vec4 r2 = RainRand4(id ^ (cyc * 40503u + 77u));\n"
"        vec2 xy = r2.xy * B - Fall.xy * z + Mode.xy;\n"
"        xy = EyePos.xy + mod(xy - EyePos.xy + Box.x, B) - Box.x;\n"
"        c = xy + Fall.xy * z;\n"
"        if (!RainColumn(c, z, f))\n"
"            return;\n"
"        float b = max(z, f.y);\n"
"        float t = min(z + Fall.z * (0.75 + 0.5 * r2.z), f.x);\n"
"        if (t - b < 0.5)\n"
"            return;\n"
"        vec2 slant = Fall.xy + Gust.xy;\n"
"        low = vec3(xy - slant * (b - z), b);\n"
"        high = vec3(xy - slant * (t - z), t);\n"
"        if (Gust.xy != vec2(0.0))\n"
"        {\n"
"            // Slanted otherwise than the map was made: both its ends in the rain, or it would show under a roof's edge.\n"
"            vec3 e;\n"
"            if (!RainColumn(high.xy + Fall.xy * t, t, e) || t < e.y || !RainColumn(low.xy + Fall.xy * b, b, e) || b < e.y - 1.0)\n"
"                return;\n"
"        }\n"
"        wide *= 0.75 + 0.5 * r.y;\n"
"    }\n"
"    else\n"
"    {\n"
"        // A splash: each turn in another place, on whatever the map says the rain ends on there.\n"
"        float turn = Part.x + r.w;\n"
"        float s = fract(turn);\n"
"        uint cyc = uint(int(Whole.x) + int(floor(turn))) & 0xffffu;\n"
"        vec4 r2 = RainRand4(id ^ (cyc * 40503u + 77u));\n"
"        vec2 ce = EyePos.xy + Fall.xy * EyePos.z;\n"
"        c = ce + mod(r2.xy * B - ce + Box.x, B) - Box.x;\n"
"        if (!RainColumn(c, EyePos.z, f) || abs(f.y - EyePos.z) > Box.y)\n"
"            return;\n"
"        vec3 at = vec3(c - Fall.xy * f.y, f.y);\n"
"        int speck = gl_VertexID / 6;\n"
"        if (f.z > 0.5)\n"
"        {\n"
"            // On a liquid: a ring lying on it, growing, three turns long.\n"
"            if (speck > 0)\n"
"                return;\n"
"            turn = (Whole.x + Part.x) / 3.0 + r.w;\n"
"            s = fract(turn);\n"
"            r2 = RainRand4(id ^ (uint(int(floor(turn))) * 40503u + 78u));\n"
"            c = ce + mod(r2.xy * B - ce + Box.x, B) - Box.x;\n"
"            if (!RainColumn(c, EyePos.z, f) || f.z < 0.5 || abs(f.y - EyePos.z) > Box.y)\n"
"                return;\n"
"            at = vec3(c - Fall.xy * f.y, f.y);\n"
"            float R = 9.0 + 5.0 * r2.z;\n"
"            float dist = length(EyePos - at);\n"
"            fade = smoothstep(0.0, 0.12, s) * (1.0 - s) * (1.0 - smoothstep(Box.x * 0.6, Box.x, dist)) * smoothstep(Box.z, Box.z * 2.0, dist);\n"
"            vec3 l = RainLit(at, c, f.y) * Look.x + Look.y;\n"
"            float lum = clamp(max(l.r, max(l.g, l.b)), 0.0, 1.0);\n"
"            vColor = vec4(l * Tint.rgb * 1.1, 0.4 * lum) * (fade * Look.z);\n"
"            vRing = vec3(k, 0.12 + 0.66 * s);\n"
"            gl_Position = fade > 0.01 ? ViewProj * vec4(at + vec3(k * R, 1.0), 1.0) : vec4(2.0, 2.0, 2.0, 1.0);\n"
"            return;\n"
"        }\n"
"        vec4 r3 = RainRand4(id ^ (cyc * 40503u + 991u * uint(speck + 1)));\n"
"        float a = r3.x * 6.2831853;\n"
"        vec3 p = at + vec3(vec2(cos(a), sin(a)) * ((1.5 + 5.0 * r3.y) * s), 0.4 + (4.0 + 8.0 * r3.z) * s * (1.0 - s) * 2.0);\n"
"        low = p;\n"
"        high = p + vec3(0.0, 0.0, 0.01);\n"
"        fade = 1.0 - s * s;\n"
"    }\n"
"    float dist = length(EyePos - low);\n"
"    fade *= smoothstep(Box.z, Box.z * 2.5, dist) * (1.0 - smoothstep(Box.x * 0.75, Box.x, length(EyePos.xy - low.xy)));\n"
"    vec4 p0 = ViewProj * vec4(low, 1.0);\n"
"    vec4 p1 = ViewProj * vec4(high, 1.0);\n"
"    if (fade < 0.01 || p0.w < 1.0 || p1.w < 1.0)\n"
"        return;\n"
"    // Whole pixels across, at least one (fainter for what it lacks), at least as long as it is wide.\n"
"    vec2 s0 = p0.xy / p0.w * 0.5 * SceneViewport.zw;\n"
"    vec2 s1 = p1.xy / p1.w * 0.5 * SceneViewport.zw;\n"
"    vec3 side = normalize(cross(EyePos - low, abs(EyePos.z - low.z) > dist * 0.99 ? vec3(1.0, 0.0, 0.0) : vec3(0.0, 0.0, 1.0)));\n"
"    vec4 pw = ViewProj * vec4(low + side * wide, 1.0);\n"
"    float px = pw.w > 1.0 ? 2.0 * length(pw.xy / pw.w * 0.5 * SceneViewport.zw - s0) : 1.0;\n"
"    fade *= clamp(px, 0.3 + 0.1 * (Mode.w - 1.0), 1.0);\n"
"    px = clamp(floor(px + 0.5), 1.0, Look.w);\n"
"    vec2 along = s1 - s0;\n"
"    float n = length(along);\n"
"    along = n > 0.01 ? along / n : vec2(0.0, 1.0);\n"
"    float more = max(px - n, 0.0) * 0.5;\n"
"    vec2 off = vec2(-along.y, along.x) * (k.x * px * 0.5) + along * (k.y * more);\n"
"    vec4 p = k.y < 0.0 ? p0 : p1;\n"
"    vec3 l = (RainLit(low, c, f.y) * Look.x + Look.y) * Mode.w;\n"
"    float lum = clamp(max(l.r, max(l.g, l.b)), 0.0, 1.0);\n"
"    vColor = vec4(min(l, vec3(1.5)) * Tint.rgb, 0.5 * lum) * (fade * Look.z);\n"
"    gl_Position = p + vec4(off / (0.5 * SceneViewport.zw) * p.w, 0.0, 0.0);\n"
"}\n";

static const char rain_fragment_shader[] =
FRAMEDATA_BUFFER
"\n"
"layout(location = 0) flat in vec4 vColor;\n"
"layout(location = 1) in vec3 vRing;\n"
"layout(location = 0) out vec4 Out;\n"
"void main()\n"
"{\n"
"    if (vRing.z > 0.0)\n"
"    {\n"
"        // two soft crests, as the real ripples' (vr/vr_water.cpp), the inner one weaker\n"
"        float d = length(vRing.xy);\n"
"        vec2 u = (d - vRing.z * vec2(1.0, 0.5)) / vec2(0.11, 0.09);\n"
"        float crest = exp(-u.x * u.x) + 0.5 * exp(-u.y * u.y);\n"
"        if (crest < 0.04 || d > 1.0)\n"
"            discard;\n"
"        Out = vColor * crest;\n"
"        return;\n"
"    }\n"
"    Out = vColor;\n"
"}\n";
// QVR END

////////////////////////////////////////////////////////////////
//
// OIT resolve
//
////////////////////////////////////////////////////////////////

static const char oit_resove_vertex_shader[] =
"void main()\n"
"{\n"
"	ivec2 v = ivec2(gl_VertexID & 1, gl_VertexID >> 1);\n"
"	gl_Position = vec4(vec2(v) * 4.0 - 1.0, 0.0, 1.0);\n"
"}\n";

static const char oit_resove_fragment_shader[] =
"layout(early_fragment_tests) in;\n"
"\n"
"#if MSAA\n"
"	#define Sampler				sampler2DMS\n"
"	#define FetchSample(s, c)	texelFetch(s, c, gl_SampleID)\n"
"#else\n"
"	#define Sampler				sampler2D\n"
"	#define FetchSample(s, c)	texelFetch(s, c, 0)\n"
"#endif\n"
"\n"
"layout(binding=0) uniform Sampler TexAccum;\n"
"layout(binding=1) uniform Sampler TexReveal;\n"
"\n"
"layout(location=0) out vec4 out_fragcolor;\n"
"\n"
"vec3 LinearToGamma(vec3 v)\n"
"{\n"
"#if " QS_STRINGIFY (LINEAR_SPACE_OIT) "\n"
"	return sqrt(max(v, 0.0)); // QVR: above 1 kept for the eyes' float scene (OIT_MAX; a unorm target clamps)\n"
"#else\n"
"	return max(v, 0.0); // QVR: above 1 kept for the eyes' float scene (OIT_MAX; a unorm target clamps)\n"
"#endif\n"
"}\n"
"\n"
"// get the max value between three values\n"
"float max3(vec3 v)\n"
"{\n"
"	return max(max(v.x, v.y), v.z);\n"
"}\n"
"\n"
"void main()\n"
"{\n"
"	ivec2 coords = ivec2(gl_FragCoord.xy);\n"
"	float revealage = FetchSample(TexReveal, coords).r;\n"
"	// Note: we're using the stencil buffer to discard pixels with no contribution\n"
"	//if (revealage >= 0.999)\n"
"	//	discard;\n"
"\n"
"	vec4 accumulation = FetchSample(TexAccum, coords);\n"
"	// suppress overflow\n"
"	if (isinf(max3(abs(accumulation.rgb))))\n"
"		accumulation.rgb = vec3(accumulation.a);\n"
"\n"
"	vec3 average_color = accumulation.rgb / max(accumulation.a, 1e-5);\n"
"	out_fragcolor = vec4(LinearToGamma(average_color), 1.0 - revealage);\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// COMPUTE SHADERS
//
////////////////////////////////////////////////////////////////
//
// Clear indirect draws
//
////////////////////////////////////////////////////////////////

static const char clear_indirect_compute_shader[] =
"layout(local_size_x=64) in;\n"
"\n"
WORLD_DRAW_BUFFER
"\n"
// QVR BEGIN: the ES profile's (C4v): the world's commands, then its lit ones (the whole buffer bound)
"#ifdef QVR_LITSPLIT\n" // QVR BEGIN: the ES profile's (C4v): the world's commands, then its lit ones (the whole buffer bound)
"layout(location=0) uniform int WorldCmds;\n"
"layout(location=1) uniform int LitFirst;\n"
"layout(location=2) uniform int LitCmds;\n"
"#endif\n"
"\n"
// QVR END
"void main()\n"
"{\n"
"	uint thread_id = gl_GlobalInvocationID.x;\n"
// QVR BEGIN: the ES profile's lit split (QVR_LITSPLIT, C4v)
"#ifdef QVR_LITSPLIT\n"
"	if (thread_id < uint(WorldCmds))\n"
"		cmds[thread_id].count = 0u;\n"
"	if (thread_id < uint(LitCmds))\n"
"		cmds[uint(LitFirst) + thread_id].count = 0u;\n"
"#else\n"
"	if (thread_id < uint(cmds.length()))\n"
// QVR END
"		cmds[thread_id].count = 0u;\n"
"#endif\n" // QVR: closes the Quake VR #if above
"}\n";

////////////////////////////////////////////////////////////////
//
// Gather indirect draws
//
////////////////////////////////////////////////////////////////

static const char gather_indirect_compute_shader[] =
"layout(local_size_x=64) in;\n"
"\n"
DRAW_ELEMENTS_INDIRECT_COMMAND
"\n"
"layout(std430, binding=5) restrict readonly buffer DrawIndirectSrcBuffer\n"
"{\n"
"	DrawElementsIndirectCommand src_cmds[];\n"
"};\n"
"\n"
"layout(std430, binding=6) restrict writeonly buffer DrawIndirectDstBuffer\n"
"{\n"
"	DrawElementsIndirectCommand dst_cmds[];\n"
"};\n"
"\n"
"struct DrawRemap\n"
"{\n"
"	uint src_call;\n"
"	uint instance_data;\n"
"};\n"
"\n"
"layout(std430, binding=7) restrict readonly buffer DrawRemapBuffer\n"
"{\n"
"	DrawRemap remap_data[];\n"
"};\n"
"\n"
"#define MAX_INSTANCES " QS_STRINGIFY (MAX_BMODEL_INSTANCES) "u\n"
"\n"
"void main()\n"
"{\n"
"	uint thread_id = gl_GlobalInvocationID.x;\n"
"	uint num_calls = uint(remap_data.length());\n" // QVR: GLSL ES: no implicit int to uint conversion
"	if (thread_id >= num_calls)\n"
"		return;\n"
"	DrawRemap remap = remap_data[thread_id];\n"
"	DrawElementsIndirectCommand cmd = src_cmds[remap.src_call];\n"
"#ifdef GL_ES\n" // QVR: ES 3.1's field is reservedMustBeZero (a nonzero one: undefined); ES has no bindless, whose gl_BaseInstanceARB read it, and these draws have no instanced attribute
"	cmd.baseInstance = 0u;\n"
"#else\n"
"	cmd.baseInstance = remap.instance_data / MAX_INSTANCES;\n"
"#endif\n" // QVR: closes the Quake VR #if above
"	cmd.instanceCount = (remap.instance_data % MAX_INSTANCES) + 1u;\n"
"	if (cmd.count == 0u)\n"
"		cmd.instanceCount = 0u;\n"
"	dst_cmds[thread_id] = cmd;\n"
"}\n";

// QVR BEGIN: the bound path's array twins (vr/vr_worldarrays.cpp): the calls drawn as one, their gathered indices copied
////////////////////////////////////////////////////////////////
//
// QVR: the bound path's array twins (vr/vr_worldarrays.cpp): the calls drawn as one, their gathered indices copied
// one after another (a workgroup a call, in their order), each group's draw command written by its last
//
////////////////////////////////////////////////////////////////

static const char world_arrays_merge_compute_shader[] =
"layout(local_size_x=64) in;\n"
"\n"
DRAW_ELEMENTS_INDIRECT_COMMAND
"\n"
"layout(location=0) uniform int IndexBase; // the destination's first index in its buffer\n"
"layout(std430, binding=5) restrict readonly buffer SrcCmdBuffer { DrawElementsIndirectCommand src_cmds[]; };\n"
"layout(std430, binding=6) restrict writeonly buffer DstCmdBuffer { DrawElementsIndirectCommand dst_cmds[]; };\n"
// geomodbatch: a group's culled commands come first (their offsets summed here: the loop stops at the first runtime
// brush's), then the runtime brushes' (x + 0x80000000) at offsets known when planned (z past the culled ones' sum), their
// count at most the planned one (w's bits 12-30: a plan dispatched a frame later, qfov3, writes inside its own room)
"layout(std430, binding=7) restrict readonly buffer ItemBuffer { uvec4 items[]; }; // x the command (+ 0x80000000: a runtime brush's), y the group's first item, z its indices' start (the group's, past the runtime ones before it), w its group (12 bits), a runtime one's count, + 0x80000000: its last\n"
"layout(std430, binding=8) restrict readonly buffer SrcIndexBuffer { uint src_indices[]; };\n"
"layout(std430, binding=9) restrict writeonly buffer DstIndexBuffer { uint dst_indices[]; };\n"
"\n"
"void main()\n"
"{\n"
"	uint item = gl_WorkGroupID.x;\n"
"	uvec4 it = items[item];\n"
"	uint src = it.x & 0x7fffffffu;\n"
"	uint ofs = it.z;\n"
"	for (uint j = it.y; j < item && items[j].x < 0x80000000u; j++)\n"
"		ofs += src_cmds[items[j].x].count;\n"
"	uint count = src_cmds[src].count, first = src_cmds[src].firstIndex;\n"
"	if (it.x >= 0x80000000u)\n"
"		count = min (count, (it.w >> 12u) & 0x7ffffu);\n"
"	for (uint i = gl_LocalInvocationID.x; i < count; i += 64u)\n"
"		dst_indices[ofs + i] = src_indices[first + i];\n"
"	if (gl_LocalInvocationID.x == 0u && it.w >= 0x80000000u)\n"
"	{\n"
"		DrawElementsIndirectCommand cmd;\n"
"		uint base = items[it.y].z;\n" // (the group's first item's: the group's start either way)
"		cmd.count = ofs + count - base;\n"
"		cmd.instanceCount = 1u;\n"
"		cmd.firstIndex = uint(IndexBase) + base;\n"
"		cmd.baseVertex = 0u;\n"
"		cmd.baseInstance = 0u;\n"
"		dst_cmds[it.w & 0xfffu] = cmd;\n"
"	}\n"
"}\n";


// QVR END
////////////////////////////////////////////////////////////////
//
// Cull/mark: leaf vis/frustum culling, surface backface culling,
// index buffer + draw indirect buffer updates
//
////////////////////////////////////////////////////////////////

static const char cull_mark_compute_shader[] =
"layout(local_size_x=64) in;\n"
"\n"
DRAW_ELEMENTS_INDIRECT_COMMAND
"\n"
"// Note: some old Intel drivers error out on shaders\n"
"// that perform atomic operations on SSBO struct members.\n"
"// As a work-around, we use uints and manual indexing.\n"
"layout(std430, binding=1) buffer DrawIndirectBuffer\n"
"{\n"
"	//DrawElementsIndirectCommand cmds[];\n"
"	uint rawcmds[];\n"
"};\n"
"\n"
"#define CMD_COUNT(base)			rawcmds[base]\n"
// QVR BEGIN: GLSL ES: no implicit int to uint conversion
"#define CMD_INSTANCE_COUNT(base)	rawcmds[base + 1u]\n"
"#define CMD_FIRST_INDEX(base)		rawcmds[base + 2u]\n"
"#define CMD_BASE_VERTEX(base)		rawcmds[base + 3u]\n"
"#define CMD_BASE_INSTANCE(base)	rawcmds[base + 4u]\n"
// QVR END
"#define SIZEOF_CMD					5 /* uints */\n"
"\n"
"layout(std430, binding=2) restrict writeonly buffer IndexBuffer\n"
"{\n"
"	uint indices[];\n"
"};\n"
"\n"
"layout(std430, binding=3) restrict readonly buffer VisBuffer\n"
"{\n"
"	uint vis[];\n"
"};\n"
"\n"
"struct MarkSurface\n"
"{\n"
"	uint packedleafsky; // bit 0=sky; 1..31=leafindex\n"
"	uint surfindex;\n"
"};\n"
"\n"
"layout(std430, binding=4) restrict readonly buffer MarkSurfaceBuffer\n"
"{\n"
"	MarkSurface marksurfs[];\n"
"};\n"
"\n"
"struct Surface\n"
"{\n"
"	vec4	plane;\n"
"	uint	framecount;\n"
"	uint	texnum;\n"
"	uint	numedges;\n"
"	uint	firstvert;\n"
"	vec3	mins;\n"
"	uint	_pad0;\n"
"	vec3	maxs;\n"
"	uint	_pad1;\n"
"};\n"
"\n"
"// Same issue as above\n"
"layout(std430, binding=5) restrict buffer SurfaceBuffer\n"
"{\n"
"	//Surface surfaces[];\n"
"	uvec4 rawsurfaces[];\n"
"};\n"
"\n"
"#define SURF_PLANE(base)			uintBitsToFloat(rawsurfaces[base])\n"
// QVR BEGIN: GLSL ES: no implicit int to uint conversion
"#define SURF_FRAMECOUNT(base)		rawsurfaces[base + 1u].x\n"
"#define SURF_TEXNUM(base)			rawsurfaces[base + 1u].y\n"
"#define SURF_NUMEDGES(base)		rawsurfaces[base + 1u].z\n"
"#define SURF_FIRSTVERT(base)		rawsurfaces[base + 1u].w\n"
"#define SURF_MINS(base)			uintBitsToFloat(rawsurfaces[base + 2u].xyz)\n"
"#define SURF_MAXS(base)			uintBitsToFloat(rawsurfaces[base + 3u].xyz)\n"
// QVR END
"#define SIZEOF_SURFACE				4 /* uvec4s */\n"
"\n"
"layout(std140, binding=1) uniform FrameCullUBO\n"
"{\n"
"	vec4	frustum[4];\n"
"	vec3	vieworg;\n"
"	uint	oldskyleaf;\n"
"	uint	framecount;\n"
// QVR BEGIN: single-pass stereo: the other eye's (else vieworg)
"	vec3	vieworg2; // QVR: single-pass stereo: the other eye's (else vieworg)\n"
"#ifdef QVR_LITSPLIT\n" // QVR BEGIN: the ES profile's split by surface (C4v, r_world.c VR_WorldLitSpheres)
"	uvec4	litinfo; // x the spheres (0: no split), y the first lit command, z the textures split (solid and fences), w the marked faces' bits after vis (its word; 0: none)\n"
"	vec4	litspheres[" QS_STRINGIFY (QVR_WORLD_LIT_SPHERES) "]; // the lights reaching the world: centre, radius\n"
"#endif\n"
// QVR END
"};\n"
"\n"
"void main()\n"
"{\n"
"	uint thread_id = gl_GlobalInvocationID.x;\n"
"	if (thread_id >= uint(marksurfs.length()))\n" // QVR: GLSL ES: no implicit int to uint conversion
"		return;\n"
"	MarkSurface mark = marksurfs[thread_id];\n"
"\n"
"	// sky culling: when r_oldskyleaf is 0, surfaces inside a sky leaf are skipped\n"
"	if ((mark.packedleafsky & 1u) > oldskyleaf)\n"
"		return;\n"
"\n"
"	// vis culling\n"
"	uint leaf = mark.packedleafsky >> 1u;\n"
"#ifdef QVR_LITSPLIT\n" // QVR BEGIN: the ES profile's: a still brush model's face is in no leaf (quest90, r_brush.c)
"	uint visible = 1u; // (an if, not a ?: -- a compiler that reads both sides would read far outside vis)\n"
"	if (leaf != " QS_STRINGIFY (QVR_MARK_STILL) ")\n"
"		visible = vis[leaf >> 5u] & (1u << (leaf & 31u));\n"
"#else\n"
"	uint visible = vis[leaf >> 5u] & (1u << (leaf & 31u));\n"
"#endif\n" // QVR END
"	if (visible == 0u)\n"
"		return;\n"
"\n"
"	uint surfbase = mark.surfindex * uint(SIZEOF_SURFACE);\n"
"\n"
"	// backface culling\n"
"	vec4 surfplane = SURF_PLANE(surfbase);\n"
"	if (dot(surfplane.xyz, vieworg) < surfplane.w && dot(surfplane.xyz, vieworg2) < surfplane.w)\n" // QVR: either eye
"		return;\n"
"\n"
"	// frustum culling\n"
"	vec3 mins = SURF_MINS(surfbase);\n"
"	vec3 maxs = SURF_MAXS(surfbase);\n"
"	for (uint i = 0u; i < 4u; i++)\n"
"	{\n"
"		vec4 plane = frustum[i];\n"
"		vec3 v;\n"
"		v.x = plane.x < 0.0 ? mins.x : maxs.x;\n"
"		v.y = plane.y < 0.0 ? mins.y : maxs.y;\n"
"		v.z = plane.z < 0.0 ? mins.z : maxs.z;\n"
"		if (dot(plane.xyz, v) < plane.w)\n"
"			return;\n"
"	}\n"
"\n"
"	// surfaces can appear in multiple leaves\n"
"	// check if this is the first time this surface has passed culling this frame\n"
"	if (atomicExchange(SURF_FRAMECOUNT(surfbase), framecount) == framecount)\n"
"		return;\n"
"\n"
"	// surface is visible, append its triangles to the index buffer\n"
"	// and update the draw command corresponding to its texture number\n"
"	uint texnum = SURF_TEXNUM(surfbase);\n"
"	uint numedges = SURF_NUMEDGES(surfbase);\n"
"	uint firstvert = SURF_FIRSTVERT(surfbase);\n"
"	uint cmdbase = texnum * uint(SIZEOF_CMD);\n"
// QVR BEGIN: a solid or fence surface a light's sphere touches: to its texture's lit command (C4v)
"#ifdef QVR_LITSPLIT\n" // QVR: a solid or fence surface a light's sphere touches: to its texture's lit command (C4v)
"	if (texnum < litinfo.z)\n"
"	{\n"
"		for (uint l = 0u; l < litinfo.x; l++)\n"
"		{\n"
"			vec4 s = litspheres[l];\n"
"			vec3 d = max(max(mins - s.xyz, s.xyz - maxs), vec3(0.0));\n"
"			if (dot(d, d) <= s.w * s.w)\n"
"			{\n"
"				cmdbase = (litinfo.y + texnum) * uint(SIZEOF_CMD);\n"
"				break;\n"
"			}\n"
"		}\n"
"		// a face with marks on it: the marks' split (R_WorldMarkSplit)\n"
"		if (litinfo.w != 0u && (vis[litinfo.w + (mark.surfindex >> 5u)] & (1u << (mark.surfindex & 31u))) != 0u)\n"
"			cmdbase = (litinfo.y + texnum) * uint(SIZEOF_CMD);\n"
"	}\n"
"#endif\n"
// QVR END
"	// some bsps out there have faces with < 2 edges, which would cause underflow below\n"
"	numedges = max(numedges, 2u);\n"
"	uint ofs = CMD_FIRST_INDEX(cmdbase) + atomicAdd(CMD_COUNT(cmdbase), 3u * (numedges - 2u));\n"
"	for (uint i = 2u; i < numedges; i++)\n"
"	{\n"
"		indices[ofs++] = firstvert;\n"
"		indices[ofs++] = firstvert + i - 1u;\n"
"		indices[ofs++] = firstvert + i;\n"
"	}\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Light clustering
//
////////////////////////////////////////////////////////////////

static const char cluster_lights_compute_shader[] =
"layout(local_size_x=8, local_size_y=8, local_size_z=1) in;\n"
"\n"
FRAMEDATA_BUFFER
LIGHT_BUFFER
"\n"
LIGHT_CLUSTER_IMAGE("writeonly")
"\n"
"layout(std140, binding=1) uniform InputUBO\n"
"{\n"
"	mat4	TransposedProj;\n"
"	mat4	View;\n"
"};\n"
"\n"
"shared vec4 local_lights[MAX_LIGHTS]; // xyz = view space pos; w = radius\n"
"\n"
"vec4 cluster_planes[6]; // view space; facing outside\n"
"vec3 cluster_center;\n"
"vec3 cluster_half_size;\n"
"\n"
"vec4 ExtractFrustumPlane(int axis, float ndcval, float side)\n"
"{\n"
"	vec4 plane = TransposedProj[axis] - ndcval * TransposedProj[3];\n"
"	return inversesqrt(dot(plane.xyz, plane.xyz)) * side * plane;\n"
"}\n"
"\n"
"void ComputeClusterPlanes(uvec3 gid)\n"
"{\n"
"	const float TileSizeX = 2.0 / float(LIGHT_TILES_X);\n"
"	const float TileSizeY = 2.0 / float(LIGHT_TILES_Y);\n"
"	float x0 = -1.0 + float(gid.x) * TileSizeX;\n"
"	float y0 = -1.0 + float(gid.y) * TileSizeY;\n"
"	float z0 = exp2((float(gid.z) - ZLogBias) / ZLogScale);\n"
"	cluster_planes[0] = ExtractFrustumPlane(0, x0,             -1.0);      // left\n"
"	cluster_planes[1] = ExtractFrustumPlane(0, x0 + TileSizeX,  1.0);      // right\n"
"	cluster_planes[2] = ExtractFrustumPlane(1, y0,             -1.0);      // bottom\n"
"	cluster_planes[3] = ExtractFrustumPlane(1, y0 + TileSizeY,  1.0);      // top\n"
"	cluster_planes[4] = vec4(-1.0, 0.0, 0.0,  z0);                         // near\n"
"	cluster_planes[5] = vec4( 1.0, 0.0, 0.0, -z0 * exp2(1.0 / ZLogScale)); // far\n"
"}\n"
"\n"
"float PointPlaneDistance(vec3 p, vec4 plane)\n"
"{\n"
"	return dot(p, plane.xyz) + plane.w;\n"
"}\n"
"\n"
"vec3 IntersectDepthPlane(vec3 dir, float depth)\n"
"{\n"
"	return vec3(depth, (depth / dir.x) * dir.yz);\n"
"}\n"
"\n"
"void ComputeClusterExtents()\n"
"{\n"
"	vec3 bl = cross(cluster_planes[2].xyz, cluster_planes[0].xyz); // bottom-left\n"
"	vec3 tr = cross(cluster_planes[3].xyz, cluster_planes[1].xyz); // top-right\n"
"	float depth_near = cluster_planes[4].w;\n"
"	float depth_far = -cluster_planes[5].w;\n"
"	vec3 p0 = IntersectDepthPlane(bl, depth_near);\n"
"	vec3 p1 = IntersectDepthPlane(bl, depth_far);\n"
"	vec3 p2 = IntersectDepthPlane(tr, depth_near);\n"
"	vec3 p3 = IntersectDepthPlane(tr, depth_far);\n"
"	vec3 cluster_mins = vec3(depth_near, min(min(p0.yz, p1.yz), min(p2.yz, p3.yz)));\n"
"	vec3 cluster_maxs = vec3(depth_far,  max(max(p0.yz, p1.yz), max(p2.yz, p3.yz)));\n"
"	cluster_center = (cluster_mins + cluster_maxs) * 0.5;\n"
"	cluster_half_size = (cluster_maxs - cluster_mins) * 0.5;\n"
"}\n"
"\n"
"bool LightTouchesCluster(vec4 l)\n"
"{\n"
"#if 1\n"
"	vec3 delta = max(abs(l.xyz - cluster_center) - cluster_half_size, 0.0);\n"
"	if (dot(delta, delta) >= l.w * l.w)\n"
"		return false;\n"
"#endif\n"
"#if 0\n"
"	for (int i = 0; i < 6; i++)\n"
"		if (PointPlaneDistance(l.xyz, cluster_planes[i]) > l.w)\n"
"			return false;\n"
"#endif\n"
"	return true;\n"
"}\n"
"\n"
"void main()\n"
"{\n"
"	uvec3 gid = gl_GlobalInvocationID;\n"
"	if (any(greaterThanEqual(gid, uvec3(LIGHT_TILES_X, LIGHT_TILES_Y, LIGHT_TILES_Z))))\n"
"		return;\n"
"	uint numlights = NumLights;\n"
"	if (numlights == 0u)\n"
"	{\n"
"		imageStore(LightClusters, ivec3(gid), uvec4(0u));\n"
"		return;\n"
"	}\n"
"	uint groupsize = gl_WorkGroupSize.x * gl_WorkGroupSize.y * gl_WorkGroupSize.z;\n"
"	uint numpasses = (numlights + (groupsize - 1u)) / groupsize;\n"
"	uint i, j, ofs;\n"
"	for (i = 0u, ofs = 0u; i < numpasses; i++, ofs += groupsize)\n"
"	{\n"
"		uint index = gl_LocalInvocationIndex + ofs;\n"
"		if (index < numlights)\n"
"		{\n"
"			Light l = Lights[index];\n"
QVR_CLUSTER_SPOT_BOUNDS // QVR: a spot light's bounding sphere
"			local_lights[index] = vec4((View * vec4(center, 1.0)).xyz, radius);\n"
"		}\n"
"	}\n"
"	memoryBarrierShared();\n"
"	barrier();\n"
"\n"
"	ComputeClusterPlanes(gid);\n"
"	ComputeClusterExtents();\n"
"\n"
"	uint clustermask[MAX_LIGHTS / 32];\n"
"	for (i = 0u; i < uint(clustermask.length()); i++)\n" // QVR: GLSL ES: no implicit int to uint conversion
"		clustermask[i] = 0u;\n"
"	for (i = 0u; i < numlights; i++)\n"
"		if (LightTouchesCluster(local_lights[i]))\n"
"			clustermask[i >> 5u] |= 1u << (i & 31u);\n"
"	imageStore(LightClusters, ivec3(gid), uvec4(clustermask[0], clustermask[1], 0u, 0u));\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Palette initialization
//
////////////////////////////////////////////////////////////////

static const char palette_init_compute_shader[] =
"layout(local_size_x=128) in;\n"
"\n"
"layout(location=0) uniform int Offset;\n"
"\n"
PALETTE_BUFFER
"\n"
"#ifdef GL_ES\n" // QVR: ES 3.1 has no r8ui images: r32ui there (VR_GLESImageFormat)
"layout(r32ui, binding=0) uniform writeonly uimage3D PaletteLUT;\n"
"#else\n"
"layout(r8ui, binding=0) uniform writeonly uimage3D PaletteLUT;\n"
"#endif\n" // QVR: closes the Quake VR #if above
"\n"
"vec3 sRGBToLinearRGB(vec3 v)\n"
"{\n"
"	return mix(v / 12.92, pow((v + 0.055) / 1.055, vec3(2.4)), greaterThan(v, vec3(0.04045)));\n"
"}\n"
"\n"
"// A perceptual color space for image processing - Bjorn Ottosson\n"
"// https://bottosson.github.io/posts/oklab/ \n"
"vec3 LinearRGBToOKLab(vec3 c)\n"
"{\n"
"	float l = 0.4122214708 * c.r + 0.5363325363 * c.g + 0.0514459929 * c.b;\n"
"	float m = 0.2119034982 * c.r + 0.6806995451 * c.g + 0.1073969566 * c.b;\n"
"	float s = 0.0883024619 * c.r + 0.2817188376 * c.g + 0.6299787005 * c.b;\n"
"\n"
"	float l_ = pow(l, 1./3.);\n"
"	float m_ = pow(m, 1./3.);\n"
"	float s_ = pow(s, 1./3.);\n"
"\n"
"	return vec3(\n"
"		0.2104542553*l_ + 0.7936177850*m_ - 0.0040720468*s_,\n"
"		1.9779984951*l_ - 2.4285922050*m_ + 0.4505937099*s_,\n"
"		0.0259040371*l_ + 0.7827717662*m_ - 0.8086757660*s_\n"
"	);\n"
"}\n"
"\n"
"vec3 NormalizeColor(uvec3 clr8)\n"
"{\n"
"	vec3 clr = vec3(clr8) * (1./255.);\n"
"#if MODE >= 1\n"
"	clr = sRGBToLinearRGB(clr);\n"
"	#if MODE >= 2\n"
"		clr = LinearRGBToOKLab(clr);\n"
"	#endif\n"
"#endif\n"
"	return clr;\n"
"}\n"
"\n"
"float ColorDistanceSquared(vec3 c0, vec3 c1)\n"
"{\n"
"	vec3 delta = c1 - c0;\n"
"#if MODE == 1\n"
"	// Colour metric - Thiadmer Riemersma\n"
"	// https://www.compuphase.com/cmetric.htm \n"
"	float rmean = (c0.r + c1.r) * 0.5;\n"
"	return dot(delta * delta, vec3(2. + rmean, 4., 3. - rmean));\n"
"#elif MODE == 2\n"
"	delta.x *= 1.25; // lightness\n"
"	delta.z *= 1.5;  // blue-yellow\n"
"#endif\n"
"	return dot(delta, delta);\n"
"}\n"
"\n"
"shared vec3 palcolors[256];\n"
"\n"
"void main()\n"
"{\n"
"	uint groupsize = gl_WorkGroupSize.x * gl_WorkGroupSize.y * gl_WorkGroupSize.z;\n"
"	uint numpasses = (256u + (groupsize - 1u)) / groupsize;\n" // QVR: GLSL ES: no implicit int to uint conversion
"	uint i, ofs;\n"
"	for (i = 0u, ofs = 0u; i < numpasses; i++, ofs += groupsize)\n"
"	{\n"
"		uint idx = gl_LocalInvocationIndex + ofs;\n"
"		if (idx < 256u)\n"
"			palcolors[idx] = NormalizeColor(UnpackRGB8(Palette[idx]));\n"
"	}\n"
"	memoryBarrierShared();\n"
"	barrier();\n"
"\n"
"	uvec3 gid = gl_GlobalInvocationID + UnpackRGB8(uint(Offset));\n"
"	vec3 target = NormalizeColor((gid << 1) + (gid >> 6));\n"
"	uint bestidx = 0u;\n" // QVR: GLSL ES: no implicit int to uint conversion
"	float bestdist = 1e+32;\n"
"	for (i = 0u; i < 256u; i++)\n"
"	{\n"
"		vec3 candidate = palcolors[i];\n"
"		float dist = ColorDistanceSquared(target, candidate);\n"
"		if (dist < bestdist)\n"
"		{\n"
"			bestidx = i;\n"
"			bestdist = dist;\n"
"		}\n"
"	}\n"
"	imageStore(PaletteLUT, ivec3(gid), uvec4(bestidx, 0, 0, 0));\n"
"}\n";

////////////////////////////////////////////////////////////////
//
// Palette postprocess (color blending, gamma, contrast)
//
////////////////////////////////////////////////////////////////

static const char palette_postprocess_compute_shader[] =
"layout(local_size_x=64) in;\n"
"\n"
"layout(location=0) uniform vec2 GammmaContrast;\n"
"layout(location=1) uniform vec4 BlendColor;\n"
"\n"
PALETTE_BUFFER
"\n"
"layout(std430, binding=1) restrict writeonly buffer DstPaletteBuffer\n"
"{\n"
"	uint DstPalette[256];\n"
"};\n"
"\n"
"void main()\n"
"{\n"
"	float gamma = GammmaContrast.x;\n"
"	float contrast = GammmaContrast.y;\n"
"	uint idx = gl_GlobalInvocationID.x;\n"
"	if (idx >= 256u)\n"
"		return;\n"
"	vec3 color = vec3(UnpackRGB8(Palette[idx])) * (1./255.);\n"
"	color = mix(color, BlendColor.rgb, BlendColor.a);\n"
"	color *= contrast;\n"
"	color = pow(color, vec3(gamma));\n"
"	uvec3 dst = uvec3(clamp(color, 0., 1.) * 255. + .5);\n"
"	DstPalette[idx] = dst.r | (dst.g << 8) | (dst.b << 16) | 0xff000000u;\n"
"}\n";
