#version 460
// One triangle over the whole target: from the vertex's number, or from a vertex buffer.
// VARIANT fed: -DFED=1
#ifdef FED
layout(location = 0) in vec2 corner;
#endif

void main()
{
#ifdef FED
    gl_Position = vec4(corner, 0, 1);
#else
    gl_Position = vec4(gl_VertexIndex == 1 ? 3 : -1, gl_VertexIndex == 2 ? 3 : -1, 0, 1);
#endif
}
