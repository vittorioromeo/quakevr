// decls/orig_mon_fish.h -- the game functions of orig_mon_fish.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void fish_melee ();
void fish_die (game::Ent);
void fish_pain (game::Ent, float);
void monster_fish (game::Ent);
} // namespace qc
namespace qct
{
void fish_melee ();
void fish_die ();
void fish_pain ();
void monster_fish ();
} // namespace qct
