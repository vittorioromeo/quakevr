// decls/ad_mon_soldier.h -- the game functions of ad/ad_mon_soldier.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_army_fire ();
void ad_army_fire_rocket (game::Ent);
void ad_army_plasma_fire (game::Ent);
void ad_army_pain (game::Ent, game::Ent, game::Ent, float);
void ad_army_die ();
void ad_monster_army ();
void ad_monster_army_rocket ();
void ad_monster_army_grenade ();
void ad_monster_army_plasma ();
} // namespace qc
namespace qct
{
void ad_army_fire ();
void ad_army_fire_rocket ();
void ad_army_plasma_fire ();
void ad_army_pain ();
void ad_army_die ();
void ad_monster_army ();
void ad_monster_army_rocket ();
void ad_monster_army_grenade ();
void ad_monster_army_plasma ();
} // namespace qct
