// decls/orig_mon_zombie.h -- the game functions of orig_mon_zombie.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void zombie_lurk ();
void ZombieGrenadeTouch ();
void ZombieFireGrenade (game::Ent, glm::vec3);
void zombie_missile ();
void zombie_lie (game::Ent);
void zombie_die (game::Ent);
void zombie_fall (game::Ent);
void zombie_pain (game::Ent, float);
float VR_Zombie_SawDown (game::Ent);
float VR_Zombie_SawHurt (game::Ent, float);
void zombie_wake (game::Ent);
void zombie_escape (game::Ent);
void zombie_lay12_pain (game::Ent, game::Ent, float);
void monster_zombie_precache ();
void monster_zombie ();
} // namespace qc
namespace qct
{
void zombie_lurk ();
void ZombieGrenadeTouch ();
void ZombieFireGrenade ();
void zombie_missile ();
void zombie_lie ();
void zombie_die ();
void zombie_fall ();
void zombie_pain ();
void VR_Zombie_SawDown ();
void VR_Zombie_SawHurt ();
void zombie_wake ();
void zombie_escape ();
void zombie_lay12_pain ();
void monster_zombie_precache ();
void monster_zombie ();
} // namespace qct
