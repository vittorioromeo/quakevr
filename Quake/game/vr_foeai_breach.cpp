// vr_foeai_breach.cpp -- a foe tactic (docs/vr-port/FOE_TACTICS.md): a shambler that hunts you and has no way to you on
// foot (you behind a doorway too small for it, or a thin wall) breaks one open. It looks for the thinnest wall that
// leads to you, walks up to it, roars, and smashes with its own blow; each opens more, the last lets its body through.
//
// Its run asks VR_FA_BreachStep before ai_run (orig_mon_shambler.cpp), its smash VR_FA_BreachBlow, ai_charge
// VR_FA_BreachFace. The holes are the explosions' (vr_blastcarve.cpp: queued, spread over frames), their shape made
// here: what protects the map from those protects it from a shambler (Refused). The search is one wall a step.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "console.h"
#include "world.h" // (MOVE_)
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"

#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "gview/vr_foeai_breach.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr/vr_blastcarve.hpp"
#include "vr/vr_physsound.hpp"
#include "vr/vr_geomod.hpp"
#include "vr/vr_hull.hpp"
#include "vr/vr_nav.hpp"

namespace
{
using game::Ent;
namespace bi = game::bi;

// .vr_fb_state
enum Phase : int
{
	idle = 0,
	looking, // for a wall, one a step, running as ever
	going, // to it
	standing, // before it: the roar, a breath between blows
	smashing, // sham_smash1..12
	through, // the hole is open: out of it
};

constexpr int kTries = 11; // walls looked at in one search
constexpr int kMore = 28; // ... more, along the walls of your room and its own, when none of those will do
constexpr int kWindows = 18; // ... then places to get at you from, where it cannot get in
constexpr int kAStep = 4; // ... in a server frame at most
constexpr float kWork = 12.0f; // ... and none after so much work: a trace counts 1
constexpr float kPath = 10.0f; // ... a path
constexpr float kAlong = 64.0f; // units from one of those to the next
constexpr float kNone = 99999.0f; // .vr_fb_score: no wall yet
constexpr float kGap = 10.0f; // units it stands off the wall, with room for it behind it
constexpr float kLift = 6.0f; // what it needs free begins this far over its feet
constexpr float kWindow = 30.0f; // half the hole its arms go through
constexpr float kArms = 130.0f; // ... no higher over its feet
constexpr float kSight = 420.0f; // ... and you no further from there
constexpr float kStep = 18.0f; // what it steps up, and what its steps need free over its head
constexpr float kRoom = 6.0f; // units of room round its body in the last hole
constexpr float kReach = 92.0f; // units: from there its blows reach you
constexpr float kRay = 1400.0f;
constexpr int kExtra = 2; // blows more when it still doesn't fit
constexpr float kRun = 200.0f; // units it runs in a second, about
constexpr float kBlowFor = 1.2f; // seconds of its smash

float Flat (glm::vec3 v)
{
	v.z = 0.0f;
	return qbi::vlen (v);
}

glm::vec3 Feet (Ent e)
{
	return e->origin + glm::vec3 (0.0f, 0.0f, e->mins.z);
}

// Half its box along a level way (its box never turns; vr_mhull's width, as it moves and as it is traced).
float HalfAlong (Ent self, glm::vec3 way)
{
	float width = 0.0f, height = 0.0f;
	qvr::hull::moveSize (self.ed (), width, height);
	return width * 0.5f * (qbi::fabs (way.x) + qbi::fabs (way.y));
}

// Half the last hole's width: the box of its whole body, and some room.
float Wide (Ent self, glm::vec3 way)
{
	return self->maxs.x * (qbi::fabs (way.x) + qbi::fabs (way.y)) + kRoom;
}

// The world, a wall that carves as it does, or the part of the world that shots have carved already.
bool Breakable (Ent e)
{
	QCPP_VM ();
	const int num = NUM_FOR_EDICT (e.ed ());
	return e == G->world || qvr::geomod::carvableEntity (num) || qvr::geomod::carvablePiece (num);
}

void Say (Ent self, const char* what)
{
	if (qvr::vr_agrunt_debug.value != 0.0f)
	{
		Con_Printf ("foeai: shambler %d: %s\n", NUM_FOR_EDICT (self.ed ()), what);
	}
}

void Unmark (Ent self)
{
	QCPP_VM ();
	if (self->vr_fb_mark)
	{
		bi::remove (self->vr_fb_mark);
		self.set (&qfields::vr_fb_mark, G->world);
	}
}

// A mark for its way at the foot of the wall (the navmesh steers it to an entity); gone by itself if the shambler is.
void Mark (Ent self)
{
	QCPP_VM ();
	Unmark (self);
	const Ent mark = bi::spawn ();
	mark.set (&qfields::classname, QS ("vr_breach_mark"));
	bi::setorigin (mark, self->vr_fb_near + glm::vec3 (0.0f, 0.0f, self->mins.z));
	mark.set (&qfields::think, game::Fn (fnum::SUB_Remove));
	mark.set (&qfields::nextthink, self->vr_fb_end + 1.0f);
	self.set (&qfields::vr_fb_mark, mark);
}

void Stop (Ent self, float pause)
{
	QCPP_VM ();
	Unmark (self);
	self.set (&qfields::vr_fb_state, (float)idle);
	self.set (&qfields::vr_fb_noway, 0.0f);
	self.set (&qfields::vr_fb_next, G->time + pause);
}

// No wall for it, or this one would not open: not again before you are elsewhere, or a while has gone by.
void GiveUp (Ent self, const char* why, float seconds)
{
	QCPP_VM ();
	Say (self, why);
	self.set (&qfields::vr_fb_gave, self->enemy->origin);
	self.set (&qfields::vr_fb_gave_till, G->time + seconds);
	Stop (self, 0.3f);
}

bool Able (Ent self)
{
	QCPP_VM ();
	return qc::VR_FA_On (qvr::vr_foeai_breach.value) && qvr::geomod::enabled () && qvr::geomod::classified () &&
	       (qvr::vr_geomod_explosions.value != 0.0f || qvr::vr_geomod_impacts.value != 0.0f) && qvr::vr_nav.value != 0.0f &&
	       self->vr_fb_holes < qvr::vr_foeai_breach_holes.value && G->vr_fb_level < qvr::vr_foeai_breach_level.value;
}

// A way on foot for its size, feet to feet; its length. `near`: one that ends where its blows reach `to` will do.
bool Walk (Ent self, glm::vec3 from, glm::vec3 to, bool near, float& length, glm::vec3* end = nullptr, bool* starts = nullptr)
{
	self.set (&qfields::vr_fb_traces, self->vr_fb_traces + kPath);
	qvr::nav::PathCorner corner[32];
	bool partial = false;
	const int n = qvr::nav::followPath (self.ed (), from, to, corner, 32, partial, false);
	length = 0.0f;
	if (starts)
	{
		*starts = n > 0;
	}
	if (n <= 0)
	{
		return false;
	}
	for (int i = 1; i < n; i++)
	{
		length += qbi::vlen (corner[i].at - corner[i - 1].at);
	}
	const glm::vec3 left = to - corner[n - 1].at;
	if (end)
	{
		*end = corner[n - 1].at;
	}
	return !partial || (Flat (left) < (near ? kReach : 24.0f) && qbi::fabs (left.z) < 56.0f);
}

// A way to you on foot, its length. The mesh's nearest place to you may be on the other side of the wall you lean on: no way.
bool Reaches (Ent self, float& length)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	glm::vec3 end;
	if (bi::navreach (self, foe) <= 0.0f || !Walk (self, Feet (self), Feet (foe), false, length, &end))
	{
		return false;
	}
	bi::traceline (end + glm::vec3 (0.0f, 0.0f, 48.0f), foe->origin, (float)MOVE_NOMONSTERS, self);
	return G->trace_fraction >= 1.0f || G->trace_startsolid != 0.0f;
}

// A way on foot from where it stands, its length: from its feet, or the nearest place the mesh knows (its box right at a
// door's frame, a rock).
bool WalkThere (Ent self, glm::vec3 to, float& length)
{
	const glm::vec3 feet = Feet (self);
	for (int i = 0; i < 17; ++i)
	{
		const float a = (float)(i - 1) * 0.785398f, r = i == 0 ? 0.0f : i < 9 ? 16.0f : 32.0f;
		const glm::vec3 from = feet + glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f) * r;
		bool starts = false;
		const bool there = Walk (self, from, to, false, length, nullptr, &starts);
		if (starts)
		{
			return there;
		}
	}
	return false;
}

// Where its own way to you ends (a doorway stops it there).
glm::vec3 End (Ent self)
{
	float length = 0.0f;
	glm::vec3 end = Feet (self);
	(void)Walk (self, end, Feet (self->enemy), false, length, &end);
	return end;
}

struct Wall
{
	glm::vec3 near; // its origin as it stands before it
	glm::vec3 way; // level, into the wall
	float gap; // from its box there to the wall
	float thick;
	float floor; // the hole's lowest edge
	float ceil; // ... and where the ceilings begin
	bool window; // ... its highest: only its arms go through
};

float Blows (float thick)
{
	return 2.0f + qbi::ceil (thick / 32.0f);
}

// The units it would run in the time its blows take.
float BlowsCost (float thick)
{
	return (qvr::vr_foeai_breach_roar.value + Blows (thick) * (kBlowFor + qvr::vr_foeai_breach_pause.value)) * kRun;
}

// The way round, `walk` units, is so much longer than `through` (its walk, its blows, and on to you) that it breaks the wall.
bool FarRound (float walk, float through, float blows)
{
	return walk > (through - blows) * qvr::vr_foeai_breach_longer.value && walk > through + qvr::vr_foeai_breach_gain.value;
}

bool Meets (glm::dvec3 alo, glm::dvec3 ahi, glm::dvec3 blo, glm::dvec3 bhi)
{
	return alo.x < bhi.x && ahi.x > blo.x && alo.y < bhi.y && ahi.y > blo.y && alo.z < bhi.z && ahi.z > blo.z;
}

// What no shambler breaks: what the explosions leave whole (the doors with a key, the lifts, the gates and their walls,
// the map's outer shell, the sky), any door, lift or button in the way, and a wall a secret or the exit is behind.
const char* Refused (Ent self, const Wall& w)
{
	QCPP_VM ();
	const float half = w.window ? kWindow : Wide (self, w.way);
	const float tall = w.window ? w.ceil - w.floor : self->maxs.z - self->mins.z + kStep + 2.0f;
	const glm::vec3 side (-w.way.y, w.way.x, 0.0f);
	const glm::vec3 mid = w.near + w.way * (w.gap + HalfAlong (self, w.way) + w.thick * 0.5f);
	const float deep = w.thick * 0.5f + 8.0f;
	const glm::vec3 ext (qbi::fabs (side.x) * half + qbi::fabs (w.way.x) * deep,
	                     qbi::fabs (side.y) * half + qbi::fabs (w.way.y) * deep,
	                     tall * 0.5f);
	const glm::vec3 at (mid.x, mid.y, w.floor + 1.0f + tall * 0.5f);
	const glm::dvec3 lo (at - ext), hi (at + ext);
	for (const auto& zone : qvr::geomod::protectedZones ())
	{
		if (Meets (lo, hi, zone.lo, zone.hi))
		{
			return "protected";
		}
	}
	const double ball = qbi::vlen (ext) + 24.0; // (the carve's own test of the sky: its shape's ball)
	if (qvr::geomod::skyIn (glm::dvec3 (at) - ball, glm::dvec3 (at) + ball))
	{
		return "sky";
	}
	bool rock = false;
	qvr::hull::worldSolidsMeeting (lo + 2.0, hi - 2.0, [&rock] (int i, int) {
		rock = rock || qvr::geomod::kindOf (i) == 1;
	});
	if (rock)
	{
		return "the map's shell";
	}
	RadiusList round (at, 1024.0f);
	for (int i = round.next (); i; i = round.next ())
	{
		const Ent e (i);
		const bool trigger = e->solid == qk::SOLID_TRIGGER;
		if (!trigger && e->solid != qk::SOLID_BSP)
		{
			continue;
		}
		if (trigger)
		{
			if (!QCPP_SEQ (e->classname, QS ("trigger_secret")) && !QCPP_SEQ (e->classname, QS ("trigger_changelevel")))
			{
				continue;
			}
		}
		else if (Breakable (e))
		{
			continue;
		}
		const double grow = trigger ? 64.0 : 2.0;
		if (Meets (lo - grow, hi + grow, glm::dvec3 (e->absmin), glm::dvec3 (e->absmax)))
		{
			if (qvr::vr_agrunt_debug.value >= 2.0f)
			{
				Con_Printf ("foeai: %s %d in the way, %.0f %.0f %.0f to %.0f %.0f %.0f\n",
				            e->classname.c_str (),
				            (int)NUM_FOR_EDICT (e.ed ()),
				            e->absmin.x,
				            e->absmin.y,
				            e->absmin.z,
				            e->absmax.x,
				            e->absmax.y,
				            e->absmax.z);
			}
			return trigger ? "a secret or the exit" : "a door or a lift";
		}
	}
	return nullptr;
}

// The best wall so far.
void Keep (Ent self, const Wall& w, float score, float walk)
{
	QCPP_VM ();
	self.set (&qfields::vr_fb_score, score);
	self.set (&qfields::vr_fb_near, w.near);
	self.set (&qfields::vr_fb_gap, w.gap);
	self.set (&qfields::vr_fb_way, w.way);
	self.set (&qfields::vr_fb_thick, w.thick);
	self.set (&qfields::vr_fb_floor, w.floor);
	self.set (&qfields::vr_fb_ceil, w.ceil);
	self.set (&qfields::vr_fb_window, w.window ? 1.0f : 0.0f);
	self.set (&qfields::vr_fb_walk, walk);
}

// Its box at `a`, lifted a little, moved to `b`: false, it is in something at `a`.
bool Box (Ent self, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const glm::vec3 lift (0.0f, 0.0f, kLift);
	self.set (&qfields::vr_fb_traces, self->vr_fb_traces + 1.0f);
	bi::tracebox (a + lift, self->mins, self->maxs, b + lift, (float)MOVE_NOMONSTERS, self);
	return G->trace_startsolid == 0.0f && G->trace_allsolid == 0.0f;
}

// The place nearest to you its body fits, in the room you are in (you in a corner, against a wall).
bool Inner (Ent self, glm::vec3& at)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	const glm::vec3 you = Feet (foe) + glm::vec3 (0.0f, 0.0f, -self->mins.z);
	constexpr float rings[] = {0.0f, 17.0f, 34.0f, 52.0f, 72.0f};
	for (const float r : rings)
	{
		for (int i = 0; i < (r > 0.0f ? 8 : 1); ++i)
		{
			const float a = (float)i * 0.785398f;
			// (a square's corner, not a circle's: both walls of a corner are as far)
			const float x = qbi::cos (a), y = qbi::sin (a), k = r / qbi::max_ (qbi::fabs (x), qbi::fabs (y));
			at = you + glm::vec3 (x, y, 0.0f) * k;
			if (!Box (self, at, at))
			{
				continue;
			}
			self.set (&qfields::vr_fb_traces, self->vr_fb_traces + 1.0f);
			bi::traceline (foe->origin, glm::vec3 (at.x, at.y, foe->origin.z), (float)MOVE_NOMONSTERS, self);
			if (G->trace_fraction >= 1.0f)
			{
				return true;
			}
		}
	}
	return false;
}

// One wall: from `from` (an origin of its size) along `dir` to what stops a body like its own. `back`: from your side.
// A trace for each 16 units of the wall and eight more, then two paths.
const char* Try (Ent self, glm::vec3 from, glm::vec3 dir, bool back)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	const glm::vec3 lift (0.0f, 0.0f, kLift);
	const auto box = [&] (glm::vec3 a, glm::vec3 b) { return Box (self, a, b); };
	const auto line = [&] (glm::vec3 a, float z)
	{
		self.set (&qfields::vr_fb_traces, self->vr_fb_traces + 1.0f);
		bi::traceline (a, glm::vec3 (a.x, a.y, z), (float)MOVE_NOMONSTERS, self);
		return G->trace_endpos.z;
	};
	const auto under = [&] (glm::vec3 a, float& z)
	{
		z = line (a, a.z + self->mins.z - 28.0f);
		return G->trace_fraction < 1.0f && G->trace_startsolid == 0.0f;
	};

	dir.z = 0.0f;
	if (qbi::vlen (dir) < 1.0f)
	{
		return "no way";
	}
	dir = qbi::normalize (dir);
	if (!box (from, from + dir * kRay))
	{
		return "its start is in something";
	}
	if (G->trace_fraction >= 1.0f || qbi::fabs (G->trace_plane_normal.z) > 0.2f || !Breakable (G->trace_ent))
	{
		return "no wall ahead";
	}
	const glm::vec3 hit = G->trace_endpos - lift;
	const glm::vec3 way = qbi::normalize (glm::vec3 (-G->trace_plane_normal.x, -G->trace_plane_normal.y, 0.0f));
	const float body = 2.0f * HalfAlong (self, way);
	const float most = qvr::vr_foeai_breach_thick.value + 2.0f; // (the traces stop a little before a wall)

	// behind it: the first place its body is free, then back against the wall from there
	float step = 0.0f;
	bool free = false;
	for (float t = 16.0f; !free && t < most + 16.0f; t += 16.0f)
	{
		step = body + qbi::min_ (t, most) + kGap;
		free = box (hit + way * step, hit + way * step);
	}
	if (!free || !box (hit + way * step, hit) || G->trace_fraction >= 1.0f)
	{
		return "thicker than it can break";
	}
	const float thick = qbi::vlen (G->trace_endpos - lift - hit) - body;
	if (thick < 1.0f || thick > most)
	{
		return "thickness";
	}
	Wall w;
	w.window = false;
	w.ceil = 0.0f;
	w.thick = thick;
	w.way = back ? -way : way;
	const glm::vec3 behind = hit + way * (body + thick);
	w.gap = kGap;
	if (!back)
	{
		// (a rock or another wall right behind it)
		box (hit, hit - way * kGap);
		w.gap = qbi::vlen (G->trace_endpos - lift - hit);
	}
	w.near = (back ? behind : hit) - w.way * w.gap;
	const glm::vec3 far = back ? hit : behind;
	float floorNear = 0.0f, floorFar = 0.0f;
	if (!under (w.near, floorNear) || !under (far, floorFar) || qbi::fabs (floorNear - floorFar) > kStep)
	{
		return "the floors differ";
	}
	w.floor = qbi::max_ (floorNear, floorFar);
	if (self->vr_fb_bad != glm::vec3 (0.0f) && Flat (w.near - self->vr_fb_bad) < 64.0f)
	{
		return "it could not get there before";
	}
	w.near.z = floorNear - self->mins.z;

	// (the sooner its first blow the better: the time of the blows counts half)
	const float blows = BlowsCost (w.thick);
	if (Flat (w.near - self->origin) + Flat (foe->origin - far) - kReach + w.thick + blows * 0.5f >= self->vr_fb_score)
	{
		return "worse than another"; // (even as straight as a way can be)
	}
	float walk = 0.0f, on = 0.0f;
	if (!WalkThere (self, glm::vec3 (w.near.x, w.near.y, floorNear), walk))
	{
		return "no way to the wall";
	}
	if (walk > qvr::vr_foeai_breach_walk.value)
	{
		return "too far";
	}
	if (!Walk (self, glm::vec3 (far.x, far.y, floorFar), Feet (foe), true, on))
	{
		return "no way from the wall to you";
	}
	const float through = walk + blows + w.thick + on, score = through - blows * 0.5f;
	if (qvr::vr_agrunt_debug.value >= 2.0f)
	{
		Con_Printf ("foeai: at %.0f %.0f: %.0f to it, %.0f thick, %.0f on to you\n", w.near.x, w.near.y, walk, w.thick, on);
	}
	if (score >= self->vr_fb_score)
	{
		return "worse than another";
	}
	if (self->vr_fb_long > 0.0f && !FarRound (self->vr_fb_long, through, blows))
	{
		return "the way round is as good";
	}
	if (const char* why = Refused (self, w))
	{
		return why;
	}
	const float high = w.floor + self->maxs.z - self->mins.z + 60.0f;
	w.ceil = qbi::min_ (line (w.near, high), line (far, high));
	Keep (self, w, score, walk);
	return "good";
}

// You where its body cannot go (a tunnel lower than it, a floor far above its own): from `from` up to what stops it on
// the straight way to you, and a hole from there along the line from its eyes to yours, no higher than its arms reach.
const char* TryWindow (Ent self, glm::vec3 from)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	glm::vec3 to = foe->origin - from;
	to.z = 0.0f;
	const float dist = qbi::vlen (to);
	if (dist < 24.0f || dist > kSight)
	{
		return "no place to get at you from";
	}
	Wall w;
	w.window = true;
	w.way = to * (1.0f / dist);
	// (over a slope or a step at the wall's foot, which its feet go up)
	const glm::vec3 over (0.0f, 0.0f, 40.0f);
	if (!Box (self, from + over, from + over + w.way * dist) && !Box (self, from, from + w.way * dist))
	{
		return "its start is in something";
	}
	w.near = G->trace_endpos - glm::vec3 (0.0f, 0.0f, kLift);
	const auto line = [&] (glm::vec3 a, glm::vec3 b)
	{
		self.set (&qfields::vr_fb_traces, self->vr_fb_traces + 1.0f);
		bi::traceline (a, b, (float)MOVE_NOMONSTERS, self);
		return G->trace_startsolid == 0.0f && G->trace_fraction < 1.0f && Breakable (G->trace_ent);
	};
	if (!line (w.near, w.near + glm::vec3 (0.0f, 0.0f, self->mins.z - 96.0f)))
	{
		return "no floor there";
	}
	const float floor = G->trace_endpos.z;
	w.near.z = floor - self->mins.z;
	const glm::vec3 eye = w.near + glm::vec3 (0.0f, 0.0f, 24.0f), you = foe->origin + glm::vec3 (0.0f, 0.0f, 4.0f);
	if (!line (eye, you))
	{
		return "no wall on the line to you";
	}
	const glm::vec3 in = G->trace_endpos;
	if (!line (you, eye))
	{
		return "no wall on the line to you";
	}
	const glm::vec3 out = G->trace_endpos;
	w.thick = Flat (out - in);
	w.gap = qbi::max_ (0.0f, Flat (in - w.near) - HalfAlong (self, w.way));
	if (w.thick < 1.0f || w.thick > qvr::vr_foeai_breach_thick.value)
	{
		return "thicker than it can break";
	}
	if (w.gap > 56.0f || qbi::max_ (in.z, out.z) - floor > kArms)
	{
		return "out of its arms' reach";
	}
	if (self->vr_fb_bad != glm::vec3 (0.0f) && Flat (w.near - self->vr_fb_bad) < 40.0f)
	{
		return "it could not get there before";
	}
	w.floor = qbi::max_ (floor + 2.0f, qbi::min_ (in.z, out.z) - kWindow);
	w.ceil = qbi::max_ (in.z, out.z) + kWindow;
	float walk = 0.0f;
	if (!WalkThere (self, glm::vec3 (w.near.x, w.near.y, floor), walk))
	{
		return "no way to the wall";
	}
	const float blows = BlowsCost (w.thick), score = walk + blows + w.thick + dist;
	if (walk > qvr::vr_foeai_breach_walk.value)
	{
		return "too far";
	}
	if (score >= self->vr_fb_score)
	{
		return "worse than another";
	}
	if (self->vr_fb_long > 0.0f && !FarRound (self->vr_fb_long, score, blows))
	{
		return "the way round is as good";
	}
	if (const char* why = Refused (self, w))
	{
		return why;
	}
	Keep (self, w, score, walk);
	return "good";
}

void Told (Ent self, const char* kind, glm::vec3 from, glm::vec3 dir, const char* what)
{
	if (qvr::vr_agrunt_debug.value >= 2.0f)
	{
		Con_Printf ("foeai: %s %.0f from %.0f %.0f %.0f along %.2f %.2f: %s\n",
		            kind,
		            self->vr_fb_try,
		            from.x,
		            from.y,
		            from.z,
		            dir.x,
		            dir.y,
		            what);
	}
}

// One wall of its search, and what came of it (vr_agrunt_debug 2).
void Tried (Ent self, glm::vec3 from, glm::vec3 dir, bool back)
{
	const char* what = Try (self, from, dir, back);
	if (qvr::vr_agrunt_debug.value >= 2.0f)
	{
		Con_Printf ("foeai: wall %.0f from %.0f %.0f %.0f along %.2f %.2f: %s\n",
		            self->vr_fb_try,
		            from.x,
		            from.y,
		            from.z,
		            dir.x,
		            dir.y,
		            what);
	}
}

// The next wall of its search: the walls round you, the straight way to you, the doorway that stops it.
void Look (Ent self)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	const int k = (int)self->vr_fb_try;
	self.set (&qfields::vr_fb_try, (float)(k + 1));
	const glm::vec3 up (0.0f, 0.0f, -self->mins.z);
	const glm::vec3 you = Feet (foe) + up;
	if (k == 0)
	{
		glm::vec3 inner = you;
		self.set (&qfields::vr_fb_asidefor, Inner (self, inner) ? 1.0f : 0.0f);
		self.set (&qfields::vr_fb_aside, inner);
	}
	if (k >= kTries + kMore)
	{
		// where its own way to you ends, and round it
		const int i = k - kTries - kMore;
		if (i == 0)
		{
			self.set (&qfields::vr_fb_to, End (self) + up);
		}
		glm::vec3 from = i == 0 ? self->origin : self->vr_fb_to;
		if (i >= 2)
		{
			const float a = (float)((i - 2) % 8) * 0.785398f, r = i < 10 ? 48.0f : 96.0f;
			if (!Box (self, from, from + glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f) * r))
			{
				return;
			}
			from = G->trace_endpos - glm::vec3 (0.0f, 0.0f, kLift);
		}
		Told (self, "window", from, you - from, TryWindow (self, from));
		return;
	}
	constexpr int round = 8;
	// (the map's axis that leads most to you, and the other)
	const glm::vec3 to = you - self->origin;
	const glm::vec3 ahead = qbi::fabs (to.x) > qbi::fabs (to.y) ? glm::vec3 (to.x > 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f)
	                                                            : glm::vec3 (0.0f, to.y > 0.0f ? 1.0f : -1.0f, 0.0f);
	const glm::vec3 across (-ahead.y, ahead.x, 0.0f);
	if (k >= kTries)
	{
		constexpr int its = 4; // from its own side, to its left and right
		const int i = k - kTries, j = i - its;
		const bool back = j >= 0;
		const glm::vec3 from = back ? self->vr_fb_aside : self->origin;
		const glm::vec3 along = back ? (j / 2 % 2 ? across : ahead) * (j / 4 % 2 ? 1.0f : -1.0f)
		                             : across * (i % 2 ? 1.0f : -1.0f);
		const float far = kAlong * (float)(1 + (back ? j / 8 : i / 2));
		if ((back && self->vr_fb_asidefor == 0.0f) || !Box (self, from, from + along * far) ||
		    G->trace_fraction * far < far - 40.0f)
		{
			return;
		}
		const glm::vec3 at = G->trace_endpos - glm::vec3 (0.0f, 0.0f, kLift);
		Tried (self, at, back ? glm::vec3 (-along.y, along.x, 0.0f) * (j % 2 ? 1.0f : -1.0f) : ahead, back);
		return;
	}
	if (k == round)
	{
		Tried (self, self->origin, ahead, false);
		return;
	}
	if (k > round)
	{
		const glm::vec3 end = End (self);
		Tried (self, end + up, k == round + 1 ? you - (end + up) : ahead, false);
		return;
	}
	if (self->vr_fb_asidefor == 0.0f)
	{
		self.set (&qfields::vr_fb_try, (float)round);
		return;
	}
	constexpr float turn[round] = {0.0f, 45.0f, -45.0f, 90.0f, -90.0f, 135.0f, -135.0f, 180.0f};
	const float yaw = bi::vectoyaw (self->origin - you) + turn[k];
	// (along the map's axes, as most walls lie)
	const float a = qbi::floor (yaw / 45.0f + 0.5f) * 45.0f * 0.0174532925f;
	Tried (self, self->vr_fb_aside, glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f), true);
}

// How things stand with its way to you: true, a wall is worth a look (.vr_fb_long: the way round there is).
bool WantsWall (Ent self)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	self.set (&qfields::vr_fb_long, 0.0f);
	if (bi::navreach (self, foe) < 0.0f || qc::visible (self, foe) != 0.0f)
	{
		return false;
	}
	float walk = 0.0f;
	if (!Reaches (self, walk))
	{
		return true;
	}
	// (a way no longer than two blows take: no wall is worth it)
	if (walk < BlowsCost (1.0f) + qvr::vr_foeai_breach_gain.value)
	{
		return false;
	}
	self.set (&qfields::vr_fb_long, walk);
	return true;
}

// On its way, or before its first blow: a way to you on foot has come up that is better than the wall.
bool BetterWay (Ent self)
{
	const Ent foe = self->enemy;
	float walk = 0.0f;
	if (!Reaches (self, walk))
	{
		return false;
	}
	const float blows = BlowsCost (self->vr_fb_thick);
	const float left = Flat (self->vr_fb_near - self->origin) + Flat (foe->origin - self->vr_fb_near);
	return !FarRound (walk, left + blows, blows);
}

void Think (Ent self)
{
	QCPP_VM ();
	if (self->vr_fb_state == (float)looking)
	{
		self.set (&qfields::vr_fb_traces, 0.0f);
		const double t0 = Sys_DoubleTime ();
		const auto more = [&]
		{
			return self->vr_fb_try <
			       (float)(self->vr_fb_score >= kNone || self->vr_fb_window != 0.0f ? kTries + kMore + kWindows : kTries);
		};
		for (int i = 0; i < kAStep && self->vr_fb_traces < kWork && more (); ++i)
		{
			Look (self);
		}
		if (qvr::vr_agrunt_debug.value >= 2.0f)
		{
			Con_Printf ("foeai: %.0f traces, %.2f ms\n", self->vr_fb_traces, (Sys_DoubleTime () - t0) * 1000.0);
		}
		if (more ())
		{
			return;
		}
		if (self->vr_fb_score >= kNone)
		{
			GiveUp (self,
			        self->vr_fb_long > 0.0f ? "it goes round" : "no wall it could break leads to you",
			        qvr::vr_foeai_breach_again.value);
			return;
		}
		self.set (&qfields::vr_fb_state, (float)going);
		self.set (&qfields::vr_fb_end, G->time + 3.0f + 2.0f * self->vr_fb_walk / kRun);
		self.set (&qfields::vr_fb_blow, 0.0f);
		Mark (self);
		self.set (&qfields::vr_fb_blows, Blows (self->vr_fb_thick));
		self.set (&qfields::vr_fb_until, G->time);
		Say (self, "to a wall, to break it");
		return;
	}
	if (G->time < self->vr_fb_next)
	{
		return;
	}
	self.set (&qfields::vr_fb_next, G->time + 0.2f + 0.2f * qbi::random ());
	const Ent foe = self->enemy;
	if (Able (self))
	{
		self.set (&qfields::vr_fb_hull, 1.0f); // (made on the pool, before it has to get in anywhere)
	}
	const float gave = self->vr_fb_gave_till - G->time; // (an older save's pause may be longer than it is now)
	const bool told = gave > 0.0f && gave <= qvr::vr_foeai_breach_again.value &&
	                  qbi::vlen (foe->origin - self->vr_fb_gave) < 96.0f;
	const bool wants = !told && Able (self) && WantsWall (self);
	if (qvr::vr_agrunt_debug.value >= 3.0f)
	{
		Con_Printf ("foeai: shambler %d thinks at %.0f %.0f %.0f: told %d, able %d (holes %.0f, level's %.0f), reach %.0f, long %.0f, wants %d\n",
		            NUM_FOR_EDICT (self.ed ()),
		            self->origin.x,
		            self->origin.y,
		            self->origin.z,
		            (int)told,
		            (int)Able (self),
		            self->vr_fb_holes,
		            G->vr_fb_level,
		            bi::navreach (self, foe),
		            self->vr_fb_long,
		            (int)wants);
	}
	if (!wants)
	{
		self.set (&qfields::vr_fb_noway, 0.0f);
		return;
	}
	if (self->vr_fb_noway == 0.0f)
	{
		self.set (&qfields::vr_fb_noway, G->time);
	}
	const float eager = qbi::max_ (0.3f, qvr::vr_foeai.value * qc::VR_AGAI_Skill (0.7f, 1.0f, 1.3f));
	float lo[3], hi[3]; // (its hull made of the brushes is there: every place inside is solid to the map's own)
	if (G->time - self->vr_fb_noway >= qvr::vr_foeai_breach_wait.value / eager &&
	    qvr::hull::moveBox (self.ed (), &self->mins.x, &self->maxs.x, lo, hi))
	{
		self.set (&qfields::vr_fb_state, (float)looking);
		self.set (&qfields::vr_fb_next, G->time);
		self.set (&qfields::vr_fb_try, 0.0f);
		self.set (&qfields::vr_fb_score, kNone);
		self.set (&qfields::vr_fb_window, 0.0f);
	}
}

// A step of its run toward `to`; false: it got nowhere.
bool StepTo (Ent self, glm::vec3 to, float d)
{
	QCPP_VM ();
	const glm::vec3 left = to - self->origin;
	const float yaw = bi::vectoyaw (left);
	return qc::VR_NAV_Follow (self, yaw, qbi::min_ (qc::VR_HitReact_Dist (self, d), Flat (left))) != 0.0f;
}

// Turned to the wall; true once it faces it.
bool FaceWall (Ent self)
{
	const float yaw = bi::vectoyaw (self->vr_fb_way);
	self.set (&qfields::ideal_yaw, yaw);
	bi::ChangeYaw ();
	const float off = qbi::fabs (bi::anglemod (self->angles.y - yaw));
	return off < 12.0f || off > 348.0f;
}

// Its standing frames in the run's place: no run on the spot.
void StandFrame (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::frame, (float)((int)(G->time * 10.0f) % 17));
}

void Stand (Ent self, float seconds)
{
	QCPP_VM ();
	self.set (&qfields::vr_fb_state, (float)standing);
	self.set (&qfields::vr_fb_until, G->time + seconds);
}

// A whole step has no room (a rock's corner, in a gap hardly wider than it is): a shorter one, or along what is in the way.
bool Squeeze (Ent self, float yaw, float dist)
{
	QCPP_VM ();
	constexpr float turns[] = {0.0f, 35.0f, -35.0f, 70.0f, -70.0f};
	for (const float part : {0.5f, 0.2f})
	{
		for (const float turn : turns)
		{
			if (bi::walkmove (yaw + turn, dist * part))
			{
				return true;
			}
		}
	}
	return false;
}

void GoStep (Ent self, float d)
{
	QCPP_VM ();
	const glm::vec3 near = self->vr_fb_near;
	const float left = Flat (near - self->origin);
	const float yaw = left < 30.0f || !self->vr_fb_mark ? -1.0f : bi::navsteer (self, self->vr_fb_mark);
	const float dist = qc::VR_HitReact_Dist (self, d);
	bool stepped = yaw < 0.0f ? StepTo (self, near, d) : qc::VR_NAV_Follow (self, yaw, dist) != 0.0f;
	if (!stepped && left >= 24.0f)
	{
		stepped = Squeeze (self, yaw < 0.0f ? bi::vectoyaw (near - self->origin) : yaw, dist);
	}
	if (!stepped && left >= 24.0f && self->vr_fb_mark)
	{
		// (its box caught on a corner, a rock: round it as Quake's monsters go)
		const Ent goal = self->goalentity;
		const glm::vec3 was = self->origin;
		self.set (&qfields::goalentity, self->vr_fb_mark);
		bi::movetogoal (dist);
		self.set (&qfields::goalentity, goal);
		stepped = Flat (self->origin - was) > 1.0f;
	}
	if (left < 6.0f || (!stepped && left < 34.0f))
	{
		qc::sound (self, qk::CHAN_VOICE, QS ("shambler/ssight.wav"), 1.0f, qk::ATTN_NORM);
		Say (self, "before the wall: it roars");
		Unmark (self);
		self.set (&qfields::vr_fb_end, G->time + 4.0f + 2.5f * (self->vr_fb_blows + (float)kExtra));
		Stand (self, qvr::vr_foeai_breach_roar.value);
	}
	else if (stepped)
	{
		self.set (&qfields::vr_fb_until, G->time);
	}
	else if (G->time > self->vr_fb_until + 0.4f)
	{
		if (qvr::vr_agrunt_debug.value >= 2.0f)
		{
			Con_Printf ("foeai: stuck at %.1f %.1f %.1f on its way to %.1f %.1f %.1f, yaw %.0f, %.1f left\n",
			            self->origin.x,
			            self->origin.y,
			            self->origin.z,
			            near.x,
			            near.y,
			            near.z,
			            yaw,
			            left);
		}
		self.set (&qfields::vr_fb_bad, near);
		GiveUp (self, "it gets no nearer to the wall", 0.1f);
	}
}

// Its body, from where it stands to behind the wall.
bool Fits (Ent self, glm::vec3 far)
{
	QCPP_VM ();
	const glm::vec3 lift (0.0f, 0.0f, kLift);
	bi::tracebox (self->origin + lift, self->mins, self->maxs, far + lift, (float)MOVE_NOMONSTERS, self);
	return G->trace_startsolid == 0.0f && G->trace_fraction >= 1.0f;
}

void StandStep (Ent self)
{
	QCPP_VM ();
	StandFrame (self);
	const bool faces = FaceWall (self);
	if (G->time < self->vr_fb_until || !faces)
	{
		return;
	}
	const float blow = self->vr_fb_blow;
	if (Flat (self->vr_fb_near - self->origin) > 40.0f)
	{
		self.set (&qfields::vr_fb_state, (float)going); // (thrown off its place)
		self.set (&qfields::vr_fb_until, G->time);
		Mark (self);
		return;
	}
	if (blow >= self->vr_fb_blows)
	{
		if (qvr::blastcarve::pending () > 0)
		{
			return;
		}
		if (self->vr_fb_window != 0.0f)
		{
			const glm::vec3 eye = self->origin + glm::vec3 (0.0f, 0.0f, 24.0f);
			bi::traceline (eye, self->enemy->origin + glm::vec3 (0.0f, 0.0f, 4.0f), (float)MOVE_NOMONSTERS, self);
			if (G->trace_fraction >= 1.0f ||
			    Flat (G->trace_endpos - eye) > self->vr_fb_gap + HalfAlong (self, self->vr_fb_way) + self->vr_fb_thick + 4.0f)
			{
				Say (self, "the wall open to its arms");
				self.set (&qfields::attack_finished, G->time);
				Stop (self, 1.5f);
				return;
			}
			if (blow >= Blows (self->vr_fb_thick) + (float)kExtra)
			{
				GiveUp (self, "the wall holds", qvr::vr_foeai_breach_again.value);
				return;
			}
			self.set (&qfields::vr_fb_blows, blow + 1.0f);
			self.set (&qfields::vr_fb_state, (float)smashing);
			self.set (&qfields::think, game::Fn (fnum::sham_smash1));
			return;
		}
		const glm::vec3 far = self->vr_fb_near + self->vr_fb_way * (self->vr_fb_gap + self->vr_fb_thick +
		                                                            2.0f * HalfAlong (self, self->vr_fb_way));
		if (Fits (self, far))
		{
			self.set (&qfields::vr_fb_state, (float)through);
			self.set (&qfields::vr_fb_to, far);
			self.set (&qfields::vr_fb_until, G->time + 3.0f);
			Say (self, "through the wall");
			if (qvr::vr_agrunt_debug.value >= 2.0f)
			{
				Con_Printf ("foeai: its search took %.0f traces a step at most, the worst step of a hole %.2f ms\n",
				            self->vr_fb_traces,
				            qvr::blastcarve::stats ().worstMs);
			}
			return;
		}
		if (blow >= Blows (self->vr_fb_thick) + (float)kExtra)
		{
			GiveUp (self, "the wall holds", qvr::vr_foeai_breach_again.value);
			return;
		}
		self.set (&qfields::vr_fb_blows, blow + 1.0f);
	}
	else if (blow == 0.0f && BetterWay (self))
	{
		Stop (self, 1.0f);
		return;
	}
	self.set (&qfields::vr_fb_state, (float)smashing);
	self.set (&qfields::think, game::Fn (fnum::sham_smash1));
}

// The hole of blow `n` of `of`: a rough upright polyhedron through the wall's near face, wider, taller and deeper each
// time; the last holds its whole body, its lowest edge at the floor. True: out on the other side.
bool Hole (Ent self, float n, float of, qvr::blastcarve::Plan& p)
{
	const float s = qbi::min_ (1.0f, n / of);
	const bool window = self->vr_fb_window != 0.0f, whole = s >= 1.0f, last = whole && !window;
	const glm::vec3 way = self->vr_fb_way, side (-way.y, way.x, 0.0f);
	const float body = HalfAlong (self, way), thick = self->vr_fb_thick, ragged = qvr::vr_foeai_breach_ragged.value;
	const float tall = window ? self->vr_fb_ceil - self->vr_fb_floor : self->maxs.z - self->mins.z + kStep + 2.0f;
	const float wide = (window ? kWindow : Wide (self, way)) * (0.35f + 0.65f * s);
	const float low = self->vr_fb_floor + (1.0f - s) * tall * 0.4f,
	            high = self->vr_fb_floor + tall - (1.0f - s) * tall * 0.24f;
	const bool opens = whole || s * 1.6f >= 1.0f;
	// (a window's line meets the wall's faces aslant)
	const float slant = window ? 24.0f : 6.0f;
	const float front = -slant, rear = opens ? thick + slant : thick * qbi::min_ (0.7f, s * 1.6f);
	glm::vec3 face = self->vr_fb_near + way * (self->vr_fb_gap + body);
	face.z = (low + high) * 0.5f;
	const glm::vec3 mid = face + way * ((front + rear) * 0.5f);
	const float deep = (rear - front) * 0.5f, half = (high - low) * 0.5f;

	p.facets.clear ();
	const auto facet = [&] (glm::vec3 out, float more)
	{
		// (round the box it has to hold: the plane touches its corner, `more` units out)
		const float reach = qbi::fabs (glm::dot (out, side)) * wide + qbi::fabs (glm::dot (out, way)) * deep +
		                    qbi::fabs (out.z) * half;
		p.facets.pushBack ({glm::dvec3 (out), (double)(glm::dot (out, mid) + reach + more)});
	};
	facet (-way, 0.0f);
	facet (way, 0.0f);
	const auto turned = [&] (float at, float more)
	{
		const float a = at * 0.0174532925f, b = 20.0f * (qbi::random () - 0.5f) * 0.0174532925f;
		facet ((side * qbi::cos (a) + glm::vec3 (0.0f, 0.0f, qbi::sin (a))) * qbi::cos (b) + way * qbi::sin (b), more);
	};
	if (last)
	{
		// (each side leans its own way, out from the corner of the box it holds: no two corners alike)
		constexpr float leans[] = {-15.0f, 24.0f, 52.0f, 81.0f, 109.0f, 143.0f, 167.0f, 196.0f};
		for (const float at : leans)
		{
			turned (at + 16.0f * ragged * (qbi::random () - 0.5f), 8.0f * ragged * qbi::random ());
		}
		facet (glm::vec3 (0.0f, 0.0f, -1.0f), 0.0f);
		facet (glm::vec3 (0.0f, 0.0f, 1.0f), qbi::max_ (0.0f, qbi::min_ (16.0f, self->vr_fb_ceil - high)));
		facet (side, 32.0f);
		facet (-side, 32.0f);
	}
	else
	{
		// (a crater is round: its corners cut off)
		constexpr float round[] = {0.0f, 38.0f, 66.0f, 92.0f, 118.0f, 146.0f, 180.0f, 222.0f, 270.0f, 316.0f};
		for (const float at : round)
		{
			const bool corner = at == 38.0f || at == 66.0f || at == 118.0f || at == 146.0f || at > 200.0f;
			turned (at + 16.0f * (qbi::random () - 0.5f), corner ? -0.24f * (wide + half) : 3.0f * qbi::random ());
		}
	}
	const float spare = last ? 34.0f : 14.0f;
	const glm::vec3 ext = glm::vec3 (qbi::fabs (side.x), qbi::fabs (side.y), 0.0f) * (wide + spare) +
	                      glm::vec3 (qbi::fabs (way.x), qbi::fabs (way.y), 0.0f) * (deep + 1.0f) +
	                      glm::vec3 (0.0f, 0.0f, half + 17.0f);
	p.lo = glm::dvec3 (mid - ext);
	p.hi = glm::dvec3 (mid + ext);
	if (last)
	{
		p.lo.z = (double)low;
	}
	p.shape.kind = qvr::deform::ShapeKind::Sphere;
	p.shape.a = p.shape.b = p.centre = glm::dvec3 (mid);
	p.shape.radius = qbi::vlen (ext) + 0.5;
	// (once it is open what breaks off flies out on your side)
	p.normal = glm::dvec3 (opens ? way : -way);
	p.radius = (double)((wide + half) * (whole ? 0.65f : 0.5f));
	p.struck = true;
	p.seed = (za::U32)(qbi::random () * 1000000.0f);
	// the wall's own texture, beside an opening in it too
	constexpr float across[] = {0.0f, 0.8f, -0.8f};
	for (const float u : across)
	{
		if (qvr::geomod::textureAt (glm::dvec3 (face + side * (u * Wide (self, way)) + way * (opens ? thick : 0.0f)),
		                            p.normal,
		                            p.texture))
		{
			break;
		}
	}
	return opens;
}

// A rough bite out of a wall's face at `at`, `out` the way it faces: `r` wide, `deep` into it.
void Bite (glm::vec3 at, glm::vec3 out, float r, float deep, const char* texture)
{
	qvr::blastcarve::Plan p;
	const glm::vec3 side (-out.y, out.x, 0.0f);
	const auto facet = [&] (glm::vec3 n, float d)
	{ p.facets.pushBack ({glm::dvec3 (n), (double)(glm::dot (n, at) + d)}); };
	facet (out, 4.0f);
	facet (-out, deep);
	constexpr int sides = 7;
	const float turn = 6.28f * qbi::random ();
	for (int i = 0; i < sides; ++i)
	{
		const float a = turn + ((float)i + 0.5f * (qbi::random () - 0.5f)) * (6.2831853f / (float)sides),
		            b = -0.5f * qbi::random ();
		facet ((side * qbi::cos (a) + glm::vec3 (0.0f, 0.0f, qbi::sin (a))) * qbi::cos (b) + out * qbi::sin (b),
		       r * (0.6f + 0.4f * qbi::random ()));
	}
	const glm::vec3 ext = glm::vec3 (qbi::fabs (side.x), qbi::fabs (side.y), 1.0f) * (r * 1.6f) +
	                      glm::vec3 (qbi::fabs (out.x), qbi::fabs (out.y), 0.0f) * (deep + 5.0f);
	p.lo = glm::dvec3 (at - ext);
	p.hi = glm::dvec3 (at + ext);
	p.shape.kind = qvr::deform::ShapeKind::Sphere;
	p.shape.a = p.shape.b = p.centre = glm::dvec3 (at);
	p.shape.radius = qbi::vlen (ext) + 0.5;
	p.normal = glm::dvec3 (out);
	p.radius = (double)r;
	p.seed = (za::U32)(qbi::random () * 1000000.0f);
	p.struck = true;
	if (!qvr::geomod::textureAt (glm::dvec3 (at), p.normal, p.texture))
	{
		q_strlcpy (p.texture, texture, sizeof p.texture); // (a lamp, a panel there)
	}
	(void)qvr::blastcarve::wound (ZA_MOVE (p), -1);
}

// A blow as it is felt and heard where you are: a thud and the crash of the wall's own stuff, your view shaken (in VR your
// hands: bi::haptic does nothing on the flat screen, and the view's kick nothing in VR).
void Felt (glm::vec3 at, const char* texture, float hard)
{
	QCPP_VM ();
	const float loud = qvr::vr_foeai_breach_crash.value * hard;
	if (loud > 0.0f)
	{
		(void)qvr::physsound::breakSound (qvr::physsound::materialOfTexture (texture), at, loud);
		(void)qvr::physsound::breakSound (qvr::physsound::Material::Dirt, at, loud, 0.5f);
	}
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		const float near = 1.0f - qbi::vlen (p->origin - at) / qvr::vr_foeai_breach_shake_far.value;
		if (near <= 0.0f || p->health <= 0.0f || qvr::vr_foeai_breach_shake.value <= 0.0f)
		{
			continue;
		}
		const float k = near * near * hard, deg = qvr::vr_foeai_breach_shake.value * k;
		p.set (&qfields::punchangle, p->punchangle + glm::vec3 (-deg, 0.0f, deg * (qbi::random () < 0.5f ? -0.7f : 0.7f)));
		const game::SelfScope scope (p);
		const float buzz = qbi::min_ (1.0f, 0.4f * deg);
		bi::haptic (qk::cVR_MainHand, 0.0f, 0.18f, 35.0f, buzz);
		bi::haptic (qk::cVR_OffHand, 0.0f, 0.18f, 35.0f, buzz);
	}
}
} // namespace

namespace qc
{

void VR_FA_HuntFrame ()
{
	QCPP_VM ();
	Ent players[MAX_SCOREBOARD] {};
	int nPlayers = 0;
	for (Ent p = qc::VR_Player (); p && nPlayers < MAX_SCOREBOARD; p = qc::VR_NextPlayer (p))
	{
		if (p->health > 0.0f && !((int)p->flags & (int)qk::FL_NOTARGET))
		{
			players[nPlayers++] = p;
		}
	}
	if (nPlayers == 0)
	{
		return;
	}
	for (Ent e = bi::nextent (G->world); e; e = bi::nextent (e))
	{
		// A live spawn can be on the ground (or motionless) before its delayed
		// monster_start_go enables damage. FoundTarget would replace that think.
		if (((int)e->flags & (int)qk::FL_MONSTER) && e->health > 0.0f && !e->enemy && e->th_run &&
		    e->takedamage != qk::DAMAGE_NO &&
		    (((int)e->flags & (int)qk::FL_ONGROUND) || (G->time > 3.0f && qbi::vlen (e->velocity) < 1.0f))) // (on a slope)
		{
			Ent best = players[0];
			float bestDist = qbi::vlen (best->origin - e->origin);
			for (int i = 1; i < nPlayers; ++i)
			{
				const float d = qbi::vlen (players[i]->origin - e->origin);
				if (d < bestDist)
				{
					bestDist = d;
					best = players[i];
				}
			}
			const game::SelfScope selfScope (e);
			e.set (&qfields::enemy, best);
			qc::FoundTarget (e);
		}
	}
}

bool VR_FA_BreachHears (Ent g, Ent foe, float range)
{
	QCPP_VM ();
	// (only one that breaks walls: AD's and Copper's go by the same name and run their own way)
	return g->th_run == game::Fn (fnum::sham_run1) && !((int)foe->flags & (int)qk::FL_NOTARGET) &&
	       qbi::vlen (foe->origin - g->origin) < range * qvr::vr_foeai_breach_ears.value && Able (g) &&
	       bi::navreach (g, foe) == 0.0f;
}

bool VR_FA_BreachStep (Ent self, float d)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	const int phase = (int)self->vr_fb_state;
	if (!foe || foe->health <= 0.0f || self->vr_parry_stagger_until > G->time)
	{
		if (phase != idle)
		{
			Stop (self, 1.0f);
		}
		return false;
	}
	if (phase != idle && self->stl_lost_time != 0.0f)
	{
		self.set (&qfields::stl_lost_time, G->time); // (at a wall it knows you behind: it forgets you no sooner than after it)
	}
	if (phase == idle || phase == looking)
	{
		Think (self);
		if (self->vr_fb_state != (float)looking)
		{
			return false;
		}
		// (a moment on the spot: its run would take it past the wall before it is done; a little of it every server frame)
		self.set (&qfields::think, game::Fn (fnum::sham_run1));
		self.set (&qfields::nextthink, G->time + 0.001f);
		if (G->time >= self->vr_fb_next)
		{
			self.set (&qfields::vr_fb_next, G->time + 0.1f);
			self.set (&qfields::ideal_yaw, bi::vectoyaw (foe->origin - self->origin));
			bi::ChangeYaw ();
		}
		StandFrame (self);
		return true;
	}
	if (phase != through && !Able (self))
	{
		// (its last hole made, its own limit reached: on through it)
		if (self->vr_fb_blow < self->vr_fb_blows)
		{
			Stop (self, 2.0f);
			return false;
		}
	}
	if (G->time > self->vr_fb_end)
	{
		GiveUp (self, "it took too long", qvr::vr_foeai_breach_again.value);
		return false;
	}
	// you within its reach, or in sight for its lightning on the way: its own fight first (a wall it has begun, it ends)
	const bool at = (phase == going || (phase == standing && self->vr_fb_blow == 0.0f)) &&
	                Flat (foe->origin - self->origin) < 110.0f && qbi::fabs (foe->origin.z - self->origin.z) < 64.0f;
	const bool bolt = phase == going && G->time >= self->vr_fb_next && G->time >= self->attack_finished;
	if (at || bolt)
	{
		self.set (&qfields::vr_fb_next, G->time + 0.5f);
		if (qc::visible (self, foe) != 0.0f)
		{
			if (at && phase != going)
			{
				Stop (self, 1.0f);
			}
			return false;
		}
		if (phase == going && BetterWay (self))
		{
			Stop (self, 1.0f);
			return false;
		}
	}
	self.set (&qfields::show_hostile, G->time + 1.0f);
	switch (phase)
	{
		case going:
			GoStep (self, d);
			break;
		case smashing: // (its smash over, or cut short by your shots)
			Stand (self, qvr::vr_foeai_breach_pause.value);
			[[fallthrough]];
		case standing:
			StandStep (self);
			break;
		default:
			if (G->time > self->vr_fb_until || Flat (self->vr_fb_to - self->origin) < 12.0f)
			{
				Stop (self, qvr::vr_foeai_breach_rest.value);
				return false;
			}
			StepTo (self, self->vr_fb_to, d);
			break;
	}
	return true;
}

bool VR_FA_BreachFace (Ent self)
{
	if (self->vr_fb_state != (float)smashing)
	{
		return false;
	}
	FaceWall (self);
	return true;
}

bool VR_FA_BreachBlow (Ent self)
{
	QCPP_VM ();
	if (self->vr_fb_state != (float)smashing)
	{
		return false;
	}
	const float n = self->vr_fb_blow + 1.0f, of = self->vr_fb_blows;
	qvr::blastcarve::Plan p;
	const bool opens = Hole (self, n, of, p);
	char texture[sizeof p.texture];
	q_strlcpy (texture, p.texture, sizeof texture);
	qc::sound (self, qk::CHAN_WEAPON, QS ("shambler/smack.wav"), 1.0f, qk::ATTN_NORM);
	if (qvr::blastcarve::wound (ZA_MOVE (p), -1) != qvr::blastcarve::Outcome::Queued)
	{
		GiveUp (self, "no room for another hole", qvr::vr_foeai_breach_again.value);
		return true;
	}
	self.set (&qfields::vr_fb_blow, n);
	Say (self, opens ? "a blow, and it is open" : "a blow");
	if (n == Blows (self->vr_fb_thick))
	{
		self.set (&qfields::vr_fb_holes, self->vr_fb_holes + 1.0f);
		G->vr_fb_level += 1.0f;
	}
	const glm::vec3 way = self->vr_fb_way, side (-way.y, way.x, 0.0f);
	const float thick = self->vr_fb_thick, s = qbi::min_ (1.0f, n / of);
	const float wide = self->vr_fb_window != 0.0f ? kWindow : Wide (self, way);
	const float tall = self->vr_fb_window != 0.0f ? self->vr_fb_ceil - self->vr_fb_floor : self->maxs.z - self->mins.z;
	glm::vec3 back = self->vr_fb_near + way * (self->vr_fb_gap + HalfAlong (self, way) + thick);
	back.z = self->vr_fb_floor + tall * 0.55f;
	Felt (back, texture, opens ? 1.0f + 0.5f * s : 0.6f + 0.4f * s);
	const float crack = qvr::vr_foeai_breach_crack.value;
	if (!opens && crack > 0.0f)
	{
		// your side of it: a patch broken off where it will open, larger each time, and dust
		const glm::vec3 off = side * (wide * 0.4f * (qbi::random () - 0.5f)) +
		                      glm::vec3 (0.0f, 0.0f, tall * 0.25f * (qbi::random () - 0.5f));
		Bite (back + off, way, wide * (0.45f + 0.5f * s) * crack, qbi::min_ (thick * 0.25f, 3.0f + 7.0f * s), texture);
		for (int i = 0; i < 6; ++i)
		{
			glm::vec3 at = back + way * 2.0f + side * (wide * (2.0f * qbi::random () - 1.0f));
			at.z = self->vr_fb_floor + 24.0f + 64.0f * qbi::random ();
			bi::particle2 (at, way * 0.6f, qk::QVR_PARTICLE_PRESET_SMOKE, 4.0f);
		}
	}
	if (n == of && self->vr_fb_window == 0.0f && qvr::vr_foeai_breach_ragged.value > 0.0f)
	{
		// (the edge it leaves: a bite more on one side, and over its head)
		const float left = qbi::random () < 0.5f ? -1.0f : 1.0f;
		glm::vec3 at = back + side * (left * (wide + 2.0f));
		at.z = self->vr_fb_floor + tall * (0.3f + 0.4f * qbi::random ());
		Bite (at, way, 13.0f + 7.0f * qbi::random (), qbi::min_ (thick, 24.0f), texture);
		at = back - side * (left * wide * 0.5f);
		at.z = qbi::min_ (self->vr_fb_ceil - 4.0f, self->vr_fb_floor + tall + 14.0f);
		Bite (at, way, 12.0f + 7.0f * qbi::random (), qbi::min_ (thick, 20.0f), texture);
	}
	const float hurt = qvr::vr_foeai_breach_hurt.value;
	if (opens && hurt > 0.0f)
	{
		// the rubble it throws: you right behind the wall
		const glm::vec3 behind = self->vr_fb_near +
		                         self->vr_fb_way * (self->vr_fb_gap + HalfAlong (self, self->vr_fb_way) + self->vr_fb_thick);
		RadiusList round (behind, 72.0f);
		for (int i = round.next (); i; i = round.next ())
		{
			const Ent e (i);
			if (((int)e->flags & (int)qk::FL_CLIENT) && e->health > 0.0f &&
			    glm::dot (e->origin - behind, self->vr_fb_way) > 0.0f)
			{
				qc::T_Damage (e, self, self, hurt);
			}
		}
	}
	return true;
}

} // namespace qc
