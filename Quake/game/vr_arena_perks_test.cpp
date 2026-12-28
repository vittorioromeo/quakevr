// vr_arena_perks_test.cpp -- the game code of QuakeC's vr_arena_perks_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_arena.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_arena_perks_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int ar_slot = 4240;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_APK_CvarName = 21545;
constexpr int VR_APK_Save = 21546;
constexpr int VR_APK_Restore = 21547;
constexpr int VR_APK_SetDefaults = 21548;
constexpr int VR_APK_Check = 21549;
constexpr int VR_APK_End = 21550;
constexpr int VR_APK2_CardBits = 21551;
constexpr int VR_APK_BadCard = 21552;
constexpr int VR_APK2_OfferChecks = 21553;
constexpr int VR_APK2_PickChecks = 21554;
constexpr int VR_APK2_Begin = 21555;
constexpr int VR_APK2_Frame = 21556;
constexpr int VR_APK1_Pool = 21557;
constexpr int VR_APK1_State = 21558;
constexpr int VR_APK1_Run = 21559;
constexpr int VR_APK3_Save = 21560;
constexpr int VR_APK3_Restore = 21561;
constexpr int VR_APK_Near = 21562;
constexpr int VR_APK3_Kill = 21563;
constexpr int VR_APK3_Off = 21564;
constexpr int VR_APK3_Quad = 21565;
constexpr int VR_APK3_QuadLate = 21566;
constexpr int VR_APK3_Feed = 21567;
constexpr int VR_APK3_Snap = 21568;
constexpr int VR_APK3_Iron = 21569;
constexpr int VR_APK3_Wind = 21570;
constexpr int VR_APK3_Quart = 21571;
constexpr int VR_APK3_Spoils = 21572;
constexpr int VR_APK_CountEnts = 21573;
constexpr int VR_APK3_NoField = 21574;
constexpr int VR_APK3_Begin = 21575;
constexpr int VR_APK3_Frame = 21576;
constexpr int VR_APK4_KillOne = 21577;
constexpr int VR_APK4_Begin = 21578;
constexpr int VR_APK4_OfferChecks = 21579;
constexpr int VR_APK4_Frame = 21580;
constexpr int VR_APK5_Begin = 21581;
constexpr int VR_APK5_Still = 21582;
constexpr int VR_APK5_Frame = 21583;
constexpr int VR_ARENA_PERKS_Test_Frame = 21584;
constexpr int VR_ARK_HoldThink = 20714;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_boss_wave_s_clear_offers {75025}; // "a boss wave's clear offers three cards"
constexpr game::StrImm a_boss_wave_s_clear_offers_2 {75106}; // "a boss wave's clear offers all the cards it says"
constexpr game::StrImm a_fresh_run_counts_no_perk {75058}; // "a fresh run counts no perk taken"
constexpr game::StrImm a_fresh_run_has_taken_no {75057}; // "a fresh run has taken no perk"
constexpr game::StrImm a_fresh_run_may_offer_every {75059}; // "a fresh run may offer every perk in the pool"
constexpr game::StrImm a_later_boss_turns_to_another {75029}; // "a later boss turns to another three"
constexpr game::StrImm a_later_boss_wave_offers_again {75125}; // "a later boss wave offers again"
constexpr game::StrImm a_new_offer_replaces_the_cards {75031}; // "a new offer replaces the cards open, it does not add to them"
constexpr game::StrImm a_perk_already_taken_is_not {75064}; // "a perk already taken is not offered again"
constexpr game::StrImm a_perk_can_be_taken {75060}; // "a perk can be taken"
constexpr game::StrImm a_perk_not_taken_still_may {75065}; // "a perk not taken still may be offered"
constexpr game::StrImm a_perk_this_run_took_is {75033}; // "a perk this run took is not offered again"
constexpr game::StrImm a_pick_past_the_last_card {75038}; // "a pick past the last card takes nothing"
constexpr game::StrImm a_run_that_took_every_perk {75037}; // "a run that took every perk is offered nothing"
constexpr game::StrImm a_run_that_took_every_perk_2 {75066}; // "a run that took every perk has nothing left to offer"
constexpr game::StrImm an_offer_standing_takes_nothing_by {75028}; // "an offer standing takes nothing by itself"
constexpr game::StrImm and_a_second_pick_of_the {75045}; // "and a second pick of the same offer takes nothing"
constexpr game::StrImm and_an_ordinary_wave_clear_still {75100}; // "and an ordinary wave clear still offers nothing"
constexpr game::StrImm and_exactly_one_perk_the_choice {75042}; // "and exactly one perk: the choice is one of three"
constexpr game::StrImm and_it_is_a_new_offer {75032}; // "and it is a new offer for the panel (placed in front again)"
constexpr game::StrImm and_it_is_exactly_the_one {75121}; // "and it is exactly the one the player picked"
constexpr game::StrImm and_it_is_the_shipped_quad {75075}; // "and it is the shipped quad the arena borrows"
constexpr game::StrImm and_it_lasts_2_seconds_no {75074}; // "and it lasts 2 seconds, no longer"
constexpr game::StrImm and_it_still_offers_three {75034}; // "and it still offers three"
constexpr game::StrImm and_leaves_the_offer_open {75039}; // "and leaves the offer open"
constexpr game::StrImm and_never_a_perk_this_run {75126}; // "and never a perk this run already took"
constexpr game::StrImm and_nothing_was_taken_by_itself {75136}; // "and nothing was taken by itself"
constexpr game::StrImm and_that_perk_alone {75140}; // "and that perk alone"
constexpr game::StrImm and_the_cards_are_gone {75123}; // "and the cards are gone"
constexpr game::StrImm and_the_next_wave_came_after {75144}; // "and the next wave came after it"
constexpr game::StrImm and_the_offer_is_open_for {75026}; // "and the offer is open for the panel to show"
constexpr game::StrImm and_the_rest_after_the_clear {75132}; // "and the rest after the clear still to run"
constexpr game::StrImm and_the_run_holds_exactly_one {75063}; // "and the run holds exactly one"
constexpr game::StrImm and_the_wave_s_drops_keep {75109}; // "and the wave's drops keep the item points they had"
constexpr game::StrImm arena_cards {75148}; // "arena_cards"
constexpr game::StrImm arena_cards_g_cards_shown_after {75133}; // "arena_cards: %g cards shown after wave %g, %g s of rest h..."
constexpr game::StrImm arena_cards_jumping_to_the_first {75129}; // "arena_cards: jumping to the first boss wave\n"
constexpr game::StrImm arena_full {75147}; // "arena_full"
constexpr game::StrImm arena_full_driving_this_map_s {75111}; // "arena_full: driving this map's arena to its first boss wa..."
constexpr game::StrImm arena_perks {75146}; // "arena_perks"
constexpr game::StrImm arena_perks_test_g_begin_nl {75149}; // "arena_perks: test %g begin\n"
constexpr game::StrImm arena_perks_test_stopped_nl {75145}; // "arena_perks: test stopped\n"
constexpr game::StrImm at_least_one_perk_is_offered {75053}; // "at least one perk is offered"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm every_card_shows_a_real_item {75107}; // "every card shows a real item's model and offers its own perk"
constexpr game::StrImm every_card_shows_a_shipped_item {75116}; // "every card shows a shipped item's model and offers its ow..."
constexpr game::StrImm every_perk_is_named_described_and {75050}; // "every perk is named, described, and wears a model no othe..."
constexpr game::StrImm every_perk_s_card_has_a {75051}; // "every perk's card has a colour no other card has, and tex..."
constexpr game::StrImm feeder_a_kill_restores_5_health {75080}; // "Feeder: a kill restores 5 health"
constexpr game::StrImm feeder_and_no_more_than_once {75081}; // "Feeder: and no more than once a second"
constexpr game::StrImm feeder_never_past_what_health_tops {75084}; // "Feeder: never past what health tops at"
constexpr game::StrImm feeder_once_its_second_is_past {75083}; // "Feeder: once its second is past a kill restores 5 again"
constexpr game::StrImm feeder_the_next_kill_waits_for {75082}; // "Feeder: the next kill waits for its second"
constexpr game::StrImm iron_skin_green_armour_is_worth {75088}; // "Iron Skin: green armour is worth 125, not 100"
constexpr game::StrImm iron_skin_never_more_than_25 {75091}; // "Iron Skin: never more than 25 past what the armour is worth"
constexpr game::StrImm iron_skin_red_armour_is_worth {75090}; // "Iron Skin: red armour is worth 225, not 200"
constexpr game::StrImm iron_skin_yellow_armour_is_worth {75089}; // "Iron Skin: yellow armour is worth 175, not 150"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n24 {60788}; // "24"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n9 {62970}; // "9"
constexpr game::StrImm neck_snapper_a_foe_beheaded_by {75087}; // "Neck Snapper: a foe beheaded by someone who is not a play..."
constexpr game::StrImm neck_snapper_a_foe_beheaded_restores {75085}; // "Neck Snapper: a foe beheaded restores 20 health"
constexpr game::StrImm neck_snapper_never_past_what_health {75086}; // "Neck Snapper: never past what health tops at"
constexpr game::StrImm no_player_is_up_to_choose {75128}; // "no player is up to choose (god, and the map's own player)"
constexpr game::StrImm no_player_to_work_on {75110}; // "no player to work on"
constexpr game::StrImm no_such_arena_perk_test {75150}; // "no such arena perk test"
constexpr game::StrImm one_perk_still {75046}; // "one perk still"
constexpr game::StrImm picking_a_card_is_the_choice {75119}; // "picking a card is the choice"
constexpr game::StrImm picking_a_card_takes {75040}; // "picking a card takes"
constexpr game::StrImm picking_a_card_takes_its_perk {75041}; // "picking a card takes its perk"
constexpr game::StrImm quad_strike_a_foe_another_foe {75077}; // "Quad Strike: a foe another foe killed is nobody's perk"
constexpr game::StrImm quad_strike_a_foe_killed_with {75073}; // "Quad Strike: a foe killed with the hands brings the quad"
constexpr game::StrImm quad_strike_a_kill_that_was {75076}; // "Quad Strike: a kill that was not a swing of a hand gives ..."
constexpr game::StrImm quad_strike_and_it_is_gone {75079}; // "Quad Strike: and it is gone again 2 seconds later"
constexpr game::StrImm quad_strike_never_cuts_a_longer {75078}; // "Quad Strike never cuts a longer quad short"
constexpr game::StrImm quartermaster_15_rounds_for_a_wave {75095}; // "Quartermaster: 15 rounds for a wave cleared"
constexpr game::StrImm quartermaster_a_wave_s_clear_is {75099}; // "Quartermaster: a wave's clear is what hands it out"
constexpr game::StrImm quartermaster_and_the_rounds_are_in {75096}; // "Quartermaster: and the rounds are in the player"
constexpr game::StrImm quartermaster_nothing_for_a_player {75097}; // "Quartermaster: nothing for a player already carrying all ..."
constexpr game::StrImm quartermaster_nothing_for_ammunition_no {75098}; // "Quartermaster: nothing for ammunition no gun of his uses"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm second_wind_and_does_not_creep {75093}; // "Second Wind: and does not creep up when said again"
constexpr game::StrImm second_wind_full_at_the_old {75094}; // "Second Wind: full at the old top comes up with it"
constexpr game::StrImm second_wind_health_reaches_15_past {75092}; // "Second Wind: health reaches 15 past its normal top"
constexpr game::StrImm spoils_and_the_perks_only_ever {75105}; // "Spoils: and the perks only ever work inside a running are..."
constexpr game::StrImm spoils_not_taken {75103}; // "Spoils: not taken"
constexpr game::StrImm spoils_not_taken_vr_arena_gun {75104}; // "Spoils: not taken, vr_arena_gun_max of them"
constexpr game::StrImm spoils_taken {75101}; // "Spoils: taken"
constexpr game::StrImm spoils_taken_twice_vr_arena_gun {75102}; // "Spoils: taken, twice vr_arena_gun_max of the foes' guns l..."
constexpr game::StrImm the_arena_goes_on_with_its {75124}; // "the arena goes on with its rest"
constexpr game::StrImm the_arena_is_let_go {75141}; // "the arena is let go"
constexpr game::StrImm the_arena_s_director_is_not {75047}; // "the arena's director is not in this map (vr_arena 1 befor..."
constexpr game::StrImm the_arena_s_director_is_not_2 {75127}; // "the arena's director is not in this map (vrarena)"
constexpr game::StrImm the_arena_stood_still_while_the {75134}; // "the arena stood still while the cards were up (%g frames ..."
constexpr game::StrImm the_arena_waits_between_the_waves {75117}; // "the arena waits between the waves while the cards are up"
constexpr game::StrImm the_boss_wave_s_clear_offered {75115}; // "the boss wave's clear offered every card it says"
constexpr game::StrImm the_cards_came_up_after_a {75130}; // "the cards came up after a boss wave's clear"
constexpr game::StrImm the_cards_go_with_it {75044}; // "the cards go with it"
constexpr game::StrImm the_cards_were_still_up_when {75138}; // "the cards were still up when the trigger was pulled"
constexpr game::StrImm the_countdown_began_g_s_after {75143}; // "the countdown began %g s after the pick (the rest held: %..."
constexpr game::StrImm the_director_keeps_the_perk_the {75061}; // "the director keeps the perk the player took"
constexpr game::StrImm the_offer_came_from_a_boss {75113}; // "the offer came from a boss wave's clear"
constexpr game::StrImm the_offer_count_is_clamped_to {75052}; // "the offer count is clamped to the pool's size"
constexpr game::StrImm the_offer_itself_takes_no_perk {75114}; // "the offer itself takes no perk"
constexpr game::StrImm the_offer_puts_nothing_in_the {75108}; // "the offer puts nothing in the field: its cards are the pa..."
constexpr game::StrImm the_perk_taken_stands_on_the {75120}; // "the perk taken stands on the director"
constexpr game::StrImm the_perks_not_chosen_stay_untaken {75043}; // "the perks not chosen stay untaken"
constexpr game::StrImm the_pool_has_nothing_past_its {75049}; // "the pool has nothing past its last rung"
constexpr game::StrImm the_pool_holds_seven_distinct_perks {75048}; // "the pool holds seven distinct perks"
constexpr game::StrImm the_rest_of_the_pool_is {75122}; // "the rest of the pool is still there to offer"
constexpr game::StrImm the_rest_s_time_did_not {75135}; // "the rest's time did not run down meanwhile"
constexpr game::StrImm the_run_reached_its_first_boss {75112}; // "the run reached its first boss wave"
constexpr game::StrImm the_same_perk_is_not_taken {75062}; // "the same perk is not taken twice"
constexpr game::StrImm the_test_timed_out {75021}; // "the test timed out"
constexpr game::StrImm the_three_are_apart_another_perk {75027}; // "the three are apart: another perk each, a picture each, n..."
constexpr game::StrImm the_trigger_on_card_g_took {75139}; // "the trigger on card %g took its perk (%s)"
constexpr game::StrImm there_is_no_card_past_the {75030}; // "there is no card past the offer's"
constexpr game::StrImm three_perks_are_offered_by_default {75054}; // "three perks are offered by default"
constexpr game::StrImm vr_arena_cards_mock_laser_g {75137}; // "vr_arena_cards_mock_laser %g\n"
constexpr game::StrImm vr_arena_countdown {51566}; // "vr_arena_countdown"
constexpr game::StrImm vr_arena_gun_max {51573}; // "vr_arena_gun_max"
constexpr game::StrImm vr_arena_max_alive {51575}; // "vr_arena_max_alive"
constexpr game::StrImm vr_arena_perk_count {51578}; // "vr_arena_perk_count"
constexpr game::StrImm vr_arena_perk_count_says_how {75036}; // "vr_arena_perk_count says how many cards are offered"
constexpr game::StrImm vr_arena_perks {51579}; // "vr_arena_perks"
constexpr game::StrImm vr_arena_perks_0_a_boss {75035}; // "vr_arena_perks 0: a boss wave's clear offers nothing"
constexpr game::StrImm vr_arena_perks_0_turns_the {75055}; // "vr_arena_perks 0 turns the offer off"
constexpr game::StrImm vr_arena_perks_1_the_default {75056}; // "vr_arena_perks 1 (the default) leaves the offer on"
constexpr game::StrImm vr_arena_perks_test {51580}; // "vr_arena_perks_test"
constexpr game::StrImm vr_arena_skill_impact {51586}; // "vr_arena_skill_impact"
constexpr game::StrImm vr_arena_wave_rest {51590}; // "vr_arena_wave_rest"
constexpr game::StrImm vr_arena_wave_size {51591}; // "vr_arena_wave_size"
constexpr game::StrImm vr_mock_button_main_trigger_0 {75024}; // "vr_mock_button main trigger 0\nvr_arena_cards_mock_laser ..."
constexpr game::StrImm vr_mock_button_main_trigger_1 {61002}; // "vr_mock_button main trigger 1\n"
constexpr game::StrImm with_every_card_it_offers {75131}; // "with every card it offers"
constexpr game::StrImm with_no_perk_taken_a_beheading {75068}; // "with no perk taken a beheading heals nobody"
constexpr game::StrImm with_no_perk_taken_a_hand {75069}; // "with no perk taken a hand kill heals nobody"
constexpr game::StrImm with_no_perk_taken_a_hand_2 {75070}; // "with no perk taken a hand kill gives no quad"
constexpr game::StrImm with_no_perk_taken_health_tops {75072}; // "with no perk taken health tops at what it always did"
constexpr game::StrImm with_no_perk_taken_picked_up {75067}; // "with no perk taken picked up armour is worth what it alwa..."
constexpr game::StrImm with_no_perk_taken_the_arena {75071}; // "with no perk taken the arena's gun cap is as set"
constexpr game::StrImm with_nothing_of_the_wave_left {75118}; // "with nothing of the wave left in the field"
constexpr game::StrImm with_the_rest_it_had_left {75142}; // "with the rest it had left when the cards came up"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_arena_perks_test.qc:36
Str VR_APK_CvarName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_CvarName);
	if (i == 0.0f)
	{
		return qstr::vr_arena_perks;
	}
	if (i == 1.0f)
	{
		return qstr::vr_arena_perk_count;
	}
	if (i == 2.0f)
	{
		return qstr::vr_arena_max_alive;
	}
	if (i == 3.0f)
	{
		return qstr::vr_arena_wave_rest;
	}
	if (i == 4.0f)
	{
		return qstr::vr_arena_skill_impact;
	}
	if (i == 5.0f)
	{
		return qstr::vr_arena_countdown;
	}
	return qstr::empty;
}

// vr_arena_perks_test.qc:48
void VR_APK_Save ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_Save);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_APK_NCVARS))
	{
		game::ref (G->ark_t_keep, i) = bi::cvar (Str (QI (qc::VR_APK_CvarName (i).bits ())));
		i = i + 1.0f;
	}
}

// vr_arena_perks_test.qc:54
void VR_APK_Restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_Restore);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_APK_NCVARS))
	{
		int t90 = qc::VR_APK_CvarName (i).id ();
		float t0 = QF (t90);
		bi::cvar_set (Str (QI (t0)), Str (QI (bi::ftos (game::at (G->ark_t_keep, i)).bits ())));
		i = i + 1.0f;
	}
}

// vr_arena_perks_test.qc:61
void VR_APK_SetDefaults ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_SetDefaults);
	bi::cvar_set (qstr::vr_arena_perks, qstr::n1);
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n3);
	// (the arena these tests drive is its knobs themselves: no difficulty in the way)
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
}

// vr_arena_perks_test.qc:67
void VR_APK_Check (float ok, Str what)
{
	const FnFrame frame (fnum::VR_APK_Check);
	// void(float ok, string what) VR_APK_Check = { VR_Test_Check(ok, what); }; // (`arena_perks: FAIL <what>`)
	qc::VR_Test_Check (ok, what);
}

// vr_arena_perks_test.qc:70
void VR_APK_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_End);
	// (arena_full, arena_cards: their verdict lines' own prefix)
	G->vr_test_tag = G->ark_t_prefix;
	qc::VR_Test_Verdict ();
	// (test 3 borrows a live player's health, armour, guns and quad)
	qc::VR_APK3_Restore ();
	qc::VR_APK_Restore ();
	// (the run's perks are the test's, not the player's)
	if (G->ar_mgr)
	{
		G->ar_mgr.set (&qfields::ark_taken, G->ark_t_taken0);
	}
	// (a test's cards never left holding the arena)
	if (G->ar_mgr)
	{
		qc::VR_ARK_CloseOffer ();
	}
	if (G->ark_t_case == 5.0f)
	{
		bi::localcmd (qstr::vr_mock_button_main_trigger_0);
	}
	bi::cvar_set (qstr::vr_arena_perks_test, qstr::n0);
	G->ark_t_case = 0.0f;
}

// vr_arena_perks_test.qc:88
float VR_APK2_CardBits ()
{
	const FnFrame frame (fnum::VR_APK2_CardBits);
	float bits = 0.0f;
	float i = 0.0f;
	while (frame.turn ())
	{
		bool t0 = i < qc::VR_ARK_CardCount ();
		if (!t0)
			break;
		bits = (float)((int)bits | (int)qc::VR_ARK_CardBit (i));
		i = i + 1.0f;
	}
	return bits;
}

// vr_arena_perks_test.qc:97
float VR_APK_BadCard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_BadCard);
	float bad = 0.0f;
	float bits = 0.0f;
	float i = 0.0f;
	while (frame.turn ())
	{
		float t0 = i < qc::VR_ARK_CardCount ();
		if (!QI (t0))
			break;
		float bit = qc::VR_ARK_CardBit (i);
		if (!QI (qc::VR_ARK_CanOffer (bit)))
		{
			bad = bad + 1.0f;
		}
		if (QCPP_SEQ (qc::VR_ARK_Model (bit), qstr::empty))
		{
			bad = bad + 1.0f;
		}
		if ((float)((int)bits & (int)bit) != 0.0f)
		{
			bad = bad + 1.0f;
		}
		bits = (float)((int)bits | (int)bit);
		i = i + 1.0f;
	}
	return bad;
}

// vr_arena_perks_test.qc:113
void VR_APK2_OfferChecks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK2_OfferChecks);
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 3.0f), qstr::a_boss_wave_s_clear_offers);
	qc::VR_APK_Check (float (qc::VR_ARK_CardSerial () > 0.0f), qstr::and_the_offer_is_open_for);
	qc::VR_APK_Check (float (qc::VR_APK_BadCard () == 0.0f), qstr::the_three_are_apart_another_perk);
	qc::VR_APK_Check (float ((qc::VR_APK2_CardBits () != 0.0f) && (qc::VR_ARK_CountTaken () == 0.0f)),
	                  qstr::an_offer_standing_takes_nothing_by);
	float t0 = qc::VR_ARK_OfferTurn (5.0f);
	qc::VR_APK_Check (float (t0 != qc::VR_ARK_OfferTurn (10.0f)), qstr::a_later_boss_turns_to_another);
	qc::VR_APK_Check (float ((qc::VR_ARK_CardBit (-1.0f) == 0.0f) && (qc::VR_ARK_CardBit (3.0f) == 0.0f)),
	                  qstr::there_is_no_card_past_the);
	float serial = qc::VR_ARK_CardSerial ();
	qc::VR_ARK_Take (qk::ARK_QUAD);
	qc::VR_ARK_Offer (10.0f);
	float later = qc::VR_APK2_CardBits ();
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 3.0f), qstr::a_new_offer_replaces_the_cards);
	qc::VR_APK_Check (float (qc::VR_ARK_CardSerial () > serial), qstr::and_it_is_a_new_offer);
	qc::VR_APK_Check (float ((float)((int)later & (int)qk::ARK_QUAD) == 0.0f), qstr::a_perk_this_run_took_is);
	qc::VR_APK_Check (float (later != 0.0f), qstr::and_it_still_offers_three);
	bi::cvar_set (qstr::vr_arena_perks, qstr::n0);
	qc::VR_ARK_Offer (15.0f);
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), qstr::vr_arena_perks_0_a_boss);
	bi::cvar_set (qstr::vr_arena_perks, qstr::n1);
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n2);
	qc::VR_ARK_Offer (20.0f);
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 2.0f), qstr::vr_arena_perk_count_says_how);
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n3);
	float i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		qc::VR_ARK_Take (qc::VR_ARK_PoolBit (i));
		i = i + 1.0f;
	}
	qc::VR_ARK_Offer (25.0f);
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), qstr::a_run_that_took_every_perk);
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	qc::VR_ARK_CloseOffer ();
}

// vr_arena_perks_test.qc:151
void VR_APK2_PickChecks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK2_PickChecks);
	qc::VR_ARK_Offer (5.0f);
	float n = qc::VR_ARK_CardCount ();
	float chosen = qc::VR_ARK_CardBit (1.0f);
	qc::VR_APK_Check (float (!qc::VR_ARK_CardPick (n)), qstr::a_pick_past_the_last_card);
	qc::VR_APK_Check (float ((qc::VR_ARK_CountTaken () == 0.0f) && (qc::VR_ARK_CardCount () == n)),
	                  qstr::and_leaves_the_offer_open);
	qc::VR_APK_Check (qc::VR_ARK_CardPick (1.0f), qstr::picking_a_card_takes);
	qc::VR_APK_Check (qc::VR_ARK_Has (chosen), qstr::picking_a_card_takes_its_perk);
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 1.0f), qstr::and_exactly_one_perk_the_choice);
	qc::VR_APK_Check (float (E (G->ar_mgr)->ark_taken == chosen), qstr::the_perks_not_chosen_stay_untaken);
	qc::VR_APK_Check (float ((qc::VR_ARK_CardCount () == 0.0f) && (qc::VR_ARK_CardSerial () == 0.0f)),
	                  qstr::the_cards_go_with_it);
	qc::VR_APK_Check (float (!qc::VR_ARK_CardPick (0.0f)), qstr::and_a_second_pick_of_the);
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 1.0f), qstr::one_perk_still);
	qc::VR_ARK_CloseOffer ();
}

// vr_arena_perks_test.qc:170
void VR_APK2_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK2_Begin);
	G->ark_t_step = 1.0f;
	if (!G->ar_mgr)
	{
		qc::VR_APK_Check (0.0f, qstr::the_arena_s_director_is_not);
		qc::VR_APK_End ();
		return;
	}
	qc::VR_ARK_CloseOffer ();
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// (the fifth boss cleared)
	qc::VR_ARK_Offer (5.0f);
}

// vr_arena_perks_test.qc:185
void VR_APK2_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK2_Frame);
	// (a frame, as a real clear's offer has)
	if (G->ark_t_step == 1.0f)
	{
		G->ark_t_step = 2.0f;
		return;
	}
	if (G->ark_t_step == 2.0f)
	{
		qc::VR_APK2_OfferChecks ();
		G->ark_t_step = 3.0f;
		return;
	}
	if (G->ark_t_step == 3.0f)
	{
		qc::VR_APK2_PickChecks ();
		qc::VR_APK_End ();
		return;
	}
}

// vr_arena_perks_test.qc:196
void VR_APK1_Pool ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK1_Pool);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float bit, t0;
	float seen = 0.0f;
	float distinct = 1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		bit = qc::VR_ARK_PoolBit (i);
		if (bit == 0.0f)
		{
			distinct = 0.0f;
		}
		if ((float)((int)seen & (int)bit) != 0.0f)
		{
			distinct = 0.0f;
		}
		seen = (float)((int)seen | (int)bit);
		i = i + 1.0f;
	}
	qc::VR_APK_Check (distinct, qstr::the_pool_holds_seven_distinct_perks);
	qc::VR_APK_Check (float (qc::VR_ARK_PoolBit (qk::ARK_POOL_N) == 0.0f), qstr::the_pool_has_nothing_past_its);
	float named = 1.0f;
	i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		bit = qc::VR_ARK_PoolBit (i);
		if (QCPP_SEQ (qc::VR_ARK_Name (bit), qstr::empty))
		{
			named = 0.0f;
		}
		if (QCPP_SEQ (qc::VR_ARK_What (bit), qstr::empty))
		{
			named = 0.0f;
		}
		if (QCPP_SEQ (qc::VR_ARK_Model (bit), qstr::empty))
		{
			named = 0.0f;
		}
		float j = i + 1.0f;
		while (frame.turn () && (j < qk::ARK_POOL_N))
		{
			t0 = qc::VR_ARK_Model (bit).bits ();
			if (QCPP_SEQ (QI (t0), qc::VR_ARK_Model (qc::VR_ARK_PoolBit (j))))
			{
				named = 0.0f;
			}
			j = j + 1.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_APK_Check (named, qstr::every_perk_is_named_described_and);
	float coloured = 1.0f;
	i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		bit = qc::VR_ARK_PoolBit (i);
		if (QI (qveq (qc::VR_ARK_Colour (bit), glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			coloured = 0.0f;
		}
		t0 = bi::strlen (Str (QI (qc::VR_ARK_Name (bit).bits ()))) > 14.0f;
		if (!QI (t0))
		{
			t1 = bi::strlen (Str (QI (qc::VR_ARK_What (bit).bits ()))) > 64.0f;
		}
		if (t0 || t1)
		{
			coloured = 0.0f;
		}
		float k = i + 1.0f;
		while (frame.turn () && (k < qk::ARK_POOL_N))
		{
			glm::vec3 v0 = qc::VR_ARK_Colour (bit);
			if (QI (qveq (v0, qc::VR_ARK_Colour (qc::VR_ARK_PoolBit (k)))))
			{
				coloured = 0.0f;
			}
			k = k + 1.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_APK_Check (coloured, qstr::every_perk_s_card_has_a);
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n9);
	qc::VR_APK_Check (float (qc::VR_ARK_Opt_Count () == qk::ARK_POOL_N), qstr::the_offer_count_is_clamped_to);
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n0);
	qc::VR_APK_Check (float (qc::VR_ARK_Opt_Count () == 1.0f), qstr::at_least_one_perk_is_offered);
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n3);
	qc::VR_APK_Check (float (qc::VR_ARK_Opt_Count () == 3.0f), qstr::three_perks_are_offered_by_default);
	bi::cvar_set (qstr::vr_arena_perks, qstr::n0);
	qc::VR_APK_Check (float (!qc::VR_ARK_Opt_On ()), qstr::vr_arena_perks_0_turns_the);
	bi::cvar_set (qstr::vr_arena_perks, qstr::n1);
	qc::VR_APK_Check (qc::VR_ARK_Opt_On (), qstr::vr_arena_perks_1_the_default);
}

// vr_arena_perks_test.qc:258
void VR_APK1_State ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK1_State);
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	qc::VR_APK_Check (float (!qc::VR_ARK_Has (qk::ARK_QUAD)), qstr::a_fresh_run_has_taken_no);
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 0.0f), qstr::a_fresh_run_counts_no_perk);
	qc::VR_APK_Check (float (qc::VR_ARK_CountLeft () == qk::ARK_POOL_N), qstr::a_fresh_run_may_offer_every);
	qc::VR_APK_Check (qc::VR_ARK_Take (qk::ARK_QUAD), qstr::a_perk_can_be_taken);
	qc::VR_APK_Check (qc::VR_ARK_Has (qk::ARK_QUAD), qstr::the_director_keeps_the_perk_the);
	qc::VR_APK_Check (float (!qc::VR_ARK_Take (qk::ARK_QUAD)), qstr::the_same_perk_is_not_taken);
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 1.0f), qstr::and_the_run_holds_exactly_one);
	qc::VR_APK_Check (float (!qc::VR_ARK_CanOffer (qk::ARK_QUAD)), qstr::a_perk_already_taken_is_not);
	qc::VR_APK_Check (qc::VR_ARK_CanOffer (qk::ARK_FEED), qstr::a_perk_not_taken_still_may);
	float i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		qc::VR_ARK_Take (qc::VR_ARK_PoolBit (i));
		i = i + 1.0f;
	}
	qc::VR_APK_Check (float (qc::VR_ARK_CountLeft () == 0.0f), qstr::a_run_that_took_every_perk_2);
}

// vr_arena_perks_test.qc:278
void VR_APK1_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK1_Run);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = qstr::the_arena_s_director_is_not.id ();
		QCPP_CALL (765421, 2, game::entry<qc::VR_APK_Check>);
		return;
	}
	qc::VR_APK1_Pool ();
	qc::VR_APK1_State ();
}

// vr_arena_perks_test.qc:294
void VR_APK3_Save ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Save);
	G->ark_t_p = qc::VR_PlayerAlive ();
	if (!G->ark_t_p)
	{
		return;
	}
	G->ark_t_saved = 1.0f;
	G->ark_t_health0 = E (G->ark_t_p)->health;
	G->ark_t_max0 = E (G->ark_t_p)->max_health;
	G->ark_t_armor0 = E (G->ark_t_p)->armorvalue;
	G->ark_t_items0 = E (G->ark_t_p)->items;
	G->ark_t_shells0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS);
	G->ark_t_quad0 = E (G->ark_t_p)->super_damage_finished;
}

// vr_arena_perks_test.qc:307
void VR_APK3_Restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Restore);
	if ((!G->ark_t_saved) || QCPP_ENOT (G->ark_t_p))
	{
		return;
	}
	G->ark_t_p.set (&qfields::armorvalue, G->ark_t_armor0);
	G->ark_t_p.set (&qfields::items, G->ark_t_items0);
	G->ark_t_p.set (&qfields::max_health, G->ark_t_max0);
	G->ark_t_p.set (&qfields::health, G->ark_t_health0);
	if (E (G->ark_t_p)->max_health > 0.0f && E (G->ark_t_p)->health > E (G->ark_t_p)->max_health)
	{
		G->ark_t_p.set (&qfields::health, E (G->ark_t_p)->max_health);
	}
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS, G->ark_t_shells0);
	G->ark_t_p.set (&qfields::super_damage_finished, G->ark_t_quad0);
	G->ark_t_saved = 0.0f;
}

// vr_arena_perks_test.qc:321
float VR_APK_Near (float xA, float xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_Near);
	return (xA > (xB - 0.00999999978f)) && (xA < (xB + 0.00999999978f));
}

// vr_arena_perks_test.qc:327
void VR_APK3_Kill (Ent e, Ent by, float xKind)
{
	const FnFrame frame (fnum::VR_APK3_Kill);
	qc::VR_Hit_Begin (xKind, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::VR_ARK_Kill (e, by);
	qc::VR_Hit_End ();
}

// vr_arena_perks_test.qc:334
void VR_APK3_Off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Off);
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	G->ark_t_p.set (&qfields::armorvalue, 0.0f);
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 100.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 0.0f), qstr::with_no_perk_taken_picked_up);
	G->ark_t_p.set (&qfields::health, 50.0f);
	qc::VR_ARK_Decap (G->world, G->ark_t_p, 1.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 50.0f), qstr::with_no_perk_taken_a_beheading);
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_MELEE);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 50.0f), qstr::with_no_perk_taken_a_hand);
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished == 0.0f), qstr::with_no_perk_taken_a_hand_2);
	qc::VR_APK_Check (float (!qc::VR_ARK_Kept ()), qstr::with_no_perk_taken_the_arena);
	int t0 = QI (E (G->ark_t_p)->max_health);
	qc::VR_APK_Check (float (QF (t0) == qc::VR_MaxHealth (G->ark_t_p)), qstr::with_no_perk_taken_health_tops);
}

// vr_arena_perks_test.qc:355
void VR_APK3_Quad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Quad);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_QUAD);
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_MELEE);
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished > G->time), qstr::quad_strike_a_foe_killed_with);
	qc::VR_APK_Check (qc::VR_APK_Near (E (G->ark_t_p)->super_damage_finished - G->time, qk::ARK_QUAD_SECS),
	                  qstr::and_it_lasts_2_seconds_no);
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_time == 1.0f), qstr::and_it_is_the_shipped_quad);
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished == 0.0f), qstr::quad_strike_a_kill_that_was);
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	qc::VR_APK3_Kill (G->world, G->world, qk::QVR_HITKIND_MELEE);
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished == 0.0f), qstr::quad_strike_a_foe_another_foe);
	// (a picked-up Quad Damage with 25 s left)
	G->ark_t_p.set (&qfields::super_damage_finished, G->time + 25.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_MELEE);
	qc::VR_APK_Check (qc::VR_APK_Near (E (G->ark_t_p)->super_damage_finished - G->time, 25.0f),
	                  qstr::quad_strike_never_cuts_a_longer);
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	// (measured again once its 2 seconds are past)
	G->ark_t_quad_at = (G->time + qk::ARK_QUAD_SECS) + 0.5f;
}

// vr_arena_perks_test.qc:381
void VR_APK3_QuadLate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_QuadLate);
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished <= G->time), qstr::quad_strike_and_it_is_gone);
}

// vr_arena_perks_test.qc:386
void VR_APK3_Feed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Feed);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_FEED);
	G->ar_mgr.set (&qfields::ark_feed_at, 0.0f);
	G->ark_t_p.set (&qfields::health, 50.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 55.0f), qstr::feeder_a_kill_restores_5_health);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 55.0f), qstr::feeder_and_no_more_than_once);
	G->ar_mgr.set (&qfields::ark_feed_at, G->time + 1.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 55.0f), qstr::feeder_the_next_kill_waits_for);
	G->ar_mgr.set (&qfields::ark_feed_at, G->time);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 60.0f), qstr::feeder_once_its_second_is_past);
	G->ark_t_p.set (&qfields::health, E (G->ark_t_p)->max_health - 2.0f);
	// (the last kill is the cap check, not the gap: let it feed)
	G->ar_mgr.set (&qfields::ark_feed_at, G->time);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == E (G->ark_t_p)->max_health),
	                  qstr::feeder_never_past_what_health_tops);
}

// vr_arena_perks_test.qc:412
void VR_APK3_Snap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Snap);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_SNAP);
	G->ark_t_p.set (&qfields::health, 50.0f);
	qc::VR_ARK_Decap (G->world, G->ark_t_p, 1.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 70.0f), qstr::neck_snapper_a_foe_beheaded_restores);
	G->ark_t_p.set (&qfields::health, E (G->ark_t_p)->max_health - 5.0f);
	qc::VR_ARK_Decap (G->world, G->ark_t_p, 1.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == E (G->ark_t_p)->max_health),
	                  qstr::neck_snapper_never_past_what_health);
	G->ark_t_p.set (&qfields::health, 50.0f);
	qc::VR_ARK_Decap (G->world, G->world, 1.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 50.0f), qstr::neck_snapper_a_foe_beheaded_by);
}

// vr_arena_perks_test.qc:429
void VR_APK3_Iron ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Iron);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_IRON);
	G->ark_t_p.set (&qfields::armorvalue, 0.0f);
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 100.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 125.0f), qstr::iron_skin_green_armour_is_worth);
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 150.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 175.0f), qstr::iron_skin_yellow_armour_is_worth);
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 200.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 225.0f), qstr::iron_skin_red_armour_is_worth);
	qc::VR_APK_Check (float ((E (G->ark_t_p)->armorvalue - 200.0f) == qk::ARK_IRON_ARM), qstr::iron_skin_never_more_than_25);
}

// vr_arena_perks_test.qc:445
void VR_APK3_Wind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Wind);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_WIND);
	float t90 = qc::VR_MaxHealth (G->ark_t_p);
	G->ark_t_p.set (&qfields::max_health, t90);
	qc::VR_ARK_SecondWind ();
	int t0 = QI (E (G->ark_t_p)->max_health);
	float t91 = qc::VR_MaxHealth (G->ark_t_p);
	qc::VR_APK_Check (float (QF (t0) == (t91 + qk::ARK_WIND_HP)), qstr::second_wind_health_reaches_15_past);
	qc::VR_ARK_SecondWind ();
	t0 = QI (E (G->ark_t_p)->max_health);
	float t92 = qc::VR_MaxHealth (G->ark_t_p);
	qc::VR_APK_Check (float (QF (t0) == (t92 + qk::ARK_WIND_HP)), qstr::second_wind_and_does_not_creep);
	// (as if a fresh level: back to the ordinary top, and full)
	float t93 = qc::VR_MaxHealth (G->ark_t_p);
	G->ark_t_p.set (&qfields::max_health, t93);
	float t94 = qc::VR_MaxHealth (G->ark_t_p);
	G->ark_t_p.set (&qfields::health, t94);
	qc::VR_ARK_SecondWind ();
	t0 = QI (E (G->ark_t_p)->health);
	float t95 = qc::VR_MaxHealth (G->ark_t_p);
	qc::VR_APK_Check (float (QF (t0) == (t95 + qk::ARK_WIND_HP)), qstr::second_wind_full_at_the_old);
}

// vr_arena_perks_test.qc:462
void VR_APK3_Quart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Quart);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_QUART);
	G->ark_t_p.set (&qfields::items, qk::IT_SHOTGUN);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS, 10.0f);
	qc::VR_APK_Check (float (qc::VR_ARK_Quartermaster (G->ark_t_p) == qk::ARK_QUART_AMMO),
	                  qstr::quartermaster_15_rounds_for_a_wave);
	qc::VR_APK_Check (float (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS) == 25.0f),
	                  qstr::quartermaster_and_the_rounds_are_in);
	float t91 = qc::VR_MaxAmmo (G->ark_t_p, qk::AID_SHELLS);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS, t91);
	qc::VR_APK_Check (float (qc::VR_ARK_Quartermaster (G->ark_t_p) == 0.0f), qstr::quartermaster_nothing_for_a_player);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS, 10.0f);
	G->ark_t_p.set (&qfields::items, 0.0f);
	qc::VR_APK_Check (float (qc::VR_ARK_Quartermaster (G->ark_t_p) == 0.0f), qstr::quartermaster_nothing_for_ammunition_no);
	G->ark_t_p.set (&qfields::items, qk::IT_SHOTGUN);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS, 10.0f);
	// (an ordinary wave: no boss, so no cards either)
	qc::VR_ARK_WaveDone (3.0f);
	qc::VR_APK_Check (float (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS) == 25.0f),
	                  qstr::quartermaster_a_wave_s_clear_is);
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), qstr::and_an_ordinary_wave_clear_still);
}

// vr_arena_perks_test.qc:485
void VR_APK3_Spoils ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Spoils);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_SPOIL);
	float gun0 = qbi::cvar_hget (G->cvarh_vr_arena_gun_max);
	bi::cvar_set (qstr::vr_arena_gun_max, qstr::n24);
	qc::VR_APK_Check (qc::VR_ARK_Kept (), qstr::spoils_taken);
	qc::VR_APK_Check (float (qc::VR_ARENA_GunMost () == 48.0f), qstr::spoils_taken_twice_vr_arena_gun);
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	qc::VR_APK_Check (float (!qc::VR_ARK_Kept ()), qstr::spoils_not_taken);
	qc::VR_APK_Check (float (qc::VR_ARENA_GunMost () == 24.0f), qstr::spoils_not_taken_vr_arena_gun);
	bi::cvar_set (qstr::vr_arena_gun_max, Str (QI (bi::ftos (gun0).bits ())));
	qc::VR_APK_Check (qc::VR_ARK_Running (), qstr::spoils_and_the_perks_only_ever);
}

// vr_arena_perks_test.qc:501
float VR_APK_CountEnts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_CountEnts);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_perks_test.qc:509
void VR_APK3_NoField ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_NoField);
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	qc::VR_ARK_CloseOffer ();
	float ents0 = qc::VR_APK_CountEnts ();
	float walk0 = G->ar_item_next;
	// (wave 5 is a boss wave: this is what a real boss clear does)
	qc::VR_ARK_Offer (5.0f);
	int t0 = QI (qc::VR_ARK_CardCount ());
	qc::VR_APK_Check (float (QF (t0) == qc::VR_ARK_Opt_Count ()), qstr::a_boss_wave_s_clear_offers_2);
	qc::VR_APK_Check (float (qc::VR_APK_BadCard () == 0.0f), qstr::every_card_shows_a_real_item);
	qc::VR_APK_Check (float (qc::VR_APK_CountEnts () == ents0), qstr::the_offer_puts_nothing_in_the);
	qc::VR_APK_Check (float (G->ar_item_next == walk0), qstr::and_the_wave_s_drops_keep);
	qc::VR_ARK_CloseOffer ();
}

// vr_arena_perks_test.qc:525
void VR_APK3_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_APK_Check (0.0f, qstr::the_arena_s_director_is_not);
		qc::VR_APK_End ();
		return;
	}
	qc::VR_APK3_Save ();
	if (!G->ark_t_p)
	{
		qc::VR_APK_Check (0.0f, qstr::no_player_to_work_on);
		qc::VR_APK_End ();
		return;
	}
	qc::VR_ARK_CloseOffer ();
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	G->ar_mgr.set (&qfields::ark_feed_at, 0.0f);
	qc::VR_APK3_Off ();
	qc::VR_APK3_Quad ();
	G->ark_t_step = 1.0f;
}

// vr_arena_perks_test.qc:549
void VR_APK3_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Frame);
	if (G->ark_t_step == 1.0f)
	{
		if (G->time < G->ark_t_quad_at)
		{
			return;
		}
		qc::VR_APK3_QuadLate ();
		G->ark_t_step = 2.0f;
		return;
	}
	if (G->ark_t_step == 2.0f)
	{
		qc::VR_APK3_Feed ();
		G->ark_t_step = 3.0f;
		return;
	}
	if (G->ark_t_step == 3.0f)
	{
		qc::VR_APK3_Snap ();
		G->ark_t_step = 4.0f;
		return;
	}
	if (G->ark_t_step == 4.0f)
	{
		qc::VR_APK3_Iron ();
		G->ark_t_step = 5.0f;
		return;
	}
	if (G->ark_t_step == 5.0f)
	{
		qc::VR_APK3_Wind ();
		G->ark_t_step = 6.0f;
		return;
	}
	if (G->ark_t_step == 6.0f)
	{
		qc::VR_APK3_Quart ();
		G->ark_t_step = 7.0f;
		return;
	}
	if (G->ark_t_step == 7.0f)
	{
		qc::VR_APK3_NoField ();
		G->ark_t_step = 8.0f;
		return;
	}
	qc::VR_APK3_Spoils ();
	qc::VR_APK3_Restore ();
	qc::VR_APK_End ();
}

// vr_arena_perks_test.qc:576
float VR_APK4_KillOne ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK4_KillOne);
	int p = qc::VR_PlayerAlive ().ofs ();
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + 100.0f);
			return 1.0f;
		}
		e = next;
	}
	return 0.0f;
}

// vr_arena_perks_test.qc:591
void VR_APK4_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK4_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_APK_Check (0.0f, qstr::the_arena_s_director_is_not);
		qc::VR_APK_End ();
		return;
	}
	qc::VR_APK3_Save ();
	qc::VR_ARK_CloseOffer ();
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// (small waves: the drive to the first boss wave has to fit in a test)
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n2);
	// (the ladder's own counts: 1.8 since 2026-11-12, its waves too long for 90 s)
	bi::cvar_set (qstr::vr_arena_wave_size, qstr::n1);
	bi::cvar_set (qstr::vr_arena_wave_rest, qstr::n1);
	// (no countdown: the perk tests time their own waves)
	bi::cvar_set (qstr::vr_arena_countdown, qstr::n0);
	G->ark_t_until = G->time + 90.0f;
	G->ark_t_step = 1.0f;
	bi::dprint (qstr::arena_full_driving_this_map_s);
}

// vr_arena_perks_test.qc:611
void VR_APK4_OfferChecks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK4_OfferChecks);
	float boss = qbi::cvar_hget (G->cvarh_vr_arena_boss_every);
	qc::VR_APK_Check (float (G->ar_wave >= boss), qstr::the_run_reached_its_first_boss);
	qc::VR_APK_Check (qc::VR_ARENA_IsBossWave (E (G->ar_mgr)->ark_offer_wave), qstr::the_offer_came_from_a_boss);
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 0.0f), qstr::the_offer_itself_takes_no_perk);
	float t0 = qc::VR_ARK_CardCount ();
	qc::VR_APK_Check (float (t0 == qc::VR_ARK_Opt_Count ()), qstr::the_boss_wave_s_clear_offered);
	qc::VR_APK_Check (float (qc::VR_APK_BadCard () == 0.0f), qstr::every_card_shows_a_shipped_item);
	qc::VR_APK_Check (float ((E (G->ar_mgr)->think == game::Fn (fnum::VR_ARK_HoldThink)) && qc::VR_ARENA_Between ()),
	                  qstr::the_arena_waits_between_the_waves);
	qc::VR_APK_Check (float (qc::VR_ARENA_CountAlive () == 0.0f), qstr::with_nothing_of_the_wave_left);
	float chosen = qc::VR_ARK_CardBit (0.0f);
	qc::VR_APK_Check (qc::VR_ARK_CardPick (0.0f), qstr::picking_a_card_is_the_choice);
	qc::VR_APK_Check (qc::VR_ARK_Has (chosen), qstr::the_perk_taken_stands_on_the);
	qc::VR_APK_Check (float (E (G->ar_mgr)->ark_taken == chosen), qstr::and_it_is_exactly_the_one);
	// VR_APK_Check(VR_ARK_CountLeft() == ARK_POOL_N - 1, "the rest of the pool is still there to offer");
	qc::VR_APK_Check (float (qc::VR_ARK_CountLeft () == 7.0f), qstr::the_rest_of_the_pool_is);
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), qstr::and_the_cards_are_gone);
	qc::VR_APK_Check (float ((E (G->ar_mgr)->think != game::Fn (fnum::VR_ARK_HoldThink)) && qc::VR_ARENA_Between ()),
	                  qstr::the_arena_goes_on_with_its);
	// (the next boss wave's offer, asked for here rather than waited for)
	qc::VR_ARK_Offer (2.0f * boss);
	t0 = qc::VR_ARK_CardCount ();
	qc::VR_APK_Check (float (t0 == qc::VR_ARK_Opt_Count ()), qstr::a_later_boss_wave_offers_again);
	qc::VR_APK_Check (float (((float)((int)qc::VR_APK2_CardBits () & (int)chosen)) == 0.0f),
	                  qstr::and_never_a_perk_this_run);
	qc::VR_ARK_CloseOffer ();
	qc::VR_APK3_Restore ();
	qc::VR_APK_End ();
}

// vr_arena_perks_test.qc:640
void VR_APK4_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK4_Frame);
	if (G->ark_t_step == 1.0f)
	{
		qc::VR_APK4_KillOne ();
		if (qc::VR_ARK_CardCount () > 0.0f)
		{
			G->ark_t_step = 2.0f;
		}
		return;
	}
	qc::VR_APK4_OfferChecks ();
}

// vr_arena_perks_test.qc:672
void VR_APK5_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK5_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_APK_Check (0.0f, qstr::the_arena_s_director_is_not_2);
		qc::VR_APK_End ();
		return;
	}
	int t90 = qc::VR_PlayerAlive ().ofs ();
	if (t90 == G->world.ofs ())
	{
		qc::VR_APK_Check (0.0f, qstr::no_player_is_up_to_choose);
		qc::VR_APK_End ();
		return;
	}
	qc::VR_ARK_CloseOffer ();
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n2);
	bi::cvar_set (qstr::vr_arena_wave_rest, qstr::n1);
	bi::cvar_set (qstr::vr_arena_countdown, qstr::n1);
	// (the first boss wave next: its clear makes the offer)
	qc::VR_ARENA_FastForward (qbi::cvar_hget (G->cvarh_vr_arena_boss_every));
	G->ark_t5_bad = 0.0f;
	G->ark_t_until = G->time + 120.0f;
	G->ark_t_step = 1.0f;
	bi::dprint (qstr::arena_cards_jumping_to_the_first);
}

// vr_arena_perks_test.qc:699
float VR_APK5_Still ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK5_Still);
	if (G->ar_wave != G->ark_t5_wave)
	{
		return 0.0f;
	}
	if ((G->ar_count_at > 0.0f) || (G->ar_count_said != G->ark_t5_said))
	{
		return 0.0f;
	}
	if (qc::VR_ARENA_CountAlive () > 0.0f)
	{
		return 0.0f;
	}
	if (E (G->ar_mgr)->think != game::Fn (fnum::VR_ARK_HoldThink))
	{
		return 0.0f;
	}
	return E (G->ar_mgr)->ark_resume_left == G->ark_t5_left;
}

// vr_arena_perks_test.qc:708
void VR_APK5_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK5_Frame);
	float t0;
	// the boss wave's foes brought down until its clear's cards are up
	if (G->ark_t_step == 1.0f)
	{
		if (qc::VR_ARK_CardCount () > 0.0f)
		{
			G->ark_t_step = 2.0f;
			return;
		}
		qc::VR_APK4_KillOne ();
		return;
	}
	// the panel showing them
	if (G->ark_t_step == 2.0f)
	{
		if (G->ark_seen_at <= 0.0f)
		{
			return;
		}
		G->ark_t5_wave = G->ar_wave;
		G->ark_t5_left = E (G->ar_mgr)->ark_resume_left;
		G->ark_t5_said = G->ar_count_said;
		G->ark_t5_t0 = G->time;
		qc::VR_APK_Check (qc::VR_ARENA_IsBossWave (G->ar_wave), qstr::the_cards_came_up_after_a);
		t0 = qc::VR_ARK_CardCount ();
		qc::VR_APK_Check (float (t0 == qc::VR_ARK_Opt_Count ()), qstr::with_every_card_it_offers);
		qc::VR_APK_Check (float (G->ark_t5_left > 0.0f), qstr::and_the_rest_after_the_clear);
		float t90 = qc::VR_ARK_CardCount ();
		bi::dprint (bi::sprintf (qstr::arena_cards_g_cards_shown_after, t90, G->ar_wave, G->ark_t5_left));
		G->ark_t_step = 3.0f;
		return;
	}
	// ARK_T5_WAIT s untouched: nothing may move
	if (G->ark_t_step == 3.0f)
	{
		if (!QI (qc::VR_APK5_Still ()))
		{
			G->ark_t5_bad = G->ark_t5_bad + 1.0f;
		}
		if (G->time < (G->ark_t5_t0 + qk::ARK_T5_WAIT))
		{
			return;
		}
		t0 = G->ark_t5_bad == 0.0f;
		bi::sprintf (qstr::the_arena_stood_still_while_the, G->ark_t5_bad);
		qc::VR_APK_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_APK_Check (float (E (G->ar_mgr)->ark_resume_left == G->ark_t5_left), qstr::the_rest_s_time_did_not);
		qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 0.0f), qstr::and_nothing_was_taken_by_itself);
		// ark_t5_bit = VR_ARK_CardBit(ARK_T5_CARD - 1);
		G->ark_t5_bit = qc::VR_ARK_CardBit (1.0f);
		bi::localcmd (bi::sprintf (qstr::vr_arena_cards_mock_laser_g, qk::ARK_T5_CARD));
		G->ark_t5_frames = 0.0f;
		G->ark_t_step = 4.0f;
		return;
	}
	// the laser's light on the card: the screenshot
	if (G->ark_t_step == 4.0f)
	{
		G->ark_t5_frames = G->ark_t5_frames + 1.0f;
		if (G->ark_t5_frames < qk::ARK_T5_SETTLE)
		{
			return;
		}
		bi::localcmd (qstr::screenshot_nl);
		G->ark_t5_frames = 0.0f;
		G->ark_t_step = 5.0f;
		return;
	}
	// the trigger pulled on it
	if (G->ark_t_step == 5.0f)
	{
		G->ark_t5_frames = G->ark_t5_frames + 1.0f;
		if (G->ark_t5_frames < qk::ARK_T5_SETTLE)
		{
			return;
		}
		qc::VR_APK_Check (float (qc::VR_ARK_CardCount () > 0.0f), qstr::the_cards_were_still_up_when);
		bi::localcmd (qstr::vr_mock_button_main_trigger_1);
		G->ark_t_step = 6.0f;
		return;
	}
	// the pick taken
	if (G->ark_t_step == 6.0f)
	{
		if (qc::VR_ARK_CardCount () > 0.0f)
		{
			return;
		}
		G->ark_t5_pick = G->time;
		bi::localcmd (qstr::vr_mock_button_main_trigger_0);
		t0 = qc::VR_ARK_Has (G->ark_t5_bit);
		I (OFS_RETURN) = qc::VR_ARK_Name (G->ark_t5_bit).id ();
		bi::sprintf (qstr::the_trigger_on_card_g_took, qk::ARK_T5_CARD, F (OFS_RETURN));
		qc::VR_APK_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_APK_Check (float (E (G->ar_mgr)->ark_taken == G->ark_t5_bit), qstr::and_that_perk_alone);
		qc::VR_APK_Check (float (E (G->ar_mgr)->think != game::Fn (fnum::VR_ARK_HoldThink)), qstr::the_arena_is_let_go);
		qc::VR_APK_Check (float (qbi::fabs ((E (G->ar_mgr)->nextthink - G->time) - G->ark_t5_left) < 0.0500000007f),
		                  qstr::with_the_rest_it_had_left);
		G->ark_t_step = 7.0f;
		return;
	}
	// the countdown, the rest's remainder after the pick
	if (G->ark_t_step == 7.0f)
	{
		if (G->ar_count_at <= 0.0f)
		{
			return;
		}
		// VR_APK_Check(fabs(ar_count_at - ark_t5_pick - ark_t5_left) < AR_TICK + 0.05,
		t0 = qbi::fabs ((G->ar_count_at - G->ark_t5_pick) - G->ark_t5_left) < 0.550000012f;
		bi::sprintf (qstr::the_countdown_began_g_s_after, G->ar_count_at - G->ark_t5_pick, G->ark_t5_left);
		qc::VR_APK_Check (t0, Str (QI (F (OFS_RETURN))));
		G->ark_t_step = 8.0f;
		return;
	}
	// the next wave
	if (G->ar_wave <= G->ark_t5_wave)
	{
		return;
	}
	qc::VR_APK_Check (float (G->ar_wave == (G->ark_t5_wave + 1.0f)), qstr::and_the_next_wave_came_after);
	qc::VR_APK_End ();
}

// vr_arena_perks_test.qc:792
void VR_ARENA_PERKS_Test_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PERKS_Test_Frame);
	float c = qbi::cvar_hget (G->cvarh_vr_arena_perks_test);
	if (c == 0.0f)
	{
		if (G->ark_t_case != 0.0f)
		{
			qc::VR_APK_Restore ();
			G->ark_t_case = 0.0f;
			bi::dprint (qstr::arena_perks_test_stopped_nl);
		}
		return;
	}
	if (G->ark_t_case == 0.0f)
	{
		G->ark_t_case = c;
		qc::VR_Test_BeginFlags (qstr::arena_perks, qk::VR_TEST_QUIET);
		G->ark_t_step = 0.0f;
		G->ark_t_until = G->time + 30.0f;
		G->ark_t_prefix = qstr::arena_perks;
		// (the full-map check: its verdict line is `arena_full: ...`)
		if (c == 4.0f)
		{
			G->ark_t_prefix = qstr::arena_full;
		}
		// (the panel's: `arena_cards: ...`)
		if (c == 5.0f)
		{
			G->ark_t_prefix = qstr::arena_cards;
		}
		qc::VR_APK_Save ();
		G->ark_t_taken0 = 0.0f;
		if (G->ar_mgr)
		{
			G->ark_t_taken0 = E (G->ar_mgr)->ark_taken;
		}
		qc::VR_APK_SetDefaults ();
		bi::dprint (bi::sprintf (qstr::arena_perks_test_g_begin_nl, c));
		if (c == 1.0f)
		{
			qc::VR_APK1_Run ();
			qc::VR_APK_End ();
			return;
		}
		if (c == 2.0f)
		{
			qc::VR_APK2_Begin ();
			return;
		}
		if (c == 3.0f)
		{
			qc::VR_APK3_Begin ();
			return;
		}
		if (c == 4.0f)
		{
			qc::VR_APK4_Begin ();
			return;
		}
		if (c == 5.0f)
		{
			qc::VR_APK5_Begin ();
			return;
		}
		qc::VR_APK_Check (0.0f, qstr::no_such_arena_perk_test);
		qc::VR_APK_End ();
		return;
	}
	// (a different case asked for while one runs: the running one finishes)
	if (G->ark_t_case != c)
	{
		return;
	}
	if (G->time > G->ark_t_until)
	{
		qc::VR_APK_Check (0.0f, qstr::the_test_timed_out);
		qc::VR_APK_End ();
		return;
	}
	if (G->ark_t_case == 2.0f)
	{
		qc::VR_APK2_Frame ();
		return;
	}
	if (G->ark_t_case == 3.0f)
	{
		qc::VR_APK3_Frame ();
		return;
	}
	if (G->ark_t_case == 4.0f)
	{
		qc::VR_APK4_Frame ();
		return;
	}
	if (G->ark_t_case == 5.0f)
	{
		qc::VR_APK5_Frame ();
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
