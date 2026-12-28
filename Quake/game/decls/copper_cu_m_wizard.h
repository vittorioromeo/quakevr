// decls/copper_cu_m_wizard.h -- the game functions of copper/cu_m_wizard.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float cu_WizardCheckAttack (game::Ent);
void cu_WizardAttackFinished (game::Ent);
game::Ent cu_launch_wizspike (game::Ent, glm::vec3, glm::vec3);
void cu_Wiz_FastFire (game::Ent);
void cu_Wiz_Shot (game::Ent, float, float);
void cu_Wiz_StartFast (game::Ent);
void cu_Wiz_idlesound (game::Ent);
void cu_wiz_die (game::Ent);
void cu_Wiz_Pain (game::Ent, game::Ent, float);
void cu_monster_wizard_spawn ();
void cu_monster_wizard_spawner ();
void cu_monster_wizard ();
} // namespace qc
namespace qct
{
void cu_WizardCheckAttack ();
void cu_WizardAttackFinished ();
void cu_launch_wizspike ();
void cu_Wiz_FastFire ();
void cu_Wiz_Shot ();
void cu_Wiz_StartFast ();
void cu_Wiz_idlesound ();
void cu_wiz_die ();
void cu_Wiz_Pain ();
void cu_monster_wizard_spawn ();
void cu_monster_wizard_spawner ();
void cu_monster_wizard ();
} // namespace qct
