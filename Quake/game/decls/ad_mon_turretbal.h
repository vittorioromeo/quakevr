// decls/ad_mon_turretbal.h -- the game functions of ad/ad_mon_turretbal.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_turretb_resetorigin (game::Ent self);
void ad_turretb_rotate (game::Ent self, float);
void ad_turretb_attvector (game::Ent self, glm::vec3, glm::vec3);
glm::vec3 ad_turretb_axischeck (game::Ent self, glm::vec3);
void ad_turretb_ai_return (game::Ent self);
glm::vec3 ad_turretb_ai_face (game::Ent self, float);
void ad_turretb_stand ();
void ad_turretb_run ();
void ad_turretb_laser (game::Ent self, glm::vec3);
void ad_turretb_fireframe (game::Ent self);
void ad_turretb_fire (game::Ent self);
glm::vec3 ad_turretb_spawnvec (game::Ent self);
void ad_turretb_pain (game::Ent self, game::Ent, game::Ent, float);
void ad_turretb_die ();
void ad_monster_turretbal ();
} // namespace qc
