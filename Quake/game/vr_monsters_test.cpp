// vr_monsters_test.cpp -- the game code of QuakeC's vr_monsters_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "gview/vr_monsters_test.h"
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
constexpr int flags = 76;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int nextent = 41;
constexpr int traceline = 15;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int bprint = 21;
constexpr int findflags = 304;
constexpr int cvar_set = 49;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MonstersTest_Run = 4787;
constexpr int VR_MonstersTest_HitProbe = 4788;
constexpr int VR_MonstersTest_Frame = 4789;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_monsters_test.qc:9
void VR_MonstersTest_Run (float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonstersTest_Run, 4);
	float live, dead, awake, waiting, acted, sees, t0, t1;
	int p, oself, oother, oact, e;
	glm::vec3 v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// float live = 0, dead = 0, awake = 0, waiting = 0, acted = 0;
	live = 0.0f;
	dead = 0.0f;
	awake = 0.0f;
	waiting = 0.0f;
	acted = 0.0f;
	// entity oself = self, oother = other, oact = activator;
	oself = G->self.ofs ();
	oother = G->other.ofs ();
	oact = G->activator.ofs ();
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.MG_deferred || AD_TestWaiting(e)) // (AD support: AD's own delayed monsters too)
		t0 = E(e)->MG_deferred;
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			F(OFS_RETURN) = qc::AD_TestWaiting(e);
		}
		if (t0 || F(OFS_RETURN))
		{
			// if(xRequest == 4)
			if (xRequest == 4.0f)
			{
				// self = e;
				G->self = game::Ent (e);
				// activator = p;
				G->activator = game::Ent (p);
				// self.use(); // MG_MonsterActivate (AD support: AD_MonsterActivate, AD's monster_spawn)
				QCALLD(E(G->self)->use);
				// acted++;
				acted = acted + 1.0f;
				// else
				// waiting++;
			}
			else
			{
				waiting = waiting + 1.0f;
				// continue;
				// if(!(e.flags & FL_MONSTER))
			}
		}
		else if (!QI((float)((int)E(e)->flags & (int)G->FL_MONSTER_)))
		{
			// continue;
			// if(e.health <= 0 || e.deadflag != DEAD_NO)
		}
		else
		{
			t0 = E(e)->health <= 0.0f;
			if (!QI(t0))
			{
				t1 = E(e)->deadflag != G->cVR_OffHand;
			}
			if (t0 || t1)
			{
				// dead++;
				dead = dead + 1.0f;
				// continue;
				// if(p && xRequest == 2 && e.enemy != p && AD_Run(e))
			}
			else
			{
				t0 = QF(p) && (xRequest == 2.0f);
				if (QI(t0))
				{
					t1 = E(e)->enemy.ofs () != p;
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					F(OFS_RETURN) = qc::AD_Run(e);
				}
				if (t0 && F(OFS_RETURN))
				{
					// self = e;
					G->self = game::Ent (e);
					// if(AD_TestWake(p)) acted++; // AD support: AD's monsters by AD's AI
					t0 = qc::AD_TestWake(p) != 0.0f;
					if (QI(t0))
					{
						acted = acted + 1.0f;
					}
					// else if(p && xRequest == 2 && e.enemy != p && e.th_run)
				}
				else
				{
					t0 = QF(p) && (xRequest == 2.0f);
					if (QI(t0))
					{
						t1 = E(e)->enemy.ofs () != p;
					}
					t0 = t0 && t1;
					if (t0 && E(e)->th_run.bits ())
					{
						// self = e;
						G->self = game::Ent (e);
						// self.enemy = p;
						game::self ().set (&qfields::enemy, game::Ent (p));
						// FoundTarget();
						qc::FoundTarget();
						// acted++;
						acted = acted + 1.0f;
						// else if(p && xRequest == 3 && e.takedamage)
					}
					else if ((QF(p) && (xRequest == 3.0f)) && E(e)->takedamage)
					{
						// self = oself;
						G->self = game::Ent (oself);
						// T_Damage(e, p, p, e.health + 1);
						qc::T_Damage(e, p, p, E(e)->health + 1.0f);
						// acted++;
						acted = acted + 1.0f;
					}
					// live++;
				}
				live = live + 1.0f;
				// if(xRequest == 1)
				if (xRequest == 1.0f)
				{
					// float sees = 0;
					sees = 0.0f;
					// if(p)
					if (p)
					{
						// traceline(e.origin + e.view_ofs, p.origin + p.view_ofs, TRUE, e);
						v0 = E(e)->origin + E(e)->view_ofs;
						QBUILTIN(qb::traceline, v0, E(p)->origin + E(p)->view_ofs, G->TRUE_, e);
						// sees = trace_fraction == 1;
						sees = G->trace_fraction == 1.0f;
					}
					// e.enemy.classname, sees));
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61822, "monsterstest: %s at %v enemy %s sees the player %g\n"), E(e)->classname.bits (), E(e)->origin, E(E(e)->enemy)->classname.bits (), sees));
				}
				// if(e.enemy)
				if (E(e)->enemy)
				{
					// awake++;
					awake = awake + 1.0f;
				}
				// }
			}
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// self = oself;
	G->self = game::Ent (oself);
	// other = oother;
	G->other = game::Ent (oother);
	// activator = oact;
	G->activator = game::Ent (oact);
	// awake, dead, waiting, acted));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61823, "monsterstest: request %g map %s live %g awake %g dead %g wai..."), xRequest, G->mapname, live, awake, dead, waiting, acted));
	// };
}

// vr_monsters_test.qc:87
void VR_MonstersTest_HitProbe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonstersTest_HitProbe, 4);
	float t2 = F(86274); // (read before written on a path: the VM's slot)
	float best, from, last, open, hits, z, k, t0;
	int p, m, e;
	glm::vec3 dir, a, b, v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity m = world;
	m = G->world.ofs ();
	// float best = 3000;
	best = 3000.0f;
	// for(entity e = findflags(world, flags, FL_MONSTER); e; e = findflags(e, flags, FL_MONSTER))
	e = QBUILTINI(qb::findflags, G->world, fld::flags, G->FL_MONSTER_);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.health > 0 && vlen(e.origin - p.origin) < best)
		t0 = E(e)->health > 0.0f;
		if (QI(t0))
		{
			t2 = qbi::vlen(E(e)->origin - E(p)->origin) < best;
		}
		if (t0 && t2)
		{
			// best = vlen(e.origin - p.origin);
			best = qbi::vlen(E(e)->origin - E(p)->origin);
			// m = e;
			m = e;
		}
		// }
		e = QBUILTINI(qb::findflags, e, fld::flags, G->FL_MONSTER_);
	}
	// if(m == world)
	if (m == G->world.ofs ())
	{
		// bprint("hitprobe: no monster near\n");
		QBUILTIN(qb::bprint, QSTR(61824, "hitprobe: no monster near\n"));
		// return;
		return;
	}
	// vector dir = m.origin - p.origin;
	dir = E(m)->origin - E(p)->origin;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize(dir);
	// float from = 0, last = 0, open = FALSE, hits = 0;
	from = 0.0f;
	last = 0.0f;
	open = 0.0f;
	hits = 0.0f;
	// for(float z = m.mins_z - 16; z <= m.maxs_z + 160; z = z + 8)
	z = E(m)->mins.z - 16.0f;
	for (;;)
	{
		frame.loop (4);
		if (!(z <= (E(m)->maxs.z + 160.0f))) break;
		// vector a = m.origin - dir * (m.maxs_x + 72) + '0 0 1' * z;
		v0 = E(m)->origin - (dir * (E(m)->maxs.x + 72.0f));
		a = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * z);
		// vector b = a + dir * (2 * m.maxs_x + 144);
		b = a + (dir * ((2.0f * E(m)->maxs.x) + 144.0f));
		// traceline(a, b, MOVE_HITMODEL, p);
		QBUILTIN(qb::traceline, a, b, G->FL_ONGROUND_, p);
		// for(float k = 0; k < 4 && trace_ent != m && trace_ent != world && trace_fraction < 1; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop (8);
			t0 = (k < 4.0f) && (G->trace_ent.ofs () != m);
			t0 = t0 && (G->trace_ent != G->world);
			if (!(t0 && (G->trace_fraction < 1.0f))) break;
			// traceline(trace_endpos + dir, b, MOVE_HITMODEL, trace_ent);
			QBUILTIN(qb::traceline, G->trace_endpos + dir, b, G->FL_ONGROUND_, G->trace_ent);
			// }
			k = k + 1.0f;
		}
		// if(trace_ent == m)
		if (G->trace_ent.ofs () == m)
		{
			// hits = hits + 1;
			hits = hits + 1.0f;
			// if(!open)
			if (!QI(open))
			{
				// from = z;
				from = z;
				// open = TRUE;
				open = G->TRUE_;
			}
			// last = z;
			last = z;
			// else if(open)
		}
		else if (open != 0.0f)
		{
			// bprint(sprintf("hitprobe:   hit from %g to %g\n", from, last));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61825, "hitprobe:   hit from %g to %g\n"), from, last));
			// open = FALSE;
			open = G->cVR_OffHand;
		}
		// }
		z = z + 8.0f;
	}
	// if(open)
	if (open != 0.0f)
	{
		// bprint(sprintf("hitprobe:   hit from %g to %g\n", from, last));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61825, "hitprobe:   hit from %g to %g\n"), from, last));
	}
	// m.origin, m.solid, best, m.mins_z, m.maxs_z, hits));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61826, "hitprobe: %s at %v (solid %g, %.0f away) box z %g..%g: %g hi..."), E(m)->classname.bits (), E(m)->origin, E(m)->solid, best, E(m)->mins.z, E(m)->maxs.z, hits));
	// };
}

// vr_monsters_test.qc:143
void VR_MonstersTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonstersTest_Frame, 2);
	float request;
	// float request = cvar_hget(cvarh_vr_test_monsters);
	request = qbi::cvar_hget(G->cvarh_vr_test_monsters);
	// if(!request)
	if (!QI(request))
	{
		// return;
		return;
	}
	// cvar_set("vr_test_monsters", "0");
	QBUILTIN(qb::cvar_set, QSTR(53324, "vr_test_monsters"), QSTR(53525, "0"));
	// if(request == 5)
	if (request == 5.0f)
	{
		// VR_MonstersTest_HitProbe();
		qc::VR_MonstersTest_HitProbe();
		// return;
		return;
	}
	// VR_MonstersTest_Run(request);
	qc::VR_MonstersTest_Run(request);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MonstersTest_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_MonstersTest_Run (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_MonstersTest_HitProbe ()
{
	float *const qg = qcvm->globals;
	qc::VR_MonstersTest_HitProbe ();
	QCPP_DONEG();
}
void VR_MonstersTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_MonstersTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
