// vr_ao.hpp -- dynamic ambient occlusion (round 20; ROUND20.md (removed 2026-10-06; git history), "Dynamic ambient occlusion").
//
// The static world has its ambient occlusion baked (ericw-tools' -dirt in the relight) and models get the world's
// occlusion through their ambient cube (vr_ambient.cpp). What moves has none; three cheap world-space terms (the same
// in both eyes: no screen-space pass) add it:
// - Ellipsoids round monsters, items, gibs, heads, backpacks and your body's parts (vr_ao_dynamic): each frame the
//   nearest 64 occluders (their frame's box, oriented and scaled as drawn; your body from its posed bones) go to the
//   shaders in a small uniform block, binned per eye into the light clusters' 32 x 16 screen tiles and 32 depth
//   slices. The world and model shaders darken the baked light (and the models' own) by each one's analytic
//   occlusion (a sphere's form factor in the ellipsoid's unit-sphere space), fading out at vr_ao_dynamic_range radii.
//   An occluder never darkens its own model (a group id per model; your body, hands and weapons are one group).
// - Boxes round brush models (vr_ao_brush): doors, lifts, platforms, trains, the item boxes; the form factor of the
//   box's faces seen from the pixel (Lambert's polygon formula). Brush models cast no shadows and no -dirt in the
//   map's lighting unless the mapper set "_shadow" (ericw-tools' ltface.cc), so they get it wherever they are; those
//   with "_shadow" only as far as they have moved from where the map lit them.
// - Per-vertex occlusion baked into every Quake model (.mdl) as it loads (vr_ao_models): for each pose, rays from each
//   vertex over its hemisphere against the model's own triangles (armpits, under guns, weapon grooves), kept in the
//   pose buffer's spare byte, applied to the model's own light (half to dynamic lights). Baked on a worker thread
//   (the model has none for the first second or two), cached per model.
// The GPU side is in shaders/lighting/ao.glsl (AOBlock and DynamicAO).

#pragma once

struct entity_s;

// The engine's calls (VR_AliasVertexAO, VR_AliasAO, VR_BrushAOSelf) are declared in vr_api_render.h.


namespace qvr::ao
{

// The game directory changed (VR_OnGameDirChanged): Mod_ResetAll reuses the models' slots for other models, and the
// files are another game's; the baked occlusion by model name, the brush models' by model, the frame's occluders dropped.
void onGameDirChanged();

void init();
// Host_Shutdown (VR_ClientShutdown): the bake worker stopped and joined (a bake under way given up).
void shutdown();

// VR_PushMapLights (each eye's R_PushDlights): the occluders, chosen once a frame, binned into this eye's tiles and
// bound as the shaders' uniform block (binding 2). Always binds one (empty when off).
void upload();

// vr_ao_seat_test (aoseat; vr_ao_seat_test.cpp): seat `s`'s occluders as last chosen (each seat's own, round its own
// view): up to `max` of their owners and groups (playerGroup: the seat's own body's shapes) into `out`, the view they
// were chosen round into `eye`, the frame they were chosen in into `frame` (-1: never); their count.
inline constexpr float playerGroup = 1.f;
struct SeatOccluder
{
    const struct entity_s* owner;
    float                  group;
    float                  low; // its lowest point's height (aoseat2: a body's standing shape on its own floor)
};
[[nodiscard]] int seatOccluders(int s, SeatOccluder* out, int max, float eye[3], int& frame);
void              registerSeatTest(); // vr_ao_seat_test (vr_main.cpp's commands)
void              seatTestFrame();    // its step, once a host frame (the seats' test frame, vr_seatplay.cpp)

// The load's last frame behind the loading screen (VR_SignonPrewarm): the bakes finished so far taken in, their models'
// vertex buffers built again now, not in the first frame drawn (upload's: 17-35 ms after a cold load).
void integrateFinished();

// The bakes under way waited for, then taken in (vr_ao_finish; a place's picture made in advance).
void finish();

// The background warm-up's (vr_warmup.cpp, a pool thread): a .mdl's bake made and written to the disk cache unless its
// file is there, exactly as a load's would be: its poses in order (`verts`: numposes x numverts trivertx_t, 4 bytes
// each), its triangles' vertices (`tris`: 3 a triangle, in the file's order), its scale and origin.
// 1 baked and queued for writing, 0 already there, -1 not made (vr_ao_cache 0, not bakeable, stopped).
// The bakes' version (their disk folder's: the warm-up's done list is kept per version).
[[nodiscard]] int bakeVersion();

[[nodiscard]] int warmBake(
    const char*          name,
    int                  numverts,
    int                  numposes,
    const unsigned char* verts,
    const int*           tris,
    int                  numtris,
    const float*         scale,
    const float*         origin);

} // namespace qvr::ao
