// vr_systems_test.cpp -- the game code of QuakeC's vr_systems_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_systems_test.h"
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
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int nextent = 41;
constexpr int find = 17;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int remove = 14;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int isragdoll = 149;
constexpr int vtos = 24;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SysTest_MatLine = 3952;
constexpr int VR_SysTest_MatDump = 3953;
constexpr int VR_ST_At = 3954;
constexpr int VR_ST_Make = 3955;
constexpr int VR_ST_Grunt = 3956;
constexpr int VR_ST_End = 3957;
constexpr int VR_ST_Next = 3958;
constexpr int VR_ST_Run = 3959;
constexpr int VR_SysTest_Frame = 3960;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_systems_test.qc:10
void VR_SysTest_MatLine (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SysTest_MatLine, 2);
	float m, t0, t1, t2;
	// float m = VR_MaterialOf(e);
	m = qc::VR_MaterialOf(e);
	// dprint(sprintf("matdump: %s %s at %v: mat %g fleshy %g", e.classname, e.model, e.origin, m, VR_Material_Fleshy(m)));
	F(OFS_RETURN) = qc::VR_Material_Fleshy(m);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58586, "matdump: %s %s at %v: mat %g fleshy %g"), E(e)->classname.bits (), E(e)->model.bits (), E(e)->origin, m, F(OFS_RETURN)));
	// dprint(sprintf(" burncan %g burnwood %g hitmetal %g cratewood %g\n", VR_Burn_Can(e), VR_Burn_Wood(e), VR_Hit_Metal(e),
	F(OFS_RETURN) = qc::VR_Burn_Can(e);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Burn_Wood(e);
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Hit_Metal(e);
	// VR_Crate_Wooden(e)));
	t2 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Crate_Wooden(e);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58587, " burncan %g burnwood %g hitmetal %g cratewood %g\n"), t0, t1, t2, F(OFS_RETURN)));
	// };
}

// vr_systems_test.qc:18
void VR_SysTest_MatDump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SysTest_MatDump, 3);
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
		// if(e.classname != "")
		if (QI(QCPP_SNE(E(e)->classname, QSTR(53425, ""))))
		{
			// VR_SysTest_MatLine(e);
			qc::VR_SysTest_MatLine(e);
			// n = n + 1;
			n = n + 1.0f;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// dprint(sprintf("systems_test: matdump %g entities\n", n));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58588, "systems_test: matdump %g entities\n"), n));
	// };
}

// vr_systems_test.qc:56
glm::vec3 VR_ST_At (float xAhead, float xLeft, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_At, 4);
	int p;
	glm::vec3 v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// return p.origin + v_forward * xAhead - v_right * xLeft + '0 0 1' * xUp;
	v0 = E(p)->origin + (G->v_forward * xAhead);
	v0 = v0 - (G->v_right * xLeft);
	return v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * xUp);
}

// vr_systems_test.qc:63
int VR_ST_Make (int xSpawn, int xClass, glm::vec3 xAt, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_Make, 1);
	int e, oself;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = xClass;
	Ent (e).set (&qfields::classname, game::Str (xClass));
	// e.spawnflags = xFlags;
	Ent (e).set (&qfields::spawnflags, xFlags);
	// setorigin(e, xAt);
	QBUILTIN(qb::setorigin, e, xAt);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = e;
	G->self = Ent (e);
	// xSpawn();
	QCALLD(xSpawn);
	// self = oself;
	G->self = Ent (oself);
	// return e;
	return e;
}

// vr_systems_test.qc:77
int VR_ST_Grunt (glm::vec3 xAt, float xFreeze)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_Grunt, 4);
	int p, oself, g_;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, xAt);
	QBUILTIN(qb::setorigin, G->self, xAt);
	// self.angles_y = p.angles_y + 180;
	QSETF(G->self, fld::angles_y, 268160, E(p)->angles.y + 180.0f);
	// self.weapon = WID_SHOTGUN; // (an armed grunt: VR_AGT_Spawn's way)
	game::self ().set (&qfields::weapon, 4.0f);
	// VR_AM_Spawn(VR_AM_GRUNT);
	qc::VR_AM_Spawn(G->cVR_OffHand);
	// VR_AgArmor_Give(self, 0, 0); // (no plates: a kill is one blow, its material flesh)
	qc::VR_AgArmor_Give(G->self.ofs (), 0.0f, 0.0f);
	// entity g = self;
	g_ = G->self.ofs ();
	// if(self.think == walkmonster_start_go)
	if (E(G->self)->think == G->walkmonster_start_go)
	{
		// walkmonster_start_go(); // (its spawn's last step now: takedamage, its eyes)
		qc::walkmonster_start_go();
	}
	// if(xFreeze)
	if (xFreeze != 0.0f)
	{
		// self.think = SUB_Null;
		game::self ().set (&qfields::think, G->SUB_Null);
		// self.nextthink = 0;
		game::self ().set (&qfields::nextthink, 0.0f);
	}
	// self = oself;
	G->self = Ent (oself);
	// return g;
	return g_;
}

// vr_systems_test.qc:101
void VR_ST_End (float xOk, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_End, 4);
	// VR_Test_Check(xOk, sprintf("%g: %s", vr_st_case, xWhy));
	QBUILTIN(qb::sprintf, QSTR(58589, "%g: %s"), G->vr_st_case, xWhy);
	qc::VR_Test_Check(xOk, QI(F(OFS_RETURN)));
	// vr_st_case = 0;
	G->vr_st_case = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_systems_test.qc:107
void VR_ST_Next (float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_Next, 3);
	// void(float xStep) VR_ST_Next = { vr_st_step = xStep; vr_st_t0 = time; };
	G->vr_st_step = xStep;
	G->vr_st_t0 = G->time;
}

// vr_systems_test.qc:110
void VR_ST_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_Run, 4);
	float t, lit, off, on, byMonster, byFlung, byPlayer, lit_77541, out, dry0, wet, left, ca, cb_77547, td, t0;
	int t1 = I(83932); // (read before written on a path: the VM's slot)
	int t2 = I(83933); // (read before written on a path: the VM's slot)
	int p, blast, ternary, ternary_77504, b, g_, oself, oother, ternary_77514, ternary_77515, cb, was, cg, cw, cself, cother, ternary_77528, ternary_77529, ternary_77530, ternary_77540, bl, ternary_77550;
	[[maybe_unused]] glm::vec3 mid;
	glm::vec3 md, cbDir, mid2, dir, v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// float t = time - vr_st_t0;
	t = G->time - G->vr_st_t0;
	// if(vr_st_case == 10)
	if (G->vr_st_case == 10.0f)
	{
		// if(vr_st_step == 0)
		if (G->vr_st_step == 0.0f)
		{
			// vr_st_a = VR_ST_Grunt(VR_ST_At(160, 0, 0), TRUE);
			QSETV(OFS_PARM0, qc::VR_ST_At(160.0f, 0.0f, 0.0f));
			F(OFS_PARM1) = G->TRUE_;
			QCPP_CALL(268212, 2, qct::VR_ST_Grunt);
			G->vr_st_a = Ent (I(OFS_RETURN));
			// vr_st_b = VR_ST_Make(vr_crate, "vr_crate", VR_ST_At(160, 31, 0), 0);
			QSETV(OFS_RETURN, qc::VR_ST_At(160.0f, 31.0f, 0.0f));
			G->vr_st_b = Ent (qc::VR_ST_Make(G->vr_crate.num (), QSTR(55168, "vr_crate"), QV(OFS_RETURN), 0.0f));
			// VR_Burn_Ignite(vr_st_a, p, vr_st_a.origin, '0 0 1', VR_BURN_TOUCH);
			qc::VR_Burn_Ignite(G->vr_st_a.ofs (), p, E(G->vr_st_a)->origin, glm::vec3(0.0f, 0.0f, 1.0f), G->TRUE_);
			// VR_ST_Next(1);
			qc::VR_ST_Next(1.0f);
			// return;
			return;
		}
		// else if(vr_st_step == 1)
		if (G->vr_st_step == 1.0f)
		{
			// if(vr_st_b.burn_fire != world)
			if (E(G->vr_st_b)->burn_fire != G->world)
			{
				// dprint(sprintf("systems_test: 10: the burning grunt lit the crate after %.1f s\n", t));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58590, "systems_test: 10: the burning grunt lit the crate after %.1f..."), t));
				// vr_st_c = VR_ST_Make(vr_crate, "vr_crate", VR_ST_At(320, 0, 0), 0);
				QSETV(OFS_RETURN, qc::VR_ST_At(320.0f, 0.0f, 0.0f));
				G->vr_st_c = Ent (qc::VR_ST_Make(G->vr_crate.num (), QSTR(55168, "vr_crate"), QV(OFS_RETURN), 0.0f));
				// vr_st_d = VR_ST_Grunt(VR_ST_At(320, 31, 0), TRUE);
				QSETV(OFS_PARM0, qc::VR_ST_At(320.0f, 31.0f, 0.0f));
				F(OFS_PARM1) = G->TRUE_;
				QCPP_CALL(268259, 2, qct::VR_ST_Grunt);
				G->vr_st_d = Ent (I(OFS_RETURN));
				// VR_Burn_Ignite(vr_st_c, p, vr_st_c.origin, '0 0 1', VR_BURN_TOUCH);
				qc::VR_Burn_Ignite(G->vr_st_c.ofs (), p, E(G->vr_st_c)->origin, glm::vec3(0.0f, 0.0f, 1.0f), G->TRUE_);
				// VR_ST_Next(2);
				qc::VR_ST_Next(2.0f);
				// else if(t > 8)
				goto s268305;
			}
			if (!(t > 8.0f)) goto s268305;
			// vr_st_a.burn_fire != world, vr_st_a.health, vr_st_a.absmin, vr_st_a.absmax, vr_st_b.absmin, vr_st_b.absmax));
			QBUILTIN(qb::sprintf, QSTR(58591, "the crate by the burning grunt never caught (grunt burning %..."), float(E(G->vr_st_a)->burn_fire != G->world), E(G->vr_st_a)->health, E(G->vr_st_a)->absmin, E(G->vr_st_a)->absmax, E(G->vr_st_b)->absmin, E(G->vr_st_b)->absmax);
			qc::VR_ST_End(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// return;
			return;
		}
		// else if(vr_st_d.burn_fire != world)
		if (E(G->vr_st_d)->burn_fire != G->world)
		{
			// VR_ST_End(TRUE, sprintf("the burning crate lit the grunt after %.1f s", t));
			QBUILTIN(qb::sprintf, QSTR(58592, "the burning crate lit the grunt after %.1f s"), t);
			qc::VR_ST_End(G->TRUE_, QI(F(OFS_RETURN)));
			// return;
			return;
		}
		// else if(t > 15 || vr_st_c.burn_fire == world)
		t0 = t > 15.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->vr_st_c)->burn_fire == G->world);
		}
		if (t0 || QF(t1))
		{
			// VR_ST_End(FALSE, "the grunt by the burning crate never caught");
			qc::VR_ST_End(G->cVR_OffHand, QSTR(58593, "the grunt by the burning crate never caught"));
		}
		// return;
s268305:
		return;
	}
	// if(vr_st_case == 11)
	if (G->vr_st_case == 11.0f)
	{
		// if(vr_st_step == 0)
		if (G->vr_st_step == 0.0f)
		{
			// vr_st_a = VR_ST_Make(vr_crate, "vr_crate", VR_ST_At(220, 40, 0), 0);  // 40 from the blast: inside half its radius (70)
			QSETV(OFS_RETURN, qc::VR_ST_At(220.0f, 40.0f, 0.0f));
			G->vr_st_a = Ent (qc::VR_ST_Make(G->vr_crate.num (), QSTR(55168, "vr_crate"), QV(OFS_RETURN), 0.0f));
			// vr_st_b = VR_ST_Make(vr_crate, "vr_crate", VR_ST_At(220, -110, 0), 0); // 110: past half, inside the radius (140)
			QSETV(OFS_RETURN, qc::VR_ST_At(220.0f, -110.0f, 0.0f));
			G->vr_st_b = Ent (qc::VR_ST_Make(G->vr_crate.num (), QSTR(55168, "vr_crate"), QV(OFS_RETURN), 0.0f));
			// vr_st_c = VR_ST_Grunt(VR_ST_At(260, 0, 0), TRUE);
			QSETV(OFS_PARM0, qc::VR_ST_At(260.0f, 0.0f, 0.0f));
			F(OFS_PARM1) = G->TRUE_;
			QCPP_CALL(268336, 2, qct::VR_ST_Grunt);
			G->vr_st_c = Ent (I(OFS_RETURN));
			// VR_ST_Next(1);
			qc::VR_ST_Next(1.0f);
			// return;
			return;
		}
		// else if(vr_st_step == 1 && t > 0.3)
		if ((G->vr_st_step == 1.0f) && (t > 0.300000012f))
		{
			// vr_st_n = vr_burn_blasted;
			G->vr_st_n = G->vr_burn_blasted;
			// entity blast = spawn();
			blast = QBUILTINI(qb::spawn);
			// setorigin(blast, VR_ST_At(220, 0, 0));
			QSETV(OFS_RETURN, qc::VR_ST_At(220.0f, 0.0f, 0.0f));
			QBUILTIN(qb::setorigin, blast, QV(OFS_RETURN));
			// T_RadiusDamage(blast, p, 100, world);
			qc::T_RadiusDamage(blast, p, 100.0f, G->world.ofs ());
			// remove(blast);
			QBUILTIN(qb::remove, blast);
			// float lit = vr_burn_blasted - vr_st_n;
			lit = G->vr_burn_blasted - G->vr_st_n;
			// VR_ST_End(lit == 1 && vr_burn_blast_last == vr_st_a && vr_st_c.burn_fire == world,
			t1 = QI(G->vr_burn_blast_last == G->vr_st_a);
			t0 = (lit == 1.0f) && QF(t1);
			if (QI(t0))
			{
				t1 = QI(E(G->vr_st_c)->burn_fire == G->world);
			}
			t0 = t0 && QF(t1);
			// sprintf("%g lit by the blast: %s; the grunt %s", lit, vr_burn_blast_last == vr_st_a ? "the near crate" : "not the near crate",
			if (G->vr_burn_blast_last == G->vr_st_a)
			{
				ternary = QSTR(58596, "the near crate");
			}
			else
			{
				ternary = QSTR(58597, "not the near crate");
				// vr_st_c.burn_fire == world ? "not" : "burning"));
			}
			if (E(G->vr_st_c)->burn_fire == G->world)
			{
				ternary_77504 = QSTR(58598, "not");
			}
			else
			{
				ternary_77504 = QSTR(58599, "burning");
			}
			QBUILTIN(qb::sprintf, QSTR(58595, "%g lit by the blast: %s; the grunt %s"), lit, ternary, ternary_77504);
			qc::VR_ST_End(t0, QI(F(OFS_RETURN)));
		}
		// return;
		return;
	}
	// if(vr_st_case == 12)
	if (G->vr_st_case == 12.0f)
	{
		// entity b = find(world, classname, "func_button");
		b = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54047, "func_button"));
		// while(b != world && (b.state != STATE_BOTTOM || b.touch != button_touch_any))
		for (;;)
		{
			frame.loop (2);
			t0 = b != G->world.ofs ();
			if (QI(t0))
			{
				t1 = QI(E(b)->state != G->TRUE_);
				if (!t1)
				{
					t2 = QI(E(b)->touch != G->button_touch_any);
				}
				t1 = QI(QF(t1) || QF(t2));
			}
			if (!(t0 && QF(t1))) break;
			// b = find(b, classname, "func_button");
			b = QBUILTINI(qb::find, b, fld::classname, QSTR(54047, "func_button"));
		}
		// }
		// if(b == world)
		if (b == G->world.ofs ())
		{
			// VR_ST_End(FALSE, "no touch button resting in this map");
			qc::VR_ST_End(G->cVR_OffHand, QSTR(58600, "no touch button resting in this map"));
			// return;
			return;
		}
		// entity g = VR_ST_Grunt(VR_ST_At(160, 0, 0), TRUE);
		QSETV(OFS_PARM0, qc::VR_ST_At(160.0f, 0.0f, 0.0f));
		F(OFS_PARM1) = G->TRUE_;
		QCPP_CALL(268425, 2, qct::VR_ST_Grunt);
		g_ = I(OFS_RETURN);
		// vector md = b.movedir;
		md = E(b)->movedir;
		// b.movedir = '0 0 -8'; // (as a floor button)
		Ent (b).set (&qfields::movedir, glm::vec3(0.0f, 0.0f, -8.0f));
		// entity oself = self;
		oself = G->self.ofs ();
		// entity oother = other;
		oother = G->other.ofs ();
		// cvar_set("vr_monsters_press_buttons", "0");
		QBUILTIN(qb::cvar_set, QSTR(52692, "vr_monsters_press_buttons"), QSTR(53525, "0"));
		// self = b;
		G->self = Ent (b);
		// other = g;
		G->other = Ent (g_);
		// button_touch_any();
		qc::button_touch_any();
		// float off = b.state;
		off = E(b)->state;
		// cvar_set("vr_monsters_press_buttons", "1");
		QBUILTIN(qb::cvar_set, QSTR(52692, "vr_monsters_press_buttons"), QSTR(54853, "1"));
		// button_touch_any();
		qc::button_touch_any();
		// float on = b.state;
		on = E(b)->state;
		// cvar_set("vr_monsters_press_buttons", "0");
		QBUILTIN(qb::cvar_set, QSTR(52692, "vr_monsters_press_buttons"), QSTR(53525, "0"));
		// self = oself;
		G->self = Ent (oself);
		// other = oother;
		G->other = Ent (oother);
		// b.movedir = md;
		Ent (b).set (&qfields::movedir, md);
		// VR_ST_End(off == STATE_BOTTOM && on != STATE_BOTTOM, sprintf("off: %s, on: %s", off == STATE_BOTTOM ? "not pressed" : "pressed",
		t0 = (off == G->TRUE_) && (on != G->TRUE_);
		if (off == G->TRUE_)
		{
			ternary_77514 = QSTR(58602, "not pressed");
		}
		else
		{
			ternary_77514 = QSTR(53513, "pressed");
			// on != STATE_BOTTOM ? "pressed" : "not pressed"));
		}
		if (on != G->TRUE_)
		{
			ternary_77515 = QSTR(53513, "pressed");
		}
		else
		{
			ternary_77515 = QSTR(58602, "not pressed");
		}
		QBUILTIN(qb::sprintf, QSTR(58601, "off: %s, on: %s"), ternary_77514, ternary_77515);
		qc::VR_ST_End(t0, QI(F(OFS_RETURN)));
		// return;
		return;
	}
	// if(vr_st_case == 17)
	if (G->vr_st_case == 17.0f)
	{
		// entity cb = find(world, classname, "func_button");
		cb = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54047, "func_button"));
		// while(cb != world && (cb.buttonEffect != 3 || cb.state != STATE_BOTTOM || cb.touch != button_touch_any))
		for (;;)
		{
			frame.loop (2);
			t0 = cb != G->world.ofs ();
			if (QI(t0))
			{
				t1 = QI(E(cb)->buttonEffect != 3.0f);
				if (!t1)
				{
					t2 = QI(E(cb)->state != G->TRUE_);
				}
				t1 = QI(QF(t1) || QF(t2));
				if (!t1)
				{
					t2 = QI(E(cb)->touch != G->button_touch_any);
				}
				t1 = QI(QF(t1) || QF(t2));
			}
			if (!(t0 && QF(t1))) break;
			// cb = find(cb, classname, "func_button");
			cb = QBUILTINI(qb::find, cb, fld::classname, QSTR(54047, "func_button"));
		}
		// }
		// if(cb == world)
		if (cb == G->world.ofs ())
		{
			// VR_ST_End(FALSE, "no command button resting in this map (vrtesthall has them)");
			qc::VR_ST_End(G->cVR_OffHand, QSTR(58603, "no command button resting in this map (vrtesthall has them)"));
			// return;
			return;
		}
		// string was = cb.targetname;
		was = E(cb)->targetname.id ();
		// cb.targetname = "echo systems_test: the command button ran\n";
		Ent (cb).set (&qfields::targetname, game::Str (QSTR(58604, "echo systems_test: the command button ran\n")));
		// entity cg = VR_ST_Grunt(VR_ST_At(160, 0, 0), TRUE);
		QSETV(OFS_PARM0, qc::VR_ST_At(160.0f, 0.0f, 0.0f));
		F(OFS_PARM1) = G->TRUE_;
		QCPP_CALL(268514, 2, qct::VR_ST_Grunt);
		cg = I(OFS_RETURN);
		// entity cw = spawn();
		cw = QBUILTINI(qb::spawn);
		// cw.classname = "thrown_weapon"; // (VR_Button_Thrown's: a thing flung at it, fast enough)
		Ent (cw).set (&qfields::classname, game::Str (QSTR(53762, "thrown_weapon")));
		// cw.velocity = '0 0 -1' * (cvar_hget(cvarh_vr_button_throw_speed) + 100);
		t0 = qbi::cvar_hget(G->cvarh_vr_button_throw_speed) + 100.0f;
		v0 = glm::vec3(0.0f, 0.0f, -1.0f) * t0;
		Ent (cw).set (&qfields::velocity, v0);
		// setorigin(cw, realorigin(cb));
		QSETV(OFS_RETURN, qc::realorigin(cb));
		QBUILTIN(qb::setorigin, cw, QV(OFS_RETURN));
		// entity cself = self;
		cself = G->self.ofs ();
		// entity cother = other;
		cother = G->other.ofs ();
		// self = cb;
		G->self = Ent (cb);
		// vector cbDir = cb.movedir;
		cbDir = E(cb)->movedir;
		// cb.movedir = '0 0 -8';
		Ent (cb).set (&qfields::movedir, glm::vec3(0.0f, 0.0f, -8.0f));
		// cvar_set("vr_monsters_press_buttons", "1");
		QBUILTIN(qb::cvar_set, QSTR(52692, "vr_monsters_press_buttons"), QSTR(54853, "1"));
		// other = cg;
		G->other = Ent (cg);
		// button_touch_any();
		qc::button_touch_any();
		// cvar_set("vr_monsters_press_buttons", "0");
		QBUILTIN(qb::cvar_set, QSTR(52692, "vr_monsters_press_buttons"), QSTR(53525, "0"));
		// cb.movedir = cbDir;
		Ent (cb).set (&qfields::movedir, cbDir);
		// float byMonster = cb.state;
		byMonster = E(cb)->state;
		// other = cw;
		G->other = Ent (cw);
		// button_touch_any();
		qc::button_touch_any();
		// float byFlung = cb.state;
		byFlung = E(cb)->state;
		// cw.owner = p;
		Ent (cw).set (&qfields::owner, Ent (p));
		// button_touch_any();
		qc::button_touch_any();
		// float byPlayer = cb.state;
		byPlayer = E(cb)->state;
		// self = cself;
		G->self = Ent (cself);
		// other = cother;
		G->other = Ent (cother);
		// cb.targetname = was;
		Ent (cb).set (&qfields::targetname, game::Str (was));
		// remove(cw);
		QBUILTIN(qb::remove, cw);
		// remove(cg);
		QBUILTIN(qb::remove, cg);
		// VR_ST_End(byMonster == STATE_BOTTOM && byFlung == STATE_BOTTOM && byPlayer != STATE_BOTTOM,
		t0 = (byMonster == G->TRUE_) && (byFlung == G->TRUE_);
		t0 = t0 && (byPlayer != G->TRUE_);
		// byMonster == STATE_BOTTOM ? "not pressed" : "PRESSED", byFlung == STATE_BOTTOM ? "not pressed" : "PRESSED",
		if (byMonster == G->TRUE_)
		{
			ternary_77528 = QSTR(58602, "not pressed");
		}
		else
		{
			ternary_77528 = QSTR(58606, "PRESSED");
		}
		if (byFlung == G->TRUE_)
		{
			ternary_77529 = QSTR(58602, "not pressed");
		}
		else
		{
			ternary_77529 = QSTR(58606, "PRESSED");
			// byPlayer != STATE_BOTTOM ? "pressed" : "NOT pressed"));
		}
		if (byPlayer != G->TRUE_)
		{
			ternary_77530 = QSTR(53513, "pressed");
		}
		else
		{
			ternary_77530 = QSTR(58607, "NOT pressed");
		}
		QBUILTIN(qb::sprintf, QSTR(58605, "a monster on it: %s; a weapon flung by none: %s; thrown by t..."), ternary_77528, ternary_77529, ternary_77530);
		qc::VR_ST_End(t0, QI(F(OFS_RETURN)));
		// return;
		return;
	}
	// if(vr_st_case == 14)
	if (G->vr_st_case == 14.0f)
	{
		// if(vr_st_step == 0)
		if (G->vr_st_step == 0.0f)
		{
			// vr_st_a = VR_ST_Grunt(VR_ST_At(200, 70, 0), FALSE);
			QSETV(OFS_PARM0, qc::VR_ST_At(200.0f, 70.0f, 0.0f));
			F(OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL(268602, 2, qct::VR_ST_Grunt);
			G->vr_st_a = Ent (I(OFS_RETURN));
			// vr_st_b = VR_ST_Grunt(VR_ST_At(200, -70, 0), FALSE);
			QSETV(OFS_PARM0, qc::VR_ST_At(200.0f, -70.0f, 0.0f));
			F(OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL(268610, 2, qct::VR_ST_Grunt);
			G->vr_st_b = Ent (I(OFS_RETURN));
			// VR_ST_Next(1);
			qc::VR_ST_Next(1.0f);
			// return;
			return;
		}
		// else if(vr_st_step == 1 && t > 0.5)
		if ((G->vr_st_step == 1.0f) && (t > 0.5f))
		{
			// if(!vr_st_b.vr_ag_prop)
			if (!E(G->vr_st_b)->vr_ag_prop)
			{
				// VR_ST_End(FALSE, "the second grunt holds no weapon");
				qc::VR_ST_End(G->cVR_OffHand, QSTR(58609, "the second grunt holds no weapon"));
				// return;
				return;
			}
			// VR_AG_WeaponLine(vr_st_b);
			qc::VR_AG_WeaponLine(G->vr_st_b.ofs ());
			// vector mid = (vr_ag_wa + vr_ag_wb) * 0.5;
			mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
			// vr_st_c = VR_ST_Make(item_rockets, "item_rockets", vr_st_a.origin + '0 0 200', 0);
			G->vr_st_c = Ent (qc::VR_ST_Make(G->item_rockets.num (), QSTR(51083, "item_rockets"), E(G->vr_st_a)->origin + glm::vec3(0.0f, 0.0f, 200.0f), 0.0f));
			// vr_st_n = 0;
			G->vr_st_n = 0.0f;
			// VR_ST_Next(3);
			qc::VR_ST_Next(3.0f);
			// return;
			return;
		}
		// else if(vr_st_step == 3 && t > 0.3)
		if ((G->vr_st_step == 3.0f) && (t > 0.300000012f))
		{
			// VR_AG_WeaponLine(vr_st_b);
			qc::VR_AG_WeaponLine(G->vr_st_b.ofs ());
			// vector mid2 = (vr_ag_wa + vr_ag_wb) * 0.5;
			mid2 = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
			// vector dir = normalize(mid2 - vr_st_a.origin);
			dir = qbi::normalize(mid2 - E(G->vr_st_a)->origin);
			// setorigin(vr_st_c, mid2 - dir * 60);
			QBUILTIN(qb::setorigin, G->vr_st_c, mid2 - (dir * 60.0f));
			// vr_st_c.owner = vr_st_a; // (thrown by the other grunt)
			Ent (G->vr_st_c).set (&qfields::owner, G->vr_st_a);
			// vr_st_c.flags = vr_st_c.flags - (vr_st_c.flags & FL_ONGROUND);
			t0 = E(G->vr_st_c)->flags - (float)((int)E(G->vr_st_c)->flags & (int)G->FL_ONGROUND_);
			Ent (G->vr_st_c).set (&qfields::flags, t0);
			// vr_st_c.velocity = dir * 900;
			Ent (G->vr_st_c).set (&qfields::velocity, dir * 900.0f);
			// VR_ST_Next(2);
			qc::VR_ST_Next(2.0f);
			// return;
			return;
		}
		// else if(vr_st_step == 2)
		if (G->vr_st_step == 2.0f)
		{
			// if(!vr_st_b.vr_ag_prop)
			if (!E(G->vr_st_b)->vr_ag_prop)
			{
				// VR_ST_End(vr_ag_last_try_by == vr_st_a, sprintf("disarmed by a box thrown by %s",
				t0 = G->vr_ag_last_try_by == G->vr_st_a;
				// vr_ag_last_try_by == vr_st_a ? "the other grunt (credited)" : "nobody credited"));
				if (G->vr_ag_last_try_by == G->vr_st_a)
				{
					ternary_77540 = QSTR(58611, "the other grunt (credited)");
				}
				else
				{
					ternary_77540 = QSTR(58612, "nobody credited");
				}
				QBUILTIN(qb::sprintf, QSTR(58610, "disarmed by a box thrown by %s"), ternary_77540);
				qc::VR_ST_End(t0, QI(F(OFS_RETURN)));
				// return;
				return;
			}
			// else if(t > 2)
			if (t > 2.0f)
			{
				// VR_ST_End(FALSE, "the thrown crate never knocked its weapon away");
				qc::VR_ST_End(G->cVR_OffHand, QSTR(58613, "the thrown crate never knocked its weapon away"));
			}
			// return;
		}
		return;
	}
	// if(vr_st_case == 13)
	if (G->vr_st_case == 13.0f)
	{
		// if(vr_st_step == 0)
		if (G->vr_st_step == 0.0f)
		{
			// vr_st_a = VR_ST_Grunt(VR_ST_At(160, 0, 0), TRUE);
			QSETV(OFS_PARM0, qc::VR_ST_At(160.0f, 0.0f, 0.0f));
			F(OFS_PARM1) = G->TRUE_;
			QCPP_CALL(268705, 2, qct::VR_ST_Grunt);
			G->vr_st_a = Ent (I(OFS_RETURN));
			// VR_Status_Ignite(vr_st_a, p);
			qc::VR_Status_Ignite(G->vr_st_a.ofs (), p);
			// float lit = (VR_Status(vr_st_a) & VR_STATUS_BURNING) && vr_st_a.burn_fire != world;
			F(OFS_RETURN) = qc::VR_Status(G->vr_st_a.ofs ());
			t0 = (float)((int)F(OFS_RETURN) & (int)G->TRUE_);
			t1 = QI(t0 != 0.0f);
			if (t1)
			{
				t1 = QI(E(G->vr_st_a)->burn_fire != G->world);
			}
			lit_77541 = t0 && QF(t1);
			// VR_Status_Douse(vr_st_a, "the status test");
			qc::VR_Status_Douse(G->vr_st_a.ofs (), QSTR(58614, "the status test"));
			// float out = !(VR_Status(vr_st_a) & VR_STATUS_BURNING) && vr_st_a.burn_fire == world;
			F(OFS_RETURN) = qc::VR_Status(G->vr_st_a.ofs ());
			t0 = !(float)((int)F(OFS_RETURN) & (int)G->TRUE_);
			if (QI(t0))
			{
				t1 = QI(E(G->vr_st_a)->burn_fire == G->world);
			}
			out = t0 && QF(t1);
			// float dry0 = !(VR_Status(vr_st_a) & VR_STATUS_WET) && !(VR_Status(p) & VR_STATUS_WET);
			F(OFS_RETURN) = qc::VR_Status(G->vr_st_a.ofs ());
			t0 = !(float)((int)F(OFS_RETURN) & (int)G->VR_ATT_DAGGER_);
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::VR_Status(p);
				t1 = QI(!(float)((int)F(OFS_RETURN) & (int)G->VR_ATT_DAGGER_));
			}
			dry0 = t0 && QF(t1);
			// VR_Status_Soak(vr_st_a, 1);
			qc::VR_Status_Soak(G->vr_st_a.ofs (), 1.0f);
			// VR_Status_Soak(p, 2);
			qc::VR_Status_Soak(p, 2.0f);
			// float wet = VR_Status_Wet(vr_st_a) == 1 && (VR_Status(p) & VR_STATUS_WET);
			t0 = qc::VR_Status_Wet(G->vr_st_a.ofs ()) == 1.0f;
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::VR_Status(p);
				t1 = QI((float)((int)F(OFS_RETURN) & (int)G->VR_ATT_DAGGER_));
			}
			wet = t0 && QF(t1);
			// if(!(lit && out && dry0 && wet))
			if (!(((lit_77541 && out) && dry0) && wet))
			{
				// VR_ST_End(FALSE, sprintf("lit %g, doused %g, dry at first %g, soaked %g", lit, out, dry0, wet));
				QBUILTIN(qb::sprintf, QSTR(58615, "lit %g, doused %g, dry at first %g, soaked %g"), lit_77541, out, dry0, wet);
				qc::VR_ST_End(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// return;
				return;
			}
			// vr_st_n = cvar_hget(cvarh_vr_wounds_wet_time);
			G->vr_st_n = qbi::cvar_hget(G->cvarh_vr_wounds_wet_time);
			// cvar_set("vr_wounds_wet_time", "0.4");
			QBUILTIN(qb::cvar_set, QSTR(53424, "vr_wounds_wet_time"), QSTR(58616, "0.4"));
			// VR_ST_Next(1);
			qc::VR_ST_Next(1.0f);
			// return;
			return;
		}
		// else if(t > 0.5)
		if (t > 0.5f)
		{
			// float left = VR_Status_Wet(vr_st_a) + VR_Status_Wet(p);
			F(OFS_RETURN) = qc::VR_Status_Wet(G->vr_st_a.ofs ());
			t0 = F(OFS_RETURN);
			left = t0 + qc::VR_Status_Wet(p);
			// cvar_set("vr_wounds_wet_time", ftos(vr_st_n));
			QBUILTIN(qb::ftos, G->vr_st_n);
			QBUILTIN(qb::cvar_set, QSTR(53424, "vr_wounds_wet_time"), F(OFS_RETURN));
			// VR_ST_End(left == 0, sprintf("lit, doused, soaked; dried after 0.5 s of 0.4: wetness left %g", left));
			t0 = left == 0.0f;
			QBUILTIN(qb::sprintf, QSTR(58617, "lit, doused, soaked; dried after 0.5 s of 0.4: wetness left ..."), left);
			qc::VR_ST_End(t0, QI(F(OFS_RETURN)));
		}
		// return;
		return;
	}
	// if(vr_st_case == 16)
	if (G->vr_st_case == 16.0f)
	{
		// if(vr_st_step == 0)
		if (G->vr_st_step == 0.0f)
		{
			// vr_st_a = VR_ST_Grunt(VR_ST_At(200, 60, 0), TRUE);
			QSETV(OFS_PARM0, qc::VR_ST_At(200.0f, 60.0f, 0.0f));
			F(OFS_PARM1) = G->TRUE_;
			QCPP_CALL(268808, 2, qct::VR_ST_Grunt);
			G->vr_st_a = Ent (I(OFS_RETURN));
			// vr_st_b = VR_ST_Grunt(VR_ST_At(200, -60, 0), TRUE);
			QSETV(OFS_PARM0, qc::VR_ST_At(200.0f, -60.0f, 0.0f));
			F(OFS_PARM1) = G->TRUE_;
			QCPP_CALL(268816, 2, qct::VR_ST_Grunt);
			G->vr_st_b = Ent (I(OFS_RETURN));
			// vr_st_a.health = vr_st_b.health = vr_st_a.max_health = vr_st_b.max_health = 100; // (alive after the hit: its chance is rolled)
			Ent (G->vr_st_b).set (&qfields::max_health, 100.0f);
			Ent (G->vr_st_a).set (&qfields::max_health, 100.0f);
			Ent (G->vr_st_b).set (&qfields::health, 100.0f);
			Ent (G->vr_st_a).set (&qfields::health, 100.0f);
			// vr_st_a.vr_hst_last_chance = vr_st_b.vr_hst_last_chance = -1;
			Ent (G->vr_st_b).set (&qfields::vr_hst_last_chance, -1.0f);
			Ent (G->vr_st_a).set (&qfields::vr_hst_last_chance, -1.0f);
			// vr_st_c = VR_ST_Make(vr_crate, "vr_crate", vr_st_a.origin + '0 0 120', 0); // dropped: no hand, no owner
			G->vr_st_c = Ent (qc::VR_ST_Make(G->vr_crate.num (), QSTR(55168, "vr_crate"), E(G->vr_st_a)->origin + glm::vec3(0.0f, 0.0f, 120.0f), 0.0f));
			// vr_st_d = VR_ST_Make(vr_crate, "vr_crate", vr_st_b.origin + '0 0 120', 0); // let go of by your hand
			G->vr_st_d = Ent (qc::VR_ST_Make(G->vr_crate.num (), QSTR(55168, "vr_crate"), E(G->vr_st_b)->origin + glm::vec3(0.0f, 0.0f, 120.0f), 0.0f));
			// vr_st_d.carry_letgo = p;
			Ent (G->vr_st_d).set (&qfields::carry_letgo, Ent (p));
			// vr_st_d.carry_letgo_time = time;
			Ent (G->vr_st_d).set (&qfields::carry_letgo_time, G->time);
			// vr_st_c.flags = vr_st_c.flags - (vr_st_c.flags & FL_ONGROUND);
			t0 = E(G->vr_st_c)->flags - (float)((int)E(G->vr_st_c)->flags & (int)G->FL_ONGROUND_);
			Ent (G->vr_st_c).set (&qfields::flags, t0);
			// vr_st_d.flags = vr_st_d.flags - (vr_st_d.flags & FL_ONGROUND);
			t0 = E(G->vr_st_d)->flags - (float)((int)E(G->vr_st_d)->flags & (int)G->FL_ONGROUND_);
			Ent (G->vr_st_d).set (&qfields::flags, t0);
			// VR_ST_Next(1);
			qc::VR_ST_Next(1.0f);
			// return;
			return;
		}
		// else if(vr_st_step == 1)
		if (G->vr_st_step == 1.0f)
		{
			// if(t > 0.3)
			if (!(t > 0.300000012f)) goto s268911;
			// vr_st_d.carry_letgo_time = time;
			Ent (G->vr_st_d).set (&qfields::carry_letgo_time, G->time);
			// setorigin(vr_st_c, vr_st_a.origin + '0 0 120');
			QBUILTIN(qb::setorigin, G->vr_st_c, E(G->vr_st_a)->origin + glm::vec3(0.0f, 0.0f, 120.0f));
			// setorigin(vr_st_d, vr_st_b.origin + '0 0 120');
			QBUILTIN(qb::setorigin, G->vr_st_d, E(G->vr_st_b)->origin + glm::vec3(0.0f, 0.0f, 120.0f));
			// vr_st_c.velocity = vr_st_d.velocity = '0 0 -250';
			Ent (G->vr_st_d).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, -250.0f));
			Ent (G->vr_st_c).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, -250.0f));
			// VR_ST_Next(2);
			qc::VR_ST_Next(2.0f);
			// return;
			return;
		}
		// float ca = vr_st_a.vr_hst_last_chance;
		ca = E(G->vr_st_a)->vr_hst_last_chance;
		// float cb = vr_st_b.vr_hst_last_chance;
		cb_77547 = E(G->vr_st_b)->vr_hst_last_chance;
		// if((ca >= 0 && cb >= 0) || t > 3)
		t0 = (ca >= 0.0f) && (cb_77547 >= 0.0f);
		if (t0 || (t > 3.0f))
		{
			// VR_ST_End(ca > 0 && cb > 0 && fabs(ca - cb) < 0.01, sprintf("the dropped crate's stagger chance %.3f, the one let go of by your hand %.3f",
			t1 = QI(cb_77547 > 0.0f);
			t0 = (ca > 0.0f) && QF(t1);
			if (QI(t0))
			{
				t1 = QI(qbi::fabs(ca - cb_77547) < 0.00999999978f);
			}
			t0 = t0 && QF(t1);
			// ca, cb));
			QBUILTIN(qb::sprintf, QSTR(58621, "the dropped crate's stagger chance %.3f, the one let go of b..."), ca, cb_77547);
			qc::VR_ST_End(t0, QI(F(OFS_RETURN)));
		}
		// return;
s268911:
		return;
	}
	// if(vr_st_case == 15)
	if (G->vr_st_case == 15.0f)
	{
		// if(vr_st_step == 0)
		if (G->vr_st_step == 0.0f)
		{
			// vr_st_a = VR_ST_Grunt(VR_ST_At(220, 0, 0), TRUE);
			QSETV(OFS_PARM0, qc::VR_ST_At(220.0f, 0.0f, 0.0f));
			F(OFS_PARM1) = G->TRUE_;
			QCPP_CALL(268922, 2, qct::VR_ST_Grunt);
			G->vr_st_a = Ent (I(OFS_RETURN));
			// vr_st_b = VR_ST_Make(light_torch_small_walltorch, "light_torch_small_walltorch", VR_ST_At(300, 0, 6), 0);
			QSETV(OFS_RETURN, qc::VR_ST_At(300.0f, 0.0f, 6.0f));
			G->vr_st_b = Ent (qc::VR_ST_Make(G->light_torch_small_walltorch.num (), QSTR(55270, "light_torch_small_walltorch"), QV(OFS_RETURN), 0.0f));
			// vr_st_c = VR_ST_Make(vr_crate, "vr_crate", VR_ST_At(350, 0, 0), 1);
			QSETV(OFS_RETURN, qc::VR_ST_At(350.0f, 0.0f, 0.0f));
			G->vr_st_c = Ent (qc::VR_ST_Make(G->vr_crate.num (), QSTR(55168, "vr_crate"), QV(OFS_RETURN), 1.0f));
			// vr_st_d = VR_ST_Make(vr_crate, "vr_crate", VR_ST_At(392, 0, 0), 1);
			QSETV(OFS_RETURN, qc::VR_ST_At(392.0f, 0.0f, 0.0f));
			G->vr_st_d = Ent (qc::VR_ST_Make(G->vr_crate.num (), QSTR(55168, "vr_crate"), QV(OFS_RETURN), 1.0f));
			// VR_ST_Next(1);
			qc::VR_ST_Next(1.0f);
			// return;
			return;
		}
		// else if(vr_st_step == 1 && t > 0.3)
		t1 = QI(t > 0.300000012f);
		if ((G->vr_st_step == 1.0f) && QF(t1))
		{
			// vr_mount_last_by = world;
			G->vr_mount_last_by = G->world;
			// entity bl = spawn();
			bl = QBUILTINI(qb::spawn);
			// setorigin(bl, VR_ST_At(185, 0, -8));
			QSETV(OFS_RETURN, qc::VR_ST_At(185.0f, 0.0f, -8.0f));
			QBUILTIN(qb::setorigin, bl, QV(OFS_RETURN));
			// float td = vr_st_b.takedamage;
			td = E(G->vr_st_b)->takedamage;
			// vr_st_b.takedamage = DAMAGE_NO;
			Ent (G->vr_st_b).set (&qfields::takedamage, 0.0f);
			// T_RadiusDamage(bl, p, 120, world);
			qc::T_RadiusDamage(bl, p, 120.0f, G->world.ofs ());
			// vr_st_b.takedamage = td;
			Ent (G->vr_st_b).set (&qfields::takedamage, td);
			// remove(bl);
			QBUILTIN(qb::remove, bl);
			// VR_ST_Next(3);
			qc::VR_ST_Next(3.0f);
			// return;
			return;
		}
		// else if(vr_st_step == 3)
		if (G->vr_st_step == 3.0f)
		{
			// if(time >= vr_st_n)
			if (G->time >= G->vr_st_n)
			{
				// vr_st_n = time + 0.1;
				G->vr_st_n = G->time + 0.100000001f;
				// isragdoll(vr_st_a), vr_st_b.origin));
				QBUILTIN(qb::isragdoll, G->vr_st_a);
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58624, "systems_test: 15: at %.2f s the body at %v (ragdoll %g), the..."), t, E(G->vr_st_a)->origin, F(OFS_RETURN), E(G->vr_st_b)->origin));
			}
			// if(vr_st_b.wt_state != 0)
			if (E(G->vr_st_b)->wt_state != 0.0f)
			{
				// if(vr_mount_last_by == world || vr_mount_last_by.classname != vr_st_a.classname) // (the corpse: its ragdoll's entity)
				t0 = G->vr_mount_last_by == G->world;
				if (!QI(t0))
				{
					t1 = QI(QCPP_SNE(E(G->vr_mount_last_by)->classname, E(G->vr_st_a)->classname));
				}
				if (t0 || QF(t1))
				{
					// vr_mount_last_by == world ? "the blast" : vtos(vr_mount_last_by.origin)));
					if (G->vr_mount_last_by == G->world)
					{
						ternary_77550 = QSTR(58626, "the blast");
					}
					else
					{
						ternary_77550 = QBUILTINI(qb::vtos, E(G->vr_mount_last_by)->origin);
					}
					QBUILTIN(qb::sprintf, QSTR(58625, "the torch was knocked off by %s, not the flung corpse"), ternary_77550);
					qc::VR_ST_End(G->cVR_OffHand, QI(F(OFS_RETURN)));
					// dprint(sprintf("systems_test: 15: the corpse %s, the torch %s\n", vtos(vr_st_a.origin), vtos(vr_st_b.origin)));
					QBUILTIN(qb::vtos, E(G->vr_st_a)->origin);
					t0 = F(OFS_RETURN);
					QBUILTIN(qb::vtos, E(G->vr_st_b)->origin);
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58627, "systems_test: 15: the corpse %s, the torch %s\n"), t0, F(OFS_RETURN)));
					// return;
					return;
				}
				// dprint(sprintf("systems_test: 15: the flung corpse knocked the torch off after %.2f s\n", t));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58628, "systems_test: 15: the flung corpse knocked the torch off aft..."), t));
				// VR_ST_Next(4);
				qc::VR_ST_Next(4.0f);
				// else if(t > 4)
				goto s269077;
			}
			if (!(t > 4.0f)) goto s269077;
			// VR_ST_End(FALSE, sprintf("the blast's body never knocked the torch off (corpse at %v, torch at %v)", vr_st_a.origin, vr_st_b.origin));
			QBUILTIN(qb::sprintf, QSTR(58629, "the blast's body never knocked the torch off (corpse at %v, ..."), E(G->vr_st_a)->origin, E(G->vr_st_b)->origin);
			qc::VR_ST_End(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// return;
			return;
		}
		// else if(vr_st_c.burn_fire != world || vr_st_d.burn_fire != world)
		t0 = E(G->vr_st_c)->burn_fire != G->world;
		if (!QI(t0))
		{
			t1 = QI(E(G->vr_st_d)->burn_fire != G->world);
		}
		if (t0 || QF(t1))
		{
			// VR_ST_End(TRUE, sprintf("the fallen torch lit a crate after %.1f s", t));
			QBUILTIN(qb::sprintf, QSTR(58630, "the fallen torch lit a crate after %.1f s"), t);
			qc::VR_ST_End(G->TRUE_, QI(F(OFS_RETURN)));
			// return;
			return;
		}
		// else if(t > 8)
		if (t > 8.0f)
		{
			// VR_ST_End(FALSE, sprintf("the torch (lit %g, at %v) lit no crate", vr_st_b.wt_fire, vr_st_b.origin));
			QBUILTIN(qb::sprintf, QSTR(58631, "the torch (lit %g, at %v) lit no crate"), E(G->vr_st_b)->wt_fire, E(G->vr_st_b)->origin);
			qc::VR_ST_End(G->cVR_OffHand, QI(F(OFS_RETURN)));
		}
		// return;
s269077:
		return;
	}
	// };
}

// vr_systems_test.qc:434
void VR_SysTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SysTest_Frame, 2);
	float ask;
	// if(vr_st_case)
	if (G->vr_st_case != 0.0f)
	{
		// VR_ST_Run();
		qc::VR_ST_Run();
	}
	qc::VR_CrucTest_Frame(); // (vr_crucified_test.cpp: 19-20's frames)
	qc::VR_MagMomTest_Frame(); // (vr_magmom_test.cpp: 21's frames)
	qc::VR_EmbedGhostTest_Frame(); // (vr_embedghost_test.cpp: 22's frames)
	qc::VR_AiHearTest_Frame(); // (vr_aihear_test.cpp: 31-32's frames)
	qc::VR_PropBayonetTest_Frame(); // (vr_propbayonet_test.cpp: 23's frames)
	// float ask = cvar_hget(cvarh_vr_systems_test);
	ask = qbi::cvar_hget(G->cvarh_vr_systems_test);
	// if(!ask)
	if (!QI(ask))
	{
		// return;
		return;
	}
	// cvar_set("vr_systems_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(53264, "vr_systems_test"), QSTR(53525, "0"));
	// if(ask == 1)
	if (ask == 1.0f)
	{
		// VR_SysTest_MatDump();
		qc::VR_SysTest_MatDump();
	}
	// if(ask == 18) // Hipnotic's func_clock (hip_clock_test.cpp: synchronous, its own verdict)
	if (ask == 18.0f)
	{
		qc::HipClock_Test();
	}
	// if(ask == 19) // a crucified zombie shot off its wall (vr_crucified_test.cpp, in start)
	if (ask == 19.0f)
	{
		qc::VR_CrucTest_Start(19.0f);
	}
	// if(ask == 20) // one struck off by a thrown crate
	if (ask == 20.0f)
	{
		qc::VR_CrucTest_Start(20.0f);
	}
	// if(ask == 21) // a magazine let out while running carries his motion, flat and VR (vr_magmom_test.cpp, any map)
	if (ask == 21.0f)
	{
		qc::VR_MagMomTest_Start();
	}
	// if(ask == 22) // every bayonet gun stuck in a grunt, its eject pressed and let go of: no ghost gun in the hand (vr_embedghost_test.cpp)
	if (ask == 22.0f)
	{
		qc::VR_EmbedGhostTest_Start();
	}
	// if(ask == 31) // who hears a shot: the map's own monsters, a spot each, dark (vr_aihear_test.cpp)
	if (ask == 31.0f)
	{
		qc::VR_AiHearTest_Start(31.0f);
	}
	// if(ask == 32) // allies seen hit, spotting or alerted: two grunts ahead (vr_aihear_test.cpp)
	if (ask == 32.0f)
	{
		qc::VR_AiHearTest_Start(32.0f);
	}
	// if(ask == 23) // propbayonet: a bayonet gun held off its grip stabs in and sticks, never fires stuck (vr_propbayonet_test.cpp)
	if (ask == 23.0f)
	{
		qc::VR_PropBayonetTest_Start();
	}
	// if(ask >= 10 && ask <= 17)
	if ((ask >= 10.0f) && (ask <= 17.0f))
	{
		// VR_Test_Begin("systems_test");
		qc::VR_Test_Begin(QSTR(58632, "systems_test"));
		// vr_st_case = ask;
		G->vr_st_case = ask;
		// VR_ST_Next(0);
		qc::VR_ST_Next(0.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SysTest_MatLine ()
{
	float *const qg = qcvm->globals;
	qc::VR_SysTest_MatLine (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_SysTest_MatDump ()
{
	float *const qg = qcvm->globals;
	qc::VR_SysTest_MatDump ();
	QCPP_DONEG();
}
void VR_ST_At ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ST_At (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_ST_Make ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ST_Make (I(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
void VR_ST_Grunt ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ST_Grunt (QV(OFS_PARM0), F(OFS_PARM1));
}
void VR_ST_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_ST_End (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ST_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_ST_Next (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ST_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_ST_Run ();
	QCPP_DONEG();
}
void VR_SysTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_SysTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
