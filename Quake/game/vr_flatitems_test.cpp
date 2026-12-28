// vr_flatitems_test.cpp -- the game code of QuakeC's vr_flatitems_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int ammo_rockets = 56;
constexpr int angles_y = 20;
constexpr int model = 29;
} // namespace fld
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
constexpr int PlaceItem = 803;
constexpr int BackpackTouch = 875;
constexpr int SUB_Null = 879;
constexpr int OgreGrenadeExplode = 5605;
constexpr int OgreGrenadeTouch = 5606;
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


// vr_flatitems_test.qc:43
void VR_FFX_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_To);
	G->vr_ffx_s = s;
	G->vr_ffx_wait = frames;
	G->vr_ffx_t0 = G->time;
}

// vr_flatitems_test.qc:50
void VR_FFX_Forget (Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Forget);
	if (xItem != G->world)
	{
		bi::remove (xItem);
	}
	G->vr_ffx_item = G->world;
}

// vr_flatitems_test.qc:60
Ent VR_FFX_SpawnKind (float xKind, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_SpawnKind);
	float t1 = F (85826); // (read before written on a path: the VM's slot)
	int oldself = G->self.ofs ();
	int it = bi::spawn ().ofs ();
	bi::setorigin (Ent (it), xAt);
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
	}
	else if (xKind == 3.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_key1);
		qc::item_key1 (game::self ());
	}
	else if (xKind == 4.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_key2);
		qc::item_key2 (game::self ());
	}
	else if (xKind == 5.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_artifact_envirosuit);
		qc::item_artifact_envirosuit (game::self ());
	}
	else if (xKind == 6.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_sigil);
		Ent (it).set (&qfields::spawnflags, 1.0f);
		qc::item_sigil (game::self ());
	}
	else if (xKind == 7.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_shells);
		qc::item_shells (game::self ());
	}
	else if (xKind == 8.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_health);
		qc::item_health (game::self ());
	}
	else if (xKind == 9.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_artifact_super_damage);
		qc::item_artifact_super_damage (game::self ());
	}
	else if (xKind == 10.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_artifact_invulnerability);
		qc::item_artifact_invulnerability (game::self ());
	}
	else if (xKind == 11.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_artifact_invisibility);
		qc::item_artifact_invisibility (game::self ());
	}
	else if (xKind == 12.0f)
	{
		Ent (it).set (&qfields::classname, qstr::weapon_supershotgun);
		qc::weapon_supershotgun (game::self ());
	}
	else if (xKind == 13.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_rockets);
		qc::item_rockets (game::self ());
	}
	else if (xKind == 14.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_cells);
		qc::item_cells (game::self ());
	}
	else if (xKind == 15.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_spikes);
		qc::item_spikes (game::self ());
		// (his shells full: it stays)
	}
	else if (xKind == 16.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_shells);
		qc::item_shells (game::self ());
		// (his health full: it stays)
	}
	else if (xKind == 17.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_health);
		qc::item_health (game::self ());
		// (over 100)
	}
	else if (xKind == 18.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_health);
		Ent (it).set (&qfields::spawnflags, qk::H_MEGA);
		qc::item_health (game::self ());
		// a backpack, as a monster drops it (DropBackpack: the armed grunts' too), put on his way at rest
	}
	else
	{
		int d = bi::spawn ().ofs ();
		bi::setorigin (Ent (d), xAt + glm::vec3 (0.0f, 0.0f, 24.0f));
		Ent (d).set (&qfields::ammo_shells, 20.0f);
		G->self = Ent (d);
		qc::DropBackpack (game::self ());
		G->self = Ent (oldself);
		bi::remove (Ent (d));
		bi::remove (Ent (it));
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			float t0 = E (e)->carry_use == game::Fn (fnum::BackpackTouch);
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
				Ent (e).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				bi::setorigin (Ent (e), xAt);
				return Ent (e);
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		return G->world;
	}
	G->self = Ent (oldself);
	return Ent (it);
}

// vr_flatitems_test.qc:110
Str VR_FFX_KindName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_KindName);
	if (xKind == 0.0f)
	{
		return qstr::green_armour;
	}
	if (xKind == 1.0f)
	{
		return qstr::yellow_armour;
	}
	if (xKind == 2.0f)
	{
		return qstr::red_armour;
	}
	if (xKind == 3.0f)
	{
		return qstr::silver_key;
	}
	if (xKind == 4.0f)
	{
		return qstr::gold_key;
	}
	if (xKind == 5.0f)
	{
		return qstr::biosuit;
	}
	if (xKind == 6.0f)
	{
		return qstr::rune;
	}
	if (xKind == 7.0f)
	{
		return qstr::shells;
	}
	if (xKind == 8.0f)
	{
		return qstr::health;
	}
	if (xKind == 9.0f)
	{
		return qstr::quad;
	}
	if (xKind == 10.0f)
	{
		return qstr::pentagram;
	}
	if (xKind == 11.0f)
	{
		return qstr::ring;
	}
	if (xKind == 12.0f)
	{
		return qstr::super_shotgun;
	}
	if (xKind == 13.0f)
	{
		return qstr::rockets;
	}
	if (xKind == 14.0f)
	{
		return qstr::cells;
	}
	if (xKind == 15.0f)
	{
		return qstr::nails;
	}
	if (xKind == 16.0f)
	{
		return qstr::shells_his_full;
	}
	if (xKind == 17.0f)
	{
		return qstr::health_his_full;
	}
	if (xKind == 18.0f)
	{
		return qstr::megahealth;
	}
	return qstr::backpack;
}

// vr_flatitems_test.qc:135
float VR_FFX_Placed (Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Placed);
	if (E (xItem)->think == game::Fn (fnum::PlaceItem))
	{
		return 0.0f;
	}
	// (dropped, not placed: nothing to wait for)
	if (E (xItem)->carry_use == game::Fn (fnum::BackpackTouch))
	{
		return 1.0f;
	}
	// (VR_PickupObj_Place sets it, its last word)
	if (E (xItem)->vr_pickup_obj != 0.0f)
	{
		return !(!(float)((int)E (xItem)->flags & (int)qk::FL_FORCEGRABBABLE));
	}
	// (the plain box's AfterPlacement, if it has one)
	return E (xItem)->nextthink2 <= G->time;
}

// vr_flatitems_test.qc:144
void VR_FFX_MakeFull (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_MakeFull);
	p.set (&qfields::armortype, 0.800000012f);
	p.set (&qfields::armorvalue, 200.0f);
	qc::VR_ItemUtil_EntAddItem (p, qk::IID_ARMOR3);
	p.set (&qfields::health, 100.0f);
	p.set (&qfields::ammo_shells, 100.0f);
	// p.items = p.items - (p.items & (IT_KEY1 | IT_KEY2));
	p.set (&qfields::items, E (p)->items - (float)((int)E (p)->items & (int)393216.0f));
}

// vr_flatitems_test.qc:156
void VR_FFX_LookAt (Ent p, Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_LookAt);
	bi::makeforward (E (p)->v_angle);
	QSETV (OFS_RETURN, qc::VRGetHeadPos (p));
	glm::vec3 at = (QV (OFS_RETURN) + (G->v_forward * 36.0f)) - ((E (xItem)->mins + E (xItem)->maxs) * 0.5f);
	bi::setorigin (xItem, at);
	xItem.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_flatitems_test.qc:164
glm::vec3 VR_FFX_Ahead (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Ahead);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	return G->v_forward;
}

// vr_flatitems_test.qc:172
float VR_FFX_Rounds (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Rounds);
	float t0 = E (p)->ammo_shells;
	return t0 + qc::VRGetEntWeaponClip (p, qk::cVR_MainHand);
}

// vr_flatitems_test.qc:178
void VR_FFX_Hold (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Hold);
	float t3;
	int t6 = I (77526); // (read before written on a path: the VM's slot)
	int eTakes;
	// the shotgun in the main hand, the off hand free
	if (G->vr_ffx_s == 0.0f)
	{
		if (G->vr_ffx_case >= (G->vr_ffx_on == 5.0f ? 1.0f : qk::VR_FFX_HOLD_CASES))
		{
			bi::localcmd (qstr::attack_nl);
			qc::VR_Test_Verdict ();
			G->vr_ffx_on = 0.0f;
			bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
			return;
		}
		if (G->vr_ffx_on != 5.0f)
		{
			bi::localcmd (qstr::impulse_154_nl);
		}
		qc::VR_FFX_To (1.0f, 10.0f);
		return;
	}
	if (G->vr_ffx_s == 1.0f)
	{
		if (G->vr_ffx_on != 5.0f)
		{
			qc::VR_FFX_MakeFull (p);
		}
		float kind = G->vr_ffx_case == 0.0f
		                 ? 0.0f
		                 : (G->vr_ffx_case == 1.0f
		                        ? 3.0f
		                        : (G->vr_ffx_case == 2.0f
		                               ? 5.0f
		                               : (G->vr_ffx_case == 3.0f ? 6.0f : (G->vr_ffx_case == 4.0f ? 7.0f : 8.0f))));
		glm::vec3 v0 = E (p)->origin;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (kind, v0 + (qc::VR_FFX_Ahead (p) * 96.0f));
		qc::VR_FFX_To (2.0f, 0.0f);
		return;
	}
	// placed: look at it
	if (G->vr_ffx_s == 2.0f)
	{
		if (qc::VR_FFX_Placed (G->vr_ffx_item) != 0.0f)
		{
			qc::VR_FFX_LookAt (p, G->vr_ffx_item);
			// (two frames: the hands' frame has searched along the view since: the preview)
			qc::VR_FFX_To (3.0f, 2.0f);
		}
		return;
	}
	// E
	if (G->vr_ffx_s == 3.0f)
	{
		float grabMain = qc::VR_Hand_Free (p, qk::cVR_MainHand, qk::VR_HANDFREE_LOCKED);
		int onGrab = grabMain != 0.0f ? E (p)->mainhand_fgtarget.ofs () : E (p)->offhand_fgtarget.ofs ();
		int onOther = grabMain != 0.0f ? E (p)->offhand_fgtarget.ofs () : E (p)->mainhand_fgtarget.ofs ();
		bi::makeforward (E (p)->v_angle);
		// (the search's traces pass its self)
		{
			const SelfScope selfScope (p);
			QSETV (OFS_PARM0, qc::VRGetHeadPos (p));
			QSETV (OFS_PARM1, G->v_forward);
			QCPP_CALL (324667, 2, game::entrySelf<qc::VR_Forcegrab_FindTargetAlong>);
			eTakes = I (OFS_RETURN);
		}
		float t0 = ((onGrab == eTakes) && !E (p)->offhand_fglocked) && !E (p)->mainhand_fglocked &&
		           (onOther == G->world.ofs ());
		bi::sprintf (qstr::the_force_grab_preview_is_on,
		             E (eTakes)->classname.bits (),
		             grabMain != 0.0f ? qstr::main.id () : qstr::off.id (),
		             E (G->vr_ffx_item)->classname.bits (),
		             E (E (p)->offhand_fgtarget)->classname.bits (),
		             E (E (p)->mainhand_fgtarget)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// dprint(sprintf("flatitems: hands %g %g, off hand free %g, grabbing %s\n", VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeapon(p, cVR_OffHand),
		t3 = E (p)->weapon + (E (p)->weapon2 * 0.0f);
		t6 = QI ((E (p)->weapon * 0.0f) + E (p)->weapon2);
		float t90 = qc::VR_Hand_Free (p, qk::cVR_OffHand, qk::VR_HANDFREE_LOCKED);
		bi::dprint (bi::sprintf (qstr::flatitems_hands_g_g_off_hand, t3, t6, t90, E (G->vr_ffx_item)->classname.bits ()));
		p.set (&qfields::impulse, 46.0f);
		qc::VR_FFX_To (4.0f, 0.0f);
		return;
	}
	// it arrives: in the hand, or taken at once
	if (G->vr_ffx_s == 4.0f)
	{
		t3 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (!QI (t3))
		{
			int t91 = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
			t6 = QI (t91 == G->vr_ffx_item.ofs ());
		}
		if (t3 || QF (t6))
		{
			bi::dprint (bi::sprintf (qstr::flatitems_s_s_nl,
			                         E (G->vr_ffx_item)->classname.bits (),
			                         QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null) ? qstr::taken_at_once.id ()
			                                                                              : qstr::in_the_off_hand.id ()));
			G->vr_ffx_ammo = qc::VR_FFX_Rounds (p);
			if (G->vr_ffx_on == 5.0f)
			{
				// (the shotgun after it, as he would: 2 cycles the right hand)
				qc::VR_FFX_To (10.0f, 0.0f);
				return;
			}
			bi::localcmd (qstr::attack_nl_2);
			qc::VR_FFX_To (5.0f, 0.0f);
		}
		return;
	}
	if (G->vr_ffx_s == 11.0f)
	{
		t3 = E (p)->currentammo == qk::AID_SHELLS;
		bi::sprintf (qstr::give_n_40_the_main_hand, E (p)->currentammo);
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		G->vr_ffx_ammo = qc::VR_FFX_Rounds (p);
		bi::localcmd (qstr::attack_nl_2);
		qc::VR_FFX_To (5.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 10.0f)
	{
		// if(WeaponIdToAmmoId(VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeaponFlags(p, cVR_MainHand)) == AID_SHELLS)
		if (qc::WeaponIdToAmmoId (E (p)->weapon + (E (p)->weapon2 * 0.0f),
		                          E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f)) == qk::AID_SHELLS)
		{
			// dprint(sprintf("flatitems: 2 gave the main hand weapon %g, off %g, ammo ids %g %g\n", VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeapon(p, cVR_OffHand), p.current
			bi::dprint (bi::sprintf (qstr::flatitems_2_gave_the_main_hand,
			                         E (p)->weapon + (E (p)->weapon2 * 0.0f),
			                         (E (p)->weapon * 0.0f) + E (p)->weapon2,
			                         E (p)->currentammo,
			                         E (p)->currentammo2));
			// (the console's own: Host_Give_f, what the Debug menu's weapon rows use too)
			bi::localcmd (qstr::give_n_40_nl);
			qc::VR_FFX_To (11.0f, 4.0f);
			return;
		}
		// (2's cycle, as he played: the holsters off, vr_flatholster.qc)
		bi::cvar_set (qstr::vr_flat_holsters, qstr::n0);
		p.set (&qfields::impulse, 2.0f);
		G->vr_ffx_wait = 4.0f;
		return;
	}
	// the shot
	if (G->vr_ffx_s == 5.0f)
	{
		float t93 = qc::VR_FFX_Rounds (p);
		if (t93 < G->vr_ffx_ammo)
		{
			bi::localcmd (qstr::attack_nl);
			int ternary_77516 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null) ? qstr::taken.id () : qstr::held.id ();
			F (OFS_RETURN) = qc::VR_FFX_Rounds (p);
			bi::sprintf (qstr::s_the_shot_goes_with_it,
			             E (G->vr_ffx_item)->classname.bits (),
			             ternary_77516,
			             G->vr_ffx_ammo,
			             F (OFS_RETURN));
			qc::VR_Test_Check (1.0f, Str (QI (F (OFS_RETURN))));
			qc::VR_FFX_To (6.0f, 4.0f);
		}
		return;
	}
	// RMB too: the off hand's own trigger on what it holds
	if (G->vr_ffx_s == 6.0f)
	{
		bi::localcmd (qstr::offhandattack_nl);
		qc::VR_FFX_To (7.0f, 6.0f);
		return;
	}
	if (G->vr_ffx_s == 7.0f)
	{
		bi::localcmd (qstr::offhandattack_nl_2);
		if (QI (QCPP_SNE (E (G->vr_ffx_item)->model, G->string_null)))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
			float t12 = I (OFS_RETURN) == G->vr_ffx_item.ofs ();
			bi::sprintf (qstr::s_the_hand_keeps_it_after, E (G->vr_ffx_item)->classname.bits ());
			qc::VR_Test_Check (t12, Str (QI (F (OFS_RETURN))));
			qc::VR_Hand_Release (p, qk::cVR_OffHand, qstr::test);
			qc::VR_Carry_Loose (G->vr_ffx_item);
		}
		qc::VR_FFX_Forget (G->vr_ffx_item);
		G->vr_ffx_case = G->vr_ffx_case + 1.0f;
		qc::VR_FFX_To (0.0f, 2.0f);
		return;
	}
}

// vr_flatitems_test.qc:305
float VR_FFX_WalkGot (Ent p, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_WalkGot);
	if (xKind <= 2.0f)
	{
		return E (p)->armorvalue > 0.0f;
	}
	if (xKind == 3.0f)
	{
		return !(!(float)((int)E (p)->items & (int)qk::IT_KEY1));
	}
	if (xKind == 4.0f)
	{
		return !(!(float)((int)E (p)->items & (int)qk::IT_KEY2));
	}
	if (xKind == 5.0f)
	{
		return !(!(float)((int)E (p)->items & (int)qk::IT_SUIT));
	}
	if (xKind == 6.0f)
	{
		return !(!(float)((int)G->serverflags & (int)1.0f));
	}
	if (xKind == 7.0f)
	{
		return E (p)->ammo_shells > 10.0f;
	}
	if (xKind == 8.0f)
	{
		return E (p)->health > 50.0f;
	}
	if (xKind == 9.0f)
	{
		return !(!(float)((int)E (p)->items & (int)qk::IT_QUAD));
	}
	if (xKind == 10.0f)
	{
		return !(!(float)((int)E (p)->items & (int)qk::IT_INVULNERABILITY));
	}
	if (xKind == 11.0f)
	{
		return !(!(float)((int)E (p)->items & (int)qk::IT_INVISIBILITY));
	}
	if (xKind == 12.0f)
	{
		return !(!(float)((int)E (p)->items & (int)qk::IT_SUPER_SHOTGUN));
	}
	if (xKind == 13.0f)
	{
		return E (p)->ammo_rockets > 0.0f;
	}
	if (xKind == 14.0f)
	{
		return E (p)->ammo_cells > 0.0f;
	}
	if (xKind == 15.0f)
	{
		return E (p)->ammo_nails > 0.0f;
	}
	if (xKind == 16.0f)
	{
		return E (p)->ammo_shells > 100.0f;
	}
	if ((xKind == 17.0f) || (xKind == 18.0f))
	{
		return E (p)->health > 100.0f;
	}
	return E (p)->ammo_shells > 10.0f;
}

// vr_flatitems_test.qc:327
void VR_FFX_MakeBare (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_MakeBare);
	p.set (&qfields::armortype, 0.0f);
	p.set (&qfields::armorvalue, 0.0f);
	qc::VR_ItemUtil_EntDelItem (p, qk::IID_ARMOR1);
	qc::VR_ItemUtil_EntDelItem (p, qk::IID_ARMOR2);
	qc::VR_ItemUtil_EntDelItem (p, qk::IID_ARMOR3);
	// p.items = p.items - (p.items & (IT_KEY1 | IT_KEY2 | IT_SUIT | IT_QUAD | IT_INVULNERABILITY | IT_INVISIBILITY | IT_SUPER_SHOTGUN));
	p.set (&qfields::items, E (p)->items - (float)((int)E (p)->items & (int)8257538.0f));
	p.set (&qfields::health, 50.0f);
	p.set (&qfields::ammo_shells, 10.0f);
	p.set (&qfields::ammo_rockets, 0.0f);
	p.set (&qfields::ammo_cells, 0.0f);
	p.set (&qfields::ammo_nails, 0.0f);
	G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)1.0f);
}

// vr_flatitems_test.qc:344
void VR_FFX_Walk (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Walk);
	float t0;
	// the next: bare, at the start of the same stretch, the pickup ahead
	if (G->vr_ffx_s == 0.0f)
	{
		if (G->vr_ffx_case >= qk::VR_FFX_WALK_CASES)
		{
			qc::VR_Test_Verdict ();
			G->vr_ffx_on = 0.0f;
			bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
			return;
		}
		if (G->vr_ffx_case == 0.0f)
		{
			G->vr_ffx_from = E (p)->origin;
		}
		qc::VR_FFX_MakeBare (p);
		if (G->vr_ffx_case == 16.0f)
		{
			p.set (&qfields::ammo_shells, 100.0f);
		}
		if ((G->vr_ffx_case == 17.0f) || (G->vr_ffx_case == 18.0f))
		{
			p.set (&qfields::health, 100.0f);
		}
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_0_g, G->vr_ffx_from.x, G->vr_ffx_from.y, G->vr_ffx_from.z, E (p)->v_angle.y));
		qc::VR_FFX_To (1.0f, 4.0f);
		return;
	}
	if (G->vr_ffx_s == 1.0f)
	{
		glm::vec3 v0 = qc::VR_FFX_Ahead (p) * 120.0f;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (G->vr_ffx_case, G->vr_ffx_from + v0);
		qc::VR_FFX_To (2.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 2.0f)
	{
		if (qc::VR_FFX_Placed (G->vr_ffx_item) != 0.0f)
		{
			bi::localcmd (qstr::forward_nl);
			qc::VR_FFX_To (3.0f, 0.0f);
		}
		return;
	}
	// on until it is gone, or he has walked past it
	if (G->vr_ffx_s == 3.0f)
	{
		glm::vec3 d = E (p)->origin - G->vr_ffx_from;
		d.z = 0.0f;
		float past = qbi::vlen (d) > 200.0f;
		float gone = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (gone || past)
		{
			bi::localcmd (qstr::forward_nl_2);
			float got = qc::VR_FFX_WalkGot (p, G->vr_ffx_case);
			// (12, the super shotgun: a floating weapon is left lying too, taken only by a hand or a force grab, since
			// dc5f81255b, 2026-12-17: weapon_touch)
			if ((G->vr_ffx_case == 12.0f) || (G->vr_ffx_case == 16.0f) || (G->vr_ffx_case == 17.0f))
			{
				t0 = (!gone) && (!got);
				I (OFS_RETURN) = qc::VR_FFX_KindName (G->vr_ffx_case).id ();
				bi::sprintf (qstr::walked_over_the_s_left_lying, F (OFS_RETURN), gone);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			else
			{
				t0 = gone && got;
				I (OFS_RETURN) = qc::VR_FFX_KindName (G->vr_ffx_case).id ();
				bi::sprintf (qstr::walked_over_the_s_taken_g, F (OFS_RETURN), gone, got);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			if (G->vr_ffx_case <= 2.0f)
			{
				t0 = E (p)->vr_pp_mask != 0.0f;
				bi::sprintf (qstr::the_plates_respond_mask_g_armour, E (p)->vr_pp_mask, E (p)->armorvalue, E (p)->armortype);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			qc::VR_FFX_Forget (Ent (gone != 0.0f ? G->world.ofs () : G->vr_ffx_item.ofs ()));
			G->vr_ffx_case = G->vr_ffx_case + 1.0f;
			qc::VR_FFX_To (0.0f, 2.0f);
		}
		return;
	}
}

// vr_flatitems_test.qc:413
void VR_FFX_Better (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Better);
	float t1 = F (85840); // (read before written on a path: the VM's slot)
	float t0;
	if (G->vr_ffx_s == 0.0f)
	{
		qc::VR_FFX_MakeBare (p);
		glm::vec3 v0 = E (p)->origin;
		glm::vec3 v1 = qc::VR_FFX_Ahead (p) * 96.0f;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (G->vr_ffx_case, v0 + v1);
		qc::VR_FFX_To (1.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 1.0f)
	{
		if (qc::VR_FFX_Placed (G->vr_ffx_item) != 0.0f)
		{
			qc::VR_FFX_LookAt (p, G->vr_ffx_item);
			qc::VR_FFX_To (2.0f, 0.0f);
		}
		return;
	}
	if (G->vr_ffx_s == 2.0f)
	{
		p.set (&qfields::impulse, 46.0f);
		qc::VR_FFX_To (3.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 3.0f)
	{
		t0 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (!QI (t0))
		{
			int t90 = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
			t1 = t90 == G->vr_ffx_item.ofs ();
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			int t91 = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs ();
			t1 = t91 == G->vr_ffx_item.ofs ();
		}
		if (t0 || t1)
		{
			qc::VR_FFX_To (4.0f, 2.0f);
		}
		return;
	}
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
		I (OFS_RETURN) = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
		t0 = I (OFS_RETURN) == G->world.ofs ();
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs ();
			t1 = I (OFS_RETURN) == G->world.ofs ();
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::and_nothing_is_left_in_a);
		t0 = E (p)->vr_pp_mask != 0.0f;
		bi::sprintf (qstr::the_plates_respond_mask_g, E (p)->vr_pp_mask);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		G->vr_ffx_on = 0.0f;
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		return;
	}
}

// vr_flatitems_test.qc:466
float VR_FFX_InHand (Ent p, Ent xKey)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_InHand);
	return QCPP_SEQ (E (xKey)->model, G->string_null) || (qc::VR_Carry_Held (p, qk::cVR_OffHand) == xKey) ||
	       (qc::VR_Carry_Held (p, qk::cVR_MainHand) == xKey);
}

// vr_flatitems_test.qc:471
void VR_FFX_PalmFirst (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_PalmFirst);
	float t2 = F (85841); // (read before written on a path: the VM's slot)
	float t0;
	if (G->vr_ffx_s == 0.0f)
	{
		qc::VR_FFX_MakeFull (p);
		glm::vec3 v0 = E (p)->origin;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (3.0f, v0 + (qc::VR_FFX_Ahead (p) * 96.0f));
		v0 = E (p)->origin;
		G->vr_ffx_item2 = qc::VR_FFX_SpawnKind (4.0f, (v0 + (qc::VR_FFX_Ahead (p) * 96.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
		G->vr_ffx_flewAt = 0.0f;
		G->vr_ffx_doubled = 0.0f;
		qc::VR_FFX_To (1.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 1.0f)
	{
		t0 = qc::VR_FFX_Placed (G->vr_ffx_item);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_FFX_Placed (G->vr_ffx_item2);
		}
		if (t0 && F (OFS_RETURN))
		{
			qc::VR_FFX_LookAt (p, G->vr_ffx_item);
			qc::VR_FFX_LookAt (p, G->vr_ffx_item2);
			bi::setorigin (G->vr_ffx_item2, E (G->vr_ffx_item2)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
			qc::VR_FFX_To (2.0f, 0.0f);
		}
		return;
	}
	if (G->vr_ffx_s == 2.0f)
	{
		bi::localcmd (qstr::vr_flat_fg_press_nl);
		G->vr_ffx_pressAt = G->time;
		qc::VR_FFX_To (3.0f, 1.0f);
		return;
	}
	if ((G->vr_ffx_s == 3.0f) || (G->vr_ffx_s == 4.0f))
	{
		if (G->vr_ffx_s == 3.0f)
		{
			bi::localcmd (qstr::vr_flat_fg_press_nl);
			G->vr_ffx_s = 4.0f;
		}
		float a = E (G->vr_ffx_item)->fg_state == 1.0f && E (G->vr_ffx_item)->fg_player == p;
		float b = E (G->vr_ffx_item2)->fg_state == 1.0f && E (G->vr_ffx_item2)->fg_player == p;
		if ((a && b) && E (G->vr_ffx_item)->fg_hand == E (G->vr_ffx_item2)->fg_hand)
		{
			G->vr_ffx_doubled = G->vr_ffx_doubled + 1.0f;
		}
		if (!G->vr_ffx_flewAt && (a || b))
		{
			G->vr_ffx_flewAt = G->time;
			G->vr_ffx_flewHand = a != 0.0f ? E (G->vr_ffx_item)->fg_hand : E (G->vr_ffx_item2)->fg_hand;
			if (!QI (a))
			{
				int swap = G->vr_ffx_item.ofs ();
				G->vr_ffx_item = G->vr_ffx_item2;
				G->vr_ffx_item2 = Ent (swap);
			}
		}
		if ((G->vr_ffx_flewAt && (!a)) && !b && (E (G->vr_ffx_item)->fg_state != 1.0f))
		{
			// (half a second more: a second grab's flight, if one went, ends and is watched no more)
			qc::VR_FFX_To (5.0f, 36.0f);
		}
		return;
	}
	if (G->vr_ffx_s == 5.0f)
	{
		float turn = qbi::cvar_hget (G->cvarh_vr_flat_fg_turn_time);
		float took = G->vr_ffx_flewAt - G->vr_ffx_pressAt;
		t0 = G->vr_ffx_flewAt > 0.0f && took >= (turn - 0.0199999996f);
		bi::sprintf (qstr::e_the_palm_turns_out_first, took, turn);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = turn + qbi::cvar_hget (G->cvarh_vr_flat_fg_detach_time);
		t0 = took <= (t0 + 0.150000006f);
		bi::sprintf (qstr::and_not_long_after_it_g, took);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->vr_ffx_doubled == 0.0f;
		bi::sprintf (qstr::two_quick_presses_never_two_objects, G->vr_ffx_doubled);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_FFX_InHand (p, G->vr_ffx_item);
		float t1 = t0 != 0.0f;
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
		bi::sprintf (qstr::the_first_key_ends_in_the, G->vr_ffx_flewHand);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		G->vr_ffx_on = 0.0f;
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		return;
	}
}

// vr_flatitems_test.qc:550
void VR_FFX_Pictures (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Pictures);
	if (G->vr_ffx_s == 0.0f)
	{
		qc::VR_FFX_MakeBare (p);
		G->vr_ffx_from = E (p)->origin;
		glm::vec3 v0 = E (p)->origin;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (2.0f, v0 + (qc::VR_FFX_Ahead (p) * 110.0f));
		// (from the front)
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_0_g_2, E (p)->origin.x, E (p)->origin.y, E (p)->origin.z, E (p)->v_angle.y));
		qc::VR_FFX_To (1.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 1.0f)
	{
		if (qc::VR_FFX_Placed (G->vr_ffx_item) != 0.0f)
		{
			qc::VR_FFX_To (2.0f, 12.0f);
		}
		return;
	}
	if (G->vr_ffx_s == 2.0f)
	{
		bi::dprint (bi::sprintf (qstr::flatplates_before_mask_g_armour_g, E (p)->vr_pp_mask, E (p)->armorvalue));
		bi::localcmd (qstr::screenshot_nl);
		qc::VR_FFX_To (3.0f, 8.0f);
		return;
	}
	if (G->vr_ffx_s == 3.0f)
	{
		bi::localcmd (qstr::forward_nl);
		qc::VR_FFX_To (4.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 4.0f)
	{
		if (QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null) || (qbi::vlen (E (p)->origin - G->vr_ffx_from) > 200.0f))
		{
			bi::localcmd (qstr::forward_nl_2);
			float t0 = E (p)->armorvalue > 0.0f && E (p)->vr_pp_mask != 0.0f;
			bi::sprintf (qstr::walked_over_red_armour_on_him, E (p)->armorvalue, E (p)->vr_pp_mask);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// the morph's time, as a player sees the plates grow (counted: VR_PP's own duration is under 2 s)
			qc::VR_FFX_To (5.0f, 150.0f);
		}
		return;
	}
	if (G->vr_ffx_s == 5.0f)
	{
		bi::dprint (bi::sprintf (qstr::flatplates_after_mask_g_armour_g, E (p)->vr_pp_mask, E (p)->armorvalue));
		bi::localcmd (qstr::screenshot_nl);
		qc::VR_FFX_To (6.0f, 8.0f);
		return;
	}
	if (G->vr_ffx_s == 6.0f)
	{
		qc::VR_Test_Verdict ();
		G->vr_ffx_on = 0.0f;
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		return;
	}
}

// vr_flatitems_test.qc:625
float VR_FFX_TorchOff (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_TorchOff);
	glm::vec3 a = E (t)->angles;
	a.x = 0.0f - a.x;
	bi::makevectors (a);
	// (its pitch: 90 straight up)
	glm::vec3 up = bi::vectoangles (G->v_forward);
	return 90.0f - up.x;
}

// vr_flatitems_test.qc:634
void VR_FFX_Blow (Ent p, float xMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Blow);
	float ternary;
	int ternary_77503;
	if (G->vr_ffx_grunt != G->world)
	{
		bi::remove (G->vr_ffx_grunt);
	}
	int oldself = G->self.ofs ();
	G->vr_ffx_grunt = Ent (bi::spawn ().ofs ());
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	glm::vec3 v0 = E (p)->origin;
	if (xMelee != 0.0f)
	{
		ternary = 36.0f;
	}
	else
	{
		ternary = 28.0f;
	}
	bi::setorigin (G->vr_ffx_grunt, v0 + (G->v_forward * ternary));
	QSETF (G->vr_ffx_grunt, fld::angles_y, 325617, E (p)->v_angle.y + 180.0f);
	G->self = G->vr_ffx_grunt;
	qc::monster_army ();
	G->self = Ent (oldself);
	G->vr_ffx_grunt.set (&qfields::health, 1000.0f);
	G->vr_ffx_gruntHp = E (G->vr_ffx_grunt)->health;
	G->vr_ffx_top = -1000.0f;
	G->vr_ffx_near = 1000.0f;
	G->vr_ffx_frames = 0.0f;
	bi::localcmd (bi::sprintf (qstr::vr_flat_prop_melee_g_nl, xMelee));
	if (G->vr_ffx_s == 30.0f)
	{
		ternary_77503 = qstr::offhandattack_nl.id ();
	}
	else
	{
		ternary_77503 = qstr::vr_flat_punch_v_nl.id ();
	}
	bi::localcmd (Str (ternary_77503));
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
	float t3;
	int held = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
	// the shotgun in the main hand, the off hand free, the view level
	if (G->vr_ffx_s == 0.0f)
	{
		bi::localcmd (qstr::impulse_154_nl);
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_0_g, E (p)->origin.x, E (p)->origin.y, E (p)->origin.z, E (p)->v_angle.y));
		G->vr_ffx_grunt = G->world;
		// (a second: the off hand onto the fore-end, eased)
		qc::VR_FFX_To (1.0f, 72.0f);
		return;
	}
	if (G->vr_ffx_s == 1.0f)
	{
		// vr_ffx_rel = VRGetEntHandPos(p, cVR_OffHand) - VRGetEntHandPos(p, cVR_MainHand);
		G->vr_ffx_rel = ((E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f)) -
		                ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f));
		int oldself = G->self.ofs ();
		G->vr_ffx_item = Ent (bi::spawn ().ofs ());
		glm::vec3 v4 = E (p)->origin;
		glm::vec3 v7 = qc::VR_FFX_Ahead (p) * 64.0f;
		bi::setorigin (G->vr_ffx_item, v4 + v7);
		G->vr_ffx_item.set (&qfields::model, qstr::progs_vr_brick1_mdl);
		G->self = G->vr_ffx_item;
		qc::vr_debris_piece (game::self ());
		G->self = Ent (oldself);
		qc::VR_FFX_LookAt (p, G->vr_ffx_item);
		qc::VR_FFX_To (2.0f, 2.0f);
		return;
	}
	if (G->vr_ffx_s == 2.0f)
	{
		bi::localcmd (qstr::vr_flat_fg_press_nl);
		qc::VR_FFX_To (3.0f, 0.0f);
		return;
	}
	// caught
	if (G->vr_ffx_s == 3.0f)
	{
		if (held == G->vr_ffx_item.ofs ())
		{
			G->vr_ffx_twoHand = 0.0f;
			G->vr_ffx_frames = 0.0f;
			qc::VR_FFX_To (4.0f, 0.0f);
		}
		else
		{
			heldUpToGrab (p, G->vr_ffx_item);
		}
		return;
	}
	// a second in the off hand: never two-handed; then where it ended
	if (G->vr_ffx_s == 4.0f)
	{
		G->vr_ffx_twoHand = G->vr_ffx_twoHand +
		                    (!((!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) != 0.0f) ? 1.0f : 0.0f);
		G->vr_ffx_frames = G->vr_ffx_frames + 1.0f;
		if (G->vr_ffx_frames >= 72.0f)
		{
			// float d1 = vlen(VRGetEntHandPos(p, cVR_OffHand) - VRGetEntHandPos(p, cVR_MainHand) - vr_ffx_rel);
			float d1 = qbi::vlen ((((E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f)) -
			                       ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f))) -
			                      G->vr_ffx_rel);
			t3 = G->vr_ffx_twoHand == 0.0f;
			bi::sprintf (qstr::the_brick_in_the_off_hand, G->vr_ffx_twoHand);
			qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
			t3 = d1 > 8.0f;
			bi::sprintf (qstr::the_off_hand_off_the_fore, d1);
			qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::vr_flat_fg_report_nl_screenshot);
			qc::VR_FFX_To (5.0f, 4.0f);
		}
		return;
	}
	// V: the overhead swing (5), the fist's punch (7)
	if ((G->vr_ffx_s == 5.0f) || (G->vr_ffx_s == 7.0f))
	{
		qc::VR_FFX_Blow (p, float (G->vr_ffx_s == 5.0f));
		qc::VR_FFX_To (G->vr_ffx_s + 1.0f, 0.0f);
		return;
	}
	// RMB: the overhead swing again, from the off hand's own button (+offhandattack)
	if (G->vr_ffx_s == 30.0f)
	{
		qc::VR_FFX_Blow (p, 1.0f);
		qc::VR_FFX_To (31.0f, 0.0f);
		return;
	}
	// the blow: watched until it hurts the grunt, then until the hand is back
	if ((G->vr_ffx_s == 6.0f) || (G->vr_ffx_s == 8.0f) || (G->vr_ffx_s == 31.0f))
	{
		if ((G->vr_ffx_s == 31.0f) && (G->vr_ffx_frames == 6.0f))
		{
			bi::localcmd (qstr::offhandattack_nl_2);
		}
		G->vr_ffx_frames = G->vr_ffx_frames + 1.0f;
		if ((G->vr_ffx_s == 6.0f) && (G->vr_ffx_frames == 22.0f))
		{
			// (the swing at its top, to look at)
			bi::localcmd (qstr::screenshot_nl);
		}
		// vector hp = VRGetEntHandPos(p, cVR_OffHand);
		glm::vec3 hp = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
		glm::vec3 ep = qc::VRGetHeadPos (p);
		G->vr_ffx_top = qbi::max_ (G->vr_ffx_top, hp.z - ep.z);
		glm::vec3 gap = glm::vec3 (0.0f, 0.0f, 0.0f);
		gap.x = qbi::max_ (0.0f, qbi::max_ (E (G->vr_ffx_grunt)->absmin.x - hp.x, hp.x - E (G->vr_ffx_grunt)->absmax.x));
		gap.y = qbi::max_ (0.0f, qbi::max_ (E (G->vr_ffx_grunt)->absmin.y - hp.y, hp.y - E (G->vr_ffx_grunt)->absmax.y));
		gap.z = qbi::max_ (0.0f, qbi::max_ (E (G->vr_ffx_grunt)->absmin.z - hp.z, hp.z - E (G->vr_ffx_grunt)->absmax.z));
		G->vr_ffx_near = qbi::min_ (G->vr_ffx_near, qbi::vlen (gap));
		float hurt = E (G->vr_ffx_grunt)->health < G->vr_ffx_gruntHp;
		// (a second: the swing is 0.79 s, the punch 0.6, with their ways back)
		if (G->vr_ffx_frames >= 72.0f)
		{
			int how = G->vr_ffx_s == 6.0f
			              ? qstr::the_overhead_swing.id ()
			              : (G->vr_ffx_s == 31.0f ? qstr::the_overhead_swing_from_rmb.id () : qstr::the_fist_s_punch.id ());
			bi::dprint (bi::sprintf (qstr::flatitems_s_the_off_hand_came, how, G->vr_ffx_near));
			// VR_Test_Check(hurt, sprintf("%s with the brick in the off hand, %s: the grunt hurt (%g)", vr_ffx_s == 31 ? "RMB" : "V", how, vr_ffx_gruntHp - vr_ffx_grunt.healt
			bi::sprintf (qstr::s_with_the_brick_in_the,
			             G->vr_ffx_s == 31.0f ? qstr::rmb.id () : qstr::v.id (),
			             how,
			             G->vr_ffx_gruntHp - E (G->vr_ffx_grunt)->health);
			qc::VR_Test_Check (hurt, Str (QI (F (OFS_RETURN))));
			if ((G->vr_ffx_s == 6.0f) || (G->vr_ffx_s == 31.0f))
			{
				t3 = G->vr_ffx_top > 0.0f;
				bi::sprintf (qstr::the_hand_up_over_the_eye, G->vr_ffx_top);
				qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
				G->vr_ffx_swingTop = G->vr_ffx_top;
			}
			else
			{
				t3 = G->vr_ffx_top < 0.0f;
				bi::sprintf (qstr::thrown_straight_the_hand_under_the, G->vr_ffx_top, G->vr_ffx_swingTop);
				qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
			}
			int t90 = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
			qc::VR_Test_Check (float (t90 == G->vr_ffx_item.ofs ()), qstr::the_brick_still_in_the_off);
			// (the hand settled in the guard again)
			qc::VR_FFX_To (G->vr_ffx_s == 8.0f ? 30.0f : (G->vr_ffx_s == 31.0f ? 9.0f : G->vr_ffx_s + 1.0f), 36.0f);
		}
		return;
	}
	// H drops it; a wall torch on its side where he looks
	if (G->vr_ffx_s == 9.0f)
	{
		bi::localcmd (qstr::impulse_47_nl_vr_flat_torch);
		bi::remove (G->vr_ffx_grunt);
		G->vr_ffx_grunt = G->world;
		int oldself_77520 = G->self.ofs ();
		G->vr_ffx_item2 = Ent (bi::spawn ().ofs ());
		glm::vec3 v15 = E (p)->origin;
		glm::vec3 v16 = qc::VR_FFX_Ahead (p) * 64.0f;
		bi::setorigin (G->vr_ffx_item2, (v15 + v16) + glm::vec3 (0.0f, 0.0f, 40.0f));
		// (as the map's, the toolgun's: what makes it a torch, VR_WallTorch_IsTorch)
		G->vr_ffx_item2.set (&qfields::classname, qstr::light_torch_small_walltorch);
		G->self = G->vr_ffx_item2;
		float oldLive = G->vr_spawn_live;
		G->vr_spawn_live = 1.0f;
		qc::light_torch_small_walltorch (game::self ());
		G->vr_spawn_live = oldLive;
		G->self = Ent (oldself_77520);
		t3 = QCPP_SEQ (E (G->vr_ffx_item2)->model, qstr::progs_vrtorch_mdl);
		bi::sprintf (qstr::a_wall_torch_made_s, E (G->vr_ffx_item2)->model.bits ());
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		if (QI (QCPP_SNE (E (G->vr_ffx_item2)->model, qstr::progs_vrtorch_mdl)))
		{
			qc::VR_FFX_To (20.0f, 0.0f);
			return;
		}
		qc::VR_FFX_To (10.0f, 10.0f);
		return;
	}
	if (G->vr_ffx_s == 10.0f)
	{
		qc::VR_FFX_LookAt (p, G->vr_ffx_item2);
		// (on its side)
		G->vr_ffx_item2.set (&qfields::angles, glm::vec3 (0.0f, 90.0f, 0.0f));
		qc::VR_FFX_To (11.0f, 2.0f);
		return;
	}
	if (G->vr_ffx_s == 11.0f)
	{
		bi::localcmd (qstr::vr_flat_fg_press_nl);
		qc::VR_FFX_To (12.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 12.0f)
	{
		if ((held == G->vr_ffx_item2.ofs ()) || (E (G->vr_ffx_item2)->carry_player == p))
		{
			qc::VR_FFX_To (13.0f, 72.0f);
		}
		else
		{
			heldUpToGrab (p, G->vr_ffx_item2);
		}
		return;
	}
	if (G->vr_ffx_s == 13.0f)
	{
		G->vr_ffx_d0 = qc::VR_FFX_TorchOff (G->vr_ffx_item2);
		bi::dprint (bi::sprintf (qstr::flatitems_torch_in_the_off_hand, G->vr_ffx_d0));
		bi::localcmd (qstr::vr_flat_fg_report_nl_screenshot_2);
		qc::VR_FFX_To (14.0f, 72.0f);
		return;
	}
	if (G->vr_ffx_s == 14.0f)
	{
		float off = qc::VR_FFX_TorchOff (G->vr_ffx_item2);
		bi::dprint (bi::sprintf (qstr::flatitems_torch_in_the_off_hand_2, off));
		t3 = off < 15.0f;
		bi::sprintf (qstr::the_torch_in_the_off_hand, off, G->vr_ffx_d0);
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::vr_flat_fg_report_nl_screenshot);
		qc::VR_FFX_To (20.0f, 4.0f);
		return;
	}
	if (G->vr_ffx_s == 20.0f)
	{
		qc::VR_Test_Verdict ();
		G->vr_ffx_on = 0.0f;
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		return;
	}
}

// vr_flatitems_test.qc:843
void VR_FFX_Packs (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Packs);
	float t1 = F (77506); // (read before written on a path: the VM's slot)
	float t0, t2;
	glm::vec3 v0;
	if (G->vr_ffx_s == 0.0f)
	{
		qc::VR_FFX_MakeBare (p);
		v0 = E (p)->origin;
		G->vr_ffx_item = qc::VR_FFX_SpawnKind (19.0f, v0 + (qc::VR_FFX_Ahead (p) * 96.0f));
		qc::VR_FFX_To (1.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 1.0f)
	{
		qc::VR_FFX_LookAt (p, G->vr_ffx_item);
		G->vr_ffx_shells0 = E (p)->ammo_shells;
		p.set (&qfields::impulse, 46.0f);
		qc::VR_FFX_To (2.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 2.0f)
	{
		t0 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (!QI (t0))
		{
			int t90 = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
			t1 = t90 == G->vr_ffx_item.ofs ();
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			int t91 = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs ();
			t1 = t91 == G->vr_ffx_item.ofs ();
		}
		if (t0 || t1)
		{
			qc::VR_FFX_To (3.0f, 2.0f);
		}
		return;
	}
	if (G->vr_ffx_s == 3.0f)
	{
		t0 = QCPP_SEQ (E (G->vr_ffx_item)->model, G->string_null);
		if (QI (t0))
		{
			t1 = E (p)->ammo_shells;
			t2 = G->vr_ffx_shells0 + 20.0f;
			F (OFS_RETURN) = qc::VR_MaxAmmo (p, qk::AID_SHELLS);
			t1 = t1 == qbi::min_ (t2, F (OFS_RETURN));
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::e_on_a_backpack_the_force, G->vr_ffx_shells0, E (p)->ammo_shells);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		I (OFS_RETURN) = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
		t0 = I (OFS_RETURN) == G->world.ofs ();
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs ();
			t1 = I (OFS_RETURN) == G->world.ofs ();
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::and_nothing_is_left_in_a);
		int oself = G->self.ofs ();
		float k = 0.0f;
		while (frame.turn () && (k < 2.0f))
		{
			int pk = bi::spawn ().ofs ();
			v0 = E (p)->origin;
			bi::setorigin (Ent (pk), v0 + (qc::VR_FFX_Ahead (p) * 64.0f));
			qc::Backpack_Setup (Ent (pk), 0.75f);
			if (k == 1.0f)
			{
				Ent (pk).set (&qfields::ammo_shells, -3.0f);
				Ent (pk).set (&qfields::ammo_nails, 5.0f);
			}
			float sh = E (p)->ammo_shells;
			float na = E (p)->ammo_nails;
			G->other = p;
			G->self = Ent (pk);
			qc::BackpackTouch ();
			G->self = Ent (oself);
			if (k == 0.0f)
			{
				t0 = (G->vr_backpack_last_empty != 0.0f) && QCPP_SEQ (E (pk)->model, G->string_null);
				t0 = (G->vr_backpack_last_empty && t0 && (E (p)->ammo_shells == sh)) && E (p)->ammo_nails == na;
				t1 = QCPP_SEQ (E (pk)->model, G->string_null);
				bi::sprintf (qstr::an_empty_backpack_taken_silently_silent, G->vr_backpack_last_empty, t1, sh, E (p)->ammo_shells);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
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
					F (OFS_RETURN) = qc::VR_MaxAmmo (p, qk::AID_NAILS);
					t1 = t1 == qbi::min_ (t2, F (OFS_RETURN));
				}
				t0 = t0 && t1;
				bi::sprintf (qstr::a_backpack_of_3_shells_and, sh, E (p)->ammo_shells, na, E (p)->ammo_nails);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			k = k + 1.0f;
		}
		qc::VR_Test_Verdict ();
		G->vr_ffx_on = 0.0f;
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		return;
	}
}

// vr_flatitems_test.qc:931
Str VR_FFX_2HActionName (float xAction)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_2HActionName);
	int ternary;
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
	float ternary_77513;
	// vector rel = VRGetEntHandPos(p, cVR_OffHand) - VRGetEntHandPos(p, cVR_MainHand);
	glm::vec3 rel = ((E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f)) -
	                ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f));
	// (0 the launcher, 1 the axe, 2 the crowbar)
	float weapon = G->vr_ffx_case - (qbi::floor (G->vr_ffx_case / qk::VR_FFX_2H_WEAPONS) * qk::VR_FFX_2H_WEAPONS);
	float action = qbi::floor (G->vr_ffx_case / qk::VR_FFX_2H_WEAPONS);
	float t0 = qc::VR_FFX_2HWeaponName (weapon).bits ();
	I (OFS_RETURN) = qc::VR_FFX_2HActionName (action).id ();
	int wname = bi::sprintf (qstr::s_s, t0, F (OFS_RETURN)).id ();
	// both hands emptied, the weapon in the main hand, the view level
	if (G->vr_ffx_s == 0.0f)
	{
		qc::VR_FFX_MakeBare (p);
		// (the quick grenade's)
		QSETF (p, fld::ammo_rockets, 326283, 10.0f);
		bi::localcmd (qstr::impulse_150_nl_impulse_170_nl);
		bi::localcmd (Str (weapon == 2.0f ? qstr::impulse_167_nl.id ()
		                                  : (weapon != 0.0f ? qstr::impulse_152_nl.id () : qstr::impulse_160_nl.id ())));
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_0_g, E (p)->origin.x, E (p)->origin.y, E (p)->origin.z, E (p)->v_angle.y));
		G->vr_ffx_frames = 0.0f;
		if (weapon != 0.0f)
		{
			bi::localcmd (qstr::vr_2h_angle_threshold_1_nl);
		}
		qc::VR_FFX_To (1.0f, 10.0f);
		QCPP_LEAVE ();
		return;
	}
	// until the off hand holds its grip, then (the threshold back) a second to settle
	if (G->vr_ffx_s == 1.0f)
	{
		if (bi::weaponanygrip (p, qk::cVR_OffHand) != 0.0f)
		{
			if (weapon != 0.0f)
			{
				bi::localcmd (qstr::reset_vr_2h_angle_threshold_nl);
			}
			qc::VR_FFX_To (2.0f, weapon != 0.0f ? 4.0f : 72.0f);
		}
		QCPP_LEAVE ();
		return;
	}
	// the action
	if (G->vr_ffx_s == 2.0f)
	{
		if (bi::weaponanygrip (p, qk::cVR_OffHand) == 0.0f)
		{
			bi::sprintf (qstr::s_the_off_hand_let_go, wname);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			qc::VR_FFX_To (6.0f, 0.0f);
			QCPP_LEAVE ();
			return;
		}
		bi::weaponanygrip (p, qk::cVR_OffHand);
		bi::sprintf (qstr::s_the_off_hand_holds_the, wname, F (OFS_RETURN));
		qc::VR_Test_Check (1.0f, Str (QI (F (OFS_RETURN))));
		G->vr_ffx_rel = rel;
		G->vr_ffx_relPrev = rel;
		G->vr_ffx_gripGone = 0.0f;
		G->vr_ffx_stepMost = 0.0f;
		G->vr_ffx_frames = 0.0f;
		G->vr_ffx_flewAt = 0.0f;
		G->vr_ffx_shotsLeft = 0.0f;
		G->vr_ffx_actAt = G->time;
		if (action == 0.0f)
		{
			int oldself = G->self.ofs ();
			G->vr_ffx_item = Ent (bi::spawn ().ofs ());
			glm::vec3 v4 = E (p)->origin;
			glm::vec3 v7 = qc::VR_FFX_Ahead (p) * 64.0f;
			bi::setorigin (G->vr_ffx_item, v4 + v7);
			QSETI (G->vr_ffx_item, fld::model, 326384, qstr::progs_vr_brick1_mdl.id ());
			G->self = G->vr_ffx_item;
			qc::vr_debris_piece (game::self ());
			G->self = Ent (oldself);
			qc::VR_FFX_LookAt (p, G->vr_ffx_item);
			bi::localcmd (qstr::vr_flat_fg_press_nl_screenshot);
			G->vr_ffx_shotsLeft = 8.0f;
		}
		else
		{
			bi::localcmd (qstr::vr_flat_shove_now_nl);
			// (its drawn hand's most a frame from here: the next report's)
		}
		bi::localcmd (qstr::vr_flat_fg_report_nl);
		qc::VR_FFX_To (3.0f, 0.0f);
		QCPP_LEAVE ();
		return;
	}
	// each frame: E until the brick flies, the others over the window
	if (G->vr_ffx_s == 3.0f)
	{
		G->vr_ffx_frames = G->vr_ffx_frames + 1.0f;
		G->vr_ffx_stepMost = qbi::max_ (G->vr_ffx_stepMost, qbi::vlen (rel - G->vr_ffx_relPrev));
		G->vr_ffx_relPrev = rel;
		if (!G->vr_ffx_gripGone && (bi::weaponanygrip (p, qk::cVR_OffHand) == 0.0f))
		{
			G->vr_ffx_gripGone = G->time;
		}
		if ((G->vr_ffx_shotsLeft > 0.0f) && (qc::mod (G->vr_ffx_frames, 4.0f) == 0.0f))
		{
			bi::localcmd (qstr::screenshot_nl);
			G->vr_ffx_shotsLeft = G->vr_ffx_shotsLeft - 1.0f;
		}
		if ((action == 0.0f) && (E (G->vr_ffx_item)->fg_state == 1.0f) && (E (G->vr_ffx_item)->fg_player == p))
		{
			G->vr_ffx_flewAt = G->time;
			G->vr_ffx_flewHand = E (G->vr_ffx_item)->fg_hand;
			G->vr_ffx_offAtFlight = qbi::vlen (rel - G->vr_ffx_rel);
			qc::VR_FFX_To (4.0f, 0.0f);
		}
		else if (action == 0.0f)
		{
			heldUpToGrab (p, G->vr_ffx_item);
		}
		if ((action != 0.0f) && (G->vr_ffx_frames >= qk::VR_FFX_2H_WINDOW))
		{
			qc::VR_FFX_To (4.0f, 0.0f);
		}
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ffx_s == 4.0f)
	{
		float gone = G->vr_ffx_gripGone != 0.0f ? G->vr_ffx_gripGone - G->vr_ffx_actAt : -1.0f;
		bi::bprint (bi::sprintf (qstr::flatfg2h_s_grip_let_go_g, wname, gone, G->vr_ffx_stepMost));
		if (action == 0.0f)
		{
			bi::bprint (
			    bi::sprintf (qstr::the_brick_flew_at_g_s, G->vr_ffx_flewAt - G->vr_ffx_actAt, G->vr_ffx_offAtFlight));
		}
		bi::bprint (qstr::nl);
		// (the drawn off hand's most a frame since the action: the script reads it)
		bi::localcmd (qstr::vr_flat_fg_report_nl);
		if (!QI (weapon))
		{
			game::ref (G->vr_ffx_gunStep, action) = G->vr_ffx_stepMost;
		}
		if (weapon != 0.0f)
		{
			t0 = game::at (G->vr_ffx_gunStep, action) + 1.0f;
			ternary_77513 = qbi::max_ (qk::VR_FFX_STEP_MOST, t0);
		}
		else
		{
			ternary_77513 = action == 0.0f ? qk::VR_FFX_STEP_MOST : 1000.0f;
		}
		float most = ternary_77513;
		t0 = G->vr_ffx_gripGone > 0.0f;
		bi::sprintf (qstr::s_the_off_hand_lets_go, wname, gone);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->vr_ffx_stepMost <= most;
		bi::sprintf (qstr::s_eased_off_it_no_jump, wname, G->vr_ffx_stepMost, most);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (action == 0.0f)
		{
			float need = qbi::cvar_hget (G->cvarh_vr_flat_fg_turn_time) + qbi::cvar_hget (G->cvarh_vr_flat_fg_detach_time);
			float took = G->vr_ffx_flewAt - G->vr_ffx_actAt;
			t0 = G->vr_ffx_flewHand == qk::cVR_OffHand;
			bi::sprintf (qstr::s_the_grab_goes_to_the, wname, G->vr_ffx_flewHand);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = (G->vr_ffx_gripGone > 0.0f) && (G->vr_ffx_gripGone < G->vr_ffx_flewAt);
			bi::sprintf (qstr::s_the_grip_let_go_before,
			             wname,
			             G->vr_ffx_gripGone != 0.0f ? G->vr_ffx_flewAt - G->vr_ffx_gripGone : 0.0f);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = G->vr_ffx_offAtFlight > 8.0f;
			bi::sprintf (qstr::s_and_the_hand_off_it, wname, G->vr_ffx_offAtFlight);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = took >= (need - 0.0199999996f);
			bi::sprintf (qstr::s_the_brick_flies_after_the, wname, took, need);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			float turn = qbi::cvar_hget (G->cvarh_vr_flat_fg_turn_time);
			float offFor = G->vr_ffx_gripGone != 0.0f ? G->vr_ffx_flewAt - G->vr_ffx_gripGone : -1.0f;
			t0 = offFor >= (turn - 0.0199999996f);
			bi::sprintf (qstr::s_the_pull_starts_g_s, wname, offFor, turn);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		qc::VR_FFX_To (5.0f, 0.0f);
		QCPP_LEAVE ();
		return;
	}
	// the action finished (the brick caught and dropped, impulse 47), then a second to settle
	if (G->vr_ffx_s == 5.0f)
	{
		if (action == 0.0f)
		{
			int t90 = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
			t0 = t90 != G->vr_ffx_item.ofs ();
			if (QI (t0))
			{
				int t91 = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs ();
				t1 = t91 != G->vr_ffx_item.ofs ();
			}
			if (t0 && t1)
			{
				QCPP_LEAVE ();
				return;
			}
			bi::localcmd (qstr::impulse_47_nl);
		}
		qc::VR_FFX_To (6.0f, 72.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ffx_s == 6.0f)
	{
		// if(vr_ffx_case + 1 < VR_FFX_2H_ACTIONS * VR_FFX_2H_WEAPONS)
		if ((G->vr_ffx_case + 1.0f) < 6.0f)
		{
			G->vr_ffx_case = G->vr_ffx_case + 1.0f;
			qc::VR_FFX_To (0.0f, 0.0f);
			QCPP_LEAVE ();
			return;
		}
		bi::localcmd (qstr::impulse_150_nl_impulse_170_nl);
		qc::VR_Test_Verdict ();
		G->vr_ffx_on = 0.0f;
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		QCPP_LEAVE ();
		return;
	}
	QCPP_LEAVE ();
	return;
}

// vr_flatitems_test.qc:1117
float VR_FFX_RouteHolds (float c, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_RouteHolds);
	float ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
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
	if (c == 2.0f)
	{
		return 2.0f;
	}
	if (c == 3.0f)
	{
		return 1.0f;
	}
	if (c == 4.0f)
	{
		if (h == qk::cVR_MainHand)
		{
			ternary_77503 = 2.0f;
			return ternary_77503;
		}
		ternary_77503 = 0.0f;
		return ternary_77503;
	}
	if (c == 5.0f)
	{
		if (h == qk::cVR_MainHand)
		{
			ternary_77504 = 1.0f;
			return ternary_77504;
		}
		ternary_77504 = 0.0f;
		return ternary_77504;
	}
	if (h == qk::cVR_MainHand)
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
	int oldself = G->self.ofs ();
	G->self = p;
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float hand = h == 0.0f ? qk::cVR_OffHand : qk::cVR_MainHand;
		float what = qc::VR_FFX_RouteHolds (G->vr_ffx_case, hand);
		// VRGiveEntWeapon(p, hand, what == 1 ? WID_SHOTGUN : WID_FIST, 0, what == 1 ? WeaponIdToBaseClipSize(WID_SHOTGUN) : 0);
		float ternary_77505 = what == 1.0f ? WID_SHOTGUN : 0.0f;
		qc::VRGiveEntWeapon (p, hand, ternary_77505, 0.0f, what == 1.0f ? qc::WeaponIdToBaseClipSize (WID_SHOTGUN) : 0.0f);
		qc::W_SetCurrentAmmoFor (game::self (), hand);
		h = h + 1.0f;
	}
	G->self = Ent (oldself);
	p.set (&qfields::ammo_shells, 50.0f);
	h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float pHand = h == 0.0f ? qk::cVR_OffHand : qk::cVR_MainHand;
		if (qc::VR_FFX_RouteHolds (G->vr_ffx_case, pHand) != 2.0f)
		{
		}
		else
		{
			int b = bi::spawn ().ofs ();
			bi::setorigin (Ent (b), (E (p)->handpos * float (pHand != 0.0f)) + (E (p)->offhandpos * float (pHand == 0.0f)));
			Ent (b).set (&qfields::model, qstr::progs_vr_brick1_mdl);
			G->self = Ent (b);
			qc::vr_debris_piece (game::self ());
			G->self = p;
			qc::VR_Carry_Start (p, pHand, Ent (b));
			G->self = Ent (oldself);
			if (pHand == qk::cVR_MainHand)
			{
				G->vr_ffx_item = Ent (b);
			}
			else
			{
				G->vr_ffx_item2 = Ent (b);
			}
		}
		h = h + 1.0f;
	}
}

// vr_flatitems_test.qc:1172
void VR_FFX_RouteDrop (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_RouteDrop);
	float ternary;
	int ternary_77504;
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		// float hand = h == 0 ? cVR_OffHand : cVR_MainHand;
		if (h == 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = qk::cVR_MainHand;
		}
		float hand = ternary;
		if (hand == qk::cVR_MainHand)
		{
			ternary_77504 = G->vr_ffx_item.ofs ();
		}
		else
		{
			ternary_77504 = G->vr_ffx_item2.ofs ();
		}
		int b = ternary_77504;
		if (b == G->world.ofs ())
		{
		}
		else
		{
			if (qc::VR_Carry_Held (p, hand).ofs () == b)
			{
				qc::VR_Hand_Release (p, hand, qstr::test);
				qc::VR_Carry_Loose (Ent (b));
			}
			bi::remove (Ent (b));
		}
		h = h + 1.0f;
	}
	G->vr_ffx_item = G->world;
	G->vr_ffx_item2 = G->world;
}

// vr_flatitems_test.qc:1195
void VR_FFX_RouteCheck (Ent, float rmb, float bits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_RouteCheck);
	float m = qc::VR_FFX_RouteHolds (G->vr_ffx_case, qk::cVR_MainHand);
	float o = qc::VR_FFX_RouteHolds (G->vr_ffx_case, qk::cVR_OffHand);
	float t0 = qc::VR_FFX_HoldName (m).bits ();
	I (OFS_RETURN) = qc::VR_FFX_HoldName (o).id ();
	int what = bi::sprintf (qstr::s_right_s_left_s, t0, F (OFS_RETURN), rmb != 0.0f ? qstr::rmb.id () : qstr::lmb.id ()).id ();
	float aims = ((m == 1.0f) && (o == 0.0f)) || ((m == 0.0f) && (o == 1.0f));
	float wantMain = rmb != 0.0f ? 0.0f : !(aims && (o == 1.0f));
	int ternary_77510 = rmb != 0.0f ? QI (!aims) : QI (aims && (o == 1.0f));
	float wantOff = QF (ternary_77510);
	float gotMain = qc::VR_FFX_Bit (bits, rmb != 0.0f ? 4.0f : 1.0f);
	float gotOff = qc::VR_FFX_Bit (bits, rmb != 0.0f ? 8.0f : 2.0f);
	t0 = (gotMain == wantMain) && (gotOff == wantOff);
	bi::sprintf (qstr::s_acts_with_the_s_routing,
	             what,
	             wantMain != 0.0f ? qstr::right_hand.id ()
	                              : (wantOff != 0.0f ? qstr::left_hand.id () : qstr::neither_hand.id ()),
	             gotMain,
	             gotOff,
	             bits);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->vr_ffx_b0 == wantMain) && float (G->vr_ffx_b3 == wantOff);
	bi::sprintf (qstr::s_the_server_s_triggers_main, what, G->vr_ffx_b0, G->vr_ffx_b3);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	if (rmb != 0.0f)
	{
		t0 = qc::VR_FFX_Bit (bits, 16.0f) == aims && qc::VR_FFX_Bit (bits, 32.0f) == aims;
		int ternary_77517 = aims != 0.0f ? qstr::comes_up.id () : qstr::stays_down.id ();
		float t1 = qc::VR_FFX_Bit (bits, 16.0f);
		F (OFS_RETURN) = qc::VR_FFX_Bit (bits, 32.0f);
		bi::sprintf (qstr::s_the_ironsight_s_aims_g, what, ternary_77517, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float hand = h == 0.0f ? qk::cVR_OffHand : qk::cVR_MainHand;
		float acts = hand == qk::cVR_MainHand ? wantMain : wantOff;
		float what2 = hand == qk::cVR_MainHand ? m : o;
		float punched = qc::VR_FFX_Bit (bits, hand == qk::cVR_MainHand ? 64.0f : 128.0f);
		float want = acts && (what2 != 1.0f);
		// VR_Test_Check(punched == want, sprintf("%s: the %s hand (%s) %s (punched %g)", what, hand == cVR_MainHand ? "right" : "left",
		t0 = punched == want;
		int ternary_77528 = hand == qk::cVR_MainHand ? qstr::right.id () : qstr::left.id ();
		I (OFS_RETURN) = qc::VR_FFX_HoldName (what2).id ();
		bi::sprintf (qstr::s_the_s_hand_s_s,
		             what,
		             ternary_77528,
		             F (OFS_RETURN),
		             want != 0.0f ? qstr::strikes.id () : qstr::does_not_strike.id (),
		             punched);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		h = h + 1.0f;
	}
}

// vr_flatitems_test.qc:1230
void VR_FFX_Route (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Route);
	if (G->vr_ffx_s == 0.0f)
	{
		if (G->vr_ffx_case >= qk::VR_FFX_ROUTE_CASES)
		{
			qc::VR_Test_Verdict ();
			G->vr_ffx_on = 0.0f;
			bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
			return;
		}
		qc::VR_FFX_RouteSetup (p);
		// (half a second: the hands' stats, the props drawn in them)
		qc::VR_FFX_To (1.0f, 36.0f);
		return;
	}
	// the probe's punch counts from here; then the button down
	if ((G->vr_ffx_s == 1.0f) || (G->vr_ffx_s == 5.0f))
	{
		bi::localcmd (Str (
		    G->vr_ffx_s == 1.0f ? qstr::vr_flat_route_probe_start_nl.id () : qstr::vr_flat_route_probe_start_nl_2.id ()));
		qc::VR_FFX_To (G->vr_ffx_s + 1.0f, 4.0f);
		return;
	}
	// the server's triggers; then (RMB) the ironsight's travel
	if ((G->vr_ffx_s == 2.0f) || (G->vr_ffx_s == 6.0f))
	{
		// vr_ffx_b0 = VRGetEntFireButtonPressed(p, cVR_MainHand) ? 1 : 0;
		G->vr_ffx_b0 = (E (p)->button0 + (E (p)->button3 * 0.0f)) != 0.0f ? 1.0f : 0.0f;
		// vr_ffx_b3 = VRGetEntFireButtonPressed(p, cVR_OffHand) ? 1 : 0;
		G->vr_ffx_b3 = ((E (p)->button0 * 0.0f) + E (p)->button3) != 0.0f ? 1.0f : 0.0f;
		qc::VR_FFX_To (G->vr_ffx_s + 1.0f, G->vr_ffx_s == 2.0f ? 20.0f : 0.0f);
		return;
	}
	// the probe, read the frame after it ran
	if ((G->vr_ffx_s == 3.0f) || (G->vr_ffx_s == 7.0f))
	{
		bi::localcmd (qstr::vr_flat_route_probe_nl);
		qc::VR_FFX_To (G->vr_ffx_s + 1.0f, 2.0f);
		return;
	}
	if ((G->vr_ffx_s == 4.0f) || (G->vr_ffx_s == 8.0f))
	{
		float bits = qbi::cvar_hget (G->cvarh_vr_flat_route_seen);
		bi::localcmd (Str (G->vr_ffx_s == 4.0f ? qstr::offhandattack_nl_2.id () : qstr::attack_nl.id ()));
		qc::VR_FFX_RouteCheck (p, float (G->vr_ffx_s == 4.0f), bits);
		qc::VR_FFX_To (G->vr_ffx_s == 4.0f ? 5.0f : 9.0f, 108.0f);
		return;
	}
	if (G->vr_ffx_s == 9.0f)
	{
		qc::VR_FFX_RouteDrop (p);
		G->vr_ffx_case = G->vr_ffx_case + 1.0f;
		qc::VR_FFX_To (0.0f, 4.0f);
		return;
	}
}

// vr_flatitems_test.qc:1294
void VR_FFX_Grenade (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Grenade);
	float t0;
	int g_ = G->vr_ffx_gren.ofs ();
	int what = G->vr_ffx_case == 0.0f ? qstr::the_dud.id () : qstr::the_ogre_s_live_grenade.id ();
	if (G->vr_ffx_s == 0.0f)
	{
		if (G->vr_ffx_case >= qk::VR_FFX_GREN_CASES)
		{
			qc::VR_Test_Verdict ();
			G->vr_ffx_on = 0.0f;
			bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
			return;
		}
		// (the shotgun in the main hand: the off hand catches)
		bi::localcmd (qstr::impulse_154_nl);
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_35_g, E (p)->origin.x, E (p)->origin.y, E (p)->origin.z, E (p)->v_angle.y));
		qc::VR_FFX_To (1.0f, 36.0f);
		return;
	}
	// the grenade on the floor where he looks
	if (G->vr_ffx_s == 1.0f)
	{
		bi::makeforward (E (p)->v_angle);
		QSETV (OFS_RETURN, qc::VRGetHeadPos (p));
		glm::vec3 v0 = QV (OFS_RETURN);
		QSETV (OFS_RETURN, qc::VRGetHeadPos (p));
		bi::traceline (v0, QV (OFS_RETURN) + (G->v_forward * 200.0f), 1.0f, p);
		glm::vec3 at = (G->trace_endpos - (G->v_forward * 2.0f)) + glm::vec3 (0.0f, 0.0f, 2.0f);
		if (G->vr_ffx_case == 0.0f)
		{
			g_ = qc::VR_HandGrenade_Make (G->world, WID_GRENADE_LAUNCHER, qk::AID_ROCKETS, at, glm::vec3 (0.0f, 0.0f, 0.0f))
			         .ofs ();
		}
		else
		{
			g_ = bi::spawn ().ofs ();
			Ent (g_).set (&qfields::classname, qstr::grenade);
			Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
			Ent (g_).set (&qfields::solid, qk::SOLID_BBOX);
			Ent (g_).set (&qfields::touch, game::Fn (fnum::OgreGrenadeTouch));
			Ent (g_).set (&qfields::nextthink, G->time + 6.0f);
			Ent (g_).set (&qfields::think, game::Fn (fnum::OgreGrenadeExplode));
			bi::setmodel (Ent (g_), qstr::progs_grenade_mdl);
			bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::setorigin (Ent (g_), at);
			qc::VR_Grenade_Make (Ent (g_), game::Fn (fnum::OgreGrenadeExplode), 6.0f, 0.0f);
		}
		G->vr_ffx_gren = Ent (g_);
		qc::VR_FFX_To (2.0f, 2.0f);
		return;
	}
	if (G->vr_ffx_s == 2.0f)
	{
		F (OFS_RETURN) = qc::VR_HandGrenade_Armed (Ent (g_));
		bi::sprintf (qstr::s_is_a_catchable_grenade_armed, what, F (OFS_RETURN));
		qc::VR_Test_Check (E (g_)->vr_grenade, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::vr_flat_fg_press_nl);
		qc::VR_FFX_To (3.0f, 0.0f);
		return;
	}
	// caught
	if (G->vr_ffx_s == 3.0f)
	{
		if (qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs () == g_)
		{
			// (the quick grenade's frame, and its stat)
			qc::VR_FFX_To (4.0f, 2.0f);
		}
		return;
	}
	float want = G->vr_ffx_case == 0.0f ? qk::VR_FLATGREN_HELD : qk::VR_FLATGREN_ARMED;
	if (G->vr_ffx_s == 4.0f)
	{
		t0 = (E (p)->vr_flatgren_phase == want) && (E (p)->vr_flatgren_hand == qk::cVR_OffHand) &&
		     (E (p)->vr_flatgren_ent.ofs () == g_);
		bi::sprintf (qstr::s_force_grabbed_the_off_hand, what, E (p)->vr_flatgren_phase, want, E (p)->vr_flatgren_hand);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (p)->vr_flatgren == E (p)->vr_flatgren_phase;
		bi::sprintf (qstr::its_stat_g_the_off_hand, E (p)->vr_flatgren);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->vr_ffx_case == 0.0f)
		{
			bi::localcmd (qstr::offhandattack_nl);
			qc::VR_FFX_To (5.0f, 3.0f);
			return;
		}
		qc::VR_FFX_To (7.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 5.0f)
	{
		bi::localcmd (qstr::offhandattack_nl_2);
		qc::VR_FFX_To (6.0f, 3.0f);
		return;
	}
	if (G->vr_ffx_s == 6.0f)
	{
		t0 = qc::VR_HandGrenade_Armed (Ent (g_)) && (E (p)->vr_flatgren_phase == qk::VR_FLATGREN_ARMED);
		F (OFS_RETURN) = qc::VR_HandGrenade_Armed (Ent (g_));
		bi::sprintf (qstr::s_rmb_armed_it_armed_g, what, F (OFS_RETURN), E (p)->vr_flatgren_phase);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_FFX_To (7.0f, 0.0f);
		return;
	}
	if (G->vr_ffx_s == 7.0f)
	{
		bi::localcmd (qstr::offhandattack_nl);
		qc::VR_FFX_To (8.0f, 30.0f);
		return;
	}
	if (G->vr_ffx_s == 8.0f)
	{
		t0 = E (p)->vr_flatgren_phase == qk::VR_FLATGREN_WIND;
		bi::sprintf (qstr::s_rmb_held_winds_up_the, what, E (p)->vr_flatgren_phase);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_ffx_thrown = G->vr_flatgren_thrown;
		bi::localcmd (qstr::offhandattack_nl_2);
		qc::VR_FFX_To (9.0f, 0.0f);
		return;
	}
	// thrown
	if (G->vr_ffx_s == 9.0f)
	{
		if (G->vr_flatgren_thrown > G->vr_ffx_thrown)
		{
			t0 = (G->vr_flatgren_last.ofs () == g_) && (qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs () != g_);
			bi::sprintf (qstr::s_let_go_thrown_0f_u, what, G->vr_flatgren_lastspeed);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			G->vr_ffx_case = G->vr_ffx_case + 1.0f;
			// (it goes off away from him; the hand back)
			qc::VR_FFX_To (0.0f, 108.0f);
		}
		return;
	}
}

// vr_flatitems_test.qc:1431
void VR_FFX_GuideGrenade (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideGrenade);
	glm::vec3 palmDir = qc::VR_Grenade_PalmDir (p, qk::cVR_OffHand);
	// vector palm = VRGetEntHandPos(p, cVR_OffHand) + palmDir * VR_GREN_PALM;
	glm::vec3 v4 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
	glm::vec3 palm = v4 + (palmDir * qk::VR_GREN_PALM);
	int g_ = bi::spawn ().ofs ();
	Ent (g_).set (&qfields::classname, qstr::grenade);
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (g_).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (g_).set (&qfields::touch, game::Fn (fnum::OgreGrenadeTouch));
	Ent (g_).set (&qfields::nextthink, G->time + 6.0f);
	Ent (g_).set (&qfields::think, game::Fn (fnum::OgreGrenadeExplode));
	bi::setmodel (Ent (g_), qstr::progs_grenade_mdl);
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (g_), palm + (palmDir * 3.0f));
	qc::VR_Grenade_Make (Ent (g_), game::Fn (fnum::OgreGrenadeExplode), 6.0f, 0.0f);
	Ent (g_).set (&qfields::vr_gren_made, G->time - 1.0f);
	// (not the physics' body: it stays where it is put, its velocity kept)
	Ent (g_).set (&qfields::vr_rigid, 0.0f);
	// (its solid kept: the palm's sweep finds it, findradius)
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_NONE);
	// (inside his box by a hand at rest: no hit on him; the palm's sweep alone, VR_Grenade_CatchCheck)
	Ent (g_).set (&qfields::touch, game::Fn (fnum::SUB_Null));
	Ent (g_).set (&qfields::velocity, palmDir * -300.0f);
	G->vr_ffx_guideGren = Ent (g_);
}

// vr_flatitems_test.qc:1456
float VR_FFX_GuideMet (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideMet);
	int g_ = G->vr_ffx_guideGren.ofs ();
	return (g_ != G->world.ofs ()) &&
	       ((E (g_)->vr_gren_trap == p) || (qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs () == g_));
}

// vr_flatitems_test.qc:1463
void VR_FFX_GuideTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideTouch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	G->vr_ffx_guideHit = 1.0f;
	if (G->vr_ffx_guideGren == self)
	{
		G->vr_ffx_guideGren = G->world;
	}
	bi::remove (self);
}

// vr_flatitems_test.qc:1479
void VR_FFX_GuideThrowAt (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideThrowAt);
	glm::vec3 head = qc::VRGetHeadPos (p);
	bi::makevectors (E (p)->v_angle);
	glm::vec3 from = head + (G->v_forward * 90.0f);
	int g_ = bi::spawn ().ofs ();
	Ent (g_).set (&qfields::classname, qstr::grenade);
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (g_).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (g_).set (&qfields::nextthink, G->time + 6.0f);
	Ent (g_).set (&qfields::think, game::Fn (fnum::OgreGrenadeExplode));
	bi::setmodel (Ent (g_), qstr::progs_grenade_mdl);
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (g_), from);
	qc::VR_Grenade_Make (Ent (g_), game::Fn (fnum::OgreGrenadeExplode), 6.0f, 0.0f);
	// (old enough to catch)
	Ent (g_).set (&qfields::vr_gren_made, G->time - 1.0f);
	Ent (g_).set (&qfields::vr_rigid, 0.0f);
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (g_).set (&qfields::touch, game::Fn (fnum::VR_FFX_GuideTouch));
	float flight = 0.200000003f;
	Ent (g_).set (&qfields::velocity,
	              (qbi::normalize (head - from) * 450.0f) +
	                  (glm::vec3 (0.0f, 0.0f, 1.0f) * ((qbi::cvar_hget (G->cvarh_sv_gravity) * flight) * 0.5f)));
	G->vr_ffx_guideGren = Ent (g_);
	G->vr_ffx_guideHit = 0.0f;
}

// vr_flatitems_test.qc:1505
void VR_FFX_GuideDrop (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideDrop);
	int g_ = G->vr_ffx_guideGren.ofs ();
	G->vr_ffx_guideGren = G->world;
	if (g_ == G->world.ofs ())
	{
		return;
	}
	if (qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs () == g_)
	{
		const SelfScope selfScope (p);
		qc::VR_Carry_Release (qk::cVR_OffHand, Ent (g_));
	}
	bi::remove (Ent (g_));
}

// vr_flatitems_test.qc:1523
void VR_FFX_GuideNext (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_GuideNext);
	qc::VR_FFX_GuideDrop (p);
	G->vr_ffx_case = G->vr_ffx_case + 1.0f;
	qc::VR_FFX_To (0.0f, 10.0f);
}

// vr_flatitems_test.qc:1530
void VR_FFX_Guide (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FFX_Guide);
	float t1 = F (85921); // (read before written on a path: the VM's slot)
	float catches, t0;
	int ternary, ternary_77502;
	if (G->vr_ffx_case == 0.0f)
	{
		ternary = qstr::the_quick_grenade_wound_up_by.id ();
	}
	else
	{
		if (G->vr_ffx_case == 1.0f)
		{
			ternary_77502 = qstr::the_axe_wound_up_by_b.id ();
		}
		else
		{
			ternary_77502 = G->vr_ffx_case == 2.0f
			                    ? qstr::no_b_then_h.id ()
			                    : (G->vr_ffx_case == 3.0f ? qstr::h_pressed_too_early.id ()
			                                              : (G->vr_ffx_case == 4.0f ? qstr::thrown_at_him_h_as_it.id ()
			                                                                        : qstr::thrown_at_him_no_h.id ()));
		}
		ternary = ternary_77502;
	}
	int what = ternary;
	if (G->vr_ffx_s == 0.0f)
	{
		if (G->vr_ffx_case >= qk::VR_FFX_GUIDE_CASES)
		{
			qc::VR_Test_Verdict ();
			G->vr_ffx_on = 0.0f;
			bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
			return;
		}
		bi::localcmd (
		    bi::sprintf (qstr::setpos_g_g_g_0_g, E (p)->origin.x, E (p)->origin.y, E (p)->origin.z, E (p)->v_angle.y));
		G->vr_ffx_guideCount = G->vr_flatcatch_count;
		if (G->vr_ffx_case >= 1.0f)
		{
			// (the axe in the main hand)
			bi::localcmd (qstr::impulse_152_nl);
			qc::VR_FFX_To (2.0f, 40.0f);
			return;
		}
		bi::localcmd (qstr::give_r_10_nl_vr_mock);
		qc::VR_FFX_To (1.0f, 2.0f);
		return;
	}
	if (G->vr_ffx_s == 1.0f)
	{
		bi::localcmd (qstr::vr_mock_key_g_up_nl);
		if (E (p)->vr_flatgren_phase == qk::VR_FLATGREN_HELD)
		{
			qc::VR_FFX_To (2.0f, 10.0f);
		}
		return;
	}
	// B down (cases 0, 1)
	if (G->vr_ffx_s == 2.0f)
	{
		if (G->vr_ffx_case <= 1.0f)
		{
			bi::localcmd (qstr::vr_mock_key_b_down_nl);
		}
		qc::VR_FFX_To (3.0f, 0.0f);
		return;
	}
	// wound up (or no B): the guiding pose's wind-up time and more
	if (G->vr_ffx_s == 3.0f)
	{
		if ((G->vr_ffx_case >= 2.0f) || (E (p)->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND) ||
		    (E (p)->vr_flatgren_phase == qk::VR_FLATGREN_WIND))
		{
			qc::VR_FFX_To (4.0f, 30.0f);
		}
		return;
	}
	if (G->vr_ffx_s == 4.0f)
	{
		{
			const SelfScope selfScope (p);
			I (OFS_RETURN) = qc::VR_Blow (game::self (), qk::cVR_OffHand).ofs ();
			catches = qc::VR_Grenade_HandCatches (game::self (), qk::cVR_OffHand, Ent (QI (F (OFS_RETURN))));
		}
		float guides = qc::VR_FlatThrow_Guides (p, qk::cVR_OffHand);
		if (G->vr_ffx_case <= 1.0f)
		{
			t0 = guides && (!catches);
			bi::sprintf (qstr::s_the_free_off_hand_guides, what, guides, catches);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = (!guides) && (!catches);
			bi::sprintf (qstr::s_before_h_the_free_off, what, guides, catches);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_ffx_case == 3.0f)
		{
			bi::localcmd (qstr::vr_mock_key_h_down_nl);
			qc::VR_FFX_To (7.0f, 2.0f);
			return;
		}
		if (G->vr_ffx_case >= 4.0f)
		{
			qc::VR_FFX_GuideThrowAt (p);
			qc::VR_FFX_To (G->vr_ffx_case == 4.0f ? 13.0f : 8.0f, G->vr_ffx_case == 4.0f ? 0.0f : 2.0f);
			return;
		}
		qc::VR_FFX_GuideGrenade (p);
		qc::VR_FFX_To (5.0f, 4.0f);
		return;
	}
	// (case 4) H pressed as it comes near: inside H's window (vr_flat_grab_catch_window, his 0.1 s)
	if (G->vr_ffx_s == 13.0f)
	{
		int tg = G->vr_ffx_guideGren.ofs ();
		float lead = ((450.0f * qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_grab_catch_window), 0.0500000007f, 1.0f)) * 0.5f) +
		             16.0f;
		t1 = !G->vr_ffx_guideHit;
		t0 = (tg != G->world.ofs ()) && t1;
		if (QI (t0))
		{
			glm::vec3 v0 = E (tg)->origin;
			t1 = qbi::vlen (v0 - qc::VRGetHeadPos (p)) > lead;
		}
		if (t0 && t1 && ((G->time - G->vr_ffx_t0) < 1.0f))
		{
			return;
		}
		bi::localcmd (qstr::vr_mock_key_h_down_nl);
		qc::VR_FFX_To (8.0f, 2.0f);
		return;
	}
	if (G->vr_ffx_s == 5.0f)
	{
		float met = qc::VR_FFX_GuideMet (p);
		if (G->vr_ffx_case >= 2.0f)
		{
			t0 = !met;
			bi::sprintf (qstr::s_an_ogre_s_grenade_into, what);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			if (G->vr_ffx_case == 3.0f)
			{
				qc::VR_FFX_GuideNext (p);
				return;
			}
			// (case 2: now H)
			bi::localcmd (qstr::vr_mock_key_h_down_nl);
			qc::VR_FFX_To (9.0f, 2.0f);
			return;
		}
		t0 = !met;
		bi::sprintf (qstr::s_an_ogre_s_grenade_into_2, what);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (!QI (met))
		{
			bi::remove (G->vr_ffx_guideGren);
		}
		G->vr_ffx_guideGren = G->world;
		// (thrown)
		bi::localcmd (qstr::vr_mock_key_b_up_nl);
		qc::VR_FFX_To (6.0f, 0.0f);
		return;
	}
	// the throw over
	if (G->vr_ffx_s == 6.0f)
	{
		if (!E (p)->vr_flatthrow_phase && !E (p)->vr_flatgren_phase)
		{
			G->vr_ffx_case = G->vr_ffx_case + 1.0f;
			qc::VR_FFX_To (0.0f, 20.0f);
		}
		return;
	}
	// (case 3) H up; its window goes by
	if (G->vr_ffx_s == 7.0f)
	{
		bi::localcmd (qstr::vr_mock_key_h_up_nl);
		qc::VR_FFX_To (10.0f, 0.0f);
		return;
	}
	// (case 3) the window shut: the grenade at the palm
	if (G->vr_ffx_s == 10.0f)
	{
		if (!QI (E (p)->vr_flatcatch_until))
		{
			qc::VR_FFX_GuideGrenade (p);
			qc::VR_FFX_To (5.0f, 4.0f);
		}
		return;
	}
	// (case 2) H up
	if (G->vr_ffx_s == 9.0f)
	{
		bi::localcmd (qstr::vr_mock_key_h_up_nl);
		qc::VR_FFX_To (12.0f, 0.0f);
		return;
	}
	// (case 2) taken in H's window
	if (G->vr_ffx_s == 12.0f)
	{
		float took = qc::VR_FFX_GuideMet (p);
		if (!took && ((G->time - G->vr_ffx_t0) < 0.300000012f))
		{
			return;
		}
		bi::sprintf (qstr::s_h_pressed_the_grenade_at, what, G->vr_flatcatch_count - G->vr_ffx_guideCount);
		qc::VR_Test_Check (took, Str (QI (F (OFS_RETURN))));
		qc::VR_FFX_GuideNext (p);
		return;
	}
	// (cases 4, 5) thrown at him; H up
	if (G->vr_ffx_s == 8.0f)
	{
		if (G->vr_ffx_case == 4.0f)
		{
			bi::localcmd (qstr::vr_mock_key_h_up_nl);
		}
		qc::VR_FFX_To (11.0f, 0.0f);
		return;
	}
	// (cases 4, 5) it arrives: caught, or it meets him
	if (G->vr_ffx_s == 11.0f)
	{
		t0 = G->vr_ffx_guideGren != G->world;
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
			t1 = I (OFS_RETURN) == G->vr_ffx_guideGren.ofs ();
		}
		float held = t0 && t1;
		if ((!held) && !G->vr_ffx_guideHit && ((G->time - G->vr_ffx_t0) < 1.0f))
		{
			return;
		}
		float caught = G->vr_flatcatch_count - G->vr_ffx_guideCount;
		if (G->vr_ffx_case == 4.0f)
		{
			t0 = (held && (!G->vr_ffx_guideHit)) && (caught <= 1.0f);
			bi::sprintf (qstr::s_caught_by_the_off_hand, what, held, G->vr_ffx_guideHit, caught);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = ((!held) && G->vr_ffx_guideHit) && (caught == 0.0f);
			bi::sprintf (qstr::s_not_caught_it_meets_him, what, held, G->vr_ffx_guideHit, caught);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		qc::VR_FFX_GuideNext (p);
		return;
	}
}

// vr_flatitems_test.qc:1729
void VR_FlatItemsTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatItemsTest_Frame);
	float ask = qbi::cvar_hget (G->cvarh_vr_flatitems_test);
	if (!QI (ask))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	if (G->vr_ffx_on != ask)
	{
		qc::VR_Test_Begin (qstr::flatitems);
		G->vr_ffx_on = ask;
		G->vr_ffx_case = 0.0f;
		qc::VR_FFX_To (0.0f, 0.0f);
		if (!QI (qc::VR_FlatPlay (Ent (p))))
		{
			bi::bprint (qstr::flatitems_flat_play_off_run_with);
		}
	}
	if (G->vr_ffx_wait > 0.0f)
	{
		G->vr_ffx_wait = G->vr_ffx_wait - 1.0f;
		return;
	}
	if (((G->time - G->vr_ffx_t0) > qk::VR_FFX_GIVEUP) && (G->vr_ffx_s != 0.0f))
	{
		bi::sprintf (qstr::timed_out_test_g_case_g, ask, G->vr_ffx_case, G->vr_ffx_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::attack_nl_forward_nl_offhandattack_nl);
		qc::VR_Test_Verdict ();
		G->vr_ffx_on = 0.0f;
		bi::cvar_set (qstr::vr_flatitems_test, qstr::n0);
		return;
	}
	if ((ask == 1.0f) || (ask == 5.0f))
	{
		qc::VR_FFX_Hold (Ent (p));
	}
	if (ask == 2.0f)
	{
		qc::VR_FFX_Walk (Ent (p));
	}
	if (ask == 3.0f)
	{
		qc::VR_FFX_Better (Ent (p));
	}
	if (ask == 4.0f)
	{
		qc::VR_FFX_Pictures (Ent (p));
	}
	if (ask == 6.0f)
	{
		qc::VR_FFX_PalmFirst (Ent (p));
	}
	if (ask == 7.0f)
	{
		qc::VR_FFX_PropFist (Ent (p));
	}
	if (ask == 8.0f)
	{
		qc::VR_FFX_Packs (Ent (p));
	}
	if (ask == 9.0f)
	{
		qc::VR_FFX_TwoHandGrab (Ent (p));
	}
	if (ask == 10.0f)
	{
		qc::VR_FFX_Route (Ent (p));
	}
	if (ask == 11.0f)
	{
		qc::VR_FFX_Grenade (Ent (p));
	}
	if (ask == 12.0f)
	{
		qc::VR_FFX_Guide (Ent (p));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
