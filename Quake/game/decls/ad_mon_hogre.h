// decls/ad_mon_hogre.h -- the game functions of ad/ad_mon_hogre.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_hogre_melee (game::Ent);
void ad_hogre_pain (game::Ent, game::Ent, game::Ent, float);
void ad_hogre_die ();
void ad_hogre_sound (game::Ent, float);
void ad_hogre_wakeup1 ();
void ad_monster_hogre ();
} // namespace qc
namespace qct
{
void ad_hogre_melee ();
void ad_hogre_pain ();
void ad_hogre_die ();
void ad_hogre_sound ();
void ad_hogre_wakeup1 ();
void ad_monster_hogre ();
} // namespace qct
