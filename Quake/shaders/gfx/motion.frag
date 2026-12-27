// State::prevFromNow's: the same triangles again into the eye's motion target alone (temporal::beginOwnMotion), their
// texels as the scene's models write them (QVR_TEMPORAL_WRITE in common/temporal_out.glsl, TemporalBlock in common/temporal.glsl).
QVR_VIEW_BLOCK(QVR_VB_TEMPORAL) TemporalBlock { mat4 PrevViewProj; vec4 TemporalJitter; vec4 TemporalSize; };
layout(location = 0) in vec4 PrevClip;
layout(location = 1) out vec4 Motion;
void main()
{
    Motion = vec4(PrevClip.xy / PrevClip.w * 0.5 + 0.5 - (QVR_FRAGCOORD.xy * TemporalSize.xy - TemporalJitter.xy), QVR_FRAGCOORD.z, TemporalJitter.z);
}
