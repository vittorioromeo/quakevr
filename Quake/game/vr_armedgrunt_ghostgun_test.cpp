// vr_armedgrunt_ghostgun_test.cpp -- ghostgun's test (vr_agrunt_test 259), hand-written C++: a knocked-down armed grunt
// never fires a weapon it does not hold drawn, and always gets up (his flat notes 2026-12-03: "a knocked-down grunt
// could not get up. I could not see any weapon in his hands, yet he kept facing me and shooting at me").
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS). Ends on `agtest: test 259 over`.
//   0 told of you while down (a tug's FoundTarget on it): its knockdown's think kept, it gets up on time, nothing forced
//   1 its knockdown's think taken (th_run set on its ragdoll, what HuntTarget did): up by vr_agrunt_ragfire_downmax, no
//     shot after it
//   2 disarmed while down (VR_AG_DropHeld): no shot after, it gets up
//   3 its weapon unseen while down (its model gone): no shot after, refusals counted, it gets up
//   4 kept down long (vr_knockdown_time 40 s): fires, then none past vr_agrunt_ragfire_downmax, up by it (forced). One that
//     fell with its gun's barrel through its own body (ragclear) or pointing away rightly fires none: knocked down again,
//     a quarter turn on, at most kFalls times, all but the shot asked of each
#include "game_rt.h"
#include "game_bi.h"
#include "decls/base.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_ghostgun_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/tunables/vr_tunables_agrunt.hpp"

// the functions' numbers (their game_table.cpp lines)
namespace fnum
{
constexpr int VR_Knockdown_Think = 9355;
} // namespace fnum

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kCases = 5;
constexpr int kMsgs = 8;
constexpr int kFalls = 4; // (case 4)
constexpr float kDownMax = 6.0f; // (vr_agrunt_ragfire_downmax for cases 1 and 4)
constexpr float kSlack = 4.0f; // s: its get-up (rising, an active get-up's frames) after it is due

struct GhostGun
{
	int cases; // the case running
	int falls; // case 4: its falls so far that left it no shot
	float t0; // when this step began (the knockdown, in step 2)
	float seen; // vr_ag_rf_fired as last seen
	int shots; // shots since the knockdown
	int shotsAfter; // ... after the case's event (a disarm, its gun hidden, past the most time down)
	float firstShot; // s after the knockdown, -1 none
	float event; // s after the knockdown its event came, -1 not yet
	float rose; // s after the knockdown it got up, -1 not yet
	bool thinkKept; // case 0: its knockdown's think right after FoundTarget
	bool propGone; // case 2: its weapon record cleared by the disarm
	qc::RagFireStats stats0; // ragfireStats at the knockdown
	float keepDownMax; // vr_agrunt_ragfire_downmax as it was
	float keep[4]; // the cvars as they were
	char msgs[kMsgs][300];
	int msg;
};
GhostGun gg;

const char* const kCvars[4] = {"vr_agrunt_ragfire", "vr_agrunt_fall_keep_impact", "vr_knockdown_time_min", "vr_knockdown_time_max"};
const char* const kNames[kCases] = {"told of you while down",
                                    "its knockdown's think taken",
                                    "disarmed while down",
                                    "its weapon unseen while down",
                                    "kept down 40 s"};

void SetCvar (const char* name, float v)
{
	char* val = gg.msgs[gg.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof gg.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

// How long it is kept down by its own rules in case c (vr_knockdown_time_min = _max), and when it must be up by.
float DownTime (int c)
{
	return c == 1 || c == 4 ? 40.0f : c == 0 ? 2.0f : 5.0f;
}
float UpBy (int c)
{
	return c == 1 || c == 4 ? kDownMax + kSlack : DownTime (c) + kSlack + 2.0f;
}
} // namespace

namespace qc
{

void VR_AGGG_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;
	const int c = gg.cases;

	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE)
	if (G->vr_agt_step == 0.0f)
	{
		if (c == 0)
		{
			gg.keep[0] = qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire);
			gg.keep[1] = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact);
			gg.keep[2] = qbi::cvar_hget (G->cvarh_vr_knockdown_time_min);
			gg.keep[3] = qbi::cvar_hget (G->cvarh_vr_knockdown_time_max);
			gg.keepDownMax = qvr::vr_agrunt_ragfire_downmax.value;
			SetCvar (kCvars[0], 1.0f);
			SetCvar (kCvars[1], 100.0f); // (no drop as it lands)
		}
		if (c >= kCases)
		{
			for (int i = 0; i < 4; i++)
				SetCvar (kCvars[i], gg.keep[i]);
	#ifndef QVR_RELEASE // (a release's tunables are constants: no pin, those cases are for a development build)
			qvr::vr_agrunt_ragfire_downmax.value = gg.keepDownMax;
	#endif
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128)); // (FL_NOTARGET | FL_GODMODE)
			gg.cases = 0;
			return;
		}
		SetCvar (kCvars[2], DownTime (c));
		SetCvar (kCvars[3], DownTime (c));
	#ifndef QVR_RELEASE // (as above)
		qvr::vr_agrunt_ragfire_downmax.value = c == 1 || c == 4 ? kDownMax : 12.0f;
	#endif
		E (p)->flags = (float)((int)E (p)->flags | 64); // (FL_NOTARGET: it hears nothing yet)
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (4.0f, 80.0f); // (WID_SHOTGUN)
		E (g_)->health = 400.0f;
		gg.t0 = G->time;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < gg.t0 + 0.3f)
			return; // (its arms posed and sent first)
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 180.0f + 90.0f * (float)gg.falls));
		qc::VR_Knockdown_Start (g_);
		bi::ragdollshovetopple (g_, G->v_forward, 1.0f, 0.0f, 40.0f);
		E (p)->flags = (float)((int)E (p)->flags & ~64);
		gg.thinkKept = false;
		if (c == 0)
		{
			// (a tug on a downed one's weapon: VR_AG_TugBegin's FoundTarget, its enemy you now)
			g_.set (&qfields::enemy, G->world);
			const Ent oldself = G->self;
			G->self = g_;
			g_.set (&qfields::enemy, p);
			qc::FoundTarget (g_);
			G->self = oldself;
			gg.thinkKept = E (g_)->think.num () == game::Fn (fnum::VR_Knockdown_Think).num ();
		}
		else
		{
			g_.set (&qfields::enemy, p);
		}
		if (c == 1)
		{
			// (what HuntTarget did to a ragdoll before: its run set on it, its knockdown's think gone)
			g_.set (&qfields::think, E (g_)->th_run);
			g_.set (&qfields::nextthink, G->time + 0.1f);
		}
		gg.seen = G->vr_ag_rf_fired;
		gg.shots = gg.shotsAfter = 0;
		gg.firstShot = gg.event = gg.rose = -1.0f;
		gg.propGone = false;
		gg.stats0 = ragfireStats ();
		gg.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	// step 2: its shots, the case's event, its get-up
	const float waited = G->time - gg.t0;
	while (gg.seen < G->vr_ag_rf_fired)
	{
		gg.seen += 1.0f;
		gg.shots++;
		if (gg.firstShot < 0.0f)
			gg.firstShot = waited;
		if (gg.event >= 0.0f)
			gg.shotsAfter++;
	}
	if (gg.rose < 0.0f && E (g_)->vr_knockdown != 1.0f)
		gg.rose = waited;
	if (gg.event < 0.0f && gg.rose < 0.0f)
	{
		if ((c == 1 || c == 4) && waited >= kDownMax)
			gg.event = waited; // (past the most time down: no shot from now)
		else if ((c == 2 || c == 3) && (gg.firstShot >= 0.0f || waited >= 2.5f))
		{
			gg.event = waited;
			if (c == 2)
			{
				qc::VR_AG_DropHeld (g_, glm::vec3 (0.0f, 0.0f, 0.0f)); // (a disarm while down: a kick, a shot, a grab)
				gg.propGone = !E (g_)->vr_ag_prop;
			}
			else if (E (g_)->vr_ag_prop)
			{
				bi::setmodel (E (g_)->vr_ag_prop, Str (PR_SetEngineString (""))); // (held, yet nothing drawn)
			}
		}
	}
	if (gg.rose < 0.0f && waited < UpBy (c) + 1.0f)
		return;

	const int forced = ragfireStats ().forced - gg.stats0.forced;
	const int lost = ragfireStats ().thinkLost - gg.stats0.thinkLost;
	const int unheld = ragfireStats ().unheld - gg.stats0.unheld;
	const bool up = gg.rose >= 0.0f && gg.rose <= UpBy (c);
	bool ok = up;
	const int heldOff = (ragfireStats ().offCone - gg.stats0.offCone) + (ragfireStats ().blocked - gg.stats0.blocked);
	if (c == 4 && ok && gg.firstShot < 0.0f && gg.shotsAfter == 0 && forced >= 1 && heldOff > 0 && gg.falls < kFalls - 1)
	{
		gg.falls++;
		qc::VR_AGT_Remove (g_);
		G->vr_agt_grunt = G->world;
		G->vr_agt_step = 0.0f;
		return;
	}
	gg.falls = 0;
	switch (c)
	{
		case 0:
			ok = ok && gg.thinkKept && forced == 0;
			break;
		case 1:
			ok = ok && lost >= 1 && gg.shotsAfter == 0;
			break;
		case 2:
			ok = ok && gg.propGone && gg.event >= 0.0f && gg.shotsAfter == 0;
			break;
		case 3:
			ok = ok && gg.event >= 0.0f && gg.shotsAfter == 0 && unheld >= 1;
			break;
		default:
			ok = ok && gg.firstShot >= 0.0f && gg.firstShot < kDownMax && gg.shotsAfter == 0 && forced >= 1;
			break;
	}
	char* const what = gg.msgs[gg.msg++ % kMsgs];
	snprintf (what,
	          sizeof gg.msgs[0],
	          "ghostgun: %s: up %.1f s (by %.1f), shots %d (first %.1f s), %d after its event at %.1f s; think kept %d, "
	          "forced %d (think lost %d), refused unheld %d, weapon record gone %d, held off (pointing away, blocked) %d",
	          kNames[c],
	          gg.rose,
	          UpBy (c),
	          gg.shots,
	          gg.firstShot,
	          gg.shotsAfter,
	          gg.event,
	          gg.thinkKept ? 1 : 0,
	          forced,
	          lost,
	          unheld,
	          gg.propGone ? 1 : 0,
	          heldOff);
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	gg.cases++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
