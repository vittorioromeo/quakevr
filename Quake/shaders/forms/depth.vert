// Depth alone: a program without a fragment stage. The matrix is the draw's.
QVR_BLOCK
{
    mat4 Matrix;
};

layout(location = 0) in vec3 in_pos;

void main()
{
    gl_Position = Matrix * vec4(in_pos, 1.0);
}
