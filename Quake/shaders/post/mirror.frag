layout(binding = 0) uniform sampler2D Scene;
layout(binding = 1) uniform sampler2D Bloom;
layout(binding = 3) uniform sampler3D GradeLUT;
layout(location = 1) uniform vec4 Dest;   // the window's rectangle: x0, y0, 1 / width, 1 / height
layout(location = 2) uniform float BloomStrength;
layout(location = 3) uniform vec4 Tone;   // as the post-process's (vr_tonemap.hpp: tonemap::bind)
layout(location = 4) uniform vec4 Params; // x: 0 nearest (an eye as it is), 1 Catmull-Rom, 2 bilinear
layout(location = 5) uniform vec4 WaterParams; // the post-process's: time, wobble, blur (both 0: not under water)
layout(location = 6) uniform vec4 WaterProj;   // ndc x = x + y * left / forward, ndc y = z + w * up / forward
layout(location = 7) uniform vec3 WaterFwd;    // the scene's view axes in the world
layout(location = 8) uniform vec3 WaterLeft;
layout(location = 9) uniform vec3 WaterUp;
layout(location = 10) uniform vec3 Map0;  // Map's columns: the window (-1..1, 1) to the scene's uv (homogeneous)
layout(location = 11) uniform vec3 Map1;
layout(location = 12) uniform vec3 Map2;
layout(location = 13) uniform vec4 SlowLook; // bullet time: strength, desaturation, vignette, unused
layout(location = 14) uniform vec3 SlowTint;
layout(location = 15) uniform vec2 SceneSize; // the scene's drawn part's size (its texture can be larger: dynamic resolution's ceiling)
layout(location = 16) uniform vec4 SceneMap;  // QvrViewUV's map of it: uv over the drawn part to the texture's
layout(location = 17) uniform vec4 BloomMap;  // ... of the glow
layout(location = 0) out vec4 Out;
#include "common/tone.glsl"
#include "common/view_uv.glsl"

vec3 SceneTap(vec2 uv) { return texture(Scene, QvrViewUV(uv, SceneMap)).rgb; } // (uv over the drawn part)

// Catmull-Rom in nine bilinear reads (the middle two texels of each axis in one).
vec3 CatmullRom(vec2 uv)
{
    vec2 size = SceneSize;
    vec2 p = uv * size;
    vec2 t1 = floor(p - 0.5) + 0.5;
    vec2 f = p - t1;
    vec2 w0 = f * (-0.5 + f * (1.0 - 0.5 * f));
    vec2 w1 = 1.0 + f * f * (-2.5 + 1.5 * f);
    vec2 w2 = f * (0.5 + f * (2.0 - 1.5 * f));
    vec2 w3 = f * f * (-0.5 + 0.5 * f);
    vec2 w12 = w1 + w2;
    vec2 t0 = (t1 - 1.0) / size;
    vec2 t3 = (t1 + 2.0) / size;
    vec2 t12 = (t1 + w2 / w12) / size;
    vec3 c = (SceneTap(vec2(t0.x, t0.y)) * w0.x + SceneTap(vec2(t12.x, t0.y)) * w12.x +
              SceneTap(vec2(t3.x, t0.y)) * w3.x) * w0.y +
             (SceneTap(vec2(t0.x, t12.y)) * w0.x + SceneTap(vec2(t12.x, t12.y)) * w12.x +
              SceneTap(vec2(t3.x, t12.y)) * w3.x) * w12.y +
             (SceneTap(vec2(t0.x, t3.y)) * w0.x + SceneTap(vec2(t12.x, t3.y)) * w12.x +
              SceneTap(vec2(t3.x, t3.y)) * w3.x) * w3.y;
    return max(c, vec3(0.0));
}

void main()
{
    vec2 ndc = (gl_FragCoord.xy - Dest.xy) * Dest.zw * 2.0 - 1.0;
    vec3 h = mat3(Map0, Map1, Map2) * vec3(ndc, 1.0);
    vec2 uv = h.xy / h.z;
    vec3 c;
    if(Params.x == 0.0)
    {
        c = SceneTap(uv);
    }
    else if(h.z <= 0.0 || any(lessThan(uv, vec2(0.0))) || any(greaterThan(uv, vec2(1.0))))
    {
        c = vec3(0.0);
    }
    else if(WaterParams.y + WaterParams.z > 0.0)
    {
        // Under water: the post-process's wobble of the direction looked in, in the world, and its blur.
        vec2 size = SceneSize;
        vec2 sndc = uv * 2.0 - 1.0;
        vec3 dir = normalize(WaterFwd + WaterLeft * ((sndc.x - WaterProj.x) / WaterProj.y) +
                             WaterUp * ((sndc.y - WaterProj.z) / WaterProj.w));
        float t = WaterParams.x;
        vec2 w = vec2(sin(dot(dir, vec3(6.1, 2.3, 4.7)) + t * 1.1) + 0.5 * sin(dot(dir, vec3(-3.7, 8.3, 2.9)) - t * 1.6),
                      sin(dot(dir, vec3(2.9, -5.9, 6.3)) + t * 0.9) + 0.5 * sin(dot(dir, vec3(7.7, 1.9, -4.9)) + t * 1.4));
        vec2 aspect = vec2(size.y / size.x, 1.0);
        uv = clamp(uv + w * (WaterParams.y * aspect), vec2(0.0), vec2(1.0));
        vec2 b = max(WaterParams.z, 0.5 / size.y) * aspect;
        c = (SceneTap(uv + b) + SceneTap(uv - b) + SceneTap(uv + vec2(b.x, -b.y)) + SceneTap(uv + vec2(-b.x, b.y))) * 0.25;
    }
    else if(Params.x == 1.0)
    {
        c = CatmullRom(uv);
    }
    else
    {
        c = SceneTap(uv);
    }
    if(BloomStrength > 0.0) // by one bilinear tap, the smoothing done at the quarter (vr_bloom.cpp)
    {
        c += texture(Bloom, QvrViewUV(uv, BloomMap)).rgb * BloomStrength;
    }
    if(Tone.x > 0.0)
        c = QvrTonemap(c * Tone.x, Tone.yz);
    if(SlowLook.x > 0.0)
    {
        // The headset's look (vr_glsl.h), centred on this camera's rectangle, regardless of its resolution or FOV.
        float luma = dot(c, vec3(0.299, 0.587, 0.114));
        c = mix(c, vec3(luma), SlowLook.x * SlowLook.y);
        c *= mix(vec3(1.0), SlowTint, SlowLook.x);
        c *= 1.0 - SlowLook.x * SlowLook.z * smoothstep(0.35, 1.7, dot(ndc, ndc));
    }
    if(Tone.w > 0.0)
        c = QvrGrade(GradeLUT, c, Tone.w);
    Out = vec4(c, 1.0);
}
