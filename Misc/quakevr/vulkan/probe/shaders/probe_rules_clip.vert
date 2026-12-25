#version 460
// Three clip planes, written as the design's prelude writes them, or always (constant 1).
layout(constant_id = 0) const uint QVR_PLANES = 0u;
layout(constant_id = 1) const uint ALWAYS     = 0u;

layout(push_constant) uniform Push
{
    vec4  corners[4];
    vec4  colour;
    uvec4 more;
};

out float gl_ClipDistance[3];

#define QVR_CLIP(N, DISTANCE) gl_ClipDistance[N] = (QVR_PLANES & (1u << N)) != 0u || ALWAYS != 0u ? (DISTANCE) : 1.0

void main()
{
    const uint order[6] = uint[6](0, 1, 2, 0, 2, 3);
    gl_Position         = corners[order[gl_VertexIndex]];
    QVR_CLIP(0, gl_Position.x);
    QVR_CLIP(1, gl_Position.y);
    QVR_CLIP(2, -1.0);
}
