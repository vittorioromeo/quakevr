// The eye's image: the upscaled texture within the circle (Mode 1: RCAS on it, 0: as it is), the rendered image's
// bilinear tap outside, blended between the tangents Radius.y and Radius.x.
layout(binding = 0) uniform sampler2D Source;
layout(binding = 1) uniform sampler2D Up;
layout(location = 0) uniform vec4 Lens;
layout(location = 1) uniform vec2 Radius; // x <= 0: everywhere
layout(location = 2) uniform vec2 InvSize; // the image's pixels to the source's uv (1 / the image's size, times the source's drawn part)
layout(location = 3) uniform float RcasSharpness; // FsrRcasCon's con[0]
layout(location = 4) uniform int Mode;
layout(location = 5) uniform vec2 Offset; // the image's corner in the target (the window's view: r_refdef.vrect's)
layout(location = 0) out vec4 Out;
#define FSR_RCAS_F 1
#include "upscale/ffx_a.glsl"
#include "upscale/ffx_fsr1.glsl"

AF4 FsrRcasLoadF(ASU2 p) { return texelFetch(Up, clamp(p, ivec2(0), textureSize(Up, 0) - 1), 0); }
void FsrRcasInputF(inout AF1 r, inout AF1 g, inout AF1 b) {}
void main()
{
    vec2 p = gl_FragCoord.xy - Offset;
    float w = 1.0;
    if(Radius.x > 0.0)
        w = 1.0 - smoothstep(Radius.y, Radius.x, length((p - Lens.xy) * Lens.zw));
    vec3 c = vec3(0.0);
    if(w < 1.0)
        c = textureLod(Source, p * InvSize, 0.0).rgb;
    if(w > 0.0)
    {
        vec3 u;
        if(Mode == 1)
            FsrRcasF(u.r, u.g, u.b, AU2(p), AU4(floatBitsToUint(RcasSharpness), 0u, 0u, 0u));
        else
            u = texelFetch(Up, ivec2(p), 0).rgb;
        c = mix(c, u, w);
    }
    Out = vec4(c, 1.0);
}
