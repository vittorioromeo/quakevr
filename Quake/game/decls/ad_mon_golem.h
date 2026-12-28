// decls/ad_mon_golem.h -- the game functions of ad/ad_mon_golem.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_golem_ai_walk ();
void ad_golem_ai_run ();
void ad_golem_mcharge (game::Ent, float);
void ad_golem_footstomp (game::Ent);
void ad_golem_melee (game::Ent);
void ad_golem_rockstorm (game::Ent);
void ad_golem_magtime (game::Ent);
void ad_golem_pain (game::Ent, game::Ent, game::Ent, float);
void ad_golem_die ();
void ad_golem_birth (game::Ent);
void ad_golem_wakefinished (game::Ent);
void ad_golem_wakeup (game::Ent);
void ad_golem_statue (game::Ent);
void ad_monster_golem ();
} // namespace qc
namespace qct
{
void ad_golem_ai_walk ();
void ad_golem_ai_run ();
void ad_golem_mcharge ();
void ad_golem_footstomp ();
void ad_golem_melee ();
void ad_golem_rockstorm ();
void ad_golem_magtime ();
void ad_golem_pain ();
void ad_golem_die ();
void ad_golem_birth ();
void ad_golem_wakefinished ();
void ad_golem_wakeup ();
void ad_golem_statue ();
void ad_monster_golem ();
} // namespace qct
