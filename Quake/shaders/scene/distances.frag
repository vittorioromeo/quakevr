QVR_BLOCK
{
	vec3 Proj; // clip z = x * w + y; z 1: depth is clip z (reversed Z), 0: (clip z + 1) / 2
	QVR_TEX Depth_;
	QVR_TEX DepthSamples_; // MULTISAMPLED
};
#if MULTISAMPLED
#define Depth QVR_MS_ARRAY(DepthSamples_)
#define DEPTH_SIZE textureSize(Depth).xy
#else
#define Depth QVR_ARRAY(Depth_)
#define DEPTH_SIZE textureSize(Depth, 0).xy
#endif
layout(location = 0) out float Out;
void main()
{
    ivec2 p = ivec2(QVR_FRAGCOORD.xy) * 2;
    ivec2 last = DEPTH_SIZE - 1;
    float a = texelFetch(Depth, ivec3(min(p, last), QVR_VIEW), 0).r;
    float b = texelFetch(Depth, ivec3(min(p + ivec2(1, 0), last), QVR_VIEW), 0).r;
    float c = texelFetch(Depth, ivec3(min(p + ivec2(0, 1), last), QVR_VIEW), 0).r;
    float d = texelFetch(Depth, ivec3(min(p + ivec2(1, 1), last), QVR_VIEW), 0).r;
    float z = Proj.z > 0.5 ? max(max(a, b), max(c, d)) : min(min(a, b), min(c, d)) * 2.0 - 1.0;
    Out = Proj.y / (z - Proj.x);
}
