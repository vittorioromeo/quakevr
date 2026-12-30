// combat_test.cpp -- the game code of QuakeC's combat_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/combat_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// combat_test.qc:6
void VR_TestOnly (Ent xTarget)
{
	QCPP_FN (VR_TestOnly);
	G->vr_test_only = xTarget;
}

// combat_test.qc:12
float VR_TestSkips (Ent e)
{
	QCPP_FN (VR_TestSkips);
	return (G->vr_test_only != G->world) && (e != G->vr_test_only);
}

// combat_test.qc:20
void VR_TestKill_Frame ()
{
	QCPP_FN (VR_TestKill_Frame);
	float want = qvr::vr_test_kill.value;
	if (want < 1.0f)
	{
		return;
	}
	bi::cvar_set (QS ("vr_test_kill"), QS ("0"));
	int pl = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int best = G->world.ofs ();
	float bestD = 100000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 0.0f);
		float t7 = E (e)->takedamage;
		if (t0 && t7 && !qc::VR_IsDummy (Ent (e)) && !qc::VR_TestSkips (Ent (e)) &&
		    (qbi::vlen (E (e)->origin - E (pl)->origin) < bestD))
		{
			bestD = qbi::vlen (E (e)->origin - E (pl)->origin);
			best = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (QS ("test kill: no live monster\n"));
		return;
	}
	const bool downedHead = want == 7.0f;
	float part = downedHead ? 1.0f : want - 1.0f;
	glm::vec3 dir = E (best)->origin - E (pl)->origin;
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	glm::vec3 right = glm::vec3 (0.0f, 0.0f, 0.0f);
	right.x = dir.y;
	right.y = 0.0f - dir.x;
	float lo = E (best)->absmin.z;
	float hi = E (best)->absmax.z;
	glm::vec3 at = ((E (best)->absmin + E (best)->absmax) * 0.5f) -
	               (dir * ((E (best)->maxs.x - E (best)->mins.x) * 0.349999994f));
	at.z = lo + ((hi - lo) * 0.600000024f);
	switch (qcpp_case (part))
	{
		case 1:
			at.z = hi - ((hi - lo) * 0.0799999982f);
			break;
		case 2:
			at.z = lo + ((hi - lo) * 0.620000005f);
			at = at + (right * ((E (best)->maxs.y - E (best)->mins.y) * 0.400000006f));
			break;
		case 3:
			at.z = lo + ((hi - lo) * 0.219999999f);
			break;
	}
	if (downedHead)
	{
		const float head = bi::ragdolllimbs (Ent (best), 3.0f);
		if (head < 0.0f || !bi::isragdoll (Ent (best)))
		{
			bi::dprint (QS ("test kill: no ragdoll head\n"));
			return;
		}
		at = bi::ragdollpoint (Ent (best), head, glm::vec3 (0.0f), 2.0f);
		dir = qbi::normalize (at - (E (pl)->origin + E (pl)->view_ofs));
		Con_Printf ("test kill: downed head, armour %g mask %g\n", E (best)->vr_ar_type, E (best)->vr_ar_mask);
	}
	qc::VR_Hit_End ();
	G->hit_targ = G->world;
	if (part < 4.0f)
	{
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, -1.0f, at, dir);
		qc::VR_Hit_SetZone (Ent (best), part, at);
	}
	bi::dprint (
	    bi::sprintf (QS ("test kill: %s at %v struck %g at %v\n"), E (best)->classname.bits (), E (best)->origin, part, at));
	Ent (best).set (&qfields::health, 1.0f);
	if (!downedHead)
	{
		Ent (best).set (&qfields::vr_ar_type, 0.0f);
		Ent (best).set (&qfields::vr_ar_mask, 0.0f);
	}
	const glm::vec3 origin = E (best)->origin;
	const glm::vec3 velocity = E (best)->velocity;
	qc::T_Damage (Ent (best), Ent (pl), Ent (pl), 20.0f);
	if (downedHead && E (best)->health <= 0.0f)
	{
		Con_Printf ("test kill: death frames moved %g units, added %g units/s\n",
		            qbi::vlen (E (best)->origin - origin),
		            qbi::vlen (E (best)->velocity - velocity));
	}
	qc::VR_Hit_End ();
	G->hit_targ = G->world;
}

// combat_test.qc:94
void VR_TestHurt_Frame ()
{
	QCPP_FN (VR_TestHurt_Frame);
	float dmg = qvr::vr_test_hurt.value;
	if (dmg == 0.0f)
	{
		return;
	}
	bi::cvar_set (QS ("vr_test_hurt"), QS ("0"));
	int pl = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int best = G->world.ofs ();
	float bestD = 100000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 0.0f);
		float t2 = E (e)->takedamage;
		if (t0 && t2 && !qc::VR_IsDummy (Ent (e)) && !qc::VR_TestSkips (Ent (e)) &&
		    (qbi::vlen (E (e)->origin - E (pl)->origin) < bestD))
		{
			bestD = qbi::vlen (E (e)->origin - E (pl)->origin);
			best = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (QS ("test hurt: no live monster\n"));
		return;
	}
	float before = E (best)->health;
	if (dmg > 0.0f)
	{
		qc::VR_Hit_End ();
		qc::T_Damage (Ent (best), Ent (pl), Ent (pl), dmg);
	}
	glm::vec3 away = E (best)->origin - E (pl)->origin;
	away.z = 0.0f;
	bi::dprint (bi::sprintf (QS ("test hurt: %s %g damage, health %g -> %g, %.1f u away\n"),
	                         E (best)->classname.bits (),
	                         dmg,
	                         before,
	                         E (best)->health,
	                         qbi::vlen (away)));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
