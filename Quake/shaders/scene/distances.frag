QVR_BLOCK
{
	vec2 Proj; // reversed Z: clip z = x * w + y
	ivec4 Bounds; // first and last depth texel of this view, inclusive
	QVR_TEX Depth_;
	QVR_TEX DepthSamples_; // MULTISAMPLED
};
#if MULTISAMPLED
#define Depth QVR_MS_ARRAY(DepthSamples_)
#else
#define Depth QVR_ARRAY(Depth_)
#endif
layout(location = 0) out float Out;
void main()
{
    ivec2 p = ivec2(QVR_FRAGCOORD.xy) * 2;
    // A tile can start or end at an odd pixel. Keep all four taps in this view.
    ivec2 lo = clamp(p, Bounds.xy, Bounds.zw);
    ivec2 hi = clamp(p + 1, Bounds.xy, Bounds.zw);
    float a = texelFetch(Depth, ivec3(lo, QVR_VIEW), 0).r;
    float b = texelFetch(Depth, ivec3(hi.x, lo.y, QVR_VIEW), 0).r;
    float c = texelFetch(Depth, ivec3(lo.x, hi.y, QVR_VIEW), 0).r;
    float d = texelFetch(Depth, ivec3(hi, QVR_VIEW), 0).r;
    float z = max(max(a, b), max(c, d));
    Out = Proj.y / (z - Proj.x);
}
