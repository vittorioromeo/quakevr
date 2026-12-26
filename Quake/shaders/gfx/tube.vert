// The tube (TubeRing, drawTube): six vertices a quad, `Sides` quads round each pair of consecutive rings, read from the
// frame's records (no vertex attributes), lit per vertex.
layout(location = 0) uniform mat4 MVP;
#include "gfx/flatfov.glsl"

layout(location = 5) uniform vec3 Eye;
layout(location = 6) uniform vec3 Albedo;
layout(location = 7) uniform vec3 Key;
layout(location = 8) uniform int Sides;
layout(location = 9) uniform vec3 Rust;
layout(location = 10) uniform int Flat; // faceted: the sides turned half a side, each quad lit by its face's normal
layout(location = 11) uniform float Alpha; // (below 1: blended, drawTube's `alpha`)
layout(location = 12) uniform int Pattern; // (ropes8a, polechainmat) 0 plain/chain, 1 wood, 2 metal pole, 3 braid, 4 hose, 5 chain
struct Ring
{
    vec4 mid;
    vec4 across;
    vec4 along;
    vec4 ambient;
    vec4 lamp;
    vec4 lampDir;
};
layout(std430, binding = 0) readonly buffer Rings
{
    Ring rings[];
};
out vec2 uv;
out vec4 color;
out float soft;
out float viewDepth;
out vec3 worldPos; // (ropes8a) Pattern: the surface point round the axis (x, y) and along it (z), units
// (ropetex) Pattern 3, lit per pixel (braidShade): the ring's light and directions in its own frame (across, other,
// along), constant round it.
out vec4 tubeLit;     // the albedo times the world's light (rgb), the sheen's strength (a)
out vec4 tubeLamp;    // the albedo times the lamps' light (rgb), the tube's radius (a)
out vec4 tubeKey;     // Key (xyz), the ring's length along the tube (w, units)
out vec3 tubeLampDir; // where the lamps' light comes from
out vec3 tubeEye;     // the eye from the ring's middle
out float tubeEnd;    // (ropefray) 0 the rope, +-1 a cut face, 2 a loose fibre (the fragment's cutShade)
out vec2 tubeWear;    // (polechainmat) per-ring rust (x) and grime (y) for chainShade()
// The six corners (two triangles) of a quad: (ring, side) steps.
const ivec2 corners[6] = ivec2[6](ivec2(0, 0), ivec2(1, 0), ivec2(1, 1), ivec2(0, 0), ivec2(1, 1), ivec2(0, 1));
void main()
{
    int quad = gl_VertexID / 6;
    ivec2 c = corners[gl_VertexID % 6];
    Ring g = rings[quad / Sides + c.x];
    float turn = Flat != 0 ? 0.5 : 0.0;
    float th = 6.2831853 * (float(quad % Sides + c.y) + turn) / float(Sides);
    vec3 other = cross(g.along.xyz, g.across.xyz);
    vec3 n = cos(th) * g.across.xyz + sin(th) * other;
    // (ropefray) A cut rope's end: its ring slanted to the cut face (across.w: 1 + 512 x + y, its slope along it per
    // radius by across and other, in 128ths from -2); lampDir.w the ring's kind: 0 the rope, +-(10 + radius) the cut
    // face (a disc to the ring of no radius; facing along +-along), 2 a loose fibre.
    vec2 slope = vec2(0.0);
    if (g.across.w > 0.5)
    {
        float slopeCode = g.across.w - 1.0;
        float sx = floor(slopeCode / 512.0);
        slope = vec2(sx, slopeCode - sx * 512.0) / 128.0 - 2.0;
    }
    float lift = g.mid.w * (slope.x * cos(th) + slope.y * sin(th));
    vec3 pos = g.mid.xyz + n * g.mid.w + g.along.xyz * lift;
    float kind = g.lampDir.w;
    bool cap = abs(kind) > 9.5;
    float radius = cap ? abs(kind) - 10.0 : g.mid.w;
    if (Flat != 0)
    {
        float face = 6.2831853 * float(quad % Sides + 1) / float(Sides); // (its corners at k + 0.5, k + 1.5)
        n = cos(face) * g.across.xyz + sin(face) * other;
    }
    if (cap)
        n = normalize(g.along.xyz - slope.x * g.across.xyz - slope.y * other) * sign(kind);
    vec3 hv = normalize(Key + normalize(Eye - pos));
    vec3 light = g.ambient.rgb * (1.0 + 0.4 * dot(n, Key)) + g.lamp.rgb * (0.2 + 0.8 * max(dot(n, g.lampDir.xyz), 0.0));
    float x = max(dot(n, hv), 0.0);
    x *= x; // to the 16th
    x *= x;
    x *= x;
    x *= x;
    float rust = clamp(g.ambient.w, 0.0, 1.0); // (a chain's links: rusted that much, grimy by lamp.w)
    float sheen = 0.45 * (1.0 - 0.85 * rust) * (1.0 - g.lamp.w) * x * dot(g.ambient.rgb + g.lamp.rgb, vec3(0.3333));
    vec3 albedo = mix(Albedo, Rust, rust) * (1.0 - g.lamp.w);
    if (kind != 0.0)
    {
        // (ropefray) The rope's inner fibres: paler and lighter than its weathered outside (a loose fibre between), dull.
        vec3 fibre = min(Albedo * 1.45 + vec3(0.1, 0.08, 0.05), vec3(1.0));
        albedo = cap ? fibre : mix(Albedo, fibre, 0.55);
        sheen *= 0.3;
    }
    color = vec4(clamp(albedo * light + vec3(sheen), 0.0, 1.0), Alpha);
    uv = vec2(0.0);
    soft = 0.0;
    float t = 6.2831853 * (float(quad % Sides + c.y) + turn) / float(Sides); // (the vertex's own angle, not a flat face's)
    worldPos = vec3(cos(t) * g.mid.w, sin(t) * g.mid.w, dot(pos, g.along.xyz));
    if (cap)
        worldPos.xy = vec2(cos(t), sin(t)) * (g.mid.w / max(radius, 1e-3)); // (across the face, in radii)
    tubeEnd = cap ? sign(kind) : (kind > 1.5 ? 2.0 : 0.0);
    mat3 frame = mat3(g.across.xyz, other, g.along.xyz); // (v * frame: v in the ring's frame)
    bool isChain = Pattern == 5 || (Pattern == 0 && Flat != 0);
    float lightLum = dot(g.ambient.rgb + g.lamp.rgb, vec3(0.3333));
    tubeWear = vec2(rust, clamp(g.lamp.w, 0.0, 1.0));
    tubeLit = vec4(isChain ? g.ambient.rgb : albedo * g.ambient.rgb,
                   isChain ? lightLum : 0.45 * (1.0 - 0.85 * rust) * (1.0 - g.lamp.w) * lightLum);
    tubeLamp = vec4(isChain ? g.lamp.rgb : albedo * g.lamp.rgb, radius);
    tubeKey = vec4(Key * frame, g.along.w + lift);
    tubeLampDir = g.lampDir.xyz * frame;
    tubeEye = (Eye - g.mid.xyz) * frame;
    gl_Position = MVP * vec4(FlatFovDrawn(pos), 1.0);
    viewDepth = gl_Position.w;
}
