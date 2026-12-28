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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int tipname = 653;
constexpr int contents_name = 692;
constexpr int targetname = 91;
} // namespace fld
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
constexpr int weapon_item_think = 837;
constexpr int VR_Carry_Handtouch = 1073;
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
	if (i == 0.0f)
	{
		return WID_SHOTGUN;
	}
	if (i == 1.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	if (i == 2.0f)
	{
		return WID_NAILGUN;
	}
	if (i == 3.0f)
	{
		return WID_SUPER_NAILGUN;
	}
	if (i == 4.0f)
	{
		return WID_GRENADE_LAUNCHER;
	}
	if (i == 5.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	if (i == 6.0f)
	{
		return WID_LIGHTNING;
	}
	if (i == 7.0f)
	{
		return WID_MJOLNIR;
	}
	if (i == 8.0f)
	{
		return WID_LASER_CANNON;
	}
	return WID_PROXIMITY_GUN;
}

// vr_pickup_test.qc:37
void VR_PickupTest_SpawnFunc (Ent self, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_SpawnFunc);
	if (wid == WID_SHOTGUN)
	{
		self.set (&qfields::classname, qstr::weapon_shotgun);
		qc::weapon_shotgun (self);
		return;
	}
	if (wid == WID_SUPER_SHOTGUN)
	{
		self.set (&qfields::classname, qstr::weapon_supershotgun);
		qc::weapon_supershotgun (self);
		return;
	}
	if (wid == WID_NAILGUN)
	{
		self.set (&qfields::classname, qstr::weapon_nailgun);
		qc::weapon_nailgun (self);
		return;
	}
	if (wid == WID_SUPER_NAILGUN)
	{
		self.set (&qfields::classname, qstr::weapon_supernailgun);
		qc::weapon_supernailgun (self);
		return;
	}
	if (wid == WID_GRENADE_LAUNCHER)
	{
		self.set (&qfields::classname, qstr::weapon_grenadelauncher);
		qc::weapon_grenadelauncher (self);
		return;
	}
	if (wid == WID_ROCKET_LAUNCHER)
	{
		self.set (&qfields::classname, qstr::weapon_rocketlauncher);
		qc::weapon_rocketlauncher (self);
		return;
	}
	if (wid == WID_LIGHTNING)
	{
		self.set (&qfields::classname, qstr::weapon_lightning);
		qc::weapon_lightning (self);
		return;
	}
	if (wid == WID_MJOLNIR)
	{
		self.set (&qfields::classname, qstr::weapon_mjolnir);
		qc::weapon_mjolnir (self);
		return;
	}
	if (wid == WID_LASER_CANNON)
	{
		self.set (&qfields::classname, qstr::weapon_laser_gun);
		qc::weapon_laser_gun (self);
		return;
	}
	self.set (&qfields::classname, qstr::weapon_proximity_gun);
	qc::weapon_proximity_gun (self);
}

// vr_pickup_test.qc:51
void VR_PickupTest_Print (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Print);
	bi::bprint (bi::sprintf (qstr::pickuptest_s_s_spin_g_rigid,
	                         E (e)->classname.bits (),
	                         E (e)->model.bits (),
	                         E (e)->vr_pickup_spin,
	                         E (e)->vr_rigid,
	                         E (e)->vr_pickup_obj,
	                         E (e)->origin));
	bi::bprint (bi::sprintf (qstr::scale_v_box_v_v_mid, E (e)->model_scale, E (e)->mins, E (e)->maxs, E (e)->vr_pickup_mid));
	glm::vec3 v0 = bi::drawnbounds (e, 0.0f);
	bi::drawnbounds (e, 1.0f);
	bi::bprint (bi::sprintf (qstr::offset_v_drawn_v_v_nl, E (e)->model_offset, v0, QV (OFS_RETURN)));
}

// vr_pickup_test.qc:59
void VR_PickupTest_Report (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Report);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->vr_pickuptest != 0.0f)
		{
			qc::VR_PickupTest_Print (Ent (e));
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::remove (self);
}

// vr_pickup_test.qc:73
void VR_PickupTest_Row ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Row);
	bi::makevectors (E (G->self)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	glm::vec3 fwd = G->v_forward;
	glm::vec3 right = G->v_right;
	int player = G->self.ofs ();
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_PICKUPTEST_COUNT))
	{
		if (qc::VR_Pack_WeaponAvailable (qc::VR_PickupTest_Weapon (i)) != 0.0f)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	float k = 0.0f;
	i = 0.0f;
	while (frame.turn () && (i < qk::VR_PICKUPTEST_COUNT))
	{
		float wid = qc::VR_PickupTest_Weapon (i);
		if (!QI (qc::VR_Pack_WeaponAvailable (wid)))
		{
		}
		else
		{
			float row = qbi::floor (k / 5.0f);
			float inRow = qbi::min_ (5.0f, n - (row * 5.0f));
			glm::vec3 side = right * (((k - (row * 5.0f)) - ((inRow - 1.0f) * 0.5f)) * 72.0f);
			glm::vec3 ahead = fwd * (100.0f + (row * 100.0f));
			k = k + 1.0f;
			int pickup = bi::spawn ().ofs ();
			bi::setorigin (Ent (pickup), ((E (player)->origin + ahead) + side) - (right * 12.0f));
			Ent (pickup).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * E (player)->v_angle.y);
			G->self = Ent (pickup);
			qc::VR_PickupTest_SpawnFunc (game::self (), wid);
			G->self = Ent (player);
			Ent (pickup).set (&qfields::vr_pickuptest, k);
			glm::vec3 dropAt = ((E (player)->origin + ahead) + side) + (right * 14.0f);
			bi::traceline (dropAt, dropAt - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (player));
			int t90 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (wid)).ofs ();
			glm::vec3 v0 = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 12.0f);
			glm::vec3 v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * E (player)->v_angle.y;
			float t0 = QF (t90);
			float t91 = qc::WeaponIdToThrowDamage (wid);
			F (54559) = 0.0f;
			F (54562) = 0.0f;
			F (54605) = t91;
			int dropped = QCALLI (qc::CreateThrownWeapon,
			                      G->world,
			                      wid,
			                      0.0f,
			                      t0,
			                      v0,
			                      v1,
			                      glm::vec3 (0.0f, 0.0f, 0.0f),
			                      glm::vec3 (0.0f, 0.0f, 0.0f));
			Ent (dropped).set (&qfields::vr_pickuptest, k);
		}
		i = i + 1.0f;
	}
	bi::bprint (bi::sprintf (qstr::pickuptest_1_g_weapon_pickups_ahead, n, qbi::cvar_hget (G->cvarh_vr_pickup_prop_models)));
	G->vr_pickuptest_view = 0.0f;
	int r = bi::spawn ().ofs ();
	Ent (r).set (&qfields::think, game::Fn (fnum::VR_PickupTest_Report));
	Ent (r).set (&qfields::nextthink, G->time + 1.0f);
}

// vr_pickup_test.qc:131
float VR_PickupTest_EnemyGun (float i)
{
	const FnFrame frame (fnum::VR_PickupTest_EnemyGun);
	if (i == 0.0f)
	{
		return WID_GRUNTGUN;
	}
	if (i == 1.0f)
	{
		return WID_ENFRIFLE;
	}
	// (a knight's)
	if (i == 2.0f)
	{
		return WID_SWORD;
	}
	// (a hell knight's: flags below)
	if (i == 3.0f)
	{
		return WID_SWORD;
	}
	if (i == 4.0f)
	{
		return WID_CHAINSAW;
	}
	if (i == 5.0f)
	{
		return WID_AXE;
	}
	if (i == 6.0f)
	{
		return WID_SHOTGUN;
	}
	if (i == 7.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	if (i == 8.0f)
	{
		return WID_NAILGUN;
	}
	if (i == 9.0f)
	{
		return WID_SUPER_NAILGUN;
	}
	if (i == 10.0f)
	{
		return WID_GRENADE_LAUNCHER;
	}
	if (i == 11.0f)
	{
		return WID_PROXIMITY_GUN;
	}
	if (i == 12.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	if (i == 13.0f)
	{
		return WID_LIGHTNING;
	}
	if (i == 14.0f)
	{
		return WID_LASER_CANNON;
	}
	return WID_MJOLNIR;
}

// vr_pickup_test.qc:151
void VR_PickupTest_EnemyGuns (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_EnemyGuns);
	bi::makevectors (self->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	glm::vec3 fwd = G->v_forward;
	glm::vec3 right = G->v_right;
	int player = self.ofs ();
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_PICKUPTEST_ENEMYGUNS))
	{
		float wid = qc::VR_PickupTest_EnemyGun (i);
		if (!QI (qc::VR_Pack_WeaponAvailable (wid)))
		{
		}
		else
		{
			float row = qbi::floor (n / 4.0f);
			glm::vec3 at = (E (player)->origin + (fwd * (80.0f + (row * 60.0f)))) +
			               (right * (((n - (row * 4.0f)) - 1.5f) * 40.0f));
			bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (player));
			float wflags = 0.0f;
			if (i == 3.0f)
			{
				wflags = qk::QVR_WPNFLAG_USE_SECONDARY_AMMO;
			}
			int t90 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (wid)).ofs ();
			glm::vec3 v0 = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 16.0f);
			glm::vec3 v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * E (player)->v_angle.y;
			float t0 = QF (t90);
			float t91 = qc::WeaponIdToThrowDamage (wid);
			F (54559) = 0.0f;
			F (54562) = 0.0f;
			F (54605) = t91;
			int dropped = QCALLI (qc::CreateThrownWeapon,
			                      G->world,
			                      wid,
			                      wflags,
			                      t0,
			                      v0,
			                      v1,
			                      glm::vec3 (0.0f, 0.0f, 0.0f),
			                      glm::vec3 (0.0f, 0.0f, 0.0f));
			if (dropped)
			{
				n = n + 1.0f;
			}
		}
		i = i + 1.0f;
	}
	bi::bprint (bi::sprintf (qstr::pickuptest_4_g_enemy_weapons_dropped, n));
}

// vr_pickup_test.qc:186
void VR_PickupTest_Take ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Take);
	int t1 = I (77512); // (read before written on a path: the VM's slot)
	int best = G->world.ofs ();
	float bestDist = 100000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (QCPP_SNE (E (e)->model, G->string_null));
		if (t0)
		{
			t1 = QI ((E (e)->think2 == game::Fn (fnum::weapon_item_think)) ||
			         (E (e)->vr_pickup_obj == qk::QVR_PICKUPOBJ_WEAPON));
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist);
		}
		if (QF (t0) && QF (t1))
		{
			best = e;
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// float hand = VRIsHandEmpty(self, cVR_MainHand) ? cVR_MainHand : VRIsHandEmpty(self, cVR_OffHand) ? cVR_OffHand : -1;
	float hand = qc::VRIsHandEmpty (G->self, qk::cVR_MainHand) != 0.0f
	                 ? qk::cVR_MainHand
	                 : (qc::VRIsHandEmpty (G->self, 0.0f) != 0.0f ? 0.0f : -1.0f);
	if ((best == G->world.ofs ()) || (hand < 0.0f))
	{
		bi::bprint (qstr::pickuptest_2_no_weapon_pickup_in);
		return;
	}
	bi::bprint (bi::sprintf (qstr::pickuptest_2_taking_s_s_g,
	                         E (best)->classname.bits (),
	                         E (best)->model.bits (),
	                         bestDist,
	                         hand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ()));
	qc::VR_PickupTest_Print (Ent (best));
	int oldSelf = G->self.ofs ();
	int oldOther = G->other.ofs ();
	game::self ().set (&qfields::touchinghand, hand);
	Ent (best).set (&qfields::handtouch_hand, hand);
	Ent (best).set (&qfields::handtouch_ent, G->self);
	G->other = G->self;
	G->self = Ent (best);
	float oldCatching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	QCALLD (E (best)->handtouch);
	G->forcegrabCatching = oldCatching;
	G->self = Ent (oldSelf);
	G->other = Ent (oldOther);
	float wid = (E (G->self)->weapon * (hand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (hand == qk::cVR_OffHand));
	float t4 = qc::WeaponIdToWeaponName (wid).bits ();
	float t5 = qc::VRGetEntWeaponClip (G->self, hand);
	float t90 = qc::WeaponIdToAmmoId (wid, 0.0f);
	float t91 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, t90);
	bi::bprint (bi::sprintf (qstr::pickuptest_2_the_hand_holds_weapon,
	                         wid,
	                         t4,
	                         t5,
	                         t91,
	                         QCPP_SEQ (E (best)->model, G->string_null) ? qstr::taken.id () : qstr::still_there.id ()));
}

// vr_pickup_test.qc:231
void VR_PickupTest_View (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_View);
	int t2 = I (83252); // (read before written on a path: the VM's slot)
	G->vr_pickuptest_view = G->vr_pickuptest_view + 1.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t1 = E (e)->vr_pickuptest == G->vr_pickuptest_view;
		if (QI (t1))
		{
			t2 = QI (QCPP_SNE (E (e)->classname, qstr::thrown_weapon));
		}
		if (t1 && QF (t2))
		{
			bi::makevectors (self->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
			glm::vec3 at = (E (e)->origin + (G->v_right * 12.0f)) - (G->v_forward * 44.0f);
			at.z = self->origin.z;
			bi::setorigin (self, at);
			self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::bprint (bi::sprintf (qstr::pickuptest_3_pair_g_s_at,
			                         G->vr_pickuptest_view,
			                         E (e)->classname.bits (),
			                         E (e)->origin,
			                         self->origin));
			return;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::bprint (bi::sprintf (qstr::pickuptest_3_no_pair_g_nl, G->vr_pickuptest_view));
	G->vr_pickuptest_view = 0.0f;
}

// vr_pickup_test.qc:257
void VR_PickupTest_Lying (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Lying);
	float n = 0.0f;
	RadiusList inRange (E (p)->origin, 400.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		if (QI (QCPP_SNE (E (e)->classname, qstr::thrown_weapon)))
		{
		}
		else
		{
			n = n + 1.0f;
			// (its drawn box turned as it lies: buttons.qc)
			int t0 = QI (E (e)->origin.z);
			float lo = QF (t0) + qc::VR_WeaponGrabbable_Lowest (Ent (e));
			bi::traceline (E (e)->origin, E (e)->origin - glm::vec3 (0.0f, 0.0f, 128.0f), 1.0f, Ent (e));
			bi::bprint (
			    bi::sprintf (qstr::pickuptest_lying_g_at_v_vel,
			                 E (e)->weapon,
			                 E (e)->origin,
			                 E (e)->velocity,
			                 lo,
			                 G->trace_endpos.z,
			                 G->trace_startsolid != 0.0f ? qstr::its_origin_in_the_level.id () : qstr::empty.id ()));
		}
		e = inRange.next ();
	}
	bi::bprint (bi::sprintf (qstr::pickuptest_g_weapons_lying_near_nl, n));
}

// vr_pickup_test.qc:280
void VR_PickupTest_Watch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Watch);
	float ternary;
	int ternary_77502, ternary_77503;
	int e = self->vr_pickuptest_watched.ofs ();
	// taken
	float st = 3.0f;
	if (QCPP_SNE (E (e)->model, G->string_null) && QCPP_SEQ (E (e)->classname, qstr::weapon_supershotgun))
	{
		if (qc::VR_Carry_Hanging (Ent (e)) != 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		st = ternary;
	}
	if (st != self->vr_pickuptest_state)
	{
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
		self.set (&qfields::vr_pickuptest_state, st);
	}
	if ((st == 3.0f) || ((G->time - self->ltime) > 30.0f))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::nextthink, G->time);
}

// vr_pickup_test.qc:302
void VR_PickupTest_Float ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Float);
	bi::makevectors (E (G->self)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	int player = G->self.ofs ();
	int pickup = bi::spawn ().ofs ();
	bi::setorigin (Ent (pickup), E (player)->origin + (G->v_forward * 40.0f));
	glm::vec3 v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * E (player)->v_angle.y;
	Ent (pickup).set (&qfields::angles, v0);
	G->self = Ent (pickup);
	qc::VR_PickupTest_SpawnFunc (game::self (), WID_SUPER_SHOTGUN);
	G->self = Ent (player);
	Ent (pickup).set (&qfields::vr_pickuptest, 1.0f);
	int w = bi::spawn ().ofs ();
	Ent (w).set (&qfields::vr_pickuptest_watched, Ent (pickup));
	Ent (w).set (&qfields::ltime, G->time);
	Ent (w).set (&qfields::think, game::Fn (fnum::VR_PickupTest_Watch));
	// (placed and floated 0.3 s after its spawn function)
	Ent (w).set (&qfields::nextthink, G->time + 1.0f);
	bi::bprint (qstr::pickuptest_6_a_super_shotgun_pickup);
}

// vr_pickup_test.qc:328
void VR_FgBusyTest_Busy (Ent self, Ent xThing, float xKind, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Busy);
	float h = qk::cVR_OffHand;
	qc::VR_Forcegrab_Set (self, h, G->world, 0.0f);
	qc::VR_Hand_Busy (self, h, xKind, G->world, qstr::test);
	qc::VR_Forcegrab_HandFrame (self, h);
	float t0 = !self->offhand_fglocked && (self->offhand_fgtarget != xThing);
	bi::sprintf (qstr::busy_with_s_no_lock_on, xWhat);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Hand_Unbusy (self, h, xKind, qstr::test);
}

// vr_pickup_test.qc:342
float VR_FgBusyTest_Offer (float xHow, float xBusy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Offer);
	float t1 = F (77514); // (read before written on a path: the VM's slot)
	float t0;
	float h = qk::cVR_OffHand;
	int pl = G->self.ofs ();
	int oldOther = G->other.ofs ();
	bi::makevectors (E (pl)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	glm::vec3 at = E (pl)->origin + (G->v_forward * 32.0f);
	int w = G->world.ofs ();
	int g_ = G->world.ofs ();
	if (xHow == 3.0f)
	{
		g_ = bi::nextent (G->world).ofs ();
		while (frame.turn ())
		{
			t0 = g_ != G->world.ofs ();
			if (QI (t0))
			{
				t1 = !(E (g_)->vr_ag && E (g_)->vr_ag_prop.bits () && (E (g_)->health > 0.0f) &&
				       QCPP_ENOT (E (g_)->vr_ag_tug_pl));
			}
			if (!(t0 && t1))
				break;
			g_ = bi::nextent (Ent (g_)).ofs ();
		}
		if (g_ == G->world.ofs ())
		{
			return 0.0f;
		}
		w = E (g_)->vr_ag_prop.ofs ();
	}
	else if (xHow == 2.0f)
	{
		// w = CreateThrownWeapon(pl, WID_NAILGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_NAILGUN)), at, '0 0 0',
		int t90 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (6.0f)).ofs ();
		// '0 0 0', '0 0 0', FALSE /* disappear on hit ./, FALSE /* deal damage ./, 0);
		F (54559) = 0.0f;
		F (54562) = 0.0f;
		F (54605) = 0.0f;
		w = QCALLI (qc::CreateThrownWeapon,
		            pl,
		            6.0f,
		            0.0f,
		            QF (t90),
		            at,
		            glm::vec3 (0.0f, 0.0f, 0.0f),
		            glm::vec3 (0.0f, 0.0f, 0.0f),
		            glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	else
	{
		w = bi::spawn ().ofs ();
		bi::setorigin (Ent (w), at);
		G->self = Ent (w);
		qc::VR_PickupTest_SpawnFunc (game::self (), WID_SUPER_SHOTGUN);
		G->self = Ent (pl);
	}
	if (w == G->world.ofs ())
	{
		return 0.0f;
	}
	float bits = E (pl)->vrbits0;
	float grabT = E (pl)->offhand_lastgrabtime;
	float relT = E (pl)->offhand_lastreleasetime;
	t0 = (float)((int)E (pl)->vrbits0 | (int)qk::QVR_VRBITS0_OFFHAND_GRABBING) -
	     (float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING);
	Ent (pl).set (&qfields::vrbits0, t0);
	// (the grab started now: VR_HandGrabUtil_StartedHandGrabbing)
	Ent (pl).set (&qfields::offhand_lastgrabtime, G->time);
	Ent (pl).set (&qfields::offhand_lastreleasetime, G->time - 1.0f);
	Ent (pl).set (&qfields::touchinghand, h);
	Ent (w).set (&qfields::handtouch_ent, Ent (pl));
	Ent (w).set (&qfields::handtouch_hand, h);
	if (xBusy != 0.0f)
	{
		qc::VR_Hand_Busy (Ent (pl), h, qk::VR_HOLD_FLASHLIGHT, G->world, qstr::test);
	}
	if (xHow == 3.0f)
	{
		qc::VR_AG_HandGrab (Ent (w), Ent (pl), h);
	}
	else if (xHow == 2.0f)
	{
		qc::wpnthrow_handtouch_ent_hand (Ent (w), h);
	}
	else
	{
		G->self = Ent (w);
		G->other = Ent (pl);
		qc::weapon_touch ();
	}
	G->self = Ent (pl);
	G->other = Ent (oldOther);
	if (xBusy != 0.0f)
	{
		qc::VR_Hand_Unbusy (Ent (pl), h, qk::VR_HOLD_FLASHLIGHT, qstr::test);
	}
	float took = !(((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) ||
	             (g_ != G->world.ofs () && E (g_)->vr_ag_tug_pl.ofs () == pl);
	if (g_ != G->world.ofs () && E (g_)->vr_ag_tug_pl.ofs () == pl)
	{
		qc::VR_AG_TugEnd (Ent (g_), 0.0f, qstr::test);
	}
	if (!(((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f))
	{
		qc::VRSetHandEmpty (Ent (pl), h);
		qc::W_SetCurrentAmmo (game::self ());
	}
	else
	{
		if (xHow == 1.0f && QCPP_SNE (E (w)->model, G->string_null))
		{
			// (refused: not left lying about)
			bi::remove (Ent (w));
		}
		else if (xHow == 2.0f)
		{
			// (refused: still here; a catch removes it)
			bi::remove (Ent (w));
		}
	}
	Ent (pl).set (&qfields::vrbits0, bits);
	Ent (pl).set (&qfields::offhand_lastgrabtime, grabT);
	Ent (pl).set (&qfields::offhand_lastreleasetime, relT);
	return took;
}

// vr_pickup_test.qc:438
void VR_FgBusyTest_Weapons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Weapons);
	float speed = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_speed);
	// (any speed: the mock hand's and the grunt's own drift aside)
	bi::cvar_set (qstr::vr_agrunt_grab_speed, qstr::n0);
	float i = 1.0f;
	while (frame.turn () && (i <= 3.0f))
	{
		int s = i == 1.0f ? qstr::a_weapon_lying.id ()
		                  : (i == 2.0f ? qstr::a_thrown_weapon.id () : qstr::a_grunt_s_weapon.id ());
		float t0 = !qc::VR_FgBusyTest_Offer (i, 1.0f);
		bi::sprintf (qstr::the_flashlight_hand_refuses_s, s);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		F (OFS_RETURN) = qc::VR_FgBusyTest_Offer (i, 0.0f);
		t0 = F (OFS_RETURN);
		bi::sprintf (qstr::the_free_hand_takes_s, s);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		i = i + 1.0f;
	}
	bi::cvar_set (qstr::vr_agrunt_grab_speed, Str (QI (bi::ftos (speed).bits ())));
}

// vr_pickup_test.qc:451
void VR_FgBusyTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Run);
	float t1 = F (77515); // (read before written on a path: the VM's slot)
	float h = qk::cVR_OffHand;
	qc::VR_Test_BeginFlags (qstr::fgbusy_test, qk::VR_TEST_LOUD);
	qc::VR_Test_Check (qc::VR_Hand_Free (G->self, h, 0.0f), qstr::the_off_hand_is_free_to);
	qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_SSGGRIP, G->world, qstr::test);
	// VR_Test_Check(!VR_Hand_Free(self, h, 0) && !VR_Hand_Free(self, h, VR_HANDFREE_LOCKED | VR_HANDFREE_FOE) &&
	float t0 = !qc::VR_Hand_Free (G->self, h, 0.0f);
	if (QI (t0))
	{
		t1 = !qc::VR_Hand_Free (G->self, h, 6.0f);
	}
	qc::VR_Test_Check (float (t0 && t1 && qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_BUSY)),
	                   qstr::busy_refused_but_where_a_busy);
	qc::VR_Test_Check (qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_GUNGRIP), qstr::on_a_gun_s_fore_end);
	qc::VR_Hand_Unbusy (G->self, h, qk::VR_HOLD_SSGGRIP, qstr::test);
	qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_FLASHLIGHT, G->world, qstr::test);
	// VR_Test_Check(!VR_Hand_Free(self, h, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED), "the flashlight: no hand-off");
	qc::VR_Test_Check (float (!qc::VR_Hand_Free (G->self, h, 12.0f)), qstr::the_flashlight_no_hand_off);
	qc::VR_Hand_Unbusy (G->self, h, qk::VR_HOLD_FLASHLIGHT, qstr::test);
	qc::VR_FgBusyTest_Weapons ();
	qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_FOE, G->world, qstr::test);
	qc::VR_Test_Check (float (!qc::VR_Hand_Free (G->self, h, 0.0f) && qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_FOE)),
	                   qstr::holding_an_enemy_the_hand_over);
	qc::VR_Hand_Unbusy (G->self, h, qk::VR_HOLD_FOE, qstr::test);
	game::self ().set (&qfields::offhand_fglocked, 1.0f);
	qc::VR_Test_Check (float (!qc::VR_Hand_Free (G->self, h, 0.0f) && qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_LOCKED)),
	                   qstr::locked_on_the_force_grab_s);
	game::self ().set (&qfields::offhand_fglocked, 0.0f);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn ())
	{
		t0 = e != G->world.ofs ();
		if (QI (t0))
		{
			t1 = !qc::VR_Forcegrab_IsEligible (Ent (e));
		}
		if (!(t0 && t1))
			break;
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (e == G->world.ofs () || !bi::hostpref (G->cvarh_vr_forcegrab_mode))
	{
		qc::VR_Test_Check (0.0f, qstr::a_thing_to_force_grab_on);
		qc::VR_Test_Verdict ();
		return;
	}
	glm::vec3 was = E (e)->origin;
	bi::makeforward ((E (G->self)->handrot * float (h != qk::cVR_OffHand)) +
	                 (E (G->self)->offhandrot * float (h == qk::cVR_OffHand)));
	// (its middle on the aim)
	glm::vec3 v6 = ((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
	                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) +
	               (G->v_forward * 64.0f);
	QSETV (OFS_RETURN, qc::VR_Forcegrab_Centre (Ent (e)));
	bi::setorigin (Ent (e), v6 - (QV (OFS_RETURN) - E (e)->origin));
	float trig = E (G->self)->button3;
	// (the off hand's trigger held)
	game::self ().set (&qfields::button3, 1.0f);
	qc::VR_Forcegrab_Set (game::self (), h, G->world, 0.0f);
	qc::VR_Forcegrab_HandFrame (game::self (), h);
	float t2 = E (G->self)->offhand_fglocked && (E (G->self)->offhand_fgtarget.ofs () == e);
	bi::sprintf (qstr::free_locks_on_to_the_s, E (e)->classname.bits ());
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_SSGGRIP, G->world, qstr::test);
	qc::VR_Forcegrab_HandFrame (game::self (), h);
	qc::VR_Test_Check (float (!E (G->self)->offhand_fglocked), qstr::locked_on_then_busy_lets_go);
	qc::VR_Hand_Unbusy (G->self, h, qk::VR_HOLD_SSGGRIP, qstr::test);
	qc::VR_FgBusyTest_Busy (game::self (), Ent (e), qk::VR_HOLD_FLASHLIGHT, qstr::the_flashlight);
	qc::VR_FgBusyTest_Busy (game::self (), Ent (e), qk::VR_HOLD_SSGGRIP, qstr::a_gun_s_fore_end);
	qc::VR_FgBusyTest_Busy (game::self (), Ent (e), qk::VR_HOLD_MAGREHOLD, qstr::a_seated_magazine);
	qc::VR_FgBusyTest_Busy (game::self (), Ent (e), qk::VR_HOLD_TUG, qstr::a_tug);
	qc::VR_Forcegrab_Set (game::self (), h, G->world, 0.0f);
	qc::VR_Forcegrab_HandFrame (game::self (), h);
	qc::VR_Test_Check (float (E (G->self)->offhand_fglocked && (E (G->self)->offhand_fgtarget.ofs () == e)),
	                   qstr::free_again_locks_on_again);
	qc::VR_Forcegrab_Set (game::self (), h, G->world, 0.0f);
	game::self ().set (&qfields::button3, trig);
	bi::setorigin (Ent (e), was);
	qc::VR_Test_Verdict ();
}

// vr_pickup_test.qc:511
Str VR_ClassTest_Name (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Name);
	if (i == 0.0f)
	{
		return qstr::weapon_axe;
	}
	if (i == 1.0f)
	{
		return qstr::weapon_knight_sword;
	}
	if (i == 2.0f)
	{
		return qstr::weapon_hknight_sword;
	}
	if (i == 3.0f)
	{
		return qstr::weapon_chainsaw;
	}
	if (i == 4.0f)
	{
		return qstr::weapon_gruntgun;
	}
	return qstr::weapon_enfrifle;
}

// vr_pickup_test.qc:521
float VR_ClassTest_Wid (float i)
{
	const FnFrame frame (fnum::VR_ClassTest_Wid);
	if (i == 0.0f)
	{
		return WID_AXE;
	}
	if (i <= 2.0f)
	{
		return WID_SWORD;
	}
	if (i == 3.0f)
	{
		return WID_CHAINSAW;
	}
	if (i == 4.0f)
	{
		return WID_GRUNTGUN;
	}
	return WID_ENFRIFLE;
}

// vr_pickup_test.qc:533
Ent VR_ClassTest_Spawn (Str c, glm::vec3 at, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Spawn);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, c);
	bi::setorigin (Ent (e), at);
	{
		const SelfScope selfScope {Ent (e)};
		if (QCPP_SEQ (c, qstr::weapon_axe))
		{
			qc::weapon_axe (game::self ());
		}
		else if (QCPP_SEQ (c, qstr::weapon_knight_sword))
		{
			qc::weapon_knight_sword (game::self ());
		}
		else if (QCPP_SEQ (c, qstr::weapon_hknight_sword))
		{
			qc::weapon_hknight_sword (game::self ());
		}
		else if (QCPP_SEQ (c, qstr::weapon_chainsaw))
		{
			qc::weapon_chainsaw (game::self ());
		}
		else if (QCPP_SEQ (c, qstr::weapon_gruntgun))
		{
			qc::weapon_gruntgun (game::self ());
		}
		else
		{
			qc::weapon_enfrifle (game::self ());
		}
	}
	G->vr_classtest_spawner = Ent (e);
	int w = bi::nextent (G->world).ofs ();
	while (frame.turn () && w)
	{
		if ((w != G->self.ofs ()) && (E (w)->weapon == wid) && E (w)->handtouch.bits () &&
		    (qbi::vlen (E (w)->origin - at) < 48.0f))
		{
			return Ent (w);
		}
		w = bi::nextent (Ent (w)).ofs ();
	}
	return G->world;
}

// vr_pickup_test.qc:561
void VR_ClassTest_Take (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Take);
	qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, WID_FIST);
	int oldSelf = G->self.ofs ();
	int oldOther = G->other.ofs ();
	game::self ().set (&qfields::touchinghand, qk::cVR_MainHand);
	w.set (&qfields::handtouch_hand, qk::cVR_MainHand);
	w.set (&qfields::handtouch_ent, G->self);
	G->other = G->self;
	G->self = w;
	float oldCatching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	QCALLD (E (w)->handtouch);
	G->forcegrabCatching = oldCatching;
	G->self = Ent (oldSelf);
	G->other = Ent (oldOther);
}

// vr_pickup_test.qc:581
float VR_ClassTest_Fire (Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Fire);
	float clip = qc::VRGetEntWeaponClip (G->self, qk::cVR_MainHand);
	game::self ().set (&qfields::attack_finished, 0.0f);
	qc::W_Attack ();
	float clipAfter = qc::VRGetEntWeaponClip (G->self, qk::cVR_MainHand);
	float fired = (E (G->self)->attack_finished > G->time) || (clipAfter < clip);
	bi::sprintf (qstr::s_fires_magazine_g_g_attack, what, clip, clipAfter, E (G->self)->attack_finished - G->time);
	qc::VR_Test_Check (fired, Str (QI (F (OFS_RETURN))));
	game::self ().set (&qfields::attack_finished, 0.0f);
	return fired;
}

// vr_pickup_test.qc:596
void VR_ClassTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Run);
	qc::VR_Test_BeginFlags (qstr::classtest, qk::VR_TEST_LOUD);
	bi::makevectors (E (G->self)->v_angle);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_CLASSTEST_COUNT))
	{
		int c = qc::VR_ClassTest_Name (i).id ();
		float wid = qc::VR_ClassTest_Wid (i);
		int w = qc::VR_ClassTest_Spawn (Str (c),
		                                (E (G->self)->origin + (G->v_forward * 40.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
		                                wid)
		            .ofs ();
		float t0 = w != G->world.ofs ();
		bi::sprintf (qstr::s_spawns_a_weapon_g_lying, c, wid);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (G->vr_classtest_spawner)->modelindex == 0.0f;
		bi::sprintf (qstr::s_its_spawner_draws_nothing_modelindex, c, E (G->vr_classtest_spawner)->modelindex);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
		}
		else
		{
			float flags = E (w)->weaponflags;
			qc::VR_ClassTest_Take (Ent (w));
			// float held = VRGetEntWeapon(self, cVR_MainHand);
			float held = E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f);
			float t2 = held == wid;
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (held).id ();
			bi::sprintf (qstr::s_picked_up_the_main_hand, c, held, F (OFS_RETURN));
			qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
			if (i == 2.0f)
			{
				t2 = (float)((int)flags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
				bi::sprintf (qstr::s_the_hell_knight_s_sword, c, flags);
				qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
			}
			if ((wid == WID_GRUNTGUN) || (wid == WID_ENFRIFLE))
			{
				// (the melee weapons strike by their swing, not the trigger: nothing to fire)
				qc::VR_ClassTest_Fire (Str (c));
			}
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, WID_FIST);
		}
		i = i + 1.0f;
	}
	qc::VR_Test_Verdict ();
}

// vr_pickup_test.qc:632
void VR_ClassTest_SaveSpawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_SaveSpawn);
	const Ent self = game::self ();
	int ternary;
	bi::makevectors (self->v_angle);
	int w = qc::VR_ClassTest_Spawn (qstr::weapon_gruntgun,
	                                (self->origin + (G->v_forward * 40.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
	                                WID_GRUNTGUN)
	            .ofs ();
	if (w != G->world.ofs ())
	{
		ternary = qstr::lying_ahead.id ();
	}
	else
	{
		ternary = qstr::missing.id ();
	}
	bi::bprint (bi::sprintf (qstr::classsave_weapon_gruntgun_s_nl, ternary));
}

// vr_pickup_test.qc:639
void VR_ClassTest_SaveTake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_SaveTake);
	float t2 = F (77503); // (read before written on a path: the VM's slot)
	qc::VR_Test_BeginFlags (qstr::classsave, qk::VR_TEST_LOUD);
	int best = G->world.ofs ();
	int w = bi::nextent (G->world).ofs ();
	while (frame.turn () && w)
	{
		float t0 = w != G->self.ofs () && E (w)->weapon == WID_GRUNTGUN;
		float t1 = E (w)->handtouch.bits ();
		t0 = t0 && t1;
		if (QI (t0))
		{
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
			best = w;
		}
		w = bi::nextent (Ent (w)).ofs ();
	}
	qc::VR_Test_Check (float (best != G->world.ofs ()), qstr::the_grunt_s_gun_is_still);
	if (best != G->world.ofs ())
	{
		qc::VR_ClassTest_Take (Ent (best));
		// VR_Test_Check(VRGetEntWeapon(self, cVR_MainHand) == WID_GRUNTGUN, "and is picked up into the main hand");
		qc::VR_Test_Check (float ((E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f)) == WID_GRUNTGUN),
		                   qstr::and_is_picked_up_into_the);
		qc::VR_ClassTest_Fire (qstr::weapon_gruntgun);
	}
	qc::VR_Test_Verdict ();
}

// vr_pickup_test.qc:674
void VR_KeyTipTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KeyTipTest_Start);
	qc::VR_Test_BeginFlags (qstr::keytip_test, qk::VR_TEST_LOUD);
	G->keytip_tip = Ent (bi::find (G->world, fld::tipname, qstr::t2_key_held).ofs ());
	int crate = bi::find (G->world, fld::contents_name, qstr::r6_key).ofs ();
	if ((G->keytip_tip == G->world) || (crate == G->world.ofs ()))
	{
		qc::VR_Test_Check (0.0f, qstr::the_tutorial_s_keycard_crate_and);
		qc::VR_Test_Verdict ();
		return;
	}
	qc::VR_Test_Check (float (!E (G->keytip_tip)->tip_on), qstr::its_tip_waits_before_the_card);
	// (the welcome off the view: no tip shows while it is up)
	bi::viewmessage (G->self, qstr::empty, 0.0f);
	glm::vec3 at = E (crate)->origin;
	// (south of it, facing it)
	at.y = at.y - 96.0f;
	at.z = E (crate)->absmin.z + 25.0f;
	bi::setorigin (G->self, at);
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 90.0f, 0.0f));
	game::self ().set (&qfields::fixangle, 1.0f);
	qc::T_Damage (Ent (crate), G->self, G->self, E (crate)->health + 100.0f);
	G->keytip_step = 1.0f;
	G->keytip_frames = 0.0f;
}

// vr_pickup_test.qc:699
void VR_KeyTipTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KeyTipTest_Frame);
	if (!QI (G->keytip_step))
	{
		return;
	}
	G->keytip_frames = G->keytip_frames + 1.0f;
	if (G->keytip_frames > 360.0f)
	{
		bi::sprintf (qstr::timed_out_in_step_g, G->keytip_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		G->keytip_step = 0.0f;
		return;
	}
	float flat = qc::VR_FlatPlay (G->self);
	if (G->keytip_step == 1.0f)
	{
		G->keytip_key = Ent (bi::find (G->world, fld::targetname, qstr::r6_key).ofs ());
		if (G->keytip_key == G->world)
		{
			return;
		}
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->keytip_key)->classname, qstr::item_key1)), qstr::the_crate_s_card_has_its);
		qc::VR_Test_Check (float (!E (G->keytip_tip)->tip_on), qstr::the_card_lying_out_its_tip);
		if (flat && (E (G->keytip_key)->handtouch != game::Fn (fnum::VR_Carry_Handtouch)))
		{
			bi::dprint (qstr::keytip_test_flat_play_the_card);
			int kself = G->self.ofs ();
			G->other = G->self;
			G->self = G->keytip_key;
			QCALLD (E (G->self)->handtouch);
			G->self = Ent (kself);
			G->keytip_step = 2.0f;
			G->keytip_frames = 0.0f;
			return;
		}
		// setorigin(keytip_key, VRGetHandPos(cVR_MainHand) - (keytip_key.mins + keytip_key.maxs) * 0.5);
		glm::vec3 v4 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
		bi::setorigin (G->keytip_key, v4 - ((E (G->keytip_key)->mins + E (G->keytip_key)->maxs) * 0.5f));
		qc::VR_Carry_Start (G->self, qk::cVR_MainHand, G->keytip_key);
		G->keytip_step = 2.0f;
		G->keytip_frames = 0.0f;
		return;
	}
	if ((G->keytip_step == 2.0f) && flat)
	{
		if (QI (QCPP_SNE (E (G->keytip_key)->model, G->string_null)))
		{
			return;
		}
		qc::VR_Test_Check ((float)((int)E (G->self)->items & (int)qk::IT_KEY1), qstr::flat_play_the_card_taken_at);
		qc::VR_Test_Check (float (!E (G->keytip_tip)->tip_on), qstr::flat_play_its_tip_never_let);
		qc::VR_Test_Verdict ();
		G->keytip_step = 0.0f;
		return;
	}
	if (G->keytip_step == 2.0f)
	{
		if (!QI (E (G->keytip_tip)->tip_on))
		{
			return;
		}
		qc::VR_Test_Check (float (E (G->keytip_key)->tip_grabbed && (E (G->keytip_key)->carry_player == G->self) &&
		                          (G->keytip_frames <= 2.0f)),
		                   qstr::held_in_the_main_hand_its);
		G->keytip_step = 3.0f;
		G->keytip_frames = 0.0f;
		return;
	}
	if (G->keytip_step == 3.0f)
	{
		if (G->keytip_frames == 60.0f)
		{
			bi::localcmd (qstr::screenshot_nl);
		}
		if (G->keytip_frames < 66.0f)
		{
			return;
		}
		qc::VR_Test_Check (float (E (G->keytip_key)->carry_player == G->self), qstr::still_held);
		qc::VR_PickupObj_Holster (qk::cVR_MainHand, G->keytip_key);
		qc::VR_Test_Check ((float)((int)E (G->self)->items & (int)qk::IT_KEY1), qstr::let_go_of_at_a_holster);
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->keytip_key)->model, G->string_null)), qstr::the_card_gone_its_tip_with);
		G->keytip_step = 4.0f;
		G->keytip_frames = 0.0f;
		return;
	}
	if (G->keytip_step == 4.0f)
	{
		// (its panel faded: 0.4 s)
		if (G->keytip_frames == 45.0f)
		{
			bi::localcmd (qstr::screenshot_nl);
		}
		if (G->keytip_frames < 50.0f)
		{
			return;
		}
		qc::VR_Test_Check (E (G->keytip_tip)->tip_on, qstr::its_tip_stays_let_out_shown);
		qc::VR_Test_Verdict ();
		G->keytip_step = 0.0f;
	}
}

// vr_pickup_test.qc:810
void VR_TutPitTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TutPitTest_Start);
	qc::VR_Test_BeginFlags (qstr::tutpit_test, qk::VR_TEST_LOUD);
	float t0 = ((!G->deathmatch) && !G->coop) && !qbi::cvar_hget (G->cvarh_teamplay);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_teamplay);
	bi::sprintf (qstr::a_single_player_game_deathmatch_g, G->deathmatch, G->coop, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	int spiker = bi::find (G->world, fld::targetname, qstr::r13_spike).ofs ();
	int lobber = bi::find (G->world, fld::targetname, qstr::r13_grenade).ofs ();
	t0 = QCPP_SNE (G->mapname, qstr::vrtutorial) || (spiker == G->world.ofs ());
	float t1 = lobber == G->world.ofs ();
	if (t0 || t1)
	{
		qc::VR_Test_Check (0.0f, qstr::lesson_13_s_shooters_r13_spike);
		qc::VR_Test_Verdict ();
		return;
	}
	// (west of the pit, in the shooters' line)
	bi::setorigin (G->self, glm::vec3 (2304.0f, -560.0f, -120.0f));
	int oself = G->self.ofs ();
	G->activator = G->self;
	G->self = Ent (spiker);
	QCALLD (E (G->self)->use);
	G->self = Ent (lobber);
	QCALLD (E (G->self)->use);
	G->self = Ent (oself);
	int spike = G->world.ofs ();
	int nade = G->world.ofs ();
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && (e != G->world.ofs ()))
	{
		t0 = E (e)->owner.ofs () == spiker;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (e)->classname, qstr::spike);
		}
		if (t0 && t1)
		{
			spike = e;
		}
		t0 = E (e)->owner.ofs () == lobber;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (e)->classname, qstr::ogre_grenade);
		}
		if (t0 && t1)
		{
			nade = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	qc::VR_Test_Check (float ((spike != G->world.ofs ()) && qc::VR_Deflect_IsProjectile (Ent (spike))),
	                   qstr::the_spike_shooter_s_spike_can);
	qc::VR_Test_Check (float ((nade != G->world.ofs ()) && E (nade)->vr_grenade), qstr::the_grenade_shooter_s_grenade_can);
	if (spike != G->world.ofs ())
	{
		bi::remove (Ent (spike));
	}
	if (nade != G->world.ofs ())
	{
		bi::remove (Ent (nade));
	}
	bi::setorigin (G->self, glm::vec3 (2544.0f, -780.0f, -200.0f));
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	G->tutpit_step = 1.0f;
	G->tutpit_frames = 0.0f;
}

// vr_pickup_test.qc:865
void VR_TutPitTest_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TutPitTest_Frame);
	G->tutpit_frames = G->tutpit_frames + 1.0f;
	if ((self->health <= 0.0f) || (self->deadflag != qk::DEAD_NO))
	{
		float t0 = G->tutpit_frames <= 72.0f;
		bi::sprintf (qstr::dead_g_frames_2f_s_after, G->tutpit_frames, G->tutpit_frames / 72.0f);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		G->tutpit_step = 0.0f;
		return;
	}
	if (G->tutpit_frames > 1440.0f)
	{
		bi::sprintf (qstr::timed_out_alive_20_s_in, self->health, self->origin);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		G->tutpit_step = 0.0f;
	}
}

// vr_pickup_test.qc:893
void VR_PalmRestTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmRestTest_Start);
	qc::VR_Test_BeginFlags (qstr::palmrest_test, qk::VR_TEST_LOUD);
	bi::localcmd (qstr::vr_mock_hand_main_0_1);
	G->palmrest_step = 1.0f;
	G->palmrest_frames = 0.0f;
	G->palmrest_gun = G->world;
}

// vr_pickup_test.qc:902
void VR_PalmRestTest_To (float to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmRestTest_To);
	G->palmrest_step = to;
	G->palmrest_frames = 0.0f;
}

// vr_pickup_test.qc:909
void VR_PalmRestTest_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmRestTest_Frame);
	if (!QI (G->palmrest_step))
	{
		return;
	}
	G->palmrest_frames = G->palmrest_frames + 1.0f;
	if (G->palmrest_frames > 360.0f)
	{
		bi::sprintf (qstr::timed_out_in_step_g, G->palmrest_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		bi::localcmd (qstr::vr_mock_button_main_grip_0);
		G->palmrest_step = 0.0f;
		return;
	}
	if (G->palmrest_step == 1.0f)
	{
		// if(palmrest_frames == 36 && VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand))
		if ((G->palmrest_frames == 36.0f) &&
		    float (!(!(float)((int)self->vrbits0 & 8))) +
		        ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f))
		{
			bi::localcmd (qstr::impulse_154_nl);
		}
		if ((G->palmrest_frames > 36.0f) && (self->weapon == WID_SHOTGUN))
		{
			qc::VR_PalmRestTest_To (2.0f);
		}
		return;
	}
	if (G->palmrest_step == 2.0f)
	{
		if (G->palmrest_frames < 36.0f)
		{
			return;
		}
		qc::VR_Test_Check (float (self->weapon == WID_SHOTGUN), qstr::the_given_shotgun_in_the_gripping);
		bi::localcmd (qstr::vr_mock_button_main_grip_0);
		qc::VR_PalmRestTest_To (3.0f);
		return;
	}
	if (G->palmrest_step == 3.0f)
	{
		if (G->palmrest_frames < 72.0f)
		{
			return;
		}
		float least = 999999.0f;
		int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		while (frame.turn () && (e != G->world.ofs ()))
		{
			if (qbi::vlen (E (e)->origin - self->handpos) < least)
			{
				least = qbi::vlen (E (e)->origin - self->handpos);
				G->palmrest_gun = Ent (e);
			}
			e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		}
		qc::VR_Test_Check (float ((self->weapon != WID_SHOTGUN) && (G->palmrest_gun != G->world)),
		                   qstr::let_go_of_out_of_the);
		float t0 = G->palmrest_gun != G->world && E (G->palmrest_gun)->origin.z < (self->absmin.z + 12.0f);
		bi::sprintf (qstr::it_passes_through_the_open_hand,
		             G->palmrest_gun != G->world ? self->handpos.z - E (G->palmrest_gun)->origin.z : 0.0f,
		             G->palmrest_gun != G->world ? E (G->palmrest_gun)->origin.z - self->absmin.z : 0.0f);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		G->palmrest_step = 0.0f;
	}
}

// vr_pickup_test.qc:993
void VR_PalmGrabTest_To (float to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_To);
	G->palmgrab_step = to;
	G->palmgrab_frames = 0.0f;
}

// vr_pickup_test.qc:1000
void VR_PalmGrabTest_Off (float grip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Off);
	bi::localcmd (bi::sprintf (qstr::vr_mock_hand_off_g_g, G->palmgrab_trk.x, G->palmgrab_trk.y, G->palmgrab_trk.z, grip));
}

// vr_pickup_test.qc:1007
void VR_PalmGrabTest_Steer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Steer);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->angles.y);
	glm::vec3 v0 = G->palmgrab_mark - self->offhandpos;
	glm::vec3 e = v0 * (1.0f / qc::VRMetersToUnits ());
	G->palmgrab_trk.x = G->palmgrab_trk.x + qdot (e, G->v_right);
	G->palmgrab_trk.y = G->palmgrab_trk.y + e.z;
	G->palmgrab_trk.z = G->palmgrab_trk.z - qdot (e, G->v_forward);
}

// vr_pickup_test.qc:1017
Ent VR_PalmGrabTest_Gun (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Gun);
	float least = 999999.0f;
	int best = G->world.ofs ();
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && (e != G->world.ofs ()))
	{
		if (qbi::vlen (E (e)->origin - p) < least)
		{
			least = qbi::vlen (E (e)->origin - p);
			best = e;
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return Ent (best);
}

// vr_pickup_test.qc:1034
void VR_PalmGrabTest_Start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Start);
	qc::VR_Test_BeginFlags (qstr::palmgrab_test, qk::VR_TEST_LOUD);
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// (none other lying about: the one let go of is the one taken)
	while (frame.turn () && (e != G->world.ofs ()))
	{
		int next = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		bi::remove (Ent (e));
		e = next;
	}
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_SHOTGUN));
	qc::VRSetEntWeapon (self, qk::cVR_OffHand, WID_FIST);
	qc::W_SetCurrentAmmoFor (self, qk::cVR_OffHand);
	G->palmgrab_gun = G->world;
	G->palmgrab_trk = glm::vec3 (-0.349999994f, 0.899999976f, -0.200000003f);
	bi::localcmd (qstr::vr_test_handcontact_0_0_vr);
	qc::VR_PalmGrabTest_Off (0.0f);
	qc::VR_PalmGrabTest_To (1.0f);
}

// vr_pickup_test.qc:1054
void VR_PalmGrabTest_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_End);
	bi::localcmd (qstr::vr_test_handcontact_0_0_vr_2);
	G->palmgrab_step = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_pickup_test.qc:1062
void VR_PalmGrabTest_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Frame);
	float t16 = F (83310); // (read before written on a path: the VM's slot)
	int t6;
	G->palmgrab_frames = G->palmgrab_frames + 1.0f;
	if (G->palmgrab_frames > 600.0f)
	{
		bi::sprintf (qstr::timed_out_in_step_g, G->palmgrab_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_PalmGrabTest_End ();
		return;
	}
	// float offWeapon = VRGetEntWeapon(self, cVR_OffHand);
	float offWeapon = (self->weapon * 0.0f) + self->weapon2;
	// float carried = VRGetEntWeaponFlags(self, cVR_OffHand) & QVR_WPNFLAG_FOREGRIP_CARRIED;
	float carried = (float)((int)((self->weaponflags * 0.0f) + self->weaponflags2) & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
	if (G->palmgrab_step == 1.0f)
	{
		// if(palmgrab_frames == 36 && VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand))
		t6 = QI (G->palmgrab_frames == 36.0f);
		if (t6)
		{
			float t10 = !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
			t16 = t10 + ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
		}
		if (QF (t6) && t16)
		{
			qc::VRSetEntWeapon (self, qk::cVR_MainHand, WID_SHOTGUN);
			qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
		}
		if (G->palmgrab_frames == 72.0f)
		{
			bi::localcmd (qstr::vr_mock_button_main_grip_0);
		}
		if (G->palmgrab_frames == 84.0f)
		{
			bi::localcmd (qstr::vr_mock_hand_main_0_45);
			qc::VR_PalmGrabTest_To (2.0f);
		}
		return;
	}
	if (G->palmgrab_step == 2.0f)
	{
		if (G->palmgrab_frames < 108.0f)
		{
			return;
		}
		G->palmgrab_gun = qc::VR_PalmGrabTest_Gun (self->origin);
		float lies = (G->palmgrab_gun != G->world) && (E (G->palmgrab_gun)->origin.z < (self->absmin.z + 12.0f)) &&
		             (qbi::vlen (E (G->palmgrab_gun)->velocity) < 1.0f);
		bi::sprintf (qstr::the_shotgun_let_go_of_lies,
		             G->palmgrab_gun != G->world ? E (G->palmgrab_gun)->origin.z - self->absmin.z : -1.0f);
		qc::VR_Test_Check (lies, Str (QI (F (OFS_RETURN))));
		if (!QI (lies))
		{
			qc::VR_PalmGrabTest_End ();
			return;
		}
		G->palmgrab_trk = glm::vec3 (0.100000001f, 0.349999994f, -0.449999988f);
		qc::VR_PalmGrabTest_To (3.0f);
		return;
	}
	if (G->palmgrab_step == 3.0f)
	{
		if ((G->palmgrab_frames == 1.0f) || (G->palmgrab_frames == 7.0f) || (G->palmgrab_frames == 13.0f) ||
		    (G->palmgrab_frames == 19.0f))
		{
			G->palmgrab_mark = E (G->palmgrab_gun)->origin +
			                   (G->palmgrab_frames == 19.0f ? glm::vec3 (0.0f, 0.0f, 1.0f) : glm::vec3 (0.0f, 0.0f, 8.0f));
			if (G->palmgrab_frames > 1.0f)
			{
				qc::VR_PalmGrabTest_Steer (self);
			}
			qc::VR_PalmGrabTest_Off (float (G->palmgrab_frames == 19.0f));
			return;
		}
		if (G->palmgrab_frames == 30.0f)
		{
			// VR_Test_Check(offWeapon == WID_SHOTGUN && !carried, sprintf("(A) the hand closing on its handle takes it by "
			t6 = QI ((offWeapon == 4.0f) && (!carried));
			bi::sprintf (qstr::a_the_hand_closing_on_its, offWeapon, carried);
			qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
			// (let go of: it passes through the open hand to the floor)
			qc::VR_PalmGrabTest_Off (0.0f);
			qc::VR_PalmGrabTest_To (4.0f);
		}
		return;
	}
	if (G->palmgrab_step == 4.0f)
	{
		if (G->palmgrab_frames == 108.0f)
		{
			G->palmgrab_gun = qc::VR_PalmGrabTest_Gun (self->offhandpos);
			qc::VR_Test_Check (float ((G->palmgrab_gun != G->world) && (offWeapon != WID_SHOTGUN)),
			                   qstr::a_let_go_of_it_lies);
			if (G->palmgrab_gun == G->world)
			{
				qc::VR_PalmGrabTest_End ();
				return;
			}
			qc::VR_PalmGrabTest_To (5.0f);
		}
		return;
	}
	if ((G->palmgrab_step == 5.0f) || (G->palmgrab_step == 6.0f))
	{
		if ((G->palmgrab_frames == 1.0f) || (G->palmgrab_frames == 10.0f) || (G->palmgrab_frames == 19.0f))
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->palmgrab_gun)->angles.y);
			G->palmgrab_mark = (E (G->palmgrab_gun)->origin + (G->v_forward * 10.0f)) + glm::vec3 (0.0f, 0.0f, 12.0f);
			if (G->palmgrab_frames > 1.0f)
			{
				qc::VR_PalmGrabTest_Steer (self);
			}
			qc::VR_PalmGrabTest_Off (0.0f);
			if (!((G->palmgrab_frames == 19.0f) && (G->palmgrab_step == 6.0f)))
			{
				return;
			}
			bi::localcmd (qstr::vr_test_handcontact_0_1_nl);
			return;
		}
		if (G->palmgrab_frames == 24.0f)
		{
			qc::VR_PalmGrabTest_Off (1.0f);
			return;
		}
		if (G->palmgrab_frames == 36.0f)
		{
			float off = qbi::vlen (self->offhandpos - G->palmgrab_mark);
			if (G->palmgrab_step == 5.0f)
			{
				// VR_Test_Check(offWeapon != WID_SHOTGUN && palmgrab_gun.classname == "thrown_weapon",
				t6 = QI ((offWeapon != 4.0f) && QCPP_SEQ (E (G->palmgrab_gun)->classname, qstr::thrown_weapon));
				bi::sprintf (qstr::c_closing_12_units_over_its, off);
				qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
				qc::VR_PalmGrabTest_Off (0.0f);
				qc::VR_PalmGrabTest_To (6.0f);
				return;
			}
			// VR_Test_Check(offWeapon == WID_SHOTGUN && carried, sprintf("(B) the same, the gun against the hand: taken "
			t6 = QI ((offWeapon == 4.0f) && carried);
			bi::sprintf (qstr::b_the_same_the_gun_against, offWeapon, carried, off);
			qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
			qc::VR_PalmGrabTest_End ();
		}
	}
}

// vr_pickup_test.qc:1197
void VR_PickupTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Frame);
	// (its next step, once a load's first frames ran)
	qc::VR_LMTest_Frame ();
	qc::VR_FgAimTest_Frame (); // (27's next step: vr_fgaim_test.cpp)
	qc::VR_SLTest_Frame ();
	if (G->keytip_step != 0.0f)
	{
		int kp = bi::find (G->world, fld::classname, qstr::player).ofs ();
		const SelfScope selfScope {Ent (kp)};
		if (kp != G->world.ofs ())
		{
			qc::VR_KeyTipTest_Frame ();
		}
	}
	bool t0 = (G->palmrest_step != 0.0f) && (bi::find (G->world, fld::classname, qstr::player).ofs () != G->world.ofs ());
	if (G->palmrest_step && t0)
	{
		int pself = G->self.ofs ();
		G->self = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		qc::VR_PalmRestTest_Frame (game::self ());
		G->self = Ent (pself);
	}
	t0 = (G->palmgrab_step != 0.0f) && (bi::find (G->world, fld::classname, qstr::player).ofs () != G->world.ofs ());
	if (G->palmgrab_step && t0)
	{
		int pgself = G->self.ofs ();
		G->self = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		qc::VR_PalmGrabTest_Frame (game::self ());
		G->self = Ent (pgself);
	}
	t0 = (G->vr_rdt_step != 0.0f) && (bi::find (G->world, fld::classname, qstr::player).ofs () != G->world.ofs ());
	if (G->vr_rdt_step && t0)
	{
		qc::VR_ReadyTest_Frame ();
	}
	t0 = (G->tutpit_step != 0.0f) && (bi::find (G->world, fld::classname, qstr::player).ofs () != G->world.ofs ());
	if (G->tutpit_step && t0)
	{
		int tself = G->self.ofs ();
		G->self = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		qc::VR_TutPitTest_Frame (game::self ());
		G->self = Ent (tself);
	}
	float ask = qbi::cvar_hget (G->cvarh_vr_pickup_test);
	if (!QI (ask))
	{
		return;
	}
	if ((ask == 16.0f) && (bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ()))
	{
		// (asked with `vr_scenario`'s map: kept until the player is in)
		return;
	}
	bi::cvar_set (qstr::vr_pickup_test, qstr::n0);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (ask == 25.0f)
	{
		if (p == G->world.ofs ())
		{
			return;
		}
		const SelfScope selfScope2 {Ent (p)};
		qc::VR_TutPitTest_Start ();
		return;
	}
	if (((p == G->world.ofs ()) || G->deathmatch) || G->coop)
	{
		return;
	}
	int oself = G->self.ofs ();
	G->self = Ent (p);
	switch (qcpp_case (ask))
	{
		case 1:
			qc::VR_PickupTest_Row ();
			break;
		case 2:
			qc::VR_PickupTest_Take ();
			break;
		case 3:
			qc::VR_PickupTest_View (game::self ());
			break;
		case 4:
			qc::VR_PickupTest_EnemyGuns (game::self ());
			break;
		case 5:
			qc::VR_PickupTest_Lying (Ent (p));
			break;
		case 6:
			qc::VR_PickupTest_Float ();
			break;
		case 7:
			// (vr_axestick_test.qc: the hand slot's busy kinds)
			qc::VR_SlotTest_Run ();
			break;
		case 8:
			// (the force grab refuses a busy hand: VR_Hand_Free)
			qc::VR_FgBusyTest_Run ();
			break;
		case 9:
			// the weapon_* classnames (buttons.qc VR_WeaponClass_Spawn)
			qc::VR_ClassTest_Run ();
			break;
		case 10:
			qc::VR_ClassTest_SaveSpawn ();
			break;
		case 11:
			qc::VR_ClassTest_SaveTake ();
			break;
		case 12:
			qc::VR_LMTest_Start ();
			break;
		case 13:
			// (the tutorial's keycard tip; VR_KeyTipTest_Frame runs it on)
			qc::VR_KeyTipTest_Start ();
			break;
		case 14:
			// (Melee Only's refusals: vr_meleeonly_test.qc)
			qc::VR_MeleeOnlyTest_Run ();
			break;
		case 15:
			// (bots under Melee Only: vr_meleeonly_bot_test.qc)
			qc::VR_MeleeOnlyBotTest_Run ();
			break;
		case 16:
			// (a Test scene through a save and a load: vr_saveload_test.qc; VR_SLTest_Frame runs it on)
			qc::VR_SLTest_Start ();
			break;
		case 17:
			// (a gun resting on the open off palm taken by closing it; VR_PalmGrabTest_Frame runs it on)
			qc::VR_PalmGrabTest_Start (game::self ());
			break;
		case 18:
			// (a gun on the open palm taken back by closing the hand; VR_PalmRestTest_Frame runs it on)
			qc::VR_PalmRestTest_Start ();
			break;
		case 19:
			// (an item's targets fire only when it is taken: vr_itemrules_test.qc)
			qc::VR_ItemTargetsTest_Run ();
			break;
		case 20:
			// (the ammo boxes' weapon roll: once a box, against the player: vr_itemrules_test.qc)
			qc::VR_AmmoRollTest_Run ();
			break;
		case 21:
			// (CTF's level change carries nothing: vr_itemrules_test.qc)
			qc::VR_CtfParmsTest_Run ();
			break;
		case 22:
			// (each player's readiness his own: vr_itemrules_test.qc; VR_ReadyTest_Frame runs it on)
			qc::VR_ReadyTest_Start (game::self ());
			break;
		case 23:
			// (a player holding Mjolnir is player.mdl: vr_itemrules_test.qc)
			qc::VR_MjolnirModelTest_Run ();
			break;
		case 24:
			// (ad_crucial's raised lift lowered by its super shotgun's pickup: vr_itemrules_test.qc)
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
	G->self = Ent (oself);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
