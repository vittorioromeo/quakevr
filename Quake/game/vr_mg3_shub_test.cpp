// vr_mg3_shub_test.cpp -- the game code of QuakeC's vr_mg3_shub_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_mg3_shub.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/orig_mon_zombie.h"
#include "decls/vr.h"
#include "decls/vr_grapple.h"
#include "gview/vr_mg3_shub_test.h"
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
constexpr int targetname = 91;
constexpr int enemy = 75;
constexpr int flags = 76;
constexpr int nextthink = 46;
constexpr int origin_z = 12;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int strcat = 9630;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int remove = 14;
constexpr int traceline = 15;
constexpr int pointcontents = 36;
constexpr int cvar_set = 49;
constexpr int nextent = 41;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_ST_Total = 9277;
constexpr int MG3_ST_TargetUse = 9278;
constexpr int MG3_ST_Count = 9279;
constexpr int MG3_ST_Report = 9280;
constexpr int MG3_ST_Shub = 9281;
constexpr int MG3_ST_Wake = 9282;
constexpr int MG3_ST_KillChildren = 9283;
constexpr int MG3_ST_Attacks = 9284;
constexpr int MG3_ST_Mark = 9285;
constexpr int MG3_ST_Made = 9286;
constexpr int MG3_ST_MadeStr = 9287;
constexpr int MG3_ST_PhaseStep = 9288;
constexpr int MG3_ST_EndStep = 9289;
constexpr int MG3_ST_SZombies = 9290;
constexpr int MG3_ST_ZombieStep = 9291;
constexpr int MG3_ST_DummyStep = 9292;
constexpr int MG3_ShubTestFrame = 9293;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg3_shub_test.qc:25
void MG3_ST_Total ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Total, 4);
	// dprint(sprintf("mg3shubtest: total %g/%g\n", vr_test_pass, vr_test_fail));
	I(OFS_PARM0) = QSTR(63463, "mg3shubtest: total %g/%g\n");
	F(OFS_PARM1) = G->vr_test_pass;
	F(OFS_PARM2) = G->vr_test_fail;
	QCPP_BUILTIN(411751, 3, 65); // sprintf
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_BUILTIN(411753, 1, 22); // dprint
	// mg3st_step = 0;
	G->mg3st_step = 0.0f;
	// };
}

// vr_mg3_shub_test.qc:30
void MG3_ST_TargetUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_TargetUse, 2);
	// void() MG3_ST_TargetUse = { mg3st_used = mg3st_used + 1; };
	G->mg3st_used = G->mg3st_used + 1.0f;
}

// vr_mg3_shub_test.qc:34
float MG3_ST_Count (int xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Count, 6);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// mg3st_n2 = 0;
	G->mg3st_n2 = 0.0f;
	// entity e = find(world, classname, xClass);
	e = QBUILTINI(qb::find, G->world, fld::classname, xClass);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// n++;
		n = n + 1.0f;
		// if(e.health > 0) mg3st_n2++;
		if (E(e)->health > 0.0f)
		{
			G->mg3st_n2 = G->mg3st_n2 + 1.0f;
		}
		// e = find(e, classname, xClass);
		e = QBUILTINI(qb::find, e, fld::classname, xClass);
	}
	// }
	// return n;
	return n;
}

// vr_mg3_shub_test.qc:48
void MG3_ST_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Report, 4);
	float spawns, pillars, zombies, kids, eyes, t0;
	int m, e, sunk;
	// entity m = find(world, classname, "monster_oldone_new");
	m = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53860, "monster_oldone_new"));
	// dprint(sprintf("mg3shubtest: report map %s campaign %g skill %g data %g\n", mapname, cvar_hget(cvarh_vr_campaign), skill, MG3_Shub_Available()));
	t0 = qbi::cvar_hget(G->cvarh_vr_campaign);
	F(OFS_RETURN) = qc::MG3_Shub_Available();
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63464, "mg3shubtest: report map %s campaign %g skill %g data %g\n"), G->mapname, t0, G->skill, F(OFS_RETURN)));
	// dprint(sprintf("mg3shubtest: shub %g phase %g health %g/%g immune %g free %g at %v\n", m != world, m.mg3_shub_phase,
	// m.health, m.max_health, m.mg3_shub_immune, m.mg3_shub_free, m.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63465, "mg3shubtest: shub %g phase %g health %g/%g immune %g free %g..."), float(m != G->world.ofs ()), E(m)->mg3_shub_phase, E(m)->health, E(m)->max_health, E(m)->mg3_shub_immune, E(m)->mg3_shub_free, E(m)->origin));
	// float spawns = MG3_ST_Count("info_szombie_spawn");
	spawns = qc::MG3_ST_Count(QSTR(63461, "info_szombie_spawn"));
	// float pillars = MG3_ST_Count("func_breakable");
	pillars = qc::MG3_ST_Count(QSTR(63466, "func_breakable"));
	// float zombies = 0;
	zombies = 0.0f;
	// entity e = find(world, classname, "monster_zombie");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53635, "monster_zombie"));
	// while(e) { if(MG3_SZombie_Is(e)) zombies++; e = find(e, classname, "monster_zombie"); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		t0 = qc::MG3_SZombie_Is(e) != 0.0f;
		if (QI(t0))
		{
			zombies = zombies + 1.0f;
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53635, "monster_zombie"));
	}
	// float kids = MG3_ST_Count("oldnew_child");
	kids = qc::MG3_ST_Count(QSTR(62059, "oldnew_child"));
	// float eyes = MG3_ST_Count("oldnew_eye");
	eyes = qc::MG3_ST_Count(QSTR(63134, "oldnew_eye"));
	// spawns, pillars, zombies, kids, eyes, killed_monsters, total_monsters));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63467, "mg3shubtest: szombie spawns %g, pillars %g, shub zombies %g,..."), spawns, pillars, zombies, kids, eyes, G->killed_monsters, G->total_monsters));
	// string sunk = "";
	sunk = QSTR(53425, "");
	// e = find(world, classname, "func_breakable");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63466, "func_breakable"));
	// while(e) { sunk = strcat(sunk, sprintf(" %g", -e.origin_z)); e = find(e, classname, "func_breakable"); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		QBUILTIN(qb::sprintf, QSTR(63468, " %g"), 0.0f - E(e)->origin.z);
		sunk = QBUILTINI(qb::strcat, sunk, F(OFS_RETURN));
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(63466, "func_breakable"));
	}
	// if(pillars) dprint(sprintf("mg3shubtest: pillars sunk by:%s\n", sunk));
	if (pillars != 0.0f)
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63469, "mg3shubtest: pillars sunk by:%s\n"), sunk));
	}
	// };
}

// vr_mg3_shub_test.qc:70
int MG3_ST_Shub (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Shub, 4);
	int m, dest;
	// entity m = find(world, classname, "monster_oldone_new");
	m = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53860, "monster_oldone_new"));
	// if(m)
	if (m)
	{
		// entity dest = find(world, targetname, "tele1");
		dest = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(63470, "tele1"));
		// if(dest)
		if (dest)
		{
			// setorigin(p, dest.origin);
			QBUILTIN(qb::setorigin, p, E(dest)->origin);
			// p.angles = dest.angles;
			Ent (p).set (&qfields::angles, E(dest)->angles);
			// p.fixangle = TRUE;
			Ent (p).set (&qfields::fixangle, G->TRUE_);
		}
		// return m;
		return m;
	}
	// makevectors('0 1 0' * p.v_angle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_angle.y);
	// return VR_Test_Spawn(p, 60, p.origin + v_forward * 450, -1);
	return qc::VR_Test_Spawn(p, 60.0f, E(p)->origin + (G->v_forward * 450.0f), -1.0f);
}

// vr_mg3_shub_test.qc:89
void MG3_ST_Wake (int e, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Wake, 5);
	int oldself;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = e;
	G->self = Ent (e);
	// self.enemy = p;
	game::self ().set (&qfields::enemy, Ent (p));
	// FoundTarget();
	qc::FoundTarget();
	// self = oldself;
	G->self = Ent (oldself);
	// };
}

// vr_mg3_shub_test.qc:99
float MG3_ST_KillChildren (int p, float spend)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_KillChildren, 5);
	float n, t0, t1;
	int e, nx, nx2;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "oldnew_child");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62059, "oldnew_child"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity nx = find(e, classname, "oldnew_child");
		nx = QBUILTINI(qb::find, e, fld::classname, QSTR(62059, "oldnew_child"));
		// if(e.takedamage && e.health > 0)
		t0 = E(e)->takedamage;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// if(spend) { e.count = 72; spend = FALSE; }
			if (spend != 0.0f)
			{
				Ent (e).set (&qfields::count, 72.0f);
				spend = G->cVR_OffHand;
				// else { T_Damage(e, p, p, 500); n++; }
			}
			else
			{
				qc::T_Damage(e, p, p, 500.0f);
				n = n + 1.0f;
				// e = nx;
			}
		}
		e = nx;
	}
	// }
	// e = find(world, classname, "oldnew_eye");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63134, "oldnew_eye"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity nx2 = find(e, classname, "oldnew_eye");
		nx2 = QBUILTINI(qb::find, e, fld::classname, QSTR(63134, "oldnew_eye"));
		// T_Damage(e, p, p, 500);
		qc::T_Damage(e, p, p, 500.0f);
		// n++;
		n = n + 1.0f;
		// e = nx2;
		e = nx2;
	}
	// }
	// return n;
	return n;
}

// vr_mg3_shub_test.qc:125
void MG3_ST_Attacks (float phase, float n)
{
	const FnFrame frame (fnum::MG3_ST_Attacks, 4);
	const Ent self = game::self ();
	// self.mg3_shub_phase = phase;
	self.set (&qfields::mg3_shub_phase, phase);
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// while(n > 0)
	for (;;)
	{
		frame.loop (2);
		if (!(n > 0.0f)) break;
		// self.cnt = 0;
		self.set (&qfields::cnt, 0.0f);
		// oldnew_attack();
		qc::oldnew_attack();
		// n--;
		n = n + -1.0f;
	}
	// }
	// };
}

// vr_mg3_shub_test.qc:137
void MG3_ST_Mark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Mark, 6);
	// void() MG3_ST_Mark = { mg3st_c1 = mg3_shub_spammers; mg3st_c2 = mg3_shub_swipers; mg3st_c3 = mg3_shub_vortices; mg3st_c4 = mg3_shub_blasters; mg3st_c5 = mg3_shu
	G->mg3st_c1 = G->mg3_shub_spammers;
	G->mg3st_c2 = G->mg3_shub_swipers;
	G->mg3st_c3 = G->mg3_shub_vortices;
	G->mg3st_c4 = G->mg3_shub_blasters;
	G->mg3st_c5 = G->mg3_shub_eyes;
}

// vr_mg3_shub_test.qc:139
float MG3_ST_Made (float a, float b, float c, float d, float e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Made, 3);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float t0;
	// return mg3_shub_spammers - mg3st_c1 == a && mg3_shub_swipers - mg3st_c2 == b && mg3_shub_vortices - mg3st_c3 == c &&
	t0 = (G->mg3_shub_spammers - G->mg3st_c1) == a;
	if (QI(t0))
	{
		t1 = (G->mg3_shub_swipers - G->mg3st_c2) == b;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = (G->mg3_shub_vortices - G->mg3st_c3) == c;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// mg3_shub_blasters - mg3st_c4 == d && mg3_shub_eyes - mg3st_c5 == e;
		t1 = (G->mg3_shub_blasters - G->mg3st_c4) == d;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = (G->mg3_shub_eyes - G->mg3st_c5) == e;
	}
	return t0 && t1;
}

// vr_mg3_shub_test.qc:144
int MG3_ST_MadeStr ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_MadeStr, 12);
	// return sprintf("spammers %g swipers %g vortices %g blasters %g seekers %g", mg3_shub_spammers - mg3st_c1,
	// mg3_shub_swipers - mg3st_c2, mg3_shub_vortices - mg3st_c3, mg3_shub_blasters - mg3st_c4, mg3_shub_eyes - mg3st_c5);
	return QBUILTINI(qb::sprintf, QSTR(63471, "spammers %g swipers %g vortices %g blasters %g seekers %g"), G->mg3_shub_spammers - G->mg3st_c1, G->mg3_shub_swipers - G->mg3st_c2, G->mg3_shub_vortices - G->mg3st_c3, G->mg3_shub_blasters - G->mg3st_c4, G->mg3_shub_eyes - G->mg3st_c5);
}

// vr_mg3_shub_test.qc:150
void MG3_ST_PhaseStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_PhaseStep, 4);
	float want, hp, c, expect, spammers, swipers, left, inflight, t0;
	int t1 = I(86387); // (read before written on a path: the VM's slot)
	int p, m, oldself, t, e;
	glm::vec3 o;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity m = mg3st_m;
	m = G->mg3st_m.ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// if(mg3st_step == 1)
	if (G->mg3st_step == 1.0f)
	{
		// VR_Test_Begin("mg3shubtest");
		qc::VR_Test_Begin(QSTR(63472, "mg3shubtest"));
		// p.flags = p.flags | FL_GODMODE;
		t1 = QCPP_ADDRESS(p, fld::flags, 412034);
		QCPP_STOREP(t1, QI((float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
		// mg3st_t = total_monsters;
		G->mg3st_t = G->total_monsters;
		// m = mg3st_m = MG3_ST_Shub(p);
		I(OFS_RETURN) = qc::MG3_ST_Shub(p);
		G->mg3st_m = Ent (I(OFS_RETURN));
		m = I(OFS_RETURN);
		// VR_Test_Check(m.classname == "monster_oldone_new" && m.model == "progs/oldone.mdl" && m.health == 12000 &&
		t0 = QCPP_SEQ(E(m)->classname, QSTR(53860, "monster_oldone_new"));
		if (QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(m)->model, QSTR(62020, "progs/oldone.mdl")));
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(m)->health == 12000.0f);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			// m.max_health == 12000 && m.mg3_shub_phase == 0 && (m.flags & FL_MONSTER),
			t1 = QI(E(m)->max_health == 12000.0f);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(m)->mg3_shub_phase == 0.0f);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI((float)((int)E(m)->flags & (int)G->FL_MONSTER_));
		}
		t0 = t0 && QF(t1);
		// sprintf("Shub: her model, 12000 health, the prelude (%s %s %g, free %g)", m.classname, m.model, m.health, m.mg3_shub_free));
		QBUILTIN(qb::sprintf, QSTR(63473, "Shub: her model, 12000 health, the prelude (%s %s %g, free %..."), E(m)->classname.bits (), E(m)->model.bits (), E(m)->health, E(m)->mg3_shub_free);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_Grapple_MonsterMass(m) == 10000, sprintf("10000 kg to the grapple (%g)", VR_Grapple_MonsterMass(m)));
		t0 = qc::VR_Grapple_MonsterMass(m) == 10000.0f;
		F(OFS_RETURN) = qc::VR_Grapple_MonsterMass(m);
		QBUILTIN(qb::sprintf, QSTR(63474, "10000 kg to the grapple (%g)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// entity t = find(world, targetname, "mg3st_target");
		t = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(63475, "mg3st_target"));
		// if(!t) { t = spawn(); t.targetname = "mg3st_target"; t.use = MG3_ST_TargetUse; }
		if (!t)
		{
			t = QBUILTINI(qb::spawn);
			Ent (t).set (&qfields::targetname, game::Str (QSTR(63475, "mg3st_target")));
			Ent (t).set (&qfields::use, G->MG3_ST_TargetUse);
		}
		// m.wave1 = "mg3st_target";
		Ent (m).set (&qfields::wave1, game::Str (QSTR(63475, "mg3st_target")));
		// m.wave2 = "mg3st_target";
		Ent (m).set (&qfields::wave2, game::Str (QSTR(63475, "mg3st_target")));
		// mg3st_used = 0;
		G->mg3st_used = 0.0f;
		// MG3_ST_Wake(m, p);
		qc::MG3_ST_Wake(m, p);
		// mg3st_step = 2; mg3st_next = time + 0.3;
		G->mg3st_step = 2.0f;
		G->mg3st_next = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(mg3st_step == 2)
	if (G->mg3st_step == 2.0f)
	{
		// VR_Test_Check(m.enemy == p && m.think != oldnew_idle1, "awake: facing you");
		t0 = E(m)->enemy.ofs () == p;
		if (QI(t0))
		{
			t1 = QI(E(m)->think != G->oldnew_idle1);
		}
		qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(63476, "awake: facing you"));
		// vector o = m.origin;
		o = E(m)->origin;
		// VR_Push(m, '1 0 0', 700, 200);
		qc::VR_Push(m, glm::vec3(1.0f, 0.0f, 0.0f), 700.0f, 200.0f);
		// VR_Test_Check(m.velocity == '0 0 0' && m.origin == o, "no shove moves her");
		t0 = qveq(E(m)->velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		if (QI(t0))
		{
			t1 = QI(qveq(E(m)->origin, o));
		}
		qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(63477, "no shove moves her"));
		// mg3st_n = mg3_shub_eyes;
		G->mg3st_n = G->mg3_shub_eyes;
		// T_Damage(m, p, p, 10);
		qc::T_Damage(m, p, p, 10.0f);
		// VR_Test_Check(m.mg3_shub_phase == 1 && m.mg3_shub_immune && m.health == 11990,
		t1 = QI(E(m)->mg3_shub_immune);
		t0 = (E(m)->mg3_shub_phase == 1.0f) && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(m)->health == 11990.0f);
		}
		t0 = t0 && QF(t1);
		// sprintf("her first wound: phase 1, thrashing, immune (phase %g health %g)", m.mg3_shub_phase, m.health));
		QBUILTIN(qb::sprintf, QSTR(63479, "her first wound: phase 1, thrashing, immune (phase %g health..."), E(m)->mg3_shub_phase, E(m)->health);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// T_Damage(m, p, p, 100);
		qc::T_Damage(m, p, p, 100.0f);
		// VR_Test_Check(m.health == 11990, sprintf("immune: no damage while she thrashes (%g)", m.health));
		t0 = E(m)->health == 11990.0f;
		QBUILTIN(qb::sprintf, QSTR(63480, "immune: no damage while she thrashes (%g)"), E(m)->health);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3st_step = 3; mg3st_next = time + 1.7;
		G->mg3st_step = 3.0f;
		G->mg3st_next = G->time + 1.70000005f;
		// return;
		return;
	}
	// if(mg3st_step >= 3 && mg3st_step <= 5)
	t1 = QI(G->mg3st_step <= 5.0f);
	if ((G->mg3st_step >= 3.0f) && QF(t1))
	{
		// float want = mg3st_step - 1;
		want = G->mg3st_step - 1.0f;
		// float hp = m.health;
		hp = E(m)->health;
		// VR_Test_Check(!m.mg3_shub_immune, "the thrash over: not immune");
		qc::VR_Test_Check(float(!E(m)->mg3_shub_immune), QSTR(63481, "the thrash over: not immune"));
		// T_Damage(m, p, p, 3000);
		qc::T_Damage(m, p, p, 3000.0f);
		// VR_Test_Check(m.mg3_shub_phase == want && m.mg3_shub_immune && m.health == hp - 3000,
		t1 = QI(E(m)->mg3_shub_immune);
		t0 = (E(m)->mg3_shub_phase == want) && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(m)->health == (hp - 3000.0f));
		}
		t0 = t0 && QF(t1);
		// sprintf("under %g/4 of her health: phase %g (%g, health %g)", 5 - want, want, m.mg3_shub_phase, m.health));
		t1 = QI(5.0f - want);
		QBUILTIN(qb::sprintf, QSTR(63482, "under %g/4 of her health: phase %g (%g, health %g)"), t1, want, E(m)->mg3_shub_phase, E(m)->health);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(want == 2)
		if (want == 2.0f)
		{
			// VR_Test_Check(mg3_shub_eyes == mg3st_n + 1 && find(world, classname, "oldnew_eye") != world, "phase 2: a seeker eye");
			t0 = G->mg3_shub_eyes == (G->mg3st_n + 1.0f);
			if (QI(t0))
			{
				QBUILTIN(qb::find, G->world, fld::classname, QSTR(63134, "oldnew_eye"));
				t1 = QI(I(OFS_RETURN) != G->world.ofs ());
			}
			qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(63483, "phase 2: a seeker eye"));
		}
		// VR_Test_Check(mg3st_used == want - 1, sprintf("her waves fired: %g (wave1 at 2, wave2 at 3 and 4)", mg3st_used));
		t0 = G->mg3st_used == (want - 1.0f);
		QBUILTIN(qb::sprintf, QSTR(63484, "her waves fired: %g (wave1 at 2, wave2 at 3 and 4)"), G->mg3st_used);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3st_step = mg3st_step + 1; mg3st_next = time + 1.7;
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 1.70000005f;
		// return;
		return;
	}
	// if(mg3st_step == 6)
	if (G->mg3st_step == 6.0f)
	{
		// mg3st_t = total_monsters;
		G->mg3st_t = G->total_monsters;
		// self = m;
		G->self = Ent (m);
		// self.mg3_shub_immune = 0;
		game::self ().set (&qfields::mg3_shub_immune, 0.0f);
		// MG3_ST_Mark(); MG3_ST_Attacks(1, 2);
		qc::MG3_ST_Mark();
		qc::MG3_ST_Attacks(1.0f, 2.0f);
		// VR_Test_Check(MG3_ST_Made(1, 1, 0, 0, 0), sprintf("phase 1: a spammer, a swiper (%s)", MG3_ST_MadeStr()));
		t0 = qc::MG3_ST_Made(1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
		I(OFS_RETURN) = qc::MG3_ST_MadeStr();
		QBUILTIN(qb::sprintf, QSTR(63485, "phase 1: a spammer, a swiper (%s)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// MG3_ST_Mark(); MG3_ST_Attacks(2, 3);
		qc::MG3_ST_Mark();
		qc::MG3_ST_Attacks(2.0f, 3.0f);
		// VR_Test_Check(MG3_ST_Made(1, 1, 1, 0, 0), sprintf("phase 2: a vortex, a swiper, a spammer (%s)", MG3_ST_MadeStr()));
		t0 = qc::MG3_ST_Made(1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
		I(OFS_RETURN) = qc::MG3_ST_MadeStr();
		QBUILTIN(qb::sprintf, QSTR(63486, "phase 2: a vortex, a swiper, a spammer (%s)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// MG3_ST_Mark(); MG3_ST_Attacks(3, 4);
		qc::MG3_ST_Mark();
		qc::MG3_ST_Attacks(3.0f, 4.0f);
		// VR_Test_Check(MG3_ST_Made(0, 3, 0, 1, 0), sprintf("phase 3: blasters, three swipers (%s)", MG3_ST_MadeStr()));
		t0 = qc::MG3_ST_Made(0.0f, 3.0f, 0.0f, 1.0f, 0.0f);
		I(OFS_RETURN) = qc::MG3_ST_MadeStr();
		QBUILTIN(qb::sprintf, QSTR(63487, "phase 3: blasters, three swipers (%s)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// MG3_ST_Mark(); MG3_ST_Attacks(4, 4);
		qc::MG3_ST_Mark();
		qc::MG3_ST_Attacks(4.0f, 4.0f);
		// VR_Test_Check(MG3_ST_Made(1, 1, 0, 1, 1), sprintf("phase 4: a spammer, a seeker, a swiper, blasters (%s)", MG3_ST_MadeStr()));
		t0 = qc::MG3_ST_Made(1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
		I(OFS_RETURN) = qc::MG3_ST_MadeStr();
		QBUILTIN(qb::sprintf, QSTR(63488, "phase 4: a spammer, a seeker, a swiper, blasters (%s)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3st_n = MG3_ST_Count("oldnew_chunks");
		G->mg3st_n = qc::MG3_ST_Count(QSTR(63160, "oldnew_chunks"));
		// self.cnt = 1;
		game::self ().set (&qfields::cnt, 1.0f);
		// oldnew_attack();
		qc::oldnew_attack();
		// VR_Test_Check(MG3_ST_Count("oldnew_chunks") == mg3st_n + 1 && self.cnt == 2, "a volley of diamonds between");
		F(OFS_RETURN) = qc::MG3_ST_Count(QSTR(63160, "oldnew_chunks"));
		t0 = F(OFS_RETURN) == (G->mg3st_n + 1.0f);
		if (QI(t0))
		{
			t1 = QI(E(G->self)->cnt == 2.0f);
		}
		qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(63489, "a volley of diamonds between"));
		// MG3_ST_Mark();
		qc::MG3_ST_Mark();
		// self.mg3_shub_immune = 1;
		game::self ().set (&qfields::mg3_shub_immune, 1.0f);
		// self.cnt = 0;
		game::self ().set (&qfields::cnt, 0.0f);
		// oldnew_attack();
		qc::oldnew_attack();
		// VR_Test_Check(MG3_ST_Made(0, 0, 0, 0, 0) && self.cnt == 0, "none while immune");
		t0 = qc::MG3_ST_Made(0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(G->self)->cnt == 0.0f);
		}
		qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(63490, "none while immune"));
		// self.mg3_shub_immune = 0;
		game::self ().set (&qfields::mg3_shub_immune, 0.0f);
		// mg3st_n = mg3_shub_autogun;
		G->mg3st_n = G->mg3_shub_autogun;
		// float c = 1;
		c = 1.0f;
		// float expect = 0;
		expect = 0.0f;
		// while(c <= 5)
		for (;;)
		{
			frame.loop (2);
			if (!(c <= 5.0f)) break;
			// oldnew_autogun_check(1, 0.05 * c, c);
			qc::oldnew_autogun_check(1.0f, 0.0500000007f * c, c);
			// if(skill > 0 && c <= self.mg3_shub_phase + 2 && c <= skill + 1) expect++;
			t0 = G->skill > 0.0f;
			if (QI(t0))
			{
				t1 = QI(c <= (E(G->self)->mg3_shub_phase + 2.0f));
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				t1 = QI(c <= (G->skill + 1.0f));
			}
			if (t0 && QF(t1))
			{
				expect = expect + 1.0f;
			}
			// c++;
			c = c + 1.0f;
		}
		// }
		// VR_Test_Check(mg3_shub_autogun - mg3st_n == expect, sprintf("her autoguns at skill %g: %g of 5 (%g)", skill, expect, mg3_shub_autogun - mg3st_n));
		t0 = (G->mg3_shub_autogun - G->mg3st_n) == expect;
		QBUILTIN(qb::sprintf, QSTR(63491, "her autoguns at skill %g: %g of 5 (%g)"), G->skill, expect, G->mg3_shub_autogun - G->mg3st_n);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(total_monsters == mg3st_t + 5, sprintf("her eyes counted as they appear: %g (5)", total_monsters - mg3st_t));
		t0 = G->total_monsters == (G->mg3st_t + 5.0f);
		t1 = QI(G->total_monsters - G->mg3st_t);
		QBUILTIN(qb::sprintf, QSTR(63492, "her eyes counted as they appear: %g (5)"), t1);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3st_k = killed_monsters;
		G->mg3st_k = G->killed_monsters;
		// mg3st_n = MG3_ST_KillChildren(p, FALSE);
		G->mg3st_n = qc::MG3_ST_KillChildren(p, G->cVR_OffHand);
		// VR_Test_Check(mg3st_n == 7 && killed_monsters - mg3st_k == 5,
		t0 = G->mg3st_n == 7.0f;
		if (QI(t0))
		{
			t1 = QI((G->killed_monsters - G->mg3st_k) == 5.0f);
		}
		t0 = t0 && QF(t1);
		// sprintf("killed: 5 eyes and 2 seekers (%g), the eyes counted dead (%g)", mg3st_n, killed_monsters - mg3st_k));
		QBUILTIN(qb::sprintf, QSTR(63493, "killed: 5 eyes and 2 seekers (%g), the eyes counted dead (%g..."), G->mg3st_n, G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// self = oldself;
		G->self = Ent (oldself);
		// mg3st_step = 9; mg3st_next = time + 0.5; // (once their telefrag triggers are gone: 0.2 s)
		G->mg3st_step = 9.0f;
		G->mg3st_next = G->time + 0.5f;
		// return;
		return;
	}
	// if(mg3st_step == 9)
	if (G->mg3st_step == 9.0f)
	{
		// self = m;
		G->self = Ent (m);
		// spawn_blaster();
		qc::spawn_blaster();
		// self = oldself;
		G->self = Ent (oldself);
		// mg3st_n2 = mg3_shub_blasts;
		G->mg3st_n2 = G->mg3_shub_blasts;
		// mg3st_step = 7; mg3st_next = time + 3;
		G->mg3st_step = 7.0f;
		G->mg3st_next = G->time + 3.0f;
		// return;
		return;
	}
	// if(mg3st_step == 7)
	if (G->mg3st_step == 7.0f)
	{
		// float spammers = 0, swipers = 0;
		spammers = 0.0f;
		swipers = 0.0f;
		// entity e = find(world, classname, "oldnew_child");
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62059, "oldnew_child"));
		// while(e) { if(e.think == spammer_think) spammers++; if(e.think == oldnew_swipe) swipers++; e = find(e, classname, "oldnew_child"); }
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			if (E(e)->think == G->spammer_think)
			{
				spammers = spammers + 1.0f;
			}
			if (E(e)->think == G->oldnew_swipe)
			{
				swipers = swipers + 1.0f;
			}
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(62059, "oldnew_child"));
		}
		// VR_Test_Check(spammers == 0 && swipers == 0, sprintf("spammers and swipers done and gone (%g, %g)", spammers, swipers));
		t0 = (spammers == 0.0f) && (swipers == 0.0f);
		QBUILTIN(qb::sprintf, QSTR(63494, "spammers and swipers done and gone (%g, %g)"), spammers, swipers);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(mg3_shub_spam >= 39, sprintf("the spammers' plasma: 13 each (%g)", mg3_shub_spam));
		t0 = G->mg3_shub_spam >= 39.0f;
		QBUILTIN(qb::sprintf, QSTR(63495, "the spammers' plasma: 13 each (%g)"), G->mg3_shub_spam);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(mg3_shub_blasts > mg3st_n2, sprintf("the eyes spiral spheres at you (%g)", mg3_shub_blasts - mg3st_n2));
		t0 = G->mg3_shub_blasts > G->mg3st_n2;
		QBUILTIN(qb::sprintf, QSTR(63496, "the eyes spiral spheres at you (%g)"), G->mg3_shub_blasts - G->mg3st_n2);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3st_k = killed_monsters;
		G->mg3st_k = G->killed_monsters;
		// mg3st_n = MG3_ST_KillChildren(p, TRUE);
		G->mg3st_n = qc::MG3_ST_KillChildren(p, G->TRUE_);
		// mg3st_step = 8; mg3st_next = time + 1.5;
		G->mg3st_step = 8.0f;
		G->mg3st_next = G->time + 1.5f;
		// return;
		return;
	}
	// if(mg3st_step == 8)
	if (G->mg3st_step == 8.0f)
	{
		// float left = MG3_ST_Count("oldnew_child") + MG3_ST_Count("oldnew_eye");
		F(OFS_RETURN) = qc::MG3_ST_Count(QSTR(62059, "oldnew_child"));
		t0 = F(OFS_RETURN);
		left = t0 + qc::MG3_ST_Count(QSTR(63134, "oldnew_eye"));
		// VR_Test_Check(left == 0, sprintf("every child dead: %g killed, the other eye spent its shots; %g left", mg3st_n, left));
		t0 = left == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(63497, "every child dead: %g killed, the other eye spent its shots; ..."), G->mg3st_n, left);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(killed_monsters - mg3st_k == 2, sprintf("the blasters counted dead: %g (2)", killed_monsters - mg3st_k));
		t0 = (G->killed_monsters - G->mg3st_k) == 2.0f;
		QBUILTIN(qb::sprintf, QSTR(63498, "the blasters counted dead: %g (2)"), G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float inflight = MG3_ST_Count("spam");
		inflight = qc::MG3_ST_Count(QSTR(63144, "spam"));
		// VR_Test_Check(mg3_shub_spamblasts + mg3_shub_spamhits + inflight == mg3_shub_spam && mg3_shub_spamblasts > 0,
		t0 = (((G->mg3_shub_spamblasts + G->mg3_shub_spamhits) + inflight) == G->mg3_shub_spam) && (G->mg3_shub_spamblasts > 0.0f);
		// mg3_shub_spam, mg3_shub_spamblasts, mg3_shub_spamhits, inflight));
		QBUILTIN(qb::sprintf, QSTR(63499, "the plasma: %g fired, %g blown up where they landed, %g on s..."), G->mg3_shub_spam, G->mg3_shub_spamblasts, G->mg3_shub_spamhits, inflight);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// m.mg3_shub_immune = 0;
		Ent (m).set (&qfields::mg3_shub_immune, 0.0f);
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// MG3_ST_Total();
		qc::MG3_ST_Total();
		// return;
		return;
	}
	// };
}

// vr_mg3_shub_test.qc:288
void MG3_ST_EndStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_EndStep, 4);
	float up, i, zs, t0;
	int t2 = I(86387); // (read before written on a path: the VM's slot)
	int p, m, oldself, z, oldself2;
	glm::vec3 v;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity m = mg3st_m;
	m = G->mg3st_m.ofs ();
	// if(mg3st_step == 20)
	if (G->mg3st_step == 20.0f)
	{
		// VR_Test_Begin("mg3shubtest");
		qc::VR_Test_Begin(QSTR(63472, "mg3shubtest"));
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// m = mg3st_m = MG3_ST_Shub(p);
		I(OFS_RETURN) = qc::MG3_ST_Shub(p);
		G->mg3st_m = Ent (I(OFS_RETURN));
		m = I(OFS_RETURN);
		// MG3_ST_Wake(m, p);
		qc::MG3_ST_Wake(m, p);
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = m;
		G->self = Ent (m);
		// spawn_blaster();
		qc::spawn_blaster();
		// spawn_eye();
		qc::spawn_eye();
		// MG3_SZombie_Raise();
		qc::MG3_SZombie_Raise();
		// MG3_SZombie_Raise();
		qc::MG3_SZombie_Raise();
		// self = oldself;
		G->self = Ent (oldself);
		// m.mg3_shub_phase = 4;
		Ent (m).set (&qfields::mg3_shub_phase, 4.0f);
		// m.mg3_shub_immune = 0;
		Ent (m).set (&qfields::mg3_shub_immune, 0.0f);
		// m.health = 100;
		Ent (m).set (&qfields::health, 100.0f);
		// mg3st_k = killed_monsters;
		G->mg3st_k = G->killed_monsters;
		// mg3st_n = mg3_shub_gibs;
		G->mg3st_n = G->mg3_shub_gibs;
		// T_Damage(m, p, p, 200);
		qc::T_Damage(m, p, p, 200.0f);
		// VR_Test_Check(m.takedamage == DAMAGE_NO && m.mg3_shub_immune && killed_monsters == mg3st_k + 1,
		t2 = QI(E(m)->mg3_shub_immune);
		t0 = (E(m)->takedamage == G->cVR_OffHand) && QF(t2);
		if (QI(t0))
		{
			t2 = QI(G->killed_monsters == (G->mg3st_k + 1.0f));
		}
		t0 = t0 && QF(t2);
		// sprintf("killed: counted, immune, dying (%g)", killed_monsters - mg3st_k));
		QBUILTIN(qb::sprintf, QSTR(63500, "killed: counted, immune, dying (%g)"), G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(find(world, classname, "oldnew_zombie_cleaner") != world, "her zombies' cleaner set");
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(63136, "oldnew_zombie_cleaner"));
		qc::VR_Test_Check(float(I(OFS_RETURN) != G->world.ofs ()), QSTR(63501, "her zombies' cleaner set"));
		// mg3st_step = 21; mg3st_next = time + 1;
		G->mg3st_step = 21.0f;
		G->mg3st_next = G->time + 1.0f;
		// return;
		return;
	}
	// if(mg3st_step == 21)
	if (G->mg3st_step == 21.0f)
	{
		// VR_Test_Check(MG3_ST_Count("oldnew_child") == 0 && MG3_ST_Count("oldnew_eye") == 0, "her children gone");
		t0 = qc::MG3_ST_Count(QSTR(62059, "oldnew_child")) == 0.0f;
		if (QI(t0))
		{
			t2 = QI(qc::MG3_ST_Count(QSTR(63134, "oldnew_eye")) == 0.0f);
		}
		qc::VR_Test_Check(float(t0 && QF(t2)), QSTR(63502, "her children gone"));
		// VR_Test_Check(m.classname == "monster_oldone_new" && intermission_running == 0, "still thrashing");
		qc::VR_Test_Check(float(float(QCPP_SEQ(E(m)->classname, QSTR(53860, "monster_oldone_new"))) && float(G->intermission_running == 0.0f)), QSTR(63503, "still thrashing"));
		// mg3st_step = 22; mg3st_next = time + 5;
		G->mg3st_step = 22.0f;
		G->mg3st_next = G->time + 5.0f;
		// return;
		return;
	}
	// if(mg3st_step == 22)
	if (G->mg3st_step == 22.0f)
	{
		// float up = 0, i = 0;
		up = 0.0f;
		i = 0.0f;
		// while(i < 100) { vector v = MG3_Shub_SphereDir(i); if(v_z > 0) up++; i++; }
		for (;;)
		{
			frame.loop (2);
			if (!(i < 100.0f)) break;
			v = qc::MG3_Shub_SphereDir(i);
			if (v.z > 0.0f)
			{
				up = up + 1.0f;
			}
			i = i + 1.0f;
		}
		// VR_Test_Check(m.modelindex == 0 && !m.takedamage, "burst: gone");
		t0 = E(m)->modelindex == 0.0f;
		if (QI(t0))
		{
			t2 = QI(!E(m)->takedamage);
		}
		qc::VR_Test_Check(float(t0 && QF(t2)), QSTR(63504, "burst: gone"));
		// VR_Test_Check(mg3_shub_gibs - mg3st_n == up, sprintf("her gibs: %g (%g)", mg3_shub_gibs - mg3st_n, up));
		t0 = (G->mg3_shub_gibs - G->mg3st_n) == up;
		QBUILTIN(qb::sprintf, QSTR(63505, "her gibs: %g (%g)"), G->mg3_shub_gibs - G->mg3st_n, up);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float zs = 0;
		zs = 0.0f;
		// entity z = find(world, classname, "monster_zombie");
		z = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53635, "monster_zombie"));
		// while(z) { if(MG3_SZombie_Is(z)) zs++; z = find(z, classname, "monster_zombie"); }
		for (;;)
		{
			frame.loop (1);
			if (!z) break;
			t0 = qc::MG3_SZombie_Is(z) != 0.0f;
			if (QI(t0))
			{
				zs = zs + 1.0f;
			}
			z = QBUILTINI(qb::find, z, fld::classname, QSTR(53635, "monster_zombie"));
		}
		// VR_Test_Check(zs == 0, sprintf("her zombies gibbed by her cleaner: %g left", zs));
		t0 = zs == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(63506, "her zombies gibbed by her cleaner: %g left"), zs);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(m.mg3_shub_free)
		if (E(m)->mg3_shub_free != 0.0f)
		{
			// VR_Test_Check(intermission_running == 0, "a free Shub ends nothing");
			qc::VR_Test_Check(float(G->intermission_running == 0.0f), QSTR(63507, "a free Shub ends nothing"));
			// p.flags = p.flags - (p.flags & FL_GODMODE);
			t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			Ent (p).set (&qfields::flags, t0);
			// MG3_ST_Total();
			qc::MG3_ST_Total();
			// return;
			return;
		}
		// VR_Test_Check(intermission_running == 1 && nextmap == "start" && MG_intermissiontext == "$map_dopa_endtext_final",
		t0 = (G->intermission_running == 1.0f) && QCPP_SEQ(G->nextmap, QSTR(54065, "start"));
		t0 = t0 && QCPP_SEQ(G->MG_intermissiontext, QSTR(56924, "$map_dopa_endtext_final"));
		// sprintf("the ending: intermission %g, next map %s, text %s", intermission_running, nextmap, MG_intermissiontext));
		QBUILTIN(qb::sprintf, QSTR(63508, "the ending: intermission %g, next map %s, text %s"), G->intermission_running, G->nextmap, G->MG_intermissiontext);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3st_step = 23; mg3st_next = time + 2.5;
		G->mg3st_step = 23.0f;
		G->mg3st_next = G->time + 2.5f;
		// return;
		return;
	}
	// if(mg3st_step == 23 || mg3st_step == 24)
	if ((G->mg3st_step == 23.0f) || (G->mg3st_step == 24.0f))
	{
		// entity oldself2 = self;
		oldself2 = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// ExitIntermission();
		qc::ExitIntermission();
		// self = oldself2;
		G->self = Ent (oldself2);
		// if(mg3st_step == 23)
		if (G->mg3st_step == 23.0f)
		{
			// VR_Test_Check(intermission_running == 2 && MG_intermissiontext == "", sprintf("a press: the final text (stage %g)", intermission_running));
			t0 = (G->intermission_running == 2.0f) && QCPP_SEQ(G->MG_intermissiontext, QSTR(53425, ""));
			QBUILTIN(qb::sprintf, QSTR(63509, "a press: the final text (stage %g)"), G->intermission_running);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// mg3st_step = 24; mg3st_next = time + 1.5;
			G->mg3st_step = 24.0f;
			G->mg3st_next = G->time + 1.5f;
			// return;
			return;
		}
		// VR_Test_Check(intermission_running == 3, sprintf("another: the credits (stage %g; disconnect, menu_credits queued)", intermission_running));
		t0 = G->intermission_running == 3.0f;
		QBUILTIN(qb::sprintf, QSTR(63510, "another: the credits (stage %g; disconnect, menu_credits que..."), G->intermission_running);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// MG3_ST_Total();
		qc::MG3_ST_Total();
		// return;
		return;
	}
	// };
}

// vr_mg3_shub_test.qc:365
float MG3_ST_SZombies (float alive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_SZombies, 5);
	float n, t0;
	int e;
	bool t1;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "monster_zombie");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53635, "monster_zombie"));
	// while(e) { if(e.mg3_szombie && (!alive || e.health > 0)) n++; e = find(e, classname, "monster_zombie"); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		t0 = E(e)->mg3_szombie;
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = !alive || E(e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53635, "monster_zombie"));
	}
	// return n;
	return n;
}

// vr_mg3_shub_test.qc:374
void MG3_ST_ZombieStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_ZombieStep, 4);
	float spawns, rested, pillars, good, at, i, hp, up, n, d, feet, onground, t0;
	int t1 = I(86387); // (read before written on a path: the VM's slot)
	int p, m, oldself, e, z, s1, g_, e2, nx, bl;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity m = mg3st_m;
	m = G->mg3st_m.ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// if(mg3st_step == 50)
	if (G->mg3st_step == 50.0f)
	{
		// VR_Test_Begin("mg3shubtest");
		qc::VR_Test_Begin(QSTR(63472, "mg3shubtest"));
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// m = mg3st_m = MG3_ST_Shub(p);
		I(OFS_RETURN) = qc::MG3_ST_Shub(p);
		G->mg3st_m = Ent (I(OFS_RETURN));
		m = I(OFS_RETURN);
		// float spawns = 0, rested = 0;
		spawns = 0.0f;
		rested = 0.0f;
		// entity e = find(world, classname, "info_szombie_spawn");
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63461, "info_szombie_spawn"));
		// while(e) { spawns++; if(e.wait == -1) rested++; e = find(e, classname, "info_szombie_spawn"); }
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			spawns = spawns + 1.0f;
			if (E(e)->wait == -1.0f)
			{
				rested = rested + 1.0f;
			}
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(63461, "info_szombie_spawn"));
		}
		// VR_Test_Check(spawns == 36 && rested == 36, sprintf("boss2's 36 shub zombie spawns, unused (%g, %g)", spawns, rested));
		t1 = QI(rested == 36.0f);
		t0 = (spawns == 36.0f) && QF(t1);
		QBUILTIN(qb::sprintf, QSTR(63511, "boss2's 36 shub zombie spawns, unused (%g, %g)"), spawns, rested);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float pillars = 0, good = 0;
		pillars = 0.0f;
		good = 0.0f;
		// e = find(world, classname, "func_breakable");
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63466, "func_breakable"));
		// while(e)
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// pillars++;
			pillars = pillars + 1.0f;
			// if(e.solid == SOLID_BSP && e.movetype == MOVETYPE_PUSH && e.health == 10000 && e.takedamage) good++;
			t0 = E(e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			if (QI(t0))
			{
				t1 = QI(E(e)->movetype == G->AID_PLASMA_);
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				t1 = QI(E(e)->health == 10000.0f);
			}
			t0 = t0 && QF(t1);
			t1 = QI(E(e)->takedamage);
			if (t0 && QF(t1))
			{
				good = good + 1.0f;
			}
			// e = find(e, classname, "func_breakable");
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(63466, "func_breakable"));
		}
		// }
		// VR_Test_Check(pillars == 8 && good == 8, sprintf("its 8 pillars, solid pushers of 10000 (%g, %g)", pillars, good));
		t1 = QI(good == 8.0f);
		t0 = (pillars == 8.0f) && QF(t1);
		QBUILTIN(qb::sprintf, QSTR(63512, "its 8 pillars, solid pushers of 10000 (%g, %g)"), pillars, good);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3st_t = total_monsters;
		G->mg3st_t = G->total_monsters;
		// self = m;
		G->self = Ent (m);
		// MG3_SZombie_Raise();
		qc::MG3_SZombie_Raise();
		// self = oldself;
		G->self = Ent (oldself);
		// entity z = find(world, classname, "monster_zombie");
		z = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53635, "monster_zombie"));
		// while(z && !z.mg3_szombie) z = find(z, classname, "monster_zombie");
		for (;;)
		{
			frame.loop (1);
			if (z)
			{
				t0 = !E(z)->mg3_szombie;
			}
			t0 = QF(z) && t0;
			if (!QI(t0)) break;
			z = QBUILTINI(qb::find, z, fld::classname, QSTR(53635, "monster_zombie"));
		}
		// mg3st_z = z;
		G->mg3st_z = Ent (z);
		// e = find(world, classname, "info_szombie_spawn");
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63461, "info_szombie_spawn"));
		// float at = FALSE;
		at = 0.0f;
		// while(e) { if(e.origin == z.origin && e.wait > time) at = TRUE; e = find(e, classname, "info_szombie_spawn"); }
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			t0 = qveq(E(e)->origin, E(z)->origin);
			if (QI(t0))
			{
				t1 = QI(E(e)->wait > G->time);
			}
			if (t0 && QF(t1))
			{
				at = G->TRUE_;
			}
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(63461, "info_szombie_spawn"));
		}
		// VR_Test_Check(z && at && z.solid == SOLID_NOT && z.frame == MG3_ZOMBIE_PAINE12 + 1 && z.inpain == 2 && z.health == 60 &&
		t0 = QF(z) && at;
		if (QI(t0))
		{
			t1 = QI(E(z)->solid == G->cVR_OffHand);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(z)->frame == 174.0f);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(z)->inpain == 2.0f);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(z)->health == 60.0f);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			// z.enemy == p && total_monsters == mg3st_t + 1 && z.model == "progs/zombie.mdl",
			t1 = QI(E(z)->enemy.ofs () == p);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(G->total_monsters == (G->mg3st_t + 1.0f));
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(z)->model, QSTR(55615, "progs/zombie.mdl")));
		}
		t0 = t0 && QF(t1);
		// sprintf("a shub zombie raised: lying at a spawn point (resting now), 60, counted, after you (%v)", z.origin));
		QBUILTIN(qb::sprintf, QSTR(63513, "a shub zombie raised: lying at a spawn point (resting now), ..."), E(z)->origin);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_Decap_HeadModel(z) == "progs/h_zombie.mdl", "a zombie's head to lose");
		qc::VR_Test_Check(float(QCPP_SEQ(qc::VR_Decap_HeadModel(z), QSTR(53720, "progs/h_zombie.mdl"))), QSTR(63514, "a zombie's head to lose"));
		// float i = 0;
		i = 0.0f;
		// self = m;
		G->self = Ent (m);
		// while(i < 40) { MG3_SZombie_Raise(); i++; }
		for (;;)
		{
			frame.loop (2);
			if (!(i < 40.0f)) break;
			qc::MG3_SZombie_Raise();
			i = i + 1.0f;
		}
		// self = oldself;
		G->self = Ent (oldself);
		// mg3st_n = MG3_ST_SZombies(TRUE);
		G->mg3st_n = qc::MG3_ST_SZombies(G->TRUE_);
		// VR_Test_Check(mg3st_n == 33 && total_monsters == mg3st_t + 33, sprintf("at most 33 alive (%g; counted %g)", mg3st_n, total_monsters - mg3st_t));
		t0 = G->mg3st_n == 33.0f;
		if (QI(t0))
		{
			t1 = QI(G->total_monsters == (G->mg3st_t + 33.0f));
		}
		t0 = t0 && QF(t1);
		QBUILTIN(qb::sprintf, QSTR(63515, "at most 33 alive (%g; counted %g)"), G->mg3st_n, G->total_monsters - G->mg3st_t);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// entity s1 = spawn();
		s1 = QBUILTINI(qb::spawn);
		// s1.owner = m;
		Ent (s1).set (&qfields::owner, Ent (m));
		// s1.classname = "spike";
		Ent (s1).set (&qfields::classname, game::Str (QSTR(55218, "spike")));
		// s1.nextthink = time + 5;
		t1 = QCPP_ADDRESS(s1, fld::nextthink, 412958);
		QCPP_STOREP(t1, QI(G->time + 5.0f));
		// self = s1; other = z;
		G->self = Ent (s1);
		G->other = Ent (z);
		// sphere_mis_touch();
		qc::sphere_mis_touch();
		// self = oldself;
		G->self = Ent (oldself);
		// VR_Test_Check(z.health == 60 && s1.nextthink == -1, "her sphere passes it (gone, no harm)"); // (freed: nextthink -1)
		t0 = E(z)->health == 60.0f;
		if (QI(t0))
		{
			t1 = QI(E(s1)->nextthink == -1.0f);
		}
		qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(63516, "her sphere passes it (gone, no harm)"));
		// self = z;
		G->self = Ent (z);
		// z.enemy = p;
		t0 = QF(QCPP_ADDRESS(z, fld::enemy, 412973));
		QCPP_STOREP(QI(t0), p);
		// makevectors(z.angles);
		QBUILTIN(qb::makevectors, E(z)->angles);
		// ZombieFireGrenade('-10 -22 30');
		qc::ZombieFireGrenade(glm::vec3(-10.0f, -22.0f, 30.0f));
		// self = oldself;
		G->self = Ent (oldself);
		// entity g = find(world, classname, "zgrenade");
		g_ = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62060, "zgrenade"));
		// while(g && g.owner != z) g = find(g, classname, "zgrenade");
		for (;;)
		{
			frame.loop (1);
			if (g_)
			{
				t0 = E(g_)->owner.ofs () != z;
			}
			t0 = QF(g_) && t0;
			if (!QI(t0)) break;
			g_ = QBUILTINI(qb::find, g_, fld::classname, QSTR(62060, "zgrenade"));
		}
		// float hp = m.health;
		hp = E(m)->health;
		// self = g; other = m;
		G->self = Ent (g_);
		G->other = Ent (m);
		// g.touch();
		t0 = E(g_)->touch.bits ();
		QCALLD(QI(t0));
		// self = oldself;
		G->self = Ent (oldself);
		// VR_Test_Check(g && m.health == hp && g.nextthink == -1, sprintf("its flesh passes her (%g)", m.health));
		if (g_)
		{
			t0 = E(m)->health == hp;
		}
		t0 = QF(g_) && t0;
		if (QI(t0))
		{
			t1 = QI(E(g_)->nextthink == -1.0f);
		}
		t0 = t0 && QF(t1);
		QBUILTIN(qb::sprintf, QSTR(63517, "its flesh passes her (%g)"), E(m)->health);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3st_step = 51; mg3st_next = time + 8;
		G->mg3st_step = 51.0f;
		G->mg3st_next = G->time + 8.0f;
		// return;
		return;
	}
	// if(mg3st_step == 51)
	if (G->mg3st_step == 51.0f)
	{
		// float up = 0;
		up = 0.0f;
		// entity e2 = find(world, classname, "monster_zombie");
		e2 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53635, "monster_zombie"));
		// while(e2) { if(e2.mg3_szombie && e2.health > 0 && e2.solid == SOLID_SLIDEBOX) up++; e2 = find(e2, classname, "monster_zombie"); }
		for (;;)
		{
			frame.loop (1);
			if (!e2) break;
			t0 = E(e2)->mg3_szombie;
			t1 = QI(t0 != 0.0f);
			if (t1)
			{
				t1 = QI(E(e2)->health > 0.0f);
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				t1 = QI(E(e2)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			}
			if (t0 && QF(t1))
			{
				up = up + 1.0f;
			}
			e2 = QBUILTINI(qb::find, e2, fld::classname, QSTR(53635, "monster_zombie"));
		}
		// VR_Test_Check(up >= 1 && mg3st_z.solid == SOLID_SLIDEBOX, sprintf("up 7 s later: %g of %g standing (the rest wait for room)", up, MG3_ST_SZombies(TRUE)));
		t0 = up >= 1.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->mg3st_z)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		t0 = t0 && QF(t1);
		F(OFS_RETURN) = qc::MG3_ST_SZombies(G->TRUE_);
		QBUILTIN(qb::sprintf, QSTR(63518, "up 7 s later: %g of %g standing (the rest wait for room)"), up, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3st_k = killed_monsters;
		G->mg3st_k = G->killed_monsters;
		// T_Damage(mg3st_z, m, m, 100);
		qc::T_Damage(G->mg3st_z.ofs (), m, m, 100.0f);
		// VR_Test_Check(mg3st_z.health <= 0 && killed_monsters == mg3st_k + 1, "a 100 kills one, counted");
		t0 = E(G->mg3st_z)->health <= 0.0f;
		if (QI(t0))
		{
			t1 = QI(G->killed_monsters == (G->mg3st_k + 1.0f));
		}
		qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(63519, "a 100 kills one, counted"));
		// float n = 0;
		n = 0.0f;
		// e2 = find(world, classname, "monster_zombie");
		e2 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53635, "monster_zombie"));
		// while(e2) { entity nx = find(e2, classname, "monster_zombie"); if(MG3_SZombie_Is(e2)) { T_Damage(e2, p, p, 200); n++; } e2 = nx; }
		for (;;)
		{
			frame.loop (1);
			if (!e2) break;
			nx = QBUILTINI(qb::find, e2, fld::classname, QSTR(53635, "monster_zombie"));
			t0 = qc::MG3_SZombie_Is(e2) != 0.0f;
			if (QI(t0))
			{
				qc::T_Damage(e2, p, p, 200.0f);
				n = n + 1.0f;
			}
			e2 = nx;
		}
		// VR_Test_Check(MG3_ST_SZombies(TRUE) == 0 && killed_monsters == mg3st_k + 1 + n, sprintf("all %g more killed, counted", n));
		t0 = qc::MG3_ST_SZombies(G->TRUE_) == 0.0f;
		if (QI(t0))
		{
			t1 = QI(G->killed_monsters == ((G->mg3st_k + 1.0f) + n));
		}
		t0 = t0 && QF(t1);
		QBUILTIN(qb::sprintf, QSTR(63520, "all %g more killed, counted"), n);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3st_b = find(world, classname, "func_breakable");
		G->mg3st_b = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(63466, "func_breakable")));
		// while(mg3st_b && mg3st_b.model != "*52") mg3st_b = find(mg3st_b, classname, "func_breakable");
		for (;;)
		{
			frame.loop (1);
			if (G->mg3st_b)
			{
				t0 = QCPP_SNE(E(G->mg3st_b)->model, QSTR(63521, "*52"));
			}
			t0 = G->mg3st_b.bits () && t0;
			if (!QI(t0)) break;
			G->mg3st_b = Ent (QBUILTINI(qb::find, G->mg3st_b, fld::classname, QSTR(63466, "func_breakable")));
		}
		// mg3st_z0 = mg3st_b.origin_z;
		G->mg3st_z0 = E(G->mg3st_b)->origin.z;
		// T_Damage(mg3st_b, p, p, 10);
		qc::T_Damage(G->mg3st_b.ofs (), p, p, 10.0f);
		// VR_Test_Check(mg3st_b.health == 10000 && mg3st_b.velocity_z == -20, "a pillar hit: sinking, its health back");
		t0 = E(G->mg3st_b)->health == 10000.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->mg3st_b)->velocity.z == -20.0f);
		}
		qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(63522, "a pillar hit: sinking, its health back"));
		// mg3st_step = 52; mg3st_next = time + 1.5;
		G->mg3st_step = 52.0f;
		G->mg3st_next = G->time + 1.5f;
		// return;
		return;
	}
	// if(mg3st_step == 52)
	if (G->mg3st_step == 52.0f)
	{
		// float d = mg3st_z0 - mg3st_b.origin_z;
		d = G->mg3st_z0 - E(G->mg3st_b)->origin.z;
		// VR_Test_Check(fabs(d - 20) < 1 && mg3st_b.velocity == '0 0 0', sprintf("20 down, stopped (%g)", d));
		t0 = qbi::fabs(d - 20.0f) < 1.0f;
		if (QI(t0))
		{
			t1 = QI(qveq(E(G->mg3st_b)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)));
		}
		t0 = t0 && QF(t1);
		QBUILTIN(qb::sprintf, QSTR(63523, "20 down, stopped (%g)"), d);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// entity bl = spawn();
		bl = QBUILTINI(qb::spawn);
		// setorigin(bl, (mg3st_b.absmin + mg3st_b.absmax) * 0.5 + '0 -100 0');
		QBUILTIN(qb::setorigin, bl, ((E(G->mg3st_b)->absmin + E(G->mg3st_b)->absmax) * 0.5f) + glm::vec3(0.0f, -100.0f, 0.0f));
		// bl.origin_z = 32;
		QSETF(bl, fld::origin_z, 413172, 32.0f);
		// T_RadiusDamage(bl, bl, 100, world);
		qc::T_RadiusDamage(bl, bl, 100.0f, G->world.ofs ());
		// remove(bl);
		QBUILTIN(qb::remove, bl);
		// VR_Test_Check(mg3st_b.velocity_z == -20, "a blast beside it sinks it");
		qc::VR_Test_Check(float(E(G->mg3st_b)->velocity.z == -20.0f), QSTR(63527, "a blast beside it sinks it"));
		// setorigin(p, '2840 -496 0' + '0 0 1' * (mg3st_b.absmax_z + 26));
		QBUILTIN(qb::setorigin, p, glm::vec3(2840.0f, -496.0f, 0.0f) + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(G->mg3st_b)->absmax.z + 26.0f)));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// traceline('2700 -496 64', '2700 -496 -64', TRUE, p); // (the floor beside it)
		QBUILTIN(qb::traceline, glm::vec3(2700.0f, -496.0f, 64.0f), glm::vec3(2700.0f, -496.0f, -64.0f), G->TRUE_, p);
		// mg3st_floor = trace_endpos_z;
		G->mg3st_floor = G->trace_endpos.z;
		// mg3st_n = 0;
		G->mg3st_n = 0.0f;
		// mg3st_step = 53; mg3st_next = time + 0.5;
		G->mg3st_step = 53.0f;
		G->mg3st_next = G->time + 0.5f;
		// return;
		return;
	}
	// if(mg3st_step == 53)
	if (G->mg3st_step == 53.0f)
	{
		// T_Damage(mg3st_b, p, p, 1);
		qc::T_Damage(G->mg3st_b.ofs (), p, p, 1.0f);
		// mg3st_n++;
		G->mg3st_n = G->mg3st_n + 1.0f;
		// if(mg3st_b.absmax_z > mg3st_floor + 2 && mg3st_n < 40) { mg3st_next = time + 0.9; return; }
		t0 = E(G->mg3st_b)->absmax.z > (G->mg3st_floor + 2.0f);
		if (t0 && (G->mg3st_n < 40.0f))
		{
			G->mg3st_next = G->time + 0.899999976f;
			return;
		}
		// mg3st_step = 54; mg3st_next = time + 3;
		G->mg3st_step = 54.0f;
		G->mg3st_next = G->time + 3.0f;
		// return;
		return;
	}
	// if(mg3st_step == 54)
	if (G->mg3st_step == 54.0f)
	{
		// float feet = p.origin_z + p.mins_z;
		feet = E(p)->origin.z + E(p)->mins.z;
		// float onground = (p.flags & FL_ONGROUND) != 0;
		onground = (float)((int)E(p)->flags & (int)G->FL_ONGROUND_) != 0.0f;
		// VR_Test_Check(mg3st_b.absmax_z < mg3st_floor + 2 && feet >= mg3st_floor - 1 && pointcontents(p.origin) != CONTENT_SOLID &&
		t1 = QI(G->mg3st_floor + 2.0f);
		t0 = E(G->mg3st_b)->absmax.z < QF(t1);
		if (QI(t0))
		{
			t1 = QI(feet >= (G->mg3st_floor - 1.0f));
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			QBUILTIN(qb::pointcontents, E(p)->origin);
			t1 = QI(F(OFS_RETURN) != G->CONTENT_SOLID_);
		}
		// onground, sprintf("you rode it down %g hits, the floor took you as it sank on: its top %g, the floor %g, your feet %g, on the ground %g",
		t0 = (t0 && QF(t1)) && onground;
		// mg3st_n, mg3st_b.absmax_z, mg3st_floor, feet, onground));
		QBUILTIN(qb::sprintf, QSTR(63537, "you rode it down %g hits, the floor took you as it sank on: ..."), G->mg3st_n, E(G->mg3st_b)->absmax.z, G->mg3st_floor, feet, onground);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// MG3_ST_Total();
		qc::MG3_ST_Total();
		// return;
		return;
	}
	// };
}

// vr_mg3_shub_test.qc:512
void MG3_ST_DummyStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_DummyStep, 4);
	float stands, t0, t1;
	int p, ternary, oldself, want, ternary_77503, e;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(mg3st_step == 30 || mg3st_step == 33)
	if ((G->mg3st_step == 30.0f) || (G->mg3st_step == 33.0f))
	{
		// if(mg3st_step == 30) { VR_Test_Begin("mg3shubtest"); }
		if (G->mg3st_step == 30.0f)
		{
			qc::VR_Test_Begin(QSTR(63472, "mg3shubtest"));
		}
		// cvar_set("vr_dummy_type", mg3st_step == 30 ? "50" : "51");
		if (G->mg3st_step == 30.0f)
		{
			ternary = QSTR(63538, "50");
		}
		else
		{
			ternary = QSTR(63539, "51");
		}
		QBUILTIN(qb::cvar_set, QSTR(51959, "vr_dummy_type"), ternary);
		// makevectors('0 1 0' * p.v_angle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_angle.y);
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// self.classname = "vr_dummy";
		game::self ().set (&qfields::classname, game::Str (QSTR(63540, "vr_dummy")));
		// setorigin(self, p.origin + v_forward * 300 + '0 0 16');
		QBUILTIN(qb::setorigin, G->self, (E(p)->origin + (G->v_forward * 300.0f)) + glm::vec3(0.0f, 0.0f, 16.0f));
		// self.angles_y = p.v_angle_y + 180;
		QSETF(G->self, fld::angles_y, 413301, E(p)->v_angle.y + 180.0f);
		// vr_dummy();
		qc::vr_dummy();
		// mg3st_d = self;
		G->mg3st_d = G->self;
		// self = oldself;
		G->self = Ent (oldself);
		// mg3st_step = mg3st_step + 1; mg3st_next = time + 1;
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 1.0f;
		// return;
		return;
	}
	// if(mg3st_step == 31 || mg3st_step == 34)
	t1 = G->mg3st_step == 34.0f;
	if ((G->mg3st_step == 31.0f) || t1)
	{
		// string want = mg3st_step == 31 ? "progs/oldone.mdl" : "owned/mg3/progs/teleporter_eye.mdl";
		if (G->mg3st_step == 31.0f)
		{
			ternary_77503 = QSTR(62020, "progs/oldone.mdl");
		}
		else
		{
			ternary_77503 = QSTR(56465, "owned/mg3/progs/teleporter_eye.mdl");
		}
		want = ternary_77503;
		// VR_Test_Check(mg3st_d.model == want && (mg3st_step != 31 || mg3st_d.mg3_shub_free),
		t0 = QCPP_SEQ(E(G->mg3st_d)->model, want);
		if (QI(t0))
		{
			t1 = (G->mg3st_step != 31.0f) || E(G->mg3st_d)->mg3_shub_free;
		}
		t0 = t0 && t1;
		// sprintf("the dummy as %s (%s; free %g)", VR_Dummy_Name(mg3st_d), mg3st_d.model, mg3st_d.mg3_shub_free));
		I(OFS_RETURN) = qc::VR_Dummy_Name(G->mg3st_d.ofs ());
		QBUILTIN(qb::sprintf, QSTR(63541, "the dummy as %s (%s; free %g)"), F(OFS_RETURN), E(G->mg3st_d)->model.bits (), E(G->mg3st_d)->mg3_shub_free);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// cvar_set("vr_dummy_test", "1");
		QBUILTIN(qb::cvar_set, QSTR(51958, "vr_dummy_test"), QSTR(54853, "1"));
		// mg3st_step = mg3st_step + 1; mg3st_next = time + 0.5;
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 0.5f;
		// if(mg3st_step == 32) { cvar_set("vr_dummy_test", "1"); }
		if (G->mg3st_step == 32.0f)
		{
			QBUILTIN(qb::cvar_set, QSTR(51958, "vr_dummy_test"), QSTR(54853, "1"));
		}
		// return;
		return;
	}
	// if(mg3st_step == 32 || mg3st_step == 35)
	if ((G->mg3st_step == 32.0f) || (G->mg3st_step == 35.0f))
	{
		// T_Damage(mg3st_d, p, p, 100000);
		qc::T_Damage(G->mg3st_d.ofs (), p, p, 100000.0f);
		// mg3st_step = mg3st_step + 10; mg3st_next = time + 7;
		G->mg3st_step = G->mg3st_step + 10.0f;
		G->mg3st_next = G->time + 7.0f;
		// return;
		return;
	}
	// if(mg3st_step == 42 || mg3st_step == 45)
	if ((G->mg3st_step == 42.0f) || (G->mg3st_step == 45.0f))
	{
		// VR_Test_Check(intermission_running == 0, "killed as its enemy, it ends nothing");
		qc::VR_Test_Check(float(G->intermission_running == 0.0f), QSTR(63542, "killed as its enemy, it ends nothing"));
		// float stands = 0;
		stands = 0.0f;
		// entity e = nextent(world);
		e = QBUILTINI(qb::nextent, G->world);
		// while(e) { if(VR_IsDummy(e) && !e.vr_dummy_dead) stands++; e = nextent(e); }
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			t0 = qc::VR_IsDummy(e);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = !E(e)->vr_dummy_dead;
			}
			if (t0 && t1)
			{
				stands = stands + 1.0f;
			}
			e = QBUILTINI(qb::nextent, e);
		}
		// VR_Test_Check(stands == 1, sprintf("a dummy stands again (%g)", stands));
		t0 = stands == 1.0f;
		QBUILTIN(qb::sprintf, QSTR(63543, "a dummy stands again (%g)"), stands);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(mg3st_step == 42)
		if (G->mg3st_step == 42.0f)
		{
			// e = nextent(world);
			e = QBUILTINI(qb::nextent, G->world);
			// while(e) { if(VR_IsDummy(e)) remove(e); e = nextent(e); }
			for (;;)
			{
				frame.loop (1);
				if (!e) break;
				t0 = qc::VR_IsDummy(e) != 0.0f;
				if (QI(t0))
				{
					QBUILTIN(qb::remove, e);
				}
				e = QBUILTINI(qb::nextent, e);
			}
			// mg3st_step = 33; mg3st_next = time + 0.5;
			G->mg3st_step = 33.0f;
			G->mg3st_next = G->time + 0.5f;
			// return;
			return;
		}
		// cvar_set("vr_dummy_type", "0");
		QBUILTIN(qb::cvar_set, QSTR(51959, "vr_dummy_type"), QSTR(53525, "0"));
		// MG3_ST_Total();
		qc::MG3_ST_Total();
		// return;
		return;
	}
	// };
}

// vr_mg3_shub_test.qc:568
void MG3_ShubTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ShubTestFrame, 4);
	float request, t0;
	int os, oo, oa, oldself, oldother, oldact;
	// if(mg3st_step && time >= mg3st_next)
	if (G->mg3st_step && (G->time >= G->mg3st_next))
	{
		// entity os = self, oo = other, oa = activator;
		os = G->self.ofs ();
		oo = G->other.ofs ();
		oa = G->activator.ofs ();
		// if(mg3st_step < 20) MG3_ST_PhaseStep();
		if (G->mg3st_step < 20.0f)
		{
			qc::MG3_ST_PhaseStep();
			// else if(mg3st_step < 30) MG3_ST_EndStep();
		}
		else if (G->mg3st_step < 30.0f)
		{
			qc::MG3_ST_EndStep();
			// else if(mg3st_step < 50) MG3_ST_DummyStep();
		}
		else if (G->mg3st_step < 50.0f)
		{
			qc::MG3_ST_DummyStep();
			// else if(mg3st_step < 60) MG3_ST_ZombieStep();
		}
		else if (G->mg3st_step < 60.0f)
		{
			qc::MG3_ST_ZombieStep();
		}
		// self = os; other = oo; activator = oa;
		G->self = Ent (os);
		G->other = Ent (oo);
		G->activator = Ent (oa);
	}
	// float request = cvar_hget(cvarh_vr_mg3_shubtest);
	request = qbi::cvar_hget(G->cvarh_vr_mg3_shubtest);
	// if(!request) return;
	if (!QI(request))
	{
		return;
	}
	// cvar_set("vr_mg3_shubtest", "0");
	QBUILTIN(qb::cvar_set, QSTR(52675, "vr_mg3_shubtest"), QSTR(53525, "0"));
	// if(!VR_Player()) return;
	t0 = QBUILTINF(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	if (!QI(t0))
	{
		return;
	}
	// entity oldself = self, oldother = other, oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// if(request == 1) MG3_ST_Report();
	if (request == 1.0f)
	{
		qc::MG3_ST_Report();
		// else if(!MG3_Shub_Available()) dprint("mg3shubtest: the Dawn of the Machine data is not there (no Shub)\n");
	}
	else
	{
		t0 = qc::MG3_Shub_Available();
		if (!QI(t0))
		{
			QBUILTIN(qb::dprint, QSTR(63544, "mg3shubtest: the Dawn of the Machine data is not there (no S..."));
			// else if(request == 2) { mg3st_step = 1; mg3st_next = time; }
		}
		else if (request == 2.0f)
		{
			G->mg3st_step = 1.0f;
			G->mg3st_next = G->time;
			// else if(request == 4) { mg3st_step = 20; mg3st_next = time; }
		}
		else if (request == 4.0f)
		{
			G->mg3st_step = 20.0f;
			G->mg3st_next = G->time;
			// else if(request == 3)
		}
		else if (request == 3.0f)
		{
			// if(mapname != "boss2") dprint("mg3shubtest: Dawn of the Machine's boss2 needed\n");
			if (QI(QCPP_SNE(G->mapname, QSTR(55734, "boss2"))))
			{
				QBUILTIN(qb::dprint, QSTR(63545, "mg3shubtest: Dawn of the Machine's boss2 needed\n"));
				// else { mg3st_step = 50; mg3st_next = time; }
			}
			else
			{
				G->mg3st_step = 50.0f;
				G->mg3st_next = G->time;
				// else if(request == 5) { mg3st_step = 30; mg3st_next = time; }
			}
		}
		else if (request == 5.0f)
		{
			G->mg3st_step = 30.0f;
			G->mg3st_next = G->time;
			// else dprint(sprintf("mg3shubtest: unknown request %g\n", request));
		}
		else
		{
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63546, "mg3shubtest: unknown request %g\n"), request));
			// self = oldself; other = oldother; activator = oldact;
		}
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_ST_Total ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ST_Total ();
	QCPP_DONEG();
}
void MG3_ST_TargetUse ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ST_TargetUse ();
	QCPP_DONEG();
}
void MG3_ST_Count ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_ST_Count (I(OFS_PARM0));
}
void MG3_ST_Report ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ST_Report ();
	QCPP_DONEG();
}
void MG3_ST_Shub ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG3_ST_Shub (I(OFS_PARM0));
}
void MG3_ST_Wake ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ST_Wake (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void MG3_ST_KillChildren ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_ST_KillChildren (I(OFS_PARM0), F(OFS_PARM1));
}
void MG3_ST_Attacks ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ST_Attacks (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void MG3_ST_Mark ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ST_Mark ();
	QCPP_DONEG();
}
void MG3_ST_Made ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_ST_Made (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void MG3_ST_MadeStr ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG3_ST_MadeStr ();
}
void MG3_ST_PhaseStep ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ST_PhaseStep ();
	QCPP_DONEG();
}
void MG3_ST_EndStep ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ST_EndStep ();
	QCPP_DONEG();
}
void MG3_ST_SZombies ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_ST_SZombies (F(OFS_PARM0));
}
void MG3_ST_ZombieStep ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ST_ZombieStep ();
	QCPP_DONEG();
}
void MG3_ST_DummyStep ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ST_DummyStep ();
	QCPP_DONEG();
}
void MG3_ShubTestFrame ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ShubTestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
