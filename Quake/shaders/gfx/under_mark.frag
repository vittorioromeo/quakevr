// A full-screen triangle (halfCompositeVs). Marks (the stencil bit) the pixels as opaque as Opaque.
QVR_BLOCK
{
	float Opaque;
	QVR_TEX Under_;
};
#define Under QVR_ARRAY(Under_)
void main()
{
    ivec2 pixel = ivec2(QVR_FRAGCOORD.xy);
    if(texelFetch(Under, ivec3(pixel, QVR_VIEW), 0).a < Opaque)
        discard;
}
