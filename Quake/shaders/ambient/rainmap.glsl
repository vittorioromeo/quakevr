// The rain's height map and how to read it: the world's, the liquids', the grass's and the moss's shaders.
#ifndef GL_ES
layout(std140, binding=6) uniform WetBlock
{
	vec4	WetMap; // xy the rain map's corner, z one over a cell, w units a height step
	vec4	WetDims; // xy its cells, z wetness, w puddles
	vec4	WetFall; // xy units across for each unit down, zw the way the wind blows
	vec4	WetSky; // rgb the sky's light, for its reflection
	vec4	WetLook; // x how much the sheen grows at flat angles, y its lobe times the dry one's (under 1: broader), z the lights mirrored, w how dark it gets
	vec4	WetStreak; // x a streak's length, y its breadth (slopes), z its strength, w the light mirrored fades out over this way
	vec4	WetLights[32]; // each: xyz (w 1: where it is, 0: the way to it), then rgb
};
layout(binding=19) uniform isampler2D WetRain;
float WetCell(ivec2 g, float z) // whether rain reaches height z in cell g
{
	if (any(lessThan(g, ivec2(0))) || any(greaterThanEqual(g, ivec2(WetDims.xy))))
		return 0.0;
	ivec4 q = texelFetch(WetRain, g, 0);
	if (q.x == -32768)
		return 0.0;
	z += 14.0; // (a step's foot, a slope in the cell)
	bool second = q.z != -32768 && z < float(q.y) * WetMap.w && z < float(q.z) * WetMap.w;
	return z >= float((second ? q.w : q.y) & ~1) * WetMap.w ? 1.0 : 0.0;
}
#endif
