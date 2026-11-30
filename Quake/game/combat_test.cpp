// combat_test.cpp -- the game code of QuakeC's combat_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/combat_test.h"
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
constexpr int cvar_set = 49;
constexpr int find = 17;
constexpr int nextent = 41;
constexpr int dprint = 22;
constexpr int sprintf = 65;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_TestOnly = 735;
constexpr int VR_TestSkips = 736;
constexpr int VR_TestKill_Frame = 737;
constexpr int VR_TestHurt_Frame = 738;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// combat_test.qc:6
void VR_TestOnly (int xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestOnly, 2);
	// vr_test_only = xTarget;
	G->vr_test_only = Ent (xTarget);
	// };
}

// combat_test.qc:12
float VR_TestSkips (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestSkips, 4);
	// return (vr_test_only != world && e != vr_test_only);
	return (G->vr_test_only != G->world) && (e != G->vr_test_only.ofs ());
}

// combat_test.qc:20
void VR_TestKill_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestKill_Frame, 2);
	float want, bestD, part, lo, hi, t0, t7;
	int pl, best, e;
	glm::vec3 dir, right, at, v0;
	// float want = cvar_hget(cvarh_vr_test_kill);
	want = qbi::cvar_hget(G->cvarh_vr_test_kill);
	// if(want < 1)
	if (want < 1.0f)
	{
		// return;
		return;
	}
	// cvar_set("vr_test_kill", "0");
	QBUILTIN(qb::cvar_set, QSTR(53312, "vr_test_kill"), QSTR(53525, "0"));
	// entity pl = VR_Player();
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity best = world;
	best = G->world.ofs ();
	// float bestD = 100000;
	bestD = 100000.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if((e.flags & FL_MONSTER) && e.health > 0 && e.takedamage && !VR_IsDummy(e) && !VR_TestSkips(e) &&
		t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		t7 = t0 != 0.0f;
		if (QI(t7))
		{
			t7 = E(e)->health > 0.0f;
		}
		t0 = t0 && t7;
		t7 = E(e)->takedamage;
		t0 = t0 && t7;
		if (QI(t0))
		{
			t7 = !qc::VR_IsDummy(e);
		}
		t0 = t0 && t7;
		if (QI(t0))
		{
			t7 = !qc::VR_TestSkips(e);
		}
		t0 = t0 && t7;
		if (QI(t0))
		{
			// vlen(e.origin - pl.origin) < bestD)
			t7 = qbi::vlen(E(e)->origin - E(pl)->origin) < bestD;
		}
		if (t0 && t7)
		{
			// bestD = vlen(e.origin - pl.origin);
			bestD = qbi::vlen(E(e)->origin - E(pl)->origin);
			// best = e;
			best = e;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("test kill: no live monster\n");
		QBUILTIN(qb::dprint, QSTR(53839, "test kill: no live monster\n"));
		// return;
		return;
	}
	// float part = want - 1;
	part = want - 1.0f;
	// vector dir = best.origin - pl.origin;
	dir = E(best)->origin - E(pl)->origin;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize(dir);
	// vector right = '0 0 0';
	right = glm::vec3(0.0f, 0.0f, 0.0f);
	// right_x = dir_y;
	right.x = dir.y;
	// right_y = 0 - dir_x;
	right.y = 0.0f - dir.x;
	// float lo = best.absmin_z;
	lo = E(best)->absmin.z;
	// float hi = best.absmax_z;
	hi = E(best)->absmax.z;
	// vector at = (best.absmin + best.absmax) * 0.5 - dir * ((best.maxs_x - best.mins_x) * 0.35);
	v0 = (E(best)->absmin + E(best)->absmax) * 0.5f;
	at = v0 - (dir * ((E(best)->maxs.x - E(best)->mins.x) * 0.349999994f));
	// at_z = lo + (hi - lo) * 0.6;
	at.z = lo + ((hi - lo) * 0.600000024f);
	// if(part == 1)
	switch (qcpp_case(part))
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
		at = at + (right * ((E(best)->maxs.y - E(best)->mins.y) * 0.400000006f));
		// else if(part == 3)
		break;
	case 3:
		// at_z = lo + (hi - lo) * 0.22;
		at.z = lo + ((hi - lo) * 0.219999999f);
		break;
	}
	// VR_Hit_End();
	qc::VR_Hit_End();
	// hit_targ = world;
	G->hit_targ = G->world;
	// if(part < 4)
	if (part < 4.0f)
	{
		// VR_Hit_Begin(QVR_HITKIND_SHOT, -1, at, dir);
		qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, -1.0f, at, dir);
		// VR_Hit_SetZone(best, part, at);
		qc::VR_Hit_SetZone(best, part, at);
	}
	// dprint(sprintf("test kill: %s at %v struck %g at %v\n", best.classname, best.origin, part, at));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(53842, "test kill: %s at %v struck %g at %v\n"), E(best)->classname.bits (), E(best)->origin, part, at));
	// best.health = 1;
	Ent (best).set (&qfields::health, 1.0f);
	// best.vr_ar_type = 0;
	Ent (best).set (&qfields::vr_ar_type, 0.0f);
	// best.vr_ar_mask = 0;
	Ent (best).set (&qfields::vr_ar_mask, 0.0f);
	// T_Damage(best, pl, pl, 20);
	qc::T_Damage(best, pl, pl, 20.0f);
	// VR_Hit_End();
	qc::VR_Hit_End();
	// hit_targ = world;
	G->hit_targ = G->world;
	// };
}

// combat_test.qc:94
void VR_TestHurt_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestHurt_Frame, 2);
	float dmg, bestD, before, t0, t2;
	int pl, best, e;
	glm::vec3 away;
	// float dmg = cvar_hget(cvarh_vr_test_hurt);
	dmg = qbi::cvar_hget(G->cvarh_vr_test_hurt);
	// if(dmg == 0)
	if (dmg == 0.0f)
	{
		// return;
		return;
	}
	// cvar_set("vr_test_hurt", "0");
	QBUILTIN(qb::cvar_set, QSTR(53311, "vr_test_hurt"), QSTR(53525, "0"));
	// entity pl = VR_Player();
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity best = world;
	best = G->world.ofs ();
	// float bestD = 100000;
	bestD = 100000.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if((e.flags & FL_MONSTER) && e.health > 0 && e.takedamage && !VR_IsDummy(e) && !VR_TestSkips(e) &&
		t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		t2 = t0 != 0.0f;
		if (QI(t2))
		{
			t2 = E(e)->health > 0.0f;
		}
		t0 = t0 && t2;
		t2 = E(e)->takedamage;
		t0 = t0 && t2;
		if (QI(t0))
		{
			t2 = !qc::VR_IsDummy(e);
		}
		t0 = t0 && t2;
		if (QI(t0))
		{
			t2 = !qc::VR_TestSkips(e);
		}
		t0 = t0 && t2;
		if (QI(t0))
		{
			// vlen(e.origin - pl.origin) < bestD)
			t2 = qbi::vlen(E(e)->origin - E(pl)->origin) < bestD;
		}
		if (t0 && t2)
		{
			// bestD = vlen(e.origin - pl.origin);
			bestD = qbi::vlen(E(e)->origin - E(pl)->origin);
			// best = e;
			best = e;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("test hurt: no live monster\n");
		QBUILTIN(qb::dprint, QSTR(53843, "test hurt: no live monster\n"));
		// return;
		return;
	}
	// float before = best.health;
	before = E(best)->health;
	// if(dmg > 0)
	if (dmg > 0.0f)
	{
		// VR_Hit_End();
		qc::VR_Hit_End();
		// T_Damage(best, pl, pl, dmg);
		qc::T_Damage(best, pl, pl, dmg);
	}
	// vector away = best.origin - pl.origin;
	away = E(best)->origin - E(pl)->origin;
	// away_z = 0;
	away.z = 0.0f;
	// vlen(away)));
	F(OFS_RETURN) = qbi::vlen(away);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(53844, "test hurt: %s %g damage, health %g -> %g, %.1f u away\n"), E(best)->classname.bits (), dmg, before, E(best)->health, F(OFS_RETURN)));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_TestOnly ()
{
	float *const qg = qcvm->globals;
	qc::VR_TestOnly (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_TestSkips ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_TestSkips (I(OFS_PARM0));
}
void VR_TestKill_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_TestKill_Frame ();
	QCPP_DONEG();
}
void VR_TestHurt_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_TestHurt_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
