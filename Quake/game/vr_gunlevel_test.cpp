// vr_gunlevel_test.cpp -- corpsegun's gun-against-the-level test (vr_agrunt_test 281), hand-written C++ (his answer
// 2026-12-07: "ensure that weapons held by active ragdolls or dead enemies properly collide with the enemy ragdoll
// itself ... and the surrounding geometry (I sometimes see an active ragdoll's gun penetrating the nearby
// ground/Wall)"). Ends on `agtest: test 281 over`. (The grip half is test 280, vr_corpsegun_test.cpp.)
//   0 a shotgun grunt knocked down backwards against the wall it stands by (alive, kept down): its gun's shape and the
//     weapon as the server has it (drawn) stay out of the wall and the floor (box3d::ragdollGunLevelDepth) as it falls
//     and lies
//   1 the same with a rocket launcher (the longest gun)
//   2 a shotgun grunt killed by the wall (an ordinary death: deathgun holds its gun on its dead hand): the same while
//     it holds it
// The run sets vr_knockdown_gun_level to 1 at least (a dead one's gun meets the level; default 1 since corpsegun8). Cases 0 and 1
// are checked only when it was 2 (a living ragdoll's gun meets the level only then;
// default 1: printed). Each checked case checks the depth held 3 frames (the least of three: an arm swinging the gun at the floor at ~200 units/s
// dips it for a frame, pushed out in 1-2) and a one-frame cap.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_gunlevel_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/vr_box3d.hpp"
#include "../vr/cvars/vr_cvars_knockdown.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kMsgs = 8;
constexpr int kCases = 3;
constexpr float kWatch = 3.0f; // s: the fall and lying watched
constexpr float kSettle = 0.25f; // s: measured from then
constexpr float kTolShape = 1.5f; // units: the gun shape's deepest allowed in the level held 3 frames (the contacts' slop and speculative margin)
constexpr float kTolPeak = 4.0f; // units: and in one frame (an arm's fast swing at the floor; past its box's middle it would stay in)
constexpr float kTolDrawn = 2.0f; // units: the weapon as the server has it (a frame behind the shape)
constexpr float Least (float a, float b)
{
	return a < b ? a : b;
}

struct GunLevel
{
	int cs; // the case
	float t0; // when the step began
	float shape; // the gun shape's deepest in the level held 3 frames (units)
	float drawn; // the weapon entity's
	float peak; // the gun shape's deepest in one frame
	float last[2]; // its depth the last two frames
	float lastDrawn[2]; // the weapon's
	int guns; // the most gun shapes seen
	int measured; // frames measured
	int noRagdoll; // frames past kSettle without its ragdoll
	int notHeld; // ... with it, its gun not in its hand
	float keep[8]; // the cvars as they were
	float levelWas; // vr_knockdown_gun_level as it was (the run sets it to 1 at least: a dead one's gun)
	char msgs[kMsgs][300];
	int msg;
};
GunLevel gl;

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
	return gl.msgs[gl.msg++ % kMsgs];
}

void SetCvar (const char* name, float v)
{
	char* val = Msg (); // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof gl.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

void Check (const char* what, bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}
} // namespace

namespace qc
{

void VR_AGGL_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;

	E (p)->flags = (float)((int)E (p)->flags | 128 | 64); // (FL_GODMODE, FL_NOTARGET)
	if (G->vr_agt_step == 0.0f)
	{
		if (gl.cs == 0)
		{
			for (int i = 0; i < 8; i++)
				gl.keep[i] = bi::cvar (Str (PR_SetEngineString (kCvars[i])));
			SetCvar (kCvars[0], 0.0f); // (no shots from the floor)
			SetCvar (kCvars[1], 40.0f); // (it stays down)
			SetCvar (kCvars[2], 40.0f);
			SetCvar (kCvars[3], 60.0f); // (the dead one holds its gun through the watch)
			SetCvar (kCvars[4], 60.0f);
			SetCvar (kCvars[5], 0.0f); // (no last shots)
			SetCvar (kCvars[6], 0.0f); // (its killing shots never knock its gun out of its hand)
			SetCvar (kCvars[7], 1.0f); // (deathgun: the vr_agrunt tests run with it off)
			gl.levelWas = qvr::vr_knockdown_gun_level.value;
			if (gl.levelWas < 1.0f)
				SetCvar ("vr_knockdown_gun_level", 1.0f); // (its corpse case: the corpses' option on, default 1)
		}
		if (gl.cs >= kCases)
		{
			for (int i = 0; i < 8; i++)
				SetCvar (kCvars[i], gl.keep[i]);
			SetCvar ("vr_knockdown_gun_level", gl.levelWas);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128));
			gl.cs = 0;
			return;
		}
		// (2000: the wall the player faces; it stands 24 units before it, facing him)
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (gl.cs == 1 ? 10.0f : 4.0f, 2000.0f);
		E (g_)->health = gl.cs == 2 ? 20.0f : 400.0f;
		gl.t0 = G->time;
		gl.shape = gl.drawn = gl.peak = 0.0f;
		gl.last[0] = gl.last[1] = gl.lastDrawn[0] = gl.lastDrawn[1] = 0.0f;
		gl.guns = gl.measured = gl.noRagdoll = gl.notHeld = 0;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < gl.t0 + 0.3f || !E (g_)->vr_ag_prop)
		{
			if (G->time > gl.t0 + 5.0f)
			{
				Check ("gunlevel: its grunt never stood armed", false);
				qc::VR_AGT_Remove (g_);
				gl.cs++;
				G->vr_agt_step = 0.0f;
			}
			return; // (its arms posed and sent first)
		}
		if (gl.cs == 2)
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
		gl.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	// the gun against the wall and the floor each frame of the fall and lying
	const int num = NUM_FOR_EDICT (g_.ed ());
	int guns = 0;
	float drawn = 0.0f;
	const float d = qvr::box3d::ragdollGunLevelDepth (num, guns, drawn);
	const bool held = E (g_)->vr_ag_prop && E (E (g_)->vr_ag_prop)->owner == g_;
	if (G->time >= gl.t0 + kSettle && d < 0.0f)
		gl.noRagdoll++;
	else if (G->time >= gl.t0 + kSettle && !held)
		gl.notHeld++;
	if (d >= 0.0f && held && G->time >= gl.t0 + kSettle)
	{
		gl.measured++;
		gl.guns = guns > gl.guns ? guns : gl.guns;
		const float heldShape = Least (d, Least (gl.last[0], gl.last[1]));
		const float heldDrawn = Least (drawn, Least (gl.lastDrawn[0], gl.lastDrawn[1]));
		gl.last[1] = gl.last[0];
		gl.last[0] = d;
		gl.lastDrawn[1] = gl.lastDrawn[0];
		gl.lastDrawn[0] = drawn;
		gl.shape = heldShape > gl.shape ? heldShape : gl.shape;
		gl.drawn = heldDrawn > gl.drawn ? heldDrawn : gl.drawn;
		gl.peak = d > gl.peak ? d : gl.peak;
	}
	if (G->time < gl.t0 + kWatch)
		return;
	static constexpr const char* names[kCases] = {"shotgun downed", "launcher downed", "shotgun dead"};
	char* const what = Msg ();
	snprintf (what,
	          sizeof gl.msgs[0],
	          "gunlevel: %s: %d fr (%d no ragdoll, %d not held), %d shapes, in the level: %.2f, drawn %.2f, peak %.2f",
	          names[gl.cs],
	          gl.measured,
	          gl.noRagdoll,
	          gl.notHeld,
	          gl.guns,
	          gl.shape,
	          gl.drawn,
	          gl.peak);
	// (a living ragdoll's gun meets the level only with vr_knockdown_gun_level 2 (corpsegun6's fallback, default 1: a
	// dead one's): its cases are measured and printed, checked only then)
	if (gl.cs < 2 && gl.levelWas < 2.0f)
		Con_Printf ("%s (not checked: vr_knockdown_gun_level < 2)\n", what);
	else
		Check (what,
		       gl.measured > 0 && gl.guns >= 1 && gl.shape <= kTolShape && gl.drawn <= kTolDrawn && gl.peak <= kTolPeak);
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	gl.cs++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
