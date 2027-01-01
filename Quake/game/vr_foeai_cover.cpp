// vr_foeai_cover.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): behind cover. An armed humanoid with a gun looks for
// something near it that hides it from you, goes there, comes out of it to fire and goes back to reload.
//
// The search (SearchStep): a stage at each step of its run, so that no step traces more than a few lines: a prop near
// it, or what your sight meets beside it (a pillar, a wall's corner, a low wall), its shadow's edge, then the spot
// judged: room to stand, hidden when crouched, a place to fire from (over the top standing, or round the edge leaning),
// a way there on the navmesh. In its cover (HoldStep): down, out for its shots, down; your sight's line to its chest free
// while it is down drives it out.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "gview/vr_foeai_cover.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "../vr/vr_nav.hpp"

namespace
{
using game::Ent;
namespace bi = game::bi;

// .vr_fa_cv_how: how it fires from its spot; .vr_fa_cv_phase: what it is at there; .vr_fa_cv_find: what it looks for.
enum How : int
{
	nowhere = 0,
	over = 1, // up, over the top
	right = 2, // leaning out to its right
	left = 3,
};
enum Phase : int
{
	down = 0,
	out = 1,
};
enum Find : int
{
	nothing = 0,
	cover = 1,
	otherSide = 2, // of the cover it is in
};
// The search's stages (.vr_fa_cv_stage).
enum Stage : int
{
	prop = 0, // the next nearest prop
	ahead = 1, // the next places beside it: out of your sight?
	edge = 2, // where that shadow begins
	judge = 3, // the spot found
};

constexpr float kThink = 2.2f; // s between its thoughts of cover, about
constexpr float kFar = 1200.0f; // units: you further than this, no need of it
constexpr float kNearest = 180.0f; // its spot no nearer to you
constexpr int kWays = 17; // places beside it looked at
constexpr float kOnTheWay = 2.5f; // s it may be on its way
constexpr float kGunRight = 2.0f; // ... and to its right
constexpr float kMuzzle = 22.0f; // units its muzzle is ahead of its chest, about
constexpr float kApart = 60.0f; // units between two spots
constexpr float kOutFor = 1.7f; // s it stays out without a shot
constexpr float kDriven = 0.4f; // s in your sight, down in its cover, before it gives it up
constexpr float kStep = 18.0f;
constexpr float kBlocked = 12.0f; // steps to one side on its way, at most
constexpr float kGrenade = 170.0f; // units: a live grenade this near, no cover there
constexpr float kGoodEnough = 260.0f; // a spot of this score ends the search

glm::vec3 Flat (glm::vec3 v)
{
	v.z = 0.0f;
	return v;
}

glm::vec3 Left (const glm::vec3& f)
{
	return {-f.y, f.x, 0.0f};
}

glm::vec3 FoeEye (Ent foe)
{
	return foe->origin + qc::VR_SightOfs (foe);
}

// Where its gun is held, and its chest is, for a humanoid standing at `at` with `eye` ahead of it.
glm::vec3 HeldAt (Ent g, const glm::vec3& at, const glm::vec3& eye, float crouch, float lean)
{
	const glm::vec3 f = qbi::normalize (Flat (eye - at));
	const glm::vec3 h = qc::VR_FA_Held (g, crouch, lean);
	return at + f * h.x + Left (f) * h.y + glm::vec3 (0.0f, 0.0f, h.z);
}

// You don't see the chest of `g` crouched at `at`: something that stops a shot is between, not a friend of its, nothing
// that would blow up. (trace_endpos: where your sight's line ends.)
bool Hides (Ent g, const glm::vec3& at, const glm::vec3& eye, float lean)
{
	QCPP_VM ();
	const glm::vec3 chest = HeldAt (g, at, eye, 1.0f, lean);
	glm::vec3 from = eye;
	Ent past = g->enemy;
	for (int i = 0; i < 3; i++)
	{
		bi::traceline (from, chest, 0.0f, past);
		if (G->trace_fraction >= 1.0f || G->trace_ent == g)
		{
			return false;
		}
		const Ent by = G->trace_ent;
		if (!by || ((int)by->flags & ((int)qk::FL_MONSTER | (int)qk::FL_CLIENT)) == 0)
		{
			return !by || qc::VR_Prop_Metal (by) == 0.0f;
		}
		from = G->trace_endpos; // (a friend between: behind it)
		past = by;
	}
	return false;
}

// A gun held at `held` has its line to you.
bool Reaches (Ent g, const glm::vec3& held, const glm::vec3& eye)
{
	QCPP_VM ();
	bi::traceline (held + qbi::normalize (eye - held) * kMuzzle, eye, 0.0f, g);
	return G->trace_startsolid == 0.0f && (G->trace_fraction >= 1.0f || G->trace_ent == g->enemy);
}

// Its gun's line to you from `at`, in a stance.
bool FiresFrom (Ent g, const glm::vec3& at, const glm::vec3& eye, float crouch, float lean)
{
	const glm::vec3 right = -Left (qbi::normalize (Flat (eye - at)));
	return Reaches (g, HeldAt (g, at, eye, crouch, lean) + right * kGunRight, eye);
}

// How far inside an edge it stands, to lean its gun clear of it standing (`side` 1: out to its left).
float Inset (Ent g, float side)
{
	const float out = qbi::fabs (qc::VR_FA_Held (g, 0.0f, side).y) - side * kGunRight;
	return qbi::max_ (0.0f, out - qvr::vr_foeai_cover_clear.value);
}

// Half its box along `n`.
float HalfAlong (Ent g, const glm::vec3& n)
{
	return g->maxs.x * qbi::fabs (n.x) + g->maxs.y * qbi::fabs (n.y);
}

float LeanOf (int how)
{
	return how == How::left ? 1.0f : how == How::right ? -1.0f : 0.0f;
}

void StartSearch (Ent g, Find what)
{
	g.set (&qfields::vr_fa_cv_find, (float)what);
	g.set (&qfields::vr_fa_cv_how_best, 0.0f);
	g.set (&qfields::vr_fa_cv_score, 99999.0f);
	g.set (&qfields::vr_fa_cv_far, 0.0f);
	g.set (&qfields::vr_fa_cv_ways, (float)kWays);
	g.set (&qfields::vr_fa_cv_yaw, qbi::random () * 360.0f);
	g.set (&qfields::vr_fa_cv_stage, (float)Stage::prop);
}

// The next nearest prop it could hide behind: a low one's middle, a tall one's edge. No trace.
void LookAtProp (Ent g, const glm::vec3& eye)
{
	QCPP_VM ();
	const float reach = qvr::vr_foeai_cover_reach.value;
	const float feet = g->origin.z + g->mins.z;
	const float last = g->vr_fa_cv_far > 0.0f ? g->vr_fa_cv_far + 15.0f : 0.0f; // (it has moved since)
	Ent best = G->world;
	float nearest = reach;
	RadiusList near (g->origin, reach);
	for (int i = near.next (); i; i = near.next ())
	{
		const Ent e (i);
		const float d = qbi::vlen (Flat ((e->absmin + e->absmax) * 0.5f - g->origin));
		if (d <= last || d >= nearest || qc::VR_AI_IsSolidProp (e) == 0.0f || qc::VR_Prop_Metal (e) != 0.0f ||
		    e->absmax.z < feet + 28.0f || e->absmin.z > feet + 16.0f || e->absmax.x - e->absmin.x < 20.0f ||
		    e->absmax.y - e->absmin.y < 20.0f || qbi::vlen (e->velocity) > 20.0f)
		{
			continue;
		}
		best = e;
		nearest = d;
	}
	if (!best)
	{
		g.set (&qfields::vr_fa_cv_far, -1.0f);
		g.set (&qfields::vr_fa_cv_stage, (float)Stage::ahead);
		return;
	}
	g.set (&qfields::vr_fa_cv_far, nearest);
	const glm::vec3 middle = (best->absmin + best->absmax) * 0.5f;
	const glm::vec3 half = (best->absmax - best->absmin) * 0.5f;
	const glm::vec3 way = qbi::normalize (Flat (middle - eye));
	const float behind = half.x * qbi::fabs (way.x) + half.y * qbi::fabs (way.y) + HalfAlong (g, way) + 5.0f;
	glm::vec3 spot = middle + way * behind;
	const float standing = g->origin.z + qc::VR_FA_Held (g, 0.0f, 0.0f).z;
	float side = 0.0f;
	if (best->absmax.z > standing - 3.0f)
	{
		// (a tall one, or one on top of another: from the edge nearer to it)
		const glm::vec3 l = Left (-way);
		side = qdot (g->origin - middle, l) > 0.0f ? 1.0f : -1.0f;
		const float wide = half.x * qbi::fabs (l.x) + half.y * qbi::fabs (l.y);
		spot = spot + l * (side * qbi::max_ (0.0f, wide * 1.06f - Inset (g, side)));
	}
	spot.z = g->origin.z;
	g.set (&qfields::vr_fa_cv_a, spot);
	g.set (&qfields::vr_fa_cv_side, side);
	g.set (&qfields::vr_fa_cv_stage, (float)Stage::judge);
}

// How far it is to `to` on the navmesh, and its first corner; -1: no way, or not quite there. No trace.
float WayTo (Ent g, const glm::vec3& to, glm::vec3& corner, glm::vec3& end)
{
	constexpr int most = 8;
	qvr::nav::PathCorner c[most];
	bool partial = false;
	const glm::vec3 feet (0.0f, 0.0f, g->mins.z);
	const int n = qvr::nav::followPath (g.ed (), g->origin + feet, to + feet, c, most, partial);
	if (n < 0)
	{
		corner = end = to; // (no navmesh: straight there)
		return qbi::vlen (Flat (to - g->origin));
	}
	if (n < 1 || partial)
	{
		return -1.0f;
	}
	float far = 0.0f;
	glm::vec3 was = g->origin;
	for (int i = 0; i < n; i++)
	{
		if (c[i].link != qvr::nav::LinkKind::none)
		{
			return -1.0f;
		}
		far += qbi::vlen (Flat (c[i].at - was));
		was = c[i].at;
	}
	end = c[n - 1].at - feet;
	corner = n > 1 ? c[1].at : end;
	const float missed = qbi::vlen (Flat (to - end));
	return missed > 14.0f || (n == most && missed > 2.0f) ? -1.0f : far + missed;
}

// What your sight meets on its way to the next few places beside it and behind it: their shadow, and a place in your
// sight beside that. At most 3 traces, and 4 in the step that finds one.
void LookAhead (Ent g, const glm::vec3& eye)
{
	QCPP_VM ();
	const glm::vec3 way = qbi::normalize (Flat (g->origin - eye));
	const glm::vec3 l = Left (way);
	const float dist = qbi::max_ (1.0f, qbi::vlen (Flat (g->origin - eye)));
	constexpr float apart = 40.0f;
	constexpr float deeper = 110.0f;
	const float reach = qvr::vr_foeai_cover_reach.value;
	for (int i = 0; i < 3 && g->vr_fa_cv_ways > 0.0f; i++)
	{
		// (from its own line outwards, to either side in turn)
		const int n = kWays - (int)g->vr_fa_cv_ways;
		g.set (&qfields::vr_fa_cv_ways, g->vr_fa_cv_ways - 1.0f);
		const float out = ((float)((n + 1) / 2) + g->vr_fa_cv_yaw / 720.0f) * ((n & 1) == 0 ? apart : -apart);
		// (a turn about you, not a step aside: what is off to one side and nearer to you counts too)
		const float turn = qbi::max_ (-1.4f, qbi::min_ (out / dist, 1.4f));
		const glm::vec3 to = way * qbi::cos (turn) + l * qbi::sin (turn);
		const glm::vec3 you (eye.x, eye.y, g->origin.z);
		glm::vec3 at = you + to * (dist + deeper);
		if (bi::pointcontents (at) == qk::CONTENT_SOLID)
		{
			at = you + to * dist;
			if (bi::pointcontents (at) == qk::CONTENT_SOLID)
			{
				continue;
			}
		}
		const glm::vec3 chest = HeldAt (g, at, eye, 1.0f, 0.0f);
		bi::traceline (chest, eye, 0.0f, g);
		const Ent by = G->trace_ent;
		if (G->trace_fraction >= 1.0f || G->trace_startsolid != 0.0f || by == g->enemy ||
		    (by && (((int)by->flags & (int)qk::FL_MONSTER) != 0 || qc::VR_Prop_Metal (by) != 0.0f)))
		{
			continue;
		}
		const glm::vec3 behind = Flat (G->trace_endpos) + to * (g->maxs.x + 8.0f);
		const glm::vec3 dark (behind.x, behind.y, g->origin.z);
		glm::vec3 corner (0.0f), end (0.0f);
		if (qbi::vlen (dark - g->origin) > reach || WayTo (g, dark, corner, end) < 0.0f)
		{
			continue;
		}
		// (the nearer edge first)
		const glm::vec3 home = Left (to) * (out > 0.0f ? -apart : apart);
		g.set (&qfields::vr_fa_cv_b, dark);
		g.set (&qfields::vr_fa_cv_stage, (float)Stage::edge);
		glm::vec3 inner = dark, outer = dark;
		for (int k = 1; k <= 2; k++)
		{
			for (int j = 0; j < 2; j++)
			{
				glm::vec3& was = j == 0 ? inner : outer;
				const glm::vec3 next = dark + home * (j == 0 ? (float)k : -(float)k);
				if (!Hides (g, next, eye, 0.0f))
				{
					g.set (&qfields::vr_fa_cv_a, next);
					g.set (&qfields::vr_fa_cv_b, was);
					return;
				}
				was = next;
			}
		}
		// (a wide one: over the top, if it is low)
		g.set (&qfields::vr_fa_cv_a, dark);
		g.set (&qfields::vr_fa_cv_side, 0.0f);
		g.set (&qfields::vr_fa_cv_stage, (float)Stage::judge);
		return;
	}
}

// Between `a`, in your sight, and `b`, not: the shadow's edge, and the spot close behind what throws it. 6 traces.
void FindEdge (Ent g, const glm::vec3& eye)
{
	QCPP_VM ();
	g.set (&qfields::vr_fa_cv_stage, (float)Stage::ahead);
	glm::vec3 lit = g->vr_fa_cv_a, dark = g->vr_fa_cv_b;
	for (int i = 0; i < 5; i++)
	{
		const glm::vec3 mid = (lit + dark) * 0.5f;
		(Hides (g, mid, eye, 0.0f) ? dark : lit) = mid;
	}
	const glm::vec3 way = qbi::normalize (Flat (dark - eye));
	// (what throws it, from behind: a little further in, not its side)
	const glm::vec3 deep = Flat (g->vr_fa_cv_b - dark);
	const float in24 = qbi::min_ (24.0f, qbi::vlen (deep));
	const glm::vec3 behindIt = in24 > 0.1f ? dark + qbi::normalize (deep) * in24 : dark;
	const glm::vec3 chest = HeldAt (g, behindIt, eye, 1.0f, 0.0f);
	bi::traceline (chest, eye, 0.0f, g);
	if (G->trace_fraction >= 1.0f || G->trace_startsolid != 0.0f || G->trace_ent == g->enemy)
	{
		return;
	}
	const glm::vec3 face = qbi::normalize (Flat (G->trace_plane_normal));
	const float straight = qdot (face, way);
	float far = qdot (Flat (dark - eye), way);
	if (straight > 0.35f) // (else its side: as far in as the place found)
	{
		const float behind = (HalfAlong (g, face) + 4.0f) / straight;
		far = qbi::min_ (qdot (Flat (G->trace_endpos - eye), face) / straight + behind, far);
	}
	const glm::vec3 in = Flat (g->vr_fa_cv_b - g->vr_fa_cv_a);
	const glm::vec3 across = in - way * qdot (in, way);
	glm::vec3 spot = glm::vec3 (eye.x, eye.y, 0.0f) + way * far;
	float side = 0.0f;
	if (qbi::vlen (across) > 0.08f * qbi::vlen (in))
	{
		const glm::vec3 inward = qbi::normalize (across);
		side = qdot (inward, Left (-way)) > 0.0f ? -1.0f : 1.0f; // (out the way it came in)
		spot = spot + inward * Inset (g, side);
	}
	spot.z = g->origin.z;
	g.set (&qfields::vr_fa_cv_a, spot);
	g.set (&qfields::vr_fa_cv_side, side);
	g.set (&qfields::vr_fa_cv_stage, (float)Stage::judge);
}

// No friend has this spot, or one by it. (Who stands there: the box traced there.)
bool IsFree (Ent g, const glm::vec3& spot)
{
	RadiusList near (spot, 300.0f);
	for (int i = near.next (); i; i = near.next ())
	{
		const Ent e (i);
		if (e == g || ((int)e->flags & (int)qk::FL_MONSTER) == 0 || e->health <= 0.0f)
		{
			continue;
		}
		const int act = (int)e->vr_fa_act;
		const bool has = act == foeai::toCover || act == foeai::inCover;
		if (has && qbi::vlen (Flat (e->vr_fa_cv_spot - spot)) < kApart)
		{
			return false;
		}
	}
	return true;
}

float RunSpeed (Ent g)
{
	return 100.0f * qc::VR_AG_Speed (g) * qbi::max_ (0.2f, qvr::vr_foeai_cover_speed.value);
}

// (vr_agrunt_debug 3: why it holds its fire, out of its cover)
void Held (game::Str why)
{
	QCPP_VM ();
	if (qvr::vr_agrunt_debug.value >= 3.0f)
	{
		qc::VR_AG_Log (bi::sprintf (QS ("foeai: out of cover: %s"), why));
	}
}

// (vr_agrunt_debug 3: what became of each spot)
void Judged (game::Str what, const glm::vec3& spot, float n)
{
	QCPP_VM ();
	if (qvr::vr_agrunt_debug.value >= 3.0f)
	{
		qc::VR_AG_Log (bi::sprintf (QS ("foeai: a spot at %v: %s (%.1f)"), spot, what, n));
	}
}

// The spot found: would it do, and how well? At most 6 traces.
void JudgeSpot (Ent g, const glm::vec3& eye)
{
	QCPP_VM ();
	g.set (&qfields::vr_fa_cv_stage, (float)(g->vr_fa_cv_far >= 0.0f ? Stage::prop : Stage::ahead));
	glm::vec3 spot = g->vr_fa_cv_a;
	const float side = g->vr_fa_cv_side;
	const float far = qbi::vlen (Flat (spot - eye));
	const float now = qbi::vlen (Flat (g->origin - eye));
	glm::vec3 corner (0.0f), end (0.0f);
	if (far < kNearest || far < now * 0.55f)
	{
		Judged (QS ("near you"), spot, far);
		return;
	}
	const float way = WayTo (g, spot, corner, end);
	if (way < 0.0f || way > qbi::min_ (qvr::vr_foeai_cover_reach.value * 1.3f, RunSpeed (g) * kOnTheWay))
	{
		Judged (QS ("no way, or a long one"), spot, way);
		return;
	}
	// (nearer to you costs, on past a long way too; a little of luck: not all of them to the same)
	const float score = way + qbi::max_ (0.0f, now - far) * 0.5f + qbi::random () * 50.0f;
	if (score >= g->vr_fa_cv_score || !IsFree (g, spot) || qc::VR_FA_GrenadeNear (spot, kGrenade))
	{
		Judged (QS ("taken, or further than another"), spot, score);
		return;
	}
	spot.z = end.z;
	const glm::vec3 up (0.0f, 0.0f, kStep);
	const glm::vec3 deeper = qbi::normalize (Flat (spot - eye)) * 16.0f;
	for (int i = 0; i < 3; i++)
	{
		bi::tracebox (spot + up, g->mins, g->maxs, spot - up, 0.0f, g);
		if (G->trace_startsolid == 0.0f)
		{
			break;
		}
		spot = spot + deeper; // (found by its side: in it yet, a little further behind it)
	}
	if (G->trace_startsolid != 0.0f || G->trace_fraction >= 1.0f)
	{
		Judged (QS ("no room"), spot, G->trace_fraction);
		return;
	}
	spot = G->trace_endpos;
	if (!Hides (g, spot, eye, 0.0f))
	{
		Judged (QS ("in your sight"), spot, side);
		return;
	}
	int how = How::nowhere;
	if (side != 0.0f && FiresFrom (g, spot, eye, 0.0f, side))
	{
		how = side > 0.0f ? How::left : How::right;
	}
	else if (FiresFrom (g, spot, eye, 0.0f, 0.0f))
	{
		how = How::over;
	}
	if (how == How::nowhere)
	{
		Judged (QS ("no line to you"), spot, side);
		return;
	}
	Judged (QS ("good"), spot, score);
	g.set (&qfields::vr_fa_cv_best, spot);
	g.set (&qfields::vr_fa_cv_how_best, (float)how);
	g.set (&qfields::vr_fa_cv_score, score);
}

// A stage of its search. True: it is over (.vr_fa_cv_how_best: what it found).
bool SearchStep (Ent g)
{
	const glm::vec3 eye = FoeEye (g->enemy);
	switch ((int)g->vr_fa_cv_stage)
	{
		case Stage::prop:
			LookAtProp (g, eye);
			if (g->vr_fa_cv_stage == (float)Stage::judge)
			{
				JudgeSpot (g, eye); // (no trace so far)
			}
			break;
		case Stage::ahead:
			if (g->vr_fa_cv_ways <= 0.0f || g->vr_fa_cv_score < kGoodEnough)
			{
				g.set (&qfields::vr_fa_cv_find, 0.0f);
				return true;
			}
			LookAhead (g, eye);
			break;
		case Stage::edge:
			FindEdge (g, eye);
			break;
		default:
			JudgeSpot (g, eye);
			break;
	}
	return false;
}

// Of those at the same enemy with a gun, only so many in cover at a time: the others keep at you.
bool MayHide (Ent g)
{
	int all = 1, hidden = 0;
	RadiusList near (g->origin, 1000.0f);
	for (int i = near.next (); i; i = near.next ())
	{
		const Ent e (i);
		if (e == g || e->vr_ag == 0.0f || e->health <= 0.0f || e->enemy != g->enemy || !qc::VR_FA_Shoots (e))
		{
			continue;
		}
		const int act = (int)e->vr_fa_act;
		all++;
		hidden += act == foeai::toCover || act == foeai::inCover ? 1 : 0;
	}
	const float share = qvr::vr_foeai_cover_share.value * qc::VR_AGAI_Skill (0.8f, 1.1f, 1.2f);
	const int most = (int)qbi::max_ (1.0f, qbi::min_ (qbi::floor ((float)all * share + 0.5f), (float)(all - 1)));
	return hidden < most;
}

void GoThere (Ent g)
{
	QCPP_VM ();
	qc::VR_FA_Stand (g);
	qc::VR_FA_Begin (g, foeai::toCover, kOnTheWay + 0.4f);
	g.set (&qfields::vr_fa_cv_spot, g->vr_fa_cv_best);
	g.set (&qfields::vr_fa_cv_how, g->vr_fa_cv_how_best);
	g.set (&qfields::vr_fa_cv_check, 0.0f);
	g.set (&qfields::vr_fa_cv_blocked, 0.0f);
	g.set (&qfields::vr_fa_cv_lit, 0.0f);
}

// Out of its cover, or not to it after all; no thought of another for `rest` seconds.
void Leave (Ent g, float rest, game::Str why)
{
	QCPP_VM ();
	qc::VR_FA_End (g);
	g.set (&qfields::vr_fa_cv_find, 0.0f);
	g.set (&qfields::vr_fa_cv_how_best, 0.0f);
	g.set (&qfields::vr_fa_cv_next, G->time + rest * (0.8f + 0.5f * qbi::random ()) / qc::VR_AGAI_Skill (0.8f, 1.2f, 1.4f));
	qc::VR_AG_Log (why);
}

// Its wait behind it before it comes out.
float NextOut ()
{
	QCPP_VM ();
	const float least = qbi::max_ (0.1f, qvr::vr_foeai_cover_wait.value);
	return G->time + least * (1.0f + qbi::random ()) / qc::VR_AGAI_Skill (0.75f, 1.2f, 1.4f);
}

void GetDown (Ent g)
{
	g.set (&qfields::vr_fa_cv_phase, (float)Phase::down);
	g.set (&qfields::vr_fa_cv_until, NextOut ());
	g.set (&qfields::vr_fa_crouch, 1.0f);
	g.set (&qfields::vr_fa_lean, LeanOf ((int)g->vr_fa_cv_how) * -0.5f);
	g.set (&qfields::vr_fa_cv_lit, 0.0f);
}

void Settle (Ent g)
{
	QCPP_VM ();
	qc::VR_FA_Begin (g, foeai::inCover, 99.0f);
	g.set (&qfields::vr_fa_cv_misses, 0.0f);
	GetDown (g);
	qc::VR_AG_Log (g->vr_fa_cv_how == (float)How::over   ? QS ("foeai: in cover, over the top")
	               : g->vr_fa_cv_how == (float)How::left ? QS ("foeai: in cover, its left side")
	                                                     : QS ("foeai: in cover, its right side"));
}

void StandStill (Ent g, float yaw)
{
	QCPP_VM ();
	g.set (&qfields::ideal_yaw, yaw);
	bi::ChangeYaw ();
	g.set (&qfields::frame, qc::VR_AM_StandFrame (g, qbi::floor (G->time * 10.0f)));
}

// On its way: along the navmesh at a run, its gun on you unless its way leads off from you. At most 1 trace.
void WalkStep (Ent g, float d)
{
	QCPP_VM ();
	const Ent foe = g->enemy;
	const glm::vec3 eye = FoeEye (foe);
	const glm::vec3 spot = g->vr_fa_cv_spot;
	const float left = qbi::vlen (Flat (spot - g->origin));
	if (left < 2.0f)
	{
		if (!g->vr_fa_cv_for)
		{
			g.set (&qfields::vr_fa_cv_for,
			       G->time + qbi::max_ (1.0f, qvr::vr_foeai_cover_for.value) * (0.7f + 0.8f * qbi::random ()));
		}
		Settle (g);
		StandStill (g, bi::vectoyaw (eye - g->origin));
		return;
	}
	if (G->time > g->vr_fa_act_till || qbi::vlen (Flat (eye - spot)) < qvr::vr_foeai_cover_close.value)
	{
		Leave (g, 1.5f, QS ("foeai: not to its cover after all"));
		return;
	}
	if (g->vr_fa_crouch_n > 0.4f)
	{
		StandStill (g, bi::vectoyaw (eye - g->origin)); // (on its feet first)
		return;
	}
	if (G->time >= g->vr_fa_cv_check)
	{
		g.set (&qfields::vr_fa_cv_check, G->time + 0.3f);
		glm::vec3 corner (0.0f), end (0.0f);
		if (qc::VR_FA_GrenadeNear (spot, kGrenade) || (left > 50.0f && !Hides (g, spot, eye, 0.0f)) ||
		    WayTo (g, spot, corner, end) < 0.0f)
		{
			Leave (g, 0.7f, QS ("foeai: its cover is none any more"));
			return;
		}
		g.set (&qfields::vr_fa_cv_a, left < 24.0f ? spot : corner);
	}
	glm::vec3 to = Flat (g->vr_fa_cv_a - g->origin);
	if (qbi::vlen (to) < 4.0f)
	{
		g.set (&qfields::vr_fa_cv_check, 0.0f);
		to = Flat (spot - g->origin);
	}
	const float yaw = bi::vectoyaw (to);
	const bool back = qdot (qbi::normalize (to), qbi::normalize (Flat (eye - g->origin))) < -0.45f && left > 60.0f;
	g.set (&qfields::ideal_yaw, back ? yaw : bi::vectoyaw (eye - g->origin));
	bi::ChangeYaw ();
	const float most = qbi::max_ (d, 6.0f) * qc::VR_AG_Speed (g) * qbi::max_ (0.2f, qvr::vr_foeai_cover_speed.value);
	const float step = qbi::min_ (most, qbi::vlen (to));
	if (bi::walkmove (yaw, step) != 0.0f)
	{
		return;
	}
	if (left < 9.0f)
	{
		g.set (&qfields::vr_fa_cv_spot, g->origin); // (near enough: something is in the way of the last of it)
		return;
	}
	// (round what it hides behind: the navmesh knows nothing of a crate)
	const float hand = g->lefty != 0.0f ? 1.0f : -1.0f;
	constexpr float turns[] = {0.0f, 45.0f, -45.0f, 90.0f, -90.0f};
	g.set (&qfields::vr_fa_cv_blocked, g->vr_fa_cv_blocked + 1.0f);
	constexpr float shares[] = {1.0f, 0.4f};
	for (const float share : shares)
	{
		for (const float turn : turns)
		{
			if (g->vr_fa_cv_blocked <= kBlocked && bi::walkmove (yaw + turn * hand, step * share) != 0.0f)
			{
				return;
			}
		}
	}
	if (left < 30.0f && Hides (g, g->origin, eye, 0.0f))
	{
		g.set (&qfields::vr_fa_cv_spot, g->origin); // (it is behind it, if not quite where it meant to be)
		return;
	}
	Leave (g, 1.0f, QS ("foeai: no way to its cover"));
}

// The other edge of what it is behind, for its next time out: where its shadow ends on that side. At most 3 traces.
void LookRound (Ent g, const glm::vec3& eye)
{
	const glm::vec3 f = qbi::normalize (Flat (eye - g->origin));
	const glm::vec3 inward = Left (f) * -LeanOf ((int)g->vr_fa_cv_how);
	glm::vec3 was = g->origin;
	for (int i = 1; i <= 3; i++)
	{
		const glm::vec3 at = g->origin + inward * (40.0f * (float)i);
		if (!Hides (g, at, eye, 0.0f))
		{
			StartSearch (g, Find::otherSide);
			g.set (&qfields::vr_fa_cv_far, -1.0f);
			g.set (&qfields::vr_fa_cv_ways, 0.0f);
			g.set (&qfields::vr_fa_cv_a, at);
			g.set (&qfields::vr_fa_cv_b, was);
			g.set (&qfields::vr_fa_cv_stage, (float)Stage::edge);
			return;
		}
		was = at;
	}
}

// A live grenade by it that its luck didn't let it dodge (vr_foeai_evade.cpp), or with no dodging at all: out it runs, off it.
bool OffGrenade (Ent g)
{
	QCPP_VM ();
	if (G->time < g->vr_fa_cv_look || g->vr_fa_ev_at != 0.0f)
	{
		return false;
	}
	g.set (&qfields::vr_fa_cv_look, G->time + 0.3f);
	const Ent t = qc::VR_FA_GrenadeNear (g->origin, kGrenade);
	if (!t)
	{
		return false;
	}
	Leave (g, 1.0f, QS ("foeai: out of its cover, a grenade"));
	g.set (&qfields::vr_fa_cv_off, t->vr_gren_fuse);
	return true;
}

// ... its way off it, till it goes off.
bool RunOff (Ent g, float d)
{
	QCPP_VM ();
	if (G->time >= g->vr_fa_cv_off)
	{
		return false;
	}
	const Ent t = qc::VR_FA_GrenadeNear (g->origin, kGrenade + 40.0f);
	if (!t)
	{
		return false;
	}
	qc::VR_FA_WalkOff (g, t->origin, qbi::max_ (d, 6.0f) * qbi::max_ (0.2f, qvr::vr_foeai_cover_speed.value));
	return true;
}

// Behind it: down, out for its shots, down again.
void HoldStep (Ent g)
{
	QCPP_VM ();
	const Ent foe = g->enemy;
	const glm::vec3 eye = FoeEye (foe);
	const int how = (int)g->vr_fa_cv_how;
	if (qbi::vlen (Flat (eye - g->origin)) < qvr::vr_foeai_cover_close.value)
	{
		Leave (g, 2.5f, QS ("foeai: out of its cover, you are close"));
		return;
	}
	if (qbi::vlen (Flat (g->vr_fa_cv_spot - g->origin)) > 20.0f)
	{
		Leave (g, 1.0f, QS ("foeai: pushed out of its cover"));
		return;
	}
	if (OffGrenade (g))
	{
		return;
	}
	if (g->vr_fa_cv_phase == (float)Phase::out)
	{
		const bool ready = qbi::fabs (g->vr_fa_crouch_n - g->vr_fa_crouch) < 0.06f &&
		                   qbi::fabs (g->vr_fa_lean_n - g->vr_fa_lean) < 0.06f;
		const bool fired = g->vr_fa_cv_shots <= 0.0f;
		if (fired || g->vr_fa_cv_reload > 0.0f || G->time > g->vr_fa_cv_until)
		{
			g.set (&qfields::vr_fa_cv_misses, fired || g->vr_fa_cv_reload > 0.0f ? 0.0f : g->vr_fa_cv_misses + 1.0f);
			GetDown (g);
			StandStill (g, bi::vectoyaw (eye - g->origin));
			if (g->vr_fa_cv_misses >= 2.0f)
			{
				Leave (g, 1.5f, QS ("foeai: nothing to fire at from its cover"));
			}
			else if (fired && how != How::over && qbi::random () < qvr::vr_foeai_cover_round.value)
			{
				LookRound (g, eye);
			}
			return;
		}
		if (ready)
		{
			qc::ai_run (0.0f); // (it fires as its run does: VR_FA_CoverAttack, else VR_FA_Hold)
			return;
		}
		StandStill (g, bi::vectoyaw (eye - g->origin));
		return;
	}
	// Down.
	StandStill (g, bi::vectoyaw (eye - g->origin));
	if (G->time >= g->vr_fa_cv_check)
	{
		g.set (&qfields::vr_fa_cv_check, G->time + 0.2f);
		if (g->vr_fa_crouch_n > 0.9f && !Hides (g, g->origin, eye, g->vr_fa_lean_n))
		{
			if (g->vr_fa_cv_lit <= 0.0f)
			{
				g.set (&qfields::vr_fa_cv_lit, G->time);
			}
			else if (G->time - g->vr_fa_cv_lit >= kDriven)
			{
				Leave (g, 0.8f, QS ("foeai: you see it in its cover: out of it"));
				return;
			}
		}
		else
		{
			g.set (&qfields::vr_fa_cv_lit, 0.0f);
		}
	}
	if (g->vr_fa_cv_reload > 0.0f)
	{
		if (g->vr_fa_crouch_n > 0.7f)
		{
			g.set (&qfields::vr_fa_cv_reload, 0.0f);
			g.set (&qfields::vr_fa_cv_until, G->time + 0.3f + 0.5f * qbi::random ());
			qc::VR_AG_Log (QS ("foeai: reloading behind its cover"));
			qc::vr_ag_reload1 (g);
		}
		return;
	}
	if (g->vr_fa_cv_find != 0.0f)
	{
		if (SearchStep (g) && g->vr_fa_cv_how_best != 0.0f)
		{
			qc::VR_AG_Log (QS ("foeai: round to the other side"));
			GoThere (g);
		}
		return;
	}
	if (G->time > g->vr_fa_cv_for)
	{
		Leave (g, qvr::vr_foeai_cover_rest.value, QS ("foeai: out of its cover, at you again"));
		return;
	}
	if (G->time < g->vr_fa_cv_until || G->time < g->attack_finished - 0.3f)
	{
		return;
	}
	if (!Hides (g, g->origin, eye, g->vr_fa_lean_n))
	{
		// (what it was behind is gone, or you are round it: it isn't played out of it again, it gives it up as above)
		g.set (&qfields::vr_fa_cv_lit, g->vr_fa_cv_lit > 0.0f ? g->vr_fa_cv_lit : G->time);
		return;
	}
	g.set (&qfields::vr_fa_cv_phase, (float)Phase::out);
	g.set (&qfields::vr_fa_cv_until, G->time + kOutFor);
	g.set (&qfields::vr_fa_cv_shots, qbi::random () < 0.35f ? 2.0f : 1.0f);
	g.set (&qfields::vr_fa_lean, LeanOf (how));
	// (low as it leans out, if its gun clears the edge so)
	const bool low = how != How::over && qbi::random () >= qvr::vr_foeai_cover_stand.value &&
	                 FiresFrom (g, g->origin, eye, 1.0f, LeanOf (how));
	g.set (&qfields::vr_fa_crouch, low ? 1.0f : 0.0f);
}

// An empty gun and no cover for it: loaded where it is, on one knee with you far enough off.
void ReloadHere (Ent g)
{
	QCPP_VM ();
	g.set (&qfields::vr_fa_cv_reload, 0.0f);
	if (qbi::vlen (Flat (g->enemy->origin - g->origin)) > 320.0f)
	{
		g.set (&qfields::vr_fa_crouch, 1.0f);
		g.set (&qfields::vr_fa_stance_till, G->time + qc::VR_AG_ReloadTime (g) + 0.3f);
		g.set (&qfields::vr_fa_seen, G->time + qc::VR_AG_ReloadTime (g));
	}
	qc::vr_ag_reload1 (g);
}
} // namespace

namespace qc
{

bool VR_FA_CoverStep (Ent self, float d)
{
	QCPP_VM ();
	if (self->vr_fa_act == (float)foeai::toCover)
	{
		WalkStep (self, d);
		return true;
	}
	if (self->vr_fa_act == (float)foeai::inCover)
	{
		HoldStep (self);
		return true;
	}
	if (self->vr_fa_act != 0.0f)
	{
		return false;
	}
	if (self->vr_fa_cv_off > 0.0f)
	{
		if (RunOff (self, d))
		{
			return true;
		}
		self.set (&qfields::vr_fa_cv_off, 0.0f);
	}
	if (self->vr_fa_cv_reload > 0.0f && (!qc::VR_FA_Shoots (self) || qc::VR_AG_Spent (self->vr_ag_prop) == 0.0f))
	{
		self.set (&qfields::vr_fa_cv_reload, 0.0f); // (another gun in its hands meanwhile)
	}
	if (self->vr_fa_cv_reload > 0.0f)
	{
		// (looked for at once, a few stages a step, as it steps back)
		constexpr float patience = 0.7f;
		bool found = false;
		for (int i = 0; i < 3 && !found && self->vr_fa_cv_find != 0.0f; i++)
		{
			found = SearchStep (self);
		}
		if (self->vr_fa_cv_find == 0.0f || G->time - self->vr_fa_cv_reload > patience)
		{
			self.set (&qfields::vr_fa_cv_find, 0.0f);
			if (self->vr_fa_cv_how_best != 0.0f)
			{
				self.set (&qfields::vr_fa_cv_for, 0.0f);
				GoThere (self);
				qc::VR_AG_Log (QS ("foeai: to cover to reload"));
				return true;
			}
			ReloadHere (self);
			return true;
		}
		qc::ai_face (self);
		if (qc::VR_AG_Walk (self, self->angles.y + 180.0f, d * 0.6f) == 0.0f)
		{
			self.set (&qfields::frame, qc::VR_AM_StandFrame (self, qbi::floor (G->time * 10.0f)));
		}
		return true;
	}
	if (self->vr_fa_cv_find != 0.0f)
	{
		if (SearchStep (self) && self->vr_fa_cv_how_best != 0.0f && MayHide (self) && IsFree (self, self->vr_fa_cv_best))
		{
			self.set (&qfields::vr_fa_cv_for, 0.0f);
			GoThere (self);
			qc::VR_AG_Log (QS ("foeai: to cover"));
			return true;
		}
		return false;
	}
	if (G->time < self->vr_fa_cv_next)
	{
		return false;
	}
	const bool first = self->vr_fa_cv_next <= 0.0f;
	self.set (&qfields::vr_fa_cv_next, G->time + (first ? 0.3f * qbi::random () : kThink * (0.7f + 0.6f * qbi::random ())));
	const float far = qbi::vlen (Flat (self->enemy->origin - self->origin));
	if (first || far < kNearest || far > kFar || !qc::VR_FA_On (qvr::vr_foeai_cover.value) ||
	    !qc::VR_FA_Shoots (self) || qc::VR_AG_Rushing (self) || !qc::VR_FA_Chance (qvr::vr_foeai_cover_chance.value) ||
	    qc::visible (self, self->enemy) == 0.0f)
	{
		return false;
	}
	StartSearch (self, Find::cover);
	return false;
}

void VR_FA_CoverFrame (Ent g)
{
	if (g->enemy->health <= 0.0f)
	{
		qc::VR_FA_End (g);
	}
	else if (!qc::VR_FA_Shoots (g))
	{
		// (shot, or knocked by a piece of its crate, out of its hands: up, and after it)
		Leave (g, 1.0f, QS ("foeai: out of its cover, its gun gone"));
	}
}

bool VR_FA_CoverReload (Ent self)
{
	QCPP_VM ();
	if (self->vr_fa_act == (float)foeai::inCover || self->vr_fa_act == (float)foeai::toCover)
	{
		self.set (&qfields::vr_fa_cv_reload, G->time);
		return true;
	}
	if (self->vr_fa_act != 0.0f || !self->enemy || self->enemy->health <= 0.0f ||
	    !qc::VR_FA_On (qvr::vr_foeai_cover_reload.value) || !qc::VR_FA_Shoots (self) ||
	    qbi::vlen (Flat (self->enemy->origin - self->origin)) < qvr::vr_foeai_cover_close.value)
	{
		return false;
	}
	self.set (&qfields::vr_fa_cv_reload, G->time);
	StartSearch (self, Find::cover);
	return true;
}

// Out of its cover, its stance there: it fires, if its gun's line reaches you (VR_AG_Expose) past what it is behind.
float VR_FA_CoverAttack (Ent self, float)
{
	QCPP_VM ();
	if (self->vr_fa_cv_phase != (float)Phase::out || self->vr_fa_cv_shots <= 0.0f || G->time < self->attack_finished ||
	    self->vr_fa_cv_reload > 0.0f || !self->vr_ag_prop)
	{
		return 0.0f;
	}
	const Ent foe = self->enemy;
	// (its gun up as it would be: it carries it lower until it fires; what else of you shows: VR_AG_Expose)
	if (!FiresFrom (self, self->origin, FoeEye (foe), self->vr_fa_crouch_n, self->vr_fa_lean_n) &&
	    (qc::VR_AG_XOn (self, foe) == 0.0f || qc::VR_AG_Expose (self, 1.0f) == 0.0f))
	{
		Held (QS ("no line to you"));
		return 0.0f;
	}
	if (qc::VR_AG_FriendHold (self, qc::weaponmuzzle (self->vr_ag_prop), qc::VR_AG_FriendSpread (self->vr_ag_wid)) != 0.0f)
	{
		return 0.0f;
	}
	self.set (&qfields::vr_fa_cv_shots, self->vr_fa_cv_shots - 1.0f);
	self.set (&qfields::vr_fa_cv_until, G->time + kOutFor + 0.9f);
	const bool native = qc::VR_AGR_NativeAlone (self) != 0.0f;
	QCALLD (self->th_missile);
	if (native)
	{
		qc::VR_AGR_NativeFinished (self);
	}
	else
	{
		qc::VR_AGAI_AttackFinished (self, self->vr_fa_cv_shots > 0.0f ? 0.2f : 1.0f);
	}
	return 1.0f;
}

} // namespace qc
