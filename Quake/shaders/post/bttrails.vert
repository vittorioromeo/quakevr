#include "common/stereo_views.glsl"
layout(location = 0) in vec4 Pos;   // xyz the world, w across the ribbon (-1 .. 1)
layout(location = 1) in vec4 Side;  // xyz the way across it (unit), w its half width
layout(location = 2) in vec4 Data;  // x its strength here (0 .. 1), y the odometer (units), z its seed
layout(location = 0) out vec4 ClipPos; // xyw of the point in clip space, then its place across the ribbon
layout(location = 1) out vec4 SideClip; // xyw of a unit step across it, then the half width
layout(location = 2) out vec3 DataOut;
void main()
{
    gl_Position = ViewProj * vec4(Pos.xyz, 1.0);
    ClipPos = vec4(gl_Position.xyw, Pos.w);
    SideClip = vec4((ViewProj * vec4(Side.xyz, 0.0)).xyw, Side.w);
    DataOut = Data.xyz;
}
