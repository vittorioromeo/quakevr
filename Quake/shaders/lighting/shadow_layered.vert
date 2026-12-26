struct Draw
{
    mat4 MVP[6];
    vec4 ClipPlane;
};
QVR_BUFFER(7) readonly buffer DrawBuffer
{
    Draw draws[];
};
layout(location = 0) in uint Entry;
layout(location = 1) in vec3 Pos;
#if QVR_HOLES
layout(location = 0) out vec3 in_pos;
#endif
void main()
{
    uint face = Entry & 7u;
    uint draw = Entry >> 3;
    gl_Position = draws[draw].MVP[face] * vec4(Pos, 1.0);
    QVR_CLIP(0, dot(draws[draw].ClipPlane, vec4(Pos, 1.0)));
    gl_ViewportIndex = int(face);
#if QVR_HOLES
    in_pos = Pos;
#endif
}
