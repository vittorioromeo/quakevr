// decls/orig_mon_shambler.h -- the game functions of orig_mon_shambler.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ShamClaw (float);
void sham_melee (game::Ent);
void CastLightning ();
void sham_pain (game::Ent, game::Ent, float);
void ShamblerDropImpl (game::Ent);
void ShamblerDrop ();
void sham_die ();
void monster_shambler_precache ();
void monster_shambler (game::Ent);
} // namespace qc
namespace qct
{
void ShamClaw ();
void sham_melee ();
void CastLightning ();
void sham_pain ();
void ShamblerDropImpl ();
void ShamblerDrop ();
void sham_die ();
void monster_shambler_precache ();
void monster_shambler ();
} // namespace qct
