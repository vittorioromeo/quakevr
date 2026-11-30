// vr_footstep_test.cpp -- the game code of QuakeC's vr_footstep_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "game_globals.h"
#include "game_fields.h"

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
constexpr int flags = 76;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int solid = 9;
constexpr int goalentity = 88;
constexpr int movetarget = 516;
constexpr int ideal_yaw = 85;
constexpr int pausetime = 515;
constexpr int enemy = 75;
constexpr int show_hostile = 490;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int traceline = 15;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int vectoyaw = 12;
constexpr int localcmd = 39;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// vr_footstep_test.qc:26
glm::vec3 VR_FST_Way ()
{
	QCPP_ENTERF(21245, 4);
	float most, a, len;
	int p;
	glm::vec3 best, d;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// vector best = '1 0 0';
	best = glm::vec3(1.0f, 0.0f, 0.0f);
	// float most = 0;
	most = 0.0f;
	// for(float a = 0; a < 360; a = a + 45)
	a = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(a < 360.0f)) break;
		// vector d = '0 0 0';
		d = glm::vec3(0.0f, 0.0f, 0.0f);
		// d_x = cos(a);
		d.x = qbi::cos(a);
		// d_y = sin(a);
		d.y = qbi::sin(a);
		// traceline(p.origin, p.origin + d * 4000, TRUE, p);
		QBUILTIN(qb::traceline, E(p)->origin, E(p)->origin + (d * 4000.0f), G->TRUE_, p);
		// float len = vlen(trace_endpos - p.origin);
		len = qbi::vlen(G->trace_endpos - E(p)->origin);
		// if(len > most)
		if (len > most)
		{
			// most = len;
			most = len;
			// best = d;
			best = d;
		}
		// }
		a = a + 45.0f;
	}
	// return best;
	return QRET(best);
}

// vr_footstep_test.qc:48
float VR_FST_Spawn ()
{
	QCPP_ENTERF(21246, 2);
	// if(vr_fst_case == 1) { monster_army(); }
	if (G->vr_fst_case == 1.0f)
	{
		qc::monster_army();
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(vr_fst_case == 2) { monster_enforcer(); }
	if (G->vr_fst_case == 2.0f)
	{
		qc::monster_enforcer();
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(vr_fst_case == 3) { monster_knight(); }
	if (G->vr_fst_case == 3.0f)
	{
		qc::monster_knight();
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(vr_fst_case == 4) { monster_hell_knight(); }
	if (G->vr_fst_case == 4.0f)
	{
		qc::monster_hell_knight();
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(vr_fst_case == 5) { monster_zombie(); }
	if (G->vr_fst_case == 5.0f)
	{
		qc::monster_zombie();
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(vr_fst_case == 6) { monster_ogre(); }
	if (G->vr_fst_case == 6.0f)
	{
		qc::monster_ogre();
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(vr_fst_case == 7) { monster_demon1(); }
	if (G->vr_fst_case == 7.0f)
	{
		qc::monster_demon1();
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(vr_fst_case == 8) { monster_shambler(); }
	if (G->vr_fst_case == 8.0f)
	{
		qc::monster_shambler();
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else { return FALSE; }
	return QRET(0.0f);
}

// vr_footstep_test.qc:62
int VR_FST_Class ()
{
	QCPP_ENTERF(21247, 2);
	// if(vr_fst_case == 1) { return "monster_army"; }
	if (G->vr_fst_case == 1.0f)
	{
		return QRET(QSTR(53651, "monster_army"));
	}
	// if(vr_fst_case == 2) { return "monster_enforcer"; }
	if (G->vr_fst_case == 2.0f)
	{
		return QRET(QSTR(53646, "monster_enforcer"));
	}
	// if(vr_fst_case == 3) { return "monster_knight"; }
	if (G->vr_fst_case == 3.0f)
	{
		return QRET(QSTR(53524, "monster_knight"));
	}
	// if(vr_fst_case == 4) { return "monster_hell_knight"; }
	if (G->vr_fst_case == 4.0f)
	{
		return QRET(QSTR(53638, "monster_hell_knight"));
	}
	// if(vr_fst_case == 5) { return "monster_zombie"; }
	if (G->vr_fst_case == 5.0f)
	{
		return QRET(QSTR(53635, "monster_zombie"));
	}
	// if(vr_fst_case == 6) { return "monster_ogre"; }
	if (G->vr_fst_case == 6.0f)
	{
		return QRET(QSTR(53624, "monster_ogre"));
	}
	// if(vr_fst_case == 7) { return "monster_demon1"; }
	if (G->vr_fst_case == 7.0f)
	{
		return QRET(QSTR(53520, "monster_demon1"));
	}
	// return "monster_shambler";
	return QRET(QSTR(53630, "monster_shambler"));
}

// vr_footstep_test.qc:75
glm::vec3 VR_FST_At (float dist)
{
	QCPP_ENTERF(21248, 7);
	// traceline(vr_fst_home, vr_fst_home + vr_fst_way * dist, TRUE, world);
	QBUILTIN(qb::traceline, G->vr_fst_home, G->vr_fst_home + (G->vr_fst_way * dist), G->TRUE_, G->world);
	// return trace_endpos - vr_fst_way * 32;
	return QRET(G->trace_endpos - (G->vr_fst_way * 32.0f));
}

// vr_footstep_test.qc:81
void VR_FST_Next ()
{
	QCPP_ENTERF(21249, 3);
	float t0;
	int oldself;
	// vr_fst_case = vr_fst_case + 1;
	G->vr_fst_case = G->vr_fst_case + 1.0f;
	// if(cvar_hget(cvarh_vr_footstep_test) >= 100 && vr_fst_case == 2)
	t0 = qbi::cvar_hget(G->cvarh_vr_footstep_test) >= 100.0f;
	if (t0 && (G->vr_fst_case == 2.0f))
	{
		// vr_fst_case = 6; // (the lone runs: the grunt to compare with, then the heavy ones)
		G->vr_fst_case = 6.0f;
	}
	// vr_fst_phase = 0;
	G->vr_fst_phase = 0.0f;
	// entity oldself = self;
	oldself = G->self;
	// self = spawn();
	G->self = QBUILTINI(qb::spawn);
	// self.classname = VR_FST_Class();
	I(OFS_RETURN) = qc::VR_FST_Class();
	QSETI(G->self, fld::classname, 741915, I(OFS_RETURN));
	// setorigin(self, VR_FST_At(120));
	QSETV(OFS_RETURN, qc::VR_FST_At(120.0f));
	QBUILTIN(qb::setorigin, G->self, QV(OFS_RETURN));
	// self.angles_y = vectoyaw(vr_fst_way);
	QBUILTIN(qb::vectoyaw, G->vr_fst_way);
	QSETF(G->self, fld::angles_y, 741924, F(OFS_RETURN));
	// if(!VR_FST_Spawn())
	t0 = qc::VR_FST_Spawn();
	if (!QI(t0))
	{
		// vr_fst_mon = world;
		G->vr_fst_mon = G->world;
		// self = oldself;
		G->self = oldself;
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_fst_mon = self;
	G->vr_fst_mon = G->self;
	// self = oldself;
	G->self = oldself;
	// vr_fst_phase = 0;
	G->vr_fst_phase = 0.0f;
	// vr_fst_until = time + 0.3; // (its spawn's walkmonster_start takes a frame or two)
	G->vr_fst_until = G->time + 0.300000012f;
	// };
	QCPP_LEAVE(); return;
}

// vr_footstep_test.qc:106
void VR_Footstep_TestFrame ()
{
	QCPP_ENTERF(21250, 2);
	float req, i, t0;
	int p, oself, oldself;
	glm::vec3 v0;
	// float req = rint(cvar_hget(cvarh_vr_footstep_test));
	req = qbi::rint(qbi::cvar_hget(G->cvarh_vr_footstep_test));
	// if(req <= 0)
	if (req <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!p)
	if (!p)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!vr_fst_goal)
	if (!G->vr_fst_goal)
	{
		// p.flags = p.flags | FL_NOTARGET | FL_GODMODE;
		QSETF(p, fld::flags, 741956, (float)((int)(float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_) | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// vr_fst_home = p.origin;
		G->vr_fst_home = E(p)->origin;
		// vr_fst_way = VR_FST_Way();
		G->vr_fst_way = qc::VR_FST_Way();
		// vr_fst_goal = spawn();
		G->vr_fst_goal = QBUILTINI(qb::spawn);
		// vr_fst_goal.classname = "vr_fst_goal";
		QSETI(G->vr_fst_goal, fld::classname, 741963, QSTR(73845, "vr_fst_goal"));
		// vr_fst_prey = spawn();
		G->vr_fst_prey = QBUILTINI(qb::spawn);
		// vr_fst_prey.classname = "vr_fst_prey";
		QSETI(G->vr_fst_prey, fld::classname, 741967, QSTR(73846, "vr_fst_prey"));
		// vr_fst_prey.health = 100;
		QSETF(G->vr_fst_prey, fld::health, 741969, 100.0f);
		// vr_fst_prey.takedamage = DAMAGE_NO;
		QSETF(G->vr_fst_prey, fld::takedamage, 741971, 0.0f);
		// vr_fst_prey.flags = FL_NOTARGET;
		QSETF(G->vr_fst_prey, fld::flags, 741973, G->VR_HANDGUARD_MAIN_);
		// vr_fst_case = 0;
		G->vr_fst_case = 0.0f;
		// if(req == 2)
		if (req == 2.0f)
		{
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			QSETF(p, fld::flags, 741982, t0);
			// for(float i = 0; i < 32; i = i + 1)
			i = 0.0f;
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(i < 32.0f)) break;
				// entity oself = self;
				oself = G->self;
				// self = spawn();
				G->self = QBUILTINI(qb::spawn);
				// self.classname = "monster_army";
				QSETI(G->self, fld::classname, 741990, QSTR(53651, "monster_army"));
				// setorigin(self, VR_FST_At(200 + floor(i / 6) * 48) + '0 1 0' * ((i - floor(i / 6) * 6) * 40 - 100));
				t0 = qbi::floor(i / 6.0f) * 48.0f;
				QSETV(OFS_RETURN, qc::VR_FST_At(200.0f + t0));
				v0 = QV(OFS_RETURN);
				t0 = qbi::floor(i / 6.0f) * 6.0f;
				QBUILTIN(qb::setorigin, G->self, v0 + (glm::vec3(0.0f, 1.0f, 0.0f) * (((i - t0) * 40.0f) - 100.0f)));
				// monster_army();
				qc::monster_army();
				// self = oself;
				G->self = oself;
				// }
				i = i + 1.0f;
			}
			// vr_fst_case = 999;
			G->vr_fst_case = 999.0f;
			// vr_fst_until = time + 0.5; // (their spawns' walkmonster_start)
			G->vr_fst_until = G->time + 0.5f;
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_FST_Next();
		qc::VR_FST_Next();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_fst_case == 999)
	if (G->vr_fst_case == 999.0f)
	{
		// if(time >= vr_fst_until)
		if (G->time >= G->vr_fst_until)
		{
			// VR_MonstersTest_Run(2); // (each hunts you)
			qc::VR_MonstersTest_Run(2.0f);
			// vr_fst_case = 1000;
			G->vr_fst_case = 1000.0f;
			// vr_fst_until = time + 8;
			G->vr_fst_until = G->time + 8.0f;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_fst_case >= 1000)
	if (G->vr_fst_case >= 1000.0f)
	{
		// if(time >= vr_fst_until && vr_fst_case == 1000)
		if ((G->time >= G->vr_fst_until) && (G->vr_fst_case == 1000.0f))
		{
			// vr_fst_case = 1001;
			G->vr_fst_case = 1001.0f;
			// localcmd("vr_footstep_info\nvr_footstep_report\n");
			QBUILTIN(qb::localcmd, QSTR(73848, "vr_footstep_info\nvr_footstep_report\n"));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(req >= 100 && vr_fst_mon)
	if ((req >= 100.0f) && QF(G->vr_fst_mon))
	{
		// p.movetype = MOVETYPE_NOCLIP; // (held there through whatever is in the way)
		QSETF(p, fld::movetype, 742040, G->FL_CLIENT_);
		// p.velocity = '0 0 0';
		QSETV3(p, fld::velocity, 742042, glm::vec3(0.0f, 0.0f, 0.0f));
		// setorigin(p, vr_fst_mon.origin - vr_fst_way * req);
		QBUILTIN(qb::setorigin, p, E(G->vr_fst_mon)->origin - (G->vr_fst_way * req));
	}
	// if(!vr_fst_mon)
	if (!G->vr_fst_mon)
	{
		// if(vr_fst_case > 0)
		if (G->vr_fst_case > 0.0f)
		{
			// vr_fst_case = 1000;
			G->vr_fst_case = 1000.0f;
			// vr_fst_until = time;
			G->vr_fst_until = G->time;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time < vr_fst_until)
	if (G->time < G->vr_fst_until)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity oldself = self;
	oldself = G->self;
	// if(vr_fst_phase == 0)
	if (G->vr_fst_phase == 0.0f)
	{
		// setorigin(vr_fst_goal, VR_FST_At(2000));
		QSETV(OFS_RETURN, qc::VR_FST_At(2000.0f));
		QBUILTIN(qb::setorigin, G->vr_fst_goal, QV(OFS_RETURN));
		// vr_fst_goal.solid = SOLID_NOT;
		QSETF(G->vr_fst_goal, fld::solid, 742067, 0.0f);
		// self = vr_fst_mon;
		G->self = G->vr_fst_mon;
		// self.goalentity = vr_fst_goal;
		QSETI(G->self, fld::goalentity, 742070, G->vr_fst_goal);
		// self.movetarget = vr_fst_goal;
		QSETI(G->self, fld::movetarget, 742072, G->vr_fst_goal);
		// self.ideal_yaw = vectoyaw(vr_fst_way);
		QBUILTIN(qb::vectoyaw, G->vr_fst_way);
		QSETF(G->self, fld::ideal_yaw, 742076, F(OFS_RETURN));
		// self.pausetime = 0;
		QSETF(G->self, fld::pausetime, 742078, 0.0f);
		// self.th_walk();
		QCALLD(E(G->self)->th_walk);
		// self = oldself;
		G->self = oldself;
		// vr_fst_phase = 1;
		G->vr_fst_phase = 1.0f;
		// vr_fst_until = time + 3.2;
		G->vr_fst_until = G->time + 3.20000005f;
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_fst_phase == 1)
	if (G->vr_fst_phase == 1.0f)
	{
		// setorigin(vr_fst_prey, vr_fst_home - vr_fst_way * 3000 - '0 0 4000');
		QBUILTIN(qb::setorigin, G->vr_fst_prey, (G->vr_fst_home - (G->vr_fst_way * 3000.0f)) - glm::vec3(0.0f, 0.0f, 4000.0f));
		// self = vr_fst_mon;
		G->self = G->vr_fst_mon;
		// self.enemy = vr_fst_prey;
		QSETI(G->self, fld::enemy, 742095, G->vr_fst_prey);
		// self.goalentity = vr_fst_prey;
		QSETI(G->self, fld::goalentity, 742097, G->vr_fst_prey);
		// self.show_hostile = 0;
		QSETF(G->self, fld::show_hostile, 742099, 0.0f);
		// self.th_run();
		QCALLD(E(G->self)->th_run);
		// self = oldself;
		G->self = oldself;
		// vr_fst_phase = 2;
		G->vr_fst_phase = 2.0f;
		// vr_fst_until = time + 3.2;
		G->vr_fst_until = G->time + 3.20000005f;
		// };
		QCPP_LEAVE(); return;
	}
	// remove(vr_fst_mon);
	QBUILTIN(qb::remove, G->vr_fst_mon);
	// VR_FST_Next();
	qc::VR_FST_Next();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FST_Way ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FST_Way ();
	QSETV(OFS_RETURN, r);
}
void VR_FST_Spawn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FST_Spawn ();
}
void VR_FST_Class ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_FST_Class ();
}
void VR_FST_At ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FST_At (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_FST_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_FST_Next ();
	QCPP_DONEG();
}
void VR_Footstep_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Footstep_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#else // (a release: the QuakeC's empty stubs)

namespace qc
{
void VR_Footstep_TestFrame ()
{
	QCPP_ENTERF(21250, 2);
	QCPP_LEAVE(); return;
}
} // namespace qc

namespace qct
{
void VR_Footstep_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Footstep_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
