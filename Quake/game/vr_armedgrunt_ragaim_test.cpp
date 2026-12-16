// vr_armedgrunt_ragaim_test.cpp -- ragfire2's test (vr_agrunt_test 248), hand-written C++: an armed grunt knocked onto
// its back with each kind of gun (the shotgun, super shotgun, nailgun, super nailgun, launchers, Thunderbolt, laser
// cannon, the grunt's and enforcer's guns, nail pistol, flare gun, revolver; AD's soldiers' guns when AD's data is
// there), you in clear sight at a few angles and distances (at its feet, its side, a diagonal far off, behind its head):
// how soon it fires from the floor, how many shots in 5 s lying, and how far its shots go off the way to you
// (docs/vr-port/RAGFIRE.md, "4e").
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_ragaim_test.h"
#include "game_fields.h"
#include "console.h"
#include "cvar.h"
#include "../vr/vr_box3d.hpp"

#ifdef QVR_TESTS

	#include <math.h>
	#include <stdio.h>
	#include <string.h>

namespace
{
namespace fld
{
constexpr int flags = 76;
constexpr int health = 48;
constexpr int enemy = 75;
} // namespace fld
namespace bi = game::bi;
using game::Str;

struct Gun
{
	float wid;
	const char* name;
	float kind = 0.0f; // its body (vr_agrunt_test_kind: 0 the grunt, 1 the enforcer)
};
// clang-format off
// (ragfire3: Quoth's variants (archive/ROUND25.md "humrepl": Quoth's maps play by AD's rules) are AD's guns on their
// armed rows: the army rocket a grunt with AD's rocket launcher (above), the defender, the eliminator and the pyro an
// enforcer with the defender's shotgun, the centurion's plasma gun and the pyro's flamethrower.)
constexpr Gun kGuns[] = {
	{31.0f, "revolver"}, {4.0f, "shotgun"}, {5.0f, "super shotgun"}, {7.0f, "super nailgun"}, {11.0f, "thunderbolt"},
	{6.0f, "nailgun"}, {29.0f, "nail pistol"}, {15.0f, "grunt's rifle"}, {16.0f, "enforcer's rifle"},
	{8.0f, "grenade launcher"}, {10.0f, "rocket launcher"}, {9.0f, "proximity gun"}, {12.0f, "laser cannon"},
	{30.0f, "flare gun"},
	{20.0f, "AD rocket"}, {21.0f, "AD grenade"}, {22.0f, "AD plasma"}, {23.0f, "AD defender"}, {25.0f, "AD centurion"},
	{26.0f, "AD pyro"}, {27.0f, "AD fumigator"}, {28.0f, "AD crossbow"},
	{23.0f, "Quoth defender", 1.0f}, {25.0f, "Quoth eliminator", 1.0f}, {26.0f, "Quoth pyro", 1.0f},
};
struct Place
{
	float yaw; // deg from the way it faced (it falls backwards: 0 at its feet, 180 behind its head; +90 its left)
	float dist; // units from it
	const char* name;
};
constexpr Place kPlaces[] = {
	{0.0f, 200.0f, "feet 200"}, {-90.0f, 160.0f, "right 160"}, {90.0f, 160.0f, "left 160"},
	{-40.0f, 320.0f, "diagonal 320"}, {150.0f, 180.0f, "behind head 180"},
};
// clang-format on
constexpr int kNGuns = sizeof kGuns / sizeof kGuns[0];
constexpr int kNPlaces = sizeof kPlaces / sizeof kPlaces[0];
constexpr int kCases = kNGuns * kNPlaces;
constexpr int kMaxShots = 64;
constexpr int kMaxAll = 2048;
constexpr int kMsgs = 8;
constexpr int kNCvars = 4;
constexpr float kLand = 1.0f; // s after the shove: landed (the 5 s window's start)
constexpr float kWatch = kLand + 5.0f; // s: each case's end
// The acceptance (RAGFIRE.md 4e), each gun over its places (a fall is chaotic: a place or two may go wrong): it fires
// from the floor at kPlacesMin of them at least, its first shot's median within kFirst of the shove (its fall
// included), at least kNeed shots in 5 s lying on average, its shots' median off the way to you at most kErr (deg); a
// launcher at one place at least, its shots as close (its blast check holds a shot that would burst near it, as a
// lying one's grenades and rockets mostly would); over every gun the shots' median at most kErrAll, 90th % kErrAll90.
constexpr int kPlacesMin = 3;
constexpr float kFirst = 2.0f;
constexpr float kNeed = 1.0f;
constexpr float kErr = 10.0f;
constexpr float kErrAll = 6.0f;
constexpr float kErrAll90 = 20.0f;
constexpr float kAim = 15.0f; // deg: each gun's drawn line off you lying, its frames' median over the places it fired from (ragfire4: checked; ragfire3 only reported it, RAGFIRE.md 4f/4g)
constexpr float kAimAll = 12.0f; // deg: ... over every gun, the frames' median at most this (before ragfire3: 23)
constexpr float kAimAll90 = 30.0f; // deg: ... and their 90th % (before ragfire3: 87; ragfire3 75; ragfire4 measured 14)

struct RagAim
{
	int sample, probes, deep, buried;
	float peak;
	bool started;
	int cases; // the case running
	float t0; // when this step began
	float seen; // vr_ag_rf_fired as last seen
	int n; // shots recorded this case
	float times[kMaxShots];
	float errs[kMaxShots];
	float gun[kMaxShots];
	int all; // shots over every case
	float allErr[kMaxAll];
	float allGun[kMaxAll];
	int na; // its gun's angle off you, a frame (aimed, lying, from kLand + 0.5 s)
	float ang[512];
	int allA;
	float allAng[kMaxAll * 4];
	int firstN; // the cases' first shots
	float firsts[kCases];
	int ran, skipped, quiet; // cases run, skipped (the gun not here), never firing
	float shots5; // shots in the 5 s windows, summed
	int offCone0, blocked0; // the holds at the shove
	int offCone, blocked; // ... summed
	int gPlaces, gFired, gFirstN, gErrN; // this gun's places run, fired at, ...
	float gShots5;
	float gFirst[kNPlaces];
	float gErr[kMaxShots * kNPlaces];
	int gAngN; // this gun's angle off you lying, its frames over its places
	float gAng[512 * kNPlaces];
	int end; // the case to stop before (scratch1 cases from the first, when set: a look at a few guns; else all)
	float keep[kNCvars]; // the cvars as they were
	glm::vec3 home, homeAng; // (ragfire4: where you stood at the start: each case from there, not from the last one's place)
	int shortN; // cases where a wall kept you nearer than asked
	char msgs[kMsgs][520];
	int msg;
};
RagAim ra;

const char* const kCvars[kNCvars] =
    {"vr_agrunt_ragfire", "vr_agrunt_fall_keep_impact", "vr_knockdown_time_min", "vr_knockdown_time_max"};

void SetCvar (const char* name, float v)
{
	char* val = ra.msgs[ra.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof ra.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

float Quantile (float* v, int n, float q)
{
	if (n <= 0)
		return -1.0f;
	for (int i = 1; i < n; i++) // (insertion sort: a few hundred at most)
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
	const float at = q * (float)(n - 1); // (between the two nearest: an even count's median their mean)
	const int k = at < 0.0f ? 0 : (int)at >= n - 1 ? n - 1 : (int)at;
	return k + 1 < n ? v[k] + (v[k + 1] - v[k]) * (at - (float)k) : v[k];
}

char* Msg ()
{
	return ra.msgs[ra.msg++ % kMsgs];
}

void Check (const char* what, bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}
} // namespace

namespace qc
{

void VR_AGRA_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const game::Ent p = G->vr_agt_player;
	game::Ent g_ = G->vr_agt_grunt;

	QSETF (p, fld::flags, 1, (float)((int)E (p)->flags | 128)); // (FL_GODMODE)
	if (G->vr_agt_step == 0.0f)
	{
		if (!ra.started)
		{
			ra.keep[0] = qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire);
			ra.keep[1] = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact);
			ra.keep[2] = qbi::cvar_hget (G->cvarh_vr_knockdown_time_min);
			ra.keep[3] = qbi::cvar_hget (G->cvarh_vr_knockdown_time_max);
			SetCvar (kCvars[0], 1.0f);
			SetCvar (kCvars[1], 100.0f); // (it keeps its gun as it lands)
			SetCvar (kCvars[2], 40.0f); // (it lies the whole case)
			SetCvar (kCvars[3], 40.0f);
			ra.cases = (int)qbi::cvar_hget (G->cvarh_vr_agrunt_test_from); // (a case to start at: a look at one)
			ra.cases = ra.cases < 0 || ra.cases >= kCases ? 0 : ra.cases;
			const int count = (int)Cvar_VariableValue ("scratch1");
			ra.end = count > 0 && ra.cases + count < kCases ? ra.cases + count : kCases;
			ra.home = E (p)->origin;
			ra.homeAng = E (p)->angles;
			// (ragfire4: in the test hall, the open west half (make_vrtesthall_map.py), facing north: the grunt lands
			// near (-200, 50) with room for every place, a launcher's twice as far included; from the hall's start or
			// the old run script's spot the right and diagonal places were 20 and 49 units off a wall, 50 cases of 125)
			if (!strcmp (PR_GetString (qcpp_i (G->mapname)), "vrtesthall"))
			{
				ra.home = glm::vec3 (-200.0f, -100.0f, 24.0f);
				ra.homeAng = glm::vec3 (0.0f, 90.0f, 0.0f);
			}
			ra.started = true;
		}
		while (ra.cases < ra.end && !qc::VR_AG_Usable (kGuns[ra.cases / kNPlaces].wid))
		{
			if (ra.cases % kNPlaces == 0)
				ra.skipped++;
			ra.cases++; // (AD's guns without AD's data)
		}
		if (ra.cases >= ra.end)
		{
			Con_Printf ("agtest: ragaim depth: %d samples, %d over 1 unit, %d over 3, peak %.2f\n",
			            ra.probes,
			            ra.deep,
			            ra.buried,
			            ra.peak);
			const int n = ra.all;
			const float med = Quantile (ra.allErr, n, 0.5f), p90 = Quantile (ra.allErr, n, 0.9f);
			const float gmed = Quantile (ra.allGun, n, 0.5f), g90 = Quantile (ra.allGun, n, 0.9f);
			const float fmed = Quantile (ra.firsts, ra.firstN, 0.5f), f90 = Quantile (ra.firsts, ra.firstN, 0.9f);
			const float amed = Quantile (ra.allAng, ra.allA, 0.5f), a90 = Quantile (ra.allAng, ra.allA, 0.9f);
			char* what = Msg ();
			snprintf (what,
			          sizeof ra.msgs[0],
			          "ragaim: %d cases (%d guns skipped), %d never fired; first shot median %.2f / 90%% %.2f s; %.2f shots per 5 s lying; "
			          "shots off you median %.1f / 90%% %.1f deg (their gun %.1f / %.1f; %d shots); gun aim %.0f / %.0f deg; held %d "
			          "off-cone, %d blocked; %d reloads lying; %d places short (a wall)",
			          ra.ran,
			          ra.skipped,
			          ra.quiet,
			          fmed,
			          f90,
			          ra.ran ? ra.shots5 / (float)ra.ran : 0.0f,
			          med,
			          p90,
			          gmed,
			          g90,
			          n,
			          amed,
			          a90,
			          ra.offCone,
			          ra.blocked,
			          qc::ragfireStats ().reloads,
			          ra.shortN);
			Check (what, n > 0 && med <= kErrAll && p90 <= kErrAll90 && amed <= kAimAll && a90 <= kAimAll90);
			for (int i = 0; i < kNCvars; i++)
				SetCvar (kCvars[i], ra.keep[i]);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128)); // (FL_NOTARGET | FL_GODMODE)
			ra = RagAim {};
			return;
		}
		QSETF (p, fld::flags, 2, (float)((int)E (p)->flags | 64)); // (FL_NOTARGET: it hears nothing yet)
		// (ragfire4: back to where you started, facing as you did: the grunt is put 100 ahead of you. From the last case's
		// place it drifted round the hall case by case, against its walls: at one place you stood on the grunt (a "left
		// 160" 25 units off, its gun 100 deg "off" you), and a case's result hung on every case before it.)
		bi::setorigin (p, ra.home);
		E (p)->angles = ra.homeAng;
		E (p)->velocity = glm::vec3 (0.0f);
		const float kindWas = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
		SetCvar ("vr_agrunt_test_kind", kGuns[ra.cases / kNPlaces].kind);
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (kGuns[ra.cases / kNPlaces].wid, 100.0f);
		SetCvar ("vr_agrunt_test_kind", kindWas);
		QSETF (g_, fld::health, 3, 400.0f);
		ra.t0 = G->time;
		ra.n = 0;
		ra.na = 0;
		G->vr_agt_step = 1.0f;
		return;
	}
	const Gun& gun = kGuns[ra.cases / kNPlaces];
	const Place& at = kPlaces[ra.cases % kNPlaces];
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < ra.t0 + 0.3f)
			return; // (its arms posed and sent first)
		// you, placed round it: at.yaw from the way it faces, at.dist off (short of a wall), on your own floor height
		const float yaw = (E (g_)->angles.y + at.yaw) * 0.0174532925f;
		const glm::vec3 way (cosf (yaw), sinf (yaw), 0.0f);
		glm::vec3 from = E (g_)->origin;
		from.z = E (p)->origin.z;
		// (a launcher: twice as far, 360 at least: nearer, its blast check rightly holds its fire, VR_AG_BlastSafe)
		const float dist = qc::VR_AG_Class (gun.wid) == 3.0f ? (at.dist * 2.0f > 360.0f ? at.dist * 2.0f : 360.0f) : at.dist;
		bi::traceline (from, from + way * dist, 1.0f, g_);
		glm::vec3 to = from + way * (dist * G->trace_fraction);
		if (G->trace_fraction < 1.0f)
			to = to - way * 32.0f;
		bi::setorigin (p, to);
		if (qbi::vlen (to - from) < 0.8f * dist)
		{
			ra.shortN++;
			Con_Printf ("agtest: ... %s at %s: a wall kept you %.0f off (asked %.0f)\n",
			            gun.name,
			            at.name,
			            qbi::vlen (to - from),
			            dist);
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 180.0f));
		qc::VR_Knockdown_Start (g_);
		bi::ragdollshovetopple (g_, G->v_forward, 1.0f, 0.0f, 40.0f); // (onto its back)
		QSETI (g_, fld::enemy, 4, p);
		QSETF (p, fld::flags, 5, (float)((int)E (p)->flags & ~64));
		ra.seen = G->vr_ag_rf_fired;
		ra.offCone0 = qc::ragfireStats ().offCone;
		ra.blocked0 = qc::ragfireStats ().blocked;
		ra.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	// step 2: its shots (one a frame at most: its interval)
	const float t = G->time - ra.t0;
	if (G->vr_ag_rf_fired > ra.seen && ra.n < kMaxShots)
	{
		ra.times[ra.n] = t;
		ra.errs[ra.n] = qc::ragfireStats ().shotErr;
		ra.gun[ra.n] = qc::ragfireStats ().shotGun;
		if (ra.all < kMaxAll)
		{
			ra.allErr[ra.all] = qc::ragfireStats ().shotErr;
			ra.allGun[ra.all++] = qc::ragfireStats ().shotGun;
		}
		ra.n++;
	}
	ra.seen = G->vr_ag_rf_fired;
	const bool down = E (g_)->vr_knockdown == 1.0f && bi::isragdoll (g_) != 0.0f && !E (g_)->vr_kd_rise && E (g_)->vr_ag_prop;
	if (down && t > kLand + 0.5f && G->vr_ag_rf_ang_at > G->time - 0.05f)
	{
		if (ra.sample++ % 12 == 0)
		{
			int guns;
			float drawn, drift;
			if (qvr::box3d::ragdollGunDepth (NUM_FOR_EDICT (g_.ed ()), guns, drawn, drift) >= 0.f && guns)
			{
				++ra.probes;
				ra.deep += drawn > 1.f;
				ra.buried += drawn > 3.f;
				ra.peak = drawn > ra.peak ? drawn : ra.peak;
			}
		}
		if (ra.na < (int)(sizeof ra.ang / sizeof ra.ang[0]))
			ra.ang[ra.na++] = G->vr_ag_rf_ang;
		if (ra.allA < (int)(sizeof ra.allAng / sizeof ra.allAng[0]))
			ra.allAng[ra.allA++] = G->vr_ag_rf_ang;
	}
	if (t < kWatch && down)
		return;

	// the verdict
	int in5 = 0;
	for (int i = 0; i < ra.n; i++)
		in5 += ra.times[i] >= kLand ? 1 : 0;
	const float first = ra.n ? ra.times[0] : -1.0f;
	const float med = Quantile (ra.errs, ra.n, 0.5f);
	const float gmed = Quantile (ra.gun, ra.n, 0.5f);
	const float amed = Quantile (ra.ang, ra.na, 0.5f), a90 = Quantile (ra.ang, ra.na, 0.9f);
	const int off = qc::ragfireStats ().offCone - ra.offCone0, blk = qc::ragfireStats ().blocked - ra.blocked0;
	ra.offCone += off;
	ra.blocked += blk;
	ra.ran++;
	ra.shots5 += (float)in5;
	if (ra.n)
		ra.firsts[ra.firstN++] = first;
	else
		ra.quiet++;
	// this gun's, over its places
	ra.gPlaces++;
	ra.gFired += ra.n ? 1 : 0;
	ra.gShots5 += (float)in5;
	if (ra.n)
		ra.gFirst[ra.gFirstN++] = first;
	for (int i = 0; i < ra.n && ra.gErrN < kMaxShots * kNPlaces; i++)
		ra.gErr[ra.gErrN++] = ra.errs[i];
	// (ragfire4: the gun's aim lying, checked at the places it fired from: where it never fires the places' count
	// above fails it)
	for (int i = 0; ra.n && i < ra.na && ra.gAngN < (int)(sizeof ra.gAng / sizeof ra.gAng[0]); i++)
		ra.gAng[ra.gAngN++] = ra.ang[i];
	// (two lines: the console wraps a long one, and a filter on "agtest" loses its tail)
	Con_Printf ("agtest: case ragaim %s, you at its %s: first shot %.2f s, %d shots in 5 s lying, off you median %.1f deg\n",
	            gun.name,
	            at.name,
	            first,
	            in5,
	            med);
	Con_Printf ("agtest: ... %s at %s: gun at shots %.1f, lying %.0f/%.0f deg, held %d off-cone %d blocked\n",
	            gun.name,
	            at.name,
	            gmed,
	            amed,
	            a90,
	            off,
	            blk);
	if (!down)
		Con_Printf ("agtest: ... it got up or lost its gun: %s\n",
		            !E (g_)->vr_ag_prop  ? "its gun gone"
		            : E (g_)->vr_kd_rise ? "rising"
		                                 : "not lying");
	if (const game::Ent pr = E (g_)->vr_ag_prop)
		Con_Printf ("agtest: ... its gun native %g, clip %g, reserve %g, held back %g\n",
		            E (pr)->vr_ag_native,
		            E (E (pr)->weaponinst)->wi_clip,
		            E (g_)->vr_ag_reserve,
		            E (g_)->vr_ag_held);
	if (ra.cases % kNPlaces == kNPlaces - 1)
	{
		const float fmed = Quantile (ra.gFirst, ra.gFirstN, 0.5f), emed = Quantile (ra.gErr, ra.gErrN, 0.5f);
		const float per5 = ra.gPlaces ? ra.gShots5 / (float)ra.gPlaces : 0.0f;
		const bool launcher = qc::VR_AG_Class (gun.wid) == 3.0f; // (VR_AG_CLASS_EXPLOSIVE)
		// (a grenade's arc from the floor mostly lands near it: its blast check holds those, at any place: none needed)
		const bool lobs = gun.wid == 8.0f || gun.wid == 9.0f ||
		                  gun.wid == 21.0f; // (WID_GRENADE_LAUNCHER, _PROXIMITY_GUN, WID_ADGRENADE)
		const int need = launcher ? (lobs ? 0 : 1) : (kPlacesMin < ra.gPlaces ? kPlacesMin : ra.gPlaces);
		// (ragfire3: its drawn gun, lying, aimed at you: the long two-handed guns pointed 30-50 deg up; a lobbing
		// launcher's gun is not checked: its arc is up)
		const float aimMed = Quantile (ra.gAng, ra.gAngN, 0.5f);
		const bool aimOk = lobs || (ra.gAngN > 0 ? aimMed <= kAim : need == 0); // (ragfire4: a check)
		char* what = Msg ();
		snprintf (what,
		          sizeof ra.msgs[0],
		          "ragaim %s: its gun lying off you where it fired median %.1f deg (at most %.0f%s); fired from the floor with you at %d of %d "
		          "places (at least %d), first shot median %.2f s (at most %.1f%s), %.1f shots per 5 s lying (at least "
		          "%.1f%s), its shots off you median %.1f deg (at most %.0f)",
		          gun.name,
		          aimMed,
		          kAim,
		          lobs    ? ", a lobbing launcher"
		          : aimOk ? ""
		                  : ", OVER",
		          ra.gFired,
		          ra.gPlaces,
		          need,
		          fmed,
		          kFirst,
		          launcher ? ", a launcher: not checked" : "",
		          per5,
		          kNeed,
		          launcher ? ", not checked" : "",
		          emed,
		          kErr);
		Check (what,
		       ra.gFired >= need && aimOk && (launcher || (ra.gFirstN > 0 && fmed <= kFirst && per5 >= kNeed)) &&
		           (lobs || (ra.gErrN == 0 ? need == 0 : emed <= kErr))); // (a lob's arc is not the line to you)
		ra.gPlaces = ra.gFired = ra.gFirstN = ra.gErrN = ra.gAngN = 0;
		ra.gShots5 = 0.0f;
	}
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	ra.cases++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
