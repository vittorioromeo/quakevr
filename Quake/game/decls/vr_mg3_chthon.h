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
void MG3_Chthon_Spiral (game::Ent self);
void MG3_Chthon_Circle ();
void MG3_Chthon_CircleLater (game::Ent self, float);
void MG3_Chthon_Body (game::Ent self);
void boss_final_awake (game::Ent self);
void boss_final_pain (game::Ent self, game::Ent, float);
float MG3_ChthonDamage (game::Ent, game::Ent, game::Ent, float);
void VR_ComfortFade (game::Ent);
void MG3_Chthon_Teleport (float);
void info_boss_teleport_first (game::Ent self);
void info_boss_teleport_second (game::Ent self);
void info_boss_teleport_boss (game::Ent self);
void trigger_boss_teleport_use (game::Ent self);
void trigger_boss_teleport (game::Ent self);
void MG3_Chthon_Gib (glm::vec3, glm::vec3);
void MG3_Chthon_End (game::Ent self);
void MG3_Chthon_Finale (game::Ent self);
void MG3_Chthon_Precache ();
void monster_boss_final (game::Ent self);
void MG3_Chthon_SpawnerWake (game::Ent self);
void MG3_Chthon_FromSpawner (game::Ent self, game::Ent);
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
