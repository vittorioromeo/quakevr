// decls/orig_mon_soldier.h -- the game functions of orig_mon_soldier.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void army_pain (game::Ent, game::Ent, float);
void army_burst_round ();
void army_burst ();
void army_fire ();
void SoldierDrop ();
void army_die ();
void monster_army_precache ();
void monster_army ();
} // namespace qc
namespace qct
{
void army_pain ();
void army_burst_round ();
void army_burst ();
void army_fire ();
void SoldierDrop ();
void army_die ();
void monster_army_precache ();
void monster_army ();
} // namespace qct
