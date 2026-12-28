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

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_TestOnly = 735;
constexpr int VR_TestSkips = 736;
constexpr int VR_TestKill_Frame = 737;
constexpr int VR_TestHurt_Frame = 738;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm test_hurt_no_live_monster_nl {53843}; // "test hurt: no live monster\n"
constexpr game::StrImm test_hurt_s_g_damage_health {53844}; // "test hurt: %s %g damage, health %g -> %g, %.1f u away\n"
constexpr game::StrImm test_kill_no_live_monster_nl {53839}; // "test kill: no live monster\n"
constexpr game::StrImm test_kill_s_at_v_struck {53842}; // "test kill: %s at %v struck %g at %v\n"
constexpr game::StrImm vr_test_hurt {53311}; // "vr_test_hurt"
constexpr game::StrImm vr_test_kill {53312}; // "vr_test_kill"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// combat_test.qc:6
void VR_TestOnly (Ent xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestOnly);
	G->vr_test_only = xTarget;
}

// combat_test.qc:12
float VR_TestSkips (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestSkips);
	return (G->vr_test_only != G->world) && (e != G->vr_test_only);
}

// combat_test.qc:20
void VR_TestKill_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestKill_Frame);
	float want = qbi::cvar_hget (G->cvarh_vr_test_kill);
	if (want < 1.0f)
	{
		return;
	}
	bi::cvar_set (qstr::vr_test_kill, qstr::n0);
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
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
		bi::dprint (qstr::test_kill_no_live_monster_nl);
		return;
	}
	float part = want - 1.0f;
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
	qc::VR_Hit_End ();
	G->hit_targ = G->world;
	if (part < 4.0f)
	{
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, -1.0f, at, dir);
		qc::VR_Hit_SetZone (Ent (best), part, at);
	}
	bi::dprint (bi::sprintf (qstr::test_kill_s_at_v_struck, E (best)->classname.bits (), E (best)->origin, part, at));
	Ent (best).set (&qfields::health, 1.0f);
	Ent (best).set (&qfields::vr_ar_type, 0.0f);
	Ent (best).set (&qfields::vr_ar_mask, 0.0f);
	qc::T_Damage (Ent (best), Ent (pl), Ent (pl), 20.0f);
	qc::VR_Hit_End ();
	G->hit_targ = G->world;
}

// combat_test.qc:94
void VR_TestHurt_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestHurt_Frame);
	float dmg = qbi::cvar_hget (G->cvarh_vr_test_hurt);
	if (dmg == 0.0f)
	{
		return;
	}
	bi::cvar_set (qstr::vr_test_hurt, qstr::n0);
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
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
		bi::dprint (qstr::test_hurt_no_live_monster_nl);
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
	bi::dprint (bi::sprintf (qstr::test_hurt_s_g_damage_health,
	                         E (best)->classname.bits (),
	                         dmg,
	                         before,
	                         E (best)->health,
	                         qbi::vlen (away)));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
