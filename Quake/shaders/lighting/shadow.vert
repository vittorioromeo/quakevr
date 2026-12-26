// (QVR_HOLES: the world's position on to holesFs, the carved world's discard)
QVR_BLOCK
{
	mat4 MVP;
	vec4 ClipPlane;
};
layout(location = 0) in vec3 Pos;
#if QVR_HOLES
layout(location = 0) out vec3 in_pos;
#endif
void main()
{
    gl_Position = MVP * vec4(Pos, 1.0);
    QVR_CLIP(0, dot(ClipPlane, vec4(Pos, 1.0)));
#if QVR_HOLES
    in_pos = Pos;
#endif
}
