// vr_pickup_test.cpp -- the game code of QuakeC's vr_pickup_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/hip.h"
#include "decls/items.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_pickup_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int tipname = 653;
constexpr int contents_name = 692;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PickupTest_Weapon = 3658;
constexpr int VR_PickupTest_SpawnFunc = 3659;
constexpr int VR_PickupTest_Print = 3660;
constexpr int VR_PickupTest_Report = 3661;
constexpr int VR_PickupTest_Row = 3662;
constexpr int VR_PickupTest_EnemyGun = 3663;
constexpr int VR_PickupTest_EnemyGuns = 3664;
constexpr int VR_PickupTest_Take = 3665;
constexpr int VR_PickupTest_View = 3666;
constexpr int VR_PickupTest_Lying = 3667;
constexpr int VR_PickupTest_Watch = 3668;
constexpr int VR_PickupTest_Float = 3669;
constexpr int VR_FgBusyTest_Busy = 3670;
constexpr int VR_FgBusyTest_Offer = 3671;
constexpr int VR_FgBusyTest_Weapons = 3672;
constexpr int VR_FgBusyTest_Run = 3673;
constexpr int VR_ClassTest_Name = 3674;
constexpr int VR_ClassTest_Wid = 3675;
constexpr int VR_ClassTest_Spawn = 3676;
constexpr int VR_ClassTest_Take = 3677;
constexpr int VR_ClassTest_Fire = 3678;
constexpr int VR_ClassTest_Run = 3679;
constexpr int VR_ClassTest_SaveSpawn = 3680;
constexpr int VR_ClassTest_SaveTake = 3681;
constexpr int VR_KeyTipTest_Start = 3682;
constexpr int VR_KeyTipTest_Frame = 3683;
constexpr int VR_TutPitTest_Start = 3684;
constexpr int VR_TutPitTest_Frame = 3685;
constexpr int VR_PalmRestTest_Start = 3686;
constexpr int VR_PalmRestTest_To = 3687;
constexpr int VR_PalmRestTest_Frame = 3688;
constexpr int VR_PalmGrabTest_To = 3689;
constexpr int VR_PalmGrabTest_Off = 3690;
constexpr int VR_PalmGrabTest_Steer = 3691;
constexpr int VR_PalmGrabTest_Gun = 3692;
constexpr int VR_PalmGrabTest_Start = 3693;
constexpr int VR_PalmGrabTest_End = 3694;
constexpr int VR_PalmGrabTest_Frame = 3695;
constexpr int VR_PickupTest_Frame = 3696;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_grunt_s_weapon {58218}; // "a grunt's weapon"
constexpr game::StrImm a_gun_s_fore_end {58232}; // "a gun's fore-end"
constexpr game::StrImm a_let_go_of_it_lies {58305}; // "(A) let go of, it lies about again"
constexpr game::StrImm a_seated_magazine {58233}; // "a seated magazine"
constexpr game::StrImm a_single_player_game_deathmatch_g {58270}; // "a single-player game (deathmatch %g, coop %g, teamplay %g)"
constexpr game::StrImm a_the_hand_closing_on_its {58304}; // "(A) the hand closing on its handle takes it by the handle..."
constexpr game::StrImm a_thing_to_force_grab_on {58228}; // "a thing to force grab on the level (and vr_forcegrab_mode 1)"
constexpr game::StrImm a_thrown_weapon {58217}; // "a thrown weapon"
constexpr game::StrImm a_tug {58234}; // "a tug"
constexpr game::StrImm a_weapon_lying {58216}; // "a weapon lying"
constexpr game::StrImm and_is_picked_up_into_the {58248}; // "and is picked up into the main hand"
constexpr game::StrImm b_the_same_the_gun_against {58308}; // "(B) the same, the gun against the hand: taken as a prop w..."
constexpr game::StrImm busy_refused_but_where_a_busy {58223}; // "busy: refused, but where a busy hand may (the water climb)"
constexpr game::StrImm busy_with_s_no_lock_on {58215}; // "busy with %s: no lock-on"
constexpr game::StrImm c_closing_12_units_over_its {58307}; // "(C) closing 12 units over its barrel, touching nothing, t..."
constexpr game::StrImm classsave {58246}; // "classsave"
constexpr game::StrImm classsave_weapon_gruntgun_s_nl {58243}; // "classsave: weapon_gruntgun %s\n"
constexpr game::StrImm classtest {58238}; // "classtest"
constexpr game::StrImm dead_g_frames_2f_s_after {58282}; // "dead %g frames (%.2f s) after the drop into the pit (at m..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fgbusy_test {58221}; // "fgbusy test"
constexpr game::StrImm flat_play_its_tip_never_let {58262}; // "flat play: its tip never let out"
constexpr game::StrImm flat_play_the_card_taken_at {58261}; // "flat play: the card taken at once (E or a touch)"
constexpr game::StrImm floatgrab_2f_s_watched_s_z {58211}; // "floatgrab: %.2f s: watched: %s, z %.1f\n"
constexpr game::StrImm free_again_locks_on_again {58235}; // "free again: locks on again"
constexpr game::StrImm free_locks_on_to_the_s {58229}; // "free: locks on to the %s"
constexpr game::StrImm hanging {58212}; // "hanging"
constexpr game::StrImm held_in_the_main_hand_its {58263}; // "held in the main hand: its tip let out at once"
constexpr game::StrImm holding_an_enemy_the_hand_over {58226}; // "holding an enemy: the hand-over only"
constexpr game::StrImm impulse_154_nl {58288}; // "impulse 154\n"
constexpr game::StrImm it_passes_through_the_open_hand {58291}; // "it passes through the open hand to the floor (%.1f units ..."
constexpr game::StrImm item_key1 {56869}; // "item_key1"
constexpr game::StrImm its_origin_in_the_level {58209}; // " (its origin in the level)"
constexpr game::StrImm its_tip_stays_let_out_shown {58268}; // "its tip stays let out (shown once: tips_seen)"
constexpr game::StrImm its_tip_waits_before_the_card {58253}; // "its tip waits before the card is out"
constexpr game::StrImm keytip_test {58249}; // "keytip test"
constexpr game::StrImm keytip_test_flat_play_the_card {58260}; // "keytip test: flat play: the card is taken by touch\n"
constexpr game::StrImm knocked_loose {58213}; // "knocked loose"
constexpr game::StrImm lesson_13_s_shooters_r13_spike {58273}; // "lesson 13's shooters r13_spike and r13_grenade (map vrtut..."
constexpr game::StrImm let_go_of_at_a_holster {58266}; // "let go of at a holster: kept"
constexpr game::StrImm let_go_of_out_of_the {58290}; // "let go of: out of the hand"
constexpr game::StrImm locked_on_the_force_grab_s {58227}; // "locked on: the force grab's own"
constexpr game::StrImm locked_on_then_busy_lets_go {58230}; // "locked on, then busy: lets go"
constexpr game::StrImm lying_ahead {58244}; // "lying ahead"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm missing {58245}; // "missing"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm offset_v_drawn_v_v_nl {58199}; // " offset %v drawn %v .. %v\n"
constexpr game::StrImm ogre_grenade {56879}; // "ogre_grenade"
constexpr game::StrImm on_a_gun_s_fore_end {58224}; // "on a gun's fore-end: the hand-off takes it"
constexpr game::StrImm palmgrab_test {58293}; // "palmgrab test"
constexpr game::StrImm palmrest_test {58285}; // "palmrest test"
constexpr game::StrImm pickuptest_1_g_weapon_pickups_ahead {58200}; // "pickuptest: 1 %g weapon pickups ahead, each with the same..."
constexpr game::StrImm pickuptest_2_no_weapon_pickup_in {58202}; // "pickuptest: 2 no weapon pickup in the map, or no empty ha..."
constexpr game::StrImm pickuptest_2_taking_s_s_g {58203}; // "pickuptest: 2 taking %s (%s) %g units away into the %s ha..."
constexpr game::StrImm pickuptest_2_the_hand_holds_weapon {58204}; // "pickuptest: 2 the hand holds weapon %g (%s), magazine %g,..."
constexpr game::StrImm pickuptest_3_no_pair_g_nl {58207}; // "pickuptest: 3 no pair %g\n"
constexpr game::StrImm pickuptest_3_pair_g_s_at {58206}; // "pickuptest: 3 pair %g (%s at %v) before you, at %v\n"
constexpr game::StrImm pickuptest_4_g_enemy_weapons_dropped {58201}; // "pickuptest: 4 %g enemy weapons dropped ahead\n"
constexpr game::StrImm pickuptest_6_a_super_shotgun_pickup {58214}; // "pickuptest: 6 a super shotgun pickup 40 units ahead\n"
constexpr game::StrImm pickuptest_g_weapons_lying_near_nl {58210}; // "pickuptest: %g weapons lying near\n"
constexpr game::StrImm pickuptest_lying_g_at_v_vel {58208}; // "pickuptest: lying %g at %v vel %v lowest %.1f floor %.1f%s\n"
constexpr game::StrImm pickuptest_s_s_spin_g_rigid {58197}; // "pickuptest: %s %s spin %g rigid %g obj %g at %v"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm r13_grenade {58272}; // "r13_grenade"
constexpr game::StrImm r13_spike {58271}; // "r13_spike"
constexpr game::StrImm r6_key {58251}; // "r6_key"
constexpr game::StrImm s_fires_magazine_g_g_attack {58237}; // "%s fires: magazine %g -> %g, attack_finished %g ahead"
constexpr game::StrImm s_its_spawner_draws_nothing_modelindex {58240}; // "%s: its spawner draws nothing (modelindex %g)"
constexpr game::StrImm s_picked_up_the_main_hand {58241}; // "%s picked up: the main hand holds %g (%s)"
constexpr game::StrImm s_spawns_a_weapon_g_lying {58239}; // "%s spawns a weapon %g lying ahead"
constexpr game::StrImm s_the_hell_knight_s_sword {58242}; // "%s: the hell knight's sword (flags %g)"
constexpr game::StrImm scale_v_box_v_v_mid {58198}; // " scale %v box %v .. %v mid %g"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm still_held {58265}; // "still held"
constexpr game::StrImm still_there {58205}; // "still there"
constexpr game::StrImm t2_key_held {58250}; // "t2_key_held"
constexpr game::StrImm taken {57365}; // "taken"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_card_gone_its_tip_with {58267}; // "the card gone (its tip with it)"
constexpr game::StrImm the_card_lying_out_its_tip {58259}; // "the card lying out: its tip still waits"
constexpr game::StrImm the_crate_s_card_has_its {58258}; // "the crate's card has its contents_name (r6_key)"
constexpr game::StrImm the_flashlight {58231}; // "the flashlight"
constexpr game::StrImm the_flashlight_hand_refuses_s {58219}; // "the flashlight hand refuses %s"
constexpr game::StrImm the_flashlight_no_hand_off {58225}; // "the flashlight: no hand-off"
constexpr game::StrImm the_free_hand_takes_s {58220}; // "the free hand takes %s"
constexpr game::StrImm the_given_shotgun_in_the_gripping {58289}; // "the given shotgun in the gripping main hand"
constexpr game::StrImm the_grenade_shooter_s_grenade_can {58278}; // "the GRENADE shooter's grenade can be caught or batted (a ..."
constexpr game::StrImm the_grunt_s_gun_is_still {58247}; // "the grunt's gun is still lying there after the load"
constexpr game::StrImm the_off_hand_is_free_to {58222}; // "the off hand is free to start"
constexpr game::StrImm the_shotgun_let_go_of_lies {58300}; // "the shotgun let go of lies on the floor (%.1f over it)"
constexpr game::StrImm the_spike_shooter_s_spike_can {58277}; // "the SPIKE shooter's spike can be batted back (an enemy's ..."
constexpr game::StrImm the_tutorial_s_keycard_crate_and {58252}; // "the tutorial's keycard crate and its tip t2_key_held (map..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm timed_out_alive_20_s_in {58284}; // "timed out: alive 20 s in the pit (health %g, at %v)"
constexpr game::StrImm timed_out_in_step_g {58257}; // "timed out in step %g"
constexpr game::StrImm tutpit_test {58269}; // "tutpit test"
constexpr game::StrImm vr_agrunt_grab_speed {51287}; // "vr_agrunt_grab_speed"
constexpr game::StrImm vr_mock_button_main_grip_0 {58287}; // "vr_mock_button main grip 0\n"
constexpr game::StrImm vr_mock_hand_main_0_1 {58286}; // "vr_mock_hand main 0.1 1.0 -0.35 0 0 -90; vr_mock_button m..."
constexpr game::StrImm vr_mock_hand_main_0_45 {58299}; // "vr_mock_hand main 0.45 1.0 -0.2 0 0 0\n"
constexpr game::StrImm vr_mock_hand_off_g_g {58292}; // "vr_mock_hand off %g %g %g 69 0 0; vr_mock_button off grip..."
constexpr game::StrImm vr_pickup_test {52780}; // "vr_pickup_test"
constexpr game::StrImm vr_test_handcontact_0_0_vr {58297}; // "vr_test_handcontact 0 0; vr_mock_button main grip 1; vr_m..."
constexpr game::StrImm vr_test_handcontact_0_0_vr_2 {58298}; // "vr_test_handcontact 0 0; vr_mock_button off grip 0; vr_mo..."
constexpr game::StrImm vr_test_handcontact_0_1_nl {58306}; // "vr_test_handcontact 0 1\n"
constexpr game::StrImm vrtutorial {54064}; // "vrtutorial"
constexpr game::StrImm weapon_axe {54086}; // "weapon_axe"
constexpr game::StrImm weapon_chainsaw {54128}; // "weapon_chainsaw"
constexpr game::StrImm weapon_enfrifle {54133}; // "weapon_enfrifle"
constexpr game::StrImm weapon_grenadelauncher {54107}; // "weapon_grenadelauncher"
constexpr game::StrImm weapon_gruntgun {54130}; // "weapon_gruntgun"
constexpr game::StrImm weapon_hknight_sword {58236}; // "weapon_hknight_sword"
constexpr game::StrImm weapon_knight_sword {54125}; // "weapon_knight_sword"
constexpr game::StrImm weapon_laser_gun {54122}; // "weapon_laser_gun"
constexpr game::StrImm weapon_lightning {54118}; // "weapon_lightning"
constexpr game::StrImm weapon_mjolnir {54089}; // "weapon_mjolnir"
constexpr game::StrImm weapon_nailgun {54099}; // "weapon_nailgun"
constexpr game::StrImm weapon_proximity_gun {54111}; // "weapon_proximity_gun"
constexpr game::StrImm weapon_rocketlauncher {54113}; // "weapon_rocketlauncher"
constexpr game::StrImm weapon_shotgun {54093}; // "weapon_shotgun"
constexpr game::StrImm weapon_supernailgun {54103}; // "weapon_supernailgun"
constexpr game::StrImm weapon_supershotgun {54096}; // "weapon_supershotgun"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_pickup_test.qc:22
float VR_PickupTest_Weapon (float i)
{
	const FnFrame frame (fnum::VR_PickupTest_Weapon);
	// if(i == 0) { return WID_SHOTGUN; }
	if (i == 0.0f)
	{
		return 4.0f;
	}
	// if(i == 1) { return WID_SUPER_SHOTGUN; }
	if (i == 1.0f)
	{
		return 5.0f;
	}
	// if(i == 2) { return WID_NAILGUN; }
	if (i == 2.0f)
	{
		return 6.0f;
	}
	// if(i == 3) { return WID_SUPER_NAILGUN; }
	if (i == 3.0f)
	{
		return 7.0f;
	}
	// if(i == 4) { return WID_GRENADE_LAUNCHER; }
	if (i == 4.0f)
	{
		return 8.0f;
	}
	// if(i == 5) { return WID_ROCKET_LAUNCHER; }
	if (i == 5.0f)
	{
		return 10.0f;
	}
	// if(i == 6) { return WID_LIGHTNING; }
	if (i == 6.0f)
	{
		return 11.0f;
	}
	// if(i == 7) { return WID_MJOLNIR; }
	if (i == 7.0f)
	{
		return 3.0f;
	}
	// if(i == 8) { return WID_LASER_CANNON; }
	if (i == 8.0f)
	{
		return 12.0f;
	}
	// return WID_PROXIMITY_GUN;
	return 9.0f;
}

// vr_pickup_test.qc:37
void VR_PickupTest_SpawnFunc (Ent self, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_SpawnFunc);
	// if(wid == WID_SHOTGUN)               { self.classname = "weapon_shotgun"; weapon_shotgun(); }
	if (wid == 4.0f)
	{
		self.set (&qfields::classname, qstr::weapon_shotgun);
		qc::weapon_shotgun (self);
		// };
		return;
	}
	// else if(wid == WID_SUPER_SHOTGUN)    { self.classname = "weapon_supershotgun"; weapon_supershotgun(); }
	if (wid == 5.0f)
	{
		self.set (&qfields::classname, qstr::weapon_supershotgun);
		qc::weapon_supershotgun (self);
		// };
		return;
	}
	// else if(wid == WID_NAILGUN)          { self.classname = "weapon_nailgun"; weapon_nailgun(); }
	if (wid == 6.0f)
	{
		self.set (&qfields::classname, qstr::weapon_nailgun);
		qc::weapon_nailgun (self);
		// };
		return;
	}
	// else if(wid == WID_SUPER_NAILGUN)    { self.classname = "weapon_supernailgun"; weapon_supernailgun(); }
	if (wid == 7.0f)
	{
		self.set (&qfields::classname, qstr::weapon_supernailgun);
		qc::weapon_supernailgun (self);
		// };
		return;
	}
	// else if(wid == WID_GRENADE_LAUNCHER) { self.classname = "weapon_grenadelauncher"; weapon_grenadelauncher(); }
	if (wid == 8.0f)
	{
		self.set (&qfields::classname, qstr::weapon_grenadelauncher);
		qc::weapon_grenadelauncher (self);
		// };
		return;
	}
	// else if(wid == WID_ROCKET_LAUNCHER)  { self.classname = "weapon_rocketlauncher"; weapon_rocketlauncher(); }
	if (wid == 10.0f)
	{
		self.set (&qfields::classname, qstr::weapon_rocketlauncher);
		qc::weapon_rocketlauncher (self);
		// };
		return;
	}
	// else if(wid == WID_LIGHTNING)        { self.classname = "weapon_lightning"; weapon_lightning(); }
	if (wid == 11.0f)
	{
		self.set (&qfields::classname, qstr::weapon_lightning);
		qc::weapon_lightning (self);
		// };
		return;
	}
	// else if(wid == WID_MJOLNIR)          { self.classname = "weapon_mjolnir"; weapon_mjolnir(); }
	if (wid == 3.0f)
	{
		self.set (&qfields::classname, qstr::weapon_mjolnir);
		qc::weapon_mjolnir (self);
		// };
		return;
	}
	// else if(wid == WID_LASER_CANNON)     { self.classname = "weapon_laser_gun"; weapon_laser_gun(); }
	if (wid == 12.0f)
	{
		self.set (&qfields::classname, qstr::weapon_laser_gun);
		qc::weapon_laser_gun (self);
		// };
		return;
	}
	// else                                 { self.classname = "weapon_proximity_gun"; weapon_proximity_gun(); }
	self.set (&qfields::classname, qstr::weapon_proximity_gun);
	qc::weapon_proximity_gun (self);
	// };
}

// vr_pickup_test.qc:51
void VR_PickupTest_Print (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Print);
	glm::vec3 v0;
	// e.vr_pickup_obj, e.origin));
	bi::bprint (bi::sprintf (qstr::pickuptest_s_s_spin_g_rigid,
	                         E (e)->classname.bits (),
	                         E (e)->model.bits (),
	                         E (e)->vr_pickup_spin,
	                         E (e)->vr_rigid,
	                         E (e)->vr_pickup_obj,
	                         E (e)->origin));
	// bprint(sprintf(" scale %v box %v .. %v mid %g", e.model_scale, e.mins, e.maxs, e.vr_pickup_mid));
	bi::bprint (bi::sprintf (qstr::scale_v_box_v_v_mid, E (e)->model_scale, E (e)->mins, E (e)->maxs, E (e)->vr_pickup_mid));
	// bprint(sprintf(" offset %v drawn %v .. %v\n", e.model_offset, drawnbounds(e, 0), drawnbounds(e, 1)));
	v0 = bi::drawnbounds (e, 0.0f);
	bi::drawnbounds (e, 1.0f);
	bi::bprint (bi::sprintf (qstr::offset_v_drawn_v_v_nl, E (e)->model_offset, v0, QV (OFS_RETURN)));
	// };
}

// vr_pickup_test.qc:59
void VR_PickupTest_Report (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Report);
	int e;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_pickuptest)
		if (E (e)->vr_pickuptest != 0.0f)
		{
			// VR_PickupTest_Print(e);
			qc::VR_PickupTest_Print (Ent (e));
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// remove(self);
	bi::remove (self);
	// };
}

// vr_pickup_test.qc:73
void VR_PickupTest_Row ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Row);
	float n, i, k, wid, row, inRow, t0;
	int player, pickup, dropped, r;
	glm::vec3 fwd, right, side, ahead, dropAt, v0, v1;
	// makevectors(self.v_angle_y * '0 1 0');
	bi::makevectors (E (G->self)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector right = v_right;
	right = G->v_right;
	// entity player = self;
	player = G->self.ofs ();
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < VR_PICKUPTEST_COUNT; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < qk::VR_PICKUPTEST_COUNT))
			break;
		// if(VR_Pack_WeaponAvailable(VR_PickupTest_Weapon(i))) { n = n + 1; }
		t0 = qc::VR_Pack_WeaponAvailable (qc::VR_PickupTest_Weapon (i)) != 0.0f;
		if (QI (t0))
		{
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// float k = 0;
	k = 0.0f;
	// for(i = 0; i < VR_PICKUPTEST_COUNT; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < qk::VR_PICKUPTEST_COUNT))
			break;
		// float wid = VR_PickupTest_Weapon(i);
		wid = qc::VR_PickupTest_Weapon (i);
		// if(!VR_Pack_WeaponAvailable(wid))
		t0 = qc::VR_Pack_WeaponAvailable (wid);
		if (!QI (t0))
		{
			// continue;
			// float row = floor(k / 5);
		}
		else
		{
			row = qbi::floor (k / 5.0f);
			// float inRow = min(5, n - row * 5);
			inRow = qbi::min_ (5.0f, n - (row * 5.0f));
			// vector side = right * ((k - row * 5 - (inRow - 1) * 0.5) * 72);
			side = right * (((k - (row * 5.0f)) - ((inRow - 1.0f) * 0.5f)) * 72.0f);
			// vector ahead = fwd * (100 + row * 100);
			ahead = fwd * (100.0f + (row * 100.0f));
			// k = k + 1;
			k = k + 1.0f;
			// entity pickup = spawn();
			pickup = bi::spawn ().ofs ();
			// setorigin(pickup, player.origin + ahead + side - right * 12);
			bi::setorigin (Ent (pickup), ((E (player)->origin + ahead) + side) - (right * 12.0f));
			// pickup.angles = '0 1 0' * player.v_angle_y;
			v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * E (player)->v_angle.y;
			Ent (pickup).set (&qfields::angles, v0);
			// self = pickup;
			G->self = Ent (pickup);
			// VR_PickupTest_SpawnFunc(wid);
			qc::VR_PickupTest_SpawnFunc (game::self (), wid);
			// self = player;
			G->self = Ent (player);
			// pickup.vr_pickuptest = k;
			Ent (pickup).set (&qfields::vr_pickuptest, k);
			// vector dropAt = player.origin + ahead + side + right * 14;
			dropAt = ((E (player)->origin + ahead) + side) + (right * 14.0f);
			// traceline(dropAt, dropAt - '0 0 256', TRUE, player);
			bi::traceline (dropAt, dropAt - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (player));
			// entity dropped = CreateThrownWeapon(world, wid, 0, WeaponInst_New(WeaponIdToBaseClipSize(wid)),
			I (OFS_RETURN) = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (wid)).ofs ();
			// trace_endpos + '0 0 12', '0 1 0' * player.v_angle_y, '0 0 0', '0 0 0', FALSE, FALSE,
			v0 = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 12.0f);
			v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * E (player)->v_angle.y;
			// WeaponIdToThrowDamage(wid));
			t0 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::WeaponIdToThrowDamage (wid);
			F (54559) = 0.0f;
			F (54562) = 0.0f;
			F (54605) = F (OFS_RETURN);
			dropped = QCALLI (qc::CreateThrownWeapon,
			                  G->world,
			                  wid,
			                  0.0f,
			                  t0,
			                  v0,
			                  v1,
			                  glm::vec3 (0.0f, 0.0f, 0.0f),
			                  glm::vec3 (0.0f, 0.0f, 0.0f));
			// dropped.vr_pickuptest = k;
			Ent (dropped).set (&qfields::vr_pickuptest, k);
			// }
		}
		i = i + 1.0f;
	}
	// n, cvar_hget(cvarh_vr_pickup_prop_models)));
	bi::bprint (bi::sprintf (qstr::pickuptest_1_g_weapon_pickups_ahead, n, qbi::cvar_hget (G->cvarh_vr_pickup_prop_models)));
	// vr_pickuptest_view = 0;
	G->vr_pickuptest_view = 0.0f;
	// entity r = spawn();
	r = bi::spawn ().ofs ();
	// r.think = VR_PickupTest_Report;
	Ent (r).set (&qfields::think, G->VR_PickupTest_Report);
	// r.nextthink = time + 1;
	Ent (r).set (&qfields::nextthink, G->time + 1.0f);
	// };
}

// vr_pickup_test.qc:131
float VR_PickupTest_EnemyGun (float i)
{
	const FnFrame frame (fnum::VR_PickupTest_EnemyGun);
	// if(i == 0) { return WID_GRUNTGUN; }
	if (i == 0.0f)
	{
		return 15.0f;
	}
	// if(i == 1) { return WID_ENFRIFLE; }
	if (i == 1.0f)
	{
		return 16.0f;
	}
	// if(i == 2) { return WID_SWORD; }     // (a knight's)
	if (i == 2.0f)
	{
		return 13.0f;
	}
	// if(i == 3) { return WID_SWORD; }     // (a hell knight's: flags below)
	if (i == 3.0f)
	{
		return 13.0f;
	}
	// if(i == 4) { return WID_CHAINSAW; }
	if (i == 4.0f)
	{
		return 14.0f;
	}
	// if(i == 5) { return WID_AXE; }
	if (i == 5.0f)
	{
		return 2.0f;
	}
	// if(i == 6) { return WID_SHOTGUN; }
	if (i == 6.0f)
	{
		return 4.0f;
	}
	// if(i == 7) { return WID_SUPER_SHOTGUN; }
	if (i == 7.0f)
	{
		return 5.0f;
	}
	// if(i == 8) { return WID_NAILGUN; }
	if (i == 8.0f)
	{
		return 6.0f;
	}
	// if(i == 9) { return WID_SUPER_NAILGUN; }
	if (i == 9.0f)
	{
		return 7.0f;
	}
	// if(i == 10) { return WID_GRENADE_LAUNCHER; }
	if (i == 10.0f)
	{
		return 8.0f;
	}
	// if(i == 11) { return WID_PROXIMITY_GUN; }
	if (i == 11.0f)
	{
		return 9.0f;
	}
	// if(i == 12) { return WID_ROCKET_LAUNCHER; }
	if (i == 12.0f)
	{
		return 10.0f;
	}
	// if(i == 13) { return WID_LIGHTNING; }
	if (i == 13.0f)
	{
		return 11.0f;
	}
	// if(i == 14) { return WID_LASER_CANNON; }
	if (i == 14.0f)
	{
		return 12.0f;
	}
	// return WID_MJOLNIR;
	return 3.0f;
}

// vr_pickup_test.qc:151
void VR_PickupTest_EnemyGuns (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_EnemyGuns);
	float n, i, wid, row, wflags, t0;
	int player, dropped;
	glm::vec3 fwd, right, at, v0, v1;
	// makevectors(self.v_angle_y * '0 1 0');
	bi::makevectors (self->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector right = v_right;
	right = G->v_right;
	// entity player = self;
	player = self.ofs ();
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < VR_PICKUPTEST_ENEMYGUNS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < qk::VR_PICKUPTEST_ENEMYGUNS))
			break;
		// float wid = VR_PickupTest_EnemyGun(i);
		wid = qc::VR_PickupTest_EnemyGun (i);
		// if(!VR_Pack_WeaponAvailable(wid))
		t0 = qc::VR_Pack_WeaponAvailable (wid);
		if (!QI (t0))
		{
			// continue;
			// float row = floor(n / 4);
		}
		else
		{
			row = qbi::floor (n / 4.0f);
			// vector at = player.origin + fwd * (80 + row * 60) + right * ((n - row * 4 - 1.5) * 40);
			v0 = E (player)->origin + (fwd * (80.0f + (row * 60.0f)));
			at = v0 + (right * (((n - (row * 4.0f)) - 1.5f) * 40.0f));
			// traceline(at, at - '0 0 256', TRUE, player);
			bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (player));
			// float wflags = 0;
			wflags = 0.0f;
			// if(i == 3)
			if (i == 3.0f)
			{
				// wflags = QVR_WPNFLAG_USE_SECONDARY_AMMO;
				wflags = qk::QVR_WPNFLAG_USE_SECONDARY_AMMO;
			}
			// WeaponInst_New(WeaponIdToBaseClipSize(wid)), trace_endpos + '0 0 16', '0 1 0' * player.v_angle_y,
			I (OFS_RETURN) = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (wid)).ofs ();
			v0 = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 16.0f);
			v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * E (player)->v_angle.y;
			// '0 0 0', '0 0 0', FALSE, FALSE, WeaponIdToThrowDamage(wid));
			t0 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::WeaponIdToThrowDamage (wid);
			F (54559) = 0.0f;
			F (54562) = 0.0f;
			F (54605) = F (OFS_RETURN);
			dropped = QCALLI (qc::CreateThrownWeapon,
			                  G->world,
			                  wid,
			                  wflags,
			                  t0,
			                  v0,
			                  v1,
			                  glm::vec3 (0.0f, 0.0f, 0.0f),
			                  glm::vec3 (0.0f, 0.0f, 0.0f));
			// if(dropped)
			if (dropped)
			{
				// n = n + 1;
				n = n + 1.0f;
			}
			// }
		}
		i = i + 1.0f;
	}
	// bprint(sprintf("pickuptest: 4 %g enemy weapons dropped ahead\n", n));
	bi::bprint (bi::sprintf (qstr::pickuptest_4_g_enemy_weapons_dropped, n));
	// };
}

// vr_pickup_test.qc:186
void VR_PickupTest_Take ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Take);
	float t2 = F (77513); // (read before written on a path: the VM's slot)
	float bestDist, hand, ternary, ternary_77504, oldCatching, wid, t4, t5, t7;
	int t1 = I (77512); // (read before written on a path: the VM's slot)
	int best, e, ternary_77505, oldSelf, oldOther, ternary_77510, t0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.model != string_null && (e.think2 == weapon_item_think || e.vr_pickup_obj == QVR_PICKUPOBJ_WEAPON) &&
		t0 = QI (QCPP_SNE (E (e)->model, G->string_null));
		if (t0)
		{
			t1 = QI (E (e)->think2 == G->weapon_item_think);
			if (!t1)
			{
				t2 = E (e)->vr_pickup_obj == qk::QVR_PICKUPOBJ_WEAPON;
			}
			t1 = QI (QF (t1) || t2);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			// vlen(e.origin - self.origin) < bestDist)
			t1 = QI (qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist);
		}
		if (QF (t0) && QF (t1))
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - self.origin);
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// float hand = VRIsHandEmpty(self, cVR_MainHand) ? cVR_MainHand : VRIsHandEmpty(self, cVR_OffHand) ? cVR_OffHand : -1;
	t0 = QI (qc::VRIsHandEmpty (G->self, qk::cVR_MainHand) != 0.0f);
	if (t0)
	{
		ternary = qk::cVR_MainHand;
	}
	else
	{
		t0 = QI (qc::VRIsHandEmpty (G->self, 0.0f) != 0.0f);
		if (t0)
		{
			ternary_77504 = 0.0f;
		}
		else
		{
			ternary_77504 = -1.0f;
		}
		ternary = ternary_77504;
	}
	hand = ternary;
	// if(best == world || hand < 0)
	if ((best == G->world.ofs ()) || (hand < 0.0f))
	{
		// bprint("pickuptest: 2 no weapon pickup in the map, or no empty hand\n");
		bi::bprint (qstr::pickuptest_2_no_weapon_pickup_in);
		// return;
		return;
	}
	// hand == cVR_MainHand ? "main" : "off"));
	if (hand == qk::cVR_MainHand)
	{
		ternary_77505 = qstr::main.id ();
	}
	else
	{
		ternary_77505 = qstr::off.id ();
	}
	bi::bprint (
	    bi::sprintf (qstr::pickuptest_2_taking_s_s_g, E (best)->classname.bits (), E (best)->model.bits (), bestDist, ternary_77505));
	// VR_PickupTest_Print(best);
	qc::VR_PickupTest_Print (Ent (best));
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// self.touchinghand = hand;
	game::self ().set (&qfields::touchinghand, hand);
	// best.handtouch_hand = hand;
	Ent (best).set (&qfields::handtouch_hand, hand);
	// best.handtouch_ent = self;
	Ent (best).set (&qfields::handtouch_ent, G->self);
	// other = self;
	G->other = G->self;
	// self = best;
	G->self = Ent (best);
	// float oldCatching = forcegrabCatching;
	oldCatching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = 1.0f;
	// best.handtouch();
	QCALLD (E (best)->handtouch);
	// forcegrabCatching = oldCatching;
	G->forcegrabCatching = oldCatching;
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// float wid = VRGetEntWeapon(self, hand);
	wid = (E (G->self)->weapon * (hand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (hand == qk::cVR_OffHand));
	// WeaponIdToWeaponName(wid), VRGetEntWeaponClip(self, hand),
	t4 = qc::WeaponIdToWeaponName (wid).bits ();
	// VR_AmmoUtil_GetAmmoCountByAmmoId(self, WeaponIdToAmmoId(wid, 0)),
	t5 = qc::VRGetEntWeaponClip (G->self, hand);
	F (OFS_RETURN) = qc::WeaponIdToAmmoId (wid, 0.0f);
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, F (OFS_RETURN));
	// best.model == string_null ? "taken" : "still there"));
	t7 = F (OFS_RETURN);
	if (QCPP_SEQ (E (best)->model, G->string_null))
	{
		ternary_77510 = qstr::taken.id ();
	}
	else
	{
		ternary_77510 = qstr::still_there.id ();
	}
	bi::bprint (bi::sprintf (qstr::pickuptest_2_the_hand_holds_weapon, wid, t4, t5, t7, ternary_77510));
	// };
}

// vr_pickup_test.qc:231
void VR_PickupTest_View (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_View);
	float t1;
	int t2 = I (83252); // (read before written on a path: the VM's slot)
	int e;
	glm::vec3 at, v0;
	// vr_pickuptest_view = vr_pickuptest_view + 1;
	G->vr_pickuptest_view = G->vr_pickuptest_view + 1.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_pickuptest == vr_pickuptest_view && e.classname != "thrown_weapon")
		t1 = E (e)->vr_pickuptest == G->vr_pickuptest_view;
		if (QI (t1))
		{
			t2 = QI (QCPP_SNE (E (e)->classname, qstr::thrown_weapon));
		}
		if (t1 && QF (t2))
		{
			// makevectors(self.v_angle_y * '0 1 0');
			bi::makevectors (self->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
			// vector at = e.origin + v_right * 12 - v_forward * 44;
			v0 = E (e)->origin + (G->v_right * 12.0f);
			at = v0 - (G->v_forward * 44.0f);
			// at_z = self.origin_z;
			at.z = self->origin.z;
			// setorigin(self, at);
			bi::setorigin (self, at);
			// self.velocity = '0 0 0';
			self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// e.origin, self.origin));
			bi::bprint (bi::sprintf (qstr::pickuptest_3_pair_g_s_at,
			                         G->vr_pickuptest_view,
			                         E (e)->classname.bits (),
			                         E (e)->origin,
			                         self->origin));
			// return;
			return;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// bprint(sprintf("pickuptest: 3 no pair %g\n", vr_pickuptest_view));
	bi::bprint (bi::sprintf (qstr::pickuptest_3_no_pair_g_nl, G->vr_pickuptest_view));
	// vr_pickuptest_view = 0;
	G->vr_pickuptest_view = 0.0f;
	// };
}

// vr_pickup_test.qc:257
void VR_PickupTest_Lying (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Lying);
	float n, lo;
	int e, ternary, t0;
	// float n = 0;
	n = 0.0f;
	// for(entity e = findradius(p.origin, 400); e; e = e.chain)
	RadiusList inRange (E (p)->origin, 400.0f);
	e = inRange.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.classname != "thrown_weapon")
		if (QI (QCPP_SNE (E (e)->classname, qstr::thrown_weapon)))
		{
			// continue;
			// n = n + 1;
		}
		else
		{
			n = n + 1.0f;
			// float lo = e.origin_z + VR_WeaponGrabbable_Lowest(e); // (its drawn box turned as it lies: buttons.qc)
			t0 = QI (E (e)->origin.z);
			lo = QF (t0) + qc::VR_WeaponGrabbable_Lowest (Ent (e));
			// traceline(e.origin, e.origin - '0 0 128', TRUE, e);
			bi::traceline (E (e)->origin, E (e)->origin - glm::vec3 (0.0f, 0.0f, 128.0f), 1.0f, Ent (e));
			// trace_endpos_z, trace_startsolid ? " (its origin in the level)" : ""));
			if (G->trace_startsolid != 0.0f)
			{
				ternary = qstr::its_origin_in_the_level.id ();
			}
			else
			{
				ternary = qstr::empty.id ();
			}
			bi::bprint (bi::sprintf (qstr::pickuptest_lying_g_at_v_vel,
			                         E (e)->weapon,
			                         E (e)->origin,
			                         E (e)->velocity,
			                         lo,
			                         G->trace_endpos.z,
			                         ternary));
			// }
		}
		e = inRange.next ();
	}
	// bprint(sprintf("pickuptest: %g weapons lying near\n", n));
	bi::bprint (bi::sprintf (qstr::pickuptest_g_weapons_lying_near_nl, n));
	// };
}

// vr_pickup_test.qc:280
void VR_PickupTest_Watch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Watch);
	float st, ternary;
	int t1 = I (83252); // (read before written on a path: the VM's slot)
	int e, ternary_77502, ternary_77503, t0;
	// entity e = self.vr_pickuptest_watched;
	e = self->vr_pickuptest_watched.ofs ();
	// float st = 3; // taken
	st = 3.0f;
	// if(e.model != string_null && e.classname == "weapon_supershotgun")
	t0 = QI (QCPP_SNE (E (e)->model, G->string_null));
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::weapon_supershotgun));
	}
	if (QF (t0) && QF (t1))
	{
		// st = VR_Carry_Hanging(e) ? 1 : 2;
		t0 = QI (qc::VR_Carry_Hanging (Ent (e)) != 0.0f);
		if (t0)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		st = ternary;
	}
	// if(st != self.vr_pickuptest_state)
	if (st != self->vr_pickuptest_state)
	{
		// st == 1 ? "hanging" : st == 2 ? "knocked loose" : "taken", e.origin_z));
		if (st == 1.0f)
		{
			ternary_77502 = qstr::hanging.id ();
		}
		else
		{
			if (st == 2.0f)
			{
				ternary_77503 = qstr::knocked_loose.id ();
			}
			else
			{
				ternary_77503 = qstr::taken.id ();
			}
			ternary_77502 = ternary_77503;
		}
		bi::bprint (bi::sprintf (qstr::floatgrab_2f_s_watched_s_z, G->time, ternary_77502, E (e)->origin.z));
		// self.vr_pickuptest_state = st;
		self.set (&qfields::vr_pickuptest_state, st);
	}
	// if(st == 3 || time - self.ltime > 30)
	t0 = QI (st == 3.0f);
	if (!t0)
	{
		t1 = QI ((G->time - self->ltime) > 30.0f);
	}
	if (QF (t0) || QF (t1))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.nextthink = time;
	self.set (&qfields::nextthink, G->time);
	// };
}

// vr_pickup_test.qc:302
void VR_PickupTest_Float ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Float);
	int player, pickup, w;
	glm::vec3 v0;
	// makevectors(self.v_angle_y * '0 1 0');
	bi::makevectors (E (G->self)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// entity player = self;
	player = G->self.ofs ();
	// entity pickup = spawn();
	pickup = bi::spawn ().ofs ();
	// setorigin(pickup, player.origin + v_forward * 40);
	bi::setorigin (Ent (pickup), E (player)->origin + (G->v_forward * 40.0f));
	// pickup.angles = '0 1 0' * player.v_angle_y;
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * E (player)->v_angle.y;
	Ent (pickup).set (&qfields::angles, v0);
	// self = pickup;
	G->self = Ent (pickup);
	// VR_PickupTest_SpawnFunc(WID_SUPER_SHOTGUN);
	qc::VR_PickupTest_SpawnFunc (game::self (), 5.0f);
	// self = player;
	G->self = Ent (player);
	// pickup.vr_pickuptest = 1;
	Ent (pickup).set (&qfields::vr_pickuptest, 1.0f);
	// entity w = spawn();
	w = bi::spawn ().ofs ();
	// w.vr_pickuptest_watched = pickup;
	Ent (w).set (&qfields::vr_pickuptest_watched, Ent (pickup));
	// w.ltime = time;
	Ent (w).set (&qfields::ltime, G->time);
	// w.think = VR_PickupTest_Watch;
	Ent (w).set (&qfields::think, G->VR_PickupTest_Watch);
	// w.nextthink = time + 1; // (placed and floated 0.3 s after its spawn function)
	Ent (w).set (&qfields::nextthink, G->time + 1.0f);
	// bprint("pickuptest: 6 a super shotgun pickup 40 units ahead\n");
	bi::bprint (qstr::pickuptest_6_a_super_shotgun_pickup);
	// };
}

// vr_pickup_test.qc:328
void VR_FgBusyTest_Busy (Ent self, Ent xThing, float xKind, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Busy);
	float h, t0;
	int t1 = I (83252); // (read before written on a path: the VM's slot)
	// float h = cVR_OffHand;
	h = 0.0f;
	// VR_Forcegrab_Set(h, world, FALSE);
	qc::VR_Forcegrab_Set (self, h, G->world, 0.0f);
	// VR_Hand_Busy(self, h, xKind, world, "test");
	qc::VR_Hand_Busy (self, h, xKind, G->world, qstr::test);
	// VR_Forcegrab_HandFrame(h);
	qc::VR_Forcegrab_HandFrame (self, h);
	// VR_Test_Check(!self.offhand_fglocked && self.offhand_fgtarget != xThing, sprintf("busy with %s: no lock-on", xWhat));
	t0 = !self->offhand_fglocked;
	if (QI (t0))
	{
		t1 = QI (self->offhand_fgtarget != xThing);
	}
	t0 = t0 && QF (t1);
	bi::sprintf (qstr::busy_with_s_no_lock_on, xWhat);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Hand_Unbusy(self, h, xKind, "test");
	qc::VR_Hand_Unbusy (self, h, xKind, qstr::test);
	// };
}

// vr_pickup_test.qc:342
float VR_FgBusyTest_Offer (float xHow, float xBusy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Offer);
	float t1 = F (77514); // (read before written on a path: the VM's slot)
	float h, bits, grabT, relT, took, t0, t2, t5, t7, t11;
	int pl, oldOther, w, g_;
	glm::vec3 at;
	// float h = cVR_OffHand;
	h = 0.0f;
	// entity pl = self;
	pl = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// makevectors(pl.v_angle_y * '0 1 0');
	bi::makevectors (E (pl)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// vector at = pl.origin + v_forward * 32;
	at = E (pl)->origin + (G->v_forward * 32.0f);
	// entity w = world;
	w = G->world.ofs ();
	// entity g = world;
	g_ = G->world.ofs ();
	// if(xHow == 3)
	if (xHow == 3.0f)
	{
		// g = nextent(world);
		g_ = bi::nextent (G->world).ofs ();
		// while(g != world && !(g.vr_ag && g.vr_ag_prop && g.health > 0 && !g.vr_ag_tug_pl))
		for (;;)
		{
			frame.loop ();
			t0 = g_ != G->world.ofs ();
			if (QI (t0))
			{
				t1 = E (g_)->vr_ag;
				t2 = E (g_)->vr_ag_prop.bits ();
				t1 = t1 && t2;
				if (QI (t1))
				{
					t2 = E (g_)->health > 0.0f;
				}
				t1 = t1 && t2;
				if (QI (t1))
				{
					t2 = QCPP_ENOT (E (g_)->vr_ag_tug_pl);
				}
				t1 = !(t1 && t2);
			}
			if (!(t0 && t1))
				break;
			// g = nextent(g);
			g_ = bi::nextent (Ent (g_)).ofs ();
		}
		// }
		// if(g == world)
		if (g_ == G->world.ofs ())
		{
			// return FALSE;
			return 0.0f;
		}
		// w = g.vr_ag_prop;
		w = E (g_)->vr_ag_prop.ofs ();
		// else if(xHow == 2)
	}
	else if (xHow == 2.0f)
	{
		// w = CreateThrownWeapon(pl, WID_NAILGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_NAILGUN)), at, '0 0 0',
		I (OFS_RETURN) = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (6.0f)).ofs ();
		// '0 0 0', '0 0 0', FALSE /* disappear on hit ./, FALSE /* deal damage ./, 0);
		F (54559) = 0.0f;
		F (54562) = 0.0f;
		F (54605) = 0.0f;
		w = QCALLI (qc::CreateThrownWeapon,
		            pl,
		            6.0f,
		            0.0f,
		            F (OFS_RETURN),
		            at,
		            glm::vec3 (0.0f, 0.0f, 0.0f),
		            glm::vec3 (0.0f, 0.0f, 0.0f),
		            glm::vec3 (0.0f, 0.0f, 0.0f));
		// else
		// w = spawn();
	}
	else
	{
		w = bi::spawn ().ofs ();
		// setorigin(w, at);
		bi::setorigin (Ent (w), at);
		// self = w;
		G->self = Ent (w);
		// VR_PickupTest_SpawnFunc(WID_SUPER_SHOTGUN);
		qc::VR_PickupTest_SpawnFunc (game::self (), 5.0f);
		// self = pl;
		G->self = Ent (pl);
		// if(w == world)
	}
	if (w == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// float bits = pl.vrbits0;
	bits = E (pl)->vrbits0;
	// float grabT = pl.offhand_lastgrabtime;
	grabT = E (pl)->offhand_lastgrabtime;
	// float relT = pl.offhand_lastreleasetime;
	relT = E (pl)->offhand_lastreleasetime;
	// pl.vrbits0 = (pl.vrbits0 | QVR_VRBITS0_OFFHAND_GRABBING) - (pl.vrbits0 & QVR_VRBITS0_OFFHAND_PREVGRABBING);
	t0 = (float)((int)E (pl)->vrbits0 | (int)qk::QVR_VRBITS0_OFFHAND_GRABBING) -
	     (float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING);
	Ent (pl).set (&qfields::vrbits0, t0);
	// pl.offhand_lastgrabtime = time; // (the grab started now: VR_HandGrabUtil_StartedHandGrabbing)
	Ent (pl).set (&qfields::offhand_lastgrabtime, G->time);
	// pl.offhand_lastreleasetime = time - 1;
	Ent (pl).set (&qfields::offhand_lastreleasetime, G->time - 1.0f);
	// pl.touchinghand = h;
	Ent (pl).set (&qfields::touchinghand, h);
	// w.handtouch_ent = pl;
	Ent (w).set (&qfields::handtouch_ent, Ent (pl));
	// w.handtouch_hand = h;
	Ent (w).set (&qfields::handtouch_hand, h);
	// if(xBusy)
	if (xBusy != 0.0f)
	{
		// VR_Hand_Busy(pl, h, VR_HOLD_FLASHLIGHT, world, "test");
		qc::VR_Hand_Busy (Ent (pl), h, qk::VR_HOLD_FLASHLIGHT, G->world, qstr::test);
	}
	// if(xHow == 3)
	if (xHow == 3.0f)
	{
		// VR_AG_HandGrab(w, pl, h);
		qc::VR_AG_HandGrab (Ent (w), Ent (pl), h);
		// else if(xHow == 2)
	}
	else if (xHow == 2.0f)
	{
		// wpnthrow_handtouch_ent_hand(w, h);
		qc::wpnthrow_handtouch_ent_hand (Ent (w), h);
		// else
		// self = w;
	}
	else
	{
		G->self = Ent (w);
		// other = pl;
		G->other = Ent (pl);
		// weapon_touch();
		qc::weapon_touch ();
		// self = pl;
	}
	G->self = Ent (pl);
	// other = oldOther;
	G->other = Ent (oldOther);
	// if(xBusy)
	if (xBusy != 0.0f)
	{
		// VR_Hand_Unbusy(pl, h, VR_HOLD_FLASHLIGHT, "test");
		qc::VR_Hand_Unbusy (Ent (pl), h, qk::VR_HOLD_FLASHLIGHT, qstr::test);
	}
	// float took = !VRIsHandWeaponless(pl, h) || (g != world && g.vr_ag_tug_pl == pl);
	t5 = E (pl)->weapon2 * (h == qk::cVR_OffHand);
	t7 = ((E (pl)->weapon * (h != qk::cVR_OffHand)) + t5) == 0.0f;
	took = !t7 || (g_ != G->world.ofs () && E (g_)->vr_ag_tug_pl.ofs () == pl);
	// if(g != world && g.vr_ag_tug_pl == pl)
	if (g_ != G->world.ofs () && E (g_)->vr_ag_tug_pl.ofs () == pl)
	{
		// VR_AG_TugEnd(g, FALSE, "test");
		qc::VR_AG_TugEnd (Ent (g_), 0.0f, qstr::test);
	}
	// if(!VRIsHandWeaponless(pl, h))
	t11 = E (pl)->weapon2 * (h == qk::cVR_OffHand);
	if (!(((E (pl)->weapon * (h != qk::cVR_OffHand)) + t11) == 0.0f))
	{
		// VRSetHandEmpty(pl, h);
		qc::VRSetHandEmpty (Ent (pl), h);
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo (game::self ());
		// else if(xHow == 1 && w.model != string_null)
	}
	else
	{
		if (xHow == 1.0f && QCPP_SNE (E (w)->model, G->string_null))
		{
			// remove(w); // (refused: not left lying about)
			bi::remove (Ent (w));
			// else if(xHow == 2)
		}
		else if (xHow == 2.0f)
		{
			// remove(w); // (refused: still here; a catch removes it)
			bi::remove (Ent (w));
		}
		// pl.vrbits0 = bits;
	}
	Ent (pl).set (&qfields::vrbits0, bits);
	// pl.offhand_lastgrabtime = grabT;
	Ent (pl).set (&qfields::offhand_lastgrabtime, grabT);
	// pl.offhand_lastreleasetime = relT;
	Ent (pl).set (&qfields::offhand_lastreleasetime, relT);
	// return took;
	return took;
}

// vr_pickup_test.qc:438
void VR_FgBusyTest_Weapons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Weapons);
	float speed, i, t0;
	int s, ternary, ternary_77503;
	// float speed = cvar_hget(cvarh_vr_agrunt_grab_speed);
	speed = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_speed);
	// cvar_set("vr_agrunt_grab_speed", "0"); // (any speed: the mock hand's and the grunt's own drift aside)
	bi::cvar_set (qstr::vr_agrunt_grab_speed, qstr::n0);
	// for(float i = 1; i <= 3; ++i)
	i = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= 3.0f))
			break;
		// string s = i == 1 ? "a weapon lying" : i == 2 ? "a thrown weapon" : "a grunt's weapon";
		if (i == 1.0f)
		{
			ternary = qstr::a_weapon_lying.id ();
		}
		else
		{
			if (i == 2.0f)
			{
				ternary_77503 = qstr::a_thrown_weapon.id ();
			}
			else
			{
				ternary_77503 = qstr::a_grunt_s_weapon.id ();
			}
			ternary = ternary_77503;
		}
		s = ternary;
		// VR_Test_Check(!VR_FgBusyTest_Offer(i, TRUE), sprintf("the flashlight hand refuses %s", s));
		t0 = !qc::VR_FgBusyTest_Offer (i, 1.0f);
		bi::sprintf (qstr::the_flashlight_hand_refuses_s, s);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_FgBusyTest_Offer(i, FALSE), sprintf("the free hand takes %s", s));
		F (OFS_RETURN) = qc::VR_FgBusyTest_Offer (i, 0.0f);
		t0 = F (OFS_RETURN);
		bi::sprintf (qstr::the_free_hand_takes_s, s);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		i = i + 1.0f;
	}
	// cvar_set("vr_agrunt_grab_speed", ftos(speed));
	bi::cvar_set (qstr::vr_agrunt_grab_speed, Str (QI (bi::ftos (speed).bits ())));
	// };
}

// vr_pickup_test.qc:451
void VR_FgBusyTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Run);
	float t1 = F (77515); // (read before written on a path: the VM's slot)
	float h, trig, t0, t2, t3;
	int e;
	glm::vec3 was, v6, v7;
	// float h = cVR_OffHand;
	h = 0.0f;
	// VR_Test_BeginFlags("fgbusy test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::fgbusy_test, qk::VR_TEST_LOUD);
	// VR_Test_Check(VR_Hand_Free(self, h, 0), "the off hand is free to start");
	qc::VR_Test_Check (qc::VR_Hand_Free (G->self, h, 0.0f), qstr::the_off_hand_is_free_to);
	// VR_Hand_Busy(self, h, VR_HOLD_SSGGRIP, world, "test");
	qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_SSGGRIP, G->world, qstr::test);
	// VR_Test_Check(!VR_Hand_Free(self, h, 0) && !VR_Hand_Free(self, h, VR_HANDFREE_LOCKED | VR_HANDFREE_FOE) &&
	t0 = !qc::VR_Hand_Free (G->self, h, 0.0f);
	if (QI (t0))
	{
		t1 = !qc::VR_Hand_Free (G->self, h, 6.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_Hand_Free(self, h, VR_HANDFREE_BUSY), "busy: refused, but where a busy hand may (the water climb)");
		F (OFS_RETURN) = qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_BUSY);
	}
	qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::busy_refused_but_where_a_busy);
	// VR_Test_Check(VR_Hand_Free(self, h, VR_HANDFREE_GUNGRIP), "on a gun's fore-end: the hand-off takes it");
	qc::VR_Test_Check (qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_GUNGRIP), qstr::on_a_gun_s_fore_end);
	// VR_Hand_Unbusy(self, h, VR_HOLD_SSGGRIP, "test");
	qc::VR_Hand_Unbusy (G->self, h, qk::VR_HOLD_SSGGRIP, qstr::test);
	// VR_Hand_Busy(self, h, VR_HOLD_FLASHLIGHT, world, "test");
	qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_FLASHLIGHT, G->world, qstr::test);
	// VR_Test_Check(!VR_Hand_Free(self, h, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED), "the flashlight: no hand-off");
	qc::VR_Test_Check (float (!qc::VR_Hand_Free (G->self, h, 12.0f)), qstr::the_flashlight_no_hand_off);
	// VR_Hand_Unbusy(self, h, VR_HOLD_FLASHLIGHT, "test");
	qc::VR_Hand_Unbusy (G->self, h, qk::VR_HOLD_FLASHLIGHT, qstr::test);
	// VR_FgBusyTest_Weapons();
	qc::VR_FgBusyTest_Weapons ();
	// VR_Hand_Busy(self, h, VR_HOLD_FOE, world, "test");
	qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_FOE, G->world, qstr::test);
	// VR_Test_Check(!VR_Hand_Free(self, h, 0) && VR_Hand_Free(self, h, VR_HANDFREE_FOE), "holding an enemy: the hand-over only");
	t0 = !qc::VR_Hand_Free (G->self, h, 0.0f);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_FOE);
	}
	qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::holding_an_enemy_the_hand_over);
	// VR_Hand_Unbusy(self, h, VR_HOLD_FOE, "test");
	qc::VR_Hand_Unbusy (G->self, h, qk::VR_HOLD_FOE, qstr::test);
	// self.offhand_fglocked = TRUE;
	game::self ().set (&qfields::offhand_fglocked, 1.0f);
	// VR_Test_Check(!VR_Hand_Free(self, h, 0) && VR_Hand_Free(self, h, VR_HANDFREE_LOCKED), "locked on: the force grab's own");
	t0 = !qc::VR_Hand_Free (G->self, h, 0.0f);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_LOCKED);
	}
	qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::locked_on_the_force_grab_s);
	// self.offhand_fglocked = FALSE;
	game::self ().set (&qfields::offhand_fglocked, 0.0f);
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e != world && !VR_Forcegrab_IsEligible(e))
	for (;;)
	{
		frame.loop ();
		t0 = e != G->world.ofs ();
		if (QI (t0))
		{
			t1 = !qc::VR_Forcegrab_IsEligible (Ent (e));
		}
		if (!(t0 && t1))
			break;
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(e == world || !cvar_hget(cvarh_vr_forcegrab_mode))
	if (e == G->world.ofs () || !bi::hostpref (G->cvarh_vr_forcegrab_mode))
	{
		// VR_Test_Check(FALSE, "a thing to force grab on the level (and vr_forcegrab_mode 1)");
		qc::VR_Test_Check (0.0f, qstr::a_thing_to_force_grab_on);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// vector was = e.origin;
	was = E (e)->origin;
	// makeforward(VRGetHandRot(h));
	bi::makeforward ((E (G->self)->handrot * float (h != qk::cVR_OffHand)) +
	                 (E (G->self)->offhandrot * float (h == qk::cVR_OffHand)));
	// setorigin(e, VRGetHandPos(h) + v_forward * 64 - (VR_Forcegrab_Centre(e) - e.origin)); // (its middle on the aim)
	v7 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) + (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
	v6 = v7 + (G->v_forward * 64.0f);
	QSETV (OFS_RETURN, qc::VR_Forcegrab_Centre (Ent (e)));
	bi::setorigin (Ent (e), v6 - (QV (OFS_RETURN) - E (e)->origin));
	// float trig = self.button3;
	trig = E (G->self)->button3;
	// self.button3 = 1; // (the off hand's trigger held)
	game::self ().set (&qfields::button3, 1.0f);
	// VR_Forcegrab_Set(h, world, FALSE);
	qc::VR_Forcegrab_Set (game::self (), h, G->world, 0.0f);
	// VR_Forcegrab_HandFrame(h);
	qc::VR_Forcegrab_HandFrame (game::self (), h);
	// VR_Test_Check(self.offhand_fglocked && self.offhand_fgtarget == e, sprintf("free: locks on to the %s", e.classname));
	t2 = E (G->self)->offhand_fglocked;
	t3 = t2 != 0.0f;
	if (QI (t3))
	{
		t3 = E (G->self)->offhand_fgtarget.ofs () == e;
	}
	t2 = t2 && t3;
	bi::sprintf (qstr::free_locks_on_to_the_s, E (e)->classname.bits ());
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// VR_Hand_Busy(self, h, VR_HOLD_SSGGRIP, world, "test");
	qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_SSGGRIP, G->world, qstr::test);
	// VR_Forcegrab_HandFrame(h);
	qc::VR_Forcegrab_HandFrame (game::self (), h);
	// VR_Test_Check(!self.offhand_fglocked, "locked on, then busy: lets go");
	qc::VR_Test_Check (float (!E (G->self)->offhand_fglocked), qstr::locked_on_then_busy_lets_go);
	// VR_Hand_Unbusy(self, h, VR_HOLD_SSGGRIP, "test");
	qc::VR_Hand_Unbusy (G->self, h, qk::VR_HOLD_SSGGRIP, qstr::test);
	// VR_FgBusyTest_Busy(e, VR_HOLD_FLASHLIGHT, "the flashlight");
	qc::VR_FgBusyTest_Busy (game::self (), Ent (e), qk::VR_HOLD_FLASHLIGHT, qstr::the_flashlight);
	// VR_FgBusyTest_Busy(e, VR_HOLD_SSGGRIP, "a gun's fore-end");
	qc::VR_FgBusyTest_Busy (game::self (), Ent (e), qk::VR_HOLD_SSGGRIP, qstr::a_gun_s_fore_end);
	// VR_FgBusyTest_Busy(e, VR_HOLD_MAGREHOLD, "a seated magazine");
	qc::VR_FgBusyTest_Busy (game::self (), Ent (e), qk::VR_HOLD_MAGREHOLD, qstr::a_seated_magazine);
	// VR_FgBusyTest_Busy(e, VR_HOLD_TUG, "a tug");
	qc::VR_FgBusyTest_Busy (game::self (), Ent (e), qk::VR_HOLD_TUG, qstr::a_tug);
	// VR_Forcegrab_Set(h, world, FALSE);
	qc::VR_Forcegrab_Set (game::self (), h, G->world, 0.0f);
	// VR_Forcegrab_HandFrame(h);
	qc::VR_Forcegrab_HandFrame (game::self (), h);
	// VR_Test_Check(self.offhand_fglocked && self.offhand_fgtarget == e, "free again: locks on again");
	t2 = E (G->self)->offhand_fglocked;
	t3 = t2 != 0.0f;
	if (QI (t3))
	{
		t3 = E (G->self)->offhand_fgtarget.ofs () == e;
	}
	qc::VR_Test_Check (float (t2 && t3), qstr::free_again_locks_on_again);
	// VR_Forcegrab_Set(h, world, FALSE);
	qc::VR_Forcegrab_Set (game::self (), h, G->world, 0.0f);
	// self.button3 = trig;
	game::self ().set (&qfields::button3, trig);
	// setorigin(e, was);
	bi::setorigin (Ent (e), was);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_pickup_test.qc:511
Str VR_ClassTest_Name (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Name);
	// if(i == 0) { return "weapon_axe"; }
	if (i == 0.0f)
	{
		return qstr::weapon_axe;
	}
	// if(i == 1) { return "weapon_knight_sword"; }
	if (i == 1.0f)
	{
		return qstr::weapon_knight_sword;
	}
	// if(i == 2) { return "weapon_hknight_sword"; }
	if (i == 2.0f)
	{
		return qstr::weapon_hknight_sword;
	}
	// if(i == 3) { return "weapon_chainsaw"; }
	if (i == 3.0f)
	{
		return qstr::weapon_chainsaw;
	}
	// if(i == 4) { return "weapon_gruntgun"; }
	if (i == 4.0f)
	{
		return qstr::weapon_gruntgun;
	}
	// return "weapon_enfrifle";
	return qstr::weapon_enfrifle;
}

// vr_pickup_test.qc:521
float VR_ClassTest_Wid (float i)
{
	const FnFrame frame (fnum::VR_ClassTest_Wid);
	// if(i == 0) { return WID_AXE; }
	if (i == 0.0f)
	{
		return 2.0f;
	}
	// if(i <= 2) { return WID_SWORD; }
	if (i <= 2.0f)
	{
		return 13.0f;
	}
	// if(i == 3) { return WID_CHAINSAW; }
	if (i == 3.0f)
	{
		return 14.0f;
	}
	// if(i == 4) { return WID_GRUNTGUN; }
	if (i == 4.0f)
	{
		return 15.0f;
	}
	// return WID_ENFRIFLE;
	return 16.0f;
}

// vr_pickup_test.qc:533
Ent VR_ClassTest_Spawn (Str c, glm::vec3 at, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Spawn);
	float t1 = F (83264); // (read before written on a path: the VM's slot)
	int e, w, t0;
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// e.classname = c;
	Ent (e).set (&qfields::classname, c);
	// setorigin(e, at);
	bi::setorigin (Ent (e), at);
	// entity oself = self;
	// self = e;
	{
		const SelfScope selfScope {Ent (e)};
		// if(c == "weapon_axe")           { weapon_axe(); }
		if (QCPP_SEQ (c, qstr::weapon_axe))
		{
			qc::weapon_axe (game::self ());
			// else if(c == "weapon_knight_sword")  { weapon_knight_sword(); }
		}
		else if (QCPP_SEQ (c, qstr::weapon_knight_sword))
		{
			qc::weapon_knight_sword (game::self ());
			// else if(c == "weapon_hknight_sword") { weapon_hknight_sword(); }
		}
		else if (QCPP_SEQ (c, qstr::weapon_hknight_sword))
		{
			qc::weapon_hknight_sword (game::self ());
			// else if(c == "weapon_chainsaw")      { weapon_chainsaw(); }
		}
		else if (QCPP_SEQ (c, qstr::weapon_chainsaw))
		{
			qc::weapon_chainsaw (game::self ());
			// else if(c == "weapon_gruntgun")      { weapon_gruntgun(); }
		}
		else if (QCPP_SEQ (c, qstr::weapon_gruntgun))
		{
			qc::weapon_gruntgun (game::self ());
			// else                                 { weapon_enfrifle(); }
		}
		else
		{
			qc::weapon_enfrifle (game::self ());
			// self = oself;
		}
	}
	// vr_classtest_spawner = e;
	G->vr_classtest_spawner = Ent (e);
	// entity w = nextent(world);
	w = bi::nextent (G->world).ofs ();
	// while(w)
	for (;;)
	{
		frame.loop ();
		if (!w)
			break;
		// if(w != self && w.weapon == wid && w.handtouch && vlen(w.origin - at) < 48)
		t0 = QI (w != G->self.ofs ());
		if (t0)
		{
			t1 = E (w)->weapon == wid;
		}
		t0 = QI (QF (t0) && t1);
		t1 = E (w)->handtouch.bits ();
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = qbi::vlen (E (w)->origin - at) < 48.0f;
		}
		if (QF (t0) && t1)
		{
			// return w;
			return Ent (w);
		}
		// w = nextent(w);
		w = bi::nextent (Ent (w)).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_pickup_test.qc:561
void VR_ClassTest_Take (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Take);
	float oldCatching;
	int oldSelf, oldOther;
	// VRSetEntWeapon(self, cVR_MainHand, WID_FIST);
	qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, 0.0f);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// self.touchinghand = cVR_MainHand;
	game::self ().set (&qfields::touchinghand, qk::cVR_MainHand);
	// w.handtouch_hand = cVR_MainHand;
	w.set (&qfields::handtouch_hand, qk::cVR_MainHand);
	// w.handtouch_ent = self;
	w.set (&qfields::handtouch_ent, G->self);
	// other = self;
	G->other = G->self;
	// self = w;
	G->self = w;
	// float oldCatching = forcegrabCatching;
	oldCatching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = 1.0f;
	// w.handtouch();
	QCALLD (E (w)->handtouch);
	// forcegrabCatching = oldCatching;
	G->forcegrabCatching = oldCatching;
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// };
}

// vr_pickup_test.qc:581
float VR_ClassTest_Fire (Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Fire);
	float clip, clipAfter, fired;
	// float clip = VRGetEntWeaponClip(self, cVR_MainHand);
	clip = qc::VRGetEntWeaponClip (G->self, qk::cVR_MainHand);
	// self.attack_finished = 0;
	game::self ().set (&qfields::attack_finished, 0.0f);
	// W_Attack();
	qc::W_Attack ();
	// float clipAfter = VRGetEntWeaponClip(self, cVR_MainHand);
	clipAfter = qc::VRGetEntWeaponClip (G->self, qk::cVR_MainHand);
	// float fired = self.attack_finished > time || clipAfter < clip;
	fired = (E (G->self)->attack_finished > G->time) || (clipAfter < clip);
	// self.attack_finished - time));
	bi::sprintf (qstr::s_fires_magazine_g_g_attack, what, clip, clipAfter, E (G->self)->attack_finished - G->time);
	qc::VR_Test_Check (fired, Str (QI (F (OFS_RETURN))));
	// self.attack_finished = 0;
	game::self ().set (&qfields::attack_finished, 0.0f);
	// return fired;
	return fired;
}

// vr_pickup_test.qc:596
void VR_ClassTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Run);
	float i, wid, flags, held, t0, t2;
	int c, w;
	// VR_Test_BeginFlags("classtest", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::classtest, qk::VR_TEST_LOUD);
	// makevectors(self.v_angle);
	bi::makevectors (E (G->self)->v_angle);
	// for(float i = 0; i < VR_CLASSTEST_COUNT; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < qk::VR_CLASSTEST_COUNT))
			break;
		// string c = VR_ClassTest_Name(i);
		c = qc::VR_ClassTest_Name (i).id ();
		// float wid = VR_ClassTest_Wid(i);
		wid = qc::VR_ClassTest_Wid (i);
		// entity w = VR_ClassTest_Spawn(c, self.origin + v_forward * 40 + '0 0 8', wid);
		w = qc::VR_ClassTest_Spawn (Str (c), (E (G->self)->origin + (G->v_forward * 40.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f), wid)
		        .ofs ();
		// VR_Test_Check(w != world, sprintf("%s spawns a weapon %g lying ahead", c, wid));
		t0 = w != G->world.ofs ();
		bi::sprintf (qstr::s_spawns_a_weapon_g_lying, c, wid);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_classtest_spawner.modelindex == 0, sprintf("%s: its spawner draws nothing (modelindex %g)", c,
		t0 = E (G->vr_classtest_spawner)->modelindex == 0.0f;
		// vr_classtest_spawner.modelindex));
		bi::sprintf (qstr::s_its_spawner_draws_nothing_modelindex, c, E (G->vr_classtest_spawner)->modelindex);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// continue;
			// float flags = w.weaponflags;
		}
		else
		{
			flags = E (w)->weaponflags;
			// VR_ClassTest_Take(w);
			qc::VR_ClassTest_Take (Ent (w));
			// float held = VRGetEntWeapon(self, cVR_MainHand);
			t0 = E (G->self)->weapon;
			held = t0 + (E (G->self)->weapon2 * 0.0f);
			// VR_Test_Check(held == wid, sprintf("%s picked up: the main hand holds %g (%s)", c, held, WeaponIdToWeaponName(held)));
			t2 = held == wid;
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (held).id ();
			bi::sprintf (qstr::s_picked_up_the_main_hand, c, held, F (OFS_RETURN));
			qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
			// if(i == 2)
			if (i == 2.0f)
			{
				// VR_Test_Check(flags & QVR_WPNFLAG_USE_SECONDARY_AMMO, sprintf("%s: the hell knight's sword (flags %g)", c, flags));
				t2 = (float)((int)flags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
				bi::sprintf (qstr::s_the_hell_knight_s_sword, c, flags);
				qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
			}
			// if(wid == WID_GRUNTGUN || wid == WID_ENFRIFLE)
			if ((wid == 15.0f) || (wid == 16.0f))
			{
				// VR_ClassTest_Fire(c); // (the melee weapons strike by their swing, not the trigger: nothing to fire)
				qc::VR_ClassTest_Fire (Str (c));
			}
			// VRSetEntWeapon(self, cVR_MainHand, WID_FIST);
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, 0.0f);
			// }
		}
		i = i + 1.0f;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_pickup_test.qc:632
void VR_ClassTest_SaveSpawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_SaveSpawn);
	const Ent self = game::self ();
	int w, ternary;
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// entity w = VR_ClassTest_Spawn("weapon_gruntgun", self.origin + v_forward * 40 + '0 0 8', WID_GRUNTGUN);
	w = qc::VR_ClassTest_Spawn (qstr::weapon_gruntgun,
	                            (self->origin + (G->v_forward * 40.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
	                            15.0f)
	        .ofs ();
	// bprint(sprintf("classsave: weapon_gruntgun %s\n", w != world ? "lying ahead" : "missing"));
	if (w != G->world.ofs ())
	{
		ternary = qstr::lying_ahead.id ();
	}
	else
	{
		ternary = qstr::missing.id ();
	}
	bi::bprint (bi::sprintf (qstr::classsave_weapon_gruntgun_s_nl, ternary));
	// };
}

// vr_pickup_test.qc:639
void VR_ClassTest_SaveTake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_SaveTake);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	float t2 = F (77503); // (read before written on a path: the VM's slot)
	float t0;
	int best, w;
	// VR_Test_BeginFlags("classsave", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::classsave, qk::VR_TEST_LOUD);
	// entity best = world;
	best = G->world.ofs ();
	// entity w = nextent(world);
	w = bi::nextent (G->world).ofs ();
	// while(w)
	for (;;)
	{
		frame.loop ();
		if (!w)
			break;
		// if(w != self && w.weapon == WID_GRUNTGUN && w.handtouch &&
		t0 = w != G->self.ofs () && E (w)->weapon == 15.0f;
		t1 = E (w)->handtouch.bits ();
		t0 = t0 && t1;
		if (QI (t0))
		{
			// (best == world || vlen(w.origin - self.origin) < vlen(best.origin - self.origin)))
			t1 = best == G->world.ofs ();
			if (!QI (t1))
			{
				t2 = qbi::vlen (E (w)->origin - E (G->self)->origin);
				t2 = t2 < qbi::vlen (E (best)->origin - E (G->self)->origin);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// best = w;
			best = w;
		}
		// w = nextent(w);
		w = bi::nextent (Ent (w)).ofs ();
	}
	// }
	// VR_Test_Check(best != world, "the grunt's gun is still lying there after the load");
	qc::VR_Test_Check (float (best != G->world.ofs ()), qstr::the_grunt_s_gun_is_still);
	// if(best != world)
	if (best != G->world.ofs ())
	{
		// VR_ClassTest_Take(best);
		qc::VR_ClassTest_Take (Ent (best));
		// VR_Test_Check(VRGetEntWeapon(self, cVR_MainHand) == WID_GRUNTGUN, "and is picked up into the main hand");
		t0 = E (G->self)->weapon;
		qc::VR_Test_Check (float ((t0 + (E (G->self)->weapon2 * 0.0f)) == 15.0f), qstr::and_is_picked_up_into_the);
		// VR_ClassTest_Fire("weapon_gruntgun");
		qc::VR_ClassTest_Fire (qstr::weapon_gruntgun);
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_pickup_test.qc:674
void VR_KeyTipTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KeyTipTest_Start);
	int crate;
	glm::vec3 at;
	// VR_Test_BeginFlags("keytip test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::keytip_test, qk::VR_TEST_LOUD);
	// keytip_tip = find(world, tipname, "t2_key_held");
	G->keytip_tip = Ent (bi::find (G->world, fld::tipname, qstr::t2_key_held).ofs ());
	// entity crate = find(world, contents_name, "r6_key");
	crate = bi::find (G->world, fld::contents_name, qstr::r6_key).ofs ();
	// if(keytip_tip == world || crate == world)
	if ((G->keytip_tip == G->world) || (crate == G->world.ofs ()))
	{
		// VR_Test_Check(FALSE, "the tutorial's keycard crate and its tip t2_key_held (map vrtutorial)");
		qc::VR_Test_Check (0.0f, qstr::the_tutorial_s_keycard_crate_and);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// VR_Test_Check(!keytip_tip.tip_on, "its tip waits before the card is out");
	qc::VR_Test_Check (float (!E (G->keytip_tip)->tip_on), qstr::its_tip_waits_before_the_card);
	// viewmessage(self, "", 0); // (the welcome off the view: no tip shows while it is up)
	bi::viewmessage (G->self, qstr::empty, 0.0f);
	// vector at = crate.origin;
	at = E (crate)->origin;
	// at_y = at_y - 96; // (south of it, facing it)
	at.y = at.y - 96.0f;
	// at_z = crate.absmin_z + 25;
	at.z = E (crate)->absmin.z + 25.0f;
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles = '0 90 0';
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 90.0f, 0.0f));
	// self.fixangle = TRUE;
	game::self ().set (&qfields::fixangle, 1.0f);
	// T_Damage(crate, self, self, crate.health + 100);
	qc::T_Damage (Ent (crate), G->self, G->self, E (crate)->health + 100.0f);
	// keytip_step = 1;
	G->keytip_step = 1.0f;
	// keytip_frames = 0;
	G->keytip_frames = 0.0f;
	// };
}

// vr_pickup_test.qc:699
void VR_KeyTipTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KeyTipTest_Frame);
	float flat, t0, t1;
	int kself;
	glm::vec3 v4;
	// if(!keytip_step)
	if (!QI (G->keytip_step))
	{
		// return;
		return;
	}
	// keytip_frames++;
	G->keytip_frames = G->keytip_frames + 1.0f;
	// if(keytip_frames > 360)
	if (G->keytip_frames > 360.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out in step %g", keytip_step));
		bi::sprintf (qstr::timed_out_in_step_g, G->keytip_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// keytip_step = 0;
		G->keytip_step = 0.0f;
		// return;
		return;
	}
	// float flat = VR_FlatPlay(self);
	flat = qc::VR_FlatPlay (G->self);
	// if(keytip_step == 1)
	if (G->keytip_step == 1.0f)
	{
		// keytip_key = find(world, targetname, "r6_key");
		G->keytip_key = Ent (bi::find (G->world, fld::targetname, qstr::r6_key).ofs ());
		// if(keytip_key == world)
		if (G->keytip_key == G->world)
		{
			// return;
			return;
		}
		// VR_Test_Check(keytip_key.classname == "item_key1", "the crate's card has its contents_name (r6_key)");
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->keytip_key)->classname, qstr::item_key1)), qstr::the_crate_s_card_has_its);
		// VR_Test_Check(!keytip_tip.tip_on, "the card lying out: its tip still waits");
		qc::VR_Test_Check (float (!E (G->keytip_tip)->tip_on), qstr::the_card_lying_out_its_tip);
		// if(flat && keytip_key.handtouch != VR_Carry_Handtouch)
		t0 = flat != 0.0f;
		if (QI (t0))
		{
			t0 = E (G->keytip_key)->handtouch != G->VR_Carry_Handtouch;
		}
		if (flat && t0)
		{
			// dprint("keytip test: flat play: the card is taken by touch\n");
			bi::dprint (qstr::keytip_test_flat_play_the_card);
			// entity kself = self;
			kself = G->self.ofs ();
			// other = self;
			G->other = G->self;
			// self = keytip_key;
			G->self = G->keytip_key;
			// self.handtouch();
			QCALLD (E (G->self)->handtouch);
			// self = kself;
			G->self = Ent (kself);
			// keytip_step = 2;
			G->keytip_step = 2.0f;
			// keytip_frames = 0;
			G->keytip_frames = 0.0f;
			// return;
			return;
		}
		// setorigin(keytip_key, VRGetHandPos(cVR_MainHand) - (keytip_key.mins + keytip_key.maxs) * 0.5);
		v4 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
		bi::setorigin (G->keytip_key, v4 - ((E (G->keytip_key)->mins + E (G->keytip_key)->maxs) * 0.5f));
		// VR_Carry_Start(self, cVR_MainHand, keytip_key);
		qc::VR_Carry_Start (G->self, qk::cVR_MainHand, G->keytip_key);
		// keytip_step = 2;
		G->keytip_step = 2.0f;
		// keytip_frames = 0;
		G->keytip_frames = 0.0f;
		// return;
		return;
	}
	// if(keytip_step == 2 && flat)
	if ((G->keytip_step == 2.0f) && flat)
	{
		// if(keytip_key.model != string_null)
		if (QI (QCPP_SNE (E (G->keytip_key)->model, G->string_null)))
		{
			// return;
			return;
		}
		// VR_Test_Check(self.items & IT_KEY1, "flat play: the card taken at once (E or a touch)");
		qc::VR_Test_Check ((float)((int)E (G->self)->items & (int)qk::IT_KEY1), qstr::flat_play_the_card_taken_at);
		// VR_Test_Check(!keytip_tip.tip_on, "flat play: its tip never let out");
		qc::VR_Test_Check (float (!E (G->keytip_tip)->tip_on), qstr::flat_play_its_tip_never_let);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// keytip_step = 0;
		G->keytip_step = 0.0f;
		// return;
		return;
	}
	// if(keytip_step == 2)
	if (G->keytip_step == 2.0f)
	{
		// if(!keytip_tip.tip_on)
		if (!QI (E (G->keytip_tip)->tip_on))
		{
			// return;
			return;
		}
		// VR_Test_Check(keytip_key.tip_grabbed && keytip_key.carry_player == self && keytip_frames <= 2,
		t0 = E (G->keytip_key)->tip_grabbed;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (G->keytip_key)->carry_player == G->self;
		}
		t0 = t0 && t1;
		// "held in the main hand: its tip let out at once");
		qc::VR_Test_Check (float (t0 && float (G->keytip_frames <= 2.0f)), qstr::held_in_the_main_hand_its);
		// keytip_step = 3;
		G->keytip_step = 3.0f;
		// keytip_frames = 0;
		G->keytip_frames = 0.0f;
		// return;
		return;
	}
	// if(keytip_step == 3)
	if (G->keytip_step == 3.0f)
	{
		// if(keytip_frames == 60)
		if (G->keytip_frames == 60.0f)
		{
			// localcmd("screenshot\n");
			bi::localcmd (qstr::screenshot_nl);
		}
		// if(keytip_frames < 66)
		if (G->keytip_frames < 66.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(keytip_key.carry_player == self, "still held");
		qc::VR_Test_Check (float (E (G->keytip_key)->carry_player == G->self), qstr::still_held);
		// VR_PickupObj_Holster(cVR_MainHand, keytip_key);
		qc::VR_PickupObj_Holster (qk::cVR_MainHand, G->keytip_key);
		// VR_Test_Check(self.items & IT_KEY1, "let go of at a holster: kept");
		qc::VR_Test_Check ((float)((int)E (G->self)->items & (int)qk::IT_KEY1), qstr::let_go_of_at_a_holster);
		// VR_Test_Check(keytip_key.model == string_null, "the card gone (its tip with it)");
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->keytip_key)->model, G->string_null)), qstr::the_card_gone_its_tip_with);
		// keytip_step = 4;
		G->keytip_step = 4.0f;
		// keytip_frames = 0;
		G->keytip_frames = 0.0f;
		// return;
		return;
	}
	// if(keytip_step == 4)
	if (G->keytip_step == 4.0f)
	{
		// if(keytip_frames == 45) // (its panel faded: 0.4 s)
		if (G->keytip_frames == 45.0f)
		{
			// localcmd("screenshot\n");
			bi::localcmd (qstr::screenshot_nl);
		}
		// if(keytip_frames < 50)
		if (G->keytip_frames < 50.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(keytip_tip.tip_on, "its tip stays let out (shown once: tips_seen)");
		qc::VR_Test_Check (E (G->keytip_tip)->tip_on, qstr::its_tip_stays_let_out_shown);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// keytip_step = 0;
		G->keytip_step = 0.0f;
	}
	// };
}

// vr_pickup_test.qc:810
void VR_TutPitTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TutPitTest_Start);
	float t0, t1;
	int spiker, lobber, oself, spike, nade, e;
	// VR_Test_BeginFlags("tutpit test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::tutpit_test, qk::VR_TEST_LOUD);
	// VR_Test_Check(!deathmatch && !coop && !cvar_hget(cvarh_teamplay), sprintf("a single-player game (deathmatch %g, "
	t1 = !G->coop;
	t0 = ((!G->deathmatch) && t1) && !qbi::cvar_hget (G->cvarh_teamplay);
	// "coop %g, teamplay %g)", deathmatch, coop, cvar_hget(cvarh_teamplay)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_teamplay);
	bi::sprintf (qstr::a_single_player_game_deathmatch_g, G->deathmatch, G->coop, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// entity spiker = find(world, targetname, "r13_spike");
	spiker = bi::find (G->world, fld::targetname, qstr::r13_spike).ofs ();
	// entity lobber = find(world, targetname, "r13_grenade");
	lobber = bi::find (G->world, fld::targetname, qstr::r13_grenade).ofs ();
	// if(mapname != "vrtutorial" || spiker == world || lobber == world)
	t0 = QCPP_SNE (G->mapname, qstr::vrtutorial) || (spiker == G->world.ofs ());
	t1 = lobber == G->world.ofs ();
	if (t0 || t1)
	{
		// VR_Test_Check(FALSE, "lesson 13's shooters r13_spike and r13_grenade (map vrtutorial)");
		qc::VR_Test_Check (0.0f, qstr::lesson_13_s_shooters_r13_spike);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// setorigin(self, '2304 -560 -120'); // (west of the pit, in the shooters' line)
	bi::setorigin (G->self, glm::vec3 (2304.0f, -560.0f, -120.0f));
	// entity oself = self;
	oself = G->self.ofs ();
	// activator = self;
	G->activator = G->self;
	// self = spiker;
	G->self = Ent (spiker);
	// self.use();
	QCALLD (E (G->self)->use);
	// self = lobber;
	G->self = Ent (lobber);
	// self.use();
	QCALLD (E (G->self)->use);
	// self = oself;
	G->self = Ent (oself);
	// entity spike = world;
	spike = G->world.ofs ();
	// entity nade = world;
	nade = G->world.ofs ();
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e != world)
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// if(e.owner == spiker && e.classname == "spike")
		t0 = E (e)->owner.ofs () == spiker;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (e)->classname, qstr::spike);
		}
		if (t0 && t1)
		{
			// spike = e;
			spike = e;
		}
		// if(e.owner == lobber && e.classname == "ogre_grenade")
		t0 = E (e)->owner.ofs () == lobber;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (e)->classname, qstr::ogre_grenade);
		}
		if (t0 && t1)
		{
			// nade = e;
			nade = e;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// VR_Test_Check(spike != world && VR_Deflect_IsProjectile(spike), "the SPIKE shooter's spike can be batted back "
	t0 = spike != G->world.ofs ();
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Deflect_IsProjectile (Ent (spike));
	}
	// "(an enemy's shot: VR_Deflect_IsProjectile)");
	qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::the_spike_shooter_s_spike_can);
	// VR_Test_Check(nade != world && nade.vr_grenade, "the GRENADE shooter's grenade can be caught or batted (a VR grenade)");
	qc::VR_Test_Check (float (float (nade != G->world.ofs ()) && E (nade)->vr_grenade),
	                   qstr::the_grenade_shooter_s_grenade_can);
	// if(spike != world)
	if (spike != G->world.ofs ())
	{
		// remove(spike);
		bi::remove (Ent (spike));
	}
	// if(nade != world)
	if (nade != G->world.ofs ())
	{
		// remove(nade);
		bi::remove (Ent (nade));
	}
	// setorigin(self, '2544 -780 -200');
	bi::setorigin (G->self, glm::vec3 (2544.0f, -780.0f, -200.0f));
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// tutpit_step = 1;
	G->tutpit_step = 1.0f;
	// tutpit_frames = 0;
	G->tutpit_frames = 0.0f;
	// };
}

// vr_pickup_test.qc:865
void VR_TutPitTest_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TutPitTest_Frame);
	float t1 = F (83286); // (read before written on a path: the VM's slot)
	float t0;
	// tutpit_frames++;
	G->tutpit_frames = G->tutpit_frames + 1.0f;
	// if(self.health <= 0 || self.deadflag != DEAD_NO)
	t0 = self->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = self->deadflag != qk::DEAD_NO;
	}
	if (t0 || t1)
	{
		// VR_Test_Check(tutpit_frames <= 72, sprintf("dead %g frames (%.2f s) after the drop into the pit (at most 72)",
		t0 = G->tutpit_frames <= 72.0f;
		// tutpit_frames, tutpit_frames / 72));
		bi::sprintf (qstr::dead_g_frames_2f_s_after, G->tutpit_frames, G->tutpit_frames / 72.0f);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// tutpit_step = 0;
		G->tutpit_step = 0.0f;
		// return;
		return;
	}
	// if(tutpit_frames > 72 * 20)
	if (G->tutpit_frames > 1440.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: alive 20 s in the pit (health %g, at %v)", self.health, self.origin));
		bi::sprintf (qstr::timed_out_alive_20_s_in, self->health, self->origin);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// tutpit_step = 0;
		G->tutpit_step = 0.0f;
	}
	// };
}

// vr_pickup_test.qc:893
void VR_PalmRestTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmRestTest_Start);
	// VR_Test_BeginFlags("palmrest test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::palmrest_test, qk::VR_TEST_LOUD);
	// localcmd("vr_mock_hand main 0.1 1.0 -0.35 0 0 -90; vr_mock_button main grip 1\n");
	bi::localcmd (qstr::vr_mock_hand_main_0_1);
	// palmrest_step = 1;
	G->palmrest_step = 1.0f;
	// palmrest_frames = 0;
	G->palmrest_frames = 0.0f;
	// palmrest_gun = world;
	G->palmrest_gun = G->world;
	// };
}

// vr_pickup_test.qc:902
void VR_PalmRestTest_To (float to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmRestTest_To);
	// palmrest_step = to;
	G->palmrest_step = to;
	// palmrest_frames = 0;
	G->palmrest_frames = 0.0f;
	// };
}

// vr_pickup_test.qc:909
void VR_PalmRestTest_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmRestTest_Frame);
	float t1 = F (83286); // (read before written on a path: the VM's slot)
	float t10 = F (83304); // (read before written on a path: the VM's slot)
	float least, ternary, ternary_77502, t0, t4;
	int e;
	// if(!palmrest_step)
	if (!QI (G->palmrest_step))
	{
		// return;
		return;
	}
	// palmrest_frames++;
	G->palmrest_frames = G->palmrest_frames + 1.0f;
	// if(palmrest_frames > 360)
	if (G->palmrest_frames > 360.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out in step %g", palmrest_step));
		bi::sprintf (qstr::timed_out_in_step_g, G->palmrest_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// localcmd("vr_mock_button main grip 0\n");
		bi::localcmd (qstr::vr_mock_button_main_grip_0);
		// palmrest_step = 0;
		G->palmrest_step = 0.0f;
		// return;
		return;
	}
	// if(palmrest_step == 1)
	if (G->palmrest_step == 1.0f)
	{
		// if(palmrest_frames == 36 && VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand))
		t0 = G->palmrest_frames == 36.0f;
		if (QI (t0))
		{
			t1 = self->vrbits0;
			t4 = !(!(float)((int)t1 & 8));
			t10 = t4 + ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
		}
		if (t0 && t10)
		{
			// localcmd("impulse 154\n");
			bi::localcmd (qstr::impulse_154_nl);
		}
		// if(palmrest_frames > 36 && self.weapon == WID_SHOTGUN)
		t0 = G->palmrest_frames > 36.0f;
		if (QI (t0))
		{
			t1 = self->weapon == 4.0f;
		}
		if (t0 && t1)
		{
			// VR_PalmRestTest_To(2);
			qc::VR_PalmRestTest_To (2.0f);
		}
		// return;
		return;
	}
	// if(palmrest_step == 2)
	if (G->palmrest_step == 2.0f)
	{
		// if(palmrest_frames < 36)
		if (G->palmrest_frames < 36.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(self.weapon == WID_SHOTGUN, "the given shotgun in the gripping main hand");
		qc::VR_Test_Check (float (self->weapon == 4.0f), qstr::the_given_shotgun_in_the_gripping);
		// localcmd("vr_mock_button main grip 0\n");
		bi::localcmd (qstr::vr_mock_button_main_grip_0);
		// VR_PalmRestTest_To(3);
		qc::VR_PalmRestTest_To (3.0f);
		// return;
		return;
	}
	// if(palmrest_step == 3)
	if (G->palmrest_step == 3.0f)
	{
		// if(palmrest_frames < 72)
		if (G->palmrest_frames < 72.0f)
		{
			// return;
			return;
		}
		// float least = 999999;
		least = 999999.0f;
		// entity e = find(world, classname, "thrown_weapon");
		e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		// while(e != world)
		for (;;)
		{
			frame.loop ();
			if (!(e != G->world.ofs ()))
				break;
			// if(vlen(e.origin - self.handpos) < least)
			t0 = qbi::vlen (E (e)->origin - self->handpos) < least;
			if (QI (t0))
			{
				// least = vlen(e.origin - self.handpos);
				least = qbi::vlen (E (e)->origin - self->handpos);
				// palmrest_gun = e;
				G->palmrest_gun = Ent (e);
			}
			// e = find(e, classname, "thrown_weapon");
			e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// }
		// VR_Test_Check(self.weapon != WID_SHOTGUN && palmrest_gun != world, "let go of: out of the hand");
		t1 = G->palmrest_gun != G->world;
		qc::VR_Test_Check (float (float (self->weapon != 4.0f) && t1), qstr::let_go_of_out_of_the);
		// VR_Test_Check(palmrest_gun != world && palmrest_gun.origin_z < self.absmin_z + 12,
		t0 = G->palmrest_gun != G->world && E (G->palmrest_gun)->origin.z < (self->absmin.z + 12.0f);
		// palmrest_gun != world ? self.handpos_z - palmrest_gun.origin_z : 0,
		if (G->palmrest_gun != G->world)
		{
			ternary = self->handpos.z - E (G->palmrest_gun)->origin.z;
		}
		else
		{
			ternary = 0.0f;
			// palmrest_gun != world ? palmrest_gun.origin_z - self.absmin_z : 0));
		}
		if (G->palmrest_gun != G->world)
		{
			ternary_77502 = E (G->palmrest_gun)->origin.z - self->absmin.z;
		}
		else
		{
			ternary_77502 = 0.0f;
		}
		bi::sprintf (qstr::it_passes_through_the_open_hand, ternary, ternary_77502);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// palmrest_step = 0;
		G->palmrest_step = 0.0f;
	}
	// };
}

// vr_pickup_test.qc:993
void VR_PalmGrabTest_To (float to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_To);
	// palmgrab_step = to;
	G->palmgrab_step = to;
	// palmgrab_frames = 0;
	G->palmgrab_frames = 0.0f;
	// };
}

// vr_pickup_test.qc:1000
void VR_PalmGrabTest_Off (float grip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Off);
	// palmgrab_trk_z, grip));
	bi::localcmd (bi::sprintf (qstr::vr_mock_hand_off_g_g, G->palmgrab_trk.x, G->palmgrab_trk.y, G->palmgrab_trk.z, grip));
	// };
}

// vr_pickup_test.qc:1007
void VR_PalmGrabTest_Steer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Steer);
	float t1;
	glm::vec3 e, v0;
	// makevectors([0, self.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->angles.y);
	// vector e = (palmgrab_mark - self.offhandpos) / VRMetersToUnits();
	v0 = G->palmgrab_mark - self->offhandpos;
	t1 = 1.0f / qc::VRMetersToUnits ();
	e = v0 * t1;
	// palmgrab_trk_x += e * v_right;
	G->palmgrab_trk.x = G->palmgrab_trk.x + qdot (e, G->v_right);
	// palmgrab_trk_y += e_z;
	G->palmgrab_trk.y = G->palmgrab_trk.y + e.z;
	// palmgrab_trk_z -= e * v_forward;
	G->palmgrab_trk.z = G->palmgrab_trk.z - qdot (e, G->v_forward);
	// };
}

// vr_pickup_test.qc:1017
Ent VR_PalmGrabTest_Gun (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Gun);
	float least;
	int best, e;
	bool t0;
	// float least = 999999;
	least = 999999.0f;
	// entity best = world;
	best = G->world.ofs ();
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e != world)
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// if(vlen(e.origin - p) < least)
		t0 = qbi::vlen (E (e)->origin - p) < least;
		if (t0)
		{
			// least = vlen(e.origin - p);
			least = qbi::vlen (E (e)->origin - p);
			// best = e;
			best = e;
		}
		// e = find(e, classname, "thrown_weapon");
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// return best;
	return Ent (best);
}

// vr_pickup_test.qc:1034
void VR_PalmGrabTest_Start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Start);
	int e, next;
	// VR_Test_BeginFlags("palmgrab test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::palmgrab_test, qk::VR_TEST_LOUD);
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e != world) // (none other lying about: the one let go of is the one taken)
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// entity next = find(e, classname, "thrown_weapon");
		next = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		// remove(e);
		bi::remove (Ent (e));
		// e = next;
		e = next;
	}
	// }
	// self.items = self.items | IT_SHOTGUN;
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_SHOTGUN));
	// VRSetEntWeapon(self, cVR_OffHand, WID_FIST);
	qc::VRSetEntWeapon (self, qk::cVR_OffHand, 0.0f);
	// W_SetCurrentAmmoFor(cVR_OffHand);
	qc::W_SetCurrentAmmoFor (self, qk::cVR_OffHand);
	// palmgrab_gun = world;
	G->palmgrab_gun = G->world;
	// palmgrab_trk = '-0.35 0.9 -0.2';
	G->palmgrab_trk = glm::vec3 (-0.349999994f, 0.899999976f, -0.200000003f);
	// localcmd("vr_test_handcontact 0 0; vr_mock_button main grip 1; vr_mock_hand main 0.1 0.35 -0.45 69 0 0\n");
	bi::localcmd (qstr::vr_test_handcontact_0_0_vr);
	// VR_PalmGrabTest_Off(0);
	qc::VR_PalmGrabTest_Off (0.0f);
	// VR_PalmGrabTest_To(1);
	qc::VR_PalmGrabTest_To (1.0f);
	// };
}

// vr_pickup_test.qc:1054
void VR_PalmGrabTest_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_End);
	// localcmd("vr_test_handcontact 0 0; vr_mock_button off grip 0; vr_mock_button main grip 0\n");
	bi::localcmd (qstr::vr_test_handcontact_0_0_vr_2);
	// palmgrab_step = 0;
	G->palmgrab_step = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_pickup_test.qc:1062
void VR_PalmGrabTest_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Frame);
	float t7 = F (83301); // (read before written on a path: the VM's slot)
	float t16 = F (83310); // (read before written on a path: the VM's slot)
	float offWeapon, carried, lies, ternary, off, t2, t5, t10;
	int t6;
	glm::vec3 ternary_77503, v0;
	// palmgrab_frames++;
	G->palmgrab_frames = G->palmgrab_frames + 1.0f;
	// if(palmgrab_frames > 600)
	if (G->palmgrab_frames > 600.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out in step %g", palmgrab_step));
		bi::sprintf (qstr::timed_out_in_step_g, G->palmgrab_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_PalmGrabTest_End();
		qc::VR_PalmGrabTest_End ();
		// return;
		return;
	}
	// float offWeapon = VRGetEntWeapon(self, cVR_OffHand);
	t2 = self->weapon2;
	offWeapon = (self->weapon * 0.0f) + t2;
	// float carried = VRGetEntWeaponFlags(self, cVR_OffHand) & QVR_WPNFLAG_FOREGRIP_CARRIED;
	t5 = self->weaponflags2;
	carried = (float)((int)((self->weaponflags * 0.0f) + t5) & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
	// if(palmgrab_step == 1)
	if (G->palmgrab_step == 1.0f)
	{
		// if(palmgrab_frames == 36 && VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand))
		t6 = QI (G->palmgrab_frames == 36.0f);
		if (t6)
		{
			t10 = !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
			t16 = t10 + ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
		}
		if (QF (t6) && t16)
		{
			// VRSetEntWeapon(self, cVR_MainHand, WID_SHOTGUN);
			qc::VRSetEntWeapon (self, qk::cVR_MainHand, 4.0f);
			// W_SetCurrentAmmoFor(cVR_MainHand);
			qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
		}
		// if(palmgrab_frames == 72)
		if (G->palmgrab_frames == 72.0f)
		{
			// localcmd("vr_mock_button main grip 0\n");
			bi::localcmd (qstr::vr_mock_button_main_grip_0);
		}
		// if(palmgrab_frames == 84)
		if (G->palmgrab_frames == 84.0f)
		{
			// localcmd("vr_mock_hand main 0.45 1.0 -0.2 0 0 0\n");
			bi::localcmd (qstr::vr_mock_hand_main_0_45);
			// VR_PalmGrabTest_To(2);
			qc::VR_PalmGrabTest_To (2.0f);
		}
		// return;
		return;
	}
	// if(palmgrab_step == 2)
	if (G->palmgrab_step == 2.0f)
	{
		// if(palmgrab_frames < 108)
		if (G->palmgrab_frames < 108.0f)
		{
			// return;
			return;
		}
		// palmgrab_gun = VR_PalmGrabTest_Gun(self.origin);
		G->palmgrab_gun = qc::VR_PalmGrabTest_Gun (self->origin);
		// float lies = palmgrab_gun != world && palmgrab_gun.origin_z < self.absmin_z + 12 &&
		t6 = QI (G->palmgrab_gun != G->world);
		if (t6)
		{
			t7 = E (G->palmgrab_gun)->origin.z < (self->absmin.z + 12.0f);
		}
		t6 = QI (QF (t6) && t7);
		if (t6)
		{
			// vlen(palmgrab_gun.velocity) < 1;
			t7 = qbi::vlen (E (G->palmgrab_gun)->velocity) < 1.0f;
		}
		lies = QF (t6) && t7;
		// palmgrab_gun != world ? palmgrab_gun.origin_z - self.absmin_z : -1));
		if (G->palmgrab_gun != G->world)
		{
			ternary = E (G->palmgrab_gun)->origin.z - self->absmin.z;
		}
		else
		{
			ternary = -1.0f;
		}
		bi::sprintf (qstr::the_shotgun_let_go_of_lies, ternary);
		qc::VR_Test_Check (lies, Str (QI (F (OFS_RETURN))));
		// if(!lies)
		if (!QI (lies))
		{
			// VR_PalmGrabTest_End();
			qc::VR_PalmGrabTest_End ();
			// return;
			return;
		}
		// palmgrab_trk = '0.1 0.35 -0.45';
		G->palmgrab_trk = glm::vec3 (0.100000001f, 0.349999994f, -0.449999988f);
		// VR_PalmGrabTest_To(3);
		qc::VR_PalmGrabTest_To (3.0f);
		// return;
		return;
	}
	// if(palmgrab_step == 3)
	if (G->palmgrab_step == 3.0f)
	{
		// if(palmgrab_frames == 1 || palmgrab_frames == 7 || palmgrab_frames == 13 || palmgrab_frames == 19)
		t6 = QI ((G->palmgrab_frames == 1.0f) || (G->palmgrab_frames == 7.0f));
		t6 = QI (QF (t6) || (G->palmgrab_frames == 13.0f));
		if (QF (t6) || (G->palmgrab_frames == 19.0f))
		{
			// palmgrab_mark = palmgrab_gun.origin + (palmgrab_frames == 19 ? '0 0 1' : '0 0 8');
			v0 = E (G->palmgrab_gun)->origin;
			if (G->palmgrab_frames == 19.0f)
			{
				ternary_77503 = glm::vec3 (0.0f, 0.0f, 1.0f);
			}
			else
			{
				ternary_77503 = glm::vec3 (0.0f, 0.0f, 8.0f);
			}
			G->palmgrab_mark = v0 + ternary_77503;
			// if(palmgrab_frames > 1)
			if (G->palmgrab_frames > 1.0f)
			{
				// VR_PalmGrabTest_Steer();
				qc::VR_PalmGrabTest_Steer (self);
			}
			// VR_PalmGrabTest_Off(palmgrab_frames == 19);
			qc::VR_PalmGrabTest_Off (float (G->palmgrab_frames == 19.0f));
			// return;
			return;
		}
		// else if(palmgrab_frames == 30)
		if (G->palmgrab_frames == 30.0f)
		{
			// VR_Test_Check(offWeapon == WID_SHOTGUN && !carried, sprintf("(A) the hand closing on its handle takes it by "
			t6 = QI ((offWeapon == 4.0f) && (!carried));
			// "the handle, in gun mode (off hand %g, carried %g)", offWeapon, carried));
			bi::sprintf (qstr::a_the_hand_closing_on_its, offWeapon, carried);
			qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
			// VR_PalmGrabTest_Off(0); // (let go of: it passes through the open hand to the floor)
			qc::VR_PalmGrabTest_Off (0.0f);
			// VR_PalmGrabTest_To(4);
			qc::VR_PalmGrabTest_To (4.0f);
		}
		// return;
		return;
	}
	// if(palmgrab_step == 4)
	if (G->palmgrab_step == 4.0f)
	{
		// if(palmgrab_frames == 108)
		if (G->palmgrab_frames == 108.0f)
		{
			// palmgrab_gun = VR_PalmGrabTest_Gun(self.offhandpos);
			G->palmgrab_gun = qc::VR_PalmGrabTest_Gun (self->offhandpos);
			// VR_Test_Check(palmgrab_gun != world && offWeapon != WID_SHOTGUN, "(A) let go of, it lies about again");
			qc::VR_Test_Check (float (float (G->palmgrab_gun != G->world) && float (offWeapon != 4.0f)),
			                   qstr::a_let_go_of_it_lies);
			// if(palmgrab_gun == world)
			if (G->palmgrab_gun == G->world)
			{
				// VR_PalmGrabTest_End();
				qc::VR_PalmGrabTest_End ();
				// return;
				return;
			}
			// VR_PalmGrabTest_To(5);
			qc::VR_PalmGrabTest_To (5.0f);
		}
		// return;
		return;
	}
	// if(palmgrab_step == 5 || palmgrab_step == 6)
	if ((G->palmgrab_step == 5.0f) || (G->palmgrab_step == 6.0f))
	{
		// if(palmgrab_frames == 1 || palmgrab_frames == 10 || palmgrab_frames == 19)
		t6 = QI ((G->palmgrab_frames == 1.0f) || (G->palmgrab_frames == 10.0f));
		t7 = G->palmgrab_frames == 19.0f;
		if (QF (t6) || t7)
		{
			// makevectors([0, palmgrab_gun.angles_y, 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->palmgrab_gun)->angles.y);
			// palmgrab_mark = palmgrab_gun.origin + v_forward * 10 + '0 0 12';
			G->palmgrab_mark = (E (G->palmgrab_gun)->origin + (G->v_forward * 10.0f)) + glm::vec3 (0.0f, 0.0f, 12.0f);
			// if(palmgrab_frames > 1)
			if (G->palmgrab_frames > 1.0f)
			{
				// VR_PalmGrabTest_Steer();
				qc::VR_PalmGrabTest_Steer (self);
			}
			// VR_PalmGrabTest_Off(0);
			qc::VR_PalmGrabTest_Off (0.0f);
			// if(palmgrab_frames == 19 && palmgrab_step == 6)
			if (!((G->palmgrab_frames == 19.0f) && (G->palmgrab_step == 6.0f)))
			{
				return;
			}
			// localcmd("vr_test_handcontact 0 1\n");
			bi::localcmd (qstr::vr_test_handcontact_0_1_nl);
			// };
			return;
		}
		// else if(palmgrab_frames == 24)
		if (G->palmgrab_frames == 24.0f)
		{
			// VR_PalmGrabTest_Off(1);
			qc::VR_PalmGrabTest_Off (1.0f);
			// };
			return;
		}
		// else if(palmgrab_frames == 36)
		if (G->palmgrab_frames == 36.0f)
		{
			// float off = vlen(self.offhandpos - palmgrab_mark);
			off = qbi::vlen (self->offhandpos - G->palmgrab_mark);
			// if(palmgrab_step == 5)
			if (G->palmgrab_step == 5.0f)
			{
				// VR_Test_Check(offWeapon != WID_SHOTGUN && palmgrab_gun.classname == "thrown_weapon",
				t6 = QI (offWeapon != 4.0f);
				if (t6)
				{
					t7 = QCPP_SEQ (E (G->palmgrab_gun)->classname, qstr::thrown_weapon);
				}
				t6 = QI (QF (t6) && t7);
				// "its mark)", off));
				bi::sprintf (qstr::c_closing_12_units_over_its, off);
				qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
				// VR_PalmGrabTest_Off(0);
				qc::VR_PalmGrabTest_Off (0.0f);
				// VR_PalmGrabTest_To(6);
				qc::VR_PalmGrabTest_To (6.0f);
				// return;
				return;
			}
			// VR_Test_Check(offWeapon == WID_SHOTGUN && carried, sprintf("(B) the same, the gun against the hand: taken "
			t6 = QI ((offWeapon == 4.0f) && carried);
			// offWeapon, carried, off));
			bi::sprintf (qstr::b_the_same_the_gun_against, offWeapon, carried, off);
			qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
			// VR_PalmGrabTest_End();
			qc::VR_PalmGrabTest_End ();
		}
		// };
	}
}

// vr_pickup_test.qc:1197
void VR_PickupTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Frame);
	float t1 = F (83301); // (read before written on a path: the VM's slot)
	float ask;
	int kp, pself, pgself, tself, p, oself;
	bool t0;
	// VR_LMTest_Frame(); // (its next step, once a load's first frames ran)
	qc::VR_LMTest_Frame ();
	qc::VR_FgAimTest_Frame (); // (27's next step: vr_fgaim_test.cpp)
	// VR_SLTest_Frame();
	qc::VR_SLTest_Frame ();
	// if(keytip_step)
	if (G->keytip_step != 0.0f)
	{
		// entity kp = VR_Player();
		kp = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// entity kself = self;
		// self = kp;
		const SelfScope selfScope {Ent (kp)};
		// if(kp != world)
		if (kp != G->world.ofs ())
		{
			// VR_KeyTipTest_Frame();
			qc::VR_KeyTipTest_Frame ();
		}
		// self = kself;
	}
	// if(palmrest_step && VR_Player() != world)
	t0 = G->palmrest_step != 0.0f;
	if (t0)
	{
		t0 = bi::find (G->world, fld::classname, qstr::player).ofs () != G->world.ofs ();
	}
	if (G->palmrest_step && t0)
	{
		// entity pself = self;
		pself = G->self.ofs ();
		// self = VR_Player();
		G->self = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// VR_PalmRestTest_Frame();
		qc::VR_PalmRestTest_Frame (game::self ());
		// self = pself;
		G->self = Ent (pself);
	}
	// if(palmgrab_step && VR_Player() != world)
	t0 = G->palmgrab_step != 0.0f;
	if (t0)
	{
		t0 = bi::find (G->world, fld::classname, qstr::player).ofs () != G->world.ofs ();
	}
	if (G->palmgrab_step && t0)
	{
		// entity pgself = self;
		pgself = G->self.ofs ();
		// self = VR_Player();
		G->self = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// VR_PalmGrabTest_Frame();
		qc::VR_PalmGrabTest_Frame (game::self ());
		// self = pgself;
		G->self = Ent (pgself);
	}
	// if(vr_rdt_step && VR_Player() != world)
	t0 = G->vr_rdt_step != 0.0f;
	if (t0)
	{
		t0 = bi::find (G->world, fld::classname, qstr::player).ofs () != G->world.ofs ();
	}
	if (G->vr_rdt_step && t0)
	{
		// VR_ReadyTest_Frame();
		qc::VR_ReadyTest_Frame ();
	}
	// if(tutpit_step && VR_Player() != world)
	t0 = G->tutpit_step != 0.0f;
	if (t0)
	{
		t0 = bi::find (G->world, fld::classname, qstr::player).ofs () != G->world.ofs ();
	}
	if (G->tutpit_step && t0)
	{
		// entity tself = self;
		tself = G->self.ofs ();
		// self = VR_Player();
		G->self = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// VR_TutPitTest_Frame();
		qc::VR_TutPitTest_Frame (game::self ());
		// self = tself;
		G->self = Ent (tself);
	}
	// float ask = cvar_hget(cvarh_vr_pickup_test);
	ask = qbi::cvar_hget (G->cvarh_vr_pickup_test);
	// if(!ask)
	if (!QI (ask))
	{
		// return;
		return;
	}
	// if(ask == 16 && VR_Player() == world)
	t0 = ask == 16.0f;
	if (t0)
	{
		t1 = bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ();
	}
	if (t0 && t1)
	{
		// return; // (asked with `vr_scenario`'s map: kept until the player is in)
		return;
	}
	// cvar_set("vr_pickup_test", "0");
	bi::cvar_set (qstr::vr_pickup_test, qstr::n0);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(ask == 25)
	if (ask == 25.0f)
	{
		// if(p == world)
		if (p == G->world.ofs ())
		{
			// return;
			return;
		}
		// entity tpself = self;
		// self = p;
		const SelfScope selfScope2 {Ent (p)};
		// VR_TutPitTest_Start();
		qc::VR_TutPitTest_Start ();
		// self = tpself;
		// return;
		return;
	}
	// if(p == world || deathmatch || coop)
	if (((p == G->world.ofs ()) || G->deathmatch) || G->coop)
	{
		// return;
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// if(ask == 1)
	switch (qcpp_case (ask))
	{
		case 1:
			// VR_PickupTest_Row();
			qc::VR_PickupTest_Row ();
			// else if(ask == 2)
			break;
		case 2:
			// VR_PickupTest_Take();
			qc::VR_PickupTest_Take ();
			// else if(ask == 3)
			break;
		case 3:
			// VR_PickupTest_View();
			qc::VR_PickupTest_View (game::self ());
			// else if(ask == 4)
			break;
		case 4:
			// VR_PickupTest_EnemyGuns();
			qc::VR_PickupTest_EnemyGuns (game::self ());
			// else if(ask == 5)
			break;
		case 5:
			// VR_PickupTest_Lying(p);
			qc::VR_PickupTest_Lying (Ent (p));
			// else if(ask == 6)
			break;
		case 6:
			// VR_PickupTest_Float();
			qc::VR_PickupTest_Float ();
			// else if(ask == 7)
			break;
		case 7:
			// VR_SlotTest_Run(); // (vr_axestick_test.qc: the hand slot's busy kinds)
			qc::VR_SlotTest_Run ();
			// else if(ask == 8)
			break;
		case 8:
			// VR_FgBusyTest_Run(); // (the force grab refuses a busy hand: VR_Hand_Free)
			qc::VR_FgBusyTest_Run ();
			// else if(ask == 9)
			break;
		case 9:
			// VR_ClassTest_Run(); // the weapon_* classnames (buttons.qc VR_WeaponClass_Spawn)
			qc::VR_ClassTest_Run ();
			// else if(ask == 10)
			break;
		case 10:
			// VR_ClassTest_SaveSpawn();
			qc::VR_ClassTest_SaveSpawn ();
			// else if(ask == 11)
			break;
		case 11:
			// VR_ClassTest_SaveTake();
			qc::VR_ClassTest_SaveTake ();
			// else if(ask == 12)
			break;
		case 12:
			// VR_LMTest_Start();
			qc::VR_LMTest_Start ();
			// else if(ask == 13)
			break;
		case 13:
			// VR_KeyTipTest_Start(); // (the tutorial's keycard tip; VR_KeyTipTest_Frame runs it on)
			qc::VR_KeyTipTest_Start ();
			// else if(ask == 14)
			break;
		case 14:
			// VR_MeleeOnlyTest_Run(); // (Melee Only's refusals: vr_meleeonly_test.qc)
			qc::VR_MeleeOnlyTest_Run ();
			// else if(ask == 15)
			break;
		case 15:
			// VR_MeleeOnlyBotTest_Run(); // (bots under Melee Only: vr_meleeonly_bot_test.qc)
			qc::VR_MeleeOnlyBotTest_Run ();
			// else if(ask == 16)
			break;
		case 16:
			// VR_SLTest_Start(); // (a Test scene through a save and a load: vr_saveload_test.qc; VR_SLTest_Frame runs it on)
			qc::VR_SLTest_Start ();
			// else if(ask == 17)
			break;
		case 17:
			// VR_PalmGrabTest_Start(); // (a gun resting on the open off palm taken by closing it; VR_PalmGrabTest_Frame runs it on)
			qc::VR_PalmGrabTest_Start (game::self ());
			// else if(ask == 18)
			break;
		case 18:
			// VR_PalmRestTest_Start(); // (a gun on the open palm taken back by closing the hand; VR_PalmRestTest_Frame runs it on)
			qc::VR_PalmRestTest_Start ();
			// else if(ask == 19)
			break;
		case 19:
			// VR_ItemTargetsTest_Run(); // (an item's targets fire only when it is taken: vr_itemrules_test.qc)
			qc::VR_ItemTargetsTest_Run ();
			// else if(ask == 20)
			break;
		case 20:
			// VR_AmmoRollTest_Run(); // (the ammo boxes' weapon roll: once a box, against the player: vr_itemrules_test.qc)
			qc::VR_AmmoRollTest_Run ();
			// else if(ask == 21)
			break;
		case 21:
			// VR_CtfParmsTest_Run(); // (CTF's level change carries nothing: vr_itemrules_test.qc)
			qc::VR_CtfParmsTest_Run ();
			// else if(ask == 22)
			break;
		case 22:
			// VR_ReadyTest_Start(); // (each player's readiness his own: vr_itemrules_test.qc; VR_ReadyTest_Frame runs it on)
			qc::VR_ReadyTest_Start (game::self ());
			// else if(ask == 23)
			break;
		case 23:
			// VR_MjolnirModelTest_Run(); // (a player holding Mjolnir is player.mdl: vr_itemrules_test.qc)
			qc::VR_MjolnirModelTest_Run ();
			// else if(ask == 24)
			break;
		case 24:
			// VR_CrucialLiftTest_Run(); // (ad_crucial's raised lift lowered by its super shotgun's pickup: vr_itemrules_test.qc)
			qc::VR_CrucialLiftTest_Run ();
			break;
		case 26:
			qc::VR_FgAimTest_Run (game::self ()); // (the force grab's aim, scripted hand poses: vr_fgaim_test.cpp)
			break;
		case 27:
			qc::VR_FgAimTest_Start (game::self ()); // (the open palm's grab, live; VR_FgAimTest_Frame runs it on)
			break;
		case 28:
			qc::VR_FgButtonTest_Run (game::self ()); // (gripgrab: vr_forcegrab_button's rules, scripted hand states)
			break;
		case 29:
		case 30:
		case 31:
			qc::VR_FgAimTest_Start (game::self (), (int)ask - 28); // (gripgrab: the grip's pull, live)
			break;
	}
	// self = oself;
	G->self = Ent (oself);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PickupTest_Weapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PickupTest_Weapon (F (OFS_PARM0));
}
void VR_PickupTest_SpawnFunc ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_SpawnFunc (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_PickupTest_Print ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_Print (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PickupTest_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_Report (game::self ());
	QCPP_DONEG ();
}
void VR_PickupTest_Row ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_Row ();
	QCPP_DONEG ();
}
void VR_PickupTest_EnemyGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PickupTest_EnemyGun (F (OFS_PARM0));
}
void VR_PickupTest_EnemyGuns ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_EnemyGuns (game::self ());
	QCPP_DONEG ();
}
void VR_PickupTest_Take ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_Take ();
	QCPP_DONEG ();
}
void VR_PickupTest_View ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_View (game::self ());
	QCPP_DONEG ();
}
void VR_PickupTest_Lying ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_Lying (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PickupTest_Watch ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_Watch (game::self ());
	QCPP_DONEG ();
}
void VR_PickupTest_Float ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_Float ();
	QCPP_DONEG ();
}
void VR_FgBusyTest_Busy ()
{
	float* const qg = qcvm->globals;
	qc::VR_FgBusyTest_Busy (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_FgBusyTest_Offer ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FgBusyTest_Offer (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_FgBusyTest_Weapons ()
{
	float* const qg = qcvm->globals;
	qc::VR_FgBusyTest_Weapons ();
	QCPP_DONEG ();
}
void VR_FgBusyTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_FgBusyTest_Run ();
	QCPP_DONEG ();
}
void VR_ClassTest_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ClassTest_Name (F (OFS_PARM0)).id ();
}
void VR_ClassTest_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ClassTest_Wid (F (OFS_PARM0));
}
void VR_ClassTest_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ClassTest_Spawn (Str (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_ClassTest_Take ()
{
	float* const qg = qcvm->globals;
	qc::VR_ClassTest_Take (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ClassTest_Fire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ClassTest_Fire (Str (I (OFS_PARM0)));
}
void VR_ClassTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_ClassTest_Run ();
	QCPP_DONEG ();
}
void VR_ClassTest_SaveSpawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_ClassTest_SaveSpawn ();
	QCPP_DONEG ();
}
void VR_ClassTest_SaveTake ()
{
	float* const qg = qcvm->globals;
	qc::VR_ClassTest_SaveTake ();
	QCPP_DONEG ();
}
void VR_KeyTipTest_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_KeyTipTest_Start ();
	QCPP_DONEG ();
}
void VR_KeyTipTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_KeyTipTest_Frame ();
	QCPP_DONEG ();
}
void VR_TutPitTest_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_TutPitTest_Start ();
	QCPP_DONEG ();
}
void VR_TutPitTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_TutPitTest_Frame (game::self ());
	QCPP_DONEG ();
}
void VR_PalmRestTest_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_PalmRestTest_Start ();
	QCPP_DONEG ();
}
void VR_PalmRestTest_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_PalmRestTest_To (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_PalmRestTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_PalmRestTest_Frame (game::self ());
	QCPP_DONEG ();
}
void VR_PalmGrabTest_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_PalmGrabTest_To (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_PalmGrabTest_Off ()
{
	float* const qg = qcvm->globals;
	qc::VR_PalmGrabTest_Off (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_PalmGrabTest_Steer ()
{
	float* const qg = qcvm->globals;
	qc::VR_PalmGrabTest_Steer (game::self ());
	QCPP_DONEG ();
}
void VR_PalmGrabTest_Gun ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_PalmGrabTest_Gun (QV (OFS_PARM0)).ofs ();
}
void VR_PalmGrabTest_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_PalmGrabTest_Start (game::self ());
	QCPP_DONEG ();
}
void VR_PalmGrabTest_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_PalmGrabTest_End ();
	QCPP_DONEG ();
}
void VR_PalmGrabTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_PalmGrabTest_Frame (game::self ());
	QCPP_DONEG ();
}
void VR_PickupTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_PickupTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
