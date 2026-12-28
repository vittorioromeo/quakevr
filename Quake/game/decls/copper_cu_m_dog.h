// decls/copper_cu_m_dog.h -- the game functions of copper/cu_m_dog.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void cu_dog_bite ();
void cu_Dog_JumpTouchGround (game::Ent);
void cu_Dog_JumpTouch ();
void cu_dog_airthink ();
void cu_dog_pain (game::Ent, game::Ent, float);
void cu_dog_die (game::Ent);
float cu_CheckDogMelee (game::Ent);
float cu_CheckDogJump (game::Ent);
float cu_DogCheckAttack (game::Ent);
void cu_monster_dog_spawn ();
void cu_monster_dog_spawner ();
void cu_monster_dog ();
} // namespace qc
namespace qct
{
void cu_dog_bite ();
void cu_Dog_JumpTouchGround ();
void cu_Dog_JumpTouch ();
void cu_dog_airthink ();
void cu_dog_pain ();
void cu_dog_die ();
void cu_CheckDogMelee ();
void cu_CheckDogJump ();
void cu_DogCheckAttack ();
void cu_monster_dog_spawn ();
void cu_monster_dog_spawner ();
void cu_monster_dog ();
} // namespace qct
