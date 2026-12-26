#version 460
// VARIANT leaves: -DLEAVES
// VARIANT full: -DFULL
// VARIANT uber: -DUBER
// VARIANT uber_views: -DUBER -DVIEWS
#ifdef VIEWS
#extension GL_EXT_multiview : require
#endif

layout(push_constant) uniform Push
{
    uvec4 pick;
    vec4  place;
} push;

layout(location = 0) out vec2 uv;
layout(location = 1) out vec3 colour;

const vec2 corners[6] = vec2[](vec2(0, 0), vec2(1, 0), vec2(1, 1), vec2(0, 0), vec2(1, 1), vec2(0, 1));

uint noise(uint seed)
{
    seed = (seed ^ 61u) ^ (seed >> 16);
    seed *= 9u;
    seed ^= seed >> 4;
    seed *= 0x27d4eb2du;
    return seed ^ (seed >> 15);
}

float random(uint seed)
{
    return float(noise(seed) & 0xFFFFu) / 65535.0;
}

void main()
{
    colour = vec3(1.0);

#if defined(LEAVES)
    // Quads of 8 to 60 pixels, turned and tilted, all over the picture and each other.
    uint  me     = push.pick.x * 1000u + uint(gl_InstanceIndex);
    vec2  corner = corners[gl_VertexIndex] - 0.5;
    float angle  = random(me * 5u) * 6.2831853;
    float size   = mix(0.016, 0.12, random(me * 5u + 1u));
    vec2  middle = vec2(random(me * 5u + 2u), random(me * 5u + 3u)) * 2.0 - 1.0;
    vec2  turned = mat2(cos(angle), sin(angle), -sin(angle), cos(angle)) * corner * size;
    uv           = corners[gl_VertexIndex] * 1.7;
    gl_Position  = vec4(middle + turned, clamp(random(me * 5u + 4u) * 0.8 + 0.1 + corner.x * 0.05, 0.0, 1.0), 1.0);
    // (seen at a slant: w is not the same at the corners)
    gl_Position *= 1.0 + 0.5 * corner.y;
#elif defined(FULL)
    uv          = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);
    gl_Position = vec4(uv * 2.0 - 1.0, 0.5, 1.0);
#elif defined(UBER)
    uv          = corners[gl_VertexIndex] * 3.0;
    gl_Position = vec4(push.place.xy + corners[gl_VertexIndex] * push.place.z, 0.5, 1.0);
#ifdef VIEWS
    colour      = vec3(1.0 + 0.0 * float(gl_ViewIndex));
#endif
#else
    uv          = vec2(0.0);
    gl_Position = vec4(0.0);
#endif
}
