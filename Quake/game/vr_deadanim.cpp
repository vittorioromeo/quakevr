// vr_deadanim.cpp -- the game code of QuakeC's vr_deadanim.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/ad_mon_zombie.h"
#include "decls/ad_mon_zombiek.h"
#include "decls/combat.h"
#include "decls/orig_mon_zombie.h"
#include "gview/vr_deadanim.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_da_warned = 3988;
constexpr int vr_da_dead = 3984;
constexpr int vr_da_frame = 3985;
constexpr int vr_da_model = 3986;
constexpr int vr_da_moved = 3987;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int isragdoll = 149;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int nextent = 41;
constexpr int ragdollcanstagger = 163;
constexpr int cvar_set = 49;
constexpr int find = 17;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DeadAnim_IsDead = 19742;
constexpr int VR_DeadAnim_AiThink = 19743;
constexpr int VR_DeadAnim_Name = 19744;
constexpr int VR_DeadAnim_Nearest = 19747;
constexpr int VR_DeadAnim_TestFrame = 19749;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_deadanim.qc:27
float VR_DeadAnim_IsDead (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeadAnim_IsDead, 4);
	float t0, t1;
	// return (e.flags & FL_MONSTER) && (e.health <= 0 || e.deadflag != DEAD_NO);
	t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(e)->health <= 0.0f || E(e)->deadflag != G->cVR_OffHand;
	}
	return t0 && t1;
}

// vr_deadanim.qc:33
float VR_DeadAnim_AiThink (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeadAnim_AiThink, 5);
	float t1;
	int f;
	// void() f = e.think;
	f = E(e)->think.num ();
	// if(!f || f == SUB_Null)
	t1 = f == G->SUB_Null.num ();
	if ((!(f)) || t1)
	{
		// return 0;
		return 0.0f;
	}
	// if(f == e.th_stand || f == e.ad_th_stand) { return 1; }
	if (f == E(e)->th_stand.num () || f == E(e)->ad_th_stand.num ())
	{
		return 1.0f;
	}
	// if(f == e.th_walk || f == e.ad_th_walk) { return 2; }
	if (f == E(e)->th_walk.num () || f == E(e)->ad_th_walk.num ())
	{
		return 2.0f;
	}
	// if(f == e.th_run || f == e.ad_th_run) { return 3; }
	if (f == E(e)->th_run.num () || f == E(e)->ad_th_run.num ())
	{
		return 3.0f;
	}
	// if(f == e.th_missile || f == e.ad_th_missile) { return 4; }
	if (f == E(e)->th_missile.num () || f == E(e)->ad_th_missile.num ())
	{
		return 4.0f;
	}
	// if(f == e.th_melee || f == e.ad_th_melee) { return 5; }
	if (f == E(e)->th_melee.num () || f == E(e)->ad_th_melee.num ())
	{
		return 5.0f;
	}
	// if(f == e.ad_th_wakeup) { return 6; }
	if (f == E(e)->ad_th_wakeup.num ())
	{
		return 6.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_deadanim.qc:49
int VR_DeadAnim_Name (float xWhich)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeadAnim_Name, 2);
	// if(xWhich == 1) { return "stand"; }
	if (xWhich == 1.0f)
	{
		return QSTR(62042, "stand");
	}
	// if(xWhich == 2) { return "walk"; }
	if (xWhich == 2.0f)
	{
		return QSTR(70902, "walk");
	}
	// if(xWhich == 3) { return "run"; }
	if (xWhich == 3.0f)
	{
		return QSTR(70903, "run");
	}
	// if(xWhich == 4) { return "missile attack"; }
	if (xWhich == 4.0f)
	{
		return QSTR(70904, "missile attack");
	}
	// if(xWhich == 5) { return "melee attack"; }
	if (xWhich == 5.0f)
	{
		return QSTR(70905, "melee attack");
	}
	// return "wake-up";
	return QSTR(70906, "wake-up");
}

// vr_deadanim.qc:59
void VR_DeadAnim_Warn (int e, int xWhat)
{
	QCPP_ENTERF(19745, 8);
	// vr_deadanim_count = vr_deadanim_count + 1;
	G->vr_deadanim_count = G->vr_deadanim_count + 1.0f;
	// e.vr_da_warned = e.vr_da_warned + 1;
	QSETF(e, fld::vr_da_warned, 639350, E(e)->vr_da_warned + 1.0f);
	// if(e.vr_da_warned > VR_DA_WARN_MOST)
	if (E(e)->vr_da_warned > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// e.classname, e.health, e.deadflag, e.vr_headless, isragdoll(e), xWhat, time - e.vr_da_dead));
	QBUILTIN(qb::isragdoll, e);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70907, "deadanim: dead %s (health %g, deadflag %g, headless %g, ragd..."), E(e)->classname.bits (), E(e)->health, E(e)->deadflag, E(e)->vr_headless, F(OFS_RETURN), xWhat, G->time - E(e)->vr_da_dead));
	// dprint(sprintf(" (frame %g, solid %g, movetype %g, at %v)\n", e.frame, e.solid, e.movetype, e.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70908, " (frame %g, solid %g, movetype %g, at %v)\n"), E(e)->frame, E(e)->solid, E(e)->movetype, E(e)->origin));
	// };
	QCPP_LEAVE(); return;
}

// vr_deadanim.qc:73
void VR_DeadAnim_Frame ()
{
	QCPP_ENTERF(19746, 2);
	float t1 = F(86936); // (read before written on a path: the VM's slot)
	float ai, t0;
	int e;
	// if(!cvar_hget(cvarh_vr_debug_deadanim))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_deadanim);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(!VR_DeadAnim_IsDead(e) || !e.modelindex)
		t0 = !qc::VR_DeadAnim_IsDead(e);
		if (!QI(t0))
		{
			t1 = !E(e)->modelindex;
		}
		if (t0 || t1)
		{
			// e.vr_da_dead = 0;
			QSETF(e, fld::vr_da_dead, 639397, 0.0f);
			// continue;
			// if(!e.vr_da_dead || e.modelindex != e.vr_da_model)
		}
		else
		{
			t0 = !E(e)->vr_da_dead;
			if (!QI(t0))
			{
				t1 = E(e)->modelindex != E(e)->vr_da_model;
			}
			if (t0 || t1)
			{
				// e.vr_da_dead = time;
				QSETF(e, fld::vr_da_dead, 639408, G->time);
				// e.vr_da_frame = e.frame;
				QSETF(e, fld::vr_da_frame, 639411, E(e)->frame);
				// e.vr_da_model = e.modelindex;
				QSETF(e, fld::vr_da_model, 639414, E(e)->modelindex);
				// e.vr_da_warned = 0;
				QSETF(e, fld::vr_da_warned, 639416, 0.0f);
				// e.vr_da_moved = 0;
				QSETF(e, fld::vr_da_moved, 639418, 0.0f);
			}
			// float ai = VR_DeadAnim_AiThink(e);
			ai = qc::VR_DeadAnim_AiThink(e);
			// if(ai && e.nextthink > 0)
			t0 = ai != 0.0f;
			if (QI(t0))
			{
				t0 = E(e)->nextthink > 0.0f;
			}
			if (ai && t0)
			{
				// VR_DeadAnim_Warn(e, sprintf("runs its %s", VR_DeadAnim_Name(ai)));
				I(OFS_RETURN) = qc::VR_DeadAnim_Name(ai);
				QBUILTIN(qb::sprintf, QSTR(70909, "runs its %s"), F(OFS_RETURN));
				qc::VR_DeadAnim_Warn(e, QI(F(OFS_RETURN)));
				// else if(e.frame != e.vr_da_frame && time > e.vr_da_dead + VR_DA_SETTLE)
			}
			else
			{
				t1 = E(e)->vr_da_frame;
				t0 = E(e)->frame != t1;
				if (QI(t0))
				{
					t1 = G->time > (E(e)->vr_da_dead + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				}
				if (t0 && t1)
				{
					// if(time - e.vr_da_moved < VR_DA_AGAIN)
					if ((G->time - E(e)->vr_da_moved) < G->cVR_Forcegrab_AfterFoe)
					{
						// VR_DeadAnim_Warn(e, sprintf("animates (frame %g to %g)", e.vr_da_frame, e.frame));
						QBUILTIN(qb::sprintf, QSTR(70910, "animates (frame %g to %g)"), E(e)->vr_da_frame, E(e)->frame);
						qc::VR_DeadAnim_Warn(e, QI(F(OFS_RETURN)));
					}
					// e.vr_da_moved = time;
					QSETF(e, fld::vr_da_moved, 639458, G->time);
				}
				// e.vr_da_frame = e.frame;
			}
			t1 = QF(QCPP_ADDRESS(e, fld::vr_da_frame, 639461));
			QCPP_STOREP(QI(t1), QI(E(e)->frame));
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_deadanim.qc:122
int VR_DeadAnim_Nearest (float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeadAnim_Nearest, 4);
	const Ent self = game::self ();
	float bestDist, t0, t1;
	int ternary = I(77503); // (read before written on a path: the VM's slot)
	int best, m;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(entity m = nextent(world); m; m = nextent(m))
	m = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!m) break;
		// if((m.flags & FL_MONSTER) && m.modelindex && (xLive ? !VR_DeadAnim_IsDead(m) : VR_DeadAnim_IsDead(m)) &&
		t0 = (float)((int)E(m)->flags & (int)G->FL_MONSTER_);
		t1 = E(m)->modelindex;
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = xLive != 0.0f;
			if (QI(t1))
			{
				ternary = QI(!qc::VR_DeadAnim_IsDead(m));
			}
			else
			{
				ternary = QI(qc::VR_DeadAnim_IsDead(m));
			}
		}
		t0 = t0 && QF(ternary);
		if (QI(t0))
		{
			// vlen(m.origin - self.origin) < bestDist)
			t1 = qbi::vlen(E(m)->origin - self->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = m;
			best = m;
			// bestDist = vlen(m.origin - self.origin);
			bestDist = qbi::vlen(E(m)->origin - self->origin);
		}
		// }
		m = QBUILTINI(qb::nextent, m);
	}
	// return best;
	return best;
}

// vr_deadanim.qc:138
void VR_DeadAnim_Test (float xMode)
{
	QCPP_ENTERF(19748, 6);
	float n, ternary, r, t0, t2;
	int e, m, oself;
	glm::vec3 dir;
	// if(xMode == 20 || xMode == 21 || xMode == 22)
	t0 = (xMode == 20.0f) || (xMode == 21.0f);
	if (t0 || (xMode == 22.0f))
	{
		// VR_DeadLeap_Start(xMode); // (the leapers' scenes: vr_deadleap_test.qc)
		qc::VR_DeadLeap_Start(xMode);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 1)
	if (xMode == 1.0f)
	{
		// float n = 0;
		n = 0.0f;
		// for(entity e = nextent(world); e; e = nextent(e))
		e = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!e) break;
			// if(VR_DeadAnim_IsDead(e) && e.modelindex)
			t0 = qc::VR_DeadAnim_IsDead(e);
			if (t0 && E(e)->modelindex)
			{
				// n = n + 1;
				n = n + 1.0f;
				// e.classname, e.vr_da_dead ? time - e.vr_da_dead : -1, e.frame, VR_DeadAnim_AiThink(e), e.vr_headless,
				if (E(e)->vr_da_dead != 0.0f)
				{
					ternary = G->time - E(e)->vr_da_dead;
				}
				else
				{
					ternary = -1.0f;
				}
				F(OFS_RETURN) = qc::VR_DeadAnim_AiThink(e);
				// isragdoll(e), e.vr_da_warned));
				t0 = F(OFS_RETURN);
				QBUILTIN(qb::isragdoll, e);
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70911, "deadanim: %s dead %.1f s, frame %g, think AI %g, headless %g..."), E(e)->classname.bits (), ternary, E(e)->frame, t0, E(e)->vr_headless, F(OFS_RETURN), E(e)->vr_da_warned));
			}
			// }
			e = QBUILTINI(qb::nextent, e);
		}
		// dprint(sprintf("deadanim: report: %g dead watched, %g warnings, time %.1f\n", n, vr_deadanim_count, time));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70912, "deadanim: report: %g dead watched, %g warnings, time %.1f\n"), n, G->vr_deadanim_count, G->time));
		// return;
		QCPP_LEAVE(); return;
	}
	// entity m = VR_DeadAnim_Nearest(xMode != 5 && xMode != 7);
	m = qc::VR_DeadAnim_Nearest(float(float(xMode != 5.0f) && float(xMode != 7.0f)));
	// if(m == world)
	if (m == G->world.ofs ())
	{
		// dprint(sprintf("deadanim: test %g: no monster\n", xMode));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70913, "deadanim: test %g: no monster\n"), xMode));
		// return;
		QCPP_LEAVE(); return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// float r = 0;
	r = 0.0f;
	// if(xMode == 2 || xMode == 3)
	t2 = xMode == 3.0f;
	if ((xMode == 2.0f) || t2)
	{
		// vector dir = m.origin - self.origin;
		dir = E(m)->origin - E(G->self)->origin;
		// dir_z = 0;
		dir.z = 0.0f;
		// if(xMode == 2)
		if (xMode == 2.0f)
		{
			// if(ragdollcanstagger(m))
			t0 = QBUILTINF(qb::ragdollcanstagger, m) != 0.0f;
			if (QI(t0))
			{
				// r = VR_Knockdown_Stagger(m, normalize(dir), 0.4, 1);
				QSETV(OFS_RETURN, qbi::normalize(dir));
				r = qc::VR_Knockdown_Stagger(m, QV(OFS_RETURN), 0.400000006f, 1.0f);
			}
			// else
			// r = VR_Parry_Ragdoll(m, self, 1);
		}
		else
		{
			r = qc::VR_Parry_Ragdoll(m, G->self.ofs (), 1.0f);
			// else if(xMode == 4)
		}
	}
	else if (xMode == 4.0f)
	{
		// self = m;
		G->self = Ent (m);
		// if(m.ad_classtype == ad_CT_MONZOMBIEK)
		if (E(m)->ad_classtype == G->ad_CT_MONZOMBIEK)
		{
			// ad_zombiek_knockdown();
			qc::ad_zombiek_knockdown();
			// r = 1;
			r = 1.0f;
			// else if(m.ad_classtype == ad_CT_MONZOMBIE || m.ad_classtype == ad_CT_MONMUMMY)
		}
		else
		{
			if (E(m)->ad_classtype == G->ad_CT_MONZOMBIE || E(m)->ad_classtype == G->ad_CT_MONMUMMY)
			{
				// ad_zombie_paine1();
				qc::ad_zombie_paine1();
				// r = 1;
				r = 1.0f;
				// else if(m.classname == "monster_zombie")
			}
			else if (QCPP_SEQ(E(m)->classname, QSTR(53635, "monster_zombie")))
			{
				// zombie_paine1();
				qc::zombie_paine1();
				// r = 1;
				r = 1.0f;
			}
			// self = oself;
		}
		G->self = Ent (oself);
		// else if(xMode == 5)
	}
	else if (xMode == 5.0f)
	{
		// if(m.use)
		if (E(m)->use)
		{
			// activator = self;
			G->activator = G->self;
			// ad_activator = self;
			G->ad_activator = G->self;
			// self = m;
			G->self = Ent (m);
			// self.use();
			QCALLD(E(G->self)->use);
			// self = oself;
			G->self = Ent (oself);
			// r = 1;
			r = 1.0f;
		}
		// else if(xMode == 6)
	}
	else if (xMode == 6.0f)
	{
		// T_Damage(m, self, self, max(1, m.health));
		F(OFS_RETURN) = qbi::max_(1.0f, E(m)->health);
		qc::T_Damage(m, G->self.ofs (), G->self.ofs (), F(OFS_RETURN));
		// r = 1;
		r = 1.0f;
		// else if(xMode == 8)
	}
	else if (xMode == 8.0f)
	{
		// self = m;
		G->self = Ent (m);
		// if(m.ad_classtype == ad_CT_MONZOMBIEK)
		if (E(m)->ad_classtype == G->ad_CT_MONZOMBIEK)
		{
			// ad_zombiek_onground(ad_MONAI_ZOMBIEFLR);
			qc::ad_zombiek_onground(G->TRUE_);
			// r = 1;
			r = 1.0f;
			// else if(m.ad_classtype == ad_CT_MONZOMBIE || m.ad_classtype == ad_CT_MONMUMMY)
		}
		else
		{
			if (E(m)->ad_classtype == G->ad_CT_MONZOMBIE || E(m)->ad_classtype == G->ad_CT_MONMUMMY)
			{
				// ad_zombie_onground(ad_MONAI_ZOMBIEFLR);
				qc::ad_zombie_onground(G->TRUE_);
				// r = 1;
				r = 1.0f;
			}
			// self = oself;
		}
		G->self = Ent (oself);
		// else if(xMode == 9)
	}
	else
	{
		if (xMode == 9.0f)
		{
			// m.classname, m.vr_knockdown, m.vr_kd_stagger, m.vr_kd_parry, m.frame, isragdoll(m)));
			QBUILTIN(qb::isragdoll, m);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70914, "deadanim: test 9: %s before the blow: knockdown %g stagger %..."), E(m)->classname.bits (), E(m)->vr_knockdown, E(m)->vr_kd_stagger, E(m)->vr_kd_parry, E(m)->frame, F(OFS_RETURN)));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(xMode == 7)
		if (xMode == 7.0f)
		{
			// r = VR_DeadAnim_AiThink(m);
			r = qc::VR_DeadAnim_AiThink(m);
			// m.nextthink - time, m.frame));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70915, "deadanim: test 7: %s think AI %g nextthink in %.2f frame %g\n"), E(m)->classname.bits (), r, E(m)->nextthink - G->time, E(m)->frame));
		}
		// m.vr_knockdown, isragdoll(m)));
	}
	QBUILTIN(qb::isragdoll, m);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70916, "deadanim: test %g on %s: %g (health %g, knockdown %g, ragdol..."), xMode, E(m)->classname.bits (), r, E(m)->health, E(m)->vr_knockdown, F(OFS_RETURN)));
	// };
	QCPP_LEAVE(); return;
}

// vr_deadanim.qc:254
void VR_DeadAnim_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeadAnim_TestFrame, 1);
	float ask;
	int p, oself;
	// VR_DeadLeap_Frame();
	qc::VR_DeadLeap_Frame();
	// float ask = cvar_hget(cvarh_vr_deadanim_test);
	ask = qbi::cvar_hget(G->cvarh_vr_deadanim_test);
	// if(!ask)
	if (!QI(ask))
	{
		// return;
		return;
	}
	// cvar_set("vr_deadanim_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51800, "vr_deadanim_test"), QSTR(53525, "0"));
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VR_DeadAnim_Test(ask);
	qc::VR_DeadAnim_Test(ask);
	// self = oself;
	G->self = Ent (oself);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DeadAnim_IsDead ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DeadAnim_IsDead (I(OFS_PARM0));
}
void VR_DeadAnim_AiThink ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DeadAnim_AiThink (I(OFS_PARM0));
}
void VR_DeadAnim_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_DeadAnim_Name (F(OFS_PARM0));
}
void VR_DeadAnim_Warn ()
{
	float *const qg = qcvm->globals;
	qc::VR_DeadAnim_Warn (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_DeadAnim_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_DeadAnim_Frame ();
	QCPP_DONEG();
}
void VR_DeadAnim_Nearest ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_DeadAnim_Nearest (F(OFS_PARM0));
}
void VR_DeadAnim_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_DeadAnim_Test (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_DeadAnim_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_DeadAnim_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct
