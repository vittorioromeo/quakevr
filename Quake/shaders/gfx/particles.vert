// The particles' quads (ParticleInstance, drawParticles): six vertices each, read from the frame's records (no vertex
// attributes), the same arithmetic as the CPU's quads were made with (vr_particles.cpp, before round 21).
#include "gfx/shade_block.glsl"
#include "gfx/flatfov.glsl"

#if PARTICLE_WASTE
layout(location = 5) flat out int wasteSlot;
#endif
// ParticleCells is the shared header of this upload, followed by 64-byte ParticleInstance records.
struct ParticleCell
{
    vec4 uv;
    vec3 fade; // radius multiplier, minimum, maximum
    uint kind;
};
struct Particle
{
    vec4 orgHalf;   // org, half size
    vec4 color;     // premultiplied
    vec4 velStreak; // velocity, streak seconds
    vec2 cs;
    uint flags;     // cell in bits 0..3, horizontal in bit 4
    float pad;      // flicker or skip retro
};
QVR_BUFFER(0) readonly buffer Particles
{
    ParticleCell cells[16];
    float fadeScale;
    uint trimMask;
    uint puffMask;
    float fixedPull;
    Particle particles[];
};
layout(location = 0) out vec2 uv;
layout(location = 1) out vec4 color;
layout(location = 2) out float soft;
layout(location = 3) out float viewDepth;
layout(location = 4) out vec3 worldPos;
#if PARTICLE_RETRO_GRID
layout(location = 8) flat out vec3 particleGridScale;
#endif
#if PARTICLE_PLAIN
layout(location = 6) flat out float particlePlain; // 1: its texture read smoothly, never through retro textures (the shore's spray)
layout(location = 7) flat out vec2 particleCell;   // its cell's size in the atlas (UVs): MinBlocks' blocks across it at least
#endif
// The six corners (two triangles): down left, up left, up right, down left, up right, down right.
const vec2 signs[6] = vec2[6](vec2(-1.0, -1.0), vec2(1.0, -1.0), vec2(1.0, 1.0), vec2(-1.0, -1.0), vec2(1.0, 1.0), vec2(-1.0, 1.0));
void main()
{
    // In reverse order (drawReverseOrder): the last first, the vertices' order the reverse of the records'.
    int index = gl_VertexIndex / 6;
    if(Reverse > 0)
        index = Reverse - 1 - index;
    Particle p = particles[index];
    uint slot = p.flags & 15u;
    ParticleCell cell = cells[slot];
#if PARTICLE_PLAIN
    particlePlain = p.pad;
    particleCell = abs(cell.uv.zw - cell.uv.xy);
#endif
    int corner = gl_VertexIndex % 6;
    vec3 org = p.orgHalf.xyz;
    float h = p.orgHalf.w;
    float c = p.cs.x, s = p.cs.y;
    bool horizontal = (p.flags & 16u) != 0u;
    vec3 pr = horizontal ? vec3(1.0, 0.0, 0.0) : Right;
    vec3 pu = horizontal ? vec3(0.0, 1.0, 0.0) : Up;
    vec3 r = (pr * c + pu * s) * h;
    vec3 u = (pu * c - pr * s) * h;
    float streak = p.velStreak.w;
    if(streak > 0.0 && any(notEqual(org, Eye)))
    {
        vec3 vel = p.velStreak.xyz;
        vec3 ray = normalize(org - Eye);
        vec3 across = vel - ray * dot(vel, ray);
        float speed = length(across);
        if(speed > 1.0)
        {
            vec3 along = across / speed;
            r = cross(along, ray) * h;
            u = along * (h + min(streak * speed, 8.0));
        }
    }
    vec3 o = org;
    float fade = clamp(h * cell.fade.x, cell.fade.y, cell.fade.z) * fadeScale;
    float pull = (puffMask & (1u << slot)) != 0u ? min(min(fade, h), 12.0) : fixedPull;
    if(Pull != 0 && pull > 0.0)
    {
        vec3 forward = cross(Up, Right);
        float w = dot(org - Eye, forward);
        if(w > 0.0)
        {
            float k = max(w - pull, min(w, 8.0)) / w;
            o = Eye + (org - Eye) * k;
            r *= k;
            u *= k;
        }
    }
    // Faded out near the eye (premultiplied: all four), none at all nearer than NearFade.y.
    vec4 tint = p.color;
    float eyeDistance = distance(org, Eye);
    bool gone = eyeDistance < NearFade.y;
    if(!gone && eyeDistance < NearFade.x)
    {
        float f = clamp((eyeDistance - NearFade.y) / max(NearFade.x - NearFade.y, 1e-3), 0.0, 1.0);
        tint *= f * f * (3.0 - 2.0 * f);
    }
    // Flickering and twinkling (embers): three waves at 1, 2.75 and 4.25 times the clock, each at its own phase from the
    // particle's; n round 0.5, squared and scaled to a mean of 1 (dips and brief bright pops), by its depth.
    if(p.pad < 0.0 && Flicker.y > 0.0)
    {
        float v = -p.pad;
        float depth = min(floor(v) * (1.0 / 255.0) * Flicker.y, 1.0);
        float ph = fract(v) * 64.0;
        float t = Flicker.x * 6.2831853;
        float n = 0.5 + 0.2 * sin(t + ph) + 0.17 * sin(2.75 * t + 1.7 * ph) + 0.13 * sin(4.25 * t + 2.9 * ph);
        tint *= mix(1.0, 3.4 * n * n, depth);
    }
    // No larger than NearFade.z of the view's height across (its half: half of that), about its centre.
    vec4 centre = MVP * vec4(o, 1.0);
    float halfPixels = max(length(r), length(u)) * PixelScale; // at distance 1
    if(NearFade.z > 0.0 && centre.w > 0.0 && halfPixels > NearFade.z * 0.5 * ViewSize.y * centre.w)
    {
        float k = NearFade.z * 0.5 * ViewSize.y * centre.w / halfPixels;
        r *= k;
        u *= k;
    }
#if PARTICLE_WASTE
    {
        float across = PixelScale / max(centre.w, 1e-4);
        bool big = centre.w > 0.0 && 4.0 * length(r) * length(u) * across * across >= WasteBig * ViewSize.x * ViewSize.y;
        wasteSlot = clamp(int(cell.kind), 0, 31) * 2 + (big ? 1 : 0);
    }
#endif
    if(gone)
    {
        gl_Position = vec4(2.0, 2.0, 2.0, 1.0); // nothing: its six corners at one point, outside the view
        uv = vec2(0.0);
        color = vec4(0.0);
        soft = 0.0;
        worldPos = o;
        viewDepth = 0.0;
        return;
    }
    if(Pass != 0)
    {
        // Large or small by its size in the scene's pixels (the same in both passes: each drawn in one).
        vec4 mid = centre;
        bool large = mid.w > 0.0 && max(length(r), length(u)) * PixelScale >= LargePixels * mid.w;
        if(large != (Pass == 2))
        {
            gl_Position = vec4(2.0, 2.0, 2.0, 1.0); // nothing: its six corners at one point, outside the view
            uv = vec2(0.0);
            color = vec4(0.0);
            soft = 0.0;
            worldPos = o;
            viewDepth = 0.0;
            return;
        }
    }
#if PARTICLE_RETRO_GRID
    // UV.x follows u, UV.y follows r. Use the dual basis rather than assuming perpendicular
    // axes: this also handles stretched streaks and any non-orthogonal camera basis.
    float area = length(cross(u, r));
    vec2 density = abs(cell.uv.zw - cell.uv.xy) * vec2(length(r), length(u)) /
        max(2.0 * area, 1e-20) * vec2(textureSize(Tex, 0));
    density = max(density, vec2(1e-4));
    vec2 octave = log2(density) * 8.0 + 0.5;
    bool boundary = any(lessThan(min(fract(octave), 1.0 - fract(octave)), vec2(0.005)));
    particleGridScale = vec3(1.0 / exp2(floor(octave) * 0.125), boundary || area < 1e-12 ? 1.0 : 0.0);
#endif
    vec2 sg = signs[corner];
    vec2 sampleUV = vec2(sg.x > 0.0 ? cell.uv.z : cell.uv.x, sg.y > 0.0 ? cell.uv.w : cell.uv.y);
#if PARTICLE_TRIM
    if(Trim.x > 0.0 && (trimMask & (1u << slot)) != 0u)
    {
        vec4 support = Support[slot];
        vec4 mid = MVP * vec4(o, 1.0);
        vec4 a = MVP * vec4(u, 0.0), b = MVP * vec4(r, 0.0);
        float variation = abs(a.w) + abs(b.w);
        // Nearly parallel to the image plane; tilted/near-clipped geometry keeps its full quad.
        if(mid.w > 0.0 && variation < mid.w * 0.001 && mid.z - abs(a.z) - abs(b.z) > 0.0)
        {
            vec2 ax = (a.xy * mid.w - mid.xy * a.w) / (mid.w * mid.w) * TrimView.xy * 0.5;
            vec2 bx = (b.xy * mid.w - mid.xy * b.w) / (mid.w * mid.w) * TrimView.xy * 0.5;
            float det = ax.x * bx.y - ax.y * bx.x;
            vec2 range = (cell.uv.zw - cell.uv.xy) * TrimView.zw * 0.5;
            vec2 dx = abs(vec2(bx.y, ax.y) * range / det);
            vec2 dy = abs(vec2(bx.x, ax.x) * range / det);
            // Upper bound for both texture derivatives, with a margin for perspective,
            // helper pixels and anisotropic sampling. Level 0..2 are power-of-two
            // reductions of this atlas; coarser footprints keep the original quad.
            float footprint = length(dx + dy) * 1.1;
            float level = ceil(log2(max(footprint, 1.0)));
            if(abs(det) > 1e-8 && level <= 2.0)
            {
                vec2 blockTexels = vec2(0.0);
                bool safe = true;
#if PARTICLE_RETRO_GRID
                blockTexels = Trim.y / particleGridScale.xy;
                safe = particleGridScale.z == 0.0;
#endif
                // Both block-centre taps can lie up to 1.5 blocks away. Filtering plus
                // helper pixels are included even with hard edges; preserve original UVs/grid.
                vec2 margin = vec2(2.0 + 2.0 * exp2(level)) + 1.5 * blockTexels;
                if(safe && all(lessThanEqual(margin, vec2(15.0))))
                {
                    vec4 bounds = support;
                    vec2 lo = max(cell.uv.xy, bounds.xy - margin / TrimView.zw);
                    vec2 hi = min(cell.uv.zw, bounds.zw + margin / TrimView.zw);
                    sampleUV = mix(lo, max(lo, hi), sg * 0.5 + 0.5);
                    sg = (sampleUV - cell.uv.xy) / (cell.uv.zw - cell.uv.xy) * 2.0 - 1.0;
                }
            }
        }
    }
#endif
    vec3 pos = o + u * sg.x + r * sg.y;
    uv = sampleUV;
    color = tint;
    soft = fade;
    worldPos = pos;
    gl_Position = MVP * vec4(FlatFovDrawn(pos), 1.0);
    viewDepth = gl_Position.w;
}
