// vr_run_test.cpp -- the game code of QuakeC's vr_run_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_run.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_run_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RT_To = 4574;
constexpr int VR_RT_Resume = 4575;
constexpr int VR_RT_Store = 4576;
constexpr int VR_RT_End = 4577;
constexpr int VR_RT_Mod = 4578;
constexpr int VR_RT_Layout = 4579;
constexpr int VR_RT_Links = 4580;
constexpr int VR_RT_CheckLayout = 4581;
constexpr int VR_RT_Pickups = 4582;
constexpr int VR_RT_Ironman = 4583;
constexpr int VR_RunTest_Frame = 4584;
constexpr int VR_RLT_Blow = 4585;
constexpr int VR_Run_LaunchCheck = 4586;
constexpr int VR_Run_PresetLaunchCheck = 4587;
constexpr int weapon_touch = 835;
constexpr int ammo_touch = 847;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_kind_of_the_table {60875}; // "a kind of the table"
constexpr game::StrImm a_new_run_without_ironman_its {60942}; // "a new run without Ironman: its save not refused"
constexpr game::StrImm a_new_run_without_it_nothing {60907}; // "a new run without it: nothing swapped (%g)"
constexpr game::StrImm a_second_new_run_the_same {60911}; // "a second new run, the same choices: another seed (%g, was..."
constexpr game::StrImm a_third_new_run_another_seed {60920}; // "a third new run: another seed (%g)"
constexpr game::StrImm another_run_s_seed_other_pickups {60895}; // "another run's seed: other pickups on e1m2 (hash %g, the f..."
constexpr game::StrImm anything_goes {57197}; // "anything goes"
constexpr game::StrImm anything_goes_g_items_of_another {60902}; // "anything goes: %g items of another kind"
constexpr game::StrImm back_on_e1m1_in_the_run {60916}; // "back on e1m1 in the run"
constexpr game::StrImm balanced {57198}; // "balanced"
constexpr game::StrImm changelevel_e1m1_nl {60915}; // "changelevel e1m1\n"
constexpr game::StrImm changelevel_e1m2_nl {60890}; // "changelevel e1m2\n"
constexpr game::StrImm changelevel_to_e1m2_after_the_load {60899}; // "changelevel to e1m2 after the load: the saved run's picku..."
constexpr game::StrImm changelevel_to_e1m2_still_balanced {60892}; // "changelevel to e1m2: still Balanced"
constexpr game::StrImm changelevel_to_e1m2_the_run_s {60914}; // "changelevel to e1m2: the run's seed kept (%g)"
constexpr game::StrImm dead_no_death_menu_holds_the {60935}; // "dead: no death menu holds the respawn (no saves to load)"
constexpr game::StrImm e1m1 {56156}; // "e1m1"
constexpr game::StrImm e1m1_again_the_run_s_seed {60884}; // "e1m1 again, the run's seed: the same pickups (hash %g, wa..."
constexpr game::StrImm e1m1_anything_goes_melee_only {60901}; // "e1m1 anything goes, melee only"
constexpr game::StrImm e1m1_balanced {60880}; // "e1m1, Balanced"
constexpr game::StrImm e1m1_balanced_2 {60881}; // "e1m1 balanced"
constexpr game::StrImm e1m1_ironman_on {60929}; // "e1m1, Ironman on"
constexpr game::StrImm e1m2 {60891}; // "e1m2"
constexpr game::StrImm e1m2_balanced {60893}; // "e1m2 balanced"
constexpr game::StrImm e1m2_entered_with_e1m1_s_rocket {60934}; // "e1m2 entered with e1m1's rocket launcher and 50 rockets (%g)"
constexpr game::StrImm e1m2_s_start_loadout_the_rocket {60937}; // "e1m2's start loadout: the rocket launcher, 50 rockets (%g..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm every_weapon_with_a_map_pickup {60882}; // "every weapon with a map pickup classified (its weapons.tx..."
constexpr game::StrImm ironman {60927}; // "ironman"
constexpr game::StrImm killed {56268}; // "killed"
constexpr game::StrImm load_mp_rpk_seed_nl {60921}; // "load mp_rpk_seed\n"
constexpr game::StrImm load_mp_rpk_test_nl {60896}; // "load mp_rpk_test\n"
constexpr game::StrImm melee_only_no_gun_where_there {60903}; // "melee only: no gun where there was none (%g)"
constexpr game::StrImm menu_save_nl {60932}; // "menu_save\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n777 {60878}; // "777"
constexpr game::StrImm of_its_kind_and_tier_ammo {60874}; // "of its kind and tier, ammo of a held or nearby gun"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm run_g_its_seed_g_the {60910}; // "run %g: its seed %g, the map's content seed %g"
constexpr game::StrImm runlaunch_g_of_g_guns_and {60948}; // "runlaunch: %g of %g guns and ammunition refused, melee on..."
constexpr game::StrImm runlaunch_g_pickups_swapped_randomized {60949}; // "runlaunch: %g pickups swapped, randomized pickups %g\n"
constexpr game::StrImm runlaunch_no_player_nl {60945}; // "runlaunch: no player\n"
constexpr game::StrImm runlaunch_s_g_armed_humanoids_g {60951}; // "runlaunch: %s: %g armed humanoids, %g plain grunts and en..."
constexpr game::StrImm runlaunch_s_g_struck_g_of {60950}; // "runlaunch: %s: %g struck, %g of %g guns and ammunition re..."
constexpr game::StrImm runlaunch_s_lost_g_gun_and {60946}; // "runlaunch: %s lost %g (gun) and %g (hand) of a 3 blow, %g..."
constexpr game::StrImm runlaunch_s_lost_g_gun_and_2 {60947}; // "runlaunch: %s lost %g (gun) and %g (hand) of a 3 blow, %g..."
constexpr game::StrImm runpickups {60877}; // "runpickups"
constexpr game::StrImm runtest_step_g_on_s_nl {60944}; // "runtest: step %g on %s\n"
constexpr game::StrImm s_every_swap_s_g_broken {60873}; // "%s: every swap %s (%g broken)"
constexpr game::StrImm s_g_of_g_items_swapped {60872}; // "%s: %g of %g items swapped, %g of them in place (%g kept ..."
constexpr game::StrImm s_its_links_g_with_it {60925}; // "%s: its links (%g, with it %g) and monsters (%g, with it ..."
constexpr game::StrImm s_its_seed_g_content_seed {60918}; // "%s: its seed (%g), content seed (%g), pickups (hash %g, w..."
constexpr game::StrImm s_randomized_pickups_on_g {60922}; // "%s: Randomized Pickups on (%g)"
constexpr game::StrImm s_s {56300}; // "%s %s"
constexpr game::StrImm s_s_at_v_replaced_row {60868}; // "%s: %s at %v replaced row %g (tier %g, ammo mask %g)\n"
constexpr game::StrImm s_the_items_the_map_names {60876}; // "%s: the items the map names or counts kept (%g)"
constexpr game::StrImm s_without_it_nothing_swapped {60924}; // "%s without it: nothing swapped"
constexpr game::StrImm save_mp_iron_test_nl {60930}; // "save mp_iron_test\n"
constexpr game::StrImm save_mp_rpk_seed_nl_changelevel {60913}; // "save mp_rpk_seed\nchangelevel e1m2\n"
constexpr game::StrImm save_mp_rpk_test_nl {60886}; // "save mp_rpk_test\n"
constexpr game::StrImm save_refused_g {60931}; // "save refused (%g)"
constexpr game::StrImm step_g_timed_out {60943}; // "step %g timed out"
constexpr game::StrImm the_first_run_s_save_loaded {60898}; // "the first run's save loaded: its seed back (%g, the other..."
constexpr game::StrImm the_map_s_links_and_monsters {60908}; // "the map's links and monsters as with it on"
constexpr game::StrImm the_map_s_links_as_before {60885}; // "the map's links as before (%g)"
constexpr game::StrImm the_map_s_links_g_and {60904}; // "the map's links (%g) and monsters (%g) as before"
constexpr game::StrImm the_menu_s_save_refused {60933}; // "the menu's Save refused"
constexpr game::StrImm the_respawn_restarted_e1m2_not_a {60936}; // "the respawn restarted e1m2 (not a save's load)"
constexpr game::StrImm the_restarted_e1m2_s_pickups_as {60939}; // "the restarted e1m2's pickups as before the death (the run..."
constexpr game::StrImm the_run_s_choices_kept_ironman {60938}; // "the run's choices kept (Ironman, Randomized Pickups: swap..."
constexpr game::StrImm the_run_s_save_loaded_after {60917}; // "the run's save loaded after another run"
constexpr game::StrImm the_save_loaded_its_pickups_hash {60889}; // "the save loaded: its pickups (hash %g)"
constexpr game::StrImm the_save_loaded_the_run_s {60888}; // "the save loaded: the run's Randomized Pickups back (it wa..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm trigger_counter {57223}; // "trigger_counter"
constexpr game::StrImm vr_ironman_test {52466}; // "vr_ironman_test"
constexpr game::StrImm vr_map_seed_0_nl_vr {60919}; // "vr_map_seed 0\nvr_runpick_pickups 0\n"
constexpr game::StrImm vr_map_seed_1_nl_vr {60909}; // "vr_map_seed -1\nvr_runpick_pickups 1\nvr_run start\nmap e..."
constexpr game::StrImm vr_run_glasscannon {53057}; // "vr_run_glasscannon"
constexpr game::StrImm vr_run_ironman_1_nl_vr {60928}; // "vr_run ironman 1\nvr_run pickups 1\nvr_run glasscannon 1\..."
constexpr game::StrImm vr_run_pickups_0_nl_load {60887}; // "vr_run pickups 0\nload mp_rpk_test\n"
constexpr game::StrImm vr_run_pickups_0_nl_map {60923}; // "vr_run pickups 0\nmap %s\n"
constexpr game::StrImm vr_run_pickups_1_nl_map {60883}; // "vr_run pickups 1\nmap e1m1\n"
constexpr game::StrImm vr_run_pickups_1_nl_vr {60879}; // "vr_run pickups 1\nvr_run meleeonly 0\nvr_run ironman 0\nv..."
constexpr game::StrImm vr_run_pickups_2_nl_vr {60900}; // "vr_run pickups 2\nvr_run meleeonly 1\nvr_run glasscannon ..."
constexpr game::StrImm vr_run_pickups_g_nl {60926}; // "vr_run pickups %g\n"
constexpr game::StrImm vr_run_seed {53063}; // "vr_run_seed"
constexpr game::StrImm vr_run_seed_4242_nl_vr {60894}; // "vr_run_seed 4242\nvr_run pickups 1\nmap e1m2\n"
constexpr game::StrImm vr_run_start_nl_map_e1m1 {60912}; // "vr_run start\nmap e1m1\n"
constexpr game::StrImm vr_run_test_a {53066}; // "vr_run_test_a"
constexpr game::StrImm vr_run_test_b {53067}; // "vr_run_test_b"
constexpr game::StrImm vr_run_test_c {53068}; // "vr_run_test_c"
constexpr game::StrImm vr_run_test_step {53069}; // "vr_run_test_step"
constexpr game::StrImm vr_run_test_tally {53070}; // "vr_run_test_tally"
constexpr game::StrImm vr_runpick_ironman_0_nl_vr {60941}; // "vr_runpick_ironman 0\nvr_runpick_pickups 0\nvr_runpick_gl..."
constexpr game::StrImm vr_runpick_pickups_0_nl_vr {60906}; // "vr_runpick_pickups 0\nvr_runpick_meleeonly 0\nvr_runpick_..."
constexpr game::StrImm vr_runpickups_test {53072}; // "vr_runpickups_test"
constexpr game::StrImm with_glass_cannon_and_melee_only {60905}; // "with Glass Cannon and Melee Only (the axe start): vr_run_..."
constexpr game::StrImm with_glass_cannon_vr_run_check {60940}; // "with Glass Cannon: vr_run_check's game checks"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_run_test.qc:26
void VR_RT_To (float step, float load)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_To);
	bi::cvar_set (qstr::vr_run_test_step, Str (QI (bi::ftos (step).bits ())));
	G->vr_rt_load = load;
	G->vr_rt_frames = 0.0f;
}

// vr_run_test.qc:33
void VR_RT_Resume (Str tag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Resume);
	// (dprint: a broadcast before a map load never reaches the console)
	qc::VR_Test_Begin (tag);
	float t = qbi::cvar_hget (G->cvarh_vr_run_test_tally);
	G->vr_test_pass = qbi::floor (t / 1000.0f);
	G->vr_test_fail = t - (G->vr_test_pass * 1000.0f);
}

// vr_run_test.qc:41
void VR_RT_Store ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Store);
	bi::cvar_set (qstr::vr_run_test_tally, Str (QI (bi::ftos ((G->vr_test_pass * 1000.0f) + G->vr_test_fail).bits ())));
}

// vr_run_test.qc:50
void VR_RT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_End);
	G->vr_test_flags = (float)((int)G->vr_test_flags | (int)qk::VR_TEST_ECHO);
	qc::VR_Test_Verdict ();
	bi::cvar_set (qstr::vr_run_test_tally, qstr::n0);
	qc::VR_RT_To (0.0f, 0.0f);
}

// vr_run_test.qc:57
float VR_RT_Mod (float x, float m)
{
	const FnFrame frame (fnum::VR_RT_Mod);
	// float(float x, float m) VR_RT_Mod = { return x - floor(x / m) * m; };
	return x - (qbi::floor (x / m) * m);
}

// vr_run_test.qc:67
void VR_RT_Layout (float balanced)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Layout);
	float t0;
	G->vr_rt_swapped = 0.0f;
	G->vr_rt_broken = 0.0f;
	G->vr_rt_crossed = 0.0f;
	G->vr_rt_guns = 0.0f;
	G->vr_rt_named = 0.0f;
	G->vr_rt_hash = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->vr_rpk_row < 0.0f)
		{
			if (E (e)->vr_rpk_from != 0.0f)
			{
				G->vr_rt_named = G->vr_rt_named + 1.0f;
			}
		}
		if (!QI (E (e)->vr_rpk_from))
		{
		}
		else
		{
			G->vr_rt_swapped = G->vr_rt_swapped + 1.0f;
			float r0 = E (e)->vr_rpk_from - 1.0f;
			float r = qc::VR_RPK_RowOf (Ent (e));
			if (r < 0.0f)
			{
				G->vr_rt_broken = G->vr_rt_broken + 1.0f;
			}
			else
			{
				qc::VR_RPK_Load (r0);
				float cat0 = G->vr_rpk_cat;
				float tier0 = G->vr_rpk_tier;
				float gun0 = 0.0f;
				if (G->vr_rpk_cat == qk::RPK_WEAPON)
				{
					gun0 = qc::VR_RunMeleeOnly_Refuses (G->vr_rpk_wid);
				}
				qc::VR_RPK_Load (r);
				if (G->vr_rpk_cat != cat0)
				{
					G->vr_rt_crossed = G->vr_rt_crossed + 1.0f;
				}
				if ((G->vr_rpk_cat == qk::RPK_WEAPON) && (!gun0))
				{
					if (qc::VR_RunMeleeOnly_Refuses (G->vr_rpk_wid) != 0.0f)
					{
						G->vr_rt_guns = G->vr_rt_guns + 1.0f;
					}
				}
				if (balanced != 0.0f)
				{
					float ok = 1.0f;
					if (G->vr_rpk_cat != cat0)
					{
						ok = 0.0f;
					}
					if (G->vr_rpk_cat == qk::RPK_ARMOUR)
					{
						if (qbi::fabs (G->vr_rpk_tier - tier0) > 1.0f)
						{
							ok = 0.0f;
						}
					}
					else if (G->vr_rpk_tier != tier0)
					{
						ok = 0.0f;
					}
					if (G->vr_rpk_cat == qk::RPK_AMMO)
					{
						t0 = E (e)->vr_rpk_mask;
						if (!((float)((int)t0 & (int)qc::VR_RPK_AmmoBit (G->vr_rpk_aid))))
						{
							ok = 0.0f;
						}
					}
					if (!QI (ok))
					{
						G->vr_rt_broken = G->vr_rt_broken + 1.0f;
						qc::VR_Test_Print (Str (QI (
						    bi::sprintf (qstr::s_s_at_v_replaced_row,
						                 G->vr_test_tag,
						                 E (e)->classname.bits (),
						                 E (e)->origin,
						                 r0,
						                 tier0,
						                 E (e)->vr_rpk_mask)
						        .bits ())));
					}
				}
				t0 = r + 1.0f;
				float t1 = 1.0f + qc::VR_RT_Mod (qbi::fabs (qbi::rint (E (e)->origin.x)), 997.0f);
				float t2 = 3.0f * qc::VR_RT_Mod (qbi::fabs (qbi::rint (E (e)->origin.y)), 991.0f);
				G->vr_rt_hash = qc::VR_RT_Mod (G->vr_rt_hash + (t0 * (t1 + t2)), 65521.0f);
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}

// vr_run_test.qc:123
float VR_RT_Links ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Links);
	float t1 = F (86140); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (QI (QCPP_SNE (E (e)->target, qstr::empty)))
		{
			int t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
			if (!t)
			{
				n = n + 1.0f;
			}
			else if (QCPP_SEQ (E (t)->classname, qstr::trigger_counter))
			{
				n = n + 1000.0f;
			}
		}
		int t0 = QI (QCPP_SNE (E (e)->killtarget, qstr::empty));
		if (t0)
		{
			t1 = QCPP_ENOT (bi::find (G->world, fld::targetname, E (e)->killtarget).ofs ());
		}
		if (QF (t0) && t1)
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_run_test.qc:140
void VR_RT_CheckLayout (float balanced, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_CheckLayout);
	qc::VR_RT_Layout (balanced);
	float t0 = (G->vr_rt_swapped > 0.0f) && (G->vr_rpk_swapped == G->vr_rt_swapped);
	bi::sprintf (qstr::s_g_of_g_items_swapped, what, G->vr_rpk_swapped, G->vr_rpk_seen, G->vr_rt_swapped, G->vr_rpk_kept);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = !G->vr_rt_broken;
	bi::sprintf (qstr::s_every_swap_s_g_broken,
	             what,
	             balanced != 0.0f ? qstr::of_its_kind_and_tier_ammo.id () : qstr::a_kind_of_the_table.id (),
	             G->vr_rt_broken);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = !G->vr_rt_named;
	bi::sprintf (qstr::s_the_items_the_map_names, what, G->vr_rpk_kept);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_run_test.qc:150
void VR_RT_Pickups ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Pickups);
	float t92;
	float t1;
	float mode, t0, t2, t3;
	[[maybe_unused]] int p;
	int what;
	float step = qbi::cvar_hget (G->cvarh_vr_run_test_step);
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_RT_Resume (qstr::runpickups);
	switch (qcpp_case (step))
	{
		case 1:
			bi::cvar_set (qstr::vr_run_seed, qstr::n777);
			bi::localcmd (qstr::vr_run_pickups_1_nl_vr);
			qc::VR_RT_To (2.0f, 1.0f);
			break;
		case 2:
			qc::VR_Test_Check (float (QCPP_SEQ (G->mapname, qstr::e1m1) &&
			                          (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f)),
			                   qstr::e1m1_balanced);
			qc::VR_RT_CheckLayout (1.0f, qstr::e1m1_balanced_2);
			qc::VR_Test_Check (float (!qc::VR_RPK_Unclassified ()), qstr::every_weapon_with_a_map_pickup);
			bi::cvar_set (qstr::vr_run_test_a, Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
			bi::cvar_set (qstr::vr_run_test_b, Str (QI (bi::ftos (qc::VR_RT_Links ()).bits ())));
			bi::cvar_set (qstr::vr_run_test_c, Str (QI (bi::ftos (G->total_monsters).bits ())));
			bi::localcmd (qstr::vr_run_pickups_1_nl_map);
			qc::VR_RT_To (3.0f, 1.0f);
			break;
		case 3:
			qc::VR_RT_Layout (1.0f);
			t0 = (G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a)) && (G->vr_rt_swapped > 0.0f);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (qstr::e1m1_again_the_run_s_seed, G->vr_rt_hash, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = qc::VR_RT_Links ();
			t0 = t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
			F (OFS_RETURN) = qc::VR_RT_Links ();
			bi::sprintf (qstr::the_map_s_links_as_before, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::save_mp_rpk_test_nl);
			qc::VR_RT_To (4.0f, 0.0f);
			break;
		case 4:
			bi::localcmd (qstr::vr_run_pickups_0_nl_load);
			qc::VR_RT_To (5.0f, 1.0f);
			break;
		case 5:
			qc::VR_RT_Layout (1.0f);
			qc::VR_Test_Check (float (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f), qstr::the_save_loaded_the_run_s);
			t0 = G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (qstr::the_save_loaded_its_pickups_hash, G->vr_rt_hash);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::changelevel_e1m2_nl);
			qc::VR_RT_To (6.0f, 1.0f);
			break;
		case 6:
			qc::VR_Test_Check (float (QCPP_SEQ (G->mapname, qstr::e1m2) &&
			                          (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f)),
			                   qstr::changelevel_to_e1m2_still_balanced);
			qc::VR_RT_CheckLayout (1.0f, qstr::e1m2_balanced);
			bi::cvar_set (qstr::vr_run_test_a, Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
			bi::localcmd (qstr::vr_run_seed_4242_nl_vr);
			qc::VR_RT_To (10.0f, 1.0f);
			break;
		case 10:
			qc::VR_RT_Layout (1.0f);
			t0 = (G->vr_rt_hash != qbi::cvar_hget (G->cvarh_vr_run_test_a)) && (G->vr_rt_swapped > 0.0f);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (qstr::another_run_s_seed_other_pickups, G->vr_rt_hash, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::load_mp_rpk_test_nl);
			qc::VR_RT_To (11.0f, 1.0f);
			break;
		case 11:
			t0 = qbi::cvar_hget (G->cvarh_vr_run_seed) == 777.0f;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
			bi::sprintf (qstr::the_first_run_s_save_loaded, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::changelevel_e1m2_nl);
			qc::VR_RT_To (12.0f, 1.0f);
			break;
		case 12:
			qc::VR_RT_Layout (1.0f);
			t0 = QCPP_SEQ (G->mapname, qstr::e1m2) && (G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (qstr::changelevel_to_e1m2_after_the_load, G->vr_rt_hash, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::vr_run_pickups_2_nl_vr);
			qc::VR_RT_To (7.0f, 1.0f);
			break;
		case 7:
			qc::VR_RT_CheckLayout (0.0f, qstr::e1m1_anything_goes_melee_only);
			t0 = G->vr_rt_crossed > 0.0f;
			bi::sprintf (qstr::anything_goes_g_items_of_another, G->vr_rt_crossed);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = !G->vr_rt_guns;
			bi::sprintf (qstr::melee_only_no_gun_where_there, G->vr_rt_guns);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = qc::VR_RT_Links ();
			t0 = (t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b)) &&
			     (G->total_monsters == qbi::cvar_hget (G->cvarh_vr_run_test_c));
			F (OFS_RETURN) = qc::VR_RT_Links ();
			bi::sprintf (qstr::the_map_s_links_g_and, F (OFS_RETURN), G->total_monsters);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_Run_TestCheck(RUN_SG_NOTHING * 10 + RUN_SM_AXE, 1, 1), "with Glass Cannon and Melee Only (the axe start): vr_run_check's game checks");
			qc::VR_Test_Check (qc::VR_Run_TestCheck (30.0f, 1.0f, 1.0f), qstr::with_glass_cannon_and_melee_only);
			bi::localcmd (qstr::vr_runpick_pickups_0_nl_vr);
			qc::VR_RT_To (8.0f, 1.0f);
			break;
		case 8:
			qc::VR_RT_Layout (0.0f);
			t0 = (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 0.0f) && (!G->vr_rt_swapped) && float (!G->vr_rpk_seen);
			bi::sprintf (qstr::a_new_run_without_it_nothing, G->vr_rt_swapped);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t92 = qc::VR_RT_Links ();
			qc::VR_Test_Check (float ((t92 == qbi::cvar_hget (G->cvarh_vr_run_test_b)) &&
			                          (G->total_monsters == qbi::cvar_hget (G->cvarh_vr_run_test_c))),
			                   qstr::the_map_s_links_and_monsters);
			bi::localcmd (qstr::vr_map_seed_1_nl_vr);
			qc::VR_RT_To (13.0f, 1.0f);
			break;
		default:
			t1 = step == 14.0f;
			if ((step == 13.0f) || t1)
			{
				qc::VR_RT_Layout (1.0f);
				t0 = G->vr_map_content_seed > 0.0f && qbi::cvar_hget (G->cvarh_vr_run_seed) > 0.0f;
				t1 = step - 12.0f;
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
				bi::sprintf (qstr::run_g_its_seed_g_the, t1, F (OFS_RETURN), G->vr_map_content_seed);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				if (step == 14.0f)
				{
					t0 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					t0 = ((t0 != qbi::cvar_hget (G->cvarh_vr_run_test_b)) &&
					      (G->vr_map_content_seed != qbi::cvar_hget (G->cvarh_vr_run_test_c))) &&
					     G->vr_rt_hash != qbi::cvar_hget (G->cvarh_vr_run_test_a);
					t1 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					t2 = qbi::cvar_hget (G->cvarh_vr_run_test_b);
					t3 = qbi::cvar_hget (G->cvarh_vr_run_test_c);
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
					bi::sprintf (qstr::a_second_new_run_the_same, t1, t2, G->vr_map_content_seed, t3, G->vr_rt_hash, F (OFS_RETURN));
					qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				bi::cvar_set (qstr::vr_run_test_a, Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
				bi::cvar_set (qstr::vr_run_test_b, Str (QI (bi::ftos (qbi::cvar_hget (G->cvarh_vr_run_seed)).bits ())));
				bi::cvar_set (qstr::vr_run_test_c, Str (QI (bi::ftos (G->vr_map_content_seed).bits ())));
				if (step == 13.0f)
				{
					bi::localcmd (qstr::vr_run_start_nl_map_e1m1);
					qc::VR_RT_To (14.0f, 1.0f);
				}
				else
				{
					bi::localcmd (qstr::save_mp_rpk_seed_nl_changelevel);
					qc::VR_RT_To (15.0f, 1.0f);
				}
			}
			else if (step == 15.0f)
			{
				t0 = QCPP_SEQ (G->mapname, qstr::e1m2);
				if (QI (t0))
				{
					t1 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					t1 = t1 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
				}
				t0 = t0 && t1;
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
				bi::sprintf (qstr::changelevel_to_e1m2_the_run_s, F (OFS_RETURN));
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				bi::localcmd (qstr::changelevel_e1m1_nl);
				qc::VR_RT_To (16.0f, 1.0f);
			}
			else
			{
				if ((step == 16.0f) || (step == 18.0f))
				{
					qc::VR_RT_Layout (1.0f);
					what = step == 16.0f ? qstr::back_on_e1m1_in_the_run.id () : qstr::the_run_s_save_loaded_after.id ();
					t0 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					t0 = ((t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b)) &&
					      (G->vr_map_content_seed == qbi::cvar_hget (G->cvarh_vr_run_test_c))) &&
					     G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a);
					t1 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
					bi::sprintf (qstr::s_its_seed_g_content_seed, what, t1, G->vr_map_content_seed, G->vr_rt_hash, F (OFS_RETURN));
					qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
					if (step == 16.0f)
					{
						bi::localcmd (qstr::vr_run_start_nl_map_e1m1);
						qc::VR_RT_To (17.0f, 1.0f);
					}
					else
					{
						bi::localcmd (qstr::vr_map_seed_0_nl_vr);
						qc::VR_RT_End ();
					}
				}
				else
				{
					switch (qcpp_case (step))
					{
						case 17:
							t0 = qbi::cvar_hget (G->cvarh_vr_run_seed);
							t0 = t0 != qbi::cvar_hget (G->cvarh_vr_run_test_b);
							F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
							bi::sprintf (qstr::a_third_new_run_another_seed, F (OFS_RETURN));
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							bi::localcmd (qstr::load_mp_rpk_seed_nl);
							qc::VR_RT_To (18.0f, 1.0f);
							break;
						case 50:
							mode = qbi::cvar_hget (G->cvarh_vr_run_pickups);
							t0 = mode > 0.0f;
							bi::sprintf (qstr::s_randomized_pickups_on_g, G->mapname, mode);
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							t0 = mode == 1.0f;
							bi::sprintf (qstr::s_s,
							             G->mapname,
							             mode == 1.0f ? qstr::balanced.id () : qstr::anything_goes.id ());
							qc::VR_RT_CheckLayout (t0, Str (QI (F (OFS_RETURN))));
							bi::cvar_set (qstr::vr_run_test_a, Str (QI (bi::ftos (mode).bits ())));
							bi::cvar_set (qstr::vr_run_test_b, Str (QI (bi::ftos (qc::VR_RT_Links ()).bits ())));
							bi::cvar_set (qstr::vr_run_test_c, Str (QI (bi::ftos (G->total_monsters).bits ())));
							bi::localcmd (bi::sprintf (qstr::vr_run_pickups_0_nl_map, G->mapname));
							qc::VR_RT_To (51.0f, 1.0f);
							break;
						case 51:
							t0 = !G->vr_rpk_seen;
							bi::sprintf (qstr::s_without_it_nothing_swapped, G->mapname);
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							t0 = qc::VR_RT_Links ();
							t0 = t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b) &&
							     G->total_monsters == qbi::cvar_hget (G->cvarh_vr_run_test_c);
							t1 = qc::VR_RT_Links ();
							t2 = qbi::cvar_hget (G->cvarh_vr_run_test_b);
							F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_c);
							bi::sprintf (qstr::s_its_links_g_with_it, G->mapname, t1, t2, G->total_monsters, F (OFS_RETURN));
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							bi::localcmd (bi::sprintf (qstr::vr_run_pickups_g_nl, qbi::cvar_hget (G->cvarh_vr_run_test_a)));
							qc::VR_RT_End ();
							break;
					}
				}
			}
			break;
	}
	qc::VR_RT_Store ();
}

// vr_run_test.qc:339
void VR_RT_Ironman ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Ironman);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float t0;
	float step = qbi::cvar_hget (G->cvarh_vr_run_test_step);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_RT_Resume (qstr::ironman);
	float refused = qbi::cvar_hget (G->cvarh_vr_ironman_refused);
	switch (qcpp_case (step))
	{
		case 20:
			bi::cvar_set (qstr::vr_run_test_a, Str (QI (bi::ftos (refused).bits ())));
			bi::localcmd (qstr::vr_run_ironman_1_nl_vr);
			qc::VR_RT_To (21.0f, 1.0f);
			break;
		case 21:
			qc::VR_Test_Check (float ((qbi::cvar_hget (G->cvarh_vr_run_ironman) == 1.0f) &&
			                          QCPP_SEQ (G->mapname, qstr::e1m1)),
			                   qstr::e1m1_ironman_on);
			Ent (p).set (&qfields::items, (float)((int)E (p)->items | (int)qk::IT_ROCKET_LAUNCHER));
			Ent (p).set (&qfields::ammo_rockets, 50.0f);
			bi::localcmd (qstr::save_mp_iron_test_nl);
			qc::VR_RT_To (22.0f, 0.0f);
			break;
		case 22:
			t0 = qbi::cvar_hget (G->cvarh_vr_run_test_a) + 1.0f;
			t0 = refused == t0;
			bi::sprintf (qstr::save_refused_g, refused);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::menu_save_nl);
			qc::VR_RT_To (23.0f, 0.0f);
			break;
		case 23:
			qc::VR_Test_Check (float (refused == (qbi::cvar_hget (G->cvarh_vr_run_test_a) + 2.0f)),
			                   qstr::the_menu_s_save_refused);
			bi::localcmd (qstr::changelevel_e1m2_nl);
			qc::VR_RT_To (24.0f, 1.0f);
			break;
		case 24:
			t0 = QCPP_SEQ (G->mapname, qstr::e1m2) && (float)((int)E (p)->items & (int)qk::IT_ROCKET_LAUNCHER) &&
			     (E (p)->ammo_rockets == 50.0f);
			bi::sprintf (qstr::e1m2_entered_with_e1m1_s_rocket, E (p)->ammo_rockets);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::cvar_set (qstr::vr_run_test_b, Str (QI (bi::ftos (E (p)->health).bits ())));
			qc::VR_RT_Layout (1.0f);
			bi::cvar_set (qstr::vr_run_test_c, Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
			Ent (p).set (&qfields::items, (float)((int)E (p)->items | (int)qk::IT_GRENADE_LAUNCHER));
			Ent (p).set (&qfields::ammo_rockets, 7.0f);
			qc::T_Damage (Ent (p), G->world, G->world, 5000.0f);
			qc::VR_Test_Check (float (E (p)->health <= 0.0f), qstr::killed);
			qc::VR_RT_To (25.0f, 0.0f);
			break;
		case 25:
			// (its death's frames: the respawn waits for them as Quake's does)
			if (E (p)->deadflag < qk::DEAD_DEAD)
			{
				return;
			}
			qc::VR_Test_Check (float (!G->vr_death_menu_hold), qstr::dead_no_death_menu_holds_the);
			{
				const SelfScope selfScope {Ent (p)};
				qc::respawn ();
			}
			qc::VR_RT_To (26.0f, 1.0f);
			break;
		case 26:
			t0 = QCPP_SEQ (G->mapname, qstr::e1m2);
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_ironman_refused);
				t1 = t1 == (qbi::cvar_hget (G->cvarh_vr_run_test_a) + 2.0f);
			}
			qc::VR_Test_Check (float (t0 && t1), qstr::the_respawn_restarted_e1m2_not_a);
			t0 = (float)((int)E (p)->items & (int)qk::IT_ROCKET_LAUNCHER);
			t1 = (t0 != 0.0f) && !(float)((int)E (p)->items & (int)qk::IT_GRENADE_LAUNCHER);
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (p)->ammo_rockets == 50.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (p)->health;
				t1 = t1 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
			}
			t0 = t0 && t1;
			bi::sprintf (qstr::e1m2_s_start_loadout_the_rocket, E (p)->ammo_rockets, E (p)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float ((qbi::cvar_hget (G->cvarh_vr_run_ironman) == 1.0f) &&
			                          (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f) && (G->vr_rpk_swapped > 0.0f)),
			                   qstr::the_run_s_choices_kept_ironman);
			qc::VR_RT_Layout (1.0f);
			t0 = G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_c);
			bi::sprintf (qstr::the_restarted_e1m2_s_pickups_as, G->vr_rt_hash);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (qc::VR_Run_TestCheck (0.0f, 1.0f, 0.0f), qstr::with_glass_cannon_vr_run_check);
			bi::localcmd (qstr::vr_runpick_ironman_0_nl_vr);
			qc::VR_RT_To (27.0f, 0.0f);
			break;
		case 27:
			t0 = !qbi::cvar_hget (G->cvarh_vr_run_ironman);
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_run_test_a) + 2.0f;
				t1 = refused == t1;
			}
			qc::VR_Test_Check (float (t0 && t1), qstr::a_new_run_without_ironman_its);
			qc::VR_RT_End ();
			break;
	}
	qc::VR_RT_Store ();
}

// vr_run_test.qc:422
void VR_RunTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunTest_Frame);
	float ternary, ternary_77502;
	int ternary_77505;
	float ask = qbi::cvar_hget (G->cvarh_vr_runpickups_test);
	float iron = qbi::cvar_hget (G->cvarh_vr_ironman_test);
	if (ask || iron)
	{
		bi::cvar_set (qstr::vr_runpickups_test, qstr::n0);
		bi::cvar_set (qstr::vr_ironman_test, qstr::n0);
		bi::cvar_set (qstr::vr_run_test_tally, qstr::n0);
		if (iron != 0.0f)
		{
			ternary = 20.0f;
		}
		else
		{
			if (ask == 2.0f)
			{
				ternary_77502 = 50.0f;
			}
			else
			{
				ternary_77502 = 1.0f;
			}
			ternary = ternary_77502;
		}
		qc::VR_RT_To (ternary, 0.0f);
		return;
	}
	float step = qbi::cvar_hget (G->cvarh_vr_run_test_step);
	if (!QI (step))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	G->vr_rt_frames = G->vr_rt_frames + 1.0f;
	if (G->vr_rt_frames > qk::VR_RT_GIVEUP)
	{
		if ((step >= 20.0f) && (step < 50.0f))
		{
			ternary_77505 = qstr::ironman.id ();
		}
		else
		{
			ternary_77505 = qstr::runpickups.id ();
		}
		qc::VR_RT_Resume (Str (ternary_77505));
		bi::sprintf (qstr::step_g_timed_out, step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_RT_End ();
		return;
	}
	if ((G->vr_rt_load || QCPP_ENOT (p)) || ((E (p)->health <= 0.0f) && (step != 25.0f)))
	{
		// (the map asked for not loaded yet, or its player not in)
		return;
	}
	if (step != 25.0f)
	{
		bi::dprint (bi::sprintf (qstr::runtest_step_g_on_s_nl, step, G->mapname));
	}
	if ((step >= 20.0f) && (step < 50.0f))
	{
		qc::VR_RT_Ironman ();
		return;
	}
	qc::VR_RT_Pickups ();
}

// vr_run_test.qc:460
float VR_RLT_Blow (Ent e, Ent p, float dmg, float how, float run)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RLT_Blow);
	float ternary, ternary_77511;
	float dummy = qc::VR_IsDummy (e);
	if (dummy != 0.0f)
	{
		ternary = E (e)->vr_dummy_hp;
	}
	else
	{
		ternary = E (e)->health;
	}
	float h0 = ternary;
	float savedHealth = E (e)->health;
	float glass = qbi::cvar_hget (G->cvarh_vr_run_glasscannon);
	if (!QI (run))
	{
		bi::cvar_set (qstr::vr_run_glasscannon, qstr::n0);
	}
	// (as the player's own blow: AD's T_Damage writes to self)
	{
		const SelfScope selfScope (p);
		if (how != 0.0f)
		{
			qc::T_Damage_VRMelee (e, p, p, dmg);
		}
		else
		{
			qc::T_Damage (e, p, p, dmg);
		}
	}
	bi::cvar_set (qstr::vr_run_glasscannon, Str (QI (bi::ftos (glass).bits ())));
	if (dummy != 0.0f)
	{
		ternary_77511 = E (e)->vr_dummy_hp;
	}
	else
	{
		ternary_77511 = E (e)->health;
	}
	float lost = h0 - ternary_77511;
	if (dummy != 0.0f)
	{
		e.set (&qfields::vr_dummy_hp, h0);
		return lost;
	}
	e.set (&qfields::health, savedHealth);
	return lost;
}

// vr_run_test.qc:484
float VR_Run_LaunchCheck (float w, float gm, float en)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_LaunchCheck);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		bi::bprint (qstr::runlaunch_no_player_nl);
		return 0.0f;
	}
	float g_ = (float)((int)gm & (int)1.0f);
	float m = (float)((int)gm & (int)2.0f) != 0.0f ? 1.0f : 0.0f;
	float count = en - (qbi::floor (en / 3.0f) * 3.0f);
	float random = qbi::floor (en / 3.0f) - (qbi::floor (en / 9.0f) * 3.0f);
	float pickups = qbi::floor (en / 9.0f);
	float ok = 1.0f;
	if ((float)((int)gm & (int)4.0f) != 0.0f)
	{
		ok = qc::VR_Run_TestCheck (w, g_, m);
	}
	float want = g_ != 0.0f ? 2.0f : 1.0f;
	float blows = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	float monster = 0.0f;
	float refused = 0.0f;
	float looked = 0.0f;
	while (frame.turn () && e)
	{
		float strike = float (((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 20.0f)) &&
		                      !E (e)->armorvalue) &&
		               E (e)->takedamage;
		float a0 = 0.0f;
		float b0 = 0.0f;
		if (strike && (qc::VR_IsDummy (Ent (e)) || !monster))
		{
			a0 = qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 0.0f, 0.0f);
			b0 = qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 1.0f, 0.0f);
			float t1 = b0 > 0.0f;
			strike = (a0 > 0.0f) && t1 && (qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 0.0f, 0.0f) == a0) &&
			         (qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 1.0f, 0.0f) == b0);
		}
		if (strike && (qc::VR_IsDummy (Ent (e)) || !monster))
		{
			float a = qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 0.0f, 1.0f);
			float b = qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 1.0f, 1.0f);
			blows = blows + 1.0f;
			if ((a0 <= 0.0f) || (b0 <= 0.0f) || (a != (a0 * want)) || (b != (b0 * want)))
			{
				ok = 0.0f;
				bi::bprint (bi::sprintf (qstr::runlaunch_s_lost_g_gun_and, E (e)->classname.bits (), a, b, a0, b0, g_));
			}
			else
			{
				bi::dprint (bi::sprintf (qstr::runlaunch_s_lost_g_gun_and_2, E (e)->classname.bits (), a, b, a0, b0));
			}
			if (!QI (qc::VR_IsDummy (Ent (e))))
			{
				monster = 1.0f;
			}
		}
		float gun = (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) ||
		             (E (e)->handtouch == game::Fn (fnum::weapon_touch))) &&
		            qc::VR_RunMeleeOnly_IsGun (E (e)->weapon);
		if (gun || (E (e)->handtouch == game::Fn (fnum::ammo_touch)) || (E (e)->touch == game::Fn (fnum::ammo_touch)))
		{
			looked = looked + 1.0f;
			if (qc::VR_Run_RefusesEnt (Ent (e)) != 0.0f)
			{
				refused = refused + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (refused != (m != 0.0f ? looked : 0.0f))
	{
		ok = 0.0f;
		bi::bprint (bi::sprintf (qstr::runlaunch_g_of_g_guns_and, refused, looked, m));
	}
	if (QCPP_SEQ (G->mapname, qstr::e1m1))
	{
		if (!QI (qc::VR_Run_EnemiesCheck (count, random)))
		{
			ok = 0.0f;
		}
		if ((G->vr_rpk_swapped > 0.0f) != (pickups > 0.0f))
		{
			ok = 0.0f;
			bi::bprint (bi::sprintf (qstr::runlaunch_g_pickups_swapped_randomized, G->vr_rpk_swapped, pickups));
		}
	}
	bi::dprint (bi::sprintf (qstr::runlaunch_s_g_struck_g_of, G->mapname, blows, refused, looked, G->vr_rpk_swapped));
	return ok;
}

// vr_run_test.qc:566
float VR_Run_PresetLaunchCheck (float armed, float reload, float grunts)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_PresetLaunchCheck);
	float t1 = F (86140); // (read before written on a path: the VM's slot)
	float ok;
	float ag = 0.0f;
	float plain = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		// (the firing range's training dummy: never armed)
		float t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t1 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !qc::VR_IsDummy (Ent (e));
		}
		if (t0 && t1)
		{
			if (E (e)->vr_ag != 0.0f)
			{
				ag = ag + 1.0f;
			}
			else
			{
				t0 = QCPP_SEQ (E (e)->classname, qstr::monster_army);
				if (!QI (t0))
				{
					t1 = QCPP_SEQ (E (e)->classname, qstr::monster_enforcer);
				}
				if (t0 || t1)
				{
					plain = plain + 1.0f;
				}
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	float modes = 0.0f;
	float wid = 1.0f;
	while (frame.turn () && (wid <= 40.0f))
	{
		modes = modes + qc::VR_Reload_ModeOf (wid);
		wid = wid + 1.0f;
	}
	float shot = qc::VR_Reload_ModeOf (WID_SHOTGUN);
	if (armed != 0.0f)
	{
		ok = plain == 0.0f && ((!grunts) || (ag > 0.0f));
	}
	else
	{
		ok = ag == 0.0f && ((!grunts) || (plain > 0.0f));
	}
	if (reload == 0.0f)
	{
		ok = ok && (modes == 0.0f);
	}
	else if (reload == 1.0f)
	{
		ok = ok && (shot != 0.0f);
	}
	if (!QI (ok))
	{
		bi::bprint (bi::sprintf (qstr::runlaunch_s_g_armed_humanoids_g, G->mapname, ag, plain, armed, modes, shot, reload));
	}
	return ok;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
