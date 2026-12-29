// decls/ad_mon_minotaur.h -- the game functions of ad/ad_mon_minotaur.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_mino_run ();
void ad_mino_claw (float);
void ad_mino_melee (game::Ent);
void ad_mino_JumpTouch ();
float ad_minotaur_skin_type (game::Ent);
void ad_minotaur_create_attachment (game::Ent self);
void ad_minotaur_finish_attachment (game::Ent self);
void ad_minotaur_remove_attachment (game::Ent self);
void ad_minotaur_handball (game::Ent self, game::Ent, glm::vec3, float);
void ad_minotaur_hands (game::Ent self, glm::vec3, glm::vec3, float);
void ad_minotaur_fire (game::Ent self, glm::vec3, float);
void ad_mino_sumeffect (game::Ent);
void ad_mino_sumball (game::Ent, float);
void ad_mino_magic ();
void ad_mino_chargecheck (float);
void ad_mino_charge ();
void ad_mino_pain (game::Ent, game::Ent, game::Ent, float);
void ad_mino_die ();
void ad_monster_minotaur ();
} // namespace qc
