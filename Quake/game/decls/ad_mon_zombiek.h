// decls/ad_mon_zombiek.h -- the game functions of ad/ad_mon_zombiek.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_zombiek_melee (game::Ent);
void ad_zombiek_JumpTouch ();
void ad_zombiek_pain (game::Ent, game::Ent, float);
void ad_zombiek_wakeup ();
void ad_zombiek_onground (game::Ent, float);
void ad_zombiek_knockdown (game::Ent);
void ad_zombiek_sound (game::Ent, float);
void ad_zombiek_die ();
void ad_monster_zombiek ();
} // namespace qc
namespace qct
{
void ad_zombiek_melee ();
void ad_zombiek_JumpTouch ();
void ad_zombiek_pain ();
void ad_zombiek_wakeup ();
void ad_zombiek_onground ();
void ad_zombiek_knockdown ();
void ad_zombiek_sound ();
void ad_zombiek_die ();
void ad_monster_zombiek ();
} // namespace qct
