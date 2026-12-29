// decls/combat.h -- the game functions of combat.cpp, combat_test.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float VR_Hit_Bloodless ();
void VR_Hit_SetZone (game::Ent, float, glm::vec3);
float VR_Hit_On (game::Ent);
float VR_Hit_Zone (game::Ent);
float VR_Hit_Pellets ();
float VR_Hit_PelletPart (float);
float VR_Hit_Discharge (game::Ent, game::Ent);
float VR_Hit_Blast (game::Ent, game::Ent);
void VR_Hit_Where (game::Ent, game::Ent, game::Ent, glm::vec3);
void VR_Hit_Push ();
void VR_Hit_Begin (float, float, glm::vec3, glm::vec3);
void VR_Hit_BeginProjectile (glm::vec3, glm::vec3);
void VR_Hit_BeginBloodless (glm::vec3, glm::vec3);
void VR_Hit_BeginAs (float, float);
void VR_Hit_At (glm::vec3, glm::vec3);
float VR_Hit_Hitscan ();
float VR_Melee_CapDamage (float, float);
void VR_Hit_End ();
float CanDamage (game::Ent self, game::Ent, game::Ent);
bool blastTraceClear (game::Ent, game::Ent, float);
void Killed (game::Ent, game::Ent);
float VR_Corpse_Parts (game::Ent);
float VR_Corpse_Health ();
float VR_Corpse_NoGib (float);
void VR_Corpse_DieWhole (game::Ent);
void VR_Corpse_Watch (game::Ent);
void VR_Corpse_Unwatch (game::Ent);
void VR_Corpse_ArmDying (game::Ent);
void VR_Corpse_Think2 (game::Ent self);
float VR_Corpse_Clear (game::Ent, glm::vec3, glm::vec3, float);
void VR_Corpse_Arm (game::Ent);
float VR_Corpse_PositionalFactor (game::Ent);
float VR_Hit_Class (game::Ent, game::Ent);
float VR_Hit_Bleeds (game::Ent, game::Ent);
float VR_Hit_TargetBleeds (game::Ent);
float VR_Hit_Statue (game::Ent); // (combat.cpp, sysaudit2; C++ only, no table line)
// sysdmg (combat.cpp; C++ only, no table lines): what a hit is (dmgf:: flags, vr_dmgflags.h), who it counts for, the
// one post-hit and the one outright kill
int VR_Hit_InflictorFlags (game::Ent inflictor);
int VR_Hit_Flags (game::Ent inflictor, game::Ent attacker);
bool VR_Hit_NoImpulse (game::Ent inflictor);
bool VR_Hit_BodyBlow (game::Ent targ, game::Ent inflictor, game::Ent attacker);
game::Ent VR_Instigator (game::Ent e);
void VR_Instigator_Note (game::Ent e, game::Ent by);
float VR_PostHit (game::Ent targ, game::Ent inflictor, game::Ent attacker, float take, float isVRMelee, bool knockdowns);
void T_Kill (game::Ent targ, game::Ent inflictor, game::Ent attacker, float isVRMelee);
void VR_Teeth_BluntHit (game::Ent targ, game::Ent inflictor, game::Ent attacker, float take);
int VR_Teeth_BluntHits (); // (the count of faces it struck: a test reads it)
float VR_Hit_ShotKind (game::Ent, game::Ent, float);
float VR_Hit_BlowKind (game::Ent, game::Ent, float);
float VR_Corpse_Damage (game::Ent, game::Ent, game::Ent, float);
void VR_Corpse_Gib (game::Ent, game::Ent, game::Ent, float);
void VR_Corpse_Struck (float, game::Ent, glm::vec3, glm::vec3, float, float);
void VR_Corpse_StrikeFrame (float);
float getVRMeleeBloodlust ();
void VR_Monster_Fall (game::Ent, float);
void VR_Shove_Start (game::Ent, glm::vec3, float);
void VR_Shove_Landed (game::Ent, float);
void VR_Shove_End (game::Ent self);
void VR_Shove_Think ();
float VR_Push_Mass (game::Ent);
void VR_Push (game::Ent, glm::vec3, float, float);
float VR_GibKind (game::Ent, game::Ent, float);
float VR_KillPush_Mult (game::Ent);
void VR_Gib_Overkill (game::Ent, game::Ent, game::Ent, float);
float VR_GibSpeedScale (game::Ent, game::Ent, float);
void VR_Climb_KnockOff (game::Ent, game::Str);
void VR_Ragdoll_NoteDeathHit (game::Ent);
void VR_Ragdoll_NoteDeathBlow (game::Ent targ, game::Ent inflictor, game::Ent attacker, float take); // (deathproc; C++ only, no table line)
void VR_BulletTime_Earn (game::Ent, game::Ent, float, float);
void VR_Provoke (game::Ent, game::Ent);
float T_DamageDeal (game::Ent, game::Ent, game::Ent, float, float);
float T_DamageImpl (game::Ent, game::Ent, game::Ent, float, float);
float VR_Parry_MeleeMonster (game::Ent);
float VR_Parry_Range (game::Ent, float);
float VR_Parry_WeaponLine (game::Ent, float);
float VR_Parry_LineBlocks (game::Ent, glm::vec3, glm::vec3, glm::vec3);
float VR_Parry_Blocks (game::Ent, float, glm::vec3);
void VR_Parry_Probe (game::Ent self);
float VR_Parry_ArmsCrossed (game::Ent, glm::vec3);
float VR_Parry_Guard (game::Ent, float, glm::vec3);
void VR_Parry_Hold (game::Ent);
void VR_Parry_Unsway (game::Ent);
void VR_Parry_Pose (game::Ent);
float VR_Leap_BlowEnded (game::Ent self);
void VR_Parry_Recover ();
float VR_Parry_TimingShare ();
float VR_Poise (game::Ent);
float VR_Poise_Factor (game::Ent);
void VR_Parry_GuardFrame ();
float VR_Parry_Strength (game::Ent, float, float);
void VR_Parry_InterruptFor (game::Ent, game::Ent, float);
void VR_Parry_Interrupt (game::Ent, game::Ent);
float VR_Parry_HandFor (game::Ent, glm::vec3);
float VR_Parry_FlatGuard (game::Ent, glm::vec3);
float VR_Parry_FlatFists (game::Ent, glm::vec3);
float VR_Parry (game::Ent, game::Ent, game::Ent, float);
float T_Damage (game::Ent, game::Ent, game::Ent, float);
void VR_QuadSound (game::Ent, game::Str);
float T_Damage_VRMelee (game::Ent, game::Ent, game::Ent, float);
void VR_ExplosionRumble (glm::vec3, float);
void T_RadiusDamage (game::Ent, game::Ent, float, game::Ent);
void VR_TestOnly (game::Ent);
float VR_TestSkips (game::Ent);
void VR_TestKill_Frame ();
void VR_TestHurt_Frame ();
} // namespace qc
