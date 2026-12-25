#version 460
#extension GL_GOOGLE_include_directive : require
#extension GL_EXT_multiview : require
#extension GL_EXT_nonuniform_qualifier : require // (the table's open array)
// A fragment shader like the world's on the Quest (the lite form without dynamic lights, from Quake/gl_shaders.h): two
// textures, two lightmap styles, the light's power curve and its knee, the dynamic lights' own lightmap, a walk over
// the decals near by, a permanent decal, fog, tone curve and dither in the scene's shader. Full precision, or
//   medium: colours and light terms at medium precision, as the game declares them with QVR_MP mediump
// VARIANT medium: -DMP=mediump
//   low: everything at medium precision but positions and texture coordinates
// VARIANT low: -DMP=mediump -DMP_ALL=1
//   lights: a loop over dynamic lights too
// VARIANT lights: -DLIGHTS=1
// VARIANT lightsmedium: -DLIGHTS=1 -DMP=mediump
// VARIANT lightslow: -DLIGHTS=1 -DMP=mediump -DMP_ALL=1
#ifndef MP
    #define MP highp
#endif
precision highp int;
#ifdef MP_ALL
precision mediump float;
#else
precision highp float;
#endif

#include "probe_passes_common.glsl"

layout(constant_id = 0) const uint decalCount = 6;
layout(constant_id = 1) const uint lightCount = 4;

layout(set = 0, binding = 2) uniform MP sampler2D lightmap;
layout(set = 0, binding = 3, std430) readonly buffer Things
{
    highp vec4 things[]; // decals: centre and radius, then colour and strength; lights the same, after them
};

layout(set = 1, binding = 0) uniform sampler      tableSampler;
layout(set = 1, binding = 1) uniform MP texture2D table[];

layout(location = 0) in highp vec2 uv;
layout(location = 1) in highp vec2 lightUv;
layout(location = 2) in highp vec3 position;
layout(location = 3) flat in vec4 tint;

layout(location = 0) out MP vec4 colour;

MP vec4 material(uint which)
{
    return texture(sampler2D(table[push.texture + which], tableSampler), uv);
}

void main()
{
    const highp vec3 toEye  = views.eye[gl_ViewIndex].xyz - position;
    highp vec3       facing = normalize(cross(dFdx(position), dFdy(position)));
    facing                  = dot(facing, toEye) < 0.0 ? -facing : facing;

    MP vec4 result     = material(0);
    MP vec3 fullbright = material(1).rgb * 0.05;

    // The decals' walk, and a permanent one.
    MP vec3 marks = vec3(1.0);

    for(uint i = 0; i < decalCount; ++i)
    {
        const highp vec4 place  = things[2 * i];
        const highp vec3 offset = position - place.xyz;
        const float      along  = dot(offset, facing);
        const float      reach  = dot(offset, offset) - along * along;
        const MP vec4    look   = things[2 * i + 1];
        const MP float   strong = look.w * smoothstep(place.w * place.w, 0.0, reach);
        marks *= mix(vec3(1.0), look.rgb, strong);
    }

    const MP vec4 permanent = material(2);
    marks *= mix(vec3(1.0), permanent.rgb, permanent.a * 0.25);
    result.rgb *= marks;
    fullbright *= marks;

    // Light: two styles, the dynamic lights' lightmap, the power curve, the knee.
    const MP vec4 first  = textureLod(lightmap, lightUv, 0.0);
    const MP vec4 second = textureLod(lightmap, vec2(lightUv.x + 0.25, lightUv.y), 0.0);
    MP vec3       light  = tint.x * first.rgb + tint.y * 0.5 * second.rgb;
    light += textureLod(lightmap, lightUv * 0.5, 0.0).rgb * 0.25;

    const MP vec3 curved = max(light, vec3(0.0)) * 2.0 + views.look.y;
    light                = 0.5 * pow(curved, vec3(views.look.x));

    const MP float most = max(light.r, max(light.g, light.b)) * 2.0;
    const MP float knee = views.look.z * (1.0 - views.look.w);

    if(most > knee)
    {
        const MP float room = max(views.look.z - knee, 1e-4);
        light *= (knee + room * (1.0 - exp(-(most - knee) / room))) / most;
    }

#ifdef LIGHTS
    MP vec3 dynamic = vec3(0.0);

    for(uint i = 0; i < lightCount; ++i)
    {
        const highp vec4 place    = things[2 * (decalCount + i)];
        const highp vec3 towards  = place.xyz - position;
        const highp float distance = length(towards);
        const MP vec4    look     = things[2 * (decalCount + i) + 1];
        const MP float   fall     = max(1.0 - distance / place.w, 0.0);
        const MP vec3    direction = towards / distance;
        const MP float   diffuse  = max(dot(facing, direction), 0.0);
        const MP vec3    halfway  = normalize(direction + normalize(toEye));
        dynamic += look.rgb * (fall * fall * (diffuse + 0.3 * pow(max(dot(facing, halfway), 0.0), 16.0)));
    }

    light += dynamic;
#endif

    result.rgb = result.rgb * light * 2.0 + fullbright;

    // Fog, tone curve, dither.
    const highp float distance = length(toEye);
    const MP float    fogged   = exp2(-views.fog.a * views.fog.a * distance * distance);
    result.rgb                 = mix(views.fog.rgb, result.rgb, clamp(fogged, 0.0, 1.0));
    result.rgb = result.rgb * (2.51 * result.rgb + 0.03) / (result.rgb * (2.43 * result.rgb + 0.59) + 0.14);

    const highp float noise = fract(52.9829189 * fract(dot(floor(gl_FragCoord.xy), vec2(0.06711056, 0.00583715))));
    colour                  = vec4(result.rgb + (noise - 0.5) / 255.0, 1.0);
}
