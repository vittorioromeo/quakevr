// decls/copper_cu_m.h -- the game functions of copper/cu_m_shalrath.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void cu_shalrath_pain (game::Ent self, game::Ent, float);
void cu_shalrath_die (game::Ent self);
void cu_ShalMissileExplode ();
void cu_ShalMissileTouch ();
glm::vec3 cu_ShalTurnToward (game::Ent self, glm::vec3, float);
void cu_ShalHome ();
void cu_ShalMissile (game::Ent self);
void cu_monster_shalrath_spawn ();
void cu_monster_shalrath_spawner ();
void cu_monster_shalrath ();
} // namespace qc
