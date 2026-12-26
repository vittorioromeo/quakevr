// The full-screen triangle's vertex shader (no inputs: gl_VertexID's three corners cover the viewport), the one the
// VR module's full-screen passes share (bloom, dynres, flatlook, foveated, the mirror, TAA's apply, upscale, the visor,
// the water's distances).
void main()
{
    ivec2 v = ivec2(gl_VertexIndex & 1, gl_VertexIndex >> 1);
    gl_Position = vec4(vec2(v) * 4.0 - 1.0, 0.0, 1.0);
}
