// vr_crucified_test.cpp -- vr_systems_test 19 and 20 (in start: id's crucified zombies, vr_crucified.cpp).
//   19: one shot at: a hit under vr_crucified_tear_damage leaves it on its wall, the next tears it off; it falls (a
//       ragdoll knockdown, or its fall-down animation), out of the wall, and gets up an active zombie after you.
//   20: a crate thrown into one tears it off, and it gets up likewise.
// Each runs over frames (VR_CrucTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// "cructest: N passed, M failed"; a give-up after giveUp seconds of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "gview/vr_crucified_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/cvars/vr_cvars_misc_c.hpp"

#include "Zancle/Base/Strcmp.hpp"
#ifdef QVR_TESTS

namespace
{
namespace qb
{
} // namespace qb
namespace bi = game::bi;

using game::Ent;
using game::Fn;
using game::Str;

constexpr float giveUp = 20.0f;      // s of game time a case may take
constexpr float throwSpeed = 400.0f; // u/s: the crate's (20 kg: ~250 kg m/s)
constexpr float chaseTime = 2.0f;    // s after it gets up it must have moved in
constexpr int flMonster = 32;

enum class Step
{
	Idle,
	Waiting,   // asked: until your client is in the game (its verdict lines are broadcast)
	CrateMade, // 20: the crate placed before it, thrown next frame
	Thrown,    // 20: the crate on its way
	Down,      // torn off: until it is up
	Up,     // up: until it has moved
};

// the case running (not saved: a test's own)
struct CrucTest
{
	float which = 0.0f;
	Step step = Step::Idle;
	float started = 0.0f, since = 0.0f;
	int zombie = 0, crate = 0, player = 0;
	glm::vec3 upAt {0.0f};
	bool fell = false;
};
CrucTest ct;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void finish ()
{
	const Ent crate (ct.crate);
	if (crate && !crate.ed ()->free && !ZA_STRCMP (crate.str (&qfields::classname).c_str (), "vr_crate"))
		game::bi::remove (crate);
	ct = CrucTest {};
	qc::VR_Test_Verdict ();
}

// The crucified zombie on its wall nearest `near` (start's), or world.
Ent nearestOnWall (const glm::vec3& near, int& count)
{
	Ent best {};
	float bestD = 1e9f;
	count = 0;
	for (int i = 1; i < qcvm->num_edicts; ++i)
	{
		edict_t* ed = EDICT_NUM (i);
		if (ed->free)
			continue;
		const Ent e (EDICT_TO_PROG (ed));
		if (!qc::VR_Cruc_OnWall (e.ofs ()))
			continue;
		++count;
		const float d = qbi::vlen (e->origin - near);
		if (d < bestD)
		{
			bestD = d;
			best = e;
		}
	}
	return best;
}

Ent firstPlayer ()
{
	return Ent (EDICT_TO_PROG (EDICT_NUM (1)));
}

// Its box clear of the level where it stands (out of its wall).
bool clearOfLevel (Ent z)
{
	QCPP_VM ();
	bi::tracebox (z->origin, z->mins, z->maxs, z->origin, 1.0f, Ent (z.ofs ()));
	return !game::truthy (G->trace_startsolid) && !game::truthy (G->trace_allsolid);
}

void tornChecks (Ent z)
{
	check (!qc::VR_Cruc_OnWall (z.ofs ()), "torn off its wall");
	check (((int)z->flags & flMonster) && !((int)z->spawnflags & 1), "a monster now, its crucified flag cleared");
	check (z->takedamage == 2.0f, "aimed at as any monster (DAMAGE_AIM)");
	ct.fell = game::truthy (z->vr_knockdown) || z->inpain == 2.0f;
	check (ct.fell, "it falls (a ragdoll knockdown, or its fall-down animation)");
	check (z.ent (&qfields::enemy) == Ent (ct.player), "it goes after who tore it off (you: shot, or your throw)");
	Con_Printf ("cructest: zombie %d torn off: knockdown %g, inpain %g, at %.0f %.0f %.0f\n",
	            NUM_FOR_EDICT (z.ed ()),
	            z->vr_knockdown,
	            z->inpain,
	            z->origin.x,
	            z->origin.y,
	            z->origin.z);
	ct.step = Step::Down;
	ct.since = game::glob<QG_VIEW> ().time;
}

void begin (float which)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	qc::VR_Test_BeginFlags (Str::engine ("cructest"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	ct = CrucTest {};
	ct.which = which;
	ct.started = g.time;
	ct.player = firstPlayer ().ofs ();
	int count = 0;
	const Ent z = nearestOnWall (which == 19.0f ? glm::vec3 (120.0f, 1808.0f, -264.0f) : glm::vec3 (-96.0f, 1608.0f, -264.0f),
	                             count);
	Con_Printf ("cructest: case %g: %d crucified zombies on their walls\n", which, count);
	check (count > 0 && z, "start's crucified zombies are on their walls, tearable (vr_crucified_tear)");
	if (!z)
	{
		finish ();
		return;
	}
	ct.zombie = z.ofs ();
	check (z->takedamage == 1.0f && z->movetype == 0.0f, "on its wall it takes damage, held still");
	if (which == 19.0f)
	{
		const float need = qvr::vr_crucified_tear_damage.value;
		const float health0 = z->health;
		qc::T_Damage (z, Ent (ct.player), Ent (ct.player), need - 1.0f);
		check (qc::VR_Cruc_OnWall (z.ofs ()) && z->health == health0 - (need - 1.0f),
		       "a hit under vr_crucified_tear_damage leaves it on its wall, counted");
		check (z->frame >= 192.0f && z->frame <= 197.0f, "still writhing in its crucified frames");
		qc::T_Damage (z, Ent (ct.player), Ent (ct.player), 9.0f); // (a nail)
		tornChecks (z);
		return;
	}
	// 20: a crate before it (64 units out along its facing), thrown at it next frame
	QCPP_VM ();
	bi::makevectors (z->angles);
	const glm::vec3 fwd = G->v_forward;
	const Ent crate = game::bi::spawn ();
	crate.set (&qfields::classname, Str::engine ("vr_crate"));
	bi::setorigin (Ent (crate.ofs ()), z->origin + fwd * 72.0f + glm::vec3 (0.0f, 0.0f, 8.0f));
	const Ent self0 = g.self;
	g.self = crate;
	qc::vr_crate ();
	g.self = self0;
	ct.crate = crate.ofs ();
	ct.step = Step::CrateMade;
	ct.since = g.time;
}
} // namespace

namespace qc
{
void VR_CrucTest_Start (float which)
{
	ct = CrucTest {};
	ct.which = which;
	ct.started = game::glob<QG_VIEW> ().time;
	ct.step = Step::Waiting;
}

void VR_CrucTest_Frame ()
{
	if (ct.step == Step::Idle)
		return;
	QG_VIEW& g = game::glob<QG_VIEW> ();
	if (ct.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
			begin (ct.which);
		else if (g.time > ct.started + giveUp)
		{
			ct = CrucTest {};
			Con_Printf ("cructest: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent z (ct.zombie);
	if (g.time > ct.started + giveUp)
	{
		check (false, "timed out");
		finish ();
		return;
	}
	if (z.ed ()->free || z->health <= 0.0f)
	{
		check (false, "the zombie is gone");
		finish ();
		return;
	}
	switch (ct.step)
	{
		case Step::CrateMade:
		{
			const Ent crate (ct.crate);
			if (g.time < ct.since + 0.05f)
				return;
			const glm::vec3 to = qbi::normalize (z->origin - crate->origin);
			crate.set (&qfields::flags, (float)((int)crate->flags & ~512)); // (FL_ONGROUND off)
			crate.set (&qfields::velocity, to * throwSpeed);
			crate.set (&qfields::owner, Ent (ct.player)); // (thrown by you: VR_Throw_Thrower, whom it goes after)
			ct.step = Step::Thrown;
			ct.since = g.time;
			return;
		}
		case Step::Thrown:
			if (qc::VR_Cruc_OnWall (z.ofs ()))
			{
				if (g.time > ct.since + 3.0f)
				{
					check (false, "the thrown crate tore it off its wall");
					finish ();
				}
				return;
			}
			check (true, "the thrown crate tore it off its wall");
			tornChecks (z);
			return;
		case Step::Down:
			if (game::truthy (z->vr_knockdown) || z->inpain == 2.0f)
				return;
			Con_Printf ("cructest: up after %.2f s at %.0f %.0f %.0f\n",
			            g.time - ct.since,
			            z->origin.x,
			            z->origin.y,
			            z->origin.z);
			check (z->movetype == 4.0f && z->solid == 3.0f, "up: walking (MOVETYPE_STEP, SOLID_SLIDEBOX)");
			check (clearOfLevel (z), "up out of its wall, clear of the level");
			check (z->frame < 192.0f, "out of its crucified frames");
			ct.upAt = z->origin;
			ct.step = Step::Up;
			ct.since = g.time;
			return;
		case Step::Up:
			if (g.time < ct.since + chaseTime)
				return;
			Con_Printf ("cructest: moved %.0f units in %.1f s, enemy %d\n",
			            qbi::vlen (z->origin - ct.upAt),
			            chaseTime,
			            NUM_FOR_EDICT (z.ent (&qfields::enemy).ed ()));
			check (qbi::vlen (z->origin - ct.upAt) > 8.0f, "an active zombie: it moves");
			finish ();
			return;
		default:
			return;
	}
}
} // namespace qc
#endif // QVR_TESTS
