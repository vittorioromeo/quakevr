// decls/copper_cu_m_tarbaby.h -- the game functions of copper/cu_m_tarbaby.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void cu_tbaby_idle (game::Ent);
float cu_tar_visible (game::Ent, game::Ent);
float cu_Tar_Max ();
void cu_Tar_Forget ();
void cu_Tar_JumpTouchGround (game::Ent);
void cu_Tar_JumpTouch ();
void cu_tbaby_pain (game::Ent, game::Ent, float);
float cu_tbaby_check_attack (game::Ent);
void cu_monster_tarbaby_spawn ();
void cu_monster_tarbaby_spawner ();
void cu_monster_tarbaby ();
} // namespace qc
namespace qct
{
void cu_tbaby_idle ();
void cu_tar_visible ();
void cu_Tar_Max ();
void cu_Tar_Forget ();
void cu_Tar_JumpTouchGround ();
void cu_Tar_JumpTouch ();
void cu_tbaby_pain ();
void cu_tbaby_check_attack ();
void cu_monster_tarbaby_spawn ();
void cu_monster_tarbaby_spawner ();
void cu_monster_tarbaby ();
} // namespace qct
