// the rain (vr/vr_rain.cpp): drawn per eye in the translucent pass, as the dust motes
#include "common/framedata.glsl"

QVR_BLOCK
{
	vec4 Box;    // x half the box's side, y its height, z gone this near the eye, w seed
	vec4 Part;   // each speed's fall: the share of a box since the last whole one (splashes: x)
	vec4 Whole;  // ... and the whole boxes (16 bits)
	vec4 Fall;   // xy units across for each unit down, z a streak's length, w half its width
	vec4 Map;    // xy the rain map's corner, z one over a cell, w units a height step
	vec4 MapDim; // xy its cells, zw the light's points
	vec4 Look;   // x brightness, y the light left in the dark, z opacity, w most pixels across
	vec4 Mode;   // xy the gusts' sway (units), z align intermission streaks, w how plain (1; more seen from under a roof)
	vec4 Tint;   // rgb, w dynamic lights
	vec4 Gust;  // xy a gust's slant: units further across for each unit down (vr_wind.hpp)
	vec4 Dl[18]; // each: xyz radius, rgb, the spot's cone
	QVR_TEX RainLight_;
};
#define RainLight QVR_2D(RainLight_)
QVR_VIEW_IMAGE(QVR_VI_RAIN_MAP) isampler2D RainMap; // (QVR_WET_UNIT)
layout(location = 0) flat out vec4 vColor; // premultiplied
#ifdef RAIN_SPLASH
layout(location = 1) out vec3 vRing;       // xy over a ring's square (-1..1), z its radius (0: a solid streak)
#endif

uint RainPcg(uint v)
{
    uint s = v * 747796405u + 2891336453u;
    uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u;
    return (w >> 22u) ^ w;
}

vec4 RainRand4(uint i)
{
    uint a = RainPcg(i);
    uint b = RainPcg(a);
    uint c = RainPcg(b);
    uint d = RainPcg(c);
    return vec4(uvec4(a, b, c, d) >> 8u) * (1.0 / 16777216.0);
}

// The stretches of rain of map place c: x its top, y its end, z 1 on a liquid; false: none.
bool RainColumn(vec2 c, float z, out vec3 f)
{
    f = vec3(0.0);
    vec2 g = floor((c - Map.xy) * Map.z);
    if (any(lessThan(g, vec2(0.0))) || any(greaterThanEqual(g, MapDim.xy)))
        return false;
    ivec4 q = texelFetch(RainMap, ivec2(g), 0);
    if (q.x == -32768)
        return false;
    bool second = q.z != -32768 && z < float(q.y) * Map.w - 1.0 && z < float(q.z) * Map.w;
    ivec2 s = second ? q.zw : q.xy;
    f = vec3(float(s.x) * Map.w, float(s.y & ~1) * Map.w, float(s.y & 1));
    return true;
}

vec3 RainLitPoint(ivec2 p, int row)
{
    ivec2 n = ivec2(MapDim.zw);
    return texelFetch(RainLight, clamp(p, ivec2(0), n - 1) + ivec2(0, row * n.y), 0).rgb * 2.0;
}

vec3 RainLit(vec3 p, vec2 c, float ground)
{
    vec2 g = (c - Map.xy) * Map.z / MapDim.xy * MapDim.zw - 0.5;
    ivec2 i = ivec2(floor(g));
    vec2 t = g - floor(g);
    float h = clamp((p.z - ground - 24.0) / 136.0, 0.0, 1.0);
    vec3 low = mix(mix(RainLitPoint(i, 0), RainLitPoint(i + ivec2(1, 0), 0), t.x),
                   mix(RainLitPoint(i + ivec2(0, 1), 0), RainLitPoint(i + ivec2(1, 1), 0), t.x), t.y);
    vec3 high = mix(mix(RainLitPoint(i, 1), RainLitPoint(i + ivec2(1, 0), 1), t.x),
                    mix(RainLitPoint(i + ivec2(0, 1), 1), RainLitPoint(i + ivec2(1, 1), 1), t.x), t.y);
    vec3 l = mix(low, high, h);
    int n = int(Tint.w);
    for (int k = 0; k < n; k++)
    {
        vec4 at = Dl[k * 3];
        vec4 cone = Dl[k * 3 + 2];
        vec3 d = p - at.xyz;
        float r = length(d);
        float a = max(1.0 - r / at.w, 0.0);
        if (cone.w != 0.0 || cone.xyz != vec3(0.0))
            a *= 1.0 - smoothstep(0.0, 1.0, cone.w - dot(cone.xyz, d / max(r, 0.001)));
        l += Dl[k * 3 + 1].rgb * (a * at.w * (1.0 / 256.0));
    }
    return l + Flash[0].rgb * 1.2; // (and lightning: it falls from an open sky)
}

void main()
{
    gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
    vColor = vec4(0.0);
#ifdef RAIN_SPLASH
    vRing = vec3(0.0);
#endif
    uint id = uint(QVR_INSTANCE) * 2654435761u + uint(Box.w);
    vec4 r = RainRand4(id);
    float B = 2.0 * Box.x;
    int vert = gl_VertexIndex % 6;
    vec2 k = vec2((vert == 1 || vert == 2 || vert == 4) ? 1.0 : -1.0, (vert == 2 || vert == 4 || vert == 5) ? 1.0 : -1.0);
    vec3 f;
    vec3 low;
    vec3 high;
    vec2 c;
    float fade = 1.0;
    float wide = Fall.w;
    // Keep the drop and splash paths in separate programs. A uniform branch with early
    // returns in both lost one path in the right eye with NVIDIA multiview.
#ifndef RAIN_SPLASH
    {
        // A drop: its fall wrapped in the box's height, each time in another place across.
        int cls = QVR_INSTANCE & 3;
        float z0 = (r.x - Part[cls]) * Box.y;
        float m = floor((EyePos.z - Box.y * 0.4 - z0) / Box.y) + 1.0;
        float z = z0 + m * Box.y;
        uint cyc = uint(int(m) + int(Whole[cls])) & 0xffffu;
        vec4 r2 = RainRand4(id ^ (cyc * 40503u + 77u));
        vec2 xy = r2.xy * B - Fall.xy * z + Mode.xy;
        xy = EyePos.xy + mod(xy - EyePos.xy + Box.x, B) - Box.x;
        c = xy + Fall.xy * z;
        if (!RainColumn(c, z, f))
            return;
        float b = max(z, f.y);
        float t = min(z + Fall.z * (0.75 + 0.5 * r2.z), f.x);
        if (t - b < 0.5)
            return;
        vec2 slant = Fall.xy + Gust.xy;
        low = vec3(xy - slant * (b - z), b);
        high = vec3(xy - slant * (t - z), t);
        if (Gust.xy != vec2(0.0))
        {
            // Slanted otherwise than the map was made: both its ends in the rain, or it would show under a roof's edge.
            vec3 e;
            if (!RainColumn(high.xy + Fall.xy * t, t, e) || t < e.y || !RainColumn(low.xy + Fall.xy * b, b, e) || b < e.y - 1.0)
                return;
        }
        wide *= 0.75 + 0.5 * r.y;
    }
#else
    {
        // A splash: each turn in another place, on whatever the map says the rain ends on there.
        float turn = Part.x + r.w;
        float s = fract(turn);
        uint cyc = uint(int(Whole.x) + int(floor(turn))) & 0xffffu;
        vec4 r2 = RainRand4(id ^ (cyc * 40503u + 77u));
        vec2 ce = EyePos.xy + Fall.xy * EyePos.z;
        c = ce + mod(r2.xy * B - ce + Box.x, B) - Box.x;
        if (!RainColumn(c, EyePos.z, f) || abs(f.y - EyePos.z) > Box.y)
            return;
        vec3 at = vec3(c - Fall.xy * f.y, f.y);
        int speck = gl_VertexIndex / 6;
        if (f.z > 0.5)
        {
            // On a liquid: a ring lying on it, growing, three turns long.
            if (speck > 0)
                return;
            turn = (Whole.x + Part.x) / 3.0 + r.w;
            s = fract(turn);
            r2 = RainRand4(id ^ (uint(int(floor(turn))) * 40503u + 78u));
            c = ce + mod(r2.xy * B - ce + Box.x, B) - Box.x;
            if (!RainColumn(c, EyePos.z, f) || f.z < 0.5 || abs(f.y - EyePos.z) > Box.y)
                return;
            at = vec3(c - Fall.xy * f.y, f.y);
            float R = 9.0 + 5.0 * r2.z;
            float dist = length(EyePos - at);
            fade = smoothstep(0.0, 0.12, s) * (1.0 - s) * (1.0 - smoothstep(Box.x * 0.6, Box.x, dist)) * smoothstep(Box.z, Box.z * 2.0, dist);
            vec3 l = RainLit(at, c, f.y) * Look.x + Look.y;
            float lum = clamp(max(l.r, max(l.g, l.b)), 0.0, 1.0);
            vColor = vec4(l * Tint.rgb * 1.1, 0.4 * lum) * (fade * Look.z);
            vRing = vec3(k, 0.12 + 0.66 * s);
            gl_Position = fade > 0.01 ? ViewProj * vec4(at + vec3(k * R, 1.0), 1.0) : vec4(2.0, 2.0, 2.0, 1.0);
            return;
        }
        vec4 r3 = RainRand4(id ^ (cyc * 40503u + 991u * uint(speck + 1)));
        float a = r3.x * 6.2831853;
        vec3 p = at + vec3(vec2(cos(a), sin(a)) * ((1.5 + 5.0 * r3.y) * s), 0.4 + (4.0 + 8.0 * r3.z) * s * (1.0 - s) * 2.0);
        low = p;
        high = p + vec3(0.0, 0.0, 0.01);
        fade = 1.0 - s * s;
    }
#endif
    float dist = length(EyePos - low);
    fade *= smoothstep(Box.z, Box.z * 2.5, dist) * (1.0 - smoothstep(Box.x * 0.75, Box.x, length(EyePos.xy - low.xy)));
    vec4 p0 = ViewProj * vec4(low, 1.0);
    vec4 p1 = ViewProj * vec4(high, 1.0);
    if (fade < 0.01 || p0.w < 1.0 || p1.w < 1.0)
        return;
    // Whole pixels across, at least one (fainter for what it lacks), at least as long as it is wide.
    vec2 s0 = p0.xy / p0.w * 0.5 * SceneViewport.zw;
    vec2 s1 = p1.xy / p1.w * 0.5 * SceneViewport.zw;
    vec3 side = normalize(cross(EyePos - low, abs(EyePos.z - low.z) > dist * 0.99 ? vec3(1.0, 0.0, 0.0) : vec3(0.0, 0.0, 1.0)));
    vec4 pw = ViewProj * vec4(low + side * wide, 1.0);
    float px = pw.w > 1.0 ? 2.0 * length(pw.xy / pw.w * 0.5 * SceneViewport.zw - s0) : 1.0;
    fade *= clamp(px, 0.3 + 0.1 * (Mode.w - 1.0), 1.0);
    px = clamp(floor(px + 0.5), 1.0, Look.w);
    vec2 along = s1 - s0;
#ifndef RAIN_SPLASH
    // On the steep completion camera, use the fall direction at the centre of the frame.
    // Preserve each streak's midpoint, projected length and depth, including the wind.
    if (Mode.z > 0.5)
    {
        vec2 axis = (p1.xy - p0.xy) * SceneViewport.zw;
        if (dot(axis, axis) > 0.0001)
        {
            vec2 aligned = normalize(axis) * length(along);
            vec2 shift = (aligned - along) / SceneViewport.zw;
            p0.xy -= shift * p0.w;
            p1.xy += shift * p1.w;
            along = aligned;
        }
    }
#endif
    float n = length(along);
    along = n > 0.01 ? along / n : vec2(0.0, 1.0);
    float more = max(px - n, 0.0) * 0.5;
    vec2 off = vec2(-along.y, along.x) * (k.x * px * 0.5) + along * (k.y * more);
    vec4 p = k.y < 0.0 ? p0 : p1;
    vec3 l = (RainLit(low, c, f.y) * Look.x + Look.y) * Mode.w;
    float lum = clamp(max(l.r, max(l.g, l.b)), 0.0, 1.0);
    vColor = vec4(min(l, vec3(1.5)) * Tint.rgb, 0.5 * lum) * (fade * Look.z);
    gl_Position = p + vec4(off / (0.5 * SceneViewport.zw) * p.w, 0.0, 0.0);
}
