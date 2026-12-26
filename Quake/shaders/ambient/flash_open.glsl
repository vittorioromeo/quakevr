// How much of the flash falls on p from the sky (after QVR_RAINMAP_GLSL; desktop GL's): 0 or 1 by the rain's cell there.
// And a liquid's answer to it: its colour brighter, the sky's flash on it at flat angles, the strike's own way of glints.
#ifndef QVR_QUEST
float QvrFlashOpen(vec3 p)
{
	return WetCell(ivec2(floor((p.xy + WetFall.xy * p.z - WetMap.xy) * WetMap.z)), p.z);
}
#endif
