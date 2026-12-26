// The discard itself: one of the world's own faces (QVR_CF_WORLD_STATIC: not a brush model's, so not the promoted
// brushes') whose world position (in_pos, the world vertex shader's) is inside a carved box (one its cell's bucket
// lists: vr_geomod_draw.cpp makes the same hash). The shaders take their derivatives before any discard
// (world_fragment_shader's dpdx/dpdy's comment); this is the discard's place: after them, before any texture read.
	if ((in_flags & QVR_CF_WORLD_STATIC) != 0u && hole_boxes > 0u)
	{
		ivec3 hole_c = ivec3(floor(in_pos * uintBitsToFloat(hole_cell)));
		uint hole_h = (uint(hole_c.x) * 73856093u ^ uint(hole_c.y) * 19349663u ^ uint(hole_c.z) * 83492791u) &
			(hole_buckets - 1u);
		vec4 hole_b = holes[2u * hole_boxes + hole_h];
		uint hole_first = uint(hole_b.x), hole_end = uint(hole_b.x) + uint(hole_b.y);
		for (uint k = hole_first; k < hole_end; ++k)
		{
			uint i = uint(holes[hole_list + (k >> 2u)][k & 3u]);
			if (all(greaterThan(in_pos, holes[2u * i].xyz)) &&
				all(lessThan(in_pos, holes[2u * i + 1u].xyz)))
				discard;
		}
	}
