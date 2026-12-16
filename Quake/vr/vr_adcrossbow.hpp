// vr_adcrossbow.hpp -- AD support: the crossbow knight's crossbow in a hand, firing as a crossbow (ROUND22 "AD
// crossbow: the bolt laid and fired, the bow animated"; vr_adgun_crossbow_anim):
// - A bolt (AD's progs/proj_bolt1.mdl, the projectile's own model and size) lies in its groove while it is ready to
//   shoot, its back on the string at the latch, along the rail. Fired, it is gone from there (the shot leaves from that
//   very spot: QC VR_ADGun_FireCrossbow); the next one morphs in (the ammo morph's seam: vr_weapon_morph_time's) as the
//   gun is ready again (vr_adgun_crossbow_refire), none once the crossbow is empty.
// - The string and the bow's limbs: two more frames of the gun's model (vr_adguns.cpp turns AD's file and adds them:
//   released, the string straight between the limb tips sprung forward; and the snap past it), blended by the engine
//   as any frames (r_alias.c VR_AliasPoseOverride): a shot snaps the string forward, the limbs flex and wobble back to
//   rest, then the string is drawn back to the latch before the next bolt comes. Cheap: two poses, the GPU's blend.
// Tests: vr_adgun_crossbow_anim_at <s> holds the hands' crossbows <s> after a shot (a frame strip; -1 off);
// vr_adgun_crossbow_info prints each hand's bolt, muzzle and where the shot leaves from (Debug > AD Monsters).

#pragma once

#include <glm/vec3.hpp>
#include "vr_view.hpp"

namespace qvr::adcrossbow
{

// QVR_SVC_FIRED for the player's hand `hand` (vr_weaponfx.cpp playerFired).
void fired(int hand);

// Where hand `hand`'s shot leaves from: its crossbow's bolt's middle as drawn, from the muzzle in the shot's frame
// (forward, right, up), as of the last frame drawn; zero (the muzzle) without one. Sent with the move (VrMove::launchOfs
// -> QC .launchofs, .offlaunchofs), so the shot follows the bolt however the crossbow is posed.
[[nodiscard]] glm::vec3 launchOffset(int hand);

// Every frame, the guns placed: the hands' crossbows' frames and their bolts.
void frame(view::ViewEntity (&weapons)[2], view::ViewEntity (&bolts)[2]);

// A new map, a disconnect.
void clear();

// vr_adgun_crossbow_info.
void registerCommands();

// The next bolt's sound precached (with the game's sounds: vr_main.cpp).
void prepare();

} // namespace qvr::adcrossbow
