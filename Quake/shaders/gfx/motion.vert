layout(location = 0) in vec3 Pos;
layout(location = 0) uniform mat4 MVP;
layout(location = 1) uniform mat4 PrevFromNow;
// State::prevFromNow's: the same triangles again into the eye's motion target alone (temporal::beginOwnMotion), their
// texels as the scene's models write them (QVR_TEMPORAL_WRITE, vr_glsl.h; its block QVR_TEMPORAL_BLOCK's, binding 7).
layout(std140, binding = 7) uniform TemporalBlock { mat4 PrevViewProj; vec4 TemporalJitter; vec4 TemporalSize; };
layout(location = 0) out vec4 PrevClip;
void main()
{
    gl_Position = MVP * vec4(Pos, 1.0);
    PrevClip = PrevViewProj * (PrevFromNow * vec4(Pos, 1.0));
}
