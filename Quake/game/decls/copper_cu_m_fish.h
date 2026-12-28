// decls/copper_cu_m_fish.h -- the game functions of copper/cu_m_fish.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void cu_fish_melee ();
float cu_fish_checkdash (game::Ent);
void cu_fish_checkcontinuedash ();
void cu_f_dash (game::Ent);
void cu_f_attack ();
void cu_fish_pain (game::Ent, game::Ent, float);
void cu_fish_throwgib (game::Ent);
void cu_fish_gib (game::Ent);
void cu_fish_die (game::Ent);
float cu_fish_check_attack ();
void cu_monster_fish_spawn ();
void cu_monster_fish_spawner ();
void cu_monster_fish ();
} // namespace qc
namespace qct
{
void cu_fish_melee ();
void cu_fish_checkdash ();
void cu_fish_checkcontinuedash ();
void cu_f_dash ();
void cu_f_attack ();
void cu_fish_pain ();
void cu_fish_throwgib ();
void cu_fish_gib ();
void cu_fish_die ();
void cu_fish_check_attack ();
void cu_monster_fish_spawn ();
void cu_monster_fish_spawner ();
void cu_monster_fish ();
} // namespace qct
