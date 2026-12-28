// decls/ad_mon_knight.h -- the game functions of ad/ad_mon_knight.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_knight_melee (game::Ent);
void ad_knight_pain (game::Ent, game::Ent, game::Ent, float);
void ad_knight_die ();
void ad_knight_sword_sound (game::Ent);
void ad_knight_aistates (game::Ent);
void ad_knight_wakeup (game::Ent);
void ad_knight_statue (game::Ent);
void ad_monster_knight ();
} // namespace qc
namespace qct
{
void ad_knight_melee ();
void ad_knight_pain ();
void ad_knight_die ();
void ad_knight_sword_sound ();
void ad_knight_aistates ();
void ad_knight_wakeup ();
void ad_knight_statue ();
void ad_monster_knight ();
} // namespace qct
