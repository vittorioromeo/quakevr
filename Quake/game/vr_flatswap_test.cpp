// vr_flatswap_test.cpp -- the game code of QuakeC's vr_flatswap_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_flatswap_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FSW_To = 4542;
constexpr int VR_FSW_Weapon = 4543;
constexpr int VR_FSW_Holds = 4544;
constexpr int VR_FSW_HoldName = 4545;
constexpr int VR_FSW_StripWeapon = 4546;
constexpr int VR_FSW_Brick = 4547;
constexpr int VR_FSW_Give = 4548;
constexpr int VR_FSW_SetHands = 4549;
constexpr int VR_FSW_DropAll = 4550;
constexpr int VR_FSW_Press = 4551;
constexpr int VR_FSW_End = 4552;
constexpr int VR_FSW_Weapons = 4553;
constexpr int VR_FSW_MeleeWeapon = 4554;
constexpr int VR_FSW_MeleeKind = 4555;
constexpr int VR_FSW_PressWatched = 4556;
constexpr int VR_FSW_Watched = 4557;
constexpr int VR_FSW_Melee = 4558;
constexpr int VR_FSW_Things = 4559;
constexpr int VR_FSW_Strip = 4560;
constexpr int VR_FSW_ClipCaseName = 4561;
constexpr int VR_FSW_ReloadBusy = 4562;
constexpr int VR_FSW_ClipStep = 4563;
constexpr int VR_FSW_Clip = 4564;
constexpr int VR_FNK_Hol = 4565;
constexpr int VR_FNK_SetOne = 4566;
constexpr int VR_FNK_SetHolsters = 4567;
constexpr int VR_FNK_Expect = 4568;
constexpr int VR_FNK_Press = 4569;
constexpr int VR_FNK_Matches = 4570;
constexpr int VR_FNK_Step = 4571;
constexpr int VR_FSW_NumKeys = 4572;
constexpr int VR_FlatSwapTest_Frame = 4573;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm brick {60599}; // "brick"
constexpr game::StrImm case_g_s_a_hand_holds {60836}; // "case %g (%s): a hand holds the shotgun (right %g, left %g)"
constexpr game::StrImm case_g_s_s_hand_weapon {60834}; // "case %g (%s), %s hand: weapon %g's ammo kind %g (mirrored..."
constexpr game::StrImm case_g_s_the_s_hand {60835}; // "case %g (%s): the %s hand's shotgun fired with clip %g: n..."
constexpr game::StrImm drop_h {60825}; // "drop (H)"
constexpr game::StrImm drop_the_left_gun_menu {60824}; // "drop the left gun (menu)"
constexpr game::StrImm empty {57035}; // "empty"
constexpr game::StrImm flatswap_test {60864}; // "flatswap_test"
constexpr game::StrImm flatswap_test_ad_s_data_not {60806}; // "flatswap_test: AD's data not mounted: AD's melee weapons ..."
constexpr game::StrImm flatswap_test_flat_play_off_run {60865}; // "flatswap_test: flat play off: run with -flatscreenmode\n"
constexpr game::StrImm g_g_g_g_g_g {60855}; // "%g %g %g %g %g %g"
constexpr game::StrImm half_a_round_in_the_clip {60833}; // "half a round in the clip"
constexpr game::StrImm left {60612}; // "left"
constexpr game::StrImm left_gun_holstered_and_drawn {60826}; // "left gun holstered and drawn"
constexpr game::StrImm left_to_right {60811}; // "left to right"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54936}; // "-1"
constexpr game::StrImm n1_2 {54853}; // "1"
constexpr game::StrImm n1_after_the_last_the_left {60841}; // "1 after the last: the left hand empty, every weapon in it..."
constexpr game::StrImm n1_the_left_hand_draws_the {60838}; // "1: the left hand draws the first holster's shotgun"
constexpr game::StrImm n1_the_nailgun_the_right_hand {60843}; // "1: the nailgun (the right hand's shotgun skipped)"
constexpr game::StrImm n1_the_nailgun_the_shotgun_back {60839}; // "1: the nailgun, the shotgun back in its own holster"
constexpr game::StrImm n1_the_super_shotgun_holster_3 {60840}; // "1: the super shotgun (holster 3, the empty 2 passed)"
constexpr game::StrImm n1_with_a_brick_in_the {60854}; // "1 with a brick in the left hand: nothing moves, the brick..."
constexpr game::StrImm n1_with_every_holster_full_the {60851}; // "1 with every holster full: the axe and the shotgun trade"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n2_after_the_last_the_right {60845}; // "2 after the last: the right hand empty"
constexpr game::StrImm n2_the_right_hand_draws_the {60842}; // "2: the right hand draws the shotgun"
constexpr game::StrImm n2_the_super_shotgun_the_shotgun {60844}; // "2: the super shotgun, the shotgun back"
constexpr game::StrImm n2h_1_again_the_shotgun_back {60862}; // "2H, 1 again: the shotgun back in its holster, the left ha..."
constexpr game::StrImm n2h_1_the_left_hand_draws {60859}; // "2H, 1: the left hand draws the shotgun, the rocket launch..."
constexpr game::StrImm n2h_the_empty_left_hand_back {60863}; // "2H: the empty left hand back on the rocket launcher's grip"
constexpr game::StrImm n2h_the_left_hand_off_the {60861}; // "2H: the left hand off the grip with its shotgun"
constexpr game::StrImm n2h_the_rocket_launcher_in_the {60858}; // "2H: the rocket launcher in the right hand, the empty left..."
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm n4_a_thunderbolt_from_elsewhere_into {60849}; // "4: a thunderbolt from elsewhere into the left hip (the le..."
constexpr game::StrImm n4_the_nailgun_into_the_holster {60848}; // "4: the nailgun into the holster it came from"
constexpr game::StrImm n4_with_every_holster_full_nothing {60850}; // "4 with every holster full: nothing moves"
constexpr game::StrImm n5 {60847}; // "5"
constexpr game::StrImm n5_with_the_right_hand_empty {60846}; // "5 with the right hand empty: nothing moves"
constexpr game::StrImm n6 {56385}; // "6"
constexpr game::StrImm n6_the_left_hand_s_shotgun {60852}; // "6: the left hand's shotgun dropped"
constexpr game::StrImm n7 {58852}; // "7"
constexpr game::StrImm n7_the_right_hand_s_shotgun {60853}; // "7: the right hand's shotgun dropped"
constexpr game::StrImm nothing_to_change_nothing_drawn {60816}; // "nothing to change, nothing drawn"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_vr_brick1_mdl {55058}; // "progs/vr_brick1.mdl"
constexpr game::StrImm reload_swap_mid_reload {60829}; // "reload, swap mid-reload"
constexpr game::StrImm reload_then_swap {60828}; // "reload, then swap"
constexpr game::StrImm right {60611}; // "right"
constexpr game::StrImm right_gun_holstered_and_drawn {60827}; // "right gun holstered and drawn"
constexpr game::StrImm right_to_left {60809}; // "right to left"
constexpr game::StrImm s_left_g_right_g_holster {60860}; // "%s (left %g, right %g, holster 0 %g)"
constexpr game::StrImm s_right_s_left {60813}; // "%s right, %s left"
constexpr game::StrImm s_s_seen_g {60814}; // "%s: %s (seen %g)"
constexpr game::StrImm s_still_in_both_hands {60817}; // "%s: still in both hands"
constexpr game::StrImm s_the_brick_in_the_s {60820}; // "%s: the brick in the %s hand, %.1f units off it"
constexpr game::StrImm s_the_bricks_changed_hands_right {60819}; // "%s: the bricks changed hands (right %s, left %s)"
constexpr game::StrImm s_the_shotguns_changed_hands_right {60818}; // "%s: the shotguns changed hands (right %g, left %g)"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm step_g_s_left_g_right {60856}; // "step %g, %s (left %g, right %g; holsters %s)"
constexpr game::StrImm swap {57275}; // "swap"
constexpr game::StrImm swap_reload_in_the_left_swap {60831}; // "swap, reload in the left, swap back"
constexpr game::StrImm swap_the_key_drawn {60830}; // "swap (the key, drawn)"
constexpr game::StrImm swap_twice {60823}; // "swap twice"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_brick_in_both {60800}; // "the brick in both"
constexpr game::StrImm the_brick_in_the_right_hand {60822}; // "the brick in the right hand at the strip's end"
constexpr game::StrImm the_hands_meet {60815}; // "the hands meet"
constexpr game::StrImm the_right_hand_s_ammo_kind {60832}; // "the right hand's ammo kind left at none"
constexpr game::StrImm the_weapon_in_the_left_hand {60821}; // "the weapon in the left hand at the strip's end"
constexpr game::StrImm timed_out_test_g_case_g {60644}; // "timed out: test %g, case %g, state %g"
constexpr game::StrImm vr_flat_melee_2h {60807}; // "vr_flat_melee_2h"
constexpr game::StrImm vr_flat_swap_seen {52263}; // "vr_flat_swap_seen"
constexpr game::StrImm vr_flat_swap_vis_faults {52265}; // "vr_flat_swap_vis_faults"
constexpr game::StrImm vr_flatswap_test {52284}; // "vr_flatswap_test"
constexpr game::StrImm vr_flatswap_vis_report_nl {60805}; // "vr_flatswap_vis_report\n"
constexpr game::StrImm vr_mock_key_3_down_nl {60801}; // "vr_mock_key 3 down\nwait\nwait\nvr_mock_key 3 up\n"
constexpr game::StrImm vr_mock_key_s_down_nl {60837}; // "vr_mock_key %s down\nwait\nwait\nvr_mock_key %s up\n"
constexpr game::StrImm wait_nl_impulse_g_nl {60808}; // "wait\nimpulse %g\n"
constexpr game::StrImm weapon_g_now_in_the_left {60803}; // "weapon %g: now in the left hand (left %g, right %g)"
constexpr game::StrImm weapon_g_s_alone_in_the {60802}; // "weapon %g (%s) alone in the right hand: the two-handed sw..."
constexpr game::StrImm weapon_g_s_stance_g_s {60804}; // "weapon %g (%s), stance %g, %s: the weapon and both hands ..."
constexpr game::StrImm weapon_g_stance_g_back_in {60812}; // "weapon %g, stance %g: back in the right hand"
constexpr game::StrImm weapon_g_stance_g_now_in {60810}; // "weapon %g, stance %g: now in the left hand"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_flatswap_test.qc:38
void VR_FSW_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_To);
	// vr_fsw_s = s;
	G->vr_fsw_s = s;
	// vr_fsw_wait = frames;
	G->vr_fsw_wait = frames;
	// vr_fsw_t0 = time;
	G->vr_fsw_t0 = G->time;
	// };
}

// vr_flatswap_test.qc:46
float VR_FSW_Weapon (float c)
{
	const FnFrame frame (fnum::VR_FSW_Weapon);
	// if(c == 0) return WID_SHOTGUN;
	if (c == 0.0f)
	{
		return 4.0f;
	}
	// if(c == 1) return WID_SUPER_SHOTGUN;
	if (c == 1.0f)
	{
		return 5.0f;
	}
	// if(c == 2) return WID_NAILGUN;
	if (c == 2.0f)
	{
		return 6.0f;
	}
	// if(c == 3) return WID_SUPER_NAILGUN;
	if (c == 3.0f)
	{
		return 7.0f;
	}
	// if(c == 4) return WID_GRENADE_LAUNCHER;
	if (c == 4.0f)
	{
		return 8.0f;
	}
	// if(c == 5) return WID_ROCKET_LAUNCHER;
	if (c == 5.0f)
	{
		return 10.0f;
	}
	// if(c == 6) return WID_LIGHTNING;
	if (c == 6.0f)
	{
		return 11.0f;
	}
	// if(c == 7) return WID_AXE;
	if (c == 7.0f)
	{
		return 2.0f;
	}
	// if(c == 8) return WID_CHAINSAW;
	if (c == 8.0f)
	{
		return 14.0f;
	}
	// if(c == 9) return WID_CROWBAR;
	if (c == 9.0f)
	{
		return 17.0f;
	}
	// return WID_ADPLASMA;
	return 22.0f;
}

// vr_flatswap_test.qc:64
float VR_FSW_Holds (float c, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_Holds);
	float ternary, ternary_77502, ternary_77503, ternary_77504;
	// if(c == 0) return h == cVR_MainHand ? 1 : 2;
	if (c == 0.0f)
	{
		if (h == qk::cVR_MainHand)
		{
			ternary = 1.0f;
			return ternary;
		}
		ternary = 2.0f;
		return ternary;
	}
	// if(c == 1) return h == cVR_MainHand ? 2 : 1;
	if (c == 1.0f)
	{
		if (h == qk::cVR_MainHand)
		{
			ternary_77502 = 2.0f;
			return ternary_77502;
		}
		ternary_77502 = 1.0f;
		return ternary_77502;
	}
	// if(c == 2) return 2;
	if (c == 2.0f)
	{
		return 2.0f;
	}
	// if(c == 3) return h == cVR_MainHand ? 2 : 0;
	if (c == 3.0f)
	{
		if (h == qk::cVR_MainHand)
		{
			ternary_77503 = 2.0f;
			return ternary_77503;
		}
		ternary_77503 = 0.0f;
		return ternary_77503;
	}
	// if(c == 4) return h == cVR_MainHand ? 0 : 2;
	if (c == 4.0f)
	{
		if (h == qk::cVR_MainHand)
		{
			ternary_77504 = 0.0f;
			return ternary_77504;
		}
		ternary_77504 = 2.0f;
		return ternary_77504;
	}
	// if(c == 5) return 1;
	if (c == 5.0f)
	{
		return 1.0f;
	}
	// return 3;
	return 3.0f;
}

// vr_flatswap_test.qc:75
Str VR_FSW_HoldName (float x)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_HoldName);
	int ternary, ternary_77501, ternary_77502;
	// return x == 0 ? "empty" : x == 1 ? "shotgun" : x == 2 ? "brick" : "the brick in both";
	if (x == 0.0f)
	{
		ternary = qstr::empty.id ();
		return Str (ternary);
	}
	if (x == 1.0f)
	{
		ternary_77501 = qstr::shotgun.id ();
	}
	else
	{
		if (x == 2.0f)
		{
			ternary_77502 = qstr::brick.id ();
		}
		else
		{
			ternary_77502 = qstr::the_brick_in_both.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_flatswap_test.qc:82
float VR_FSW_StripWeapon (float ask)
{
	const FnFrame frame (fnum::VR_FSW_StripWeapon);
	// if(ask == 11) return WID_ROCKET_LAUNCHER;
	if (ask == 11.0f)
	{
		return 10.0f;
	}
	// if(ask == 12) return WID_SUPER_SHOTGUN;
	if (ask == 12.0f)
	{
		return 5.0f;
	}
	// if(ask == 13) return WID_NAILGUN;
	if (ask == 13.0f)
	{
		return 6.0f;
	}
	// if(ask == 14) return WID_AXE;
	if (ask == 14.0f)
	{
		return 2.0f;
	}
	// if(ask == 16) return WID_GRENADE_LAUNCHER;
	if (ask == 16.0f)
	{
		return 8.0f;
	}
	// if(ask == 17) return WID_ADPLASMA;
	if (ask == 17.0f)
	{
		return 22.0f;
	}
	// return WID_SHOTGUN;
	return 4.0f;
}

// vr_flatswap_test.qc:93
Ent VR_FSW_Brick (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_Brick);
	int oldself, b;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// setorigin(b, VRGetEntHandPos(p, xHand));
	bi::setorigin (Ent (b),
	               (E (p)->handpos * float (xHand != qk::cVR_OffHand)) +
	                   (E (p)->offhandpos * float (xHand == qk::cVR_OffHand)));
	// b.model = "progs/vr_brick1.mdl";
	Ent (b).set (&qfields::model, qstr::progs_vr_brick1_mdl);
	// self = b;
	G->self = Ent (b);
	// vr_debris_piece();
	qc::vr_debris_piece (game::self ());
	// self = p;
	G->self = p;
	// VR_Carry_Start(p, xHand, b);
	qc::VR_Carry_Start (p, xHand, Ent (b));
	// self = oldself;
	G->self = Ent (oldself);
	// return b;
	return Ent (b);
}

// vr_flatswap_test.qc:107
void VR_FSW_Give (Ent p, float xHand, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_Give);
	float ternary;
	// entity oldself = self;
	// self = p;
	const SelfScope selfScope (p);
	// VRGiveEntWeapon(p, xHand, xWid, 0, xWid == WID_FIST ? 0 : WeaponIdToBaseClipSize(xWid));
	if (xWid == 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qc::WeaponIdToBaseClipSize (xWid);
	}
	qc::VRGiveEntWeapon (p, xHand, xWid, 0.0f, ternary);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor (game::self (), xHand);
	// self = oldself;
	// };
}

// vr_flatswap_test.qc:117
void VR_FSW_SetHands (Ent p, float m, float o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_SetHands);
	float ternary, ternary_77503;
	// VR_FSW_Give(p, cVR_MainHand, m == 1 ? WID_SHOTGUN : WID_FIST);
	if (m == 1.0f)
	{
		ternary = 4.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	qc::VR_FSW_Give (p, 1.0f, ternary);
	// VR_FSW_Give(p, cVR_OffHand, o == 1 ? WID_SHOTGUN : WID_FIST);
	if (o == 1.0f)
	{
		ternary_77503 = 4.0f;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	qc::VR_FSW_Give (p, 0.0f, ternary_77503);
	// p.ammo_shells = 50;
	p.set (&qfields::ammo_shells, 50.0f);
	// vr_fsw_bm = world;
	G->vr_fsw_bm = G->world;
	// vr_fsw_bo = world;
	G->vr_fsw_bo = G->world;
	// if(m == 2 || m == 3)
	if ((m == 2.0f) || (m == 3.0f))
	{
		// vr_fsw_bm = VR_FSW_Brick(p, cVR_MainHand);
		G->vr_fsw_bm = qc::VR_FSW_Brick (p, qk::cVR_MainHand);
	}
	// if(o == 2)
	if (o == 2.0f)
	{
		// vr_fsw_bo = VR_FSW_Brick(p, cVR_OffHand);
		G->vr_fsw_bo = qc::VR_FSW_Brick (p, qk::cVR_OffHand);
	}
	// if(m == 3)
	if (m == 3.0f)
	{
		// VR_Hand_Take(p, cVR_OffHand, vr_fsw_bm);
		qc::VR_Hand_Take (p, qk::cVR_OffHand, G->vr_fsw_bm);
		// vr_fsw_bm.carry_2h = TRUE;
		G->vr_fsw_bm.set (&qfields::carry_2h, 1.0f);
		// carry2h(vr_fsw_bm, p, TRUE);
		bi::carry2h (G->vr_fsw_bm, p, 1.0f);
	}
	// };
}

// vr_flatswap_test.qc:141
void VR_FSW_DropAll (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_DropAll);
	float i, t0;
	int b, ternary;
	// for(i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 2.0f))
			break;
		// b = i == 0 ? vr_fsw_bm : vr_fsw_bo;
		if (i == 0.0f)
		{
			ternary = G->vr_fsw_bm.ofs ();
		}
		else
		{
			ternary = G->vr_fsw_bo.ofs ();
		}
		b = ternary;
		// if(b == world)
		if (b == G->world.ofs ())
		{
			// continue;
			// if(VR_Carry_Held(p, cVR_MainHand) == b)
		}
		else
		{
			t0 = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs () == b;
			if (QI (t0))
			{
				// VR_Hand_Release(p, cVR_MainHand, "test");
				qc::VR_Hand_Release (p, qk::cVR_MainHand, qstr::test);
			}
			// if(VR_Carry_Held(p, cVR_OffHand) == b)
			t0 = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs () == b;
			if (QI (t0))
			{
				// VR_Hand_Release(p, cVR_OffHand, "test");
				qc::VR_Hand_Release (p, qk::cVR_OffHand, qstr::test);
			}
			// b.carry_2h = FALSE;
			Ent (b).set (&qfields::carry_2h, 0.0f);
			// VR_Carry_Loose(b);
			qc::VR_Carry_Loose (Ent (b));
			// remove(b);
			bi::remove (Ent (b));
			// }
		}
		i = i + 1.0f;
	}
	// vr_fsw_bm = world;
	G->vr_fsw_bm = G->world;
	// vr_fsw_bo = world;
	G->vr_fsw_bo = G->world;
	// VR_FSW_Give(p, cVR_MainHand, WID_FIST);
	qc::VR_FSW_Give (p, qk::cVR_MainHand, 0.0f);
	// VR_FSW_Give(p, cVR_OffHand, WID_FIST);
	qc::VR_FSW_Give (p, qk::cVR_OffHand, 0.0f);
	// };
}

// vr_flatswap_test.qc:170
void VR_FSW_Press ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_Press);
	// cvar_set("vr_flat_swap_seen", "-1");
	bi::cvar_set (qstr::vr_flat_swap_seen, qstr::n1);
	// localcmd("vr_mock_key 3 down\nwait\nwait\nvr_mock_key 3 up\n");
	bi::localcmd (qstr::vr_mock_key_3_down_nl);
	// };
}

// vr_flatswap_test.qc:176
void VR_FSW_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_End);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_fsw_on = 0;
	G->vr_fsw_on = 0.0f;
	// cvar_set("vr_flatswap_test", "0");
	bi::cvar_set (qstr::vr_flatswap_test, qstr::n0);
	// };
}

// vr_flatswap_test.qc:184
void VR_FSW_Weapons (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_Weapons);
	float w, seen, om, oo, t0, t4;
	int t5;
	// float w = VR_FSW_Weapon(vr_fsw_case);
	w = qc::VR_FSW_Weapon (G->vr_fsw_case);
	// if(vr_fsw_s == 0)
	if (G->vr_fsw_s == 0.0f)
	{
		// if(vr_fsw_case >= VR_FSW_WEAPON_CASES)
		if (G->vr_fsw_case >= qk::VR_FSW_WEAPON_CASES)
		{
			// VR_FSW_End();
			qc::VR_FSW_End ();
			// return;
			return;
		}
		// VR_FSW_Give(p, cVR_MainHand, w);
		qc::VR_FSW_Give (p, qk::cVR_MainHand, w);
		// VR_FSW_Give(p, cVR_OffHand, WID_FIST);
		qc::VR_FSW_Give (p, qk::cVR_OffHand, 0.0f);
		// VR_FSW_To(1, 72); // (a second: drawn, the free hand on its grip or beside it)
		qc::VR_FSW_To (1.0f, 72.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 1)
	if (G->vr_fsw_s == 1.0f)
	{
		// VR_FSW_Press();
		qc::VR_FSW_Press ();
		// VR_FSW_To(2, 6);
		qc::VR_FSW_To (2.0f, 6.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 2)
	if (G->vr_fsw_s == 2.0f)
	{
		// float seen = cvar_hget(cvarh_vr_flat_swap_seen);
		seen = qbi::cvar_hget (G->cvarh_vr_flat_swap_seen);
		// VR_Test_Check(seen == 2, sprintf("weapon %g (%s) alone in the right hand: the two-handed swap (release, pass, attach; seen %g)",
		t0 = seen == 2.0f;
		// w, WeaponNameOf(w, 0), seen));
		I (OFS_RETURN) = qc::WeaponNameOf (w, 0.0f).id ();
		bi::sprintf (qstr::weapon_g_s_alone_in_the, w, F (OFS_RETURN), seen);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_FSW_To(3, 60); // (0.1 + 0.1 + 0.1 s and the answer: well inside 60 frames)
		qc::VR_FSW_To (3.0f, 60.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 3)
	if (G->vr_fsw_s == 3.0f)
	{
		// float om = VRGetEntWeapon(p, cVR_MainHand);
		t0 = E (p)->weapon;
		om = t0 + (E (p)->weapon2 * 0.0f);
		// float oo = VRGetEntWeapon(p, cVR_OffHand);
		t4 = E (p)->weapon2;
		oo = (E (p)->weapon * 0.0f) + t4;
		// VR_Test_Check(oo == w && om == WID_FIST, sprintf("weapon %g: now in the left hand (left %g, right %g)", w, oo, om));
		t5 = QI ((oo == w) && (om == 0.0f));
		bi::sprintf (qstr::weapon_g_now_in_the_left, w, oo, om);
		qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
		// VR_FSW_Give(p, cVR_OffHand, WID_FIST);
		qc::VR_FSW_Give (p, qk::cVR_OffHand, 0.0f);
		// vr_fsw_case = vr_fsw_case + 1;
		G->vr_fsw_case = G->vr_fsw_case + 1.0f;
		// VR_FSW_To(0, 4);
		qc::VR_FSW_To (0.0f, 4.0f);
		// return;
		return;
	}
	// };
}

// vr_flatswap_test.qc:232
float VR_FSW_MeleeWeapon (float c)
{
	const FnFrame frame (fnum::VR_FSW_MeleeWeapon);
	// if(c == 0) return WID_AXE;
	if (c == 0.0f)
	{
		return 2.0f;
	}
	// if(c == 1) return WID_MJOLNIR;
	if (c == 1.0f)
	{
		return 3.0f;
	}
	// if(c == 2) return WID_SWORD;
	if (c == 2.0f)
	{
		return 13.0f;
	}
	// if(c == 3) return WID_CROWBAR;
	if (c == 3.0f)
	{
		return 17.0f;
	}
	// if(c == 4) return WID_SUPERAXE;
	if (c == 4.0f)
	{
		return 18.0f;
	}
	// if(c == 5) return WID_CHAINSAW;
	if (c == 5.0f)
	{
		return 14.0f;
	}
	// return WID_SWORD;
	return 13.0f;
}

// vr_flatswap_test.qc:244
float VR_FSW_MeleeKind (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_MeleeKind);
	// if(c == 6) return VR_ADMELEE_FURY;
	if (c == 6.0f)
	{
		return qk::VR_ADMELEE_FURY;
	}
	// if(c == 7) return VR_ADMELEE_DKNIGHT;
	if (c == 7.0f)
	{
		return qk::VR_ADMELEE_DKNIGHT;
	}
	// if(c == 8) return VR_ADMELEE_ZKNIGHT;
	if (c == 8.0f)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(c == 9) return VR_ADMELEE_DGUARD;
	if (c == 9.0f)
	{
		return qk::VR_ADMELEE_DGUARD;
	}
	// if(c == 10) return VR_ADMELEE_HAMMER;
	if (c == 10.0f)
	{
		return qk::VR_ADMELEE_HAMMER;
	}
	// if(c == 11) return VR_ADMELEE_MACE;
	if (c == 11.0f)
	{
		return qk::VR_ADMELEE_MACE;
	}
	// return 0;
	return 0.0f;
}

// vr_flatswap_test.qc:257
void VR_FSW_PressWatched ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_PressWatched);
	// cvar_set("vr_flat_swap_vis_faults", "-1");
	bi::cvar_set (qstr::vr_flat_swap_vis_faults, qstr::n1);
	// VR_FSW_Press();
	qc::VR_FSW_Press ();
	// };
}

// vr_flatswap_test.qc:264
float VR_FSW_Watched (float w, Str way)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_Watched);
	float faults, t0;
	// float faults = cvar_hget(cvarh_vr_flat_swap_vis_faults);
	faults = qbi::cvar_hget (G->cvarh_vr_flat_swap_vis_faults);
	// if(faults < 0)
	if (faults < 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Test_Check(faults == 0, sprintf("weapon %g (%s), stance %g, %s: the weapon and both hands seen every frame (%g faulty frames)",
	t0 = faults == 0.0f;
	// w, WeaponNameOf(w, 0), vr_fsw_stance, way, faults));
	I (OFS_RETURN) = qc::WeaponNameOf (w, 0.0f).id ();
	bi::sprintf (qstr::weapon_g_s_stance_g_s, w, F (OFS_RETURN), G->vr_fsw_stance, way, faults);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(faults != 0)
	if (faults != 0.0f)
	{
		// localcmd("vr_flatswap_vis_report\n");
		bi::localcmd (qstr::vr_flatswap_vis_report_nl);
	}
	// return TRUE;
	return 1.0f;
}

// vr_flatswap_test.qc:280
void VR_FSW_Melee (Ent p, float first)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_Melee);
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float t6 = F (77510); // (read before written on a path: the VM's slot)
	float w, kind, ternary, t0, t2, t4, t7, t10;
	int t11 = I (86082); // (read before written on a path: the VM's slot)
	int t3;
	// vr_fsw_case = max(vr_fsw_case, first);
	G->vr_fsw_case = qbi::max_ (G->vr_fsw_case, first);
	// float w = VR_FSW_MeleeWeapon(vr_fsw_case);
	w = qc::VR_FSW_MeleeWeapon (G->vr_fsw_case);
	// float kind = VR_FSW_MeleeKind(vr_fsw_case);
	kind = qc::VR_FSW_MeleeKind (G->vr_fsw_case);
	// if(vr_fsw_s == 0)
	if (G->vr_fsw_s == 0.0f)
	{
		// if(vr_fsw_case >= VR_FSW_MELEE_CASES || (kind && !cvar_hget(cvarh_vr_ad_mounted)))
		t0 = G->vr_fsw_case >= qk::VR_FSW_MELEE_CASES;
		if (!QI (t0))
		{
			t1 = kind != 0.0f;
			if (QI (t1))
			{
				t1 = !qbi::cvar_hget (G->cvarh_vr_ad_mounted);
			}
			t1 = kind && t1;
		}
		if (t0 || t1)
		{
			// if(kind)
			if (kind != 0.0f)
			{
				// bprint("flatswap_test: AD's data not mounted: AD's melee weapons not tried\n");
				bi::bprint (qstr::flatswap_test_ad_s_data_not);
			}
			// cvar_set("vr_flat_melee_2h", "1");
			bi::tune_set (qstr::vr_flat_melee_2h, qstr::n1_2);
			// VR_FSW_End();
			qc::VR_FSW_End ();
			// return;
			return;
		}
		// cvar_set("vr_flat_melee_2h", ftos(vr_fsw_stance));
		bi::tune_set (qstr::vr_flat_melee_2h, Str (QI (bi::ftos (G->vr_fsw_stance).bits ())));
		// VR_FSW_Give(p, cVR_OffHand, WID_FIST);
		qc::VR_FSW_Give (p, qk::cVR_OffHand, 0.0f);
		// if(kind)
		if (kind != 0.0f)
		{
			// VR_ADMelee_Ensure(kind);
			qc::VR_ADMelee_Ensure (kind);
			// VR_ADMelee_Hand(p, cVR_MainHand, VR_ADMelee_Flags(kind));
			F (OFS_RETURN) = qc::VR_ADMelee_Flags (kind);
			qc::VR_ADMelee_Hand (p, qk::cVR_MainHand, F (OFS_RETURN));
			// else
			// localcmd(sprintf("wait\nimpulse %g\n", 150 + w));
		}
		else
		{
			bi::localcmd (bi::sprintf (qstr::wait_nl_impulse_g_nl, 150.0f + w));
			// VR_FSW_To(1, 72); // (a second: drawn, the stance taken)
		}
		qc::VR_FSW_To (1.0f, 72.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 1)
	if (G->vr_fsw_s == 1.0f)
	{
		// VR_FSW_PressWatched();
		qc::VR_FSW_PressWatched ();
		// VR_FSW_To(2, 0);
		qc::VR_FSW_To (2.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 2)
	if (G->vr_fsw_s == 2.0f)
	{
		// if(!VR_FSW_Watched(w, "right to left"))
		t0 = qc::VR_FSW_Watched (w, qstr::right_to_left);
		if (!QI (t0))
		{
			// return;
			return;
		}
		// VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == w && VRGetEntWeapon(p, cVR_MainHand) == WID_FIST,
		t2 = E (p)->weapon2;
		t3 = QI (((E (p)->weapon * 0.0f) + t2) == w);
		if (t3)
		{
			t4 = E (p)->weapon;
			t6 = (t4 + (E (p)->weapon2 * 0.0f)) == 0.0f;
		}
		t3 = QI (QF (t3) && t6);
		// sprintf("weapon %g, stance %g: now in the left hand", w, vr_fsw_stance));
		bi::sprintf (qstr::weapon_g_stance_g_now_in, w, G->vr_fsw_stance);
		qc::VR_Test_Check (QF (t3), Str (QI (F (OFS_RETURN))));
		// VR_FSW_PressWatched();
		qc::VR_FSW_PressWatched ();
		// VR_FSW_To(3, 0);
		qc::VR_FSW_To (3.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 3)
	if (G->vr_fsw_s == 3.0f)
	{
		// if(!VR_FSW_Watched(w, "left to right"))
		t3 = QI (qc::VR_FSW_Watched (w, qstr::left_to_right));
		if (!t3)
		{
			// return;
			return;
		}
		// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == w && VRGetEntWeapon(p, cVR_OffHand) == WID_FIST,
		t3 = QI (E (p)->weapon);
		t7 = (QF (t3) + (E (p)->weapon2 * 0.0f)) == w;
		if (QI (t7))
		{
			t10 = E (p)->weapon2;
			t11 = QI (((E (p)->weapon * 0.0f) + t10) == 0.0f);
		}
		t7 = t7 && QF (t11);
		// sprintf("weapon %g, stance %g: back in the right hand", w, vr_fsw_stance));
		bi::sprintf (qstr::weapon_g_stance_g_back_in, w, G->vr_fsw_stance);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// vr_fsw_stance = vr_fsw_stance ? 0 : 1; // (each weapon: the stance off, then on)
		if (G->vr_fsw_stance != 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		G->vr_fsw_stance = ternary;
		// if(!vr_fsw_stance)
		if (!QI (G->vr_fsw_stance))
		{
			// vr_fsw_case = vr_fsw_case + 1;
			G->vr_fsw_case = G->vr_fsw_case + 1.0f;
		}
		// VR_FSW_To(0, 4);
		qc::VR_FSW_To (0.0f, 4.0f);
		// return;
		return;
	}
	// };
}

// vr_flatswap_test.qc:350
void VR_FSW_Things (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_Things);
	float t6 = F (77533); // (read before written on a path: the VM's slot)
	float m, o, seen, want, ternary, wm, wo, h, hand, ternary_77517, d, t0, t4;
	int what, ternary_77506, tm, to, wantM, ternary_77512, wantO, ternary_77514, b, ternary_77520, t5;
	// float m = VR_FSW_Holds(vr_fsw_case, cVR_MainHand);
	m = qc::VR_FSW_Holds (G->vr_fsw_case, qk::cVR_MainHand);
	// float o = VR_FSW_Holds(vr_fsw_case, cVR_OffHand);
	o = qc::VR_FSW_Holds (G->vr_fsw_case, qk::cVR_OffHand);
	// string what = sprintf("%s right, %s left", VR_FSW_HoldName(m), VR_FSW_HoldName(o));
	I (OFS_RETURN) = qc::VR_FSW_HoldName (m).id ();
	t0 = F (OFS_RETURN);
	I (OFS_RETURN) = qc::VR_FSW_HoldName (o).id ();
	what = bi::sprintf (qstr::s_right_s_left, t0, F (OFS_RETURN)).id ();
	// if(vr_fsw_s == 0)
	if (G->vr_fsw_s == 0.0f)
	{
		// if(vr_fsw_case >= VR_FSW_THING_CASES)
		if (G->vr_fsw_case >= qk::VR_FSW_THING_CASES)
		{
			// VR_FSW_End();
			qc::VR_FSW_End ();
			// return;
			return;
		}
		// VR_FSW_SetHands(p, m, o);
		qc::VR_FSW_SetHands (p, m, o);
		// VR_FSW_To(1, 36); // (half a second: the hands' stats, the bricks drawn in them)
		qc::VR_FSW_To (1.0f, 36.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 1)
	if (G->vr_fsw_s == 1.0f)
	{
		// VR_FSW_Press();
		qc::VR_FSW_Press ();
		// VR_FSW_To(2, 6);
		qc::VR_FSW_To (2.0f, 6.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 2)
	if (G->vr_fsw_s == 2.0f)
	{
		// float seen = cvar_hget(cvarh_vr_flat_swap_seen);
		seen = qbi::cvar_hget (G->cvarh_vr_flat_swap_seen);
		// float want = m == 3 ? 0 : 1;
		if (m == 3.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		want = ternary;
		// VR_Test_Check(seen == want, sprintf("%s: %s (seen %g)", what, want ? "the hands meet" : "nothing to change, nothing drawn", seen));
		t0 = seen == want;
		if (want != 0.0f)
		{
			ternary_77506 = qstr::the_hands_meet.id ();
		}
		else
		{
			ternary_77506 = qstr::nothing_to_change_nothing_drawn.id ();
		}
		bi::sprintf (qstr::s_s_seen_g, what, ternary_77506, seen);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_FSW_To(3, 60);
		qc::VR_FSW_To (3.0f, 60.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 3)
	if (G->vr_fsw_s == 3.0f)
	{
		// float wm = VRGetEntWeapon(p, cVR_MainHand) == WID_SHOTGUN;
		t0 = E (p)->weapon;
		wm = (t0 + (E (p)->weapon2 * 0.0f)) == 4.0f;
		// float wo = VRGetEntWeapon(p, cVR_OffHand) == WID_SHOTGUN;
		t4 = E (p)->weapon2;
		wo = ((E (p)->weapon * 0.0f) + t4) == 4.0f;
		// entity tm = VR_Carry_Held(p, cVR_MainHand);
		tm = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs ();
		// entity to = VR_Carry_Held(p, cVR_OffHand);
		to = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
		// if(m == 3)
		if (m == 3.0f)
		{
			// VR_Test_Check(tm == vr_fsw_bm && to == vr_fsw_bm, sprintf("%s: still in both hands", what));
			t5 = QI ((tm == G->vr_fsw_bm.ofs ()) && (to == G->vr_fsw_bm.ofs ()));
			bi::sprintf (qstr::s_still_in_both_hands, what);
			qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
			// else
			// entity wantM = o == 2 ? vr_fsw_bo : world;
		}
		else
		{
			if (o == 2.0f)
			{
				ternary_77512 = G->vr_fsw_bo.ofs ();
			}
			else
			{
				ternary_77512 = G->world.ofs ();
			}
			wantM = ternary_77512;
			// entity wantO = m == 2 ? vr_fsw_bm : world;
			if (m == 2.0f)
			{
				ternary_77514 = G->vr_fsw_bm.ofs ();
			}
			else
			{
				ternary_77514 = G->world.ofs ();
			}
			wantO = ternary_77514;
			// VR_Test_Check(wm == (o == 1) && wo == (m == 1), sprintf("%s: the shotguns changed hands (right %g, left %g)", what, wm, wo));
			t5 = QI (wm == (o == 1.0f));
			if (t5)
			{
				t6 = wo == (m == 1.0f);
			}
			t5 = QI (QF (t5) && t6);
			bi::sprintf (qstr::s_the_shotguns_changed_hands_right, what, wm, wo);
			qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(tm == wantM && to == wantO, sprintf("%s: the bricks changed hands (right %s, left %s)", what,
			t5 = QI ((tm == wantM) && (to == wantO));
			// tm.classname, to.classname));
			bi::sprintf (qstr::s_the_bricks_changed_hands_right, what, E (tm)->classname.bits (), E (to)->classname.bits ());
			qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
			// for(h = 0; h < 2; h++)
			h = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(h < 2.0f))
					break;
				// float hand = h == 0 ? cVR_OffHand : cVR_MainHand;
				if (h == 0.0f)
				{
					ternary_77517 = 0.0f;
				}
				else
				{
					ternary_77517 = qk::cVR_MainHand;
				}
				hand = ternary_77517;
				// entity b = VR_Carry_Held(p, hand);
				b = qc::VR_Carry_Held (p, hand).ofs ();
				// if(b == world)
				if (b == G->world.ofs ())
				{
					// continue;
					// float d = vlen(b.origin - VRGetEntHandPos(p, hand));
				}
				else
				{
					d = qbi::vlen (E (b)->origin - ((E (p)->handpos * float (hand != qk::cVR_OffHand)) +
					                                (E (p)->offhandpos * float (hand == qk::cVR_OffHand))));
					// VR_Test_Check(d < 16, sprintf("%s: the brick in the %s hand, %.1f units off it", what, hand == cVR_MainHand ? "right" : "left", d));
					t6 = d < 16.0f;
					if (hand == qk::cVR_MainHand)
					{
						ternary_77520 = qstr::right.id ();
					}
					else
					{
						ternary_77520 = qstr::left.id ();
					}
					bi::sprintf (qstr::s_the_brick_in_the_s, what, ternary_77520, d);
					qc::VR_Test_Check (t6, Str (QI (F (OFS_RETURN))));
					// }
				}
				h = h + 1.0f;
			}
			// VR_FSW_DropAll(p);
		}
		qc::VR_FSW_DropAll (p);
		// vr_fsw_case = vr_fsw_case + 1;
		G->vr_fsw_case = G->vr_fsw_case + 1.0f;
		// VR_FSW_To(0, 4);
		qc::VR_FSW_To (0.0f, 4.0f);
		// return;
		return;
	}
	// };
}

// vr_flatswap_test.qc:420
void VR_FSW_Strip (Ent p, float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_Strip);
	float ternary, ternary_77502, t2;
	int t3;
	// if(vr_fsw_s == 0)
	if (G->vr_fsw_s == 0.0f)
	{
		// VR_FSW_Give(p, cVR_MainHand, VR_FSW_StripWeapon(ask));
		F (OFS_RETURN) = qc::VR_FSW_StripWeapon (ask);
		qc::VR_FSW_Give (p, qk::cVR_MainHand, F (OFS_RETURN));
		// VR_FSW_Give(p, cVR_OffHand, WID_FIST);
		qc::VR_FSW_Give (p, qk::cVR_OffHand, 0.0f);
		// vr_fsw_bm = world;
		G->vr_fsw_bm = G->world;
		// vr_fsw_bo = world;
		G->vr_fsw_bo = G->world;
		// if(ask == 15)
		if (ask == 15.0f)
		{
			// vr_fsw_bo = VR_FSW_Brick(p, cVR_OffHand);
			G->vr_fsw_bo = qc::VR_FSW_Brick (p, qk::cVR_OffHand);
		}
		// vr_fsw_shot = 0;
		G->vr_fsw_shot = 0.0f;
		// VR_FSW_To(1, 72);
		qc::VR_FSW_To (1.0f, 72.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 1)
	if (G->vr_fsw_s == 1.0f)
	{
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// VR_FSW_Press();
		qc::VR_FSW_Press ();
		// VR_FSW_To(2, 3);
		qc::VR_FSW_To (2.0f, 3.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 2)
	if (G->vr_fsw_s == 2.0f)
	{
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// vr_fsw_shot = vr_fsw_shot + 1;
		G->vr_fsw_shot = G->vr_fsw_shot + 1.0f;
		// VR_FSW_To(vr_fsw_shot >= 6 ? 3 : 2, vr_fsw_shot >= 6 ? 36 : 5);
		if (G->vr_fsw_shot >= 6.0f)
		{
			ternary = 3.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		if (G->vr_fsw_shot >= 6.0f)
		{
			ternary_77502 = 36.0f;
		}
		else
		{
			ternary_77502 = 5.0f;
		}
		qc::VR_FSW_To (ternary, ternary_77502);
		// return;
		return;
	}
	// if(vr_fsw_s == 3)
	if (G->vr_fsw_s == 3.0f)
	{
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == VR_FSW_StripWeapon(ask), "the weapon in the left hand at the strip's end");
		t2 = E (p)->weapon2;
		t3 = QI ((E (p)->weapon * 0.0f) + t2);
		qc::VR_Test_Check (float (QF (t3) == qc::VR_FSW_StripWeapon (ask)), qstr::the_weapon_in_the_left_hand);
		// if(ask == 15)
		if (ask == 15.0f)
		{
			// VR_Test_Check(VR_Carry_Held(p, cVR_MainHand) == vr_fsw_bo, "the brick in the right hand at the strip's end");
			I (OFS_RETURN) = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs ();
			qc::VR_Test_Check (float (I (OFS_RETURN) == G->vr_fsw_bo.ofs ()), qstr::the_brick_in_the_right_hand);
		}
		// VR_FSW_To(4, 4);
		qc::VR_FSW_To (4.0f, 4.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 4)
	if (G->vr_fsw_s == 4.0f)
	{
		// VR_FSW_End();
		qc::VR_FSW_End ();
		// return;
		return;
	}
	// };
}

// vr_flatswap_test.qc:480
Str VR_FSW_ClipCaseName (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_ClipCaseName);
	// if(c == 0) return "swap";
	if (c == 0.0f)
	{
		return qstr::swap;
	}
	// if(c == 1) return "swap twice";
	if (c == 1.0f)
	{
		return qstr::swap_twice;
	}
	// if(c == 2) return "drop the left gun (menu)";
	if (c == 2.0f)
	{
		return qstr::drop_the_left_gun_menu;
	}
	// if(c == 3) return "drop (H)";
	if (c == 3.0f)
	{
		return qstr::drop_h;
	}
	// if(c == 4) return "left gun holstered and drawn";
	if (c == 4.0f)
	{
		return qstr::left_gun_holstered_and_drawn;
	}
	// if(c == 5) return "right gun holstered and drawn";
	if (c == 5.0f)
	{
		return qstr::right_gun_holstered_and_drawn;
	}
	// if(c == 6) return "reload, then swap";
	if (c == 6.0f)
	{
		return qstr::reload_then_swap;
	}
	// if(c == 7) return "reload, swap mid-reload";
	if (c == 7.0f)
	{
		return qstr::reload_swap_mid_reload;
	}
	// if(c == 8) return "swap (the key, drawn)";
	if (c == 8.0f)
	{
		return qstr::swap_the_key_drawn;
	}
	// if(c == 9) return "swap, reload in the left, swap back";
	if (c == 9.0f)
	{
		return qstr::swap_reload_in_the_left_swap;
	}
	// if(c == 10) return "the right hand's ammo kind left at none";
	if (c == 10.0f)
	{
		return qstr::the_right_hand_s_ammo_kind;
	}
	// return "half a round in the clip";
	return qstr::half_a_round_in_the_clip;
}

// vr_flatswap_test.qc:496
float VR_FSW_ReloadBusy (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_ReloadBusy);
	float t0;
	// return VR_FlatReload_Busy(p, cVR_MainHand) || VR_FlatReload_Busy(p, cVR_OffHand);
	t0 = qc::VR_FlatReload_Busy (p, qk::cVR_MainHand);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_FlatReload_Busy (p, 0.0f);
	}
	return t0 || F (OFS_RETURN);
}

// vr_flatswap_test.qc:502
float VR_FSW_ClipStep (Ent p, float c, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_ClipStep);
	float i, ternary, t0, t1;
	int oself;
	// if(c == 0 || c == 1) { if(k == 1 || (c == 1 && k == 2)) { p.impulse = 48; return TRUE; } return FALSE; }
	t1 = c == 1.0f;
	if ((c == 0.0f) || t1)
	{
		t0 = k == 1.0f;
		if (!QI (t0))
		{
			t1 = (c == 1.0f) && (k == 2.0f);
		}
		if (t0 || t1)
		{
			p.set (&qfields::impulse, 48.0f);
			return 1.0f;
		}
		return 0.0f;
	}
	// if(c == 2) { if(k == 1) { p.impulse = 78; return TRUE; } return FALSE; }
	if (c == 2.0f)
	{
		if (k == 1.0f)
		{
			p.set (&qfields::impulse, 78.0f);
			return 1.0f;
		}
		return 0.0f;
	}
	// if(c == 3) { if(k == 1) { p.impulse = 47; return TRUE; } return FALSE; }
	if (c == 3.0f)
	{
		if (k == 1.0f)
		{
			p.set (&qfields::impulse, 47.0f);
			return 1.0f;
		}
		return 0.0f;
	}
	// if(c == 4 || c == 5)
	if ((c == 4.0f) || (c == 5.0f))
	{
		// if(k == 1)
		if (k == 1.0f)
		{
			// entity oself = self;
			oself = G->self.ofs ();
			// self = p;
			G->self = p;
			// vr_fsw_hs = -1;
			G->vr_fsw_hs = -1.0f;
			// for(float i = 0; i < 6 && vr_fsw_hs < 0; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!((i < 6.0f) && (G->vr_fsw_hs < 0.0f)))
					break;
				// if(getHolsterWeapon(VR_FlatHolster_Hotspot(i)) == WID_FIST) { vr_fsw_hs = i; }
				t0 = qc::getHolsterWeapon (game::self (), qc::VR_FlatHolster_Hotspot (i)) == 0.0f;
				if (QI (t0))
				{
					G->vr_fsw_hs = i;
				}
				// }
				i = i + 1.0f;
			}
			// self = oself;
			G->self = Ent (oself);
		}
		// if(k <= 2 && vr_fsw_hs >= 0) { p.impulse = 60 + 3 * vr_fsw_hs + (c == 4 ? 0 : 2); return TRUE; }
		if ((k <= 2.0f) && (G->vr_fsw_hs >= 0.0f))
		{
			t0 = 60.0f + (3.0f * G->vr_fsw_hs);
			if (c == 4.0f)
			{
				ternary = 0.0f;
			}
			else
			{
				ternary = 2.0f;
			}
			p.set (&qfields::impulse, t0 + ternary);
			return 1.0f;
		}
		// return FALSE;
		return 0.0f;
	}
	// if(c == 6) { if(k == 1) { p.impulse = 55; return TRUE; } if(k == 2) { p.impulse = 48; return TRUE; } return FALSE; }
	if (c == 6.0f)
	{
		if (k == 1.0f)
		{
			p.set (&qfields::impulse, 55.0f);
			return 1.0f;
		}
		if (k == 2.0f)
		{
			p.set (&qfields::impulse, 48.0f);
			return 1.0f;
		}
		return 0.0f;
	}
	// if(c == 7) { if(k == 1) { p.impulse = 55; return TRUE; } if(k == 2) { p.impulse = 48; return TRUE; } return FALSE; }
	if (c == 7.0f)
	{
		if (k == 1.0f)
		{
			p.set (&qfields::impulse, 55.0f);
			return 1.0f;
		}
		if (k == 2.0f)
		{
			p.set (&qfields::impulse, 48.0f);
			return 1.0f;
		}
		return 0.0f;
	}
	// if(c == 8) { if(k == 1) { VR_FSW_Press(); return TRUE; } return FALSE; }
	if (c == 8.0f)
	{
		if (k == 1.0f)
		{
			qc::VR_FSW_Press ();
			return 1.0f;
		}
		return 0.0f;
	}
	// if(c == 10) { if(k == 1) { p.currentammo = AID_NONE; return TRUE; } return FALSE; }
	if (c == 10.0f)
	{
		if (k == 1.0f)
		{
			p.set (&qfields::currentammo, 0.0f);
			return 1.0f;
		}
		return 0.0f;
	}
	// if(c == 11) { if(k == 1) { WeaponInst_SetClip(p.weaponinst, 0.5); return TRUE; } return FALSE; }
	if (c == 11.0f)
	{
		if (k == 1.0f)
		{
			qc::WeaponInst_SetClip (E (p)->weaponinst, 0.5f);
			return 1.0f;
		}
		return 0.0f;
	}
	// if(k == 1 || k == 3) { p.impulse = 48; return TRUE; }
	if ((k == 1.0f) || (k == 3.0f))
	{
		p.set (&qfields::impulse, 48.0f);
		return 1.0f;
	}
	// if(k == 2) { p.impulse = 55; return TRUE; }
	if (k == 2.0f)
	{
		p.set (&qfields::impulse, 55.0f);
		return 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_flatswap_test.qc:533
void VR_FSW_Clip (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_Clip);
	float c, k, acted, settle, fired, j, h, ternary, w, want, mirror, ternary_77513, c0, short0, c1, c1want,
	    ternary_77519, t0, t1, t8, t9, t13, t14, t15;
	int os, ternary_77514, ternary_77520;
	// float c = vr_fsw_case;
	c = G->vr_fsw_case;
	// if(vr_fsw_s == 0)
	if (G->vr_fsw_s == 0.0f)
	{
		// if(c >= VR_FSW_CLIP_CASES)
		if (c >= qk::VR_FSW_CLIP_CASES)
		{
			// VR_FSW_End();
			qc::VR_FSW_End ();
			// return;
			return;
		}
		// entity oself = self;
		// self = p;
		{
			const SelfScope selfScope (p);
			// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 0);
			qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 4.0f, 0.0f, 0.0f);
			// W_SetCurrentAmmoFor(cVR_MainHand);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
			// VRGiveEntWeapon(p, cVR_OffHand, WID_FLAREGUN, 0, 0);
			qc::VRGiveEntWeapon (p, qk::cVR_OffHand, 30.0f, 0.0f, 0.0f);
			// W_SetCurrentAmmoFor(cVR_OffHand);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
			// self = oself;
		}
		// p.ammo_shells = 20;
		p.set (&qfields::ammo_shells, 20.0f);
		// VR_FSW_To(1, 20);
		qc::VR_FSW_To (1.0f, 20.0f);
		// return;
		return;
	}
	// if(vr_fsw_s >= 1 && vr_fsw_s <= 3)
	if ((G->vr_fsw_s >= 1.0f) && (G->vr_fsw_s <= 3.0f))
	{
		// if(VR_FSW_ReloadBusy(p) && !(c == 7 && vr_fsw_s == 2))
		t0 = qc::VR_FSW_ReloadBusy (p);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !((c == 7.0f) && (G->vr_fsw_s == 2.0f));
		}
		if (t0 && t1)
		{
			// return; // (the trip's end; FAIL "timed out" past VR_FSW_GIVEUP)
			return;
		}
		// float k = vr_fsw_s;
		k = G->vr_fsw_s;
		// float acted = VR_FSW_ClipStep(p, c, k);
		acted = qc::VR_FSW_ClipStep (p, c, k);
		// float settle = 4;
		settle = 4.0f;
		// if(c == 8) { settle = 60; } // (the drawn swap: 0.3 s and its answer)
		if (c == 8.0f)
		{
			settle = 60.0f;
		}
		// if(c == 7 && k == 1) { settle = 8; } // (the trip under way)
		if ((c == 7.0f) && (k == 1.0f))
		{
			settle = 8.0f;
		}
		// if(acted) { VR_FSW_To(vr_fsw_s + 1, settle); }
		if (acted != 0.0f)
		{
			qc::VR_FSW_To (G->vr_fsw_s + 1.0f, settle);
			// return;
			return;
		}
		// else      { VR_FSW_To(4, 0); }
		qc::VR_FSW_To (4.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 4)
	if (G->vr_fsw_s == 4.0f)
	{
		// if(VR_FSW_ReloadBusy(p))
		t0 = qc::VR_FSW_ReloadBusy (p) != 0.0f;
		if (QI (t0))
		{
			// return;
			return;
		}
		// entity os = self;
		os = G->self.ofs ();
		// self = p;
		G->self = p;
		// float fired = 0;
		fired = 0.0f;
		// for(float j = 0; j < 2; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < 2.0f))
				break;
			// float h = j == 0 ? cVR_MainHand : cVR_OffHand;
			if (j == 0.0f)
			{
				ternary = qk::cVR_MainHand;
			}
			else
			{
				ternary = 0.0f;
			}
			h = ternary;
			// float w = VRGetEntWeapon(p, h);
			w = (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand));
			// float want = WeaponIdToAmmoId(w, VRGetEntWeaponFlags(p, h));
			want = qc::WeaponIdToAmmoId (w,
			                             (E (p)->weaponflags * (h != qk::cVR_OffHand)) +
			                                 (E (p)->weaponflags2 * (h == qk::cVR_OffHand)));
			// float mirror = h == cVR_MainHand ? p.currentammo : p.currentammo2;
			if (h == qk::cVR_MainHand)
			{
				ternary_77513 = E (p)->currentammo;
			}
			else
			{
				ternary_77513 = E (p)->currentammo2;
			}
			mirror = ternary_77513;
			// if(c != 10)
			if (c != 10.0f)
			{
				// VR_Test_Check(mirror == want, sprintf("case %g (%s), %s hand: weapon %g's ammo kind %g (mirrored %g)", c,
				t8 = mirror == want;
				// VR_FSW_ClipCaseName(c), h == cVR_MainHand ? "right" : "left", w, want, mirror));
				I (OFS_RETURN) = qc::VR_FSW_ClipCaseName (c).id ();
				t9 = F (OFS_RETURN);
				if (h == qk::cVR_MainHand)
				{
					ternary_77514 = qstr::right.id ();
				}
				else
				{
					ternary_77514 = qstr::left.id ();
				}
				bi::sprintf (qstr::case_g_s_s_hand_weapon, c, t9, ternary_77514, w, want, mirror);
				qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
			}
			// if(w != WID_SHOTGUN)
			if (w != 4.0f)
			{
				// continue;
				// fired++;
			}
			else
			{
				fired = fired + 1.0f;
				// float c0 = VRGetEntWeaponClip(p, h);
				c0 = qc::VRGetEntWeaponClip (p, h);
				// float short0 = vr_clip_short;
				short0 = G->vr_clip_short;
				// p.attack_finished = 0;
				p.set (&qfields::attack_finished, 0.0f);
				// p.offhand_attack_finished = 0;
				p.set (&qfields::offhand_attack_finished, 0.0f);
				// if(h == cVR_MainHand) { W_Attack(); } else { W_OffHandAttack(); }
				if (h == qk::cVR_MainHand)
				{
					qc::W_Attack ();
				}
				else
				{
					qc::W_OffHandAttack ();
					// float c1 = VRGetEntWeaponClip(p, h);
				}
				c1 = qc::VRGetEntWeaponClip (p, h);
				// float c1want = c0 >= 1 ? c0 - 1 : c0; // (a round fired, or a dry click, the clip as it was)
				if (c0 >= 1.0f)
				{
					ternary_77519 = c0 - 1.0f;
				}
				else
				{
					ternary_77519 = c0;
				}
				c1want = ternary_77519;
				// VR_Test_Check(c1 == c1want && vr_clip_short == short0, sprintf("case %g (%s): the %s hand's shotgun fired with clip %g: now %g, %g shots unpaid",
				t8 = (c1 == c1want) && (G->vr_clip_short == short0);
				// c, VR_FSW_ClipCaseName(c), h == cVR_MainHand ? "right" : "left", c0, c1, vr_clip_short - short0));
				I (OFS_RETURN) = qc::VR_FSW_ClipCaseName (c).id ();
				t9 = F (OFS_RETURN);
				if (h == qk::cVR_MainHand)
				{
					ternary_77520 = qstr::right.id ();
				}
				else
				{
					ternary_77520 = qstr::left.id ();
				}
				bi::sprintf (qstr::case_g_s_the_s_hand, c, t9, ternary_77520, c0, c1, G->vr_clip_short - short0);
				qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
				// }
			}
			j = j + 1.0f;
		}
		// self = os;
		G->self = Ent (os);
		// VR_Test_Check(fired > 0, sprintf("case %g (%s): a hand holds the shotgun (right %g, left %g)", c,
		t8 = fired > 0.0f;
		// VR_FSW_ClipCaseName(c), VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeapon(p, cVR_OffHand)));
		t14 = qc::VR_FSW_ClipCaseName (c).bits ();
		t9 = E (p)->weapon;
		t15 = t9 + (E (p)->weapon2 * 0.0f);
		t13 = E (p)->weapon2;
		bi::sprintf (qstr::case_g_s_a_hand_holds, c, t14, t15, (E (p)->weapon * 0.0f) + t13);
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		// VR_FSW_Give(p, cVR_MainHand, WID_FIST);
		qc::VR_FSW_Give (p, qk::cVR_MainHand, 0.0f);
		// VR_FSW_Give(p, cVR_OffHand, WID_FIST);
		qc::VR_FSW_Give (p, qk::cVR_OffHand, 0.0f);
		// vr_fsw_case = c + 1;
		G->vr_fsw_case = c + 1.0f;
		// VR_FSW_To(0, 30); // (the shot's animation out)
		qc::VR_FSW_To (0.0f, 30.0f);
		// return;
		return;
	}
	// };
}

// vr_flatswap_test.qc:634
float VR_FNK_Hol (Ent p, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FNK_Hol);
	float w;
	// entity os = self;
	// self = p;
	const SelfScope selfScope (p);
	// float w = getHolsterWeapon(VR_FlatHolster_Hotspot(i));
	w = qc::getHolsterWeapon (game::self (), qc::VR_FlatHolster_Hotspot (i));
	// self = os;
	// return w;
	return w;
}

// vr_flatswap_test.qc:643
void VR_FNK_SetOne (Ent p, float i, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FNK_SetOne);
	int inst;
	// entity os = self;
	// self = p;
	const SelfScope selfScope (p);
	// entity inst = world;
	inst = G->world.ofs ();
	// if(wid != WID_FIST)
	if (wid != 0.0f)
	{
		// VR_WeaponUtil_EntAddWeapon(p, wid);
		qc::VR_WeaponUtil_EntAddWeapon (p, wid);
		// inst = WeaponInst_New(WeaponIdToBaseClipSize(wid));
		inst = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (wid)).ofs ();
	}
	// VR_FlatHolster_Set(VR_FlatHolster_Hotspot(i), wid, 0, inst);
	qc::VR_FlatHolster_Set (game::self (), qc::VR_FlatHolster_Hotspot (i), wid, 0.0f, Ent (inst));
	// self = os;
	// };
}

// vr_flatswap_test.qc:657
void VR_FNK_SetHolsters (Ent p, float a, float b, float c, float d, float e, float f)
{
	const FnFrame frame (fnum::VR_FNK_SetHolsters);
	// VR_FNK_SetOne(p, 0, a);
	qc::VR_FNK_SetOne (p, 0.0f, a);
	// VR_FNK_SetOne(p, 1, b);
	qc::VR_FNK_SetOne (p, 1.0f, b);
	// VR_FNK_SetOne(p, 2, c);
	qc::VR_FNK_SetOne (p, 2.0f, c);
	// VR_FNK_SetOne(p, 3, d);
	qc::VR_FNK_SetOne (p, 3.0f, d);
	// VR_FNK_SetOne(p, 4, e);
	qc::VR_FNK_SetOne (p, 4.0f, e);
	// VR_FNK_SetOne(p, 5, f);
	qc::VR_FNK_SetOne (p, 5.0f, f);
	// };
}

// vr_flatswap_test.qc:668
void VR_FNK_Expect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FNK_Expect);
	float l = F (OFS_PARM0);
	float r = F (OFS_PARM1);
	float a = F (OFS_PARM2);
	float b = F (OFS_PARM3);
	float c = F (OFS_PARM4);
	float d = F (OFS_PARM5);
	float e = F (OFS_PARM6);
	float f = F (OFS_PARM7);
	int what;
	// void(float l, float r, float a, float b, float c, float d, float e, float f, string what) VR_FNK_Expect =
	what = QI (F (54559));
	// vr_fnk_wl = l;
	G->vr_fnk_wl = l;
	// vr_fnk_wr = r;
	G->vr_fnk_wr = r;
	// vr_fnk_e0 = a;
	G->vr_fnk_e0 = a;
	// vr_fnk_e1 = b;
	G->vr_fnk_e1 = b;
	// vr_fnk_e2 = c;
	G->vr_fnk_e2 = c;
	// vr_fnk_e3 = d;
	G->vr_fnk_e3 = d;
	// vr_fnk_e4 = e;
	G->vr_fnk_e4 = e;
	// vr_fnk_e5 = f;
	G->vr_fnk_e5 = f;
	// vr_fnk_what = what;
	G->vr_fnk_what = game::Str (what);
	// };
	QCPP_DONE ();
	return;
}

// vr_flatswap_test.qc:681
void VR_FNK_Press (Str key)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FNK_Press);
	// vr_fnk_base = vr_flatholster_keys + vr_flatholster_drops;
	G->vr_fnk_base = G->vr_flatholster_keys + G->vr_flatholster_drops;
	// localcmd(sprintf("vr_mock_key %s down\nwait\nwait\nvr_mock_key %s up\n", key, key));
	bi::localcmd (bi::sprintf (qstr::vr_mock_key_s_down_nl, key, key));
	// };
}

// vr_flatswap_test.qc:687
float VR_FNK_Matches (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FNK_Matches);
	float t6 = F (86121); // (read before written on a path: the VM's slot)
	float t2, t4;
	int t3;
	// return VRGetEntWeapon(p, cVR_OffHand) == vr_fnk_wl && VRGetEntWeapon(p, cVR_MainHand) == vr_fnk_wr &&
	t2 = E (p)->weapon2;
	t3 = QI (((E (p)->weapon * 0.0f) + t2) == G->vr_fnk_wl);
	if (t3)
	{
		t4 = E (p)->weapon;
		t6 = (t4 + (E (p)->weapon2 * 0.0f)) == G->vr_fnk_wr;
	}
	t3 = QI (QF (t3) && t6);
	if (t3)
	{
		// VR_FNK_Hol(p, 0) == vr_fnk_e0 && VR_FNK_Hol(p, 1) == vr_fnk_e1 && VR_FNK_Hol(p, 2) == vr_fnk_e2 &&
		F (OFS_RETURN) = qc::VR_FNK_Hol (p, 0.0f);
		t6 = F (OFS_RETURN) == G->vr_fnk_e0;
	}
	t3 = QI (QF (t3) && t6);
	if (t3)
	{
		F (OFS_RETURN) = qc::VR_FNK_Hol (p, 1.0f);
		t6 = F (OFS_RETURN) == G->vr_fnk_e1;
	}
	t3 = QI (QF (t3) && t6);
	if (t3)
	{
		F (OFS_RETURN) = qc::VR_FNK_Hol (p, 2.0f);
		t6 = F (OFS_RETURN) == G->vr_fnk_e2;
	}
	t3 = QI (QF (t3) && t6);
	if (t3)
	{
		// VR_FNK_Hol(p, 3) == vr_fnk_e3 && VR_FNK_Hol(p, 4) == vr_fnk_e4 && VR_FNK_Hol(p, 5) == vr_fnk_e5;
		F (OFS_RETURN) = qc::VR_FNK_Hol (p, 3.0f);
		t6 = F (OFS_RETURN) == G->vr_fnk_e3;
	}
	t3 = QI (QF (t3) && t6);
	if (t3)
	{
		F (OFS_RETURN) = qc::VR_FNK_Hol (p, 4.0f);
		t6 = F (OFS_RETURN) == G->vr_fnk_e4;
	}
	t3 = QI (QF (t3) && t6);
	if (t3)
	{
		F (OFS_RETURN) = qc::VR_FNK_Hol (p, 5.0f);
		t6 = F (OFS_RETURN) == G->vr_fnk_e5;
	}
	return QF (t3) && t6;
}

// vr_flatswap_test.qc:695
void VR_FNK_Step (Ent p, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FNK_Step);
	float S_, N_, X_, F_, T_;
	// float S = WID_SHOTGUN;
	S_ = 4.0f;
	// float N = WID_NAILGUN;
	N_ = 6.0f;
	// float X = WID_SUPER_SHOTGUN;
	X_ = 5.0f;
	// float F = WID_FIST;
	F_ = 0.0f;
	// float T = WID_LIGHTNING;
	T_ = 11.0f;
	// if(k == 0)
	if (k == 0.0f)
	{
		// VR_FSW_Give(p, cVR_MainHand, F);
		qc::VR_FSW_Give (p, qk::cVR_MainHand, F_);
		// VR_FSW_Give(p, cVR_OffHand, F);
		qc::VR_FSW_Give (p, qk::cVR_OffHand, F_);
		// VR_FNK_SetHolsters(p, S, N, F, X, F, F);
		qc::VR_FNK_SetHolsters (p, S_, N_, F_, X_, F_, F_);
		// VR_FNK_Expect(S, F, F, N, F, X, F, F, "1: the left hand draws the first holster's shotgun");
		I (54559) = qstr::n1_the_left_hand_draws_the.id ();
		QCALL (qc::VR_FNK_Expect, S_, F_, F_, N_, F_, X_, F_, F_);
		// VR_FNK_Press("1");
		qc::VR_FNK_Press (qstr::n1_2);
	}
	// if(k == 1) { VR_FNK_Expect(N, F, S, F, F, X, F, F, "1: the nailgun, the shotgun back in its own holster"); VR_FNK_Press("1"); }
	if (k == 1.0f)
	{
		I (54559) = qstr::n1_the_nailgun_the_shotgun_back.id ();
		QCALL (qc::VR_FNK_Expect, N_, F_, S_, F_, F_, X_, F_, F_);
		qc::VR_FNK_Press (qstr::n1_2);
	}
	// if(k == 2) { VR_FNK_Expect(X, F, S, N, F, F, F, F, "1: the super shotgun (holster 3, the empty 2 passed)"); VR_FNK_Press("1"); }
	if (k == 2.0f)
	{
		I (54559) = qstr::n1_the_super_shotgun_holster_3.id ();
		QCALL (qc::VR_FNK_Expect, X_, F_, S_, N_, F_, F_, F_, F_);
		qc::VR_FNK_Press (qstr::n1_2);
	}
	// if(k == 3) { VR_FNK_Expect(F, F, S, N, F, X, F, F, "1 after the last: the left hand empty, every weapon in its holster"); VR_FNK_Press("1"); }
	if (k == 3.0f)
	{
		I (54559) = qstr::n1_after_the_last_the_left.id ();
		QCALL (qc::VR_FNK_Expect, F_, F_, S_, N_, F_, X_, F_, F_);
		qc::VR_FNK_Press (qstr::n1_2);
	}
	// if(k == 4) { VR_FNK_Expect(F, S, F, N, F, X, F, F, "2: the right hand draws the shotgun"); VR_FNK_Press("2"); }
	if (k == 4.0f)
	{
		I (54559) = qstr::n2_the_right_hand_draws_the.id ();
		QCALL (qc::VR_FNK_Expect, F_, S_, F_, N_, F_, X_, F_, F_);
		qc::VR_FNK_Press (qstr::n2);
	}
	// if(k == 5) { VR_FNK_Expect(N, S, F, F, F, X, F, F, "1: the nailgun (the right hand's shotgun skipped)"); VR_FNK_Press("1"); }
	if (k == 5.0f)
	{
		I (54559) = qstr::n1_the_nailgun_the_right_hand.id ();
		QCALL (qc::VR_FNK_Expect, N_, S_, F_, F_, F_, X_, F_, F_);
		qc::VR_FNK_Press (qstr::n1_2);
	}
	// if(k == 6) { VR_FNK_Expect(N, X, S, F, F, F, F, F, "2: the super shotgun, the shotgun back"); VR_FNK_Press("2"); }
	if (k == 6.0f)
	{
		I (54559) = qstr::n2_the_super_shotgun_the_shotgun.id ();
		QCALL (qc::VR_FNK_Expect, N_, X_, S_, F_, F_, F_, F_, F_);
		qc::VR_FNK_Press (qstr::n2);
	}
	// if(k == 7) { VR_FNK_Expect(N, F, S, F, F, X, F, F, "2 after the last: the right hand empty"); VR_FNK_Press("2"); }
	if (k == 7.0f)
	{
		I (54559) = qstr::n2_after_the_last_the_right.id ();
		QCALL (qc::VR_FNK_Expect, N_, F_, S_, F_, F_, X_, F_, F_);
		qc::VR_FNK_Press (qstr::n2);
	}
	// if(k == 8) { VR_FNK_Expect(N, F, S, F, F, X, F, F, "5 with the right hand empty: nothing moves"); VR_FNK_Press("5"); }
	if (k == 8.0f)
	{
		I (54559) = qstr::n5_with_the_right_hand_empty.id ();
		QCALL (qc::VR_FNK_Expect, N_, F_, S_, F_, F_, X_, F_, F_);
		qc::VR_FNK_Press (qstr::n5);
	}
	// if(k == 9) { VR_FNK_Expect(F, F, S, N, F, X, F, F, "4: the nailgun into the holster it came from"); VR_FNK_Press("4"); }
	if (k == 9.0f)
	{
		I (54559) = qstr::n4_the_nailgun_into_the_holster.id ();
		QCALL (qc::VR_FNK_Expect, F_, F_, S_, N_, F_, X_, F_, F_);
		qc::VR_FNK_Press (qstr::n4);
	}
	// if(k == 10)
	if (k == 10.0f)
	{
		// VR_FSW_Give(p, cVR_OffHand, T);
		qc::VR_FSW_Give (p, qk::cVR_OffHand, T_);
		// VR_FNK_Expect(F, F, S, N, T, X, F, F, "4: a thunderbolt from elsewhere into the left hip (the left side's first free)");
		I (54559) = qstr::n4_a_thunderbolt_from_elsewhere_into.id ();
		QCALL (qc::VR_FNK_Expect, F_, F_, S_, N_, T_, X_, F_, F_);
		// VR_FNK_Press("4");
		qc::VR_FNK_Press (qstr::n4);
	}
	// if(k == 11)
	if (k == 11.0f)
	{
		// VR_FNK_SetHolsters(p, S, N, T, X, WID_GRENADE_LAUNCHER, WID_ROCKET_LAUNCHER);
		qc::VR_FNK_SetHolsters (p, S_, N_, T_, X_, 8.0f, 10.0f);
		// VR_FSW_Give(p, cVR_OffHand, WID_AXE);
		qc::VR_FSW_Give (p, qk::cVR_OffHand, 2.0f);
		// VR_FNK_Expect(WID_AXE, F, S, N, T, X, WID_GRENADE_LAUNCHER, WID_ROCKET_LAUNCHER, "4 with every holster full: nothing moves");
		I (54559) = qstr::n4_with_every_holster_full_nothing.id ();
		QCALL (qc::VR_FNK_Expect, 2.0f, F_, S_, N_, T_, X_, 8.0f, 10.0f);
		// VR_FNK_Press("4");
		qc::VR_FNK_Press (qstr::n4);
	}
	// if(k == 12)
	if (k == 12.0f)
	{
		// VR_FNK_Expect(S, F, WID_AXE, N, T, X, WID_GRENADE_LAUNCHER, WID_ROCKET_LAUNCHER, "1 with every holster full: the axe and the shotgun trade");
		I (54559) = qstr::n1_with_every_holster_full_the.id ();
		QCALL (qc::VR_FNK_Expect, S_, F_, 2.0f, N_, T_, X_, 8.0f, 10.0f);
		// VR_FNK_Press("1");
		qc::VR_FNK_Press (qstr::n1_2);
	}
	// if(k == 13)
	if (k == 13.0f)
	{
		// VR_FNK_Expect(F, F, WID_AXE, N, T, X, WID_GRENADE_LAUNCHER, WID_ROCKET_LAUNCHER, "6: the left hand's shotgun dropped");
		I (54559) = qstr::n6_the_left_hand_s_shotgun.id ();
		QCALL (qc::VR_FNK_Expect, F_, F_, 2.0f, N_, T_, X_, 8.0f, 10.0f);
		// VR_FNK_Press("6");
		qc::VR_FNK_Press (qstr::n6);
	}
	// if(k == 14)
	if (k == 14.0f)
	{
		// VR_FSW_Give(p, cVR_MainHand, S);
		qc::VR_FSW_Give (p, qk::cVR_MainHand, S_);
		// VR_FNK_Expect(F, F, WID_AXE, N, T, X, WID_GRENADE_LAUNCHER, WID_ROCKET_LAUNCHER, "7: the right hand's shotgun dropped");
		I (54559) = qstr::n7_the_right_hand_s_shotgun.id ();
		QCALL (qc::VR_FNK_Expect, F_, F_, 2.0f, N_, T_, X_, 8.0f, 10.0f);
		// VR_FNK_Press("7");
		qc::VR_FNK_Press (qstr::n7);
	}
	// if(k == 15)
	if (k == 15.0f)
	{
		// VR_FNK_SetHolsters(p, S, F, F, F, F, F);
		qc::VR_FNK_SetHolsters (p, S_, F_, F_, F_, F_, F_);
		// vr_fsw_bo = VR_FSW_Brick(p, cVR_OffHand);
		G->vr_fsw_bo = qc::VR_FSW_Brick (p, qk::cVR_OffHand);
		// VR_FNK_Expect(F, F, S, F, F, F, F, F, "1 with a brick in the left hand: nothing moves, the brick kept");
		I (54559) = qstr::n1_with_a_brick_in_the.id ();
		QCALL (qc::VR_FNK_Expect, F_, F_, S_, F_, F_, F_, F_, F_);
		// VR_FNK_Press("1");
		qc::VR_FNK_Press (qstr::n1_2);
	}
	// };
}

// vr_flatswap_test.qc:757
void VR_FSW_NumKeys (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FSW_NumKeys);
	float t0, t1, t2, t3, t4, t5, t8, t11, t13, t16;
	int hols, t12;
	// if(vr_fsw_s == 0)
	if (G->vr_fsw_s == 0.0f)
	{
		// if(vr_fsw_case >= VR_FNK_STEPS)
		if (G->vr_fsw_case >= qk::VR_FNK_STEPS)
		{
			// VR_FSW_To(10, 0);
			qc::VR_FSW_To (10.0f, 0.0f);
			// return;
			return;
		}
		// VR_FNK_Step(p, vr_fsw_case);
		qc::VR_FNK_Step (p, G->vr_fsw_case);
		// VR_FSW_To(1, 0);
		qc::VR_FSW_To (1.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 1)
	if (G->vr_fsw_s == 1.0f)
	{
		// if(vr_flatholster_keys + vr_flatholster_drops == vr_fnk_base)
		if ((G->vr_flatholster_keys + G->vr_flatholster_drops) == G->vr_fnk_base)
		{
			// return; // (the key's impulse not yet taken: the state's give-up catches one never taken)
			return;
		}
		// string hols = sprintf("%g %g %g %g %g %g", VR_FNK_Hol(p, 0), VR_FNK_Hol(p, 1), VR_FNK_Hol(p, 2), VR_FNK_Hol(p, 3),
		t0 = qc::VR_FNK_Hol (p, 0.0f);
		t1 = qc::VR_FNK_Hol (p, 1.0f);
		t2 = qc::VR_FNK_Hol (p, 2.0f);
		// VR_FNK_Hol(p, 4), VR_FNK_Hol(p, 5));
		t3 = qc::VR_FNK_Hol (p, 3.0f);
		t4 = qc::VR_FNK_Hol (p, 4.0f);
		F (OFS_RETURN) = qc::VR_FNK_Hol (p, 5.0f);
		hols = bi::sprintf (qstr::g_g_g_g_g_g, t0, t1, t2, t3, t4, F (OFS_RETURN)).id ();
		// VR_Test_Check(VR_FNK_Matches(p), sprintf("step %g, %s (left %g, right %g; holsters %s)", vr_fsw_case, vr_fnk_what,
		// VRGetEntWeapon(p, cVR_OffHand), VRGetEntWeapon(p, cVR_MainHand), hols));
		t0 = qc::VR_FNK_Matches (p);
		t3 = E (p)->weapon2;
		t5 = E (p)->weapon;
		bi::sprintf (qstr::step_g_s_left_g_right,
		             G->vr_fsw_case,
		             G->vr_fnk_what,
		             (E (p)->weapon * 0.0f) + t3,
		             t5 + (E (p)->weapon2 * 0.0f),
		             hols);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_fsw_case == 15)
		if (G->vr_fsw_case == 15.0f)
		{
			// sysitems (A Holsters 2): the holster key stows a carried thing as the headset's let-go at a holster does
			// (VR_Hand_StowAt: a brick won't go in the pack, so it is let go there); the weapons stay (checked above)
			I (OFS_RETURN) = qc::VR_Carry_Held (p, 0.0f).ofs ();
			qc::VR_Test_Check (float (I (OFS_RETURN) != G->vr_fsw_bo.ofs ()),
			                   Str::engine ("step 15: the brick stowed out of the left hand (let go at the holster)"));
			// VR_FSW_DropAll(p);
			qc::VR_FSW_DropAll (p);
		}
		// vr_fsw_case = vr_fsw_case + 1;
		G->vr_fsw_case = G->vr_fsw_case + 1.0f;
		// VR_FSW_To(0, 2);
		qc::VR_FSW_To (0.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 10)
	if (G->vr_fsw_s == 10.0f)
	{
		// VR_FSW_Give(p, cVR_OffHand, WID_FIST);
		qc::VR_FSW_Give (p, qk::cVR_OffHand, 0.0f);
		// VR_FSW_Give(p, cVR_MainHand, WID_ROCKET_LAUNCHER);
		qc::VR_FSW_Give (p, qk::cVR_MainHand, 10.0f);
		// VR_FNK_SetHolsters(p, WID_SHOTGUN, WID_FIST, WID_FIST, WID_FIST, WID_FIST, WID_FIST);
		qc::VR_FNK_SetHolsters (p, 4.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		// VR_FSW_To(11, 0);
		qc::VR_FSW_To (11.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 11)
	if (G->vr_fsw_s == 11.0f)
	{
		// if(!VRGet2HAiming(p))
		if (!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING))
		{
			// return; // (until the left hand takes the grip: the give-up if never)
			return;
		}
		// VR_Test_Check(TRUE, "2H: the rocket launcher in the right hand, the empty left on its grip");
		qc::VR_Test_Check (1.0f, qstr::n2h_the_rocket_launcher_in_the);
		// "2H, 1: the left hand draws the shotgun, the rocket launcher kept in the right");
		I (54559) = qstr::n2h_1_the_left_hand_draws.id ();
		QCALL (qc::VR_FNK_Expect, 4.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		// VR_FNK_Press("1");
		qc::VR_FNK_Press (qstr::n1_2);
		// VR_FSW_To(12, 0);
		qc::VR_FSW_To (12.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 12 || vr_fsw_s == 14)
	if ((G->vr_fsw_s == 12.0f) || (G->vr_fsw_s == 14.0f))
	{
		// if(vr_flatholster_keys + vr_flatholster_drops == vr_fnk_base)
		if ((G->vr_flatholster_keys + G->vr_flatholster_drops) == G->vr_fnk_base)
		{
			// return;
			return;
		}
		// VR_Test_Check(VR_FNK_Matches(p), sprintf("%s (left %g, right %g, holster 0 %g)", vr_fnk_what,
		// VRGetEntWeapon(p, cVR_OffHand), VRGetEntWeapon(p, cVR_MainHand), VR_FNK_Hol(p, 0)));
		t8 = qc::VR_FNK_Matches (p);
		t11 = E (p)->weapon2;
		t12 = QI ((E (p)->weapon * 0.0f) + t11);
		t13 = E (p)->weapon;
		t16 = t13 + (E (p)->weapon2 * 0.0f);
		F (OFS_RETURN) = qc::VR_FNK_Hol (p, 0.0f);
		bi::sprintf (qstr::s_left_g_right_g_holster, G->vr_fnk_what, t12, t16, F (OFS_RETURN));
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		// VR_FSW_To(vr_fsw_s + 1, 0);
		qc::VR_FSW_To (G->vr_fsw_s + 1.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 13)
	if (G->vr_fsw_s == 13.0f)
	{
		// if(VRGet2HAiming(p))
		if (!((!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) != 0.0f))
		{
			// return; // (until the left hand, holding the shotgun, is off the grip)
			return;
		}
		// VR_Test_Check(TRUE, "2H: the left hand off the grip with its shotgun");
		qc::VR_Test_Check (1.0f, qstr::n2h_the_left_hand_off_the);
		// "2H, 1 again: the shotgun back in its holster, the left hand empty");
		I (54559) = qstr::n2h_1_again_the_shotgun_back.id ();
		QCALL (qc::VR_FNK_Expect, 0.0f, 10.0f, 4.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		// VR_FNK_Press("1");
		qc::VR_FNK_Press (qstr::n1_2);
		// VR_FSW_To(14, 0);
		qc::VR_FSW_To (14.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_fsw_s == 15)
	if (G->vr_fsw_s == 15.0f)
	{
		// if(!VRGet2HAiming(p))
		if (!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING))
		{
			// return; // (until the empty left hand takes the grip again)
			return;
		}
		// VR_Test_Check(TRUE, "2H: the empty left hand back on the rocket launcher's grip");
		qc::VR_Test_Check (1.0f, qstr::n2h_the_empty_left_hand_back);
		// VR_FSW_Give(p, cVR_MainHand, WID_FIST);
		qc::VR_FSW_Give (p, qk::cVR_MainHand, 0.0f);
		// VR_FNK_SetHolsters(p, WID_FIST, WID_FIST, WID_FIST, WID_FIST, WID_FIST, WID_FIST);
		qc::VR_FNK_SetHolsters (p, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		// VR_FSW_End();
		qc::VR_FSW_End ();
		// return;
		return;
	}
	// };
}

// vr_flatswap_test.qc:849
void VR_FlatSwapTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatSwapTest_Frame);
	float ask, t0;
	int p;
	// float ask = cvar_hget(cvarh_vr_flatswap_test);
	ask = qbi::cvar_hget (G->cvarh_vr_flatswap_test);
	// if(!ask)
	if (!QI (ask))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(vr_fsw_on != ask)
	if (G->vr_fsw_on != ask)
	{
		// VR_Test_Begin("flatswap_test");
		qc::VR_Test_Begin (qstr::flatswap_test);
		// vr_fsw_on = ask;
		G->vr_fsw_on = ask;
		// vr_fsw_case = 0;
		G->vr_fsw_case = 0.0f;
		// vr_fsw_stance = 0;
		G->vr_fsw_stance = 0.0f;
		// VR_FSW_To(0, 0);
		qc::VR_FSW_To (0.0f, 0.0f);
		// if(!VR_FlatPlay(p))
		t0 = qc::VR_FlatPlay (Ent (p));
		if (!QI (t0))
		{
			// bprint("flatswap_test: flat play off: run with -flatscreenmode\n");
			bi::bprint (qstr::flatswap_test_flat_play_off_run);
		}
		// if(vr_fsw_wait > 0)
	}
	if (G->vr_fsw_wait > 0.0f)
	{
		// vr_fsw_wait = vr_fsw_wait - 1;
		G->vr_fsw_wait = G->vr_fsw_wait - 1.0f;
		// return;
		return;
	}
	// if(time - vr_fsw_t0 > VR_FSW_GIVEUP && vr_fsw_s != 0)
	if (((G->time - G->vr_fsw_t0) > qk::VR_FSW_GIVEUP) && (G->vr_fsw_s != 0.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: test %g, case %g, state %g", ask, vr_fsw_case, vr_fsw_s));
		bi::sprintf (qstr::timed_out_test_g_case_g, ask, G->vr_fsw_case, G->vr_fsw_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_FSW_End();
		qc::VR_FSW_End ();
		// return;
		return;
	}
	// if(ask == 1) { VR_FSW_Weapons(p); }
	if (ask == 1.0f)
	{
		qc::VR_FSW_Weapons (Ent (p));
	}
	// if(ask == 2) { VR_FSW_Things(p); }
	if (ask == 2.0f)
	{
		qc::VR_FSW_Things (Ent (p));
	}
	// if(ask == 3) { VR_FSW_Melee(p, 0); }
	if (ask == 3.0f)
	{
		qc::VR_FSW_Melee (Ent (p), 0.0f);
	}
	// if(ask == 4) { VR_FSW_Melee(p, 6); } // (AD's only)
	if (ask == 4.0f)
	{
		qc::VR_FSW_Melee (Ent (p), 6.0f);
	}
	// if(ask >= 406 && ask <= 411) { VR_FSW_Melee(p, ask - 400); } // (AD's from case 6..11 on: 411 the mace alone)
	if ((ask >= 406.0f) && (ask <= 411.0f))
	{
		qc::VR_FSW_Melee (Ent (p), ask - 400.0f);
	}
	// if(ask == 5) { VR_FSW_Clip(p); }
	if (ask == 5.0f)
	{
		qc::VR_FSW_Clip (Ent (p));
	}
	// if(ask == 6) { VR_FSW_NumKeys(p); } // (the holsters' number keys)
	if (ask == 6.0f)
	{
		qc::VR_FSW_NumKeys (Ent (p));
	}
	// if(ask >= 11 && ask <= 17) { VR_FSW_Strip(p, ask); }
	if ((ask >= 11.0f) && (ask <= 17.0f))
	{
		qc::VR_FSW_Strip (Ent (p), ask);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FSW_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_To (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FSW_Weapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FSW_Weapon (F (OFS_PARM0));
}
void VR_FSW_Holds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FSW_Holds (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_FSW_HoldName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FSW_HoldName (F (OFS_PARM0)).id ();
}
void VR_FSW_StripWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FSW_StripWeapon (F (OFS_PARM0));
}
void VR_FSW_Brick ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FSW_Brick (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_FSW_Give ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_Give (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_FSW_SetHands ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_SetHands (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_FSW_DropAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_DropAll (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FSW_Press ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_Press ();
	QCPP_DONEG ();
}
void VR_FSW_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_End ();
	QCPP_DONEG ();
}
void VR_FSW_Weapons ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_Weapons (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FSW_MeleeWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FSW_MeleeWeapon (F (OFS_PARM0));
}
void VR_FSW_MeleeKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FSW_MeleeKind (F (OFS_PARM0));
}
void VR_FSW_PressWatched ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_PressWatched ();
	QCPP_DONEG ();
}
void VR_FSW_Watched ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FSW_Watched (F (OFS_PARM0), Str (I (OFS_PARM1)));
}
void VR_FSW_Melee ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_Melee (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FSW_Things ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_Things (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FSW_Strip ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_Strip (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FSW_ClipCaseName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FSW_ClipCaseName (F (OFS_PARM0)).id ();
}
void VR_FSW_ReloadBusy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FSW_ReloadBusy (Ent (I (OFS_PARM0)));
}
void VR_FSW_ClipStep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FSW_ClipStep (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_FSW_Clip ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_Clip (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FNK_Hol ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FNK_Hol (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_FNK_SetOne ()
{
	float* const qg = qcvm->globals;
	qc::VR_FNK_SetOne (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_FNK_SetHolsters ()
{
	float* const qg = qcvm->globals;
	qc::VR_FNK_SetHolsters (Ent (I (OFS_PARM0)),
	                        F (OFS_PARM1),
	                        F (OFS_PARM2),
	                        F (OFS_PARM3),
	                        F (OFS_PARM4),
	                        F (OFS_PARM5),
	                        F (OFS_PARM6));
	QCPP_DONEG ();
}
void VR_FNK_Press ()
{
	float* const qg = qcvm->globals;
	qc::VR_FNK_Press (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FNK_Matches ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FNK_Matches (Ent (I (OFS_PARM0)));
}
void VR_FNK_Step ()
{
	float* const qg = qcvm->globals;
	qc::VR_FNK_Step (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FSW_NumKeys ()
{
	float* const qg = qcvm->globals;
	qc::VR_FSW_NumKeys (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FlatSwapTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatSwapTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
