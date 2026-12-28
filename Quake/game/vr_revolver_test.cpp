// vr_revolver_test.cpp -- the game code of QuakeC's vr_revolver_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/honey.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_revolver_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int wi_rv_spin = 2361;
constexpr int flags = 76;
constexpr int classname = 28;
constexpr int angles_y = 20;
constexpr int rvh_fcp = 2372;
constexpr int rvh_fc = 2371;
constexpr int rvh_fop = 2370;
constexpr int rvh_fo = 2369;
constexpr int rvh_fct = 2374;
constexpr int rvh_fot = 2373;
constexpr int rvh_swing = 2376;
constexpr int rvh_arm = 2377;
constexpr int rvh_wrist = 2378;
constexpr int rvh_ejframes = 2386;
constexpr int rvh_ejpeak = 2385;
constexpr int rvh_ejrun = 2384;
constexpr int enemy = 75;
constexpr int th_pain = 467;
constexpr int nextthink = 46;
constexpr int wi_rv = 2358;
constexpr int wi_rv_open = 2360;
constexpr int ammo_shells = 54;
constexpr int carry_player = 1096;
constexpr int rvh_held_at = 2381;
constexpr int rvh_loaded_at = 2382;
constexpr int wi_clip = 138;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RVT_Rec = 21704;
constexpr int VR_RVT_Swipe = 21705;
constexpr int VR_RVT_End = 21706;
constexpr int VR_RVT_Next = 21707;
constexpr int VR_RVT_HandMove = 21708;
constexpr int VR_RVT_Target = 21709;
constexpr int VR_RVT_SlugAt = 21710;
constexpr int VR_RVT_ChamberPoint = 21711;
constexpr int VR_RVT_Monster = 21712;
constexpr int VR_RVT_Expect = 21713;
constexpr int VR_RVT_LiveRounds = 21714;
constexpr int VR_RVT_BlueRounds = 21715;
constexpr int VR_RVP_Start = 21717;
constexpr int VR_RVP_Fire = 21718;
constexpr int VR_RVP_Frame = 21719;
constexpr int VR_RVR_ClearRounds = 21720;
constexpr int VR_RVR_CountClass = 21721;
constexpr int VR_RVR_Set = 21722;
constexpr int VR_RVR_End = 21723;
constexpr int VR_RVR_Next = 21724;
constexpr int VR_RVR_Frame = 21725;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_flick {54797}; // "a flick"
constexpr game::StrImm a_flick_away_from_its_cylinder {75605}; // "a flick away from its cylinder's side (the mock's roll -1..."
constexpr game::StrImm a_flick_of_400_deg_s {75525}; // "a flick of 400 deg/s: out after %g frames (%.0f deg)"
constexpr game::StrImm a_flick_of_the_wrist_the {75622}; // "a flick of the wrist: the hand %.2f m/s back along the bo..."
constexpr game::StrImm a_grunt_s_body_dead_to {75634}; // "a grunt's body: dead to %g slugs (want 2, or 1 that rolle..."
constexpr game::StrImm a_grunt_s_head_dead_to {75633}; // "a grunt's head: dead to %g slug (want 1), %.1f dealt (par..."
constexpr game::StrImm a_jerk_of_900_deg_s {75527}; // "a jerk of 900 deg/s for 25 deg: nothing (%g)"
constexpr game::StrImm a_melee_swing_rolling_the_wrist {75615}; // "a melee swing rolling the wrist (the hand 7 m/s, 300 degr..."
constexpr game::StrImm a_pair_with_one_empty_chamber {75565}; // "a pair with one empty chamber: took %g, %g in (chamber %g..."
constexpr game::StrImm a_push {75626}; // "a push"
constexpr game::StrImm a_push_along_it_just_after {75625}; // "a push along it just after a shell went in: %.2f m/s, %g ..."
constexpr game::StrImm a_push_of_2_m_s {75623}; // "a push of 2 m/s across it: at most %.2f m/s along it, %g ..."
constexpr game::StrImm a_revolver_in_the_main_hand {75551}; // "a revolver in the main hand, loaded by hand"
constexpr game::StrImm a_roll_of_300_deg_s {75526}; // "a roll of 300 deg/s for 20 frames (83 deg): nothing (%g)"
constexpr game::StrImm a_seventh_pull_a_click_g {75588}; // "a seventh pull: a click (%g), no shot (%g), the cylinder ..."
constexpr game::StrImm a_slow_30_deg_roll_over {75533}; // "a slow 30 deg roll over 0.6 s: window 0.25 s nothing (%g)..."
constexpr game::StrImm a_slow_push_along_it_2f {75624}; // "a slow push along it: %.2f m/s over 22 cm, %g shells out ..."
constexpr game::StrImm a_wrist_flick_towards_its_cylinder {75617}; // "a wrist flick towards its cylinder's side (the mock's rol..."
constexpr game::StrImm ad_s_projectile {75543}; // "AD's projectile"
constexpr game::StrImm an_armed_grunt_s_revolver_s {75637}; // "an armed grunt's revolver (%s): %g shots, %g left"
constexpr game::StrImm an_ogre_s_body_g_full {75635}; // "an ogre's body (%g full health): dead to %g slugs (want 4..."
constexpr game::StrImm b_y_again_g_spent_and {75590}; // "B/Y again: %g spent and %g live shells dropped (want 6, 0..."
constexpr game::StrImm b_y_again_the_live_ones {75555}; // "B/Y again: the live ones too: %g spent, %g live in all (w..."
constexpr game::StrImm b_y_spent_first_g_spent {75552}; // "B/Y, spent first: %g spent and %g live dropped (want 2, 0..."
constexpr game::StrImm b_y_swung_out_g_by {75589}; // "B/Y: swung out (%g) by %s"
constexpr game::StrImm body {57788}; // "body"
constexpr game::StrImm both_hands {75302}; // "both hands"
constexpr game::StrImm by_the_hands_the_off_hand {75598}; // "by the hands (the off hand's shell at the load point): in..."
constexpr game::StrImm c {55409}; // "c"
constexpr game::StrImm case_g_s_timed_out_the {75544}; // "case %g (%s): timed out, the shot never hurt it"
constexpr game::StrImm chamber_tracking_the_pulls_s_want {75606}; // "chamber tracking: the pulls %s (want %s, from its chamber..."
constexpr game::StrImm customized_200_deg_s_60_deg {75532}; // "customized (200 deg/s, 60 deg): 300 deg/s out after %g fr..."
constexpr game::StrImm dash_dash_dash_dash_dash_dash {75554}; // "------"
constexpr game::StrImm default_flick_30_deg_at_350 {75534}; // "default flick (30 deg at 350 deg/s): out after %g frames ..."
constexpr game::StrImm double_action_the_trigger_held_0 {75579}; // "double action: the trigger held 0.69 s fired %g (want 1)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm f {56274}; // "F"
constexpr game::StrImm g {63468}; // " %g"
constexpr game::StrImm g_g_g_g {75601}; // "%g %g %g %g"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm hitscan {61214}; // "hitscan"
constexpr game::StrImm in_hand_s_chambers_s_clip {75578}; // "in hand: %s, chambers %s, clip %g, loaded by hand %g, dra..."
constexpr game::StrImm it {57643}; // "it"
constexpr game::StrImm its_head_pop_chance_2f_at {75636}; // "its head pop chance: %.2f at 4 player lengths, %.2f at 8,..."
constexpr game::StrImm its_live_shells_out_are_blue {75628}; // "its live shells out are blue slugs: +%g blue (skin 1) of ..."
constexpr game::StrImm its_rate_gaps_3f_3f_s {75584}; // "its rate: gaps %.3f .. %.3f s (vr_revolver_cooldown %g), ..."
constexpr game::StrImm llllll {75577}; // "LLLLLL"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_25 {58972}; // "0.25"
constexpr game::StrImm n0_35 {60728}; // "0.35"
constexpr game::StrImm n0_45 {75537}; // "0.45"
constexpr game::StrImm n1 {54936}; // "-1"
constexpr game::StrImm n150 {75535}; // "150"
constexpr game::StrImm n1_2 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n200 {75530}; // "200"
constexpr game::StrImm n25 {75576}; // "25"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n30 {60446}; // "30"
constexpr game::StrImm n300 {75575}; // "300"
constexpr game::StrImm n350 {75574}; // "350"
constexpr game::StrImm n50 {63538}; // "50"
constexpr game::StrImm n60 {75531}; // "60"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm none_spent_all_at_once_g {75557}; // "none spent: all at once: %g spent, %g live (want 0, 3), c..."
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm on_the_target_g_of_6 {75585}; // "on the target: %g of 6 (from the muzzle, along the aim)"
constexpr game::StrImm one_place_left_the_pouch_gives {75563}; // "one place left: the pouch gives %g (want 1), loaded %g, c..."
constexpr game::StrImm pairs_off_the_pouch_gives_g {75566}; // "pairs off: the pouch gives %g (want 1); a loose pair: %g ..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm qmark {55948}; // "?"
constexpr game::StrImm reload_mode_g_a_push_along {75630}; // "reload mode %g: a push along it: clip %g (want 3), out %g..."
constexpr game::StrImm right_after_it_the_motions_don {75553}; // "right after it the motions don't eject again (the rod sti..."
constexpr game::StrImm rv_target {75523}; // "rv_target"
constexpr game::StrImm rvpop {75571}; // "rvpop"
constexpr game::StrImm rvpop_case_g_fired_at_s {75542}; // "rvpop: case %g fired at %s's %s, AD's pellets %g\n"
constexpr game::StrImm rvreload {75572}; // "rvreload"
constexpr game::StrImm rvtest {75573}; // "rvtest"
constexpr game::StrImm rvtest_a_revolver_in_s_nl {75568}; // "rvtest: a revolver in %s\n"
constexpr game::StrImm rvtest_an_armed_grunt_with_s {75570}; // "rvtest: an armed grunt with %s\n"
constexpr game::StrImm rvtest_frame_g_the_off_hand {75597}; // "rvtest: frame %g: the off hand holds %s (%g), %.1f units ..."
constexpr game::StrImm rvtest_no_player_nl {75567}; // "rvtest: no player\n"
constexpr game::StrImm rvtest_s_health_g_holding_s {75631}; // "rvtest: %s, health %g, holding %s\n"
constexpr game::StrImm rvtest_slug_g_into_s_1f {75632}; // "rvtest: slug %g into %s: %.1f dealt (part %g) to %s, its ..."
constexpr game::StrImm s_g_spent_and_g_live {75627}; // "%s: %g spent and %g live shells out (want 2, 2), %g live ..."
constexpr game::StrImm s_shotgun_blast_at_a_grunt {75547}; // "%s shotgun blast at a grunt's head: popped %g"
constexpr game::StrImm s_slug_at_a_grunt_s {75545}; // "%s slug at a grunt's head: popped %g (pops %g, headless %..."
constexpr game::StrImm s_slug_at_a_grunt_s_2 {75546}; // "%s slug at a grunt's body: popped %g (want 0; health %g)"
constexpr game::StrImm s_slug_into_an_ogre_s {75548}; // "%s slug into an ogre's body: %.1f dealt"
constexpr game::StrImm s_slug_into_an_ogre_s_2 {75549}; // "%s slug into an ogre's body: %.1f dealt (%.1f at vr_ad_pe..."
constexpr game::StrImm six_shots_g_g_clicks {75583}; // "six shots (%g), %g clicks"
constexpr game::StrImm slllll {75581}; // "SLLLLL"
constexpr game::StrImm spent_first_off_all_at_once {75559}; // "spent first off: all at once, as before: %g spent, %g liv..."
constexpr game::StrImm spent_s_clip_g {75587}; // "spent: %s, clip %g"
constexpr game::StrImm spun_turned_1f_deg_over_2f {75603}; // "spun: turned %.1f deg over %.2f s, stopped on a chamber; ..."
constexpr game::StrImm ssssss {75586}; // "SSSSSS"
constexpr game::StrImm step_g_timed_out {60943}; // "step %g timed out"
constexpr game::StrImm step_g_timed_out_or_its {75550}; // "step %g timed out or its revolver is gone (%s in the main..."
constexpr game::StrImm swipes_spun_2f_s_after_a {75602}; // "swipes spun: %.2f s after a shell went in, holding a shel..."
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm test_none_spent {75556}; // "test: none spent"
constexpr game::StrImm test_the_option_off {75558}; // "test: the option off"
constexpr game::StrImm the_arm_s_share_0_3 {75539}; // "the arm's share: 0.3 m to the wrist's 0.1 m %g (want 0.75..."
constexpr game::StrImm the_cylinder_turned_a_chamber_chamber {75582}; // "the cylinder turned a chamber: chamber %g under the hamme..."
constexpr game::StrImm the_eject_button {58179}; // "the eject button"
constexpr game::StrImm the_eject_push_curved_and_wiggling {75541}; // "the eject push: curved and wiggling goes after %g frames ..."
constexpr game::StrImm the_flick_s_force_hand_alone {75536}; // "the flick's force: hand alone %g, 250 deg/s with 1 m/s %g..."
constexpr game::StrImm the_hammer_cocked_frame_1_seen {75580}; // "the hammer: cocked (frame 1 seen %g), down with the trigg..."
constexpr game::StrImm the_live_shells_go_the_hand {75629}; // "the live shells go the hand's way: %.0f units/s that way ..."
constexpr game::StrImm the_main_hand {58470}; // "the main hand"
constexpr game::StrImm the_main_hand_swung_out {75569}; // "the main hand, swung out"
constexpr game::StrImm the_motions_guard_off_g_want {75560}; // "the motions' guard: off %g (want 1), on with the rod out ..."
constexpr game::StrImm the_other_way_350_deg_s {75529}; // "the other way: -350 deg/s home (%g), -250 deg/s nothing (%g)"
constexpr game::StrImm the_pair_at_chambers_3_4 {75562}; // "the pair at chambers 3-4: used %g, %g in (want 2) into %g..."
constexpr game::StrImm the_pouch_s_shells_kind_g {75638}; // "the pouch's shells: kind %g with the revolver (want 9, bl..."
constexpr game::StrImm the_pouch_with_the_revolver_g {75561}; // "the pouch with the revolver: %g slugs (want a pair), skin..."
constexpr game::StrImm the_pouch_with_the_revolver_in {75591}; // "the pouch with the revolver in hand: kind %g (want 9: she..."
constexpr game::StrImm the_shell_s_slide_ends_in {75599}; // "the shell's slide ends in its chamber's hole: %.2f units ..."
constexpr game::StrImm the_shells_taken_from_the_pouch {75594}; // "the shells taken from the pouch for it: %g of 3 blue slug..."
constexpr game::StrImm the_swing_guard_a_flick_with {75538}; // "the swing guard: a flick with the arm's share 0.3 goes (%..."
constexpr game::StrImm three_single_shells_by_chamber_want {75593}; // "three single shells by chamber (want 3 5 0): into%s; clip..."
constexpr game::StrImm tilting_alone_the_muzzle_up_aim {75619}; // "tilting alone: the muzzle up (aim z %.2f), %g shells out ..."
constexpr game::StrImm took_g {75592}; // " [took %g]"
constexpr game::StrImm vr_ad_pellet_spread {51132}; // "vr_ad_pellet_spread"
constexpr game::StrImm vr_ad_projectiles {51136}; // "vr_ad_projectiles"
constexpr game::StrImm vr_agrunt_repl {51372}; // "vr_agrunt_repl"
constexpr game::StrImm vr_decap_pop_roll {51855}; // "vr_decap_pop_roll"
constexpr game::StrImm vr_mock_button_main_secondary_0 {60097}; // "vr_mock_button main secondary 0\n"
constexpr game::StrImm vr_mock_button_main_secondary_1 {60096}; // "vr_mock_button main secondary 1\n"
constexpr game::StrImm vr_mock_button_off_grip_0 {75600}; // "vr_mock_button off grip 0; vr_mock_hand off -0.2 1.0 -0.3..."
constexpr game::StrImm vr_mock_button_off_grip_1 {75595}; // "vr_mock_button off grip 1\n"
constexpr game::StrImm vr_mock_hand_main_0_15 {75306}; // "vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"
constexpr game::StrImm vr_mock_hand_to_main_by {75522}; // "vr_mock_hand_to main by %.4f %.4f %.4f\n"
constexpr game::StrImm vr_mock_hand_to_off_lport {75596}; // "vr_mock_hand_to off lport\n"
constexpr game::StrImm vr_mock_hand_turn_main_0 {75604}; // "vr_mock_hand_turn main 0 0 -150\n"
constexpr game::StrImm vr_mock_hand_turn_main_0_2 {75610}; // "vr_mock_hand_turn main 0 0 25\n"
constexpr game::StrImm vr_mock_hand_turn_main_0_3 {75614}; // "vr_mock_hand_turn main 0 0 -25\n"
constexpr game::StrImm vr_mock_hand_turn_main_0_4 {75616}; // "vr_mock_hand_turn main 0 0 150\n"
constexpr game::StrImm vr_mock_hand_turn_main_1 {75618}; // "vr_mock_hand_turn main 1 0 0\n"
constexpr game::StrImm vr_mock_hand_turn_main_10 {75621}; // "vr_mock_hand_turn main 10 0 0;vr_mock_hand_to main by %.4..."
constexpr game::StrImm vr_mock_turn_velocity {52688}; // "vr_mock_turn_velocity"
constexpr game::StrImm vr_positional_damage {52798}; // "vr_positional_damage"
constexpr game::StrImm vr_reload_mode_revolver {52940}; // "vr_reload_mode_revolver"
constexpr game::StrImm vr_reload_shell2 {54720}; // "vr_reload_shell2"
constexpr game::StrImm vr_revolver_close_flick_angle {53006}; // "vr_revolver_close_flick_angle"
constexpr game::StrImm vr_revolver_close_flick_speed {53007}; // "vr_revolver_close_flick_speed"
constexpr game::StrImm vr_revolver_dmg_random {53013}; // "vr_revolver_dmg_random"
constexpr game::StrImm vr_revolver_eject_speed {53019}; // "vr_revolver_eject_speed"
constexpr game::StrImm vr_revolver_flick_hand_cap {53023}; // "vr_revolver_flick_hand_cap"
constexpr game::StrImm vr_revolver_flick_hand_weight {53024}; // "vr_revolver_flick_hand_weight"
constexpr game::StrImm vr_revolver_open_flick_angle {53033}; // "vr_revolver_open_flick_angle"
constexpr game::StrImm vr_revolver_open_flick_arm_share {53034}; // "vr_revolver_open_flick_arm_share"
constexpr game::StrImm vr_revolver_open_flick_speed {53035}; // "vr_revolver_open_flick_speed"
constexpr game::StrImm vr_revolver_open_flick_time {53036}; // "vr_revolver_open_flick_time"
constexpr game::StrImm vr_revolver_open_swing_hold {53037}; // "vr_revolver_open_swing_hold"
constexpr game::StrImm vr_revolver_shell_pairs {53038}; // "vr_revolver_shell_pairs"
constexpr game::StrImm vr_revolver_spent_first {53040}; // "vr_revolver_spent_first"
constexpr game::StrImm vr_rv_test {53074}; // "vr_rv_test"
constexpr game::StrImm vr_test_collect_chamber_off {53285}; // "vr_test_collect_chamber_off"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_revolver_test.qc:66
Ent VR_RVT_Rec ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_Rec);
	// entity() VR_RVT_Rec = { return VRGetEntWeaponInst(vr_rvt_player, cVR_MainHand); };
	return qc::VRGetEntWeaponInst (G->vr_rvt_player, qk::cVR_MainHand);
}

// vr_revolver_test.qc:72
float VR_RVT_Swipe (Ent rec, float xSpeed, float xHolding)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_Swipe);
	float ok, spin0, spun;
	int p, h, held0;
	glm::vec3 radial, pos0, vel0, v0, v1;
	// entity p = vr_rvt_player;
	p = G->vr_rvt_player.ofs ();
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope {Ent (p)};
		// entity h = VR_Revolver_Hand(p, cVR_MainHand);
		h = qc::VR_Revolver_Hand (Ent (p), qk::cVR_MainHand).ofs ();
		// float ok = h && VR_Revolver_Frame(cVR_MainHand); // (vr_rv_port, vr_rv_axis, vr_rv_up)
		if (h)
		{
			F (OFS_RETURN) = qc::VR_Revolver_Frame (game::self (), qk::cVR_MainHand);
		}
		ok = QF (h) && F (OFS_RETURN);
		// vector radial = normalize(vr_rv_up - vr_rv_axis * (vr_rv_up * vr_rv_axis));
		radial = qbi::normalize (G->vr_rv_up - (G->vr_rv_axis * qdot (G->vr_rv_up, G->vr_rv_axis)));
		// vector pos0 = p.offhandpos;
		pos0 = E (p)->offhandpos;
		// vector vel0 = p.offhandvel;
		vel0 = E (p)->offhandvel;
		// entity held0 = p.offhand_held;
		held0 = E (p)->offhand_held.ofs ();
		// p.offhandpos = vr_rv_port + vr_rv_axis * (RV_CYL_LEN * 0.5 * RV_SCALE) + radial * (RV_CYL_RADIUS * RV_SCALE);
		Ent (p).set (&qfields::offhandpos, (G->vr_rv_port + (G->vr_rv_axis * 0.99000001f)) + (radial * 1.01249993f));
		// p.offhandvel = p.handvel + VR_Cross(vr_rv_axis, radial) * xSpeed;
		v0 = E (p)->handvel;
		v1 = qc::VR_Cross (G->vr_rv_axis, radial) * xSpeed;
		Ent (p).set (&qfields::offhandvel, v0 + v1);
		// if(xHolding) { VR_Hand_Take(p, cVR_OffHand, rec); } // (any thing: a hand that holds one is not empty)
		if (xHolding != 0.0f)
		{
			qc::VR_Hand_Take (Ent (p), qk::cVR_OffHand, rec);
		}
		// float spin0 = rec.wi_rv_spin;
		spin0 = E (rec)->wi_rv_spin;
		// rec.wi_rv_spin = 0;
		rec.set (&qfields::wi_rv_spin, 0.0f);
		// if(h) { h.rvh_spun = -10; }
		if (h)
		{
			Ent (h).set (&qfields::rvh_spun, -10.0f);
		}
		// if(ok) { VR_Revolver_OtherHand(cVR_MainHand, h, rec); }
		if (ok != 0.0f)
		{
			qc::VR_Revolver_OtherHand (qk::cVR_MainHand, Ent (h), rec);
		}
		// float spun = rec.wi_rv_spin != 0;
		spun = E (rec)->wi_rv_spin != 0.0f;
		// rec.wi_rv_spin = spin0;
		rec.set (&qfields::wi_rv_spin, spin0);
		// p.offhandpos = pos0;
		Ent (p).set (&qfields::offhandpos, pos0);
		// p.offhandvel = vel0;
		Ent (p).set (&qfields::offhandvel, vel0);
		// VR_Hand_Take(p, cVR_OffHand, held0);
		qc::VR_Hand_Take (Ent (p), qk::cVR_OffHand, Ent (held0));
		// self = os;
	}
	// return ok && spun;
	return ok && spun;
}

// vr_revolver_test.qc:99
void VR_RVT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_End);
	float t0;
	// VR_NPT_Freeze(FALSE);
	qc::VR_NPT_Freeze (0.0f);
	// if(vr_rvt_target) { remove(vr_rvt_target); vr_rvt_target = world; }
	if (G->vr_rvt_target)
	{
		bi::remove (G->vr_rvt_target);
		G->vr_rvt_target = G->world;
	}
	// cvar_set("vr_reload_mode_revolver", ftos(vr_rvt_mode));
	bi::cvar_set (qstr::vr_reload_mode_revolver, Str (QI (bi::ftos (G->vr_rvt_mode).bits ())));
	// cvar_set("vr_weapon_grip_mode", ftos(vr_rvt_grip));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_rvt_grip).bits ())));
	// cvar_set("vr_mock_turn_velocity", ftos(vr_rvt_tv));
	bi::cvar_set (qstr::vr_mock_turn_velocity, Str (QI (bi::ftos (G->vr_rvt_tv).bits ())));
	// if(vr_rvt_flick0 != '0 0 0')
	if (qvne (G->vr_rvt_flick0, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// cvar_set("vr_revolver_open_flick_speed", ftos(vr_rvt_flick0_x));
		bi::cvar_set (qstr::vr_revolver_open_flick_speed, Str (QI (bi::ftos (G->vr_rvt_flick0.x).bits ())));
		// cvar_set("vr_revolver_open_flick_angle", ftos(vr_rvt_flick0_y));
		bi::cvar_set (qstr::vr_revolver_open_flick_angle, Str (QI (bi::ftos (G->vr_rvt_flick0.y).bits ())));
		// cvar_set("vr_revolver_close_flick_speed", ftos(vr_rvt_flick1_x));
		bi::cvar_set (qstr::vr_revolver_close_flick_speed, Str (QI (bi::ftos (G->vr_rvt_flick1.x).bits ())));
		// cvar_set("vr_revolver_close_flick_angle", ftos(vr_rvt_flick1_y));
		bi::cvar_set (qstr::vr_revolver_close_flick_angle, Str (QI (bi::ftos (G->vr_rvt_flick1.y).bits ())));
		// vr_rvt_flick0 = '0 0 0';
		G->vr_rvt_flick0 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// cvar_set("vr_decap_pop_roll", "-1");
	bi::cvar_set (qstr::vr_decap_pop_roll, qstr::n1);
	// cvar_set("vr_revolver_spent_first", ftos(vr_rvr_spent0));
	bi::cvar_set (qstr::vr_revolver_spent_first, Str (QI (bi::ftos (G->vr_rvr_spent0).bits ())));
	// cvar_set("vr_revolver_shell_pairs", ftos(vr_rvr_pairs0));
	bi::cvar_set (qstr::vr_revolver_shell_pairs, Str (QI (bi::ftos (G->vr_rvr_pairs0).bits ())));
	// VR_NPT_Trigger(0);
	qc::VR_NPT_Trigger (0.0f);
	// localcmd("vr_mock_button main secondary 0\n");
	bi::localcmd (qstr::vr_mock_button_main_secondary_0);
	// if(!vr_rvt_notarget) vr_rvt_player.flags = vr_rvt_player.flags - (vr_rvt_player.flags & FL_NOTARGET);
	if (!QI (G->vr_rvt_notarget))
	{
		t0 = E (G->vr_rvt_player)->flags - (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET);
		G->vr_rvt_player.set (&qfields::flags, t0);
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_rvt_step = 0;
	G->vr_rvt_step = 0.0f;
	// };
}

// vr_revolver_test.qc:123
void VR_RVT_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_Next);
	// void() VR_RVT_Next = { vr_rvt_step++; vr_rvt_frames = 0; };
	G->vr_rvt_step = G->vr_rvt_step + 1.0f;
	G->vr_rvt_frames = 0.0f;
}

// vr_revolver_test.qc:127
void VR_RVT_HandMove (glm::vec3 xMs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_HandMove);
	glm::vec3 d;
	// vector d = xMs * (VRMetersToUnits() * frametime);
	F (OFS_RETURN) = qc::VRMetersToUnits ();
	d = xMs * (F (OFS_RETURN) * G->frametime);
	// localcmd(sprintf("vr_mock_hand_to main by %.4f %.4f %.4f\n", d_x, d_y, d_z));
	bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_by, d.x, d.y, d.z));
	// };
}

// vr_revolver_test.qc:134
void VR_RVT_Target (float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_Target);
	int t;
	glm::vec3 at, v4;
	// entity os = self;
	// self = vr_rvt_player;
	{
		const SelfScope selfScope (G->vr_rvt_player);
		// makevectors(VRGetWeaponFireRot(cVR_MainHand));
		bi::makevectors (qc::VRGetWeaponFireRot (game::self (), qk::cVR_MainHand));
		// vector at = VRGetMuzzlePos(cVR_MainHand) + v_forward * xDist;
		v4 = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		at = v4 + (G->v_forward * xDist);
		// self = os;
	}
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "rv_target";
	Ent (t).set (&qfields::classname, qstr::rv_target);
	// t.solid = SOLID_BBOX;
	Ent (t).set (&qfields::solid, qk::SOLID_BBOX);
	// t.movetype = MOVETYPE_NONE;
	Ent (t).set (&qfields::movetype, 0.0f);
	// t.takedamage = DAMAGE_YES;
	Ent (t).set (&qfields::takedamage, qk::DAMAGE_YES);
	// t.health = 100000;
	Ent (t).set (&qfields::health, 100000.0f);
	// setsize(t, '-24 -24 -24', '24 24 24');
	bi::setsize (Ent (t), glm::vec3 (-24.0f, -24.0f, -24.0f), glm::vec3 (24.0f, 24.0f, 24.0f));
	// setorigin(t, at);
	bi::setorigin (Ent (t), at);
	// vr_rvt_target = t;
	G->vr_rvt_target = Ent (t);
	// };
}

// vr_revolver_test.qc:154
void VR_RVT_SlugAt (Ent g_, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_SlugAt);
	glm::vec3 to, from, v0;
	// entity os = self;
	// self = vr_rvt_player;
	const SelfScope selfScope (G->vr_rvt_player);
	// vector to = g.origin + '0 0 1' * xUp;
	to = E (g_)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * xUp);
	// if(xUp < 0 && VR_Decap_HeadZone(g))
	if (xUp < 0.0f && qc::VR_Decap_HeadZone (g_))
	{
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// to = g.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
		v0 = E (g_)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		to = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	}
	// vector from = to + normalize(vr_rvt_player.origin - g.origin) * 48;
	v0 = qbi::normalize (E (G->vr_rvt_player)->origin - E (g_)->origin) * 48.0f;
	from = to + v0;
	// from_z = to_z;
	from.z = to.z;
	// VR_Revolver_SlugFrom(from, normalize(to - from), 128);
	qc::VR_Revolver_SlugFrom (from, qbi::normalize (to - from), 128.0f);
	// self = os;
	// };
}

// vr_revolver_test.qc:172
glm::vec3 VR_RVT_ChamberPoint (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_ChamberPoint);
	float a, t0;
	int r;
	glm::vec3 at, v0;
	// entity os = self;
	// self = vr_rvt_player;
	const SelfScope selfScope (G->vr_rvt_player);
	// VR_Revolver_Frame(cVR_MainHand);
	qc::VR_Revolver_Frame (game::self (), qk::cVR_MainHand);
	// entity r = VR_RVT_Rec();
	r = qc::VR_RVT_Rec ().ofs ();
	// float a = (90 + 60 * c + VR_Revolver_CylAngle(r) + RV_SWING) * 0.0174533;
	t0 = 90.0f + (60.0f * c);
	t0 = t0 + qc::VR_Revolver_CylAngle (Ent (r));
	a = (t0 + qk::RV_SWING) * 0.0174532998f;
	// vector at = vr_rv_port + (vr_rv_left * cos(a) + vr_rv_up * sin(a)) * (1.45 * RV_SCALE) - vr_rv_axis * 0.4;
	v0 = G->vr_rv_left * qbi::cos (a);
	v0 = G->vr_rv_port + ((v0 + (G->vr_rv_up * qbi::sin (a))) * 0.652500033f);
	at = v0 - (G->vr_rv_axis * 0.400000006f);
	// self = os;
	// return at;
	return at;
}

// vr_revolver_test.qc:187
Ent VR_RVT_Monster (float xDist, float xYaw, float xOgre)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_Monster);
	float ternary, repl;
	int p, os, ternary_77508, m;
	glm::vec3 at;
	// entity p = vr_rvt_player;
	p = G->vr_rvt_player.ofs ();
	// makevectors('0 1 0' * (p.angles_y + xYaw));
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + xYaw));
	// traceline(p.origin, p.origin + v_forward * xDist, FALSE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * xDist), 0.0f, Ent (p));
	// vector at = trace_endpos - v_forward * (trace_fraction < 1 ? 40 : 0);
	if (G->trace_fraction < 1.0f)
	{
		ternary = 40.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	at = G->trace_endpos - (G->v_forward * ternary);
	// entity os = self;
	os = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// self.classname = xOgre ? "monster_ogre" : "monster_army";
	if (xOgre != 0.0f)
	{
		ternary_77508 = qstr::monster_ogre.id ();
	}
	else
	{
		ternary_77508 = qstr::monster_army.id ();
	}
	game::self ().set (&qfields::classname, game::Str (ternary_77508));
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 777733, F (OFS_RETURN));
	// float repl = cvar_hget(cvarh_vr_agrunt_repl);
	repl = qbi::cvar_hget (G->cvarh_vr_agrunt_repl);
	// cvar_set("vr_agrunt_repl", "0");
	bi::cvar_set (qstr::vr_agrunt_repl, qstr::n0);
	// if(xOgre) { monster_ogre(); } else { monster_army(); }
	if (xOgre != 0.0f)
	{
		qc::VR_AGR_StockOgre (game::self ());
	}
	else
	{
		qc::monster_army ();
		// cvar_set("vr_agrunt_repl", ftos(repl));
	}
	bi::cvar_set (qstr::vr_agrunt_repl, Str (QI (bi::ftos (repl).bits ())));
	// droptofloor();
	bi::droptofloor ();
	// entity m = self;
	m = G->self.ofs ();
	// self = os;
	G->self = Ent (os);
	// return m;
	return Ent (m);
}

// vr_revolver_test.qc:211
Str VR_RVT_Expect (Ent r, float xShots)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_Expect);
	float n, k, t0;
	int s;
	// string s = "";
	s = qstr::empty.id ();
	// float n = 0;
	n = 0.0f;
	// for(float k = 1; k <= 12 && n < xShots; k++)
	k = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!((k <= 12.0f) && (n < xShots)))
			break;
		// if(VR_Revolver_Chamber(r, r.wi_rv_at + k) == 1)
		t0 = qc::VR_Revolver_Chamber (r, E (r)->wi_rv_at + k) == 1.0f;
		if (QI (t0))
		{
			// s = strcat(s, "F");
			s = bi::strcat (Str (s), qstr::f).id ();
			// n++;
			n = n + 1.0f;
			// else
			// s = strcat(s, "c");
		}
		else
		{
			s = bi::strcat (Str (s), qstr::c).id ();
			// }
		}
		k = k + 1.0f;
	}
	// return s;
	return Str (s);
}

// vr_revolver_test.qc:230
float VR_RVT_LiveRounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_LiveRounds);
	float n, t0;
	int t1 = I (87828); // (read before written on a path: the VM's slot)
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, VR_RELOAD_CLASS);
	e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_ammo_aid == AID_SHELLS && !e.carry_player) { n++; }
		t0 = E (e)->vr_ammo_aid == 1.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_ENOT (E (e)->carry_player));
		}
		if (t0 && QF (t1))
		{
			n = n + 1.0f;
		}
		// e = find(e, classname, VR_RELOAD_CLASS);
		e = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_revolver_test.qc:243
float VR_RVT_BlueRounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_BlueRounds);
	float n, t0;
	int t1 = I (87828); // (read before written on a path: the VM's slot)
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, VR_RELOAD_CLASS);
	e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_ammo_aid == AID_SHELLS && !e.carry_player && e.skin == 1) { n++; }
		t0 = E (e)->vr_ammo_aid == 1.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_ENOT (E (e)->carry_player));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (e)->skin == 1.0f);
		}
		if (t0 && QF (t1))
		{
			n = n + 1.0f;
		}
		// e = find(e, classname, VR_RELOAD_CLASS);
		e = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_revolver_test.qc:255
void VR_RVT_Flicks ()
{
	QCPP_ENTERF (21716);
	float dt, r1, k, r2, r3, r4, r5, s0, a0, r6, w0, r7, r8, r9, hw0, hc0, gs0, gh0, g1, g2, g3, g4, g5, g6, g7, s1, s2,
	    pe0, p1, ternary, ternary_77530, p1k, p2, ternary_77533, p3, p4, p5, t0, t1, t2;
	int h;
	// entity h = spawn();
	h = bi::spawn ().ofs ();
	// float dt = 1 / 72;
	dt = 0.013888889f;
	// float r1 = 0;
	r1 = 0.0f;
	// for(k = 0; k < 8 && !r1; k++) { r1 = VR_Revolver_FlickRate(h, 400, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 8.0f) && (!r1)))
			break;
		r1 = qc::VR_Revolver_FlickRate (Ent (h), 400.0f, dt);
		k = k + 1.0f;
	}
	// VR_Test_Check(r1 == 1, sprintf("a flick of 400 deg/s: out after %g frames (%.0f deg)", k, k * 400 * dt));
	t0 = r1 == 1.0f;
	bi::sprintf (qstr::a_flick_of_400_deg_s, k, (k * 400.0f) * dt);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// h.rvh_fo = h.rvh_fop = h.rvh_fc = h.rvh_fcp = 0;
	QSETF (h, fld::rvh_fcp, 777856, 0.0f);
	QSETF (h, fld::rvh_fc, 777858, 0.0f);
	QSETF (h, fld::rvh_fop, 777860, 0.0f);
	QSETF (h, fld::rvh_fo, 777862, 0.0f);
	// float r2 = 0;
	r2 = 0.0f;
	// for(k = 0; k < 20 && !r2; k++) { r2 = VR_Revolver_FlickRate(h, 300, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 20.0f) && (!r2)))
			break;
		r2 = qc::VR_Revolver_FlickRate (Ent (h), 300.0f, dt);
		k = k + 1.0f;
	}
	// VR_Test_Check(r2 == 0, sprintf("a roll of 300 deg/s for 20 frames (83 deg): nothing (%g)", r2));
	t0 = r2 == 0.0f;
	bi::sprintf (qstr::a_roll_of_300_deg_s, r2);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// h.rvh_fo = h.rvh_fop = h.rvh_fc = h.rvh_fcp = 0;
	QSETF (h, fld::rvh_fcp, 777884, 0.0f);
	QSETF (h, fld::rvh_fc, 777886, 0.0f);
	QSETF (h, fld::rvh_fop, 777888, 0.0f);
	QSETF (h, fld::rvh_fo, 777890, 0.0f);
	// float r3 = VR_Revolver_FlickRate(h, 900, dt) + VR_Revolver_FlickRate(h, 900, dt) + VR_Revolver_FlickRate(h, 0, dt);
	F (OFS_RETURN) = qc::VR_Revolver_FlickRate (Ent (h), 900.0f, dt);
	t0 = F (OFS_RETURN);
	t0 = t0 + qc::VR_Revolver_FlickRate (Ent (h), 900.0f, dt);
	r3 = t0 + qc::VR_Revolver_FlickRate (Ent (h), 0.0f, dt);
	// VR_Test_Check(r3 == 0, sprintf("a jerk of 900 deg/s for 25 deg: nothing (%g)", r3));
	t0 = r3 == 0.0f;
	bi::sprintf (qstr::a_jerk_of_900_deg_s, r3);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// h.rvh_fo = h.rvh_fop = h.rvh_fc = h.rvh_fcp = 0;
	QSETF (h, fld::rvh_fcp, 777914, 0.0f);
	QSETF (h, fld::rvh_fc, 777916, 0.0f);
	QSETF (h, fld::rvh_fop, 777918, 0.0f);
	QSETF (h, fld::rvh_fo, 777920, 0.0f);
	// float r4 = 0;
	r4 = 0.0f;
	// for(k = 0; k < 8 && !r4; k++) { r4 = VR_Revolver_FlickRate(h, -350, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 8.0f) && (!r4)))
			break;
		r4 = qc::VR_Revolver_FlickRate (Ent (h), -350.0f, dt);
		k = k + 1.0f;
	}
	// h.rvh_fo = h.rvh_fop = h.rvh_fc = h.rvh_fcp = 0;
	QSETF (h, fld::rvh_fcp, 777935, 0.0f);
	QSETF (h, fld::rvh_fc, 777937, 0.0f);
	QSETF (h, fld::rvh_fop, 777939, 0.0f);
	QSETF (h, fld::rvh_fo, 777941, 0.0f);
	// float r5 = 0;
	r5 = 0.0f;
	// for(k = 0; k < 20 && !r5; k++) { r5 = VR_Revolver_FlickRate(h, -250, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 20.0f) && (!r5)))
			break;
		r5 = qc::VR_Revolver_FlickRate (Ent (h), -250.0f, dt);
		k = k + 1.0f;
	}
	// VR_Test_Check(r4 == -1 && r5 == 0, sprintf("the other way: -350 deg/s home (%g), -250 deg/s nothing (%g)", r4, r5));
	t0 = (r4 == -1.0f) && (r5 == 0.0f);
	bi::sprintf (qstr::the_other_way_350_deg_s, r4, r5);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// float s0 = cvar_hget(cvarh_vr_revolver_open_flick_speed);
	s0 = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_speed);
	// float a0 = cvar_hget(cvarh_vr_revolver_open_flick_angle);
	a0 = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_angle);
	// cvar_set("vr_revolver_open_flick_speed", "200");
	bi::cvar_set (qstr::vr_revolver_open_flick_speed, qstr::n200);
	// cvar_set("vr_revolver_open_flick_angle", "60");
	bi::cvar_set (qstr::vr_revolver_open_flick_angle, qstr::n60);
	// h.rvh_fo = h.rvh_fop = h.rvh_fc = h.rvh_fcp = 0;
	QSETF (h, fld::rvh_fcp, 777978, 0.0f);
	QSETF (h, fld::rvh_fc, 777980, 0.0f);
	QSETF (h, fld::rvh_fop, 777982, 0.0f);
	QSETF (h, fld::rvh_fo, 777984, 0.0f);
	// float r6 = 0;
	r6 = 0.0f;
	// for(k = 0; k < 30 && !r6; k++) { r6 = VR_Revolver_FlickRate(h, 300, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 30.0f) && (!r6)))
			break;
		r6 = qc::VR_Revolver_FlickRate (Ent (h), 300.0f, dt);
		k = k + 1.0f;
	}
	// VR_Test_Check(r6 == 1 && k >= 14, sprintf("customized (200 deg/s, 60 deg): 300 deg/s out after %g frames (%.0f deg)", k,
	t0 = (r6 == 1.0f) && (k >= 14.0f);
	// k * 300 * dt));
	bi::sprintf (qstr::customized_200_deg_s_60_deg, k, (k * 300.0f) * dt);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_revolver_open_flick_speed", ftos(s0));
	bi::cvar_set (qstr::vr_revolver_open_flick_speed, Str (QI (bi::ftos (s0).bits ())));
	// cvar_set("vr_revolver_open_flick_angle", ftos(a0));
	bi::cvar_set (qstr::vr_revolver_open_flick_angle, Str (QI (bi::ftos (a0).bits ())));
	// float w0 = cvar_hget(cvarh_vr_revolver_open_flick_time);
	w0 = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_time);
	// cvar_set("vr_revolver_open_flick_speed", "50");
	bi::cvar_set (qstr::vr_revolver_open_flick_speed, qstr::n50);
	// cvar_set("vr_revolver_open_flick_angle", "30");
	bi::cvar_set (qstr::vr_revolver_open_flick_angle, qstr::n30);
	// cvar_set("vr_revolver_open_flick_time", "0.25");
	bi::cvar_set (qstr::vr_revolver_open_flick_time, qstr::n0_25);
	// h.rvh_fo = h.rvh_fop = h.rvh_fot = h.rvh_fc = h.rvh_fcp = h.rvh_fct = 0;
	QSETF (h, fld::rvh_fct, 778033, 0.0f);
	QSETF (h, fld::rvh_fcp, 778035, 0.0f);
	QSETF (h, fld::rvh_fc, 778037, 0.0f);
	QSETF (h, fld::rvh_fot, 778039, 0.0f);
	QSETF (h, fld::rvh_fop, 778041, 0.0f);
	QSETF (h, fld::rvh_fo, 778043, 0.0f);
	// float r7 = 0;
	r7 = 0.0f;
	// for(k = 0; k < 60 && !r7; k++) { r7 = VR_Revolver_FlickRate(h, 50, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 60.0f) && (!r7)))
			break;
		r7 = qc::VR_Revolver_FlickRate (Ent (h), 50.0f, dt);
		k = k + 1.0f;
	}
	// cvar_set("vr_revolver_open_flick_time", "1");
	bi::cvar_set (qstr::vr_revolver_open_flick_time, qstr::n1_2);
	// h.rvh_fo = h.rvh_fop = h.rvh_fot = h.rvh_fc = h.rvh_fcp = h.rvh_fct = 0;
	QSETF (h, fld::rvh_fct, 778061, 0.0f);
	QSETF (h, fld::rvh_fcp, 778063, 0.0f);
	QSETF (h, fld::rvh_fc, 778065, 0.0f);
	QSETF (h, fld::rvh_fot, 778067, 0.0f);
	QSETF (h, fld::rvh_fop, 778069, 0.0f);
	QSETF (h, fld::rvh_fo, 778071, 0.0f);
	// float r8 = 0;
	r8 = 0.0f;
	// for(k = 0; k < 60 && !r8; k++) { r8 = VR_Revolver_FlickRate(h, 50, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 60.0f) && (!r8)))
			break;
		r8 = qc::VR_Revolver_FlickRate (Ent (h), 50.0f, dt);
		k = k + 1.0f;
	}
	// VR_Test_Check(r7 == 0 && r8 == 1, sprintf("a slow 30 deg roll over 0.6 s: window 0.25 s nothing (%g), window 1 s out after %g frames", r7, k));
	t0 = (r7 == 0.0f) && (r8 == 1.0f);
	bi::sprintf (qstr::a_slow_30_deg_roll_over, r7, k);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_revolver_open_flick_speed", ftos(s0));
	bi::cvar_set (qstr::vr_revolver_open_flick_speed, Str (QI (bi::ftos (s0).bits ())));
	// cvar_set("vr_revolver_open_flick_angle", ftos(a0));
	bi::cvar_set (qstr::vr_revolver_open_flick_angle, Str (QI (bi::ftos (a0).bits ())));
	// cvar_set("vr_revolver_open_flick_time", ftos(w0));
	bi::cvar_set (qstr::vr_revolver_open_flick_time, Str (QI (bi::ftos (w0).bits ())));
	// h.rvh_fo = h.rvh_fop = h.rvh_fot = h.rvh_fc = h.rvh_fcp = h.rvh_fct = 0;
	QSETF (h, fld::rvh_fct, 778111, 0.0f);
	QSETF (h, fld::rvh_fcp, 778113, 0.0f);
	QSETF (h, fld::rvh_fc, 778115, 0.0f);
	QSETF (h, fld::rvh_fot, 778117, 0.0f);
	QSETF (h, fld::rvh_fop, 778119, 0.0f);
	QSETF (h, fld::rvh_fo, 778121, 0.0f);
	// float r9 = 0;
	r9 = 0.0f;
	// for(k = 0; k < 60 && !r9; k++) { r9 = VR_Revolver_FlickRate(h, 350, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 60.0f) && (!r9)))
			break;
		r9 = qc::VR_Revolver_FlickRate (Ent (h), 350.0f, dt);
		k = k + 1.0f;
	}
	// VR_Test_Check(r9 == 1, sprintf("default flick (30 deg at 350 deg/s): out after %g frames = %.3f s (window %g s)", k, k * dt, w0));
	t0 = r9 == 1.0f;
	t1 = k * dt;
	bi::sprintf (qstr::default_flick_30_deg_at_350, k, t1, w0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// float hw0 = cvar_hget(cvarh_vr_revolver_flick_hand_weight);
	hw0 = qbi::cvar_hget (G->cvarh_vr_revolver_flick_hand_weight);
	// float hc0 = cvar_hget(cvarh_vr_revolver_flick_hand_cap);
	hc0 = qbi::cvar_hget (G->cvarh_vr_revolver_flick_hand_cap);
	// cvar_set("vr_revolver_flick_hand_weight", "150");
	bi::tune_set (qstr::vr_revolver_flick_hand_weight, qstr::n150);
	// cvar_set("vr_revolver_flick_hand_cap", "1");
	bi::tune_set (qstr::vr_revolver_flick_hand_cap, qstr::n1_2);
	// VR_Test_Check(VR_Revolver_FlickForce(0, 3) == 0 && VR_Revolver_FlickForce(5, 3) == 10 && VR_Revolver_FlickForce(250, 1) == 400 &&
	t0 = qc::VR_Revolver_FlickForce (0.0f, 3.0f) == 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_Revolver_FlickForce (5.0f, 3.0f) == 10.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_Revolver_FlickForce (250.0f, 1.0f) == 400.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_Revolver_FlickForce(400, -1) == 400 && VR_Revolver_FlickForce(-250, -1) == -400 && VR_Revolver_FlickForce(-250, 1) == -250,
		t1 = qc::VR_Revolver_FlickForce (400.0f, -1.0f) == 400.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_Revolver_FlickForce (-250.0f, -1.0f) == -400.0f;
	}
	t0 = (t0 && t1) && qc::VR_Revolver_FlickForce (-250.0f, 1.0f) == -250.0f;
	// sprintf("the flick's force: hand alone %g, 250 deg/s with 1 m/s %g, against it %g", VR_Revolver_FlickForce(0, 3),
	// VR_Revolver_FlickForce(250, 1), VR_Revolver_FlickForce(400, -1)));
	t1 = qc::VR_Revolver_FlickForce (0.0f, 3.0f);
	t2 = qc::VR_Revolver_FlickForce (250.0f, 1.0f);
	F (OFS_RETURN) = qc::VR_Revolver_FlickForce (400.0f, -1.0f);
	bi::sprintf (qstr::the_flick_s_force_hand_alone, t1, t2, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_revolver_flick_hand_weight", ftos(hw0));
	bi::tune_set (qstr::vr_revolver_flick_hand_weight, Str (QI (bi::ftos (hw0).bits ())));
	// cvar_set("vr_revolver_flick_hand_cap", ftos(hc0));
	bi::tune_set (qstr::vr_revolver_flick_hand_cap, Str (QI (bi::ftos (hc0).bits ())));
	// float gs0 = cvar_hget(cvarh_vr_revolver_open_flick_arm_share);
	gs0 = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_arm_share);
	// float gh0 = cvar_hget(cvarh_vr_revolver_open_swing_hold);
	gh0 = qbi::cvar_hget (G->cvarh_vr_revolver_open_swing_hold);
	// cvar_set("vr_revolver_open_flick_arm_share", "0.45");
	bi::cvar_set (qstr::vr_revolver_open_flick_arm_share, qstr::n0_45);
	// cvar_set("vr_revolver_open_swing_hold", "0.35");
	bi::cvar_set (qstr::vr_revolver_open_swing_hold, qstr::n0_35);
	// h.rvh_swing = 0;
	QSETF (h, fld::rvh_swing, 778233, 0.0f);
	// float g1 = VR_Revolver_SwingGuard(h, 0.3, -1);
	g1 = qc::VR_Revolver_SwingGuard (Ent (h), 0.300000012f, -1.0f);
	// float g2 = VR_Revolver_SwingGuard(h, 0.6, -1);
	g2 = qc::VR_Revolver_SwingGuard (Ent (h), 0.600000024f, -1.0f);
	// float g3 = VR_Revolver_SwingGuard(h, 0.1, -1);
	g3 = qc::VR_Revolver_SwingGuard (Ent (h), 0.100000001f, -1.0f);
	// h.rvh_swing = time - 0.4;
	QSETF (h, fld::rvh_swing, 778251, G->time - 0.400000006f);
	// float g4 = VR_Revolver_SwingGuard(h, 0.1, -1);
	g4 = qc::VR_Revolver_SwingGuard (Ent (h), 0.100000001f, -1.0f);
	// float g5 = VR_Revolver_SwingGuard(h, 0.1, 0.1);
	g5 = qc::VR_Revolver_SwingGuard (Ent (h), 0.100000001f, 0.100000001f);
	// float g6 = VR_Revolver_SwingGuard(h, 0.1, 0.5);
	g6 = qc::VR_Revolver_SwingGuard (Ent (h), 0.100000001f, 0.5f);
	// cvar_set("vr_revolver_open_flick_arm_share", "1");
	bi::cvar_set (qstr::vr_revolver_open_flick_arm_share, qstr::n1_2);
	// float g7 = VR_Revolver_SwingGuard(h, 1, 0);
	g7 = qc::VR_Revolver_SwingGuard (Ent (h), 1.0f, 0.0f);
	// cvar_set("vr_revolver_open_flick_arm_share", ftos(gs0));
	bi::cvar_set (qstr::vr_revolver_open_flick_arm_share, Str (QI (bi::ftos (gs0).bits ())));
	// cvar_set("vr_revolver_open_swing_hold", ftos(gh0));
	bi::cvar_set (qstr::vr_revolver_open_swing_hold, Str (QI (bi::ftos (gh0).bits ())));
	// h.rvh_arm = 0.3;
	QSETF (h, fld::rvh_arm, 778286, 0.300000012f);
	// h.rvh_wrist = 0.1;
	QSETF (h, fld::rvh_wrist, 778288, 0.100000001f);
	// float s1 = VR_Revolver_ArmShare(h);
	s1 = qc::VR_Revolver_ArmShare (Ent (h));
	// h.rvh_arm = h.rvh_wrist = 0;
	QSETF (h, fld::rvh_wrist, 778293, 0.0f);
	QSETF (h, fld::rvh_arm, 778295, 0.0f);
	// float s2 = VR_Revolver_ArmShare(h);
	s2 = qc::VR_Revolver_ArmShare (Ent (h));
	// VR_Test_Check(!g1 && g2 && g3 && !g4 && g5 && !g6 && !g7,
	t0 = ((((!g1) && g2) && g3) && (!g4)) && g5;
	t0 = t0 && (!g6);
	t0 = t0 && (!g7);
	// "0.1 s after a blow refused (%g), 0.5 s after goes (%g); off goes (%g)", g1, g2, g3, g4, g5, g6, g7));
	bi::sprintf (qstr::the_swing_guard_a_flick_with, g1, g2, g3, g4, g5, g6, g7);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(fabs(s1 - 0.75) < 0.001 && s2 == 0, sprintf("the arm's share: 0.3 m to the wrist's 0.1 m %g (want 0.75), still %g", s1, s2));
	t0 = qbi::fabs (s1 - 0.75f) < 0.00100000005f;
	t0 = t0 && (s2 == 0.0f);
	bi::sprintf (qstr::the_arm_s_share_0_3, s1, s2);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// float pe0 = cvar_hget(cvarh_vr_revolver_eject_speed);
	pe0 = qbi::cvar_hget (G->cvarh_vr_revolver_eject_speed);
	// cvar_set("vr_revolver_eject_speed", "1");
	bi::cvar_set (qstr::vr_revolver_eject_speed, qstr::n1_2);
	// float p1 = 0;
	p1 = 0.0f;
	// for(k = 0; k < 40 && !p1; k++) { p1 = VR_Revolver_PushStep(h, 1.5, (k & 1) ? 75 : 20, (k & 4) ? 900 : 200, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 40.0f) && (!p1)))
			break;
		if ((float)((int)k & (int)1.0f) != 0.0f)
		{
			ternary = 75.0f;
		}
		else
		{
			ternary = 20.0f;
		}
		if ((float)((int)k & (int)4.0f) != 0.0f)
		{
			ternary_77530 = 900.0f;
		}
		else
		{
			ternary_77530 = 200.0f;
		}
		p1 = qc::VR_Revolver_PushStep (Ent (h), 1.5f, ternary, ternary_77530, dt);
		k = k + 1.0f;
	}
	// float p1k = k;
	p1k = k;
	// h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
	QSETF (h, fld::rvh_ejframes, 778368, 0.0f);
	QSETF (h, fld::rvh_ejpeak, 778370, 0.0f);
	QSETF (h, fld::rvh_ejrun, 778372, 0.0f);
	// float p2 = 0;
	p2 = 0.0f;
	// for(k = 0; k < 40 && !p2; k++) { p2 = VR_Revolver_PushStep(h, (k & 2) ? -1.2 : 1.2, 10, 100, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 40.0f) && (!p2)))
			break;
		if ((float)((int)k & (int)2.0f) != 0.0f)
		{
			ternary_77533 = -1.20000005f;
		}
		else
		{
			ternary_77533 = 1.20000005f;
		}
		p2 = qc::VR_Revolver_PushStep (Ent (h), ternary_77533, 10.0f, 100.0f, dt);
		k = k + 1.0f;
	}
	// h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
	QSETF (h, fld::rvh_ejframes, 778395, 0.0f);
	QSETF (h, fld::rvh_ejpeak, 778397, 0.0f);
	QSETF (h, fld::rvh_ejrun, 778399, 0.0f);
	// float p3 = 0;
	p3 = 0.0f;
	// for(k = 0; k < 40 && !p3; k++) { p3 = VR_Revolver_PushStep(h, 1.5, 75, 100, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 40.0f) && (!p3)))
			break;
		p3 = qc::VR_Revolver_PushStep (Ent (h), 1.5f, 75.0f, 100.0f, dt);
		k = k + 1.0f;
	}
	// h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
	QSETF (h, fld::rvh_ejframes, 778416, 0.0f);
	QSETF (h, fld::rvh_ejpeak, 778418, 0.0f);
	QSETF (h, fld::rvh_ejrun, 778420, 0.0f);
	// float p4 = 0;
	p4 = 0.0f;
	// for(k = 0; k < 40 && !p4; k++) { p4 = VR_Revolver_PushStep(h, 1.9, 10, 900, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 40.0f) && (!p4)))
			break;
		p4 = qc::VR_Revolver_PushStep (Ent (h), 1.89999998f, 10.0f, 900.0f, dt);
		k = k + 1.0f;
	}
	// h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
	QSETF (h, fld::rvh_ejframes, 778437, 0.0f);
	QSETF (h, fld::rvh_ejpeak, 778439, 0.0f);
	QSETF (h, fld::rvh_ejrun, 778441, 0.0f);
	// float p5 = 0;
	p5 = 0.0f;
	// for(k = 0; k < 40 && !p5; k++) { p5 = VR_Revolver_PushStep(h, 0.8, 10, 100, dt); }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 40.0f) && (!p5)))
			break;
		p5 = qc::VR_Revolver_PushStep (Ent (h), 0.800000012f, 10.0f, 100.0f, dt);
		k = k + 1.0f;
	}
	// h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
	QSETF (h, fld::rvh_ejframes, 778458, 0.0f);
	QSETF (h, fld::rvh_ejpeak, 778460, 0.0f);
	QSETF (h, fld::rvh_ejrun, 778462, 0.0f);
	// cvar_set("vr_revolver_eject_speed", ftos(pe0));
	bi::cvar_set (qstr::vr_revolver_eject_speed, Str (QI (bi::ftos (pe0).bits ())));
	// VR_Test_Check(p1 == 1 && p2 == 0 && p3 == 0 && p4 == 0 && p5 == 0,
	t0 = (p1 == 1.0f) && (p2 == 0.0f);
	t0 = t0 && (p3 == 0.0f);
	t0 = t0 && (p4 == 0.0f);
	t0 = t0 && (p5 == 0.0f);
	// sprintf("the eject push: curved and wiggling goes after %g frames (%g); wiggle %g, far off %g, fast turn %g, slow %g (want 0)", p1k, p1, p2, p3, p4, p5));
	bi::sprintf (qstr::the_eject_push_curved_and_wiggling, p1k, p1, p2, p3, p4, p5);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// remove(h);
	bi::remove (Ent (h));
	// };
	QCPP_LEAVE ();
	return;
}

// vr_revolver_test.qc:397
void VR_RVP_Start (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVP_Start);
	float ternary_77503;
	int ternary, ternary_77501, ternary_77502;
	// vr_rvp_case = xCase;
	G->vr_rvp_case = xCase;
	// vr_rvp_frames = 0;
	G->vr_rvp_frames = 0.0f;
	// vr_rvp_hitat = 0;
	G->vr_rvp_hitat = 0.0f;
	// cvar_set("vr_ad_projectiles", (xCase < 2 || xCase == 5) ? "1" : "2");
	if ((xCase < 2.0f) || (xCase == 5.0f))
	{
		ternary = qstr::n1_2.id ();
	}
	else
	{
		ternary = qstr::n2.id ();
	}
	bi::cvar_set (qstr::vr_ad_projectiles, Str (ternary));
	// cvar_set("vr_decap_pop_roll", xCase == 4 ? "0" : ftos(vr_rvp_roll0));
	if (xCase == 4.0f)
	{
		ternary_77501 = qstr::n0.id ();
	}
	else
	{
		ternary_77501 = bi::ftos (G->vr_rvp_roll0).id ();
	}
	bi::cvar_set (qstr::vr_decap_pop_roll, Str (ternary_77501));
	// cvar_set("vr_positional_damage", xCase >= 5 ? "0" : ftos(vr_rvp_posdmg0)); // (the ogre's: whichever part each path's hit point is on)
	if (xCase >= 5.0f)
	{
		ternary_77502 = qstr::n0.id ();
	}
	else
	{
		ternary_77502 = bi::ftos (G->vr_rvp_posdmg0).id ();
	}
	bi::cvar_set (qstr::vr_positional_damage, Str (ternary_77502));
	// vr_rvp_g = VR_RVT_Monster(160, xCase >= 5 ? 30 : 0, xCase >= 5);
	if (xCase >= 5.0f)
	{
		ternary_77503 = 30.0f;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	G->vr_rvp_g = qc::VR_RVT_Monster (160.0f, ternary_77503, float (xCase >= 5.0f));
	// vr_rvp_g.enemy = vr_rvt_player;
	G->vr_rvp_g.set (&qfields::enemy, G->vr_rvt_player);
	// vr_rvp_g.th_pain = SUB_NullPain;
	G->vr_rvp_g.set (&qfields::th_pain, G->SUB_NullPain);
	// vr_rvp_pops0 = vr_decap_pops;
	G->vr_rvp_pops0 = G->vr_decap_pops;
	// vr_rvp_health0 = vr_rvp_g.health;
	G->vr_rvp_health0 = E (G->vr_rvp_g)->health;
	// };
}

// vr_revolver_test.qc:413
void VR_RVP_Fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVP_Fire);
	float head, ternary, ad, t0;
	int g_, ternary_77510;
	glm::vec3 to, dir, v0;
	// entity g = vr_rvp_g;
	g_ = G->vr_rvp_g.ofs ();
	// entity os = self;
	// self = vr_rvt_player;
	const SelfScope selfScope (G->vr_rvt_player);
	// float head = vr_rvp_case == 0 || vr_rvp_case == 2 || vr_rvp_case == 4;
	t0 = (G->vr_rvp_case == 0.0f) || (G->vr_rvp_case == 2.0f);
	head = t0 || (G->vr_rvp_case == 4.0f);
	// vector to = g.origin + '0 0 1' * (vr_rvp_case >= 5 ? 0 : 6);
	v0 = E (g_)->origin;
	if (G->vr_rvp_case >= 5.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 6.0f;
	}
	to = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ternary);
	// if(head && VR_Decap_HeadZone(g))
	if (head != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Decap_HeadZone (Ent (g_));
	}
	if (head && F (OFS_RETURN))
	{
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// to = g.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
		v0 = E (g_)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		to = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	}
	// vector dir = normalize(to - VRGetMuzzlePos(cVR_MainHand));
	dir = qbi::normalize (to - ((E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f)));
	// float ad = AD_Pellets(self);
	ad = qc::AD_Pellets (G->self);
	// if(vr_rvp_case == 4)
	if (G->vr_rvp_case == 4.0f)
	{
		// VRGiveEntWeapon(self, cVR_MainHand, WID_SHOTGUN, 0, 6);
		qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, 4.0f, 0.0f, 6.0f);
		// vr_pellet_damage = cvar_hget(cvarh_vr_dmg_shotgun); // (W_FireShotgun's)
		G->vr_pellet_damage = qbi::cvar_hget (G->cvarh_vr_dmg_shotgun);
		// vr_decap_weapon = QVR_DECAP_SHOTGUN;
		G->vr_decap_weapon = qk::QVR_DECAP_SHOTGUN;
		// FireBullets(cVR_MainHand, 6, dir, '0 0 0');
		qc::FireBullets (qk::cVR_MainHand, 6.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_decap_weapon = 0;
		G->vr_decap_weapon = 0.0f;
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// else
		// VRGiveEntWeapon(self, cVR_MainHand, WID_REVOLVER, 0, RV_CHAMBERS);
	}
	else
	{
		qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, 31.0f, 0.0f, qk::RV_CHAMBERS);
		// VR_Revolver_SlugBegin(); // (W_FireRevolver's)
		qc::VR_Revolver_SlugBegin (game::self ());
		// FireBullets(cVR_MainHand, 1, dir, '0 0 0');
		qc::FireBullets (qk::cVR_MainHand, 1.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_Revolver_SlugEnd();
		qc::VR_Revolver_SlugEnd ();
		// dprint(sprintf("rvpop: case %g fired at %s's %s, AD's pellets %g\n", vr_rvp_case, g.classname, head ? "head" : "body", ad));
	}
	if (head != 0.0f)
	{
		ternary_77510 = qstr::head.id ();
	}
	else
	{
		ternary_77510 = qstr::body.id ();
	}
	bi::dprint (bi::sprintf (qstr::rvpop_case_g_fired_at_s, G->vr_rvp_case, E (g_)->classname.bits (), ternary_77510, ad));
	// self = os;
	// };
}

// vr_revolver_test.qc:447
void VR_RVP_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVP_Frame);
	float timedout, c, popped, dealt, scale, ternary_77507, near_, t0, t1, t2;
	int g_, path, ternary;
	// entity g = vr_rvp_g;
	g_ = G->vr_rvp_g.ofs ();
	// vr_rvp_frames++;
	G->vr_rvp_frames = G->vr_rvp_frames + 1.0f;
	// if(g.health > 0)
	if (E (g_)->health > 0.0f)
	{
		// g.nextthink = 0; // (it stands as it is: no attack, no grenade into the next one)
		Ent (g_).set (&qfields::nextthink, 0.0f);
	}
	// if(vr_rvp_frames == 2)
	if (G->vr_rvp_frames == 2.0f)
	{
		// vr_rvp_health0 = g.health; // (its health as it has started: walkmonster_start_go's)
		G->vr_rvp_health0 = E (g_)->health;
		// VR_RVP_Fire();
		qc::VR_RVP_Fire ();
	}
	// if(vr_rvp_frames > 2 && !vr_rvp_hitat && (g.health < vr_rvp_health0 || g.vr_decap_died || g.deadflag != DEAD_NO))
	t1 = !G->vr_rvp_hitat;
	t0 = (G->vr_rvp_frames > 2.0f) && t1;
	if (QI (t0))
	{
		t2 = E (g_)->vr_decap_died;
		t1 = ((E (g_)->health < G->vr_rvp_health0) || t2) || E (g_)->deadflag != qk::DEAD_NO;
	}
	if (t0 && t1)
	{
		// vr_rvp_hitat = vr_rvp_frames;
		G->vr_rvp_hitat = G->vr_rvp_frames;
	}
	// float timedout = vr_rvp_frames >= 150;
	timedout = G->vr_rvp_frames >= 150.0f;
	// if(!(vr_rvp_hitat && vr_rvp_frames >= vr_rvp_hitat + 30) && !timedout)
	t0 = G->vr_rvp_hitat != 0.0f;
	if (QI (t0))
	{
		t0 = G->vr_rvp_frames >= (G->vr_rvp_hitat + 30.0f);
	}
	if ((!(G->vr_rvp_hitat && t0)) && (!timedout))
	{
		// return;
		return;
	}
	// float c = vr_rvp_case;
	c = G->vr_rvp_case;
	// string path = (c < 2 || c == 5) ? "hitscan" : "AD's projectile";
	if ((c < 2.0f) || (c == 5.0f))
	{
		ternary = qstr::hitscan.id ();
	}
	else
	{
		ternary = qstr::ad_s_projectile.id ();
	}
	path = ternary;
	// float popped = vr_decap_pops > vr_rvp_pops0 || g.vr_headless;
	popped = (G->vr_decap_pops > G->vr_rvp_pops0) || E (g_)->vr_headless;
	// if(timedout)
	if (timedout != 0.0f)
	{
		// VR_Test_Check(FALSE, sprintf("case %g (%s): timed out, the shot never hurt it", c, path));
		bi::sprintf (qstr::case_g_s_timed_out_the, c, path);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// else if(c == 0 || c == 2)
	}
	else if ((c == 0.0f) || (c == 2.0f))
	{
		// vr_decap_pops - vr_rvp_pops0, g.vr_headless, g.health));
		bi::sprintf (qstr::s_slug_at_a_grunt_s,
		             path,
		             popped,
		             G->vr_decap_pops - G->vr_rvp_pops0,
		             E (g_)->vr_headless,
		             E (g_)->health);
		qc::VR_Test_Check (popped, Str (QI (F (OFS_RETURN))));
		// else if(c == 1 || c == 3)
	}
	else if ((c == 1.0f) || (c == 3.0f))
	{
		// VR_Test_Check(!popped, sprintf("%s slug at a grunt's body: popped %g (want 0; health %g)", path, popped, g.health));
		t0 = !popped;
		bi::sprintf (qstr::s_slug_at_a_grunt_s_2, path, popped, E (g_)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// else if(c == 4)
	}
	else if (c == 4.0f)
	{
		// VR_Test_Check(popped, sprintf("%s shotgun blast at a grunt's head: popped %g", path, popped));
		bi::sprintf (qstr::s_shotgun_blast_at_a_grunt, path, popped);
		qc::VR_Test_Check (popped, Str (QI (F (OFS_RETURN))));
		// else
		// float dealt = vr_rvp_health0 - g.health;
	}
	else
	{
		dealt = G->vr_rvp_health0 - E (g_)->health;
		// float scale = max(0.001, c == 6 ? cvar_hget(cvarh_vr_ad_pellet_damage) : 1);
		if (c == 6.0f)
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_ad_pellet_damage);
			ternary_77507 = t0;
		}
		else
		{
			ternary_77507 = 1.0f;
		}
		scale = qbi::max_ (0.00100000005f, ternary_77507);
		// if(c == 5)
		if (c == 5.0f)
		{
			// vr_rvp_ogre = dealt;
			G->vr_rvp_ogre = dealt;
			// VR_Test_Check(dealt > 0, sprintf("%s slug into an ogre's body: %.1f dealt", path, dealt));
			t0 = dealt > 0.0f;
			bi::sprintf (qstr::s_slug_into_an_ogre_s, path, dealt);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// float near = fabs(dealt / scale - vr_rvp_ogre) <= 0.08 * vr_rvp_ogre;
		}
		else
		{
			near_ = qbi::fabs ((dealt / scale) - G->vr_rvp_ogre) <= (0.0799999982f * G->vr_rvp_ogre);
			// path, dealt, dealt / scale, vr_rvp_ogre, cvar_hget(cvarh_vr_revolver_heavy_mult)));
			t0 = dealt / scale;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_heavy_mult);
			bi::sprintf (qstr::s_slug_into_an_ogre_s_2, path, dealt, t0, G->vr_rvp_ogre, F (OFS_RETURN));
			qc::VR_Test_Check (near_, Str (QI (F (OFS_RETURN))));
			// remove(g);
		}
	}
	bi::remove (Ent (g_));
	// vr_rvp_g = world;
	G->vr_rvp_g = G->world;
	// if(c + 1 < VR_RVP_CASES)
	if ((c + 1.0f) < qk::VR_RVP_CASES)
	{
		// VR_RVP_Start(c + 1);
		qc::VR_RVP_Start (c + 1.0f);
		// return;
		return;
	}
	// cvar_set("vr_ad_projectiles", ftos(vr_rvp_proj0));
	bi::cvar_set (qstr::vr_ad_projectiles, Str (QI (bi::ftos (G->vr_rvp_proj0).bits ())));
	// cvar_set("vr_decap_pop_roll", ftos(vr_rvp_roll0));
	bi::cvar_set (qstr::vr_decap_pop_roll, Str (QI (bi::ftos (G->vr_rvp_roll0).bits ())));
	// cvar_set("vr_ad_pellet_spread", ftos(vr_rvp_spread0));
	bi::cvar_set (qstr::vr_ad_pellet_spread, Str (QI (bi::ftos (G->vr_rvp_spread0).bits ())));
	// cvar_set("vr_revolver_dmg_random", ftos(vr_rvp_random0));
	bi::tune_set (qstr::vr_revolver_dmg_random, Str (QI (bi::ftos (G->vr_rvp_random0).bits ())));
	// cvar_set("vr_positional_damage", ftos(vr_rvp_posdmg0));
	bi::cvar_set (qstr::vr_positional_damage, Str (QI (bi::ftos (G->vr_rvp_posdmg0).bits ())));
	// if(!vr_rvt_notarget) vr_rvt_player.flags = vr_rvt_player.flags - (vr_rvt_player.flags & FL_NOTARGET);
	if (!QI (G->vr_rvt_notarget))
	{
		t0 = E (G->vr_rvt_player)->flags - (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET);
		G->vr_rvt_player.set (&qfields::flags, t0);
	}
	// vr_rvp_on = FALSE;
	G->vr_rvp_on = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_revolver_test.qc:537
void VR_RVR_ClearRounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVR_ClearRounds);
	int e, nx;
	// entity e = find(world, classname, VR_RELOAD_CLASS);
	e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity nx = find(e, classname, VR_RELOAD_CLASS);
		nx = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
		// if(!e.carry_player) { remove(e); }
		if (!E (e)->carry_player)
		{
			bi::remove (Ent (e));
		}
		// e = nx;
		e = nx;
	}
	// }
	// };
}

// vr_revolver_test.qc:548
float VR_RVR_CountClass (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVR_CountClass);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, xClass);
	e = bi::find (G->world, fld::classname, xClass).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n++;
		n = n + 1.0f;
		// e = find(e, classname, xClass);
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_revolver_test.qc:561
void VR_RVR_Set (Ent r, float xBits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVR_Set);
	// r.wi_rv = xBits;
	r.set (&qfields::wi_rv, xBits);
	// r.wi_rv_open = 1;
	r.set (&qfields::wi_rv_open, 1.0f);
	// VRSetEntWeaponClip(vr_rvt_player, cVR_MainHand, VR_Revolver_Count(r, 1));
	F (OFS_RETURN) = qc::VR_Revolver_Count (r, 1.0f);
	qc::VRSetEntWeaponClip (G->vr_rvt_player, 1.0f, F (OFS_RETURN));
	// vr_rv_ej_spent = vr_rv_ej_live = vr_rv_loaded = 0;
	G->vr_rv_loaded = 0.0f;
	G->vr_rv_ej_live = 0.0f;
	G->vr_rv_ej_spent = 0.0f;
	// };
}

// vr_revolver_test.qc:569
void VR_RVR_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVR_End);
	float t0;
	// VR_RVR_ClearRounds();
	qc::VR_RVR_ClearRounds ();
	// VR_NPT_Freeze(FALSE);
	qc::VR_NPT_Freeze (0.0f);
	// cvar_set("vr_reload_mode_revolver", ftos(vr_rvr_mode));
	bi::cvar_set (qstr::vr_reload_mode_revolver, Str (QI (bi::ftos (G->vr_rvr_mode).bits ())));
	// cvar_set("vr_revolver_spent_first", ftos(vr_rvr_spent0));
	bi::cvar_set (qstr::vr_revolver_spent_first, Str (QI (bi::ftos (G->vr_rvr_spent0).bits ())));
	// cvar_set("vr_revolver_shell_pairs", ftos(vr_rvr_pairs0));
	bi::cvar_set (qstr::vr_revolver_shell_pairs, Str (QI (bi::ftos (G->vr_rvr_pairs0).bits ())));
	// cvar_set("vr_weapon_grip_mode", ftos(vr_rvt_grip));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_rvt_grip).bits ())));
	// localcmd("vr_mock_button main secondary 0\n");
	bi::localcmd (qstr::vr_mock_button_main_secondary_0);
	// if(!vr_rvt_notarget) vr_rvt_player.flags = vr_rvt_player.flags - (vr_rvt_player.flags & FL_NOTARGET);
	if (!QI (G->vr_rvt_notarget))
	{
		t0 = E (G->vr_rvt_player)->flags - (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET);
		G->vr_rvt_player.set (&qfields::flags, t0);
	}
	// vr_rvr_step = 0;
	G->vr_rvr_step = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_revolver_test.qc:582
void VR_RVR_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVR_Next);
	// void() VR_RVR_Next = { vr_rvr_step++; vr_rvr_frames = 0; };
	G->vr_rvr_step = G->vr_rvr_step + 1.0f;
	G->vr_rvr_frames = 0.0f;
}

// vr_revolver_test.qc:588
void VR_RVR_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVR_Frame);
	float t1 = F (77524); // (read before written on a path: the VM's slot)
	float s, offReady, onReady, before, ternary, ternary_77509, used, snd0, lo, hi, single, ternary_77516, took,
	    ternary_77518, ternary_77520, ternary_77521, t0, t4, t6, t7, t8;
	int p, os, rec, h, sh, ternary_77510, kept, loose, t5;
	glm::vec3 v0;
	// entity p = vr_rvt_player;
	p = G->vr_rvt_player.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// vr_rvr_frames++;
	G->vr_rvr_frames = G->vr_rvr_frames + 1.0f;
	// entity rec = VR_RVT_Rec();
	rec = qc::VR_RVT_Rec ().ofs ();
	// entity h = VR_Revolver_Hand(p, cVR_MainHand);
	h = qc::VR_Revolver_Hand (Ent (p), qk::cVR_MainHand).ofs ();
	// float s = vr_rvr_step;
	s = G->vr_rvr_step;
	// if(vr_rvr_frames > 72 * 10 || (s > 1 && !rec)) // (a safety net only: a stuck step, the revolver gone)
	t0 = G->vr_rvr_frames > 720.0f;
	if (!QI (t0))
	{
		t1 = (s > 1.0f) && QCPP_ENOT (rec);
	}
	if (t0 || t1)
	{
		// WeaponIdToWeaponName(VRGetEntWeapon(p, cVR_MainHand))));
		t0 = E (p)->weapon;
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (t0 + (E (p)->weapon2 * 0.0f)).id ();
		bi::sprintf (qstr::step_g_timed_out_or_its, s, F (OFS_RETURN));
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_RVR_End();
		qc::VR_RVR_End ();
		// self = os;
		G->self = Ent (os);
		// return;
		return;
	}
	// if(s == 1)
	switch (qcpp_case (s))
	{
		case 1:
			// if(time < p.vr_readytime) { vr_rvr_frames = 0; }
			if (G->time < E (p)->vr_readytime)
			{
				G->vr_rvr_frames = 0.0f;
				// else if(vr_rvr_frames == 1) { localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"); }
			}
			else
			{
				switch (qcpp_case (G->vr_rvr_frames))
				{
					case 1:
						bi::localcmd (qstr::vr_mock_hand_main_0_15);
						// else if(vr_rvr_frames == 12)
						break;
					case 12:
						// cvar_set("vr_reload_mode_revolver", "3");
						bi::cvar_set (qstr::vr_reload_mode_revolver, qstr::n3);
						// cvar_set("vr_revolver_spent_first", "1");
						bi::cvar_set (qstr::vr_revolver_spent_first, qstr::n1_2);
						// cvar_set("vr_revolver_shell_pairs", "1");
						bi::cvar_set (qstr::vr_revolver_shell_pairs, qstr::n1_2);
						// p.flags = p.flags | FL_GODMODE;
						Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
						// p.ammo_shells = 100;
						Ent (p).set (&qfields::ammo_shells, 100.0f);
						// VR_WeaponUtil_EntAddWeapon(p, WID_REVOLVER);
						qc::VR_WeaponUtil_EntAddWeapon (Ent (p), 31.0f);
						// VRGiveEntWeapon(p, cVR_MainHand, WID_REVOLVER, 0, RV_CHAMBERS);
						qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 31.0f, 0.0f, qk::RV_CHAMBERS);
						// W_SetCurrentAmmoFor(cVR_MainHand);
						qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
						// if(VRGetEntWeapon(p, cVR_OffHand) != WID_FIST) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
						t4 = E (p)->weapon2;
						if (((E (p)->weapon * 0.0f) + t4) != 0.0f)
						{
							qc::VRGiveEntWeapon (Ent (p), 0.0f, 0.0f, 0.0f, 0.0f);
						}
						// else if(vr_rvr_frames == 16)
						break;
					case 16:
						// VR_Test_Check(rec && VR_Reload_ManualInHand(p, cVR_MainHand), "a revolver in the main hand, loaded by hand");
						if (rec)
						{
							F (OFS_RETURN) = qc::VR_Reload_ManualInHand (Ent (p), qk::cVR_MainHand);
						}
						qc::VR_Test_Check (float (QF (rec) && F (OFS_RETURN)), qstr::a_revolver_in_the_main_hand);
						// if(rec) { VR_RVR_Set(rec, VR_RVR_LSLS_L); }
						if (rec)
						{
							qc::VR_RVR_Set (Ent (rec), qk::VR_RVR_LSLS_L);
						}
						// VR_RVR_Next();
						qc::VR_RVR_Next ();
						break;
				}
			}
			// else if(s == 2)
			break;
		case 2:
			// if(vr_rvr_frames == 30) { localcmd("vr_mock_button main secondary 1\n"); }
			if (G->vr_rvr_frames == 30.0f)
			{
				// rveject: what B/Y meets (a run that dropped nothing: the cylinder home before the press, the reload not
				// manual, flat-screen play)
				Con_Printf ("rvreload: B/Y pressed: cylinder %s, a manual reload %d, flat-screen play %d\n",
				            rec && E (rec)->wi_rv_open != 0.0f ? "out" : "home",
				            static_cast<int> (qc::VR_Reload_ManualInHand (Ent (p), 1.0f)),
				            static_cast<int> (qc::VR_FlatPlay (Ent (p))));
				bi::localcmd (qstr::vr_mock_button_main_secondary_1);
			}
			// if(vr_rvr_frames == 33) { localcmd("vr_mock_button main secondary 0\n"); }
			if (G->vr_rvr_frames == 33.0f)
			{
				bi::localcmd (qstr::vr_mock_button_main_secondary_0);
			}
			// if(vr_rv_ej_spent + vr_rv_ej_live > 0 || vr_rvr_frames == 60)
			if (((G->vr_rv_ej_spent + G->vr_rv_ej_live) > 0.0f) || (G->vr_rvr_frames == 60.0f))
			{
				// VR_Test_Check(vr_rv_ej_spent == 2 && vr_rv_ej_live == 0 && VR_Revolver_Count(rec, 1) == 3 && VR_Revolver_Count(rec, 2) == 0 && VRGetWeaponClip(cVR_MainHand) ==
				t6 = G->vr_rv_ej_live == 0.0f;
				t5 = QI ((G->vr_rv_ej_spent == 2.0f) && t6);
				if (t5)
				{
					t6 = qc::VR_Revolver_Count (Ent (rec), 1.0f) == 3.0f;
				}
				t5 = QI (QF (t5) && t6);
				if (t5)
				{
					t6 = qc::VR_Revolver_Count (Ent (rec), 2.0f) == 0.0f;
				}
				t5 = QI (QF (t5) && t6);
				if (t5)
				{
					t6 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 3.0f;
				}
				t5 = QI (QF (t5) && t6);
				// vr_rv_ej_spent, vr_rv_ej_live, VR_Revolver_Desc(rec), VRGetWeaponClip(cVR_MainHand)));
				I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
				t6 = F (OFS_RETURN);
				F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
				bi::sprintf (qstr::b_y_spent_first_g_spent, G->vr_rv_ej_spent, G->vr_rv_ej_live, t6, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
				// VR_Test_Check(!VR_Revolver_EjectReady(h), "right after it the motions don't eject again (the rod still out)");
				qc::VR_Test_Check (float (!qc::VR_Revolver_EjectReady (Ent (h))), qstr::right_after_it_the_motions_don);
				// VR_RVR_Next();
				qc::VR_RVR_Next ();
			}
			// else if(s == 3)
			break;
		case 3:
			// if(vr_rvr_frames == 30) { localcmd("vr_mock_button main secondary 1\n"); }
			if (G->vr_rvr_frames == 30.0f)
			{
				bi::localcmd (qstr::vr_mock_button_main_secondary_1);
			}
			// if(vr_rvr_frames == 33) { localcmd("vr_mock_button main secondary 0\n"); }
			if (G->vr_rvr_frames == 33.0f)
			{
				bi::localcmd (qstr::vr_mock_button_main_secondary_0);
			}
			// if(vr_rv_ej_live > 0 || vr_rvr_frames == 60)
			if ((G->vr_rv_ej_live > 0.0f) || (G->vr_rvr_frames == 60.0f))
			{
				// VR_Test_Check(vr_rv_ej_spent == 2 && vr_rv_ej_live == 3 && VR_Revolver_Desc(rec) == "------" &&
				t6 = G->vr_rv_ej_live == 3.0f;
				t5 = QI ((G->vr_rv_ej_spent == 2.0f) && t6);
				if (t5)
				{
					t6 = QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::dash_dash_dash_dash_dash_dash);
				}
				t5 = QI (QF (t5) && t6);
				if (t5)
				{
					// VRGetWeaponClip(cVR_MainHand) == 0 && VR_RVT_BlueRounds() >= 3,
					t6 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f;
				}
				t5 = QI (QF (t5) && t6);
				if (t5)
				{
					t6 = qc::VR_RVT_BlueRounds () >= 3.0f;
				}
				t5 = QI (QF (t5) && t6);
				// vr_rv_ej_spent, vr_rv_ej_live, VR_Revolver_Desc(rec), VRGetWeaponClip(cVR_MainHand), VR_RVT_BlueRounds()));
				I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
				t6 = F (OFS_RETURN);
				t7 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
				F (OFS_RETURN) = qc::VR_RVT_BlueRounds ();
				bi::sprintf (qstr::b_y_again_the_live_ones, G->vr_rv_ej_spent, G->vr_rv_ej_live, t6, t7, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
				// VR_RVR_ClearRounds();
				qc::VR_RVR_ClearRounds ();
				// VR_RVR_Next();
				qc::VR_RVR_Next ();
			}
			// else if(s == 4 && vr_rvr_frames == 2)
			break;
		default:
			if ((s == 4.0f) && (G->vr_rvr_frames == 2.0f))
			{
				// VR_RVR_Set(rec, 1 + 4 * 1 + 64 * 1); // L L - L - -
				qc::VR_RVR_Set (Ent (rec), 69.0f);
				// VR_Revolver_Eject(cVR_MainHand, rec, "test: none spent", '0 0 0');
				qc::VR_Revolver_Eject (qk::cVR_MainHand, Ent (rec), qstr::test_none_spent, glm::vec3 (0.0f, 0.0f, 0.0f));
				// VR_Test_Check(vr_rv_ej_spent == 0 && vr_rv_ej_live == 3 && VR_Revolver_Desc(rec) == "------" && VRGetWeaponClip(cVR_MainHand) == 0,
				t6 = G->vr_rv_ej_live == 3.0f;
				t5 = QI ((G->vr_rv_ej_spent == 0.0f) && t6);
				if (t5)
				{
					t6 = QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::dash_dash_dash_dash_dash_dash);
				}
				t5 = QI (QF (t5) && t6);
				if (t5)
				{
					t6 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f;
				}
				t5 = QI (QF (t5) && t6);
				// VR_Revolver_Desc(rec)));
				I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
				bi::sprintf (qstr::none_spent_all_at_once_g, G->vr_rv_ej_spent, G->vr_rv_ej_live, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
				// cvar_set("vr_revolver_spent_first", "0");
				bi::cvar_set (qstr::vr_revolver_spent_first, qstr::n0);
				// VR_RVR_Set(rec, VR_RVR_LSLS_L);
				qc::VR_RVR_Set (Ent (rec), qk::VR_RVR_LSLS_L);
				// VR_Revolver_Eject(cVR_MainHand, rec, "test: the option off", '0 0 0');
				qc::VR_Revolver_Eject (qk::cVR_MainHand, Ent (rec), qstr::test_the_option_off, glm::vec3 (0.0f, 0.0f, 0.0f));
				// VR_Test_Check(vr_rv_ej_spent == 2 && vr_rv_ej_live == 3 && VR_Revolver_Desc(rec) == "------" && VRGetWeaponClip(cVR_MainHand) == 0,
				t6 = G->vr_rv_ej_live == 3.0f;
				t5 = QI ((G->vr_rv_ej_spent == 2.0f) && t6);
				if (t5)
				{
					t6 = QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::dash_dash_dash_dash_dash_dash);
				}
				t5 = QI (QF (t5) && t6);
				if (t5)
				{
					t6 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f;
				}
				t5 = QI (QF (t5) && t6);
				// vr_rv_ej_live, VR_Revolver_Desc(rec)));
				I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
				bi::sprintf (qstr::spent_first_off_all_at_once, G->vr_rv_ej_spent, G->vr_rv_ej_live, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
				// float offReady = VR_Revolver_EjectReady(h);
				offReady = qc::VR_Revolver_EjectReady (Ent (h));
				// cvar_set("vr_revolver_spent_first", "1");
				bi::cvar_set (qstr::vr_revolver_spent_first, qstr::n1_2);
				// float onReady = VR_Revolver_EjectReady(h);
				onReady = qc::VR_Revolver_EjectReady (Ent (h));
				// h.rvh_rod = time - 0.01;
				Ent (h).set (&qfields::rvh_rod, G->time - 0.00999999978f);
				// VR_Test_Check(offReady && !onReady && VR_Revolver_EjectReady(h),
				t5 = QI (offReady && (!onReady));
				if (t5)
				{
					F (OFS_RETURN) = qc::VR_Revolver_EjectReady (Ent (h));
				}
				t5 = QI (QF (t5) && F (OFS_RETURN));
				// onReady, VR_Revolver_EjectReady(h)));
				F (OFS_RETURN) = qc::VR_Revolver_EjectReady (Ent (h));
				bi::sprintf (qstr::the_motions_guard_off_g_want, offReady, onReady, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
				// VR_RVR_ClearRounds();
				qc::VR_RVR_ClearRounds ();
				// VR_RVR_Next();
				qc::VR_RVR_Next ();
				// else if(s == 5 && vr_rvr_frames == 2)
			}
			else
			{
				t6 = G->vr_rvr_frames == 2.0f;
				t5 = QI ((s == 5.0f) && t6);
				if (t5)
				{
					// VR_RVR_Set(rec, 0);
					qc::VR_RVR_Set (Ent (rec), 0.0f);
					// float before = p.ammo_shells;
					before = E (p)->ammo_shells;
					// VR_Reload_Take(cVR_OffHand);
					qc::VR_Reload_Take (qk::cVR_OffHand);
					// entity sh = VR_Carry_Held(p, cVR_OffHand);
					sh = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					// VR_Test_Check(sh && sh.vr_ammo_count == 2 && sh.skin == 1 && sh.model == VR_RELOAD_PAIR && p.ammo_shells == before - 2,
					if (sh)
					{
						t5 = QI (E (sh)->vr_ammo_count == 2.0f);
					}
					t5 = QI (QF (sh) && QF (t5));
					if (t5)
					{
						t6 = E (sh)->skin == 1.0f;
					}
					t5 = QI (QF (t5) && t6);
					if (t5)
					{
						t6 = QCPP_SEQ (E (sh)->model, G->VR_RELOAD_PAIR_);
					}
					t5 = QI (QF (t5) && t6);
					if (t5)
					{
						t6 = E (p)->ammo_shells == (before - 2.0f);
					}
					t5 = QI (QF (t5) && t6);
					// sh ? sh.vr_ammo_count : -1, sh ? sh.skin : -1, sh ? sh.model : "nothing", before, p.ammo_shells));
					if (sh)
					{
						ternary = E (sh)->vr_ammo_count;
					}
					else
					{
						ternary = -1.0f;
					}
					if (sh)
					{
						ternary_77509 = E (sh)->skin;
					}
					else
					{
						ternary_77509 = -1.0f;
					}
					if (sh)
					{
						ternary_77510 = E (sh)->model.id ();
					}
					else
					{
						ternary_77510 = qstr::nothing.id ();
					}
					bi::sprintf (qstr::the_pouch_with_the_revolver_g,
					             ternary,
					             ternary_77509,
					             ternary_77510,
					             before,
					             E (p)->ammo_shells);
					qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
					// float used = FALSE;
					used = 0.0f;
					// float snd0 = VR_RVR_CountClass("vr_reload_shell2");
					snd0 = qc::VR_RVR_CountClass (qstr::vr_reload_shell2);
					// if(sh)
					if (sh)
					{
						// setorigin(sh, (VR_RVT_ChamberPoint(3) + VR_RVT_ChamberPoint(4)) * 0.5);
						QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (3.0f));
						v0 = QV (OFS_RETURN);
						v0 = v0 + qc::VR_RVT_ChamberPoint (4.0f);
						bi::setorigin (Ent (sh), v0 * 0.5f);
						// used = VR_Revolver_LoadInto(cVR_MainHand, sh, TRUE);
						used = qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (sh), 1.0f);
					}
					// float lo = min(vr_rv_lastch, vr_rv_lastch2);
					lo = qbi::min_ (G->vr_rv_lastch, G->vr_rv_lastch2);
					// float hi = max(vr_rv_lastch, vr_rv_lastch2);
					hi = qbi::max_ (G->vr_rv_lastch, G->vr_rv_lastch2);
					// VR_Test_Check(used && vr_rv_loaded == 2 && lo == 3 && hi == 4 && VRGetWeaponClip(cVR_MainHand) == 2 &&
					t5 = QI ((used && (G->vr_rv_loaded == 2.0f)) && (lo == 3.0f));
					t6 = hi == 4.0f;
					t5 = QI (QF (t5) && t6);
					if (t5)
					{
						t6 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 2.0f;
					}
					t5 = QI (QF (t5) && t6);
					if (t5)
					{
						// VR_Carry_Held(p, cVR_OffHand) == world && VR_RVR_CountClass("vr_reload_shell2") == snd0 + 1,
						I (OFS_RETURN) = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
						t6 = I (OFS_RETURN) == G->world.ofs ();
					}
					t5 = QI (QF (t5) && t6);
					if (t5)
					{
						F (OFS_RETURN) = qc::VR_RVR_CountClass (qstr::vr_reload_shell2);
						t6 = F (OFS_RETURN) == (snd0 + 1.0f);
					}
					t5 = QI (QF (t5) && t6);
					// used, vr_rv_loaded, vr_rv_lastch, vr_rv_lastch2, VRGetWeaponClip(cVR_MainHand), VR_Revolver_Desc(rec),
					F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
					t6 = F (OFS_RETURN);
					I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
					// VR_RVR_CountClass("vr_reload_shell2") - snd0));
					t7 = F (OFS_RETURN);
					t8 = qc::VR_RVR_CountClass (qstr::vr_reload_shell2) - snd0;
					bi::sprintf (qstr::the_pair_at_chambers_3_4, used, G->vr_rv_loaded, G->vr_rv_lastch, G->vr_rv_lastch2, t6, t7, t8);
					qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
					// VR_RVR_Set(rec, 1 + 4 + 16 + 64 + 256);
					qc::VR_RVR_Set (Ent (rec), 341.0f);
					// VR_Reload_Take(cVR_OffHand);
					qc::VR_Reload_Take (qk::cVR_OffHand);
					// sh = VR_Carry_Held(p, cVR_OffHand);
					sh = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					// float single = sh ? sh.vr_ammo_count : -1;
					if (sh)
					{
						ternary_77516 = E (sh)->vr_ammo_count;
					}
					else
					{
						ternary_77516 = -1.0f;
					}
					single = ternary_77516;
					// if(sh)
					if (sh)
					{
						// setorigin(sh, VR_RVT_ChamberPoint(5));
						QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (5.0f));
						bi::setorigin (Ent (sh), QV (OFS_RETURN));
						// VR_Revolver_LoadInto(cVR_MainHand, sh, TRUE);
						qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (sh), 1.0f);
					}
					// VR_Test_Check(single == 1 && vr_rv_loaded == 1 && VRGetWeaponClip(cVR_MainHand) == 6,
					t6 = G->vr_rv_loaded == 1.0f;
					t5 = QI ((single == 1.0f) && t6);
					if (t5)
					{
						t6 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 6.0f;
					}
					t5 = QI (QF (t5) && t6);
					// VRGetWeaponClip(cVR_MainHand)));
					F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
					bi::sprintf (qstr::one_place_left_the_pouch_gives, single, G->vr_rv_loaded, F (OFS_RETURN));
					qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
					// VR_RVR_Set(rec, 1 + 4 + 16 + 64 + 256 * 2);
					qc::VR_RVR_Set (Ent (rec), 597.0f);
					// VR_Reload_Take(cVR_OffHand);
					qc::VR_Reload_Take (qk::cVR_OffHand);
					// sh = VR_Carry_Held(p, cVR_OffHand);
					sh = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					// float took = sh ? sh.vr_ammo_count : -1;
					if (sh)
					{
						ternary_77518 = E (sh)->vr_ammo_count;
					}
					else
					{
						ternary_77518 = -1.0f;
					}
					took = ternary_77518;
					// used = FALSE;
					used = 0.0f;
					// if(sh)
					if (sh)
					{
						// setorigin(sh, VR_RVT_ChamberPoint(5));
						QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (5.0f));
						bi::setorigin (Ent (sh), QV (OFS_RETURN));
						// used = VR_Revolver_LoadInto(cVR_MainHand, sh, TRUE);
						used = qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (sh), 1.0f);
					}
					// entity kept = VR_Carry_Held(p, cVR_OffHand);
					kept = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					// VR_Test_Check(took == 2 && !used && vr_rv_loaded == 1 && vr_rv_lastch == 5 && vr_rv_lastch2 < 0 && kept &&
					t5 = QI ((took == 2.0f) && (!used));
					t5 = QI (QF (t5) && (G->vr_rv_loaded == 1.0f));
					t5 = QI (QF (t5) && (G->vr_rv_lastch == 5.0f));
					t6 = G->vr_rv_lastch2 < 0.0f;
					t5 = QI ((QF (t5) && t6) && QF (kept));
					if (t5)
					{
						// kept.vr_ammo_count == 1 && kept.model == VR_RELOAD_SHELL && VRGetWeaponClip(cVR_MainHand) == 5,
						t6 = E (kept)->vr_ammo_count == 1.0f;
					}
					t5 = QI (QF (t5) && t6);
					if (t5)
					{
						t6 = QCPP_SEQ (E (kept)->model, G->VR_RELOAD_SHELL_);
					}
					t5 = QI (QF (t5) && t6);
					if (t5)
					{
						t6 = qc::VRGetWeaponClip (game::self (), 1.0f) == 5.0f;
					}
					t5 = QI (QF (t5) && t6);
					// took, vr_rv_loaded, vr_rv_lastch, kept ? kept.vr_ammo_count : 0, VRGetWeaponClip(cVR_MainHand)));
					if (kept)
					{
						ternary_77520 = E (kept)->vr_ammo_count;
					}
					else
					{
						ternary_77520 = 0.0f;
					}
					F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
					bi::sprintf (qstr::a_pair_with_one_empty_chamber,
					             took,
					             G->vr_rv_loaded,
					             G->vr_rv_lastch,
					             ternary_77520,
					             F (OFS_RETURN));
					qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
					// if(kept)
					if (kept)
					{
						// VR_Hand_Release(p, cVR_OffHand, "test");
						qc::VR_Hand_Release (Ent (p), qk::cVR_OffHand, qstr::test);
						// kept.carry_player = world;
						Ent (kept).set (&qfields::carry_player, G->world);
						// remove(kept);
						bi::remove (Ent (kept));
					}
					// cvar_set("vr_revolver_shell_pairs", "0");
					bi::cvar_set (qstr::vr_revolver_shell_pairs, qstr::n0);
					// VR_RVR_Set(rec, 0);
					qc::VR_RVR_Set (Ent (rec), 0.0f);
					// VR_Reload_Take(cVR_OffHand);
					qc::VR_Reload_Take (qk::cVR_OffHand);
					// sh = VR_Carry_Held(p, cVR_OffHand);
					sh = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					// single = sh ? sh.vr_ammo_count : -1;
					if (sh)
					{
						ternary_77521 = E (sh)->vr_ammo_count;
					}
					else
					{
						ternary_77521 = -1.0f;
					}
					single = ternary_77521;
					// if(sh)
					if (sh)
					{
						// setorigin(sh, VR_RVT_ChamberPoint(2));
						QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (2.0f));
						bi::setorigin (Ent (sh), QV (OFS_RETURN));
						// VR_Revolver_LoadInto(cVR_MainHand, sh, TRUE);
						qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (sh), 1.0f);
					}
					// entity loose = VR_Reload_MakeRound(0, AID_SHELLS, 2, VR_RVT_ChamberPoint(0), '0 0 0');
					QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (0.0f));
					loose = qc::VR_Reload_MakeRound (0.0f, qk::AID_SHELLS, 2.0f, QV (OFS_RETURN), glm::vec3 (0.0f, 0.0f, 0.0f))
					            .ofs ();
					// used = VR_Revolver_LoadInto(cVR_MainHand, loose, FALSE);
					used = qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (loose), 0.0f);
					// VR_Test_Check(single == 1 && !used && loose.vr_ammo_count == 1 && vr_rv_loaded == 2 && VRGetWeaponClip(cVR_MainHand) == 2,
					t6 = !used;
					t5 = QI ((single == 1.0f) && t6);
					if (t5)
					{
						t6 = E (loose)->vr_ammo_count == 1.0f;
					}
					t5 = QI (QF (t5) && t6);
					t6 = G->vr_rv_loaded == 2.0f;
					t5 = QI (QF (t5) && t6);
					if (t5)
					{
						t6 = qc::VRGetWeaponClip (game::self (), 1.0f) == 2.0f;
					}
					t5 = QI (QF (t5) && t6);
					// single, loose.vr_ammo_count, vr_rv_loaded, VRGetWeaponClip(cVR_MainHand)));
					F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
					bi::sprintf (qstr::pairs_off_the_pouch_gives_g,
					             single,
					             E (loose)->vr_ammo_count,
					             G->vr_rv_loaded,
					             F (OFS_RETURN));
					qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
					// remove(loose);
					bi::remove (Ent (loose));
					// cvar_set("vr_revolver_shell_pairs", "1");
					bi::cvar_set (qstr::vr_revolver_shell_pairs, qstr::n1_2);
					// VR_RVR_End();
					qc::VR_RVR_End ();
				}
				// self = os;
			}
			break;
	}
	G->self = Ent (os);
	// };
}

// vr_revolver_test.qc:760
void VR_Revolver_TestFrame ()
{
	QCPP_ENTERF (21726);
	float t1 = F (77586); // (read before written on a path: the VM's slot)
	float t10 = F (77595); // (read before written on a path: the VM's slot)
	float t12 = F (77597); // (read before written on a path: the VM's slot)
	float t14 = F (77599); // (read before written on a path: the VM's slot)
	float t17 = F (77602); // (read before written on a path: the VM's slot)
	float req, s, cool, before, okAll, blue, c, want, ternary_77517, ternary_77518, ternary_77520, ternary_77523,
	    ternary_77524, chOff, since, spd, r0, afterLoad, holding, slow, fast, cyl, steps, ph, f13, dropped13, sp, lv,
	    want13, along13, f13b, m13, ternary_77553, g13, alive, ternary_77558, ternary_77559, L_, c4, c8, c11, sg8, ssg8,
	    t0, ternary_77570, ternary_77572, ternary_77573, ternary_77575, t0_77585, t2, t5, t6, t8, t9, t16, t26;
	int os0, r4, ternary, ternary_77503, ternary_77504, p, os, rec, ternary_77509, got, sh, hr, ternary_77522, rh,
	    swiped, ternary_77538, g_, ternary_77557, ternary_77560, ternary_77561, a, ternary_77571, rs, t3;
	glm::vec3 way13, d13, v0, v1;
	// float req = cvar_hget(cvarh_vr_rv_test);
	req = qbi::cvar_hget (G->cvarh_vr_rv_test);
	// if(req)
	if (req != 0.0f)
	{
		// cvar_set("vr_rv_test", "0");
		bi::cvar_set (qstr::vr_rv_test, qstr::n0);
		// vr_rvt_player = VR_Player();
		G->vr_rvt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// if(!vr_rvt_player) { dprint("rvtest: no player\n"); return; }
		if (!G->vr_rvt_player)
		{
			bi::dprint (qstr::rvtest_no_player_nl);
			QCPP_LEAVE ();
			return;
		}
		// vr_npt_player = vr_rvt_player; // (the nail pistol's test's helpers: its grunts, its trigger)
		G->vr_npt_player = G->vr_rvt_player;
		// entity os0 = self;
		os0 = G->self.ofs ();
		// self = vr_rvt_player;
		G->self = G->vr_rvt_player;
		// if(req >= 2 && req <= 4)
		if ((req >= 2.0f) && (req <= 4.0f))
		{
			// VR_WeaponUtil_EntAddWeapon(self, WID_REVOLVER);
			qc::VR_WeaponUtil_EntAddWeapon (G->self, 31.0f);
			// VRGiveEntWeapon(self, cVR_MainHand, WID_REVOLVER, 0, RV_CHAMBERS);
			qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, 31.0f, 0.0f, qk::RV_CHAMBERS);
			// W_SetCurrentAmmoFor(cVR_MainHand);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
			// if(req == 3)
			if (req == 3.0f)
			{
				// VRGiveEntWeapon(self, cVR_OffHand, WID_REVOLVER, 0, RV_CHAMBERS);
				qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 31.0f, 0.0f, qk::RV_CHAMBERS);
				// W_SetCurrentAmmoFor(cVR_OffHand);
				qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
			}
			// self.ammo_shells = max(self.ammo_shells, 36);
			F (OFS_RETURN) = qbi::max_ (E (G->self)->ammo_shells, 36.0f);
			QSETF (G->self, fld::ammo_shells, 779587, F (OFS_RETURN));
			// if(req == 4)
			if (req == 4.0f)
			{
				// cvar_set("vr_reload_mode_revolver", "3");
				bi::cvar_set (qstr::vr_reload_mode_revolver, qstr::n3);
				// entity r4 = VRGetEntWeaponInst(self, cVR_MainHand);
				r4 = qc::VRGetEntWeaponInst (G->self, qk::cVR_MainHand).ofs ();
				// r4.wi_rv = 1 + 4 * 2 + 16 * 1 + 64 * 2 + 256 * 0 + 1024 * 1; // (live, spent, live, spent, empty, live)
				QSETF (r4, fld::wi_rv, 779598, 1177.0f);
				// VRSetEntWeaponClip(self, cVR_MainHand, 3);
				qc::VRSetEntWeaponClip (G->self, qk::cVR_MainHand, 3.0f);
				// r4.wi_rv_open = 1;
				QSETF (r4, fld::wi_rv_open, 779604, 1.0f);
			}
			// dprint(sprintf("rvtest: a revolver in %s\n", req == 3 ? "both hands" : (req == 4 ? "the main hand, swung out" :
			if (req == 3.0f)
			{
				ternary = qstr::both_hands.id ();
			}
			else
			{
				if (req == 4.0f)
				{
					ternary_77503 = qstr::the_main_hand_swung_out.id ();
					// "the main hand")));
				}
				else
				{
					ternary_77503 = qstr::the_main_hand.id ();
				}
				ternary = ternary_77503;
			}
			bi::dprint (bi::sprintf (qstr::rvtest_a_revolver_in_s_nl, ternary));
			// self = os0;
			G->self = Ent (os0);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(req == 5)
		if (req == 5.0f)
		{
			// self = os0;
			G->self = Ent (os0);
			// vr_rvt_g = VR_NPT_Grunt(200, WID_REVOLVER, 0);
			G->vr_rvt_g = qc::VR_NPT_Grunt (200.0f, 31.0f, 0.0f);
			// dprint(sprintf("rvtest: an armed grunt with %s\n", vr_rvt_g.vr_ag_prop ? vr_rvt_g.vr_ag_prop.netname : "nothing"));
			if (E (G->vr_rvt_g)->vr_ag_prop)
			{
				ternary_77504 = E (E (G->vr_rvt_g)->vr_ag_prop)->netname.id ();
			}
			else
			{
				ternary_77504 = qstr::nothing.id ();
			}
			bi::dprint (bi::sprintf (qstr::rvtest_an_armed_grunt_with_s, ternary_77504));
			// return;
			QCPP_LEAVE ();
			return;
		}
		// self = os0;
		G->self = Ent (os0);
		// if(req == 6)
		if (req == 6.0f)
		{
			// VR_Test_Begin("rvpop");
			qc::VR_Test_Begin (qstr::rvpop);
			// vr_rvp_proj0 = cvar_hget(cvarh_vr_ad_projectiles);
			G->vr_rvp_proj0 = qbi::cvar_hget (G->cvarh_vr_ad_projectiles);
			// vr_rvp_roll0 = cvar_hget(cvarh_vr_decap_pop_roll);
			G->vr_rvp_roll0 = qbi::cvar_hget (G->cvarh_vr_decap_pop_roll);
			// vr_rvp_spread0 = cvar_hget(cvarh_vr_ad_pellet_spread);
			G->vr_rvp_spread0 = qbi::cvar_hget (G->cvarh_vr_ad_pellet_spread);
			// cvar_set("vr_ad_pellet_spread", "0");
			bi::cvar_set (qstr::vr_ad_pellet_spread, qstr::n0);
			// vr_rvp_random0 = cvar_hget(cvarh_vr_revolver_dmg_random);
			G->vr_rvp_random0 = qbi::cvar_hget (G->cvarh_vr_revolver_dmg_random);
			// vr_rvp_posdmg0 = cvar_hget(cvarh_vr_positional_damage);
			G->vr_rvp_posdmg0 = qbi::cvar_hget (G->cvarh_vr_positional_damage);
			// cvar_set("vr_revolver_dmg_random", "0");
			bi::tune_set (qstr::vr_revolver_dmg_random, qstr::n0);
			// vr_rvt_notarget = (vr_rvt_player.flags & FL_NOTARGET) != 0;
			G->vr_rvt_notarget = (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET) != 0.0f;
			// vr_rvt_player.flags = vr_rvt_player.flags | FL_NOTARGET;
			QSETF (G->vr_rvt_player, fld::flags, 779674, (float)((int)E (G->vr_rvt_player)->flags | (int)qk::FL_NOTARGET));
			// vr_rvp_on = TRUE;
			G->vr_rvp_on = 1.0f;
			// VR_RVP_Start(0);
			qc::VR_RVP_Start (0.0f);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// vr_rvr_mode = cvar_hget(cvarh_vr_reload_mode_revolver);
		G->vr_rvr_mode = qbi::cvar_hget (G->cvarh_vr_reload_mode_revolver);
		// vr_rvr_spent0 = cvar_hget(cvarh_vr_revolver_spent_first);
		G->vr_rvr_spent0 = qbi::cvar_hget (G->cvarh_vr_revolver_spent_first);
		// vr_rvr_pairs0 = cvar_hget(cvarh_vr_revolver_shell_pairs);
		G->vr_rvr_pairs0 = bi::hostpref (G->cvarh_vr_revolver_shell_pairs);
		// vr_rvt_notarget = (vr_rvt_player.flags & FL_NOTARGET) != 0;
		G->vr_rvt_notarget = (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET) != 0.0f;
		// if(req == 7)
		if (req == 7.0f)
		{
			// VR_Test_Begin("rvreload");
			qc::VR_Test_Begin (qstr::rvreload);
			// vr_rvt_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
			G->vr_rvt_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
			// cvar_set("vr_weapon_grip_mode", "1"); // (as rvtest: the gun stays in the hand without the grip held)
			bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1_2);
			// vr_rvt_player.flags = vr_rvt_player.flags | FL_NOTARGET;
			QSETF (G->vr_rvt_player, fld::flags, 779704, (float)((int)E (G->vr_rvt_player)->flags | (int)qk::FL_NOTARGET));
			// VR_NPT_Freeze(TRUE);
			qc::VR_NPT_Freeze (1.0f);
			// vr_rvr_step = 1;
			G->vr_rvr_step = 1.0f;
			// vr_rvr_frames = 0;
			G->vr_rvr_frames = 0.0f;
			// return;
			QCPP_LEAVE ();
			return;
		}
		// cvar_set("vr_revolver_spent_first", "0");
		bi::cvar_set (qstr::vr_revolver_spent_first, qstr::n0);
		// cvar_set("vr_revolver_shell_pairs", "0");
		bi::cvar_set (qstr::vr_revolver_shell_pairs, qstr::n0);
		// VR_Test_Begin("rvtest");
		qc::VR_Test_Begin (qstr::rvtest);
		// vr_rvt_mode = cvar_hget(cvarh_vr_reload_mode_revolver);
		G->vr_rvt_mode = qbi::cvar_hget (G->cvarh_vr_reload_mode_revolver);
		// vr_rvt_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		G->vr_rvt_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		// vr_rvt_tv = cvar_hget(cvarh_vr_mock_turn_velocity);
		G->vr_rvt_tv = qbi::cvar_hget (G->cvarh_vr_mock_turn_velocity);
		// cvar_set("vr_weapon_grip_mode", "1");
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1_2);
		// cvar_set("vr_mock_turn_velocity", "1");
		bi::cvar_set (qstr::vr_mock_turn_velocity, qstr::n1_2);
		// vr_rvt_flick0 = '1 0 0' * cvar_hget(cvarh_vr_revolver_open_flick_speed) + '0 1 0' * cvar_hget(cvarh_vr_revolver_open_flick_angle);
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_speed);
		v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_angle);
		G->vr_rvt_flick0 = v0 + v1;
		// vr_rvt_flick1 = '1 0 0' * cvar_hget(cvarh_vr_revolver_close_flick_speed) + '0 1 0' * cvar_hget(cvarh_vr_revolver_close_flick_angle);
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_revolver_close_flick_speed);
		v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_revolver_close_flick_angle);
		G->vr_rvt_flick1 = v0 + v1;
		// cvar_set("vr_revolver_open_flick_speed", "350");
		bi::cvar_set (qstr::vr_revolver_open_flick_speed, qstr::n350);
		// cvar_set("vr_revolver_open_flick_angle", "30");
		bi::cvar_set (qstr::vr_revolver_open_flick_angle, qstr::n30);
		// cvar_set("vr_revolver_close_flick_speed", "300");
		bi::cvar_set (qstr::vr_revolver_close_flick_speed, qstr::n300);
		// cvar_set("vr_revolver_close_flick_angle", "25");
		bi::cvar_set (qstr::vr_revolver_close_flick_angle, qstr::n25);
		// vr_rvt_notarget = (vr_rvt_player.flags & FL_NOTARGET) != 0;
		G->vr_rvt_notarget = (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET) != 0.0f;
		// vr_rvt_player.flags = vr_rvt_player.flags | FL_NOTARGET;
		t1 = QF (QCPP_ADDRESS (G->vr_rvt_player, fld::flags, 779765));
		QCPP_STOREP (QI (t1), QI ((float)((int)E (G->vr_rvt_player)->flags | (int)qk::FL_NOTARGET)));
		// VR_NPT_Freeze(TRUE);
		qc::VR_NPT_Freeze (1.0f);
		// vr_rvt_step = 1;
		G->vr_rvt_step = 1.0f;
		// vr_rvt_frames = 0;
		G->vr_rvt_frames = 0.0f;
	}
	// if(vr_rvp_on)
	if (G->vr_rvp_on != 0.0f)
	{
		// VR_RVP_Frame();
		qc::VR_RVP_Frame ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_rvr_step)
	if (G->vr_rvr_step != 0.0f)
	{
		// VR_RVR_Frame();
		qc::VR_RVR_Frame ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(!vr_rvt_step) return;
	if (!QI (G->vr_rvt_step))
	{
		QCPP_LEAVE ();
		return;
	}
	// entity p = vr_rvt_player;
	p = G->vr_rvt_player.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// vr_rvt_frames++;
	G->vr_rvt_frames = G->vr_rvt_frames + 1.0f;
	// entity rec = VR_RVT_Rec();
	rec = qc::VR_RVT_Rec ().ofs ();
	// if(vr_rv_shots > vr_rvt_seen)
	if (G->vr_rv_shots > G->vr_rvt_seen)
	{
		// if(vr_rvt_last > 0)
		if (G->vr_rvt_last > 0.0f)
		{
			// vr_rvt_mingap = min(vr_rvt_mingap, time - vr_rvt_last);
			G->vr_rvt_mingap = qbi::min_ (G->vr_rvt_mingap, G->time - G->vr_rvt_last);
			// vr_rvt_maxgap = max(vr_rvt_maxgap, time - vr_rvt_last);
			G->vr_rvt_maxgap = qbi::max_ (G->vr_rvt_maxgap, G->time - G->vr_rvt_last);
		}
		// vr_rvt_seen = vr_rv_shots;
		G->vr_rvt_seen = G->vr_rv_shots;
		// vr_rvt_last = time;
		G->vr_rvt_last = G->time;
		// if(vr_rvt_target && vr_rv_lasthit == vr_rvt_target) { vr_rvt_hits++; }
		if (G->vr_rvt_target.bits () && (G->vr_rv_lasthit == G->vr_rvt_target))
		{
			G->vr_rvt_hits = G->vr_rvt_hits + 1.0f;
		}
		// if(vr_rvt_frames > 72 * 20) // (a safety net only: a stuck step)
	}
	if (G->vr_rvt_frames > 1440.0f)
	{
		// VR_Test_Check(FALSE, sprintf("step %g timed out", vr_rvt_step));
		bi::sprintf (qstr::step_g_timed_out, G->vr_rvt_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// self = os;
		G->self = Ent (os);
		// VR_RVT_End();
		qc::VR_RVT_End ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// float s = vr_rvt_step;
	s = G->vr_rvt_step;
	// if(s == 1 && time < vr_rvt_player.vr_readytime)
	t0_77585 = s == 1.0f;
	if (QI (t0_77585))
	{
		t1 = G->time < E (G->vr_rvt_player)->vr_readytime;
	}
	if (t0_77585 && t1)
	{
		// vr_rvt_frames = 0; // (the player not ready yet after spawning: its guns don't fire)
		G->vr_rvt_frames = 0.0f;
		// else if(s == 1 && vr_rvt_frames == 1)
	}
	else if ((s == 1.0f) && (G->vr_rvt_frames == 1.0f))
	{
		// localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"); // (the main hand out ahead, aiming level)
		bi::localcmd (qstr::vr_mock_hand_main_0_15);
		// else if(s == 1 && vr_rvt_frames < 12)
	}
	else if ((s == 1.0f) && (G->vr_rvt_frames < 12.0f))
	{
		// else if(s == 1 && vr_rvt_frames == 12)
	}
	else if ((s == 1.0f) && (G->vr_rvt_frames == 12.0f))
	{
		// cvar_set("vr_reload_mode_revolver", "3");
		bi::cvar_set (qstr::vr_reload_mode_revolver, qstr::n3);
		// p.flags = p.flags | FL_GODMODE;
		QSETF (p, fld::flags, 779848, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		// p.ammo_shells = 100;
		QSETF (p, fld::ammo_shells, 779850, 100.0f);
		// VR_WeaponUtil_EntAddWeapon(p, WID_REVOLVER);
		qc::VR_WeaponUtil_EntAddWeapon (Ent (p), 31.0f);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_REVOLVER, 0, RV_CHAMBERS);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 31.0f, 0.0f, qk::RV_CHAMBERS);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		// if(VRGetEntWeapon(p, cVR_OffHand) != WID_FIST) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
		t2 = E (p)->weapon2;
		if (((E (p)->weapon * 0.0f) + t2) != 0.0f)
		{
			qc::VRGiveEntWeapon (Ent (p), 0.0f, 0.0f, 0.0f, 0.0f);
		}
		// VRSetAttackFinished(cVR_MainHand, 0);
		qc::VRSetAttackFinished (game::self (), qk::cVR_MainHand, 0.0f);
		// VR_NPT_Trigger(0);
		qc::VR_NPT_Trigger (0.0f);
		// vr_rv_shots = vr_rv_dry = vr_rv_ej_spent = vr_rv_ej_live = vr_rv_loaded = vr_rv_opened = vr_rv_closed = 0;
		G->vr_rv_closed = 0.0f;
		G->vr_rv_opened = 0.0f;
		G->vr_rv_loaded = 0.0f;
		G->vr_rv_ej_live = 0.0f;
		G->vr_rv_ej_spent = 0.0f;
		G->vr_rv_dry = 0.0f;
		G->vr_rv_shots = 0.0f;
		// vr_rvt_seen = 0;
		G->vr_rvt_seen = 0.0f;
		// vr_rvt_hits = 0;
		G->vr_rvt_hits = 0.0f;
		// vr_rvt_mingap = 1000;
		G->vr_rvt_mingap = 1000.0f;
		// vr_rvt_maxgap = 0;
		G->vr_rvt_maxgap = 0.0f;
		// VR_RVT_Target(80);
		qc::VR_RVT_Target (80.0f);
		// else if(s == 1 && vr_rvt_frames == 14)
	}
	else if ((s == 1.0f) && (G->vr_rvt_frames == 14.0f))
	{
		// VR_Test_Check(VRGetWeapon(cVR_MainHand) == WID_REVOLVER && rec && VR_Revolver_Desc(rec) == "LLLLLL" &&
		t3 = QI (E (G->self)->weapon);
		t6 = QF (t3) + (E (G->self)->weapon2 * 0.0f);
		t5 = (t6 == 31.0f) && QF (rec);
		if (QI (t5))
		{
			t6 = QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::llllll);
		}
		t5 = t5 && t6;
		if (QI (t5))
		{
			// VRGetWeaponClip(cVR_MainHand) == 6 && VR_Reload_ManualInHand(p, cVR_MainHand) && (p.vr_rv_hud & 131072),
			t6 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 6.0f;
		}
		t5 = ((t5 && t6) && qc::VR_Reload_ManualInHand (Ent (p), qk::cVR_MainHand)) &&
		     (float)((int)E (p)->vr_rv_hud & (int)131072.0f);
		// sprintf("in hand: %s, chambers %s, clip %g, loaded by hand %g, drawn %g", WeaponIdToWeaponName(VRGetWeapon(cVR_MainHand)),
		t6 = E (G->self)->weapon;
		// rec ? VR_Revolver_Desc(rec) : "?", VRGetWeaponClip(cVR_MainHand), VR_Reload_ManualInHand(p, cVR_MainHand),
		t8 = qc::WeaponIdToWeaponName (t6 + (E (G->self)->weapon2 * 0.0f)).bits ();
		if (rec)
		{
			t9 = qc::VR_Revolver_Desc (Ent (rec)).bits ();
			ternary_77509 = QI (t9);
		}
		else
		{
			ternary_77509 = qstr::qmark.id ();
		}
		F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
		t9 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_Reload_ManualInHand (Ent (p), qk::cVR_MainHand);
		// p.vr_rv_hud));
		bi::sprintf (qstr::in_hand_s_chambers_s_clip, t8, ternary_77509, t9, F (OFS_RETURN), E (p)->vr_rv_hud);
		qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
		// vr_rvt_saw1 = vr_rvt_saw2 = 0;
		G->vr_rvt_saw2 = 0.0f;
		G->vr_rvt_saw1 = 0.0f;
		// VR_RVT_Next();
		qc::VR_RVT_Next ();
		// else if(s == 2)
	}
	else if (s == 2.0f)
	{
		// VR_NPT_Trigger(vr_rvt_frames <= 50);
		qc::VR_NPT_Trigger (float (G->vr_rvt_frames <= 50.0f));
		// if(vr_rvt_frames <= 50 && VRGetWeaponFrame(cVR_MainHand) == 1) { vr_rvt_saw1 = TRUE; }
		t5 = G->vr_rvt_frames <= 50.0f;
		if (QI (t5))
		{
			t8 = E (G->self)->weaponframe;
			t10 = (t8 + (E (G->self)->weaponframe2 * 0.0f)) == 1.0f;
		}
		if (t5 && t10)
		{
			G->vr_rvt_saw1 = 1.0f;
		}
		// if(vr_rvt_frames <= 50 && VRGetWeaponFrame(cVR_MainHand) == 2) { vr_rvt_saw2 = TRUE; }
		t5 = G->vr_rvt_frames <= 50.0f;
		if (QI (t5))
		{
			t10 = E (G->self)->weaponframe;
			t12 = (t10 + (E (G->self)->weaponframe2 * 0.0f)) == 2.0f;
		}
		if (t5 && t12)
		{
			G->vr_rvt_saw2 = 1.0f;
		}
		// if(vr_rvt_frames == 60)
		if (G->vr_rvt_frames == 60.0f)
		{
			// VR_Test_Check(vr_rv_shots == 1, sprintf("double action: the trigger held 0.69 s fired %g (want 1)", vr_rv_shots));
			t5 = G->vr_rv_shots == 1.0f;
			bi::sprintf (qstr::double_action_the_trigger_held_0, G->vr_rv_shots);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_rvt_saw1 && vr_rvt_saw2 && VRGetWeaponFrame(cVR_MainHand) == 0,
			t5 = G->vr_rvt_saw1 && G->vr_rvt_saw2;
			if (QI (t5))
			{
				t12 = E (G->self)->weaponframe;
				t14 = (t12 + (E (G->self)->weaponframe2 * 0.0f)) == 0.0f;
			}
			t5 = t5 && t14;
			// vr_rvt_saw1, vr_rvt_saw2, VRGetWeaponFrame(cVR_MainHand)));
			t14 = E (G->self)->weaponframe;
			t16 = E (G->self)->weaponframe2 * 0.0f;
			bi::sprintf (qstr::the_hammer_cocked_frame_1_seen, G->vr_rvt_saw1, G->vr_rvt_saw2, t14 + t16);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// vr_rvt_last = 0; // (the gaps: step 3's alone)
			G->vr_rvt_last = 0.0f;
			// vr_rvt_mingap = 1000;
			G->vr_rvt_mingap = 1000.0f;
			// vr_rvt_maxgap = 0;
			G->vr_rvt_maxgap = 0.0f;
			// VR_Test_Check(rec.wi_rv_at == 1 && VR_Revolver_Desc(rec) == "SLLLLL" && VRGetWeaponClip(cVR_MainHand) == 5,
			t5 = E (rec)->wi_rv_at == 1.0f;
			if (QI (t5))
			{
				t16 = QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::slllll);
			}
			t5 = (t5 && t16) && qc::VRGetWeaponClip (game::self (), 1.0f) == 5.0f;
			// VR_Revolver_Desc(rec), VRGetWeaponClip(cVR_MainHand)));
			I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
			t16 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			bi::sprintf (qstr::the_cylinder_turned_a_chamber_chamber, E (rec)->wi_rv_at, t16, F (OFS_RETURN));
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// VR_RVT_Next();
			qc::VR_RVT_Next ();
		}
		// else if(s == 3)
	}
	else if (s == 3.0f)
	{
		// VR_NPT_Trigger(((vr_rvt_frames & 1) != 0) && vr_rv_shots < 6);
		t16 = G->vr_rv_shots < 6.0f;
		qc::VR_NPT_Trigger (float (float ((float)((int)G->vr_rvt_frames & (int)1.0f) != 0.0f) && t16));
		// if(vr_rv_shots >= 6 && !p.button0 && !vr_npt_trigger)
		t5 = G->vr_rv_shots >= 6.0f;
		if (QI (t5))
		{
			t16 = !E (p)->button0;
		}
		t5 = t5 && t16;
		if (t5 && (!G->vr_npt_trigger))
		{
			// float cool = cvar_hget(cvarh_vr_revolver_cooldown);
			cool = qbi::cvar_hget (G->cvarh_vr_revolver_cooldown);
			// VR_Test_Check(vr_rv_shots == 6 && vr_rv_dry == 0, sprintf("six shots (%g), %g clicks", vr_rv_shots, vr_rv_dry));
			t16 = G->vr_rv_dry == 0.0f;
			t5 = (G->vr_rv_shots == 6.0f) && t16;
			bi::sprintf (qstr::six_shots_g_g_clicks, G->vr_rv_shots, G->vr_rv_dry);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_rvt_mingap >= cool - 0.001 && vr_rvt_maxgap <= cool + 3 * frametime + 0.001,
			t5 = G->vr_rvt_mingap >= (cool - 0.00100000005f) &&
			     G->vr_rvt_maxgap <= ((cool + (3.0f * G->frametime)) + 0.00100000005f);
			// vr_rvt_maxgap, cool, 2 * frametime));
			t16 = 2.0f * G->frametime;
			bi::sprintf (qstr::its_rate_gaps_3f_3f_s, G->vr_rvt_mingap, G->vr_rvt_maxgap, cool, t16);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_rvt_hits == 6, sprintf("on the target: %g of 6 (from the muzzle, along the aim)", vr_rvt_hits));
			t5 = G->vr_rvt_hits == 6.0f;
			bi::sprintf (qstr::on_the_target_g_of_6, G->vr_rvt_hits);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_Revolver_Desc(rec) == "SSSSSS" && VRGetWeaponClip(cVR_MainHand) == 0,
			t5 = QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::ssssss) &&
			     qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f;
			// sprintf("spent: %s, clip %g", VR_Revolver_Desc(rec), VRGetWeaponClip(cVR_MainHand)));
			I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
			t16 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			bi::sprintf (qstr::spent_s_clip_g, t16, F (OFS_RETURN));
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// vr_rvt_at0 = rec.wi_rv_at;
			G->vr_rvt_at0 = E (rec)->wi_rv_at;
			// VR_RVT_Next();
			qc::VR_RVT_Next ();
		}
		// else if(s == 4)
	}
	else if (s == 4.0f)
	{
		// VR_NPT_Trigger(vr_rvt_frames >= 26 && vr_rvt_frames <= 28);
		qc::VR_NPT_Trigger (float (float (G->vr_rvt_frames >= 26.0f) && float (G->vr_rvt_frames <= 28.0f)));
		// if(vr_rvt_frames == 40)
		if (G->vr_rvt_frames == 40.0f)
		{
			// VR_Test_Check(vr_rv_shots == 6 && vr_rv_dry == 1 && rec.wi_rv_at == VR_RV_Wrap(vr_rvt_at0 + 1),
			t16 = G->vr_rv_dry == 1.0f;
			t5 = (G->vr_rv_shots == 6.0f) && t16;
			if (QI (t5))
			{
				t16 = E (rec)->wi_rv_at;
				t16 = t16 == qc::VR_RV_Wrap (G->vr_rvt_at0 + 1.0f);
			}
			t5 = t5 && t16;
			// vr_rv_shots, rec.wi_rv_at, vr_rvt_at0));
			bi::sprintf (qstr::a_seventh_pull_a_click_g, G->vr_rv_dry, G->vr_rv_shots, E (rec)->wi_rv_at, G->vr_rvt_at0);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// remove(vr_rvt_target);
			bi::remove (G->vr_rvt_target);
			// vr_rvt_target = world;
			G->vr_rvt_target = G->world;
			// VR_RVT_Next();
			qc::VR_RVT_Next ();
		}
		// else if(s == 5)
	}
	else if (s == 5.0f)
	{
		// if(vr_rvt_frames == 1) { localcmd("vr_mock_button main secondary 1\n"); }
		if (G->vr_rvt_frames == 1.0f)
		{
			bi::localcmd (qstr::vr_mock_button_main_secondary_1);
		}
		// if(vr_rvt_frames == 4) { localcmd("vr_mock_button main secondary 0\n"); }
		if (G->vr_rvt_frames == 4.0f)
		{
			bi::localcmd (qstr::vr_mock_button_main_secondary_0);
		}
		// if(rec.wi_rv_open || vr_rvt_frames == 30)
		t5 = E (rec)->wi_rv_open;
		if (t5 || (G->vr_rvt_frames == 30.0f))
		{
			// VR_Test_Check(rec.wi_rv_open && vr_rv_opened == 1 && vr_rv_lasthow == "the eject button",
			t5 = E (rec)->wi_rv_open;
			t5 = t5 && (G->vr_rv_opened == 1.0f);
			t5 = t5 && QCPP_SEQ (G->vr_rv_lasthow, qstr::the_eject_button);
			// sprintf("B/Y: swung out (%g) by %s", rec.wi_rv_open, vr_rv_lasthow));
			bi::sprintf (qstr::b_y_swung_out_g_by, E (rec)->wi_rv_open, G->vr_rv_lasthow);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// VR_RVT_Next();
			qc::VR_RVT_Next ();
		}
		// else if(s == 6)
	}
	else if (s == 6.0f)
	{
		// if(vr_rvt_frames == 30) { localcmd("vr_mock_button main secondary 1\n"); }
		if (G->vr_rvt_frames == 30.0f)
		{
			bi::localcmd (qstr::vr_mock_button_main_secondary_1);
		}
		// if(vr_rvt_frames == 33) { localcmd("vr_mock_button main secondary 0\n"); }
		if (G->vr_rvt_frames == 33.0f)
		{
			bi::localcmd (qstr::vr_mock_button_main_secondary_0);
		}
		// if(vr_rv_ej_spent + vr_rv_ej_live > 0 || vr_rvt_frames == 60)
		if (((G->vr_rv_ej_spent + G->vr_rv_ej_live) > 0.0f) || (G->vr_rvt_frames == 60.0f))
		{
			// VR_Test_Check(vr_rv_ej_spent == 6 && vr_rv_ej_live == 0 && VR_Revolver_Desc(rec) == "------" &&
			t16 = G->vr_rv_ej_live == 0.0f;
			t5 = (G->vr_rv_ej_spent == 6.0f) && t16;
			if (QI (t5))
			{
				t16 = QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::dash_dash_dash_dash_dash_dash);
			}
			t5 = t5 && t16;
			if (QI (t5))
			{
				// VRGetWeaponClip(cVR_MainHand) == 0 && (p.vr_rv_hud & 8192),
				t16 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f;
			}
			t5 = t5 && t16;
			if (QI (t5))
			{
				t16 = (float)((int)E (p)->vr_rv_hud & (int)8192.0f);
			}
			t5 = t5 && t16;
			// vr_rv_ej_spent, vr_rv_ej_live, VR_Revolver_Desc(rec), (p.vr_rv_hud & 8192) != 0));
			I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
			bi::sprintf (qstr::b_y_again_g_spent_and,
			             G->vr_rv_ej_spent,
			             G->vr_rv_ej_live,
			             F (OFS_RETURN),
			             float ((float)((int)E (p)->vr_rv_hud & (int)8192.0f) != 0.0f));
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// VR_RVT_Next();
			qc::VR_RVT_Next ();
		}
		// else if(s == 7 && vr_rvt_frames == 2)
	}
	else
	{
		t16 = G->vr_rvt_frames == 2.0f;
		if ((s == 7.0f) && t16)
		{
			// float before = p.ammo_shells;
			before = E (p)->ammo_shells;
			// float okAll = TRUE;
			okAll = 1.0f;
			// string got = "";
			got = qstr::empty.id ();
			// float blue = 0;
			blue = 0.0f;
			// VR_Test_Check(p.vr_pouch_kind == 1 + 8, sprintf("the pouch with the revolver in hand: kind %g (want 9: shells, the blue slugs)",
			t5 = E (p)->vr_pouch_kind == 9.0f;
			// p.vr_pouch_kind));
			bi::sprintf (qstr::the_pouch_with_the_revolver_in, E (p)->vr_pouch_kind);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// for(float c = 0; c < 3; c++)
			c = 0.0f;
			for (;;)
			{
				QCPP_LOOP ();
				if (!(c < 3.0f))
					break;
				// float want = c == 0 ? 3 : (c == 1 ? 5 : 0);
				t5 = c == 0.0f;
				if (QI (t5))
				{
					ternary_77517 = 3.0f;
				}
				else
				{
					t5 = c == 1.0f;
					if (QI (t5))
					{
						ternary_77518 = 5.0f;
					}
					else
					{
						ternary_77518 = 0.0f;
					}
					ternary_77517 = ternary_77518;
				}
				want = ternary_77517;
				// VR_Reload_Take(cVR_OffHand);
				qc::VR_Reload_Take (qk::cVR_OffHand);
				// entity sh = VR_Carry_Held(p, cVR_OffHand);
				sh = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
				// if(sh && sh.skin == 1) { blue++; }
				if (sh)
				{
					t5 = E (sh)->skin == 1.0f;
				}
				if (QF (sh) && t5)
				{
					blue = blue + 1.0f;
				}
				// if(!sh || sh.vr_ammo_count != 1)
				t5 = QCPP_ENOT (sh);
				if (!QI (t5))
				{
					t16 = E (sh)->vr_ammo_count != 1.0f;
				}
				if (t5 || t16)
				{
					// okAll = FALSE;
					okAll = 0.0f;
					// got = strcat(got, sprintf(" [took %g]", sh ? sh.vr_ammo_count : -1));
					if (sh)
					{
						ternary_77520 = E (sh)->vr_ammo_count;
					}
					else
					{
						ternary_77520 = -1.0f;
					}
					bi::sprintf (qstr::took_g, ternary_77520);
					got = bi::strcat (Str (got), Str (QI (F (OFS_RETURN)))).id ();
				}
				// if(sh)
				if (sh)
				{
					// setorigin(sh, VR_RVT_ChamberPoint(want));
					QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (want));
					bi::setorigin (Ent (sh), QV (OFS_RETURN));
					// VR_Revolver_LoadInto(cVR_MainHand, sh, TRUE);
					qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (sh), 1.0f);
				}
				// got = strcat(got, sprintf(" %g", vr_rv_lastch));
				bi::sprintf (qstr::g, G->vr_rv_lastch);
				got = bi::strcat (Str (got), Str (QI (F (OFS_RETURN)))).id ();
				// if(vr_rv_lastch != want) { okAll = FALSE; }
				if (G->vr_rv_lastch != want)
				{
					okAll = 0.0f;
				}
				// }
				c = c + 1.0f;
			}
			// VR_Test_Check(okAll && vr_rv_loaded == 3 && VRGetWeaponClip(cVR_MainHand) == 3 && p.ammo_shells == before - 3 &&
			t5 = okAll && (G->vr_rv_loaded == 3.0f);
			if (QI (t5))
			{
				t16 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 3.0f;
			}
			t5 = t5 && t16;
			if (QI (t5))
			{
				t16 = E (p)->ammo_shells == (before - 3.0f);
			}
			t5 = t5 && t16;
			if (QI (t5))
			{
				// VR_Carry_Held(p, cVR_OffHand) == world,
				I (OFS_RETURN) = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
				t16 = I (OFS_RETURN) == G->world.ofs ();
			}
			t5 = t5 && t16;
			// VRGetWeaponClip(cVR_MainHand), before, p.ammo_shells, VR_Revolver_Desc(rec)));
			F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			t16 = F (OFS_RETURN);
			I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
			bi::sprintf (qstr::three_single_shells_by_chamber_want, got, t16, before, E (p)->ammo_shells, F (OFS_RETURN));
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(blue == 3, sprintf("the shells taken from the pouch for it: %g of 3 blue slugs (skin 1)", blue));
			t5 = blue == 3.0f;
			bi::sprintf (qstr::the_shells_taken_from_the_pouch, blue);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// VR_RVT_Next();
			qc::VR_RVT_Next ();
			// else if(s == 8)
		}
		else if (s == 8.0f)
		{
			// if(vr_rvt_frames == 1) { localcmd("vr_mock_button off grip 1\n"); } // (holding it)
			if (G->vr_rvt_frames == 1.0f)
			{
				bi::localcmd (qstr::vr_mock_button_off_grip_1);
			}
			// if(vr_rvt_frames == 6)
			if (G->vr_rvt_frames == 6.0f)
			{
				// VR_Reload_Take(cVR_OffHand);
				qc::VR_Reload_Take (qk::cVR_OffHand);
				// cvar_set("vr_test_collect_chamber_off", "-1"); // (the engine's, as the shell's slide into its chamber ends)
				bi::cvar_set (qstr::vr_test_collect_chamber_off, qstr::n1);
				// vr_rvt_n = -1;
				G->vr_rvt_n = -1.0f;
				// for(vr_rvt_k = 1; vr_rvt_k <= 6 && vr_rvt_n < 0; vr_rvt_k++)
				G->vr_rvt_k = 1.0f;
				for (;;)
				{
					QCPP_LOOP ();
					if (!((G->vr_rvt_k <= 6.0f) && (G->vr_rvt_n < 0.0f)))
						break;
					// if(VR_Revolver_Chamber(rec, rec.wi_rv_at + vr_rvt_k) == 0) { vr_rvt_n = VR_RV_Wrap(rec.wi_rv_at + vr_rvt_k); }
					t5 = qc::VR_Revolver_Chamber (Ent (rec), E (rec)->wi_rv_at + G->vr_rvt_k) == 0.0f;
					if (QI (t5))
					{
						G->vr_rvt_n = qc::VR_RV_Wrap (E (rec)->wi_rv_at + G->vr_rvt_k);
					}
					// }
					G->vr_rvt_k = G->vr_rvt_k + 1.0f;
				}
			}
			// if(vr_rvt_frames == 8) { localcmd("vr_mock_hand_to off lport\n"); }
			if (G->vr_rvt_frames == 8.0f)
			{
				bi::localcmd (qstr::vr_mock_hand_to_off_lport);
			}
			// if(vr_rvt_frames == 14 || vr_rvt_frames == 7)
			if ((G->vr_rvt_frames == 14.0f) || (G->vr_rvt_frames == 7.0f))
			{
				// entity hr = VR_Carry_Held(p, cVR_OffHand);
				hr = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
				// vr_rvt_frames, hr ? hr.classname : "nothing", hr ? hr.vr_ammo_count : 0,
				if (hr)
				{
					ternary_77522 = E (hr)->classname.id ();
				}
				else
				{
					ternary_77522 = qstr::nothing.id ();
				}
				if (hr)
				{
					ternary_77523 = E (hr)->vr_ammo_count;
				}
				else
				{
					ternary_77523 = 0.0f;
					// hr ? vlen(VR_Reload_RoundRef(hr) - p.loadportpos) : -1, VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand)));
				}
				if (hr)
				{
					QSETV (OFS_RETURN, qc::VR_Reload_RoundRef (Ent (hr)));
					t5 = qbi::vlen (QV (OFS_RETURN) - E (p)->loadportpos);
					ternary_77524 = t5;
				}
				else
				{
					ternary_77524 = -1.0f;
				}
				t26 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING));
				bi::dprint (
				    bi::sprintf (qstr::rvtest_frame_g_the_off_hand,
				                 G->vr_rvt_frames,
				                 ternary_77522,
				                 ternary_77523,
				                 ternary_77524,
				                 ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * 0.0f) + t26));
			}
			// float chOff = cvar_hget(cvarh_vr_test_collect_chamber_off);
			chOff = qbi::cvar_hget (G->cvarh_vr_test_collect_chamber_off);
			// if((vr_rv_loaded >= 4 && vr_rvt_frames > 8 && chOff >= 0) || vr_rvt_frames == 70)
			t5 = (G->vr_rv_loaded >= 4.0f) && (G->vr_rvt_frames > 8.0f);
			t5 = t5 && (chOff >= 0.0f);
			if (t5 || (G->vr_rvt_frames == 70.0f))
			{
				// VR_Test_Check(vr_rv_loaded == 4 && vr_rv_lastch == vr_rvt_n && VRGetWeaponClip(cVR_MainHand) == 4,
				t16 = G->vr_rv_lastch == G->vr_rvt_n;
				t5 = (G->vr_rv_loaded == 4.0f) && t16;
				if (QI (t5))
				{
					t16 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 4.0f;
				}
				t5 = t5 && t16;
				// vr_rv_lastch, vr_rvt_n, VRGetWeaponClip(cVR_MainHand)));
				F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
				bi::sprintf (qstr::by_the_hands_the_off_hand, G->vr_rv_lastch, G->vr_rvt_n, F (OFS_RETURN));
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				// VR_Test_Check(chOff >= 0 && chOff <= 0.5,
				t5 = (chOff >= 0.0f) && (chOff <= 0.5f);
				// sprintf("the shell's slide ends in its chamber's hole: %.2f units off the drawn shell's axis (want <= 0.5)", chOff));
				bi::sprintf (qstr::the_shell_s_slide_ends_in, chOff);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				// localcmd("vr_mock_button off grip 0; vr_mock_hand off -0.2 1.0 -0.3 70 0 0\n");
				bi::localcmd (qstr::vr_mock_button_off_grip_0);
				// VR_RVT_Next();
				qc::VR_RVT_Next ();
			}
			// else if(s == 9)
		}
		else if (s == 9.0f)
		{
			// if(vr_rvt_frames == 2)
			if (G->vr_rvt_frames == 2.0f)
			{
				// entity rh = VR_Revolver_Hand(p, cVR_MainHand);
				rh = qc::VR_Revolver_Hand (Ent (p), qk::cVR_MainHand).ofs ();
				// float since = time - rh.rvh_held_at;
				since = G->time - E (rh)->rvh_held_at;
				// float spd = cvar_hget(cvarh_vr_revolver_spin_speed);
				spd = qbi::cvar_hget (G->cvarh_vr_revolver_spin_speed);
				// float r0 = vr_rv_refusals;
				r0 = G->vr_rv_refusals;
				// float afterLoad = VR_RVT_Swipe(rec, spd + 0.7, FALSE);
				afterLoad = qc::VR_RVT_Swipe (Ent (rec), spd + 0.699999988f, 0.0f);
				// float holding = VR_RVT_Swipe(rec, spd + 0.7, TRUE);
				holding = qc::VR_RVT_Swipe (Ent (rec), spd + 0.699999988f, 1.0f);
				// rh.rvh_held_at = time - cvar_hget(cvarh_vr_revolver_spin_hold) - 0.05;
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_spin_hold);
				QSETF (rh, fld::rvh_held_at, 780511, (G->time - F (OFS_RETURN)) - 0.0500000007f);
				// float slow = VR_RVT_Swipe(rec, spd * 0.75, FALSE);
				slow = qc::VR_RVT_Swipe (Ent (rec), spd * 0.75f, 0.0f);
				// float fast = VR_RVT_Swipe(rec, spd + 0.7, FALSE);
				fast = qc::VR_RVT_Swipe (Ent (rec), spd + 0.699999988f, 0.0f);
				// string swiped = sprintf("%g %g %g %g", afterLoad, holding, slow, fast); // (sprintf: 8 arguments at most)
				swiped = bi::sprintf (qstr::g_g_g_g, afterLoad, holding, slow, fast).id ();
				// VR_Test_Check(!afterLoad && !holding && !slow && fast && vr_rv_refusals == r0 + 1 && since < 0.5,
				t5 = (!afterLoad) && (!holding);
				t16 = !slow;
				t5 = (t5 && t16) && fast;
				if (QI (t5))
				{
					t16 = G->vr_rv_refusals == (r0 + 1.0f);
				}
				t5 = t5 && t16;
				t5 = t5 && (since < 0.5f);
				// "(%.2f m/s): %s (want 0 0 0 1; %g refused for loading)", since, spd * 0.75, spd + 0.7, swiped,
				// vr_rv_refusals - r0));
				bi::sprintf (qstr::swipes_spun_2f_s_after_a, since, spd * 0.75f, spd + 0.699999988f, swiped, G->vr_rv_refusals - r0);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				// vr_rvt_at0 = rec.wi_rv_at;
				G->vr_rvt_at0 = E (rec)->wi_rv_at;
				// vr_rvt_turned = 0;
				G->vr_rvt_turned = 0.0f;
				// vr_rvt_k = VR_Revolver_CylAngle(rec); // (a swipe may have turned it already: from where it is)
				G->vr_rvt_k = qc::VR_Revolver_CylAngle (Ent (rec));
				// vr_rvt_prevcyl = VR_Revolver_CylAngle(rec);
				G->vr_rvt_prevcyl = qc::VR_Revolver_CylAngle (Ent (rec));
				// rec.wi_rv_spin = 900;
				QSETF (rec, fld::wi_rv_spin, 780565, 900.0f);
				// else if(vr_rvt_frames > 2)
			}
			else if (G->vr_rvt_frames > 2.0f)
			{
				// float cyl = VR_Revolver_CylAngle(rec);
				cyl = qc::VR_Revolver_CylAngle (Ent (rec));
				// vr_rvt_turned = vr_rvt_turned + VR_RV_AngleNorm(cyl - vr_rvt_prevcyl);
				F (OFS_RETURN) = qc::VR_RV_AngleNorm (cyl - G->vr_rvt_prevcyl);
				G->vr_rvt_turned = G->vr_rvt_turned + F (OFS_RETURN);
				// vr_rvt_prevcyl = cyl;
				G->vr_rvt_prevcyl = cyl;
				// if((rec.wi_rv_spin == 0 && rec.wi_rv_ofs == 0) || vr_rvt_frames == 400)
				t5 = E (rec)->wi_rv_spin == 0.0f && E (rec)->wi_rv_ofs == 0.0f;
				t16 = G->vr_rvt_frames == 400.0f;
				if (t5 || t16)
				{
					// float steps = rint((vr_rvt_turned - (vr_rvt_k + 60 * vr_rvt_at0)) / 60);
					steps = qbi::rint ((G->vr_rvt_turned - (G->vr_rvt_k + (60.0f * G->vr_rvt_at0))) / 60.0f);
					// VR_Test_Check(rec.wi_rv_spin == 0 && rec.wi_rv_ofs == 0 && vr_rvt_turned > 300 &&
					t5 = E (rec)->wi_rv_spin == 0.0f && E (rec)->wi_rv_ofs == 0.0f;
					t16 = G->vr_rvt_turned > 300.0f;
					t5 = t5 && t16;
					if (QI (t5))
					{
						// fabs(VR_RV_AngleNorm(VR_Revolver_CylAngle(rec) - (vr_rvt_k + vr_rvt_turned))) < 0.01 &&
						F (OFS_RETURN) = qc::VR_Revolver_CylAngle (Ent (rec));
						t16 = qbi::fabs (qc::VR_RV_AngleNorm (F (OFS_RETURN) - (G->vr_rvt_k + G->vr_rvt_turned))) <
						      0.00999999978f;
					}
					t5 = t5 && t16;
					if (QI (t5))
					{
						// rec.wi_rv_at == VR_RV_Wrap(vr_rvt_at0 - steps),
						t16 = E (rec)->wi_rv_at;
						t16 = t16 == qc::VR_RV_Wrap (G->vr_rvt_at0 - steps);
					}
					t5 = t5 && t16;
					// vr_rvt_turned, (vr_rvt_frames - 2) * frametime, rec.wi_rv_at, vr_rvt_at0, VR_Revolver_Desc(rec)));
					t16 = (G->vr_rvt_frames - 2.0f) * G->frametime;
					I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
					bi::sprintf (qstr::spun_turned_1f_deg_over_2f,
					             G->vr_rvt_turned,
					             t16,
					             E (rec)->wi_rv_at,
					             G->vr_rvt_at0,
					             F (OFS_RETURN));
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					// VR_RVT_Next();
					qc::VR_RVT_Next ();
				}
				// else if(s == 10)
			}
		}
		else if (s == 10.0f)
		{
			// if(vr_rvt_frames == 2) { vr_rv_rollmax = 0; }
			if (G->vr_rvt_frames == 2.0f)
			{
				G->vr_rv_rollmax = 0.0f;
			}
			// if(vr_rvt_frames == 26) { localcmd("vr_mock_hand_turn main 0 0 -150\n"); }
			if (G->vr_rvt_frames == 26.0f)
			{
				bi::localcmd (qstr::vr_mock_hand_turn_main_0);
			}
			// if(!rec.wi_rv_open || vr_rvt_frames == 60)
			if ((!E (rec)->wi_rv_open) || (G->vr_rvt_frames == 60.0f))
			{
				// VR_Test_Check(!rec.wi_rv_open && vr_rv_closed == 1 && substring(vr_rv_lasthow, 0, 7) == "a flick",
				t16 = G->vr_rv_closed == 1.0f;
				t5 = (!E (rec)->wi_rv_open) && t16;
				if (QI (t5))
				{
					t16 = QCPP_SEQ (bi::substring (G->vr_rv_lasthow, 0.0f, 7.0f).id (), qstr::a_flick);
				}
				t5 = t5 && t16;
				// !rec.wi_rv_open, vr_rv_lasthow, vr_rv_rollmax));
				bi::sprintf (qstr::a_flick_away_from_its_cylinder,
				             float (!E (rec)->wi_rv_open),
				             G->vr_rv_lasthow,
				             G->vr_rv_rollmax);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				// vr_rvt_want = VR_RVT_Expect(rec, 2);
				G->vr_rvt_want = qc::VR_RVT_Expect (Ent (rec), 2.0f);
				// vr_rvt_got = "";
				G->vr_rvt_got = qstr::empty;
				// vr_rvt_shots0 = vr_rv_shots;
				G->vr_rvt_shots0 = G->vr_rv_shots;
				// vr_rvt_dry0 = vr_rv_dry;
				G->vr_rvt_dry0 = G->vr_rv_dry;
				// vr_rvt_n = 0;
				G->vr_rvt_n = 0.0f;
				// VR_RVT_Next();
				qc::VR_RVT_Next ();
			}
			// else if(s == 11)
		}
		else if (s == 11.0f)
		{
			// float ph = vr_rvt_frames % 26;
			ph = qc::mod (G->vr_rvt_frames, 26.0f);
			// VR_NPT_Trigger(ph >= 1 && ph <= 2 && vr_rv_shots - vr_rvt_shots0 < 2);
			t16 = ph <= 2.0f;
			t5 = (ph >= 1.0f) && t16;
			if (QI (t5))
			{
				t16 = (G->vr_rv_shots - G->vr_rvt_shots0) < 2.0f;
			}
			qc::VR_NPT_Trigger (float (t5 && t16));
			// if(ph == 12 && vr_rvt_n < 12)
			if ((ph == 12.0f) && (G->vr_rvt_n < 12.0f))
			{
				// if(vr_rv_shots - vr_rvt_shots0 + vr_rv_dry - vr_rvt_dry0 > strlen(vr_rvt_got))
				t5 = ((G->vr_rv_shots - G->vr_rvt_shots0) + G->vr_rv_dry) - G->vr_rvt_dry0;
				t5 = t5 > bi::strlen (G->vr_rvt_got);
				if (QI (t5))
				{
					// vr_rvt_got = strcat(vr_rvt_got, vr_rv_shots - vr_rvt_shots0 > vr_rvt_n ? "F" : "c");
					if ((G->vr_rv_shots - G->vr_rvt_shots0) > G->vr_rvt_n)
					{
						ternary_77538 = qstr::f.id ();
					}
					else
					{
						ternary_77538 = qstr::c.id ();
					}
					G->vr_rvt_got = game::Str (bi::strcat (G->vr_rvt_got, Str (ternary_77538)).id ());
					// vr_rvt_n = vr_rv_shots - vr_rvt_shots0;
					G->vr_rvt_n = G->vr_rv_shots - G->vr_rvt_shots0;
				}
				// if(vr_rv_shots - vr_rvt_shots0 >= 2 && ph == 20)
			}
			if (((G->vr_rv_shots - G->vr_rvt_shots0) >= 2.0f) && (ph == 20.0f))
			{
				// VR_Test_Check(vr_rvt_got == vr_rvt_want, sprintf("chamber tracking: the pulls %s (want %s, from its chambers after the spin)",
				t5 = QCPP_SEQ (G->vr_rvt_got, G->vr_rvt_want);
				// vr_rvt_got, vr_rvt_want));
				bi::sprintf (qstr::chamber_tracking_the_pulls_s_want, G->vr_rvt_got, G->vr_rvt_want);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				// vr_rvt_live0 = VR_RVT_LiveRounds();
				G->vr_rvt_live0 = qc::VR_RVT_LiveRounds ();
				// vr_rvt_blue0 = VR_RVT_BlueRounds();
				G->vr_rvt_blue0 = qc::VR_RVT_BlueRounds ();
				// VR_RVT_Next();
				qc::VR_RVT_Next ();
			}
			// else if(s == 12)
		}
		else if (s == 12.0f)
		{
			// if(vr_rvt_frames == 2) { vr_rvt_n = vr_rv_swingrefused; vr_rvt_k = 0; }
			if (G->vr_rvt_frames == 2.0f)
			{
				G->vr_rvt_n = G->vr_rv_swingrefused;
				G->vr_rvt_k = 0.0f;
			}
			// if(vr_rvt_frames >= 8 && vr_rvt_frames < 20)
			if ((G->vr_rvt_frames >= 8.0f) && (G->vr_rvt_frames < 20.0f))
			{
				// VR_RVT_HandMove('0 0 7');
				qc::VR_RVT_HandMove (glm::vec3 (0.0f, 0.0f, 7.0f));
				// localcmd("vr_mock_hand_turn main 0 0 25\n");
				bi::localcmd (qstr::vr_mock_hand_turn_main_0_2);
				// vr_rvt_k = max(vr_rvt_k, vr_rv_armshare);
				G->vr_rvt_k = qbi::max_ (G->vr_rvt_k, G->vr_rv_armshare);
			}
			// if(vr_rvt_frames >= 30 && vr_rvt_frames < 42)
			if ((G->vr_rvt_frames >= 30.0f) && (G->vr_rvt_frames < 42.0f))
			{
				// VR_RVT_HandMove('0 0 -7');
				qc::VR_RVT_HandMove (glm::vec3 (0.0f, 0.0f, -7.0f));
				// localcmd("vr_mock_hand_turn main 0 0 -25\n");
				bi::localcmd (qstr::vr_mock_hand_turn_main_0_3);
			}
			// if(vr_rvt_frames == 100)
			if (G->vr_rvt_frames == 100.0f)
			{
				// VR_Test_Check(!rec.wi_rv_open && vr_rv_swingrefused > vr_rvt_n && vr_rvt_k > 0.45,
				t5 = (!E (rec)->wi_rv_open) && (G->vr_rv_swingrefused > G->vr_rvt_n);
				t5 = t5 && (G->vr_rvt_k > 0.449999988f);
				// rec.wi_rv_open, vr_rv_swingrefused - vr_rvt_n, vr_rvt_k));
				bi::sprintf (qstr::a_melee_swing_rolling_the_wrist,
				             E (rec)->wi_rv_open,
				             G->vr_rv_swingrefused - G->vr_rvt_n,
				             G->vr_rvt_k);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				// vr_rv_rollmax = 0;
				G->vr_rv_rollmax = 0.0f;
				// localcmd("vr_mock_hand_turn main 0 0 150\n");
				bi::localcmd (qstr::vr_mock_hand_turn_main_0_4);
			}
			// if((rec.wi_rv_open && vr_rvt_frames > 100) || vr_rvt_frames == 140)
			t5 = E (rec)->wi_rv_open;
			t5 = t5 && (G->vr_rvt_frames > 100.0f);
			if (t5 || (G->vr_rvt_frames == 140.0f))
			{
				// VR_Test_Check(rec.wi_rv_open && substring(vr_rv_lasthow, 0, 7) == "a flick",
				t5 = E (rec)->wi_rv_open;
				t16 = t5 != 0.0f;
				if (QI (t16))
				{
					t16 = QCPP_SEQ (bi::substring (G->vr_rv_lasthow, 0.0f, 7.0f).id (), qstr::a_flick);
				}
				t5 = t5 && t16;
				// rec.wi_rv_open, vr_rv_lasthow, vr_rv_rollmax));
				bi::sprintf (qstr::a_wrist_flick_towards_its_cylinder, E (rec)->wi_rv_open, G->vr_rv_lasthow, G->vr_rv_rollmax);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				// vr_rvt_shots0 = vr_rv_ej_spent;
				G->vr_rvt_shots0 = G->vr_rv_ej_spent;
				// vr_rvt_dry0 = vr_rv_ej_live;
				G->vr_rvt_dry0 = G->vr_rv_ej_live;
				// VR_RVT_Next();
				qc::VR_RVT_Next ();
			}
			// else if(s == 13 && vr_rvt_frames < 300)
		}
		else if ((s == 13.0f) && (G->vr_rvt_frames < 300.0f))
		{
			// float f13 = vr_rvt_frames;
			f13 = G->vr_rvt_frames;
			// float dropped13 = vr_rv_ej_spent + vr_rv_ej_live - vr_rvt_shots0 - vr_rvt_dry0;
			dropped13 = ((G->vr_rv_ej_spent + G->vr_rv_ej_live) - G->vr_rvt_shots0) - G->vr_rvt_dry0;
			// VR_Revolver_Frame(cVR_MainHand);
			qc::VR_Revolver_Frame (game::self (), qk::cVR_MainHand);
			// vector way13 = -vr_rv_axis;
			way13 = glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_axis;
			// if(f13 == 1)
			if (f13 == 1.0f)
			{
				// localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"); // (its roll from the flick undone: just swung out, no flick counts)
				bi::localcmd (qstr::vr_mock_hand_main_0_15);
				// else if(f13 >= 30 && f13 < 90)
			}
			else if ((f13 >= 30.0f) && (f13 < 90.0f))
			{
				// localcmd("vr_mock_hand_turn main 1 0 0\n"); // (the muzzle up, slowly: 72 deg/s, the hand's place kept)
				bi::localcmd (qstr::vr_mock_hand_turn_main_1);
				// else if(f13 == 95)
			}
			else if (f13 == 95.0f)
			{
				// makevectors(VRGetEntHandRot(p, cVR_MainHand));
				bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
				// VR_Test_Check(dropped13 == 0 && v_forward_z > 0.75, sprintf("tilting alone: the muzzle up (aim z %.2f), %g shells out (want 0)", v_forward_z, dropped13));
				t5 = (dropped13 == 0.0f) && (G->v_forward.z > 0.75f);
				bi::sprintf (qstr::tilting_alone_the_muzzle_up_aim, G->v_forward.z, dropped13);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				// localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
				bi::localcmd (qstr::vr_mock_hand_main_0_15);
				// else if(f13 >= 100 && f13 < 112)
			}
			else
			{
				t16 = f13 < 112.0f;
				if ((f13 >= 100.0f) && t16)
				{
					// if(f13 == 106)
					if (f13 == 106.0f)
					{
						// vr_rv_pushmax = 0; // (from here on: the drawn hand settled from the pose put back before it)
						G->vr_rv_pushmax = 0.0f;
					}
					// makevectors(VRGetEntHandRot(p, cVR_MainHand));
					bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
					// vector d13 = v_forward * (-10 * 0.0174533 * 0.15 * VRMetersToUnits());
					t5 = -0.0261799507f * qc::VRMetersToUnits ();
					d13 = G->v_forward * t5;
					// localcmd(sprintf("vr_mock_hand_turn main 10 0 0;vr_mock_hand_to main by %.4f %.4f %.4f\n", d13_x, d13_y, d13_z));
					bi::localcmd (bi::sprintf (qstr::vr_mock_hand_turn_main_10, d13.x, d13.y, d13.z));
					// else if(f13 == 113)
				}
				else if (f13 == 113.0f)
				{
					// VR_Test_Check(dropped13 == 0 && vr_rv_pushmax >= cvar_hget(cvarh_vr_revolver_eject_speed) && vr_rv_pushturn > cvar_hget(cvarh_vr_revolver_eject_turn),
					t5 = dropped13 == 0.0f;
					if (QI (t5))
					{
						t16 = G->vr_rv_pushmax >= qbi::cvar_hget (G->cvarh_vr_revolver_eject_speed);
					}
					t5 = t5 && t16;
					if (QI (t5))
					{
						t16 = G->vr_rv_pushturn > qbi::cvar_hget (G->cvarh_vr_revolver_eject_turn);
					}
					t5 = t5 && t16;
					// sprintf("a flick of the wrist: the hand %.2f m/s back along the bore turning %.0f deg/s, %g shells out (want 0)", vr_rv_pushmax, vr_rv_pushturn, dropped13));
					bi::sprintf (qstr::a_flick_of_the_wrist_the, G->vr_rv_pushmax, G->vr_rv_pushturn, dropped13);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					// localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
					bi::localcmd (qstr::vr_mock_hand_main_0_15);
					// else if(f13 == 121)
				}
				else if (f13 == 121.0f)
				{
					// vr_rv_pushmax = 0;
					G->vr_rv_pushmax = 0.0f;
					// else if(f13 >= 122 && f13 < 142)
				}
				else if ((f13 >= 122.0f) && (f13 < 142.0f))
				{
					// VR_RVT_HandMove(vr_rv_left * 2); // (2 m/s across it)
					qc::VR_RVT_HandMove (G->vr_rv_left * 2.0f);
					// else if(f13 == 145)
				}
				else if (f13 == 145.0f)
				{
					// VR_Test_Check(dropped13 == 0, sprintf("a push of 2 m/s across it: at most %.2f m/s along it, %g shells out (want 0)", vr_rv_pushmax, dropped13));
					t5 = dropped13 == 0.0f;
					bi::sprintf (qstr::a_push_of_2_m_s, G->vr_rv_pushmax, dropped13);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					// vr_rv_pushmax = 0;
					G->vr_rv_pushmax = 0.0f;
					// else if(f13 >= 150 && f13 < 170)
				}
				else if ((f13 >= 150.0f) && (f13 < 170.0f))
				{
					// VR_RVT_HandMove(way13 * 0.8); // (under vr_revolver_eject_speed)
					qc::VR_RVT_HandMove (way13 * 0.800000012f);
					// else if(f13 == 173)
				}
				else if (f13 == 173.0f)
				{
					// VR_Test_Check(dropped13 == 0 && vr_rv_pushmax > 0.5, sprintf("a slow push along it: %.2f m/s over 22 cm, %g shells out (want 0)", vr_rv_pushmax, dropped13));
					t5 = (dropped13 == 0.0f) && (G->vr_rv_pushmax > 0.5f);
					bi::sprintf (qstr::a_slow_push_along_it_2f, G->vr_rv_pushmax, dropped13);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					// vr_rv_pushmax = 0;
					G->vr_rv_pushmax = 0.0f;
					// else if(f13 >= 180 && f13 < 190)
				}
				else if ((f13 >= 180.0f) && (f13 < 190.0f))
				{
					// VR_Revolver_Hand(p, cVR_MainHand).rvh_loaded_at = time; // (a shell just gone in)
					I (OFS_RETURN) = qc::VR_Revolver_Hand (Ent (p), qk::cVR_MainHand).ofs ();
					QSETF (I (OFS_RETURN), fld::rvh_loaded_at, 780949, G->time);
					// VR_RVT_HandMove(way13 * 1.6);
					qc::VR_RVT_HandMove (way13 * 1.60000002f);
					// else if(f13 == 192)
				}
				else if (f13 == 192.0f)
				{
					// VR_Test_Check(dropped13 == 0 && vr_rv_pushmax > 1.4, sprintf("a push along it just after a shell went in: %.2f m/s, %g shells out (want 0)", vr_rv_pushmax, drop
					t5 = (dropped13 == 0.0f) && (G->vr_rv_pushmax > 1.39999998f);
					bi::sprintf (qstr::a_push_along_it_just_after, G->vr_rv_pushmax, dropped13);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					// else if(f13 >= 225)
				}
				else if (f13 >= 225.0f)
				{
					// if(dropped13 > 0 || f13 >= 260)
					if ((dropped13 > 0.0f) || (f13 >= 260.0f))
					{
						// float sp = vr_rv_ej_spent - vr_rvt_shots0;
						sp = G->vr_rv_ej_spent - G->vr_rvt_shots0;
						// float lv = vr_rv_ej_live - vr_rvt_dry0;
						lv = G->vr_rv_ej_live - G->vr_rvt_dry0;
						// VR_Test_Check(sp == 2 && lv == 2 && VR_Revolver_Desc(rec) == "------" && VR_RVT_LiveRounds() == vr_rvt_live0 + 2 && substring(vr_rv_lasthow, 0, 6) == "a push",
						t16 = lv == 2.0f;
						t5 = (sp == 2.0f) && t16;
						if (QI (t5))
						{
							t16 = QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::dash_dash_dash_dash_dash_dash);
						}
						t5 = t5 && t16;
						if (QI (t5))
						{
							F (OFS_RETURN) = qc::VR_RVT_LiveRounds ();
							t16 = F (OFS_RETURN) == (G->vr_rvt_live0 + 2.0f);
						}
						t5 = (t5 && t16) && QCPP_SEQ (bi::substring (G->vr_rv_lasthow, 0.0f, 6.0f).id (), qstr::a_push);
						// vr_rv_lasthow, sp, lv, VR_RVT_LiveRounds(), VR_RVT_LiveRounds() - vr_rvt_live0, VR_Revolver_Desc(rec)));
						t16 = qc::VR_RVT_LiveRounds ();
						F (OFS_RETURN) = qc::VR_RVT_LiveRounds ();
						t17 = F (OFS_RETURN) - G->vr_rvt_live0;
						I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
						bi::sprintf (qstr::s_g_spent_and_g_live, G->vr_rv_lasthow, sp, lv, t16, t17, F (OFS_RETURN));
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						// VR_Test_Check(VR_RVT_BlueRounds() - vr_rvt_blue0 == 2,
						F (OFS_RETURN) = qc::VR_RVT_BlueRounds ();
						t5 = (F (OFS_RETURN) - G->vr_rvt_blue0) == 2.0f;
						// VR_RVT_BlueRounds() - vr_rvt_blue0, VR_RVT_LiveRounds() - vr_rvt_live0));
						F (OFS_RETURN) = qc::VR_RVT_BlueRounds ();
						t16 = F (OFS_RETURN) - G->vr_rvt_blue0;
						F (OFS_RETURN) = qc::VR_RVT_LiveRounds ();
						bi::sprintf (qstr::its_live_shells_out_are_blue, t16, F (OFS_RETURN) - G->vr_rvt_live0);
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						// float want13 = 1.6 * VRMetersToUnits() * cvar_hget(cvarh_vr_revolver_eject_impulse);
						t5 = 1.60000002f * qc::VRMetersToUnits ();
						want13 = t5 * qbi::cvar_hget (G->cvarh_vr_revolver_eject_impulse);
						// float along13 = vr_rv_ej_vel * way13;
						along13 = qdot (G->vr_rv_ej_vel, way13);
						// VR_Test_Check(fabs(along13 - want13) < want13 * 0.25 && along13 > vlen(vr_rv_ej_vel) * 0.9,
						t5 = qbi::fabs (along13 - want13) < (want13 * 0.25f);
						if (QI (t5))
						{
							t16 = qbi::vlen (G->vr_rv_ej_vel) * 0.899999976f;
							t16 = along13 > t16;
						}
						t5 = t5 && t16;
						// sprintf("the live shells go the hand's way: %.0f units/s that way of %.0f (want %.0f: the hand's 1.6 m/s x %g)", along13, vlen(vr_rv_ej_vel), want13,
						F (OFS_RETURN) = qbi::vlen (G->vr_rv_ej_vel);
						// cvar_hget(cvarh_vr_revolver_eject_impulse)));
						t16 = F (OFS_RETURN);
						F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_eject_impulse);
						bi::sprintf (qstr::the_live_shells_go_the_hand, along13, t16, want13, F (OFS_RETURN));
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						// localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
						bi::localcmd (qstr::vr_mock_hand_main_0_15);
						// vr_rvt_frames = 300; // (on: the other reload modes)
						G->vr_rvt_frames = 300.0f;
						// vr_rvt_shots0 = vr_rv_ej_spent;
						G->vr_rvt_shots0 = G->vr_rv_ej_spent;
						// vr_rvt_dry0 = vr_rv_ej_live;
						G->vr_rvt_dry0 = G->vr_rv_ej_live;
						// else
						// VR_Revolver_Hand(p, cVR_MainHand).rvh_held_at = time;
					}
					else
					{
						I (OFS_RETURN) = qc::VR_Revolver_Hand (Ent (p), qk::cVR_MainHand).ofs ();
						QSETF (I (OFS_RETURN), fld::rvh_held_at, 781065, G->time);
						// VR_RVT_HandMove(way13 * 1.6);
						qc::VR_RVT_HandMove (way13 * 1.60000002f);
						// else if(s == 13 && vr_rvt_frames >= 300)
					}
				}
			}
		}
		else if ((s == 13.0f) && (G->vr_rvt_frames >= 300.0f))
		{
			// float f13b = vr_rvt_frames - 300;
			f13b = G->vr_rvt_frames - 300.0f;
			// float m13 = f13b < 40 ? 1 : 2;
			if (f13b < 40.0f)
			{
				ternary_77553 = 1.0f;
			}
			else
			{
				ternary_77553 = 2.0f;
			}
			m13 = ternary_77553;
			// float g13 = f13b % 40;
			g13 = qc::mod (f13b, 40.0f);
			// if(f13b >= 80)
			if (f13b >= 80.0f)
			{
				// cvar_set("vr_reload_mode_revolver", "3");
				bi::cvar_set (qstr::vr_reload_mode_revolver, qstr::n3);
				// VRSetEntWeaponClip(p, cVR_MainHand, 0);
				qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, 0.0f);
				// rec.wi_rv = 0;
				QSETF (rec, fld::wi_rv, 781094, 0.0f);
				// rec.wi_rv_open = 1;
				QSETF (rec, fld::wi_rv_open, 781096, 1.0f);
				// localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
				bi::localcmd (qstr::vr_mock_hand_main_0_15);
				// VR_RVT_Next();
				qc::VR_RVT_Next ();
				// else if(g13 == 1)
			}
			else if (g13 == 1.0f)
			{
				// cvar_set("vr_reload_mode_revolver", ftos(m13));
				bi::cvar_set (qstr::vr_reload_mode_revolver, Str (QI (bi::ftos (m13).bits ())));
				// VRSetEntWeaponClip(p, cVR_MainHand, 3);
				qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, 3.0f);
				// else if(g13 >= 10 && g13 < 22)
			}
			else if ((g13 >= 10.0f) && (g13 < 22.0f))
			{
				// VR_Revolver_Frame(cVR_MainHand);
				qc::VR_Revolver_Frame (game::self (), qk::cVR_MainHand);
				// VR_RVT_HandMove(-vr_rv_axis * 1.6);
				qc::VR_RVT_HandMove ((glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_axis) * 1.60000002f);
				// else if(g13 == 25)
			}
			else if (g13 == 25.0f)
			{
				// VR_Test_Check(vr_rv_ej_spent + vr_rv_ej_live == vr_rvt_shots0 + vr_rvt_dry0 && VRGetEntWeaponClip(p, cVR_MainHand) == 3 && !rec.wi_rv_open,
				t16 = G->vr_rvt_shots0 + G->vr_rvt_dry0;
				t5 = (G->vr_rv_ej_spent + G->vr_rv_ej_live) == t16;
				if (QI (t5))
				{
					t16 = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand) == 3.0f;
				}
				t5 = (t5 && t16) && !E (rec)->wi_rv_open;
				// sprintf("reload mode %g: a push along it: clip %g (want 3), out %g, chambers %s, %g shells out (want 0)", m13, VRGetEntWeaponClip(p, cVR_MainHand), rec.wi_rv_op
				F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
				// VR_Revolver_Desc(rec), vr_rv_ej_spent + vr_rv_ej_live - vr_rvt_shots0 - vr_rvt_dry0));
				t16 = F (OFS_RETURN);
				I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
				bi::sprintf (qstr::reload_mode_g_a_push_along,
				             m13,
				             t16,
				             E (rec)->wi_rv_open,
				             F (OFS_RETURN),
				             ((G->vr_rv_ej_spent + G->vr_rv_ej_live) - G->vr_rvt_shots0) - G->vr_rvt_dry0);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				// localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
				bi::localcmd (qstr::vr_mock_hand_main_0_15);
			}
			// else if(s == 14 && vr_rvt_frames == 2)
		}
		else if ((s == 14.0f) && (G->vr_rvt_frames == 2.0f))
		{
			// vr_rvt_saw1 = 0;
			G->vr_rvt_saw1 = 0.0f;
			// VR_RVT_Flicks();
			qc::VR_RVT_Flicks ();
			// vr_rvt_g = VR_RVT_Monster(256, 0, FALSE);
			G->vr_rvt_g = qc::VR_RVT_Monster (256.0f, 0.0f, 0.0f);
			// vr_rvt_n = 0;
			G->vr_rvt_n = 0.0f;
			// VR_RVT_Next();
			qc::VR_RVT_Next ();
			// else if(s == 15 || s == 16 || s == 17)
		}
		else
		{
			t5 = (s == 15.0f) || (s == 16.0f);
			t16 = s == 17.0f;
			if (t5 || t16)
			{
				// entity g = vr_rvt_g;
				g_ = G->vr_rvt_g.ofs ();
				// float alive = (g.health > 0 && g.deadflag == DEAD_NO && !g.vr_decap_died); // (a body's health is its corpse's)
				t5 = E (g_)->health > 0.0f;
				if (QI (t5))
				{
					t16 = E (g_)->deadflag == qk::DEAD_NO;
				}
				alive = (t5 && t16) && !E (g_)->vr_decap_died;
				// if(vr_rvt_frames == 1)
				if (G->vr_rvt_frames == 1.0f)
				{
					// dprint(sprintf("rvtest: %s, health %g, holding %s\n", g.classname, g.health, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"));
					if (E (g_)->vr_ag_prop)
					{
						ternary_77557 = E (E (g_)->vr_ag_prop)->netname.id ();
					}
					else
					{
						ternary_77557 = qstr::nothing.id ();
					}
					bi::dprint (
					    bi::sprintf (qstr::rvtest_s_health_g_holding_s, E (g_)->classname.bits (), E (g_)->health, ternary_77557));
					// vr_rvt_k = vr_decap_pops;
					G->vr_rvt_k = G->vr_decap_pops;
				}
				// if(alive && g.takedamage && vr_rvt_n < 8 && (vr_rvt_frames % 6) == 2)
				t16 = G->vr_rvt_n < 8.0f;
				if (((alive && E (g_)->takedamage) && t16) && qc::mod (G->vr_rvt_frames, 6.0f) == 2.0f)
				{
					// g.enemy = p; // (aware of you: no sneak attack's x vr_stealth_sneak, vr_stealth.qc)
					QSETI (g_, fld::enemy, 781220, p);
					// g.th_pain = SUB_NullPain; // (it stands as it is: no flinch bowing its head into a body shot's way)
					QSETI (g_, fld::th_pain, 781222, G->SUB_NullPain);
					// g.nextthink = 0;
					QSETF (g_, fld::nextthink, 781224, 0.0f);
					// VR_RVT_SlugAt(g, s == 15 ? -1 : (s == 16 ? 6 : 16)); // (the ogre's chest)
					if (s == 15.0f)
					{
						ternary_77558 = -1.0f;
					}
					else
					{
						if (s == 16.0f)
						{
							ternary_77559 = 6.0f;
						}
						else
						{
							ternary_77559 = 16.0f;
						}
						ternary_77558 = ternary_77559;
					}
					qc::VR_RVT_SlugAt (Ent (g_), ternary_77558);
					// vr_rvt_n++;
					G->vr_rvt_n = G->vr_rvt_n + 1.0f;
					// vr_rv_lastdmg, vr_rv_lastpart, vr_rv_lasthit == g ? "it" : (vr_rv_lasthit ? vr_rv_lasthit.classname : "nothing"),
					if (G->vr_rv_lasthit.ofs () == g_)
					{
						ternary_77560 = qstr::it.id ();
					}
					else
					{
						if (G->vr_rv_lasthit)
						{
							ternary_77561 = E (G->vr_rv_lasthit)->classname.id ();
						}
						else
						{
							ternary_77561 = qstr::nothing.id ();
						}
						ternary_77560 = ternary_77561;
						// g.health, g.deadflag));
					}
					bi::dprint (bi::sprintf (qstr::rvtest_slug_g_into_s_1f,
					                         G->vr_rvt_n,
					                         E (g_)->classname.bits (),
					                         G->vr_rv_lastdmg,
					                         G->vr_rv_lastpart,
					                         ternary_77560,
					                         E (g_)->health,
					                         E (g_)->deadflag));
				}
				// if(!alive && !vr_rvt_saw1)
				t16 = !G->vr_rvt_saw1;
				if ((!alive) && t16)
				{
					// vr_rvt_saw1 = vr_rvt_frames; // (dead: its head's pop shown as its ragdoll is made, a few frames on)
					G->vr_rvt_saw1 = G->vr_rvt_frames;
				}
				// if((!alive && vr_rvt_frames >= vr_rvt_saw1 + 30) || (vr_rvt_n >= 8 && (vr_rvt_frames % 6) == 5))
				t5 = !alive;
				if (QI (t5))
				{
					t16 = G->vr_rvt_frames >= (G->vr_rvt_saw1 + 30.0f);
				}
				t5 = t5 && t16;
				if (!QI (t5))
				{
					t16 = G->vr_rvt_n >= 8.0f && qc::mod (G->vr_rvt_frames, 6.0f) == 5.0f;
				}
				if (t5 || t16)
				{
					// vr_rvt_saw1 = 0;
					G->vr_rvt_saw1 = 0.0f;
					// if(s == 15)
					if (s == 15.0f)
					{
						// VR_Test_Check(!alive && vr_rvt_n == 1 && vr_rv_lastpart == 1 && (vr_decap_pops > vr_rvt_k || g.vr_headless),
						t5 = (!alive) && (G->vr_rvt_n == 1.0f);
						t16 = G->vr_rv_lastpart == 1.0f;
						t5 = t5 && t16;
						if (QI (t5))
						{
							t16 = (G->vr_decap_pops > G->vr_rvt_k) || E (g_)->vr_headless;
						}
						t5 = t5 && t16;
						// vr_rvt_n, vr_rv_lastdmg, vr_rv_lastpart, vr_decap_pops - vr_rvt_k, g.vr_headless));
						bi::sprintf (qstr::a_grunt_s_head_dead_to,
						             G->vr_rvt_n,
						             G->vr_rv_lastdmg,
						             G->vr_rv_lastpart,
						             G->vr_decap_pops - G->vr_rvt_k,
						             E (g_)->vr_headless);
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						// vr_rvt_g = VR_RVT_Monster(256, 35, FALSE);
						G->vr_rvt_g = qc::VR_RVT_Monster (256.0f, 35.0f, 0.0f);
						// else if(s == 16)
					}
					else if (s == 16.0f)
					{
						// VR_Test_Check(!alive && (vr_rvt_n == 2 || (vr_rvt_n == 1 && vr_rv_lastdmg >= 30)) && vr_rv_lastpart == 0,
						t5 = !alive;
						if (QI (t5))
						{
							// (a grunt's 30 health: T_DamageDeal takes ceil(damage), so one slug of more than 29 kills it: a roll of
							// 29.68 took 30, ROUND26 "blfix1206")
							t16 = G->vr_rvt_n == 2.0f ||
							      ((G->vr_rvt_n == 1.0f) && (qbi::ceil (G->vr_rv_lastdmg) >= 30.0f));
						}
						t5 = t5 && t16;
						t5 = t5 && (G->vr_rv_lastpart == 0.0f);
						// vr_rv_lastdmg));
						bi::sprintf (qstr::a_grunt_s_body_dead_to, G->vr_rvt_n, G->vr_rv_lastdmg);
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						// vr_rvt_g = VR_RVT_Monster(300, -35, TRUE); // (a big body: vr_revolver_heavy_mult)
						G->vr_rvt_g = qc::VR_RVT_Monster (300.0f, -35.0f, 1.0f);
						// else
						// VR_Test_Check(!alive && (vr_rvt_n == 4 || vr_rvt_n == 5) && vr_rv_lastpart != 1,
					}
					else
					{
						t5 = !alive;
						if (QI (t5))
						{
							t16 = (G->vr_rvt_n == 4.0f) || (G->vr_rvt_n == 5.0f);
						}
						t5 = t5 && t16;
						t5 = t5 && (G->vr_rv_lastpart != 1.0f);
						// g.max_health, vr_rvt_n, vr_rv_lastdmg, cvar_hget(cvarh_vr_revolver_heavy_mult)));
						F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_heavy_mult);
						bi::sprintf (qstr::an_ogre_s_body_g_full, E (g_)->max_health, G->vr_rvt_n, G->vr_rv_lastdmg, F (OFS_RETURN));
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						// float L = VR_DECAP_PLAYER_LENGTH;
						L_ = qk::VR_DECAP_PLAYER_LENGTH;
						// float c4 = VR_Decap_PopChance(QVR_DECAP_REVOLVER, 4 * L, 1);
						c4 = qc::VR_Decap_PopChance (qk::QVR_DECAP_REVOLVER, 4.0f * L_, 1.0f);
						// float c8 = VR_Decap_PopChance(QVR_DECAP_REVOLVER, 8 * L, 1);
						c8 = qc::VR_Decap_PopChance (qk::QVR_DECAP_REVOLVER, 8.0f * L_, 1.0f);
						// float c11 = VR_Decap_PopChance(QVR_DECAP_REVOLVER, 11 * L, 1);
						c11 = qc::VR_Decap_PopChance (qk::QVR_DECAP_REVOLVER, 11.0f * L_, 1.0f);
						// float sg8 = VR_Decap_PopChance(QVR_DECAP_SHOTGUN, 8 * L, 1);
						sg8 = qc::VR_Decap_PopChance (qk::QVR_DECAP_SHOTGUN, 8.0f * L_, 1.0f);
						// float ssg8 = VR_Decap_PopChance(QVR_DECAP_SSG, 8 * L, 1);
						ssg8 = qc::VR_Decap_PopChance (qk::QVR_DECAP_SSG, 8.0f * L_, 1.0f);
						// VR_Test_Check(c4 >= 1 && c8 >= 0.85 && c11 >= 0.4 && c8 > ssg8 && c8 > sg8,
						t5 = (c4 >= 1.0f) && (c8 >= 0.850000024f);
						t5 = t5 && (c11 >= 0.400000006f);
						t5 = t5 && (c8 > ssg8);
						t5 = t5 && (c8 > sg8);
						// c4, c8, c11, sg8, ssg8));
						bi::sprintf (qstr::its_head_pop_chance_2f_at, c4, c8, c11, sg8, ssg8);
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						// vr_rvt_g = VR_NPT_Grunt(300, WID_REVOLVER, 0);
						G->vr_rvt_g = qc::VR_NPT_Grunt (300.0f, 31.0f, 0.0f);
						// vr_rvt_n = 0;
					}
					G->vr_rvt_n = 0.0f;
					// VR_RVT_Next();
					qc::VR_RVT_Next ();
				}
				// else if(s == 18)
			}
			else if (s == 18.0f)
			{
				// entity a = vr_rvt_g;
				a = G->vr_rvt_g.ofs ();
				// if(vr_rvt_frames == 2)
				if (G->vr_rvt_frames == 2.0f)
				{
					// self = a;
					G->self = Ent (a);
					// a.enemy = p;
					QSETI (a, fld::enemy, 781419, p);
					// float t0 = a.vr_ag_prop ? a.vr_ag_prop.vr_ag_total_shots : 0;
					if (E (a)->vr_ag_prop)
					{
						ternary_77570 = E (E (a)->vr_ag_prop)->vr_ag_total_shots;
					}
					else
					{
						ternary_77570 = 0.0f;
					}
					t0 = ternary_77570;
					// if(a.vr_ag_prop) { a.vr_ag_prop.weaponinst.wi_clip = 6; VR_AG_ShootProp(a.vr_ag_prop); }
					if (E (a)->vr_ag_prop)
					{
						t16 = QF (QCPP_ADDRESS (E (E (a)->vr_ag_prop)->weaponinst, fld::wi_clip, 781432));
						QCPP_STOREP (QI (t16), I (635));
						qc::VR_AG_ShootProp (E (a)->vr_ag_prop);
					}
					// self = p;
					G->self = Ent (p);
					// VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop.weapon == WID_REVOLVER && a.vr_ag_prop.vr_ag_total_shots == t0 + 1 &&
					t5 = E (a)->vr_ag_prop.bits ();
					if (QI (t5))
					{
						t16 = E (E (a)->vr_ag_prop)->weapon == 31.0f;
					}
					t5 = t5 && t16;
					if (QI (t5))
					{
						t16 = E (E (a)->vr_ag_prop)->vr_ag_total_shots == (t0 + 1.0f);
					}
					t5 = t5 && t16;
					if (QI (t5))
					{
						// a.vr_ag_prop.weaponinst.wi_clip == 5, sprintf("an armed grunt's revolver (%s): %g shots, %g left",
						t16 = E (E (E (a)->vr_ag_prop)->weaponinst)->wi_clip == 5.0f;
					}
					t5 = t5 && t16;
					// a.vr_ag_prop ? a.vr_ag_prop.netname : "none", a.vr_ag_prop ? a.vr_ag_prop.vr_ag_total_shots - t0 : 0,
					if (E (a)->vr_ag_prop)
					{
						ternary_77571 = E (E (a)->vr_ag_prop)->netname.id ();
					}
					else
					{
						ternary_77571 = qstr::none.id ();
					}
					if (E (a)->vr_ag_prop)
					{
						ternary_77572 = E (E (a)->vr_ag_prop)->vr_ag_total_shots - t0;
					}
					else
					{
						ternary_77572 = 0.0f;
						// a.vr_ag_prop ? a.vr_ag_prop.weaponinst.wi_clip : -1));
					}
					if (E (a)->vr_ag_prop)
					{
						ternary_77573 = E (E (E (a)->vr_ag_prop)->weaponinst)->wi_clip;
					}
					else
					{
						ternary_77573 = -1.0f;
					}
					bi::sprintf (qstr::an_armed_grunt_s_revolver_s, ternary_77571, ternary_77572, ternary_77573);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					// VR_AGT_Remove(a);
					qc::VR_AGT_Remove (Ent (a));
					// VR_RVT_Next();
					qc::VR_RVT_Next ();
				}
				// else if(s == 19)
			}
			else if (s == 19.0f)
			{
				// if(vr_rvt_frames == 2)
				if (G->vr_rvt_frames == 2.0f)
				{
					// vr_rvt_n = p.vr_pouch_kind;
					G->vr_rvt_n = E (p)->vr_pouch_kind;
					// VR_WeaponUtil_EntAddWeapon(p, WID_SHOTGUN);
					qc::VR_WeaponUtil_EntAddWeapon (Ent (p), 4.0f);
					// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 0);
					qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 4.0f, 0.0f, 0.0f);
					// W_SetCurrentAmmoFor(cVR_MainHand);
					qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
				}
				// if(vr_rvt_frames == 4)
				if (G->vr_rvt_frames == 4.0f)
				{
					// VR_Reload_Take(cVR_OffHand);
					qc::VR_Reload_Take (qk::cVR_OffHand);
					// entity rs = VR_Carry_Held(p, cVR_OffHand);
					rs = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					// VR_Test_Check(vr_rvt_n == 1 + 8 && p.vr_pouch_kind == 1 && rs && rs.skin == 0,
					t5 = G->vr_rvt_n == 9.0f;
					if (QI (t5))
					{
						t16 = E (p)->vr_pouch_kind == 1.0f;
					}
					t5 = ((t5 && t16) && QF (rs)) && E (rs)->skin == 0.0f;
					// vr_rvt_n, p.vr_pouch_kind, rs ? rs.skin : -1));
					if (rs)
					{
						ternary_77575 = E (rs)->skin;
					}
					else
					{
						ternary_77575 = -1.0f;
					}
					bi::sprintf (qstr::the_pouch_s_shells_kind_g, G->vr_rvt_n, E (p)->vr_pouch_kind, ternary_77575);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					// if(rs)
					if (rs)
					{
						// VR_Hand_Release(p, cVR_OffHand, "test");
						qc::VR_Hand_Release (Ent (p), qk::cVR_OffHand, qstr::test);
						// rs.carry_player = world;
						QSETI (rs, fld::carry_player, 781538, G->world);
						// remove(rs);
						bi::remove (Ent (rs));
					}
					// self = os;
					G->self = Ent (os);
					// VR_RVT_End();
					qc::VR_RVT_End ();
					// return;
					QCPP_LEAVE ();
					return;
				}
				// self = os;
			}
		}
	}
	G->self = Ent (os);
	// };
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RVT_Rec ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_RVT_Rec ().ofs ();
}
void VR_RVT_Swipe ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RVT_Swipe (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_RVT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVT_End ();
	QCPP_DONEG ();
}
void VR_RVT_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVT_Next ();
	QCPP_DONEG ();
}
void VR_RVT_HandMove ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVT_HandMove (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_RVT_Target ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVT_Target (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_RVT_SlugAt ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVT_SlugAt (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RVT_ChamberPoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_RVT_ChamberPoint (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_RVT_Monster ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_RVT_Monster (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_RVT_Expect ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_RVT_Expect (Ent (I (OFS_PARM0)), F (OFS_PARM1)).id ();
}
void VR_RVT_LiveRounds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RVT_LiveRounds ();
}
void VR_RVT_BlueRounds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RVT_BlueRounds ();
}
void VR_RVT_Flicks ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVT_Flicks ();
	QCPP_DONEG ();
}
void VR_RVP_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVP_Start (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_RVP_Fire ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVP_Fire ();
	QCPP_DONEG ();
}
void VR_RVP_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVP_Frame ();
	QCPP_DONEG ();
}
void VR_RVR_ClearRounds ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVR_ClearRounds ();
	QCPP_DONEG ();
}
void VR_RVR_CountClass ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RVR_CountClass (Str (I (OFS_PARM0)));
}
void VR_RVR_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVR_Set (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RVR_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVR_End ();
	QCPP_DONEG ();
}
void VR_RVR_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVR_Next ();
	QCPP_DONEG ();
}
void VR_RVR_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RVR_Frame ();
	QCPP_DONEG ();
}
void VR_Revolver_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
