// Premultiplied: over the scene as the particles themselves would have been. Each texel is the scene's pixels 2x, 2y
// .. 2x + 1, 2y + 1 (the scene's viewport halved).
QVR_BLOCK
{
	vec4 Drawn; // the drawn part's texels' centres in Half's uv (lo xy, hi xy): as clamp-to-edge
	vec2 Scale;
	QVR_TEX Half_;
};
#define Half QVR_ARRAY(Half_)
layout(location = 0) out vec4 result;
void main()
{
    vec2 uv = clamp(QVR_FRAGCOORD.xy * Scale, Drawn.xy, Drawn.zw);
    result = texture(Half, vec3(uv, QVR_VIEW));
    if(result == vec4(0.0))
        discard;
}
