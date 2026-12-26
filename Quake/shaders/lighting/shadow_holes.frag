// (the world's casters only: their positions are the world's; QVR_CF_WORLD_STATIC always theirs)
#include "world/holes.glsl"
const uint QVR_CF_WORLD_STATIC = 0x40000000u;
const uint in_flags = QVR_CF_WORLD_STATIC;
layout(location = 0) in vec3 in_pos;
void main()
{
#include "world/holes_discard.glsl"
}
