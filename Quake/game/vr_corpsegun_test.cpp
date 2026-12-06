// vr_corpsegun_test.cpp -- corpsegun's test (vr_agrunt_test 280), hand-written C++ (his answer 2026-12-07: "Prefer the gun
// when both are under the hand, but don't make it too lenient ... ensure that weapons held by active ragdoll or dead
// enemies properly collide with the enemy ragdoll itself ... and the surrounding geometry"). Ends on `agtest: test 280 over`.
//   0 a shotgun grunt knocked down backwards against the wall it stands by (alive, kept down): its gun's shape and the
//     weapon as the server has it (drawn) stay out of the wall and the floor (box3d::ragdollGunLevelDepth) as it falls
//     and lies
//   1 the same with a rocket launcher (the longest gun)
//   2 a shotgun grunt killed by the wall (an ordinary death: deathgun holds its gun on its dead hand): the same while
//     it holds it; then, on that corpse:
//   3 the grip on a limb of it beyond the gun's reach: the limb (as before)
//   4 the grip on the gun in its dead hand (the hand on its limbs too): the gun, not a limb (before: the hand or forearm)
//   5 that gun let go of onto the corpse: lying on it, the grip beyond its reach takes a limb
//   6 the grip on it there: the gun, not a limb
// Each grip case prints the hand's distance to the gun's box (units, cm) and whether it is on a limb (ragdollReach).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_corpsegun_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/vr_box3d.hpp"
#include "../vr/cvars/vr_cvars_agrunt.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kMsgs = 12;
constexpr int kClassname = 28; // (fld::classname)
constexpr float kWatch = 3.0f; // s: the fall and lying watched
constexpr float kSettle = 0.25f; // s: measured from then
constexpr float kTolShape = 1.5f; // units: the gun shape's deepest allowed in the level (the contacts' slop and speculative margin)
constexpr float kTolDrawn = 2.0f; // units: the weapon as the server has it (a frame behind the shape)
constexpr float kOutCm = 22.0f; // cm: "beyond its reach": the hand's point this far from the gun's box at least
constexpr int kMoveFrames = 12; // frames for the mock hand's move to reach the server (sent twice: it follows the hand)
constexpr int kGripFrames = 14; // frames the grip is held before its result is read
constexpr int kLetGoFrames = 40; // frames after letting go (the hold and the gun's let go settled)

struct CorpseGun
{
	int cs; // the case
	int step; // its step
	float t0; // when the step began
	int frames; // frames into a grip step
	float shape; // the gun shape's deepest in the level (units)
	float drawn; // the weapon entity's deepest
	int guns; // the most gun shapes seen
	int measured; // frames measured
	int gun; // the gun's entity on the corpse (its dead hand's, then the thrown one)
	int grabbed0; // deathgunStats.grabbed before a grip
	float gap; // the hand's point's distance to the gun's box as the grip began (units)
	bool onLimb; // ... and on a limb then
	glm::vec3 out; // the out-of-reach point
	float keep[8]; // the cvars as they were
	char msgs[kMsgs][300];
	int msg;
};
CorpseGun cg;

const char* const kCvars[8] = {"vr_agrunt_ragfire",
                               "vr_knockdown_time_min",
                               "vr_knockdown_time_max",
                               "vr_agrunt_deathgun_hold_min",
                               "vr_agrunt_deathgun_hold_max",
                               "vr_agrunt_deathgun_shots_chance",
                               "vr_agrunt_shotdisarm",
                               "vr_agrunt_deathgun"};

char* Msg ()
{
	return cg.msgs[cg.msg++ % kMsgs];
}

void SetCvar (const char* name, float v)
{
	char* val = Msg (); // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof cg.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

void Cmd (const char* text)
{
	bi::localcmd (Str (PR_SetEngineString (text)));
}

void Check (const char* what, bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}

Ent ThrownNear (Ent world, const glm::vec3& at)
{
	const Str cls (PR_SetEngineString ("thrown_weapon"));
	Ent best = world;
	float bestD = 1e30f;
	for (Ent e = bi::find (world, kClassname, cls); e; e = bi::find (e, kClassname, cls))
	{
		const float d = glm::length (E (e)->origin - at);
		if (d < bestD)
		{
			bestD = d;
			best = e;
		}
	}
	return best;
}

void RemoveThrown (Ent world)
{
	const Str cls (PR_SetEngineString ("thrown_weapon"));
	for (Ent e = bi::find (world, kClassname, cls); e; e = bi::find (world, kClassname, cls))
	{
		e.set (&qfields::weaponinst, world);
		bi::remove (e);
	}
}

// A point on a limb of corpse `g` at least kOutCm from gun `gun`'s box: along the way from the gun to each of a few
// points round the corpse's middle, the first point on a limb that far off. False: none found.
bool OutOfReach (Ent g, int gun, glm::vec3& at)
{
	const int num = NUM_FOR_EDICT (g.ed ());
	const float need = kOutCm * 0.01f * qc::VRMetersToUnits ();
	const float* const o = EDICT_NUM (gun)->v.origin;
	const glm::vec3 from (o[0], o[1], o[2]);
	const glm::vec3 mid = (glm::vec3 (E (g)->absmin) + glm::vec3 (E (g)->absmax)) * 0.5f;
	const glm::vec3 offs[5] =
	    {glm::vec3 (0.0f), glm::vec3 (12, 0, 0), glm::vec3 (-12, 0, 0), glm::vec3 (0, 12, 0), glm::vec3 (0, -12, 0)};
	for (const glm::vec3& o : offs)
	{
		const glm::vec3 to = mid + o;
		const float len = glm::length (to - from);
		for (float t = 0.0f; t <= len + 24.0f; t += 0.5f)
		{
			const glm::vec3 p = from + (to - from) * (t / (len > 0.0f ? len : 1.0f));
			if (qvr::box3d::weaponGap (gun, p) >= need && qvr::box3d::ragdollReach (num, p))
			{
				at = p;
				return true;
			}
		}
	}
	return false;
}
} // namespace

namespace qc
{

void VR_AGCG_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	(void)vm;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;
	const float m2u = qc::VRMetersToUnits ();

	E (p)->flags = (float)((int)E (p)->flags | 128 | 64); // (FL_GODMODE, FL_NOTARGET)
	if (G->vr_agt_step == 0.0f)
	{
		if (cg.cs == 0)
		{
			for (int i = 0; i < 8; i++)
				cg.keep[i] = bi::cvar (Str (PR_SetEngineString (kCvars[i])));
			SetCvar (kCvars[0], 0.0f); // (no shots from the floor)
			SetCvar (kCvars[1], 40.0f); // (it stays down)
			SetCvar (kCvars[2], 40.0f);
			SetCvar (kCvars[3], 60.0f); // (the dead one holds its gun through the grips)
			SetCvar (kCvars[4], 60.0f);
			SetCvar (kCvars[5], 0.0f); // (no last shots)
			SetCvar (kCvars[6], 0.0f); // (its killing shots never knock its gun out of its hand)
			SetCvar (kCvars[7], 1.0f);
			SetCvar ("vr_knockdown_debug", 3.0f);
		}
		if (cg.cs >= 3)
		{
			for (int i = 0; i < 8; i++)
				SetCvar (kCvars[i], cg.keep[i]);
			Cmd ("-grabmain\n");
			RemoveThrown (G->world);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128));
			cg.cs = 0;
			return;
		}
		RemoveThrown (G->world);
		// (2000: the wall the player faces; it stands 24 units before it, facing him)
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (cg.cs == 1 ? 10.0f : 4.0f, 2000.0f);
		E (g_)->health = cg.cs == 2 ? 20.0f : 400.0f;
		cg.t0 = G->time;
		cg.shape = cg.drawn = 0.0f;
		cg.guns = cg.measured = 0;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < cg.t0 + 0.3f || !E (g_)->vr_ag_prop)
		{
			if (G->time > cg.t0 + 5.0f)
			{
				Check ("corpsegun: its grunt never stood armed", false);
				qc::VR_AGT_Remove (g_);
				cg.cs++;
				G->vr_agt_step = 0.0f;
			}
			return; // (its arms posed and sent first)
		}
		if (cg.cs == 2)
		{
			E (g_)->armorvalue = 0.0f;
			E (g_)->armortype = 0.0f;
			for (int hit = 0; hit < 40 && E (g_)->health > 0.0f; hit++)
				qc::T_Damage (g_, p, p, 25.0f); // (from the player before it: it falls back, against the wall)
		}
		else
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 180.0f));
			qc::VR_Knockdown_Start (g_);
			bi::ragdollshovetopple (g_, G->v_forward, 1.0f, 0.0f, 40.0f); // (backwards, against the wall)
		}
		cg.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	const int num = NUM_FOR_EDICT (g_.ed ());
	if (G->vr_agt_step == 2.0f)
	{
		// the gun against the wall and the floor each frame of the fall and lying
		int guns = 0;
		float drawn = 0.0f;
		const float d = qvr::box3d::ragdollGunLevelDepth (num, guns, drawn);
		const bool held = E (g_)->vr_ag_prop && E (E (g_)->vr_ag_prop)->owner == g_;
		if (d >= 0.0f && held && G->time >= cg.t0 + kSettle)
		{
			cg.measured++;
			cg.guns = guns > cg.guns ? guns : cg.guns;
			cg.shape = d > cg.shape ? d : cg.shape;
			cg.drawn = drawn > cg.drawn ? drawn : cg.drawn;
		}
		if (G->time < cg.t0 + kWatch)
			return;
		static constexpr const char* names[3] = {"a shotgun grunt knocked down",
		                                         "a rocket launcher grunt knocked down",
		                                         "a shotgun grunt killed"};
		char* const what = Msg ();
		snprintf (what,
		          sizeof cg.msgs[0],
		          "corpsegun: %s by the wall: %d frames, %d gun shapes, deepest in the level: its shape %.2f u, the weapon %.2f u",
		          names[cg.cs],
		          cg.measured,
		          cg.guns,
		          cg.shape,
		          cg.drawn);
		Check (what, cg.measured > 0 && cg.guns >= 1 && cg.shape <= kTolShape && cg.drawn <= kTolDrawn);
		if (cg.cs < 2)
		{
			qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
			cg.cs++;
			G->vr_agt_step = 0.0f;
			return;
		}
		cg.gun = E (g_)->vr_ag_prop ? NUM_FOR_EDICT (E (g_)->vr_ag_prop.ed ()) : 0;
		cg.frames = 0;
		// (the player by the corpse, on its side away from the wall: the mock hand reaches it)
		glm::vec3 away = E (p)->origin - E (g_)->origin;
		away.z = 0.0f;
		away = glm::length (away) > 1.0f ? glm::normalize (away) : glm::vec3 (1.0f, 0.0f, 0.0f);
		bi::setorigin (p, glm::vec3 (E (g_)->origin.x, E (g_)->origin.y, E (p)->origin.z) + away * 40.0f);
		E (p)->velocity = glm::vec3 (0.0f);
		G->vr_agt_step = 3.0f;
		return;
	}
	// steps 3-6: the grips on the corpse (3, 5: beyond the gun's reach; 4, 6: on it)
	const int step = (int)G->vr_agt_step;
	const bool onGun = step == 4 || step == 6;
	const edict_t* gunEd = cg.gun > 0 ? EDICT_NUM (cg.gun) : nullptr;
	char line[160];
	if (cg.frames == 0 || cg.frames == kMoveFrames / 2)
	{
		if (!gunEd || gunEd->free)
		{
			snprintf (line, sizeof line, "corpsegun: grip %d: no gun on the corpse", step);
			Check (line, false);
			cg.cs = 3;
			G->vr_agt_step = 0.0f;
			return;
		}
		if (onGun)
		{
			// (the hand's point on the gun where a limb of it is under the hand too, along its length a little over it:
			// its handle is in the dead hand's grip, which keeps a hand off it; else its origin)
			const float* const o = gunEd->v.origin;
			glm::vec3 at (o[0], o[1], o[2] + 1.0f);
			if (cg.frames == 0)
			{
				vec3_t a = {-gunEd->v.angles[0], gunEd->v.angles[1], gunEd->v.angles[2]}, fw, rt, up;
				AngleVectors (a, fw, rt, up);
				bool found = false;
				for (float t = 0.0f; t <= 32.0f && !found; t += 1.0f)
				{
					for (const float s : {1.0f, -1.0f})
					{
						const glm::vec3 p = glm::vec3 (o[0], o[1], o[2]) + glm::vec3 (fw[0], fw[1], fw[2]) * (t * s) +
						                    glm::vec3 (0.0f, 0.0f, 2.0f);
						if (!found && qvr::box3d::weaponGap (cg.gun, p) <= 1.0f && qvr::box3d::ragdollReach (num, p))
						{
							cg.out = p;
							found = true;
						}
					}
				}
				if (!found)
					cg.out = at;
			}
			at = cg.out;
			snprintf (line, sizeof line, "vr_mock_hand_to main %g %g %g\n", at.x, at.y, at.z);
			Cmd (line);
		}
		else
		{
			if (cg.frames == 0 && !OutOfReach (g_, cg.gun, cg.out))
				cg.out = glm::vec3 (E (g_)->origin);
			snprintf (line, sizeof line, "vr_mock_hand_to main %g %g %g\n", cg.out.x, cg.out.y, cg.out.z);
			Cmd (line);
		}
	}
	if (cg.frames == kMoveFrames)
	{
		cg.gap = qvr::box3d::weaponGap (cg.gun, E (p)->handpos);
		cg.onLimb = qvr::box3d::ragdollReach (num, E (p)->handpos);
		cg.grabbed0 = deathgunStats.grabbed;
		Cmd ("+grabmain\n");
	}
	if (cg.frames == kMoveFrames + kGripFrames)
	{
		const bool limb = qvr::box3d::ragdollHeld (p.ed (), 1) != 0;
		// (its dead hand's: deathgun's count of guns taken from a dead hand; the lying one: gone, or the hand full and
		// not with a limb)
		const bool gunTaken = step == 4 ? deathgunStats.grabbed > cg.grabbed0
		                                : !gunEd || gunEd->free || (!limb && qc::VR_Hand_Free (p, 1.0f, 0.0f) == 0.0f);
		const bool ok = cg.onLimb && (onGun ? gunTaken && !limb : limb && !gunTaken);
		static constexpr const char* names[4] = {"a limb beyond its dead hand's gun",
		                                         "its dead hand's gun",
		                                         "a limb beyond the gun lying on it",
		                                         "the gun lying on it"};
		char* const what = Msg ();
		snprintf (what,
		          sizeof cg.msgs[0],
		          "corpsegun: the grip on %s: %s (the hand %.1f u = %.1f cm from the gun's box, %s a limb)",
		          names[step - 3],
		          gunTaken ? "the gun taken"
		          : limb   ? "a limb taken"
		                   : "nothing taken",
		          cg.gap,
		          cg.gap / m2u * 100.0f,
		          cg.onLimb ? "on" : "not on");
		Check (what, ok);
		if (step == 5 || step == 6 || !gunTaken)
			Cmd ("-grabmain\n");
	}
	if (step == 4 && cg.frames == kMoveFrames + kGripFrames + 6)
	{
		Cmd ("vr_mock_hand_to main by 0 0 8\n-grabmain\n"); // (let go of over the corpse: it falls on it)
	}
	if (cg.frames == kMoveFrames + kGripFrames + kLetGoFrames + (step == 4 ? 60 : 0))
	{
		if (step == 4)
		{
			const Ent t = ThrownNear (G->world, E (g_)->origin);
			cg.gun = t ? NUM_FOR_EDICT (t.ed ()) : 0;
		}
		cg.frames = 0;
		G->vr_agt_step = step == 6 ? 0.0f : (float)(step + 1);
		if (step == 6)
		{
			qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
			cg.cs = 3;
		}
		return;
	}
	cg.frames++;
}

} // namespace qc

#endif
