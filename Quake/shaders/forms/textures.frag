// Every kind of texture a block can have, a function that is handed one, an array of them.
QVR_BLOCK
{
    vec2 Texel;
    QVR_TEX Flat_;
    QVR_TEX Layers_;
    QVR_TEX Cube_;
    QVR_TEX Volume_;
    QVR_TEX Samples_;
    QVR_TEX SampleLayers_;
    QVR_TEX Counts_;
    QVR_TEX Signed_;
    QVR_TEX Lookup_;
    QVR_TEX Shadows_;
    QVR_TEX Steps_[3];
    QVR_MP float Strength;
};
#define Flat QVR_2D(Flat_)
#define Layers QVR_ARRAY(Layers_)
#define Cube QVR_CUBE(Cube_)
#define Volume QVR_3D(Volume_)
#define Samples QVR_MS(Samples_)
#define SampleLayers QVR_MS_ARRAY(SampleLayers_)
#define Counts QVR_U2D(Counts_)
#define Signed QVR_I2D(Signed_)
#define Lookup QVR_U3D(Lookup_)
#define Shadows QVR_2D_SHADOW(Shadows_)

layout(location = 0) in vec2 in_uv;
layout(location = 0) out vec4 out_color;

QVR_MP vec4 Around(vec2 uv)
{
    return texture(Flat, uv + Texel) + texture(Flat, uv - Texel) + textureGather(Flat, uv);
}

void main()
{
    ivec2 at = ivec2(QVR_FRAGCOORD.xy);
    QVR_MP vec4 color = Around(in_uv) * Strength;
    color += texture(Layers, vec3(in_uv, QVR_VIEW));
    color += texture(Cube, vec3(in_uv, 1.0));
    color += textureLod(Volume, vec3(in_uv, 0.5), 0.0);
    color += texelFetch(Samples, at, 0) + texelFetch(SampleLayers, ivec3(at, QVR_VIEW), 1);
    color.r += float(texelFetch(Counts, at, 0).r) + float(texelFetch(Signed, at, 0).r) + float(texelFetch(Lookup, ivec3(at, 0), 0).r);
    color.g += texture(Shadows, vec3(in_uv, 0.5)) + float(textureSize(Flat, 0).x);
    for (int i = 0; i < 3; i++)
        color += texture(QVR_2D(Steps_[i]), in_uv);
    out_color = color;
}
