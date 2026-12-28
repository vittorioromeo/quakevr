// decls/orig_mon_enforcer.h -- the game functions of orig_mon_enforcer.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void Laser_Touch ();
game::Ent LaunchLaser (game::Ent, glm::vec3, glm::vec3, float fixedSpeed = 0.0f);
void enforcer_fire (game::Ent);
void enf_pain (game::Ent, game::Ent, float);
void EnforcerDrop ();
void enf_die ();
void monster_enforcer ();
} // namespace qc
namespace qct
{
void Laser_Touch ();
void LaunchLaser ();
void enforcer_fire ();
void enf_pain ();
void EnforcerDrop ();
void enf_die ();
void monster_enforcer ();
} // namespace qct
