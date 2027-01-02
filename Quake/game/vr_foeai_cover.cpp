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
constexpr float kNearest = 150.0f; // its spot no nearer to you
constexpr int kWays = 21; // places beside it looked at
constexpr float kOnTheWay = 3.0f; // s it may be on its way
constexpr float kGunRight = 2.0f; // ... and to its right
constexpr float kMuzzle = 22.0f; // units its muzzle is ahead of its chest, about
constexpr float kOtherHand = 70.0f; // units an edge on the other side than its gun counts as further
constexpr float kApart = 90.0f; // units between two spots
constexpr float kStep = 18.0f;
constexpr float kShortOf = 26.0f; // units the navmesh may end before its spot (it keeps off walls)
constexpr float kBlocked = 20.0f; // steps to one side on its way, at most
constexpr float kGrenade = 170.0f; // units: a live grenade this near, no cover there
constexpr float kClimb = 120.0f; // units a slope or a stair takes it up or down to its spot, at most
constexpr int kAtOnce = 6; // stages a step of the search it makes as it finds you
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

// `at`, its feet on the floor there: no trace on a level floor, one on a slope or a stair.
glm::vec3 OnFloor (Ent g, glm::vec3 at)
{
	QCPP_VM ();
	const glm::vec3 feet = at + glm::vec3 (0.0f, 0.0f, g->mins.z);
	if (bi::pointcontents (feet + glm::vec3 (0.0f, 0.0f, 2.0f)) != qk::CONTENT_SOLID &&
	    bi::pointcontents (feet - glm::vec3 (0.0f, 0.0f, 4.0f)) == qk::CONTENT_SOLID)
	{
		return at;
	}
	const glm::vec3 most (0.0f, 0.0f, qbi::min_ (kClimb, kStep + qbi::vlen (Flat (at - g->origin))));
	bi::traceline (feet + most, feet - most, 1.0f, g);
	if (G->trace_fraction < 1.0f)
	{
		at.z = G->trace_endpos.z - g->mins.z;
	}
	return at;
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
		const Ent by = G->trace_ent;
		const bool itself = by == g && qbi::vlen (Flat (g->origin - at)) > 24.0f; // (backing off to there)
		if (G->trace_fraction >= 1.0f || (by == g && !itself))
		{
			return false;
		}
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

// How far inside an edge it stands, to lean its gun clear of it (`side` 1: out to its left).
float Inset (Ent g, float side)
{
	const float out = qbi::fabs (qc::VR_FA_Held (g, 1.0f, side).y) - side * kGunRight; // (low: as it mostly leans)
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
	g.set (&qfields::vr_fa_cv_try, 0.0f);
}

// The floor a prop stands on: where its own feet are, or the map's right under it (up or down a slope or a stair).
float FloorBy (Ent e, float feet)
{
	if (qbi::fabs (e->absmin.z - feet) < 16.0f)
	{
		return feet;
	}
	const glm::vec3 middle = (e->absmin + e->absmax) * 0.5f;
	const bool stands = qbi::fabs (e->absmin.z - feet) < kClimb &&
	                    bi::pointcontents (glm::vec3 (middle.x, middle.y, e->absmin.z - 6.0f)) == qk::CONTENT_SOLID;
	return stands ? e->absmin.z : feet;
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
		    e->absmax.z < FloorBy (e, feet) + 28.0f || e->absmin.z > FloorBy (e, feet) + 16.0f ||
		    e->absmax.x - e->absmin.x < 20.0f || e->absmax.y - e->absmin.y < 20.0f || qbi::vlen (e->velocity) > 20.0f)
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
	const float floor = FloorBy (best, feet);
	const float standing = floor - g->mins.z + qc::VR_FA_Held (g, 0.0f, 0.0f).z;
	float side = 0.0f;
	if (best->absmax.z > standing - 3.0f)
	{
		// (a tall one, or one on top of another: from the edge nearer to it)
		const glm::vec3 l = Left (-way);
		side = qdot (g->origin - middle, l) > 0.0f ? 1.0f : -1.0f;
		const float wide = half.x * qbi::fabs (l.x) + half.y * qbi::fabs (l.y);
		spot = spot + l * (side * qbi::max_ (0.0f, wide * 1.06f - Inset (g, side)));
	}
	spot.z = floor - g->mins.z;
	g.set (&qfields::vr_fa_cv_a, OnFloor (g, spot));
	g.set (&qfields::vr_fa_cv_side, side);
	g.set (&qfields::vr_fa_cv_stage, (float)Stage::judge);
}

// How far it is to `to` on the navmesh, and its first corner; below 0: no way (-1), only over a link (-2), or so far short of
// it (-100 and less). No trace.
float WayTo (Ent g, const glm::vec3& to, glm::vec3& corner, glm::vec3& end)
{
	constexpr int most = 8;
	qvr::nav::PathCorner c[most];
	bool partial = false;
	const glm::vec3 feet (0.0f, 0.0f, g->mins.z);
	const int n = qvr::nav::followPath (g.ed (), g->origin + feet, to + feet, c, most, partial, false);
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
			return -2.0f;
		}
		far += qbi::vlen (Flat (c[i].at - was));
		was = c[i].at;
	}
	end = c[n - 1].at - feet;
	corner = n > 1 ? c[1].at : end;
	const float missed = qbi::vlen (Flat (to - end));
	return missed > kShortOf || (n == most && missed > 2.0f) ? -100.0f - missed : far + missed;
}

// What your sight meets on its way to `at`: something it could be hidden by, and the place close behind that. 1 trace.
bool Shadow (Ent g, const glm::vec3& from, const glm::vec3& eye, const glm::vec3& way, glm::vec3& dark)
{
	QCPP_VM ();
	bi::traceline (from, eye, 0.0f, g);
	const Ent by = G->trace_ent;
	if (G->trace_fraction >= 1.0f || G->trace_startsolid != 0.0f || by == g->enemy ||
	    (by && (((int)by->flags & (int)qk::FL_MONSTER) != 0 || qc::VR_Prop_Metal (by) != 0.0f)))
	{
		return false;
	}
	const glm::vec3 behind = Flat (G->trace_endpos) + way * (g->maxs.x + 8.0f);
	dark = glm::vec3 (behind.x, behind.y, g->origin.z);
	return qbi::vlen (Flat (dark - g->origin)) <= qvr::vr_foeai_cover_reach.value;
}

// What your sight meets on its way to the next few places beside it and behind it: their shadow, and a place in your
// sight beside that. For each the line to its chest far behind, then one to its feet where it is now (what is low). At most
// 5 traces, and 8 in the step that finds one; on a slope or a stair one or two more for each place.
void LookAhead (Ent g, const glm::vec3& eye)
{
	QCPP_VM ();
	const glm::vec3 way = qbi::normalize (Flat (g->origin - eye));
	const glm::vec3 l = Left (way);
	const float dist = qbi::max_ (1.0f, qbi::vlen (Flat (g->origin - eye)));
	constexpr float apart = 40.0f;
	constexpr float depths[] = {240.0f, 110.0f, 0.0f};
	for (int i = 0; i < 2 && g->vr_fa_cv_ways > 0.0f; i++)
	{
		// (from its own line outwards, to either side in turn)
		const int n = kWays - (int)g->vr_fa_cv_ways;
		g.set (&qfields::vr_fa_cv_ways, g->vr_fa_cv_ways - 1.0f);
		const float out = ((float)((n + 1) / 2) + g->vr_fa_cv_yaw / 720.0f) * ((n & 1) == 0 ? apart : -apart);
		// (a turn about you, not a step aside: what is off to one side and nearer to you counts too)
		// (so far apart a little behind it, not where it stands: no pillar there slips between two of them)
		constexpr float behind = 150.0f;
		const float turn = qbi::max_ (-1.4f, qbi::min_ (out / (dist + behind), 1.4f));
		const glm::vec3 to = way * qbi::cos (turn) + l * qbi::sin (turn);
		const glm::vec3 you (eye.x, eye.y, g->origin.z);
		glm::vec3 dark (0.0f);
		bool found = false;
		for (const float deeper : depths)
		{
			const glm::vec3 at = OnFloor (g, you + to * (dist + deeper));
			if (bi::pointcontents (at) != qk::CONTENT_SOLID)
			{
				found = Shadow (g, HeldAt (g, at, eye, 1.0f, 0.0f), eye, to, dark);
				break;
			}
		}
		if (!found)
		{
			const glm::vec3 feet = you + to * dist + glm::vec3 (0.0f, 0.0f, g->mins.z + 6.0f);
			found = bi::pointcontents (feet) != qk::CONTENT_SOLID && Shadow (g, feet, eye, to, dark) &&
			        Hides (g, dark, eye, 0.0f);
		}
		glm::vec3 corner (0.0f), end (0.0f);
		dark = found ? OnFloor (g, dark) : dark;
		if (!found || WayTo (g, dark, corner, end) < 0.0f)
		{
			continue;
		}
		// (the nearer edge first)
		const glm::vec3 home = Left (to) * (out > 0.0f ? -apart : apart);
		g.set (&qfields::vr_fa_cv_b, dark);
		g.set (&qfields::vr_fa_cv_stage, (float)Stage::edge);
		glm::vec3 inner = dark, outer = dark;
		for (int k = 1; k <= 4; k++)
		{
			for (int j = 0; j < 2; j++)
			{
				glm::vec3& was = j == 0 ? inner : outer;
				const glm::vec3 next = OnFloor (g, dark + home * (j == 0 ? (float)k : -(float)k));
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
	spot.z = dark.z;
	g.set (&qfields::vr_fa_cv_a, OnFloor (g, spot));
	g.set (&qfields::vr_fa_cv_side, side);
	g.set (&qfields::vr_fa_cv_stage, (float)Stage::judge);
}

// What a friend's spot by this one adds to its way, units: the nearer the more, and far too much right by it. (Who stands
// there: the box traced there.) No trace.
constexpr float kTaken = 9999.0f;
float Crowd (Ent g, const glm::vec3& spot)
{
	const float apart = qbi::max_ (0.0f, qvr::vr_foeai_cover_apart.value);
	float most = 0.0f;
	RadiusList near (spot, 800.0f);
	for (int i = near.next (); i; i = near.next ())
	{
		const Ent e (i);
		if (e == g || ((int)e->flags & (int)qk::FL_MONSTER) == 0 || e->health <= 0.0f)
		{
			continue;
		}
		const int act = (int)e->vr_fa_act;
		const bool has = act == foeai::toCover || act == foeai::inCover;
		const float off = has ? qbi::vlen (Flat (e->vr_fa_cv_spot - spot)) : apart;
		if (has && off < kApart)
		{
			return kTaken;
		}
		most = qbi::max_ (most, apart - off);
	}
	return most;
}

bool IsFree (Ent g, const glm::vec3& spot)
{
	return Crowd (g, spot) < kTaken;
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

// The spot found would do but for a little: next the same a few units over (.vr_fa_cv_try: one of these), a step later.
struct Shift
{
	float out, back; // units: out of the edge's cover, further from you
};
constexpr Shift kShifts[] = {
    {0.0f, 0.0f}, // (0: as found)
    {7.0f, 0.0f}, // (1..3: its gun doesn't clear the edge)
    {14.0f, 0.0f},
    {21.0f, 0.0f},
    {0.0f, 12.0f}, // (4..7: a step or nothing under one of its feet)
    {0.0f, 24.0f},
    {-12.0f, 8.0f},
    {12.0f, 8.0f},
};
constexpr int kClearsEdge = 1, kFeet = 4, kShiftsEnd = (int)Q_COUNTOF (kShifts);

// On to the next of them, of those from `first` on. False: none left.
bool TryOver (Ent g, int first, int after)
{
	const int was = (int)g->vr_fa_cv_try;
	const int next = was == 0 ? first : was + 1;
	if (next < first || next >= after)
	{
		return false; // (the last of them, or it was moved for something else already)
	}
	g.set (&qfields::vr_fa_cv_try, (float)next);
	g.set (&qfields::vr_fa_cv_stage, (float)Stage::judge);
	return true;
}

// The spot found: would it do, and how well? At most 10 traces.
void JudgeSpot (Ent g, const glm::vec3& eye)
{
	QCPP_VM ();
	g.set (&qfields::vr_fa_cv_stage, (float)(g->vr_fa_cv_far >= 0.0f ? Stage::prop : Stage::ahead));
	glm::vec3 spot = g->vr_fa_cv_a;
	const float side = g->vr_fa_cv_side;
	const int over = (int)g->vr_fa_cv_try;
	if (over != 0)
	{
		const glm::vec3 to = qbi::normalize (Flat (eye - spot));
		spot = OnFloor (g, spot + Left (to) * (kShifts[over].out * side) - to * kShifts[over].back);
	}
	const float far = qbi::vlen (Flat (spot - eye));
	const float now = qbi::vlen (Flat (g->origin - eye));
	glm::vec3 corner (0.0f), end (0.0f);
	if (far < kNearest || far < now * 0.55f)
	{
		Judged (QS ("near you"), spot, far);
		g.set (&qfields::vr_fa_cv_try, 0.0f);
		return;
	}
	const float way = WayTo (g, spot, corner, end);
	if (way < 0.0f || way > qbi::min_ (qvr::vr_foeai_cover_reach.value * 1.3f, RunSpeed (g) * kOnTheWay))
	{
		Judged (QS ("no way, or a long one"), spot, way);
		g.set (&qfields::vr_fa_cv_try, 0.0f);
		return;
	}
	// (nearer to you costs, on past a long way too; a little of luck: not all of them to the same)
	// (round the edge on its gun's side less of it shows: that one rather, if it is about as near)
	const float crowd = Crowd (g, spot), other = side * (g->lefty != 0.0f ? -1.0f : 1.0f) > 0.0f ? kOtherHand : 0.0f;
	const float score = way + qbi::max_ (0.0f, now - far) * 0.5f + qbi::random () * 50.0f + crowd + other;
	if (score >= g->vr_fa_cv_score || crowd >= kTaken || qc::VR_FA_GrenadeNear (spot, kGrenade))
	{
		Judged (QS ("taken, or further than another"), spot, score);
		g.set (&qfields::vr_fa_cv_try, 0.0f);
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
		const bool none = G->trace_startsolid == 0.0f;
		if (!none || !TryOver (g, kFeet, kShiftsEnd))
		{
			Judged (none ? QS ("no floor") : QS ("no room"), spot, side);
			g.set (&qfields::vr_fa_cv_try, 0.0f);
		}
		return;
	}
	spot = G->trace_endpos;
	bool hides = Hides (g, spot, eye, 0.0f);
	// (a slope's top, a landing's edge: the further back, the more of it is hidden)
	for (int i = 0; i < 2 && !hides && side == 0.0f && qbi::fabs (spot.z - g->enemy->origin.z) > kStep; i++)
	{
		const glm::vec3 back = OnFloor (g, spot + deeper * 1.8f);
		bi::tracebox (back + up, g->mins, g->maxs, back - up, 0.0f, g);
		if (G->trace_startsolid != 0.0f || G->trace_fraction >= 1.0f)
		{
			break;
		}
		spot = G->trace_endpos;
		hides = Hides (g, spot, eye, 0.0f);
	}
	if (!hides)
	{
		Judged (QS ("in your sight"), spot, side);
		g.set (&qfields::vr_fa_cv_try, 0.0f);
		return;
	}
	if (!qc::VR_FA_KneelsAt (g, spot, bi::vectoyaw (eye - spot)))
	{
		if (!TryOver (g, kFeet, kShiftsEnd))
		{
			Judged (QS ("no floor to kneel on"), spot, side);
			g.set (&qfields::vr_fa_cv_try, 0.0f);
		}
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
		if (side == 0.0f || !TryOver (g, kClearsEdge, kFeet))
		{
			Judged (QS ("no line to you"), spot, side);
			g.set (&qfields::vr_fa_cv_try, 0.0f);
		}
		return;
	}
	g.set (&qfields::vr_fa_cv_try, 0.0f);
	// (round an edge: along it, as far in as its gun still clears it leaning out low)
	const glm::vec3 inward = Left (qbi::normalize (Flat (eye - spot))) * -side;
	if (how == How::left || how == How::right)
	{
		constexpr float most = 9.0f, margin = 0.5f; // units
		float in = 0.0f;
		for (float step = most * 0.5f; step > 0.5f; step *= 0.5f) // (4 traces)
		{
			in += FiresFrom (g, spot + inward * (in + step + margin), eye, 1.0f, side) ? step : 0.0f;
		}
		spot = spot + inward * in;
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

// Its part in its group from now on: 1 to cover, 2 at you.
void Deal (Ent g, float role, float seconds)
{
	QCPP_VM ();
	g.set (&qfields::vr_fa_cv_role, role);
	g.set (&qfields::vr_fa_cv_role_till, G->time + seconds * (0.7f + 0.6f * qbi::random ()));
}

// Of those at the same enemy with a gun, only so many in cover at a time: the others keep at you. Each keeps its part for a
// while, unless nobody is left in cover.
bool MayHide (Ent g)
{
	QCPP_VM ();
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
		hidden += act == foeai::toCover || act == foeai::inCover || e->vr_fa_cv_find != 0.0f ? 1 : 0;
	}
	if (hidden > 0 && g->vr_fa_cv_role == 2.0f && G->time < g->vr_fa_cv_role_till)
	{
		return false;
	}
	const float share = qvr::vr_foeai_cover_share.value * qc::VR_AGAI_Skill (0.8f, 1.1f, 1.2f);
	const int most = (int)qbi::max_ (1.0f, qbi::min_ (qbi::floor ((float)all * share + 0.5f), (float)(all - 1)));
	const bool may = hidden < most;
	Deal (g, may ? 1.0f : 2.0f, qbi::max_ (0.0f, qvr::vr_foeai_cover_role.value));
	return may;
}

// (vr_agrunt_debug: what it did before its first cover)
void TellFirst (Ent g)
{
	QCPP_VM ();
	if (g->vr_fa_cv_met > 0.0f && qvr::vr_agrunt_debug.value != 0.0f)
	{
		qc::VR_AG_Log (bi::sprintf (QS ("foeai: its first cover: %.0f shots before, %.0f units nearer to you"),
		                            g->vr_ag_total_shots,
		                            g->vr_fa_cv_met - qbi::vlen (Flat (g->enemy->origin - g->origin))));
	}
	g.set (&qfields::vr_fa_cv_met, -1.0f);
}

void GoThere (Ent g)
{
	QCPP_VM ();
	TellFirst (g);
	qc::VR_FA_Stand (g);
	qc::VR_FA_Begin (g, foeai::toCover, kOnTheWay + 0.4f);
	g.set (&qfields::vr_fa_cv_spot, g->vr_fa_cv_best);
	g.set (&qfields::vr_fa_cv_how, g->vr_fa_cv_how_best);
	g.set (&qfields::vr_fa_cv_check, 0.0f);
	g.set (&qfields::vr_fa_cv_blocked, 0.0f);
	g.set (&qfields::vr_fa_cv_round, 0.0f);
	g.set (&qfields::vr_fa_cv_lit, 0.0f);
	g.set (&qfields::vr_fa_cv_how_best, 0.0f);
	// (an elite: a while with no burst begun, to get there)
	g.set (&qfields::vr_fa_cv_dash, qc::VR_FA_Elite (g) ? G->time + qvr::vr_foeai_cover_dash.value : 0.0f);
}

// A few stages of its search; nothing found: it keeps at you a while, and another may look.
void Look (Ent g, int stages)
{
	for (int i = 0; i < stages && g->vr_fa_cv_find != 0.0f; i++)
	{
		SearchStep (g);
	}
	if (g->vr_fa_cv_find == 0.0f && g->vr_fa_cv_how_best == 0.0f)
	{
		constexpr float meanwhile = 2.5f; // s
		Deal (g, 2.0f, meanwhile);
	}
}

// A room that finds you at once searches at once, kAtOnce stages each: only so many in one server tick. One whose turn
// isn't in this one has its step, and all after it, a few ticks later: as long a search as before, in even slices.
bool HasTurn (Ent g)
{
	QCPP_VM ();
	constexpr float most = 18.0f; // stages a tick
	constexpr int later = 6; // ticks, at most: about the time between its steps
	if (G->vr_fa_cv_tick != G->time)
	{
		G->vr_fa_cv_tick = G->time;
		G->vr_fa_cv_stages = 0.0f;
	}
	const float before = G->vr_fa_cv_stages;
	G->vr_fa_cv_stages = before + (float)kAtOnce;
	if (before < most)
	{
		return true;
	}
	const int ticks = 1 + ((int)(before / most) - 1) % later;
	g.set (&qfields::nextthink, G->time + ((float)ticks + 0.5f) * G->frametime);
	return false;
}

// Out of its cover, or not to it after all; no thought of another for `rest` seconds.
void Leave (Ent g, float rest, game::Str why)
{
	QCPP_VM ();
	qc::VR_FA_End (g);
	g.set (&qfields::vr_fa_cv_find, 0.0f);
	g.set (&qfields::vr_fa_cv_eager, 0.0f);
	g.set (&qfields::vr_fa_cv_how_best, 0.0f);
	g.set (&qfields::vr_fa_cv_next, G->time + rest * (0.8f + 0.5f * qbi::random ()) / qc::VR_AGAI_Skill (0.8f, 1.2f, 1.4f));
	qc::VR_AG_Log (why);
}

// Its wait behind it before it comes out.
float NextOut (bool elite)
{
	QCPP_VM ();
	const float least = qbi::max_ (0.1f, qvr::vr_foeai_cover_wait.value) / (elite ? 2.0f : 1.0f); // (it fires faster)
	return G->time + least * (1.0f + qbi::random ()) / qc::VR_AGAI_Skill (0.75f, 1.2f, 1.4f);
}

void GetDown (Ent g)
{
	g.set (&qfields::vr_fa_cv_phase, (float)Phase::down);
	g.set (&qfields::vr_fa_cv_until, NextOut (qc::VR_FA_Elite (g)));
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

// Its gun's own shot from here, if its line to you is clear: begun. At most 2 traces (and a friend's).
bool Fires (Ent g, const glm::vec3& eye, float rest)
{
	QCPP_VM ();
	// (its gun up as it would be: it carries it lower until it fires; what else of you shows: VR_AG_Expose)
	if (!FiresFrom (g, g->origin, eye, g->vr_fa_crouch_n, g->vr_fa_lean_n) &&
	    (qc::VR_AG_XOn (g, g->enemy) == 0.0f || qc::VR_AG_Expose (g, 1.0f) == 0.0f))
	{
		Held (QS ("no line to you"));
		return false;
	}
	if (qc::VR_AG_FriendHold (g, qc::weaponmuzzle (g->vr_ag_prop), qc::VR_AG_FriendSpread (g->vr_ag_wid)) != 0.0f)
	{
		return false;
	}
	const bool native = qc::VR_AGR_NativeAlone (g) != 0.0f;
	QCALLD (g->th_missile);
	if (native)
	{
		qc::VR_AGR_NativeFinished (g);
	}
	else
	{
		qc::VR_AGAI_AttackFinished (g, rest);
	}
	return true;
}

// `step` units on towards its next corner, round what the navmesh knows nothing of (a crate); its legs' frame by the way it
// has gone, backwards as it backs off. False: no way.
bool GoOn (Ent g, float step)
{
	QCPP_VM ();
	const glm::vec3 was = g->origin;
	glm::vec3 to = Flat (g->vr_fa_cv_a - was);
	if (qbi::vlen (to) < 4.0f)
	{
		g.set (&qfields::vr_fa_cv_check, 0.0f);
		to = Flat (g->vr_fa_cv_spot - was);
	}
	const float yaw = bi::vectoyaw (to);
	step = qbi::min_ (step, qbi::vlen (to));
	bool gone = bi::walkmove (yaw, step) != 0.0f;
	if (!gone && qbi::vlen (Flat (g->vr_fa_cv_spot - was)) < 9.0f)
	{
		g.set (&qfields::vr_fa_cv_spot, was); // (near enough: something is in the way of the last of it)
		return true;
	}
	if (!gone)
	{
		if (g->vr_fa_cv_round == 0.0f)
		{
			// (the side of it that is the shorter way, and that side till it is round it)
			QCPP_VM ();
			bi::tracebox (was, g->mins, g->maxs, was + qbi::normalize (to) * 40.0f, 0.0f, g);
			const Ent by = G->trace_ent;
			const glm::vec3 middle = by ? (by->absmin + by->absmax) * 0.5f : was, l = Left (qbi::normalize (to));
			const float side = qdot (was - middle, l) + (by ? qdot (g->vr_fa_cv_spot - middle, l) : 0.0f);
			g.set (&qfields::vr_fa_cv_round, side > 0.0f || (side == 0.0f && g->lefty != 0.0f) ? 1.0f : -1.0f);
		}
		const float hand = g->vr_fa_cv_round;
		constexpr float turns[] = {0.0f, 45.0f, 90.0f, 120.0f, -45.0f, -90.0f};
		constexpr float shares[] = {1.0f, 0.4f};
		g.set (&qfields::vr_fa_cv_blocked, g->vr_fa_cv_blocked + 1.0f);
		for (const float share : shares)
		{
			for (const float turn : turns)
			{
				gone = gone || (g->vr_fa_cv_blocked <= kBlocked && bi::walkmove (yaw + turn * hand, step * share) != 0.0f);
			}
		}
	}
	const glm::vec3 way = Flat (g->origin - was);
	const float far = qbi::vlen (way), a = g->angles.y * 0.0174532925f;
	const bool back = qdot (way, glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f)) < -0.3f * far;
	g.set (&qfields::vr_fa_cv_gait, g->vr_fa_cv_gait + (back ? -far : far));
	g.set (&qfields::frame, qc::VR_FA_RunFrame (g, g->vr_fa_cv_gait));
	return gone;
}

// The units it goes in `seconds`: at a run, or stepping backwards or aside, its gun on you.
float Pace (Ent g, float seconds, bool steps)
{
	const float share = steps ? qvr::vr_foeai_cover_step.value : qvr::vr_foeai_cover_speed.value;
	return 100.0f * seconds * qc::VR_AG_Speed (g) * qbi::max_ (0.1f, share);
}

// On its way along the navmesh: a cover behind it or to its side and near, it steps there with its gun on you and fires;
// else it runs. At most 4 traces.
void WalkStep (Ent g)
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
		if (left > 0.05f)
		{
			bi::walkmove (bi::vectoyaw (Flat (spot - g->origin)), left); // (the last of it: its gun clears the edge by little)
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
	const glm::vec3 to = Flat (g->vr_fa_cv_a - g->origin);
	const float at = qdot (qbi::normalize (to), qbi::normalize (Flat (eye - g->origin))); // (1: its way is straight at you)
	const bool steps = G->time >= g->vr_fa_cv_dash && at < 0.35f && left <= qvr::vr_foeai_cover_back.value &&
	                   qc::visible (g, foe) != 0.0f;
	const float yaw = bi::vectoyaw (eye - g->origin);
	g.set (&qfields::ideal_yaw, steps || at >= 0.35f || left < 60.0f ? yaw : bi::vectoyaw (to));
	bi::ChangeYaw ();
	const float off = bi::anglemod (yaw - g->angles.y);
	if (steps && left > 24.0f && (off < 25.0f || off > 335.0f) && G->time >= g->attack_finished &&
	    g->vr_fa_cv_reload <= 0.0f && qc::VR_AG_Spent (g->vr_ag_prop) == 0.0f && Fires (g, eye, 0.5f))
	{
		g.set (&qfields::vr_fa_act_till, g->vr_fa_act_till + 1.0f); // (it goes on under the shot: VR_FA_WalkFire)
		return;
	}
	if (GoOn (g, Pace (g, 0.1f, steps)))
	{
		return;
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
	if (g->vr_fa_cv_reload <= 0.0f && ((qc::VR_AG_Spent (g->vr_ag_prop) != 0.0f && g->vr_ag_reserve > 0.0f) ||
	                                   (qc::VR_AG_Spent (g->vr_ag_prop2) != 0.0f && g->vr_ag_reserve2 > 0.0f)))
	{
		g.set (&qfields::vr_fa_cv_reload, G->time); // (hurt as it loaded: again)
	}
	if (G->time >= g->vr_fa_cv_check)
	{
		g.set (&qfields::vr_fa_cv_check, G->time + 0.2f);
		if (g->vr_fa_crouch_n > 0.9f && !Hides (g, g->origin, eye, g->vr_fa_lean_n))
		{
			if (g->vr_fa_cv_lit <= 0.0f)
			{
				g.set (&qfields::vr_fa_cv_lit, G->time);
			}
			else if (G->time - g->vr_fa_cv_lit >= qvr::vr_foeai_cover_seen.value)
			{
				Leave (g, 2.0f, QS ("foeai: you see it in its cover: out of it"));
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
			g.set (&qfields::vr_fa_cv_find, 0.0f); // (loaded, it fires from here first)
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
		Deal (g, 2.0f, qvr::vr_foeai_cover_rest.value); // (its turn to press you, another's to hide)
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
	g.set (&qfields::vr_fa_cv_until, G->time + qvr::vr_foeai_cover_out.value);
	g.set (&qfields::vr_fa_cv_shots, (qbi::random () < 0.35f ? 2.0f : 1.0f) + (qc::VR_FA_Elite (g) ? 2.0f : 0.0f));
	// (low as it leans out, if its gun clears the edge so; no further out than its gun needs. At most 7 traces, once a time out)
	const bool low = how != How::over && qbi::random () >= qvr::vr_foeai_cover_stand.value &&
	                 FiresFrom (g, g->origin, eye, 1.0f, LeanOf (how));
	float lean = LeanOf (how);
	constexpr float shares[] = {0.55f, 0.7f, 0.85f};
	const glm::vec3 in = Left (qbi::normalize (Flat (eye - g->origin))) * -0.5f * lean; // (half a unit to spare)
	for (const float share : shares)
	{
		if (how != How::over && FiresFrom (g, g->origin + in, eye, low ? 1.0f : 0.0f, LeanOf (how) * share))
		{
			lean = LeanOf (how) * share;
			break;
		}
	}
	g.set (&qfields::vr_fa_lean, lean);
	g.set (&qfields::vr_fa_crouch, low ? 1.0f : 0.0f);
}

// It has just found you: cover first, before its first shot and before it comes nearer. It stands and looks, kAtOnce stages a
// step. True: it has made its step.
bool FirstThing (Ent g)
{
	QCPP_VM ();
	if (!qc::VR_FA_Shoots (g))
	{
		g.set (&qfields::vr_fa_cv_find, 0.0f);
		g.set (&qfields::vr_fa_cv_how_best, 0.0f);
		g.set (&qfields::vr_fa_cv_eager, 0.0f);
		return false;
	}
	if (g->vr_fa_cv_eager == 0.0f)
	{
		if (g->vr_fa_cv_foe == g->enemy || !qc::VR_FA_On (qvr::vr_foeai_cover.value))
		{
			return false;
		}
		const float far = qbi::vlen (Flat (g->enemy->origin - g->origin));
		if (far > kFar || qc::visible (g, g->enemy) == 0.0f)
		{
			return false; // (not yet)
		}
		g.set (&qfields::vr_fa_cv_foe, g->enemy);
		g.set (&qfields::vr_fa_cv_next, G->time + kThink * (0.7f + 0.6f * qbi::random ()));
		if (far < kNearest || qc::VR_AG_Rushing (g) || !qc::VR_FA_Chance (qvr::vr_foeai_cover_first.value) || !MayHide (g))
		{
			return false;
		}
		StartSearch (g, Find::cover);
		g.set (&qfields::vr_fa_cv_eager, 1.0f);
	}
	if (HasTurn (g))
	{
		Look (g, kAtOnce);
	}
	if (g->vr_fa_cv_find != 0.0f)
	{
		StandStill (g, bi::vectoyaw (g->enemy->origin - g->origin));
		return true;
	}
	g.set (&qfields::vr_fa_cv_eager, 0.0f);
	if (g->vr_fa_cv_how_best == 0.0f || !MayHide (g) || !IsFree (g, g->vr_fa_cv_best))
	{
		return false;
	}
	g.set (&qfields::vr_fa_cv_for, 0.0f);
	GoThere (g);
	qc::VR_AG_Log (QS ("foeai: to cover, first thing"));
	return true;
}

// Every now and then, you in sight: shall it look for cover?
void Think (Ent self)
{
	QCPP_VM ();
	if (self->vr_fa_cv_find != 0.0f || G->time < self->vr_fa_cv_next)
	{
		return;
	}
	const bool first = self->vr_fa_cv_next <= 0.0f;
	self.set (&qfields::vr_fa_cv_next, G->time + (first ? 0.3f * qbi::random () : kThink * (0.7f + 0.6f * qbi::random ())));
	const float far = qbi::vlen (Flat (self->enemy->origin - self->origin));
	if (!first && far >= kNearest && far <= kFar && qc::VR_FA_On (qvr::vr_foeai_cover.value) &&
	    qc::VR_FA_Shoots (self) && !qc::VR_AG_Rushing (self) && qc::VR_FA_Chance (qvr::vr_foeai_cover_chance.value) &&
	    qc::visible (self, self->enemy) != 0.0f && MayHide (self))
	{
		StartSearch (self, Find::cover);
	}
}

// An empty gun and no cover for it: loaded where it is, on one knee with you far enough off.
void ReloadHere (Ent g)
{
	QCPP_VM ();
	g.set (&qfields::vr_fa_cv_reload, 0.0f);
	const glm::vec3 to = g->enemy->origin - g->origin;
	if (qbi::vlen (Flat (to)) > 320.0f && qc::VR_FA_KneelsAt (g, g->origin, bi::vectoyaw (to)))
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
	if (self->vr_fa_cv_met == 0.0f)
	{
		self.set (&qfields::vr_fa_cv_met, qbi::vlen (Flat (self->enemy->origin - self->origin)));
	}
	if (self->vr_fa_act == (float)foeai::toCover)
	{
		WalkStep (self);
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
	const bool spent = qc::VR_AG_Spent (self->vr_ag_prop) != 0.0f || qc::VR_AG_Spent (self->vr_ag_prop2) != 0.0f;
	if (self->vr_fa_cv_reload > 0.0f && (!qc::VR_FA_Shoots (self) || !spent))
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
	if (FirstThing (self))
	{
		return true;
	}
	if (!qc::VR_FA_Shoots (self))
	{
		self.set (&qfields::vr_fa_cv_find, 0.0f);
		self.set (&qfields::vr_fa_cv_how_best, 0.0f);
		return false;
	}
	if (self->vr_fa_cv_find != 0.0f)
	{
		Look (self, qc::VR_FA_Elite (self) ? 3 : 2);
	}
	if (self->vr_fa_cv_find == 0.0f && self->vr_fa_cv_how_best != 0.0f)
	{
		if (MayHide (self) && IsFree (self, self->vr_fa_cv_best))
		{
			self.set (&qfields::vr_fa_cv_for, 0.0f);
			GoThere (self);
			qc::VR_AG_Log (QS ("foeai: to cover"));
			return true;
		}
		self.set (&qfields::vr_fa_cv_how_best, 0.0f);
	}
	Think (self);
	return false;
}

void VR_FA_CoverLook (Ent self)
{
	QCPP_VM ();
	if (self->vr_fa_act != 0.0f || self->vr_fa_cv_reload > 0.0f || self->vr_fa_cv_eager != 0.0f || !self->enemy ||
	    self->health <= 0.0f || self->enemy->health <= 0.0f || G->time - self->vr_fa_cv_look < 0.09f ||
	    !qc::VR_FA_On (qvr::vr_foeai_cover.value) || !qc::VR_FA_Shoots (self))
	{
		return;
	}
	self.set (&qfields::vr_fa_cv_look, G->time); // (once a frame: an aim cone's wait calls its frame again)
	if (self->vr_fa_cv_find != 0.0f)
	{
		Look (self, qc::VR_FA_Elite (self) ? 3 : 2);
	}
	else if (self->vr_fa_cv_how_best == 0.0f)
	{
		Think (self);
	}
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
	self.set (&qfields::vr_fa_cv_eager, 0.0f);
	StartSearch (self, Find::cover);
	return true;
}

// A frame of a shot on its way: on it goes, its gun on you.
float VR_FA_WalkFire (Ent self, float dt)
{
	QCPP_VM ();
	if (G->time - self->vr_ag_rwalk_at < 0.09f || self->health <= 0.0f)
	{
		return 0.0f; // (once a frame: an aim cone's wait calls its frame again)
	}
	self.set (&qfields::vr_ag_rwalk_at, G->time);
	if (qbi::vlen (Flat (self->vr_fa_cv_spot - self->origin)) < 2.0f)
	{
		self.set (&qfields::frame, qc::VR_AM_StandFrame (self, 0.0f));
		return 0.0f;
	}
	if (self->vr_fa_cv_check <= 0.0f)
	{
		glm::vec3 corner (0.0f), end (0.0f);
		const bool goes = WayTo (self, self->vr_fa_cv_spot, corner, end) >= 0.0f;
		self.set (&qfields::vr_fa_cv_a, goes ? corner : self->vr_fa_cv_spot);
	}
	return GoOn (self, Pace (self, dt, true)) ? 1.0f : 0.0f;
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
	if (!Fires (self, FoeEye (foe), self->vr_fa_cv_shots > 1.0f ? 0.2f : 1.0f))
	{
		return 0.0f;
	}
	self.set (&qfields::vr_fa_cv_shots, self->vr_fa_cv_shots - 1.0f);
	self.set (&qfields::vr_fa_cv_until, G->time + qvr::vr_foeai_cover_out.value + 0.9f);
	return 1.0f;
}

} // namespace qc
