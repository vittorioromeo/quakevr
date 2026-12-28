// decls/ad_mon_floyd.h -- the game functions of ad/ad_mon_floyd.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_floyd_standframe ();
void ad_floyd_walkframe ();
void ad_floyd_runframe ();
void ad_floyd_fire (game::Ent, float);
void ad_floyd_pain (game::Ent, game::Ent, game::Ent, float);
void ad_floyd_explode ();
void ad_floyd_die ();
void ad_floyd_default_state (game::Ent);
void ad_floyd_awake (game::Ent);
void ad_floyd_painawake (game::Ent, game::Ent, game::Ent, float);
void ad_floyd_roll (game::Ent);
glm::vec3 ad_test_moos_angle (glm::vec3, float, float, float);
glm::vec3 ad_get_floyd_mins (game::Ent);
glm::vec3 ad_get_floyd_maxs (game::Ent);
void ad_monster_floyd ();
} // namespace qc
namespace qct
{
void ad_floyd_standframe ();
void ad_floyd_walkframe ();
void ad_floyd_runframe ();
void ad_floyd_fire ();
void ad_floyd_pain ();
void ad_floyd_explode ();
void ad_floyd_die ();
void ad_floyd_default_state ();
void ad_floyd_awake ();
void ad_floyd_painawake ();
void ad_floyd_roll ();
void ad_test_moos_angle ();
void ad_get_floyd_mins ();
void ad_get_floyd_maxs ();
void ad_monster_floyd ();
} // namespace qct
