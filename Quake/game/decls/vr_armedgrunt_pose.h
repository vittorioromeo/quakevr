// decls/vr_armedgrunt_pose.h -- the game functions of vr_armedgrunt_pose.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float VR_AGK_TugStretch (game::Ent);
void VR_AGP_Body (game::Ent);
glm::vec3 VR_AGP_ToWorld (glm::vec3);
glm::vec3 VR_AGP_ToLocal (glm::vec3);
glm::vec3 VR_AGP_Nlerp (glm::vec3, glm::vec3, float);
glm::vec3 VR_AGP_Bezier (glm::vec3, glm::vec3, glm::vec3, float);
float VR_AGP_Ease (float, float, float);
float VR_AGP_Heavy (game::Ent);
float VR_AGH_Code (game::Ent);
float VR_AGH_Hands (game::Ent, game::Ent);
float VR_AGP_Pole (game::Ent);
float VR_AGP_TwoHanded (game::Ent);
float VR_AGP_Speed (game::Ent);
void VR_AGP_Times (game::Ent);
float VR_AGP_Length (game::Ent);
glm::vec3 VR_AGP_TargetLocal (game::Ent self, game::Ent);
void VR_AGP_CastShot (game::Ent, glm::vec3, float);
float VR_AGP_CastSide (game::Ent);
glm::vec3 VR_AGP_Palm (game::Ent);
void VR_AGP_CastTick ();
void VR_AGP_CastVolley (game::Ent, glm::vec3, glm::vec3, float);
float VR_AGP_Bayonet (game::Ent);
float VR_AGP_Thrusts (game::Ent);
void VR_AGP_BayonetStab (float);
void VR_AGP_Strike (game::Ent, game::Ent, glm::vec3, glm::vec3);
void VR_AGP_Fists (game::Ent, glm::vec3);
glm::vec3 VR_AGP_Mirror (glm::vec3);
float VR_AGP_RightSwings (game::Ent);
float VR_AGP_SwingOneHand (game::Ent, game::Ent);
glm::vec3 VR_AGP_PoleAim (glm::vec3);
void VR_AGP_Melee (game::Ent, game::Ent);
void VR_AGP_MeleeLeft (game::Ent, game::Ent);
void VR_AGP_Saw (game::Ent, game::Ent);
void VR_AGP_Geo (game::Ent);
float VR_AGP_Long (game::Ent);
glm::vec3 VR_AM_Anchor (game::Ent);
glm::vec3 VR_AGP_Arc (glm::vec3, glm::vec3, glm::vec3);
void VR_AGP_TurnFrame (glm::vec3, glm::vec3, glm::vec3, glm::vec3, float);
void VR_AGP_SawHold (game::Ent, float);
glm::vec3 VR_AGP_SawReach (game::Ent, glm::vec3, glm::vec3);
void VR_AGP_Orient (glm::vec3, glm::vec3, glm::vec3, glm::vec3);
glm::vec3 VR_AGP_InFrame (glm::vec3);
glm::vec3 VR_AGP_RunBob (game::Ent);
void VR_AGP_BladeHand (game::Ent, glm::vec3, glm::vec3);
glm::vec3 VR_AGP_Hang (float);
void VR_AGP_ArmsOne (game::Ent, game::Ent, float, float, glm::vec3);
glm::vec3 VR_AGP_SecondReach (game::Ent, glm::vec3, float);
void VR_AGP_ArmsGun (game::Ent, game::Ent, game::Ent);
void VR_AGP_Phase (game::Ent);
float VR_AGP_TorsoNow (game::Ent);
glm::vec3 VR_AGP_TurnDir (glm::vec3);
glm::vec3 VR_AGP_TurnPose (game::Ent, glm::vec3, glm::vec3);
float VR_AGK_Class (game::Ent, game::Ent);
float VR_AGK_IsGun (float);
void VR_AGK_Add (float, float, float);
float VR_AGK_Mode (float);
void VR_AGK_Blend (game::Ent, float);
void VR_AGK_AddBlend (float, float);
void VR_AGK_Keys (game::Ent, game::Ent);
void VR_AGK_Query (game::Ent, game::Ent);
float VR_AGK_KeyTime (float);
void VR_AGK_TellTimes (game::Ent);
void VR_AGK_Hold (game::Ent, game::Ent);
void VR_AGK_Release (game::Ent);
void VR_AGK_TargetPain (game::Ent self, game::Ent, float);
void VR_AGK_TargetDie (game::Ent self);
game::Ent VR_AGK_LiveTarget ();
void VR_AGK_LiveEnd (game::Ent);
void VR_AGK_Live (game::Ent, game::Ent, float);
void VR_AGP_LeftBlade (game::Ent, game::Ent);
float VR_AGP_LodIdle (game::Ent, float);
float VR_AGP_Lod (game::Ent, float);
void VR_AGP_LodCarry (game::Ent, game::Ent);
void VR_AGP_CastLands (game::Ent);
void VR_AGP_ShoveLands (game::Ent);
void VR_AGP_ThrustPose (game::Ent, game::Ent);
void VR_AGP_Pose (game::Ent, game::Ent);
void VR_AGP_PoseQC (game::Ent, game::Ent);
void VR_AGP_PoserThink ();
void VR_AGP_Spawn (game::Ent);
void VR_AGP_Begin (float);
void VR_AGP_ShoveAim (game::Ent);
void VR_AGP_Shove ();
void VR_AGP_Cast ();
void VR_AGP_Thrust ();
void VR_AGP_Attack ();
void VR_AGP_Frame ();
void VR_AGP_Demo (game::Ent, float);
} // namespace qc
