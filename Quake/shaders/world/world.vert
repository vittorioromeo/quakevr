#include "common/constants.glsl"
#include "world/bindless.glsl"
#ifdef QVR_WORLD_ARRAYS
layout(std430, binding=5) restrict readonly buffer VertCmdBuffer { uint vert_cmd[]; };
layout(std430, binding=6) restrict readonly buffer CmdCallBuffer { uint cmd_call[]; };
#undef DRAW_ID
#define DRAW_ID (DrawID >= 0 ? DrawID : int(cmd_call[vert_cmd[gl_VertexID]]))
#endif // the bound path's array twins: many calls a draw (vr/vr_worldarrays.cpp)
#include "common/framedata.glsl"
#include "lighting/lights.glsl"
#include "world/calls.glsl"
#include "world/instances.glsl"
#include "world/vertex.glsl"
#include "world/liquid_swell.glsl"
#include "common/zfix.glsl" // gl_zfix's push back (vr_glsl.h)
layout(location=5) in vec3 in_surfacecentre; // QVR: BSP teleporter visual scaling pivot
layout(location=4) in float in_swellpin; // QVR: the geometric waves' mesh (vr/vr_water.cpp); 0 elsewhere (unset)
// the world vertex shader's permanent decals (QVR_PERMDECAL_FUNCTIONS): their attribute and outputs
#ifndef QVR_NOMARKS
layout(location=6) in vec4 in_grime; // QVR: the permanent decals' layer (glvert_t.grime): the texel on its face, the face's first page, its pages (across + 4096 down; 0: none)
layout(location=21) out vec2 out_grime; // QVR
layout(location=22) flat out vec2 out_grimepages; // QVR
#endif // the permanent decals' layer (vr/vr_permdecals.cpp)
// questopt5-15: the live marks' walk (QVR_WORLD_FS_CARVE's CarveAt, QVR_WORLD_FS_DECALS' DecalsAt) only on the world's
// faces a live mark can reach. DecalReach: a bit a vertex of the brush models' buffer (gl_VertexID: the cull's indices
// and the array twins' are the buffer's own), 1 where a mark listed in the grid may show (vr_decals.cpp worldReach: the
// shader's own tests, wider), or on anything not the world's own faces; 0: in_retro.w 0, the walk skipped there (it
// would find nothing: the same picture). Past its end (a buffer made before the vertices grew): walked.
// (questopt5-16 tried a mark box per reached face, tested before the walk: exact, but nothing saved on the Quest: the
// reached faces' cost is their pixels near the marks, the buckets' lists; QUEST_OPTIMISATIONS.md, "mark box")
#if MODE == WORLDSHADER_SOLID && !defined(QVR_NOMARKS)
layout(std430, binding=12) restrict readonly buffer DecalReachBuffer { uint DecalReach[]; };
#endif // questopt5-15, the faces a live mark reaches (vr/vr_decals.cpp worldReach)
#include "common/temporal.glsl" // temporal AA's motion vectors (vr/vr_temporal.cpp)
// The vertex's clip position a frame ago (0: it does not move by itself; the camera's motion comes from the depth).
layout(location=29) out vec4 out_prevclip;
#ifndef QVR_QUEST // not on the Quest (vr/vr_treesway.hpp)
#if MODE == WORLDSHADER_ALPHATEST
#include "ambient/wind.glsl" // the trees' boughs in the wind (vr/vr_treesway.cpp)
// A bough in the wind (vr_treesway.hpp): its vertex at `p`, its root, how freely it swings. It turns about its root,
// its length kept; a slow nod in a calm, a gust bends it over and shakes it.
vec3 QvrBough(vec3 p, vec3 root, float swing, float back)
{
	vec3 arm = p - root;
	float len = length(arm);
	if (len < 0.5)
		return p;
	float t = Wind[5].z - back;
	float ph = dot(root, vec3(0.031, 0.023, 0.047));
	vec2 g = QvrGust(root.xy, back) * Wind[4].w;
	float s = length(g);
	vec3 push = vec3(sin(t * 1.1 + ph), sin(t * 0.83 + ph * 1.7), 0.7 * sin(t * 1.37 + ph * 2.3)) * Wind[4].z;
	push.xy += g * (1.0 + 0.16 * sin(t * 6.1 + ph * 5.0));
	push.z += s * (0.18 * sin(t * 4.7 + ph * 3.0) - 0.12);
	arm += push * (len * swing);
	return root + arm * (len / max(length(arm), 0.001));
}
#endif
#endif
// The trees' boughs pushed, cut and burnt (vr_treeboughs.cpp; QVR_BOUGHS_LIVE: GL_WorldBoughsProgram alone). BoughParams:
// x the fire's glow, y the time (its flicker). BoughBend: a bough's push, w 1 when it has anything cut or burnt;
// BoughRect: its picture's corner and one over its size. BoughMap: its tile of 16 x 16 cells: r burnt or burning,
// g cut, b what is left of the fire's time (1..0), a alight.
// The cut-out texels are the needles: each is gone, charred or glowing by its own moment, the grass's one fire
// (QvrFireClock, QvrFireLight); the stem down the picture's middle and the lines of its side twigs stay, black.
// QvrBoughLook: that done to the texture's texel before the alpha test; the light to add after the lighting.
#ifdef QVR_BOUGHS_LIVE
layout(std140, binding=4) uniform BoughBlock { vec4 BoughParams; vec4 BoughBend[1024]; vec4 BoughRect[1024]; };
layout(location=24) flat out float out_bough;
layout(location=25) out vec2 out_boughuv;
vec3 QvrBoughBent(vec3 p, vec3 root, vec3 bend)
{
	vec3 arm = p - root;
	float len = length(arm);
	arm += bend * len;
	return root + arm * (len / max(length(arm), 0.001));
}
#endif // the trees' boughs pushed, cut and burnt (vr/vr_treeboughs.cpp)

#ifndef QVR_PROBE_NOINVARIANT // QVR: vr_gles_define's probe (vr/vr_glsafe.cpp)
invariant gl_Position; // QVR: the opaque world's depth pre-pass (glprogs.world_depth) gives the very same depths
#endif
layout(location=0) flat out uint out_flags;
layout(location=1) flat out float out_alpha;
layout(location=2) out vec3 out_pos;
#if MODE == WORLDSHADER_ALPHATEST
	layout(location=3) centroid out vec2 out_uv;
#else
	layout(location=3) out vec2 out_uv;
#endif
#ifdef QVR_PROBE_NOCENTROID // vr_gles_define's probe (C4g): the lightmap coordinates not centroid
layout(location=4) out vec2 out_lmuv;
#else
layout(location=4) centroid out vec2 out_lmuv;
#endif
layout(location=5) out float out_depth;
#ifdef QVR_NOPERSP_W // QVR: ES without NV_shader_noperspective_interpolation: w-multiplied (vr/vr_glsafe.cpp esHeader)
layout(location=6) out vec2 out_coord;
#else
layout(location=6) noperspective out vec2 out_coord;
#endif
layout(location=7) flat out vec4 out_styles;
layout(location=8) flat out float out_lmofs;
#ifdef QVR_WORLD_ARRAYS
	layout(location=9) flat out float out_layer;
#endif
#if BINDLESS
	layout(location=9) flat out uvec4 out_samplers;
// the world vertex shader's Quake VR outputs
	layout(location=11) flat out uvec4 out_nmsampler; // QVR: the normal map, the specular map
#endif
layout(location=10) flat out float out_glow; // QVR
layout(location=12) flat out float out_pdepth; // QVR: parallax mapping
layout(location=13) flat out vec4 out_uvclamp; // QVR
layout(location=14) flat out vec4 out_detail; // QVR: detail textures (vr/vr_detail.cpp)
layout(location=15) flat out float out_aoself; // QVR: dynamic ambient occlusion (vr/vr_ao.cpp)
layout(location=16) flat out vec4 out_extmat; // QVR: the external maps' numbers (vr/vr_extmaps.cpp)
layout(location=17) out vec3 out_boxpos; // QVR: a held prop's blood (BoxWounds): where in its box, a unit its largest side
layout(location=18) flat out vec4 out_wound; // QVR: its box mask (Instance.wound)
layout(location=19) flat out vec4 out_retro; // QVR: retro textures (vr_retro.h): xy the texture's Quake size, z the set
#if !defined(GL_ES) && MODE != 2
	layout(location=23) flat out vec2 out_puddle; // QVR: the water's level on it (vr/vr_puddles.cpp, vr/vr_glsl_wet.h)
#endif
#if MODE == WORLDSHADER_WATER
// the world vertex shader's Quake VR outputs
	layout(location=20) out float out_rim; // QVR: 1 + the distance to the shore (the swells' mesh), 0 unknown: the foam
#endif

void main()
{
	Call call = call_data[DRAW_ID];
	int instance_id = GET_INSTANCE_ID(call);
	Instance instance = instance_data[instance_id];
// teleporters' look: the surface drawn towards its centre (TeleportLook)
	vec3 position = in_pos;
#if MODE == WORLDSHADER_WATER
	if (LiquidKind(call.flags) == 3u) position = in_surfacecentre + (in_pos - in_surfacecentre) * TeleportLook.x;
#endif
	out_pos = Transform(position, instance);
	gl_ClipDistance[1] = dot(vec4(out_pos, 1.0), instance.portalclip);
	gl_Position = ViewProj * vec4(out_pos, 1.0);
#if MODE == WORLDSHADER_WATER
	if (in_swellpin > 0.) // QVR: the swells move the surface on screen and in depth; out_pos stays the flat one's, for the shading
		gl_Position = ViewProj * vec4(LiquidDisplace(out_pos, in_swellpin, LiquidKind(call.flags)), 1.0);
	out_rim = in_swellpin; // QVR
#endif
#ifndef QVR_QUEST // not on the Quest (vr/vr_treesway.hpp)
#if MODE == WORLDSHADER_ALPHATEST
	if (in_swellpin < 0.0) // QVR: a tree's bough (vr/vr_treesway.hpp): only where it is drawn moves, out_pos stays where it hangs at rest
		gl_Position = ViewProj * vec4(QvrBough(out_pos, Transform(in_surfacecentre, instance), fract(-in_swellpin), 0.0), 1.0);
#endif
#endif
// the trees' boughs pushed, cut and burnt (vr/vr_treeboughs.cpp)
#ifdef QVR_BOUGHS_LIVE
	out_bough = -1.0;
	out_boughuv = vec2(0.0);
	vec3 boughpush = vec3(0.0);
	if (in_swellpin < 0.0)
	{
		int bough = int(-in_swellpin);
		vec3 boughroot = Transform(in_surfacecentre, instance);
		boughpush = BoughBend[bough].xyz;
#ifndef QVR_QUEST // no wind there (vr/vr_treesway.hpp)
		gl_Position = ViewProj * vec4(QvrBoughBent(QvrBough(out_pos, boughroot, fract(-in_swellpin), 0.0), boughroot, boughpush), 1.0);
#else
		gl_Position = ViewProj * vec4(QvrBoughBent(out_pos, boughroot, boughpush), 1.0);
#endif
		out_boughuv = (in_uv.xy - BoughRect[bough].xy) * BoughRect[bough].zw;
		out_bough = BoughBend[bough].w > 0.0 ? float(bough) : -1.0;
	}
#endif
	if ((call.flags & CF_USE_POLYGON_OFFSET) != 0u) // pushed back a fixed fraction of its distance (QVR_ZFIX)
		gl_Position.z = QVR_ZFixDepth(gl_Position.z, gl_Position.w);
// the depth write's split (r_world.c R_DrawSolidSplit; GL_CLIP_DISTANCE2 on only there): the programs writing
// the relief's depth keep what is nearer than Parallax3.y in view depth (gl_Position.w, invariant, linear: exact
// on any polygon), the plain ones what is further, overlapping by 2 units (no seam; the same depth there)
#if defined(PDO) && PDO
	gl_ClipDistance[2] = Parallax3.y + 1.0 - gl_Position.w;
#else
	gl_ClipDistance[2] = gl_Position.w - (Parallax3.y - 1.0);
#endif
	out_prevclip = vec4(0.0); // QVR: temporal AA (vr/vr_temporal.cpp): where it was a frame ago, if it moves by itself or is a liquid
#ifndef QVR_MULTIVIEW
	if (TemporalJitter.w > 0.0 && (instance.prevmat[0] != instance.mat[0] || instance.prevmat[1] != instance.mat[1] || instance.prevmat[2] != instance.mat[2]))
		out_prevclip = PrevViewProj * vec4(TransformPrev(position, instance), 1.0);
#if MODE == WORLDSHADER_WATER
	if (TemporalJitter.w > 0.0)
		out_prevclip = PrevViewProj * vec4(in_swellpin > 0. ? LiquidDisplace(TransformPrev(position, instance), in_swellpin, LiquidKind(call.flags)) : TransformPrev(position, instance), 1.0);
#endif
#ifndef QVR_QUEST // not on the Quest (vr/vr_treesway.hpp)
#if MODE == WORLDSHADER_ALPHATEST
	if (TemporalJitter.w > 0.0 && in_swellpin < 0.0) // QVR
	{
		vec3 boughwas = QvrBough(out_pos, Transform(in_surfacecentre, instance), fract(-in_swellpin), Wind[0].w);
#ifdef QVR_BOUGHS_LIVE
		boughwas = QvrBoughBent(boughwas, Transform(in_surfacecentre, instance), boughpush); // (its push a frame ago: as now, all but)
#endif
		out_prevclip = PrevViewProj * vec4(boughwas, 1.0);
	}
#endif
#endif
#endif
// was the polygon offset here (CF_USE_POLYGON_OFFSET; gl_zfix's push back instead, above); a carved
// inside's size on the faces (carvetex); the lightmap's scale (brushgrow); the permanent decals' layer
	out_uv = in_uv.xy;
	if ((call.flags & QVR_CF_LOOK) != 0u) // QVR: carvetex, a carved inside's size on the faces
		out_uv *= CarveLook[((call.flags & QVR_CF_LOOK) >> 8) - 1u].w;
	out_lmuv = in_uv.zw * LightmapScale.xy; // (brushgrow): the texture made taller in place since the vertices
#ifndef QVR_NOMARKS // QVR
	out_grime = in_grime.xy; // QVR
	out_grimepages = in_grime.zw; // QVR
#endif // QVR
	out_depth = gl_Position.w;
	out_coord = (gl_Position.xy / gl_Position.w * 0.5 + 0.5) * vec2(LIGHT_TILES_X, LIGHT_TILES_Y);
// w-multiplied coordinates (ES); the world's own faces flagged (the carved world's discard)
#ifdef QVR_NOPERSP_W // QVR
	out_coord *= gl_Position.w;
#endif
	out_flags = call.flags | (instance.retro.w > 1.5 ? QVR_CF_WORLD_STATIC : 0u); // the world's own faces (R_InitBModelInstance's retro.w 2): the carved world's discard (QVR_WORLD_HOLES_DISCARD)
#if MODE == WORLDSHADER_WATER
	out_alpha = instance.alpha < 0.0 ? call.wateralpha : instance.alpha;
#else
	out_alpha = instance.alpha < 0.0 ? 1.0 : instance.alpha;
#endif
// a held prop's blood (BoxWounds)
	out_glow = instance.glow; // QVR
	out_pdepth = instance.parallax * call.extmat.w; // QVR
	out_uvclamp = call.uvclamp; // QVR
#if !defined(GL_ES) && MODE != 2 // the wet ground's puddles (vr/vr_glsl_wet.h)
	out_puddle = call.puddle.xy;
#endif
	out_detail = call.detail; // QVR
	out_extmat = call.extmat; // QVR
	out_aoself = instance.aoself; // QVR
	out_wound = instance.wound; // QVR: a held prop's blood (BoxWounds)
	out_boxpos = (in_pos - instance.woundbox.xyz) * instance.woundbox.w; // QVR
	out_retro = vec4(call.retro.xy, call.retro.z > 0.0 ? call.retro.z - 1.0 : instance.retro.x, instance.retro.w); // QVR: retro textures (vr_retro.h); w 1: the world (its decals)
#if MODE == WORLDSHADER_SOLID && !defined(QVR_NOMARKS)
	if (out_retro.w > 0.5 && DecalClock.z > 0.0)
	{
		uint reach_word = uint(gl_VertexID) >> 5u;
		if (reach_word < uint(DecalReach.length()) && ((DecalReach[reach_word] >> (uint(gl_VertexID) & 31u)) & 1u) == 0u)
			out_retro.w = 0.0;
	}
#endif // questopt5-15, w 0 on the world's faces no live mark reaches (vr/vr_decals.cpp worldReach)
	out_styles.x = GetLightStyle(in_styles.x);
	if (in_styles.y == 255)
		out_styles.yzw = vec3(-1.);
	else if (in_styles.z == 255)
		out_styles.yzw = vec3(GetLightStyle(in_styles.y), -1., -1.);
	else
		out_styles.yzw = vec3
		(
			GetLightStyle(in_styles.y),
			GetLightStyle(in_styles.z),
			GetLightStyle(in_styles.w)
		);
	if ((call.flags & CF_NOLIGHTMAP) != 0u)
		out_styles.xy = vec2(1., -1.);
	out_lmofs = in_lmofs;
#ifdef QVR_WORLD_ARRAYS
	out_layer = float(call.layer);
#endif
#if BINDLESS
	out_samplers.xy = call.txhandle;
	if ((call.flags & CF_USE_FULLBRIGHT) != 0u)
		out_samplers.zw = call.fbhandle;
	else
		out_samplers.zw = out_samplers.xy;
// normal maps and the specular map
	out_nmsampler = uvec4(call.nmhandle, call.sphandle); // QVR: and the specular map
#endif
#ifdef QVR_PROBE_VSPOS // vr_gles_define's probe (vr/vr_glsafe.cpp): the plain transform, nothing clipped
	gl_Position = ViewProj * vec4(in_pos, 1.0);
	gl_ClipDistance[1] = 1.0;
	gl_ClipDistance[2] = 1.0;
#endif
#ifdef QVR_PROBE_NOCLIP // nothing clipped
	gl_ClipDistance[1] = 1.0;
	gl_ClipDistance[2] = 1.0;
#endif
}
