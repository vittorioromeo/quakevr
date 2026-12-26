#version 460
// VARIANT leaves: -DLEAVES -DCUT
// VARIANT leaves_medium: -DLEAVES -DCUT -DMEDIUM
// VARIANT leaves_sample: -DLEAVES -DCUT -DBY_SAMPLE
// VARIANT leaves_id: -DLEAVES -DCUT -DBY_ID
// VARIANT covered: -DLEAVES
// VARIANT solid: -DLEAVES -DSOLID
// VARIANT each: -DEACH
// VARIANT uber: -DUBER
// VARIANT images1: -DIMAGES -DCOUNT=1
// VARIANT images3: -DIMAGES -DCOUNT=3
// VARIANT images8: -DIMAGES -DCOUNT=8
// VARIANT buffers3: -DBLOCKS=buffer -DCOUNT=3
// VARIANT buffers8: -DBLOCKS=buffer -DCOUNT=8
// VARIANT uniforms3: -DBLOCKS=uniform -DCOUNT=3
// VARIANT uber_medium: -DUBER -DMEDIUM
// VARIANT uber_apart: -DUBER -DAPART
// VARIANT uber_apart_medium: -DUBER -DAPART -DMEDIUM

#ifdef MEDIUM
precision mediump float;
#endif

#ifdef BY_SAMPLE
layout(location = 0) sample in highp vec2 uv;
#else
layout(location = 0) in highp vec2 uv;
#endif
layout(location = 1) in vec3 colour;
layout(location = 0) out vec4 result;

layout(push_constant) uniform Push
{
    uvec4 pick;
    highp vec4 place;
} push;

#if defined(LEAVES)

layout(set = 0, binding = 0) uniform sampler2D leaves;

void main()
{
    vec4 texel = texture(leaves, uv);
#ifdef BY_ID
    texel.rgb += 0.0001 * float(gl_SampleID);
#endif
#ifdef CUT
    if (texel.a < 0.5)
    {
        discard;
    }
    // (With linear filtering the colours between two texels stay between them.)
#endif
#ifdef SOLID
    texel.a = 1.0;
#endif
    result = vec4(texel.rgb * colour, texel.a);
}

#elif defined(EACH)

void main()
{
    result = vec4(vec3(0.2 + 0.1 * float(gl_SampleID)), 1.0);
}

#elif defined(UBER)

layout(constant_id = 0) const uint fixedSwitches = 0;
layout(constant_id = 1) const uint constantSwitches = 0;

#ifdef APART
layout(set = 0, binding = 0) uniform texture2D t0;
layout(set = 0, binding = 1) uniform texture2D t1;
layout(set = 0, binding = 2) uniform texture2D t2;
layout(set = 0, binding = 3) uniform texture2D t3;
layout(set = 0, binding = 4) uniform texture2D t4;
layout(set = 0, binding = 5) uniform texture2D t5;
layout(set = 0, binding = 6) uniform texture2D t6;
layout(set = 0, binding = 7) uniform texture2D t7;
layout(set = 0, binding = 8) uniform sampler   s;
#define TAKE(k, at) texture(sampler2D(t##k, s), at)
#else
layout(set = 0, binding = 0) uniform sampler2D t0;
layout(set = 0, binding = 1) uniform sampler2D t1;
layout(set = 0, binding = 2) uniform sampler2D t2;
layout(set = 0, binding = 3) uniform sampler2D t3;
layout(set = 0, binding = 4) uniform sampler2D t4;
layout(set = 0, binding = 5) uniform sampler2D t5;
layout(set = 0, binding = 6) uniform sampler2D t6;
layout(set = 0, binding = 7) uniform sampler2D t7;
#define TAKE(k, at) texture(t##k, at)
#endif

vec4 pickOne(uint which, highp vec2 at)
{
    if (which == 0u)
    {
        return TAKE(0, at);
    }
    else if (which == 1u)
    {
        return TAKE(1, at);
    }
    else if (which == 2u)
    {
        return TAKE(2, at);
    }
    else if (which == 3u)
    {
        return TAKE(3, at);
    }
    else if (which == 4u)
    {
        return TAKE(4, at);
    }
    else if (which == 5u)
    {
        return TAKE(5, at);
    }
    else if (which == 6u)
    {
        return TAKE(6, at);
    }

    return TAKE(7, at);
}

// Lights as a large shader has them: arithmetic that the compiler can't throw away, and that comes to 0.
vec3 lights(vec3 normal, highp vec2 at, uint kind)
{
    vec3 sum = vec3(0.0);

    for (uint i = 0u; i < 4u; ++i)
    {
        vec3  to    = vec3(at * 0.1 - float(i), 1.0 + float(kind));
        float far   = max(dot(to, to), 0.01);
        float angle = max(dot(normal, to * inversesqrt(far)), 0.0);
        vec3  middle = normalize(to + vec3(0.0, 0.0, 1.0));
        float shine = pow(max(dot(normal, middle), 0.001), 8.0 + float(kind));
        sum += vec3(angle / far, shine, angle * shine);
    }

    return sum;
}

void main()
{
    uint switches = fixedSwitches != 0u ? constantSwitches : push.pick.z;
    vec4 albedo   = pickOne(push.pick.x, uv);
    vec4 second   = pickOne(push.pick.y, uv * 0.5);
    vec3 normal   = vec3(0.0, 0.0, 1.0);
    vec3 extra    = vec3(0.0);

    if ((switches & 0x001u) != 0u)
    {
        normal = normalize(TAKE(7, uv).xyz * 2.0 - 0.9);
    }
    if ((switches & 0x002u) != 0u)
    {
        extra += TAKE(6, uv * 1.5).rgb;
    }
    if ((switches & 0x004u) != 0u)
    {
        extra += lights(normal, uv, 1u);
    }
    if ((switches & 0x008u) != 0u)
    {
        extra += lights(normal, uv * 2.0, 2u) * TAKE(5, uv).r;
    }
    if ((switches & 0x010u) != 0u)
    {
        extra += TAKE(4, normal.xy).rgb * TAKE(3, uv.yx).g;
    }
    if ((switches & 0x020u) != 0u)
    {
        for (uint i = 0u; i < 6u; ++i)
        {
            extra += TAKE(2, uv + float(i) * 0.03).rgb;
        }
    }
    if ((switches & 0x040u) != 0u)
    {
        extra += lights(normal.zyx, uv, 3u);
    }
    if ((switches & 0x080u) != 0u)
    {
        extra += vec3(sin(uv.x * 9.0), cos(uv.y * 7.0), 1.0) + 2.0;
    }
    if ((switches & 0x100u) != 0u)
    {
        extra += TAKE(1, uv * 0.25).rgb * lights(normal, uv, 4u);
    }
    if ((switches & 0x200u) != 0u)
    {
        extra += TAKE(0, uv * 0.75).rgb * lights(normal, uv, 5u);
    }
    if ((switches & 0x400u) != 0u)
    {
        extra += lights(normal.xzy, uv.yx, 6u) * 0.3;
    }
    if ((switches & 0x800u) != 0u)
    {
        extra += vec3(pow(abs(uv.x), 1.3), exp(-uv.y), 0.2);
    }

    // `extra` is positive and small against 1e6: what is left of it is nothing in 8 bits, and the compiler can't know it.
    float left = clamp((extra.x + extra.y + extra.z) * push.place.w, 0.0, 1.0);
    result     = vec4(albedo.r * colour.x, second.g * colour.y, left, 1.0);
}

#elif defined(IMAGES)

layout(set = 0, binding = 0) uniform sampler2D i0;
#if COUNT > 1
layout(set = 0, binding = 1) uniform sampler2D i1;
layout(set = 0, binding = 2) uniform sampler2D i2;
#endif
#if COUNT > 3
layout(set = 0, binding = 3) uniform sampler2D i3;
layout(set = 0, binding = 4) uniform sampler2D i4;
layout(set = 0, binding = 5) uniform sampler2D i5;
layout(set = 0, binding = 6) uniform sampler2D i6;
layout(set = 0, binding = 7) uniform sampler2D i7;
#endif

void main()
{
    vec4 sum = texture(i0, uv);
#if COUNT > 1
    sum += texture(i1, uv) + texture(i2, uv);
#endif
#if COUNT > 3
    sum += texture(i3, uv) + texture(i4, uv) + texture(i5, uv) + texture(i6, uv) + texture(i7, uv);
#endif
    result = sum * 0.1;
}

#elif defined(BLOCKS)

layout(set = 0, binding = 0) BLOCKS B0 { vec4 v; } b0;
layout(set = 0, binding = 1) BLOCKS B1 { vec4 v; } b1;
layout(set = 0, binding = 2) BLOCKS B2 { vec4 v; } b2;
#if COUNT > 3
layout(set = 0, binding = 3) BLOCKS B3 { vec4 v; } b3;
layout(set = 0, binding = 4) BLOCKS B4 { vec4 v; } b4;
layout(set = 0, binding = 5) BLOCKS B5 { vec4 v; } b5;
layout(set = 0, binding = 6) BLOCKS B6 { vec4 v; } b6;
layout(set = 0, binding = 7) BLOCKS B7 { vec4 v; } b7;
#endif

void main()
{
    result = (b0.v + b1.v + b2.v) * 0.1;
#if COUNT > 3
    result += (b3.v + b4.v + b5.v + b6.v + b7.v) * 0.1;
#endif
}

#else

void main()
{
    result = colour.xyzz;
}

#endif
