// vr_lighting.hpp -- real-time shadows and per-pixel dynamic lights on Ironwail's renderer.
//
// Research and design: docs/vr-port/LIGHTING.md. In short:
// - Shadowed dynamic lights (explosions, rockets, muzzle flashes; vr_shadow_dlights): the most
//   important few get six cube faces in one depth atlas, sized by distance, with the world, doors
//   and lifts, and monsters as casters. The world's clustered light loop looks their shadow up.
//   A spot light (dlightSpot: the flashlight) lights only its cone and takes one tile round it.
// - Map lights' shadows of moving things (vr_shadow_maplights): the few map lights nearest the
//   player cast the shadows of monsters and the player onto the baked light. Each has the world's
//   depth cached once and the moving things' depth redrawn every frame; the world shader removes
//   the light's baked share where only a moving thing blocks it.
// - Dynamic lights on models per pixel (vr_dlight_models), shaded by angle and shadowed.
// Everything is rendered once per frame and shared by both eyes. This is the renderer-specific
// part of the module (OpenGL, Ironwail's shaders): a vkQuake port rewrites it.

#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "client.h"
#include "vk/qvk.h"

namespace qvr::lighting
{

// VR_TuneDlight, for DarkPlaces' lights (vr_dlight_falloff): the share of the light that reaches
// what faces away from it (an explosion's), and the seconds its colour fades out over before it
// dies (a muzzle flash's; 0 none). Set after its key and death time.
void dlightLook(const dlight_t* dl, float ambient, float fade);

// A small glow that casts no shadow (projectiles, the weapons' ammo screens: vr_emissive.cpp): it
// never takes one of vr_shadow_dlights' shadows. Set after its key and death time.
void dlightNoShadow(const dlight_t* dl);

// A light among leaves (a burning tree's): the brush entities' cut-out faces, cast as whole sheets, cast no shadow from
// it; they would shut it in. Instead of dlightNoShadow, after its key and death time.
void dlightPastCutouts(const dlight_t* dl);

// One of the rig's small lights (the guns' screen lights, the wrist gadget's: C4v): with vr_rig_lights_world 0 under
// the ES profile's plain loop it lights the player's models only, not the world. Set after its key and death time.
void               dlightRig(const dlight_t* dl);
[[nodiscard]] bool isRig(const dlight_t* dl);

// A spot light (the flashlight): its light only within a cone along `dir`, full inside
// `innerDegrees` of it and smoothly down to none at `outerDegrees` (half angles). Shadowed, it takes
// one square tile round the cone (a perspective shadow map) rather than six cube faces. Set after
// its key and death time, every frame it is kept.
void dlightSpot(const dlight_t* dl, const glm::vec3& dir, float innerDegrees, float outerDegrees);

// The dynamic lights' shadow atlas this frame (VR_DlightShadow's tiles; the world's ShadowAtlas, unit 4): the
// texture, its 1x1 placeholder when none is made, 0 before the first frame (vr_grass.cpp: the blades' shadows).
qvk_tex shadowAtlasTexture();

// The shadow maps' passes so far (VR_RenderShadowMaps: one per seat a frame, ROUND26 "shadowonce"): a number that
// changes whenever the atlas's tiles (and VR_DlightShadow's slots) were drawn again. vr_debug_views counts them; the
// grass refills its lights' shadow slots when it changed (another seat's pass).
[[nodiscard]] int shadowPasses();

// splitshadow: the map lights' shadow slots as one seat's passes saw them, counted since resetMapSlotStats (the
// splitscreen shadow test's, vr_splitshadow_test.cpp). freed: slots let go (faded out) in its passes; redrawn: slots
// whose world depth its passes drew into the static atlas; wanted/full/lights: its last pass's chosen lights, how many
// of them at full strength for it, their indices (the first 8).
struct MapSlotStats
{
    int passes  = 0;
    int freed   = 0;
    int redrawn = 0;
    int wanted  = 0;
    int full    = 0;
    int lights[8]{};
};
[[nodiscard]] MapSlotStats mapSlotStats(int seat);
void                       resetMapSlotStats();

void init();

// The baked light's own settings, one place for the world shader (r_framedata.lighttweak, .ambient),
// the models' light (VR_AliasLightCurve) and the light around them (vr_ambient.cpp).
// lightContrast: vr_light_contrast, clamped (1: Quake's). ambientFloor: vr_ambient_light, clamped:
// a share of Quake's full light added to the baked light before that contrast (0: none).
// lightCurve: both, onto a lightmap value as R_LightPoint gives it (128 is Quake's full light).
float lightContrast();
float ambientFloor();
void  lightCurve(float* lightcolor);
// lightCap: vr_light_cap (0: off), the ceiling of the baked light in Quake's full light (after the contrast, brightest
// channel, hue kept); lightCapSoft: vr_light_cap_soft, 0 (hard) .. 1 (soft roll-off). capKey: both as one number (caches).
float lightCap();
float lightCapSoft();
float capKey();

// Lights given shadows this frame: dynamic ones, and map lights (vr_memstats).
void shadowCounts(int& dlights, int& mapLights);

// The views drawn since the last call whose world took its program without the lights' loop (VR_WorldUnlit; the perf
// recorder's "unlit" column), then 0 again.
int takeWorldUnlitViews();
// ... drawn split by surface (vr_gl_world_unlit 2, C4v: the "split" column), then 0 again.
int takeWorldSplitViews();

// vr_gles_readback_test's part: the shadow atlases' depth read by glGetTexImage and by its ES form (copied as bits
// to an R32UI texture), counted the same or not (nothing for an atlas not made).
void readbackTest(int& passed, int& failed);

// The load's prewarm (deeppc2): the shadow atlases made at the sizes the map's first shadow pass makes them at.
void prepareShadows();

// geomodphys: the shadow tiles drawn with the carved world's discard (a light reaching a carved box: its world casters
// less the world's faces in the boxes), counted since the start; the map lights' cached world depth drawn again for a
// new box (their tiles meeting it).
[[nodiscard]] int carvedShadowLights();
[[nodiscard]] int carvedShadowRedraws();

} // namespace qvr::lighting
