// decls/ad_mon_swampling.h -- the game functions of ad/ad_mon_swampling.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_swampling_runpause ();
void ad_swampling_checkpause (float);
void ad_swampling_spitacid (game::Ent, float);
void ad_swampling_melee ();
void ad_swampling_JumpTouch ();
void ad_swampling_droptouch (game::Ent);
void ad_swampling_wakeup (game::Ent);
void ad_swampling_growangle (game::Ent);
void ad_swampling_grow (game::Ent);
void ad_swampling_pain (game::Ent, game::Ent, game::Ent, float);
void ad_swampling_die ();
void ad_monster_swampling ();
} // namespace qc
namespace qct
{
void ad_swampling_runpause ();
void ad_swampling_checkpause ();
void ad_swampling_spitacid ();
void ad_swampling_melee ();
void ad_swampling_JumpTouch ();
void ad_swampling_droptouch ();
void ad_swampling_wakeup ();
void ad_swampling_growangle ();
void ad_swampling_grow ();
void ad_swampling_pain ();
void ad_swampling_die ();
void ad_monster_swampling ();
} // namespace qct
