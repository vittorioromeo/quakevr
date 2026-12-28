// decls/ad_mon_hogreham.h -- the game functions of ad/ad_mon_hogreham.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_hogreham_melee (game::Ent);
void ad_hogreham_pain (game::Ent, game::Ent, game::Ent, float);
void ad_hogreham_die ();
void ad_hogreham_sound (game::Ent, float);
void ad_monster_hogreham ();
} // namespace qc
namespace qct
{
void ad_hogreham_melee ();
void ad_hogreham_pain ();
void ad_hogreham_die ();
void ad_hogreham_sound ();
void ad_monster_hogreham ();
} // namespace qct
