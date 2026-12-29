// decls/ad_mon_bossnour.h -- the game functions of ad/ad_mon_bossnour.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_nour_WaveSetupHP (game::Ent self);
float ad_nour_WaveCheck ();
float ad_nour_CheckTether (game::Ent self);
void ad_NourCheckAttack (game::Ent self);
void ad_nour_slideframe ();
void ad_nour_slide1 ();
void ad_nour_runframe ();
void ad_nour_run1 ();
void ad_nour_create_attachment (game::Ent self);
void ad_nour_finish_attachment (game::Ent self);
void ad_nour_remove_attachment (game::Ent self);
void ad_nour_spike (game::Ent self, glm::vec3);
void ad_Fire_NourBomb (game::Ent, glm::vec3);
void ad_Setup_NourBomb (game::Ent, glm::vec3, float);
void ad_Spawn_NourFog (game::Ent self);
void ad_Fire_NourPlasma (game::Ent self, glm::vec3);
void ad_Spawn_NourMin (glm::vec3);
void ad_Setup_NourMin (game::Ent self, glm::vec3, float);
void ad_nour_pain (game::Ent, game::Ent, float);
void ad_nour_explode ();
void ad_nour_die (game::Ent self);
float ad_nour_minionsetup (game::Ent self);
void ad_nour_spawntether (game::Ent self);
void ad_nour_readyframe ();
void ad_nour_revealframe ();
void ad_nour_awake ();
void ad_monster_nour ();
void ad_monster_vermis ();
} // namespace qc
