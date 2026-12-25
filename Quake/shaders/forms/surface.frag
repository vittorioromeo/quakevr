// What a scene's shader has: the view's images and buffers, the settings word, textures by index from a record, marks as a variant.
#include "view.glsl"

QVR_BLOCK
{
    vec4 Offset;
    vec3 Scale;
    float Exit;
    uint FirstPose;
};

QVR_VIEW_IMAGE(QVR_VI_SHADOWS) sampler2DShadow ShadowAtlas;
QVR_VIEW_IMAGE(QVR_VI_SHADOWS_STATIC) sampler2DShadow ShadowAtlasStatic;
QVR_VIEW_IMAGE(QVR_VI_CLUSTERS) usampler3D Clusters;
QVR_VIEW_IMAGE(QVR_VI_LIGHTMAP) sampler2D LightMap;
QVR_VIEW_IMAGE(QVR_VI_OPAQUE_SCENE) sampler2DArray OpaqueScene;
QVR_VIEW_IMAGE(QVR_VI_LIQUID_VOLUME) sampler3D LiquidVolume;
QVR_VIEW_IMAGE(QVR_VI_ENV_CUBE) samplerCube EnvCube;
QVR_VIEW_IMAGE(QVR_VI_RAIN_MAP) isampler2D RainMap;

struct FormsSkin
{
    QVR_TEX Color_;
    QVR_TEX Glow_;
};

QVR_BUFFER(3) readonly buffer FormsSkins { FormsSkin Skins[]; };
QVR_BUFFER(9) buffer FormsMarks { uint Marks[]; };

layout(location = 0) in vec2 in_uv;
layout(location = 1) in vec3 in_normal;
layout(location = 2) flat in uint in_skin;
layout(location = 0) out vec4 out_color;
layout(location = 1) out vec2 out_motion;

QVR_MP vec4 Skin(QVR_TEX skin, vec2 uv) { return texture(QVR_2D_MIXED(skin), uv); }

void main()
{
    vec4 at = QVR_FRAGCOORD;
    QVR_MP vec4 color = Skin(Skins[in_skin].Color_, in_uv);
#if MODE == MODE_HOLES
    if (color.a < 0.5)
        discard;
#endif
    if ((QVR_SETTINGS & QVR_MODEL_NO_GLOW) == 0u)
        color += Skin(Skins[in_skin].Glow_, in_uv);
    if (QVR_SHADOW_FILTER > 1u)
        color.rgb *= texture(ShadowAtlas, vec3(at.xy * QvrTarget.zw, at.z)) + texture(ShadowAtlasStatic, vec3(in_uv, at.z));
    color.rgb += texture(LightMap, in_uv).rgb * FormsStyles[texelFetch(Clusters, ivec3(at.xy, 0), 0).r & 63u] * FormsLight[0].rgb;
    color.rgb += textureLod(OpaqueScene, vec3(in_uv, QVR_VIEW), 0.0).rgb + textureLod(LiquidVolume, in_normal, 0.0).rgb + textureLod(EnvCube, in_normal, 0.0).rgb;
    color.r += float(texelFetch(RainMap, ivec2(at.xy), 0).r) + FormsColors[FormsGrid.x & 3u].r * Exit;
#if MARKS
    Marks[in_skin] = 1u;
#endif
#if DIRECT
    color.rgb = pow(color.rgb, vec3(0.45));
#endif
    out_color = color;
    out_motion = vec2(QVR_DFDY(in_uv.y), dFdx(in_uv.x));
}
