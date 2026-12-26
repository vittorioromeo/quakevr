// Interpolated coordinates also cover the short interval during a window resize.
// The presentation viewport already flips the triangle into surface coordinates.
layout(location = 0) out vec2 UV;

void main()
{
    UV = vec2(gl_VertexIndex & 1, gl_VertexIndex >> 1) * 2.0;
    gl_Position = vec4(UV * 2.0 - 1.0, 0.0, 1.0);
}
