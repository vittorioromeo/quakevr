// The world's own attributes (glvert_t: position, texture and lightmap coordinates, the lightmap's offset to its
// other styles, the styles), and each face's colours from the colour buffer.
// (Made once, where the program is: returned by value, nothing kept.)
#include "common/constants.glsl"
#define NSTYLES MAX_LIGHTSTYLES

layout(location = 0) in vec3 in_pos;
layout(location = 1) in vec4 in_uv;
layout(location = 2) in float in_lmofs;
layout(location = 3) in ivec4 in_styles;
layout(location = 4) in vec4 in_albedo;
layout(location = 5) in vec4 in_emissive;
layout(location = 0) uniform mat4 ViewProj;
layout(location = 2) uniform float Styles[NSTYLES];
layout(location = 95) uniform vec2 LightmapScale; // brushgrow: the vertices' lightmap coordinates to the texture now (R_LightmapVScale)
layout(location = 0) out vec2 out_lmuv;
layout(location = 1) flat out vec4 out_albedo;
layout(location = 2) flat out vec3 out_emissive;
layout(location = 3) flat out vec4 out_styles;
layout(location = 4) flat out float out_lmofs;
layout(location = 5) out vec3 out_pos;
layout(location = 6) out vec2 out_uv;
float Style(int i)
{
    return i < NSTYLES ? Styles[i] : 1.0;
}
void main()
{
    gl_Position = ViewProj * vec4(in_pos, 1.0);
    out_lmuv = in_uv.zw * LightmapScale;
    out_pos = in_pos;
    out_uv = in_uv.xy;
    out_albedo = in_albedo;
    out_emissive = in_emissive.rgb;
    out_lmofs = in_lmofs;
    out_styles.x = Style(in_styles.x);
    if(in_styles.y == 255)
        out_styles.yzw = vec3(-1.0);
    else if(in_styles.z == 255)
        out_styles.yzw = vec3(Style(in_styles.y), -1.0, -1.0);
    else
        out_styles.yzw = vec3(Style(in_styles.y), Style(in_styles.z), Style(in_styles.w));
}
