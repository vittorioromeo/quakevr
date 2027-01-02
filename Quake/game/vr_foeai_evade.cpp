// vr_foeai_evade.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): off a blast to come. An armed humanoid that sees a
// live grenade by it, or a rocket on its way to it, rolls or lunges out of its reach.
//
// The grenade and the rocket do the looking: a rocket once, as it is fired (VR_FA_RocketFlies), a grenade ten times a
// second while it is free (VR_FA_GrenadeLive). Each tells the armed humanoids near its way; one that notices it
// (.vr_fa_ev_from) acts after its reaction time (.vr_fa_ev_at), by where the thing is by then.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_foeai_evade.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"
#include "vr_radiuslist.h"

namespace
{
using game::Ent;
namespace bi = game::bi;

constexpr float kBlastDamage = 120.0f; // a grenade's or a rocket's, in its middle; half a point less a unit
constexpr float kBlast = 160.0f; // units: nothing is hurt further off (T_RadiusDamage)
constexpr float kClear = 24.0f; // ... and this much further to be sure of it
constexpr float kAhead = 0.35f; // s of a grenade's roll looked ahead
constexpr float kFlight = 0.8f; // ... of its flight
constexpr float kFlying = 250.0f; // units a second: faster than this it flies, and goes off on whom it hits
constexpr float kPasses = 90.0f; // units: a flying one that comes this near
constexpr float kOwn = 0.8f; // s its own grenade is left alone as it leaves the gun
constexpr float kRocketFar = 1600.0f; // units of a rocket's way looked at
constexpr float kRocketNear = 100.0f; // a rocket fired nearer than this: no time
constexpr float kDirect = 64.0f; // units: one that would hit it
constexpr float kPace = 76.0f; // units a second it gets away running, its turn in it, at vr_foeai_evade_run 1
constexpr float kRollFrom = 0.3f; // of a roll: a rocket there sooner than this, a lunge is quicker
constexpr float kGlideShare = 0.86f; // of a roll: over the floor
constexpr float kStep = 18.0f;
constexpr int kTries = 3; // ways looked at for a roll
constexpr int kTriesAside = 7; // ... for a lunge: on stairs and steep slopes the ones across come last
constexpr int kSpots = 6;

glm::vec3 Flat (glm::vec3 v)
{
	v.z = 0.0f;
	return v;
}

glm::vec3 Turned (const glm::vec3& v, float degrees)
{
	const float a = degrees * 0.0174532925f;
	const float c = qbi::cos (a), s = qbi::sin (a);
	return glm::vec3 (v.x * c - v.y * s, v.x * s + v.y * c, 0.0f);
}

bool Ogre (Ent g)
{
	return g->vr_ag_kind == armed::ogre;
}

bool Rocket (Ent t)
{
	return t->movetype == qk::MOVETYPE_FLYMISSILE;
}

bool LiveGrenade (Ent t)
{
	QCPP_VM ();
	return t->vr_grenade != 0.0f && t->vr_gren_fuse > G->time && t->carry_player == G->world &&
	       t->vr_gren_trap == G->world && t->vr_hgren_prox == 0.0f && qc::VR_HandGrenade_Armed (t) != 0.0f;
}

// Where grenade `t` is about to be: in flight, where it comes nearest to `g`; rolling, a little further on.
glm::vec3 RestOf (Ent t, Ent g)
{
	QCPP_VM ();
	const glm::vec3 v = Flat (t->velocity);
	const float speed = qbi::vlen (v);
	const float left = qbi::max_ (0.0f, t->vr_gren_fuse - G->time);
	if (speed < kFlying)
	{
		return t->origin + v * qbi::min_ (kAhead, left);
	}
	const float along = qdot (g->origin - t->origin, v) / speed;
	return t->origin + v * (qbi::min_ (qbi::max_ (along, 0.0f), speed * qbi::min_ (kFlight, left)) / speed);
}

// Is `g` in reach of what grenade `t` is about to do, or within `more` units of it.
bool InReach (Ent t, const glm::vec3& at, Ent g, float more = 0.0f)
{
	const float reach = qbi::vlen (Flat (t->velocity)) < kFlying ? kBlast + kClear : kPasses;
	return qbi::vlen (Flat (g->origin - at)) <= reach + more;
}

// May it notice anything now: after somebody, on its feet, in nothing it can't break off.
bool Open (Ent g)
{
	QCPP_VM ();
	const int act = (int)g->vr_fa_act;
	return g->vr_ag != 0.0f && g->health > 0.0f && g->enemy && g->vr_knockdown == 0.0f && g->vr_fa_ev_at == 0.0f &&
	       G->time >= g->vr_fa_ev_next && (act == foeai::none || act == foeai::toCover || act == foeai::inCover);
}

void Forget (Ent g, float seconds)
{
	QCPP_VM ();
	g.set (&qfields::vr_fa_ev_at, 0.0f);
	g.set (&qfields::vr_fa_ev_from, G->world);
	g.set (&qfields::vr_fa_ev_next, G->time + seconds);
}

// `t` is near `g`, or on its way: does it notice, and when does it act on it (`soonest`: not before, s from now; `latest`:
// of no use after). One luck for each pair of the two, however often it is told (the traces: one, for a lucky one).
void Notice (Ent t, Ent g, float soonest, float latest)
{
	QCPP_VM ();
	const glm::vec3 eyes = g->origin + g->view_ofs;
	const glm::vec3 to = t->origin - eyes;
	const float far = qbi::vlen (to);
	const float a = g->angles.y * 0.0174532925f;
	const bool sees = to.x * qbi::cos (a) + to.y * qbi::sin (a) > far * 0.2f;
	const bool hears = !Rocket (t) && far < qvr::vr_foeai_evade_hear.value;
	if (!sees && !hears)
	{
		return;
	}
	const bool elite = qc::VR_FA_Elite (g);
	const float luck = t->vr_fa_ev_luck + (float)NUM_FOR_EDICT (g.ed ()) * 0.618034f;
	const float share = (Ogre (g) ? qvr::vr_foeai_evade_ogre_chance.value : qvr::vr_foeai_evade_chance.value) *
	                    (sees ? 1.0f : qvr::vr_foeai_evade_heard.value) * qvr::vr_foeai.value *
	                    (elite ? qvr::vr_foeai_evade_elite_chance.value : 1.0f) *
	                    qc::VR_AGAI_Skill (0.7f, 1.15f, 1.3f); // (as VR_FA_Chance)
	if (luck - qbi::floor (luck) >= share)
	{
		return;
	}
	const float react = (Rocket (t) ? qvr::vr_foeai_evade_react_rocket.value : qvr::vr_foeai_evade_react.value) *
	                    qc::VR_AGAI_Skill (1.5f, 0.8f, 0.65f) * (0.8f + 0.4f * qbi::random ()) * (sees ? 1.0f : 1.6f) *
	                    (elite ? qvr::vr_foeai_evade_elite_react.value : 1.0f);
	if (react > latest)
	{
		return;
	}
	bi::traceline (eyes, t->origin, 1.0f, g);
	if (G->trace_fraction < 1.0f)
	{
		return;
	}
	g.set (&qfields::vr_fa_ev_from, t);
	g.set (&qfields::vr_fa_ev_at, G->time + qbi::max_ (react, soonest));
}

// At the steps of its run, no shot or reload under way.
bool Running (Ent g)
{
	const game::Fn thinks[] = {
	    game::Fn (fnum::vr_ag_run1),
	    game::Fn (fnum::vr_ag_run2),
	    game::Fn (fnum::vr_ag_run3),
	    game::Fn (fnum::vr_ag_run4),
	    game::Fn (fnum::vr_ag_run5),
	    game::Fn (fnum::vr_ag_run6),
	    game::Fn (fnum::vr_ag_run7),
	    game::Fn (fnum::vr_ag_run8),
	};
	for (const game::Fn& f : thinks)
	{
		if (g->think == f)
		{
			return true;
		}
	}
	return false;
}

// Nothing else has hold of it: no tug of war, no weapon being picked up or gone for, no stroke under way, no pain.
bool Free (Ent g)
{
	QCPP_VM ();
	if (g->vr_knockdown != 0.0f || g->vr_ag_tug_pl || g->vr_ag_took_at > 0.0f || g->vr_ag_seek || g->vr_ag_act != 0.0f)
	{
		return false;
	}
	if (Running (g))
	{
		return true;
	}
	const game::Fn thinks[] = {
	    game::Fn (fnum::vr_ag_atk2),
	    game::Fn (fnum::vr_ag_atk3),
	    game::Fn (fnum::vr_ag_atk4),
	    game::Fn (fnum::vr_ag_atk5),
	    game::Fn (fnum::vr_ag_atk6),
	    game::Fn (fnum::vr_ag_atk7),
	    game::Fn (fnum::vr_ag_atk8),
	    game::Fn (fnum::vr_ag_atk9),
	    game::Fn (fnum::vr_ag_reload2),
	    game::Fn (fnum::vr_ag_reload3),
	    game::Fn (fnum::vr_ag_reload4),
	    game::Fn (fnum::vr_ag_reload5),
	    game::Fn (fnum::vr_ag_reload6),
	    game::Fn (fnum::vr_ag_reload7),
	    game::Fn (fnum::vr_ag_reload8),
	    game::Fn (fnum::vr_ag_reload9),
	};
	for (const game::Fn& f : thinks)
	{
		if (g->think == f)
		{
			return true;
		}
	}
	return false;
}

// The live grenades about it.
struct Spots
{
	glm::vec3 at[kSpots];
	int n;

	// How far the nearest of them is from `p`.
	float nearest (const glm::vec3& p) const
	{
		float least = 9999.0f;
		for (int i = 0; i < n; i++)
		{
			least = qbi::min_ (least, qbi::vlen (Flat (p - at[i])));
		}
		return least;
	}
};

void FindSpots (Ent g, Spots& spots)
{
	spots.n = 0;
	RadiusList near (g->origin, 340.0f);
	for (int e = near.next (); e && spots.n < kSpots; e = near.next ())
	{
		if (LiveGrenade (Ent (e)))
		{
			spots.at[spots.n++] = RestOf (Ent (e), g);
		}
	}
}

bool Dry (Ent g, const glm::vec3& at)
{
	QCPP_VM ();
	const auto safe = [] (const glm::vec3& p)
	{
		const float c = bi::pointcontents (p);
		return c != qk::CONTENT_LAVA && c != qk::CONTENT_SLIME;
	};
	if (!safe (at + glm::vec3 (0.0f, 0.0f, g->mins.z + 2.0f)))
	{
		return false;
	}
	// Trace down to the actual floor so stepping down into recessed lava/slime is caught.
	bi::traceline (at + glm::vec3 (0.0f, 0.0f, g->mins.z + kStep),
	               at + glm::vec3 (0.0f, 0.0f, g->mins.z - kStep - 2.0f),
	               1.0f,
	               g);
	return safe (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 2.0f));
}

// The best way `dist` units off: `base` (one unit long) or to either side of it, furthest from every blast. Its traces:
// 3 a way looked at, or as many as its floor takes (VR_FA_Goes).
bool PickWay (Ent g, const Spots& spots, const glm::vec3& base, float dist, bool roll, glm::vec3& way)
{
	constexpr float turns[] = {0.0f, 35.0f, -35.0f, 70.0f, -70.0f, 105.0f, -105.0f};
	constexpr int count = sizeof turns / sizeof turns[0];
	float score[count];
	for (int i = 0; i < count; i++)
	{
		const glm::vec3 to = g->origin + Turned (base, turns[i]) * dist;
		score[i] = qbi::min_ (spots.nearest (to), kBlast + kClear) - qbi::fabs (turns[i]) * 0.3f;
	}
	const int most = roll ? kTries : kTriesAside;
	for (int tries = 0; tries < most; tries++)
	{
		int best = 0;
		for (int i = 1; i < count; i++)
		{
			best = score[i] > score[best] ? i : best;
		}
		way = Turned (base, turns[best]);
		const glm::vec3 to = way * (dist + 4.0f);
		// (a roll wants an even floor or a gentle slope, a step aside takes a stair too)
		const bool goes = qc::VR_FA_Goes (g, way, dist + 4.0f, -1.0f) ||
		                  (!roll && qc::VR_FA_Level (g, g->origin + to, kStep));
		if (goes && Dry (g, g->origin + to * 0.5f) && Dry (g, g->origin + to))
		{
			return true;
		}
		score[best] = -9999.0f;
	}
	return false;
}

// Its shot or its reload broken off, as by pain, and none begun for `seconds`.
void BreakOff (Ent g, float seconds)
{
	QCPP_VM ();
	qc::VR_ADGun_MonsterStreamEnd (g, g->vr_ag_wid, 0.0f);
	g.set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	g.set (&qfields::think, game::Fn (fnum::vr_ag_run1));
	g.set (&qfields::nextthink, G->time + 0.1f);
	g.set (&qfields::attack_finished, qbi::max_ (g->attack_finished, G->time + seconds));
}

// Off it goes.
void Go (Ent g, bool roll, const glm::vec3& way, float dist, float takes, float rest)
{
	QCPP_VM ();
	qc::VR_FA_End (g);
	BreakOff (g, takes + 0.25f);
	qc::VR_FA_Begin (g, roll ? foeai::roll : foeai::sidestep, takes);
	qc::VR_FA_Glide (g, way, dist / (takes * kGlideShare), takes * kGlideShare);
	if (roll)
	{
		g.set (&qfields::vr_fa_roll_at, G->time);
		g.set (&qfields::vr_fa_roll_for, takes);
		g.set (&qfields::vr_fa_roll_yaw, bi::vectoyaw (way));
	}
	const Ent t = g->vr_fa_ev_from;
	Forget (g, takes + rest * (0.8f + 0.4f * qbi::random ()));
	g.set (&qfields::vr_fa_ev_from, t); // (VR_FA_EvadeStep: it doesn't walk back to it)
}

// What it has noticed is still there, its reaction time over: out of its way, if there is a way.
void Act (Ent g)
{
	QCPP_VM ();
	const Ent t = g->vr_fa_ev_from;
	const bool rocket = t && Rocket (t);
	if (!t || t->vr_fa_ev_luck == 0.0f || (rocket ? qbi::vlen (t->velocity) < 100.0f : !LiveGrenade (t)))
	{
		Forget (g, 0.0f);
		return;
	}
	const bool elite = qc::VR_FA_Elite (g);
	const float faster = elite ? qbi::max_ (0.3f, qvr::vr_foeai_evade_elite_speed.value) : 1.0f;
	const float rollFor = qbi::max_ (0.2f, qvr::vr_foeai_roll_time.value) / faster;
	const float sideFor = qbi::max_ (0.1f, qvr::vr_foeai_evade_side_time.value) / faster;
	bool roll;
	glm::vec3 base;
	if (rocket)
	{
		const float speed = qbi::vlen (t->velocity);
		const glm::vec3 dir = t->velocity / speed;
		const glm::vec3 to = g->origin - t->origin;
		const float along = qdot (to, dir);
		const glm::vec3 off = Flat (to - dir * along);
		const float miss = qbi::vlen (off);
		if (along < 0.0f || miss > qvr::vr_foeai_evade_near.value)
		{
			Forget (g, 0.0f); // (past it, or it has walked out of its way)
			return;
		}
		// (across its way, to the side it is on already)
		const glm::vec3 left = qbi::normalize (glm::vec3 (0.0f - dir.y, dir.x, 0.0f));
		base = miss > 1.0f ? left * (qdot (off, left) < 0.0f ? -1.0f : 1.0f) : left * (g->lefty != 0.0f ? 1.0f : -1.0f);
		roll = miss < kDirect && along / speed > rollFor * kRollFrom;
	}
	else
	{
		const glm::vec3 at = RestOf (t, g);
		const glm::vec3 off = Flat (g->origin - at);
		const float far = qbi::vlen (off);
		if (!InReach (t, at, g))
		{
			Forget (g, 0.0f); // (it has gone by, or not come yet, or it has run far enough)
			g.set (&qfields::vr_fa_ev_from, t);
			return;
		}
		const float left = t->vr_gren_fuse - G->time;
		const float runs = (kBlast + kClear - far) / (kPace * qbi::max_ (0.5f, qvr::vr_foeai_evade_run.value));
		if (!Ogre (g) && left > runs + qvr::vr_foeai_evade_run_spare.value && qbi::vlen (Flat (t->velocity)) < kFlying)
		{
			// (time enough to run out of its reach: VR_FA_EvadeStep, once its shot is broken off)
			if (!Running (g) && Free (g))
			{
				BreakOff (g, runs + 0.25f);
			}
			return;
		}
		const glm::vec3 v = Flat (t->velocity);
		if (far > 8.0f)
		{
			base = off / far;
		}
		else if (qbi::vlen (v) > kFlying) // (straight at it: to one side)
		{
			base = qbi::normalize (glm::vec3 (0.0f - v.y, v.x, 0.0f)) * (g->lefty != 0.0f ? 1.0f : -1.0f);
		}
		else
		{
			base = qbi::normalize (Flat (g->origin - g->enemy->origin));
		}
		roll = true;
	}
	if (!Free (g))
	{
		return;
	}
	Spots spots;
	FindSpots (g, spots);
	glm::vec3 way;
	if (Ogre (g))
	{
		if (PickWay (g, spots, base, qvr::vr_foeai_evade_ogre_side.value, false, way))
		{
			Go (g, false, way, qvr::vr_foeai_evade_ogre_side.value, sideFor * 1.6f, qvr::vr_foeai_evade_ogre_rest.value);
			qc::VR_AG_Log (QS ("foeai: an ogre steps off a grenade"));
			return;
		}
		qc::VR_AG_Log (QS ("foeai: nowhere to go from a blast"));
		Forget (g, 1.0f);
		return;
	}
	const float rest = qvr::vr_foeai_evade_rest.value *
	                   (elite ? qbi::max_ (0.0f, qvr::vr_foeai_evade_elite_rest.value) : 1.0f);
	if (roll && PickWay (g, spots, base, qvr::vr_foeai_evade_roll.value, true, way))
	{
		Go (g, true, way, qvr::vr_foeai_evade_roll.value, rollFor, rest);
		qc::VR_AG_Log (rocket ? QS ("foeai: rolls out of a rocket's way") : QS ("foeai: rolls off a grenade"));
		return;
	}
	if (PickWay (g, spots, base, qvr::vr_foeai_evade_side.value, false, way))
	{
		Go (g, false, way, qvr::vr_foeai_evade_side.value, sideFor, rest);
		qc::VR_AG_Log (rocket ? QS ("foeai: lunges out of a rocket's way") : QS ("foeai: lunges off a grenade"));
		return;
	}
	qc::VR_AG_Log (QS ("foeai: nowhere to go from a blast"));
	Forget (g, 0.6f);
}
} // namespace

namespace qc
{

// A live grenade's tick (VR_Grenade_Think), none holding it.
void VR_FA_GrenadeLive (Ent t)
{
	QCPP_VM ();
	if (G->time < t->vr_fa_ev_tell || !qc::VR_FA_On (qvr::vr_foeai_evade.value) || !LiveGrenade (t))
	{
		return;
	}
	t.set (&qfields::vr_fa_ev_tell, G->time + 0.1f);
	if (t->vr_fa_ev_luck == 0.0f)
	{
		t.set (&qfields::vr_fa_ev_luck, 0.001f + qbi::random ());
	}
	const glm::vec3 fly = Flat (t->velocity);
	const float ahead = qbi::vlen (fly) < kFlying ? 0.0f : kFlight * 0.5f;
	const Ent thrower = t->owner ? t->owner : t->vr_gren_thrower;
	const bool monsters = thrower && ((int)thrower->flags & (int)qk::FL_MONSTER) != 0;
	RadiusList near (t->origin + fly * ahead, qbi::vlen (fly) * ahead + kBlast + 80.0f);
	for (int e = near.next (); e; e = near.next ())
	{
		const Ent g (e);
		if (!Open (g) || (thrower == g && G->time - t->vr_gren_made < kOwn))
		{
			continue;
		}
		const glm::vec3 at = RestOf (t, g);
		if (!InReach (t, at, g))
		{
			continue;
		}
		if (Ogre (g))
		{
			// (its own side's volley is its daily bread; yours, if it would really hurt)
			const float hurt = kBlastDamage - 0.5f * qbi::vlen (g->origin - at);
			if (monsters || hurt < g->health * qvr::vr_foeai_evade_ogre_hurt.value)
			{
				continue;
			}
		}
		Notice (t, g, 0.0f, t->vr_gren_fuse - G->time);
	}
}

Ent VR_FA_GrenadeNear (const glm::vec3& at, float reach)
{
	QCPP_VM ();
	RadiusList near (at, reach);
	for (int e = near.next (); e; e = near.next ())
	{
		if (LiveGrenade (Ent (e)))
		{
			return Ent (e);
		}
	}
	return G->world;
}

void VR_FA_WalkOff (Ent g, const glm::vec3& from, float step)
{
	QCPP_VM ();
	const float yaw = bi::vectoyaw (g->origin - from);
	g.set (&qfields::ideal_yaw, yaw);
	bi::ChangeYaw ();
	const float side = g->lefty != 0.0f ? 1.0f : -1.0f;
	constexpr float turns[] = {0.0f, 60.0f, -60.0f, 95.0f, -95.0f};
	constexpr float ahead = 20.0f; // units it looks at, at least: its box's edge
	for (const float turn : turns)
	{
		const float a = (yaw + turn * side) * 0.0174532925f;
		const glm::vec3 to = g->origin + glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f) * qbi::max_ (ahead, step);
		if (Dry (g, to) && qc::VR_AG_Walk (g, yaw + turn * side, step) != 0.0f)
		{
			return;
		}
	}
}

// A rocket just fired: those near its way.
void VR_FA_RocketFlies (Ent t)
{
	QCPP_VM ();
	const float speed = qbi::vlen (t->velocity);
	if (speed < 100.0f || !qc::VR_FA_On (qvr::vr_foeai_evade.value))
	{
		return;
	}
	t.set (&qfields::vr_fa_ev_luck, 0.001f + qbi::random ());
	const glm::vec3 from = t->origin, dir = t->velocity / speed;
	bi::traceline (from, from + dir * kRocketFar, 1.0f, t);
	const float len = G->trace_fraction * kRocketFar;
	const float wide = qbi::max_ (kDirect, qvr::vr_foeai_evade_near.value);
	const float before = qbi::max_ (0.2f, qvr::vr_foeai_roll_time.value) * 0.8f; // (begun as late as this before it is there)
	RadiusList near (from + dir * (len * 0.5f), len * 0.5f + wide);
	for (int e = near.next (); e; e = near.next ())
	{
		const Ent g (e);
		if (!Open (g) || Ogre (g) || t->owner == g)
		{
			continue;
		}
		const glm::vec3 to = g->origin - from;
		const float along = qbi::min_ (qdot (to, dir), len);
		if (along < kRocketNear || qbi::vlen (to - dir * along) > wide)
		{
			continue;
		}
		const float there = along / speed;
		// (an elite is quicker off the spot: it may leave as much later)
		const float last = qc::VR_FA_Elite (g) ? 0.12f / qbi::max_ (1.0f, qvr::vr_foeai_evade_elite_speed.value) : 0.12f;
		Notice (t, g, there - before, there - last);
	}
}

void VR_FA_EvadeWatch (Ent g)
{
	QCPP_VM ();
	if (qvr::vr_foeai.value <= 0.0f || g->health <= 0.0f || g->vr_knockdown != 0.0f || !g->enemy)
	{
		Forget (g, 0.0f);
		return;
	}
	if (G->time >= g->vr_fa_ev_at && qvr::vr_foeai_show.value == 0.0f)
	{
		Act (g);
	}
}

bool VR_FA_EvadeStep (Ent self, float d)
{
	QCPP_VM ();
	const int act = (int)self->vr_fa_act;
	if (act == foeai::roll || act == foeai::sidestep)
	{
		// (its gun on you as it goes)
		self.set (&qfields::ideal_yaw, bi::vectoyaw (self->enemy->origin - self->origin));
		bi::ChangeYaw ();
		self.set (&qfields::frame, qc::VR_AM_StandFrame (self, qbi::floor (G->time * 10.0f)));
		return true;
	}
	const Ent t = self->vr_fa_ev_from;
	if (self->vr_fa_ev_at == 0.0f && act == foeai::none && t && !Rocket (t) && LiveGrenade (t) &&
	    qbi::vlen (Flat (t->velocity)) < kFlying && InReach (t, RestOf (t, self), self, 30.0f))
	{
		// (off it, its way back to you past it: it waits for the blast)
		self.set (&qfields::ideal_yaw, bi::vectoyaw (self->enemy->origin - self->origin));
		bi::ChangeYaw ();
		self.set (&qfields::frame, qc::VR_AM_StandFrame (self, qbi::floor (G->time * 10.0f)));
		return true;
	}
	if (self->vr_fa_ev_at == 0.0f || G->time < self->vr_fa_ev_at || Ogre (self) || !t || Rocket (t) ||
	    !LiveGrenade (t) || qbi::vlen (Flat (t->velocity)) >= kFlying)
	{
		return false;
	}
	// its fuse long yet: it runs, and rolls the last of it if it must
	if (self->vr_fa_act != 0.0f)
	{
		qc::VR_FA_End (self);
		self.set (&qfields::vr_fa_cv_off, t->vr_gren_fuse); // (out of cover: off it all the way, VR_FA_CoverStep)
	}
	qc::VR_FA_Stand (self);
	self.set (&qfields::attack_finished, qbi::max_ (self->attack_finished, G->time + 0.25f)); // (no shot meanwhile)
	qc::VR_AG_Log (QS ("foeai: runs from a grenade"));
	qc::VR_FA_WalkOff (self, RestOf (t, self), d * qbi::max_ (0.5f, qvr::vr_foeai_evade_run.value));
	return true;
}

void VR_FA_EvadeFrame (Ent g)
{
	QCPP_VM ();
	const float takes = qbi::max_ (0.05f, g->vr_fa_act_till - g->vr_fa_act_at);
	const float gone = (G->time - g->vr_fa_act_at) / takes;
	if (qc::VR_FA_GlideFrame (g) == foeai::Glide::blocked)
	{
		// (somebody stepped in, a crater's rim: a little to one side, then to the other, of the way it was going)
		const int frames = (int)qbi::floor (G->time * 60.0f);
		const glm::vec3 way = Turned (g->vr_fa_way, (frames & 1) != 0 ? 30.0f : -30.0f);
		const game::SelfScope scope (g);
		bi::walkmove (bi::vectoyaw (way), g->vr_fa_speed * qbi::min_ (0.1f, G->frametime));
	}
	if (gone >= 1.0f)
	{
		qc::VR_FA_End (g);
		return;
	}
	if (g->vr_fa_act == (float)foeai::roll)
	{
		return; // (its shape: agstance::rollShape)
	}
	const float a = g->angles.y * 0.0174532925f;
	const float left = g->vr_fa_way.y * qbi::cos (a) - g->vr_fa_way.x * qbi::sin (a);
	const bool out = gone < 0.65f;
	g.set (&qfields::vr_fa_lunge, out ? 1.0f : 0.0f);
	g.set (&qfields::vr_fa_lean, out ? left * 0.7f : 0.0f);
}

} // namespace qc
