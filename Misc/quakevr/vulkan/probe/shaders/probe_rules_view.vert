#version 460
#extension GL_EXT_multiview : require
// A quad that tells the views apart.
layout(push_constant) uniform Push
{
    vec4  corners[4];
    vec4  colour;
    uvec4 more;
};

void main()
{
    const uint order[6] = uint[6](0, 1, 2, 0, 2, 3);
    gl_Position         = corners[order[gl_VertexIndex]];
    gl_Position.x += float(gl_ViewIndex) * 0.5;
}
