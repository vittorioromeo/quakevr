// vr_armedgrunt_gunbody_test.cpp -- gunbody's test (vr_agrunt_test 258), hand-written C++: Gun Collides With Owner
// (vr_knockdown_gun_collide). A shotgun, a nailgun and a rocket launcher grunt shoved down: the weapon gets its shape on
// the hand (the engine's vr_box3d_gunbody.cpp) and stays outside the torso and legs as the body falls and lies (the
// deepest of points through the weapon's box, box3d::ragdollGunDepth); with the setting off no shape is made (its depth
// printed for comparison).
// Test 284 (gunfall): ten weapons, a pistol to a rocket launcher and a knight's sword, on the humanoids that carry them,
// each toppled backwards, to each side and forwards (`scratch1` rounds, 1 when 0, each up to kTurn degrees
// off; `scratch2` 1 + the only weapon's row; `scratch4` 1 + the only way; you stand where it faced, `scratch3` units off,
// 100 when 0): how much of the barrel (its grip to its muzzle) lies in its own torso, head or legs, for how long it aims
// at you and holds its fire for its own body, how far its aim is off you and when it first fires.
// Test 312 (groundshots): five guns knocked down for their natural time with you standing still at 16 places round them,
// 3 and 6 m off (`scratch1` rounds, 3 when 0; `scratch2` 1 + the only gun; `scratch4` 1 + the only place): shots, hits on
// you, seconds down, the gun's overlap with its own body. A revolver has to fire twice in most of its falls.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_ent.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_gunbody_test.h"
#include "game_fields.h"
#include "../vr/vr_box3d.hpp"
#include "../vr/tunables/vr_tunables_agrunt.hpp"
#include "console.h"
#include "cvar.h"

#ifdef QVR_TESTS

	#include <math.h>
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

// Test 284's weapons, ways to fall and measures.
struct FallGun
{
	float wid;
	float kind; // vr_agrunt_test_kind: 0 the grunt, 1 the enforcer, 2 the knight
	const char* name;
	float most; // cm: once it aims, this deep in its holder's body at most (over kClear: measured 2026-12-26 at seeds 1 to 3)
};
// clang-format off
constexpr FallGun kFallGuns[] = {
	{31.0f, 0.0f, "revolver", 1.0f}, {29.0f, 0.0f, "nail pistol", 1.0f}, {4.0f, 0.0f, "shotgun", 2.0f},
	{5.0f, 0.0f, "super shotgun", 3.5f}, {6.0f, 0.0f, "nailgun", 1.6f}, {15.0f, 0.0f, "grunt's rifle", 1.0f},
	{16.0f, 1.0f, "enforcer's rifle", 1.0f}, {11.0f, 0.0f, "thunderbolt", 1.0f}, {10.0f, 0.0f, "rocket launcher", 2.8f},
	{13.0f, 2.0f, "knight's sword", 1.0f},
};
constexpr const char* kWays[] = {"back", "its left", "front", "its right"}; // (90 degrees on each)
// clang-format on
constexpr int kNFallGuns = sizeof kFallGuns / sizeof kFallGuns[0];
constexpr int kNWays = sizeof kWays / sizeof kWays[0];
constexpr float kFallWatch = 7.0f; // s: each fall watched after the shove
constexpr float kFallLie = 1.5f; // s: lying from then
constexpr float kTurn = 25.0f; // deg: a fall's way off its own by at most this, by chance
constexpr float kIn = 1.0f; // units: this much of the barrel inside its body counts as through it
constexpr float kClear = 1.0f; // cm: the weapon this deep in its holder's body once it aims counts as in it
constexpr float kAimed = 10.0f; // deg: this near you it aims

struct FallSum
{
	int falls, frames, in; // falls watched; lying frames; ... with the barrel in its body
	int fallFrames, fallIn; // as it falls
	int ended; // falls that ended so
	float deepest; // the most of the barrel inside (units)
	float box; // the weapon's box's deepest lying (units)
	int aimed, held; // lying frames aimed within its cone; ... held for its own body
	int fired; // falls it fired in
	float first; // their first shots, summed (s)
	float shots;
	float ang; // lying frames' angle off you, summed (deg)
	int angN;
	// (gunclear) the weapon as drawn in its hips, belly, legs, head and other arm (cm): from its first aimed frame on, its
	// frames, those over kClear and the deepest; before that the same; its chest's deepest from then on
	int clearFrames, clearOver, wayFrames, wayOver;
	float clearMost, wayMost, chestMost;
	float aimedAt, aimedN; // its first aimed frame (s), summed; falls that aimed
};

struct GunBody
{
	// (test 284)
	FallSum gun[kNFallGuns], way[kNWays], now;
	int round, rounds;
	bool through; // the barrel in its body in the last frame
	const char* part;
	float seen; // vr_ag_rf_fired at the shove
	glm::vec3 home;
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

const char* const kFallCvars[4] =
    {"vr_agrunt_ragfire", "vr_knockdown_time_min", "vr_knockdown_time_max", "vr_agrunt_fall_keep_impact"};
constexpr float kInMost = 5.0f; // %: the barrel in its body lying, over all the falls
constexpr float kHeldMost = 5.0f; // %: ... its fire held for that while on target

void SetCvar (const char* name, float v)
{
	char* val = gb.msgs[gb.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof gb.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

// groundshots: units: what vr_agrunt_ragfire_overlap lets its gun into its own body on top of the tests' limits.
float Allowed ()
{
	return qbi::max_ (0.0f, qvr::vr_agrunt_ragfire_overlap.value);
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

namespace
{
void AddFall (FallSum& to, const FallSum& f)
{
	to.falls += f.falls;
	to.frames += f.frames;
	to.in += f.in;
	to.fallFrames += f.fallFrames;
	to.fallIn += f.fallIn;
	to.ended += f.ended;
	to.deepest = f.deepest > to.deepest ? f.deepest : to.deepest;
	to.box = f.box > to.box ? f.box : to.box;
	to.aimed += f.aimed;
	to.held += f.held;
	to.fired += f.fired;
	to.first += f.first;
	to.shots += f.shots;
	to.ang += f.ang;
	to.angN += f.angN;
	to.clearFrames += f.clearFrames;
	to.clearOver += f.clearOver;
	to.wayFrames += f.wayFrames;
	to.wayOver += f.wayOver;
	to.clearMost = f.clearMost > to.clearMost ? f.clearMost : to.clearMost;
	to.wayMost = f.wayMost > to.wayMost ? f.wayMost : to.wayMost;
	to.chestMost = f.chestMost > to.chestMost ? f.chestMost : to.chestMost;
	to.aimedAt += f.aimedAt;
	to.aimedN += f.aimedN;
}

float Share (int n, int of)
{
	return of > 0 ? 100.0f * (float)n / (float)of : 0.0f;
}

void PrintFalls (const char* name, const FallSum& f)
{
	Con_Printf (
	    "gunfall: %-17s %2d falls: in its body falling %3.0f%%, lying %3.0f%% of the time, %2d ended so, most %4.1f u "
	    "(box %4.1f); on target %3.0f%%, held for its body %3.0f%% of that; fired in %2d, first %.2f s, %.1f shots; aim %3.0f deg off\n",
	    name,
	    f.falls,
	    Share (f.fallIn, f.fallFrames),
	    Share (f.in, f.frames),
	    f.ended,
	    f.deepest,
	    f.box,
	    Share (f.aimed, f.angN),
	    Share (f.held, f.aimed),
	    f.fired,
	    f.fired ? f.first / (float)f.fired : -1.0f,
	    f.falls ? f.shots / (float)f.falls : 0.0f,
	    f.angN ? f.ang / (float)f.angN : -1.0f);
	Con_Printf ("gunclear: %-17s aimed in %2.0f of %2d, after %.2f s; from then on over %.0f cm %4.1f%%, most %4.1f cm (chest %4.1f); before %4.1f%%, most %4.1f cm\n",
	            name,
	            f.aimedN,
	            f.falls,
	            f.aimedN > 0.0f ? f.aimedAt / f.aimedN : -1.0f,
	            kClear,
	            Share (f.clearOver, f.clearFrames),
	            f.clearMost,
	            f.chestMost,
	            Share (f.wayOver, f.wayFrames),
	            f.wayMost);
}
} // namespace

void VR_AGGF_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const game::Ent p = G->vr_agt_player;
	game::Ent g_ = G->vr_agt_grunt;
	const int only = (int)Cvar_VariableValue ("scratch2") - 1;

	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE)
	if (G->vr_agt_step == 0.0f)
	{
		if (gb.cases == 0 && gb.round == 0)
		{
			for (int i = 0; i < 4; i++)
				gb.keep[i] = CvarNow (kFallCvars[i]);
			SetCvar (kFallCvars[0], 1.0f);
			SetCvar (kFallCvars[1], 40.0f); // (it stays down)
			SetCvar (kFallCvars[2], 40.0f);
			SetCvar (kFallCvars[3], 100.0f); // (it keeps its weapon as it lands)
			gb.rounds = (int)Cvar_VariableValue ("scratch1");
			gb.rounds = gb.rounds < 1 ? 1 : gb.rounds;
			gb.home = E (p)->origin;
			for (FallSum& f : gb.gun)
				f = FallSum {};
			for (FallSum& f : gb.way)
				f = FallSum {};
		}
		if (only >= 0 && only < kNFallGuns && gb.cases / kNWays != only)
			gb.cases = gb.cases / kNWays < only ? only * kNWays : kNFallGuns * kNWays;
		const int onlyWay = (int)Cvar_VariableValue ("scratch4") - 1;
		while (onlyWay >= 0 && onlyWay < kNWays && gb.cases < kNFallGuns * kNWays && gb.cases % kNWays != onlyWay)
			gb.cases++;
		if (only >= 0 && only < kNFallGuns && gb.cases / kNWays != only)
			gb.cases = kNFallGuns * kNWays;
		if (gb.cases >= kNFallGuns * kNWays && ++gb.round < gb.rounds)
		{
			gb.cases = only >= 0 && only < kNFallGuns ? only * kNWays : 0;
			gb.cases += onlyWay >= 0 && onlyWay < kNWays ? onlyWay : 0;
		}
		if (gb.cases >= kNFallGuns * kNWays)
		{
			FallSum all = {};
			for (int i = 0; i < kNFallGuns; i++)
			{
				if (gb.gun[i].falls)
					PrintFalls (kFallGuns[i].name, gb.gun[i]);
				if (gb.gun[i].aimedN > 0.0f)
				{
					// (gunclear: from its first aimed frame lying on, never deeper in its own body than its limit)
					const FallSum& f = gb.gun[i];
					const float most = kFallGuns[i].most + Allowed () * 3.81f;
					char* const clear = gb.msgs[gb.msg++ % kMsgs];
					snprintf (clear,
					          sizeof gb.msgs[0],
					          "gunclear: %s: once it aims, %.1f cm in its own body at most (%.1f allowed), over %.0f cm %.1f%% of the time; its chest %.1f cm",
					          kFallGuns[i].name,
					          f.clearMost,
					          most,
					          kClear,
					          Share (f.clearOver, f.clearFrames),
					          f.chestMost);
					qc::VR_AGT_Check (Str (PR_SetEngineString (clear)), f.clearMost <= most ? 1.0f : 0.0f);
				}
				AddFall (all, gb.gun[i]);
			}
			for (int i = 0; i < kNWays; i++)
			{
				if (gb.way[i].falls)
					PrintFalls (kWays[i], gb.way[i]);
			}
			PrintFalls ("all", all);
			for (int i = 0; i < 4; i++)
				SetCvar (kFallCvars[i], gb.keep[i]);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128)); // (FL_NOTARGET | FL_GODMODE)
			char* const what = gb.msgs[gb.msg++ % kMsgs];
			snprintf (what,
			          sizeof gb.msgs[0],
			          "gunfall: the barrel in its own body %.1f%% of the time lying, %d of %d falls ended so; its fire held for that %.1f%% of "
			          "the time on target",
			          Share (all.in, all.frames),
			          all.ended,
			          all.falls,
			          Share (all.held, all.aimed));
			qc::VR_AGT_Check (Str (PR_SetEngineString (what)),
			                  all.falls > 0 && Share (all.in, all.frames) <= kInMost && Share (all.held, all.aimed) <= kHeldMost
			                      ? 1.0f
			                      : 0.0f);
			gb.cases = 0;
			gb.round = 0;
			return;
		}
		E (p)->flags = (float)((int)E (p)->flags | 64); // (FL_NOTARGET: it hears nothing yet)
		bi::setorigin (p, gb.home);
		const float kindWas = CvarNow ("vr_agrunt_test_kind");
		SetCvar ("vr_agrunt_test_kind", kFallGuns[gb.cases / kNWays].kind);
		const float dist = Cvar_VariableValue ("scratch3");
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (kFallGuns[gb.cases / kNWays].wid, (dist > 0.0f ? dist : 100.0f) + 24.0f);
		SetCvar ("vr_agrunt_test_kind", kindWas);
		QSETF (g_, fld::health, 5, 400.0f);
		gb.t0 = G->time;
		gb.now = FallSum {};
		gb.through = false;
		gb.part = "-";
		G->vr_agt_step = 1.0f;
		return;
	}
	const FallGun& gun = kFallGuns[gb.cases / kNWays];
	const int way = gb.cases % kNWays;
	const int num = NUM_FOR_EDICT (PROG_TO_EDICT (g_.ofs ()));
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < gb.t0 + 0.3f)
			return; // (its arms posed and sent first)
		const float turn = kTurn * (2.0f * qbi::random () - 1.0f);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 180.0f - 90.0f * (float)way + turn));
		qc::VR_Knockdown_Start (g_);
		bi::ragdollshovetopple (g_, G->v_forward, 1.0f, 0.0f, 40.0f);
		g_.set (&qfields::enemy, p);
		E (p)->flags = (float)((int)E (p)->flags & ~64);
		gb.seen = G->vr_ag_rf_fired;
		gb.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	const float t = G->time - gb.t0;
	const game::Ent prop = E (g_)->vr_ag_prop;
	FallSum& f = gb.now;
	if (prop && t >= kSettle)
	{
		const bool lying = t >= kFallLie;
		qc::VR_AG_DrawnFrame (prop);
		const glm::vec3 fw = qbi::normalize (G->vr_ag_df_fw);
		const glm::vec3 grip = E (prop)->origin;
		glm::vec3 m = qc::weaponmuzzle (prop);
		if (gun.kind == 2.0f || qbi::vlen (m - grip) < 1.0f)
			m = grip + fw * 32.0f; // (a blade)
		const char* part = "-";
		const float in = qvr::box3d::ragdollLineInside (num, grip, m, part);
		gb.through = in > kIn + Allowed ();
		if (gb.through)
			gb.part = part;
		if (gun.kind != 2.0f)
		{
			float chest = 0.0f;
			const char* where = "-";
			const float cm = qvr::box3d::ragdollGunInBody (num, chest, where);
			const glm::vec3 to = qbi::normalize (E (p)->origin - m);
			const float c = glm::dot (fw, to);
			const float ang = bi::atan2 (qbi::vlen (to - fw * c), c) * 57.2957802f;
			if (lying && ang <= kAimed && f.aimedN == 0.0f)
			{
				f.aimedN = 1.0f;
				f.aimedAt = t;
			}
			const bool aimed = f.aimedN > 0.0f;
			(aimed ? f.clearFrames : f.wayFrames)++;
			(aimed ? f.clearOver : f.wayOver) += cm > kClear ? 1 : 0;
			(aimed ? f.clearMost
			       : f.wayMost) = cm > (aimed ? f.clearMost : f.wayMost) ? cm : (aimed ? f.clearMost : f.wayMost);
			f.chestMost = aimed && chest > f.chestMost ? chest : f.chestMost;
			if (CvarNow ("vr_agrunt_debug") >= 1.0f && ++gb.frames % 7 == 0)
				Con_Printf ("gunclear: t %.2f aim %3.0f in %.1f cm (%s) chest %.1f line %.1f (%s)\n",
				            t,
				            ang,
				            cm,
				            where,
				            chest,
				            in,
				            part);
		}
		(lying ? f.frames : f.fallFrames)++;
		(lying ? f.in : f.fallIn) += gb.through ? 1 : 0;
		if (lying)
		{
			f.deepest = in > f.deepest ? in : f.deepest;
			int guns = 0;
			float drawn = 0.0f, drift = 0.0f;
			const float d = qvr::box3d::ragdollGunDepth (num, guns, drawn, drift);
			f.box = d > f.box ? d : f.box;
			if (gun.kind != 2.0f)
			{
				const glm::vec3 at = E (p)->origin;
				const glm::vec3 to = qbi::normalize (at - m);
				const float c = glm::dot (fw, to);
				const float ang = bi::atan2 (qbi::vlen (to - fw * c), c) * 57.2957802f;
				f.ang += ang;
				f.angN++;
				if (ang <= CvarNow ("vr_agrunt_ragfire_cone"))
				{
					f.aimed++;
					f.held += qvr::box3d::ragdollBlocksShot (num, prop.ed (), m, at) ? 1 : 0;
				}
			}
		}
	}
	if (G->vr_ag_rf_fired > gb.seen)
	{
		if (!f.fired)
			f.first = t;
		f.fired = 1;
		f.shots += G->vr_ag_rf_fired - gb.seen;
		gb.seen = G->vr_ag_rf_fired;
	}
	if (t < kFallWatch)
		return;
	f.falls = 1;
	f.ended = gb.through ? 1 : 0;
	Con_Printf (
	    "gunfall: round %d %s to %s: in its body falling %.0f%%, lying %.0f%% (most %.1f u, last its %s%s), box %.1f u; aim %.0f deg, on "
	    "target %.0f%%, held for its body %.0f%% of that; %.0f shots, first %.2f s%s\n",
	    gb.round,
	    gun.name,
	    kWays[way],
	    Share (f.fallIn, f.fallFrames),
	    Share (f.in, f.frames),
	    f.deepest,
	    gb.part,
	    gb.through ? ", still" : "",
	    f.box,
	    f.angN ? f.ang / (float)f.angN : -1.0f,
	    Share (f.aimed, f.angN),
	    Share (f.held, f.aimed),
	    f.shots,
	    f.fired ? f.first : -1.0f,
	    prop ? "" : " (weapon lost)");
	Con_Printf ("gunclear: round %d %s to %s: aimed after %.2f s; from then on over %.1f%%, most %.1f cm (chest %.1f); before %.1f%%, most %.1f cm\n",
	            gb.round,
	            gun.name,
	            kWays[way],
	            f.aimedN > 0.0f ? f.aimedAt : -1.0f,
	            Share (f.clearOver, f.clearFrames),
	            f.clearMost,
	            f.chestMost,
	            Share (f.wayOver, f.wayFrames),
	            f.wayMost);
	AddFall (gb.gun[gb.cases / kNWays], f);
	AddFall (gb.way[way], f);
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	gb.cases++;
	G->vr_agt_step = 0.0f;
}

namespace
{
// Test 312 (groundshots): the guns, the measures of each.
struct ShotGun
{
	float wid;
	const char* name;
};
constexpr ShotGun kShotGuns[] =
    {{31.0f, "revolver"}, {29.0f, "nail pistol"}, {4.0f, "shotgun"}, {6.0f, "nailgun"}, {5.0f, "super shotgun"}};
constexpr int kNShotGuns = sizeof kShotGuns / sizeof kShotGuns[0];
constexpr int kPlaces = 16; // you every 45 degrees round it, 3 and 6 m off
constexpr float kShotFrom[2] = {79.0f, 157.0f}; // units
constexpr float kCmUnit = 3.81f;
constexpr float kOver = 0.25f; // units: its gun this deep in its body is in it
constexpr float kYourHealth = 1000.0f;
constexpr float kLate = 0.6f; // s: its last nails on their way as it gets up
constexpr float kTwice = 80.0f; // %: a pistol grunt fires twice or more in this many of its falls at least

struct ShotSum
{
	int falls, fired, twice, shots, hits;
	float down, first; // s, summed
	int frames, over; // lying frames once it aims; ... its gun in its own body
	float deep, chest, hand; // the deepest (units)
	float longest; // the longest it stayed in (s)
	float deepAt; // the deepest: when (s after the shove)
	int deepCase, deepRound;
};

struct GroundShots
{
	ShotSum gun[kNShotGuns], now;
	int cases, round, rounds;
	float t0, seen, health, in, downAt;
	bool aimed;
	glm::vec3 home, homeAng, stand;
	float keep[2];
};
GroundShots gs;

const char* const kShotCvars[2] = {"vr_agrunt_ragfire", "vr_agrunt_fall_keep_impact"};

void AddShots (ShotSum& to, const ShotSum& f)
{
	to.falls += f.falls;
	to.fired += f.fired;
	to.twice += f.twice;
	to.shots += f.shots;
	to.hits += f.hits;
	to.down += f.down;
	to.first += f.first;
	to.frames += f.frames;
	to.over += f.over;
	if (f.deep > to.deep)
	{
		to.deep = f.deep;
		to.deepAt = f.deepAt;
		to.deepCase = f.deepCase;
		to.deepRound = f.deepRound;
	}
	to.chest = f.chest > to.chest ? f.chest : to.chest;
	to.hand = f.hand > to.hand ? f.hand : to.hand;
	to.longest = f.longest > to.longest ? f.longest : to.longest;
}

void PrintShots (const char* name, const ShotSum& f)
{
	const float n = f.falls ? (float)f.falls : 1.0f;
	Con_Printf ("groundshots: %-13s %3d falls: %.2f shots, %.2f hits a fall (%.0f%%); once %3.0f%%, twice %3.0f%%; down %.2f s, first %.2f s\n",
	            name,
	            f.falls,
	            (float)f.shots / n,
	            (float)f.hits / n,
	            Share (f.hits, f.shots),
	            Share (f.fired, f.falls),
	            Share (f.twice, f.falls),
	            f.down / n,
	            f.fired ? f.first / (float)f.fired : -1.0f);
	Con_Printf ("groundshots: ... %-13s aimed, in its body %.1f%%, most %.2f u (chest %.2f, hand %.2f), longest %.2f s; worst: place %d round %d at %.2f s\n",
	            name,
	            Share (f.over, f.frames),
	            f.deep,
	            f.chest,
	            f.hand,
	            f.longest,
	            f.deepCase,
	            f.deepRound,
	            f.deepAt);
}
} // namespace

void VR_AGGS_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const game::Ent p = G->vr_agt_player;
	game::Ent g_ = G->vr_agt_grunt;
	const int only = (int)Cvar_VariableValue ("scratch2") - 1;
	const int onlyPlace = (int)Cvar_VariableValue ("scratch4") - 1;
	const int count = kNShotGuns * kPlaces;

	E (p)->flags = (float)((int)E (p)->flags & ~128); // (no FL_GODMODE: its hits are counted by your health)
	if (G->vr_agt_step == 0.0f)
	{
		if (gs.rounds == 0)
		{
			gs = GroundShots {};
			for (int i = 0; i < 2; i++)
				gs.keep[i] = CvarNow (kShotCvars[i]);
			SetCvar (kShotCvars[0], 1.0f);
			SetCvar (kShotCvars[1], 100.0f); // (it keeps its weapon as it lands)
			gs.rounds = (int)Cvar_VariableValue ("scratch1");
			gs.rounds = gs.rounds < 1 ? 3 : gs.rounds;
			// (the test hall's open west half, as test 248's)
			gs.home = glm::vec3 (-200.0f, -100.0f, 24.0f);
			gs.homeAng = glm::vec3 (0.0f, 90.0f, 0.0f);
		}
		while (gs.cases < count &&
		       ((only >= 0 && gs.cases / kPlaces != only) || (onlyPlace >= 0 && gs.cases % kPlaces != onlyPlace)))
			gs.cases++;
		if (gs.cases >= count && ++gs.round < gs.rounds)
		{
			gs.cases = 0;
			return;
		}
		if (gs.cases >= count)
		{
			for (int i = 0; i < kNShotGuns; i++)
			{
				if (gs.gun[i].falls)
					PrintShots (kShotGuns[i].name, gs.gun[i]);
			}
			const ShotSum& f = gs.gun[0];
			if (f.falls)
			{
				char* const what = gb.msgs[gb.msg++ % kMsgs];
				snprintf (what,
				          sizeof gb.msgs[0],
				          "groundshots: a revolver grunt fires twice or more in %.0f%% of its falls (at least %.0f), %.2f shots each",
				          Share (f.twice, f.falls),
				          kTwice,
				          (float)f.shots / (float)f.falls);
				qc::VR_AGT_Check (Str (PR_SetEngineString (what)), Share (f.twice, f.falls) >= kTwice ? 1.0f : 0.0f);
			}
			for (int i = 0; i < 2; i++)
				SetCvar (kShotCvars[i], gs.keep[i]);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~64); // (FL_NOTARGET)
			E (p)->health = 100.0f;
			gs = GroundShots {};
			return;
		}
		E (p)->flags = (float)((int)E (p)->flags | 64); // (FL_NOTARGET: it hears nothing yet)
		bi::setorigin (p, gs.home);
		E (p)->angles = gs.homeAng;
		E (p)->velocity = glm::vec3 (0.0f);
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (kShotGuns[gs.cases / kPlaces].wid, 100.0f);
		QSETF (g_, fld::health, 5, 400.0f);
		gs.t0 = G->time;
		gs.now = ShotSum {};
		gs.now.deepCase = gs.cases % kPlaces;
		gs.now.deepRound = gs.round;
		gs.in = 0.0f;
		gs.downAt = 0.0f;
		gs.aimed = false;
		G->vr_agt_step = 1.0f;
		return;
	}
	const int num = NUM_FOR_EDICT (PROG_TO_EDICT (g_.ofs ()));
	const int place = gs.cases % kPlaces;
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < gs.t0 + 0.3f)
			return; // (its arms posed and sent first)
		const float yaw = (E (g_)->angles.y + 45.0f * (float)(place / 2)) * 0.0174532925f;
		gs.stand = E (g_)->origin + glm::vec3 (cosf (yaw), sinf (yaw), 0.0f) * kShotFrom[place % 2];
		gs.stand.z = E (p)->origin.z;
		bi::setorigin (p, gs.stand);
		const float turn = kTurn * (2.0f * qbi::random () - 1.0f);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 180.0f + turn));
		qc::VR_Knockdown_Start (g_);
		bi::ragdollshovetopple (g_, G->v_forward, 1.0f, 0.0f, 40.0f);
		g_.set (&qfields::enemy, p);
		E (p)->flags = (float)((int)E (p)->flags & ~64);
		E (p)->health = gs.health = kYourHealth;
		gs.seen = G->vr_ag_rf_fired;
		gs.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	const float t = G->time - gs.t0;
	ShotSum& f = gs.now;
	// You: still, whatever hits you (each frame with damage a hit).
	bi::setorigin (p, gs.stand);
	E (p)->velocity = glm::vec3 (0.0f);
	f.hits += E (p)->health < gs.health ? 1 : 0;
	E (p)->health = gs.health = kYourHealth;
	if (G->vr_ag_rf_fired > gs.seen)
	{
		f.first = f.shots ? f.first : t;
		f.shots += (int)(G->vr_ag_rf_fired - gs.seen);
		gs.seen = G->vr_ag_rf_fired;
	}
	const game::Ent prop = E (g_)->vr_ag_prop;
	const bool down = E (g_)->vr_knockdown == 1.0f && !E (g_)->vr_kd_rise && t < 15.0f;
	if (down)
	{
		if (prop && t >= kSettle)
		{
			qc::VR_AG_DrawnFrame (prop);
			const glm::vec3 fw = qbi::normalize (G->vr_ag_df_fw);
			const glm::vec3 to = qbi::normalize (E (p)->origin - qc::weaponmuzzle (prop));
			gs.aimed = gs.aimed || glm::dot (fw, to) >= 0.9848f; // (within kAimed once)
			float chest = 0.0f, hand = 0.0f, gun = 0.0f;
			const char* where = "-";
			const float deep = qvr::box3d::ragdollGunInBody (num, chest, where) / kCmUnit;
			qvr::box3d::ragdollGripDepth (num, hand, gun);
			if (gs.aimed && deep >= 0.0f)
			{
				f.frames++;
				gs.in = deep > kOver ? gs.in + G->frametime : 0.0f;
				f.over += deep > kOver ? 1 : 0;
				f.longest = gs.in > f.longest ? gs.in : f.longest;
				f.chest = chest / kCmUnit > f.chest ? chest / kCmUnit : f.chest;
				f.hand = hand > f.hand ? hand : f.hand;
				if (deep > f.deep)
				{
					f.deep = deep;
					f.deepAt = t;
				}
			}
			if (CvarNow ("vr_agrunt_debug") >= 1.0f)
				Con_Printf ("groundshots: t %.2f aim %.0f in %.2f u (%s) chest %.2f shots %d hits %d\n",
				            t,
				            glm::degrees (acosf (glm::clamp (glm::dot (fw, to), -1.0f, 1.0f))),
				            deep,
				            where,
				            chest / kCmUnit,
				            f.shots,
				            f.hits);
		}
		return;
	}
	gs.downAt = gs.downAt > 0.0f ? gs.downAt : t;
	if (t < gs.downAt + kLate && E (g_)->vr_kd_rise)
		return;
	f.falls = 1;
	f.fired = f.shots >= 1 ? 1 : 0;
	f.twice = f.shots >= 2 ? 1 : 0;
	f.down = gs.downAt;
	Con_Printf ("groundshots: fall round %d %s place %d: %d shots, %d hits, first %.2f s, down %.2f s, most %.2f u at %.2f s\n",
	            gs.round,
	            kShotGuns[gs.cases / kPlaces].name,
	            place,
	            f.shots,
	            f.hits,
	            f.first,
	            f.down,
	            f.deep,
	            f.deepAt);
	AddShots (gs.gun[gs.cases / kPlaces], f);
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	gs.cases++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
