// vr_foeai_climb_down.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): fiends leap down at you from a ledge.
//
// A fiend after you that stands above you, with no way on foot down to you (or a long one, or one that drops off the ledge
// anyway), looks for where to leap from: where it stands, then along its floor, your side first, to where that floor ends
// or something low stands in the way. There it works out its leap: an arc under gravity from that place to just short of
// where you will be, its box clear of everything on it, a dry floor under its end and a way on from there. You too near under
// the ledge, or out of reach: it only hops down off the edge, and goes on after you on foot.
//
// It runs to that place, crouches, and goes; the leap is worked out again as it leaves, for you have moved. An entity of its
// own (`vr_fiendleap`, .vr_fc_rig as the climb's) sees it through every server frame: its frames (its own leap's), its body
// along the arc, its feet first at the end, the crouch that takes the landing. Its flight is the engine's: velocity and gravity.
// Everything is in the two entities' fields: a save in mid-leap loads as it was.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "bspfile.h"
#include "decls/vr_foeai.h"
#include "decls/vr_foeai_climb.h"
#include "decls/ad_mon.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_demon.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_foeai_climb_down.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_nav.hpp"
#include "console.h"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace
{
using game::Ent;
namespace bi = game::bi;

// .vr_fc_state, after the climb's (vr_foeai_climb.cpp)
enum State : int
{
	toEdge = 6, // running to where it leaps from
	crouch = 7,
	flies = 8,
	lands = 9,
};

// .vr_fd_kind, its rig's
enum Kind : int
{
	atYou = 0,
	hop = 1, // only down off the edge
	nearer = 2, // no leap: to the end of its way towards you, to look again from there
};

constexpr float kFloor = 0.7f; // a face this level is a floor
constexpr float kLeast = 42.0f; // units: you less than this under it, its usual leap reaches you (CheckDemonJump)
constexpr float kAsk = 0.8f; // s between two looks for a way on foot, about
constexpr int kWays = 16; // directions looked along
constexpr float kStride = 32.0f; // units between two places the floor is looked for
constexpr int kStrides = 8; // ... so many a step
constexpr float kFarthest = 640.0f; // how far from it the edge may be
constexpr float kSlowest = 110.0f; // units a second: slower, it doesn't clear the edge
constexpr float kHopSpeed = 170.0f;
constexpr float kHopUp = 140.0f;
constexpr float kOverRail = 290.0f; // units a second up: over a railing
constexpr float kFromRail = 40.0f; // units it starts behind one
constexpr int kPieces = 8; // of an arc: a box each
constexpr float kAside = 44.0f; // units beside you
constexpr float kApart = 40.0f; // two fiends' landings
constexpr float kAfter = 0.3f; // s between two fiends' leaps
constexpr float kCrouchFor = 0.28f;
constexpr float kCrouchFrame = 27.0f; // $leap1 .. $leap3
constexpr float kLeapFrame = 30.0f; // $leap4 ..
constexpr float kLandFrame = 37.0f; // $leap11, $leap12

const glm::vec3 kUp (0.0f, 0.0f, 1.0f);

float Flat (glm::vec3 v)
{
	v.z = 0.0f;
	return qbi::vlen (v);
}

glm::vec3 Level (glm::vec3 v)
{
	v.z = 0.0f;
	return qbi::normalize (v);
}

glm::vec3 Feet (Ent e)
{
	return e->origin + kUp * e->mins.z;
}

float Smooth (float u)
{
	u = qbi::max_ (0.0f, qbi::min_ (1.0f, u));
	return u * u * (3.0f - 2.0f * u);
}

float Gravity (Ent self)
{
	return qbi::max_ (1.0f, ::sv_gravity.value) * (self->gravity != 0.0f ? self->gravity : 1.0f);
}

void Say (Ent self, const char* const what)
{
	if (qvr::vr_agrunt_debug.value != 0.0f)
	{
		Con_DPrintf ("foeai: fiend %d: way %.0f: %s\n", NUM_FOR_EDICT (self.ed ()), self->vr_fd_dir, what);
	}
}

// The floor under `at`, `far` units down at most.
bool FloorUnder (glm::vec3 at, float far, Ent pass, glm::vec3& out)
{
	QCPP_VM ();
	bi::traceline (at, at - kUp * far, 1.0f, pass);
	out = G->trace_endpos;
	return G->trace_startsolid == 0.0f && G->trace_fraction < 1.0f && G->trace_plane_normal.z >= kFloor;
}

// How far its way on foot is, its drops off ledges counted (`drops`); -1 none, 0 not known.
float Way (Ent self, glm::vec3 from, glm::vec3 to, bool& drops, glm::vec3* const end = nullptr)
{
	constexpr int most = 32;
	qvr::nav::PathCorner path[most];
	bool partial = false;
	drops = false;
	const int n = qvr::nav::followPath (self.ed (), from, to, path, most, partial);
	if (n <= 0)
	{
		return 0.0f;
	}
	float far = 1.0f;
	for (int i = 1; i < n; i++)
	{
		far += qbi::vlen (path[i].at - path[i - 1].at);
		drops = drops || path[i - 1].link == qvr::nav::LinkKind::drop;
	}
	const glm::vec3 last = path[n - 1].at;
	if (end)
	{
		*end = last;
	}
	return (partial && Flat (last - to) > 64.0f) || qbi::fabs (last.z - to.z) > 48.0f ? -1.0f : far;
}

// It gets down to you on foot, and not much later than by a leap.
bool WalksDown (Ent self, Ent foe)
{
	const float reach = bi::navreach (self, foe);
	if (reach == 0.0f)
	{
		return false;
	}
	if (reach < 0.0f)
	{
		return qvr::vr_nav.value != 0.0f; // (not known yet)
	}
	bool drops = false;
	const float far = Way (self, Feet (self), Feet (foe), drops);
	const bool walks = far >= 0.0f && !drops && far <= qvr::vr_foeai_climb_down_detour.value;
	if (walks)
	{
		Say (self, "it walks down");
	}
	return walks;
}

bool InHurt (Ent self, glm::vec3 at)
{
	QCPP_VM ();
	const glm::vec3 lo = at + self->mins, hi = at + self->maxs;
	for (Ent e = bi::find (G->world, fld::classname, QS ("trigger_hurt")); e;
	     e = bi::find (e, fld::classname, QS ("trigger_hurt")))
	{
		if (e->solid == qk::SOLID_TRIGGER && lo.x < e->absmax.x && hi.x > e->absmin.x && lo.y < e->absmax.y &&
		    hi.y > e->absmin.y && lo.z < e->absmax.z && hi.z > e->absmin.z)
		{
			return true;
		}
	}
	return false;
}

// Its box may come down at `at` (its origin, on a floor): dry, nothing that hurts, a way on to you.
bool LandsWell (Ent self, Ent foe, glm::vec3 at)
{
	const glm::vec3 feet = at + kUp * self->mins.z;
	const float wet = bi::pointcontents (feet + kUp * 2.0f);
	if ((wet != CONTENTS_EMPTY && wet != CONTENTS_WATER) || InHurt (self, at))
	{
		Say (self, "it would land in something that hurts");
		return false;
	}
	bool drops = false;
	const float way = Way (self, feet, Feet (foe), drops);
	const glm::vec3 to = Feet (foe) - feet;
	if (way < 0.0f || (way == 0.0f && (Flat (to) > 200.0f || qbi::fabs (to.z) > 60.0f)))
	{
		Say (self, "no way on from where it would land");
		return false;
	}
	return true;
}

// The leap from `from` at `v`, seen through: nothing in its way but you, and where it ends. At most ten boxes.
bool Clear (Ent self, Ent foe, glm::vec3 from, glm::vec3 v, float takes, glm::vec3& land)
{
	QCPP_VM ();
	const float g = Gravity (self);
	const float dt = takes / (float)kPieces;
	glm::vec3 at = from + kUp;
	for (int i = 1; i <= kPieces + 2; i++)
	{
		const float t = dt * (float)i;
		const glm::vec3 next = from + v * t + kUp * (1.0f - 0.5f * g * t * t);
		bi::tracebox (at, self->mins, self->maxs, next, 0.0f, self);
		if (G->trace_startsolid != 0.0f)
		{
			Say (self, "no room for its leap");
			return false;
		}
		if (G->trace_fraction < 1.0f)
		{
			land = G->trace_endpos;
			const Ent hit = G->trace_ent;
			const bool level = G->trace_plane_normal.z >= kFloor;
			if (hit != foe && level && hit->takedamage == 0.0f)
			{
				return true;
			}
			if (hit != foe && (level || i < kPieces - 1 || Flat (land - foe->origin) > 80.0f))
			{
				Say (self, "something in the way of its leap");
				return false;
			}
			// (you, or the wall at your back: down from there)
			bi::tracebox (land, self->mins, self->maxs, land - kUp * 120.0f, 1.0f, self);
			land = G->trace_endpos;
			return G->trace_startsolid == 0.0f && G->trace_fraction < 1.0f && G->trace_plane_normal.z >= kFloor;
		}
		at = next;
	}
	Say (self, "no floor where it would land");
	return false;
}

// Seconds in the air, going up at `up` and coming down `deep` units lower.
float Takes (float g, float up, float deep)
{
	return (up + za::sqrt (qbi::max_ (0.0f, up * up + 2.0f * g * deep))) / g;
}

// A leap from `from` (its origin there) that ends at you.
bool AtYou (Ent self, glm::vec3 from, glm::vec3& v, glm::vec3& land, float& takes)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	glm::vec3 floor;
	if (!FloorUnder (foe->origin, 420.0f, foe, floor))
	{
		return false;
	}
	const float deep = from.z + self->mins.z - floor.z;
	if (deep < kLeast || deep > qvr::vr_foeai_climb_down_height.value)
	{
		return false;
	}
	const float g = Gravity (self), fastest = qbi::max_ (kSlowest, qvr::vr_foeai_climb_down_speed.value);
	// (straight at you; else to one side of you, somebody beside you; else a higher or a flatter one: each look another)
	const float side = qbi::random () < 0.5f ? kAside : -kAside;
	const float first = self->vr_fd_rail != 0.0f ? kOverRail : 170.0f;
	const float ups[] = {first, first, qbi::random () < 0.5f ? 260.0f : 90.0f};
	for (int i = 0; i < 3; i++)
	{
		const float up = ups[i];
		takes = Takes (g, up, deep);
		// (where you will be; a wall stops you as well)
		glm::vec3 run = foe->velocity * qbi::min_ (0.7f, takes * 0.7f);
		run.z = 0.0f;
		bi::traceline (foe->origin, foe->origin + run, 1.0f, foe);
		glm::vec3 to = G->trace_endpos - from, way = Level (to);
		if (i == 1)
		{
			to += glm::vec3 (way.y, -way.x, 0.0f) * side;
			way = Level (to);
		}
		const float falls = g * takes - up;
		// (just short of you: its claws and chest meet yours, not its feet your head)
		const float far = Flat (to);
		float speed = far / takes;
		const float shorter = 30.0f - 26.0f * qbi::min_ (1.0f, speed / qbi::max_ (1.0f, falls));
		speed = qbi::max_ (kSlowest, (far - shorter) / takes);
		if (speed > fastest)
		{
			continue;
		}
		v = way * speed + kUp * up;
		if (Clear (self, foe, from, v, takes, land) && Flat (land - foe->origin) < 130.0f &&
		    qbi::fabs (land.z + self->mins.z - floor.z) < 48.0f && LandsWell (self, foe, land))
		{
			return true;
		}
	}
	return false;
}

// Down off the edge, and no more.
bool Hop (Ent self, glm::vec3 from, glm::vec3 way, glm::vec3& v, glm::vec3& land, float& takes)
{
	const Ent foe = self->enemy;
	constexpr float speeds[] = {kHopSpeed, kSlowest};
	for (const float speed : speeds)
	{
		glm::vec3 floor;
		const float limit = qvr::vr_foeai_climb_down_height.value;
		const float feet = from.z + self->mins.z;
		if (!FloorUnder (from + way * (speed * 0.75f), limit + 60.0f, self, floor))
		{
			continue;
		}
		const float up = self->vr_fd_rail != 0.0f ? kOverRail : kHopUp;
		v = way * speed + kUp * up;
		takes = Takes (Gravity (self), up, qbi::max_ (0.0f, feet - floor.z));
		if (Clear (self, foe, from, v, takes, land))
		{
			const float deep = feet - (land.z + self->mins.z);
			if (deep >= kLeast * 0.7f && deep <= limit && LandsWell (self, foe, land))
			{
				return true;
			}
		}
	}
	return false;
}

// Another fiend's leap in the way of one to `land`: as near in time, or the same place.
bool Crowded (Ent self, glm::vec3 land, bool going)
{
	QCPP_VM ();
	for (Ent e = bi::find (G->world, fld::classname, QS ("vr_fiendleap")); e;
	     e = bi::find (e, fld::classname, QS ("vr_fiendleap")))
	{
		if (e->owner == self || e->vr_fd_kind == (float)nearer)
		{
			continue;
		}
		const float state = e->owner->vr_fc_state;
		if (going ? (state == (float)flies && (G->time < e->vr_fc_at + kAfter || Flat (e->vr_fc_land - land) < kApart)) ||
		                (state == (float)lands && Flat (e->vr_fc_land - land) < kApart)
		          : Flat (e->origin - land) < kApart * 0.6f) // (the place it leaps from)
		{
			return true;
		}
	}
	return false;
}

void Begin (Ent self, glm::vec3 from, Kind kind)
{
	QCPP_VM ();
	const Ent r = bi::spawn ();
	r.set (&qfields::classname, QS ("vr_fiendleap"));
	r.set (&qfields::mins, self->mins);
	r.set (&qfields::maxs, self->maxs);
	bi::setorigin (r, from);
	r.set (&qfields::owner, self);
	r.set (&qfields::vr_fd_kind, (float)kind);
	r.set (&qfields::vr_fd_way, self->vr_fd_way);
	r.set (&qfields::vr_fc_at, G->time);
	r.set (&qfields::think, game::Fn (fnum::VR_FC_DownRig));
	r.set (&qfields::nextthink, G->time + 0.05f);
	self.set (&qfields::vr_fc_rig, r);
	self.set (&qfields::vr_fc_state, (float)toEdge);
}

// It thinks of it afresh, not before `wait` seconds.
void Afresh (Ent self, float wait)
{
	QCPP_VM ();
	self.set (&qfields::vr_fd_since, 0.0f);
	self.set (&qfields::vr_fd_dir, -1.0f);
	self.set (&qfields::vr_fd_look, 0.0f);
	self.set (&qfields::vr_fd_rail, 0.0f);
	self.set (&qfields::vr_fd_next, G->time + wait);
}

// Over, whatever ended it: the fiend is its own again.
void End (Ent g, Ent r, float wait)
{
	QCPP_VM ();
	if (g->vr_fc_state > (float)toEdge)
	{
		if (g->touch == game::Fn (fnum::VR_FC_DownTouch))
		{
			g.set (&qfields::touch, r->vr_fd_touch);
		}
		if (g->think == game::Fn (fnum::VR_FC_Hang))
		{
			g.set (&qfields::think, r->vr_fc_think);
			g.set (&qfields::nextthink, G->time + 0.05f);
		}
		if (g->vr_knockdown == 0.0f && g->health > 0.0f && g->vr_parry_stagger_until <= G->time)
		{
			g.set (&qfields::angles, glm::vec3 (0.0f, g->angles.y, 0.0f));
		}
	}
	g.set (&qfields::vr_fc_state, 0.0f);
	g.set (&qfields::vr_fc_rig, G->world);
	Afresh (g, wait);
	bi::remove (r);
}

// It gathers itself for the leap.
void Crouch (Ent g, Ent r)
{
	QCPP_VM ();
	g.set (&qfields::vr_fc_state, (float)crouch);
	r.set (&qfields::vr_fc_at, G->time);
	r.set (&qfields::vr_fc_think, g->think);
	r.set (&qfields::vr_fd_touch, g->touch);
	r.set (&qfields::nextthink, G->time + 0.001f);
	g.set (&qfields::think, game::Fn (fnum::VR_FC_Hang));
	g.set (&qfields::nextthink, G->time + 0.1f);
	g.set (&qfields::frame, kCrouchFrame);
	qc::sound (g, qk::CHAN_VOICE, QS ("demon/djump.wav"), 1.0f, qk::ATTN_NORM);
}

// Off it goes, from where it is now, at where you are now. False: not from here.
bool Launch (Ent g, Ent r)
{
	QCPP_VM ();
	glm::vec3 v, land;
	float takes = 0.0f;
	bool at = AtYou (g, g->origin, v, land, takes);
	const bool goes = at || Hop (g, g->origin, r->vr_fd_way, v, land, takes);
	if (!goes || Crowded (g, land, true))
	{
		r.set (&qfields::vr_fd_again, G->time + 0.1f);
		return G->time < r->vr_fc_at + (goes ? 1.2f : 0.6f); // (it waits, crouched: one of its own in the air)
	}
	g.set (&qfields::vr_fc_state, (float)flies);
	r.set (&qfields::vr_fd_kind, (float)(at ? atYou : hop));
	r.set (&qfields::vr_fc_at, G->time);
	r.set (&qfields::vr_fc_land, land);
	r.set (&qfields::vr_fc_from, g->origin);
	r.set (&qfields::vr_fc_yaw, bi::vectoyaw (v));
	r.set (&qfields::vr_fd_takes, takes);
	g.set (&qfields::touch, game::Fn (fnum::VR_FC_DownTouch));
	bi::setorigin (g, g->origin + kUp);
	g.set (&qfields::velocity, v);
	g.set (&qfields::flags, (float)((int)g->flags & ~(int)qk::FL_ONGROUND));
	g.set (&qfields::vr_fall_time, G->time + 0.5f);
	qc::VR_AG_Log (at ? QS ("foeai: leaps down at you") : QS ("foeai: leaps down off the edge"));
	return true;
}

// On its way to where it leaps from: a step of its run.
bool ToEdge (Ent self, float dist)
{
	QCPP_VM ();
	const Ent r = self->vr_fc_rig, foe = self->enemy;
	if (!r || r->owner != self)
	{
		self.set (&qfields::vr_fc_state, 0.0f);
		return false;
	}
	if (!foe || Feet (self).z - Feet (foe).z < kLeast * 0.7f)
	{
		End (self, r, 0.2f); // (you have come up)
		return false;
	}
	const bool ground = ((int)self->flags & (int)qk::FL_ONGROUND) != 0;
	const glm::vec3 to = r->origin - self->origin;
	const float far = Flat (to);
	const bool there = far < 10.0f || (far < 40.0f && r->vr_fc_stall > 0.05f);
	if (r->vr_fd_kind == (float)nearer)
	{
		if (there || r->vr_fc_stall > 0.8f)
		{
			End (self, r, 0.0f);
			return false;
		}
	}
	else if (ground)
	{
		// (now and then: from here, already?)
		glm::vec3 v, land;
		float takes = 0.0f;
		r.set (&qfields::vr_fd_beat, r->vr_fd_beat + 1.0f);
		if (there || (far < 120.0f && ((int)r->vr_fd_beat & 1) && AtYou (self, self->origin, v, land, takes)))
		{
			Crouch (self, r);
			return true;
		}
	}
	self.set (&qfields::vr_nav_melee, 0.0f);
	float yaw = far < 64.0f ? -1.0f : bi::navsteer (self, r);
	if (yaw < 0.0f)
	{
		yaw = bi::vectoyaw (to);
	}
	else if (bi::navlink (self) == 2.0f)
	{
		return true;
	}
	self.set (&qfields::ideal_yaw, yaw);
	bi::ChangeYaw ();
	const float step = qbi::min_ (dist, qbi::max_ (4.0f, far));
	if (bi::walkmove (yaw, step) != 0.0f || (step > 8.0f && bi::walkmove (yaw, 8.0f) != 0.0f) ||
	    bi::walkmove (yaw + 45.0f, step) != 0.0f || bi::walkmove (yaw - 45.0f, step) != 0.0f)
	{
		r.set (&qfields::vr_fc_stall, qbi::max_ (0.0f, r->vr_fc_stall - 0.05f));
		return true;
	}
	r.set (&qfields::vr_fc_stall, r->vr_fc_stall + 0.1f);
	if (r->vr_fc_stall > 0.6f)
	{
		// (stuck: one of its own in the way, something low; from here, if it can)
		glm::vec3 v, land;
		float takes = 0.0f;
		if (ground &&
		    (AtYou (self, self->origin, v, land, takes) || Hop (self, self->origin, r->vr_fd_way, v, land, takes)))
		{
			Crouch (self, r);
			return true;
		}
		Say (self, "stuck on its way to the edge");
		End (self, r, 0.5f);
	}
	return true;
}

// The next way to look along. All of them looked along: to the end of its way towards you, once; else a rest.
void NextWay (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::vr_fd_look, 0.0f);
	self.set (&qfields::vr_fd_rail, 0.0f);
	self.set (&qfields::vr_fd_dir, self->vr_fd_dir + 1.0f);
	if (self->vr_fd_dir < (float)kWays)
	{
		return;
	}
	const bool went = self->vr_fd_went != 0.0f;
	bool drops = false;
	glm::vec3 end = Feet (self);
	(void)Way (self, Feet (self), Feet (self->enemy), drops, &end);
	self.set (&qfields::vr_fd_went, went ? 0.0f : 1.0f);
	if (!went && !drops && Flat (end - self->origin) > 64.0f)
	{
		Say (self, "no edge near: nearer to you first");
		Begin (self, end - kUp * self->mins.z, nearer);
		return;
	}
	Say (self, "nowhere to leap down from");
	Afresh (self, 0.5f + 0.5f * qbi::random ());
}

// Along its own floor, a few strides a step, to where it ends, or to something in its way: from there?
void March (Ent self)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	if (self->vr_fd_look == 0.0f)
	{
		const int k = (int)self->vr_fd_dir;
		const float off = (float)((k + 1) / 2) * (360.0f / (float)kWays) * ((k & 1) ? self->vr_fd_side : -self->vr_fd_side);
		bi::makevectors (glm::vec3 (0.0f, bi::vectoyaw (foe->origin - self->origin) + off, 0.0f));
		self.set (&qfields::vr_fd_way, G->v_forward);
		self.set (&qfields::vr_fd_from, Feet (self));
		self.set (&qfields::vr_fd_look, 1.0f);
	}
	const glm::vec3 way = self->vr_fd_way;
	glm::vec3 at = self->vr_fd_from;
	bool ends = false;
	for (int i = 0; i < kStrides && !ends; i++)
	{
		const glm::vec3 to = at + way * kStride;
		glm::vec3 floor;
		bi::traceline (at + kUp * 24.0f, to + kUp * 24.0f, 1.0f, self);
		if (G->trace_fraction < 1.0f || G->trace_startsolid != 0.0f)
		{
			// (a wall, or a railing it gets over?)
			const float far = kStride * G->trace_fraction;
			bi::traceline (at + kUp * 66.0f, to + way * kStride + kUp * 66.0f, 1.0f, self);
			if (G->trace_fraction < 1.0f || G->trace_startsolid != 0.0f)
			{
				NextWay (self);
				return;
			}
			at += way * far;
			self.set (&qfields::vr_fd_rail, 1.0f);
			ends = true;
		}
		else if (!FloorUnder (to + kUp * 24.0f, 44.0f, self, floor))
		{
			// (the edge is in this stride)
			for (int j = 1; j < 4 && FloorUnder (at + way * 8.0f + kUp * 24.0f, 44.0f, self, floor); j++)
			{
				at = floor;
			}
			ends = true;
		}
		else
		{
			at = floor;
			if (Flat (at - self->origin) > kFarthest)
			{
				NextWay (self);
				return;
			}
		}
	}
	self.set (&qfields::vr_fd_from, at);
	if (!ends)
	{
		return;
	}
	// where its whole box still stands
	const float back = self->maxs.x * (qbi::fabs (way.x) + qbi::fabs (way.y)) + 2.0f +
	                   (self->vr_fd_rail != 0.0f ? kFromRail : 0.0f);
	const float gone = Flat (at - self->origin);
	const glm::vec3 over = at - way * qbi::min_ (back, gone) + kUp * (20.0f - self->mins.z);
	bi::tracebox (over, self->mins, self->maxs, over - kUp * 44.0f, 1.0f, self);
	if (G->trace_startsolid != 0.0f || G->trace_fraction >= 1.0f || G->trace_plane_normal.z < kFloor)
	{
		Say (self, "no room at the edge");
		NextWay (self);
		return;
	}
	const glm::vec3 from = G->trace_endpos;
	glm::vec3 v, land;
	float takes = 0.0f;
	if (Crowded (self, from, false))
	{
		Say (self, "another leaps from there");
		NextWay (self);
		return;
	}
	const bool you = AtYou (self, from, v, land, takes);
	if (!you && !Hop (self, from, way, v, land, takes))
	{
		NextWay (self);
		return;
	}
	if (qvr::vr_agrunt_debug.value != 0.0f)
	{
		Con_DPrintf ("foeai: fiend %d: to leap %s from %.0f %.0f %.0f to %.0f %.0f %.0f, %.2f s, %.0f u/s (way %.0f)\n",
		             NUM_FOR_EDICT (self.ed ()),
		             you ? "at you" : "down",
		             from.x,
		             from.y,
		             from.z,
		             land.x,
		             land.y,
		             land.z,
		             takes,
		             Flat (v),
		             self->vr_fd_dir);
	}
	self.set (&qfields::vr_fd_went, 0.0f);
	Begin (self, from, you ? atYou : hop);
}

// Its body along its arc, its hind legs under it again as it comes down.
float FlightPitch (Ent g, float left)
{
	const float along = za::atan2 (g->velocity.z, qbi::max_ (60.0f, Flat (g->velocity))) * 57.29578f;
	const float dive = qbi::max_ (-44.0f, qbi::min_ (0.0f, along * 0.6f - 12.0f));
	const float w = Smooth ((left - 0.04f) / 0.2f);
	return dive * w + 6.0f * (1.0f - w);
}
} // namespace

namespace qc
{

// Its touch in the air: its own leap's blow (Demon_JumpTouch, AD's), once.
void VR_FC_DownTouch ()
{
	QCPP_FN (VR_FC_DownTouch);
	const Ent g = G->self, other = G->other;
	const Ent r = g->vr_fc_rig;
	if (g->health <= 0.0f || !r || r->owner != g || other->takedamage == 0.0f || r->vr_fd_blow != 0.0f ||
	    qbi::vlen (g->velocity) <= 300.0f || (other != g->enemy && ((int)other->flags & (int)qk::FL_MONSTER)))
	{
		return; // (one of its own in its way: not hurt)
	}
	r.set (&qfields::vr_fd_blow, 1.0f);
	if (g->th_run == game::Fn (fnum::ad_demon1_run1))
	{
		qc::ad_Demon_JumpTouch ();
	}
	else
	{
		qc::Demon_JumpTouch ();
	}
	if (qc::VR_Leap_BlowEnded (g) != 0.0f || g->vr_knockdown != 0.0f)
	{
		return; // (parried, or dead of it: its rig lets go of it)
	}
	g.set (&qfields::touch, game::Fn (fnum::VR_FC_DownTouch));
	g.set (&qfields::think, game::Fn (fnum::VR_FC_Hang));
	g.set (&qfields::nextthink, G->time + 0.1f);
}

// Its rig's think, every server frame from its crouch on.
void VR_FC_DownRig (Ent self)
{
	QCPP_FN (VR_FC_DownRig);
	const Ent r = self;
	const Ent g = r->owner;
	r.set (&qfields::nextthink, G->time + 0.001f);
	if (!g || g.ed ()->free || g->vr_fc_rig != r)
	{
		bi::remove (r);
		return;
	}
	const int state = (int)g->vr_fc_state;
	const float since = G->time - r->vr_fc_at;
	if (state == toEdge)
	{
		r.set (&qfields::nextthink, G->time + 0.1f);
		if (g->health <= 0.0f || g->vr_knockdown != 0.0f || since > 6.0f)
		{
			End (g, r, 1.0f);
		}
		return;
	}
	if (g->health <= 0.0f || g->vr_knockdown != 0.0f || g->vr_parry_stagger_until > G->time || state < toEdge)
	{
		End (g, r, 1.0f); // (its death's now, a knockdown's, a parry's)
		return;
	}
	if (state == crouch)
	{
		if (g->think != game::Fn (fnum::VR_FC_Hang))
		{
			End (g, r, 0.4f); // (hurt: it flinches)
			return;
		}
		g.set (&qfields::nextthink, G->time + 0.1f);
		g.set (&qfields::frame, kCrouchFrame + qbi::min_ (2.0f, qbi::floor (since / kCrouchFor * 3.0f)));
		const Ent foe = g->enemy;
		if (!foe || foe->health <= 0.0f)
		{
			End (g, r, 0.5f);
			return;
		}
		const glm::vec3 to = foe->origin - g->origin;
		g.set (&qfields::ideal_yaw,
		       r->vr_fd_kind == (float)hop || Flat (to) < 24.0f ? bi::vectoyaw (r->vr_fd_way) : bi::vectoyaw (to));
		qc::VR_FA_TurnTo (g, g->ideal_yaw, 540.0f);
		if (since >= kCrouchFor && G->time >= r->vr_fd_again && !Launch (g, r))
		{
			Say (g, "not from here after all");
			End (g, r, 0.2f);
		}
		return;
	}
	g.set (&qfields::think, game::Fn (fnum::VR_FC_Hang)); // (hurt: it goes on)
	g.set (&qfields::nextthink, G->time + 0.1f);
	g.set (&qfields::vr_fall_time, G->time + 0.5f); // (it lands on its feet: no fall hurts it)
	if (state == flies)
	{
		const float takes = qbi::max_ (0.2f, r->vr_fd_takes);
		const bool down = ((int)g->flags & (int)qk::FL_ONGROUND) != 0;
		if (!down && since < takes + 2.0f)
		{
			g.set (&qfields::frame, kLeapFrame + qbi::min_ (5.0f, qbi::floor (since / takes * 6.5f)));
			qc::VR_FA_TurnTo (g, r->vr_fc_yaw, 540.0f);
			g.set (&qfields::angles, glm::vec3 (FlightPitch (g, takes - since), g->angles.y, 0.0f));
			return;
		}
		g.set (&qfields::vr_fc_state, (float)lands);
		g.set (&qfields::vr_fd_leaps, g->vr_fd_leaps + 1.0f);
		g.set (&qfields::velocity, glm::vec3 (0.0f));
		r.set (&qfields::vr_fc_at, G->time);
		r.set (&qfields::vr_fc_yaw, g->angles.x);
		r.set (&qfields::vr_fc_land, g->origin);
		r.set (&qfields::vr_fd_takes, 0.2f + 0.15f * qbi::min_ (1.0f, (r->vr_fc_from.z - g->origin.z) / 320.0f));
		const float dust = 160.0f * qvr::vr_foeai_climb_dust.value;
		if (down && dust >= 1.0f)
		{
			bi::particle2 (Feet (g) + kUp, kUp * 7.0f, qk::QVR_PARTICLE_PRESET_CLAWBITE, qbi::min_ (1000.0f, dust));
		}
		qc::VR_AG_Log (QS ("foeai: lands"));
		return;
	}
	// (its crouch takes the drop)
	const float u = since / r->vr_fd_takes;
	g.set (&qfields::frame, kLandFrame + (u < 0.55f ? 0.0f : 1.0f));
	g.set (&qfields::angles, glm::vec3 (r->vr_fc_yaw * (1.0f - Smooth (u * 2.0f)), g->angles.y, 0.0f));
	if (u >= 1.0f)
	{
		g.set (&qfields::vr_fc_next, G->time + qvr::vr_foeai_climb_down_rest.value); // (up again not at once)
		End (g, r, 0.3f);
	}
}

bool VR_FA_ClimbDownStep (Ent self, float dist)
{
	if (self->vr_fc_state >= (float)toEdge)
	{
		return self->vr_fc_state != (float)toEdge || ToEdge (self, dist);
	}
	QCPP_VM ();
	const Ent foe = self->enemy;
	if (self->vr_fc_state != 0.0f || G->time < self->vr_fd_next || !foe || foe->health <= 0.0f ||
	    !qc::VR_FA_On (qvr::vr_foeai_climb_down.value) || !QCPP_SEQ (self->classname, QS ("monster_demon1")))
	{
		return false;
	}
	const float deep = Feet (self).z - Feet (foe).z;
	if (deep < kLeast || deep > qvr::vr_foeai_climb_down_height.value + 60.0f || !((int)self->flags & (int)qk::FL_ONGROUND))
	{
		if (self->vr_fd_since != 0.0f)
		{
			Afresh (self, 0.0f);
		}
		return false;
	}
	// (under its ledge it doesn't see you: it knows you are down there a while longer)
	if (self->goalentity == foe || self->vr_fc_knew == 0.0f)
	{
		self.set (&qfields::vr_fc_knew, G->time);
	}
	else if (self->goalentity != self->stl_marker || G->time > self->vr_fc_knew + qvr::vr_foeai_climb_mind.value)
	{
		return false;
	}
	if (self->vr_fd_since == 0.0f || G->time > self->vr_fd_ask)
	{
		self.set (&qfields::vr_fd_ask, G->time + kAsk * (0.8f + 0.4f * qbi::random ()));
		if (WalksDown (self, foe))
		{
			Afresh (self, 0.4f);
			return false;
		}
		if (self->vr_fd_since == 0.0f)
		{
			// (each in its own time, and round to its own side)
			Afresh (self, 0.0f);
			self.set (&qfields::vr_fd_since,
			          G->time + qvr::vr_foeai_climb_down_wait.value * (0.5f + qbi::random ()) /
			                        qbi::max_ (0.2f, qvr::vr_foeai.value));
			self.set (&qfields::vr_fd_side, qbi::random () < 0.5f ? 1.0f : -1.0f);
			return false;
		}
	}
	if (G->time < self->vr_fd_since)
	{
		return false;
	}
	if (self->vr_fd_dir < 0.0f)
	{
		// from where it stands
		glm::vec3 v, land;
		float takes = 0.0f;
		self.set (&qfields::vr_fd_dir, 0.0f);
		self.set (&qfields::vr_fd_way, Level (foe->origin - self->origin));
		if (AtYou (self, self->origin, v, land, takes))
		{
			Begin (self, self->origin, atYou);
			Crouch (self, self->vr_fc_rig);
			return true;
		}
		return false;
	}
	March (self);
	return self->vr_fc_state != 0.0f;
}

} // namespace qc
