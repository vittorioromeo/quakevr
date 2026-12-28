// vr_dmrules_test.cpp -- the game code of QuakeC's vr_dmrules_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int takedamage = 59;
constexpr int classname = 28;
constexpr int attack_finished = 475;
constexpr int health = 48;
constexpr int angles_y = 20;
} // namespace fld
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
constexpr int SUB_regen = 792;
constexpr int VR_PickupObj_Regen = 820;
constexpr int weapon_touch = 835;
constexpr int BackpackTouch = 875;
constexpr int SUB_Remove = 881;
constexpr int wpnthrow_handtouch = 3022;
constexpr int itemTouch = 8334;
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


// vr_dmrules_test.qc:42
void VR_DMT_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_To);
	G->vr_dmt_s = s;
	G->vr_dmt_n = 0.0f;
	G->vr_dmt_wait = frames;
}

// vr_dmrules_test.qc:54
void VR_DMT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_End);
	float t0 = G->vr_dmt_dual_set != 0.0f;
	if (QI (t0))
	{
		bi::cvar_set (qstr::vr_bot_dual_wield, Str (QI (bi::ftos (G->vr_dmt_dual).bits ())));
		G->vr_dmt_dual_set = 0.0f;
	}
	bi::cvar_set (qstr::vr_player_disarm_chance, Str (QI (bi::ftos (G->vr_dmt_chance).bits ())));
	bi::cvar_set (qstr::vr_player_disarm, Str (QI (bi::ftos (G->vr_dmt_pve).bits ())));
	bi::cvar_set (qstr::vr_player_disarm_pvp, Str (QI (bi::ftos (G->vr_dmt_pvp).bits ())));
	G->deathmatch = G->vr_dmt_dm;
	G->vr_dml_test_off = 0.0f;
	if (G->vr_dmt_human)
	{
		t0 = E (G->vr_dmt_human)->takedamage == qk::DAMAGE_NO;
	}
	t0 = G->vr_dmt_human.bits () && t0;
	if (QI (t0))
	{
		t0 = QF (QCPP_ADDRESS (G->vr_dmt_human, fld::takedamage, 680592));
		QCPP_STOREP (QI (t0), QI (qk::DAMAGE_AIM));
	}
	if (G->vr_dmt_bot)
	{
		t0 = E (G->vr_dmt_bot)->takedamage == qk::DAMAGE_NO;
	}
	if (G->vr_dmt_bot.bits () && t0)
	{
		G->vr_dmt_bot.set (&qfields::takedamage, qk::DAMAGE_AIM);
	}
	if (G->vr_dmt_foe)
	{
		bi::remove (G->vr_dmt_foe);
		G->vr_dmt_foe = G->world;
	}
	qc::VR_Test_Verdict ();
	bi::cvar_set (qstr::vr_dm_test, qstr::n0);
	G->vr_dmt_on = 0.0f;
	G->vr_dmt_s = -1.0f;
}

// vr_dmrules_test.qc:86
void VR_DMT_Touch (Ent toucher)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Touch);
	int ternary, ternary_77503;
	int os = G->self.ofs ();
	int oo = G->other.ofs ();
	G->self = G->vr_dmt_item;
	G->other = toucher;
	G->vr_wpn_dropped = G->world;
	toucher.set (&qfields::touchinghand, qk::cVR_FakeHand);
	G->vr_dmt_item.set (&qfields::handtouch_hand, qk::cVR_FakeHand);
	G->vr_dmt_item.set (&qfields::handtouch_ent, toucher);
	if (E (G->vr_dmt_item)->handtouch == game::Fn (fnum::itemTouch))
	{
		ternary = qstr::itemtouch.id ();
	}
	else
	{
		ternary = qstr::other.id ();
	}
	if (E (G->vr_dmt_item)->th_die == game::Fn (fnum::weapon_touch))
	{
		ternary_77503 = qstr::weapon_touch.id ();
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
	QCALLD (E (G->vr_dmt_item)->handtouch);
	G->vr_dmt_drop = G->vr_wpn_dropped;
	G->self = Ent (os);
	G->other = Ent (oo);
}

// vr_dmrules_test.qc:106
float VR_DMT_ShotAcross (Ent from, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_ShotAcross);
	if (!QI (qc::VR_Parry_WeaponLine (pl, qk::cVR_MainHand)))
	{
		return 0.0f;
	}
	glm::vec3 mid = (G->vr_parry_butt + G->vr_parry_end) * 0.5f;
	bi::makevectors (E (pl)->v_angle);
	glm::vec3 a = mid + (G->v_right * 48.0f);
	glm::vec3 b = mid - (G->v_right * 48.0f);
	G->trace_fraction = 1.0f;
	G->trace_ent = G->world;
	qc::VR_PD_Shot (from, a, b, b - a, 100.0f, qk::QVR_AGS_PELLET);
	return 1.0f;
}

// vr_dmrules_test.qc:122
void VR_DMT_Arm (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Arm);
	// if(!VRIsHandWeaponless(pl, cVR_MainHand))
	if (!((E (pl)->weapon + (E (pl)->weapon2 * 0.0f)) == 0.0f))
	{
		return;
	}
	const SelfScope selfScope (pl);
	qc::VR_WeaponUtil_EntAddWeapon (pl, WID_SHOTGUN);
	qc::VRGiveEntWeapon (pl, qk::cVR_MainHand, WID_SHOTGUN, 0.0f, 5.0f);
}

// vr_dmrules_test.qc:135
void VR_DMT_Run (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Run);
	float t1 = F (77540); // (read before written on a path: the VM's slot)
	float t2 = F (77541); // (read before written on a path: the VM's slot)
	float t0, t9, t15;
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		G->vr_dmt_on = ask;
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		G->vr_dmt_dm = G->deathmatch;
		qc::VR_DMT_To (10.0f, 0.0f);
	}
	// the human, a living bot (one just added or respawning: waited for) and a weapon pickup
	if (G->vr_dmt_s == 10.0f)
	{
		G->vr_dmt_n = G->vr_dmt_n + 1.0f;
		G->vr_dmt_item = G->world;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot = G->world;
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && p)
		{
			if (E (p)->ishuman && QCPP_ENOT (G->vr_dmt_human))
			{
				G->vr_dmt_human = Ent (p);
			}
			t0 = (!E (p)->ishuman && (float)((int)E (p)->flags & (int)qk::FL_CLIENT)) && E (p)->health > 0.0f;
			t1 = QCPP_ENOT (G->vr_dmt_bot);
			if (t0 && t1)
			{
				G->vr_dmt_bot = Ent (p);
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && QF (e) && QCPP_ENOT (G->vr_dmt_item))
		{
			t0 = QCPP_SEQ (bi::substring (E (e)->classname, 0.0f, 7.0f).id (), qstr::weapon);
			if (QI (t0))
			{
				t1 = QCPP_SNE (E (e)->model, G->string_null);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (e)->solid != qk::SOLID_NOT;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (e)->th_die == game::Fn (fnum::weapon_touch);
			}
			if (t0 && t1)
			{
				G->vr_dmt_item = Ent (e);
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		if ((QCPP_ENOT (G->vr_dmt_bot) || !qc::VR_Parry_WeaponLine (G->vr_dmt_bot, qk::cVR_MainHand)) &&
		    (G->vr_dmt_n < qk::VR_DMT_GIVEUP))
		{
			// (a bot with a weapon in hand)
			return;
		}
		t0 = (((G->deathmatch != 0.0f) && G->vr_dmt_human.bits ()) && G->vr_dmt_bot.bits ()) && G->vr_dmt_item.bits ();
		bi::sprintf (qstr::a_deathmatch_g_with_a_human,
		             G->deathmatch,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits (),
		             E (G->vr_dmt_item)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->deathmatch == 0.0f) || QCPP_ENOT (G->vr_dmt_human) || QCPP_ENOT (G->vr_dmt_bot);
		t1 = QCPP_ENOT (G->vr_dmt_item);
		if (t0 || t1)
		{
			qc::VR_DMT_End ();
			return;
		}
		G->vr_dmt_human.set (&qfields::takedamage, qk::DAMAGE_NO);
		G->vr_dmt_bot.set (&qfields::takedamage, qk::DAMAGE_NO);
		G->vr_dmt_wid = E (G->vr_dmt_item)->weapon;
		G->vr_dmt_solid = E (G->vr_dmt_item)->solid;
		// (certain)
		bi::cvar_set (qstr::vr_player_disarm_chance, qstr::n100);
		qc::VR_DMT_To (0.0f, 0.0f);
	}
	if (G->vr_dmt_s < 0.0f)
	{
		return;
	}
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	if (G->vr_dmt_wait > 0.0f)
	{
		G->vr_dmt_wait = G->vr_dmt_wait + -1.0f;
		return;
	}
	int bot = G->vr_dmt_bot.ofs ();
	int it = G->vr_dmt_item.ofs ();
	// deathmatch 1: taken, gone, its respawn set
	if (G->vr_dmt_s == 0.0f)
	{
		G->deathmatch = 1.0f;
		qc::VR_DMT_Touch (Ent (bot));
		F (OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon (Ent (bot), G->vr_dmt_wid);
		t0 = F (OFS_RETURN);
		bi::sprintf (qstr::dm_1_the_bot_touching_s, E (it)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = QCPP_SEQ (E (it)->model, G->string_null);
		if (QI (t0))
		{
			t1 = E (it)->solid == qk::SOLID_NOT;
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::dm_1_the_pickup_is_gone);
		t0 = E (it)->think2 == game::Fn (fnum::SUB_regen);
		if (!QI (t0))
		{
			t1 = E (it)->think2 == game::Fn (fnum::VR_PickupObj_Regen);
		}
		t0 = t0 || t1;
		if (QI (t0))
		{
			t2 = G->time + E (it)->wait;
			t1 = qbi::fabs (E (it)->nextthink2 - t2) < 0.100000001f;
		}
		t0 = (t0 && t1) && E (it)->wait == 30.0f;
		t1 = E (it)->nextthink2 - G->time;
		bi::sprintf (qstr::dm_1_it_comes_back_in, E (it)->wait, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->vr_dmt_drop == G->world;
		if (!QI (t0))
		{
			t1 = QCPP_SEQ (E (G->vr_dmt_drop)->classname, qstr::thrown_weapon);
			if (QI (t1))
			{
				F (OFS_RETURN) = qc::GetThrownWeaponTimeout (G->vr_dmt_drop);
				t2 = qbi::fabs (F (OFS_RETURN) - (G->time + qk::VR_WPN_DM_LIFETIME)) < 0.100000001f;
			}
			t1 = t1 && t2;
		}
		t0 = t0 || t1;
		bi::sprintf (qstr::dm_1_the_weapon_the_bot, E (G->vr_dmt_drop)->classname.bits (), qk::VR_WPN_DM_LIFETIME);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// (its wait pulled forward)
		Ent (it).set (&qfields::nextthink2, G->time + 0.0500000007f);
		if (G->vr_dmt_drop)
		{
			qc::SetThrownWeaponTimeout (G->vr_dmt_drop, G->time);
		}
		qc::VR_DMT_To (1.0f, 0.0f);
		return;
	}
	// its respawn: as it was
	if (G->vr_dmt_s == 1.0f)
	{
		// (a freed edict: no model)
		if (QCPP_SEQ (E (it)->model, G->string_null) || (G->vr_dmt_drop.bits () && E (G->vr_dmt_drop)->modelindex))
		{
			if (G->vr_dmt_n > qk::VR_DMT_GIVEUP)
			{
				bi::sprintf (qstr::timed_out_the_pickup_back_s, E (it)->model.bits (), E (G->vr_dmt_drop)->classname.bits ());
				qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
				qc::VR_DMT_End ();
			}
			return;
		}
		t0 = QCPP_SEQ (E (it)->model, QI (E (it)->mdl.bits ())) && (E (it)->solid == G->vr_dmt_solid);
		bi::sprintf (qstr::dm_1_the_pickup_back_as, E (it)->model.bits (), E (it)->solid, G->vr_dmt_solid, G->vr_dmt_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (1.0f, qstr::dm_1_the_dropped_weapon_removed);
		qc::VR_DMT_To (2.0f, 2.0f);
		return;
	}
	// deathmatch 2: weapons stay
	if (G->vr_dmt_s == 2.0f)
	{
		G->deathmatch = 2.0f;
		qc::VR_WeaponUtil_EntDelWeapon (Ent (bot), G->vr_dmt_wid);
		float aid = qc::WeaponIdToAmmoId (G->vr_dmt_wid, 0.0f);
		qc::VR_DMT_Touch (Ent (bot));
		float ammo = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (bot), aid);
		t0 = qc::VR_WeaponUtil_EntHasWeapon (Ent (bot), G->vr_dmt_wid);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SNE (E (it)->model, G->string_null);
		}
		qc::VR_Test_Check (float (t0 && t1 && (E (it)->solid == G->vr_dmt_solid)), qstr::dm_2_the_bot_without_it);
		qc::VR_DMT_Touch (Ent (bot));
		t0 = (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (bot), aid) == ammo) && QCPP_SNE (E (it)->model, G->string_null);
		F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (bot), aid);
		bi::sprintf (qstr::dm_2_having_it_not_taken, ammo, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->deathmatch = G->vr_dmt_dm;
		qc::VR_DMT_To (3.0f, 2.0f);
		return;
	}
	// PvP: the human's shot across the bot's weapon
	if (G->vr_dmt_s == 3.0f)
	{
		qc::VR_DMT_Arm (Ent (bot));
		G->vr_dmt_dis0 = G->vr_pd_disarms;
		G->vr_dmt_snd0 = G->vr_pd_sounds;
		G->vr_dmt_hits0 = G->vr_pd_hits;
		// Test a single copy. VR_DMT_Arm can put a shotgun in the main hand when one is already in the off hand.
		if (E (bot)->weapon2 == E (bot)->weapon)
			qc::VRSetHandEmpty (Ent (bot), 0.0f);
		G->vr_dmt_wid = E (bot)->weapon;
		float across = qc::VR_DMT_ShotAcross (G->vr_dmt_human, Ent (bot));
		t0 = across && (G->vr_pd_hits > G->vr_dmt_hits0);
		// WeaponIdToWeaponName(VRGetEntWeapon(bot, cVR_MainHand)), vr_pd_hits - vr_dmt_hits0));
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (bot)->weapon + (E (bot)->weapon2 * 0.0f)).id ();
		bi::sprintf (qstr::pvp_the_human_s_shot_across, F (OFS_RETURN), G->vr_pd_hits - G->vr_dmt_hits0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_DMT_To (4.0f, 0.0f);
		return;
	}
	if (G->vr_dmt_s == 4.0f)
	{
		if (G->vr_pd_disarms == G->vr_dmt_dis0)
		{
			if (G->vr_dmt_n > qk::VR_DMT_GIVEUP)
			{
				qc::VR_Test_Check (0.0f, qstr::timed_out_the_bot_s_weapon);
				qc::VR_DMT_End ();
			}
			return;
		}
		bi::sprintf (qstr::pvp_the_bot_s_weapon_knocked, G->vr_dmt_n);
		qc::VR_Test_Check (1.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (G->vr_pd_sounds > G->vr_dmt_snd0), qstr::pvp_the_disarm_sounds_the_clang);
		const float lost = G->vr_dmt_wid;
		const bool gone = E (bot)->weapon != lost && E (bot)->weapon2 != lost &&
		                  !qc::VR_WeaponUtil_EntHasWeapon (Ent (bot), lost);
		qc::VR_Test_Check (gone, Str::engine ("the bot cannot select the knocked-out weapon again"));
		qc::VR_DMT_To (5.0f, 2.0f);
		return;
	}
	// PvP off, then PvE (a non-player's shot): off by default, then on
	if (G->vr_dmt_s == 5.0f)
	{
		qc::VR_DMT_Arm (Ent (bot));
		bi::cvar_set (qstr::vr_player_disarm_pvp, qstr::n0);
		G->vr_dmt_hits0 = G->vr_pd_hits;
		qc::VR_DMT_ShotAcross (G->vr_dmt_human, Ent (bot));
		qc::VR_Test_Check (float (G->vr_pd_hits == G->vr_dmt_hits0), qstr::pvp_off_the_human_s_shot);
		bi::cvar_set (qstr::vr_player_disarm_pvp, Str (QI (bi::ftos (G->vr_dmt_pvp).bits ())));
		if (!G->vr_dmt_foe)
		{
			G->vr_dmt_foe = Ent (bi::spawn ().ofs ());
			G->vr_dmt_foe.set (&qfields::classname, qstr::vr_dmt_foe);
		}
		bi::cvar_set (qstr::vr_player_disarm, qstr::n0);
		qc::VR_DMT_ShotAcross (G->vr_dmt_foe, Ent (bot));
		qc::VR_Test_Check (float (G->vr_pd_hits == G->vr_dmt_hits0), qstr::pve_off_the_default_a_monster);
		bi::cvar_set (qstr::vr_player_disarm, qstr::n1);
		qc::VR_DMT_ShotAcross (G->vr_dmt_foe, Ent (bot));
		qc::VR_Test_Check (float (G->vr_pd_hits > G->vr_dmt_hits0), qstr::pve_on_a_monster_s_shot);
		bi::cvar_set (qstr::vr_player_disarm, Str (QI (bi::ftos (G->vr_dmt_pve).bits ())));
		qc::VR_DMT_To (6.0f, 2.0f);
		return;
	}
	// the bot's shot across the human's weapon
	if (G->vr_dmt_s == 6.0f)
	{
		qc::VR_DMT_Arm (G->vr_dmt_human);
		G->vr_dmt_dis0 = G->vr_pd_disarms;
		G->vr_dmt_hits0 = G->vr_pd_hits;
		float acrossHim = qc::VR_DMT_ShotAcross (Ent (bot), G->vr_dmt_human);
		t0 = acrossHim && (G->vr_pd_hits > G->vr_dmt_hits0);
		// WeaponIdToWeaponName(VRGetEntWeapon(vr_dmt_human, cVR_MainHand))));
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (G->vr_dmt_human)->weapon + (E (G->vr_dmt_human)->weapon2 * 0.0f)).id ();
		bi::sprintf (qstr::pvp_the_bot_s_shot_across, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_DMT_To (7.0f, 0.0f);
		return;
	}
	if (G->vr_dmt_s == 7.0f)
	{
		// if(vr_pd_disarms == vr_dmt_dis0 || !VRIsHandWeaponless(vr_dmt_human, cVR_MainHand))
		if ((G->vr_pd_disarms == G->vr_dmt_dis0) ||
		    !((E (G->vr_dmt_human)->weapon + (E (G->vr_dmt_human)->weapon2 * 0.0f)) == 0.0f))
		{
			if (G->vr_dmt_n > qk::VR_DMT_GIVEUP)
			{
				qc::VR_Test_Check (0.0f, qstr::timed_out_the_human_s_weapon);
				qc::VR_DMT_End ();
			}
			return;
		}
		t9 = ((E (G->vr_dmt_human)->weapon + (E (G->vr_dmt_human)->weapon2 * 0.0f)) == 0.0f) ||
		     (G->vr_pd_last_hand == qk::cVR_MainHand);
		bi::sprintf (qstr::pvp_the_human_s_weapon_knocked, G->vr_dmt_n);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		bi::makevectors (E (G->vr_dmt_human)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		G->vr_dmt_spot = E (G->vr_dmt_human)->origin + (G->v_forward * 40.0f);
		qc::VR_DMT_To (8.0f, 0.0f);
		return;
	}
	// the bot held in front of the human, facing him, its gun in hand (the lag compensation's past
	if (G->vr_dmt_s == 8.0f)
	{
		qc::VR_DMT_Arm (Ent (bot));
		bi::setorigin (Ent (bot), G->vr_dmt_spot);
		Ent (bot).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (bot).set (&qfields::angles, bi::vectoangles (E (G->vr_dmt_human)->origin - G->vr_dmt_spot));
		Ent (bot).set (&qfields::v_angle, QV (OFS_RETURN));
		Ent (bot).set (&qfields::fixangle, 1.0f);
		if (G->vr_dmt_n < qk::VR_DMT_HOLD)
		{
			return;
		}
		qc::VR_DMT_To (9.0f, 0.0f);
		return;
	}
	// its hands apart; the human's empty hand closed on its gun: a running bot's is too fast to take
	if (G->vr_dmt_s == 9.0f)
	{
		bi::makevectors (E (bot)->v_angle);
		glm::vec3 side = E (bot)->handpos - E (bot)->offhandpos;
		t9 = (qbi::vlen (side) > 10.0f) && (qdot (side, G->v_right) > 0.0f);
		F (OFS_RETURN) = qbi::vlen (side);
		bi::sprintf (qstr::the_bot_s_hands_apart_the, F (OFS_RETURN), qdot (side, G->v_right));
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (qc::VRIsHandEmpty (G->vr_dmt_human, qk::cVR_MainHand) &&
		                          !((E (bot)->weapon + (E (bot)->weapon2 * 0.0f)) == 0.0f)),
		                   qstr::the_human_s_main_hand_empty);
		int os = G->self.ofs ();
		int him = G->vr_dmt_human.ofs ();
		float lc = bi::lagcompbegin (Ent (him));
		G->self = Ent (bot);
		float onLine = qc::VR_Parry_WeaponLine (Ent (bot), qk::cVR_MainHand);
		G->self = Ent (os);
		glm::vec3 mid = (G->vr_parry_butt + G->vr_parry_end) * 0.5f;
		glm::vec3 chest = E (bot)->origin + (E (bot)->view_ofs * 0.600000024f);
		if (lc != 0.0f)
		{
			bi::lagcompend ();
		}
		glm::vec3 wasPos = E (him)->handpos;
		glm::vec3 wasVel = E (him)->handvel;
		float takes = G->vr_pdg_takes;
		Ent (him).set (&qfields::handpos, mid);
		Ent (bot).set (&qfields::velocity, G->v_forward * 320.0f);
		if (onLine != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_PDG_Try (Ent (him), qk::cVR_MainHand);
		}
		float fast = onLine && F (OFS_RETURN);
		qc::VR_Test_Check (float (onLine && (!fast) && (E (him)->vr_pdg_of == G->world)), qstr::a_running_bot_s_gun_too);
		Ent (him).set (&qfields::vr_pdg_of, G->world);
		Ent (bot).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (onLine != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_PDG_Try (Ent (him), qk::cVR_MainHand);
		}
		float held = onLine && F (OFS_RETURN);
		t9 = held && (E (him)->vr_pdg_of.ofs () == bot);
		bi::sprintf (qstr::the_human_s_hand_takes_hold, E (E (him)->vr_pdg_of)->netname.bits ());
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		glm::vec3 wasBody = E (him)->velocity;
		float slips = G->vr_pdg_slips;
		// float gun = VRGetEntWeapon(bot, cVR_MainHand); // (the bot's chosen gun, or the shotgun VR_DMT_Arm gave it)
		float gun = E (bot)->weapon + (E (bot)->weapon2 * 0.0f);
		int endedBy = qstr::empty.id ();
		if (held != 0.0f)
		{
			// (held a moment)
			Ent (him).set (&qfields::vr_pdg_since, G->time - 0.100000001f);
			glm::vec3 away = qbi::normalize (mid - chest);
			Ent (him).set (&qfields::handpos, mid + away);
			// (m/s; his body still: the hand's pull)
			// (Against the bot's own hand, and over VR_PD_HoldFactor: a bot holding its Axe in both hands halves the
			// pull, 2.5 m/s was 1.25 of the 1.5 asked. As vr_botgrab_test.cpp's.)
			t15 = (qbi::cvar_hget (G->cvarh_vr_player_disarm_pull) + 1.0f) / qc::VR_PD_HoldFactor (Ent (bot), 1.0f);
			Ent (him).set (&qfields::handvel, E (bot)->handvel + away * t15);
			Ent (him).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			qc::VR_PDG_Hold (Ent (him));
			t15 = G->vr_pdg_takes - takes;
			int t16 = QI (G->vr_pdg_slips - slips);
			// time - VR_HandGrabUtil_Impl_GetLastReleaseTime(him, cVR_MainHand));
			float t17 = qbi::vlen (wasBody);
			float t20 = G->time - (E (him)->mainhand_lastreleasetime + (E (him)->offhand_lastreleasetime * 0.0f));
			endedBy = bi::sprintf (qstr::health_g_takes_g_slips_g, E (him)->health, t15, t16, E (him)->vr_pdg_peak, t17, t20)
			              .id ();
		}
		Ent (him).set (&qfields::handpos, wasPos);
		Ent (him).set (&qfields::handvel, wasVel);
		Ent (him).set (&qfields::velocity, wasBody);
		// VR_Test_Check(vr_pdg_takes == takes + 1 && VRGetEntWeapon(him, cVR_MainHand) == gun &&
		// VRIsHandWeaponless(bot, cVR_MainHand), sprintf("pulled away: the bot's %s in the human's hand (%s; %s)",
		t15 = (G->vr_pdg_takes == (takes + 1.0f)) && ((E (him)->weapon + (E (him)->weapon2 * 0.0f)) == gun) &&
		      ((E (bot)->weapon + (E (bot)->weapon2 * 0.0f)) == 0.0f);
		// WeaponIdToWeaponName(gun), WeaponIdToWeaponName(VRGetEntWeapon(him, cVR_MainHand)), endedBy));
		float t22 = qc::WeaponIdToWeaponName (gun).bits ();
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (him)->weapon + (E (him)->weapon2 * 0.0f)).id ();
		bi::sprintf (qstr::pulled_away_the_bot_s_s, t22, F (OFS_RETURN), endedBy);
		qc::VR_Test_Check (t15, Str (QI (F (OFS_RETURN))));
		qc::VR_DMT_End ();
	}
}

// vr_dmrules_test.qc:417
Str VR_DMT_Rel (glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Rel);
	return bi::sprintf (qstr::n0f_0f_0f, qdot (d, G->v_forward), qdot (d, G->v_right), qdot (d, G->v_up));
}

// vr_dmrules_test.qc:422
void VR_DMT_HoldBot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_HoldBot);
	int bot = G->vr_dmt_bot.ofs ();
	bi::setorigin (Ent (bot), G->vr_dmt_spot);
	Ent (bot).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (bot).set (&qfields::angles, bi::vectoangles (E (G->vr_dmt_human)->origin - G->vr_dmt_spot));
	Ent (bot).set (&qfields::v_angle, QV (OFS_RETURN));
	Ent (bot).set (&qfields::fixangle, 1.0f);
	// (its own attacks held off: the test's swing only)
	int t1 = QCPP_ADDRESS (bot, fld::attack_finished, 681445);
	QCPP_STOREP (t1, QI (G->time + 1.0f));
	Ent (bot).set (&qfields::button0, 0.0f);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		int t0 = QI (p != bot);
		if (t0)
		{
			t1 = QI (!E (p)->ishuman);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI ((float)((int)E (p)->flags & (int)qk::FL_CLIENT));
		}
		if (QF (t0) && QF (t1))
		{
			t1 = QCPP_ADDRESS (p, fld::attack_finished, 681466);
			QCPP_STOREP (t1, QI (G->time + 1.0f));
			Ent (p).set (&qfields::button0, 0.0f);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// if(VRGetEntWeapon(bot, cVR_MainHand) != WID_SWORD)
	if ((E (bot)->weapon + (E (bot)->weapon2 * 0.0f)) != WID_SWORD)
	{
		qc::VR_WeaponUtil_EntAddWeapon (Ent (bot), WID_SWORD);
		qc::VRGiveEntWeapon (Ent (bot), qk::cVR_MainHand, WID_SWORD, 0.0f, 0.0f);
	}
}

// vr_dmrules_test.qc:451
void VR_DMT_HoldOffHands ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_HoldOffHands);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		if (!E (p)->ishuman && (float)((int)E (p)->flags & (int)qk::FL_CLIENT))
		{
			Ent (p).set (&qfields::vr_botpunch_end, qbi::max_ (E (p)->vr_botpunch_end, G->time));
			Ent (p).set (&qfields::vr_botreach_next, qbi::max_ (E (p)->vr_botreach_next, G->time + 1.0f));
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// vr_dmrules_test.qc:467
void VR_DMT_HoldGuards ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_HoldGuards);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		if (!E (p)->ishuman && (float)((int)E (p)->flags & (int)qk::FL_CLIENT))
		{
			Ent (p).set (&qfields::vr_botparry_next, qbi::max_ (E (p)->vr_botparry_next, G->time + 1.0f));
			Ent (p).set (&qfields::vr_botparry_until, 0.0f);
			Ent (p).set (&qfields::vr_botparry_at, 0.0f);
			Ent (p).set (&qfields::vr_botparry, 0.0f);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// vr_dmrules_test.qc:482
void VR_DMT_ArmWith (Ent pl, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_ArmWith);
	// float wid = VRGetEntWeapon(pl, cVR_MainHand);
	float wid = E (pl)->weapon + (E (pl)->weapon2 * 0.0f);
	if (wid == xWid)
	{
		return;
	}
	const SelfScope selfScope (pl);
	// if(!VRIsHandWeaponless(pl, cVR_MainHand))
	if (!((E (pl)->weapon + (E (pl)->weapon2 * 0.0f)) == 0.0f))
	{
		qc::DropWeaponInHand (game::self (), pl, qk::cVR_MainHand, wid, E (pl)->weaponflags + (E (pl)->weaponflags2 * 0.0f));
	}
	else
	{
		qc::VR_WeaponUtil_EntAddWeapon (pl, xWid);
		qc::VRGiveEntWeapon (pl, qk::cVR_MainHand, xWid, 0.0f, 0.0f);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	}
}

// vr_dmrules_test.qc:502
void VR_DMT_ArmCrowbar (Ent pl)
{
	const FnFrame frame (fnum::VR_DMT_ArmCrowbar);
	// void(entity pl) VR_DMT_ArmCrowbar = { VR_DMT_ArmWith(pl, WID_CROWBAR); };
	qc::VR_DMT_ArmWith (pl, WID_CROWBAR);
}

// vr_dmrules_test.qc:505
void VR_DMT_Parry (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Parry);
	float t0;
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		G->vr_dmt_on = ask;
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		G->vr_dmt_dm = G->deathmatch;
		// (the swing's outcome alone: no roll on his crowbar)
		bi::cvar_set (qstr::vr_player_disarm_pvp, qstr::n0);
		qc::VR_DMT_To (20.0f, 0.0f);
	}
	// a living human and bot
	if (G->vr_dmt_s == 20.0f)
	{
		G->vr_dmt_n = G->vr_dmt_n + 1.0f;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot = G->world;
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && p)
		{
			if (E (p)->ishuman && (E (p)->health > 0.0f) && QCPP_ENOT (G->vr_dmt_human))
			{
				G->vr_dmt_human = Ent (p);
			}
			if (!E (p)->ishuman && (float)((int)E (p)->flags & (int)qk::FL_CLIENT) && (E (p)->health > 0.0f) &&
			    QCPP_ENOT (G->vr_dmt_bot))
			{
				G->vr_dmt_bot = Ent (p);
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		if ((QCPP_ENOT (G->vr_dmt_bot) || QCPP_ENOT (G->vr_dmt_human)) && (G->vr_dmt_n < qk::VR_DMT_GIVEUP))
		{
			return;
		}
		t0 = ((G->deathmatch != 0.0f) && G->vr_dmt_human.bits ()) && G->vr_dmt_bot.bits ();
		bi::sprintf (qstr::a_deathmatch_g_with_a_living,
		             G->deathmatch,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if ((G->deathmatch == 0.0f) || QCPP_ENOT (G->vr_dmt_human) || QCPP_ENOT (G->vr_dmt_bot))
		{
			qc::VR_DMT_End ();
			return;
		}
		// (alive through the blow and the bots' own fight)
		G->vr_dmt_human.set (&qfields::health, 999.0f);
		G->vr_dmt_bot.set (&qfields::takedamage, qk::DAMAGE_NO);
		// (his head's: his aim turns with his hand's yaw, a level guard's)
		bi::makevectors (E (G->vr_dmt_human)->v_viewangle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		G->vr_dmt_spot = E (G->vr_dmt_human)->origin + (G->v_forward * 40.0f);
		G->vr_dmt_held = 0.0f;
		qc::VR_DMT_To (21.0f, 0.0f);
	}
	if (G->vr_dmt_s < 0.0f)
	{
		return;
	}
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	// the bot held in front of him with its sword, his crowbar drawn in his hand's pose
	if (G->vr_dmt_s == 21.0f)
	{
		G->vr_dmt_human.set (&qfields::health, qbi::max_ (E (G->vr_dmt_human)->health, 999.0f));
		bi::makevectors (E (G->vr_dmt_human)->v_viewangle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		glm::vec3 spot = E (G->vr_dmt_human)->origin + (G->v_forward * 40.0f);
		if ((qbi::vlen (spot - G->vr_dmt_spot) > 1.0f) && (G->vr_dmt_held < qk::VR_DMT_GIVEUP))
		{
			G->vr_dmt_n = 0.0f;
		}
		G->vr_dmt_spot = spot;
		G->vr_dmt_held = G->vr_dmt_held + 1.0f;
		qc::VR_DMT_HoldBot ();
		// (Its enemy is he: a bot's swing goes at its enemy, bot_setvrfields' aim point; busy with the other bot or
		// player B it swung past him, no blow read.)
		G->vr_dmt_bot.set (&qfields::enemy, G->vr_dmt_human);
		qc::VR_DMT_HoldOffHands ();
		qc::VR_DMT_HoldGuards ();
		qc::VR_DMT_ArmCrowbar (G->vr_dmt_human);
		// if(vr_dmt_n < VR_DMT_HOLD || VRGetEntWeapon(vr_dmt_human, cVR_MainHand) != WID_CROWBAR)
		if ((G->vr_dmt_n < qk::VR_DMT_HOLD) ||
		    ((E (G->vr_dmt_human)->weapon + (E (G->vr_dmt_human)->weapon2 * 0.0f)) != WID_CROWBAR))
		{
			return;
		}
		G->vr_dmt_blows0 = G->vr_melee_blows;
		G->vr_dmt_parry0 = G->vr_parry_count;
		G->vr_dmt_read0 = G->vr_drp_pvp_n;
		{
			const SelfScope selfScope (G->vr_dmt_bot);
			t0 = QF (QCPP_ADDRESS (G->vr_dmt_bot, fld::attack_finished, 681751));
			qc::W_Fire_Melee (game::self (), qk::cVR_MainHand, QI (t0));
		}
		G->vr_dmt_swung = G->time;
		qc::VR_Test_Check (float (E (G->vr_dmt_bot)->vr_botswing == G->time), qstr::the_bot_s_sword_swing_begun);
		t0 = E (G->vr_dmt_bot)->vr_movejump;
		t0 = t0 == float (qbi::cvar_hget (G->cvarh_vr_pmove_bots) != 0.0f);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_pmove_bots);
		bi::sprintf (qstr::the_bot_walks_through_the_players, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_DMT_To (22.0f, 0.0f);
		return;
	}
	if (G->vr_dmt_s == 22.0f)
	{
		qc::VR_DMT_HoldBot ();
		G->vr_dmt_bot.set (&qfields::enemy, G->vr_dmt_human); // (as above)
		qc::VR_DMT_HoldOffHands ();
		qc::VR_DMT_HoldGuards ();
		if ((E (G->vr_dmt_bot)->vr_botswing_ph == 2.0f) && (G->vr_dmt_ph != 2.0f))
		{
			bi::makevectors (E (G->vr_dmt_bot)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
			bi::handlineat (G->vr_dmt_bot, qk::cVR_MainHand, 0.0f);
			glm::vec3 ba = G->vr_blow_a - E (G->vr_dmt_bot)->origin;
			glm::vec3 bb = G->vr_blow_b - E (G->vr_dmt_bot)->origin;
			bi::handlineat (G->vr_dmt_human, qk::cVR_MainHand, 0.0f);
			glm::vec3 ha = G->vr_blow_a - E (G->vr_dmt_bot)->origin;
			glm::vec3 hb = G->vr_blow_b - E (G->vr_dmt_bot)->origin;
			t0 = G->time - E (G->vr_dmt_bot)->vr_botswing;
			int t91 = qc::VR_DMT_Rel (ba).id ();
			float t3 = QF (t91);
			// WeaponIdToWeaponName(VRGetEntWeapon(vr_dmt_human, cVR_MainHand)), VR_DMT_Rel(ha), VR_DMT_Rel(hb)));
			float t4 = qc::VR_DMT_Rel (bb).bits ();
			int t92 = qc::WeaponIdToWeaponName (E (G->vr_dmt_human)->weapon + (E (G->vr_dmt_human)->weapon2 * 0.0f)).id ();
			float t7 = QF (t92);
			int t93 = qc::VR_DMT_Rel (ha).id ();
			float t8 = QF (t93);
			I (OFS_RETURN) = qc::VR_DMT_Rel (hb).id ();
			qc::VR_Test_Print (
			    Str (QI (bi::sprintf (qstr::dmtest_at_its_strike_3f_s, t0, t3, t4, t7, t8, F (OFS_RETURN)).bits ())));
		}
		G->vr_dmt_ph = E (G->vr_dmt_bot)->vr_botswing_ph;
		if ((G->time - G->vr_dmt_swung) < qk::VR_DMT_SWING_DONE)
		{
			return;
		}
		float landed = (G->vr_melee_blows > G->vr_dmt_blows0) && (G->vr_melee_blow_by == G->vr_dmt_bot) &&
		               (G->vr_melee_blow_on == G->vr_dmt_human);
		float lost = landed != 0.0f ? G->vr_melee_blow_dmg : 0.0f;
		float read = G->vr_drp_pvp_n > G->vr_dmt_read0;
		float parried = (G->vr_parry_count > G->vr_dmt_parry0) && (G->vr_parry_count_by == G->vr_dmt_bot);
		int got = bi::sprintf (qstr::damage_g_read_by_its_line, lost, G->vr_drp_pvp_n - G->vr_dmt_read0, parried).id ();
		bi::sprintf (qstr::its_blow_read_by_its_blade, got);
		qc::VR_Test_Check (read, Str (QI (F (OFS_RETURN))));
		if (ask == 2.0f)
		{
			t0 = (landed && (lost > 0.0f)) && (!parried);
			bi::sprintf (qstr::his_crowbar_held_at_his_side, got);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = parried && (!landed);
			bi::sprintf (qstr::his_crowbar_held_level_across_its, got);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		G->vr_dmt_human.set (&qfields::health, 100.0f);
		qc::VR_DMT_End ();
	}
}

// vr_dmrules_test.qc:644
void VR_DMT_HandsHold ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_HandsHold);
	qc::VR_DMT_HoldBot ();
	G->vr_dmt_bot.set (&qfields::enemy, Ent (G->vr_dmt_on == 5.0f ? G->world.ofs () : G->vr_dmt_human.ofs ()));
	G->vr_dmt_human.set (&qfields::health, qbi::max_ (E (G->vr_dmt_human)->health, 999.0f));
}

// vr_dmrules_test.qc:651
void VR_DMT_Hands (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Hands);
	float t19 = F (77538); // (read before written on a path: the VM's slot)
	float t33 = F (77552); // (read before written on a path: the VM's slot)
	float t18;
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		G->vr_dmt_on = ask;
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		G->vr_dmt_dm = G->deathmatch;
		bi::cvar_set (qstr::vr_player_disarm_pvp, Str (ask == 6.0f ? qstr::n1.id () : qstr::n0.id ()));
		// (no shot's roll: the grab alone)
		bi::cvar_set (qstr::vr_player_disarm_chance, qstr::n0);
		G->vr_dmt_dual = qbi::cvar_hget (G->cvarh_vr_bot_dual_wield);
		G->vr_dmt_dual_set = 1.0f;
		// (its off hand empty for the reach and the punch: no second gun of its own)
		bi::cvar_set (qstr::vr_bot_dual_wield, qstr::n0);
		G->vr_dmt_gun = G->world;
		qc::VR_DMT_To (30.0f, 0.0f);
	}
	// a living human and bot
	if (G->vr_dmt_s == 30.0f)
	{
		G->vr_dmt_n = G->vr_dmt_n + 1.0f;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot = G->world;
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && p)
		{
			if (E (p)->ishuman && (E (p)->health > 0.0f) && QCPP_ENOT (G->vr_dmt_human))
			{
				G->vr_dmt_human = Ent (p);
			}
			if (!E (p)->ishuman && (float)((int)E (p)->flags & (int)qk::FL_CLIENT) && (E (p)->health > 0.0f) &&
			    QCPP_ENOT (G->vr_dmt_bot))
			{
				G->vr_dmt_bot = Ent (p);
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		if ((QCPP_ENOT (G->vr_dmt_bot) || QCPP_ENOT (G->vr_dmt_human)) && (G->vr_dmt_n < qk::VR_DMT_GIVEUP))
		{
			return;
		}
		float t0 = ((G->deathmatch != 0.0f) && G->vr_dmt_human.bits ()) && G->vr_dmt_bot.bits ();
		bi::sprintf (qstr::a_deathmatch_g_with_a_living,
		             G->deathmatch,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if ((G->deathmatch == 0.0f) || QCPP_ENOT (G->vr_dmt_human) || QCPP_ENOT (G->vr_dmt_bot))
		{
			qc::VR_DMT_End ();
			return;
		}
		G->vr_dmt_bot.set (&qfields::takedamage, qk::DAMAGE_NO);
		if (ask == 6.0f)
		{
			// (Nothing on his belt: a hip's gun hangs beside the hand it reaches for, and it once drew his holstered
			// Shotgun in place of the held one, "took weapon 4 from player 1's holster 3".)
			qc::VR_FNK_SetHolsters (G->vr_dmt_human, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		}
		G->vr_dmt_held = 0.0f;
		qc::VR_DMT_To (31.0f, 0.0f);
	}
	if (G->vr_dmt_s < 0.0f)
	{
		return;
	}
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	int bot = G->vr_dmt_bot.ofs ();
	// held there, its off hand empty and at rest, his weapon in his hand (6)
	if (G->vr_dmt_s == 31.0f)
	{
		bi::makevectors (E (G->vr_dmt_human)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		glm::vec3 spot = E (G->vr_dmt_human)->origin + (G->v_forward * (ask == 5.0f ? 120.0f : 40.0f));
		if ((qbi::vlen (spot - G->vr_dmt_spot) > 1.0f) && (G->vr_dmt_held < qk::VR_DMT_GIVEUP))
		{
			G->vr_dmt_n = 0.0f;
		}
		G->vr_dmt_spot = spot;
		G->vr_dmt_held = G->vr_dmt_held + 1.0f;
		qc::VR_DMT_HandsHold ();
		int os = G->self.ofs ();
		G->self = Ent (bot);
		// if(!VRIsHandWeaponless(bot, cVR_OffHand))
		if (!(((E (bot)->weapon * 0.0f) + E (bot)->weapon2) == 0.0f))
		{
			// if(VR_WeaponUtil_EntHasWeapon(bot, VRGetEntWeapon(bot, cVR_OffHand)))
			if (qc::VR_WeaponUtil_EntHasWeapon (Ent (bot), (E (bot)->weapon * 0.0f) + E (bot)->weapon2) != 0.0f)
			{
				// VRGiveEntWeapon(bot, cVR_OffHand, WID_FIST, 0, 0);
				qc::VRGiveEntWeapon (Ent (bot), qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
			}
			else
			{
				qc::DropWeaponInHand (game::self (),
				                      Ent (bot),
				                      qk::cVR_OffHand,
				                      (E (bot)->weapon * 0.0f) + E (bot)->weapon2,
				                      (E (bot)->weaponflags * 0.0f) + E (bot)->weaponflags2);
			}
		}
		G->self = Ent (os);
		// (nothing begun before the test's start)
		Ent (bot).set (&qfields::vr_botreach_next, G->time + 1.0f);
		Ent (bot).set (&qfields::vr_botpunch_end, G->time);
		if (ask == 6.0f)
		{
			qc::VR_DMT_ArmWith (G->vr_dmt_human, WID_SHOTGUN);
		}
		// if(vr_dmt_n < VR_DMT_HOLD || bot.vr_botreach || bot.vr_botpunch > 0 ||
		int t14 = E (bot)->vr_botreach.ofs ();
		// (ask == 6 && VRGetEntWeapon(vr_dmt_human, cVR_MainHand) != WID_SHOTGUN))
		if ((G->vr_dmt_n < qk::VR_DMT_HOLD) || QF (t14) || (E (bot)->vr_botpunch > 0.0f) ||
		    ((ask == 6.0f) && ((E (G->vr_dmt_human)->weapon + (E (G->vr_dmt_human)->weapon2 * 0.0f)) != 4.0f)))
		{
			return;
		}
		if (ask == 5.0f)
		{
			os = G->self.ofs ();
			G->self = G->vr_dmt_human;
			qc::VR_WeaponUtil_EntAddWeapon (G->vr_dmt_human, WID_NAILGUN);
			qc::VRGiveEntWeapon (G->vr_dmt_human, qk::cVR_OffHand, WID_NAILGUN, 0.0f, 0.0f);
			qc::DropWeaponInHand (game::self (),
			                      G->vr_dmt_human,
			                      qk::cVR_OffHand,
			                      WID_NAILGUN,
			                      (E (G->vr_dmt_human)->weaponflags * 0.0f) + E (G->vr_dmt_human)->weaponflags2);
			G->self = Ent (os);
			G->vr_dmt_gun = G->world;
			int g_ = bi::nextent (G->world).ofs ();
			while (frame.turn () && g_)
			{
				// if((g.handtouch == wpnthrow_handtouch) && (g.weapon == WID_NAILGUN))
				t18 = E (g_)->handtouch == game::Fn (fnum::wpnthrow_handtouch);
				if (QI (t18))
				{
					t19 = E (g_)->weapon == 6.0f;
				}
				if (t18 && t19)
				{
					G->vr_dmt_gun = Ent (g_);
				}
				g_ = bi::nextent (Ent (g_)).ofs ();
			}
			qc::VR_Test_Check (float (G->vr_dmt_gun != G->world), qstr::a_nailgun_let_go_of_to);
			if (!G->vr_dmt_gun)
			{
				qc::VR_DMT_End ();
				return;
			}
			bi::makevectors (E (bot)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
			bi::setorigin (G->vr_dmt_gun, E (bot)->origin + (G->v_forward * 20.0f));
			G->vr_dmt_gun.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			float cleared = 0.0f;
			RadiusList inRange (E (bot)->origin, qk::VR_DMT_REACH_CLEAR);
			int c = inRange.next ();
			while (frame.turn () && c)
			{
				t18 = c != G->vr_dmt_gun.ofs ();
				if (QI (t18))
				{
					t19 = (E (c)->handtouch == game::Fn (fnum::wpnthrow_handtouch)) ||
					      (E (c)->handtouch == game::Fn (fnum::BackpackTouch));
				}
				if (t18 && t19)
				{
					bi::remove (Ent (c));
					cleared = cleared + 1.0f;
				}
				c = inRange.next ();
			}
			if (cleared > 0.0f)
			{
				qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::dmtest_g_other_things_lying_near, cleared).bits ())));
			}
		}
		G->vr_dmt_blows0 = G->vr_melee_blows;
		G->vr_dmt_takes0 = G->vr_pdg_takes;
		G->vr_dmt_began = 0.0f;
		Ent (bot).set (&qfields::vr_botreach_next, 0.0f);
		Ent (bot).set (&qfields::vr_botpunch_end, -1.0f);
		G->vr_dmt_swung = G->time;
		qc::VR_DMT_To (32.0f, 0.0f);
		return;
	}
	if (G->vr_dmt_s == 32.0f)
	{
		qc::VR_DMT_HandsHold ();
		if (ask == 6.0f)
		{
			// float hw = VRGetEntWeapon(vr_dmt_human, cVR_MainHand);
			float hw = E (G->vr_dmt_human)->weapon + (E (G->vr_dmt_human)->weapon2 * 0.0f);
			qc::VR_DMT_ArmWith (G->vr_dmt_human,
			                    (hw == WID_FIST) && (G->vr_pdg_takes == G->vr_dmt_takes0) ? WID_SHOTGUN : hw);
		}
		if ((E (bot)->vr_botpunch > 0.0f) && (!G->vr_dmt_began))
		{
			G->vr_dmt_began = G->time;
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::dmtest_the_bot_punches_s_3f, E (E (bot)->vr_botpunch_of)->netname.bits (), G->time - G->vr_dmt_swung)
			        .bits ())));
		}
		if (E (bot)->vr_botreach.bits () && !G->vr_dmt_began)
		{
			G->vr_dmt_began = G->time;
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::dmtest_the_bot_s_off_hand, E (E (bot)->vr_botreach)->classname.bits (), G->time - G->vr_dmt_swung)
			        .bits ())));
		}
		float done = 0.0f;
		if (ask == 4.0f)
		{
			done = (G->vr_dmt_began != 0.0f) && (E (bot)->vr_botpunch <= 0.0f);
		}
		// if(ask == 5) { done = VRGetEntWeapon(bot, cVR_OffHand) == WID_NAILGUN; }
		if (ask == 5.0f)
		{
			done = ((E (bot)->weapon * 0.0f) + E (bot)->weapon2) == WID_NAILGUN;
		}
		// if(ask == 6) { done = ((vr_pdg_takes > vr_dmt_takes0) && (VRGetEntWeapon(bot, cVR_OffHand) == WID_SHOTGUN)); }
		if (ask == 6.0f)
		{
			done = (G->vr_pdg_takes > G->vr_dmt_takes0) && (((E (bot)->weapon * 0.0f) + E (bot)->weapon2) == WID_SHOTGUN);
		}
		if (!done && ((G->time - G->vr_dmt_swung) < 4.0f))
		{
			return;
		}
		int t23 = QI (G->vr_dmt_began != 0.0f);
		bi::sprintf (qstr::its_off_hand_s,
		             ask == 4.0f
		                 ? qstr::punches_him.id ()
		                 : (ask == 5.0f ? qstr::reaches_for_the_nailgun.id () : qstr::reaches_for_his_shotgun.id ()));
		qc::VR_Test_Check (QF (t23), Str (QI (F (OFS_RETURN))));
		if (ask == 4.0f)
		{
			float landed = (G->vr_melee_blows > G->vr_dmt_blows0) && (G->vr_melee_blow_by.ofs () == bot) &&
			               (G->vr_melee_blow_on == G->vr_dmt_human);
			// VR_Test_Check(landed && (vr_melee_blow_dmg > 0) && (vr_melee_blow_hand == cVR_OffHand + 1), sprintf(
			t23 = QI ((landed && (G->vr_melee_blow_dmg > 0.0f)) && (G->vr_melee_blow_hand == 1.0f));
			bi::sprintf (qstr::its_fist_s_blow_lands_on,
			             QI (G->vr_melee_blows - G->vr_dmt_blows0),
			             landed != 0.0f ? G->vr_melee_blow_dmg : 0.0f,
			             G->vr_melee_blow_hand - 1.0f);
			qc::VR_Test_Check (QF (t23), Str (QI (F (OFS_RETURN))));
		}
		if (ask == 5.0f)
		{
			t23 = QI (done && !E (G->vr_dmt_gun)->modelindex);
			// WeaponIdToWeaponName(VRGetEntWeapon(bot, cVR_OffHand))));
			I (OFS_RETURN) = qc::WeaponIdToWeaponName ((E (bot)->weapon * 0.0f) + E (bot)->weapon2).id ();
			bi::sprintf (qstr::its_hand_takes_it_the_gun, F (OFS_RETURN));
			qc::VR_Test_Check (QF (t23), Str (QI (F (OFS_RETURN))));
			if (E (G->vr_dmt_gun)->modelindex != 0.0f)
			{
				bi::remove (G->vr_dmt_gun);
			}
		}
		if (ask == 6.0f)
		{
			// VR_Test_Check(done && VRIsHandWeaponless(vr_dmt_human, cVR_MainHand), sprintf(
			if (done != 0.0f)
			{
				t33 = (E (G->vr_dmt_human)->weapon + (E (G->vr_dmt_human)->weapon2 * 0.0f)) == 0.0f;
			}
			float t31 = done && t33;
			// vr_pdg_takes - vr_dmt_takes0, WeaponIdToWeaponName(VRGetEntWeapon(bot, cVR_OffHand)),
			t33 = G->vr_pdg_takes - G->vr_dmt_takes0;
			// WeaponIdToWeaponName(VRGetEntWeapon(vr_dmt_human, cVR_MainHand))));
			int t37 = QI (qc::WeaponIdToWeaponName ((E (bot)->weapon * 0.0f) + E (bot)->weapon2).bits ());
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (G->vr_dmt_human)->weapon + (E (G->vr_dmt_human)->weapon2 * 0.0f))
			                     .id ();
			bi::sprintf (qstr::its_hand_closes_on_his_shotgun, t33, t37, F (OFS_RETURN));
			qc::VR_Test_Check (t31, Str (QI (F (OFS_RETURN))));
		}
		G->vr_dmt_human.set (&qfields::health, 100.0f);
		qc::VR_DMT_End ();
	}
}

// vr_dmrules_test.qc:864
void VR_DMT_LayLoose ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_LayLoose);
	bi::makevectors (E (G->vr_dmt_human)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	glm::vec3 at = E (G->vr_dmt_human)->origin + (G->v_forward * 64.0f);
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		int g_ = bi::spawn ().ofs ();
		bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
		bi::setorigin (Ent (g_), at + (G->v_right * ((i * 8.0f) - 28.0f)));
		Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Remove));
		Ent (g_).set (&qfields::nextthink, G->time + 30.0f);
		qc::VR_MakeGibGrabbable (Ent (g_));
		// (6 the oldest of all, 2 the youngest)
		Ent (g_).set (&qfields::vr_gib_made, G->time);
		if (i < 6.0f)
		{
			Ent (g_).set (&qfields::vr_gib_made, (G->time - 1000.0f) + i);
		}
		game::ref (G->vr_dmt_gibs, i) = g_;
		i = i + 1.0f;
	}
	float k = 0.0f;
	while (frame.turn () && (k < 5.0f))
	{
		int w = bi::spawn ().ofs ();
		// MakeThrown(w, vr_dmt_human, WID_SHOTGUN, 0, world, at + v_forward * 24 + v_right * (k * 12 - 24), '0 0 0',
		QSETV (54559, glm::vec3 (0.0f, 0.0f, 0.0f));
		F (54562) = 0.0f;
		F (54605) = 0.0f;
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
		qc::SetThrownWeaponTimeout (Ent (w), G->time + 100.0f);
		if (k < 3.0f)
		{
			qc::SetThrownWeaponTimeout (Ent (w), (G->time + 0.5f) + (k * 0.00999999978f));
		}
		game::ref (G->vr_dmt_wpns, k) = w;
		k = k + 1.0f;
	}
}

// vr_dmrules_test.qc:899
float VR_DMT_GibsLeft (float a, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_GibsLeft);
	float t1 = F (87594); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	float i = a;
	while (frame.turn () && (i < b))
	{
		float t0 = E (game::at (G->vr_dmt_gibs, i))->modelindex;
		t0 = t0 != 0.0f;
		if (QI (t0))
		{
			t1 = E (game::at (G->vr_dmt_gibs, i))->vr_gib;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_dmrules_test.qc:912
float VR_DMT_WeaponsLeft (float a, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_WeaponsLeft);
	int t1 = I (87594); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	float i = a;
	while (frame.turn () && (i < b))
	{
		float t0 = E (game::at (G->vr_dmt_wpns, i))->modelindex;
		t0 = t0 != 0.0f;
		if (QI (t0))
		{
			t1 = E (game::at (G->vr_dmt_wpns, i))->classname.id ();
			t1 = QI (QCPP_SEQ (t1, qstr::thrown_weapon));
		}
		if (t0 && QF (t1))
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_dmrules_test.qc:925
void VR_DMT_Loose (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Loose);
	float t1;
	float t0;
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		G->vr_dmt_on = ask;
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		G->vr_dmt_dm = G->deathmatch;
		G->vr_dmt_gmax = qbi::cvar_hget (G->cvarh_vr_dm_gibs_max);
		G->vr_dmt_wmax = qbi::cvar_hget (G->cvarh_vr_dm_weapons_max);
		G->vr_dmt_start = G->world;
		qc::VR_DMT_To (40.0f, 0.0f);
	}
	// a living human and bot
	if (G->vr_dmt_s == 40.0f)
	{
		G->vr_dmt_n = G->vr_dmt_n + 1.0f;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot = G->world;
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && p)
		{
			if (E (p)->ishuman && (E (p)->health > 0.0f) && QCPP_ENOT (G->vr_dmt_human))
			{
				G->vr_dmt_human = Ent (p);
			}
			if (!E (p)->ishuman && (float)((int)E (p)->flags & (int)qk::FL_CLIENT) && (E (p)->health > 0.0f) &&
			    QCPP_ENOT (G->vr_dmt_bot))
			{
				G->vr_dmt_bot = Ent (p);
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		if ((QCPP_ENOT (G->vr_dmt_bot) || QCPP_ENOT (G->vr_dmt_human)) && (G->vr_dmt_n < qk::VR_DMT_GIVEUP))
		{
			return;
		}
		t0 = ((G->vr_dmt_dm != 0.0f) && G->vr_dmt_human.bits ()) && G->vr_dmt_bot.bits ();
		bi::sprintf (qstr::a_deathmatch_g_with_a_living,
		             G->vr_dmt_dm,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if ((G->vr_dmt_dm == 0.0f) || QCPP_ENOT (G->vr_dmt_human) || QCPP_ENOT (G->vr_dmt_bot))
		{
			qc::VR_DMT_End ();
			return;
		}
		if (ask == 7.0f)
		{
			bi::cvar_set (qstr::vr_dm_gibs_max, qstr::n4);
			bi::cvar_set (qstr::vr_dm_weapons_max, qstr::n3);
			// (the caps as out of deathmatch first: nothing goes; B25b: not `deathmatch` 0, a
			G->vr_dml_test_off = 1.0f;
			qc::VR_DMT_LayLoose ();
			qc::VR_DMT_To (41.0f, 3.0f);
			return;
		}
		qc::VR_DMT_To (50.0f, 0.0f);
		return;
	}
	if (G->vr_dmt_s < 0.0f)
	{
		return;
	}
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	if (G->vr_dmt_wait > 0.0f)
	{
		G->vr_dmt_wait = G->vr_dmt_wait + -1.0f;
		return;
	}
	// out of deathmatch: all there
	if (G->vr_dmt_s == 41.0f)
	{
		t0 = qc::VR_DMT_GibsLeft (0.0f, 8.0f) == 8.0f && qc::VR_DMT_WeaponsLeft (0.0f, 5.0f) == 5.0f;
		t1 = qc::VR_DMT_GibsLeft (0.0f, 8.0f);
		F (OFS_RETURN) = qc::VR_DMT_WeaponsLeft (0.0f, 5.0f);
		bi::sprintf (qstr::out_of_deathmatch_the_caps_take, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_dml_test_off = 0.0f;
		G->vr_dmt_wgone = G->vr_dml_weapons_gone;
		qc::VR_DMT_To (42.0f, 3.0f);
		return;
	}
	// in deathmatch: the oldest gone
	if (G->vr_dmt_s == 42.0f)
	{
		qc::VR_DMLoose_Chain (0.0f);
		float gibs = G->vr_dml_count;
		t0 = qc::VR_DMT_GibsLeft (0.0f, 4.0f) == 0.0f && qc::VR_DMT_GibsLeft (6.0f, 8.0f) == 2.0f && (gibs <= 4.0f);
		F (OFS_RETURN) = qc::VR_DMT_GibsLeft (0.0f, 6.0f);
		bi::sprintf (qstr::in_deathmatch_the_4_oldest_gibs, gibs, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_DMLoose_Chain (1.0f);
		float weapons = G->vr_dml_count;
		t0 = (qc::VR_DMT_WeaponsLeft (3.0f, 5.0f) == 2.0f) && (weapons <= 3.0f) &&
		     ((G->vr_dml_weapons_gone - G->vr_dmt_wgone) >= 2.0f);
		bi::sprintf (qstr::the_weapons_going_soonest_go_first, G->vr_dml_weapons_gone - G->vr_dmt_wgone, weapons);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (qstr::vr_dm_gibs_max, Str (QI (bi::ftos (G->vr_dmt_gmax).bits ())));
		bi::cvar_set (qstr::vr_dm_weapons_max, Str (QI (bi::ftos (G->vr_dmt_wmax).bits ())));
		qc::VR_DMT_End ();
		return;
	}
	// test 8: only the first start counted, the human on it
	if (G->vr_dmt_s == 50.0f)
	{
		G->vr_dmt_start = Ent (bi::find (G->world, fld::classname, qstr::info_player_deathmatch).ofs ());
		int e = bi::find (G->vr_dmt_start, fld::classname, qstr::info_player_deathmatch).ofs ();
		while (frame.turn () && e)
		{
			Ent (e).set (&qfields::classname, qstr::info_player_deathmatch_vrtest);
			e = bi::find (G->vr_dmt_start, fld::classname, qstr::info_player_deathmatch).ofs ();
		}
		bi::setorigin (G->vr_dmt_human, E (G->vr_dmt_start)->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
		G->vr_dmt_human.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// (the other bots' shots meanwhile; a telefrag's 50000 kills)
		F (OFS_RETURN) = qbi::max_ (E (G->vr_dmt_human)->health, 999.0f);
		t0 = QF (QCPP_ADDRESS (G->vr_dmt_human, fld::health, 682771));
		QCPP_STOREP (QI (t0), I (OFS_RETURN));
		G->vr_dmt_hp = E (G->vr_dmt_human)->health;
		G->lastspawn = G->vr_dmt_start;
		{
			const SelfScope selfScope (G->vr_dmt_bot);
			qc::PutClientInServer ();
		}
		glm::vec3 at = E (G->vr_dmt_bot)->origin - glm::vec3 (0.0f, 0.0f, 1.0f);
		float far_ = qbi::vlen (at - E (G->vr_dmt_start)->origin);
		if (G->vr_dm_beside)
		{
			t0 = QCPP_SEQ (E (G->vr_dm_beside)->classname, qstr::vr_dm_beside);
		}
		t0 = ((G->vr_dm_beside.bits () && t0) && qbi::vlen (at - G->vr_dm_beside_at) < 2.0f && (far_ >= 47.0f) &&
		      (far_ <= 145.0f)) &&
		     qbi::vlen (at - E (G->vr_dmt_human)->origin) >= 64.0f;
		t1 = qbi::vlen (at - E (G->vr_dmt_human)->origin);
		bi::sprintf (qstr::every_start_taken_the_bot_respawned, far_, t1, bi::vtos (at).bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// (0.5 s: the spawn's teledeath lasts 0.2 s)
		qc::VR_DMT_To (51.0f, 36.0f);
		return;
	}
	if (G->vr_dmt_s == 51.0f)
	{
		t0 = (E (G->vr_dmt_human)->health > 0.0f) && (E (G->vr_dmt_human)->deadflag == qk::DEAD_NO) &&
		     (E (G->vr_dmt_bot)->health > 0.0f);
		bi::sprintf (qstr::nobody_telefragged_the_human_s_health,
		             E (G->vr_dmt_human)->health,
		             G->vr_dmt_hp,
		             E (G->vr_dmt_bot)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int e_77509 = bi::find (G->world, fld::classname, qstr::info_player_deathmatch_vrtest).ofs ();
		while (frame.turn () && e_77509)
		{
			Ent (e_77509).set (&qfields::classname, qstr::info_player_deathmatch);
			e_77509 = bi::find (G->world, fld::classname, qstr::info_player_deathmatch_vrtest).ofs ();
		}
		G->vr_dmt_human.set (&qfields::health, 100.0f);
		qc::VR_DMT_End ();
	}
}

// vr_dmrules_test.qc:1068
float VR_DMT_PairFree ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_PairFree);
	int d = G->vr_dmt_bot.ofs ();
	int a = G->vr_dmt_bot2.ofs ();
	float k = 0.0f;
	while (frame.turn () && (k < 8.0f))
	{
		bi::makevectors (E (d)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		glm::vec3 p = E (d)->origin + (G->v_forward * 36.0f);
		// (walls on the way: the players at the place, below)
		bi::tracebox (E (d)->origin, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, p, 1.0f, Ent (d));
		float clear = (G->trace_fraction == 1.0f) && (!G->trace_startsolid);
		// (and no other player there: bodies 32 wide)
		int o = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && o)
		{
			bool t1 = o != a;
			if ((o != d) && t1 && (qbi::vlen (E (o)->origin - p) < 40.0f))
			{
				clear = 0.0f;
			}
			o = bi::find (Ent (o), fld::classname, qstr::player).ofs ();
		}
		if (clear != 0.0f)
		{
			return 1.0f;
		}
		bi::anglemod (E (d)->angles.y + 45.0f);
		QSETF (d, fld::angles_y, 682910, F (OFS_RETURN));
		k = k + 1.0f;
	}
	return 0.0f;
}

// vr_dmrules_test.qc:1095
void VR_DMT_HoldPair ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_HoldPair);
	int d = G->vr_dmt_bot.ofs ();
	int a = G->vr_dmt_bot2.ofs ();
	bi::makevectors (E (d)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	bi::setorigin (Ent (a), E (d)->origin + (G->v_forward * 36.0f));
	float i = 0.0f;
	while (frame.turn () && (i < 2.0f))
	{
		int b = i == 0.0f ? d : a;
		int o = i == 0.0f ? a : d;
		Ent (b).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (b).set (&qfields::angles, bi::vectoangles (E (o)->origin - E (b)->origin));
		Ent (b).set (&qfields::v_angle, QV (OFS_RETURN));
		Ent (b).set (&qfields::fixangle, 1.0f);
		Ent (b).set (&qfields::attack_finished, G->time + 1.0f);
		Ent (b).set (&qfields::button0, 0.0f);
		Ent (b).set (&qfields::enemy, Ent (o));
		Ent (b).set (&qfields::health, qbi::max_ (E (b)->health, 999.0f));
		// if(VRGetEntWeapon(b, cVR_MainHand) != WID_SWORD)
		if ((E (b)->weapon + (E (b)->weapon2 * 0.0f)) != WID_SWORD)
		{
			qc::VR_WeaponUtil_EntAddWeapon (Ent (b), WID_SWORD);
			qc::VRGiveEntWeapon (Ent (b), qk::cVR_MainHand, WID_SWORD, 0.0f, 0.0f);
		}
		i = i + 1.0f;
	}
	qc::VR_DMT_HoldOffHands ();
}

// vr_dmrules_test.qc:1120
void VR_DMT_Bots (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Bots);
	float t0;
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		G->vr_dmt_on = ask;
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		G->vr_dmt_pchance = qbi::cvar_hget (G->cvarh_vr_bot_parry_chance);
		G->vr_dmt_dm = G->deathmatch;
		// (the blows' and the shots' outcomes alone: no disarm rolls)
		bi::cvar_set (qstr::vr_player_disarm_pvp, qstr::n0);
		G->vr_dmt_case = 0.0f;
		qc::VR_DMT_To (ask == 9.0f ? 40.0f : 50.0f, 0.0f);
	}
	if (G->vr_dmt_s < 0.0f)
	{
		return;
	}
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	// living bots (two for 9) and a human
	if ((G->vr_dmt_s == 40.0f) || (G->vr_dmt_s == 50.0f))
	{
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot2 = G->world;
		G->vr_dmt_bot = G->world;
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && p)
		{
			if (E (p)->ishuman && (E (p)->health > 0.0f) && QCPP_ENOT (G->vr_dmt_human))
			{
				G->vr_dmt_human = Ent (p);
			}
			if (!E (p)->ishuman && (float)((int)E (p)->flags & (int)qk::FL_CLIENT) && (E (p)->health > 0.0f))
			{
				if (!G->vr_dmt_bot)
				{
					G->vr_dmt_bot = Ent (p);
				}
				else if (!G->vr_dmt_bot2)
				{
					G->vr_dmt_bot2 = Ent (p);
				}
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		float ok = G->vr_dmt_bot.bits () && G->vr_dmt_human.bits () && ((ask == 10.0f) || G->vr_dmt_bot2.bits ());
		if ((!ok) && (G->vr_dmt_n < qk::VR_DMT_GIVEUP))
		{
			return;
		}
		bi::sprintf (qstr::living_bots_s_s_and_a,
		             E (G->vr_dmt_bot)->netname.bits (),
		             E (G->vr_dmt_bot2)->netname.bits (),
		             E (G->vr_dmt_human)->netname.bits ());
		qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
		if (!QI (ok))
		{
			bi::cvar_set (qstr::vr_bot_parry_chance, Str (QI (bi::ftos (G->vr_dmt_pchance).bits ())));
			qc::VR_DMT_End ();
			return;
		}
		G->vr_dmt_human.set (&qfields::health, 999.0f);
		if (ask == 9.0f)
		{
			G->vr_dmt_bot.set (&qfields::b_skill, 3.0f);
			qc::VR_DMT_To (41.0f, 0.0f);
			return;
		}
		qc::VR_WeaponUtil_EntAddWeapon (G->vr_dmt_bot, WID_NAILGUN);
		// vr_dm_test_who 1 exercises an off-hand shotgun animation with the same targeting and ammunition test.
		const bool shotgun = qbi::cvar_hget (G->cvarh_vr_dm_test_who) == 1.0f;
		qc::VR_WeaponUtil_EntAddWeapon (G->vr_dmt_bot, shotgun ? 4.0f : 7.0f);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->vr_dmt_bot, qk::AID_NAILS, 200.0f);
		qc::VRGiveEntWeapon (G->vr_dmt_bot, 0.0f, shotgun ? 4.0f : 0.0f, 0.0f, 0.0f);
		qc::VRGiveEntWeapon (G->vr_dmt_bot, qk::cVR_MainHand, WID_NAILGUN, 0.0f, 0.0f);
		{
			const SelfScope scope {G->vr_dmt_bot};
			qc::W_SetCurrentAmmo (game::self ());
		}
		bi::makevectors (E (G->vr_dmt_human)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		G->vr_dmt_spot = E (G->vr_dmt_human)->origin + (G->v_forward * 120.0f);
		qc::VR_DMT_To (51.0f, 0.0f);
		return;
	}
	// (9) held apart, then the swing
	if (G->vr_dmt_s == 41.0f)
	{
		bi::cvar_set (qstr::vr_bot_parry_chance, Str (G->vr_dmt_case == 0.0f ? qstr::n100.id () : qstr::n0.id ()));
		// (case 1 at the same place)
		float t1 = G->vr_dmt_case == 0.0f;
		if (((G->vr_dmt_n == 1.0f) && t1) && !qc::VR_DMT_PairFree ())
		{
			bi::sprintf (qstr::case_g_a_free_place_for,
			             G->vr_dmt_case,
			             E (G->vr_dmt_bot2)->netname.bits (),
			             E (G->vr_dmt_bot)->netname.bits ());
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		}
		qc::VR_DMT_HoldPair ();
		if (G->vr_dmt_n < qk::VR_DMT_HOLD)
		{
			return;
		}
		G->vr_dmt_blows0 = G->vr_melee_blows;
		G->vr_dmt_parry0 = G->vr_parry_count;
		G->vr_dmt_parries0 = E (G->vr_dmt_bot)->vr_botparries;
		G->vr_dmt_bot2.set (&qfields::attack_finished, 0.0f);
		G->vr_dmt_bot2.set (&qfields::vr_botswing, 0.0f);
		{
			const SelfScope selfScope (G->vr_dmt_bot2);
			t0 = QF (QCPP_ADDRESS (G->vr_dmt_bot2, fld::attack_finished, 683172));
			qc::W_Fire_Melee (game::self (), qk::cVR_MainHand, QI (t0));
		}
		G->vr_dmt_swung = G->time;
		t0 = E (G->vr_dmt_bot2)->vr_botswing == G->time;
		bi::sprintf (qstr::case_g_s_s_sword_swing, G->vr_dmt_case, E (G->vr_dmt_bot2)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_DMT_To (42.0f, 0.0f);
		return;
	}
	if (G->vr_dmt_s == 42.0f)
	{
		qc::VR_DMT_HoldPair ();
		// if(time - vr_dmt_swung < BOT_SWING_LEN + 0.1)
		if ((G->time - G->vr_dmt_swung) < 0.900000036f)
		{
			return;
		}
		float landed = (G->vr_melee_blows > G->vr_dmt_blows0) && (G->vr_melee_blow_by == G->vr_dmt_bot2) &&
		               (G->vr_melee_blow_on == G->vr_dmt_bot);
		float parried = (G->vr_parry_count > G->vr_dmt_parry0) && (G->vr_parry_count_by == G->vr_dmt_bot2);
		float raised = E (G->vr_dmt_bot)->vr_botparries > G->vr_dmt_parries0;
		int got = bi::sprintf (qstr::guard_raised_g_damage_g_parried, raised, landed != 0.0f ? G->vr_melee_blow_dmg : 0.0f, parried)
		              .id ();
		if (G->vr_dmt_case == 0.0f)
		{
			t0 = (raised && parried) && (!landed);
			bi::sprintf (qstr::skill_3_its_parry_chance_100, got);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			G->vr_dmt_case = 1.0f;
			qc::VR_DMT_To (41.0f, 0.0f);
			return;
		}
		t0 = ((!raised) && landed) && (!parried);
		bi::sprintf (qstr::its_parry_chance_0_no_guard, got);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (qstr::vr_bot_parry_chance, Str (QI (bi::ftos (G->vr_dmt_pchance).bits ())));
		G->vr_dmt_human.set (&qfields::health, 100.0f);
		qc::VR_DMT_End ();
		return;
	}
	int bot = G->vr_dmt_bot.ofs ();
	bi::setorigin (Ent (bot), G->vr_dmt_spot);
	Ent (bot).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (bot).set (&qfields::angles, bi::vectoangles (E (G->vr_dmt_human)->origin - G->vr_dmt_spot));
	Ent (bot).set (&qfields::v_angle, QV (OFS_RETURN));
	Ent (bot).set (&qfields::fixangle, 1.0f);
	Ent (bot).set (&qfields::enemy, G->vr_dmt_human);
	F (OFS_RETURN) = qbi::max_ (E (G->vr_dmt_human)->health, 999.0f);
	G->vr_dmt_human.set (&qfields::health, F (OFS_RETURN));
	// float mw = VRGetEntWeapon(bot, cVR_MainHand), ow = VRGetEntWeapon(bot, cVR_OffHand);
	float mw = E (bot)->weapon + (E (bot)->weapon2 * 0.0f);
	float ow = (E (bot)->weapon * 0.0f) + E (bot)->weapon2;
	// float two = ow != WID_FIST && VR_AG_Pairs(mw, VRGetEntWeaponFlags(bot, cVR_MainHand), ow, VRGetEntWeaponFlags(bot, cVR_OffHand));
	int t5 = QI (ow != 0.0f);
	if (t5)
	{
		float t11 = E (bot)->weaponflags + (E (bot)->weaponflags2 * 0.0f);
		F (OFS_RETURN) = qc::VR_AG_Pairs (mw, t11, ow, (E (bot)->weaponflags * 0.0f) + E (bot)->weaponflags2);
	}
	float two = QF (t5) && F (OFS_RETURN);
	if (G->vr_dmt_s == 51.0f)
	{
		if ((!two) && (G->vr_dmt_n < qk::VR_DMT_GIVEUP))
		{
			return;
		}
		t5 = qc::WeaponIdToWeaponName (mw).id ();
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (ow).id ();
		bi::sprintf (qstr::its_off_hand_holds_a_second, t5, F (OFS_RETURN));
		qc::VR_Test_Check (two, Str (QI (F (OFS_RETURN))));
		G->vr_dmt_t0 = G->time;
		qc::VR_DMT_To (two != 0.0f ? 52.0f : 53.0f, 0.0f);
		return;
	}
	// its AI fights him: both guns fired
	if (G->vr_dmt_s == 52.0f)
	{
		float both = (E (bot)->attack_finished > G->vr_dmt_t0) && (E (bot)->offhand_attack_finished > G->vr_dmt_t0);
		if ((!both) && (G->vr_dmt_n < qk::VR_DMT_GIVEUP))
		{
			return;
		}
		bi::sprintf (qstr::its_ai_fires_both_guns_at,
		             E (bot)->attack_finished - G->vr_dmt_t0,
		             E (bot)->offhand_attack_finished - G->vr_dmt_t0,
		             G->vr_dmt_n);
		qc::VR_Test_Check (both, Str (QI (F (OFS_RETURN))));
		t5 = QI (qc::WeaponIdToWeaponName (mw).bits ());
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (ow).id ();
		bi::sprintf (qstr::still_a_pair_in_its_hands, t5, F (OFS_RETURN));
		qc::VR_Test_Check (two, Str (QI (F (OFS_RETURN))));
		// The shotgun variant watches the whole animation after this verdict.
		// Run the inventory check in the default dual-wield case only.
		if (two && qbi::cvar_hget (G->cvarh_vr_dm_test_who) != 1.f)
		{
			const Ent b (bot);
			const bool dropped = qc::VR_Player_Disarm (b, 0.0f, G->world, 0.0f, {}, 0.0f, Str::engine ("test"));
			qc::VR_Test_Check (dropped && b->weapon == mw && b->weapon2 == 0.0f &&
			                       !qc::VR_WeaponUtil_EntHasWeapon (b, ow) && qc::VR_WeaponUtil_EntHasWeapon (b, mw),
			                   Str::engine ("only the disarmed off-hand gun leaves the bot's inventory"));
		}
	}
	G->vr_dmt_human.set (&qfields::health, 100.0f);
	qc::VR_DMT_End ();
}

// vr_dmrules_test.qc:1281
void VR_DMT_Coop (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Coop);
	if (G->vr_dmt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		G->vr_dmt_on = ask;
		G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		G->vr_dmt_dm = G->deathmatch;
		qc::VR_DMT_To (60.0f, 0.0f);
	}
	if (G->vr_dmt_s < 0.0f)
	{
		return;
	}
	G->vr_dmt_n = G->vr_dmt_n + 1.0f;
	if (G->vr_dmt_s == 60.0f)
	{
		G->vr_dmt_grunt = G->world;
		G->vr_dmt_human = G->world;
		G->vr_dmt_bot = G->world;
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && p)
		{
			if (E (p)->ishuman && (E (p)->health > 0.0f) && QCPP_ENOT (G->vr_dmt_human))
			{
				G->vr_dmt_human = Ent (p);
			}
			if (!E (p)->ishuman && (float)((int)E (p)->flags & (int)qk::FL_CLIENT) && (E (p)->health > 0.0f) &&
			    QCPP_ENOT (G->vr_dmt_bot))
			{
				G->vr_dmt_bot = Ent (p);
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		int m = bi::find (G->world, fld::classname, qstr::monster_army).ofs ();
		while (frame.turn () && QF (m) && QCPP_ENOT (G->vr_dmt_grunt))
		{
			G->vr_dmt_grunt = Ent (E (m)->health > 0.0f ? m : G->world.ofs ());
			m = bi::find (Ent (m), fld::classname, qstr::monster_army).ofs ();
		}
		float ok = (((G->coop && (!G->deathmatch)) && G->vr_dmt_bot.bits ()) && G->vr_dmt_human.bits ()) &&
		           G->vr_dmt_grunt.bits ();
		if ((!ok) && (G->vr_dmt_n < qk::VR_DMT_GIVEUP))
		{
			return;
		}
		bi::sprintf (qstr::a_coop_game_g_with_a,
		             G->coop,
		             E (G->vr_dmt_bot)->netname.bits (),
		             E (G->vr_dmt_human)->netname.bits ());
		qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
		if (!QI (ok))
		{
			qc::VR_DMT_End ();
			return;
		}
		qc::VR_WeaponUtil_EntAddWeapon (G->vr_dmt_bot, WID_SUPER_NAILGUN);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->vr_dmt_bot, qk::AID_NAILS, 150.0f);
		glm::vec3 spot = glm::vec3 (0.0f, 0.0f, 0.0f);
		float y = 0.0f;
		while (frame.turn ())
		{
			float t1 = qveq (spot, glm::vec3 (0.0f, 0.0f, 0.0f));
			if (!((y < 360.0f) && t1))
				break;
			bi::makevectors ((E (G->vr_dmt_bot)->angles.y + y) * glm::vec3 (0.0f, 1.0f, 0.0f));
			glm::vec3 at = E (G->vr_dmt_bot)->origin + (G->v_forward * 120.0f);
			bi::traceline (E (G->vr_dmt_bot)->origin, at + (G->v_forward * 24.0f), 1.0f, G->vr_dmt_bot);
			if ((G->trace_fraction == 1.0f) && (bi::pointcontents (at) == qk::CONTENT_EMPTY))
			{
				spot = at;
			}
			y = y + 45.0f;
		}
		qc::VR_Test_Check (float (qvne (spot, glm::vec3 (0.0f, 0.0f, 0.0f))), qstr::a_place_clear_of_walls_120);
		if (qveq (spot, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			qc::VR_DMT_End ();
			return;
		}
		bi::setorigin (G->vr_dmt_grunt, spot);
		G->vr_dmt_grunt.set (&qfields::enemy, G->vr_dmt_bot);
		G->vr_dmt_bad = 0.0f;
		qc::VR_DMT_To (61.0f, 0.0f);
		return;
	}
	G->vr_dmt_bot.set (&qfields::health, qbi::max_ (E (G->vr_dmt_bot)->health, 100.0f));
	F (OFS_RETURN) = qbi::max_ (E (G->vr_dmt_human)->health, 100.0f);
	G->vr_dmt_human.set (&qfields::health, F (OFS_RETURN));
	if ((float)((int)E (E (G->vr_dmt_bot)->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		G->vr_dmt_bad = G->vr_dmt_bad + 1.0f;
	}
	// if(vr_dmt_grunt.health > 0 && vr_dmt_n < VR_DMT_GIVEUP * 4)
	if ((E (G->vr_dmt_grunt)->health > 0.0f) && (G->vr_dmt_n < 864.0f))
	{
		return;
	}
	float t0 = E (G->vr_dmt_grunt)->health <= 0.0f;
	bi::sprintf (qstr::the_bot_kills_the_grunt_its, E (G->vr_dmt_grunt)->health, G->vr_dmt_n);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_dmt_bad == 0.0f;
	bi::sprintf (qstr::the_bot_never_took_a_player, G->vr_dmt_bad);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::dmtest_the_bot_s_s_items, E (G->vr_dmt_bot)->netname.bits (), E (G->vr_dmt_bot)->items).bits ())));
	qc::VR_DMT_End ();
}

// vr_dmrules_test.qc:1368
void VR_DMT_Rewind (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMT_Rewind);
	float b0, n0, b1, n1, b2, n2, t0;
	// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
	qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
	G->vr_dmt_on = ask;
	G->vr_dmt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
	G->vr_dmt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
	G->vr_dmt_pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
	G->vr_dmt_dm = G->deathmatch;
	G->vr_dmt_human = G->world;
	G->vr_dmt_bot = G->world;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		// (a remote one: the scope opens for him)
		t0 = E (p)->ishuman && (E (p)->health > 0.0f) && float (QCPP_ENOT (G->vr_dmt_human));
		if (QI (t0))
		{
			bi::lagcompbegin (Ent (p));
		}
		if (t0 && F (OFS_RETURN))
		{
			bi::lagcompend ();
			G->vr_dmt_human = Ent (p);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	qc::VR_Test_Check (float (G->vr_dmt_human != G->world), qstr::a_remote_human_the_lag_compensation);
	if (G->vr_dmt_human)
	{
		{
			const SelfScope selfScope (G->vr_dmt_human);
			glm::vec3 eye = E (G->self)->origin + E (G->self)->view_ofs;
			b0 = bi::lagcompcount (0.0f);
			n0 = bi::lagcompcount (1.0f);
			qc::FireBulletsImpl (14.0f, glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (0.100000001f, 0.100000001f, 0.0f), eye, 256.0f, 0.0f);
			b1 = bi::lagcompcount (0.0f);
			n1 = bi::lagcompcount (1.0f);
			qc::LightningDamage (eye, eye + glm::vec3 (0.0f, 0.0f, 256.0f), G->self, 0.0f);
			b2 = bi::lagcompcount (0.0f);
			n2 = bi::lagcompcount (1.0f);
		}
		t0 = (b1 - b0) == 1.0f && (n1 - n0) >= 14.0f;
		bi::sprintf (qstr::his_14_pellet_blast_one_rewind, b1 - b0, n1 - n0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (b2 - b1) == 1.0f && (n2 - n1) >= 3.0f;
		bi::sprintf (qstr::his_bolt_one_rewind_g_its, b2 - b1, n2 - n1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	qc::VR_DMT_End ();
}

// vr_dmrules_test.qc:1405
void VR_DMRulesTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMRulesTest_Frame);
	float ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	if (ask == 1.0f)
	{
		qc::VR_DMT_Run (ask);
	}
	if ((ask == 2.0f) || (ask == 3.0f))
	{
		qc::VR_DMT_Parry (ask);
	}
	if ((ask >= 4.0f) && (ask <= 6.0f))
	{
		qc::VR_DMT_Hands (ask);
	}
	if ((ask == 7.0f) || (ask == 8.0f))
	{
		qc::VR_DMT_Loose (ask);
	}
	if ((ask == 9.0f) || (ask == 10.0f))
	{
		qc::VR_DMT_Bots (ask);
	}
	if (ask == 11.0f)
	{
		qc::VR_DMT_Coop (ask);
	}
	if (ask == 12.0f)
	{
		qc::VR_DMT_Rewind (ask);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
