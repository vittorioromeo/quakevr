// decls/vr_smallgibs.h -- the game functions of vr_smallgibs.cpp, vr_smallgibs_test.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void VR_SmallGib_Precache ();
game::Str VR_Gib_SquishSound (float);
void VR_Gib_Squish (game::Ent, float);
float VR_SmallGib_RockSize ();
float VR_SmallGib_SlotLive (float);
float VR_SmallGib_Count ();
void VR_SmallGib_TrimOld ();
void VR_SmallGib_Compact ();
void VR_SmallGib_Remove (game::Ent);
float VR_SmallGib_MakeRoom ();
void VR_SmallGib_Touch ();
void VR_SmallGib_Rigid (game::Ent);
game::Ent VR_SmallGib_SpawnAs (glm::vec3, glm::vec3, game::Ent, float);
game::Ent VR_SmallGib_Spawn (glm::vec3, glm::vec3, game::Ent);
void VR_SmallGib_Tag (game::Ent, float);
void VR_SmallGib_Think (game::Ent self);
float VR_SmallGib_Bleeds (game::Ent);
float VR_SmallGib_Mult (game::Ent, float);
float VR_SmallGib_Times (float, float);
void VR_SmallGib_CarryMults (game::Ent, game::Ent);
float VR_SmallGib_Kind (game::Ent, game::Ent);
game::Str VR_SmallGib_KindName (float);
float VR_SmallGib_KindMult (float);
float VR_Corpse_DamageKind (game::Ent, game::Ent);
game::Str VR_Corpse_DamageKindName (float);
float VR_Corpse_DamageKindMult (float);
float VR_SmallGib_Situation (float);
game::Str VR_SmallGib_SitName (float);
float VR_SmallGib_SitMult (float, float);
float VR_SmallGib_Chance (float);
glm::vec3 VR_SmallGib_Where (game::Ent, game::Ent, glm::vec3);
glm::vec3 VR_SmallGib_Fling (game::Ent, glm::vec3, glm::vec3, float);
void VR_SmallGib_Tear (game::Ent, glm::vec3, glm::vec3, float, float);
void VR_SmallGib_Roll (game::Ent, game::Ent, game::Ent, float, glm::vec3);
void VR_SmallGib_Hit (game::Ent, game::Ent, game::Ent, float);
void VR_SmallGib_BlastBegin (game::Ent self);
void VR_SmallGib_Pellet (game::Ent, glm::vec3);
void VR_SmallGib_BlastEnd ();
void VR_SmallGib_Gibbed (game::Ent self, float);
void VR_SmallGib_Burst (glm::vec3, glm::vec3, float, game::Ent);
void VR_SmallGib_BurstOf (glm::vec3, glm::vec3, float, float, game::Ent);
void VR_SmallGib_Brains (glm::vec3, glm::vec3, float, game::Ent);
void VR_SmallGib_Stomp (game::Ent, float);
game::Ent VR_SmallGib_TestTarget (game::Ent);
void VR_SmallGib_TestGoreMark ();
void VR_SmallGib_TestGorePrint (game::Str);
void VR_SmallGib_TestBlasts (game::Ent, float, float, glm::vec3, float, game::Str);
void VR_SmallGib_TestBlows (game::Ent, game::Ent, float, float, float, float, float, game::Str);
float VR_SmallGib_TestSpeedSit (game::Ent, float);
game::Str VR_SmallGib_TestSpeedName (float);
void VR_SmallGib_TestSpeedLaunch (game::Ent, float);
void VR_SmallGib_TestSpeedLanded (game::Ent, float);
float VR_SmallGib_TestNearHealth (game::Ent, game::Ent);
game::Str VR_SmallGib_StickName (float);
void VR_SmallGib_StickThrow (game::Ent self, float);
void VR_SmallGib_StickRound (game::Ent self, float);
void VR_SmallGib_StickFrame ();
void VR_SmallGib_TestBloodless (game::Ent, float);
game::Ent VR_SmallGib_TestHead (glm::vec3);
void VR_SmallGib_TestImpact ();
void VR_SmallGib_TestMultOne (game::Ent, game::Str, float, float);
void VR_SmallGib_TestMultName (game::Ent, game::Str, float, float);
void VR_SmallGib_TestMults ();
void VR_SmallGib_TestStrstrofsCheck (game::Str, float, float);
void VR_SmallGib_TestStrstrofs ();
void VR_SmallGib_TestStart (float);
float VR_SmallGib_TraceAge (float);
void VR_SmallGib_TraceFrame ();
float VR_SmallGib_TestUnderfoot (game::Ent self);
void VR_SmallGib_TestFrame ();
} // namespace qc
