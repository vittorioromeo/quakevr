// decls/ad_mon_steelclaw.h -- the game functions of ad/ad_mon_steelclaw.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_steelc_runpause ();
void ad_steelc_checkpause (float);
void ad_steelc_melee ();
void ad_steelc_JumpTouch ();
void ad_steelc_pain (game::Ent, game::Ent, game::Ent, float);
void ad_steelc_die ();
void ad_monster_steelclaw ();
} // namespace qc
namespace qct
{
void ad_steelc_runpause ();
void ad_steelc_checkpause ();
void ad_steelc_melee ();
void ad_steelc_JumpTouch ();
void ad_steelc_pain ();
void ad_steelc_die ();
void ad_monster_steelclaw ();
} // namespace qct
