struct Call
{
	uint	flags;
	float	wateralpha;
	QVR_TEX	tex;
	QVR_TEX	fullbright;
	QVR_TEX	normalmap; // QVR: (vr_normalmaps)
	QVR_TEX	specularmap; // QVR: an external pack's (vr/vr_extmaps.cpp; CF_SPECMAP)
	uint	layer; // WORLD_ARRAYS: the four textures' in their arrays
	uint	baseinstance; // WORLD_ARRAYS: its instance, in a draw of many calls
	vec4	uvclamp; // QVR: parallax mapping's rays stay in s .x to .z, t .y to .w, repeating (none where .z <= .x)
	vec4	detail; // QVR: the texture's detail (vr/vr_detail.cpp): s and t scales (s < 0: axes swapped), strength (0 none), layer
	vec4	extmat; // QVR: x/w generated normal/height multipliers; y/z external sheen/hardness
	vec4	retro; // QVR: retro textures (common/retro.glsl): xy the texture's Quake size, z its set (0: the instance's)
	vec4	puddle; // QVR: x the water's level on it (0 none), y how much the place noise shifts it (-1: no heights): vr/vr_puddles.cpp
};
const uint
	CF_USE_POLYGON_OFFSET = 1u,
	CF_USE_FULLBRIGHT = 2u,
// the calls' Quake VR flags (the world's own faces, a specular map, a carved inside's look)
	CF_NOLIGHTMAP = 4u,
	QVR_CF_WORLD_STATIC = 0x40000000u, // QVR: set by the world vertex shader on the world's own faces, not its brush models' (the carved world's discard: vr/vr_geomod.cpp)
	CF_SPECMAP = 64u, // QVR: a specular map (vr/vr_extmaps.cpp; 8 to 32: the liquid's kind)
	QVR_CF_LOOK = 0xF00u // QVR: carvetex, a carved inside's tuned look: 1 + its row in CarveLook, from bit 8 (0: any other texture)
;

QVR_BUFFER(1) readonly buffer CallBuffer
{
	Call call_data[];
};

#if WORLD_ARRAYS
#define GET_INSTANCE_ID(call) (int((call).baseinstance) + QVR_INSTANCE)
#else
#define GET_INSTANCE_ID(call) gl_InstanceIndex
#endif
