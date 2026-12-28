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
	QCPP_FN (VR_RT_To);
	bi::cvar_set (QS ("vr_run_test_step"), Str (QI (bi::ftos (step).bits ())));
	G->vr_rt_load = load;
	G->vr_rt_frames = 0.0f;
}

// vr_run_test.qc:33
void VR_RT_Resume (Str tag)
{
	QCPP_FN (VR_RT_Resume);
	// (dprint: a broadcast before a map load never reaches the console)
	qc::VR_Test_Begin (tag);
	float t = qbi::cvar_hget (G->cvarh_vr_run_test_tally);
	G->vr_test_pass = qbi::floor (t / 1000.0f);
	G->vr_test_fail = t - (G->vr_test_pass * 1000.0f);
}

// vr_run_test.qc:41
void VR_RT_Store ()
{
	QCPP_FN (VR_RT_Store);
	bi::cvar_set (QS ("vr_run_test_tally"), Str (QI (bi::ftos ((G->vr_test_pass * 1000.0f) + G->vr_test_fail).bits ())));
}

// vr_run_test.qc:50
void VR_RT_End ()
{
	QCPP_FN (VR_RT_End);
	G->vr_test_flags = (float)((int)G->vr_test_flags | (int)qk::VR_TEST_ECHO);
	qc::VR_Test_Verdict ();
	bi::cvar_set (QS ("vr_run_test_tally"), QS ("0"));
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
	QCPP_FN (VR_RT_Layout);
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
						    bi::sprintf (QS ("%s: %s at %v replaced row %g (tier %g, ammo mask %g)\n"),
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
	QCPP_FN (VR_RT_Links);
	float t1 = F (86140); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (QI (QCPP_SNE (E (e)->target, QS (""))))
		{
			int t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
			if (!t)
			{
				n = n + 1.0f;
			}
			else if (QCPP_SEQ (E (t)->classname, QS ("trigger_counter")))
			{
				n = n + 1000.0f;
			}
		}
		int t0 = QI (QCPP_SNE (E (e)->killtarget, QS ("")));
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
	QCPP_FN (VR_RT_CheckLayout);
	qc::VR_RT_Layout (balanced);
	float t0 = (G->vr_rt_swapped > 0.0f) && (G->vr_rpk_swapped == G->vr_rt_swapped);
	bi::sprintf (QS ("%s: %g of %g items swapped, %g of them in place (%g kept for the map)"),
	             what,
	             G->vr_rpk_swapped,
	             G->vr_rpk_seen,
	             G->vr_rt_swapped,
	             G->vr_rpk_kept);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = !G->vr_rt_broken;
	bi::sprintf (QS ("%s: every swap %s (%g broken)"),
	             what,
	             balanced != 0.0f ? QS ("of its kind and tier, ammo of a held or nearby gun").id ()
	                              : QS ("a kind of the table").id (),
	             G->vr_rt_broken);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = !G->vr_rt_named;
	bi::sprintf (QS ("%s: the items the map names or counts kept (%g)"), what, G->vr_rpk_kept);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_run_test.qc:150
void VR_RT_Pickups ()
{
	QCPP_FN (VR_RT_Pickups);
	float t92;
	float t1;
	float mode, t0, t2, t3;
	[[maybe_unused]] int p;
	int what;
	float step = qbi::cvar_hget (G->cvarh_vr_run_test_step);
	p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	qc::VR_RT_Resume (QS ("runpickups"));
	switch (qcpp_case (step))
	{
		case 1:
			bi::cvar_set (QS ("vr_run_seed"), QS ("777"));
			bi::localcmd (QS ("vr_run pickups 1\nvr_run meleeonly 0\nvr_run ironman 0\nvr_run glasscannon 0\nmap e1m1\n"));
			qc::VR_RT_To (2.0f, 1.0f);
			break;
		case 2:
			qc::VR_Test_Check (float (QCPP_SEQ (G->mapname, QS ("e1m1")) &&
			                          (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f)),
			                   QS ("e1m1, Balanced"));
			qc::VR_RT_CheckLayout (1.0f, QS ("e1m1 balanced"));
			qc::VR_Test_Check (float (!qc::VR_RPK_Unclassified ()),
			                   QS ("every weapon with a map pickup classified (its weapons.txt pickup_tier)"));
			bi::cvar_set (QS ("vr_run_test_a"), Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
			bi::cvar_set (QS ("vr_run_test_b"), Str (QI (bi::ftos (qc::VR_RT_Links ()).bits ())));
			bi::cvar_set (QS ("vr_run_test_c"), Str (QI (bi::ftos (G->total_monsters).bits ())));
			bi::localcmd (QS ("vr_run pickups 1\nmap e1m1\n"));
			qc::VR_RT_To (3.0f, 1.0f);
			break;
		case 3:
			qc::VR_RT_Layout (1.0f);
			t0 = (G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a)) && (G->vr_rt_swapped > 0.0f);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (QS ("e1m1 again, the run's seed: the same pickups (hash %g, was %g)"), G->vr_rt_hash, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = qc::VR_RT_Links ();
			t0 = t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
			F (OFS_RETURN) = qc::VR_RT_Links ();
			bi::sprintf (QS ("the map's links as before (%g)"), F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (QS ("save mp_rpk_test\n"));
			qc::VR_RT_To (4.0f, 0.0f);
			break;
		case 4:
			bi::localcmd (QS ("vr_run pickups 0\nload mp_rpk_test\n"));
			qc::VR_RT_To (5.0f, 1.0f);
			break;
		case 5:
			qc::VR_RT_Layout (1.0f);
			qc::VR_Test_Check (float (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f),
			                   QS ("the save loaded: the run's Randomized Pickups back (it was set off)"));
			t0 = G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (QS ("the save loaded: its pickups (hash %g)"), G->vr_rt_hash);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (QS ("changelevel e1m2\n"));
			qc::VR_RT_To (6.0f, 1.0f);
			break;
		case 6:
			qc::VR_Test_Check (float (QCPP_SEQ (G->mapname, QS ("e1m2")) &&
			                          (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f)),
			                   QS ("changelevel to e1m2: still Balanced"));
			qc::VR_RT_CheckLayout (1.0f, QS ("e1m2 balanced"));
			bi::cvar_set (QS ("vr_run_test_a"), Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
			bi::localcmd (QS ("vr_run_seed 4242\nvr_run pickups 1\nmap e1m2\n"));
			qc::VR_RT_To (10.0f, 1.0f);
			break;
		case 10:
			qc::VR_RT_Layout (1.0f);
			t0 = (G->vr_rt_hash != qbi::cvar_hget (G->cvarh_vr_run_test_a)) && (G->vr_rt_swapped > 0.0f);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (QS ("another run's seed: other pickups on e1m2 (hash %g, the first run's %g)"),
			             G->vr_rt_hash,
			             F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (QS ("load mp_rpk_test\n"));
			qc::VR_RT_To (11.0f, 1.0f);
			break;
		case 11:
			t0 = qbi::cvar_hget (G->cvarh_vr_run_seed) == 777.0f;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
			bi::sprintf (QS ("the first run's save loaded: its seed back (%g, the other run's 4242)"), F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (QS ("changelevel e1m2\n"));
			qc::VR_RT_To (12.0f, 1.0f);
			break;
		case 12:
			qc::VR_RT_Layout (1.0f);
			t0 = QCPP_SEQ (G->mapname, QS ("e1m2")) && (G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
			bi::sprintf (QS ("changelevel to e1m2 after the load: the saved run's pickups (hash %g, was %g)"),
			             G->vr_rt_hash,
			             F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (QS (
			    "vr_run pickups 2\nvr_run meleeonly 1\nvr_run glasscannon 1\nvr_run startgun 0\nvr_run startmelee 0\nmap e1m1\n"));
			qc::VR_RT_To (7.0f, 1.0f);
			break;
		case 7:
			qc::VR_RT_CheckLayout (0.0f, QS ("e1m1 anything goes, melee only"));
			t0 = G->vr_rt_crossed > 0.0f;
			bi::sprintf (QS ("anything goes: %g items of another kind"), G->vr_rt_crossed);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = !G->vr_rt_guns;
			bi::sprintf (QS ("melee only: no gun where there was none (%g)"), G->vr_rt_guns);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = qc::VR_RT_Links ();
			t0 = (t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b)) &&
			     (G->total_monsters == qbi::cvar_hget (G->cvarh_vr_run_test_c));
			F (OFS_RETURN) = qc::VR_RT_Links ();
			bi::sprintf (QS ("the map's links (%g) and monsters (%g) as before"), F (OFS_RETURN), G->total_monsters);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_Run_TestCheck(RUN_SG_NOTHING * 10 + RUN_SM_AXE, 1, 1), "with Glass Cannon and Melee Only (the axe start): vr_run_check's game checks");
			qc::VR_Test_Check (qc::VR_Run_TestCheck (30.0f, 1.0f, 1.0f),
			                   QS ("with Glass Cannon and Melee Only (the axe start): vr_run_check's game checks"));
			bi::localcmd (
			    QS ("vr_runpick_pickups 0\nvr_runpick_meleeonly 0\nvr_runpick_glasscannon 0\nvr_run start\nmap e1m1\n"));
			qc::VR_RT_To (8.0f, 1.0f);
			break;
		case 8:
			qc::VR_RT_Layout (0.0f);
			t0 = (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 0.0f) && (!G->vr_rt_swapped) && float (!G->vr_rpk_seen);
			bi::sprintf (QS ("a new run without it: nothing swapped (%g)"), G->vr_rt_swapped);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t92 = qc::VR_RT_Links ();
			qc::VR_Test_Check (float ((t92 == qbi::cvar_hget (G->cvarh_vr_run_test_b)) &&
			                          (G->total_monsters == qbi::cvar_hget (G->cvarh_vr_run_test_c))),
			                   QS ("the map's links and monsters as with it on"));
			bi::localcmd (QS ("vr_map_seed -1\nvr_runpick_pickups 1\nvr_run start\nmap e1m1\n"));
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
				bi::sprintf (QS ("run %g: its seed %g, the map's content seed %g"), t1, F (OFS_RETURN), G->vr_map_content_seed);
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
					bi::sprintf (QS ("a second new run, the same choices: another seed (%g, was %g), content seed (%g, was %g), pickups (hash %g, was %g)"),
					             t1,
					             t2,
					             G->vr_map_content_seed,
					             t3,
					             G->vr_rt_hash,
					             F (OFS_RETURN));
					qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				bi::cvar_set (QS ("vr_run_test_a"), Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
				bi::cvar_set (QS ("vr_run_test_b"), Str (QI (bi::ftos (qbi::cvar_hget (G->cvarh_vr_run_seed)).bits ())));
				bi::cvar_set (QS ("vr_run_test_c"), Str (QI (bi::ftos (G->vr_map_content_seed).bits ())));
				if (step == 13.0f)
				{
					bi::localcmd (QS ("vr_run start\nmap e1m1\n"));
					qc::VR_RT_To (14.0f, 1.0f);
				}
				else
				{
					bi::localcmd (QS ("save mp_rpk_seed\nchangelevel e1m2\n"));
					qc::VR_RT_To (15.0f, 1.0f);
				}
			}
			else if (step == 15.0f)
			{
				t0 = QCPP_SEQ (G->mapname, QS ("e1m2"));
				if (QI (t0))
				{
					t1 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					t1 = t1 == qbi::cvar_hget (G->cvarh_vr_run_test_b);
				}
				t0 = t0 && t1;
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_seed);
				bi::sprintf (QS ("changelevel to e1m2: the run's seed kept (%g)"), F (OFS_RETURN));
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				bi::localcmd (QS ("changelevel e1m1\n"));
				qc::VR_RT_To (16.0f, 1.0f);
			}
			else
			{
				if ((step == 16.0f) || (step == 18.0f))
				{
					qc::VR_RT_Layout (1.0f);
					what = step == 16.0f ? QS ("back on e1m1 in the run").id ()
					                     : QS ("the run's save loaded after another run").id ();
					t0 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					t0 = ((t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b)) &&
					      (G->vr_map_content_seed == qbi::cvar_hget (G->cvarh_vr_run_test_c))) &&
					     G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_a);
					t1 = qbi::cvar_hget (G->cvarh_vr_run_seed);
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_a);
					bi::sprintf (QS ("%s: its seed (%g), content seed (%g), pickups (hash %g, was %g)"),
					             what,
					             t1,
					             G->vr_map_content_seed,
					             G->vr_rt_hash,
					             F (OFS_RETURN));
					qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
					if (step == 16.0f)
					{
						bi::localcmd (QS ("vr_run start\nmap e1m1\n"));
						qc::VR_RT_To (17.0f, 1.0f);
					}
					else
					{
						bi::localcmd (QS ("vr_map_seed 0\nvr_runpick_pickups 0\n"));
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
							bi::sprintf (QS ("a third new run: another seed (%g)"), F (OFS_RETURN));
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							bi::localcmd (QS ("load mp_rpk_seed\n"));
							qc::VR_RT_To (18.0f, 1.0f);
							break;
						case 50:
							mode = qbi::cvar_hget (G->cvarh_vr_run_pickups);
							t0 = mode > 0.0f;
							bi::sprintf (QS ("%s: Randomized Pickups on (%g)"), G->mapname, mode);
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							t0 = mode == 1.0f;
							bi::sprintf (QS ("%s %s"),
							             G->mapname,
							             mode == 1.0f ? QS ("balanced").id () : QS ("anything goes").id ());
							qc::VR_RT_CheckLayout (t0, Str (QI (F (OFS_RETURN))));
							bi::cvar_set (QS ("vr_run_test_a"), Str (QI (bi::ftos (mode).bits ())));
							bi::cvar_set (QS ("vr_run_test_b"), Str (QI (bi::ftos (qc::VR_RT_Links ()).bits ())));
							bi::cvar_set (QS ("vr_run_test_c"), Str (QI (bi::ftos (G->total_monsters).bits ())));
							bi::localcmd (bi::sprintf (QS ("vr_run pickups 0\nmap %s\n"), G->mapname));
							qc::VR_RT_To (51.0f, 1.0f);
							break;
						case 51:
							t0 = !G->vr_rpk_seen;
							bi::sprintf (QS ("%s without it: nothing swapped"), G->mapname);
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							t0 = qc::VR_RT_Links ();
							t0 = t0 == qbi::cvar_hget (G->cvarh_vr_run_test_b) &&
							     G->total_monsters == qbi::cvar_hget (G->cvarh_vr_run_test_c);
							t1 = qc::VR_RT_Links ();
							t2 = qbi::cvar_hget (G->cvarh_vr_run_test_b);
							F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_run_test_c);
							bi::sprintf (QS ("%s: its links (%g, with it %g) and monsters (%g, with it %g) as with it on"),
							             G->mapname,
							             t1,
							             t2,
							             G->total_monsters,
							             F (OFS_RETURN));
							qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
							bi::localcmd (bi::sprintf (QS ("vr_run pickups %g\n"), qbi::cvar_hget (G->cvarh_vr_run_test_a)));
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
	QCPP_FN (VR_RT_Ironman);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float t0;
	float step = qbi::cvar_hget (G->cvarh_vr_run_test_step);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	qc::VR_RT_Resume (QS ("ironman"));
	float refused = qbi::cvar_hget (G->cvarh_vr_ironman_refused);
	switch (qcpp_case (step))
	{
		case 20:
			bi::cvar_set (QS ("vr_run_test_a"), Str (QI (bi::ftos (refused).bits ())));
			bi::localcmd (QS (
			    "vr_run ironman 1\nvr_run pickups 1\nvr_run glasscannon 1\nvr_run startgun 0\nvr_run startmelee 0\nvr_run meleeonly 0\nmap e1m1\n"));
			qc::VR_RT_To (21.0f, 1.0f);
			break;
		case 21:
			qc::VR_Test_Check (float ((qbi::cvar_hget (G->cvarh_vr_run_ironman) == 1.0f) &&
			                          QCPP_SEQ (G->mapname, QS ("e1m1"))),
			                   QS ("e1m1, Ironman on"));
			Ent (p).set (&qfields::items, (float)((int)E (p)->items | (int)qk::IT_ROCKET_LAUNCHER));
			Ent (p).set (&qfields::ammo_rockets, 50.0f);
			bi::localcmd (QS ("save mp_iron_test\n"));
			qc::VR_RT_To (22.0f, 0.0f);
			break;
		case 22:
			t0 = qbi::cvar_hget (G->cvarh_vr_run_test_a) + 1.0f;
			t0 = refused == t0;
			bi::sprintf (QS ("save refused (%g)"), refused);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (QS ("menu_save\n"));
			qc::VR_RT_To (23.0f, 0.0f);
			break;
		case 23:
			qc::VR_Test_Check (float (refused == (qbi::cvar_hget (G->cvarh_vr_run_test_a) + 2.0f)),
			                   QS ("the menu's Save refused"));
			bi::localcmd (QS ("changelevel e1m2\n"));
			qc::VR_RT_To (24.0f, 1.0f);
			break;
		case 24:
			t0 = QCPP_SEQ (G->mapname, QS ("e1m2")) && (float)((int)E (p)->items & (int)qk::IT_ROCKET_LAUNCHER) &&
			     (E (p)->ammo_rockets == 50.0f);
			bi::sprintf (QS ("e1m2 entered with e1m1's rocket launcher and 50 rockets (%g)"), E (p)->ammo_rockets);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::cvar_set (QS ("vr_run_test_b"), Str (QI (bi::ftos (E (p)->health).bits ())));
			qc::VR_RT_Layout (1.0f);
			bi::cvar_set (QS ("vr_run_test_c"), Str (QI (bi::ftos (G->vr_rt_hash).bits ())));
			Ent (p).set (&qfields::items, (float)((int)E (p)->items | (int)qk::IT_GRENADE_LAUNCHER));
			Ent (p).set (&qfields::ammo_rockets, 7.0f);
			qc::T_Damage (Ent (p), G->world, G->world, 5000.0f);
			qc::VR_Test_Check (float (E (p)->health <= 0.0f), QS ("killed"));
			qc::VR_RT_To (25.0f, 0.0f);
			break;
		case 25:
			// (its death's frames: the respawn waits for them as Quake's does)
			if (E (p)->deadflag < qk::DEAD_DEAD)
			{
				return;
			}
			qc::VR_Test_Check (float (!G->vr_death_menu_hold),
			                   QS ("dead: no death menu holds the respawn (no saves to load)"));
			{
				const SelfScope selfScope {Ent (p)};
				qc::respawn ();
			}
			qc::VR_RT_To (26.0f, 1.0f);
			break;
		case 26:
			t0 = QCPP_SEQ (G->mapname, QS ("e1m2"));
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_ironman_refused);
				t1 = t1 == (qbi::cvar_hget (G->cvarh_vr_run_test_a) + 2.0f);
			}
			qc::VR_Test_Check (float (t0 && t1), QS ("the respawn restarted e1m2 (not a save's load)"));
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
			bi::sprintf (QS ("e1m2's start loadout: the rocket launcher, 50 rockets (%g), no grenade launcher, health %g"),
			             E (p)->ammo_rockets,
			             E (p)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float ((qbi::cvar_hget (G->cvarh_vr_run_ironman) == 1.0f) &&
			                          (qbi::cvar_hget (G->cvarh_vr_run_pickups) == 1.0f) && (G->vr_rpk_swapped > 0.0f)),
			                   QS ("the run's choices kept (Ironman, Randomized Pickups: swapped again)"));
			qc::VR_RT_Layout (1.0f);
			t0 = G->vr_rt_hash == qbi::cvar_hget (G->cvarh_vr_run_test_c);
			bi::sprintf (QS ("the restarted e1m2's pickups as before the death (the run's seed: hash %g)"), G->vr_rt_hash);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (qc::VR_Run_TestCheck (0.0f, 1.0f, 0.0f),
			                   QS ("with Glass Cannon: vr_run_check's game checks"));
			bi::localcmd (QS (
			    "vr_runpick_ironman 0\nvr_runpick_pickups 0\nvr_runpick_glasscannon 0\nvr_run start\nsave mp_iron_test\n"));
			qc::VR_RT_To (27.0f, 0.0f);
			break;
		case 27:
			t0 = !qbi::cvar_hget (G->cvarh_vr_run_ironman);
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_run_test_a) + 2.0f;
				t1 = refused == t1;
			}
			qc::VR_Test_Check (float (t0 && t1), QS ("a new run without Ironman: its save not refused"));
			qc::VR_RT_End ();
			break;
	}
	qc::VR_RT_Store ();
}

// vr_run_test.qc:422
void VR_RunTest_Frame ()
{
	QCPP_FN (VR_RunTest_Frame);
	float ternary, ternary_77502;
	int ternary_77505;
	float ask = qbi::cvar_hget (G->cvarh_vr_runpickups_test);
	float iron = qbi::cvar_hget (G->cvarh_vr_ironman_test);
	if (ask || iron)
	{
		bi::cvar_set (QS ("vr_runpickups_test"), QS ("0"));
		bi::cvar_set (QS ("vr_ironman_test"), QS ("0"));
		bi::cvar_set (QS ("vr_run_test_tally"), QS ("0"));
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
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	G->vr_rt_frames = G->vr_rt_frames + 1.0f;
	if (G->vr_rt_frames > qk::VR_RT_GIVEUP)
	{
		if ((step >= 20.0f) && (step < 50.0f))
		{
			ternary_77505 = QS ("ironman").id ();
		}
		else
		{
			ternary_77505 = QS ("runpickups").id ();
		}
		qc::VR_RT_Resume (Str (ternary_77505));
		bi::sprintf (QS ("step %g timed out"), step);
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
		bi::dprint (bi::sprintf (QS ("runtest: step %g on %s\n"), step, G->mapname));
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
	QCPP_FN (VR_RLT_Blow);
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
		bi::cvar_set (QS ("vr_run_glasscannon"), QS ("0"));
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
	bi::cvar_set (QS ("vr_run_glasscannon"), Str (QI (bi::ftos (glass).bits ())));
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
	QCPP_FN (VR_Run_LaunchCheck);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		bi::bprint (QS ("runlaunch: no player\n"));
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
				bi::bprint (
				    bi::sprintf (QS ("runlaunch: %s lost %g (gun) and %g (hand) of a 3 blow, %g and %g without the run, glass cannon %g\n"),
				                 E (e)->classname.bits (),
				                 a,
				                 b,
				                 a0,
				                 b0,
				                 g_));
			}
			else
			{
				bi::dprint (
				    bi::sprintf (QS ("runlaunch: %s lost %g (gun) and %g (hand) of a 3 blow, %g and %g without the run\n"),
				                 E (e)->classname.bits (),
				                 a,
				                 b,
				                 a0,
				                 b0));
			}
			if (!QI (qc::VR_IsDummy (Ent (e))))
			{
				monster = 1.0f;
			}
		}
		float gun = (QCPP_SEQ (E (e)->classname, QS ("thrown_weapon")) ||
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
		bi::bprint (
		    bi::sprintf (QS ("runlaunch: %g of %g guns and ammunition refused, melee only %g\n"), refused, looked, m));
	}
	if (QCPP_SEQ (G->mapname, QS ("e1m1")))
	{
		if (!QI (qc::VR_Run_EnemiesCheck (count, random)))
		{
			ok = 0.0f;
		}
		if ((G->vr_rpk_swapped > 0.0f) != (pickups > 0.0f))
		{
			ok = 0.0f;
			bi::bprint (
			    bi::sprintf (QS ("runlaunch: %g pickups swapped, randomized pickups %g\n"), G->vr_rpk_swapped, pickups));
		}
	}
	bi::dprint (bi::sprintf (QS ("runlaunch: %s: %g struck, %g of %g guns and ammunition refused, %g pickups swapped\n"),
	                         G->mapname,
	                         blows,
	                         refused,
	                         looked,
	                         G->vr_rpk_swapped));
	return ok;
}

// vr_run_test.qc:566
float VR_Run_PresetLaunchCheck (float armed, float reload, float grunts)
{
	QCPP_FN (VR_Run_PresetLaunchCheck);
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
				t0 = QCPP_SEQ (E (e)->classname, QS ("monster_army"));
				if (!QI (t0))
				{
					t1 = QCPP_SEQ (E (e)->classname, QS ("monster_enforcer"));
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
		bi::bprint (
		    bi::sprintf (QS ("runlaunch: %s: %g armed humanoids, %g plain grunts and enforcers (armed %g); reload modes %g, the shotgun's %g (reload %g)\n"),
		                 G->mapname,
		                 ag,
		                 plain,
		                 armed,
		                 modes,
		                 shot,
		                 reload));
	}
	return ok;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
