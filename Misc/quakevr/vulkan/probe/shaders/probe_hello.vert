#version 460
// A right-angled triangle: from the corner (-1, -1) `size` along x, `size` along y. With y up it runs counterclockwise.
layout(push_constant) uniform Push
{
    vec2  offset;
    float size;
    float depth;
};

void main()
{
    const vec2 corners[3] = vec2[3](vec2(0.0, 0.0), vec2(1.0, 0.0), vec2(0.0, 1.0));
    gl_Position           = vec4(vec2(-1.0) + offset + corners[gl_VertexIndex] * size, depth, 1.0);
}
