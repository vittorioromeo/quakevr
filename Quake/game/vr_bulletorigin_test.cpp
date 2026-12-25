// vr_bulletorigin_test.cpp -- vr_agrunt_test 247 (vrtesthall; bulletorigin, his words 2026-12-01: "For armed
// humanoids, shots should come out of their weapon's muzzles. For non-armed-humanoids, feel free to fix the issue as
// suggested.").
//   1. A vanilla grunt (vr_agrunt_repl 0): EnemyFireBullets' src 10 units along its own facing at 0.7 of its height,
//      with the frame's v_forward turned 90 degrees off by an unrelated makevectors first (before: 10 along that stale
//      v_forward).
//   2. Armed humanoids, held still with their guns drawn: a replaced grunt with its own gun (one gun: before, it fired
//      from its body), a replaced enforcer (its own rifle's laser) and a grunt with a picked-up shotgun: each shot starts
//      within a unit of its drawn gun's muzzle (VR_AG_DrawnMuzzle, measured by VR_AGMZ_Fire as test 85 does).
// A frame test; ends on "agtest: test 247 over: N passed, M failed".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "game_consts.h"
#include "gview/vr_bulletorigin_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace qb
{
} // namespace qb
namespace bi = game::bi;
using game::Str;

constexpr int boArmed = 3; // the armed cases: a native grunt, a native enforcer, a picked-up shotgun
constexpr int boDrawFrames = 10; // frames held before the shots: their arms drawn (weapondrawnpose 21/22 known)
constexpr int boGiveUp = 300; // frames: a safety net (a gun never drawn)
constexpr float boMuzzleTol = 1.0f; // units
constexpr float boSrcTol = 0.05f; // units: the vanilla src is plain arithmetic
constexpr int boMsgs = 8;
constexpr float boFlNotarget = 64.0f, boFlGodmode = 128.0f;

struct BulletOrigin
{
	game::Ent g[boArmed] {};
	int frames;
	float flags0; // the player's flags as they were
	char msgs[boMsgs][240];
	int msg;
};
BulletOrigin bo;

const char* const boNames[boArmed] = {"a replaced grunt's own gun",
                                      "a replaced enforcer's own rifle",
                                      "a grunt's picked-up shotgun"};

char* boMsg ()
{
	return bo.msgs[bo.msg++ % boMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
}

void boCheck (bool ok, const char* what)
{
	qc::VR_AGT_Check (Str (Str (PR_SetEngineString (what))), ok ? 1.0f : 0.0f);
}

void boSetCvar (qcvm_t* vm, const char* name, const char* val)
{
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

glm::vec3 boAhead (const game::Ent& p, float fw, float side)
{
	const float yaw = E (p)->angles.y * 0.0174533f;
	const glm::vec3 f (qbi::cos (yaw), qbi::sin (yaw), 0.0f);
	const glm::vec3 l (-f.y, f.x, 0.0f);
	return E (p)->origin + f * fw + l * side;
}

// 1. A vanilla grunt's EnemyFireBullets from 10 units along its own facing, whatever v_forward was.
void boVanilla (qcvm_t* vm, QG_VIEW* G, const game::Ent& p)
{
	const game::Ent g = qc::VR_AGRT_Make (0.0f, boAhead (p, 200.0f, 0.0f), 0.0f);
	const game::Ent oldself = G->self;
	G->self = g;
	g.set (&qfields::enemy, p);
	const glm::vec3 junk = E (g)->angles + glm::vec3 (0.0f, 90.0f, 0.0f); // (a stale makevectors: 90 degrees off)
	bi::makevectors (E (g)->angles);
	glm::vec3 want = E (g)->origin + G->v_forward * 10.0f;
	want.z = E (g)->absmin.z + E (g)->size.z * 0.699999988f;
	bi::makevectors (junk);
	glm::vec3 stale = E (g)->origin + G->v_forward * 10.0f; // (where the old code fired from)
	stale.z = want.z;
	const glm::vec3 none (0.0f, 0.0f, -99999.0f);
	G->vr_tracer_from = none;
	qc::EnemyFireBullets (1.0f, qbi::normalize (E (p)->origin - E (g)->origin), glm::vec3 (0.0f));
	const glm::vec3 src = G->vr_tracer_from;
	const float staleOff = qbi::vlen (stale - want);
	G->self = oldself;
	Con_Printf ("bulletorigin: vanilla grunt at %.1f %.1f %.1f: src %.2f %.2f %.2f, want %.2f %.2f %.2f\n",
	            E (g)->origin.x,
	            E (g)->origin.y,
	            E (g)->origin.z,
	            src.x,
	            src.y,
	            src.z,
	            want.x,
	            want.y,
	            want.z);
	const float off = qveq (src, none) ? 999.0f : qbi::vlen (src - want);
	char* s = boMsg ();
	snprintf (s,
	          sizeof bo.msgs[0],
	          "a vanilla grunt fires from 10 units along its own facing at 0.7 of its height (%.2f off; a stale v_forward 90 deg away)",
	          off);
	boCheck (off <= boSrcTol, s);
	s = boMsg ();
	snprintf (s, sizeof bo.msgs[0], "the stale v_forward's spot is not the right one (%.1f off: the case can tell)", staleOff);
	boCheck (staleOff > 5.0f, s);
	qc::VR_AGRT_Remove (g);
}
} // namespace

namespace qc
{

void VR_BulletOrigin_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const game::Ent p = G->vr_agt_player;
	if (G->vr_agt_step == 0.0f)
	{
		bo.flags0 = E (p)->flags;
		p.set (&qfields::flags, (float)((int)E (p)->flags | (int)boFlNotarget | (int)boFlGodmode));
		VR_AGRT_Save ();
		VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 0.0f); // (a replacement keeps its own gun: no tier roll, no pair)
		boSetCvar (vm, "vr_agrunt_test_kind", "0");
		boVanilla (vm, G, p);
		bo.g[0] = game::Ent (VR_AGRT_Make (0.0f, boAhead (p, 300.0f, -96.0f), 1.0f));
		bo.g[1] = game::Ent (VR_AGRT_Make (qk::VR_AM_ENFORCER, boAhead (p, 300.0f, 96.0f), 1.0f));
		bo.g[2] = game::Ent (VR_AGT_Spawn (4.0f, 300.0f)); // (WID_SHOTGUN, straight ahead)
		bo.frames = 0;
		G->vr_agt_step = 1.0f;
		return;
	}
	bo.frames++;
	bool drawn = true;
	for (int i = 0; i < boArmed; i++)
	{
		const game::Ent g = bo.g[i];
		g.set (&qfields::nextthink, G->time + 1.0f); // (its AI held: it fires as told)
		g.set (&qfields::takedamage, 0.0f);
		g.set (&qfields::enemy, p);
		drawn = drawn && E (g)->vr_ag_prop;
	}
	if (bo.frames < boDrawFrames || (!drawn && bo.frames < boGiveUp))
		return;
	for (int i = 0; i < boArmed; i++)
	{
		const game::Ent g = bo.g[i];
		const game::Ent pr = E (g)->vr_ag_prop;
		char* s = boMsg ();
		if (!pr)
		{
			snprintf (s, sizeof bo.msgs[0], "%s: no drawn gun", boNames[i]);
			boCheck (false, s);
			continue;
		}
		const float native = E (pr)->vr_ag_native;
		const glm::vec3 o = VR_AGMZ_Fire (g, pr);
		const glm::vec3 dir = qbi::normalize (VR_AI_Origin (G->self, p) - E (pr)->origin);
		const glm::vec3 m = VR_AG_DrawnMuzzle (pr, dir);
		const bool fired = !qveq (o, glm::vec3 (0.0f, 0.0f, -99999.0f));
		const float off = fired ? qbi::vlen (o - m) : 999.0f;
		const float body = fired ? qbi::vlen (o - E (g)->origin) : 0.0f;
		Con_Printf ("bulletorigin: %s (native %g, two guns %d): shot from %.1f %.1f %.1f, muzzle %.1f %.1f %.1f\n",
		            boNames[i],
		            native,
		            E (g)->vr_ag_prop2 ? 1 : 0,
		            o.x,
		            o.y,
		            o.z,
		            m.x,
		            m.y,
		            m.z);
		snprintf (s,
		          sizeof bo.msgs[0],
		          "%s: its shot from its drawn muzzle (%.2f off, %.1f from its origin; its own gun %g)%s",
		          boNames[i],
		          off,
		          body,
		          native,
		          fired ? "" : ": no shot");
		boCheck (fired && off <= boMuzzleTol && (i == 2 || native != 0.0f), s);
	}
	for (int i = 0; i < boArmed; i++)
	{
		if (i == 2)
			VR_AGT_Remove (bo.g[i]);
		else
			VR_AGRT_Remove (bo.g[i]);
		bo.g[i] = G->world;
	}
	VR_AGRT_Restore ();
	p.set (&qfields::flags, bo.flags0);
	G->vr_agt_step = 0.0f;
	boSetCvar (vm, "vr_agrunt_test", "0");
}

} // namespace qc

#endif
