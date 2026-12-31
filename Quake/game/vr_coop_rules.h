// Campaign co-op only. Decisions about loot are made once, when the player dies.
#pragma once
#include "game_types.h"
#include "vr/cvars/vr_cvars_mp.hpp"

namespace cooprules
{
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
