#version 460
// more.x 0: triangles side by side, more.y of them; 1: a strip over the target's width, of as many.
layout(push_constant) uniform Push
{
    vec4  corners[4];
    vec4  colour;
    uvec4 more;
};

layout(location = 0) flat out uint vertex;

void main()
{
    const uint  i = gl_VertexIndex;
    const float n = float(more.y);
    vec2        p;

    if (more.x == 0u)
    {
        p = vec2((float(i / 3u) + (i % 3u == 1u ? 1.0 : 0.0)) / n, i % 3u == 2u ? 1.0 : 0.0);
    }
    else
    {
        p = vec2(float(i) / (n + 1.0), float(i & 1u));
    }

    gl_Position = vec4(p * 2.0 - 1.0, 0.5, 1.0);
    vertex      = i;
}
