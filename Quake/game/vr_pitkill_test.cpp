// vr_pitkill_test.cpp -- vr_systems_test 98 (fixes1206: an enemy shoved into a deadly pit; archive notes in
// docs/vr-port/archive/ROUND26.md, "fixes1206"). vrtutorial (lesson 13's pits: trigger_hurt, dmg 1000), god, notarget. Prints
// its verdict line "pitkill: N passed, M failed" (the run's -QuitOn) and gives up after giveUp seconds of game time
// (a FAIL "timed out").
//   1. A grunt knocked down (an active ragdoll, VR_Knockdown_Start) over the middle of the first deadly trigger_hurt's
//      pit falls in and dies there at once (within dieWithin s), before its knockdown's time is up (it used to die
//      only when it got up: no trigger met its ragdoll).
//   2. Its gibs in the pit (gibs, heads, small gibs) are gone within quietWindow s, quietly: no gib's burst sound
//      (vr_gib_burstsoundtime) in that window (they used to burst one a second, each with its sound, for a minute).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_pitkill_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "server.h"
#include "Zancle/Base/Strcmp.hpp"

// the functions' numbers (their game_table.cpp lines)
namespace fnum
{
constexpr int VR_Gib_Die = 1100;
} // namespace fnum

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float giveUp = 20.0f; // s of game time the test may take
constexpr float dieWithin = 1.5f; // s: part 1 (a fall of 128 units: half a second)
constexpr float quietWindow = 3.0f; // s: part 2
constexpr float kindGrunt = 0.0f, widShotgun = 4.0f; // QC VR_AM_GRUNT; the grunt's shotgun

// the run (not saved: a test's own)
struct PitKillTest
{
	bool waiting = false, running = false;
	float started = 0.0f;
	int player = 0, phase = 0;
	float flags0 = 0.0f;
	int trigger = 0, grunt = 0;
	float downAt = 0.0f, upAt = 0.0f, diedAt = 0.0f;
	int bursts = 0;
	float lastBurst = -1.0f;
};
PitKillTest pk;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void finish ()
{
	QCPP_VM ();
	const Ent p (pk.player);
	if (p)
	{
		p.set (&qfields::flags, pk.flags0);
	}
	pk = PitKillTest {};
	qc::VR_Test_Verdict ();
}

// the first trigger_hurt deadly enough to gib (lesson 13's pits)
edict_t* deadlyTrigger ()
{
	for (int n = 1; n < qcvm->num_edicts; n++)
	{
		edict_t* e = EDICT_NUM (n);
		if (!e->free && !ZA_STRCMP (PR_GetString (e->v.classname), "trigger_hurt") && Ent (EDICT_TO_PROG (e))->dmg >= 500.0f)
		{
			return e;
		}
	}
	return nullptr;
}

// the gibs, heads and small gibs inside the trigger's box (8 units round it)
int gibsIn (const edict_t* t)
{
	QCPP_VM ();
	int count = 0;
	for (int n = 1; n < qcvm->num_edicts; n++)
	{
		edict_t* e = EDICT_NUM (n);
		if (e->free)
		{
			continue;
		}
		const Ent g (EDICT_TO_PROG (e));
		const bool gib = g->th_die == game::Fn (fnum::VR_Gib_Die) || g->vr_sgib != 0.0f || g->vr_gib != 0.0f;
		bool in = gib;
		for (int k = 0; k < 3 && in; k++)
		{
			in = e->v.origin[k] >= t->v.absmin[k] - 8.0f && e->v.origin[k] <= t->v.absmax[k] + 8.0f;
		}
		count += in ? 1 : 0;
	}
	return count;
}

bool gruntDead ()
{
	if (!pk.grunt)
	{
		return true;
	}
	const edict_t* e = PROG_TO_EDICT (pk.grunt);
	return e->free || e->v.health <= 0.0f;
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("pitkill"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	pk.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (pk.player);
	pk.flags0 = p->flags;
	p.set (&qfields::flags, (float)((int)pk.flags0 | 64 | 128)); // FL_GODMODE | FL_NOTARGET
	pk.running = true;
	const edict_t* t = deadlyTrigger ();
	check (t != nullptr, "a deadly trigger_hurt (map vrtutorial: lesson 13's pits)");
	if (!t)
	{
		finish ();
		return;
	}
	pk.trigger = EDICT_TO_PROG (t);
	const Ent was = G->vr_agtt_pl;
	G->vr_agtt_pl = p;
	const Ent g = qc::VR_AGTT_Spawn (kindGrunt, widShotgun, 64.0f);
	G->vr_agtt_pl = was;
	check (g.ofs () != 0, "a grunt spawned");
	if (!g.ofs ())
	{
		finish ();
		return;
	}
	pk.grunt = g.ofs ();
	pk.downAt = G->time; // (phase 0: since it spawned)
	pk.phase = 0;
}

// phase 0: the grunt started (its walkmonster start: it takes damage), then over the pit's middle, knocked down
void startedFrame ()
{
	QCPP_VM ();
	const Ent g (pk.grunt);
	if (g->takedamage == 0.0f)
	{
		if (G->time - pk.downAt > 2.0f)
		{
			check (false, "the grunt started (takes damage) within 2 s");
			finish ();
		}
		return;
	}
	const edict_t* t = PROG_TO_EDICT (pk.trigger);
	// its feet at the room's floor (the trigger's top 96 under it): in the air
	const glm::vec3 at ((t->v.absmin[0] + t->v.absmax[0]) * 0.5f,
	                    (t->v.absmin[1] + t->v.absmax[1]) * 0.5f,
	                    t->v.absmax[2] + 96.0f - g->mins.z + 1.0f);
	bi::setorigin (g, at);
	g.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	const bool down = qc::VR_Knockdown_Start (g) != 0.0f;
	check (down, "the grunt knocked down over the pit (an active ragdoll)");
	if (!down)
	{
		finish ();
		return;
	}
	pk.downAt = G->time;
	pk.upAt = g->vr_kd_until;
	Con_Printf ("pitkill: grunt down at %.0f %.0f %.0f over the trigger (%.0f %.0f %.0f .. %.0f %.0f %.0f), up due in %.2f s\n",
	            at.x,
	            at.y,
	            at.z,
	            t->v.absmin[0],
	            t->v.absmin[1],
	            t->v.absmin[2],
	            t->v.absmax[0],
	            t->v.absmax[1],
	            t->v.absmax[2],
	            pk.upAt - pk.downAt);
	pk.phase = 1;
}

// part 1: it dies in the pit, down
void fallFrame ()
{
	QCPP_VM ();
	if (!gruntDead ())
	{
		const edict_t* e = PROG_TO_EDICT (pk.grunt);
		const int frames = (int)((G->time - pk.downAt) * 72.0f + 0.5f);
		if (frames % 18 == 0)
		{
			Con_Printf (
			    "pitkill: %.2f s: the grunt at %.0f %.0f %.0f, its box z %.0f .. %.0f, health %.0f, takedamage %.0f, "
			    "solid %.0f, down %.0f\n",
			    G->time - pk.downAt,
			    e->v.origin[0],
			    e->v.origin[1],
			    e->v.origin[2],
			    e->v.absmin[2],
			    e->v.absmax[2],
			    e->v.health,
			    e->v.takedamage,
			    e->v.solid,
			    Ent (pk.grunt)->vr_knockdown);
		}
		if (G->time - pk.downAt > qbi::max_ (dieWithin, pk.upAt - pk.downAt + 1.0f))
		{
			check (false, va ("the grunt dies in the pit (still alive %.2f s after it went down)", G->time - pk.downAt));
			finish ();
		}
		return;
	}
	pk.diedAt = G->time;
	const float took = pk.diedAt - pk.downAt;
	Con_Printf ("pitkill: the grunt died %.2f s after it went down (its get-up due at %.2f s)\n", took, pk.upAt - pk.downAt);
	check (took <= dieWithin, va ("the grunt dies in the pit within %.1f s, down (%.2f s)", dieWithin, took));
	check (pk.diedAt < pk.upAt, "it died before its knockdown's time was up (not when it got up)");
	pk.lastBurst = G->vr_gib_burstsoundtime; // (its own death's, if any: not counted)
	pk.phase = 2;
}

// part 2: its gibs gone, quietly (a burst's sound moves vr_gib_burstsoundtime on: counted at the next frame)
void gibsFrame ()
{
	QCPP_VM ();
	if (G->vr_gib_burstsoundtime != pk.lastBurst)
	{
		pk.lastBurst = G->vr_gib_burstsoundtime;
		pk.bursts++;
	}
	if (G->time - pk.diedAt < quietWindow)
	{
		return;
	}
	const edict_t* t = PROG_TO_EDICT (pk.trigger);
	const int left = gibsIn (t);
	Con_Printf ("pitkill: %.1f s after: %d gibs left in the pit, %d gib burst sounds, the trigger %s\n",
	            quietWindow,
	            left,
	            pk.bursts,
	            t->v.solid == static_cast<float> (SOLID_TRIGGER) ? "armed" : "off");
	check (left == 0, va ("its gibs in the pit gone within %.0f s (%d left)", quietWindow, left));
	check (pk.bursts == 0, va ("no gib burst sound as the pit takes them (%d)", pk.bursts));
	check (t->v.solid == static_cast<float> (SOLID_TRIGGER), "the trigger armed again");
	finish ();
}
} // namespace

namespace qc
{
void VR_PitKillTest_Start ()
{
	pk = PitKillTest {};
	pk.started = game::glob<QG_VIEW> ().time;
	pk.waiting = true;
}

void VR_PitKillTest_Frame ()
{
	if (!pk.waiting && !pk.running)
	{
		return;
	}
	QCPP_VM ();
	if (pk.waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			pk.waiting = false;
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > pk.started + giveUp)
		{
			pk = PitKillTest {};
			Con_Printf ("pitkill: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	if (G->time > pk.started + giveUp)
	{
		check (false, "timed out");
		finish ();
		return;
	}
	const Ent was = G->self;
	G->self = Ent (pk.player);
	if (pk.phase == 0)
	{
		startedFrame ();
	}
	else if (pk.phase == 1)
	{
		fallFrame ();
	}
	else if (pk.phase == 2)
	{
		gibsFrame ();
	}
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
