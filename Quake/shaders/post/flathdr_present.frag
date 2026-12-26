// The float scene into a Vulkan scRGB or HDR10 presentation image.
QVR_BLOCK
{
	vec4 Map;   // paper white / 80, the top (sceneTop), HDR10, spare
	vec4 Curve; // decode gamma, whiten, knee, white point
	QVR_TEX Src_;
};
#define Src QVR_2D(Src_)
layout(location = 0) in vec2 UV;
layout(location = 0) out vec4 Out;
#include "common/tone.glsl"

// ITU-R BT.2100 PQ from linear Rec.709 in units of 80 nits. The swapchain
// color space is uniform across a frame. Avoid this work for linear scRGB.
vec3 hdr10(vec3 rgb)
{
    const mat3 rec2020 = mat3(0.627404, 0.069097, 0.016391,
                              0.329283, 0.919540, 0.088013,
                              0.043313, 0.011363, 0.895596);
    vec3 y = pow(clamp((rec2020 * rgb) * 0.008, 0.0, 1.0), vec3(2610.0 / 16384.0));
    return pow((3424.0 / 4096.0 + (2413.0 / 128.0) * y) /
               (1.0 + (2392.0 / 128.0) * y), vec3(2523.0 / 32.0));
}

void main()
{
    ivec2 size = textureSize(Src, 0);
    ivec2 p = ivec2(UV * vec2(size));
    p = clamp(p, ivec2(0), size - 1);
    vec3 c = QvrTonemapTo(max(texelFetch(Src, p, 0).rgb, 0.0), Curve.zw, Map.y);
    if (Curve.y > 0.0)
    {
        float m = max(c.r, max(c.g, c.b));
        c = mix(c, vec3(m), Curve.y * clamp((m - 1.0) / max(Map.y - 1.0, 1e-3), 0.0, 1.0));
    }
    vec3 display = pow(c, vec3(Curve.x)) * Map.x;
    Out = vec4(Map.z > 0.0 ? hdr10(display) : display, 1.0);
}
