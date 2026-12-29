// decls/ad_mon_skullwiz.h -- the game functions of ad/ad_mon_skullwiz.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_skullw_stand ();
void ad_skullw_walk ();
void ad_skullw_blink (game::Ent self);
void ad_skullw_waitforlink (game::Ent self);
void ad_skullw_checkblinklist (game::Ent self);
void ad_skullw_tele13 (game::Ent);
void ad_skullw_fire (game::Ent, glm::vec3);
void ad_skullw_poison_touch (game::Ent self);
void ad_skullw_poison_think (game::Ent self);
void ad_skullw_guardian ();
void ad_skullw_create_attachment (game::Ent self);
void ad_skullw_finish_attachment (game::Ent self);
void ad_skullw_remove_attachment (game::Ent self);
void ad_skullw_sumball (game::Ent self, glm::vec3, float);
void ad_skullw_magic ();
void ad_skullw_phased ();
void ad_skullw_wakeup (game::Ent self);
void ad_skullw_pain (game::Ent self, game::Ent, game::Ent, float);
void ad_skullw_fadeaway (game::Ent self);
void ad_skullw_explode (game::Ent self);
void ad_skullw_die ();
void ad_monster_skullwiz ();
void ad_info_skullwiz_link ();
void ad_info_skullwiz_destination (game::Ent self);
} // namespace qc
