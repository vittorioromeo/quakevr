// vr_launchershove_test.cpp -- launchershove's tests, hand-written C++. Each ends on `agtest: test N over`.
//   309 followed (his words 2026-12-26: "after a successful shove the grunt should try hard to get in ranged attack range, and
//       only if the player gets close again then he should step up and perform another shove"): every armed kind with a rocket
//       launcher, the grunt with a grenade launcher, a shotgun and a nailgun too; you walk after it (200 units/s) as near as
//       you can get, a minute each: its shots, its shoves, the seconds it charged you, how long it took from your being in
//       reach to its shove, how long it ran on the spot by you, blows that hurt you with nothing drawn, its own blasts.
//       cvar scratch1: only this kind (its number + 1); scratch2: only this weapon (+ 1); scratch3: your speed.
//   310 dryfire (his words: "it would be cool if the dry fire sound was played before dropping it"): each kind of gun with
//       its last round fired: the click, then the drop, how long between.
//   311 plainshove: id's own grunt and enforcer, you put into their reach: vr_enemy_shove_delay till their shove, as before;
//       an armed grunt with a rocket launcher: at once.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_soldier.h"
#include "gview/vr_launchershove_test.h"
#include "game_fields.h"
#include "game_consts.h"
#include "game_ent.h"
#include "../cmd.h"
#include "console.h"
#include "vr_armedkinds.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"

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
	char text[kMsgs][300];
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

// ---- 309 followed

struct Load
{
	const char* name;
	float wid;
};
constexpr Load kLoads[] = {{"rocket launcher", 10.0f}, {"grenade launcher", 8.0f}, {"shotgun", 4.0f}, {"nailgun", 6.0f}};
constexpr int kLoadCount = 4;
constexpr float kFor = 60.0f; // s watched
constexpr float kWalk = 200.0f; // units/s, yours
constexpr float kNear = 36.0f; // units you come to (your boxes touch at 32)
constexpr float kStart = 110.0f; // units away it begins (scene launcher_close)
constexpr float kRunFrames = 8.0f;
constexpr float kThink = 0.12f; // s its body may stand between two steps

struct Follow
{
	int kind, load, kinds, loads;
	bool one, loading;
	float speed, geomodWas;
	glm::vec3 home;
	float yaw, t0, last;
	// this row's
	float shots0, strikes, shovedAt, inReach, actAt;
	int shoves, blind, waits, answers;
	float waitSum, waitWorst, chase, spot, hurt, hp, answerSum;
	glm::vec3 pos;
	float posAt;
	// all rows'
	int rows, undrawn, late, silent, chasers, onSpot;
};
Follow fo;

// An empty room 1,280 units wide. True once you are there, its dummy put away.
bool TestMap ()
{
	constexpr const char* map = "vrmelee-recording";
	if (strcmp (sv.name, map) != 0)
	{
		if (!fo.loading)
			Cbuf_AddText ("map vrmelee-recording\n");
		fo.loading = true;
		return false;
	}
	for (int e = 1; e < qcvm->num_edicts; e++)
		if (!EDICT_NUM (e)->free && ((int)EDICT_NUM (e)->v.flags & FL_MONSTER) != 0)
			bi::remove (Ent (EDICT_TO_PROG (EDICT_NUM (e))));
	return true;
}

Ent Spawn (QG_VIEW* G, Ent p, int kind, float wid, float wid2, float away)
{
	bi::setorigin (p, fo.home);
	bi::makevectors (glm::vec3 (0.0f, fo.yaw, 0.0f));
	const glm::vec3 at = fo.home + G->v_forward * away;
	const Ent was = G->self;
	const Ent m = bi::spawn ();
	G->self = m;
	bi::setorigin (m, at);
	E (m)->angles = glm::vec3 (0.0f, bi::vectoyaw (fo.home - at), 0.0f);
	E (m)->weapon = wid;
	E (m)->weapon2 = wid2;
	qc::VR_AM_Spawn ((float)kind);
	G->self = was;
	G->vr_agt_grunt = m;
	qc::VR_AGT_Hunt (m);
	return m;
}

// You `step` units towards it, no nearer than kNear, round the pieces of brush that stand in the room.
void WalkAfter (QG_VIEW* G, Ent p, Ent g, float step)
{
	glm::vec3 to = E (g)->origin - E (p)->origin;
	to.z = 0.0f;
	const float now = qbi::vlen (to);
	step = qbi::min_ (step, now - kNear);
	if (step <= 0.0f)
		return;
	const glm::vec3 on = to * (step / now), side (-on.y, on.x, 0.0f);
	const glm::vec3 ways[] = {on, on + side, on - side, side, -side};
	for (const glm::vec3& way : ways)
	{
		bi::tracebox (E (p)->origin, E (p)->mins, E (p)->maxs, E (p)->origin + way, 1.0f, p);
		if (G->trace_startsolid != 0.0f || G->trace_fraction < 1.0f)
			continue;
		bi::setorigin (p, G->trace_endpos);
		return;
	}
}

void FollowRow (QG_VIEW* G, Ent g)
{
	const float shots = G->vr_ag_shots_fired - fo.shots0;
	const bool gone = g.ed ()->free || E (g)->health <= 0.0f;
	const bool launcher = qc::VR_AG_MinRange (kLoads[fo.load].wid) > 0.0f;
	const float wait = fo.waitSum / qbi::max_ (1.0f, (float)fo.waits);
	qc::VR_AM_Row ((float)fo.kind);
	Con_Printf ("followed: %s;%s;%s;shots %.0f;shoves %d;charging %.1f s;in reach to shove %.2f s, worst %.2f (%d);running on the spot %.1f s;undrawn blows %d;shot after a shove %.2f s (%d);own %.0f\n",
	            gone ? "GONE" : "ok",
	            G->vr_am_name.c_str (),
	            kLoads[fo.load].name,
	            shots,
	            fo.shoves,
	            fo.chase,
	            wait,
	            fo.waitWorst,
	            fo.waits,
	            fo.spot,
	            fo.blind,
	            fo.answerSum / qbi::max_ (1.0f, (float)fo.answers),
	            fo.answers,
	            fo.hurt);
	fo.rows++;
	fo.undrawn += fo.blind;
	fo.late += fo.waits > 0 && wait > 0.2f ? 1 : 0;
	fo.silent += gone || shots < (launcher ? 5.0f : 10.0f) ? 1 : 0;
	fo.chasers += fo.chase > 0.15f * kFor ? 1 : 0;
	fo.onSpot += fo.spot > 1.0f ? 1 : 0;
	if (!g.ed ()->free)
		qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	G->vr_agt_step = 1.0f;
	if (fo.one)
	{
		fo.kind = fo.kinds;
		return;
	}
	// (the grunt with each, the others with the rocket launcher)
	if (fo.kind == 0 && ++fo.load < kLoadCount)
		return;
	fo.load = 0;
	fo.kind++;
}

// ---- 310 dryfire

struct DryRow
{
	const char* name;
	int kind;
	float wid, wid2; // (wid2 a gun: one in each hand)
	bool blade; // wid2 a blade: a gun and an axe
};
constexpr float kNailPistol = 29.0f;
constexpr DryRow kDry[] = {
    {"a grunt's shotgun", 0, 4.0f, 0.0f, false},
    {"a grunt's nailgun", 0, 6.0f, 0.0f, false},
    {"a grunt's rocket launcher", 0, 10.0f, 0.0f, false},
    {"an ogre's grenade launcher", 6, 8.0f, 0.0f, false},
    {"a grunt's two nail pistols", 0, kNailPistol, kNailPistol, false},
    {"a knight's nailgun and blade", 2, 6.0f, 2.0f, true},
};
constexpr int kDryCount = 6;
constexpr float kDryAway = 260.0f, kDryWait = 20.0f, kDryLeast = 0.2f, kDryMost = 0.6f; // units; s

struct Dry
{
	int row;
	bool emptied;
	float t0;
	Ent guns[2] {};
	float click[2]; // when each clicked (its prop is gone once dropped)
	int count, clicked, dropped;
	float gap;
};
Dry dr;

// ---- 311 plainshove

constexpr const char* kPlain[] = {"id's grunt", "id's enforcer", "an armed grunt with a rocket launcher"};
constexpr int kPlainKinds = 3, kPlainTries = 5;
constexpr float kPlainIn = 40.0f, kPlainSettle = 1.0f, kPlainWait = 8.0f; // units; s; s

struct Plain
{
	int kind, tries, shoves;
	float t0, in, next, least, sum, replWas;
	bool armed;
};
Plain ps;
} // namespace

namespace qc
{

void VR_AGFollow_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	E (p)->health = 100.0f;
	const float now = G->time;
	if (G->vr_agt_step == 0.0f)
	{
		if (!TestMap ())
			return;
		fo = Follow {};
		fo.geomodWas = (float)Cvar_VariableValue ("vr_geomod");
		Cvar_SetValue ("vr_geomod", 0.0f);
		p.set (&qfields::flags, (float)((int)E (p)->flags | 64)); // (FL_GODMODE)
		fo.home = E (p)->origin;
		fo.yaw = E (p)->angles.y;
		const int kind = (int)Cvar_VariableValue ("scratch1"), load = (int)Cvar_VariableValue ("scratch2");
		const float speed = (float)Cvar_VariableValue ("scratch3");
		fo.one = kind > 0;
		fo.kind = kind > 0 ? kind - 1 : 0;
		fo.kinds = kind > 0 ? kind : (int)armed::rows;
		fo.load = load > 0 ? load - 1 : 0;
		fo.speed = speed > 0.0f ? speed : kWalk;
		G->vr_agt_step = 1.0f;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (fo.kind >= fo.kinds)
		{
			Check (fo.undrawn == 0, "followed: %d blows that hurt you with nothing drawn", fo.undrawn);
			Check (fo.late == 0, "followed: %d of %d slower than 0.2 s to their shove, you in reach", fo.late, fo.rows);
			Check (fo.onSpot == 0, "followed: %d of %d running on the spot by you for over a second", fo.onSpot, fo.rows);
			Check (fo.silent == 0, "followed: %d of %d that hardly fired", fo.silent, fo.rows);
			Check (fo.chasers == 0, "followed: %d of %d that charged you for over a seventh of the time", fo.chasers, fo.rows);
			Cvar_SetValue ("vr_geomod", fo.geomodWas);
			fo = Follow {};
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			return;
		}
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		const Ent m = Spawn (G, p, fo.kind, kLoads[fo.load].wid, 0.0f, kStart);
		fo.t0 = fo.last = fo.posAt = now;
		fo.shots0 = G->vr_ag_shots_fired;
		fo.strikes = E (m)->vr_ag_strikes;
		fo.shovedAt = fo.inReach = fo.actAt = 0.0f;
		fo.shoves = fo.blind = fo.waits = fo.answers = 0;
		fo.waitSum = fo.waitWorst = fo.chase = fo.spot = fo.hurt = fo.hp = fo.answerSum = 0.0f;
		fo.pos = E (m)->origin;
		G->vr_agt_step = 2.0f;
		return;
	}
	const float dt = now - fo.last;
	fo.last = now;
	if (g.ed ()->free || E (g)->health <= 0.0f || now > fo.t0 + kFor)
	{
		FollowRow (G, g);
		return;
	}
	if (now < fo.t0 + 0.2f || dt <= 0.0f)
		return;
	if (fo.hp > 0.0f && E (g)->health < fo.hp)
		fo.hurt += fo.hp - E (g)->health;
	fo.hp = E (g)->max_health > 0.0f ? E (g)->max_health : E (g)->health;
	E (g)->health = fo.hp;
	g.set (&qfields::vr_ag_reserve, qbi::max_ (E (g)->vr_ag_reserve, 20.0f));
	if (E (p)->vr_eshove_speed <= 0.0f) // (its push first)
	{
		p.set (&qfields::velocity, glm::vec3 (0.0f));
		WalkAfter (G, p, g, fo.speed * dt);
	}
	glm::vec3 to = E (p)->origin - E (g)->origin;
	to.z = 0.0f;
	p.set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (-to), 0.0f)); // (your eyes on it)
	p.set (&qfields::fixangle, 1.0f);
	const float dist = qbi::vlen (to);
	const float act = E (g)->vr_ag_act;
	const bool running = now - E (g)->vr_ag_myrun < 0.15f && act == 0.0f;
	// its shove, from the moment you are in its reach and nothing else keeps it
	if (act == qk::VR_AGP_SHOVE && E (g)->vr_ag_act_at != fo.actAt)
	{
		fo.actAt = E (g)->vr_ag_act_at;
		fo.shoves++;
		if (fo.inReach > 0.0f)
		{
			const float wait = fo.actAt - fo.inReach;
			fo.waits++;
			fo.waitSum += wait;
			fo.waitWorst = qbi::max_ (fo.waitWorst, wait);
		}
		fo.shovedAt = now;
	}
	const bool in = running && dist <= qc::VR_EnemyShove_Reach (g) && now >= E (g)->vr_eshove_next &&
	                qc::VR_EnemyShove_Ready (g) != 0.0f;
	fo.inReach = in ? (fo.inReach > 0.0f ? fo.inReach : now) : 0.0f;
	// its first shot after a shove
	const float shots = G->vr_ag_shots_fired - fo.shots0;
	if (shots > fo.strikes && fo.shovedAt > 0.0f)
	{
		fo.answers++;
		fo.answerSum += now - fo.shovedAt;
		fo.shovedAt = 0.0f;
	}
	fo.strikes = shots;
	// a gun's blow with nothing drawn: its body's frames alone, its arms on the gun
	if (E (g)->vr_ag_swing_at > fo.t0 && E (g)->vr_ag_swing_at >= now - dt * 0.5f)
		fo.blind++;
	fo.chase += qc::VR_AG_Rushing (g) ? dt : 0.0f;
	// its legs running, its body where it was
	if (qbi::vlen (E (g)->origin - fo.pos) > 0.5f)
	{
		fo.pos = E (g)->origin;
		fo.posAt = now;
	}
	qc::VR_AM_Row (E (g)->vr_ag_kind);
	const bool runs = E (g)->frame >= G->vr_am_f_run && E (g)->frame < G->vr_am_f_run + kRunFrames;
	fo.spot += runs && now > fo.posAt + kThink ? dt : 0.0f;
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) != 0.0f && qbi::floor (now * 5.0f) != qbi::floor ((now - dt) * 5.0f))
		Con_Printf ("follow trace: %.1f s: %.0f away, act %.0f, frame %.0f, shots %.0f, shoves %d, rush %.1f, ready in %.1f, shove in %.1f, near %.2f, dodge %.1f, away %.1f, step %.1f, off its front %.0f\n",
		            now - fo.t0,
		            dist,
		            act,
		            E (g)->frame,
		            shots,
		            fo.shoves,
		            E (g)->vr_ag_rush_till - now,
		            E (g)->attack_finished - now,
		            E (g)->vr_eshove_next - now,
		            E (g)->vr_eshove_near,
		            E (g)->vr_ag_dodge_until - now,
		            E (g)->vr_ag_away > 0.0f ? now - E (g)->vr_ag_away : 0.0f,
		            now - fo.posAt,
		            qbi::fabs (bi::anglemod (bi::vectoyaw (to) - E (g)->angles.y + 180.0f) - 180.0f));
}

void VR_AGDry_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const float now = G->time;
	E (p)->health = 100.0f;
	if (G->vr_agt_step == 0.0f)
	{
		if (!TestMap ())
			return;
		dr = Dry {};
		p.set (&qfields::flags, (float)((int)E (p)->flags | 64)); // (FL_GODMODE)
		fo.home = E (p)->origin;
		fo.yaw = E (p)->angles.y;
		G->vr_agt_step = 1.0f;
	}
	if (dr.row >= kDryCount)
	{
		fo = Follow {};
		dr = Dry {};
		Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
		return;
	}
	const DryRow& row = kDry[dr.row];
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		const Ent m = Spawn (G, p, row.kind, row.wid, row.wid2, kDryAway);
		E (m)->vr_ag_gunaxe = row.blade ? 1.0f : 0.0f;
		const int at = dr.row;
		dr = Dry {};
		dr.row = at;
		dr.t0 = now;
		G->vr_agt_step = 2.0f;
		return;
	}
	const Ent g = G->vr_agt_grunt;
	const bool gone = g.ed ()->free || E (g)->health <= 0.0f;
	if (!gone && !dr.emptied && now > dr.t0 + 0.3f)
	{
		// (its last round in each gun, nothing in reserve)
		dr.emptied = true;
		g.set (&qfields::vr_ag_reserve, 0.0f);
		g.set (&qfields::vr_ag_reserve2, 0.0f);
		const Ent held[] = {E (g)->vr_ag_prop, E (g)->vr_ag_prop2};
		for (const Ent w : held)
			if (w && E (w)->weaponinst && qc::VR_AG_Class (E (w)->weapon) > 1.0f)
			{
				E (w)->weaponinst.set (&qfields::wi_clip, 1.0f);
				dr.guns[dr.count++] = w;
			}
	}
	for (int i = 0; i < dr.count; i++)
	{
		const Ent w = dr.guns[i];
		if (!w || gone)
			continue;
		if (E (g)->vr_ag_prop == w || E (g)->vr_ag_prop2 == w)
		{
			dr.click[i] = E (w)->vr_ag_dry_at;
			continue;
		}
		const float at = dr.click[i];
		dr.dropped++;
		dr.clicked += at > dr.t0 ? 1 : 0;
		dr.gap = qbi::max_ (dr.gap, now - at);
		dr.guns[i] = G->world;
	}
	const bool over = dr.emptied && dr.dropped >= dr.count;
	if (!gone && !over && now < dr.t0 + kDryWait)
		return;
	Check (dr.count > 0 && dr.dropped == dr.count && dr.clicked == dr.count && dr.gap >= kDryLeast && dr.gap <= kDryMost,
	       "dryfire: %s: %d of %d let go of, %d clicked first, %.2f s before",
	       row.name,
	       dr.dropped,
	       dr.count,
	       dr.clicked,
	       dr.gap);
	if (!g.ed ()->free)
		qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	dr.row++;
	G->vr_agt_step = 1.0f;
}

void VR_AGPlain_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const float now = G->time;
	E (p)->health = 100.0f;
	if (G->vr_agt_step == 0.0f)
	{
		if (!TestMap ())
			return;
		ps = Plain {};
		ps.replWas = (float)Cvar_VariableValue ("vr_agrunt_repl");
		Cvar_SetValue ("vr_agrunt_repl", 0.0f); // (id's own, none armed in their place)
		p.set (&qfields::flags, (float)((int)E (p)->flags | 64)); // (FL_GODMODE)
		fo.home = E (p)->origin;
		fo.yaw = E (p)->angles.y;
		G->vr_agt_step = 1.0f;
	}
	if (ps.kind >= kPlainKinds)
	{
		Cvar_SetValue ("vr_agrunt_repl", ps.replWas);
		ps = Plain {};
		fo = Follow {};
		Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGT_ClearShots ();
		Ent m {};
		if (ps.kind == 2)
			m = Spawn (G, p, 0, 10.0f, 0.0f, kStart);
		else
		{
			bi::setorigin (p, fo.home);
			bi::makevectors (glm::vec3 (0.0f, fo.yaw, 0.0f));
			const Ent was = G->self;
			m = bi::spawn ();
			G->self = m;
			m.set (&qfields::classname, Str (PR_SetEngineString (ps.kind == 0 ? "monster_army" : "monster_enforcer")));
			bi::setorigin (m, fo.home + G->v_forward * kStart);
			m.set (&qfields::angles, glm::vec3 (0.0f, bi::anglemod (fo.yaw + 180.0f), 0.0f));
			if (ps.kind == 0)
				qc::monster_army ();
			else
				qc::monster_enforcer ();
			G->self = was;
			G->vr_agt_grunt = m;
		}
		ps.t0 = now;
		ps.in = 0.0f;
		G->vr_agt_step = 2.0f;
		return;
	}
	const Ent g = G->vr_agt_grunt;
	const bool gone = g.ed ()->free || E (g)->health <= 0.0f;
	if (!gone && now < ps.t0 + kPlainSettle)
	{
		if (now > ps.t0 + 0.5f * kPlainSettle && E (g)->enemy != p)
			qc::VR_AGT_Hunt (g);
		return;
	}
	if (!gone && (ps.in == 0.0f || E (g)->vr_eshove_next == ps.next) && now < ps.t0 + kPlainWait)
	{
		if (ps.in == 0.0f)
		{
			ps.in = now;
			ps.next = E (g)->vr_eshove_next;
			ps.armed = E (g)->vr_ag != 0.0f;
		}
		// (in its reach, ahead of it, till it shoves)
		bi::makevectors (glm::vec3 (0.0f, E (g)->angles.y, 0.0f));
		p.set (&qfields::velocity, glm::vec3 (0.0f));
		bi::setorigin (p, E (g)->origin + G->v_forward * kPlainIn);
		return;
	}
	if (!gone && E (g)->vr_eshove_next != ps.next)
	{
		const float wait = now - ps.in;
		ps.least = ps.shoves == 0 ? wait : qbi::min_ (ps.least, wait);
		ps.sum += wait;
		ps.shoves++;
	}
	if (!g.ed ()->free)
		qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	G->vr_agt_step = 1.0f;
	if (++ps.tries < kPlainTries)
		return;
	const float delay = (float)Cvar_VariableValue ("vr_enemy_shove_delay");
	const bool should = ps.kind == 2;
	const bool intime = should ? ps.least < 0.2f : ps.least >= delay - 0.02f && ps.least <= delay + 0.25f;
	Check (ps.shoves == kPlainTries && ps.armed == should && intime,
	       "plainshove: %s: %d shoves of %d, %.2f s after you came into its reach at the least, %.2f on average%s",
	       kPlain[ps.kind],
	       ps.shoves,
	       kPlainTries,
	       ps.least,
	       ps.sum / qbi::max_ (1.0f, (float)ps.shoves),
	       ps.armed ? " (armed)" : "");
	ps.kind++;
	ps.tries = ps.shoves = 0;
	ps.least = ps.sum = 0.0f;
}

} // namespace qc

#endif
