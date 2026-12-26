// The same HDR frame resolved for SDR screenshots and video capture.
QVR_BLOCK
{
	vec4 Tone; // knee, white point
	QVR_TEX Src_;
};
#define Src QVR_2D(Src_)
layout(location = 0) out vec4 Out;
#include "common/tone.glsl"

void main()
{
    Out = vec4(clamp(QvrTonemap(max(texelFetch(Src, ivec2(QVR_FRAGCOORD.xy), 0).rgb, 0.0), Tone.xy), 0.0, 1.0), 1.0);
}
