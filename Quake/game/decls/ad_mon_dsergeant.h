// decls/ad_mon_dsergeant.h -- the game functions of ad/ad_mon_dsergeant.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_CheckForSergeantCharge (game::Ent);
void ad_dsergeant_charging ();
void ad_dsergeant_melee (game::Ent);
void ad_SergMissile (game::Ent);
void ad_dsergeant_pain (game::Ent, game::Ent, game::Ent, float);
void ad_dsergeant_die ();
void ad_dsergeant_sword_sound (game::Ent);
void ad_dsergeant_grunt_sound (game::Ent, float);
void ad_monster_dsergeant ();
} // namespace qc
namespace qct
{
void ad_CheckForSergeantCharge ();
void ad_dsergeant_charging ();
void ad_dsergeant_melee ();
void ad_SergMissile ();
void ad_dsergeant_pain ();
void ad_dsergeant_die ();
void ad_dsergeant_sword_sound ();
void ad_dsergeant_grunt_sound ();
void ad_monster_dsergeant ();
} // namespace qct
