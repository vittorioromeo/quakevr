layout(location = 0) in vec3 Pos;
QVR_BLOCK
{
	mat4 Mvps[2]; // each eye's
	mat4 PrevFromNow;
};
#define MVP Mvps[QVR_VIEW]
// State::prevFromNow's: the same triangles again into the eye's motion target alone (temporal::beginOwnMotion), their
// texels as the scene's models write them (QVR_TEMPORAL_WRITE in common/temporal_out.glsl, TemporalBlock in common/temporal.glsl).
#include "common/temporal.glsl"
layout(location = 0) out vec4 PrevClip;
void main()
{
    gl_Position = MVP * vec4(Pos, 1.0);
    PrevClip = PrevViewProj * (PrevFromNow * vec4(Pos, 1.0));
}
