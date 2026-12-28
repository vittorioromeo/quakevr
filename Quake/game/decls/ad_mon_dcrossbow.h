// decls/ad_mon_dcrossbow.h -- the game functions of ad/ad_mon_dcrossbow.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
float VR_ADKnightBoltSpeed ();
void ad_dcrossbow_shot (game::Ent);
void ad_dcrossbow_checkattack ();
void ad_dcrossbow_checkslide ();
void ad_dcrossbow_melee (game::Ent);
void ad_dcrossbow_checkmelee ();
void ad_dcrossbow_pain (game::Ent, game::Ent, game::Ent, float);
void ad_dcrossbow_die ();
void ad_dcrossbow_crossbow_sound (game::Ent);
void ad_monster_dcrossbow ();
} // namespace qc
namespace qct
{
void VR_ADKnightBoltSpeed ();
void ad_dcrossbow_shot ();
void ad_dcrossbow_checkattack ();
void ad_dcrossbow_checkslide ();
void ad_dcrossbow_melee ();
void ad_dcrossbow_checkmelee ();
void ad_dcrossbow_pain ();
void ad_dcrossbow_die ();
void ad_dcrossbow_crossbow_sound ();
void ad_monster_dcrossbow ();
} // namespace qct
