// decls/copper_cu_m_zombie.h -- the game functions of copper/cu_m_zombie.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void cu_ZombieGrenadeTouch ();
void cu_ZombieFireGrenade (game::Ent, glm::vec3);
void cu_zombie_missile ();
float cu_zombie_forget (game::Fn, game::Fn);
void cu_zombie_try_stand (game::Ent, game::Fn);
void cu_zombie_knockdown (game::Ent);
void cu_zombie_pain (game::Ent, game::Ent, float);
void cu_zombie_die (game::Ent);
void cu_zombie_return ();
float cu_zombie_crucifix (game::Ent);
void cu_monster_zombie_spawn ();
void cu_monster_zombie_spawner ();
void cu_monster_zombie ();
} // namespace qc
namespace qct
{
void cu_ZombieGrenadeTouch ();
void cu_ZombieFireGrenade ();
void cu_zombie_missile ();
void cu_zombie_forget ();
void cu_zombie_try_stand ();
void cu_zombie_knockdown ();
void cu_zombie_pain ();
void cu_zombie_die ();
void cu_zombie_return ();
void cu_zombie_crucifix ();
void cu_monster_zombie_spawn ();
void cu_monster_zombie_spawner ();
void cu_monster_zombie ();
} // namespace qct
