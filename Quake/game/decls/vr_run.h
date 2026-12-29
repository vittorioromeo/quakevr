// decls/vr_run.h -- the game functions of vr_run.cpp ... vr_run_test.cpp (11 files): each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void VR_Run_NewParms ();
float VR_Run_Damage (game::Ent, game::Ent, float);
float VR_Run_RefusesPickup (float);
float VR_Run_RefusesFire (float);
float VR_Run_RefusesEnt (game::Ent);
void VR_Run_ItemSpawned (game::Ent self);
void VR_Run_MapSpawned (float);
float VR_Run_ForcesElite (game::Ent);
float VR_Run_Respawn ();
float VR_Run_MonsterSpawning (game::Ent self);
float VR_Run_MonsterCopy (game::Ent self, float);
float VR_Run_EnemiesCheck (float, float);
float VR_Run_EnemiesChains ();
float VR_Run_HubAsks (game::Ent);
float VR_Run_TestCheck (float, float, float);
float VR_RunStartGun_Choice ();
float VR_RunStartMelee_Choice ();
void VR_RunStartWeapon_NewParms (game::Ent self);
float VR_RunMeleeOnly_IsGun (float);
float VR_RunMeleeOnly_Refuses (float);
float VR_RunMeleeOnly_RefusesEnt (game::Ent);
float VR_RunGlassCannon_Damage (game::Ent, float);
void VR_RPK_Add (game::Str, float, float, float, float, float, float);
float VR_RPK_WeaponTier (float);
void VR_RPK_Build ();
void VR_RPK_Load (float);
void VR_RPK_Spawn (float);
float VR_RPK_RowOf (game::Ent);
float VR_RPK_Unclassified ();
float VR_RPK_AmmoBit (float);
float VR_RPK_HeldMask (float);
float VR_RPK_Protected (game::Ent);
void VR_RunPickups_ItemSpawned (game::Ent self);
float VR_RPK_Roll (game::Ent, float);
float VR_RPK_Allowed (float, float);
void VR_RPK_Candidates (game::Ent, float, float, float, float);
float VR_RPK_Corner (float);
game::Ent VR_RPK_Make (game::Ent, float, float);
float VR_RPK_NearMask (game::Ent);
void VR_RPK_One (game::Ent, float);
void VR_RunPickups_MapSpawned (float);
float VR_RunIronman_Respawn ();
glm::vec3 VR_RunEnemyRandom_Mins (float);
glm::vec3 VR_RunEnemyRandom_Maxs (float);
float VR_RunEnemyRandom_ADHere ();
float VR_RunEnemyRandom_Crucified (game::Ent);
void VR_RunEnemyRandom_Seed (game::Ent, float);
float VR_RunEnemyRandom_Roll ();
float VR_RunEnemyRandom_Headroom (game::Ent, float, float);
float VR_RunEnemyRandom_Allowed (game::Ent, float, float, float);
void VR_RunEnemyRandom_Swap (game::Ent self);
void VR_RunEnemyRandom_Become (game::Ent self, game::Str, float);
float VR_RunEnemyRandom_Check (float);
void VR_Run_KindRefused ();
float VR_RunEnemyCount_Copies (game::Ent self);
float VR_RunEnemyCount_Crowded (game::Ent self, glm::vec3, float);
float VR_RunEnemyCount_NewTrigger (glm::vec3, glm::vec3, glm::vec3, glm::vec3);
float VR_RunEnemyCount_Fits (game::Ent self, glm::vec3, glm::vec3, float, glm::vec3, glm::vec3);
float VR_RunEnemyCount_Place (game::Ent self, float, game::Ent);
void VR_Run_MonsterCopied (game::Ent self);
float VR_RunEnemyCount_Check (float);
float VR_RunEnemyCount_Chains ();
float VR_RunAllElites_Forces (game::Ent);
void VR_RT_To (float, float);
void VR_RT_Resume (game::Str);
void VR_RT_Store ();
void VR_RT_End ();
float VR_RT_Mod (float, float);
void VR_RT_Layout (float);
float VR_RT_Links ();
void VR_RT_CheckLayout (float, game::Str);
void VR_RT_Pickups ();
void VR_RT_Ironman ();
void VR_RunTest_Frame ();
float VR_RLT_Blow (game::Ent, game::Ent, float, float, float);
float VR_Run_LaunchCheck (float, float, float);
float VR_Run_PresetLaunchCheck (float, float, float);
void VR_RAT_Expect (game::Str, float);
void VR_RAT_Share (game::Str, float, float, float, float);
glm::vec3 VR_RAT_Seed (float);
float VR_RAT_Owned (float);
float VR_RAT_TierOf (float);
float VR_RAT_RareEarly ();
void VR_RAT_Knights (float);
void VR_RAT_Grunts (float);
void VR_RAT_Armour (float);
void VR_RAT_Map (float, float);
float VR_Run_ArmedCheck1 (float, float, float);
float VR_Run_ArmedCheck2 (float, float, float);
float VR_Run_ArmedCheck3 (float, float, float);
float VR_Run_ArmedCheck4 (float, float, float);
float VR_Run_ElitesCheck (float, float, float);
void VR_RunPromote_Roll (game::Ent);
float VR_RunPromote_RollKind (game::Ent, float);
float VR_Run_PromoteCheck (float, float, float);
float VR_Classic_Check (float, float, float);
float VR_Classic_DropCheck (float, float, float);
} // namespace qc
