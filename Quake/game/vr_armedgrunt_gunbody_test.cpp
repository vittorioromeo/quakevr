// vr_armedgrunt_gunbody_test.cpp -- gunbody's test (vr_agrunt_test 258), hand-written C++: Gun Collides With Owner
// (vr_knockdown_gun_collide). A shotgun, a nailgun and a rocket launcher grunt shoved down: the weapon gets its shape on
// the hand (the engine's vr_box3d_gunbody.cpp) and stays outside the torso and legs as the body falls and lies (the
// deepest of points through the weapon's box, box3d::ragdollGunDepth); with the setting off no shape is made (its depth
// printed for comparison).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_gunbody_test.h"
#include "game_fields.h"
#include "../vr/vr_box3d.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace fld
{
constexpr int flags = 76;
constexpr int health = 48;
} // namespace fld
namespace bi = game::bi;
using game::Str;

constexpr int kCases = 4;
constexpr int kMsgs = 8;
constexpr float kWatch = 3.0f; // s: the fall and lying watched after the shove
constexpr float kSettle = 0.25f; // s: measured from then (the weapon as made, against the chest, pushed out)
constexpr float kLie = 1.5f; // s: lying from then (the fall before)
constexpr float kTolFall = 1.5f; // units: deepest allowed as it falls (gunbody3's target)
constexpr float kTol = 1.0f; // units: deepest allowed lying (the contacts' slop)
constexpr float kDrift = 0.5f; // units: the shape's farthest allowed off the drawn weapon (its refit's tolerance 0.25)

struct GunBody
{
	int cases; // the case running
	float t0; // when this step began
	float deepest; // the weapon's deepest in the torso and legs so far, lying (units)
	float deepAt; // when (s after the shove)
	float fall; // ... and as it fell (kSettle to kLie)
	float fallAt;
	float drawn; // the server's weapon entity's deepest (units: a frame behind the drawn weapon; the off case's measure)
	float drift; // the gun shape's farthest off the weapon as drawn on its hand (units; -1 once not known)
	int guns; // the most gun shapes seen
	int frames; // frames measured
	float keep[4]; // the cvars as they were: ragfire, time_min, time_max, gun_collide
	char msgs[kMsgs][240];
	int msg;
};
GunBody gb;

const char* const kCvars[4] = {"vr_agrunt_ragfire", "vr_knockdown_time_min", "vr_knockdown_time_max", "vr_knockdown_gun_collide"};

void SetCvar (const char* name, float v)
{
	char* val = gb.msgs[gb.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof gb.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

float CvarNow (const char* name)
{
	return bi::cvar (Str (PR_SetEngineString (name)));
}
} // namespace

namespace qc
{

void VR_AGGB_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	(void)vm;
	const game::Ent p = G->vr_agt_player;
	game::Ent g_ = G->vr_agt_grunt;
	const float wids[kCases] = {4.0f, 6.0f, 10.0f, 4.0f}; // WID_SHOTGUN, WID_NAILGUN, WID_ROCKET_LAUNCHER; the shotgun, off
	const char* const names[kCases] = {"shotgun", "nailgun", "rocket launcher", "shotgun, setting off"};

	QSETF (p, fld::flags, 1, (float)((int)E (p)->flags | 128 | 64)); // (FL_GODMODE, FL_NOTARGET)
	if (G->vr_agt_step == 0.0f)
	{
		if (gb.cases == 0)
		{
			for (int i = 0; i < 4; i++)
				gb.keep[i] = CvarNow (kCvars[i]);
			SetCvar (kCvars[0], 0.0f); // (no shots from the floor)
			SetCvar (kCvars[1], 40.0f); // (it stays down)
			SetCvar (kCvars[2], 40.0f);
		}
		if (gb.cases >= kCases)
		{
			for (int i = 0; i < 4; i++)
				SetCvar (kCvars[i], gb.keep[i]);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128)); // (FL_NOTARGET | FL_GODMODE)
			gb.cases = 0;
			return;
		}
		SetCvar (kCvars[3], gb.cases == 3 ? 0.0f : 1.0f);
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (wids[gb.cases], 80.0f);
		QSETF (g_, fld::health, 2, 400.0f);
		gb.t0 = G->time;
		gb.deepest = 0.0f;
		gb.deepAt = 0.0f;
		gb.fall = 0.0f;
		gb.fallAt = 0.0f;
		gb.drawn = 0.0f;
		gb.drift = 0.0f;
		gb.guns = 0;
		gb.frames = 0;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < gb.t0 + 0.3f)
			return; // (its arms posed and sent first)
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 180.0f));
		qc::VR_Knockdown_Start (g_);
		bi::ragdollshovetopple (g_, G->v_forward, 1.0f, 0.0f, 40.0f);
		gb.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	// step 2: the weapon against the torso and legs each frame, for kWatch s of the fall and lying (from kSettle: the
	// weapon held against the chest as it is made is pushed out first)
	int guns = 0;
	float drawn = 0.0f, drift = 0.0f;
	const float d = qvr::box3d::ragdollGunDepth (NUM_FOR_EDICT (PROG_TO_EDICT (g_.ofs ())), guns, drawn, drift);
	if (d >= 0.0f && G->time >= gb.t0 + kSettle)
	{
		gb.frames++;
		gb.guns = guns > gb.guns ? guns : gb.guns;
		gb.drawn = drawn > gb.drawn ? drawn : gb.drawn;
		gb.drift = gb.drift < 0.0f || drift < 0.0f ? -1.0f : (drift > gb.drift ? drift : gb.drift);
		const bool lying = G->time >= gb.t0 + kLie;
		float& most = lying ? gb.deepest : gb.fall;
		if (d > most)
		{
			most = d;
			(lying ? gb.deepAt : gb.fallAt) = G->time - gb.t0;
		}
	}
	if (G->time < gb.t0 + kWatch)
		return;

	const bool off = gb.cases == 3;
	const bool ok = gb.frames > 0 && (off ? gb.guns == 0
	                                      : gb.guns >= 1 && gb.fall <= kTolFall && gb.deepest <= kTol &&
	                                            gb.drift >= 0.0f && gb.drift <= kDrift);
	char* const what = gb.msgs[gb.msg++ % kMsgs];
	snprintf (what,
	          sizeof gb.msgs[0],
	          "gunbody: %s: %d frames, %d gun shapes, deepest in torso or legs falling %.2f u (%.2f s), lying %.2f u (%.2f s), weapon entity %.2f u, off the drawn weapon %.2f u",
	          names[gb.cases],
	          gb.frames,
	          gb.guns,
	          gb.fall,
	          gb.fallAt,
	          gb.deepest,
	          gb.deepAt,
	          gb.drawn,
	          gb.drift);
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
	if (!off && g_->vr_ag_prop && gb.frames)
	{
		const int num = NUM_FOR_EDICT (g_.ed ());
		const glm::vec3 pelvis = qvr::box3d::ragdollPartMiddle (num, 0);
		const glm::vec3 above = pelvis + glm::vec3 (0.f, 0.f, 96.f);
		const auto* prop = game::Ent (g_->vr_ag_prop).ed ();
		const bool inside = qvr::box3d::ragdollBlocksShot (num, prop, pelvis, above);
		const bool through = qvr::box3d::ragdollBlocksShot (num, prop, above, pelvis);
		qc::VR_AGT_Check (Str::engine ("gunbody: muzzle in pelvis and shot through pelvis both blocked"), inside && through);
	}
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	gb.cases++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
