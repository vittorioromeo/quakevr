// decls/ad_mon_drole.h -- the game functions of ad/ad_mon_drole.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_drole_run ();
void ad_drole_claw (float);
void ad_drole_charge (game::Ent, float);
void ad_drole_melee ();
void ad_drole_fire (game::Ent);
void ad_drole_pain (game::Ent, game::Ent, game::Ent, float);
void ad_drole_die ();
void ad_monster_drole ();
} // namespace qc
namespace qct
{
void ad_drole_run ();
void ad_drole_claw ();
void ad_drole_charge ();
void ad_drole_melee ();
void ad_drole_fire ();
void ad_drole_pain ();
void ad_drole_die ();
void ad_monster_drole ();
} // namespace qct
