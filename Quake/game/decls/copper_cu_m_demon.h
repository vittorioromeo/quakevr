// decls/copper_cu_m_demon.h -- the game functions of copper/cu_m_demon.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void cu_demon1_pain (game::Ent, game::Ent, float);
void cu_demon_die (game::Ent);
void cu_demon1_airthink ();
void cu_Demon_JumpTouchGround (game::Ent);
void cu_Demon_JumpTouch ();
void cu_Demon_Jump (game::Ent);
float cu_Demon_JumpSweep (game::Ent, glm::vec3, float);
float cu_CheckDemonJumpClearance (game::Ent, glm::vec3);
float cu_CheckDemonJump (game::Ent);
float cu_CheckDemonMelee (game::Ent);
void cu_Demon_Melee (float);
float cu_DemonCheckAttack (game::Ent);
void cu_monster_demon_spawn ();
void cu_monster_demon_spawner ();
void cu_monster_demon1 ();
} // namespace qc
namespace qct
{
void cu_demon1_pain ();
void cu_demon_die ();
void cu_demon1_airthink ();
void cu_Demon_JumpTouchGround ();
void cu_Demon_JumpTouch ();
void cu_Demon_Jump ();
void cu_Demon_JumpSweep ();
void cu_CheckDemonJumpClearance ();
void cu_CheckDemonJump ();
void cu_CheckDemonMelee ();
void cu_Demon_Melee ();
void cu_DemonCheckAttack ();
void cu_monster_demon_spawn ();
void cu_monster_demon_spawner ();
void cu_monster_demon1 ();
} // namespace qct
