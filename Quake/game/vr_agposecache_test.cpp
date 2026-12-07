// vr_agposecache_test.cpp -- agposecache's regression net (vr_agrunt_test 282), hand-written C++ (his words 2026-12-07:
// "Please do 'Caching the grunts' pose checks' with a test-driven approach to catch any possible regression"). Ends on
// `agtest: test 282 over`.
// Armed grunts (a shotgun, an axe, a rocket launcher, a nailgun) each taken through the pose's sources in turn: idle
// (you unseen), hunting you (running, aiming, firing, reloading, blows), pain, your hand tugging its weapon, disarmed
// (its fists, then taking its weapon up again), knocked down, killed (a dead hand holding its gun). While it runs the
// engine records every answer of the `agpose` and `disarmhull` builtins with its question (vr_agposerec.hpp), and the
// test itself asks disarmhull each frame along a line from you to the grunt (its weapon's path and box, its hand's).
// Checked: every case posed, the sources each class must reach (idle and aim with a gun, a blow with the axe, fists),
// disarmhull answered with a volume found. Printed: the counts by source and the digest (`agposerec 282: ... digest`):
// two builds giving one digest on the same run answered alike, frame for frame.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_agposecache_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/vr_agposerec.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
namespace rec = qvr::agposerec;
using game::Ent;
using game::Str;

constexpr int kMsgs = 8;
constexpr int kCases = 4;
constexpr float kWids[kCases] = {4.0f, 2.0f, 10.0f, 6.0f}; // shotgun, axe, rocket launcher, nailgun (vr_weapon_ids.h)
constexpr const char* kNames[kCases] = {"shotgun", "axe", "rocket launcher", "nailgun"};
// the steps after it stands armed: how long each lasts (s)
enum Step
{
	SpawnStep = 0,
	ArmedStep,
	IdleStep,
	HuntStep,
	PainStep,
	TugStep,
	DisarmStep,
	KnockStep,
	DeathStep,
	Steps
};
constexpr float kLasts[Steps] = {0.0f, 5.0f, 1.0f, 3.0f, 1.0f, 1.0f, 2.5f, 2.0f, 1.0f};

struct PoseCache
{
	int cs; // the case
	float t0; // when the step began
	float nextHit; // the pain step's next hit
	int casePosed; // agpose calls in this case
	int callsAtStart; // agpose's count when the case began
	float flagsWas; // the player's flags as they were
	char msgs[kMsgs][300];
	int msg;
};
PoseCache pc; // seat-shared: a test's own (the server's one run)

char* Msg ()
{
	return pc.msgs[pc.msg++ % kMsgs];
}

void Check (const char* what, bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}

// the test's own disarmhull questions this frame: a line from your eyes to the grunt's middle (its weapon's path and
// box, its hand's on both sides)
void AskVolumes (Ent p, Ent g_)
{
	if (!E (g_)->vr_ag_prop)
		return;
	const glm::vec3 a = E (p)->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
	const glm::vec3 b = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 8.0f);
	const glm::vec3 lo = E (g_)->origin + E (g_)->mins - glm::vec3 (16.0f); // (its box and a little)
	const glm::vec3 hi = E (g_)->origin + E (g_)->maxs + glm::vec3 (16.0f);
	(void)bi::disarmhull (E (g_)->vr_ag_prop, 0.0f, a, b, 2.0f);
	(void)bi::disarmhull (g_, 1.0f, a, b, 2.0f);
	(void)bi::disarmhull (E (g_)->vr_ag_prop, 30.0f, lo, hi, 2.0f);
	(void)bi::disarmhull (g_, 31.0f, lo, hi, 2.0f);
	(void)bi::disarmhull (g_, 32.0f, lo, hi, 2.0f);
}

void Next (float step, float now)
{
	QG_VIEW* const G = (QG_VIEW*)qcvm->globals;
	G->vr_agt_step = step;
	pc.t0 = now;
}
} // namespace

namespace qc
{

void VR_AGPQ_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;
	const float now = G->time;
	const int step = (int)G->vr_agt_step;

	if (step == SpawnStep)
	{
		if (pc.cs == 0)
		{
			pc.flagsWas = E (p)->flags;
			rec::start ();
		}
		if (pc.cs >= kCases)
		{
			const rec::Counts& c = rec::counts ();
			rec::stop ();
			rec::print ("282");
			Check ("agposecache: idle with a gun posed", c.bySource[rec::Idle][2] > 0);
			Check ("agposecache: aiming with a gun posed", c.bySource[rec::Aim][2] > 0);
			Check ("agposecache: a blow with the axe posed", c.bySource[rec::Act][1] > 0);
			Check ("agposecache: fists posed (disarmed)",
			       c.bySource[rec::Idle][0] + c.bySource[rec::Run][0] + c.bySource[rec::Aim][0] + c.bySource[rec::Act][0] >
			           0);
			Check ("agposecache: the engine posed most", c.agposeDone * 2 > c.agpose);
			Check ("agposecache: disarmhull found its volumes", c.disarmhullMet > 0 && c.byWhat[0] > 0 && c.byWhat[2] > 0);
			E (p)->flags = pc.flagsWas;
			bi::cvar_set (Str (PR_SetEngineString ("vr_agrunt_test")), Str (PR_SetEngineString ("0")));
			pc.cs = 0;
			return;
		}
		E (p)->flags = (float)((int)E (p)->flags | 128 | 64); // (FL_GODMODE, FL_NOTARGET: it stands idle first)
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (kWids[pc.cs], 160.0f);
		E (g_)->health = 400.0f;
		pc.callsAtStart = rec::counts ().agpose;
		Next (ArmedStep, now);
		return;
	}
	AskVolumes (p, g_);
	const bool over = now >= pc.t0 + kLasts[step];
	if (step == ArmedStep)
	{
		if (E (g_)->vr_ag_prop && now >= pc.t0 + 0.3f)
			Next (IdleStep, now); // (its arms posed and sent first)
		else if (over)
		{
			char* const what = Msg ();
			snprintf (what, sizeof pc.msgs[0], "agposecache: %s: its grunt never stood armed", kNames[pc.cs]);
			Check (what, false);
			qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
			pc.cs++;
			Next (SpawnStep, now);
		}
		return;
	}
	if (!over)
	{
		if (step == PainStep && now >= pc.nextHit && E (g_)->health > 0.0f)
		{
			qc::T_Damage (g_, p, p, 4.0f);
			pc.nextHit = now + 0.3f;
		}
		return;
	}
	// the step over: the next one begun
	if (step == IdleStep)
	{
		E (p)->flags = (float)((int)E (p)->flags & ~64); // (seen now)
		qc::VR_AGT_Hunt (g_);
		Next (HuntStep, now);
	}
	else if (step == HuntStep)
	{
		pc.nextHit = now;
		Next (PainStep, now);
	}
	else if (step == PainStep)
	{
		if (E (g_)->vr_ag_prop)
			g_.set (&qfields::vr_ag_tug_pl, p); // (your hand on its weapon: its tug's stretch)
		Next (TugStep, now);
	}
	else if (step == TugStep)
	{
		g_.set (&qfields::vr_ag_tug_pl, G->world);
		if (E (g_)->vr_ag_prop)
			qc::VR_AG_Disarm (g_, glm::vec3 (0.0f, 1.0f, 0.0f), 60.0f, Str (PR_SetEngineString ("agposecache")));
		Next (DisarmStep, now);
	}
	else if (step == DisarmStep)
	{
		if (E (g_)->health > 0.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 180.0f));
			qc::VR_Knockdown_Start (g_);
			bi::ragdollshovetopple (g_, G->v_forward, 1.0f, 0.0f, 40.0f);
		}
		Next (KnockStep, now);
	}
	else if (step == KnockStep)
	{
		E (g_)->armorvalue = 0.0f;
		E (g_)->armortype = 0.0f;
		E (g_)->health = 20.0f;
		for (int hit = 0; hit < 40 && E (g_)->health > 0.0f; hit++)
			qc::T_Damage (g_, p, p, 25.0f);
		Next (DeathStep, now);
	}
	else
	{
		const int posed = rec::counts ().agpose - pc.callsAtStart;
		char* const what = Msg ();
		snprintf (what, sizeof pc.msgs[0], "agposecache: %s: posed %d times", kNames[pc.cs], posed);
		Check (what, posed > 0);
		qc::VR_AGT_Remove (g_);
		G->vr_agt_grunt = G->world;
		E (p)->flags = (float)((int)E (p)->flags | 64);
		pc.cs++;
		Next (SpawnStep, now);
	}
}

} // namespace qc

#endif
