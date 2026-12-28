// decls/copper_cu_m_knight.h -- the game functions of copper/cu_m_knight.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void cu_knight_attack ();
void cu_knight_pain (game::Ent, game::Ent, float);
void cu_knight_die (game::Ent);
void cu_monster_knight_spawn ();
void cu_monster_knight_spawner ();
void cu_monster_knight ();
} // namespace qc
namespace qct
{
void cu_knight_attack ();
void cu_knight_pain ();
void cu_knight_die ();
void cu_monster_knight_spawn ();
void cu_monster_knight_spawner ();
void cu_monster_knight ();
} // namespace qct
