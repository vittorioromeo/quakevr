// vr_ogrepress_test.cpp -- ogrepress's tests, hand-written C++. Each ends on `agtest: test N over`.
//   298 handonly (his words 2026-12-24: "any part of the arm below the elbow sort of counts as the hand. [...] the actual
//       hand only and the actual weapon only"): every armed kind with a shotgun and a chainsaw, held still: points from the
//       middle of the hand holding it along its drawn forearm to the elbow; how far past the wrist a punch, a body blow and
//       a shot there still count as on the hand, and (staggering, a ragdoll) a grab there as one on its weapon. Drawn runs
//       only (run.sh -Draw): the hand is the drawn body's.
//   299 pressure (his words 2026-12-24: "keep the distance stable between the player and the Ogre and you'll find a sweet
//       spot where nothing happens"): you keep your distance from it (follow it back, give way as it comes, 320 units/s),
//       40 to 300 units in steps of 20, every kind with every sort of weapon: how long it neither attacks nor comes at
//       you, its shots and strokes, its own blasts' damage to it. By itself the launchers' loadouts at every second
//       distance (three minutes); cvar scratch1: only the kind of this number less 1, all its loadouts and distances;
//       scratch2: only that loadout, less 1. scratch3 1: you stand still instead, and it must attack within 5 s.
//       scratch3 above 1: your speed, units/s (320 else); slower than it (50), it must attack too, not only come after you.
//       scratch4 1: in the map that runs, not its empty room.
//   300 parrygrip (his words 2026-12-24: "It just takes one or two parries"): how many of its blows you parry before a grunt
//       and an armed ogre lose their weapon, well timed, on time and off time.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "decls/vr_melee.h"
#include "gview/vr_ogrepress_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../cmd.h"
#include "console.h"
#include "vr_armedkinds.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"
#include "../vr/vr_box3d.hpp"
#include "../vr/vr_held.hpp"
#include "../vr/vr_physics.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>
	#include <string.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kMsgs = 8;

// Checks' words (the engine's strings keep the pointer).
struct Words
{
	char text[kMsgs][400];
	int next;
};
Words words;

template <typename... Args>
void Check (bool ok, const char* format, Args... args)
{
	char* const text = words.text[words.next++ % kMsgs];
	snprintf (text, sizeof words.text[0], format, args...);
	qc::VR_AGT_Check (Str (PR_SetEngineString (text)), ok ? 1.0f : 0.0f);
}

// ---- 298 handonly

constexpr float kHandWids[] = {4.0f, armed::chainsaw}; // (WID_SHOTGUN)
constexpr const char* kHandWidNames[] = {"shotgun", "chainsaw"};
constexpr int kHandWidCount = 2;
constexpr int kHandCases = (int)armed::rows * kHandWidCount;
constexpr float kHandStep = 0.5f; // units between two points
constexpr float kFistOut = 2.5f; // units a fist's middle is off the forearm's middle line, away from the weapon
constexpr float kHandTimeout = 8.0f;

enum HandWay
{
	WayPunch = 0,
	WayBlow,
	WayShot,
	WayGrab,
	HandWays
};

struct HandOnly
{
	int cs;
	int bad;
	float t0;
	float still; // frames its drawn weapon has stood still
	glm::vec3 last;
	float reach[HandWays]; // units past the hand's middle the way still counts
	bool onHand[HandWays]; // it counts at the hand's middle (on it or on its weapon)
	float hand, elbow; // units the hand and the forearm reach
	float grabHand; // ... the hand, as it staggers
	float kindWas, freezeWas;
};
HandOnly ho;

// The arm holding `g`'s weapon as drawn: its hand's middle, the way to the elbow, how far each reaches; false: not drawn.
bool ArmLine (Ent g, Ent w, glm::vec3& at, glm::vec3& way, float& hand, float& elbow)
{
	const float side = E (w)->vr_ag_left != 0.0f ? 1.0f : 0.0f;
	const glm::vec3 none (0.0f);
	const glm::vec3 far = bi::disarmhull (g, 27.0f + side, none, none, 0.0f);
	if (far.z <= 0.0f)
		return false;
	at = bi::disarmhull (g, 21.0f + side, none, none, 0.0f);
	way = qbi::normalize (glm::vec3 (bi::disarmhull (g, 25.0f + side, none, none, 0.0f)) - at);
	hand = far.x;
	elbow = far.y;
	return true;
}

// The way out of the forearm at `x` (its line `way`), away from the weapon's line.
glm::vec3 OffWeapon (QG_VIEW* G, Ent w, const glm::vec3& x, const glm::vec3& way)
{
	qc::VR_AG_WeaponLine (w);
	const glm::vec3 wd = G->vr_ag_wb - G->vr_ag_wa;
	const float len2 = qdot (wd, wd);
	const float f = len2 > 0.01f ? qc::clamp (qdot (x - G->vr_ag_wa, wd) / len2, 0.0f, 1.0f) : 0.0f;
	glm::vec3 out = x - (G->vr_ag_wa + wd * f);
	out = out - way * qdot (out, way);
	if (qbi::vlen (out) < 0.5f)
		out = glm::vec3 (0.0f, 0.0f, 1.0f) - way * way.z;
	return qbi::normalize (out);
}

void MeasureStanding (QG_VIEW* G, Ent g, Ent w)
{
	glm::vec3 at, way;
	if (!ArmLine (g, w, at, way, ho.hand, ho.elbow))
		return;
	G->vr_ag_strike_g = g;
	G->vr_ag_strike_p = w;
	for (float s = 0.0f; s <= ho.elbow; s += kHandStep)
	{
		const glm::vec3 x = at + way * s;
		const glm::vec3 out = OffWeapon (G, w, x, way);
		const glm::vec3 fist = x + out * kFistOut;
		const bool struck = qc::VR_AG_StrikeGap (fist, fist, 5.0f, 0.0f) <= 0.0f;
		if (struck && G->vr_ag_strike_part == 2.0f)
			ho.reach[WayPunch] = s;
		const float side = E (w)->vr_ag_left != 0.0f ? 2.0f : 1.0f;
		if (qc::VR_AG_BlowGap (g, w, x) <= 0.0f && bi::disarmhull (w, 0.0f, x, x, 0.0f).x > 0.0f &&
		    bi::disarmhull (g, side, x, x, 0.0f).z > 0.0f)
			ho.reach[WayBlow] = s;
		const glm::vec3 across = qbi::normalize (qc::VR_Cross (way, out)) * 30.0f;
		G->vr_ags_mp = G->world;
		G->vr_ags_ms = 2.0f;
		qc::VR_AGS_MeetOne (g, w, x - across, x + across);
		if (G->vr_ags_mp == w && G->vr_ags_mpart == 2.0f)
			ho.reach[WayShot] = s;
		if (s == 0.0f)
		{
			ho.onHand[WayPunch] = struck;
			ho.onHand[WayBlow] = qc::VR_AG_BlowGap (g, w, x) <= 0.0f;
			ho.onHand[WayShot] = G->vr_ags_mp == w;
		}
	}
}

// its fist the main hand's, closed at each point along the arm of the staggering one
bool MeasureGrab (QG_VIEW* G, Ent p, Ent g, Ent w)
{
	glm::vec3 at, way;
	float hand = 0.0f, elbow = 0.0f;
	if (!ArmLine (g, w, at, way, hand, elbow))
		return false;
	const glm::vec3 was = E (p)->handpos;
	// (the middle of the fist put there, not the hand's point: that is its wrist's end)
	za::Vector<glm::vec4> fist4;
	qvr::held::fistInWorld (p.ed (), 1, glm::vec3 (0.0f), E (p)->handrot, fist4);
	glm::vec3 middle (0.0f);
	for (const glm::vec4& ball : fist4)
		middle += glm::vec3 (ball) / (float)fist4.size ();
	for (float s = 0.0f; s <= elbow; s += kHandStep)
	{
		const glm::vec3 x = at + way * s;
		const glm::vec3 fist = x + OffWeapon (G, w, x, way) * kFistOut;
		p.set (&qfields::handpos, fist - middle);
		const int part = qvr::box3d::ragdollBone (NUM_FOR_EDICT (g.ed ()), fist - middle, 6.0f);
		// (a fist closer to the weapon than to the arm is on the weapon)
		const float gun = bi::disarmhull (w, 0.0f, fist, fist, 0.0f).x;
		const bool taken = qvr::physics::armedWeaponOver (g.ed (), p.ed (), 1, part) != nullptr;
		if (gun > kFistOut + 1.0f && taken)
			ho.reach[WayGrab] = s;
		if (s == 0.0f)
			ho.onHand[WayGrab] = taken;
	}
	p.set (&qfields::handpos, was);
	ho.grabHand = hand;
	return true;
}

// ---- 299 pressure

struct Load
{
	const char* name;
	float wid, wid2, flags2;
};
constexpr Load kLoads[] = {
    {"grenade launcher", 8.0f, 0.0f, 0.0f},
    {"rocket launcher", 10.0f, 0.0f, 0.0f},
    {"shotgun", 4.0f, 0.0f, 0.0f},
    {"nailgun", 6.0f, 0.0f, 0.0f},
    {"grenade launcher and blade", 8.0f, 2.0f, 0.0f}, // (the ogre's a saw, in its right hand: PressSpawn)
    {"rocket launcher and blade", 10.0f, 2.0f, 0.0f},
    {"nailgun and blade", 6.0f, 2.0f, 0.0f},
    {"saw", armed::chainsaw, 0.0f, 0.0f},
    {"fists", -1.0f, 0.0f, 0.0f},
};
constexpr int kLoadCount = 9;
constexpr int kDistances = 14;
constexpr float kPressFor = 10.0f; // s watched
constexpr float kPressAfter = 2.0f; // s an attack begun counts as doing something for
constexpr float kPressIdle = 3.0f; // s it may do nothing for, at the longest
constexpr float kPressStand = 5.5f; // s ... you standing still
constexpr float kPressSpeed = 320.0f; // units/s, yours
constexpr float kPressSample = 0.25f;
const glm::vec3 kWideLo (-32.0f, -32.0f, -24.0f), kWideHi (32.0f, 32.0f, 64.0f);
constexpr float kRoom = 1000.0f; // the free way looked for to every side of you, at most
constexpr float kPressComing = 8.0f; // units nearer in a sample: it comes at you

struct Press
{
	int kind, load, step;
	int kinds, loads; // the last ones + 1
	bool stand; // you stand still
	float speed; // yours, units/s
	int chased; // distances at which it only came after you: you outran it
	float first; // when its first attack began
	bool quick; // the launchers only, every second distance
	int rows;
	float longest; // the longest doing nothing of all
	int bad, off, again;
	glm::vec3 home;
	float yaw;
	float t0;
	float attackAt, doneAt; // its last attack's beginning; when it last did something
	float gap, still, idle; // the longest without an attack, without doing anything; seconds of nothing in all
	float sampleAt, traceAt;
	glm::vec3 samplePos;
	bool coming;
	float came; // seconds coming at you
	float shots0, shots;
	int volleys, strokes;
	float actAt, shotAt;
	float hurt, worst; // its own blasts': in all, the worst
	float hp;
	bool dead;
	float dist, n;
	float last;
	float nearShot; // the nearest it fired from
	bool loading; // its map asked for
};
Press pr;

// Its map, an empty room 1,280 units wide (vrtesthall's steps and pillars stood in their way and in yours): loaded when
// another runs. True once you are there, its dummy put away.
bool PressMap (QG_VIEW* G)
{
	constexpr const char* map = "vrmelee-recording";
	if (Cvar_VariableValue ("scratch4") == 0.0 && strcmp (sv.name, map) != 0)
	{
		if (!pr.loading)
			Cbuf_AddText ("map vrmelee-recording\n");
		pr.loading = true;
		return false;
	}
	for (int e = 1; e < qcvm->num_edicts; e++)
		if (!EDICT_NUM (e)->free && ((int)EDICT_NUM (e)->v.flags & FL_MONSTER) != 0)
			bi::remove (Ent (EDICT_TO_PROG (EDICT_NUM (e))));
	return true;
}

// You `d` from it, as fast as you can walk: straight back or on, or round it where a wall is in your way.
void KeepDistance (QG_VIEW* G, Ent p, Ent g, float d, float dt)
{
	const glm::vec3 from = E (g)->origin;
	const glm::vec3 now = E (p)->origin;
	const float yaw = bi::vectoyaw (now - from);
	glm::vec3 want = now;
	for (int k = 0; k < 13; k++)
	{
		const float turn = (k & 1 ? 1.0f : -1.0f) * 15.0f * (float)((k + 1) / 2);
		bi::makevectors (glm::vec3 (0.0f, yaw + turn, 0.0f));
		glm::vec3 at = from + G->v_forward * d;
		at.z = now.z;
		// (only where the widest of them can follow you)
		bi::tracebox (from + glm::vec3 (0.0f, 0.0f, 4.0f), kWideLo, kWideHi, at + glm::vec3 (0.0f, 0.0f, 4.0f), 1.0f, g);
		if (G->trace_fraction >= 1.0f && G->trace_startsolid == 0.0f)
		{
			want = at;
			break;
		}
	}
	glm::vec3 to = want - now;
	const float len = qbi::vlen (to);
	const float most = pr.speed * dt;
	if (len > most)
		to = to * (most / len);
	bi::setorigin (p, now + to);
}

// The middle of the widest level floor near `home`: the free way of a body as wide as an ogre's to every side of it.
glm::vec3 PressHome (QG_VIEW* G, Ent p, const glm::vec3& home)
{
	const glm::vec3 up (0.0f, 0.0f, 4.0f);
	glm::vec3 best = home;
	float most = 0.0f;
	for (int x = -10; x <= 10; x++)
		for (int y = -10; y <= 10; y++)
		{
			const glm::vec3 at = home + glm::vec3 (48.0f * (float)x, 48.0f * (float)y, 0.0f);
			bi::traceline (home, at, 1.0f, p);
			if (G->trace_fraction < 1.0f)
				continue;
			float room = kRoom;
			for (int k = 0; k < 8 && room > most; k++)
			{
				bi::makevectors (glm::vec3 (0.0f, 45.0f * (float)k, 0.0f));
				bi::tracebox (at + up, kWideLo, kWideHi, at + up + G->v_forward * kRoom, 1.0f, p);
				room = G->trace_startsolid != 0.0f ? 0.0f : qbi::min_ (room, kRoom * G->trace_fraction);
				const glm::vec3 far = at + G->v_forward * room * 0.7f;
				bi::traceline (far, far - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, p);
				if (za::fabs (G->trace_endpos.z - (home.z + E (p)->mins.z)) > 4.0f)
					room = 0.0f;
			}
			if (room > most)
			{
				most = room;
				best = at;
			}
		}
	Con_Printf ("press: your place %.0f %.0f, %.0f units free to every side\n", best.x, best.y, most);
	return best;
}

void PressSpawn (QG_VIEW* G, Ent p)
{
	const Load& load = kLoads[pr.load];
	const float d = 40.0f + 20.0f * (float)pr.step;
	bi::setorigin (p, pr.home);
	bi::makevectors (glm::vec3 (0.0f, pr.yaw, 0.0f));
	const glm::vec3 at = pr.home + G->v_forward * d;
	const Ent was = G->self;
	const Ent m = bi::spawn ();
	G->self = m;
	bi::setorigin (m, at);
	E (m)->angles = glm::vec3 (0.0f, bi::vectoyaw (pr.home - at), 0.0f);
	const bool saw = load.wid2 != 0.0f && (float)pr.kind == armed::ogre;
	E (m)->weapon = saw ? armed::chainsaw : load.wid;
	E (m)->weapon2 = saw ? load.wid : load.wid2;
	E (m)->weaponflags2 = load.flags2;
	E (m)->vr_ag_gunaxe = load.wid2 != 0.0f && !saw ? 1.0f : 0.0f;
	qc::VR_AM_Spawn ((float)pr.kind);
	G->self = was;
	G->vr_agt_grunt = m;
	qc::VR_AGT_Hunt (m);
}

// ---- 300 parrygrip

constexpr const char* kParryNames[] = {"well timed", "on time", "off time"};
constexpr int kParryWays = 3;
constexpr int kParryTries = 60;
constexpr int kParryMost = 60;

struct ParryGrip
{
	int cs, tries;
	float since;
	int sum, soon; // parries in all; tries it lost its weapon by the second
	float mean[2][kParryWays];
	float early[2][kParryWays];
	float kindWas;
};
ParryGrip pg;
} // namespace

namespace qc
{

void VR_AGPress_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	E (p)->health = 100.0f;
	E (p)->velocity = glm::vec3 (0.0f);
	if (G->vr_agt_step == 0.0f)
	{
		if (pr.t0 == 0.0f)
		{
			if (!PressMap (G))
				return;
			pr = Press {};
			p.set (&qfields::flags, (float)((int)E (p)->flags | 64)); // (FL_GODMODE)
			pr.home = PressHome (G, p, E (p)->origin);
			pr.yaw = E (p)->angles.y;
			const int kind = (int)Cvar_VariableValue ("scratch1"), load = (int)Cvar_VariableValue ("scratch2");
			pr.kind = kind > 0 ? kind - 1 : 0;
			pr.kinds = kind > 0 ? kind : (int)armed::rows;
			pr.quick = kind <= 0;
			pr.load = load > 0 ? load - 1 : 0;
			pr.loads = load > 0 ? load : kLoadCount;
			pr.stand = Cvar_VariableValue ("scratch3") == 1.0;
			pr.speed = Cvar_VariableValue ("scratch3") > 1.0 ? (float)Cvar_VariableValue ("scratch3") : kPressSpeed;
		}
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		if (pr.step >= kDistances)
		{
			pr.step = 0;
			pr.load++;
			while (pr.quick && pr.load < pr.loads && qc::VR_AG_MinRange (kLoads[pr.load].wid) <= 0.0f)
				pr.load++;
		}
		if (pr.load >= pr.loads)
		{
			pr.load = pr.loads == kLoadCount ? 0 : pr.loads - 1;
			pr.kind++;
		}
		if (pr.kind >= pr.kinds)
		{
			Check (pr.bad == 0, "pressure: %d of %d distances at which it leaves you alone", pr.bad, pr.rows);
			Check (pr.longest <= kPressIdle,
			       "pressure: it does nothing for %.1f s at the longest (at most %.0f)",
			       pr.longest,
			       kPressIdle);
			if (!pr.stand)
				Con_Printf ("press: at %d of %d it only came after you for over 6 s, you running from it at %.0f units/s\n",
				            pr.chased,
				            pr.rows,
				            pr.speed);
			Check (pr.off == 0, "pressure: %d distances the room did not let you keep", pr.off);
			pr = Press {};
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			return;
		}
		qc::VR_AGPT_EmptyHand (p);
		PressSpawn (G, p);
		pr.t0 = pr.attackAt = pr.doneAt = pr.last = G->time;
		pr.gap = pr.still = pr.idle = pr.came = pr.hurt = pr.worst = pr.dist = pr.n = pr.hp = 0.0f;
		pr.sampleAt = 0.0f;
		pr.coming = pr.dead = false;
		pr.shots0 = pr.shots = -1.0f;
		pr.volleys = pr.strokes = 0;
		pr.actAt = pr.shotAt = 0.0f;
		pr.nearShot = 9999.0f;
		pr.first = -1.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	const float dt = G->time - pr.last;
	pr.last = G->time;
	const float d = 40.0f + 20.0f * (float)pr.step;
	const bool gone = g.ed ()->free || E (g)->health <= 0.0f;
	if (!gone && kLoads[pr.load].wid2 != 0.0f && G->time < pr.t0 + 0.5f && !E (g)->vr_ag_prop2)
	{
		// (no such pair for its hands: weapons.txt)
		qc::VR_AM_Row ((float)pr.kind);
		Con_Printf ("press: %s cannot hold a %s\n", G->vr_am_name.c_str (), kLoads[pr.load].name);
		qc::VR_AGT_Remove (g);
		G->vr_agt_grunt = G->world;
		pr.step = kDistances;
		G->vr_agt_step = 0.0f;
		return;
	}
	if (!gone && dt > 0.0f)
	{
		if (pr.hp > 0.0f && E (g)->health < pr.hp)
		{
			const float lost = pr.hp - E (g)->health;
			pr.hurt += lost;
			pr.worst = qbi::max_ (pr.worst, lost);
		}
		pr.hp = E (g)->max_health > 0.0f ? E (g)->max_health : E (g)->health;
		E (g)->health = pr.hp;
		const glm::vec3 to = E (p)->origin - E (g)->origin;
		const float dist = qbi::sqrt (to.x * to.x + to.y * to.y);
		pr.dist += dist;
		pr.n += 1.0f;
		bool began = false;
		if (pr.shots >= 0.0f && E (g)->vr_ag_shots > pr.shots)
		{
			// (a burst is one)
			if (G->time > pr.shotAt + 0.4f)
				pr.volleys++;
			pr.shotAt = G->time;
			pr.nearShot = qbi::min_ (pr.nearShot, dist);
			began = true;
		}
		pr.shots = E (g)->vr_ag_shots;
		if (E (g)->vr_ag_act != 0.0f && E (g)->vr_ag_act_at != pr.actAt)
		{
			pr.actAt = E (g)->vr_ag_act_at;
			pr.strokes++;
			began = true;
		}
		if (G->time >= pr.sampleAt + kPressSample)
		{
			pr.coming = pr.sampleAt > 0.0f && qdot (E (g)->origin - pr.samplePos, qbi::normalize (to)) >= kPressComing;
			pr.sampleAt = G->time;
			pr.samplePos = E (g)->origin;
		}
		if (began)
			pr.attackAt = G->time;
		if (began && pr.first < 0.0f)
			pr.first = G->time - pr.t0;
		pr.came += pr.coming ? dt : 0.0f;
		if (pr.coming || G->time < pr.attackAt + kPressAfter)
			pr.doneAt = G->time;
		else
			pr.idle += dt;
		pr.gap = qbi::max_ (pr.gap, G->time - pr.attackAt);
		pr.still = qbi::max_ (pr.still, G->time - pr.doneAt);
		if (!pr.stand)
			KeepDistance (G, p, g, d, dt);
		else
			bi::setorigin (p, pr.home);
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) != 0.0f && G->time >= pr.traceAt)
		{
			pr.traceAt = G->time + 0.5f;
			const float sees = qc::visible (g, p);
			bi::tracebox (E (g)->origin + glm::vec3 (0.0f, 0.0f, 4.0f),
			              E (g)->mins,
			              E (g)->maxs,
			              E (p)->origin + glm::vec3 (0.0f, 0.0f, 4.0f),
			              0.0f,
			              g);
			Con_Printf ("trace: %.1f s: %.0f %.0f %.0f you %.0f %.0f %.0f: %.0f away, weapon %.0f, act %.0f, ready in %.1f, rush %.1f, dodge %.1f, back %.0f, sees you %.0f, free way %.2f, moves %.0f, you at %.0f, in its way: %s (solid %.0f, %.0f %.0f %.0f)\n",
			            G->time - pr.t0,
			            E (g)->origin.x,
			            E (g)->origin.y,
			            E (g)->origin.z,
			            E (p)->origin.x,
			            E (p)->origin.y,
			            E (p)->origin.z,
			            dist,
			            E (g)->vr_ag_wid,
			            E (g)->vr_ag_act,
			            E (g)->attack_finished - G->time,
			            E (g)->vr_ag_rush_till - G->time,
			            E (g)->vr_ag_dodge_until - G->time,
			            E (g)->vr_ag_rback,
			            sees,
			            G->trace_fraction,
			            E (g)->ideal_yaw,
			            bi::vectoyaw (to),
			            G->trace_fraction < 1.0f ? E (G->trace_ent)->classname.c_str () : "nothing",
			            E (G->trace_ent)->solid,
			            E (G->trace_ent)->origin.x,
			            E (G->trace_ent)->origin.y,
			            E (G->trace_ent)->origin.z);
		}
	}
	const float lasts = pr.stand ? kPressStand : kPressFor;
	if (!gone && G->time < pr.t0 + lasts)
		return;
	const bool slow = pr.speed < kPressSpeed; // (than it: you cannot keep it)
	const float mean = pr.dist / qbi::max_ (1.0f, pr.n);
	const bool shoved = pr.strokes > 0 && mean > d; // (launchershove: not the room: it shoves you off and makes for its distance)
	const bool kept = pr.stand || slow || shoved || qbi::fabs (mean - d) <= 60.0f;
	if (!gone && !kept && pr.again < 2)
	{
		// (walls kept you from it: once more)
		pr.again++;
		qc::VR_AGT_Remove (g);
		G->vr_agt_grunt = G->world;
		G->vr_agt_step = 0.0f;
		return;
	}
	pr.again = 0;
	pr.off += kept ? 0 : 1;
	pr.rows++;
	pr.longest = kept ? qbi::max_ (pr.longest, pr.still) : pr.longest;
	// (you kept back from, a blade or a fist cannot reach you: it comes at you all the while)
	const float share = pr.came / kPressFor;
	const bool chased = pr.gap > 6.0f && share >= 0.3f && pr.speed >= kPressSpeed; // (faster than any of them)
	const bool ok = !gone &&
	                (pr.stand ? pr.first >= 0.0f && pr.first <= 5.0f
	                          : pr.still <= kPressIdle && (slow ? pr.volleys + pr.strokes > 0 : pr.gap <= 6.0f || chased));
	pr.chased += kept && !pr.stand && chased ? 1 : 0;
	pr.bad += ok || !kept ? 0 : 1;
	qc::VR_AM_Row ((float)pr.kind);
	Con_Printf ("press: %s;%s;%s;%.0f;%.0f;idle %.0f;gap %.1f;still %.1f;shots %d;strokes %d;coming %.0f;own %.0f;worst %.0f;from %.0f\n",
	            !kept ? "off" : (ok ? "ok" : (gone ? "GONE" : "BAD")),
	            G->vr_am_name.c_str (),
	            kLoads[pr.load].name,
	            d,
	            pr.dist / qbi::max_ (1.0f, pr.n),
	            100.0f * pr.idle / kPressFor,
	            pr.gap,
	            pr.still,
	            pr.volleys,
	            pr.strokes,
	            100.0f * share,
	            pr.hurt,
	            pr.worst,
	            pr.nearShot > 9000.0f ? 0.0f : pr.nearShot);
	if (!g.ed ()->free)
		qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	pr.step += pr.quick ? 2 : 1;
	G->vr_agt_step = 0.0f;
}

void VR_AGPG_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	const int who = pg.cs / kParryWays, way = pg.cs % kParryWays;
	E (p)->health = 100.0f;
	if (G->vr_agt_step == 0.0f)
	{
		if (pg.cs == 0 && pg.tries == 0)
			pg.kindWas = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
		if (pg.cs >= 2 * kParryWays)
		{
			const float good = pg.mean[1][0];
			Check (good >= 3.8f && good <= 5.5f,
			       "parrygrip: an armed ogre loses its weapon after 4 to 5 well timed parries (%.1f)",
			       good);
			Check (pg.early[1][0] <= 30.0f, "parrygrip: ... seldom after one or two (%.0f%%)", pg.early[1][0]);
			Check (pg.mean[1][0] < pg.mean[1][1] && pg.mean[1][1] < pg.mean[1][2],
			       "parrygrip: ... sooner the better timed (%.1f, %.1f, %.1f)",
			       pg.mean[1][0],
			       pg.mean[1][1],
			       pg.mean[1][2]);
			Check (pg.mean[0][0] <= 3.2f, "parrygrip: a grunt's as before (%.1f)", pg.mean[0][0]);
			Cvar_SetValue ("vr_agrunt_test_kind", pg.kindWas);
			G->vr_parry_welltimed = 0.0f;
			G->vr_parry_timing_cut = 0.0f;
			pg = ParryGrip {};
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			return;
		}
		Cvar_SetValue ("vr_agrunt_test_kind", who == 0 ? 0.0f : armed::ogre);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (armed::chainsaw, 90.0f);
		pg.since = G->time;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (!E (g)->vr_ag_prop && G->time < pg.since + 5.0f)
		return;
	int n = 0;
	while (n < kParryMost && E (g)->vr_ag_prop)
	{
		n++;
		g.set (&qfields::vr_ag_act, 2.0f); // (VR_AGP_SWING)
		g.set (&qfields::vr_ag_act_tick, G->time);
		G->vr_parry_welltimed = way == 0 ? 1.0f : 0.0f;
		G->vr_parry_timing_cut = way == 2 ? 0.8f : 0.0f; // (vr_dirparry_offtime: a fifth)
		qc::VR_AG_Parried (g, p);
		g.set (&qfields::vr_ag_act, 0.0f);
	}
	pg.sum += n;
	pg.soon += n <= 2 ? 1 : 0;
	qc::VR_AGT_Remove (g);
	qc::VR_AGT_ClearWeapons ();
	G->vr_agt_grunt = G->world;
	G->vr_agt_step = 0.0f;
	if (++pg.tries < kParryTries)
		return;
	pg.mean[who][way] = (float)pg.sum / (float)kParryTries;
	pg.early[who][way] = 100.0f * (float)pg.soon / (float)kParryTries;
	Con_Printf ("parrygrip: %s, %s: its weapon lost after %.1f parries on average (at most %d counted), by the second %.0f%%\n",
	            who == 0 ? "a grunt" : "an armed ogre",
	            kParryNames[way],
	            pg.mean[who][way],
	            kParryMost,
	            pg.early[who][way]);
	pg.tries = pg.sum = pg.soon = 0;
	pg.cs++;
}

void VR_AGHO_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	const int kind = ho.cs / kHandWidCount;
	const int weapon = ho.cs % kHandWidCount;
	E (p)->health = 100.0f;
	if (G->vr_agt_step == 0.0f)
	{
		if (ho.cs == 0)
		{
			ho = HandOnly {};
			ho.kindWas = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
			ho.freezeWas = (float)Cvar_VariableValue ("vr_agrunt_freeze");
		}
		if (ho.cs >= kHandCases)
		{
			Check (ho.bad == 0, "handonly: %d of %d arms counted past their wrist", ho.bad, kHandCases);
			Cvar_SetValue ("vr_agrunt_test_kind", ho.kindWas);
			Cvar_SetValue ("vr_agrunt_freeze", ho.freezeWas);
			G->vr_agk_test_hold = 0.0f;
			ho = HandOnly {};
			Cvar_SetValue ("vr_agrunt_test", 0.0f);
			return;
		}
		Cvar_SetValue ("vr_agrunt_test_kind", (float)kind);
		Cvar_SetValue ("vr_agrunt_freeze", 1.0f);
		G->vr_agk_test_hold = 2.0f;
		G->vr_agt_grunt = qc::VR_AGT_Spawn (kHandWids[weapon], 60.0f);
		ho.t0 = G->time;
		ho.still = 0.0f;
		ho.last = glm::vec3 (0.0f);
		ho.hand = ho.elbow = 0.0f;
		for (int way = 0; way < HandWays; way++)
		{
			ho.reach[way] = -1.0f;
			ho.onHand[way] = false;
		}
		G->vr_agt_step = 1.0f;
		return;
	}
	const Ent w = E (g)->vr_ag_prop;
	const bool late = G->time > ho.t0 + kHandTimeout;
	if (!late && !w)
		return;
	if (!late && G->vr_agt_step == 1.0f)
	{
		const glm::vec3 o = bi::weapondrawnpose (w, 0.0f, 30.0f);
		ho.still = qbi::vlen (o) > 0.0f && qbi::vlen (o - ho.last) < 0.05f ? ho.still + 1.0f : 0.0f;
		ho.last = o;
		if (ho.still < 10.0f)
			return;
		MeasureStanding (G, g, w);
		Cvar_SetValue ("vr_agrunt_freeze", 0.0f);
		const game::SelfScope selfScope (p);
		qc::VR_Knockdown_Stagger (g, qbi::normalize (E (g)->origin - E (p)->origin), 0.6f, 1.0f);
		G->vr_agt_step = 2.0f;
		return;
	}
	if (!late && !(bi::isragdoll (g) != 0.0f && G->time > ho.t0 + 0.3f && MeasureGrab (G, p, g, w)))
		return;
	// (a few cm: a unit of growth, half a step and the wrist's slack)
	const float cm = 100.0f / qc::VRMetersToUnits ();
	bool ok = !late && ho.elbow > ho.hand;
	for (int way = 0; way < HandWays; way++)
		ok = ok && ho.onHand[way] && (ho.reach[way] - (way == WayGrab ? ho.grabHand : ho.hand)) * cm <= 5.0f;
	ho.bad += ok ? 0 : 1;
	qc::VR_AM_Row ((float)kind);
	Check (ok,
	       "handonly: %d %s, %s: %s its wrist %.1f, its elbow %.1f units from its hand's middle; past the wrist a punch counts "
	       "%.0f cm, a blow %.0f cm, a shot %.0f cm, a grab %.0f cm (forearm %.0f cm); on the hand itself %d %d %d %d",
	       kind,
	       G->vr_am_name.c_str (),
	       kHandWidNames[weapon],
	       late ? "TIMED OUT," : "",
	       ho.hand,
	       ho.elbow,
	       (ho.reach[WayPunch] - ho.hand) * cm,
	       (ho.reach[WayBlow] - ho.hand) * cm,
	       (ho.reach[WayShot] - ho.hand) * cm,
	       (ho.reach[WayGrab] - ho.grabHand) * cm,
	       (ho.elbow - ho.hand) * cm,
	       ho.onHand[WayPunch],
	       ho.onHand[WayBlow],
	       ho.onHand[WayShot],
	       ho.onHand[WayGrab]);
	qc::VR_AGT_Remove (g);
	qc::VR_AGT_ClearWeapons ();
	G->vr_agt_grunt = G->world;
	ho.cs++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
