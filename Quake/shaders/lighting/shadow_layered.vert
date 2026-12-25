struct Draw
{
    mat4 MVP[6];
    vec4 ClipPlane;
};
layout(std430, binding = 7) restrict readonly buffer DrawBuffer
{
    Draw draws[];
};
layout(location = 0) in uint Entry;
layout(location = 1) in vec3 Pos;
#ifdef QVR_HOLES
out vec3 in_pos;
#endif
void main()
{
    uint face = Entry & 7u;
    uint draw = Entry >> 3;
    gl_Position = draws[draw].MVP[face] * vec4(Pos, 1.0);
    gl_ClipDistance[0] = dot(draws[draw].ClipPlane, vec4(Pos, 1.0));
    gl_ViewportIndex = int(face);
#ifdef QVR_HOLES
    in_pos = Pos;
#endif
}
