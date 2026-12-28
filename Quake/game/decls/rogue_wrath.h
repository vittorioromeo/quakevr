// decls/rogue_wrath.h -- the game functions of rogue_wrath.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void wrath_attack (game::Ent);
void wrath_pain (game::Ent, game::Ent, float);
void monster_wrath (game::Ent);
void WrathMissile (game::Ent, float);
void WrathHome (game::Ent);
void WrathMissileTouch ();
} // namespace qc
namespace qct
{
void wrath_attack ();
void wrath_pain ();
void monster_wrath ();
void WrathMissile ();
void WrathHome ();
void WrathMissileTouch ();
} // namespace qct
