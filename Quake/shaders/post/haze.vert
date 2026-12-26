layout(location = 0) in vec4 Pos;
#include "common/stereo_views.glsl"
#include "post/haze_block.glsl"
layout(location = 0) out vec4 WorldPos;
void main()
{
    WorldPos = Params.z == 1.0 ? vec4(Center.xyz + Pos.xyz * Radii.xyz, 0.0) : Pos;
    gl_Position = ViewProj * vec4(WorldPos.xyz, 1.0);
}
