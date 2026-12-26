// Restore the current HUD over the interpolated scene. Source texels stay
// in renderer row order until the flipped swapchain pass.
QVR_BLOCK
{
    vec4 Params; // gain, generated frame, PQ output
    QVR_TEX Real_;
    QVR_TEX Bare_;
    QVR_TEX Made_;
};
layout(location = 0) in vec2 UV;
layout(location = 0) out vec4 Out;
#include "common/hdr10.glsl"
void main()
{
    ivec2 size = textureSize(QVR_2D(Real_), 0);
    ivec2 p = clamp(ivec2(UV * vec2(size)), ivec2(0), size - 1);
    vec3 c = texelFetch(QVR_2D(Real_), p, 0).rgb;
    if (Params.y != 0.0 && all(equal(c, texelFetch(QVR_2D(Bare_), p, 0).rgb)))
        c = texelFetch(QVR_2D(Made_), p, 0).rgb;
    c *= Params.x;
    Out = vec4(Params.z > 0.0 ? hdr10(c) : c, 1.0);
}
