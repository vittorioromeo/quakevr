// vr_hitreact_test.cpp -- the game code of QuakeC's vr_hitreact_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "gview/vr_hitreact_test.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_TestHit_One = 3887;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm hitwatch_3f_s_frame_g_at {58501}; // "hitwatch: %.3f %s frame %g at %v health %g enemy %s state..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm test_hit_g_monsters_struck_nl {58502}; // "test hit: %g monsters struck\n"
constexpr game::StrImm test_hit_no_live_monster_nl {58503}; // "test hit: no live monster\n"
constexpr game::StrImm test_hit_s_at_v_health {58504}; // "test hit: %s at %v (health %g) struck %g at %v for %g\n"
constexpr game::StrImm vr_test_hit {53303}; // "vr_test_hit"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_hitreact_test.qc:7
void VR_TestHit_Frame ()
{
	QCPP_ENTERF (3886);
	float want, all, bestD, count, t0, t1;
	int pl, best, e;
	// if(vr_hr_watch != world && time < vr_hr_watch_until)
	if ((G->vr_hr_watch != G->world) && (G->time < G->vr_hr_watch_until))
	{
		// vr_hr_watch.frame, vr_hr_watch.origin, vr_hr_watch.health, vr_hr_watch.enemy.classname,
		// vr_hr_watch.attack_state));
		bi::dprint (bi::sprintf (qstr::hitwatch_3f_s_frame_g_at,
		                         G->time,
		                         E (G->vr_hr_watch)->classname.bits (),
		                         E (G->vr_hr_watch)->frame,
		                         E (G->vr_hr_watch)->origin,
		                         E (G->vr_hr_watch)->health,
		                         E (E (G->vr_hr_watch)->enemy)->classname.bits (),
		                         E (G->vr_hr_watch)->attack_state));
	}
	// float want = cvar_hget(cvarh_vr_test_hit);
	want = qbi::cvar_hget (G->cvarh_vr_test_hit);
	// if(want < 1)
	if (want < 1.0f)
	{
		// return;
		QCPP_LEAVE ();
		return;
	}
	// cvar_set("vr_test_hit", "0");
	bi::cvar_set (qstr::vr_test_hit, qstr::n0);
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// float all = cvar_hget(cvarh_vr_test_hit_all);
	all = qbi::cvar_hget (G->cvarh_vr_test_hit_all);
	// entity best = world;
	best = G->world.ofs ();
	// float bestD = 100000;
	bestD = 100000.0f;
	// float count = 0;
	count = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		QCPP_LOOP ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && e.health > 0 && e.takedamage && !VR_IsDummy(e) && !VR_TestSkips(e))
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = t0 && t1;
		t1 = E (e)->takedamage;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !qc::VR_IsDummy (Ent (e));
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !qc::VR_TestSkips (Ent (e));
		}
		if (t0 && t1)
		{
			// if(all)
			if (all != 0.0f)
			{
				// VR_TestHit_One(pl, e, want - 1);
				qc::VR_TestHit_One (Ent (pl), Ent (e), want - 1.0f);
				// count = count + 1;
				count = count + 1.0f;
				// else if(vlen(e.origin - pl.origin) < bestD)
			}
			else
			{
				t0 = qbi::vlen (E (e)->origin - E (pl)->origin) < bestD;
				if (QI (t0))
				{
					// bestD = vlen(e.origin - pl.origin);
					bestD = qbi::vlen (E (e)->origin - E (pl)->origin);
					// best = e;
					best = e;
				}
				// e = nextent(e);
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(all)
	if (all != 0.0f)
	{
		// dprint(sprintf("test hit: %g monsters struck\n", count));
		bi::dprint (bi::sprintf (qstr::test_hit_g_monsters_struck_nl, count));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("test hit: no live monster\n");
		bi::dprint (qstr::test_hit_no_live_monster_nl);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// VR_TestHit_One(pl, best, want - 1);
	qc::VR_TestHit_One (Ent (pl), Ent (best), want - 1.0f);
	// };
	QCPP_LEAVE ();
	return;
}

// vr_hitreact_test.qc:57
void VR_TestHit_One (Ent pl, Ent best, float part)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestHit_One);
	float lo, hi, dmg, t0, t7;
	glm::vec3 dir, right, at, v0;
	// vector dir = best.origin - pl.origin;
	dir = E (best)->origin - E (pl)->origin;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// vector right = '0 0 0';
	right = glm::vec3 (0.0f, 0.0f, 0.0f);
	// right_x = dir_y;
	right.x = dir.y;
	// right_y = 0 - dir_x;
	right.y = 0.0f - dir.x;
	// float lo = best.absmin_z;
	lo = E (best)->absmin.z;
	// float hi = best.absmax_z;
	hi = E (best)->absmax.z;
	// vector at = (best.absmin + best.absmax) * 0.5 - dir * ((best.maxs_x - best.mins_x) * 0.35);
	v0 = (E (best)->absmin + E (best)->absmax) * 0.5f;
	t7 = E (best)->mins.x;
	at = v0 - (dir * ((E (best)->maxs.x - t7) * 0.349999994f));
	// at_z = lo + (hi - lo) * 0.6;
	at.z = lo + ((hi - lo) * 0.600000024f);
	// if(part == 1)
	switch (qcpp_case (part))
	{
		case 1:
			// at_z = hi - (hi - lo) * 0.08;
			at.z = hi - ((hi - lo) * 0.0799999982f);
			// else if(part == 2)
			break;
		case 2:
			// at_z = lo + (hi - lo) * 0.62;
			at.z = lo + ((hi - lo) * 0.620000005f);
			// at = at + right * ((best.maxs_y - best.mins_y) * 0.4);
			t7 = E (best)->mins.y;
			at = at + (right * ((E (best)->maxs.y - t7) * 0.400000006f));
			// else if(part == 3)
			break;
		case 3:
			// at_z = lo + (hi - lo) * 0.22;
			at.z = lo + ((hi - lo) * 0.219999999f);
			// at = at + right * ((best.maxs_y - best.mins_y) * 0.2);
			t7 = E (best)->mins.y;
			at = at + (right * ((E (best)->maxs.y - t7) * 0.200000003f));
			break;
	}
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// VR_Hit_Begin(QVR_HITKIND_SHOT, -1, at, dir);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, -1.0f, at, dir);
	// VR_Hit_SetZone(best, part, at);
	qc::VR_Hit_SetZone (best, part, at);
	// if(cvar_hget(cvarh_vr_test_hit_watch) > 0 && !cvar_hget(cvarh_vr_test_hit_all))
	t0 = qbi::cvar_hget (G->cvarh_vr_test_hit_watch) > 0.0f;
	if (QI (t0))
	{
		t7 = !qbi::cvar_hget (G->cvarh_vr_test_hit_all);
	}
	if (t0 && t7)
	{
		// vr_hr_watch = best;
		G->vr_hr_watch = best;
		// vr_hr_watch_until = time + cvar_hget(cvarh_vr_test_hit_watch);
		G->vr_hr_watch_until = G->time + qbi::cvar_hget (G->cvarh_vr_test_hit_watch);
	}
	// float dmg = min(cvar_hget(cvarh_vr_test_hit_damage), best.health - 1);
	dmg = qbi::min_ (qbi::cvar_hget (G->cvarh_vr_test_hit_damage), E (best)->health - 1.0f);
	// part, at, dmg));
	bi::dprint (
	    bi::sprintf (qstr::test_hit_s_at_v_health, E (best)->classname.bits (), E (best)->origin, E (best)->health, part, at, dmg));
	// if(dmg > 0)
	if (dmg > 0.0f)
	{
		// if(cvar_hget(cvarh_vr_test_hit_calm))
		t0 = qbi::cvar_hget (G->cvarh_vr_test_hit_calm) != 0.0f;
		if (QI (t0))
		{
			// best.pain_finished = time + 5;
			best.set (&qfields::pain_finished, G->time + 5.0f);
			// T_Damage(best, pl, world, dmg);
			qc::T_Damage (best, pl, G->world, dmg);
			// else
			// T_Damage(best, pl, pl, dmg);
		}
		else
		{
			qc::T_Damage (best, pl, pl, dmg);
			// VR_Hit_End();
		}
	}
	qc::VR_Hit_End ();
	// hit_targ = world;
	G->hit_targ = G->world;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_TestHit_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_TestHit_Frame ();
	QCPP_DONEG ();
}
void VR_TestHit_One ()
{
	float* const qg = qcvm->globals;
	qc::VR_TestHit_One (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
