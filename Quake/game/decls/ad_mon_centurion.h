// decls/ad_mon_centurion.h -- the game functions of ad/ad_mon_centurion.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_centurionhover (game::Ent);
void ad_cent_fire (game::Ent);
void ad_cent_pain (game::Ent, game::Ent, game::Ent, float);
void ad_cent_crash (game::Ent);
void ad_cent_die ();
void ad_monster_centurion ();
} // namespace qc
namespace qct
{
void ad_centurionhover ();
void ad_cent_fire ();
void ad_cent_pain ();
void ad_cent_crash ();
void ad_cent_die ();
void ad_monster_centurion ();
} // namespace qct
