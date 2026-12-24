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
namespace g
{
constexpr int vr_am_rund = 36631;
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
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
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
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

// vr_armedmon.qc:47
void ArrayGet_vr_am_rund (float __indexg)
{
	QCPP_ENTERF (25007);
	// float vr_am_rund[8];        // ... each frame's step (its own run's)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_am_rund);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_am_rund + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_am_rund + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_am_rund + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_am_rund + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_am_rund + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_am_rund + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_am_rund + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_am_rund + 7);
	return;
}


// vr_armedmon.qc:93
void VR_AM_AfterLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_AfterLoad);
	// vr_am_filled = 0;
	G->vr_am_filled = 0.0f;
	// };
}

// The grunt's rest arms (its row's: its shoulders, arm, rest grips): VR_AM_Row's grunt, and vr_agpose_rigbase's
// reference (VR_AM_RigBase: every kind's derived from these, carried onto its rig).
void VR_AM_GruntArms ()
{
	QCPP_VM ();
	// vr_am_sh_r = '-0.3 -9.4 15.2';
	G->vr_am_sh_r = glm::vec3 (-0.300000012f, -9.39999962f, 15.1999998f);
	// vr_am_sh_l = '0.9 9.0 15.2';
	G->vr_am_sh_l = glm::vec3 (0.899999976f, 9.0f, 15.1999998f);
	// vr_am_arm = 15.2; // (its right arm, shoulder to wrist: upper arm 8.2, forearm 7.0)
	G->vr_am_arm = 15.1999998f;
	// vr_am_grip_r = '5.7 -3.6 4.8';
	G->vr_am_grip_r = glm::vec3 (5.69999981f, -3.5999999f, 4.80000019f);
	// vr_am_grip_l = '11.8 5.5 1.9';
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
	G->vr_am_spawn = G->monster_ogre;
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
	G->vr_am_classes = G->VR_AM_CLASSES_ALL_;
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
		// k = VR_AM_KNIGHT; // (AD's armed knights without AD's data: the knight; VR_AM_Resolve)
		k = G->VR_ATT_DAGGER_;
	}
	// if(vr_am_filled && k == vr_am_kind)
	// (rigauto3: filled with vr_agpose_rigbase's generation, 1 at first: a change of it fills the row again)
	if ((G->vr_am_filled == VR_QC_AgRigBaseGen ()) && (k == G->vr_am_kind))
	{
		// return;
		return;
	}
	// vr_am_filled = 1;
	G->vr_am_filled = VR_QC_AgRigBaseGen ();
	// vr_am_kind = k;
	G->vr_am_kind = k;
	const VR_AM_RigBaseAfter rigBase {k}; // (rigauto3)
	// vr_am_spell = SUB_Null;
	G->vr_am_spell = G->SUB_Null;
	if (k == armed::ogre)
	{
		VR_AM_OgreRow ();
		return;
	}
	// if(k == VR_AM_DGUARD || k == VR_AM_DCROSSBOW)
	if (adKnight (k))
	{
		// vr_am_classname = "monster_knight";
		G->vr_am_classname = qstr::monster_knight;
		// vr_am_spawn = monster_knight;
		G->vr_am_spawn = G->monster_knight;
		// vr_am_f_stand = 0; vr_am_n_stand = 9; // stand1..9 (AD's stand)
		G->vr_am_f_stand = 0.0f;
		G->vr_am_n_stand = 9.0f;
		// vr_am_f_run = 9; // runb1..8 (AD's run1..6, blended)
		G->vr_am_f_run = 9.0f;
		// vr_am_rund[0] = 16; vr_am_rund[1] = 20; vr_am_rund[2] = 13; vr_am_rund[3] = 7;
		G->vr_am_rund[0] = 16.0f;
		G->vr_am_rund[1] = 20.0f;
		G->vr_am_rund[2] = 13.0f;
		G->vr_am_rund[3] = 7.0f;
		// vr_am_rund[4] = 16; vr_am_rund[5] = 20; vr_am_rund[6] = 14; vr_am_rund[7] = 6;
		G->vr_am_rund[4] = 16.0f;
		G->vr_am_rund[5] = 20.0f;
		G->vr_am_rund[6] = 14.0f;
		G->vr_am_rund[7] = 6.0f;
		// vr_am_f_atk = 0;
		G->vr_am_f_atk = 0.0f;
		// vr_am_atk_stand = 1;
		G->vr_am_atk_stand = 1.0f;
		// vr_am_f_shove = 42;  // attackb1..6 (AD's slice)
		G->vr_am_f_shove = 42.0f;
		// vr_am_f_reload = 0;
		G->vr_am_f_reload = 0.0f;
		// vr_am_n_reload = 9;
		G->vr_am_n_reload = 9.0f;
		// vr_am_f_take = 66;   // kneel1..5 (AD's forward death's first frames: a stoop, the hand 11-15 units over the floor)
		G->vr_am_f_take = 66.0f;
		// vr_am_n_take = 5;
		G->vr_am_n_take = 5.0f;
		// vr_am_pain1 = "knight/khurt.wav";
		G->vr_am_pain1 = qstr::knight_khurt_wav;
		// vr_am_pain2 = "knight/khurt.wav";
		G->vr_am_pain2 = qstr::knight_khurt_wav;
		// vr_am_loot_aid = AID_SHELLS;
		G->vr_am_loot_aid = G->TRUE_;
		// vr_am_loot_n = 5;
		G->vr_am_loot_n = 5.0f;
		// vr_am_classes = VR_AM_CLASSES_ALL;
		G->vr_am_classes = G->VR_AM_CLASSES_ALL_;
		// vr_am_takes_ranged = VR_AM_TAKES_KNIGHTS;
		G->vr_am_takes_ranged = G->VR_ATT_DAGGER_;
		// vr_am_back_lo = '133 300 0'; // (the back at the belt, x -3.7, z 7)
		G->vr_am_back_lo = glm::vec3 (133.0f, 300.0f, 0.0f);
		// vr_am_back_hi = '284 179 0'; // (... at the shoulder blades, x -2.4, z 17)
		G->vr_am_back_hi = glm::vec3 (284.0f, 179.0f, 0.0f);
		// vr_am_anchor = 51;
		G->vr_am_anchor = 51.0f;
		// vr_am_range = 1;
		G->vr_am_range = 1.0f;
		// vr_am_range_threat = 1.2;
		G->vr_am_range_threat = 1.20000005f;
		// if(k == VR_AM_DGUARD)
		if (k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// vr_am_name = "Death Guard";
			G->vr_am_name = qstr::death_guard;
			// vr_am_spawnname = "monster_vr_dguard";
			G->vr_am_spawnname = qstr::monster_vr_dguard;
			// vr_am_model = "progs/vrdguard.mdl";
			G->vr_am_model = qstr::progs_vrdguard_mdl;
			// vr_am_hand = '511 519 521';
			G->vr_am_hand = glm::vec3 (511.0f, 519.0f, 521.0f);
			// vr_am_gun_rear = '566 571 0';
			G->vr_am_gun_rear = glm::vec3 (566.0f, 571.0f, 0.0f);
			// vr_am_gun_muzzle = '554 565 0';
			G->vr_am_gun_muzzle = glm::vec3 (554.0f, 565.0f, 0.0f);
			// vr_am_gun_roll = '575 578 0';
			G->vr_am_gun_roll = glm::vec3 (575.0f, 578.0f, 0.0f);
			// vr_am_anchor_at = '8.4 -0.8 16.9';
			G->vr_am_anchor_at = glm::vec3 (8.39999962f, -0.800000012f, 16.8999996f);
			// vr_am_sh_r = '3.5 -9 17.5';
			G->vr_am_sh_r = glm::vec3 (3.5f, -9.0f, 17.5f);
			// vr_am_sh_l = '3.5 8.5 17';
			G->vr_am_sh_l = glm::vec3 (3.5f, 8.5f, 17.0f);
			// vr_am_arm = 17.6;
			G->vr_am_arm = 17.6000004f;
			// vr_am_eye = '6.3 -0.1 23.5'; // (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
			G->vr_am_eye = glm::vec3 (6.30000019f, -0.100000001f, 23.5f);
			// vr_am_fit_scale = '1 0.95 1';
			G->vr_am_fit_scale = glm::vec3 (1.0f, 0.949999988f, 1.0f);
			// vr_am_fit_shift = '3.2 -0.06 2.05';
			G->vr_am_fit_shift = glm::vec3 (3.20000005f, -0.0599999987f, 2.04999995f);
			// vr_am_grip_r = '9.4 -12.5 0.1';
			G->vr_am_grip_r = glm::vec3 (9.39999962f, -12.5f, 0.100000001f);
			// vr_am_grip_l = '6.3 12.5 1.2';
			G->vr_am_grip_l = glm::vec3 (6.30000019f, 12.5f, 1.20000005f);
			// vr_am_gun_fw = '0.698 -0.132 0.704';
			G->vr_am_gun_fw = glm::vec3 (0.698000014f, -0.131999999f, 0.703999996f);
			// return;
			return;
		}
		// vr_am_name = "Crossbow Knight";
		G->vr_am_name = qstr::crossbow_knight;
		// vr_am_spawnname = "monster_vr_dcrossbow";
		G->vr_am_spawnname = qstr::monster_vr_dcrossbow;
		// vr_am_model = "progs/vrdcrossbow.mdl";
		G->vr_am_model = qstr::progs_vrdcrossbow_mdl;
		// vr_am_hand = '494 495 502';
		G->vr_am_hand = glm::vec3 (494.0f, 495.0f, 502.0f);
		// vr_am_gun_rear = '1008 1068 0';
		G->vr_am_gun_rear = glm::vec3 (1008.0f, 1068.0f, 0.0f);
		// vr_am_gun_muzzle = '917 817 0';
		G->vr_am_gun_muzzle = glm::vec3 (917.0f, 817.0f, 0.0f);
		// vr_am_gun_roll = '924 1007 0';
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
		// vr_am_arm = 13.5;
		// (rigauto1: his rig's arm is 17.0, shoulder to wrist (AD's mesh forearm 7.9, the rig's 11.1); the arms' IK uses the
		// rig's. This is the procedural base pose's (its gun's reach clamp, the dazzle's scale): left at 13.5, as his
		// keys are tuned on it; 17.0 would move every crossbow knight pose. archive/ROUND26.md "rigauto1".)
		G->vr_am_arm = 13.5f;
		// vr_am_eye = '6.7 1.1 23.1'; // (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
		G->vr_am_eye = glm::vec3 (6.69999981f, 1.10000002f, 23.1000004f);
		// vr_am_fit_scale = '1 0.95 1';
		G->vr_am_fit_scale = glm::vec3 (1.0f, 0.949999988f, 1.0f);
		// vr_am_fit_shift = '2.2 1.54 1.75';
		G->vr_am_fit_shift = glm::vec3 (2.20000005f, 1.53999996f, 1.75f);
		// vr_am_grip_r = '8.4 -10.9 -0.2'; // (the death guard's, moved: his own rest hold was the crossbow's, '7.1 -7.8 6.2')
		G->vr_am_grip_r = glm::vec3 (8.39999962f, -10.8999996f, -0.200000003f);
		// vr_am_grip_l = '11.1 1.5 3';
		G->vr_am_grip_l = glm::vec3 (11.1000004f, 1.5f, 3.0f);
		// vr_am_gun_fw = '0.698 -0.132 0.704'; // (the death guard's sword's: his crossbow's '0.452 0.686 -0.57')
		G->vr_am_gun_fw = glm::vec3 (0.698000014f, -0.131999999f, 0.703999996f);
		// return;
		return;
	}
	// if(k == VR_AM_DKNIGHT)
	if (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// vr_am_name = "Death Knight";
		G->vr_am_name = qstr::death_knight;
		// vr_am_spawnname = "monster_vr_hknight";
		G->vr_am_spawnname = qstr::monster_vr_hknight;
		// vr_am_classname = "monster_hell_knight";
		G->vr_am_classname = qstr::monster_hell_knight;
		// vr_am_model = "progs/vrhknight.mdl";
		G->vr_am_model = qstr::progs_vrhknight_mdl;
		// vr_am_spawn = monster_hell_knight;
		G->vr_am_spawn = G->monster_hell_knight;
		// vr_am_hand = '79 67 75';
		G->vr_am_hand = glm::vec3 (79.0f, 67.0f, 75.0f);
		// vr_am_gun_rear = '55 56 0';
		G->vr_am_gun_rear = glm::vec3 (55.0f, 56.0f, 0.0f);
		// vr_am_gun_muzzle = '46 45 0';
		G->vr_am_gun_muzzle = glm::vec3 (46.0f, 45.0f, 0.0f);
		// vr_am_gun_roll = '351 342 0';
		G->vr_am_gun_roll = glm::vec3 (351.0f, 342.0f, 0.0f);
		// vr_am_f_stand = 0; vr_am_n_stand = 9; // stand1..9
		G->vr_am_f_stand = 0.0f;
		G->vr_am_n_stand = 9.0f;
		// vr_am_f_run = 29; // run1..8
		G->vr_am_f_run = 29.0f;
		// vr_am_rund[0] = 20; vr_am_rund[1] = 25; vr_am_rund[2] = 18; vr_am_rund[3] = 16;
		G->vr_am_rund[0] = 20.0f;
		G->vr_am_rund[1] = 25.0f;
		G->vr_am_rund[2] = 18.0f;
		G->vr_am_rund[3] = 16.0f;
		// vr_am_rund[4] = 14; vr_am_rund[5] = 25; vr_am_rund[6] = 21; vr_am_rund[7] = 13;
		G->vr_am_rund[4] = 14.0f;
		G->vr_am_rund[5] = 25.0f;
		G->vr_am_rund[6] = 21.0f;
		G->vr_am_rund[7] = 13.0f;
		// vr_am_f_atk = 0;     // (no aiming frames: its stand, its posed arms aim; the grunt's shot timing)
		G->vr_am_f_atk = 0.0f;
		// vr_am_atk_stand = 1;
		G->vr_am_atk_stand = 1.0f;
		// vr_am_f_shove = 112; // slice1..6 (a gun's butt: his slash's lunge under his posed arms)
		G->vr_am_f_shove = 112.0f;
		// vr_am_f_reload = 0;  // (no reloads: its stand)
		G->vr_am_f_reload = 0.0f;
		// vr_am_n_reload = 9;
		G->vr_am_n_reload = 9.0f;
		// vr_am_f_take = 43;   // death2..6: down on his knees (no kneel of his own: his top 36, 31, 26, 22, 20 units; his
		G->vr_am_f_take = 43.0f;
		// vr_am_n_take = 5;    // hand 12 units over the floor at the last)
		G->vr_am_n_take = 5.0f;
		// vr_am_pain1 = "hknight/pain1.wav";
		G->vr_am_pain1 = qstr::hknight_pain1_wav;
		// vr_am_pain2 = "hknight/pain1.wav";
		G->vr_am_pain2 = qstr::hknight_pain1_wav;
		// vr_am_loot_aid = AID_SHELLS;
		G->vr_am_loot_aid = G->TRUE_;
		// vr_am_loot_n = 5; // (a grunt's: its worn pack's when its gun's spare rounds are spent)
		G->vr_am_loot_n = 5.0f;
		// vr_am_classes = VR_AM_CLASSES_ALL;
		G->vr_am_classes = G->VR_AM_CLASSES_ALL_;
		// vr_am_takes_ranged = VR_AM_TAKES_KNIGHTS; // (the knights' setting, Ranged Knights: 0, a blade)
		G->vr_am_takes_ranged = G->VR_ATT_DAGGER_;
		// vr_am_back_lo = '105 106 0'; // (his back at the belt, x -5.3, z 11.8)
		G->vr_am_back_lo = glm::vec3 (105.0f, 106.0f, 0.0f);
		// vr_am_back_hi = '327 330 0'; // (... at the shoulder blades, x -4, z 20)
		G->vr_am_back_hi = glm::vec3 (327.0f, 330.0f, 0.0f);
		// vr_am_anchor = 74;
		G->vr_am_anchor = 74.0f;
		// vr_am_anchor_at = '9 -0.4 20.6';
		G->vr_am_anchor_at = glm::vec3 (9.0f, -0.400000006f, 20.6000004f);
		// vr_am_sh_r = '0.5 -13.5 24';
		G->vr_am_sh_r = glm::vec3 (0.5f, -13.5f, 24.0f);
		// vr_am_sh_l = '0.5 13 24';
		G->vr_am_sh_l = glm::vec3 (0.5f, 13.0f, 24.0f);
		// vr_am_arm = 16.4;
		G->vr_am_arm = 16.3999996f;
		// vr_am_eye = '4.2 0 29.1'; // (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
		G->vr_am_eye = glm::vec3 (4.19999981f, 0.0f, 29.1000004f);
		// vr_am_fit_scale = '1 1.44 1';
		G->vr_am_fit_scale = glm::vec3 (1.0f, 1.44000006f, 1.0f);
		// vr_am_fit_shift = '0.2 0.04 8.8';
		G->vr_am_fit_shift = glm::vec3 (0.200000003f, 0.0399999991f, 8.80000019f);
		// vr_am_grip_r = '6.3 -20.3 9.3';
		G->vr_am_grip_r = glm::vec3 (6.30000019f, -20.2999992f, 9.30000019f);
		// vr_am_grip_l = '6.2 14.8 8';
		G->vr_am_grip_l = glm::vec3 (6.19999981f, 14.8000002f, 8.0f);
		// vr_am_gun_fw = '0.674 -0.376 0.636';
		G->vr_am_gun_fw = glm::vec3 (0.674000025f, -0.375999987f, 0.635999978f);
		// vr_am_range = 1; // (he holds his ground by VR_AM_Stand)
		G->vr_am_range = 1.0f;
		// vr_am_range_threat = 1.3;
		G->vr_am_range_threat = 1.29999995f;
		// vr_am_spell = hknight_magicc1;
		G->vr_am_spell = G->hknight_magicc1;
		// return;
		return;
	}
	// if(k == VR_AM_KNIGHT)
	if (k == G->VR_ATT_DAGGER_)
	{
		// vr_am_name = "Knight";
		G->vr_am_name = qstr::knight;
		// vr_am_spawnname = "monster_vr_knight";
		G->vr_am_spawnname = qstr::monster_vr_knight;
		// vr_am_classname = "monster_knight";
		G->vr_am_classname = qstr::monster_knight;
		// vr_am_model = "progs/vrknight.mdl";
		G->vr_am_model = qstr::progs_vrknight_mdl;
		// vr_am_spawn = monster_knight;
		G->vr_am_spawn = G->monster_knight;
		// vr_am_hand = '106 110 114';
		G->vr_am_hand = glm::vec3 (106.0f, 110.0f, 114.0f);
		// vr_am_gun_rear = '568 571 0';
		G->vr_am_gun_rear = glm::vec3 (568.0f, 571.0f, 0.0f);
		// vr_am_gun_muzzle = '561 564 0';
		G->vr_am_gun_muzzle = glm::vec3 (561.0f, 564.0f, 0.0f);
		// vr_am_gun_roll = '537 594 0';
		G->vr_am_gun_roll = glm::vec3 (537.0f, 594.0f, 0.0f);
		// vr_am_f_stand = 0; vr_am_n_stand = 9; // stand1..9
		G->vr_am_f_stand = 0.0f;
		G->vr_am_n_stand = 9.0f;
		// vr_am_f_run = 9; // runb1..8
		G->vr_am_f_run = 9.0f;
		// vr_am_rund[0] = 16; vr_am_rund[1] = 20; vr_am_rund[2] = 13; vr_am_rund[3] = 7;
		G->vr_am_rund[0] = 16.0f;
		G->vr_am_rund[1] = 20.0f;
		G->vr_am_rund[2] = 13.0f;
		G->vr_am_rund[3] = 7.0f;
		// vr_am_rund[4] = 16; vr_am_rund[5] = 20; vr_am_rund[6] = 14; vr_am_rund[7] = 6;
		G->vr_am_rund[4] = 16.0f;
		G->vr_am_rund[5] = 20.0f;
		G->vr_am_rund[6] = 14.0f;
		G->vr_am_rund[7] = 6.0f;
		// vr_am_f_atk = 0;     // (no aiming frames: its stand, its posed arms aim; the grunt's shot timing)
		G->vr_am_f_atk = 0.0f;
		// vr_am_atk_stand = 1;
		G->vr_am_atk_stand = 1.0f;
		// vr_am_f_shove = 42;  // attackb1..6 (a gun's butt: his slash's lunge under his posed arms)
		G->vr_am_f_shove = 42.0f;
		// vr_am_f_reload = 0;  // (no reloads: its stand)
		G->vr_am_f_reload = 0.0f;
		// vr_am_n_reload = 9;
		G->vr_am_n_reload = 9.0f;
		// vr_am_f_take = 66;   // kneel1..5: down on a knee
		G->vr_am_f_take = 66.0f;
		// vr_am_n_take = 5;
		G->vr_am_n_take = 5.0f;
		// vr_am_pain1 = "knight/khurt.wav";
		G->vr_am_pain1 = qstr::knight_khurt_wav;
		// vr_am_pain2 = "knight/khurt.wav";
		G->vr_am_pain2 = qstr::knight_khurt_wav;
		// vr_am_loot_aid = AID_SHELLS;
		G->vr_am_loot_aid = G->TRUE_;
		// vr_am_loot_n = 5; // (a grunt's: its worn pack's when its gun's spare rounds are spent)
		G->vr_am_loot_n = 5.0f;
		// vr_am_classes = VR_AM_CLASSES_ALL;
		G->vr_am_classes = G->VR_AM_CLASSES_ALL_;
		// vr_am_takes_ranged = VR_AM_TAKES_KNIGHTS; // (0, the game's: a knight's a blade; Ranged Knights: 1)
		G->vr_am_takes_ranged = G->VR_ATT_DAGGER_;
		// vr_am_back_lo = '145 172 0'; // (his back at the belt, x -2, z 1.9)
		G->vr_am_back_lo = glm::vec3 (145.0f, 172.0f, 0.0f);
		// vr_am_back_hi = '180 320 0'; // (... at the shoulder blades, x -1.4, z 13.5)
		G->vr_am_back_hi = glm::vec3 (180.0f, 320.0f, 0.0f);
		// vr_am_anchor = 224;
		G->vr_am_anchor = 224.0f;
		// vr_am_anchor_at = '7.3 2 15.6';
		G->vr_am_anchor_at = glm::vec3 (7.30000019f, 2.0f, 15.6000004f);
		// vr_am_sh_r = '4 -8.5 13';
		G->vr_am_sh_r = glm::vec3 (4.0f, -8.5f, 13.0f);
		// vr_am_sh_l = '3 11 13';
		G->vr_am_sh_l = glm::vec3 (3.0f, 11.0f, 13.0f);
		// vr_am_arm = 16.7;
		G->vr_am_arm = 16.7000008f;
		// vr_am_eye = '5.4 1.8 21.5'; // (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
		G->vr_am_eye = glm::vec3 (5.4000001f, 1.79999995f, 21.5f);
		// vr_am_fit_scale = '1 1.06 1';
		G->vr_am_fit_scale = glm::vec3 (1.0f, 1.05999994f, 1.0f);
		// vr_am_fit_shift = '3.2 1.46 -2.2';
		G->vr_am_fit_shift = glm::vec3 (3.20000005f, 1.46000004f, -2.20000005f);
		// vr_am_grip_r = '12 -6.7 1.1';
		G->vr_am_grip_r = glm::vec3 (12.0f, -6.69999981f, 1.10000002f);
		// vr_am_grip_l = '-2.4 14.6 -1.1';
		G->vr_am_grip_l = glm::vec3 (-2.4000001f, 14.6000004f, -1.10000002f);
		// vr_am_gun_fw = '0.497 0.277 0.823';
		G->vr_am_gun_fw = glm::vec3 (0.497000009f, 0.27700001f, 0.823000014f);
		// vr_am_range = 1;
		G->vr_am_range = 1.0f;
		// vr_am_range_threat = 1.2;
		G->vr_am_range_threat = 1.20000005f;
		// return;
		return;
	}
	// if(k == VR_AM_ENFORCER)
	if (k == G->TRUE_)
	{
		// vr_am_name = "Enforcer";
		G->vr_am_name = qstr::enforcer;
		// vr_am_spawnname = "monster_vr_enforcer";
		G->vr_am_spawnname = qstr::monster_vr_enforcer;
		// vr_am_classname = "monster_enforcer";
		G->vr_am_classname = qstr::monster_enforcer;
		// vr_am_model = "progs/vrenforcer.mdl";
		G->vr_am_model = qstr::progs_vrenforcer_mdl;
		// vr_am_spawn = monster_enforcer;
		G->vr_am_spawn = G->monster_enforcer;
		// vr_am_hand = '41 364 365';
		G->vr_am_hand = glm::vec3 (41.0f, 364.0f, 365.0f);
		// vr_am_gun_rear = '425 420 0';
		G->vr_am_gun_rear = glm::vec3 (425.0f, 420.0f, 0.0f);
		// vr_am_gun_muzzle = '407 100 0';
		G->vr_am_gun_muzzle = glm::vec3 (407.0f, 100.0f, 0.0f);
		// vr_am_gun_roll = '409 412 0';
		G->vr_am_gun_roll = glm::vec3 (409.0f, 412.0f, 0.0f);
		// vr_am_f_stand = 0; vr_am_n_stand = 7;
		G->vr_am_f_stand = 0.0f;
		G->vr_am_n_stand = 7.0f;
		// vr_am_f_run = 23; // run1..8
		G->vr_am_f_run = 23.0f;
		// vr_am_rund[0] = 18; vr_am_rund[1] = 14; vr_am_rund[2] = 7; vr_am_rund[3] = 12;
		G->vr_am_rund[0] = 18.0f;
		G->vr_am_rund[1] = 14.0f;
		G->vr_am_rund[2] = 7.0f;
		G->vr_am_rund[3] = 12.0f;
		// vr_am_rund[4] = 14; vr_am_rund[5] = 14; vr_am_rund[6] = 7; vr_am_rund[7] = 11;
		G->vr_am_rund[4] = 14.0f;
		G->vr_am_rund[5] = 14.0f;
		G->vr_am_rund[6] = 7.0f;
		G->vr_am_rund[7] = 11.0f;
		// vr_am_f_atk = 32;    // attack2..10 (its shot in attack6, as id's)
		G->vr_am_f_atk = 32.0f;
		// vr_am_atk_stand = 1; // (vr_agrunt_atk_stand: its stand frames under its posed arms as it fires)
		G->vr_am_atk_stand = 1.0f;
		// vr_am_f_shove = 102; // shove1..6
		G->vr_am_f_shove = 102.0f;
		// vr_am_f_reload = 0;  // (no load frames: its stand)
		G->vr_am_f_reload = 0.0f;
		// vr_am_n_reload = 7;
		G->vr_am_n_reload = 7.0f;
		// vr_am_f_take = 85;   // paind3..7: down on a knee (its top 34, 34, 30, 22, 18 units; its hand 6 units over the floor)
		G->vr_am_f_take = 85.0f;
		// vr_am_n_take = 5;
		G->vr_am_n_take = 5.0f;
		// vr_am_pain1 = "enforcer/pain1.wav";
		G->vr_am_pain1 = qstr::enforcer_pain1_wav;
		// vr_am_pain2 = "enforcer/pain2.wav";
		G->vr_am_pain2 = qstr::enforcer_pain2_wav;
		// vr_am_loot_aid = AID_CELLS;
		G->vr_am_loot_aid = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// vr_am_loot_n = 5;
		G->vr_am_loot_n = 5.0f;
		// vr_am_classes = VR_AM_CLASSES_ALL;
		G->vr_am_classes = G->VR_AM_CLASSES_ALL_;
		// vr_am_takes_ranged = 1;
		G->vr_am_takes_ranged = 1.0f;
		// (enftank: its closed back, drawn since its pack was cut out (enfpack); the old pair, 328 332 / 343 351, were
		// the cut pack's own vertices, still in the model but drawn by nothing)
		// vr_am_back_lo = '62 76 0';  // (its back at the belt, x -11.4, z 9.3, standing)
		G->vr_am_back_lo = glm::vec3 (62.0f, 76.0f, 0.0f);
		// vr_am_back_hi = '36 82 0';  // (... at the shoulder blades, x -10.2, z 24.8)
		G->vr_am_back_hi = glm::vec3 (36.0f, 82.0f, 0.0f);
		// vr_am_anchor = 322;
		G->vr_am_anchor = 322.0f;
		// vr_am_anchor_at = '-9.9 -1.6 21.9';
		G->vr_am_anchor_at = glm::vec3 (-9.89999962f, -1.60000002f, 21.8999996f);
		// vr_am_sh_r = '-5.5 -12.5 21';
		G->vr_am_sh_r = glm::vec3 (-5.5f, -12.5f, 21.0f);
		// vr_am_sh_l = '-5.5 11.5 21';
		G->vr_am_sh_l = glm::vec3 (-5.5f, 11.5f, 21.0f);
		// vr_am_arm = 15;
		G->vr_am_arm = 15.0f;
		// vr_am_eye = '-4.1 -1.2 28.4'; // (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
		G->vr_am_eye = glm::vec3 (-4.0999999f, -1.20000005f, 28.3999996f);
		// vr_am_fit_scale = '0.85 1.3 0.9';
		G->vr_am_fit_scale = glm::vec3 (0.850000024f, 1.29999995f, 0.899999976f);
		// vr_am_fit_shift = '-5.75 0 7.3';
		G->vr_am_fit_shift = glm::vec3 (-5.75f, 0.0f, 7.30000019f);
		// vr_am_grip_r = '3.3 -5.5 11';
		G->vr_am_grip_r = glm::vec3 (3.29999995f, -5.5f, 11.0f);
		// vr_am_grip_l = '8.7 11.6 13.4';
		G->vr_am_grip_l = glm::vec3 (8.69999981f, 11.6000004f, 13.3999996f);
		// vr_am_gun_fw = '0 0.984 0.18';
		G->vr_am_gun_fw = glm::vec3 (0.0f, 0.984000027f, 0.180000007f);
		// vr_am_range = 0.85; // (armoured, it holds its ground more than a grunt)
		G->vr_am_range = 0.850000024f;
		// vr_am_range_threat = 1.3;
		G->vr_am_range_threat = 1.29999995f;
		// return;
		return;
	}
	// vr_am_kind = VR_AM_GRUNT;
	G->vr_am_kind = G->cVR_OffHand;
	// vr_am_name = "Grunt";
	G->vr_am_name = qstr::grunt;
	// vr_am_spawnname = "monster_vr_grunt";
	G->vr_am_spawnname = qstr::monster_vr_grunt;
	// vr_am_classname = "monster_army";
	G->vr_am_classname = qstr::monster_army;
	// vr_am_model = "progs/vrgrunt.mdl";
	G->vr_am_model = qstr::progs_vrgrunt_mdl;
	// vr_am_spawn = monster_army;
	G->vr_am_spawn = G->monster_army;
	// vr_am_hand = '32 26 31';
	G->vr_am_hand = glm::vec3 (32.0f, 26.0f, 31.0f);
	// vr_am_gun_rear = '497 545 0';
	G->vr_am_gun_rear = glm::vec3 (497.0f, 545.0f, 0.0f);
	// vr_am_gun_muzzle = '498 514 0';
	G->vr_am_gun_muzzle = glm::vec3 (498.0f, 514.0f, 0.0f);
	// vr_am_gun_roll = '529 496 0';
	G->vr_am_gun_roll = glm::vec3 (529.0f, 496.0f, 0.0f);
	// vr_am_f_stand = 0; vr_am_n_stand = 8;
	G->vr_am_f_stand = 0.0f;
	G->vr_am_n_stand = 8.0f;
	// vr_am_f_run = 73; // run1..8
	G->vr_am_f_run = 73.0f;
	// vr_am_rund[0] = 11; vr_am_rund[1] = 15; vr_am_rund[2] = 10; vr_am_rund[3] = 10;
	G->vr_am_rund[0] = 11.0f;
	G->vr_am_rund[1] = 15.0f;
	G->vr_am_rund[2] = 10.0f;
	G->vr_am_rund[3] = 10.0f;
	// vr_am_rund[4] = 8; vr_am_rund[5] = 15; vr_am_rund[6] = 10; vr_am_rund[7] = 8;
	G->vr_am_rund[4] = 8.0f;
	G->vr_am_rund[5] = 15.0f;
	G->vr_am_rund[6] = 10.0f;
	G->vr_am_rund[7] = 8.0f;
	// vr_am_f_atk = 81;    // shoot1..9
	G->vr_am_f_atk = 81.0f;
	// vr_am_atk_stand = 0;
	G->vr_am_atk_stand = 0.0f;
	// vr_am_f_shove = 114; // shove1..6
	G->vr_am_f_shove = 114.0f;
	// vr_am_f_reload = 29; // load1..11 (unused by id's)
	G->vr_am_f_reload = 29.0f;
	// vr_am_n_reload = 11;
	G->vr_am_n_reload = 11.0f;
	// vr_am_f_take = 46;   // painb1..6: down on a knee, bent over (its top 28, 22, 18, 17, 10, 2 units; its hand 9 units over
	G->vr_am_f_take = 46.0f;
	// vr_am_n_take = 6;    // the floor. painc4..7, a crouch to 15 units, its hand 18 over it, was too shallow: note 2026-10-24 01:15:28)
	G->vr_am_n_take = 6.0f;
	// vr_am_pain1 = "soldier/pain1.wav";
	G->vr_am_pain1 = qstr::soldier_pain1_wav;
	// vr_am_pain2 = "soldier/pain2.wav";
	G->vr_am_pain2 = qstr::soldier_pain2_wav;
	// vr_am_loot_aid = AID_SHELLS;
	G->vr_am_loot_aid = G->TRUE_;
	// vr_am_loot_n = 5;
	G->vr_am_loot_n = 5.0f;
	// vr_am_classes = VR_AM_CLASSES_ALL;
	G->vr_am_classes = G->VR_AM_CLASSES_ALL_;
	// vr_am_takes_ranged = 1;
	G->vr_am_takes_ranged = 1.0f;
	// vr_am_fit_scale = '1 1 1';
	G->vr_am_fit_scale = glm::vec3 (1.0f, 1.0f, 1.0f);
	// vr_am_fit_shift = '0 0 0';
	G->vr_am_fit_shift = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_am_back_lo = '93 95 0';   // (its back at the waist, x -8.9 / -8.0, z 5.3, standing)
	G->vr_am_back_lo = glm::vec3 (93.0f, 95.0f, 0.0f);
	// vr_am_back_hi = '160 162 0'; // (... at the shoulder blades, x -6.2, z 14.8)
	G->vr_am_back_hi = glm::vec3 (160.0f, 162.0f, 0.0f);
	// vr_am_anchor = 148;
	G->vr_am_anchor = 148.0f;
	// vr_am_anchor_at = '-0.1 0 19.3';
	G->vr_am_anchor_at = glm::vec3 (-0.100000001f, 0.0f, 19.2999992f);
	// (its shoulders, arm and rest grips: VR_AM_GruntArms)
	VR_AM_GruntArms ();
	// vr_am_eye = '3 0 22'; // (its rig's head bone, 0.41 up from its base: the dazzle's eyes, its shield's aim)
	G->vr_am_eye = glm::vec3 (3.0f, 0.0f, 22.0f);
	// vr_am_gun_fw = '0.394 0.888 -0.235';
	G->vr_am_gun_fw = glm::vec3 (0.393999994f, 0.888000011f, -0.234999999f);
	// vr_am_range = 1;
	G->vr_am_range = 1.0f;
	// vr_am_range_threat = 1.5;
	G->vr_am_range_threat = 1.5f;
	// };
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
		ternary = G->VR_ATT_DAGGER_;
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
	return (k == G->VR_ATT_DAGGER_) || adKnight (k);
}

// vr_armedmon.qc:424
float VR_AM_HasSpell (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_HasSpell);
	// VR_AM_Row(m.vr_ag_kind);
	qc::VR_AM_Row (E (m)->vr_ag_kind);
	// return vr_am_spell != SUB_Null;
	return G->vr_am_spell != G->SUB_Null;
}

// vr_armedmon.qc:431
glm::vec3 VR_AM_Hand (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Hand);
	glm::vec3 h, v0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vector h = modelvertex(g, vr_am_hand_x) + modelvertex(g, vr_am_hand_y) + modelvertex(g, vr_am_hand_z);
	v0 = qc::modelvertex (g_, G->vr_am_hand.x);
	v0 = v0 + qc::modelvertex (g_, G->vr_am_hand.y);
	h = v0 + qc::modelvertex (g_, G->vr_am_hand.z);
	// return h * (1 / 3);
	return h * 0.333333343f;
}

// vr_armedmon.qc:437
glm::vec3 VR_AM_GunRear (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_GunRear);
	glm::vec3 v0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// return (modelvertex(g, vr_am_gun_rear_x) + modelvertex(g, vr_am_gun_rear_y)) * 0.5;
	v0 = qc::modelvertex (g_, G->vr_am_gun_rear.x);
	v0 = v0 + qc::modelvertex (g_, G->vr_am_gun_rear.y);
	return v0 * 0.5f;
}

// vr_armedmon.qc:442
glm::vec3 VR_AM_GunMuzzle (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_GunMuzzle);
	glm::vec3 v0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// return (modelvertex(g, vr_am_gun_muzzle_x) + modelvertex(g, vr_am_gun_muzzle_y)) * 0.5;
	v0 = qc::modelvertex (g_, G->vr_am_gun_muzzle.x);
	v0 = v0 + qc::modelvertex (g_, G->vr_am_gun_muzzle.y);
	return v0 * 0.5f;
}

// vr_armedmon.qc:447
glm::vec3 VR_AM_GunUp (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_GunUp);
	glm::vec3 v0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// return modelvertex(g, vr_am_gun_roll_x) - modelvertex(g, vr_am_gun_roll_y);
	v0 = qc::modelvertex (g_, G->vr_am_gun_roll.x);
	v0 = v0 - qc::modelvertex (g_, G->vr_am_gun_roll.y);
	return v0;
}

// vr_armedmon.qc:454
glm::vec3 VR_AM_Fit (Ent g_, glm::vec3 l)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Fit);
	glm::vec3 o;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// o_x = l_x * vr_am_fit_scale_x + vr_am_fit_shift_x;
	o.x = (l.x * G->vr_am_fit_scale.x) + G->vr_am_fit_shift.x;
	// o_y = l_y * vr_am_fit_scale_y + vr_am_fit_shift_y;
	o.y = (l.y * G->vr_am_fit_scale.y) + G->vr_am_fit_shift.y;
	// o_z = l_z * vr_am_fit_scale_z + vr_am_fit_shift_z;
	o.z = (l.z * G->vr_am_fit_scale.z) + G->vr_am_fit_shift.z;
	// return o;
	return o;
}

// vr_armedmon.qc:474
void VR_AM_Anim (Ent self, float a, float i, game::Fn next)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Anim);
	float f, t0;
	// VR_AM_Row(self.vr_ag_kind);
	qc::VR_AM_Row (self->vr_ag_kind);
	// float f = vr_am_f_take + i;
	f = G->vr_am_f_take + i;
	// if(a == VR_AM_A_RUN)         { f = vr_am_f_run + i; }
	if (a == G->cVR_OffHand)
	{
		f = G->vr_am_f_run + i;
		// else if(a == VR_AM_A_ATK)
	}
	else if (a == G->TRUE_)
	{
		// f = vr_am_f_atk + i;
		f = G->vr_am_f_atk + i;
		// if(vr_am_atk_stand && cvar_hget(cvarh_vr_agrunt_atk_stand))
		if (G->vr_am_atk_stand != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_atk_stand);
		}
		if (G->vr_am_atk_stand && F (OFS_RETURN))
		{
			// f = VR_AM_StandFrame(self, i); // (vr_agrunt_atk_stand: its legs and hips stand, its posed arms aim and fire)
			f = qc::VR_AM_StandFrame (self, i);
		}
		// else if(a == VR_AM_A_SHOVE)  { f = vr_am_f_shove + i; }
	}
	else if (a == G->VR_ATT_DAGGER_)
	{
		f = G->vr_am_f_shove + i;
		// else if(a == VR_AM_A_RELOAD) { f = vr_am_f_reload + i - floor(i / vr_am_n_reload) * vr_am_n_reload; }
	}
	else if (a == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		t0 = G->vr_am_f_reload + i;
		f = t0 - (qbi::floor (i / G->vr_am_n_reload) * G->vr_am_n_reload);
	}
	// self.frame = f;
	self.set (&qfields::frame, f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = next;
	self.set (&qfields::think, next);
	// };
}

// vr_armedmon.qc:494
float VR_AM_RunStep (Ent self, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_RunStep);
	// float(float i) VR_AM_RunStep = { VR_AM_Row(self.vr_ag_kind); return vr_am_rund[i]; };
	qc::VR_AM_Row (self->vr_ag_kind);
	return (qc::ArrayGet_vr_am_rund (i), F (OFS_RETURN));
}

// vr_armedmon.qc:498
float VR_AM_StandFrame (Ent g_, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_StandFrame);
	float t0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// return vr_am_f_stand + n - floor(n / vr_am_n_stand) * vr_am_n_stand;
	t0 = G->vr_am_f_stand + n;
	return t0 - (qbi::floor (n / G->vr_am_n_stand) * G->vr_am_n_stand);
}

// vr_armedmon.qc:505
float VR_AM_Holds (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Holds);
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// return (vr_am_classes & (1 << c)) != 0;
	F (OFS_RETURN) = qbi::floor (bi::pow (2.0f, c));
	return (float)((int)G->vr_am_classes & (int)F (OFS_RETURN)) != 0.0f;
}

// vr_armedmon.qc:512
float VR_AM_Takes (Ent g_, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Takes);
	float c, ranged, t0;
	int ternary;
	// float c = VR_AG_Class(wid);
	c = qc::VR_AG_Class (wid);
	// if(!VR_AM_Holds(g, c))
	t0 = qc::VR_AM_Holds (g_, c);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float ranged = vr_am_takes_ranged == VR_AM_TAKES_KNIGHTS
	// ? (cvar_hget(cvarh_vr_agknight_ranged_pickup) || cvar_hget(cvarh_vr_run_rangedknights)) : vr_am_takes_ranged;
	if (G->vr_am_takes_ranged == G->VR_ATT_DAGGER_)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agknight_ranged_pickup);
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
	ranged = QF (ternary);
	// return c == VR_AG_CLASS_MELEE || ranged || g.vr_ag_born_ranged;
	return ((c == 1.0f) || ranged) || E (g_)->vr_ag_born_ranged;
}

// vr_armedmon.qc:526
game::Str VR_AM_Pain (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Pain);
	int ternary;
	bool t0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// return random() < 0.5 ? vr_am_pain1 : vr_am_pain2;
	t0 = qbi::random () < 0.5f;
	if (t0)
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
namespace qct
{
void ArrayGet_vr_am_rund ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_am_rund (F (OFS_PARM0));
}
void VR_AM_AfterLoad ()
{
	float* const qg = qcvm->globals;
	qc::VR_AM_AfterLoad ();
	QCPP_DONEG ();
}
void VR_AM_Row ()
{
	float* const qg = qcvm->globals;
	qc::VR_AM_Row (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AM_Resolve ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_Resolve (F (OFS_PARM0));
}
void VR_AM_PoseKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_PoseKind (F (OFS_PARM0));
}
void VR_AM_KnightBody ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_KnightBody (F (OFS_PARM0));
}
void VR_AM_HasSpell ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_HasSpell (Ent (I (OFS_PARM0)));
}
void VR_AM_Hand ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AM_Hand (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AM_GunRear ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AM_GunRear (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AM_GunMuzzle ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AM_GunMuzzle (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AM_GunUp ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AM_GunUp (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AM_Fit ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AM_Fit (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_AM_Anim ()
{
	float* const qg = qcvm->globals;
	qc::VR_AM_Anim (game::self (), F (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_AM_RunStep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_RunStep (game::self (), F (OFS_PARM0));
}
void VR_AM_StandFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_StandFrame (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AM_Holds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_Holds (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AM_Takes ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_Takes (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AM_Pain ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AM_Pain (Ent (I (OFS_PARM0))).id ();
}
} // namespace qct
