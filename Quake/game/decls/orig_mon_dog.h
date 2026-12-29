// decls/orig_mon_dog.h -- the game functions of orig_mon_dog.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void dog_bite ();
void Dog_JumpTouch ();
void dog_pain (game::Ent, game::Ent, float);
void dog_die (game::Ent self);
float CheckDogMelee (game::Ent self);
float CheckDogJump (game::Ent self);
float DogCheckAttack (game::Ent self);
void monster_dog (game::Ent self);
} // namespace qc
