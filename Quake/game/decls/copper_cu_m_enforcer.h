// decls/copper_cu_m_enforcer.h -- the game functions of copper/cu_m_enforcer.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
glm::vec3 cu_enforcer_muzzle_org (game::Ent);
float cu_enforcer_clear_attack (game::Ent);
float cu_enforcer_check_attack (game::Ent);
void cu_enforcer_fire (game::Ent);
float cu_enf_shouldbreak (game::Ent);
void cu_enf_pain (game::Ent, game::Ent, float);
void cu_enf_die (game::Ent);
void cu_monster_enforcer_spawn ();
void cu_monster_enforcer_spawner ();
void cu_monster_enforcer ();
} // namespace qc
namespace qct
{
void cu_enforcer_muzzle_org ();
void cu_enforcer_clear_attack ();
void cu_enforcer_check_attack ();
void cu_enforcer_fire ();
void cu_enf_shouldbreak ();
void cu_enf_pain ();
void cu_enf_die ();
void cu_monster_enforcer_spawn ();
void cu_monster_enforcer_spawner ();
void cu_monster_enforcer ();
} // namespace qct
