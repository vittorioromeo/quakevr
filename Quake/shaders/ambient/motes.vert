#include "common/framedata.glsl"

layout(location = 1) uniform vec4 Eye;      // xyz, w the clock (s)
layout(location = 2) uniform vec4 Look;     // x half size (units), y brightness, z twinkle, w far
layout(location = 3) uniform vec4 Vol0;     // xyz base, w kind (0 column, 1 cone, 2 ball, 3 the sun volume's lit air)
layout(location = 4) uniform vec4 Vol1;     // xyz axis, w length
layout(location = 5) uniform vec4 Vol2;     // rgb light, w radius
layout(location = 6) uniform vec4 Vol3;     // x seed, y ash share, z ash rise (u/s), w fade
layout(location = 7) uniform vec4 Drift;    // xyz the wind's drift (u/s), w wander (units)
layout(location = 8) uniform vec4 Tiles;    // a moving light's: xyz its first world tile, w motes a tile (0: none)
layout(location = 9) uniform vec4 TileDims; // xyz its tiles each way, w a tile's size (units)
layout(location = 10) uniform vec4 Pixels;  // x a mote's most pixels across, y an ash flake's
layout(location = 11) uniform vec4 SunTexU; // kind 3: world to the sun volume's 0..1, a row each
layout(location = 12) uniform vec4 SunTexV;
layout(location = 13) uniform vec4 SunTexW;
layout(location = 14) uniform vec4 SunLit;  // kind 3: x, y the light (0..1) a mote fades in over
layout(binding = 9) uniform sampler3D SunVolume; // kind 3: the baked sun light (vr_amb_sunvol.cpp)
layout(location = 0) out vec4 vColor;       // premultiplied

uint AmbPcg(uint v)
{
    uint s = v * 747796405u + 2891336453u;
    uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u;
    return (w >> 22u) ^ w;
}

vec4 AmbRand4(uint i)
{
    uint a = AmbPcg(i);
    uint b = AmbPcg(a);
    uint c = AmbPcg(b);
    uint d = AmbPcg(c);
    return vec4(uvec4(a, b, c, d) >> 8u) * (1.0 / 16777216.0);
}

// The volume's light at q (along its axis, across it): 0 outside.
float AmbLight(vec3 q, float L, float R)
{
    float s = q.x / L;
    float across = length(q.yz);
    if (Vol0.w < 0.5)
        return (1.0 - smoothstep(0.55 * R, R, across)) * smoothstep(0.0, 0.1, s) * (1.0 - smoothstep(0.6, 1.0, s));
    if (Vol0.w < 1.5)
    {
        if (s <= 0.0)
            return 0.0;
        float rc = R * s;
        return (1.0 - smoothstep(0.6 * rc, rc, across)) * (1.0 - smoothstep(0.7, 1.0, s)) * 2.0 / (1.0 + 4.0 * s);
    }
    float b = max(1.0 - length(q - vec3(L * 0.5, 0.0, 0.0)) / R, 0.0);
    return b * b;
}

void main()
{
    float L = Vol1.w;
    float R = Vol2.w;
    vec3 ax = Vol1.xyz;
    vec3 side = normalize(cross(ax, abs(ax.z) < 0.9 ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0)));
    vec3 up2 = cross(ax, side);
    float t = Eye.w;
    uint inst = uint(gl_InstanceID);
    uint perTile = uint(Tiles.w);
    ivec3 tile = ivec3(0);
    uint id;
    if (perTile > 0u)
    {
        uint ti = inst / perTile;
        uvec3 dims = uvec3(TileDims.xyz);
        tile = ivec3(Tiles.xyz) + ivec3(uvec3(ti % dims.x, (ti / dims.x) % dims.y, ti / (dims.x * dims.y)));
        id = AmbPcg(uint(tile.x) * 73856093u ^ uint(tile.y) * 19349663u ^ uint(tile.z) * 83492791u) +
             (inst % perTile) * 2654435761u + uint(Vol3.x) * 40503u;
    }
    else
        id = inst * 2654435761u + uint(Vol3.x) * 40503u;
    vec4 r = AmbRand4(id);
    vec4 r2 = AmbRand4(id ^ 0x9e3779b9u);
    bool ash = r2.x < Vol3.y;
    vec3 off = (Drift.xyz * t + vec3(Wind[5].xy, 0.0)) * (ash ? 0.6 : 1.0); // (Wind: what the map's gusts carried it)
    off += Drift.w * vec3(sin(t * 0.31 + r2.y * 6.283), sin(t * 0.27 + r2.z * 6.283), 0.6 * sin(t * 0.23 + r2.w * 6.283));
    if (ash)
        off.z += Vol3.z * t + 2.0 * sin(t * 1.3 + r.w * 6.283);
    vec3 p;
    vec3 q;
    float f = Vol3.w;
    if (perTile > 0u)
    {
        // A moving light's (your torch's beam): its motes stay put in the world and the light sweeps over them. Each
        // world tile has its own, wrapped in it as they drift (faded at its faces, where one wraps).
        float B = TileDims.w;
        vec3 local = mod(r.xyz * B + off, B);
        vec3 e = min(local, B - local);
        f *= smoothstep(0.0, 4.0, min(e.x, min(e.y, e.z)));
        p = vec3(tile) * B + local;
        vec3 d = p - Vol0.xyz;
        q = vec3(dot(d, ax), dot(d, side), dot(d, up2));
    }
    else
    {
        // A still light's: in its own box, wrapped in it.
        q = vec3(r.x * L, (r.y * 2.0 - 1.0) * R, (r.z * 2.0 - 1.0) * R);
        q += vec3(dot(off, ax), dot(off, side), dot(off, up2));
        q.x = mod(q.x, L);
        q.yz = mod(q.yz + R, 2.0 * R) - R;
        p = Vol0.xyz + ax * q.x + side * q.y + up2 * q.z;
    }
    if (Vol0.w > 2.5)
    {
        // The sun volume's lit air (shaftsold): a mote shows as much as the baked light where it is.
        vec3 tc = vec3(dot(SunTexU.xyz, p) + SunTexU.w, dot(SunTexV.xyz, p) + SunTexV.w, dot(SunTexW.xyz, p) + SunTexW.w);
        f *= smoothstep(SunLit.x, SunLit.y, textureLod(SunVolume, tc, 0.0).r);
    }
    else
        f *= AmbLight(q, L, R);
    vec3 toEye = EyePos - p;
    float dist = length(toEye);
    f *= smoothstep(4.0, 12.0, dist) * (1.0 - smoothstep(Look.w * 0.7, Look.w, dist));
    // Quake's particles: a square of whole pixels, as large as the mote seen from here, at most Pixels.
    vec4 c = ViewProj * vec4(p, 1.0);
    vec3 fwd = toEye / max(dist, 0.001);
    vec3 up = normalize(cross(fwd, normalize(cross(abs(fwd.z) > 0.99 ? vec3(1.0, 0.0, 0.0) : vec3(0.0, 0.0, 1.0), fwd))));
    float hs = Look.x * (0.6 + 0.8 * r2.y) * (ash ? 2.0 : 1.0);
    vec4 c1 = ViewProj * vec4(p + up * hs, 1.0);
    float px = 0.0;
    if (c.w > 0.01 && c1.w > 0.01)
        px = 2.0 * length((c1.xy / c1.w - c.xy / c.w) * 0.5 * SceneViewport.zw);
    if (px < 1.0)
    {
        f *= px * px; // (smaller than a pixel: a pixel, dimmer for it)
        px = 1.0;
    }
    px = min(floor(px + 0.5), max(1.0, ash ? Pixels.y : Pixels.x));
    if (f < 0.003 || c.w <= 0.01)
    {
        gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
        vColor = vec4(0.0);
        return;
    }
    float glint = 1.0 - Look.z + Look.z * (0.5 + 0.5 * sin(t * (0.5 + 1.0 * r.w) + r.w * 50.0));
    vec3 lit = Vol2.rgb * Look.y;
    vColor = ash ? vec4(lit * 0.22 + vec3(0.025), 0.6) * f : vec4(lit * (f * glint), 0.0);
    int v = gl_VertexID;
    vec2 k = vec2((v == 1 || v == 2 || v == 4) ? 1.0 : -1.0, (v == 2 || v == 4 || v == 5) ? 1.0 : -1.0);
    gl_Position = c + vec4(k * (px / SceneViewport.zw) * c.w, 0.0, 0.0);
}
