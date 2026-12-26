// questcrash: SUNVOL_FETCH (the ES profile's eyes drawn straight into their swapchain: a depth renderbuffer, no scene
// distances) reads the scene's depth where the pixel is, in the tile (GL_ARM_shader_framebuffer_fetch_depth_stencil).
#ifdef SUNVOL_FETCH
#extension GL_ARM_shader_framebuffer_fetch_depth_stencil : require
#endif
#include "common/framedata.glsl"

#ifndef SUNVOL_FETCH
layout(binding = 8) uniform sampler2D Distances; // how far the opaque scene is along the view (half size)
#endif
layout(binding = 9) uniform sampler3D SunVolume; // the baked light (0..1)
layout(location = 1) uniform vec4 Color;  // rgb the light's (strength in it), w far (units)
layout(location = 2) uniform vec4 March;  // x steps, y dither
layout(location = 3) uniform vec4 TexU;   // world to the volume's 0..1: a row each
layout(location = 4) uniform vec4 TexV;
layout(location = 5) uniform vec4 TexW;
layout(location = 6) uniform vec4 Noise;  // x Dust Noise (0..1), y its drift (u/s), z the clock (s)
layout(location = 7) uniform vec4 LitLo;  // xyz the march's box in the volume's 0..1: the lit cells' (questdefaults) or 0..1
layout(location = 8) uniform vec4 LitHi;
layout(location = 0) in vec3 vRay;
layout(location = 0) out vec4 Out;

#include "ambient/noise.glsl"

#ifdef SUNVOL_FETCH
float SunSceneS(vec2 p, vec3 r, float d0) // the opaque scene along r (units of r), from its depth here
{
#if REVERSED_Z
    float z = gl_LastFragDepthARM;
#else
    float z = gl_LastFragDepthARM * 2.0 - 1.0;
#endif
    vec3 zRow = vec3(ViewProj[0][2], ViewProj[1][2], ViewProj[2][2]);
    vec3 wRow = vec3(ViewProj[0][3], ViewProj[1][3], ViewProj[2][3]);
    float zc = dot(zRow, EyePos) + ViewProj[3][2], wc = dot(wRow, EyePos) + ViewProj[3][3];
    float den = z * d0 - dot(zRow, r);
    float s = (zc - z * wc) / den;
    return den != 0.0 && s > 0.0 ? s : 1e9; // (the far plane, the sky: nothing)
}
#else
// half-resolution sun volume support (March.z > 0.5: gl_FragCoord is already in half-res Distances space)
float SunSceneS(vec2 p, vec3 r, float d0) // the opaque scene along r (units of r), from its distances (half size)
{
    ivec2 last = min(textureSize(Distances, 0), ivec2((SceneViewport.xy + SceneViewport.zw + 1.0) * 0.5)) - 1;
    ivec2 tc = March.z > 0.5 ? ivec2(p + SceneViewport.xy * 0.5) : ivec2(p * 0.5);
    return texelFetch(Distances, clamp(tc, ivec2(0), last), 0).r / d0;
}
#endif

#ifdef SUN_DUST_CACHE
layout(binding = 6) uniform sampler3D SunDust;
// the same smoothstep weights, with the eight corner values filtered by the texture unit.
float SunNoise(vec3 p, float invSize)
{
    vec3 f = fract(p);
    vec3 coord = floor(p) + f * f * (3.0 - 2.0 * f) + 0.5;
    return textureLod(SunDust, coord * invSize, 0.0).r;
}

#else
// particlegpu: AmbNoise's value, cheaper. Its 8 corner hashes (AmbHash's, the first line's fract a value an axis,
// shared) kept while a ray's samples stay in one cell: lo the corners at x, hi at x + 1, (y, z) 00, 10, 01, 11 each.
float SunHashRest(vec3 p) // AmbHash after its first line
{
    p += dot(p, p.zyx + 31.32);
    return fract((p.x + p.y) * p.z);
}

float SunNoise(vec3 p, inout vec3 cell, inout vec4 lo, inout vec4 hi)
{
    vec3 i = floor(p);
    if (any(notEqual(i, cell)))
    {
        cell = i;
        vec3 a = fract(i * 0.1031), b = fract((i + 1.0) * 0.1031);
        lo = vec4(SunHashRest(a), SunHashRest(vec3(a.x, b.y, a.z)), SunHashRest(vec3(a.x, a.y, b.z)), SunHashRest(vec3(a.x, b.yz)));
        hi = vec4(SunHashRest(vec3(b.x, a.yz)), SunHashRest(vec3(b.xy, a.z)), SunHashRest(vec3(b.x, a.y, b.z)), SunHashRest(b));
    }
    vec3 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    vec4 m = mix(lo, hi, f.x); // AmbNoise's a, b, c, d
    return mix(mix(m.x, m.y, f.y), mix(m.z, m.w, f.y), f.z);
}

#endif
float SunIgn(vec2 p) // interleaved gradient noise (Jimenez 2014)
{
    return fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715))));
}

void main()
{
    vec3 r = vRay;
    vec3 wRow = vec3(ViewProj[0][3], ViewProj[1][3], ViewProj[2][3]);
    float d0 = dot(wRow, r); // view depth per unit of r
    float len = length(r);
    if (d0 <= 0.0 || len <= 0.0)
        discard;
    float s1 = min(SunSceneS(gl_FragCoord.xy, r, d0), Color.w / len);
    // The volume's box, 0..1 each way (slabs): the ray's span in it, over which March.x samples are spread.
    vec3 t0 = vec3(dot(TexU.xyz, EyePos) + TexU.w, dot(TexV.xyz, EyePos) + TexV.w, dot(TexW.xyz, EyePos) + TexW.w);
    vec3 td = vec3(dot(TexU.xyz, r), dot(TexV.xyz, r), dot(TexW.xyz, r));
    vec3 inv = 1.0 / mix(td, vec3(1e-9), lessThan(abs(td), vec3(1e-9)));
    vec3 a = (vec3(0.0) - t0) * inv, b = (vec3(1.0) - t0) * inv;
    vec3 lo = min(a, b), hi = max(a, b);
    float f0 = max(0.0, max(lo.x, max(lo.y, lo.z)));
    float f1 = min(s1, min(hi.x, min(hi.y, hi.z)));
    // questdefaults: the march only over the lit cells' box (LitLo..LitHi: outside it every sample adds 0) at the
    // same spacing, fewer samples for a shorter span (0..1 there: the whole span, as before).
    a = (LitLo.xyz - t0) * inv;
    b = (LitHi.xyz - t0) * inv;
    lo = min(a, b);
    hi = max(a, b);
    float s0 = max(f0, max(lo.x, max(lo.y, lo.z)));
    s1 = min(f1, min(hi.x, min(hi.y, hi.z)));
    if (s1 <= s0)
        discard;
    int steps = clamp(int(ceil(March.x * (s1 - s0) / max(f1 - f0, 1e-9) - 1e-3)), 1, int(March.x));
    float ds = (s1 - s0) / float(steps);
    float j = SunIgn(gl_FragCoord.xy);
    float fadeFrom = Color.w * 0.75 / len, invFadeSpan = 1.0 / max(Color.w * 0.25 / len, 1e-6);
    float sum = 0.0;
    bool hasNoise = Noise.x > 0.0;
    float noiseBias = 1.0 - 0.8 * Noise.x, noiseScale = 1.45 * Noise.x;
    vec3 q0 = EyePos * (1.0 / 36.0) + vec3(0.3, 0.1, -1.0) * (Noise.z * Noise.y / 36.0);
    vec3 qdir = r * (1.0 / 36.0);
#ifdef SUN_DUST_CACHE
    float invDust = hasNoise ? 1.0 / float(textureSize(SunDust, 0).x) : 0.0;
#else
    vec3 cell1 = vec3(-1e30), cell2 = vec3(-1e30); // (no cell yet)
    vec4 lo1 = vec4(0.0), hi1 = vec4(0.0), lo2 = vec4(0.0), hi2 = vec4(0.0);
#endif
    float s = s0 + j * ds;
    vec3 tpos = t0 + td * s, tstep = td * ds;
    for (int k = 0; k < steps; ++k, s += ds, tpos += tstep)
    {
        float l = textureLod(SunVolume, tpos, 0.0).r * (1.0 - clamp((s - fadeFrom) * invFadeSpan, 0.0, 1.0));
        if (l > 0.002 && hasNoise)
        {
            // Dust drifting through the light: 3D value noise anchored in the world, drifting down and along.
            vec3 q = q0 + qdir * s;
#ifdef SUN_DUST_CACHE
            float n = SunNoise(q, invDust) * 0.65 + SunNoise(q * 2.6 + vec3(17.0), invDust) * 0.35;
#else
            float n = SunNoise(q, cell1, lo1, hi1) * 0.65 + SunNoise(q * 2.6 + vec3(17.0), cell2, lo2, hi2) * 0.35;
#endif
            l *= noiseBias + noiseScale * n;
        }
        sum += l;
    }
    float x = sum * ds * len; // units of full light crossed
    if (x <= 0.0)
        discard;
    vec3 col = vec3(1.0) - exp(-Color.rgb * x);
    col += (SunIgn(gl_FragCoord.xy + vec2(17.0, 5.0)) - 0.5) * (March.y / 255.0);
    Out = vec4(max(col, vec3(0.0)), 0.0); // (added: premultiplied, no alpha)
}
