#include "common/constants.glsl"
#ifdef QVR_PROBE_MPNOWORLD // qworld, vr_gles_define's probe: vr_gl_mediump left out of the world's shader
#undef QVR_MP
#define QVR_MP
#endif
#if BINDLESS
	#extension GL_ARB_bindless_texture : require
	#define QVR_WUV(x) (x)
#elif defined(QVR_WORLD_ARRAYS) // the bound path's array twins (vr/vr_worldarrays.cpp): the call's layer in all four
	layout(binding=0) uniform QVR_MP sampler2DArray Tex;
	layout(binding=1) uniform QVR_MP sampler2DArray FullbrightTex;
	layout(binding=3) uniform sampler2DArray NormalTex;
	layout(binding=11) uniform sampler2DArray SpecTex;
	#define QVR_WLAYER_DECL
	float WLayer = 0.0;
	#define QVR_WUV(x) vec3(x, WLayer)
	layout(location=9) flat in float in_layer;
#else
	#define QVR_WUV(x) (x)
	layout(binding=0) uniform QVR_MP sampler2D Tex;
	layout(binding=1) uniform QVR_MP sampler2D FullbrightTex;
	layout(binding=3) uniform sampler2D NormalTex; // QVR
	layout(binding=11) uniform sampler2D SpecTex; // QVR: an external pack's specular map (CF_SPECMAP)
#endif
layout(binding=2) uniform QVR_MP sampler2D LMTex;
layout(binding=9) uniform sampler2D LuxTex; // QVR: the baked light's directions (deluxemaps: r_brush.c), as LMTex
#ifdef QVR_NOLIGHTS
layout(binding=15) uniform QVR_MP sampler2D DlightTex; // QVR: C5g, the dynamic lights summed on the CPU (vr_gl_world_dlmap), as LMTex
#endif

#include "common/framedata.glsl"
#define OIT_MAX SceneTone.x // QVR: translucent faces as bright as opaque ones in the eyes' float scene (a teleporter's view through)
#include "lighting/lights.glsl"
#define LIGHT_CLUSTER_IMAGE_MODE readonly
#include "lighting/cluster_image.glsl"
#define QVR_RETRO_LUT QVR_RETRO_LUT_UNIT_WORLD
#include "common/retro.glsl" // retro textures (vr_retro.h)
#include "lighting/shadows.glsl"
#include "lighting/ao.glsl"
// the calls' and instances' blocks are never read here: not even declared where the driver has few storage
// blocks (std430 blocks count as active by the specification, read or not: with them the lit world has 6)
#ifdef QVR_FEW_STORAGE_BLOCKS
#define QVR_NO_CALL_BLOCKS
#endif
#include "world/calls.glsl"
#include "world/instances.glsl"
// the carved world's boxes (vr/vr_geomod_draw.cpp): the world's own fragment inside one is discarded
// (QVR_WORLD_HOLES_DISCARD, below in main); the solid forms only (the water's and the fences': later)
#if MODE == WORLDSHADER_SOLID
#include "world/holes.glsl"
#endif
#include "common/noise.glsl"
#include "world/liquid.glsl"

layout(location=0) flat in uint in_flags;
layout(location=1) flat in float in_alpha;
layout(location=2) in vec3 in_pos;
#if MODE == WORLDSHADER_ALPHATEST
	layout(location=3) centroid in vec2 in_uv;
#else
	layout(location=3) in vec2 in_uv;
#endif
#ifdef QVR_PROBE_NOCENTROID // vr_gles_define's probe (C4g)
layout(location=4) in vec2 in_lmuv;
#else
layout(location=4) centroid in vec2 in_lmuv;
#endif
layout(location=5) in float in_depth;
#ifdef QVR_NOPERSP_W // QVR: ES without NV_shader_noperspective_interpolation: w-multiplied (vr/vr_glsafe.cpp esHeader)
layout(location=6) in vec2 in_coord_w;
#define in_coord (in_coord_w * gl_FragCoord.w)
#else
layout(location=6) noperspective in vec2 in_coord;
#endif
layout(location=7) flat in QVR_MP vec4 in_styles;
layout(location=8) flat in float in_lmofs;
#if BINDLESS
	layout(location=9) flat in uvec4 in_samplers;
// the world fragment shader's Quake VR inputs
	layout(location=11) flat in uvec4 in_nmsampler; // QVR: the normal map, the specular map
#endif
layout(location=10) flat in float in_glow; // QVR
layout(location=12) flat in float in_pdepth; // QVR: parallax mapping
layout(location=13) flat in vec4 in_uvclamp; // QVR
layout(location=14) flat in vec4 in_detail; // QVR: detail textures (vr/vr_detail.cpp)
layout(location=15) flat in float in_aoself; // QVR: dynamic ambient occlusion's own group (vr/vr_ao.cpp)
layout(location=16) flat in vec4 in_extmat; // QVR: the external maps' numbers (vr/vr_extmaps.cpp)
layout(location=17) in vec3 in_boxpos; // QVR: a held prop's blood (BoxWounds)
layout(location=18) flat in vec4 in_wound; // QVR: its box mask: x its layer + 1 (0 none), yz its size in texels, w the blood's opacity
layout(location=19) flat in vec4 in_retro; // QVR: retro textures (vr_retro.h): xy the texture's Quake size, z the set
#if !defined(GL_ES) && MODE != 2
	layout(location=23) flat in vec2 in_puddle;
#endif
#if MODE == WORLDSHADER_WATER
// the world fragment shader's Quake VR inputs
	layout(location=20) in float in_rim; // QVR: the shoreline foam's distance (LiquidFoam)
#endif
// the world fragment shader's
#ifndef QVR_NOMARKS
layout(location=21) in vec2 in_grime; // QVR: the permanent decals' layer (QVR_PERMDECAL_FUNCTIONS)
layout(location=22) flat in vec2 in_grimepages; // QVR
#endif // the permanent decals' layer (vr/vr_permdecals.cpp)
#ifdef QVR_BOUGHS_LIVE
layout(std140, binding=4) uniform BoughBlock { vec4 BoughParams; vec4 BoughBend[1024]; vec4 BoughRect[1024]; };
layout(location=24) flat in float in_bough;
layout(location=25) in vec2 in_boughuv;
layout(binding=20) uniform sampler2D BoughMap;
#define QVR_HASH12_NAME BoughHash
#include "common/hash12.glsl"
#include "ambient/fire_clock.glsl"
#include "ambient/fire_light.glsl"
vec3 QvrBoughLook(inout vec4 result, vec2 uv, vec2 size)
{
	vec2 at = clamp(in_boughuv * 16.0, 0.5, 15.5) + 16.0 * vec2(mod(in_bough, 32.0), floor(in_bough / 32.0));
	vec4 m = texture(BoughMap, at / 512.0);
	if (m.r + m.g < 0.01)
		return vec3(0.0);
	vec2 texel = floor(uv * size) + in_bough * 7.0;
	float f1 = BoughHash(texel), f2 = BoughHash(texel + 91.7);
	float off = abs(in_boughuv.x - 0.4935);
	bool stem = off < 0.026 && in_boughuv.y > 0.28;
	float row = (in_boughuv.y + off * 0.46) * 8.0, along = clamp((fract(row) - 0.13) / 0.87, 0.0, 1.0);
	bool twig = stem || along <= 0.0;
	if (m.g > (stem ? 0.5 : 0.25 + 0.5 * f1))
	{
		result.a = 0.0;
		return vec3(0.0);
	}
	if (m.r < 0.2 + 0.6 * f2)
		return vec3(0.0);
	float alight = clamp(m.a / m.r, 0.0, 1.0);
	float phase = m.a > 0.02 ? 1.0 - clamp(m.b / m.a, 0.0, 1.0) : 1.0;
	// each column of needles over a twig is a blade of the grass's: its own clock, its fire from the tips to the twig
	vec2 needle = vec2(floor(uv.x * size.x), floor(row)) + in_bough * 7.0;
	float n1 = BoughHash(needle + 13.1);
	vec2 fire = QvrFireClock(phase, n1);
	float above = fire.x * 1.45 - (1.0 - along) - 0.25 * f1;
	result.rgb *= mix(1.0, 0.07, smoothstep(-0.12, 0.05, above));
	if (!twig && above > 0.16 + 0.2 * f2 && fract(f2 * 57.31) > 0.1)
		result.a = 0.0;
	float flick = 0.7 + 0.3 * sin(BoughParams.y * 23.0 + n1 * 41.0 + texel.y * 2.3);
	return QvrFireLight(above, twig ? 1.0 : 0.6, fire, f1, f2, flick, BoughParams.x * alight);
}
#endif // the trees' boughs cut and burnt (vr/vr_treeboughs.cpp)

#define OIT_OUTPUT_OUTPUT_NAME out_fragcolor
#include "common/oit_output.glsl"
#include "common/temporal.glsl" // temporal AA's motion vectors (vr/vr_temporal.cpp)
#include "common/temporal_out.glsl"

// detail, parallax, specular anti-aliasing, the baked light's bumps, the decals
#include "ambient/rainmap.glsl"
#if !defined(GL_ES) && MODE != 2
#define QVR_WET
float WetHash(vec2 p)
{
	vec3 p3 = fract(vec3(p.xyx) * 0.1031);
	p3 += dot(p3, p3.yzx + 33.33);
	return fract((p3.x + p3.y) * p3.z);
}
float WetNoise(vec2 p) // 0..1, smooth: where the ground lies low
{
	vec2 i = floor(p), f = p - i;
	f = f * f * (3.0 - 2.0 * f);
	return mix(mix(WetHash(i), WetHash(i + vec2(1.0, 0.0)), f.x), mix(WetHash(i + vec2(0.0, 1.0)), WetHash(i + vec2(1.0)), f.x), f.y);
}
float WetReach(vec3 p, vec3 n) // 0 dry .. 1 rained on, thinning out over some 20 units: four cells blended and one 12 units to each side
{
	// Mostly every cell it could read says the same: the rows past the cells' have the heights that settle it
	ivec2 cell = ivec2(floor((p.xy + WetFall.xy * p.z - WetMap.xy) * WetMap.z));
	if (all(greaterThanEqual(cell, ivec2(0))) && all(lessThan(cell, ivec2(WetDims.xy))))
	{
		ivec4 reach = texelFetch(WetRain, cell + ivec2(0, int(WetDims.y)), 0); // (vr_rainmap.cpp Reach)
		ivec2 settled = n.z > 0.7 ? reach.xy : reach.zw;
		float z = p.z + 14.0; // (WetCell's)
		if (settled.x == 32767 || z < float(settled.x) * WetMap.w)
			return 0.0;
		if (settled.y != -32767 && z >= float(-settled.y) * WetMap.w)
			return 1.0;
	}
	vec2 q = p.xy + p.z * vec2(0.61, 0.47); // (down a wall too)
	vec2 off = (vec2(WetNoise(q / 26.0), WetNoise(q.yx / 26.0 + 37.0)) - 0.5) * 26.0 + (vec2(WetNoise(q / 8.0), WetNoise(q.yx / 8.0 + 71.0)) - 0.5) * 9.0;
	off -= n.xy * dot(off, n.xy); // (along a wall, not through it)
	vec2 c = (p.xy + off + WetFall.xy * p.z - WetMap.xy) * WetMap.z - 0.5;
	ivec2 g = ivec2(floor(c));
	vec2 t = c - floor(c);
	float r = mix(mix(WetCell(g, p.z), WetCell(g + ivec2(1, 0), p.z), t.x),
	              mix(WetCell(g + ivec2(0, 1), p.z), WetCell(g + ivec2(1, 1), p.z), t.x), t.y);
	float s = 12.0 * WetMap.z;
	vec2 a = abs(n.x) > 0.7 ? vec2(0.0, s) : vec2(s, 0.0), b = abs(n.y) > 0.7 ? vec2(s, 0.0) : vec2(0.0, s);
	return (2.0 * r + WetCell(ivec2(floor(c + 0.5 + a)), p.z) + WetCell(ivec2(floor(c + 0.5 - a)), p.z) +
	        WetCell(ivec2(floor(c + 0.5 + b)), p.z) + WetCell(ivec2(floor(c + 0.5 - b)), p.z)) / 6.0;
}
float WetPool(vec2 at, float h, float much) // 0 dry .. 1 under water: vr_puddles.cpp's wetness(); in_puddle.x the texture's own level (times much, at the wet's edge)
{
	float level = in_puddle.x * mix(0.6, 1.0, much);
	float low = 0.5 + (WetNoise(at / 72.0) * 0.65 + WetNoise(at / 23.0) * 0.35 - 0.5) * max(in_puddle.y, 0.0);
	if (in_puddle.y < 0.0 || LightTweak.w <= 0.0) // (no heights: the water lies in soft patches of its own)
		h = 0.15 + 0.7 * smoothstep(0.2, 0.8, 0.5 * WetNoise(at / 19.0) + 0.5 * WetNoise(at / 7.0));
	return max(smoothstep(0.0, 0.12, level * (low * 1.9 - 0.25) - h + 0.06), 0.8 * smoothstep(0.0, 0.1, level * (1.1 + 0.4 * low) - h)); // (standing; in the joints)
}
#endif
#include "ambient/flash_open.glsl"
#include "world/flash_liquid.glsl"
// detail textures (vr/vr_detail.cpp, vr_detail): a fine grain (stone, metal, wood, grime...) from a texture array,
// multiplied over the world's textures close to the eye. Needs the frame data (Detail).
layout(binding=12) uniform sampler2DArray DetailTex;

// The factor to multiply a texture's colour by (1 on average): d the call's detail (s and t scales, s < 0 the axes
// swapped; the strength; the layer), uv its coordinates (after parallax) and their screen derivatives dx and dy, dist
// the distance from the eye. Full up to Detail.y, gone by Detail.z; a finer octave (Detail.w times, off the coarse
// one's grid) within half those. The layers' mips average to mid-grey: the grain fades as it gets small on screen.
float DetailFactor(vec4 d, vec2 uv, vec2 dx, vec2 dy, float dist)
{
	float fade = 1.0 - smoothstep(Detail.y, Detail.z, dist);
	if (fade <= 0.)
		return 1.0;
	vec2 k = abs(d.xy);
	uv *= k;
	dx *= k;
	dy *= k;
	if (d.x < 0.) // the grain along t
	{
		uv = uv.yx;
		dx = dx.yx;
		dy = dy.yx;
	}
	float g = textureGrad(DetailTex, vec3(uv, d.w), dx, dy).r * 2.0 - 1.0;
	float fine = Detail.w > 0. ? 1.0 - smoothstep(Detail.y * 0.5, Detail.z * 0.5, dist) : 0.0;
	if (fine > 0.)
	{
		float g2 = textureGrad(DetailTex, vec3(uv * Detail.w + vec2(0.37, 0.61), d.w), dx * Detail.w, dy * Detail.w).r * 2.0 - 1.0;
		g = g * (1.0 - 0.3 * fine) + g2 * (0.6 * fine);
	}
	return max(1.0 + g * d.z * Detail.x * fade, 0.0);
}

#include "common/parallax.glsl"
#include "common/specular_aa.glsl"
// blood on a brush model you held (vr/vr_wounds.cpp, "Blood on your props": an ammo or health box, an explosive
// box): its mask has no skin to follow, so it is laid out on its box, six cells (3 x 2: +x -x +y -y +z -z), each the
// side of the box facing that way, its two other axes across it over the box's largest side (q: where in the box from
// its centre, a unit that side). A surface reads the cell of the way it faces most (its normal's largest axis, in the
// model's own frame) and of the side of the centre it is on. Read and dithered as the monsters' masks (WoundsAt):
// sharp, chunky, Quake's reds. x blood, y char, z wet (0 or 1), w the blood's red.
layout(binding=13) uniform sampler2DArray WoundMasks; // QVR: (vr/vr_wounds.cpp)
vec4 BoxWounds(vec3 q, vec4 wi)
{
	vec3 n = abs(cross(dFdx(q), dFdy(q)));
	int a = n.x >= n.y && n.x >= n.z ? 0 : n.y >= n.z ? 1 : 2;
	int r = a * 2 + (q[a] >= 0.0 ? 0 : 1);
	vec2 uv = (a == 0 ? q.yz : a == 1 ? q.xz : q.xy) + 0.5;
	vec2 c = (vec2(float(r % 3), float(r / 3)) + clamp(uv, 0.0, 0.999)) / vec2(3.0, 2.0);
	ivec2 t = ivec2(c * wi.yz);
	vec4 m = texelFetch(WoundMasks, ivec3(t, int(wi.x) - 1), 0);
	if (m.rgb == vec3(0.0))
		return vec4(0.0);
	ivec2 it = t & 3;
#include "common/bayer4.glsl"
	float d = (QVR_BAYER4(it) + 0.5) / 16.0;
	return vec4(step(0.2 + 0.24 * d, m.r), step(0.16 + 0.28 * d, m.g), step(0.06 + 0.4 * d, m.b),
		(m.r > 0.82 ? 29. : m.r > 0.62 ? 39. : 54.) / 255.0);
}
#include "world/decals.glsl"
#include "world/permdecals.glsl"
// the functions reading a texture, twice where the world's textures are in arrays (QVR_WORLD_ARRAYS: the bound
// path's array twins, vr/vr_worldarrays.cpp): for sampler2D, then for sampler2DArray (the layer: WLayer, the call's,
// the same in all four of its arrays). `funcs` names the sampler type QVR_S and wraps each coordinate in QVR_UV().
#define QVR_S sampler2D
#define QVR_UV(x) (x)
// the marks' blood in the textures' relief (after QVR_PERMDECAL_FUNCTIONS; twice: QVR_SAMPLER_TWINS)
// bloodrelief (vr_gore_relief, BloodInfo.y): blood on a texture with heights is a film of its own thickness: thicker in
// the grooves, thin to nearly nothing on what stands out of it, less so in a pool's deep middle. `m` the blood's (or any
// marks') multiplier; `film` how thick it is there, times (1: as it was). Only blood's red is changed, by as much as it
// is red, so that live blood and the same blood baked into the layer look alike. As blocky as the texture (PermDecalsLook).
vec3 BloodRelief(QVR_S tex, vec3 m, vec2 uv, vec2 duvdx, vec2 duvdy, vec2 lq, vec2 tsize, out float film)
{
	film = 1.0;
	float hi = max(m.g, m.b);
	float red = clamp((m.r - hi) * 6.0, 0.0, 1.0);
	if (BloodInfo.y <= 0.0 || red <= 0.0)
		return m;
	vec2 grid = vec2(0.0);
	if (Retro > 0)
	{
		if (RetroP0.w > 0.0 && RetroFar < 1.0)
			grid = RetroGrid;
	}
	else if (PermDecals.x > 2.5 || (PermDecals.x > 1.5 && lq.x > 0.0 && all(lessThan(abs(tsize - lq), vec2(0.5)))))
		grid = tsize;
	vec2 span = (abs(duvdx) + abs(duvdy)) * grid;
	vec2 at = grid.x > 0.0 && max(span.x, span.y) < 1.0 ? (floor(uv * grid) + 0.5) / grid : uv;
	vec2 size = vec2(textureSize(tex, 0).xy);
	float height = textureGrad(tex, QVR_UV(at), duvdx, duvdy).a;
	float around = textureLod(tex, QVR_UV(uv), max(log2(max(size.x, size.y)) - 3.0, 0.0)).a; // (an eighth of the texture)
	float low = clamp((around - height) * 3.0, -1.0, 1.0);
	float deep = smoothstep(0.6, 0.97, 1.0 - hi);
	film = exp2(low * (low > 0.0 ? 0.85 : 1.7 - 0.95 * deep) * BloodInfo.y * red);
	return pow(max(m, vec3(1e-3)), vec3(film));
}
#undef QVR_S
#undef QVR_UV
#ifdef QVR_WORLD_ARRAYS
#ifndef QVR_WLAYER_DECL
#define QVR_WLAYER_DECL
float WLayer = 0.0;
#endif
#define QVR_S sampler2DArray
#define QVR_UV(x) vec3(x, WLayer)
// the marks' blood in the textures' relief (after QVR_PERMDECAL_FUNCTIONS; twice: QVR_SAMPLER_TWINS)
// bloodrelief (vr_gore_relief, BloodInfo.y): blood on a texture with heights is a film of its own thickness: thicker in
// the grooves, thin to nearly nothing on what stands out of it, less so in a pool's deep middle. `m` the blood's (or any
// marks') multiplier; `film` how thick it is there, times (1: as it was). Only blood's red is changed, by as much as it
// is red, so that live blood and the same blood baked into the layer look alike. As blocky as the texture (PermDecalsLook).
vec3 BloodRelief(QVR_S tex, vec3 m, vec2 uv, vec2 duvdx, vec2 duvdy, vec2 lq, vec2 tsize, out float film)
{
	film = 1.0;
	float hi = max(m.g, m.b);
	float red = clamp((m.r - hi) * 6.0, 0.0, 1.0);
	if (BloodInfo.y <= 0.0 || red <= 0.0)
		return m;
	vec2 grid = vec2(0.0);
	if (Retro > 0)
	{
		if (RetroP0.w > 0.0 && RetroFar < 1.0)
			grid = RetroGrid;
	}
	else if (PermDecals.x > 2.5 || (PermDecals.x > 1.5 && lq.x > 0.0 && all(lessThan(abs(tsize - lq), vec2(0.5)))))
		grid = tsize;
	vec2 span = (abs(duvdx) + abs(duvdy)) * grid;
	vec2 at = grid.x > 0.0 && max(span.x, span.y) < 1.0 ? (floor(uv * grid) + 0.5) / grid : uv;
	vec2 size = vec2(textureSize(tex, 0).xy);
	float height = textureGrad(tex, QVR_UV(at), duvdx, duvdy).a;
	float around = textureLod(tex, QVR_UV(uv), max(log2(max(size.x, size.y)) - 3.0, 0.0)).a; // (an eighth of the texture)
	float low = clamp((around - height) * 3.0, -1.0, 1.0);
	float deep = smoothstep(0.6, 0.97, 1.0 - hi);
	film = exp2(low * (low > 0.0 ? 0.85 : 1.7 - 0.95 * deep) * BloodInfo.y * red);
	return pow(max(m, vec3(1e-3)), vec3(film));
}
#undef QVR_S
#undef QVR_UV
#endif
// QVR: the screen derivatives of the baked light's brightness lum, for its bumps (BakedBump): the lightmap's slope
// here, from its luxels in full precision, times how its coordinates change across the screen. dFdx of the filtered
// light itself was 0 between steps of the filter's 8-bit weights (1/256 of a luxel) and of the 8-bit light, and a
// whole step where one fell between two pixels: up close, a grid of dark dashes and rings of them round lights
// (round 15). The slope is the luxels' central differences blended across the cell, so it has no jump at the luxel
// lines (the bilinear light's own slope has: a line in the bumps' light every 16 units); a luxel past the cell whose
// difference disagrees with the cell's own (another face's light beside it in the atlas) isn't used. The luxels are
// gathered (4 reads for the 4 x 4 around, a read per style): their green, relative, for the brightness's.
vec4 LightmapGreen(vec2 uv, float ofs) // 4 luxels' green, all styles: textureGather's order (x 0 1, y 1 1, z 1 0, w 0 0)
{
	if (in_styles.y < 0.)
		return in_styles.x * textureGather(LMTex, uv, 1);
	if (in_styles.z < 0.)
		return in_styles.x * textureGather(LMTex, uv, 1) + in_styles.y * textureGather(LMTex, uv + vec2(ofs, 0.), 1);
	uv.x += ofs; // 3 or 4 styles: the greens of each, in the second block
	return in_styles.x * textureGather(LMTex, uv, 0) + in_styles.y * textureGather(LMTex, uv, 1) +
		in_styles.z * textureGather(LMTex, uv, 2) + in_styles.w * textureGather(LMTex, uv, 3);
}
float LuxelSlope(float outside, float inside, float lum) // at a luxel: the central difference, if its far side agrees
{
	return abs(outside - inside) <= 0.5 * (abs(outside) + abs(inside)) + max(0.1 * lum, 0.008) ? 0.5 * (outside + inside) : inside;
}
// QVR: the baked light's real direction at the pixel (deluxemaps: vr_deluxemap, ShadowFlags 128), from the map's
// .lux (vr_modelload.cpp, VR_FillSurfaceLux): x along the texture's s axis on the face, y the normal n crossed with it, z n.
// That axis is the gradient of the texture coordinate over the face, from the derivatives the bumps' frame comes
// from: exact on flat faces, the same in both eyes, turning with a rotating brush model. Filtered, the direction is
// shorter where its luxels disagree (light from several sides), and leans less. w 0: none (faces without, items).
vec4 LuxDirection(vec2 lmuv, vec3 n, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy)
{
	vec4 lux = textureLod(LuxTex, lmuv, 0.);
	float det = dot(n, cross(dpdx, dpdy));
	vec3 gs = (cross(dpdy, n) * duvdx.x + cross(n, dpdx) * duvdy.x) * (det < 0. ? -1.0 : 1.0); // along s
	if (lux.a < 0.5 || dot(gs, gs) < 1e-30)
		return vec4(0.);
	vec3 t = normalize(gs), d = lux.xyz * 2.0 - 1.0;
	return vec4(t * d.x + cross(n, t) * d.y + n * d.z, 1.0);
}
// The light's direction l for the bumps: at most 50 degrees off the normal n (the shading divides by dot(n, l): a
// light along the wall would divide by nothing; at 60 the lit sides of ridges clipped white; the guess leans 45).
vec3 LuxLight(vec3 n, vec3 l)
{
	float c = max(dot(n, l), 1e-6); // (straight down or none: n, as atan(0, 0) gave)
	vec3 t = l - n * dot(n, l);
	float s2 = dot(t, t);
	// its angle from the normal, atan(s, c), past 50 degrees (0.8727): tan compared without the trigonometry
	if (s2 * (0.6427605 * 0.6427605) >= c * c * (0.7660672 * 0.7660672))
		return n * 0.6427605 + t * (0.7660672 * inversesqrt(max(s2, 1e-8)));
	return (n * c + t) * inversesqrt(c * c + s2); // (cos a, sin a) = (c, s) / |(c, s)|
}
vec2 LightmapLumDerivs(float lum)
{
	vec2 size = vec2(textureSize(LMTex, 0));
	vec2 p = in_lmuv * size - 0.5; // in luxels, from the first's centre
	vec2 dpx = dFdx(p), dpy = dFdy(p);
	vec2 c = floor(p), f = p - c; // the cell: luxels c (a) to c + 1 (e)
	vec4 q0 = LightmapGreen((c + vec2(0., 0.)) / size, in_lmofs); // the 4 x 4 luxels c - 1 to c + 2, in 2 x 2 quads
	vec4 q1 = LightmapGreen((c + vec2(2., 0.)) / size, in_lmofs);
	vec4 q2 = LightmapGreen((c + vec2(0., 2.)) / size, in_lmofs);
	vec4 q3 = LightmapGreen((c + vec2(2., 2.)) / size, in_lmofs);
	float a = q0.y, b = q1.x, d = q2.z, e = q3.w; // the cell's: a b, and d e a row on
	float gx0 = mix(LuxelSlope(a - q0.x, b - a, a), LuxelSlope(q1.y - b, b - a, b), f.x);
	float gx1 = mix(LuxelSlope(d - q2.w, e - d, d), LuxelSlope(q3.z - e, e - d, e), f.x);
	float gy0 = mix(LuxelSlope(a - q0.z, d - a, a), LuxelSlope(q2.y - d, d - a, d), f.y);
	float gy1 = mix(LuxelSlope(b - q1.w, e - b, b), LuxelSlope(q3.x - e, e - b, e), f.y);
	vec2 g = vec2(mix(gx0, gx1, f.y), mix(gy0, gy1, f.x)); // per luxel
	float green = mix(mix(a, b, f.x), mix(d, e, f.x), f.y);
	float lifted = green + AmbientLight.x * 0.5; // ... with the room's own fill light, the value the brightness above is the power of
	g *= lifted > 1e-3 ? lum * LightTweak.x / lifted : 0.0; // relative, as the brightness's (and its contrast's power)
	return vec2(dot(g, dpx), dot(g, dpy));
} // detail, parallax, specular anti-aliasing, the baked light's bumps
#include "common/parallax_depth_out.glsl" // pixel depth offset (vr_parallax_depth_write): PDO 1 in glprogs.world_pdo only (solid, not OIT)
// The ES lite world (VR_GLESWorldLite, C4i; QUEST_OPTIMISATIONS.md 6p): the features the settings turn off taken out of
// the world's main() as constants, so that Adreno compiles none of their code (it pays for an untaken branch's
// registers). Each is a uniform's switch that is then always off: retro textures (vr_retro 0: Retro stays 0), retro
// lighting (vr_retrolight 0), normal maps (vr_normalmaps 0: LightTweak.w 0), the dynamic ambient occlusion
// (vr_ao_dynamic and vr_ao_brush 0: no occluders), caustics (vr_water_caustics 0), detail textures (vr_detail 0). After
// every function, so that only main()'s calls are replaced.
#ifdef QVR_LITE_NORETRO
// vr_gles_define's probe (C4k): the derivatives
// consumed where RetroBegin took them, under a uniform's branch
#if defined(QVR_PROBE_WANCHOR) && defined(QVR_WORLD_ARRAYS)
#define RetroBegin(a, b, c, d, e, f, g) Retro = 0; if (RetroInfo.w > 1e30) WLayer += (c).x + (d).y
#else
// (set in main, not left to its global initializer: C4k,
// QUEST_OPTIMISATIONS.md 6r)
#define RetroBegin(a, b, c, d, e, f, g) Retro = 0
#endif
#endif
#ifdef QVR_LITE_NORETROLIGHT
#define RetroLightBegin(a, b, c, d, e, f)
#define RetroLightmapUV(uv, s) (uv)
#define RetroLightAt(p, b) (p)
#define RetroShadowAt(p, l) (l)
#define RetroLightWorld(a, b, c, d)
#endif
#ifdef QVR_LITE_NOBUMP
vec4 QvrLiteLightTweak() { return vec4(LightTweak.xyz, 0.0); }
#define LightTweak QvrLiteLightTweak()
#endif
#ifdef QVR_LITE_NOAO
#define DynamicAO(p, n, s, c, d) 1.0
#endif
#ifdef QVR_LITE_NOCAUSTICS
#define LiquidCaustics(p, n) 1.0
#endif
#ifdef QVR_LITE_NODETAIL
#define DetailFactor(a, b, c, d, e) 1.0
#endif // the ES lite world's features compiled out of main (VR_GLESWorldLite; QUEST_OPTIMISATIONS.md 6p)
void main()
{
// the Quake VR outputs written first (before any early return)
#if MODE == WORLDSHADER_WATER // first (before any early return)
	QVR_TEMPORAL_WRITE(0.5);
#else
	QVR_TEMPORAL_WRITE(0.0);
#endif
#if QVR_PDO
	gl_FragDepth = gl_FragCoord.z; // QVR: the surface's own, unless the parallax mapping's hit is further
#endif
#ifdef QVR_PROBE_FSCONST // vr_gles_define's probe (vr/vr_glsafe.cpp): a constant magenta
	out_fragcolor = vec4(1.0, 0.0, 1.0, 1.0);
	return;
#endif
#if SHOW_WORLD_NORMALS
	out_fragcolor = vec4(0.5 + 0.5 * normalize(cross(dFdx(in_pos), dFdy(in_pos))), 0.75);
	return;
#endif
// the bound path's array twins (QVR_WORLD_ARRAYS)
#ifdef QVR_WORLD_ARRAYS
	WLayer = in_layer; // QVR
#endif
	QVR_MP vec3 fullbright = vec3(0.);
	vec2 uv = in_uv;
#if MODE == WORLDSHADER_WATER
	uint liquid = LiquidKind(in_flags); // QVR: the waves (vr_water_waves) bend the texture a little
	vec3 waves = LiquidWaves(in_pos, cross(dFdx(in_pos), dFdy(in_pos)), liquid);
	uv = LiquidWarp(uv, liquid) + waves.xy * vec2(0.02, -0.02);
#endif
	vec3 dpdx = dFdx(in_pos), dpdy = dFdy(in_pos); // QVR: the surface's frame, for the normal map (before any discard)
	vec2 duvdx = dFdx(uv), duvdy = dFdy(uv);
#ifdef QVR_PROBE_WIAO // vr_gles_define's probe (C4l): the coordinates' derivatives without dFdx (interpolateAtOffset), the colour read by textureGrad
	duvdx = (interpolateAtOffset(in_uv, vec2(0.25, 0.0)) - interpolateAtOffset(in_uv, vec2(-0.25, 0.0))) * 2.0;
	duvdy = (interpolateAtOffset(in_uv, vec2(0.0, 0.25)) - interpolateAtOffset(in_uv, vec2(0.0, -0.25))) * 2.0;
#endif
	vec3 facing = normalize(cross(dpdx, dpdy)); // QVR: the surface's normal, towards the viewer
	facing = dot(facing, EyePos - in_pos) < 0. ? -facing : facing;
	QVR_MP vec3 specular_light = vec3(0.); // QVR: dynamic lights' sheen, added over the texture
	QVR_MP vec3 specular_map = vec3(1.); // QVR: an external pack's specular map's colour here (QVR_WORLD_FS_LIGHT)
// the carved world's boxes (vr/vr_geomod_draw.cpp): the world's own solid fragment inside one is discarded.
// After the derivatives above (their convention), before any texture read below
#if MODE == WORLDSHADER_SOLID
#include "world/holes_discard.glsl"
#endif
#if BINDLESS
	sampler2D NormalTex = sampler2D(in_nmsampler.xy); // QVR
	sampler2D SpecTex = sampler2D(in_nmsampler.zw); // QVR
	sampler2D Tex = sampler2D(in_samplers.xy);
	sampler2D FullbrightTex = sampler2D(in_samplers.zw); // the texture itself without a fullbright one
#endif
	// QVR: parallax occlusion mapping (vr_parallax) moves where the textures are read; their mip level is still
	// the surface's (the moved coordinates jump where the height field hides itself)
	vec2 puv = uv;
#ifdef QVR_PROBE_WNOPF // vr_gles_define's probe (C4k): the coordinates no longer the input's own (a uniform's branch that never moves them)
	if (RetroInfo.w > 1e30)
		puv = uv = uv + 1.0;
#endif
#ifndef QVR_PROBE_NORETRO // vr_gles_define's probe (C4e): no retro textures' start
	RetroBegin(in_retro.z, in_retro.xy, duvdx, duvdy, dpdx, dpdy, facing); // retro textures (vr_retro.h; Retro 0: none); before the carved decals (their retro style's blocks)
#endif
#ifdef QVR_PROBE_RETRO // vr_gles_define's probe (C4f): red the pixel's retro set, green the call's, blue retro on (RetroInfo.x)
	out_fragcolor = vec4(Retro > 0 ? 1.0 : 0.0, in_retro.z > 0.0 ? 1.0 : 0.0, RetroInfo.x > 0.0 ? 1.0 : 0.0, 1.0);
	return;
#endif
#ifdef QVR_PROBE_LUTI // vr_gles_define's probe (C4f): the palette table's index for the texture's colour (grey), red where it is over 255
	{
		uint li = texelFetch(RetroLUT, ivec3(clamp(textureLod(Tex, QVR_WUV(uv), 0.0).rgb, 0.0, 1.0) * 127.0 + 0.5), 0).x;
		out_fragcolor = li > 255u ? vec4(1.0, 0.0, 0.0, 1.0) : vec4(vec3(float(li) / 255.0), 1.0);
		return;
	}
#endif
#ifdef QVR_PROBE_UV // vr_gles_define's probe (C4f): the texture coordinates (red, green: their fractions), blue retro lighting on
	out_fragcolor = vec4(fract(in_uv), RetroLight[2].w > 0. ? 1.0 : 0.0, 1.0);
	return;
#endif
#ifdef QVR_PROBE_LOD0 // vr_gles_define's probe (C4f): the texture's top level, nothing else
	out_fragcolor = vec4(textureLod(Tex, QVR_WUV(uv), 0.0).rgb, 1.0);
	return;
#endif
#if MODE == WORLDSHADER_SOLID
#if defined(QVR_PROBE_NOPARALLAX) || defined(QVR_LITE_NOPARALLAX) // vr_gles_define's probe (C4e); the ES lite world (C4g: VR_GLESWorldLite): no parallax code
	bool parallax = false; // (a carved decal sets it: its moved coordinates read with textureGrad)
#else
// parallax: the instance's depth (was: the fullbright flag test here)
	bool parallax = in_pdepth > 0.; // the instance's depth: the world's, an item box's (vr_parallax_items)
#endif
	ParallaxPlane = Parallax3.x; // QVR: where the polygon sits in the relief (1: its bottom, vr_lighting.cpp)
	if (parallax)
		puv = ParallaxUV(NormalTex, uv, duvdx, duvdy, dpdx, dpdy, facing, in_pos - EyePos, in_pdepth, Parallax.z, in_uvclamp);
#if QVR_PDO
	if (ParallaxDist != 0. && Parallax2.w > 0.) // QVR: the hit's depth (bounded by the pre-pass's: glprogs.world_depth_pdo; nearer: raised)
		gl_FragDepth = ParallaxFragDepth(ViewProj, in_pos, normalize(in_pos - EyePos), ParallaxDist, (in_flags & CF_USE_POLYGON_OFFSET) != 0u);
#endif
#if defined(QVR_PROBE_NOCARVE) || defined(QVR_LITE_NOCARVE) || defined(QVR_NOMARKS) // vr_gles_define's probe (C4e); the ES lite world (C4g): no carved decals' code
	const bool carve_on = false;
	const vec3 carve_bend = vec3(0.), carve_light = vec3(0.);
	const float carve_dark = 1.;
#else
// the carved decals (QVR_DECAL_FUNCTIONS' CarveAt; the solid world's, before its textures are read): where a
// crater's floor or wall is seen through the pixel the textures are read from instead (puv moved on, as the parallax
// mapping moves it: the decals and the permanent layer then follow it as they follow that), its normal bent for the
// lights (QVR_WORLD_FS_LIGHT), its colour darkened (QVR_WORLD_FS_DECALS).
// The world's faces no mark reaches (QVR_NOMARKS: glprogs.world_unlit_nomarks, r_world_marksplit.c): the
// marks' code left out of the program (the crater's walk, the live marks, the permanent layer, the blood's relief and
// sheen). On those faces it finds nothing, and its mere presence cost the Quest 2.15 ms of 14.0 in the hub.
	bool carve_on = false;
	vec3 carve_bend = vec3(0.), carve_light = vec3(0.);
	float carve_dark = 1.;
	if (DecalCarve.x > 0.0 && DecalClock.z > 0.0 && in_retro.w > 0.5)
	{
		vec3 carve_pos = parallax ? in_pos + ParallaxShiftWorld(puv - uv, duvdx, duvdy, dpdx, dpdy) : in_pos;
		vec3 carve_shift;
		vec2 carve_grid = Retro > 0 && RetroP0.w > 0.0 ? RetroGrid : in_retro.xy; // (the retro style's blocks: the retro textures', else the texels)
		carve_on = CarveAt(carve_pos, in_pos, facing, dpdx, dpdy, puv, duvdx, duvdy, carve_grid, carve_shift, carve_bend, carve_dark, carve_light);
		if (carve_on)
		{
			puv += WorldShiftUV(carve_shift, duvdx, duvdy, dpdx, dpdy);
			parallax = true;
		}
	} // the carved decals (vr/vr_decals.cpp): their craters move where the textures are read, as parallax does
#endif
#else
	const bool parallax = false; // no parallax mapping here
	const bool carve_on = false;
	const vec3 carve_bend = vec3(0.), carve_light = vec3(0.);
	const float carve_dark = 1.;
#endif
	bool rl_lightmapped = (in_flags & CF_NOLIGHTMAP) == 0u; // retro lighting (vr_retrolight.h): the face's texel grid (its lightmap's, less 8)
	if (RetroLight[2].w > 0.)
	{
		vec2 rl_t = rl_lightmapped ? in_lmuv * (vec2(textureSize(LMTex, 0).xy) * 16.) - 8.0 : in_uv * in_retro.xy;
		RetroLightBegin(rl_t, dFdx(rl_t), dFdy(rl_t), dpdx, dpdy, RetroLight[0]);
	}
	if ((in_flags & CF_USE_FULLBRIGHT) != 0u) // parallax: the moved coordinates
		fullbright = Retro > 0 ? RetroSample(FullbrightTex, puv, duvdx, duvdy, false).rgb : parallax ? textureGrad(FullbrightTex, QVR_WUV(puv), duvdx, duvdy).rgb : texture(FullbrightTex, QVR_WUV(uv)).rgb;
	QVR_MP vec4 result;
	if (Retro > 0)
		result = RetroSample(Tex, puv, duvdx, duvdy, true);
	else
	{
#if defined(QVR_PROBE_WIAO)
	result = textureGrad(Tex, QVR_WUV(puv), duvdx, duvdy);
#elif DITHER >= 2
	if (parallax)
		result = textureGrad(Tex, QVR_WUV(puv), duvdx * 0.5, duvdy * 0.5); // QVR: a mip bias of -1
	else
		result = texture(Tex, QVR_WUV(uv), -1.0);
#elif DITHER
// parallax: the relief's texture coordinates
	if (parallax)
		result = textureGrad(Tex, QVR_WUV(puv), duvdx * 0.70710678, duvdy * 0.70710678); // QVR: -0.5
	else
		result = texture(Tex, QVR_WUV(uv), -0.5);
#else
// vr_gles_define's probe (C4k): the level from main()'s derivatives, read by textureLod
	if (parallax)
		result = textureGrad(Tex, QVR_WUV(puv), duvdx, duvdy); // QVR
	else
		result = texture(Tex, QVR_WUV(uv));
#endif
	}
// carvetex -- a carved inside's tuned look (vr/vr_geomod_rock.cpp VR_GeomodCallLook): its saturation, then its
// contrast about its mean and its brightness as one scale and offset. Only a call that names a look pays for it
// (questr29b: a flat vec3 varying and its compare on every world fragment were 0.4-0.9 ms of the Quest's GPU): its
// flags, a varying the shader had, name the look's row in the frame data
	if ((in_flags & QVR_CF_LOOK) != 0u)
	{
		vec3 look = CarveLook[((in_flags & QVR_CF_LOOK) >> 8) - 1u].xyz;
		result.rgb = max(mix(vec3(dot(result.rgb, vec3(0.299, 0.587, 0.114))), result.rgb, look.x) * look.y + look.z, 0.0);
	}
#ifdef QVR_PROBE_WLOD // vr_gles_define's probe (C4k): the level from main()'s derivatives, read by textureLod
	{
#ifdef QVR_PROBE_WLODFRESH // (the derivatives taken again here)
		vec2 wts = vec2(textureSize(Tex, 0).xy), wdx = dFdx(in_uv) * wts, wdy = dFdy(in_uv) * wts;
#else
		vec2 wts = vec2(textureSize(Tex, 0).xy), wdx = duvdx * wts, wdy = duvdy * wts;
#endif
		result = textureLod(Tex, QVR_WUV(uv), max(0.5 * log2(max(dot(wdx, wdx), dot(wdy, wdy))), 0.0));
	}
#endif
#ifdef QVR_PROBE_CUT1 // vr_gles_define's probe (C4e): the world's fragment shader cut here
	out_fragcolor = result;
	return;
#endif
#if MODE == WORLDSHADER_ALPHATEST
#ifdef QVR_BOUGHS_LIVE // a tree's bough cut or burnt (vr/vr_treeboughs.cpp)
	vec3 boughfire = in_bough >= 0.0 ? QvrBoughLook(result, in_uv, vec2(textureSize(Tex, 0).xy)) : vec3(0.0);
#endif
	// QVR: alpha to coverage (vr_alpha_coverage with MSAA: ShadowFlags 64; opaque draws): the alpha sharpened to
	// about a pixel's width round the cutoff gives the samples covered (smooth edges); without it, Quake's test
	float coverage = (result.a - 0.666) / max(fwidth(result.a), 1e-4) + 0.5;
	bool a2c = (ShadowFlags & 64u) != 0u && in_alpha >= 1.0;
	if (coverage < (a2c ? 0.0 : 0.5))
		discard;
#endif
// detail textures close by; a liquid's unlit texture
// detail textures close by; a liquid's unlit texture
#if MODE != WORLDSHADER_WATER && !DITHER
	bool detail_on = Detail.x > 0. && in_detail.z > 0. && (Retro <= 0 || RetroP2.z > 0.); // QVR: detail textures close by (vr/vr_detail.cpp); none where a retro set keeps none of the grain
#if MODE == WORLDSHADER_SOLID
	detail_on = detail_on && result.a > 0.; // not on fullbright texels (alpha 0)
#endif
	if (detail_on) // (the mixes below, by 0..1, give a factor of 1 where they are by 0: the reads skipped there)
	{
		float detail = DetailFactor(in_detail, puv, duvdx, duvdy, distance(in_pos, EyePos));
		if (Retro > 0) // QVR: retro textures keep as much of the grain as their set says (vr_retro.h)
			detail = mix(1.0, detail, RetroP2.z);
#if MODE == WORLDSHADER_SOLID
		detail = mix(1.0, detail, result.a);
#endif
		result.rgb *= detail;
	}
#endif
#if MODE == WORLDSHADER_WATER
	vec3 liquid_tex = result.rgb; // QVR: unlit (lava glows)
#endif // detail textures close by; a liquid's unlit texture
// a held prop's blood (BoxWounds) on its texture, before its light: char, blood (as much as vr_wounds_blood_alpha
// leaves of the texture), wet darker; its fullbrights covered
#if MODE == WORLDSHADER_SOLID
	if (in_wound.x > 0.5)
	{
		vec4 bw = BoxWounds(in_boxpos, in_wound);
		float lum = dot(result.rgb, vec3(0.3, 0.59, 0.11));
		result.rgb = mix(result.rgb, vec3(0.26, 0.2, 0.15) * (0.35 + 0.9 * lum), bw.y);
		result.rgb = mix(result.rgb, vec3(bw.w, 0.0, 0.0) * (0.75 + 0.5 * lum), bw.x * in_wound.w);
		result.rgb *= 1.0 - 0.5 * bw.z;
		fullbright *= 1.0 - max(bw.x, bw.y);
	}
#endif // a held prop's blood (vr/vr_wounds.cpp)
// the decals on the world's own surfaces (QVR_DECAL_FUNCTIONS) on its texture, before its light: the world's
// instance only (Instance.retro.w, R_InitBModelInstance), not brush models (the meshes were laid on the world alone);
// its fullbrights and sheen covered as much. Then the permanent decals' layer (QVR_PERMDECAL_FUNCTIONS), the world's
// faces and its brush models' (the faces laid out: 4096 + 1 at least, both counts; where the parallax mapping moved the
// texture to)
#if MODE == WORLDSHADER_SOLID && !defined(QVR_NOMARKS)
	QVR_MP vec3 decal_mod = vec3(carve_dark); // (1: not carved here, QVR_WORLD_FS_CARVE)
	float blood_wet = 0.0; // QVR: wet/glossy blood sheen (BloodSheen)
	float blood_thick = 0.0; // QVR: liquid thickness for dynamic meniscus relief normal
	QVR_MP vec3 live_other = vec3(1.0), live_bm = vec3(1.0);
	float live_bc = 0.0, live_bf = 0.0, perm_bc = 0.0;
	result.rgb *= carve_dark;
	fullbright *= carve_dark;
	if (DecalClock.z > 0.0 && in_retro.w > 0.5)
	{
		vec3 decal_pos = parallax ? in_pos + ParallaxShiftWorld(puv - uv, duvdx, duvdy, dpdx, dpdy) : in_pos;
		live_other = DecalsAt(decal_pos, in_pos, facing, dpdx, dpdy, live_bm, live_bc, live_bf);
	}
	vec2 grime_dx = dFdx(in_grime), grime_dy = dFdy(in_grime);
	vec4 perm = vec4(1.0, 1.0, 1.0, 0.0);
	if (PermDecals.x > 0.0 && in_grimepages.y > 4096.5)
	{
		vec2 grime = parallax ? in_grime + ParallaxShiftWorld(puv - uv, duvdx, duvdy, vec3(grime_dx, 0.0), vec3(grime_dy, 0.0)).xy : in_grime;
		perm = PermDecalsLook(grime, in_grimepages, grime_dx, grime_dy, puv, duvdx, duvdy, in_retro.xy, vec2(textureSize(Tex, 0).xy));
		if (perm.w > 0.5)
			perm_bc = clamp((perm.r - max(perm.g, perm.b)) * 3.0, 0.0, 1.0) * smoothstep(0.06, 0.26, 1.0 - max(perm.g, perm.b));
	}
	// Seamless liquid union: where live blood is present, min() with perm.rgb so live + baked blood never double-darkens.
	QVR_MP vec3 blood_union = mix(perm.rgb, min(live_bm, perm.rgb), step(0.001, live_bc));
	vec3 blood_flat = blood_union; // (its surface lies level over the relief: the meniscus' thickness is this one's)
	float blood_film = 1.0;
#ifndef QVR_LITE_NOPARALLAX
	blood_union = BloodRelief(NormalTex, blood_union, puv, duvdx, duvdy, in_retro.xy, vec2(textureSize(Tex, 0).xy), blood_film);
#endif
	QVR_MP vec3 total_marks = live_other * blood_union;
	result.rgb *= total_marks;
	fullbright *= total_marks;
	decal_mod *= total_marks;
	if (PermDecals.w > 0.5 && perm.w > 0.5) // vr_permdecal_show: the pages unlit, green, their marks on them
	{
		result.rgb = vec3(0.0);
		fullbright = perm.rgb * vec3(0.6, 1.0, 0.6);
	}
	if (BloodSheen.w > 0.5)
	{
		float bc = max(live_bc, perm_bc);
		blood_thick = bc * smoothstep(0.05, 0.85, 1.0 - max(blood_flat.g, blood_flat.b));
		blood_wet = mix(BloodSheen.x, BloodSheen.y, clamp(live_bf, 0.0, 1.0)) * bc * clamp(blood_film, 0.3, 1.2); // (what stands out of it is drier)
	}
#else
	const vec3 decal_mod = vec3(1.0);
	const float blood_wet = 0.0;
	const float blood_thick = 0.0;
#endif // the decals on the world (vr/vr_decals.cpp)
#ifdef QVR_PROBE_CUT2 // vr_gles_define's probe (C4e): the world's fragment shader cut here
	out_fragcolor = result;
	return;
#endif

	vec2 lmuv = in_lmuv;
#if DITHER
	vec2 lmsize = vec2(textureSize(LMTex, 0).xy) * 16.;
	lmuv = (floor(lmuv * lmsize) + 0.5) / lmsize;
#endif // DITHER
	if (rl_lightmapped && RetroLight[1].x > 0.) // retro lighting: the lightmap on its blocky grid (vr_retrolight.h)
		lmuv = RetroLightmapUV(lmuv, vec2(textureSize(LMTex, 0).xy) * 16.);
	QVR_MP vec4 lm0 = textureLod(LMTex, lmuv, 0.);
#ifdef QVR_PROBE_LM // vr_gles_define's probe (C4f): the lightmap's first style as read
	out_fragcolor = vec4(lm0.rgb, 1.0);
	return;
#endif
	QVR_MP vec3 total_light;
	if (in_styles.y < 0.) // single style fast path
		total_light = in_styles.x * lm0.xyz;
	else
	{
		QVR_MP vec4 lm1 = textureLod(LMTex, vec2(lmuv.x + in_lmofs, lmuv.y), 0.);
		if (in_styles.z < 0.) // 2 styles
		{
			total_light =
				in_styles.x * lm0.xyz +
				in_styles.y * lm1.xyz;
		}
		else // 3 or 4 lightstyles
		{
			QVR_MP vec4 lm2 = textureLod(LMTex, vec2(lmuv.x + in_lmofs * 2., lmuv.y), 0.);
			total_light = vec3
			(
				dot(in_styles, lm0),
				dot(in_styles, lm1),
				dot(in_styles, lm2)
			);
		}
	}
#ifdef QVR_PROBE_CUT3 // vr_gles_define's probe (C4e): the world's fragment shader cut here
	out_fragcolor = vec4(result.rgb * total_light * 2.0, 1.0);
	return;
#endif
#ifdef QVR_PROBE_CUT3T // vr_gles_define's probe (C4g): the texture alone at CUT3, the light kept live
	out_fragcolor = vec4(result.rgb, 1.0);
	if (total_light.r == 12345.678)
		out_fragcolor.rgb = total_light;
	return;
#endif

// light contrast, normal maps in the baked light, specular
// light contrast, normal maps in the baked light, specular
	if (LightTweak.x != 1. || AmbientLight.x > 0.) // QVR: the room's own fill light first (vr_ambient_light: a share of Quake's full light added to the lightmap), then the contrast about Quake's full light (vr_light_contrast): darker shade, lamps as bright
	{
		QVR_MP vec3 lt_x = max(total_light, vec3(0.)) * 2.0 + AmbientLight.x;
#ifdef QVR_PROBE_OLDPOW // qworld, vr_gles_define's probe: the pow as before
		total_light = 0.5 * pow(lt_x, vec3(LightTweak.x));
#else
		total_light = 0.5 * (LightTweak.x == 2.5 ? lt_x * lt_x * sqrt(lt_x) : pow(lt_x, vec3(LightTweak.x))); // qworld: the default contrast without the three pow (6 transcendentals a pixel)
#endif
	}

	// QVR: the normal bent by the normal map (vr_normalmaps), for the baked light and the dynamic lights
	vec3 bumped = facing;
	vec3 luxdir = vec3(0.); // QVR: the baked light's real direction (deluxemaps), for its bumps and sheen; 0: none
#if MODE != WORLDSHADER_WATER
	if (LightTweak.w > 0.)
	{
		bumped = BumpedNormal(NormalTex, puv, duvdx, duvdy, dpdx, dpdy, facing, in_extmat.x);
		if (LightTweak.y > 0.)
		{
			vec4 lux = (ShadowFlags & 128u) != 0u ? LuxDirection(lmuv, facing, duvdx, duvdy, dpdx, dpdy) : vec4(0.);
			if (lux.w > 0.) // QVR: from where the light comes from (as BakedBump: as bright as before on the flat)
			{
				luxdir = LuxLight(facing, lux.xyz);
				total_light *= max(mix(1.0, max(dot(bumped, luxdir), 0.0) / dot(facing, luxdir), LightTweak.y), 0.0);
			}
			else
			{
				float lum = dot(total_light, vec3(1.0 / 3.0));
#if MODE == WORLDSHADER_ALPHATEST
				vec2 dlum = vec2(0.); // no derivatives after the discard
#else
				vec2 dlum = LightmapLumDerivs(lum); // QVR: not dFdx(lum): stepped (see there)
#endif
				total_light *= BakedBump(facing, bumped, dpdx, dpdy, lum, dlum); // guessed from where it brightens
			}
		}
	}
	if (carve_on) // QVR: a carved decal's crater (QVR_WORLD_FS_CARVE) in the baked light, from where it comes (deluxemaps), else
	{ // from its side towards the light that reaches it; then its normal for the dynamic lights and the sheen
		vec3 carve_n = normalize(facing + carve_bend);
		vec3 carve_l = luxdir;
		if (carve_l == vec3(0.))
		{
			vec4 carve_lux = (ShadowFlags & 128u) != 0u && (LightTweak.w <= 0. || LightTweak.y <= 0.) ? LuxDirection(lmuv, facing, duvdx, duvdy, dpdx, dpdy) : vec4(0.);
			carve_l = carve_lux.w > 0. ? LuxLight(facing, carve_lux.xyz) : carve_light;
		}
		float carve_f = max(dot(carve_n, carve_l), 0.0) / max(dot(facing, carve_l), 0.2);
		total_light *= mix(1.0, clamp(carve_f, 0.15, 1.8), 0.85);
		bumped = normalize(bumped + carve_bend);
	}
	total_light *= LiquidCaustics(in_pos, facing); // QVR: under water (vr_water_caustics)
	total_light *= DynamicAO(in_pos, AONormal(facing, luxdir), in_aoself, in_coord, in_depth); // QVR: what moves darkens the baked light near it (vr/vr_ao.cpp)
	if (AmbientLight.y > 0.) // QVR: a ceiling for the baked light (vr_light_cap): the brightest channel above the knee eased into the cap, the hue kept
	{
		float cap_m = max(total_light.r, max(total_light.g, total_light.b)) * 2.0;
		float cap_knee = AmbientLight.y * (1.0 - AmbientLight.z);
		if (cap_m > cap_knee)
		{
			float cap_room = max(AmbientLight.y - cap_knee, 1e-4);
			total_light *= (cap_knee + cap_room * (1.0 - exp(-(cap_m - cap_knee) / cap_room))) / cap_m;
		}
	}
#else
	bumped = LiquidNormal(waves, facing); // QVR: the waves', for the lights' glints
#endif
#if MODE == WORLDSHADER_ALPHATEST
	SpecularAA(0.0); // QVR: the normal map's spread only (no derivatives after the discard)
#else
	SpecularAA(Parallax.w > 0. ? NormalSpread(bumped) : 0.0); // QVR: the sheen's lobe widened by the bumps under the pixel (vr_specular_aa)
#endif
#if MODE != WORLDSHADER_WATER
	if ((in_flags & CF_SPECMAP) != 0u) // QVR: an external pack's specular map (vr/vr_extmaps.cpp): the sheen's colour and
	{ // brightness per texel, its lobe narrowed by the .mat's hardness (as bright on the whole)
		specular_map = RetroAux(SpecTex, puv, duvdx, duvdy).rgb * in_extmat.y; // (the retro textures' blocks: vr_retro.h)
		float hard = SpecLobe.x * in_extmat.z;
		SpecLobe = vec2(hard, SpecLobe.y * (hard + 1.0) / (SpecLobe.x + 1.0));
	}
#endif
// After the normal map and the specular map, before the baked light's sheen (QVR_WORLD_FS_LIGHT): the texture darker,
// its bumps drowned where water stands, the sheen's lobe (SpecLobe) tighter and stronger, the sky and the lights on it.
#ifdef QVR_WET
	float wet_film = 0.0; // how much water lies on it, for its sheen (QVR_WORLD_FS_WET_SHEEN)
	float wet_pool = 0.0; // ... standing in it
	vec3 wet_sky = vec3(0.0); // the sky's and the lights' reflections
	vec3 wet_up = facing; // the water's own normal: level on gentle ground, whatever way each of its triangles leans (no seams)
	if (AmbientLight.w > 0.0)
	{
		wet_up = normalize(mix(facing, vec3(0.0, 0.0, 1.0), smoothstep(0.55, 0.85, facing.z)));
		float wet_side = 0.3 + 0.7 * max(dot(facing.xy, -WetFall.zw), 0.0);
		float wet_face = facing.z > 0.0 ? mix(wet_side, 1.0, smoothstep(0.1, 0.6, facing.z)) : mix(wet_side, 0.0, smoothstep(0.05, 0.4, -facing.z));
		vec3 wet_at = floor(in_pos + facing * 0.25) + 0.5; // (whole units)
		float wet_near = wet_face > 0.0 ? WetReach(wet_at + facing * ((1.0 - abs(facing.z)) / WetMap.z), facing) : 0.0;
		float wet_reach = wet_face * smoothstep(0.35, 0.9, wet_near); // (the rest of the way out: only damp)
		if (wet_near > 0.0)
		{
			float wet_h = LightTweak.w > 0.0 ? textureGrad(NormalTex, QVR_WUV(puv), duvdx, duvdy).a : 1.0; // the texel's height
			if (in_puddle.x > 0.0 && facing.z > 0.55 && wet_near > 0.2) // (else the terms before WetPool are 0)
				wet_pool = wet_face * smoothstep(0.2, 0.5, wet_near) * smoothstep(0.55, 0.8, facing.z) * WetPool(wet_at.xy, wet_h, smoothstep(0.3, 0.9, wet_near));
			float wet_damp = 0.3 * WetLook.w * wet_face * smoothstep(0.05, 0.35, wet_near) * (1.0 - smoothstep(0.35, 0.9, wet_near)) * min(4.0 * max(WetDims.z, WetDims.w), 1.0);
			float wet_all = wet_reach * WetDims.z * (0.8 + 0.2 * (1.0 - wet_h));
			wet_film = min(max(wet_all, wet_pool), 1.0);
			float wet_lum = dot(result.rgb, vec3(0.299, 0.587, 0.114));
			result.rgb = max(mix(vec3(wet_lum), result.rgb, 1.0 + 0.3 * wet_all), 0.0) * (1.0 - max(WetLook.w * wet_film, wet_damp)) * (1.0 - 0.3 * wet_pool);
			bumped = normalize(mix(bumped, wet_up, max(0.85 * wet_pool, 0.2 * wet_all)));
			float wet_lobe = SpecLobe.x * mix(1.0, WetLook.y * (1.0 + wet_pool), wet_film);
			SpecLobe = vec2(wet_lobe, SpecLobe.y * (wet_lobe + 1.0) / (SpecLobe.x + 1.0) * (1.0 + 0.6 * wet_all + 0.4 * wet_pool));
			vec3 wet_eye = normalize(EyePos - wet_at);
			float wet_graze = 1.0 - max(dot(bumped, wet_eye), 0.0);
			float wet_g2 = wet_graze * wet_graze;
			wet_sky = WetSky.rgb * ((0.03 + 0.97 * wet_g2 * wet_g2 * wet_graze) * (0.35 * wet_all + 0.65 * wet_pool) * max(reflect(-wet_eye, bumped).z, 0.0));
			// The lights: how far the half-way direction leans off the face, along the way one looks and across it.
			vec3 wet_along = wet_eye - wet_up * dot(wet_eye, wet_up);
			wet_along /= max(length(wet_along), 0.001);
			vec3 wet_across = cross(wet_up, wet_along);
			vec3 wet_lean = (bumped - wet_up) * 0.28; // (the stones' own bumps break the streak up)
			vec2 wet_tight = vec2(0.5) / (WetStreak.xy * WetStreak.xy) * (1.0 + 1.5 * wet_pool);
			float wet_mirror = WetStreak.z * (0.45 * wet_film + 0.75 * wet_pool) * (0.35 + 0.65 * wet_g2) * mix(0.3, 1.0, smoothstep(0.2, 0.8, facing.z)) * (1.0 - smoothstep(0.7, 1.3, distance(EyePos, wet_at) / WetStreak.w)); // (none glints on far cliffs)
			int wet_n = int(WetLook.z);
			if (wet_mirror > 0.001 && wet_n > 0)
			{
				vec3 wet_lit = vec3(0.0);
				for (int i = 0; i < wet_n; i++)
				{
					vec4 at = WetLights[i * 2];
					vec3 to = at.xyz - wet_at * at.w;
					float far = length(to);
					to /= max(far, 0.001);
					float near = max(1.0 - at.w * far / WetStreak.w, 0.0), above = dot(to, wet_up);
					if (near <= 0.0 || above <= 0.0) // (out of reach, or behind the surface: it adds exactly 0)
						continue;
					vec3 h = to + wet_eye;
					float up = dot(h, wet_up);
					vec2 lean = vec2(dot(h, wet_along), dot(h, wet_across)) / max(up, 0.001) - vec2(dot(wet_lean, wet_along), dot(wet_lean, wet_across));
					wet_lit += WetLights[i * 2 + 1].rgb * (exp(-dot(lean * lean, wet_tight)) * near * smoothstep(0.0, 0.15, above));
				}
				wet_sky += wet_lit * wet_mirror;
			}
		}
	}
#endif // the wet look where rain reaches (vr_glsl_wet.h)
	vec3 blood_n = bumped;
	float bt_x = dFdx(blood_thick), bt_y = dFdy(blood_thick); // (outside the branch: undefined in it)
	if (blood_wet > 0.001) // QVR: wet/glossy blood meniscus relief & liquid specular (vr_gore_sheen*)
	{
		float bw = clamp(blood_wet, 0.0, 1.5);
		// Wet blood looks deeper/richer, not washed out; flatten stone micro-bumps under thick liquid.
		result.rgb *= 1.0 - 0.22 * min(bw, 1.0);
		vec3 flat_n = normalize(mix(bumped, facing, min(0.75 * bw, 0.88)));
		// Dynamic 3D liquid meniscus relief from screen-space thickness gradient.
		vec3 px_dir = dpdx / max(dot(dpdx, dpdx), 1e-4);
		vec3 py_dir = dpdy / max(dot(dpdy, dpdy), 1e-4);
		vec3 grad = px_dir * bt_x + py_dir * bt_y;
		float glen = length(grad);
		if (glen > 1e-4)
			grad *= min(glen, 0.65) / glen;
		blood_n = normalize(flat_n - grad * (0.85 * min(bw, 1.0)));
		bumped = blood_n;
		float blobe = max(SpecLobe.x * mix(1.0, 3.2, min(bw, 1.0)), 72.0);
		SpecLobe = vec2(blobe, SpecLobe.y * (blobe + 1.0) / (SpecLobe.x + 1.0));
	}
	// QVR: the baked light's sheen, from its real direction (deluxemaps), as the dynamic lights' (vr_specular, the lobe
	// SpecularAA sets) at a quarter of their strength: a lamp's glint on the bumps near it (at half, rough walls by
	// a lamp looked hazy, 7 to 12% brighter)
	if (luxdir != vec3(0.) && LightTweak.z > 0. && dot(bumped, luxdir) > 0.)
	{
		vec3 h = normalize(luxdir + normalize(EyePos - in_pos));
		specular_light += total_light * (0.5 * LightTweak.z * SpecLobe.y) * pow(max(dot(bumped, h), 0.0), SpecLobe.x);
	}

// light contrast, normal maps in the baked light, specular
	QVR_MP vec3 dynamic_light = vec3(0.); // out here, for retro lighting's levels after the lights
	vec3 rl_pos = RetroLightAt(in_pos, RetroLight[1].w); // QVR: retro lighting: where the dynamic lights are found (their blocks)
	vec3 rl_spos = RetroShadowAt(in_pos, rl_pos), rl_mpos = RetroShadowAt(in_pos, in_pos); // ... their shadows; the map lights'
#ifdef QVR_PROBE_CUT5 // vr_gles_define's probe (C4e): the world's fragment shader cut before the lights' loop
	out_fragcolor = vec4(result.rgb * total_light * 2.0, 1.0);
	return;
#endif
#ifdef QVR_PROBE_LCOUNT // vr_gles_define's probe (C4e): the lights in the pixel's cluster (red: 8 or more)
	{
		ivec3 cc = ivec3(int(floor(in_coord.x)), int(floor(in_coord.y)), max(int(floor(log2(in_depth) * ZLogScale + ZLogBias)), 0));
		uvec2 cd = NumLights > 0u ? QVR_LOAD_CLUSTER(cc).xy : uvec2(0u);
		out_fragcolor = vec4(float(bitCount(cd.x) + bitCount(cd.y)) / 8.0, float(NumLights) / 64.0, 0.25, 1.0);
		return;
	}
#endif
#ifdef QVR_NOLIGHTS // glprogs.world_unlit (C4t): the cluster's inputs still read, under a branch never taken (Adreno's
	if (NumLights > 0x7fffffffu) // compiler: its picture broke with them unread, QUEST_OPTIMISATIONS.md 6z)
		result.rgb += vec3(in_coord, in_depth);
	dynamic_light = textureLod(DlightTex, lmuv, 0.).rgb * 4.0; // C5g, vr_gl_world_dlmap's lights (vr_dlightmap.cpp: lightScale; black when off), as the loop's
#endif
#if defined(QVR_PROBE_NOLOOP) || defined(QVR_NOLIGHTS) // vr_gles_define's probe (C4l): the lights' loop compiled out, the rest of the shader kept; glprogs.world_unlit (C4t)
	if (false)
#else
	if (NumLights > 0u)
#endif
	{
		uint i, ofs;
		ivec3 cluster_coord;
		cluster_coord.x = int(floor(in_coord.x));
		cluster_coord.y = int(floor(in_coord.y));
		cluster_coord.z = max(int(floor(log2(in_depth) * ZLogScale + ZLogBias)), 0); // nearer than the first slice (the VR near plane is nearer): in it
		uvec2 clusterdata = QVR_LOAD_CLUSTER(cluster_coord).xy; // the view's (single-pass stereo)
		if ((clusterdata.x | clusterdata.y) != 0u)
		{
#if SHOW_ACTIVE_LIGHT_CLUSTERS
			int cluster_idx = cluster_coord.x + cluster_coord.y * LIGHT_TILES_X + cluster_coord.z * LIGHT_TILES_X * LIGHT_TILES_Y;
			total_light = vec3(ivec3((cluster_idx + 1) * 0x45d9f3b) >> ivec3(0, 8, 16) & 255) / 255.0;
#endif // SHOW_ACTIVE_LIGHT_CLUSTERS
// no plane made here: facing is made first, in every mode, for the normal map
#ifdef QVR_LITE_NODLFALLOFF // the ES lite form (C4l): no DarkPlaces falloff (vr_dlight_falloff 0), its code out
			const bool darkplaces = false;
#else
			bool darkplaces = (ShadowFlags & 16u) != 0u; // QVR
#endif
			bool rl_spos_same = rl_spos == rl_pos; // QVR: the shadows' place is the lights' (the cones share their direction)
			vec3 to_eye = normalize(EyePos - rl_pos); // QVR: once for all lights' sheen
			for (i = 0u, ofs = 0u; i < 2u; i++, ofs += 32u)
			{
				uint mask = clusterdata[i];
				while (mask != 0u)
				{
					int j = findLSB(mask);
					mask ^= 1u << j;
#ifdef QVR_PROBE_SIMPLELOOP // vr_gles_define's probe (C4e): a plain point light, its members read in place
					{ uint k = ofs + uint(j); float dd = length(Lights[k].origin - in_pos); dynamic_light += max(0., Lights[k].radius - dd) / 256. * Lights[k].color; continue; }
#endif
#if defined(QVR_LITE_PLAINLIGHT) || defined(QVR_PROBE_PLAINLIGHT) // the ES lite form (C4p, QUEST_OPTIMISATIONS.md 6w): plain lights alone
					{ // (no dynamic lights' or map lights' shadows, portal lights: their code out of the loop; a spot's cone kept; C4q: DarkPlaces' falloff kept, the Quest preset has it)
						uint pk = ofs + uint(j);
#ifdef QVR_LITE_RIGNOWORLD // C4v, the rig's small lights (VR_DlightShadow's mark) on the player's models only
						if (Lights[pk].shadow2.w < 0.0)
							continue;
#endif
						vec4 po = vec4(Lights[pk].origin, Lights[pk].radius);
						vec3 ptl = po.xyz - rl_pos;
						float pml = Lights[pk].minlight;
						float padd;
						vec3 pdir;
						if (darkplaces) // (as QVR_WORLD_FS_LIGHT_SHADOW's)
						{
							float pd2 = dot(ptl, ptl);
							if (pd2 >= po.w * po.w)
								continue;
							float pinv = inversesqrt(max(pd2, 1e-12));
							pdir = ptl * pinv;
							padd = DarkPlacesAtten(pd2 * pinv, po.w);
						}
						else
						{
							float pdist = dot(ptl, facing);
							float prad = po.w - abs(pdist);
							if (prad < pml)
								continue;
							float pmin = prad - pml;
							pdist = length(rl_pos - (po.xyz - facing * pdist));
							padd = clamp((pmin - pdist) / 16.0, 0.0, 1.0) * max(0., prad - pdist) / 256.;
							pdir = normalize(ptl);
						}
						if (padd <= 0.)
							continue;
						vec4 psp = Lights[pk].spot;
						padd *= 1.0 - smoothstep(0.0, 1.0, psp.w + dot(psp.xyz, rl_spos_same ? pdir : normalize(po.xyz - rl_spos))); // SpotCone
						float pndl = dot(bumped, pdir);
						vec3 pcol = Lights[pk].color;
						float pamb = darkplaces ? pml : 0.0; // LightAngleDP (halved: the lightmap is doubled), or LightAngle and the sheen doubled
						float pscale = darkplaces ? 1.0 : 2.0;
						specular_light += padd * pscale * LightSpecular(bumped, pndl, pdir, to_eye) * pcol;
						dynamic_light += padd * (darkplaces ? 0.5 : 1.0) * mix(1.0, pamb + (1.0 - pamb) * pscale * max(pndl, 0.0), DlightAngle) * pcol;
					}
#else
					uint lk = ofs + uint(j);
					vec3 l_origin = Lights[lk].origin;
					float l_radius = Lights[lk].radius;
					vec4 l_shadow = Lights[lk].shadow;
// a light's shadow and spot cone (rl_pos, rl_spos, rl_mpos: in_pos, or retro lighting's blocks: vr_retrolight.h;
// rl_spos_same: rl_spos is rl_pos; to_eye: the unit direction from rl_pos to the eye)
					if (l_shadow.w != 0.) // QVR: a map light's shadow of moving things
					{
						total_light *= MapLightShadow(lk, l_origin, l_shadow, rl_mpos, facing, total_light);
						continue;
					}
					if (darkplaces) // QVR: DarkPlaces' falloff, colours brighter than 1 (vr_dlight_falloff)
					{
						vec3 tl = l_origin - rl_pos; // its distance and direction worked out once (as the models' loop)
						float d2 = dot(tl, tl);
						if (d2 >= l_radius * l_radius)
							continue;
						float inv = inversesqrt(max(d2, 1e-12));
						vec3 dir = tl * inv;
						float lit = DarkPlacesAtten(d2 * inv, l_radius) * LightShadow(lk, l_origin, l_shadow, rl_spos, facing, SpotCone(Lights[lk].spot, rl_spos_same ? dir : normalize(l_origin - rl_spos)));
						if (lit <= 0.)
							continue;
						vec3 l_color = Lights[lk].color;
						float ndl = dot(bumped, dir);
						dynamic_light += lit * 0.5 * LightAngleDP(Lights[lk].minlight, ndl) * l_color; // halved: the lightmap is doubled below
						specular_light += lit * LightSpecular(bumped, ndl, dir, to_eye) * l_color;
						continue;
					} // a light's shadow and spot cone
					// mimics R_AddDynamicLights, up to a point
					float rad = l_radius; // lean SSBO light load
					vec3 tl = l_origin - rl_pos; // QVR: rl_pos: in_pos, or its retro block's
					float dist = dot(tl, facing); // QVR: the plane's (its normal's sign doesn't matter)
					rad -= abs(dist);
					float minlight = Lights[lk].minlight; // lean SSBO light load
					if (rad < minlight)
						continue;
					vec3 local_pos = l_origin - facing * dist; // facing (the plane is made first, for the normal map)
					minlight = rad - minlight;
					dist = length(rl_pos - local_pos);
					float add = clamp((minlight - dist) / 16.0, 0.0, 1.0) * max(0., rad - dist) / 256.;
					if (add <= 0.) // QVR
						continue;
					vec3 dir = normalize(tl); // QVR: the direction to the light once, for its cone, angle and sheen
					add *= LightShadow(lk, l_origin, l_shadow, rl_spos, facing, SpotCone(Lights[lk].spot, rl_spos_same ? dir : normalize(l_origin - rl_spos))); // QVR
					if (add <= 0.)
						continue;
					vec3 l_color = Lights[lk].color;
					float ndl = dot(bumped, dir); // QVR
					specular_light += add * 2.0 * LightSpecular(bumped, ndl, dir, to_eye) * l_color; // QVR
					add *= LightAngle(ndl, 0.0); // QVR
					dynamic_light += add * l_color;
#endif // (the plain form)
				}
			}
// was total_light += max(min(dynamic_light, 1. - total_light), 0.); (the VR lights' loop adds it its own way, above)
		}
	}
#ifdef QVR_PROBE_CUT4 // vr_gles_define's probe (C4e): the world's fragment shader cut here
	out_fragcolor = vec4(result.rgb * total_light * 2.0, 1.0);
	return;
#endif
#if MODE == WORLDSHADER_ALPHATEST // retro lighting's levels (vr_retrolight.h; no derivatives after the discard)
	if (RetroLight[2].w > 0.)
		RetroLightWorld(total_light, dynamic_light, rl_lightmapped, false);
#else
	if (RetroLight[2].w > 0.)
		RetroLightWorld(total_light, dynamic_light, rl_lightmapped, true);
#endif
	if ((ShadowFlags & 20u) != 0u) // QVR: uncapped (DarkPlaces' never are)
		total_light += dynamic_light;
	else
		total_light += max(min(dynamic_light, 1. - total_light), 0.); // after the lights (0 added where none)
// The world's light (its fragment shader, after every other light, before the doubling): the clouds' from all over, more on
// what faces the strike; where the rain's map says the sky is open, thinning out at a roof's edge as the wet ground does.
#ifdef QVR_WET
	if (Flash[0].w > 0.0)
	{
		vec3 flash_at = floor(in_pos + facing * 0.25) + 0.5 + facing * ((1.0 - abs(facing.z)) / WetMap.z);
		float flash_open = smoothstep(0.1, 0.9, WetReach(flash_at, facing));
		float flash_face = (0.5 + 0.25 * facing.z) * (facing.z < -0.3 ? 0.3 : 1.0) + 0.6 * max(dot(bumped, Flash[1].xyz), 0.0);
		total_light = max(total_light, min(total_light + Flash[0].rgb * (flash_open * flash_face), vec3(0.8)));
	}
#endif // lightning on what the sky reaches (vr/vr_glsl_flash.h)
#if DITHER >= 2
	total_light = floor(total_light * 63. + 0.5) * (2./63.);
#else
	total_light *= 2.0;
#endif
#if MODE != WORLDSHADER_ALPHATEST
	result.rgb = mix(result.rgb, result.rgb * total_light, result.a);
#else
	result.rgb *= total_light;
#endif
// Once every light's sheen is in specular_light: water's grows the flatter one looks over it, so the lights far over the
// ground lie on it in long streaks and what is at one's feet stays dark; it has the light's colour, whatever the
// texture's own shine map says, and levels off at about 0.6 in that colour, so that no light on it goes white.
#ifdef QVR_WET
	if (wet_film > 0.0)
	{
		float wet_flat = 1.0 - min(abs(dot(wet_up, normalize(EyePos - in_pos))), 1.0);
		wet_flat *= wet_flat;
		specular_map = mix(specular_map, max(specular_map, vec3(0.35)), wet_film);
		specular_light = specular_light * specular_map * mix(1.0, 0.1 + WetLook.x * wet_flat * wet_flat, wet_film) + wet_sky;
		specular_map = vec3(1.0 / (1.0 + 1.6 * wet_film * max(specular_light.r, max(specular_light.g, specular_light.b))));
	}
#endif // wet ground's sheen (vr/vr_glsl_wet.h)
#ifdef QVR_BOUGHS_LIVE
	result.rgb += boughfire;
#endif // a burning bough's light (vr/vr_treeboughs.cpp)
	result.rgb += specular_light * specular_map * decal_mod; // QVR: (under the decals)
// true wet/reflective blood sheen (mirrors vr_glsl_wet.h's WetLights reflections + Fresnel grazing + meniscus glints)
#if MODE == WORLDSHADER_SOLID
	if (blood_wet > 0.001)
	{
		vec3 b_eye = normalize(EyePos - in_pos);
		float b_ndv = max(dot(blood_n, b_eye), 0.0);
		float b_g = 1.0 - b_ndv;
		float b_g2 = b_g * b_g;
		float b_fres = 0.04 + 0.96 * b_g2 * b_g2 * b_g;
		vec3 b_refl = vec3(0.0);
#ifdef QVR_WET
		// Reflect nearby map lights (torches, lamps, sky) sharply off the wet liquid normal, just like wet puddles!
		int b_n = int(WetLook.z);
		if (b_n > 0)
		{
			float b_exp = mix(48.0, 140.0, clamp(blood_wet, 0.0, 1.0));
			for (int i = 0; i < b_n; i++)
			{
				vec4 b_at = WetLights[i * 2];
				vec3 b_to = b_at.xyz - in_pos * b_at.w;
				float b_far = length(b_to);
				b_to /= max(b_far, 0.001);
				float b_near = max(1.0 - b_at.w * b_far / max(WetStreak.w, 64.0), 0.0);
				float b_above = dot(b_to, blood_n);
				if (b_near <= 0.0 || b_above <= 0.0)
					continue;
				vec3 b_h = normalize(b_to + b_eye);
				float b_ndh = max(dot(blood_n, b_h), 0.0);
				b_refl += WetLights[i * 2 + 1].rgb * (pow(b_ndh, b_exp) * b_near * smoothstep(0.0, 0.12, b_above));
			}
		}
		// Subtle Fresnel reflection of sky/ceiling at shallow grazing angles.
		b_refl += WetSky.rgb * (b_fres * 0.45 * max(reflect(-b_eye, blood_n).z, 0.0));
#endif
		// Combine crisp dynamic light specular + mirrored map lights + grazing ambient Fresnel (never flat-brightening!).
		vec3 b_spec = specular_light * (0.25 + 1.15 * b_fres) + b_refl * (0.45 + 0.85 * b_fres) + total_light * (0.14 * b_fres);
		b_spec = b_spec * blood_wet / (vec3(1.0) + b_spec * 1.1);
		result.rgb += b_spec * vec3(1.0, 0.90, 0.88);
	}
#endif // wet/glossy blood sheen (vr/vr_glsl_world.h)
	result.rgb += fullbright;
// force grab's glow; the liquid's look
	if (in_glow > 0. && in_glow < 3.5) // QVR: force grab's glow (vr/vr_fgfx.cpp); 2..3 the toolgun remover's red (vr/vr_toolgun.cpp); (4 and over, an incandescent blade's: models only)
	{
		float rim = 1.0 - abs(dot(facing, normalize(EyePos - in_pos)));
		vec3 glowColor = in_glow > 1.5 ? vec3(1.0, 0.12, 0.06) : SceneTone.yzw; // QVR: the player's hue
		result.rgb += glowColor * (in_glow > 1.5 ? in_glow - 2.0 : in_glow) * (rim * rim * 1.1 + 0.12);
	}
#if MODE == WORLDSHADER_WATER
	float liquid_alpha = in_alpha; // QVR: the liquid's look (vr_water_*)
	result.rgb = LiquidShade(liquid_tex, result.rgb, total_light, in_pos, bumped, facing, waves.z, liquid, liquid_alpha);
	result.rgb = LiquidFoam(result.rgb, liquid_tex, total_light, in_pos, facing, waves.z, in_rim, liquid, true, liquid_alpha);
#endif // force grab's glow; the liquid's look
// ... and the translucent liquids' through the world's shader, after their look.
#if MODE == WORLDSHADER_WATER
	result.rgb = QvrLiquidFlash(result.rgb, in_pos, bumped);
#endif // lightning on a liquid
	result = vec4(QvrSceneTone(result.rgb), clamp(result.a, 0.0, 1.0)); // QVR: above 1 in the eyes' float scene (vr_tonemap); rolled off straight into an eye's image
	result.rgb = ApplyFog(result.rgb, in_pos - EyePos);

	result.a = in_alpha; // FIXME: This will make almost transparent things cut holes though heavy fog
// alpha to coverage; the liquid's alpha and refraction
#if MODE == WORLDSHADER_ALPHATEST
	if (a2c)
		result.a = clamp(coverage, 0.0, 1.0); // QVR: the samples it covers (GL_SAMPLE_ALPHA_TO_ONE writes 1)
#endif
#if MODE == WORLDSHADER_WATER
	result.a = liquid_alpha; // QVR: and what is behind it bent by the waves
	result = LiquidRefract(result, in_pos, bumped, facing, liquid);
	result = LiquidBlood(result, in_pos, facing, liquid, min(dot(total_light, vec3(1.0 / 3.0)), 1.3));
	result.a *= LiquidEdge; // (the wavy edge: what is behind seen past it)
#endif // alpha to coverage; the liquid's alpha and refraction
	out_fragcolor = result;
#if DITHER == 1
	vec3 dpos = fwidth(in_pos);
	float farblend = clamp(max(dpos.x, max(dpos.y, dpos.z)) * 0.5 - 0.125, 0., 1.);
	farblend *= farblend;
	out_fragcolor.rgb = sqrt(out_fragcolor.rgb);
	float luma = dot(out_fragcolor.rgb, vec3(.25, .625, .125));
	float nearnoise = tri(whitenoise01(lmuv * lmsize)) * luma * TextureDither;
	float farnoise = Fog.w > 0. && ScreenDither != 0. ? SCREEN_SPACE_NOISE() * ScreenDither : 0.; // vr_dither: no screen-space noise where the scene's dither is off
	out_fragcolor.rgb += mix(nearnoise, farnoise, farblend);
	out_fragcolor.rgb *= out_fragcolor.rgb;
#endif // DITHER == 1
#if DITHER >= 2
	// nuke extra precision in 10-bit framebuffer
	out_fragcolor.rgb = floor(out_fragcolor.rgb * 255. + 0.5) * (1./255.);
#elif DITHER == 0
// vr_dither: the scene's dither (0 in the eyes; negative: the eyes' own dither)
	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0
#endif
#ifdef QVR_PROBE_UVLATE // vr_gles_define's probe (C4g): the texture coordinates' fractions, the whole shader kept live
	{
		vec4 keep = out_fragcolor; // (kept live by a test no colour passes: a NaN fails it too)
		out_fragcolor = vec4(fract(in_uv), fract(in_lmuv.x * 64.0), 1.0);
		if (keep.r == 12345.678)
			out_fragcolor = keep;
	}
#endif
#if QVR_PDO
	if (Parallax2.w > 1.5) // QVR: vr_parallax_debug 1: red how deep below the surface its depth was written, of the full depth; green how high over it (ParallaxPlane); blue the surface's own (no hit)
	{
		float dbg_k = ParallaxDist * dot(facing, normalize(EyePos - in_pos)) / max(in_pdepth, 1e-3);
		out_fragcolor.rgb = gl_FragDepth != gl_FragCoord.z ? vec3(dbg_k > 0. ? 0.15 + 0.85 * clamp(dbg_k, 0., 1.) : 0., dbg_k < 0. ? 0.15 + 0.85 * clamp(-dbg_k, 0., 1.) : 0., 0.) : vec3(0., 0., 0.25);
	}
#endif
}
