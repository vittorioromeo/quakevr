// decls/ad_mon_shambler.h -- the game functions of ad/ad_mon_shambler.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_sham_meleeattack (float, float);
void ad_sham_melee (game::Ent);
void ad_sham_create_attachment (game::Ent);
void ad_sham_reset_attachment (game::Ent);
void ad_sham_setup_attachment (game::Ent);
void ad_sham_remove_attachment (game::Ent);
void ad_sham_lightning ();
void ad_sham_casting (game::Ent, glm::vec3, glm::vec3, float);
void ad_sham_pain (game::Ent, game::Ent, game::Ent, float);
void ad_sham_die ();
void ad_monster_shambler ();
} // namespace qc
namespace qct
{
void ad_sham_meleeattack ();
void ad_sham_melee ();
void ad_sham_create_attachment ();
void ad_sham_reset_attachment ();
void ad_sham_setup_attachment ();
void ad_sham_remove_attachment ();
void ad_sham_lightning ();
void ad_sham_casting ();
void ad_sham_pain ();
void ad_sham_die ();
void ad_monster_shambler ();
} // namespace qct
