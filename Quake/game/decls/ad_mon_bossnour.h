// decls/ad_mon_bossnour.h -- the game functions of ad/ad_mon_bossnour.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_nour_WaveSetupHP (game::Ent);
float ad_nour_WaveCheck ();
float ad_nour_CheckTether (game::Ent);
void ad_NourCheckAttack (game::Ent);
void ad_nour_slideframe ();
void ad_nour_slide1 ();
void ad_nour_runframe ();
void ad_nour_run1 ();
void ad_nour_create_attachment (game::Ent);
void ad_nour_finish_attachment (game::Ent);
void ad_nour_remove_attachment (game::Ent);
void ad_nour_spike (game::Ent, glm::vec3);
void ad_Fire_NourBomb (game::Ent, glm::vec3);
void ad_Setup_NourBomb (game::Ent, glm::vec3, float);
void ad_Spawn_NourFog (game::Ent);
void ad_Fire_NourPlasma (game::Ent, glm::vec3);
void ad_Spawn_NourMin (glm::vec3);
void ad_Setup_NourMin (game::Ent, glm::vec3, float);
void ad_nour_pain (game::Ent, game::Ent, float);
void ad_nour_explode ();
void ad_nour_die (game::Ent);
float ad_nour_minionsetup (game::Ent);
void ad_nour_spawntether (game::Ent);
void ad_nour_readyframe ();
void ad_nour_revealframe ();
void ad_nour_awake ();
void ad_monster_nour ();
void ad_monster_vermis ();
} // namespace qc
namespace qct
{
void ad_nour_WaveSetupHP ();
void ad_nour_WaveCheck ();
void ad_nour_CheckTether ();
void ad_NourCheckAttack ();
void ad_nour_slideframe ();
void ad_nour_slide1 ();
void ad_nour_runframe ();
void ad_nour_run1 ();
void ad_nour_create_attachment ();
void ad_nour_finish_attachment ();
void ad_nour_remove_attachment ();
void ad_nour_spike ();
void ad_Fire_NourBomb ();
void ad_Setup_NourBomb ();
void ad_Spawn_NourFog ();
void ad_Fire_NourPlasma ();
void ad_Spawn_NourMin ();
void ad_Setup_NourMin ();
void ad_nour_pain ();
void ad_nour_explode ();
void ad_nour_die ();
void ad_nour_minionsetup ();
void ad_nour_spawntether ();
void ad_nour_readyframe ();
void ad_nour_revealframe ();
void ad_nour_awake ();
void ad_monster_nour ();
void ad_monster_vermis ();
} // namespace qct
