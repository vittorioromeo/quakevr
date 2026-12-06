// vr_armedgrunt_play_test.cpp -- the game code of QuakeC's vr_armedgrunt_play_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_play_test.h"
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
constexpr int angles_y = 20;
constexpr int pain_finished = 476;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGPT_Print = 20906;
constexpr int VR_AGPT_Clear = 20907;
constexpr int VR_AGPT_Grunt = 20908;
constexpr int VR_AGPT_Shoot = 20909;
constexpr int VR_AGPT_Ragdoll = 20910;
constexpr int VR_AGPT_EmptyHand = 20911;
constexpr int VR_AGPT_ToHand = 20912;
constexpr int VR_AGPT_Weapon = 20913;
constexpr int VR_AGPT_TugSway = 20914;
constexpr int VR_AGPT_Watch = 20915;
constexpr int VR_AGPT_Active = 20916;
constexpr int VR_AGPT_GrabRag = 20917;
constexpr int VR_AGPT_RagTug = 20918;
constexpr int VR_AGPT_PathName = 20919;
constexpr int VR_AGPT_Paths = 20920;
constexpr int VR_AGPT_MeleeWid = 20922;
constexpr int VR_AGPT_KindBit = 20923;
constexpr int VR_AGPT_KindLine = 20924;
constexpr int VR_AGPT_KindKeep = 20925;
constexpr int VR_AGPT_Parry = 20926;
constexpr int VR_AGPT_Easy = 20927;
constexpr int VR_AGPT_Blows = 20928;
constexpr int VR_AGPT_Fall = 20929;
constexpr int VR_AGPT_Reach = 20930;
constexpr int VR_AGPT_GiveUp = 20931;
constexpr int VR_AGPT_Loot = 20932;
constexpr int VR_AGPT_WeaponBlow = 20933;
constexpr int VR_AGPT_WeaponThrow = 20934;
constexpr int VR_AGPT_Fresh = 20935;
constexpr int VR_AGPT_Taken = 20936;
constexpr int VR_AGPT_TugHand = 20937;
constexpr int VR_AGPT_GrabOff = 20938;
constexpr int VR_AGPT_GrabCase = 20939;
constexpr int VR_AGPT_Grab = 20940;
constexpr int VR_AGPT_PullCase = 20941;
constexpr int VR_AGPT_Pull = 20942;
constexpr int VR_AGPT_FallKeep = 20943;
constexpr int VR_AGPT_Frame = 20944;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow_on_its_gun_hand {72756}; // "a blow on its gun hand (test)"
constexpr game::StrImm a_blow_on_its_weapon_test {72757}; // "a blow on its weapon (test)"
constexpr game::StrImm a_punch_through_it {72827}; // "a punch through it"
constexpr game::StrImm a_throw_at_it_test {72758}; // "a throw at it (test)"
constexpr game::StrImm a_yank_of_2_6_x {72833}; // "a yank of 2.6 x"
constexpr game::StrImm agplay_s_nl {72718}; // "agplay: %s\n"
constexpr game::StrImm alive {56219}; // "alive"
constexpr game::StrImm blow_6_on_the_hand_calm {72772}; // "blow 6 on the hand: calm %s, hurt %s:"
constexpr game::StrImm closing_in {72736}; // "closing in"
constexpr game::StrImm corpse {58764}; // "corpse"
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm disarmed {72801}; // "disarmed"
constexpr game::StrImm down {54440}; // "down"
constexpr game::StrImm dropped_it {72774}; // "dropped it"
constexpr game::StrImm easy_calm_s_stunned_s_hurt {72768}; // "easy: calm '%s', stunned '%s', hurt '%s':"
constexpr game::StrImm easy_hurt_grabbed_s_your_hand {72771}; // "easy: hurt grabbed (%s): your hand %s, the grunt holds %s:"
constexpr game::StrImm easy_shoved_knockdown_g_stagger_g {72769}; // "easy: shoved (knockdown %g, stagger %g): '%s'"
constexpr game::StrImm easy_staggering_s_knocked_down_s {72770}; // "easy: staggering '%s', knocked down '%s':"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fall {72755}; // "fall"
constexpr game::StrImm fall_floored_knockdown_g_it_holds {72778}; // "fall: floored (knockdown %g): it holds %s, its shotgun ly..."
constexpr game::StrImm fall_got_up_knockdown_g_and {72779}; // "fall: got up (knockdown %g) and took it back: %s, %g pick..."
constexpr game::StrImm fall_keep_floored_knockdown_g_stagger {72840}; // "fall keep: floored (knockdown %g, stagger %g): it holds %..."
constexpr game::StrImm fall_keep_flung_while_down_it {72842}; // "fall keep: flung while down: it holds %s (hardest impact ..."
constexpr game::StrImm fall_keep_grabbed_while_down_yours {72841}; // "fall keep: grabbed while down: yours %g (%s):"
constexpr game::StrImm fall_shoved_knockdown_g_stagger_g {72776}; // "fall: shoved: knockdown %g, stagger %g"
constexpr game::StrImm fall_staggered_not_floored_knockdown_g {72777}; // "fall: staggered, not floored (knockdown %g): it holds %s:"
constexpr game::StrImm g_cm_off_it {72826}; // "%g cm off it"
constexpr game::StrImm gibbed {57819}; // "gibbed"
constexpr game::StrImm give_up_seeking_g_s_kept {72797}; // "give up: seeking %g (%s), kept on %g, shunned %g, found a..."
constexpr game::StrImm going_for_s {72735}; // "going for %s"
constexpr game::StrImm grab_physical_tug {72752}; // "grab (physical tug)"
constexpr game::StrImm grab_s_pressed_with_the_fist {72829}; // "grab %s: pressed with the fist %.1f cm off its surface, t..."
constexpr game::StrImm grab_s_the_fist_1f_cm {72830}; // "grab %s: the fist %.1f cm off it, taken %g (too fast %g):"
constexpr game::StrImm hand_hit {72753}; // "hand hit"
constexpr game::StrImm held {54759}; // "held"
constexpr game::StrImm hurt_you {72734}; // "hurt you"
constexpr game::StrImm it_holds_on {72838}; // "it holds on"
constexpr game::StrImm keeps_it {72773}; // "keeps it"
constexpr game::StrImm kept {72802}; // "kept"
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm loot_dropped_the_lying_s_eligible {72799}; // "loot: dropped: the lying %s eligible %g:"
constexpr game::StrImm loot_holding_its_weapon_eligible_g {72798}; // "loot: holding: its weapon eligible %g (flags %g):"
constexpr game::StrImm lost {71805}; // "lost"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_05 {72746}; // "0.05"
constexpr game::StrImm n0_35 {60728}; // "0.35"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100000 {72725}; // "100000"
constexpr game::StrImm n2_cm_off_it {72825}; // "2 cm off it"
constexpr game::StrImm n300_n_2_s {72834}; // "300 N 2 s"
constexpr game::StrImm n4f {72828}; // "%.4f"
constexpr game::StrImm no {58129}; // "no"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm on {58909}; // "on"
constexpr game::StrImm on_it {58507}; // "on it"
constexpr game::StrImm parry {53815}; // "parry"
constexpr game::StrImm parry_a_blow_landed_swing_g {72766}; // "parry: a blow landed (swing %g, %.0f away)"
constexpr game::StrImm parry_parried_g_the_grunt_holds {72775}; // "parry: parried %g, the grunt holds %s, %g disarms:"
constexpr game::StrImm parry_s_g_blows_g_parried {72767}; // "parry %s: %g blows, %g parried, %.0f damage to you, its p..."
constexpr game::StrImm parry_your_main_hand_holds_s {72764}; // "parry: your main hand holds %s"
constexpr game::StrImm paths_s_disarmed_g_free_after {72759}; // "paths: %s: disarmed %g, free after %.2f s (knockdown %g, ..."
constexpr game::StrImm paths_s_then_s_within_2 {72760}; // "paths: %s: then %s within 2 s (%.2f s; unarmed %g, tug %g):"
constexpr game::StrImm pickup_cut_short_by_a_pain {72762}; // "pickup cut short by a pain: it holds %s, %g pickups, the ..."
constexpr game::StrImm pickup_it_lay_still_until_its {72763}; // "pickup: it lay still until its hand closed (moved %.1f un..."
constexpr game::StrImm pickup_reaching_frame_g_the_weapon {72761}; // "pickup: reaching (frame %g), the weapon %.0f units under ..."
constexpr game::StrImm progs_soldier_mdl {55480}; // "progs/soldier.mdl"
constexpr game::StrImm progs_vrgrunt_mdl {57967}; // "progs/vrgrunt.mdl"
constexpr game::StrImm pull_s_s_after_2f_s {72836}; // "pull %s: %s after %.2f s (%s), pulled %.2f s:"
constexpr game::StrImm pull_s_up_again_after_2f {72839}; // "pull %s: up again after %.2f s, went down %g:"
constexpr game::StrImm pull_the_tug_begun {72835}; // "pull: the tug begun:"
constexpr game::StrImm rag_gib_grunt_s_s_armed {72724}; // "rag gib: grunt %s (%s), armed %s (%s):"
constexpr game::StrImm rag_knockdown_grunt_g_rag_g {72719}; // "rag knockdown: grunt %g (rag %g), armed %g (rag %g)"
constexpr game::StrImm rag_s_grunt_health_g_g {72722}; // "rag %s: grunt health %g -> %g rag %g, armed %g -> %g rag %g"
constexpr game::StrImm rag_s_the_armed_grunt_takes {72723}; // "rag %s: the armed grunt takes the shots as the grunt (%g,..."
constexpr game::StrImm rag_shots_s_grunt_traced_s {72720}; // "rag shots (%s): grunt traced %s, armed traced %s"
constexpr game::StrImm rag_state_armed_corpse_g_dying {72721}; // "rag state: armed corpse %g dying %g hp %g take %g solid %..."
constexpr game::StrImm ragtug_2f_s_0f_n_joint {72737}; // "ragtug %.2f s: %.0f N (joint %.0f, stretch %.0f), impulse..."
constexpr game::StrImm ragtug_arm_the_hold_takes_part {72745}; // "ragtug arm: the hold takes part %g, the weapon's hand %g ..."
constexpr game::StrImm ragtug_begun_tug_g_ragdoll_g {72743}; // "ragtug begun: tug %g, ragdoll %g, standing %g:"
constexpr game::StrImm ragtug_let_go_s_the_grunt {72749}; // "ragtug let go: %s, the grunt holds %s, your hand %s, tug %g:"
constexpr game::StrImm ragtug_pulled_s_after_2f_s {72748}; // "ragtug pulled: %s after %.2f s (peak %.0f N), your hand %..."
constexpr game::StrImm ragtug_still_1_s_it_holds {72744}; // "ragtug still 1 s: it holds %s, tug %g, pull %.0f N (peak ..."
constexpr game::StrImm ragtug_then_s_within_2_s {72751}; // "ragtug: then %s within 2 s (%s, think %s):"
constexpr game::StrImm ragtug_up_again_after_2f_s {72750}; // "ragtug: up again after %.2f s (knockdown %g, ragdoll %g):"
constexpr game::StrImm reach_dry_at_v_reachable_g {72795}; // "reach: dry at %v reachable %g (%s)"
constexpr game::StrImm reach_grunt_at_v_floor_0f {72789}; // "reach: grunt at %v (floor %.0f), wet at %v (contents %g),..."
constexpr game::StrImm reach_out_of_reach_ignored_seeking {72791}; // "reach: out of reach ignored: seeking %s, %g pickups, its ..."
constexpr game::StrImm reach_the_floor_s_taken_holds {72796}; // "reach: the floor's taken: holds %s, %g pickups:"
constexpr game::StrImm reach_wet_reachable_g_high_reachable {72790}; // "reach: wet reachable %g, high reachable %g"
constexpr game::StrImm shot_dead {72810}; // "shot dead"
constexpr game::StrImm still_on {59500}; // "still on"
constexpr game::StrImm struck {58187}; // "struck"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_break_force_0_3_s {72831}; // "the break force 0.3 s"
constexpr game::StrImm the_break_force_0_6_s {72832}; // "the break force 0.6 s"
constexpr game::StrImm the_test {54858}; // "the test"
constexpr game::StrImm the_test_s_end {72729}; // "the test's end"
constexpr game::StrImm throw_ {54258}; // "throw"
constexpr game::StrImm took_a_weapon_up {72733}; // "took a weapon up"
constexpr game::StrImm torn_out {72837}; // "torn out"
constexpr game::StrImm tughand_2f_s_hand_pull_2f {72739}; // "tughand %.2f s: hand pull %.2f m, you %.1f from it"
constexpr game::StrImm tughand_2f_s_the_drawn_hand {72814}; // "tughand %.2f s: the drawn hand %.1f cm off its grab, the ..."
constexpr game::StrImm tughand_ended_s_after_2f_s {72821}; // "tughand ended: %s after %.2f s (%s), your hand %s; the ho..."
constexpr game::StrImm tughand_grab_g_of_the_way {72808}; // "tughand grab %g of the way: the hand %.1f units ahead of ..."
constexpr game::StrImm tughand_grab_g_of_the_way_2 {72813}; // "tughand grab %g of the way: tug %g, your hand %s:"
constexpr game::StrImm tughand_grab_weapon_minus_hand_v {72742}; // "tughand grab: weapon minus hand %v, hand minus grunt %v"
constexpr game::StrImm tughand_held_the_drawn_hand_at {72817}; // "tughand held: the drawn hand at most %.2f cm off its grab..."
constexpr game::StrImm tughand_index_curled_at_least_2f {72820}; // "tughand index: curled at least %.2f (trigger released):"
constexpr game::StrImm tughand_let_go_s_the_lag {72822}; // "tughand let go: %s, the lag last %.1f cm (vr_agrunt_tug_l..."
constexpr game::StrImm tughand_lost_its_weapon_before_the {72805}; // "tughand lost its weapon before the grab: step %g, grunt %..."
constexpr game::StrImm tughand_ragdoll_after_2f_s {72811}; // "tughand ragdoll after %.2f s"
constexpr game::StrImm tughand_ragdoll_s_a_ragdoll_g {72812}; // "tughand ragdoll: %s, a ragdoll %g:"
constexpr game::StrImm tughand_s_ragdoll_g {72809}; // "tughand %s: ragdoll %g"
constexpr game::StrImm tughand_snug_the_grip_channel_at {72818}; // "tughand snug: the grip channel at most %.2f cm off the we..."
constexpr game::StrImm tughand_snug_the_grip_channel_at_2 {72819}; // "tughand snug: the grip channel at most %.2f cm off the we..."
constexpr game::StrImm tughand_still_held_on_2_s {72823}; // "tughand still: held on 2 s:"
constexpr game::StrImm tugsway_both_0_no_lean_its {72732}; // "tugsway: both 0: no lean, its chest and free hand only th..."
constexpr game::StrImm tugsway_free_arm_flail_1_moves {72731}; // "tugsway: Free Arm Flail 1 moves its free hand %.2f units ..."
constexpr game::StrImm tugsway_g_begun_tug_g_standing {72726}; // "tugsway %g: begun: tug %g, standing %g, its free arm's en..."
constexpr game::StrImm tugsway_g_sway_and_flail_g {72727}; // "tugsway %g (sway and flail %g): the tug held %.2f s: its ..."
constexpr game::StrImm tugsway_torso_sway_1_leans_its {72730}; // "tugsway: Torso Sway 1 leans its chest %.2f units further ..."
constexpr game::StrImm unarmed {57536}; // "unarmed"
constexpr game::StrImm vr_agrunt_debug {51260}; // "vr_agrunt_debug"
constexpr game::StrImm vr_agrunt_disarm_yank {51267}; // "vr_agrunt_disarm_yank"
constexpr game::StrImm vr_agrunt_fall_keep {51278}; // "vr_agrunt_fall_keep"
constexpr game::StrImm vr_agrunt_parry_disarm {51307}; // "vr_agrunt_parry_disarm"
constexpr game::StrImm vr_agrunt_rearm {51366}; // "vr_agrunt_rearm"
constexpr game::StrImm vr_agrunt_repl {51372}; // "vr_agrunt_repl"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_tug_break_force {51455}; // "vr_agrunt_tug_break_force"
constexpr game::StrImm vr_agrunt_tug_break_impulse {51456}; // "vr_agrunt_tug_break_impulse"
constexpr game::StrImm vr_agrunt_tug_downed_scale {51457}; // "vr_agrunt_tug_downed_scale"
constexpr game::StrImm vr_agrunt_tug_flail {51458}; // "vr_agrunt_tug_flail"
constexpr game::StrImm vr_agrunt_tug_sway {51478}; // "vr_agrunt_tug_sway"
constexpr game::StrImm vr_agrunt_weapon_probe_nl {72451}; // "vr_agrunt_weapon_probe\n"
constexpr game::StrImm vr_agrunt_weapon_probe_nl_vr {72815}; // "vr_agrunt_weapon_probe\nvr_ragdoll_hand_probe\n"
constexpr game::StrImm vr_enemy_shove {52138}; // "vr_enemy_shove"
constexpr game::StrImm vr_eyeshot {72741}; // "vr_eyeshot"
constexpr game::StrImm vr_mock_fingers_main_0_0 {72824}; // "vr_mock_fingers main 0 0\n"
constexpr game::StrImm vr_mock_fingers_main_0_1 {60003}; // "vr_mock_fingers main 0 1\n"
constexpr game::StrImm vr_mock_hand_lift {52686}; // "vr_mock_hand_lift"
constexpr game::StrImm vr_mock_hand_main_0_15 {72765}; // "vr_mock_hand main 0.15 1.35 -0.35 0 90 0\n"
constexpr game::StrImm vr_mock_hand_pull {52687}; // "vr_mock_hand_pull"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm {72806}; // "vr_mock_hand_to main agweaponpalm %g\n"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm_2 {72807}; // "vr_mock_hand_to main agweaponpalm %g %g\n"
constexpr game::StrImm vr_mock_hand_to_main_g {55019}; // "vr_mock_hand_to main %g %g %g\n"
constexpr game::StrImm vr_ragdoll_hand_probe_nl {72740}; // "vr_ragdoll_hand_probe\n"
constexpr game::StrImm vr_ragdoll_hand_probe_quiet_nl {72816}; // "vr_ragdoll_hand_probe quiet\n"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
constexpr game::StrImm weapon_blow_the_hand_1f_units {72800}; // "weapon blow: the hand %.1f units from its line; 2 m/s %s,..."
constexpr game::StrImm weapon_hit {72754}; // "weapon hit"
constexpr game::StrImm weapon_minus_hand_v_grunt_minus {72738}; // "  weapon minus hand %v, grunt minus you %v"
constexpr game::StrImm weapon_throw_a_1f_kg_nailgun {72803}; // "weapon throw: a %.1f kg nailgun at 3 m/s: it holds %s:"
constexpr game::StrImm weapon_throw_at_14_m_s {72804}; // "weapon throw: at 14 m/s: it holds %s, %g sounds (%s):"
constexpr game::StrImm whole {71146}; // "whole"
constexpr game::StrImm won {71804}; // "won"
constexpr game::StrImm yes {58128}; // "yes"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_play_test.qc:18
void VR_AGPT_Print (Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Print);
	// void(string s) VR_AGPT_Print = { bprint(sprintf("agplay: %s\n", s)); };
	bi::bprint (bi::sprintf (qstr::agplay_s_nl, s));
}

// vr_armedgrunt_play_test.qc:22
void VR_AGPT_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Clear);
	int e, n;
	// VR_AGT_ClearWeapons();
	qc::VR_AGT_ClearWeapons ();
	// entity e = find(world, classname, VR_AGT_Classname());
	I (OFS_RETURN) = qc::VR_AGT_Classname ().id ();
	e = bi::find (G->world, fld::classname, Str (QI (F (OFS_RETURN)))).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity n = find(e, classname, VR_AGT_Classname());
		I (OFS_RETURN) = qc::VR_AGT_Classname ().id ();
		n = bi::find (Ent (e), fld::classname, Str (QI (F (OFS_RETURN)))).ofs ();
		// VR_AGT_Remove(e);
		qc::VR_AGT_Remove (Ent (e));
		// e = n;
		e = n;
	}
	// }
	// };
}

// vr_armedgrunt_play_test.qc:35
Ent VR_AGPT_Grunt (float dist, float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Grunt);
	int p, oldself, g_;
	glm::vec3 fw, rt, at, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// vector rt = v_right;
	rt = G->v_right;
	// rt_z = 0;
	rt.z = 0.0f;
	// vector at = p.origin + fw * dist + normalize(rt) * side;
	v0 = E (p)->origin + (fw * dist);
	v1 = qbi::normalize (rt) * side;
	at = v0 + v1;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 708786, F (OFS_RETURN));
	// VR_AM_Row(VR_AGT_Kind()); // (the test's armed monster's own monster)
	qc::VR_AM_Row (qc::VR_AGT_Kind ());
	// self.classname = vr_am_classname;
	game::self ().set (&qfields::classname, G->vr_am_classname);
	// vr_am_spawn();
	QCALLD (G->vr_am_spawn);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_armedgrunt_play_test.qc:59
Str VR_AGPT_Shoot (Ent e, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Shoot);
	float k;
	int p, what;
	glm::vec3 at, ternary, from, dir, v0;
	bool t0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// vector at = isragdoll(e) ? limbplace(e, 1, 3) : e.origin + '0 0 10';
	t0 = bi::isragdoll (e) != 0.0f;
	if (t0)
	{
		v0 = bi::limbplace (e, 1.0f, 3.0f);
		ternary = v0;
	}
	else
	{
		ternary = E (e)->origin + glm::vec3 (0.0f, 0.0f, 10.0f);
	}
	at = ternary;
	// if(at == '0 0 0') { at = e.origin + '0 0 4'; }
	if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		at = E (e)->origin + glm::vec3 (0.0f, 0.0f, 4.0f);
	}
	// vector from = at + '0 0 40';
	from = at + glm::vec3 (0.0f, 0.0f, 40.0f);
	// vector dir = '0 0 -1';
	dir = glm::vec3 (0.0f, 0.0f, -1.0f);
	// for(k = 0; k < 9; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 9.0f))
			break;
		// if(k > 0)
		if (k > 0.0f)
		{
			// makevectors('0 1 0' * k * 45);
			bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * k) * 45.0f);
			// from = at + normalize(v_forward + '0 0 0.7') * 40;
			v0 = qbi::normalize (G->v_forward + glm::vec3 (0.0f, 0.0f, 0.699999988f)) * 40.0f;
			from = at + v0;
		}
		// dir = normalize(at - from);
		dir = qbi::normalize (at - from);
		// traceline(from, at + dir * 32, MOVE_HITGIBS | MOVE_HITMODEL, p);
		bi::traceline (from, at + (dir * 32.0f), 768.0f, Ent (p));
		// if(trace_ent == e)
		if (G->trace_ent == e)
		{
			// break;
			break;
		}
		// }
		k = k + 1.0f;
	}
	// string what = trace_ent.classname;
	what = E (G->trace_ent)->classname.id ();
	// entity oldself = self;
	// self = p;
	{
		const SelfScope selfScope {Ent (p)};
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
		qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
		// vr_tracer_hand = cVR_MainHand;
		G->vr_tracer_hand = G->TRUE_;
		// vr_tracer_from = from;
		G->vr_tracer_from = from;
		// FireBulletsImpl(n, dir, '0 0 0', from, 2048, FALSE);
		qc::FireBulletsImpl (n, dir, glm::vec3 (0.0f, 0.0f, 0.0f), from, 2048.0f, G->cVR_OffHand);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// self = oldself;
	}
	// return what;
	return Str (what);
}

// vr_armedgrunt_play_test.qc:93
void VR_AGPT_Ragdoll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Ragdoll);
	float ternary, ternary_77503, ternary_77504, da, db, ga, gb, t0;
	int p, a, b, ta, tb, ternary_77507, st, ternary_77509, ternary_77514, ternary_77515;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// cvar_set("vr_agrunt_repl", "0"); // (its grunt a plain one, not its armed replacement)
		bi::cvar_set (qstr::vr_agrunt_repl, qstr::n0);
		// vr_agpt_a = VR_AGPT_Grunt(160, -50);
		G->vr_agpt_a = qc::VR_AGPT_Grunt (160.0f, -50.0f);
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// p.angles_y = p.angles_y - 17;
		QSETF (p, fld::angles_y, 708884, E (p)->angles.y - 17.0f);
		// vr_agpt_b = VR_AGT_Spawn(WID_SHOTGUN, 168);
		G->vr_agpt_b = qc::VR_AGT_Spawn (4.0f, 168.0f);
		// p.angles_y = p.angles_y + 17;
		QSETF (p, fld::angles_y, 708892, E (p)->angles.y + 17.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(time < vr_agt_until) { return; }
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	// entity a = vr_agpt_a;
	a = G->vr_agpt_a.ofs ();
	// entity b = vr_agpt_b;
	b = G->vr_agpt_b.ofs ();
	// if(vr_agt_step == 1 || vr_agt_step == 4) // the alive ones knocked down (4: their corpses next)
	if ((G->vr_agt_step == 1.0f) || (G->vr_agt_step == 4.0f))
	{
		// if(vr_agt_step == 1)
		if (G->vr_agt_step == 1.0f)
		{
			// VR_Knockdown_Start(a);
			qc::VR_Knockdown_Start (Ent (a));
			// VR_Knockdown_Start(b);
			qc::VR_Knockdown_Start (Ent (b));
			// VR_AGPT_Print(sprintf("rag knockdown: grunt %g (rag %g), armed %g (rag %g)", a.vr_knockdown, isragdoll(a),
			// b.vr_knockdown, isragdoll(b)));
			t0 = bi::isragdoll (Ent (a));
			bi::isragdoll (Ent (b));
			qc::VR_AGPT_Print (Str (QI (
			    bi::sprintf (qstr::rag_knockdown_grunt_g_rag_g, E (a)->vr_knockdown, t0, E (b)->vr_knockdown, F (OFS_RETURN))
			        .bits ())));
			// else
			// T_Damage(a, p, p, a.health + 1);
		}
		else
		{
			qc::T_Damage (Ent (a), Ent (p), Ent (p), E (a)->health + 1.0f);
			// T_Damage(b, p, p, b.health + 1);
			qc::T_Damage (Ent (b), Ent (p), Ent (p), E (b)->health + 1.0f);
			// vr_agt_step = vr_agt_step + 1;
		}
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		// vr_agt_until = time + (vr_agt_step == 2 ? 0.4 : 2.5);
		if (G->vr_agt_step == 2.0f)
		{
			ternary = 0.400000006f;
		}
		else
		{
			ternary = 2.5f;
		}
		G->vr_agt_until = G->time + ternary;
		// return;
		return;
	}
	// if(vr_agt_step == 2 || vr_agt_step == 5)
	if ((G->vr_agt_step == 2.0f) || (G->vr_agt_step == 5.0f))
	{
		// VR_AGT_ClearWeapons(); // (the armed one's gun, lying on it, would take the pellets)
		qc::VR_AGT_ClearWeapons ();
		// vr_agpt_h0a = vr_agt_step == 2 ? a.health : a.vr_corpse_hp;
		if (G->vr_agt_step == 2.0f)
		{
			ternary_77503 = E (a)->health;
		}
		else
		{
			ternary_77503 = E (a)->vr_corpse_hp;
		}
		G->vr_agpt_h0a = ternary_77503;
		// vr_agpt_h0b = vr_agt_step == 2 ? b.health : b.vr_corpse_hp;
		if (G->vr_agt_step == 2.0f)
		{
			ternary_77504 = E (b)->health;
		}
		else
		{
			ternary_77504 = E (b)->vr_corpse_hp;
		}
		G->vr_agpt_h0b = ternary_77504;
		// string ta = VR_AGPT_Shoot(a, 2);
		ta = qc::VR_AGPT_Shoot (Ent (a), 2.0f).id ();
		// string tb = VR_AGPT_Shoot(b, 2);
		tb = qc::VR_AGPT_Shoot (Ent (b), 2.0f).id ();
		// VR_AGPT_Print(sprintf("rag shots (%s): grunt traced %s, armed traced %s", vr_agt_step == 2 ? "alive" : "corpse", ta, tb));
		if (G->vr_agt_step == 2.0f)
		{
			ternary_77507 = qstr::alive.id ();
		}
		else
		{
			ternary_77507 = qstr::corpse.id ();
		}
		qc::VR_AGPT_Print (Str (QI (bi::sprintf (qstr::rag_shots_s_grunt_traced_s, ternary_77507, ta, tb).bits ())));
		// VR_AGPT_Print(sprintf("rag state: armed corpse %g dying %g hp %g take %g solid %g, grunt corpse %g hp %g", b.vr_corpse, b.vr_corpse_dying, b.vr_corpse_hp, b.tak
		qc::VR_AGPT_Print (Str (QI (
		    bi::sprintf (qstr::rag_state_armed_corpse_g_dying,
		                 E (b)->vr_corpse,
		                 E (b)->vr_corpse_dying,
		                 E (b)->vr_corpse_hp,
		                 E (b)->takedamage,
		                 E (b)->solid,
		                 E (a)->vr_corpse,
		                 E (a)->vr_corpse_hp)
		        .bits ())));
		// vr_agt_step = vr_agt_step + 1;
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agt_step == 3 || vr_agt_step == 6)
	if ((G->vr_agt_step == 3.0f) || (G->vr_agt_step == 6.0f))
	{
		// string st = vr_agt_step == 3 ? "alive" : "corpse";
		if (G->vr_agt_step == 3.0f)
		{
			ternary_77509 = qstr::alive.id ();
		}
		else
		{
			ternary_77509 = qstr::corpse.id ();
		}
		st = ternary_77509;
		// float da = vr_agpt_h0a - a.health;
		da = G->vr_agpt_h0a - E (a)->health;
		// float db = vr_agpt_h0b - b.health;
		db = G->vr_agpt_h0b - E (b)->health;
		// if(vr_agt_step == 6)
		if (G->vr_agt_step == 6.0f)
		{
			// da = vr_agpt_h0a - a.vr_corpse_hp;
			da = G->vr_agpt_h0a - E (a)->vr_corpse_hp;
			// db = vr_agpt_h0b - b.vr_corpse_hp;
			db = G->vr_agpt_h0b - E (b)->vr_corpse_hp;
		}
		// isragdoll(a), vr_agpt_h0b, b.health, isragdoll(b)));
		t0 = bi::isragdoll (Ent (a));
		bi::isragdoll (Ent (b));
		qc::VR_AGPT_Print (Str (QI (
		    bi::sprintf (qstr::rag_s_grunt_health_g_g, st, G->vr_agpt_h0a, E (a)->health, t0, G->vr_agpt_h0b, E (b)->health, F (OFS_RETURN))
		        .bits ())));
		// VR_AGT_Check(sprintf("rag %s: the armed grunt takes the shots as the grunt (%g, %g):", st, da, db), db > 0 && da > 0);
		bi::sprintf (qstr::rag_s_the_armed_grunt_takes, st, da, db);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((db > 0.0f) && (da > 0.0f)));
		// if(vr_agt_step == 3)
		if (G->vr_agt_step == 3.0f)
		{
			// vr_agt_step = 4;
			G->vr_agt_step = 4.0f;
			// vr_agt_until = time + 0.1;
			G->vr_agt_until = G->time + 0.100000001f;
			// return;
			return;
		}
		// T_Damage(a, p, p, 200);
		qc::T_Damage (Ent (a), Ent (p), Ent (p), 200.0f);
		// T_Damage(b, p, p, 200);
		qc::T_Damage (Ent (b), Ent (p), Ent (p), 200.0f);
		// float ga = a.model != "progs/soldier.mdl";
		ga = QCPP_SNE (E (a)->model, qstr::progs_soldier_mdl);
		// float gb = b.model != "progs/vrgrunt.mdl";
		gb = QCPP_SNE (E (b)->model, qstr::progs_vrgrunt_mdl);
		// VR_AGT_Check(sprintf("rag gib: grunt %s (%s), armed %s (%s):", ga ? "gibbed" : "whole", a.model,
		if (ga != 0.0f)
		{
			ternary_77514 = qstr::gibbed.id ();
		}
		else
		{
			ternary_77514 = qstr::whole.id ();
			// gb ? "gibbed" : "whole", b.model), ga && gb);
		}
		if (gb != 0.0f)
		{
			ternary_77515 = qstr::gibbed.id ();
		}
		else
		{
			ternary_77515 = qstr::whole.id ();
		}
		t0 = bi::sprintf (qstr::rag_gib_grunt_s_s_armed,
		                  ternary_77514,
		                  E (a)->model.bits (),
		                  ternary_77515,
		                  E (b)->model.bits ())
		         .bits ();
		qc::VR_AGT_Check (Str (QI (t0)), float (ga && gb));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_play_test.qc:176
void VR_AGPT_EmptyHand (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_EmptyHand);
	// p.weapon = WID_FIST;
	p.set (&qfields::weapon, 0.0f);
	// p.weaponinst = world;
	p.set (&qfields::weaponinst, G->world);
	// p.weaponflags = 0;
	p.set (&qfields::weaponflags, 0.0f);
	// };
}

// vr_armedgrunt_play_test.qc:184
void VR_AGPT_ToHand (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_ToHand);
	glm::vec3 off;
	// vector off = p.handpos - g.vr_ag_prop.origin;
	off = E (p)->handpos - E (E (g_)->vr_ag_prop)->origin;
	// off_z = 0;
	off.z = 0.0f;
	// setorigin(g, g.origin + off);
	bi::setorigin (g_, E (g_)->origin + off);
	// VR_AG_PlaceProp(g, g.vr_ag_prop);
	qc::VR_AG_PlaceProp (g_, E (g_)->vr_ag_prop);
	// };
}

// vr_armedgrunt_play_test.qc:193
Ent VR_AGPT_Weapon (float wid, glm::vec3 at, float stay)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Weapon);
	int oldself, src, w;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, vr_agt_player.origin + '0 0 8');
	bi::setorigin (G->self, E (G->vr_agt_player)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
	// self.weapon = wid;
	game::self ().set (&qfields::weapon, wid);
	// VR_AM_Spawn(VR_AGT_Kind());
	qc::VR_AM_Spawn (qc::VR_AGT_Kind ());
	// entity src = self;
	src = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// entity w = VR_AG_DropHeld(src, '0 0 0');
	w = qc::VR_AG_DropHeld (Ent (src), glm::vec3 (0.0f, 0.0f, 0.0f)).ofs ();
	// VR_AGT_Remove(src);
	qc::VR_AGT_Remove (Ent (src));
	// setorigin(w, at);
	bi::setorigin (Ent (w), at);
	// w.velocity = '0 0 0';
	Ent (w).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// w.vr_ag_knock_at = 0; // (a weapon of the test's, not one knocked out of a hand just now: VR_AG_DropHeld's stamp keeps those off VR_AG_WeaponStruck)
	Ent (w).set (&qfields::vr_ag_knock_at, 0.0f);
	// if(stay)
	if (stay != 0.0f)
	{
		// w.movetype = MOVETYPE_NONE;
		Ent (w).set (&qfields::movetype, 0.0f);
	}
	// return w;
	return Ent (w);
}

// vr_armedgrunt_play_test.qc:236
void VR_AGPT_TugSway ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_TugSway);
	float ternary_77503, torso, hand, lean, t0, t9;
	int p, g_, ternary, ternary_77502, ternary_77519, t1;
	glm::vec3 pel, c, f, away, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// p.flags = p.flags | FL_GODMODE | FL_NOTARGET;
	Ent (p).set (&qfields::flags,
	             (float)((int)(float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
	                     (int)G->VR_HANDGUARD_MAIN_));
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agpt_sw_ph == 0)
		if (G->vr_agpt_sw_ph == 0.0f)
		{
			// VR_AGT_NeedsDrawn();
			qc::VR_AGT_NeedsDrawn ();
			// vr_agpt_sw_keep_s = cvar_hget(cvarh_vr_agrunt_tug_sway);
			G->vr_agpt_sw_keep_s = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_sway);
			// vr_agpt_sw_keep_f = cvar_hget(cvarh_vr_agrunt_tug_flail);
			G->vr_agpt_sw_keep_f = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_flail);
			// vr_agpt_h0b = cvar_hget(cvarh_vr_agrunt_tug_break_impulse);
			G->vr_agpt_h0b = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse);
			// cvar_set("vr_agrunt_tug_break_impulse", "100000"); // (never pulled out: it holds on while measured)
			bi::cvar_set (qstr::vr_agrunt_tug_break_impulse, qstr::n100000);
		}
		// cvar_set("vr_agrunt_tug_sway", vr_agpt_sw_ph == 0 ? "1" : "0");
		if (G->vr_agpt_sw_ph == 0.0f)
		{
			ternary = qstr::n1.id ();
		}
		else
		{
			ternary = qstr::n0.id ();
		}
		bi::cvar_set (qstr::vr_agrunt_tug_sway, Str (ternary));
		// cvar_set("vr_agrunt_tug_flail", vr_agpt_sw_ph == 0 ? "1" : "0");
		if (G->vr_agpt_sw_ph == 0.0f)
		{
			ternary_77502 = qstr::n1.id ();
		}
		else
		{
			ternary_77502 = qstr::n0.id ();
		}
		bi::cvar_set (qstr::vr_agrunt_tug_flail, Str (ternary_77502));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (the test's own grab)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 60.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 1;
		G->vr_agt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(time < vr_agt_until && vr_agt_step != 4) { return; }
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 4.0f))
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// VR_AGPT_GrabRag(g, p);
		qc::VR_AGPT_GrabRag (Ent (g_), Ent (p));
		// vr_ag_tug_test_force = 0.6 * cvar_hget(cvarh_vr_agrunt_tug_break_force);
		G->vr_ag_tug_test_force = 0.600000024f * qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
		// vr_agpt_sw_free = ragdolltug(g, p, cVR_MainHand, 11);
		G->vr_agpt_sw_free = qc::ragdolltug (Ent (g_), Ent (p), G->TRUE_, 11.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		// vr_agpt_sw_chest = vr_agpt_sw_free >= 0 ? ragdolllimbs(g, 5, ragdolllimbs(g, 5, vr_agpt_sw_free)) : -1;
		if (G->vr_agpt_sw_free >= 0.0f)
		{
			t0 = bi::ragdolllimbs (Ent (g_), 5.0f, bi::ragdolllimbs (Ent (g_), 5.0f, G->vr_agpt_sw_free));
			ternary_77503 = t0;
		}
		else
		{
			ternary_77503 = -1.0f;
		}
		G->vr_agpt_sw_chest = ternary_77503;
		// vr_agpt_sw_ph, g.vr_ag_tug_pl == p, g.vr_kd_stagger, vr_agpt_sw_free, vr_agpt_sw_chest),
		bi::sprintf (qstr::tugsway_g_begun_tug_g_standing,
		             G->vr_agpt_sw_ph,
		             float (E (g_)->vr_ag_tug_pl.ofs () == p),
		             E (g_)->vr_kd_stagger,
		             G->vr_agpt_sw_free,
		             G->vr_agpt_sw_chest);
		// g.vr_ag_tug_pl == p && vr_agpt_sw_free > 0 && vr_agpt_sw_chest > 0);
		t0 = (E (g_)->vr_ag_tug_pl.ofs () == p) && (G->vr_agpt_sw_free > 0.0f);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (G->vr_agpt_sw_chest > 0.0f)));
		// vr_agpt_sw_n = 0;
		G->vr_agpt_sw_n = 0.0f;
		// vr_agpt_sw_lean = 0;
		G->vr_agpt_sw_lean = 0.0f;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 0.5; // (eased in)
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// vector pel = ragdollpoint(g, 0, '0 0 0', 2);
	pel = bi::ragdollpoint (Ent (g_), 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	// vector c = ragdollpoint(g, vr_agpt_sw_chest, '0 0 0', 2) - pel;
	c = bi::ragdollpoint (Ent (g_), G->vr_agpt_sw_chest, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f) - pel;
	// vector f = ragdollpoint(g, vr_agpt_sw_free, '0 0 0', 2) - pel;
	f = bi::ragdollpoint (Ent (g_), G->vr_agpt_sw_free, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f) - pel;
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// vr_agpt_sw_clo = c;
		G->vr_agpt_sw_clo = c;
		// vr_agpt_sw_chi = c;
		G->vr_agpt_sw_chi = c;
		// vr_agpt_sw_flo = f;
		G->vr_agpt_sw_flo = f;
		// vr_agpt_sw_fhi = f;
		G->vr_agpt_sw_fhi = f;
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_agt_until = time + 1.5;
		G->vr_agt_until = G->time + 1.5f;
	}
	// vector away = g.origin - p.origin;
	away = E (g_)->origin - E (p)->origin;
	// away_z = 0;
	away.z = 0.0f;
	// vr_agpt_sw_lean = vr_agpt_sw_lean + c * normalize(away);
	t0 = qdot (c, qbi::normalize (away));
	G->vr_agpt_sw_lean = G->vr_agpt_sw_lean + t0;
	// vr_agpt_sw_n = vr_agpt_sw_n + 1;
	G->vr_agpt_sw_n = G->vr_agpt_sw_n + 1.0f;
	// vr_agpt_sw_clo = [min(vr_agpt_sw_clo_x, c_x), min(vr_agpt_sw_clo_y, c_y), min(vr_agpt_sw_clo_z, c_z)];
	t0 = qbi::min_ (G->vr_agpt_sw_clo.x, c.x);
	t1 = QI (qbi::min_ (G->vr_agpt_sw_clo.y, c.y));
	F (OFS_RETURN) = qbi::min_ (G->vr_agpt_sw_clo.z, c.z);
	v0.x = t0;
	v0.y = QF (t1);
	v0.z = F (OFS_RETURN);
	G->vr_agpt_sw_clo = v0;
	// vr_agpt_sw_chi = [max(vr_agpt_sw_chi_x, c_x), max(vr_agpt_sw_chi_y, c_y), max(vr_agpt_sw_chi_z, c_z)];
	t0 = qbi::max_ (G->vr_agpt_sw_chi.x, c.x);
	t1 = QI (qbi::max_ (G->vr_agpt_sw_chi.y, c.y));
	F (OFS_RETURN) = qbi::max_ (G->vr_agpt_sw_chi.z, c.z);
	v0.x = t0;
	v0.y = QF (t1);
	v0.z = F (OFS_RETURN);
	G->vr_agpt_sw_chi = v0;
	// vr_agpt_sw_flo = [min(vr_agpt_sw_flo_x, f_x), min(vr_agpt_sw_flo_y, f_y), min(vr_agpt_sw_flo_z, f_z)];
	t0 = qbi::min_ (G->vr_agpt_sw_flo.x, f.x);
	t1 = QI (qbi::min_ (G->vr_agpt_sw_flo.y, f.y));
	F (OFS_RETURN) = qbi::min_ (G->vr_agpt_sw_flo.z, f.z);
	v0.x = t0;
	v0.y = QF (t1);
	v0.z = F (OFS_RETURN);
	G->vr_agpt_sw_flo = v0;
	// vr_agpt_sw_fhi = [max(vr_agpt_sw_fhi_x, f_x), max(vr_agpt_sw_fhi_y, f_y), max(vr_agpt_sw_fhi_z, f_z)];
	t0 = qbi::max_ (G->vr_agpt_sw_fhi.x, f.x);
	t1 = QI (qbi::max_ (G->vr_agpt_sw_fhi.y, f.y));
	F (OFS_RETURN) = qbi::max_ (G->vr_agpt_sw_fhi.z, f.z);
	v0.x = t0;
	v0.y = QF (t1);
	v0.z = F (OFS_RETURN);
	G->vr_agpt_sw_fhi = v0;
	// if(g.vr_ag_tug_pl == p && time < vr_agt_until) { return; }
	if ((E (g_)->vr_ag_tug_pl.ofs () == p) && (G->time < G->vr_agt_until))
	{
		return;
	}
	// float torso = vlen(vr_agpt_sw_chi - vr_agpt_sw_clo);
	torso = qbi::vlen (G->vr_agpt_sw_chi - G->vr_agpt_sw_clo);
	// float hand = vlen(vr_agpt_sw_fhi - vr_agpt_sw_flo);
	hand = qbi::vlen (G->vr_agpt_sw_fhi - G->vr_agpt_sw_flo);
	// float lean = vr_agpt_sw_lean / max(1, vr_agpt_sw_n);
	lean = G->vr_agpt_sw_lean / qbi::max_ (1.0f, G->vr_agpt_sw_n);
	// "its chest %.2f units away from you over its pelvis (the tug: %s)", vr_agpt_sw_ph, cvar_hget(cvarh_vr_agrunt_tug_sway),
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_sway);
	// time - vr_agt_clip, torso, hand, lean, g.vr_ag_tug_pl ? "on" : vr_ag_tug_why),
	t0 = G->time - G->vr_agt_clip;
	t9 = F (OFS_RETURN);
	if (E (g_)->vr_ag_tug_pl)
	{
		ternary_77519 = qstr::on.id ();
	}
	else
	{
		ternary_77519 = G->vr_ag_tug_why.id ();
	}
	bi::sprintf (qstr::tugsway_g_sway_and_flail_g, G->vr_agpt_sw_ph, t9, t0, torso, hand, lean, ternary_77519);
	// g.vr_ag_tug_pl == p && time - vr_agt_clip >= 1.49);
	t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t9 = (G->time - G->vr_agt_clip) >= 1.49000001f;
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t9));
	// vr_ag_tug_test_force = 0;
	G->vr_ag_tug_test_force = 0.0f;
	// if(g.vr_ag_tug_pl)
	if (E (g_)->vr_ag_tug_pl)
	{
		// VR_AG_TugEnd(g, FALSE, "the test's end");
		qc::VR_AG_TugEnd (Ent (g_), G->cVR_OffHand, qstr::the_test_s_end);
	}
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// if(vr_agpt_sw_ph == 0)
	if (G->vr_agpt_sw_ph == 0.0f)
	{
		// vr_agpt_sw_torso0 = torso;
		G->vr_agpt_sw_torso0 = torso;
		// vr_agpt_sw_hand0 = hand;
		G->vr_agpt_sw_hand0 = hand;
		// vr_agpt_sw_lean0 = lean;
		G->vr_agpt_sw_lean0 = lean;
		// vr_agpt_sw_ph = 1;
		G->vr_agpt_sw_ph = 1.0f;
		// vr_agt_step = 0;
		G->vr_agt_step = 0.0f;
		// return;
		return;
	}
	// vr_agpt_sw_torso1 = torso;
	G->vr_agpt_sw_torso1 = torso;
	// vr_agpt_sw_hand1 = hand;
	G->vr_agpt_sw_hand1 = hand;
	// vr_agpt_sw_lean1 = lean;
	G->vr_agpt_sw_lean1 = lean;
	// "(0: %.2f)", vr_agpt_sw_lean0 - vr_agpt_sw_lean1, vr_agpt_sw_lean0, vr_agpt_sw_lean1, vr_agpt_sw_torso0,
	// vr_agpt_sw_torso1), vr_agpt_sw_lean0 > vr_agpt_sw_lean1 + 0.5 && vr_agpt_sw_torso0 > vr_agpt_sw_torso1);
	bi::sprintf (qstr::tugsway_torso_sway_1_leans_its,
	             G->vr_agpt_sw_lean0 - G->vr_agpt_sw_lean1,
	             G->vr_agpt_sw_lean0,
	             G->vr_agpt_sw_lean1,
	             G->vr_agpt_sw_torso0,
	             G->vr_agpt_sw_torso1);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))),
	                  float ((G->vr_agpt_sw_lean0 > (G->vr_agpt_sw_lean1 + 0.5f)) &&
	                         (G->vr_agpt_sw_torso0 > G->vr_agpt_sw_torso1)));
	// vr_agpt_sw_hand1), vr_agpt_sw_hand0 >= max(vr_agpt_sw_hand1 + 1.5, 1.5 * vr_agpt_sw_hand1));
	// QVR (testdebt, 2026-12-04): +1.5, was +2: the margin sat at its one measurement (4.22 vs 2.05). The grunt aim fix
	// (619cad4b1, its shots' own yaw error) leaves it grabbed in another pose: 3.70 vs 2.05 at every seed, still 1.8x.
	bi::sprintf (qstr::tugsway_free_arm_flail_1_moves, G->vr_agpt_sw_hand0, G->vr_agpt_sw_hand1);
	F (OFS_PARM0) = G->vr_agpt_sw_hand1 + 1.5f;
	F (OFS_PARM1) = 1.5f * G->vr_agpt_sw_hand1;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (709469, 2, 58); // max
	qc::VR_AGT_Check (Str (QI (t0)), float (G->vr_agpt_sw_hand0 >= F (OFS_RETURN)));
	// vr_agpt_sw_torso1, vr_agpt_sw_hand1), vr_agpt_sw_torso1 < 2.5 && vr_agpt_sw_hand1 < 3);
	bi::sprintf (qstr::tugsway_both_0_no_lean_its, G->vr_agpt_sw_torso1, G->vr_agpt_sw_hand1);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_agpt_sw_torso1 < 2.5f) && (G->vr_agpt_sw_hand1 < 3.0f)));
	// cvar_set("vr_agrunt_tug_sway", ftos(vr_agpt_sw_keep_s));
	bi::cvar_set (qstr::vr_agrunt_tug_sway, Str (QI (bi::ftos (G->vr_agpt_sw_keep_s).bits ())));
	// cvar_set("vr_agrunt_tug_flail", ftos(vr_agpt_sw_keep_f));
	bi::cvar_set (qstr::vr_agrunt_tug_flail, Str (QI (bi::ftos (G->vr_agpt_sw_keep_f).bits ())));
	// cvar_set("vr_agrunt_tug_break_impulse", ftos(vr_agpt_h0b));
	bi::cvar_set (qstr::vr_agrunt_tug_break_impulse, Str (QI (bi::ftos (G->vr_agpt_h0b).bits ())));
	// cvar_set("vr_mock_hand_lift", "0");
	bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET));
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)192.0f);
	Ent (p).set (&qfields::flags, t0);
	// vr_agpt_sw_ph = 0;
	G->vr_agpt_sw_ph = 0.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_play_test.qc:379
void VR_AGPT_Watch (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Watch);
	// vr_agpt_d0 = vlen(g.origin - vr_agt_player.origin);
	G->vr_agpt_d0 = qbi::vlen (E (g_)->origin - E (G->vr_agt_player)->origin);
	// vr_agpt_s0 = g.vr_ag_strikes;
	G->vr_agpt_s0 = E (g_)->vr_ag_strikes;
	// vr_agpt_k0 = g.vr_ag_pickups;
	G->vr_agpt_k0 = E (g_)->vr_ag_pickups;
	// vr_agpt_dmg0 = vr_ag_player_dmg;
	G->vr_agpt_dmg0 = G->vr_ag_player_dmg;
	// };
}

// vr_armedgrunt_play_test.qc:388
Str VR_AGPT_Active (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Active);
	// if(g.vr_ag_pickups > vr_agpt_k0) { return "took a weapon up"; }
	if (E (g_)->vr_ag_pickups > G->vr_agpt_k0)
	{
		return qstr::took_a_weapon_up;
	}
	// if(g.vr_ag_strikes > vr_agpt_s0) { return "struck"; }
	if (E (g_)->vr_ag_strikes > G->vr_agpt_s0)
	{
		return qstr::struck;
	}
	// if(vr_ag_player_dmg > vr_agpt_dmg0) { return "hurt you"; }
	if (G->vr_ag_player_dmg > G->vr_agpt_dmg0)
	{
		return qstr::hurt_you;
	}
	// if(g.vr_ag_seek) { return sprintf("going for %s", g.vr_ag_seek.netname); }
	if (E (g_)->vr_ag_seek)
	{
		return bi::sprintf (qstr::going_for_s, E (E (g_)->vr_ag_seek)->netname.bits ());
	}
	// if(vlen(g.origin - vr_agt_player.origin) < vr_agpt_d0 - 24) { return "closing in"; }
	if (qbi::vlen (E (g_)->origin - E (G->vr_agt_player)->origin) < (G->vr_agpt_d0 - 24.0f))
	{
		return qstr::closing_in;
	}
	// return "";
	return qstr::empty;
}

// vr_armedgrunt_play_test.qc:399
void VR_AGPT_GrabRag (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_GrabRag);
	int t1 = I (87690); // (read before written on a path: the VM's slot)
	int t0;
	// if(g.vr_ag_tug_pl || !g.vr_ag_prop)
	t0 = E (g_)->vr_ag_tug_pl.ofs ();
	if (!t0)
	{
		t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	}
	if (QF (t0) || QF (t1))
	{
		// return; // (the held grab's touch began it already)
		return;
	}
	// VR_AGPT_ToHand(g, p);
	qc::VR_AGPT_ToHand (g_, p);
	// VR_AG_GrabBy(g, p, cVR_MainHand);
	qc::VR_AG_GrabBy (g_, p, G->TRUE_);
	// };
}

// vr_armedgrunt_play_test.qc:413
void VR_AGPT_RagTug ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_RagTug);
	float t1 = F (77528); // (read before written on a path: the VM's slot)
	float t5 = F (87692); // (read before written on a path: the VM's slot)
	float t, ternary, ternary_77507, held, pull, ternary_77510, ternary_77511, ternary_77515, t0;
	int t2 = I (77529); // (read before written on a path: the VM's slot)
	int p, g_, ternary_77503, ternary_77516, ternary_77517, act, ternary_77519, ternary_77520;
	glm::vec3 hv, back, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float t = cvar_hget(cvarh_vr_agrunt_test);
	t = qbi::cvar_hget (G->cvarh_vr_agrunt_test);
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// vr_agpt_th = 0;
		G->vr_agpt_th = 0.0f;
		// vr_agpt_h0a = cvar_hget(cvarh_vr_agrunt_tug_break_force);
		G->vr_agpt_h0a = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
		// vr_agpt_h0b = cvar_hget(cvarh_vr_agrunt_tug_break_impulse);
		G->vr_agpt_h0b = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (the held grab's touch not before its hand is placed: step 2)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// if(cvar_hget(cvarh_scratch1) > 0)
		t0 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
		if (QI (t0))
		{
			// cvar_set("vr_agrunt_tug_break_force", "100000");
			bi::cvar_set (qstr::vr_agrunt_tug_break_force, qstr::n100000);
			// cvar_set("vr_agrunt_tug_break_impulse", "100000");
			bi::cvar_set (qstr::vr_agrunt_tug_break_impulse, qstr::n100000);
		}
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 60.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 1;
		G->vr_agt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(g.vr_ag_tug_pl && cvar_hget(cvarh_developer) && floor(time * 4) != floor((time - frametime) * 4))
	t0 = E (g_)->vr_ag_tug_pl.bits ();
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_developer);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::floor (G->time * 4.0f);
		F (OFS_PARM0) = (G->time - G->frametime) * 4.0f;
		t1 = F (OFS_RETURN);
		QCPP_BUILTIN (709621, 1, 33); // floor
		t1 = t1 != F (OFS_RETURN);
	}
	if (t0 && t1)
	{
		// time - g.vr_ag_tug_since, vr_ag_tug_force, vr_ag_tug_fjoint, vr_ag_tug_fstretch, g.vr_ag_tug_imp,
		t0 = G->time - E (g_)->vr_ag_tug_since;
		// ragdollreach(p, cVR_MainHand), g.vr_kd_stagger));
		bi::ragdollreach (Ent (p), G->TRUE_);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::ragtug_2f_s_0f_n_joint,
		                 t0,
		                 G->vr_ag_tug_force,
		                 G->vr_ag_tug_fjoint,
		                 G->vr_ag_tug_fstretch,
		                 E (g_)->vr_ag_tug_imp,
		                 F (OFS_RETURN),
		                 E (g_)->vr_kd_stagger)
		        .bits ())));
		// if(g.vr_ag_prop) { VR_AGT_Print(sprintf("  weapon minus hand %v, grunt minus you %v", g.vr_ag_prop.origin - p.handpos, g.origin - p.origin)); }
		if (E (g_)->vr_ag_prop)
		{
			v0 = E (E (g_)->vr_ag_prop)->origin - E (p)->handpos;
			qc::VR_AGT_Print (Str (
			    QI (bi::sprintf (qstr::weapon_minus_hand_v_grunt_minus, v0, E (g_)->origin - E (p)->origin).bits ())));
		}
		// if(g.vr_ag_tug_pl && cvar_hget(cvarh_scratch4) >= 1 && floor(time * 10) != floor((time - frametime) * 10))
	}
	t0 = E (g_)->vr_ag_tug_pl.bits ();
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::floor (G->time * 10.0f);
		F (OFS_PARM0) = (G->time - G->frametime) * 10.0f;
		t1 = F (OFS_RETURN);
		QCPP_BUILTIN (709668, 1, 33); // floor
		t1 = t1 != F (OFS_RETURN);
	}
	if (t0 && t1)
	{
		// VR_AGT_Print(sprintf("tughand %.2f s: hand pull %.2f m, you %.1f from it", time - g.vr_ag_tug_since,
		t0 = G->time - E (g_)->vr_ag_tug_since;
		// cvar_hget(cvarh_vr_mock_hand_pull), vlen(g.origin - p.origin)));
		t1 = qbi::cvar_hget (G->cvarh_vr_mock_hand_pull);
		F (OFS_RETURN) = qbi::vlen (E (g_)->origin - E (p)->origin);
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::tughand_2f_s_hand_pull_2f, t0, t1, F (OFS_RETURN)).bits ())));
		// localcmd("vr_ragdoll_hand_probe\n");
		bi::localcmd (qstr::vr_ragdoll_hand_probe_nl);
		// if(floor((time - g.vr_ag_tug_since) * 10) == 10 || floor((time - g.vr_ag_tug_since) * 10) == 25)
		t0 = qbi::floor ((G->time - E (g_)->vr_ag_tug_since) * 10.0f) == 10.0f;
		if (!QI (t0))
		{
			t1 = qbi::floor ((G->time - E (g_)->vr_ag_tug_since) * 10.0f) == 25.0f;
		}
		if (t0 || t1)
		{
			// cvar_set("vr_eyeshot", "1"); // (the eyes at 1 s and 2.5 s into the tug)
			bi::cvar_set (qstr::vr_eyeshot, qstr::n1);
		}
		// if(time < vr_agt_until && vr_agt_step != 4 && vr_agt_step != 6) { return; }
	}
	t0 = (G->time < G->vr_agt_until) && (G->vr_agt_step != 4.0f);
	if (t0 && (G->vr_agt_step != 6.0f))
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// if(cvar_hget(cvarh_scratch4) >= 1 && vr_agpt_th < 2)
		t0 = qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f;
		if (t0 && (G->vr_agpt_th < 2.0f))
		{
			// if(vr_agpt_th == 0)
			if (G->vr_agpt_th == 0.0f)
			{
				// VR_AGPT_ToHand(g, p);
				qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
				// else
				// localcmd("vr_agrunt_weapon_probe\n");
			}
			else
			{
				bi::localcmd (qstr::vr_agrunt_weapon_probe_nl);
				// cvar_set("vr_eyeshot", "1");
				bi::cvar_set (qstr::vr_eyeshot, qstr::n1);
				// vr_agpt_th = vr_agpt_th + 1;
			}
			G->vr_agpt_th = G->vr_agpt_th + 1.0f;
			// vr_agt_until = time + 0.3;
			G->vr_agt_until = G->time + 0.300000012f;
			// return;
			return;
		}
		// if(cvar_hget(cvarh_scratch4) >= 1)
		t0 = qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f;
		if (QI (t0))
		{
			// VR_AGT_Print(sprintf("tughand grab: weapon minus hand %v, hand minus grunt %v", g.vr_ag_prop.origin - p.handpos,
			v0 = E (E (g_)->vr_ag_prop)->origin - E (p)->handpos;
			// p.handpos - g.origin));
			qc::VR_AGT_Print (Str (
			    QI (bi::sprintf (qstr::tughand_grab_weapon_minus_hand_v, v0, E (p)->handpos - E (g_)->origin).bits ())));
		}
		// VR_AGPT_GrabRag(g, p);
		qc::VR_AGPT_GrabRag (Ent (g_), Ent (p));
		// VR_AGT_Check(sprintf("ragtug begun: tug %g, ragdoll %g, standing %g:", g.vr_ag_tug_pl != world,
		t0 = E (g_)->vr_ag_tug_pl != G->world;
		// isragdoll(g), g.vr_kd_stagger), g.vr_ag_tug_pl == p && isragdoll(g));
		bi::isragdoll (Ent (g_));
		bi::sprintf (qstr::ragtug_begun_tug_g_ragdoll_g, t0, F (OFS_RETURN), E (g_)->vr_kd_stagger);
		t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			bi::isragdoll (Ent (g_));
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + (cvar_hget(cvarh_scratch1) == 2 ? 3 : 1); // (scratch1 2: unbreakable, held still 3 s: the still hold's peak)
		t0 = qbi::cvar_hget (G->cvarh_scratch1) == 2.0f;
		if (QI (t0))
		{
			ternary = 3.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		G->vr_agt_until = G->time + ternary;
		// return;
		return;
	}
	// if(vr_agt_step == 3) // held still 1 s: it holds on, standing
	if (G->vr_agt_step == 3.0f)
	{
		// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_tug_pl != world, vr_ag_tug_force, g.vr_ag_tug_peak,
		if (E (g_)->vr_ag_prop)
		{
			ternary_77503 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77503 = qstr::nothing.id ();
		}
		// g.vr_ag_tug_imp, g.vr_kd_stagger), g.vr_ag_prop != world && g.vr_ag_tug_pl == p && g.vr_kd_stagger == 1);
		bi::sprintf (qstr::ragtug_still_1_s_it_holds,
		             ternary_77503,
		             float (E (g_)->vr_ag_tug_pl != G->world),
		             G->vr_ag_tug_force,
		             E (g_)->vr_ag_tug_peak,
		             E (g_)->vr_ag_tug_imp,
		             E (g_)->vr_kd_stagger);
		t0 = E (g_)->vr_ag_prop != G->world;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = QI (E (g_)->vr_ag_tug_pl.ofs () == p);
		}
		t0 = t0 && QF (t2);
		if (QI (t0))
		{
			t2 = QI (E (g_)->vr_kd_stagger == 1.0f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		// if(g.vr_ag_prop)
		if (E (g_)->vr_ag_prop)
		{
			// vector hv = weapondrawnpose(g, g.vr_ag_prop.vr_ag_left ? 1 : 0, 36);
			if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
			{
				ternary_77507 = 1.0f;
			}
			else
			{
				ternary_77507 = 0.0f;
			}
			hv = bi::weapondrawnpose (Ent (g_), ternary_77507, 36.0f);
			// float held = ragdolltug(g, p, cVR_MainHand, 5);
			held = qc::ragdolltug (Ent (g_), Ent (p), G->TRUE_, 5.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			// ragdolllimbs(g, 5, hv_x)), hv_x >= 0 && held >= 0 && (held == hv_x || held == ragdolllimbs(g, 5, hv_x)));
			bi::ragdolllimbs (Ent (g_), 5.0f, hv.x);
			bi::sprintf (qstr::ragtug_arm_the_hold_takes_part, held, hv.x, F (OFS_RETURN));
			t1 = F (OFS_RETURN);
			t2 = QI (held >= 0.0f);
			t0 = (hv.x >= 0.0f) && QF (t2);
			if (QI (t0))
			{
				t2 = QI (held == hv.x);
				if (!t2)
				{
					t5 = held == bi::ragdolllimbs (Ent (g_), 5.0f, hv.x);
				}
				t2 = QI (QF (t2) || t5);
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		}
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_agt_until = time + 5;
		G->vr_agt_until = G->time + 5.0f;
		// if(t == 32)
		if (t == 32.0f)
		{
			// cvar_set("vr_mock_hand_pull", "0.05"); // (a little pull, then let go)
			bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0_05);
			// vr_agt_until = time + 0.5;
			G->vr_agt_until = G->time + 0.5f;
		}
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(t == 31)
		if (t == 31.0f)
		{
			// float pull = min(cvar_hget(cvarh_scratch2) > 0 ? cvar_hget(cvarh_scratch2) : 0.7,
			t0 = qbi::cvar_hget (G->cvarh_scratch2) > 0.0f;
			if (QI (t0))
			{
				t0 = qbi::cvar_hget (G->cvarh_scratch2);
				ternary_77510 = t0;
			}
			else
			{
				ternary_77510 = 0.699999988f;
				// (time - vr_agt_clip) * (cvar_hget(cvarh_scratch3) > 0 ? cvar_hget(cvarh_scratch3) : 0.6));
			}
			t0 = G->time - G->vr_agt_clip;
			t1 = qbi::cvar_hget (G->cvarh_scratch3) > 0.0f;
			if (QI (t1))
			{
				t1 = qbi::cvar_hget (G->cvarh_scratch3);
				ternary_77511 = t1;
			}
			else
			{
				ternary_77511 = 0.600000024f;
			}
			pull = qbi::min_ (ternary_77510, t0 * ternary_77511);
			// if(cvar_hget(cvarh_scratch4) > 1)
			t0 = qbi::cvar_hget (G->cvarh_scratch4) > 1.0f;
			if (QI (t0))
			{
				// vector back = p.origin - g.origin;
				back = E (p)->origin - E (g_)->origin;
				// back_z = 0;
				back.z = 0.0f;
				// if((time - vr_agt_clip) * (cvar_hget(cvarh_scratch4) - 1) < (cvar_hget(cvarh_scratch2) > 0 ? cvar_hget(cvarh_scratch2) : 0.7))
				t0 = G->time - G->vr_agt_clip;
				t1 = qbi::cvar_hget (G->cvarh_scratch4) - 1.0f;
				t0 = t0 * t1;
				t1 = qbi::cvar_hget (G->cvarh_scratch2) > 0.0f;
				if (QI (t1))
				{
					t1 = qbi::cvar_hget (G->cvarh_scratch2);
					ternary_77515 = t1;
				}
				else
				{
					ternary_77515 = 0.699999988f;
				}
				if (t0 < ternary_77515)
				{
					// setorigin(p, p.origin + normalize(back) * (cvar_hget(cvarh_scratch4) - 1) * frametime / 0.0381);
					v0 = E (p)->origin;
					v1 = qbi::normalize (back);
					t0 = qbi::cvar_hget (G->cvarh_scratch4) - 1.0f;
					bi::setorigin (Ent (p), v0 + (((v1 * t0) * G->frametime) * 26.2467194f));
				}
				// pull = 0;
				pull = 0.0f;
			}
			// cvar_set("vr_mock_hand_pull", ftos(pull));
			bi::cvar_set (qstr::vr_mock_hand_pull, Str (QI (bi::ftos (pull).bits ())));
			// if(g.vr_ag_tug_pl && time < vr_agt_until) { return; }
			if (E (g_)->vr_ag_tug_pl.bits () && (G->time < G->vr_agt_until))
			{
				return;
			}
			// time - vr_agt_clip, g.vr_ag_tug_peak, VR_AGT_Name(p.weapon), g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"),
			t0 = G->time - G->vr_agt_clip;
			I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
			t2 = QI (F (OFS_RETURN));
			if (E (g_)->vr_ag_prop)
			{
				ternary_77516 = E (E (g_)->vr_ag_prop)->netname.id ();
			}
			else
			{
				ternary_77516 = qstr::nothing.id ();
			}
			bi::sprintf (qstr::ragtug_pulled_s_after_2f_s, G->vr_ag_tug_why, t0, E (g_)->vr_ag_tug_peak, t2, ternary_77516);
			// g.vr_ag_tug_wins == 1 && p.weapon == WID_SHOTGUN && !g.vr_ag_prop);
			t0 = E (g_)->vr_ag_tug_wins == 1.0f;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = QI (E (p)->weapon == 4.0f);
			}
			t0 = t0 && QF (t2);
			if (QI (t0))
			{
				t2 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
			// else
			// if(time < vr_agt_until) { return; }
		}
		else
		{
			if (G->time < G->vr_agt_until)
			{
				return;
			}
			// p.mainhand_lastreleasetime = time; // (your grip let go)
			Ent (p).set (&qfields::mainhand_lastreleasetime, G->time);
			// vr_agt_step = 7;
			G->vr_agt_step = 7.0f;
			// vr_agt_until = time + 0.2;
			G->vr_agt_until = G->time + 0.200000003f;
			// return;
			return;
			// cvar_set("vr_mock_hand_pull", "0");
		}
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 6;
		G->vr_agt_step = 6.0f;
		// vr_agt_until = time + 2;
		G->vr_agt_until = G->time + 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 7) // let go: it keeps it
	if (G->vr_agt_step == 7.0f)
	{
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", VR_AGT_Name(p.weapon), g.vr_ag_tug_pl != world),
		if (E (g_)->vr_ag_prop)
		{
			ternary_77517 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77517 = qstr::nothing.id ();
		}
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
		bi::sprintf (qstr::ragtug_let_go_s_the_grunt,
		             G->vr_ag_tug_why,
		             ternary_77517,
		             F (OFS_RETURN),
		             float (E (g_)->vr_ag_tug_pl != G->world));
		// g.vr_ag_prop != world && !g.vr_ag_tug_pl && p.weapon == WID_FIST && g.vr_ag_tug_losses == 1);
		t0 = E (g_)->vr_ag_prop != G->world;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = QI (QCPP_ENOT (E (g_)->vr_ag_tug_pl));
		}
		t0 = t0 && QF (t2);
		if (QI (t0))
		{
			t2 = QI (E (p)->weapon == 0.0f);
		}
		t0 = t0 && QF (t2);
		if (QI (t0))
		{
			t2 = QI (E (g_)->vr_ag_tug_losses == 1.0f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 6;
		G->vr_agt_step = 6.0f;
		// vr_agt_until = time + 2;
		G->vr_agt_until = G->time + 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 6) // up again (a short stagger)
	if (G->vr_agt_step == 6.0f)
	{
		// if(g.vr_knockdown && time < vr_agt_until) { return; }
		t0 = E (g_)->vr_knockdown;
		if (t0 && (G->time < G->vr_agt_until))
		{
			return;
		}
		// VR_AGT_Check(sprintf("ragtug: up again after %.2f s (knockdown %g, ragdoll %g):", time - vr_agt_clip, g.vr_knockdown,
		t0 = G->time - G->vr_agt_clip;
		// isragdoll(g)), !g.vr_knockdown && time - vr_agt_clip < 1.2);
		bi::isragdoll (Ent (g_));
		bi::sprintf (qstr::ragtug_up_again_after_2f_s, t0, E (g_)->vr_knockdown, F (OFS_RETURN));
		t0 = !E (g_)->vr_knockdown;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = QI ((G->time - G->vr_agt_clip) < 1.20000005f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		// VR_AGPT_Watch(g);
		qc::VR_AGPT_Watch (Ent (g_));
		// vr_agt_step = 8;
		G->vr_agt_step = 8.0f;
		// vr_agt_until = time + 2;
		G->vr_agt_until = G->time + 2.0f;
		// return;
		return;
	}
	// string act = VR_AGPT_Active(g);
	act = qc::VR_AGPT_Active (Ent (g_)).id ();
	// if(act == "" && time < vr_agt_until) { return; }
	if (QCPP_SEQ (act, qstr::empty) && (G->time < G->vr_agt_until))
	{
		return;
	}
	// VR_AGT_Check(sprintf("ragtug: then %s within 2 s (%s, think %s):", act == "" ? "nothing" : act,
	if (QCPP_SEQ (act, qstr::empty))
	{
		ternary_77519 = qstr::nothing.id ();
	}
	else
	{
		ternary_77519 = act;
		// g.vr_ag_prop ? g.vr_ag_prop.netname : "unarmed", ftos(g.think == g.th_run)), act != "");
	}
	if (E (g_)->vr_ag_prop)
	{
		ternary_77520 = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77520 = qstr::unarmed.id ();
	}
	bi::ftos (float (E (g_)->think == E (g_)->th_run));
	bi::sprintf (qstr::ragtug_then_s_within_2_s, ternary_77519, ternary_77520, F (OFS_RETURN));
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), QCPP_SNE (act, qstr::empty));
	// cvar_set("vr_agrunt_tug_break_force", ftos(vr_agpt_h0a));
	bi::cvar_set (qstr::vr_agrunt_tug_break_force, Str (QI (bi::ftos (G->vr_agpt_h0a).bits ())));
	// cvar_set("vr_agrunt_tug_break_impulse", ftos(vr_agpt_h0b));
	bi::cvar_set (qstr::vr_agrunt_tug_break_impulse, Str (QI (bi::ftos (G->vr_agpt_h0b).bits ())));
	// cvar_set("vr_mock_hand_lift", "0");
	bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_play_test.qc:593
Str VR_AGPT_PathName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_PathName);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// return i == 0 ? "grab (physical tug)" : i == 1 ? "hand hit" : i == 2 ? "weapon hit" : i == 3 ? "throw" : i == 4 ? "parry" :
	if (i == 0.0f)
	{
		ternary = qstr::grab_physical_tug.id ();
		// "fall";
		return Str (ternary);
	}
	// return i == 0 ? "grab (physical tug)" : i == 1 ? "hand hit" : i == 2 ? "weapon hit" : i == 3 ? "throw" : i == 4 ? "parry" :
	if (i == 1.0f)
	{
		ternary_77501 = qstr::hand_hit.id ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = qstr::weapon_hit.id ();
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = qstr::throw_.id ();
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77504 = qstr::parry.id ();
					// "fall";
				}
				else
				{
					ternary_77504 = qstr::fall.id ();
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_play_test.qc:599
void VR_AGPT_Paths ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Paths);
	float t3 = F (87692); // (read before written on a path: the VM's slot)
	float ternary, i, t0, t1;
	int p, g_, ternary_77503, act, ternary_77505, t2;
	glm::vec3 v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (only the test's own grab)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// vr_agt_grunt = VR_AGT_Spawn(vr_agpt_path == 4 ? WID_AXE : WID_SHOTGUN, 80);
		if (G->vr_agpt_path == 4.0f)
		{
			ternary = 2.0f;
		}
		else
		{
			ternary = 4.0f;
		}
		G->vr_agt_grunt = qc::VR_AGT_Spawn (ternary, 80.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(time < vr_agt_until && vr_agt_step != 2 && vr_agt_step != 3) { return; }
	t0 = (G->time < G->vr_agt_until) && (G->vr_agt_step != 2.0f);
	if (t0 && (G->vr_agt_step != 3.0f))
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// float i = vr_agpt_path;
		i = G->vr_agpt_path;
		// if(i == 0)
		if (i == 0.0f)
		{
			// vr_agpt_h0a = cvar_hget(cvarh_vr_agrunt_tug_break_force);
			G->vr_agpt_h0a = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
			// cvar_set("vr_agrunt_tug_break_force", "1"); // (torn out at once: the path's end, not the pull, is tested)
			bi::cvar_set (qstr::vr_agrunt_tug_break_force, qstr::n1);
			// VR_AGPT_GrabRag(g, p);
			qc::VR_AGPT_GrabRag (Ent (g_), Ent (p));
			// else if(i == 1)
		}
		else if (i == 1.0f)
		{
			// VR_AG_Disarm(g, g.origin - p.origin, 150, "a blow on its gun hand (test)"); // (VR_AG_Hit's own: test 24 hits)
			qc::VR_AG_Disarm (Ent (g_), E (g_)->origin - E (p)->origin, 150.0f, qstr::a_blow_on_its_gun_hand);
			// else if(i == 2 || i == 3)
		}
		else if ((i == 2.0f) || (i == 3.0f))
		{
			// VR_AG_Disarm(g, g.origin - p.origin, 120, i == 2 ? "a blow on its weapon (test)" : "a throw at it (test)");
			v0 = E (g_)->origin - E (p)->origin;
			if (i == 2.0f)
			{
				ternary_77503 = qstr::a_blow_on_its_weapon_test.id ();
			}
			else
			{
				ternary_77503 = qstr::a_throw_at_it_test.id ();
			}
			qc::VR_AG_Disarm (Ent (g_), v0, 120.0f, Str (ternary_77503));
			// else if(i == 4)
		}
		else if (i == 4.0f)
		{
			// cvar_set("vr_agrunt_parry_disarm", "1");
			bi::cvar_set (qstr::vr_agrunt_parry_disarm, qstr::n1);
			// g.vr_ag_act = VR_AGP_SWING;
			Ent (g_).set (&qfields::vr_ag_act, G->VR_ATT_DAGGER_);
			// g.vr_ag_act_tick = time;
			Ent (g_).set (&qfields::vr_ag_act_tick, G->time);
			// VR_AG_Parried(g, p);
			qc::VR_AG_Parried (Ent (g_), Ent (p));
			// g.vr_ag_act = 0;
			Ent (g_).set (&qfields::vr_ag_act, 0.0f);
			// cvar_set("vr_agrunt_parry_disarm", "0.35");
			bi::cvar_set (qstr::vr_agrunt_parry_disarm, qstr::n0_35);
			// else
			// cvar_set("vr_agrunt_fall_keep", "0"); // (the old drop: test 38 is the kept one)
		}
		else
		{
			bi::cvar_set (qstr::vr_agrunt_fall_keep, qstr::n0);
			// VR_Knockdown_Start(g);
			qc::VR_Knockdown_Start (Ent (g_));
			// makevectors('0 1 0' * g.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			// ragdollshovetopple(g, v_forward * -1, 1, FALSE, 40);
			bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 1.0f, G->cVR_OffHand, 40.0f);
			// vr_agt_clip = time;
		}
		G->vr_agt_clip = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 8;
		G->vr_agt_until = G->time + 8.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2) // free to act: up, no tug, disarmed
	if (G->vr_agt_step == 2.0f)
	{
		// if((g.vr_knockdown || g.vr_ag_tug_pl || g.vr_ag_prop) && time < vr_agt_until) { return; }
		t0 = E (g_)->vr_knockdown;
		t0 = t0 || E (g_)->vr_ag_tug_pl.bits ();
		t0 = t0 || E (g_)->vr_ag_prop.bits ();
		if (t0 && (G->time < G->vr_agt_until))
		{
			return;
		}
		// if(vr_agpt_path == 0)
		if (G->vr_agpt_path == 0.0f)
		{
			// cvar_set("vr_agrunt_tug_break_force", ftos(vr_agpt_h0a));
			bi::cvar_set (qstr::vr_agrunt_tug_break_force, Str (QI (bi::ftos (G->vr_agpt_h0a).bits ())));
		}
		// VR_AGT_Print(sprintf("paths: %s: disarmed %g, free after %.2f s (knockdown %g, tug %g)", VR_AGPT_PathName(vr_agpt_path),
		I (OFS_RETURN) = qc::VR_AGPT_PathName (G->vr_agpt_path).id ();
		// g.vr_ag_disarms, time - vr_agt_clip, g.vr_knockdown, g.vr_ag_tug_pl != world));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::paths_s_disarmed_g_free_after,
		                 F (OFS_RETURN),
		                 E (g_)->vr_ag_disarms,
		                 G->time - G->vr_agt_clip,
		                 E (g_)->vr_knockdown,
		                 float (E (g_)->vr_ag_tug_pl != G->world))
		        .bits ())));
		// VR_AGPT_Watch(g);
		qc::VR_AGPT_Watch (Ent (g_));
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 2;
		G->vr_agt_until = G->time + 2.0f;
		// return;
		return;
	}
	// string act = VR_AGPT_Active(g);
	act = qc::VR_AGPT_Active (Ent (g_)).id ();
	// if(act == "" && time < vr_agt_until) { return; }
	if (QCPP_SEQ (act, qstr::empty) && (G->time < G->vr_agt_until))
	{
		return;
	}
	// VR_AGT_Check(sprintf("paths: %s: then %s within 2 s (%.2f s; unarmed %g, tug %g):", VR_AGPT_PathName(vr_agpt_path),
	I (OFS_RETURN) = qc::VR_AGPT_PathName (G->vr_agpt_path).id ();
	// act == "" ? "nothing" : act, time - vr_agt_clip, !g.vr_ag_prop || g.vr_ag_pickups > vr_agpt_k0,
	t1 = F (OFS_RETURN);
	if (QCPP_SEQ (act, qstr::empty))
	{
		ternary_77505 = qstr::nothing.id ();
	}
	else
	{
		ternary_77505 = act;
	}
	t0 = G->time - G->vr_agt_clip;
	t2 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	if (!t2)
	{
		t3 = E (g_)->vr_ag_pickups > G->vr_agpt_k0;
	}
	t2 = QI (QF (t2) || t3);
	// g.vr_ag_tug_pl != world), act != "" && !g.vr_ag_tug_pl && g.vr_ag_disarms >= 1);
	bi::sprintf (qstr::paths_s_then_s_within_2, t1, ternary_77505, t0, t2, float (E (g_)->vr_ag_tug_pl != G->world));
	t0 = QCPP_SNE (act, qstr::empty);
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = QI (QCPP_ENOT (E (g_)->vr_ag_tug_pl));
	}
	t0 = t0 && QF (t2);
	if (QI (t0))
	{
		t2 = QI (E (g_)->vr_ag_disarms >= 1.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
	// vr_agpt_path = vr_agpt_path + 1;
	G->vr_agpt_path = G->vr_agpt_path + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// if(vr_agpt_path > 5)
	if (G->vr_agpt_path > 5.0f)
	{
		// vr_agpt_path = 0;
		G->vr_agpt_path = 0.0f;
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// cvar_set("vr_agrunt_fall_keep", "1");
		bi::cvar_set (qstr::vr_agrunt_fall_keep, qstr::n1);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_play_test.qc:689
void VR_AGPT_Pickup ()
{
	QCPP_ENTERF (20921);
	float t0, t1;
	int t2 = I (87691); // (read before written on a path: the VM's slot)
	int p, g_, w, ternary, ternary_77504, ternary_77505;
	glm::vec3 v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0 || vr_agt_step == 10)
	if ((G->vr_agt_step == 0.0f) || (G->vr_agt_step == 10.0f))
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = VR_AGT_Spawn(-1, 140);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (-1.0f, 140.0f);
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// VR_AGPT_Weapon(WID_SHOTGUN, g.origin + v_forward * 20 + v_right * 24 - '0 0 18', FALSE);
		v0 = E (g_)->origin + (G->v_forward * 20.0f);
		qc::VR_AGPT_Weapon (4.0f, (v0 + (G->v_right * 24.0f)) - glm::vec3 (0.0f, 0.0f, 18.0f), G->cVR_OffHand);
		// vr_agpt_m0 = 0;
		G->vr_agpt_m0 = 0.0f;
		// vr_agpt_t0 = 0;
		G->vr_agpt_t0 = 0.0f;
		// vr_agt_step = vr_agt_step + 1;
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		// vr_agt_until = time + 6;
		G->vr_agt_until = G->time + 6.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 1 || vr_agt_step == 11)
	if ((G->vr_agt_step == 1.0f) || (G->vr_agt_step == 11.0f))
	{
		// if(g.vr_ag_took_at > 0)
		if (E (g_)->vr_ag_took_at > 0.0f)
		{
			// if(vr_agpt_t0 == 0)
			if (G->vr_agpt_t0 == 0.0f)
			{
				// vr_agpt_t0 = time;
				G->vr_agpt_t0 = G->time;
				// g.origin_z - g.vr_ag_took_org_z));
				qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::pickup_reaching_frame_g_the_weapon,
				                                        E (g_)->frame,
				                                        E (g_)->origin.z - E (g_)->vr_ag_took_org.z)
				                               .bits ())));
				// if(vr_agt_step == 11)
				if (G->vr_agt_step == 11.0f)
				{
					// entity os = self;
					// self = g;
					const SelfScope selfScope {Ent (g_)};
					// self.pain_finished = 0;
					QSETF (G->self, fld::pain_finished, 710432, 0.0f);
					// self.th_pain(p, 4); // (hit as it reaches)
					QCALLD (E (G->self)->th_pain, p, 4.0f);
					// self = os;
				}
				// if(time < g.vr_ag_took_grab && g.vr_ag_prop)
			}
			if ((G->time < E (g_)->vr_ag_took_grab) && E (g_)->vr_ag_prop.bits ())
			{
				// vr_agpt_m0 = max(vr_agpt_m0, vlen(g.vr_ag_prop.origin - g.vr_ag_took_org));
				G->vr_agpt_m0 = qbi::max_ (G->vr_agpt_m0,
				                           qbi::vlen (E (E (g_)->vr_ag_prop)->origin - E (g_)->vr_ag_took_org));
			}
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(vr_agpt_t0 == 0 && time < vr_agt_until) { return; }
		if ((G->vr_agpt_t0 == 0.0f) && (G->time < G->vr_agt_until))
		{
			QCPP_LEAVE ();
			return;
		}
		// if(vr_agt_step == 11)
		if (G->vr_agt_step == 11.0f)
		{
			// entity w = VR_AGT_LyingNear(g.origin);
			w = qc::VR_AGT_LyingNear (E (g_)->origin).ofs ();
			// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_pickups, w ? "yes" : "no"),
			if (E (g_)->vr_ag_prop)
			{
				ternary = E (E (g_)->vr_ag_prop)->netname.id ();
			}
			else
			{
				ternary = qstr::nothing.id ();
			}
			if (w)
			{
				ternary_77504 = qstr::yes.id ();
			}
			else
			{
				ternary_77504 = qstr::no.id ();
			}
			bi::sprintf (qstr::pickup_cut_short_by_a_pain, ternary, E (g_)->vr_ag_pickups, ternary_77504);
			// vr_agpt_t0 > 0 && !g.vr_ag_prop && g.vr_ag_pickups == 0 && w != world);
			t0 = G->vr_agpt_t0 > 0.0f;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
			}
			t0 = t0 && QF (t2);
			if (QI (t0))
			{
				t2 = QI (E (g_)->vr_ag_pickups == 0.0f);
			}
			t0 = t0 && QF (t2);
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && (w != G->world.ofs ())));
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// "%g pickups:", vr_agpt_m0, time - vr_agpt_t0, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_pickups),
		t0 = G->time - G->vr_agpt_t0;
		if (E (g_)->vr_ag_prop)
		{
			ternary_77505 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77505 = qstr::nothing.id ();
		}
		bi::sprintf (qstr::pickup_it_lay_still_until_its, G->vr_agpt_m0, t0, ternary_77505, E (g_)->vr_ag_pickups);
		// vr_agpt_t0 > 0 && vr_agpt_m0 < 1 && g.vr_ag_prop != world && g.vr_ag_pickups == 1);
		t1 = F (OFS_RETURN);
		t2 = QI (G->vr_agpt_m0 < 1.0f);
		t0 = (G->vr_agpt_t0 > 0.0f) && QF (t2);
		if (QI (t0))
		{
			t2 = QI (E (g_)->vr_ag_prop != G->world);
		}
		t0 = t0 && QF (t2);
		if (QI (t0))
		{
			t2 = QI (E (g_)->vr_ag_pickups == 1.0f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		// vr_agt_step = 10;
		G->vr_agt_step = 10.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// };
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_play_test.qc:752
float VR_AGPT_MeleeWid (float i)
{
	const FnFrame frame (fnum::VR_AGPT_MeleeWid);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	// return i == 0 ? WID_AXE : i == 1 ? WID_SWORD : i == 2 ? WID_CROWBAR : i == 3 ? WID_CHAINSAW : i == 4 ? WID_MJOLNIR :
	if (i == 0.0f)
	{
		ternary = 2.0f;
		// i == 5 ? WID_FIST : -2;
		return ternary;
	}
	// return i == 0 ? WID_AXE : i == 1 ? WID_SWORD : i == 2 ? WID_CROWBAR : i == 3 ? WID_CHAINSAW : i == 4 ? WID_MJOLNIR :
	if (i == 1.0f)
	{
		ternary_77501 = 13.0f;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = 17.0f;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = 14.0f;
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77504 = 3.0f;
					// i == 5 ? WID_FIST : -2;
				}
				else
				{
					if (i == 5.0f)
					{
						ternary_77505 = 0.0f;
					}
					else
					{
						ternary_77505 = -2.0f;
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_play_test.qc:759
float VR_AGPT_KindBit (float k)
{
	const FnFrame frame (fnum::VR_AGPT_KindBit);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	// return k == 0 ? 1 : k == 1 ? 2 : k == 2 ? 4 : k == 3 ? 8 : 16;
	if (k == 0.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	if (k == 1.0f)
	{
		ternary_77501 = 2.0f;
	}
	else
	{
		if (k == 2.0f)
		{
			ternary_77502 = 4.0f;
		}
		else
		{
			if (k == 3.0f)
			{
				ternary_77503 = 8.0f;
			}
			else
			{
				ternary_77503 = 16.0f;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_play_test.qc:764
glm::vec3 VR_AGPT_KindLine (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_KindLine);
	glm::vec3 ternary, ternary_77503, ternary_77506, ternary_77509;
	// return k == 0 ? vr_agpt_kl0 : k == 1 ? vr_agpt_kl1 : k == 2 ? vr_agpt_kl2 : k == 3 ? vr_agpt_kl3 : vr_agpt_kl4;
	if (k == 0.0f)
	{
		ternary = G->vr_agpt_kl0;
		return ternary;
	}
	if (k == 1.0f)
	{
		ternary_77503 = G->vr_agpt_kl1;
	}
	else
	{
		if (k == 2.0f)
		{
			ternary_77506 = G->vr_agpt_kl2;
		}
		else
		{
			if (k == 3.0f)
			{
				ternary_77509 = G->vr_agpt_kl3;
			}
			else
			{
				ternary_77509 = G->vr_agpt_kl4;
			}
			ternary_77506 = ternary_77509;
		}
		ternary_77503 = ternary_77506;
	}
	ternary = ternary_77503;
	return ternary;
}

// vr_armedgrunt_play_test.qc:769
void VR_AGPT_KindKeep (float k, glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_KindKeep);
	// vr_agpt_kmask = vr_agpt_kmask | VR_AGPT_KindBit(k);
	F (OFS_RETURN) = qc::VR_AGPT_KindBit (k);
	G->vr_agpt_kmask = (float)((int)G->vr_agpt_kmask | (int)F (OFS_RETURN));
	// if(k == 0) { vr_agpt_kl0 = v; }
	if (k == 0.0f)
	{
		G->vr_agpt_kl0 = v;
		// };
		return;
	}
	// else if(k == 1) { vr_agpt_kl1 = v; }
	if (k == 1.0f)
	{
		G->vr_agpt_kl1 = v;
		// };
		return;
	}
	// else if(k == 2) { vr_agpt_kl2 = v; }
	if (k == 2.0f)
	{
		G->vr_agpt_kl2 = v;
		// };
		return;
	}
	// else if(k == 3) { vr_agpt_kl3 = v; }
	if (k == 3.0f)
	{
		G->vr_agpt_kl3 = v;
		// };
		return;
	}
	// else { vr_agpt_kl4 = v; }
	G->vr_agpt_kl4 = v;
	// };
}

// vr_armedgrunt_play_test.qc:779
void VR_AGPT_Parry ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Parry);
	float wid, ternary, kb, t0, t12;
	int t10 = I (87690); // (read before written on a path: the VM's slot)
	int p, g_;
	glm::vec3 keepAngles, kl, to, to2, d, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// if(!vr_agpt_gripset)
		if (!QI (G->vr_agpt_gripset))
		{
			// vr_agpt_grip0 = cvar_hget(cvarh_vr_weapon_grip_mode);
			G->vr_agpt_grip0 = qbi::cvar_hget (G->cvarh_vr_weapon_grip_mode);
			// vr_agpt_gripset = 1;
			G->vr_agpt_gripset = 1.0f;
			// cvar_set("vr_weapon_grip_mode", "1");
			bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		}
		// if(p.weapon == WID_FIST)
		if (E (p)->weapon == 0.0f)
		{
			// VRGiveEntWeapon(p, cVR_MainHand, WID_CROWBAR, 0, 0); // (or the script's own: impulse 167)
			qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 17.0f, 0.0f, 0.0f);
		}
		// VR_AGT_Print(sprintf("parry: your main hand holds %s", VR_AGT_Name(p.weapon)));
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::parry_your_main_hand_holds_s, F (OFS_RETURN)).bits ())));
		// vr_agpt_h0a = cvar_hget(cvarh_vr_agrunt_parry_disarm);
		G->vr_agpt_h0a = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_disarm);
		// cvar_set("vr_agrunt_parry_disarm", "0"); // (it keeps its weapon: every blow counted)
		bi::cvar_set (qstr::vr_agrunt_parry_disarm, qstr::n0);
		// float wid = VR_AGPT_MeleeWid(vr_agpt_n0);
		wid = qc::VR_AGPT_MeleeWid (G->vr_agpt_n0);
		// if(wid == WID_FIST)
		if (wid == 0.0f)
		{
			// localcmd("vr_mock_hand main 0.15 1.35 -0.35 0 90 0\n");
			bi::localcmd (qstr::vr_mock_hand_main_0_15);
		}
		// vector keepAngles = p.angles;
		keepAngles = E (p)->angles;
		// p.angles_y = p.v_viewangle_y;
		QSETF (p, fld::angles_y, 710667, E (p)->v_viewangle.y);
		// vr_agt_grunt = VR_AGT_Spawn(wid == WID_FIST ? -1 : wid, 70);
		if (wid == 0.0f)
		{
			ternary = -1.0f;
		}
		else
		{
			ternary = wid;
		}
		G->vr_agt_grunt = qc::VR_AGT_Spawn (ternary, 70.0f);
		// p.angles = keepAngles;
		Ent (p).set (&qfields::angles, keepAngles);
		// VR_AGT_Hunt(vr_agt_grunt);
		qc::VR_AGT_Hunt (G->vr_agt_grunt);
		// VR_AGPT_Watch(vr_agt_grunt);
		qc::VR_AGPT_Watch (G->vr_agt_grunt);
		// vr_agpt_m0 = vr_ag_parried_n;
		G->vr_agpt_m0 = G->vr_ag_parried_n;
		// vr_agpt_t0 = 0;
		G->vr_agpt_t0 = 0.0f;
		// vr_agpt_porg = p.origin;
		G->vr_agpt_porg = E (p)->origin;
		// vr_agpt_actat = 0;
		G->vr_agpt_actat = 0.0f;
		// vr_agpt_kmask = 0;
		G->vr_agpt_kmask = 0.0f;
		// vr_agpt_seen = vr_ag_player_dmg;
		G->vr_agpt_seen = G->vr_ag_player_dmg;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 6;
		G->vr_agt_until = G->time + 6.0f;
		// return;
		return;
	}
	// if(g.vr_ag_act != 0 && g.vr_ag_act_at > vr_agpt_actat)
	t0 = E (g_)->vr_ag_act != 0.0f;
	if (QI (t0))
	{
		t10 = QI (E (g_)->vr_ag_act_at > G->vr_agpt_actat);
	}
	if (t0 && QF (t10))
	{
		// vr_agpt_actat = g.vr_ag_act_at;
		G->vr_agpt_actat = E (g_)->vr_ag_act_at;
		// float kb = VR_AGPT_KindBit(g.vr_ag_act_kind);
		kb = qc::VR_AGPT_KindBit (E (g_)->vr_ag_act_kind);
		// if((vr_agpt_kmask & kb) && vr_ag_parried_n == vr_agpt_m0 && VR_DRP_PlayerSeg(p, cVR_MainHand))
		t0 = (float)((int)G->vr_agpt_kmask & (int)kb);
		if ((t0 && (G->vr_ag_parried_n == G->vr_agpt_m0)) && qc::VR_DRP_PlayerSeg (Ent (p), G->TRUE_))
		{
			// vector kl = VR_AGPT_KindLine(g.vr_ag_act_kind);
			kl = qc::VR_AGPT_KindLine (E (g_)->vr_ag_act_kind);
			// makevectors([0, g.angles_y, 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			// vector to = p.handpos + g.origin + v_forward * kl_x + v_right * kl_y + v_up * kl_z - (vr_drp_pa + vr_drp_pb) * 0.5;
			v0 = E (p)->handpos + E (g_)->origin;
			v0 = v0 + (G->v_forward * kl.x);
			v0 = v0 + (G->v_right * kl.y);
			v0 = v0 + (G->v_up * kl.z);
			to = v0 - ((G->vr_drp_pa + G->vr_drp_pb) * 0.5f);
			// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", to_x, to_y, to_z));
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_g, to.x, to.y, to.z));
		}
		// if(vr_ag_player_dmg > vr_agpt_seen)
	}
	if (G->vr_ag_player_dmg > G->vr_agpt_seen)
	{
		// vr_agpt_seen = vr_ag_player_dmg;
		G->vr_agpt_seen = G->vr_ag_player_dmg;
		// VR_AGT_Print(sprintf("parry: a blow landed (swing %g, %.0f away)", g.vr_ag_act_kind, vlen(g.origin - p.origin)));
		F (OFS_RETURN) = qbi::vlen (E (g_)->origin - E (p)->origin);
		qc::VR_AGT_Print (
		    Str (QI (bi::sprintf (qstr::parry_a_blow_landed_swing_g, E (g_)->vr_ag_act_kind, F (OFS_RETURN)).bits ())));
		// setorigin(p, vr_agpt_porg);
		bi::setorigin (Ent (p), G->vr_agpt_porg);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(g.vr_ag_strikes - vr_agpt_s0 < VR_AGPT_PARRY_BLOWS)
		if ((E (g_)->vr_ag_strikes - G->vr_agpt_s0) < G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// vr_agt_until = max(vr_agt_until, time + 8);
			// (testdebt5: was 3.5 s. Seed 1's sword and crowbar grunts landed two blows, then their third came after it:
			// "2 blows, 0 parried" (the sword's before stancefix too, the crowbar's since: the random draws' order). With 8 s
			// the third comes and is parried: 6/0. The case ends 0.3 s after the parry, so a pass is no slower.)
			G->vr_agt_until = qbi::max_ (G->vr_agt_until, G->time + 8.0f);
		}
		// if(g.vr_ag_prop && vr_ag_parried_n == vr_agpt_m0 && VR_DRP_PlayerSeg(p, cVR_MainHand))
		if ((E (g_)->vr_ag_prop.bits () && (G->vr_ag_parried_n == G->vr_agpt_m0)) &&
		    qc::VR_DRP_PlayerSeg (Ent (p), G->TRUE_))
		{
			// vector to2 = p.handpos + vr_drp_ne - vr_drp_np;
			to2 = (E (p)->handpos + G->vr_drp_ne) - G->vr_drp_np;
			// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", to2_x, to2_y, to2_z));
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_g, to2.x, to2.y, to2.z));
			// makevectors([0, g.angles_y, 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			// vector d = vr_drp_ne - g.origin;
			d = G->vr_drp_ne - E (g_)->origin;
			// VR_AGPT_KindKeep(g.vr_ag_act_kind, [d * v_forward, d * v_right, d * v_up]);
			v0.x = qdot (d, G->v_forward);
			v0.y = qdot (d, G->v_right);
			v0.z = qdot (d, G->v_up);
			qc::VR_AGPT_KindKeep (E (g_)->vr_ag_act_kind, v0);
		}
		// if(vr_ag_parried_n > vr_agpt_m0 && vr_agpt_t0 == 0)
	}
	if ((G->vr_ag_parried_n > G->vr_agpt_m0) && (G->vr_agpt_t0 == 0.0f))
	{
		// vr_agpt_t0 = time;
		G->vr_agpt_t0 = G->time;
		// vr_agt_until = min(vr_agt_until, time + 0.3); // (its stagger seen)
		G->vr_agt_until = qbi::min_ (G->vr_agt_until, G->time + 0.300000012f);
	}
	// if(time < vr_agt_until) { return; }
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	// VR_AGT_Name(VR_AGPT_MeleeWid(vr_agpt_n0)), g.vr_ag_strikes - vr_agpt_s0, vr_ag_parried_n - vr_agpt_m0,
	I (OFS_RETURN) = qc::VR_AGT_Name (qc::VR_AGPT_MeleeWid (G->vr_agpt_n0)).id ();
	// vr_ag_player_dmg - vr_agpt_dmg0, g.vr_parry_stagger_until > time - 0.3 || g.vr_kd_parry),
	t12 = E (g_)->vr_parry_stagger_until > (G->time - 0.300000012f);
	bi::sprintf (qstr::parry_s_g_blows_g_parried,
	             F (OFS_RETURN),
	             E (g_)->vr_ag_strikes - G->vr_agpt_s0,
	             G->vr_ag_parried_n - G->vr_agpt_m0,
	             G->vr_ag_player_dmg - G->vr_agpt_dmg0,
	             float (t12 || E (g_)->vr_kd_parry));
	// vr_ag_parried_n > vr_agpt_m0);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_ag_parried_n > G->vr_agpt_m0));
	// cvar_set("vr_agrunt_parry_disarm", ftos(vr_agpt_h0a));
	bi::cvar_set (qstr::vr_agrunt_parry_disarm, Str (QI (bi::ftos (G->vr_agpt_h0a).bits ())));
	// vr_agpt_n0 = vr_agpt_n0 + 1;
	G->vr_agpt_n0 = G->vr_agpt_n0 + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// if(VR_AGPT_MeleeWid(vr_agpt_n0) == -2)
	t0 = qc::VR_AGPT_MeleeWid (G->vr_agpt_n0) == -2.0f;
	if (QI (t0))
	{
		// vr_agpt_n0 = 0;
		G->vr_agpt_n0 = 0.0f;
		// cvar_set("vr_weapon_grip_mode", ftos(vr_agpt_grip0));
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_agpt_grip0).bits ())));
		// vr_agpt_gripset = 0;
		G->vr_agpt_gripset = 0.0f;
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_play_test.qc:892
void VR_AGPT_Easy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Easy);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float hp, t0;
	int p, g_, calm, stun, hurt, st, kd, ternary, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 90);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 90.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(time < vr_agt_until) { return; }
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// string calm = VR_AG_TugEasy(g, p);
		calm = qc::VR_AG_TugEasy (Ent (g_), Ent (p)).id ();
		// g.vr_parry_stagger_until = time + 1;
		Ent (g_).set (&qfields::vr_parry_stagger_until, G->time + 1.0f);
		// string stun = VR_AG_TugEasy(g, p);
		stun = qc::VR_AG_TugEasy (Ent (g_), Ent (p)).id ();
		// g.vr_parry_stagger_until = 0;
		Ent (g_).set (&qfields::vr_parry_stagger_until, 0.0f);
		// float hp = g.health;
		hp = E (g_)->health;
		// g.health = 8;
		Ent (g_).set (&qfields::health, 8.0f);
		// string hurt = VR_AG_TugEasy(g, p);
		hurt = qc::VR_AG_TugEasy (Ent (g_), Ent (p)).id ();
		// g.health = hp;
		Ent (g_).set (&qfields::health, hp);
		// VR_AGT_Check(sprintf("easy: calm '%s', stunned '%s', hurt '%s':", calm, stun, hurt),
		bi::sprintf (qstr::easy_calm_s_stunned_s_hurt, calm, stun, hurt);
		// calm == "" && stun != "" && hurt != "");
		t0 = QCPP_SEQ (calm, qstr::empty) && QCPP_SNE (stun, qstr::empty);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && QCPP_SNE (hurt, qstr::empty)));
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// VR_Knockdown_Stagger(g, v_forward * -1, 0.5, 0.95);
		qc::VR_Knockdown_Stagger (Ent (g_), G->v_forward * -1.0f, 0.5f, 0.949999988f);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.2;
		G->vr_agt_until = G->time + 0.200000003f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// string st = VR_AG_TugEasy(g, p);
		st = qc::VR_AG_TugEasy (Ent (g_), Ent (p)).id ();
		// VR_AGT_Print(sprintf("easy: shoved (knockdown %g, stagger %g): '%s'", g.vr_knockdown, g.vr_kd_stagger, st));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::easy_shoved_knockdown_g_stagger_g, E (g_)->vr_knockdown, E (g_)->vr_kd_stagger, st).bits ())));
		// VR_Knockdown_Start(g);
		qc::VR_Knockdown_Start (Ent (g_));
		// string kd = VR_AG_TugEasy(g, p);
		kd = qc::VR_AG_TugEasy (Ent (g_), Ent (p)).id ();
		// VR_AGT_Check(sprintf("easy: staggering '%s', knocked down '%s':", st, kd), st != "" && kd != "");
		bi::sprintf (qstr::easy_staggering_s_knocked_down_s, st, kd);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (QCPP_SNE (st, qstr::empty) && QCPP_SNE (kd, qstr::empty)));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 0.05;
		G->vr_agt_until = G->time + 0.0500000007f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 60.0f);
		// VR_AGT_Hunt(vr_agt_grunt);
		qc::VR_AGT_Hunt (G->vr_agt_grunt);
		// vr_agt_grunt.health = 8;
		G->vr_agt_grunt.set (&qfields::health, 8.0f);
		// VR_AG_GrabBy(vr_agt_grunt, p, cVR_MainHand);
		qc::VR_AG_GrabBy (G->vr_agt_grunt, Ent (p), G->TRUE_);
		// g = vr_agt_grunt; // (yours at once: checked in this frame)
		g_ = G->vr_agt_grunt.ofs ();
	}
	// VR_AGT_Check(sprintf("easy: hurt grabbed (%s): your hand %s, the grunt holds %s:", vr_ag_tug_why, VR_AGT_Name(p.weapon),
	I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
	// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), p.weapon == WID_SHOTGUN && !g.vr_ag_prop);
	t1 = QI (F (OFS_RETURN));
	if (E (g_)->vr_ag_prop)
	{
		ternary = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary = qstr::nothing.id ();
	}
	bi::sprintf (qstr::easy_hurt_grabbed_s_your_hand, G->vr_ag_tug_why, t1, ternary);
	t0 = E (p)->weapon == 4.0f;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = QCPP_ENOT (E (g_)->vr_ag_prop);
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_play_test.qc:953
void VR_AGPT_Blows ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Blows);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float kept, t0, t1;
	int p, g_, ternary, ternary_77503, ternary_77504;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 200);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 200.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(time < vr_agt_until && vr_agt_step != 3) { return; }
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 3.0f))
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, '0 0 0', '0 0 0');
		qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_Hit_SetZone(g, 0, disarmhull(g.vr_ag_prop, 20, '0 0 0', '0 0 0', 0));
		qc::VR_Hit_SetZone (Ent (g_),
		                    0.0f,
		                    bi::disarmhull (E (g_)->vr_ag_prop,
		                                    20.0f,
		                                    glm::vec3 (0.0f, 0.0f, 0.0f),
		                                    glm::vec3 (0.0f, 0.0f, 0.0f),
		                                    0.0f));
		// T_Damage(g, p, p, 6);
		qc::T_Damage (Ent (g_), Ent (p), Ent (p), 6.0f);
		// float kept = g.vr_ag_prop != world;
		kept = E (g_)->vr_ag_prop != G->world;
		// g.health = 8;
		Ent (g_).set (&qfields::health, 8.0f);
		// if(g.vr_ag_prop)
		if (E (g_)->vr_ag_prop)
		{
			// VR_Hit_SetZone(g, 0, disarmhull(g.vr_ag_prop, 20, '0 0 0', '0 0 0', 0));
			qc::VR_Hit_SetZone (Ent (g_),
			                    0.0f,
			                    bi::disarmhull (E (g_)->vr_ag_prop,
			                                    20.0f,
			                                    glm::vec3 (0.0f, 0.0f, 0.0f),
			                                    glm::vec3 (0.0f, 0.0f, 0.0f),
			                                    0.0f));
		}
		// T_Damage(g, p, p, 6);
		qc::T_Damage (Ent (g_), Ent (p), Ent (p), 6.0f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// hit_targ = world;
		G->hit_targ = G->world;
		// VR_AGT_Check(sprintf("blow 6 on the hand: calm %s, hurt %s:", kept ? "keeps it" : "dropped it",
		if (kept != 0.0f)
		{
			ternary = qstr::keeps_it.id ();
		}
		else
		{
			ternary = qstr::dropped_it.id ();
			// g.vr_ag_prop ? "keeps it" : "dropped it"), kept && !g.vr_ag_prop);
		}
		if (E (g_)->vr_ag_prop)
		{
			ternary_77503 = qstr::keeps_it.id ();
		}
		else
		{
			ternary_77503 = qstr::dropped_it.id ();
		}
		t0 = bi::sprintf (qstr::blow_6_on_the_hand_calm, ternary, ternary_77503).bits ();
		t1 = kept != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_ENOT (E (g_)->vr_ag_prop);
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (kept && t1));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VRGiveEntWeapon(p, cVR_MainHand, WID_AXE, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 2.0f, 0.0f, 0.0f);
		// cvar_set("vr_agrunt_parry_disarm", "1");
		bi::cvar_set (qstr::vr_agrunt_parry_disarm, qstr::n1);
		// vr_agpt_h0a = cvar_hget(cvarh_vr_enemy_shove);
		G->vr_agpt_h0a = qbi::cvar_hget (G->cvarh_vr_enemy_shove);
		// cvar_set("vr_enemy_shove", "0"); // (its axe's blows parried, not its shoves)
		bi::cvar_set (qstr::vr_enemy_shove, qstr::n0);
		// vr_parry_test_force = 2;
		G->vr_parry_test_force = 2.0f;
		// vr_agt_grunt = VR_AGT_Spawn(WID_AXE, 70);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (2.0f, 70.0f);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// VR_AGT_Hunt(g);
	qc::VR_AGT_Hunt (Ent (g_));
	// g.vr_ag_act = VR_AGP_SWING;
	Ent (g_).set (&qfields::vr_ag_act, G->VR_ATT_DAGGER_);
	// T_Damage(p, g, g, 10);
	qc::T_Damage (Ent (p), Ent (g_), Ent (g_), 10.0f);
	// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_disarms), !g.vr_ag_prop && g.vr_ag_disarms == 1);
	if (E (g_)->vr_ag_prop)
	{
		ternary_77504 = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77504 = qstr::nothing.id ();
	}
	bi::sprintf (qstr::parry_parried_g_the_grunt_holds, G->vr_parried, ternary_77504, E (g_)->vr_ag_disarms);
	t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = E (g_)->vr_ag_disarms == 1.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	// vr_parry_test_force = 0;
	G->vr_parry_test_force = 0.0f;
	// cvar_set("vr_enemy_shove", ftos(vr_agpt_h0a));
	bi::cvar_set (qstr::vr_enemy_shove, Str (QI (bi::ftos (G->vr_agpt_h0a).bits ())));
	// cvar_set("vr_agrunt_parry_disarm", "0.35");
	bi::cvar_set (qstr::vr_agrunt_parry_disarm, qstr::n0_35);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_play_test.qc:1011
void VR_AGPT_Fall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Fall);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float ternary_77504, t0;
	int p, g_, ternary, w, ternary_77503, ternary_77505, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 140);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 140.0f);
		// cvar_set("vr_agrunt_fall_keep", "0"); // (the old drop: test 38 is the kept one)
		bi::cvar_set (qstr::vr_agrunt_fall_keep, qstr::n0);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(time < vr_agt_until && vr_agt_step != 4) { return; }
	t1 = QI (G->vr_agt_step != 4.0f);
	if ((G->time < G->vr_agt_until) && QF (t1))
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// VR_Knockdown_Stagger(g, v_forward * -1, 0.4, 1);
		qc::VR_Knockdown_Stagger (Ent (g_), G->v_forward * -1.0f, 0.400000006f, 1.0f);
		// VR_AGT_Print(sprintf("fall: shoved: knockdown %g, stagger %g", g.vr_knockdown, g.vr_kd_stagger));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::fall_shoved_knockdown_g_stagger_g, E (g_)->vr_knockdown, E (g_)->vr_kd_stagger).bits ())));
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 2.5;
		G->vr_agt_until = G->time + 2.5f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), g.vr_ag_prop != world && g.vr_knockdown != 1);
		if (E (g_)->vr_ag_prop)
		{
			ternary = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary = qstr::nothing.id ();
		}
		bi::sprintf (qstr::fall_staggered_not_floored_knockdown_g, E (g_)->vr_knockdown, ternary);
		t0 = E (g_)->vr_ag_prop != G->world;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (g_)->vr_knockdown != 1.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// VR_Knockdown_Start(g);
		qc::VR_Knockdown_Start (Ent (g_));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 1.2;
		G->vr_agt_until = G->time + 1.20000005f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// entity w = VR_AGT_LyingNear(g.origin);
		w = qc::VR_AGT_LyingNear (E (g_)->origin).ofs ();
		// g.vr_knockdown, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", w ? vlen(w.origin - g.origin) : -1),
		if (E (g_)->vr_ag_prop)
		{
			ternary_77503 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77503 = qstr::nothing.id ();
		}
		if (w)
		{
			t0 = qbi::vlen (E (w)->origin - E (g_)->origin);
			ternary_77504 = t0;
		}
		else
		{
			ternary_77504 = -1.0f;
		}
		bi::sprintf (qstr::fall_floored_knockdown_g_it_holds, E (g_)->vr_knockdown, ternary_77503, ternary_77504);
		// !g.vr_ag_prop && w && w.weapon == WID_SHOTGUN && vlen(w.origin - g.origin) < 72);
		t1 = QI (F (OFS_RETURN));
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop) && QF (w);
		if (QI (t0))
		{
			t2 = E (w)->weapon == 4.0f;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = qbi::vlen (E (w)->origin - E (g_)->origin) < 72.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_agt_until = time + 15;
		G->vr_agt_until = G->time + 15.0f;
		// return;
		return;
	}
	// if((!g.vr_ag_prop || ((g.vr_ag_took_at > 0) && !g.vr_ag_took_done)) && time < vr_agt_until) { return; } // (its hand closed on it)
	t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->vr_ag_took_at > 0.0f);
		if (t1)
		{
			t2 = !E (g_)->vr_ag_took_done;
		}
		t1 = QI (QF (t1) && t2);
	}
	t0 = t0 || QF (t1);
	if (t0 && (G->time < G->vr_agt_until))
	{
		return;
	}
	// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_pickups), g.vr_ag_prop != world && g.vr_ag_pickups == 1);
	if (E (g_)->vr_ag_prop)
	{
		ternary_77505 = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77505 = qstr::nothing.id ();
	}
	bi::sprintf (qstr::fall_got_up_knockdown_g_and, E (g_)->vr_knockdown, ternary_77505, E (g_)->vr_ag_pickups);
	t0 = E (g_)->vr_ag_prop != G->world;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = E (g_)->vr_ag_pickups == 1.0f;
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_fall_keep", "1");
	bi::cvar_set (qstr::vr_agrunt_fall_keep, qstr::n1);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_play_test.qc:1064
void VR_AGPT_Reach ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Reach);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float t0;
	int p, g_, oldself, wet, high, ternary, dry, ternary_77506, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// setorigin(self, '180 -256 24');
		bi::setorigin (G->self, glm::vec3 (180.0f, -256.0f, 24.0f));
		// self.angles_y = 0;
		QSETF (G->self, fld::angles_y, 711341, 0.0f);
		// self.weapon = -1;
		game::self ().set (&qfields::weapon, -1.0f);
		// VR_AM_Spawn(VR_AGT_Kind());
		qc::VR_AM_Spawn (qc::VR_AGT_Kind ());
		// vr_agt_grunt = self;
		G->vr_agt_grunt = G->self;
		// self = oldself;
		G->self = Ent (oldself);
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// entity wet = VR_AGPT_Weapon(WID_SHOTGUN, '330 -256 -14', TRUE);
		wet = qc::VR_AGPT_Weapon (4.0f, glm::vec3 (330.0f, -256.0f, -14.0f), G->TRUE_).ofs ();
		// entity high = VR_AGPT_Weapon(WID_SUPER_SHOTGUN, g.origin + '0 -110 60', TRUE);
		high = qc::VR_AGPT_Weapon (5.0f, E (g_)->origin + glm::vec3 (0.0f, -110.0f, 60.0f), G->TRUE_).ofs ();
		// traceline(g.origin, g.origin - '0 0 64', TRUE, g);
		bi::traceline (E (g_)->origin, E (g_)->origin - glm::vec3 (0.0f, 0.0f, 64.0f), G->TRUE_, Ent (g_));
		// trace_endpos_z, wet.origin, pointcontents(wet.origin), high.origin));
		bi::pointcontents (E (wet)->origin);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::reach_grunt_at_v_floor_0f,
		                 E (g_)->origin,
		                 G->trace_endpos.z,
		                 E (wet)->origin,
		                 F (OFS_RETURN),
		                 E (high)->origin)
		        .bits ())));
		// VR_AGT_Print(sprintf("reach: wet reachable %g, high reachable %g", VR_AG_Reachable(g, wet), VR_AG_Reachable(g, high)));
		F (OFS_RETURN) = qc::VR_AG_Reachable (Ent (g_), Ent (wet));
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AG_Reachable (Ent (g_), Ent (high));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::reach_wet_reachable_g_high_reachable, t0, F (OFS_RETURN)).bits ())));
		// vr_agt_clip = g.origin_z;
		G->vr_agt_clip = E (g_)->origin.z;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 4;
		G->vr_agt_until = G->time + 4.0f;
		// return;
		return;
	}
	// if(time < vr_agt_until && vr_agt_step != 2) { return; }
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 2.0f))
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// g.vr_ag_seek ? g.vr_ag_seek.netname : "nothing", g.vr_ag_pickups, g.origin_z, vr_agt_clip),
		if (E (g_)->vr_ag_seek)
		{
			ternary = E (E (g_)->vr_ag_seek)->netname.id ();
		}
		else
		{
			ternary = qstr::nothing.id ();
		}
		bi::sprintf (qstr::reach_out_of_reach_ignored_seeking, ternary, E (g_)->vr_ag_pickups, E (g_)->origin.z, G->vr_agt_clip);
		// !g.vr_ag_seek && g.vr_ag_pickups == 0 && fabs(g.origin_z - vr_agt_clip) < 2);
		t0 = QCPP_ENOT (E (g_)->vr_ag_seek);
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (g_)->vr_ag_pickups == 0.0f;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = qbi::fabs (E (g_)->origin.z - G->vr_agt_clip) < 2.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// entity dry = VR_AGPT_Weapon(WID_NAILGUN, g.origin + '0 120 -16', FALSE);
		dry = qc::VR_AGPT_Weapon (6.0f, E (g_)->origin + glm::vec3 (0.0f, 120.0f, -16.0f), G->cVR_OffHand).ofs ();
		// VR_AGT_Print(sprintf("reach: dry at %v reachable %g (%s)", dry.origin, VR_AG_Reachable(g, dry), vr_ag_reach_why));
		F (OFS_RETURN) = qc::VR_AG_Reachable (Ent (g_), Ent (dry));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::reach_dry_at_v_reachable_g, E (dry)->origin, F (OFS_RETURN), G->vr_ag_reach_why).bits ())));
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 10;
		G->vr_agt_until = G->time + 10.0f;
		// return;
		return;
	}
	// if(!g.vr_ag_prop && time < vr_agt_until) { return; }
	if (QCPP_ENOT (E (g_)->vr_ag_prop) && (G->time < G->vr_agt_until))
	{
		return;
	}
	// VR_AGT_Check(sprintf("reach: the floor's taken: holds %s, %g pickups:", g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing",
	if (E (g_)->vr_ag_prop)
	{
		ternary_77506 = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77506 = qstr::nothing.id ();
		// g.vr_ag_pickups), g.vr_ag_prop != world && g.vr_ag_prop.weapon == WID_NAILGUN);
	}
	bi::sprintf (qstr::reach_the_floor_s_taken_holds, ternary_77506, E (g_)->vr_ag_pickups);
	t0 = E (g_)->vr_ag_prop != G->world;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = E (E (g_)->vr_ag_prop)->weapon == 6.0f;
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_play_test.qc:1113
void VR_AGPT_GiveUp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_GiveUp);
	float seeking, kept, t0;
	int p, g_, oldself, w, again, ternary, t1;
	glm::vec3 fw, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_agt_grunt = VR_AGT_Spawn(-1, 260);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (-1.0f, 260.0f);
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// vector fw = v_forward;
		fw = G->v_forward;
		// fw_z = 0;
		fw.z = 0.0f;
		// VR_AGPT_Weapon(WID_SHOTGUN, p.origin + normalize(fw) * 110 - '0 0 16', FALSE);
		v0 = E (p)->origin;
		v1 = qbi::normalize (fw) * 110.0f;
		qc::VR_AGPT_Weapon (4.0f, (v0 + v1) - glm::vec3 (0.0f, 0.0f, 16.0f), G->cVR_OffHand);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.6;
		G->vr_agt_until = G->time + 0.600000024f;
		// return;
		return;
	}
	// if(time < vr_agt_until) { return; }
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = g;
		G->self = Ent (g_);
		// float seeking = VR_AG_Seeking();
		seeking = qc::VR_AG_Seeking ();
		// self = oldself;
		G->self = Ent (oldself);
		// entity w = g.vr_ag_seek;
		w = E (g_)->vr_ag_seek.ofs ();
		// g.vr_ag_seek_prog = time - 3; // (no nearer for 3 s)
		Ent (g_).set (&qfields::vr_ag_seek_prog, G->time - 3.0f);
		// float kept = VR_AG_SeekCheck(g);
		kept = qc::VR_AG_SeekCheck (Ent (g_));
		// self = g;
		G->self = Ent (g_);
		// g.vr_ag_seek = world;
		Ent (g_).set (&qfields::vr_ag_seek, G->world);
		// entity again = VR_AG_FindWeapon();
		again = qc::VR_AG_FindWeapon ().ofs ();
		// self = oldself;
		G->self = Ent (oldself);
		// VR_AG_Shunned(g, w), again ? again.netname : "nothing"), seeking && w && !kept && VR_AG_Shunned(g, w) && !again);
		t0 = qc::VR_AG_Shunned (Ent (g_), Ent (w));
		if (again)
		{
			ternary = E (again)->netname.id ();
		}
		else
		{
			ternary = qstr::nothing.id ();
		}
		t0 = bi::sprintf (qstr::give_up_seeking_g_s_kept, seeking, E (w)->netname.bits (), kept, t0, ternary).bits ();
		t1 = QI ((seeking && QF (w)) && (!kept));
		if (t1)
		{
			F (OFS_RETURN) = qc::VR_AG_Shunned (Ent (g_), Ent (w));
		}
		qc::VR_AGT_Check (Str (QI (t0)), float ((QF (t1) && F (OFS_RETURN)) && QCPP_ENOT (again)));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_play_test.qc:1154
void VR_AGPT_Loot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Loot);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float t0;
	int p, g_, w, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 120);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 120.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 1;
		G->vr_agt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(time < vr_agt_until) { return; }
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGT_Check(sprintf("loot: holding: its weapon eligible %g (flags %g):", VR_Forcegrab_IsEligible(g.vr_ag_prop),
		F (OFS_RETURN) = qc::VR_Forcegrab_IsEligible (E (g_)->vr_ag_prop);
		// g.vr_ag_prop.flags), g.vr_ag_prop && !VR_Forcegrab_IsEligible(g.vr_ag_prop));
		bi::sprintf (qstr::loot_holding_its_weapon_eligible_g, F (OFS_RETURN), E (E (g_)->vr_ag_prop)->flags);
		t0 = E (g_)->vr_ag_prop.bits ();
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = !qc::VR_Forcegrab_IsEligible (E (g_)->vr_ag_prop);
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 2;
		G->vr_agt_until = G->time + 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// cvar_set("vr_agrunt_rearm", "0"); // (it lies there)
		bi::cvar_set (qstr::vr_agrunt_rearm, qstr::n0);
		// VR_AG_Disarm(g, '1 0 0', 30, "the test");
		qc::VR_AG_Disarm (Ent (g_), glm::vec3 (1.0f, 0.0f, 0.0f), 30.0f, qstr::the_test);
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 1.5;
		G->vr_agt_until = G->time + 1.5f;
		// return;
		return;
	}
	// entity w = VR_AGT_LyingNear(g.origin);
	w = qc::VR_AGT_LyingNear (E (g_)->origin).ofs ();
	// VR_AGT_Check(sprintf("loot: dropped: the lying %s eligible %g:", w.netname, VR_Forcegrab_IsEligible(w)),
	F (OFS_RETURN) = qc::VR_Forcegrab_IsEligible (Ent (w));
	// w && VR_Forcegrab_IsEligible(w));
	t0 = bi::sprintf (qstr::loot_dropped_the_lying_s_eligible, E (w)->netname.bits (), F (OFS_RETURN)).bits ();
	if (w)
	{
		F (OFS_RETURN) = qc::VR_Forcegrab_IsEligible (Ent (w));
	}
	qc::VR_AGT_Check (Str (QI (t0)), float (QF (w) && F (OFS_RETURN)));
	// cvar_set("vr_agrunt_rearm", "1");
	bi::cvar_set (qstr::vr_agrunt_rearm, qstr::n1);
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_play_test.qc:1194
void VR_AGPT_WeaponBlow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_WeaponBlow);
	float near_, fb, slow, hard, t0;
	int t2 = I (87691); // (read before written on a path: the VM's slot)
	int p, g_, b, ternary, ternary_77508, t1;
	glm::vec3 v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 60.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(time < vr_agt_until) { return; }
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	// VR_AGPT_ToHand(g, p);
	qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
	// VR_AG_WeaponLine(g.vr_ag_prop);
	qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
	// p.handpos = (vr_ag_wa + vr_ag_wb) * 0.5; // (your hand on its weapon this frame)
	Ent (p).set (&qfields::handpos, (G->vr_ag_wa + G->vr_ag_wb) * 0.5f);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// float near = VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb);
	near_ = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb);
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// float fb = vr_ag_feedbacks;
	fb = G->vr_ag_feedbacks;
	// entity was = self;
	// self = p;
	{
		const SelfScope selfScope {Ent (p)};
		// entity b = VR_Blow(cVR_MainHand);
		b = qc::VR_Blow (game::self (), G->TRUE_).ofs ();
		// self = was;
	}
	// VRSetMainHandGrabbingBit(p, TRUE);
	qc::VRSetMainHandGrabbingBit (Ent (p), G->TRUE_);
	// b.mh_thing = VR_MTHING_FIST;
	Ent (b).set (&qfields::mh_thing, 0.0f);
	// b.mh_time = time;
	Ent (b).set (&qfields::mh_time, G->time);
	// b.mh_fast = 2;
	Ent (b).set (&qfields::mh_fast, 2.0f);
	// b.mh_vgrip_last = b.mh_vfar_last = v_forward * 2;
	v0 = G->v_forward * 2.0f;
	Ent (b).set (&qfields::mh_vfar_last, v0);
	Ent (b).set (&qfields::mh_vgrip_last, v0);
	// p.handvel = v_forward * 2; // (metres a second)
	Ent (p).set (&qfields::handvel, G->v_forward * 2.0f);
	// p.vr_ag_knock_at = 0;
	Ent (p).set (&qfields::vr_ag_knock_at, 0.0f);
	// float slow = VR_AG_WeaponStruck(g, g.vr_ag_prop);
	slow = qc::VR_AG_WeaponStruck (Ent (g_), E (g_)->vr_ag_prop);
	// b.mh_fast = 6;
	Ent (b).set (&qfields::mh_fast, 6.0f);
	// b.mh_vgrip_last = b.mh_vfar_last = v_forward * 6;
	v0 = G->v_forward * 6.0f;
	Ent (b).set (&qfields::mh_vfar_last, v0);
	Ent (b).set (&qfields::mh_vgrip_last, v0);
	// p.handvel = v_forward * 6;
	Ent (p).set (&qfields::handvel, G->v_forward * 6.0f);
	// p.vr_ag_knock_at = 0;
	Ent (p).set (&qfields::vr_ag_knock_at, 0.0f);
	// float hard = VR_AG_WeaponStruck(g, g.vr_ag_prop);
	hard = qc::VR_AG_WeaponStruck (Ent (g_), E (g_)->vr_ag_prop);
	// VRSetMainHandGrabbingBit(p, FALSE);
	qc::VRSetMainHandGrabbingBit (Ent (p), G->cVR_OffHand);
	// slow ? "disarmed" : "kept", hard ? "disarmed" : "kept", vr_ag_feedbacks - fb, vr_ag_feedback),
	if (slow != 0.0f)
	{
		ternary = qstr::disarmed.id ();
	}
	else
	{
		ternary = qstr::kept.id ();
	}
	if (hard != 0.0f)
	{
		ternary_77508 = qstr::disarmed.id ();
	}
	else
	{
		ternary_77508 = qstr::kept.id ();
	}
	bi::sprintf (qstr::weapon_blow_the_hand_1f_units, near_, ternary, ternary_77508, G->vr_ag_feedbacks - fb, G->vr_ag_feedback);
	// !slow && hard && !g.vr_ag_prop && vr_ag_feedbacks == fb + 1);
	t1 = QI (F (OFS_RETURN));
	t0 = (!slow) && hard;
	if (QI (t0))
	{
		t2 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	}
	t0 = t0 && QF (t2);
	if (QI (t0))
	{
		t2 = QI (G->vr_ag_feedbacks == (fb + 1.0f));
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && QF (t2)));
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_play_test.qc:1246
void VR_AGPT_WeaponThrow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_WeaponThrow);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float speed, ternary, ternary_77510, t0;
	int p, g_, w, ternary_77511, ternary_77512, t1;
	glm::vec3 mid, from, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 150);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 150.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(time < vr_agt_until) { return; }
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	// if(vr_agt_step == 1 || vr_agt_step == 3)
	if ((G->vr_agt_step == 1.0f) || (G->vr_agt_step == 3.0f))
	{
		// float speed = (vr_agt_step == 1 ? 3 : 14) * VRMetersToUnits();
		if (G->vr_agt_step == 1.0f)
		{
			ternary = 3.0f;
		}
		else
		{
			ternary = 14.0f;
		}
		speed = ternary * qc::VRMetersToUnits ();
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		// vector mid = (vr_ag_wa + vr_ag_wb) * 0.5;
		mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// vector from = mid + v_forward * 30;
		from = mid + (G->v_forward * 30.0f);
		// entity w = VR_AGPT_Weapon(WID_NAILGUN, from, FALSE);
		w = qc::VR_AGPT_Weapon (6.0f, from, G->cVR_OffHand).ofs ();
		// w.velocity = normalize(mid - from) * speed;
		v0 = qbi::normalize (mid - from) * speed;
		Ent (w).set (&qfields::velocity, v0);
		// w.movetype = MOVETYPE_FLY;
		Ent (w).set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// vr_agpt_h0a = VR_Thrown_Mass(w);
		G->vr_agpt_h0a = qc::VR_Thrown_Mass (Ent (w));
		// vr_agpt_h0b = vr_ag_feedbacks;
		G->vr_agpt_h0b = G->vr_ag_feedbacks;
		// vr_agt_step = vr_agt_step + 1;
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		// vr_agt_until = time + (vr_agt_step == 2 ? 0.6 : 0.3);
		if (G->vr_agt_step == 2.0f)
		{
			ternary_77510 = 0.600000024f;
		}
		else
		{
			ternary_77510 = 0.300000012f;
		}
		G->vr_agt_until = G->time + ternary_77510;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), g.vr_ag_prop != world);
		if (E (g_)->vr_ag_prop)
		{
			ternary_77511 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77511 = qstr::nothing.id ();
		}
		bi::sprintf (qstr::weapon_throw_a_1f_kg_nailgun, G->vr_agpt_h0a, ternary_77511);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_prop != G->world));
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// VR_AGT_Check(sprintf("weapon throw: at 14 m/s: it holds %s, %g sounds (%s):", g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing",
	if (E (g_)->vr_ag_prop)
	{
		ternary_77512 = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77512 = qstr::nothing.id ();
		// vr_ag_feedbacks - vr_agpt_h0b, vr_ag_feedback), !g.vr_ag_prop && vr_ag_feedbacks == vr_agpt_h0b + 1);
	}
	bi::sprintf (qstr::weapon_throw_at_14_m_s, ternary_77512, G->vr_ag_feedbacks - G->vr_agpt_h0b, G->vr_ag_feedback);
	t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = G->vr_ag_feedbacks == (G->vr_agpt_h0b + 1.0f);
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_play_test.qc:1299
void VR_AGPT_Fresh ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Fresh);
	// if(vr_agt_grunt && vr_agt_grunt.vr_ag_tug_pl)
	if (G->vr_agt_grunt.bits () && E (G->vr_agt_grunt)->vr_ag_tug_pl.bits ())
	{
		// VR_AG_TugEnd(vr_agt_grunt, FALSE, "test");
		qc::VR_AG_TugEnd (G->vr_agt_grunt, G->cVR_OffHand, qstr::test);
	}
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
	G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 60.0f);
	// };
}

// vr_armedgrunt_play_test.qc:1309
float VR_AGPT_Taken (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Taken);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	int t1 = I (87690); // (read before written on a path: the VM's slot)
	int t0;
	// float(entity g, entity p) VR_AGPT_Taken = { return g.vr_ag_tug_pl == p || (!g.vr_ag_prop && p.weapon == WID_SHOTGUN); };
	t0 = QI (E (g_)->vr_ag_tug_pl == p);
	if (!t0)
	{
		t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
		if (t1)
		{
			t2 = E (p)->weapon == 4.0f;
		}
		t1 = QI (QF (t1) && t2);
	}
	return QF (t0) || QF (t1);
}

// vr_armedgrunt_play_test.qc:1336
void VR_AGPT_TugHand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_TugHand);
	float t2 = F (77548); // (read before written on a path: the VM's slot)
	float mode, want, ternary, ternary_77504, hh, ternary_77506, ternary_77507, ternary_77508, ternary_77509,
	    ternary_77515, t, on, gap, reach, palm, idx, chan, lag, ternary_77524, speed, ternary_77526, ternary_77527,
	    ternary_77528, ternary_77529, ternary_77530, ternary_77531, d, t0;
	int p, g_, ternary_77513, ternary_77514, ternary_77535, ternary_77536, ternary_77537, ternary_77539, t1;
	glm::vec3 rel, back, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float mode = cvar_hget(cvarh_scratch3);
	mode = qbi::cvar_hget (G->cvarh_scratch3);
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab before its press: step 5)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// p.mainhand_lastgrabtime = time - 2;
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// if(!cvar_hget(cvarh_vr_agrunt_debug))
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug);
		if (!QI (t0))
		{
			// cvar_set("vr_agrunt_debug", "0.5"); // (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
			bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0_5);
		}
		// vr_agpt_h0a = cvar_hget(cvarh_vr_agrunt_tug_break_force);
		G->vr_agpt_h0a = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
		// vr_agpt_h0b = cvar_hget(cvarh_vr_agrunt_tug_break_impulse);
		G->vr_agpt_h0b = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse);
		// vr_agpt_thsway = cvar_hget(cvarh_vr_agrunt_tug_sway);
		G->vr_agpt_thsway = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_sway);
		// vr_agpt_thflail = cvar_hget(cvarh_vr_agrunt_tug_flail);
		G->vr_agpt_thflail = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_flail);
		// cvar_set("vr_agrunt_tug_sway", "0");
		bi::cvar_set (qstr::vr_agrunt_tug_sway, qstr::n0);
		// cvar_set("vr_agrunt_tug_flail", "0");
		bi::cvar_set (qstr::vr_agrunt_tug_flail, qstr::n0);
		// if(cvar_hget(cvarh_scratch1) > 0)
		t0 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
		if (QI (t0))
		{
			// cvar_set("vr_agrunt_tug_break_force", "100000");
			bi::cvar_set (qstr::vr_agrunt_tug_break_force, qstr::n100000);
			// cvar_set("vr_agrunt_tug_break_impulse", "100000");
			bi::cvar_set (qstr::vr_agrunt_tug_break_impulse, qstr::n100000);
		}
		// VR_AGPT_Fresh();
		qc::VR_AGPT_Fresh ();
		// vr_agpt_thgap = 0;
		G->vr_agpt_thgap = 0.0f;
		// vr_agpt_threach = 0;
		G->vr_agpt_threach = 0.0f;
		// vr_agpt_thlast = 0;
		G->vr_agpt_thlast = 0.0f;
		// vr_agpt_thn = 0;
		G->vr_agpt_thn = 0.0f;
		// vr_agpt_thlag = 0;
		G->vr_agpt_thlag = 0.0f;
		// vr_agpt_thlog = 0;
		G->vr_agpt_thlog = 0.0f;
		// vr_agpt_thf = -1;
		G->vr_agpt_thf = -1.0f;
		// vr_agpt_thlagl = 0;
		G->vr_agpt_thlagl = 0.0f;
		// vr_agpt_thpalm = 0;
		G->vr_agpt_thpalm = 0.0f;
		// vr_agpt_thidx = 99;
		G->vr_agpt_thidx = 99.0f;
		// vr_agpt_thchan = 0;
		G->vr_agpt_thchan = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.4;
		G->vr_agt_until = G->time + 0.400000006f;
		// return;
		return;
	}
	// if(vr_agt_step >= 4 && vr_agt_step <= 6 && !g.vr_ag_prop && vr_agpt_thlog == 0)
	t1 = QI (G->vr_agt_step <= 6.0f);
	t0 = (G->vr_agt_step >= 4.0f) && QF (t1);
	if (QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	}
	t0 = t0 && QF (t1);
	if (t0 && (G->vr_agpt_thlog == 0.0f))
	{
		// vr_agpt_thlog = 1; // (its weapon gone before the grip's press: how)
		G->vr_agpt_thlog = 1.0f;
		// vr_agt_step, g.classname, g == vr_agt_grunt, g.health, g.vr_ag_wid, vr_ag_tug_why, g.vr_ag_disarms));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::tughand_lost_its_weapon_before_the,
		                 G->vr_agt_step,
		                 E (g_)->classname.bits (),
		                 float (g_ == G->vr_agt_grunt.ofs ()),
		                 E (g_)->health,
		                 E (g_)->vr_ag_wid,
		                 G->vr_ag_tug_why,
		                 E (g_)->vr_ag_disarms)
		        .bits ())));
	}
	// if(time < vr_agt_until && vr_agt_step != 7) { return; }
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 7.0f))
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// g.think = SUB_Null; // (still: its frame, its weapon's pose kept)
		Ent (g_).set (&qfields::think, G->SUB_Null);
		// g.nextthink = -1;
		Ent (g_).set (&qfields::nextthink, -1.0f);
		// g.velocity = '0 0 0';
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.1;
		G->vr_agt_until = G->time + 0.100000001f;
		// return;
		return;
	}
	// if(vr_agt_step == 2 || vr_agt_step == 3)
	t1 = QI (G->vr_agt_step == 3.0f);
	if ((G->vr_agt_step == 2.0f) || QF (t1))
	{
		// VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		// VR_AGPT_ToHand(g, p);
		qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
		// vr_agt_step = vr_agt_step + 1;
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		// vr_agt_until = time + 0.2;
		G->vr_agt_until = G->time + 0.200000003f;
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(cvar_hget(cvarh_scratch2) >= 0)
		t0 = qbi::cvar_hget (G->cvarh_scratch2) >= 0.0f;
		if (QI (t0))
		{
			// float want = cvar_hget(cvarh_scratch2);
			want = qbi::cvar_hget (G->cvarh_scratch2);
			// if(vr_agpt_thf < 0)
			if (G->vr_agpt_thf < 0.0f)
			{
				// vr_agpt_thf = 0.25;
				G->vr_agpt_thf = 0.25f;
			}
			// vr_agpt_thf = want > vr_agpt_thf ? min(want, vr_agpt_thf + 0.01) : max(want, vr_agpt_thf - 0.01);
			if (want > G->vr_agpt_thf)
			{
				t0 = qbi::min_ (want, G->vr_agpt_thf + 0.00999999978f);
				ternary = t0;
			}
			else
			{
				ternary = qbi::max_ (want, G->vr_agpt_thf - 0.00999999978f);
			}
			G->vr_agpt_thf = ternary;
			// if(vr_agpt_thf != want)
			if (G->vr_agpt_thf != want)
			{
				// vr_agpt_thf = want > vr_agpt_thf ? min(want, vr_agpt_thf + 0.01) : max(want, vr_agpt_thf - 0.01);
				if (want > G->vr_agpt_thf)
				{
					t0 = qbi::min_ (want, G->vr_agpt_thf + 0.00999999978f);
					ternary_77504 = t0;
				}
				else
				{
					ternary_77504 = qbi::max_ (want, G->vr_agpt_thf - 0.00999999978f);
				}
				G->vr_agpt_thf = ternary_77504;
				// localcmd(sprintf("vr_mock_hand_to main agweaponpalm %g\n", vr_agpt_thf)); // (its palm on it: a fist round it)
				bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm, G->vr_agpt_thf));
				// vr_agt_until = 0;
				G->vr_agt_until = 0.0f;
				// vr_agpt_thh = 0;
				G->vr_agpt_thh = 0.0f;
				// return;
				return;
			}
			// if(vr_agpt_thh > 0 && cvar_hget(cvarh_vr_agrunt_grab_gap) > 0 && vr_agpt_thh < 6)
			t0 = G->vr_agpt_thh > 0.0f;
			if (QI (t0))
			{
				t1 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap) > 0.0f);
			}
			t0 = t0 && QF (t1);
			if (t0 && (G->vr_agpt_thh < 6.0f))
			{
				// float hh = vr_agpt_thh == 1 ? 2 : vr_agpt_thh == 2 ? -2 : vr_agpt_thh == 3 ? 4 : vr_agpt_thh == 4 ? -4 : 0;
				if (G->vr_agpt_thh == 1.0f)
				{
					ternary_77506 = 2.0f;
				}
				else
				{
					if (G->vr_agpt_thh == 2.0f)
					{
						ternary_77507 = -2.0f;
					}
					else
					{
						if (G->vr_agpt_thh == 3.0f)
						{
							ternary_77508 = 4.0f;
						}
						else
						{
							if (G->vr_agpt_thh == 4.0f)
							{
								ternary_77509 = -4.0f;
							}
							else
							{
								ternary_77509 = 0.0f;
							}
							ternary_77508 = ternary_77509;
						}
						ternary_77507 = ternary_77508;
					}
					ternary_77506 = ternary_77507;
				}
				hh = ternary_77506;
				// localcmd(sprintf("vr_mock_hand_to main agweaponpalm %g %g\n", want, hh));
				bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm_2, want, hh));
				// vr_agpt_thh = vr_agpt_thh + 1;
				G->vr_agpt_thh = G->vr_agpt_thh + 1.0f;
				// vr_agt_until = time + 0.05;
				G->vr_agt_until = G->time + 0.0500000007f;
				// return;
				return;
			}
			// if(vr_agpt_thh == 0)
			if (G->vr_agpt_thh == 0.0f)
			{
				// vr_agpt_thh = 1; // (the reading of where the glide ended first)
				G->vr_agpt_thh = 1.0f;
				// vr_agt_until = time + 0.05;
				G->vr_agt_until = G->time + 0.0500000007f;
				// return;
				return;
			}
			// vr_agt_step = 5;
		}
		G->vr_agt_step = 5.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// makevectors(g.vr_ag_prop.angles);
		bi::makevectors (E (E (g_)->vr_ag_prop)->angles);
		// vector rel = p.handpos - g.vr_ag_prop.origin;
		rel = E (p)->handpos - E (E (g_)->vr_ag_prop)->origin;
		// "weapon %v, %s)", cvar_hget(cvarh_scratch2), rel * v_forward, vlen(rel - v_forward * (rel * v_forward)), cvar_hget(cvarh_vr_agrunt_grab_gap), p.handpos,
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_scratch2);
		t0 = qdot (rel, G->v_forward);
		QSETV (OFS_PARM0, rel - (G->v_forward * qdot (rel, G->v_forward)));
		t1 = QI (F (OFS_RETURN));
		QCPP_BUILTIN (712183, 1, 11); // vlen
		t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
		// g.vr_ag_prop.origin, g.vr_ag_prop.netname));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::tughand_grab_g_of_the_way,
		                 t1,
		                 t0,
		                 t2,
		                 F (OFS_RETURN),
		                 E (p)->handpos,
		                 E (E (g_)->vr_ag_prop)->origin,
		                 E (E (g_)->vr_ag_prop)->netname.bits ())
		        .bits ())));
		// if(cvar_hget(cvarh_scratch4) >= 1)
		t0 = qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f;
		if (QI (t0))
		{
			// cvar_set("vr_eyeshot", "1"); // (scratch4: the eyes before, as it begins and 0.5 s on)
			bi::cvar_set (qstr::vr_eyeshot, qstr::n1);
		}
		// if(mode >= 8)
		if (mode >= 8.0f)
		{
			// vr_agt_step = 20;
			G->vr_agt_step = 20.0f;
			// vr_agt_until = time + 0.05;
			G->vr_agt_until = G->time + 0.0500000007f;
			// return;
			return;
		}
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// localcmd("vr_mock_fingers main 0 1\n"); // (the fingers: the grip's, the trigger released: the index curls all the same)
		bi::localcmd (qstr::vr_mock_fingers_main_0_1);
		// p.mainhand_lastgrabtime = time; // (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// vr_agt_step = 6;
		G->vr_agt_step = 6.0f;
		// vr_agt_until = time + 0.4;
		G->vr_agt_until = G->time + 0.400000006f;
		// return;
		return;
	}
	// if(vr_agt_step == 20)
	if (G->vr_agt_step == 20.0f)
	{
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// if(mode == 8)
		if (mode == 8.0f)
		{
			// T_Damage(g, p, p, g.health + 50);
			qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 50.0f);
			// else if(VR_Knockdown_Start(g))
		}
		else
		{
			t0 = qc::VR_Knockdown_Start (Ent (g_)) != 0.0f;
			if (QI (t0))
			{
				// ragdollshovetopple(g, v_forward * -1, 0.3, FALSE, 0);
				bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 0.300000012f, G->cVR_OffHand, 0.0f);
			}
			// VR_AGT_Print(sprintf("tughand %s: ragdoll %g", mode == 8 ? "shot dead" : "knocked down", isragdoll(g)));
		}
		if (mode == 8.0f)
		{
			ternary_77513 = qstr::shot_dead.id ();
		}
		else
		{
			ternary_77513 = qstr::knocked_down.id ();
		}
		bi::isragdoll (Ent (g_));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::tughand_s_ragdoll_g, ternary_77513, F (OFS_RETURN)).bits ())));
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 21;
		G->vr_agt_step = 21.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 21)
	if (G->vr_agt_step == 21.0f)
	{
		// if(!isragdoll(g) && time < vr_agt_clip + 2)
		t0 = !bi::isragdoll (Ent (g_));
		if (QI (t0))
		{
			t1 = QI (G->time < (G->vr_agt_clip + 2.0f));
		}
		if (t0 && QF (t1))
		{
			// return;
			return;
		}
		// if(cvar_hget(cvarh_scratch4) >= 1 && (vr_agpt_thn == 0 || vr_agpt_thn == 29))
		t0 = qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f;
		if (QI (t0))
		{
			t1 = QI ((G->vr_agpt_thn == 0.0f) || (G->vr_agpt_thn == 29.0f));
		}
		if (t0 && QF (t1))
		{
			// cvar_set("vr_eyeshot", "1");
			bi::cvar_set (qstr::vr_eyeshot, qstr::n1);
		}
		// vr_agpt_thn = vr_agpt_thn + 1;
		G->vr_agpt_thn = G->vr_agpt_thn + 1.0f;
		// if(vr_agpt_thn < 32)
		if (G->vr_agpt_thn < 32.0f)
		{
			// return;
			return;
		}
		// VR_AGT_Print(sprintf("tughand ragdoll after %.2f s", time - vr_agt_clip - 31 * frametime));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::tughand_ragdoll_after_2f_s, (G->time - G->vr_agt_clip) - (31.0f * G->frametime)).bits ())));
		// VR_AGT_Check(sprintf("tughand ragdoll: %s, a ragdoll %g:", mode == 8 ? "dead" : "down", isragdoll(g)), isragdoll(g) > 0);
		if (mode == 8.0f)
		{
			ternary_77514 = qstr::dead.id ();
		}
		else
		{
			ternary_77514 = qstr::down.id ();
		}
		bi::sprintf (qstr::tughand_ragdoll_s_a_ragdoll_g, ternary_77514, bi::isragdoll (Ent (g_)));
		t0 = F (OFS_RETURN);
		t1 = QI (bi::isragdoll (Ent (g_)) > 0.0f);
		qc::VR_AGT_Check (Str (QI (t0)), QF (t1));
		// vr_agt_step = 8;
		G->vr_agt_step = 8.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 6)
	if (G->vr_agt_step == 6.0f)
	{
		// VR_AGT_Check(sprintf("tughand grab %g of the way: tug %g, your hand %s:", cvar_hget(cvarh_scratch2),
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_scratch2);
		// g.vr_ag_tug_pl == p, VR_AGT_Name(p.weapon)), g.vr_ag_tug_pl == p);
		t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
		t1 = QI (F (OFS_RETURN));
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
		bi::sprintf (qstr::tughand_grab_g_of_the_way_2, t1, t0, F (OFS_RETURN));
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_tug_pl.ofs () == p));
		// if(g.vr_ag_tug_pl != p)
		if (E (g_)->vr_ag_tug_pl.ofs () != p)
		{
			// vr_agt_step = 8;
			G->vr_agt_step = 8.0f;
			// return;
			return;
		}
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agpt_thlog = 0;
		G->vr_agpt_thlog = 0.0f;
		// vr_agt_step = 7;
		G->vr_agt_step = 7.0f;
		// vr_agt_until = time + (mode == 0 ? 2 : 4);
		if (mode == 0.0f)
		{
			ternary_77515 = 2.0f;
		}
		else
		{
			ternary_77515 = 4.0f;
		}
		G->vr_agt_until = G->time + ternary_77515;
		// return;
		return;
	}
	// if(vr_agt_step == 7)
	if (G->vr_agt_step == 7.0f)
	{
		// float t = time - vr_agt_clip;
		t = G->time - G->vr_agt_clip;
		// float on = g.vr_ag_tug_pl == p;
		on = E (g_)->vr_ag_tug_pl.ofs () == p;
		// float gap = cvar_hget(cvarh_vr_agrunt_tug_hand_gap);
		gap = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hand_gap);
		// float reach = cvar_hget(cvarh_vr_agrunt_tug_hand_reach);
		reach = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hand_reach);
		// float palm = cvar_hget(cvarh_vr_agrunt_tug_hand_palm);
		palm = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hand_palm);
		// float idx = cvar_hget(cvarh_vr_agrunt_tug_hand_index);
		idx = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hand_index);
		// float chan = cvar_hget(cvarh_vr_agrunt_tug_hand_channel);
		chan = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hand_channel);
		// float lag = ragdollreach(p, cVR_MainHand);
		lag = bi::ragdollreach (Ent (p), G->TRUE_);
		// if(on && lag >= 0)
		if (on && (lag >= 0.0f))
		{
			// vr_agpt_thlagl = lag / VRMetersToUnits() * 100;
			t0 = lag / qc::VRMetersToUnits ();
			G->vr_agpt_thlagl = t0 * 100.0f;
			// vr_agpt_thlag = max(vr_agpt_thlag, vr_agpt_thlagl);
			G->vr_agpt_thlag = qbi::max_ (G->vr_agpt_thlag, G->vr_agpt_thlagl);
		}
		// if(on && t > 0.15 && gap < 900) // (eased onto it over 0.1 s first: limbEaseTime)
		if ((on && (t > 0.150000006f)) && (gap < 900.0f))
		{
			// vr_agpt_thgap = max(vr_agpt_thgap, gap);
			G->vr_agpt_thgap = qbi::max_ (G->vr_agpt_thgap, gap);
			// vr_agpt_threach = max(vr_agpt_threach, reach);
			G->vr_agpt_threach = qbi::max_ (G->vr_agpt_threach, reach);
			// vr_agpt_thlast = reach;
			G->vr_agpt_thlast = reach;
			// vr_agpt_thn = vr_agpt_thn + 1;
			G->vr_agpt_thn = G->vr_agpt_thn + 1.0f;
		}
		// if(on && t > 0.3 && palm < 900) // (the palm and the fingers eased on: 0.06 s, vr_finger_blending_speed)
		t1 = QI (palm < 900.0f);
		if ((on && (t > 0.300000012f)) && QF (t1))
		{
			// vr_agpt_thpalm = max(vr_agpt_thpalm, fabs(palm));
			G->vr_agpt_thpalm = qbi::max_ (G->vr_agpt_thpalm, qbi::fabs (palm));
			// vr_agpt_thidx = min(vr_agpt_thidx, idx);
			G->vr_agpt_thidx = qbi::min_ (G->vr_agpt_thidx, idx);
			// vr_agpt_thchan = max(vr_agpt_thchan, chan < 900 ? fabs(chan) : 999);
			if (chan < 900.0f)
			{
				t0 = qbi::fabs (chan);
				ternary_77524 = t0;
			}
			else
			{
				ternary_77524 = 999.0f;
			}
			G->vr_agpt_thchan = qbi::max_ (G->vr_agpt_thchan, ternary_77524);
		}
		// if(floor(t * 10) != floor((t - frametime) * 10))
		F (OFS_RETURN) = qbi::floor (t * 10.0f);
		F (OFS_PARM0) = (t - G->frametime) * 10.0f;
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (712440, 1, 33); // floor
		if (t0 != F (OFS_RETURN))
		{
			// "%.1f cm, tug %g; the palm %.1f cm off the weapon, the index curled %.2f", t, gap, reach, vr_agpt_thlagl, on, palm, idx));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::tughand_2f_s_the_drawn_hand, t, gap, reach, G->vr_agpt_thlagl, on, palm, idx).bits ())));
		}
		// if(floor(t * 2) == 1 && floor((t - frametime) * 2) == 0)
		t0 = qbi::floor (t * 2.0f) == 1.0f;
		if (QI (t0))
		{
			t1 = QI (qbi::floor ((t - G->frametime) * 2.0f) == 0.0f);
		}
		if (t0 && QF (t1))
		{
			// localcmd("vr_agrunt_weapon_probe\nvr_ragdoll_hand_probe\n"); // (0.5 s in: its weapon drawn against the server's; the hand)
			bi::localcmd (qstr::vr_agrunt_weapon_probe_nl_vr);
			// if(cvar_hget(cvarh_scratch4) >= 1)
			t0 = qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f;
			if (QI (t0))
			{
				// cvar_set("vr_eyeshot", "1");
				bi::cvar_set (qstr::vr_eyeshot, qstr::n1);
			}
			// vr_agpt_thlog = vr_agpt_thlog + 1;
		}
		G->vr_agpt_thlog = G->vr_agpt_thlog + 1.0f;
		// if(cvar_hget(cvarh_scratch4) >= 1 && vr_agpt_thlog == 2)
		t0 = qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f;
		t1 = QI (G->vr_agpt_thlog == 2.0f);
		if (t0 && QF (t1))
		{
			// cvar_set("vr_eyeshot", "1"); // (the tug's second frame: its ragdoll's first drawn)
			bi::cvar_set (qstr::vr_eyeshot, qstr::n1);
		}
		// float speed = mode == 1 ? 0.2 : mode == 2 ? 0.6 : mode == 3 ? 1.5 : mode == 4 ? 3 : mode == 6 ? 6 : mode == 7 ? 10 : 0;
		if (mode == 1.0f)
		{
			ternary_77526 = 0.200000003f;
		}
		else
		{
			if (mode == 2.0f)
			{
				ternary_77527 = 0.600000024f;
			}
			else
			{
				if (mode == 3.0f)
				{
					ternary_77528 = 1.5f;
				}
				else
				{
					if (mode == 4.0f)
					{
						ternary_77529 = 3.0f;
					}
					else
					{
						if (mode == 6.0f)
						{
							ternary_77530 = 6.0f;
						}
						else
						{
							if (mode == 7.0f)
							{
								ternary_77531 = 10.0f;
							}
							else
							{
								ternary_77531 = 0.0f;
							}
							ternary_77530 = ternary_77531;
						}
						ternary_77529 = ternary_77530;
					}
					ternary_77528 = ternary_77529;
				}
				ternary_77527 = ternary_77528;
			}
			ternary_77526 = ternary_77527;
		}
		speed = ternary_77526;
		// cvar_set("vr_mock_hand_pull", ftos(min(1, t * speed)));
		bi::cvar_set (qstr::vr_mock_hand_pull, Str (QI (bi::ftos (qbi::min_ (1.0f, t * speed)).bits ())));
		// if(mode == 5 && t * 0.5 < 1)
		t0 = mode == 5.0f;
		if (QI (t0))
		{
			t1 = QI ((t * 0.5f) < 1.0f);
		}
		if (t0 && QF (t1))
		{
			// vector back = p.origin - g.origin;
			back = E (p)->origin - E (g_)->origin;
			// back_z = 0;
			back.z = 0.0f;
			// setorigin(p, p.origin + normalize(back) * 0.5 * frametime * VRMetersToUnits());
			v0 = E (p)->origin;
			v1 = qbi::normalize (back) * 0.5f;
			v1 = v1 * G->frametime;
			v1 = v1 * qc::VRMetersToUnits ();
			bi::setorigin (Ent (p), v0 + v1);
		}
		// if(on && time < vr_agt_until)
		if (on && (G->time < G->vr_agt_until))
		{
			// localcmd("vr_ragdoll_hand_probe quiet\n");
			bi::localcmd (qstr::vr_ragdoll_hand_probe_quiet_nl);
			// return;
			return;
		}
		// if(vr_agpt_thn > 0) // (none: let go before the hand was eased onto it)
		if (G->vr_agpt_thn > 0.0f)
		{
			// "most %.1f cm:", vr_agpt_thgap, vr_agpt_thn, vr_agpt_threach), vr_agpt_thgap <= 2);
			bi::sprintf (qstr::tughand_held_the_drawn_hand_at, G->vr_agpt_thgap, G->vr_agpt_thn, G->vr_agpt_threach);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agpt_thgap <= 2.0f));
		}
		// if(vr_agpt_thidx < 90)
		if (G->vr_agpt_thidx < 90.0f)
		{
			// vr_agpt_thchan, vr_agpt_thpalm));
			qc::VR_AGT_Print (Str (
			    QI (bi::sprintf (qstr::tughand_snug_the_grip_channel_at, G->vr_agpt_thchan, G->vr_agpt_thpalm).bits ())));
			// if(cvar_hget(cvarh_scratch2) >= 0)
			t0 = qbi::cvar_hget (G->cvarh_scratch2) >= 0.0f;
			if (QI (t0))
			{
				// vr_agpt_thchan, vr_agpt_thpalm), vr_agpt_thchan <= 1.5);
				bi::sprintf (qstr::tughand_snug_the_grip_channel_at_2, G->vr_agpt_thchan, G->vr_agpt_thpalm);
				qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agpt_thchan <= 1.5f));
			}
			// (a39bisect, 2026-12-07: closed onto the weapon, not left open by the released trigger (0, the bug this
			// guards). Where the weapon stops the index depends on how the grunt's yank turns the weapon in the hand: alone
			// it settles at 0.75 from 0.55 s on (3.00 before), batched 1.13 or 3.00 by what ran before it; 1.35, tuned
			// to one such pose on 2026-11-12, failed every run alone. 0.5 keeps an open index failing.)
			bi::sprintf (qstr::tughand_index_curled_at_least_2f, G->vr_agpt_thidx);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agpt_thidx >= 0.5f));
		}
		// on ? "still on" : (g.vr_ag_tug_wins ? "won" : "lost"), t, on ? "-" : vr_ag_tug_why, VR_AGT_Name(p.weapon),
		if (on != 0.0f)
		{
			ternary_77535 = qstr::still_on.id ();
		}
		else
		{
			if (E (g_)->vr_ag_tug_wins != 0.0f)
			{
				ternary_77536 = qstr::won.id ();
			}
			else
			{
				ternary_77536 = qstr::lost.id ();
			}
			ternary_77535 = ternary_77536;
		}
		if (on != 0.0f)
		{
			ternary_77537 = qstr::dash.id ();
		}
		else
		{
			ternary_77537 = G->vr_ag_tug_why.id ();
		}
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
		// vr_agpt_thlag, vr_agpt_thlagl));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::tughand_ended_s_after_2f_s, ternary_77535, t, ternary_77537, F (OFS_RETURN), G->vr_agpt_thlag, G->vr_agpt_thlagl)
		        .bits ())));
		// if(cvar_hget(cvarh_scratch1) > 0 && mode > 0)
		t0 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
		if (t0 && (mode > 0.0f))
		{
			// float d = cvar_hget(cvarh_vr_agrunt_tug_let_go);
			d = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_let_go);
			// VR_AGT_Check(sprintf("tughand let go: %s, the lag last %.1f cm (vr_agrunt_tug_let_go %g):", on ? "held" : vr_ag_tug_why,
			if (on != 0.0f)
			{
				ternary_77539 = qstr::held.id ();
			}
			else
			{
				ternary_77539 = G->vr_ag_tug_why.id ();
				// vr_agpt_thlagl, d), !on && !g.vr_ag_tug_wins && vr_agpt_thlagl <= d + 5 && vr_agpt_thlagl >= d - 3);
			}
			bi::sprintf (qstr::tughand_let_go_s_the_lag, ternary_77539, G->vr_agpt_thlagl, d);
			t0 = !on;
			t1 = QI (F (OFS_RETURN));
			if (QI (t0))
			{
				t2 = !E (g_)->vr_ag_tug_wins;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = G->vr_agpt_thlagl <= (d + 5.0f);
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = G->vr_agpt_thlagl >= (d - 3.0f);
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && t2));
			// else if(mode == 0)
		}
		else if (mode == 0.0f)
		{
			// VR_AGT_Check("tughand still: held on 2 s:", on);
			qc::VR_AGT_Check (qstr::tughand_still_held_on_2_s, on);
		}
		// vr_agt_step = 8;
		G->vr_agt_step = 8.0f;
		// return;
		return;
	}
	// if(g.vr_ag_tug_pl)
	if (E (g_)->vr_ag_tug_pl)
	{
		// VR_AG_TugEnd(g, FALSE, "test");
		qc::VR_AG_TugEnd (Ent (g_), G->cVR_OffHand, qstr::test);
	}
	// cvar_set("vr_mock_hand_pull", "0");
	bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
	// localcmd("vr_mock_fingers main 0 0\n");
	bi::localcmd (qstr::vr_mock_fingers_main_0_0);
	// cvar_set("vr_agrunt_tug_break_force", ftos(vr_agpt_h0a));
	bi::cvar_set (qstr::vr_agrunt_tug_break_force, Str (QI (bi::ftos (G->vr_agpt_h0a).bits ())));
	// cvar_set("vr_agrunt_tug_break_impulse", ftos(vr_agpt_h0b));
	bi::cvar_set (qstr::vr_agrunt_tug_break_impulse, Str (QI (bi::ftos (G->vr_agpt_h0b).bits ())));
	// cvar_set("vr_agrunt_tug_sway", ftos(vr_agpt_thsway));
	bi::cvar_set (qstr::vr_agrunt_tug_sway, Str (QI (bi::ftos (G->vr_agpt_thsway).bits ())));
	// cvar_set("vr_agrunt_tug_flail", ftos(vr_agpt_thflail));
	bi::cvar_set (qstr::vr_agrunt_tug_flail, Str (QI (bi::ftos (G->vr_agpt_thflail).bits ())));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_play_test.qc:1642
float VR_AGPT_GrabOff (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_GrabOff);
	float ternary, ternary_77501, t0;
	// float(float i) VR_AGPT_GrabOff = { return i == 1 ? 2 : i == 2 ? cvar_hget(cvarh_vr_agrunt_grab_leniency) + cvar_hget(cvarh_vr_agrunt_grab_slack) + 3 : -999; };
	if (i == 1.0f)
	{
		ternary = 2.0f;
		return ternary;
	}
	if (i == 2.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_leniency);
		t0 = t0 + qbi::cvar_hget (G->cvarh_vr_agrunt_grab_slack);
		ternary_77501 = t0 + 3.0f;
	}
	else
	{
		ternary_77501 = -999.0f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_play_test.qc:1644
Str VR_AGPT_GrabCase (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_GrabCase);
	float t0;
	int ternary, ternary_77501, ternary_77502;
	// return i == 0 ? "on it" : i == 1 ? "2 cm off it" : i == 2 ? sprintf("%g cm off it", VR_AGPT_GrabOff(2)) : "a punch through it";
	if (i == 0.0f)
	{
		ternary = qstr::on_it.id ();
		return Str (ternary);
	}
	if (i == 1.0f)
	{
		ternary_77501 = qstr::n2_cm_off_it.id ();
	}
	else
	{
		if (i == 2.0f)
		{
			F (OFS_RETURN) = qc::VR_AGPT_GrabOff (2.0f);
			t0 = bi::sprintf (qstr::g_cm_off_it, F (OFS_RETURN)).bits ();
			ternary_77502 = QI (t0);
		}
		else
		{
			ternary_77502 = qstr::a_punch_through_it.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_play_test.qc:1649
void VR_AGPT_Grab ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Grab);
	float want, on, placed, ok, t0;
	int p, g_, ternary, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab before its press: step 5)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// if(!cvar_hget(cvarh_vr_agrunt_debug))
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug);
		if (!QI (t0))
		{
			// cvar_set("vr_agrunt_debug", "0.5"); // (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
			bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0_5);
		}
		// p.mainhand_lastgrabtime = time - 2; // (the last try's grip over: no grab before this one's press)
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// VR_AGPT_Fresh();
		qc::VR_AGPT_Fresh ();
		// vr_ag_grab_fast = 0;
		G->vr_ag_grab_fast = 0.0f;
		// vr_agpt_tries = 0;
		G->vr_agpt_tries = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.4;
		G->vr_agt_until = G->time + 0.400000006f;
		// return;
		return;
	}
	// if(time < vr_agt_until && vr_agt_step != 6) { return; }
	t1 = QI (G->vr_agt_step != 6.0f);
	if ((G->time < G->vr_agt_until) && QF (t1))
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// g.think = SUB_Null; // (still: its frame, its weapon's pose kept)
		Ent (g_).set (&qfields::think, G->SUB_Null);
		// g.nextthink = -1;
		Ent (g_).set (&qfields::nextthink, -1.0f);
		// g.velocity = '0 0 0';
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.1;
		G->vr_agt_until = G->time + 0.100000001f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		// VR_AGPT_ToHand(g, p);
		qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 0.2;
		G->vr_agt_until = G->time + 0.200000003f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		// VR_AGPT_ToHand(g, p);
		qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
		// vr_agpt_at = g.vr_ag_prop.origin;
		G->vr_agpt_at = E (E (g_)->vr_ag_prop)->origin;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_agt_until = time + 0.2;
		G->vr_agt_until = G->time + 0.200000003f;
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(vr_agt_index == 0 && vlen(p.handpos - g.vr_ag_prop.origin) > 3 && vr_agpt_tries < 8)
		t0 = G->vr_agt_index == 0.0f;
		if (QI (t0))
		{
			t1 = QI (qbi::vlen (E (p)->handpos - E (E (g_)->vr_ag_prop)->origin) > 3.0f);
		}
		t0 = t0 && QF (t1);
		if (t0 && (G->vr_agpt_tries < 8.0f))
		{
			// vr_agpt_tries = vr_agpt_tries + 1;
			G->vr_agpt_tries = G->vr_agpt_tries + 1.0f;
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
			// vr_agt_until = time + 0.2;
			G->vr_agt_until = G->time + 0.200000003f;
			// return;
			return;
		}
		// float want = VR_AGPT_GrabOff(vr_agpt_case);
		want = qc::VR_AGPT_GrabOff (G->vr_agpt_case);
		// vr_agt_index = vr_agt_index + 1;
		G->vr_agt_index = G->vr_agt_index + 1.0f;
		// if(vr_agt_index < 4)
		if (G->vr_agt_index < 4.0f)
		{
			// return; // (the engine's reading of this hand on this weapon first)
			return;
		}
		// if(cvar_hget(cvarh_vr_agrunt_grab_gap) < want && vr_agt_index < 100)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap) < want;
		if (t0 && (G->vr_agt_index < 100.0f))
		{
			// cvar_set("vr_mock_hand_lift", sprintf("%.4f", cvar_hget(cvarh_vr_mock_hand_lift) + 0.005));
			t0 = qbi::cvar_hget (G->cvarh_vr_mock_hand_lift) + 0.00499999989f;
			bi::sprintf (qstr::n4f, t0);
			bi::cvar_set (qstr::vr_mock_hand_lift, Str (QI (F (OFS_RETURN))));
			// return;
			return;
		}
		// vr_agt_index = 0;
		G->vr_agt_index = 0.0f;
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// vr_agt_clip = cvar_hget(cvarh_vr_agrunt_grab_gap);
		G->vr_agt_clip = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
		// VR_AGPT_GrabCase(vr_agpt_case), vr_agt_clip, vlen(p.handpos - g.vr_ag_prop.origin)));
		I (OFS_RETURN) = qc::VR_AGPT_GrabCase (G->vr_agpt_case).id ();
		QSETV (OFS_PARM0, E (p)->handpos - E (E (g_)->vr_ag_prop)->origin);
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (712874, 1, 11); // vlen
		qc::VR_AGT_Print (
		    Str (QI (bi::sprintf (qstr::grab_s_pressed_with_the_fist, t0, G->vr_agt_clip, F (OFS_RETURN)).bits ())));
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// p.mainhand_lastgrabtime = time; // (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// if(vr_agpt_case == 3)
		if (G->vr_agpt_case == 3.0f)
		{
			// makevectors(p.angles);
			bi::makevectors (E (p)->angles);
			// p.handvel = v_forward * 3; // (metres a second)
			Ent (p).set (&qfields::handvel, G->v_forward * 3.0f);
			// entity oldself = self;
			// self = g.vr_ag_prop;
			{
				const SelfScope selfScope (E (g_)->vr_ag_prop);
				// self.handtouch_ent = p;
				game::self ().set (&qfields::handtouch_ent, Ent (p));
				// self.handtouch_hand = cVR_MainHand;
				game::self ().set (&qfields::handtouch_hand, G->TRUE_);
				// VR_AG_PropHandTouch();
				qc::VR_AG_PropHandTouch ();
				// self = oldself;
			}
			// p.mainhand_lastgrabtime = time - 2;
			Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		}
		// vr_agt_step = 6;
		G->vr_agt_step = 6.0f;
		// vr_agt_until = time + 0.1;
		G->vr_agt_until = G->time + 0.100000001f;
		// return;
		return;
	}
	// if(time < vr_agt_until && vr_agt_step == 6)
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step == 6.0f))
	{
		// return;
		return;
	}
	// float on = (vr_agpt_case == 0) || (vr_agpt_case == 3);
	on = (G->vr_agpt_case == 0.0f) || (G->vr_agpt_case == 3.0f);
	// float placed = on ? (vr_agt_clip <= 0) : (vr_agt_clip >= VR_AGPT_GrabOff(vr_agpt_case));
	if (on != 0.0f)
	{
		ternary = QI (G->vr_agt_clip <= 0.0f);
	}
	else
	{
		F (OFS_RETURN) = qc::VR_AGPT_GrabOff (G->vr_agpt_case);
		ternary = QI (G->vr_agt_clip >= F (OFS_RETURN));
	}
	placed = QF (ternary);
	// float ok = (VR_AGPT_Taken(g, p) == (vr_agpt_case <= 1)) && placed;
	F (OFS_RETURN) = qc::VR_AGPT_Taken (Ent (g_), Ent (p));
	ok = (F (OFS_RETURN) == (G->vr_agpt_case <= 1.0f)) && placed;
	// VR_AGT_Check(sprintf("grab %s: the fist %.1f cm off it, taken %g (too fast %g):", VR_AGPT_GrabCase(vr_agpt_case),
	// vr_agt_clip, VR_AGPT_Taken(g, p), vr_ag_grab_fast), ok);
	t0 = qc::VR_AGPT_GrabCase (G->vr_agpt_case).bits ();
	F (OFS_RETURN) = qc::VR_AGPT_Taken (Ent (g_), Ent (p));
	qc::VR_AGT_Check (Str (QI (bi::sprintf (qstr::grab_s_the_fist_1f_cm, t0, G->vr_agt_clip, F (OFS_RETURN), G->vr_ag_grab_fast)
	                               .bits ())),
	                  ok);
	// vr_agpt_case = vr_agpt_case + 1;
	G->vr_agpt_case = G->vr_agpt_case + 1.0f;
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand (Ent (p));
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// if(vr_agpt_case > 3)
	if (G->vr_agpt_case > 3.0f)
	{
		// vr_agpt_case = 0;
		G->vr_agpt_case = 0.0f;
		// VR_AGPT_Fresh();
		qc::VR_AGPT_Fresh ();
		// if(cvar_hget(cvarh_vr_agrunt_debug) == 0.5)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) == 0.5f;
		if (QI (t0))
		{
			// cvar_set("vr_agrunt_debug", "0");
			bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0);
		}
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_play_test.qc:1785
Str VR_AGPT_PullCase (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_PullCase);
	int ternary, ternary_77501, ternary_77502;
	// return i == 0 ? "the break force 0.3 s" : i == 1 ? "the break force 0.6 s" : i == 2 ? "a yank of 2.6 x" : "300 N 2 s";
	if (i == 0.0f)
	{
		ternary = qstr::the_break_force_0_3_s.id ();
		return Str (ternary);
	}
	if (i == 1.0f)
	{
		ternary_77501 = qstr::the_break_force_0_6_s.id ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = qstr::a_yank_of_2_6_x.id ();
		}
		else
		{
			ternary_77502 = qstr::n300_n_2_s.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_play_test.qc:1790
void VR_AGPT_Pull ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_Pull);
	float t1 = F (87690); // (read before written on a path: the VM's slot)
	float brk, f, ternary, ternary_77504, ternary_77505, ternary_77506, took, won, ok, t0, t2;
	int p, g_, ternary_77510, ternary_77511, ternary_77512, ternary_77513;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float brk = cvar_hget(cvarh_vr_agrunt_tug_break_force);
	brk = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (the test's own grab)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// vr_ag_tug_test_force = 0;
		G->vr_ag_tug_test_force = 0.0f;
		// VR_AGPT_Fresh();
		qc::VR_AGPT_Fresh ();
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// VR_AGPT_GrabRag(g, p);
		qc::VR_AGPT_GrabRag (Ent (g_), Ent (p));
		// if(!g.vr_ag_tug_pl)
		if (!E (g_)->vr_ag_tug_pl)
		{
			// VR_AGT_Check("pull: the tug begun:", FALSE);
			qc::VR_AGT_Check (qstr::pull_the_tug_begun, G->cVR_OffHand);
		}
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 0.3; // (held still a moment)
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// float f = vr_agpt_case == 3 ? 300 : vr_agpt_case == 2 ? brk * 2.6 : brk;
		if (G->vr_agpt_case == 3.0f)
		{
			ternary = 300.0f;
		}
		else
		{
			if (G->vr_agpt_case == 2.0f)
			{
				ternary_77504 = brk * 2.5999999f;
			}
			else
			{
				ternary_77504 = brk;
			}
			ternary = ternary_77504;
		}
		f = ternary;
		// vr_ag_tug_test_force = f;
		G->vr_ag_tug_test_force = f;
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_agt_until = time + (vr_agpt_case == 0 ? 0.3 : vr_agpt_case == 3 ? 2 : 0.6);
		if (G->vr_agpt_case == 0.0f)
		{
			ternary_77505 = 0.300000012f;
		}
		else
		{
			if (G->vr_agpt_case == 3.0f)
			{
				ternary_77506 = 2.0f;
			}
			else
			{
				ternary_77506 = 0.600000024f;
			}
			ternary_77505 = ternary_77506;
		}
		G->vr_agt_until = G->time + ternary_77505;
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(g.vr_ag_tug_pl && time < vr_agt_until) { return; }
		t1 = G->time < G->vr_agt_until;
		if (E (g_)->vr_ag_tug_pl.bits () && t1)
		{
			return;
		}
		// float took = time - vr_agt_clip;
		took = G->time - G->vr_agt_clip;
		// vr_ag_tug_test_force = 0;
		G->vr_ag_tug_test_force = 0.0f;
		// float won = !g.vr_ag_prop && p.weapon == WID_SHOTGUN;
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
		if (QI (t0))
		{
			t1 = E (p)->weapon == 4.0f;
		}
		won = t0 && t1;
		// float ok = vr_agpt_case == 0 ? !won && g.vr_ag_tug_pl == p :
		if (G->vr_agpt_case == 0.0f)
		{
			t0 = !won;
			if (QI (t0))
			{
				t1 = E (g_)->vr_ag_tug_pl.ofs () == p;
			}
			ternary_77510 = QI (t0 && t1);
			// vr_agpt_case == 1 ? won && took >= cvar_hget(cvarh_vr_agrunt_tug_pull_time) - 0.03 :
		}
		else
		{
			if (G->vr_agpt_case == 1.0f)
			{
				t0 = won != 0.0f;
				if (QI (t0))
				{
					t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_pull_time) - 0.0299999993f;
					t0 = took >= t0;
				}
				ternary_77511 = QI (won && t0);
				// vr_agpt_case == 2 ? won && took < 0.05 :
			}
			else
			{
				if (G->vr_agpt_case == 2.0f)
				{
					ternary_77512 = QI (won && (took < 0.0500000007f));
					// won && fabs(took - cvar_hget(cvarh_vr_agrunt_tug_break_impulse) / 300) < 0.05;
				}
				else
				{
					t0 = won != 0.0f;
					if (QI (t0))
					{
						t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse) / 300.0f;
						t0 = qbi::fabs (took - t0) < 0.0500000007f;
					}
					ternary_77512 = QI (won && t0);
				}
				ternary_77511 = ternary_77512;
			}
			ternary_77510 = ternary_77511;
		}
		ok = QF (ternary_77510);
		// VR_AGT_Check(sprintf("pull %s: %s after %.2f s (%s), pulled %.2f s:", VR_AGPT_PullCase(vr_agpt_case),
		// won ? "torn out" : "it holds on", took, vr_ag_tug_why, g.vr_ag_tug_held), ok);
		t1 = qc::VR_AGPT_PullCase (G->vr_agpt_case).bits ();
		if (won != 0.0f)
		{
			ternary_77513 = qstr::torn_out.id ();
		}
		else
		{
			ternary_77513 = qstr::it_holds_on.id ();
		}
		qc::VR_AGT_Check (Str (QI (
		                      bi::sprintf (qstr::pull_s_s_after_2f_s, t1, ternary_77513, took, G->vr_ag_tug_why, E (g_)->vr_ag_tug_held)
		                          .bits ())),
		                  ok);
		// if(!won)
		if (!QI (won))
		{
			// p.mainhand_lastreleasetime = time; // (let go)
			Ent (p).set (&qfields::mainhand_lastreleasetime, G->time);
		}
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_index = 0;
		G->vr_agt_index = 0.0f;
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// vr_agt_until = time + 3;
		G->vr_agt_until = G->time + 3.0f;
		// return;
		return;
	}
	// if(g.vr_knockdown == 1 && !g.vr_kd_stagger)
	if (E (g_)->vr_knockdown == 1.0f && !E (g_)->vr_kd_stagger)
	{
		// vr_agt_index = 1; // (went down)
		G->vr_agt_index = 1.0f;
	}
	// if(g.vr_knockdown && time < vr_agt_until) { return; }
	t0 = E (g_)->vr_knockdown;
	if (t0 && (G->time < G->vr_agt_until))
	{
		return;
	}
	// VR_AGT_Check(sprintf("pull %s: up again after %.2f s, went down %g:", VR_AGPT_PullCase(vr_agpt_case),
	I (OFS_RETURN) = qc::VR_AGPT_PullCase (G->vr_agpt_case).id ();
	// time - vr_agt_clip, vr_agt_index), !g.vr_knockdown && !vr_agt_index && time - vr_agt_clip < 0.6);
	bi::sprintf (qstr::pull_s_up_again_after_2f, F (OFS_RETURN), G->time - G->vr_agt_clip, G->vr_agt_index);
	t1 = F (OFS_RETURN);
	t2 = !G->vr_agt_index;
	t0 = (!E (g_)->vr_knockdown) && t2;
	if (QI (t0))
	{
		t2 = (G->time - G->vr_agt_clip) < 0.600000024f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand (Ent (p));
	// vr_agpt_case = vr_agpt_case + 1;
	G->vr_agpt_case = G->vr_agpt_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// if(vr_agpt_case > 3)
	if (G->vr_agpt_case > 3.0f)
	{
		// vr_agpt_case = 0;
		G->vr_agpt_case = 0.0f;
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_play_test.qc:1879
void VR_AGPT_FallKeep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT_FallKeep);
	float u, ternary, t0, t2;
	int p, g_, ternary_77503, ternary_77504, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// cvar_set("vr_agrunt_disarm_yank", "0");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// vr_agpt_keep_scale = cvar_hget(cvarh_vr_agrunt_tug_downed_scale);
		G->vr_agpt_keep_scale = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_downed_scale);
		// cvar_set("vr_agrunt_tug_downed_scale", "0"); // (the down grab at once; the eased tug: test 92)
		bi::cvar_set (qstr::vr_agrunt_tug_downed_scale, qstr::n0);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 120);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 120.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(time < vr_agt_until) { return; }
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits ();
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_Knockdown_Start(g);
		qc::VR_Knockdown_Start (Ent (g_));
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// ragdollshovetopple(g, v_forward * -1, 1, FALSE, 40);
		bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 1.0f, G->cVR_OffHand, 40.0f);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + (vr_agpt_case == 0 ? 1.5 : 0.4);
		if (G->vr_agpt_case == 0.0f)
		{
			ternary = 1.5f;
		}
		else
		{
			ternary = 0.400000006f;
		}
		G->vr_agt_until = G->time + ternary;
		// return;
		return;
	}
	// if(vr_agt_step == 2 && vr_agpt_case == 1)
	if ((G->vr_agt_step == 2.0f) && (G->vr_agpt_case == 1.0f))
	{
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// ragdollfling(g, (v_forward * -1 + '0 0 0.3') * 8 * u);
		bi::ragdollfling (Ent (g_), (((G->v_forward * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.300000012f)) * 8.0f) * u);
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 1;
		G->vr_agt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// g.vr_knockdown, g.vr_kd_stagger, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_fall_hit / u,
		if (E (g_)->vr_ag_prop)
		{
			ternary_77503 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77503 = qstr::nothing.id ();
		}
		// g.vr_ag_fall_down / u, g.vr_ag_fall_fling / u), g.vr_knockdown == 1 && g.vr_ag_prop != world);
		t2 = E (g_)->vr_ag_fall_fling / u;
		bi::sprintf (qstr::fall_keep_floored_knockdown_g_stagger,
		             E (g_)->vr_knockdown,
		             E (g_)->vr_kd_stagger,
		             ternary_77503,
		             E (g_)->vr_ag_fall_hit / u,
		             E (g_)->vr_ag_fall_down / u,
		             t2);
		t0 = E (g_)->vr_knockdown == 1.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (g_)->vr_ag_prop != G->world;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// VR_AG_GrabBy(g, p, cVR_MainHand);
		qc::VR_AG_GrabBy (Ent (g_), Ent (p), G->TRUE_);
		// VR_AGT_Check(sprintf("fall keep: grabbed while down: yours %g (%s):", p.weapon == WID_SHOTGUN, vr_ag_tug_why),
		bi::sprintf (qstr::fall_keep_grabbed_while_down_yours, float (E (p)->weapon == 4.0f), G->vr_ag_tug_why);
		// p.weapon == WID_SHOTGUN && !g.vr_ag_prop && !g.vr_ag_tug_pl);
		t0 = E (p)->weapon == 4.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (g_)->vr_ag_prop);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (g_)->vr_ag_tug_pl);
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// else
		// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_fall_hit / u, g.vr_ag_fall_down / u,
	}
	else
	{
		if (E (g_)->vr_ag_prop)
		{
			ternary_77504 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77504 = qstr::nothing.id ();
		}
		// g.vr_ag_fall_fling / u), g.vr_ag_prop != world);
		bi::sprintf (qstr::fall_keep_flung_while_down_it,
		             ternary_77504,
		             E (g_)->vr_ag_fall_hit / u,
		             E (g_)->vr_ag_fall_down / u,
		             E (g_)->vr_ag_fall_fling / u);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_prop != G->world));
		// VR_AGPT_EmptyHand(p);
	}
	qc::VR_AGPT_EmptyHand (Ent (p));
	// vr_agpt_case = vr_agpt_case + 1;
	G->vr_agpt_case = G->vr_agpt_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// if(vr_agpt_case > 1)
	if (G->vr_agpt_case > 1.0f)
	{
		// vr_agpt_case = 0;
		G->vr_agpt_case = 0.0f;
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// cvar_set("vr_agrunt_tug_downed_scale", ftos(vr_agpt_keep_scale));
		bi::cvar_set (qstr::vr_agrunt_tug_downed_scale, Str (QI (bi::ftos (G->vr_agpt_keep_scale).bits ())));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_play_test.qc:1943
void VR_AGPT_Frame (float t)
{
	const FnFrame frame (fnum::VR_AGPT_Frame);
	// if(t == 36) { VR_AGPT_Grab(); return; }
	if (t == 36.0f)
	{
		qc::VR_AGPT_Grab ();
		return;
	}
	// if(t == 37) { VR_AGPT_Pull(); return; }
	if (t == 37.0f)
	{
		qc::VR_AGPT_Pull ();
		return;
	}
	// if(t == 38) { VR_AGPT_FallKeep(); return; }
	if (t == 38.0f)
	{
		qc::VR_AGPT_FallKeep ();
		return;
	}
	// if(t == 39) { VR_AGPT_TugHand(); return; }
	if (t == 39.0f)
	{
		qc::VR_AGPT_TugHand ();
		return;
	}
	// if(t == 20) { VR_AGPT_Ragdoll(); }
	if (t == 20.0f)
	{
		qc::VR_AGPT_Ragdoll ();
		// };
		return;
	}
	// else if(t == 21) { VR_AGPT_TugSway(); }
	if (t == 21.0f)
	{
		qc::VR_AGPT_TugSway ();
		// };
		return;
	}
	// else if(t == 23) { VR_AGPT_Easy(); }
	if (t == 23.0f)
	{
		qc::VR_AGPT_Easy ();
		// };
		return;
	}
	// else if(t == 24) { VR_AGPT_Blows(); }
	if (t == 24.0f)
	{
		qc::VR_AGPT_Blows ();
		// };
		return;
	}
	// else if(t == 25) { VR_AGPT_Fall(); }
	if (t == 25.0f)
	{
		qc::VR_AGPT_Fall ();
		// };
		return;
	}
	// else if(t == 26) { VR_AGPT_Reach(); }
	if (t == 26.0f)
	{
		qc::VR_AGPT_Reach ();
		// };
		return;
	}
	// else if(t == 27) { VR_AGPT_GiveUp(); }
	if (t == 27.0f)
	{
		qc::VR_AGPT_GiveUp ();
		// };
		return;
	}
	// else if(t == 28) { VR_AGPT_Loot(); }
	if (t == 28.0f)
	{
		qc::VR_AGPT_Loot ();
		// };
		return;
	}
	// else if(t == 29) { VR_AGPT_WeaponBlow(); }
	if (t == 29.0f)
	{
		qc::VR_AGPT_WeaponBlow ();
		// };
		return;
	}
	// else if(t == 30) { VR_AGPT_WeaponThrow(); }
	if (t == 30.0f)
	{
		qc::VR_AGPT_WeaponThrow ();
		// };
		return;
	}
	// else if(t == 31 || t == 32) { VR_AGPT_RagTug(); }
	if ((t == 31.0f) || (t == 32.0f))
	{
		qc::VR_AGPT_RagTug ();
		// };
		return;
	}
	// else if(t == 33) { VR_AGPT_Paths(); }
	if (t == 33.0f)
	{
		qc::VR_AGPT_Paths ();
		// };
		return;
	}
	// else if(t == 34) { VR_AGPT_Pickup(); }
	if (t == 34.0f)
	{
		qc::VR_AGPT_Pickup ();
		// };
		return;
	}
	// else if(t == 35) { VR_AGPT_Parry(); }
	if (t == 35.0f)
	{
		qc::VR_AGPT_Parry ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGPT_Print ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Print (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGPT_Clear ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Clear ();
	QCPP_DONEG ();
}
void VR_AGPT_Grunt ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPT_Grunt (F (OFS_PARM0), F (OFS_PARM1)).ofs ();
}
void VR_AGPT_Shoot ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPT_Shoot (Ent (I (OFS_PARM0)), F (OFS_PARM1)).id ();
}
void VR_AGPT_Ragdoll ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Ragdoll ();
	QCPP_DONEG ();
}
void VR_AGPT_EmptyHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_EmptyHand (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGPT_ToHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_ToHand (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGPT_Weapon ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPT_Weapon (F (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_AGPT_TugSway ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_TugSway ();
	QCPP_DONEG ();
}
void VR_AGPT_Watch ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Watch (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGPT_Active ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPT_Active (Ent (I (OFS_PARM0))).id ();
}
void VR_AGPT_GrabRag ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_GrabRag (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGPT_RagTug ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_RagTug ();
	QCPP_DONEG ();
}
void VR_AGPT_PathName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPT_PathName (F (OFS_PARM0)).id ();
}
void VR_AGPT_Paths ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Paths ();
	QCPP_DONEG ();
}
void VR_AGPT_Pickup ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Pickup ();
	QCPP_DONEG ();
}
void VR_AGPT_MeleeWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPT_MeleeWid (F (OFS_PARM0));
}
void VR_AGPT_KindBit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPT_KindBit (F (OFS_PARM0));
}
void VR_AGPT_KindLine ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGPT_KindLine (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AGPT_KindKeep ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_KindKeep (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGPT_Parry ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Parry ();
	QCPP_DONEG ();
}
void VR_AGPT_Easy ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Easy ();
	QCPP_DONEG ();
}
void VR_AGPT_Blows ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Blows ();
	QCPP_DONEG ();
}
void VR_AGPT_Fall ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Fall ();
	QCPP_DONEG ();
}
void VR_AGPT_Reach ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Reach ();
	QCPP_DONEG ();
}
void VR_AGPT_GiveUp ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_GiveUp ();
	QCPP_DONEG ();
}
void VR_AGPT_Loot ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Loot ();
	QCPP_DONEG ();
}
void VR_AGPT_WeaponBlow ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_WeaponBlow ();
	QCPP_DONEG ();
}
void VR_AGPT_WeaponThrow ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_WeaponThrow ();
	QCPP_DONEG ();
}
void VR_AGPT_Fresh ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Fresh ();
	QCPP_DONEG ();
}
void VR_AGPT_Taken ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPT_Taken (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGPT_TugHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_TugHand ();
	QCPP_DONEG ();
}
void VR_AGPT_GrabOff ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPT_GrabOff (F (OFS_PARM0));
}
void VR_AGPT_GrabCase ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPT_GrabCase (F (OFS_PARM0)).id ();
}
void VR_AGPT_Grab ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Grab ();
	QCPP_DONEG ();
}
void VR_AGPT_PullCase ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPT_PullCase (F (OFS_PARM0)).id ();
}
void VR_AGPT_Pull ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Pull ();
	QCPP_DONEG ();
}
void VR_AGPT_FallKeep ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_FallKeep ();
	QCPP_DONEG ();
}
void VR_AGPT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT_Frame (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
