// decls/vr_agarmor.h -- the game functions of vr_agarmor.cpp ... vr_agarmor_test.cpp (4 files): each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float VR_AgArmor_Share (float);
float VR_AgArmor_Bit (float);
float VR_AgArmor_On (game::Ent, float);
float VR_AgArmor_Frac (float);
float VR_AgArmor_Full (float, float);
float VR_AgArmor_ShareOf (game::Ent, float);
float VR_AgArmor_PoolScale (game::Ent);
float VR_AgArmor_FullOf (game::Ent, float);
void VR_AgArmor_Wear (game::Ent, float);
void VR_AgArmor_Give (game::Ent, float, float);
float VR_AgArmor_SetCmd (game::Ent, float, float);
float VR_AgArmor_Rand (float, glm::vec3);
float VR_AgArmor_SkillValue (float, float);
void VR_AgArmor_Roll (float, glm::vec3);
void VR_AgArmor_Spawn (game::Ent);
void VR_AgArmor_Toolgun (game::Ent, float, float);
game::Str VR_AgArmor_ModelOf (game::Str, float);
game::Str VR_AgArmor_Model (game::Ent, float);
void VR_AgArmor_PrecacheOf (game::Str);
float VR_BeastArmour_Precache (game::Ent);
void VR_BeastArmour_Spawn (game::Ent);
float VR_AgArmor_DebrisTime ();
void VR_AgArmor_DebrisFade (game::Ent self);
void VR_AgArmor_DebrisGrabbed (game::Ent);
game::Ent VR_AgArmor_DebrisOf (game::Str, float, float, glm::vec3, glm::vec3, glm::vec3);
game::Ent VR_AgArmor_DebrisAt (game::Ent, float, glm::vec3, glm::vec3, glm::vec3);
float VR_AgArmor_DebrisBroken (game::Ent, game::Str, float, float, glm::vec3, glm::vec3, glm::vec3);
float VR_AgArmor_Debris (game::Ent, float);
void VR_AgArmor_Break (game::Ent, float);
void VR_AgArmor_Shed (game::Ent self, game::Ent, float);
void VR_AgArmor_CutPrepare (game::Ent, float);
void VR_AgArmor_CutDone (game::Ent, float, glm::vec3);
float VR_AgArmor_Holds (game::Ent, float);
void VR_AgArmor_Flight (game::Ent, glm::vec3, glm::vec3);
void VR_AgArmor_Shot (game::Ent, glm::vec3, glm::vec3);
float VR_AgArmor_PushScale (game::Ent, glm::vec3, glm::vec3);
float VR_AgArmor_PieceAt (game::Ent, glm::vec3);
float VR_AgArmor_Through (game::Ent, float, float, float);
float VR_AgArmor_HitFx (game::Ent, glm::vec3, glm::vec3, float);
void VR_AgArmor_PelletsClear ();
void VR_AgArmor_PelletAdd (game::Ent, float);
void VR_AgArmor_Guard (game::Ent);
float VR_AgArmor_Damage (game::Ent, game::Ent, game::Ent, float, float);
void VR_ART_Check (float, game::Str);
float VR_ART_PieceDebris (game::Str, float);
float VR_ART_Wear (game::Ent);
float VR_ART_ClientWear (game::Ent);
void VR_ART_SplitCheckBy (game::Fn, game::Str, game::Str, float);
game::Ent VR_ART_SpawnKind (game::Ent, float, float, float);
game::Ent VR_ART_Spawn (game::Ent, float);
float VR_ART_Hit (game::Ent, glm::vec3, float, float);
float VR_ART_Count (float);
void VR_ART_Run ();
float VR_ART_PlateShot (game::Ent, float);
void VR_ART_RunEnforcer ();
float VR_ART_RunKnight (game::Ent, game::Str, game::Str);
float VR_ART_Heard (game::Ent, float);
void VR_ART_Kill (game::Ent, game::Ent);
void VR_ART_CheckDead (game::Ent, glm::vec3, game::Str);
void VR_ART_Deaths ();
void VR_AgArmor_TestFrame ();
void VR_AFT_HitUntilCut (game::Ent, float, float);
float VR_AFT_DebrisCount ();
float VR_AFT_LimbPiece (game::Ent);
void VR_AFT_PiecesAt (game::Ent, game::Str);
void VR_AFT_RightLegWear (game::Ent);
void VR_AFT_Run (game::Ent);
void VR_AgArmor_FxTestEnd ();
void VR_AgArmor_FxTestFrame (float);
void VR_ARS_NoPain (game::Ent, float);
game::Ent VR_ARS_Body (float);
void VR_ARS_Still (game::Ent);
float VR_ARS_Pool (game::Ent);
float VR_ARS_Meets (game::Ent, float, glm::vec3, glm::vec3);
glm::vec3 VR_ARS_Line (game::Ent, float);
game::Str VR_ARS_WeaponName (float);
void VR_ARS_Judge ();
float VR_ARS_Fire ();
void VR_ARS_End ();
glm::vec3 VR_ARS_PartsVel (game::Ent);
void VR_ARS_Frame (float);
} // namespace qc
