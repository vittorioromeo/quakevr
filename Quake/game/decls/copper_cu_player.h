// decls/copper_cu_player.h -- the game functions of copper/cu_player.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void cu_player_axecyc (game::Ent);
void cu_player_axe (game::Ent);
void cu_player_nail (game::Ent);
void cu_PainSound (game::Ent);
void cu_player_pain (game::Ent, game::Ent, float);
void cu_DeathBubblesSpawn (game::Ent);
void cu_DeathBubbles (game::Ent, float);
void cu_DeathSound (game::Ent);
void cu_PlayerDead (game::Ent);
void cu_GibPlayer (game::Ent);
void cu_PlayerDie (game::Ent);
void cu_set_suicide_frame (game::Ent);
} // namespace qc
namespace qct
{
void cu_player_axecyc ();
void cu_player_axe ();
void cu_player_nail ();
void cu_PainSound ();
void cu_player_pain ();
void cu_DeathBubblesSpawn ();
void cu_DeathBubbles ();
void cu_DeathSound ();
void cu_PlayerDead ();
void cu_GibPlayer ();
void cu_PlayerDie ();
void cu_set_suicide_frame ();
} // namespace qct
