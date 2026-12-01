// vr_arena_perks_test.cpp -- the game code of QuakeC's vr_arena_perks_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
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
namespace g
{
constexpr int ark_t_keep = 46202;
} // namespace g
namespace fld
{
constexpr int ar_slot = 4240;
} // namespace fld
namespace qb
{
} // namespace qb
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
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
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

// vr_arena_perks_test.qc:31
void ArraySet_ark_t_keep (float indexs___, float value___)
{
	QCPP_ENTERF (25200);
	// float ark_t_keep[6];     // the cvars the tests set, put back at the end
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->ark_t_keep[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->ark_t_keep[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->ark_t_keep[2] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->ark_t_keep[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->ark_t_keep[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->ark_t_keep[5] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_perks_test.qc:31
void ArrayGet_ark_t_keep (float __indexg)
{
	QCPP_ENTERF (25201);
	// float ark_t_keep[6];     // the cvars the tests set, put back at the end
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::ark_t_keep);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::ark_t_keep + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::ark_t_keep + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::ark_t_keep + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::ark_t_keep + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::ark_t_keep + 5);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 6.0f));
	QCPP_RETURNG (g::ark_t_keep + 5);
	return;
}


// vr_arena_perks_test.qc:36
Str VR_APK_CvarName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_CvarName);
	// if(i == 0) { return "vr_arena_perks"; }
	if (i == 0.0f)
	{
		return qstr::vr_arena_perks;
	}
	// if(i == 1) { return "vr_arena_perk_count"; }
	if (i == 1.0f)
	{
		return qstr::vr_arena_perk_count;
	}
	// if(i == 2) { return "vr_arena_max_alive"; }
	if (i == 2.0f)
	{
		return qstr::vr_arena_max_alive;
	}
	// if(i == 3) { return "vr_arena_wave_rest"; }
	if (i == 3.0f)
	{
		return qstr::vr_arena_wave_rest;
	}
	// if(i == 4) { return "vr_arena_skill_impact"; }
	if (i == 4.0f)
	{
		return qstr::vr_arena_skill_impact;
	}
	// if(i == 5) { return "vr_arena_countdown"; }
	if (i == 5.0f)
	{
		return qstr::vr_arena_countdown;
	}
	// return "";
	return qstr::empty;
}

// vr_arena_perks_test.qc:48
void VR_APK_Save ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_Save);
	float i;
	// for(i = 0; i < VR_APK_NCVARS; i++) { ark_t_keep[i] = cvar(VR_APK_CvarName(i)); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		qc::ArraySet_ark_t_keep (i, bi::cvar (Str (QI (qc::VR_APK_CvarName (i).bits ()))));
		i = i + 1.0f;
	}
	// }
}

// vr_arena_perks_test.qc:54
void VR_APK_Restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_Restore);
	float i, t0;
	// for(i = 0; i < VR_APK_NCVARS; i++) { cvar_set(VR_APK_CvarName(i), ftos(ark_t_keep[i])); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		I (OFS_RETURN) = qc::VR_APK_CvarName (i).id ();
		t0 = F (OFS_RETURN);
		bi::cvar_set (Str (QI (t0)), Str (QI (bi::ftos ((qc::ArrayGet_ark_t_keep (i), F (OFS_RETURN))).bits ())));
		i = i + 1.0f;
	}
	// }
}

// vr_arena_perks_test.qc:61
void VR_APK_SetDefaults ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_SetDefaults);
	// cvar_set("vr_arena_perks", "1");
	bi::cvar_set (qstr::vr_arena_perks, qstr::n1);
	// cvar_set("vr_arena_perk_count", "3");
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n3);
	// cvar_set("vr_arena_skill_impact", "0"); // (the arena these tests drive is its knobs themselves: no difficulty in the way)
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	// }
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
	// vr_test_tag = ark_t_prefix; // (arena_full, arena_cards: their verdict lines' own prefix)
	G->vr_test_tag = G->ark_t_prefix;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// VR_APK3_Restore(); // (test 3 borrows a live player's health, armour, guns and quad)
	qc::VR_APK3_Restore ();
	// VR_APK_Restore();
	qc::VR_APK_Restore ();
	// if(ar_mgr) { ar_mgr.ark_taken = ark_t_taken0; } // (the run's perks are the test's, not the player's)
	if (G->ar_mgr)
	{
		G->ar_mgr.set (&qfields::ark_taken, G->ark_t_taken0);
	}
	// if(ar_mgr) { VR_ARK_CloseOffer(); }               // (a test's cards never left holding the arena)
	if (G->ar_mgr)
	{
		qc::VR_ARK_CloseOffer ();
	}
	// if(ark_t_case == 5) { localcmd("vr_mock_button main trigger 0\nvr_arena_cards_mock_laser off\n"); }
	if (G->ark_t_case == 5.0f)
	{
		bi::localcmd (qstr::vr_mock_button_main_trigger_0);
	}
	// cvar_set("vr_arena_perks_test", "0");
	bi::cvar_set (qstr::vr_arena_perks_test, qstr::n0);
	// ark_t_case = 0;
	G->ark_t_case = 0.0f;
	// }
}

// vr_arena_perks_test.qc:88
float VR_APK2_CardBits ()
{
	const FnFrame frame (fnum::VR_APK2_CardBits);
	float bits, i;
	bool t0;
	// float bits = 0;
	bits = 0.0f;
	// for(i = 0; i < VR_ARK_CardCount(); i++) { bits = bits | VR_ARK_CardBit(i); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		t0 = i < qc::VR_ARK_CardCount ();
		if (!t0)
			break;
		bits = (float)((int)bits | (int)qc::VR_ARK_CardBit (i));
		i = i + 1.0f;
	}
	// return bits;
	return bits;
}

// vr_arena_perks_test.qc:97
float VR_APK_BadCard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_BadCard);
	float bad, bits, i, bit, t0;
	// float bad = 0;
	bad = 0.0f;
	// float bits = 0;
	bits = 0.0f;
	// for(i = 0; i < VR_ARK_CardCount(); i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		t0 = i < qc::VR_ARK_CardCount ();
		if (!QI (t0))
			break;
		// float bit = VR_ARK_CardBit(i);
		bit = qc::VR_ARK_CardBit (i);
		// if(!VR_ARK_CanOffer(bit)) { bad = bad + 1; }
		t0 = qc::VR_ARK_CanOffer (bit);
		if (!QI (t0))
		{
			bad = bad + 1.0f;
		}
		// if(VR_ARK_Model(bit) == "") { bad = bad + 1; }
		t0 = QCPP_SEQ (qc::VR_ARK_Model (bit), qstr::empty);
		if (QI (t0))
		{
			bad = bad + 1.0f;
		}
		// if((bits & bit) != 0) { bad = bad + 1; }
		if ((float)((int)bits & (int)bit) != 0.0f)
		{
			bad = bad + 1.0f;
		}
		// bits = bits | bit;
		bits = (float)((int)bits | (int)bit);
		// }
		i = i + 1.0f;
	}
	// return bad;
	return bad;
}

// vr_arena_perks_test.qc:113
void VR_APK2_OfferChecks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK2_OfferChecks);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float serial, later, i, t0;
	// VR_APK_Check(VR_ARK_CardCount() == 3, "a boss wave's clear offers three cards");
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 3.0f), qstr::a_boss_wave_s_clear_offers);
	// VR_APK_Check(VR_ARK_CardSerial() > 0, "and the offer is open for the panel to show");
	qc::VR_APK_Check (float (qc::VR_ARK_CardSerial () > 0.0f), qstr::and_the_offer_is_open_for);
	// VR_APK_Check(VR_APK_BadCard() == 0, "the three are apart: another perk each, a picture each, none already taken");
	qc::VR_APK_Check (float (qc::VR_APK_BadCard () == 0.0f), qstr::the_three_are_apart_another_perk);
	// VR_APK_Check((VR_APK2_CardBits() != 0) && VR_ARK_CountTaken() == 0, "an offer standing takes nothing by itself");
	t0 = qc::VR_APK2_CardBits () != 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARK_CountTaken () == 0.0f;
	}
	qc::VR_APK_Check (float (t0 && t1), qstr::an_offer_standing_takes_nothing_by);
	// VR_APK_Check(VR_ARK_OfferTurn(5) != VR_ARK_OfferTurn(10), "a later boss turns to another three");
	t0 = qc::VR_ARK_OfferTurn (5.0f);
	qc::VR_APK_Check (float (t0 != qc::VR_ARK_OfferTurn (10.0f)), qstr::a_later_boss_turns_to_another);
	// VR_APK_Check(VR_ARK_CardBit(-1) == 0 && VR_ARK_CardBit(3) == 0, "there is no card past the offer's");
	t0 = qc::VR_ARK_CardBit (-1.0f) == 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARK_CardBit (3.0f) == 0.0f;
	}
	qc::VR_APK_Check (float (t0 && t1), qstr::there_is_no_card_past_the);
	// float serial = VR_ARK_CardSerial();
	serial = qc::VR_ARK_CardSerial ();
	// VR_ARK_Take(ARK_QUAD);
	qc::VR_ARK_Take (G->TRUE_);
	// VR_ARK_Offer(10);
	qc::VR_ARK_Offer (10.0f);
	// float later = VR_APK2_CardBits();
	later = qc::VR_APK2_CardBits ();
	// VR_APK_Check(VR_ARK_CardCount() == 3, "a new offer replaces the cards open, it does not add to them");
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 3.0f), qstr::a_new_offer_replaces_the_cards);
	// VR_APK_Check(VR_ARK_CardSerial() > serial, "and it is a new offer for the panel (placed in front again)");
	qc::VR_APK_Check (float (qc::VR_ARK_CardSerial () > serial), qstr::and_it_is_a_new_offer);
	// VR_APK_Check((later & ARK_QUAD) == 0, "a perk this run took is not offered again");
	qc::VR_APK_Check (float ((float)((int)later & (int)G->TRUE_) == 0.0f), qstr::a_perk_this_run_took_is);
	// VR_APK_Check(later != 0, "and it still offers three");
	qc::VR_APK_Check (float (later != 0.0f), qstr::and_it_still_offers_three);
	// cvar_set("vr_arena_perks", "0");
	bi::cvar_set (qstr::vr_arena_perks, qstr::n0);
	// VR_ARK_Offer(15);
	qc::VR_ARK_Offer (15.0f);
	// VR_APK_Check(VR_ARK_CardCount() == 0, "vr_arena_perks 0: a boss wave's clear offers nothing");
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), qstr::vr_arena_perks_0_a_boss);
	// cvar_set("vr_arena_perks", "1");
	bi::cvar_set (qstr::vr_arena_perks, qstr::n1);
	// cvar_set("vr_arena_perk_count", "2");
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n2);
	// VR_ARK_Offer(20);
	qc::VR_ARK_Offer (20.0f);
	// VR_APK_Check(VR_ARK_CardCount() == 2, "vr_arena_perk_count says how many cards are offered");
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 2.0f), qstr::vr_arena_perk_count_says_how);
	// cvar_set("vr_arena_perk_count", "3");
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n3);
	// for(i = 0; i < ARK_POOL_N; i++) { VR_ARK_Take(VR_ARK_PoolBit(i)); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->FL_CLIENT_))
			break;
		qc::VR_ARK_Take (qc::VR_ARK_PoolBit (i));
		i = i + 1.0f;
	}
	// VR_ARK_Offer(25);
	qc::VR_ARK_Offer (25.0f);
	// VR_APK_Check(VR_ARK_CardCount() == 0, "a run that took every perk is offered nothing");
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), qstr::a_run_that_took_every_perk);
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// }
}

// vr_arena_perks_test.qc:151
void VR_APK2_PickChecks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK2_PickChecks);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float n, chosen, t0;
	// VR_ARK_Offer(5);
	qc::VR_ARK_Offer (5.0f);
	// float n = VR_ARK_CardCount();
	n = qc::VR_ARK_CardCount ();
	// float chosen = VR_ARK_CardBit(1);
	chosen = qc::VR_ARK_CardBit (1.0f);
	// VR_APK_Check(!VR_ARK_CardPick(n), "a pick past the last card takes nothing");
	qc::VR_APK_Check (float (!qc::VR_ARK_CardPick (n)), qstr::a_pick_past_the_last_card);
	// VR_APK_Check(VR_ARK_CountTaken() == 0 && VR_ARK_CardCount() == n, "and leaves the offer open");
	t0 = qc::VR_ARK_CountTaken () == 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARK_CardCount () == n;
	}
	qc::VR_APK_Check (float (t0 && t1), qstr::and_leaves_the_offer_open);
	// VR_APK_Check(VR_ARK_CardPick(1), "picking a card takes");
	qc::VR_APK_Check (qc::VR_ARK_CardPick (1.0f), qstr::picking_a_card_takes);
	// VR_APK_Check(VR_ARK_Has(chosen), "picking a card takes its perk");
	qc::VR_APK_Check (qc::VR_ARK_Has (chosen), qstr::picking_a_card_takes_its_perk);
	// VR_APK_Check(VR_ARK_CountTaken() == 1, "and exactly one perk: the choice is one of three");
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 1.0f), qstr::and_exactly_one_perk_the_choice);
	// VR_APK_Check(ar_mgr.ark_taken == chosen, "the perks not chosen stay untaken");
	qc::VR_APK_Check (float (E (G->ar_mgr)->ark_taken == chosen), qstr::the_perks_not_chosen_stay_untaken);
	// VR_APK_Check(VR_ARK_CardCount() == 0 && VR_ARK_CardSerial() == 0, "the cards go with it");
	t0 = qc::VR_ARK_CardCount () == 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARK_CardSerial () == 0.0f;
	}
	qc::VR_APK_Check (float (t0 && t1), qstr::the_cards_go_with_it);
	// VR_APK_Check(!VR_ARK_CardPick(0), "and a second pick of the same offer takes nothing");
	qc::VR_APK_Check (float (!qc::VR_ARK_CardPick (0.0f)), qstr::and_a_second_pick_of_the);
	// VR_APK_Check(VR_ARK_CountTaken() == 1, "one perk still");
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 1.0f), qstr::one_perk_still);
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// }
}

// vr_arena_perks_test.qc:170
void VR_APK2_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK2_Begin);
	// ark_t_step = 1;
	G->ark_t_step = 1.0f;
	// if(!ar_mgr)
	if (!G->ar_mgr)
	{
		// VR_APK_Check(FALSE, "the arena's director is not in this map (vr_arena 1 before the map, or vrarena)");
		qc::VR_APK_Check (G->cVR_OffHand, qstr::the_arena_s_director_is_not);
		// VR_APK_End();
		qc::VR_APK_End ();
		// return;
		return;
	}
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// VR_ARK_Offer(5); // (the fifth boss cleared)
	qc::VR_ARK_Offer (5.0f);
	// }
}

// vr_arena_perks_test.qc:185
void VR_APK2_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK2_Frame);
	// if(ark_t_step == 1) { ark_t_step = 2; return; } // (a frame, as a real clear's offer has)
	if (G->ark_t_step == 1.0f)
	{
		G->ark_t_step = 2.0f;
		return;
	}
	// if(ark_t_step == 2) { VR_APK2_OfferChecks(); ark_t_step = 3; return; }
	if (G->ark_t_step == 2.0f)
	{
		qc::VR_APK2_OfferChecks ();
		G->ark_t_step = 3.0f;
		return;
	}
	// if(ark_t_step == 3) { VR_APK2_PickChecks(); VR_APK_End(); return; }
	if (G->ark_t_step == 3.0f)
	{
		qc::VR_APK2_PickChecks ();
		qc::VR_APK_End ();
		return;
	}
	// }
}

// vr_arena_perks_test.qc:196
void VR_APK1_Pool ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK1_Pool);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float i, bit, seen, distinct, named, j, coloured, k, t0;
	glm::vec3 v0;
	// float seen = 0;
	seen = 0.0f;
	// float distinct = TRUE;
	distinct = G->TRUE_;
	// for(i = 0; i < ARK_POOL_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->FL_CLIENT_))
			break;
		// bit = VR_ARK_PoolBit(i);
		bit = qc::VR_ARK_PoolBit (i);
		// if(bit == 0) { distinct = FALSE; }
		if (bit == 0.0f)
		{
			distinct = G->cVR_OffHand;
		}
		// if((seen & bit) != 0) { distinct = FALSE; }
		if ((float)((int)seen & (int)bit) != 0.0f)
		{
			distinct = G->cVR_OffHand;
		}
		// seen = seen | bit;
		seen = (float)((int)seen | (int)bit);
		// }
		i = i + 1.0f;
	}
	// VR_APK_Check(distinct, "the pool holds seven distinct perks");
	qc::VR_APK_Check (distinct, qstr::the_pool_holds_seven_distinct_perks);
	// VR_APK_Check(VR_ARK_PoolBit(ARK_POOL_N) == 0, "the pool has nothing past its last rung");
	qc::VR_APK_Check (float (qc::VR_ARK_PoolBit (G->FL_CLIENT_) == 0.0f), qstr::the_pool_has_nothing_past_its);
	// float named = TRUE;
	named = G->TRUE_;
	// for(i = 0; i < ARK_POOL_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->FL_CLIENT_))
			break;
		// bit = VR_ARK_PoolBit(i);
		bit = qc::VR_ARK_PoolBit (i);
		// if(VR_ARK_Name(bit) == "") { named = FALSE; }
		t0 = QCPP_SEQ (qc::VR_ARK_Name (bit), qstr::empty);
		if (QI (t0))
		{
			named = G->cVR_OffHand;
		}
		// if(VR_ARK_What(bit) == "") { named = FALSE; }
		t0 = QCPP_SEQ (qc::VR_ARK_What (bit), qstr::empty);
		if (QI (t0))
		{
			named = G->cVR_OffHand;
		}
		// if(VR_ARK_Model(bit) == "") { named = FALSE; }
		t0 = QCPP_SEQ (qc::VR_ARK_Model (bit), qstr::empty);
		if (QI (t0))
		{
			named = G->cVR_OffHand;
		}
		// for(j = i + 1; j < ARK_POOL_N; j++)
		j = i + 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < G->FL_CLIENT_))
				break;
			// if(VR_ARK_Model(bit) == VR_ARK_Model(VR_ARK_PoolBit(j))) { named = FALSE; }
			t0 = qc::VR_ARK_Model (bit).bits ();
			t0 = QCPP_SEQ (QI (t0), qc::VR_ARK_Model (qc::VR_ARK_PoolBit (j)));
			if (QI (t0))
			{
				named = G->cVR_OffHand;
			}
			// }
			j = j + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// VR_APK_Check(named, "every perk is named, described, and wears a model no other perk wears");
	qc::VR_APK_Check (named, qstr::every_perk_is_named_described_and);
	// float coloured = TRUE;
	coloured = G->TRUE_;
	// for(i = 0; i < ARK_POOL_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->FL_CLIENT_))
			break;
		// bit = VR_ARK_PoolBit(i);
		bit = qc::VR_ARK_PoolBit (i);
		// if(VR_ARK_Colour(bit) == '0 0 0') { coloured = FALSE; }
		t0 = qveq (qc::VR_ARK_Colour (bit), glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QI (t0))
		{
			coloured = G->cVR_OffHand;
		}
		// if(strlen(VR_ARK_Name(bit)) > 14 || strlen(VR_ARK_What(bit)) > 64) { coloured = FALSE; }
		t0 = bi::strlen (Str (QI (qc::VR_ARK_Name (bit).bits ()))) > 14.0f;
		if (!QI (t0))
		{
			t1 = bi::strlen (Str (QI (qc::VR_ARK_What (bit).bits ()))) > 64.0f;
		}
		if (t0 || t1)
		{
			coloured = G->cVR_OffHand;
		}
		// for(k = i + 1; k < ARK_POOL_N; k++)
		k = i + 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < G->FL_CLIENT_))
				break;
			// if(VR_ARK_Colour(bit) == VR_ARK_Colour(VR_ARK_PoolBit(k))) { coloured = FALSE; }
			v0 = qc::VR_ARK_Colour (bit);
			t0 = qveq (v0, qc::VR_ARK_Colour (qc::VR_ARK_PoolBit (k)));
			if (QI (t0))
			{
				coloured = G->cVR_OffHand;
			}
			// }
			k = k + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// VR_APK_Check(coloured, "every perk's card has a colour no other card has, and text that fits a card");
	qc::VR_APK_Check (coloured, qstr::every_perk_s_card_has_a);
	// cvar_set("vr_arena_perk_count", "9");
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n9);
	// VR_APK_Check(VR_ARK_Opt_Count() == ARK_POOL_N, "the offer count is clamped to the pool's size");
	F (OFS_RETURN) = qc::VR_ARK_Opt_Count ();
	qc::VR_APK_Check (float (F (OFS_RETURN) == G->FL_CLIENT_), qstr::the_offer_count_is_clamped_to);
	// cvar_set("vr_arena_perk_count", "0");
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n0);
	// VR_APK_Check(VR_ARK_Opt_Count() == 1, "at least one perk is offered");
	qc::VR_APK_Check (float (qc::VR_ARK_Opt_Count () == 1.0f), qstr::at_least_one_perk_is_offered);
	// cvar_set("vr_arena_perk_count", "3");
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n3);
	// VR_APK_Check(VR_ARK_Opt_Count() == 3, "three perks are offered by default");
	qc::VR_APK_Check (float (qc::VR_ARK_Opt_Count () == 3.0f), qstr::three_perks_are_offered_by_default);
	// cvar_set("vr_arena_perks", "0");
	bi::cvar_set (qstr::vr_arena_perks, qstr::n0);
	// VR_APK_Check(!VR_ARK_Opt_On(), "vr_arena_perks 0 turns the offer off");
	qc::VR_APK_Check (float (!qc::VR_ARK_Opt_On ()), qstr::vr_arena_perks_0_turns_the);
	// cvar_set("vr_arena_perks", "1");
	bi::cvar_set (qstr::vr_arena_perks, qstr::n1);
	// VR_APK_Check(VR_ARK_Opt_On(), "vr_arena_perks 1 (the default) leaves the offer on");
	qc::VR_APK_Check (qc::VR_ARK_Opt_On (), qstr::vr_arena_perks_1_the_default);
	// }
}

// vr_arena_perks_test.qc:258
void VR_APK1_State ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK1_State);
	float i;
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// VR_APK_Check(!VR_ARK_Has(ARK_QUAD), "a fresh run has taken no perk");
	qc::VR_APK_Check (float (!qc::VR_ARK_Has (G->TRUE_)), qstr::a_fresh_run_has_taken_no);
	// VR_APK_Check(VR_ARK_CountTaken() == 0, "a fresh run counts no perk taken");
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 0.0f), qstr::a_fresh_run_counts_no_perk);
	// VR_APK_Check(VR_ARK_CountLeft() == ARK_POOL_N, "a fresh run may offer every perk in the pool");
	F (OFS_RETURN) = qc::VR_ARK_CountLeft ();
	qc::VR_APK_Check (float (F (OFS_RETURN) == G->FL_CLIENT_), qstr::a_fresh_run_may_offer_every);
	// VR_APK_Check(VR_ARK_Take(ARK_QUAD), "a perk can be taken");
	qc::VR_APK_Check (qc::VR_ARK_Take (G->TRUE_), qstr::a_perk_can_be_taken);
	// VR_APK_Check(VR_ARK_Has(ARK_QUAD), "the director keeps the perk the player took");
	qc::VR_APK_Check (qc::VR_ARK_Has (G->TRUE_), qstr::the_director_keeps_the_perk_the);
	// VR_APK_Check(!VR_ARK_Take(ARK_QUAD), "the same perk is not taken twice");
	qc::VR_APK_Check (float (!qc::VR_ARK_Take (G->TRUE_)), qstr::the_same_perk_is_not_taken);
	// VR_APK_Check(VR_ARK_CountTaken() == 1, "and the run holds exactly one");
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 1.0f), qstr::and_the_run_holds_exactly_one);
	// VR_APK_Check(!VR_ARK_CanOffer(ARK_QUAD), "a perk already taken is not offered again");
	qc::VR_APK_Check (float (!qc::VR_ARK_CanOffer (G->TRUE_)), qstr::a_perk_already_taken_is_not);
	// VR_APK_Check(VR_ARK_CanOffer(ARK_FEED), "a perk not taken still may be offered");
	qc::VR_APK_Check (qc::VR_ARK_CanOffer (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_), qstr::a_perk_not_taken_still_may);
	// for(i = 0; i < ARK_POOL_N; i++) { VR_ARK_Take(VR_ARK_PoolBit(i)); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->FL_CLIENT_))
			break;
		qc::VR_ARK_Take (qc::VR_ARK_PoolBit (i));
		i = i + 1.0f;
	}
	// VR_APK_Check(VR_ARK_CountLeft() == 0, "a run that took every perk has nothing left to offer");
	qc::VR_APK_Check (float (qc::VR_ARK_CountLeft () == 0.0f), qstr::a_run_that_took_every_perk_2);
	// }
}

// vr_arena_perks_test.qc:278
void VR_APK1_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK1_Run);
	// if(!ar_mgr)
	if (!G->ar_mgr)
	{
		// VR_APK_Check(FALSE, "the arena's director is not in this map (vr_arena 1 before the map, or vrarena)");
		F (OFS_PARM0) = G->cVR_OffHand;
		I (OFS_PARM1) = qstr::the_arena_s_director_is_not.id ();
		QCPP_CALL (765421, 2, qct::VR_APK_Check);
		// return;
		return;
	}
	// VR_APK1_Pool();
	qc::VR_APK1_Pool ();
	// VR_APK1_State();
	qc::VR_APK1_State ();
	// }
}

// vr_arena_perks_test.qc:294
void VR_APK3_Save ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Save);
	// ark_t_p = VR_PlayerAlive();
	G->ark_t_p = qc::VR_PlayerAlive ();
	// if(!ark_t_p) { return; }
	if (!G->ark_t_p)
	{
		return;
	}
	// ark_t_saved = 1;
	G->ark_t_saved = 1.0f;
	// ark_t_health0 = ark_t_p.health;
	G->ark_t_health0 = E (G->ark_t_p)->health;
	// ark_t_max0 = ark_t_p.max_health;
	G->ark_t_max0 = E (G->ark_t_p)->max_health;
	// ark_t_armor0 = ark_t_p.armorvalue;
	G->ark_t_armor0 = E (G->ark_t_p)->armorvalue;
	// ark_t_items0 = ark_t_p.items;
	G->ark_t_items0 = E (G->ark_t_p)->items;
	// ark_t_shells0 = VR_AmmoUtil_GetAmmoCountByAmmoId(ark_t_p, AID_SHELLS);
	G->ark_t_shells0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->ark_t_p, G->TRUE_);
	// ark_t_quad0 = ark_t_p.super_damage_finished;
	G->ark_t_quad0 = E (G->ark_t_p)->super_damage_finished;
	// }
}

// vr_arena_perks_test.qc:307
void VR_APK3_Restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Restore);
	float t1;
	// if(!ark_t_saved || !ark_t_p) { return; }
	t1 = QCPP_ENOT (G->ark_t_p);
	if ((!G->ark_t_saved) || t1)
	{
		return;
	}
	// ark_t_p.armorvalue = ark_t_armor0;
	G->ark_t_p.set (&qfields::armorvalue, G->ark_t_armor0);
	// ark_t_p.items = ark_t_items0;
	G->ark_t_p.set (&qfields::items, G->ark_t_items0);
	// ark_t_p.max_health = ark_t_max0;
	G->ark_t_p.set (&qfields::max_health, G->ark_t_max0);
	// ark_t_p.health = ark_t_health0;
	G->ark_t_p.set (&qfields::health, G->ark_t_health0);
	// if(ark_t_p.max_health > 0 && ark_t_p.health > ark_t_p.max_health) { ark_t_p.health = ark_t_p.max_health; }
	if (E (G->ark_t_p)->max_health > 0.0f && E (G->ark_t_p)->health > E (G->ark_t_p)->max_health)
	{
		G->ark_t_p.set (&qfields::health, E (G->ark_t_p)->max_health);
	}
	// VR_AmmoUtil_SetAmmoCountByAmmoId(ark_t_p, AID_SHELLS, ark_t_shells0);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, G->TRUE_, G->ark_t_shells0);
	// ark_t_p.super_damage_finished = ark_t_quad0;
	G->ark_t_p.set (&qfields::super_damage_finished, G->ark_t_quad0);
	// ark_t_saved = 0;
	G->ark_t_saved = 0.0f;
	// }
}

// vr_arena_perks_test.qc:321
float VR_APK_Near (float xA, float xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_Near);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float t0;
	// return (xA > xB - 0.01) && (xA < xB + 0.01);
	t0 = xA > (xB - 0.00999999978f);
	if (QI (t0))
	{
		t1 = xA < (xB + 0.00999999978f);
	}
	return t0 && t1;
}

// vr_arena_perks_test.qc:327
void VR_APK3_Kill (Ent e, Ent by, float xKind)
{
	const FnFrame frame (fnum::VR_APK3_Kill);
	// VR_Hit_Begin(xKind, -1, '0 0 0', '0 0 0');
	qc::VR_Hit_Begin (xKind, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// VR_ARK_Kill(e, by);
	qc::VR_ARK_Kill (e, by);
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// }
}

// vr_arena_perks_test.qc:334
void VR_APK3_Off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Off);
	int t0;
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// ark_t_p.armorvalue = 0;
	G->ark_t_p.set (&qfields::armorvalue, 0.0f);
	// VR_ARK_ArmorBonus(ark_t_p, 100);
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 100.0f);
	// VR_APK_Check(ark_t_p.armorvalue == 0, "with no perk taken picked up armour is worth what it always was");
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 0.0f), qstr::with_no_perk_taken_picked_up);
	// ark_t_p.health = 50;
	G->ark_t_p.set (&qfields::health, 50.0f);
	// VR_ARK_Decap(world, ark_t_p, 1);
	qc::VR_ARK_Decap (G->world, G->ark_t_p, 1.0f);
	// VR_APK_Check(ark_t_p.health == 50, "with no perk taken a beheading heals nobody");
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 50.0f), qstr::with_no_perk_taken_a_beheading);
	// ark_t_p.super_damage_finished = 0;
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	// VR_APK3_Kill(world, ark_t_p, QVR_HITKIND_MELEE);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, G->TRUE_);
	// VR_APK_Check(ark_t_p.health == 50, "with no perk taken a hand kill heals nobody");
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 50.0f), qstr::with_no_perk_taken_a_hand);
	// VR_APK_Check(ark_t_p.super_damage_finished == 0, "with no perk taken a hand kill gives no quad");
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished == 0.0f), qstr::with_no_perk_taken_a_hand_2);
	// VR_APK_Check(!VR_ARK_Kept(), "with no perk taken the arena's gun cap is as set");
	qc::VR_APK_Check (float (!qc::VR_ARK_Kept ()), qstr::with_no_perk_taken_the_arena);
	// VR_APK_Check(ark_t_p.max_health == VR_MaxHealth(ark_t_p), "with no perk taken health tops at what it always did");
	t0 = QI (E (G->ark_t_p)->max_health);
	qc::VR_APK_Check (float (QF (t0) == qc::VR_MaxHealth (G->ark_t_p)), qstr::with_no_perk_taken_health_tops);
	// }
}

// vr_arena_perks_test.qc:355
void VR_APK3_Quad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Quad);
	// ar_mgr.ark_taken = ARK_QUAD;
	G->ar_mgr.set (&qfields::ark_taken, G->TRUE_);
	// ark_t_p.super_damage_finished = 0;
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	// VR_APK3_Kill(world, ark_t_p, QVR_HITKIND_MELEE);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, G->TRUE_);
	// VR_APK_Check(ark_t_p.super_damage_finished > time, "Quad Strike: a foe killed with the hands brings the quad");
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished > G->time), qstr::quad_strike_a_foe_killed_with);
	// VR_APK_Check(VR_APK_Near(ark_t_p.super_damage_finished - time, ARK_QUAD_SECS), "and it lasts 2 seconds, no longer");
	qc::VR_APK_Check (qc::VR_APK_Near (E (G->ark_t_p)->super_damage_finished - G->time, G->VR_ATT_DAGGER_),
	                  qstr::and_it_lasts_2_seconds_no);
	// VR_APK_Check(ark_t_p.super_time == 1, "and it is the shipped quad the arena borrows");
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_time == 1.0f), qstr::and_it_is_the_shipped_quad);
	// ark_t_p.super_damage_finished = 0;
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	// VR_APK3_Kill(world, ark_t_p, QVR_HITKIND_SHOT);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, G->AID_LAVA_NAILS_);
	// VR_APK_Check(ark_t_p.super_damage_finished == 0, "Quad Strike: a kill that was not a swing of a hand gives nothing");
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished == 0.0f), qstr::quad_strike_a_kill_that_was);
	// ark_t_p.super_damage_finished = 0;
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	// VR_APK3_Kill(world, world, QVR_HITKIND_MELEE);
	qc::VR_APK3_Kill (G->world, G->world, G->TRUE_);
	// VR_APK_Check(ark_t_p.super_damage_finished == 0, "Quad Strike: a foe another foe killed is nobody's perk");
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished == 0.0f), qstr::quad_strike_a_foe_another_foe);
	// ark_t_p.super_damage_finished = time + 25; // (a picked-up Quad Damage with 25 s left)
	G->ark_t_p.set (&qfields::super_damage_finished, G->time + 25.0f);
	// VR_APK3_Kill(world, ark_t_p, QVR_HITKIND_MELEE);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, G->TRUE_);
	// VR_APK_Check(VR_APK_Near(ark_t_p.super_damage_finished - time, 25), "Quad Strike never cuts a longer quad short");
	qc::VR_APK_Check (qc::VR_APK_Near (E (G->ark_t_p)->super_damage_finished - G->time, 25.0f),
	                  qstr::quad_strike_never_cuts_a_longer);
	// ark_t_p.super_damage_finished = 0;
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	// ark_t_quad_at = time + ARK_QUAD_SECS + 0.5; // (measured again once its 2 seconds are past)
	G->ark_t_quad_at = (G->time + G->VR_ATT_DAGGER_) + 0.5f;
	// }
}

// vr_arena_perks_test.qc:381
void VR_APK3_QuadLate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_QuadLate);
	// VR_APK_Check(ark_t_p.super_damage_finished <= time, "Quad Strike: and it is gone again 2 seconds later");
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished <= G->time), qstr::quad_strike_and_it_is_gone);
	// }
}

// vr_arena_perks_test.qc:386
void VR_APK3_Feed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Feed);
	// ar_mgr.ark_taken = ARK_FEED;
	G->ar_mgr.set (&qfields::ark_taken, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// ar_mgr.ark_feed_at = 0;
	G->ar_mgr.set (&qfields::ark_feed_at, 0.0f);
	// ark_t_p.health = 50;
	G->ark_t_p.set (&qfields::health, 50.0f);
	// VR_APK3_Kill(world, ark_t_p, QVR_HITKIND_SHOT);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, G->AID_LAVA_NAILS_);
	// VR_APK_Check(ark_t_p.health == 55, "Feeder: a kill restores 5 health");
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 55.0f), qstr::feeder_a_kill_restores_5_health);
	// VR_APK3_Kill(world, ark_t_p, QVR_HITKIND_SHOT);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, G->AID_LAVA_NAILS_);
	// VR_APK_Check(ark_t_p.health == 55, "Feeder: and no more than once a second");
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 55.0f), qstr::feeder_and_no_more_than_once);
	// ar_mgr.ark_feed_at = time + 1;
	G->ar_mgr.set (&qfields::ark_feed_at, G->time + 1.0f);
	// VR_APK3_Kill(world, ark_t_p, QVR_HITKIND_SHOT);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, G->AID_LAVA_NAILS_);
	// VR_APK_Check(ark_t_p.health == 55, "Feeder: the next kill waits for its second");
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 55.0f), qstr::feeder_the_next_kill_waits_for);
	// ar_mgr.ark_feed_at = time;
	G->ar_mgr.set (&qfields::ark_feed_at, G->time);
	// VR_APK3_Kill(world, ark_t_p, QVR_HITKIND_SHOT);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, G->AID_LAVA_NAILS_);
	// VR_APK_Check(ark_t_p.health == 60, "Feeder: once its second is past a kill restores 5 again");
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 60.0f), qstr::feeder_once_its_second_is_past);
	// ark_t_p.health = ark_t_p.max_health - 2;
	G->ark_t_p.set (&qfields::health, E (G->ark_t_p)->max_health - 2.0f);
	// ar_mgr.ark_feed_at = time; // (the last kill is the cap check, not the gap: let it feed)
	G->ar_mgr.set (&qfields::ark_feed_at, G->time);
	// VR_APK3_Kill(world, ark_t_p, QVR_HITKIND_SHOT);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, G->AID_LAVA_NAILS_);
	// VR_APK_Check(ark_t_p.health == ark_t_p.max_health, "Feeder: never past what health tops at");
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == E (G->ark_t_p)->max_health),
	                  qstr::feeder_never_past_what_health_tops);
	// }
}

// vr_arena_perks_test.qc:412
void VR_APK3_Snap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Snap);
	// ar_mgr.ark_taken = ARK_SNAP;
	G->ar_mgr.set (&qfields::ark_taken, G->VR_ATT_DAGGER_);
	// ark_t_p.health = 50;
	G->ark_t_p.set (&qfields::health, 50.0f);
	// VR_ARK_Decap(world, ark_t_p, 1);
	qc::VR_ARK_Decap (G->world, G->ark_t_p, 1.0f);
	// VR_APK_Check(ark_t_p.health == 70, "Neck Snapper: a foe beheaded restores 20 health");
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 70.0f), qstr::neck_snapper_a_foe_beheaded_restores);
	// ark_t_p.health = ark_t_p.max_health - 5;
	G->ark_t_p.set (&qfields::health, E (G->ark_t_p)->max_health - 5.0f);
	// VR_ARK_Decap(world, ark_t_p, 1);
	qc::VR_ARK_Decap (G->world, G->ark_t_p, 1.0f);
	// VR_APK_Check(ark_t_p.health == ark_t_p.max_health, "Neck Snapper: never past what health tops at");
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == E (G->ark_t_p)->max_health),
	                  qstr::neck_snapper_never_past_what_health);
	// ark_t_p.health = 50;
	G->ark_t_p.set (&qfields::health, 50.0f);
	// VR_ARK_Decap(world, world, 1);
	qc::VR_ARK_Decap (G->world, G->world, 1.0f);
	// VR_APK_Check(ark_t_p.health == 50, "Neck Snapper: a foe beheaded by someone who is not a player heals nobody");
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 50.0f), qstr::neck_snapper_a_foe_beheaded_by);
	// }
}

// vr_arena_perks_test.qc:429
void VR_APK3_Iron ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Iron);
	// ar_mgr.ark_taken = ARK_IRON;
	G->ar_mgr.set (&qfields::ark_taken, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ark_t_p.armorvalue = 0;
	G->ark_t_p.set (&qfields::armorvalue, 0.0f);
	// VR_ARK_ArmorBonus(ark_t_p, 100);
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 100.0f);
	// VR_APK_Check(ark_t_p.armorvalue == 125, "Iron Skin: green armour is worth 125, not 100");
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 125.0f), qstr::iron_skin_green_armour_is_worth);
	// VR_ARK_ArmorBonus(ark_t_p, 150);
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 150.0f);
	// VR_APK_Check(ark_t_p.armorvalue == 175, "Iron Skin: yellow armour is worth 175, not 150");
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 175.0f), qstr::iron_skin_yellow_armour_is_worth);
	// VR_ARK_ArmorBonus(ark_t_p, 200);
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 200.0f);
	// VR_APK_Check(ark_t_p.armorvalue == 225, "Iron Skin: red armour is worth 225, not 200");
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 225.0f), qstr::iron_skin_red_armour_is_worth);
	// VR_APK_Check(ark_t_p.armorvalue - 200 == ARK_IRON_ARM, "Iron Skin: never more than 25 past what the armour is worth");
	qc::VR_APK_Check (float ((E (G->ark_t_p)->armorvalue - 200.0f) == G->IID_ROCKETS_), qstr::iron_skin_never_more_than_25);
	// }
}

// vr_arena_perks_test.qc:445
void VR_APK3_Wind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Wind);
	int t0;
	// ar_mgr.ark_taken = ARK_WIND;
	G->ar_mgr.set (&qfields::ark_taken, G->FL_CLIENT_);
	// ark_t_p.max_health = VR_MaxHealth(ark_t_p);
	F (OFS_RETURN) = qc::VR_MaxHealth (G->ark_t_p);
	G->ark_t_p.set (&qfields::max_health, F (OFS_RETURN));
	// VR_ARK_SecondWind();
	qc::VR_ARK_SecondWind ();
	// VR_APK_Check(ark_t_p.max_health == VR_MaxHealth(ark_t_p) + ARK_WIND_HP, "Second Wind: health reaches 15 past its normal top");
	t0 = QI (E (G->ark_t_p)->max_health);
	F (OFS_RETURN) = qc::VR_MaxHealth (G->ark_t_p);
	qc::VR_APK_Check (float (QF (t0) == (F (OFS_RETURN) + G->VR_GRAB_AMMO_POUCH_)),
	                  qstr::second_wind_health_reaches_15_past);
	// VR_ARK_SecondWind();
	qc::VR_ARK_SecondWind ();
	// VR_APK_Check(ark_t_p.max_health == VR_MaxHealth(ark_t_p) + ARK_WIND_HP, "Second Wind: and does not creep up when said again");
	t0 = QI (E (G->ark_t_p)->max_health);
	F (OFS_RETURN) = qc::VR_MaxHealth (G->ark_t_p);
	qc::VR_APK_Check (float (QF (t0) == (F (OFS_RETURN) + G->VR_GRAB_AMMO_POUCH_)), qstr::second_wind_and_does_not_creep);
	// ark_t_p.max_health = VR_MaxHealth(ark_t_p); // (as if a fresh level: back to the ordinary top, and full)
	F (OFS_RETURN) = qc::VR_MaxHealth (G->ark_t_p);
	G->ark_t_p.set (&qfields::max_health, F (OFS_RETURN));
	// ark_t_p.health = VR_MaxHealth(ark_t_p);
	F (OFS_RETURN) = qc::VR_MaxHealth (G->ark_t_p);
	G->ark_t_p.set (&qfields::health, F (OFS_RETURN));
	// VR_ARK_SecondWind();
	qc::VR_ARK_SecondWind ();
	// VR_APK_Check(ark_t_p.health == VR_MaxHealth(ark_t_p) + ARK_WIND_HP, "Second Wind: full at the old top comes up with it");
	t0 = QI (E (G->ark_t_p)->health);
	F (OFS_RETURN) = qc::VR_MaxHealth (G->ark_t_p);
	qc::VR_APK_Check (float (QF (t0) == (F (OFS_RETURN) + G->VR_GRAB_AMMO_POUCH_)), qstr::second_wind_full_at_the_old);
	// }
}

// vr_arena_perks_test.qc:462
void VR_APK3_Quart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Quart);
	// ar_mgr.ark_taken = ARK_QUART;
	G->ar_mgr.set (&qfields::ark_taken, G->FL_MONSTER_);
	// ark_t_p.items = IT_SHOTGUN;
	G->ark_t_p.set (&qfields::items, G->TRUE_);
	// VR_AmmoUtil_SetAmmoCountByAmmoId(ark_t_p, AID_SHELLS, 10);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, G->TRUE_, 10.0f);
	// VR_APK_Check(VR_ARK_Quartermaster(ark_t_p) == ARK_QUART_AMMO, "Quartermaster: 15 rounds for a wave cleared");
	F (OFS_RETURN) = qc::VR_ARK_Quartermaster (G->ark_t_p);
	qc::VR_APK_Check (float (F (OFS_RETURN) == G->VR_GRAB_AMMO_POUCH_), qstr::quartermaster_15_rounds_for_a_wave);
	// VR_APK_Check(VR_AmmoUtil_GetAmmoCountByAmmoId(ark_t_p, AID_SHELLS) == 25, "Quartermaster: and the rounds are in the player");
	qc::VR_APK_Check (float (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->ark_t_p, G->TRUE_) == 25.0f),
	                  qstr::quartermaster_and_the_rounds_are_in);
	// VR_AmmoUtil_SetAmmoCountByAmmoId(ark_t_p, AID_SHELLS, VR_MaxAmmo(ark_t_p, AID_SHELLS));
	F (OFS_RETURN) = qc::VR_MaxAmmo (G->ark_t_p, G->TRUE_);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, G->TRUE_, F (OFS_RETURN));
	// VR_APK_Check(VR_ARK_Quartermaster(ark_t_p) == 0, "Quartermaster: nothing for a player already carrying all he may");
	qc::VR_APK_Check (float (qc::VR_ARK_Quartermaster (G->ark_t_p) == 0.0f), qstr::quartermaster_nothing_for_a_player);
	// VR_AmmoUtil_SetAmmoCountByAmmoId(ark_t_p, AID_SHELLS, 10);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, G->TRUE_, 10.0f);
	// ark_t_p.items = 0;
	G->ark_t_p.set (&qfields::items, 0.0f);
	// VR_APK_Check(VR_ARK_Quartermaster(ark_t_p) == 0, "Quartermaster: nothing for ammunition no gun of his uses");
	qc::VR_APK_Check (float (qc::VR_ARK_Quartermaster (G->ark_t_p) == 0.0f), qstr::quartermaster_nothing_for_ammunition_no);
	// ark_t_p.items = IT_SHOTGUN;
	G->ark_t_p.set (&qfields::items, G->TRUE_);
	// VR_AmmoUtil_SetAmmoCountByAmmoId(ark_t_p, AID_SHELLS, 10);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, G->TRUE_, 10.0f);
	// VR_ARK_WaveDone(3); // (an ordinary wave: no boss, so no cards either)
	qc::VR_ARK_WaveDone (3.0f);
	// VR_APK_Check(VR_AmmoUtil_GetAmmoCountByAmmoId(ark_t_p, AID_SHELLS) == 25, "Quartermaster: a wave's clear is what hands it out");
	qc::VR_APK_Check (float (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->ark_t_p, G->TRUE_) == 25.0f),
	                  qstr::quartermaster_a_wave_s_clear_is);
	// VR_APK_Check(VR_ARK_CardCount() == 0, "and an ordinary wave clear still offers nothing");
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), qstr::and_an_ordinary_wave_clear_still);
	// }
}

// vr_arena_perks_test.qc:485
void VR_APK3_Spoils ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Spoils);
	float gun0;
	// ar_mgr.ark_taken = ARK_SPOIL;
	G->ar_mgr.set (&qfields::ark_taken, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// float gun0 = cvar_hget(cvarh_vr_arena_gun_max);
	gun0 = qbi::cvar_hget (G->cvarh_vr_arena_gun_max);
	// cvar_set("vr_arena_gun_max", "24");
	bi::cvar_set (qstr::vr_arena_gun_max, qstr::n24);
	// VR_APK_Check(VR_ARK_Kept(), "Spoils: taken");
	qc::VR_APK_Check (qc::VR_ARK_Kept (), qstr::spoils_taken);
	// VR_APK_Check(VR_ARENA_GunMost() == 48, "Spoils: taken, twice vr_arena_gun_max of the foes' guns lie about");
	qc::VR_APK_Check (float (qc::VR_ARENA_GunMost () == 48.0f), qstr::spoils_taken_twice_vr_arena_gun);
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// VR_APK_Check(!VR_ARK_Kept(), "Spoils: not taken");
	qc::VR_APK_Check (float (!qc::VR_ARK_Kept ()), qstr::spoils_not_taken);
	// VR_APK_Check(VR_ARENA_GunMost() == 24, "Spoils: not taken, vr_arena_gun_max of them");
	qc::VR_APK_Check (float (qc::VR_ARENA_GunMost () == 24.0f), qstr::spoils_not_taken_vr_arena_gun);
	// cvar_set("vr_arena_gun_max", ftos(gun0));
	bi::cvar_set (qstr::vr_arena_gun_max, Str (QI (bi::ftos (gun0).bits ())));
	// VR_APK_Check(VR_ARK_Running(), "Spoils: and the perks only ever work inside a running arena run");
	qc::VR_APK_Check (qc::VR_ARK_Running (), qstr::spoils_and_the_perks_only_ever);
	// }
}

// vr_arena_perks_test.qc:501
float VR_APK_CountEnts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK_CountEnts);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// for(e = nextent(world); e; e = nextent(e)) { n = n + 1; }
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		n = n + 1.0f;
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return n;
	return n;
}

// vr_arena_perks_test.qc:509
void VR_APK3_NoField ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_NoField);
	float ents0, walk0;
	int t0;
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// float ents0 = VR_APK_CountEnts();
	ents0 = qc::VR_APK_CountEnts ();
	// float walk0 = ar_item_next;
	walk0 = G->ar_item_next;
	// VR_ARK_Offer(5); // (wave 5 is a boss wave: this is what a real boss clear does)
	qc::VR_ARK_Offer (5.0f);
	// VR_APK_Check(VR_ARK_CardCount() == VR_ARK_Opt_Count(), "a boss wave's clear offers all the cards it says");
	t0 = QI (qc::VR_ARK_CardCount ());
	qc::VR_APK_Check (float (QF (t0) == qc::VR_ARK_Opt_Count ()), qstr::a_boss_wave_s_clear_offers_2);
	// VR_APK_Check(VR_APK_BadCard() == 0, "every card shows a real item's model and offers its own perk");
	qc::VR_APK_Check (float (qc::VR_APK_BadCard () == 0.0f), qstr::every_card_shows_a_real_item);
	// VR_APK_Check(VR_APK_CountEnts() == ents0, "the offer puts nothing in the field: its cards are the panel's");
	qc::VR_APK_Check (float (qc::VR_APK_CountEnts () == ents0), qstr::the_offer_puts_nothing_in_the);
	// VR_APK_Check(ar_item_next == walk0, "and the wave's drops keep the item points they had");
	qc::VR_APK_Check (float (G->ar_item_next == walk0), qstr::and_the_wave_s_drops_keep);
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// }
}

// vr_arena_perks_test.qc:525
void VR_APK3_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Begin);
	// if(!ar_mgr)
	if (!G->ar_mgr)
	{
		// VR_APK_Check(FALSE, "the arena's director is not in this map (vr_arena 1 before the map, or vrarena)");
		qc::VR_APK_Check (G->cVR_OffHand, qstr::the_arena_s_director_is_not);
		// VR_APK_End();
		qc::VR_APK_End ();
		// return;
		return;
	}
	// VR_APK3_Save();
	qc::VR_APK3_Save ();
	// if(!ark_t_p)
	if (!G->ark_t_p)
	{
		// VR_APK_Check(FALSE, "no player to work on");
		qc::VR_APK_Check (G->cVR_OffHand, qstr::no_player_to_work_on);
		// VR_APK_End();
		qc::VR_APK_End ();
		// return;
		return;
	}
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// ar_mgr.ark_feed_at = 0;
	G->ar_mgr.set (&qfields::ark_feed_at, 0.0f);
	// VR_APK3_Off();
	qc::VR_APK3_Off ();
	// VR_APK3_Quad();
	qc::VR_APK3_Quad ();
	// ark_t_step = 1;
	G->ark_t_step = 1.0f;
	// }
}

// vr_arena_perks_test.qc:549
void VR_APK3_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK3_Frame);
	// if(ark_t_step == 1)
	if (G->ark_t_step == 1.0f)
	{
		// if(time < ark_t_quad_at) { return; }
		if (G->time < G->ark_t_quad_at)
		{
			return;
		}
		// VR_APK3_QuadLate();
		qc::VR_APK3_QuadLate ();
		// ark_t_step = 2;
		G->ark_t_step = 2.0f;
		// return;
		return;
	}
	// if(ark_t_step == 2) { VR_APK3_Feed(); ark_t_step = 3; return; }
	if (G->ark_t_step == 2.0f)
	{
		qc::VR_APK3_Feed ();
		G->ark_t_step = 3.0f;
		return;
	}
	// if(ark_t_step == 3) { VR_APK3_Snap(); ark_t_step = 4; return; }
	if (G->ark_t_step == 3.0f)
	{
		qc::VR_APK3_Snap ();
		G->ark_t_step = 4.0f;
		return;
	}
	// if(ark_t_step == 4) { VR_APK3_Iron(); ark_t_step = 5; return; }
	if (G->ark_t_step == 4.0f)
	{
		qc::VR_APK3_Iron ();
		G->ark_t_step = 5.0f;
		return;
	}
	// if(ark_t_step == 5) { VR_APK3_Wind(); ark_t_step = 6; return; }
	if (G->ark_t_step == 5.0f)
	{
		qc::VR_APK3_Wind ();
		G->ark_t_step = 6.0f;
		return;
	}
	// if(ark_t_step == 6) { VR_APK3_Quart(); ark_t_step = 7; return; }
	if (G->ark_t_step == 6.0f)
	{
		qc::VR_APK3_Quart ();
		G->ark_t_step = 7.0f;
		return;
	}
	// if(ark_t_step == 7) { VR_APK3_NoField(); ark_t_step = 8; return; }
	if (G->ark_t_step == 7.0f)
	{
		qc::VR_APK3_NoField ();
		G->ark_t_step = 8.0f;
		return;
	}
	// VR_APK3_Spoils();
	qc::VR_APK3_Spoils ();
	// VR_APK3_Restore();
	qc::VR_APK3_Restore ();
	// VR_APK_End();
	qc::VR_APK_End ();
	// }
}

// vr_arena_perks_test.qc:576
float VR_APK4_KillOne ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK4_KillOne);
	int p, e, next;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(p == world) { return 0; }
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	// entity e = findflags(world, ar_slot, ar_wave);
	e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, ar_slot, ar_wave);
		next = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
		// if(e.health > 0 && e.takedamage) { T_Damage(e, p, p, e.health + 100); return 1; }
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + 100.0f);
			return 1.0f;
		}
		// e = next;
		e = next;
	}
	// }
	// return 0;
	return 0.0f;
}

// vr_arena_perks_test.qc:591
void VR_APK4_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK4_Begin);
	// if(!ar_mgr)
	if (!G->ar_mgr)
	{
		// VR_APK_Check(FALSE, "the arena's director is not in this map (vr_arena 1 before the map, or vrarena)");
		qc::VR_APK_Check (G->cVR_OffHand, qstr::the_arena_s_director_is_not);
		// VR_APK_End();
		qc::VR_APK_End ();
		// return;
		return;
	}
	// VR_APK3_Save();
	qc::VR_APK3_Save ();
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// cvar_set("vr_arena_max_alive", "2");   // (small waves: the drive to the first boss wave has to fit in a test)
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n2);
	// cvar_set("vr_arena_wave_size", "1");   // (the ladder's own counts: 1.8 since 2026-11-12, its waves too long for 90 s)
	bi::cvar_set (qstr::vr_arena_wave_size, qstr::n1);
	// cvar_set("vr_arena_wave_rest", "1");
	bi::cvar_set (qstr::vr_arena_wave_rest, qstr::n1);
	// cvar_set("vr_arena_countdown", "0"); // (no countdown: the perk tests time their own waves)
	bi::cvar_set (qstr::vr_arena_countdown, qstr::n0);
	// ark_t_until = time + 90;
	G->ark_t_until = G->time + 90.0f;
	// ark_t_step = 1;
	G->ark_t_step = 1.0f;
	// dprint("arena_full: driving this map's arena to its first boss wave\n");
	bi::dprint (qstr::arena_full_driving_this_map_s);
	// }
}

// vr_arena_perks_test.qc:611
void VR_APK4_OfferChecks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK4_OfferChecks);
	float boss, chosen, t0;
	// float boss = cvar_hget(cvarh_vr_arena_boss_every);
	boss = qbi::cvar_hget (G->cvarh_vr_arena_boss_every);
	// VR_APK_Check(ar_wave >= boss, "the run reached its first boss wave");
	qc::VR_APK_Check (float (G->ar_wave >= boss), qstr::the_run_reached_its_first_boss);
	// VR_APK_Check(VR_ARENA_IsBossWave(ar_mgr.ark_offer_wave), "the offer came from a boss wave's clear");
	qc::VR_APK_Check (qc::VR_ARENA_IsBossWave (E (G->ar_mgr)->ark_offer_wave), qstr::the_offer_came_from_a_boss);
	// VR_APK_Check(VR_ARK_CountTaken() == 0, "the offer itself takes no perk");
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 0.0f), qstr::the_offer_itself_takes_no_perk);
	// VR_APK_Check(VR_ARK_CardCount() == VR_ARK_Opt_Count(), "the boss wave's clear offered every card it says");
	t0 = qc::VR_ARK_CardCount ();
	qc::VR_APK_Check (float (t0 == qc::VR_ARK_Opt_Count ()), qstr::the_boss_wave_s_clear_offered);
	// VR_APK_Check(VR_APK_BadCard() == 0, "every card shows a shipped item's model and offers its own perk");
	qc::VR_APK_Check (float (qc::VR_APK_BadCard () == 0.0f), qstr::every_card_shows_a_shipped_item);
	// VR_APK_Check(ar_mgr.think == VR_ARK_HoldThink && VR_ARENA_Between(), "the arena waits between the waves while the cards are up");
	t0 = E (G->ar_mgr)->think == G->VR_ARK_HoldThink;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	qc::VR_APK_Check (float (t0 && F (OFS_RETURN)), qstr::the_arena_waits_between_the_waves);
	// VR_APK_Check(VR_ARENA_CountAlive() == 0, "with nothing of the wave left in the field");
	qc::VR_APK_Check (float (qc::VR_ARENA_CountAlive () == 0.0f), qstr::with_nothing_of_the_wave_left);
	// float chosen = VR_ARK_CardBit(0);
	chosen = qc::VR_ARK_CardBit (0.0f);
	// VR_APK_Check(VR_ARK_CardPick(0), "picking a card is the choice");
	qc::VR_APK_Check (qc::VR_ARK_CardPick (0.0f), qstr::picking_a_card_is_the_choice);
	// VR_APK_Check(VR_ARK_Has(chosen), "the perk taken stands on the director");
	qc::VR_APK_Check (qc::VR_ARK_Has (chosen), qstr::the_perk_taken_stands_on_the);
	// VR_APK_Check(ar_mgr.ark_taken == chosen, "and it is exactly the one the player picked");
	qc::VR_APK_Check (float (E (G->ar_mgr)->ark_taken == chosen), qstr::and_it_is_exactly_the_one);
	// VR_APK_Check(VR_ARK_CountLeft() == ARK_POOL_N - 1, "the rest of the pool is still there to offer");
	qc::VR_APK_Check (float (qc::VR_ARK_CountLeft () == 7.0f), qstr::the_rest_of_the_pool_is);
	// VR_APK_Check(VR_ARK_CardCount() == 0, "and the cards are gone");
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), qstr::and_the_cards_are_gone);
	// VR_APK_Check(ar_mgr.think != VR_ARK_HoldThink && VR_ARENA_Between(), "the arena goes on with its rest");
	t0 = E (G->ar_mgr)->think != G->VR_ARK_HoldThink;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	qc::VR_APK_Check (float (t0 && F (OFS_RETURN)), qstr::the_arena_goes_on_with_its);
	// VR_ARK_Offer(2 * boss); // (the next boss wave's offer, asked for here rather than waited for)
	qc::VR_ARK_Offer (2.0f * boss);
	// VR_APK_Check(VR_ARK_CardCount() == VR_ARK_Opt_Count(), "a later boss wave offers again");
	t0 = qc::VR_ARK_CardCount ();
	qc::VR_APK_Check (float (t0 == qc::VR_ARK_Opt_Count ()), qstr::a_later_boss_wave_offers_again);
	// VR_APK_Check((VR_APK2_CardBits() & chosen) == 0, "and never a perk this run already took");
	t0 = (float)((int)qc::VR_APK2_CardBits () & (int)chosen);
	qc::VR_APK_Check (float (t0 == 0.0f), qstr::and_never_a_perk_this_run);
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// VR_APK3_Restore();
	qc::VR_APK3_Restore ();
	// VR_APK_End();
	qc::VR_APK_End ();
	// }
}

// vr_arena_perks_test.qc:640
void VR_APK4_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK4_Frame);
	bool t0;
	// if(ark_t_step == 1)
	if (G->ark_t_step == 1.0f)
	{
		// VR_APK4_KillOne();
		qc::VR_APK4_KillOne ();
		// if(VR_ARK_CardCount() > 0) { ark_t_step = 2; }
		t0 = qc::VR_ARK_CardCount () > 0.0f;
		if (t0)
		{
			G->ark_t_step = 2.0f;
		}
		// return;
		return;
	}
	// VR_APK4_OfferChecks();
	qc::VR_APK4_OfferChecks ();
	// }
}

// vr_arena_perks_test.qc:672
void VR_APK5_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK5_Begin);
	// if(!ar_mgr)
	if (!G->ar_mgr)
	{
		// VR_APK_Check(FALSE, "the arena's director is not in this map (vrarena)");
		qc::VR_APK_Check (G->cVR_OffHand, qstr::the_arena_s_director_is_not_2);
		// VR_APK_End();
		qc::VR_APK_End ();
		// return;
		return;
	}
	// if(VR_PlayerAlive() == world)
	I (OFS_RETURN) = qc::VR_PlayerAlive ().ofs ();
	if (I (OFS_RETURN) == G->world.ofs ())
	{
		// VR_APK_Check(FALSE, "no player is up to choose (god, and the map's own player)");
		qc::VR_APK_Check (G->cVR_OffHand, qstr::no_player_is_up_to_choose);
		// VR_APK_End();
		qc::VR_APK_End ();
		// return;
		return;
	}
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// cvar_set("vr_arena_max_alive", "2");
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n2);
	// cvar_set("vr_arena_wave_rest", "1");
	bi::cvar_set (qstr::vr_arena_wave_rest, qstr::n1);
	// cvar_set("vr_arena_countdown", "1");
	bi::cvar_set (qstr::vr_arena_countdown, qstr::n1);
	// VR_ARENA_FastForward(cvar_hget(cvarh_vr_arena_boss_every)); // (the first boss wave next: its clear makes the offer)
	qc::VR_ARENA_FastForward (qbi::cvar_hget (G->cvarh_vr_arena_boss_every));
	// ark_t5_bad = 0;
	G->ark_t5_bad = 0.0f;
	// ark_t_until = time + 120;
	G->ark_t_until = G->time + 120.0f;
	// ark_t_step = 1;
	G->ark_t_step = 1.0f;
	// dprint("arena_cards: jumping to the first boss wave\n");
	bi::dprint (qstr::arena_cards_jumping_to_the_first);
	// }
}

// vr_arena_perks_test.qc:699
float VR_APK5_Still ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK5_Still);
	float t0;
	// if(ar_wave != ark_t5_wave) { return FALSE; }
	if (G->ar_wave != G->ark_t5_wave)
	{
		return 0.0f;
	}
	// if(ar_count_at > 0 || ar_count_said != ark_t5_said) { return FALSE; }
	if ((G->ar_count_at > 0.0f) || (G->ar_count_said != G->ark_t5_said))
	{
		return 0.0f;
	}
	// if(VR_ARENA_CountAlive() > 0) { return FALSE; }
	t0 = qc::VR_ARENA_CountAlive () > 0.0f;
	if (QI (t0))
	{
		return 0.0f;
	}
	// if(ar_mgr.think != VR_ARK_HoldThink) { return FALSE; }
	if (E (G->ar_mgr)->think != G->VR_ARK_HoldThink)
	{
		return 0.0f;
	}
	// return ar_mgr.ark_resume_left == ark_t5_left;
	return E (G->ar_mgr)->ark_resume_left == G->ark_t5_left;
}

// vr_arena_perks_test.qc:708
void VR_APK5_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_APK5_Frame);
	float t0;
	// if(ark_t_step == 1) // the boss wave's foes brought down until its clear's cards are up
	if (G->ark_t_step == 1.0f)
	{
		// if(VR_ARK_CardCount() > 0) { ark_t_step = 2; return; }
		t0 = qc::VR_ARK_CardCount () > 0.0f;
		if (QI (t0))
		{
			G->ark_t_step = 2.0f;
			return;
		}
		// VR_APK4_KillOne();
		qc::VR_APK4_KillOne ();
		// return;
		return;
	}
	// if(ark_t_step == 2) // the panel showing them
	if (G->ark_t_step == 2.0f)
	{
		// if(ark_seen_at <= 0) { return; }
		if (G->ark_seen_at <= 0.0f)
		{
			return;
		}
		// ark_t5_wave = ar_wave;
		G->ark_t5_wave = G->ar_wave;
		// ark_t5_left = ar_mgr.ark_resume_left;
		G->ark_t5_left = E (G->ar_mgr)->ark_resume_left;
		// ark_t5_said = ar_count_said;
		G->ark_t5_said = G->ar_count_said;
		// ark_t5_t0 = time;
		G->ark_t5_t0 = G->time;
		// VR_APK_Check(VR_ARENA_IsBossWave(ar_wave), "the cards came up after a boss wave's clear");
		qc::VR_APK_Check (qc::VR_ARENA_IsBossWave (G->ar_wave), qstr::the_cards_came_up_after_a);
		// VR_APK_Check(VR_ARK_CardCount() == VR_ARK_Opt_Count(), "with every card it offers");
		t0 = qc::VR_ARK_CardCount ();
		qc::VR_APK_Check (float (t0 == qc::VR_ARK_Opt_Count ()), qstr::with_every_card_it_offers);
		// VR_APK_Check(ark_t5_left > 0, "and the rest after the clear still to run");
		qc::VR_APK_Check (float (G->ark_t5_left > 0.0f), qstr::and_the_rest_after_the_clear);
		// dprint(sprintf("arena_cards: %g cards shown after wave %g, %g s of rest held\n", VR_ARK_CardCount(), ar_wave,
		F (OFS_RETURN) = qc::VR_ARK_CardCount ();
		// ark_t5_left));
		bi::dprint (bi::sprintf (qstr::arena_cards_g_cards_shown_after, F (OFS_RETURN), G->ar_wave, G->ark_t5_left));
		// ark_t_step = 3;
		G->ark_t_step = 3.0f;
		// return;
		return;
	}
	// if(ark_t_step == 3) // ARK_T5_WAIT s untouched: nothing may move
	if (G->ark_t_step == 3.0f)
	{
		// if(!VR_APK5_Still()) { ark_t5_bad = ark_t5_bad + 1; }
		t0 = qc::VR_APK5_Still ();
		if (!QI (t0))
		{
			G->ark_t5_bad = G->ark_t5_bad + 1.0f;
		}
		// if(time < ark_t5_t0 + ARK_T5_WAIT) { return; }
		if (G->time < (G->ark_t5_t0 + G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
		{
			return;
		}
		// VR_APK_Check(ark_t5_bad == 0, sprintf("the arena stood still while the cards were up (%g frames moved)", ark_t5_bad));
		t0 = G->ark_t5_bad == 0.0f;
		bi::sprintf (qstr::the_arena_stood_still_while_the, G->ark_t5_bad);
		qc::VR_APK_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_APK_Check(ar_mgr.ark_resume_left == ark_t5_left, "the rest's time did not run down meanwhile");
		qc::VR_APK_Check (float (E (G->ar_mgr)->ark_resume_left == G->ark_t5_left), qstr::the_rest_s_time_did_not);
		// VR_APK_Check(VR_ARK_CountTaken() == 0, "and nothing was taken by itself");
		qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 0.0f), qstr::and_nothing_was_taken_by_itself);
		// ark_t5_bit = VR_ARK_CardBit(ARK_T5_CARD - 1);
		G->ark_t5_bit = qc::VR_ARK_CardBit (1.0f);
		// localcmd(sprintf("vr_arena_cards_mock_laser %g\n", ARK_T5_CARD));
		bi::localcmd (bi::sprintf (qstr::vr_arena_cards_mock_laser_g, G->VR_ATT_DAGGER_));
		// ark_t5_frames = 0;
		G->ark_t5_frames = 0.0f;
		// ark_t_step = 4;
		G->ark_t_step = 4.0f;
		// return;
		return;
	}
	// if(ark_t_step == 4) // the laser's light on the card: the screenshot
	if (G->ark_t_step == 4.0f)
	{
		// ark_t5_frames = ark_t5_frames + 1;
		G->ark_t5_frames = G->ark_t5_frames + 1.0f;
		// if(ark_t5_frames < ARK_T5_SETTLE) { return; }
		if (G->ark_t5_frames < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			return;
		}
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// ark_t5_frames = 0;
		G->ark_t5_frames = 0.0f;
		// ark_t_step = 5;
		G->ark_t_step = 5.0f;
		// return;
		return;
	}
	// if(ark_t_step == 5) // the trigger pulled on it
	if (G->ark_t_step == 5.0f)
	{
		// ark_t5_frames = ark_t5_frames + 1;
		G->ark_t5_frames = G->ark_t5_frames + 1.0f;
		// if(ark_t5_frames < ARK_T5_SETTLE) { return; }
		if (G->ark_t5_frames < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			return;
		}
		// VR_APK_Check(VR_ARK_CardCount() > 0, "the cards were still up when the trigger was pulled");
		qc::VR_APK_Check (float (qc::VR_ARK_CardCount () > 0.0f), qstr::the_cards_were_still_up_when);
		// localcmd("vr_mock_button main trigger 1\n");
		bi::localcmd (qstr::vr_mock_button_main_trigger_1);
		// ark_t_step = 6;
		G->ark_t_step = 6.0f;
		// return;
		return;
	}
	// if(ark_t_step == 6) // the pick taken
	if (G->ark_t_step == 6.0f)
	{
		// if(VR_ARK_CardCount() > 0) { return; }
		t0 = qc::VR_ARK_CardCount () > 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ark_t5_pick = time;
		G->ark_t5_pick = G->time;
		// localcmd("vr_mock_button main trigger 0\nvr_arena_cards_mock_laser off\n");
		bi::localcmd (qstr::vr_mock_button_main_trigger_0);
		// VR_APK_Check(VR_ARK_Has(ark_t5_bit), sprintf("the trigger on card %g took its perk (%s)", ARK_T5_CARD,
		F (OFS_RETURN) = qc::VR_ARK_Has (G->ark_t5_bit);
		// VR_ARK_Name(ark_t5_bit)));
		t0 = F (OFS_RETURN);
		I (OFS_RETURN) = qc::VR_ARK_Name (G->ark_t5_bit).id ();
		bi::sprintf (qstr::the_trigger_on_card_g_took, G->VR_ATT_DAGGER_, F (OFS_RETURN));
		qc::VR_APK_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_APK_Check(ar_mgr.ark_taken == ark_t5_bit, "and that perk alone");
		qc::VR_APK_Check (float (E (G->ar_mgr)->ark_taken == G->ark_t5_bit), qstr::and_that_perk_alone);
		// VR_APK_Check(ar_mgr.think != VR_ARK_HoldThink, "the arena is let go");
		qc::VR_APK_Check (float (E (G->ar_mgr)->think != G->VR_ARK_HoldThink), qstr::the_arena_is_let_go);
		// VR_APK_Check(fabs(ar_mgr.nextthink - time - ark_t5_left) < 0.05, "with the rest it had left when the cards came up");
		qc::VR_APK_Check (float (qbi::fabs ((E (G->ar_mgr)->nextthink - G->time) - G->ark_t5_left) < 0.0500000007f),
		                  qstr::with_the_rest_it_had_left);
		// ark_t_step = 7;
		G->ark_t_step = 7.0f;
		// return;
		return;
	}
	// if(ark_t_step == 7) // the countdown, the rest's remainder after the pick
	if (G->ark_t_step == 7.0f)
	{
		// if(ar_count_at <= 0) { return; }
		if (G->ar_count_at <= 0.0f)
		{
			return;
		}
		// VR_APK_Check(fabs(ar_count_at - ark_t5_pick - ark_t5_left) < AR_TICK + 0.05,
		t0 = qbi::fabs ((G->ar_count_at - G->ark_t5_pick) - G->ark_t5_left) < 0.550000012f;
		// sprintf("the countdown began %g s after the pick (the rest held: %g s)", ar_count_at - ark_t5_pick, ark_t5_left));
		bi::sprintf (qstr::the_countdown_began_g_s_after, G->ar_count_at - G->ark_t5_pick, G->ark_t5_left);
		qc::VR_APK_Check (t0, Str (QI (F (OFS_RETURN))));
		// ark_t_step = 8;
		G->ark_t_step = 8.0f;
		// return;
		return;
	}
	// if(ar_wave <= ark_t5_wave) { return; } // the next wave
	if (G->ar_wave <= G->ark_t5_wave)
	{
		return;
	}
	// VR_APK_Check(ar_wave == ark_t5_wave + 1, "and the next wave came after it");
	qc::VR_APK_Check (float (G->ar_wave == (G->ark_t5_wave + 1.0f)), qstr::and_the_next_wave_came_after);
	// VR_APK_End();
	qc::VR_APK_End ();
	// }
}

// vr_arena_perks_test.qc:792
void VR_ARENA_PERKS_Test_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PERKS_Test_Frame);
	float c;
	// float c = cvar_hget(cvarh_vr_arena_perks_test);
	c = qbi::cvar_hget (G->cvarh_vr_arena_perks_test);
	// if(c == 0)
	if (c == 0.0f)
	{
		// if(ark_t_case) { VR_APK_Restore(); ark_t_case = 0; dprint("arena_perks: test stopped\n"); }
		if (G->ark_t_case != 0.0f)
		{
			qc::VR_APK_Restore ();
			G->ark_t_case = 0.0f;
			bi::dprint (qstr::arena_perks_test_stopped_nl);
		}
		// return;
		return;
	}
	// if(ark_t_case == 0)
	if (G->ark_t_case == 0.0f)
	{
		// ark_t_case = c;
		G->ark_t_case = c;
		// VR_Test_BeginFlags("arena_perks", VR_TEST_QUIET);
		qc::VR_Test_BeginFlags (qstr::arena_perks, G->VR_ATT_DAGGER_);
		// ark_t_step = 0;
		G->ark_t_step = 0.0f;
		// ark_t_until = time + 30;
		G->ark_t_until = G->time + 30.0f;
		// ark_t_prefix = "arena_perks";
		G->ark_t_prefix = qstr::arena_perks;
		// if(c == 4) { ark_t_prefix = "arena_full"; } // (the full-map check: its verdict line is `arena_full: ...`)
		if (c == 4.0f)
		{
			G->ark_t_prefix = qstr::arena_full;
		}
		// if(c == 5) { ark_t_prefix = "arena_cards"; } // (the panel's: `arena_cards: ...`)
		if (c == 5.0f)
		{
			G->ark_t_prefix = qstr::arena_cards;
		}
		// VR_APK_Save();
		qc::VR_APK_Save ();
		// ark_t_taken0 = 0;
		G->ark_t_taken0 = 0.0f;
		// if(ar_mgr) { ark_t_taken0 = ar_mgr.ark_taken; }
		if (G->ar_mgr)
		{
			G->ark_t_taken0 = E (G->ar_mgr)->ark_taken;
		}
		// VR_APK_SetDefaults();
		qc::VR_APK_SetDefaults ();
		// dprint(sprintf("arena_perks: test %g begin\n", c));
		bi::dprint (bi::sprintf (qstr::arena_perks_test_g_begin_nl, c));
		// if(c == 1)
		if (c == 1.0f)
		{
			// VR_APK1_Run();
			qc::VR_APK1_Run ();
			// VR_APK_End();
			qc::VR_APK_End ();
			// return;
			return;
		}
		// if(c == 2)
		if (c == 2.0f)
		{
			// VR_APK2_Begin();
			qc::VR_APK2_Begin ();
			// return;
			return;
		}
		// if(c == 3)
		if (c == 3.0f)
		{
			// VR_APK3_Begin();
			qc::VR_APK3_Begin ();
			// return;
			return;
		}
		// if(c == 4)
		if (c == 4.0f)
		{
			// VR_APK4_Begin();
			qc::VR_APK4_Begin ();
			// return;
			return;
		}
		// if(c == 5)
		if (c == 5.0f)
		{
			// VR_APK5_Begin();
			qc::VR_APK5_Begin ();
			// return;
			return;
		}
		// VR_APK_Check(FALSE, "no such arena perk test");
		qc::VR_APK_Check (G->cVR_OffHand, qstr::no_such_arena_perk_test);
		// VR_APK_End();
		qc::VR_APK_End ();
		// return;
		return;
	}
	// if(ark_t_case != c) { return; } // (a different case asked for while one runs: the running one finishes)
	if (G->ark_t_case != c)
	{
		return;
	}
	// if(time > ark_t_until)
	if (G->time > G->ark_t_until)
	{
		// VR_APK_Check(FALSE, "the test timed out");
		qc::VR_APK_Check (G->cVR_OffHand, qstr::the_test_timed_out);
		// VR_APK_End();
		qc::VR_APK_End ();
		// return;
		return;
	}
	// if(ark_t_case == 2) { VR_APK2_Frame(); return; }
	if (G->ark_t_case == 2.0f)
	{
		qc::VR_APK2_Frame ();
		return;
	}
	// if(ark_t_case == 3) { VR_APK3_Frame(); return; }
	if (G->ark_t_case == 3.0f)
	{
		qc::VR_APK3_Frame ();
		return;
	}
	// if(ark_t_case == 4) { VR_APK4_Frame(); return; }
	if (G->ark_t_case == 4.0f)
	{
		qc::VR_APK4_Frame ();
		return;
	}
	// if(ark_t_case == 5) { VR_APK5_Frame(); return; }
	if (G->ark_t_case == 5.0f)
	{
		qc::VR_APK5_Frame ();
		return;
	}
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_ark_t_keep ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ark_t_keep (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ark_t_keep ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ark_t_keep (F (OFS_PARM0));
}
void VR_APK_CvarName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_APK_CvarName (F (OFS_PARM0)).id ();
}
void VR_APK_Save ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK_Save ();
	QCPP_DONEG ();
}
void VR_APK_Restore ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK_Restore ();
	QCPP_DONEG ();
}
void VR_APK_SetDefaults ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK_SetDefaults ();
	QCPP_DONEG ();
}
void VR_APK_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK_Check (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_APK_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK_End ();
	QCPP_DONEG ();
}
void VR_APK2_CardBits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_APK2_CardBits ();
}
void VR_APK_BadCard ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_APK_BadCard ();
}
void VR_APK2_OfferChecks ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK2_OfferChecks ();
	QCPP_DONEG ();
}
void VR_APK2_PickChecks ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK2_PickChecks ();
	QCPP_DONEG ();
}
void VR_APK2_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK2_Begin ();
	QCPP_DONEG ();
}
void VR_APK2_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK2_Frame ();
	QCPP_DONEG ();
}
void VR_APK1_Pool ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK1_Pool ();
	QCPP_DONEG ();
}
void VR_APK1_State ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK1_State ();
	QCPP_DONEG ();
}
void VR_APK1_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK1_Run ();
	QCPP_DONEG ();
}
void VR_APK3_Save ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Save ();
	QCPP_DONEG ();
}
void VR_APK3_Restore ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Restore ();
	QCPP_DONEG ();
}
void VR_APK_Near ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_APK_Near (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_APK3_Kill ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Kill (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_APK3_Off ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Off ();
	QCPP_DONEG ();
}
void VR_APK3_Quad ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Quad ();
	QCPP_DONEG ();
}
void VR_APK3_QuadLate ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_QuadLate ();
	QCPP_DONEG ();
}
void VR_APK3_Feed ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Feed ();
	QCPP_DONEG ();
}
void VR_APK3_Snap ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Snap ();
	QCPP_DONEG ();
}
void VR_APK3_Iron ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Iron ();
	QCPP_DONEG ();
}
void VR_APK3_Wind ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Wind ();
	QCPP_DONEG ();
}
void VR_APK3_Quart ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Quart ();
	QCPP_DONEG ();
}
void VR_APK3_Spoils ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Spoils ();
	QCPP_DONEG ();
}
void VR_APK_CountEnts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_APK_CountEnts ();
}
void VR_APK3_NoField ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_NoField ();
	QCPP_DONEG ();
}
void VR_APK3_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Begin ();
	QCPP_DONEG ();
}
void VR_APK3_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK3_Frame ();
	QCPP_DONEG ();
}
void VR_APK4_KillOne ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_APK4_KillOne ();
}
void VR_APK4_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK4_Begin ();
	QCPP_DONEG ();
}
void VR_APK4_OfferChecks ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK4_OfferChecks ();
	QCPP_DONEG ();
}
void VR_APK4_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK4_Frame ();
	QCPP_DONEG ();
}
void VR_APK5_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK5_Begin ();
	QCPP_DONEG ();
}
void VR_APK5_Still ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_APK5_Still ();
}
void VR_APK5_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_APK5_Frame ();
	QCPP_DONEG ();
}
void VR_ARENA_PERKS_Test_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_PERKS_Test_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
