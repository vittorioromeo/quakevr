// decls/vr_mg3_rknight.h -- the game functions of vr_mg3_rknight.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
float MG3_RKnight_Available ();
void MG3_RKnight_Precache ();
void rknight_shot (float, float);
void rk_idle_sound (game::Ent);
game::Str MG3_RKnight_SightSound ();
void rknight_run ();
void rknight_pain_sound (game::Ent);
void rknight_pain (game::Ent, game::Ent, float);
void rknight_die (game::Ent);
void rknight_magic (game::Ent);
void monster_ranged_knight (game::Ent);
} // namespace qc
namespace qct
{
void MG3_RKnight_Available ();
void MG3_RKnight_Precache ();
void rknight_shot ();
void rk_idle_sound ();
void MG3_RKnight_SightSound ();
void rknight_run ();
void rknight_pain_sound ();
void rknight_pain ();
void rknight_die ();
void rknight_magic ();
void monster_ranged_knight ();
} // namespace qct
