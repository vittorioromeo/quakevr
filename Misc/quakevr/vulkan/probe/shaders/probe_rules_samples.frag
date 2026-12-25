#version 460
// A colour, for some of a pixel's samples (more.x).
layout(push_constant) uniform Push
{
    vec4  corners[4];
    vec4  colour;
    uvec4 more;
};

layout(location = 0) out vec4 result;

void main()
{
    result           = colour;
    gl_SampleMask[0] = int(more.x);
}
