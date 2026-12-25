#version 460
// A quad (6 vertices) or a triangle (3) with its corners given in clip space. In the order probe_rules.cpp's quad() has
// them it runs counterclockwise with y up.
layout(push_constant) uniform Push
{
    vec4  corners[4];
    vec4  colour;
    uvec4 more;
};

layout(location = 0) out vec2 uv; // 0 to 1 over the whole of clip space: what a full-screen pass samples with in GL

void main()
{
    const uint order[6] = uint[6](0, 1, 2, 0, 2, 3);
    gl_Position         = corners[order[gl_VertexIndex]];
    uv                  = gl_Position.xy / gl_Position.w * 0.5 + 0.5;
}
