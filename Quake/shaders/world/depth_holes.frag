// the opaque world's depth pre-pass while the carved world has boxes (glprogs.world_depth_holes,
// r_world.c; vr/vr_geomod_draw.cpp): the vertex-only glprogs.world_depth kept for when none are (its depthonly form is
// the bound path's fast one, r_world_arrays.c) -- the pre-pass must discard the world's own fragments in a box too,
// else their depth keeps the crater occluded. No gl_FragDepth of its own (the vertex shader's depths, as the vertex-only pass
// gave: the invariant depth matching holds); the one output is written and masked off (the pre-pass draws with the
// colour mask off, r_world.c).
#include "world/holes.glsl"

const uint QVR_CF_WORLD_STATIC = 0x40000000u; // (WORLD_CALLDATA_BUFFER's: the carved world's boxes, vr/vr_geomod.cpp)
layout(location=0) flat in uint in_flags;
layout(location=2) in vec3 in_pos;
layout(location=0) out vec4 qvr_holes_depth;

void main()
{
#include "world/holes_discard.glsl"
	qvr_holes_depth = vec4(0.0);
}
