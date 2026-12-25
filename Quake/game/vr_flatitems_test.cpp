// vr_flatitems_test.cpp -- the game code of QuakeC's vr_flatitems_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_flatitems_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_ffx_gunStep = 17812;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int ammo_rockets = 56;
constexpr int angles_y = 20;
constexpr int model = 29;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FFX_To = 4446;
constexpr int VR_FFX_Forget = 4447;
constexpr int VR_FFX_SpawnKind = 4448;
constexpr int VR_FFX_KindName = 4449;
constexpr int VR_FFX_Placed = 4450;
constexpr int VR_FFX_MakeFull = 4451;
constexpr int VR_FFX_LookAt = 4452;
constexpr int VR_FFX_Ahead = 4453;
constexpr int VR_FFX_Rounds = 4454;
constexpr int VR_FFX_Hold = 4455;
constexpr int VR_FFX_WalkGot = 4456;
constexpr int VR_FFX_MakeBare = 4457;
constexpr int VR_FFX_Walk = 4458;
constexpr int VR_FFX_Better = 4459;
constexpr int VR_FFX_InHand = 4460;
constexpr int VR_FFX_PalmFirst = 4461;
constexpr int VR_FFX_Pictures = 4462;
constexpr int VR_FFX_TorchOff = 4463;
constexpr int VR_FFX_Blow = 4464;
constexpr int VR_FFX_PropFist = 4465;
constexpr int VR_FFX_Packs = 4466;
constexpr int VR_FFX_2HActionName = 4467;
constexpr int VR_FFX_2HWeaponName = 4468;
constexpr int VR_FFX_RouteHolds = 4470;
constexpr int VR_FFX_HoldName = 4471;
constexpr int VR_FFX_Bit = 4472;
constexpr int VR_FFX_RouteSetup = 4473;
constexpr int VR_FFX_RouteDrop = 4474;
constexpr int VR_FFX_RouteCheck = 4475;
constexpr int VR_FFX_Route = 4476;
constexpr int VR_FFX_Grenade = 4477;
constexpr int VR_FFX_GuideGrenade = 4478;
constexpr int VR_FFX_GuideMet = 4479;
constexpr int VR_FFX_GuideTouch = 4480;
constexpr int VR_FFX_GuideThrowAt = 4481;
constexpr int VR_FFX_GuideDrop = 4482;
constexpr int VR_FFX_GuideNext = 4483;
constexpr int VR_FFX_Guide = 4484;
constexpr int VR_FlatItemsTest_Frame = 4485;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_backpack_of_3_shells_and {60573}; // "a backpack of -3 shells and 5 nails: only the nails (shel..."
constexpr game::StrImm a_wall_torch_made_s {60566}; // "a wall torch made (%s)"
constexpr game::StrImm an_empty_backpack_taken_silently_silent {
    60572}; // "an empty backpack: taken silently (silent %g, gone %g, sh..."
constexpr game::StrImm and_not_long_after_it_g {60545}; // "... and not long after it (%g s)"
constexpr game::StrImm and_nothing_is_left_in_a {60541}; // "... and nothing is left in a hand"
constexpr game::StrImm attack_nl {58720}; // "-attack\n"
constexpr game::StrImm attack_nl_2 {58719}; // "+attack\n"
constexpr game::StrImm attack_nl_forward_nl_offhandattack_nl {60645}; // "-attack\n-forward\n-offhandattack\n"
constexpr game::StrImm axe {59883}; // "axe"
constexpr game::StrImm backpack {60523}; // "backpack"
constexpr game::StrImm biosuit {60516}; // "biosuit"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm brick {60599}; // "brick"
constexpr game::StrImm cells {54059}; // "cells"
constexpr game::StrImm comes_up {60608}; // "comes up"
constexpr game::StrImm crowbar {57739}; // "crowbar"
constexpr game::StrImm does_not_strike {60613}; // "does not strike"
constexpr game::StrImm e {60574}; // "E"
constexpr game::StrImm e_on_a_backpack_the_force {60571}; // "E on a backpack: the force grab's catch takes it at once ..."
constexpr game::StrImm e_on_the_s_worn_at {60540}; // "E on the %s: worn at once (armour %g)"
constexpr game::StrImm e_the_palm_turns_out_first {60544}; // "E: the palm turns out first: the key flew %g s after the ..."
constexpr game::StrImm empty {57035}; // "empty"
constexpr game::StrImm flatfg2h_s_grip_let_go_g {60587}; // "flatfg2h: %s: grip let go %g s after it, the off hand at ..."
constexpr game::StrImm flatitems {60642}; // "flatitems"
constexpr game::StrImm flatitems_2_gave_the_main_hand {60529}; // "flatitems: 2 gave the main hand weapon %g, off %g, ammo i..."
constexpr game::StrImm flatitems_flat_play_off_run_with {60643}; // "flatitems: flat play off: run with -flatscreenmode\n"
constexpr game::StrImm flatitems_hands_g_g_off_hand {60525}; // "flatitems: hands %g %g, off hand free %g, grabbing %s\n"
constexpr game::StrImm flatitems_s_s_nl {60526}; // "flatitems: %s %s\n"
constexpr game::StrImm flatitems_s_the_off_hand_came {60559}; // "flatitems: %s: the off hand came %g units from the grunt'..."
constexpr game::StrImm flatitems_torch_in_the_off_hand {60567}; // "flatitems: torch in the off hand, upright off: %g deg off..."
constexpr game::StrImm flatitems_torch_in_the_off_hand_2 {60569}; // "flatitems: torch in the off hand, upright on: %g deg off ..."
constexpr game::StrImm flatplates_after_mask_g_armour_g {60551}; // "flatplates: after, mask %g armour %g\n"
constexpr game::StrImm flatplates_before_mask_g_armour_g {60549}; // "flatplates: before, mask %g armour %g\n"
constexpr game::StrImm forward_nl {59728}; // "+forward\n"
constexpr game::StrImm forward_nl_2 {60536}; // "-forward\n"
constexpr game::StrImm give_n_40_nl {60530}; // "give n 40\n"
constexpr game::StrImm give_n_40_the_main_hand {60528}; // "give n 40: the main hand's ammo id stays shells (%g)"
constexpr game::StrImm give_r_10_nl_vr_mock {60631}; // "give r 10\nvr_mock_key g down\n"
constexpr game::StrImm gold_key {53983}; // "gold key"
constexpr game::StrImm green_armour {60513}; // "green armour"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm h_pressed_too_early {60628}; // "H pressed too early"
constexpr game::StrImm health {58767}; // "health"
constexpr game::StrImm health_his_full {60521}; // "health, his full"
constexpr game::StrImm held {54759}; // "held"
constexpr game::StrImm impulse_150_nl_impulse_170_nl {60576}; // "impulse 150\nimpulse 170\n"
constexpr game::StrImm impulse_152_nl {60578}; // "impulse 152\n"
constexpr game::StrImm impulse_154_nl {58288}; // "impulse 154\n"
constexpr game::StrImm impulse_160_nl {60579}; // "impulse 160\n"
constexpr game::StrImm impulse_167_nl {60577}; // "impulse 167\n"
constexpr game::StrImm impulse_47_nl {60598}; // "impulse 47\n"
constexpr game::StrImm impulse_47_nl_vr_flat_torch {60565}; // "impulse 47\nvr_flat_torch_upright 0\n"
constexpr game::StrImm in_the_off_hand {55889}; // "in the off hand"
constexpr game::StrImm item_artifact_envirosuit {53999}; // "item_artifact_envirosuit"
constexpr game::StrImm item_artifact_invisibility {53998}; // "item_artifact_invisibility"
constexpr game::StrImm item_artifact_invulnerability {53997}; // "item_artifact_invulnerability"
constexpr game::StrImm item_artifact_super_damage {54001}; // "item_artifact_super_damage"
constexpr game::StrImm item_cells {51087}; // "item_cells"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_key1 {56869}; // "item_key1"
constexpr game::StrImm item_key2 {56870}; // "item_key2"
constexpr game::StrImm item_rockets {51083}; // "item_rockets"
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm item_sigil {53882}; // "item_sigil"
constexpr game::StrImm item_spikes {51082}; // "item_spikes"
constexpr game::StrImm its_stat_g_the_off_hand {60621}; // "... its stat %g (the off hand's)"
constexpr game::StrImm launcher {60575}; // "launcher"
constexpr game::StrImm left {60612}; // "left"
constexpr game::StrImm left_hand {60604}; // "left hand"
constexpr game::StrImm light_torch_small_walltorch {55270}; // "light_torch_small_walltorch"
constexpr game::StrImm lmb {60601}; // "LMB"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm megahealth {60522}; // "megahealth"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm nails {54057}; // "nails"
constexpr game::StrImm neither_hand {60605}; // "neither hand"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm no_b_then_h {60627}; // "no B, then H"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm offhandattack_nl {59977}; // "+offhandattack\n"
constexpr game::StrImm offhandattack_nl_2 {59965}; // "-offhandattack\n"
constexpr game::StrImm pentagram {60518}; // "pentagram"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_vr_brick1_mdl {55058}; // "progs/vr_brick1.mdl"
constexpr game::StrImm progs_vrtorch_mdl {55272}; // "progs/vrtorch.mdl"
constexpr game::StrImm quad {60517}; // "quad"
constexpr game::StrImm red_armour {60515}; // "red armour"
constexpr game::StrImm reset_vr_2h_angle_threshold_nl {60581}; // "reset vr_2h_angle_threshold\n"
constexpr game::StrImm right {60611}; // "right"
constexpr game::StrImm right_hand {60603}; // "right hand"
constexpr game::StrImm ring {60519}; // "ring"
constexpr game::StrImm rmb {60561}; // "RMB"
constexpr game::StrImm rockets {54058}; // "rockets"
constexpr game::StrImm rune {53994}; // "rune"
constexpr game::StrImm s_acts_with_the_s_routing {60602}; // "%s: acts with the %s (routing main %g off %g, bits %g)"
constexpr game::StrImm s_an_ogre_s_grenade_into {60636}; // "%s: an ogre's grenade into the free off hand's palm, H no..."
constexpr game::StrImm s_an_ogre_s_grenade_into_2 {60637}; // "%s: an ogre's grenade into the guiding off hand's palm fl..."
constexpr game::StrImm s_and_the_hand_off_it {60595}; // "%s: ... and the hand off it when the brick flies (%g units)"
constexpr game::StrImm s_before_h_the_free_off {60634}; // "%s: before H the free off hand catches nothing (guides %g..."
constexpr game::StrImm s_caught_by_the_off_hand {60640}; // "%s: caught by the off hand before it meets him (held %g, ..."
constexpr game::StrImm s_eased_off_it_no_jump {60592}; // "%s: ... eased off it, no jump (%g units a frame at most, ..."
constexpr game::StrImm s_force_grabbed_the_off_hand {60620}; // "%s force-grabbed: the off hand in the quick grenade's sta..."
constexpr game::StrImm s_h_pressed_the_grenade_at {60639}; // "%s: H pressed: the grenade at the palm is caught (H's cat..."
constexpr game::StrImm s_is_a_catchable_grenade_armed {60619}; // "%s is a catchable grenade (armed %g)"
constexpr game::StrImm s_let_go_thrown_0f_u {60624}; // "%s: let go, thrown (%.0f u/s)"
constexpr game::StrImm s_not_caught_it_meets_him {60641}; // "%s: not caught, it meets him (held %g, hit %g, H's catche..."
constexpr game::StrImm s_right_s_left_s {60600}; // "%s right, %s left, %s"
constexpr game::StrImm s_rmb_armed_it_armed_g {60622}; // "%s: RMB armed it (armed %g, state %g)"
constexpr game::StrImm s_rmb_held_winds_up_the {60623}; // "%s: RMB held winds up the throw (state %g)"
constexpr game::StrImm s_s {60272}; // "%s, %s"
constexpr game::StrImm s_the_brick_flies_after_the {60596}; // "%s: the brick flies after the palm's turn and the grip's ..."
constexpr game::StrImm s_the_free_off_hand_guides {60633}; // "%s: the free off hand guides and catches nothing (guides ..."
constexpr game::StrImm s_the_grab_goes_to_the {60593}; // "%s: the grab goes to the off hand (%g)"
constexpr game::StrImm s_the_grip_let_go_before {60594}; // "%s: the grip let go before the grab starts (%g s before)"
constexpr game::StrImm s_the_hand_keeps_it_after {60532}; // "%s: the hand keeps it after the shots"
constexpr game::StrImm s_the_ironsight_s_aims_g {60607}; // "%s: the ironsight %s (aims %g, up %g)"
constexpr game::StrImm s_the_off_hand_holds_the {60583}; // "%s: the off hand holds the two-handed grip (kind %g)"
constexpr game::StrImm s_the_off_hand_let_go {60582}; // "%s: the off hand let go of the grip by itself before the ..."
constexpr game::StrImm s_the_off_hand_lets_go {60591}; // "%s: the off hand lets go of the grip (%g s)"
constexpr game::StrImm s_the_pull_starts_g_s {60597}; // "%s: the pull starts %g s after the hand left the grip (at..."
constexpr game::StrImm s_the_s_hand_s_s {60610}; // "%s: the %s hand (%s) %s (punched %g)"
constexpr game::StrImm s_the_server_s_triggers_main {60606}; // "%s: the server's triggers main %g off %g"
constexpr game::StrImm s_the_shot_goes_with_it {60531}; // "%s: the shot goes with it %s (shells and clip %g to %g)"
constexpr game::StrImm s_with_the_brick_in_the {60560}; // "%s with the brick in the off hand, %s: the grunt hurt (%g)"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm setpos_g_g_g_0_g {60535}; // "setpos %g %g %g 0 %g 0\n"
constexpr game::StrImm setpos_g_g_g_0_g_2 {60548}; // "setpos %g %g %g 0 %g 0\nvr_flat_orbit 180 70\n"
constexpr game::StrImm setpos_g_g_g_35_g {60618}; // "setpos %g %g %g 35 %g 0\n"
constexpr game::StrImm shells {54056}; // "shells"
constexpr game::StrImm shells_his_full {60520}; // "shells, his full"
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm shove {54550}; // "shove"
constexpr game::StrImm silver_key {53971}; // "silver key"
constexpr game::StrImm stays_down {60609}; // "stays down"
constexpr game::StrImm strikes {54456}; // "strikes"
constexpr game::StrImm super_shotgun {58865}; // "super shotgun"
constexpr game::StrImm taken {57365}; // "taken"
constexpr game::StrImm taken_at_once {60527}; // "taken at once"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_axe_wound_up_by_b {60626}; // "the axe wound up by B"
constexpr game::StrImm the_brick_flew_at_g_s {60588}; // ", the brick flew at %g s, the hand %g units off the grip ..."
constexpr game::StrImm the_brick_in_the_off_hand {60553}; // "the brick in the off hand: the shotgun one-handed (%g fra..."
constexpr game::StrImm the_brick_still_in_the_off {60564}; // "... the brick still in the off hand"
constexpr game::StrImm the_dud {60616}; // "the dud"
constexpr game::StrImm the_first_key_ends_in_the {60547}; // "the first key ends in the hand it flew to (%g)"
constexpr game::StrImm the_fist_s_punch {60558}; // "the fist's punch"
constexpr game::StrImm the_force_grab_preview_is_on {60524}; // "the force grab preview is on what E takes (%s), the %s ha..."
constexpr game::StrImm the_hand_up_over_the_eye {60562}; // "... the hand up over the eye (%g units over it)"
constexpr game::StrImm the_off_hand_off_the_fore {60554}; // "... the off hand off the fore-end: %g units from where it..."
constexpr game::StrImm the_ogre_s_live_grenade {60617}; // "the ogre's live grenade"
constexpr game::StrImm the_overhead_swing {60556}; // "the overhead swing"
constexpr game::StrImm the_overhead_swing_from_rmb {60557}; // "the overhead swing from RMB"
constexpr game::StrImm the_plates_respond_mask_g {60542}; // "... the plates respond (mask %g)"
constexpr game::StrImm the_plates_respond_mask_g_armour {60539}; // "... the plates respond (mask %g, armour %g, type %g)"
constexpr game::StrImm the_quick_grenade_wound_up_by {60625}; // "the quick grenade wound up by B"
constexpr game::StrImm the_torch_in_the_off_hand {60570}; // "the torch in the off hand stands flame up: %g deg off upr..."
constexpr game::StrImm thrown_at_him_h_as_it {60629}; // "thrown at him, H as it nears"
constexpr game::StrImm thrown_at_him_no_h {60630}; // "thrown at him, no H"
constexpr game::StrImm thrown_straight_the_hand_under_the {60563}; // "... thrown straight, the hand under the eye all the way (..."
constexpr game::StrImm timed_out_test_g_case_g {60644}; // "timed out: test %g, case %g, state %g"
constexpr game::StrImm two_quick_presses_never_two_objects {60546}; // "two quick presses: never two objects flying at one hand (..."
constexpr game::StrImm v {56269}; // "V"
constexpr game::StrImm vr_2h_angle_threshold_1_nl {60580}; // "vr_2h_angle_threshold -1\n"
constexpr game::StrImm vr_flat_fg_press_nl {60543}; // "vr_flat_fg_press\n"
constexpr game::StrImm vr_flat_fg_press_nl_screenshot {60584}; // "vr_flat_fg_press\nscreenshot\n"
constexpr game::StrImm vr_flat_fg_report_nl {60586}; // "vr_flat_fg_report\n"
constexpr game::StrImm vr_flat_fg_report_nl_screenshot {60555}; // "vr_flat_fg_report\nscreenshot\n"
constexpr game::StrImm vr_flat_fg_report_nl_screenshot_2 {60568}; // "vr_flat_fg_report\nscreenshot\nvr_flat_torch_upright 1\n"
constexpr game::StrImm vr_flat_holsters {52228}; // "vr_flat_holsters"
constexpr game::StrImm vr_flat_prop_melee_g_nl {60552}; // "vr_flat_prop_melee %g\n"
constexpr game::StrImm vr_flat_punch_v_nl {59889}; // "vr_flat_punch v\n"
constexpr game::StrImm vr_flat_route_probe_nl {59806}; // "vr_flat_route_probe\n"
constexpr game::StrImm vr_flat_route_probe_start_nl {60614}; // "vr_flat_route_probe start\n+offhandattack\n"
constexpr game::StrImm vr_flat_route_probe_start_nl_2 {60615}; // "vr_flat_route_probe start\n+attack\n"
constexpr game::StrImm vr_flat_shove_now_nl {60585}; // "vr_flat_shove_now\n"
constexpr game::StrImm vr_flatitems_test {52280}; // "vr_flatitems_test"
constexpr game::StrImm vr_mock_key_b_down_nl {59893}; // "vr_mock_key b down\n"
constexpr game::StrImm vr_mock_key_b_up_nl {59894}; // "vr_mock_key b up\n"
constexpr game::StrImm vr_mock_key_g_up_nl {60632}; // "vr_mock_key g up\n"
constexpr game::StrImm vr_mock_key_h_down_nl {60635}; // "vr_mock_key h down\n"
constexpr game::StrImm vr_mock_key_h_up_nl {60638}; // "vr_mock_key h up\n"
constexpr game::StrImm walked_over_red_armour_on_him {60550}; // "walked over red armour: on him (armour %g, mask %g)"
constexpr game::StrImm walked_over_the_s_left_lying {60537}; // "walked over the %s: left lying (taken %g)"
constexpr game::StrImm walked_over_the_s_taken_g {60538}; // "walked over the %s: taken %g, his now %g"
constexpr game::StrImm weapon_supershotgun {54096}; // "weapon_supershotgun"
constexpr game::StrImm yellow_armour {60514}; // "yellow armour"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_flatitems_test.qc:927
void ArraySet_vr_ffx_gunStep (float indexs___, float value___)
{
	QCPP_ENTERF (24926);
	// float vr_ffx_gunStep[2];     // the launcher's most a frame, per action
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_ffx_gunStep[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_ffx_gunStep[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_flatitems_test.qc:927
void ArrayGet_vr_ffx_gunStep (float __indexg)
{
	QCPP_ENTERF (24927);
	// float vr_ffx_gunStep[2];     // the launcher's most a frame, per action
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_ffx_gunStep);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_ffx_gunStep + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::vr_ffx_gunStep + 1);
	return;
}


// vr_flatitems_test.qc:43
void VR_FFX_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_To);
	// vr_ffx_s = s;
	G->vr_ffx_s = s;
	// vr_ffx_wait = frames;
	G->vr_ffx_wait = frames;
	// vr_ffx_t0 = time;
	G->vr_ffx_t0 = G->time;
	// };
}

// vr_flatitems_test.qc:50
void VR_FFX_Forget (Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Forget);
	// if(xItem != world)
	if (xItem != G->world)
	{
		// remove(xItem);
		bi::remove (xItem);
	}
	// vr_ffx_item = world;
	G->vr_ffx_item = G->world;
	// };
}

// vr_flatitems_test.qc:60
Ent VR_FFX_SpawnKind (float xKind, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_SpawnKind);
	float t1 = F (85826); // (read before written on a path: the VM's slot)
	float t0;
	int oldself, it, d, e;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity it = spawn();
	it = bi::spawn ().ofs ();
	// setorigin(it, xAt);
	bi::setorigin (Ent (it), xAt);
	// self = it;
	G->self = Ent (it);
	// if(xKind == 0)       { it.classname = ITEM_NAME_ARMOR1;   item_armor1(); }
	if (xKind == 0.0f)
	{
		Ent (it).set (&qfields::classname, game::Str (G->ITEM_NAME_ARMOR1_));
		qc::item_armor1 (game::self ());
		// else if(xKind == 1)  { it.classname = ITEM_NAME_ARMOR2;   item_armor2(); }
	}
	else if (xKind == 1.0f)
	{
		Ent (it).set (&qfields::classname, game::Str (G->ITEM_NAME_ARMOR2_));
		qc::item_armor2 (game::self ());
		// else if(xKind == 2)  { it.classname = ITEM_NAME_ARMORINV; item_armorInv(); }
	}
	else if (xKind == 2.0f)
	{
		Ent (it).set (&qfields::classname, game::Str (G->ITEM_NAME_ARMORINV_));
		qc::item_armorInv (game::self ());
		// else if(xKind == 3)  { it.classname = "item_key1";   item_key1(); }
	}
	else if (xKind == 3.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_key1);
		qc::item_key1 (game::self ());
		// else if(xKind == 4)  { it.classname = "item_key2";   item_key2(); }
	}
	else if (xKind == 4.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_key2);
		qc::item_key2 (game::self ());
		// else if(xKind == 5)  { it.classname = "item_artifact_envirosuit"; item_artifact_envirosuit(); }
	}
	else if (xKind == 5.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_artifact_envirosuit);
		qc::item_artifact_envirosuit (game::self ());
		// else if(xKind == 6)  { it.classname = "item_sigil"; it.spawnflags = 1; item_sigil(); }
	}
	else if (xKind == 6.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_sigil);
		Ent (it).set (&qfields::spawnflags, 1.0f);
		qc::item_sigil (game::self ());
		// else if(xKind == 7)  { it.classname = "item_shells"; item_shells(); }
	}
	else if (xKind == 7.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_shells);
		qc::item_shells (game::self ());
		// else if(xKind == 8)  { it.classname = "item_health"; item_health(); }
	}
	else if (xKind == 8.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_health);
		qc::item_health (game::self ());
		// else if(xKind == 9)  { it.classname = "item_artifact_super_damage"; item_artifact_super_damage(); }
	}
	else if (xKind == 9.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_artifact_super_damage);
		qc::item_artifact_super_damage (game::self ());
		// else if(xKind == 10) { it.classname = "item_artifact_invulnerability"; item_artifact_invulnerability(); }
	}
	else if (xKind == 10.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_artifact_invulnerability);
		qc::item_artifact_invulnerability (game::self ());
		// else if(xKind == 11) { it.classname = "item_artifact_invisibility"; item_artifact_invisibility(); }
	}
	else if (xKind == 11.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_artifact_invisibility);
		qc::item_artifact_invisibility (game::self ());
		// else if(xKind == 12) { it.classname = "weapon_supershotgun"; weapon_supershotgun(); }
	}
	else if (xKind == 12.0f)
	{
		Ent (it).set (&qfields::classname, qstr::weapon_supershotgun);
		qc::weapon_supershotgun (game::self ());
		// else if(xKind == 13) { it.classname = "item_rockets"; item_rockets(); }
	}
	else if (xKind == 13.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_rockets);
		qc::item_rockets (game::self ());
		// else if(xKind == 14) { it.classname = "item_cells"; item_cells(); }
	}
	else if (xKind == 14.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_cells);
		qc::item_cells (game::self ());
		// else if(xKind == 15) { it.classname = "item_spikes"; item_spikes(); }
	}
	else if (xKind == 15.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_spikes);
		qc::item_spikes (game::self ());
		// else if(xKind == 16) { it.classname = "item_shells"; item_shells(); }  // (his shells full: it stays)
	}
	else if (xKind == 16.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_shells);
		qc::item_shells (game::self ());
		// else if(xKind == 17) { it.classname = "item_health"; item_health(); }  // (his health full: it stays)
	}
	else if (xKind == 17.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_health);
		qc::item_health (game::self ());
		// else if(xKind == 18) { it.classname = "item_health"; it.spawnflags = H_MEGA; item_health(); } // (over 100)
	}
	else if (xKind == 18.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_health);
		Ent (it).set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
		qc::item_health (game::self ());
		// else // a backpack, as a monster drops it (DropBackpack: the armed grunts' too), put on his way at rest
		// entity d = spawn();
	}
	else
	{
		d = bi::spawn ().ofs ();
		// setorigin(d, xAt + '0 0 24');
		bi::setorigin (Ent (d), xAt + glm::vec3 (0.0f, 0.0f, 24.0f));
		// d.ammo_shells = 20;
		Ent (d).set (&qfields::ammo_shells, 20.0f);
		// self = d;
		G->self = Ent (d);
		// DropBackpack();
		qc::DropBackpack (game::self ());
		// self = oldself;
		G->self = Ent (oldself);
		// remove(d);
		bi::remove (Ent (d));
		// remove(it);
		bi::remove (Ent (it));
		// for(entity e = nextent(world); e; e = nextent(e))
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.carry_use == BackpackTouch && e.ammo_shells == 20 && vlen(e.origin - xAt) < 64)
			t0 = E (e)->carry_use == G->BackpackTouch;
			if (QI (t0))
			{
				t1 = E (e)->ammo_shells == 20.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (e)->origin - xAt) < 64.0f;
			}
			if (t0 && t1)
			{
				// e.velocity = '0 0 0';
				Ent (e).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				// setorigin(e, xAt);
				bi::setorigin (Ent (e), xAt);
				// return e;
				return Ent (e);
			}
			// }
			e = bi::nextent (Ent (e)).ofs ();
		}
		// return world;
		return G->world;
		// self = oldself;
	}
	G->self = Ent (oldself);
	// return it;
	return Ent (it);
}

// vr_flatitems_test.qc:110
Str VR_FFX_KindName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_KindName);
	// if(xKind == 0)  { return "green armour"; }
	if (xKind == 0.0f)
	{
		return qstr::green_armour;
	}
	// if(xKind == 1)  { return "yellow armour"; }
	if (xKind == 1.0f)
	{
		return qstr::yellow_armour;
	}
	// if(xKind == 2)  { return "red armour"; }
	if (xKind == 2.0f)
	{
		return qstr::red_armour;
	}
	// if(xKind == 3)  { return "silver key"; }
	if (xKind == 3.0f)
	{
		return qstr::silver_key;
	}
	// if(xKind == 4)  { return "gold key"; }
	if (xKind == 4.0f)
	{
		return qstr::gold_key;
	}
	// if(xKind == 5)  { return "biosuit"; }
	if (xKind == 5.0f)
	{
		return qstr::biosuit;
	}
	// if(xKind == 6)  { return "rune"; }
	if (xKind == 6.0f)
	{
		return qstr::rune;
	}
	// if(xKind == 7)  { return "shells"; }
	if (xKind == 7.0f)
	{
		return qstr::shells;
	}
	// if(xKind == 8)  { return "health"; }
	if (xKind == 8.0f)
	{
		return qstr::health;
	}
	// if(xKind == 9)  { return "quad"; }
	if (xKind == 9.0f)
	{
		return qstr::quad;
	}
	// if(xKind == 10) { return "pentagram"; }
	if (xKind == 10.0f)
	{
		return qstr::pentagram;
	}
	// if(xKind == 11) { return "ring"; }
	if (xKind == 11.0f)
	{
		return qstr::ring;
	}
	// if(xKind == 12) { return "super shotgun"; }
	if (xKind == 12.0f)
	{
		return qstr::super_shotgun;
	}
	// if(xKind == 13) { return "rockets"; }
	if (xKind == 13.0f)
	{
		return qstr::rockets;
	}
	// if(xKind == 14) { return "cells"; }
	if (xKind == 14.0f)
	{
		return qstr::cells;
	}
	// if(xKind == 15) { return "nails"; }
	if (xKind == 15.0f)
	{
		return qstr::nails;
	}
	// if(xKind == 16) { return "shells, his full"; }
	if (xKind == 16.0f)
	{
		return qstr::shells_his_full;
	}
	// if(xKind == 17) { return "health, his full"; }
	if (xKind == 17.0f)
	{
		return qstr::health_his_full;
	}
	// if(xKind == 18) { return "megahealth"; }
	if (xKind == 18.0f)
	{
		return qstr::megahealth;
	}
	// return "backpack";
	return qstr::backpack;
}

// vr_flatitems_test.qc:135
float VR_FFX_Placed (Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Placed);
	// if(xItem.think == PlaceItem) { return FALSE; }
	if (E (xItem)->think == G->PlaceItem)
	{
		return 0.0f;
	}
	// if(xItem.carry_use == BackpackTouch) { return TRUE; } // (dropped, not placed: nothing to wait for)
	if (E (xItem)->carry_use == G->BackpackTouch)
	{
		return G->TRUE_;
	}
	// if(xItem.vr_pickup_obj) { return !!(xItem.flags & FL_FORCEGRABBABLE); } // (VR_PickupObj_Place sets it, its last word)
	if (E (xItem)->vr_pickup_obj != 0.0f)
	{
		return !(!(float)((int)E (xItem)->flags & (int)G->FL_FORCEGRABBABLE_));
	}
	// return xItem.nextthink2 <= time; // (the plain box's AfterPlacement, if it has one)
	return E (xItem)->nextthink2 <= G->time;
}

// vr_flatitems_test.qc:144
void VR_FFX_MakeFull (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_MakeFull);
	int t0;
	// p.armortype = 0.8;
	p.set (&qfields::armortype, 0.800000012f);
	// p.armorvalue = 200;
	p.set (&qfields::armorvalue, 200.0f);
	// VR_ItemUtil_EntAddItem(p, IID_ARMOR3);
	qc::VR_ItemUtil_EntAddItem (p, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// p.health = 100;
	p.set (&qfields::health, 100.0f);
	// p.ammo_shells = 100;
	p.set (&qfields::ammo_shells, 100.0f);
	// p.items = p.items - (p.items & (IT_KEY1 | IT_KEY2));
	t0 = QI (E (p)->items - (float)((int)E (p)->items & (int)393216.0f));
	p.set (&qfields::items, QF (t0));
	// };
}

// vr_flatitems_test.qc:156
void VR_FFX_LookAt (Ent p, Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_LookAt);
	glm::vec3 at;
	// makeforward(p.v_angle);
	bi::makeforward (E (p)->v_angle);
	// vector at = VRGetHeadPos(p) + v_forward * 36 - (xItem.mins + xItem.maxs) * 0.5;
	QSETV (OFS_RETURN, qc::VRGetHeadPos (p));
	at = (QV (OFS_RETURN) + (G->v_forward * 36.0f)) - ((E (xItem)->mins + E (xItem)->maxs) * 0.5f);
	// setorigin(xItem, at);
	bi::setorigin (xItem, at);
	// xItem.velocity = '0 0 0';
	xItem.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// vr_flatitems_test.qc:164
glm::vec3 VR_FFX_Ahead (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Ahead);
	// makevectors('0 1 0' * p.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// return v_forward;
	return G->v_forward;
}

// vr_flatitems_test.qc:172
float VR_FFX_Rounds (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Rounds);
	float t0;
	// return p.ammo_shells + VRGetEntWeaponClip(p, cVR_MainHand);
	t0 = E (p)->ammo_shells;
	t0 = t0 + qc::VRGetEntWeaponClip (p, G->TRUE_);
	return t0;
}

// vr_flatitems_test.qc:178
void VR_FFX_Hold (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Hold);
	float t1 = F (77521); // (read before written on a path: the VM's slot)
	float ternary, kind, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506, grabMain, t0, t3,
	    t5, t7, t8, t12, t14;
	int t6 = I (77526); // (read before written on a path: the VM's slot)
	int onGrab, ternary_77509, onOther, ternary_77511, eTakes, ternary_77514, ternary_77515, ternary_77516;
	glm::vec3 v0, v1;
	// if(vr_ffx_s == 0) // the shotgun in the main hand, the off hand free
	if (G->vr_ffx_s == 0.0f)
	{
		// if(vr_ffx_case >= (vr_ffx_on == 5 ? 1 : VR_FFX_HOLD_CASES))
		if (G->vr_ffx_on == 5.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		if (G->vr_ffx_case >= ternary)
		{
			// localcmd("-attack\n");
			bi::localcmd (qstr::attack_nl);
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_ffx_on = 0;
			G->vr_ffx_on = 0.0f;
			// cvar_set("vr_flatitems_test", "0");
			bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
			// return;
			return;
		}
		// if(vr_ffx_on != 5) { localcmd("impulse 154\n"); }
		if (G->vr_ffx_on != 5.0f)
		{
			bi::localcmd (qstr::impulse_154_nl);
		}
		// VR_FFX_To(1, 10);
		qc::VR_FFX_To (1.0f, 10.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 1)
	if (G->vr_ffx_s == 1.0f)
	{
		// if(vr_ffx_on != 5) { VR_FFX_MakeFull(p); }
		if (G->vr_ffx_on != 5.0f)
		{
			qc::VR_FFX_MakeFull (p);
		}
		// float kind = vr_ffx_case == 0 ? 0 : vr_ffx_case == 1 ? 3 : vr_ffx_case == 2 ? 5 : vr_ffx_case == 3 ? 6 : vr_ffx_case == 4 ? 7 : 8;
		if (G->vr_ffx_case == 0.0f)
		{
			ternary_77502 = 0.0f;
		}
		else
		{
			if (G->vr_ffx_case == 1.0f)
			{
				ternary_77503 = 3.0f;
			}
			else
			{
				if (G->vr_ffx_case == 2.0f)
				{
					ternary_77504 = 5.0f;
				}
				else
				{
					if (G->vr_ffx_case == 3.0f)
					{
						ternary_77505 = 6.0f;
					}
					else
					{
						if (G->vr_ffx_case == 4.0f)
						{
							ternary_77506 = 7.0f;
						}
						else
						{
							ternary_77506 = 8.0f;
						}
						ternary_77505 = ternary_77506;
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		kind = ternary_77502;
		// vr_ffx_item = VR_FFX_SpawnKind(kind, p.origin + VR_FFX_Ahead(p) * 96);
		v0 = E (p)->origin;
		v1 = qc::VR_FFX_Ahead (p) * 96.0f;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (kind, v0 + v1);
		// VR_FFX_To(2, 0);
		qc::VR_FFX_To (2.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 2) // placed: look at it
	if (G->vr_ffx_s == 2.0f)
	{
		// if(VR_FFX_Placed(vr_ffx_item))
		t0 = qc::VR_FFX_Placed (G->vr_ffx_item) != 0.0f;
		if (QI (t0))
		{
			// VR_FFX_LookAt(p, vr_ffx_item);
			qc::VR_FFX_LookAt (p, G->vr_ffx_item);
			// VR_FFX_To(3, 2); // (two frames: the hands' frame has searched along the view since: the preview)
			qc::VR_FFX_To (3.0f, 2.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 3) // E
	if (G->vr_ffx_s == 3.0f)
	{
		// float grabMain = VR_Hand_Free(p, cVR_MainHand, VR_HANDFREE_LOCKED);
		grabMain = qc::VR_Hand_Free (p, G->TRUE_, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// entity onGrab = grabMain ? p.mainhand_fgtarget : p.offhand_fgtarget;
		if (grabMain != 0.0f)
		{
			ternary_77509 = E (p)->mainhand_fgtarget.ofs ();
		}
		else
		{
			ternary_77509 = E (p)->offhand_fgtarget.ofs ();
		}
		onGrab = ternary_77509;
		// entity onOther = grabMain ? p.offhand_fgtarget : p.mainhand_fgtarget;
		if (grabMain != 0.0f)
		{
			ternary_77511 = E (p)->offhand_fgtarget.ofs ();
		}
		else
		{
			ternary_77511 = E (p)->mainhand_fgtarget.ofs ();
		}
		onOther = ternary_77511;
		// makeforward(p.v_angle);
		bi::makeforward (E (p)->v_angle);
		// entity oldSelf = self;
		// self = p; // (the search's traces pass its self)
		{
			const SelfScope selfScope (p);
			// entity eTakes = VR_Forcegrab_FindTargetAlong(VRGetHeadPos(p), v_forward);
			QSETV (OFS_PARM0, qc::VRGetHeadPos (p));
			QSETV (OFS_PARM1, G->v_forward);
			QCPP_CALL (324667, 2, qct::VR_Forcegrab_FindTargetAlong);
			eTakes = I (OFS_RETURN);
			// self = oldSelf;
		}
		// VR_Test_Check(onGrab == eTakes && !p.offhand_fglocked && !p.mainhand_fglocked && onOther == world,
		t0 = onGrab == eTakes;
		if (QI (t0))
		{
			t1 = !E (p)->offhand_fglocked;
		}
		t0 = (t0 && t1) && !E (p)->mainhand_fglocked;
		t0 = t0 && (onOther == G->world.ofs ());
		// eTakes.classname, grabMain ? "main" : "off", vr_ffx_item.classname, p.offhand_fgtarget.classname,
		if (grabMain != 0.0f)
		{
			ternary_77514 = qstr::main.id ();
		}
		else
		{
			ternary_77514 = qstr::off.id ();
		}
		// p.mainhand_fgtarget.classname));
		bi::sprintf (qstr::the_force_grab_preview_is_on,
		             E (eTakes)->classname.bits (),
		             ternary_77514,
		             E (G->vr_ffx_item)->classname.bits (),
		             E (E (p)->offhand_fgtarget)->classname.bits (),
		             E (E (p)->mainhand_fgtarget)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// dprint(sprintf("flatitems: hands %g %g, off hand free %g, grabbing %s\n", VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeapon(p, cVR_OffHand),
		t0 = E (p)->weapon;
		t3 = t0 + (E (p)->weapon2 * 0.0f);
		t5 = E (p)->weapon2;
		t6 = QI ((E (p)->weapon * 0.0f) + t5);
		// VR_Hand_Free(p, cVR_OffHand, VR_HANDFREE_LOCKED), vr_ffx_item.classname));
		F (OFS_RETURN) = qc::VR_Hand_Free (p, G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		bi::dprint (
		    bi::sprintf (qstr::flatitems_hands_g_g_off_hand, t3, t6, F (OFS_RETURN), E (G->vr_ffx_item)->classname.bits ()));
		// p.impulse = 46;
		p.set (&qfields::impulse, 46.0f);
		// VR_FFX_To(4, 0);
		qc::VR_FFX_To (4.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 4) // it arrives: in the hand, or taken at once
	if (G->vr_ffx_s == 4.0f)
	{
		// if(vr_ffx_item.model == string_null || VR_Carry_Held(p, cVR_OffHand) == vr_ffx_item)
		t3 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (!QI (t3))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
			t6 = QI (I (OFS_RETURN) == G->vr_ffx_item.ofs ());
		}
		if (t3 || QF (t6))
		{
			// dprint(sprintf("flatitems: %s %s\n", vr_ffx_item.classname, vr_ffx_item.model == string_null ? "taken at once" : "in the off hand"));
			if (QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null))
			{
				ternary_77515 = qstr::taken_at_once.id ();
			}
			else
			{
				ternary_77515 = qstr::in_the_off_hand.id ();
			}
			bi::dprint (bi::sprintf (qstr::flatitems_s_s_nl, E (G->vr_ffx_item)->classname.bits (), ternary_77515));
			// vr_ffx_ammo = VR_FFX_Rounds(p);
			G->vr_ffx_ammo = qc::VR_FFX_Rounds (p);
			// if(vr_ffx_on == 5)
			if (G->vr_ffx_on == 5.0f)
			{
				// VR_FFX_To(10, 0); // (the shotgun after it, as he would: 2 cycles the right hand)
				qc::VR_FFX_To (10.0f, 0.0f);
				// return;
				return;
			}
			// localcmd("+attack\n");
			bi::localcmd (qstr::attack_nl_2);
			// VR_FFX_To(5, 0);
			qc::VR_FFX_To (5.0f, 0.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 11)
	if (G->vr_ffx_s == 11.0f)
	{
		// VR_Test_Check(p.currentammo == AID_SHELLS, sprintf("give n 40: the main hand's ammo id stays shells (%g)", p.currentammo));
		t3 = E (p)->currentammo == G->TRUE_;
		bi::sprintf (qstr::give_n_40_the_main_hand, E (p)->currentammo);
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		// vr_ffx_ammo = VR_FFX_Rounds(p);
		G->vr_ffx_ammo = qc::VR_FFX_Rounds (p);
		// localcmd("+attack\n");
		bi::localcmd (qstr::attack_nl_2);
		// VR_FFX_To(5, 0);
		qc::VR_FFX_To (5.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 10)
	if (G->vr_ffx_s == 10.0f)
	{
		// if(WeaponIdToAmmoId(VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeaponFlags(p, cVR_MainHand)) == AID_SHELLS)
		t3 = E (p)->weapon;
		t8 = t3 + (E (p)->weapon2 * 0.0f);
		t7 = E (p)->weaponflags;
		F (OFS_RETURN) = qc::WeaponIdToAmmoId (t8, t7 + (E (p)->weaponflags2 * 0.0f));
		if (F (OFS_RETURN) == G->TRUE_)
		{
			// dprint(sprintf("flatitems: 2 gave the main hand weapon %g, off %g, ammo ids %g %g\n", VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeapon(p, cVR_OffHand), p.current
			t8 = E (p)->weapon;
			t12 = t8 + (E (p)->weapon2 * 0.0f);
			t14 = E (p)->weapon2;
			bi::dprint (bi::sprintf (qstr::flatitems_2_gave_the_main_hand,
			                         t12,
			                         (E (p)->weapon * 0.0f) + t14,
			                         E (p)->currentammo,
			                         E (p)->currentammo2));
			// localcmd("give n 40\n"); // (the console's own: Host_Give_f, what the Debug menu's weapon rows use too)
			bi::localcmd (qstr::give_n_40_nl);
			// VR_FFX_To(11, 4);
			qc::VR_FFX_To (11.0f, 4.0f);
			// return;
			return;
		}
		// cvar_set("vr_flat_holsters", "0"); // (2's cycle, as he played: the holsters off, vr_flatholster.qc)
		bi::cvar_set (qstr::vr_flat_holsters, qstr::n0);
		// p.impulse = 2;
		p.set (&qfields::impulse, 2.0f);
		// vr_ffx_wait = 4;
		G->vr_ffx_wait = 4.0f;
		// return;
		return;
	}
	// if(vr_ffx_s == 5) // the shot
	if (G->vr_ffx_s == 5.0f)
	{
		// if(VR_FFX_Rounds(p) < vr_ffx_ammo)
		F (OFS_RETURN) = qc::VR_FFX_Rounds (p);
		if (F (OFS_RETURN) < G->vr_ffx_ammo)
		{
			// localcmd("-attack\n");
			bi::localcmd (qstr::attack_nl);
			// vr_ffx_item.model == string_null ? "taken" : "held", vr_ffx_ammo, VR_FFX_Rounds(p)));
			if (QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null))
			{
				ternary_77516 = qstr::taken.id ();
			}
			else
			{
				ternary_77516 = qstr::held.id ();
			}
			F (OFS_RETURN) = qc::VR_FFX_Rounds (p);
			bi::sprintf (qstr::s_the_shot_goes_with_it,
			             E (G->vr_ffx_item)->classname.bits (),
			             ternary_77516,
			             G->vr_ffx_ammo,
			             F (OFS_RETURN));
			qc::VR_Test_Check (G->TRUE_, Str (QI (F (OFS_RETURN))));
			// VR_FFX_To(6, 4);
			qc::VR_FFX_To (6.0f, 4.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 6) // RMB too: the off hand's own trigger on what it holds
	if (G->vr_ffx_s == 6.0f)
	{
		// localcmd("+offhandattack\n");
		bi::localcmd (qstr::offhandattack_nl);
		// VR_FFX_To(7, 6);
		qc::VR_FFX_To (7.0f, 6.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 7)
	if (G->vr_ffx_s == 7.0f)
	{
		// localcmd("-offhandattack\n");
		bi::localcmd (qstr::offhandattack_nl_2);
		// if(vr_ffx_item.model != string_null)
		if (QI (QCPP_SNE (E (G->vr_ffx_item)->model, G->string_null)))
		{
			// VR_Test_Check(VR_Carry_Held(p, cVR_OffHand) == vr_ffx_item, sprintf("%s: the hand keeps it after the shots", vr_ffx_item.classname));
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
			t12 = I (OFS_RETURN) == G->vr_ffx_item.ofs ();
			bi::sprintf (qstr::s_the_hand_keeps_it_after, E (G->vr_ffx_item)->classname.bits ());
			qc::VR_Test_Check (t12, Str (QI (F (OFS_RETURN))));
			// VR_Hand_Release(p, cVR_OffHand, "test");
			qc::VR_Hand_Release (p, G->cVR_OffHand, qstr::test);
			// VR_Carry_Loose(vr_ffx_item);
			qc::VR_Carry_Loose (G->vr_ffx_item);
		}
		// VR_FFX_Forget(vr_ffx_item);
		qc::VR_FFX_Forget (G->vr_ffx_item);
		// vr_ffx_case = vr_ffx_case + 1;
		G->vr_ffx_case = G->vr_ffx_case + 1.0f;
		// VR_FFX_To(0, 2);
		qc::VR_FFX_To (0.0f, 2.0f);
		// return;
		return;
	}
	// };
}

// vr_flatitems_test.qc:305
float VR_FFX_WalkGot (Ent p, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_WalkGot);
	// if(xKind <= 2) { return p.armorvalue > 0; }
	if (xKind <= 2.0f)
	{
		return E (p)->armorvalue > 0.0f;
	}
	// if(xKind == 3) { return !!(p.items & IT_KEY1); }
	if (xKind == 3.0f)
	{
		return !(!(float)((int)E (p)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
	}
	// if(xKind == 4) { return !!(p.items & IT_KEY2); }
	if (xKind == 4.0f)
	{
		return !(!(float)((int)E (p)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
	}
	// if(xKind == 5) { return !!(p.items & IT_SUIT); }
	if (xKind == 5.0f)
	{
		return !(!(float)((int)E (p)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
	}
	// if(xKind == 6) { return !!(serverflags & 1); }
	if (xKind == 6.0f)
	{
		return !(!(float)((int)G->serverflags & (int)1.0f));
	}
	// if(xKind == 7) { return p.ammo_shells > 10; }
	if (xKind == 7.0f)
	{
		return E (p)->ammo_shells > 10.0f;
	}
	// if(xKind == 8) { return p.health > 50; }
	if (xKind == 8.0f)
	{
		return E (p)->health > 50.0f;
	}
	// if(xKind == 9) { return !!(p.items & IT_QUAD); }
	if (xKind == 9.0f)
	{
		return !(!(float)((int)E (p)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	}
	// if(xKind == 10) { return !!(p.items & IT_INVULNERABILITY); }
	if (xKind == 10.0f)
	{
		return !(!(float)((int)E (p)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
	}
	// if(xKind == 11) { return !!(p.items & IT_INVISIBILITY); }
	if (xKind == 11.0f)
	{
		return !(!(float)((int)E (p)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
	}
	// if(xKind == 12) { return !!(p.items & IT_SUPER_SHOTGUN); }
	if (xKind == 12.0f)
	{
		return !(!(float)((int)E (p)->items & (int)G->VR_ATT_DAGGER_));
	}
	// if(xKind == 13) { return p.ammo_rockets > 0; }
	if (xKind == 13.0f)
	{
		return E (p)->ammo_rockets > 0.0f;
	}
	// if(xKind == 14) { return p.ammo_cells > 0; }
	if (xKind == 14.0f)
	{
		return E (p)->ammo_cells > 0.0f;
	}
	// if(xKind == 15) { return p.ammo_nails > 0; }
	if (xKind == 15.0f)
	{
		return E (p)->ammo_nails > 0.0f;
	}
	// if(xKind == 16) { return p.ammo_shells > 100; }
	if (xKind == 16.0f)
	{
		return E (p)->ammo_shells > 100.0f;
	}
	// if(xKind == 17 || xKind == 18) { return p.health > 100; }
	if ((xKind == 17.0f) || (xKind == 18.0f))
	{
		return E (p)->health > 100.0f;
	}
	// return p.ammo_shells > 10;
	return E (p)->ammo_shells > 10.0f;
}

// vr_flatitems_test.qc:327
void VR_FFX_MakeBare (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_MakeBare);
	int t0;
	// p.armortype = 0;
	p.set (&qfields::armortype, 0.0f);
	// p.armorvalue = 0;
	p.set (&qfields::armorvalue, 0.0f);
	// VR_ItemUtil_EntDelItem(p, IID_ARMOR1);
	qc::VR_ItemUtil_EntDelItem (p, G->TRUE_);
	// VR_ItemUtil_EntDelItem(p, IID_ARMOR2);
	qc::VR_ItemUtil_EntDelItem (p, G->VR_ATT_DAGGER_);
	// VR_ItemUtil_EntDelItem(p, IID_ARMOR3);
	qc::VR_ItemUtil_EntDelItem (p, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// p.items = p.items - (p.items & (IT_KEY1 | IT_KEY2 | IT_SUIT | IT_QUAD | IT_INVULNERABILITY | IT_INVISIBILITY | IT_SUPER_SHOTGUN));
	t0 = QI (E (p)->items - (float)((int)E (p)->items & (int)8257538.0f));
	p.set (&qfields::items, QF (t0));
	// p.health = 50;
	p.set (&qfields::health, 50.0f);
	// p.ammo_shells = 10;
	p.set (&qfields::ammo_shells, 10.0f);
	// p.ammo_rockets = 0;
	p.set (&qfields::ammo_rockets, 0.0f);
	// p.ammo_cells = 0;
	p.set (&qfields::ammo_cells, 0.0f);
	// p.ammo_nails = 0;
	p.set (&qfields::ammo_nails, 0.0f);
	// serverflags = serverflags - (serverflags & 1);
	G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)1.0f);
	// };
}

// vr_flatitems_test.qc:344
void VR_FFX_Walk (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Walk);
	float past, gone, got, t0;
	int ternary;
	glm::vec3 d, v0;
	// if(vr_ffx_s == 0) // the next: bare, at the start of the same stretch, the pickup ahead
	if (G->vr_ffx_s == 0.0f)
	{
		// if(vr_ffx_case >= VR_FFX_WALK_CASES)
		if (G->vr_ffx_case >= G->VR_MELEE_JUMP_)
		{
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_ffx_on = 0;
			G->vr_ffx_on = 0.0f;
			// cvar_set("vr_flatitems_test", "0");
			bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
			// return;
			return;
		}
		// if(vr_ffx_case == 0)
		if (G->vr_ffx_case == 0.0f)
		{
			// vr_ffx_from = p.origin;
			G->vr_ffx_from = E (p)->origin;
		}
		// VR_FFX_MakeBare(p);
		qc::VR_FFX_MakeBare (p);
		// if(vr_ffx_case == 16) { p.ammo_shells = 100; }
		if (G->vr_ffx_case == 16.0f)
		{
			p.set (&qfields::ammo_shells, 100.0f);
		}
		// if(vr_ffx_case == 17 || vr_ffx_case == 18) { p.health = 100; }
		if ((G->vr_ffx_case == 17.0f) || (G->vr_ffx_case == 18.0f))
		{
			p.set (&qfields::health, 100.0f);
		}
		// localcmd(sprintf("setpos %g %g %g 0 %g 0\n", vr_ffx_from_x, vr_ffx_from_y, vr_ffx_from_z, p.v_angle_y));
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_0_g, G->vr_ffx_from.x, G->vr_ffx_from.y, G->vr_ffx_from.z, E (p)->v_angle.y));
		// VR_FFX_To(1, 4);
		qc::VR_FFX_To (1.0f, 4.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 1)
	if (G->vr_ffx_s == 1.0f)
	{
		// vr_ffx_item = VR_FFX_SpawnKind(vr_ffx_case, vr_ffx_from + VR_FFX_Ahead(p) * 120);
		v0 = qc::VR_FFX_Ahead (p) * 120.0f;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (G->vr_ffx_case, G->vr_ffx_from + v0);
		// VR_FFX_To(2, 0);
		qc::VR_FFX_To (2.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 2)
	if (G->vr_ffx_s == 2.0f)
	{
		// if(VR_FFX_Placed(vr_ffx_item))
		t0 = qc::VR_FFX_Placed (G->vr_ffx_item) != 0.0f;
		if (QI (t0))
		{
			// localcmd("+forward\n");
			bi::localcmd (qstr::forward_nl);
			// VR_FFX_To(3, 0);
			qc::VR_FFX_To (3.0f, 0.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 3) // on until it is gone, or he has walked past it
	if (G->vr_ffx_s == 3.0f)
	{
		// vector d = p.origin - vr_ffx_from;
		d = E (p)->origin - G->vr_ffx_from;
		// d_z = 0;
		d.z = 0.0f;
		// float past = vlen(d) > 200;
		past = qbi::vlen (d) > 200.0f;
		// float gone = vr_ffx_item.model == string_null;
		gone = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		// if(gone || past)
		if (gone || past)
		{
			// localcmd("-forward\n");
			bi::localcmd (qstr::forward_nl_2);
			// float got = VR_FFX_WalkGot(p, vr_ffx_case);
			got = qc::VR_FFX_WalkGot (p, G->vr_ffx_case);
			// if(vr_ffx_case == 16 || vr_ffx_case == 17)
			// (12, the super shotgun: a floating weapon is left lying too, taken only by a hand or a force grab, since
			// dc5f81255b, 2026-12-17: weapon_touch)
			if ((G->vr_ffx_case == 12.0f) || (G->vr_ffx_case == 16.0f) || (G->vr_ffx_case == 17.0f))
			{
				// VR_Test_Check(!gone && !got, sprintf("walked over the %s: left lying (taken %g)", VR_FFX_KindName(vr_ffx_case), gone));
				t0 = (!gone) && (!got);
				I (OFS_RETURN) = qc::VR_FFX_KindName (G->vr_ffx_case).id ();
				bi::sprintf (qstr::walked_over_the_s_left_lying, F (OFS_RETURN), gone);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// else
				// VR_Test_Check(gone && got, sprintf("walked over the %s: taken %g, his now %g", VR_FFX_KindName(vr_ffx_case), gone, got));
			}
			else
			{
				t0 = gone && got;
				I (OFS_RETURN) = qc::VR_FFX_KindName (G->vr_ffx_case).id ();
				bi::sprintf (qstr::walked_over_the_s_taken_g, F (OFS_RETURN), gone, got);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// if(vr_ffx_case <= 2)
			}
			if (G->vr_ffx_case <= 2.0f)
			{
				// VR_Test_Check(p.vr_pp_mask != 0, sprintf("... the plates respond (mask %g, armour %g, type %g)", p.vr_pp_mask, p.armorvalue, p.armortype));
				t0 = E (p)->vr_pp_mask != 0.0f;
				bi::sprintf (qstr::the_plates_respond_mask_g_armour, E (p)->vr_pp_mask, E (p)->armorvalue, E (p)->armortype);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			// VR_FFX_Forget(gone ? world : vr_ffx_item);
			if (gone != 0.0f)
			{
				ternary = G->world.ofs ();
			}
			else
			{
				ternary = G->vr_ffx_item.ofs ();
			}
			qc::VR_FFX_Forget (Ent (ternary));
			// vr_ffx_case = vr_ffx_case + 1;
			G->vr_ffx_case = G->vr_ffx_case + 1.0f;
			// VR_FFX_To(0, 2);
			qc::VR_FFX_To (0.0f, 2.0f);
		}
		// return;
		return;
	}
	// };
}

// vr_flatitems_test.qc:413
void VR_FFX_Better (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Better);
	float t1 = F (85840); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0, v1;
	// if(vr_ffx_s == 0)
	if (G->vr_ffx_s == 0.0f)
	{
		// VR_FFX_MakeBare(p);
		qc::VR_FFX_MakeBare (p);
		// vr_ffx_item = VR_FFX_SpawnKind(vr_ffx_case, p.origin + VR_FFX_Ahead(p) * 96);
		v0 = E (p)->origin;
		v1 = qc::VR_FFX_Ahead (p) * 96.0f;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (G->vr_ffx_case, v0 + v1);
		// VR_FFX_To(1, 0);
		qc::VR_FFX_To (1.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 1)
	if (G->vr_ffx_s == 1.0f)
	{
		// if(VR_FFX_Placed(vr_ffx_item))
		t0 = qc::VR_FFX_Placed (G->vr_ffx_item) != 0.0f;
		if (QI (t0))
		{
			// VR_FFX_LookAt(p, vr_ffx_item);
			qc::VR_FFX_LookAt (p, G->vr_ffx_item);
			// VR_FFX_To(2, 0);
			qc::VR_FFX_To (2.0f, 0.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 2)
	if (G->vr_ffx_s == 2.0f)
	{
		// p.impulse = 46;
		p.set (&qfields::impulse, 46.0f);
		// VR_FFX_To(3, 0);
		qc::VR_FFX_To (3.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 3)
	if (G->vr_ffx_s == 3.0f)
	{
		// if(vr_ffx_item.model == string_null || VR_Carry_Held(p, cVR_OffHand) == vr_ffx_item || VR_Carry_Held(p, cVR_MainHand) == vr_ffx_item)
		t0 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (!QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
			t1 = I (OFS_RETURN) == G->vr_ffx_item.ofs ();
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->TRUE_).ofs ();
			t1 = I (OFS_RETURN) == G->vr_ffx_item.ofs ();
		}
		if (t0 || t1)
		{
			// VR_FFX_To(4, 2);
			qc::VR_FFX_To (4.0f, 2.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 4)
	if (G->vr_ffx_s == 4.0f)
	{
		// VR_Test_Check(vr_ffx_item.model == string_null && p.armorvalue > 0, sprintf("E on the %s: worn at once (armour %g)", VR_FFX_KindName(vr_ffx_case), p.armorvalue)
		t0 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (QI (t0))
		{
			t1 = E (p)->armorvalue > 0.0f;
		}
		t0 = t0 && t1;
		I (OFS_RETURN) = qc::VR_FFX_KindName (G->vr_ffx_case).id ();
		bi::sprintf (qstr::e_on_the_s_worn_at, F (OFS_RETURN), E (p)->armorvalue);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_Carry_Held(p, cVR_OffHand) == world && VR_Carry_Held(p, cVR_MainHand) == world, "... and nothing is left in a hand");
		I (OFS_RETURN) = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
		t0 = I (OFS_RETURN) == G->world.ofs ();
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->TRUE_).ofs ();
			t1 = I (OFS_RETURN) == G->world.ofs ();
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::and_nothing_is_left_in_a);
		// VR_Test_Check(p.vr_pp_mask != 0, sprintf("... the plates respond (mask %g)", p.vr_pp_mask));
		t0 = E (p)->vr_pp_mask != 0.0f;
		bi::sprintf (qstr::the_plates_respond_mask_g, E (p)->vr_pp_mask);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_ffx_on = 0;
		G->vr_ffx_on = 0.0f;
		// cvar_set("vr_flatitems_test", "0");
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		// return;
		return;
	}
	// };
}

// vr_flatitems_test.qc:466
float VR_FFX_InHand (Ent p, Ent xKey)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_InHand);
	float t1 = F (85840); // (read before written on a path: the VM's slot)
	int t0;
	// return xKey.model == string_null || VR_Carry_Held(p, cVR_OffHand) == xKey || VR_Carry_Held(p, cVR_MainHand) == xKey;
	t0 = QI (QCPP_SEQ (E (xKey)->model, G->string_null));
	if (!t0)
	{
		t1 = qc::VR_Carry_Held (p, G->cVR_OffHand) == xKey;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = qc::VR_Carry_Held (p, G->TRUE_) == xKey;
	}
	return QF (t0) || t1;
}

// vr_flatitems_test.qc:471
void VR_FFX_PalmFirst (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_PalmFirst);
	float t2 = F (85841); // (read before written on a path: the VM's slot)
	float a, b, ternary, turn, took, t0, t1;
	int swap;
	glm::vec3 v0, v1;
	// if(vr_ffx_s == 0)
	if (G->vr_ffx_s == 0.0f)
	{
		// VR_FFX_MakeFull(p);
		qc::VR_FFX_MakeFull (p);
		// vr_ffx_item = VR_FFX_SpawnKind(3, p.origin + VR_FFX_Ahead(p) * 96);
		v0 = E (p)->origin;
		v1 = qc::VR_FFX_Ahead (p) * 96.0f;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (3.0f, v0 + v1);
		// vr_ffx_item2 = VR_FFX_SpawnKind(4, p.origin + VR_FFX_Ahead(p) * 96 + '0 0 16');
		v0 = E (p)->origin;
		v1 = qc::VR_FFX_Ahead (p) * 96.0f;
		G->vr_ffx_item2 = qc::VR_FFX_SpawnKind (4.0f, (v0 + v1) + glm::vec3 (0.0f, 0.0f, 16.0f));
		// vr_ffx_flewAt = 0;
		G->vr_ffx_flewAt = 0.0f;
		// vr_ffx_doubled = 0;
		G->vr_ffx_doubled = 0.0f;
		// VR_FFX_To(1, 0);
		qc::VR_FFX_To (1.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 1)
	if (G->vr_ffx_s == 1.0f)
	{
		// if(VR_FFX_Placed(vr_ffx_item) && VR_FFX_Placed(vr_ffx_item2))
		t0 = qc::VR_FFX_Placed (G->vr_ffx_item);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_FFX_Placed (G->vr_ffx_item2);
		}
		if (t0 && F (OFS_RETURN))
		{
			// VR_FFX_LookAt(p, vr_ffx_item);
			qc::VR_FFX_LookAt (p, G->vr_ffx_item);
			// VR_FFX_LookAt(p, vr_ffx_item2);
			qc::VR_FFX_LookAt (p, G->vr_ffx_item2);
			// setorigin(vr_ffx_item2, vr_ffx_item2.origin + '0 0 8');
			bi::setorigin (G->vr_ffx_item2, E (G->vr_ffx_item2)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
			// VR_FFX_To(2, 0);
			qc::VR_FFX_To (2.0f, 0.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 2)
	if (G->vr_ffx_s == 2.0f)
	{
		// localcmd("vr_flat_fg_press\n");
		bi::localcmd (qstr::vr_flat_fg_press_nl);
		// vr_ffx_pressAt = time;
		G->vr_ffx_pressAt = G->time;
		// VR_FFX_To(3, 1);
		qc::VR_FFX_To (3.0f, 1.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 3 || vr_ffx_s == 4)
	t1 = G->vr_ffx_s == 4.0f;
	if ((G->vr_ffx_s == 3.0f) || t1)
	{
		// if(vr_ffx_s == 3)
		if (G->vr_ffx_s == 3.0f)
		{
			// localcmd("vr_flat_fg_press\n");
			bi::localcmd (qstr::vr_flat_fg_press_nl);
			// vr_ffx_s = 4;
			G->vr_ffx_s = 4.0f;
		}
		// float a = vr_ffx_item.fg_state == 1 && vr_ffx_item.fg_player == p;
		a = E (G->vr_ffx_item)->fg_state == 1.0f && E (G->vr_ffx_item)->fg_player == p;
		// float b = vr_ffx_item2.fg_state == 1 && vr_ffx_item2.fg_player == p;
		b = E (G->vr_ffx_item2)->fg_state == 1.0f && E (G->vr_ffx_item2)->fg_player == p;
		// if(a && b && vr_ffx_item.fg_hand == vr_ffx_item2.fg_hand)
		if ((a && b) && E (G->vr_ffx_item)->fg_hand == E (G->vr_ffx_item2)->fg_hand)
		{
			// vr_ffx_doubled = vr_ffx_doubled + 1;
			G->vr_ffx_doubled = G->vr_ffx_doubled + 1.0f;
		}
		// if(!vr_ffx_flewAt && (a || b))
		if (!G->vr_ffx_flewAt && (a || b))
		{
			// vr_ffx_flewAt = time;
			G->vr_ffx_flewAt = G->time;
			// vr_ffx_flewHand = a ? vr_ffx_item.fg_hand : vr_ffx_item2.fg_hand;
			if (a != 0.0f)
			{
				ternary = E (G->vr_ffx_item)->fg_hand;
			}
			else
			{
				ternary = E (G->vr_ffx_item2)->fg_hand;
			}
			G->vr_ffx_flewHand = ternary;
			// if(!a)
			if (!QI (a))
			{
				// entity swap = vr_ffx_item;
				swap = G->vr_ffx_item.ofs ();
				// vr_ffx_item = vr_ffx_item2;
				G->vr_ffx_item = G->vr_ffx_item2;
				// vr_ffx_item2 = swap;
				G->vr_ffx_item2 = Ent (swap);
			}
			// if(vr_ffx_flewAt && !a && !b && vr_ffx_item.fg_state != 1)
		}
		t1 = !b;
		t0 = (G->vr_ffx_flewAt && (!a)) && t1;
		if (QI (t0))
		{
			t1 = E (G->vr_ffx_item)->fg_state != 1.0f;
		}
		if (t0 && t1)
		{
			// VR_FFX_To(5, 36); // (half a second more: a second grab's flight, if one went, ends and is watched no more)
			qc::VR_FFX_To (5.0f, 36.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 5)
	if (G->vr_ffx_s == 5.0f)
	{
		// float turn = cvar_hget(cvarh_vr_flat_fg_turn_time);
		turn = qbi::cvar_hget (G->cvarh_vr_flat_fg_turn_time);
		// float took = vr_ffx_flewAt - vr_ffx_pressAt;
		took = G->vr_ffx_flewAt - G->vr_ffx_pressAt;
		// VR_Test_Check(vr_ffx_flewAt > 0 && took >= turn - 0.02,
		t0 = G->vr_ffx_flewAt > 0.0f && took >= (turn - 0.0199999996f);
		// sprintf("E: the palm turns out first: the key flew %g s after the press (turn %g s)", took, turn));
		bi::sprintf (qstr::e_the_palm_turns_out_first, took, turn);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(took <= turn + cvar_hget(cvarh_vr_flat_fg_detach_time) + 0.15, sprintf("... and not long after it (%g s)", took));
		t0 = turn + qbi::cvar_hget (G->cvarh_vr_flat_fg_detach_time);
		t0 = took <= (t0 + 0.150000006f);
		bi::sprintf (qstr::and_not_long_after_it_g, took);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_ffx_doubled == 0, sprintf("two quick presses: never two objects flying at one hand (%g frames)", vr_ffx_doubled));
		t0 = G->vr_ffx_doubled == 0.0f;
		bi::sprintf (qstr::two_quick_presses_never_two_objects, G->vr_ffx_doubled);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_FFX_InHand(p, vr_ffx_item) && (vr_ffx_item.model == string_null || VR_Carry_Held(p, vr_ffx_flewHand) == vr_ffx_item),
		t0 = qc::VR_FFX_InHand (p, G->vr_ffx_item);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
			if (!QI (t1))
			{
				I (OFS_RETURN) = qc::VR_Carry_Held (p, G->vr_ffx_flewHand).ofs ();
				t2 = I (OFS_RETURN) == G->vr_ffx_item.ofs ();
			}
			t1 = t1 || t2;
		}
		t0 = t0 && t1;
		// sprintf("the first key ends in the hand it flew to (%g)", vr_ffx_flewHand));
		bi::sprintf (qstr::the_first_key_ends_in_the, G->vr_ffx_flewHand);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_ffx_on = 0;
		G->vr_ffx_on = 0.0f;
		// cvar_set("vr_flatitems_test", "0");
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		// return;
		return;
	}
	// };
}

// vr_flatitems_test.qc:550
void VR_FFX_Pictures (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Pictures);
	float t1 = F (85840); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0, v1;
	// if(vr_ffx_s == 0)
	if (G->vr_ffx_s == 0.0f)
	{
		// VR_FFX_MakeBare(p);
		qc::VR_FFX_MakeBare (p);
		// vr_ffx_from = p.origin;
		G->vr_ffx_from = E (p)->origin;
		// vr_ffx_item = VR_FFX_SpawnKind(2, p.origin + VR_FFX_Ahead(p) * 110);
		v0 = E (p)->origin;
		v1 = qc::VR_FFX_Ahead (p) * 110.0f;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (2.0f, v0 + v1);
		// localcmd(sprintf("setpos %g %g %g 0 %g 0\nvr_flat_orbit 180 70\n", p.origin_x, p.origin_y, p.origin_z, p.v_angle_y)); // (from the front)
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_0_g_2, E (p)->origin.x, E (p)->origin.y, E (p)->origin.z, E (p)->v_angle.y));
		// VR_FFX_To(1, 0);
		qc::VR_FFX_To (1.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 1)
	if (G->vr_ffx_s == 1.0f)
	{
		// if(VR_FFX_Placed(vr_ffx_item))
		t0 = qc::VR_FFX_Placed (G->vr_ffx_item) != 0.0f;
		if (QI (t0))
		{
			// VR_FFX_To(2, 12);
			qc::VR_FFX_To (2.0f, 12.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 2)
	if (G->vr_ffx_s == 2.0f)
	{
		// dprint(sprintf("flatplates: before, mask %g armour %g\n", p.vr_pp_mask, p.armorvalue));
		bi::dprint (bi::sprintf (qstr::flatplates_before_mask_g_armour_g, E (p)->vr_pp_mask, E (p)->armorvalue));
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// VR_FFX_To(3, 8);
		qc::VR_FFX_To (3.0f, 8.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 3)
	if (G->vr_ffx_s == 3.0f)
	{
		// localcmd("+forward\n");
		bi::localcmd (qstr::forward_nl);
		// VR_FFX_To(4, 0);
		qc::VR_FFX_To (4.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 4)
	if (G->vr_ffx_s == 4.0f)
	{
		// if(vr_ffx_item.model == string_null || vlen(p.origin - vr_ffx_from) > 200)
		t0 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (!QI (t0))
		{
			t1 = qbi::vlen (E (p)->origin - G->vr_ffx_from) > 200.0f;
		}
		if (t0 || t1)
		{
			// localcmd("-forward\n");
			bi::localcmd (qstr::forward_nl_2);
			// VR_Test_Check(p.armorvalue > 0 && p.vr_pp_mask != 0, sprintf("walked over red armour: on him (armour %g, mask %g)", p.armorvalue, p.vr_pp_mask));
			t0 = E (p)->armorvalue > 0.0f && E (p)->vr_pp_mask != 0.0f;
			bi::sprintf (qstr::walked_over_red_armour_on_him, E (p)->armorvalue, E (p)->vr_pp_mask);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_FFX_To(5, 150); // the morph's time, as a player sees the plates grow (counted: VR_PP's own duration is under 2 s)
			qc::VR_FFX_To (5.0f, 150.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 5)
	if (G->vr_ffx_s == 5.0f)
	{
		// dprint(sprintf("flatplates: after, mask %g armour %g\n", p.vr_pp_mask, p.armorvalue));
		bi::dprint (bi::sprintf (qstr::flatplates_after_mask_g_armour_g, E (p)->vr_pp_mask, E (p)->armorvalue));
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// VR_FFX_To(6, 8);
		qc::VR_FFX_To (6.0f, 8.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 6)
	if (G->vr_ffx_s == 6.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_ffx_on = 0;
		G->vr_ffx_on = 0.0f;
		// cvar_set("vr_flatitems_test", "0");
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		// return;
		return;
	}
	// };
}

// vr_flatitems_test.qc:625
float VR_FFX_TorchOff (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_TorchOff);
	glm::vec3 a, up;
	// vector a = t.angles;
	a = E (t)->angles;
	// a_x = -a_x;
	a.x = 0.0f - a.x;
	// makevectors(a);
	bi::makevectors (a);
	// vector up = vectoangles(v_forward); // (its pitch: 90 straight up)
	up = bi::vectoangles (G->v_forward);
	// return 90 - up_x;
	return 90.0f - up.x;
}

// vr_flatitems_test.qc:634
void VR_FFX_Blow (Ent p, float xMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Blow);
	float ternary;
	int oldself, ternary_77503;
	glm::vec3 v0;
	// if(vr_ffx_grunt != world)
	if (G->vr_ffx_grunt != G->world)
	{
		// remove(vr_ffx_grunt);
		bi::remove (G->vr_ffx_grunt);
	}
	// entity oldself = self;
	oldself = G->self.ofs ();
	// vr_ffx_grunt = spawn();
	G->vr_ffx_grunt = Ent (bi::spawn ().ofs ());
	// makevectors('0 1 0' * p.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// setorigin(vr_ffx_grunt, p.origin + v_forward * (xMelee ? 36 : 28));
	v0 = E (p)->origin;
	if (xMelee != 0.0f)
	{
		ternary = 36.0f;
	}
	else
	{
		ternary = 28.0f;
	}
	bi::setorigin (G->vr_ffx_grunt, v0 + (G->v_forward * ternary));
	// vr_ffx_grunt.angles_y = p.v_angle_y + 180;
	QSETF (G->vr_ffx_grunt, fld::angles_y, 325617, E (p)->v_angle.y + 180.0f);
	// self = vr_ffx_grunt;
	G->self = G->vr_ffx_grunt;
	// monster_army();
	qc::monster_army ();
	// self = oldself;
	G->self = Ent (oldself);
	// vr_ffx_grunt.health = 1000;
	G->vr_ffx_grunt.set (&qfields::health, 1000.0f);
	// vr_ffx_gruntHp = vr_ffx_grunt.health;
	G->vr_ffx_gruntHp = E (G->vr_ffx_grunt)->health;
	// vr_ffx_top = -1000;
	G->vr_ffx_top = -1000.0f;
	// vr_ffx_near = 1000;
	G->vr_ffx_near = 1000.0f;
	// vr_ffx_frames = 0;
	G->vr_ffx_frames = 0.0f;
	// localcmd(sprintf("vr_flat_prop_melee %g\n", xMelee));
	bi::localcmd (bi::sprintf (qstr::vr_flat_prop_melee_g_nl, xMelee));
	// localcmd(vr_ffx_s == 30 ? "+offhandattack\n" : "vr_flat_punch v\n");
	if (G->vr_ffx_s == 30.0f)
	{
		ternary_77503 = qstr::offhandattack_nl.id ();
	}
	else
	{
		ternary_77503 = qstr::vr_flat_punch_v_nl.id ();
	}
	bi::localcmd (Str (ternary_77503));
	// };
}

// vr_flatitems_test.qc:660
// The item kept where he looks until the grab takes it: put there with nothing under it, it falls (a prop no longer hangs in
// the air), out of the grab's way before the hand has turned its palm out (0.27 s).
static void heldUpToGrab (const Ent& p, const Ent& item)
{
	if (item->fg_state == 0.0f)
	{
		qc::VR_FFX_LookAt (p, item);
	}
}

void VR_FFX_PropFist (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_PropFist);
	float ternary, d1, hurt, ternary_77518, ternary_77519, oldLive, off, t3, t11;
	int held, oldself, how, ternary_77515, ternary_77516, ternary_77517, oldself_77520;
	glm::vec3 hp, ep, gap, v4, v7, v10, v15, v16;
	// entity held = VR_Carry_Held(p, cVR_OffHand);
	held = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
	// if(vr_ffx_s == 0) // the shotgun in the main hand, the off hand free, the view level
	if (G->vr_ffx_s == 0.0f)
	{
		// localcmd("impulse 154\n");
		bi::localcmd (qstr::impulse_154_nl);
		// localcmd(sprintf("setpos %g %g %g 0 %g 0\n", p.origin_x, p.origin_y, p.origin_z, p.v_angle_y));
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_0_g, E (p)->origin.x, E (p)->origin.y, E (p)->origin.z, E (p)->v_angle.y));
		// vr_ffx_grunt = world;
		G->vr_ffx_grunt = G->world;
		// VR_FFX_To(1, 72); // (a second: the off hand onto the fore-end, eased)
		qc::VR_FFX_To (1.0f, 72.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 1)
	if (G->vr_ffx_s == 1.0f)
	{
		// vr_ffx_rel = VRGetEntHandPos(p, cVR_OffHand) - VRGetEntHandPos(p, cVR_MainHand);
		v4 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
		G->vr_ffx_rel = v4 - ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f));
		// entity oldself = self;
		oldself = G->self.ofs ();
		// vr_ffx_item = spawn();
		G->vr_ffx_item = Ent (bi::spawn ().ofs ());
		// setorigin(vr_ffx_item, p.origin + VR_FFX_Ahead(p) * 64);
		v4 = E (p)->origin;
		v7 = qc::VR_FFX_Ahead (p) * 64.0f;
		bi::setorigin (G->vr_ffx_item, v4 + v7);
		// vr_ffx_item.model = "progs/vr_brick1.mdl";
		G->vr_ffx_item.set (&qfields::model, qstr::progs_vr_brick1_mdl);
		// self = vr_ffx_item;
		G->self = G->vr_ffx_item;
		// vr_debris_piece();
		qc::vr_debris_piece (game::self ());
		// self = oldself;
		G->self = Ent (oldself);
		// VR_FFX_LookAt(p, vr_ffx_item);
		qc::VR_FFX_LookAt (p, G->vr_ffx_item);
		// VR_FFX_To(2, 2);
		qc::VR_FFX_To (2.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 2)
	if (G->vr_ffx_s == 2.0f)
	{
		// localcmd("vr_flat_fg_press\n");
		bi::localcmd (qstr::vr_flat_fg_press_nl);
		// VR_FFX_To(3, 0);
		qc::VR_FFX_To (3.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 3) // caught
	if (G->vr_ffx_s == 3.0f)
	{
		// if(held == vr_ffx_item)
		if (held == G->vr_ffx_item.ofs ())
		{
			// vr_ffx_twoHand = 0;
			G->vr_ffx_twoHand = 0.0f;
			// vr_ffx_frames = 0;
			G->vr_ffx_frames = 0.0f;
			// VR_FFX_To(4, 0);
			qc::VR_FFX_To (4.0f, 0.0f);
		}
		else
		{
			heldUpToGrab (p, G->vr_ffx_item);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 4) // a second in the off hand: never two-handed; then where it ended
	if (G->vr_ffx_s == 4.0f)
	{
		// vr_ffx_twoHand = vr_ffx_twoHand + (VRGet2HAiming(p) ? 1 : 0);
		if (!((!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_ffx_twoHand = G->vr_ffx_twoHand + ternary;
		// vr_ffx_frames = vr_ffx_frames + 1;
		G->vr_ffx_frames = G->vr_ffx_frames + 1.0f;
		// if(vr_ffx_frames >= 72)
		if (G->vr_ffx_frames >= 72.0f)
		{
			// float d1 = vlen(VRGetEntHandPos(p, cVR_OffHand) - VRGetEntHandPos(p, cVR_MainHand) - vr_ffx_rel);
			v10 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
			d1 = qbi::vlen ((v10 - ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f))) - G->vr_ffx_rel);
			// VR_Test_Check(vr_ffx_twoHand == 0, sprintf("the brick in the off hand: the shotgun one-handed (%g frames two-handed)", vr_ffx_twoHand));
			t3 = G->vr_ffx_twoHand == 0.0f;
			bi::sprintf (qstr::the_brick_in_the_off_hand, G->vr_ffx_twoHand);
			qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(d1 > 8, sprintf("... the off hand off the fore-end: %g units from where it held it", d1));
			t3 = d1 > 8.0f;
			bi::sprintf (qstr::the_off_hand_off_the_fore, d1);
			qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
			// localcmd("vr_flat_fg_report\nscreenshot\n");
			bi::localcmd (qstr::vr_flat_fg_report_nl_screenshot);
			// VR_FFX_To(5, 4);
			qc::VR_FFX_To (5.0f, 4.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 5 || vr_ffx_s == 7) // V: the overhead swing (5), the fist's punch (7)
	if ((G->vr_ffx_s == 5.0f) || (G->vr_ffx_s == 7.0f))
	{
		// VR_FFX_Blow(p, vr_ffx_s == 5);
		qc::VR_FFX_Blow (p, float (G->vr_ffx_s == 5.0f));
		// VR_FFX_To(vr_ffx_s + 1, 0);
		qc::VR_FFX_To (G->vr_ffx_s + 1.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 30) // RMB: the overhead swing again, from the off hand's own button (+offhandattack)
	if (G->vr_ffx_s == 30.0f)
	{
		// VR_FFX_Blow(p, TRUE);
		qc::VR_FFX_Blow (p, G->TRUE_);
		// VR_FFX_To(31, 0);
		qc::VR_FFX_To (31.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 6 || vr_ffx_s == 8 || vr_ffx_s == 31) // the blow: watched until it hurts the grunt, then until the hand is back
	t3 = (G->vr_ffx_s == 6.0f) || (G->vr_ffx_s == 8.0f);
	t11 = G->vr_ffx_s == 31.0f;
	if (t3 || t11)
	{
		// if(vr_ffx_s == 31 && vr_ffx_frames == 6)
		if ((G->vr_ffx_s == 31.0f) && (G->vr_ffx_frames == 6.0f))
		{
			// localcmd("-offhandattack\n");
			bi::localcmd (qstr::offhandattack_nl_2);
		}
		// vr_ffx_frames = vr_ffx_frames + 1;
		G->vr_ffx_frames = G->vr_ffx_frames + 1.0f;
		// if(vr_ffx_s == 6 && vr_ffx_frames == 22)
		if ((G->vr_ffx_s == 6.0f) && (G->vr_ffx_frames == 22.0f))
		{
			// localcmd("screenshot\n"); // (the swing at its top, to look at)
			bi::localcmd (qstr::screenshot_nl);
		}
		// vector hp = VRGetEntHandPos(p, cVR_OffHand);
		hp = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
		// vector ep = VRGetHeadPos(p);
		ep = qc::VRGetHeadPos (p);
		// vr_ffx_top = max(vr_ffx_top, hp_z - ep_z);
		G->vr_ffx_top = qbi::max_ (G->vr_ffx_top, hp.z - ep.z);
		// vector gap = '0 0 0';
		gap = glm::vec3 (0.0f, 0.0f, 0.0f);
		// gap_x = max(0, max(vr_ffx_grunt.absmin_x - hp_x, hp_x - vr_ffx_grunt.absmax_x));
		gap.x = qbi::max_ (0.0f, qbi::max_ (E (G->vr_ffx_grunt)->absmin.x - hp.x, hp.x - E (G->vr_ffx_grunt)->absmax.x));
		// gap_y = max(0, max(vr_ffx_grunt.absmin_y - hp_y, hp_y - vr_ffx_grunt.absmax_y));
		gap.y = qbi::max_ (0.0f, qbi::max_ (E (G->vr_ffx_grunt)->absmin.y - hp.y, hp.y - E (G->vr_ffx_grunt)->absmax.y));
		// gap_z = max(0, max(vr_ffx_grunt.absmin_z - hp_z, hp_z - vr_ffx_grunt.absmax_z));
		gap.z = qbi::max_ (0.0f, qbi::max_ (E (G->vr_ffx_grunt)->absmin.z - hp.z, hp.z - E (G->vr_ffx_grunt)->absmax.z));
		// vr_ffx_near = min(vr_ffx_near, vlen(gap));
		G->vr_ffx_near = qbi::min_ (G->vr_ffx_near, qbi::vlen (gap));
		// float hurt = vr_ffx_grunt.health < vr_ffx_gruntHp;
		hurt = E (G->vr_ffx_grunt)->health < G->vr_ffx_gruntHp;
		// if(vr_ffx_frames >= 72) // (a second: the swing is 0.79 s, the punch 0.6, with their ways back)
		if (G->vr_ffx_frames >= 72.0f)
		{
			// string how = vr_ffx_s == 6 ? "the overhead swing" : vr_ffx_s == 31 ? "the overhead swing from RMB" : "the fist's punch";
			if (G->vr_ffx_s == 6.0f)
			{
				ternary_77515 = qstr::the_overhead_swing.id ();
			}
			else
			{
				if (G->vr_ffx_s == 31.0f)
				{
					ternary_77516 = qstr::the_overhead_swing_from_rmb.id ();
				}
				else
				{
					ternary_77516 = qstr::the_fist_s_punch.id ();
				}
				ternary_77515 = ternary_77516;
			}
			how = ternary_77515;
			// dprint(sprintf("flatitems: %s: the off hand came %g units from the grunt's box\n", how, vr_ffx_near));
			bi::dprint (bi::sprintf (qstr::flatitems_s_the_off_hand_came, how, G->vr_ffx_near));
			// VR_Test_Check(hurt, sprintf("%s with the brick in the off hand, %s: the grunt hurt (%g)", vr_ffx_s == 31 ? "RMB" : "V", how, vr_ffx_gruntHp - vr_ffx_grunt.healt
			if (G->vr_ffx_s == 31.0f)
			{
				ternary_77517 = qstr::rmb.id ();
			}
			else
			{
				ternary_77517 = qstr::v.id ();
			}
			bi::sprintf (qstr::s_with_the_brick_in_the, ternary_77517, how, G->vr_ffx_gruntHp - E (G->vr_ffx_grunt)->health);
			qc::VR_Test_Check (hurt, Str (QI (F (OFS_RETURN))));
			// if(vr_ffx_s == 6 || vr_ffx_s == 31)
			if ((G->vr_ffx_s == 6.0f) || (G->vr_ffx_s == 31.0f))
			{
				// VR_Test_Check(vr_ffx_top > 0, sprintf("... the hand up over the eye (%g units over it)", vr_ffx_top));
				t3 = G->vr_ffx_top > 0.0f;
				bi::sprintf (qstr::the_hand_up_over_the_eye, G->vr_ffx_top);
				qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
				// vr_ffx_swingTop = vr_ffx_top;
				G->vr_ffx_swingTop = G->vr_ffx_top;
				// else
				// VR_Test_Check(vr_ffx_top < 0, sprintf("... thrown straight, the hand under the eye all the way (%g units over it; the swing %g)", vr_ffx_top, vr_ffx_swingTop));
			}
			else
			{
				t3 = G->vr_ffx_top < 0.0f;
				bi::sprintf (qstr::thrown_straight_the_hand_under_the, G->vr_ffx_top, G->vr_ffx_swingTop);
				qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
				// VR_Test_Check(VR_Carry_Held(p, cVR_OffHand) == vr_ffx_item, "... the brick still in the off hand");
			}
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
			qc::VR_Test_Check (float (I (OFS_RETURN) == G->vr_ffx_item.ofs ()), qstr::the_brick_still_in_the_off);
			// VR_FFX_To(vr_ffx_s == 8 ? 30 : vr_ffx_s == 31 ? 9 : vr_ffx_s + 1, 36); // (the hand settled in the guard again)
			if (G->vr_ffx_s == 8.0f)
			{
				ternary_77518 = 30.0f;
			}
			else
			{
				if (G->vr_ffx_s == 31.0f)
				{
					ternary_77519 = 9.0f;
				}
				else
				{
					ternary_77519 = G->vr_ffx_s + 1.0f;
				}
				ternary_77518 = ternary_77519;
			}
			qc::VR_FFX_To (ternary_77518, 36.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 9) // H drops it; a wall torch on its side where he looks
	if (G->vr_ffx_s == 9.0f)
	{
		// localcmd("impulse 47\nvr_flat_torch_upright 0\n");
		bi::localcmd (qstr::impulse_47_nl_vr_flat_torch);
		// remove(vr_ffx_grunt);
		bi::remove (G->vr_ffx_grunt);
		// vr_ffx_grunt = world;
		G->vr_ffx_grunt = G->world;
		// entity oldself = self;
		oldself_77520 = G->self.ofs ();
		// vr_ffx_item2 = spawn();
		G->vr_ffx_item2 = Ent (bi::spawn ().ofs ());
		// setorigin(vr_ffx_item2, p.origin + VR_FFX_Ahead(p) * 64 + '0 0 40');
		v15 = E (p)->origin;
		v16 = qc::VR_FFX_Ahead (p) * 64.0f;
		bi::setorigin (G->vr_ffx_item2, (v15 + v16) + glm::vec3 (0.0f, 0.0f, 40.0f));
		// vr_ffx_item2.classname = "light_torch_small_walltorch"; // (as the map's, the toolgun's: what makes it a torch, VR_WallTorch_IsTorch)
		G->vr_ffx_item2.set (&qfields::classname, qstr::light_torch_small_walltorch);
		// self = vr_ffx_item2;
		G->self = G->vr_ffx_item2;
		// float oldLive = vr_spawn_live;
		oldLive = G->vr_spawn_live;
		// vr_spawn_live = 1;
		G->vr_spawn_live = 1.0f;
		// light_torch_small_walltorch();
		qc::light_torch_small_walltorch (game::self ());
		// vr_spawn_live = oldLive;
		G->vr_spawn_live = oldLive;
		// self = oldself;
		G->self = Ent (oldself_77520);
		// VR_Test_Check(vr_ffx_item2.model == "progs/vrtorch.mdl", sprintf("a wall torch made (%s)", vr_ffx_item2.model));
		t3 = QCPP_SEQ (E (G->vr_ffx_item2)->model, qstr::progs_vrtorch_mdl);
		bi::sprintf (qstr::a_wall_torch_made_s, E (G->vr_ffx_item2)->model.bits ());
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		// if(vr_ffx_item2.model != "progs/vrtorch.mdl")
		if (QI (QCPP_SNE (E (G->vr_ffx_item2)->model, qstr::progs_vrtorch_mdl)))
		{
			// VR_FFX_To(20, 0);
			qc::VR_FFX_To (20.0f, 0.0f);
			// return;
			return;
		}
		// VR_FFX_To(10, 10);
		qc::VR_FFX_To (10.0f, 10.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 10)
	if (G->vr_ffx_s == 10.0f)
	{
		// VR_FFX_LookAt(p, vr_ffx_item2);
		qc::VR_FFX_LookAt (p, G->vr_ffx_item2);
		// vr_ffx_item2.angles = '0 90 0'; // (on its side)
		G->vr_ffx_item2.set (&qfields::angles, glm::vec3 (0.0f, 90.0f, 0.0f));
		// VR_FFX_To(11, 2);
		qc::VR_FFX_To (11.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 11)
	if (G->vr_ffx_s == 11.0f)
	{
		// localcmd("vr_flat_fg_press\n");
		bi::localcmd (qstr::vr_flat_fg_press_nl);
		// VR_FFX_To(12, 0);
		qc::VR_FFX_To (12.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 12)
	if (G->vr_ffx_s == 12.0f)
	{
		// if(held == vr_ffx_item2 || vr_ffx_item2.carry_player == p)
		t3 = held == G->vr_ffx_item2.ofs ();
		if (!QI (t3))
		{
			t11 = E (G->vr_ffx_item2)->carry_player == p;
		}
		if (t3 || t11)
		{
			// VR_FFX_To(13, 72);
			qc::VR_FFX_To (13.0f, 72.0f);
		}
		else
		{
			heldUpToGrab (p, G->vr_ffx_item2);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 13)
	if (G->vr_ffx_s == 13.0f)
	{
		// vr_ffx_d0 = VR_FFX_TorchOff(vr_ffx_item2);
		G->vr_ffx_d0 = qc::VR_FFX_TorchOff (G->vr_ffx_item2);
		// dprint(sprintf("flatitems: torch in the off hand, upright off: %g deg off upright\n", vr_ffx_d0));
		bi::dprint (bi::sprintf (qstr::flatitems_torch_in_the_off_hand, G->vr_ffx_d0));
		// localcmd("vr_flat_fg_report\nscreenshot\nvr_flat_torch_upright 1\n");
		bi::localcmd (qstr::vr_flat_fg_report_nl_screenshot_2);
		// VR_FFX_To(14, 72);
		qc::VR_FFX_To (14.0f, 72.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 14)
	if (G->vr_ffx_s == 14.0f)
	{
		// float off = VR_FFX_TorchOff(vr_ffx_item2);
		off = qc::VR_FFX_TorchOff (G->vr_ffx_item2);
		// dprint(sprintf("flatitems: torch in the off hand, upright on: %g deg off upright\n", off));
		bi::dprint (bi::sprintf (qstr::flatitems_torch_in_the_off_hand_2, off));
		// VR_Test_Check(off < 15, sprintf("the torch in the off hand stands flame up: %g deg off upright (%g with vr_flat_torch_upright 0)", off, vr_ffx_d0));
		t3 = off < 15.0f;
		bi::sprintf (qstr::the_torch_in_the_off_hand, off, G->vr_ffx_d0);
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		// localcmd("vr_flat_fg_report\nscreenshot\n");
		bi::localcmd (qstr::vr_flat_fg_report_nl_screenshot);
		// VR_FFX_To(20, 4);
		qc::VR_FFX_To (20.0f, 4.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 20)
	if (G->vr_ffx_s == 20.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_ffx_on = 0;
		G->vr_ffx_on = 0.0f;
		// cvar_set("vr_flatitems_test", "0");
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		// return;
		return;
	}
	// };
}

// vr_flatitems_test.qc:843
void VR_FFX_Packs (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Packs);
	float t1 = F (77506); // (read before written on a path: the VM's slot)
	float k, sh, na, t0, t2;
	int oself, pk;
	glm::vec3 v0, v1;
	// if(vr_ffx_s == 0)
	if (G->vr_ffx_s == 0.0f)
	{
		// VR_FFX_MakeBare(p);
		qc::VR_FFX_MakeBare (p);
		// vr_ffx_item = VR_FFX_SpawnKind(19, p.origin + VR_FFX_Ahead(p) * 96);
		v0 = E (p)->origin;
		v1 = qc::VR_FFX_Ahead (p) * 96.0f;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (19.0f, v0 + v1);
		// VR_FFX_To(1, 0);
		qc::VR_FFX_To (1.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 1)
	if (G->vr_ffx_s == 1.0f)
	{
		// VR_FFX_LookAt(p, vr_ffx_item);
		qc::VR_FFX_LookAt (p, G->vr_ffx_item);
		// vr_ffx_shells0 = p.ammo_shells;
		G->vr_ffx_shells0 = E (p)->ammo_shells;
		// p.impulse = 46;
		p.set (&qfields::impulse, 46.0f);
		// VR_FFX_To(2, 0);
		qc::VR_FFX_To (2.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 2)
	if (G->vr_ffx_s == 2.0f)
	{
		// if(vr_ffx_item.model == string_null || VR_Carry_Held(p, cVR_OffHand) == vr_ffx_item || VR_Carry_Held(p, cVR_MainHand) == vr_ffx_item)
		t0 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (!QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
			t1 = I (OFS_RETURN) == G->vr_ffx_item.ofs ();
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->TRUE_).ofs ();
			t1 = I (OFS_RETURN) == G->vr_ffx_item.ofs ();
		}
		if (t0 || t1)
		{
			// VR_FFX_To(3, 2);
			qc::VR_FFX_To (3.0f, 2.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 3)
	if (G->vr_ffx_s == 3.0f)
	{
		// VR_Test_Check(vr_ffx_item.model == string_null && p.ammo_shells == min(vr_ffx_shells0 + 20, VR_MaxAmmo(p, AID_SHELLS)),
		t0 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (QI (t0))
		{
			t1 = E (p)->ammo_shells;
			t2 = G->vr_ffx_shells0 + 20.0f;
			F (OFS_RETURN) = qc::VR_MaxAmmo (p, G->TRUE_);
			t1 = t1 == qbi::min_ (t2, F (OFS_RETURN));
		}
		t0 = t0 && t1;
		// sprintf("E on a backpack: the force grab's catch takes it at once (shells %g to %g)", vr_ffx_shells0, p.ammo_shells));
		bi::sprintf (qstr::e_on_a_backpack_the_force, G->vr_ffx_shells0, E (p)->ammo_shells);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_Carry_Held(p, cVR_OffHand) == world && VR_Carry_Held(p, cVR_MainHand) == world, "... and nothing is left in a hand");
		I (OFS_RETURN) = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
		t0 = I (OFS_RETURN) == G->world.ofs ();
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->TRUE_).ofs ();
			t1 = I (OFS_RETURN) == G->world.ofs ();
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::and_nothing_is_left_in_a);
		// entity oself = self;
		oself = G->self.ofs ();
		// for(float k = 0; k < 2; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 2.0f))
				break;
			// entity pk = spawn();
			pk = bi::spawn ().ofs ();
			// setorigin(pk, p.origin + VR_FFX_Ahead(p) * 64);
			v0 = E (p)->origin;
			v1 = qc::VR_FFX_Ahead (p) * 64.0f;
			bi::setorigin (Ent (pk), v0 + v1);
			// Backpack_Setup(pk, 0.75);
			qc::Backpack_Setup (Ent (pk), 0.75f);
			// if(k == 1) { pk.ammo_shells = -3; pk.ammo_nails = 5; }
			if (k == 1.0f)
			{
				Ent (pk).set (&qfields::ammo_shells, -3.0f);
				Ent (pk).set (&qfields::ammo_nails, 5.0f);
			}
			// float sh = p.ammo_shells, na = p.ammo_nails;
			sh = E (p)->ammo_shells;
			na = E (p)->ammo_nails;
			// other = p;
			G->other = p;
			// self = pk;
			G->self = Ent (pk);
			// BackpackTouch();
			qc::BackpackTouch ();
			// self = oself;
			G->self = Ent (oself);
			// if(k == 0)
			if (k == 0.0f)
			{
				// VR_Test_Check(vr_backpack_last_empty && pk.model == string_null && p.ammo_shells == sh && p.ammo_nails == na,
				t0 = G->vr_backpack_last_empty != 0.0f;
				if (QI (t0))
				{
					t0 = QCPP_SEQ (E (pk)->model, G->string_null);
				}
				t0 = G->vr_backpack_last_empty && t0;
				if (QI (t0))
				{
					t1 = E (p)->ammo_shells == sh;
				}
				t0 = (t0 && t1) && E (p)->ammo_nails == na;
				// pk.model == string_null, sh, p.ammo_shells));
				t1 = QCPP_SEQ (E (pk)->model, G->string_null);
				bi::sprintf (qstr::an_empty_backpack_taken_silently_silent, G->vr_backpack_last_empty, t1, sh, E (p)->ammo_shells);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// else
				// VR_Test_Check(!vr_backpack_last_empty && p.ammo_shells == sh && p.ammo_nails == min(na + 5, VR_MaxAmmo(p, AID_NAILS)),
			}
			else
			{
				t0 = !G->vr_backpack_last_empty;
				if (QI (t0))
				{
					t1 = E (p)->ammo_shells == sh;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (p)->ammo_nails;
					t2 = na + 5.0f;
					F (OFS_RETURN) = qc::VR_MaxAmmo (p, G->VR_ATT_DAGGER_);
					t1 = t1 == qbi::min_ (t2, F (OFS_RETURN));
				}
				t0 = t0 && t1;
				// p.ammo_shells, na, p.ammo_nails));
				bi::sprintf (qstr::a_backpack_of_3_shells_and, sh, E (p)->ammo_shells, na, E (p)->ammo_nails);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// }
			}
			k = k + 1.0f;
		}
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_ffx_on = 0;
		G->vr_ffx_on = 0.0f;
		// cvar_set("vr_flatitems_test", "0");
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		// return;
		return;
	}
	// };
}

// vr_flatitems_test.qc:931
Str VR_FFX_2HActionName (float xAction)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_2HActionName);
	int ternary;
	// return xAction == 0 ? "E" : "shove";
	if (xAction == 0.0f)
	{
		ternary = qstr::e.id ();
		return Str (ternary);
	}
	ternary = qstr::shove.id ();
	return Str (ternary);
}

// vr_flatitems_test.qc:936
Str VR_FFX_2HWeaponName (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_2HWeaponName);
	int ternary, ternary_77501;
	// return xWeapon == 2 ? "crowbar" : xWeapon ? "axe" : "launcher";
	if (xWeapon == 2.0f)
	{
		ternary = qstr::crowbar.id ();
		return Str (ternary);
	}
	if (xWeapon != 0.0f)
	{
		ternary_77501 = qstr::axe.id ();
	}
	else
	{
		ternary_77501 = qstr::launcher.id ();
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_flatitems_test.qc:941
void VR_FFX_TwoHandGrab (Ent p)
{
	QCPP_ENTERF (4469);
	float t1 = F (85864); // (read before written on a path: the VM's slot)
	float weapon, action, ternary_77508, gone, ternary_77511, most, ternary_77513, ternary_77514, need, took,
	    ternary_77517, turn, offFor, ternary_77520, t0;
	int wname, ternary, ternary_77507, oldself;
	glm::vec3 rel, v4, v7;
	// vector rel = VRGetEntHandPos(p, cVR_OffHand) - VRGetEntHandPos(p, cVR_MainHand);
	v4 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
	rel = v4 - ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f));
	// float weapon = vr_ffx_case - floor(vr_ffx_case / VR_FFX_2H_WEAPONS) * VR_FFX_2H_WEAPONS; // (0 the launcher, 1 the axe, 2 the crowbar)
	weapon = G->vr_ffx_case -
	         (qbi::floor (G->vr_ffx_case / G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// float action = floor(vr_ffx_case / VR_FFX_2H_WEAPONS);
	action = qbi::floor (G->vr_ffx_case / G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// string wname = sprintf("%s, %s", VR_FFX_2HWeaponName(weapon), VR_FFX_2HActionName(action));
	t0 = qc::VR_FFX_2HWeaponName (weapon).bits ();
	I (OFS_RETURN) = qc::VR_FFX_2HActionName (action).id ();
	wname = bi::sprintf (qstr::s_s, t0, F (OFS_RETURN)).id ();
	// if(vr_ffx_s == 0) // both hands emptied, the weapon in the main hand, the view level
	if (G->vr_ffx_s == 0.0f)
	{
		// VR_FFX_MakeBare(p);
		qc::VR_FFX_MakeBare (p);
		// p.ammo_rockets = 10; // (the quick grenade's)
		QSETF (p, fld::ammo_rockets, 326283, 10.0f);
		// localcmd("impulse 150\nimpulse 170\n");
		bi::localcmd (qstr::impulse_150_nl_impulse_170_nl);
		// localcmd(weapon == 2 ? "impulse 167\n" : weapon ? "impulse 152\n" : "impulse 160\n");
		if (weapon == 2.0f)
		{
			ternary = qstr::impulse_167_nl.id ();
		}
		else
		{
			if (weapon != 0.0f)
			{
				ternary_77507 = qstr::impulse_152_nl.id ();
			}
			else
			{
				ternary_77507 = qstr::impulse_160_nl.id ();
			}
			ternary = ternary_77507;
		}
		bi::localcmd (Str (ternary));
		// localcmd(sprintf("setpos %g %g %g 0 %g 0\n", p.origin_x, p.origin_y, p.origin_z, p.v_angle_y));
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_0_g, E (p)->origin.x, E (p)->origin.y, E (p)->origin.z, E (p)->v_angle.y));
		// vr_ffx_frames = 0;
		G->vr_ffx_frames = 0.0f;
		// if(weapon)
		if (weapon != 0.0f)
		{
			// localcmd("vr_2h_angle_threshold -1\n");
			bi::localcmd (qstr::vr_2h_angle_threshold_1_nl);
		}
		// VR_FFX_To(1, 10);
		qc::VR_FFX_To (1.0f, 10.0f);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_ffx_s == 1) // until the off hand holds its grip, then (the threshold back) a second to settle
	if (G->vr_ffx_s == 1.0f)
	{
		// if(weaponanygrip(p, cVR_OffHand) != 0)
		t0 = bi::weaponanygrip (p, G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			// if(weapon)
			if (weapon != 0.0f)
			{
				// localcmd("reset vr_2h_angle_threshold\n");
				bi::localcmd (qstr::reset_vr_2h_angle_threshold_nl);
			}
			// VR_FFX_To(2, weapon ? 4 : 72);
			if (weapon != 0.0f)
			{
				ternary_77508 = 4.0f;
			}
			else
			{
				ternary_77508 = 72.0f;
			}
			qc::VR_FFX_To (2.0f, ternary_77508);
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_ffx_s == 2) // the action
	if (G->vr_ffx_s == 2.0f)
	{
		// if(weaponanygrip(p, cVR_OffHand) == 0)
		t0 = bi::weaponanygrip (p, G->cVR_OffHand) == 0.0f;
		if (QI (t0))
		{
			// VR_Test_Check(FALSE, sprintf("%s: the off hand let go of the grip by itself before the action", wname));
			bi::sprintf (qstr::s_the_off_hand_let_go, wname);
			qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
			// VR_FFX_To(6, 0);
			qc::VR_FFX_To (6.0f, 0.0f);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// VR_Test_Check(TRUE, sprintf("%s: the off hand holds the two-handed grip (kind %g)", wname, weaponanygrip(p, cVR_OffHand)));
		bi::weaponanygrip (p, G->cVR_OffHand);
		bi::sprintf (qstr::s_the_off_hand_holds_the, wname, F (OFS_RETURN));
		qc::VR_Test_Check (G->TRUE_, Str (QI (F (OFS_RETURN))));
		// vr_ffx_rel = rel;
		G->vr_ffx_rel = rel;
		// vr_ffx_relPrev = rel;
		G->vr_ffx_relPrev = rel;
		// vr_ffx_gripGone = 0;
		G->vr_ffx_gripGone = 0.0f;
		// vr_ffx_stepMost = 0;
		G->vr_ffx_stepMost = 0.0f;
		// vr_ffx_frames = 0;
		G->vr_ffx_frames = 0.0f;
		// vr_ffx_flewAt = 0;
		G->vr_ffx_flewAt = 0.0f;
		// vr_ffx_shotsLeft = 0;
		G->vr_ffx_shotsLeft = 0.0f;
		// vr_ffx_actAt = time;
		G->vr_ffx_actAt = G->time;
		// if(action == 0)
		if (action == 0.0f)
		{
			// entity oldself = self;
			oldself = G->self.ofs ();
			// vr_ffx_item = spawn();
			G->vr_ffx_item = Ent (bi::spawn ().ofs ());
			// setorigin(vr_ffx_item, p.origin + VR_FFX_Ahead(p) * 64);
			v4 = E (p)->origin;
			v7 = qc::VR_FFX_Ahead (p) * 64.0f;
			bi::setorigin (G->vr_ffx_item, v4 + v7);
			// vr_ffx_item.model = "progs/vr_brick1.mdl";
			QSETI (G->vr_ffx_item, fld::model, 326384, qstr::progs_vr_brick1_mdl.id ());
			// self = vr_ffx_item;
			G->self = G->vr_ffx_item;
			// vr_debris_piece();
			qc::vr_debris_piece (game::self ());
			// self = oldself;
			G->self = Ent (oldself);
			// VR_FFX_LookAt(p, vr_ffx_item);
			qc::VR_FFX_LookAt (p, G->vr_ffx_item);
			// localcmd("vr_flat_fg_press\nscreenshot\n");
			bi::localcmd (qstr::vr_flat_fg_press_nl_screenshot);
			// vr_ffx_shotsLeft = 8;
			G->vr_ffx_shotsLeft = 8.0f;
			// else { localcmd("vr_flat_shove_now\n"); }
		}
		else
		{
			bi::localcmd (qstr::vr_flat_shove_now_nl);
			// localcmd("vr_flat_fg_report\n"); // (its drawn hand's most a frame from here: the next report's)
		}
		bi::localcmd (qstr::vr_flat_fg_report_nl);
		// VR_FFX_To(3, 0);
		qc::VR_FFX_To (3.0f, 0.0f);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_ffx_s == 3) // each frame: E until the brick flies, the others over the window
	if (G->vr_ffx_s == 3.0f)
	{
		// vr_ffx_frames = vr_ffx_frames + 1;
		G->vr_ffx_frames = G->vr_ffx_frames + 1.0f;
		// vr_ffx_stepMost = max(vr_ffx_stepMost, vlen(rel - vr_ffx_relPrev));
		G->vr_ffx_stepMost = qbi::max_ (G->vr_ffx_stepMost, qbi::vlen (rel - G->vr_ffx_relPrev));
		// vr_ffx_relPrev = rel;
		G->vr_ffx_relPrev = rel;
		// if(!vr_ffx_gripGone && weaponanygrip(p, cVR_OffHand) == 0)
		t0 = !G->vr_ffx_gripGone;
		if (QI (t0))
		{
			t1 = bi::weaponanygrip (p, G->cVR_OffHand) == 0.0f;
		}
		if (t0 && t1)
		{
			// vr_ffx_gripGone = time;
			G->vr_ffx_gripGone = G->time;
		}
		// if(vr_ffx_shotsLeft > 0 && vr_ffx_frames % 4 == 0)
		t0 = G->vr_ffx_shotsLeft > 0.0f;
		if (QI (t0))
		{
			t1 = qc::mod (G->vr_ffx_frames, 4.0f) == 0.0f;
		}
		if (t0 && t1)
		{
			// localcmd("screenshot\n");
			bi::localcmd (qstr::screenshot_nl);
			// vr_ffx_shotsLeft = vr_ffx_shotsLeft - 1;
			G->vr_ffx_shotsLeft = G->vr_ffx_shotsLeft - 1.0f;
		}
		// if(action == 0 && vr_ffx_item.fg_state == 1 && vr_ffx_item.fg_player == p)
		t0 = action == 0.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_ffx_item)->fg_state == 1.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->vr_ffx_item)->fg_player == p;
		}
		if (t0 && t1)
		{
			// vr_ffx_flewAt = time;
			G->vr_ffx_flewAt = G->time;
			// vr_ffx_flewHand = vr_ffx_item.fg_hand;
			G->vr_ffx_flewHand = E (G->vr_ffx_item)->fg_hand;
			// vr_ffx_offAtFlight = vlen(rel - vr_ffx_rel);
			G->vr_ffx_offAtFlight = qbi::vlen (rel - G->vr_ffx_rel);
			// VR_FFX_To(4, 0);
			qc::VR_FFX_To (4.0f, 0.0f);
		}
		else if (action == 0.0f)
		{
			heldUpToGrab (p, G->vr_ffx_item);
		}
		// if(action != 0 && vr_ffx_frames >= VR_FFX_2H_WINDOW)
		if ((action != 0.0f) && (G->vr_ffx_frames >= G->IID_LAVA_NAILS_))
		{
			// VR_FFX_To(4, 0);
			qc::VR_FFX_To (4.0f, 0.0f);
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_ffx_s == 4)
	if (G->vr_ffx_s == 4.0f)
	{
		// float gone = vr_ffx_gripGone ? vr_ffx_gripGone - vr_ffx_actAt : -1;
		if (G->vr_ffx_gripGone != 0.0f)
		{
			ternary_77511 = G->vr_ffx_gripGone - G->vr_ffx_actAt;
		}
		else
		{
			ternary_77511 = -1.0f;
		}
		gone = ternary_77511;
		// bprint(sprintf("flatfg2h: %s: grip let go %g s after it, the off hand at most %g units a frame", wname, gone, vr_ffx_stepMost));
		bi::bprint (bi::sprintf (qstr::flatfg2h_s_grip_let_go_g, wname, gone, G->vr_ffx_stepMost));
		// if(action == 0)
		if (action == 0.0f)
		{
			// bprint(sprintf(", the brick flew at %g s, the hand %g units off the grip then", vr_ffx_flewAt - vr_ffx_actAt, vr_ffx_offAtFlight));
			bi::bprint (
			    bi::sprintf (qstr::the_brick_flew_at_g_s, G->vr_ffx_flewAt - G->vr_ffx_actAt, G->vr_ffx_offAtFlight));
		}
		// bprint("\n");
		bi::bprint (qstr::nl);
		// localcmd("vr_flat_fg_report\n"); // (the drawn off hand's most a frame since the action: the script reads it)
		bi::localcmd (qstr::vr_flat_fg_report_nl);
		// if(!weapon)
		if (!QI (weapon))
		{
			// vr_ffx_gunStep[action] = vr_ffx_stepMost;
			qc::ArraySet_vr_ffx_gunStep (action, G->vr_ffx_stepMost);
		}
		// float most = weapon ? max(VR_FFX_STEP_MOST, vr_ffx_gunStep[action] + 1) : action == 0 ? VR_FFX_STEP_MOST : 1000;
		if (weapon != 0.0f)
		{
			t0 = (qc::ArrayGet_vr_ffx_gunStep (action), F (OFS_RETURN)) + 1.0f;
			t0 = qbi::max_ (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, t0);
			ternary_77513 = t0;
		}
		else
		{
			if (action == 0.0f)
			{
				ternary_77514 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			else
			{
				ternary_77514 = 1000.0f;
			}
			ternary_77513 = ternary_77514;
		}
		most = ternary_77513;
		// VR_Test_Check(vr_ffx_gripGone > 0, sprintf("%s: the off hand lets go of the grip (%g s)", wname, gone));
		t0 = G->vr_ffx_gripGone > 0.0f;
		bi::sprintf (qstr::s_the_off_hand_lets_go, wname, gone);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_ffx_stepMost <= most, sprintf("%s: ... eased off it, no jump (%g units a frame at most, %g allowed)", wname, vr_ffx_stepMost, most));
		t0 = G->vr_ffx_stepMost <= most;
		bi::sprintf (qstr::s_eased_off_it_no_jump, wname, G->vr_ffx_stepMost, most);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(action == 0)
		if (action == 0.0f)
		{
			// float need = cvar_hget(cvarh_vr_flat_fg_turn_time) + cvar_hget(cvarh_vr_flat_fg_detach_time);
			t0 = qbi::cvar_hget (G->cvarh_vr_flat_fg_turn_time);
			need = t0 + qbi::cvar_hget (G->cvarh_vr_flat_fg_detach_time);
			// float took = vr_ffx_flewAt - vr_ffx_actAt;
			took = G->vr_ffx_flewAt - G->vr_ffx_actAt;
			// VR_Test_Check(vr_ffx_flewHand == cVR_OffHand, sprintf("%s: the grab goes to the off hand (%g)", wname, vr_ffx_flewHand));
			t0 = G->vr_ffx_flewHand == G->cVR_OffHand;
			bi::sprintf (qstr::s_the_grab_goes_to_the, wname, G->vr_ffx_flewHand);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_ffx_gripGone > 0 && vr_ffx_gripGone < vr_ffx_flewAt,
			t0 = (G->vr_ffx_gripGone > 0.0f) && (G->vr_ffx_gripGone < G->vr_ffx_flewAt);
			// sprintf("%s: the grip let go before the grab starts (%g s before)", wname, vr_ffx_gripGone ? vr_ffx_flewAt - vr_ffx_gripGone : 0));
			if (G->vr_ffx_gripGone != 0.0f)
			{
				ternary_77517 = G->vr_ffx_flewAt - G->vr_ffx_gripGone;
			}
			else
			{
				ternary_77517 = 0.0f;
			}
			bi::sprintf (qstr::s_the_grip_let_go_before, wname, ternary_77517);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_ffx_offAtFlight > 8, sprintf("%s: ... and the hand off it when the brick flies (%g units)", wname, vr_ffx_offAtFlight));
			t0 = G->vr_ffx_offAtFlight > 8.0f;
			bi::sprintf (qstr::s_and_the_hand_off_it, wname, G->vr_ffx_offAtFlight);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(took >= need - 0.02, sprintf("%s: the brick flies after the palm's turn and the grip's detach (%g s, %g)", wname, took, need));
			t0 = took >= (need - 0.0199999996f);
			bi::sprintf (qstr::s_the_brick_flies_after_the, wname, took, need);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// float turn = cvar_hget(cvarh_vr_flat_fg_turn_time);
			turn = qbi::cvar_hget (G->cvarh_vr_flat_fg_turn_time);
			// float offFor = vr_ffx_gripGone ? vr_ffx_flewAt - vr_ffx_gripGone : -1;
			if (G->vr_ffx_gripGone != 0.0f)
			{
				ternary_77520 = G->vr_ffx_flewAt - G->vr_ffx_gripGone;
			}
			else
			{
				ternary_77520 = -1.0f;
			}
			offFor = ternary_77520;
			// VR_Test_Check(offFor >= turn - 0.02, sprintf("%s: the pull starts %g s after the hand left the grip (at least the turn, %g)", wname, offFor, turn));
			t0 = offFor >= (turn - 0.0199999996f);
			bi::sprintf (qstr::s_the_pull_starts_g_s, wname, offFor, turn);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// VR_FFX_To(5, 0);
		qc::VR_FFX_To (5.0f, 0.0f);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_ffx_s == 5) // the action finished (the brick caught and dropped, impulse 47), then a second to settle
	if (G->vr_ffx_s == 5.0f)
	{
		// if(action == 0)
		if (action == 0.0f)
		{
			// if(VR_Carry_Held(p, cVR_OffHand) != vr_ffx_item && VR_Carry_Held(p, cVR_MainHand) != vr_ffx_item)
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
			t0 = I (OFS_RETURN) != G->vr_ffx_item.ofs ();
			if (QI (t0))
			{
				I (OFS_RETURN) = qc::VR_Carry_Held (p, G->TRUE_).ofs ();
				t1 = I (OFS_RETURN) != G->vr_ffx_item.ofs ();
			}
			if (t0 && t1)
			{
				// return;
				QCPP_LEAVE ();
				return;
			}
			// localcmd("impulse 47\n");
			bi::localcmd (qstr::impulse_47_nl);
		}
		// VR_FFX_To(6, 72);
		qc::VR_FFX_To (6.0f, 72.0f);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_ffx_s == 6)
	if (G->vr_ffx_s == 6.0f)
	{
		// if(vr_ffx_case + 1 < VR_FFX_2H_ACTIONS * VR_FFX_2H_WEAPONS)
		if ((G->vr_ffx_case + 1.0f) < 6.0f)
		{
			// vr_ffx_case = vr_ffx_case + 1;
			G->vr_ffx_case = G->vr_ffx_case + 1.0f;
			// VR_FFX_To(0, 0);
			qc::VR_FFX_To (0.0f, 0.0f);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// localcmd("impulse 150\nimpulse 170\n");
		bi::localcmd (qstr::impulse_150_nl_impulse_170_nl);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_ffx_on = 0;
		G->vr_ffx_on = 0.0f;
		// cvar_set("vr_flatitems_test", "0");
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// };
	QCPP_LEAVE ();
	return;
}

// vr_flatitems_test.qc:1117
float VR_FFX_RouteHolds (float c, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_RouteHolds);
	float ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	// if(c == 0) return h == cVR_MainHand ? 1 : 2;
	if (c == 0.0f)
	{
		if (h == G->TRUE_)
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
		if (h == G->TRUE_)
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
	// if(c == 3) return 1;
	if (c == 3.0f)
	{
		return 1.0f;
	}
	// if(c == 4) return h == cVR_MainHand ? 2 : 0;
	if (c == 4.0f)
	{
		if (h == G->TRUE_)
		{
			ternary_77503 = 2.0f;
			return ternary_77503;
		}
		ternary_77503 = 0.0f;
		return ternary_77503;
	}
	// if(c == 5) return h == cVR_MainHand ? 1 : 0;
	if (c == 5.0f)
	{
		if (h == G->TRUE_)
		{
			ternary_77504 = 1.0f;
			return ternary_77504;
		}
		ternary_77504 = 0.0f;
		return ternary_77504;
	}
	// return h == cVR_MainHand ? 0 : 1;
	if (h == G->TRUE_)
	{
		ternary_77505 = 0.0f;
		return ternary_77505;
	}
	ternary_77505 = 1.0f;
	return ternary_77505;
}

// vr_flatitems_test.qc:1129
Str VR_FFX_HoldName (float x)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_HoldName);
	int ternary, ternary_77501;
	// return x == 0 ? "empty" : x == 1 ? "shotgun" : "brick";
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
		ternary_77501 = qstr::brick.id ();
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_flatitems_test.qc:1134
float VR_FFX_Bit (float bits, float b)
{
	const FnFrame frame (fnum::VR_FFX_Bit);
	float ternary;
	// return (bits & b) ? 1 : 0;
	if ((float)((int)bits & (int)b) != 0.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_flatitems_test.qc:1139
void VR_FFX_RouteSetup (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_RouteSetup);
	float h, hand, ternary, what, ternary_77505, ternary_77506, pHand, ternary_77508, t0;
	int oldself, b;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = p;
	G->self = p;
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
			ternary = G->cVR_OffHand;
		}
		else
		{
			ternary = G->TRUE_;
		}
		hand = ternary;
		// float what = VR_FFX_RouteHolds(vr_ffx_case, hand);
		what = qc::VR_FFX_RouteHolds (G->vr_ffx_case, hand);
		// VRGiveEntWeapon(p, hand, what == 1 ? WID_SHOTGUN : WID_FIST, 0, what == 1 ? WeaponIdToBaseClipSize(WID_SHOTGUN) : 0);
		if (what == 1.0f)
		{
			ternary_77505 = 4.0f;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		if (what == 1.0f)
		{
			t0 = qc::WeaponIdToBaseClipSize (4.0f);
			ternary_77506 = t0;
		}
		else
		{
			ternary_77506 = 0.0f;
		}
		qc::VRGiveEntWeapon (p, hand, ternary_77505, 0.0f, ternary_77506);
		// W_SetCurrentAmmoFor(hand);
		qc::W_SetCurrentAmmoFor (game::self (), hand);
		// }
		h = h + 1.0f;
	}
	// self = oldself;
	G->self = Ent (oldself);
	// p.ammo_shells = 50;
	p.set (&qfields::ammo_shells, 50.0f);
	// for(h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// float pHand = h == 0 ? cVR_OffHand : cVR_MainHand;
		if (h == 0.0f)
		{
			ternary_77508 = G->cVR_OffHand;
		}
		else
		{
			ternary_77508 = G->TRUE_;
		}
		pHand = ternary_77508;
		// if(VR_FFX_RouteHolds(vr_ffx_case, pHand) != 2)
		t0 = qc::VR_FFX_RouteHolds (G->vr_ffx_case, pHand) != 2.0f;
		if (QI (t0))
		{
			// continue;
			// entity b = spawn();
		}
		else
		{
			b = bi::spawn ().ofs ();
			// setorigin(b, VRGetEntHandPos(p, pHand));
			bi::setorigin (Ent (b),
			               (E (p)->handpos * float (pHand != G->cVR_OffHand)) +
			                   (E (p)->offhandpos * float (pHand == G->cVR_OffHand)));
			// b.model = "progs/vr_brick1.mdl";
			Ent (b).set (&qfields::model, qstr::progs_vr_brick1_mdl);
			// self = b;
			G->self = Ent (b);
			// vr_debris_piece();
			qc::vr_debris_piece (game::self ());
			// self = p;
			G->self = p;
			// VR_Carry_Start(p, pHand, b);
			qc::VR_Carry_Start (p, pHand, Ent (b));
			// self = oldself;
			G->self = Ent (oldself);
			// if(pHand == cVR_MainHand) vr_ffx_item = b; else vr_ffx_item2 = b;
			if (pHand == G->TRUE_)
			{
				G->vr_ffx_item = Ent (b);
			}
			else
			{
				G->vr_ffx_item2 = Ent (b);
				// }
			}
		}
		h = h + 1.0f;
	}
	// };
}

// vr_flatitems_test.qc:1172
void VR_FFX_RouteDrop (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_RouteDrop);
	float h, hand, ternary;
	int b, ternary_77504;
	bool t0;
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
			ternary = G->cVR_OffHand;
		}
		else
		{
			ternary = G->TRUE_;
		}
		hand = ternary;
		// entity b = hand == cVR_MainHand ? vr_ffx_item : vr_ffx_item2;
		if (hand == G->TRUE_)
		{
			ternary_77504 = G->vr_ffx_item.ofs ();
		}
		else
		{
			ternary_77504 = G->vr_ffx_item2.ofs ();
		}
		b = ternary_77504;
		// if(b == world)
		if (b == G->world.ofs ())
		{
			// continue;
			// if(VR_Carry_Held(p, hand) == b)
		}
		else
		{
			t0 = qc::VR_Carry_Held (p, hand).ofs () == b;
			if (t0)
			{
				// VR_Hand_Release(p, hand, "test");
				qc::VR_Hand_Release (p, hand, qstr::test);
				// VR_Carry_Loose(b);
				qc::VR_Carry_Loose (Ent (b));
			}
			// remove(b);
			bi::remove (Ent (b));
			// }
		}
		h = h + 1.0f;
	}
	// vr_ffx_item = world;
	G->vr_ffx_item = G->world;
	// vr_ffx_item2 = world;
	G->vr_ffx_item2 = G->world;
	// };
}

// vr_flatitems_test.qc:1195
void VR_FFX_RouteCheck (Ent, float rmb, float bits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_RouteCheck);
	float m, o, aims, wantMain, ternary_77508, wantOff, gotMain, ternary_77512, gotOff, ternary_77514, h, hand,
	    ternary_77520, acts, ternary_77522, what2, ternary_77524, punched, ternary_77526, want, t0, t1, t2;
	int what, ternary, ternary_77510, ternary_77515, ternary_77516, ternary_77517, ternary_77528, ternary_77529;
	// float m = VR_FFX_RouteHolds(vr_ffx_case, cVR_MainHand);
	m = qc::VR_FFX_RouteHolds (G->vr_ffx_case, G->TRUE_);
	// float o = VR_FFX_RouteHolds(vr_ffx_case, cVR_OffHand);
	o = qc::VR_FFX_RouteHolds (G->vr_ffx_case, G->cVR_OffHand);
	// string what = sprintf("%s right, %s left, %s", VR_FFX_HoldName(m), VR_FFX_HoldName(o), rmb ? "RMB" : "LMB");
	t0 = qc::VR_FFX_HoldName (m).bits ();
	I (OFS_RETURN) = qc::VR_FFX_HoldName (o).id ();
	t2 = F (OFS_RETURN);
	if (rmb != 0.0f)
	{
		ternary = qstr::rmb.id ();
	}
	else
	{
		ternary = qstr::lmb.id ();
	}
	what = bi::sprintf (qstr::s_right_s_left_s, t0, t2, ternary).id ();
	// float aims = (m == 1 && o == 0) || (m == 0 && o == 1);
	t1 = o == 0.0f;
	aims = ((m == 1.0f) && t1) || ((m == 0.0f) && (o == 1.0f));
	// float wantMain = rmb ? FALSE : !(aims && o == 1);
	if (rmb != 0.0f)
	{
		ternary_77508 = G->cVR_OffHand;
	}
	else
	{
		ternary_77508 = !(aims && (o == 1.0f));
	}
	wantMain = ternary_77508;
	// float wantOff = rmb ? !aims : aims && o == 1;
	if (rmb != 0.0f)
	{
		ternary_77510 = QI (!aims);
	}
	else
	{
		ternary_77510 = QI (aims && (o == 1.0f));
	}
	wantOff = QF (ternary_77510);
	// float gotMain = VR_FFX_Bit(bits, rmb ? 4 : 1);
	if (rmb != 0.0f)
	{
		ternary_77512 = 4.0f;
	}
	else
	{
		ternary_77512 = 1.0f;
	}
	gotMain = qc::VR_FFX_Bit (bits, ternary_77512);
	// float gotOff = VR_FFX_Bit(bits, rmb ? 8 : 2);
	if (rmb != 0.0f)
	{
		ternary_77514 = 8.0f;
	}
	else
	{
		ternary_77514 = 2.0f;
	}
	gotOff = qc::VR_FFX_Bit (bits, ternary_77514);
	// VR_Test_Check(gotMain == wantMain && gotOff == wantOff, sprintf("%s: acts with the %s (routing main %g off %g, bits %g)",
	t0 = (gotMain == wantMain) && (gotOff == wantOff);
	// what, wantMain ? "right hand" : wantOff ? "left hand" : "neither hand", gotMain, gotOff, bits));
	if (wantMain != 0.0f)
	{
		ternary_77515 = qstr::right_hand.id ();
	}
	else
	{
		if (wantOff != 0.0f)
		{
			ternary_77516 = qstr::left_hand.id ();
		}
		else
		{
			ternary_77516 = qstr::neither_hand.id ();
		}
		ternary_77515 = ternary_77516;
	}
	bi::sprintf (qstr::s_acts_with_the_s_routing, what, ternary_77515, gotMain, gotOff, bits);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_ffx_b0 == wantMain && vr_ffx_b3 == wantOff, sprintf("%s: the server's triggers main %g off %g", what,
	t1 = G->vr_ffx_b3 == wantOff;
	t0 = (G->vr_ffx_b0 == wantMain) && t1;
	// vr_ffx_b0, vr_ffx_b3));
	bi::sprintf (qstr::s_the_server_s_triggers_main, what, G->vr_ffx_b0, G->vr_ffx_b3);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(rmb)
	if (rmb != 0.0f)
	{
		// VR_Test_Check(VR_FFX_Bit(bits, 16) == aims && VR_FFX_Bit(bits, 32) == aims,
		t0 = qc::VR_FFX_Bit (bits, 16.0f) == aims && qc::VR_FFX_Bit (bits, 32.0f) == aims;
		// sprintf("%s: the ironsight %s (aims %g, up %g)", what, aims ? "comes up" : "stays down", VR_FFX_Bit(bits, 16),
		if (aims != 0.0f)
		{
			ternary_77517 = qstr::comes_up.id ();
		}
		else
		{
			ternary_77517 = qstr::stays_down.id ();
		}
		// VR_FFX_Bit(bits, 32)));
		t1 = qc::VR_FFX_Bit (bits, 16.0f);
		F (OFS_RETURN) = qc::VR_FFX_Bit (bits, 32.0f);
		bi::sprintf (qstr::s_the_ironsight_s_aims_g, what, ternary_77517, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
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
			ternary_77520 = G->cVR_OffHand;
		}
		else
		{
			ternary_77520 = G->TRUE_;
		}
		hand = ternary_77520;
		// float acts = hand == cVR_MainHand ? wantMain : wantOff;
		if (hand == G->TRUE_)
		{
			ternary_77522 = wantMain;
		}
		else
		{
			ternary_77522 = wantOff;
		}
		acts = ternary_77522;
		// float what2 = hand == cVR_MainHand ? m : o;
		if (hand == G->TRUE_)
		{
			ternary_77524 = m;
		}
		else
		{
			ternary_77524 = o;
		}
		what2 = ternary_77524;
		// float punched = VR_FFX_Bit(bits, hand == cVR_MainHand ? 64 : 128);
		if (hand == G->TRUE_)
		{
			ternary_77526 = 64.0f;
		}
		else
		{
			ternary_77526 = 128.0f;
		}
		punched = qc::VR_FFX_Bit (bits, ternary_77526);
		// float want = acts && what2 != 1;
		want = acts && (what2 != 1.0f);
		// VR_Test_Check(punched == want, sprintf("%s: the %s hand (%s) %s (punched %g)", what, hand == cVR_MainHand ? "right" : "left",
		t0 = punched == want;
		if (hand == G->TRUE_)
		{
			ternary_77528 = qstr::right.id ();
		}
		else
		{
			ternary_77528 = qstr::left.id ();
			// VR_FFX_HoldName(what2), want ? "strikes" : "does not strike", punched));
		}
		I (OFS_RETURN) = qc::VR_FFX_HoldName (what2).id ();
		t2 = F (OFS_RETURN);
		if (want != 0.0f)
		{
			ternary_77529 = qstr::strikes.id ();
		}
		else
		{
			ternary_77529 = qstr::does_not_strike.id ();
		}
		bi::sprintf (qstr::s_the_s_hand_s_s, what, ternary_77528, t2, ternary_77529, punched);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		h = h + 1.0f;
	}
	// };
}

// vr_flatitems_test.qc:1230
void VR_FFX_Route (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Route);
	float bits, ternary_77502, ternary_77503, ternary_77504, ternary_77506, t0, t4;
	int ternary, ternary_77505, t5;
	// if(vr_ffx_s == 0)
	if (G->vr_ffx_s == 0.0f)
	{
		// if(vr_ffx_case >= VR_FFX_ROUTE_CASES)
		if (G->vr_ffx_case >= G->AID_PLASMA_)
		{
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_ffx_on = 0;
			G->vr_ffx_on = 0.0f;
			// cvar_set("vr_flatitems_test", "0");
			bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
			// return;
			return;
		}
		// VR_FFX_RouteSetup(p);
		qc::VR_FFX_RouteSetup (p);
		// VR_FFX_To(1, 36); // (half a second: the hands' stats, the props drawn in them)
		qc::VR_FFX_To (1.0f, 36.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 1 || vr_ffx_s == 5) // the probe's punch counts from here; then the button down
	if ((G->vr_ffx_s == 1.0f) || (G->vr_ffx_s == 5.0f))
	{
		// localcmd(vr_ffx_s == 1 ? "vr_flat_route_probe start\n+offhandattack\n" : "vr_flat_route_probe start\n+attack\n");
		if (G->vr_ffx_s == 1.0f)
		{
			ternary = qstr::vr_flat_route_probe_start_nl.id ();
		}
		else
		{
			ternary = qstr::vr_flat_route_probe_start_nl_2.id ();
		}
		bi::localcmd (Str (ternary));
		// VR_FFX_To(vr_ffx_s + 1, 4);
		qc::VR_FFX_To (G->vr_ffx_s + 1.0f, 4.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 2 || vr_ffx_s == 6) // the server's triggers; then (RMB) the ironsight's travel
	if ((G->vr_ffx_s == 2.0f) || (G->vr_ffx_s == 6.0f))
	{
		// vr_ffx_b0 = VRGetEntFireButtonPressed(p, cVR_MainHand) ? 1 : 0;
		t0 = E (p)->button0;
		if ((t0 + (E (p)->button3 * 0.0f)) != 0.0f)
		{
			ternary_77502 = 1.0f;
		}
		else
		{
			ternary_77502 = 0.0f;
		}
		G->vr_ffx_b0 = ternary_77502;
		// vr_ffx_b3 = VRGetEntFireButtonPressed(p, cVR_OffHand) ? 1 : 0;
		t4 = E (p)->button3;
		if (((E (p)->button0 * 0.0f) + t4) != 0.0f)
		{
			ternary_77503 = 1.0f;
		}
		else
		{
			ternary_77503 = 0.0f;
		}
		G->vr_ffx_b3 = ternary_77503;
		// VR_FFX_To(vr_ffx_s + 1, vr_ffx_s == 2 ? 20 : 0);
		t5 = QI (G->vr_ffx_s + 1.0f);
		if (G->vr_ffx_s == 2.0f)
		{
			ternary_77504 = 20.0f;
		}
		else
		{
			ternary_77504 = 0.0f;
		}
		qc::VR_FFX_To (QF (t5), ternary_77504);
		// return;
		return;
	}
	// if(vr_ffx_s == 3 || vr_ffx_s == 7) // the probe, read the frame after it ran
	if ((G->vr_ffx_s == 3.0f) || (G->vr_ffx_s == 7.0f))
	{
		// localcmd("vr_flat_route_probe\n");
		bi::localcmd (qstr::vr_flat_route_probe_nl);
		// VR_FFX_To(vr_ffx_s + 1, 2);
		qc::VR_FFX_To (G->vr_ffx_s + 1.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 4 || vr_ffx_s == 8)
	if ((G->vr_ffx_s == 4.0f) || (G->vr_ffx_s == 8.0f))
	{
		// bits = cvar_hget(cvarh_vr_flat_route_seen);
		bits = qbi::cvar_hget (G->cvarh_vr_flat_route_seen);
		// localcmd(vr_ffx_s == 4 ? "-offhandattack\n" : "-attack\n");
		if (G->vr_ffx_s == 4.0f)
		{
			ternary_77505 = qstr::offhandattack_nl_2.id ();
		}
		else
		{
			ternary_77505 = qstr::attack_nl.id ();
		}
		bi::localcmd (Str (ternary_77505));
		// VR_FFX_RouteCheck(p, vr_ffx_s == 4, bits);
		qc::VR_FFX_RouteCheck (p, float (G->vr_ffx_s == 4.0f), bits);
		// VR_FFX_To(vr_ffx_s == 4 ? 5 : 9, 108);
		if (G->vr_ffx_s == 4.0f)
		{
			ternary_77506 = 5.0f;
		}
		else
		{
			ternary_77506 = 9.0f;
		}
		qc::VR_FFX_To (ternary_77506, 108.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 9)
	if (G->vr_ffx_s == 9.0f)
	{
		// VR_FFX_RouteDrop(p);
		qc::VR_FFX_RouteDrop (p);
		// vr_ffx_case = vr_ffx_case + 1;
		G->vr_ffx_case = G->vr_ffx_case + 1.0f;
		// VR_FFX_To(0, 4);
		qc::VR_FFX_To (0.0f, 4.0f);
		// return;
		return;
	}
	// };
}

// vr_flatitems_test.qc:1294
void VR_FFX_Grenade (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Grenade);
	float want, ternary_77507, t0;
	int t1 = I (85921); // (read before written on a path: the VM's slot)
	int g_, what, ternary;
	glm::vec3 at, v0;
	// entity g = vr_ffx_gren;
	g_ = G->vr_ffx_gren.ofs ();
	// string what = vr_ffx_case == 0 ? "the dud" : "the ogre's live grenade";
	if (G->vr_ffx_case == 0.0f)
	{
		ternary = qstr::the_dud.id ();
	}
	else
	{
		ternary = qstr::the_ogre_s_live_grenade.id ();
	}
	what = ternary;
	// if(vr_ffx_s == 0)
	if (G->vr_ffx_s == 0.0f)
	{
		// if(vr_ffx_case >= VR_FFX_GREN_CASES)
		if (G->vr_ffx_case >= G->VR_ATT_DAGGER_)
		{
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_ffx_on = 0;
			G->vr_ffx_on = 0.0f;
			// cvar_set("vr_flatitems_test", "0");
			bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
			// return;
			return;
		}
		// localcmd("impulse 154\n"); // (the shotgun in the main hand: the off hand catches)
		bi::localcmd (qstr::impulse_154_nl);
		// localcmd(sprintf("setpos %g %g %g 35 %g 0\n", p.origin_x, p.origin_y, p.origin_z, p.v_angle_y));
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_35_g, E (p)->origin.x, E (p)->origin.y, E (p)->origin.z, E (p)->v_angle.y));
		// VR_FFX_To(1, 36);
		qc::VR_FFX_To (1.0f, 36.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 1) // the grenade on the floor where he looks
	if (G->vr_ffx_s == 1.0f)
	{
		// makeforward(p.v_angle);
		bi::makeforward (E (p)->v_angle);
		// traceline(VRGetHeadPos(p), VRGetHeadPos(p) + v_forward * 200, TRUE, p);
		QSETV (OFS_RETURN, qc::VRGetHeadPos (p));
		v0 = QV (OFS_RETURN);
		QSETV (OFS_RETURN, qc::VRGetHeadPos (p));
		bi::traceline (v0, QV (OFS_RETURN) + (G->v_forward * 200.0f), G->TRUE_, p);
		// vector at = trace_endpos - v_forward * 2 + '0 0 2';
		at = (G->trace_endpos - (G->v_forward * 2.0f)) + glm::vec3 (0.0f, 0.0f, 2.0f);
		// if(vr_ffx_case == 0)
		if (G->vr_ffx_case == 0.0f)
		{
			// g = VR_HandGrenade_Make(world, WID_GRENADE_LAUNCHER, AID_ROCKETS, at, '0 0 0');
			g_ = qc::VR_HandGrenade_Make (G->world, 8.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, at, glm::vec3 (0.0f, 0.0f, 0.0f))
			         .ofs ();
			// else
			// g = spawn();
		}
		else
		{
			g_ = bi::spawn ().ofs ();
			// g.classname = "grenade";
			Ent (g_).set (&qfields::classname, qstr::grenade);
			// g.movetype = MOVETYPE_BOUNCE;
			Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
			// g.solid = SOLID_BBOX;
			Ent (g_).set (&qfields::solid, G->VR_ATT_DAGGER_);
			// g.touch = OgreGrenadeTouch;
			Ent (g_).set (&qfields::touch, G->OgreGrenadeTouch);
			// g.nextthink = time + 6;
			Ent (g_).set (&qfields::nextthink, G->time + 6.0f);
			// g.think = OgreGrenadeExplode;
			Ent (g_).set (&qfields::think, G->OgreGrenadeExplode);
			// setmodel(g, "progs/grenade.mdl");
			bi::setmodel (Ent (g_), qstr::progs_grenade_mdl);
			// setsize(g, '0 0 0', '0 0 0');
			bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
			// setorigin(g, at);
			bi::setorigin (Ent (g_), at);
			// VR_Grenade_Make(g, OgreGrenadeExplode, 6, FALSE);
			qc::VR_Grenade_Make (Ent (g_), G->OgreGrenadeExplode, 6.0f, G->cVR_OffHand);
			// vr_ffx_gren = g;
		}
		G->vr_ffx_gren = Ent (g_);
		// VR_FFX_To(2, 2);
		qc::VR_FFX_To (2.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 2)
	if (G->vr_ffx_s == 2.0f)
	{
		// VR_Test_Check(g.vr_grenade, sprintf("%s is a catchable grenade (armed %g)", what, VR_HandGrenade_Armed(g)));
		F (OFS_RETURN) = qc::VR_HandGrenade_Armed (Ent (g_));
		bi::sprintf (qstr::s_is_a_catchable_grenade_armed, what, F (OFS_RETURN));
		qc::VR_Test_Check (E (g_)->vr_grenade, Str (QI (F (OFS_RETURN))));
		// localcmd("vr_flat_fg_press\n");
		bi::localcmd (qstr::vr_flat_fg_press_nl);
		// VR_FFX_To(3, 0);
		qc::VR_FFX_To (3.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 3) // caught
	if (G->vr_ffx_s == 3.0f)
	{
		// if(VR_Carry_Held(p, cVR_OffHand) == g)
		t0 = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs () == g_;
		if (QI (t0))
		{
			// VR_FFX_To(4, 2); // (the quick grenade's frame, and its stat)
			qc::VR_FFX_To (4.0f, 2.0f);
		}
		// return;
		return;
	}
	// float want = vr_ffx_case == 0 ? VR_FLATGREN_HELD : VR_FLATGREN_ARMED;
	if (G->vr_ffx_case == 0.0f)
	{
		ternary_77507 = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary_77507 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	want = ternary_77507;
	// if(vr_ffx_s == 4)
	if (G->vr_ffx_s == 4.0f)
	{
		// VR_Test_Check(p.vr_flatgren_phase == want && p.vr_flatgren_hand == cVR_OffHand && p.vr_flatgren_ent == g,
		t0 = E (p)->vr_flatgren_phase == want;
		if (QI (t0))
		{
			t1 = QI (E (p)->vr_flatgren_hand == G->cVR_OffHand);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (p)->vr_flatgren_ent.ofs () == g_);
		}
		t0 = t0 && QF (t1);
		// p.vr_flatgren_phase, want, p.vr_flatgren_hand));
		bi::sprintf (qstr::s_force_grabbed_the_off_hand, what, E (p)->vr_flatgren_phase, want, E (p)->vr_flatgren_hand);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(p.vr_flatgren == p.vr_flatgren_phase, sprintf("... its stat %g (the off hand's)", p.vr_flatgren));
		t0 = E (p)->vr_flatgren == E (p)->vr_flatgren_phase;
		bi::sprintf (qstr::its_stat_g_the_off_hand, E (p)->vr_flatgren);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_ffx_case == 0)
		if (G->vr_ffx_case == 0.0f)
		{
			// localcmd("+offhandattack\n");
			bi::localcmd (qstr::offhandattack_nl);
			// VR_FFX_To(5, 3);
			qc::VR_FFX_To (5.0f, 3.0f);
			// return;
			return;
		}
		// VR_FFX_To(7, 0);
		qc::VR_FFX_To (7.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 5)
	if (G->vr_ffx_s == 5.0f)
	{
		// localcmd("-offhandattack\n");
		bi::localcmd (qstr::offhandattack_nl_2);
		// VR_FFX_To(6, 3);
		qc::VR_FFX_To (6.0f, 3.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 6)
	if (G->vr_ffx_s == 6.0f)
	{
		// VR_Test_Check(VR_HandGrenade_Armed(g) && p.vr_flatgren_phase == VR_FLATGREN_ARMED,
		t0 = qc::VR_HandGrenade_Armed (Ent (g_));
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (E (p)->vr_flatgren_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		t0 = t0 && QF (t1);
		// sprintf("%s: RMB armed it (armed %g, state %g)", what, VR_HandGrenade_Armed(g), p.vr_flatgren_phase));
		F (OFS_RETURN) = qc::VR_HandGrenade_Armed (Ent (g_));
		bi::sprintf (qstr::s_rmb_armed_it_armed_g, what, F (OFS_RETURN), E (p)->vr_flatgren_phase);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_FFX_To(7, 0);
		qc::VR_FFX_To (7.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 7)
	if (G->vr_ffx_s == 7.0f)
	{
		// localcmd("+offhandattack\n");
		bi::localcmd (qstr::offhandattack_nl);
		// VR_FFX_To(8, 30);
		qc::VR_FFX_To (8.0f, 30.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 8)
	if (G->vr_ffx_s == 8.0f)
	{
		// VR_Test_Check(p.vr_flatgren_phase == VR_FLATGREN_WIND, sprintf("%s: RMB held winds up the throw (state %g)", what,
		t0 = E (p)->vr_flatgren_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// p.vr_flatgren_phase));
		bi::sprintf (qstr::s_rmb_held_winds_up_the, what, E (p)->vr_flatgren_phase);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_ffx_thrown = vr_flatgren_thrown;
		G->vr_ffx_thrown = G->vr_flatgren_thrown;
		// localcmd("-offhandattack\n");
		bi::localcmd (qstr::offhandattack_nl_2);
		// VR_FFX_To(9, 0);
		qc::VR_FFX_To (9.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 9) // thrown
	if (G->vr_ffx_s == 9.0f)
	{
		// if(vr_flatgren_thrown > vr_ffx_thrown)
		if (G->vr_flatgren_thrown > G->vr_ffx_thrown)
		{
			// VR_Test_Check(vr_flatgren_last == g && VR_Carry_Held(p, cVR_OffHand) != g,
			t0 = G->vr_flatgren_last.ofs () == g_;
			if (QI (t0))
			{
				t1 = QI (qc::VR_Carry_Held (p, G->cVR_OffHand).ofs () != g_);
			}
			t0 = t0 && QF (t1);
			// sprintf("%s: let go, thrown (%.0f u/s)", what, vr_flatgren_lastspeed));
			bi::sprintf (qstr::s_let_go_thrown_0f_u, what, G->vr_flatgren_lastspeed);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// vr_ffx_case = vr_ffx_case + 1;
			G->vr_ffx_case = G->vr_ffx_case + 1.0f;
			// VR_FFX_To(0, 108); // (it goes off away from him; the hand back)
			qc::VR_FFX_To (0.0f, 108.0f);
		}
		// return;
		return;
	}
	// };
}

// vr_flatitems_test.qc:1431
void VR_FFX_GuideGrenade (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideGrenade);
	int g_;
	glm::vec3 palmDir, palm, v4;
	// vector palmDir = VR_Grenade_PalmDir(p, cVR_OffHand);
	palmDir = qc::VR_Grenade_PalmDir (p, G->cVR_OffHand);
	// vector palm = VRGetEntHandPos(p, cVR_OffHand) + palmDir * VR_GREN_PALM;
	v4 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
	palm = v4 + (palmDir * G->VR_MELEE_GUN_LAND_);
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// g.classname = "grenade";
	Ent (g_).set (&qfields::classname, qstr::grenade);
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// g.solid = SOLID_BBOX;
	Ent (g_).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// g.touch = OgreGrenadeTouch;
	Ent (g_).set (&qfields::touch, G->OgreGrenadeTouch);
	// g.nextthink = time + 6;
	Ent (g_).set (&qfields::nextthink, G->time + 6.0f);
	// g.think = OgreGrenadeExplode;
	Ent (g_).set (&qfields::think, G->OgreGrenadeExplode);
	// setmodel(g, "progs/grenade.mdl");
	bi::setmodel (Ent (g_), qstr::progs_grenade_mdl);
	// setsize(g, '0 0 0', '0 0 0');
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(g, palm + palmDir * 3);
	bi::setorigin (Ent (g_), palm + (palmDir * 3.0f));
	// VR_Grenade_Make(g, OgreGrenadeExplode, 6, FALSE);
	qc::VR_Grenade_Make (Ent (g_), G->OgreGrenadeExplode, 6.0f, G->cVR_OffHand);
	// g.vr_gren_made = time - 1;
	Ent (g_).set (&qfields::vr_gren_made, G->time - 1.0f);
	// g.vr_rigid = 0; // (not the physics' body: it stays where it is put, its velocity kept)
	Ent (g_).set (&qfields::vr_rigid, 0.0f);
	// g.movetype = MOVETYPE_NONE; // (its solid kept: the palm's sweep finds it, findradius)
	Ent (g_).set (&qfields::movetype, 0.0f);
	// g.touch = SUB_Null; // (inside his box by a hand at rest: no hit on him; the palm's sweep alone, VR_Grenade_CatchCheck)
	Ent (g_).set (&qfields::touch, G->SUB_Null);
	// g.velocity = palmDir * -300;
	Ent (g_).set (&qfields::velocity, palmDir * -300.0f);
	// vr_ffx_guideGren = g;
	G->vr_ffx_guideGren = Ent (g_);
	// };
}

// vr_flatitems_test.qc:1456
float VR_FFX_GuideMet (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideMet);
	float t2 = F (85931); // (read before written on a path: the VM's slot)
	float t0;
	int t1 = I (77502); // (read before written on a path: the VM's slot)
	int g_;
	// entity g = vr_ffx_guideGren;
	g_ = G->vr_ffx_guideGren.ofs ();
	// return g != world && (g.vr_gren_trap == p || VR_Carry_Held(p, cVR_OffHand) == g);
	t0 = g_ != G->world.ofs ();
	if (QI (t0))
	{
		t1 = QI (E (g_)->vr_gren_trap == p);
		if (!t1)
		{
			t2 = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs () == g_;
		}
		t1 = QI (QF (t1) || t2);
	}
	return t0 && QF (t1);
}

// vr_flatitems_test.qc:1463
void VR_FFX_GuideTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideTouch);
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// vr_ffx_guideHit = TRUE;
	G->vr_ffx_guideHit = G->TRUE_;
	// if(vr_ffx_guideGren == self)
	if (G->vr_ffx_guideGren == self)
	{
		// vr_ffx_guideGren = world;
		G->vr_ffx_guideGren = G->world;
	}
	// remove(self);
	bi::remove (self);
	// };
}

// vr_flatitems_test.qc:1479
void VR_FFX_GuideThrowAt (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideThrowAt);
	float flight;
	int g_, t0;
	glm::vec3 head, from, v0;
	// vector head = VRGetHeadPos(p);
	head = qc::VRGetHeadPos (p);
	// makevectors(p.v_angle);
	bi::makevectors (E (p)->v_angle);
	// vector from = head + v_forward * 90;
	from = head + (G->v_forward * 90.0f);
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// g.classname = "grenade";
	Ent (g_).set (&qfields::classname, qstr::grenade);
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// g.solid = SOLID_BBOX;
	Ent (g_).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// g.nextthink = time + 6;
	Ent (g_).set (&qfields::nextthink, G->time + 6.0f);
	// g.think = OgreGrenadeExplode;
	Ent (g_).set (&qfields::think, G->OgreGrenadeExplode);
	// setmodel(g, "progs/grenade.mdl");
	bi::setmodel (Ent (g_), qstr::progs_grenade_mdl);
	// setsize(g, '0 0 0', '0 0 0');
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(g, from);
	bi::setorigin (Ent (g_), from);
	// VR_Grenade_Make(g, OgreGrenadeExplode, 6, FALSE);
	qc::VR_Grenade_Make (Ent (g_), G->OgreGrenadeExplode, 6.0f, G->cVR_OffHand);
	// g.vr_gren_made = time - 1; // (old enough to catch)
	Ent (g_).set (&qfields::vr_gren_made, G->time - 1.0f);
	// g.vr_rigid = 0;
	Ent (g_).set (&qfields::vr_rigid, 0.0f);
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// g.touch = VR_FFX_GuideTouch;
	Ent (g_).set (&qfields::touch, G->VR_FFX_GuideTouch);
	// float flight = 90 / 450;
	flight = 0.200000003f;
	// g.velocity = normalize(head - from) * 450 + '0 0 1' * (cvar_hget(cvarh_sv_gravity) * flight * 0.5);
	v0 = qbi::normalize (head - from) * 450.0f;
	t0 = QI (qbi::cvar_hget (G->cvarh_sv_gravity) * flight);
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (QF (t0) * 0.5f));
	Ent (g_).set (&qfields::velocity, v0);
	// vr_ffx_guideGren = g;
	G->vr_ffx_guideGren = Ent (g_);
	// vr_ffx_guideHit = FALSE;
	G->vr_ffx_guideHit = G->cVR_OffHand;
	// };
}

// vr_flatitems_test.qc:1505
void VR_FFX_GuideDrop (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideDrop);
	int g_;
	bool t0;
	// entity g = vr_ffx_guideGren;
	g_ = G->vr_ffx_guideGren.ofs ();
	// vr_ffx_guideGren = world;
	G->vr_ffx_guideGren = G->world;
	// if(g == world)
	if (g_ == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(VR_Carry_Held(p, cVR_OffHand) == g)
	t0 = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs () == g_;
	if (t0)
	{
		// entity oself = self;
		// self = p;
		const SelfScope selfScope (p);
		// VR_Carry_Release(cVR_OffHand, g);
		qc::VR_Carry_Release (G->cVR_OffHand, Ent (g_));
		// self = oself;
	}
	// remove(g);
	bi::remove (Ent (g_));
	// };
}

// vr_flatitems_test.qc:1523
void VR_FFX_GuideNext (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideNext);
	// VR_FFX_GuideDrop(p);
	qc::VR_FFX_GuideDrop (p);
	// vr_ffx_case = vr_ffx_case + 1;
	G->vr_ffx_case = G->vr_ffx_case + 1.0f;
	// VR_FFX_To(0, 10);
	qc::VR_FFX_To (0.0f, 10.0f);
	// };
}

// vr_flatitems_test.qc:1530
void VR_FFX_Guide (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Guide);
	float t1 = F (85921); // (read before written on a path: the VM's slot)
	float catches, guides, ternary_77509, ternary_77510, lead, met, took, held, caught, t0;
	int what, ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, tg;
	glm::vec3 v0;
	// string what = vr_ffx_case == 0 ? "the quick grenade wound up by B" : (vr_ffx_case == 1 ? "the axe wound up by B" :
	if (G->vr_ffx_case == 0.0f)
	{
		ternary = qstr::the_quick_grenade_wound_up_by.id ();
	}
	else
	{
		if (G->vr_ffx_case == 1.0f)
		{
			ternary_77502 = qstr::the_axe_wound_up_by_b.id ();
			// (vr_ffx_case == 2 ? "no B, then H" : (vr_ffx_case == 3 ? "H pressed too early" :
		}
		else
		{
			if (G->vr_ffx_case == 2.0f)
			{
				ternary_77503 = qstr::no_b_then_h.id ();
			}
			else
			{
				if (G->vr_ffx_case == 3.0f)
				{
					ternary_77504 = qstr::h_pressed_too_early.id ();
					// (vr_ffx_case == 4 ? "thrown at him, H as it nears" : "thrown at him, no H"))));
				}
				else
				{
					if (G->vr_ffx_case == 4.0f)
					{
						ternary_77505 = qstr::thrown_at_him_h_as_it.id ();
					}
					else
					{
						ternary_77505 = qstr::thrown_at_him_no_h.id ();
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	what = ternary;
	// if(vr_ffx_s == 0)
	if (G->vr_ffx_s == 0.0f)
	{
		// if(vr_ffx_case >= VR_FFX_GUIDE_CASES)
		if (G->vr_ffx_case >= G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_ffx_on = 0;
			G->vr_ffx_on = 0.0f;
			// cvar_set("vr_flatitems_test", "0");
			bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
			// return;
			return;
		}
		// localcmd(sprintf("setpos %g %g %g 0 %g 0\n", p.origin_x, p.origin_y, p.origin_z, p.v_angle_y));
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_0_g, E (p)->origin.x, E (p)->origin.y, E (p)->origin.z, E (p)->v_angle.y));
		// vr_ffx_guideCount = vr_flatcatch_count;
		G->vr_ffx_guideCount = G->vr_flatcatch_count;
		// if(vr_ffx_case >= 1)
		if (G->vr_ffx_case >= 1.0f)
		{
			// localcmd("impulse 152\n"); // (the axe in the main hand)
			bi::localcmd (qstr::impulse_152_nl);
			// VR_FFX_To(2, 40);
			qc::VR_FFX_To (2.0f, 40.0f);
			// return;
			return;
		}
		// localcmd("give r 10\nvr_mock_key g down\n");
		bi::localcmd (qstr::give_r_10_nl_vr_mock);
		// VR_FFX_To(1, 2);
		qc::VR_FFX_To (1.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 1)
	if (G->vr_ffx_s == 1.0f)
	{
		// localcmd("vr_mock_key g up\n");
		bi::localcmd (qstr::vr_mock_key_g_up_nl);
		// if(p.vr_flatgren_phase == VR_FLATGREN_HELD)
		if (E (p)->vr_flatgren_phase == G->VR_ATT_DAGGER_)
		{
			// VR_FFX_To(2, 10);
			qc::VR_FFX_To (2.0f, 10.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 2) // B down (cases 0, 1)
	if (G->vr_ffx_s == 2.0f)
	{
		// if(vr_ffx_case <= 1)
		if (G->vr_ffx_case <= 1.0f)
		{
			// localcmd("vr_mock_key b down\n");
			bi::localcmd (qstr::vr_mock_key_b_down_nl);
		}
		// VR_FFX_To(3, 0);
		qc::VR_FFX_To (3.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 3) // wound up (or no B): the guiding pose's wind-up time and more
	if (G->vr_ffx_s == 3.0f)
	{
		// if(vr_ffx_case >= 2 || p.vr_flatthrow_phase == VR_FLATTHROW_WIND || p.vr_flatgren_phase == VR_FLATGREN_WIND)
		t0 = G->vr_ffx_case >= 2.0f;
		if (!QI (t0))
		{
			t1 = E (p)->vr_flatthrow_phase == G->TRUE_;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = E (p)->vr_flatgren_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		if (t0 || t1)
		{
			// VR_FFX_To(4, 30);
			qc::VR_FFX_To (4.0f, 30.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 4)
	if (G->vr_ffx_s == 4.0f)
	{
		// entity oself = self;
		// self = p;
		{
			const SelfScope selfScope (p);
			// float catches = VR_Grenade_HandCatches(cVR_OffHand, VR_Blow(cVR_OffHand));
			I (OFS_RETURN) = qc::VR_Blow (game::self (), G->cVR_OffHand).ofs ();
			catches = qc::VR_Grenade_HandCatches (game::self (), G->cVR_OffHand, Ent (QI (F (OFS_RETURN))));
			// self = oself;
		}
		// float guides = VR_FlatThrow_Guides(p, cVR_OffHand);
		guides = qc::VR_FlatThrow_Guides (p, G->cVR_OffHand);
		// if(vr_ffx_case <= 1)
		if (G->vr_ffx_case <= 1.0f)
		{
			// VR_Test_Check(guides && !catches, sprintf("%s: the free off hand guides and catches nothing (guides %g, catches %g)", what,
			t0 = guides && (!catches);
			// guides, catches));
			bi::sprintf (qstr::s_the_free_off_hand_guides, what, guides, catches);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(!guides && !catches, sprintf("%s: before H the free off hand catches nothing (guides %g, catches %g)", what,
		}
		else
		{
			t0 = (!guides) && (!catches);
			// guides, catches));
			bi::sprintf (qstr::s_before_h_the_free_off, what, guides, catches);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// if(vr_ffx_case == 3)
		}
		if (G->vr_ffx_case == 3.0f)
		{
			// localcmd("vr_mock_key h down\n");
			bi::localcmd (qstr::vr_mock_key_h_down_nl);
			// VR_FFX_To(7, 2);
			qc::VR_FFX_To (7.0f, 2.0f);
			// return;
			return;
		}
		// if(vr_ffx_case >= 4)
		if (G->vr_ffx_case >= 4.0f)
		{
			// VR_FFX_GuideThrowAt(p);
			qc::VR_FFX_GuideThrowAt (p);
			// VR_FFX_To(vr_ffx_case == 4 ? 13 : 8, vr_ffx_case == 4 ? 0 : 2);
			if (G->vr_ffx_case == 4.0f)
			{
				ternary_77509 = 13.0f;
			}
			else
			{
				ternary_77509 = 8.0f;
			}
			if (G->vr_ffx_case == 4.0f)
			{
				ternary_77510 = 0.0f;
			}
			else
			{
				ternary_77510 = 2.0f;
			}
			qc::VR_FFX_To (ternary_77509, ternary_77510);
			// return;
			return;
		}
		// VR_FFX_GuideGrenade(p);
		qc::VR_FFX_GuideGrenade (p);
		// VR_FFX_To(5, 4);
		qc::VR_FFX_To (5.0f, 4.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 13) // (case 4) H pressed as it comes near: inside H's window (vr_flat_grab_catch_window, his 0.1 s)
	if (G->vr_ffx_s == 13.0f)
	{
		// entity tg = vr_ffx_guideGren;
		tg = G->vr_ffx_guideGren.ofs ();
		// float lead = 450 * clamp(cvar_hget(cvarh_vr_flat_grab_catch_window), 0.05, 1) * 0.5 + 16;
		t0 = 450.0f * qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_grab_catch_window), 0.0500000007f, 1.0f);
		lead = (t0 * 0.5f) + 16.0f;
		// if(tg != world && !vr_ffx_guideHit && vlen(tg.origin - VRGetHeadPos(p)) > lead && time - vr_ffx_t0 < 1)
		t1 = !G->vr_ffx_guideHit;
		t0 = (tg != G->world.ofs ()) && t1;
		if (QI (t0))
		{
			v0 = E (tg)->origin;
			t1 = qbi::vlen (v0 - qc::VRGetHeadPos (p)) > lead;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (G->time - G->vr_ffx_t0) < 1.0f;
		}
		if (t0 && t1)
		{
			// return;
			return;
		}
		// localcmd("vr_mock_key h down\n");
		bi::localcmd (qstr::vr_mock_key_h_down_nl);
		// VR_FFX_To(8, 2);
		qc::VR_FFX_To (8.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 5)
	if (G->vr_ffx_s == 5.0f)
	{
		// float met = VR_FFX_GuideMet(p);
		met = qc::VR_FFX_GuideMet (p);
		// if(vr_ffx_case >= 2)
		if (G->vr_ffx_case >= 2.0f)
		{
			// VR_Test_Check(!met, sprintf("%s: an ogre's grenade into the free off hand's palm, H not pressed (or long before): flies on", what));
			t0 = !met;
			bi::sprintf (qstr::s_an_ogre_s_grenade_into, what);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// if(vr_ffx_case == 3)
			if (G->vr_ffx_case == 3.0f)
			{
				// VR_FFX_GuideNext(p);
				qc::VR_FFX_GuideNext (p);
				// return;
				return;
			}
			// localcmd("vr_mock_key h down\n"); // (case 2: now H)
			bi::localcmd (qstr::vr_mock_key_h_down_nl);
			// VR_FFX_To(9, 2);
			qc::VR_FFX_To (9.0f, 2.0f);
			// return;
			return;
		}
		// VR_Test_Check(!met, sprintf("%s: an ogre's grenade into the guiding off hand's palm flies on (not stopped, not taken)", what));
		t0 = !met;
		bi::sprintf (qstr::s_an_ogre_s_grenade_into_2, what);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(!met)
		if (!QI (met))
		{
			// remove(vr_ffx_guideGren);
			bi::remove (G->vr_ffx_guideGren);
		}
		// vr_ffx_guideGren = world;
		G->vr_ffx_guideGren = G->world;
		// localcmd("vr_mock_key b up\n"); // (thrown)
		bi::localcmd (qstr::vr_mock_key_b_up_nl);
		// VR_FFX_To(6, 0);
		qc::VR_FFX_To (6.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 6) // the throw over
	if (G->vr_ffx_s == 6.0f)
	{
		// if(!p.vr_flatthrow_phase && !p.vr_flatgren_phase)
		t0 = !E (p)->vr_flatthrow_phase;
		if (QI (t0))
		{
			t1 = !E (p)->vr_flatgren_phase;
		}
		if (t0 && t1)
		{
			// vr_ffx_case = vr_ffx_case + 1;
			G->vr_ffx_case = G->vr_ffx_case + 1.0f;
			// VR_FFX_To(0, 20);
			qc::VR_FFX_To (0.0f, 20.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 7) // (case 3) H up; its window goes by
	if (G->vr_ffx_s == 7.0f)
	{
		// localcmd("vr_mock_key h up\n");
		bi::localcmd (qstr::vr_mock_key_h_up_nl);
		// VR_FFX_To(10, 0);
		qc::VR_FFX_To (10.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 10) // (case 3) the window shut: the grenade at the palm
	if (G->vr_ffx_s == 10.0f)
	{
		// if(!p.vr_flatcatch_until)
		if (!QI (E (p)->vr_flatcatch_until))
		{
			// VR_FFX_GuideGrenade(p);
			qc::VR_FFX_GuideGrenade (p);
			// VR_FFX_To(5, 4);
			qc::VR_FFX_To (5.0f, 4.0f);
		}
		// return;
		return;
	}
	// if(vr_ffx_s == 9) // (case 2) H up
	if (G->vr_ffx_s == 9.0f)
	{
		// localcmd("vr_mock_key h up\n");
		bi::localcmd (qstr::vr_mock_key_h_up_nl);
		// VR_FFX_To(12, 0);
		qc::VR_FFX_To (12.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 12) // (case 2) taken in H's window
	if (G->vr_ffx_s == 12.0f)
	{
		// float took = VR_FFX_GuideMet(p);
		took = qc::VR_FFX_GuideMet (p);
		// if(!took && time - vr_ffx_t0 < 0.3)
		t0 = !took;
		if (QI (t0))
		{
			t1 = (G->time - G->vr_ffx_t0) < 0.300000012f;
		}
		if (t0 && t1)
		{
			// return;
			return;
		}
		// vr_flatcatch_count - vr_ffx_guideCount));
		bi::sprintf (qstr::s_h_pressed_the_grenade_at, what, G->vr_flatcatch_count - G->vr_ffx_guideCount);
		qc::VR_Test_Check (took, Str (QI (F (OFS_RETURN))));
		// VR_FFX_GuideNext(p);
		qc::VR_FFX_GuideNext (p);
		// return;
		return;
	}
	// if(vr_ffx_s == 8) // (cases 4, 5) thrown at him; H up
	if (G->vr_ffx_s == 8.0f)
	{
		// if(vr_ffx_case == 4)
		if (G->vr_ffx_case == 4.0f)
		{
			// localcmd("vr_mock_key h up\n");
			bi::localcmd (qstr::vr_mock_key_h_up_nl);
		}
		// VR_FFX_To(11, 0);
		qc::VR_FFX_To (11.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_ffx_s == 11) // (cases 4, 5) it arrives: caught, or it meets him
	if (G->vr_ffx_s == 11.0f)
	{
		// float held = vr_ffx_guideGren != world && VR_Carry_Held(p, cVR_OffHand) == vr_ffx_guideGren;
		t0 = G->vr_ffx_guideGren != G->world;
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
			t1 = I (OFS_RETURN) == G->vr_ffx_guideGren.ofs ();
		}
		held = t0 && t1;
		// if(!held && !vr_ffx_guideHit && time - vr_ffx_t0 < 1)
		t1 = !G->vr_ffx_guideHit;
		t0 = (!held) && t1;
		if (QI (t0))
		{
			t1 = (G->time - G->vr_ffx_t0) < 1.0f;
		}
		if (t0 && t1)
		{
			// return;
			return;
		}
		// float caught = vr_flatcatch_count - vr_ffx_guideCount;
		caught = G->vr_flatcatch_count - G->vr_ffx_guideCount;
		// if(vr_ffx_case == 4)
		if (G->vr_ffx_case == 4.0f)
		{
			// VR_Test_Check(held && !vr_ffx_guideHit && caught <= 1, sprintf("%s: caught by the off hand before it meets him (held %g, hit %g, H's catches %g)",
			t0 = (held && (!G->vr_ffx_guideHit)) && (caught <= 1.0f);
			// what, held, vr_ffx_guideHit, caught));
			bi::sprintf (qstr::s_caught_by_the_off_hand, what, held, G->vr_ffx_guideHit, caught);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(!held && vr_ffx_guideHit && caught == 0, sprintf("%s: not caught, it meets him (held %g, hit %g, H's catches %g)",
		}
		else
		{
			t0 = ((!held) && G->vr_ffx_guideHit) && (caught == 0.0f);
			// what, held, vr_ffx_guideHit, caught));
			bi::sprintf (qstr::s_not_caught_it_meets_him, what, held, G->vr_ffx_guideHit, caught);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_FFX_GuideNext(p);
		}
		qc::VR_FFX_GuideNext (p);
		// return;
		return;
	}
	// };
}

// vr_flatitems_test.qc:1729
void VR_FlatItemsTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatItemsTest_Frame);
	float ask, t0;
	int p;
	// float ask = cvar_hget(cvarh_vr_flatitems_test);
	ask = qbi::cvar_hget (G->cvarh_vr_flatitems_test);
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
	// if(vr_ffx_on != ask)
	if (G->vr_ffx_on != ask)
	{
		// VR_Test_Begin("flatitems");
		qc::VR_Test_Begin (qstr::flatitems);
		// vr_ffx_on = ask;
		G->vr_ffx_on = ask;
		// vr_ffx_case = 0;
		G->vr_ffx_case = 0.0f;
		// VR_FFX_To(0, 0);
		qc::VR_FFX_To (0.0f, 0.0f);
		// if(!VR_FlatPlay(p))
		t0 = qc::VR_FlatPlay (Ent (p));
		if (!QI (t0))
		{
			// bprint("flatitems: flat play off: run with -flatscreenmode\n");
			bi::bprint (qstr::flatitems_flat_play_off_run_with);
		}
		// if(vr_ffx_wait > 0)
	}
	if (G->vr_ffx_wait > 0.0f)
	{
		// vr_ffx_wait = vr_ffx_wait - 1;
		G->vr_ffx_wait = G->vr_ffx_wait - 1.0f;
		// return;
		return;
	}
	// if(time - vr_ffx_t0 > VR_FFX_GIVEUP && vr_ffx_s != 0)
	if (((G->time - G->vr_ffx_t0) > G->FL_CLIENT_) && (G->vr_ffx_s != 0.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: test %g, case %g, state %g", ask, vr_ffx_case, vr_ffx_s));
		bi::sprintf (qstr::timed_out_test_g_case_g, ask, G->vr_ffx_case, G->vr_ffx_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// localcmd("-attack\n-forward\n-offhandattack\n");
		bi::localcmd (qstr::attack_nl_forward_nl_offhandattack_nl);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_ffx_on = 0;
		G->vr_ffx_on = 0.0f;
		// cvar_set("vr_flatitems_test", "0");
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		// return;
		return;
	}
	// if(ask == 1 || ask == 5) { VR_FFX_Hold(p); }
	if ((ask == 1.0f) || (ask == 5.0f))
	{
		qc::VR_FFX_Hold (Ent (p));
	}
	// if(ask == 2) { VR_FFX_Walk(p); }
	if (ask == 2.0f)
	{
		qc::VR_FFX_Walk (Ent (p));
	}
	// if(ask == 3) { VR_FFX_Better(p); }
	if (ask == 3.0f)
	{
		qc::VR_FFX_Better (Ent (p));
	}
	// if(ask == 4) { VR_FFX_Pictures(p); }
	if (ask == 4.0f)
	{
		qc::VR_FFX_Pictures (Ent (p));
	}
	// if(ask == 6) { VR_FFX_PalmFirst(p); }
	if (ask == 6.0f)
	{
		qc::VR_FFX_PalmFirst (Ent (p));
	}
	// if(ask == 7) { VR_FFX_PropFist(p); }
	if (ask == 7.0f)
	{
		qc::VR_FFX_PropFist (Ent (p));
	}
	// if(ask == 8) { VR_FFX_Packs(p); }
	if (ask == 8.0f)
	{
		qc::VR_FFX_Packs (Ent (p));
	}
	// if(ask == 9) { VR_FFX_TwoHandGrab(p); }
	if (ask == 9.0f)
	{
		qc::VR_FFX_TwoHandGrab (Ent (p));
	}
	// if(ask == 10) { VR_FFX_Route(p); }
	if (ask == 10.0f)
	{
		qc::VR_FFX_Route (Ent (p));
	}
	// if(ask == 11) { VR_FFX_Grenade(p); }
	if (ask == 11.0f)
	{
		qc::VR_FFX_Grenade (Ent (p));
	}
	// if(ask == 12) { VR_FFX_Guide(p); }
	if (ask == 12.0f)
	{
		qc::VR_FFX_Guide (Ent (p));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_ffx_gunStep ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ffx_gunStep (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_ffx_gunStep ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ffx_gunStep (F (OFS_PARM0));
}
void VR_FFX_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_To (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FFX_Forget ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_Forget (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_SpawnKind ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FFX_SpawnKind (F (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void VR_FFX_KindName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FFX_KindName (F (OFS_PARM0)).id ();
}
void VR_FFX_Placed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FFX_Placed (Ent (I (OFS_PARM0)));
}
void VR_FFX_MakeFull ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_MakeFull (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_LookAt ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_LookAt (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FFX_Ahead ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FFX_Ahead (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_FFX_Rounds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FFX_Rounds (Ent (I (OFS_PARM0)));
}
void VR_FFX_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_Hold (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_WalkGot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FFX_WalkGot (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_FFX_MakeBare ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_MakeBare (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_Walk ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_Walk (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_Better ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_Better (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_InHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FFX_InHand (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_FFX_PalmFirst ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_PalmFirst (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_Pictures ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_Pictures (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_TorchOff ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FFX_TorchOff (Ent (I (OFS_PARM0)));
}
void VR_FFX_Blow ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_Blow (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FFX_PropFist ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_PropFist (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_Packs ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_Packs (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_2HActionName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FFX_2HActionName (F (OFS_PARM0)).id ();
}
void VR_FFX_2HWeaponName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FFX_2HWeaponName (F (OFS_PARM0)).id ();
}
void VR_FFX_TwoHandGrab ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_TwoHandGrab (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_RouteHolds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FFX_RouteHolds (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_FFX_HoldName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FFX_HoldName (F (OFS_PARM0)).id ();
}
void VR_FFX_Bit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FFX_Bit (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_FFX_RouteSetup ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_RouteSetup (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_RouteDrop ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_RouteDrop (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_RouteCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_RouteCheck (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_FFX_Route ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_Route (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_Grenade ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_Grenade (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_GuideGrenade ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_GuideGrenade (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_GuideMet ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FFX_GuideMet (Ent (I (OFS_PARM0)));
}
void VR_FFX_GuideTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_GuideTouch (game::self ());
	QCPP_DONEG ();
}
void VR_FFX_GuideThrowAt ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_GuideThrowAt (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_GuideDrop ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_GuideDrop (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_GuideNext ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_GuideNext (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FFX_Guide ()
{
	float* const qg = qcvm->globals;
	qc::VR_FFX_Guide (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FlatItemsTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatItemsTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
