// Every kind of texture that a block can have, one at a time.
QVR_BLOCK
{
    vec4 At; // uv of the picture's corner, then what the kind needs
    vec2 Step; // uv a pixel
    float Lod;
    uint Which;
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
    QVR_TEX Mixed_[2];
};
layout(location = 0) out vec4 out_color;

void main()
{
    vec2 uv = At.xy + QVR_FRAGCOORD.xy * Step;
    ivec2 at = ivec2(QVR_FRAGCOORD.xy);
    vec4 c = vec4(-1.0);
    switch (Which)
    {
    case 0u: c = textureLod(QVR_2D(Flat_), uv, Lod); break;
    case 1u: c = textureLod(QVR_ARRAY(Layers_), vec3(uv, At.z), Lod); break;
    case 2u: c = textureLod(QVR_CUBE(Cube_), At.xyz, Lod); break;
    case 3u: c = textureLod(QVR_3D(Volume_), vec3(uv, At.z), Lod); break;
    case 4u: c = texelFetch(QVR_MS(Samples_), at, int(At.w)); break;
    case 5u: c = texelFetch(QVR_MS_ARRAY(SampleLayers_), ivec3(at, int(At.z)), int(At.w)); break;
    case 6u: c = vec4(texelFetch(QVR_U2D(Counts_), at, 0)); break;
    case 7u: c = vec4(texelFetch(QVR_I2D(Signed_), at, 0)); break;
    case 8u: c = vec4(texelFetch(QVR_U3D(Lookup_), ivec3(at, int(At.z)), 0)); break;
    case 9u: c = vec4(textureLod(QVR_2D_SHADOW(Shadows_), vec3(uv, At.z), 0.0)); break;
    case 10u: c = textureLod(QVR_2D_MIXED(Mixed_[at.x & 1]), uv, Lod); break;
    }
    out_color = c;
}
