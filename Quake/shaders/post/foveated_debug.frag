layout(binding = 0) uniform usampler2D Rates;
layout(location = 0) uniform vec4 Map;  // scene pixels per image pixel (xy), 1 / the tile's size (zw)
layout(location = 1) uniform vec4 Lens; // the projection centre (image pixels), 1 / pixels per tangent
layout(location = 2) uniform vec2 Ring; // vr_upscale's radius and the ring's half width, as tangents (x 0: none)
layout(location = 3) uniform int HasRates;
layout(location = 4) uniform vec4 Quest;     // the Quest's density zones: the focal point (the drawn part's -1..1), gain (0: none), area
layout(location = 5) uniform vec2 SceneSize; // the drawn part's pixels
layout(location = 0) out vec4 Out;
void main()
{
    vec4 c = vec4(0.0);
    if(HasRates != 0)
    {
        ivec2 t = clamp(ivec2(gl_FragCoord.xy * Map.xy * Map.zw), ivec2(0), textureSize(Rates, 0) - 1);
        uint r = texelFetch(Rates, t, 0).r;
        if(r == 1u)
            c = vec4(1.0, 0.9, 0.0, 0.22);
        else if(r >= 2u)
            c = vec4(1.0, 0.15, 0.0, 0.35);
    }
    if(Quest.z > 0.0)
    {
        vec2 d = gl_FragCoord.xy * Map.xy / SceneSize * 2.0 - 1.0 - Quest.xy;
        float q = Quest.z * Quest.z * dot(d, d) - Quest.w; // the density's inverse
        if(q >= 4.0)
            c = vec4(1.0, 0.15, 0.0, 0.35);
        else if(q >= 2.0)
            c = vec4(1.0, 0.9, 0.0, 0.22);
    }
    if(Ring.x > 0.0 && abs(length((gl_FragCoord.xy - Lens.xy) * Lens.zw) - Ring.x) < Ring.y)
        c = vec4(0.0, 1.0, 1.0, 0.8);
    if(c.a <= 0.0)
        discard;
    Out = c;
}
