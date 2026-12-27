// vr_achieve.h -- the rerelease's Steam achievements, awarded where and as id's own game code does (their GPL QuakeC:
// github.com/id-Software/quake-rerelease-qc, every ACH_ in quakec, _hipnotic, _rogue, _mg1, _mg3): the same names, the
// same conditions, told to the same players. The client passes them to Steam (vr/vr_achievements.cpp).
//
// Only in id's own campaigns and on id's own maps (the campaign's or id1's pak0/pak1): never on Quake VR's maps, a map
// package's or a loose .bsp. id's "campaign" cvar (its menu's New Game, not a multiplayer match) is "not deathmatch" here.
//
// Pacifist's "fired_weapon" (id: any attack with ammo but the axe's; its comment: 'emphasis on "fist"') is here any shot of
// a gun, launcher or thrower. A blow never counts, whatever deals it: fist, kick, a gun's butt, axe, sword, crowbar,
// hammer, chainsaw; nor does a thing thrown by hand.
#pragma once

#include "game_ent.h"

namespace achieve
{

// Where the player is: what the conditions ask of the level.
struct Level
{
	int campaign; // vr_campaign_registry.cpp's index
	const char* map;
	const char* next; // the level that follows, as it ends
	float skill;
	bool story; // id's "campaign"
};

void spawned (game::Ent player); // (PutClientInServer)
void shot (game::Ent shooter, float wid);
void hurt (game::Ent targ, float take); // (T_Damage, as the health goes)

void secret (game::Ent player);
void message (game::Ent player, game::Str text); // a trigger's, shown to him: two of them are finds
void monsterKilled (game::Ent targ, game::Ent attacker);
void bolt (game::Ent shambler); // it cast its lightning
void shamblerHit (game::Ent targ, game::Ent inflictor, game::Ent attacker, float take, bool melee); // it lives
void discharge (game::Ent attacker); // his underwater lightning killed another player
void levelEnd ();
void finale (const char* map, const char* name, const char* nightmare); // a campaign's last scene
void bloodyNightmare ();

// Tests (vr_achieve_test.cpp): what would be told is only counted while one of these stands.
struct Told
{
	const char* name[16];
	game::Ent to[16] {}; // world: everyone
	int count;
};
Told*& testSink ();
void levelEndOf (const Level& level);

} // namespace achieve
