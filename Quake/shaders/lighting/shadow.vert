// (QVR_HOLES: the world's position on to holesFs, the carved world's discard)
layout(location = 0) uniform mat4 MVP;
layout(location = 4) uniform vec4 ClipPlane;
layout(location = 0) in vec3 Pos;
#ifdef QVR_HOLES
out vec3 in_pos;
#endif
void main()
{
    gl_Position = MVP * vec4(Pos, 1.0);
    gl_ClipDistance[0] = dot(ClipPlane, vec4(Pos, 1.0));
#ifdef QVR_HOLES
    in_pos = Pos;
#endif
}
