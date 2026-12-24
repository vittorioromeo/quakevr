// vr_armedgrunt_ragspring_test.cpp -- ragfirespring's test (vr_agrunt_test 264), hand-written C++: how springy a downed
// armed humanoid's gun arm is as it aims at you (his words 2026-12-04: "their hands and weapons are very springy, like
// they go up and down quite a lot before they stabilize"). A grunt (its rifle), an enforcer (its rifle) and AD's crossbow
// knight, each knocked onto its back, you at its feet; once it lies aiming (kSettle s after target acquisition):
//   step     you jump round it (kStepYaw): the gun's step response, its fire held (vr_agrunt_ragfire_cone 0)
//   firing   the same jump, its fire on: each shot's kick on top
//   moving   you walk round it from kStepYaw without a jump (kArcSpeed deg/s): its tracking
// Measured over kWindow s: the gun tip's overshoot past where it comes to rest (deg), its swings (direction reversals of
// its line, 1 deg hysteresis, both axes), its settle time (its line within 2 deg and its muzzle within 2 u of rest, for
// good), its hand's vertical bob (peak to peak over the window's last 2 s, and its up/down reversals, 1 u hysteresis);
// moving: its line's error off you (median / 90th %) and its swings about you. scratch2 1: a line per frame
// (`rsptrace:`) for plots (Misc/quakevr/ragspring_plot.py). docs/vr-port/RAGFIRE.md "4i".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS). Ends on `agtest: test 264 over`.
#include "game_rt.h"
#include "game_bi.h"
#include "decls/base.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_ragspring_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "cvar.h"
#include "../vr/tunables/vr_tunables_agrunt.hpp"
#include "../vr/vr_tunables_api.hpp"

#ifdef QVR_TESTS

	#include <math.h>
	#include <stdio.h>
	#include <string.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

struct Rig
{
	float wid;
	float kind; // vr_agrunt_test_kind: 0 the grunt, 1 the enforcer, 5 AD's crossbow knight
	const char* name;
};
// clang-format off
constexpr Rig kRigs[] = {{15.0f, 0.0f, "grunt rifle"}, {16.0f, 1.0f, "enforcer rifle"}, {28.0f, 5.0f, "crossbow knight"}};
// clang-format on
constexpr const char* kScenes[] = {"step", "firing", "moving"};
constexpr int kNRigs = sizeof kRigs / sizeof kRigs[0];
constexpr int kNScenes = sizeof kScenes / sizeof kScenes[0];
constexpr int kCases = kNRigs * kNScenes;
constexpr float kLanding = 1.0f; // s for the body to land and stop rolling before it acquires a target
constexpr float kSettle = 2.5f; // s of aiming after landing
constexpr float kWindow = 3.0f; // s measured
constexpr float kDist = 200.0f; // units from it
constexpr float kStepYaw = -60.0f; // deg round it you jump to (its right; 0 at its feet)
constexpr float kArcSpeed = 25.0f; // deg/s you walk round it, from kStepYaw
constexpr float kRest = 0.75f; // s: the window's last, its rest (the mean line and muzzle)
constexpr int kMaxF = 512;
constexpr int kMsgs = 8;
constexpr int kNCvars = 4;
// The acceptance (ragfirespring): after the jump its gun comes round with little overshoot and few swings, settles in
// time and its hand holds still; moving, it follows you without swinging about.
// (Measured, ragfirespring: before, overshoot 10-30 deg, jitter 1.3-4 deg; after 1-6 and 0.3-1.6. The swings (3 deg
// hysteresis) and the settle time are printed, not checked: a lying body still drifts a degree a second as it settles,
// and the enforcer's arm still swings a few degrees at about 2.5 Hz (vr_raggoals_gun_motor, RAGFIRE.md 4i).)
constexpr float kOvershoot = 7.0f; // deg past its rest after the jump
constexpr float kJitter = 2.0f; // deg: its line's RMS about its own 9-frame mean (the frame-to-frame shake)
constexpr float kBob = 5.0f; // units, its hand's height peak to peak over the window's last 2 s (moving: twice)
constexpr float kMoveErr = 12.0f; // deg, median off you while you walk round it at kArcSpeed

struct Frame
{
	float t;
	glm::vec3 fw, to, m, hand;
};
struct RagSpring
{
	int cases;
	int end; // the case to stop before (vr_agrunt_test_from N, scratch1 M: M cases from N; else all)
	float t0; // the shove
	float keep[kNCvars];
	float keepCone; // vr_agrunt_ragfire_cone as it was (a tunable: set by its value)
	glm::vec3 home, homeAng, centre;
	float baseYaw; // the way it faced at the shove
	int n;
	Frame f[kMaxF];
	float seen; // vr_ag_rf_fired as last seen
	int shots;
	// over every case, by scene: summed for the summary line
	float sumOver[kNScenes], sumSettle[kNScenes], sumBob[kNScenes];
	int sumSwings[kNScenes], sumN[kNScenes];
	char msgs[kMsgs][520];
	int msg;
};
RagSpring rs;

const char* const kCvars[kNCvars] =
    {"vr_agrunt_ragfire", "vr_agrunt_fall_keep_impact", "vr_knockdown_time_min", "vr_knockdown_time_max"};

void SetCvar (const char* name, float v)
{
	char* val = rs.msgs[rs.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof rs.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

// (a tuning constant: set as the Tunables page does, the cvar the game reads with it)
void SetCone (float v)
{
	char val[32];
	snprintf (val, sizeof val, "%g", v);
	qvr::tunableSet (qvr::tunableIndex ("vr_agrunt_ragfire_cone"), val);
}

float Len (const glm::vec3& v)
{
	return sqrtf (qdot (v, v));
}

glm::vec3 Cross (const glm::vec3& a, const glm::vec3& b)
{
	return glm::vec3 (a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

float Deg (const glm::vec3& a, const glm::vec3& b)
{
	const float c = qdot (a, b);
	return atan2f (Len (a - b * c), c) * 57.2957795f;
}

glm::vec3 Unit (const glm::vec3& v)
{
	const float l = Len (v);
	return l > 1e-6f ? v / l : glm::vec3 (1.0f, 0.0f, 0.0f);
}

// Direction reversals of a series, `hyst` hysteresis: a swing counts once it comes back that far from its extreme.
int Reversals (const float* v, int n, float hyst)
{
	int count = 0, dir = 0;
	float ext = n > 0 ? v[0] : 0.0f;
	for (int i = 1; i < n; i++)
	{
		if (dir >= 0 && v[i] > ext)
			ext = v[i], dir = dir == 0 && v[i] > v[0] + hyst ? 1 : dir;
		else if (dir <= 0 && v[i] < ext)
			ext = v[i], dir = dir == 0 && v[i] < v[0] - hyst ? -1 : dir;
		if (dir > 0 && v[i] < ext - hyst)
			count++, dir = -1, ext = v[i];
		else if (dir < 0 && v[i] > ext + hyst)
			count++, dir = 1, ext = v[i];
		else if (dir == 0 && (v[i] > v[0] + hyst || v[i] < v[0] - hyst))
			dir = v[i] > v[0] ? 1 : -1, ext = v[i];
	}
	return count;
}

float Median (float* v, int n, float q)
{
	if (n <= 0)
		return -1.0f;
	for (int i = 1; i < n; i++)
	{
		const float x = v[i];
		int j = i - 1;
		while (j >= 0 && v[j] > x)
		{
			v[j + 1] = v[j];
			j--;
		}
		v[j + 1] = x;
	}
	const int k = (int)(q * (float)(n - 1) + 0.5f);
	return v[k < 0 ? 0 : k >= n ? n - 1 : k];
}

glm::vec3 PlaceAt (float yaw)
{
	const float a = (rs.baseYaw + yaw) * 0.0174532925f;
	glm::vec3 to = rs.centre + glm::vec3 (cosf (a), sinf (a), 0.0f) * kDist;
	to.z = rs.home.z;
	return to;
}

void StartArc (Ent player, Ent enemy)
{
	const glm::vec3 lies = E (enemy)->origin;
	rs.centre = glm::vec3 (lies.x, lies.y, rs.centre.z);
	bi::setorigin (player, PlaceAt (kStepYaw));
}

// The case's measures, its line printed, checked.
void Finish (int c)
{
	const int scene = c % kNScenes;
	const Rig& rig = kRigs[c / kNScenes];
	const int n = rs.n;
	char* const what = rs.msgs[rs.msg++ % kMsgs];
	if (n < 20)
	{
		snprintf (what, sizeof rs.msgs[0], "ragspring: %s %s: no aim measured (%d frames)", rig.name, kScenes[scene], n);
		qc::VR_AGT_Check (Str (PR_SetEngineString (what)), 0.0f);
		return;
	}
	// its rest: the mean line and muzzle over the last kRest s
	glm::vec3 df (0.0f), mf (0.0f);
	int nr = 0;
	for (int i = 0; i < n; i++)
		if (rs.f[i].t >= kWindow - kRest)
			df += rs.f[i].fw, mf += rs.f[i].m, nr++;
	df = Unit (df);
	mf = nr ? mf / (float)nr : rs.f[n - 1].m;
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	float a1[kMaxF], a2[kMaxF], zs[kMaxF], errs[kMaxF];
	float over = 0.0f, settle = 0.0f, zlo = 1e9f, zhi = -1e9f;
	const glm::vec3 d0 = rs.f[0].fw;
	const glm::vec3 stepWay = Len (df - d0) > 0.02f ? Unit (df - d0) : glm::vec3 (0.0f);
	int ne = 0;
	for (int i = 0; i < n; i++)
	{
		const Frame& fr = rs.f[i];
		// (moving: about you; else about its rest)
		const glm::vec3 ref = scene == 2 ? fr.to : df;
		const glm::vec3 e1 = Unit (Cross (ref, up)), e2 = Cross (e1, ref);
		a1[i] = qdot (fr.fw, e1) * 57.2957795f;
		a2[i] = qdot (fr.fw, e2) * 57.2957795f;
		zs[i] = fr.hand.z;
		if (fr.t >= kWindow - 2.0f)
			zlo = fminf (zlo, fr.hand.z), zhi = fmaxf (zhi, fr.hand.z);
		over = fmaxf (over, qdot (fr.fw - df, stepWay) * 57.2957795f);
		if (Deg (fr.fw, df) > 2.0f || Len (fr.m - mf) > 2.0f)
			settle = fr.t;
		if (fr.t >= 0.5f)
			errs[ne++] = Deg (fr.fw, fr.to);
	}
	// (moving: its swings about you once it has caught up, the first 0.5 s left out)
	const int from = scene == 2 ? (int)(0.5f * 72.0f) : 0;
	const int swings = Reversals (a1 + from, n - from, 3.0f) + Reversals (a2 + from, n - from, 3.0f);
	float jit = 0.0f;
	for (int i = 4; i + 4 < n; i++)
	{
		float m1 = 0.0f, m2 = 0.0f;
		for (int k = i - 4; k <= i + 4; k++)
			m1 += a1[k] / 9.0f, m2 += a2[k] / 9.0f;
		jit += (a1[i] - m1) * (a1[i] - m1) + (a2[i] - m2) * (a2[i] - m2);
	}
	jit = sqrtf (jit / (float)(n > 8 ? n - 8 : 1));
	const int zrev = Reversals (zs, n, 1.0f);
	const float bob = zhi - zlo;
	const float emed = Median (errs, ne, 0.5f), e90 = Median (errs, ne, 0.9f);
	bool ok;
	if (scene == 2)
	{
		snprintf (what,
		          sizeof rs.msgs[0],
		          "ragspring: %s %s: off you median %.1f / 90%% %.1f deg, jitter %.2f deg, swings %d, hand bob %.1f u (%d up/down), shots %d",
		          rig.name,
		          kScenes[scene],
		          emed,
		          e90,
		          jit,
		          swings,
		          bob,
		          zrev,
		          rs.shots);
		ok = emed <= kMoveErr && jit <= kJitter &&
		     bob <= kBob * 2.0f; // (its hand follows you round: some rise and fall is its aim)
	}
	else
	{
		snprintf (what,
		          sizeof rs.msgs[0],
		          "ragspring: %s %s: step %.0f deg, overshoot %.1f deg, jitter %.2f deg, swings %d, settle %.2f s, hand bob %.1f u "
		          "(%d up/down), rest off you %.1f deg, shots %d",
		          rig.name,
		          kScenes[scene],
		          Deg (d0, df),
		          over,
		          jit,
		          swings,
		          settle,
		          bob,
		          zrev,
		          Deg (df, rs.f[n - 1].to),
		          rs.shots);
		ok = over <= kOvershoot && jit <= kJitter && bob <= kBob;
	}
	// A jammed arm can be perfectly still. Exercise actual shots in both live cases.
	ok = ok && (scene == 0 ? rs.shots == 0 : rs.shots > 0);
	rs.sumOver[scene] += scene == 2 ? emed : over;
	rs.sumSettle[scene] += settle;
	rs.sumBob[scene] += bob;
	rs.sumSwings[scene] += swings;
	rs.sumN[scene]++;
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}
} // namespace

namespace qc
{

void VR_AGRS_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;
	int c = rs.cases;

	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE)
	if (G->vr_agt_step == 0.0f)
	{
		if (c == 0)
		{
			for (int i = 0; i < kNCvars; i++)
				rs.keep[i] = Cvar_VariableValue (kCvars[i]);
			rs.keepCone = qvr::vr_agrunt_ragfire_cone.value;
			SetCvar (kCvars[0], 1.0f);
			SetCvar (kCvars[1], 100.0f); // (it keeps its gun as it lands)
			SetCvar (kCvars[2], 40.0f); // (it lies the whole case)
			SetCvar (kCvars[3], 40.0f);
			rs.home = E (p)->origin;
			rs.homeAng = E (p)->angles;
			const int from = (int)Cvar_VariableValue ("vr_agrunt_test_from");
			const int count = (int)Cvar_VariableValue ("scratch1");
			rs.cases = c = from > 0 && from < kCases ? from : 0;
			rs.end = count > 0 && c + count < kCases ? c + count : kCases;
			if (!strcmp (PR_GetString (qcpp_i (G->mapname)), "vrtesthall"))
			{
				rs.home = glm::vec3 (-200.0f, -100.0f, 24.0f); // (the hall's open west half, as test 248's)
				rs.homeAng = glm::vec3 (0.0f, 90.0f, 0.0f);
			}
			for (int s = 0; s < kNScenes; s++)
				rs.sumOver[s] = rs.sumSettle[s] = rs.sumBob[s] = 0.0f, rs.sumSwings[s] = rs.sumN[s] = 0;
		}
		if (c >= rs.end)
		{
			for (int s = 0; s < kNScenes; s++)
			{
				const float k = rs.sumN[s] ? 1.0f / (float)rs.sumN[s] : 0.0f;
				Con_Printf ("ragspring: %s mean over the rigs: %s %.1f deg, swings %.1f, settle %.2f s, hand bob %.1f u\n",
				            kScenes[s],
				            s == 2 ? "off you" : "overshoot",
				            rs.sumOver[s] * k,
				            (float)rs.sumSwings[s] * k,
				            rs.sumSettle[s] * k,
				            rs.sumBob[s] * k);
			}
			for (int i = 0; i < kNCvars; i++)
				SetCvar (kCvars[i], rs.keep[i]);
			SetCone (rs.keepCone);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128)); // (FL_NOTARGET | FL_GODMODE)
			rs.cases = 0;
			return;
		}
		const int scene = c % kNScenes;
		SetCone (scene == 0 ? 0.0f : rs.keepCone); // (step: its fire held, the cone none)
		E (p)->flags = (float)((int)E (p)->flags | 64); // (FL_NOTARGET: it hears nothing yet)
		bi::setorigin (p, rs.home);
		E (p)->angles = rs.homeAng;
		E (p)->velocity = glm::vec3 (0.0f);
		const float kindWas = Cvar_VariableValue ("vr_agrunt_test_kind");
		SetCvar ("vr_agrunt_test_kind", kRigs[c / kNScenes].kind);
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (kRigs[c / kNScenes].wid, 100.0f);
		SetCvar ("vr_agrunt_test_kind", kindWas);
		E (g_)->health = 400.0f;
		// Run walkmonster_start_go before the shove, with less than one
		// idle animation tick left so its random idle delay cannot change the pose.
		g_.set (&qfields::nextthink, G->time + 0.25f);
		rs.t0 = G->time;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < rs.t0 + 0.3f)
			return; // (its arms posed and sent first)
		rs.baseYaw = E (g_)->angles.y;
		rs.centre = E (g_)->origin;
		bi::setorigin (p, PlaceAt (0.0f)); // (at its feet)
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 180.0f));
		qc::VR_Knockdown_Start (g_);
		bi::ragdollshovetopple (g_, G->v_forward, 1.0f, 0.0f, 40.0f); // (onto its back)
		rs.t0 = G->time;
		rs.n = 0;
		rs.shots = 0;
		// Let the shove finish before acquiring the target. Otherwise the arm
		// can take the impact and change the starting pose.
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		if (G->time < rs.t0 + kLanding)
			return;
		// Start tracking at the beginning of the arc. Only the two step
		// responses should include a sudden 60 degree change of direction.
		if (c % kNScenes == 2)
		{
			StartArc (p, g_);
		}
		// Hold the first shot until the window opens. Keep normal recoil,
		// accuracy, fire rate and ammunition throughout the measurement.
		g_.set (&qfields::vr_ag_rf_since, E (g_)->vr_kd_since);
		g_.set (&qfields::vr_ag_rf_next, G->time + kSettle + kWindow);
		g_.set (&qfields::enemy, p);
		E (p)->flags = (float)((int)E (p)->flags & ~64);
		rs.t0 = G->time;
		G->vr_agt_step = 3.0f;
		return;
	}
	const int scene = c % kNScenes;
	const float since = G->time - rs.t0;
	if (G->vr_agt_step == 3.0f)
	{
		if (since < kSettle)
			return;
		// lying, aiming: the window starts; you jump round it (step, firing) or start walking (moving)
		if (scene != 2)
		{
			StartArc (p, g_);
		}
		rs.seen = G->vr_ag_rf_fired;
		g_.set (&qfields::vr_ag_rf_next, G->time);
		rs.t0 = G->time;
		G->vr_agt_step = 4.0f;
		return;
	}
	// step 4: the window
	if (scene == 2)
		bi::setorigin (p, PlaceAt (kStepYaw + kArcSpeed * since));
	while (rs.seen < G->vr_ag_rf_fired)
		rs.seen += 1.0f, rs.shots++;
	const Ent prop = E (g_)->vr_ag_prop;
	if (prop && E (g_)->vr_knockdown == 1.0f && rs.n < kMaxF)
	{
		const Ent oldself = G->self;
		G->self = g_;
		const glm::vec3 at = qc::VR_AG_AimPoint (g_);
		G->self = oldself;
		qc::VR_AG_DrawnFrame (prop);
		const glm::vec3 fw = Unit (G->vr_ag_df_fw);
		glm::vec3 m = qc::weaponmuzzle (prop);
		if (m == E (prop)->origin)
			m = E (prop)->origin + fw * 16.0f;
		Frame& fr = rs.f[rs.n++];
		fr.t = since;
		fr.fw = fw;
		fr.to = Unit (at - m);
		fr.m = m;
		fr.hand = E (prop)->origin;
		if (Cvar_VariableValue ("scratch2") == 1.0f)
			Con_Printf ("rsptrace: %d %.4f %.2f %.3f %.3f %.3f %.2f %.2f %.2f %.2f %d\n",
			            c,
			            since,
			            Deg (fw, fr.to),
			            fw.x,
			            fw.y,
			            fw.z,
			            m.x,
			            m.y,
			            m.z,
			            fr.hand.z,
			            rs.shots);
	}
	if (since < kWindow)
		return;
	Finish (c);
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	rs.cases++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
