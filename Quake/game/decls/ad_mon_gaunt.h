// decls/ad_mon_gaunt.h -- the game functions of ad/ad_mon_gaunt.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_gauntwings (game::Ent);
void ad_gaunt_create_attachment (game::Ent);
void ad_gaunt_finish_attachment (game::Ent);
void ad_gaunt_remove_attachment (game::Ent);
void ad_gaunt_update_attachment (game::Ent, float);
void ad_gaunt_plasma (game::Ent);
void ad_gaunt_wakeup (game::Ent);
void ad_gaunt_pain (game::Ent, game::Ent, game::Ent, float);
void ad_gaunt_die ();
void ad_monster_gaunt ();
void ad_monster_judgeminion ();
void ad_setup_gaunt ();
void ad_minion_gaunt (glm::vec3, game::Ent, float);
void ad_monster_polyp ();
} // namespace qc
namespace qct
{
void ad_gauntwings ();
void ad_gaunt_create_attachment ();
void ad_gaunt_finish_attachment ();
void ad_gaunt_remove_attachment ();
void ad_gaunt_update_attachment ();
void ad_gaunt_plasma ();
void ad_gaunt_wakeup ();
void ad_gaunt_pain ();
void ad_gaunt_die ();
void ad_monster_gaunt ();
void ad_monster_judgeminion ();
void ad_setup_gaunt ();
void ad_minion_gaunt ();
void ad_monster_polyp ();
} // namespace qct
