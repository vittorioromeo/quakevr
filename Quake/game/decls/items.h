// decls/items.h -- the game functions of items.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void VRItemPickupHaptic (game::Ent);
void SUB_regen (game::Ent);
void noclass (game::Ent);
float IsAmmoBox (game::Ent);
float ShouldDropImpl (float, float);
float ShouldDropEnemyWpn (float);
float ShouldDropAmmoBox (float);
void SpawnAmmoBoxWeaponsImpl (game::Ent, game::Ent);
void VR_AmmoBox_Roll (game::Ent, game::Ent);
void SpawnAmmoBoxWeapons (game::Ent);
void VRScalePickup (game::Ent);
void VRFloatPickup (game::Ent);
void PlaceItem ();
void VRBoxObjectNow (game::Ent);
float VRPlaceItemNow ();
void StartItem (game::Ent);
float T_Heal (game::Ent, float, float);
void item_health (game::Ent);
void health_touch ();
void item_megahealth_rot (game::Ent);
float VR_Armor_Tier (game::Ent);
void armor_touch ();
void impl_equipment_item (game::Ent, game::Str, float);
float VR_PickupObj_Enabled (game::Ent);
float VR_Armor_IsShard (game::Ent);
float VR_Armor_IsBetter (game::Ent, game::Ent);
float VR_Armor_PointAtTorso (game::Ent, glm::vec3);
float VR_Armor_AtTorso (game::Ent, game::Ent, float, game::Ent);
void VR_PickupObj_Return (game::Ent);
void VR_PickupObj_Regen (game::Ent);
void VR_PickupObj_Taken (game::Ent);
float VR_Armor_LetGo (float, game::Ent);
void VR_PickupObj_Holster (float, game::Ent);
void VR_Armor_HeldFrame (game::Ent, float, game::Ent);
void VR_PickupObj_WeaponTouch ();
void VR_PickupObj_Handtouch ();
void VR_PickupObj_Mark (game::Ent, float);
void VR_PickupObj_Place (game::Ent);
void impl_equipment_armor (game::Ent, float);
void item_armor1 (game::Ent);
void item_armor2 (game::Ent);
void item_armorInv (game::Ent);
void item_armorinv ();
void bound_other_ammo ();
void weapon_touch ();
void VR_WeaponPickup_Centre (game::Ent);
void weapon_item_think (game::Ent);
void VR_WeaponPickup_SetModel (game::Ent, game::Str, float);
void impl_weapon_item (game::Ent, game::Str, float);
void weapon_shotgun (game::Ent);
void weapon_supershotgun (game::Ent);
void weapon_nailgun (game::Ent);
void weapon_supernailgun (game::Ent);
void weapon_grenadelauncher (game::Ent);
void weapon_rocketlauncher (game::Ent);
void weapon_lightning (game::Ent);
void ammo_touch ();
void PlacedItem ();
void forcegrabbable_item_reposition (game::Ent, float);
void forcegrabbable_item_think (game::Ent);
void MakeItemGrabbable (game::Ent);
void AfterPlacementAmmoBox (game::Ent);
void AfterPlacementHealthBox (game::Ent);
void impl_item_ammo_pickup (game::Ent, game::Str, game::Str, float, float, float, glm::vec3);
void item_shells (game::Ent);
void item_spikes (game::Ent);
void item_lava_spikes (game::Ent);
void item_rockets (game::Ent);
void item_multi_rockets (game::Ent);
void item_cells (game::Ent);
void item_plasma (game::Ent);
void key_touch ();
float VR_KeyStyle (game::Ent);
void key_setsounds (game::Ent);
void item_key1 (game::Ent);
void item_key2 (game::Ent);
void sigil_touch (game::Ent);
void item_sigil (game::Ent);
void powerup_touch ();
void item_artifact_invulnerability (game::Ent);
void item_artifact_envirosuit (game::Ent);
void item_artifact_invisibility (game::Ent);
void item_artifact_super_damage (game::Ent);
float Backpack_HasAmmo (game::Ent);
void BackpackTouch ();
void backpack_think (game::Ent);
void DropBackpack (game::Ent);
void Backpack_Setup (game::Ent, float);
} // namespace qc
