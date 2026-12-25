// EASU into the upscaled texture, within the lens circle (Reach, a tangent: beyond it, nothing reads the pixel).
layout(binding = 0) uniform sampler2D Source;
layout(location = 0) uniform vec4 Con0; // FsrEasuCon's constants (floats' bits)
layout(location = 1) uniform vec4 Con1;
layout(location = 2) uniform vec4 Con2;
layout(location = 3) uniform vec4 Con3;
layout(location = 4) uniform vec4 Lens; // the projection centre (pixels), 1 / pixels per tangent
layout(location = 5) uniform float Reach; // <= 0: everywhere
layout(location = 0) out vec4 Out;
#define FSR_EASU_F 1
#include "upscale/ffx_a.glsl"
#include "upscale/ffx_fsr1.glsl"

AF4 FsrEasuRF(AF2 p) { return textureGather(Source, p, 0); }
AF4 FsrEasuGF(AF2 p) { return textureGather(Source, p, 1); }
AF4 FsrEasuBF(AF2 p) { return textureGather(Source, p, 2); }
void main()
{
    if(Reach > 0.0 && length((gl_FragCoord.xy - Lens.xy) * Lens.zw) > Reach)
    {
        Out = vec4(0.0);
        return;
    }
    AF3 c;
    FsrEasuF(c, AU2(gl_FragCoord.xy), floatBitsToUint(Con0), floatBitsToUint(Con1), floatBitsToUint(Con2),
        floatBitsToUint(Con3));
    Out = vec4(c, 1.0);
}
