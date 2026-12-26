// A vertex shader that writes.
#include "rect.glsl"
QVR_BUFFER(1) writeonly buffer TestWritten { uint Written[]; };

void main()
{
    Written[gl_VertexIndex] = uint(gl_VertexIndex) * 7u + (Which >> 8);
    vec2 at = vec2(gl_VertexIndex & 1, gl_VertexIndex >> 1 & 1) * 0.5;
    gl_Position = vec4(at, 0.5, 1.0);
}
