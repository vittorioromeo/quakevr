// The lightmap as the world shader reads it (its styles, the contrast), times the face's average colour, doubled
// (Quake's overbright), plus its glowing texels. The water's cube (Textured 1): the faces' own textures where they
// have them (the albedo's alpha 1, a cutout's 0.5; the world shader's split of the fullbright texels, alpha 0, and
// its fullbright texture on unit 2), and in alpha how far the texel is from the cube's centre, in units.
layout(binding = 0) uniform sampler2D LMTex;
layout(binding = 1) uniform sampler2D Tex;
layout(binding = 2) uniform sampler2D FullbrightTex;
layout(location = 1) uniform float Contrast;
layout(location = 98) uniform float Ambient; // QVR: the room's own fill light (vr_ambient_light), as in the world shader
layout(location = 96) uniform int Textured; // 0: the colours (the weapons' cube); 1: the textures, 2: and a fullbright one
layout(location = 97) uniform vec3 Centre;
layout(location = 0) in vec2 in_lmuv;
layout(location = 1) flat in vec4 in_albedo;
layout(location = 2) flat in vec3 in_emissive;
layout(location = 3) flat in vec4 in_styles;
layout(location = 4) flat in float in_lmofs;
layout(location = 5) in vec3 in_pos;
layout(location = 6) in vec2 in_uv;
layout(location = 0) out vec4 Out;
void main()
{
    vec4 tex = vec4(1.0);
    bool textured = Textured > 0 && in_albedo.a > 0.25;
    if(textured)
    {
        tex = texture(Tex, in_uv, 1.0); // a little blurrier than the eyes' (the cube's texels are coarse)
        if(in_albedo.a < 0.75 && tex.a < 0.666) // a cutout's holes
            discard;
    }
    vec4 lm0 = textureLod(LMTex, in_lmuv, 0.0);
    vec3 light;
    if(in_styles.y < 0.0)
        light = in_styles.x * lm0.rgb;
    else
    {
        vec4 lm1 = textureLod(LMTex, vec2(in_lmuv.x + in_lmofs, in_lmuv.y), 0.0);
        if(in_styles.z < 0.0)
            light = in_styles.x * lm0.rgb + in_styles.y * lm1.rgb;
        else
        {
            vec4 lm2 = textureLod(LMTex, vec2(in_lmuv.x + in_lmofs * 2.0, in_lmuv.y), 0.0);
            light = vec3(dot(in_styles, lm0), dot(in_styles, lm1), dot(in_styles, lm2));
        }
    }
    if(Contrast != 1.0 || Ambient > 0.0) // the same curve as the world's (qvr::lighting::lightCurve): the fill light, then the contrast
        light = 0.5 * pow(max(light, vec3(0.0)) * 2.0 + Ambient, vec3(Contrast));
    float dist = distance(in_pos, Centre);
    if(!textured)
    {
        Out = vec4(in_albedo.rgb * light * 2.0 + in_emissive, dist);
        return;
    }
    vec3 c = in_albedo.a < 0.75 ? tex.rgb * light * 2.0 : mix(tex.rgb, tex.rgb * light * 2.0, tex.a);
    if(Textured > 1)
        c += texture(FullbrightTex, in_uv, 1.0).rgb;
    Out = vec4(c, dist);
}
