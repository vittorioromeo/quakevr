// A full-screen triangle (halfCompositeVs). Marks (the stencil bit) the pixels as opaque as Opaque.
QVR_BLOCK
{
	float Opaque;
	QVR_TEX Under_;
};
#define Under QVR_ARRAY(Under_)
void main()
{
    if(texelFetch(Under, ivec3(ivec2(QVR_FRAGCOORD.xy), QVR_VIEW), 0).a < Opaque)
        discard;
}
