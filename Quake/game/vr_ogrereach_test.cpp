// vr_ogrereach_test.cpp -- ogrereach's tests (vr_agrunt_test 290, 291), hand-written C++. Each ends on
// `agtest: test N over`.
//   290 meleemeet: every armed kind (0-6) with a chainsaw, a drill, a sword and its fists, coming at you standing still
//       from straight ahead and from a corner, and put down where the two boxes already stand against each other (at the
//       offset of his save: overlapping along one axis, 3.7 units apart along the other; and corner to corner): it
//       attacks, is never idle by you for long, and its strokes reach you.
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
#include "../vr/cvars/vr_cvars_agrunt.hpp"
#include "../vr/cvars/vr_cvars_enemy.hpp"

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

} // namespace qc

#endif
