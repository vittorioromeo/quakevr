// decls/ad_mon_shambler.h -- the game functions of ad/ad_mon_shambler.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_sham_meleeattack (float, float);
void ad_sham_melee (game::Ent self);
void ad_sham_create_attachment (game::Ent self);
void ad_sham_reset_attachment (game::Ent self);
void ad_sham_setup_attachment (game::Ent self);
void ad_sham_remove_attachment (game::Ent self);
void ad_sham_lightning ();
void ad_sham_casting (game::Ent, glm::vec3, glm::vec3, float);
void ad_sham_pain (game::Ent, game::Ent, game::Ent, float);
void ad_sham_die ();
void ad_monster_shambler ();
} // namespace qc
