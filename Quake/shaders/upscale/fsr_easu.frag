// EASU into the upscaled texture, within the lens circle (Reach, a tangent: beyond it, nothing reads the pixel).
QVR_BLOCK
{
	vec4 Con0; // FsrEasuCon's constants (floats' bits)
	vec4 Con1;
	vec4 Con2;
	vec4 Con3;
	vec4 Lens; // the projection centre (pixels), 1 / pixels per tangent
	float Reach; // <= 0: everywhere
	QVR_TEX Source_;
};
#define Source QVR_ARRAY(Source_)
layout(location = 0) out vec4 Out;
#define FSR_EASU_F 1
#include "upscale/ffx_a.glsl"
#include "upscale/ffx_fsr1.glsl"

AF4 FsrEasuRF(AF2 p) { return textureGather(Source, vec3(p, QVR_VIEW), 0); }
AF4 FsrEasuGF(AF2 p) { return textureGather(Source, vec3(p, QVR_VIEW), 1); }
AF4 FsrEasuBF(AF2 p) { return textureGather(Source, vec3(p, QVR_VIEW), 2); }
void main()
{
    if(Reach > 0.0 && length((QVR_FRAGCOORD.xy - Lens.xy) * Lens.zw) > Reach)
    {
        Out = vec4(0.0);
        return;
    }
    AF3 c;
    FsrEasuF(c, AU2(QVR_FRAGCOORD.xy), floatBitsToUint(Con0), floatBitsToUint(Con1), floatBitsToUint(Con2),
        floatBitsToUint(Con3));
    Out = vec4(c, 1.0);
}
