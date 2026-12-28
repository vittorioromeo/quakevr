// decls/orig_mon_demon.h -- the game functions of orig_mon_demon.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void demon1_pain (game::Ent, game::Ent, float);
void demon_die (game::Ent);
void Demon_MeleeAttack ();
void monster_demon1 (game::Ent);
float CheckDemonMelee (game::Ent);
float CheckDemonJump (game::Ent);
float DemonCheckAttack (game::Ent);
void Demon_Melee (float);
void Demon_JumpTouch ();
} // namespace qc
namespace qct
{
void demon1_pain ();
void demon_die ();
void Demon_MeleeAttack ();
void monster_demon1 ();
void CheckDemonMelee ();
void CheckDemonJump ();
void DemonCheckAttack ();
void Demon_Melee ();
void Demon_JumpTouch ();
} // namespace qct
