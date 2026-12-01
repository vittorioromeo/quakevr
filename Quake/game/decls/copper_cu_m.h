// decls/copper_cu_m.h -- the game functions of copper/cu_m_shalrath.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void cu_shal_stand ();
void cu_shal_walk1 ();
void cu_shal_walk2 ();
void cu_shal_walk3 ();
void cu_shal_walk4 ();
void cu_shal_walk5 ();
void cu_shal_walk6 ();
void cu_shal_walk7 ();
void cu_shal_walk8 ();
void cu_shal_walk9 ();
void cu_shal_walk10 ();
void cu_shal_walk11 ();
void cu_shal_walk12 ();
void cu_shal_run1 ();
void cu_shal_run2 ();
void cu_shal_run3 ();
void cu_shal_run4 ();
void cu_shal_run5 ();
void cu_shal_run6 ();
void cu_shal_run7 ();
void cu_shal_run8 ();
void cu_shal_run9 ();
void cu_shal_run10 ();
void cu_shal_run11 ();
void cu_shal_run12 ();
void cu_shal_attack1 (game::Ent);
void cu_shal_attack2 (game::Ent);
void cu_shal_attack3 (game::Ent);
void cu_shal_attack4 (game::Ent);
void cu_shal_attack5 (game::Ent);
void cu_shal_attack6 (game::Ent);
void cu_shal_attack7 (game::Ent);
void cu_shal_attack8 (game::Ent);
void cu_shal_attack9 (game::Ent);
void cu_shal_attack10 (game::Ent);
void cu_shal_attack11 ();
void cu_shal_pain1 ();
void cu_shal_pain2 ();
void cu_shal_pain3 ();
void cu_shal_pain4 ();
void cu_shal_pain5 ();
void cu_shal_death1 ();
void cu_shal_death2 (game::Ent);
void cu_shal_death3 ();
void cu_shal_death4 ();
void cu_shal_death5 ();
void cu_shal_death6 ();
void cu_shal_death7 ();
void cu_shalrath_pain (game::Ent, game::Ent, float);
void cu_shalrath_die (game::Ent);
void cu_ShalMissileExplode ();
void cu_ShalMissileTouch ();
glm::vec3 cu_ShalTurnToward (game::Ent, glm::vec3, float);
void cu_ShalHome ();
void cu_ShalMissile (game::Ent);
void cu_monster_shalrath_spawn ();
void cu_monster_shalrath_spawner ();
void cu_monster_shalrath ();
} // namespace qc
namespace qct
{
void cu_shal_stand ();
void cu_shal_walk1 ();
void cu_shal_walk2 ();
void cu_shal_walk3 ();
void cu_shal_walk4 ();
void cu_shal_walk5 ();
void cu_shal_walk6 ();
void cu_shal_walk7 ();
void cu_shal_walk8 ();
void cu_shal_walk9 ();
void cu_shal_walk10 ();
void cu_shal_walk11 ();
void cu_shal_walk12 ();
void cu_shal_run1 ();
void cu_shal_run2 ();
void cu_shal_run3 ();
void cu_shal_run4 ();
void cu_shal_run5 ();
void cu_shal_run6 ();
void cu_shal_run7 ();
void cu_shal_run8 ();
void cu_shal_run9 ();
void cu_shal_run10 ();
void cu_shal_run11 ();
void cu_shal_run12 ();
void cu_shal_attack1 ();
void cu_shal_attack2 ();
void cu_shal_attack3 ();
void cu_shal_attack4 ();
void cu_shal_attack5 ();
void cu_shal_attack6 ();
void cu_shal_attack7 ();
void cu_shal_attack8 ();
void cu_shal_attack9 ();
void cu_shal_attack10 ();
void cu_shal_attack11 ();
void cu_shal_pain1 ();
void cu_shal_pain2 ();
void cu_shal_pain3 ();
void cu_shal_pain4 ();
void cu_shal_pain5 ();
void cu_shal_death1 ();
void cu_shal_death2 ();
void cu_shal_death3 ();
void cu_shal_death4 ();
void cu_shal_death5 ();
void cu_shal_death6 ();
void cu_shal_death7 ();
void cu_shalrath_pain ();
void cu_shalrath_die ();
void cu_ShalMissileExplode ();
void cu_ShalMissileTouch ();
void cu_ShalTurnToward ();
void cu_ShalHome ();
void cu_ShalMissile ();
void cu_monster_shalrath_spawn ();
void cu_monster_shalrath_spawner ();
void cu_monster_shalrath ();
} // namespace qct
