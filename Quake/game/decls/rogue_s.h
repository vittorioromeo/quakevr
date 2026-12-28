// decls/rogue_s.h -- the game functions of rogue_s_wrath.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
float isSpawnPointEmpty (game::Ent);
game::Ent overlord_find_dest3 ();
game::Ent overlord_find_dest ();
void overlord_teleport (game::Ent);
void overlord_smash ();
void overlord_melee ();
void overlord_missile ();
void overlord_pain (game::Ent, game::Ent, float);
void ol_toss (game::Ent, game::Str);
void monster_super_wrath (game::Ent);
void info_overlord_destination (game::Ent);
} // namespace qc
namespace qct
{
void isSpawnPointEmpty ();
void overlord_find_dest3 ();
void overlord_find_dest ();
void overlord_teleport ();
void overlord_smash ();
void overlord_melee ();
void overlord_missile ();
void overlord_pain ();
void ol_toss ();
void monster_super_wrath ();
void info_overlord_destination ();
} // namespace qct
