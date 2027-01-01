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

constexpr int kTries = 9; // walls looked at in one search
constexpr float kNone = 99999.0f; // .vr_fb_score: no wall yet
constexpr float kGap = 10.0f; // units it stands off the wall, with room for it behind it
constexpr float kLift = 6.0f; // what it needs free begins this far over its feet
constexpr float kStep = 18.0f; // what it steps up, and what its steps need free over its head
constexpr float kRoom = 6.0f; // units of room round its body in the last hole
constexpr float kReach = 92.0f; // units: from there its blows reach you
constexpr float kRay = 1400.0f;
constexpr int kExtra = 2; // blows more when it still doesn't fit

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
	self.set (&qfields::vr_fb_hull, self->vr_fb_holes > 0.0f ? 1.0f : 0.0f);
	Stop (self, 1.0f);
}

bool Able (Ent self)
{
	QCPP_VM ();
	return qc::VR_FA_On (qvr::vr_foeai_breach.value) && qvr::geomod::enabled () && qvr::geomod::classified () &&
	       qvr::vr_geomod_impacts.value != 0.0f && qvr::vr_nav.value != 0.0f &&
	       self->vr_fb_holes < qvr::vr_foeai_breach_holes.value && G->vr_fb_level < qvr::vr_foeai_breach_level.value;
}

// A way on foot for its size, feet to feet; its length. `near`: one that ends where its blows reach `to` will do.
bool Walk (Ent self, glm::vec3 from, glm::vec3 to, bool near, float& length)
{
	qvr::nav::PathCorner corner[32];
	bool partial = false;
	const int n = qvr::nav::followPath (self.ed (), from, to, corner, 32, partial, false);
	length = 0.0f;
	if (n <= 0)
	{
		return false;
	}
	for (int i = 1; i < n; i++)
	{
		length += qbi::vlen (corner[i].at - corner[i - 1].at);
	}
	const glm::vec3 left = to - corner[n - 1].at;
	return !partial || (near && Flat (left) < kReach && qbi::fabs (left.z) < 56.0f);
}

// How far its own way to you goes (where a doorway stops it), and where yours would go on from there.
void Ends (Ent self, glm::vec3& end, glm::vec3& on)
{
	qvr::nav::PathCorner corner[32];
	bool partial = false;
	const Ent foe = self->enemy;
	int n = qvr::nav::followPath (self.ed (), Feet (self), Feet (foe), corner, 32, partial, false);
	end = n > 0 ? corner[n - 1].at : Feet (self);
	on = Feet (foe);
	n = qvr::nav::followPath (foe.ed (), end, Feet (foe), corner, 32, partial, false);
	for (int i = 1; i < n; i++)
	{
		if (Flat (corner[i].at - end) > 24.0f)
		{
			on = corner[i].at;
			break;
		}
	}
}

struct Wall
{
	glm::vec3 near; // its origin as it stands before it
	glm::vec3 way; // level, into the wall
	float gap; // from its box there to the wall
	float thick;
	float floor; // the hole's lowest edge
};

bool Meets (glm::dvec3 alo, glm::dvec3 ahi, glm::dvec3 blo, glm::dvec3 bhi)
{
	return alo.x < bhi.x && ahi.x > blo.x && alo.y < bhi.y && ahi.y > blo.y && alo.z < bhi.z && ahi.z > blo.z;
}

// What no shambler breaks: what the explosions leave whole (the doors with a key, the lifts, the gates and their walls,
// the map's outer shell, the sky), any door, lift or button in the way, and a wall a secret or the exit is behind.
const char* Refused (Ent self, const Wall& w)
{
	QCPP_VM ();
	const float half = Wide (self, w.way), tall = self->maxs.z - self->mins.z + kStep + 2.0f;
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
	RadiusList round (at, 224.0f);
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
		else if (qvr::geomod::carvableEntity (NUM_FOR_EDICT (e.ed ())))
		{
			continue;
		}
		const double grow = trigger ? 64.0 : 2.0;
		if (Meets (lo - grow, hi + grow, glm::dvec3 (e->absmin), glm::dvec3 (e->absmax)))
		{
			return trigger ? "a secret or the exit" : "a door or a lift";
		}
	}
	return nullptr;
}

// One wall: from `from` (an origin of its size) along `dir` to what stops a body like its own. `back`: from your side.
// At most 11 traces (counted in .vr_fb_traces), then two paths.
const char* Try (Ent self, glm::vec3 from, glm::vec3 dir, bool back)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	const glm::vec3 lift (0.0f, 0.0f, kLift);
	float traces = 0.0f;
	const auto box = [&] (glm::vec3 a, glm::vec3 b)
	{
		traces += 1.0f;
		bi::tracebox (a + lift, self->mins, self->maxs, b + lift, (float)MOVE_NOMONSTERS, self);
		self.set (&qfields::vr_fb_traces, qbi::max_ (self->vr_fb_traces, traces));
		return G->trace_startsolid == 0.0f && G->trace_allsolid == 0.0f;
	};
	const auto under = [&] (glm::vec3 a, float& z)
	{
		traces += 1.0f;
		bi::traceline (a, a + glm::vec3 (0.0f, 0.0f, self->mins.z - 28.0f), (float)MOVE_NOMONSTERS, self);
		self.set (&qfields::vr_fb_traces, qbi::max_ (self->vr_fb_traces, traces));
		z = G->trace_endpos.z;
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
		// (you against a wall, or round a corner from it: its box, wider than yours, a little aside; this wall again then)
		for (int i = 0; i < 8 && self->vr_fb_aside == glm::vec3 (0.0f); ++i)
		{
			const float a = (float)i * 0.785398f;
			const glm::vec3 aside = glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f) * 24.0f;
			if (box (from + aside, from + aside))
			{
				self.set (&qfields::vr_fb_aside, aside);
				self.set (&qfields::vr_fb_try, self->vr_fb_try - 1.0f);
				return "a little aside";
			}
		}
		return "its start is in something";
	}
	if (G->trace_fraction >= 1.0f || qbi::fabs (G->trace_plane_normal.z) > 0.2f ||
	    (G->trace_ent != G->world && !qvr::geomod::carvableEntity (NUM_FOR_EDICT (G->trace_ent.ed ()))))
	{
		return "no wall ahead";
	}
	const glm::vec3 hit = G->trace_endpos - lift;
	const glm::vec3 way = qbi::normalize (glm::vec3 (-G->trace_plane_normal.x, -G->trace_plane_normal.y, 0.0f));
	const float body = 2.0f * HalfAlong (self, way);
	const float most = qvr::vr_foeai_breach_thick.value;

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

	float walk = 0.0f, on = 0.0f;
	if (!Walk (self, Feet (self), glm::vec3 (w.near.x, w.near.y, floorNear), false, walk) ||
	    walk > qvr::vr_foeai_breach_walk.value || !Walk (self, glm::vec3 (far.x, far.y, floorFar), Feet (foe), true, on))
	{
		return "no way to the wall, or from it to you";
	}
	const float score = w.thick * 3.0f + walk + on * 0.5f;
	if (score >= self->vr_fb_score)
	{
		return "worse than another";
	}
	if (const char* why = Refused (self, w))
	{
		return why;
	}
	self.set (&qfields::vr_fb_score, score);
	self.set (&qfields::vr_fb_near, w.near);
	self.set (&qfields::vr_fb_gap, w.gap);
	self.set (&qfields::vr_fb_way, w.way);
	self.set (&qfields::vr_fb_thick, w.thick);
	self.set (&qfields::vr_fb_floor, w.floor);
	return "good";
}

// One wall of its search, and what came of it (vr_agrunt_debug 2).
void Tried (Ent self, glm::vec3 from, glm::vec3 dir, bool back)
{
	from = from + self->vr_fb_aside;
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

// The next wall of its search: the straight way to you, the doorway that stops it, the walls round you.
void Look (Ent self)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	const int k = (int)self->vr_fb_try;
	self.set (&qfields::vr_fb_try, (float)(k + 1));
	if (k <= 3 && self->vr_fb_asidefor != (float)k)
	{
		self.set (&qfields::vr_fb_aside, glm::vec3 (0.0f)); // (each start its own; from the fourth on it is you)
	}
	self.set (&qfields::vr_fb_asidefor, (float)k);
	const glm::vec3 up (0.0f, 0.0f, -self->mins.z);
	const glm::vec3 you = Feet (foe) + up;
	if (k == 0)
	{
		Tried (self, self->origin, you - self->origin, false);
		return;
	}
	glm::vec3 end, on;
	Ends (self, end, on);
	if (k == 1 || k == 2)
	{
		Tried (self, end + up, (k == 1 ? you : on + up) - (end + up), false);
		return;
	}
	constexpr float turn[kTries - 3] = {0.0f, 45.0f, -45.0f, 90.0f, -90.0f, 180.0f};
	const float yaw = bi::vectoyaw (end + up - you) + turn[k - 3];
	// (along the map's axes, as most walls lie)
	const float a = qbi::floor (yaw / 45.0f + 0.5f) * 45.0f * 0.0174532925f;
	Tried (self, you, glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f), true);
}

void Think (Ent self)
{
	QCPP_VM ();
	if (self->vr_fb_state == (float)looking)
	{
		if (self->vr_fb_try < (float)kTries)
		{
			Look (self);
			return;
		}
		if (self->vr_fb_score >= kNone)
		{
			GiveUp (self, "no wall it could break leads to you", qvr::vr_foeai_breach_again.value);
			return;
		}
		self.set (&qfields::vr_fb_state, (float)going);
		self.set (&qfields::vr_fb_end, G->time + 6.0f + qvr::vr_foeai_breach_walk.value / 100.0f);
		self.set (&qfields::vr_fb_blow, 0.0f);
		Mark (self);
		self.set (&qfields::vr_fb_blows, 2.0f + qbi::ceil (self->vr_fb_thick / 32.0f));
		self.set (&qfields::vr_fb_until, G->time);
		Say (self, "to a wall, to break it");
		return;
	}
	if (G->time < self->vr_fb_next)
	{
		return;
	}
	self.set (&qfields::vr_fb_next, G->time + 0.4f + 0.3f * qbi::random ());
	const Ent foe = self->enemy;
	const bool told = G->time < self->vr_fb_gave_till && qbi::vlen (foe->origin - self->vr_fb_gave) < 192.0f;
	if (told || !Able (self) || bi::navreach (self, foe) != 0.0f)
	{
		self.set (&qfields::vr_fb_noway, 0.0f);
		return;
	}
	if (self->vr_fb_noway == 0.0f)
	{
		self.set (&qfields::vr_fb_noway, G->time);
		self.set (&qfields::vr_fb_hull, 1.0f); // (made meanwhile, on the pool)
		return;
	}
	const float eager = qbi::max_ (0.3f, qvr::vr_foeai.value * qc::VR_AGAI_Skill (0.7f, 1.0f, 1.3f));
	float lo[3], hi[3]; // (its hull made of the brushes is there: every place inside is solid to the map's own)
	if (G->time - self->vr_fb_noway >= qvr::vr_foeai_breach_wait.value / eager &&
	    qvr::hull::moveBox (self.ed (), &self->mins.x, &self->maxs.x, lo, hi))
	{
		self.set (&qfields::vr_fb_state, (float)looking);
		self.set (&qfields::vr_fb_try, 0.0f);
		self.set (&qfields::vr_fb_score, kNone);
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

void Stand (Ent self, float seconds)
{
	QCPP_VM ();
	self.set (&qfields::vr_fb_state, (float)standing);
	self.set (&qfields::vr_fb_until, G->time + seconds);
}

void GoStep (Ent self, float d)
{
	QCPP_VM ();
	const glm::vec3 near = self->vr_fb_near;
	const float left = Flat (near - self->origin);
	const float yaw = left < 64.0f || !self->vr_fb_mark ? -1.0f : bi::navsteer (self, self->vr_fb_mark);
	const bool stepped = yaw < 0.0f ? StepTo (self, near, d)
	                                : qc::VR_NAV_Follow (self, yaw, qc::VR_HitReact_Dist (self, d)) != 0.0f;
	if (left < 6.0f || (!stepped && left < 24.0f))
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
	else if (G->time > self->vr_fb_until + 2.0f)
	{
		self.set (&qfields::vr_fb_bad, near);
		GiveUp (self, "it gets no nearer to the wall", 2.0f);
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
	// (its standing frames in the run's place: no run on the spot)
	self.set (&qfields::frame, (float)((int)(G->time * 10.0f) % 17));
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
		if (blow >= 2.0f + qbi::ceil (self->vr_fb_thick / 32.0f) + (float)kExtra)
		{
			GiveUp (self, "the wall holds", qvr::vr_foeai_breach_again.value);
			return;
		}
		self.set (&qfields::vr_fb_blows, blow + 1.0f);
	}
	else if (blow == 0.0f && bi::navreach (self, self->enemy) > 0.0f)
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
	const bool last = s >= 1.0f;
	const glm::vec3 way = self->vr_fb_way, side (-way.y, way.x, 0.0f);
	const float body = HalfAlong (self, way), thick = self->vr_fb_thick;
	const float tall = self->maxs.z - self->mins.z + kStep + 2.0f;
	const float wide = Wide (self, way) * (0.35f + 0.65f * s);
	const float low = self->vr_fb_floor + (1.0f - s) * 44.0f, high = self->vr_fb_floor + tall - (1.0f - s) * 26.0f;
	const bool opens = last || s * 1.6f >= 1.0f;
	const float front = -6.0f, rear = opens ? thick + 6.0f : thick * s * 1.6f;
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
	constexpr float round[] = {0.0f, 38.0f, 66.0f, 92.0f, 118.0f, 146.0f, 180.0f, 222.0f, 270.0f, 316.0f};
	for (const float at : round)
	{
		const bool corner = at == 38.0f || at == 66.0f || at == 118.0f || at == 146.0f || at > 200.0f;
		if (last && at > 200.0f)
		{
			continue;
		}
		const float a = (at + 16.0f * (qbi::random () - 0.5f)) * 0.0174532925f;
		const float b = 20.0f * (qbi::random () - 0.5f) * 0.0174532925f;
		const glm::vec3 out = (side * qbi::cos (a) + glm::vec3 (0.0f, 0.0f, qbi::sin (a))) * qbi::cos (b) +
		                      way * qbi::sin (b);
		// (a crater is round: its corners cut off; a way through holds the box)
		facet (out, (last || !corner) ? 3.0f * qbi::random () : -0.24f * (wide + half));
	}
	if (last)
	{
		facet (glm::vec3 (0.0f, 0.0f, -1.0f), 0.0f);
	}
	const glm::vec3 ext = glm::vec3 (qbi::fabs (side.x), qbi::fabs (side.y), 0.0f) * (wide + 14.0f) +
	                      glm::vec3 (qbi::fabs (way.x), qbi::fabs (way.y), 0.0f) * deep +
	                      glm::vec3 (0.0f, 0.0f, half + 14.0f);
	p.lo = glm::dvec3 (mid - ext);
	p.hi = glm::dvec3 (mid + ext);
	if (last)
	{
		p.lo.z = (double)low;
	}
	p.shape.kind = qvr::deform::ShapeKind::Sphere;
	p.shape.a = p.shape.b = p.centre = glm::dvec3 (mid);
	p.shape.radius = qbi::vlen (ext) + 0.5;
	p.normal = glm::dvec3 (-way);
	p.radius = (double)((wide + half) * 0.5f);
	p.seed = (za::U32)(qbi::random () * 1000000.0f);
	// the wall's own texture, beside an opening in it too
	constexpr float across[] = {0.0f, 0.8f, -0.8f};
	for (const float u : across)
	{
		if (qvr::geomod::textureAt (glm::dvec3 (face + side * (u * Wide (self, way))), p.normal, p.texture))
		{
			break;
		}
	}
	return opens;
}
} // namespace

namespace qc
{

void VR_FA_HuntFrame ()
{
	QCPP_VM ();
	const Ent you = qc::VR_Player ();
	if (!you || you->health <= 0.0f || ((int)you->flags & (int)qk::FL_NOTARGET))
	{
		return;
	}
	for (Ent e = bi::nextent (you); e; e = bi::nextent (e))
	{
		// (on its feet: its start is over)
		if (((int)e->flags & (int)qk::FL_MONSTER) && e->health > 0.0f && !e->enemy && e->th_run &&
		    ((int)e->flags & (int)qk::FL_ONGROUND))
		{
			const game::SelfScope selfScope (e);
			e.set (&qfields::enemy, you);
			qc::FoundTarget (e);
		}
	}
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
	if (phase == idle || phase == looking)
	{
		Think (self);
		return false;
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
		if (phase == going && bi::navreach (self, foe) > 0.0f)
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
	qc::sound (self, qk::CHAN_WEAPON, QS ("shambler/smack.wav"), 1.0f, qk::ATTN_NORM);
	if (qvr::blastcarve::wound (ZA_MOVE (p), -1) != qvr::blastcarve::Outcome::Queued)
	{
		GiveUp (self, "no room for another hole", qvr::vr_foeai_breach_again.value);
		return true;
	}
	self.set (&qfields::vr_fb_blow, n);
	Say (self, opens ? "a blow, and it is open" : "a blow");
	if (n == of)
	{
		self.set (&qfields::vr_fb_holes, self->vr_fb_holes + 1.0f);
		G->vr_fb_level += 1.0f;
	}
	if (!opens)
	{
		// (nothing to see of it on your side yet: the blow shakes dust off the wall there)
		const glm::vec3 way = self->vr_fb_way, side (-way.y, way.x, 0.0f);
		const glm::vec3 back = self->vr_fb_near + way * (self->vr_fb_gap + HalfAlong (self, way) + self->vr_fb_thick + 2.0f);
		const float wide = Wide (self, way);
		for (int i = 0; i < 8; ++i)
		{
			glm::vec3 at = back + side * (wide * (2.0f * qbi::random () - 1.0f));
			at.z = self->vr_fb_floor + 24.0f + 64.0f * qbi::random ();
			bi::particle2 (at, way * 1.5f, qk::QVR_PARTICLE_PRESET_BULLETPUFF, 24.0f);
			bi::particle2 (at, way * 0.6f, qk::QVR_PARTICLE_PRESET_SMOKE, 3.0f);
		}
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
