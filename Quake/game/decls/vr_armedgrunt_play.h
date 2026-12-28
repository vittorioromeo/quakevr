// decls/vr_armedgrunt_play.h -- the game functions of vr_armedgrunt_play.cpp, vr_armedgrunt_play_test.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float VR_AG_HealthShare (game::Ent);
game::Str VR_AG_Shaky (game::Ent);
game::Str VR_AG_TugEasy (game::Ent, game::Ent);
void VR_AG_TugEnd (game::Ent, float, game::Str);
float VR_AG_TugRagBegin (game::Ent, game::Ent, float);
float VR_AG_TugDownBack (game::Ent);
float VR_AG_TugDownBegin (game::Ent, game::Ent, float);
float VR_AG_TugShare (game::Ent);
void VR_AG_TugLimits (game::Ent, float);
game::Str VR_AG_TugReadout (game::Ent);
game::Str VR_AG_TugLostRule (game::Str);
game::Str VR_AG_TugBreak (game::Ent, float, float);
glm::vec3 VR_AG_TugGripAt (game::Ent, game::Ent);
float VR_AG_OtherHand (float);
float VR_AG_TugWinHand (game::Ent, game::Ent);
float VR_AG_TugPull (game::Ent, game::Ent, float);
void VR_AG_TugLetGoOne (game::Ent, game::Ent, float, game::Str);
void VR_AG_TugPromote (game::Ent, game::Ent, game::Str);
float VR_AG_TugJoin (game::Ent, game::Ent, float);
float VR_AG_TugRagFrame (game::Ent, game::Ent, game::Ent, float);
void VR_AG_RagProp (game::Ent, game::Ent);
float VR_AG_TugBegin (game::Ent, game::Ent, float);
float VR_AG_TugFrame (game::Ent, game::Ent);
void VR_AG_GrabBy (game::Ent, game::Ent, float);
float VR_AG_DisarmResist (game::Ent); // (its monster group's Disarm Resistance: 1, the armed ogre's more)
float VR_AG_DisarmDamage (game::Ent);
float VR_AG_Striking (game::Ent);
void VR_AG_Parried (game::Ent, game::Ent);
void VR_AG_PlayPrecache ();
game::Ent VR_AG_Thrower (game::Ent);
void VR_AG_DisarmTry (game::Ent, game::Ent, float);
void VR_AG_DisarmFeedback (game::Ent, float);
float VR_AG_SegDist (glm::vec3, glm::vec3, glm::vec3, glm::vec3);
float VR_AG_DrawnFrame (game::Ent);
void VR_AG_WeaponLine (game::Ent);
float VR_AG_SwingSpeed (game::Ent, float);
float VR_AG_SwingBefore (game::Ent, float);
float VR_AG_HandStrikes (game::Ent, float);
float VR_AG_StrikeSpeed (game::Ent, game::Ent, game::Ent, float, float);
float VR_AG_HandStrikeSpeed (game::Ent, game::Ent, game::Ent, float, float);
void VR_AG_StrikeKnock (game::Ent, float);
float VR_AG_TugStrike (game::Ent, game::Ent);
float VR_AG_TugDisarm (game::Ent, game::Str);
float VR_AG_WeaponStruck (game::Ent, game::Ent);
float VR_AG_WeaponStruckQC (game::Ent, game::Ent);
float VR_AG_HeldByHand (game::Ent);
float VR_AG_HeldSwinging (game::Ent);
void VR_AG_FallTouch (game::Ent, float, glm::vec3);
game::Str VR_AG_FallImpact (game::Ent, float);
game::Str VR_AG_FallViolent (game::Ent);
void VR_AG_FallLetGo (game::Ent, game::Str);
float VR_AG_FallDrop (game::Ent);
void VR_AG_FallLanded (game::Ent, float);
float VR_AG_Reachable (game::Ent, game::Ent);
float VR_AG_Shunned (game::Ent, game::Ent);
game::Ent VR_AG_OwnBack (game::Ent);
void VR_AG_SeekStart (game::Ent);
float VR_AG_SeekCheck (game::Ent);
void VR_AGPT_Print (game::Str);
void VR_AGPT_Clear ();
game::Ent VR_AGPT_Grunt (float, float);
game::Str VR_AGPT_Shoot (game::Ent, float);
void VR_AGPT_Ragdoll ();
void VR_AGPT_EmptyHand (game::Ent);
void VR_AGPT_ToHand (game::Ent, game::Ent);
game::Ent VR_AGPT_Weapon (float, glm::vec3, float);
void VR_AGPT_TugSway ();
void VR_AGPT_Watch (game::Ent);
game::Str VR_AGPT_Active (game::Ent);
void VR_AGPT_GrabRag (game::Ent, game::Ent);
void VR_AGPT_RagTug ();
game::Str VR_AGPT_PathName (float);
void VR_AGPT_Paths ();
void VR_AGPT_Pickup ();
float VR_AGPT_MeleeWid (float);
float VR_AGPT_KindBit (float);
glm::vec3 VR_AGPT_KindLine (float);
void VR_AGPT_KindKeep (float, glm::vec3);
void VR_AGPT_Parry ();
void VR_AGPT_Easy ();
void VR_AGPT_Blows ();
void VR_AGPT_Fall ();
void VR_AGPT_Reach ();
void VR_AGPT_GiveUp ();
void VR_AGPT_Loot ();
void VR_AGPT_WeaponBlow ();
void VR_AGPT_WeaponThrow ();
void VR_AGPT_Fresh ();
float VR_AGPT_Taken (game::Ent, game::Ent);
void VR_AGPT_TugHand ();
float VR_AGPT_GrabOff (float);
game::Str VR_AGPT_GrabCase (float);
void VR_AGPT_Grab ();
game::Str VR_AGPT_PullCase (float);
void VR_AGPT_Pull ();
void VR_AGPT_FallKeep ();
void VR_AGPT_Frame (float);
} // namespace qc
