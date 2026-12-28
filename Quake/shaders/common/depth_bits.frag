QVR_BLOCK
{
	int Level;
	QVR_TEX Depth_;
};
#define Depth QVR_2D(Depth_)
layout(location = 0) out uvec4 Bits;
void main()
{
    ivec2 pixel = ivec2(QVR_FRAGCOORD.xy);
    Bits = uvec4(floatBitsToUint(texelFetch(Depth, pixel, Level).r), 0u, 0u, 0u);
}
