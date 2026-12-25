// vr_ogrereach_test.cpp -- ogrereach's tests (vr_agrunt_test 290, 291), hand-written C++. Each ends on
// `agtest: test N over`.
//   290 meleemeet: every armed kind (0-6) with a chainsaw, a drill, a sword and its fists, coming at you standing still
//       from straight ahead and from a corner, and put down where the two boxes already stand against each other (at the
//       offset of his save: overlapping along one axis, 3.7 units apart along the other; and corner to corner): it
//       attacks, is never idle by you for long, and its strokes reach you.
//   291 standground: every armed kind (Stand Your Ground: vr_agrunt_stand_*) with a shotgun and a grenade launcher, you
//       standing still: the distance it settles at (an ogre clearly nearer than a grunt), without going to and fro, never
//       inside its launcher's blast; you put a little inside its least distance: it backs off. With a shotgun and an axe,
//       you just outside the distance it draws the axe at, then just inside; and you to and fro across it, then across the
//       one it takes the gun again at: one swap each. All but the third without its patience, which draws the axe from any
//       distance and charges you when its gun has been held too long (299).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr.h"
#include "gview/vr_ogrereach_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr_armedkinds.h"
#include "Zancle/Math/Sin.hpp"
#include "../vr/cvars/vr_cvars_agrunt.hpp"
#include "../vr/cvars/vr_cvars_enemy.hpp"
#include "../vr/tunables/vr_tunables_agrunt.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float kActShove = 4.0f; // VR_AGP_SHOVE
constexpr float kActCast = 5.0f; // VR_AGP_CAST

// How far apart the boxes of `a` and `b` stand, along the axis they are furthest apart on (0 or less: they meet).
float BoxGap (const Ent a, const Ent b)
{
	const glm::vec3 lo = (E (a)->origin + E (a)->mins) - (E (b)->origin + E (b)->maxs);
	const glm::vec3 hi = (E (b)->origin + E (b)->mins) - (E (a)->origin + E (a)->maxs);
	const float x = lo.x > hi.x ? lo.x : hi.x;
	const float y = lo.y > hi.y ? lo.y : hi.y;
	return x > y ? x : y;
}

float FlatDist (const Ent a, const Ent b)
{
	const glm::vec3 to = E (a)->origin - E (b)->origin;
	return qbi::sqrt (to.x * to.x + to.y * to.y);
}

// An armed humanoid of row `kind` holding `wid` (-1: its fists), at `at`, facing `you`, after you.
Ent SpawnAt (QG_VIEW* G, const Ent you, float kind, float wid, float flags, const glm::vec3& at)
{
	const Ent was = G->self;
	const Ent g = bi::spawn ();
	G->self = g;
	bi::setorigin (g, at);
	E (g)->angles = glm::vec3 (0.0f, bi::vectoyaw (E (you)->origin - at), 0.0f);
	E (g)->weapon = wid;
	E (g)->weaponflags = flags;
	qc::VR_AM_Spawn (kind);
	G->self = was;
	return g;
}

// ---- 290 meleemeet

constexpr const char* kWeaponNames[] = {"chainsaw", "drill", "sword", "fists"};
constexpr float kWids[] = {WID_CHAINSAW, WID_CHAINSAW, WID_SWORD, -1.0f};
constexpr float kFlags[] = {0.0f, 1.0f, 0.0f, 0.0f}; // (1: QVR_WPNFLAG_USE_SECONDARY_AMMO, the drill)
constexpr const char* kFromNames[] = {"straight on", "from a corner", "as in the save", "corner to corner"};
constexpr int kWeapons = 4;
constexpr int kFroms = 4;
constexpr int kMeetCases = (int)armed::rows * kWeapons * kFroms;
constexpr float kMeetTime = 14.0f; // s a case may take
constexpr float kMeetIdle = 2.0f; // s it may stand by you, its cooldown over, without an attack begun
constexpr int kMeetAttacks = 4; // attacks watched in a case

struct Meet
{
	int cs;
	glm::vec3 home; // where you stand
	float yaw; // the way ahead of you, squared to the world's axes
	float t0; // when the case began
	float idleFrom; // since when it could have attacked
	float idle; // the longest it could have and did not
	float actAt; // the attack watched (its .vr_ag_act_at; 0 none)
	float dmg0; // your damage as it began
	float d0; // the first attack's distance
	float gap0; // ... and the boxes' gap
	int attacks;
	int hits;
	float tip; // the nearest its weapon's tip came to your middle in an attack, seen from above
	int bad; // cases failed
	float settled[3]; // 291: a grunt's settled distance with each arm (the others' measure)
	float sum; // ... this case's distances, summed over its samples
	int n;
	float least; // ... and the least of them
	float d1; // ... its distance as you stepped in
	float d2; // ... and the furthest it backed off to
	int turns; // how often it began to back off with you standing still
	float back; // its .vr_ag_rback the frame before
	float patience; // vr_agrunt_patience as it was (291)
	char patienceSay[32]; // ... set, as text (the engine's string keeps the pointer)
	float shove; // vr_enemy_shove as it was
	float preparry; // ... vr_agrunt_preparry
	char say[400]; // (a check's words: the engine's string keeps the pointer)
};
Meet run;

void MeetSpawn (QG_VIEW* G, const Ent p, int kind, int weapon, int from)
{
	const float half = (kind == (int)armed::ogre ? 20.0f : 16.0f) + 16.0f;
	const float a = run.yaw * 0.0174532925f;
	const glm::vec3 fw (qbi::cos (a), qbi::sin (a), 0.0f);
	const glm::vec3 side (-fw.y, fw.x, 0.0f);
	const glm::vec3 off = from == 0   ? fw * 160.0f
	                      : from == 1 ? fw * 113.0f + side * 113.0f
	                      : from == 2 ? fw * (half + 3.7f) + side * (half - 4.9f)
	                                  : fw * (half + 3.5f) + side * (half + 3.5f);
	G->vr_agt_grunt = SpawnAt (G, p, (float)kind, kWids[weapon], kFlags[weapon], run.home + off);
	qc::VR_AGT_Hunt (G->vr_agt_grunt);
}

// ---- 291 standground

constexpr const char* kArmNames[] = {"shotgun", "grenade launcher", "shotgun and axe", "shotgun and axe, you to and fro"};
constexpr int kArms = 4;
constexpr int kStandCases = (int)armed::rows * kArms;
constexpr float kSettle = 5.0f; // s it is given to settle
constexpr float kHold = 7.0f; // s its distance is then watched
constexpr float kBackOff = 5.0f; // s to back off in
constexpr float kBeside = 5.0f; // you this far outside, then inside, the distance it draws its axe at
constexpr float kOutside = 4.0f; // s held outside it: the gun stays
constexpr float kSway = 15.0f; // you this far to and fro across the distance it draws its axe at, then its gun at
constexpr float kSwayTurn = 2.0f; // s there and back
constexpr float kSwayFor = 8.0f; // s across each of the two
constexpr float kInside = 6.0f; // s at most held inside it: a shot or a reload is ended first, then the axe

void StandVerdict (bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (run.say)), ok ? 1.0f : 0.0f);
	run.bad += ok ? 0 : 1;
}

// You at `d` from `g`, both on the line it came along: the hall is free behind it, and you are in no wall (one that has
// circled you may have a wall at its back, one that comes at you drives you into yours).
void StepTo (QG_VIEW* const G, const Ent p, const Ent g, float d)
{
	constexpr float ahead = 150.0f; // it, from where you began
	bi::makevectors (glm::vec3 (0.0f, run.yaw, 0.0f));
	const glm::vec3 fw = G->v_forward;
	glm::vec3 at = run.home + fw * ahead;
	at.z = E (g)->origin.z;
	bi::setorigin (g, at);
	bi::setorigin (p, run.home + fw * (ahead - d));
}
} // namespace

namespace qc
{

void VR_AGMeet_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	E (p)->health = 100.0f;
	E (p)->velocity = glm::vec3 (0.0f, 0.0f, 0.0f);
	const int from = run.cs % kFroms;
	const int weapon = (run.cs / kFroms) % kWeapons;
	const int kind = run.cs / (kFroms * kWeapons);
	if (G->vr_agt_step == 0.0f)
	{
		if (run.cs == 0)
		{
			run.home = E (p)->origin;
			run.yaw = 90.0f * qbi::rint (E (p)->angles.y / 90.0f);
			run.bad = 0;
			run.shove = qvr::vr_enemy_shove.value;
			Cvar_SetValueQuick (&qvr::vr_enemy_shove, 0.0f); // (its attacks alone, no guard held up between them)
			run.preparry = qvr::vr_agrunt_preparry.value;
			Cvar_SetValueQuick (&qvr::vr_agrunt_preparry, 0.0f);
		}
		if (run.cs >= kMeetCases)
		{
			snprintf (run.say, sizeof run.say, "meleemeet: %d of %d cases failed", run.bad, kMeetCases);
			qc::VR_AGT_Check (Str (PR_SetEngineString (run.say)), run.bad == 0 ? 1.0f : 0.0f);
			Cvar_SetValueQuick (&qvr::vr_enemy_shove, run.shove);
			Cvar_SetValueQuick (&qvr::vr_agrunt_preparry, run.preparry);
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			run.cs = 0;
			return;
		}
		qc::VR_AGT_ClearWeapons ();
		qc::VR_AGPT_EmptyHand (p);
		bi::setorigin (p, run.home);
		MeetSpawn (G, p, kind, weapon, from);
		run.t0 = run.idleFrom = G->time;
		run.idle = run.actAt = 0.0f;
		run.d0 = run.gap0 = -1.0f;
		run.tip = 999.0f;
		run.attacks = run.hits = 0;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (E (p)->origin.x != run.home.x || E (p)->origin.y != run.home.y)
		bi::setorigin (p, run.home); // (no blow or push moves you)
	const bool alive = !g.ed ()->free && E (g)->health > 0.0f;
	const float gap = alive ? BoxGap (g, p) : 999.0f;
	const float act = alive ? E (g)->vr_ag_act : 0.0f;
	const bool on = act != 0.0f && act != kActShove && act != kActCast;
	if (run.actAt != 0.0f && (!on || E (g)->vr_ag_act_at != run.actAt))
	{
		run.attacks++;
		run.hits += G->vr_ag_player_dmg > run.dmg0 ? 1 : 0;
		run.actAt = 0.0f;
	}
	if (on && run.actAt == 0.0f)
	{
		run.actAt = E (g)->vr_ag_act_at;
		run.dmg0 = G->vr_ag_player_dmg;
		if (run.d0 < 0.0f)
		{
			run.d0 = FlatDist (g, p);
			run.gap0 = gap;
		}
	}
	if (on)
	{
		const glm::vec3 tip = E (g)->muzzlepos - E (p)->origin;
		run.tip = qbi::min_ (run.tip, qbi::sqrt (tip.x * tip.x + tip.y * tip.y));
	}
	// (idle: by you, nothing begun, its cooldown over)
	if (act != 0.0f || gap > 28.0f || (alive && G->time < E (g)->attack_finished))
		run.idleFrom = G->time;
	run.idle = qbi::max_ (run.idle, G->time - run.idleFrom);
	if (alive && run.attacks < kMeetAttacks && G->time < run.t0 + kMeetTime)
		return;
	qc::VR_AM_Row ((float)kind);
	const bool ok = alive && run.attacks >= 2 && run.idle <= kMeetIdle && run.hits * 2 >= run.attacks;
	snprintf (run.say,
	          sizeof run.say,
	          "meleemeet: %d %s, %s, %s: first attack at %.1f (boxes %.1f apart), %d attacks, %d hit, its tip %.1f from your middle; idle %.1f s; now %.1f "
	          "(%.1f)",
	          kind,
	          G->vr_am_name.c_str (),
	          kWeaponNames[weapon],
	          kFromNames[from],
	          run.d0,
	          run.gap0,
	          run.attacks,
	          run.hits,
	          run.tip,
	          run.idle,
	          alive ? FlatDist (g, p) : -1.0f,
	          gap);
	qc::VR_AGT_Check (Str (PR_SetEngineString (run.say)), ok ? 1.0f : 0.0f);
	run.bad += ok ? 0 : 1;
	if (!g.ed ()->free)
		qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	run.cs++;
	G->vr_agt_step = 0.0f;
}

void VR_AGStand_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	E (p)->health = 100.0f;
	E (p)->velocity = glm::vec3 (0.0f, 0.0f, 0.0f);
	const int arm = run.cs % kArms;
	const int kind = run.cs / kArms;
	if (G->vr_agt_step == 0.0f)
	{
		if (run.cs == 0)
		{
			run.home = E (p)->origin;
			run.yaw = E (p)->angles.y;
			run.bad = 0;
			run.patience = qvr::vr_agrunt_patience.value;
		}
		snprintf (run.patienceSay, sizeof run.patienceSay, "%g", run.cs < kStandCases && arm != 2 ? 0.0f : run.patience);
		bi::tune_set (Str (PR_SetEngineString ("vr_agrunt_patience")), Str (PR_SetEngineString (run.patienceSay)));
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		if (run.cs >= kStandCases)
		{
			snprintf (run.say, sizeof run.say, "standground: %d of %d cases failed", run.bad, kStandCases);
			qc::VR_AGT_Check (Str (PR_SetEngineString (run.say)), run.bad == 0 ? 1.0f : 0.0f);
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			run.cs = 0;
			return;
		}
		qc::VR_AGPT_EmptyHand (p);
		bi::setorigin (p, run.home);
		bi::makevectors (glm::vec3 (0.0f, run.yaw, 0.0f));
		const glm::vec3 at = run.home + G->v_forward * (arm >= 2 ? 220.0f : 340.0f);
		const Ent was = G->self;
		const Ent m = bi::spawn ();
		G->self = m;
		bi::setorigin (m, at);
		E (m)->angles = glm::vec3 (0.0f, bi::vectoyaw (run.home - at), 0.0f);
		E (m)->weapon = arm == 1 ? WID_GRENADE_LAUNCHER : WID_SHOTGUN;
		if (arm >= 2)
		{
			E (m)->weapon2 = WID_AXE;
			E (m)->vr_ag_gunaxe = 1.0f;
		}
		qc::VR_AM_Spawn ((float)kind);
		G->self = was;
		G->vr_agt_grunt = m;
		qc::VR_AGT_Hunt (m);
		run.t0 = G->time;
		run.sum = run.back = 0.0f;
		run.n = run.turns = 0;
		run.least = 999.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	const bool alive = !g.ed ()->free && E (g)->health > 0.0f;
	const float d = alive ? FlatDist (g, p) : -1.0f;
	qc::VR_AM_Row ((float)kind);
	const char* const name = G->vr_am_name.c_str ();
	bool done = !alive;
	if (alive && arm == 2)
	{
		// you held just outside the distance, then just inside it
		const float want = G->VR_AGR_AXE_NEAR_ * qc::VR_AM_Rush ((float)kind);
		const float at = G->time - run.t0;
		const bool drawn = qc::VR_AG_Class (E (g)->vr_ag_wid) == armed::classMelee;
		if (drawn || at > kOutside + kInside)
		{
			snprintf (run.say,
			          sizeof run.say,
			          "standground: %d %s, %s: you at %.1f then %.1f from it: %s after %.1f s (inside from %.1f s)",
			          kind,
			          name,
			          kArmNames[arm],
			          want + kBeside,
			          want - kBeside,
			          drawn ? "its axe drawn" : "no axe",
			          at,
			          kOutside);
			StandVerdict (drawn && at > kOutside);
			done = true;
		}
		else
			StepTo (G, p, g, at > kOutside ? want - kBeside : want + kBeside);
	}
	else if (alive && arm == 3)
	{
		// (its axe once across the nearer distance, its gun once across the further: never to and fro with you)
		const float rush = qc::VR_AM_Rush ((float)kind);
		const float at = G->time - run.t0;
		const bool far = at > kSwayFor;
		if (at > 2.0f * kSwayFor)
		{
			const float swaps = E (g)->vr_agr_switches;
			snprintf (run.say,
			          sizeof run.say,
			          "standground: %d %s, %s: %g units about %.0f, then %.0f: %g swaps across the first, %g across the second",
			          kind,
			          name,
			          kArmNames[arm],
			          kSway,
			          G->VR_AGR_AXE_NEAR_ * rush,
			          G->MIN_CHARMER_DISTANCE_ * rush,
			          run.sum,
			          swaps - run.sum);
			StandVerdict (run.sum == 1.0f && swaps - run.sum == 1.0f);
			done = true;
		}
		else
		{
			run.sum = far ? run.sum : E (g)->vr_agr_switches;
			const float turn = za::sin (at * 6.2831853f / kSwayTurn);
			StepTo (G, p, g, (far ? G->MIN_CHARMER_DISTANCE_ : G->VR_AGR_AXE_NEAR_) * rush + kSway * turn);
		}
	}
	else if (alive && G->vr_agt_step == 1.0f)
	{
		if (G->time > run.t0 + kSettle)
		{
			run.sum += d;
			run.n++;
			run.least = qbi::min_ (run.least, d);
			run.turns += E (g)->vr_ag_rback != 0.0f && run.back == 0.0f ? 1 : 0;
		}
		run.back = E (g)->vr_ag_rback;
		if (G->time > run.t0 + kSettle + kHold)
		{
			// you step a little inside its least distance
			qc::VR_AG_Ranges (g, g);
			run.d1 = run.d2 = G->vr_ag_rmin - 8.0f;
			StepTo (G, p, g, run.d1);
			run.t0 = G->time;
			G->vr_agt_step = 2.0f;
		}
	}
	else if (alive)
	{
		run.d2 = qbi::max_ (run.d2, d);
		if (G->time > run.t0 + kBackOff)
		{
			const float mean = run.sum / qbi::max_ (1.0f, (float)run.n);
			if (kind == 0)
				run.settled[arm] = mean;
			const float stand = qc::VR_AM_Stand ((float)kind);
			const float share = mean / run.settled[arm];
			const float blast = qc::VR_AG_FireMin (g, E (g)->vr_ag_wid); // (ogrepress: a little of its own splash accepted)
			// (a launcher's distances are mostly its blast's: only no further off than a grunt's)
			const float most = blast > 0.0f || stand <= 1.0f ? 1.1f
			                   : stand >= 2.0f               ? 0.8f
			                   : stand >= 1.5f               ? 0.85f
			                                                 : 0.95f;
			snprintf (run.say,
			          sizeof run.say,
			          "standground: %d %s, %s: stands %.2fx its ground: keeps %.0f from you (%.2f of a grunt's, at most %.2f), "
			          "%.0f the nearest (its blast %.0f), backed off %d times by itself; you at %.0f: it backs off to %.0f",
			          kind,
			          name,
			          kArmNames[arm],
			          stand,
			          mean,
			          share,
			          most,
			          run.least,
			          blast,
			          run.turns,
			          run.d1,
			          run.d2);
			StandVerdict (share <= most && run.least >= blast && run.turns <= 2 && run.d2 >= run.d1 + 12.0f);
			done = true;
		}
	}
	if (!done)
		return;
	if (!alive)
	{
		snprintf (run.say, sizeof run.say, "standground: %d %s, %s: gone", kind, name, kArmNames[arm]);
		StandVerdict (false);
	}
	if (!g.ed ()->free)
		qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	run.cs++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
