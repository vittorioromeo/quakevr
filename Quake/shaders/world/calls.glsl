struct Call
{
	uint	flags;
	float	wateralpha;
#if BINDLESS
	uvec2	txhandle;
	uvec2	fbhandle;
	uvec2	nmhandle; // QVR: the normal map (vr_normalmaps)
	uvec2	sphandle; // QVR: an external pack's specular map (vr/vr_extmaps.cpp; CF_SPECMAP)
	uvec2	sppadding;
#else
	int		baseinstance;
	int		layer; // QVR: its textures' layer in their arrays (QVR_WORLD_ARRAYS: vr/vr_worldarrays.cpp)
#endif // BINDLESS
	vec4	uvclamp; // QVR: parallax mapping's rays stay in s .x to .z, t .y to .w, repeating (none where .z <= .x)
	vec4	detail; // QVR: the texture's detail (vr/vr_detail.cpp): s and t scales (s < 0: axes swapped), strength (0 none), layer
	vec4	extmat; // QVR: x/w generated normal/height multipliers; y/z external sheen/hardness
	vec4	retro; // QVR: retro textures (vr_retro.h): xy the texture's Quake size, z its set (0: the instance's)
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

#ifndef QVR_NO_CALL_BLOCKS // the fragment shader of a GPU with few storage blocks (vr/vr_gllimits.cpp)
layout(std430, binding=1) restrict readonly buffer CallBuffer
{
	Call call_data[];
};
#endif

#if BINDLESS
	#define GET_INSTANCE_ID(call) (gl_BaseInstanceARB + gl_InstanceID)
#else
	#define GET_INSTANCE_ID(call) (call.baseinstance + gl_InstanceID)
#endif
