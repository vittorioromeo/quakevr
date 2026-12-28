// decls/ad_mon_pyro.h -- the game functions of ad/ad_mon_pyro.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_pyro_soundreset (game::Ent);
void ad_pyroflame_touch ();
void ad_pyroflame_think (game::Ent);
void ad_pyroflame_spawn (game::Ent, glm::vec3, glm::vec3);
void ad_pyro_fire (game::Ent);
void ad_pyro_pain (game::Ent, game::Ent, game::Ent, float);
void ad_pyro_die ();
void ad_monster_pyro ();
void ad_monster_fumigator ();
} // namespace qc
namespace qct
{
void ad_pyro_soundreset ();
void ad_pyroflame_touch ();
void ad_pyroflame_think ();
void ad_pyroflame_spawn ();
void ad_pyro_fire ();
void ad_pyro_pain ();
void ad_pyro_die ();
void ad_monster_pyro ();
void ad_monster_fumigator ();
} // namespace qct
