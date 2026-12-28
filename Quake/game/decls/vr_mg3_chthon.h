// decls/vr_mg3_chthon.h -- the game functions of vr_mg3_chthon.cpp, vr_mg3_chthon_test.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float MG3_Chthon_Available ();
void boss_final_face (game::Ent);
void boss_final_decide (game::Ent);
float MG3_Chthon_HasArena ();
void MG3_Chthon_UseField (game::Str);
void boss_final_upgrade ();
game::Ent MG3_Chthon_Rock (glm::vec3, glm::vec3, float, game::Str);
void MG3_Chthon_RadiusDamage (game::Ent, game::Ent, float, game::Ent);
void boss_final_missile_line_b (glm::vec3);
void boss_final_missile_blast (glm::vec3, float, float);
void boss_final_missile (glm::vec3);
void MG3_Chthon_SpiralStep ();
void MG3_Chthon_Spiral (game::Ent);
void MG3_Chthon_Circle ();
void MG3_Chthon_CircleLater (game::Ent, float);
void MG3_Chthon_Body (game::Ent);
void boss_final_awake (game::Ent);
void boss_final_pain (game::Ent, game::Ent, float);
float MG3_ChthonDamage (game::Ent, game::Ent, game::Ent, float);
void VR_ComfortFade (game::Ent);
void MG3_Chthon_Teleport (float);
void info_boss_teleport_first (game::Ent);
void info_boss_teleport_second (game::Ent);
void info_boss_teleport_boss (game::Ent);
void trigger_boss_teleport_use (game::Ent);
void trigger_boss_teleport (game::Ent);
void MG3_Chthon_Gib (glm::vec3, glm::vec3);
void MG3_Chthon_End (game::Ent);
void MG3_Chthon_Finale (game::Ent);
void MG3_Chthon_Precache ();
void monster_boss_final (game::Ent);
void MG3_Chthon_SpawnerWake (game::Ent);
void MG3_Chthon_FromSpawner (game::Ent, game::Ent);
void MG3_CT_Total ();
game::Ent MG3_CT_Chthon ();
float MG3_CT_CountClass (game::Str);
float MG3_CT_CountWave (game::Str);
void MG3_CT_W1_ ();
void MG3_CT_W2_ ();
void MG3_CT_W3_ ();
void MG3_CT_Tele ();
void MG3_CT_Used ();
void MG3_CT_Target (game::Str, game::Fn);
void MG3_CT_Hit (game::Ent, game::Ent, float, float);
void MG3_CT_WaveReport (game::Str);
void MG3_CT_Report ();
float MG3_CT_Ready (game::Ent);
float MG3_CT_Fraction (float);
void MG3_CT_DriveFit (game::Ent, game::Ent);
float MG3_CT_Zone (game::Ent, glm::vec3);
void MG3_CT_AfterFit (game::Ent, game::Ent);
void MG3_CT_FightStep (game::Ent);
game::Ent MG3_CT_Spawn (game::Ent, float);
void MG3_CT_AnywhereStep (game::Ent);
void MG3_CT_MapStep (game::Ent);
void MG3_ChthonTestFrame ();
} // namespace qc
namespace qct
{
void MG3_Chthon_Available ();
void boss_final_face ();
void boss_final_decide ();
void MG3_Chthon_HasArena ();
void MG3_Chthon_UseField ();
void boss_final_upgrade ();
void MG3_Chthon_Rock ();
void MG3_Chthon_RadiusDamage ();
void boss_final_missile_line_b ();
void boss_final_missile_blast ();
void boss_final_missile ();
void MG3_Chthon_SpiralStep ();
void MG3_Chthon_Spiral ();
void MG3_Chthon_Circle ();
void MG3_Chthon_CircleLater ();
void MG3_Chthon_Body ();
void boss_final_awake ();
void boss_final_pain ();
void MG3_ChthonDamage ();
void VR_ComfortFade ();
void MG3_Chthon_Teleport ();
void info_boss_teleport_first ();
void info_boss_teleport_second ();
void info_boss_teleport_boss ();
void trigger_boss_teleport_use ();
void trigger_boss_teleport ();
void MG3_Chthon_Gib ();
void MG3_Chthon_End ();
void MG3_Chthon_Finale ();
void MG3_Chthon_Precache ();
void monster_boss_final ();
void MG3_Chthon_SpawnerWake ();
void MG3_Chthon_FromSpawner ();
void MG3_CT_Total ();
void MG3_CT_Chthon ();
void MG3_CT_CountClass ();
void MG3_CT_CountWave ();
void MG3_CT_W1_ ();
void MG3_CT_W2_ ();
void MG3_CT_W3_ ();
void MG3_CT_Tele ();
void MG3_CT_Used ();
void MG3_CT_Target ();
void MG3_CT_Hit ();
void MG3_CT_WaveReport ();
void MG3_CT_Report ();
void MG3_CT_Ready ();
void MG3_CT_Fraction ();
void MG3_CT_DriveFit ();
void MG3_CT_Zone ();
void MG3_CT_AfterFit ();
void MG3_CT_FightStep ();
void MG3_CT_Spawn ();
void MG3_CT_AnywhereStep ();
void MG3_CT_MapStep ();
void MG3_ChthonTestFrame ();
} // namespace qct
