// readTexImage's ES form's depth copy: a triangle over the target, each texel's depth bits as an unsigned integer.
void main()
{
    gl_Position = vec4(float((gl_VertexIndex & 1) * 4 - 1), float((gl_VertexIndex & 2) * 2 - 1), 0.0, 1.0);
}
