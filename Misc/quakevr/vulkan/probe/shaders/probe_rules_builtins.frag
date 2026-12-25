#version 460
layout(location = 0) flat in uvec4 numbers;
layout(location = 1) flat in uvec4 more2;
layout(location = 0) out uvec4 first;
layout(location = 1) out uvec4 second;

void main()
{
    first  = numbers;
    second = uvec4(more2.xyz, uint(gl_PrimitiveID));
}
