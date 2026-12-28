// decls/ad_mon_wraith.h -- the game functions of ad/ad_mon_wraith.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_wraith_create_attachment (game::Ent);
void ad_wraith_finish_attachment (game::Ent);
void ad_wraith_remove_attachment (game::Ent);
void ad_debuff_fade (game::Ent);
void ad_wraith_debuff_chunk (game::Ent);
void ad_wraith_debuff_shrink (game::Ent);
void ad_wraith_fire_touch (game::Ent);
void ad_wraith_fire_think (game::Ent);
void ad_wraith_debuff_explode (glm::vec3);
void ad_wraith_debuff_trail ();
void ad_wraith_debuffball (game::Ent, game::Ent, glm::vec3, glm::vec3, float);
void ad_wraith_debuff (game::Ent, glm::vec3, float);
void ad_wraith_nailball (game::Ent, glm::vec3, float);
void ad_wraith_firenails (game::Ent, glm::vec3);
void ad_Setup_WraithEgg (game::Ent, glm::vec3, float);
void ad_wraith_magic (game::Ent);
void ad_wraith_pain (game::Ent, game::Ent, game::Ent, float);
void ad_wraith_die ();
void ad_monster_wraith ();
} // namespace qc
namespace qct
{
void ad_wraith_create_attachment ();
void ad_wraith_finish_attachment ();
void ad_wraith_remove_attachment ();
void ad_debuff_fade ();
void ad_wraith_debuff_chunk ();
void ad_wraith_debuff_shrink ();
void ad_wraith_fire_touch ();
void ad_wraith_fire_think ();
void ad_wraith_debuff_explode ();
void ad_wraith_debuff_trail ();
void ad_wraith_debuffball ();
void ad_wraith_debuff ();
void ad_wraith_nailball ();
void ad_wraith_firenails ();
void ad_Setup_WraithEgg ();
void ad_wraith_magic ();
void ad_wraith_pain ();
void ad_wraith_die ();
void ad_monster_wraith ();
} // namespace qct
