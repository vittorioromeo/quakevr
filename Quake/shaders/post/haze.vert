layout(location = 0) in vec4 Pos;
#include "common/stereo_views.glsl"
#include "post/haze_block.glsl"
layout(location = 0) out vec4 WorldPos;
void main()
{
    if (Params.z == 2.0) // the view's corner Pos.xy, 64 units from this eye
    {
        vec4 p = inverse(ViewProj) * vec4(Pos.xy, 0.5, 1.0);
        WorldPos = vec4(EyePos + normalize(p.xyz / p.w - EyePos) * 64.0, 0.0);
    }
    else
        WorldPos = Params.z == 1.0 ? vec4(Center.xyz + Pos.xyz * Radii.xyz, 0.0) : Pos;
    gl_Position = ViewProj * vec4(WorldPos.xyz, 1.0);
}
