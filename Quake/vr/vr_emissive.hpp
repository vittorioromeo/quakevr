// vr_emissive.hpp -- things that glow light up what is round them, and look lit: monsters' glowing
// projectiles (hell knight flames, scrag spit, vore balls, enforcer and laser cannon lasers) carry
// coloured dynamic lights and flash where they hit (vr_projectile_lights); Rogue's lava nails burn
// bright, streak embers and light the room, the nearest vr_lavanail_lights of them; lightning beams
// light the room along their length (vr_beam_lights, a stream of flickering lights); torches and
// flames (static flame models) flicker a small warm light onto the room, the nearest
// vr_torch_lights in view (VR_TorchLights, round 17); the weapons' ammo screens
// cast a small light in their colour the way they face (vr_weapon_screen_light); the held weapons' dim fullbright
// texels (the shotgun's red sights) shine brighter, so that the bloom makes them glow
// (vr_weapon_glow); the lava nailguns (their lava ammo) glow from their barrels, dimmer in the holsters and on the
// floor (vr_lavagun_light, round 20). All small and unshadowed (lighting::dlightNoShadow); the "Off (Quake)" preset
// turns them off.

#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "gl_model.h"

namespace qvr
{
class SeatCtx;
}

namespace qvr::emissive
{

// vr_view.cpp, as a weapon's ammo screen is queued: its light, in front of the screen centred at
// `pos` and facing along `angles` (Quake angles; the readable side faces right x up).
void weaponScreenLight(int hand, const glm::vec3& pos, const glm::vec3& angles);
// (syncfix5) Another player's copy's held gun's (player entity `player`, 1..16, `hand` 0 off, 1 main): the same light,
// keys -0x5C60 .. -0x5C7F.
void otherWeaponScreenLight(int player, int hand, const glm::vec3& pos, const glm::vec3& angles);

// vr_view.cpp: a lava nailgun's glow (v_lava.mdl, v_lava2.mdl) at `pos`, `strength` of a held one's (the holstered
// and lying ones: vr_lavagun_light_idle; fading in and out as the gun morphs), for this frame. `index`: which gun
// (0, 1 the hands, then the holsters and the ones lying round, up to lavaGunLights).
inline constexpr int lavaGunLights = 16;
void                 lavaGunLight(int index, const glm::vec3& pos, float strength);

// Incandescent blades (vr_hotblade.cpp): the light blade `index` (0 .. hotBladeLights - 1) casts this frame from `pos`,
// in `color`, `strength` 0..2 (its glow times vr_hotblade_light; 0: none, its light put out), reaching `radius` units.
inline constexpr int hotBladeLights = 16;
void hotBladeLight(int index, const glm::vec3& pos, const glm::vec3& color, float strength, float radius);
// (syncfix5) Another player's copy's hot barrel in `hand` (player entity `player`, 1..16): the same light, keys -0x5A20
// .. -0x5A3F (lasting a frame: none cast, it goes out by itself).
void otherHotBarrelLight(int player, int hand, const glm::vec3& pos, const glm::vec3& color, float strength, float radius);
// Dwell's Crystal Lance charging (vr_lancecharge.cpp): player `player`'s (1..16: yours too) crystal tip in `hand` lit
// this frame, the same light, keys -0x5A40 .. -0x5A5F (lasting a frame).
void lanceChargeLight(int player, int hand, const glm::vec3& pos, const glm::vec3& color, float strength, float radius);
// ... an armed humanoid's (`index` 0..15, its charge's), keys -0x5A60 .. -0x5A6F.
void lancePropLight(int index, const glm::vec3& pos, const glm::vec3& color, float strength, float radius);

// A power-up's glow on you (vr_view.cpp powerupGlow: Quad's blue, the pentagram's red, the biosuit's green): light
// `index` (0, 1 the hands) this frame at `pos` in `color`, reaching `radius` units, `strength` 0..2 (0: put out).
// Unshadowed.
inline constexpr int powerupLights   = 2;
inline constexpr int powerupLightKey = -0x5980; // their dlights' keys: this - the index
void powerupLight(int index, const glm::vec3& pos, float strength, float radius, const glm::vec3& color);
// Another player's copy's (syncfix: player entity `player`, 1..16, `hand` 0 off, 1 main): keys after yours.
void otherPowerupLight(int player, int hand, const glm::vec3& pos, float strength, float radius, const glm::vec3& color);
void powerupGlowLight(int key, const glm::vec3& pos, float strength, float radius, const glm::vec3& color);

// The burning trees' lights (vr_treeboughs.cpp's blazes), for the current seat: two a tree, of the nearest
// vr_tree_burn_lights; keys this - slot * 2 - half.
inline constexpr int treeLightKey   = -0x5880;
inline constexpr int treeLightSlots = 8;
void                 treeFireLights(const SeatCtx& ctx); // each view frame, after the trees' (vr_view.cpp)

// Is `model` a lava nailgun's (its lava ammo's model)?
[[nodiscard]] bool isLavaGun(const qmodel_t* model);

// The game directory changed (VR_OnGameDirChanged): Mod_ResetAll reuses the models' slots for other models, and the
// files are another game's; the torches' lights (by entity, with the world they were placed in).
void onGameDirChanged();

// The torch lights lit in the current client's dynamic lights (VR_TorchLights'; splitscreen: each drawn seat's own),
// and the farthest of them from `eye` (vr_seat_render_test).
[[nodiscard]] int torchLightsLit(const glm::vec3& eye, float& farthest);

} // namespace qvr::emissive
