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
#include "gview/vr_footstep_test.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FST_Way = 21245;
constexpr int VR_FST_Spawn = 21246;
constexpr int VR_FST_Class = 21247;
constexpr int VR_FST_At = 21248;
constexpr int VR_FST_Next = 21249;
constexpr int VR_Footstep_TestFrame = 21250;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm vr_footstep_info_nl_vr_footstep {73848}; // "vr_footstep_info\nvr_footstep_report\n"
constexpr game::StrImm vr_fst_goal {73845}; // "vr_fst_goal"
constexpr game::StrImm vr_fst_prey {73846}; // "vr_fst_prey"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_footstep_test.qc:26
glm::vec3 VR_FST_Way ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FST_Way);
	float most, a, len;
	int p;
	glm::vec3 best, d;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// vector best = '1 0 0';
	best = glm::vec3 (1.0f, 0.0f, 0.0f);
	// float most = 0;
	most = 0.0f;
	// for(float a = 0; a < 360; a = a + 45)
	a = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(a < 360.0f))
			break;
		// vector d = '0 0 0';
		d = glm::vec3 (0.0f, 0.0f, 0.0f);
		// d_x = cos(a);
		d.x = qbi::cos (a);
		// d_y = sin(a);
		d.y = qbi::sin (a);
		// traceline(p.origin, p.origin + d * 4000, TRUE, p);
		bi::traceline (E (p)->origin, E (p)->origin + (d * 4000.0f), G->TRUE_, Ent (p));
		// float len = vlen(trace_endpos - p.origin);
		len = qbi::vlen (G->trace_endpos - E (p)->origin);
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
	return best;
}

// vr_footstep_test.qc:48
float VR_FST_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FST_Spawn);
	// if(vr_fst_case == 1) { monster_army(); }
	if (G->vr_fst_case == 1.0f)
	{
		qc::monster_army ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(vr_fst_case == 2) { monster_enforcer(); }
	if (G->vr_fst_case == 2.0f)
	{
		qc::monster_enforcer ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(vr_fst_case == 3) { monster_knight(); }
	if (G->vr_fst_case == 3.0f)
	{
		qc::monster_knight ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(vr_fst_case == 4) { monster_hell_knight(); }
	if (G->vr_fst_case == 4.0f)
	{
		qc::monster_hell_knight ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(vr_fst_case == 5) { monster_zombie(); }
	if (G->vr_fst_case == 5.0f)
	{
		qc::monster_zombie ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(vr_fst_case == 6) { monster_ogre(); }
	if (G->vr_fst_case == 6.0f)
	{
		qc::VR_AGR_StockOgre (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(vr_fst_case == 7) { monster_demon1(); }
	if (G->vr_fst_case == 7.0f)
	{
		qc::monster_demon1 (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(vr_fst_case == 8) { monster_shambler(); }
	if (G->vr_fst_case == 8.0f)
	{
		qc::monster_shambler (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else { return FALSE; }
	return 0.0f;
}

// vr_footstep_test.qc:62
game::Str VR_FST_Class ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FST_Class);
	// if(vr_fst_case == 1) { return "monster_army"; }
	if (G->vr_fst_case == 1.0f)
	{
		return qstr::monster_army;
	}
	// if(vr_fst_case == 2) { return "monster_enforcer"; }
	if (G->vr_fst_case == 2.0f)
	{
		return qstr::monster_enforcer;
	}
	// if(vr_fst_case == 3) { return "monster_knight"; }
	if (G->vr_fst_case == 3.0f)
	{
		return qstr::monster_knight;
	}
	// if(vr_fst_case == 4) { return "monster_hell_knight"; }
	if (G->vr_fst_case == 4.0f)
	{
		return qstr::monster_hell_knight;
	}
	// if(vr_fst_case == 5) { return "monster_zombie"; }
	if (G->vr_fst_case == 5.0f)
	{
		return qstr::monster_zombie;
	}
	// if(vr_fst_case == 6) { return "monster_ogre"; }
	if (G->vr_fst_case == 6.0f)
	{
		return qstr::monster_ogre;
	}
	// if(vr_fst_case == 7) { return "monster_demon1"; }
	if (G->vr_fst_case == 7.0f)
	{
		return qstr::monster_demon1;
	}
	// return "monster_shambler";
	return qstr::monster_shambler;
}

// vr_footstep_test.qc:75
glm::vec3 VR_FST_At (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FST_At);
	// traceline(vr_fst_home, vr_fst_home + vr_fst_way * dist, TRUE, world);
	bi::traceline (G->vr_fst_home, G->vr_fst_home + (G->vr_fst_way * dist), G->TRUE_, G->world);
	// return trace_endpos - vr_fst_way * 32;
	return G->trace_endpos - (G->vr_fst_way * 32.0f);
}

// vr_footstep_test.qc:81
void VR_FST_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FST_Next);
	float t0;
	int oldself;
	// vr_fst_case = vr_fst_case + 1;
	G->vr_fst_case = G->vr_fst_case + 1.0f;
	// if(cvar_hget(cvarh_vr_footstep_test) >= 100 && vr_fst_case == 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_footstep_test) >= 100.0f;
	if (t0 && (G->vr_fst_case == 2.0f))
	{
		// vr_fst_case = 6; // (the lone runs: the grunt to compare with, then the heavy ones)
		G->vr_fst_case = 6.0f;
	}
	// vr_fst_phase = 0;
	G->vr_fst_phase = 0.0f;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// self.classname = VR_FST_Class();
	I (OFS_RETURN) = qc::VR_FST_Class ().id ();
	game::self ().set (&qfields::classname, game::Str (I (OFS_RETURN)));
	// setorigin(self, VR_FST_At(120));
	QSETV (OFS_RETURN, qc::VR_FST_At (120.0f));
	bi::setorigin (G->self, QV (OFS_RETURN));
	// self.angles_y = vectoyaw(vr_fst_way);
	bi::vectoyaw (G->vr_fst_way);
	QSETF (G->self, fld::angles_y, 741924, F (OFS_RETURN));
	// if(!VR_FST_Spawn())
	t0 = qc::VR_FST_Spawn ();
	if (!QI (t0))
	{
		// vr_fst_mon = world;
		G->vr_fst_mon = G->world;
		// self = oldself;
		G->self = Ent (oldself);
		// return;
		return;
	}
	// vr_fst_mon = self;
	G->vr_fst_mon = G->self;
	// self = oldself;
	G->self = Ent (oldself);
	// vr_fst_phase = 0;
	G->vr_fst_phase = 0.0f;
	// vr_fst_until = time + 0.3; // (its spawn's walkmonster_start takes a frame or two)
	G->vr_fst_until = G->time + 0.300000012f;
	// };
}

// vr_footstep_test.qc:106
void VR_Footstep_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Footstep_TestFrame);
	float req, i, t0;
	int p, oself, oldself;
	glm::vec3 v0;
	// float req = rint(cvar_hget(cvarh_vr_footstep_test));
	req = qbi::rint (qbi::cvar_hget (G->cvarh_vr_footstep_test));
	// if(req <= 0)
	if (req <= 0.0f)
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!p)
	if (!p)
	{
		// return;
		return;
	}
	// if(!vr_fst_goal)
	if (!G->vr_fst_goal)
	{
		// p.flags = p.flags | FL_NOTARGET | FL_GODMODE;
		Ent (p).set (&qfields::flags,
		             (float)((int)(float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_) |
		                     (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// vr_fst_home = p.origin;
		G->vr_fst_home = E (p)->origin;
		// vr_fst_way = VR_FST_Way();
		G->vr_fst_way = qc::VR_FST_Way ();
		// vr_fst_goal = spawn();
		G->vr_fst_goal = Ent (bi::spawn ().ofs ());
		// vr_fst_goal.classname = "vr_fst_goal";
		G->vr_fst_goal.set (&qfields::classname, qstr::vr_fst_goal);
		// vr_fst_prey = spawn();
		G->vr_fst_prey = Ent (bi::spawn ().ofs ());
		// vr_fst_prey.classname = "vr_fst_prey";
		G->vr_fst_prey.set (&qfields::classname, qstr::vr_fst_prey);
		// vr_fst_prey.health = 100;
		G->vr_fst_prey.set (&qfields::health, 100.0f);
		// vr_fst_prey.takedamage = DAMAGE_NO;
		G->vr_fst_prey.set (&qfields::takedamage, 0.0f);
		// vr_fst_prey.flags = FL_NOTARGET;
		G->vr_fst_prey.set (&qfields::flags, G->VR_HANDGUARD_MAIN_);
		// vr_fst_case = 0;
		G->vr_fst_case = 0.0f;
		// if(req == 2)
		if (req == 2.0f)
		{
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// for(float i = 0; i < 32; i = i + 1)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < 32.0f))
					break;
				// entity oself = self;
				oself = G->self.ofs ();
				// self = spawn();
				G->self = Ent (bi::spawn ().ofs ());
				// self.classname = "monster_army";
				game::self ().set (&qfields::classname, qstr::monster_army);
				// setorigin(self, VR_FST_At(200 + floor(i / 6) * 48) + '0 1 0' * ((i - floor(i / 6) * 6) * 40 - 100));
				t0 = qbi::floor (i / 6.0f) * 48.0f;
				v0 = qc::VR_FST_At (200.0f + t0);
				t0 = qbi::floor (i / 6.0f) * 6.0f;
				bi::setorigin (G->self, v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * (((i - t0) * 40.0f) - 100.0f)));
				// monster_army();
				qc::monster_army ();
				// self = oself;
				G->self = Ent (oself);
				// }
				i = i + 1.0f;
			}
			// vr_fst_case = 999;
			G->vr_fst_case = 999.0f;
			// vr_fst_until = time + 0.5; // (their spawns' walkmonster_start)
			G->vr_fst_until = G->time + 0.5f;
			// return;
			return;
		}
		// VR_FST_Next();
		qc::VR_FST_Next ();
		// return;
		return;
	}
	// if(vr_fst_case == 999)
	if (G->vr_fst_case == 999.0f)
	{
		// if(time >= vr_fst_until)
		if (G->time >= G->vr_fst_until)
		{
			// VR_MonstersTest_Run(2); // (each hunts you)
			qc::VR_MonstersTest_Run (2.0f);
			// vr_fst_case = 1000;
			G->vr_fst_case = 1000.0f;
			// vr_fst_until = time + 8;
			G->vr_fst_until = G->time + 8.0f;
		}
		// return;
		return;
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
			bi::localcmd (qstr::vr_footstep_info_nl_vr_footstep);
		}
		// return;
		return;
	}
	// if(req >= 100 && vr_fst_mon)
	if ((req >= 100.0f) && G->vr_fst_mon.bits ())
	{
		// p.movetype = MOVETYPE_NOCLIP; // (held there through whatever is in the way)
		Ent (p).set (&qfields::movetype, G->FL_CLIENT_);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(p, vr_fst_mon.origin - vr_fst_way * req);
		bi::setorigin (Ent (p), E (G->vr_fst_mon)->origin - (G->vr_fst_way * req));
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
		return;
	}
	// if(time < vr_fst_until)
	if (G->time < G->vr_fst_until)
	{
		// return;
		return;
	}
	// entity oldself = self;
	oldself = G->self.ofs ();
	// if(vr_fst_phase == 0)
	if (G->vr_fst_phase == 0.0f)
	{
		// setorigin(vr_fst_goal, VR_FST_At(2000));
		QSETV (OFS_RETURN, qc::VR_FST_At (2000.0f));
		bi::setorigin (G->vr_fst_goal, QV (OFS_RETURN));
		// vr_fst_goal.solid = SOLID_NOT;
		G->vr_fst_goal.set (&qfields::solid, 0.0f);
		// self = vr_fst_mon;
		G->self = G->vr_fst_mon;
		// self.goalentity = vr_fst_goal;
		game::self ().set (&qfields::goalentity, G->vr_fst_goal);
		// self.movetarget = vr_fst_goal;
		game::self ().set (&qfields::movetarget, G->vr_fst_goal);
		// self.ideal_yaw = vectoyaw(vr_fst_way);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (G->vr_fst_way));
		// self.pausetime = 0;
		game::self ().set (&qfields::pausetime, 0.0f);
		// self.th_walk();
		QCALLD (E (G->self)->th_walk);
		// self = oldself;
		G->self = Ent (oldself);
		// vr_fst_phase = 1;
		G->vr_fst_phase = 1.0f;
		// vr_fst_until = time + 3.2;
		G->vr_fst_until = G->time + 3.20000005f;
		// };
		return;
	}
	// else if(vr_fst_phase == 1)
	if (G->vr_fst_phase == 1.0f)
	{
		// setorigin(vr_fst_prey, vr_fst_home - vr_fst_way * 3000 - '0 0 4000');
		bi::setorigin (G->vr_fst_prey, (G->vr_fst_home - (G->vr_fst_way * 3000.0f)) - glm::vec3 (0.0f, 0.0f, 4000.0f));
		// self = vr_fst_mon;
		G->self = G->vr_fst_mon;
		// self.enemy = vr_fst_prey;
		game::self ().set (&qfields::enemy, G->vr_fst_prey);
		// self.goalentity = vr_fst_prey;
		game::self ().set (&qfields::goalentity, G->vr_fst_prey);
		// self.show_hostile = 0;
		game::self ().set (&qfields::show_hostile, 0.0f);
		// self.th_run();
		QCALLD (E (G->self)->th_run);
		// self = oldself;
		G->self = Ent (oldself);
		// vr_fst_phase = 2;
		G->vr_fst_phase = 2.0f;
		// vr_fst_until = time + 3.2;
		G->vr_fst_until = G->time + 3.20000005f;
		// };
		return;
	}
	// remove(vr_fst_mon);
	bi::remove (G->vr_fst_mon);
	// VR_FST_Next();
	qc::VR_FST_Next ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FST_Way ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FST_Way ();
	QSETV (OFS_RETURN, r);
}
void VR_FST_Spawn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FST_Spawn ();
}
void VR_FST_Class ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FST_Class ().id ();
}
void VR_FST_At ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FST_At (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_FST_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_FST_Next ();
	QCPP_DONEG ();
}
void VR_Footstep_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Footstep_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#else // (a release: the QuakeC's empty stubs)

namespace // (the tests' fnum and FnFrame above are inside QVR_TESTS: the stubs' own, the same numbers)
{
namespace fnum
{
constexpr int VR_Footstep_TestFrame = 21250;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{
void VR_Footstep_TestFrame ()
{
	const FnFrame frame (fnum::VR_Footstep_TestFrame);
}
} // namespace qc

namespace qct
{
void VR_Footstep_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Footstep_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
