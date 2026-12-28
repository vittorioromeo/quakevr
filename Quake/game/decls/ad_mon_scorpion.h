// decls/ad_mon_scorpion.h -- the game functions of ad/ad_mon_scorpion.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_pinch_melee (float);
void ad_pinch_tailsound (game::Ent);
void ad_pinch_tailspike (game::Ent, glm::vec3);
void ad_pinch_jumptouch ();
void ad_pinch_growangle (game::Ent);
void ad_pinch_grow (game::Ent);
void ad_pinch_pain (game::Ent, game::Ent, game::Ent, float);
void ad_pinch_die ();
void ad_monster_scorpion ();
void ad_monster_wraithminion2 ();
void ad_setup_scorpion ();
void ad_minion_scorpion (glm::vec3, game::Ent);
} // namespace qc
namespace qct
{
void ad_pinch_melee ();
void ad_pinch_tailsound ();
void ad_pinch_tailspike ();
void ad_pinch_jumptouch ();
void ad_pinch_growangle ();
void ad_pinch_grow ();
void ad_pinch_pain ();
void ad_pinch_die ();
void ad_monster_scorpion ();
void ad_monster_wraithminion2 ();
void ad_setup_scorpion ();
void ad_minion_scorpion ();
} // namespace qct
