QVR_BLOCK
{
	vec4 Map;  // scene pixels per image pixel (xy), 1 / the tile's size (zw)
	vec4 Lens; // the projection centre (image pixels), 1 / pixels per tangent
	vec4 Quest;     // the Quest's density zones: the focal point (the drawn part's -1..1), gain (0: none), area
	vec2 Ring; // vr_upscale's radius and the ring's half width, as tangents (x 0: none)
	vec2 SceneSize; // the drawn part's pixels
	int HasRates; // 1 scene pixels, 2 runtime pixels in the top-down attachment
	QVR_TEX Rates_;
};
#define Rates QVR_U2D(Rates_)
layout(location = 0) out vec4 Out;
void main()
{
    vec4 c = vec4(0.0);
    if(HasRates != 0)
    {
        vec2 pixel = HasRates == 2 ? vec2(QVR_FRAGCOORD.x, QvrTarget.y - QVR_FRAGCOORD.y) : QVR_FRAGCOORD.xy * Map.xy;
        ivec2 t = clamp(ivec2(pixel * Map.zw), ivec2(0), textureSize(Rates, 0) - 1);
        uint r = texelFetch(Rates, t, 0).r;
        if(r == 5u)
            c = vec4(1.0, 0.9, 0.0, 0.22);
        else if(r >= 10u)
            c = vec4(1.0, 0.15, 0.0, 0.35);
    }
    if(Quest.z > 0.0)
    {
        vec2 d = QVR_FRAGCOORD.xy * Map.xy / SceneSize * 2.0 - 1.0 - Quest.xy;
        float q = Quest.z * Quest.z * dot(d, d) - Quest.w; // the density's inverse
        if(q >= 4.0)
            c = vec4(1.0, 0.15, 0.0, 0.35);
        else if(q >= 2.0)
            c = vec4(1.0, 0.9, 0.0, 0.22);
    }
    if(Ring.x > 0.0 && abs(length((QVR_FRAGCOORD.xy - Lens.xy) * Lens.zw) - Ring.x) < Ring.y)
        c = vec4(0.0, 1.0, 1.0, 0.8);
    if(c.a <= 0.0)
        discard;
    Out = c;
}
