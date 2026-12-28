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
void ad_minotaur_create_attachment (game::Ent);
void ad_minotaur_finish_attachment (game::Ent);
void ad_minotaur_remove_attachment (game::Ent);
void ad_minotaur_handball (game::Ent, game::Ent, glm::vec3, float);
void ad_minotaur_hands (game::Ent, glm::vec3, glm::vec3, float);
void ad_minotaur_fire (game::Ent, glm::vec3, float);
void ad_mino_sumeffect (game::Ent);
void ad_mino_sumball (game::Ent, float);
void ad_mino_magic ();
void ad_mino_chargecheck (float);
void ad_mino_charge ();
void ad_mino_pain (game::Ent, game::Ent, game::Ent, float);
void ad_mino_die ();
void ad_monster_minotaur ();
} // namespace qc
namespace qct
{
void ad_mino_run ();
void ad_mino_claw ();
void ad_mino_melee ();
void ad_mino_JumpTouch ();
void ad_minotaur_skin_type ();
void ad_minotaur_create_attachment ();
void ad_minotaur_finish_attachment ();
void ad_minotaur_remove_attachment ();
void ad_minotaur_handball ();
void ad_minotaur_hands ();
void ad_minotaur_fire ();
void ad_mino_sumeffect ();
void ad_mino_sumball ();
void ad_mino_magic ();
void ad_mino_chargecheck ();
void ad_mino_charge ();
void ad_mino_pain ();
void ad_mino_die ();
void ad_monster_minotaur ();
} // namespace qct
