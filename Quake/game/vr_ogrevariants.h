// vr_ogrevariants.h -- the ogres of the add-ons that become the armed ogre with vr_agogre (docs/vr-port/ARMED_MONSTERS.md,
// "The add-ons' ogres"): what each holds and keeps. VR_HUM_Replace's variants (.vr_hum_variant) from 10 on; 1..9 are
// AD's soldiers and knights (vr_humrepl.cpp).
#pragma once

#include "game_ent.h"

namespace armed
{
inline constexpr float ogreCleaver = 10.0f; // AD's hunter ogre (monster_hogre)
inline constexpr float ogreHammer = 11.0f; // ... (monster_hogreham)
inline constexpr float ogreMace = 12.0f; // ... (monster_hogremac)
inline constexpr float ogreFlak = 13.0f; // AD's and Quoth's (monster_ogre_flak; AD's spawnflag 2)
inline constexpr float ogreAd = 14.0f; // AD's own plain ogre (ad_monster_ogre: a map's is id's)
inline constexpr float ogreMarksman = 15.0f; // id's, Honey's, MG1's (monster_ogre_marksman)
inline constexpr float ogreRocket = 16.0f; // MG3's (monster_ogre_rocket)
inline constexpr float ogreBoss = 17.0f; // Rogue's multi-grenade ogre (monster_ogre, spawnflag 2)

struct OgreVariant
{
	float variant;
	const char* classname; // what a map calls it
	int code, code2; // the armed codes of its right hand's weapon and its left's (0: empty)
	bool rollsLeft; // its empty left hand by the loadout rules
	float health; // AD's, where the map gives none (0: id's, whatever the map says)
	float rockets; // in the backpack of one that wears none (a melee weapon alone), as AD's drops
	const char* death; // its line when it kills a player ("": the ogre's)
};

// Variant `v`'s row, or null: not an ogre's.
[[nodiscard]] const OgreVariant* ogreVariant (float v);
} // namespace armed
