#version 460
#extension GL_GOOGLE_include_directive : require
#extension GL_EXT_multiview : require
// Blended draws (smoke). With soft edges they read the depth of what is behind them:
//   (none)      no depth
// VARIANT tile: -DFROM_TILE=1
// VARIANT memory: -DFROM_MEMORY=1

#include "probe_passes_common.glsl"

#if defined(FROM_TILE)
layout(input_attachment_index = 0, set = 1, binding = 0) uniform subpassInput sceneDepth;
#elif defined(FROM_MEMORY)
layout(set = 1, binding = 0) uniform sampler2DArray sceneDepth;
#endif

layout(location = 0) in vec2 uv;
layout(location = 3) flat in vec4 tint;

layout(location = 0) out vec4 colour;

void main()
{
    const vec2 fromMiddle = fract(uv) * 2.0 - 1.0;
    float      alpha      = tint.a * clamp(1.5 - dot(fromMiddle, fromMiddle), 0.0, 1.0);

#if defined(FROM_TILE)
    const float behind = subpassLoad(sceneDepth).r;
#elif defined(FROM_MEMORY)
    const float behind = texelFetch(sceneDepth, ivec3(ivec2(gl_FragCoord.xy), gl_ViewIndex), 0).r;
#endif
#if defined(FROM_TILE) || defined(FROM_MEMORY)
    // (depth is near / distance)
    alpha *= clamp((gl_FragCoord.z - behind) / gl_FragCoord.z * 1.5, 0.0, 1.0);
#endif

    colour = vec4(tint.rgb * 0.8, alpha);
}
