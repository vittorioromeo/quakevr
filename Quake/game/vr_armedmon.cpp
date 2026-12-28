// vr_armedmon.cpp -- the game code of QuakeC's vr_armedmon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr_armedkinds.h"
#include "vr/tunables/vr_tunables_agrunt.hpp"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_armedmon.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_consts.h"
#include "vr_agpose_shared.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AM_AfterLoad = 19850;
constexpr int VR_AM_Row = 19851;
constexpr int VR_AM_Resolve = 19852;
constexpr int VR_AM_PoseKind = 19853;
constexpr int VR_AM_KnightBody = 19854;
constexpr int VR_AM_HasSpell = 19855;
constexpr int VR_AM_Hand = 19856;
constexpr int VR_AM_GunRear = 19857;
constexpr int VR_AM_GunMuzzle = 19858;
constexpr int VR_AM_GunUp = 19859;
constexpr int VR_AM_Fit = 19860;
constexpr int VR_AM_Anim = 19861;
constexpr int VR_AM_RunStep = 19862;
constexpr int VR_AM_StandFrame = 19863;
constexpr int VR_AM_Holds = 19864;
constexpr int VR_AM_Takes = 19865;
constexpr int VR_AM_Pain = 19866;
constexpr int SUB_Null = 879;
constexpr int monster_enforcer = 5228;
constexpr int hknight_magicc1 = 5420;
constexpr int monster_hell_knight = 5501;
constexpr int monster_knight = 5604;
constexpr int monster_ogre = 5753;
constexpr int monster_army = 6104;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm crossbow_knight {71265}; // "Crossbow Knight"
constexpr game::StrImm death_guard {71223}; // "Death Guard"
constexpr game::StrImm death_knight {66881}; // "Death Knight"
constexpr game::StrImm enforcer {66879}; // "Enforcer"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm grunt {66907}; // "Grunt"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm knight {66880}; // "Knight"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_vr_dcrossbow {71266}; // "monster_vr_dcrossbow"
constexpr game::StrImm monster_vr_dguard {71224}; // "monster_vr_dguard"
constexpr game::StrImm monster_vr_enforcer {57106}; // "monster_vr_enforcer"
constexpr game::StrImm monster_vr_grunt {56874}; // "monster_vr_grunt"
constexpr game::StrImm monster_vr_hknight {57108}; // "monster_vr_hknight"
constexpr game::StrImm monster_vr_knight {57107}; // "monster_vr_knight"
constexpr game::StrImm progs_h_dcrossbow_mdl {68892}; // "progs/h_dcrossbow.mdl"
constexpr game::StrImm progs_h_dguard_mdl {68952}; // "progs/h_dguard.mdl"
constexpr game::StrImm progs_vrdcrossbow_mdl {57923}; // "progs/vrdcrossbow.mdl"
constexpr game::StrImm progs_vrdguard_mdl {57912}; // "progs/vrdguard.mdl"
constexpr game::StrImm progs_vrenforcer_mdl {57901}; // "progs/vrenforcer.mdl"
constexpr game::StrImm progs_vrgrunt_mdl {57967}; // "progs/vrgrunt.mdl"
constexpr game::StrImm progs_vrhknight_mdl {57945}; // "progs/vrhknight.mdl"
constexpr game::StrImm progs_vrknight_mdl {57934}; // "progs/vrknight.mdl"
constexpr game::StrImm soldier_pain1_wav {55584}; // "soldier/pain1.wav"
constexpr game::StrImm soldier_pain2_wav {55585}; // "soldier/pain2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;

// Row `k` is one of AD's knights' (the knight's without AD's data).
[[nodiscard]] bool adKnight (float k)
{
	return k == qk::VR_AM_DGUARD || k == qk::VR_AM_DCROSSBOW;
}
} // namespace

namespace qc
{


// vr_armedmon.qc:93
void VR_AM_AfterLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_AfterLoad);
	G->vr_am_filled = 0.0f;
}

// The grunt's rest arms (its row's: its shoulders, arm, rest grips): VR_AM_Row's grunt, and vr_agpose_rigbase's
// reference (VR_AM_RigBase: every kind's derived from these, carried onto its rig).
void VR_AM_GruntArms ()
{
	QCPP_VM ();
	G->vr_am_sh_r = glm::vec3 (-0.300000012f, -9.39999962f, 15.1999998f);
	G->vr_am_sh_l = glm::vec3 (0.899999976f, 9.0f, 15.1999998f);
	// (its right arm, shoulder to wrist: upper arm 8.2, forearm 7.0)
	G->vr_am_arm = 15.1999998f;
	G->vr_am_grip_r = glm::vec3 (5.69999981f, -3.5999999f, 4.80000019f);
	G->vr_am_grip_l = glm::vec3 (11.8000002f, 5.5f, 1.89999998f);
}

// vr_agpose_rigbase 1 (rigauto3, vr_agrigbase.cpp): kind `k`'s row (filled) given the base pose's arms its rig
// derives: its shoulders and arms the rig's, its rest grips the grunt's carried to them (shoulder-anchored, a share of
// each arm's reach, its chest's forward clearance), its fit (VR_AM_Fit) the same map. Off, or no rig: as filled.
void VR_AM_RigBase (float k)
{
	QCPP_VM ();
	if (VR_QC_AgRigBaseOn () == 0.0f)
	{
		return;
	}
	const glm::vec3 shR = G->vr_am_sh_r, shL = G->vr_am_sh_l, gripR = G->vr_am_grip_r, gripL = G->vr_am_grip_l;
	const float arm = G->vr_am_arm;
	VR_AM_GruntArms ();
	float io[19];
	const glm::vec3 ref[4] = {G->vr_am_sh_r, G->vr_am_sh_l, G->vr_am_grip_r, G->vr_am_grip_l};
	for (int i = 0; i < 3; i++)
	{
		io[i] = ref[0][i];
		io[3 + i] = ref[1][i];
		io[7 + i] = ref[2][i];
		io[10 + i] = ref[3][i];
	}
	io[6] = G->vr_am_arm;
	game::Str grunt = qstr::progs_vrgrunt_mdl;
	if (!VR_QC_AgRigBase (k, PR_GetString (qcpp_i (G->vr_am_model)), PR_GetString (qcpp_i (grunt)), io))
	{
		G->vr_am_sh_r = shR;
		G->vr_am_sh_l = shL;
		G->vr_am_grip_r = gripR;
		G->vr_am_grip_l = gripL;
		G->vr_am_arm = arm;
		return;
	}
	G->vr_am_sh_r = glm::vec3 (io[0], io[1], io[2]);
	G->vr_am_sh_l = glm::vec3 (io[3], io[4], io[5]);
	G->vr_am_arm = io[6];
	G->vr_am_grip_r = glm::vec3 (io[7], io[8], io[9]);
	G->vr_am_grip_l = glm::vec3 (io[10], io[11], io[12]);
	G->vr_am_fit_scale = glm::vec3 (io[13], io[14], io[15]);
	G->vr_am_fit_shift = glm::vec3 (io[16], io[17], io[18]);
}

// The ogre's row (ogrearmed; docs/vr-port/ARMED_MONSTERS.md, "The ogre"). Its model (make_vrgrunt.py, ogre_stand.py) is
// id's without the chainsaw and the launcher, its stand squared to its front: its rest numbers are of that stand.
void VR_AM_OgreRow ()
{
	QCPP_VM ();
	G->vr_am_name = game::Str::engine ("Ogre");
	G->vr_am_spawnname = game::Str::engine ("monster_vr_ogre");
	G->vr_am_classname = game::Str::engine ("monster_ogre");
	G->vr_am_model = game::Str::engine ("progs/vrogre.mdl");
	G->vr_am_spawn = game::Fn (fnum::monster_ogre);
	G->vr_am_hand = glm::vec3 (371.0f, 375.0f, 381.0f);
	G->vr_am_gun_rear = glm::vec3 (451.0f, 456.0f, 0.0f); // (the saw's vertices, still in the mesh, undrawn)
	G->vr_am_gun_muzzle = glm::vec3 (418.0f, 430.0f, 0.0f);
	G->vr_am_gun_roll = glm::vec3 (445.0f, 447.0f, 0.0f);
	G->vr_am_f_stand = 0.0f; // stand1..9
	G->vr_am_n_stand = 9.0f;
	G->vr_am_f_run = 25.0f; // run1..8, id's steps
	constexpr float steps[8] = {9.0f, 12.0f, 8.0f, 22.0f, 16.0f, 4.0f, 13.0f, 24.0f};
	for (int i = 0; i < 8; i++)
	{
		G->vr_am_rund[i] = steps[i];
	}
	G->vr_am_f_atk = 0.0f; // (its stand, its posed arms aim)
	G->vr_am_atk_stand = 1.0f;
	G->vr_am_f_shove = 35.0f; // swing3..8: its step in under a gun's butt
	G->vr_am_f_reload = 0.0f;
	G->vr_am_n_reload = 9.0f;
	G->vr_am_f_take = 53.0f; // smash7..11: bent over its blow, its hands low
	G->vr_am_n_take = 5.0f;
	G->vr_am_pain1 = game::Str::engine ("ogre/ogpain1.wav");
	G->vr_am_pain2 = game::Str::engine ("ogre/ogpain1.wav");
	G->vr_am_loot_aid = armed::aidRockets; // (id's two rockets)
	G->vr_am_loot_n = 2.0f;
	G->vr_am_classes = qk::VR_AM_CLASSES_ALL;
	G->vr_am_takes_ranged = 1.0f;
	G->vr_am_back_lo = glm::vec3 (343.0f, 148.0f, 0.0f);
	G->vr_am_back_hi = glm::vec3 (134.0f, 338.0f, 0.0f);
	G->vr_am_anchor = 176.0f;
	G->vr_am_anchor_at = glm::vec3 (12.3f, -0.1f, 20.8f);
	G->vr_am_sh_r = glm::vec3 (6.4f, -11.9f, 24.5f);
	G->vr_am_sh_l = glm::vec3 (3.2f, 12.2f, 23.1f);
	G->vr_am_arm = 28.0f; // (upper arm 13.6, forearm 16.5)
	G->vr_am_eye = glm::vec3 (17.5f, -0.3f, 33.5f);
	// (the grunt's places on its bigger body: its arms' reach, its shoulders' width, clear of its belly)
	G->vr_am_fit_scale = glm::vec3 (1.7f, 1.35f, 1.65f);
	G->vr_am_fit_shift = glm::vec3 (5.5f, 0.4f, -1.5f);
	G->vr_am_grip_r = glm::vec3 (17.0f, -10.0f, 5.0f); // (a gun carried across its belly in both hands)
	G->vr_am_grip_l = glm::vec3 (26.0f, 5.0f, 2.0f);
	G->vr_am_gun_fw = glm::vec3 (0.76f, 0.56f, -0.33f);
	G->vr_am_range = 1.0f;
	G->vr_am_range_threat = 1.3f;
}

// (VR_AM_Row's: on its every return, its row given its rig's base: VR_AM_RigBase)
struct VR_AM_RigBaseAfter
{
	float k;
	~VR_AM_RigBaseAfter ()
	{
		VR_AM_RigBase (k);
	}
};

// vr_armedmon.qc:98
void VR_AM_Row (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Row);
	// if((k == VR_AM_DGUARD || k == VR_AM_DCROSSBOW) && !cvar_hget(cvarh_vr_ad_mounted))
	if (adKnight (k) && !qbi::cvar_hget (G->cvarh_vr_ad_mounted))
	{
		// (AD's armed knights without AD's data: the knight; VR_AM_Resolve)
		k = qk::VR_AM_KNIGHT;
	}
	// (rigauto3: filled with vr_agpose_rigbase's generation, 1 at first: a change of it fills the row again)
	if ((G->vr_am_filled == VR_QC_AgRigBaseGen ()) && (k == G->vr_am_kind))
	{
		return;
	}
	G->vr_am_filled = VR_QC_AgRigBaseGen ();
	G->vr_am_kind = k;
	const VR_AM_RigBaseAfter rigBase {k}; // (rigauto3)
	G->vr_am_spell = game::Fn (fnum::SUB_Null);
	if (k == armed::ogre)
	{
		VR_AM_OgreRow ();
		return;
	}
	// if(k == VR_AM_DGUARD || k == VR_AM_DCROSSBOW)
	if (adKnight (k))
	{
		G->vr_am_classname = qstr::monster_knight;
		G->vr_am_spawn = game::Fn (fnum::monster_knight);
		// stand1..9 (AD's stand)
		G->vr_am_f_stand = 0.0f;
		G->vr_am_n_stand = 9.0f;
		// runb1..8 (AD's run1..6, blended)
		G->vr_am_f_run = 9.0f;
		G->vr_am_rund[0] = 16.0f;
		G->vr_am_rund[1] = 20.0f;
		G->vr_am_rund[2] = 13.0f;
		G->vr_am_rund[3] = 7.0f;
		G->vr_am_rund[4] = 16.0f;
		G->vr_am_rund[5] = 20.0f;
		G->vr_am_rund[6] = 14.0f;
		G->vr_am_rund[7] = 6.0f;
		G->vr_am_f_atk = 0.0f;
		G->vr_am_atk_stand = 1.0f;
		// attackb1..6 (AD's slice)
		G->vr_am_f_shove = 42.0f;
		G->vr_am_f_reload = 0.0f;
		G->vr_am_n_reload = 9.0f;
		// kneel1..5 (AD's forward death's first frames: a stoop, the hand 11-15 units over the floor)
		G->vr_am_f_take = 66.0f;
		G->vr_am_n_take = 5.0f;
		G->vr_am_pain1 = qstr::knight_khurt_wav;
		G->vr_am_pain2 = qstr::knight_khurt_wav;
		G->vr_am_loot_aid = qk::AID_SHELLS;
		G->vr_am_loot_n = 5.0f;
		G->vr_am_classes = qk::VR_AM_CLASSES_ALL;
		G->vr_am_takes_ranged = qk::VR_AM_TAKES_KNIGHTS;
		// (the back at the belt, x -3.7, z 7)
		G->vr_am_back_lo = glm::vec3 (133.0f, 300.0f, 0.0f);
		// (... at the shoulder blades, x -2.4, z 17)
		G->vr_am_back_hi = glm::vec3 (284.0f, 179.0f, 0.0f);
		G->vr_am_anchor = 51.0f;
		G->vr_am_range = 1.0f;
		G->vr_am_range_threat = 1.20000005f;
		if (k == qk::VR_AM_DGUARD)
		{
			G->vr_am_name = qstr::death_guard;
			G->vr_am_spawnname = qstr::monster_vr_dguard;
			G->vr_am_model = qstr::progs_vrdguard_mdl;
			G->vr_am_hand = glm::vec3 (511.0f, 519.0f, 521.0f);
			G->vr_am_gun_rear = glm::vec3 (566.0f, 571.0f, 0.0f);
			G->vr_am_gun_muzzle = glm::vec3 (554.0f, 565.0f, 0.0f);
			G->vr_am_gun_roll = glm::vec3 (575.0f, 578.0f, 0.0f);
			G->vr_am_anchor_at = glm::vec3 (8.39999962f, -0.800000012f, 16.8999996f);
			G->vr_am_sh_r = glm::vec3 (3.5f, -9.0f, 17.5f);
			G->vr_am_sh_l = glm::vec3 (3.5f, 8.5f, 17.0f);
			G->vr_am_arm = 17.6000004f;
			// (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
			G->vr_am_eye = glm::vec3 (6.30000019f, -0.100000001f, 23.5f);
			G->vr_am_fit_scale = glm::vec3 (1.0f, 0.949999988f, 1.0f);
			G->vr_am_fit_shift = glm::vec3 (3.20000005f, -0.0599999987f, 2.04999995f);
			G->vr_am_grip_r = glm::vec3 (9.39999962f, -12.5f, 0.100000001f);
			G->vr_am_grip_l = glm::vec3 (6.30000019f, 12.5f, 1.20000005f);
			G->vr_am_gun_fw = glm::vec3 (0.698000014f, -0.131999999f, 0.703999996f);
			return;
		}
		G->vr_am_name = qstr::crossbow_knight;
		G->vr_am_spawnname = qstr::monster_vr_dcrossbow;
		G->vr_am_model = qstr::progs_vrdcrossbow_mdl;
		G->vr_am_hand = glm::vec3 (494.0f, 495.0f, 502.0f);
		G->vr_am_gun_rear = glm::vec3 (1008.0f, 1068.0f, 0.0f);
		G->vr_am_gun_muzzle = glm::vec3 (917.0f, 817.0f, 0.0f);
		G->vr_am_gun_roll = glm::vec3 (924.0f, 1007.0f, 0.0f);
		// (xbowneutral: his body squared by his waist, his stand's head forward and his arms kept, vr_monstermods.cpp: the
		// chest's anchor turned with it (was '7.4 0.8 16.6'), the shoulders moved with their clavicles' pivots (were
		// '2.5 -7.4 17.2' and '2.5 10.1 16.7'), the eyes on his head bone as it now is (was '6 3.3 23.1'))
		// vr_am_anchor_at = '7.3 -1.4 16.6';
		G->vr_am_anchor_at = glm::vec3 (7.30000019f, -1.39999998f, 16.6000004f);
		// vr_am_sh_r = '2.1 -8.1 17.2';
		G->vr_am_sh_r = glm::vec3 (2.0999999f, -8.10000038f, 17.2000008f);
		// vr_am_sh_l = '3.4 9.2 16.7';
		G->vr_am_sh_l = glm::vec3 (3.4000001f, 9.19999981f, 16.7000008f);
		// (rigauto1: his rig's arm is 17.0, shoulder to wrist (AD's mesh forearm 7.9, the rig's 11.1); the arms' IK uses the
		// rig's. This is the procedural base pose's (its gun's reach clamp, the dazzle's scale): left at 13.5, as his
		// keys are tuned on it; 17.0 would move every crossbow knight pose. archive/ROUND26.md "rigauto1".)
		G->vr_am_arm = 13.5f;
		// vr_am_eye = '6.7 1.1 23.1'; // (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
		G->vr_am_eye = glm::vec3 (6.69999981f, 1.10000002f, 23.1000004f);
		G->vr_am_fit_scale = glm::vec3 (1.0f, 0.949999988f, 1.0f);
		G->vr_am_fit_shift = glm::vec3 (2.20000005f, 1.53999996f, 1.75f);
		// (the death guard's, moved: his own rest hold was the crossbow's, '7.1 -7.8 6.2')
		G->vr_am_grip_r = glm::vec3 (8.39999962f, -10.8999996f, -0.200000003f);
		G->vr_am_grip_l = glm::vec3 (11.1000004f, 1.5f, 3.0f);
		// (the death guard's sword's: his crossbow's '0.452 0.686 -0.57')
		G->vr_am_gun_fw = glm::vec3 (0.698000014f, -0.131999999f, 0.703999996f);
		return;
	}
	if (k == qk::VR_AM_DKNIGHT)
	{
		G->vr_am_name = qstr::death_knight;
		G->vr_am_spawnname = qstr::monster_vr_hknight;
		G->vr_am_classname = qstr::monster_hell_knight;
		G->vr_am_model = qstr::progs_vrhknight_mdl;
		G->vr_am_spawn = game::Fn (fnum::monster_hell_knight);
		G->vr_am_hand = glm::vec3 (79.0f, 67.0f, 75.0f);
		G->vr_am_gun_rear = glm::vec3 (55.0f, 56.0f, 0.0f);
		G->vr_am_gun_muzzle = glm::vec3 (46.0f, 45.0f, 0.0f);
		G->vr_am_gun_roll = glm::vec3 (351.0f, 342.0f, 0.0f);
		// stand1..9
		G->vr_am_f_stand = 0.0f;
		G->vr_am_n_stand = 9.0f;
		// run1..8
		G->vr_am_f_run = 29.0f;
		G->vr_am_rund[0] = 20.0f;
		G->vr_am_rund[1] = 25.0f;
		G->vr_am_rund[2] = 18.0f;
		G->vr_am_rund[3] = 16.0f;
		G->vr_am_rund[4] = 14.0f;
		G->vr_am_rund[5] = 25.0f;
		G->vr_am_rund[6] = 21.0f;
		G->vr_am_rund[7] = 13.0f;
		// (no aiming frames: its stand, its posed arms aim; the grunt's shot timing)
		G->vr_am_f_atk = 0.0f;
		G->vr_am_atk_stand = 1.0f;
		// slice1..6 (a gun's butt: his slash's lunge under his posed arms)
		G->vr_am_f_shove = 112.0f;
		// (no reloads: its stand)
		G->vr_am_f_reload = 0.0f;
		G->vr_am_n_reload = 9.0f;
		// death2..6: down on his knees (no kneel of his own: his top 36, 31, 26, 22, 20 units; his
		G->vr_am_f_take = 43.0f;
		// hand 12 units over the floor at the last)
		G->vr_am_n_take = 5.0f;
		G->vr_am_pain1 = qstr::hknight_pain1_wav;
		G->vr_am_pain2 = qstr::hknight_pain1_wav;
		G->vr_am_loot_aid = qk::AID_SHELLS;
		// (a grunt's: its worn pack's when its gun's spare rounds are spent)
		G->vr_am_loot_n = 5.0f;
		G->vr_am_classes = qk::VR_AM_CLASSES_ALL;
		// (the knights' setting, Ranged Knights: 0, a blade)
		G->vr_am_takes_ranged = qk::VR_AM_TAKES_KNIGHTS;
		// (his back at the belt, x -5.3, z 11.8)
		G->vr_am_back_lo = glm::vec3 (105.0f, 106.0f, 0.0f);
		// (... at the shoulder blades, x -4, z 20)
		G->vr_am_back_hi = glm::vec3 (327.0f, 330.0f, 0.0f);
		G->vr_am_anchor = 74.0f;
		G->vr_am_anchor_at = glm::vec3 (9.0f, -0.400000006f, 20.6000004f);
		G->vr_am_sh_r = glm::vec3 (0.5f, -13.5f, 24.0f);
		G->vr_am_sh_l = glm::vec3 (0.5f, 13.0f, 24.0f);
		G->vr_am_arm = 16.3999996f;
		// (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
		G->vr_am_eye = glm::vec3 (4.19999981f, 0.0f, 29.1000004f);
		G->vr_am_fit_scale = glm::vec3 (1.0f, 1.44000006f, 1.0f);
		G->vr_am_fit_shift = glm::vec3 (0.200000003f, 0.0399999991f, 8.80000019f);
		G->vr_am_grip_r = glm::vec3 (6.30000019f, -20.2999992f, 9.30000019f);
		G->vr_am_grip_l = glm::vec3 (6.19999981f, 14.8000002f, 8.0f);
		G->vr_am_gun_fw = glm::vec3 (0.674000025f, -0.375999987f, 0.635999978f);
		// (he holds his ground by VR_AM_Stand)
		G->vr_am_range = 1.0f;
		G->vr_am_range_threat = 1.29999995f;
		G->vr_am_spell = game::Fn (fnum::hknight_magicc1);
		return;
	}
	if (k == qk::VR_AM_KNIGHT)
	{
		G->vr_am_name = qstr::knight;
		G->vr_am_spawnname = qstr::monster_vr_knight;
		G->vr_am_classname = qstr::monster_knight;
		G->vr_am_model = qstr::progs_vrknight_mdl;
		G->vr_am_spawn = game::Fn (fnum::monster_knight);
		G->vr_am_hand = glm::vec3 (106.0f, 110.0f, 114.0f);
		G->vr_am_gun_rear = glm::vec3 (568.0f, 571.0f, 0.0f);
		G->vr_am_gun_muzzle = glm::vec3 (561.0f, 564.0f, 0.0f);
		G->vr_am_gun_roll = glm::vec3 (537.0f, 594.0f, 0.0f);
		// stand1..9
		G->vr_am_f_stand = 0.0f;
		G->vr_am_n_stand = 9.0f;
		// runb1..8
		G->vr_am_f_run = 9.0f;
		G->vr_am_rund[0] = 16.0f;
		G->vr_am_rund[1] = 20.0f;
		G->vr_am_rund[2] = 13.0f;
		G->vr_am_rund[3] = 7.0f;
		G->vr_am_rund[4] = 16.0f;
		G->vr_am_rund[5] = 20.0f;
		G->vr_am_rund[6] = 14.0f;
		G->vr_am_rund[7] = 6.0f;
		// (no aiming frames: its stand, its posed arms aim; the grunt's shot timing)
		G->vr_am_f_atk = 0.0f;
		G->vr_am_atk_stand = 1.0f;
		// attackb1..6 (a gun's butt: his slash's lunge under his posed arms)
		G->vr_am_f_shove = 42.0f;
		// (no reloads: its stand)
		G->vr_am_f_reload = 0.0f;
		G->vr_am_n_reload = 9.0f;
		// kneel1..5: down on a knee
		G->vr_am_f_take = 66.0f;
		G->vr_am_n_take = 5.0f;
		G->vr_am_pain1 = qstr::knight_khurt_wav;
		G->vr_am_pain2 = qstr::knight_khurt_wav;
		G->vr_am_loot_aid = qk::AID_SHELLS;
		// (a grunt's: its worn pack's when its gun's spare rounds are spent)
		G->vr_am_loot_n = 5.0f;
		G->vr_am_classes = qk::VR_AM_CLASSES_ALL;
		// (0, the game's: a knight's a blade; Ranged Knights: 1)
		G->vr_am_takes_ranged = qk::VR_AM_TAKES_KNIGHTS;
		// (his back at the belt, x -2, z 1.9)
		G->vr_am_back_lo = glm::vec3 (145.0f, 172.0f, 0.0f);
		// (... at the shoulder blades, x -1.4, z 13.5)
		G->vr_am_back_hi = glm::vec3 (180.0f, 320.0f, 0.0f);
		G->vr_am_anchor = 224.0f;
		G->vr_am_anchor_at = glm::vec3 (7.30000019f, 2.0f, 15.6000004f);
		G->vr_am_sh_r = glm::vec3 (4.0f, -8.5f, 13.0f);
		G->vr_am_sh_l = glm::vec3 (3.0f, 11.0f, 13.0f);
		G->vr_am_arm = 16.7000008f;
		// (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
		G->vr_am_eye = glm::vec3 (5.4000001f, 1.79999995f, 21.5f);
		G->vr_am_fit_scale = glm::vec3 (1.0f, 1.05999994f, 1.0f);
		G->vr_am_fit_shift = glm::vec3 (3.20000005f, 1.46000004f, -2.20000005f);
		G->vr_am_grip_r = glm::vec3 (12.0f, -6.69999981f, 1.10000002f);
		G->vr_am_grip_l = glm::vec3 (-2.4000001f, 14.6000004f, -1.10000002f);
		G->vr_am_gun_fw = glm::vec3 (0.497000009f, 0.27700001f, 0.823000014f);
		G->vr_am_range = 1.0f;
		G->vr_am_range_threat = 1.20000005f;
		return;
	}
	if (k == qk::VR_AM_ENFORCER)
	{
		G->vr_am_name = qstr::enforcer;
		G->vr_am_spawnname = qstr::monster_vr_enforcer;
		G->vr_am_classname = qstr::monster_enforcer;
		G->vr_am_model = qstr::progs_vrenforcer_mdl;
		G->vr_am_spawn = game::Fn (fnum::monster_enforcer);
		G->vr_am_hand = glm::vec3 (41.0f, 364.0f, 365.0f);
		G->vr_am_gun_rear = glm::vec3 (425.0f, 420.0f, 0.0f);
		G->vr_am_gun_muzzle = glm::vec3 (407.0f, 100.0f, 0.0f);
		G->vr_am_gun_roll = glm::vec3 (409.0f, 412.0f, 0.0f);
		G->vr_am_f_stand = 0.0f;
		G->vr_am_n_stand = 7.0f;
		// run1..8
		G->vr_am_f_run = 23.0f;
		G->vr_am_rund[0] = 18.0f;
		G->vr_am_rund[1] = 14.0f;
		G->vr_am_rund[2] = 7.0f;
		G->vr_am_rund[3] = 12.0f;
		G->vr_am_rund[4] = 14.0f;
		G->vr_am_rund[5] = 14.0f;
		G->vr_am_rund[6] = 7.0f;
		G->vr_am_rund[7] = 11.0f;
		// attack2..10 (its shot in attack6, as id's)
		G->vr_am_f_atk = 32.0f;
		// (vr_agrunt_atk_stand: its stand frames under its posed arms as it fires)
		G->vr_am_atk_stand = 1.0f;
		// shove1..6
		G->vr_am_f_shove = 102.0f;
		// (no load frames: its stand)
		G->vr_am_f_reload = 0.0f;
		G->vr_am_n_reload = 7.0f;
		// paind3..7: down on a knee (its top 34, 34, 30, 22, 18 units; its hand 6 units over the floor)
		G->vr_am_f_take = 85.0f;
		G->vr_am_n_take = 5.0f;
		G->vr_am_pain1 = qstr::enforcer_pain1_wav;
		G->vr_am_pain2 = qstr::enforcer_pain2_wav;
		G->vr_am_loot_aid = qk::AID_CELLS;
		G->vr_am_loot_n = 5.0f;
		G->vr_am_classes = qk::VR_AM_CLASSES_ALL;
		G->vr_am_takes_ranged = 1.0f;
		// (enftank: its closed back, drawn since its pack was cut out (enfpack); the old pair, 328 332 / 343 351, were
		// the cut pack's own vertices, still in the model but drawn by nothing)
		// vr_am_back_lo = '62 76 0';  // (its back at the belt, x -11.4, z 9.3, standing)
		G->vr_am_back_lo = glm::vec3 (62.0f, 76.0f, 0.0f);
		// vr_am_back_hi = '36 82 0';  // (... at the shoulder blades, x -10.2, z 24.8)
		G->vr_am_back_hi = glm::vec3 (36.0f, 82.0f, 0.0f);
		G->vr_am_anchor = 322.0f;
		G->vr_am_anchor_at = glm::vec3 (-9.89999962f, -1.60000002f, 21.8999996f);
		G->vr_am_sh_r = glm::vec3 (-5.5f, -12.5f, 21.0f);
		G->vr_am_sh_l = glm::vec3 (-5.5f, 11.5f, 21.0f);
		G->vr_am_arm = 15.0f;
		// (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
		G->vr_am_eye = glm::vec3 (-4.0999999f, -1.20000005f, 28.3999996f);
		G->vr_am_fit_scale = glm::vec3 (0.850000024f, 1.29999995f, 0.899999976f);
		G->vr_am_fit_shift = glm::vec3 (-5.75f, 0.0f, 7.30000019f);
		G->vr_am_grip_r = glm::vec3 (3.29999995f, -5.5f, 11.0f);
		G->vr_am_grip_l = glm::vec3 (8.69999981f, 11.6000004f, 13.3999996f);
		G->vr_am_gun_fw = glm::vec3 (0.0f, 0.984000027f, 0.180000007f);
		// (armoured, it holds its ground more than a grunt)
		G->vr_am_range = 0.850000024f;
		G->vr_am_range_threat = 1.29999995f;
		return;
	}
	G->vr_am_kind = qk::VR_AM_GRUNT;
	G->vr_am_name = qstr::grunt;
	G->vr_am_spawnname = qstr::monster_vr_grunt;
	G->vr_am_classname = qstr::monster_army;
	G->vr_am_model = qstr::progs_vrgrunt_mdl;
	G->vr_am_spawn = game::Fn (fnum::monster_army);
	G->vr_am_hand = glm::vec3 (32.0f, 26.0f, 31.0f);
	G->vr_am_gun_rear = glm::vec3 (497.0f, 545.0f, 0.0f);
	G->vr_am_gun_muzzle = glm::vec3 (498.0f, 514.0f, 0.0f);
	G->vr_am_gun_roll = glm::vec3 (529.0f, 496.0f, 0.0f);
	G->vr_am_f_stand = 0.0f;
	G->vr_am_n_stand = 8.0f;
	// run1..8
	G->vr_am_f_run = 73.0f;
	G->vr_am_rund[0] = 11.0f;
	G->vr_am_rund[1] = 15.0f;
	G->vr_am_rund[2] = 10.0f;
	G->vr_am_rund[3] = 10.0f;
	G->vr_am_rund[4] = 8.0f;
	G->vr_am_rund[5] = 15.0f;
	G->vr_am_rund[6] = 10.0f;
	G->vr_am_rund[7] = 8.0f;
	// shoot1..9
	G->vr_am_f_atk = 81.0f;
	G->vr_am_atk_stand = 0.0f;
	// shove1..6
	G->vr_am_f_shove = 114.0f;
	// load1..11 (unused by id's)
	G->vr_am_f_reload = 29.0f;
	G->vr_am_n_reload = 11.0f;
	// painb1..6: down on a knee, bent over (its top 28, 22, 18, 17, 10, 2 units; its hand 9 units over
	G->vr_am_f_take = 46.0f;
	// the floor. painc4..7, a crouch to 15 units, its hand 18 over it, was too shallow: note 2026-10-24 01:15:28)
	G->vr_am_n_take = 6.0f;
	G->vr_am_pain1 = qstr::soldier_pain1_wav;
	G->vr_am_pain2 = qstr::soldier_pain2_wav;
	G->vr_am_loot_aid = qk::AID_SHELLS;
	G->vr_am_loot_n = 5.0f;
	G->vr_am_classes = qk::VR_AM_CLASSES_ALL;
	G->vr_am_takes_ranged = 1.0f;
	G->vr_am_fit_scale = glm::vec3 (1.0f, 1.0f, 1.0f);
	G->vr_am_fit_shift = glm::vec3 (0.0f, 0.0f, 0.0f);
	// (its back at the waist, x -8.9 / -8.0, z 5.3, standing)
	G->vr_am_back_lo = glm::vec3 (93.0f, 95.0f, 0.0f);
	// (... at the shoulder blades, x -6.2, z 14.8)
	G->vr_am_back_hi = glm::vec3 (160.0f, 162.0f, 0.0f);
	G->vr_am_anchor = 148.0f;
	G->vr_am_anchor_at = glm::vec3 (-0.100000001f, 0.0f, 19.2999992f);
	// (its shoulders, arm and rest grips: VR_AM_GruntArms)
	VR_AM_GruntArms ();
	// (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
	G->vr_am_eye = glm::vec3 (3.0f, 0.0f, 22.0f);
	G->vr_am_gun_fw = glm::vec3 (0.393999994f, 0.888000011f, -0.234999999f);
	G->vr_am_range = 1.0f;
	G->vr_am_range_threat = 1.5f;
}

// vr_armedmon.qc:401
float VR_AM_Resolve (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Resolve);
	float ternary;
	// return ((k == VR_AM_DGUARD || k == VR_AM_DCROSSBOW) && !cvar_hget(cvarh_vr_ad_mounted)) ? VR_AM_KNIGHT : k;
	if (adKnight (k) && !qbi::cvar_hget (G->cvarh_vr_ad_mounted))
	{
		ternary = qk::VR_AM_KNIGHT;
		return ternary;
	}
	ternary = k;
	return ternary;
}

// How much row `k` stands its ground (ogrereach): its gun's fighting distances are divided by it (VR_AG_Ranges).
float VR_AM_Stand (float k)
{
	const float stands[] = {qvr::vr_agrunt_stand_grunt.value,
	                        qvr::vr_agrunt_stand_enforcer.value,
	                        qvr::vr_agrunt_stand_knight.value,
	                        qvr::vr_agrunt_stand_dknight.value,
	                        qvr::vr_agrunt_stand_dguard.value,
	                        qvr::vr_agrunt_stand_dcrossbow.value,
	                        qvr::vr_agrunt_stand_ogre.value};
	const float row = qc::VR_AM_Resolve (k);
	return row >= 0.0f && row < armed::rows ? qbi::max_ (0.25f, stands[(int)row]) : 1.0f;
}

// ... and how much further it goes for you up close by it: its blade for its gun (VR_AGR_GunAxe), its step in to a shove
// (VR_AG_ShoveClose).
float VR_AM_Rush (float k)
{
	return qbi::max_ (0.5f, 1.0f + qvr::vr_agrunt_stand_rush.value * (qc::VR_AM_Stand (k) - 1.0f));
}

// vr_armedmon.qc:411. The kind whose pose keys, grips and holds row `k` takes (vr_agpose_shared.h), as the engine's
// agPoseKind (vr_builtins_agpose.inc): the poses left to this code (the studios' holds, the toolgun's ghost, a pole
// weapon, a bayonet's thrust) take the crossbow knight's own keys too (qcidiom1: before, 4 for both AD knights here).
float VR_AM_PoseKind (float k)
{
	const FnFrame frame (fnum::VR_AM_PoseKind);
	k = qc::VR_AM_Resolve (k); // (without AD's data: the knight's)
	return k; // (the rows and the pose kinds are numbered alike)
}

// vr_armedmon.qc:418
float VR_AM_KnightBody (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_KnightBody);
	// return k == VR_AM_KNIGHT || k == VR_AM_DGUARD || k == VR_AM_DCROSSBOW;
	return (k == qk::VR_AM_KNIGHT) || adKnight (k);
}

// vr_armedmon.qc:424
float VR_AM_HasSpell (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_HasSpell);
	qc::VR_AM_Row (E (m)->vr_ag_kind);
	return G->vr_am_spell != game::Fn (fnum::SUB_Null);
}

// vr_armedmon.qc:431
glm::vec3 VR_AM_Hand (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Hand);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	glm::vec3 v0 = qc::modelvertex (g_, G->vr_am_hand.x);
	v0 = v0 + qc::modelvertex (g_, G->vr_am_hand.y);
	glm::vec3 h = v0 + qc::modelvertex (g_, G->vr_am_hand.z);
	return h * 0.333333343f;
}

// vr_armedmon.qc:437
glm::vec3 VR_AM_GunRear (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_GunRear);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	glm::vec3 v0 = qc::modelvertex (g_, G->vr_am_gun_rear.x);
	v0 = v0 + qc::modelvertex (g_, G->vr_am_gun_rear.y);
	return v0 * 0.5f;
}

// vr_armedmon.qc:442
glm::vec3 VR_AM_GunMuzzle (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_GunMuzzle);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	glm::vec3 v0 = qc::modelvertex (g_, G->vr_am_gun_muzzle.x);
	v0 = v0 + qc::modelvertex (g_, G->vr_am_gun_muzzle.y);
	return v0 * 0.5f;
}

// vr_armedmon.qc:447
glm::vec3 VR_AM_GunUp (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_GunUp);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	glm::vec3 v0 = qc::modelvertex (g_, G->vr_am_gun_roll.x);
	v0 = v0 - qc::modelvertex (g_, G->vr_am_gun_roll.y);
	return v0;
}

// vr_armedmon.qc:454
glm::vec3 VR_AM_Fit (Ent g_, glm::vec3 l)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Fit);
	glm::vec3 o;
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	o.x = (l.x * G->vr_am_fit_scale.x) + G->vr_am_fit_shift.x;
	o.y = (l.y * G->vr_am_fit_scale.y) + G->vr_am_fit_shift.y;
	o.z = (l.z * G->vr_am_fit_scale.z) + G->vr_am_fit_shift.z;
	return o;
}

// vr_armedmon.qc:474
void VR_AM_Anim (Ent self, float a, float i, game::Fn next)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Anim);
	qc::VR_AM_Row (self->vr_ag_kind);
	float f = G->vr_am_f_take + i;
	if (a == qk::VR_AM_A_RUN)
	{
		f = G->vr_am_f_run + i;
	}
	else if (a == qk::VR_AM_A_ATK)
	{
		f = G->vr_am_f_atk + i;
		if (G->vr_am_atk_stand != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_atk_stand);
		}
		if (G->vr_am_atk_stand && F (OFS_RETURN))
		{
			// (vr_agrunt_atk_stand: its legs and hips stand, its posed arms aim and fire)
			f = qc::VR_AM_StandFrame (self, i);
		}
	}
	else if (a == qk::VR_AM_A_SHOVE)
	{
		f = G->vr_am_f_shove + i;
	}
	else if (a == qk::VR_AM_A_RELOAD)
	{
		f = (G->vr_am_f_reload + i) - (qbi::floor (i / G->vr_am_n_reload) * G->vr_am_n_reload);
	}
	self.set (&qfields::frame, f);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, next);
}

// vr_armedmon.qc:494
float VR_AM_RunStep (Ent self, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_RunStep);
	// float(float i) VR_AM_RunStep = { VR_AM_Row(self.vr_ag_kind); return vr_am_rund[i]; };
	qc::VR_AM_Row (self->vr_ag_kind);
	return game::at (G->vr_am_rund, i);
}

// vr_armedmon.qc:498
float VR_AM_StandFrame (Ent g_, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_StandFrame);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	return (G->vr_am_f_stand + n) - (qbi::floor (n / G->vr_am_n_stand) * G->vr_am_n_stand);
}

// vr_armedmon.qc:505
float VR_AM_Holds (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Holds);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	float t90 = qbi::floor (bi::pow (2.0f, c));
	return (float)((int)G->vr_am_classes & (int)t90) != 0.0f;
}

// vr_armedmon.qc:512
float VR_AM_Takes (Ent g_, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Takes);
	int ternary;
	float c = qc::VR_AG_Class (wid);
	if (!QI (qc::VR_AM_Holds (g_, c)))
	{
		return 0.0f;
	}
	if (G->vr_am_takes_ranged == qk::VR_AM_TAKES_KNIGHTS)
	{
		float t0 = qbi::cvar_hget (G->cvarh_vr_agknight_ranged_pickup);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_rangedknights);
		}
		ternary = QI (t0 || F (OFS_RETURN));
	}
	else
	{
		ternary = QI (G->vr_am_takes_ranged);
	}
	float ranged = QF (ternary);
	return ((c == VR_AG_CLASS_MELEE) || ranged) || E (g_)->vr_ag_born_ranged;
}

// vr_armedmon.qc:526
game::Str VR_AM_Pain (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Pain);
	int ternary;
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	if (qbi::random () < 0.5f)
	{
		ternary = G->vr_am_pain1.id ();
		return game::Str (ternary);
	}
	ternary = G->vr_am_pain2.id ();
	return game::Str (ternary);
}

// adhead (2026-12-04): the head row `k` throws when it is gibbed, decapitated or its corpse bursts: AD's armed knights
// (the Death Guard, the Crossbow Knight) wear AD's bodies, so AD's own heads for them, as ad_mon_dguard.qc and
// ad_mon_dcrossbow.qc set ad_headmdl; "" for the other rows (their monster's own head: the grunt's, the knight's...).
// Without AD's data they resolve to the knight (VR_AM_Resolve) and keep its head.
game::Str VR_AM_RowHead (float k)
{
	if (k == qk::VR_AM_DGUARD)
	{
		return qstr::progs_h_dguard_mdl;
	}
	if (k == qk::VR_AM_DCROSSBOW)
	{
		return qstr::progs_h_dcrossbow_mdl;
	}
	return qstr::empty;
}

// adhead: the head monster `e` throws, `dflt` its monster's own (the knight's death throws h_knight): an armed AD knight
// its own (VR_AM_RowHead), any other monster `dflt`.
game::Str VR_AM_HeadOf (Ent e, game::Str dflt)
{
	if (E (e)->vr_ag == 0.0f)
	{
		return dflt;
	}
	const game::Str h = VR_AM_RowHead (E (e)->vr_ag_kind);
	return QCPP_SEQ (h, qstr::empty) ? dflt : h;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
