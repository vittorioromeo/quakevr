#version 460
#extension GL_GOOGLE_include_directive : require
#extension GL_EXT_multiview : require
// The finishing pass over a drawn scene: tone curve, vignette, dither. It reads the pixel under it
//   (none)      in the tile, as an input attachment
// VARIANT memory: -DFROM_MEMORY=1
// and with it the pixel's depth, for a fog:
// VARIANT depth: -DWITH_DEPTH=1
// VARIANT memorydepth: -DFROM_MEMORY=1 -DWITH_DEPTH=1
// Or it only copies a subsampled image (a density map's) into a plain one, a layer in push.view:
// VARIANT unpack: -DUNPACK=1

#include "probe_passes_common.glsl"

#if defined(UNPACK) || defined(FROM_MEMORY)
layout(set = 1, binding = 0) uniform sampler2DArray scene;
layout(set = 1, binding = 1) uniform sampler2DArray sceneDepth;
#else
layout(input_attachment_index = 0, set = 1, binding = 0) uniform subpassInput scene;
    #ifdef WITH_DEPTH
layout(input_attachment_index = 1, set = 1, binding = 1) uniform subpassInput sceneDepth;
    #endif
#endif

layout(location = 0) out vec4 colour;

void main()
{
#ifdef UNPACK
    const vec2 size = vec2(textureSize(scene, 0).xy);
    colour          = textureLod(scene, vec3(gl_FragCoord.xy / size, float(push.view)), 0.0);
#else
    #ifdef FROM_MEMORY
    const ivec3 place = ivec3(ivec2(gl_FragCoord.xy), gl_ViewIndex);
    vec3        value = texelFetch(scene, place, 0).rgb;
    #else
    vec3 value = subpassLoad(scene).rgb;
    #endif

    #ifdef WITH_DEPTH
        #ifdef FROM_MEMORY
    const float depth = texelFetch(sceneDepth, place, 0).r;
        #else
    const float depth = subpassLoad(sceneDepth).r;
        #endif
    value = mix(views.fog.rgb, value, clamp(depth * 40.0, 0.0, 1.0));
    #endif

    value = value * (2.51 * value + 0.03) / (value * (2.43 * value + 0.59) + 0.14);

    const float dither = fract(52.9829189 * fract(dot(floor(gl_FragCoord.xy), vec2(0.06711056, 0.00583715))));
    colour             = vec4(value + (dither - 0.5) / 255.0, 1.0);
#endif
}
