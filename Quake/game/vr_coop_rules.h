// Campaign loot is decided once, on death. The death mode also applies to Survival Arena.
#pragma once
#include "game_types.h"
#include "vr/cvars/vr_cvars_mp.hpp"

namespace cooprules
{
enum class DeathMode
{
	Immediate,
	Incapacitation,
	Spectate
};
bool multiplayer ();
DeathMode deathMode ();
bool down (game::Ent player);
void releaseBody (game::Ent player);
void disconnect (game::Ent player);
void deathFrame ();
enum Keep
{
	respawning = 1,
	weapons = 2,
	ammo = 4
};
bool active ();
int deathRules ();
bool sharedKey (float iid);
void takeKey (float iid);
void spendKey (float iid);
void giveKeys (game::Ent p);
float respawnDelay (game::Ent item); // (items.cpp)
} // namespace cooprules
