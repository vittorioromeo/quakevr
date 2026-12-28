// decls/ad_mon_dguardquoth.h -- the game functions of ad/ad_mon_dguardquoth.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_dguardq_smashforward (game::Ent);
void ad_dguardq_meleesmash ();
void ad_dguardq_fireball (game::Ent);
void ad_dguardq_pain (game::Ent, game::Ent, game::Ent, float);
void ad_dguardq_die ();
void ad_dguardq_sword_sound (game::Ent);
void ad_monster_death_guard ();
} // namespace qc
namespace qct
{
void ad_dguardq_smashforward ();
void ad_dguardq_meleesmash ();
void ad_dguardq_fireball ();
void ad_dguardq_pain ();
void ad_dguardq_die ();
void ad_dguardq_sword_sound ();
void ad_monster_death_guard ();
} // namespace qct
