// decls/rogue_morph.h -- the game functions of rogue_morph.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void morph_mface (game::Ent);
void morph_stab2 ();
void morph_smack ();
void morph_attack ();
void morph_fire (game::Ent);
void morph_pain (game::Ent, game::Ent, float);
void morph_die (game::Ent);
void morph_setup (game::Ent);
void morph_wake (game::Ent self);
void morph_use (game::Ent self);
void morph_teleport (game::Ent self);
void monster_morph (game::Ent self);
} // namespace qc
