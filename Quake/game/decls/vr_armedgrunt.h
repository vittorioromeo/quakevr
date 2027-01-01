// decls/vr_armedgrunt.h -- the game functions of vr_armedgrunt.cpp ... vr_armedgrunt_twohand_test.cpp (47 files): each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float VR_AG_Still (game::Ent);
float VR_AG_Freed (game::Ent);
float VR_AGAI_Skill (float, float, float);
float VR_AGAI_Aggression (game::Ent self);
float VR_AGAI_Accuracy (game::Ent self);
float VR_AGAI_Reaction (game::Ent self);
float VR_AGAI_Retreat ();
float VR_AGAI_FireRate (game::Ent self);
float VR_AG_Speed (game::Ent self);
float VR_AG_StepDir (game::Ent self, float);
float VR_AG_Walk (game::Ent self, float, float);
float VR_AGAI_Press (game::Ent self);
void VR_AGAI_AttackFinished (game::Ent self, float);
float VR_AGAI_SpreadExtra (game::Ent self, float);
void VR_AGAI_React (game::Ent self);
glm::vec3 VR_AGAI_LaserError (game::Ent self, glm::vec3);
glm::vec3 modelvertex (game::Ent, float);
glm::vec3 weaponmuzzle (game::Ent);
void VR_AG_Log (game::Str);
float VR_AG_Class (float);
float VR_AG_Stream (float);
float VR_AG_Usable (float);
float VR_AG_ClipSize (float);
float VR_AG_ClipOf (game::Ent self, float, game::Ent);
float VR_AG_SingleUse (float);
float VR_AG_SpareClips (float, game::Ent);
float VR_AG_ReloadTime (game::Ent);
float VR_AG_SpawnReserve (float, game::Ent);
float VR_AG_MinRange (float);
float VR_AG_FireMin (game::Ent, float);
bool VR_AG_Rushing (game::Ent);
float VR_AGR_BladeFrom (game::Ent); // (vr_armedrepl.cpp)
float VR_AGR_GunFrom (game::Ent); // ...
float VR_AG_Chance (float, float);
float VR_AG_HasRanges (float);
float VR_AG_RangeOf (float);
float VR_AG_Threat (game::Ent, game::Ent);
float VR_AG_Ranges (game::Ent self, game::Ent);
float VR_AG_RangeStep (game::Ent self, float, float);
float VR_AG_MeleeLen (game::Ent);
float VR_AG_MeleeStandoff (game::Ent);
float VR_AG_MeleeStart (game::Ent);
bool VR_AG_BodiesMet (game::Ent, float);
float VR_AG_MeleeFrom (game::Ent);
bool VR_AG_CloseIn (game::Ent, float);
float VR_AG_BlowBase (game::Ent, game::Ent);
float VR_AG_BlowLands (game::Ent, game::Ent);
float VR_AG_MeleeSpaceMove (game::Ent self, float);
float VR_AG_RangeMove (game::Ent self, float);
float VR_AG_ShoveClose (game::Ent self, game::Ent);
float VR_AG_ShoveCloseIn (float);
float VR_AG_WalkFire (game::Ent self, float, float);
float VR_AG_Decode (float);
game::Str VR_AG_NameOf (float, float, game::Ent);
void VR_AG_PoolAdd (float, float);
float VR_AG_PickWeapon ();
glm::vec3 VR_AG_Rotate (glm::vec3, glm::vec3, float);
void VR_AG_PlaceProp (game::Ent, game::Ent);
void VR_AG_PropSize (game::Ent);
void VR_AG_PropWas (game::Ent);
void VR_AG_PropThink ();
float VR_AG_Hands (float, float); // (syshands; C++ only, no table line)
float VR_AG_Swung (float, float); // (syshands; C++ only, no table line)
float VR_AG_OneHanded (float, float);
float VR_AG_Big (float, float);
float VR_AG_DualGun (float, float);
float VR_AG_Pairable (float, float);
float VR_AG_Pairs (float, float, float, float);
float VR_AG_DualGuns (game::Ent);
float VR_AG_PairsFor (game::Ent, float, float, float, float);
void VR_AG_Swap (game::Ent);
void VR_AG_Settle (game::Ent);
void VR_AG_Arm (game::Ent, float, float, game::Ent);
float VR_AG_ArmLeft (game::Ent, float, float, game::Ent);
game::Ent VR_AG_MakeProp (game::Ent, float, float, game::Ent);
void VR_AG_PocketClear (game::Ent);
void VR_AG_Pocket (game::Ent, float, float, float);
float VR_AG_Unpocket (game::Ent, float, float);
game::Ent VR_AG_DropHeld (game::Ent, glm::vec3);
void VR_AG_DisarmBy (game::Ent, game::Ent, glm::vec3, float, game::Str);
void VR_AG_Disarm (game::Ent, glm::vec3, float, game::Str);
void VR_AG_Yank (game::Ent, game::Ent, float);
float VR_AG_GripNow (game::Ent, game::Ent, float);
void VR_AG_HandGrab (game::Ent, game::Ent, float);
float VR_AG_GrabSpeed (game::Ent p, game::Ent pl, glm::vec3 at, glm::vec3 hv); // (native: no QuakeC name)
void VR_AG_PropHandTouch ();
void VR_AG_RagWeaponGrab (game::Ent, game::Ent, float);
float VR_AG_DualPenalty (game::Ent);
float VR_AG_KickLeft (game::Ent);
glm::vec3 VR_AG_Angles (glm::vec3);
float VR_AG_Lobs (float);
float VR_AG_XOn (game::Ent self, game::Ent);
glm::vec3 VR_AG_XPoint (game::Ent, float, glm::vec3, glm::vec3);
glm::vec3 VR_AG_XFrom (game::Ent self);
float VR_AG_XReach (game::Ent self, glm::vec3, game::Ent, glm::vec3, float);
float VR_AG_Expose (game::Ent self, float);
glm::vec3 VR_AG_AimPoint (game::Ent self);
glm::vec3 VR_AG_AimDir (game::Ent self, glm::vec3);
float VR_AG_MissRight (glm::vec3, glm::vec3, glm::vec3);
glm::vec3 VR_AG_DrawnMuzzle (game::Ent, glm::vec3);
void VR_AG_SetHand (game::Ent, glm::vec3);
float VR_AG_FriendSpread (float);
float VR_AI_IsFriend (game::Ent self, game::Ent);
game::Ent VR_AG_FriendInLine (game::Ent self, glm::vec3, float);
float VR_AI_FriendCare (game::Ent self, game::Ent, float, float, float, float);
float VR_AG_FriendHold (game::Ent self, glm::vec3, float);
glm::vec3 VR_AG_BlastPoint (game::Ent self, float, glm::vec3, glm::vec3);
glm::vec3 VR_AG_ArcBurst (game::Ent self, glm::vec3, glm::vec3, float);
float VR_AG_SafeDist (float);
float VR_AG_BlastSafe (game::Ent self, game::Ent, glm::vec3);
game::Ent VR_AG_NearMine (game::Ent self);
void VR_AG_ShootProp (game::Ent);
void VR_AG_Shoot ();
void VR_AG_Strike ();
void vr_ag_run1 ();
void vr_ag_run2 ();
void vr_ag_run3 ();
void vr_ag_run4 ();
void vr_ag_run5 ();
void vr_ag_run6 ();
void vr_ag_run7 ();
void vr_ag_run8 ();
void VR_AG_SeqEvent (game::Ent self, game::Str, game::Str, float);
void vr_ag_taunt_wait ();
void vr_ag_hunt ();
void VR_AG_AfterAttack ();
float VR_AG_FireInterval (game::Ent self, game::Ent);
float VR_AG_RefireReady (game::Ent);
float VR_AG_DwellVariant (game::Ent);
float VR_AG_FireClass (game::Ent);
float VR_AG_ShotRounds (game::Ent);
bool VR_AG_LanceCharge (game::Ent);
bool VR_AG_LanceCharging (game::Ent);
void VR_AG_AtkFrame (float);
float VR_AG_Spent (game::Ent);
float VR_AG_StreamOn (game::Ent self);
void vr_ag_atk1 ();
void vr_ag_atk2 ();
void vr_ag_atk3 ();
void vr_ag_atk4 ();
void vr_ag_atk5 ();
void vr_ag_atk6 ();
void vr_ag_atk7 ();
void vr_ag_atk8 ();
void vr_ag_atk9 ();
void vr_ag_swing1 (game::Ent self);
void vr_ag_swing2 (game::Ent self);
void vr_ag_swing3 (game::Ent self);
void vr_ag_swing4 ();
void vr_ag_swing5 (game::Ent self);
void vr_ag_swing6 ();
void VR_AG_ReloadFrame (game::Ent self);
void vr_ag_reload1 (game::Ent self);
void vr_ag_reload2 (game::Ent self);
void vr_ag_reload3 (game::Ent self);
void vr_ag_reload4 (game::Ent self);
void vr_ag_reload5 (game::Ent self);
void vr_ag_reload6 (game::Ent self);
void vr_ag_reload7 (game::Ent self);
void vr_ag_reload8 (game::Ent self);
void vr_ag_reload9 (game::Ent self);
void vr_ag_reload10 (game::Ent self);
void vr_ag_reload11 (game::Ent self);
void VR_AG_TakeBegin ();
void VR_AG_TakeGrab (game::Ent self);
void vr_ag_takestep ();
void vr_ag_take1 ();
void vr_ag_take2 ();
void vr_ag_take3 ();
void vr_ag_take4 ();
void vr_ag_take5 ();
void vr_ag_take6 ();
float VR_AG_Taking (game::Ent);
float VR_AG_SecondOk (game::Ent, game::Ent);
game::Ent VR_AG_FindWeapon ();
float VR_AG_WantsSecond (game::Ent self, game::Ent);
float VR_AG_Seeking ();
void VR_AG_Run (float);
float VR_AG_Idle ();
float VR_AM_SpellTry (game::Ent);
float VR_AM_GunCasts (game::Ent);
float VR_AG_CheckAttack ();
void VR_AG_Missile ();
void VR_AG_Melee ();
float VR_AG_DamageScale (game::Ent, game::Ent, game::Ent, float);
void VR_AG_Hit (game::Ent, game::Ent, game::Ent, float);
void VR_AG_MaybeFlareGun (game::Ent, float);
void VR_AG_DrawMain (game::Ent);
void VR_AG_DropMain (game::Ent, glm::vec3);
float VR_AG_SoldierDrop (game::Ent self);
float VR_AG_Dying ();
void monster_vr_grunt ();
void monster_vr_enforcer ();
void monster_vr_knight ();
void monster_vr_dguard ();
void monster_vr_dcrossbow ();
void monster_vr_hknight ();
void monster_vr_ogre ();
bool VR_AM_OneSaw (float kind);
bool VR_AGP_SawsBlade (game::Ent g_);
void VR_AM_OgreOwn (game::Ent g_);
void VR_AM_Spawn (float);
void VR_AM_ArmAll (float, float, game::Ent, float, float);
glm::vec3 VR_AG_DazzleEye (game::Ent);
float VR_AG_DazzleFrom (game::Ent, game::Ent);
void VR_AG_DazzleTick (game::Ent);
float VR_AG_DazzleShare (game::Ent);
float VR_AG_DazzleUpright (game::Ent); // (C++ only: the shield's share in its body's pose; archive/ROUND26.md "dazzleup")
float VR_AG_DazzleHeadShare (game::Ent, float frame);
float VR_AG_GunTwoHands (game::Ent, game::Ent);
float VR_AG_DazzleAim (game::Ent);
float VR_AG_ShieldDual (game::Ent);
float VR_AG_ShieldingLeft (game::Ent);
glm::vec3 VR_AGP_ShieldAt (game::Ent);
glm::vec3 VR_AG_DazzleTweak (game::Ent, float);
glm::vec3 VR_AG_DazzleTurn (glm::vec3, glm::vec3);
glm::vec3 VR_AG_ShieldPole (game::Ent, glm::vec3);
void VR_AG_ShieldGunTurn (game::Ent, float);
void VR_AGP_Shield (game::Ent, game::Ent);
game::Str VR_DazzleStudio_WeaponName (float, float, float);
float VR_DazzleStudio_Bayonet (float);
glm::vec3 VR_DazzleStudio_Held ();
void VR_AGS_Log (game::Str);
game::Str VR_AGS_KindName (float);
float VR_AGS_KindWeight (float);
float VR_AGS_Closest (glm::vec3, glm::vec3, glm::vec3, glm::vec3);
void VR_AGS_HandLine (game::Ent, game::Ent);
float VR_Disarm_Add (game::Ent, float, glm::vec3);
float VR_Disarm_Roll (game::Ent, float);
float VR_Disarm_ProjChance (float, float, float, float);
float VR_AGS_HullGap (game::Ent, game::Ent, float, glm::vec3, glm::vec3, float);
bool VR_AGS_OnForearm (game::Ent, game::Ent, glm::vec3, glm::vec3, float); // (hand-written)
void VR_AGS_MeetOne (game::Ent, game::Ent, glm::vec3, glm::vec3);
float VR_AGS_Held (game::Ent);
void VR_AGS_Add (game::Ent, float, glm::vec3, float, glm::vec3, float, game::Ent);
float VR_AGS_Blocks (game::Ent, glm::vec3, glm::vec3, game::Ent, float);
void VR_AGS_Stopped (game::Ent, glm::vec3, float);
float VR_AGS_Shot (game::Ent, glm::vec3, glm::vec3, glm::vec3, float, float);
float VR_AGS_Hit (game::Ent, game::Ent, game::Ent, float);
float VR_AGS_ProjKind (game::Ent);
float VR_AGS_ProjDamage (game::Ent, float);
void VR_AGS_ProjRoll (game::Ent, game::Ent, game::Ent, float, glm::vec3, glm::vec3);
void VR_AGS_Projectiles (game::Ent, game::Ent);
void VR_AGS_Show (game::Ent, game::Ent);
void VR_AGS_ShotOut (game::Ent, game::Ent);
float VR_AGS_Frame (game::Ent, game::Ent);
glm::vec3 VR_AGPar_Chest (game::Ent);
float VR_AGPar_SkillChance ();
float VR_AGPar_SkillReact ();
float VR_AGPar_Guards (game::Ent);
float VR_AGPar_Able (game::Ent, game::Ent);
float VR_AGPar_SweepMeets (glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::vec3, float);
float VR_AGPar_SweepHeld (game::Ent, glm::vec3, glm::vec3, glm::vec3, glm::vec3, float);
float VR_AGPar_SweepAt (glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::vec3);
float VR_AGPar_PlayerMeets (game::Ent, game::Ent, float, glm::vec3);
float VR_AGPar_MonsterMeets (game::Ent, game::Ent);
float VR_AGPar_Parried (game::Ent, game::Ent, float, float);
float VR_AG_StrikeGap (glm::vec3, glm::vec3, float, float);
void VR_AG_BoxAdd (glm::vec3);
void VR_AG_StrikeBroad ();
float VR_AG_StrikeMeets (game::Ent, game::Ent, game::Ent, float);
float VR_AG_HandLineDist (game::Ent, game::Ent, glm::vec3);
float VR_AG_BlowGap (game::Ent, game::Ent, glm::vec3);
float VR_AG_BladeMarked (game::Ent, game::Ent, float);
void VR_AG_BladeContact (game::Ent, game::Ent, game::Ent, float, glm::vec3, float, float);
float VR_AG_BladeMet (game::Ent, game::Ent, game::Ent, float, glm::vec3, float);
float VR_AG_BlowOnWeapon (game::Ent, game::Ent, float, glm::vec3);
float VR_AG_ThrowOnWeapon (game::Ent, game::Ent, game::Ent);
float VR_AGPar_Blow (game::Ent, game::Ent, game::Ent, float);
float VR_AGPar_HandParries (game::Ent, game::Ent, float);
float VR_AGPar_Marked (game::Ent, game::Ent, float);
float VR_AG_StrikeFrame (game::Ent, game::Ent);
void VR_AGPar_Frame (game::Ent);
void VR_AGPar_FrameQC (game::Ent);
void VR_AGPar_Pose (game::Ent, game::Ent);
glm::vec3 VR_AGPar_Meet (game::Ent, game::Ent);
float VR_AGG_Cat (game::Ent, float);
float VR_AGG_ThreatHand (game::Ent);
float VR_AGG_Mult (float, float);
float VR_AGG_Odds (float, float);
float VR_AGG_Rand (float, float);
float VR_AGG_RaisedHand (game::Ent, game::Ent, float, float);
float VR_AGG_Roll (game::Ent, game::Ent, float, float);
void VR_AGG_Drop (game::Ent);
float VR_AGG_ReadReach ();
float VR_AGG_Frame (game::Ent self, game::Ent);
float VR_AGG_HoldFire (game::Ent);
game::Str VR_AGG_Label (game::Ent);
float VR_AG_ThinkLod (game::Ent, float);
float VR_AG_ThinkLodKeep (game::Ent);
float VR_AG_RagFireGun (game::Ent);
float VR_AG_RagFireInterval (int, int, float);
void VR_AGRR_Frame (); // (vr_armedgrunt_ragrate_test.cpp: hand-written)
void VR_AGRA_Frame (); // (vr_armedgrunt_ragaim_test.cpp: hand-written)
// Firing while down's measures (vr_armedgrunt_ragfire.cpp, read by test 248): the last shot's and the holds' counts.
struct RagFireStats
{
	float shotErr; // the last shot's line off the way to its target (deg)
	float shotGun; // ... its drawn gun's (deg)
	int offCone; // due shots held: its gun pointing away (past vr_agrunt_ragfire_cone)
	int blocked; // due shots held: its line into the world or another monster
	int reloads; // reloads lying
	int unheld; // due shots refused: its weapon not held and drawn (ghostgun: not its, not in its hand, not seen)
	int forced; // get-ups forced: down past vr_agrunt_ragfire_downmax (ghostgun)
	int thinkLost; // ... of them, its knockdown's think lost (another think set on its ragdoll)
};
RagFireStats& ragfireStats ();
// ghostgun (vr_armedgrunt_ragfire.cpp): the weapon it would fire lying is held and drawn (its own, in its hand, seen).
bool VR_AG_RagFireHolds (game::Ent g, game::Ent p);
// ghostgun: an armed humanoid down past vr_agrunt_ragfire_downmax gets up (its prop's think, every frame it is down).
void VR_AG_DownWatch (game::Ent g);
// deathgun (vr_armedgrunt_deathgun.cpp): a dying armed humanoid holds its gun a while, last shots, then lets go.
struct DeathGunStats
{
	int holds; // deaths holding on to their weapon
	int atOnce; // deaths dropping it at once (sudden: lastWhy)
	int released; // holds let go (lastWhy, lastHeld)
	int grabbed; // weapons taken from a dead hand
	int shots; // last shots fired
	int heldBack; // last shots held back (a blast too near it)
	int lastShots; // the last hold's last shots to come
	float lastHeld; // s the last let-go held it
	float lastOff; // deg the last last shot was off its killer
	float mostOff; // deg the wildest
	char lastWhy[64]; // why the last drop at once, or the last let-go
	// deathrof: its gun's refire kept
	int gaps; // last shots fired after an earlier shot of the same gun (a gap measured)
	int tooFast; // ... sooner than its gun's refire after it
	int slowed; // last shots put off to its gun's refire (deathgun's random gap alone, as before, sooner)
	float leastRatio; // the shortest gap measured over its gun's refire (0 none yet)
	float lastRefire; // s: the last last shot's gun's refire
	int capped; // holds whose last shots were cut to the rounds in its clip
};
DeathGunStats& deathgunStats ();
bool& agDyingShot (); // a last shot being fired (VR_AG_ShootProp: no friend hold)
bool VR_AG_DeathGunBegin (game::Ent g);
bool VR_AG_DeathGunFrame (game::Ent g, game::Ent p);
void VR_AG_DeathGunGrab (game::Ent g, game::Ent p, game::Ent pl, float h);
void VR_AG_DeathGunTestsBegin (float t); // (vr_agrunt_test t begins: deathgun off for the tests before it but 271)
void VR_AG_DeathGunTestsEnd (); // (... over: as it was)
void VR_AGDG_Frame (); // (vr_armedgrunt_deathgun_test.cpp: hand-written)
// ammosync (vr_armedgrunt.cpp VR_AG_TakeDone): a gun taken up empty is reloaded first, or thrown away and never taken again
struct AgAmmoSyncStats
{
	int reloadFirst; // guns taken up empty, reloaded first (rounds for them)
	int spurned; // ... thrown away at once (none)
	int dropKnown; // agdrop: guns an armed humanoid let go of empty, with nothing to load them with (it knows)
	int witnessKnown; // ... monsters in sight of such a drop (they know too)
};
AgAmmoSyncStats& agAmmoSyncStats ();
void VR_AG_TakeDone (game::Ent g); // (a take's last frame: reload first, throw away, or on)
float VR_AG_Spurned (game::Ent g, game::Ent w); // (w: a weapon lying whose record g knows empty: not taken while so)
void VR_AG_SpurnNote (game::Ent g, game::Ent inst); // (agdrop: g knows the gun of record inst empty)
void VR_AG_ShoveLanded (game::Ent g); // (launchershove: its shove has pushed you off: to its gun's distance now)
bool VR_AG_DryFired (game::Ent p); // (launchershove: held gun p, empty, has clicked a moment ago; else it clicks now)
void VR_AG_SpurnDrop (game::Ent g, game::Ent p); // (agdrop: g drops its held p empty: it and monsters in sight know)
void VR_AGAS_Frame (); // (vr_ammosync_test.cpp: hand-written, vr_agrunt_test 278)
void VR_AGDrop_Frame (); // (vr_agdrop_test.cpp: hand-written, vr_agrunt_test 279)
// altammo (vr_armedgrunt_altammo.cpp): an armed humanoid spawning with its weapon's alternative ammo by a chance.
struct AltAmmoStats
{
	int rolled; // spawns rolled for it (a weapon taking one, a chance above 0)
	int loaded; // spawns loaded with it (rolled under the chance, or the toolgun's Alt Ammo)
};
AltAmmoStats& altAmmoStats ();
// The codes past QuakeC's own (vr_armedgrunt.qc VR_AG_CODE_*): the drill, Dwell's weapons.
inline constexpr float VR_AG_CODE_DRILL = 107.0f;
inline constexpr float VR_AG_CODE_ROTARY = 108.0f;
inline constexpr float VR_AG_CODE_LANCE = 109.0f;
void VR_AG_DecodedInst (game::Ent inst); // the decoded code's variant put on its record: AD's upgrade, or Dwell's weapon
float VR_AG_AltAmmoTakes (float wid, game::Ent inst); // 1: weapon wid (record inst, or world) takes an alternative ammo here
float VR_AG_AltAmmoChance (float skill, float arena, float wave); // the chance one spawns with it: the skill's, the wave's
void VR_AG_AltAmmoRoll (game::Ent g, float want, float* flags, game::Ent inst, float want2, float* flags2); // (VR_AM_Spawn)
void VR_AG_AltAmmoTestsBegin (float t); // (vr_agrunt_test t begins: the chance 0 for the tests before it but 277)
void VR_AG_AltAmmoTestsEnd (); // (... over: as it was)
void VR_AG_BlastCarveTestsBegin (float t); // (vr_agrunt_test 1, 12, 47 or 248 begins: blasts carve nothing, vr_geomod_explosions 0)
void VR_AG_BlastCarveTestsEnd (); // (... over: as it was)
void VR_AGAA_Frame (); // (vr_armedgrunt_altammo_test.cpp: hand-written)
void VR_HUMS_Frame (); // (vr_humscheme_test.cpp: hand-written)
void VR_AGCG_Frame (); // (vr_corpsegun_test.cpp: hand-written)
void VR_AGGG_Frame (); // (vr_armedgrunt_ghostgun_test.cpp: hand-written)
void VR_AGRS_Frame (); // (vr_armedgrunt_ragspring_test.cpp: hand-written)
float VR_AG_RagFireTime (game::Ent g); // (vr_armedgrunt_ragfire.cpp: how much longer a pistol's owner stays down)
void VR_AGGB_Frame (); // (vr_armedgrunt_gunbody_test.cpp: hand-written)
void VR_AGGF_Frame (); // (... its falls: test 284)
void VR_AGGS_Frame (); // (... its shots while down: test 312)
void VR_AGGL_Frame (); // (vr_gunlevel_test.cpp: hand-written)
void VR_AGID_Frame (); // (vr_infectdog_test.cpp: hand-written)
void VR_AGOS_Frame (); // (vr_ogresaw_test.cpp: hand-written)
void VR_AGLO_Frame (); // (vr_loadouts_test.cpp: hand-written)
void VR_AGOV_Frame (); // (vr_ogrevariants_test.cpp: hand-written)
void VR_AGMeet_Frame (); // (vr_ogrereach_test.cpp: hand-written)
void VR_AGStand_Frame ();
void VR_AGCharge_Frame (); // (vr_foeai_charge_test.cpp)
void VR_AGPQ_Frame (); // (vr_agposecache_test.cpp: hand-written)
void VR_AGOT_Frame (); // (vr_ogretough_test.cpp: hand-written)
void VR_AGHO_Frame (); // (vr_ogrepress_test.cpp: hand-written)
void VR_AGPress_Frame ();
void VR_AGEvade_Frame (); // (vr_foeai_evade_test.cpp: hand-written)
void VR_AGGive_Frame ();
void VR_AGShots_Frame ();
void VR_AGPG_Frame ();
void VR_AGFollow_Frame (); // (vr_launchershove_test.cpp: hand-written)
void VR_AGDry_Frame ();
void VR_AGPlain_Frame ();
void VR_AGBP_Frame (float); // (vr_agbodypose_test.cpp: hand-written)
void VR_BulletOrigin_Frame (); // (vr_bulletorigin_test.cpp: hand-written)
void VR_AG_RagFire (game::Ent, game::Ent);
float VR_AGT_Kind ();
game::Str VR_AGT_Classname ();
float VR_AGT_Wid (float);
float VR_AGT_Class (float);
game::Str VR_AGT_Name (float);
game::Ent VR_AGT_Spawn (float, float);
void VR_AGT_Hunt (game::Ent);
void VR_AGT_NeedsDrawn ();
void VR_AGT_Remove (game::Ent);
void VR_AGT_ClearWeapons ();
void VR_AGT_ClearGibs ();
void VR_AGT_HoldStart ();
void VR_AGT_ClearShots ();
void VR_AGT_Print (game::Str);
void VR_AGT_Check (game::Str, float);
game::Ent VR_AGT_LyingNear (glm::vec3);
void VR_AGTest_Weapons ();
void VR_AGTest_Sequence ();
void VR_AGT_HandToHeight (game::Ent, float);
void VR_AGTest_Yank ();
void VR_AGTest_State ();
void VR_AGTest_Blast ();
void VR_AGTest_IdleRearm ();
void VR_AGT_PoseRow (float);
void VR_AGTest_Dual ();
void VR_AGT_SweepSwing (game::Ent, float, float);
void VR_AGTest_Sweep ();
game::Ent VR_AGT_SpawnPair (float, float, float);
void VR_AGTest_DualSpawns ();
void VR_AGT_RemovePair (game::Ent);
void VR_AGT_PairCheck (float, float, float);
void VR_AGT_Volley (game::Ent, game::Ent, float);
void VR_AGTest_DualGuns ();
float VR_AGT_SheetSet (float);
game::Str VR_AGT_SheetPoseName (float);
void VR_AGT_SheetPose (game::Ent, float);
void VR_AGTest_Sheet ();
void VR_AGTest_DualRow ();
void VR_AGTest_Frame ();
float VR_AGG_Set (float);
void VR_AGG_TargetPain (game::Ent self, game::Ent, float);
void VR_AGG_TargetDie (game::Ent self);
game::Ent VR_AGG_Target ();
game::Str VR_AGG_State (game::Ent);
void VR_AGG_CloseEnd (game::Ent);
game::Str VR_AGG_Close (game::Ent);
void VR_AGG_Next ();
void VR_AGTest_Glitch ();
glm::vec3 VR_AGSP_Local (game::Ent, game::Ent);
float VR_AGSP_KeyCase (game::Ent, game::Ent);
void VR_AGSP_Frame ();
float VR_AGBY_ShotAt (float);
void VR_AGBY_Chances (game::Str);
void VR_AGBY_ChancesBack ();
game::Ent VR_AGBY_Spawn (float, float, game::Str);
float VR_AGBY_Has (game::Ent);
void VR_AGBY_End ();
void VR_AGBY_To (float);
void VR_AGBY_Frame ();
void VR_AGBY_SpawnOne ();
void VR_AGBY_StripFrame ();
void VR_AGBY_LoopStop ();
void VR_AGBY_LoopFrame (float);
void VR_AGST_Print (game::Str);
void VR_AGST_Check (game::Str, float);
float VR_AGST_Setup (float);
game::Ent VR_AGST_Target (game::Ent);
glm::vec3 VR_AGST_AimAt (game::Ent, game::Ent);
void VR_AGST_Fire (game::Ent, game::Ent);
void VR_AGST_Report ();
void VR_AGS_TestFrame (float);
game::Str VR_AGPJ_KindName (float);
game::Str VR_AGPJ_WhereName (float);
float VR_AGPJ_Expect (float, float);
float VR_AGPJ_Damage (float);
glm::vec3 VR_AGPJ_AimAt (game::Ent, game::Ent, float);
void VR_AGPJ_Fire (game::Ent, game::Ent, float, float);
void VR_AGPJ_Report ();
void VR_AGS_ProjTestFrame ();
float VR_AGCD_Clients ();
game::Ent VR_AGCD_MapGrunt ();
float VR_AGCD_Gap ();
void VR_AGCD_Blast (glm::vec3, glm::vec3);
void VR_AGCD_Frame ();
void VR_AG2_Print (game::Str);
void VR_AG2_Pull (float, float);
void VR_AG2_Fresh ();
float VR_AG2_OffStrike (game::Ent, game::Ent, float);
void VR_AG2_Frame ();
game::Str VR_AGTP_Xyz (glm::vec3);
void VR_AGTP_Frame ();
game::Str VR_AGRB_Trig (float);
game::Str VR_AGRB_Point (float);
float VR_AGRB_Pt (float);
float VR_AGRB_Bone (game::Ent, float);
float VR_AGRB_Next ();
void VR_AGRB_End (game::Ent, game::Ent);
void VR_AGRB_Frame ();
void VR_AGPT2_Print (game::Str);
void VR_AGPT2_Check (game::Str, float);
void VR_AGPT2_Hold (game::Ent);
float VR_AGPT2_Miss (game::Ent, glm::vec3, glm::vec3, glm::vec3);
float VR_AGPT2_Blow (game::Ent, glm::vec3, glm::vec3, glm::vec3, glm::vec3);
glm::vec3 VR_AGPT2_At (game::Ent, glm::vec3);
float VR_AGPT2_WeaponBlow (game::Ent);
void VR_AGPT2_End ();
void VR_AGPar_Test ();
game::Str VR_AGST_Name (float);
void VR_AGST_Hold (game::Ent, float);
void VR_AGST_Blow ();
float VR_AGST_Melee (game::Ent, glm::vec3, glm::vec3);
void VR_AGST_End ();
void VR_AGST_Strike (game::Ent, float);
void VR_AGST_Frame ();
game::Str VR_AGAW_Name (float);
float VR_AGAW_Wid (float);
float VR_AGAW_Dual (float);
game::Str VR_AGAW_Holds (game::Ent);
void VR_AGAW_PunchFrom (glm::vec3);
void VR_AGAW_PunchThrough (glm::vec3);
glm::vec3 VR_AGAW_Target (game::Ent, game::Ent);
void VR_AGAW_Calm (game::Ent);
void VR_AGAW_End ();
void VR_AGAW_Spawn (float);
void VR_AGAW_DualBlow (game::Ent);
void VR_AGAW_Watch (game::Ent);
void VR_AGAW_Frame ();
game::Str VR_AGBL_Name (float);
void VR_AGBL_End ();
void VR_AGBL_Strike (game::Ent, float);
void VR_AGBL_Frame ();
float VR_AGXT_Front (game::Ent);
void VR_AGXT_Frame ();
float VR_AGDZ_Dist ();
float VR_AGDZ_Forearm (game::Ent, float);
void VR_AGDZ_CheckForearm (game::Ent, game::Str, float);
float VR_AGDZ_Acc (game::Ent);
void VR_AGDZ_Hold (game::Ent, float, float, float);
float VR_AGDZ_LampOn ();
float VR_AGDZ_Ready (game::Ent);
float VR_AGDZ_HandUp (game::Ent, float);
void VR_AGDZ_Step (float);
float VR_AGDZ_KindWid (float);
void VR_AGDZ_Frame ();
game::Str VR_AGPP_KeepName (float);
void VR_AGPP_KeepAll (float);
void VR_AGPP_Hands (game::Ent, float);
void VR_AGPP_Place (game::Ent, game::Ent, float);
game::Str VR_AGPP_Setup (float, float);
float VR_AGPP_Cases (float);
game::Str VR_AGPP_Name (float, float);
void VR_AGPP_Track (game::Ent);
float VR_AGPP_In (float, float, float);
void VR_AGPP_Note (float, game::Str);
void VR_AGPP_Strike (game::Ent);
float VR_AGPP_Punch (game::Ent);
float VR_AGPP_Rolls (game::Ent, float, float, float);
void VR_AGPP_Frame (float);
void VR_AGPP_Case95 (game::Ent, float);
void VR_AGPP_Case96 (game::Ent, float);
float VR_AGBT_MeleeWid (float);
game::Str VR_AGBT_Source (float);
void VR_AGBT_Decode (float);
void VR_AGBT_PickupBegin (float);
void VR_AGBT_Pickup ();
float VR_AGBT_WalkWid (float);
void VR_AGBT_WalkIn ();
float VR_AGBT_GunWid (float);
void VR_AGBT_RowRemove ();
void VR_AGBT_Friendly ();
void VR_AGBT_Crowd ();
void VR_AGBT_Frame (float);
float VR_AGCT_Share (float);
float VR_AGCT_Speed (float);
game::Str VR_AGCT_Name (float);
glm::vec3 VR_AGCT_Point (game::Ent, float);
void VR_AGCT_Grab ();
void VR_AGCT_Lying ();
void VR_AGCT_Frame (float);
float VR_AGGT_Wid (float);
float VR_AGGT_Dual (float);
game::Str VR_AGGT_Name (float);
game::Str VR_AGGT_StateName (float);
game::Ent VR_AGGT_Target (game::Ent);
float VR_AGGT_Wanted ();
void VR_AGGT_GroupEnd ();
float VR_AGGT_Next ();
float VR_AGGT_InState (game::Ent, game::Ent);
void VR_AGGT_StepIn (game::Ent, game::Ent, game::Ent);
void VR_AGGT_Run ();
void VR_AGGT_Dual68 ();
void VR_AGGT_Saw69 ();
game::Str VR_AGGT_Name69 (float);
void VR_AGGT_Hold69 ();
void VR_AGGT_Frame (float);
game::Str VR_AGIT_Name (float);
glm::vec3 VR_AGIT_Side ();
void VR_AGIT_HandTo (glm::vec3, float);
float VR_AGIT_Swing (game::Ent, game::Ent, float, float);
float VR_AGIT_Press (game::Ent, game::Ent, float, float);
void VR_AGIT_HeadCheck (game::Ent, game::Ent);
void VR_AGIT_FindWall (game::Ent);
game::Str VR_AGIT_LedgeName (float);
void VR_AGIT_Ledge ();
void VR_AGIT_Frame ();
game::Str VR_AGLOD_Name (float);
game::Ent VR_AGLOD_Grunt (game::Ent);
float VR_AGLOD_State (game::Ent);
void VR_AGLOD_Tally ();
void VR_AGLOD_Frame (float);
void VR_AGLOD_WakeFrame ();
void VR_AGLOD_PackEnd ();
glm::vec3 VR_AGLOD_PackAt (float);
void VR_AGLOD_PackFrame ();
void VR_AGLOD_CensusFrame ();
float VR_AGDD_Method (float);
float VR_AGDD_Kind (float);
float VR_AGDD_Wid (float);
void VR_AGDD_One (game::Ent, game::Ent);
void VR_AGDD_Watch (game::Ent);
void VR_AGDD_Phase (game::Str, float);
void VR_AGDD_Knock (game::Ent, float);
void VR_AGDD_Frame ();
float VR_AGSN_Dist (float);
float VR_AGSN_Combat (float);
void VR_AGSN_Frame ();
game::Str VR_AGDT_MName (float);
float VR_AGDT_Point (float);
game::Str VR_AGDT_PullName (float);
float VR_AGDT_Next ();
void VR_AGDT_TryEnd (game::Ent, game::Ent);
void VR_AGDT_Down ();
float VR_AGWS_Wid (float);
game::Str VR_AGWS_SName (float);
void VR_AGWS_Fire (glm::vec3, glm::vec3);
void VR_AGWS_Frame ();
void VR_AGDT_Frame (float);
float VR_AGRW_Cases ();
game::Str VR_AGRW_Name (float);
void VR_AGRW_Frame ();
float VR_AGRF_Firing ();
float VR_AGRF_Count ();
float VR_AGRF_C_ ();
float VR_AGRF_Gun (float);
float VR_AGRF_Pose (float);
float VR_AGRF_Round (float);
float VR_AGRF_Wid (float);
float VR_AGRF_Kind (float);
float VR_AGRF_Fires (float);
game::Str VR_AGRF_PoseName (float);
game::Str VR_AGRF_Name (float);
void VR_AGRF_Clear (float);
void VR_AGRF_Add (float, float);
float VR_AGRF_Total (float);
float VR_AGRF_Quantile (float, float);
float VR_AGRF_FaceAngle (game::Ent, game::Ent);
void VR_AGRF_Summary ();
void VR_AGRF_Frame ();
float VR_AGRG_Wid (float);
game::Str VR_AGRG_CaseName (float);
void VR_AGRG_Frame ();
float VR_AGAIM_Wid (float);
void VR_AGAIM_Frame ();
game::Str VR_AGL_PhaseName (float);
glm::vec3 VR_AGL_Way (float);
void VR_AGL_Step (game::Ent self);
void VR_AGL_Spawn ();
void VR_AGL_Frame ();
float VR_AGX_Wid (float);
game::Str VR_AGX_CaseName (float);
game::Str VR_AGX_PartName (float);
float VR_AGX_Blocked ();
void VR_AGX_Box (float, float, float, float);
float VR_AGX_InFlight (game::Ent);
void VR_AGX_End ();
void VR_AGX_Frame ();
void VR_AGAIT_Setup (float);
void VR_AGAIT_Defaults ();
void VR_AGAIT_Table (game::Ent self);
void VR_AGAIT_Begin ();
void VR_AGAIT_Frame ();
void VR_AGLT_Frame ();
void VR_AGAM_Print (game::Str);
void VR_AGAM_Check (game::Str, float);
float VR_AGAM_Code (float);
float VR_AGAM_SpawnOk (game::Ent, float);
void VR_AGAM_Expected (game::Ent);
game::Ent VR_AGAM_Backpack ();
void VR_AGAM_ClearBackpacks ();
void VR_AGAM_Begin ();
void VR_AGAM_Frame ();
float VR_AGPC_Want (float);
float VR_AGPC_Code (float);
game::Str VR_AGPC_Name (float);
float VR_AGPC_Class (float, float);
glm::vec3 VR_AGPC_Rp (float, float);
game::Str VR_AGPC_KeyCmd (float, glm::vec3);
float VR_AGPC_PistolAim (float);
void VR_AGPC_Frame ();
float VR_AGSH_Wid (float);
game::Str VR_AGSH_Name (float);
void VR_AGSH_CheckKeys (game::Ent, float);
void VR_AGSH_Hold (game::Ent, float);
void VR_AGSH_Frame ();
float VR_AGMZ_Case (float);
glm::vec3 VR_AGMZ_Fire (game::Ent, game::Ent);
float VR_AGMZ_Barrel (game::Ent, glm::vec3);
void VR_AGMZ_Frame ();
float VR_AGSC_Wid (float);
float VR_AGSC_Dist (game::Ent, game::Ent);
void VR_AGSC_Frame ();
float VR_AGMR_Wid (float);
float VR_AGMR_Flags (float);
game::Str VR_AGMR_Name (float);
game::Str VR_AGMR_Kind (float);
float VR_AGMR_Dist (game::Ent, game::Ent);
game::Ent VR_AGMR_Spawn (float, float, float, float);
void VR_AGMR_PlaceYou (game::Ent, game::Ent, float);
void VR_AGMR_Watch (game::Ent, game::Ent);
void VR_AGMR_Frame ();
void VR_AGGD_End (float);
void VR_AGGD_Frame ();
float VR_AGAP_Set (float);
float VR_AGAP_Key (float, float, float);
void VR_AGAP_End ();
void VR_AGAP_Fail (game::Str);
void VR_AGAP_Frame ();
} // namespace qc
