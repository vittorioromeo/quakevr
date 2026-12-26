// State::prevFromNow's: the same triangles again into the eye's motion target alone (temporal::beginOwnMotion), their
// texels as the scene's models write them (QVR_TEMPORAL_WRITE, vr_glsl.h; its block QVR_TEMPORAL_BLOCK's, binding 7).
layout(std140, binding = 7) uniform TemporalBlock { mat4 PrevViewProj; vec4 TemporalJitter; vec4 TemporalSize; };
layout(location = 0) in vec4 PrevClip;
layout(location = 1) out vec4 Motion;
void main()
{
    Motion = vec4(PrevClip.xy / PrevClip.w * 0.5 + 0.5 - (gl_FragCoord.xy * TemporalSize.xy - TemporalJitter.xy), gl_FragCoord.z, TemporalJitter.z);
}
