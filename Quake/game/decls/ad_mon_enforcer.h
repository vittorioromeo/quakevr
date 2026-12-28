// decls/ad_mon_enforcer.h -- the game functions of ad/ad_mon_enforcer.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_enforcer_fire (game::Ent);
void ad_defender_ssg ();
void ad_eliminator_fire (game::Ent);
void ad_enf_pain (game::Ent, game::Ent, game::Ent, float);
void ad_enf_die ();
void ad_monster_base_enforcer ();
void ad_monster_enforcer ();
void ad_monster_defender ();
void ad_monster_eliminator ();
} // namespace qc
namespace qct
{
void ad_enforcer_fire ();
void ad_defender_ssg ();
void ad_eliminator_fire ();
void ad_enf_pain ();
void ad_enf_die ();
void ad_monster_base_enforcer ();
void ad_monster_enforcer ();
void ad_monster_defender ();
void ad_monster_eliminator ();
} // namespace qct
