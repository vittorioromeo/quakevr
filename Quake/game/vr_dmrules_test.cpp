// vr_dmrules_test.cpp -- the game code of QuakeC's vr_dmrules_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_dmrules_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_dmt_gibs = 38010;
constexpr int vr_dmt_wpns = 38018;
} // namespace g
namespace fld
{
constexpr int takedamage = 59;
constexpr int classname = 28;
constexpr int attack_finished = 475;
constexpr int health = 48;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DMT_To = 20381;
constexpr int VR_DMT_End = 20382;
constexpr int VR_DMT_Touch = 20383;
constexpr int VR_DMT_ShotAcross = 20384;
constexpr int VR_DMT_Arm = 20385;
constexpr int VR_DMT_Run = 20386;
constexpr int VR_DMT_Rel = 20387;
constexpr int VR_DMT_HoldBot = 20388;
constexpr int VR_DMT_HoldOffHands = 20389;
constexpr int VR_DMT_HoldGuards = 20390;
constexpr int VR_DMT_ArmWith = 20391;
constexpr int VR_DMT_ArmCrowbar = 20392;
constexpr int VR_DMT_Parry = 20393;
constexpr int VR_DMT_HandsHold = 20394;
constexpr int VR_DMT_Hands = 20395;
constexpr int VR_DMT_LayLoose = 20396;
constexpr int VR_DMT_GibsLeft = 20397;
constexpr int VR_DMT_WeaponsLeft = 20398;
constexpr int VR_DMT_Loose = 20399;
constexpr int VR_DMT_PairFree = 20400;
constexpr int VR_DMT_HoldPair = 20401;
constexpr int VR_DMT_Bots = 20402;
constexpr int VR_DMT_Coop = 20403;
constexpr int VR_DMT_Rewind = 20404;
constexpr int VR_DMRulesTest_Frame = 20405;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_coop_game_g_with_a {72121}; // "a coop game (%g) with a living bot (%s), a human (%s) and..."
constexpr game::StrImm a_deathmatch_g_with_a_human {72054}; // "a deathmatch (%g) with a human (%s), a bot (%s) and a wea..."
constexpr game::StrImm a_deathmatch_g_with_a_living {72082}; // "a deathmatch (%g) with a living human (%s) and bot (%s)"
constexpr game::StrImm a_nailgun_let_go_of_to {72090}; // "a nailgun let go of, to lie in front of the bot"
constexpr game::StrImm a_place_clear_of_walls_120 {72122}; // "a place clear of walls 120 units from the bot"
constexpr game::StrImm a_remote_human_the_lag_compensation {72127}; // "a remote human the lag compensation rewinds for"
constexpr game::StrImm a_running_bot_s_gun_too {72077}; // "a running bot's gun: too fast to take hold of"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm case_g_a_free_place_for {72112}; // "case %g: a free place for %s 36 units from %s (8 ways tried)"
constexpr game::StrImm case_g_s_s_sword_swing {72113}; // "case %g: %s's sword swing begun (a flat player's overhead..."
constexpr game::StrImm damage_g_read_by_its_line {72086}; // "damage %g, read by its line %g, parried %g"
constexpr game::StrImm dm_1_it_comes_back_in {72057}; // "dm 1: it comes back in its wait (%g s; in %.1f s)"
constexpr game::StrImm dm_1_the_bot_touching_s {72055}; // "dm 1: the bot touching %s has it"
constexpr game::StrImm dm_1_the_dropped_weapon_removed {72061}; // "dm 1: the dropped weapon removed at its time"
constexpr game::StrImm dm_1_the_pickup_back_as {72060}; // "dm 1: the pickup back as it was (%s, solid %g, was %g) af..."
constexpr game::StrImm dm_1_the_pickup_is_gone {72056}; // "dm 1: the pickup is gone (no model, not solid)"
constexpr game::StrImm dm_1_the_weapon_the_bot {72058}; // "dm 1: the weapon the bot let go of for it (%s) is removed..."
constexpr game::StrImm dm_2_having_it_not_taken {72063}; // "dm 2: having it, not taken again (ammo %g, %g)"
constexpr game::StrImm dm_2_the_bot_without_it {72062}; // "dm 2: the bot without it takes it, the pickup stays"
constexpr game::StrImm dmtest {72053}; // "dmtest"
constexpr game::StrImm dmtest_at_its_strike_3f_s {72085}; // "dmtest: at its strike (%.3f s) its blade %s .. %s, his %s..."
constexpr game::StrImm dmtest_g_other_things_lying_near {72091}; // "dmtest: %g other things lying near the bot taken away\n"
constexpr game::StrImm dmtest_s_touches_s_handtouch_s {72050}; // "dmtest: %s touches %s (handtouch %s, th_die %s)\n"
constexpr game::StrImm dmtest_the_bot_punches_s_3f {72092}; // "dmtest: the bot punches %s (%.3f s in)\n"
constexpr game::StrImm dmtest_the_bot_s_off_hand {72093}; // "dmtest: the bot's off hand reaches for %s (%.3f s in)\n"
constexpr game::StrImm dmtest_the_bot_s_s_items {72126}; // "dmtest: the bot %s's items %g\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm every_start_taken_the_bot_respawned {72109}; // "every start taken: the bot respawned beside it, %.0f unit..."
constexpr game::StrImm guard_raised_g_damage_g_parried {72115}; // "guard raised %g, damage %g, parried %g"
constexpr game::StrImm health_g_takes_g_slips_g {72079}; // "health %g, takes +%g, slips +%g, peak %.2f m/s, his body ..."
constexpr game::StrImm his_14_pellet_blast_one_rewind {72128}; // "his 14-pellet blast: one rewind (%g), its pellets inside ..."
constexpr game::StrImm his_bolt_one_rewind_g_its {72129}; // "his bolt: one rewind (%g), its three lines inside it (%g)"
constexpr game::StrImm his_crowbar_held_at_his_side {72088}; // "his crowbar held at his side: the blow lands (%s)"
constexpr game::StrImm his_crowbar_held_level_across_its {72089}; // "his crowbar held level across its way: parried, no damage..."
constexpr game::StrImm in_deathmatch_the_4_oldest_gibs {72106}; // "in deathmatch the 4 oldest gibs go, the 2 youngest stay, ..."
constexpr game::StrImm info_player_deathmatch {56544}; // "info_player_deathmatch"
constexpr game::StrImm info_player_deathmatch_vrtest {72108}; // "info_player_deathmatch_vrtest"
constexpr game::StrImm itemtouch {72051}; // "itemTouch"
constexpr game::StrImm its_ai_fires_both_guns_at {72119}; // "its AI fires both guns at the human (main hand's next sho..."
constexpr game::StrImm its_blow_read_by_its_blade {72087}; // "its blow read by its blade's line as a player's swing (%s)"
constexpr game::StrImm its_fist_s_blow_lands_on {72098}; // "its fist's blow lands on him through the melee's sweep (b..."
constexpr game::StrImm its_hand_closes_on_his_shotgun {72100}; // "its hand closes on his shotgun and pulls it away (taken %..."
constexpr game::StrImm its_hand_takes_it_the_gun {72099}; // "its hand takes it, the gun gone from the floor (off hand:..."
constexpr game::StrImm its_off_hand_holds_a_second {72118}; // "its off hand holds a second gun that pairs: %s and %s"
constexpr game::StrImm its_off_hand_s {72094}; // "its off hand %s"
constexpr game::StrImm its_parry_chance_0_no_guard {72117}; // "its parry chance 0: no guard, the blow lands (%s)"
constexpr game::StrImm living_bots_s_s_and_a {72111}; // "living bots (%s, %s) and a human (%s)"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0f_0f_0f {72081}; // "'%.0f %.0f %.0f'"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm nobody_telefragged_the_human_s_health {72110}; // "... nobody telefragged (the human's health %g, was %g; th..."
constexpr game::StrImm other {55226}; // "other"
constexpr game::StrImm out_of_deathmatch_the_caps_take {72105}; // "out of deathmatch the caps take nothing: %g of 8 gibs and..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm pulled_away_the_bot_s_s {72080}; // "pulled away: the bot's %s in the human's hand (%s; %s)"
constexpr game::StrImm punches_him {72095}; // "punches him"
constexpr game::StrImm pve_off_the_default_a_monster {72070}; // "PvE off (the default): a monster's shot across the bot's ..."
constexpr game::StrImm pve_on_a_monster_s_shot {72071}; // "PvE on: a monster's shot across it counts"
constexpr game::StrImm pvp_off_the_human_s_shot {72068}; // "PvP off: the human's shot across the bot's weapon does no..."
constexpr game::StrImm pvp_the_bot_s_shot_across {72072}; // "PvP: the bot's shot across the human's %s counts"
constexpr game::StrImm pvp_the_bot_s_weapon_knocked {72066}; // "PvP: the bot's weapon knocked out (%g frames)"
constexpr game::StrImm pvp_the_disarm_sounds_the_clang {72067}; // "PvP: the disarm sounds (the clang, the sting)"
constexpr game::StrImm pvp_the_human_s_shot_across {72064}; // "PvP: the human's shot across the bot's %s counts (%g hits)"
constexpr game::StrImm pvp_the_human_s_weapon_knocked {72074}; // "PvP: the human's weapon knocked out by the bot (%g frames)"
constexpr game::StrImm reaches_for_his_shotgun {72097}; // "reaches for his shotgun"
constexpr game::StrImm reaches_for_the_nailgun {72096}; // "reaches for the nailgun"
constexpr game::StrImm skill_3_its_parry_chance_100 {72116}; // "skill 3, its parry chance 100: its guard up in time, the ..."
constexpr game::StrImm still_a_pair_in_its_hands {72120}; // "still a pair in its hands (%s, %s)"
constexpr game::StrImm the_bot_kills_the_grunt_its {72124}; // "the bot kills the grunt (its health %g, %g frames)"
constexpr game::StrImm the_bot_never_took_a_player {72125}; // "the bot never took a player for its enemy (%g frames did)"
constexpr game::StrImm the_bot_s_hands_apart_the {72075}; // "the bot's hands apart, the main on its right (%.1f units ..."
constexpr game::StrImm the_bot_s_sword_swing_begun {72083}; // "the bot's sword swing begun (its hand swings it)"
constexpr game::StrImm the_bot_walks_through_the_players {72084}; // "the bot walks through the players' moves as vr_pmove_bots..."
constexpr game::StrImm the_human_s_hand_takes_hold {72078}; // "the human's hand takes hold of the still bot's gun (%s)"
constexpr game::StrImm the_human_s_main_hand_empty {72076}; // "the human's main hand empty, the bot's holding its gun"
constexpr game::StrImm the_weapons_going_soonest_go_first {72107}; // "... the weapons going soonest go first (%g gone), the 2 y..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm timed_out_the_bot_s_weapon {72065}; // "timed out: the bot's weapon knocked out"
constexpr game::StrImm timed_out_the_human_s_weapon {72073}; // "timed out: the human's weapon knocked out"
constexpr game::StrImm timed_out_the_pickup_back_s {72059}; // "timed out: the pickup back (%s), the dropped weapon remov..."
constexpr game::StrImm vr_bot_dual_wield {51621}; // "vr_bot_dual_wield"
constexpr game::StrImm vr_bot_parry_chance {51627}; // "vr_bot_parry_chance"
constexpr game::StrImm vr_dm_beside {56543}; // "vr_dm_beside"
constexpr game::StrImm vr_dm_gibs_max {51902}; // "vr_dm_gibs_max"
constexpr game::StrImm vr_dm_test {51903}; // "vr_dm_test"
constexpr game::StrImm vr_dm_weapons_max {51908}; // "vr_dm_weapons_max"
constexpr game::StrImm vr_dmt_foe {72069}; // "vr_dmt_foe"
constexpr game::StrImm vr_player_disarm {52781}; // "vr_player_disarm"
constexpr game::StrImm vr_player_disarm_chance {52782}; // "vr_player_disarm_chance"
constexpr game::StrImm vr_player_disarm_pvp {52787}; // "vr_player_disarm_pvp"
constexpr game::StrImm weapon {70888}; // "weapon_"
constexpr game::StrImm weapon_touch {72052}; // "weapon_touch"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_dmrules_test.qc:855
void ArraySet_vr_dmt_gibs (float indexs___, int value___)
{
	QCPP_ENTERF (25012);
	// entity vr_dmt_gibs[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_dmt_gibs[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_dmt_gibs[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_dmt_gibs[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_dmt_gibs[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_dmt_gibs[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_dmt_gibs[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_dmt_gibs[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_dmt_gibs[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_dmrules_test.qc:856
void ArraySet_vr_dmt_wpns (float indexs___, int value___)
{
	QCPP_ENTERF (25013);
	// entity vr_dmt_wpns[5];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 5.0f))
		{
			if (indexs___ < 3.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_dmt_wpns[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_dmt_wpns[1] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 3.0f)
			{
				G->vr_dmt_wpns[2] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 4.0f)
			{
				G->vr_dmt_wpns[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->vr_dmt_wpns[4] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_dmrules_test.qc:855
void ArrayGet_vr_dmt_gibs (float __indexg)
{
	QCPP_ENTERF (25014);
	// entity vr_dmt_gibs[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_dmt_gibs);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_dmt_gibs + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_dmt_gibs + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_dmt_gibs + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_dmt_gibs + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_dmt_gibs + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_dmt_gibs + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_dmt_gibs + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_dmt_gibs + 7);
	return;
}

// vr_dmrules_test.qc:856
void ArrayGet_vr_dmt_wpns (float __indexg)
{
	QCPP_ENTERF (25015);
	// entity vr_dmt_wpns[5];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 3.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_dmt_wpns);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_dmt_wpns + 1);
				return;
			}
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_dmt_wpns + 2);
			return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::vr_dmt_wpns + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_dmt_wpns + 4);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 5.0f));
	QCPP_RETURNG (g::vr_dmt_wpns + 4);
	return;
}


// vr_dmrules_test.qc:42
void VR_DMT_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_To);
	// vr_dmt_s = s;
	G->vr_dmt_s = s;
	// vr_dmt_n = 0;
	G->vr_dmt_n = 0.0f;
	// vr_dmt_wait = frames;
	G->vr_dmt_wait = frames;
	// };
}

// vr_dmrules_test.qc:54
void VR_DMT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_End);
	float t0;
	// if(vr_dmt_dual_set)
	t0 = G->vr_dmt_dual_set != 0.0f;
	if (QI (t0))
	{
		// cvar_set("vr_bot_dual_wield", ftos(vr_dmt_dual));
		bi::cvar_set (qstr::vr_bot_dual_wield, Str (QI (bi::ftos (G->vr_dmt_dual).bits ())));
		// vr_dmt_dual_set = FALSE;
		G->vr_dmt_dual_set = G->cVR_OffHand;
	}
	// cvar_set("vr_player_disarm_chance", ftos(vr_dmt_chance));
	bi::cvar_set (qstr::vr_player_disarm_chance, Str (QI (bi::ftos (G->vr_dmt_chance).bits ())));
	// cvar_set("vr_player_disarm", ftos(vr_dmt_pve));
	bi::cvar_set (qstr::vr_player_disarm, Str (QI (bi::ftos (G->vr_dmt_pve).bits ())));
	// cvar_set("vr_player_disarm_pvp", ftos(vr_dmt_pvp));
	bi::cvar_set (qstr::vr_player_disarm_pvp, Str (QI (bi::ftos (G->vr_dmt_pvp).bits ())));
	// deathmatch = vr_dmt_dm;
	G->deathmatch = G->vr_dmt_dm;
	// vr_dml_test_off = FALSE;
	G->vr_dml_test_off = G->cVR_OffHand;
	// if(vr_dmt_human && vr_dmt_human.takedamage == DAMAGE_NO)
	if (G->vr_dmt_human)
	{
		t0 = E (G->vr_dmt_human)->takedamage == G->cVR_OffHand;
	}
	t0 = G->vr_dmt_human.bits () && t0;
	if (QI (t0))
	{
		// vr_dmt_human.takedamage = DAMAGE_AIM;
		t0 = QF (QCPP_ADDRESS (G->vr_dmt_human, fld::takedamage, 680592));
		QCPP_STOREP (QI (t0), QI (G->VR_ATT_DAGGER_));
	}
	// if(vr_dmt_bot && vr_dmt_bot.takedamage == DAMAGE_NO)
	if (G->vr_dmt_bot)
	{
		t0 = E (G->vr_dmt_bot)->takedamage == G->cVR_OffHand;
	}
	if (G->vr_dmt_bot.bits () && t0)
	{
		// vr_dmt_bot.takedamage = DAMAGE_AIM;
		G->vr_dmt_bot.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	}
	// if(vr_dmt_foe)
	if (G->vr_dmt_foe)
	{
		// remove(vr_dmt_foe);
		bi::remove (G->vr_dmt_foe);
		// vr_dmt_foe = world;
		G->vr_dmt_foe = G->world;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// cvar_set("vr_dm_test", "0");
	bi::cvar_set (qstr::vr_dm_test, qstr::n0);
	// vr_dmt_on = 0;
	G->vr_dmt_on = 0.0f;
	// vr_dmt_s = -1;
	G->vr_dmt_s = -1.0f;
	// };
}

// vr_dmrules_test.qc:86
void VR_DMT_Touch (Ent toucher)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Touch);
	int os, oo, ternary, ternary_77503;
	// entity os = self, oo = other;
	os = G->self.ofs ();
	oo = G->other.ofs ();
	// self = vr_dmt_item;
	G->self = G->vr_dmt_item;
	// other = toucher;
	G->other = toucher;
	// vr_wpn_dropped = world;
	G->vr_wpn_dropped = G->world;
	// toucher.touchinghand = cVR_FakeHand;
	toucher.set (&qfields::touchinghand, G->VR_ATT_DAGGER_);
	// vr_dmt_item.handtouch_hand = cVR_FakeHand;
	G->vr_dmt_item.set (&qfields::handtouch_hand, G->VR_ATT_DAGGER_);
	// vr_dmt_item.handtouch_ent = toucher;
	G->vr_dmt_item.set (&qfields::handtouch_ent, toucher);
	// vr_dmt_item.handtouch == itemTouch ? "itemTouch" : "other", vr_dmt_item.th_die == weapon_touch ? "weapon_touch" :
	if (E (G->vr_dmt_item)->handtouch == G->itemTouch)
	{
		ternary = qstr::itemtouch.id ();
	}
	else
	{
		ternary = qstr::other.id ();
	}
	if (E (G->vr_dmt_item)->th_die == G->weapon_touch)
	{
		ternary_77503 = qstr::weapon_touch.id ();
		// "other"));
	}
	else
	{
		ternary_77503 = qstr::other.id ();
	}
	qc::VR_Test_Print (Str (
	    QI (bi::sprintf (qstr::dmtest_s_touches_s_handtouch_s,
	                     E (toucher)->netname.bits (),
	                     E (G->vr_dmt_item)->classname.bits (),
	                     ternary,
	                     ternary_77503)
	            .bits ())));
	// vr_dmt_item.handtouch();
	QCALLD (E (G->vr_dmt_item)->handtouch);
	// vr_dmt_drop = vr_wpn_dropped;
	G->vr_dmt_drop = G->vr_wpn_dropped;
	// self = os;
	G->self = Ent (os);
	// other = oo;
	G->other = Ent (oo);
	// };
}

// vr_dmrules_test.qc:106
float VR_DMT_ShotAcross (Ent from, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_ShotAcross);
	float t0;
	glm::vec3 mid, a, b;
	// if(!VR_Parry_WeaponLine(pl, cVR_MainHand))
	t0 = qc::VR_Parry_WeaponLine (pl, G->TRUE_);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector mid = (vr_parry_butt + vr_parry_end) * 0.5;
	mid = (G->vr_parry_butt + G->vr_parry_end) * 0.5f;
	// makevectors(pl.v_angle);
	bi::makevectors (E (pl)->v_angle);
	// vector a = mid + v_right * 48, b = mid - v_right * 48;
	a = mid + (G->v_right * 48.0f);
	b = mid - (G->v_right * 48.0f);
	// trace_fraction = 1;
	G->trace_fraction = 1.0f;
	// trace_ent = world;
	G->trace_ent = G->world;
	// VR_PD_Shot(from, a, b, b - a, 100, QVR_AGS_PELLET);
	qc::VR_PD_Shot (from, a, b, b - a, 100.0f, G->cVR_OffHand);
	// return TRUE;
	return G->TRUE_;
}

// vr_dmrules_test.qc:122
void VR_DMT_Arm (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Arm);
	float t0;
	// if(!VRIsHandWeaponless(pl, cVR_MainHand))
	t0 = E (pl)->weapon;
	if (!((t0 + (E (pl)->weapon2 * 0.0f)) == 0.0f))
	{
		// return;
		return;
	}
	// entity os = self;
	// self = pl;
	const SelfScope selfScope (pl);
	// VR_WeaponUtil_EntAddWeapon(pl, WID_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (pl, 4.0f);
	// VRGiveEntWeapon(pl, cVR_MainHand, WID_SHOTGUN, 0, 5);
	qc::VRGiveEntWeapon (pl, G->TRUE_, 4.0f, 0.0f, 5.0f);
	// self = os;
	// };
}

// vr_dmrules_test.qc:135
void VR_DMT_Run (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Run);
	float t1 = F (77540); // (read before written on a path: the VM's slot)
	float t2 = F (77541); // (read before written on a path: the VM's slot)
	float t7 = F (77546); // (read before written on a path: the VM's slot)
	float t11 = F (77550); // (read before written on a path: the VM's slot)
	float t13 = F (77552); // (read before written on a path: the VM's slot)
	float t20 = F (77559); // (read before written on a path: the VM's slot)
	float t24 = F (77563); // (read before written on a path: the VM's slot)
	float aid, ammo, across, acrossHim, lc, onLine, takes, fast, held, slips, gun, t0, t3, t5, t9, t15, t17, t18, t22;
	int p, e, bot, it, os, him, endedBy, t16;
	glm::vec3 side, mid, chest, wasPos, wasVel, wasBody, away, v0;
	// if(vr_dmt_on != ask)
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		// vr_dmt_on = ask;
		G->vr_dmt_on = ask;
		// vr_dmt_chance = cvar_hget(cvarh_vr_player_disarm_chance);
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		// vr_dmt_pve = cvar_hget(cvarh_vr_player_disarm);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		// vr_dmt_pvp = cvar_hget(cvarh_vr_player_disarm_pvp);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		// vr_dmt_dm = deathmatch;
		G->vr_dmt_dm = G->deathmatch;
		// VR_DMT_To(10, 0);
		qc::VR_DMT_To (10.0f, 0.0f);
	}
	// if(vr_dmt_s == 10) // the human, a living bot (one just added or respawning: waited for) and a weapon pickup
	if (G->vr_dmt_s == 10.0f)
	{
		// vr_dmt_n++;
		G->vr_dmt_n = G->vr_dmt_n + 1.0f;
		// vr_dmt_bot = vr_dmt_human = vr_dmt_item = world;
		G->vr_dmt_item = G->world;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot = G->world;
		// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!p)
				break;
			// if(p.ishuman && !vr_dmt_human) { vr_dmt_human = p; }
			t0 = E (p)->ishuman;
			t1 = QCPP_ENOT (G->vr_dmt_human);
			if (t0 && t1)
			{
				G->vr_dmt_human = Ent (p);
			}
			// if(!p.ishuman && (p.flags & FL_CLIENT) && p.health > 0 && !vr_dmt_bot) { vr_dmt_bot = p; }
			t0 = !E (p)->ishuman;
			if (QI (t0))
			{
				t1 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
			}
			t0 = (t0 && t1) && E (p)->health > 0.0f;
			t1 = QCPP_ENOT (G->vr_dmt_bot);
			if (t0 && t1)
			{
				G->vr_dmt_bot = Ent (p);
			}
			// }
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		// entity e = nextent(world);
		e = bi::nextent (G->world).ofs ();
		// while(e && !vr_dmt_item)
		for (;;)
		{
			frame.loop ();
			if (!(QF (e) && QCPP_ENOT (G->vr_dmt_item)))
				break;
			// if(substring(e.classname, 0, 7) == "weapon_" && e.model != string_null && e.solid != SOLID_NOT &&
			t0 = QCPP_SEQ (bi::substring (E (e)->classname, 0.0f, 7.0f).id (), qstr::weapon);
			if (QI (t0))
			{
				t1 = QCPP_SNE (E (e)->model, G->string_null);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (e)->solid != G->cVR_OffHand;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				// e.th_die == weapon_touch)
				t1 = E (e)->th_die == G->weapon_touch;
			}
			if (t0 && t1)
			{
				// vr_dmt_item = e;
				G->vr_dmt_item = Ent (e);
			}
			// e = nextent(e);
			e = bi::nextent (Ent (e)).ofs ();
		}
		// }
		// if((!vr_dmt_bot || !VR_Parry_WeaponLine(vr_dmt_bot, cVR_MainHand)) && vr_dmt_n < VR_DMT_GIVEUP)
		t0 = QCPP_ENOT (G->vr_dmt_bot) || !qc::VR_Parry_WeaponLine (G->vr_dmt_bot, G->TRUE_);
		if (t0 && (G->vr_dmt_n < G->VR_DMT_GIVEUP_))
		{
			// return; // (a bot with a weapon in hand)
			return;
		}
		// VR_Test_Check(deathmatch != 0 && vr_dmt_human && vr_dmt_bot && vr_dmt_item, sprintf(
		t0 = (((G->deathmatch != 0.0f) && G->vr_dmt_human.bits ()) && G->vr_dmt_bot.bits ()) && G->vr_dmt_item.bits ();
		// vr_dmt_bot.netname, vr_dmt_item.classname));
		bi::sprintf (qstr::a_deathmatch_g_with_a_human,
		             G->deathmatch,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits (),
		             E (G->vr_dmt_item)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(deathmatch == 0 || !vr_dmt_human || !vr_dmt_bot || !vr_dmt_item)
		t0 = (G->deathmatch == 0.0f) || QCPP_ENOT (G->vr_dmt_human);
		t0 = t0 || QCPP_ENOT (G->vr_dmt_bot);
		t1 = QCPP_ENOT (G->vr_dmt_item);
		if (t0 || t1)
		{
			// VR_DMT_End();
			qc::VR_DMT_End ();
			// return;
			return;
		}
		// vr_dmt_human.takedamage = DAMAGE_NO;
		G->vr_dmt_human.set (&qfields::takedamage, 0.0f);
		// vr_dmt_bot.takedamage = DAMAGE_NO;
		G->vr_dmt_bot.set (&qfields::takedamage, 0.0f);
		// vr_dmt_wid = vr_dmt_item.weapon;
		G->vr_dmt_wid = E (G->vr_dmt_item)->weapon;
		// vr_dmt_solid = vr_dmt_item.solid;
		G->vr_dmt_solid = E (G->vr_dmt_item)->solid;
		// cvar_set("vr_player_disarm_chance", "100"); // (certain)
		bi::cvar_set (qstr::vr_player_disarm_chance, qstr::n100);
		// VR_DMT_To(0, 0);
		qc::VR_DMT_To (0.0f, 0.0f);
	}
	// if(vr_dmt_s < 0)
	if (G->vr_dmt_s < 0.0f)
	{
		// return;
		return;
	}
	// vr_dmt_n++;
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	// if(vr_dmt_wait > 0)
	if (G->vr_dmt_wait > 0.0f)
	{
		// vr_dmt_wait--;
		G->vr_dmt_wait = G->vr_dmt_wait + -1.0f;
		// return;
		return;
	}
	// entity bot = vr_dmt_bot, it = vr_dmt_item;
	bot = G->vr_dmt_bot.ofs ();
	it = G->vr_dmt_item.ofs ();
	// if(vr_dmt_s == 0) // deathmatch 1: taken, gone, its respawn set
	if (G->vr_dmt_s == 0.0f)
	{
		// deathmatch = 1;
		G->deathmatch = 1.0f;
		// VR_DMT_Touch(bot);
		qc::VR_DMT_Touch (Ent (bot));
		// VR_Test_Check(VR_WeaponUtil_EntHasWeapon(bot, vr_dmt_wid), sprintf("dm 1: the bot touching %s has it", it.classname));
		F (OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon (Ent (bot), G->vr_dmt_wid);
		t0 = F (OFS_RETURN);
		bi::sprintf (qstr::dm_1_the_bot_touching_s, E (it)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(it.model == string_null && it.solid == SOLID_NOT, "dm 1: the pickup is gone (no model, not solid)");
		t0 = QCPP_SEQ (E (it)->model, G->string_null);
		if (QI (t0))
		{
			t1 = E (it)->solid == G->cVR_OffHand;
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::dm_1_the_pickup_is_gone);
		// VR_Test_Check((it.think2 == SUB_regen || it.think2 == VR_PickupObj_Regen) && fabs(it.nextthink2 - (time + it.wait)) < 0.1 && it.wait == 30,
		t0 = E (it)->think2 == G->SUB_regen;
		if (!QI (t0))
		{
			t1 = E (it)->think2 == G->VR_PickupObj_Regen;
		}
		t0 = t0 || t1;
		if (QI (t0))
		{
			t2 = G->time + E (it)->wait;
			t1 = qbi::fabs (E (it)->nextthink2 - t2) < 0.100000001f;
		}
		t0 = (t0 && t1) && E (it)->wait == 30.0f;
		// sprintf("dm 1: it comes back in its wait (%g s; in %.1f s)", it.wait, it.nextthink2 - time));
		t1 = E (it)->nextthink2 - G->time;
		bi::sprintf (qstr::dm_1_it_comes_back_in, E (it)->wait, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_dmt_drop == world || (vr_dmt_drop.classname == "thrown_weapon" &&
		t0 = G->vr_dmt_drop == G->world;
		if (!QI (t0))
		{
			t1 = QCPP_SEQ (E (G->vr_dmt_drop)->classname, qstr::thrown_weapon);
			if (QI (t1))
			{
				// fabs(GetThrownWeaponTimeout(vr_dmt_drop) - (time + VR_WPN_DM_LIFETIME)) < 0.1),
				F (OFS_RETURN) = qc::GetThrownWeaponTimeout (G->vr_dmt_drop);
				t2 = qbi::fabs (F (OFS_RETURN) - (G->time + G->VR_MELEE_JUMP_)) < 0.100000001f;
			}
			t1 = t1 && t2;
		}
		t0 = t0 || t1;
		// sprintf("dm 1: the weapon the bot let go of for it (%s) is removed in %g s", vr_dmt_drop.classname, VR_WPN_DM_LIFETIME));
		bi::sprintf (qstr::dm_1_the_weapon_the_bot, E (G->vr_dmt_drop)->classname.bits (), G->VR_MELEE_JUMP_);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// it.nextthink2 = time + 0.05; // (its wait pulled forward)
		Ent (it).set (&qfields::nextthink2, G->time + 0.0500000007f);
		// if(vr_dmt_drop)
		if (G->vr_dmt_drop)
		{
			// SetThrownWeaponTimeout(vr_dmt_drop, time);
			qc::SetThrownWeaponTimeout (G->vr_dmt_drop, G->time);
		}
		// VR_DMT_To(1, 0);
		qc::VR_DMT_To (1.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 1) // its respawn: as it was
	if (G->vr_dmt_s == 1.0f)
	{
		// if(it.model == string_null || (vr_dmt_drop && vr_dmt_drop.modelindex)) // (a freed edict: no model)
		if (QCPP_SEQ (E (it)->model, G->string_null) || (G->vr_dmt_drop.bits () && E (G->vr_dmt_drop)->modelindex))
		{
			// if(vr_dmt_n > VR_DMT_GIVEUP)
			if (G->vr_dmt_n > G->VR_DMT_GIVEUP_)
			{
				// it.model, vr_dmt_drop.classname));
				bi::sprintf (qstr::timed_out_the_pickup_back_s, E (it)->model.bits (), E (G->vr_dmt_drop)->classname.bits ());
				qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
				// VR_DMT_End();
				qc::VR_DMT_End ();
			}
			// return;
			return;
		}
		// VR_Test_Check(it.model == it.mdl && it.solid == vr_dmt_solid, sprintf(
		t1 = E (it)->mdl.bits ();
		t0 = QCPP_SEQ (E (it)->model, QI (t1));
		if (QI (t0))
		{
			t1 = E (it)->solid == G->vr_dmt_solid;
		}
		t0 = t0 && t1;
		// vr_dmt_n));
		bi::sprintf (qstr::dm_1_the_pickup_back_as, E (it)->model.bits (), E (it)->solid, G->vr_dmt_solid, G->vr_dmt_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(TRUE, "dm 1: the dropped weapon removed at its time");
		qc::VR_Test_Check (G->TRUE_, qstr::dm_1_the_dropped_weapon_removed);
		// VR_DMT_To(2, 2);
		qc::VR_DMT_To (2.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 2) // deathmatch 2: weapons stay
	if (G->vr_dmt_s == 2.0f)
	{
		// deathmatch = 2;
		G->deathmatch = 2.0f;
		// VR_WeaponUtil_EntDelWeapon(bot, vr_dmt_wid);
		qc::VR_WeaponUtil_EntDelWeapon (Ent (bot), G->vr_dmt_wid);
		// float aid = WeaponIdToAmmoId(vr_dmt_wid, 0);
		aid = qc::WeaponIdToAmmoId (G->vr_dmt_wid, 0.0f);
		// VR_DMT_Touch(bot);
		qc::VR_DMT_Touch (Ent (bot));
		// float ammo = VR_AmmoUtil_GetAmmoCountByAmmoId(bot, aid);
		ammo = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (bot), aid);
		// VR_Test_Check(VR_WeaponUtil_EntHasWeapon(bot, vr_dmt_wid) && it.model != string_null && it.solid == vr_dmt_solid,
		t0 = qc::VR_WeaponUtil_EntHasWeapon (Ent (bot), G->vr_dmt_wid);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SNE (E (it)->model, G->string_null);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (it)->solid == G->vr_dmt_solid;
		}
		// "dm 2: the bot without it takes it, the pickup stays");
		qc::VR_Test_Check (float (t0 && t1), qstr::dm_2_the_bot_without_it);
		// VR_DMT_Touch(bot);
		qc::VR_DMT_Touch (Ent (bot));
		// VR_Test_Check(VR_AmmoUtil_GetAmmoCountByAmmoId(bot, aid) == ammo && it.model != string_null,
		t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (bot), aid) == ammo;
		if (QI (t0))
		{
			t1 = QCPP_SNE (E (it)->model, G->string_null);
		}
		t0 = t0 && t1;
		// sprintf("dm 2: having it, not taken again (ammo %g, %g)", ammo, VR_AmmoUtil_GetAmmoCountByAmmoId(bot, aid)));
		F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (bot), aid);
		bi::sprintf (qstr::dm_2_having_it_not_taken, ammo, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// deathmatch = vr_dmt_dm;
		G->deathmatch = G->vr_dmt_dm;
		// VR_DMT_To(3, 2);
		qc::VR_DMT_To (3.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 3) // PvP: the human's shot across the bot's weapon
	if (G->vr_dmt_s == 3.0f)
	{
		// VR_DMT_Arm(bot);
		qc::VR_DMT_Arm (Ent (bot));
		// vr_dmt_dis0 = vr_pd_disarms;
		G->vr_dmt_dis0 = G->vr_pd_disarms;
		// vr_dmt_snd0 = vr_pd_sounds;
		G->vr_dmt_snd0 = G->vr_pd_sounds;
		// vr_dmt_hits0 = vr_pd_hits;
		G->vr_dmt_hits0 = G->vr_pd_hits;
		// float across = VR_DMT_ShotAcross(vr_dmt_human, bot);
		// Test a single copy. VR_DMT_Arm can put a shotgun in the main hand when one is already in the off hand.
		if (E (bot)->weapon2 == E (bot)->weapon)
			qc::VRSetHandEmpty (Ent (bot), G->cVR_OffHand);
		G->vr_dmt_wid = E (bot)->weapon;
		across = qc::VR_DMT_ShotAcross (G->vr_dmt_human, Ent (bot));
		// VR_Test_Check(across && vr_pd_hits > vr_dmt_hits0, sprintf("PvP: the human's shot across the bot's %s counts (%g hits)",
		t0 = across && (G->vr_pd_hits > G->vr_dmt_hits0);
		// WeaponIdToWeaponName(VRGetEntWeapon(bot, cVR_MainHand)), vr_pd_hits - vr_dmt_hits0));
		t1 = E (bot)->weapon;
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (t1 + (E (bot)->weapon2 * 0.0f)).id ();
		bi::sprintf (qstr::pvp_the_human_s_shot_across, F (OFS_RETURN), G->vr_pd_hits - G->vr_dmt_hits0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_DMT_To(4, 0);
		qc::VR_DMT_To (4.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 4)
	if (G->vr_dmt_s == 4.0f)
	{
		// if(vr_pd_disarms == vr_dmt_dis0)
		if (G->vr_pd_disarms == G->vr_dmt_dis0)
		{
			// if(vr_dmt_n > VR_DMT_GIVEUP)
			if (G->vr_dmt_n > G->VR_DMT_GIVEUP_)
			{
				// VR_Test_Check(FALSE, "timed out: the bot's weapon knocked out");
				qc::VR_Test_Check (G->cVR_OffHand, qstr::timed_out_the_bot_s_weapon);
				// VR_DMT_End();
				qc::VR_DMT_End ();
			}
			// return;
			return;
		}
		// VR_Test_Check(TRUE, sprintf("PvP: the bot's weapon knocked out (%g frames)", vr_dmt_n));
		bi::sprintf (qstr::pvp_the_bot_s_weapon_knocked, G->vr_dmt_n);
		qc::VR_Test_Check (G->TRUE_, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_pd_sounds > vr_dmt_snd0, "PvP: the disarm sounds (the clang, the sting)");
		qc::VR_Test_Check (float (G->vr_pd_sounds > G->vr_dmt_snd0), qstr::pvp_the_disarm_sounds_the_clang);
		const float lost = G->vr_dmt_wid;
		const bool gone = E (bot)->weapon != lost && E (bot)->weapon2 != lost &&
		                  !qc::VR_WeaponUtil_EntHasWeapon (Ent (bot), lost);
		qc::VR_Test_Check (gone, Str::engine ("the bot cannot select the knocked-out weapon again"));
		// VR_DMT_To(5, 2);
		qc::VR_DMT_To (5.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 5) // PvP off, then PvE (a non-player's shot): off by default, then on
	if (G->vr_dmt_s == 5.0f)
	{
		// VR_DMT_Arm(bot);
		qc::VR_DMT_Arm (Ent (bot));
		// cvar_set("vr_player_disarm_pvp", "0");
		bi::cvar_set (qstr::vr_player_disarm_pvp, qstr::n0);
		// vr_dmt_hits0 = vr_pd_hits;
		G->vr_dmt_hits0 = G->vr_pd_hits;
		// VR_DMT_ShotAcross(vr_dmt_human, bot);
		qc::VR_DMT_ShotAcross (G->vr_dmt_human, Ent (bot));
		// VR_Test_Check(vr_pd_hits == vr_dmt_hits0, "PvP off: the human's shot across the bot's weapon does nothing");
		qc::VR_Test_Check (float (G->vr_pd_hits == G->vr_dmt_hits0), qstr::pvp_off_the_human_s_shot);
		// cvar_set("vr_player_disarm_pvp", ftos(vr_dmt_pvp));
		bi::cvar_set (qstr::vr_player_disarm_pvp, Str (QI (bi::ftos (G->vr_dmt_pvp).bits ())));
		// if(!vr_dmt_foe)
		if (!G->vr_dmt_foe)
		{
			// vr_dmt_foe = spawn();
			G->vr_dmt_foe = Ent (bi::spawn ().ofs ());
			// vr_dmt_foe.classname = "vr_dmt_foe";
			G->vr_dmt_foe.set (&qfields::classname, qstr::vr_dmt_foe);
		}
		// cvar_set("vr_player_disarm", "0");
		bi::cvar_set (qstr::vr_player_disarm, qstr::n0);
		// VR_DMT_ShotAcross(vr_dmt_foe, bot);
		qc::VR_DMT_ShotAcross (G->vr_dmt_foe, Ent (bot));
		// VR_Test_Check(vr_pd_hits == vr_dmt_hits0, "PvE off (the default): a monster's shot across the bot's weapon does nothing");
		qc::VR_Test_Check (float (G->vr_pd_hits == G->vr_dmt_hits0), qstr::pve_off_the_default_a_monster);
		// cvar_set("vr_player_disarm", "1");
		bi::cvar_set (qstr::vr_player_disarm, qstr::n1);
		// VR_DMT_ShotAcross(vr_dmt_foe, bot);
		qc::VR_DMT_ShotAcross (G->vr_dmt_foe, Ent (bot));
		// VR_Test_Check(vr_pd_hits > vr_dmt_hits0, "PvE on: a monster's shot across it counts");
		qc::VR_Test_Check (float (G->vr_pd_hits > G->vr_dmt_hits0), qstr::pve_on_a_monster_s_shot);
		// cvar_set("vr_player_disarm", ftos(vr_dmt_pve));
		bi::cvar_set (qstr::vr_player_disarm, Str (QI (bi::ftos (G->vr_dmt_pve).bits ())));
		// VR_DMT_To(6, 2);
		qc::VR_DMT_To (6.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 6) // the bot's shot across the human's weapon
	if (G->vr_dmt_s == 6.0f)
	{
		// VR_DMT_Arm(vr_dmt_human);
		qc::VR_DMT_Arm (G->vr_dmt_human);
		// vr_dmt_dis0 = vr_pd_disarms;
		G->vr_dmt_dis0 = G->vr_pd_disarms;
		// vr_dmt_hits0 = vr_pd_hits;
		G->vr_dmt_hits0 = G->vr_pd_hits;
		// float acrossHim = VR_DMT_ShotAcross(bot, vr_dmt_human);
		acrossHim = qc::VR_DMT_ShotAcross (Ent (bot), G->vr_dmt_human);
		// VR_Test_Check(acrossHim && vr_pd_hits > vr_dmt_hits0, sprintf("PvP: the bot's shot across the human's %s counts",
		t0 = acrossHim && (G->vr_pd_hits > G->vr_dmt_hits0);
		// WeaponIdToWeaponName(VRGetEntWeapon(vr_dmt_human, cVR_MainHand))));
		t3 = E (G->vr_dmt_human)->weapon;
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (t3 + (E (G->vr_dmt_human)->weapon2 * 0.0f)).id ();
		bi::sprintf (qstr::pvp_the_bot_s_shot_across, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_DMT_To(7, 0);
		qc::VR_DMT_To (7.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 7)
	if (G->vr_dmt_s == 7.0f)
	{
		// if(vr_pd_disarms == vr_dmt_dis0 || !VRIsHandWeaponless(vr_dmt_human, cVR_MainHand))
		t0 = G->vr_pd_disarms == G->vr_dmt_dis0;
		if (!QI (t0))
		{
			t5 = E (G->vr_dmt_human)->weapon;
			t7 = !((t5 + (E (G->vr_dmt_human)->weapon2 * 0.0f)) == 0.0f);
		}
		if (t0 || t7)
		{
			// if(vr_dmt_n > VR_DMT_GIVEUP)
			if (G->vr_dmt_n > G->VR_DMT_GIVEUP_)
			{
				// VR_Test_Check(FALSE, "timed out: the human's weapon knocked out");
				qc::VR_Test_Check (G->cVR_OffHand, qstr::timed_out_the_human_s_weapon);
				// VR_DMT_End();
				qc::VR_DMT_End ();
			}
			// return;
			return;
		}
		// VR_Test_Check(VRIsHandWeaponless(vr_dmt_human, cVR_MainHand) || vr_pd_last_hand == cVR_MainHand,
		t0 = E (G->vr_dmt_human)->weapon;
		t11 = (t0 + (E (G->vr_dmt_human)->weapon2 * 0.0f)) == 0.0f;
		t9 = t11 || (G->vr_pd_last_hand == G->TRUE_);
		// sprintf("PvP: the human's weapon knocked out by the bot (%g frames)", vr_dmt_n));
		bi::sprintf (qstr::pvp_the_human_s_weapon_knocked, G->vr_dmt_n);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// makevectors(vr_dmt_human.angles_y * '0 1 0');
		bi::makevectors (E (G->vr_dmt_human)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		// vr_dmt_spot = vr_dmt_human.origin + v_forward * 40;
		G->vr_dmt_spot = E (G->vr_dmt_human)->origin + (G->v_forward * 40.0f);
		// VR_DMT_To(8, 0);
		qc::VR_DMT_To (8.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 8) // the bot held in front of the human, facing him, its gun in hand (the lag compensation's past
	if (G->vr_dmt_s == 8.0f)
	{
		// VR_DMT_Arm(bot);
		qc::VR_DMT_Arm (Ent (bot));
		// setorigin(bot, vr_dmt_spot);
		bi::setorigin (Ent (bot), G->vr_dmt_spot);
		// bot.velocity = '0 0 0';
		Ent (bot).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// bot.v_angle = bot.angles = vectoangles(vr_dmt_human.origin - vr_dmt_spot);
		Ent (bot).set (&qfields::angles, bi::vectoangles (E (G->vr_dmt_human)->origin - G->vr_dmt_spot));
		Ent (bot).set (&qfields::v_angle, QV (OFS_RETURN));
		// bot.fixangle = TRUE;
		Ent (bot).set (&qfields::fixangle, G->TRUE_);
		// if(vr_dmt_n < VR_DMT_HOLD)
		if (G->vr_dmt_n < G->VR_ARC_SETTLE_)
		{
			// return;
			return;
		}
		// VR_DMT_To(9, 0);
		qc::VR_DMT_To (9.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 9) // its hands apart; the human's empty hand closed on its gun: a running bot's is too fast to take
	if (G->vr_dmt_s == 9.0f)
	{
		// makevectors(bot.v_angle);
		bi::makevectors (E (bot)->v_angle);
		// vector side = bot.handpos - bot.offhandpos;
		side = E (bot)->handpos - E (bot)->offhandpos;
		// VR_Test_Check(vlen(side) > 10 && side * v_right > 0, sprintf(
		t9 = qbi::vlen (side) > 10.0f;
		if (QI (t9))
		{
			t11 = qdot (side, G->v_right) > 0.0f;
		}
		t9 = t9 && t11;
		// "the bot's hands apart, the main on its right (%.1f units apart, %.1f along its right)", vlen(side),
		F (OFS_RETURN) = qbi::vlen (side);
		// side * v_right));
		bi::sprintf (qstr::the_bot_s_hands_apart_the, F (OFS_RETURN), qdot (side, G->v_right));
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VRIsHandEmpty(vr_dmt_human, cVR_MainHand) && !VRIsHandWeaponless(bot, cVR_MainHand),
		t9 = qc::VRIsHandEmpty (G->vr_dmt_human, G->TRUE_);
		if (t9 != 0.0f)
		{
			t11 = E (bot)->weapon;
			t13 = !((t11 + (E (bot)->weapon2 * 0.0f)) == 0.0f);
		}
		// "the human's main hand empty, the bot's holding its gun");
		qc::VR_Test_Check (float (t9 && t13), qstr::the_human_s_main_hand_empty);
		// entity os = self, him = vr_dmt_human;
		os = G->self.ofs ();
		him = G->vr_dmt_human.ofs ();
		// float lc = lagcompbegin(him);
		lc = bi::lagcompbegin (Ent (him));
		// self = bot;
		G->self = Ent (bot);
		// float onLine = VR_Parry_WeaponLine(bot, cVR_MainHand);
		onLine = qc::VR_Parry_WeaponLine (Ent (bot), G->TRUE_);
		// self = os;
		G->self = Ent (os);
		// vector mid = (vr_parry_butt + vr_parry_end) * 0.5, chest = bot.origin + bot.view_ofs * 0.6;
		mid = (G->vr_parry_butt + G->vr_parry_end) * 0.5f;
		chest = E (bot)->origin + (E (bot)->view_ofs * 0.600000024f);
		// if(lc)
		if (lc != 0.0f)
		{
			// lagcompend();
			bi::lagcompend ();
		}
		// vector wasPos = him.handpos, wasVel = him.handvel;
		wasPos = E (him)->handpos;
		wasVel = E (him)->handvel;
		// float takes = vr_pdg_takes;
		takes = G->vr_pdg_takes;
		// him.handpos = mid;
		Ent (him).set (&qfields::handpos, mid);
		// bot.velocity = v_forward * 320;
		Ent (bot).set (&qfields::velocity, G->v_forward * 320.0f);
		// float fast = onLine && VR_PDG_Try(him, cVR_MainHand);
		if (onLine != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_PDG_Try (Ent (him), G->TRUE_);
		}
		fast = onLine && F (OFS_RETURN);
		// VR_Test_Check(onLine && !fast && him.vr_pdg_of == world, "a running bot's gun: too fast to take hold of");
		t9 = onLine && (!fast);
		if (QI (t9))
		{
			t13 = E (him)->vr_pdg_of == G->world;
		}
		qc::VR_Test_Check (float (t9 && t13), qstr::a_running_bot_s_gun_too);
		// him.vr_pdg_of = world;
		Ent (him).set (&qfields::vr_pdg_of, G->world);
		// bot.velocity = '0 0 0';
		Ent (bot).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// float held = onLine && VR_PDG_Try(him, cVR_MainHand);
		if (onLine != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_PDG_Try (Ent (him), G->TRUE_);
		}
		held = onLine && F (OFS_RETURN);
		// VR_Test_Check(held && him.vr_pdg_of == bot, sprintf("the human's hand takes hold of the still bot's gun (%s)",
		t9 = held != 0.0f;
		if (QI (t9))
		{
			t9 = E (him)->vr_pdg_of.ofs () == bot;
		}
		t9 = held && t9;
		// him.vr_pdg_of.netname));
		bi::sprintf (qstr::the_human_s_hand_takes_hold, E (E (him)->vr_pdg_of)->netname.bits ());
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// vector wasBody = him.velocity;
		wasBody = E (him)->velocity;
		// float slips = vr_pdg_slips;
		slips = G->vr_pdg_slips;
		// float gun = VRGetEntWeapon(bot, cVR_MainHand); // (the bot's chosen gun, or the shotgun VR_DMT_Arm gave it)
		t9 = E (bot)->weapon;
		gun = t9 + (E (bot)->weapon2 * 0.0f);
		// string endedBy = "";
		endedBy = qstr::empty.id ();
		// if(held)
		if (held != 0.0f)
		{
			// him.vr_pdg_since = time - 0.1; // (held a moment)
			Ent (him).set (&qfields::vr_pdg_since, G->time - 0.100000001f);
			// vector away = normalize(mid - chest);
			away = qbi::normalize (mid - chest);
			// him.handpos = mid + away;
			Ent (him).set (&qfields::handpos, mid + away);
			// him.handvel = away * (cvar_hget(cvarh_vr_player_disarm_pull) + 1); // (m/s; his body still: the hand's pull)
			// (Against the bot's own hand, and over VR_PD_HoldFactor: a bot holding its Axe in both hands halves the
			// pull, 2.5 m/s was 1.25 of the 1.5 asked. As vr_botgrab_test.cpp's.)
			t15 = (qbi::cvar_hget (G->cvarh_vr_player_disarm_pull) + 1.0f) / qc::VR_PD_HoldFactor (Ent (bot), G->TRUE_);
			v0 = E (bot)->handvel + away * t15;
			Ent (him).set (&qfields::handvel, v0);
			// him.velocity = '0 0 0';
			Ent (him).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_PDG_Hold(him);
			qc::VR_PDG_Hold (Ent (him));
			// him.health, vr_pdg_takes - takes, vr_pdg_slips - slips, him.vr_pdg_peak, vlen(wasBody),
			t15 = G->vr_pdg_takes - takes;
			t16 = QI (G->vr_pdg_slips - slips);
			// time - VR_HandGrabUtil_Impl_GetLastReleaseTime(him, cVR_MainHand));
			t17 = qbi::vlen (wasBody);
			t18 = E (him)->mainhand_lastreleasetime;
			t20 = G->time - (t18 + (E (him)->offhand_lastreleasetime * 0.0f));
			endedBy = bi::sprintf (qstr::health_g_takes_g_slips_g, E (him)->health, t15, t16, E (him)->vr_pdg_peak, t17, t20)
			              .id ();
		}
		// him.handpos = wasPos;
		Ent (him).set (&qfields::handpos, wasPos);
		// him.handvel = wasVel;
		Ent (him).set (&qfields::handvel, wasVel);
		// him.velocity = wasBody;
		Ent (him).set (&qfields::velocity, wasBody);
		// VR_Test_Check(vr_pdg_takes == takes + 1 && VRGetEntWeapon(him, cVR_MainHand) == gun &&
		t15 = G->vr_pdg_takes == (takes + 1.0f);
		if (QI (t15))
		{
			t16 = QI (E (him)->weapon);
			t20 = (QF (t16) + (E (him)->weapon2 * 0.0f)) == gun;
		}
		t15 = t15 && t20;
		if (QI (t15))
		{
			// VRIsHandWeaponless(bot, cVR_MainHand), sprintf("pulled away: the bot's %s in the human's hand (%s; %s)",
			t20 = E (bot)->weapon;
			t24 = (t20 + (E (bot)->weapon2 * 0.0f)) == 0.0f;
		}
		t15 = t15 && t24;
		// WeaponIdToWeaponName(gun), WeaponIdToWeaponName(VRGetEntWeapon(him, cVR_MainHand)), endedBy));
		t22 = qc::WeaponIdToWeaponName (gun).bits ();
		t24 = E (him)->weapon;
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (t24 + (E (him)->weapon2 * 0.0f)).id ();
		bi::sprintf (qstr::pulled_away_the_bot_s_s, t22, F (OFS_RETURN), endedBy);
		qc::VR_Test_Check (t15, Str (QI (F (OFS_RETURN))));
		// VR_DMT_End();
		qc::VR_DMT_End ();
	}
	// };
}

// vr_dmrules_test.qc:417
Str VR_DMT_Rel (glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Rel);
	// return sprintf("'%.0f %.0f %.0f'", d * v_forward, d * v_right, d * v_up);
	return bi::sprintf (qstr::n0f_0f_0f, qdot (d, G->v_forward), qdot (d, G->v_right), qdot (d, G->v_up));
}

// vr_dmrules_test.qc:422
void VR_DMT_HoldBot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_HoldBot);
	int bot, p, t0, t1;
	// entity bot = vr_dmt_bot;
	bot = G->vr_dmt_bot.ofs ();
	// setorigin(bot, vr_dmt_spot);
	bi::setorigin (Ent (bot), G->vr_dmt_spot);
	// bot.velocity = '0 0 0';
	Ent (bot).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// bot.v_angle = bot.angles = vectoangles(vr_dmt_human.origin - vr_dmt_spot);
	Ent (bot).set (&qfields::angles, bi::vectoangles (E (G->vr_dmt_human)->origin - G->vr_dmt_spot));
	Ent (bot).set (&qfields::v_angle, QV (OFS_RETURN));
	// bot.fixangle = TRUE;
	Ent (bot).set (&qfields::fixangle, G->TRUE_);
	// bot.attack_finished = time + 1; // (its own attacks held off: the test's swing only)
	t1 = QCPP_ADDRESS (bot, fld::attack_finished, 681445);
	QCPP_STOREP (t1, QI (G->time + 1.0f));
	// bot.button0 = 0;
	Ent (bot).set (&qfields::button0, 0.0f);
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p != bot && !p.ishuman && (p.flags & FL_CLIENT))
		t0 = QI (p != bot);
		if (t0)
		{
			t1 = QI (!E (p)->ishuman);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI ((float)((int)E (p)->flags & (int)G->FL_CLIENT_));
		}
		if (QF (t0) && QF (t1))
		{
			// p.attack_finished = time + 1;
			t1 = QCPP_ADDRESS (p, fld::attack_finished, 681466);
			QCPP_STOREP (t1, QI (G->time + 1.0f));
			// p.button0 = 0;
			Ent (p).set (&qfields::button0, 0.0f);
		}
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// if(VRGetEntWeapon(bot, cVR_MainHand) != WID_SWORD)
	t0 = QI (E (bot)->weapon);
	if ((QF (t0) + (E (bot)->weapon2 * 0.0f)) != 13.0f)
	{
		// VR_WeaponUtil_EntAddWeapon(bot, WID_SWORD);
		qc::VR_WeaponUtil_EntAddWeapon (Ent (bot), 13.0f);
		// VRGiveEntWeapon(bot, cVR_MainHand, WID_SWORD, 0, 0);
		qc::VRGiveEntWeapon (Ent (bot), G->TRUE_, 13.0f, 0.0f, 0.0f);
	}
	// };
}

// vr_dmrules_test.qc:451
void VR_DMT_HoldOffHands ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_HoldOffHands);
	int p;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(!p.ishuman && (p.flags & FL_CLIENT))
		if (!E (p)->ishuman && (float)((int)E (p)->flags & (int)G->FL_CLIENT_))
		{
			// p.vr_botpunch_end = max(p.vr_botpunch_end, time);
			Ent (p).set (&qfields::vr_botpunch_end, qbi::max_ (E (p)->vr_botpunch_end, G->time));
			// p.vr_botreach_next = max(p.vr_botreach_next, time + 1);
			Ent (p).set (&qfields::vr_botreach_next, qbi::max_ (E (p)->vr_botreach_next, G->time + 1.0f));
		}
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// };
}

// vr_dmrules_test.qc:467
void VR_DMT_HoldGuards ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_HoldGuards);
	int p;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(!p.ishuman && (p.flags & FL_CLIENT))
		if (!E (p)->ishuman && (float)((int)E (p)->flags & (int)G->FL_CLIENT_))
		{
			// p.vr_botparry_next = max(p.vr_botparry_next, time + 1);
			Ent (p).set (&qfields::vr_botparry_next, qbi::max_ (E (p)->vr_botparry_next, G->time + 1.0f));
			// p.vr_botparry_at = p.vr_botparry_until = 0;
			Ent (p).set (&qfields::vr_botparry_until, 0.0f);
			Ent (p).set (&qfields::vr_botparry_at, 0.0f);
			// p.vr_botparry = 0;
			Ent (p).set (&qfields::vr_botparry, 0.0f);
		}
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// };
}

// vr_dmrules_test.qc:482
void VR_DMT_ArmWith (Ent pl, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_ArmWith);
	float wid, t0, t2, t4;
	// float wid = VRGetEntWeapon(pl, cVR_MainHand);
	t0 = E (pl)->weapon;
	wid = t0 + (E (pl)->weapon2 * 0.0f);
	// if(wid == xWid)
	if (wid == xWid)
	{
		// return;
		return;
	}
	// entity os = self;
	// self = pl;
	const SelfScope selfScope (pl);
	// if(!VRIsHandWeaponless(pl, cVR_MainHand))
	t2 = E (pl)->weapon;
	if (!((t2 + (E (pl)->weapon2 * 0.0f)) == 0.0f))
	{
		// DropWeaponInHand(pl, cVR_MainHand, wid, VRGetEntWeaponFlags(pl, cVR_MainHand));
		t4 = E (pl)->weaponflags;
		qc::DropWeaponInHand (game::self (), pl, G->TRUE_, wid, t4 + (E (pl)->weaponflags2 * 0.0f));
		// else
		// VR_WeaponUtil_EntAddWeapon(pl, xWid);
	}
	else
	{
		qc::VR_WeaponUtil_EntAddWeapon (pl, xWid);
		// VRGiveEntWeapon(pl, cVR_MainHand, xWid, 0, 0);
		qc::VRGiveEntWeapon (pl, G->TRUE_, xWid, 0.0f, 0.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// self = os;
	}
	// };
}

// vr_dmrules_test.qc:502
void VR_DMT_ArmCrowbar (Ent pl)
{
	const FnFrame frame (fnum::VR_DMT_ArmCrowbar);
	// void(entity pl) VR_DMT_ArmCrowbar = { VR_DMT_ArmWith(pl, WID_CROWBAR); };
	qc::VR_DMT_ArmWith (pl, 17.0f);
}

// vr_dmrules_test.qc:505
void VR_DMT_Parry (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Parry);
	float t3 = F (77526); // (read before written on a path: the VM's slot)
	float landed, lost, ternary, read, parried, t0, t1, t4, t5, t7, t8;
	int p, got;
	glm::vec3 spot, ba, bb, ha, hb;
	// if(vr_dmt_on != ask)
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		// vr_dmt_on = ask;
		G->vr_dmt_on = ask;
		// vr_dmt_chance = cvar_hget(cvarh_vr_player_disarm_chance);
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		// vr_dmt_pve = cvar_hget(cvarh_vr_player_disarm);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		// vr_dmt_pvp = cvar_hget(cvarh_vr_player_disarm_pvp);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		// vr_dmt_dm = deathmatch;
		G->vr_dmt_dm = G->deathmatch;
		// cvar_set("vr_player_disarm_pvp", "0"); // (the swing's outcome alone: no roll on his crowbar)
		bi::cvar_set (qstr::vr_player_disarm_pvp, qstr::n0);
		// VR_DMT_To(20, 0);
		qc::VR_DMT_To (20.0f, 0.0f);
	}
	// if(vr_dmt_s == 20) // a living human and bot
	if (G->vr_dmt_s == 20.0f)
	{
		// vr_dmt_n++;
		G->vr_dmt_n = G->vr_dmt_n + 1.0f;
		// vr_dmt_bot = vr_dmt_human = world;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot = G->world;
		// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!p)
				break;
			// if(p.ishuman && p.health > 0 && !vr_dmt_human) { vr_dmt_human = p; }
			t0 = E (p)->ishuman;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			t1 = QCPP_ENOT (G->vr_dmt_human);
			if (t0 && t1)
			{
				G->vr_dmt_human = Ent (p);
			}
			// if(!p.ishuman && (p.flags & FL_CLIENT) && p.health > 0 && !vr_dmt_bot) { vr_dmt_bot = p; }
			t0 = !E (p)->ishuman;
			if (QI (t0))
			{
				t1 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (t0 && QCPP_ENOT (G->vr_dmt_bot))
			{
				G->vr_dmt_bot = Ent (p);
			}
			// }
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		// if((!vr_dmt_bot || !vr_dmt_human) && vr_dmt_n < VR_DMT_GIVEUP)
		t0 = QCPP_ENOT (G->vr_dmt_bot) || QCPP_ENOT (G->vr_dmt_human);
		if (t0 && (G->vr_dmt_n < G->VR_DMT_GIVEUP_))
		{
			// return;
			return;
		}
		// VR_Test_Check(deathmatch != 0 && vr_dmt_human && vr_dmt_bot, sprintf("a deathmatch (%g) with a living human (%s) "
		t0 = ((G->deathmatch != 0.0f) && G->vr_dmt_human.bits ()) && G->vr_dmt_bot.bits ();
		// "and bot (%s)", deathmatch, vr_dmt_human.netname, vr_dmt_bot.netname));
		bi::sprintf (qstr::a_deathmatch_g_with_a_living,
		             G->deathmatch,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(deathmatch == 0 || !vr_dmt_human || !vr_dmt_bot)
		t0 = (G->deathmatch == 0.0f) || QCPP_ENOT (G->vr_dmt_human);
		if (t0 || QCPP_ENOT (G->vr_dmt_bot))
		{
			// VR_DMT_End();
			qc::VR_DMT_End ();
			// return;
			return;
		}
		// vr_dmt_human.health = 999; // (alive through the blow and the bots' own fight)
		G->vr_dmt_human.set (&qfields::health, 999.0f);
		// vr_dmt_bot.takedamage = DAMAGE_NO;
		G->vr_dmt_bot.set (&qfields::takedamage, 0.0f);
		// makevectors(vr_dmt_human.v_viewangle_y * '0 1 0'); // (his head's: his aim turns with his hand's yaw, a level guard's)
		bi::makevectors (E (G->vr_dmt_human)->v_viewangle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		// vr_dmt_spot = vr_dmt_human.origin + v_forward * 40;
		G->vr_dmt_spot = E (G->vr_dmt_human)->origin + (G->v_forward * 40.0f);
		// vr_dmt_held = 0;
		G->vr_dmt_held = 0.0f;
		// VR_DMT_To(21, 0);
		qc::VR_DMT_To (21.0f, 0.0f);
	}
	// if(vr_dmt_s < 0)
	if (G->vr_dmt_s < 0.0f)
	{
		// return;
		return;
	}
	// vr_dmt_n++;
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	// if(vr_dmt_s == 21) // the bot held in front of him with its sword, his crowbar drawn in his hand's pose
	if (G->vr_dmt_s == 21.0f)
	{
		// vr_dmt_human.health = max(vr_dmt_human.health, 999);
		F (OFS_RETURN) = qbi::max_ (E (G->vr_dmt_human)->health, 999.0f);
		G->vr_dmt_human.set (&qfields::health, F (OFS_RETURN));
		// makevectors(vr_dmt_human.v_viewangle_y * '0 1 0');
		bi::makevectors (E (G->vr_dmt_human)->v_viewangle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		// vector spot = vr_dmt_human.origin + v_forward * 40;
		spot = E (G->vr_dmt_human)->origin + (G->v_forward * 40.0f);
		// if(vlen(spot - vr_dmt_spot) > 1 && vr_dmt_held < VR_DMT_GIVEUP)
		t0 = qbi::vlen (spot - G->vr_dmt_spot) > 1.0f;
		if (t0 && (G->vr_dmt_held < G->VR_DMT_GIVEUP_))
		{
			// vr_dmt_n = 0;
			G->vr_dmt_n = 0.0f;
		}
		// vr_dmt_spot = spot;
		G->vr_dmt_spot = spot;
		// vr_dmt_held++;
		G->vr_dmt_held = G->vr_dmt_held + 1.0f;
		// VR_DMT_HoldBot();
		qc::VR_DMT_HoldBot ();
		// (Its enemy is he: a bot's swing goes at its enemy, bot_setvrfields' aim point; busy with the other bot or
		// player B it swung past him, no blow read.)
		G->vr_dmt_bot.set (&qfields::enemy, G->vr_dmt_human);
		// VR_DMT_HoldOffHands();
		qc::VR_DMT_HoldOffHands ();
		// VR_DMT_HoldGuards();
		qc::VR_DMT_HoldGuards ();
		// VR_DMT_ArmCrowbar(vr_dmt_human);
		qc::VR_DMT_ArmCrowbar (G->vr_dmt_human);
		// if(vr_dmt_n < VR_DMT_HOLD || VRGetEntWeapon(vr_dmt_human, cVR_MainHand) != WID_CROWBAR)
		t0 = G->vr_dmt_n < G->VR_ARC_SETTLE_;
		if (!QI (t0))
		{
			t1 = E (G->vr_dmt_human)->weapon;
			t3 = (t1 + (E (G->vr_dmt_human)->weapon2 * 0.0f)) != 17.0f;
		}
		if (t0 || t3)
		{
			// return;
			return;
		}
		// vr_dmt_blows0 = vr_melee_blows;
		G->vr_dmt_blows0 = G->vr_melee_blows;
		// vr_dmt_parry0 = vr_parry_count;
		G->vr_dmt_parry0 = G->vr_parry_count;
		// vr_dmt_read0 = vr_drp_pvp_n;
		G->vr_dmt_read0 = G->vr_drp_pvp_n;
		// entity os = self;
		// self = vr_dmt_bot;
		{
			const SelfScope selfScope (G->vr_dmt_bot);
			// W_Fire_Melee(cVR_MainHand, &vr_dmt_bot.attack_finished);
			t0 = QF (QCPP_ADDRESS (G->vr_dmt_bot, fld::attack_finished, 681751));
			qc::W_Fire_Melee (game::self (), G->TRUE_, QI (t0));
			// self = os;
		}
		// vr_dmt_swung = time;
		G->vr_dmt_swung = G->time;
		// VR_Test_Check(vr_dmt_bot.vr_botswing == time, "the bot's sword swing begun (its hand swings it)");
		qc::VR_Test_Check (float (E (G->vr_dmt_bot)->vr_botswing == G->time), qstr::the_bot_s_sword_swing_begun);
		// VR_Test_Check(vr_dmt_bot.vr_movejump == (cvar_hget(cvarh_vr_pmove_bots) != 0), sprintf(
		t0 = E (G->vr_dmt_bot)->vr_movejump;
		t3 = qbi::cvar_hget (G->cvarh_vr_pmove_bots) != 0.0f;
		t0 = t0 == t3;
		// "the bot walks through the players' moves as vr_pmove_bots says (%g)", cvar_hget(cvarh_vr_pmove_bots)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_pmove_bots);
		bi::sprintf (qstr::the_bot_walks_through_the_players, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_DMT_To(22, 0);
		qc::VR_DMT_To (22.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 22)
	if (G->vr_dmt_s == 22.0f)
	{
		// VR_DMT_HoldBot();
		qc::VR_DMT_HoldBot ();
		G->vr_dmt_bot.set (&qfields::enemy, G->vr_dmt_human); // (as above)
		// VR_DMT_HoldOffHands();
		qc::VR_DMT_HoldOffHands ();
		// VR_DMT_HoldGuards();
		qc::VR_DMT_HoldGuards ();
		// if(vr_dmt_bot.vr_botswing_ph == 2 && vr_dmt_ph != 2)
		if ((E (G->vr_dmt_bot)->vr_botswing_ph == 2.0f) && (G->vr_dmt_ph != 2.0f))
		{
			// makevectors(vr_dmt_bot.v_angle_y * '0 1 0');
			bi::makevectors (E (G->vr_dmt_bot)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
			// handlineat(vr_dmt_bot, cVR_MainHand, 0);
			bi::handlineat (G->vr_dmt_bot, G->TRUE_, 0.0f);
			// vector ba = vr_blow_a - vr_dmt_bot.origin, bb = vr_blow_b - vr_dmt_bot.origin;
			ba = G->vr_blow_a - E (G->vr_dmt_bot)->origin;
			bb = G->vr_blow_b - E (G->vr_dmt_bot)->origin;
			// handlineat(vr_dmt_human, cVR_MainHand, 0);
			bi::handlineat (G->vr_dmt_human, G->TRUE_, 0.0f);
			// vector ha = vr_blow_a - vr_dmt_bot.origin, hb = vr_blow_b - vr_dmt_bot.origin;
			ha = G->vr_blow_a - E (G->vr_dmt_bot)->origin;
			hb = G->vr_blow_b - E (G->vr_dmt_bot)->origin;
			// "of the bot)\n", time - vr_dmt_bot.vr_botswing, VR_DMT_Rel(ba), VR_DMT_Rel(bb),
			t0 = G->time - E (G->vr_dmt_bot)->vr_botswing;
			I (OFS_RETURN) = qc::VR_DMT_Rel (ba).id ();
			t3 = F (OFS_RETURN);
			// WeaponIdToWeaponName(VRGetEntWeapon(vr_dmt_human, cVR_MainHand)), VR_DMT_Rel(ha), VR_DMT_Rel(hb)));
			t4 = qc::VR_DMT_Rel (bb).bits ();
			t5 = E (G->vr_dmt_human)->weapon;
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (t5 + (E (G->vr_dmt_human)->weapon2 * 0.0f)).id ();
			t7 = F (OFS_RETURN);
			I (OFS_RETURN) = qc::VR_DMT_Rel (ha).id ();
			t8 = F (OFS_RETURN);
			I (OFS_RETURN) = qc::VR_DMT_Rel (hb).id ();
			qc::VR_Test_Print (
			    Str (QI (bi::sprintf (qstr::dmtest_at_its_strike_3f_s, t0, t3, t4, t7, t8, F (OFS_RETURN)).bits ())));
		}
		// vr_dmt_ph = vr_dmt_bot.vr_botswing_ph;
		G->vr_dmt_ph = E (G->vr_dmt_bot)->vr_botswing_ph;
		// if(time - vr_dmt_swung < VR_DMT_SWING_DONE)
		if ((G->time - G->vr_dmt_swung) < G->VR_CROWBAR_HOOK_F_)
		{
			// return;
			return;
		}
		// float landed = vr_melee_blows > vr_dmt_blows0 && vr_melee_blow_by == vr_dmt_bot && vr_melee_blow_on == vr_dmt_human;
		t0 = (G->vr_melee_blows > G->vr_dmt_blows0) && (G->vr_melee_blow_by == G->vr_dmt_bot);
		landed = t0 && (G->vr_melee_blow_on == G->vr_dmt_human);
		// float lost = landed ? vr_melee_blow_dmg : 0;
		if (landed != 0.0f)
		{
			ternary = G->vr_melee_blow_dmg;
		}
		else
		{
			ternary = 0.0f;
		}
		lost = ternary;
		// float read = vr_drp_pvp_n > vr_dmt_read0;
		read = G->vr_drp_pvp_n > G->vr_dmt_read0;
		// float parried = vr_parry_count > vr_dmt_parry0 && vr_parry_count_by == vr_dmt_bot;
		parried = (G->vr_parry_count > G->vr_dmt_parry0) && (G->vr_parry_count_by == G->vr_dmt_bot);
		// string got = sprintf("damage %g, read by its line %g, parried %g", lost, vr_drp_pvp_n - vr_dmt_read0, parried);
		got = bi::sprintf (qstr::damage_g_read_by_its_line, lost, G->vr_drp_pvp_n - G->vr_dmt_read0, parried).id ();
		// VR_Test_Check(read, sprintf("its blow read by its blade's line as a player's swing (%s)", got));
		bi::sprintf (qstr::its_blow_read_by_its_blade, got);
		qc::VR_Test_Check (read, Str (QI (F (OFS_RETURN))));
		// if(ask == 2)
		if (ask == 2.0f)
		{
			// VR_Test_Check(landed && lost > 0 && !parried, sprintf("his crowbar held at his side: the blow lands (%s)", got));
			t0 = (landed && (lost > 0.0f)) && (!parried);
			bi::sprintf (qstr::his_crowbar_held_at_his_side, got);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(parried && !landed, sprintf("his crowbar held level across its way: parried, no damage (%s)",
		}
		else
		{
			t0 = parried && (!landed);
			// got));
			bi::sprintf (qstr::his_crowbar_held_level_across_its, got);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// vr_dmt_human.health = 100;
		}
		G->vr_dmt_human.set (&qfields::health, 100.0f);
		// VR_DMT_End();
		qc::VR_DMT_End ();
	}
	// };
}

// vr_dmrules_test.qc:644
void VR_DMT_HandsHold ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_HandsHold);
	int ternary;
	// VR_DMT_HoldBot();
	qc::VR_DMT_HoldBot ();
	// vr_dmt_bot.enemy = vr_dmt_on == 5 ? world : vr_dmt_human;
	if (G->vr_dmt_on == 5.0f)
	{
		ternary = G->world.ofs ();
	}
	else
	{
		ternary = G->vr_dmt_human.ofs ();
	}
	G->vr_dmt_bot.set (&qfields::enemy, Ent (ternary));
	// vr_dmt_human.health = max(vr_dmt_human.health, 999);
	F (OFS_RETURN) = qbi::max_ (E (G->vr_dmt_human)->health, 999.0f);
	G->vr_dmt_human.set (&qfields::health, F (OFS_RETURN));
	// };
}

// vr_dmrules_test.qc:651
void VR_DMT_Hands (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Hands);
	float t17 = F (77536); // (read before written on a path: the VM's slot)
	float t19 = F (77538); // (read before written on a path: the VM's slot)
	float t33 = F (77552); // (read before written on a path: the VM's slot)
	float ternary_77506, cleared, hw, ternary_77513, done, landed, ternary_77518, t0, t1, t2, t6, t9, t13, t15, t18,
	    t21, t22, t26, t29, t31, t36, t38;
	int t20 = I (77539); // (read before written on a path: the VM's slot)
	int t27 = I (77546); // (read before written on a path: the VM's slot)
	int ternary, p, bot, os, g_, c, ternary_77515, ternary_77516, t7, t10, t14, t23, t37;
	glm::vec3 spot, v0;
	// if(vr_dmt_on != ask)
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		// vr_dmt_on = ask;
		G->vr_dmt_on = ask;
		// vr_dmt_chance = cvar_hget(cvarh_vr_player_disarm_chance);
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		// vr_dmt_pve = cvar_hget(cvarh_vr_player_disarm);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		// vr_dmt_pvp = cvar_hget(cvarh_vr_player_disarm_pvp);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		// vr_dmt_dm = deathmatch;
		G->vr_dmt_dm = G->deathmatch;
		// cvar_set("vr_player_disarm_pvp", ask == 6 ? "1" : "0");
		if (ask == 6.0f)
		{
			ternary = qstr::n1.id ();
		}
		else
		{
			ternary = qstr::n0.id ();
		}
		bi::cvar_set (qstr::vr_player_disarm_pvp, Str (ternary));
		// cvar_set("vr_player_disarm_chance", "0"); // (no shot's roll: the grab alone)
		bi::cvar_set (qstr::vr_player_disarm_chance, qstr::n0);
		// vr_dmt_dual = cvar_hget(cvarh_vr_bot_dual_wield);
		G->vr_dmt_dual = qbi::cvar_hget (G->cvarh_vr_bot_dual_wield);
		// vr_dmt_dual_set = TRUE;
		G->vr_dmt_dual_set = G->TRUE_;
		// cvar_set("vr_bot_dual_wield", "0"); // (its off hand empty for the reach and the punch: no second gun of its own)
		bi::cvar_set (qstr::vr_bot_dual_wield, qstr::n0);
		// vr_dmt_gun = world;
		G->vr_dmt_gun = G->world;
		// VR_DMT_To(30, 0);
		qc::VR_DMT_To (30.0f, 0.0f);
	}
	// if(vr_dmt_s == 30) // a living human and bot
	if (G->vr_dmt_s == 30.0f)
	{
		// vr_dmt_n++;
		G->vr_dmt_n = G->vr_dmt_n + 1.0f;
		// vr_dmt_bot = vr_dmt_human = world;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot = G->world;
		// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!p)
				break;
			// if(p.ishuman && p.health > 0 && !vr_dmt_human) { vr_dmt_human = p; }
			t0 = E (p)->ishuman;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			t1 = QCPP_ENOT (G->vr_dmt_human);
			if (t0 && t1)
			{
				G->vr_dmt_human = Ent (p);
			}
			// if(!p.ishuman && (p.flags & FL_CLIENT) && p.health > 0 && !vr_dmt_bot) { vr_dmt_bot = p; }
			t0 = !E (p)->ishuman;
			if (QI (t0))
			{
				t1 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (t0 && QCPP_ENOT (G->vr_dmt_bot))
			{
				G->vr_dmt_bot = Ent (p);
			}
			// }
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		// if((!vr_dmt_bot || !vr_dmt_human) && vr_dmt_n < VR_DMT_GIVEUP)
		t0 = QCPP_ENOT (G->vr_dmt_bot) || QCPP_ENOT (G->vr_dmt_human);
		if (t0 && (G->vr_dmt_n < G->VR_DMT_GIVEUP_))
		{
			// return;
			return;
		}
		// VR_Test_Check(deathmatch != 0 && vr_dmt_human && vr_dmt_bot, sprintf("a deathmatch (%g) with a living human (%s) "
		t0 = ((G->deathmatch != 0.0f) && G->vr_dmt_human.bits ()) && G->vr_dmt_bot.bits ();
		// "and bot (%s)", deathmatch, vr_dmt_human.netname, vr_dmt_bot.netname));
		bi::sprintf (qstr::a_deathmatch_g_with_a_living,
		             G->deathmatch,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(deathmatch == 0 || !vr_dmt_human || !vr_dmt_bot)
		t0 = (G->deathmatch == 0.0f) || QCPP_ENOT (G->vr_dmt_human);
		if (t0 || QCPP_ENOT (G->vr_dmt_bot))
		{
			// VR_DMT_End();
			qc::VR_DMT_End ();
			// return;
			return;
		}
		// vr_dmt_bot.takedamage = DAMAGE_NO;
		G->vr_dmt_bot.set (&qfields::takedamage, 0.0f);
		if (ask == 6.0f)
		{
			// (Nothing on his belt: a hip's gun hangs beside the hand it reaches for, and it once drew his holstered
			// Shotgun in place of the held one, "took weapon 4 from player 1's holster 3".)
			qc::VR_FNK_SetHolsters (G->vr_dmt_human, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		}
		// vr_dmt_held = 0;
		G->vr_dmt_held = 0.0f;
		// VR_DMT_To(31, 0);
		qc::VR_DMT_To (31.0f, 0.0f);
	}
	// if(vr_dmt_s < 0)
	if (G->vr_dmt_s < 0.0f)
	{
		// return;
		return;
	}
	// vr_dmt_n++;
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	// entity bot = vr_dmt_bot;
	bot = G->vr_dmt_bot.ofs ();
	// if(vr_dmt_s == 31) // held there, its off hand empty and at rest, his weapon in his hand (6)
	if (G->vr_dmt_s == 31.0f)
	{
		// makevectors(vr_dmt_human.angles_y * '0 1 0');
		bi::makevectors (E (G->vr_dmt_human)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		// vector spot = vr_dmt_human.origin + v_forward * (ask == 5 ? 120 : 40);
		v0 = E (G->vr_dmt_human)->origin;
		if (ask == 5.0f)
		{
			ternary_77506 = 120.0f;
		}
		else
		{
			ternary_77506 = 40.0f;
		}
		spot = v0 + (G->v_forward * ternary_77506);
		// if(vlen(spot - vr_dmt_spot) > 1 && vr_dmt_held < VR_DMT_GIVEUP)
		t0 = qbi::vlen (spot - G->vr_dmt_spot) > 1.0f;
		if (t0 && (G->vr_dmt_held < G->VR_DMT_GIVEUP_))
		{
			// vr_dmt_n = 0;
			G->vr_dmt_n = 0.0f;
		}
		// vr_dmt_spot = spot;
		G->vr_dmt_spot = spot;
		// vr_dmt_held++;
		G->vr_dmt_held = G->vr_dmt_held + 1.0f;
		// VR_DMT_HandsHold();
		qc::VR_DMT_HandsHold ();
		// entity os = self;
		os = G->self.ofs ();
		// self = bot;
		G->self = Ent (bot);
		// if(!VRIsHandWeaponless(bot, cVR_OffHand))
		t2 = E (bot)->weapon2;
		if (!(((E (bot)->weapon * 0.0f) + t2) == 0.0f))
		{
			// if(VR_WeaponUtil_EntHasWeapon(bot, VRGetEntWeapon(bot, cVR_OffHand)))
			t6 = E (bot)->weapon2;
			t7 = QI (qc::VR_WeaponUtil_EntHasWeapon (Ent (bot), (E (bot)->weapon * 0.0f) + t6) != 0.0f);
			if (t7)
			{
				// VRGiveEntWeapon(bot, cVR_OffHand, WID_FIST, 0, 0);
				qc::VRGiveEntWeapon (Ent (bot), G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
				// else
				// DropWeaponInHand(bot, cVR_OffHand, VRGetEntWeapon(bot, cVR_OffHand), VRGetEntWeaponFlags(bot, cVR_OffHand));
			}
			else
			{
				t9 = E (bot)->weapon2;
				t13 = E (bot)->weaponflags2;
				qc::DropWeaponInHand (game::self (),
				                      Ent (bot),
				                      G->cVR_OffHand,
				                      (E (bot)->weapon * 0.0f) + t9,
				                      (E (bot)->weaponflags * 0.0f) + t13);
				// self = os;
			}
		}
		G->self = Ent (os);
		// bot.vr_botreach_next = time + 1; // (nothing begun before the test's start)
		Ent (bot).set (&qfields::vr_botreach_next, G->time + 1.0f);
		// bot.vr_botpunch_end = time;
		Ent (bot).set (&qfields::vr_botpunch_end, G->time);
		// if(ask == 6)
		if (ask == 6.0f)
		{
			// VR_DMT_ArmWith(vr_dmt_human, WID_SHOTGUN);
			qc::VR_DMT_ArmWith (G->vr_dmt_human, 4.0f);
		}
		// if(vr_dmt_n < VR_DMT_HOLD || bot.vr_botreach || bot.vr_botpunch > 0 ||
		t14 = E (bot)->vr_botreach.ofs ();
		t10 = QI ((G->vr_dmt_n < G->VR_ARC_SETTLE_) || QF (t14));
		if (!t10)
		{
			t14 = QI (E (bot)->vr_botpunch > 0.0f);
		}
		t10 = QI (QF (t10) || QF (t14));
		if (!t10)
		{
			// (ask == 6 && VRGetEntWeapon(vr_dmt_human, cVR_MainHand) != WID_SHOTGUN))
			t14 = QI (ask == 6.0f);
			if (t14)
			{
				t15 = E (G->vr_dmt_human)->weapon;
				t17 = (t15 + (E (G->vr_dmt_human)->weapon2 * 0.0f)) != 4.0f;
			}
			t14 = QI (QF (t14) && t17);
		}
		if (QF (t10) || QF (t14))
		{
			// return;
			return;
		}
		// if(ask == 5)
		if (ask == 5.0f)
		{
			// os = self;
			os = G->self.ofs ();
			// self = vr_dmt_human;
			G->self = G->vr_dmt_human;
			// VR_WeaponUtil_EntAddWeapon(vr_dmt_human, WID_NAILGUN);
			qc::VR_WeaponUtil_EntAddWeapon (G->vr_dmt_human, 6.0f);
			// VRGiveEntWeapon(vr_dmt_human, cVR_OffHand, WID_NAILGUN, 0, 0);
			qc::VRGiveEntWeapon (G->vr_dmt_human, G->cVR_OffHand, 6.0f, 0.0f, 0.0f);
			// DropWeaponInHand(vr_dmt_human, cVR_OffHand, WID_NAILGUN, VRGetEntWeaponFlags(vr_dmt_human, cVR_OffHand));
			t17 = E (G->vr_dmt_human)->weaponflags2;
			qc::DropWeaponInHand (game::self (),
			                      G->vr_dmt_human,
			                      G->cVR_OffHand,
			                      6.0f,
			                      (E (G->vr_dmt_human)->weaponflags * 0.0f) + t17);
			// self = os;
			G->self = Ent (os);
			// vr_dmt_gun = world;
			G->vr_dmt_gun = G->world;
			// for(entity g = nextent(world); g; g = nextent(g))
			g_ = bi::nextent (G->world).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!g_)
					break;
				// if((g.handtouch == wpnthrow_handtouch) && (g.weapon == WID_NAILGUN))
				t18 = E (g_)->handtouch == G->wpnthrow_handtouch;
				if (QI (t18))
				{
					t19 = E (g_)->weapon == 6.0f;
				}
				if (t18 && t19)
				{
					// vr_dmt_gun = g;
					G->vr_dmt_gun = Ent (g_);
				}
				// }
				g_ = bi::nextent (Ent (g_)).ofs ();
			}
			// VR_Test_Check(vr_dmt_gun != world, "a nailgun let go of, to lie in front of the bot");
			qc::VR_Test_Check (float (G->vr_dmt_gun != G->world), qstr::a_nailgun_let_go_of_to);
			// if(!vr_dmt_gun)
			if (!G->vr_dmt_gun)
			{
				// VR_DMT_End();
				qc::VR_DMT_End ();
				// return;
				return;
			}
			// makevectors(bot.angles_y * '0 1 0');
			bi::makevectors (E (bot)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
			// setorigin(vr_dmt_gun, bot.origin + v_forward * 20);
			bi::setorigin (G->vr_dmt_gun, E (bot)->origin + (G->v_forward * 20.0f));
			// vr_dmt_gun.velocity = '0 0 0';
			G->vr_dmt_gun.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// float cleared = 0;
			cleared = 0.0f;
			// entity c = findradius(bot.origin, VR_DMT_REACH_CLEAR);
			RadiusList inRange (E (bot)->origin, G->ad_SPEED_ROCSTEERDIS);
			c = inRange.next ();
			// while(c)
			for (;;)
			{
				frame.loop ();
				if (!c)
					break;
				// if(c != vr_dmt_gun && (c.handtouch == wpnthrow_handtouch || c.handtouch == BackpackTouch))
				t18 = c != G->vr_dmt_gun.ofs ();
				if (QI (t18))
				{
					t19 = E (c)->handtouch == G->wpnthrow_handtouch;
					if (!QI (t19))
					{
						t20 = QI (E (c)->handtouch == G->BackpackTouch);
					}
					t19 = t19 || QF (t20);
				}
				if (t18 && t19)
				{
					// remove(c);
					bi::remove (Ent (c));
					// cleared++;
					cleared = cleared + 1.0f;
				}
				// c = cn;
				c = inRange.next ();
			}
			// }
			// if(cleared > 0)
			if (cleared > 0.0f)
			{
				// VR_Test_Print(sprintf("dmtest: %g other things lying near the bot taken away\n", cleared));
				qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::dmtest_g_other_things_lying_near, cleared).bits ())));
			}
			// vr_dmt_blows0 = vr_melee_blows;
		}
		G->vr_dmt_blows0 = G->vr_melee_blows;
		// vr_dmt_takes0 = vr_pdg_takes;
		G->vr_dmt_takes0 = G->vr_pdg_takes;
		// vr_dmt_began = 0;
		G->vr_dmt_began = 0.0f;
		// bot.vr_botreach_next = 0;
		Ent (bot).set (&qfields::vr_botreach_next, 0.0f);
		// bot.vr_botpunch_end = -1;
		Ent (bot).set (&qfields::vr_botpunch_end, -1.0f);
		// vr_dmt_swung = time;
		G->vr_dmt_swung = G->time;
		// VR_DMT_To(32, 0);
		qc::VR_DMT_To (32.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 32)
	if (G->vr_dmt_s == 32.0f)
	{
		// VR_DMT_HandsHold();
		qc::VR_DMT_HandsHold ();
		// if(ask == 6)
		if (ask == 6.0f)
		{
			// float hw = VRGetEntWeapon(vr_dmt_human, cVR_MainHand);
			t18 = E (G->vr_dmt_human)->weapon;
			hw = t18 + (E (G->vr_dmt_human)->weapon2 * 0.0f);
			// VR_DMT_ArmWith(vr_dmt_human, ((hw == WID_FIST) && (vr_pdg_takes == vr_dmt_takes0)) ? WID_SHOTGUN : hw);
			if ((hw == 0.0f) && (G->vr_pdg_takes == G->vr_dmt_takes0))
			{
				ternary_77513 = 4.0f;
			}
			else
			{
				ternary_77513 = hw;
			}
			qc::VR_DMT_ArmWith (G->vr_dmt_human, ternary_77513);
		}
		// if(bot.vr_botpunch > 0 && !vr_dmt_began)
		if ((E (bot)->vr_botpunch > 0.0f) && (!G->vr_dmt_began))
		{
			// vr_dmt_began = time;
			G->vr_dmt_began = G->time;
			// VR_Test_Print(sprintf("dmtest: the bot punches %s (%.3f s in)\n", bot.vr_botpunch_of.netname, time - vr_dmt_swung));
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::dmtest_the_bot_punches_s_3f, E (E (bot)->vr_botpunch_of)->netname.bits (), G->time - G->vr_dmt_swung)
			        .bits ())));
		}
		// if(bot.vr_botreach && !vr_dmt_began)
		t21 = !G->vr_dmt_began;
		if (E (bot)->vr_botreach.bits () && t21)
		{
			// vr_dmt_began = time;
			G->vr_dmt_began = G->time;
			// VR_Test_Print(sprintf("dmtest: the bot's off hand reaches for %s (%.3f s in)\n", bot.vr_botreach.classname,
			// time - vr_dmt_swung));
			t21 = G->time - G->vr_dmt_swung;
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::dmtest_the_bot_s_off_hand, E (E (bot)->vr_botreach)->classname.bits (), t21).bits ())));
		}
		// float done = FALSE;
		done = 0.0f;
		// if(ask == 4) { done = ((vr_dmt_began != 0) && (bot.vr_botpunch <= 0)); }
		if (ask == 4.0f)
		{
			t20 = QI (G->vr_dmt_began != 0.0f);
			if (t20)
			{
				t21 = E (bot)->vr_botpunch <= 0.0f;
			}
			done = QF (t20) && t21;
		}
		// if(ask == 5) { done = VRGetEntWeapon(bot, cVR_OffHand) == WID_NAILGUN; }
		if (ask == 5.0f)
		{
			t22 = E (bot)->weapon2;
			done = ((E (bot)->weapon * 0.0f) + t22) == 6.0f;
		}
		// if(ask == 6) { done = ((vr_pdg_takes > vr_dmt_takes0) && (VRGetEntWeapon(bot, cVR_OffHand) == WID_SHOTGUN)); }
		if (ask == 6.0f)
		{
			t23 = QI (G->vr_pdg_takes > G->vr_dmt_takes0);
			if (t23)
			{
				t26 = E (bot)->weapon2;
				t27 = QI (((E (bot)->weapon * 0.0f) + t26) == 4.0f);
			}
			done = QF (t23) && QF (t27);
		}
		// if(!done && time - vr_dmt_swung < 4)
		t23 = QI (!done);
		if (t23)
		{
			t27 = QI ((G->time - G->vr_dmt_swung) < 4.0f);
		}
		if (QF (t23) && QF (t27))
		{
			// return;
			return;
		}
		// VR_Test_Check(vr_dmt_began != 0, sprintf("its off hand %s", ask == 4 ? "punches him" :
		t23 = QI (G->vr_dmt_began != 0.0f);
		if (ask == 4.0f)
		{
			ternary_77515 = qstr::punches_him.id ();
			// (ask == 5 ? "reaches for the nailgun" : "reaches for his shotgun")));
		}
		else
		{
			if (ask == 5.0f)
			{
				ternary_77516 = qstr::reaches_for_the_nailgun.id ();
			}
			else
			{
				ternary_77516 = qstr::reaches_for_his_shotgun.id ();
			}
			ternary_77515 = ternary_77516;
		}
		bi::sprintf (qstr::its_off_hand_s, ternary_77515);
		qc::VR_Test_Check (QF (t23), Str (QI (F (OFS_RETURN))));
		// if(ask == 4)
		if (ask == 4.0f)
		{
			// float landed = (vr_melee_blows > vr_dmt_blows0) && (vr_melee_blow_by == bot) && (vr_melee_blow_on == vr_dmt_human);
			t23 = QI ((G->vr_melee_blows > G->vr_dmt_blows0) && (G->vr_melee_blow_by.ofs () == bot));
			landed = QF (t23) && (G->vr_melee_blow_on == G->vr_dmt_human);
			// VR_Test_Check(landed && (vr_melee_blow_dmg > 0) && (vr_melee_blow_hand == cVR_OffHand + 1), sprintf(
			t23 = QI ((landed && (G->vr_melee_blow_dmg > 0.0f)) && (G->vr_melee_blow_hand == 1.0f));
			// vr_melee_blows - vr_dmt_blows0, landed ? vr_melee_blow_dmg : 0, vr_melee_blow_hand - 1));
			t27 = QI (G->vr_melee_blows - G->vr_dmt_blows0);
			if (landed != 0.0f)
			{
				ternary_77518 = G->vr_melee_blow_dmg;
			}
			else
			{
				ternary_77518 = 0.0f;
			}
			bi::sprintf (qstr::its_fist_s_blow_lands_on, t27, ternary_77518, G->vr_melee_blow_hand - 1.0f);
			qc::VR_Test_Check (QF (t23), Str (QI (F (OFS_RETURN))));
		}
		// if(ask == 5)
		if (ask == 5.0f)
		{
			// VR_Test_Check(done && !vr_dmt_gun.modelindex, sprintf("its hand takes it, the gun gone from the floor (off hand: %s)",
			t23 = QI (done != 0.0f);
			if (t23)
			{
				t23 = QI (!E (G->vr_dmt_gun)->modelindex);
			}
			t23 = QI (done && QF (t23));
			// WeaponIdToWeaponName(VRGetEntWeapon(bot, cVR_OffHand))));
			t29 = E (bot)->weapon2;
			I (OFS_RETURN) = qc::WeaponIdToWeaponName ((E (bot)->weapon * 0.0f) + t29).id ();
			bi::sprintf (qstr::its_hand_takes_it_the_gun, F (OFS_RETURN));
			qc::VR_Test_Check (QF (t23), Str (QI (F (OFS_RETURN))));
			// if(vr_dmt_gun.modelindex)
			if (E (G->vr_dmt_gun)->modelindex != 0.0f)
			{
				// remove(vr_dmt_gun);
				bi::remove (G->vr_dmt_gun);
			}
			// if(ask == 6)
		}
		if (ask == 6.0f)
		{
			// VR_Test_Check(done && VRIsHandWeaponless(vr_dmt_human, cVR_MainHand), sprintf(
			if (done != 0.0f)
			{
				t23 = QI (E (G->vr_dmt_human)->weapon);
				t33 = (QF (t23) + (E (G->vr_dmt_human)->weapon2 * 0.0f)) == 0.0f;
			}
			t31 = done && t33;
			// vr_pdg_takes - vr_dmt_takes0, WeaponIdToWeaponName(VRGetEntWeapon(bot, cVR_OffHand)),
			t33 = G->vr_pdg_takes - G->vr_dmt_takes0;
			t36 = E (bot)->weapon2;
			// WeaponIdToWeaponName(VRGetEntWeapon(vr_dmt_human, cVR_MainHand))));
			t37 = QI (qc::WeaponIdToWeaponName ((E (bot)->weapon * 0.0f) + t36).bits ());
			t38 = E (G->vr_dmt_human)->weapon;
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (t38 + (E (G->vr_dmt_human)->weapon2 * 0.0f)).id ();
			bi::sprintf (qstr::its_hand_closes_on_his_shotgun, t33, t37, F (OFS_RETURN));
			qc::VR_Test_Check (t31, Str (QI (F (OFS_RETURN))));
		}
		// vr_dmt_human.health = 100;
		G->vr_dmt_human.set (&qfields::health, 100.0f);
		// VR_DMT_End();
		qc::VR_DMT_End ();
	}
	// };
}

// vr_dmrules_test.qc:864
void VR_DMT_LayLoose ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_LayLoose);
	float i, k;
	int g_, w;
	glm::vec3 at;
	// makevectors(vr_dmt_human.angles_y * '0 1 0');
	bi::makevectors (E (G->vr_dmt_human)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// vector at = vr_dmt_human.origin + v_forward * 64;
	at = E (G->vr_dmt_human)->origin + (G->v_forward * 64.0f);
	// for(float i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 8.0f))
			break;
		// entity g = spawn();
		g_ = bi::spawn ().ofs ();
		// setmodel(g, "progs/gib1.mdl");
		bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
		// setorigin(g, at + v_right * (i * 8 - 28));
		bi::setorigin (Ent (g_), at + (G->v_right * ((i * 8.0f) - 28.0f)));
		// g.movetype = MOVETYPE_BOUNCE;
		Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
		// g.think = SUB_Remove;
		Ent (g_).set (&qfields::think, G->SUB_Remove);
		// g.nextthink = time + 30;
		Ent (g_).set (&qfields::nextthink, G->time + 30.0f);
		// VR_MakeGibGrabbable(g);
		qc::VR_MakeGibGrabbable (Ent (g_));
		// g.vr_gib_made = time; // (6 the oldest of all, 2 the youngest)
		Ent (g_).set (&qfields::vr_gib_made, G->time);
		// if(i < 6)
		if (i < 6.0f)
		{
			// g.vr_gib_made = time - 1000 + i;
			Ent (g_).set (&qfields::vr_gib_made, (G->time - 1000.0f) + i);
		}
		// vr_dmt_gibs[i] = g;
		qc::ArraySet_vr_dmt_gibs (i, g_);
		// }
		i = i + 1.0f;
	}
	// for(float k = 0; k < 5; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 5.0f))
			break;
		// entity w = spawn();
		w = bi::spawn ().ofs ();
		// MakeThrown(w, vr_dmt_human, WID_SHOTGUN, 0, world, at + v_forward * 24 + v_right * (k * 12 - 24), '0 0 0',
		// '0 0 0', '0 0 0', FALSE, FALSE, 0);
		QSETV (54559, glm::vec3 (0.0f, 0.0f, 0.0f));
		F (54562) = G->cVR_OffHand;
		F (54605) = G->cVR_OffHand;
		F (54608) = 0.0f;
		QCALL (qc::MakeThrown,
		       w,
		       G->vr_dmt_human,
		       4.0f,
		       0.0f,
		       G->world,
		       (at + (G->v_forward * 24.0f)) + (G->v_right * ((k * 12.0f) - 24.0f)),
		       glm::vec3 (0.0f, 0.0f, 0.0f),
		       glm::vec3 (0.0f, 0.0f, 0.0f));
		// SetThrownWeaponTimeout(w, time + 100);
		qc::SetThrownWeaponTimeout (Ent (w), G->time + 100.0f);
		// if(k < 3)
		if (k < 3.0f)
		{
			// SetThrownWeaponTimeout(w, time + 0.5 + k * 0.01);
			qc::SetThrownWeaponTimeout (Ent (w), (G->time + 0.5f) + (k * 0.00999999978f));
		}
		// vr_dmt_wpns[k] = w;
		qc::ArraySet_vr_dmt_wpns (k, w);
		// }
		k = k + 1.0f;
	}
	// };
}

// vr_dmrules_test.qc:899
float VR_DMT_GibsLeft (float a, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_GibsLeft);
	float t1 = F (87594); // (read before written on a path: the VM's slot)
	float n, i, t0;
	// float n = 0;
	n = 0.0f;
	// for(float i = a; i < b; i++)
	i = a;
	for (;;)
	{
		frame.loop ();
		if (!(i < b))
			break;
		// if(vr_dmt_gibs[i].modelindex != 0 && vr_dmt_gibs[i].vr_gib)
		t0 = E ((qc::ArrayGet_vr_dmt_gibs (i), I (OFS_RETURN)))->modelindex;
		t0 = t0 != 0.0f;
		if (QI (t0))
		{
			t1 = E ((qc::ArrayGet_vr_dmt_gibs (i), I (OFS_RETURN)))->vr_gib;
		}
		if (t0 && t1)
		{
			// n++;
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_dmrules_test.qc:912
float VR_DMT_WeaponsLeft (float a, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_WeaponsLeft);
	float n, i, t0;
	int t1 = I (87594); // (read before written on a path: the VM's slot)
	// float n = 0;
	n = 0.0f;
	// for(float i = a; i < b; i++)
	i = a;
	for (;;)
	{
		frame.loop ();
		if (!(i < b))
			break;
		// if(vr_dmt_wpns[i].modelindex != 0 && vr_dmt_wpns[i].classname == "thrown_weapon")
		t0 = E ((qc::ArrayGet_vr_dmt_wpns (i), I (OFS_RETURN)))->modelindex;
		t0 = t0 != 0.0f;
		if (QI (t0))
		{
			t1 = E ((qc::ArrayGet_vr_dmt_wpns (i), I (OFS_RETURN)))->classname.id ();
			t1 = QI (QCPP_SEQ (t1, qstr::thrown_weapon));
		}
		if (t0 && QF (t1))
		{
			// n++;
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_dmrules_test.qc:925
void VR_DMT_Loose (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Loose);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float gibs, weapons, far_, t0;
	int p, e, e_77509;
	glm::vec3 at;
	// if(vr_dmt_on != ask)
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		// vr_dmt_on = ask;
		G->vr_dmt_on = ask;
		// vr_dmt_chance = cvar_hget(cvarh_vr_player_disarm_chance);
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		// vr_dmt_pve = cvar_hget(cvarh_vr_player_disarm);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		// vr_dmt_pvp = cvar_hget(cvarh_vr_player_disarm_pvp);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		// vr_dmt_dm = deathmatch;
		G->vr_dmt_dm = G->deathmatch;
		// vr_dmt_gmax = cvar_hget(cvarh_vr_dm_gibs_max);
		G->vr_dmt_gmax = qbi::cvar_hget (G->cvarh_vr_dm_gibs_max);
		// vr_dmt_wmax = cvar_hget(cvarh_vr_dm_weapons_max);
		G->vr_dmt_wmax = qbi::cvar_hget (G->cvarh_vr_dm_weapons_max);
		// vr_dmt_start = world;
		G->vr_dmt_start = G->world;
		// VR_DMT_To(40, 0);
		qc::VR_DMT_To (40.0f, 0.0f);
	}
	// if(vr_dmt_s == 40) // a living human and bot
	if (G->vr_dmt_s == 40.0f)
	{
		// vr_dmt_n++;
		G->vr_dmt_n = G->vr_dmt_n + 1.0f;
		// vr_dmt_bot = vr_dmt_human = world;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot = G->world;
		// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!p)
				break;
			// if(p.ishuman && p.health > 0 && !vr_dmt_human) { vr_dmt_human = p; }
			t0 = E (p)->ishuman;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			t1 = QCPP_ENOT (G->vr_dmt_human);
			if (t0 && t1)
			{
				G->vr_dmt_human = Ent (p);
			}
			// if(!p.ishuman && (p.flags & FL_CLIENT) && p.health > 0 && !vr_dmt_bot) { vr_dmt_bot = p; }
			t0 = !E (p)->ishuman;
			if (QI (t0))
			{
				t1 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (t0 && QCPP_ENOT (G->vr_dmt_bot))
			{
				G->vr_dmt_bot = Ent (p);
			}
			// }
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		// if((!vr_dmt_bot || !vr_dmt_human) && vr_dmt_n < VR_DMT_GIVEUP)
		t0 = QCPP_ENOT (G->vr_dmt_bot) || QCPP_ENOT (G->vr_dmt_human);
		if (t0 && (G->vr_dmt_n < G->VR_DMT_GIVEUP_))
		{
			// return;
			return;
		}
		// VR_Test_Check(vr_dmt_dm != 0 && vr_dmt_human && vr_dmt_bot, sprintf("a deathmatch (%g) with a living human (%s) "
		t0 = ((G->vr_dmt_dm != 0.0f) && G->vr_dmt_human.bits ()) && G->vr_dmt_bot.bits ();
		// "and bot (%s)", vr_dmt_dm, vr_dmt_human.netname, vr_dmt_bot.netname));
		bi::sprintf (qstr::a_deathmatch_g_with_a_living,
		             G->vr_dmt_dm,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_dmt_dm == 0 || !vr_dmt_human || !vr_dmt_bot)
		t0 = (G->vr_dmt_dm == 0.0f) || QCPP_ENOT (G->vr_dmt_human);
		if (t0 || QCPP_ENOT (G->vr_dmt_bot))
		{
			// VR_DMT_End();
			qc::VR_DMT_End ();
			// return;
			return;
		}
		// if(ask == 7)
		if (ask == 7.0f)
		{
			// cvar_set("vr_dm_gibs_max", "4");
			bi::cvar_set (qstr::vr_dm_gibs_max, qstr::n4);
			// cvar_set("vr_dm_weapons_max", "3");
			bi::cvar_set (qstr::vr_dm_weapons_max, qstr::n3);
			// vr_dml_test_off = TRUE; // (the caps as out of deathmatch first: nothing goes; B25b: not `deathmatch` 0, a
			G->vr_dml_test_off = G->TRUE_;
			// VR_DMT_LayLoose();
			qc::VR_DMT_LayLoose ();
			// VR_DMT_To(41, 3);
			qc::VR_DMT_To (41.0f, 3.0f);
			// return;
			return;
		}
		// VR_DMT_To(50, 0);
		qc::VR_DMT_To (50.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s < 0)
	if (G->vr_dmt_s < 0.0f)
	{
		// return;
		return;
	}
	// vr_dmt_n++;
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	// if(vr_dmt_wait > 0)
	if (G->vr_dmt_wait > 0.0f)
	{
		// vr_dmt_wait--;
		G->vr_dmt_wait = G->vr_dmt_wait + -1.0f;
		// return;
		return;
	}
	// if(vr_dmt_s == 41) // out of deathmatch: all there
	if (G->vr_dmt_s == 41.0f)
	{
		// VR_Test_Check(VR_DMT_GibsLeft(0, 8) == 8 && VR_DMT_WeaponsLeft(0, 5) == 5, sprintf("out of deathmatch the caps "
		t0 = qc::VR_DMT_GibsLeft (0.0f, 8.0f) == 8.0f && qc::VR_DMT_WeaponsLeft (0.0f, 5.0f) == 5.0f;
		// "take nothing: %g of 8 gibs and %g of 5 weapons there", VR_DMT_GibsLeft(0, 8), VR_DMT_WeaponsLeft(0, 5)));
		F (OFS_RETURN) = qc::VR_DMT_GibsLeft (0.0f, 8.0f);
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_DMT_WeaponsLeft (0.0f, 5.0f);
		bi::sprintf (qstr::out_of_deathmatch_the_caps_take, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_dml_test_off = FALSE;
		G->vr_dml_test_off = G->cVR_OffHand;
		// vr_dmt_wgone = vr_dml_weapons_gone;
		G->vr_dmt_wgone = G->vr_dml_weapons_gone;
		// VR_DMT_To(42, 3);
		qc::VR_DMT_To (42.0f, 3.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 42) // in deathmatch: the oldest gone
	if (G->vr_dmt_s == 42.0f)
	{
		// VR_DMLoose_Chain(0);
		qc::VR_DMLoose_Chain (0.0f);
		// float gibs = vr_dml_count;
		gibs = G->vr_dml_count;
		// VR_Test_Check(VR_DMT_GibsLeft(0, 4) == 0 && VR_DMT_GibsLeft(6, 8) == 2 && gibs <= 4, sprintf("in deathmatch "
		t0 = qc::VR_DMT_GibsLeft (0.0f, 4.0f) == 0.0f && qc::VR_DMT_GibsLeft (6.0f, 8.0f) == 2.0f;
		t0 = t0 && (gibs <= 4.0f);
		// VR_DMT_GibsLeft(0, 6)));
		F (OFS_RETURN) = qc::VR_DMT_GibsLeft (0.0f, 6.0f);
		bi::sprintf (qstr::in_deathmatch_the_4_oldest_gibs, gibs, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_DMLoose_Chain(1);
		qc::VR_DMLoose_Chain (1.0f);
		// float weapons = vr_dml_count;
		weapons = G->vr_dml_count;
		// VR_Test_Check(VR_DMT_WeaponsLeft(3, 5) == 2 && weapons <= 3 && vr_dml_weapons_gone - vr_dmt_wgone >= 2,
		t0 = qc::VR_DMT_WeaponsLeft (3.0f, 5.0f) == 2.0f;
		t1 = weapons <= 3.0f;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (G->vr_dml_weapons_gone - G->vr_dmt_wgone) >= 2.0f;
		}
		t0 = t0 && t1;
		// vr_dml_weapons_gone - vr_dmt_wgone, weapons));
		bi::sprintf (qstr::the_weapons_going_soonest_go_first, G->vr_dml_weapons_gone - G->vr_dmt_wgone, weapons);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// cvar_set("vr_dm_gibs_max", ftos(vr_dmt_gmax));
		bi::cvar_set (qstr::vr_dm_gibs_max, Str (QI (bi::ftos (G->vr_dmt_gmax).bits ())));
		// cvar_set("vr_dm_weapons_max", ftos(vr_dmt_wmax));
		bi::cvar_set (qstr::vr_dm_weapons_max, Str (QI (bi::ftos (G->vr_dmt_wmax).bits ())));
		// VR_DMT_End();
		qc::VR_DMT_End ();
		// return;
		return;
	}
	// if(vr_dmt_s == 50) // test 8: only the first start counted, the human on it
	if (G->vr_dmt_s == 50.0f)
	{
		// vr_dmt_start = find(world, classname, "info_player_deathmatch");
		G->vr_dmt_start = Ent (bi::find (G->world, fld::classname, qstr::info_player_deathmatch).ofs ());
		// for(entity e = find(vr_dmt_start, classname, "info_player_deathmatch"); e;
		e = bi::find (G->vr_dmt_start, fld::classname, qstr::info_player_deathmatch).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// e.classname = "info_player_deathmatch_vrtest";
			Ent (e).set (&qfields::classname, qstr::info_player_deathmatch_vrtest);
			// }
			e = bi::find (G->vr_dmt_start, fld::classname, qstr::info_player_deathmatch).ofs ();
		}
		// setorigin(vr_dmt_human, vr_dmt_start.origin + '0 0 1');
		bi::setorigin (G->vr_dmt_human, E (G->vr_dmt_start)->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
		// vr_dmt_human.velocity = '0 0 0';
		G->vr_dmt_human.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_dmt_human.health = max(vr_dmt_human.health, 999); // (the other bots' shots meanwhile; a telefrag's 50000 kills)
		F (OFS_RETURN) = qbi::max_ (E (G->vr_dmt_human)->health, 999.0f);
		t0 = QF (QCPP_ADDRESS (G->vr_dmt_human, fld::health, 682771));
		QCPP_STOREP (QI (t0), I (OFS_RETURN));
		// vr_dmt_hp = vr_dmt_human.health;
		G->vr_dmt_hp = E (G->vr_dmt_human)->health;
		// lastspawn = vr_dmt_start;
		G->lastspawn = G->vr_dmt_start;
		// entity os = self;
		// self = vr_dmt_bot;
		{
			const SelfScope selfScope (G->vr_dmt_bot);
			// PutClientInServer();
			qc::PutClientInServer ();
			// self = os;
		}
		// vector at = vr_dmt_bot.origin - '0 0 1';
		at = E (G->vr_dmt_bot)->origin - glm::vec3 (0.0f, 0.0f, 1.0f);
		// float far = vlen(at - vr_dmt_start.origin);
		far_ = qbi::vlen (at - E (G->vr_dmt_start)->origin);
		// VR_Test_Check(vr_dm_beside && vr_dm_beside.classname == "vr_dm_beside" && vlen(at - vr_dm_beside_at) < 2 &&
		if (G->vr_dm_beside)
		{
			t0 = QCPP_SEQ (E (G->vr_dm_beside)->classname, qstr::vr_dm_beside);
		}
		t0 = (G->vr_dm_beside.bits () && t0) && qbi::vlen (at - G->vr_dm_beside_at) < 2.0f;
		// far >= 47 && far <= 145 && vlen(at - vr_dmt_human.origin) >= 64, sprintf("every start taken: the bot "
		t0 = t0 && (far_ >= 47.0f);
		t1 = far_ <= 145.0f;
		t0 = (t0 && t1) && qbi::vlen (at - E (G->vr_dmt_human)->origin) >= 64.0f;
		// vr_dmt_human.origin), vtos(at)));
		t1 = qbi::vlen (at - E (G->vr_dmt_human)->origin);
		bi::sprintf (qstr::every_start_taken_the_bot_respawned, far_, t1, bi::vtos (at).bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_DMT_To(51, 36); // (0.5 s: the spawn's teledeath lasts 0.2 s)
		qc::VR_DMT_To (51.0f, 36.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 51)
	if (G->vr_dmt_s == 51.0f)
	{
		// VR_Test_Check(vr_dmt_human.health > 0 && vr_dmt_human.deadflag == DEAD_NO && vr_dmt_bot.health > 0,
		t0 = E (G->vr_dmt_human)->health > 0.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_dmt_human)->deadflag == G->cVR_OffHand;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->vr_dmt_bot)->health > 0.0f;
		}
		t0 = t0 && t1;
		// vr_dmt_hp, vr_dmt_bot.health));
		bi::sprintf (qstr::nobody_telefragged_the_human_s_health,
		             E (G->vr_dmt_human)->health,
		             G->vr_dmt_hp,
		             E (G->vr_dmt_bot)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// for(entity e = find(world, classname, "info_player_deathmatch_vrtest"); e;
		e_77509 = bi::find (G->world, fld::classname, qstr::info_player_deathmatch_vrtest).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e_77509)
				break;
			// e.classname = "info_player_deathmatch";
			Ent (e_77509).set (&qfields::classname, qstr::info_player_deathmatch);
			// }
			e_77509 = bi::find (G->world, fld::classname, qstr::info_player_deathmatch_vrtest).ofs ();
		}
		// vr_dmt_human.health = 100;
		G->vr_dmt_human.set (&qfields::health, 100.0f);
		// VR_DMT_End();
		qc::VR_DMT_End ();
	}
	// };
}

// vr_dmrules_test.qc:1068
float VR_DMT_PairFree ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_PairFree);
	float k, clear, t0;
	int d, a, o;
	glm::vec3 p;
	bool t1;
	// entity d = vr_dmt_bot, a = vr_dmt_bot2;
	d = G->vr_dmt_bot.ofs ();
	a = G->vr_dmt_bot2.ofs ();
	// for(float k = 0; k < 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 8.0f))
			break;
		// makevectors(d.angles_y * '0 1 0');
		bi::makevectors (E (d)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		// vector p = d.origin + v_forward * 36;
		p = E (d)->origin + (G->v_forward * 36.0f);
		// tracebox(d.origin, VEC_HULL_MIN, VEC_HULL_MAX, p, TRUE, d); // (walls on the way: the players at the place, below)
		bi::tracebox (E (d)->origin, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, p, G->TRUE_, Ent (d));
		// float clear = ((trace_fraction == 1) && !trace_startsolid);
		clear = (G->trace_fraction == 1.0f) && (!G->trace_startsolid);
		// for(entity o = VR_Player(); o; o = VR_NextPlayer(o)) // (and no other player there: bodies 32 wide)
		o = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!o)
				break;
			// if(o != d && o != a && vlen(o.origin - p) < 40)
			t1 = o != a;
			t0 = (o != d) && t1;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (o)->origin - p) < 40.0f;
			}
			if (t0 && t1)
			{
				// clear = FALSE;
				clear = G->cVR_OffHand;
			}
			// }
			o = bi::find (Ent (o), fld::classname, qstr::player).ofs ();
		}
		// if(clear)
		if (clear != 0.0f)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// d.angles_y = anglemod(d.angles_y + 45);
		bi::anglemod (E (d)->angles.y + 45.0f);
		QSETF (d, fld::angles_y, 682910, F (OFS_RETURN));
		// }
		k = k + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_dmrules_test.qc:1095
void VR_DMT_HoldPair ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_HoldPair);
	float i, t0;
	int d, a, b, ternary, o, ternary_77505;
	// entity d = vr_dmt_bot, a = vr_dmt_bot2;
	d = G->vr_dmt_bot.ofs ();
	a = G->vr_dmt_bot2.ofs ();
	// makevectors(d.angles_y * '0 1 0');
	bi::makevectors (E (d)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// setorigin(a, d.origin + v_forward * 36);
	bi::setorigin (Ent (a), E (d)->origin + (G->v_forward * 36.0f));
	// for(float i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 2.0f))
			break;
		// entity b = i == 0 ? d : a;
		if (i == 0.0f)
		{
			ternary = d;
		}
		else
		{
			ternary = a;
		}
		b = ternary;
		// entity o = i == 0 ? a : d;
		if (i == 0.0f)
		{
			ternary_77505 = a;
		}
		else
		{
			ternary_77505 = d;
		}
		o = ternary_77505;
		// b.velocity = '0 0 0';
		Ent (b).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// b.v_angle = b.angles = vectoangles(o.origin - b.origin);
		Ent (b).set (&qfields::angles, bi::vectoangles (E (o)->origin - E (b)->origin));
		Ent (b).set (&qfields::v_angle, QV (OFS_RETURN));
		// b.fixangle = TRUE;
		Ent (b).set (&qfields::fixangle, G->TRUE_);
		// b.attack_finished = time + 1;
		Ent (b).set (&qfields::attack_finished, G->time + 1.0f);
		// b.button0 = 0;
		Ent (b).set (&qfields::button0, 0.0f);
		// b.enemy = o;
		Ent (b).set (&qfields::enemy, Ent (o));
		// b.health = max(b.health, 999);
		Ent (b).set (&qfields::health, qbi::max_ (E (b)->health, 999.0f));
		// if(VRGetEntWeapon(b, cVR_MainHand) != WID_SWORD)
		t0 = E (b)->weapon;
		if ((t0 + (E (b)->weapon2 * 0.0f)) != 13.0f)
		{
			// VR_WeaponUtil_EntAddWeapon(b, WID_SWORD);
			qc::VR_WeaponUtil_EntAddWeapon (Ent (b), 13.0f);
			// VRGiveEntWeapon(b, cVR_MainHand, WID_SWORD, 0, 0);
			qc::VRGiveEntWeapon (Ent (b), G->TRUE_, 13.0f, 0.0f, 0.0f);
		}
		// }
		i = i + 1.0f;
	}
	// VR_DMT_HoldOffHands();
	qc::VR_DMT_HoldOffHands ();
	// };
}

// vr_dmrules_test.qc:1120
void VR_DMT_Bots (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Bots);
	float t11 = F (87609); // (read before written on a path: the VM's slot)
	float ternary, ok, landed, parried, raised, ternary_77509, mw, ow, two, ternary_77514, both, t0, t1, t4, t6, t10;
	int p, ternary_77503, got, bot, t5;
	// if(vr_dmt_on != ask)
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		// vr_dmt_on = ask;
		G->vr_dmt_on = ask;
		// vr_dmt_chance = cvar_hget(cvarh_vr_player_disarm_chance);
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		// vr_dmt_pve = cvar_hget(cvarh_vr_player_disarm);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		// vr_dmt_pvp = cvar_hget(cvarh_vr_player_disarm_pvp);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		// vr_dmt_pchance = cvar_hget(cvarh_vr_bot_parry_chance);
		G->vr_dmt_pchance = qbi::cvar_hget (G->cvarh_vr_bot_parry_chance);
		// vr_dmt_dm = deathmatch;
		G->vr_dmt_dm = G->deathmatch;
		// cvar_set("vr_player_disarm_pvp", "0"); // (the blows' and the shots' outcomes alone: no disarm rolls)
		bi::cvar_set (qstr::vr_player_disarm_pvp, qstr::n0);
		// vr_dmt_case = 0;
		G->vr_dmt_case = 0.0f;
		// VR_DMT_To(ask == 9 ? 40 : 50, 0);
		if (ask == 9.0f)
		{
			ternary = 40.0f;
		}
		else
		{
			ternary = 50.0f;
		}
		qc::VR_DMT_To (ternary, 0.0f);
	}
	// if(vr_dmt_s < 0)
	if (G->vr_dmt_s < 0.0f)
	{
		// return;
		return;
	}
	// vr_dmt_n++;
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	// if(vr_dmt_s == 40 || vr_dmt_s == 50) // living bots (two for 9) and a human
	t1 = G->vr_dmt_s == 50.0f;
	if ((G->vr_dmt_s == 40.0f) || t1)
	{
		// vr_dmt_bot = vr_dmt_bot2 = vr_dmt_human = world;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot2 = G->world;
		G->vr_dmt_bot = G->world;
		// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!p)
				break;
			// if(p.ishuman && p.health > 0 && !vr_dmt_human) { vr_dmt_human = p; }
			t0 = E (p)->ishuman;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			t1 = QCPP_ENOT (G->vr_dmt_human);
			if (t0 && t1)
			{
				G->vr_dmt_human = Ent (p);
			}
			// if(!p.ishuman && (p.flags & FL_CLIENT) && p.health > 0)
			t0 = !E (p)->ishuman;
			if (QI (t0))
			{
				t1 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (p)->health > 0.0f;
			}
			if (t0 && t1)
			{
				// if(!vr_dmt_bot) { vr_dmt_bot = p; }
				if (!G->vr_dmt_bot)
				{
					G->vr_dmt_bot = Ent (p);
					// else if(!vr_dmt_bot2) { vr_dmt_bot2 = p; }
				}
				else if (!G->vr_dmt_bot2)
				{
					G->vr_dmt_bot2 = Ent (p);
				}
				// }
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		// float ok = vr_dmt_bot && vr_dmt_human && (ask == 10 || vr_dmt_bot2);
		t0 = G->vr_dmt_bot.bits () && G->vr_dmt_human.bits ();
		if (QI (t0))
		{
			t1 = (ask == 10.0f) || G->vr_dmt_bot2.bits ();
		}
		ok = t0 && t1;
		// if(!ok && vr_dmt_n < VR_DMT_GIVEUP)
		if ((!ok) && (G->vr_dmt_n < G->VR_DMT_GIVEUP_))
		{
			// return;
			return;
		}
		// vr_dmt_human.netname));
		bi::sprintf (qstr::living_bots_s_s_and_a,
		             E (G->vr_dmt_bot)->netname.bits (),
		             E (G->vr_dmt_bot2)->netname.bits (),
		             E (G->vr_dmt_human)->netname.bits ());
		qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
		// if(!ok)
		if (!QI (ok))
		{
			// cvar_set("vr_bot_parry_chance", ftos(vr_dmt_pchance));
			bi::cvar_set (qstr::vr_bot_parry_chance, Str (QI (bi::ftos (G->vr_dmt_pchance).bits ())));
			// VR_DMT_End();
			qc::VR_DMT_End ();
			// return;
			return;
		}
		// vr_dmt_human.health = 999;
		G->vr_dmt_human.set (&qfields::health, 999.0f);
		// if(ask == 9)
		if (ask == 9.0f)
		{
			// vr_dmt_bot.b_skill = 3;
			G->vr_dmt_bot.set (&qfields::b_skill, 3.0f);
			// VR_DMT_To(41, 0);
			qc::VR_DMT_To (41.0f, 0.0f);
			// return;
			return;
		}
		// VR_WeaponUtil_EntAddWeapon(vr_dmt_bot, WID_NAILGUN);
		qc::VR_WeaponUtil_EntAddWeapon (G->vr_dmt_bot, 6.0f);
		// vr_dm_test_who 1 exercises an off-hand shotgun animation with the same targeting and ammunition test.
		const bool shotgun = qbi::cvar_hget (G->cvarh_vr_dm_test_who) == 1.0f;
		qc::VR_WeaponUtil_EntAddWeapon (G->vr_dmt_bot, shotgun ? 4.0f : 7.0f);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(vr_dmt_bot, AID_NAILS, 200);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->vr_dmt_bot, G->VR_ATT_DAGGER_, 200.0f);
		qc::VRGiveEntWeapon (G->vr_dmt_bot, G->cVR_OffHand, shotgun ? 4.0f : 0.0f, 0.0f, 0.0f);
		// VRGiveEntWeapon(vr_dmt_bot, cVR_MainHand, WID_NAILGUN, 0, 0);
		qc::VRGiveEntWeapon (G->vr_dmt_bot, G->TRUE_, 6.0f, 0.0f, 0.0f);
		{
			const SelfScope scope {G->vr_dmt_bot};
			qc::W_SetCurrentAmmo (game::self ());
		}
		// makevectors(vr_dmt_human.angles_y * '0 1 0');
		bi::makevectors (E (G->vr_dmt_human)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		// vr_dmt_spot = vr_dmt_human.origin + v_forward * 120;
		G->vr_dmt_spot = E (G->vr_dmt_human)->origin + (G->v_forward * 120.0f);
		// VR_DMT_To(51, 0);
		qc::VR_DMT_To (51.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 41) // (9) held apart, then the swing
	if (G->vr_dmt_s == 41.0f)
	{
		// cvar_set("vr_bot_parry_chance", vr_dmt_case == 0 ? "100" : "0");
		if (G->vr_dmt_case == 0.0f)
		{
			ternary_77503 = qstr::n100.id ();
		}
		else
		{
			ternary_77503 = qstr::n0.id ();
		}
		bi::cvar_set (qstr::vr_bot_parry_chance, Str (ternary_77503));
		// if(vr_dmt_n == 1 && vr_dmt_case == 0 && !VR_DMT_PairFree()) // (case 1 at the same place)
		t1 = G->vr_dmt_case == 0.0f;
		if (((G->vr_dmt_n == 1.0f) && t1) && !qc::VR_DMT_PairFree ())
		{
			// vr_dmt_bot2.netname, vr_dmt_bot.netname));
			bi::sprintf (qstr::case_g_a_free_place_for,
			             G->vr_dmt_case,
			             E (G->vr_dmt_bot2)->netname.bits (),
			             E (G->vr_dmt_bot)->netname.bits ());
			qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		}
		// VR_DMT_HoldPair();
		qc::VR_DMT_HoldPair ();
		// if(vr_dmt_n < VR_DMT_HOLD)
		if (G->vr_dmt_n < G->VR_ARC_SETTLE_)
		{
			// return;
			return;
		}
		// vr_dmt_blows0 = vr_melee_blows;
		G->vr_dmt_blows0 = G->vr_melee_blows;
		// vr_dmt_parry0 = vr_parry_count;
		G->vr_dmt_parry0 = G->vr_parry_count;
		// vr_dmt_parries0 = vr_dmt_bot.vr_botparries;
		G->vr_dmt_parries0 = E (G->vr_dmt_bot)->vr_botparries;
		// vr_dmt_bot2.attack_finished = 0;
		G->vr_dmt_bot2.set (&qfields::attack_finished, 0.0f);
		// vr_dmt_bot2.vr_botswing = 0;
		G->vr_dmt_bot2.set (&qfields::vr_botswing, 0.0f);
		// entity os = self;
		// self = vr_dmt_bot2;
		{
			const SelfScope selfScope (G->vr_dmt_bot2);
			// W_Fire_Melee(cVR_MainHand, &vr_dmt_bot2.attack_finished);
			t0 = QF (QCPP_ADDRESS (G->vr_dmt_bot2, fld::attack_finished, 683172));
			qc::W_Fire_Melee (game::self (), G->TRUE_, QI (t0));
			// self = os;
		}
		// vr_dmt_swung = time;
		G->vr_dmt_swung = G->time;
		// VR_Test_Check(vr_dmt_bot2.vr_botswing == time, sprintf("case %g: %s's sword swing begun (a flat player's overhead swing)",
		t0 = E (G->vr_dmt_bot2)->vr_botswing == G->time;
		// vr_dmt_case, vr_dmt_bot2.netname));
		bi::sprintf (qstr::case_g_s_s_sword_swing, G->vr_dmt_case, E (G->vr_dmt_bot2)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_DMT_To(42, 0);
		qc::VR_DMT_To (42.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 42)
	if (G->vr_dmt_s == 42.0f)
	{
		// VR_DMT_HoldPair();
		qc::VR_DMT_HoldPair ();
		// if(time - vr_dmt_swung < BOT_SWING_LEN + 0.1)
		if ((G->time - G->vr_dmt_swung) < 0.900000036f)
		{
			// return;
			return;
		}
		// float landed = vr_melee_blows > vr_dmt_blows0 && vr_melee_blow_by == vr_dmt_bot2 && vr_melee_blow_on == vr_dmt_bot;
		t0 = (G->vr_melee_blows > G->vr_dmt_blows0) && (G->vr_melee_blow_by == G->vr_dmt_bot2);
		landed = t0 && (G->vr_melee_blow_on == G->vr_dmt_bot);
		// float parried = vr_parry_count > vr_dmt_parry0 && vr_parry_count_by == vr_dmt_bot2;
		parried = (G->vr_parry_count > G->vr_dmt_parry0) && (G->vr_parry_count_by == G->vr_dmt_bot2);
		// float raised = vr_dmt_bot.vr_botparries > vr_dmt_parries0;
		raised = E (G->vr_dmt_bot)->vr_botparries > G->vr_dmt_parries0;
		// string got = sprintf("guard raised %g, damage %g, parried %g", raised, landed ? vr_melee_blow_dmg : 0, parried);
		if (landed != 0.0f)
		{
			ternary_77509 = G->vr_melee_blow_dmg;
		}
		else
		{
			ternary_77509 = 0.0f;
		}
		got = bi::sprintf (qstr::guard_raised_g_damage_g_parried, raised, ternary_77509, parried).id ();
		// if(vr_dmt_case == 0)
		if (G->vr_dmt_case == 0.0f)
		{
			// VR_Test_Check(raised && parried && !landed, sprintf("skill 3, its parry chance 100: its guard up in time, the "
			t0 = (raised && parried) && (!landed);
			// "blow parried (%s)", got));
			bi::sprintf (qstr::skill_3_its_parry_chance_100, got);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// vr_dmt_case = 1;
			G->vr_dmt_case = 1.0f;
			// VR_DMT_To(41, 0);
			qc::VR_DMT_To (41.0f, 0.0f);
			// return;
			return;
		}
		// VR_Test_Check(!raised && landed && !parried, sprintf("its parry chance 0: no guard, the blow lands (%s)", got));
		t0 = ((!raised) && landed) && (!parried);
		bi::sprintf (qstr::its_parry_chance_0_no_guard, got);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// cvar_set("vr_bot_parry_chance", ftos(vr_dmt_pchance));
		bi::cvar_set (qstr::vr_bot_parry_chance, Str (QI (bi::ftos (G->vr_dmt_pchance).bits ())));
		// vr_dmt_human.health = 100;
		G->vr_dmt_human.set (&qfields::health, 100.0f);
		// VR_DMT_End();
		qc::VR_DMT_End ();
		// return;
		return;
	}
	// entity bot = vr_dmt_bot;
	bot = G->vr_dmt_bot.ofs ();
	// setorigin(bot, vr_dmt_spot);
	bi::setorigin (Ent (bot), G->vr_dmt_spot);
	// bot.velocity = '0 0 0';
	Ent (bot).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// bot.v_angle = bot.angles = vectoangles(vr_dmt_human.origin - vr_dmt_spot);
	Ent (bot).set (&qfields::angles, bi::vectoangles (E (G->vr_dmt_human)->origin - G->vr_dmt_spot));
	Ent (bot).set (&qfields::v_angle, QV (OFS_RETURN));
	// bot.fixangle = TRUE;
	Ent (bot).set (&qfields::fixangle, G->TRUE_);
	// bot.enemy = vr_dmt_human;
	Ent (bot).set (&qfields::enemy, G->vr_dmt_human);
	// vr_dmt_human.health = max(vr_dmt_human.health, 999);
	F (OFS_RETURN) = qbi::max_ (E (G->vr_dmt_human)->health, 999.0f);
	G->vr_dmt_human.set (&qfields::health, F (OFS_RETURN));
	// float mw = VRGetEntWeapon(bot, cVR_MainHand), ow = VRGetEntWeapon(bot, cVR_OffHand);
	t0 = E (bot)->weapon;
	mw = t0 + (E (bot)->weapon2 * 0.0f);
	t4 = E (bot)->weapon2;
	ow = (E (bot)->weapon * 0.0f) + t4;
	// float two = ow != WID_FIST && VR_AG_Pairs(mw, VRGetEntWeaponFlags(bot, cVR_MainHand), ow, VRGetEntWeaponFlags(bot, cVR_OffHand));
	t5 = QI (ow != 0.0f);
	if (t5)
	{
		t6 = E (bot)->weaponflags;
		t11 = t6 + (E (bot)->weaponflags2 * 0.0f);
		t10 = E (bot)->weaponflags2;
		F (OFS_RETURN) = qc::VR_AG_Pairs (mw, t11, ow, (E (bot)->weaponflags * 0.0f) + t10);
	}
	two = QF (t5) && F (OFS_RETURN);
	// if(vr_dmt_s == 51)
	if (G->vr_dmt_s == 51.0f)
	{
		// if(!two && vr_dmt_n < VR_DMT_GIVEUP)
		if ((!two) && (G->vr_dmt_n < G->VR_DMT_GIVEUP_))
		{
			// return;
			return;
		}
		// VR_Test_Check(two, sprintf("its off hand holds a second gun that pairs: %s and %s", WeaponIdToWeaponName(mw),
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (mw).id ();
		// WeaponIdToWeaponName(ow)));
		t5 = QI (F (OFS_RETURN));
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (ow).id ();
		bi::sprintf (qstr::its_off_hand_holds_a_second, t5, F (OFS_RETURN));
		qc::VR_Test_Check (two, Str (QI (F (OFS_RETURN))));
		// vr_dmt_t0 = time;
		G->vr_dmt_t0 = G->time;
		// VR_DMT_To(two ? 52 : 53, 0);
		if (two != 0.0f)
		{
			ternary_77514 = 52.0f;
		}
		else
		{
			ternary_77514 = 53.0f;
		}
		qc::VR_DMT_To (ternary_77514, 0.0f);
		// return;
		return;
	}
	// if(vr_dmt_s == 52) // its AI fights him: both guns fired
	if (G->vr_dmt_s == 52.0f)
	{
		// float both = bot.attack_finished > vr_dmt_t0 && bot.offhand_attack_finished > vr_dmt_t0;
		t5 = QI (E (bot)->attack_finished > G->vr_dmt_t0);
		if (t5)
		{
			t11 = E (bot)->offhand_attack_finished > G->vr_dmt_t0;
		}
		both = QF (t5) && t11;
		// if(!both && vr_dmt_n < VR_DMT_GIVEUP)
		if ((!both) && (G->vr_dmt_n < G->VR_DMT_GIVEUP_))
		{
			// return;
			return;
		}
		// "after both were held; %g frames)", bot.attack_finished - vr_dmt_t0, bot.offhand_attack_finished - vr_dmt_t0,
		// vr_dmt_n));
		bi::sprintf (qstr::its_ai_fires_both_guns_at,
		             E (bot)->attack_finished - G->vr_dmt_t0,
		             E (bot)->offhand_attack_finished - G->vr_dmt_t0,
		             G->vr_dmt_n);
		qc::VR_Test_Check (both, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(two, sprintf("still a pair in its hands (%s, %s)", WeaponIdToWeaponName(mw), WeaponIdToWeaponName(ow)));
		t5 = QI (qc::WeaponIdToWeaponName (mw).bits ());
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (ow).id ();
		bi::sprintf (qstr::still_a_pair_in_its_hands, t5, F (OFS_RETURN));
		qc::VR_Test_Check (two, Str (QI (F (OFS_RETURN))));
		// The shotgun variant watches the whole animation after this verdict.
		// Run the inventory check in the default dual-wield case only.
		if (two && qbi::cvar_hget (G->cvarh_vr_dm_test_who) != 1.f)
		{
			const Ent b (bot);
			const bool dropped = qc::VR_Player_Disarm (b, G->cVR_OffHand, G->world, 0.0f, {}, 0.0f, Str::engine ("test"));
			qc::VR_Test_Check (dropped && b->weapon == mw && b->weapon2 == 0.0f &&
			                       !qc::VR_WeaponUtil_EntHasWeapon (b, ow) && qc::VR_WeaponUtil_EntHasWeapon (b, mw),
			                   Str::engine ("only the disarmed off-hand gun leaves the bot's inventory"));
		}
	}
	// vr_dmt_human.health = 100;
	G->vr_dmt_human.set (&qfields::health, 100.0f);
	// VR_DMT_End();
	qc::VR_DMT_End ();
	// };
}

// vr_dmrules_test.qc:1281
void VR_DMT_Coop (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Coop);
	float ok, y, t0, t1;
	int p, m, ternary;
	glm::vec3 spot, at;
	// if(vr_dmt_on != ask)
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		// vr_dmt_on = ask;
		G->vr_dmt_on = ask;
		// vr_dmt_chance = cvar_hget(cvarh_vr_player_disarm_chance);
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		// vr_dmt_pve = cvar_hget(cvarh_vr_player_disarm);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		// vr_dmt_pvp = cvar_hget(cvarh_vr_player_disarm_pvp);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		// vr_dmt_dm = deathmatch;
		G->vr_dmt_dm = G->deathmatch;
		// VR_DMT_To(60, 0);
		qc::VR_DMT_To (60.0f, 0.0f);
	}
	// if(vr_dmt_s < 0)
	if (G->vr_dmt_s < 0.0f)
	{
		// return;
		return;
	}
	// vr_dmt_n++;
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	// if(vr_dmt_s == 60)
	if (G->vr_dmt_s == 60.0f)
	{
		// vr_dmt_bot = vr_dmt_human = vr_dmt_grunt = world;
		G->vr_dmt_grunt = G->world;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot = G->world;
		// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!p)
				break;
			// if(p.ishuman && p.health > 0 && !vr_dmt_human) { vr_dmt_human = p; }
			t0 = E (p)->ishuman;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			t1 = QCPP_ENOT (G->vr_dmt_human);
			if (t0 && t1)
			{
				G->vr_dmt_human = Ent (p);
			}
			// if(!p.ishuman && (p.flags & FL_CLIENT) && p.health > 0 && !vr_dmt_bot) { vr_dmt_bot = p; }
			t0 = !E (p)->ishuman;
			if (QI (t0))
			{
				t1 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (t0 && QCPP_ENOT (G->vr_dmt_bot))
			{
				G->vr_dmt_bot = Ent (p);
			}
			// }
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		// for(entity m = find(world, classname, "monster_army"); m && !vr_dmt_grunt; m = find(m, classname, "monster_army"))
		m = bi::find (G->world, fld::classname, qstr::monster_army).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!(QF (m) && QCPP_ENOT (G->vr_dmt_grunt)))
				break;
			// vr_dmt_grunt = m.health > 0 ? m : world;
			if (E (m)->health > 0.0f)
			{
				ternary = m;
			}
			else
			{
				ternary = G->world.ofs ();
			}
			G->vr_dmt_grunt = Ent (ternary);
			// }
			m = bi::find (Ent (m), fld::classname, qstr::monster_army).ofs ();
		}
		// float ok = coop && !deathmatch && vr_dmt_bot && vr_dmt_human && vr_dmt_grunt;
		ok = (((G->coop && (!G->deathmatch)) && G->vr_dmt_bot.bits ()) && G->vr_dmt_human.bits ()) &&
		     G->vr_dmt_grunt.bits ();
		// if(!ok && vr_dmt_n < VR_DMT_GIVEUP)
		if ((!ok) && (G->vr_dmt_n < G->VR_DMT_GIVEUP_))
		{
			// return;
			return;
		}
		// vr_dmt_bot.netname, vr_dmt_human.netname));
		bi::sprintf (qstr::a_coop_game_g_with_a,
		             G->coop,
		             E (G->vr_dmt_bot)->netname.bits (),
		             E (G->vr_dmt_human)->netname.bits ());
		qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
		// if(!ok)
		if (!QI (ok))
		{
			// VR_DMT_End();
			qc::VR_DMT_End ();
			// return;
			return;
		}
		// VR_WeaponUtil_EntAddWeapon(vr_dmt_bot, WID_SUPER_NAILGUN);
		qc::VR_WeaponUtil_EntAddWeapon (G->vr_dmt_bot, 7.0f);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(vr_dmt_bot, AID_NAILS, 150);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->vr_dmt_bot, G->VR_ATT_DAGGER_, 150.0f);
		// vector spot = '0 0 0';
		spot = glm::vec3 (0.0f, 0.0f, 0.0f);
		// for(float y = 0; y < 360 && spot == '0 0 0'; y += 45)
		y = 0.0f;
		for (;;)
		{
			frame.loop ();
			t1 = qveq (spot, glm::vec3 (0.0f, 0.0f, 0.0f));
			if (!((y < 360.0f) && t1))
				break;
			// makevectors((vr_dmt_bot.angles_y + y) * '0 1 0');
			bi::makevectors ((E (G->vr_dmt_bot)->angles.y + y) * glm::vec3 (0.0f, 1.0f, 0.0f));
			// vector at = vr_dmt_bot.origin + v_forward * 120;
			at = E (G->vr_dmt_bot)->origin + (G->v_forward * 120.0f);
			// traceline(vr_dmt_bot.origin, at + v_forward * 24, TRUE, vr_dmt_bot);
			bi::traceline (E (G->vr_dmt_bot)->origin, at + (G->v_forward * 24.0f), G->TRUE_, G->vr_dmt_bot);
			// if(trace_fraction == 1 && pointcontents(at) == CONTENT_EMPTY)
			t0 = G->trace_fraction == 1.0f;
			if (QI (t0))
			{
				t1 = bi::pointcontents (at) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
			}
			if (t0 && t1)
			{
				// spot = at;
				spot = at;
			}
			// }
			y = y + 45.0f;
		}
		// VR_Test_Check(spot != '0 0 0', "a place clear of walls 120 units from the bot");
		qc::VR_Test_Check (float (qvne (spot, glm::vec3 (0.0f, 0.0f, 0.0f))), qstr::a_place_clear_of_walls_120);
		// if(spot == '0 0 0')
		if (qveq (spot, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// VR_DMT_End();
			qc::VR_DMT_End ();
			// return;
			return;
		}
		// setorigin(vr_dmt_grunt, spot);
		bi::setorigin (G->vr_dmt_grunt, spot);
		// vr_dmt_grunt.enemy = vr_dmt_bot;
		G->vr_dmt_grunt.set (&qfields::enemy, G->vr_dmt_bot);
		// vr_dmt_bad = 0;
		G->vr_dmt_bad = 0.0f;
		// VR_DMT_To(61, 0);
		qc::VR_DMT_To (61.0f, 0.0f);
		// return;
		return;
	}
	// vr_dmt_bot.health = max(vr_dmt_bot.health, 100);
	F (OFS_RETURN) = qbi::max_ (E (G->vr_dmt_bot)->health, 100.0f);
	G->vr_dmt_bot.set (&qfields::health, F (OFS_RETURN));
	// vr_dmt_human.health = max(vr_dmt_human.health, 100);
	F (OFS_RETURN) = qbi::max_ (E (G->vr_dmt_human)->health, 100.0f);
	G->vr_dmt_human.set (&qfields::health, F (OFS_RETURN));
	// if(vr_dmt_bot.enemy.flags & FL_CLIENT)
	if ((float)((int)E (E (G->vr_dmt_bot)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// vr_dmt_bad++;
		G->vr_dmt_bad = G->vr_dmt_bad + 1.0f;
	}
	// if(vr_dmt_grunt.health > 0 && vr_dmt_n < VR_DMT_GIVEUP * 4)
	if ((E (G->vr_dmt_grunt)->health > 0.0f) && (G->vr_dmt_n < 864.0f))
	{
		// return;
		return;
	}
	// VR_Test_Check(vr_dmt_grunt.health <= 0, sprintf("the bot kills the grunt (its health %g, %g frames)",
	t0 = E (G->vr_dmt_grunt)->health <= 0.0f;
	// vr_dmt_grunt.health, vr_dmt_n));
	bi::sprintf (qstr::the_bot_kills_the_grunt_its, E (G->vr_dmt_grunt)->health, G->vr_dmt_n);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_dmt_bad == 0, sprintf("the bot never took a player for its enemy (%g frames did)", vr_dmt_bad));
	t0 = G->vr_dmt_bad == 0.0f;
	bi::sprintf (qstr::the_bot_never_took_a_player, G->vr_dmt_bad);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Print(sprintf("dmtest: the bot %s's items %g\n", vr_dmt_bot.netname, vr_dmt_bot.items));
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::dmtest_the_bot_s_s_items, E (G->vr_dmt_bot)->netname.bits (), E (G->vr_dmt_bot)->items).bits ())));
	// VR_DMT_End();
	qc::VR_DMT_End ();
	// };
}

// vr_dmrules_test.qc:1368
void VR_DMT_Rewind (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Rewind);
	float t1 = F (87609); // (read before written on a path: the VM's slot)
	float b0, n0, b1, n1, b2, n2, t0;
	int p;
	glm::vec3 eye;
	// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
	qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
	// vr_dmt_on = ask;
	G->vr_dmt_on = ask;
	// vr_dmt_chance = cvar_hget(cvarh_vr_player_disarm_chance);
	G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
	// vr_dmt_pve = cvar_hget(cvarh_vr_player_disarm);
	G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
	// vr_dmt_pvp = cvar_hget(cvarh_vr_player_disarm_pvp);
	G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
	// vr_dmt_dm = deathmatch;
	G->vr_dmt_dm = G->deathmatch;
	// vr_dmt_bot = vr_dmt_human = world;
	G->vr_dmt_human = G->world;
	G->vr_dmt_bot = G->world;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p.ishuman && p.health > 0 && !vr_dmt_human && lagcompbegin(p)) // (a remote one: the scope opens for him)
		t0 = E (p)->ishuman;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (p)->health > 0.0f;
		}
		t0 = t0 && t1;
		t1 = QCPP_ENOT (G->vr_dmt_human);
		t0 = t0 && t1;
		if (QI (t0))
		{
			bi::lagcompbegin (Ent (p));
		}
		if (t0 && F (OFS_RETURN))
		{
			// lagcompend();
			bi::lagcompend ();
			// vr_dmt_human = p;
			G->vr_dmt_human = Ent (p);
		}
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// VR_Test_Check(vr_dmt_human != world, "a remote human the lag compensation rewinds for");
	qc::VR_Test_Check (float (G->vr_dmt_human != G->world), qstr::a_remote_human_the_lag_compensation);
	// if(vr_dmt_human)
	if (G->vr_dmt_human)
	{
		// entity os = self;
		// self = vr_dmt_human;
		{
			const SelfScope selfScope (G->vr_dmt_human);
			// vector eye = self.origin + self.view_ofs;
			eye = E (G->self)->origin + E (G->self)->view_ofs;
			// float b0 = lagcompcount(0), n0 = lagcompcount(1);
			b0 = bi::lagcompcount (0.0f);
			n0 = bi::lagcompcount (1.0f);
			// FireBulletsImpl(14, '0 0 1', '0.1 0.1 0', eye, 256, FALSE);
			qc::FireBulletsImpl (14.0f,
			                     glm::vec3 (0.0f, 0.0f, 1.0f),
			                     glm::vec3 (0.100000001f, 0.100000001f, 0.0f),
			                     eye,
			                     256.0f,
			                     G->cVR_OffHand);
			// float b1 = lagcompcount(0), n1 = lagcompcount(1);
			b1 = bi::lagcompcount (0.0f);
			n1 = bi::lagcompcount (1.0f);
			// LightningDamage(eye, eye + '0 0 256', self, 0);
			qc::LightningDamage (eye, eye + glm::vec3 (0.0f, 0.0f, 256.0f), G->self, 0.0f);
			// float b2 = lagcompcount(0), n2 = lagcompcount(1);
			b2 = bi::lagcompcount (0.0f);
			n2 = bi::lagcompcount (1.0f);
			// self = os;
		}
		// VR_Test_Check(b1 - b0 == 1 && n1 - n0 >= 14, sprintf(
		t0 = (b1 - b0) == 1.0f && (n1 - n0) >= 14.0f;
		// "his 14-pellet blast: one rewind (%g), its pellets inside it (%g)", b1 - b0, n1 - n0));
		t1 = b1 - b0;
		bi::sprintf (qstr::his_14_pellet_blast_one_rewind, t1, n1 - n0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(b2 - b1 == 1 && n2 - n1 >= 3, sprintf(
		t0 = (b2 - b1) == 1.0f && (n2 - n1) >= 3.0f;
		// "his bolt: one rewind (%g), its three lines inside it (%g)", b2 - b1, n2 - n1));
		bi::sprintf (qstr::his_bolt_one_rewind_g_its, b2 - b1, n2 - n1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	// VR_DMT_End();
	qc::VR_DMT_End ();
	// };
}

// vr_dmrules_test.qc:1405
void VR_DMRulesTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMRulesTest_Frame);
	float ask;
	// float ask = cvar_hget(cvarh_vr_dm_test);
	ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	// if(ask == 1) { VR_DMT_Run(ask); }
	if (ask == 1.0f)
	{
		qc::VR_DMT_Run (ask);
	}
	// if(ask == 2 || ask == 3) { VR_DMT_Parry(ask); }
	if ((ask == 2.0f) || (ask == 3.0f))
	{
		qc::VR_DMT_Parry (ask);
	}
	// if(ask >= 4 && ask <= 6) { VR_DMT_Hands(ask); }
	if ((ask >= 4.0f) && (ask <= 6.0f))
	{
		qc::VR_DMT_Hands (ask);
	}
	// if(ask == 7 || ask == 8) { VR_DMT_Loose(ask); }
	if ((ask == 7.0f) || (ask == 8.0f))
	{
		qc::VR_DMT_Loose (ask);
	}
	// if(ask == 9 || ask == 10) { VR_DMT_Bots(ask); }
	if ((ask == 9.0f) || (ask == 10.0f))
	{
		qc::VR_DMT_Bots (ask);
	}
	// if(ask == 11) { VR_DMT_Coop(ask); }
	if (ask == 11.0f)
	{
		qc::VR_DMT_Coop (ask);
	}
	// if(ask == 12) { VR_DMT_Rewind(ask); }
	if (ask == 12.0f)
	{
		qc::VR_DMT_Rewind (ask);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_dmt_gibs ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_dmt_gibs (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_dmt_wpns ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_dmt_wpns (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_dmt_gibs ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_dmt_gibs (F (OFS_PARM0));
}
void ArrayGet_vr_dmt_wpns ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_dmt_wpns (F (OFS_PARM0));
}
void VR_DMT_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_To (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_DMT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_End ();
	QCPP_DONEG ();
}
void VR_DMT_Touch ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_Touch (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_DMT_ShotAcross ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DMT_ShotAcross (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_DMT_Arm ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_Arm (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_DMT_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_Run (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_DMT_Rel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_DMT_Rel (QV (OFS_PARM0)).id ();
}
void VR_DMT_HoldBot ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_HoldBot ();
	QCPP_DONEG ();
}
void VR_DMT_HoldOffHands ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_HoldOffHands ();
	QCPP_DONEG ();
}
void VR_DMT_HoldGuards ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_HoldGuards ();
	QCPP_DONEG ();
}
void VR_DMT_ArmWith ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_ArmWith (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_DMT_ArmCrowbar ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_ArmCrowbar (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_DMT_Parry ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_Parry (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_DMT_HandsHold ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_HandsHold ();
	QCPP_DONEG ();
}
void VR_DMT_Hands ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_Hands (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_DMT_LayLoose ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_LayLoose ();
	QCPP_DONEG ();
}
void VR_DMT_GibsLeft ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DMT_GibsLeft (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_DMT_WeaponsLeft ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DMT_WeaponsLeft (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_DMT_Loose ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_Loose (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_DMT_PairFree ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DMT_PairFree ();
}
void VR_DMT_HoldPair ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_HoldPair ();
	QCPP_DONEG ();
}
void VR_DMT_Bots ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_Bots (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_DMT_Coop ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_Coop (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_DMT_Rewind ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMT_Rewind (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_DMRulesTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMRulesTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
