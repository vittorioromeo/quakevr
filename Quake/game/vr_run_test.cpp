// vr_run_test.cpp -- the game code of QuakeC's vr_run_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_run_test.h"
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
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// cvar_set("vr_run_test_step", ftos(step));
	bi::cvar_set (qstr::vr_run_test_step, Str (QI (bi::ftos (step).bits ())));
	// vr_rt_load = load;
	G->vr_rt_load = load;
	// vr_rt_frames = 0;
	G->vr_rt_frames = 0.0f;
	// };
}

// vr_run_test.qc:33
void VR_RT_Resume (Str tag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Resume);
	float t;
	// VR_Test_Begin(tag); // (dprint: a broadcast before a map load never reaches the console)
	qc::VR_Test_Begin (tag);
	// float t = cvar_hget(cvarh_vr_run_test_tally);
	t = qbi::cvar_hget (G->cvarh_vr_run_test_tally);
	// vr_test_pass = floor(t / 1000);
	G->vr_test_pass = qbi::floor (t / 1000.0f);
	// vr_test_fail = t - vr_test_pass * 1000;
	G->vr_test_fail = t - (G->vr_test_pass * 1000.0f);
	// };
}

// vr_run_test.qc:41
void VR_RT_Store ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Store);
	// cvar_set("vr_run_test_tally", ftos(vr_test_pass * 1000 + vr_test_fail));
	bi::cvar_set (qstr::vr_run_test_tally, Str (QI (bi::ftos ((G->vr_test_pass * 1000.0f) + G->vr_test_fail).bits ())));
	// };
}

// vr_run_test.qc:50
void VR_RT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_End);
	// vr_test_flags = vr_test_flags | VR_TEST_ECHO;
	G->vr_test_flags = (float)((int)G->vr_test_flags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// cvar_set("vr_run_test_tally", "0");
	bi::cvar_set (qstr::vr_run_test_tally, qstr::n0);
	// VR_RT_To(0, FALSE);
	qc::VR_RT_To (0.0f, G->cVR_OffHand);
	// };
}

// vr_run_test.qc:57
float VR_RT_Mod (float x, float m)
{
	const FnFrame frame (fnum::VR_RT_Mod);
	float t0;
	// float(float x, float m) VR_RT_Mod = { return x - floor(x / m) * m; };
	t0 = qbi::floor (x / m) * m;
	return x - t0;
}

// vr_run_test.qc:67
void VR_RT_Layout (float balanced)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Layout);
	float r0, r, cat0, tier0, gun0, ok, t0, t1, t2;
	int e;
	// vr_rt_swapped = 0;
	G->vr_rt_swapped = 0.0f;
	// vr_rt_broken = 0;
	G->vr_rt_broken = 0.0f;
	// vr_rt_crossed = 0;
	G->vr_rt_crossed = 0.0f;
	// vr_rt_guns = 0;
	G->vr_rt_guns = 0.0f;
	// vr_rt_named = 0;
	G->vr_rt_named = 0.0f;
	// vr_rt_hash = 0;
	G->vr_rt_hash = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_rpk_row < 0)
		if (E (e)->vr_rpk_row < 0.0f)
		{
			// if(e.vr_rpk_from) vr_rt_named++;
			if (E (e)->vr_rpk_from != 0.0f)
			{
				G->vr_rt_named = G->vr_rt_named + 1.0f;
			}
			// if(!(e.vr_rpk_from)) continue;
		}
		if (!QI (E (e)->vr_rpk_from))
		{
			// vr_rt_swapped++;
		}
		else
		{
			G->vr_rt_swapped = G->vr_rt_swapped + 1.0f;
			// float r0 = e.vr_rpk_from - 1;
			r0 = E (e)->vr_rpk_from - 1.0f;
			// float r = VR_RPK_RowOf(e);
			r = qc::VR_RPK_RowOf (Ent (e));
			// if(r < 0) { vr_rt_broken++; continue; }
			if (r < 0.0f)
			{
				G->vr_rt_broken = G->vr_rt_broken + 1.0f;
				// VR_RPK_Load(r0);
			}
			else
			{
				qc::VR_RPK_Load (r0);
				// float cat0 = vr_rpk_cat;
				cat0 = G->vr_rpk_cat;
				// float tier0 = vr_rpk_tier;
				tier0 = G->vr_rpk_tier;
				// float gun0 = FALSE;
				gun0 = 0.0f;
				// if(vr_rpk_cat == RPK_WEAPON) gun0 = VR_RunMeleeOnly_Refuses(vr_rpk_wid);
				if (G->vr_rpk_cat == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
				{
					gun0 = qc::VR_RunMeleeOnly_Refuses (G->vr_rpk_wid);
				}
				// VR_RPK_Load(r);
				qc::VR_RPK_Load (r);
				// if(vr_rpk_cat != cat0) vr_rt_crossed++;
				if (G->vr_rpk_cat != cat0)
				{
					G->vr_rt_crossed = G->vr_rt_crossed + 1.0f;
				}
				// if(vr_rpk_cat == RPK_WEAPON && !gun0)
				if ((G->vr_rpk_cat == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (!gun0))
				{
					// if(VR_RunMeleeOnly_Refuses(vr_rpk_wid)) vr_rt_guns++;
					t0 = qc::VR_RunMeleeOnly_Refuses (G->vr_rpk_wid) != 0.0f;
					if (QI (t0))
					{
						G->vr_rt_guns = G->vr_rt_guns + 1.0f;
					}
					// if(balanced)
				}
				if (balanced != 0.0f)
				{
					// float ok = TRUE;
					ok = G->TRUE_;
					// if(vr_rpk_cat != cat0) ok = FALSE;
					if (G->vr_rpk_cat != cat0)
					{
						ok = G->cVR_OffHand;
					}
					// if(vr_rpk_cat == RPK_ARMOUR)
					if (G->vr_rpk_cat == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
					{
						// if(fabs(vr_rpk_tier - tier0) > 1) ok = FALSE;
						t0 = qbi::fabs (G->vr_rpk_tier - tier0) > 1.0f;
						if (QI (t0))
						{
							ok = G->cVR_OffHand;
						}
						// else if(vr_rpk_tier != tier0) ok = FALSE;
					}
					else if (G->vr_rpk_tier != tier0)
					{
						ok = G->cVR_OffHand;
					}
					// if(vr_rpk_cat == RPK_AMMO)
					if (G->vr_rpk_cat == G->TRUE_)
					{
						// if(!(e.vr_rpk_mask & VR_RPK_AmmoBit(vr_rpk_aid))) ok = FALSE;
						t0 = E (e)->vr_rpk_mask;
						t0 = (float)((int)t0 & (int)qc::VR_RPK_AmmoBit (G->vr_rpk_aid));
						if (!QI (t0))
						{
							ok = G->cVR_OffHand;
						}
						// if(!ok)
					}
					if (!QI (ok))
					{
						// vr_rt_broken++;
						G->vr_rt_broken = G->vr_rt_broken + 1.0f;
						// e.origin, r0, tier0, e.vr_rpk_mask));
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
					// vr_rt_hash = VR_RT_Mod(vr_rt_hash + (r + 1) * (1 + VR_RT_Mod(fabs(rint(e.origin_x)), 997) +
				}
				t0 = r + 1.0f;
				t1 = 1.0f + qc::VR_RT_Mod (qbi::fabs (qbi::rint (E (e)->origin.x)), 997.0f);
				// 3 * VR_RT_Mod(fabs(rint(e.origin_y)), 991)), 65521);
				t2 = 3.0f * qc::VR_RT_Mod (qbi::fabs (qbi::rint (E (e)->origin.y)), 991.0f);
				G->vr_rt_hash = qc::VR_RT_Mod (G->vr_rt_hash + (t0 * (t1 + t2)), 65521.0f);
				// }
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// };
}

// vr_run_test.qc:123
float VR_RT_Links ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Links);
	float t1 = F (86140); // (read before written on a path: the VM's slot)
	float n;
	int e, t, t0;
	// float n = 0;
	n = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.target != "")
		if (QI (QCPP_SNE (E (e)->target, qstr::empty)))
		{
			// entity t = find(world, targetname, e.target);
			t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
			// if(!t) n++;
			if (!t)
			{
				n = n + 1.0f;
				// else if(t.classname == "trigger_counter") n += 1000;
			}
			else if (QCPP_SEQ (E (t)->classname, qstr::trigger_counter))
			{
				n = n + 1000.0f;
			}
			// if(e.killtarget != "" && !find(world, targetname, e.killtarget)) n++;
		}
		t0 = QI (QCPP_SNE (E (e)->killtarget, qstr::empty));
		if (t0)
		{
			t1 = QCPP_ENOT (bi::find (G->world, fld::targetname, E (e)->killtarget).ofs ());
		}
		if (QF (t0) && t1)
		{
			n = n + 1.0f;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return n;
	return n;
}

// vr_run_test.qc:140
void VR_RT_CheckLayout (float balanced, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_CheckLayout);
	float t0;
	int ternary;
	// VR_RT_Layout(balanced);
	qc::VR_RT_Layout (balanced);
	// VR_Test_Check(vr_rt_swapped > 0 && vr_rpk_swapped == vr_rt_swapped, sprintf("%s: %g of %g items swapped, %g of them "
	t0 = (G->vr_rt_swapped > 0.0f) && (G->vr_rpk_swapped == G->vr_rt_swapped);
	// "in place (%g kept for the map)", what, vr_rpk_swapped, vr_rpk_seen, vr_rt_swapped, vr_rpk_kept));
	bi::sprintf (qstr::s_g_of_g_items_swapped, what, G->vr_rpk_swapped, G->vr_rpk_seen, G->vr_rt_swapped, G->vr_rpk_kept);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(!vr_rt_broken, sprintf("%s: every swap %s (%g broken)", what,
	t0 = !G->vr_rt_broken;
	// balanced ? "of its kind and tier, ammo of a held or nearby gun" : "a kind of the table", vr_rt_broken));
	if (balanced != 0.0f)
	{
		ternary = qstr::of_its_kind_and_tier_ammo.id ();
	}
	else
	{
		ternary = qstr::a_kind_of_the_table.id ();
	}
	bi::sprintf (qstr::s_every_swap_s_g_broken, what, ternary, G->vr_rt_broken);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(!vr_rt_named, sprintf("%s: the items the map names or counts kept (%g)", what, vr_rpk_kept));
	t0 = !G->vr_rt_named;
	bi::sprintf (qstr::s_the_items_the_map_names, what, G->vr_rpk_kept);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_run_test.qc:150
void VR_RT_Pickups ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Pickups);
	float t1 = F (77506); // (read before written on a path: the VM's slot)
	float step, mode, t0, t2, t3;
	[[maybe_unused]] int p;
	int what, ternary, ternary_77504;
	// float step = cvar_hget(cvarh_vr_run_test_step);
	step = qbi::cvar_hget (G->cvarh_vr_run_test_step);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_RT_Resume("runpickups");
	qc::VR_RT_Resume (qstr::runpickups);
	// if(step == 1)
	switch (qcpp_case (step))
	{
		case 1:
			// cvar_set("vr_run_seed", "777");
			bi::cvar_set (qstr::vr_run_seed, qstr::n777);
			// localcmd("vr_run pickups 1\nvr_run meleeonly 0\nvr_run ironman 0\nvr_run glasscannon 0\nmap e1m1\n");
			bi::localcmd (qstr::vr_run_pickups_1_nl_vr);
			// VR_RT_To(2, TRUE);
			qc::VR_RT_To (2.0f, G->TRUE_);
			// else if(step == 2)
			break;
		case 2:
			// VR_Test_Check(mapname == "e1m1" && cvar_hget(cvarh_vr_run_pickups) == 1, "e1m1, Balanced");
			t0 = QCPP_SEQ (G->mapname, qstr::e1m1);
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f;
			}
			qc::VR_Test_Check (float (t0 && t1), qstr::e1m1_balanced);
			// VR_RT_CheckLayout(TRUE, "e1m1 balanced");
			qc::VR_RT_CheckLayout (G->TRUE_, qstr::e1m1_balanced_2);
			// VR_Test_Check(!VR_RPK_Unclassified(), "every weapon with a map pickup classified (its weapons.txt pickup_tier)");
			qc::VR_Test_Check (float (!qc::VR_RPK_Unclassified ()), qstr::every_weapon_with_a_map_pickup);
			// cvar_set("vr_run_test_a", ftos(vr_rt_hash));
			bi::cvar_set (qstr::vr_run_test_a, Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
			// cvar_set("vr_run_test_b", ftos(VR_RT_Links()));
			bi::cvar_set (qstr::vr_run_test_b, Str (QI (bi::ftos (qc::VR_RT_Links ()).bits ())));
			// cvar_set("vr_run_test_c", ftos(total_monsters));
			bi::cvar_set (qstr::vr_run_test_c, Str (QI (bi::ftos (G->total_monsters).bits ())));
			// localcmd("vr_run pickups 1\nmap e1m1\n");
			bi::localcmd (qstr::vr_run_pickups_1_nl_map);
			// VR_RT_To(3, TRUE);
			qc::VR_RT_To (3.0f, G->TRUE_);
			// else if(step == 3)
			break;
		case 3:
			// VR_RT_Layout(TRUE);
			qc::VR_RT_Layout (G->TRUE_);
			// VR_Test_Check(vr_rt_hash == cvar_hget(cvarh_vr_run_test_a) && vr_rt_swapped > 0,
			t0 = (G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a)) && (G->vr_rt_swapped > 0.0f);
			// sprintf("e1m1 again, the run's seed: the same pickups (hash %g, was %g)", vr_rt_hash, cvar_hget(cvarh_vr_run_test_a)));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (qstr::e1m1_again_the_run_s_seed, G->vr_rt_hash, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_RT_Links() == cvar_hget(cvarh_vr_run_test_b), sprintf("the map's links as before (%g)", VR_RT_Links()));
			F (OFS_RETURN) = qc::VR_RT_Links ();
			t0 = F (OFS_RETURN);
			t0 = t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
			F (OFS_RETURN) = qc::VR_RT_Links ();
			bi::sprintf (qstr::the_map_s_links_as_before, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// localcmd("save mp_rpk_test\n");
			bi::localcmd (qstr::save_mp_rpk_test_nl);
			// VR_RT_To(4, FALSE);
			qc::VR_RT_To (4.0f, G->cVR_OffHand);
			// else if(step == 4)
			break;
		case 4:
			// localcmd("vr_run pickups 0\nload mp_rpk_test\n");
			bi::localcmd (qstr::vr_run_pickups_0_nl_load);
			// VR_RT_To(5, TRUE);
			qc::VR_RT_To (5.0f, G->TRUE_);
			// else if(step == 5)
			break;
		case 5:
			// VR_RT_Layout(TRUE);
			qc::VR_RT_Layout (G->TRUE_);
			// VR_Test_Check(cvar_hget(cvarh_vr_run_pickups) == 1, "the save loaded: the run's Randomized Pickups back (it was set off)");
			qc::VR_Test_Check (float (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f), qstr::the_save_loaded_the_run_s);
			// VR_Test_Check(vr_rt_hash == cvar_hget(cvarh_vr_run_test_a), sprintf("the save loaded: its pickups (hash %g)", vr_rt_hash));
			t0 = G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (qstr::the_save_loaded_its_pickups_hash, G->vr_rt_hash);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// localcmd("changelevel e1m2\n");
			bi::localcmd (qstr::changelevel_e1m2_nl);
			// VR_RT_To(6, TRUE);
			qc::VR_RT_To (6.0f, G->TRUE_);
			// else if(step == 6)
			break;
		case 6:
			// VR_Test_Check(mapname == "e1m2" && cvar_hget(cvarh_vr_run_pickups) == 1, "changelevel to e1m2: still Balanced");
			t0 = QCPP_SEQ (G->mapname, qstr::e1m2);
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f;
			}
			qc::VR_Test_Check (float (t0 && t1), qstr::changelevel_to_e1m2_still_balanced);
			// VR_RT_CheckLayout(TRUE, "e1m2 balanced");
			qc::VR_RT_CheckLayout (G->TRUE_, qstr::e1m2_balanced);
			// cvar_set("vr_run_test_a", ftos(vr_rt_hash));
			bi::cvar_set (qstr::vr_run_test_a, Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
			// localcmd("vr_run_seed 4242\nvr_run pickups 1\nmap e1m2\n");
			bi::localcmd (qstr::vr_run_seed_4242_nl_vr);
			// VR_RT_To(10, TRUE);
			qc::VR_RT_To (10.0f, G->TRUE_);
			// else if(step == 10)
			break;
		case 10:
			// VR_RT_Layout(TRUE);
			qc::VR_RT_Layout (G->TRUE_);
			// VR_Test_Check(vr_rt_hash != cvar_hget(cvarh_vr_run_test_a) && vr_rt_swapped > 0,
			t0 = (G->vr_rt_hash != qbi::cvar_hget (G->cvarh_vr_run_test_a)) && (G->vr_rt_swapped > 0.0f);
			// cvar_hget(cvarh_vr_run_test_a)));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (qstr::another_run_s_seed_other_pickups, G->vr_rt_hash, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// localcmd("load mp_rpk_test\n");
			bi::localcmd (qstr::load_mp_rpk_test_nl);
			// VR_RT_To(11, TRUE);
			qc::VR_RT_To (11.0f, G->TRUE_);
			// else if(step == 11)
			break;
		case 11:
			// VR_Test_Check(cvar_hget(cvarh_vr_run_seed) == 777,
			t0 = qbi::cvar_hget (G->cvarh_vr_run_seed) == 777.0f;
			// sprintf("the first run's save loaded: its seed back (%g, the other run's 4242)", cvar_hget(cvarh_vr_run_seed)));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
			bi::sprintf (qstr::the_first_run_s_save_loaded, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// localcmd("changelevel e1m2\n");
			bi::localcmd (qstr::changelevel_e1m2_nl);
			// VR_RT_To(12, TRUE);
			qc::VR_RT_To (12.0f, G->TRUE_);
			// else if(step == 12)
			break;
		case 12:
			// VR_RT_Layout(TRUE);
			qc::VR_RT_Layout (G->TRUE_);
			// VR_Test_Check(mapname == "e1m2" && vr_rt_hash == cvar_hget(cvarh_vr_run_test_a),
			t0 = QCPP_SEQ (G->mapname, qstr::e1m2);
			if (QI (t0))
			{
				t1 = G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a);
			}
			t0 = t0 && t1;
			// cvar_hget(cvarh_vr_run_test_a)));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (qstr::changelevel_to_e1m2_after_the_load, G->vr_rt_hash, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// localcmd("vr_run pickups 2\nvr_run meleeonly 1\nvr_run glasscannon 1\nvr_run startgun 0\nvr_run startmelee 0\nmap e1m1\n");
			bi::localcmd (qstr::vr_run_pickups_2_nl_vr);
			// VR_RT_To(7, TRUE);
			qc::VR_RT_To (7.0f, G->TRUE_);
			// else if(step == 7)
			break;
		case 7:
			// VR_RT_CheckLayout(FALSE, "e1m1 anything goes, melee only");
			qc::VR_RT_CheckLayout (G->cVR_OffHand, qstr::e1m1_anything_goes_melee_only);
			// VR_Test_Check(vr_rt_crossed > 0, sprintf("anything goes: %g items of another kind", vr_rt_crossed));
			t0 = G->vr_rt_crossed > 0.0f;
			bi::sprintf (qstr::anything_goes_g_items_of_another, G->vr_rt_crossed);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(!vr_rt_guns, sprintf("melee only: no gun where there was none (%g)", vr_rt_guns));
			t0 = !G->vr_rt_guns;
			bi::sprintf (qstr::melee_only_no_gun_where_there, G->vr_rt_guns);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_RT_Links() == cvar_hget(cvarh_vr_run_test_b) && total_monsters == cvar_hget(cvarh_vr_run_test_c),
			F (OFS_RETURN) = qc::VR_RT_Links ();
			t0 = F (OFS_RETURN);
			t0 = t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
			if (QI (t0))
			{
				t1 = G->total_monsters == qbi::cvar_hget (G->cvarh_vr_run_test_c);
			}
			t0 = t0 && t1;
			// sprintf("the map's links (%g) and monsters (%g) as before", VR_RT_Links(), total_monsters));
			F (OFS_RETURN) = qc::VR_RT_Links ();
			bi::sprintf (qstr::the_map_s_links_g_and, F (OFS_RETURN), G->total_monsters);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_Run_TestCheck(RUN_SG_NOTHING * 10 + RUN_SM_AXE, 1, 1), "with Glass Cannon and Melee Only (the axe start): vr_run_check's game checks");
			qc::VR_Test_Check (qc::VR_Run_TestCheck (30.0f, 1.0f, 1.0f), qstr::with_glass_cannon_and_melee_only);
			// localcmd("vr_runpick_pickups 0\nvr_runpick_meleeonly 0\nvr_runpick_glasscannon 0\nvr_run start\nmap e1m1\n");
			bi::localcmd (qstr::vr_runpick_pickups_0_nl_vr);
			// VR_RT_To(8, TRUE);
			qc::VR_RT_To (8.0f, G->TRUE_);
			// else if(step == 8)
			break;
		case 8:
			// VR_RT_Layout(FALSE);
			qc::VR_RT_Layout (G->cVR_OffHand);
			// VR_Test_Check(cvar_hget(cvarh_vr_run_pickups) == 0 && !vr_rt_swapped && !vr_rpk_seen,
			t0 = qbi::cvar_hget (G->cvarh_vr_run_pickups) == 0.0f;
			t0 = t0 && (!G->vr_rt_swapped);
			t1 = !G->vr_rpk_seen;
			t0 = t0 && t1;
			// sprintf("a new run without it: nothing swapped (%g)", vr_rt_swapped));
			bi::sprintf (qstr::a_new_run_without_it_nothing, G->vr_rt_swapped);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_RT_Links() == cvar_hget(cvarh_vr_run_test_b) && total_monsters == cvar_hget(cvarh_vr_run_test_c),
			F (OFS_RETURN) = qc::VR_RT_Links ();
			t0 = F (OFS_RETURN);
			t0 = t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
			if (QI (t0))
			{
				t1 = G->total_monsters == qbi::cvar_hget (G->cvarh_vr_run_test_c);
			}
			// "the map's links and monsters as with it on");
			qc::VR_Test_Check (float (t0 && t1), qstr::the_map_s_links_and_monsters);
			// localcmd("vr_map_seed -1\nvr_runpick_pickups 1\nvr_run start\nmap e1m1\n");
			bi::localcmd (qstr::vr_map_seed_1_nl_vr);
			// VR_RT_To(13, TRUE);
			qc::VR_RT_To (13.0f, G->TRUE_);
			// else if(step == 13 || step == 14)
			break;
		default:
			t1 = step == 14.0f;
			if ((step == 13.0f) || t1)
			{
				// VR_RT_Layout(TRUE);
				qc::VR_RT_Layout (G->TRUE_);
				// VR_Test_Check(vr_map_content_seed > 0 && cvar_hget(cvarh_vr_run_seed) > 0, sprintf("run %g: its seed %g, the map's "
				t0 = G->vr_map_content_seed > 0.0f && qbi::cvar_hget (G->cvarh_vr_run_seed) > 0.0f;
				// "content seed %g", step - 12, cvar_hget(cvarh_vr_run_seed), vr_map_content_seed));
				t1 = step - 12.0f;
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
				bi::sprintf (qstr::run_g_its_seed_g_the, t1, F (OFS_RETURN), G->vr_map_content_seed);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// if(step == 14)
				if (step == 14.0f)
				{
					// VR_Test_Check(cvar_hget(cvarh_vr_run_seed) != cvar_hget(cvarh_vr_run_test_b) &&
					t0 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					t0 = t0 != qbi::cvar_hget (G->cvarh_vr_run_test_b);
					if (QI (t0))
					{
						// vr_map_content_seed != cvar_hget(cvarh_vr_run_test_c) && vr_rt_hash != cvar_hget(cvarh_vr_run_test_a),
						t1 = G->vr_map_content_seed != qbi::cvar_hget (G->cvarh_vr_run_test_c);
					}
					t0 = (t0 && t1) && G->vr_rt_hash != qbi::cvar_hget (G->cvarh_vr_run_test_a);
					// "pickups (hash %g, was %g)", cvar_hget(cvarh_vr_run_seed), cvar_hget(cvarh_vr_run_test_b),
					t1 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_b);
					// vr_map_content_seed, cvar_hget(cvarh_vr_run_test_c), vr_rt_hash, cvar_hget(cvarh_vr_run_test_a)));
					t2 = F (OFS_RETURN);
					t3 = qbi::cvar_hget (G->cvarh_vr_run_test_c);
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
					bi::sprintf (qstr::a_second_new_run_the_same, t1, t2, G->vr_map_content_seed, t3, G->vr_rt_hash, F (OFS_RETURN));
					qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				// cvar_set("vr_run_test_a", ftos(vr_rt_hash));
				bi::cvar_set (qstr::vr_run_test_a, Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
				// cvar_set("vr_run_test_b", ftos(cvar_hget(cvarh_vr_run_seed)));
				bi::cvar_set (qstr::vr_run_test_b, Str (QI (bi::ftos (qbi::cvar_hget (G->cvarh_vr_run_seed)).bits ())));
				// cvar_set("vr_run_test_c", ftos(vr_map_content_seed));
				bi::cvar_set (qstr::vr_run_test_c, Str (QI (bi::ftos (G->vr_map_content_seed).bits ())));
				// if(step == 13)
				if (step == 13.0f)
				{
					// localcmd("vr_run start\nmap e1m1\n");
					bi::localcmd (qstr::vr_run_start_nl_map_e1m1);
					// VR_RT_To(14, TRUE);
					qc::VR_RT_To (14.0f, G->TRUE_);
					// else
					// localcmd("save mp_rpk_seed\nchangelevel e1m2\n");
				}
				else
				{
					bi::localcmd (qstr::save_mp_rpk_seed_nl_changelevel);
					// VR_RT_To(15, TRUE);
					qc::VR_RT_To (15.0f, G->TRUE_);
					// else if(step == 15)
				}
			}
			else if (step == 15.0f)
			{
				// VR_Test_Check(mapname == "e1m2" && cvar_hget(cvarh_vr_run_seed) == cvar_hget(cvarh_vr_run_test_b),
				t0 = QCPP_SEQ (G->mapname, qstr::e1m2);
				if (QI (t0))
				{
					t1 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					t1 = t1 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
				}
				t0 = t0 && t1;
				// sprintf("changelevel to e1m2: the run's seed kept (%g)", cvar_hget(cvarh_vr_run_seed)));
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
				bi::sprintf (qstr::changelevel_to_e1m2_the_run_s, F (OFS_RETURN));
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// localcmd("changelevel e1m1\n");
				bi::localcmd (qstr::changelevel_e1m1_nl);
				// VR_RT_To(16, TRUE);
				qc::VR_RT_To (16.0f, G->TRUE_);
				// else if(step == 16 || step == 18)
			}
			else
			{
				t1 = step == 18.0f;
				if ((step == 16.0f) || t1)
				{
					// VR_RT_Layout(TRUE);
					qc::VR_RT_Layout (G->TRUE_);
					// string what = step == 16 ? "back on e1m1 in the run" : "the run's save loaded after another run";
					if (step == 16.0f)
					{
						ternary = qstr::back_on_e1m1_in_the_run.id ();
					}
					else
					{
						ternary = qstr::the_run_s_save_loaded_after.id ();
					}
					what = ternary;
					// VR_Test_Check(cvar_hget(cvarh_vr_run_seed) == cvar_hget(cvarh_vr_run_test_b) &&
					t0 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					t0 = t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
					if (QI (t0))
					{
						// vr_map_content_seed == cvar_hget(cvarh_vr_run_test_c) && vr_rt_hash == cvar_hget(cvarh_vr_run_test_a),
						t1 = G->vr_map_content_seed == qbi::cvar_hget (G->cvarh_vr_run_test_c);
					}
					t0 = (t0 && t1) && G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a);
					// sprintf("%s: its seed (%g), content seed (%g), pickups (hash %g, was %g)", what, cvar_hget(cvarh_vr_run_seed),
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
					// vr_map_content_seed, vr_rt_hash, cvar_hget(cvarh_vr_run_test_a)));
					t1 = F (OFS_RETURN);
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
					bi::sprintf (qstr::s_its_seed_g_content_seed, what, t1, G->vr_map_content_seed, G->vr_rt_hash, F (OFS_RETURN));
					qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
					// if(step == 16)
					if (step == 16.0f)
					{
						// localcmd("vr_run start\nmap e1m1\n");
						bi::localcmd (qstr::vr_run_start_nl_map_e1m1);
						// VR_RT_To(17, TRUE);
						qc::VR_RT_To (17.0f, G->TRUE_);
						// else
						// localcmd("vr_map_seed 0\nvr_runpick_pickups 0\n");
					}
					else
					{
						bi::localcmd (qstr::vr_map_seed_0_nl_vr);
						// VR_RT_End();
						qc::VR_RT_End ();
						// else if(step == 17)
					}
				}
				else
				{
					switch (qcpp_case (step))
					{
						case 17:
							// VR_Test_Check(cvar_hget(cvarh_vr_run_seed) != cvar_hget(cvarh_vr_run_test_b),
							t0 = qbi::cvar_hget (G->cvarh_vr_run_seed);
							t0 = t0 != qbi::cvar_hget (G->cvarh_vr_run_test_b);
							// sprintf("a third new run: another seed (%g)", cvar_hget(cvarh_vr_run_seed)));
							F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
							bi::sprintf (qstr::a_third_new_run_another_seed, F (OFS_RETURN));
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							// localcmd("load mp_rpk_seed\n");
							bi::localcmd (qstr::load_mp_rpk_seed_nl);
							// VR_RT_To(18, TRUE);
							qc::VR_RT_To (18.0f, G->TRUE_);
							// else if(step == 50)
							break;
						case 50:
							// float mode = cvar_hget(cvarh_vr_run_pickups);
							mode = qbi::cvar_hget (G->cvarh_vr_run_pickups);
							// VR_Test_Check(mode > 0, sprintf("%s: Randomized Pickups on (%g)", mapname, mode));
							t0 = mode > 0.0f;
							bi::sprintf (qstr::s_randomized_pickups_on_g, G->mapname, mode);
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							// VR_RT_CheckLayout(mode == 1, sprintf("%s %s", mapname, mode == 1 ? "balanced" : "anything goes"));
							t0 = mode == 1.0f;
							if (mode == 1.0f)
							{
								ternary_77504 = qstr::balanced.id ();
							}
							else
							{
								ternary_77504 = qstr::anything_goes.id ();
							}
							bi::sprintf (qstr::s_s, G->mapname, ternary_77504);
							qc::VR_RT_CheckLayout (t0, Str (QI (F (OFS_RETURN))));
							// cvar_set("vr_run_test_a", ftos(mode));
							bi::cvar_set (qstr::vr_run_test_a, Str (QI (bi::ftos (mode).bits ())));
							// cvar_set("vr_run_test_b", ftos(VR_RT_Links()));
							bi::cvar_set (qstr::vr_run_test_b, Str (QI (bi::ftos (qc::VR_RT_Links ()).bits ())));
							// cvar_set("vr_run_test_c", ftos(total_monsters));
							bi::cvar_set (qstr::vr_run_test_c, Str (QI (bi::ftos (G->total_monsters).bits ())));
							// localcmd(sprintf("vr_run pickups 0\nmap %s\n", mapname));
							bi::localcmd (bi::sprintf (qstr::vr_run_pickups_0_nl_map, G->mapname));
							// VR_RT_To(51, TRUE);
							qc::VR_RT_To (51.0f, G->TRUE_);
							// else if(step == 51)
							break;
						case 51:
							// VR_Test_Check(!vr_rpk_seen, sprintf("%s without it: nothing swapped", mapname));
							t0 = !G->vr_rpk_seen;
							bi::sprintf (qstr::s_without_it_nothing_swapped, G->mapname);
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							// VR_Test_Check(VR_RT_Links() == cvar_hget(cvarh_vr_run_test_b) && total_monsters == cvar_hget(cvarh_vr_run_test_c),
							F (OFS_RETURN) = qc::VR_RT_Links ();
							t0 = F (OFS_RETURN);
							t0 = t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b) &&
							     G->total_monsters == qbi::cvar_hget (G->cvarh_vr_run_test_c);
							// sprintf("%s: its links (%g, with it %g) and monsters (%g, with it %g) as with it on", mapname, VR_RT_Links(),
							F (OFS_RETURN) = qc::VR_RT_Links ();
							// cvar_hget(cvarh_vr_run_test_b), total_monsters, cvar_hget(cvarh_vr_run_test_c)));
							t1 = F (OFS_RETURN);
							t2 = qbi::cvar_hget (G->cvarh_vr_run_test_b);
							F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_c);
							bi::sprintf (qstr::s_its_links_g_with_it, G->mapname, t1, t2, G->total_monsters, F (OFS_RETURN));
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							// localcmd(sprintf("vr_run pickups %g\n", cvar_hget(cvarh_vr_run_test_a)));
							F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
							bi::localcmd (bi::sprintf (qstr::vr_run_pickups_g_nl, F (OFS_RETURN)));
							// VR_RT_End();
							qc::VR_RT_End ();
							break;
					}
				}
				// VR_RT_Store();
			}
			break;
	}
	qc::VR_RT_Store ();
	// };
}

// vr_run_test.qc:339
void VR_RT_Ironman ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Ironman);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float step, refused, t0, t2;
	int p;
	// float step = cvar_hget(cvarh_vr_run_test_step);
	step = qbi::cvar_hget (G->cvarh_vr_run_test_step);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_RT_Resume("ironman");
	qc::VR_RT_Resume (qstr::ironman);
	// float refused = cvar_hget(cvarh_vr_ironman_refused);
	refused = qbi::cvar_hget (G->cvarh_vr_ironman_refused);
	// if(step == 20)
	switch (qcpp_case (step))
	{
		case 20:
			// cvar_set("vr_run_test_a", ftos(refused));
			bi::cvar_set (qstr::vr_run_test_a, Str (QI (bi::ftos (refused).bits ())));
			// "map e1m1\n");
			bi::localcmd (qstr::vr_run_ironman_1_nl_vr);
			// VR_RT_To(21, TRUE);
			qc::VR_RT_To (21.0f, G->TRUE_);
			// else if(step == 21)
			break;
		case 21:
			// VR_Test_Check(cvar_hget(cvarh_vr_run_ironman) == 1 && mapname == "e1m1", "e1m1, Ironman on");
			t0 = qbi::cvar_hget (G->cvarh_vr_run_ironman) == 1.0f;
			qc::VR_Test_Check (float (t0 && float (QCPP_SEQ (G->mapname, qstr::e1m1))), qstr::e1m1_ironman_on);
			// p.items = p.items | IT_ROCKET_LAUNCHER;
			Ent (p).set (&qfields::items, (float)((int)E (p)->items | (int)G->FL_MONSTER_));
			// p.ammo_rockets = 50;
			Ent (p).set (&qfields::ammo_rockets, 50.0f);
			// localcmd("save mp_iron_test\n");
			bi::localcmd (qstr::save_mp_iron_test_nl);
			// VR_RT_To(22, FALSE);
			qc::VR_RT_To (22.0f, G->cVR_OffHand);
			// else if(step == 22)
			break;
		case 22:
			// VR_Test_Check(refused == cvar_hget(cvarh_vr_run_test_a) + 1, sprintf("save refused (%g)", refused));
			t0 = qbi::cvar_hget (G->cvarh_vr_run_test_a) + 1.0f;
			t0 = refused == t0;
			bi::sprintf (qstr::save_refused_g, refused);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// localcmd("menu_save\n");
			bi::localcmd (qstr::menu_save_nl);
			// VR_RT_To(23, FALSE);
			qc::VR_RT_To (23.0f, G->cVR_OffHand);
			// else if(step == 23)
			break;
		case 23:
			// VR_Test_Check(refused == cvar_hget(cvarh_vr_run_test_a) + 2, "the menu's Save refused");
			t0 = qbi::cvar_hget (G->cvarh_vr_run_test_a) + 2.0f;
			qc::VR_Test_Check (float (refused == t0), qstr::the_menu_s_save_refused);
			// localcmd("changelevel e1m2\n");
			bi::localcmd (qstr::changelevel_e1m2_nl);
			// VR_RT_To(24, TRUE);
			qc::VR_RT_To (24.0f, G->TRUE_);
			// else if(step == 24)
			break;
		case 24:
			// VR_Test_Check(mapname == "e1m2" && (p.items & IT_ROCKET_LAUNCHER) && p.ammo_rockets == 50,
			t0 = QCPP_SEQ (G->mapname, qstr::e1m2);
			if (QI (t0))
			{
				t1 = (float)((int)E (p)->items & (int)G->FL_MONSTER_);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (p)->ammo_rockets == 50.0f;
			}
			t0 = t0 && t1;
			// sprintf("e1m2 entered with e1m1's rocket launcher and 50 rockets (%g)", p.ammo_rockets));
			bi::sprintf (qstr::e1m2_entered_with_e1m1_s_rocket, E (p)->ammo_rockets);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// cvar_set("vr_run_test_b", ftos(p.health));
			bi::cvar_set (qstr::vr_run_test_b, Str (QI (bi::ftos (E (p)->health).bits ())));
			// VR_RT_Layout(TRUE);
			qc::VR_RT_Layout (G->TRUE_);
			// cvar_set("vr_run_test_c", ftos(vr_rt_hash));
			bi::cvar_set (qstr::vr_run_test_c, Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
			// p.items = p.items | IT_GRENADE_LAUNCHER;
			Ent (p).set (&qfields::items, (float)((int)E (p)->items | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			// p.ammo_rockets = 7;
			Ent (p).set (&qfields::ammo_rockets, 7.0f);
			// T_Damage(p, world, world, 5000);
			qc::T_Damage (Ent (p), G->world, G->world, 5000.0f);
			// VR_Test_Check(p.health <= 0, "killed");
			qc::VR_Test_Check (float (E (p)->health <= 0.0f), qstr::killed);
			// VR_RT_To(25, FALSE);
			qc::VR_RT_To (25.0f, G->cVR_OffHand);
			// else if(step == 25)
			break;
		case 25:
			// if(p.deadflag < DEAD_DEAD) return; // (its death's frames: the respawn waits for them as Quake's does)
			if (E (p)->deadflag < G->VR_ATT_DAGGER_)
			{
				return;
			}
			// VR_Test_Check(!vr_death_menu_hold, "dead: no death menu holds the respawn (no saves to load)");
			qc::VR_Test_Check (float (!G->vr_death_menu_hold), qstr::dead_no_death_menu_holds_the);
			// entity oldself = self;
			// self = p;
			{
				const SelfScope selfScope {Ent (p)};
				// respawn();
				qc::respawn ();
				// self = oldself;
			}
			// VR_RT_To(26, TRUE);
			qc::VR_RT_To (26.0f, G->TRUE_);
			// else if(step == 26)
			break;
		case 26:
			// VR_Test_Check(mapname == "e1m2" && cvar_hget(cvarh_vr_ironman_refused) == cvar_hget(cvarh_vr_run_test_a) + 2,
			t0 = QCPP_SEQ (G->mapname, qstr::e1m2);
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_ironman_refused);
				t2 = qbi::cvar_hget (G->cvarh_vr_run_test_a) + 2.0f;
				t1 = t1 == t2;
			}
			// "the respawn restarted e1m2 (not a save's load)");
			qc::VR_Test_Check (float (t0 && t1), qstr::the_respawn_restarted_e1m2_not_a);
			// VR_Test_Check((p.items & IT_ROCKET_LAUNCHER) && !(p.items & IT_GRENADE_LAUNCHER) && p.ammo_rockets == 50 &&
			t0 = (float)((int)E (p)->items & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = !(float)((int)E (p)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (p)->ammo_rockets == 50.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				// p.health == cvar_hget(cvarh_vr_run_test_b),
				t1 = E (p)->health;
				t1 = t1 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
			}
			t0 = t0 && t1;
			// p.health));
			bi::sprintf (qstr::e1m2_s_start_loadout_the_rocket, E (p)->ammo_rockets, E (p)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(cvar_hget(cvarh_vr_run_ironman) == 1 && cvar_hget(cvarh_vr_run_pickups) == 1 && vr_rpk_swapped > 0,
			t0 = qbi::cvar_hget (G->cvarh_vr_run_ironman) == 1.0f;
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f;
			}
			t0 = t0 && t1;
			// "the run's choices kept (Ironman, Randomized Pickups: swapped again)");
			qc::VR_Test_Check (float (t0 && float (G->vr_rpk_swapped > 0.0f)), qstr::the_run_s_choices_kept_ironman);
			// VR_RT_Layout(TRUE);
			qc::VR_RT_Layout (G->TRUE_);
			// VR_Test_Check(vr_rt_hash == cvar_hget(cvarh_vr_run_test_c), sprintf("the restarted e1m2's pickups as before the "
			t0 = G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_c);
			// "death (the run's seed: hash %g)", vr_rt_hash));
			bi::sprintf (qstr::the_restarted_e1m2_s_pickups_as, G->vr_rt_hash);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_Run_TestCheck(0, 1, 0), "with Glass Cannon: vr_run_check's game checks");
			qc::VR_Test_Check (qc::VR_Run_TestCheck (0.0f, 1.0f, 0.0f), qstr::with_glass_cannon_vr_run_check);
			// localcmd("vr_runpick_ironman 0\nvr_runpick_pickups 0\nvr_runpick_glasscannon 0\nvr_run start\nsave mp_iron_test\n");
			bi::localcmd (qstr::vr_runpick_ironman_0_nl_vr);
			// VR_RT_To(27, FALSE);
			qc::VR_RT_To (27.0f, G->cVR_OffHand);
			// else if(step == 27)
			break;
		case 27:
			// VR_Test_Check(!cvar_hget(cvarh_vr_run_ironman) && refused == cvar_hget(cvarh_vr_run_test_a) + 2,
			t0 = !qbi::cvar_hget (G->cvarh_vr_run_ironman);
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_run_test_a) + 2.0f;
				t1 = refused == t1;
			}
			// "a new run without Ironman: its save not refused");
			qc::VR_Test_Check (float (t0 && t1), qstr::a_new_run_without_ironman_its);
			// VR_RT_End();
			qc::VR_RT_End ();
			break;
	}
	// VR_RT_Store();
	qc::VR_RT_Store ();
	// };
}

// vr_run_test.qc:422
void VR_RunTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunTest_Frame);
	float ask, iron, ternary, ternary_77502, step;
	int p, ternary_77505;
	// float ask = cvar_hget(cvarh_vr_runpickups_test);
	ask = qbi::cvar_hget (G->cvarh_vr_runpickups_test);
	// float iron = cvar_hget(cvarh_vr_ironman_test);
	iron = qbi::cvar_hget (G->cvarh_vr_ironman_test);
	// if(ask || iron)
	if (ask || iron)
	{
		// cvar_set("vr_runpickups_test", "0");
		bi::cvar_set (qstr::vr_runpickups_test, qstr::n0);
		// cvar_set("vr_ironman_test", "0");
		bi::cvar_set (qstr::vr_ironman_test, qstr::n0);
		// cvar_set("vr_run_test_tally", "0");
		bi::cvar_set (qstr::vr_run_test_tally, qstr::n0);
		// VR_RT_To(iron ? 20 : (ask == 2 ? 50 : 1), FALSE);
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
		qc::VR_RT_To (ternary, G->cVR_OffHand);
		// return;
		return;
	}
	// float step = cvar_hget(cvarh_vr_run_test_step);
	step = qbi::cvar_hget (G->cvarh_vr_run_test_step);
	// if(!step)
	if (!QI (step))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// vr_rt_frames++;
	G->vr_rt_frames = G->vr_rt_frames + 1.0f;
	// if(vr_rt_frames > VR_RT_GIVEUP)
	if (G->vr_rt_frames > G->VR_RT_GIVEUP_)
	{
		// VR_RT_Resume((step >= 20 && step < 50) ? "ironman" : "runpickups");
		if ((step >= 20.0f) && (step < 50.0f))
		{
			ternary_77505 = qstr::ironman.id ();
		}
		else
		{
			ternary_77505 = qstr::runpickups.id ();
		}
		qc::VR_RT_Resume (Str (ternary_77505));
		// VR_Test_Check(FALSE, sprintf("step %g timed out", step));
		bi::sprintf (qstr::step_g_timed_out, step);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_RT_End();
		qc::VR_RT_End ();
		// return;
		return;
	}
	// if(vr_rt_load || !p || (p.health <= 0 && step != 25))
	if ((G->vr_rt_load || QCPP_ENOT (p)) || ((E (p)->health <= 0.0f) && (step != 25.0f)))
	{
		// return; // (the map asked for not loaded yet, or its player not in)
		return;
	}
	// if(step != 25) dprint(sprintf("runtest: step %g on %s\n", step, mapname));
	if (step != 25.0f)
	{
		bi::dprint (bi::sprintf (qstr::runtest_step_g_on_s_nl, step, G->mapname));
	}
	// if(step >= 20 && step < 50) VR_RT_Ironman();
	if ((step >= 20.0f) && (step < 50.0f))
	{
		qc::VR_RT_Ironman ();
		// };
		return;
	}
	// else VR_RT_Pickups();
	qc::VR_RT_Pickups ();
	// };
}

// vr_run_test.qc:460
float VR_RLT_Blow (Ent e, Ent p, float dmg, float how, float run)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RLT_Blow);
	float dummy, h0, ternary, savedHealth, glass, lost, ternary_77511;
	// float dummy = VR_IsDummy(e);
	dummy = qc::VR_IsDummy (e);
	// float h0 = dummy ? e.vr_dummy_hp : e.health;
	if (dummy != 0.0f)
	{
		ternary = E (e)->vr_dummy_hp;
	}
	else
	{
		ternary = E (e)->health;
	}
	h0 = ternary;
	// float savedHealth = e.health;
	savedHealth = E (e)->health;
	// float glass = cvar_hget(cvarh_vr_run_glasscannon);
	glass = qbi::cvar_hget (G->cvarh_vr_run_glasscannon);
	// if(!run) cvar_set("vr_run_glasscannon", "0");
	if (!QI (run))
	{
		bi::cvar_set (qstr::vr_run_glasscannon, qstr::n0);
	}
	// entity oldself = self;
	// self = p; // (as the player's own blow: AD's T_Damage writes to self)
	{
		const SelfScope selfScope (p);
		// if(how) T_Damage_VRMelee(e, p, p, dmg);
		if (how != 0.0f)
		{
			qc::T_Damage_VRMelee (e, p, p, dmg);
			// else T_Damage(e, p, p, dmg);
		}
		else
		{
			qc::T_Damage (e, p, p, dmg);
			// self = oldself;
		}
	}
	// cvar_set("vr_run_glasscannon", ftos(glass));
	bi::cvar_set (qstr::vr_run_glasscannon, Str (QI (bi::ftos (glass).bits ())));
	// float lost = h0 - (dummy ? e.vr_dummy_hp : e.health);
	if (dummy != 0.0f)
	{
		ternary_77511 = E (e)->vr_dummy_hp;
	}
	else
	{
		ternary_77511 = E (e)->health;
	}
	lost = h0 - ternary_77511;
	// if(dummy) e.vr_dummy_hp = h0;
	if (dummy != 0.0f)
	{
		e.set (&qfields::vr_dummy_hp, h0);
		// return lost;
		return lost;
	}
	// else e.health = savedHealth;
	e.set (&qfields::health, savedHealth);
	// return lost;
	return lost;
}

// vr_run_test.qc:484
float VR_Run_LaunchCheck (float w, float gm, float en)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_LaunchCheck);
	float g_, m, ternary, count, random, pickups, ok, want, ternary_77511, blows, monster, refused, looked, strike, a0,
	    b0, a, b, gun, ternary_77523, t0, t1;
	int p, e;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!p) { bprint("runlaunch: no player\n"); return FALSE; }
	if (!p)
	{
		bi::bprint (qstr::runlaunch_no_player_nl);
		return 0.0f;
	}
	// float g = gm & 1;
	g_ = (float)((int)gm & (int)1.0f);
	// float m = (gm & 2) ? 1 : 0;
	if ((float)((int)gm & (int)2.0f) != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	m = ternary;
	// float count = en - floor(en / 3) * 3;
	t0 = qbi::floor (en / 3.0f) * 3.0f;
	count = en - t0;
	// float random = floor(en / 3) - floor(en / 9) * 3;
	t0 = qbi::floor (en / 3.0f);
	t1 = qbi::floor (en / 9.0f) * 3.0f;
	random = t0 - t1;
	// float pickups = floor(en / 9);
	pickups = qbi::floor (en / 9.0f);
	// float ok = TRUE;
	ok = G->TRUE_;
	// if(gm & 4)
	if ((float)((int)gm & (int)4.0f) != 0.0f)
	{
		// ok = VR_Run_TestCheck(w, g, m);
		ok = qc::VR_Run_TestCheck (w, g_, m);
	}
	// float want = g ? 2 : 1;
	if (g_ != 0.0f)
	{
		ternary_77511 = 2.0f;
	}
	else
	{
		ternary_77511 = 1.0f;
	}
	want = ternary_77511;
	// float blows = 0;
	blows = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// float monster = FALSE;
	monster = 0.0f;
	// float refused = 0;
	refused = 0.0f;
	// float looked = 0;
	looked = 0.0f;
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float strike = (e.flags & FL_MONSTER) && (e.health > 20) && (!e.armorvalue) && e.takedamage;
		t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health > 20.0f;
		}
		t0 = (t0 && t1) && !E (e)->armorvalue;
		t1 = E (e)->takedamage;
		strike = t0 && t1;
		// float a0 = 0;
		a0 = 0.0f;
		// float b0 = 0;
		b0 = 0.0f;
		// if(strike && (VR_IsDummy(e) || (!monster)))
		t0 = strike != 0.0f;
		if (QI (t0))
		{
			t0 = qc::VR_IsDummy (Ent (e));
			t1 = !monster;
			t0 = t0 || t1;
		}
		if (strike && t0)
		{
			// a0 = VR_RLT_Blow(e, p, 3, 0, FALSE);
			a0 = qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 0.0f, G->cVR_OffHand);
			// b0 = VR_RLT_Blow(e, p, 3, 1, FALSE);
			b0 = qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 1.0f, G->cVR_OffHand);
			// strike = ((a0 > 0) && (b0 > 0) && (VR_RLT_Blow(e, p, 3, 0, FALSE) == a0) && (VR_RLT_Blow(e, p, 3, 1, FALSE) == b0));
			t1 = b0 > 0.0f;
			t0 = (a0 > 0.0f) && t1;
			if (QI (t0))
			{
				t1 = qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 0.0f, G->cVR_OffHand) == a0;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 1.0f, G->cVR_OffHand) == b0;
			}
			strike = t0 && t1;
		}
		// if(strike && (VR_IsDummy(e) || (!monster)))
		t0 = strike != 0.0f;
		if (QI (t0))
		{
			t0 = qc::VR_IsDummy (Ent (e));
			t1 = !monster;
			t0 = t0 || t1;
		}
		if (strike && t0)
		{
			// float a = VR_RLT_Blow(e, p, 3, 0, TRUE);
			a = qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 0.0f, G->TRUE_);
			// float b = VR_RLT_Blow(e, p, 3, 1, TRUE);
			b = qc::VR_RLT_Blow (Ent (e), Ent (p), 3.0f, 1.0f, G->TRUE_);
			// blows = blows + 1;
			blows = blows + 1.0f;
			// if((a0 <= 0) || (b0 <= 0) || (a != a0 * want) || (b != b0 * want))
			t1 = b0 <= 0.0f;
			t0 = (a0 <= 0.0f) || t1;
			if (!QI (t0))
			{
				t1 = a != (a0 * want);
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = b != (b0 * want);
			}
			if (t0 || t1)
			{
				// ok = FALSE;
				ok = G->cVR_OffHand;
				// e.classname, a, b, a0, b0, g));
				bi::bprint (bi::sprintf (qstr::runlaunch_s_lost_g_gun_and, E (e)->classname.bits (), a, b, a0, b0, g_));
				// else
				// e.classname, a, b, a0, b0));
			}
			else
			{
				bi::dprint (bi::sprintf (qstr::runlaunch_s_lost_g_gun_and_2, E (e)->classname.bits (), a, b, a0, b0));
				// if(!VR_IsDummy(e)) monster = TRUE;
			}
			t0 = qc::VR_IsDummy (Ent (e));
			if (!QI (t0))
			{
				monster = G->TRUE_;
			}
			// float gun = ((e.classname == "thrown_weapon") || (e.handtouch == weapon_touch)) && VR_RunMeleeOnly_IsGun(e.weapon);
		}
		t0 = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon);
		if (!QI (t0))
		{
			t1 = E (e)->handtouch == G->weapon_touch;
		}
		gun = (t0 || t1) && qc::VR_RunMeleeOnly_IsGun (E (e)->weapon);
		// if(gun || (e.handtouch == ammo_touch) || (e.touch == ammo_touch))
		t0 = gun != 0.0f;
		if (!QI (t0))
		{
			t0 = E (e)->handtouch == G->ammo_touch;
		}
		t0 = gun || t0;
		if (!QI (t0))
		{
			t1 = E (e)->touch == G->ammo_touch;
		}
		if (t0 || t1)
		{
			// looked = looked + 1;
			looked = looked + 1.0f;
			// if(VR_Run_RefusesEnt(e)) refused = refused + 1;
			t0 = qc::VR_Run_RefusesEnt (Ent (e)) != 0.0f;
			if (QI (t0))
			{
				refused = refused + 1.0f;
			}
			// e = nextent(e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(refused != (m ? looked : 0))
	if (m != 0.0f)
	{
		ternary_77523 = looked;
	}
	else
	{
		ternary_77523 = 0.0f;
	}
	if (refused != ternary_77523)
	{
		// ok = FALSE;
		ok = G->cVR_OffHand;
		// bprint(sprintf("runlaunch: %g of %g guns and ammunition refused, melee only %g\n", refused, looked, m));
		bi::bprint (bi::sprintf (qstr::runlaunch_g_of_g_guns_and, refused, looked, m));
	}
	// if(mapname == "e1m1")
	if (QCPP_SEQ (G->mapname, qstr::e1m1))
	{
		// if(!VR_Run_EnemiesCheck(count, random)) ok = FALSE;
		t0 = qc::VR_Run_EnemiesCheck (count, random);
		if (!QI (t0))
		{
			ok = G->cVR_OffHand;
		}
		// if((vr_rpk_swapped > 0) != (pickups > 0))
		if ((G->vr_rpk_swapped > 0.0f) != (pickups > 0.0f))
		{
			// ok = FALSE;
			ok = G->cVR_OffHand;
			// bprint(sprintf("runlaunch: %g pickups swapped, randomized pickups %g\n", vr_rpk_swapped, pickups));
			bi::bprint (bi::sprintf (qstr::runlaunch_g_pickups_swapped_randomized, G->vr_rpk_swapped, pickups));
		}
		// refused, looked, vr_rpk_swapped));
	}
	bi::dprint (bi::sprintf (qstr::runlaunch_s_g_struck_g_of, G->mapname, blows, refused, looked, G->vr_rpk_swapped));
	// return ok;
	return ok;
}

// vr_run_test.qc:566
float VR_Run_PresetLaunchCheck (float armed, float reload, float grunts)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_PresetLaunchCheck);
	float t1 = F (86140); // (read before written on a path: the VM's slot)
	float ag, plain, modes, wid, shot, ok, t0;
	int e;
	// float ag = 0;
	ag = 0.0f;
	// float plain = 0;
	plain = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0 && (e.flags & FL_MONSTER) && !VR_IsDummy(e)) // (the firing range's training dummy: never armed)
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t1 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !qc::VR_IsDummy (Ent (e));
		}
		if (t0 && t1)
		{
			// if(e.vr_ag)
			if (E (e)->vr_ag != 0.0f)
			{
				// ag = ag + 1;
				ag = ag + 1.0f;
				// else if(e.classname == "monster_army" || e.classname == "monster_enforcer")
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
					// plain = plain + 1;
					plain = plain + 1.0f;
				}
				// e = nextent(e);
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// float modes = 0;
	modes = 0.0f;
	// for(wid = 1; wid <= 40; wid = wid + 1)
	wid = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(wid <= 40.0f))
			break;
		// modes = modes + VR_Reload_ModeOf(wid);
		modes = modes + qc::VR_Reload_ModeOf (wid);
		// }
		wid = wid + 1.0f;
	}
	// float shot = VR_Reload_ModeOf(WID_SHOTGUN);
	shot = qc::VR_Reload_ModeOf (4.0f);
	// if(armed)
	if (armed != 0.0f)
	{
		// ok = ((plain == 0) && (!grunts || (ag > 0)));
		ok = plain == 0.0f && ((!grunts) || (ag > 0.0f));
		// else
		// ok = ((ag == 0) && (!grunts || (plain > 0)));
	}
	else
	{
		ok = ag == 0.0f && ((!grunts) || (plain > 0.0f));
		// if(reload == 0)
	}
	if (reload == 0.0f)
	{
		// ok = (ok && (modes == 0));
		ok = ok && (modes == 0.0f);
		// else if(reload == 1)
	}
	else if (reload == 1.0f)
	{
		// ok = (ok && (shot != 0));
		ok = ok && (shot != 0.0f);
	}
	// if(!ok)
	if (!QI (ok))
	{
		// mapname, ag, plain, armed, modes, shot, reload));
		bi::bprint (bi::sprintf (qstr::runlaunch_s_g_armed_humanoids_g, G->mapname, ag, plain, armed, modes, shot, reload));
	}
	// return ok;
	return ok;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RT_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_To (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RT_Resume ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Resume (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_RT_Store ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Store ();
	QCPP_DONEG ();
}
void VR_RT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_End ();
	QCPP_DONEG ();
}
void VR_RT_Mod ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RT_Mod (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_RT_Layout ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Layout (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_RT_Links ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RT_Links ();
}
void VR_RT_CheckLayout ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_CheckLayout (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_RT_Pickups ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Pickups ();
	QCPP_DONEG ();
}
void VR_RT_Ironman ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Ironman ();
	QCPP_DONEG ();
}
void VR_RunTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RunTest_Frame ();
	QCPP_DONEG ();
}
void VR_RLT_Blow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RLT_Blow (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_Run_LaunchCheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Run_LaunchCheck (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Run_PresetLaunchCheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Run_PresetLaunchCheck (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
} // namespace qct

#endif // QVR_TESTS
