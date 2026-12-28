// decls/copper_cu_m_shambler.h -- the game functions of copper/cu_m_shambler.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void cu_ShamSmash ();
void cu_ShamClaw (float);
void cu_sham_melee ();
void cu_CastLightning ();
void cu_sham_spawn_effect (game::Ent);
void cu_sham_pain (game::Ent, game::Ent, float);
float cu_ShamCheckAttack ();
void cu_sham_die (game::Ent);
void cu_monster_shambler_spawn ();
void cu_monster_shambler_spawner ();
void cu_monster_shambler ();
} // namespace qc
namespace qct
{
void cu_ShamSmash ();
void cu_ShamClaw ();
void cu_sham_melee ();
void cu_CastLightning ();
void cu_sham_spawn_effect ();
void cu_sham_pain ();
void cu_ShamCheckAttack ();
void cu_sham_die ();
void cu_monster_shambler_spawn ();
void cu_monster_shambler_spawner ();
void cu_monster_shambler ();
} // namespace qct
