// decls/copper_cu_m_wizard.h -- the game functions of copper/cu_m_wizard.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float cu_WizardCheckAttack (game::Ent self);
void cu_WizardAttackFinished (game::Ent self);
game::Ent cu_launch_wizspike (game::Ent self, glm::vec3, glm::vec3);
void cu_Wiz_FastFire (game::Ent self);
void cu_Wiz_Shot (game::Ent self, float, float);
void cu_Wiz_StartFast (game::Ent self);
void cu_Wiz_idlesound (game::Ent self);
void cu_wiz_die (game::Ent self);
void cu_Wiz_Pain (game::Ent self, game::Ent, float);
void cu_monster_wizard_spawn ();
void cu_monster_wizard_spawner ();
void cu_monster_wizard ();
} // namespace qc
