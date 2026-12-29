// decls/orig_mon_demon.h -- the game functions of orig_mon_demon.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void demon1_pain (game::Ent, game::Ent, float);
void demon_die (game::Ent self);
void Demon_MeleeAttack ();
void monster_demon1 (game::Ent self);
float CheckDemonMelee (game::Ent self);
float CheckDemonJump (game::Ent self);
float DemonCheckAttack (game::Ent self);
void Demon_Melee (float);
void Demon_JumpTouch ();
} // namespace qc
