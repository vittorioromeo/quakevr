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
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int nextent = 41;
constexpr int sprintf = 65;
constexpr int find = 17;
constexpr int localcmd = 39;
constexpr int dprint = 22;
constexpr int bprint = 21;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_run_test.qc:26
void VR_RT_To (float step, float load)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_To, 2);
	// cvar_set("vr_run_test_step", ftos(step));
	QBUILTIN(qb::ftos, step);
	QBUILTIN(qb::cvar_set, QSTR(53069, "vr_run_test_step"), F(OFS_RETURN));
	// vr_rt_load = load;
	G->vr_rt_load = load;
	// vr_rt_frames = 0;
	G->vr_rt_frames = 0.0f;
	// };
}

// vr_run_test.qc:33
void VR_RT_Resume (int tag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Resume, 2);
	float t;
	// VR_Test_Begin(tag); // (dprint: a broadcast before a map load never reaches the console)
	qc::VR_Test_Begin(tag);
	// float t = cvar_hget(cvarh_vr_run_test_tally);
	t = qbi::cvar_hget(G->cvarh_vr_run_test_tally);
	// vr_test_pass = floor(t / 1000);
	G->vr_test_pass = qbi::floor(t / 1000.0f);
	// vr_test_fail = t - vr_test_pass * 1000;
	G->vr_test_fail = t - (G->vr_test_pass * 1000.0f);
	// };
}

// vr_run_test.qc:41
void VR_RT_Store ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Store, 3);
	// cvar_set("vr_run_test_tally", ftos(vr_test_pass * 1000 + vr_test_fail));
	QBUILTIN(qb::ftos, (G->vr_test_pass * 1000.0f) + G->vr_test_fail);
	QBUILTIN(qb::cvar_set, QSTR(53070, "vr_run_test_tally"), F(OFS_RETURN));
	// };
}

// vr_run_test.qc:50
void VR_RT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_End, 2);
	// vr_test_flags = vr_test_flags | VR_TEST_ECHO;
	G->vr_test_flags = (float)((int)G->vr_test_flags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// VR_Test_Verdict();
	QCPP_CALL(333540, 0, qct::VR_Test_Verdict);
	// cvar_set("vr_run_test_tally", "0");
	I(OFS_PARM0) = QSTR(53070, "vr_run_test_tally");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(333543, 2, 49); // cvar_set
	// VR_RT_To(0, FALSE);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = G->cVR_OffHand;
	QCPP_CALL(333546, 2, qct::VR_RT_To);
	// };
}

// vr_run_test.qc:57
float VR_RT_Mod (float x, float m)
{
	const FnFrame frame (fnum::VR_RT_Mod, 2);
	float t0;
	// float(float x, float m) VR_RT_Mod = { return x - floor(x / m) * m; };
	t0 = qbi::floor(x / m) * m;
	return x - t0;
}

// vr_run_test.qc:67
void VR_RT_Layout (float balanced)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Layout, 8);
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
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_rpk_row < 0)
		if (E(e)->vr_rpk_row < 0.0f)
		{
			// if(e.vr_rpk_from) vr_rt_named++;
			if (E(e)->vr_rpk_from != 0.0f)
			{
				G->vr_rt_named = G->vr_rt_named + 1.0f;
			}
			// if(!(e.vr_rpk_from)) continue;
		}
		if (!QI(E(e)->vr_rpk_from))
		{
			// vr_rt_swapped++;
		}
		else
		{
			G->vr_rt_swapped = G->vr_rt_swapped + 1.0f;
			// float r0 = e.vr_rpk_from - 1;
			r0 = E(e)->vr_rpk_from - 1.0f;
			// float r = VR_RPK_RowOf(e);
			r = qc::VR_RPK_RowOf(e);
			// if(r < 0) { vr_rt_broken++; continue; }
			if (r < 0.0f)
			{
				G->vr_rt_broken = G->vr_rt_broken + 1.0f;
				// VR_RPK_Load(r0);
			}
			else
			{
				qc::VR_RPK_Load(r0);
				// float cat0 = vr_rpk_cat;
				cat0 = G->vr_rpk_cat;
				// float tier0 = vr_rpk_tier;
				tier0 = G->vr_rpk_tier;
				// float gun0 = FALSE;
				gun0 = 0.0f;
				// if(vr_rpk_cat == RPK_WEAPON) gun0 = VR_RunMeleeOnly_Refuses(vr_rpk_wid);
				if (G->vr_rpk_cat == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
				{
					gun0 = qc::VR_RunMeleeOnly_Refuses(G->vr_rpk_wid);
				}
				// VR_RPK_Load(r);
				qc::VR_RPK_Load(r);
				// if(vr_rpk_cat != cat0) vr_rt_crossed++;
				if (G->vr_rpk_cat != cat0)
				{
					G->vr_rt_crossed = G->vr_rt_crossed + 1.0f;
				}
				// if(vr_rpk_cat == RPK_WEAPON && !gun0)
				if ((G->vr_rpk_cat == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (!gun0))
				{
					// if(VR_RunMeleeOnly_Refuses(vr_rpk_wid)) vr_rt_guns++;
					t0 = qc::VR_RunMeleeOnly_Refuses(G->vr_rpk_wid) != 0.0f;
					if (QI(t0))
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
						t0 = qbi::fabs(G->vr_rpk_tier - tier0) > 1.0f;
						if (QI(t0))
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
						t0 = E(e)->vr_rpk_mask;
						t0 = (float)((int)t0 & (int)qc::VR_RPK_AmmoBit(G->vr_rpk_aid));
						if (!QI(t0))
						{
							ok = G->cVR_OffHand;
						}
						// if(!ok)
					}
					if (!QI(ok))
					{
						// vr_rt_broken++;
						G->vr_rt_broken = G->vr_rt_broken + 1.0f;
						// e.origin, r0, tier0, e.vr_rpk_mask));
						qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60868, "%s: %s at %v replaced row %g (tier %g, ammo mask %g)\n"), G->vr_test_tag, E(e)->classname.bits (), E(e)->origin, r0, tier0, E(e)->vr_rpk_mask)));
					}
					// vr_rt_hash = VR_RT_Mod(vr_rt_hash + (r + 1) * (1 + VR_RT_Mod(fabs(rint(e.origin_x)), 997) +
				}
				t0 = r + 1.0f;
				t1 = 1.0f + qc::VR_RT_Mod(qbi::fabs(qbi::rint(E(e)->origin.x)), 997.0f);
				// 3 * VR_RT_Mod(fabs(rint(e.origin_y)), 991)), 65521);
				t2 = 3.0f * qc::VR_RT_Mod(qbi::fabs(qbi::rint(E(e)->origin.y)), 991.0f);
				G->vr_rt_hash = qc::VR_RT_Mod(G->vr_rt_hash + (t0 * (t1 + t2)), 65521.0f);
				// }
			}
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// };
}

// vr_run_test.qc:123
float VR_RT_Links ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Links, 3);
	float t1 = F(86140); // (read before written on a path: the VM's slot)
	float n;
	int e, t, t0;
	// float n = 0;
	n = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.target != "")
		if (QI(QCPP_SNE(E(e)->target, QSTR(53425, ""))))
		{
			// entity t = find(world, targetname, e.target);
			t = QBUILTINI(qb::find, G->world, fld::targetname, E(e)->target.bits ());
			// if(!t) n++;
			if (!t)
			{
				n = n + 1.0f;
				// else if(t.classname == "trigger_counter") n += 1000;
			}
			else if (QCPP_SEQ(E(t)->classname, QSTR(57223, "trigger_counter")))
			{
				n = n + 1000.0f;
			}
			// if(e.killtarget != "" && !find(world, targetname, e.killtarget)) n++;
		}
		t0 = QI(QCPP_SNE(E(e)->killtarget, QSTR(53425, "")));
		if (t0)
		{
			t1 = QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::targetname, E(e)->killtarget.bits ()));
		}
		if (QF(t0) && t1)
		{
			n = n + 1.0f;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// return n;
	return n;
}

// vr_run_test.qc:140
void VR_RT_CheckLayout (float balanced, int what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_CheckLayout, 2);
	float t0;
	int ternary;
	// VR_RT_Layout(balanced);
	qc::VR_RT_Layout(balanced);
	// VR_Test_Check(vr_rt_swapped > 0 && vr_rpk_swapped == vr_rt_swapped, sprintf("%s: %g of %g items swapped, %g of them "
	t0 = (G->vr_rt_swapped > 0.0f) && (G->vr_rpk_swapped == G->vr_rt_swapped);
	// "in place (%g kept for the map)", what, vr_rpk_swapped, vr_rpk_seen, vr_rt_swapped, vr_rpk_kept));
	QBUILTIN(qb::sprintf, QSTR(60872, "%s: %g of %g items swapped, %g of them in place (%g kept for..."), what, G->vr_rpk_swapped, G->vr_rpk_seen, G->vr_rt_swapped, G->vr_rpk_kept);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(!vr_rt_broken, sprintf("%s: every swap %s (%g broken)", what,
	t0 = !G->vr_rt_broken;
	// balanced ? "of its kind and tier, ammo of a held or nearby gun" : "a kind of the table", vr_rt_broken));
	if (balanced != 0.0f)
	{
		ternary = QSTR(60874, "of its kind and tier, ammo of a held or nearby gun");
	}
	else
	{
		ternary = QSTR(60875, "a kind of the table");
	}
	QBUILTIN(qb::sprintf, QSTR(60873, "%s: every swap %s (%g broken)"), what, ternary, G->vr_rt_broken);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(!vr_rt_named, sprintf("%s: the items the map names or counts kept (%g)", what, vr_rpk_kept));
	t0 = !G->vr_rt_named;
	QBUILTIN(qb::sprintf, QSTR(60876, "%s: the items the map names or counts kept (%g)"), what, G->vr_rpk_kept);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// };
}

// vr_run_test.qc:150
void VR_RT_Pickups ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Pickups, 2);
	float t1 = F(77506); // (read before written on a path: the VM's slot)
	float step, mode, t0, t2, t3;
	[[maybe_unused]] int p;
	int what, ternary, ternary_77504;
	// float step = cvar_hget(cvarh_vr_run_test_step);
	step = qbi::cvar_hget(G->cvarh_vr_run_test_step);
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// VR_RT_Resume("runpickups");
	qc::VR_RT_Resume(QSTR(60877, "runpickups"));
	// if(step == 1)
	switch (qcpp_case(step))
	{
	case 1:
		// cvar_set("vr_run_seed", "777");
		QBUILTIN(qb::cvar_set, QSTR(53063, "vr_run_seed"), QSTR(60878, "777"));
		// localcmd("vr_run pickups 1\nvr_run meleeonly 0\nvr_run ironman 0\nvr_run glasscannon 0\nmap e1m1\n");
		QBUILTIN(qb::localcmd, QSTR(60879, "vr_run pickups 1\nvr_run meleeonly 0\nvr_run ironman 0\nvr_run ..."));
		// VR_RT_To(2, TRUE);
		qc::VR_RT_To(2.0f, G->TRUE_);
		// else if(step == 2)
		break;
	case 2:
		// VR_Test_Check(mapname == "e1m1" && cvar_hget(cvarh_vr_run_pickups) == 1, "e1m1, Balanced");
		t0 = QCPP_SEQ(G->mapname, QSTR(56156, "e1m1"));
		if (QI(t0))
		{
			t1 = qbi::cvar_hget(G->cvarh_vr_run_pickups) == 1.0f;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(60880, "e1m1, Balanced"));
		// VR_RT_CheckLayout(TRUE, "e1m1 balanced");
		qc::VR_RT_CheckLayout(G->TRUE_, QSTR(60881, "e1m1 balanced"));
		// VR_Test_Check(!VR_RPK_Unclassified(), "every weapon with a map pickup classified (its weapons.txt pickup_tier)");
		qc::VR_Test_Check(float(!qc::VR_RPK_Unclassified()), QSTR(60882, "every weapon with a map pickup classified (its weapons.txt p..."));
		// cvar_set("vr_run_test_a", ftos(vr_rt_hash));
		QBUILTIN(qb::ftos, G->vr_rt_hash);
		QBUILTIN(qb::cvar_set, QSTR(53066, "vr_run_test_a"), F(OFS_RETURN));
		// cvar_set("vr_run_test_b", ftos(VR_RT_Links()));
		QBUILTIN(qb::ftos, qc::VR_RT_Links());
		QBUILTIN(qb::cvar_set, QSTR(53067, "vr_run_test_b"), F(OFS_RETURN));
		// cvar_set("vr_run_test_c", ftos(total_monsters));
		QBUILTIN(qb::ftos, G->total_monsters);
		QBUILTIN(qb::cvar_set, QSTR(53068, "vr_run_test_c"), F(OFS_RETURN));
		// localcmd("vr_run pickups 1\nmap e1m1\n");
		QBUILTIN(qb::localcmd, QSTR(60883, "vr_run pickups 1\nmap e1m1\n"));
		// VR_RT_To(3, TRUE);
		qc::VR_RT_To(3.0f, G->TRUE_);
		// else if(step == 3)
		break;
	case 3:
		// VR_RT_Layout(TRUE);
		qc::VR_RT_Layout(G->TRUE_);
		// VR_Test_Check(vr_rt_hash == cvar_hget(cvarh_vr_run_test_a) && vr_rt_swapped > 0,
		t0 = (G->vr_rt_hash == qbi::cvar_hget(G->cvarh_vr_run_test_a)) && (G->vr_rt_swapped > 0.0f);
		// sprintf("e1m1 again, the run's seed: the same pickups (hash %g, was %g)", vr_rt_hash, cvar_hget(cvarh_vr_run_test_a)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_test_a);
		QBUILTIN(qb::sprintf, QSTR(60884, "e1m1 again, the run's seed: the same pickups (hash %g, was %..."), G->vr_rt_hash, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_RT_Links() == cvar_hget(cvarh_vr_run_test_b), sprintf("the map's links as before (%g)", VR_RT_Links()));
		F(OFS_RETURN) = qc::VR_RT_Links();
		t0 = F(OFS_RETURN);
		t0 = t0 == qbi::cvar_hget(G->cvarh_vr_run_test_b);
		F(OFS_RETURN) = qc::VR_RT_Links();
		QBUILTIN(qb::sprintf, QSTR(60885, "the map's links as before (%g)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("save mp_rpk_test\n");
		QBUILTIN(qb::localcmd, QSTR(60886, "save mp_rpk_test\n"));
		// VR_RT_To(4, FALSE);
		qc::VR_RT_To(4.0f, G->cVR_OffHand);
		// else if(step == 4)
		break;
	case 4:
		// localcmd("vr_run pickups 0\nload mp_rpk_test\n");
		QBUILTIN(qb::localcmd, QSTR(60887, "vr_run pickups 0\nload mp_rpk_test\n"));
		// VR_RT_To(5, TRUE);
		qc::VR_RT_To(5.0f, G->TRUE_);
		// else if(step == 5)
		break;
	case 5:
		// VR_RT_Layout(TRUE);
		qc::VR_RT_Layout(G->TRUE_);
		// VR_Test_Check(cvar_hget(cvarh_vr_run_pickups) == 1, "the save loaded: the run's Randomized Pickups back (it was set off)");
		qc::VR_Test_Check(float(qbi::cvar_hget(G->cvarh_vr_run_pickups) == 1.0f), QSTR(60888, "the save loaded: the run's Randomized Pickups back (it was s..."));
		// VR_Test_Check(vr_rt_hash == cvar_hget(cvarh_vr_run_test_a), sprintf("the save loaded: its pickups (hash %g)", vr_rt_hash));
		t0 = G->vr_rt_hash == qbi::cvar_hget(G->cvarh_vr_run_test_a);
		QBUILTIN(qb::sprintf, QSTR(60889, "the save loaded: its pickups (hash %g)"), G->vr_rt_hash);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("changelevel e1m2\n");
		QBUILTIN(qb::localcmd, QSTR(60890, "changelevel e1m2\n"));
		// VR_RT_To(6, TRUE);
		qc::VR_RT_To(6.0f, G->TRUE_);
		// else if(step == 6)
		break;
	case 6:
		// VR_Test_Check(mapname == "e1m2" && cvar_hget(cvarh_vr_run_pickups) == 1, "changelevel to e1m2: still Balanced");
		t0 = QCPP_SEQ(G->mapname, QSTR(60891, "e1m2"));
		if (QI(t0))
		{
			t1 = qbi::cvar_hget(G->cvarh_vr_run_pickups) == 1.0f;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(60892, "changelevel to e1m2: still Balanced"));
		// VR_RT_CheckLayout(TRUE, "e1m2 balanced");
		qc::VR_RT_CheckLayout(G->TRUE_, QSTR(60893, "e1m2 balanced"));
		// cvar_set("vr_run_test_a", ftos(vr_rt_hash));
		QBUILTIN(qb::ftos, G->vr_rt_hash);
		QBUILTIN(qb::cvar_set, QSTR(53066, "vr_run_test_a"), F(OFS_RETURN));
		// localcmd("vr_run_seed 4242\nvr_run pickups 1\nmap e1m2\n");
		QBUILTIN(qb::localcmd, QSTR(60894, "vr_run_seed 4242\nvr_run pickups 1\nmap e1m2\n"));
		// VR_RT_To(10, TRUE);
		qc::VR_RT_To(10.0f, G->TRUE_);
		// else if(step == 10)
		break;
	case 10:
		// VR_RT_Layout(TRUE);
		qc::VR_RT_Layout(G->TRUE_);
		// VR_Test_Check(vr_rt_hash != cvar_hget(cvarh_vr_run_test_a) && vr_rt_swapped > 0,
		t0 = (G->vr_rt_hash != qbi::cvar_hget(G->cvarh_vr_run_test_a)) && (G->vr_rt_swapped > 0.0f);
		// cvar_hget(cvarh_vr_run_test_a)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_test_a);
		QBUILTIN(qb::sprintf, QSTR(60895, "another run's seed: other pickups on e1m2 (hash %g, the firs..."), G->vr_rt_hash, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("load mp_rpk_test\n");
		QBUILTIN(qb::localcmd, QSTR(60896, "load mp_rpk_test\n"));
		// VR_RT_To(11, TRUE);
		qc::VR_RT_To(11.0f, G->TRUE_);
		// else if(step == 11)
		break;
	case 11:
		// VR_Test_Check(cvar_hget(cvarh_vr_run_seed) == 777,
		t0 = qbi::cvar_hget(G->cvarh_vr_run_seed) == 777.0f;
		// sprintf("the first run's save loaded: its seed back (%g, the other run's 4242)", cvar_hget(cvarh_vr_run_seed)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_seed);
		QBUILTIN(qb::sprintf, QSTR(60898, "the first run's save loaded: its seed back (%g, the other ru..."), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("changelevel e1m2\n");
		QBUILTIN(qb::localcmd, QSTR(60890, "changelevel e1m2\n"));
		// VR_RT_To(12, TRUE);
		qc::VR_RT_To(12.0f, G->TRUE_);
		// else if(step == 12)
		break;
	case 12:
		// VR_RT_Layout(TRUE);
		qc::VR_RT_Layout(G->TRUE_);
		// VR_Test_Check(mapname == "e1m2" && vr_rt_hash == cvar_hget(cvarh_vr_run_test_a),
		t0 = QCPP_SEQ(G->mapname, QSTR(60891, "e1m2"));
		if (QI(t0))
		{
			t1 = G->vr_rt_hash == qbi::cvar_hget(G->cvarh_vr_run_test_a);
		}
		t0 = t0 && t1;
		// cvar_hget(cvarh_vr_run_test_a)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_test_a);
		QBUILTIN(qb::sprintf, QSTR(60899, "changelevel to e1m2 after the load: the saved run's pickups ..."), G->vr_rt_hash, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("vr_run pickups 2\nvr_run meleeonly 1\nvr_run glasscannon 1\nvr_run startgun 0\nvr_run startmelee 0\nmap e1m1\n");
		QBUILTIN(qb::localcmd, QSTR(60900, "vr_run pickups 2\nvr_run meleeonly 1\nvr_run glasscannon 1\nvr_..."));
		// VR_RT_To(7, TRUE);
		qc::VR_RT_To(7.0f, G->TRUE_);
		// else if(step == 7)
		break;
	case 7:
		// VR_RT_CheckLayout(FALSE, "e1m1 anything goes, melee only");
		qc::VR_RT_CheckLayout(G->cVR_OffHand, QSTR(60901, "e1m1 anything goes, melee only"));
		// VR_Test_Check(vr_rt_crossed > 0, sprintf("anything goes: %g items of another kind", vr_rt_crossed));
		t0 = G->vr_rt_crossed > 0.0f;
		QBUILTIN(qb::sprintf, QSTR(60902, "anything goes: %g items of another kind"), G->vr_rt_crossed);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(!vr_rt_guns, sprintf("melee only: no gun where there was none (%g)", vr_rt_guns));
		t0 = !G->vr_rt_guns;
		QBUILTIN(qb::sprintf, QSTR(60903, "melee only: no gun where there was none (%g)"), G->vr_rt_guns);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_RT_Links() == cvar_hget(cvarh_vr_run_test_b) && total_monsters == cvar_hget(cvarh_vr_run_test_c),
		F(OFS_RETURN) = qc::VR_RT_Links();
		t0 = F(OFS_RETURN);
		t0 = t0 == qbi::cvar_hget(G->cvarh_vr_run_test_b);
		if (QI(t0))
		{
			t1 = G->total_monsters == qbi::cvar_hget(G->cvarh_vr_run_test_c);
		}
		t0 = t0 && t1;
		// sprintf("the map's links (%g) and monsters (%g) as before", VR_RT_Links(), total_monsters));
		F(OFS_RETURN) = qc::VR_RT_Links();
		QBUILTIN(qb::sprintf, QSTR(60904, "the map's links (%g) and monsters (%g) as before"), F(OFS_RETURN), G->total_monsters);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_Run_TestCheck(RUN_SG_NOTHING * 10 + RUN_SM_AXE, 1, 1), "with Glass Cannon and Melee Only (the axe start): vr_run_check's game checks");
		qc::VR_Test_Check(qc::VR_Run_TestCheck(30.0f, 1.0f, 1.0f), QSTR(60905, "with Glass Cannon and Melee Only (the axe start): vr_run_che..."));
		// localcmd("vr_runpick_pickups 0\nvr_runpick_meleeonly 0\nvr_runpick_glasscannon 0\nvr_run start\nmap e1m1\n");
		QBUILTIN(qb::localcmd, QSTR(60906, "vr_runpick_pickups 0\nvr_runpick_meleeonly 0\nvr_runpick_glass..."));
		// VR_RT_To(8, TRUE);
		qc::VR_RT_To(8.0f, G->TRUE_);
		// else if(step == 8)
		break;
	case 8:
		// VR_RT_Layout(FALSE);
		qc::VR_RT_Layout(G->cVR_OffHand);
		// VR_Test_Check(cvar_hget(cvarh_vr_run_pickups) == 0 && !vr_rt_swapped && !vr_rpk_seen,
		t0 = qbi::cvar_hget(G->cvarh_vr_run_pickups) == 0.0f;
		t0 = t0 && (!G->vr_rt_swapped);
		t1 = !G->vr_rpk_seen;
		t0 = t0 && t1;
		// sprintf("a new run without it: nothing swapped (%g)", vr_rt_swapped));
		QBUILTIN(qb::sprintf, QSTR(60907, "a new run without it: nothing swapped (%g)"), G->vr_rt_swapped);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_RT_Links() == cvar_hget(cvarh_vr_run_test_b) && total_monsters == cvar_hget(cvarh_vr_run_test_c),
		F(OFS_RETURN) = qc::VR_RT_Links();
		t0 = F(OFS_RETURN);
		t0 = t0 == qbi::cvar_hget(G->cvarh_vr_run_test_b);
		if (QI(t0))
		{
			t1 = G->total_monsters == qbi::cvar_hget(G->cvarh_vr_run_test_c);
		}
		// "the map's links and monsters as with it on");
		qc::VR_Test_Check(float(t0 && t1), QSTR(60908, "the map's links and monsters as with it on"));
		// localcmd("vr_map_seed -1\nvr_runpick_pickups 1\nvr_run start\nmap e1m1\n");
		QBUILTIN(qb::localcmd, QSTR(60909, "vr_map_seed -1\nvr_runpick_pickups 1\nvr_run start\nmap e1m1\n"));
		// VR_RT_To(13, TRUE);
		qc::VR_RT_To(13.0f, G->TRUE_);
		// else if(step == 13 || step == 14)
		break;
	default:
		t1 = step == 14.0f;
		if ((step == 13.0f) || t1)
		{
			// VR_RT_Layout(TRUE);
			qc::VR_RT_Layout(G->TRUE_);
			// VR_Test_Check(vr_map_content_seed > 0 && cvar_hget(cvarh_vr_run_seed) > 0, sprintf("run %g: its seed %g, the map's "
			t0 = G->vr_map_content_seed > 0.0f && qbi::cvar_hget(G->cvarh_vr_run_seed) > 0.0f;
			// "content seed %g", step - 12, cvar_hget(cvarh_vr_run_seed), vr_map_content_seed));
			t1 = step - 12.0f;
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_seed);
			QBUILTIN(qb::sprintf, QSTR(60910, "run %g: its seed %g, the map's content seed %g"), t1, F(OFS_RETURN), G->vr_map_content_seed);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// if(step == 14)
			if (step == 14.0f)
			{
				// VR_Test_Check(cvar_hget(cvarh_vr_run_seed) != cvar_hget(cvarh_vr_run_test_b) &&
				t0 = qbi::cvar_hget(G->cvarh_vr_run_seed);
				t0 = t0 != qbi::cvar_hget(G->cvarh_vr_run_test_b);
				if (QI(t0))
				{
					// vr_map_content_seed != cvar_hget(cvarh_vr_run_test_c) && vr_rt_hash != cvar_hget(cvarh_vr_run_test_a),
					t1 = G->vr_map_content_seed != qbi::cvar_hget(G->cvarh_vr_run_test_c);
				}
				t0 = (t0 && t1) && G->vr_rt_hash != qbi::cvar_hget(G->cvarh_vr_run_test_a);
				// "pickups (hash %g, was %g)", cvar_hget(cvarh_vr_run_seed), cvar_hget(cvarh_vr_run_test_b),
				t1 = qbi::cvar_hget(G->cvarh_vr_run_seed);
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_test_b);
				// vr_map_content_seed, cvar_hget(cvarh_vr_run_test_c), vr_rt_hash, cvar_hget(cvarh_vr_run_test_a)));
				t2 = F(OFS_RETURN);
				t3 = qbi::cvar_hget(G->cvarh_vr_run_test_c);
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_test_a);
				QBUILTIN(qb::sprintf, QSTR(60911, "a second new run, the same choices: another seed (%g, was %g..."), t1, t2, G->vr_map_content_seed, t3, G->vr_rt_hash, F(OFS_RETURN));
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			}
			// cvar_set("vr_run_test_a", ftos(vr_rt_hash));
			QBUILTIN(qb::ftos, G->vr_rt_hash);
			QBUILTIN(qb::cvar_set, QSTR(53066, "vr_run_test_a"), F(OFS_RETURN));
			// cvar_set("vr_run_test_b", ftos(cvar_hget(cvarh_vr_run_seed)));
			QBUILTIN(qb::ftos, qbi::cvar_hget(G->cvarh_vr_run_seed));
			QBUILTIN(qb::cvar_set, QSTR(53067, "vr_run_test_b"), F(OFS_RETURN));
			// cvar_set("vr_run_test_c", ftos(vr_map_content_seed));
			QBUILTIN(qb::ftos, G->vr_map_content_seed);
			QBUILTIN(qb::cvar_set, QSTR(53068, "vr_run_test_c"), F(OFS_RETURN));
			// if(step == 13)
			if (step == 13.0f)
			{
				// localcmd("vr_run start\nmap e1m1\n");
				QBUILTIN(qb::localcmd, QSTR(60912, "vr_run start\nmap e1m1\n"));
				// VR_RT_To(14, TRUE);
				qc::VR_RT_To(14.0f, G->TRUE_);
				// else
				// localcmd("save mp_rpk_seed\nchangelevel e1m2\n");
			}
			else
			{
				QBUILTIN(qb::localcmd, QSTR(60913, "save mp_rpk_seed\nchangelevel e1m2\n"));
				// VR_RT_To(15, TRUE);
				qc::VR_RT_To(15.0f, G->TRUE_);
				// else if(step == 15)
			}
		}
		else if (step == 15.0f)
		{
			// VR_Test_Check(mapname == "e1m2" && cvar_hget(cvarh_vr_run_seed) == cvar_hget(cvarh_vr_run_test_b),
			t0 = QCPP_SEQ(G->mapname, QSTR(60891, "e1m2"));
			if (QI(t0))
			{
				t1 = qbi::cvar_hget(G->cvarh_vr_run_seed);
				t1 = t1 == qbi::cvar_hget(G->cvarh_vr_run_test_b);
			}
			t0 = t0 && t1;
			// sprintf("changelevel to e1m2: the run's seed kept (%g)", cvar_hget(cvarh_vr_run_seed)));
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_seed);
			QBUILTIN(qb::sprintf, QSTR(60914, "changelevel to e1m2: the run's seed kept (%g)"), F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// localcmd("changelevel e1m1\n");
			QBUILTIN(qb::localcmd, QSTR(60915, "changelevel e1m1\n"));
			// VR_RT_To(16, TRUE);
			qc::VR_RT_To(16.0f, G->TRUE_);
			// else if(step == 16 || step == 18)
		}
		else
		{
			t1 = step == 18.0f;
			if ((step == 16.0f) || t1)
			{
				// VR_RT_Layout(TRUE);
				qc::VR_RT_Layout(G->TRUE_);
				// string what = step == 16 ? "back on e1m1 in the run" : "the run's save loaded after another run";
				if (step == 16.0f)
				{
					ternary = QSTR(60916, "back on e1m1 in the run");
				}
				else
				{
					ternary = QSTR(60917, "the run's save loaded after another run");
				}
				what = ternary;
				// VR_Test_Check(cvar_hget(cvarh_vr_run_seed) == cvar_hget(cvarh_vr_run_test_b) &&
				t0 = qbi::cvar_hget(G->cvarh_vr_run_seed);
				t0 = t0 == qbi::cvar_hget(G->cvarh_vr_run_test_b);
				if (QI(t0))
				{
					// vr_map_content_seed == cvar_hget(cvarh_vr_run_test_c) && vr_rt_hash == cvar_hget(cvarh_vr_run_test_a),
					t1 = G->vr_map_content_seed == qbi::cvar_hget(G->cvarh_vr_run_test_c);
				}
				t0 = (t0 && t1) && G->vr_rt_hash == qbi::cvar_hget(G->cvarh_vr_run_test_a);
				// sprintf("%s: its seed (%g), content seed (%g), pickups (hash %g, was %g)", what, cvar_hget(cvarh_vr_run_seed),
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_seed);
				// vr_map_content_seed, vr_rt_hash, cvar_hget(cvarh_vr_run_test_a)));
				t1 = F(OFS_RETURN);
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_test_a);
				QBUILTIN(qb::sprintf, QSTR(60918, "%s: its seed (%g), content seed (%g), pickups (hash %g, was ..."), what, t1, G->vr_map_content_seed, G->vr_rt_hash, F(OFS_RETURN));
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// if(step == 16)
				if (step == 16.0f)
				{
					// localcmd("vr_run start\nmap e1m1\n");
					QBUILTIN(qb::localcmd, QSTR(60912, "vr_run start\nmap e1m1\n"));
					// VR_RT_To(17, TRUE);
					qc::VR_RT_To(17.0f, G->TRUE_);
					// else
					// localcmd("vr_map_seed 0\nvr_runpick_pickups 0\n");
				}
				else
				{
					QBUILTIN(qb::localcmd, QSTR(60919, "vr_map_seed 0\nvr_runpick_pickups 0\n"));
					// VR_RT_End();
					qc::VR_RT_End();
					// else if(step == 17)
				}
			}
			else if (step == 17.0f)
			{
				// VR_Test_Check(cvar_hget(cvarh_vr_run_seed) != cvar_hget(cvarh_vr_run_test_b),
				t0 = qbi::cvar_hget(G->cvarh_vr_run_seed);
				t0 = t0 != qbi::cvar_hget(G->cvarh_vr_run_test_b);
				// sprintf("a third new run: another seed (%g)", cvar_hget(cvarh_vr_run_seed)));
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_seed);
				QBUILTIN(qb::sprintf, QSTR(60920, "a third new run: another seed (%g)"), F(OFS_RETURN));
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// localcmd("load mp_rpk_seed\n");
				QBUILTIN(qb::localcmd, QSTR(60921, "load mp_rpk_seed\n"));
				// VR_RT_To(18, TRUE);
				qc::VR_RT_To(18.0f, G->TRUE_);
				// else if(step == 50)
			}
			else if (step == 50.0f)
			{
				// float mode = cvar_hget(cvarh_vr_run_pickups);
				mode = qbi::cvar_hget(G->cvarh_vr_run_pickups);
				// VR_Test_Check(mode > 0, sprintf("%s: Randomized Pickups on (%g)", mapname, mode));
				t0 = mode > 0.0f;
				QBUILTIN(qb::sprintf, QSTR(60922, "%s: Randomized Pickups on (%g)"), G->mapname, mode);
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// VR_RT_CheckLayout(mode == 1, sprintf("%s %s", mapname, mode == 1 ? "balanced" : "anything goes"));
				t0 = mode == 1.0f;
				if (mode == 1.0f)
				{
					ternary_77504 = QSTR(57198, "balanced");
				}
				else
				{
					ternary_77504 = QSTR(57197, "anything goes");
				}
				QBUILTIN(qb::sprintf, QSTR(56300, "%s %s"), G->mapname, ternary_77504);
				qc::VR_RT_CheckLayout(t0, QI(F(OFS_RETURN)));
				// cvar_set("vr_run_test_a", ftos(mode));
				QBUILTIN(qb::ftos, mode);
				QBUILTIN(qb::cvar_set, QSTR(53066, "vr_run_test_a"), F(OFS_RETURN));
				// cvar_set("vr_run_test_b", ftos(VR_RT_Links()));
				QBUILTIN(qb::ftos, qc::VR_RT_Links());
				QBUILTIN(qb::cvar_set, QSTR(53067, "vr_run_test_b"), F(OFS_RETURN));
				// cvar_set("vr_run_test_c", ftos(total_monsters));
				QBUILTIN(qb::ftos, G->total_monsters);
				QBUILTIN(qb::cvar_set, QSTR(53068, "vr_run_test_c"), F(OFS_RETURN));
				// localcmd(sprintf("vr_run pickups 0\nmap %s\n", mapname));
				QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60923, "vr_run pickups 0\nmap %s\n"), G->mapname));
				// VR_RT_To(51, TRUE);
				qc::VR_RT_To(51.0f, G->TRUE_);
				// else if(step == 51)
			}
			else if (step == 51.0f)
			{
				// VR_Test_Check(!vr_rpk_seen, sprintf("%s without it: nothing swapped", mapname));
				t0 = !G->vr_rpk_seen;
				QBUILTIN(qb::sprintf, QSTR(60924, "%s without it: nothing swapped"), G->mapname);
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// VR_Test_Check(VR_RT_Links() == cvar_hget(cvarh_vr_run_test_b) && total_monsters == cvar_hget(cvarh_vr_run_test_c),
				F(OFS_RETURN) = qc::VR_RT_Links();
				t0 = F(OFS_RETURN);
				t0 = t0 == qbi::cvar_hget(G->cvarh_vr_run_test_b) && G->total_monsters == qbi::cvar_hget(G->cvarh_vr_run_test_c);
				// sprintf("%s: its links (%g, with it %g) and monsters (%g, with it %g) as with it on", mapname, VR_RT_Links(),
				F(OFS_RETURN) = qc::VR_RT_Links();
				// cvar_hget(cvarh_vr_run_test_b), total_monsters, cvar_hget(cvarh_vr_run_test_c)));
				t1 = F(OFS_RETURN);
				t2 = qbi::cvar_hget(G->cvarh_vr_run_test_b);
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_test_c);
				QBUILTIN(qb::sprintf, QSTR(60925, "%s: its links (%g, with it %g) and monsters (%g, with it %g)..."), G->mapname, t1, t2, G->total_monsters, F(OFS_RETURN));
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// localcmd(sprintf("vr_run pickups %g\n", cvar_hget(cvarh_vr_run_test_a)));
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_run_test_a);
				QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60926, "vr_run pickups %g\n"), F(OFS_RETURN)));
				// VR_RT_End();
				qc::VR_RT_End();
			}
			// VR_RT_Store();
		}
		break;
	}
	qc::VR_RT_Store();
	// };
}

// vr_run_test.qc:339
void VR_RT_Ironman ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Ironman, 2);
	float t1 = F(77504); // (read before written on a path: the VM's slot)
	float step, refused, t0, t2;
	int p, oldself;
	// float step = cvar_hget(cvarh_vr_run_test_step);
	step = qbi::cvar_hget(G->cvarh_vr_run_test_step);
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// VR_RT_Resume("ironman");
	qc::VR_RT_Resume(QSTR(60927, "ironman"));
	// float refused = cvar_hget(cvarh_vr_ironman_refused);
	refused = qbi::cvar_hget(G->cvarh_vr_ironman_refused);
	// if(step == 20)
	switch (qcpp_case(step))
	{
	case 20:
		// cvar_set("vr_run_test_a", ftos(refused));
		QBUILTIN(qb::ftos, refused);
		QBUILTIN(qb::cvar_set, QSTR(53066, "vr_run_test_a"), F(OFS_RETURN));
		// "map e1m1\n");
		QBUILTIN(qb::localcmd, QSTR(60928, "vr_run ironman 1\nvr_run pickups 1\nvr_run glasscannon 1\nvr_ru..."));
		// VR_RT_To(21, TRUE);
		qc::VR_RT_To(21.0f, G->TRUE_);
		// else if(step == 21)
		break;
	case 21:
		// VR_Test_Check(cvar_hget(cvarh_vr_run_ironman) == 1 && mapname == "e1m1", "e1m1, Ironman on");
		t0 = qbi::cvar_hget(G->cvarh_vr_run_ironman) == 1.0f;
		qc::VR_Test_Check(float(t0 && float(QCPP_SEQ(G->mapname, QSTR(56156, "e1m1")))), QSTR(60929, "e1m1, Ironman on"));
		// p.items = p.items | IT_ROCKET_LAUNCHER;
		Ent (p).set (&qfields::items, (float)((int)E(p)->items | (int)G->FL_MONSTER_));
		// p.ammo_rockets = 50;
		Ent (p).set (&qfields::ammo_rockets, 50.0f);
		// localcmd("save mp_iron_test\n");
		QBUILTIN(qb::localcmd, QSTR(60930, "save mp_iron_test\n"));
		// VR_RT_To(22, FALSE);
		qc::VR_RT_To(22.0f, G->cVR_OffHand);
		// else if(step == 22)
		break;
	case 22:
		// VR_Test_Check(refused == cvar_hget(cvarh_vr_run_test_a) + 1, sprintf("save refused (%g)", refused));
		t0 = qbi::cvar_hget(G->cvarh_vr_run_test_a) + 1.0f;
		t0 = refused == t0;
		QBUILTIN(qb::sprintf, QSTR(60931, "save refused (%g)"), refused);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("menu_save\n");
		QBUILTIN(qb::localcmd, QSTR(60932, "menu_save\n"));
		// VR_RT_To(23, FALSE);
		qc::VR_RT_To(23.0f, G->cVR_OffHand);
		// else if(step == 23)
		break;
	case 23:
		// VR_Test_Check(refused == cvar_hget(cvarh_vr_run_test_a) + 2, "the menu's Save refused");
		t0 = qbi::cvar_hget(G->cvarh_vr_run_test_a) + 2.0f;
		qc::VR_Test_Check(float(refused == t0), QSTR(60933, "the menu's Save refused"));
		// localcmd("changelevel e1m2\n");
		QBUILTIN(qb::localcmd, QSTR(60890, "changelevel e1m2\n"));
		// VR_RT_To(24, TRUE);
		qc::VR_RT_To(24.0f, G->TRUE_);
		// else if(step == 24)
		break;
	case 24:
		// VR_Test_Check(mapname == "e1m2" && (p.items & IT_ROCKET_LAUNCHER) && p.ammo_rockets == 50,
		t0 = QCPP_SEQ(G->mapname, QSTR(60891, "e1m2"));
		if (QI(t0))
		{
			t1 = (float)((int)E(p)->items & (int)G->FL_MONSTER_);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(p)->ammo_rockets == 50.0f;
		}
		t0 = t0 && t1;
		// sprintf("e1m2 entered with e1m1's rocket launcher and 50 rockets (%g)", p.ammo_rockets));
		QBUILTIN(qb::sprintf, QSTR(60934, "e1m2 entered with e1m1's rocket launcher and 50 rockets (%g)"), E(p)->ammo_rockets);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// cvar_set("vr_run_test_b", ftos(p.health));
		QBUILTIN(qb::ftos, E(p)->health);
		QBUILTIN(qb::cvar_set, QSTR(53067, "vr_run_test_b"), F(OFS_RETURN));
		// VR_RT_Layout(TRUE);
		qc::VR_RT_Layout(G->TRUE_);
		// cvar_set("vr_run_test_c", ftos(vr_rt_hash));
		QBUILTIN(qb::ftos, G->vr_rt_hash);
		QBUILTIN(qb::cvar_set, QSTR(53068, "vr_run_test_c"), F(OFS_RETURN));
		// p.items = p.items | IT_GRENADE_LAUNCHER;
		Ent (p).set (&qfields::items, (float)((int)E(p)->items | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		// p.ammo_rockets = 7;
		Ent (p).set (&qfields::ammo_rockets, 7.0f);
		// T_Damage(p, world, world, 5000);
		qc::T_Damage(p, G->world.ofs (), G->world.ofs (), 5000.0f);
		// VR_Test_Check(p.health <= 0, "killed");
		qc::VR_Test_Check(float(E(p)->health <= 0.0f), QSTR(56268, "killed"));
		// VR_RT_To(25, FALSE);
		qc::VR_RT_To(25.0f, G->cVR_OffHand);
		// else if(step == 25)
		break;
	case 25:
		// if(p.deadflag < DEAD_DEAD) return; // (its death's frames: the respawn waits for them as Quake's does)
		if (E(p)->deadflag < G->VR_ATT_DAGGER_)
		{
			return;
		}
		// VR_Test_Check(!vr_death_menu_hold, "dead: no death menu holds the respawn (no saves to load)");
		qc::VR_Test_Check(float(!G->vr_death_menu_hold), QSTR(60935, "dead: no death menu holds the respawn (no saves to load)"));
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// respawn();
		qc::respawn();
		// self = oldself;
		G->self = Ent (oldself);
		// VR_RT_To(26, TRUE);
		qc::VR_RT_To(26.0f, G->TRUE_);
		// else if(step == 26)
		break;
	case 26:
		// VR_Test_Check(mapname == "e1m2" && cvar_hget(cvarh_vr_ironman_refused) == cvar_hget(cvarh_vr_run_test_a) + 2,
		t0 = QCPP_SEQ(G->mapname, QSTR(60891, "e1m2"));
		if (QI(t0))
		{
			t1 = qbi::cvar_hget(G->cvarh_vr_ironman_refused);
			t2 = qbi::cvar_hget(G->cvarh_vr_run_test_a) + 2.0f;
			t1 = t1 == t2;
		}
		// "the respawn restarted e1m2 (not a save's load)");
		qc::VR_Test_Check(float(t0 && t1), QSTR(60936, "the respawn restarted e1m2 (not a save's load)"));
		// VR_Test_Check((p.items & IT_ROCKET_LAUNCHER) && !(p.items & IT_GRENADE_LAUNCHER) && p.ammo_rockets == 50 &&
		t0 = (float)((int)E(p)->items & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !(float)((int)E(p)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(p)->ammo_rockets == 50.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			// p.health == cvar_hget(cvarh_vr_run_test_b),
			t1 = E(p)->health;
			t1 = t1 == qbi::cvar_hget(G->cvarh_vr_run_test_b);
		}
		t0 = t0 && t1;
		// p.health));
		QBUILTIN(qb::sprintf, QSTR(60937, "e1m2's start loadout: the rocket launcher, 50 rockets (%g), ..."), E(p)->ammo_rockets, E(p)->health);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(cvar_hget(cvarh_vr_run_ironman) == 1 && cvar_hget(cvarh_vr_run_pickups) == 1 && vr_rpk_swapped > 0,
		t0 = qbi::cvar_hget(G->cvarh_vr_run_ironman) == 1.0f;
		if (QI(t0))
		{
			t1 = qbi::cvar_hget(G->cvarh_vr_run_pickups) == 1.0f;
		}
		t0 = t0 && t1;
		// "the run's choices kept (Ironman, Randomized Pickups: swapped again)");
		qc::VR_Test_Check(float(t0 && float(G->vr_rpk_swapped > 0.0f)), QSTR(60938, "the run's choices kept (Ironman, Randomized Pickups: swapped..."));
		// VR_RT_Layout(TRUE);
		qc::VR_RT_Layout(G->TRUE_);
		// VR_Test_Check(vr_rt_hash == cvar_hget(cvarh_vr_run_test_c), sprintf("the restarted e1m2's pickups as before the "
		t0 = G->vr_rt_hash == qbi::cvar_hget(G->cvarh_vr_run_test_c);
		// "death (the run's seed: hash %g)", vr_rt_hash));
		QBUILTIN(qb::sprintf, QSTR(60939, "the restarted e1m2's pickups as before the death (the run's ..."), G->vr_rt_hash);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_Run_TestCheck(0, 1, 0), "with Glass Cannon: vr_run_check's game checks");
		qc::VR_Test_Check(qc::VR_Run_TestCheck(0.0f, 1.0f, 0.0f), QSTR(60940, "with Glass Cannon: vr_run_check's game checks"));
		// localcmd("vr_runpick_ironman 0\nvr_runpick_pickups 0\nvr_runpick_glasscannon 0\nvr_run start\nsave mp_iron_test\n");
		QBUILTIN(qb::localcmd, QSTR(60941, "vr_runpick_ironman 0\nvr_runpick_pickups 0\nvr_runpick_glassca..."));
		// VR_RT_To(27, FALSE);
		qc::VR_RT_To(27.0f, G->cVR_OffHand);
		// else if(step == 27)
		break;
	case 27:
		// VR_Test_Check(!cvar_hget(cvarh_vr_run_ironman) && refused == cvar_hget(cvarh_vr_run_test_a) + 2,
		t0 = !qbi::cvar_hget(G->cvarh_vr_run_ironman);
		if (QI(t0))
		{
			t1 = qbi::cvar_hget(G->cvarh_vr_run_test_a) + 2.0f;
			t1 = refused == t1;
		}
		// "a new run without Ironman: its save not refused");
		qc::VR_Test_Check(float(t0 && t1), QSTR(60942, "a new run without Ironman: its save not refused"));
		// VR_RT_End();
		qc::VR_RT_End();
		break;
	}
	// VR_RT_Store();
	qc::VR_RT_Store();
	// };
}

// vr_run_test.qc:422
void VR_RunTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunTest_Frame, 2);
	float ask, iron, ternary, ternary_77502, step;
	int p, ternary_77505;
	// float ask = cvar_hget(cvarh_vr_runpickups_test);
	ask = qbi::cvar_hget(G->cvarh_vr_runpickups_test);
	// float iron = cvar_hget(cvarh_vr_ironman_test);
	iron = qbi::cvar_hget(G->cvarh_vr_ironman_test);
	// if(ask || iron)
	if (ask || iron)
	{
		// cvar_set("vr_runpickups_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(53072, "vr_runpickups_test"), QSTR(53525, "0"));
		// cvar_set("vr_ironman_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(52466, "vr_ironman_test"), QSTR(53525, "0"));
		// cvar_set("vr_run_test_tally", "0");
		QBUILTIN(qb::cvar_set, QSTR(53070, "vr_run_test_tally"), QSTR(53525, "0"));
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
		qc::VR_RT_To(ternary, G->cVR_OffHand);
		// return;
		return;
	}
	// float step = cvar_hget(cvarh_vr_run_test_step);
	step = qbi::cvar_hget(G->cvarh_vr_run_test_step);
	// if(!step)
	if (!QI(step))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// vr_rt_frames++;
	G->vr_rt_frames = G->vr_rt_frames + 1.0f;
	// if(vr_rt_frames > VR_RT_GIVEUP)
	if (G->vr_rt_frames > G->VR_RT_GIVEUP_)
	{
		// VR_RT_Resume((step >= 20 && step < 50) ? "ironman" : "runpickups");
		if ((step >= 20.0f) && (step < 50.0f))
		{
			ternary_77505 = QSTR(60927, "ironman");
		}
		else
		{
			ternary_77505 = QSTR(60877, "runpickups");
		}
		qc::VR_RT_Resume(ternary_77505);
		// VR_Test_Check(FALSE, sprintf("step %g timed out", step));
		QBUILTIN(qb::sprintf, QSTR(60943, "step %g timed out"), step);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_RT_End();
		qc::VR_RT_End();
		// return;
		return;
	}
	// if(vr_rt_load || !p || (p.health <= 0 && step != 25))
	if ((G->vr_rt_load || QCPP_ENOT(p)) || ((E(p)->health <= 0.0f) && (step != 25.0f)))
	{
		// return; // (the map asked for not loaded yet, or its player not in)
		return;
	}
	// if(step != 25) dprint(sprintf("runtest: step %g on %s\n", step, mapname));
	if (step != 25.0f)
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60944, "runtest: step %g on %s\n"), step, G->mapname));
	}
	// if(step >= 20 && step < 50) VR_RT_Ironman();
	if ((step >= 20.0f) && (step < 50.0f))
	{
		qc::VR_RT_Ironman();
		// };
		return;
	}
	// else VR_RT_Pickups();
	qc::VR_RT_Pickups();
	// };
}

// vr_run_test.qc:460
float VR_RLT_Blow (int e, int p, float dmg, float how, float run)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RLT_Blow, 2);
	float dummy, h0, ternary, savedHealth, glass, lost, ternary_77511;
	int oldself;
	// float dummy = VR_IsDummy(e);
	dummy = qc::VR_IsDummy(e);
	// float h0 = dummy ? e.vr_dummy_hp : e.health;
	if (dummy != 0.0f)
	{
		ternary = E(e)->vr_dummy_hp;
	}
	else
	{
		ternary = E(e)->health;
	}
	h0 = ternary;
	// float savedHealth = e.health;
	savedHealth = E(e)->health;
	// float glass = cvar_hget(cvarh_vr_run_glasscannon);
	glass = qbi::cvar_hget(G->cvarh_vr_run_glasscannon);
	// if(!run) cvar_set("vr_run_glasscannon", "0");
	if (!QI(run))
	{
		QBUILTIN(qb::cvar_set, QSTR(53057, "vr_run_glasscannon"), QSTR(53525, "0"));
	}
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = p; // (as the player's own blow: AD's T_Damage writes to self)
	G->self = Ent (p);
	// if(how) T_Damage_VRMelee(e, p, p, dmg);
	if (how != 0.0f)
	{
		qc::T_Damage_VRMelee(e, p, p, dmg);
		// else T_Damage(e, p, p, dmg);
	}
	else
	{
		qc::T_Damage(e, p, p, dmg);
		// self = oldself;
	}
	G->self = Ent (oldself);
	// cvar_set("vr_run_glasscannon", ftos(glass));
	QBUILTIN(qb::ftos, glass);
	QBUILTIN(qb::cvar_set, QSTR(53057, "vr_run_glasscannon"), F(OFS_RETURN));
	// float lost = h0 - (dummy ? e.vr_dummy_hp : e.health);
	if (dummy != 0.0f)
	{
		ternary_77511 = E(e)->vr_dummy_hp;
	}
	else
	{
		ternary_77511 = E(e)->health;
	}
	lost = h0 - ternary_77511;
	// if(dummy) e.vr_dummy_hp = h0;
	if (dummy != 0.0f)
	{
		Ent (e).set (&qfields::vr_dummy_hp, h0);
		// return lost;
		return lost;
	}
	// else e.health = savedHealth;
	Ent (e).set (&qfields::health, savedHealth);
	// return lost;
	return lost;
}

// vr_run_test.qc:484
float VR_Run_LaunchCheck (float w, float gm, float en)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_LaunchCheck, 4);
	float g_, m, ternary, count, random, pickups, ok, want, ternary_77511, blows, monster, refused, looked, strike, a0, b0, a, b, gun, ternary_77523, t0, t1;
	int p, e;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!p) { bprint("runlaunch: no player\n"); return FALSE; }
	if (!p)
	{
		QBUILTIN(qb::bprint, QSTR(60945, "runlaunch: no player\n"));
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
	t0 = qbi::floor(en / 3.0f) * 3.0f;
	count = en - t0;
	// float random = floor(en / 3) - floor(en / 9) * 3;
	t0 = qbi::floor(en / 3.0f);
	t1 = qbi::floor(en / 9.0f) * 3.0f;
	random = t0 - t1;
	// float pickups = floor(en / 9);
	pickups = qbi::floor(en / 9.0f);
	// float ok = TRUE;
	ok = G->TRUE_;
	// if(gm & 4)
	if ((float)((int)gm & (int)4.0f) != 0.0f)
	{
		// ok = VR_Run_TestCheck(w, g, m);
		ok = qc::VR_Run_TestCheck(w, g_, m);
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
	e = QBUILTINI(qb::nextent, G->world);
	// float monster = FALSE;
	monster = 0.0f;
	// float refused = 0;
	refused = 0.0f;
	// float looked = 0;
	looked = 0.0f;
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// float strike = (e.flags & FL_MONSTER) && (e.health > 20) && (!e.armorvalue) && e.takedamage;
		t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->health > 20.0f;
		}
		t0 = (t0 && t1) && !E(e)->armorvalue;
		t1 = E(e)->takedamage;
		strike = t0 && t1;
		// float a0 = 0;
		a0 = 0.0f;
		// float b0 = 0;
		b0 = 0.0f;
		// if(strike && (VR_IsDummy(e) || (!monster)))
		t0 = strike != 0.0f;
		if (QI(t0))
		{
			t0 = qc::VR_IsDummy(e);
			t1 = !monster;
			t0 = t0 || t1;
		}
		if (strike && t0)
		{
			// a0 = VR_RLT_Blow(e, p, 3, 0, FALSE);
			a0 = qc::VR_RLT_Blow(e, p, 3.0f, 0.0f, G->cVR_OffHand);
			// b0 = VR_RLT_Blow(e, p, 3, 1, FALSE);
			b0 = qc::VR_RLT_Blow(e, p, 3.0f, 1.0f, G->cVR_OffHand);
			// strike = ((a0 > 0) && (b0 > 0) && (VR_RLT_Blow(e, p, 3, 0, FALSE) == a0) && (VR_RLT_Blow(e, p, 3, 1, FALSE) == b0));
			t1 = b0 > 0.0f;
			t0 = (a0 > 0.0f) && t1;
			if (QI(t0))
			{
				t1 = qc::VR_RLT_Blow(e, p, 3.0f, 0.0f, G->cVR_OffHand) == a0;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = qc::VR_RLT_Blow(e, p, 3.0f, 1.0f, G->cVR_OffHand) == b0;
			}
			strike = t0 && t1;
		}
		// if(strike && (VR_IsDummy(e) || (!monster)))
		t0 = strike != 0.0f;
		if (QI(t0))
		{
			t0 = qc::VR_IsDummy(e);
			t1 = !monster;
			t0 = t0 || t1;
		}
		if (strike && t0)
		{
			// float a = VR_RLT_Blow(e, p, 3, 0, TRUE);
			a = qc::VR_RLT_Blow(e, p, 3.0f, 0.0f, G->TRUE_);
			// float b = VR_RLT_Blow(e, p, 3, 1, TRUE);
			b = qc::VR_RLT_Blow(e, p, 3.0f, 1.0f, G->TRUE_);
			// blows = blows + 1;
			blows = blows + 1.0f;
			// if((a0 <= 0) || (b0 <= 0) || (a != a0 * want) || (b != b0 * want))
			t1 = b0 <= 0.0f;
			t0 = (a0 <= 0.0f) || t1;
			if (!QI(t0))
			{
				t1 = a != (a0 * want);
			}
			t0 = t0 || t1;
			if (!QI(t0))
			{
				t1 = b != (b0 * want);
			}
			if (t0 || t1)
			{
				// ok = FALSE;
				ok = G->cVR_OffHand;
				// e.classname, a, b, a0, b0, g));
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60946, "runlaunch: %s lost %g (gun) and %g (hand) of a 3 blow, %g an..."), E(e)->classname.bits (), a, b, a0, b0, g_));
				// else
				// e.classname, a, b, a0, b0));
			}
			else
			{
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60947, "runlaunch: %s lost %g (gun) and %g (hand) of a 3 blow, %g an..."), E(e)->classname.bits (), a, b, a0, b0));
				// if(!VR_IsDummy(e)) monster = TRUE;
			}
			t0 = qc::VR_IsDummy(e);
			if (!QI(t0))
			{
				monster = G->TRUE_;
			}
			// float gun = ((e.classname == "thrown_weapon") || (e.handtouch == weapon_touch)) && VR_RunMeleeOnly_IsGun(e.weapon);
		}
		t0 = QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon"));
		if (!QI(t0))
		{
			t1 = E(e)->handtouch == G->weapon_touch;
		}
		gun = (t0 || t1) && qc::VR_RunMeleeOnly_IsGun(E(e)->weapon);
		// if(gun || (e.handtouch == ammo_touch) || (e.touch == ammo_touch))
		t0 = gun != 0.0f;
		if (!QI(t0))
		{
			t0 = E(e)->handtouch == G->ammo_touch;
		}
		t0 = gun || t0;
		if (!QI(t0))
		{
			t1 = E(e)->touch == G->ammo_touch;
		}
		if (t0 || t1)
		{
			// looked = looked + 1;
			looked = looked + 1.0f;
			// if(VR_Run_RefusesEnt(e)) refused = refused + 1;
			t0 = qc::VR_Run_RefusesEnt(e) != 0.0f;
			if (QI(t0))
			{
				refused = refused + 1.0f;
			}
			// e = nextent(e);
		}
		e = QBUILTINI(qb::nextent, e);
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
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60948, "runlaunch: %g of %g guns and ammunition refused, melee only ..."), refused, looked, m));
	}
	// if(mapname == "e1m1")
	if (QCPP_SEQ(G->mapname, QSTR(56156, "e1m1")))
	{
		// if(!VR_Run_EnemiesCheck(count, random)) ok = FALSE;
		t0 = qc::VR_Run_EnemiesCheck(count, random);
		if (!QI(t0))
		{
			ok = G->cVR_OffHand;
		}
		// if((vr_rpk_swapped > 0) != (pickups > 0))
		if ((G->vr_rpk_swapped > 0.0f) != (pickups > 0.0f))
		{
			// ok = FALSE;
			ok = G->cVR_OffHand;
			// bprint(sprintf("runlaunch: %g pickups swapped, randomized pickups %g\n", vr_rpk_swapped, pickups));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60949, "runlaunch: %g pickups swapped, randomized pickups %g\n"), G->vr_rpk_swapped, pickups));
		}
		// refused, looked, vr_rpk_swapped));
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60950, "runlaunch: %s: %g struck, %g of %g guns and ammunition refus..."), G->mapname, blows, refused, looked, G->vr_rpk_swapped));
	// return ok;
	return ok;
}

// vr_run_test.qc:566
float VR_Run_PresetLaunchCheck (float armed, float reload, float grunts)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_PresetLaunchCheck, 4);
	float t1 = F(86140); // (read before written on a path: the VM's slot)
	float ag, plain, modes, wid, shot, ok, t0;
	int e;
	// float ag = 0;
	ag = 0.0f;
	// float plain = 0;
	plain = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.health > 0 && (e.flags & FL_MONSTER) && !VR_IsDummy(e)) // (the firing range's training dummy: never armed)
		t0 = E(e)->health > 0.0f;
		if (QI(t0))
		{
			t1 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !qc::VR_IsDummy(e);
		}
		if (t0 && t1)
		{
			// if(e.vr_ag)
			if (E(e)->vr_ag != 0.0f)
			{
				// ag = ag + 1;
				ag = ag + 1.0f;
				// else if(e.classname == "monster_army" || e.classname == "monster_enforcer")
			}
			else
			{
				t0 = QCPP_SEQ(E(e)->classname, QSTR(53651, "monster_army"));
				if (!QI(t0))
				{
					t1 = QCPP_SEQ(E(e)->classname, QSTR(53646, "monster_enforcer"));
				}
				if (t0 || t1)
				{
					// plain = plain + 1;
					plain = plain + 1.0f;
				}
				// e = nextent(e);
			}
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// float modes = 0;
	modes = 0.0f;
	// for(wid = 1; wid <= 40; wid = wid + 1)
	wid = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(wid <= 40.0f)) break;
		// modes = modes + VR_Reload_ModeOf(wid);
		modes = modes + qc::VR_Reload_ModeOf(wid);
		// }
		wid = wid + 1.0f;
	}
	// float shot = VR_Reload_ModeOf(WID_SHOTGUN);
	shot = qc::VR_Reload_ModeOf(4.0f);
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
	if (!QI(ok))
	{
		// mapname, ag, plain, armed, modes, shot, reload));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60951, "runlaunch: %s: %g armed humanoids, %g plain grunts and enfor..."), G->mapname, ag, plain, armed, modes, shot, reload));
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
	float *const qg = qcvm->globals;
	qc::VR_RT_To (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_RT_Resume ()
{
	float *const qg = qcvm->globals;
	qc::VR_RT_Resume (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RT_Store ()
{
	float *const qg = qcvm->globals;
	qc::VR_RT_Store ();
	QCPP_DONEG();
}
void VR_RT_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_RT_End ();
	QCPP_DONEG();
}
void VR_RT_Mod ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RT_Mod (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_RT_Layout ()
{
	float *const qg = qcvm->globals;
	qc::VR_RT_Layout (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RT_Links ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RT_Links ();
}
void VR_RT_CheckLayout ()
{
	float *const qg = qcvm->globals;
	qc::VR_RT_CheckLayout (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_RT_Pickups ()
{
	float *const qg = qcvm->globals;
	qc::VR_RT_Pickups ();
	QCPP_DONEG();
}
void VR_RT_Ironman ()
{
	float *const qg = qcvm->globals;
	qc::VR_RT_Ironman ();
	QCPP_DONEG();
}
void VR_RunTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_RunTest_Frame ();
	QCPP_DONEG();
}
void VR_RLT_Blow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RLT_Blow (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_Run_LaunchCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_LaunchCheck (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Run_PresetLaunchCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_PresetLaunchCheck (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
} // namespace qct

#endif // QVR_TESTS
