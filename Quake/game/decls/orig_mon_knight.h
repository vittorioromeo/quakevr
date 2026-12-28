// decls/orig_mon_knight.h -- the game functions of orig_mon_knight.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void kn_idle_sound (game::Ent);
void knight_pain (game::Ent, game::Ent, float);
void knight_die ();
void knight_pause (game::Ent);
void knight_pause1 (game::Ent);
void monster_knight ();
} // namespace qc
namespace qct
{
void kn_idle_sound ();
void knight_pain ();
void knight_die ();
void knight_pause ();
void knight_pause1 ();
void monster_knight ();
} // namespace qct
