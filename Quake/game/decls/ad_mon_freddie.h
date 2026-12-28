// decls/ad_mon_freddie.h -- the game functions of ad/ad_mon_freddie.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_fred_fireweapon (game::Ent, glm::vec3);
void ad_fred_standfire (game::Ent, glm::vec3);
void ad_fred_runframe ();
void ad_fred_run ();
void ad_fred_blade (float);
void ad_fred_pain (game::Ent, game::Ent, game::Ent, float);
void ad_fred_explode ();
void ad_fred_die ();
void ad_monster_freddie ();
void ad_monster_edie ();
} // namespace qc
namespace qct
{
void ad_fred_fireweapon ();
void ad_fred_standfire ();
void ad_fred_runframe ();
void ad_fred_run ();
void ad_fred_blade ();
void ad_fred_pain ();
void ad_fred_explode ();
void ad_fred_die ();
void ad_monster_freddie ();
void ad_monster_edie ();
} // namespace qct
