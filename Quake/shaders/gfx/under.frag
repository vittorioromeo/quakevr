// The particles composited (premultiplied, with their coverage in alpha) over the scene.
QVR_BLOCK
{
	QVR_TEX Under_;
};
#define Under QVR_ARRAY(Under_)
layout(location = 0) out vec4 result;
void main()
{
    ivec2 pixel = ivec2(QVR_FRAGCOORD.xy);
    result = texelFetch(Under, ivec3(pixel, QVR_VIEW), 0);
    if(result == vec4(0.0))
        discard;
}
