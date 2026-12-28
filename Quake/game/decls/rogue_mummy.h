// decls/rogue_mummy.h -- the game functions of rogue_mummy.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void mummyGrenadeTouch ();
void mummyFireGrenade (game::Ent, glm::vec3);
void mummy_missile ();
void mummy_die (game::Ent);
void mummy_pain (game::Ent, game::Ent, float);
void mummy_wake (game::Ent);
void monster_mummy (game::Ent);
} // namespace qc
namespace qct
{
void mummyGrenadeTouch ();
void mummyFireGrenade ();
void mummy_missile ();
void mummy_die ();
void mummy_pain ();
void mummy_wake ();
void monster_mummy ();
} // namespace qct
