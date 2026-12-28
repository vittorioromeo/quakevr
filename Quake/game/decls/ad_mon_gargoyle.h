// decls/ad_mon_gargoyle.h -- the game functions of ad/ad_mon_gargoyle.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_gargoylewings (game::Ent);
void ad_garg_fbthrow (game::Ent);
void ad_garg_fbfinish (game::Ent);
void ad_garg_fbupdate (game::Ent, float, glm::vec3);
void ad_gargoyle_wakeup (game::Ent);
void ad_gargoyle_statue (game::Ent);
void ad_gargoyle_growangle (game::Ent);
void ad_gargoyle_grow (game::Ent);
void ad_garg_pain (game::Ent, game::Ent, game::Ent, float);
void ad_garg_die ();
void ad_monster_gargoyle ();
void ad_monster_minotaurminion ();
void ad_setup_gargoyle ();
void ad_minion_gargoyle (glm::vec3, game::Ent);
} // namespace qc
namespace qct
{
void ad_gargoylewings ();
void ad_garg_fbthrow ();
void ad_garg_fbfinish ();
void ad_garg_fbupdate ();
void ad_gargoyle_wakeup ();
void ad_gargoyle_statue ();
void ad_gargoyle_growangle ();
void ad_gargoyle_grow ();
void ad_garg_pain ();
void ad_garg_die ();
void ad_monster_gargoyle ();
void ad_monster_minotaurminion ();
void ad_setup_gargoyle ();
void ad_minion_gargoyle ();
} // namespace qct
