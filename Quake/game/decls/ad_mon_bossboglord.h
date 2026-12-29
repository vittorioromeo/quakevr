// decls/ad_mon_bossboglord.h -- the game functions of ad/ad_mon_bossboglord.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_bogl_create_attachment (game::Ent self);
void ad_bogl_finish_attachment (game::Ent self);
void ad_bogl_remove_attachment (game::Ent self);
void ad_bogl_throwslime (game::Ent self, glm::vec3, glm::vec3);
void ad_bogl_slimeball (game::Ent self, glm::vec3, glm::vec3, float, float);
void ad_bogl_lightning (game::Ent);
void ad_bogl_casting (game::Ent, glm::vec3, glm::vec3, float);
void ad_bogl_tetherattack ();
void ad_bogl_pain (game::Ent, game::Ent, game::Ent, float);
void ad_bogl_die ();
void ad_monster_boglord ();
void ad_monster_gug ();
} // namespace qc
