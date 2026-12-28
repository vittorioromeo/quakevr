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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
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
constexpr int SUB_NullPain = 880;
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
	float ok, spun;
	int p = G->vr_rvt_player.ofs ();
	{
		const SelfScope selfScope {Ent (p)};
		int h = qc::VR_Revolver_Hand (Ent (p), qk::cVR_MainHand).ofs ();
		// (vr_rv_port, vr_rv_axis, vr_rv_up)
		if (h)
		{
			F (OFS_RETURN) = qc::VR_Revolver_Frame (game::self (), qk::cVR_MainHand);
		}
		ok = QF (h) && F (OFS_RETURN);
		glm::vec3 radial = qbi::normalize (G->vr_rv_up - (G->vr_rv_axis * qdot (G->vr_rv_up, G->vr_rv_axis)));
		glm::vec3 pos0 = E (p)->offhandpos;
		glm::vec3 vel0 = E (p)->offhandvel;
		int held0 = E (p)->offhand_held.ofs ();
		// p.offhandpos = vr_rv_port + vr_rv_axis * (RV_CYL_LEN * 0.5 * RV_SCALE) + radial * (RV_CYL_RADIUS * RV_SCALE);
		Ent (p).set (&qfields::offhandpos, (G->vr_rv_port + (G->vr_rv_axis * 0.99000001f)) + (radial * 1.01249993f));
		glm::vec3 v0 = E (p)->handvel;
		glm::vec3 v1 = qc::VR_Cross (G->vr_rv_axis, radial) * xSpeed;
		Ent (p).set (&qfields::offhandvel, v0 + v1);
		// (any thing: a hand that holds one is not empty)
		if (xHolding != 0.0f)
		{
			qc::VR_Hand_Take (Ent (p), qk::cVR_OffHand, rec);
		}
		float spin0 = E (rec)->wi_rv_spin;
		rec.set (&qfields::wi_rv_spin, 0.0f);
		if (h)
		{
			Ent (h).set (&qfields::rvh_spun, -10.0f);
		}
		if (ok != 0.0f)
		{
			qc::VR_Revolver_OtherHand (qk::cVR_MainHand, Ent (h), rec);
		}
		spun = E (rec)->wi_rv_spin != 0.0f;
		rec.set (&qfields::wi_rv_spin, spin0);
		Ent (p).set (&qfields::offhandpos, pos0);
		Ent (p).set (&qfields::offhandvel, vel0);
		qc::VR_Hand_Take (Ent (p), qk::cVR_OffHand, Ent (held0));
	}
	return ok && spun;
}

// vr_revolver_test.qc:99
void VR_RVT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_End);
	qc::VR_NPT_Freeze (0.0f);
	if (G->vr_rvt_target)
	{
		bi::remove (G->vr_rvt_target);
		G->vr_rvt_target = G->world;
	}
	bi::cvar_set (qstr::vr_reload_mode_revolver, Str (QI (bi::ftos (G->vr_rvt_mode).bits ())));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_rvt_grip).bits ())));
	bi::cvar_set (qstr::vr_mock_turn_velocity, Str (QI (bi::ftos (G->vr_rvt_tv).bits ())));
	if (qvne (G->vr_rvt_flick0, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::cvar_set (qstr::vr_revolver_open_flick_speed, Str (QI (bi::ftos (G->vr_rvt_flick0.x).bits ())));
		bi::cvar_set (qstr::vr_revolver_open_flick_angle, Str (QI (bi::ftos (G->vr_rvt_flick0.y).bits ())));
		bi::cvar_set (qstr::vr_revolver_close_flick_speed, Str (QI (bi::ftos (G->vr_rvt_flick1.x).bits ())));
		bi::cvar_set (qstr::vr_revolver_close_flick_angle, Str (QI (bi::ftos (G->vr_rvt_flick1.y).bits ())));
		G->vr_rvt_flick0 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	bi::cvar_set (qstr::vr_decap_pop_roll, qstr::n1);
	bi::cvar_set (qstr::vr_revolver_spent_first, Str (QI (bi::ftos (G->vr_rvr_spent0).bits ())));
	bi::cvar_set (qstr::vr_revolver_shell_pairs, Str (QI (bi::ftos (G->vr_rvr_pairs0).bits ())));
	qc::VR_NPT_Trigger (0.0f);
	bi::localcmd (qstr::vr_mock_button_main_secondary_0);
	if (!QI (G->vr_rvt_notarget))
	{
		G->vr_rvt_player.set (&qfields::flags,
		                      E (G->vr_rvt_player)->flags - (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET));
	}
	qc::VR_Test_Verdict ();
	G->vr_rvt_step = 0.0f;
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
	float t90 = qc::VRMetersToUnits ();
	glm::vec3 d = xMs * (t90 * G->frametime);
	bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_by, d.x, d.y, d.z));
}

// vr_revolver_test.qc:134
void VR_RVT_Target (float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_Target);
	glm::vec3 at;
	{
		const SelfScope selfScope (G->vr_rvt_player);
		bi::makevectors (qc::VRGetWeaponFireRot (game::self (), qk::cVR_MainHand));
		// vector at = VRGetMuzzlePos(cVR_MainHand) + v_forward * xDist;
		glm::vec3 v4 = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		at = v4 + (G->v_forward * xDist);
	}
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::rv_target);
	Ent (t).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (t).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (t).set (&qfields::takedamage, qk::DAMAGE_YES);
	Ent (t).set (&qfields::health, 100000.0f);
	bi::setsize (Ent (t), glm::vec3 (-24.0f, -24.0f, -24.0f), glm::vec3 (24.0f, 24.0f, 24.0f));
	bi::setorigin (Ent (t), at);
	G->vr_rvt_target = Ent (t);
}

// vr_revolver_test.qc:154
void VR_RVT_SlugAt (Ent g_, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_SlugAt);
	glm::vec3 v0;
	const SelfScope selfScope (G->vr_rvt_player);
	glm::vec3 to = E (g_)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * xUp);
	if (xUp < 0.0f && qc::VR_Decap_HeadZone (g_))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		v0 = E (g_)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		to = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	}
	v0 = qbi::normalize (E (G->vr_rvt_player)->origin - E (g_)->origin) * 48.0f;
	glm::vec3 from = to + v0;
	from.z = to.z;
	qc::VR_Revolver_SlugFrom (from, qbi::normalize (to - from), 128.0f);
}

// vr_revolver_test.qc:172
glm::vec3 VR_RVT_ChamberPoint (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_ChamberPoint);
	const SelfScope selfScope (G->vr_rvt_player);
	qc::VR_Revolver_Frame (game::self (), qk::cVR_MainHand);
	int r = qc::VR_RVT_Rec ().ofs ();
	float t0 = 90.0f + (60.0f * c);
	float a = ((t0 + qc::VR_Revolver_CylAngle (Ent (r))) + qk::RV_SWING) * 0.0174532998f;
	// vector at = vr_rv_port + (vr_rv_left * cos(a) + vr_rv_up * sin(a)) * (1.45 * RV_SCALE) - vr_rv_axis * 0.4;
	glm::vec3 at = (G->vr_rv_port + (((G->vr_rv_left * qbi::cos (a)) + (G->vr_rv_up * qbi::sin (a))) * 0.652500033f)) -
	               (G->vr_rv_axis * 0.400000006f);
	return at;
}

// vr_revolver_test.qc:187
Ent VR_RVT_Monster (float xDist, float xYaw, float xOgre)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_Monster);
	float ternary;
	int ternary_77508;
	int p = G->vr_rvt_player.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + xYaw));
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * xDist), 0.0f, Ent (p));
	if (G->trace_fraction < 1.0f)
	{
		ternary = 40.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	glm::vec3 at = G->trace_endpos - (G->v_forward * ternary);
	int os = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	if (xOgre != 0.0f)
	{
		ternary_77508 = qstr::monster_ogre.id ();
	}
	else
	{
		ternary_77508 = qstr::monster_army.id ();
	}
	game::self ().set (&qfields::classname, game::Str (ternary_77508));
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 777733, F (OFS_RETURN));
	float repl = qbi::cvar_hget (G->cvarh_vr_agrunt_repl);
	bi::cvar_set (qstr::vr_agrunt_repl, qstr::n0);
	if (xOgre != 0.0f)
	{
		qc::VR_AGR_StockOgre (game::self ());
	}
	else
	{
		qc::monster_army ();
	}
	bi::cvar_set (qstr::vr_agrunt_repl, Str (QI (bi::ftos (repl).bits ())));
	bi::droptofloor ();
	int m = G->self.ofs ();
	G->self = Ent (os);
	return Ent (m);
}

// vr_revolver_test.qc:211
Str VR_RVT_Expect (Ent r, float xShots)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_Expect);
	int s = qstr::empty.id ();
	float n = 0.0f;
	float k = 1.0f;
	while (frame.turn () && (k <= 12.0f) && (n < xShots))
	{
		if (qc::VR_Revolver_Chamber (r, E (r)->wi_rv_at + k) == 1.0f)
		{
			s = bi::strcat (Str (s), qstr::f).id ();
			n = n + 1.0f;
		}
		else
		{
			s = bi::strcat (Str (s), qstr::c).id ();
		}
		k = k + 1.0f;
	}
	return Str (s);
}

// vr_revolver_test.qc:230
float VR_RVT_LiveRounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_LiveRounds);
	int t1 = I (87828); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	// entity e = find(world, classname, VR_RELOAD_CLASS);
	int e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	while (frame.turn () && e)
	{
		float t0 = E (e)->vr_ammo_aid == qk::AID_SHELLS;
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
	return n;
}

// vr_revolver_test.qc:243
float VR_RVT_BlueRounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVT_BlueRounds);
	int t1 = I (87828); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	// entity e = find(world, classname, VR_RELOAD_CLASS);
	int e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	while (frame.turn () && e)
	{
		// if(e.vr_ammo_aid == AID_SHELLS && !e.carry_player && e.skin == 1) { n++; }
		float t0 = E (e)->vr_ammo_aid == 1.0f;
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
	return n;
}

// vr_revolver_test.qc:255
void VR_RVT_Flicks ()
{
	QCPP_ENTERF (21716);
	int h = bi::spawn ().ofs ();
	float dt = 0.013888889f;
	float r1 = 0.0f;
	float k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 8.0f) && (!r1)))
			break;
		r1 = qc::VR_Revolver_FlickRate (Ent (h), 400.0f, dt);
		k = k + 1.0f;
	}
	float t0 = r1 == 1.0f;
	bi::sprintf (qstr::a_flick_of_400_deg_s, k, (k * 400.0f) * dt);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	QSETF (h, fld::rvh_fcp, 777856, 0.0f);
	QSETF (h, fld::rvh_fc, 777858, 0.0f);
	QSETF (h, fld::rvh_fop, 777860, 0.0f);
	QSETF (h, fld::rvh_fo, 777862, 0.0f);
	float r2 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 20.0f) && (!r2)))
			break;
		r2 = qc::VR_Revolver_FlickRate (Ent (h), 300.0f, dt);
		k = k + 1.0f;
	}
	t0 = r2 == 0.0f;
	bi::sprintf (qstr::a_roll_of_300_deg_s, r2);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	QSETF (h, fld::rvh_fcp, 777884, 0.0f);
	QSETF (h, fld::rvh_fc, 777886, 0.0f);
	QSETF (h, fld::rvh_fop, 777888, 0.0f);
	QSETF (h, fld::rvh_fo, 777890, 0.0f);
	F (OFS_RETURN) = qc::VR_Revolver_FlickRate (Ent (h), 900.0f, dt);
	t0 = F (OFS_RETURN);
	t0 = t0 + qc::VR_Revolver_FlickRate (Ent (h), 900.0f, dt);
	float r3 = t0 + qc::VR_Revolver_FlickRate (Ent (h), 0.0f, dt);
	t0 = r3 == 0.0f;
	bi::sprintf (qstr::a_jerk_of_900_deg_s, r3);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	QSETF (h, fld::rvh_fcp, 777914, 0.0f);
	QSETF (h, fld::rvh_fc, 777916, 0.0f);
	QSETF (h, fld::rvh_fop, 777918, 0.0f);
	QSETF (h, fld::rvh_fo, 777920, 0.0f);
	float r4 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 8.0f) && (!r4)))
			break;
		r4 = qc::VR_Revolver_FlickRate (Ent (h), -350.0f, dt);
		k = k + 1.0f;
	}
	QSETF (h, fld::rvh_fcp, 777935, 0.0f);
	QSETF (h, fld::rvh_fc, 777937, 0.0f);
	QSETF (h, fld::rvh_fop, 777939, 0.0f);
	QSETF (h, fld::rvh_fo, 777941, 0.0f);
	float r5 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 20.0f) && (!r5)))
			break;
		r5 = qc::VR_Revolver_FlickRate (Ent (h), -250.0f, dt);
		k = k + 1.0f;
	}
	t0 = (r4 == -1.0f) && (r5 == 0.0f);
	bi::sprintf (qstr::the_other_way_350_deg_s, r4, r5);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	float s0 = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_speed);
	float a0 = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_angle);
	bi::cvar_set (qstr::vr_revolver_open_flick_speed, qstr::n200);
	bi::cvar_set (qstr::vr_revolver_open_flick_angle, qstr::n60);
	QSETF (h, fld::rvh_fcp, 777978, 0.0f);
	QSETF (h, fld::rvh_fc, 777980, 0.0f);
	QSETF (h, fld::rvh_fop, 777982, 0.0f);
	QSETF (h, fld::rvh_fo, 777984, 0.0f);
	float r6 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 30.0f) && (!r6)))
			break;
		r6 = qc::VR_Revolver_FlickRate (Ent (h), 300.0f, dt);
		k = k + 1.0f;
	}
	t0 = (r6 == 1.0f) && (k >= 14.0f);
	bi::sprintf (qstr::customized_200_deg_s_60_deg, k, (k * 300.0f) * dt);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (qstr::vr_revolver_open_flick_speed, Str (QI (bi::ftos (s0).bits ())));
	bi::cvar_set (qstr::vr_revolver_open_flick_angle, Str (QI (bi::ftos (a0).bits ())));
	float w0 = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_time);
	bi::cvar_set (qstr::vr_revolver_open_flick_speed, qstr::n50);
	bi::cvar_set (qstr::vr_revolver_open_flick_angle, qstr::n30);
	bi::cvar_set (qstr::vr_revolver_open_flick_time, qstr::n0_25);
	QSETF (h, fld::rvh_fct, 778033, 0.0f);
	QSETF (h, fld::rvh_fcp, 778035, 0.0f);
	QSETF (h, fld::rvh_fc, 778037, 0.0f);
	QSETF (h, fld::rvh_fot, 778039, 0.0f);
	QSETF (h, fld::rvh_fop, 778041, 0.0f);
	QSETF (h, fld::rvh_fo, 778043, 0.0f);
	float r7 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 60.0f) && (!r7)))
			break;
		r7 = qc::VR_Revolver_FlickRate (Ent (h), 50.0f, dt);
		k = k + 1.0f;
	}
	bi::cvar_set (qstr::vr_revolver_open_flick_time, qstr::n1_2);
	QSETF (h, fld::rvh_fct, 778061, 0.0f);
	QSETF (h, fld::rvh_fcp, 778063, 0.0f);
	QSETF (h, fld::rvh_fc, 778065, 0.0f);
	QSETF (h, fld::rvh_fot, 778067, 0.0f);
	QSETF (h, fld::rvh_fop, 778069, 0.0f);
	QSETF (h, fld::rvh_fo, 778071, 0.0f);
	float r8 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 60.0f) && (!r8)))
			break;
		r8 = qc::VR_Revolver_FlickRate (Ent (h), 50.0f, dt);
		k = k + 1.0f;
	}
	t0 = (r7 == 0.0f) && (r8 == 1.0f);
	bi::sprintf (qstr::a_slow_30_deg_roll_over, r7, k);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (qstr::vr_revolver_open_flick_speed, Str (QI (bi::ftos (s0).bits ())));
	bi::cvar_set (qstr::vr_revolver_open_flick_angle, Str (QI (bi::ftos (a0).bits ())));
	bi::cvar_set (qstr::vr_revolver_open_flick_time, Str (QI (bi::ftos (w0).bits ())));
	QSETF (h, fld::rvh_fct, 778111, 0.0f);
	QSETF (h, fld::rvh_fcp, 778113, 0.0f);
	QSETF (h, fld::rvh_fc, 778115, 0.0f);
	QSETF (h, fld::rvh_fot, 778117, 0.0f);
	QSETF (h, fld::rvh_fop, 778119, 0.0f);
	QSETF (h, fld::rvh_fo, 778121, 0.0f);
	float r9 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 60.0f) && (!r9)))
			break;
		r9 = qc::VR_Revolver_FlickRate (Ent (h), 350.0f, dt);
		k = k + 1.0f;
	}
	t0 = r9 == 1.0f;
	bi::sprintf (qstr::default_flick_30_deg_at_350, k, k * dt, w0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	float hw0 = qbi::cvar_hget (G->cvarh_vr_revolver_flick_hand_weight);
	float hc0 = qbi::cvar_hget (G->cvarh_vr_revolver_flick_hand_cap);
	bi::tune_set (qstr::vr_revolver_flick_hand_weight, qstr::n150);
	bi::tune_set (qstr::vr_revolver_flick_hand_cap, qstr::n1_2);
	t0 = ((qc::VR_Revolver_FlickForce (0.0f, 3.0f) == 0.0f) && (qc::VR_Revolver_FlickForce (5.0f, 3.0f) == 10.0f) &&
	      (qc::VR_Revolver_FlickForce (250.0f, 1.0f) == 400.0f) && (qc::VR_Revolver_FlickForce (400.0f, -1.0f) == 400.0f) &&
	      (qc::VR_Revolver_FlickForce (-250.0f, -1.0f) == -400.0f)) &&
	     qc::VR_Revolver_FlickForce (-250.0f, 1.0f) == -250.0f;
	float t1 = qc::VR_Revolver_FlickForce (0.0f, 3.0f);
	float t2 = qc::VR_Revolver_FlickForce (250.0f, 1.0f);
	F (OFS_RETURN) = qc::VR_Revolver_FlickForce (400.0f, -1.0f);
	bi::sprintf (qstr::the_flick_s_force_hand_alone, t1, t2, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::tune_set (qstr::vr_revolver_flick_hand_weight, Str (QI (bi::ftos (hw0).bits ())));
	bi::tune_set (qstr::vr_revolver_flick_hand_cap, Str (QI (bi::ftos (hc0).bits ())));
	float gs0 = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_arm_share);
	float gh0 = qbi::cvar_hget (G->cvarh_vr_revolver_open_swing_hold);
	bi::cvar_set (qstr::vr_revolver_open_flick_arm_share, qstr::n0_45);
	bi::cvar_set (qstr::vr_revolver_open_swing_hold, qstr::n0_35);
	QSETF (h, fld::rvh_swing, 778233, 0.0f);
	float g1 = qc::VR_Revolver_SwingGuard (Ent (h), 0.300000012f, -1.0f);
	float g2 = qc::VR_Revolver_SwingGuard (Ent (h), 0.600000024f, -1.0f);
	float g3 = qc::VR_Revolver_SwingGuard (Ent (h), 0.100000001f, -1.0f);
	QSETF (h, fld::rvh_swing, 778251, G->time - 0.400000006f);
	float g4 = qc::VR_Revolver_SwingGuard (Ent (h), 0.100000001f, -1.0f);
	float g5 = qc::VR_Revolver_SwingGuard (Ent (h), 0.100000001f, 0.100000001f);
	float g6 = qc::VR_Revolver_SwingGuard (Ent (h), 0.100000001f, 0.5f);
	bi::cvar_set (qstr::vr_revolver_open_flick_arm_share, qstr::n1_2);
	float g7 = qc::VR_Revolver_SwingGuard (Ent (h), 1.0f, 0.0f);
	bi::cvar_set (qstr::vr_revolver_open_flick_arm_share, Str (QI (bi::ftos (gs0).bits ())));
	bi::cvar_set (qstr::vr_revolver_open_swing_hold, Str (QI (bi::ftos (gh0).bits ())));
	QSETF (h, fld::rvh_arm, 778286, 0.300000012f);
	QSETF (h, fld::rvh_wrist, 778288, 0.100000001f);
	float s1 = qc::VR_Revolver_ArmShare (Ent (h));
	QSETF (h, fld::rvh_wrist, 778293, 0.0f);
	QSETF (h, fld::rvh_arm, 778295, 0.0f);
	float s2 = qc::VR_Revolver_ArmShare (Ent (h));
	t0 = ((((!g1) && g2) && g3) && (!g4)) && g5 && (!g6) && (!g7);
	bi::sprintf (qstr::the_swing_guard_a_flick_with, g1, g2, g3, g4, g5, g6, g7);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (qbi::fabs (s1 - 0.75f) < 0.00100000005f) && (s2 == 0.0f);
	bi::sprintf (qstr::the_arm_s_share_0_3, s1, s2);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	float pe0 = qbi::cvar_hget (G->cvarh_vr_revolver_eject_speed);
	bi::cvar_set (qstr::vr_revolver_eject_speed, qstr::n1_2);
	float p1 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 40.0f) && (!p1)))
			break;
		p1 = qc::VR_Revolver_PushStep (Ent (h),
		                               1.5f,
		                               (float)((int)k & (int)1.0f) != 0.0f ? 75.0f : 20.0f,
		                               (float)((int)k & (int)4.0f) != 0.0f ? 900.0f : 200.0f,
		                               dt);
		k = k + 1.0f;
	}
	float p1k = k;
	QSETF (h, fld::rvh_ejframes, 778368, 0.0f);
	QSETF (h, fld::rvh_ejpeak, 778370, 0.0f);
	QSETF (h, fld::rvh_ejrun, 778372, 0.0f);
	float p2 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 40.0f) && (!p2)))
			break;
		p2 = qc::VR_Revolver_PushStep (Ent (h), (float)((int)k & (int)2.0f) != 0.0f ? -1.20000005f : 1.20000005f, 10.0f, 100.0f, dt);
		k = k + 1.0f;
	}
	QSETF (h, fld::rvh_ejframes, 778395, 0.0f);
	QSETF (h, fld::rvh_ejpeak, 778397, 0.0f);
	QSETF (h, fld::rvh_ejrun, 778399, 0.0f);
	float p3 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 40.0f) && (!p3)))
			break;
		p3 = qc::VR_Revolver_PushStep (Ent (h), 1.5f, 75.0f, 100.0f, dt);
		k = k + 1.0f;
	}
	QSETF (h, fld::rvh_ejframes, 778416, 0.0f);
	QSETF (h, fld::rvh_ejpeak, 778418, 0.0f);
	QSETF (h, fld::rvh_ejrun, 778420, 0.0f);
	float p4 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 40.0f) && (!p4)))
			break;
		p4 = qc::VR_Revolver_PushStep (Ent (h), 1.89999998f, 10.0f, 900.0f, dt);
		k = k + 1.0f;
	}
	QSETF (h, fld::rvh_ejframes, 778437, 0.0f);
	QSETF (h, fld::rvh_ejpeak, 778439, 0.0f);
	QSETF (h, fld::rvh_ejrun, 778441, 0.0f);
	float p5 = 0.0f;
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!((k < 40.0f) && (!p5)))
			break;
		p5 = qc::VR_Revolver_PushStep (Ent (h), 0.800000012f, 10.0f, 100.0f, dt);
		k = k + 1.0f;
	}
	QSETF (h, fld::rvh_ejframes, 778458, 0.0f);
	QSETF (h, fld::rvh_ejpeak, 778460, 0.0f);
	QSETF (h, fld::rvh_ejrun, 778462, 0.0f);
	bi::cvar_set (qstr::vr_revolver_eject_speed, Str (QI (bi::ftos (pe0).bits ())));
	t0 = (p1 == 1.0f) && (p2 == 0.0f) && (p3 == 0.0f) && (p4 == 0.0f) && (p5 == 0.0f);
	bi::sprintf (qstr::the_eject_push_curved_and_wiggling, p1k, p1, p2, p3, p4, p5);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (h));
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
	G->vr_rvp_case = xCase;
	G->vr_rvp_frames = 0.0f;
	G->vr_rvp_hitat = 0.0f;
	if ((xCase < 2.0f) || (xCase == 5.0f))
	{
		ternary = qstr::n1_2.id ();
	}
	else
	{
		ternary = qstr::n2.id ();
	}
	bi::cvar_set (qstr::vr_ad_projectiles, Str (ternary));
	if (xCase == 4.0f)
	{
		ternary_77501 = qstr::n0.id ();
	}
	else
	{
		ternary_77501 = bi::ftos (G->vr_rvp_roll0).id ();
	}
	bi::cvar_set (qstr::vr_decap_pop_roll, Str (ternary_77501));
	// (the ogre's: whichever part each path's hit point is on)
	if (xCase >= 5.0f)
	{
		ternary_77502 = qstr::n0.id ();
	}
	else
	{
		ternary_77502 = bi::ftos (G->vr_rvp_posdmg0).id ();
	}
	bi::cvar_set (qstr::vr_positional_damage, Str (ternary_77502));
	if (xCase >= 5.0f)
	{
		ternary_77503 = 30.0f;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	G->vr_rvp_g = qc::VR_RVT_Monster (160.0f, ternary_77503, float (xCase >= 5.0f));
	G->vr_rvp_g.set (&qfields::enemy, G->vr_rvt_player);
	G->vr_rvp_g.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
	G->vr_rvp_pops0 = G->vr_decap_pops;
	G->vr_rvp_health0 = E (G->vr_rvp_g)->health;
}

// vr_revolver_test.qc:413
void VR_RVP_Fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVP_Fire);
	float ternary;
	int ternary_77510;
	int g_ = G->vr_rvp_g.ofs ();
	const SelfScope selfScope (G->vr_rvt_player);
	float head = (G->vr_rvp_case == 0.0f) || (G->vr_rvp_case == 2.0f) || (G->vr_rvp_case == 4.0f);
	glm::vec3 v0 = E (g_)->origin;
	if (G->vr_rvp_case >= 5.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 6.0f;
	}
	glm::vec3 to = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ternary);
	if (head != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Decap_HeadZone (Ent (g_));
	}
	if (head && F (OFS_RETURN))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		v0 = E (g_)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		to = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	}
	// vector dir = normalize(to - VRGetMuzzlePos(cVR_MainHand));
	glm::vec3 dir = qbi::normalize (to - ((E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f)));
	float ad = qc::AD_Pellets (G->self);
	if (G->vr_rvp_case == 4.0f)
	{
		qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, WID_SHOTGUN, 0.0f, 6.0f);
		// (W_FireShotgun's)
		G->vr_pellet_damage = qbi::cvar_hget (G->cvarh_vr_dmg_shotgun);
		G->vr_decap_weapon = qk::QVR_DECAP_SHOTGUN;
		qc::FireBullets (qk::cVR_MainHand, 6.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_decap_weapon = 0.0f;
		G->vr_pellet_damage = 0.0f;
	}
	else
	{
		qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, WID_REVOLVER, 0.0f, qk::RV_CHAMBERS);
		// (W_FireRevolver's)
		qc::VR_Revolver_SlugBegin (game::self ());
		qc::FireBullets (qk::cVR_MainHand, 1.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_Revolver_SlugEnd ();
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
}

// vr_revolver_test.qc:447
void VR_RVP_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVP_Frame);
	float t0;
	int g_ = G->vr_rvp_g.ofs ();
	G->vr_rvp_frames = G->vr_rvp_frames + 1.0f;
	if (E (g_)->health > 0.0f)
	{
		// (it stands as it is: no attack, no grenade into the next one)
		Ent (g_).set (&qfields::nextthink, 0.0f);
	}
	if (G->vr_rvp_frames == 2.0f)
	{
		// (its health as it has started: walkmonster_start_go's)
		G->vr_rvp_health0 = E (g_)->health;
		qc::VR_RVP_Fire ();
	}
	if ((G->vr_rvp_frames > 2.0f) && !G->vr_rvp_hitat &&
	    (((E (g_)->health < G->vr_rvp_health0) || E (g_)->vr_decap_died) || E (g_)->deadflag != qk::DEAD_NO))
	{
		G->vr_rvp_hitat = G->vr_rvp_frames;
	}
	float timedout = G->vr_rvp_frames >= 150.0f;
	if ((!(G->vr_rvp_hitat && (G->vr_rvp_hitat != 0.0f) && (G->vr_rvp_frames >= (G->vr_rvp_hitat + 30.0f)))) && (!timedout))
	{
		return;
	}
	float c = G->vr_rvp_case;
	int path = (c < 2.0f) || (c == 5.0f) ? qstr::hitscan.id () : qstr::ad_s_projectile.id ();
	float popped = (G->vr_decap_pops > G->vr_rvp_pops0) || E (g_)->vr_headless;
	if (timedout != 0.0f)
	{
		bi::sprintf (qstr::case_g_s_timed_out_the, c, path);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
	}
	else if ((c == 0.0f) || (c == 2.0f))
	{
		bi::sprintf (qstr::s_slug_at_a_grunt_s,
		             path,
		             popped,
		             G->vr_decap_pops - G->vr_rvp_pops0,
		             E (g_)->vr_headless,
		             E (g_)->health);
		qc::VR_Test_Check (popped, Str (QI (F (OFS_RETURN))));
	}
	else if ((c == 1.0f) || (c == 3.0f))
	{
		t0 = !popped;
		bi::sprintf (qstr::s_slug_at_a_grunt_s_2, path, popped, E (g_)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	else if (c == 4.0f)
	{
		bi::sprintf (qstr::s_shotgun_blast_at_a_grunt, path, popped);
		qc::VR_Test_Check (popped, Str (QI (F (OFS_RETURN))));
	}
	else
	{
		float dealt = G->vr_rvp_health0 - E (g_)->health;
		float scale = qbi::max_ (0.00100000005f, c == 6.0f ? qbi::cvar_hget (G->cvarh_vr_ad_pellet_damage) : 1.0f);
		if (c == 5.0f)
		{
			G->vr_rvp_ogre = dealt;
			t0 = dealt > 0.0f;
			bi::sprintf (qstr::s_slug_into_an_ogre_s, path, dealt);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			float near_ = qbi::fabs ((dealt / scale) - G->vr_rvp_ogre) <= (0.0799999982f * G->vr_rvp_ogre);
			t0 = dealt / scale;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_heavy_mult);
			bi::sprintf (qstr::s_slug_into_an_ogre_s_2, path, dealt, t0, G->vr_rvp_ogre, F (OFS_RETURN));
			qc::VR_Test_Check (near_, Str (QI (F (OFS_RETURN))));
		}
	}
	bi::remove (Ent (g_));
	G->vr_rvp_g = G->world;
	if ((c + 1.0f) < qk::VR_RVP_CASES)
	{
		qc::VR_RVP_Start (c + 1.0f);
		return;
	}
	bi::cvar_set (qstr::vr_ad_projectiles, Str (QI (bi::ftos (G->vr_rvp_proj0).bits ())));
	bi::cvar_set (qstr::vr_decap_pop_roll, Str (QI (bi::ftos (G->vr_rvp_roll0).bits ())));
	bi::cvar_set (qstr::vr_ad_pellet_spread, Str (QI (bi::ftos (G->vr_rvp_spread0).bits ())));
	bi::tune_set (qstr::vr_revolver_dmg_random, Str (QI (bi::ftos (G->vr_rvp_random0).bits ())));
	bi::cvar_set (qstr::vr_positional_damage, Str (QI (bi::ftos (G->vr_rvp_posdmg0).bits ())));
	if (!QI (G->vr_rvt_notarget))
	{
		G->vr_rvt_player.set (&qfields::flags,
		                      E (G->vr_rvt_player)->flags - (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET));
	}
	G->vr_rvp_on = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_revolver_test.qc:537
void VR_RVR_ClearRounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVR_ClearRounds);
	// entity e = find(world, classname, VR_RELOAD_CLASS);
	int e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	while (frame.turn () && e)
	{
		// entity nx = find(e, classname, VR_RELOAD_CLASS);
		int nx = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
		if (!E (e)->carry_player)
		{
			bi::remove (Ent (e));
		}
		e = nx;
	}
}

// vr_revolver_test.qc:548
float VR_RVR_CountClass (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVR_CountClass);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, xClass).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	return n;
}

// vr_revolver_test.qc:561
void VR_RVR_Set (Ent r, float xBits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVR_Set);
	r.set (&qfields::wi_rv, xBits);
	r.set (&qfields::wi_rv_open, 1.0f);
	// VRSetEntWeaponClip(vr_rvt_player, cVR_MainHand, VR_Revolver_Count(r, 1));
	float t90 = qc::VR_Revolver_Count (r, 1.0f);
	qc::VRSetEntWeaponClip (G->vr_rvt_player, 1.0f, t90);
	G->vr_rv_loaded = 0.0f;
	G->vr_rv_ej_live = 0.0f;
	G->vr_rv_ej_spent = 0.0f;
}

// vr_revolver_test.qc:569
void VR_RVR_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RVR_End);
	qc::VR_RVR_ClearRounds ();
	qc::VR_NPT_Freeze (0.0f);
	bi::cvar_set (qstr::vr_reload_mode_revolver, Str (QI (bi::ftos (G->vr_rvr_mode).bits ())));
	bi::cvar_set (qstr::vr_revolver_spent_first, Str (QI (bi::ftos (G->vr_rvr_spent0).bits ())));
	bi::cvar_set (qstr::vr_revolver_shell_pairs, Str (QI (bi::ftos (G->vr_rvr_pairs0).bits ())));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_rvt_grip).bits ())));
	bi::localcmd (qstr::vr_mock_button_main_secondary_0);
	if (!QI (G->vr_rvt_notarget))
	{
		G->vr_rvt_player.set (&qfields::flags,
		                      E (G->vr_rvt_player)->flags - (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET));
	}
	G->vr_rvr_step = 0.0f;
	qc::VR_Test_Verdict ();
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
	int t90, t91, t93;
	float offReady, onReady, before, used, snd0, lo, hi, single, took, ternary_77520, t6, t7, t8;
	int sh, kept, loose, t5;
	glm::vec3 v0;
	int p = G->vr_rvt_player.ofs ();
	int os = G->self.ofs ();
	G->self = Ent (p);
	G->vr_rvr_frames = G->vr_rvr_frames + 1.0f;
	int rec = qc::VR_RVT_Rec ().ofs ();
	int h = qc::VR_Revolver_Hand (Ent (p), qk::cVR_MainHand).ofs ();
	float s = G->vr_rvr_step;
	// (a safety net only: a stuck step, the revolver gone)
	if ((G->vr_rvr_frames > 720.0f) || ((s > 1.0f) && QCPP_ENOT (rec)))
	{
		// WeaponIdToWeaponName(VRGetEntWeapon(p, cVR_MainHand))));
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (p)->weapon + (E (p)->weapon2 * 0.0f)).id ();
		bi::sprintf (qstr::step_g_timed_out_or_its, s, F (OFS_RETURN));
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_RVR_End ();
		G->self = Ent (os);
		return;
	}
	switch (qcpp_case (s))
	{
		case 1:
			if (G->time < E (p)->vr_readytime)
			{
				G->vr_rvr_frames = 0.0f;
			}
			else
			{
				switch (qcpp_case (G->vr_rvr_frames))
				{
					case 1:
						bi::localcmd (qstr::vr_mock_hand_main_0_15);
						break;
					case 12:
						bi::cvar_set (qstr::vr_reload_mode_revolver, qstr::n3);
						bi::cvar_set (qstr::vr_revolver_spent_first, qstr::n1_2);
						bi::cvar_set (qstr::vr_revolver_shell_pairs, qstr::n1_2);
						Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
						Ent (p).set (&qfields::ammo_shells, 100.0f);
						qc::VR_WeaponUtil_EntAddWeapon (Ent (p), WID_REVOLVER);
						qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_REVOLVER, 0.0f, qk::RV_CHAMBERS);
						qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
						// if(VRGetEntWeapon(p, cVR_OffHand) != WID_FIST) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
						if (((E (p)->weapon * 0.0f) + E (p)->weapon2) != 0.0f)
						{
							qc::VRGiveEntWeapon (Ent (p), 0.0f, 0.0f, 0.0f, 0.0f);
						}
						break;
					case 16:
						if (rec)
						{
							F (OFS_RETURN) = qc::VR_Reload_ManualInHand (Ent (p), qk::cVR_MainHand);
						}
						qc::VR_Test_Check (float (QF (rec) && F (OFS_RETURN)), qstr::a_revolver_in_the_main_hand);
						if (rec)
						{
							qc::VR_RVR_Set (Ent (rec), qk::VR_RVR_LSLS_L);
						}
						qc::VR_RVR_Next ();
						break;
				}
			}
			break;
		case 2:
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
			if (G->vr_rvr_frames == 33.0f)
			{
				bi::localcmd (qstr::vr_mock_button_main_secondary_0);
			}
			if (((G->vr_rv_ej_spent + G->vr_rv_ej_live) > 0.0f) || (G->vr_rvr_frames == 60.0f))
			{
				// VR_Test_Check(vr_rv_ej_spent == 2 && vr_rv_ej_live == 0 && VR_Revolver_Count(rec, 1) == 3 && VR_Revolver_Count(rec, 2) == 0 && VRGetWeaponClip(cVR_MainHand) ==
				t6 = G->vr_rv_ej_live == 0.0f;
				t5 = QI ((G->vr_rv_ej_spent == 2.0f) && t6 && (qc::VR_Revolver_Count (Ent (rec), 1.0f) == 3.0f) &&
				         (qc::VR_Revolver_Count (Ent (rec), 2.0f) == 0.0f) &&
				         (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 3.0f));
				t90 = qc::VR_Revolver_Desc (Ent (rec)).id ();
				t6 = QF (t90);
				F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
				bi::sprintf (qstr::b_y_spent_first_g_spent, G->vr_rv_ej_spent, G->vr_rv_ej_live, t6, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
				qc::VR_Test_Check (float (!qc::VR_Revolver_EjectReady (Ent (h))), qstr::right_after_it_the_motions_don);
				qc::VR_RVR_Next ();
			}
			break;
		case 3:
			if (G->vr_rvr_frames == 30.0f)
			{
				bi::localcmd (qstr::vr_mock_button_main_secondary_1);
			}
			if (G->vr_rvr_frames == 33.0f)
			{
				bi::localcmd (qstr::vr_mock_button_main_secondary_0);
			}
			if ((G->vr_rv_ej_live > 0.0f) || (G->vr_rvr_frames == 60.0f))
			{
				t6 = G->vr_rv_ej_live == 3.0f;
				t5 = QI ((G->vr_rv_ej_spent == 2.0f) && t6 &&
				         QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::dash_dash_dash_dash_dash_dash) &&
				         (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f) &&
				         (qc::VR_RVT_BlueRounds () >= 3.0f));
				t91 = qc::VR_Revolver_Desc (Ent (rec)).id ();
				t6 = QF (t91);
				t7 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
				F (OFS_RETURN) = qc::VR_RVT_BlueRounds ();
				bi::sprintf (qstr::b_y_again_the_live_ones, G->vr_rv_ej_spent, G->vr_rv_ej_live, t6, t7, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
				qc::VR_RVR_ClearRounds ();
				qc::VR_RVR_Next ();
			}
			break;
		default:
			if ((s == 4.0f) && (G->vr_rvr_frames == 2.0f))
			{
				// L L - L - -
				qc::VR_RVR_Set (Ent (rec), 69.0f);
				qc::VR_Revolver_Eject (qk::cVR_MainHand, Ent (rec), qstr::test_none_spent, glm::vec3 (0.0f, 0.0f, 0.0f));
				t6 = G->vr_rv_ej_live == 3.0f;
				t5 = QI ((G->vr_rv_ej_spent == 0.0f) && t6 &&
				         QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::dash_dash_dash_dash_dash_dash) &&
				         (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f));
				I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
				bi::sprintf (qstr::none_spent_all_at_once_g, G->vr_rv_ej_spent, G->vr_rv_ej_live, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
				bi::cvar_set (qstr::vr_revolver_spent_first, qstr::n0);
				qc::VR_RVR_Set (Ent (rec), qk::VR_RVR_LSLS_L);
				qc::VR_Revolver_Eject (qk::cVR_MainHand, Ent (rec), qstr::test_the_option_off, glm::vec3 (0.0f, 0.0f, 0.0f));
				t6 = G->vr_rv_ej_live == 3.0f;
				t5 = QI ((G->vr_rv_ej_spent == 2.0f) && t6 &&
				         QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::dash_dash_dash_dash_dash_dash) &&
				         (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f));
				I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
				bi::sprintf (qstr::spent_first_off_all_at_once, G->vr_rv_ej_spent, G->vr_rv_ej_live, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
				offReady = qc::VR_Revolver_EjectReady (Ent (h));
				bi::cvar_set (qstr::vr_revolver_spent_first, qstr::n1_2);
				onReady = qc::VR_Revolver_EjectReady (Ent (h));
				Ent (h).set (&qfields::rvh_rod, G->time - 0.00999999978f);
				t5 = QI (offReady && (!onReady) && qc::VR_Revolver_EjectReady (Ent (h)));
				F (OFS_RETURN) = qc::VR_Revolver_EjectReady (Ent (h));
				bi::sprintf (qstr::the_motions_guard_off_g_want, offReady, onReady, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
				qc::VR_RVR_ClearRounds ();
				qc::VR_RVR_Next ();
			}
			else
			{
				t5 = QI ((s == 5.0f) && (G->vr_rvr_frames == 2.0f));
				if (t5)
				{
					qc::VR_RVR_Set (Ent (rec), 0.0f);
					before = E (p)->ammo_shells;
					qc::VR_Reload_Take (qk::cVR_OffHand);
					sh = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					// VR_Test_Check(sh && sh.vr_ammo_count == 2 && sh.skin == 1 && sh.model == VR_RELOAD_PAIR && p.ammo_shells == before - 2,
					if (sh)
					{
						t5 = QI (E (sh)->vr_ammo_count == 2.0f);
					}
					t5 = QI (QF (sh) && QF (t5) && (E (sh)->skin == 1.0f) &&
					         QCPP_SEQ (E (sh)->model, G->VR_RELOAD_PAIR_) && (E (p)->ammo_shells == (before - 2.0f)));
					bi::sprintf (qstr::the_pouch_with_the_revolver_g,
					             sh ? E (sh)->vr_ammo_count : -1.0f,
					             sh ? E (sh)->skin : -1.0f,
					             sh ? E (sh)->model.id () : qstr::nothing.id (),
					             before,
					             E (p)->ammo_shells);
					qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
					used = 0.0f;
					snd0 = qc::VR_RVR_CountClass (qstr::vr_reload_shell2);
					if (sh)
					{
						QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (3.0f));
						v0 = QV (OFS_RETURN);
						bi::setorigin (Ent (sh), (v0 + qc::VR_RVT_ChamberPoint (4.0f)) * 0.5f);
						used = qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (sh), 1.0f);
					}
					lo = qbi::min_ (G->vr_rv_lastch, G->vr_rv_lastch2);
					hi = qbi::max_ (G->vr_rv_lastch, G->vr_rv_lastch2);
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
						t93 = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
						t6 = t93 == G->world.ofs ();
					}
					t5 = QI (QF (t5) && t6 && (qc::VR_RVR_CountClass (qstr::vr_reload_shell2) == (snd0 + 1.0f)));
					t6 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
					I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
					t7 = F (OFS_RETURN);
					t8 = qc::VR_RVR_CountClass (qstr::vr_reload_shell2) - snd0;
					bi::sprintf (qstr::the_pair_at_chambers_3_4, used, G->vr_rv_loaded, G->vr_rv_lastch, G->vr_rv_lastch2, t6, t7, t8);
					qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
					qc::VR_RVR_Set (Ent (rec), 341.0f);
					qc::VR_Reload_Take (qk::cVR_OffHand);
					sh = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					single = sh ? E (sh)->vr_ammo_count : -1.0f;
					if (sh)
					{
						QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (5.0f));
						bi::setorigin (Ent (sh), QV (OFS_RETURN));
						qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (sh), 1.0f);
					}
					t6 = G->vr_rv_loaded == 1.0f;
					t5 = QI ((single == 1.0f) && t6 && (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 6.0f));
					F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
					bi::sprintf (qstr::one_place_left_the_pouch_gives, single, G->vr_rv_loaded, F (OFS_RETURN));
					qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
					qc::VR_RVR_Set (Ent (rec), 597.0f);
					qc::VR_Reload_Take (qk::cVR_OffHand);
					sh = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					took = sh ? E (sh)->vr_ammo_count : -1.0f;
					used = 0.0f;
					if (sh)
					{
						QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (5.0f));
						bi::setorigin (Ent (sh), QV (OFS_RETURN));
						used = qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (sh), 1.0f);
					}
					kept = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					t5 = QI ((took == 2.0f) && (!used) && (G->vr_rv_loaded == 1.0f) && (G->vr_rv_lastch == 5.0f));
					t6 = G->vr_rv_lastch2 < 0.0f;
					// kept.vr_ammo_count == 1 && kept.model == VR_RELOAD_SHELL && VRGetWeaponClip(cVR_MainHand) == 5,
					t5 = QI ((QF (t5) && t6) && QF (kept) && (E (kept)->vr_ammo_count == 1.0f) &&
					         QCPP_SEQ (E (kept)->model, G->VR_RELOAD_SHELL_) &&
					         (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 5.0f));
					ternary_77520 = kept ? E (kept)->vr_ammo_count : 0.0f;
					F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
					bi::sprintf (qstr::a_pair_with_one_empty_chamber,
					             took,
					             G->vr_rv_loaded,
					             G->vr_rv_lastch,
					             ternary_77520,
					             F (OFS_RETURN));
					qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
					if (kept)
					{
						qc::VR_Hand_Release (Ent (p), qk::cVR_OffHand, qstr::test);
						Ent (kept).set (&qfields::carry_player, G->world);
						bi::remove (Ent (kept));
					}
					bi::cvar_set (qstr::vr_revolver_shell_pairs, qstr::n0);
					qc::VR_RVR_Set (Ent (rec), 0.0f);
					qc::VR_Reload_Take (qk::cVR_OffHand);
					sh = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					single = sh ? E (sh)->vr_ammo_count : -1.0f;
					if (sh)
					{
						QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (2.0f));
						bi::setorigin (Ent (sh), QV (OFS_RETURN));
						qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (sh), 1.0f);
					}
					QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (0.0f));
					loose = qc::VR_Reload_MakeRound (0.0f, qk::AID_SHELLS, 2.0f, QV (OFS_RETURN), glm::vec3 (0.0f, 0.0f, 0.0f))
					            .ofs ();
					used = qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (loose), 0.0f);
					t5 = QI ((single == 1.0f) && !used && (E (loose)->vr_ammo_count == 1.0f));
					t6 = G->vr_rv_loaded == 2.0f;
					t5 = QI (QF (t5) && t6 && (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 2.0f));
					F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
					bi::sprintf (qstr::pairs_off_the_pouch_gives_g,
					             single,
					             E (loose)->vr_ammo_count,
					             G->vr_rv_loaded,
					             F (OFS_RETURN));
					qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
					bi::remove (Ent (loose));
					bi::cvar_set (qstr::vr_revolver_shell_pairs, qstr::n1_2);
					qc::VR_RVR_End ();
				}
			}
			break;
	}
	G->self = Ent (os);
}

// vr_revolver_test.qc:760
void VR_Revolver_TestFrame ()
{
	QCPP_ENTERF (21726);
	float t1 = F (77586); // (read before written on a path: the VM's slot)
	float ternary_77517, ternary_77524, t5, t9, t16;
	int ternary_77509;
	float req = qbi::cvar_hget (G->cvarh_vr_rv_test);
	if (req != 0.0f)
	{
		bi::cvar_set (qstr::vr_rv_test, qstr::n0);
		G->vr_rvt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		if (!G->vr_rvt_player)
		{
			bi::dprint (qstr::rvtest_no_player_nl);
			QCPP_LEAVE ();
			return;
		}
		// (the nail pistol's test's helpers: its grunts, its trigger)
		G->vr_npt_player = G->vr_rvt_player;
		int os0 = G->self.ofs ();
		G->self = G->vr_rvt_player;
		if ((req >= 2.0f) && (req <= 4.0f))
		{
			qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_REVOLVER);
			qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, WID_REVOLVER, 0.0f, qk::RV_CHAMBERS);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
			if (req == 3.0f)
			{
				qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_REVOLVER, 0.0f, qk::RV_CHAMBERS);
				qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
			}
			QSETF (G->self, fld::ammo_shells, 779587, qbi::max_ (E (G->self)->ammo_shells, 36.0f));
			if (req == 4.0f)
			{
				bi::cvar_set (qstr::vr_reload_mode_revolver, qstr::n3);
				int r4 = qc::VRGetEntWeaponInst (G->self, qk::cVR_MainHand).ofs ();
				// (live, spent, live, spent, empty, live)
				QSETF (r4, fld::wi_rv, 779598, 1177.0f);
				qc::VRSetEntWeaponClip (G->self, qk::cVR_MainHand, 3.0f);
				QSETF (r4, fld::wi_rv_open, 779604, 1.0f);
			}
			bi::dprint (
			    bi::sprintf (qstr::rvtest_a_revolver_in_s_nl,
			                 req == 3.0f ? qstr::both_hands.id ()
			                             : (req == 4.0f ? qstr::the_main_hand_swung_out.id () : qstr::the_main_hand.id ())));
			G->self = Ent (os0);
			QCPP_LEAVE ();
			return;
		}
		if (req == 5.0f)
		{
			G->self = Ent (os0);
			G->vr_rvt_g = qc::VR_NPT_Grunt (200.0f, WID_REVOLVER, 0.0f);
			bi::dprint (bi::sprintf (qstr::rvtest_an_armed_grunt_with_s,
			                         E (G->vr_rvt_g)->vr_ag_prop ? E (E (G->vr_rvt_g)->vr_ag_prop)->netname.id ()
			                                                     : qstr::nothing.id ()));
			QCPP_LEAVE ();
			return;
		}
		G->self = Ent (os0);
		if (req == 6.0f)
		{
			qc::VR_Test_Begin (qstr::rvpop);
			G->vr_rvp_proj0 = qbi::cvar_hget (G->cvarh_vr_ad_projectiles);
			G->vr_rvp_roll0 = qbi::cvar_hget (G->cvarh_vr_decap_pop_roll);
			G->vr_rvp_spread0 = qbi::cvar_hget (G->cvarh_vr_ad_pellet_spread);
			bi::cvar_set (qstr::vr_ad_pellet_spread, qstr::n0);
			G->vr_rvp_random0 = qbi::cvar_hget (G->cvarh_vr_revolver_dmg_random);
			G->vr_rvp_posdmg0 = qbi::cvar_hget (G->cvarh_vr_positional_damage);
			bi::tune_set (qstr::vr_revolver_dmg_random, qstr::n0);
			G->vr_rvt_notarget = (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET) != 0.0f;
			QSETF (G->vr_rvt_player, fld::flags, 779674, (float)((int)E (G->vr_rvt_player)->flags | (int)qk::FL_NOTARGET));
			G->vr_rvp_on = 1.0f;
			qc::VR_RVP_Start (0.0f);
			QCPP_LEAVE ();
			return;
		}
		G->vr_rvr_mode = qbi::cvar_hget (G->cvarh_vr_reload_mode_revolver);
		G->vr_rvr_spent0 = qbi::cvar_hget (G->cvarh_vr_revolver_spent_first);
		G->vr_rvr_pairs0 = bi::hostpref (G->cvarh_vr_revolver_shell_pairs);
		G->vr_rvt_notarget = (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET) != 0.0f;
		if (req == 7.0f)
		{
			qc::VR_Test_Begin (qstr::rvreload);
			G->vr_rvt_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
			// (as rvtest: the gun stays in the hand without the grip held)
			bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1_2);
			QSETF (G->vr_rvt_player, fld::flags, 779704, (float)((int)E (G->vr_rvt_player)->flags | (int)qk::FL_NOTARGET));
			qc::VR_NPT_Freeze (1.0f);
			G->vr_rvr_step = 1.0f;
			G->vr_rvr_frames = 0.0f;
			QCPP_LEAVE ();
			return;
		}
		bi::cvar_set (qstr::vr_revolver_spent_first, qstr::n0);
		bi::cvar_set (qstr::vr_revolver_shell_pairs, qstr::n0);
		qc::VR_Test_Begin (qstr::rvtest);
		G->vr_rvt_mode = qbi::cvar_hget (G->cvarh_vr_reload_mode_revolver);
		G->vr_rvt_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		G->vr_rvt_tv = qbi::cvar_hget (G->cvarh_vr_mock_turn_velocity);
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1_2);
		bi::cvar_set (qstr::vr_mock_turn_velocity, qstr::n1_2);
		glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_speed);
		G->vr_rvt_flick0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_angle));
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_revolver_close_flick_speed);
		G->vr_rvt_flick1 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_revolver_close_flick_angle));
		bi::cvar_set (qstr::vr_revolver_open_flick_speed, qstr::n350);
		bi::cvar_set (qstr::vr_revolver_open_flick_angle, qstr::n30);
		bi::cvar_set (qstr::vr_revolver_close_flick_speed, qstr::n300);
		bi::cvar_set (qstr::vr_revolver_close_flick_angle, qstr::n25);
		G->vr_rvt_notarget = (float)((int)E (G->vr_rvt_player)->flags & (int)qk::FL_NOTARGET) != 0.0f;
		t1 = QF (QCPP_ADDRESS (G->vr_rvt_player, fld::flags, 779765));
		QCPP_STOREP (QI (t1), QI ((float)((int)E (G->vr_rvt_player)->flags | (int)qk::FL_NOTARGET)));
		qc::VR_NPT_Freeze (1.0f);
		G->vr_rvt_step = 1.0f;
		G->vr_rvt_frames = 0.0f;
	}
	if (G->vr_rvp_on != 0.0f)
	{
		qc::VR_RVP_Frame ();
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_rvr_step != 0.0f)
	{
		qc::VR_RVR_Frame ();
		QCPP_LEAVE ();
		return;
	}
	if (!QI (G->vr_rvt_step))
	{
		QCPP_LEAVE ();
		return;
	}
	int p = G->vr_rvt_player.ofs ();
	int os = G->self.ofs ();
	G->self = Ent (p);
	G->vr_rvt_frames = G->vr_rvt_frames + 1.0f;
	int rec = qc::VR_RVT_Rec ().ofs ();
	if (G->vr_rv_shots > G->vr_rvt_seen)
	{
		if (G->vr_rvt_last > 0.0f)
		{
			G->vr_rvt_mingap = qbi::min_ (G->vr_rvt_mingap, G->time - G->vr_rvt_last);
			G->vr_rvt_maxgap = qbi::max_ (G->vr_rvt_maxgap, G->time - G->vr_rvt_last);
		}
		G->vr_rvt_seen = G->vr_rv_shots;
		G->vr_rvt_last = G->time;
		if (G->vr_rvt_target.bits () && (G->vr_rv_lasthit == G->vr_rvt_target))
		{
			G->vr_rvt_hits = G->vr_rvt_hits + 1.0f;
		}
		// (a safety net only: a stuck step)
	}
	if (G->vr_rvt_frames > 1440.0f)
	{
		bi::sprintf (qstr::step_g_timed_out, G->vr_rvt_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		G->self = Ent (os);
		qc::VR_RVT_End ();
		QCPP_LEAVE ();
		return;
	}
	float s = G->vr_rvt_step;
	float t0_77585 = s == 1.0f;
	if (QI (t0_77585))
	{
		t1 = G->time < E (G->vr_rvt_player)->vr_readytime;
	}
	if (t0_77585 && t1)
	{
		// (the player not ready yet after spawning: its guns don't fire)
		G->vr_rvt_frames = 0.0f;
	}
	else if ((s == 1.0f) && (G->vr_rvt_frames == 1.0f))
	{
		// (the main hand out ahead, aiming level)
		bi::localcmd (qstr::vr_mock_hand_main_0_15);
	}
	else if ((s == 1.0f) && (G->vr_rvt_frames < 12.0f))
	{
	}
	else if ((s == 1.0f) && (G->vr_rvt_frames == 12.0f))
	{
		bi::cvar_set (qstr::vr_reload_mode_revolver, qstr::n3);
		QSETF (p, fld::flags, 779848, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		QSETF (p, fld::ammo_shells, 779850, 100.0f);
		qc::VR_WeaponUtil_EntAddWeapon (Ent (p), WID_REVOLVER);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_REVOLVER, 0.0f, qk::RV_CHAMBERS);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		// if(VRGetEntWeapon(p, cVR_OffHand) != WID_FIST) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
		if (((E (p)->weapon * 0.0f) + E (p)->weapon2) != 0.0f)
		{
			qc::VRGiveEntWeapon (Ent (p), 0.0f, 0.0f, 0.0f, 0.0f);
		}
		qc::VRSetAttackFinished (game::self (), qk::cVR_MainHand, 0.0f);
		qc::VR_NPT_Trigger (0.0f);
		G->vr_rv_closed = 0.0f;
		G->vr_rv_opened = 0.0f;
		G->vr_rv_loaded = 0.0f;
		G->vr_rv_ej_live = 0.0f;
		G->vr_rv_ej_spent = 0.0f;
		G->vr_rv_dry = 0.0f;
		G->vr_rv_shots = 0.0f;
		G->vr_rvt_seen = 0.0f;
		G->vr_rvt_hits = 0.0f;
		G->vr_rvt_mingap = 1000.0f;
		G->vr_rvt_maxgap = 0.0f;
		qc::VR_RVT_Target (80.0f);
	}
	else if ((s == 1.0f) && (G->vr_rvt_frames == 14.0f))
	{
		// VR_Test_Check(VRGetWeapon(cVR_MainHand) == WID_REVOLVER && rec && VR_Revolver_Desc(rec) == "LLLLLL" &&
		float t6 = E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f);
		t5 = (((t6 == 31.0f) && QF (rec) && QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::llllll) &&
		       (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 6.0f)) &&
		      qc::VR_Reload_ManualInHand (Ent (p), qk::cVR_MainHand)) &&
		     (float)((int)E (p)->vr_rv_hud & (int)131072.0f);
		float t8 = qc::WeaponIdToWeaponName (E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f)).bits ();
		if (rec)
		{
			t9 = qc::VR_Revolver_Desc (Ent (rec)).bits ();
			ternary_77509 = QI (t9);
		}
		else
		{
			ternary_77509 = qstr::qmark.id ();
		}
		t9 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
		F (OFS_RETURN) = qc::VR_Reload_ManualInHand (Ent (p), qk::cVR_MainHand);
		bi::sprintf (qstr::in_hand_s_chambers_s_clip, t8, ternary_77509, t9, F (OFS_RETURN), E (p)->vr_rv_hud);
		qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
		G->vr_rvt_saw2 = 0.0f;
		G->vr_rvt_saw1 = 0.0f;
		qc::VR_RVT_Next ();
	}
	else if (s == 2.0f)
	{
		qc::VR_NPT_Trigger (float (G->vr_rvt_frames <= 50.0f));
		// if(vr_rvt_frames <= 50 && VRGetWeaponFrame(cVR_MainHand) == 1) { vr_rvt_saw1 = TRUE; }
		if ((G->vr_rvt_frames <= 50.0f) && ((E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 1.0f))
		{
			G->vr_rvt_saw1 = 1.0f;
		}
		// if(vr_rvt_frames <= 50 && VRGetWeaponFrame(cVR_MainHand) == 2) { vr_rvt_saw2 = TRUE; }
		if ((G->vr_rvt_frames <= 50.0f) && ((E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 2.0f))
		{
			G->vr_rvt_saw2 = 1.0f;
		}
		if (G->vr_rvt_frames == 60.0f)
		{
			t5 = G->vr_rv_shots == 1.0f;
			bi::sprintf (qstr::double_action_the_trigger_held_0, G->vr_rv_shots);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_rvt_saw1 && vr_rvt_saw2 && VRGetWeaponFrame(cVR_MainHand) == 0,
			t5 = G->vr_rvt_saw1 && G->vr_rvt_saw2 &&
			     ((E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 0.0f);
			// vr_rvt_saw1, vr_rvt_saw2, VRGetWeaponFrame(cVR_MainHand)));
			bi::sprintf (qstr::the_hammer_cocked_frame_1_seen,
			             G->vr_rvt_saw1,
			             G->vr_rvt_saw2,
			             E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f));
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			// (the gaps: step 3's alone)
			G->vr_rvt_last = 0.0f;
			G->vr_rvt_mingap = 1000.0f;
			G->vr_rvt_maxgap = 0.0f;
			t5 = ((E (rec)->wi_rv_at == 1.0f) && QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::slllll)) &&
			     qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 5.0f;
			int t92 = qc::VR_Revolver_Desc (Ent (rec)).id ();
			t16 = QF (t92);
			F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			bi::sprintf (qstr::the_cylinder_turned_a_chamber_chamber, E (rec)->wi_rv_at, t16, F (OFS_RETURN));
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			qc::VR_RVT_Next ();
		}
	}
	else if (s == 3.0f)
	{
		qc::VR_NPT_Trigger (float (((float)((int)G->vr_rvt_frames & (int)1.0f) != 0.0f) && (G->vr_rv_shots < 6.0f)));
		if ((G->vr_rv_shots >= 6.0f) && !E (p)->button0 && (!G->vr_npt_trigger))
		{
			float cool = qbi::cvar_hget (G->cvarh_vr_revolver_cooldown);
			t5 = (G->vr_rv_shots == 6.0f) && float (G->vr_rv_dry == 0.0f);
			bi::sprintf (qstr::six_shots_g_g_clicks, G->vr_rv_shots, G->vr_rv_dry);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			t5 = G->vr_rvt_mingap >= (cool - 0.00100000005f) &&
			     G->vr_rvt_maxgap <= ((cool + (3.0f * G->frametime)) + 0.00100000005f);
			bi::sprintf (qstr::its_rate_gaps_3f_3f_s, G->vr_rvt_mingap, G->vr_rvt_maxgap, cool, 2.0f * G->frametime);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			t5 = G->vr_rvt_hits == 6.0f;
			bi::sprintf (qstr::on_the_target_g_of_6, G->vr_rvt_hits);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			t5 = QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::ssssss) &&
			     qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f;
			int t93 = qc::VR_Revolver_Desc (Ent (rec)).id ();
			t16 = QF (t93);
			F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			bi::sprintf (qstr::spent_s_clip_g, t16, F (OFS_RETURN));
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			G->vr_rvt_at0 = E (rec)->wi_rv_at;
			qc::VR_RVT_Next ();
		}
	}
	else if (s == 4.0f)
	{
		qc::VR_NPT_Trigger (float ((G->vr_rvt_frames >= 26.0f) && (G->vr_rvt_frames <= 28.0f)));
		if (G->vr_rvt_frames == 40.0f)
		{
			t16 = G->vr_rv_dry == 1.0f;
			t5 = (G->vr_rv_shots == 6.0f) && t16;
			if (QI (t5))
			{
				t16 = E (rec)->wi_rv_at;
				t16 = t16 == qc::VR_RV_Wrap (G->vr_rvt_at0 + 1.0f);
			}
			t5 = t5 && t16;
			bi::sprintf (qstr::a_seventh_pull_a_click_g, G->vr_rv_dry, G->vr_rv_shots, E (rec)->wi_rv_at, G->vr_rvt_at0);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			bi::remove (G->vr_rvt_target);
			G->vr_rvt_target = G->world;
			qc::VR_RVT_Next ();
		}
	}
	else if (s == 5.0f)
	{
		if (G->vr_rvt_frames == 1.0f)
		{
			bi::localcmd (qstr::vr_mock_button_main_secondary_1);
		}
		if (G->vr_rvt_frames == 4.0f)
		{
			bi::localcmd (qstr::vr_mock_button_main_secondary_0);
		}
		if (E (rec)->wi_rv_open || (G->vr_rvt_frames == 30.0f))
		{
			t5 = E (rec)->wi_rv_open && (G->vr_rv_opened == 1.0f) && QCPP_SEQ (G->vr_rv_lasthow, qstr::the_eject_button);
			bi::sprintf (qstr::b_y_swung_out_g_by, E (rec)->wi_rv_open, G->vr_rv_lasthow);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			qc::VR_RVT_Next ();
		}
	}
	else if (s == 6.0f)
	{
		if (G->vr_rvt_frames == 30.0f)
		{
			bi::localcmd (qstr::vr_mock_button_main_secondary_1);
		}
		if (G->vr_rvt_frames == 33.0f)
		{
			bi::localcmd (qstr::vr_mock_button_main_secondary_0);
		}
		if (((G->vr_rv_ej_spent + G->vr_rv_ej_live) > 0.0f) || (G->vr_rvt_frames == 60.0f))
		{
			t16 = G->vr_rv_ej_live == 0.0f;
			t5 = (G->vr_rv_ej_spent == 6.0f) && t16 &&
			     QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::dash_dash_dash_dash_dash_dash) &&
			     (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f) &&
			     (float)((int)E (p)->vr_rv_hud & (int)8192.0f);
			I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
			bi::sprintf (qstr::b_y_again_g_spent_and,
			             G->vr_rv_ej_spent,
			             G->vr_rv_ej_live,
			             F (OFS_RETURN),
			             float ((float)((int)E (p)->vr_rv_hud & (int)8192.0f) != 0.0f));
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			qc::VR_RVT_Next ();
		}
	}
	else
	{
		t16 = G->vr_rvt_frames == 2.0f;
		if ((s == 7.0f) && t16)
		{
			float before = E (p)->ammo_shells;
			float okAll = 1.0f;
			int got = qstr::empty.id ();
			float blue = 0.0f;
			t5 = E (p)->vr_pouch_kind == 9.0f;
			bi::sprintf (qstr::the_pouch_with_the_revolver_in, E (p)->vr_pouch_kind);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			float c = 0.0f;
			for (;;)
			{
				QCPP_LOOP ();
				if (!(c < 3.0f))
					break;
				t5 = c == 0.0f;
				if (QI (t5))
				{
					ternary_77517 = 3.0f;
				}
				else
				{
					t5 = c == 1.0f;
					ternary_77517 = QI (t5) ? 5.0f : 0.0f;
				}
				float want = ternary_77517;
				qc::VR_Reload_Take (qk::cVR_OffHand);
				int sh = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
				if (sh)
				{
					t5 = E (sh)->skin == 1.0f;
				}
				if (QF (sh) && t5)
				{
					blue = blue + 1.0f;
				}
				t5 = QCPP_ENOT (sh);
				if (!QI (t5))
				{
					t16 = E (sh)->vr_ammo_count != 1.0f;
				}
				if (t5 || t16)
				{
					okAll = 0.0f;
					bi::sprintf (qstr::took_g, sh ? E (sh)->vr_ammo_count : -1.0f);
					got = bi::strcat (Str (got), Str (QI (F (OFS_RETURN)))).id ();
				}
				if (sh)
				{
					QSETV (OFS_RETURN, qc::VR_RVT_ChamberPoint (want));
					bi::setorigin (Ent (sh), QV (OFS_RETURN));
					qc::VR_Revolver_LoadInto (qk::cVR_MainHand, Ent (sh), 1.0f);
				}
				bi::sprintf (qstr::g, G->vr_rv_lastch);
				got = bi::strcat (Str (got), Str (QI (F (OFS_RETURN)))).id ();
				if (G->vr_rv_lastch != want)
				{
					okAll = 0.0f;
				}
				c = c + 1.0f;
			}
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
				int t94 = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
				t16 = t94 == G->world.ofs ();
			}
			t5 = t5 && t16;
			t16 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
			bi::sprintf (qstr::three_single_shells_by_chamber_want, got, t16, before, E (p)->ammo_shells, F (OFS_RETURN));
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			t5 = blue == 3.0f;
			bi::sprintf (qstr::the_shells_taken_from_the_pouch, blue);
			qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
			qc::VR_RVT_Next ();
		}
		else if (s == 8.0f)
		{
			// (holding it)
			if (G->vr_rvt_frames == 1.0f)
			{
				bi::localcmd (qstr::vr_mock_button_off_grip_1);
			}
			if (G->vr_rvt_frames == 6.0f)
			{
				qc::VR_Reload_Take (qk::cVR_OffHand);
				// (the engine's, as the shell's slide into its chamber ends)
				bi::cvar_set (qstr::vr_test_collect_chamber_off, qstr::n1);
				G->vr_rvt_n = -1.0f;
				G->vr_rvt_k = 1.0f;
				for (;;)
				{
					QCPP_LOOP ();
					if (!((G->vr_rvt_k <= 6.0f) && (G->vr_rvt_n < 0.0f)))
						break;
					if (qc::VR_Revolver_Chamber (Ent (rec), E (rec)->wi_rv_at + G->vr_rvt_k) == 0.0f)
					{
						G->vr_rvt_n = qc::VR_RV_Wrap (E (rec)->wi_rv_at + G->vr_rvt_k);
					}
					G->vr_rvt_k = G->vr_rvt_k + 1.0f;
				}
			}
			if (G->vr_rvt_frames == 8.0f)
			{
				bi::localcmd (qstr::vr_mock_hand_to_off_lport);
			}
			if ((G->vr_rvt_frames == 14.0f) || (G->vr_rvt_frames == 7.0f))
			{
				int hr = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
				int ternary_77522 = hr ? E (hr)->classname.id () : qstr::nothing.id ();
				// hr ? vlen(VR_Reload_RoundRef(hr) - p.loadportpos) : -1, VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand)));
				float ternary_77523 = hr ? E (hr)->vr_ammo_count : 0.0f;
				if (hr)
				{
					QSETV (OFS_RETURN, qc::VR_Reload_RoundRef (Ent (hr)));
					ternary_77524 = qbi::vlen (QV (OFS_RETURN) - E (p)->loadportpos);
				}
				else
				{
					ternary_77524 = -1.0f;
				}
				float t26 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING));
				bi::dprint (
				    bi::sprintf (qstr::rvtest_frame_g_the_off_hand,
				                 G->vr_rvt_frames,
				                 ternary_77522,
				                 ternary_77523,
				                 ternary_77524,
				                 ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * 0.0f) + t26));
			}
			float chOff = qbi::cvar_hget (G->cvarh_vr_test_collect_chamber_off);
			if (((G->vr_rv_loaded >= 4.0f) && (G->vr_rvt_frames > 8.0f) && (chOff >= 0.0f)) || (G->vr_rvt_frames == 70.0f))
			{
				t16 = G->vr_rv_lastch == G->vr_rvt_n;
				t5 = (G->vr_rv_loaded == 4.0f) && t16 && (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 4.0f);
				F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
				bi::sprintf (qstr::by_the_hands_the_off_hand, G->vr_rv_lastch, G->vr_rvt_n, F (OFS_RETURN));
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				t5 = (chOff >= 0.0f) && (chOff <= 0.5f);
				bi::sprintf (qstr::the_shell_s_slide_ends_in, chOff);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				bi::localcmd (qstr::vr_mock_button_off_grip_0);
				qc::VR_RVT_Next ();
			}
		}
		else if (s == 9.0f)
		{
			if (G->vr_rvt_frames == 2.0f)
			{
				int rh = qc::VR_Revolver_Hand (Ent (p), qk::cVR_MainHand).ofs ();
				float since = G->time - E (rh)->rvh_held_at;
				float spd = qbi::cvar_hget (G->cvarh_vr_revolver_spin_speed);
				float r0 = G->vr_rv_refusals;
				float afterLoad = qc::VR_RVT_Swipe (Ent (rec), spd + 0.699999988f, 0.0f);
				float holding = qc::VR_RVT_Swipe (Ent (rec), spd + 0.699999988f, 1.0f);
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_spin_hold);
				QSETF (rh, fld::rvh_held_at, 780511, (G->time - F (OFS_RETURN)) - 0.0500000007f);
				float slow = qc::VR_RVT_Swipe (Ent (rec), spd * 0.75f, 0.0f);
				float fast = qc::VR_RVT_Swipe (Ent (rec), spd + 0.699999988f, 0.0f);
				// (sprintf: 8 arguments at most)
				int swiped = bi::sprintf (qstr::g_g_g_g, afterLoad, holding, slow, fast).id ();
				t5 = ((!afterLoad) && (!holding) && !slow) && fast && (G->vr_rv_refusals == (r0 + 1.0f)) && (since < 0.5f);
				bi::sprintf (qstr::swipes_spun_2f_s_after_a, since, spd * 0.75f, spd + 0.699999988f, swiped, G->vr_rv_refusals - r0);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				G->vr_rvt_at0 = E (rec)->wi_rv_at;
				G->vr_rvt_turned = 0.0f;
				// (a swipe may have turned it already: from where it is)
				G->vr_rvt_k = qc::VR_Revolver_CylAngle (Ent (rec));
				G->vr_rvt_prevcyl = qc::VR_Revolver_CylAngle (Ent (rec));
				QSETF (rec, fld::wi_rv_spin, 780565, 900.0f);
			}
			else if (G->vr_rvt_frames > 2.0f)
			{
				float cyl = qc::VR_Revolver_CylAngle (Ent (rec));
				float t96 = qc::VR_RV_AngleNorm (cyl - G->vr_rvt_prevcyl);
				G->vr_rvt_turned = G->vr_rvt_turned + t96;
				G->vr_rvt_prevcyl = cyl;
				if ((E (rec)->wi_rv_spin == 0.0f && E (rec)->wi_rv_ofs == 0.0f) || (G->vr_rvt_frames == 400.0f))
				{
					float steps = qbi::rint ((G->vr_rvt_turned - (G->vr_rvt_k + (60.0f * G->vr_rvt_at0))) / 60.0f);
					t5 = E (rec)->wi_rv_spin == 0.0f && E (rec)->wi_rv_ofs == 0.0f;
					t16 = G->vr_rvt_turned > 300.0f;
					t5 = t5 && t16;
					if (QI (t5))
					{
						float t97 = qc::VR_Revolver_CylAngle (Ent (rec));
						t16 = qbi::fabs (qc::VR_RV_AngleNorm (t97 - (G->vr_rvt_k + G->vr_rvt_turned))) < 0.00999999978f;
					}
					t5 = t5 && t16;
					if (QI (t5))
					{
						t16 = E (rec)->wi_rv_at;
						t16 = t16 == qc::VR_RV_Wrap (G->vr_rvt_at0 - steps);
					}
					t5 = t5 && t16;
					t16 = (G->vr_rvt_frames - 2.0f) * G->frametime;
					I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
					bi::sprintf (qstr::spun_turned_1f_deg_over_2f,
					             G->vr_rvt_turned,
					             t16,
					             E (rec)->wi_rv_at,
					             G->vr_rvt_at0,
					             F (OFS_RETURN));
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					qc::VR_RVT_Next ();
				}
			}
		}
		else if (s == 10.0f)
		{
			if (G->vr_rvt_frames == 2.0f)
			{
				G->vr_rv_rollmax = 0.0f;
			}
			if (G->vr_rvt_frames == 26.0f)
			{
				bi::localcmd (qstr::vr_mock_hand_turn_main_0);
			}
			if ((!E (rec)->wi_rv_open) || (G->vr_rvt_frames == 60.0f))
			{
				t16 = G->vr_rv_closed == 1.0f;
				t5 = (!E (rec)->wi_rv_open) && t16 &&
				     QCPP_SEQ (bi::substring (G->vr_rv_lasthow, 0.0f, 7.0f).id (), qstr::a_flick);
				bi::sprintf (qstr::a_flick_away_from_its_cylinder,
				             float (!E (rec)->wi_rv_open),
				             G->vr_rv_lasthow,
				             G->vr_rv_rollmax);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				G->vr_rvt_want = qc::VR_RVT_Expect (Ent (rec), 2.0f);
				G->vr_rvt_got = qstr::empty;
				G->vr_rvt_shots0 = G->vr_rv_shots;
				G->vr_rvt_dry0 = G->vr_rv_dry;
				G->vr_rvt_n = 0.0f;
				qc::VR_RVT_Next ();
			}
		}
		else if (s == 11.0f)
		{
			float ph = qc::mod (G->vr_rvt_frames, 26.0f);
			qc::VR_NPT_Trigger (float ((ph >= 1.0f) && (ph <= 2.0f) && ((G->vr_rv_shots - G->vr_rvt_shots0) < 2.0f)));
			if ((ph == 12.0f) && (G->vr_rvt_n < 12.0f))
			{
				t5 = ((G->vr_rv_shots - G->vr_rvt_shots0) + G->vr_rv_dry) - G->vr_rvt_dry0;
				if (t5 > bi::strlen (G->vr_rvt_got))
				{
					G->vr_rvt_got = game::Str (
					    bi::strcat (G->vr_rvt_got,
					                Str ((G->vr_rv_shots - G->vr_rvt_shots0) > G->vr_rvt_n ? qstr::f.id () : qstr::c.id ()))
					        .id ());
					G->vr_rvt_n = G->vr_rv_shots - G->vr_rvt_shots0;
				}
			}
			if (((G->vr_rv_shots - G->vr_rvt_shots0) >= 2.0f) && (ph == 20.0f))
			{
				t5 = QCPP_SEQ (G->vr_rvt_got, G->vr_rvt_want);
				bi::sprintf (qstr::chamber_tracking_the_pulls_s_want, G->vr_rvt_got, G->vr_rvt_want);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				G->vr_rvt_live0 = qc::VR_RVT_LiveRounds ();
				G->vr_rvt_blue0 = qc::VR_RVT_BlueRounds ();
				qc::VR_RVT_Next ();
			}
		}
		else if (s == 12.0f)
		{
			if (G->vr_rvt_frames == 2.0f)
			{
				G->vr_rvt_n = G->vr_rv_swingrefused;
				G->vr_rvt_k = 0.0f;
			}
			if ((G->vr_rvt_frames >= 8.0f) && (G->vr_rvt_frames < 20.0f))
			{
				qc::VR_RVT_HandMove (glm::vec3 (0.0f, 0.0f, 7.0f));
				bi::localcmd (qstr::vr_mock_hand_turn_main_0_2);
				G->vr_rvt_k = qbi::max_ (G->vr_rvt_k, G->vr_rv_armshare);
			}
			if ((G->vr_rvt_frames >= 30.0f) && (G->vr_rvt_frames < 42.0f))
			{
				qc::VR_RVT_HandMove (glm::vec3 (0.0f, 0.0f, -7.0f));
				bi::localcmd (qstr::vr_mock_hand_turn_main_0_3);
			}
			if (G->vr_rvt_frames == 100.0f)
			{
				t5 = (!E (rec)->wi_rv_open) && (G->vr_rv_swingrefused > G->vr_rvt_n) && (G->vr_rvt_k > 0.449999988f);
				bi::sprintf (qstr::a_melee_swing_rolling_the_wrist,
				             E (rec)->wi_rv_open,
				             G->vr_rv_swingrefused - G->vr_rvt_n,
				             G->vr_rvt_k);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				G->vr_rv_rollmax = 0.0f;
				bi::localcmd (qstr::vr_mock_hand_turn_main_0_4);
			}
			if ((E (rec)->wi_rv_open && (G->vr_rvt_frames > 100.0f)) || (G->vr_rvt_frames == 140.0f))
			{
				t5 = E (rec)->wi_rv_open && QCPP_SEQ (bi::substring (G->vr_rv_lasthow, 0.0f, 7.0f).id (), qstr::a_flick);
				bi::sprintf (qstr::a_wrist_flick_towards_its_cylinder, E (rec)->wi_rv_open, G->vr_rv_lasthow, G->vr_rv_rollmax);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				G->vr_rvt_shots0 = G->vr_rv_ej_spent;
				G->vr_rvt_dry0 = G->vr_rv_ej_live;
				qc::VR_RVT_Next ();
			}
		}
		else if ((s == 13.0f) && (G->vr_rvt_frames < 300.0f))
		{
			float f13 = G->vr_rvt_frames;
			float dropped13 = ((G->vr_rv_ej_spent + G->vr_rv_ej_live) - G->vr_rvt_shots0) - G->vr_rvt_dry0;
			qc::VR_Revolver_Frame (game::self (), qk::cVR_MainHand);
			glm::vec3 way13 = glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_axis;
			if (f13 == 1.0f)
			{
				// (its roll from the flick undone: just swung out, no flick counts)
				bi::localcmd (qstr::vr_mock_hand_main_0_15);
			}
			else if ((f13 >= 30.0f) && (f13 < 90.0f))
			{
				// (the muzzle up, slowly: 72 deg/s, the hand's place kept)
				bi::localcmd (qstr::vr_mock_hand_turn_main_1);
			}
			else if (f13 == 95.0f)
			{
				// makevectors(VRGetEntHandRot(p, cVR_MainHand));
				bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
				t5 = (dropped13 == 0.0f) && (G->v_forward.z > 0.75f);
				bi::sprintf (qstr::tilting_alone_the_muzzle_up_aim, G->v_forward.z, dropped13);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				bi::localcmd (qstr::vr_mock_hand_main_0_15);
			}
			else
			{
				if ((f13 >= 100.0f) && (f13 < 112.0f))
				{
					if (f13 == 106.0f)
					{
						// (from here on: the drawn hand settled from the pose put back before it)
						G->vr_rv_pushmax = 0.0f;
					}
					// makevectors(VRGetEntHandRot(p, cVR_MainHand));
					bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
					t5 = -0.0261799507f * qc::VRMetersToUnits ();
					glm::vec3 d13 = G->v_forward * t5;
					bi::localcmd (bi::sprintf (qstr::vr_mock_hand_turn_main_10, d13.x, d13.y, d13.z));
				}
				else if (f13 == 113.0f)
				{
					t5 = (dropped13 == 0.0f) && (G->vr_rv_pushmax >= qbi::cvar_hget (G->cvarh_vr_revolver_eject_speed)) &&
					     (G->vr_rv_pushturn > qbi::cvar_hget (G->cvarh_vr_revolver_eject_turn));
					bi::sprintf (qstr::a_flick_of_the_wrist_the, G->vr_rv_pushmax, G->vr_rv_pushturn, dropped13);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					bi::localcmd (qstr::vr_mock_hand_main_0_15);
				}
				else if (f13 == 121.0f)
				{
					G->vr_rv_pushmax = 0.0f;
				}
				else if ((f13 >= 122.0f) && (f13 < 142.0f))
				{
					// (2 m/s across it)
					qc::VR_RVT_HandMove (G->vr_rv_left * 2.0f);
				}
				else if (f13 == 145.0f)
				{
					t5 = dropped13 == 0.0f;
					bi::sprintf (qstr::a_push_of_2_m_s, G->vr_rv_pushmax, dropped13);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					G->vr_rv_pushmax = 0.0f;
				}
				else if ((f13 >= 150.0f) && (f13 < 170.0f))
				{
					// (under vr_revolver_eject_speed)
					qc::VR_RVT_HandMove (way13 * 0.800000012f);
				}
				else if (f13 == 173.0f)
				{
					t5 = (dropped13 == 0.0f) && (G->vr_rv_pushmax > 0.5f);
					bi::sprintf (qstr::a_slow_push_along_it_2f, G->vr_rv_pushmax, dropped13);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					G->vr_rv_pushmax = 0.0f;
				}
				else if ((f13 >= 180.0f) && (f13 < 190.0f))
				{
					// (a shell just gone in)
					int t98 = qc::VR_Revolver_Hand (Ent (p), qk::cVR_MainHand).ofs ();
					QSETF (t98, fld::rvh_loaded_at, 780949, G->time);
					qc::VR_RVT_HandMove (way13 * 1.60000002f);
				}
				else if (f13 == 192.0f)
				{
					// VR_Test_Check(dropped13 == 0 && vr_rv_pushmax > 1.4, sprintf("a push along it just after a shell went in: %.2f m/s, %g shells out (want 0)", vr_rv_pushmax, drop
					t5 = (dropped13 == 0.0f) && (G->vr_rv_pushmax > 1.39999998f);
					bi::sprintf (qstr::a_push_along_it_just_after, G->vr_rv_pushmax, dropped13);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				}
				else if (f13 >= 225.0f)
				{
					if ((dropped13 > 0.0f) || (f13 >= 260.0f))
					{
						float sp = G->vr_rv_ej_spent - G->vr_rvt_shots0;
						float lv = G->vr_rv_ej_live - G->vr_rvt_dry0;
						t16 = lv == 2.0f;
						t5 = (sp == 2.0f) && t16;
						if (QI (t5))
						{
							t16 = QCPP_SEQ (qc::VR_Revolver_Desc (Ent (rec)), qstr::dash_dash_dash_dash_dash_dash);
						}
						t5 = t5 && t16;
						if (QI (t5))
						{
							float t99 = qc::VR_RVT_LiveRounds ();
							t16 = t99 == (G->vr_rvt_live0 + 2.0f);
						}
						t5 = (t5 && t16) && QCPP_SEQ (bi::substring (G->vr_rv_lasthow, 0.0f, 6.0f).id (), qstr::a_push);
						t16 = qc::VR_RVT_LiveRounds ();
						float t100 = qc::VR_RVT_LiveRounds ();
						float t17 = t100 - G->vr_rvt_live0;
						I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
						bi::sprintf (qstr::s_g_spent_and_g_live, G->vr_rv_lasthow, sp, lv, t16, t17, F (OFS_RETURN));
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						float t101 = qc::VR_RVT_BlueRounds ();
						t5 = (t101 - G->vr_rvt_blue0) == 2.0f;
						float t102 = qc::VR_RVT_BlueRounds ();
						t16 = t102 - G->vr_rvt_blue0;
						F (OFS_RETURN) = qc::VR_RVT_LiveRounds ();
						bi::sprintf (qstr::its_live_shells_out_are_blue, t16, F (OFS_RETURN) - G->vr_rvt_live0);
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						t5 = 1.60000002f * qc::VRMetersToUnits ();
						float want13 = t5 * qbi::cvar_hget (G->cvarh_vr_revolver_eject_impulse);
						float along13 = qdot (G->vr_rv_ej_vel, way13);
						t5 = qbi::fabs (along13 - want13) < (want13 * 0.25f);
						if (QI (t5))
						{
							t16 = qbi::vlen (G->vr_rv_ej_vel) * 0.899999976f;
							t16 = along13 > t16;
						}
						t5 = t5 && t16;
						t16 = qbi::vlen (G->vr_rv_ej_vel);
						F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_eject_impulse);
						bi::sprintf (qstr::the_live_shells_go_the_hand, along13, t16, want13, F (OFS_RETURN));
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						bi::localcmd (qstr::vr_mock_hand_main_0_15);
						// (on: the other reload modes)
						G->vr_rvt_frames = 300.0f;
						G->vr_rvt_shots0 = G->vr_rv_ej_spent;
						G->vr_rvt_dry0 = G->vr_rv_ej_live;
					}
					else
					{
						int t104 = qc::VR_Revolver_Hand (Ent (p), qk::cVR_MainHand).ofs ();
						QSETF (t104, fld::rvh_held_at, 781065, G->time);
						qc::VR_RVT_HandMove (way13 * 1.60000002f);
					}
				}
			}
		}
		else if ((s == 13.0f) && (G->vr_rvt_frames >= 300.0f))
		{
			float f13b = G->vr_rvt_frames - 300.0f;
			float m13 = f13b < 40.0f ? 1.0f : 2.0f;
			float g13 = qc::mod (f13b, 40.0f);
			if (f13b >= 80.0f)
			{
				bi::cvar_set (qstr::vr_reload_mode_revolver, qstr::n3);
				qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, 0.0f);
				QSETF (rec, fld::wi_rv, 781094, 0.0f);
				QSETF (rec, fld::wi_rv_open, 781096, 1.0f);
				bi::localcmd (qstr::vr_mock_hand_main_0_15);
				qc::VR_RVT_Next ();
			}
			else if (g13 == 1.0f)
			{
				bi::cvar_set (qstr::vr_reload_mode_revolver, Str (QI (bi::ftos (m13).bits ())));
				qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, 3.0f);
			}
			else if ((g13 >= 10.0f) && (g13 < 22.0f))
			{
				qc::VR_Revolver_Frame (game::self (), qk::cVR_MainHand);
				qc::VR_RVT_HandMove ((glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_axis) * 1.60000002f);
			}
			else if (g13 == 25.0f)
			{
				t16 = G->vr_rvt_shots0 + G->vr_rvt_dry0;
				t5 = (((G->vr_rv_ej_spent + G->vr_rv_ej_live) == t16) &&
				      (qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand) == 3.0f)) &&
				     !E (rec)->wi_rv_open;
				// sprintf("reload mode %g: a push along it: clip %g (want 3), out %g, chambers %s, %g shells out (want 0)", m13, VRGetEntWeaponClip(p, cVR_MainHand), rec.wi_rv_op
				t16 = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
				I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
				bi::sprintf (qstr::reload_mode_g_a_push_along,
				             m13,
				             t16,
				             E (rec)->wi_rv_open,
				             F (OFS_RETURN),
				             ((G->vr_rv_ej_spent + G->vr_rv_ej_live) - G->vr_rvt_shots0) - G->vr_rvt_dry0);
				qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
				bi::localcmd (qstr::vr_mock_hand_main_0_15);
			}
		}
		else if ((s == 14.0f) && (G->vr_rvt_frames == 2.0f))
		{
			G->vr_rvt_saw1 = 0.0f;
			qc::VR_RVT_Flicks ();
			G->vr_rvt_g = qc::VR_RVT_Monster (256.0f, 0.0f, 0.0f);
			G->vr_rvt_n = 0.0f;
			qc::VR_RVT_Next ();
		}
		else
		{
			t5 = (s == 15.0f) || (s == 16.0f);
			t16 = s == 17.0f;
			if (t5 || t16)
			{
				int g_ = G->vr_rvt_g.ofs ();
				// (a body's health is its corpse's)
				float alive = ((E (g_)->health > 0.0f) && (E (g_)->deadflag == qk::DEAD_NO)) && !E (g_)->vr_decap_died;
				if (G->vr_rvt_frames == 1.0f)
				{
					bi::dprint (
					    bi::sprintf (qstr::rvtest_s_health_g_holding_s,
					                 E (g_)->classname.bits (),
					                 E (g_)->health,
					                 E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : qstr::nothing.id ()));
					G->vr_rvt_k = G->vr_decap_pops;
				}
				t16 = G->vr_rvt_n < 8.0f;
				if (((alive && E (g_)->takedamage) && t16) && qc::mod (G->vr_rvt_frames, 6.0f) == 2.0f)
				{
					// (aware of you: no sneak attack's x vr_stealth_sneak, vr_stealth.qc)
					QSETI (g_, fld::enemy, 781220, p);
					// (it stands as it is: no flinch bowing its head into a body shot's way)
					QSETI (g_, fld::th_pain, 781222, game::Fn (fnum::SUB_NullPain));
					QSETF (g_, fld::nextthink, 781224, 0.0f);
					// (the ogre's chest)
					qc::VR_RVT_SlugAt (Ent (g_), s == 15.0f ? -1.0f : (s == 16.0f ? 6.0f : 16.0f));
					G->vr_rvt_n = G->vr_rvt_n + 1.0f;
					int ternary_77560 = G->vr_rv_lasthit.ofs () == g_
					                        ? qstr::it.id ()
					                        : (G->vr_rv_lasthit ? E (G->vr_rv_lasthit)->classname.id ()
					                                            : qstr::nothing.id ());
					bi::dprint (bi::sprintf (qstr::rvtest_slug_g_into_s_1f,
					                         G->vr_rvt_n,
					                         E (g_)->classname.bits (),
					                         G->vr_rv_lastdmg,
					                         G->vr_rv_lastpart,
					                         ternary_77560,
					                         E (g_)->health,
					                         E (g_)->deadflag));
				}
				if ((!alive) && !G->vr_rvt_saw1)
				{
					// (dead: its head's pop shown as its ragdoll is made, a few frames on)
					G->vr_rvt_saw1 = G->vr_rvt_frames;
				}
				if ((!alive && (G->vr_rvt_frames >= (G->vr_rvt_saw1 + 30.0f))) ||
				    (G->vr_rvt_n >= 8.0f && qc::mod (G->vr_rvt_frames, 6.0f) == 5.0f))
				{
					G->vr_rvt_saw1 = 0.0f;
					if (s == 15.0f)
					{
						t5 = (!alive) && (G->vr_rvt_n == 1.0f) && (G->vr_rv_lastpart == 1.0f) &&
						     ((G->vr_decap_pops > G->vr_rvt_k) || E (g_)->vr_headless);
						bi::sprintf (qstr::a_grunt_s_head_dead_to,
						             G->vr_rvt_n,
						             G->vr_rv_lastdmg,
						             G->vr_rv_lastpart,
						             G->vr_decap_pops - G->vr_rvt_k,
						             E (g_)->vr_headless);
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						G->vr_rvt_g = qc::VR_RVT_Monster (256.0f, 35.0f, 0.0f);
					}
					else if (s == 16.0f)
					{
						// (a grunt's 30 health: T_DamageDeal takes ceil(damage), so one slug of more than 29 kills it: a roll of
						// 29.68 took 30, ROUND26 "blfix1206")
						t5 = !alive &&
						     (G->vr_rvt_n == 2.0f || ((G->vr_rvt_n == 1.0f) && (qbi::ceil (G->vr_rv_lastdmg) >= 30.0f))) &&
						     (G->vr_rv_lastpart == 0.0f);
						bi::sprintf (qstr::a_grunt_s_body_dead_to, G->vr_rvt_n, G->vr_rv_lastdmg);
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						// (a big body: vr_revolver_heavy_mult)
						G->vr_rvt_g = qc::VR_RVT_Monster (300.0f, -35.0f, 1.0f);
					}
					else
					{
						t5 = !alive && ((G->vr_rvt_n == 4.0f) || (G->vr_rvt_n == 5.0f)) && (G->vr_rv_lastpart != 1.0f);
						F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_heavy_mult);
						bi::sprintf (qstr::an_ogre_s_body_g_full, E (g_)->max_health, G->vr_rvt_n, G->vr_rv_lastdmg, F (OFS_RETURN));
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						float L_ = qk::VR_DECAP_PLAYER_LENGTH;
						float c4 = qc::VR_Decap_PopChance (qk::QVR_DECAP_REVOLVER, 4.0f * L_, 1.0f);
						float c8 = qc::VR_Decap_PopChance (qk::QVR_DECAP_REVOLVER, 8.0f * L_, 1.0f);
						float c11 = qc::VR_Decap_PopChance (qk::QVR_DECAP_REVOLVER, 11.0f * L_, 1.0f);
						float sg8 = qc::VR_Decap_PopChance (qk::QVR_DECAP_SHOTGUN, 8.0f * L_, 1.0f);
						float ssg8 = qc::VR_Decap_PopChance (qk::QVR_DECAP_SSG, 8.0f * L_, 1.0f);
						t5 = (c4 >= 1.0f) && (c8 >= 0.850000024f) && (c11 >= 0.400000006f) && (c8 > ssg8) && (c8 > sg8);
						bi::sprintf (qstr::its_head_pop_chance_2f_at, c4, c8, c11, sg8, ssg8);
						qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
						G->vr_rvt_g = qc::VR_NPT_Grunt (300.0f, WID_REVOLVER, 0.0f);
					}
					G->vr_rvt_n = 0.0f;
					qc::VR_RVT_Next ();
				}
			}
			else if (s == 18.0f)
			{
				int a = G->vr_rvt_g.ofs ();
				if (G->vr_rvt_frames == 2.0f)
				{
					G->self = Ent (a);
					QSETI (a, fld::enemy, 781419, p);
					float t0 = E (a)->vr_ag_prop ? E (E (a)->vr_ag_prop)->vr_ag_total_shots : 0.0f;
					if (E (a)->vr_ag_prop)
					{
						t16 = QF (QCPP_ADDRESS (E (E (a)->vr_ag_prop)->weaponinst, fld::wi_clip, 781432));
						QCPP_STOREP (QI (t16), I (635));
						qc::VR_AG_ShootProp (E (a)->vr_ag_prop);
					}
					G->self = Ent (p);
					// VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop.weapon == WID_REVOLVER && a.vr_ag_prop.vr_ag_total_shots == t0 + 1 &&
					t5 = E (a)->vr_ag_prop.bits ();
					if (QI (t5))
					{
						t16 = E (E (a)->vr_ag_prop)->weapon == 31.0f;
					}
					t5 = t5 && t16 && (E (E (a)->vr_ag_prop)->vr_ag_total_shots == (t0 + 1.0f)) &&
					     (E (E (E (a)->vr_ag_prop)->weaponinst)->wi_clip == 5.0f);
					int ternary_77571 = E (a)->vr_ag_prop ? E (E (a)->vr_ag_prop)->netname.id () : qstr::none.id ();
					bi::sprintf (qstr::an_armed_grunt_s_revolver_s,
					             ternary_77571,
					             E (a)->vr_ag_prop ? E (E (a)->vr_ag_prop)->vr_ag_total_shots - t0 : 0.0f,
					             E (a)->vr_ag_prop ? E (E (E (a)->vr_ag_prop)->weaponinst)->wi_clip : -1.0f);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					qc::VR_AGT_Remove (Ent (a));
					qc::VR_RVT_Next ();
				}
			}
			else if (s == 19.0f)
			{
				if (G->vr_rvt_frames == 2.0f)
				{
					G->vr_rvt_n = E (p)->vr_pouch_kind;
					qc::VR_WeaponUtil_EntAddWeapon (Ent (p), WID_SHOTGUN);
					qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_SHOTGUN, 0.0f, 0.0f);
					qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
				}
				if (G->vr_rvt_frames == 4.0f)
				{
					qc::VR_Reload_Take (qk::cVR_OffHand);
					int rs = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					t5 = (((G->vr_rvt_n == 9.0f) && (E (p)->vr_pouch_kind == 1.0f)) && QF (rs)) && E (rs)->skin == 0.0f;
					bi::sprintf (qstr::the_pouch_s_shells_kind_g, G->vr_rvt_n, E (p)->vr_pouch_kind, rs ? E (rs)->skin : -1.0f);
					qc::VR_Test_Check (t5, Str (QI (F (OFS_RETURN))));
					if (rs)
					{
						qc::VR_Hand_Release (Ent (p), qk::cVR_OffHand, qstr::test);
						QSETI (rs, fld::carry_player, 781538, G->world);
						bi::remove (Ent (rs));
					}
					G->self = Ent (os);
					qc::VR_RVT_End ();
					QCPP_LEAVE ();
					return;
				}
			}
		}
	}
	G->self = Ent (os);
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
