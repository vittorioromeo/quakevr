// (QVR_HOLES: the world's position on to holesFs, the carved world's discard)
#if QVR_FENCE
#include "lighting/shadow_fence.glsl"
layout(location = 1) in vec4 UV;
layout(location = 0) out vec2 in_uv;
#else
QVR_BLOCK
{
	mat4 MVP;
	vec4 ClipPlane;
};
#endif
layout(location = 0) in vec3 Pos;
#if QVR_HOLES
layout(location = 0) out vec3 in_pos;
#endif
void main()
{
#if QVR_FENCE
    in_uv = UV.xy;
#endif
    gl_Position = MVP * vec4(Pos, 1.0);
    QVR_CLIP(0, dot(ClipPlane, vec4(Pos, 1.0)));
#if QVR_HOLES
    in_pos = Pos;
#endif
}
