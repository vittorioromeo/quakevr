// vr_armedgrunt_ragrate_test.cpp -- ragrate's test (vr_agrunt_test 246), hand-written C++: a knocked-down shotgun grunt and nailgun grunt
// fire at their weapon's own standing rate times vr_agrunt_ragfire_rate (docs/vr-port/RAGFIRE.md, "Rate").
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_ragrate_test.h"
#include "game_fields.h"
#include "../vr/tunables/vr_tunables_agrunt.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace fld
{
constexpr int flags = 76;
constexpr int health = 48;
constexpr int enemy = 75;
} // namespace fld
namespace qb
{
} // namespace qb
namespace bi = game::bi;
using game::Str;

constexpr int kCases = 2;
constexpr int kMaxShots = 16;
constexpr int kMsgs = 8;

struct RagRate
{
	int cases; // the case running (0: a shotgun, 1: a nailgun)
	float t0; // when this step began
	float fired0; // vr_ag_rf_fired at the knockdown
	float seen; // vr_ag_rf_fired as last seen
	int n; // shots recorded
	float times[kMaxShots];
	float keep[5]; // the cvars as they were: ragfire, keep_impact, time_min, time_max, rate
	char msgs[kMsgs][200];
	int msg;
};
RagRate rr;

const char* const kCvars[4] = {"vr_agrunt_ragfire", "vr_agrunt_fall_keep_impact", "vr_knockdown_time_min", "vr_knockdown_time_max"};

void SetCvar (qcvm_t* vm, const char* name, float v)
{
	char* val = rr.msgs[rr.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof rr.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}
} // namespace

namespace qc
{

void VR_AGRR_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const game::Ent p = G->vr_agt_player;
	game::Ent g_ = G->vr_agt_grunt;
	const float wids[kCases] = {4.0f, 6.0f}; // WID_SHOTGUN, WID_NAILGUN
	const char* const names[kCases] = {"shotgun", "nailgun"};

	QSETF (p, fld::flags, 1, (float)((int)E (p)->flags | 128)); // (FL_GODMODE)
	if (G->vr_agt_step == 0.0f)
	{
		if (rr.cases == 0)
		{
			rr.keep[0] = qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire);
			rr.keep[1] = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact);
			rr.keep[2] = qbi::cvar_hget (G->cvarh_vr_knockdown_time_min);
			rr.keep[3] = qbi::cvar_hget (G->cvarh_vr_knockdown_time_max);
			SetCvar (vm, kCvars[0], 1.0f);
			SetCvar (vm, kCvars[1], 100.0f);
			SetCvar (vm, kCvars[2], 40.0f);
			SetCvar (vm, kCvars[3], 40.0f);
		}
		if (rr.cases >= kCases)
		{
			for (int i = 0; i < 4; i++)
				SetCvar (vm, kCvars[i], rr.keep[i]);
			SetCvar (vm, "vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128)); // (FL_NOTARGET | FL_GODMODE)
			rr.cases = 0;
			return;
		}
		QSETF (p, fld::flags, 2, (float)((int)E (p)->flags | 64)); // (FL_NOTARGET: it hears nothing yet)
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (wids[rr.cases], 80.0f);
		QSETF (g_, fld::health, 3, 400.0f);
		rr.t0 = G->time;
		rr.n = 0;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < rr.t0 + 0.3f)
			return; // (its arms posed and sent first)
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 180.0f));
		qc::VR_Knockdown_Start (g_);
		bi::ragdollshovetopple (g_, G->v_forward, 1.0f, 0.0f, 40.0f);
		QSETI (g_, fld::enemy, 4, p);
		QSETF (p, fld::flags, 5, (float)((int)E (p)->flags & ~64));
		rr.seen = G->vr_ag_rf_fired;
		rr.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	// step 2: the shots' times
	while (rr.seen < G->vr_ag_rf_fired && rr.n < kMaxShots)
	{
		rr.times[rr.n++] = G->time - rr.t0;
		rr.seen += 1.0f;
	}
	rr.seen = G->vr_ag_rf_fired;
	const bool nails = rr.cases == 1;
	const int need = nails ? 12 : 5;
	const float waited = G->time - rr.t0;
	if (rr.n < need && waited < 40.0f && E (g_)->vr_ag_prop)
		return;

	// the verdict: its standing rate as the AI has it now (its firerate and skill), times vr_agrunt_ragfire_rate
	const float rate = qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_rate);
	const game::Ent oldself = G->self;
	G->self = g_;
	const float fr = qc::VR_AGAI_FireRate (g_);
	G->self = oldself;
	const float lo = 1.0f / (fr * rate) - 0.03f; // (the standing pause's least: 1 s)
	const float hi = 2.0f / (fr * rate) + 1.0f; // (its most 2 s; a blocked or off-cone look adds 0.2-0.25 s a time)
	bool ok = rr.n >= need;
	int pauses = 0, frames = 0;
	float minPause = 99.0f, maxPause = 0.0f, minFrame = 99.0f, maxFrame = 0.0f;
	// (its first shot vr_agrunt_ragfire_first to twice that after the shove (ragfire2 night: was one standing pause), its
	// arm coming round and a look again 0.25 s on allowed)
	const float soon = qvr::vr_agrunt_ragfire_first.value;
	if (rr.n >= 1 && (rr.times[0] < soon - 0.03f || rr.times[0] > 2.0f * soon + 1.0f))
		ok = false;
	for (int i = 1; i < rr.n; i++)
	{
		const float gap = rr.times[i] - rr.times[i - 1];
		if (nails && gap < 0.8f)
		{
			frames++;
			minFrame = gap < minFrame ? gap : minFrame;
			maxFrame = gap > maxFrame ? gap : maxFrame;
		}
		else
		{
			pauses++;
			minPause = gap < minPause ? gap : minPause;
			maxPause = gap > maxPause ? gap : maxPause;
		}
	}
	if (pauses && (minPause < lo || maxPause > hi))
		ok = false;
	if (nails && (frames < 6 || minFrame < 0.1f / rate - 0.02f || maxFrame > 0.6f))
		ok = false;
	char what[sizeof rr.msgs[0]];
	if (nails)
		snprintf (what,
		          sizeof what,
		          "%s ragfire (x%.2f of a standing %.2fx rate): first %.2f s, frames %d x %.3f-%.3f s (0.1/rate %.3f), pauses %d x %.2f-%.2f s (standing 1-2 s / rate: %.2f-%.2f)%s",
		          names[rr.cases],
		          rate,
		          fr,
		          rr.n ? rr.times[0] : -1.0f,
		          frames,
		          frames ? minFrame : 0.0f,
		          maxFrame,
		          0.1f / rate,
		          pauses,
		          pauses ? minPause : 0.0f,
		          maxPause,
		          lo + 0.03f,
		          hi - 1.0f,
		          rr.n < need ? ": too few shots" : "");
	else
		snprintf (what,
		          sizeof what,
		          "%s ragfire (x%.2f of a standing %.2fx rate): first %.2f s, %d gaps %.2f-%.2f s (standing 1-2 s / rate: %.2f-%.2f)%s",
		          names[rr.cases],
		          rate,
		          fr,
		          rr.n ? rr.times[0] : -1.0f,
		          pauses,
		          pauses ? minPause : 0.0f,
		          maxPause,
		          lo + 0.03f,
		          hi - 1.0f,
		          rr.n < need ? ": too few shots" : "");
	snprintf (rr.msgs[rr.msg % kMsgs], sizeof rr.msgs[0], "%s", what);
	qc::VR_AGT_Check (Str (PR_SetEngineString (rr.msgs[rr.msg++ % kMsgs])), ok ? 1.0f : 0.0f);
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	rr.cases++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
