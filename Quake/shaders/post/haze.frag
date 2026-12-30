#include "common/stereo_views.glsl"
#include "post/haze_block.glsl"
QVR_VIEW_IMAGE(QVR_VI_DISTANCES) sampler2DArray Distances; // how far the opaque scene is along the view (half size), with Params.y
layout(location = 0) in vec4 WorldPos;
layout(location = 0) out vec4 Out;

// The air's shimmer at q in the world, about -1 .. 1 on each axis: per axis two sums of sines whose fronts rise
// (15 and 24 units apart), their coordinates warped by slower sines (no lattice to see).
vec3 Shimmer(vec3 q, float t)
{
    vec3 p = q * 0.13;
    p += 1.2 * sin(p.yzx * vec3(0.71, 0.53, 0.67) + vec3(t * 0.9, t * 1.1, t * 0.7));
    vec3 r;
    r.x = sin(dot(p, vec3(0.9, 0.4, 1.7)) - t * 4.3) + 0.6 * sin(dot(p, vec3(-1.6, 1.2, 2.6)) - t * 6.9 + 1.3);
    r.y = sin(dot(p, vec3(-0.5, 1.0, 1.9)) - t * 4.9 + 0.7) + 0.6 * sin(dot(p, vec3(1.8, 1.3, 2.8)) - t * 7.7 + 2.9);
    r.z = sin(dot(p, vec3(0.3, -0.9, 1.5)) - t * 3.7 + 1.9) + 0.6 * sin(dot(p, vec3(-1.3, -1.7, 2.4)) - t * 6.1 + 4.2);
    return r * 0.625;
}

float SceneDistance(vec2 p) // along the view
{
    ivec2 last = min(textureSize(Distances, 0).xy, ivec2((Viewport.xy + Viewport.zw + 1.0) * 0.5)) - 1; // (the scene's part)
    return texelFetch(Distances, ivec3(clamp(ivec2(p * 0.5), ivec2(0), last), QVR_VIEW), 0).r;
}

void main()
{
    vec3 eye = EyePos;
    vec3 ray = WorldPos.xyz - eye;
    float tFrag = length(ray);
    vec3 dir = ray / tFrag;
    float perT = (1.0 / QVR_FRAGCOORD.w) / tFrag; // distance along the view per unit along the ray
    float tScene = Params.y > 0. ? SceneDistance(QVR_FRAGCOORD.xy) / perT : 1e9;
    int mode = int(Params.z + 0.5);
    float t0, t1, amount, qDist;
    vec3 push = vec3(0.0);
    if (mode != 1)
    {
        // The layer over lava, Params.w deep: the ray from where it enters (this face, or the eye in it) until it
        // leaves the layer, meets the scene, or Radii.x; hotter near the lava (the square of the height left).
        float z0 = mode == 2 ? Center.w : WorldPos.w, depth = Params.w;
        float tIn = -1e9, tOut = 1e9;
        if (abs(dir.z) > 1e-5)
        {
            float ta = (z0 - eye.z) / dir.z, tb = (z0 + depth - eye.z) / dir.z;
            tIn = min(ta, tb);
            tOut = max(ta, tb);
        }
        else if (eye.z < z0 || eye.z > z0 + depth)
            discard;
        t0 = max(mode == 2 ? 0.0 : tFrag, tIn);
        t1 = min(min(tOut, tScene), t0 + Radii.x);
        if (t1 <= t0)
            discard;
        float ua = clamp(1.0 - (eye.z + dir.z * t0 - z0) / depth, 0.0, 1.0);
        float ub = clamp(1.0 - (eye.z + dir.z * t1 - z0) / depth, 0.0, 1.0);
        amount = 1.0 - exp(-(t1 - t0) * (ua * ua + ua * ub + ub * ub) / (3.0 * 40.0));
        qDist = mix(t0, t1, 0.4);
    }
    else
    {
        // An ellipsoid round Center, Radii: the ray's chord through it (from the eye if it is in it, to the scene),
        // its density 1 - r^2 in the unit sphere, 1 through the middle; and an explosion's shock ring pushing out.
        vec3 o = (eye - Center.xyz) / Radii.xyz, d = dir / Radii.xyz;
        float dd = dot(d, d), od = dot(o, d);
        float tc = -od / dd;
        float p2 = max(dot(o, o) - od * od / dd, 0.0);
        if (p2 >= 1.0)
            discard;
        float h = sqrt((1.0 - p2) / dd);
        t0 = max(tc - h, 0.0);
        t1 = min(tc + h, tScene);
        if (t1 <= t0)
            discard;
        float l = sqrt(dd), s0 = (t0 - tc) * l, s1 = (t1 - tc) * l;
        amount = ((1.0 - p2) * (s1 - s0) - (s1 * s1 * s1 - s0 * s0 * s0) / 3.0) * 0.75 * Center.w;
        qDist = clamp(tc, t0, t1);
        if (Radii.w >= 0.0)
        {
            float x = (sqrt(p2) - Radii.w) / 0.12;
            push = normalize(eye + dir * qDist - Center.xyz + vec3(1e-4)) * (exp(-x * x) * (1.0 - Radii.w) * 1.5);
        }
    }
    if (amount < 0.003 && dot(push, push) < 1e-6)
        discard;
    // The bend is measured at q at least a unit from the eye: with the eye in the hot air the densest point may be the
    // eye itself (the chord starts there), where the projection divides by zero and the shift ran off to the copy's
    // edge (large flat patches of one colour over the view: standing in a burning corpse's flames).
    qDist = max(qDist, 1.0);
    vec3 q = eye + dir * qDist;

    // The bend: a shift of q in the world (an angle of up to about a degree), projected.
    vec3 w = (Shimmer(q, Time) * amount + push) * (Params.x * 0.012 * qDist);
    vec4 c0 = ViewProj * vec4(q, 1.0), c1 = ViewProj * vec4(q + w, 1.0);
    vec2 shift = (c1.xy / c1.w - c0.xy / c0.w) * 0.5 * Viewport.zw;
    if (Params.y > 0. && SceneDistance(QVR_FRAGCOORD.xy + shift) < t0 * perT)
        shift = vec2(0.0); // not what is in front of the hot air (a hand, a gun): its colours would smear round it
    vec2 p = clamp(QVR_FRAGCOORD.xy - Viewport.xy + shift, CopyRect.xy + 0.5, CopyRect.zw - 0.5);
    Out = vec4(textureLod(Scene, vec3(p / CopySize, QVR_VIEW), 0.0).rgb, 1.0); // (the copy: one level)
}
