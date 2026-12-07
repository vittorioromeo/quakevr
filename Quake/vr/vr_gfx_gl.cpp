// vr_gfx_gl.cpp -- vr_gfx.hpp on Ironwail's OpenGL renderer: one shader (a program per shade) for the
// module's triangles, framebuffer-backed targets, and Ironwail's 2D functions (Draw_*, glcanvas) pointed
// at a target. The only GL in the module besides the stereo view setup (vr_stereo.cpp), the
// OpenXR graphics binding and the engine's own entity hooks.

#include <stddef.h>
#include "vr_glutil.hpp"
#include "vr_gfx.hpp"
#include "vr_diskcache.hpp"
#include "vr_flatfov_glsl.h"
#include "vr_flatplay.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include "q_version.h"
#include "sys.h"
#include "q_gl.h"
#include "console.h"
#include "wad.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "vr_engine_draw.hpp"
#include "vr_engine_render.hpp"
#include "vr_alloccount.h"
#include "vr_profile.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_particle.hpp"
#include "vr_retro.h"
#include "vr_retro.hpp"
#include "vr_foveated.hpp"
#include "vr_stereo.hpp"
#include "vr_temporal.hpp"
#include "vr_flatlook.hpp"
#include "vr_visor.hpp"
#include "vr_particles.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/String/ToString.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_api_fs.h"
#include "vr_api_client.h"
#include "q_gltypes.h"
#include "vr_api_render.h"

#include "SDL_video.h"


#ifndef GL_TEXTURE_LOD_BIAS
    #define GL_TEXTURE_LOD_BIAS 0x8501
#endif

namespace qvr::gfx
{
namespace
{

constexpr const char* vertexShader = R"(#version 430
#ifndef RETRO
#define RETRO 0
#endif
layout(location = 0) uniform mat4 MVP;
)" QVR_FLATFOV_GFX_GLSL R"(
layout(location = 0) in vec3 Pos;
layout(location = 1) in vec2 UV;
layout(location = 2) in vec4 Color;
layout(location = 3) in float Soft;
out vec2 uv;
out vec4 color;
out float soft;
out float viewDepth;
out vec3 worldPos; // (RETRO: in the scene, MVP the scene's)
void main()
{
    uv = UV;
    color = Color;
    soft = Soft;
    worldPos = Pos;
    gl_Position = MVP * vec4(FlatFovDrawn(Pos), 1.0);
    viewDepth = gl_Position.w; // the distance along the view (a perspective projection's w)
}
)";

// MODE: the Shade, one program each (compiled with "#define MODE n" and BLENDED, programFor): each gets only the
// registers its own shade needs (the screen's glow needs many; a particle's texture read few), no branch on the
// mode. BLENDED (every blend but Opaque): a fragment that adds nothing is discarded (all four zero: with every
// blend it leaves the target as it was), so the blend unit skips its read and write (the transparent part of a
// particle's or decal's quad), and a soft one reads the scene's distances only where it shows. Params: the shade's
// settings (State::params).
//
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
constexpr const char* fragmentShader = R"(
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
)";

// One program per shade and whether it blends without writing depth (programFor): 0 not made yet.
constexpr int shadeCount = static_cast<int>(Shade::Hologram) + 1;
GLuint        programs[shadeCount][2][2]{}; // [shade][blended][retro: Shade::Texture's with retro textures]
bool          programFailed[shadeCount][2][2]{};

[[nodiscard]] GLuint compile(GLenum type, const char* source, const char* name)
{
    VR_GLStep("compile %s %s shader",
              name,
              type == GL_VERTEX_SHADER     ? "vertex"
              : type == GL_FRAGMENT_SHADER ? "fragment"
                                           : "compute");
    const GLuint shader = GL_CreateShaderFunc(type);
    VR_GLShaderSource(shader, 1, &source); // (-glescompat: as ES 3.2 GLSL)
    GL_CompileShaderFunc(shader);
    (void)gfx::compiled(shader, name); // (a failed one still given: its program's link fails)
    return shader;
}

// The particles' quads (ParticleInstance, drawParticles): six vertices each, read from the frame's records (no vertex
// attributes), the same arithmetic as the CPU's quads were made with (vr_particles.cpp, before round 21).
constexpr const char* particleVertexShader = R"(#version 430
layout(location = 0) uniform mat4 MVP;
)" QVR_FLATFOV_GFX_GLSL R"(
layout(location = 5) uniform vec3 Eye;
layout(location = 6) uniform vec3 Right;
layout(location = 7) uniform vec3 Up;
layout(location = 8) uniform int Pull;
layout(location = 10) uniform int Pass;           // ParticlePass: 0 all, 1 the small ones only, 2 the large ones only
layout(location = 11) uniform float PixelScale;   // the scene target's pixels across a unit at distance 1
layout(location = 15) uniform int Reverse;        // drawn in reverse order: the records' count (0: in their order)
#ifdef PARTICLE_TRIM
layout(location = 13) uniform vec4 TrimView; // actual target width, height, atlas width, height
layout(location = 14) uniform vec2 Trim; // enable, world block size (0 plain)
layout(location = 40) uniform vec4 Support[16]; // guarded base-level support in atlas UVs (40-55: 20 and 21 are the fragment shader's Taper and InkAlpha)
#endif
layout(location = 12) uniform float LargePixels;  // large: half across at least this many of them
// Near the eye (vr_particle_near_fade, _near_cull): x fading from this far (units), y nothing nearer; z: none larger
// across than this part of the view's height (vr_particle_max_screen, 0 no cap), shrunk round its centre.
layout(location = 90) uniform vec3 NearFade;
layout(location = 91) uniform vec2 ViewSize;      // the scene's viewport, in PixelScale's pixels
// Flickering ones (flags.w < 0: Particle::flicker): x the flicker's clock (cycles of its slowest wave, wrapped every
// 4096: each wave a whole number of cycles then), y its depth (vr_amb_ember_flicker_depth; 0 off).
layout(location = 99) uniform vec2 Flicker;
#ifdef PARTICLE_WASTE
layout(location = 92) uniform float WasteBig;     // vr_debug_particle_waste_big: big from this part of the view
flat out int wasteSlot;
#endif
struct Particle
{
    vec4 orgHalf;   // org, half size
    vec4 color;     // premultiplied
    vec4 velStreak; // velocity, streak seconds
    vec4 csSoft;    // cos, sin, soft fade, pull
    vec4 uv;        // the cell: u0, v0, u1, v1
    vec4 flags;     // x: flat
};
layout(std430, binding = 0) readonly buffer Particles
{
    Particle particles[];
};
out vec2 uv;
out vec4 color;
out float soft;
out float viewDepth;
out vec3 worldPos;
#ifdef PARTICLE_RETRO_GRID
layout(binding = 0) uniform sampler2D Tex;
flat out vec3 particleGridScale;
#endif
#ifdef PARTICLE_PLAIN
flat out float particlePlain; // 1: its texture read smoothly, never through retro textures (the shore's spray)
flat out vec2 particleCell;   // its cell's size in the atlas (UVs): MinBlocks' blocks across it at least
#endif
// The six corners (two triangles): down left, up left, up right, down left, up right, down right.
const vec2 signs[6] = vec2[6](vec2(-1.0, -1.0), vec2(1.0, -1.0), vec2(1.0, 1.0), vec2(-1.0, -1.0), vec2(1.0, 1.0), vec2(-1.0, 1.0));
void main()
{
    // In reverse order (drawReverseOrder): the last first, the vertices' order the reverse of the records'.
    int index = gl_VertexID / 6;
    if(Reverse > 0)
        index = Reverse - 1 - index;
    Particle p = particles[index];
#ifdef PARTICLE_PLAIN
    particlePlain = p.flags.w;
    particleCell = abs(p.uv.zw - p.uv.xy);
#endif
    int corner = gl_VertexID % 6;
    vec3 org = p.orgHalf.xyz;
    float h = p.orgHalf.w;
    float c = p.csSoft.x, s = p.csSoft.y;
    vec3 pr = p.flags.x != 0.0 ? vec3(1.0, 0.0, 0.0) : Right;
    vec3 pu = p.flags.x != 0.0 ? vec3(0.0, 1.0, 0.0) : Up;
    vec3 r = (pr * c + pu * s) * h;
    vec3 u = (pu * c - pr * s) * h;
    float streak = p.velStreak.w;
    if(streak > 0.0)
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
    float pull = p.csSoft.w;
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
    if(p.flags.w < 0.0 && Flicker.y > 0.0)
    {
        float v = -p.flags.w;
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
#ifdef PARTICLE_WASTE
    {
        float across = PixelScale / max(centre.w, 1e-4);
        bool big = centre.w > 0.0 && 4.0 * length(r) * length(u) * across * across >= WasteBig * ViewSize.x * ViewSize.y;
        wasteSlot = clamp(int(p.flags.z), 0, 31) * 2 + (big ? 1 : 0);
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
#ifdef PARTICLE_RETRO_GRID
    // UV.x follows u, UV.y follows r. Use the dual basis rather than assuming perpendicular
    // axes: this also handles stretched streaks and any non-orthogonal camera basis.
    float area = length(cross(u, r));
    vec2 density = abs(p.uv.zw - p.uv.xy) * vec2(length(r), length(u)) /
        max(2.0 * area, 1e-20) * vec2(textureSize(Tex, 0));
    density = max(density, vec2(1e-4));
    vec2 octave = log2(density) * 8.0 + 0.5;
    bool boundary = any(lessThan(min(fract(octave), 1.0 - fract(octave)), vec2(0.005)));
    particleGridScale = vec3(1.0 / exp2(floor(octave) * 0.125), boundary || area < 1e-12 ? 1.0 : 0.0);
#endif
    vec2 sg = signs[corner];
    vec2 sampleUV = vec2(sg.x > 0.0 ? p.uv.z : p.uv.x, sg.y > 0.0 ? p.uv.w : p.uv.y);
#ifdef PARTICLE_TRIM
    if(Trim.x > 0.0 && p.flags.y >= 0.0)
    {
        vec4 support = Support[clamp(int(p.flags.y), 0, 15)];
        vec4 mid = MVP * vec4(o, 1.0);
        vec4 a = MVP * vec4(u, 0.0), b = MVP * vec4(r, 0.0);
        float variation = abs(a.w) + abs(b.w);
        // Nearly parallel to the image plane; tilted/near-clipped geometry keeps its full quad.
        if(mid.w > 0.0 && variation < mid.w * 0.001 && mid.z - abs(a.z) - abs(b.z) > 0.0)
        {
            vec2 ax = (a.xy * mid.w - mid.xy * a.w) / (mid.w * mid.w) * TrimView.xy * 0.5;
            vec2 bx = (b.xy * mid.w - mid.xy * b.w) / (mid.w * mid.w) * TrimView.xy * 0.5;
            float det = ax.x * bx.y - ax.y * bx.x;
            vec2 range = (p.uv.zw - p.uv.xy) * TrimView.zw * 0.5;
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
#ifdef PARTICLE_RETRO_GRID
                blockTexels = Trim.y / particleGridScale.xy;
                safe = particleGridScale.z == 0.0;
#endif
                // Both block-centre taps can lie up to 1.5 blocks away. Filtering plus
                // helper pixels are included even with hard edges; preserve original UVs/grid.
                vec2 margin = vec2(2.0 + 2.0 * exp2(level)) + 1.5 * blockTexels;
                if(safe && all(lessThanEqual(margin, vec2(15.0))))
                {
                    vec4 bounds = support;
                    vec2 lo = max(p.uv.xy, bounds.xy - margin / TrimView.zw);
                    vec2 hi = min(p.uv.zw, bounds.zw + margin / TrimView.zw);
                    sampleUV = mix(lo, max(lo, hi), sg * 0.5 + 0.5);
                    sg = (sampleUV - p.uv.xy) / (p.uv.zw - p.uv.xy) * 2.0 - 1.0;
                }
            }
        }
    }
#endif
    vec3 pos = o + u * sg.x + r * sg.y;
    uv = sampleUV;
    color = tint;
    soft = p.csSoft.z;
    worldPos = pos;
    gl_Position = MVP * vec4(FlatFovDrawn(pos), 1.0);
    viewDepth = gl_Position.w;
}
)";

glm::vec4 particleSupport[16]{};
glm::vec2 particleAtlasSize{1.f};

// [waste: vr_debug_particle_waste's counting variants][0 plain, 1 reference, 2 plain half, 3/4 general fast full/half,
// 5/6 centre-near full/half, 7-10 trimmed]
GLuint particleProgram[2][11]{};
bool   particleProgramFailed[2][11]{};
GLuint particleWasteBuffer  = 0; // vr_debug_particle_waste's counts (particleWasteSlots x 3), made on its first draw
bool   particleWasteCounted = false; // drawn into since the last readParticleWaste

// drawParticlesHalf's: its target (two, for the eyes' size and the spectator camera's), and the pass blending it into
// the scene.
using HalfTarget = gfx::RenderTarget;
HalfTarget halfTargets[2];
bool       halfTargetFailed          = false; // its framebuffer was incomplete: drawn full size from then on
int        halfTargetNext            = 0;
int        halfTargetsMadeCount      = 0; // (vr_frame_log: made again each frame, they would thrash)
GLuint     halfCompositeProgram      = 0;
bool       halfCompositeFailed       = false;
GLuint     halfDepthCompositeProgram = 0; // the depth-aware blend's (halfDepthCompositeFs)
bool       halfDepthCompositeFailed  = false;
// Its framebuffer: the scene's colour alone (its depth is read), attached at each use (GL reuses a deleted texture's
// name: the scene's targets made again at another size can come back under the same one).
GLuint halfCompositeFbo = 0;
// The colour textures last found complete with it (checked once a texture): two, as single-pass stereo gives each eye
// its own.
GLuint halfCompositeColor[2] = {};
constexpr float halfDepthTolerance = 0.1f; // a texel is at a pixel's distance within this much of it (and 8 units) of the nearest

// drawReverseOrder's (vr_particle_saturate): the particles composited in reverse order ("under": the last drawn,
// on top, first) into a target of their own, the scene's depth and stencil attached, and blended over the scene once.
// Between batches the pixels already opaque are marked in the stencil (bits no one else uses), and the later batches
// (the particles under them) skip them: the same image (compositing is associative), less fill.
// Its colour: one texture for each size (the eyes', the spectator camera's), cleared at each use.
struct UnderColor
{
    GLuint texture = 0;
    int    width = 0, height = 0;
};
za::Array<UnderColor, 2> underColors;
int                      underColorNext = 0;
// Its framebuffers: one for each colour texture and scene depth texture (the eyes', each eye's own with single-pass
// stereo, a teleporter view's, the spectator camera's), attached and checked once, kept while both are, so the views
// taking turns don't attach and check again each time. The stencil's marks are the depth texture's.
struct UnderTarget
{
    GLuint texture    = 0; // the colour (an UnderColor's)
    GLuint fbo        = 0; // the colour and the scene's depth/stencil
    GLuint markFbo    = 0; // the scene's depth/stencil alone (the marking pass reads the colour)
    GLuint depth      = 0; // the depth/stencil texture attached (0: a free slot)
    int    generation = 0; // the stencil value (underStencilBits) of the last draw's marks
};
za::Array<UnderTarget, 6> underTargets;
int                       underTargetNext = 0;
int underTargetsMadeCount                 = 0; // framebuffers attached and checked so far (vr_stereo_targets_test)

void freeUnderTarget(UnderTarget& t)
{
    if (t.fbo)
    {
        GL_DeleteFramebuffersFunc(1, &t.fbo);
        GL_DeleteFramebuffersFunc(1, &t.markFbo);
    }
    t = UnderTarget{};
}
GLuint           underMarkProgram      = 0;
GLuint           underCompositeProgram = 0;
bool             underFailed           = false; // its programs
bool             underWarned           = false; // an incomplete framebuffer said once
constexpr GLuint underStencilBits      = 0x7c;  // the marks' (sky 1, OIT 2: gl_sky.c, gl_rmain.c; 0x80 State::once's)
constexpr int    underStencilShift     = 2;
constexpr int    underGenerations      = 31; // the marks' values, 1..31 (0: cleared)
constexpr GLenum underTextureUnit      = GL_TEXTURE7;

// A full-screen triangle (halfCompositeVs). Marks (the stencil bit) the pixels as opaque as Opaque.
constexpr const char* underMarkFs = R"(#version 430
layout(binding = 7) uniform sampler2D Under;
layout(location = 0) uniform float Opaque;
void main()
{
    if(texelFetch(Under, ivec2(gl_FragCoord.xy), 0).a < Opaque)
        discard;
}
)";
// The particles composited (premultiplied, with their coverage in alpha) over the scene.
constexpr const char* underCompositeFs = R"(#version 430
layout(binding = 7) uniform sampler2D Under;
out vec4 result;
void main()
{
    result = texelFetch(Under, ivec2(gl_FragCoord.xy), 0);
    if(result == vec4(0.0))
        discard;
}
)";

constexpr const char* halfCompositeVs = R"(#version 430
void main()
{
    vec2 v = vec2(gl_VertexID & 1, gl_VertexID >> 1);
    gl_Position = vec4(v * 4.0 - 1.0, 0.0, 1.0);
}
)";
// Premultiplied: over the scene as the particles themselves would have been. Each texel is the scene's pixels 2x, 2y
// .. 2x + 1, 2y + 1 (the scene's viewport halved).
constexpr const char* halfCompositeFs = R"(#version 430
layout(binding = 0) uniform sampler2D Half;
layout(location = 0) uniform vec2 Scale;
layout(location = 1) uniform vec4 Drawn; // the drawn part's texels' centres in Half's uv (lo xy, hi xy): as clamp-to-edge
out vec4 result;
void main()
{
    result = texture(Half, clamp(gl_FragCoord.xy * Scale, Drawn.xy, Drawn.zw));
    if(result == vec4(0.0))
        discard;
}
)";
// The same, depth-aware (a bilateral blend): a half-size texel holds the particles in
// front of the nearest of its four pixels (their distances, SceneDistances); a pixel blends the four texels round it
// by their bilinear weights, each only if its distance is the pixel's own (the scene's full-size depth), within 10% and
// 8 units of the nearest one's. On one surface: all four, as before. Where a crate's edge crosses a texel, the pixels
// of the wall behind take the wall's texels beside them (not the crate's, whose particles stop at the crate), and the
// crate's pixels the crate's (no smoke or fire in front of the wall bled onto the crate's edge: no halo). Drawn into
// the scene's colour alone (halfCompositeFbo): its depth is read.
constexpr const char* halfDepthCompositeFs = R"(#version 430
layout(binding = 0) uniform sampler2D Half;
layout(binding = 1) uniform sampler2D Distances; // half the size: the nearest of each texel's four pixels
layout(binding = 2) uniform sampler2D Depth;     // the scene's, full size
layout(location = 1) uniform vec4 Proj; // clip z = x * w + y; z 1: depth is clip z (reversed Z), 0: (clip z + 1) / 2; w: tolerance
layout(location = 2) uniform int Show;   // vr_particle_halfres_upsample 2: the pixels taking a texel by its distance in green
layout(location = 3) uniform vec2 HalfLast; // the drawn part's last texel (Half's whole but under dynamic resolution)
out vec4 result;
void main()
{
    vec2 t = gl_FragCoord.xy * 0.5 - 0.5; // in the half texels' centres
    ivec2 b = ivec2(floor(t));
    vec2 f = t - vec2(b);
    ivec2 last = ivec2(HalfLast);
    ivec2 q0 = clamp(b, ivec2(0), last), q1 = clamp(b + ivec2(1, 0), ivec2(0), last);
    ivec2 q2 = clamp(b + ivec2(0, 1), ivec2(0), last), q3 = clamp(b + ivec2(1, 1), ivec2(0), last);
    vec4 c0 = texelFetch(Half, q0, 0), c1 = texelFetch(Half, q1, 0), c2 = texelFetch(Half, q2, 0), c3 = texelFetch(Half, q3, 0);
    if(c0 + c1 + c2 + c3 == vec4(0.0))
        discard; // (no particles here: the depth not read)
    float z = texelFetch(Depth, ivec2(gl_FragCoord.xy), 0).r;
    float d = Proj.y / ((Proj.z > 0.5 ? z : z * 2.0 - 1.0) - Proj.x);
    vec4 e = abs(vec4(texelFetch(Distances, q0, 0).r, texelFetch(Distances, q1, 0).r, texelFetch(Distances, q2, 0).r,
                      texelFetch(Distances, q3, 0).r) - d);
    // The texels at the pixel's distance (within the tolerance of the nearest one), blended by their bilinear weights:
    // all four where the scene is one surface; across an edge, the side the pixel is on.
    float m = min(min(e.x, e.y), min(e.z, e.w));
    vec4 bilinear = vec4((1.0 - f.x) * (1.0 - f.y), f.x * (1.0 - f.y), (1.0 - f.x) * f.y, f.x * f.y);
    vec4 w = bilinear * vec4(lessThanEqual(e, vec4(m + Proj.w * d + 8.0)));
    float total = w.x + w.y + w.z + w.w;
    if(!(total > 0.0)) // (no distance to compare: the sky's, infinitely far)
    {
        w = bilinear;
        total = 1.0;
    }
    result = (c0 * w.x + c1 * w.y + c2 * w.z + c3 * w.w) / total;
    if(Show != 0 && min(min(w.x, w.y), min(w.z, w.w)) == 0.0)
        result = vec4(0.0, 1.0, 0.0, 1.0);
    if(result == vec4(0.0))
        discard;
}
)";

// The fragment shader for a shade, blended or not, with retro textures or not (Shade::Texture).
[[nodiscard]] za::String fragmentFor(int shade, bool blended, bool retro)
{
    za::String f = "#version 430\n#define MODE " + za::toString(shade) + "\n#define BLENDED " + (blended ? "1" : "0") +
                   "\n#define RETRO " + (retro ? "1" : "0") + "\n";
    if (retro)
    {
        f += QVR_RETRO_GLSL(QS_STRINGIFY(QVR_RETRO_LUT_UNIT_GFX));
    }
    return f + fragmentShader;
}

// The tube (TubeRing, drawTube): six vertices a quad, `Sides` quads round each pair of consecutive rings, read from the
// frame's records (no vertex attributes), lit per vertex.
constexpr const char* tubeVertexShader = R"(#version 430
layout(location = 0) uniform mat4 MVP;
)" QVR_FLATFOV_GFX_GLSL R"(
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
)";

GLuint tubeProgram       = 0;
bool   tubeProgramFailed = false;
bool   tubeFirstDrawn    = false; // (prepareTube: drawn once in the load; developer 1 prints the first draw's time)
bool   tubeWarming       = false;

// The tube's program, compiled at its first use (prepareTube: in the map's load). False if it failed.
bool ensureTubeProgram()
{
    if (!tubeProgram && !tubeProgramFailed)
    {
        const double     start    = Sys_DoubleTime();
        const za::String fragment = "#version 430\n#define MODE " + za::toString(static_cast<int>(Shade::Color)) +
                                    "\n#define BLENDED 0\n#define RETRO 0\n#define TUBE_PATTERN 1\n" + fragmentShader;
        tubeProgram               = glProgram(tubeVertexShader, fragment.cStr(), "vr tube");
        tubeProgramFailed         = !tubeProgram;
        gfx::ownDeferred(tubeProgram, &tubeProgramFailed);
        Con_DPrintf("VR: tube: program made in %.2f ms\n", (Sys_DoubleTime() - start) * 1000.0);
    }
    return tubeProgram != 0;
}

// The bent mesh (BentDraw, drawBent): gl_VertexID's copy and mesh vertex; the curve's sample at its arc length by a
// binary search (the samples' pos.w), interpolated, extrapolated along the end segments past the ends.
constexpr const char* bentVertexShader = R"(#version 430
layout(location = 0) uniform mat4 MVP;
layout(location = 1) uniform vec3 Eye;
layout(location = 2) uniform vec4 Counts; // the mesh's first vec4, its vertices, the curve's first vec4, its samples (whole)
layout(location = 3) uniform vec2 Along;   // period, scale
layout(std430, binding = 0) readonly buffer Data
{
    vec4 data[];
};
out vec2 uv;
out vec3 fromEye;
void main()
{
    ivec4 n = ivec4(Counts + 0.5);
    int copy = gl_VertexID / n.y;
    int k = n.x + 2 * (gl_VertexID % n.y);
    vec4 mp = data[k];
    float s = (float(copy) * Along.x + mp.x) * Along.y;
    int lo = 0, hi = n.w - 1; // the segment lo .. lo + 1 holding s
    while(hi - lo > 1)
    {
        int mid = (lo + hi) / 2;
        if(data[n.z + 3 * mid].w <= s)
            lo = mid;
        else
            hi = mid;
    }
    int a = n.z + 3 * lo, b = a + 3;
    float t = (s - data[a].w) / max(data[b].w - data[a].w, 1e-4);
    float tc = clamp(t, 0.0, 1.0);
    vec3 side = normalize(mix(data[a + 1].xyz, data[b + 1].xyz, tc));
    vec3 up = normalize(mix(data[a + 2].xyz, data[b + 2].xyz, tc));
    vec3 pos = mix(data[a].xyz, data[b].xyz, t) + (side * mp.y + up * mp.z) * Along.y;
    uv = data[k + 1].xy;
    fromEye = pos - Eye;
    gl_Position = MVP * vec4(pos, 1.0);
}
)";

// As the alias models' (gl_shaders.h): an ALPHABRIGHT skin's lit texels (alpha 1) times the light, its fullbright ones
// (alpha 0) as they are, a fullbright texture added; clamped to the scene's brightest (vr_tonemap), fogged.
constexpr const char* bentFragmentShader = R"(#version 430
layout(location = 4) uniform vec3 Light;
layout(location = 5) uniform vec4 Fog; // rgb, density (the frame's)
layout(location = 6) uniform float Tone;
layout(location = 7) uniform int HasFullbright;
layout(binding = 0) uniform sampler2D Skin;
layout(binding = 1) uniform sampler2D Fullbright;
in vec2 uv;
in vec3 fromEye;
out vec4 result;
void main()
{
    vec4 c = texture(Skin, uv);
    vec3 rgb = mix(c.rgb, c.rgb * Light, c.a);
    if(HasFullbright != 0)
        rgb += texture(Fullbright, uv).rgb;
    rgb = clamp(rgb, vec3(0.0), vec3(Tone));
    float fog = clamp(exp2(-abs(Fog.w) * dot(fromEye, fromEye)), 0.0, 1.0);
    result = vec4(mix(Fog.rgb, rgb, fog), 1.0);
}
)";

GLuint bentProgram       = 0;
bool   bentProgramFailed = false;

// The program for a shade; blended: a blend other than Opaque, writing no depth (zero fragments discarded). 0 if it
// does not build.
GLuint programFor(Shade shade, bool blended, bool retro)
{
    const int s = static_cast<int>(shade);
    retro       = retro && shade == Shade::Texture;
    GLuint& p   = programs[s][blended][retro];
    if (p || programFailed[s][blended][retro])
    {
        return p;
    }
    p = glProgram(vertexShader, fragmentFor(s, blended, retro).cStr(), retro ? "vr triangles (retro)" : "vr triangles");
    programFailed[s][blended][retro] = !p;
    gfx::ownDeferred(p, &programFailed[s][blended][retro]);
    return p;
}

// State::prevFromNow's: the same triangles again into the eye's motion target alone (temporal::beginOwnMotion), their
// texels as the scene's models write them (QVR_TEMPORAL_WRITE, vr_glsl.h; its block QVR_TEMPORAL_BLOCK's, binding 7).
#define QVR_OWN_MOTION_BLOCK \
    "layout(std140, binding = 7) uniform TemporalBlock { mat4 PrevViewProj; vec4 TemporalJitter; vec4 TemporalSize; };\n"
constexpr const char* ownMotionVs =
    "#version 430\n"
    "layout(location = 0) in vec3 Pos;\n"
    "layout(location = 0) uniform mat4 MVP;\n"
    "layout(location = 1) uniform mat4 PrevFromNow;\n" QVR_OWN_MOTION_BLOCK
    "layout(location = 0) out vec4 PrevClip;\n"
    "void main()\n"
    "{\n"
    "    gl_Position = MVP * vec4(Pos, 1.0);\n"
    "    PrevClip = PrevViewProj * (PrevFromNow * vec4(Pos, 1.0));\n"
    "}\n";
constexpr const char* ownMotionFs      = "#version 430\n" QVR_OWN_MOTION_BLOCK
                                         "layout(location = 0) in vec4 PrevClip;\n"
                                         "layout(location = 1) out vec4 Motion;\n"
                                         "void main()\n"
                                         "{\n"
                                         "    Motion = vec4(PrevClip.xy / PrevClip.w * 0.5 + 0.5 - (gl_FragCoord.xy * TemporalSize.xy - "
                                         "TemporalJitter.xy), gl_FragCoord.z, TemporalJitter.z);\n"
                                         "}\n";
GLuint                ownMotionProgram = 0;     // seat-shared: a GL program
bool                  ownMotionFailed  = false; // seat-shared: a GL program's build result

// (also at start-up, precompilePrograms: made at its first draw it was a link in play, ROUND26 "allyx")
void ensureOwnMotionProgram()
{
    if (!ownMotionProgram && !ownMotionFailed)
    {
        ownMotionProgram = glProgram(ownMotionVs, ownMotionFs, "vr triangles' own motion");
        ownMotionFailed  = !ownMotionProgram;
        gfx::ownDeferred(ownMotionProgram, &ownMotionFailed);
    }
}

// After a draw with State::prevFromNow: its vertices again, writing their own motion where they were drawn (the same
// depth: the engine's test, pulled a little towards the eye so the second program's rounding never loses a pixel).
void drawOwnMotion(za::SizeT count, const glm::mat4& mvp, const State& state)
{
    if (!state.prevFromNow || !ownMotionWritten(state) || !temporal::beginOwnMotion())
    {
        return;
    }
    GL_UseProgram(ownMotionProgram);
    GL_SetState(GLS_CULL_NONE | GLS_ATTRIBS(1) | GLS_BLEND_OPAQUE | GLS_NO_ZWRITE);
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    GL_UniformMatrix4fvFunc(1, 1, GL_FALSE, &(*state.prevFromNow)[0][0]);
    const float toward = gl_clipcontrol_able ? 1.f : -1.f; // (reversed Z: nearer is larger)
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(toward, toward * 4.f);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(count));
    glPolygonOffset(0.f, 0.f);
    glDisable(GL_POLYGON_OFFSET_FILL);
    temporal::endOwnMotion();
}

// Retro textures' block and palette table for a draw with set `set` (0: none).
void bindRetro(int set)
{
    if (set > 0)
    {
        retro::bindForDraw(QVR_RETRO_LUT_UNIT_GFX);
        GL_Uniform1iFunc(9, set);
    }
}

// begin2D() / end2D().
struct Saved2D
{
    bool       active{false};
    glcanvas_t canvas{};
    GLuint     mipmapped{0}; // the target's texture, if its mipmaps are to be rebuilt
};
Saved2D saved2D;
GLuint  canvasMipmapped = 0; // the panel canvas's texture between beginCanvas and endCanvas, when it has mipmaps

// Where the engine draws its 2D pass: the post-processing composite, or the window. Set rather than
// read back: glGet* makes the CPU wait for the driver (about half a millisecond a call with a
// threaded driver).
void bindWindow()
{
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, GL_NeedsPostprocess() ? framebufs.composite.fbo : 0);
    glViewport(glx, gly, glwidth, glheight);
}

// By name; looked up by a const char* without making a za::String of it (a transparent hash).
struct NameHash
{
    using is_transparent = void;
    [[nodiscard]] za::U64 operator()(za::StringView s) const
    {
        return ankerl::unordered_dense::hash<za::StringView>{}(s);
    }
};
struct NameEqual
{
    using is_transparent = void;
    [[nodiscard]] bool operator()(za::StringView a, za::StringView b) const
    {
        return a == b;
    }
};
ankerl::unordered_dense::map<za::String, qpic_t*, NameHash, NameEqual> pics;

[[nodiscard]] qpic_t* picNamed(const char* name)
{
    const auto it = pics.find(za::StringView{name});
    if (it != pics.end())
    {
        return it->second;
    }
    qpic_t* p = Draw_PicFromWad(name);
    pics.emplace(name, p);
    return p;
}

GLuint copyFbo = 0;

// glBlendFuncSeparate (GL 1.4), which Ironwail does not load.
using BlendFuncSeparateFn             = void(APIENTRY*)(GLenum, GLenum, GLenum, GLenum);
BlendFuncSeparateFn blendFuncSeparate = nullptr;

} // namespace

void onGameDirChanged()
{
    pics.clear();
}

unsigned glProgram(const char* vertex, const char* fragment, const char* name)
{
    const GLuint vs = compile(GL_VERTEX_SHADER, vertex, name);
    // (OpenGL ES links no graphics program without a fragment shader: an empty one there; gl_shaders.c the same)
    const char* const fsSource = fragment                         ? fragment
                                 : VR_GLESForm(VR_GLES_FORM_GLSL) ? "#version 430\nvoid main() {}\n"
                                                                  : nullptr;
    const GLuint      fs       = fsSource ? compile(GL_FRAGMENT_SHADER, fsSource, name) : 0;
    return gfx::linkProgram(vs, fs, name);
}

namespace
{

// The program and state for `state`, its uniforms and textures set; false if there is no program.
// The bound program's model FOV uniforms (QVR_FLATFOV_GFX_GLSL); outside flatscreen play they stay as linked, all zero.
void flatFovUniforms(bool on)
{
    if (!flatplay::active())
    {
        return;
    }
    const flatplay::ModelFov f = flatplay::modelFov();
    GL_Uniform3fFunc(94, f.eye.x, f.eye.y, f.eye.z);
    GL_Uniform3fFunc(95, f.axis.x, f.axis.y, f.axis.z);
    GL_Uniform3fFunc(96, on ? f.numbers.x : 0.f, f.numbers.y, f.numbers.z);
}

[[nodiscard]] bool beginDraw(const glm::mat4& mvp, const State& state, Texture texture)
{
    const bool   retro   = state.retro > 0 && state.shade == Shade::Texture;
    const GLuint program = programFor(state.shade, state.blend != Blend::Opaque && !state.depthWrite, retro);
    if (!program)
    {
        return false;
    }

    unsigned flags = GLS_CULL_NONE | GLS_ATTRIBS(4);
    flags |= state.blend == Blend::Opaque ? GLS_BLEND_OPAQUE : GLS_BLEND_ALPHA;
    if (!state.depthTest)
    {
        flags |= GLS_NO_ZTEST;
    }
    if (!state.depthWrite)
    {
        flags |= GLS_NO_ZWRITE;
    }

    GL_UseProgram(program);
    flatFovUniforms(state.flatModelFov);
    GL_SetState(flags);
    if (state.blend == Blend::Premultiplied)
    {
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    }
    else if (state.blend == Blend::Modulate)
    {
        glBlendFunc(GL_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA);
    }
    else if (state.blend == Blend::Additive)
    {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    }
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    if (state.shade == Shade::Screen || state.shade == Shade::Hologram)
    {
        GL_Uniform4fFunc(2, state.params.x, state.params.y, state.params.z, state.params.w);
        GL_Uniform3fFunc(3, state.screen.x, state.screen.y, state.screen.z);
        GL_Uniform1fFunc(16, state.trueColor ? 1.f : 0.f);
    }
    if (state.shade == Shade::Screen)
    {
        GL_Uniform4fFunc(18, state.frame.x, state.frame.y, state.frame.z, state.frame.w);
        GL_Uniform4fFunc(19, state.glass.x, state.glass.y, state.glass.z, state.glass.w);
        GL_Uniform1fFunc(20, state.taper);
        GL_Uniform1fFunc(21, state.inkAlpha);
        GL_Uniform1fFunc(22, state.lodBias);
    }
    GL_Uniform1iFunc(4, state.sceneDistances ? 1 : 0);
    if (state.shade == Shade::SoftEdge)
    {
        GL_Uniform2fFunc(17, -1.f, 2.f); // (every falloff: State::once's bands narrow it)
    }
    if (retro)
    {
        bindRetro(state.retro);
    }
    if (texture)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, texture);
    }
    if (state.sceneDistances)
    {
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, state.sceneDistances);
    }
    return true;
}

// State::once's: the stencil bit marking the pixels drawn (no one else's: sky 1, OIT 2, the particles' reverse-order
// marks 0x7c), and the bands of Shade::SoftEdge's falloff drawn one after another, the strongest first.
constexpr GLuint onceStencilBit = 0x80;
constexpr int    onceBands      = 4;

// `count` vertices from `buffer` at `offset`, then the blend put back as GLS_BLEND_ALPHA expects it. State::once: each
// pixel drawn by one of them only (in bands, strongest first), then the marks cleared by the same vertices again.
void drawVertices(GLuint buffer, const GLbyte* offset, za::SizeT count, const State& state)
{
    GL_BindBuffer(GL_ARRAY_BUFFER, buffer);
    GL_VertexAttribPointerFunc(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), offset + offsetof(Vertex, pos));
    // NOLINTNEXTLINE(clang-analyzer-core.NullPointerArithm): a buffer offset (GL's pointer-typed offsets into the bound VBO)
    GL_VertexAttribPointerFunc(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), offset + offsetof(Vertex, uv));
    GL_VertexAttribPointerFunc(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), offset + offsetof(Vertex, color));
    GL_VertexAttribPointerFunc(3, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), offset + offsetof(Vertex, soft));
    if (state.once)
    {
        glEnable(GL_STENCIL_TEST);
        glStencilMask(onceStencilBit);
        glStencilFunc(GL_NOTEQUAL, onceStencilBit, onceStencilBit);
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
        const int bands = state.shade == Shade::SoftEdge ? onceBands : 1;
        for (int b = 0; b < bands; b++)
        {
            if (bands > 1)
            {
                const float hi = b == 0 ? 2.f : 1.f - static_cast<float>(b) / static_cast<float>(bands);
                const float lo = b + 1 < bands ? 1.f - static_cast<float>(b + 1) / static_cast<float>(bands) : -1.f;
                GL_Uniform2fFunc(17, lo, hi);
            }
            glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(count));
        }
        // The marks cleared (the same fragments: the same depth test, nothing else drawn).
        if (bands > 1)
        {
            GL_Uniform2fFunc(17, -1.f, 2.f);
        }
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
        glStencilFunc(GL_ALWAYS, 0, onceStencilBit);
        glStencilOp(GL_KEEP, GL_KEEP, GL_ZERO);
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(count));
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glStencilMask(~0u);
        glStencilFunc(GL_ALWAYS, 0, ~0u);
        glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
        glDisable(GL_STENCIL_TEST);
    }
    else
    {
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(count));
    }
    GL_BindBuffer(GL_ARRAY_BUFFER, 0);

    if (state.blend == Blend::Premultiplied || state.blend == Blend::Modulate || state.blend == Blend::Additive)
    {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // what GLS_BLEND_ALPHA expects
    }
}

} // namespace

bool ownMotionWritten(const State& state)
{
    if (state.blend != Blend::Opaque || !state.depthWrite || flatplay::active())
    {
        return false;
    }
    ensureOwnMotionProgram();
    return ownMotionProgram && temporal::ownMotionReady();
}

void draw(za::Span<const Vertex> triangles, const glm::mat4& mvp, const State& state, Texture texture)
{
    if (triangles.empty() || !beginDraw(mvp, state, texture))
    {
        return;
    }
    // Into the frame's upload buffer, like Ironwail's own dynamic geometry.
    GLuint  buf = 0;
    GLbyte* ofs = nullptr;
    GL_Upload(GL_ARRAY_BUFFER, triangles.data(), triangles.sizeBytes(), &buf, &ofs);
    drawVertices(buf, ofs, triangles.size(), state);
    drawOwnMotion(triangles.size(), mvp, state); // (State::prevFromNow; the vertex pointers as drawVertices set them)
}

void upload(StaticTriangles& t, za::Span<const Vertex> triangles)
{
    t.count = triangles.size();
    t.uploads++;
    t.uploadedBytes += triangles.sizeBytes();
    if (triangles.empty())
    {
        return;
    }
    if (!t.buffer || triangles.sizeBytes() > t.capacity)
    {
        if (t.buffer)
        {
            GL_DeleteBuffer(t.buffer);
        }
        t.capacity = triangles.sizeBytes() + triangles.sizeBytes() / 2; // room to grow
        t.buffer   = GL_CreateBuffer(GL_ARRAY_BUFFER, GL_DYNAMIC_DRAW, "vr static triangles", t.capacity, nullptr);
    }
    else
    {
        // Orphaned: the frames still drawing from its old contents keep them, the driver gives it new storage.
        GL_BindBuffer(GL_ARRAY_BUFFER, t.buffer);
        GL_BufferDataFunc(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(t.capacity), nullptr, GL_DYNAMIC_DRAW);
    }
    GL_BindBuffer(GL_ARRAY_BUFFER, t.buffer);
    GL_BufferSubDataFunc(GL_ARRAY_BUFFER, 0, static_cast<GLsizeiptr>(triangles.sizeBytes()), triangles.data());
    GL_BindBuffer(GL_ARRAY_BUFFER, 0);
}

void update(StaticTriangles& t, za::Span<const Vertex> triangles, za::SizeT first, za::SizeT count)
{
    if (!t.buffer || triangles.sizeBytes() > t.capacity)
    {
        upload(t, triangles);
        return;
    }
    t.count = triangles.size();
    if (count == 0)
    {
        return;
    }
    t.uploads++;
    t.uploadedBytes += static_cast<long long>(count * sizeof(Vertex));
    GL_BindBuffer(GL_ARRAY_BUFFER, t.buffer);
    GL_BufferSubDataFunc(GL_ARRAY_BUFFER,
                         static_cast<GLintptr>(first * sizeof(Vertex)),
                         static_cast<GLsizeiptr>(count * sizeof(Vertex)),
                         triangles.data() + first);
    GL_BindBuffer(GL_ARRAY_BUFFER, 0);
}

void draw(const StaticTriangles& t, const glm::mat4& mvp, const State& state, Texture texture)
{
    if (!t.buffer || t.count == 0 || !beginDraw(mvp, state, texture))
    {
        return;
    }
    drawVertices(t.buffer, nullptr, t.count, state);
}

void upload(StorageBuffer& b, const void* data, za::SizeT bytes)
{
    b.size = bytes;
    if (bytes == 0)
    {
        return;
    }
    if (!b.buffer || bytes > b.capacity)
    {
        if (b.buffer)
        {
            GL_DeleteBuffer(b.buffer);
        }
        b.capacity = bytes + bytes / 2; // room to grow
        b.buffer   = GL_CreateBuffer(GL_SHADER_STORAGE_BUFFER, GL_DYNAMIC_DRAW, "vr storage", b.capacity, nullptr);
    }
    else
    {
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, b.buffer);
        GL_BufferDataFunc(GL_SHADER_STORAGE_BUFFER, static_cast<GLsizeiptr>(b.capacity), nullptr, GL_DYNAMIC_DRAW);
    }
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, b.buffer);
    GL_BufferSubDataFunc(GL_SHADER_STORAGE_BUFFER, 0, static_cast<GLsizeiptr>(bytes), data);
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

void update(StorageBuffer& b, const void* data, za::SizeT offset, za::SizeT bytes)
{
    if (!b.buffer || bytes == 0 || offset + bytes > b.size)
    {
        return;
    }
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, b.buffer);
    GL_BufferSubDataFunc(GL_SHADER_STORAGE_BUFFER, static_cast<GLintptr>(offset), static_cast<GLsizeiptr>(bytes), data);
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

void bindStorage(unsigned binding, const StorageBuffer& b)
{
    if (b.buffer && b.size > 0)
    {
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, binding, b.buffer, 0, static_cast<GLsizeiptr>(b.size));
    }
}

void bindTexture(unsigned unit, Texture texture)
{
    GL_BindNative(GL_TEXTURE0 + unit, GL_TEXTURE_2D, texture);
}

void particleSupportBounds(za::Span<const glm::vec4> bounds, int width, int height)
{
    particleAtlasSize = {static_cast<float>(width), static_cast<float>(height)};
    for (za::SizeT i = 0; i < bounds.size() && i < 16; i++)
        particleSupport[i] = bounds[i];
}

namespace
{
// vr_debug_glstate: a batch drawn from an upload of an earlier frame (GL_Upload's space is the frame's own: two frames
// later its buffer holds other data, drawn as garbage; a once-a-frame cache keyed by host_framecount, drawn again by
// a frame of SCR_ModalMessage's, did). Printed once a frame.
unsigned staleUploadPrinted = 0;

void checkUploadFrame(const char* what, unsigned serial)
{
    if (vr_debug_glstate.value != 0.f && serial != gl_frameres_serial && staleUploadPrinted != gl_frameres_serial)
    {
        staleUploadPrinted = gl_frameres_serial;
        Con_Printf("glstate: %s drawn from an earlier frame's upload (frame %u, now %u)\n", what, serial, gl_frameres_serial);
    }
}

} // namespace

ParticleBatch uploadParticles(za::Span<const ParticleInstance> particles, bool trim)
{
    if (particles.empty())
    {
        return {};
    }
    GLuint  buf = 0;
    GLbyte* ofs = nullptr;
    GL_Upload(GL_SHADER_STORAGE_BUFFER, particles.data(), particles.sizeBytes(), &buf, &ofs);
    return {buf, reinterpret_cast<za::SizeT>(ofs), particles.size(), trim, gl_frameres_serial};
}

bool readParticleWaste(za::Span<za::U32> counts)
{
    if (!particleWasteBuffer || !particleWasteCounted || counts.size() < static_cast<za::SizeT>(particleWasteSlots * 3))
    {
        return false;
    }
    const auto bytes = static_cast<GLsizeiptr>(particleWasteSlots * 3 * sizeof(za::U32));
    GL_MemoryBarrierFunc(GL_BUFFER_UPDATE_BARRIER_BIT);
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, particleWasteBuffer);
    if (!gfx::readBuffer(GL_SHADER_STORAGE_BUFFER, 0, bytes, counts.data()))
    {
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
        return false;
    }
    const za::Vector<za::U32> zero(static_cast<za::SizeT>(particleWasteSlots * 3), 0u);
    GL_BufferSubDataFunc(GL_SHADER_STORAGE_BUFFER, 0, bytes, zero.data());
    particleWasteCounted = false;
    return true;
}

namespace
{

// Lazy, bounded variants: reference, general fast and centre-near fast retro, plus nonretro full/half.
[[nodiscard]] GLuint particleProgramFor(int which)
{
    const int     variant  = which;
    constexpr int base[11] = {0, 1, 2, 3, 4, 5, 6, 0, 2, 5, 6};
    which                  = base[variant];
    const int waste        = vr_debug_particle_waste.value != 0.f ? 1 : 0;
    GLuint&   program      = particleProgram[waste][variant];
    if (!program && !particleProgramFailed[waste][variant])
    {
        za::String fs = fragmentFor(static_cast<int>(Shade::Texture), true, which == 1 || which >= 3);
        za::String vs = particleVertexShader;
        if (variant >= 7)
            vs.insert(vs.find('\n') + 1, "#define PARTICLE_TRIM 1\n");
        if (waste)
        {
            fs.insert(fs.find('\n') + 1, "#define PARTICLE_WASTE 1\n");
            vs.insert(vs.find('\n') + 1, "#define PARTICLE_WASTE 1\n");
        }
        if (which == 1 || which >= 3) // (retro: a particle may skip it, flags.w)
        {
            fs.insert(fs.find('\n') + 1, "#define PARTICLE_PLAIN 1\n");
            vs.insert(vs.find('\n') + 1, "#define PARTICLE_PLAIN 1\n");
        }
        if (which >= 3)
        {
            fs.insert(fs.find('\n') + 1, "#define PARTICLE_RETRO_GRID 1\n");
            vs.insert(vs.find('\n') + 1, "#define PARTICLE_RETRO_GRID 1\n");
        }
        if (which >= 5)
        {
            fs.insert(fs.find('\n') + 1, "#define PARTICLE_RETRO_CENTRE_NEAR 1\n");
        }
        if (which == 2 || which == 4 || which == 6)
        {
            fs.insert(fs.find('\n') + 1, "#define HALFRES 1\n");
        }
        program                               = glProgram(vs.cStr(),
                                                          fs.cStr(),
                                                          which == 0   ? "vr particles"
                                                          : which == 1 ? "vr particles (retro reference)"
                                                          : which == 2 ? "vr particles (half size)"
                                                          : which == 3 ? "vr particles (retro fast)"
                                                          : which == 4 ? "vr particles (retro fast half size)"
                                                          : which == 5 ? "vr particles (retro centre near)"
                                                                       : "vr particles (retro centre near half size)");
        particleProgramFailed[waste][variant] = !program;
        gfx::ownDeferred(program, &particleProgramFailed[waste][variant]);
    }
    return program;
}

// vr_particle_saturate: the batch drawn with `program` (set up, its state `stateMask`) in reverse order into an
// UnderTarget and blended over the scene's target, which is what is bound (R_SetupGL's: VR_DrawSceneTranslucent, after
// the translucent pass; one sample). False, with nothing drawn or changed, when it cannot be. No glGet (each waits for
// the driver's thread): the stencil is left as the others expect it (they set what they use; R_Clear its mask).
[[nodiscard]] bool drawReverseOrder(const ParticleBatch& batch, GLuint program, unsigned stateMask)
{
    unsigned     color = 0, depth = 0;
    int          samples  = 0, viewport[4];
    const GLuint sceneFbo = VR_SceneTarget(&color, &depth, &samples, viewport);
    const int    width = vid.width, height = vid.height; // the scene's targets' size (GL_CreateFBOAttachment)
    if (sceneFbo == 0 || samples > 1 || depth == 0 || width <= 0 || height <= 0 || underFailed)
    {
        return false;
    }
    if (!underMarkProgram)
    {
        underMarkProgram = glProgram(halfCompositeVs, underMarkFs, "vr particles (reverse order, opaque marked)");
        underCompositeProgram = glProgram(halfCompositeVs, underCompositeFs, "vr particles (reverse order, blended in)");
        underFailed = !underMarkProgram || !underCompositeProgram;
        if (underFailed)
        {
            return false;
        }
    }

    // Its colour: the scene's size.
    UnderColor* colour = nullptr;
    for (UnderColor& c : underColors)
    {
        if (c.texture && c.width == width && c.height == height)
        {
            colour = &c;
        }
    }
    if (!colour)
    {
        colour = &underColors[underColorNext];
        underColorNext ^= 1;
        if (colour->texture)
        {
            const GLuint old = colour->texture;
            colour->texture  = 0;
            GL_DeleteNativeTexture(old); // (its framebuffers with it: VR_NativeTextureDeleted)
        }
        glGenTextures(1, &colour->texture);
        GL_BindNative(underTextureUnit, GL_TEXTURE_2D, colour->texture);
        GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, GL_RGBA16F, width, height);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
        GL_ObjectLabelFunc(GL_TEXTURE, colour->texture, -1, "vr particles (reverse order)"); // (vr_vram_report)
        colour->width  = width;
        colour->height = height;
    }

    // Its framebuffer: that colour with the scene's depth/stencil (made and checked once for the pair).
    UnderTarget* target = nullptr;
    for (UnderTarget& t : underTargets)
    {
        if (t.depth == depth && t.texture == colour->texture)
        {
            target = &t;
        }
    }
    if (!target)
    {
        target          = &underTargets[static_cast<za::SizeT>(underTargetNext)];
        underTargetNext = (underTargetNext + 1) % static_cast<int>(underTargets.size());
        freeUnderTarget(*target);
        ++underTargetsMadeCount;
        GL_GenFramebuffersFunc(1, &target->fbo);
        GL_GenFramebuffersFunc(1, &target->markFbo);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->fbo);
        GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colour->texture, 0);
        GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, depth, 0);
        const bool complete = GL_CheckFramebufferStatusFunc(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->markFbo);
        GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, depth, 0);
        gfx::drawNoColour();
        glReadBuffer(GL_NONE);
        target->texture    = colour->texture;
        target->depth      = depth;
        target->generation = underGenerations; // its marks unknown: cleared before the next use
        if (!complete || GL_CheckFramebufferStatusFunc(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            // (Tried again with the next depth texture: another view's targets may suit it.)
            if (!underWarned)
            {
                Con_Warning("VR: reverse-order particles: incomplete framebuffer, drawn as before\n");
                underWarned = true;
            }
            freeUnderTarget(*target);
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
            return false;
        }
    }

    // Nothing over them yet. This draw's marks: a value of the stencil's upper bits the draws before did not leave
    // (the bits cleared once all the values are used).
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->fbo);
    foveated::shadeBoundAsScene(true); // its pixels are the scene's: shaded as the scene would shade them
    const GLfloat clear[4] = {0.f, 0.f, 0.f, 0.f};
    GL_ClearBufferfvFunc(GL_COLOR, 0, clear);
    if (++target->generation > underGenerations)
    {
        target->generation = 1;
        glStencilMask(underStencilBits);
        glClearStencil(0);
        glClear(GL_STENCIL_BUFFER_BIT);
    }
    const GLint mark = target->generation << underStencilShift;

    // Batches in reverse order, each blended under what is over it, each skipping the pixels the ones before made
    // opaque. The first batches are the ones drawn last (on top).
    glEnable(GL_STENCIL_TEST);
    glStencilMask(0);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glStencilFunc(GL_NOTEQUAL, mark, underStencilBits);
    glBlendFunc(GL_ONE_MINUS_DST_ALPHA, GL_ONE); // under
    const int count = static_cast<int>(batch.count);
    GL_Uniform1iFunc(15, count);
    const int   batches = za::clamp(static_cast<int>(vr_particle_saturate_batches.value), 1, 64);
    const float opaque  = za::clamp(vr_particle_saturate_opacity.value, 0.5f, 1.f);
    // Each batch `growth` times the one before (1: all the same size).
    const float growth = za::clamp(vr_particle_saturate_growth.value, 1.f, 4.f);
    int         left   = batches;
    for (int first = 0, n = 0; first < count; first += n, --left)
    {
        const float share = left <= 1       ? 1.f
                            : growth <= 1.f ? 1.f / static_cast<float>(left)
                                            : (growth - 1.f) / (za::pow(growth, static_cast<float>(left)) - 1.f);
        n = za::clamp(static_cast<int>(static_cast<float>(count - first) * share + 0.5f), 1, count - first);
        glDrawArrays(GL_TRIANGLES, first * 6, n * 6);
        if (first + n >= count || opaque >= 1.f)
        {
            continue;
        }
        // The pixels now opaque marked (at full rate: a mark a pixel), those already marked skipped.
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->markFbo);
        GL_UseProgram(underMarkProgram);
        GL_SetState(stateMask | GLS_NO_ZTEST);
        GL_BindNative(underTextureUnit, GL_TEXTURE_2D, target->texture);
        GL_Uniform1fFunc(0, opaque);
        glStencilMask(underStencilBits);
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glStencilMask(0);
        glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
        GL_SetState(stateMask);
        GL_UseProgram(program);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->fbo);
        foveated::shadeBoundAsScene(true);
    }

    // The stencil as the others expect it, and the particles over the scene (at full rate: a copy of its pixels).
    glStencilMask(~0u);
    glStencilFunc(GL_ALWAYS, 0, ~0u);
    glDisable(GL_STENCIL_TEST);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
    foveated::shadeBoundAsScene(false);
    GL_UseProgram(underCompositeProgram);
    GL_SetState(GLS_CULL_NONE | GLS_ATTRIBS(0) | GLS_BLEND_ALPHA | GLS_NO_ZTEST | GLS_NO_ZWRITE);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA); // premultiplied
    GL_BindNative(underTextureUnit, GL_TEXTURE_2D, target->texture);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    foveated::shadeBoundAsScene(true);
    return true;
}

// Draws them with `program` into what is bound (blended over it, premultiplied). Not shaded per sample with MSAA
// (vid_fsaamode 1): the textures are soft, and their edges are their alpha. In reverse order (drawReverseOrder) when
// `reverse` and it can be.
void drawParticlesWith(
    GLuint               program,
    const ParticleBatch& batch,
    bool                 pull,
    bool                 depthTest,
    int                  retro,
    Texture              texture,
    ParticlePass         pass,
    const ParticleSplit& split,
    Texture              distances,
    bool                 soft,
    bool                 half    = false,
    bool                 reverse = false)
{
    checkUploadFrame("particles", batch.serial);
    GL_UseProgram(program);
    flatFovUniforms(true); // (by distance: near the eye they are the guns')
    const unsigned stateMask = GLS_CULL_NONE | GLS_ATTRIBS(0) | GLS_BLEND_ALPHA | (depthTest ? 0 : GLS_NO_ZTEST) |
                               GLS_NO_ZWRITE;
    GL_SetState(stateMask);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA); // premultiplied
    GL_SampleShading(false);
    const glm::mat4 mvp = sceneViewProjection();
    glm::vec3       eye, right, up;
    sceneCamera(eye, right, up);
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    GL_Uniform1iFunc(4, soft ? 1 : 0);
    GL_Uniform3fFunc(5, eye.x, eye.y, eye.z);
    GL_Uniform3fFunc(6, right.x, right.y, right.z);
    GL_Uniform3fFunc(7, up.x, up.y, up.z);
    GL_Uniform1iFunc(8, pull ? 1 : 0);
    GL_Uniform1iFunc(10, static_cast<int>(pass));
    GL_Uniform1fFunc(11, split.pixelScale);
    GL_Uniform1fFunc(12, split.largePixels);
    GL_Uniform1iFunc(15, 0);
    {
        // Near the eye: faded from vr_particle_near_fade cm to vr_particle_near_cull, none nearer; vr_particle_max_screen.
        const auto [cull, fade] = particles::nearLimits();
        GL_Uniform3fFunc(90, fade, cull, za::clamp(vr_particle_max_screen.value, 0.f, 4.f));
        GL_Uniform2fFunc(91, split.viewWidth, split.viewHeight);
        const particles::Flicker fl = particles::flicker();
        GL_Uniform2fFunc(99, fl.clock, fl.depth);
    }
    bool waste = false;
    for (const GLuint p : particleProgram[1])
        waste |= p != 0 && p == program;
    if (waste)
    {
        if (!particleWasteBuffer)
        {
            const za::Vector<za::U32> zero(static_cast<za::SizeT>(particleWasteSlots * 3), 0u);
            particleWasteBuffer = GL_CreateBuffer(GL_SHADER_STORAGE_BUFFER,
                                                  GL_DYNAMIC_READ,
                                                  "vr particle waste",
                                                  zero.size() * sizeof(za::U32),
                                                  zero.data());
        }
        GL_Uniform1fFunc(92, za::max(0.f, vr_debug_particle_waste_big.value));
        GL_Uniform1fFunc(93, za::max(0.f, vr_debug_particle_waste_alpha.value));
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER,
                           13,
                           particleWasteBuffer,
                           0,
                           static_cast<GLsizeiptr>(particleWasteSlots * 3 * sizeof(za::U32)));
        particleWasteCounted = true;
    }
    {
        // The teleporters shown in this view: what is behind one, through its aperture, is hidden (the fragment shader).
        float plane[8][4], lo[8][4], hi[8][4];
        VR_PortalFrameData(plane, lo, hi);
        int count = 0;
        while (count < 8 && lo[count][3] > 0.f)
        {
            ++count;
        }
        GL_Uniform1iFunc(64, count);
        GL_Uniform3fFunc(65, eye.x, eye.y, eye.z);
        if (count > 0)
        {
            GL_Uniform4fvFunc(66, count, &plane[0][0]);
            GL_Uniform4fvFunc(74, count, &lo[0][0]);
            GL_Uniform4fvFunc(82, count, &hi[0][0]);
        }
    }
    bool trimmed = false;
    for (const auto& row : particleProgram)
    {
        trimmed |= program == row[7] || program == row[8] || program == row[9] || program == row[10];
    }
    if (trimmed)
    {
        unsigned trimColor = 0, trimDepth = 0;
        int      trimSamples = 0, trimViewport[4];
        VR_SceneTarget(&trimColor, &trimDepth, &trimSamples, trimViewport);
        const int width  = half ? (trimViewport[0] + trimViewport[2] + 1) / 2 - trimViewport[0] / 2 : trimViewport[2];
        const int height = half ? (trimViewport[1] + trimViewport[3] + 1) / 2 - trimViewport[1] / 2 : trimViewport[3];
        GL_Uniform4fFunc(13,
                         static_cast<float>(width),
                         static_cast<float>(height),
                         particleAtlasSize.x,
                         particleAtlasSize.y);
        const float block = retro > 0 ? retro::particleTrimBlock(retro) : 0.f;
        GL_Uniform2fFunc(14, block >= 0.f ? 1.f : 0.f, block);
        GL_Uniform4fvFunc(40, 16, &particleSupport[0][0]); // (Support)
    }
    bool retroVariant = false; // (particleProgramFor's retro variants: PARTICLE_PLAIN's MinBlocks)
    for (const auto& row : particleProgram)
    {
        for (const int v : {1, 3, 4, 5, 6, 9, 10})
        {
            retroVariant |= row[v] != 0 && program == row[v];
        }
    }
    if (retroVariant)
    {
        GL_Uniform1fFunc(97, za::clamp(vr_particle_retro_min_blocks.value, 0.f, 64.f));
    }
    bindRetro(retro);
    if (texture)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, texture);
    }
    if (distances)
    {
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, distances);
    }
    // Binding 0 borrowed (the scene's lights, R_UploadFrameData): put back for what the view draws after.
    GLuint     savedBuffer = 0;
    GLintptr   savedOffset = 0;
    GLsizeiptr savedSize   = 0;
    const bool saved       = GL_GetShaderStorageRange(0, &savedBuffer, &savedOffset, &savedSize);
    GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER,
                       0,
                       batch.buffer,
                       static_cast<GLintptr>(batch.offset),
                       static_cast<GLsizeiptr>(batch.count * sizeof(ParticleInstance)));
    if (!reverse || !drawReverseOrder(batch, program, stateMask))
    {
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(batch.count * 6));
    }
    if (saved && savedBuffer)
    {
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 0, savedBuffer, savedOffset, savedSize);
    }
    GL_SampleShading(true);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // what GLS_BLEND_ALPHA expects
}

// drawParticlesHalf's depth-aware blend (halfDepthCompositeFs) set up: its program in use, its depth on unit 2, the
// scene's colour alone bound to draw into (`sceneFbo`: the framebuffer to bind again after). False, with nothing
// changed, when the scene's depth cannot be read so (multisampled, or not a texture).
[[nodiscard]] bool halfDepthComposite(GLuint& sceneFbo)
{
    unsigned color = 0, depth = 0;
    int      samples = 0, viewport[4];
    sceneFbo         = VR_SceneTarget(&color, &depth, &samples, viewport);
    if (sceneFbo == 0 || samples > 1 || color == 0 || depth == 0 || halfDepthCompositeFailed)
    {
        return false;
    }
    if (!halfDepthCompositeProgram)
    {
        halfDepthCompositeProgram = glProgram(halfCompositeVs, halfDepthCompositeFs, "vr particles (half size, depth-aware)");
        halfDepthCompositeFailed = !halfDepthCompositeProgram;
        if (halfDepthCompositeFailed)
        {
            return false;
        }
    }
    // Its framebuffer made on its own (the program is made at start-up too: precompilePrograms). It was made only with
    // the program here, so with the program precompiled it stayed 0: the blend went into the window's default
    // framebuffer, which the scene's copy then covered. Large particles at half size vanished wherever the scene's
    // depth is single-sampled (flat-screen TAA, the eyes' TAA, no MSAA): a popped limb's fountain near the eye showed
    // only once it spread out or the view turned away (under 1 view of cover: drawn full size). archive/ROUND24.md, "A
    // limb's fountain hidden by the TAA".
    if (!halfCompositeFbo)
    {
        GL_GenFramebuffersFunc(1, &halfCompositeFbo);
        GL_LabelNewFramebuffer(halfCompositeFbo, "half composite");
    }
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, halfCompositeFbo);
    GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color, 0);
    if (color != halfCompositeColor[0] && color != halfCompositeColor[1])
    {
        // (A glCheckFramebufferStatus waits for the driver's thread: once a colour texture.)
        if (GL_CheckFramebufferStatusFunc(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            Con_DPrintf("VR: half-size particles: the scene's colour alone is incomplete, blended as before\n");
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
            return false;
        }
        halfCompositeColor[1] = halfCompositeColor[0];
        halfCompositeColor[0] = color;
    }
    foveated::shadeBoundAsScene(true); // its pixels are the scene's: shaded at its rates (vr_foveated), as before
    GL_UseProgram(halfDepthCompositeProgram);
    GL_BindNative(GL_TEXTURE2, GL_TEXTURE_2D, depth);
    GL_Uniform4fFunc(1, r_matproj[0 * 4 + 2], r_matproj[3 * 4 + 2], gl_clipcontrol_able ? 1.f : 0.f, halfDepthTolerance);
    GL_Uniform1iFunc(2, vr_particle_halfres_upsample.value >= 2.f ? 1 : 0);
    return true;
}

} // namespace

void drawParticles(const ParticleBatch& batch,
                   bool                 pull,
                   const State&         state,
                   Texture              texture,
                   ParticlePass         pass,
                   const ParticleSplit& split,
                   bool                 reverse)
{
    if (batch.count == 0 || !batch.buffer)
    {
        return;
    }
    const int r       = state.retro > 0 ? (retro::particleCentreNear(state.retro) ? 5 : 3) : 0;
    const int trimmed = vr_particle_trim.value != 0.f && batch.trim ? (r == 0 ? 7 : r == 5 ? 9 : r) : r;
    GLuint    program = particleProgramFor(trimmed);
    if (!program && trimmed >= 7)
        program = particleProgramFor(r);
    if (!program && r >= 3)
    {
        program = particleProgramFor(1);
    }
    if (!program)
    {
        return;
    }
    drawParticlesWith(program,
                      batch,
                      pull,
                      state.depthTest,
                      state.retro,
                      texture,
                      pass,
                      split,
                      state.sceneDistances,
                      state.sceneDistances != 0,
                      false,
                      reverse);
}

int halfTargetsMade()
{
    return halfTargetsMadeCount;
}

int underTargetsMade()
{
    return underTargetsMadeCount;
}

void releaseSceneTargets()
{
    for (HalfTarget& t : halfTargets)
    {
        t.destroy();
    }
    for (UnderColor& c : underColors)
    {
        if (c.texture)
        {
            const GLuint old = c.texture;
            c.texture        = 0;
            GL_DeleteNativeTexture(old); // (its framebuffers with it: VR_NativeTextureDeleted)
        }
        c = UnderColor{};
    }
    for (GLuint& color : halfCompositeColor)
    {
        color = 0; // (checked again: GL hands the names out again)
    }
}

bool drawParticlesHalf(
    const ParticleBatch& batch,
    bool                 pull,
    Texture              texture,
    const ParticleSplit& split,
    Texture              distances,
    int                  width,
    int                  height,
    const int            viewport[4],
    bool                 soft,
    int                  retro,
    void (*restore)())
{
    if (batch.count == 0 || !batch.buffer || !distances || width <= 0 || height <= 0)
    {
        return false;
    }
    const int original = retro > 0 ? (retro::particleCentreNear(retro) ? 6 : 4) : 2;
    const int trimmed  = vr_particle_trim.value != 0.f && batch.trim
                             ? (original == 2   ? 8
                                : original == 6 ? 10
                                                : original)
                             : original;
    GLuint    program  = particleProgramFor(trimmed);
    if (!program && trimmed >= 7)
        program = particleProgramFor(original);
    if (!halfCompositeProgram && !halfCompositeFailed)
    {
        halfCompositeProgram = glProgram(halfCompositeVs, halfCompositeFs, "vr particles (half size, blended in)");
        halfCompositeFailed  = !halfCompositeProgram;
    }
    if (!program || !halfCompositeProgram || halfTargetFailed)
    {
        return false;
    }

    // Its target: the distances' size (a texel each).
    HalfTarget* target = nullptr;
    for (HalfTarget& t : halfTargets)
    {
        if (t.tex && t.width == width && t.height == height)
        {
            target = &t;
        }
    }
    if (!target)
    {
        target = &halfTargets[halfTargetNext];
        halfTargetNext ^= 1;
        ++halfTargetsMadeCount;
        target->destroy(); // (another size: made again)
        if (!target->ensure(width,
                            height,
                            gfx::RenderTargetFormat{.internalFormat = GL_RGBA16F, .maxLevel0 = true},
                            "vr particles (half size)")) // (vr_vram_report)
        {
            Con_DPrintf("VR: half-size particles: the target's framebuffer is incomplete, drawn full size\n");
            halfTargetFailed = true;
            return false;
        }
    }

    // The large ones into it, over nothing.
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->fbo);
    glViewport(viewport[0] / 2,
               viewport[1] / 2,
               (viewport[0] + viewport[2] + 1) / 2 - viewport[0] / 2,
               (viewport[1] + viewport[3] + 1) / 2 - viewport[1] / 2);
    const GLfloat clear[4] = {0.f, 0.f, 0.f, 0.f};
    GL_ClearBufferfvFunc(GL_COLOR, 0, clear);
    drawParticlesWith(program, batch, pull, false, retro, texture, ParticlePass::Large, split, distances, soft, true);
    restore();

    // Blended into the scene: depth-aware into its colour alone, when its depth is a single-sampled texture; else
    // filtered (bilinear) into its framebuffer as bound (an MSAA scene, or the depth-aware program failed).
    GLuint     sceneFbo   = 0;
    const bool depthAware = halfDepthComposite(sceneFbo);
    if (!depthAware)
    {
        GL_UseProgram(halfCompositeProgram);
    }
    GL_SetState(GLS_CULL_NONE | GLS_ATTRIBS(0) | GLS_BLEND_ALPHA | GLS_NO_ZTEST | GLS_NO_ZWRITE);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    GL_SampleShading(false);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, target->tex);
    // The half of the scene's viewport drawn into it (its texels from the corner): the whole target but under dynamic
    // resolution (made at its ceiling, a part of it drawn: stereo::ViewSize); its edge read as clamp-to-edge read the whole.
    const int drawnW = za::min(width, (viewport[0] + viewport[2] + 1) / 2);
    const int drawnH = za::min(height, (viewport[1] + viewport[3] + 1) / 2);
    if (depthAware)
    {
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, distances);
        GL_Uniform2fFunc(3, static_cast<float>(drawnW - 1), static_cast<float>(drawnH - 1));
    }
    else
    {
        const float w = static_cast<float>(width), h = static_cast<float>(height);
        GL_Uniform2fFunc(0, 0.5f / w, 0.5f / h);
        GL_Uniform4fFunc(1, 0.5f / w, 0.5f / h, (static_cast<float>(drawnW) - 0.5f) / w, (static_cast<float>(drawnH) - 0.5f) / h);
    }
    glDrawArrays(GL_TRIANGLES, 0, 3);
    GL_SampleShading(true);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    if (depthAware)
    {
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
    }
    return true;
}

TubeBatch uploadTube(za::Span<const TubeRing> rings)
{
    if (rings.size() < 2)
    {
        return {};
    }
    GLuint  buf = 0;
    GLbyte* ofs = nullptr;
    GL_Upload(GL_SHADER_STORAGE_BUFFER, rings.data(), rings.sizeBytes(), &buf, &ofs);
    return {buf, reinterpret_cast<za::SizeT>(ofs), rings.size(), gl_frameres_serial};
}

void drawTube(const TubeBatch& batch,
              int              sides,
              const glm::vec3& albedo,
              const glm::vec3& key,
              const glm::vec3& rust,
              bool             flat,
              float            alpha,
              int              pattern,
              const TubeBraid* braid)
{
    if (batch.count < 2 || !batch.buffer || sides < 3)
    {
        return;
    }
    checkUploadFrame("tube", batch.serial);
    if (!ensureTubeProgram())
    {
        return;
    }
    const double firstStart = tubeFirstDrawn ? 0.0 : Sys_DoubleTime(); // (developer 1: the first draw's CPU time)
    GL_UseProgram(tubeProgram);
    flatFovUniforms(true); // (the cords and hoses on him and his guns)
    const bool blended = alpha < 1.f;
    GL_SetState(GLS_CULL_NONE | GLS_ATTRIBS(0) | (blended ? GLS_BLEND_ALPHA | GLS_NO_ZWRITE : GLS_BLEND_OPAQUE));
    GL_Uniform1fFunc(11, za::clamp(alpha, 0.f, 1.f));
    const glm::mat4 mvp = sceneViewProjection();
    glm::vec3       eye, right, up;
    sceneCamera(eye, right, up);
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    GL_Uniform1iFunc(4, 0);
    GL_Uniform3fFunc(5, eye.x, eye.y, eye.z);
    GL_Uniform3fFunc(6, albedo.x, albedo.y, albedo.z);
    GL_Uniform3fFunc(7, key.x, key.y, key.z);
    GL_Uniform1iFunc(8, sides);
    GL_Uniform3fFunc(9, rust.x, rust.y, rust.z);
    GL_Uniform1iFunc(10, flat ? 1 : 0);
    if (pattern == 3 && !braid)
    {
        pattern = 0; // (a braid without its numbers: plain)
    }
    GL_Uniform1iFunc(12, pattern);
    if (pattern == 3)
    {
        // (ropetex) the braid's numbers (the fragment's braidShade).
        const float lay = za::max(braid->lay, 0.25f);
        GL_Uniform4fFunc(98,
                         static_cast<float>(za::clamp(braid->strands, 2, 8)),
                         braid->parallax ? lay : -lay,
                         za::clamp(braid->relief, 0.f, 1.5f),
                         za::clamp(braid->colour, 0.f, 2.f));
    }
    // Binding 0 borrowed (the scene's lights, R_UploadFrameData): put back for what the view draws after.
    GLuint     savedBuffer = 0;
    GLintptr   savedOffset = 0;
    GLsizeiptr savedSize   = 0;
    const bool saved       = GL_GetShaderStorageRange(0, &savedBuffer, &savedOffset, &savedSize);
    GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER,
                       0,
                       batch.buffer,
                       static_cast<GLintptr>(batch.offset),
                       static_cast<GLsizeiptr>(batch.count * sizeof(TubeRing)));
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>((batch.count - 1) * sides * 6));
    if (saved && savedBuffer)
    {
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 0, savedBuffer, savedOffset, savedSize);
    }
    if (!tubeFirstDrawn)
    {
        tubeFirstDrawn = true;
        Con_DPrintf("VR: tube: first draw %.2f ms (%s)\n",
                    (Sys_DoubleTime() - firstStart) * 1000.0,
                    tubeWarming ? "the load's warm-up" : "in play");
    }
}

void prepareTube()
{
    // The cords' program (the torch's, the chainsaw's, the cells', the holsters' chains) made and drawn once in the
    // load: its first use in play cost a 25.6 ms frame (Tracy qvr_gpu1: "flashlight cord draw", the compile and the
    // driver's first draw). The draw is two rings of radius 0: no pixel.
    if (!ensureTubeProgram() || tubeFirstDrawn)
    {
        return;
    }
    TubeRing rings[2]{};
    rings[0].along = rings[1].along = glm::vec4{0.f, 0.f, 1.f, 0.f};
    rings[0].across = rings[1].across = glm::vec4{1.f, 0.f, 0.f, 0.f};
    rings[1].mid                      = glm::vec4{0.f, 0.f, 1.f, 0.f};
    const TubeBatch batch             = uploadTube(rings);
    tubeWarming                       = true;
    drawTube(batch, 3, glm::vec3{0.f}, glm::vec3{0.f, 0.f, 1.f});
    tubeWarming = false;
}

BentBatch uploadBent(za::Span<const glm::vec4> data)
{
    if (data.empty())
    {
        return {};
    }
    GLuint  buf = 0;
    GLbyte* ofs = nullptr;
    GL_Upload(GL_SHADER_STORAGE_BUFFER, data.data(), data.sizeBytes(), &buf, &ofs);
    return {buf, reinterpret_cast<za::SizeT>(ofs), data.size(), gl_frameres_serial};
}

void drawBent(const BentBatch& batch, const BentDraw& d)
{
    if (!batch.buffer || d.samples < 2 || d.meshVertices < 3 || d.copies < 1 || !d.skin)
    {
        return;
    }
    checkUploadFrame("bent mesh", batch.serial);
    if (!bentProgram && !bentProgramFailed)
    {
        bentProgram       = glProgram(bentVertexShader, bentFragmentShader, "vr bent mesh");
        bentProgramFailed = !bentProgram;
    }
    if (!bentProgram)
    {
        return;
    }
    GL_UseProgram(bentProgram);
    GL_SetState(GLS_CULL_BACK | GLS_ATTRIBS(0) | GLS_BLEND_OPAQUE);
    const glm::mat4 mvp = sceneViewProjection();
    glm::vec3       eye, right, up;
    sceneCamera(eye, right, up);
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    GL_Uniform3fFunc(1, eye.x, eye.y, eye.z);
    GL_Uniform4fFunc(2,
                     static_cast<float>(d.meshFirst),
                     static_cast<float>(d.meshVertices),
                     static_cast<float>(d.curveFirst),
                     static_cast<float>(d.samples));
    GL_Uniform2fFunc(3, d.period, d.scale);
    GL_Uniform3fFunc(4, d.light.x, d.light.y, d.light.z);
    GL_Uniform4fvFunc(5, 1, r_framedata.fogdata);
    GL_Uniform1fFunc(6, r_framedata.scenetone[0] > 0.f ? r_framedata.scenetone[0] : 1.f);
    GL_Uniform1iFunc(7, d.fullbright ? 1 : 0);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, d.skin);
    if (d.fullbright)
    {
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, d.fullbright);
    }
    // Binding 0 borrowed (the scene's lights, R_UploadFrameData): put back for what the view draws after.
    GLuint     savedBuffer = 0;
    GLintptr   savedOffset = 0;
    GLsizeiptr savedSize   = 0;
    const bool saved       = GL_GetShaderStorageRange(0, &savedBuffer, &savedOffset, &savedSize);
    GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER,
                       0,
                       batch.buffer,
                       static_cast<GLintptr>(batch.offset),
                       static_cast<GLsizeiptr>(batch.count * sizeof(glm::vec4)));
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(d.copies * d.meshVertices));
    if (saved && savedBuffer)
    {
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 0, savedBuffer, savedOffset, savedSize);
    }
}

glm::mat4 sceneViewProjection()
{
    glm::mat4 viewProj;
    ZA_MEMCPY(&viewProj[0][0], r_matviewproj, sizeof(r_matviewproj));
    return viewProj;
}

void sceneCamera(glm::vec3& origin, glm::vec3& right, glm::vec3& up)
{
    origin = {r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    right  = {vright[0], vright[1], vright[2]};
    up     = {vup[0], vup[1], vup[2]};
}

Texture picTexture(const void* pic, glm::vec4& uv)
{
    float         st[4] = {0.f, 0.f, 1.f, 1.f};
    const Texture t     = pic ? Draw_PicTexnum(static_cast<qpic_t*>(const_cast<void*>(pic)), st) : 0;
    uv                  = {st[0], st[1], st[2], st[3]};
    return t;
}

Texture fontTexture()
{
    gltexture_t* const styled = VR_FontStyle_Chars(char_texture); // (Menu > Fonts: vr_fontstyle.cpp)
    gltexture_t* const font   = styled ? styled : char_texture;
    return font ? font->texnum : 0;
}

// Ironwail's console font atlas: 16 x 16 cells of 10 x 10 texels, each an 8 x 8 glyph with a
// one-texel border; or the restyled one's cell (vr_fontstyle.cpp: bigger round a letter with an outline or shadow).
glm::vec4 fontGlyph(unsigned char c, float* grow)
{
    if (gltexture_t* const styled = VR_FontStyle_Chars(char_texture))
    {
        float s, t, size, g;
        VR_FontStyle_CharCell(styled, c, &s, &t, &size, &g);
        if (grow)
        {
            *grow = g;
        }
        return {s, t, s + size, t + size};
    }
    if (grow)
    {
        *grow = 0.f;
    }
    constexpr float atlas = 160.f;
    const float     u0    = ((c & 15) * 10 + 1) / atlas;
    const float     v0    = ((c >> 4) * 10 + 1) / atlas;
    return {u0, v0, u0 + 8.f / atlas, v0 + 8.f / atlas};
}

void begin2D(const RenderTarget& target, int virtualWidth, int virtualHeight)
{
    Draw_Flush();

    saved2D.active    = true;
    saved2D.canvas    = glcanvas;
    saved2D.mipmapped = target.levels > 1 ? target.tex : 0;

    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target.fbo);
    glViewport(0, 0, target.width, target.height);

    // A canvas of its own: the virtual screen over the whole target, y down.
    glcanvas.type                = CANVAS_INVALID;
    glcanvas.transform.scale[0]  = 2.f / virtualWidth;
    glcanvas.transform.scale[1]  = -2.f / virtualHeight;
    glcanvas.transform.offset[0] = -1.f;
    glcanvas.transform.offset[1] = 1.f;
    Draw_GetTransformBounds(&glcanvas.transform, &glcanvas.left, &glcanvas.top, &glcanvas.right, &glcanvas.bottom);
    glcanvas.blendmode = GLS_BLEND_ALPHA;
    GL_SetCanvasColor(1.f, 1.f, 1.f, 1.f);
}

void end2D()
{
    if (!saved2D.active)
    {
        return;
    }
    Draw_Flush();
    saved2D.active = false;

    glcanvas = saved2D.canvas;
    bindWindow();

    // Its mipmaps, for Shade::Screen's glow (a few small textures: next to nothing).
    if (saved2D.mipmapped)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, saved2D.mipmapped);
        GL_GenerateMipmapFunc(GL_TEXTURE_2D);
        saved2D.mipmapped = 0;
    }
}

namespace draw2D
{

// The dry run's signature (beginSignature): on, and the hash so far.
struct Signature
{
    bool               on{false};
    unsigned long long hash{diskcache::fnvStart};
};
Signature signature;

void beginSignature()
{
    signature = Signature{.on = true};
}

unsigned long long endSignature()
{
    signature.on = false;
    return signature.hash;
}

bool signing()
{
    return signature.on;
}

void sign(const void* bytes, za::SizeT size)
{
    signature.hash = diskcache::fnv(signature.hash, bytes, size);
}

void color(const glm::vec4& rgba)
{
    if (signature.on)
    {
        sign(&rgba, sizeof(rgba));
        return;
    }
    GL_SetCanvasColor(rgba.r, rgba.g, rgba.b, rgba.a);
}

void fill(float x, float y, float w, float h, const glm::vec3& rgb)
{
    const float c[3] = {rgb.r, rgb.g, rgb.b};
    if (signature.on)
    {
        const float all[8] = {1.f, x, y, w, h, c[0], c[1], c[2]};
        sign(all, sizeof(all));
        return;
    }
    Draw_FillEx(x, y, w, h, c, 1.f);
}

void pic(float x, float y, const char* wadName, float scale)
{
    if (qpic_t* p = picNamed(wadName))
    {
        if (signature.on)
        {
            const float all[4] = {2.f, x, y, scale};
            sign(all, sizeof(all));
            // NOLINTNEXTLINE(bugprone-sizeof-expression): signs the pointer's value
            sign(&p, sizeof(p));
            return;
        }
        Draw_SubPic(x, y, p->width * scale, p->height * scale, p, 0.f, 0.f, 1.f, 1.f, rgb_white, 1.f);
    }
}

void text(float x, float y, float size, const char* str)
{
    if (signature.on)
    {
        const float all[4] = {3.f, x, y, size};
        sign(all, sizeof(all));
        // NOLINTNEXTLINE(bugprone-sizeof-expression): signs the pointer's value
        sign(&char_texture, sizeof(char_texture)); // (the font: useBrightFont's, Menu > Fonts)
        sign(str, ZA_STRLEN(str) + 1);
        return;
    }
    Draw_StringEx(x, y, size, str);
}

void picture(const Picture& p, float x, float y, float w, float h)
{
    if (signature.on)
    {
        const float all[5] = {4.f, x, y, w, h};
        sign(all, sizeof(all));
        sign(&p.texture, sizeof(p.texture));
        return;
    }
    Draw_TextureRect(x, y, w, h, static_cast<gltexture_t*>(p.texture), 1.f);
}

void qpic(const void* pic, float x, float y, float w, float h, const glm::vec3& rgb)
{
    if (!pic)
    {
        return;
    }
    if (signature.on)
    {
        const float all[8] = {5.f, x, y, w, h, rgb.r, rgb.g, rgb.b};
        sign(all, sizeof(all));
        // NOLINTNEXTLINE(bugprone-sizeof-expression): signs the pointer's value
        sign(&pic, sizeof(pic));
        return;
    }
    const float c[3] = {rgb.r, rgb.g, rgb.b};
    Draw_SubPic(x, y, w, h, static_cast<qpic_t*>(const_cast<void*>(pic)), 0.f, 0.f, 1.f, 1.f, c, 1.f);
}

} // namespace draw2D

void beginCanvas(RenderTarget& canvas, int width, int height, bool mipmaps, float lodBias)
{
    if (!canvas.ensure(width, height, RenderTargetFormat{.mipmaps = mipmaps, .fboName = "vr canvas"}, "panel canvas"))
    {
        Con_Warning("VR: a panel canvas's framebuffer is incomplete (%d x %d)\n", width, height);
    }
    canvasMipmapped = canvas.levels > 1 ? canvas.tex : 0;
    if (canvasMipmapped)
    {
        // Seen smaller than its pixels in the headset (vr_menu_resolution): trilinear, anisotropic where the panel is
        // seen at an angle, sharpened by a negative bias (vr_menu_sharpen).
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, canvas.tex);
        if (!VR_GLESCompat()) // (ES has no LOD bias parameter: the panel unsharpened there)
        {
            glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, lodBias);
        }
        if (gl_max_anisotropy > 1.f) // else not supported
        {
            glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, za::min(8.f, gl_max_anisotropy));
        }
    }
    GL_ResetState(); // re-applies the blend, now with applyCanvasBlend() (VR_CanvasBlend)
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, canvas.fbo);
    glViewport(0, 0, width, height);
    // A clip rectangle left on (Draw_SetClipRect) is in the window's pixels: on a canvas of its own size
    // (vr_menu_resolution) it would cut the clear and the 2D pass to the window's corner.
    glDisable(GL_SCISSOR_TEST);
    glClearColor(0.f, 0.f, 0.f, 0.f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void endCanvas()
{
    GL_ResetState(); // back to Ironwail's usual blend
    bindWindow();
    if (canvasMipmapped)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, canvasMipmapped);
        GL_GenerateMipmapFunc(GL_TEXTURE_2D);
        canvasMipmapped = 0;
    }
}

bool applyCanvasBlend()
{
    if (!blendFuncSeparate)
    {
        blendFuncSeparate = reinterpret_cast<BlendFuncSeparateFn>(SDL_GL_GetProcAddress("glBlendFuncSeparate"));
        if (!blendFuncSeparate)
        {
            return false;
        }
    }
    blendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    return true;
}

void copy(const RenderTarget& target, Texture image)
{
    if (!copyFbo)
    {
        GL_GenFramebuffersFunc(1, &copyFbo);
        GL_LabelNewFramebuffer(copyFbo, "vr copy");
    }

    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, copyFbo);
    GL_FramebufferTexture2DFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, image, 0);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, target.fbo);
    GL_BlitFramebufferFunc(0, 0, target.width, target.height, 0, 0, target.width, target.height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    GL_FramebufferTexture2DFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);

    bindWindow(); // it is called with the window's 2D pass bound
}

void ensurePicture(Picture& p, int width, int height, const char* name)
{
    if (p.texture)
    {
        return;
    }
    p.width  = width;
    p.height = height;
    p.pixels = static_cast<unsigned char*>(VR_HeapMalloc(static_cast<za::SizeT>(width) * height * 4));
    ZA_MEMSET(p.pixels, 0, static_cast<za::SizeT>(width) * height * 4);
    p.texture = TexMgr_LoadImage(nullptr,
                                 name,
                                 width,
                                 height,
                                 SRC_RGBA,
                                 p.pixels,
                                 "",
                                 reinterpret_cast<src_offset_t>(p.pixels),
                                 TEXPREF_NEAREST | TEXPREF_PERSIST | TEXPREF_NOPICMIP | TEXPREF_UNCOMPRESSED);
}

void updatePicture(Picture& p, const void* rgba)
{
    if (!p.texture)
    {
        return;
    }
    ZA_MEMCPY(p.pixels, rgba, static_cast<za::SizeT>(p.width) * p.height * 4);
    glBindTexture(GL_TEXTURE_2D, static_cast<gltexture_t*>(p.texture)->texnum);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, p.width, p.height, GL_RGBA, GL_UNSIGNED_BYTE, p.pixels);
    glBindTexture(GL_TEXTURE_2D, 0);
    GL_ClearBindings();
}

Texture createTexture(int width, int height, const void* rgba, bool mipmaps, const char* label)
{
    mipmaps    = mipmaps && rgba;
    int levels = 1;
    while (mipmaps && za::max(width, height) >> levels)
    {
        levels++;
    }

    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    GL_TexStorage2DFunc(GL_TEXTURE_2D, levels, GL_RGBA8, width, height);
    if (label)
    {
        GL_ObjectLabelFunc(GL_TEXTURE, tex, -1, label); // (vr_vram_report)
    }
    if (rgba)
    {
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
        if (mipmaps)
        {
            GL_GenerateMipmapFunc(GL_TEXTURE_2D);
            if (gl_max_anisotropy > 1.f) // else not supported
            {
                glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, za::min(16.f, gl_max_anisotropy));
            }
        }
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    GL_ClearBindings();
    return tex;
}

void destroyTexture(Texture texture)
{
    GLuint tex = texture;
    GL_DeleteNativeTexture(tex);
    GL_ClearBindings();
}

static void submitPrograms() // (precompilePrograms; VR_PrecompileProgramsBegin)
{
    for (int s = 0; s < shadeCount; s++)
    {
        (void)programFor(static_cast<Shade>(s), false, false);
        (void)programFor(static_cast<Shade>(s), true, false);
    }
    (void)programFor(Shade::Texture, false, true);
    (void)programFor(Shade::Texture, true, true);
    for (int variant = 0; variant < 11; variant++)
    {
        (void)particleProgramFor(variant); // (vr_debug_particle_waste's twins: when that debug view is first drawn)
    }
    (void)ensureTubeProgram();
    ensureOwnMotionProgram();
    flatlook::precompilePrograms();
    visor::precompilePrograms();
    if (!underMarkProgram && !underFailed)
    {
        underMarkProgram = glProgram(halfCompositeVs, underMarkFs, "vr particles (reverse order, opaque marked)");
        underCompositeProgram = glProgram(halfCompositeVs, underCompositeFs, "vr particles (reverse order, blended in)");
        underFailed = !underMarkProgram || !underCompositeProgram;
        gfx::ownDeferred(underMarkProgram, &underFailed);
        gfx::ownDeferred(underCompositeProgram, &underFailed);
    }
    if (!halfDepthCompositeProgram && !halfDepthCompositeFailed)
    {
        halfDepthCompositeProgram = glProgram(halfCompositeVs, halfDepthCompositeFs, "vr particles (half size, depth-aware)");
        halfDepthCompositeFailed = !halfDepthCompositeProgram;
        gfx::ownDeferred(halfDepthCompositeProgram, &halfDepthCompositeFailed);
    }
    if (!halfCompositeProgram && !halfCompositeFailed)
    {
        halfCompositeProgram = glProgram(halfCompositeVs, halfCompositeFs, "vr particles (half size, blended in)");
        halfCompositeFailed  = !halfCompositeProgram;
        gfx::ownDeferred(halfCompositeProgram, &halfCompositeFailed);
    }
    if (!bentProgram && !bentProgramFailed)
    {
        bentProgram       = glProgram(bentVertexShader, bentFragmentShader, "vr bent mesh");
        bentProgramFailed = !bentProgram;
        gfx::ownDeferred(bentProgram, &bentProgramFailed);
    }
    bloom::precompilePrograms();
    bttrails::precompilePrograms();
    dynres::precompilePrograms();
    foveated::precompilePrograms();
    haze::precompilePrograms();
    lighting::precompilePrograms();
    stereo::precompilePrograms();
    temporal::precompilePrograms();
    upscale::precompilePrograms();
    water::precompilePrograms();
}

void precompilePrograms()
{
    // (made at their first draw, the first muzzle wisp's was a 16.7 ms hitch in a fight: TRACY session 2026-11-07)
    gfx::beginDeferredChecks(); // (the driver's threads compile them all: statuses read at the end)
    submitPrograms();
    gfx::endDeferredChecks();
}

} // namespace qvr::gfx

extern "C" void VR_PrecompilePrograms(void)
{
    qvr::gfx::precompilePrograms();
}

// The queued start-up (gl_shaders.c GL_CreateShadersAsync, QUEST_OPTIMISATIONS.md 6zi): submitted, not waited for;
// polled each frame of the loading panel (GL_COMPLETION_STATUS_KHR), their statuses read once all are done. Without the
// driver's parallel compile they are made here, one at a time (as VR_PrecompilePrograms).
extern "C" int VR_PrecompileProgramsBegin(void)
{
    qvr::gfx::beginDeferredChecks();
    qvr::gfx::submitPrograms();
    if (qvr::gfx::deferredComplete())
    {
        qvr::gfx::endDeferredChecks();
        return 0;
    }
    return 1;
}

extern "C" int VR_PrecompileProgramsPoll(void)
{
    if (!qvr::gfx::deferredComplete())
    {
        return 1;
    }
    qvr::gfx::endDeferredChecks();
    return 0;
}

namespace
{

// VR_BindOpaqueScene's resolve: the r_framecount it is of (once a view).
struct OpaqueSceneResolve
{
    int frame = -1;
};
OpaqueSceneResolve opaqueSceneResolve;

} // namespace

// The opaque scene's colours, which translucent liquids read to bend what is behind them (vr_water.cpp): only while
// they draw into the OIT buffers (the scene's colours are not a target then). With multisampling, the resolved scene's
// texture: VR_BindOpaqueScene resolves the scene into it before they read it.
extern "C" int VR_DebugGLState(void)
{
    return static_cast<int>(qvr::vr_debug_glstate.value);
}

extern "C" unsigned VR_OpaqueSceneTexture(void)
{
    if (R_GetEffectiveAlphaMode() != ALPHAMODE_OIT)
    {
        return 0;
    }
    if (framebufs.scene.samples > 1)
    {
        return framebufs.resolved_scene.color_tex;
    }
    if (GL_NeedsSceneEffects())
    {
        return framebufs.scene.color_tex;
    }
    return GL_NeedsPostprocess() ? framebufs.composite.color_tex : 0;
}

// VR_OpaqueSceneTexture on unit 6, for the translucent liquids' refraction (r_world.c), readable: with multisampling
// and the refraction on (vr_water_refraction: r_framedata.water[2]) the scene is resolved into it first, once a view
// (the translucent pass draws into the OIT buffers, so it stays the opaque scene; R_WarpScaleView's resolve of the
// whole scene may reuse the texture after the pass), and the translucent pass's target bound again.
extern "C" void VR_BindOpaqueScene(void)
{
    const GLuint tex = VR_OpaqueSceneTexture();
    if (tex && framebufs.scene.samples > 1 && r_framedata.water[2] > 0.f && opaqueSceneResolve.frame != r_framecount)
    {
        GLuint color, depth;
        int    samples, viewport[4];
        VR_ProfileBeginGPU("refraction resolve");
        GL_BeginGroup("MSAA resolve (refraction)");
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, VR_SceneTarget(&color, &depth, &samples, viewport));
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, framebufs.resolved_scene.fbo);
        GL_BlitFramebufferFunc(0, 0, viewport[2], viewport[3], 0, 0, viewport[2], viewport[3], GL_COLOR_BUFFER_BIT, GL_NEAREST);
        R_RestoreTranslucentTarget();
        GL_EndGroup();
        VR_ProfileEnd();
        opaqueSceneResolve.frame = r_framecount;
    }
    GL_BindNative(GL_TEXTURE6, GL_TEXTURE_2D, tex);
}

// The framebuffer the scene is drawn into (R_SetupGL's), its colour and depth/stencil textures (multisampled with
// samples > 1) and its viewport: vr_water.cpp's scene distances (the shoreline foam: any alpha mode, with
// multisampling too), vr_haze.cpp's copy of the scene and vr_foveated.cpp. 0 and no textures: the window's own.
extern "C" unsigned VR_SceneTarget(unsigned* color, unsigned* depth, int* samples, int viewport[4])
{
    if (GL_NeedsSceneEffects())
    {
        *color      = framebufs.scene.color_tex;
        *depth      = framebufs.scene.depth_stencil_tex;
        *samples    = framebufs.scene.samples;
        viewport[0] = viewport[1] = 0;
        R_SceneDrawnSize(&viewport[2], &viewport[3]);
        return framebufs.scene.fbo;
    }
    *samples    = 1;
    viewport[0] = glx + r_refdef.vrect.x;
    viewport[1] = gly + glheight - r_refdef.vrect.y - r_refdef.vrect.height;
    viewport[2] = r_refdef.vrect.width;
    viewport[3] = r_refdef.vrect.height;
    if (!GL_NeedsPostprocess())
    {
        *color = *depth = 0;
        return 0;
    }
    // An eye drawn straight into its swapchain image (stereo::directEye): no colour texture of ours to read (the image
    // is the framebuffer's), and with a depth renderbuffer of its own (2) no depth texture either.
    const int direct = qvr::stereo::directEye();
    *color           = direct ? 0u : framebufs.composite.color_tex;
    *depth           = direct >= 2 ? 0u : framebufs.composite.depth_stencil_tex;
    return framebufs.composite.fbo;
}

// A texture deleted (GL_DeleteNativeTexture): the reverse-order particles' framebuffers with it attached go too. GL
// hands its name out again, and a framebuffer still holding the deleted texture would be taken for one holding the new
// (and would keep the old one's memory).
extern "C" void VR_NativeTextureDeleted(unsigned texnum)
{
    if (texnum == 0)
    {
        return;
    }
    for (qvr::gfx::UnderTarget& t : qvr::gfx::underTargets)
    {
        if (t.fbo && (t.depth == texnum || t.texture == texnum))
        {
            qvr::gfx::freeUnderTarget(t);
        }
    }
}
