// decls/copper_cu_m_soldier.h -- the game functions of copper/cu_m_soldier.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void cu_army_pain (game::Ent self, game::Ent, float);
void cu_army_aim (game::Ent self);
void cu_army_fire ();
float cu_SoldierCheckAttack (game::Ent self);
void cu_army_die (game::Ent self);
void cu_monster_army_spawn ();
void cu_monster_army_spawner ();
void cu_monster_army ();
} // namespace qc
