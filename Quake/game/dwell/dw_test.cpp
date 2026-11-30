// dw_test.cpp -- the game code of QuakeC's dwell/dw_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/dwell.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg3.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/dwell/dw_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int dw_gt_g = 50914;
constexpr int dw_gt_t = 50916;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
constexpr int nextthink = 46;
constexpr int dw_test_seen = 4364;
constexpr int targetname = 91;
constexpr int attack_finished = 475;
constexpr int cnt = 519;
constexpr int wi_clip = 138;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int nextent = 41;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int bprint = 21;
constexpr int find = 17;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int makevectors = 2;
constexpr int strstrofs = 9680;
constexpr int tracebox = 208;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int cvar = 38;
constexpr int localcmd = 39;
constexpr int isragdoll = 149;
constexpr int ragdollpoint = 179;
constexpr int dprint = 22;
constexpr int setmodel = 4;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int DW_Test_Edicts = 24638;
constexpr int DW_HellSweep_Place = 24639;
constexpr int DW_HellSweep_Think = 24640;
constexpr int DW_BossTest_Think = 24641;
constexpr int DW_BossTest = 24642;
constexpr int DW_WeaponsTest_Give = 24643;
constexpr int DW_WeaponsTest_Hold = 24644;
constexpr int DW_WeaponsTest_Place = 24645;
constexpr int DW_WeaponsTest_Shoot = 24646;
constexpr int DW_WeaponsTest_SwapHolster = 24647;
constexpr int DW_WeaponsTest_Targets = 24648;
constexpr int DW_WeaponsTest_Think = 24649;
constexpr int DW_GruntTest_Think = 24650;
constexpr int DW_GruntTest = 24651;
constexpr int DW_ModelsTest_Think = 24652;
constexpr int DW_ModelsTest = 24653;
constexpr int DW_RifleGoneTest = 24654;
constexpr int DW_PickupTest_Make = 24655;
constexpr int DW_PickupTest = 24656;
constexpr int DW_GateTest_Find = 24657;
constexpr int DW_GateTest_Think = 24658;
constexpr int DW_GateTest = 24659;
constexpr int DW_KamiTest_Think = 24660;
constexpr int DW_KamiTest = 24661;
constexpr int DW_StuckTest_Think = 24662;
constexpr int DW_StuckTest = 24663;
constexpr int DW_LanceTest_Think = 24664;
constexpr int DW_LanceTest = 24665;
constexpr int DW_ChargeTest_Place = 24666;
constexpr int DW_ChargeTest_End = 24667;
constexpr int DW_ChargeTest_Think = 24668;
constexpr int DW_ChargeTest = 24669;
constexpr int DW_PushTest_At = 24670;
constexpr int DW_PushTest_Name = 24671;
constexpr int DW_PushTest_Fire = 24672;
constexpr int DW_PushTest_Think = 24673;
constexpr int DW_PushTest = 24674;
constexpr int DW_RotaryTest_Think = 24675;
constexpr int DW_RotaryTest = 24676;
constexpr int DW_WeaponsTest = 24677;
constexpr int DW_RingHitTest = 24678;
constexpr int DW_OwnedCheck = 24679;
constexpr int DW_OwnedHolster = 24680;
constexpr int DW_OwnedPickup = 24681;
constexpr int DW_OwnedTest_Think = 24682;
constexpr int DW_OwnedTest = 24683;
constexpr int DW_OwnedTest2 = 24684;
constexpr int DW_OwnedMP_Setup = 24685;
constexpr int DW_OwnedMP_Think = 24686;
constexpr int DW_OwnedTests = 24687;
constexpr int DW_CoexistTake = 24688;
constexpr int DW_CoexistCheck = 24689;
constexpr int DW_CoexistRound = 24690;
constexpr int DW_CoexistTest_Think = 24691;
constexpr int DW_CoexistTest = 24692;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// dwell/dw_test.qc:337
void ArrayGet_dw_gt_g (float __indexg)
{
	QCPP_ENTERF(25212, 2);
	// entity dw_gt_g[2], dw_gt_t[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::dw_gt_g); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::dw_gt_g + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::dw_gt_g + 1); return;
}

// dwell/dw_test.qc:337
void ArrayGet_dw_gt_t (float __indexg)
{
	QCPP_ENTERF(25213, 2);
	// entity dw_gt_g[2], dw_gt_t[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::dw_gt_t); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::dw_gt_t + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::dw_gt_t + 1); return;
}

// dwell/dw_test.qc:337
void ArraySet_dw_gt_g (float indexs___, int value___)
{
	QCPP_ENTERF(25214, 2);
	// entity dw_gt_g[2], dw_gt_t[2];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->dw_gt_g[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->dw_gt_g[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// dwell/dw_test.qc:337
void ArraySet_dw_gt_t (float indexs___, int value___)
{
	QCPP_ENTERF(25215, 2);
	// entity dw_gt_g[2], dw_gt_t[2];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->dw_gt_t[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->dw_gt_t[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// dwell/dw_test.qc:1039
void ArraySet_dw_pt_moved (float indexs___, float value___)
{
	QCPP_ENTERF(25216, 2);
	// float dw_pt_moved[5]; // each trial's distance: the Lance, shotgun, super shotgun, lightning gun (crates), the ragdoll
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 5.0f))
		{
			if (indexs___ < 3.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->dw_pt_moved[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->dw_pt_moved[1] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 3.0f)
			{
				G->dw_pt_moved[2] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 4.0f)
			{
				G->dw_pt_moved[3] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 5.0f)
			{
				G->dw_pt_moved[4] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}


// dwell/dw_test.qc:20
float DW_Test_Edicts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Test_Edicts, 3);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// n = n + 1;
		n = n + 1.0f;
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return n;
	return n;
}

// dwell/dw_test.qc:34
void DW_HellSweep_Place (int em, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellSweep_Place, 3);
	float k, best;
	glm::vec3 at, v0, v1;
	// float k, best = -1;
	best = -1.0f;
	// vector at = p.origin;
	at = E(p)->origin;
	// for(k = 0; k < 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 8.0f)) break;
		// traceline(p.origin, p.origin + DW_Yaw(k * 45) * 320, FALSE, p);
		v0 = E(p)->origin;
		v1 = qc::DW_Yaw(k * 45.0f) * 320.0f;
		QBUILTIN(qb::traceline, E(p)->origin, v0 + v1, G->cVR_OffHand, p);
		// if(trace_fraction > best)
		if (G->trace_fraction > best)
		{
			// best = trace_fraction;
			best = G->trace_fraction;
			// at = trace_endpos - DW_Yaw(k * 45) * 32;
			v0 = qc::DW_Yaw(k * 45.0f) * 32.0f;
			at = G->trace_endpos - v0;
		}
		// }
		k = k + 1.0f;
	}
	// setorigin(em, at);
	QBUILTIN(qb::setorigin, em, at);
	// bprint(sprintf("dwhelltest: emitter %g units from the player (at %v)\n", vlen(at - p.origin), p.origin));
	F(OFS_RETURN) = qbi::vlen(at - E(p)->origin);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76278, "dwhelltest: emitter %g units from the player (at %v)\n"), F(OFS_RETURN), E(p)->origin));
	// };
}

// dwell/dw_test.qc:52
float DW_HellSweep_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellSweep_Think, 4);
	float t1 = F(87952); // (read before written on a path: the VM's slot)
	float n, left, peak, fine, tidy, t0;
	int em, p, word, oself;
	// entity em = self.dw_test_em;
	em = E(G->self)->dw_test_em.ofs ();
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// if(!em || self.dw_test_style > 8) { return FALSE; }
	t0 = QCPP_ENOT(em);
	if (!QI(t0))
	{
		t1 = E(G->self)->dw_test_style > 8.0f;
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	// self.dw_test_peak = max(self.dw_test_peak, DW_Test_Edicts());
	F(OFS_RETURN) = qc::DW_Test_Edicts();
	F(OFS_RETURN) = qbi::max_(E(G->self)->dw_test_peak, F(OFS_RETURN));
	game::self ().set (&qfields::dw_test_peak, F(OFS_RETURN));
	// if(find(world, classname, "dw_helltask") || find(world, classname, "dw_hellshot") || find(world, classname, "dw_hellmark"))
	t0 = QBUILTINF(qb::find, G->world, fld::classname, QSTR(76275, "dw_helltask"));
	if (!QI(t0))
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(76274, "dw_hellshot"));
	}
	t0 = t0 || F(OFS_RETURN);
	if (!QI(t0))
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(76249, "dw_hellmark"));
	}
	if (t0 || F(OFS_RETURN))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(!self.dw_test_style && !(p.flags & FL_ONGROUND)) { return TRUE; } // (d2end drops him in: on his feet first)
	t0 = !E(G->self)->dw_test_style;
	if (QI(t0))
	{
		t1 = !(float)((int)E(p)->flags & (int)G->FL_ONGROUND_);
	}
	if (t0 && t1)
	{
		return G->TRUE_;
	}
	// if(self.dw_test_style > 0)
	if (E(G->self)->dw_test_style > 0.0f)
	{
		// float n = dw_hell_shots - self.dw_test_shots0;
		n = G->dw_hell_shots - E(G->self)->dw_test_shots0;
		// if(self.dw_test_style == 1) { self.dw_test_linehits = dw_hell_hits - self.dw_test_hits; } // (aimed at him)
		if (E(G->self)->dw_test_style == 1.0f)
		{
			game::self ().set (&qfields::dw_test_linehits, G->dw_hell_hits - E(G->self)->dw_test_hits);
		}
		// dw_hell_hits - self.dw_test_hits, self.dw_test_peak - self.dw_test_base));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76279, "dwhelltest: style %g shots %g hits %g (edicts peak +%g)\n"), E(G->self)->dw_test_style, n, G->dw_hell_hits - E(G->self)->dw_test_hits, E(G->self)->dw_test_peak - E(G->self)->dw_test_base));
		// if(n > 0) { self.dw_test_fired = self.dw_test_fired + 1; }
		if (n > 0.0f)
		{
			game::self ().set (&qfields::dw_test_fired, E(G->self)->dw_test_fired + 1.0f);
		}
		// self.dw_test_style = self.dw_test_style + 1;
	}
	game::self ().set (&qfields::dw_test_style, E(G->self)->dw_test_style + 1.0f);
	// if(self.dw_test_style > 8)
	if (E(G->self)->dw_test_style > 8.0f)
	{
		// float left = DW_Test_Edicts() - self.dw_test_base;
		F(OFS_RETURN) = qc::DW_Test_Edicts();
		left = F(OFS_RETURN) - E(G->self)->dw_test_base;
		// float peak = self.dw_test_peak - self.dw_test_base;
		peak = E(G->self)->dw_test_peak - E(G->self)->dw_test_base;
		// setorigin(em, self.dw_test_emorg);
		QBUILTIN(qb::setorigin, em, E(G->self)->dw_test_emorg);
		// em.style = self.dw_test_emstyle;
		Ent (em).set (&qfields::style, E(G->self)->dw_test_emstyle);
		// p.flags = (p.flags - (p.flags & FL_GODMODE)) | self.dw_test_god;
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		t0 = (float)((int)t0 | (int)E(G->self)->dw_test_god);
		t1 = QF(QCPP_ADDRESS(p, fld::flags, 833112));
		QCPP_STOREP(QI(t1), QI(t0));
		// float fine = self.dw_test_fired == 8 && self.dw_test_linehits > 0;
		fine = E(G->self)->dw_test_fired == 8.0f && E(G->self)->dw_test_linehits > 0.0f;
		// float tidy = left <= 2 && peak < 400;
		tidy = (left <= 2.0f) && (peak < 400.0f);
		// self.dw_test_hellok = (fine && tidy);
		game::self ().set (&qfields::dw_test_hellok, fine && tidy);
		// string word = "BAD";
		word = QSTR(76280, "BAD");
		// if(self.dw_test_hellok) { word = "ok"; }
		if (E(G->self)->dw_test_hellok != 0.0f)
		{
			word = QSTR(61735, "ok");
		}
		// self.dw_test_fired, self.dw_test_linehits, dw_hell_hits, peak, left, word));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76281, "dwhelltest: patterns %g/8 fired, the line's hits %g, hits %g..."), E(G->self)->dw_test_fired, E(G->self)->dw_test_linehits, G->dw_hell_hits, peak, left, word));
		// return FALSE;
		return 0.0f;
	}
	// self.dw_test_shots0 = dw_hell_shots;
	game::self ().set (&qfields::dw_test_shots0, G->dw_hell_shots);
	// self.dw_test_hits = dw_hell_hits;
	game::self ().set (&qfields::dw_test_hits, G->dw_hell_hits);
	// em.style = self.dw_test_style;
	Ent (em).set (&qfields::style, E(G->self)->dw_test_style);
	// DW_HellSweep_Place(em, p);
	qc::DW_HellSweep_Place(em, p);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = em;
	G->self = Ent (em);
	// activator = p;
	G->activator = Ent (p);
	// em.use();
	QCALLD(E(em)->use);
	// self = oself;
	G->self = Ent (oself);
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_test.qc:100
void DW_BossTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_BossTest_Think, 6);
	float over, died, motion, hell, bit, k, before, t0;
	int b, p, ternary, dest, oself, t1;
	// entity b = self.enemy;
	b = E(G->self)->enemy.ofs ();
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 833163);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// if(DW_HellSweep_Think()) { return; }
	t0 = qc::DW_HellSweep_Think() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// float over = !b || b.classname != self.netname || b.health <= 0; // (gone, or another entity in its slot)
	t0 = QCPP_ENOT(b);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(b)->classname, E(G->self)->netname));
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(b)->health <= 0.0f);
	}
	over = t0 || QF(t1);
	// if(over || time > self.dw_test_started + 600)
	t0 = over != 0.0f;
	if (!QI(t0))
	{
		t0 = G->time > (E(G->self)->dw_test_started + 600.0f);
	}
	if (over || t0)
	{
		// float died = over;
		died = over;
		// float motion = self.netname != "monster_d2boss" || ((self.dw_test_seen & 60) == 60 && self.dw_test_restok);
		t0 = QCPP_SNE(E(G->self)->netname, QSTR(55783, "monster_d2boss"));
		if (!QI(t0))
		{
			t1 = QI(((float)((int)E(G->self)->dw_test_seen & (int)60.0f) == 60.0f) && E(G->self)->dw_test_restok);
		}
		motion = t0 || QF(t1);
		// float hell = !self.dw_test_em || self.dw_test_hellok;
		hell = QCPP_ENOT(E(G->self)->dw_test_em) || E(G->self)->dw_test_hellok;
		// if(b) { bprint(sprintf("dwbosstest: (%s health %g state %g)\n", b.classname, b.health, b.state)); }
		if (b)
		{
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76282, "dwbosstest: (%s health %g state %g)\n"), E(b)->classname.bits (), E(b)->health, E(b)->state));
		}
		// bprint(sprintf("dwbosstest: states seen %g, rested at target2 %g\n", self.dw_test_seen, self.dw_test_restok));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76283, "dwbosstest: states seen %g, rested at target2 %g\n"), E(G->self)->dw_test_seen, E(G->self)->dw_test_restok));
		// died, motion, hell, (died && self.dw_test_phases >= 3 && motion && hell) ? "PASS" : "FAIL"));
		t0 = died != 0.0f;
		if (QI(t0))
		{
			t0 = E(G->self)->dw_test_phases >= 3.0f;
		}
		if (((died && t0) && motion) && hell)
		{
			ternary = QSTR(53506, "PASS");
		}
		else
		{
			ternary = QSTR(53507, "FAIL");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76284, "dwbosstest: %s phases %g died %g motion %g patterns %g: %s\n"), E(G->self)->netname.bits (), E(G->self)->dw_test_phases, died, motion, hell, ternary));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(b.classname == "monster_d2boss" && b.state < 14)
	t0 = QCPP_SEQ(E(b)->classname, QSTR(55783, "monster_d2boss"));
	if (QI(t0))
	{
		t1 = QI(E(b)->state < 14.0f);
	}
	if (t0 && QF(t1))
	{
		// float bit = 1;
		bit = 1.0f;
		// for(k = 0; k < b.state; k++) { bit = bit * 2; }
		k = 0.0f;
		for (;;)
		{
			frame.loop (3);
			if (!(k < E(b)->state)) break;
			bit = bit * 2.0f;
			k = k + 1.0f;
		}
		// self.dw_test_seen = self.dw_test_seen | bit;
		t1 = QCPP_ADDRESS(G->self, fld::dw_test_seen, 833255);
		QCPP_STOREP(t1, QI((float)((int)E(G->self)->dw_test_seen | (int)bit)));
		// entity dest = find(world, targetname, b.cu_target2);
		dest = QBUILTINI(qb::find, G->world, fld::targetname, E(b)->cu_target2.bits ());
		// if(b.state == 5 && dest && vlen(b.origin - dest.origin) < 1) { self.dw_test_restok = TRUE; }    }
		t0 = (E(b)->state == 5.0f) && QF(dest);
		if (QI(t0))
		{
			t1 = QI(qbi::vlen(E(b)->origin - E(dest)->origin) < 1.0f);
		}
		if (t0 && QF(t1))
		{
			game::self ().set (&qfields::dw_test_restok, G->TRUE_);
		}
		// entity oself = self;
	}
	oself = G->self.ofs ();
	// self = b;
	G->self = Ent (b);
	// activator = p;
	G->activator = Ent (p);
	// if(self.classname == "monster_d2boss" && self.state == 0)
	t0 = QCPP_SEQ(E(G->self)->classname, QSTR(55783, "monster_d2boss"));
	if (QI(t0))
	{
		t1 = QI(E(G->self)->state == 0.0f);
	}
	if (t0 && QF(t1))
	{
		// bprint("dwbosstest: the Sculptor used\n");
		QBUILTIN(qb::bprint, QSTR(76285, "dwbosstest: the Sculptor used\n"));
		// self.use();
		QCALLD(E(G->self)->use);
		// else if(self.classname == "monster_d1boss" && !self.takedamage && self.frame >= 65 && self.frame <= 87)
	}
	else
	{
		t0 = QCPP_SEQ(E(G->self)->classname, QSTR(55782, "monster_d1boss"));
		if (QI(t0))
		{
			t1 = QI(!E(G->self)->takedamage);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(G->self)->frame >= 65.0f);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(G->self)->frame <= 87.0f);
		}
		if (t0 && QF(t1))
		{
			// self.enemy = p; // (shown its enemy: it stops channelling)
			game::self ().set (&qfields::enemy, Ent (p));
			// self.th_run();
			QCALLD(E(G->self)->th_run);
		}
		// if(self.takedamage && self.health > 0)
	}
	t0 = E(G->self)->takedamage;
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(E(G->self)->health > 0.0f);
	}
	if (t0 && QF(t1))
	{
		// float before = self.state & 15;
		before = (float)((int)E(G->self)->state & (int)15.0f);
		// T_Damage(self, p, p, self.health + 1);
		qc::T_Damage(G->self.ofs (), p, p, E(G->self)->health + 1.0f);
		// if(self.health > 0)
		if (E(G->self)->health > 0.0f)
		{
			// oself.dw_test_phases = oself.dw_test_phases + 1;
			Ent (oself).set (&qfields::dw_test_phases, E(oself)->dw_test_phases + 1.0f);
			// bprint(sprintf("dwbosstest: phase %g over (state %g, was %g)\n", oself.dw_test_phases, self.state & 15, before));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76286, "dwbosstest: phase %g over (state %g, was %g)\n"), E(oself)->dw_test_phases, (float)((int)E(G->self)->state & (int)15.0f), before));
		}
		// self = oself;
	}
	G->self = Ent (oself);
	// };
}

// dwell/dw_test.qc:154
void DW_BossTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_BossTest, 4);
	int b, t, em;
	// entity b = find(world, classname, "monster_d1boss");
	b = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55782, "monster_d1boss"));
	// if(!b) { b = find(world, classname, "monster_d2boss"); }
	if (!b)
	{
		b = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55783, "monster_d2boss"));
	}
	// if(!b || !p)
	if (QCPP_ENOT(b) || QCPP_ENOT(p))
	{
		// bprint("dwbosstest: no boss (or no player) here: FAIL\n");
		QBUILTIN(qb::bprint, QSTR(76287, "dwbosstest: no boss (or no player) here: FAIL\n"));
		// return;
		return;
	}
	// bprint(sprintf("dwbosstest: %s health %g fight\n", b.classname, b.health));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76288, "dwbosstest: %s health %g fight\n"), E(b)->classname.bits (), E(b)->health));
	// if(b.classname == "monster_d2boss") { b.wait = 3; } // (after the map's killboss, 2 s after a phase)
	if (QCPP_SEQ(E(b)->classname, QSTR(55783, "monster_d2boss")))
	{
		Ent (b).set (&qfields::wait, 3.0f);
	}
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "dw_bosstest";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76289, "dw_bosstest")));
	// t.netname = b.classname;
	Ent (t).set (&qfields::netname, E(b)->classname);
	// t.enemy = b;
	Ent (t).set (&qfields::enemy, Ent (b));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.dw_test_started = time;
	Ent (t).set (&qfields::dw_test_started, G->time);
	// entity em = find(world, classname, "target_bullethell");
	em = QBUILTINI(qb::find, G->world, fld::classname, QSTR(76290, "target_bullethell"));
	// if(em) // (the pattern sweep first: its emitter next to the player, at his height)
	if (em)
	{
		// t.dw_test_em = em;
		Ent (t).set (&qfields::dw_test_em, Ent (em));
		// t.dw_test_emorg = em.origin;
		Ent (t).set (&qfields::dw_test_emorg, E(em)->origin);
		// t.dw_test_emstyle = em.style;
		Ent (t).set (&qfields::dw_test_emstyle, E(em)->style);
		// t.dw_test_god = p.flags & FL_GODMODE;
		Ent (t).set (&qfields::dw_test_god, (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// t.dw_test_base = DW_Test_Edicts();
		F(OFS_RETURN) = qc::DW_Test_Edicts();
		Ent (t).set (&qfields::dw_test_base, F(OFS_RETURN));
		// t.dw_test_peak = t.dw_test_base;
		Ent (t).set (&qfields::dw_test_peak, E(t)->dw_test_base);
	}
	// t.think = DW_BossTest_Think;
	Ent (t).set (&qfields::think, G->DW_BossTest_Think);
	// t.nextthink = time + 0.5;
	Ent (t).set (&qfields::nextthink, G->time + 0.5f);
	// };
}

// dwell/dw_test.qc:199
void DW_WeaponsTest_Give (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Give, 5);
	int os, inst, t0, t1;
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon(p, 5.0f);
	// VR_WeaponUtil_EntAddWeapon(p, WID_LIGHTNING);
	qc::VR_WeaponUtil_EntAddWeapon(p, 11.0f);
	// VR_WeaponUtil_EntAddWeapon(p, WID_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon(p, 4.0f);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SUPER_SHOTGUN, 0, WeaponIdToBaseClipSize(WID_SUPER_SHOTGUN));
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(5.0f);
	qc::VRGiveEntWeapon(p, G->TRUE_, 5.0f, 0.0f, F(OFS_RETURN));
	// p.weaponinst.wi_dwvar = DW_VAR_ROTARY;
	Ent (E(p)->weaponinst).set (&qfields::wi_dwvar, G->TRUE_);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_LIGHTNING, 0, WeaponIdToBaseClipSize(WID_LIGHTNING));
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(11.0f);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 11.0f, 0.0f, F(OFS_RETURN));
	// p.weaponinst2.wi_dwvar = DW_VAR_LANCE;
	Ent (E(p)->weaponinst2).set (&qfields::wi_dwvar, G->VR_ATT_DAGGER_);
	// VR_Scene_HoldGiven(p, cVR_MainHand);
	qc::VR_Scene_HoldGiven(p, G->TRUE_);
	// VR_Scene_HoldGiven(p, cVR_OffHand);
	qc::VR_Scene_HoldGiven(p, G->cVR_OffHand);
	// entity inst = WeaponInst_New(WeaponIdToBaseClipSize(WID_SHOTGUN));
	inst = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(4.0f));
	// inst.wi_dwvar = 3; // (the retired Rifle's: dw_defs.qc)
	Ent (inst).set (&qfields::wi_dwvar, 3.0f);
	// p.holsterweapon0 = WID_SHOTGUN; p.holsterweaponflags0 = 0; p.holsterweaponinst0 = inst;
	Ent (p).set (&qfields::holsterweapon0, 4.0f);
	Ent (p).set (&qfields::holsterweaponflags0, 0.0f);
	Ent (p).set (&qfields::holsterweaponinst0, Ent (inst));
	// p.holsterweaponmodel0 = WeaponIdToModel(WID_SHOTGUN, 0);
	I(OFS_RETURN) = qc::WeaponIdToModel(4.0f, 0.0f);
	Ent (p).set (&qfields::holsterweaponmodel0, game::Str (I(OFS_RETURN)));
	// p.ammo_shells = 100;
	Ent (p).set (&qfields::ammo_shells, 100.0f);
	// p.ammo_cells = 100;
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	// self = os;
	G->self = Ent (os);
	// p.weaponinst.wi_dwvar, p.weapon2, p.weaponinst2.wi_dwvar, p.holsterweapon0, inst.wi_dwvar, DW_PackWeaponVariants(p)));
	t0 = E(p)->weaponinst.ofs ();
	t1 = E(p)->weaponinst2.ofs ();
	F(OFS_RETURN) = qc::DW_PackWeaponVariants(p);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76291, "dwweapons: given: main %g var %g, off %g var %g, holster0 %g..."), E(p)->weapon, E(t0)->wi_dwvar, E(p)->weapon2, E(t1)->wi_dwvar, E(p)->holsterweapon0, E(inst)->wi_dwvar, F(OFS_RETURN)));
	// };
}

// dwell/dw_test.qc:224
void DW_WeaponsTest_Hold (int g_, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Hold, 4);
	// setorigin(g, at - '0 0 8');
	QBUILTIN(qb::setorigin, g_, at - glm::vec3(0.0f, 0.0f, 8.0f));
	// g.velocity = '0 0 0';
	Ent (g_).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.movetype = MOVETYPE_NONE;
	Ent (g_).set (&qfields::movetype, 0.0f);
	// g.think = SUB_Null; // (frozen: no animation, no pain's steps off the line)
	Ent (g_).set (&qfields::think, G->SUB_Null);
	// g.th_pain = SUB_NullPain;
	Ent (g_).set (&qfields::th_pain, G->SUB_NullPain);
	// g.nextthink = time + 5;
	Ent (g_).set (&qfields::nextthink, G->time + 5.0f);
	// g.health = 1000;
	Ent (g_).set (&qfields::health, 1000.0f);
	// };
}

// dwell/dw_test.qc:237
void DW_WeaponsTest_Place (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Place, 11);
	int os;
	glm::vec3 src, dir;
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// vector src = VRGetMuzzlePos(xHand);
	src = (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand));
	// vector dir = VRGetWeaponFireRotFwd(xHand);
	dir = qc::VRGetWeaponFireRotFwd(xHand);
	// self = os;
	G->self = Ent (os);
	// DW_WeaponsTest_Hold(dw_wt_a, src + dir * 64);
	qc::DW_WeaponsTest_Hold(G->dw_wt_a.ofs (), src + (dir * 64.0f));
	// DW_WeaponsTest_Hold(dw_wt_b, src + dir * 128);
	qc::DW_WeaponsTest_Hold(G->dw_wt_b.ofs (), src + (dir * 128.0f));
	// };
}

// dwell/dw_test.qc:249
void DW_WeaponsTest_Shoot (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Shoot, 10);
	float fired;
	int os, t0;
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// dw_wt_a.health = dw_wt_b.health = 1000;
	Ent (G->dw_wt_b).set (&qfields::health, 1000.0f);
	Ent (G->dw_wt_a).set (&qfields::health, 1000.0f);
	// float fired = DW_FireVariant(xHand, &self.attack_finished);
	t0 = QCPP_ADDRESS(G->self, fld::attack_finished, 833545);
	fired = qc::DW_FireVariant(xHand, t0);
	// self = os;
	G->self = Ent (os);
	// VR_Test_Check(fired, sprintf("hand %g's variant %g fired", xHand, VRGetEntWeaponInst(p, xHand).wi_dwvar));
	QBUILTIN(qb::sprintf, QSTR(76292, "hand %g's variant %g fired"), xHand, E(qc::VRGetEntWeaponInst(p, xHand))->wi_dwvar);
	qc::VR_Test_Check(fired, QI(F(OFS_RETURN)));
	// };
}

// dwell/dw_test.qc:260
void DW_WeaponsTest_SwapHolster (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_SwapHolster, 16);
	float w;
	int keep;
	// entity keep = p.weaponinst;
	keep = E(p)->weaponinst.ofs ();
	// float w = p.weapon;
	w = E(p)->weapon;
	// p.weaponinst = p.holsterweaponinst0;
	Ent (p).set (&qfields::weaponinst, E(p)->holsterweaponinst0);
	// p.weapon = p.holsterweapon0;
	Ent (p).set (&qfields::weapon, E(p)->holsterweapon0);
	// p.holsterweaponinst0 = keep;
	Ent (p).set (&qfields::holsterweaponinst0, Ent (keep));
	// p.holsterweapon0 = w;
	Ent (p).set (&qfields::holsterweapon0, w);
	// VRSetEntWeaponClip(p, cVR_MainHand, 1);
	qc::VRSetEntWeaponClip(p, G->TRUE_, 1.0f);
	// };
}

// dwell/dw_test.qc:272
void DW_WeaponsTest_Targets (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Targets, 1);
	// if(dw_wt_a) { remove(dw_wt_a); }
	if (G->dw_wt_a)
	{
		QBUILTIN(qb::remove, G->dw_wt_a);
	}
	// if(dw_wt_b) { remove(dw_wt_b); }
	if (G->dw_wt_b)
	{
		QBUILTIN(qb::remove, G->dw_wt_b);
	}
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// dw_wt_a = VR_Test_Spawn(world, 0, p.origin + v_forward * 200 + '0 0 64', p.angles_y + 180);
	G->dw_wt_a = Ent (qc::VR_Test_Spawn(G->world.ofs (), 0.0f, (E(p)->origin + (G->v_forward * 200.0f)) + glm::vec3(0.0f, 0.0f, 64.0f), E(p)->angles.y + 180.0f));
	// dw_wt_b = VR_Test_Spawn(world, 0, p.origin + v_forward * 260 + '0 0 64', p.angles_y + 180);
	G->dw_wt_b = Ent (qc::VR_Test_Spawn(G->world.ofs (), 0.0f, (E(p)->origin + (G->v_forward * 260.0f)) + glm::vec3(0.0f, 0.0f, 64.0f), E(p)->angles.y + 180.0f));
	// };
}

// dwell/dw_test.qc:283
void DW_WeaponsTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Think, 6);
	float t1 = F(87953); // (read before written on a path: the VM's slot)
	float da, db, before, fired;
	int p, os, t0;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// dw_wt_frames++;
	G->dw_wt_frames = G->dw_wt_frames + 1.0f;
	// if(dw_wt_frames > 400)
	if (G->dw_wt_frames > 400.0f)
	{
		// VR_Test_Check(FALSE, "timed out");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(60373, "timed out"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(!dw_wt_a.takedamage || !dw_wt_b.takedamage) { return; } // (their monster start: a frame or two)
	t0 = QI(!E(G->dw_wt_a)->takedamage);
	if (!t0)
	{
		t1 = !E(G->dw_wt_b)->takedamage;
	}
	if (QF(t0) || t1)
	{
		return;
	}
	// float da = 1000 - dw_wt_a.health, db = 1000 - dw_wt_b.health;
	da = 1000.0f - E(G->dw_wt_a)->health;
	db = 1000.0f - E(G->dw_wt_b)->health;
	// if(dw_wt_step == 0)
	switch (qcpp_case(G->dw_wt_step))
	{
	case 0:
		// DW_WeaponsTest_SwapHolster(p);
		qc::DW_WeaponsTest_SwapHolster(p);
		// entity os = self;
		os = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// float before = dw_variant_shots;
		before = G->dw_variant_shots;
		// float fired = DW_FireVariant(cVR_MainHand, &self.attack_finished);
		t0 = QCPP_ADDRESS(G->self, fld::attack_finished, 833645);
		fired = qc::DW_FireVariant(G->TRUE_, t0);
		// self = os;
		G->self = Ent (os);
		// VR_Test_Check(!fired && dw_variant_shots == before,
		t0 = QI((!fired) && (G->dw_variant_shots == before));
		// sprintf("the holstered shotgun (the retired Rifle's variant %g): its shot ours, not Dwell's", p.weaponinst.wi_dwvar));
		QBUILTIN(qb::sprintf, QSTR(76293, "the holstered shotgun (the retired Rifle's variant %g): its ..."), E(E(p)->weaponinst)->wi_dwvar);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// DW_WeaponsTest_SwapHolster(p);
		qc::DW_WeaponsTest_SwapHolster(p);
		// DW_WeaponsTest_Place(p, cVR_MainHand);
		qc::DW_WeaponsTest_Place(p, G->TRUE_);
		// else if(dw_wt_step == 1) { DW_WeaponsTest_Shoot(p, cVR_MainHand); }
		break;
	case 1:
		qc::DW_WeaponsTest_Shoot(p, G->TRUE_);
		// else if(dw_wt_step == 2)
		break;
	case 2:
		// VR_Test_Check(da >= 2 && da <= 50 && db <= 50, sprintf("the Rotary Shotgun: pellets of 2, 20 at most (%g, %g)", da, db));
		t0 = QI((da >= 2.0f) && (da <= 50.0f));
		t0 = QI(QF(t0) && (db <= 50.0f));
		QBUILTIN(qb::sprintf, QSTR(76294, "the Rotary Shotgun: pellets of 2, 20 at most (%g, %g)"), da, db);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// DW_WeaponsTest_Targets(p);
		qc::DW_WeaponsTest_Targets(p);
		// else if(dw_wt_step == 3) { VRSetEntWeaponClip(p, cVR_OffHand, 6); DW_WeaponsTest_Place(p, cVR_OffHand); }
		break;
	case 3:
		qc::VRSetEntWeaponClip(p, G->cVR_OffHand, 6.0f);
		qc::DW_WeaponsTest_Place(p, G->cVR_OffHand);
		// else if(dw_wt_step == 4) { DW_WeaponsTest_Shoot(p, cVR_OffHand); }
		break;
	case 4:
		qc::DW_WeaponsTest_Shoot(p, G->cVR_OffHand);
		// else
		// VR_Test_Check(da >= 150 && da <= 188 && db >= 150 && db <= 188, sprintf("the Crystal Lance: 150 to each, through the first (%g, %g)", da, db));
		break;
	default:
		t0 = QI((da >= 150.0f) && (da <= 188.0f));
		t0 = QI(QF(t0) && (db >= 150.0f));
		t0 = QI(QF(t0) && (db <= 188.0f));
		QBUILTIN(qb::sprintf, QSTR(76295, "the Crystal Lance: 150 to each, through the first (%g, %g)"), da, db);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// remove(dw_wt_a);
		QBUILTIN(qb::remove, G->dw_wt_a);
		// remove(dw_wt_b);
		QBUILTIN(qb::remove, G->dw_wt_b);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
		// dw_wt_step++;
		break;
	}
	G->dw_wt_step = G->dw_wt_step + 1.0f;
	// };
}

// dwell/dw_test.qc:339
void DW_GruntTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GruntTest_Think, 10);
	float k, before, clip, ternary, t1, d1, t2, d2, t0;
	int g_, pr, inst, oldself, p, os, t1_87953;
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// self.cnt = self.cnt + 1;
	t1_87953 = QCPP_ADDRESS(G->self, fld::cnt, 833735);
	QCPP_STOREP(t1_87953, QI(E(G->self)->cnt + 1.0f));
	// if(self.cnt < 4) { return; }
	if (E(G->self)->cnt < 4.0f)
	{
		return;
	}
	// for(k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 2.0f)) break;
		// entity g = dw_gt_g[k];
		g_ = (qc::ArrayGet_dw_gt_g(k), I(OFS_RETURN));
		// entity pr = g.vr_ag_prop;
		pr = E(g_)->vr_ag_prop.ofs ();
		// entity inst = pr.weaponinst;
		inst = E(pr)->weaponinst.ofs ();
		// float before = dw_variant_shots, clip = inst.wi_clip;
		before = G->dw_variant_shots;
		clip = E(inst)->wi_clip;
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = g;
		G->self = Ent (g_);
		// g.enemy = dw_gt_t[k];
		qc::ArrayGet_dw_gt_t(k);
		Ent (g_).set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// pr.vr_ag_hk = 0;
		Ent (pr).set (&qfields::vr_ag_hk, 0.0f);
		// VR_AG_ShootProp(pr);
		qc::VR_AG_ShootProp(pr);
		// self = oldself;
		G->self = Ent (oldself);
		// VR_Test_Check(dw_variant_shots == before + 1 && inst.wi_clip == clip - (k ? 6 : 1),
		t0 = G->dw_variant_shots == (before + 1.0f);
		if (QI(t0))
		{
			t1_87953 = QI(E(inst)->wi_clip);
			if (k != 0.0f)
			{
				ternary = 6.0f;
			}
			else
			{
				ternary = 1.0f;
			}
			t1_87953 = QI(QF(t1_87953) == (clip - ternary));
		}
		t0 = t0 && QF(t1_87953);
		// sprintf("%s: Dwell's shot fired (%g shots, clip %g -> %g)", pr.netname, dw_variant_shots - before, clip, inst.wi_clip));
		t1_87953 = QI(G->dw_variant_shots - before);
		QBUILTIN(qb::sprintf, QSTR(76298, "%s: Dwell's shot fired (%g shots, clip %g -> %g)"), E(pr)->netname.bits (), t1_87953, clip, E(inst)->wi_clip);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// remove(dw_gt_t[k]);
		QBUILTIN(qb::remove, (qc::ArrayGet_dw_gt_t(k), F(OFS_RETURN)));
		// }
		k = k + 1.0f;
	}
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// p.dw_haste_finished = time + 5;
	Ent (p).set (&qfields::dw_haste_finished, G->time + 5.0f);
	// DW_PowerupFrame();
	qc::DW_PowerupFrame();
	// float t1 = p.vr_ad_tint, d1 = p.vr_ad_tintden;
	t1 = E(p)->vr_ad_tint;
	d1 = E(p)->vr_ad_tintden;
	// p.dw_berserk_finished = time + 5;
	Ent (p).set (&qfields::dw_berserk_finished, G->time + 5.0f);
	// DW_PowerupFrame();
	qc::DW_PowerupFrame();
	// float t2 = p.vr_ad_tint, d2 = p.vr_ad_tintden;
	t2 = E(p)->vr_ad_tint;
	d2 = E(p)->vr_ad_tintden;
	// p.dw_haste_finished = p.dw_berserk_finished = time - 1;
	t0 = G->time - 1.0f;
	Ent (p).set (&qfields::dw_berserk_finished, t0);
	Ent (p).set (&qfields::dw_haste_finished, t0);
	// DW_PowerupFrame();
	qc::DW_PowerupFrame();
	// DW_PowerupFrame();
	qc::DW_PowerupFrame();
	// self = os;
	G->self = Ent (os);
	// VR_Test_Check(t1 == 255 * 65536 + 255 * 256 && d1 == 10, sprintf("Haste tints yellow (%g, %g)", t1, d1));
	t0 = (t1 == 16776960.0f) && (d1 == 10.0f);
	QBUILTIN(qb::sprintf, QSTR(76300, "Haste tints yellow (%g, %g)"), t1, d1);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(t2 == 255 * 65536 + 128 * 256 && d2 == 20, sprintf("Haste and Berserk tint orange (%g, %g)", t2, d2));
	t1_87953 = QI(d2 == 20.0f);
	t0 = (t2 == 16744448.0f) && QF(t1_87953);
	QBUILTIN(qb::sprintf, QSTR(76302, "Haste and Berserk tint orange (%g, %g)"), t2, d2);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(!p.vr_ad_tintden && !p.vr_dw_tinted, sprintf("both ended: no tint (%g)", p.vr_ad_tintden));
	t0 = !E(p)->vr_ad_tintden;
	if (QI(t0))
	{
		t1_87953 = QI(!E(p)->vr_dw_tinted);
	}
	t0 = t0 && QF(t1_87953);
	QBUILTIN(qb::sprintf, QSTR(76303, "both ended: no tint (%g)"), E(p)->vr_ad_tintden);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// dwell/dw_test.qc:382
void DW_GruntTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GruntTest, 3);
	float k, wid, ternary, t0;
	int g_, inst, pr, t, t1;
	// VR_Test_BeginFlags("dwgrunt", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76304, "dwgrunt"), G->TRUE_);
	// p.flags = p.flags | FL_GODMODE | FL_NOTARGET;
	t1 = QCPP_ADDRESS(p, fld::flags, 833855);
	QCPP_STOREP(t1, QI((float)((int)(float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) | (int)G->VR_HANDGUARD_MAIN_)));
	// vr_agt_player = p;
	G->vr_agt_player = Ent (p);
	// for(k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 2.0f)) break;
		// float wid = k ? WID_LIGHTNING : WID_SUPER_SHOTGUN;
		if (k != 0.0f)
		{
			ternary = 11.0f;
		}
		else
		{
			ternary = 5.0f;
		}
		wid = ternary;
		// makevectors(p.angles);
		QBUILTIN(qb::makevectors, E(p)->angles);
		// entity g = VR_AGT_Spawn(-1, 220 + 140 * k);
		g_ = qc::VR_AGT_Spawn(-1.0f, 220.0f + (140.0f * k));
		// entity inst = WeaponInst_New(0);
		inst = qc::WeaponInst_New(0.0f);
		// inst.wi_dwvar = DW_VariantFor(wid);
		F(OFS_RETURN) = qc::DW_VariantFor(wid);
		Ent (inst).set (&qfields::wi_dwvar, F(OFS_RETURN));
		// inst.wi_clip = 30;
		t0 = QF(QCPP_ADDRESS(inst, fld::wi_clip, 833882));
		QCPP_STOREP(QI(t0), I(672));
		// VR_AG_Arm(g, wid, 0, inst);
		qc::VR_AG_Arm(g_, wid, 0.0f, inst);
		// entity pr = g.vr_ag_prop;
		pr = E(g_)->vr_ag_prop.ofs ();
		// VR_Test_Check(pr && pr.weaponinst == inst && inst.wi_dwvar == DW_VariantFor(wid),
		if (pr)
		{
			t0 = E(pr)->weaponinst.ofs () == inst;
		}
		t0 = QF(pr) && t0;
		if (QI(t0))
		{
			t1 = QI(E(inst)->wi_dwvar);
			t1 = QI(QF(t1) == qc::DW_VariantFor(wid));
		}
		t0 = t0 && QF(t1);
		// sprintf("%s armed: its record and variant kept (variant %g)", DW_VariantName(DW_VariantFor(wid)), inst.wi_dwvar));
		I(OFS_RETURN) = qc::DW_VariantName(qc::DW_VariantFor(wid));
		QBUILTIN(qb::sprintf, QSTR(76305, "%s armed: its record and variant kept (variant %g)"), F(OFS_RETURN), E(inst)->wi_dwvar);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(pr.netname == DW_VariantName(inst.wi_dwvar), sprintf("named %s", pr.netname));
		t0 = E(pr)->netname.bits ();
		t0 = QCPP_SEQ(QI(t0), qc::DW_VariantName(E(inst)->wi_dwvar));
		QBUILTIN(qb::sprintf, QSTR(76306, "named %s"), E(pr)->netname.bits ());
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// makevectors(g.angles);
		QBUILTIN(qb::makevectors, E(g_)->angles);
		// dw_gt_g[k] = g;
		qc::ArraySet_dw_gt_g(k, g_);
		// dw_gt_t[k] = VR_Test_Spawn(world, 0, g.origin + v_forward * 128 + '0 0 8', g.angles_y + 180);
		I(OFS_RETURN) = qc::VR_Test_Spawn(G->world.ofs (), 0.0f, (E(g_)->origin + (G->v_forward * 128.0f)) + glm::vec3(0.0f, 0.0f, 8.0f), E(g_)->angles.y + 180.0f);
		qc::ArraySet_dw_gt_t(k, QI(F(OFS_RETURN)));
		// DW_WeaponsTest_Hold(dw_gt_t[k], dw_gt_t[k].origin);
		qc::ArrayGet_dw_gt_t(k);
		t0 = F(OFS_RETURN);
		qc::DW_WeaponsTest_Hold(QI(t0), E((qc::ArrayGet_dw_gt_t(k), I(OFS_RETURN)))->origin);
		// }
		k = k + 1.0f;
	}
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "dw_grunttest";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76309, "dw_grunttest")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.think = DW_GruntTest_Think;
	Ent (t).set (&qfields::think, G->DW_GruntTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:419
void DW_ModelsTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ModelsTest_Think, 4);
	const Ent self = game::self ();
	float data, adOn, t0;
	int p, rotary, ternary, ternary_77503, lance, ternary_77505, ternary_77506, widow;
	bool t1;
	// entity p = self.owner;
	p = self->owner.ofs ();
	// dw_mt_frames = dw_mt_frames + 1;
	G->dw_mt_frames = G->dw_mt_frames + 1.0f;
	// if(dw_mt_frames < 3)
	if (G->dw_mt_frames < 3.0f)
	{
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// float data = DW_Data();
	data = qc::DW_Data();
	// VR_Test_BeginFlags("dwmodels", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76310, "dwmodels"), G->TRUE_);
	// VR_Test_Check(data, "Dwell's data found (its folder)");
	qc::VR_Test_Check(data, QSTR(76311, "Dwell's data found (its folder)"));
	// string rotary = DW_RotaryGauntlet() ? "progs/dw_rotary.mdl#vr" : "progs/dw_shot3.mdl#vr"; // (vr_dw_rotary_gauntlet)
	t0 = qc::DW_RotaryGauntlet() != 0.0f;
	if (QI(t0))
	{
		ternary = QSTR(76178, "progs/dw_rotary.mdl#vr");
	}
	else
	{
		ternary = QSTR(76179, "progs/dw_shot3.mdl#vr");
	}
	rotary = ternary;
	// VR_Test_Check(p.weaponmodel == (data ? rotary : WeaponIdToModel(WID_SUPER_SHOTGUN, 0)),
	t0 = E(p)->weaponmodel.bits ();
	if (data != 0.0f)
	{
		ternary_77503 = rotary;
	}
	else
	{
		ternary_77503 = qc::WeaponIdToModel(5.0f, 0.0f);
	}
	t0 = QCPP_SEQ(QI(t0), ternary_77503);
	// sprintf("the Rotary Shotgun drawn as itself (%s)", p.weaponmodel));
	QBUILTIN(qb::sprintf, QSTR(76312, "the Rotary Shotgun drawn as itself (%s)"), E(p)->weaponmodel.bits ());
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// string lance = DW_LancePole() ? "progs/dw_lance.mdl#vr" : "progs/dw_rail.mdl#vr"; // (vr_dw_lance_pole)
	t0 = qc::DW_LancePole() != 0.0f;
	if (QI(t0))
	{
		ternary_77505 = QSTR(58385, "progs/dw_lance.mdl#vr");
	}
	else
	{
		ternary_77505 = QSTR(76180, "progs/dw_rail.mdl#vr");
	}
	lance = ternary_77505;
	// VR_Test_Check(p.weaponmodel2 == (data ? lance : WeaponIdToModel(WID_LIGHTNING, 0)),
	t0 = E(p)->weaponmodel2.bits ();
	t1 = data != 0.0f;
	if (t1)
	{
		ternary_77506 = lance;
	}
	else
	{
		ternary_77506 = qc::WeaponIdToModel(11.0f, 0.0f);
	}
	t0 = QCPP_SEQ(QI(t0), ternary_77506);
	// sprintf("the Crystal Lance drawn as itself (%s)", p.weaponmodel2));
	QBUILTIN(qb::sprintf, QSTR(76313, "the Crystal Lance drawn as itself (%s)"), E(p)->weaponmodel2.bits ());
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(p.holsterweaponmodel0 == WeaponIdToModel(WID_SHOTGUN, 0),
	t0 = E(p)->holsterweaponmodel0.bits ();
	t0 = QCPP_SEQ(QI(t0), qc::WeaponIdToModel(4.0f, 0.0f));
	// sprintf("the holstered shotgun (the retired Rifle's variant) drawn as ours (%s)", p.holsterweaponmodel0));
	QBUILTIN(qb::sprintf, QSTR(76314, "the holstered shotgun (the retired Rifle's variant) drawn as..."), E(p)->holsterweaponmodel0.bits ());
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(AD_WeaponModel(WID_SUPER_SHOTGUN, 0, world) == WeaponIdToModel(WID_SUPER_SHOTGUN, 0),
	I(OFS_RETURN) = qc::AD_WeaponModel(5.0f, 0.0f, G->world.ofs ());
	t0 = F(OFS_RETURN);
	// "a plain super shotgun drawn as ours");
	qc::VR_Test_Check(float(QCPP_SEQ(QI(t0), qc::WeaponIdToModel(5.0f, 0.0f))), QSTR(76315, "a plain super shotgun drawn as ours"));
	// entity widow = WeaponInst_New(WeaponIdToBaseClipSize(WID_SUPER_SHOTGUN));
	widow = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(5.0f));
	// widow.wi_adup = ad_IT_UPGRADE_SSG;
	Ent (widow).set (&qfields::wi_adup, G->VR_ATT_DAGGER_);
	// float adOn = vr_ad_data && AD_WeaponUpgraded(world, widow, ad_IT_UPGRADE_SSG);
	if (G->vr_ad_data != 0.0f)
	{
		F(OFS_RETURN) = qc::AD_WeaponUpgraded(G->world.ofs (), widow, G->VR_ATT_DAGGER_);
	}
	adOn = G->vr_ad_data && F(OFS_RETURN);
	// VR_Test_Check(!adOn || AD_WeaponModel(WID_SUPER_SHOTGUN, 0, widow) == "progs/v_shot3.mdl#vr",
	t0 = !adOn || QCPP_SEQ(qc::AD_WeaponModel(5.0f, 0.0f, widow), QSTR(70371, "progs/v_shot3.mdl#vr"));
	// sprintf("AD's Widowmaker still its own (%s)", AD_WeaponModel(WID_SUPER_SHOTGUN, 0, widow)));
	I(OFS_RETURN) = qc::AD_WeaponModel(5.0f, 0.0f, widow);
	QBUILTIN(qb::sprintf, QSTR(76316, "AD's Widowmaker still its own (%s)"), F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// remove(widow);
	QBUILTIN(qb::remove, widow);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// dwell/dw_test.qc:451
void DW_ModelsTest (int p, float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ModelsTest, 2);
	float wid, ternary, t0;
	int t, os;
	// if(xRequest == 205)
	if (xRequest == 205.0f)
	{
		// DW_WeaponsTest_Give(p);
		qc::DW_WeaponsTest_Give(p);
		// p.weaponmodel = WeaponIdToModel(WID_SUPER_SHOTGUN, 0);
		I(OFS_RETURN) = qc::WeaponIdToModel(5.0f, 0.0f);
		Ent (p).set (&qfields::weaponmodel, game::Str (I(OFS_RETURN)));
		// p.weaponmodel2 = WeaponIdToModel(WID_LIGHTNING, 0);
		I(OFS_RETURN) = qc::WeaponIdToModel(11.0f, 0.0f);
		Ent (p).set (&qfields::weaponmodel2, game::Str (I(OFS_RETURN)));
		// dw_mt_frames = 0;
		G->dw_mt_frames = 0.0f;
		// entity t = spawn();
		t = QBUILTINI(qb::spawn);
		// t.classname = "dw_modelstest";
		Ent (t).set (&qfields::classname, game::Str (QSTR(76317, "dw_modelstest")));
		// t.owner = p;
		Ent (t).set (&qfields::owner, Ent (p));
		// t.think = DW_ModelsTest_Think;
		Ent (t).set (&qfields::think, G->DW_ModelsTest_Think);
		// t.nextthink = time;
		Ent (t).set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// float wid = xRequest == 206 ? WID_SUPER_SHOTGUN : WID_LIGHTNING;
	if (xRequest == 206.0f)
	{
		ternary = 5.0f;
	}
	else
	{
		ternary = 11.0f;
	}
	wid = ternary;
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VR_WeaponUtil_EntAddWeapon(p, wid);
	qc::VR_WeaponUtil_EntAddWeapon(p, wid);
	// VRGiveEntWeapon(p, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(wid);
	qc::VRGiveEntWeapon(p, G->TRUE_, wid, 0.0f, F(OFS_RETURN));
	// p.weaponinst.wi_dwvar = DW_VariantFor(wid);
	t0 = E(p)->weaponinst.bits ();
	F(OFS_RETURN) = qc::DW_VariantFor(wid);
	Ent (QI(t0)).set (&qfields::wi_dwvar, F(OFS_RETURN));
	// VR_Scene_HoldGiven(p, cVR_MainHand);
	qc::VR_Scene_HoldGiven(p, G->TRUE_);
	// p.weaponmodel = WeaponIdToModel(wid, 0); // (as a hand's draw sets it: swapped for Dwell's by AD_SyncWeaponModels)
	I(OFS_RETURN) = qc::WeaponIdToModel(wid, 0.0f);
	Ent (p).set (&qfields::weaponmodel, game::Str (I(OFS_RETURN)));
	// p.ammo_shells = 100;
	Ent (p).set (&qfields::ammo_shells, 100.0f);
	// p.ammo_cells = 100;
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor(G->TRUE_);
	// self = os;
	G->self = Ent (os);
	// bprint(sprintf("dwmodels: %s in the main hand\n", DW_VariantName(DW_VariantFor(wid))));
	I(OFS_RETURN) = qc::DW_VariantName(qc::DW_VariantFor(wid));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76318, "dwmodels: %s in the main hand\n"), F(OFS_RETURN)));
	// };
}

// dwell/dw_test.qc:491
void DW_RifleGoneTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RifleGoneTest, 3);
	float n, picks, shotguns, undecodable, c, armed, dwell, rifle, h, t0, t1;
	int g_, pr, ternary, inst;
	// VR_Test_BeginFlags("dwrifle", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76319, "dwrifle"), G->TRUE_);
	// float n, picks = 0, shotguns = 0, undecodable = 0;
	picks = 0.0f;
	shotguns = 0.0f;
	undecodable = 0.0f;
	// for(n = 0; n < 4000; n++)
	n = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(n < 4000.0f)) break;
		// float c = VR_AG_PickWeapon();
		c = qc::VR_AG_PickWeapon();
		// if(c <= 0) { continue; }
		if (c <= 0.0f)
		{
			// picks++;
		}
		else
		{
			picks = picks + 1.0f;
			// if(!VR_AG_Decode(c)) { undecodable++; continue; }
			t0 = qc::VR_AG_Decode(c);
			if (!QI(t0))
			{
				undecodable = undecodable + 1.0f;
				// if(vr_ag_dec_wid == WID_SHOTGUN) { shotguns++; }
			}
			else if (G->vr_ag_dec_wid == 4.0f)
			{
				shotguns = shotguns + 1.0f;
			}
			// }
		}
		n = n + 1.0f;
	}
	// VR_Test_Check(picks > 0 && undecodable == 0, sprintf("the pool: %g weapons in 4000 picks (%g shotguns), every one decoded (%g not)",
	t1 = undecodable == 0.0f;
	t0 = (picks > 0.0f) && t1;
	// picks, shotguns, undecodable));
	QBUILTIN(qb::sprintf, QSTR(76320, "the pool: %g weapons in 4000 picks (%g shotguns), every one ..."), picks, shotguns, undecodable);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// vr_agt_player = p;
	G->vr_agt_player = Ent (p);
	// float armed = 0, dwell = 0, rifle = 0;
	armed = 0.0f;
	dwell = 0.0f;
	rifle = 0.0f;
	// for(n = 0; n < 48; n++)
	n = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(n < 48.0f)) break;
		// entity g = VR_AGT_Spawn(0, 200);
		g_ = qc::VR_AGT_Spawn(0.0f, 200.0f);
		// for(float h = 0; h < 2; h++)
		h = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(h < 2.0f)) break;
			// pr = h ? g.vr_ag_prop2 : g.vr_ag_prop;
			if (h != 0.0f)
			{
				ternary = E(g_)->vr_ag_prop2.ofs ();
			}
			else
			{
				ternary = E(g_)->vr_ag_prop.ofs ();
			}
			pr = ternary;
			// if(!pr) { continue; }
			if (!pr)
			{
				// armed++;
			}
			else
			{
				armed = armed + 1.0f;
				// if(pr.weaponinst && pr.weaponinst.wi_dwvar) { dwell++; }
				t0 = E(pr)->weaponinst.bits ();
				if (QI(t0))
				{
					t1 = E(E(pr)->weaponinst)->wi_dwvar;
				}
				if (t0 && t1)
				{
					dwell = dwell + 1.0f;
				}
				// if(pr.netname == "Rifle" || strstrofs(pr.model, "dw_rifle", 0) >= 0) { rifle++; }
				t0 = QCPP_SEQ(E(pr)->netname, QSTR(76321, "Rifle"));
				if (!QI(t0))
				{
					t1 = QBUILTINF(qb::strstrofs, E(pr)->model.bits (), QSTR(76322, "dw_rifle"), 0.0f) >= 0.0f;
				}
				if (t0 || t1)
				{
					rifle = rifle + 1.0f;
				}
				// }
			}
			h = h + 1.0f;
		}
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove(g_);
		// }
		n = n + 1.0f;
	}
	// VR_Test_Check(armed > 0 && dwell == 0 && rifle == 0,
	t0 = (armed > 0.0f) && (dwell == 0.0f);
	t1 = rifle == 0.0f;
	t0 = t0 && t1;
	// sprintf("48 armed from the pool: %g weapons, %g with a Dwell variant, %g the Rifle", armed, dwell, rifle));
	QBUILTIN(qb::sprintf, QSTR(76323, "48 armed from the pool: %g weapons, %g with a Dwell variant,..."), armed, dwell, rifle);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(DW_VariantFor(WID_SHOTGUN) == 0 && DW_VRModelOf(WID_SHOTGUN) == "",
	t0 = qc::DW_VariantFor(4.0f) == 0.0f && QCPP_SEQ(qc::DW_VRModelOf(4.0f), QSTR(53425, ""));
	// sprintf("a shotgun has no Dwell variant (%g) nor Dwell model (\"%s\")", DW_VariantFor(WID_SHOTGUN), DW_VRModelOf(WID_SHOTGUN)));
	F(OFS_RETURN) = qc::DW_VariantFor(4.0f);
	t1 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::DW_VRModelOf(4.0f);
	QBUILTIN(qb::sprintf, QSTR(76324, "a shotgun has no Dwell variant (%g) nor Dwell model (\"%s\")"), t1, F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// entity inst = WeaponInst_New(0);
	inst = qc::WeaponInst_New(0.0f);
	// inst.wi_dwvar = 3; // (an older save's Rifle record)
	Ent (inst).set (&qfields::wi_dwvar, 3.0f);
	// VR_Test_Check(DW_WeaponModel(WID_SHOTGUN, inst) == "" && VR_AG_NameOf(WID_SHOTGUN, 0, inst) == WeaponNameOf(WID_SHOTGUN, 0),
	t0 = QCPP_SEQ(qc::DW_WeaponModel(4.0f, inst), QSTR(53425, ""));
	if (QI(t0))
	{
		I(OFS_RETURN) = qc::VR_AG_NameOf(4.0f, 0.0f, inst);
		t1 = F(OFS_RETURN);
		t1 = QCPP_SEQ(QI(t1), qc::WeaponNameOf(4.0f, 0.0f));
	}
	t0 = t0 && t1;
	// sprintf("an older save's Rifle record is a plain shotgun: %s", VR_AG_NameOf(WID_SHOTGUN, 0, inst)));
	I(OFS_RETURN) = qc::VR_AG_NameOf(4.0f, 0.0f, inst);
	QBUILTIN(qb::sprintf, QSTR(76325, "an older save's Rifle record is a plain shotgun: %s"), F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// remove(inst);
	QBUILTIN(qb::remove, inst);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// dwell/dw_test.qc:537
int DW_PickupTest_Make (int p, int xClass, int xSpawn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PickupTest_Make, 4);
	int os, e;
	// entity os = self;
	os = G->self.ofs ();
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// self.classname = xClass;
	game::self ().set (&qfields::classname, game::Str (xClass));
	// setorigin(self, p.origin + v_forward * 64 + '0 0 16');
	QBUILTIN(qb::setorigin, G->self, (E(p)->origin + (G->v_forward * 64.0f)) + glm::vec3(0.0f, 0.0f, 16.0f));
	// vr_grab_made = world;
	G->vr_grab_made = G->world;
	// xSpawn();
	QCALLD(xSpawn);
	// entity e = self;
	e = G->self.ofs ();
	// self = os;
	G->self = Ent (os);
	// return e;
	return e;
}

// dwell/dw_test.qc:551
void DW_PickupTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PickupTest, 3);
	float t1 = F(77524); // (read before written on a path: the VM's slot)
	float touching, k, wid, ternary_77506, vr, ternary_77508, bits, bwid, ternary_77515, bit, ternary_77517, hand, ternary_77519, shells, t4, t5, t9;
	int os, pk, ternary, ternary_77509, w, ternary_77512, b, wp, fp, t0;
	// VR_Test_BeginFlags("dwpickup", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76326, "dwpickup"), G->TRUE_);
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// self = os;
	G->self = Ent (os);
	// float touching = p.touchinghand;
	touching = E(p)->touchinghand;
	// p.touchinghand = cVR_FakeHand; // (the body's touch: the first free hand)
	Ent (p).set (&qfields::touchinghand, G->VR_ATT_DAGGER_);
	// entity pk = DW_PickupTest_Make(p, "weapon_quad_shotgun", dw_weapon_quad_shotgun);
	pk = qc::DW_PickupTest_Make(p, QSTR(76327, "weapon_quad_shotgun"), G->dw_weapon_quad_shotgun.num ());
	// self = pk; other = p; weapon_touch(); self = os;
	G->self = Ent (pk);
	G->other = Ent (p);
	qc::weapon_touch();
	G->self = Ent (os);
	// VR_Test_Check(pk.model == "" && p.weapon == WID_SUPER_SHOTGUN && p.weaponinst.wi_dwvar == DW_VAR_ROTARY,
	t0 = QI(QCPP_SEQ(E(pk)->model, QSTR(53425, "")));
	if (t0)
	{
		t1 = E(p)->weapon == 5.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(E(p)->weaponinst)->wi_dwvar == G->TRUE_;
	}
	t0 = QI(QF(t0) && t1);
	// sprintf("the map's Rotary Shotgun taken: weapon %g variant %g, pickup %s", p.weapon, p.weaponinst.wi_dwvar,
	t1 = E(p)->weaponinst.bits ();
	// pk.model == "" ? "gone" : "still there"));
	if (QCPP_SEQ(E(pk)->model, QSTR(53425, "")))
	{
		ternary = QSTR(57367, "gone");
	}
	else
	{
		ternary = QSTR(58205, "still there");
	}
	QBUILTIN(qb::sprintf, QSTR(76328, "the map's Rotary Shotgun taken: weapon %g variant %g, pickup..."), E(p)->weapon, E(QI(t1))->wi_dwvar, ternary);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// pk = DW_PickupTest_Make(p, "weapon_railgun", dw_weapon_railgun);
	pk = qc::DW_PickupTest_Make(p, QSTR(76329, "weapon_railgun"), G->dw_weapon_railgun.num ());
	// self = pk; other = p; weapon_touch(); self = os;
	G->self = Ent (pk);
	G->other = Ent (p);
	qc::weapon_touch();
	G->self = Ent (os);
	// VR_Test_Check(pk.model == "" && p.weapon2 == WID_LIGHTNING && p.weaponinst2.wi_dwvar == DW_VAR_LANCE,
	t0 = QI(QCPP_SEQ(E(pk)->model, QSTR(53425, "")));
	if (t0)
	{
		t1 = E(p)->weapon2 == 11.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(E(p)->weaponinst2)->wi_dwvar == G->VR_ATT_DAGGER_;
	}
	t0 = QI(QF(t0) && t1);
	// sprintf("the map's Crystal Lance taken: off hand weapon %g variant %g", p.weapon2, p.weaponinst2.wi_dwvar));
	t1 = E(p)->weaponinst2.bits ();
	QBUILTIN(qb::sprintf, QSTR(76330, "the map's Crystal Lance taken: off hand weapon %g variant %g"), E(p)->weapon2, E(QI(t1))->wi_dwvar);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// p.touchinghand = touching;
	Ent (p).set (&qfields::touchinghand, touching);
	// for(k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 2.0f)) break;
		// float wid = k == 0 ? WID_SUPER_SHOTGUN : WID_LIGHTNING;
		if (k == 0.0f)
		{
			ternary_77506 = 5.0f;
		}
		else
		{
			ternary_77506 = 11.0f;
		}
		wid = ternary_77506;
		// float vr = k == 0 ? DW_VAR_ROTARY : DW_VAR_LANCE;
		if (k == 0.0f)
		{
			ternary_77508 = G->TRUE_;
		}
		else
		{
			ternary_77508 = G->VR_ATT_DAGGER_;
		}
		vr = ternary_77508;
		// DW_PickupTest_Make(p, "toolgun", k == 0 ? toolgun_dw_rotary : toolgun_dw_lance);
		if (k == 0.0f)
		{
			ternary_77509 = G->toolgun_dw_rotary.num ();
		}
		else
		{
			ternary_77509 = G->toolgun_dw_lance.num ();
		}
		qc::DW_PickupTest_Make(p, QSTR(76331, "toolgun"), ternary_77509);
		// entity w = vr_grab_made;
		w = G->vr_grab_made.ofs ();
		// VR_Test_Check(w != world && w.classname == "thrown_weapon" && w.weapon == wid && w.weaponinst.wi_dwvar == vr &&
		t0 = QI(w != G->world.ofs ());
		if (t0)
		{
			t1 = QCPP_SEQ(E(w)->classname, QSTR(53762, "thrown_weapon"));
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(w)->weapon == wid;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(E(w)->weaponinst)->wi_dwvar == vr;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			// w.model == DW_VRModelOf(wid), sprintf("the toolgun's %s laid as a prop: %s, weapon %g variant %g, model %s",
			t1 = E(w)->model.bits ();
			t1 = QCPP_SEQ(QI(t1), qc::DW_VRModelOf(wid));
		}
		t0 = QI(QF(t0) && t1);
		// DW_VariantName(vr), w.classname, w.weapon, w.weaponinst.wi_dwvar, w.model));
		I(OFS_RETURN) = qc::DW_VariantName(vr);
		QBUILTIN(qb::sprintf, QSTR(76332, "the toolgun's %s laid as a prop: %s, weapon %g variant %g, m..."), F(OFS_RETURN), E(w)->classname.bits (), E(w)->weapon, E(E(w)->weaponinst)->wi_dwvar, E(w)->model.bits ());
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// if(k == 0 && w != world)
		t1 = w != G->world.ofs ();
		if ((k == 0.0f) && t1)
		{
			// VR_Test_Check(w.weaponinst.wi_clip == VR_ClipSizeOf(WID_SUPER_SHOTGUN, w.weaponinst),
			t0 = QI(E(E(w)->weaponinst)->wi_clip);
			t0 = QI(QF(t0) == qc::VR_ClipSizeOf(5.0f, QI(E(w)->weaponinst.bits ())));
			// sprintf("the toolgun's Rotary Shotgun comes loaded: %g", w.weaponinst.wi_clip));
			t1 = E(w)->weaponinst.bits ();
			QBUILTIN(qb::sprintf, QSTR(76333, "the toolgun's Rotary Shotgun comes loaded: %g"), E(QI(t1))->wi_clip);
			qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		}
		// }
		k = k + 1.0f;
	}
	// float bits = MG3_BloodyBits();
	bits = qc::MG3_BloodyBits();
	// MG3_SetBloodyBits(0);
	qc::MG3_SetBloodyBits(0.0f);
	// for(k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 2.0f)) break;
		// DW_PickupTest_Make(p, "toolgun", k == 0 ? toolgun_bloody_sg : toolgun_bloody_ssg);
		if (k == 0.0f)
		{
			ternary_77512 = G->toolgun_bloody_sg.num ();
		}
		else
		{
			ternary_77512 = G->toolgun_bloody_ssg.num ();
		}
		qc::DW_PickupTest_Make(p, QSTR(76331, "toolgun"), ternary_77512);
		// entity b = vr_grab_made;
		b = G->vr_grab_made.ofs ();
		// float bwid = k == 0 ? WID_SHOTGUN : WID_SUPER_SHOTGUN;
		if (k == 0.0f)
		{
			ternary_77515 = 4.0f;
		}
		else
		{
			ternary_77515 = 5.0f;
		}
		bwid = ternary_77515;
		// float bit = k == 0 ? MG3_BLOODY_SG : MG3_BLOODY_SSG;
		if (k == 0.0f)
		{
			ternary_77517 = G->TRUE_;
		}
		else
		{
			ternary_77517 = G->VR_ATT_DAGGER_;
		}
		bit = ternary_77517;
		// VR_Test_Check(b != world && b.classname == "thrown_weapon" && b.weapon == bwid && b.vr_bloody_bit == bit &&
		t0 = QI(b != G->world.ofs ());
		if (t0)
		{
			t1 = QCPP_SEQ(E(b)->classname, QSTR(53762, "thrown_weapon"));
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(b)->weapon == bwid;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(b)->vr_bloody_bit == bit;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			// b.model == WeaponIdToModel(bwid, 0), sprintf("the toolgun's %s laid as a prop: %s, weapon %g, bit %g, model %s",
			t1 = E(b)->model.bits ();
			t1 = QCPP_SEQ(QI(t1), qc::WeaponIdToModel(bwid, 0.0f));
		}
		t0 = QI(QF(t0) && t1);
		// b.netname, b.classname, b.weapon, b.vr_bloody_bit, b.model));
		QBUILTIN(qb::sprintf, QSTR(76334, "the toolgun's %s laid as a prop: %s, weapon %g, bit %g, mode..."), E(b)->netname.bits (), E(b)->classname.bits (), E(b)->weapon, E(b)->vr_bloody_bit, E(b)->model.bits ());
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// if(b == world) { continue; }
		if (b == G->world.ofs ())
		{
			// float hand = k == 0 ? cVR_MainHand : cVR_OffHand;
		}
		else
		{
			if (k == 0.0f)
			{
				ternary_77519 = G->TRUE_;
			}
			else
			{
				ternary_77519 = G->cVR_OffHand;
			}
			hand = ternary_77519;
			// self = p;
			G->self = Ent (p);
			// VRGiveEntWeapon(p, hand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon(p, hand, 0.0f, 0.0f, 0.0f);
			// self = os;
			G->self = Ent (os);
			// float shells = p.ammo_shells;
			shells = E(p)->ammo_shells;
			// float* wp = VRGetEntWeaponPtr(p, hand);
			wp = QI(QF(qc::VRGetEntWeaponPtr(p, hand)));
			// float* fp = VRGetEntWeaponFlagsPtr(p, hand);
			fp = QI(QF(qc::VRGetEntWeaponFlagsPtr(p, hand)));
			// wpnthrow_handtouch_impl(hand, b, p, wp, fp);
			qc::wpnthrow_handtouch_impl(hand, b, p, wp, fp);
			// self = os;
			G->self = Ent (os);
			// VR_Test_Check(VRGetEntWeapon(p, hand) == bwid && (MG3_BloodyBits() & bit) && p.ammo_shells > shells,
			t1 = hand != G->cVR_OffHand;
			t5 = E(p)->weapon2 * (hand == G->cVR_OffHand);
			t4 = ((E(p)->weapon * t1) + t5) == bwid;
			if (QI(t4))
			{
				t5 = (float)((int)qc::MG3_BloodyBits() & (int)bit);
			}
			t4 = t4 && t5;
			if (QI(t4))
			{
				t5 = E(p)->ammo_shells > shells;
			}
			t4 = t4 && t5;
			// sprintf("taken: the hand holds %g, bloody bits %g, shells %g -> %g", VRGetEntWeapon(p, hand), MG3_BloodyBits(),
			t9 = (E(p)->weapon * (hand != G->cVR_OffHand)) + (E(p)->weapon2 * (hand == G->cVR_OffHand));
			F(OFS_RETURN) = qc::MG3_BloodyBits();
			// shells, p.ammo_shells));
			QBUILTIN(qb::sprintf, QSTR(76335, "taken: the hand holds %g, bloody bits %g, shells %g -> %g"), t9, F(OFS_RETURN), shells, E(p)->ammo_shells);
			qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
			// }
		}
		k = k + 1.0f;
	}
	// MG3_SetBloodyBits(bits);
	qc::MG3_SetBloodyBits(bits);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// dwell/dw_test.qc:624
int DW_GateTest_Find (int xField, int xValue, int xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GateTest_Find, 1);
	int e, ternary;
	// entity e = world;
	e = G->world.ofs ();
	// while((e = find(e, classname, xClass)))
s834624:
	frame.loop (4);
	QBUILTIN(qb::find, e, fld::classname, xClass);
	e = I(OFS_RETURN);
	if (QI(F(OFS_RETURN)))
	{
		// if((xField == "target" ? e.target : e.targetname) == xValue) { return e; }
		if (QCPP_SEQ(xField, QSTR(68509, "target")))
		{
			ternary = E(e)->target.id ();
		}
		else
		{
			ternary = E(e)->targetname.id ();
		}
		if (!QCPP_SEQ(ternary, xValue)) goto s834624;
		return e;
	}
	// return world;
	return G->world.ofs ();
}

// dwell/dw_test.qc:634
void DW_GateTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GateTest_Think, 5);
	float t3 = F(88003); // (read before written on a path: the VM's slot)
	float open, k, t0;
	int p, w1, w2, dest, ternary, t, sheet, ternary_77508, d, os;
	glm::vec3 mid, from;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// entity w1 = DW_GateTest_Find("targetname", "ep1_fakewall", "func_wall");
	w1 = qc::DW_GateTest_Find(QSTR(68508, "targetname"), QSTR(76336, "ep1_fakewall"), QSTR(64033, "func_wall"));
	// entity w2 = DW_GateTest_Find("targetname", "ep2_fakewall", "func_wall");
	w2 = qc::DW_GateTest_Find(QSTR(68508, "targetname"), QSTR(76337, "ep2_fakewall"), QSTR(64033, "func_wall"));
	// float open = w1 && w2 && w1.solid == SOLID_NOT && w2.solid == SOLID_NOT && !w1.modelindex && !w2.modelindex &&
	t0 = QF(w1) && QF(w2);
	if (QI(t0))
	{
		t3 = E(w1)->solid == G->cVR_OffHand;
	}
	t0 = t0 && t3;
	if (QI(t0))
	{
		t3 = E(w2)->solid == G->cVR_OffHand;
	}
	t0 = t0 && t3;
	if (QI(t0))
	{
		t3 = !E(w1)->modelindex;
	}
	t0 = t0 && t3;
	if (QI(t0))
	{
		t3 = !E(w2)->modelindex;
	}
	t0 = t0 && t3;
	if (QI(t0))
	{
		// !w1.cu_buddy && !w2.cu_buddy;
		t3 = QCPP_ENOT(E(w1)->cu_buddy);
	}
	t0 = t0 && t3;
	if (QI(t0))
	{
		t3 = QCPP_ENOT(E(w2)->cu_buddy);
	}
	open = t0 && t3;
	// if(!open && time < dw_gt_until)
	if ((!open) && (G->time < G->dw_gt_until))
	{
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// VR_Test_Check(open, sprintf("the corridors' walls toggled away (solid %g, %g)", w1.solid, w2.solid));
	QBUILTIN(qb::sprintf, QSTR(76338, "the corridors' walls toggled away (solid %g, %g)"), E(w1)->solid, E(w2)->solid);
	qc::VR_Test_Check(open, QI(F(OFS_RETURN)));
	// for(k = 1; k <= 2; k++)
	k = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k <= 2.0f)) break;
		// string dest = k == 1 ? "ep1_tunneltele" : "ep2_tunneltele";
		if (k == 1.0f)
		{
			ternary = QSTR(76339, "ep1_tunneltele");
		}
		else
		{
			ternary = QSTR(76340, "ep2_tunneltele");
		}
		dest = ternary;
		// entity t = DW_GateTest_Find("target", dest, "trigger_teleport");
		t = qc::DW_GateTest_Find(QSTR(68509, "target"), dest, QSTR(53551, "trigger_teleport"));
		// entity sheet = DW_GateTest_Find("targetname", k == 1 ? "ep1_portal" : "ep2_portal", "func_fade");
		if (k == 1.0f)
		{
			ternary_77508 = QSTR(76341, "ep1_portal");
		}
		else
		{
			ternary_77508 = QSTR(76342, "ep2_portal");
		}
		sheet = qc::DW_GateTest_Find(QSTR(68508, "targetname"), ternary_77508, QSTR(76343, "func_fade"));
		// entity d = find(world, targetname, dest);
		d = QBUILTINI(qb::find, G->world, fld::targetname, dest);
		// if(!t || !sheet || !d)
		t0 = QCPP_ENOT(t) || QCPP_ENOT(sheet);
		if (t0 || QCPP_ENOT(d))
		{
			// VR_Test_Check(FALSE, sprintf("episode %g's teleporter, portal sheet and destination found", k));
			QBUILTIN(qb::sprintf, QSTR(76344, "episode %g's teleporter, portal sheet and destination found"), k);
			qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// continue;
			// vector mid = (t.absmin + t.absmax) * 0.5;
		}
		else
		{
			mid = (E(t)->absmin + E(t)->absmax) * 0.5f;
			// vector from = (sheet.absmin + sheet.absmax) * 0.5;
			from = (E(sheet)->absmin + E(sheet)->absmax) * 0.5f;
			// from_z = mid_z = t.absmin_z + 24 + 2; // (standing height: the hull's bottom on the floor)
			mid.z = (E(t)->absmin.z + 24.0f) + 2.0f;
			from.z = mid.z;
			// tracebox(from, VEC_HULL_MIN, VEC_HULL_MAX, mid, FALSE, p);
			QBUILTIN(qb::tracebox, from, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, mid, G->cVR_OffHand, p);
			// VR_Test_Check(trace_fraction >= 1 || trace_ent == t, sprintf("episode %g: walkable from the portal to its "
			t0 = (G->trace_fraction >= 1.0f) || (G->trace_ent.ofs () == t);
			// trace_ent.classname, trace_ent.owner.classname));
			QBUILTIN(qb::sprintf, QSTR(76345, "episode %g: walkable from the portal to its teleporter (%v t..."), k, from, mid, G->trace_endpos, E(G->trace_ent)->classname.bits (), E(E(G->trace_ent)->owner)->classname.bits ());
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(!(t.cu_customflags & cu_CFL_LOCKED), sprintf("episode %g's teleporter unlocked", k));
			t0 = !(float)((int)E(t)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			QBUILTIN(qb::sprintf, QSTR(76346, "episode %g's teleporter unlocked"), k);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// setorigin(p, mid);
			QBUILTIN(qb::setorigin, p, mid);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// entity os = self;
			os = G->self.ofs ();
			// self = t; other = p;
			G->self = Ent (t);
			G->other = Ent (p);
			// t.touch();
			QCALLD(E(t)->touch);
			// self = os;
			G->self = Ent (os);
			// VR_Test_Check(vlen(p.origin - d.origin) < 64, sprintf("episode %g's teleporter took the player to %v (%v)", k,
			t0 = qbi::vlen(E(p)->origin - E(d)->origin) < 64.0f;
			// d.origin, p.origin));
			QBUILTIN(qb::sprintf, QSTR(76347, "episode %g's teleporter took the player to %v (%v)"), k, E(d)->origin, E(p)->origin);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// }
		}
		k = k + 1.0f;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// dwell/dw_test.qc:681
void DW_GateTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GateTest, 3);
	float t1 = F(88003); // (read before written on a path: the VM's slot)
	float k, t0;
	int r1, r2, ped, ternary, os, t;
	// VR_Test_BeginFlags("dwgate", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76348, "dwgate"), G->TRUE_);
	// entity r1 = DW_GateTest_Find("targetname", "rune1_set", "trigger_relay");
	r1 = qc::DW_GateTest_Find(QSTR(68508, "targetname"), QSTR(76349, "rune1_set"), QSTR(75862, "trigger_relay"));
	// entity r2 = DW_GateTest_Find("targetname", "rune2_set", "trigger_relay");
	r2 = qc::DW_GateTest_Find(QSTR(68508, "targetname"), QSTR(76350, "rune2_set"), QSTR(75862, "trigger_relay"));
	// VR_Test_Check(r1 && r2 && !(r1.cu_customflags & cu_CFL_LOCKED) && !(r2.cu_customflags & cu_CFL_LOCKED),
	t0 = QF(r1) && QF(r2);
	if (QI(t0))
	{
		t1 = !(float)((int)E(r1)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !(float)((int)E(r2)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	// "the pedestals' relays unlocked by the spawn point's targets (start1_targets)");
	qc::VR_Test_Check(float(t0 && t1), QSTR(76351, "the pedestals' relays unlocked by the spawn point's targets ..."));
	// for(k = 1; k <= 2; k++)
	k = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k <= 2.0f)) break;
		// entity ped = DW_GateTest_Find("target", k == 1 ? "rune1_set" : "rune2_set", "trigger_once");
		if (k == 1.0f)
		{
			ternary = QSTR(76349, "rune1_set");
		}
		else
		{
			ternary = QSTR(76350, "rune2_set");
		}
		ped = qc::DW_GateTest_Find(QSTR(68509, "target"), ternary, QSTR(55124, "trigger_once"));
		// VR_Test_Check(ped != world, sprintf("rune %g's pedestal found", k));
		t0 = ped != G->world.ofs ();
		QBUILTIN(qb::sprintf, QSTR(76352, "rune %g's pedestal found"), k);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(!ped) { continue; }
		if (!ped)
		{
			// entity os = self;
		}
		else
		{
			os = G->self.ofs ();
			// self = ped; other = p;
			G->self = Ent (ped);
			G->other = Ent (p);
			// ped.touch();
			QCALLD(E(ped)->touch);
			// self = os;
			G->self = Ent (os);
			// }
		}
		k = k + 1.0f;
	}
	// dw_gt_until = time + 10;
	G->dw_gt_until = G->time + 10.0f;
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "dw_gatetest";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76353, "dw_gatetest")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.think = DW_GateTest_Think;
	Ent (t).set (&qfields::think, G->DW_GateTest_Think);
	// t.nextthink = time + 0.1;
	Ent (t).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// dwell/dw_test.qc:712
void DW_KamiTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_KamiTest_Think, 5);
	const Ent self = game::self ();
	float t1 = F(88003); // (read before written on a path: the VM's slot)
	int p, k, t0;
	// entity p = self.owner;
	p = self->owner.ofs ();
	// entity k = dw_kt_kami;
	k = G->dw_kt_kami.ofs ();
	// if(k.classname == "monster_kamikaze" && k.takedamage != DAMAGE_NO && time < dw_kt_born + 15)
	t0 = QI(QCPP_SEQ(E(k)->classname, QSTR(55779, "monster_kamikaze")));
	if (t0)
	{
		t1 = E(k)->takedamage != G->cVR_OffHand;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = G->time < (G->dw_kt_born + 15.0f);
	}
	if (QF(t0) && t1)
	{
		// dw_kt_last = vlen(VR_AI_Origin(p) - k.origin);
		QSETV(OFS_RETURN, qc::VR_AI_Origin(p));
		G->dw_kt_last = qbi::vlen(QV(OFS_RETURN) - E(k)->origin);
		// self.nextthink = time + 0.05;
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
		// return;
		return;
	}
	// if(!self.cnt) // (dead: its burst follows 0.05 s later, dw_kami_die; the verdict 0.3 s on)
	if (!QI(self->cnt))
	{
		// self.cnt = 1;
		self.set (&qfields::cnt, 1.0f);
		// self.ltime = time;
		self.set (&qfields::ltime, G->time);
		// self.nextthink = time + 0.3;
		self.set (&qfields::nextthink, G->time + 0.300000012f);
		// return;
		return;
	}
	// VR_Test_Check(self.ltime >= dw_kt_born + 0.5, sprintf("it chased first: burst %.2f s after it was made, %g units away",
	t0 = QI(self->ltime >= (G->dw_kt_born + 0.5f));
	// self.ltime - dw_kt_born, dw_kt_far));
	QBUILTIN(qb::sprintf, QSTR(76354, "it chased first: burst %.2f s after it was made, %g units aw..."), self->ltime - G->dw_kt_born, G->dw_kt_far);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_Test_Check(self.ltime < dw_kt_born + 15, "it burst within 15 s");
	qc::VR_Test_Check(float(self->ltime < (G->dw_kt_born + 15.0f)), QSTR(76355, "it burst within 15 s"));
	// VR_Test_Check(dw_kt_last < 100, sprintf("it burst near the player: %.0f units from him", dw_kt_last));
	t0 = QI(G->dw_kt_last < 100.0f);
	QBUILTIN(qb::sprintf, QSTR(76356, "it burst near the player: %.0f units from him"), G->dw_kt_last);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_Test_Check(dw_boom_count > dw_kt_booms, sprintf("its explosion drawn (%g explosions)", dw_boom_count - dw_kt_booms));
	t0 = QI(G->dw_boom_count > G->dw_kt_booms);
	QBUILTIN(qb::sprintf, QSTR(76357, "its explosion drawn (%g explosions)"), G->dw_boom_count - G->dw_kt_booms);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// dwell/dw_test.qc:739
void DW_KamiTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_KamiTest, 3);
	float yaw, best, bestYaw, t0;
	int os, t;
	glm::vec3 v0, v1;
	// VR_Test_BeginFlags("dwkami", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76358, "dwkami"), G->TRUE_);
	// float yaw, best = 0, bestYaw = 0;
	best = 0.0f;
	bestYaw = 0.0f;
	// for(yaw = 0; yaw < 360; yaw += 45)
	yaw = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(yaw < 360.0f)) break;
		// tracebox(p.origin, '-16 -16 -24', '16 16 24', p.origin + DW_Yaw(yaw) * 600, TRUE, p);
		v0 = E(p)->origin;
		v1 = qc::DW_Yaw(yaw) * 600.0f;
		QBUILTIN(qb::tracebox, E(p)->origin, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 24.0f), v0 + v1, G->TRUE_, p);
		// if(trace_fraction * 600 > best) { best = trace_fraction * 600; bestYaw = yaw; }
		if ((G->trace_fraction * 600.0f) > best)
		{
			best = G->trace_fraction * 600.0f;
			bestYaw = yaw;
		}
		// }
		yaw = yaw + 45.0f;
	}
	// dw_kt_far = min(500, best - 32);
	G->dw_kt_far = qbi::min_(500.0f, best - 32.0f);
	// VR_Test_Check(dw_kt_far >= 250, sprintf("room for the chase: %g units clear at yaw %g", best, bestYaw));
	t0 = G->dw_kt_far >= 250.0f;
	QBUILTIN(qb::sprintf, QSTR(76359, "room for the chase: %g units clear at yaw %g"), best, bestYaw);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// entity os = self;
	os = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, p.origin + DW_Yaw(bestYaw) * dw_kt_far);
	v0 = E(p)->origin;
	QSETV(OFS_RETURN, qc::DW_Yaw(bestYaw));
	QBUILTIN(qb::setorigin, G->self, v0 + (QV(OFS_RETURN) * G->dw_kt_far));
	// self.angles = '0 1 0' * (bestYaw + 180);
	v0 = glm::vec3(0.0f, 1.0f, 0.0f) * (bestYaw + 180.0f);
	game::self ().set (&qfields::angles, v0);
	// dw_monster_kamikaze();
	qc::dw_monster_kamikaze();
	// dw_kt_kami = self;
	G->dw_kt_kami = G->self;
	// self = os;
	G->self = Ent (os);
	// dw_kt_born = time;
	G->dw_kt_born = G->time;
	// dw_kt_booms = dw_boom_count;
	G->dw_kt_booms = G->dw_boom_count;
	// dw_kt_last = dw_kt_far;
	G->dw_kt_last = G->dw_kt_far;
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "dw_kamitest";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76360, "dw_kamitest")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.think = DW_KamiTest_Think;
	Ent (t).set (&qfields::think, G->DW_KamiTest_Think);
	// t.nextthink = time + 0.5; // (its start, walkmonster_start's, has given it its damage by then)
	Ent (t).set (&qfields::nextthink, G->time + 0.5f);
	// };
}

// dwell/dw_test.qc:772
void DW_StuckTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_StuckTest_Think, 6);
	const Ent self = game::self ();
	float inside, t0, t1;
	int p, b;
	// entity p = self.owner;
	p = self->owner.ofs ();
	// entity b = self.enemy;
	b = self->enemy.ofs ();
	// float inside = p.absmin_x < b.absmax_x && p.absmax_x > b.absmin_x && p.absmin_y < b.absmax_y &&
	t1 = E(b)->absmax.x;
	t0 = E(p)->absmin.x < t1;
	if (QI(t0))
	{
		t1 = E(p)->absmax.x > E(b)->absmin.x;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(p)->absmin.y < E(b)->absmax.y;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// p.absmax_y > b.absmin_y && p.absmin_z < b.absmax_z && p.absmax_z > b.absmin_z;
		t1 = E(p)->absmax.y > E(b)->absmin.y;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(p)->absmin.z < E(b)->absmax.z;
	}
	inside = (t0 && t1) && E(p)->absmax.z > E(b)->absmin.z;
	// if(inside && time < dw_st_until)
	if (inside && (G->time < G->dw_st_until))
	{
		// self.nextthink = time + 0.05;
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
		// return;
		return;
	}
	// VR_Test_Check(!inside, sprintf("the player put out of its box: at %v, its box %v to %v", p.origin, b.absmin, b.absmax));
	t0 = !inside;
	QBUILTIN(qb::sprintf, QSTR(76361, "the player put out of its box: at %v, its box %v to %v"), E(p)->origin, E(b)->absmin, E(b)->absmax);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// tracebox(p.origin, p.mins, p.maxs, p.origin, FALSE, p);
	QBUILTIN(qb::tracebox, E(p)->origin, E(p)->mins, E(p)->maxs, E(p)->origin, G->cVR_OffHand, p);
	// VR_Test_Check(!trace_startsolid, sprintf("he is free there (in %s)", trace_ent.classname));
	t0 = !G->trace_startsolid;
	QBUILTIN(qb::sprintf, QSTR(76362, "he is free there (in %s)"), E(G->trace_ent)->classname.bits ());
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vlen(p.origin - dw_st_from) < 240, sprintf("moved %.0f units: just outside it", vlen(p.origin - dw_st_from)));
	t0 = qbi::vlen(E(p)->origin - G->dw_st_from) < 240.0f;
	F(OFS_RETURN) = qbi::vlen(E(p)->origin - G->dw_st_from);
	QBUILTIN(qb::sprintf, QSTR(76363, "moved %.0f units: just outside it"), F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// dwell/dw_test.qc:791
void DW_StuckTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_StuckTest, 3);
	int b, t;
	// VR_Test_BeginFlags("dwstuck", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76364, "dwstuck"), G->TRUE_);
	// entity b = find(world, classname, "monster_d2boss");
	b = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55783, "monster_d2boss"));
	// VR_Test_Check(b != world, "the map's Sculptor found");
	qc::VR_Test_Check(float(b != G->world.ofs ()), QSTR(76365, "the map's Sculptor found"));
	// if(!b) { VR_Test_Verdict(); return; }
	if (!b)
	{
		qc::VR_Test_Verdict();
		return;
	}
	// DW_D2_FightBox(b);
	qc::DW_D2_FightBox(b);
	// b.think = dw_d2_think;
	Ent (b).set (&qfields::think, G->dw_d2_think);
	// b.nextthink = time + 0.1;
	Ent (b).set (&qfields::nextthink, G->time + 0.100000001f);
	// dw_st_from = b.origin + '60 0 0';
	G->dw_st_from = E(b)->origin + glm::vec3(60.0f, 0.0f, 0.0f);
	// setorigin(p, dw_st_from);
	QBUILTIN(qb::setorigin, p, G->dw_st_from);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// dw_st_until = time + 3;
	G->dw_st_until = G->time + 3.0f;
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "dw_stucktest";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76366, "dw_stucktest")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.enemy = b;
	Ent (t).set (&qfields::enemy, Ent (b));
	// t.think = DW_StuckTest_Think;
	Ent (t).set (&qfields::think, G->DW_StuckTest_Think);
	// t.nextthink = time + 0.05;
	Ent (t).set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// dwell/dw_test.qc:817
void DW_LanceTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceTest_Think, 5);
	float t0;
	int p, os;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// dw_lt_frames = dw_lt_frames + 1;
	G->dw_lt_frames = G->dw_lt_frames + 1.0f;
	// entity os = self;
	os = G->self.ofs ();
	// if(dw_lt_frames == 3)
	if (G->dw_lt_frames == 3.0f)
	{
		// VR_Test_BeginFlags("dwlance", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(76152, "dwlance"), G->TRUE_);
		// VR_Test_Check(DW_Data(), "Dwell's data found (its folder)");
		qc::VR_Test_Check(qc::DW_Data(), QSTR(76311, "Dwell's data found (its folder)"));
		// VR_Test_Check(p.weaponmodel == "progs/dw_lance.mdl#vr", sprintf("the Lance drawn as a lance (%s)", p.weaponmodel));
		t0 = QCPP_SEQ(E(p)->weaponmodel, QSTR(58385, "progs/dw_lance.mdl#vr"));
		QBUILTIN(qb::sprintf, QSTR(76367, "the Lance drawn as a lance (%s)"), E(p)->weaponmodel.bits ());
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// self = p;
		G->self = Ent (p);
		// VR_Test_Check(DW_LanceHeld(cVR_MainHand), "its blow the crystal head's (DW_LanceMelee)");
		qc::VR_Test_Check(qc::DW_LanceHeld(G->TRUE_), QSTR(76368, "its blow the crystal head's (DW_LanceMelee)"));
		// self = os;
		G->self = Ent (os);
		// cvar_set("vr_dw_lance_pole", "0");
		QBUILTIN(qb::cvar_set, QSTR(51967, "vr_dw_lance_pole"), QSTR(53525, "0"));
		// p.weaponmodel = WeaponIdToModel(WID_LIGHTNING, 0); // (as a hand's draw sets it: swapped by AD_SyncWeaponModels)
		I(OFS_RETURN) = qc::WeaponIdToModel(11.0f, 0.0f);
		Ent (p).set (&qfields::weaponmodel, game::Str (I(OFS_RETURN)));
		// else if(dw_lt_frames == 6)
	}
	else if (G->dw_lt_frames == 6.0f)
	{
		// VR_Test_Check(p.weaponmodel == "progs/dw_rail.mdl#vr", sprintf("vr_dw_lance_pole 0: the pistol (%s)", p.weaponmodel));
		t0 = QCPP_SEQ(E(p)->weaponmodel, QSTR(76180, "progs/dw_rail.mdl#vr"));
		QBUILTIN(qb::sprintf, QSTR(76369, "vr_dw_lance_pole 0: the pistol (%s)"), E(p)->weaponmodel.bits ());
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// self = p;
		G->self = Ent (p);
		// VR_Test_Check(!DW_LanceHeld(cVR_MainHand), "vr_dw_lance_pole 0: the gun's club");
		qc::VR_Test_Check(float(!qc::DW_LanceHeld(G->TRUE_)), QSTR(76370, "vr_dw_lance_pole 0: the gun's club"));
		// self = os;
		G->self = Ent (os);
		// cvar_set("vr_dw_lance_pole", ftos(dw_lt_was));
		QBUILTIN(qb::ftos, G->dw_lt_was);
		QBUILTIN(qb::cvar_set, QSTR(51967, "vr_dw_lance_pole"), F(OFS_RETURN));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:847
void DW_LanceTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceTest, 2);
	int t;
	// dw_lt_was = cvar("vr_dw_lance_pole");
	G->dw_lt_was = QBUILTINF(qb::cvar, QSTR(51967, "vr_dw_lance_pole"));
	// cvar_set("vr_dw_lance_pole", "1");
	QBUILTIN(qb::cvar_set, QSTR(51967, "vr_dw_lance_pole"), QSTR(54853, "1"));
	// DW_ModelsTest(p, 207);
	qc::DW_ModelsTest(p, 207.0f);
	// dw_lt_frames = 0;
	G->dw_lt_frames = 0.0f;
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "dw_lancetest";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76371, "dw_lancetest")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.think = DW_LanceTest_Think;
	Ent (t).set (&qfields::think, G->DW_LanceTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:871
void DW_ChargeTest_Place (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest_Place, 9);
	int os;
	glm::vec3 src, dir;
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// vector src = VRGetMuzzlePos(cVR_MainHand);
	src = (E(G->self)->muzzlepos * 1.0f) + (E(G->self)->offmuzzlepos * 0.0f);
	// vector dir = VRGetWeaponFireRotFwd(cVR_MainHand);
	dir = qc::VRGetWeaponFireRotFwd(G->TRUE_);
	// self = os;
	G->self = Ent (os);
	// DW_WeaponsTest_Hold(dw_ct_a, src + dir * 64);
	qc::DW_WeaponsTest_Hold(G->dw_ct_a.ofs (), src + (dir * 64.0f));
	// };
}

// dwell/dw_test.qc:881
void DW_ChargeTest_End (int)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest_End, 5);
	// dw_lc_test = dw_lc_test_press = 0;
	G->dw_lc_test_press = 0.0f;
	G->dw_lc_test = 0.0f;
	// localcmd(sprintf("tune vr_dw_lance_charge %g\n", dw_ct_was)); // (a tunable: set by `tune`)
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(76372, "tune vr_dw_lance_charge %g\n"), G->dw_ct_was));
	// cvar_set("vr_dw_lance_pole", ftos(dw_lt_was));
	QBUILTIN(qb::ftos, G->dw_lt_was);
	QBUILTIN(qb::cvar_set, QSTR(51967, "vr_dw_lance_pole"), F(OFS_RETURN));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(dw_ct_a);
	QBUILTIN(qb::remove, G->dw_ct_a);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// dwell/dw_test.qc:891
void DW_ChargeTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest_Think, 6);
	float t1 = F(88003); // (read before written on a path: the VM's slot)
	float dmg, shots;
	int p, os, t0;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// dw_ct_frames++;
	G->dw_ct_frames = G->dw_ct_frames + 1.0f;
	// if(dw_ct_frames > 1500)
	if (G->dw_ct_frames > 1500.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out (step %g)", dw_ct_step));
		QBUILTIN(qb::sprintf, QSTR(75437, "timed out (step %g)"), G->dw_ct_step);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// DW_ChargeTest_End(p);
		qc::DW_ChargeTest_End(p);
		// return;
		return;
	}
	// if(!dw_ct_a.takedamage) { return; } // (its monster start: a frame or two)
	if (!QI(E(G->dw_ct_a)->takedamage))
	{
		return;
	}
	// float dmg = 1000 - dw_ct_a.health;
	dmg = 1000.0f - E(G->dw_ct_a)->health;
	// float shots = dw_variant_shots - dw_ct_shots;
	shots = G->dw_variant_shots - G->dw_ct_shots;
	// if(dw_ct_step == 0)
	if (G->dw_ct_step == 0.0f)
	{
		// VR_Test_BeginFlags("dwcharge", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(76373, "dwcharge"), G->TRUE_);
		// entity os = self;
		os = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// VR_Test_Check(DW_LanceCharged(cVR_MainHand), "the Lance in the main hand charges its shots");
		qc::VR_Test_Check(qc::DW_LanceCharged(G->TRUE_), QSTR(76374, "the Lance in the main hand charges its shots"));
		// self = os;
		G->self = Ent (os);
		// localcmd("tune vr_dw_lance_charge 1\n");
		QBUILTIN(qb::localcmd, QSTR(76375, "tune vr_dw_lance_charge 1\n"));
		// dw_lc_test = 1;
		G->dw_lc_test = 1.0f;
		// dw_lc_test_press = 0;
		G->dw_lc_test_press = 0.0f;
		// DW_ChargeTest_Place(p);
		qc::DW_ChargeTest_Place(p);
		// dw_ct_cells = p.ammo_cells;
		G->dw_ct_cells = E(p)->ammo_cells;
		// dw_ct_shots = dw_variant_shots;
		G->dw_ct_shots = G->dw_variant_shots;
		// dw_ct_starts = dw_lc_starts;
		G->dw_ct_starts = G->dw_lc_starts;
		// dw_ct_cancels = dw_lc_cancels;
		G->dw_ct_cancels = G->dw_lc_cancels;
		// dw_ct_fires = dw_lc_fires;
		G->dw_ct_fires = G->dw_lc_fires;
		// dw_ct_step = 1;
		G->dw_ct_step = 1.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 1) // (its refire over: it may attack)
	if (G->dw_ct_step == 1.0f)
	{
		// if(time < p.attack_finished || cvar_hget(cvarh_vr_dw_lance_charge) != 1) { return; }
		t0 = QI(G->time < E(p)->attack_finished);
		if (!t0)
		{
			t1 = qbi::cvar_hget(G->cvarh_vr_dw_lance_charge) != 1.0f;
		}
		if (QF(t0) || t1)
		{
			return;
		}
		// dw_lc_test_press = 1;
		G->dw_lc_test_press = 1.0f;
		// dw_ct_step = 2;
		G->dw_ct_step = 2.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 2)
	if (G->dw_ct_step == 2.0f)
	{
		// if(p.dw_lc1 < 0.5) { return; }
		if (E(p)->dw_lc1 < 0.5f)
		{
			return;
		}
		// VR_Test_Check(dw_lc_starts == dw_ct_starts + 1 && fabs(time - p.dw_lc_s1 - 0.5) <= 0.03,
		t0 = QI(G->dw_lc_starts == (G->dw_ct_starts + 1.0f));
		if (t0)
		{
			t1 = qbi::fabs((G->time - E(p)->dw_lc_s1) - 0.5f) <= 0.0299999993f;
		}
		t0 = QI(QF(t0) && t1);
		// sprintf("charge time 1: half charged %.3f s after it began (0.5; charges begun %g)", time - p.dw_lc_s1,
		// dw_lc_starts - dw_ct_starts));
		QBUILTIN(qb::sprintf, QSTR(76376, "charge time 1: half charged %.3f s after it began (0.5; char..."), G->time - E(p)->dw_lc_s1, G->dw_lc_starts - G->dw_ct_starts);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// dw_lc_test_press = 0;
		G->dw_lc_test_press = 0.0f;
		// dw_ct_step = 3;
		G->dw_ct_step = 3.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 3)
	if (G->dw_ct_step == 3.0f)
	{
		// if(p.dw_lc1 > 0) { return; }
		if (E(p)->dw_lc1 > 0.0f)
		{
			return;
		}
		// VR_Test_Check(dw_lc_cancels == dw_ct_cancels + 1 && dw_lc_fires == dw_ct_fires,
		t0 = QI((G->dw_lc_cancels == (G->dw_ct_cancels + 1.0f)) && (G->dw_lc_fires == G->dw_ct_fires));
		// sprintf("let go at half charge: a charge let go short (%g), none fired (%g)", dw_lc_cancels - dw_ct_cancels,
		// dw_lc_fires - dw_ct_fires));
		QBUILTIN(qb::sprintf, QSTR(76377, "let go at half charge: a charge let go short (%g), none fire..."), G->dw_lc_cancels - G->dw_ct_cancels, G->dw_lc_fires - G->dw_ct_fires);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// VR_Test_Check(dmg == 0 && shots == 0 && p.ammo_cells == dw_ct_cells,
		t1 = shots == 0.0f;
		t0 = QI((dmg == 0.0f) && t1);
		if (t0)
		{
			t1 = E(p)->ammo_cells == G->dw_ct_cells;
		}
		t0 = QI(QF(t0) && t1);
		// sprintf("let go at half charge: no shot (%g), no damage (%g), no cells (%g of %g)", shots, dmg, p.ammo_cells, dw_ct_cells));
		QBUILTIN(qb::sprintf, QSTR(76378, "let go at half charge: no shot (%g), no damage (%g), no cell..."), shots, dmg, E(p)->ammo_cells, G->dw_ct_cells);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// dw_ct_wait = 0;
		G->dw_ct_wait = 0.0f;
		// dw_ct_step = 4;
		G->dw_ct_step = 4.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 4)
	if (G->dw_ct_step == 4.0f)
	{
		// if(++dw_ct_wait < 20) { return; }
		G->dw_ct_wait = G->dw_ct_wait + 1.0f;
		if (G->dw_ct_wait < 20.0f)
		{
			return;
		}
		// VR_Test_Check(dmg == 0 && shots == 0, sprintf("no shot later (%g frames on: %g shots, %g damage)", dw_ct_wait, shots, dmg));
		t0 = QI((dmg == 0.0f) && (shots == 0.0f));
		QBUILTIN(qb::sprintf, QSTR(76379, "no shot later (%g frames on: %g shots, %g damage)"), G->dw_ct_wait, shots, dmg);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// localcmd("tune vr_dw_lance_charge 0.5\n");
		QBUILTIN(qb::localcmd, QSTR(76380, "tune vr_dw_lance_charge 0.5\n"));
		// DW_ChargeTest_Place(p);
		qc::DW_ChargeTest_Place(p);
		// dw_ct_step = 10;
		G->dw_ct_step = 10.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 10) // (the setting taken: the next frame's commands)
	if (G->dw_ct_step == 10.0f)
	{
		// if(cvar_hget(cvarh_vr_dw_lance_charge) != 0.5) { return; }
		t0 = QI(qbi::cvar_hget(G->cvarh_vr_dw_lance_charge) != 0.5f);
		if (t0)
		{
			return;
		}
		// dw_lc_test_press = 1;
		G->dw_lc_test_press = 1.0f;
		// dw_ct_step = 5;
		G->dw_ct_step = 5.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 5)
	if (G->dw_ct_step == 5.0f)
	{
		// if(p.dw_lc1 < 1) { return; }
		if (E(p)->dw_lc1 < 1.0f)
		{
			return;
		}
		// VR_Test_Check(fabs(time - p.dw_lc_s1 - 0.5) <= 0.03, sprintf("charge time 0.5: full %.3f s after it began", time - p.dw_lc_s1));
		t0 = QI(qbi::fabs((G->time - E(p)->dw_lc_s1) - 0.5f) <= 0.0299999993f);
		QBUILTIN(qb::sprintf, QSTR(76381, "charge time 0.5: full %.3f s after it began"), G->time - E(p)->dw_lc_s1);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// dw_ct_wait = 0;
		G->dw_ct_wait = 0.0f;
		// dw_ct_step = 6;
		G->dw_ct_step = 6.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 6)
	if (G->dw_ct_step == 6.0f)
	{
		// if(++dw_ct_wait < 30) { return; }
		G->dw_ct_wait = G->dw_ct_wait + 1.0f;
		if (G->dw_ct_wait < 30.0f)
		{
			return;
		}
		// VR_Test_Check(dmg == 0 && shots == 0 && p.ammo_cells == dw_ct_cells && p.dw_lc1 >= 1,
		t1 = shots == 0.0f;
		t0 = QI((dmg == 0.0f) && t1);
		if (t0)
		{
			t1 = E(p)->ammo_cells == G->dw_ct_cells;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(p)->dw_lc1 >= 1.0f;
		}
		t0 = QI(QF(t0) && t1);
		// sprintf("held charged 30 frames: no shot yet (%g), no cells (%g), still charged (%.2f)", shots, p.ammo_cells, p.dw_lc1));
		QBUILTIN(qb::sprintf, QSTR(76382, "held charged 30 frames: no shot yet (%g), no cells (%g), sti..."), shots, E(p)->ammo_cells, E(p)->dw_lc1);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// dw_lc_test_press = 0;
		G->dw_lc_test_press = 0.0f;
		// dw_ct_wait = 0;
		G->dw_ct_wait = 0.0f;
		// dw_ct_step = 7;
		G->dw_ct_step = 7.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 7)
	if (G->dw_ct_step == 7.0f)
	{
		// if(!shots && ++dw_ct_wait < 20) { return; }
		t0 = QI(!shots);
		if (t0)
		{
			G->dw_ct_wait = G->dw_ct_wait + 1.0f;
			t1 = G->dw_ct_wait < 20.0f;
		}
		if (QF(t0) && t1)
		{
			return;
		}
		// VR_Test_Check(shots == 1 && dw_lc_fires == dw_ct_fires + 1, sprintf("let go charged: the shot (%g, a charge fired %g)",
		t0 = QI(shots == 1.0f);
		if (t0)
		{
			t1 = G->dw_lc_fires == (G->dw_ct_fires + 1.0f);
		}
		t0 = QI(QF(t0) && t1);
		// shots, dw_lc_fires - dw_ct_fires));
		QBUILTIN(qb::sprintf, QSTR(76383, "let go charged: the shot (%g, a charge fired %g)"), shots, G->dw_lc_fires - G->dw_ct_fires);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// VR_Test_Check(dmg >= 150 && dmg <= 188 && p.ammo_cells == dw_ct_cells - 6,
		t1 = dmg <= 188.0f;
		t0 = QI((dmg >= 150.0f) && t1);
		if (t0)
		{
			t1 = E(p)->ammo_cells == (G->dw_ct_cells - 6.0f);
		}
		t0 = QI(QF(t0) && t1);
		// sprintf("let go charged: 150 to the grunt (%g), 6 cells (%g of %g)", dmg, p.ammo_cells, dw_ct_cells));
		QBUILTIN(qb::sprintf, QSTR(76384, "let go charged: 150 to the grunt (%g), 6 cells (%g of %g)"), dmg, E(p)->ammo_cells, G->dw_ct_cells);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// dw_ct_step = 8;
		G->dw_ct_step = 8.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 8) // (its refire over)
	if (G->dw_ct_step == 8.0f)
	{
		// if(time < p.attack_finished) { return; }
		if (G->time < E(p)->attack_finished)
		{
			return;
		}
		// p.ammo_cells = 4;
		Ent (p).set (&qfields::ammo_cells, 4.0f);
		// dw_ct_starts = dw_lc_starts;
		G->dw_ct_starts = G->dw_lc_starts;
		// dw_ct_shots = dw_variant_shots;
		G->dw_ct_shots = G->dw_variant_shots;
		// dw_lc_test_press = 1;
		G->dw_lc_test_press = 1.0f;
		// dw_ct_wait = 0;
		G->dw_ct_wait = 0.0f;
		// dw_ct_step = 9;
		G->dw_ct_step = 9.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 9)
	if (G->dw_ct_step == 9.0f)
	{
		// if(++dw_ct_wait < 40) { return; }
		G->dw_ct_wait = G->dw_ct_wait + 1.0f;
		if (G->dw_ct_wait < 40.0f)
		{
			return;
		}
		// VR_Test_Check(dw_lc_starts == dw_ct_starts && p.dw_lc1 == 0 && shots == 0 && p.ammo_cells == 4,
		t0 = QI(G->dw_lc_starts == G->dw_ct_starts);
		if (t0)
		{
			t1 = E(p)->dw_lc1 == 0.0f;
		}
		t0 = QI(QF(t0) && t1);
		t1 = shots == 0.0f;
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(p)->ammo_cells == 4.0f;
		}
		t0 = QI(QF(t0) && t1);
		// sprintf("4 cells: no charge begun (%g), no shot (%g), the cells kept (%g)", dw_lc_starts - dw_ct_starts, shots,
		// p.ammo_cells));
		QBUILTIN(qb::sprintf, QSTR(76385, "4 cells: no charge begun (%g), no shot (%g), the cells kept ..."), G->dw_lc_starts - G->dw_ct_starts, shots, E(p)->ammo_cells);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// DW_ChargeTest_End(p);
		qc::DW_ChargeTest_End(p);
	}
	// };
}

// dwell/dw_test.qc:1009
void DW_ChargeTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest, 2);
	int t;
	// dw_ct_was = cvar_hget(cvarh_vr_dw_lance_charge);
	G->dw_ct_was = qbi::cvar_hget(G->cvarh_vr_dw_lance_charge);
	// dw_lt_was = cvar("vr_dw_lance_pole");
	G->dw_lt_was = QBUILTINF(qb::cvar, QSTR(51967, "vr_dw_lance_pole"));
	// cvar_set("vr_dw_lance_pole", "1");
	QBUILTIN(qb::cvar_set, QSTR(51967, "vr_dw_lance_pole"), QSTR(54853, "1"));
	// DW_ModelsTest(p, 207);
	qc::DW_ModelsTest(p, 207.0f);
	// dw_ct_step = dw_ct_frames = 0;
	G->dw_ct_frames = 0.0f;
	G->dw_ct_step = 0.0f;
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// dw_ct_a = VR_Test_Spawn(world, 0, p.origin + v_forward * 200 + '0 0 64', p.angles_y + 180);
	G->dw_ct_a = Ent (qc::VR_Test_Spawn(G->world.ofs (), 0.0f, (E(p)->origin + (G->v_forward * 200.0f)) + glm::vec3(0.0f, 0.0f, 64.0f), E(p)->angles.y + 180.0f));
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "dw_chargetest";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76386, "dw_chargetest")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.think = DW_ChargeTest_Think;
	Ent (t).set (&qfields::think, G->DW_ChargeTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:1045
glm::vec3 DW_PushTest_At (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_At, 2);
	glm::vec3 ternary, v0;
	bool t0;
	// return isragdoll(t) ? ragdollpoint(t, 0, '0 0 0', 1) : (t.absmin + t.absmax) * 0.5;
	t0 = QBUILTINF(qb::isragdoll, t) != 0.0f;
	if (t0)
	{
		v0 = QBUILTINV(qb::ragdollpoint, t, 0.0f, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
		ternary = v0;
		return ternary;
	}
	ternary = (E(t)->absmin + E(t)->absmax) * 0.5f;
	return ternary;
}

// dwell/dw_test.qc:1050
int DW_PushTest_Name (float xTrial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_Name, 2);
	// if(xTrial == 0) { return "the Lance's beam"; }
	if (xTrial == 0.0f)
	{
		return QSTR(76387, "the Lance's beam");
	}
	// if(xTrial == 1) { return "a shotgun blast"; }
	if (xTrial == 1.0f)
	{
		return QSTR(57719, "a shotgun blast");
	}
	// if(xTrial == 2) { return "a super shotgun blast"; }
	if (xTrial == 2.0f)
	{
		return QSTR(57720, "a super shotgun blast");
	}
	// if(xTrial == 3) { return "the lightning gun held 1 s"; }
	if (xTrial == 3.0f)
	{
		return QSTR(76388, "the lightning gun held 1 s");
	}
	// return "the Lance's beam on the ragdoll";
	return QSTR(76389, "the Lance's beam on the ragdoll");
}

// dwell/dw_test.qc:1060
void DW_PushTest_Fire (int p, int t, float xTrial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_Fire, 3);
	float kind, ternary, n, ternary_77509, ternary_77510, i;
	int os;
	glm::vec3 at, dir;
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// vector at = DW_PushTest_At(t);
	at = qc::DW_PushTest_At(t);
	// dw_lance_aim_src = at - v_forward * 64 + '0 0 24';
	G->dw_lance_aim_src = (at - (G->v_forward * 64.0f)) + glm::vec3(0.0f, 0.0f, 24.0f);
	// dw_lance_aim_dir = at - dw_lance_aim_src;
	G->dw_lance_aim_dir = at - G->dw_lance_aim_src;
	// if(xTrial == 0 || xTrial == 4)
	if ((xTrial == 0.0f) || (xTrial == 4.0f))
	{
		// dw_lance_aim_test = 1;
		G->dw_lance_aim_test = 1.0f;
		// entity os = self;
		os = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// dw_fire_lance(cVR_MainHand);
		qc::dw_fire_lance(G->TRUE_);
		// self = os;
		G->self = Ent (os);
		// dw_lance_aim_test = 0;
		G->dw_lance_aim_test = 0.0f;
		// return;
		return;
	}
	// float kind = xTrial == 3 ? QVR_SHOTPUSH_LIGHTNING : QVR_SHOTPUSH_PELLET;
	if (xTrial == 3.0f)
	{
		ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	kind = ternary;
	// float n = xTrial == 1 ? 6 : (xTrial == 2 ? 14 : 1);
	if (xTrial == 1.0f)
	{
		ternary_77509 = 6.0f;
	}
	else
	{
		if (xTrial == 2.0f)
		{
			ternary_77510 = 14.0f;
		}
		else
		{
			ternary_77510 = 1.0f;
		}
		ternary_77509 = ternary_77510;
	}
	n = ternary_77509;
	// vector dir = normalize(dw_lance_aim_dir);
	dir = qbi::normalize(G->dw_lance_aim_dir);
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < n)) break;
		// traceline(dw_lance_aim_src, at + dir * 64, MOVE_HITGIBS, p);
		QBUILTIN(qb::traceline, G->dw_lance_aim_src, at + (dir * 64.0f), G->QVR_VRBITS0_MAINHAND_RELOADING_, p);
		// VR_ShotPush(trace_ent, dw_lance_aim_src, trace_endpos, dir, kind, 1);
		qc::VR_ShotPush(G->trace_ent.ofs (), G->dw_lance_aim_src, G->trace_endpos, dir, kind, 1.0f);
		// }
		i = i + 1.0f;
	}
	// };
}

// dwell/dw_test.qc:1087
void DW_PushTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_Think, 6);
	float d, t2;
	int p, t, ternary, ternary_77502, ternary_77507, t0;
	glm::vec3 now;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// dw_pt_frames++;
	G->dw_pt_frames = G->dw_pt_frames + 1.0f;
	// if(dw_pt_frames > 900)
	if (G->dw_pt_frames > 900.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out (trial %g, step %g)", dw_pt_trial, dw_pt_step));
		QBUILTIN(qb::sprintf, QSTR(76390, "timed out (trial %g, step %g)"), G->dw_pt_trial, G->dw_pt_step);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// entity t = dw_pt_trial < 4 ? dw_pt_crate : dw_pt_body;
	if (G->dw_pt_trial < 4.0f)
	{
		ternary = G->dw_pt_crate.ofs ();
	}
	else
	{
		ternary = G->dw_pt_body.ofs ();
	}
	t = ternary;
	// if(dw_pt_step == 0) // a crate on the spot (the ragdoll's trial: the body killed at the start, settled since)
	if (G->dw_pt_step == 0.0f)
	{
		// if(dw_pt_trial == 0 && dw_pt_frames == 3)
		if ((G->dw_pt_trial == 0.0f) && (G->dw_pt_frames == 3.0f))
		{
			// T_Damage(dw_pt_body, p, p, dw_pt_body.health + 10); // (a kill short of a gib: a ragdoll)
			qc::T_Damage(G->dw_pt_body.ofs (), p, p, E(G->dw_pt_body)->health + 10.0f);
		}
		// if(dw_pt_trial < 4 && !dw_pt_crate)
		if ((G->dw_pt_trial < 4.0f) && QCPP_ENOT(G->dw_pt_crate))
		{
			// makevectors('0 1 0' * p.angles_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
			// dw_pt_crate = VR_Crate_TestSpawn(p.origin + v_forward * 120 + '0 0 -8', 1, 0, FALSE);
			G->dw_pt_crate = Ent (qc::VR_Crate_TestSpawn((E(p)->origin + (G->v_forward * 120.0f)) + glm::vec3(0.0f, 0.0f, -8.0f), 1.0f, 0.0f, G->cVR_OffHand));
			// dw_pt_frames = 0;
			G->dw_pt_frames = 0.0f;
			// return;
			return;
		}
		// if(dw_pt_frames < 40) { return; }
		if (G->dw_pt_frames < 40.0f)
		{
			return;
		}
		// if(dw_pt_trial == 4)
		if (G->dw_pt_trial == 4.0f)
		{
			// VR_Test_Check(isragdoll(dw_pt_body), sprintf("the grunt killed is a ragdoll (%g)", isragdoll(dw_pt_body)));
			QBUILTIN(qb::isragdoll, G->dw_pt_body);
			t0 = QI(F(OFS_RETURN));
			QBUILTIN(qb::isragdoll, G->dw_pt_body);
			QBUILTIN(qb::sprintf, QSTR(76391, "the grunt killed is a ragdoll (%g)"), F(OFS_RETURN));
			qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		}
		// t = dw_pt_trial < 4 ? dw_pt_crate : dw_pt_body;
		if (G->dw_pt_trial < 4.0f)
		{
			ternary_77502 = G->dw_pt_crate.ofs ();
		}
		else
		{
			ternary_77502 = G->dw_pt_body.ofs ();
		}
		t = ternary_77502;
		// if(dw_pt_trial < 4)
		if (G->dw_pt_trial < 4.0f)
		{
			// t.takedamage = DAMAGE_NO;
			Ent (t).set (&qfields::takedamage, 0.0f);
			// else
			// dw_pt_overkill = cvar("vr_corpse_gib_overkill");
		}
		else
		{
			G->dw_pt_overkill = QBUILTINF(qb::cvar, QSTR(51750, "vr_corpse_gib_overkill"));
			// dw_pt_hitmin = cvar("vr_corpse_gib_hit_min");
			G->dw_pt_hitmin = QBUILTINF(qb::cvar, QSTR(51749, "vr_corpse_gib_hit_min"));
			// dw_pt_restore = 1;
			G->dw_pt_restore = 1.0f;
			// cvar_set("vr_corpse_gib_overkill", "100000");
			QBUILTIN(qb::cvar_set, QSTR(51750, "vr_corpse_gib_overkill"), QSTR(72725, "100000"));
			// cvar_set("vr_corpse_gib_hit_min", "100000");
			QBUILTIN(qb::cvar_set, QSTR(51749, "vr_corpse_gib_hit_min"), QSTR(72725, "100000"));
			// dw_pt_was = DW_PushTest_At(t);
		}
		G->dw_pt_was = qc::DW_PushTest_At(t);
		// dw_pt_low = dw_pt_was_z;
		G->dw_pt_low = G->dw_pt_was.z;
		// DW_PushTest_Fire(p, t, dw_pt_trial);
		qc::DW_PushTest_Fire(p, t, G->dw_pt_trial);
		// if(dw_pt_restore)
		if (G->dw_pt_restore != 0.0f)
		{
			// cvar_set("vr_corpse_gib_overkill", ftos(dw_pt_overkill));
			QBUILTIN(qb::ftos, G->dw_pt_overkill);
			QBUILTIN(qb::cvar_set, QSTR(51750, "vr_corpse_gib_overkill"), F(OFS_RETURN));
			// cvar_set("vr_corpse_gib_hit_min", ftos(dw_pt_hitmin));
			QBUILTIN(qb::ftos, G->dw_pt_hitmin);
			QBUILTIN(qb::cvar_set, QSTR(51749, "vr_corpse_gib_hit_min"), F(OFS_RETURN));
			// dw_pt_restore = 0;
			G->dw_pt_restore = 0.0f;
		}
		// dw_pt_shots = 1;
		G->dw_pt_shots = 1.0f;
		// dw_pt_frames = 0;
		G->dw_pt_frames = 0.0f;
		// dw_pt_step = 1;
		G->dw_pt_step = 1.0f;
		// return;
		return;
	}
	// vector now = DW_PushTest_At(t);
	now = qc::DW_PushTest_At(t);
	// dw_pt_low = min(dw_pt_low, now_z);
	G->dw_pt_low = qbi::min_(G->dw_pt_low, now.z);
	// if(dw_pt_trial == 3 && dw_pt_shots < 10)
	if ((G->dw_pt_trial == 3.0f) && (G->dw_pt_shots < 10.0f))
	{
		// if(dw_pt_frames >= 7)
		if (G->dw_pt_frames >= 7.0f)
		{
			// DW_PushTest_Fire(p, t, dw_pt_trial);
			qc::DW_PushTest_Fire(p, t, G->dw_pt_trial);
			// dw_pt_shots++;
			G->dw_pt_shots = G->dw_pt_shots + 1.0f;
			// dw_pt_frames = 0;
			G->dw_pt_frames = 0.0f;
		}
		// return;
		return;
	}
	// if(dw_pt_frames < 90) { return; }
	if (G->dw_pt_frames < 90.0f)
	{
		return;
	}
	// float d = vlen(now - dw_pt_was);
	d = qbi::vlen(now - G->dw_pt_was);
	// dw_pt_moved[dw_pt_trial] = d;
	qc::ArraySet_dw_pt_moved(G->dw_pt_trial, d);
	// DW_PushTest_Name(dw_pt_trial), dw_pt_trial < 4 ? "the crate" : "the ragdoll's root", d, dw_pt_was, now,
	I(OFS_RETURN) = qc::DW_PushTest_Name(G->dw_pt_trial);
	t2 = F(OFS_RETURN);
	if (G->dw_pt_trial < 4.0f)
	{
		ternary_77507 = QSTR(76394, "the crate");
	}
	else
	{
		ternary_77507 = QSTR(76395, "the ragdoll's root");
		// dw_pt_was_z - dw_pt_low));
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(76393, "dwpush: %s moved %s %.1f units (from %v to %v, %.1f lowest u..."), t2, ternary_77507, d, G->dw_pt_was, now, G->dw_pt_was.z - G->dw_pt_low));
	// if(dw_pt_trial == 0)
	if (G->dw_pt_trial == 0.0f)
	{
		// VR_Test_Check(d < 64, sprintf("the beam shoved the crate, not flung it: %.1f units", d));
		t0 = QI(d < 64.0f);
		QBUILTIN(qb::sprintf, QSTR(76396, "the beam shoved the crate, not flung it: %.1f units"), d);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// VR_Test_Check(dw_pt_was_z - dw_pt_low < 2, sprintf("the crate stayed on the floor (%.1f under)", dw_pt_was_z - dw_pt_low));
		t0 = QI((G->dw_pt_was.z - G->dw_pt_low) < 2.0f);
		QBUILTIN(qb::sprintf, QSTR(76397, "the crate stayed on the floor (%.1f under)"), G->dw_pt_was.z - G->dw_pt_low);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	}
	// if(dw_pt_trial < 4)
	if (G->dw_pt_trial < 4.0f)
	{
		// remove(dw_pt_crate);
		QBUILTIN(qb::remove, G->dw_pt_crate);
		// dw_pt_crate = world;
		G->dw_pt_crate = G->world;
		// dw_pt_trial++;
		G->dw_pt_trial = G->dw_pt_trial + 1.0f;
		// dw_pt_step = 0;
		G->dw_pt_step = 0.0f;
		// dw_pt_frames = 0;
		G->dw_pt_frames = 0.0f;
		// return;
		return;
	}
	// VR_Test_Check(dw_pt_moved[0] > dw_pt_moved[2], sprintf("the Lance's beam shoves a crate further than a super shotgun blast (%.1f; shotgun %.1f, super shotgun %.
	t0 = QI(G->dw_pt_moved[0] > G->dw_pt_moved[2]);
	// dw_pt_moved[0], dw_pt_moved[1], dw_pt_moved[2], dw_pt_moved[3]));
	QBUILTIN(qb::sprintf, QSTR(76398, "the Lance's beam shoves a crate further than a super shotgun..."), G->dw_pt_moved[0], G->dw_pt_moved[1], G->dw_pt_moved[2], G->dw_pt_moved[3]);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_Test_Check(d > 0.5 && d < 96, sprintf("the ragdoll moved by the beam: %.1f units", d));
	t0 = QI((d > 0.5f) && (d < 96.0f));
	QBUILTIN(qb::sprintf, QSTR(76399, "the ragdoll moved by the beam: %.1f units"), d);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_Test_Check(dw_pt_was_z - dw_pt_low < 8, sprintf("the ragdoll stayed on the floor (its root %.1f under where it lay)", dw_pt_was_z - dw_pt_low));
	t0 = QI((G->dw_pt_was.z - G->dw_pt_low) < 8.0f);
	QBUILTIN(qb::sprintf, QSTR(76400, "the ragdoll stayed on the floor (its root %.1f under where i..."), G->dw_pt_was.z - G->dw_pt_low);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_Test_Check(isragdoll(dw_pt_body), "still a ragdoll after the beam (not gibbed)");
	qc::VR_Test_Check(QBUILTINF(qb::isragdoll, G->dw_pt_body), QSTR(76401, "still a ragdoll after the beam (not gibbed)"));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// dwell/dw_test.qc:1188
void DW_PushTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest, 3);
	int t;
	// VR_Test_BeginFlags("dwpush", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76402, "dwpush"), G->TRUE_);
	// DW_ModelsTest(p, 207);
	qc::DW_ModelsTest(p, 207.0f);
	// dw_pt_step = dw_pt_frames = dw_pt_trial = dw_pt_shots = 0;
	G->dw_pt_shots = 0.0f;
	G->dw_pt_trial = 0.0f;
	G->dw_pt_frames = 0.0f;
	G->dw_pt_step = 0.0f;
	// dw_pt_crate = world;
	G->dw_pt_crate = G->world;
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// dw_pt_body = VR_Test_Spawn(world, 0, p.origin + v_forward * 200 + '0 0 8', p.angles_y + 180);
	G->dw_pt_body = Ent (qc::VR_Test_Spawn(G->world.ofs (), 0.0f, (E(p)->origin + (G->v_forward * 200.0f)) + glm::vec3(0.0f, 0.0f, 8.0f), E(p)->angles.y + 180.0f));
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "dw_pushtest";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76403, "dw_pushtest")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.think = DW_PushTest_Think;
	Ent (t).set (&qfields::think, G->DW_PushTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:1211
void DW_RotaryTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RotaryTest_Think, 6);
	float t1 = F(88003); // (read before written on a path: the VM's slot)
	float h, tube, handful, loads, most, i, was, t0;
	int p, os, r;
	glm::vec3 v0;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// float h = cVR_OffHand;
	h = 0.0f;
	// dw_rt_frames = dw_rt_frames + 1;
	G->dw_rt_frames = G->dw_rt_frames + 1.0f;
	// if(dw_rt_frames < 72 && p.offloadportpos == '0 0 0' && dw_rt_was >= 0)
	t0 = G->dw_rt_frames < 72.0f;
	if (QI(t0))
	{
		t1 = qveq(E(p)->offloadportpos, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	t0 = t0 && t1;
	if (t0 && (G->dw_rt_was >= 0.0f))
	{
		// self.nextthink = time; // (the engine's load point comes with a move: a frame or two)
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// if(dw_rt_was >= 0)
	if (G->dw_rt_was >= 0.0f)
	{
		// VR_Test_BeginFlags("dwrotary", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(76404, "dwrotary"), G->TRUE_);
		// VR_Test_Check(DW_Data(), "Dwell's data found (its folder)");
		qc::VR_Test_Check(qc::DW_Data(), QSTR(76311, "Dwell's data found (its folder)"));
		// VR_Test_Check(p.weaponmodel2 == "progs/dw_rotary.mdl#vr", sprintf("the Rotary drawn as a gauntlet (%s)", p.weaponmodel2));
		t0 = QCPP_SEQ(E(p)->weaponmodel2, QSTR(76178, "progs/dw_rotary.mdl#vr"));
		QBUILTIN(qb::sprintf, QSTR(76405, "the Rotary drawn as a gauntlet (%s)"), E(p)->weaponmodel2.bits ());
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(p.offloadportpos != '0 0 0', sprintf("its shell port found (load point %v after %g frames)",
		t0 = qvne(E(p)->offloadportpos, glm::vec3(0.0f, 0.0f, 0.0f));
		// p.offloadportpos, dw_rt_frames));
		QBUILTIN(qb::sprintf, QSTR(76406, "its shell port found (load point %v after %g frames)"), E(p)->offloadportpos, G->dw_rt_frames);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// self = p;
		G->self = Ent (p);
		// VR_Test_Check(VR_Reload_ManualInHand(p, h) && !VR_Reload_SsgBreaks(p, h), "it loads by hand (never broken open)");
		t0 = qc::VR_Reload_ManualInHand(p, h);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !qc::VR_Reload_SsgBreaks(p, h);
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(71048, "it loads by hand (never broken open)"));
		// float tube = VR_ClipSizeIn(p, h);
		tube = qc::VR_ClipSizeIn(p, h);
		// VR_Test_Check(tube == rint(cvar_hget(cvarh_vr_ad_widowmaker_tube)), sprintf("its tube the Widowmaker's (%g)", tube));
		t0 = tube == qbi::rint(qbi::cvar_hget(G->cvarh_vr_ad_widowmaker_tube));
		QBUILTIN(qb::sprintf, QSTR(76407, "its tube the Widowmaker's (%g)"), tube);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float handful = rint(cvar_hget(cvarh_vr_ad_widowmaker_handful));
		handful = qbi::rint(qbi::cvar_hget(G->cvarh_vr_ad_widowmaker_handful));
		// float loads = 0, most = 0;
		loads = 0.0f;
		most = 0.0f;
		// for(float i = 0; i < 12 && VRGetEntWeaponClip(p, h) < tube; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			t0 = i < 12.0f;
			if (QI(t0))
			{
				t1 = qc::VRGetEntWeaponClip(p, h) < tube;
			}
			if (!(t0 && t1)) break;
			// VR_Reload_PlayerFrame();
			qc::VR_Reload_PlayerFrame();
			// VR_Reload_Take(cVR_MainHand);
			qc::VR_Reload_Take(G->TRUE_);
			// entity r = VR_Carry_Held(p, cVR_MainHand);
			r = qc::VR_Carry_Held(p, G->TRUE_);
			// if(r == world) { break; }
			if (r == G->world.ofs ())
			{
				break;
			}
			// setorigin(r, r.origin + p.offloadportpos - VR_Reload_RoundRef(r));
			v0 = E(r)->origin + E(p)->offloadportpos;
			v0 = v0 - qc::VR_Reload_RoundRef(r);
			QBUILTIN(qb::setorigin, r, v0);
			// r.vr_ammo_fresh = FALSE;
			Ent (r).set (&qfields::vr_ammo_fresh, 0.0f);
			// float was = VRGetEntWeaponClip(p, h);
			was = qc::VRGetEntWeaponClip(p, h);
			// VR_Reload_HeldFrame(cVR_MainHand, r);
			qc::VR_Reload_HeldFrame(G->TRUE_, r);
			// if(VRGetEntWeaponClip(p, h) > was)
			t0 = qc::VRGetEntWeaponClip(p, h) > was;
			if (QI(t0))
			{
				// loads = loads + 1;
				loads = loads + 1.0f;
				// most = max(most, VRGetEntWeaponClip(p, h) - was);
				t0 = qc::VRGetEntWeaponClip(p, h) - was;
				most = qbi::max_(most, t0);
			}
			// }
			i = i + 1.0f;
		}
		// VR_Test_Check(most == handful, sprintf("a pouch handful at its port goes in at once (%g, a handful %g)", most, handful));
		t0 = most == handful;
		QBUILTIN(qb::sprintf, QSTR(76408, "a pouch handful at its port goes in at once (%g, a handful %..."), most, handful);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VRGetEntWeaponClip(p, h) == tube && loads == ceil(tube / handful),
		t0 = qc::VRGetEntWeaponClip(p, h) == tube && loads == qbi::ceil(tube / handful);
		// sprintf("its tube fills at the port (%g of %g after %g inserts)", VRGetEntWeaponClip(p, h), tube, loads));
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, h);
		QBUILTIN(qb::sprintf, QSTR(76409, "its tube fills at the port (%g of %g after %g inserts)"), F(OFS_RETURN), tube, loads);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// self = os;
		G->self = Ent (os);
		// cvar_set("vr_dw_rotary_gauntlet", "0");
		QBUILTIN(qb::cvar_set, QSTR(51970, "vr_dw_rotary_gauntlet"), QSTR(53525, "0"));
		// p.weaponmodel2 = WeaponIdToModel(WID_SUPER_SHOTGUN, 0); // (as a hand's draw sets it: swapped by AD_SyncWeaponModels)
		I(OFS_RETURN) = qc::WeaponIdToModel(5.0f, 0.0f);
		Ent (p).set (&qfields::weaponmodel2, game::Str (I(OFS_RETURN)));
		// dw_rt_was = -1 - dw_rt_was;
		G->dw_rt_was = -1.0f - G->dw_rt_was;
		// dw_rt_frames = 0;
		G->dw_rt_frames = 0.0f;
		// self.nextthink = time;
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// if(dw_rt_frames < 3)
	if (G->dw_rt_frames < 3.0f)
	{
		// self.nextthink = time;
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// VR_Test_Check(p.weaponmodel2 == "progs/dw_shot3.mdl#vr", sprintf("vr_dw_rotary_gauntlet 0: the super shotgun's grip (%s)",
	t0 = QCPP_SEQ(E(p)->weaponmodel2, QSTR(76179, "progs/dw_shot3.mdl#vr"));
	// p.weaponmodel2));
	QBUILTIN(qb::sprintf, QSTR(76410, "vr_dw_rotary_gauntlet 0: the super shotgun's grip (%s)"), E(p)->weaponmodel2.bits ());
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// cvar_set("vr_dw_rotary_gauntlet", ftos(-1 - dw_rt_was));
	QBUILTIN(qb::ftos, -1.0f - G->dw_rt_was);
	QBUILTIN(qb::cvar_set, QSTR(51970, "vr_dw_rotary_gauntlet"), F(OFS_RETURN));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// dwell/dw_test.qc:1274
void DW_RotaryTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RotaryTest, 2);
	int os, t;
	// dw_rt_was = cvar("vr_dw_rotary_gauntlet");
	G->dw_rt_was = QBUILTINF(qb::cvar, QSTR(51970, "vr_dw_rotary_gauntlet"));
	// cvar_set("vr_dw_rotary_gauntlet", "1");
	QBUILTIN(qb::cvar_set, QSTR(51970, "vr_dw_rotary_gauntlet"), QSTR(54853, "1"));
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon(p, 5.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 5.0f, 0.0f, 0.0f);
	// p.weaponinst2.wi_dwvar = DW_VAR_ROTARY;
	Ent (E(p)->weaponinst2).set (&qfields::wi_dwvar, G->TRUE_);
	// p.weaponmodel2 = WeaponIdToModel(WID_SUPER_SHOTGUN, 0); // (as a hand's draw sets it: swapped by AD_SyncWeaponModels)
	I(OFS_RETURN) = qc::WeaponIdToModel(5.0f, 0.0f);
	Ent (p).set (&qfields::weaponmodel2, game::Str (I(OFS_RETURN)));
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// p.ammo_shells = 100;
	Ent (p).set (&qfields::ammo_shells, 100.0f);
	// VR_Scene_HoldGiven(p, cVR_OffHand); // (held, the mock's grip unpressed)
	qc::VR_Scene_HoldGiven(p, G->cVR_OffHand);
	// self = os;
	G->self = Ent (os);
	// bprint("dwrotary: the Rotary in the off hand, its tube empty\n");
	QBUILTIN(qb::bprint, QSTR(76411, "dwrotary: the Rotary in the off hand, its tube empty\n"));
	// dw_rt_frames = 0;
	G->dw_rt_frames = 0.0f;
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "dw_rotarytest";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76412, "dw_rotarytest")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.think = DW_RotaryTest_Think;
	Ent (t).set (&qfields::think, G->DW_RotaryTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:1297
void DW_WeaponsTest (int p, float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest, 4);
	float t0, t1;
	int t;
	// if(xRequest >= 205 && xRequest <= 207)
	t1 = xRequest <= 207.0f;
	if ((xRequest >= 205.0f) && t1)
	{
		// DW_ModelsTest(p, xRequest);
		qc::DW_ModelsTest(p, xRequest);
		// return;
		return;
	}
	// if(xRequest == 208)
	if (xRequest == 208.0f)
	{
		// DW_RifleGoneTest(p);
		qc::DW_RifleGoneTest(p);
		// return;
		return;
	}
	// if(xRequest == 204)
	if (xRequest == 204.0f)
	{
		// DW_GruntTest(p);
		qc::DW_GruntTest(p);
		// return;
		return;
	}
	// if(xRequest == 201)
	if (xRequest == 201.0f)
	{
		// DW_WeaponsTest_Give(p);
		qc::DW_WeaponsTest_Give(p);
		// return;
		return;
	}
	// VR_Test_BeginFlags("dwweapons", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76413, "dwweapons"), G->TRUE_);
	// VR_Test_Check(p.weapon == WID_SUPER_SHOTGUN && p.weaponinst.wi_dwvar == DW_VAR_ROTARY,
	t0 = E(p)->weapon == 5.0f && E(E(p)->weaponinst)->wi_dwvar == G->TRUE_;
	// sprintf("the Rotary Shotgun still in the main hand (weapon %g, variant %g)", p.weapon, p.weaponinst.wi_dwvar));
	t1 = E(p)->weaponinst.bits ();
	QBUILTIN(qb::sprintf, QSTR(76414, "the Rotary Shotgun still in the main hand (weapon %g, varian..."), E(p)->weapon, E(QI(t1))->wi_dwvar);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(p.weapon2 == WID_LIGHTNING && p.weaponinst2.wi_dwvar == DW_VAR_LANCE,
	t0 = E(p)->weapon2 == 11.0f && E(E(p)->weaponinst2)->wi_dwvar == G->VR_ATT_DAGGER_;
	// sprintf("the Crystal Lance still in the off hand (weapon %g, variant %g)", p.weapon2, p.weaponinst2.wi_dwvar));
	t1 = E(p)->weaponinst2.bits ();
	QBUILTIN(qb::sprintf, QSTR(76415, "the Crystal Lance still in the off hand (weapon %g, variant ..."), E(p)->weapon2, E(QI(t1))->wi_dwvar);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(p.holsterweapon0 == WID_SHOTGUN && DW_WeaponModel(WID_SHOTGUN, p.holsterweaponinst0) == "" &&
	t0 = E(p)->holsterweapon0 == 4.0f;
	if (QI(t0))
	{
		t1 = QCPP_SEQ(qc::DW_WeaponModel(4.0f, QI(E(p)->holsterweaponinst0.bits ())), QSTR(53425, ""));
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_AG_NameOf(WID_SHOTGUN, 0, p.holsterweaponinst0) == WeaponNameOf(WID_SHOTGUN, 0),
		I(OFS_RETURN) = qc::VR_AG_NameOf(4.0f, 0.0f, QI(E(p)->holsterweaponinst0.bits ()));
		t1 = F(OFS_RETURN);
		t1 = QCPP_SEQ(QI(t1), qc::WeaponNameOf(4.0f, 0.0f));
	}
	t0 = t0 && t1;
	// sprintf("holster 0's shotgun (the retired Rifle's variant: %g) a plain one: %s", p.holsterweaponinst0.wi_dwvar,
	t1 = E(p)->holsterweaponinst0.bits ();
	// VR_AG_NameOf(WID_SHOTGUN, 0, p.holsterweaponinst0)));
	I(OFS_RETURN) = qc::VR_AG_NameOf(4.0f, 0.0f, QI(E(p)->holsterweaponinst0.bits ()));
	QBUILTIN(qb::sprintf, QSTR(76416, "holster 0's shotgun (the retired Rifle's variant: %g) a plai..."), E(QI(t1))->wi_dwvar, F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// if(xRequest == 203)
	if (xRequest == 203.0f)
	{
		// VR_Test_Verdict(); // (kept only: e1m2's start has no room for the shots)
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// p.flags = p.flags | FL_GODMODE | FL_NOTARGET;
	Ent (p).set (&qfields::flags, (float)((int)(float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) | (int)G->VR_HANDGUARD_MAIN_));
	// p.ammo_shells = 100;
	Ent (p).set (&qfields::ammo_shells, 100.0f);
	// p.ammo_cells = 100;
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	// dw_wt_a = dw_wt_b = world;
	G->dw_wt_b = G->world;
	G->dw_wt_a = G->world;
	// DW_WeaponsTest_Targets(p);
	qc::DW_WeaponsTest_Targets(p);
	// dw_wt_frames = 0;
	G->dw_wt_frames = 0.0f;
	// dw_wt_step = 0;
	G->dw_wt_step = 0.0f;
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "dw_weaponstest";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76417, "dw_weaponstest")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.think = DW_WeaponsTest_Think;
	Ent (t).set (&qfields::think, G->DW_WeaponsTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:1351
void DW_RingHitTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RingHitTest, 3);
	float t1 = F(88003); // (read before written on a path: the VM's slot)
	float yaw, best, bestYaw, dist, k, outer, holes, hits, i, j;
	int e, boss, t0;
	glm::vec3 at, ternary, fw, rt, up, eye, ternary_77525, ternary_77528, to, v0;
	// VR_Test_BeginFlags("dwring", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76418, "dwring"), G->TRUE_);
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = "dw_ringtest";
	Ent (e).set (&qfields::classname, game::Str (QSTR(76419, "dw_ringtest")));
	// e.flags = FL_MONSTER;
	Ent (e).set (&qfields::flags, G->FL_MONSTER_);
	// e.movetype = MOVETYPE_NOCLIP;
	Ent (e).set (&qfields::movetype, G->FL_CLIENT_);
	// e.takedamage = DAMAGE_AIM;
	Ent (e).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// setmodel(e, "progs/mon_d2bossb.mdl");
	QBUILTIN(qb::setmodel, e, QSTR(76260, "progs/mon_d2bossb.mdl"));
	// DW_D2_FightBox(e);
	qc::DW_D2_FightBox(e);
	// entity boss = find(world, classname, "monster_d2boss");
	boss = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55783, "monster_d2boss"));
	// vector at = boss ? boss.origin : p.origin + p.view_ofs;
	if (boss)
	{
		ternary = E(boss)->origin;
	}
	else
	{
		ternary = E(p)->origin + E(p)->view_ofs;
	}
	at = ternary;
	// float yaw, best = 0, bestYaw = 0;
	best = 0.0f;
	bestYaw = 0.0f;
	// for(yaw = 0; yaw < 360; yaw += 45)
	yaw = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(yaw < 360.0f)) break;
		// makevectors('0 1 0' * yaw);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * yaw);
		// traceline(at, at - v_forward * 900, TRUE, p); // (no monsters)
		QBUILTIN(qb::traceline, at, at - (G->v_forward * 900.0f), G->TRUE_, p);
		// if(trace_fraction * 900 > best) { best = trace_fraction * 900; bestYaw = yaw; }
		if ((G->trace_fraction * 900.0f) > best)
		{
			best = G->trace_fraction * 900.0f;
			bestYaw = yaw;
		}
		// }
		yaw = yaw + 45.0f;
	}
	// makevectors('0 1 0' * bestYaw);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * bestYaw);
	// vector fw = v_forward, rt = v_right, up = '0 0 1';
	fw = G->v_forward;
	rt = G->v_right;
	up = glm::vec3(0.0f, 0.0f, 1.0f);
	// float dist = min(400, best - 16);
	dist = qbi::min_(400.0f, best - 16.0f);
	// VR_Test_Check(dist >= 200, sprintf("room for the ring: %g units clear at yaw %g", best, bestYaw));
	t0 = QI(dist >= 200.0f);
	QBUILTIN(qb::sprintf, QSTR(76420, "room for the ring: %g units clear at yaw %g"), best, bestYaw);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// vector eye = at - fw * dist;
	eye = at - (fw * dist);
	// setorigin(e, at);
	QBUILTIN(qb::setorigin, e, at);
	// for(k = 0; k < 3; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 3.0f)) break;
		// e.angles = k == 0 ? '0 0 0' : k == 1 ? '0 90 0' : '-60 0 45';
		if (k == 0.0f)
		{
			ternary_77525 = glm::vec3(0.0f, 0.0f, 0.0f);
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77528 = glm::vec3(0.0f, 90.0f, 0.0f);
			}
			else
			{
				ternary_77528 = glm::vec3(-60.0f, 0.0f, 45.0f);
			}
			ternary_77525 = ternary_77528;
		}
		Ent (e).set (&qfields::angles, ternary_77525);
		// float outer = 0, holes = 0, hits = 0, i, j;
		outer = 0.0f;
		holes = 0.0f;
		hits = 0.0f;
		// for(i = -8; i <= 8; i++)
		i = -8.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i <= 8.0f)) break;
			// for(j = -8; j <= 8; j++)
			j = -8.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(j <= 8.0f)) break;
				// vector to = e.origin + rt * (i * 16) + up * (j * 16);
				v0 = E(e)->origin + (rt * (i * 16.0f));
				to = v0 + (up * (j * 16.0f));
				// traceline(eye, eye + (to - eye) * 1.5, MOVE_HITMODEL, p);
				QBUILTIN(qb::traceline, eye, eye + ((to - eye) * 1.5f), G->FL_ONGROUND_, p);
				// if(trace_ent == e)
				if (G->trace_ent.ofs () == e)
				{
					// hits = hits + 1;
					hits = hits + 1.0f;
					// if(fabs(i * 16) > 48 || fabs(j * 16) > 48) outer = outer + 1;
					t0 = QI(qbi::fabs(i * 16.0f) > 48.0f);
					if (!t0)
					{
						t1 = qbi::fabs(j * 16.0f) > 48.0f;
					}
					if (QF(t0) || t1)
					{
						outer = outer + 1.0f;
					}
					// else if((trace_endpos - eye) * fw > dist + 8)
				}
				else
				{
					t1 = dist + 8.0f;
					if (qdot(G->trace_endpos - eye, fw) > t1)
					{
						// holes = holes + 1; // (inside the box's reach, past the ring's plane: between its stones)
						holes = holes + 1.0f;
					}
					// }
				}
				j = j + 1.0f;
			}
			// }
			i = i + 1.0f;
		}
		// VR_Test_Check(outer > 0, sprintf("turned %v: %g of %g hits past the old box", e.angles, outer, hits));
		t0 = QI(outer > 0.0f);
		QBUILTIN(qb::sprintf, QSTR(76424, "turned %v: %g of %g hits past the old box"), E(e)->angles, outer, hits);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// VR_Test_Check(holes > 0, sprintf("turned %v: %g shots flew on through the box between its stones (its model, not "
		t0 = QI(holes > 0.0f);
		// "its box, is hit)", e.angles, holes));
		QBUILTIN(qb::sprintf, QSTR(76425, "turned %v: %g shots flew on through the box between its ston..."), E(e)->angles, holes);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// }
		k = k + 1.0f;
	}
	// remove(e);
	QBUILTIN(qb::remove, e);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// dwell/dw_test.qc:1424
void DW_OwnedCheck (int p, float xHand, float xWid, float xVar, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedCheck, 3);
	float t4, t5;
	int r;
	// entity r = VRGetEntWeaponInst(p, xHand);
	r = qc::VRGetEntWeaponInst(p, xHand);
	// VR_Test_Check(VRGetEntWeapon(p, xHand) == xWid && r != world && r.wi_dwvar == xVar,
	t4 = ((E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand))) == xWid;
	t5 = r != G->world.ofs ();
	t4 = (t4 && t5) && E(r)->wi_dwvar == xVar;
	// sprintf("%s: weapon %g (want %g), its variant %g (want %g)", xWhat, VRGetEntWeapon(p, xHand), xWid, r.wi_dwvar, xVar));
	QBUILTIN(qb::sprintf, QSTR(76426, "%s: weapon %g (want %g), its variant %g (want %g)"), xWhat, (E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand)), xWid, E(r)->wi_dwvar, xVar);
	qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
	// };
}

// dwell/dw_test.qc:1432
void DW_OwnedHolster (int p, float hs, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedHolster, 5);
	int os, ternary;
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// setHolsterWeapon(hs, xWid);
	qc::setHolsterWeapon(hs, xWid);
	// setHolsterWeaponFlags(hs, 0);
	qc::setHolsterWeaponFlags(hs, 0.0f);
	// setHolsterWeaponModel(hs, WeaponIdToModel(xWid, 0));
	I(OFS_RETURN) = qc::WeaponIdToModel(xWid, 0.0f);
	qc::setHolsterWeaponModel(hs, QI(F(OFS_RETURN)));
	// VRSetEntHolsterWeaponInst(p, hs, xWid == WID_FIST ? world : WeaponInst_New(WeaponIdToBaseClipSize(xWid)));
	if (xWid == 0.0f)
	{
		ternary = G->world.ofs ();
	}
	else
	{
		// (weaponident: a new record of his, the last of its kind he had, as every path makes one)
		ternary = qc::WeaponInst_OwnedNew(p, xWid, qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(xWid)));
	}
	qc::VRSetEntHolsterWeaponInst(p, hs, ternary);
	// self = os;
	G->self = Ent (os);
	// };
}

// dwell/dw_test.qc:1444
void DW_OwnedPickup (int p, float xHand, float xWid, float xVar)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedPickup, 1);
	float ternary;
	int pk, t0;
	// entity pk = spawn();
	pk = QBUILTINI(qb::spawn);
	// pk.vr_dw_var = xVar;
	Ent (pk).set (&qfields::vr_dw_var, xVar);
	// pk.netname = DW_VariantName(xVar);
	I(OFS_RETURN) = qc::DW_VariantName(xVar);
	Ent (pk).set (&qfields::netname, game::Str (I(OFS_RETURN)));
	// VR_WeaponUtil_EntAddWeapon(p, xWid);
	qc::VR_WeaponUtil_EntAddWeapon(p, xWid);
	// DW_PickupOwned(pk, p);
	qc::DW_PickupOwned(pk, p);
	// VRGiveEntWeapon(p, xHand, xWid, 0, WeaponIdToBaseClipSize(xWid));
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(xWid);
	qc::VRGiveEntWeapon(p, xHand, xWid, 0.0f, F(OFS_RETURN));
	// DW_VariantGiven(pk, p, xHand);
	qc::DW_VariantGiven(pk, p, xHand);
	// remove(pk);
	QBUILTIN(qb::remove, pk);
	// DW_OwnedCheck(p, xHand, xWid, xVar, sprintf("the %s's pickup", DW_VariantName(xVar)));
	I(OFS_RETURN) = qc::DW_VariantName(xVar);
	QBUILTIN(qb::sprintf, QSTR(76427, "the %s's pickup"), F(OFS_RETURN));
	qc::DW_OwnedCheck(p, xHand, xWid, xVar, QI(F(OFS_RETURN)));
	// VR_Test_Check(p.vr_owned_vars & (xVar == 1 ? 1 : 2), sprintf("the %s owned (bits %g)", DW_VariantName(xVar), p.vr_owned_vars));
	t0 = QI(E(p)->vr_owned_vars);
	if (xVar == 1.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 2.0f;
	}
	t0 = QI((float)((int)QF(t0) & (int)ternary));
	I(OFS_RETURN) = qc::DW_VariantName(xVar);
	QBUILTIN(qb::sprintf, QSTR(76428, "the %s owned (bits %g)"), F(OFS_RETURN), E(p)->vr_owned_vars);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// };
}

// dwell/dw_test.qc:1458
void DW_OwnedTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTest_Think, 4);
	const Ent self = game::self ();
	float t0;
	int p;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// dw_ot_frames++;
	G->dw_ot_frames = G->dw_ot_frames + 1.0f;
	// if(dw_ot_frames < 4)
	if (G->dw_ot_frames < 4.0f)
	{
		// self.nextthink = time + 0.001; // (the next frame)
		self.set (&qfields::nextthink, G->time + 0.00100000005f);
		// return;
		return;
	}
	// VR_Test_Check(wi_owned_late == dw_ot_late0 + 1, sprintf("no path left a record to PlayerPostThink's sync, the one "
	// (weaponident: the guard's count of identity changes with no event, 0; the plain record stays plain)
	t0 = (float)qc::WeaponInst_IdentChanges() == G->dw_ot_late0;
	// "put in bypassing every path made by it: %g late (want 1)", wi_owned_late - dw_ot_late0));
	QBUILTIN(qb::sprintf, QSTR(76429, "no path left a record to PlayerPostThink's sync, the one put..."), (float)qc::WeaponInst_IdentChanges() - G->dw_ot_late0);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// DW_OwnedCheck(p, cVR_OffHand, WID_LIGHTNING, DW_VAR_LANCE, "a plain record put in the off hand, 4 frames on");
	qc::DW_OwnedCheck(p, G->cVR_OffHand, 11.0f, 0.0f, QSTR(76430, "a plain record put in the off hand, 4 frames on"));
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// (weaponident: the Lance his again, the last lightning gun he had, for 232)
	qc::DW_OwnedPickup(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// DW_OwnedHolster(p, VR_FlatHolster_Hotspot(0), WID_SUPER_SHOTGUN); // (for 232: plain, made the Rotary by the sync)
	F(OFS_RETURN) = qc::VR_FlatHolster_Hotspot(0.0f);
	qc::DW_OwnedHolster(p, F(OFS_RETURN), 5.0f);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// dwell/dw_test.qc:1476
void DW_OwnedTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTest, 3);
	float t1 = F(88020); // (read before written on a path: the VM's slot)
	float flat, hs, mode, n, ssg;
	int os, ternary, pk, d, prop, t, t0;
	// VR_Test_BeginFlags("dwowned", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76431, "dwowned"), G->TRUE_);
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// float flat = VR_FlatPlay(p);
	flat = qc::VR_FlatPlay(p);
	// float hs = VR_FlatHolster_Hotspot(0);
	hs = qc::VR_FlatHolster_Hotspot(0.0f);
	// float mode = cvar_hget(cvarh_vr_holster_mode);
	mode = qbi::cvar_hget(G->cvarh_vr_holster_mode);
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE));
	QBUILTIN(qb::ftos, G->cVR_OffHand);
	QBUILTIN(qb::cvar_set, QSTR(52449, "vr_holster_mode"), F(OFS_RETURN));
	// p.vr_owned_vars = 0;
	Ent (p).set (&qfields::vr_owned_vars, 0.0f);
	// VR_WeaponUtil_EntAddWeapon(p, WID_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon(p, 4.0f);
	// p.ammo_shells = 100;
	Ent (p).set (&qfields::ammo_shells, 100.0f);
	// p.ammo_cells = 100;
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// DW_OwnedHolster(p, hs, WID_FIST);
	qc::DW_OwnedHolster(p, hs, 0.0f);
	// DW_OwnedPickup(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE);
	qc::DW_OwnedPickup(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_);
	// DW_OwnedPickup(p, cVR_OffHand, WID_SUPER_SHOTGUN, DW_VAR_ROTARY);
	qc::DW_OwnedPickup(p, G->cVR_OffHand, 5.0f, G->TRUE_);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// self.impulse = 8;
	game::self ().set (&qfields::impulse, 8.0f);
	// if(flat) { ImpulseCommands(); } else { W_ChangeWeapon(); }
	if (flat != 0.0f)
	{
		qc::ImpulseCommands();
	}
	else
	{
		qc::W_ChangeWeapon();
		// self.impulse = 0;
	}
	game::self ().set (&qfields::impulse, 0.0f);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, flat ? "the weapon key (8, flat)" : "the weapon key (8, W_ChangeWeapon)");
	if (flat != 0.0f)
	{
		ternary = QSTR(76432, "the weapon key (8, flat)");
	}
	else
	{
		ternary = QSTR(76433, "the weapon key (8, W_ChangeWeapon)");
	}
	qc::DW_OwnedCheck(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, ternary);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, WeaponIdToBaseClipSize(WID_SHOTGUN));
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(4.0f);
	qc::VRGiveEntWeapon(p, G->TRUE_, 4.0f, 0.0f, F(OFS_RETURN));
	// float n, ssg = FALSE;
	ssg = 0.0f;
	// for(n = 0; n < 12 && p.weapon != WID_LIGHTNING; n++)
	n = 0.0f;
	for (;;)
	{
		frame.loop (2);
		t0 = QI(n < 12.0f);
		if (t0)
		{
			t1 = E(p)->weapon != 11.0f;
		}
		if (!(QF(t0) && t1)) break;
		// CycleWeaponCommand(cVR_MainHand, p.weapon, VRGetEntWeaponPtr(p, cVR_MainHand), p.weaponflags,
		I(OFS_RETURN) = qc::VRGetEntWeaponPtr(p, G->TRUE_);
		// VRGetEntWeaponFlagsPtr(p, cVR_MainHand));
		t0 = QI(F(OFS_RETURN));
		I(OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr(p, G->TRUE_);
		qc::CycleWeaponCommand(G->TRUE_, E(p)->weapon, t0, E(p)->weaponflags, QI(F(OFS_RETURN)));
		// if(p.weapon == WID_SUPER_SHOTGUN && !ssg)
		t1 = !ssg;
		if ((E(p)->weapon == 5.0f) && t1)
		{
			// ssg = TRUE;
			ssg = G->TRUE_;
			// DW_OwnedCheck(p, cVR_MainHand, WID_SUPER_SHOTGUN, DW_VAR_ROTARY, "next weapon: the super shotgun");
			qc::DW_OwnedCheck(p, G->TRUE_, 5.0f, G->TRUE_, QSTR(76434, "next weapon: the super shotgun"));
		}
		// }
		n = n + 1.0f;
	}
	// VR_Test_Check(ssg, "next weapon went through the super shotgun");
	qc::VR_Test_Check(ssg, QSTR(76435, "next weapon went through the super shotgun"));
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "next weapon: the lightning gun");
	qc::DW_OwnedCheck(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, QSTR(76436, "next weapon: the lightning gun"));
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// entity pk = spawn();
	pk = QBUILTINI(qb::spawn);
	// pk.netname = "Thunderbolt";
	Ent (pk).set (&qfields::netname, game::Str (QSTR(54121, "Thunderbolt")));
	// DW_PickupOwned(pk, p);
	qc::DW_PickupOwned(pk, p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_LIGHTNING, 0, WeaponIdToBaseClipSize(WID_LIGHTNING));
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(11.0f);
	qc::VRGiveEntWeapon(p, G->TRUE_, 11.0f, 0.0f, F(OFS_RETURN));
	// DW_VariantGiven(pk, p, cVR_MainHand);
	qc::DW_VariantGiven(pk, p, G->TRUE_);
	// remove(pk);
	QBUILTIN(qb::remove, pk);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "a plain lightning gun's pickup");
	// (weaponident: a plain pickup is a plain gun, never the Lance he had; then the Lance taken again)
	qc::DW_OwnedCheck(p, G->TRUE_, 11.0f, 0.0f, QSTR(76437, "a plain lightning gun's pickup"));
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	qc::DW_OwnedPickup(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// self.impulse = 150 + WID_LIGHTNING;
	game::self ().set (&qfields::impulse, 161.0f);
	// ImpulseCommands();
	qc::ImpulseCommands();
	// self.impulse = 0;
	game::self ().set (&qfields::impulse, 0.0f);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "the cheat impulse 150 + id");
	qc::DW_OwnedCheck(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, QSTR(76438, "the cheat impulse 150 + id"));
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// DW_OwnedHolster(p, hs, WID_LIGHTNING);
	qc::DW_OwnedHolster(p, hs, 11.0f);
	// VRDrawHolsterWeapon(p, cVR_MainHand, hs);
	qc::VRDrawHolsterWeapon(p, G->TRUE_, hs);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "a holster's draw (immersive)");
	qc::DW_OwnedCheck(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, QSTR(76439, "a holster's draw (immersive)"));
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_CYCLEQUICKSLOT));
	QBUILTIN(qb::ftos, G->TRUE_);
	QBUILTIN(qb::cvar_set, QSTR(52449, "vr_holster_mode"), F(OFS_RETURN));
	// DW_OwnedHolster(p, hs, WID_LIGHTNING);
	qc::DW_OwnedHolster(p, hs, 11.0f);
	// VRDrawHolsterWeapon(p, cVR_MainHand, hs);
	qc::VRDrawHolsterWeapon(p, G->TRUE_, hs);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "a holster's draw (quick slot: its copy)");
	qc::DW_OwnedCheck(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, QSTR(76440, "a holster's draw (quick slot: its copy)"));
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE));
	QBUILTIN(qb::ftos, G->cVR_OffHand);
	QBUILTIN(qb::cvar_set, QSTR(52449, "vr_holster_mode"), F(OFS_RETURN));
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// DW_OwnedHolster(p, hs, WID_LIGHTNING);
	qc::DW_OwnedHolster(p, hs, 11.0f);
	// VR_Wheel_Pick(cVR_MainHand, 0);
	qc::VR_Wheel_Pick(G->TRUE_, 0.0f);
	// self = p;
	G->self = Ent (p);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "the weapon wheel's pick");
	qc::DW_OwnedCheck(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, QSTR(76441, "the weapon wheel's pick"));
	// DW_OwnedHolster(p, hs, WID_FIST);
	qc::DW_OwnedHolster(p, hs, 0.0f);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// entity d = spawn();
	d = QBUILTINI(qb::spawn);
	// setorigin(d, p.origin);
	QBUILTIN(qb::setorigin, d, E(p)->origin);
	// entity prop = VR_DeathDropOf(d, WID_LIGHTNING, 0, world, cVR_MainHand);
	prop = qc::VR_DeathDropOf(d, 11.0f, 0.0f, G->world.ofs (), G->TRUE_);
	// remove(d);
	QBUILTIN(qb::remove, d);
	// VR_Test_Check(prop != world && prop.weaponinst.wi_dwvar == 0, "a plain lightning gun prop made (its record plain)");
	t0 = QI(prop != G->world.ofs ());
	if (t0)
	{
		t1 = E(E(prop)->weaponinst)->wi_dwvar == 0.0f;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(76442, "a plain lightning gun prop made (its record plain)"));
	// wpnthrow_handtouch_impl(cVR_MainHand, prop, p, VRGetEntWeaponPtr(p, cVR_MainHand), VRGetEntWeaponFlagsPtr(p, cVR_MainHand));
	I(OFS_RETURN) = qc::VRGetEntWeaponPtr(p, G->TRUE_);
	t0 = QI(F(OFS_RETURN));
	I(OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr(p, G->TRUE_);
	qc::wpnthrow_handtouch_impl(G->TRUE_, prop, p, t0, QI(F(OFS_RETURN)));
	// self = p;
	G->self = Ent (p);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "a plain lightning gun prop taken");
	// (weaponident: a plain prop taken stays plain; the Lance taken again before his own drop)
	qc::DW_OwnedCheck(p, G->TRUE_, 11.0f, 0.0f, QSTR(76443, "a plain lightning gun prop taken"));
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	qc::DW_OwnedPickup(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_);
	G->self = Ent (p);
	// prop = VR_DeathDropOf(p, WID_LIGHTNING, 0, world, cVR_MainHand);
	prop = qc::VR_DeathDropOf(p, 11.0f, 0.0f, G->world.ofs (), G->TRUE_);
	// VR_Test_Check(prop != world && prop.weaponinst.wi_dwvar == DW_VAR_LANCE, sprintf("his own drop of a lightning gun: "
	t0 = QI(prop != G->world.ofs ());
	if (t0)
	{
		t1 = E(E(prop)->weaponinst)->wi_dwvar == G->VR_ATT_DAGGER_;
	}
	t0 = QI(QF(t0) && t1);
	// "its record's variant %g", prop.weaponinst.wi_dwvar));
	QBUILTIN(qb::sprintf, QSTR(76444, "his own drop of a lightning gun: its record's variant %g"), E(E(prop)->weaponinst)->wi_dwvar);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// if(prop) { remove(prop); }
	if (prop)
	{
		QBUILTIN(qb::remove, prop);
	}
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor(G->TRUE_);
	// dw_ot_late0 = wi_owned_late;
	G->dw_ot_late0 = (float)qc::WeaponInst_IdentChanges(); // (weaponident: the guard's count)
	// p.weapon2 = WID_LIGHTNING;
	Ent (p).set (&qfields::weapon2, 11.0f);
	// p.weaponinst2 = WeaponInst_New(WeaponIdToBaseClipSize(WID_LIGHTNING));
	I(OFS_RETURN) = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(11.0f));
	Ent (p).set (&qfields::weaponinst2, Ent (I(OFS_RETURN)));
	// cvar_set("vr_holster_mode", ftos(mode));
	QBUILTIN(qb::ftos, mode);
	QBUILTIN(qb::cvar_set, QSTR(52449, "vr_holster_mode"), F(OFS_RETURN));
	// self = os;
	G->self = Ent (os);
	// dw_ot_frames = 0;
	G->dw_ot_frames = 0.0f;
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.think = DW_OwnedTest_Think;
	Ent (t).set (&qfields::think, G->DW_OwnedTest_Think);
	// t.nextthink = time + 0.001;
	Ent (t).set (&qfields::nextthink, G->time + 0.00100000005f);
	// };
}

// dwell/dw_test.qc:1580
void DW_OwnedTest2 (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTest2, 3);
	float hs, t0;
	int os, r;
	// VR_Test_BeginFlags("dwowned2", VR_TEST_LOUD | VR_TEST_ECHO);
	qc::VR_Test_BeginFlags(QSTR(76445, "dwowned2"), 5.0f);
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VR_Test_Check(p.vr_owned_vars == 3, sprintf("both still owned (bits %g, want 3)", p.vr_owned_vars));
	t0 = E(p)->vr_owned_vars == 3.0f;
	QBUILTIN(qb::sprintf, QSTR(76446, "both still owned (bits %g, want 3)"), E(p)->vr_owned_vars);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// float hs = VR_FlatHolster_Hotspot(0);
	hs = qc::VR_FlatHolster_Hotspot(0.0f);
	// entity r = VRGetEntHolsterWeaponInst(p, hs);
	r = qc::VRGetEntHolsterWeaponInst(p, hs);
	// VR_Test_Check(getHolsterWeapon(hs) == WID_SUPER_SHOTGUN && r.wi_dwvar == DW_VAR_ROTARY,
	t0 = qc::getHolsterWeapon(hs) == 5.0f && E(r)->wi_dwvar == G->TRUE_;
	// sprintf("holster 0's super shotgun the Rotary (weapon %g, variant %g)", getHolsterWeapon(hs), r.wi_dwvar));
	F(OFS_RETURN) = qc::getHolsterWeapon(hs);
	QBUILTIN(qb::sprintf, QSTR(76447, "holster 0's super shotgun the Rotary (weapon %g, variant %g)"), F(OFS_RETURN), E(r)->wi_dwvar);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// self.impulse = 8;
	game::self ().set (&qfields::impulse, 8.0f);
	// if(VR_FlatPlay(p)) { ImpulseCommands(); } else { W_ChangeWeapon(); }
	t0 = qc::VR_FlatPlay(p) != 0.0f;
	if (QI(t0))
	{
		qc::ImpulseCommands();
	}
	else
	{
		qc::W_ChangeWeapon();
		// self.impulse = 0;
	}
	game::self ().set (&qfields::impulse, 0.0f);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "the weapon key's lightning gun");
	qc::DW_OwnedCheck(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, QSTR(76448, "the weapon key's lightning gun"));
	// self = os;
	G->self = Ent (os);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// dwell/dw_test.qc:1600
void DW_OwnedMP_Setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedMP_Setup, 3);
	float n;
	int os, p;
	// VR_Test_BeginFlags("dwowned_mp", VR_TEST_LOUD | VR_TEST_ECHO);
	qc::VR_Test_BeginFlags(QSTR(76449, "dwowned_mp"), 5.0f);
	// entity os = self;
	os = G->self.ofs ();
	// float n = 0;
	n = 0.0f;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// self = p;
		G->self = Ent (p);
		// p.ammo_cells = 100;
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		// DW_OwnedPickup(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE);
		qc::DW_OwnedPickup(p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor(G->TRUE_);
		// n++;
		n = n + 1.0f;
		// }
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// self = os;
	G->self = Ent (os);
	// localcmd(sprintf("echo \"dwowned_mp: ready, %g players own the Crystal Lance\"\n", n));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(76450, "echo \"dwowned_mp: ready, %g players own the Crystal Lance\"\n"), n));
	// };
}

// dwell/dw_test.qc:1619
void DW_OwnedMP_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedMP_Think, 6);
	float t0;
	int os, got, p, q;
	// entity os = self;
	os = G->self.ofs ();
	// entity got = world;
	got = G->world.ofs ();
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// if(p.weapon == WID_LIGHTNING) { got = p; }
		if (E(p)->weapon == 11.0f)
		{
			got = p;
		}
		// }
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// dw_ot_frames++;
	G->dw_ot_frames = G->dw_ot_frames + 1.0f;
	// if(got == world && dw_ot_frames < 720)
	if ((got == G->world.ofs ()) && (G->dw_ot_frames < 720.0f))
	{
		// self.nextthink = time + 0.001;
		game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
		// return;
		return;
	}
	// VR_Test_Check(got != world, "a client's weapon key (8) reached the server (timed out after 720 frames otherwise)");
	qc::VR_Test_Check(float(got != G->world.ofs ()), QSTR(76451, "a client's weapon key (8) reached the server (timed out afte..."));
	// if(got)
	if (got)
	{
		// DW_OwnedCheck(got, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, sprintf("%s's weapon key, from his client", got.netname));
		QBUILTIN(qb::sprintf, QSTR(76452, "%s's weapon key, from his client"), E(got)->netname.bits ());
		qc::DW_OwnedCheck(got, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)));
	}
	// for(entity q = VR_Player(); q; q = VR_NextPlayer(q))
	q = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!q) break;
		// self = q;
		G->self = Ent (q);
		// q.movetype = MOVETYPE_TOSS; // (as a dead player is: his body's copy must not walk, SV_Physics' "bad movetype 3")
		Ent (q).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// q.deadflag = DEAD_DEAD;
		Ent (q).set (&qfields::deadflag, G->VR_ATT_DAGGER_);
		// respawn(); // (coop: the level's parms, his edict kept)
		qc::respawn();
		// self = q;
		G->self = Ent (q);
		// VR_Test_Check(q.vr_owned_vars & 2, sprintf("%s respawned still owns the Lance (bits %g)", q.netname, q.vr_owned_vars));
		t0 = (float)((int)E(q)->vr_owned_vars & (int)2.0f);
		QBUILTIN(qb::sprintf, QSTR(76453, "%s respawned still owns the Lance (bits %g)"), E(q)->netname.bits (), E(q)->vr_owned_vars);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_WeaponUtil_EntAddWeapon(q, WID_LIGHTNING);
		qc::VR_WeaponUtil_EntAddWeapon(q, 11.0f);
		// q.ammo_cells = 100;
		Ent (q).set (&qfields::ammo_cells, 100.0f);
		// VRGiveEntWeapon(q, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon(q, G->TRUE_, 0.0f, 0.0f, 0.0f);
		// self.impulse = 8;
		game::self ().set (&qfields::impulse, 8.0f);
		// W_ChangeWeapon();
		qc::W_ChangeWeapon();
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// DW_OwnedCheck(q, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, sprintf("%s respawned: the weapon key's lightning gun", q.netname));
		QBUILTIN(qb::sprintf, QSTR(76454, "%s respawned: the weapon key's lightning gun"), E(q)->netname.bits ());
		qc::DW_OwnedCheck(q, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)));
		// }
		q = QBUILTINI(qb::find, q, fld::classname, QSTR(53483, "player"));
	}
	// self = os;
	G->self = Ent (os);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// dwell/dw_test.qc:1659
void DW_OwnedTests (int p, float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTests, 2);
	int t;
	// if(xRequest == 231) { DW_OwnedTest(p); }
	if (xRequest == 231.0f)
	{
		qc::DW_OwnedTest(p);
	}
	// if(xRequest == 232) { DW_OwnedTest2(p); }
	if (xRequest == 232.0f)
	{
		qc::DW_OwnedTest2(p);
	}
	// if(xRequest == 233) { DW_OwnedMP_Setup(); }
	if (xRequest == 233.0f)
	{
		qc::DW_OwnedMP_Setup();
	}
	// if(xRequest == 234)
	if (xRequest == 234.0f)
	{
		// dw_ot_frames = 0;
		G->dw_ot_frames = 0.0f;
		// entity t = spawn();
		t = QBUILTINI(qb::spawn);
		// t.think = DW_OwnedMP_Think;
		Ent (t).set (&qfields::think, G->DW_OwnedMP_Think);
		// t.nextthink = time + 0.001;
		Ent (t).set (&qfields::nextthink, G->time + 0.00100000005f);
	}
	// };
}

// dwell/dw_test.qc:1683
void DW_CoexistTake (int p, float xHand, int xSpawn, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistTake, 8);
	float ternary, t0;
	int os, w;
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VRGiveEntWeapon(p, xHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, xHand, 0.0f, 0.0f, 0.0f);
	// self = os;
	G->self = Ent (os);
	// DW_PickupTest_Make(p, "toolgun", xSpawn);
	qc::DW_PickupTest_Make(p, QSTR(76331, "toolgun"), xSpawn);
	// entity w = vr_grab_made;
	w = G->vr_grab_made.ofs ();
	// VR_Test_Check(w != world && w.weapon == WID_LIGHTNING, sprintf("the toolgun's %s laid (weapon %g)", xWhat,
	t0 = w != G->world.ofs () && E(w)->weapon == 11.0f;
	// w != world ? w.weapon : -1));
	if (w != G->world.ofs ())
	{
		ternary = E(w)->weapon;
	}
	else
	{
		ternary = -1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(76455, "the toolgun's %s laid (weapon %g)"), xWhat, ternary);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// if(w == world) { return; }
	if (w == G->world.ofs ())
	{
		return;
	}
	// wpnthrow_handtouch_impl(xHand, w, p, VRGetEntWeaponPtr(p, xHand), VRGetEntWeaponFlagsPtr(p, xHand));
	I(OFS_RETURN) = qc::VRGetEntWeaponPtr(p, xHand);
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr(p, xHand);
	qc::wpnthrow_handtouch_impl(xHand, w, p, QI(t0), QI(F(OFS_RETURN)));
	// self = os;
	G->self = Ent (os);
	// };
}

// dwell/dw_test.qc:1699
void DW_CoexistCheck (int p, float xHand, float xLance, float xModels, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistCheck, 3);
	float ternary = F(77508); // (read before written on a path: the VM's slot)
	float wid, lance, plasma, ternary_77510, ternary_77511, t4, t5;
	int r, ternary_77509, ternary_77512, m, ternary_77514, want, ternary_77516, ternary_77517;
	// entity r = VRGetEntWeaponInst(p, xHand);
	r = qc::VRGetEntWeaponInst(p, xHand);
	// float wid = VRGetEntWeapon(p, xHand);
	t5 = E(p)->weapon2 * (xHand == G->cVR_OffHand);
	wid = (E(p)->weapon * (xHand != G->cVR_OffHand)) + t5;
	// float lance = r != world && r.wi_dwvar == DW_VAR_LANCE && !(r.wi_adup & ad_IT_UPGRADE_LG);
	t4 = r != G->world.ofs ();
	if (QI(t4))
	{
		t5 = E(r)->wi_dwvar == G->VR_ATT_DAGGER_;
	}
	t4 = t4 && t5;
	if (QI(t4))
	{
		t5 = !(float)((int)E(r)->wi_adup & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	lance = t4 && t5;
	// float plasma = r != world && r.wi_dwvar == 0 && (r.wi_adup & ad_IT_UPGRADE_LG);
	t4 = r != G->world.ofs ();
	if (QI(t4))
	{
		t5 = E(r)->wi_dwvar == 0.0f;
	}
	plasma = (t4 && t5) && (float)((int)E(r)->wi_adup & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// VR_Test_Check(wid == WID_LIGHTNING && (xLance ? lance : plasma), sprintf("%s: the %s hand's weapon %g, variant %g, "
	t4 = wid == 11.0f;
	if (QI(t4))
	{
		if (xLance != 0.0f)
		{
			ternary = lance;
		}
		else
		{
			ternary = plasma;
		}
	}
	t4 = t4 && ternary;
	// "upgrade %g (want the %s)", xWhat, xHand == cVR_OffHand ? "off" : "main", wid, r != world ? r.wi_dwvar : -1,
	if (xHand == G->cVR_OffHand)
	{
		ternary_77509 = QSTR(53501, "off");
	}
	else
	{
		ternary_77509 = QSTR(53500, "main");
	}
	if (r != G->world.ofs ())
	{
		ternary_77510 = E(r)->wi_dwvar;
	}
	else
	{
		ternary_77510 = -1.0f;
		// r != world ? r.wi_adup : -1, xLance ? "Crystal Lance" : "Plasma Gun"));
	}
	if (r != G->world.ofs ())
	{
		ternary_77511 = E(r)->wi_adup;
	}
	else
	{
		ternary_77511 = -1.0f;
	}
	if (xLance != 0.0f)
	{
		ternary_77512 = QSTR(59970, "Crystal Lance");
	}
	else
	{
		ternary_77512 = QSTR(68118, "Plasma Gun");
	}
	QBUILTIN(qb::sprintf, QSTR(76456, "%s: the %s hand's weapon %g, variant %g, upgrade %g (want th..."), xWhat, ternary_77509, wid, ternary_77510, ternary_77511, ternary_77512);
	qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
	// if(!xModels) { return; }
	if (!QI(xModels))
	{
		return;
	}
	// string m = xHand == cVR_OffHand ? p.weaponmodel2 : p.weaponmodel;
	if (xHand == G->cVR_OffHand)
	{
		ternary_77514 = E(p)->weaponmodel2.id ();
	}
	else
	{
		ternary_77514 = E(p)->weaponmodel.id ();
	}
	m = ternary_77514;
	// string want = xLance ? DW_VRModelOf(WID_LIGHTNING) : "progs/v_plasma.mdl#vr";
	if (xLance != 0.0f)
	{
		t4 = QF(qc::DW_VRModelOf(11.0f));
		ternary_77516 = QI(t4);
	}
	else
	{
		ternary_77516 = QSTR(70373, "progs/v_plasma.mdl#vr");
	}
	want = ternary_77516;
	// VR_Test_Check(m == want, sprintf("%s: the %s hand drawn with %s (want %s)", xWhat, xHand == cVR_OffHand ? "off" : "main",
	t4 = QCPP_SEQ(m, want);
	if (xHand == G->cVR_OffHand)
	{
		ternary_77517 = QSTR(53501, "off");
	}
	else
	{
		ternary_77517 = QSTR(53500, "main");
		// m, want));
	}
	QBUILTIN(qb::sprintf, QSTR(76457, "%s: the %s hand drawn with %s (want %s)"), xWhat, ternary_77517, m, want);
	qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
	// };
}

// dwell/dw_test.qc:1717
void DW_CoexistRound (int p, float xLanceFirst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistRound, 2);
	float lanceHand, ternary_77504, plasmaHand, ternary_77506, hs, t0;
	int ord, ternary, os, rec;
	// string ord = xLanceFirst ? "A" : "B";
	if (xLanceFirst != 0.0f)
	{
		ternary = QSTR(56272, "A");
	}
	else
	{
		ternary = QSTR(72507, "B");
	}
	ord = ternary;
	// float lanceHand = xLanceFirst ? cVR_MainHand : cVR_OffHand;
	if (xLanceFirst != 0.0f)
	{
		ternary_77504 = G->TRUE_;
	}
	else
	{
		ternary_77504 = G->cVR_OffHand;
	}
	lanceHand = ternary_77504;
	// float plasmaHand = xLanceFirst ? cVR_OffHand : cVR_MainHand;
	if (xLanceFirst != 0.0f)
	{
		ternary_77506 = G->cVR_OffHand;
	}
	else
	{
		ternary_77506 = G->TRUE_;
	}
	plasmaHand = ternary_77506;
	// p.vr_owned_vars = 0;
	Ent (p).set (&qfields::vr_owned_vars, 0.0f);
	// if(xLanceFirst)
	if (xLanceFirst != 0.0f)
	{
		// DW_CoexistTake(p, lanceHand, toolgun_dw_lance, "Crystal Lance");
		qc::DW_CoexistTake(p, lanceHand, G->toolgun_dw_lance.num (), QSTR(59970, "Crystal Lance"));
		// DW_CoexistTake(p, plasmaHand, toolgun_upgrade_lg, "Plasma Gun");
		qc::DW_CoexistTake(p, plasmaHand, G->toolgun_upgrade_lg.num (), QSTR(68118, "Plasma Gun"));
		// else
		// DW_CoexistTake(p, plasmaHand, toolgun_upgrade_lg, "Plasma Gun");
	}
	else
	{
		qc::DW_CoexistTake(p, plasmaHand, G->toolgun_upgrade_lg.num (), QSTR(68118, "Plasma Gun"));
		// DW_CoexistTake(p, lanceHand, toolgun_dw_lance, "Crystal Lance");
		qc::DW_CoexistTake(p, lanceHand, G->toolgun_dw_lance.num (), QSTR(59970, "Crystal Lance"));
		// DW_CoexistCheck(p, lanceHand, TRUE, FALSE, sprintf("%s, both taken", ord));
	}
	QBUILTIN(qb::sprintf, QSTR(76458, "%s, both taken"), ord);
	qc::DW_CoexistCheck(p, lanceHand, G->TRUE_, G->cVR_OffHand, QI(F(OFS_RETURN)));
	// DW_CoexistCheck(p, plasmaHand, FALSE, FALSE, sprintf("%s, both taken", ord));
	QBUILTIN(qb::sprintf, QSTR(76458, "%s, both taken"), ord);
	qc::DW_CoexistCheck(p, plasmaHand, G->cVR_OffHand, G->cVR_OffHand, QI(F(OFS_RETURN)));
	// VR_Test_Check(p.vr_owned_vars & 2, sprintf("%s: the Lance owned (bits %g)", ord, p.vr_owned_vars));
	// (weaponident: no ownership rule; a new lightning gun of his, a weapon key's, is the last one he took: the Plasma Gun
	// in order A, the Lance in B)
	{
		const int fresh = qc::WeaponInst_OwnedNew(p, 11.0f, qc::WeaponInst_New(0.0f));
		const int got = qc::WeaponInst_Ident(11.0f, fresh);
		const int want = xLanceFirst != 0.0f ? 11 * 8 + 1 : 11 * 8 + 2 * 2;
		QBUILTIN(qb::remove, fresh);
		t0 = got == want;
		QBUILTIN(qb::sprintf, PR_SetEngineString("%s: a weapon key's new lightning gun is the last one taken (identity %g, want %g; bits %g)"),
				 ord, (float)got, (float)want, E(p)->vr_owned_vars);
	}
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// float hs = VR_FlatHolster_Hotspot(0);
	hs = qc::VR_FlatHolster_Hotspot(0.0f);
	// entity rec = VRGetEntWeaponInst(p, plasmaHand);
	rec = qc::VRGetEntWeaponInst(p, plasmaHand);
	// setHolsterWeapon(hs, WID_LIGHTNING);
	qc::setHolsterWeapon(hs, 11.0f);
	// setHolsterWeaponFlags(hs, 0);
	qc::setHolsterWeaponFlags(hs, 0.0f);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_LIGHTNING, 0));
	I(OFS_RETURN) = qc::WeaponIdToModel(11.0f, 0.0f);
	qc::setHolsterWeaponModel(hs, QI(F(OFS_RETURN)));
	// VRSetEntHolsterWeaponInst(p, hs, rec);
	qc::VRSetEntHolsterWeaponInst(p, hs, rec);
	// VRSetEntWeaponInst(p, plasmaHand, world);
	qc::VRSetEntWeaponInst(p, plasmaHand, G->world.ofs ());
	// VRGiveEntWeapon(p, plasmaHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, plasmaHand, 0.0f, 0.0f, 0.0f);
	// VRDrawHolsterWeapon(p, plasmaHand, hs);
	qc::VRDrawHolsterWeapon(p, plasmaHand, hs);
	// self = os;
	G->self = Ent (os);
	// DW_CoexistCheck(p, plasmaHand, FALSE, FALSE, sprintf("%s, the Plasma Gun holstered and drawn", ord));
	QBUILTIN(qb::sprintf, QSTR(76460, "%s, the Plasma Gun holstered and drawn"), ord);
	qc::DW_CoexistCheck(p, plasmaHand, G->cVR_OffHand, G->cVR_OffHand, QI(F(OFS_RETURN)));
	// };
}

// dwell/dw_test.qc:1752
void DW_CoexistTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistTest_Think, 4);
	float lanceFirst, ternary_77503, ternary_77504;
	int p, ord, ternary, os;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// dw_cx_frames++;
	G->dw_cx_frames = G->dw_cx_frames + 1.0f;
	// if(dw_cx_frames < 4)
	if (G->dw_cx_frames < 4.0f)
	{
		// self.nextthink = time + 0.001; // (the next frame)
		game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
		// return;
		return;
	}
	// float lanceFirst = dw_cx_phase == 0;
	lanceFirst = G->dw_cx_phase == 0.0f;
	// string ord = lanceFirst ? "A" : "B";
	if (lanceFirst != 0.0f)
	{
		ternary = QSTR(56272, "A");
	}
	else
	{
		ternary = QSTR(72507, "B");
	}
	ord = ternary;
	// DW_CoexistCheck(p, lanceFirst ? cVR_MainHand : cVR_OffHand, TRUE, TRUE, sprintf("%s, 4 frames on", ord));
	if (lanceFirst != 0.0f)
	{
		ternary_77503 = G->TRUE_;
	}
	else
	{
		ternary_77503 = G->cVR_OffHand;
	}
	QBUILTIN(qb::sprintf, QSTR(76461, "%s, 4 frames on"), ord);
	qc::DW_CoexistCheck(p, ternary_77503, G->TRUE_, G->TRUE_, QI(F(OFS_RETURN)));
	// DW_CoexistCheck(p, lanceFirst ? cVR_OffHand : cVR_MainHand, FALSE, TRUE, sprintf("%s, 4 frames on", ord));
	if (lanceFirst != 0.0f)
	{
		ternary_77504 = G->cVR_OffHand;
	}
	else
	{
		ternary_77504 = G->TRUE_;
	}
	QBUILTIN(qb::sprintf, QSTR(76461, "%s, 4 frames on"), ord);
	qc::DW_CoexistCheck(p, ternary_77504, G->cVR_OffHand, G->TRUE_, QI(F(OFS_RETURN)));
	// if(dw_cx_phase == 0)
	if (G->dw_cx_phase == 0.0f)
	{
		// dw_cx_phase = 1;
		G->dw_cx_phase = 1.0f;
		// dw_cx_frames = 0;
		G->dw_cx_frames = 0.0f;
		// DW_CoexistRound(p, FALSE);
		qc::DW_CoexistRound(p, G->cVR_OffHand);
		// self.nextthink = time + 0.001;
		game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
		// return;
		return;
	}
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// self = os;
	G->self = Ent (os);
	// cvar_set("vr_holster_mode", ftos(self.cnt));
	QBUILTIN(qb::ftos, E(G->self)->cnt);
	QBUILTIN(qb::cvar_set, QSTR(52449, "vr_holster_mode"), F(OFS_RETURN));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// dwell/dw_test.qc:1783
void DW_CoexistTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistTest, 3);
	float t1 = F(88024); // (read before written on a path: the VM's slot)
	float t0;
	int t;
	// VR_Test_BeginFlags("dwcoexist", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76462, "dwcoexist"), G->TRUE_);
	// if(!DW_Data() || !VR_Has("progs/v_plasma.mdl"))
	t0 = !qc::DW_Data();
	if (!QI(t0))
	{
		t1 = !qc::VR_Has(QSTR(76463, "progs/v_plasma.mdl"));
	}
	if (t0 || t1)
	{
		// VR_Test_Check(FALSE, sprintf("Dwell's data (%g) and AD's Plasma Gun model (%g) here", DW_Data(),
		F(OFS_RETURN) = qc::DW_Data();
		// VR_Has("progs/v_plasma.mdl")));
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_Has(QSTR(76463, "progs/v_plasma.mdl"));
		QBUILTIN(qb::sprintf, QSTR(76464, "Dwell's data (%g) and AD's Plasma Gun model (%g) here"), t0, F(OFS_RETURN));
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// VR_WeaponUtil_EntAddWeapon(p, WID_LIGHTNING);
	qc::VR_WeaponUtil_EntAddWeapon(p, 11.0f);
	// p.ammo_cells = 100;
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.cnt = cvar_hget(cvarh_vr_holster_mode);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_holster_mode);
	Ent (t).set (&qfields::cnt, F(OFS_RETURN));
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE));
	QBUILTIN(qb::ftos, G->cVR_OffHand);
	QBUILTIN(qb::cvar_set, QSTR(52449, "vr_holster_mode"), F(OFS_RETURN));
	// dw_cx_phase = 0;
	G->dw_cx_phase = 0.0f;
	// dw_cx_frames = 0;
	G->dw_cx_frames = 0.0f;
	// DW_CoexistRound(p, TRUE);
	qc::DW_CoexistRound(p, G->TRUE_);
	// t.think = DW_CoexistTest_Think;
	Ent (t).set (&qfields::think, G->DW_CoexistTest_Think);
	// t.nextthink = time + 0.001;
	Ent (t).set (&qfields::nextthink, G->time + 0.00100000005f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_dw_gt_g ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_dw_gt_g (F(OFS_PARM0));
}
void ArrayGet_dw_gt_t ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_dw_gt_t (F(OFS_PARM0));
}
void ArraySet_dw_gt_g ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_dw_gt_g (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_dw_gt_t ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_dw_gt_t (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_dw_pt_moved ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_dw_pt_moved (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void DW_Test_Edicts ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DW_Test_Edicts ();
}
void DW_HellSweep_Place ()
{
	float *const qg = qcvm->globals;
	qc::DW_HellSweep_Place (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void DW_HellSweep_Think ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DW_HellSweep_Think ();
}
void DW_BossTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_BossTest_Think ();
	QCPP_DONEG();
}
void DW_BossTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_BossTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_WeaponsTest_Give ()
{
	float *const qg = qcvm->globals;
	qc::DW_WeaponsTest_Give (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_WeaponsTest_Hold ()
{
	float *const qg = qcvm->globals;
	qc::DW_WeaponsTest_Hold (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void DW_WeaponsTest_Place ()
{
	float *const qg = qcvm->globals;
	qc::DW_WeaponsTest_Place (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void DW_WeaponsTest_Shoot ()
{
	float *const qg = qcvm->globals;
	qc::DW_WeaponsTest_Shoot (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void DW_WeaponsTest_SwapHolster ()
{
	float *const qg = qcvm->globals;
	qc::DW_WeaponsTest_SwapHolster (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_WeaponsTest_Targets ()
{
	float *const qg = qcvm->globals;
	qc::DW_WeaponsTest_Targets (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_WeaponsTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_WeaponsTest_Think ();
	QCPP_DONEG();
}
void DW_GruntTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_GruntTest_Think ();
	QCPP_DONEG();
}
void DW_GruntTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_GruntTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_ModelsTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_ModelsTest_Think ();
	QCPP_DONEG();
}
void DW_ModelsTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_ModelsTest (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void DW_RifleGoneTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_RifleGoneTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_PickupTest_Make ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::DW_PickupTest_Make (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
}
void DW_PickupTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_PickupTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_GateTest_Find ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::DW_GateTest_Find (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
}
void DW_GateTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_GateTest_Think ();
	QCPP_DONEG();
}
void DW_GateTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_GateTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_KamiTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_KamiTest_Think ();
	QCPP_DONEG();
}
void DW_KamiTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_KamiTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_StuckTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_StuckTest_Think ();
	QCPP_DONEG();
}
void DW_StuckTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_StuckTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_LanceTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_LanceTest_Think ();
	QCPP_DONEG();
}
void DW_LanceTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_LanceTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_ChargeTest_Place ()
{
	float *const qg = qcvm->globals;
	qc::DW_ChargeTest_Place (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_ChargeTest_End ()
{
	float *const qg = qcvm->globals;
	qc::DW_ChargeTest_End (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_ChargeTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_ChargeTest_Think ();
	QCPP_DONEG();
}
void DW_ChargeTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_ChargeTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_PushTest_At ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::DW_PushTest_At (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void DW_PushTest_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::DW_PushTest_Name (F(OFS_PARM0));
}
void DW_PushTest_Fire ()
{
	float *const qg = qcvm->globals;
	qc::DW_PushTest_Fire (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void DW_PushTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_PushTest_Think ();
	QCPP_DONEG();
}
void DW_PushTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_PushTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_RotaryTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_RotaryTest_Think ();
	QCPP_DONEG();
}
void DW_RotaryTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_RotaryTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_WeaponsTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_WeaponsTest (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void DW_RingHitTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_RingHitTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_OwnedCheck ()
{
	float *const qg = qcvm->globals;
	qc::DW_OwnedCheck (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void DW_OwnedHolster ()
{
	float *const qg = qcvm->globals;
	qc::DW_OwnedHolster (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void DW_OwnedPickup ()
{
	float *const qg = qcvm->globals;
	qc::DW_OwnedPickup (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void DW_OwnedTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_OwnedTest_Think ();
	QCPP_DONEG();
}
void DW_OwnedTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_OwnedTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_OwnedTest2 ()
{
	float *const qg = qcvm->globals;
	qc::DW_OwnedTest2 (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_OwnedMP_Setup ()
{
	float *const qg = qcvm->globals;
	qc::DW_OwnedMP_Setup ();
	QCPP_DONEG();
}
void DW_OwnedMP_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_OwnedMP_Think ();
	QCPP_DONEG();
}
void DW_OwnedTests ()
{
	float *const qg = qcvm->globals;
	qc::DW_OwnedTests (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void DW_CoexistTake ()
{
	float *const qg = qcvm->globals;
	qc::DW_CoexistTake (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void DW_CoexistCheck ()
{
	float *const qg = qcvm->globals;
	qc::DW_CoexistCheck (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void DW_CoexistRound ()
{
	float *const qg = qcvm->globals;
	qc::DW_CoexistRound (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void DW_CoexistTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::DW_CoexistTest_Think ();
	QCPP_DONEG();
}
void DW_CoexistTest ()
{
	float *const qg = qcvm->globals;
	qc::DW_CoexistTest (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
