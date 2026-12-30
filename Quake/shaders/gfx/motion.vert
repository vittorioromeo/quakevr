#include "gfx/placed.glsl"
layout(location = 0) in vec3 Pos;
QVR_BLOCK
{
	mat4 Mvps[2]; // each eye's
	mat4 PrevFromNow;
	mat4 Model; // zero for vertices already in world space
};
#define MVP Mvps[QVR_VIEW]
// State::prevFromNow's: the same triangles again into the eye's motion target alone (temporal::beginOwnMotion), their
// texels as the scene's models write them (QVR_TEMPORAL_WRITE in common/temporal_out.glsl, TemporalBlock in common/temporal.glsl).
#include "common/temporal.glsl"
layout(location = 0) out vec4 PrevClip;
void main()
{
    vec3 p = Model[3].w != 0.0 ? Placed(Model, Pos) : Pos;
    gl_Position = MVP * vec4(p, 1.0);
    PrevClip = PrevViewProj * (PrevFromNow * vec4(p, 1.0));
}
