#pragma once

// vr_ad.hpp -- Arcane Dimensions support, the engine's side (docs/vr-port/ARCANE_DIMENSIONS.md, sections 5 and 15):
// AD's release checked (the latest only), AD's folder supplying only its own files, the "AD rules" switch set before
// each map spawns, and which version of a shared classname spawns in a map played by AD's rules. Everything AD-specific
// in the engine is here; the engine's own files call it at a few places marked "AD support".

struct edict_s;

namespace qvr::ad
{

// AD's small player pellets use MOVETYPE_FLY and still need model/corpse impacts.
[[nodiscard]] bool precisePellet(const edict_s* ent);

// A monster AD puts half inside the map on purpose, to stay there: the fishing ogre in its sitting pose (its model
// mon_ogrefish.mdl; ad_ogre_fishsetup moves it 36 forward and 24 down from where it dropped, onto the edge of its ledge,
// its box in the rock under it). vr_unstick_monsters leaves it there (else it moved it off the ledge into the air).
[[nodiscard]] bool sitsInTheMap(const edict_s* ent);

// A crawler AD hangs from the ceiling until it wakes (spider, swampling, voreling with the ceiling spawnflag 4: AD
// moves it up to the ceiling over it and gives it FL_FLY; its wakeup clears both and drops it). Its hull (and on a
// sloped or uneven ceiling its box) is in the ceiling there: vr_unstick_monsters leaves it (else it moved it 32 units
// down, hanging in the air under its ceiling: ad_swampy's spiders, unstickchurn in ROUND27).
[[nodiscard]] bool onItsCeiling(const edict_s* ent);

// Spawn menus: AD data mounted, model present, content scope; rulesOnly marks weapon upgrade scope.
[[nodiscard]] bool spawnAvailable(const char* model, bool rulesOnly = false);

// The campaign table's index of Arcane Dimensions (vr_gamedir.cpp campaigns[]).
inline constexpr int campaignIndex = 6;

// 1 when <folder> (an AD installation that inspectPack accepted) is the latest release, AD 1.80 patch 1 ("1.81");
// 3 when it is another version (said once in the console, with what to install instead).
[[nodiscard]] int versionStatus(const char* folder);

// True when AD's folder must not supply `filename` (vr_gamedir.cpp VR_SkipSearchPath): a file an official pak has
// too (id1's always; Hipnotic's and Rogue's while that pack is installed), AD's progs and its own quake.rc.
[[nodiscard]] bool skipInFolder(const char* filename);

// The same while AD is not the active campaign (its folder mounted under the active one's, decision 16): only its
// models, sounds, HUD icons and brush models, never its maps, skies, textures, effect files or menu art.
[[nodiscard]] bool skipOutside(const char* filename);

// AD's folder is on the search path (the AD campaign, or its data in another campaign): its ruleset can be detected.
[[nodiscard]] bool folderMounted();
// SV_SpawnServer, before the map's entities spawn (VR_OnSpawnServerBeforeLoad), after its ruleset is found
// (vr_rules.cpp): vr_ad_rules and vr_ad_mounted for this map.
void beforeLoad();

// The client's view of whether AD's data is in play in the game it is in (the wrist's AD page): vr_ad_mounted with a
// local server; on a remote one the server's (STAT_QVR_ADHUD's ADHUD_DATA bit), not this client's last local map's.
[[nodiscard]] bool clientDataInPlay();

// vr_ad_info: the data, the rules and the spawns of the map now running; vr_ad_tint_info (tintInfo).
void registerCommands();

// vr_ad_tint_info: AD's screen tint, asked for (STAT_QVR_ADTINT/ADTINTDEN) and drawn (VR_AD_TintBlend).
void tintInfo();

// vr_ad_skyfog_info: AD's sky fog as the client has it (STAT_QVR_ADSKYFOG, density + 1) and as drawn (VR_AD_SkyFog).
void skyFogInfo();

} // namespace qvr::ad
