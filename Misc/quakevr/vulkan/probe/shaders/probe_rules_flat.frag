#version 460
layout(location = 0) flat in uint vertex;
layout(location = 0) out uvec4 result;

void main()
{
    result = uvec4(vertex, uint(gl_PrimitiveID), 0u, 1u); // (gl_PrimitiveID here needs the geometryShader feature)
}
