#version 460
#extension GL_GOOGLE_include_directive : require
#extension GL_EXT_nonuniform_qualifier : require
// The scene's surfaces: a texture times a lightmap, then `work` steps of arithmetic. How the texture is found:
//   (none)      a table of all textures, the place in a push constant
// VARIANT flat: -DFROM_VERTEX=1
// VARIANT nonuniform: -DFROM_VERTEX=1 -DNONUNIFORM=1
// VARIANT buffer: -DFROM_BUFFER=1
// VARIANT first: -DFROM_VERTEX=1 -DBROADCAST=1
// VARIANT loop: -DFROM_VERTEX=1 -DBROADCAST=1 -DLOOP=1
// VARIANT combined: -DFROM_VERTEX=1 -DCOMBINED=1
// VARIANT set: -DOWN_SET=1
// VARIANT array: -DARRAY=1
// What a tiler's early depth rejection may not like:
// VARIANT discard: -DDISCARD=1
// VARIANT depth: -DWRITE_DEPTH=1
// VARIANT depthless: -DWRITE_DEPTH=1 -DONLY_FARTHER=1
// Instead of a picture, the size of the fragment (a density map's or a shading rate's):
// VARIANT size: -DSHOW_SIZE=1
// VARIANT rate: -DSHOW_RATE=1
#ifdef BROADCAST
    #extension GL_KHR_shader_subgroup_ballot : require
#endif
#ifdef SHOW_SIZE
    #extension GL_EXT_fragment_invocation_density : require
#endif
#ifdef SHOW_RATE
    #extension GL_EXT_fragment_shading_rate : require
#endif

#include "probe_passes_common.glsl"

layout(constant_id = 0) const uint work = 16;
layout(constant_id = 1) const uint taps = 1; // textures of the draw's own that are read: 1 to 3

layout(set = 0, binding = 2) uniform sampler2D lightmap;

#if defined(OWN_SET)
layout(set = 1, binding = 0) uniform sampler2D own[3];
#elif defined(ARRAY)
layout(set = 1, binding = 0) uniform sampler2DArray all;
#elif defined(COMBINED)
layout(set = 1, binding = 0) uniform sampler2D table[];
#else
layout(set = 1, binding = 0) uniform sampler   tableSampler;
layout(set = 1, binding = 1) uniform texture2D table[];
#endif

layout(location = 0) in vec2 uv;
layout(location = 1) in vec2 lightUv;
layout(location = 2) in vec3 position;
layout(location = 3) flat in vec4 tint;
layout(location = 4) flat in uint texturePlace;

layout(location = 0) out vec4 colour;

#ifdef WRITE_DEPTH
    // Depth is reversed: less is farther.
    #ifdef ONLY_FARTHER
layout(depth_less) out float gl_FragDepth;
    #else
out float gl_FragDepth;
    #endif
#endif

vec4 material(uint which)
{
#if defined(OWN_SET)
    // (constant places: `which` is one after inlining)
    return which == 0 ? texture(own[0], uv) : which == 1 ? texture(own[1], uv) : texture(own[2], uv);
#elif defined(ARRAY)
    return texture(all, vec3(uv, float(texturePlace + which)));
#elif defined(COMBINED)
    return texture(table[texturePlace + which], uv);
#elif defined(LOOP)
    // (safe whatever a subgroup holds: one turn for each place in it, nearly always one)
    const vec2 across = dFdx(uv);
    const vec2 down   = dFdy(uv);

    for(;;)
    {
        const uint place = subgroupBroadcastFirst(texturePlace);

        if(place == texturePlace)
        {
            return textureGrad(sampler2D(table[place + which], tableSampler), uv, across, down);
        }
    }
#elif defined(BROADCAST)
    // (the same for a whole subgroup, as long as no subgroup has fragments of two draws: nothing promises that)
    return texture(sampler2D(table[subgroupBroadcastFirst(texturePlace) + which], tableSampler), uv);
#elif defined(FROM_BUFFER)
    return texture(sampler2D(table[draws[push.draw].texture + which], tableSampler), uv);
#elif defined(NONUNIFORM)
    return texture(sampler2D(table[nonuniformEXT(texturePlace + which)], tableSampler), uv);
#elif defined(FROM_VERTEX)
    return texture(sampler2D(table[texturePlace + which], tableSampler), uv);
#else
    return texture(sampler2D(table[push.texture + which], tableSampler), uv);
#endif
}

void main()
{
    vec3 surface = material(0).rgb;

    if(taps > 1)
    {
        surface *= 0.5 + 0.5 * material(1).rgb;
    }

    if(taps > 2)
    {
        surface *= 0.5 + 0.5 * material(2).rgb;
    }

    surface *= tint.rgb * texture(lightmap, lightUv).rgb;

#ifdef DISCARD
    // (never true: no texture is that dark. The compiler can't know.)
    if(surface.r < -0.5)
    {
        discard;
    }
#endif

    vec3 value = surface;

    for(uint i = 0; i < work; ++i)
    {
        value = value.yzx * 0.62 + surface * (0.31 * value.x) + 0.07;
    }

    colour = vec4(mix(surface, value, 0.25), tint.a);

#ifdef WRITE_DEPTH
    gl_FragDepth = gl_FragCoord.z;
#endif
#ifdef SHOW_SIZE
    colour = vec4(vec2(1.0) / vec2(gl_FragSizeEXT), colour.b, 1.0);
#endif
#ifdef SHOW_RATE
    const uvec2 log2Size = uvec2((gl_ShadingRateEXT >> 2) & 3, gl_ShadingRateEXT & 3);
    colour               = vec4(vec2(1.0) / vec2(uvec2(1) << log2Size), colour.b, 1.0);
#endif
}
