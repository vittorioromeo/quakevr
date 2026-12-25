#include "common/constants.glsl"
#if RETRO
#define QVR_RETRO_LUT QVR_RETRO_LUT_UNIT_GFX
#include "common/retro.glsl"
#endif
// MODE: the Shade, one program each (compiled with "#define MODE n" and BLENDED, programFor): each gets only the
// registers its own shade needs (the screen's glow needs many; a particle's texture read few), no branch on the
// mode. BLENDED (every blend but Opaque): a fragment that adds nothing is discarded (all four zero: with every
// blend it leaves the target as it was), so the blend unit skips its read and write (the transparent part of a
// particle's or decal's quad), and a soft one reads the scene's distances only where it shows. Params: the shade's
// settings (State::params).
// Mode 4, a screen (the wrist gadget's, the ammo screens'): the texture's brightness (between its
// luminance and its brightest channel, so that the status bar's gold numbers and the face read as
// bright as the text) in the phosphor's colour, and with CRT strength k: scanlines and a faint
// aperture grille (one a pixel of its virtual screen, Size: fading out where they would be finer
// than the eye's pixels), a darker rim, a slight flicker, a soft bar rolling down, faint static a
// pixel at a time; while it glitches (g), bands torn sideways, the colours split and the static
// thick. Seeded by time only: both eyes see the same. With glow s (Params.w, vr_screen_text_glow):
// the lit strokes' cores whitish and a soft halo round them (glow(): from the texture's mipmaps),
// under the scanlines and torn with the rest. With TrueColor 1 (the wrist gadget's: State::trueColor) the texture is
// shown in its own colours (its near-white text, its red warnings, its tinted background), each channel torn apart as
// the phosphor's were; only white strokes get the whitish cores, and the halo is in the strokes' own colours.

layout(location = 2) uniform vec4 Params;
layout(location = 3) uniform vec3 Size; // Mode 4's virtual screen: pixels across, down, scanlines a pixel
layout(location = 16) uniform float TrueColor; // Mode 4: 1 the texture's own colours, 0 its brightness in the vertex colour
layout(location = 18) uniform vec4 Frame; // Mode 4 as rounded glass (State::frame): corner radius, bevel (pixels), vignette, sheen
layout(location = 19) uniform vec4 Glass; // and the glass's colour under the face (rgb), the digits' softness (a)
layout(location = 20) uniform float Taper; // and its shape (State::taper): a trapezoid, its top this much of its bottom
layout(location = 22) uniform float LodBias; // Mode 4 (State::lodBias): texture levels sharper
layout(location = 21) uniform float InkAlpha; // Mode 4 (State::inkAlpha): > 0 its face translucent, its lit strokes opaque, all times this
layout(location = 4) uniform int SoftOn; // State::sceneDistances on unit 1
#if MODE == 1
layout(location = 17) uniform vec2 Band; // the falloffs drawn: above x, up to y (State::once's bands; else all)
#endif
// Teleporters shown in this view (vr_portals.cpp VR_PortalFrameData; set for the particles only, else none): what lies
// behind one, seen through its aperture from the eye, is hidden by the view through it (a translucent gate surface,
// vr_teleporter_surface_opacity under 1, writes no depth: torch fire behind it showed over it).
layout(location = 64) uniform int PortalCount;
layout(location = 65) uniform vec3 PortalEye;
layout(location = 66) uniform vec4 PortalPlanes[8];
layout(location = 74) uniform vec4 PortalLo[8];
layout(location = 82) uniform vec4 PortalHi[8];
layout(binding = 0) uniform sampler2D Tex;
layout(binding = 1) uniform sampler2D SceneDistances;
in vec2 uv;
in vec4 color;
in float soft;
in float viewDepth;
in vec3 worldPos;
out vec4 result;
#ifdef PARTICLE_WASTE
// vr_debug_particle_waste: each slot's fragments shaded, visible, and more than faint (readParticleWaste). Early tests
// declared, as the plain shader gets them (no depth written): only the fragments it would shade are counted.
layout(early_fragment_tests) in;
layout(std430, binding = 13) buffer ParticleWaste
{
    uint wasteCounts[];
};
layout(location = 93) uniform float WasteFaint;
flat in int wasteSlot;
#endif
#if RETRO
layout(location = 9) uniform int RetroSet; // retro textures' set (vr_retro.h; 0 none): blocks in world units
#endif
#ifdef PARTICLE_PLAIN
flat in float particlePlain; // (the particles' vertex shader: 1, never through retro textures)
flat in vec2 particleCell;   // its cell's size in the atlas (UVs)
// vr_particle_retro_min_blocks: at least this many retro blocks across a particle's texture (0: the world-unit grid
// alone). A drop smaller than a block was one flat square, big and untextured near the eye.
layout(location = 97) uniform float MinBlocks; // (94-96: QVR_FLATFOV_GFX_GLSL's)
#endif
#ifdef PARTICLE_RETRO_GRID
flat in vec3 particleGridScale;
// A planar particle's UV density is constant. The vertex shader derives it from the final
// stretched/pulled quad; keep the view-dependent edge filtering and colour conversion here.
void RetroBeginParticle(vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy)
{
    // Near an eighth-octave rounding boundary, retain the original derivative arithmetic.
    // This avoids choosing the opposite grid when floating-point cancellation nudges the density.
    if(particleGridScale.z != 0.0)
    {
        RetroBegin(float(RetroSet), vec2(textureSize(Tex, 0)), duvdx, duvdy,
            dpdx, dpdy, normalize(cross(dpdx, dpdy)));
        return;
    }
    int s = RetroSet;
    vec2 lq = vec2(textureSize(Tex, 0));
    if(s <= 0 || s >= 64 || RetroInfo.x <= 0.0 || RetroSets[s * 3 + 2].w > 0.5)
        return;
    RetroP0 = RetroSets[s * 3];
    RetroP1 = RetroSets[s * 3 + 1];
    RetroP2 = RetroSets[s * 3 + 2];
    RetroGrid = lq / max(RetroP0.x, 0.01);
    if(RetroP2.y > 0.0)
        RetroGrid *= particleGridScale.xy;
    vec2 w = (abs(duvdx) + abs(duvdy)) * RetroGrid;
#ifdef PARTICLE_RETRO_CENTRE_NEAR
    RetroFar = 0.0;
#else
    float fade = RetroP0.z;
    RetroFar = fade > 0.0 ? smoothstep(0.5 * fade, fade, sqrt(w.x * w.y)) : 0.0;
#endif
    Retro = s;
}
#endif
// The mipmap level the hardware would pick at uv (textureQueryLod's .y). OpenGL ES has no textureQueryLod (desktop
// GL 4.0): there the same from the derivatives of uv in texels (the Quest's Adreno refuses it; C4b).
#ifdef TUBE_PATTERN
// (ropes8a) A tube's surface pattern (drawTube's `pattern`): 0 plain, 1 wood, 2 metal. `q` the surface point: x, y round
// the tube's axis, z along it (units; the tube vertex shader's worldPos). Value noise, seamless round the tube (3D).
layout(location = 6) uniform vec3 Albedo;
layout(location = 9) uniform vec3 Rust;
layout(location = 10) uniform int Flat;
layout(location = 12) uniform int Pattern;
float tubeHash(vec3 p)
{
    p = fract(p * 0.3183099 + 0.1);
    p *= 17.0;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}
float tubeNoise(vec3 x)
{
    vec3 i = floor(x);
    vec3 f = fract(x);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(mix(tubeHash(i), tubeHash(i + vec3(1.0, 0.0, 0.0)), f.x),
                   mix(tubeHash(i + vec3(0.0, 1.0, 0.0)), tubeHash(i + vec3(1.0, 1.0, 0.0)), f.x), f.y),
               mix(mix(tubeHash(i + vec3(0.0, 0.0, 1.0)), tubeHash(i + vec3(1.0, 0.0, 1.0)), f.x),
                   mix(tubeHash(i + vec3(0.0, 1.0, 1.0)), tubeHash(i + vec3(1.0, 1.0, 1.0)), f.x), f.y), f.z);
}
vec3 tubePattern(vec3 q)
{
    if(Pattern == 1)
    {
        // Wood: a trunk's rings (their middle off the pole's) cut lengthwise, wavering along it: long grain streaks, the
        // late wood's bands darker and redder; fine fibres; a broad blotchiness.
        float warp = tubeNoise(q * vec3(0.5, 0.5, 0.025)) * 1.6 + tubeNoise(q * vec3(1.3, 1.3, 0.08)) * 0.5;
        float ring = fract(length(q.xy + vec2(6.0, 2.5)) * 1.4 + warp);
        float band = smoothstep(0.55, 0.9, ring) * (1.0 - smoothstep(0.9, 1.0, ring));
        float fibre = tubeNoise(vec3(q.xy * 7.0, q.z * 0.12));
        float blotch = tubeNoise(q * 0.06);
        vec3 c = mix(vec3(1.18, 1.1, 1.0), vec3(0.62, 0.48, 0.38), band);
        return c * (0.86 + 0.24 * fibre) * (0.9 + 0.2 * blotch);
    }
    return vec3(1.0); // (a metal pole, Pattern 2, is metalPoleShade's)
}
// (ropetex) Pattern 3, a braided rope: `Braid` strands (x) laid round it, a full turn every |y| thicknesses (y > 0:
// the grooves also shift with the view, parallax, on desktop GL), their relief (z: 0 flat, 1 round strands) and colour
// variation (w). (One uniform, used by every build: the GLES one has no parallax.)
layout(location = 98) uniform vec4 Braid;
in vec4 tubeLit;
in vec4 tubeLamp;
in vec4 tubeKey;
in vec3 tubeLampDir;
in vec3 tubeEye;
in vec2 tubeWear;
// The strands crossed at angle th round the tube (radians) and s along it (units): its whole part the strand, its
// fraction the place across it (0 and 1 the grooves).
float braidPhase(float th, float s, float pitch)
{
    return Braid.x * (th * 0.15915494 - s / pitch);
}
// A strand's height across it (0 the groove, 1 its crown: a round strand's) and its slope (per strand width).
vec2 braidHeight(float f)
{
    float x = 2.0 * f - 1.0;
    float h = sqrt(max(1.0 - x * x, 0.0));
    return vec2(h, clamp(-2.0 * x / max(h, 0.2), -6.0, 6.0));
}
vec3 braidShade()
{
    float r = max(tubeLamp.a, 1e-3);
    float s = tubeKey.w;
    float th = atan(worldPos.y, worldPos.x);
    float n = Braid.x;
    float pitch = abs(Braid.y) * 2.0 * r; // units a turn
    // The detail fades as a pixel covers a strand's width along it (no shimmer far off): its footprint along the rope.
    float foot = fwidth(s);
    float strandFade = 1.0 - smoothstep(0.25, 0.6, foot * n / pitch);
    float relief = Braid.z * strandFade;
    vec3 nrm = vec3(cos(th), sin(th), 0.0);
    vec3 eu = vec3(-sin(th), cos(th), 0.0);
    vec3 v = normalize(tubeEye - nrm * r);
    float hu = relief * 3.14159265 * r / n; // a crown's height over a groove (units)
#ifndef GL_ES
    if(Braid.y > 0.0 && relief > 0.0)
    {
        // Parallax: where the view meets the strands sunk into the tube (one step: the height at the first guess).
        float h0 = braidHeight(fract(braidPhase(th, s, pitch))).x;
        float vn = max(dot(v, nrm), 0.3);
        float d = hu * (1.0 - h0);
        th -= dot(v, eu) / vn * d / r;
        s -= v.z / vn * d;
        nrm = vec3(cos(th), sin(th), 0.0);
        eu = vec3(-sin(th), cos(th), 0.0);
    }
#endif
    float p = braidPhase(th, s, pitch);
    float f = fract(p);
    float strand = mod(floor(p), n);
    vec2 hh = braidHeight(f);
    // The surface's slope: across the strands, as much round (per unit) as along (the lay's helix).
    float gu = 0.5 * relief * hh.y;
    float gv = -relief * 3.14159265 * r / pitch * hh.y;
    vec3 bent = normalize(nrm - gu * eu - gv * vec3(0.0, 0.0, 1.0));
    // The colour: each strand its own shade (a little warmer or paler), fibres twisted the other way in it, dirt along
    // the rope; the grooves in shadow.
    float cv = Braid.w;
    float k = fract(sin(strand * 12.9898 + 4.1) * 43758.5453);
    vec3 tint = vec3(1.0) + cv * (k - 0.5) * vec3(0.34, 0.28, 0.2);
    float fibreFade = 1.0 - smoothstep(0.15, 0.45, foot * n * 8.0 / (6.2831853 * r));
    float dirt = tubeNoise(vec3(nrm.xy * r, s) * vec3(0.15, 0.15, 0.04));
    float wobble = tubeNoise(vec3(nrm.xy * r * 0.8, s * 0.5)); // (the fibres not ruled lines)
    float fibre = sin(6.2831853 * n * 7.0 * (th * 0.15915494 + s / (0.45 * pitch)) + 2.5 * wobble);
    tint *= (1.0 + cv * 0.24 * fibre * fibreFade * hh.x) * (1.0 - cv * 0.25 * dirt);
    // The grooves in shadow (the strands' sides too: a round strand's own shading, more than the light's alone).
    float ao = mix(1.0, 0.22 + 0.78 * smoothstep(0.0, 0.85, hh.x), clamp(relief, 0.0, 1.0));
    vec3 key = tubeKey.xyz;
    vec3 light = tubeLit.rgb * max(1.0 + 0.4 * dot(nrm, key) + 0.8 * dot(bent - nrm, key), 0.1) +
                 tubeLamp.rgb * (0.2 + 0.8 * max(dot(bent, tubeLampDir), 0.0));
    float x = max(dot(bent, normalize(key + v)), 0.0);
    x *= x; // to the 16th, as the vertices' sheen; fibre is duller (a third)
    x *= x;
    x *= x;
    x *= x;
    return clamp(light * tint * ao + vec3(0.35 * tubeLit.a * x * hh.x), 0.0, 1.0);
}
// (hosecorrugate) Pattern 4, a corrugated matte rubber hose: annular bellows ribs placed by the rings' length along it
// (tubeKey.w: moves with the hose, never slides), bumped per pixel with deep crevice AO, rubber micro-grain/wear, and
// a subtle broad matte sheen instead of glossy plastic specular.
vec2 hoseProfile(float f)
{
    float x = 2.0 * f - 1.0;
    float h = sqrt(max(1.0 - x * x, 0.0));
    return vec2(h, clamp(-2.0 * x / max(h, 0.22), -5.0, 5.0));
}
vec3 hoseShade()
{
    float r = max(tubeLamp.a, 1e-3);
    float s = tubeKey.w;
    float th = atan(worldPos.y, worldPos.x);
    float pitch = 0.9 * r;
    float foot = fwidth(s);
    float ribFade = 1.0 - smoothstep(0.22, 0.60, foot / pitch);
    float relief = 0.85 * ribFade;
    float hu = 0.28 * r * relief;
    vec3 nrm = vec3(cos(th), sin(th), 0.0);
    vec3 v = normalize(tubeEye - nrm * r);
#ifndef GL_ES
    if(relief > 0.0)
    {
        float h0 = hoseProfile(fract(s / pitch)).x;
        float vn = max(dot(v, nrm), 0.35);
        s -= (v.z / vn) * hu * (1.0 - h0);
    }
#endif
    vec2 hh = hoseProfile(fract(s / pitch));
    float gv = (hu / pitch) * hh.y;
    vec3 bent = normalize(nrm - gv * vec3(0.0, 0.0, 1.0));
    float ao = mix(1.0, 0.24 + 0.76 * smoothstep(0.0, 0.82, hh.x), ribFade);
    float grainFade = 1.0 - smoothstep(0.15, 0.45, foot / (0.25 * r));
    float grain = tubeNoise(vec3(nrm.xy * r * 14.0, s * 14.0));
    float wear = tubeNoise(vec3(nrm.xy * r * 1.4, s * 0.45));
    float surface = (0.86 + 0.26 * wear) * (1.0 + 0.14 * (grain - 0.5) * grainFade);
    vec3 crestWear = mix(vec3(1.0), vec3(1.18, 1.15, 1.12), smoothstep(0.65, 1.0, hh.x) * (0.35 + 0.65 * wear) * ribFade);
    vec3 key = tubeKey.xyz;
    vec3 light = tubeLit.rgb * max(1.0 + 0.38 * dot(nrm, key) + 0.85 * dot(bent - nrm, key), 0.12) +
                 tubeLamp.rgb * (0.2 + 0.8 * max(dot(bent, tubeLampDir), 0.0));
    float nh = max(dot(bent, normalize(key + v)), 0.0);
    float matte = pow(nh, 5.0) * 0.10 * tubeLit.a * hh.x * (0.7 + 0.3 * wear);
    return clamp(light * crestWear * surface * ao + vec3(matte), 0.0, 1.0);
}
// (polechainmat) Pattern 2, dark weathered Quake blue-steel metal pole: forged iron pitting, raised rust crust &
// mottled oxidation patches, welded pipe collars with recessed seam grooves, scratches, strong tangent-space normal
// bump, crevice AO, roughness/specular contrast, and 2-step desktop GL parallax.
// `noise`: its broad, fine and micro noise (rvrope P2: metalPoleShade's tint reuses its main sample's).
vec4 metalPoleSample(float th, float s, float r, out vec3 noise)
{
    vec3 p = vec3(cos(th) * r, sin(th) * r, s);
    float nBroad = tubeNoise(p * 0.28);
    float nMed   = tubeNoise(p * 0.95 + vec3(7.3, -4.1, 2.9));
    float nFine  = tubeNoise(p * 2.85 + vec3(-3.7, 9.2, 5.1));
    float nMicro = tubeNoise(p * 6.40 + vec3(4.1, 2.3, -6.7));
    noise = vec3(nBroad, nFine, nMicro);
    // Welded pipe collars every 32 units: raised collar band, bolt bumps, deep flanking seam grooves.
    float dz     = abs(fract(s / 32.0 + 0.5) - 0.5) * 32.0;
    float band   = 1.0 - smoothstep(0.95, 1.40, dz);
    float gDist  = (dz - 1.65) * 2.8;
    float groove = exp(-gDist * gDist);
    float bolts  = band * smoothstep(0.55, 0.90, cos(th * 6.0) * 0.5 + 0.5) * smoothstep(0.85, 0.0, dz);
    // Ragged, crusty Quake rust patches pooling around joints/collars and spreading across the iron.
    float rustField = nBroad * 0.40 + nMed * 0.30 + nFine * 0.20 + nMicro * 0.10 + 0.24 * groove + 0.08 * band;
    float rustMask  = smoothstep(0.49, 0.63, rustField);
    // Hammered/forged corrosion pits and raised crusty rust scale.
    float pitNoise = tubeNoise(p * 2.25 + vec3(13.1, 5.7, -8.3));
    float pit      = smoothstep(0.54, 0.82, pitNoise) * (0.45 + 0.55 * nFine);
    float crust    = rustMask * (0.35 + 0.65 * nMicro) * smoothstep(0.28, 0.76, nFine);
    float scratch  = smoothstep(0.75, 0.87, tubeNoise(vec3(p.xy * 2.4 + s * 0.25, s * 0.85)));
    float h = 0.50 + 0.14 * (nMed - 0.5) + 0.13 * (nFine - 0.5) + 0.09 * (nMicro - 0.5)
            + 0.26 * band + 0.14 * bolts - 0.44 * groove
            + 0.22 * crust - 0.40 * pit - 0.16 * scratch;
    return vec4(clamp(h, 0.0, 1.0), rustMask, band + bolts * 0.5, scratch);
}
vec4 metalPoleSample(float th, float s, float r)
{
    vec3 unused;
    return metalPoleSample(th, s, r, unused);
}
vec3 metalPoleShade()
{
    float r = max(tubeLamp.a, 1e-3);
    float s = tubeKey.w;
    float th = atan(worldPos.y, worldPos.x);
    float foot = fwidth(s);
    float detailFade = 1.0 - smoothstep(0.45, 1.35, foot);
    vec3 nrm = vec3(cos(th), sin(th), 0.0);
    vec3 eu  = vec3(-sin(th), cos(th), 0.0);
    vec3 v   = normalize(tubeEye - nrm * r);
#ifndef GL_ES
    if (detailFade > 0.0)
    {
        // 2-step parallax along the view ray in cylindrical (th, s) coordinates.
        float hu = 0.26 * r * detailFade;
        float vn = max(dot(v, nrm), 0.35);
        float vu = dot(v, eu) / vn;
        float vz = v.z / vn;
        float h0 = metalPoleSample(th, s, r).x;
        float d0 = 0.55 * hu * (1.0 - h0);
        float h1 = metalPoleSample(th - vu * d0 / r, s - vz * d0, r).x;
        float d1 = hu * (1.0 - 0.5 * (h0 + h1));
        th -= vu * d1 / r;
        s  -= vz * d1;
        nrm = vec3(cos(th), sin(th), 0.0);
        eu  = vec3(-sin(th), cos(th), 0.0);
    }
#endif
    vec3 n0;
    vec4 m0 = metalPoleSample(th, s, r, n0);
    float eps = max(0.07, 0.045 * r);
    float hu1 = metalPoleSample(th + eps / r, s, r).x;
    float hv1 = metalPoleSample(th, s + eps, r).x;
    float huBump = 0.24 * r * detailFade;
    float gu = clamp(((hu1 - m0.x) / eps) * huBump, -2.8, 2.8);
    float gv = clamp(((hv1 - m0.x) / eps) * huBump, -2.8, 2.8);
    vec3 bent = normalize(nrm - gu * eu - gv * vec3(0.0, 0.0, 1.0));
    float nBroad = n0.x; // (the same point's noise as m0's: nrm is th's)
    float nFine  = n0.y;
    float nMicro = n0.z;
    // Dark weathered Quake blue-steel base (multiplies tubeLit/tubeLamp carrying Albedo = dark blue-steel) + earthy dark rust.
    vec3 steelTint = mix(vec3(0.64, 0.78, 1.04), vec3(1.06, 1.18, 1.38), nFine * 0.55 + nMicro * 0.45);
    steelTint = mix(steelTint, vec3(1.26, 1.38, 1.62), clamp(m0.w * 0.65 + m0.z * 0.35, 0.0, 1.0) * (1.0 - m0.y));
    vec3 rustTint  = mix(vec3(0.55, 0.22, 0.09), vec3(1.12, 0.42, 0.14), nFine * 0.50 + m0.x * 0.50);
    vec3 tint = mix(steelTint, rustTint, m0.y);
    float grime = (1.0 - smoothstep(0.14, 0.66, m0.x)) * 0.52 + 0.20 * (1.0 - nBroad);
    tint *= (1.0 - grime * 0.55);
    float ao = mix(1.0, 0.22 + 0.78 * smoothstep(0.08, 0.72, m0.x), detailFade);
    vec3 key = tubeKey.xyz;
    float baseKey = dot(nrm, key);
    float bentKey = dot(bent, key);
    vec3 light = tubeLit.rgb * max(0.95 + 0.42 * baseKey + 1.25 * (bentKey - baseKey), 0.08) +
                 tubeLamp.rgb * (0.18 + 0.82 * max(dot(bent, tubeLampDir), 0.0));
    float bare = (1.0 - 0.92 * m0.y) * smoothstep(0.14, 0.54, m0.x);
    float nh = max(dot(bent, normalize(key + v)), 0.0);
    float spec = pow(nh, 18.0) * 0.95 * bare * tubeLit.a;
    float fresnel = pow(1.0 - max(dot(bent, v), 0.0), 3.0) * 0.20 * bare * tubeLit.a;
    vec3 specCol = vec3(0.64, 0.80, 1.0) * (spec + fresnel);
    return clamp(light * tint * ao + specCol, 0.0, 1.0);
}
// (polechainmat) Chain links (Pattern 5, or Pattern 0 with Flat != 0): forged wrought-iron bar with hammered facets,
// corrosion pits, crusty rust patches modulated by per-link tubeWear (rust, grime), beveled bar edges, strong
// tangent-space normal bump, and 2-step desktop GL parallax. Coordinates are 100% link-local (never swim on swing).
vec4 chainSample(vec3 pNorm, float edgeDist, float baseRust)
{
    float nHammer = tubeNoise(pNorm * 1.15);
    float nScale  = tubeNoise(pNorm * 2.85 + vec3(5.3, -2.7, 9.1));
    float nPit    = tubeNoise(pNorm * 5.20 + vec3(-7.1, 4.3, 3.7));
    float nGrain  = tubeNoise(vec3(pNorm.xy * 7.5, pNorm.z * 2.2));
    float bevel    = smoothstep(0.0, 0.24, edgeDist);
    float edgeWear = 1.0 - smoothstep(0.0, 0.35, edgeDist);
    float pit      = smoothstep(0.54, 0.83, nPit) * (0.42 + 0.58 * nScale);
    float rustField = nHammer * 0.44 + nScale * 0.34 + pit * 0.36 - edgeWear * 0.22;
    float rustMask  = smoothstep(0.58 - 0.42 * baseRust, 0.82 - 0.38 * baseRust, rustField);
    float crust     = rustMask * smoothstep(0.32, 0.80, nScale);
    float h = 0.52 + 0.19 * (nHammer - 0.5) + 0.14 * (nScale - 0.5) + 0.06 * (nGrain - 0.5)
            + 0.15 * crust - 0.40 * pit - 0.16 * (1.0 - bevel);
    return vec4(clamp(h, 0.0, 1.0), rustMask, pit, nScale);
}
vec3 chainShade()
{
    float r = max(tubeLamp.a, 1e-3);
    float halfFace = 0.70710678 * r;
    vec2 q = worldPos.xy;
    vec3 nrm;
    vec3 eu;
    float u;
    if (abs(q.x) > abs(q.y))
    {
        float sx = q.x >= 0.0 ? 1.0 : -1.0;
        nrm = vec3(sx, 0.0, 0.0);
        eu  = vec3(0.0, sx, 0.0);
        u   = sx * q.y;
    }
    else
    {
        float sy = q.y >= 0.0 ? 1.0 : -1.0;
        nrm = vec3(0.0, sy, 0.0);
        eu  = vec3(-sy, 0.0, 0.0);
        u   = -sy * q.x;
    }
    float uNorm = u / r;
    float sNorm = tubeKey.w / r;
    float edgeDist = clamp(1.0 - abs(u) / max(halfFace, 1e-4), 0.0, 1.0);
    float baseRust = tubeWear.x;
    float foot = fwidth(sNorm);
    float detailFade = 1.0 - smoothstep(0.35, 1.15, foot);
    vec3 surfLocal = nrm * halfFace + eu * u;
    vec3 v = normalize(tubeEye - surfLocal);
#ifndef GL_ES
    if (detailFade > 0.0)
    {
        // 2-step parallax in link-local (uNorm, sNorm) coordinates.
        float hu = 0.24 * detailFade;
        float vn = max(dot(v, nrm), 0.35);
        float vu = dot(v, eu) / vn;
        float vz = v.z / vn;
        vec3 p0 = nrm * 0.70710678 + eu * uNorm + vec3(0.0, 0.0, sNorm);
        float h0 = chainSample(p0, edgeDist, baseRust).x;
        float d0 = 0.55 * hu * (1.0 - h0);
        vec3 p1 = nrm * 0.70710678 + eu * (uNorm - vu * d0) + vec3(0.0, 0.0, sNorm - vz * d0);
        float h1 = chainSample(p1, edgeDist, baseRust).x;
        float d1 = hu * (1.0 - 0.5 * (h0 + h1));
        uNorm -= vu * d1;
        sNorm -= vz * d1;
    }
#endif
    vec3 pNorm = nrm * 0.70710678 + eu * uNorm + vec3(0.0, 0.0, sNorm);
    vec4 m0 = chainSample(pNorm, edgeDist, baseRust);
    float eps = 0.12;
    float hu1 = chainSample(pNorm + eu * eps, edgeDist, baseRust).x;
    float hv1 = chainSample(pNorm + vec3(0.0, 0.0, eps), edgeDist, baseRust).x;
    float huBump = 0.34 * detailFade;
    float gu = clamp(((hu1 - m0.x) / eps) * huBump, -2.5, 2.5);
    float gv = clamp(((hv1 - m0.x) / eps) * huBump, -2.5, 2.5);
    vec3 bent = normalize(nrm - gu * eu - gv * vec3(0.0, 0.0, 1.0));
    float edgeWear = 1.0 - smoothstep(0.0, 0.35, edgeDist);
    vec3 ironCol = Albedo * mix(vec3(0.58, 0.62, 0.70), vec3(1.22, 1.26, 1.36), smoothstep(0.25, 0.85, m0.x) * 0.7 + edgeWear * 0.3);
    vec3 rustCol = Rust * mix(vec3(0.46, 0.34, 0.25), vec3(1.22, 0.92, 0.65), m0.w * 0.65 + m0.x * 0.35);
    vec3 baseCol = mix(ironCol, rustCol, m0.y);
    float grime = clamp(tubeWear.y + 0.35 * m0.z, 0.0, 0.85);
    baseCol *= (1.0 - grime * 0.62);
    float ao = mix(1.0, 0.25 + 0.75 * smoothstep(0.08, 0.70, m0.x), detailFade);
    vec3 key = tubeKey.xyz;
    float baseKey = dot(nrm, key);
    float bentKey = dot(bent, key);
    vec3 light = tubeLit.rgb * max(0.95 + 0.42 * baseKey + 1.15 * (bentKey - baseKey), 0.08) +
                 tubeLamp.rgb * (0.18 + 0.82 * max(dot(bent, tubeLampDir), 0.0));
    float bare = (1.0 - 0.90 * m0.y) * (1.0 - 0.65 * tubeWear.y) * smoothstep(0.16, 0.54, m0.x);
    float nh = max(dot(bent, normalize(key + v)), 0.0);
    float spec = pow(nh, 16.0) * 0.64 * bare * tubeLit.a;
    float fresnel = pow(1.0 - max(dot(bent, v), 0.0), 3.0) * 0.15 * bare * tubeLit.a;
    return clamp(baseCol * light * ao + vec3(0.84, 0.88, 0.96) * (spec + fresnel), 0.0, 1.0);
}
// (ropefray) A cut rope's face (tubeEnd +-1; worldPos.xy across it in radii, tubeKey.w where along the rope) and its
// loose fibres (2), lit per vertex (`c`): the face's fibre ends speckled, the braid's strands' seams darker (where its
// grooves meet the face), the skin round its rim darker; a loose fibre a little uneven along it.
in float tubeEnd;
vec3 cutShade(vec3 c)
{
    if (tubeEnd > 1.5)
        return clamp(c * (0.85 + 0.3 * tubeNoise(vec3(worldPos.xy * 3.0, worldPos.z * 5.0))), 0.0, 1.0);
    vec2 q = worldPos.xy;
    float d = length(q);
    float speck = tubeNoise(vec3(q * 7.0, 1.0)) * 0.6 + tubeNoise(vec3(q * 19.0, 5.0)) * 0.4;
    float seam = 1.0;
    if (Pattern == 3)
    {
        float r = max(tubeLamp.a, 1e-3);
        float f = fract(braidPhase(atan(q.y, q.x), tubeKey.w, abs(Braid.y) * 2.0 * r));
        seam = 1.0 - 0.45 * (1.0 - smoothstep(0.0, 0.12, min(f, 1.0 - f))) * smoothstep(0.15, 0.45, d);
    }
    float rim = smoothstep(0.78, 0.98, d);
    return clamp(c * (0.72 + 0.42 * speck) * seam * (1.0 - 0.4 * rim), 0.0, 1.0);
}
#endif
float queryLod()
{
#ifdef GL_ES
    vec2 t = uv * vec2(textureSize(Tex, 0));
    vec2 dx = dFdx(t), dy = dFdy(t);
    return 0.5 * log2(max(dot(dx, dx), dot(dy, dy)));
#else
    return textureQueryLod(Tex, uv).y;
#endif
}
float hash(vec2 p)
{
    vec3 p3 = fract(vec3(p.xyx) * 0.1031);
    p3 += dot(p3, p3.yzx + 33.33);
    return fract((p3.x + p3.y) * p3.z);
}
float litOf(vec3 c)
{
    return 0.5 * max(c.r, max(c.g, c.b)) + 0.6 * dot(c, vec3(0.2126, 0.7152, 0.0722));
}
float lit(vec2 at, float lod)
{
    return litOf(textureLod(Tex, at, lod).rgb);
}
// The level phosphor() reads at (screen()'s three reads too): its own texels, sharp, however small it is in the eye (as
// without mipmaps); only where they would be much finer than the eye's pixels (a map's board across a room) a level a
// step sharper than the usual, so that far text does not shimmer. (One place for the level: the Quest's OpenGL ES has
// no textureQueryLod, queryLod() above.)
float sharpLod()
{
    return max(queryLod() - 1.0 - LodBias, 0.0);
}
float phosphor(vec2 at)
{
    return lit(at, sharpLod());
}
// glow()'s and glowColor()'s rings: n taps `radius` pixels of the virtual screen round `at`, `step` radians apart from
// `start`, at level lod; the taps' lit() (luminance: each component) or their colours summed. (luminance is each
// caller's constant: the other branch is compiled out.)
vec3 ringSum(vec2 at, int n, float step, float start, float radius, float lod, bool luminance)
{
    vec2 px = 1.0 / Size.xy;
    vec3 sum = vec3(0.0);
    for(int i = 0; i < n; i++)
    {
        float a = step * float(i) + start;
        vec3 c = textureLod(Tex, at + vec2(cos(a), sin(a)) * px * radius, lod).rgb;
        sum += luminance ? vec3(litOf(c)) : c;
    }
    return sum;
}
// Mode 4's glow round the lit strokes: the texture's brightness blurred over about one pixel of the
// virtual screen (inner: 4 taps) and two and a half (outer: 8 taps), each tap a mipmap level about
// as coarse as the ring is wide, less the face's own. Near the strokes it is whitish, further out
// the phosphor's colour.
vec3 glow(vec2 at, float s)
{
    float perPixel = float(textureSize(Tex, 0).x) / Size.x; // texels a pixel of the virtual screen
    float lodInner = log2(perPixel), lodOuter = log2(perPixel * 2.0);
    float inner = ringSum(at, 4, 1.5707963, 0.7853982, 0.9, lodInner, true).x;
    float outer = ringSum(at, 8, 0.7853982, 0.3926991, 2.5, lodOuter, true).x;
    const float face = 0.14; // about the face's brightness: it does not glow
    inner = max(inner * 0.25 - face, 0.0) / (1.0 - face);
    outer = max(outer * 0.125 - face, 0.0) / (1.0 - face);
    return s * (mix(color.rgb, vec3(1.0), 0.5) * (0.9 * inner) + color.rgb * (1.2 * outer));
}
// TrueColor's glow: the texture's colours blurred as glow()'s rings, less the dark background's, softer (the text stays
// crisp against its background).
vec3 glowColor(vec2 at, float s)
{
    float perPixel = float(textureSize(Tex, 0).x) / Size.x;
    float lodInner = log2(perPixel), lodOuter = log2(perPixel * 2.0);
    vec3 inner = ringSum(at, 4, 1.5707963, 0.7853982, 0.9, lodInner, false);
    vec3 outer = ringSum(at, 8, 0.7853982, 0.3926991, 2.5, lodOuter, false);
    const float face = 0.14;
    inner = max(inner * 0.25 - face, 0.0) / (1.0 - face);
    outer = max(outer * 0.125 - face, 0.0) / (1.0 - face);
    return s * (0.35 * inner + 0.45 * outer);
}
// The glass's opening (Frame, Taper): how far `px` is from its edge, in pixels of the virtual screen `size` (< 0
// inside). A rectangle: its corners rounded (Frame.x > 0, that radius) or chamfered (< 0, cut that much along both
// edges). Tapered (Taper < 1): a trapezoid wider at the bottom, its slanted sides from the bottom corners to the top's
// (the bottom's width times Taper, centred), its corners chamfered (cut |Frame.x| along both edges; also when rounded).
float opening(vec2 px, vec2 size)
{
    vec2 h = size * 0.5;
    float r = min(abs(Frame.x), min(h.x, h.y) - 0.5);
    if(Taper < 0.999)
    {
        // The side's outward normal (from (h.x, 0) to (Taper h.x, size.y), about the middle), the top's and bottom's.
        vec2 ns = normalize(vec2(size.y, (1.0 - Taper) * h.x));
        float side = dot(vec2(abs(px.x - h.x) - h.x, px.y), ns);
        float top = px.y - size.y, bottom = -px.y;
        float d = max(side, max(top, bottom));
        // A corner's chamfer: the plane through the corner along the two normals' middle, r back along each edge.
        vec2 nt = ns + vec2(0.0, 1.0), nb = ns + vec2(0.0, -1.0);
        float lt = length(nt), lb = length(nb);
        d = max(d, (side + top) / lt + r * sqrt(max(1.0 - 0.25 * lt * lt, 0.0)));
        return max(d, (side + bottom) / lb + r * sqrt(max(1.0 - 0.25 * lb * lb, 0.0)));
    }
    vec2 q = abs(px - h) - h;
    if(Frame.x > 0.0)
    {
        vec2 qr = q + vec2(r);
        return length(max(qr, 0.0)) + min(max(qr.x, qr.y), 0.0) - r;
    }
    return max(max(q.x, q.y), (q.x + q.y + r) * 0.7071068);
}
vec4 screen()
{
    float t = Params.x, k = Params.y, g = Params.z;
    float tick = floor(t * 30.0);
    float seed = fract(tick * 0.618034) * 512.0;
    vec2 at = uv;
    if(g > 0.0)
    {
        float band = floor(at.y * 14.0 + hash(vec2(seed, 3.0)) * 4.0);
        if(hash(vec2(band, seed)) > 1.0 - 0.6 * g)
            at.x += (hash(vec2(band, seed + 7.0)) - 0.5) * 0.15 * g;
        at.y += (hash(vec2(seed, 11.0)) - 0.5) * 0.02 * g;
    }
    float split = (0.144 * k + 1.44 * g) / Size.x;
    // The three reads once (phosphor's and texel's level, the same places): the phosphor's brightness and the true
    // colours both from them
    float slod = sharpLod();
    vec3 cl = textureLod(Tex, at - vec2(split, 0.0), slod).rgb;
    vec3 c = textureLod(Tex, at, slod).rgb;
    vec3 cr = textureLod(Tex, at + vec2(split, 0.0), slod).rgb;
    float lum = litOf(c);
    vec3 rgb = color.rgb * vec3(litOf(cl), lum, litOf(cr));
    float s = Params.w;
    if(TrueColor > 0.5)
    {
        rgb = vec3(cl.r, c.g, cr.b);
        if(s > 0.0)
        {
            // Only near-white strokes pushed a little over white (for the bloom); the halo in their own colours.
            float white = min(c.r, min(c.g, c.b)) / max(max(c.r, max(c.g, c.b)), 1e-3);
            float core = s * 0.5 * white * smoothstep(0.5, 0.95, lum);
            rgb = mix(rgb, vec3(1.15 * lum), min(core, 0.6));
            rgb += glowColor(at, s);
        }
    }
    else if(s > 0.0)
    {
        // The lit strokes' core pushed towards white, a little over (for the bloom), and their glow.
        float core = s * 0.8 * smoothstep(0.3, 0.9, lum);
        rgb = mix(rgb, vec3(1.2 * lum), min(core, 0.9));
        rgb += glow(at, s);
    }
    if(Glass.a > 0.0)
    {
        // Softer digits: the phosphor bleeding a little into the glass (a level and a half coarser, mixed in).
        float lod = sharpLod() + 1.5;
        vec3 blurred = TrueColor > 0.5 ? textureLod(Tex, at, lod).rgb : color.rgb * lit(at, lod);
        rgb = mix(rgb, max(rgb, blurred * 1.1), 0.6 * Glass.a);
    }
    rgb *= 1.0 - 0.3 * g;

    float y = uv.y * Size.y * Size.z;
    float scanFade = clamp(1.0 - (fwidth(y) - 0.25) * 2.5, 0.0, 1.0);
    float scan = 1.0 - 0.3 * k * scanFade * (0.5 + 0.5 * cos(y * 6.2831853));
    float x = uv.x * Size.x;
    float grilleFade = clamp(1.0 - (fwidth(x) - 0.25) * 2.5, 0.0, 1.0);
    float grille = 1.0 - 0.12 * k * grilleFade * (0.5 + 0.5 * cos(x * 6.2831853));
    vec2 p = uv * 2.0 - 1.0;
    float rim = 1.0 - 0.15 * k * dot(p, p);
    float flicker = 1.0 - 0.025 * k * hash(vec2(floor(t * 24.0) * 0.618034, 5.0));
    rgb *= scan * grille * rim * flicker;

    float d = fract(uv.y + fract(t * 0.12) + 0.5) - 0.5;
    rgb += color.rgb * (0.05 * k * exp(-d * d * 400.0));
    float noise = hash(floor(uv * Size.xy) + vec2(seed, seed * 0.37));
    rgb += color.rgb * (noise * k * (0.025 + 0.25 * g));
    if(Frame.x != 0.0 || Frame.y > 0.0)
    {
        // Deep glass set in its frame (the ammo screens: vr_screenstyle.hpp). The opening's shape: Frame.x > 0 rounded
        // corners of that radius, < 0 corners chamfered by that much (pixels of the virtual screen; a housing's opening
        // on the model is the same shape: make_screen_housing_<gun>.py). Outside it nothing: the frame behind shows.
        // Inside, the face is replaced: near-black glass of the phosphor's hue (Glass.rgb, lighter low in the middle:
        // depth), the digits pale, whitish phosphor with a soft halo inside the glass; then an inset shadow under the
        // top edge and an inner bevel all round (dark, a faint lit lip along the bottom), a vignette and a faint
        // diagonal sheen.
        // (Tapered, Taper < 1: a trapezoid, and the glass's shading, the vignette too, follows its slanted sides.)
        vec2 px = uv * Size.xy, h = Size.xy * 0.5;
        float d = opening(px, Size.xy); // < 0 inside, in pixels from the opening's edge
        if(d > 0.0)
            discard;
        // The same shape's distance from a point a little higher: what the top edge's lip shades.
        float lift = max(Frame.y, 1.0) * 1.6;
        float ds = opening(px + vec2(0.0, lift), Size.xy);

        // The digits: sharp strokes and their halo, from the phosphor's brightness less the face's.
        float lod = sharpLod();
        vec2 o = Glass.a * 0.45 / Size.xy; // (the strokes softened by about half a font pixel)
        float soft = (2.0 * lit(at, lod) + lit(at + vec2(o.x, 0.0), lod) + lit(at - vec2(o.x, 0.0), lod) +
                      lit(at + vec2(0.0, o.y), lod) + lit(at - vec2(0.0, o.y), lod)) / 6.0;
        float ink = smoothstep(0.14, 0.75, soft);
        float halo = max(lit(at, lod + 1.5) - 0.14, 0.0) * 1.2 + max(lit(at, lod + 2.6) - 0.14, 0.0) * 0.9;
        vec3 hue = max(color.rgb, vec3(1e-3)); // (the phosphor's: whitened text too, vr_ammo_screen_text_white)
        hue /= max(max(hue.r, hue.g), hue.b);
        vec3 digit = mix(hue, vec3(1.0), 0.5) * 0.88;
        vec2 c = (px - h) / vec2(h.x * mix(1.0, min(Taper, 1.0), uv.y), h.y); // (across: of the width at its height)
        vec3 base = mix(Glass.rgb, vec3(dot(Glass.rgb, vec3(0.3333))), 0.4);
        vec3 glass = base * (0.6 + 0.8 * smoothstep(1.3, 0.0, length(c * vec2(0.75, 1.0) + vec2(0.0, 0.25))));
        vec3 g2 = glass + hue * (Glass.a * halo * 0.6) + digit * ink;
        g2 = mix(g2, max(g2, rgb * 0.5), 0.25 * k); // (a trace of the CRT's scanlines and static)
        rgb = g2 * mix(1.0, scan * grille, 0.5);

        rgb *= 1.0 - Frame.z * smoothstep(0.3, 1.5, length(c));
        float shadow = smoothstep(-lift * 1.2, 0.5, ds);
        rgb *= 1.0 - 0.7 * shadow;
        float bevel = Frame.y > 0.0 ? 1.0 - smoothstep(0.0, Frame.y, -d) : 0.0;
        rgb *= 1.0 - 0.55 * bevel;
        // The lip's edge catching the light: a thin pale line round the opening, brighter along the bottom and sides.
        float rim = 1.0 - smoothstep(0.0, max(Frame.y * 0.45, 0.8), -d);
        rgb += vec3(0.16, 0.17, 0.16) * rim * (0.35 + 0.65 * smoothstep(0.8, 0.1, uv.y));
        float sheen = smoothstep(0.30, 0.0, abs(uv.x * 0.8 - uv.y + 0.55)) * smoothstep(0.2, 0.8, uv.y);
        rgb += Frame.w * 0.035 * sheen * mix(vec3(1.0), hue, 0.4);
        rgb *= smoothstep(0.0, 1.0, -d); // (the edge's last pixel: into the frame's black, not a hard step)
    }
    if(InkAlpha > 0.0)
    {
        // The visor's panels (vr_visor.cpp): the dark face at the vertex alpha over the view, what is lit on it (the
        // values, the icons, their glow) towards opaque by its brightness.
        float ink = smoothstep(0.08, 0.4, max(rgb.r, max(rgb.g, rgb.b)));
        float a = mix(color.a, 1.0, ink) * InkAlpha;
        return vec4(rgb * a, a); // (premultiplied: drawn with Blend::Premultiplied)
    }
    return vec4(rgb, color.a); // (opaque but for the tips' fading screens over the scene: text3d::queueOverlayScreen)
}
// Mode 5, the wrist gadget's hologram (premultiplied; the vertex colour's alpha: how shown). Params: time, the effect's
// strength k, glitch g, and 1 for the beam. The text: its lit strokes (the texture's brightness) in the vertex colour,
// their cores whitish and a soft halo round them (glow(): Size and the mipmaps as mode 4's), a faint dark haze round
// them (the alpha) so that it reads against a bright wall; with k, scanlines drifting up, a bright band now and then,
// a flicker and a tiny shake; while it glitches, bands torn sideways and the colours split. The beam: the vertex colour
// fading across (uv.x -1..1) and up (uv.y 0 at the gadget's screen, 1 at the text), in slow streaks, scanlines rising
// through it; added (alpha 0).
vec4 hologram()
{
    float t = Params.x, k = Params.y, g = Params.z;
    float flicker = 1.0 - 0.1 * k * hash(vec2(floor(t * 20.0) * 0.618034, 9.0));
    if(Params.w > 0.5)
    {
        float across = max(1.0 - uv.x * uv.x, 0.0);
        float up = clamp(uv.y, 0.0, 1.0);
        float along = smoothstep(0.0, 0.2, up) * mix(1.0, 0.2, up);
        float streaks = 0.7 + 0.3 * sin(uv.x * 13.0 + t * 1.7) * sin(uv.x * 4.0 - t * 1.1);
        float scan = 1.0 - 0.35 * min(k, 1.0) * (0.5 + 0.5 * sin((up * 10.0 - t * 1.5) * 6.2831853));
        return vec4(color.rgb * (color.a * across * across * along * streaks * scan * flicker), 0.0);
    }
    float tick = floor(t * 30.0);
    float seed = fract(tick * 0.618034) * 512.0;
    vec2 at = uv;
    at.y += k * 0.3 / Size.y * sin(t * 7.3) * sin(t * 2.9);
    if(g > 0.0)
    {
        float band = floor(at.y * 12.0 + hash(vec2(seed, 3.0)) * 4.0);
        if(hash(vec2(band, seed)) > 1.0 - 0.6 * g)
            at.x += (hash(vec2(band, seed + 7.0)) - 0.5) * 0.08 * g;
        at.y += (hash(vec2(seed, 11.0)) - 0.5) * 0.02 * g;
    }
    float split = (0.4 * k + 2.0 * g) / Size.x;
    float lum = phosphor(at);
    vec3 rgb = color.rgb * vec3(phosphor(at - vec2(split, 0.0)), lum, phosphor(at + vec2(split, 0.0)));
    rgb = mix(rgb, vec3(1.1 * lum), 0.3 * smoothstep(0.3, 0.9, lum));
    rgb += glow(at, 1.0);
    float haze = lit(at, log2(float(textureSize(Tex, 0).x) / Size.x * 4.0));

    float y = uv.y * Size.y * Size.z;
    float scanFade = clamp(1.0 - (fwidth(y) - 0.25) * 2.5, 0.0, 1.0);
    float scan = 1.0 - 0.4 * min(k, 1.5) * scanFade * (0.5 + 0.5 * cos((y - t * 1.5) * 6.2831853));
    float d = fract(uv.y - t * 0.3) - 0.5;
    float band = 1.0 + 0.4 * k * exp(-d * d * 150.0);
    rgb *= scan * band * flicker * (1.0 - 0.3 * g);
    float a = clamp(haze * 2.0 + lum * 0.4, 0.0, 0.6);
    return vec4(rgb, a) * color.a;
}
void main()
{
#ifdef PARTICLE_WASTE
    atomicAdd(wasteCounts[wasteSlot * 3], 1u);
#endif
#if MODE == 2
    // Derivatives before any discard. Half-resolution has no hardware scene-depth test;
    // reject covered fragments before their retro texture/palette work.
    vec2 duvdx = dFdx(uv), duvdy = dFdy(uv);
#if RETRO
    vec3 dpdx = dFdx(worldPos), dpdy = dFdy(worldPos);
#endif
#ifdef HALFRES
    float halfDistance = texelFetch(SceneDistances, ivec2(gl_FragCoord.xy), 0).r;
    if(halfDistance < viewDepth)
        discard;
#endif
    for(int i = 0; i < PortalCount; ++i)
    {
        float a = dot(PortalEye, PortalPlanes[i].xyz) - PortalPlanes[i].w;
        float b = dot(worldPos, PortalPlanes[i].xyz) - PortalPlanes[i].w;
        if(a <= 0.0 || b >= 0.0)
            continue;
        vec3 c = PortalEye + (worldPos - PortalEye) * (a / (a - b));
        if(all(greaterThanEqual(c, PortalLo[i].xyz - 1.0)) && all(lessThanEqual(c, PortalHi[i].xyz + 1.0)))
            discard;
    }
#endif
#if MODE == 1
    float falloff = clamp(1.0 - dot(uv, uv), 0.0, 1.0);
    if(falloff <= Band.x || falloff > Band.y)
        discard;
    result = vec4(color.rgb, color.a * falloff);
#elif MODE == 2
#if RETRO
#ifdef PARTICLE_RETRO_GRID
    RetroBeginParticle(duvdx, duvdy, dpdx, dpdy);
#else
    RetroBegin(float(RetroSet), vec2(textureSize(Tex, 0)), duvdx, duvdy, dpdx, dpdy, normalize(cross(dpdx, dpdy)));
#endif
#ifdef PARTICLE_PLAIN
    if(Retro > 0 && MinBlocks > 0.0)
    {
        // Small particles keep their texture's shape: the grid no coarser than MinBlocks across their cell (fixed for
        // the particle's life, so it does not crawl as it nears).
        RetroGrid = max(RetroGrid, MinBlocks / max(particleCell, vec2(1e-6)));
#ifndef PARTICLE_RETRO_CENTRE_NEAR
        vec2 w = (abs(duvdx) + abs(duvdy)) * RetroGrid;
        RetroFar = RetroP0.z > 0.0 ? smoothstep(0.5 * RetroP0.z, RetroP0.z, sqrt(w.x * w.y)) : 0.0;
#endif
    }
    if(particlePlain > 0.5)
        Retro = 0;
#endif
    if(Retro > 0)
    {
#ifdef PARTICLE_RETRO_CENTRE_NEAR
        // Selected only when the effective set has these exact values. A settings edit
        // selects the general variant on the next draw, without an atlas rebuild.
        RetroP2.x = 0.0;
        RetroP1.x = 1.0;
        RetroFar = 0.0;
        result = RetroQuantPremul(RetroBlocks(Tex, uv, duvdx, duvdy, false) * color, floor(uv * RetroGrid));
#else
        result = RetroQuantPremul(RetroSample(Tex, uv, duvdx, duvdy, false) * color, floor(uv * RetroGrid));
#endif
    }
    else
        result = texture(Tex, uv) * color;
#else
#ifdef HALFRES
    result = textureGrad(Tex, uv, duvdx, duvdy) * color;
#else
    result = texture(Tex, uv) * color;
#endif
#endif
#elif MODE == 3
    vec4 c = texture(Tex, uv);
    if(c.a < 0.666)
        discard;
    result = vec4(c.rgb * color.rgb, 1.0);
#elif MODE == 4
    result = screen();
#elif MODE == 5
    result = hologram();
#else
    result = color;
#ifdef TUBE_PATTERN
    if(tubeEnd != 0.0)
        result.rgb = cutShade(result.rgb);
    else if(Pattern == 2)
        result.rgb = metalPoleShade();
    else if(Pattern == 3)
        result.rgb = braidShade();
    else if(Pattern == 4)
        result.rgb = hoseShade();
    else if(Pattern == 5 || (Pattern == 0 && Flat != 0))
        result.rgb = chainShade();
    else if(Pattern != 0)
        result.rgb = clamp(result.rgb * tubePattern(worldPos), 0.0, 1.0);
#endif
#endif
#if BLENDED && !defined(PARTICLE_WASTE)
    if(result == vec4(0.0))
        discard;
#endif
#ifdef HALFRES
    // Drawn at half the scene's size (drawParticlesHalf), the size of its distances: with no depth buffer, hidden
    // behind them instead (each texel the nearest of its four pixels).
    {
        if(SoftOn != 0 && soft > 0.0)
        {
            float f = clamp((halfDistance - viewDepth) / soft, 0.0, 1.0);
            result *= f * f * (3.0 - 2.0 * f);
        }
    }
#else
    // Soft: fading out as the opaque scene comes close behind (premultiplied: all four). The distances are half the
    // target's size, each the nearest of its four pixels.
    if(SoftOn != 0 && soft > 0.0)
    {
        ivec2 p = min(ivec2(gl_FragCoord.xy) >> 1, textureSize(SceneDistances, 0) - 1);
        float f = clamp((texelFetch(SceneDistances, p, 0).r - viewDepth) / soft, 0.0, 1.0);
        result *= f * f * (3.0 - 2.0 * f);
    }
#endif
#ifdef PARTICLE_WASTE
    // What it adds over the scene (premultiplied): at most its largest channel.
    float shown = max(max(result.r, result.g), max(result.b, result.a));
    if(shown >= 0.5 / 255.0)
        atomicAdd(wasteCounts[wasteSlot * 3 + 1], 1u);
    if(shown >= WasteFaint)
        atomicAdd(wasteCounts[wasteSlot * 3 + 2], 1u);
#endif
}
