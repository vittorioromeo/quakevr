// vr_foeai_climb.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): fiends climb walls to get to you.
//
// A fiend after you that has no way on foot (or a very long one) to you up there looks for a ledge: outwards from you over
// the floor you stand on, one way after the other, until the floor ends; the wall under that edge, the floor at its foot,
// room for the fiend all the way up and on the top, a way for it to the foot. It runs there, leaps on, goes up hand over
// hand and comes over the edge.
//
// While it does, an entity of its own (`vr_fiendclimb`, its rig: .vr_fc_rig) moves it every server frame: by its
// velocity, its gravity all but off, so the engine's move stops it at whatever is in its way. Everything is in the two
// entities' fields: a save in mid-climb loads as it was. Whatever else takes the fiend over (its death, a knockdown)
// ends the climb.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "bspfile.h"
#include "decls/vr_foeai.h"
#include "decls/vr_foeai_climb.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/vr_foeai_climb.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_nav.hpp"
#include "console.h"

namespace
{
using game::Ent;
namespace bi = game::bi;

// .vr_fc_state
enum State : int
{
	none = 0,
	toFoot = 1, // running to the wall's foot
	leap = 2, // onto the wall
	climb = 3,
	over = 4, // over the edge
	fall = 5, // let go, or knocked off
};

constexpr float kLeast = 52.0f; // units: a ledge lower than this it jumps or walks up
constexpr float kAsk = 0.8f; // s between two looks for a way on foot, about
constexpr int kWays = 16; // directions looked along from you
constexpr float kStride = 32.0f; // units between two places the floor is looked for
constexpr int kStrides = 3; // ... so many a step
constexpr float kFarthest = 480.0f; // how far from you the edge may be
constexpr float kBody = 24.0f; // its middle from the wall, its claws on it
constexpr float kLeapFrom = 84.0f; // it leaps when it is this near the foot
constexpr float kLeapUp = 46.0f; // ... this far up the wall
constexpr float kLeapTime = 0.42f;
constexpr float kOverTime = 0.62f;
constexpr float kPitch = 84.0f; // degrees: its back to the room
constexpr float kReach = 29.0f; // units it climbs with one claw
constexpr float kApart = 60.0f; // two climbs' feet
constexpr float kHangAt = 0.2f; // the share of its way over the edge where it hangs while you are in its way
constexpr float kHangs = 4.0f; // s it does before it lets go
constexpr float kLeftFrame = 59.0f; // its strokes' (attack) frames: the left claw reaching, four of them
constexpr float kRightFrame = 65.0f; // ... the right
constexpr float kLeapFrame = 29.0f; // $leap3 ..
constexpr float kPainFrame = 41.0f; // $pain3
constexpr float kFloats = 0.00001f; // .gravity: none (0 is the world's)

float Flat (glm::vec3 v)
{
	v.z = 0.0f;
	return qbi::vlen (v);
}

float Feet (Ent e)
{
	return e->origin.z + e->mins.z;
}

float Smooth (float u)
{
	u = qbi::max_ (0.0f, qbi::min_ (1.0f, u));
	return u * u * (3.0f - 2.0f * u);
}

// Degrees, the short way round.
float Turn (float a)
{
	return a - 360.0f * qbi::floor ((a + 180.0f) / 360.0f);
}

// A world point (or a wall that never moves) is something to hold on to.
bool Holds (glm::vec3 in)
{
	QCPP_VM ();
	if (G->trace_fraction >= 1.0f || G->trace_startsolid != 0.0f)
	{
		return false;
	}
	const Ent hit = G->trace_ent;
	if (hit != G->world && !QCPP_SEQ (hit->classname, QS ("func_wall")))
	{
		return false;
	}
	return bi::pointcontents (G->trace_endpos + in * 2.0f) != CONTENTS_SKY;
}

bool Dry (glm::vec3 at)
{
	const float c = bi::pointcontents (at);
	return c == CONTENTS_EMPTY || c == CONTENTS_WATER;
}

// Whether it gets to its enemy on foot, by no more than vr_foeai_climb_detour units.
bool HasWay (Ent self, Ent foe)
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
	const glm::vec3 down (0.0f, 0.0f, 1.0f);
	constexpr int most = 32;
	qvr::nav::PathCorner path[most];
	bool partial = false;
	const int n = qvr::nav::followPath (self.ed (),
	                                    self->origin + down * self->mins.z,
	                                    foe->origin + down * foe->mins.z,
	                                    path,
	                                    most,
	                                    partial);
	if (n <= 0)
	{
		return true;
	}
	float far = 0.0f;
	for (int i = 1; i < n; i++)
	{
		far += qbi::vlen (path[i].at - path[i - 1].at);
	}
	// (the mesh's nearest place to a narrow ledge is the floor under it)
	return qbi::fabs (path[n - 1].at.z - Feet (foe)) < 40.0f && far <= qvr::vr_foeai_climb_detour.value;
}

void Forget (Ent self, float wait)
{
	QCPP_VM ();
	self.set (&qfields::vr_fc_no, 0.0f);
	self.set (&qfields::vr_fc_dir, 0.0f);
	self.set (&qfields::vr_fc_look, 0.0f);
	self.set (&qfields::vr_fc_next, G->time + wait);
}

// The climb over, whatever ended it: the fiend is its own again.
void End (Ent g, Ent r)
{
	QCPP_VM ();
	if (g->vr_fc_state >= (float)leap)
	{
		g.set (&qfields::gravity, r->vr_fc_grav);
		if (g->think == game::Fn (fnum::VR_FC_Hang))
		{
			g.set (&qfields::think, r->vr_fc_think);
			g.set (&qfields::nextthink, G->time + 0.05f);
		}
	}
	g.set (&qfields::vr_fc_state, 0.0f);
	g.set (&qfields::vr_fc_rig, G->world);
	Forget (g, 1.0f);
	bi::remove (r);
}

// This wall is no good: not again for a while.
void Drop (Ent g, Ent r, float wait)
{
	QCPP_VM ();
	g.set (&qfields::vr_fc_bad, r->origin);
	g.set (&qfields::vr_fc_bad_till, G->time + wait);
	End (g, r);
}

void Upright (Ent g)
{
	g.set (&qfields::angles, glm::vec3 (0.0f, g->angles.y, 0.0f));
}

// Off the wall: `hard`, knocked off it (hurt as it lands, and stunned), else it lets go and lands on its feet.
void LetGo (Ent g, Ent r, bool hard)
{
	QCPP_VM ();
	const glm::vec3 away = r->vr_fc_in * (hard ? -170.0f : -90.0f) + glm::vec3 (0.0f, 0.0f, 40.0f);
	qc::VR_AG_Log (hard ? QS ("foeai: knocked off the wall") : QS ("foeai: lets go of the wall"));
	if (hard)
	{
		qc::sound (g, qk::CHAN_VOICE, QS ("demon/dpain1.wav"), 1.0f, qk::ATTN_NORM);
		g.set (&qfields::vr_fc_knocked, g->vr_fc_knocked + 1.0f);
		g.set (&qfields::velocity, away);
		if (bi::canragdoll (g) != 0.0f && qvr::vr_knockdown.value != 0.0f && qc::VR_Knockdown_MakeRoom (g) != 0.0f &&
		    qc::VR_Knockdown_Start (g) != 0.0f)
		{
			Drop (g, r, 4.0f);
			g.set (&qfields::vr_fc_next, G->time + 3.0f);
			Upright (g);
			return;
		}
	}
	g.set (&qfields::vr_fc_state, (float)fall);
	g.set (&qfields::gravity, r->vr_fc_grav);
	g.set (&qfields::velocity, away);
	r.set (&qfields::vr_fc_at, G->time);
	r.set (&qfields::vr_fc_hard, hard ? 1.0f : 0.0f);
}

// It goes where it should be in the next frame.
void MoveTo (Ent g, Ent r, glm::vec3 to, float most)
{
	QCPP_VM ();
	glm::vec3 v = (to - g->origin) * (1.0f / qbi::max_ (0.001f, G->frametime));
	const float speed = qbi::vlen (v);
	if (speed > most)
	{
		v = v * (most / speed);
	}
	g.set (&qfields::velocity, v);
	r.set (&qfields::velocity, v); // (what it was given: a shove shows)
}

void Pose (Ent g, float pitch, float yaw)
{
	g.set (&qfields::angles, glm::vec3 (pitch, yaw, 0.0f));
}

// A claw driven into the wall: heard, seen, its mark left.
void Claw (Ent g, Ent r, float ahead)
{
	QCPP_VM ();
	const float side = r->vr_fc_hand > 0.0f ? 1.0f : -1.0f;
	r.set (&qfields::vr_fc_hand, -side);
	const glm::vec3 in = r->vr_fc_in;
	const glm::vec3 right (in.y, -in.x, 0.0f);
	const glm::vec3 from = g->origin + right * (side * 11.0f) + glm::vec3 (0.0f, 0.0f, ahead);
	bi::traceline (from, from + in * (kBody + 24.0f), 1.0f, g);
	if (G->trace_fraction < 1.0f)
	{
		constexpr float mark = 1000.0f + 90.0f; // a slash (vr_decals.hpp)
		const glm::vec3 at = G->trace_endpos + G->trace_plane_normal * 2.0f;
		for (int i = -1; i <= 1; i++)
		{
			bi::particle2 (at + right * (float)(i * 4),
			               glm::vec3 (right.x * side * 0.7f, right.y * side * 0.7f, -7.0f),
			               qk::QVR_DECAL_MELEEMARK,
			               mark);
		}
	}
	const int which = (int)(qbi::random () * 3.99f);
	qc::sound (g,
	           qk::CHAN_BODY,
	           which == 0   ? QS ("vr/phys/scrape_stone1.wav")
	           : which == 1 ? QS ("vr/phys/scrape_stone2.wav")
	           : which == 2 ? QS ("vr/phys/scrape_stone3.wav")
	                        : QS ("vr/phys/scrape_stone4.wav"),
	           1.0f,
	           qk::ATTN_NORM);
	if (qbi::random () < 0.22f)
	{
		qc::sound (g, qk::CHAN_VOICE, QS ("demon/idle1.wav"), 1.0f, qk::ATTN_NORM);
	}
}

// The next direction to look along; all of them looked along: a rest.
void NextWay (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::vr_fc_look, 0.0f);
	self.set (&qfields::vr_fc_dir, self->vr_fc_dir + 1.0f);
	if (self->vr_fc_dir >= (float)kWays)
	{
		Forget (self, 2.0f + qbi::random ());
	}
}

glm::vec3 WayOf (Ent self, Ent foe)
{
	QCPP_VM ();
	const int k = (int)self->vr_fc_dir;
	const float off = (float)((k + 1) / 2) * (360.0f / (float)kWays) * ((k & 1) ? 1.0f : -1.0f);
	bi::makevectors (glm::vec3 (0.0f, bi::vectoyaw (self->origin - foe->origin) + off, 0.0f));
	return G->v_forward;
}

// Outwards from you over your floor, a few strides a step (two lines each), until it ends.
void March (Ent self, Ent foe)
{
	QCPP_VM ();
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	if (self->vr_fc_look == 0.0f)
	{
		bi::traceline (foe->origin, foe->origin - up * 72.0f, 1.0f, foe);
		if (G->trace_fraction >= 1.0f || G->trace_startsolid != 0.0f)
		{
			return; // (you are in the air)
		}
		self.set (&qfields::vr_fc_from, G->trace_endpos);
		self.set (&qfields::vr_fc_way, WayOf (self, foe));
		self.set (&qfields::vr_fc_look, 1.0f);
	}
	for (int i = 0; i < kStrides; i++)
	{
		const glm::vec3 at = self->vr_fc_from;
		const glm::vec3 to = at + self->vr_fc_way * kStride;
		bi::traceline (at + up * 28.0f, to + up * 28.0f, 1.0f, foe);
		if (G->trace_fraction < 1.0f || Flat (to - foe->origin) > kFarthest)
		{
			NextWay (self);
			return;
		}
		bi::traceline (to + up * 28.0f, to - up * 20.0f, 1.0f, foe);
		if (G->trace_fraction >= 1.0f)
		{
			self.set (&qfields::vr_fc_look, 2.0f); // (the edge is in this stride)
			return;
		}
		if (G->trace_plane_normal.z < 0.7f)
		{
			NextWay (self);
			return;
		}
		self.set (&qfields::vr_fc_from, G->trace_endpos);
	}
}

// The wall under the edge found, its foot, the room above it: seven lines and boxes, its way to the foot. -> its rig.
Ent Wall (Ent self)
{
	QCPP_VM ();
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	const glm::vec3 way = self->vr_fc_way;
	const float top = self->vr_fc_from.z;
	const glm::vec3 edge = self->vr_fc_from - up * 10.0f;
	bi::traceline (edge + way * (kStride + 40.0f), edge - way * 4.0f, 1.0f, self);
	const glm::vec3 wall = G->trace_endpos;
	const glm::vec3 n = G->trace_plane_normal;
	if (qbi::fabs (n.z) > 0.2f || G->trace_fraction >= 1.0f)
	{
		return G->world;
	}
	const glm::vec3 in = -qbi::normalize (glm::vec3 (n.x, n.y, 0.0f));
	if (!Holds (in))
	{
		return G->world;
	}
	// the foot: its box down along the wall from over the edge
	const float off = qbi::max_ (kBody, 16.0f * (qbi::fabs (in.x) + qbi::fabs (in.y)) + 1.5f);
	glm::vec3 column = wall - in * off;
	column.z = top - self->mins.z + 6.0f;
	const float most = qvr::vr_foeai_climb_height.value;
	bi::tracebox (column, self->mins, self->maxs, column - up * (most + 8.0f), 1.0f, self);
	const glm::vec3 foot = G->trace_endpos;
	const float high = top - (foot.z + self->mins.z);
	if (G->trace_startsolid != 0.0f || G->trace_fraction >= 1.0f || G->trace_plane_normal.z < 0.7f || high < kLeast ||
	    !Dry (foot + up * (self->mins.z + 2.0f)))
	{
		return G->world;
	}
	if (G->time < self->vr_fc_bad_till && qbi::vlen (foot - self->vr_fc_bad) < 40.0f)
	{
		return G->world;
	}
	// something to hold on to on the way up
	constexpr float shares[] = {0.3f, 0.65f};
	for (const float share : shares)
	{
		glm::vec3 at = foot;
		at.z += high * share;
		bi::traceline (at, at + in * (off + 22.0f), 1.0f, self);
		if (!Holds (in))
		{
			return G->world;
		}
	}
	// over the edge, and a floor there
	const glm::vec3 landing = column + in * (off + 26.0f);
	bi::tracebox (column, self->mins, self->maxs, landing, 1.0f, self);
	if (G->trace_fraction < 1.0f || G->trace_startsolid != 0.0f)
	{
		return G->world;
	}
	bi::traceline (landing, landing + up * (self->mins.z - 26.0f), 1.0f, self);
	if (G->trace_fraction >= 1.0f || !Dry (G->trace_endpos + up * 2.0f))
	{
		return G->world;
	}
	// nobody else there
	for (Ent e = bi::find (G->world, fld::classname, QS ("vr_fiendclimb")); e;
	     e = bi::find (e, fld::classname, QS ("vr_fiendclimb")))
	{
		if (Flat (e->origin - foot) < kApart)
		{
			return G->world;
		}
	}
	const Ent r = bi::spawn ();
	r.set (&qfields::classname, QS ("vr_fiendclimb"));
	r.set (&qfields::mins, self->mins);
	r.set (&qfields::maxs, self->maxs);
	bi::setorigin (r, foot);
	const float reach = bi::navreach (self, r);
	bool walks = reach > 0.0f;
	if (reach < 0.0f)
	{
		bi::tracebox (self->origin + up * 18.0f, self->mins, self->maxs, foot + up * 18.0f, 1.0f, self);
		walks = G->trace_fraction >= 1.0f;
	}
	if (!walks)
	{
		bi::remove (r);
		return G->world;
	}
	r.set (&qfields::owner, self);
	r.set (&qfields::vr_fc_in, in);
	r.set (&qfields::vr_fc_edge, glm::vec3 (wall.x, wall.y, top));
	r.set (&qfields::vr_fc_off, off);
	r.set (&qfields::vr_fc_at, G->time);
	r.set (&qfields::think, game::Fn (fnum::VR_FC_Rig));
	r.set (&qfields::nextthink, G->time + 0.05f);
	return r;
}

// Onto the wall.
void Leap (Ent g, Ent r)
{
	QCPP_VM ();
	g.set (&qfields::vr_fc_state, (float)leap);
	r.set (&qfields::vr_fc_at, G->time);
	r.set (&qfields::vr_fc_from, g->origin);
	r.set (&qfields::vr_fc_yaw, g->angles.y);
	r.set (&qfields::vr_fc_think, g->think);
	r.set (&qfields::vr_fc_grav, g->gravity);
	r.set (&qfields::vr_fc_health, g->health);
	r.set (&qfields::vr_fc_health_at, G->time);
	r.set (&qfields::vr_fc_stall, 0.0f);
	r.set (&qfields::vr_fc_hand, qbi::random () < 0.5f ? 1.0f : -1.0f);
	r.set (&qfields::vr_fc_rise, 0.0f);
	r.set (&qfields::velocity, glm::vec3 (0.0f));
	g.set (&qfields::gravity, kFloats);
	g.set (&qfields::velocity, glm::vec3 (0.0f));
	g.set (&qfields::flags, (float)((int)g->flags & ~(int)qk::FL_ONGROUND));
	bi::setorigin (g, g->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
	g.set (&qfields::think, game::Fn (fnum::VR_FC_Hang));
	g.set (&qfields::nextthink, G->time + 0.05f);
	qc::sound (g, qk::CHAN_VOICE, QS ("demon/djump.wav"), 1.0f, qk::ATTN_NORM);
	qc::VR_AG_Log (QS ("foeai: leaps onto the wall"));
}

// On its way to the wall: a step of its run.
bool Approach (Ent self, float dist)
{
	QCPP_VM ();
	const Ent r = self->vr_fc_rig;
	const Ent foe = self->enemy;
	if (!r || r->owner != self)
	{
		self.set (&qfields::vr_fc_state, 0.0f);
		return false;
	}
	if (Feet (foe) - Feet (self) < kLeast * 0.7f && Flat (foe->origin - self->origin) < 400.0f)
	{
		End (self, r); // (you have come down)
		return false;
	}
	if (G->time > self->vr_fc_ask)
	{
		self.set (&qfields::vr_fc_ask, G->time + kAsk);
		if (HasWay (self, foe))
		{
			End (self, r);
			return false;
		}
	}
	const glm::vec3 to = r->origin - self->origin;
	if (Flat (to) < kLeapFrom && qbi::fabs (to.z) < 20.0f && ((int)self->flags & (int)qk::FL_ONGROUND))
	{
		const glm::vec3 lift (0.0f, 0.0f, 18.0f);
		bi::tracebox (self->origin + lift, self->mins, self->maxs, r->origin + lift, 0.0f, self);
		if (G->trace_fraction >= 1.0f)
		{
			Leap (self, r);
			return true;
		}
	}
	self.set (&qfields::vr_nav_melee, 0.0f);
	float yaw = bi::navsteer (self, r);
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
	const float step = qbi::min_ (dist, qbi::max_ (8.0f, Flat (to)));
	if (bi::walkmove (yaw, step) != 0.0f || bi::walkmove (yaw + 45.0f, step) != 0.0f ||
	    bi::walkmove (yaw - 45.0f, step) != 0.0f)
	{
		r.set (&qfields::vr_fc_stall, qbi::max_ (0.0f, r->vr_fc_stall - 0.1f));
		return true;
	}
	r.set (&qfields::vr_fc_stall, r->vr_fc_stall + 0.1f);
	if (r->vr_fc_stall > 1.5f)
	{
		Drop (self, r, 10.0f);
	}
	return true;
}

// You stand where it would come over the edge.
bool InItsWay (Ent g, Ent r)
{
	const Ent foe = g->enemy;
	if (!foe || foe->health <= 0.0f)
	{
		return false;
	}
	const glm::vec3 in = r->vr_fc_in;
	const glm::vec3 to = foe->origin - r->vr_fc_edge;
	const float deep = qdot (to, in);
	const float aside = qbi::fabs (qdot (to, glm::vec3 (in.y, -in.x, 0.0f)));
	return deep > -32.0f && deep < 30.0f && aside < 32.0f && to.z > 0.0f && to.z < 64.0f;
}

// Held up at the edge by you: it claws at you.
void StrikeAtEdge (Ent g, Ent r)
{
	QCPP_VM ();
	const Ent foe = g->enemy;
	if (G->time < r->vr_fc_struck || !foe || qbi::vlen (foe->origin - g->origin) > 76.0f)
	{
		return;
	}
	r.set (&qfields::vr_fc_struck, G->time + 0.7f);
	qc::sound (g, qk::CHAN_WEAPON, QS ("demon/dhit2.wav"), 1.0f, qk::ATTN_NORM);
	qc::T_Damage (foe, g, g, 8.0f + 5.0f * qbi::random ());
}
} // namespace

namespace qc
{

// Its think on the wall: the frame its place asks for (VR_FC_Rig moves it).
void VR_FC_Hang (Ent self)
{
	QCPP_FN (VR_FC_Hang);
	self.set (&qfields::nextthink, G->time + 0.05f);
	const Ent r = self->vr_fc_rig;
	if (!r || r->owner != self)
	{
		// (never: its rig gone without it)
		self.set (&qfields::vr_fc_state, 0.0f);
		self.set (&qfields::gravity, 0.0f);
		Upright (self);
		self.set (&qfields::think, self->th_run);
		return;
	}
	const float since = G->time - r->vr_fc_at;
	switch ((int)self->vr_fc_state)
	{
		case leap:
			// (its arms up at the wall; later frames of the leap rear up further than the wall lets it)
			self.set (&qfields::frame,
			          since > kLeapTime * 0.65f ? kLeftFrame : kLeapFrame + qbi::min_ (2.0f, qbi::floor (since * 10.0f)));
			break;
		case climb:
		case over:
		{
			// (from its strokes: the left claw up and pulling, then the right)
			const float turn = qbi::floor (r->vr_fc_rise / kReach * 4.0f);
			const float stroke = turn - qbi::floor (turn / 8.0f) * 8.0f;
			self.set (&qfields::frame, stroke + (stroke < 4.0f ? kLeftFrame : kRightFrame - 4.0f));
			break;
		}
		default:
			self.set (&qfields::frame, r->vr_fc_hard != 0.0f ? kPainFrame : kLeapFrame + 5.0f);
			break;
	}
}

// Its rig's think, every server frame.
void VR_FC_Rig (Ent self)
{
	QCPP_FN (VR_FC_Rig);
	const Ent r = self;
	const Ent g = r->owner;
	r.set (&qfields::nextthink, G->time + 0.001f);
	if (!g || g.ed ()->free || g->vr_fc_rig != r)
	{
		bi::remove (r);
		return;
	}
	const int state = (int)g->vr_fc_state;
	if (state == toFoot)
	{
		r.set (&qfields::nextthink, G->time + 0.1f);
		if (g->health <= 0.0f || G->time > r->vr_fc_at + 14.0f)
		{
			Drop (g, r, 10.0f);
		}
		return;
	}
	if (g->health <= 0.0f || g->vr_knockdown != 0.0f || state == none)
	{
		End (g, r); // (its death's now, or a knockdown's)
		return;
	}
	const float dt = G->frametime;
	const glm::vec3 in = r->vr_fc_in;
	const float yaw = bi::vectoyaw (in);
	if (state == fall)
	{
		const float u = (G->time - r->vr_fc_at) / 0.4f;
		Pose (g, g->angles.x * (1.0f - Smooth (u)), g->angles.y);
		if (!((int)g->flags & (int)qk::FL_ONGROUND) && G->time < r->vr_fc_at + 3.0f)
		{
			return;
		}
		const bool hard = r->vr_fc_hard != 0.0f;
		const game::Fn run = r->vr_fc_think;
		Upright (g);
		Drop (g, r, hard ? 4.0f : 8.0f);
		g.set (&qfields::think, run);
		g.set (&qfields::nextthink, G->time + (hard ? 1.1f : 0.1f)); // (stunned a moment)
		return;
	}
	if (g->think != game::Fn (fnum::VR_FC_Hang))
	{
		// (flinched: it holds on, unless it was hurt enough, below)
		g.set (&qfields::think, game::Fn (fnum::VR_FC_Hang));
		g.set (&qfields::nextthink, G->time + 0.05f);
	}
	// (hurt enough, or shoved: thrown off the wall faster than it was sent, which a wall in its way never does)
	if (r->vr_fc_health - g->health >= qvr::vr_foeai_climb_knock.value ||
	    qdot (g->velocity, -in) > qbi::max_ (0.0f, qdot (r->velocity, -in)) + 90.0f)
	{
		LetGo (g, r, true);
		return;
	}
	if (G->time > r->vr_fc_health_at + 0.5f)
	{
		r.set (&qfields::vr_fc_health, g->health);
		r.set (&qfields::vr_fc_health_at, G->time);
	}
	const glm::vec3 edge = r->vr_fc_edge;
	const float off = r->vr_fc_off;
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	if (state == leap)
	{
		const float u = (G->time + dt - r->vr_fc_at) / kLeapTime;
		glm::vec3 to = edge - in * off;
		to.z = r->origin.z + kLeapUp;
		const glm::vec3 from = r->vr_fc_from;
		const float w = qbi::min_ (1.0f, u);
		MoveTo (g, r, from + (to - from) * w + up * (18.0f * 4.0f * w * (1.0f - w)), 700.0f);
		const float turn = Turn (yaw - r->vr_fc_yaw);
		Pose (g, kPitch * Smooth (u * 1.3f - 0.3f), r->vr_fc_yaw + turn * Smooth (u * 1.5f));
		if (u < 1.0f)
		{
			return;
		}
		if (qbi::vlen (to - g->origin) > 30.0f)
		{
			LetGo (g, r, false); // (something was in its way)
			return;
		}
		g.set (&qfields::vr_fc_state, (float)climb);
		r.set (&qfields::vr_fc_at, G->time);
		r.set (&qfields::vr_fc_from, g->origin);
		Claw (g, r, 28.0f);
		Claw (g, r, 20.0f);
		return;
	}
	if (state == climb)
	{
		const float speed = qbi::max_ (20.0f, qvr::vr_foeai_climb_speed.value) * qc::VR_AGAI_Skill (0.85f, 1.0f, 1.2f);
		const float rise = g->origin.z - r->vr_fc_from.z;
		r.set (&qfields::vr_fc_from, g->origin);
		const float was = r->vr_fc_rise;
		r.set (&qfields::vr_fc_rise, was + qbi::max_ (0.0f, rise));
		if (qbi::floor (r->vr_fc_rise / kReach) != qbi::floor (was / kReach))
		{
			Claw (g, r, 30.0f);
		}
		r.set (&qfields::vr_fc_stall,
		       rise < speed * dt * 0.3f ? r->vr_fc_stall + dt : qbi::max_ (0.0f, r->vr_fc_stall - dt));
		if (r->vr_fc_stall > 0.9f)
		{
			LetGo (g, r, false);
			return;
		}
		// (in pulls, a claw at a time)
		const float pull = 1.0f + 0.45f * qbi::cos (r->vr_fc_rise / kReach * 6.2831853f);
		glm::vec3 to = edge - in * off;
		to.z = g->origin.z + speed * pull * dt;
		MoveTo (g, r, to, 300.0f);
		Pose (g, kPitch, yaw);
		if (g->origin.z >= edge.z - 6.0f)
		{
			g.set (&qfields::vr_fc_state, (float)over);
			r.set (&qfields::vr_fc_at, G->time);
			r.set (&qfields::vr_fc_from, g->origin);
			r.set (&qfields::vr_fc_stall, 0.0f);
		}
		return;
	}
	// over the edge: up until its box is clear of it, then in, its body coming down level
	const auto place = [&] (float u)
	{
		glm::vec3 at = edge + in * (-off + (off + 26.0f) * u * u);
		const float from = r->vr_fc_from.z;
		at.z = from + (edge.z - g->mins.z + 2.5f - from) * qbi::sin (qbi::min_ (1.0f, u / 0.5f) * 1.5707963f);
		return at;
	};
	float u = (G->time - r->vr_fc_at) / kOverTime;
	if (u > kHangAt && u < 0.6f && InItsWay (g, r))
	{
		// (you stand where it would come up: it hangs by its claws and strikes at you; on up when you step back)
		r.set (&qfields::vr_fc_at, G->time - kHangAt * kOverTime);
		r.set (&qfields::vr_fc_stall, r->vr_fc_stall + dt);
		u = kHangAt;
		StrikeAtEdge (g, r);
		if (r->vr_fc_stall > kHangs)
		{
			LetGo (g, r, false);
			return;
		}
	}
	const glm::vec3 now = place (u);
	bool there = u >= 1.0f;
	if (qbi::vlen (now - g->origin) > 12.0f)
	{
		// (... its hind feet on the floor already: near enough)
		there = there || (g->origin.z + g->mins.z >= edge.z - 1.0f && qdot (g->origin - edge, in) > -10.0f);
		// (you, or somebody, in its way: it hangs on and claws)
		r.set (&qfields::vr_fc_at, r->vr_fc_at + dt);
		r.set (&qfields::vr_fc_stall, r->vr_fc_stall + dt);
		StrikeAtEdge (g, r);
		if (r->vr_fc_stall > 2.5f)
		{
			LetGo (g, r, false);
			return;
		}
	}
	r.set (&qfields::vr_fc_rise, r->vr_fc_rise + 90.0f * dt);
	MoveTo (g, r, place (qbi::min_ (1.0f, u + dt / kOverTime)), 400.0f);
	Pose (g, kPitch * (1.0f - Smooth ((u - 0.15f) / 0.75f)), yaw); // (it bows over the edge as it comes)
	if (there)
	{
		const game::Fn run = r->vr_fc_think;
		Upright (g);
		End (g, r);
		g.set (&qfields::velocity, in * 60.0f - up * 30.0f);
		g.set (&qfields::think, run);
		g.set (&qfields::vr_fc_climbs, g->vr_fc_climbs + 1.0f);
		qc::VR_AG_Log (QS ("foeai: over the edge"));
	}
}

bool VR_FA_ClimbStep (Ent self, float dist)
{
	if (self->vr_fc_state != 0.0f)
	{
		return self->vr_fc_state != (float)toFoot || Approach (self, dist);
	}
	QCPP_VM ();
	const Ent foe = self->enemy;
	if (G->time < self->vr_fc_next || !foe || self->goalentity != foe || !qc::VR_FA_On (qvr::vr_foeai_climb.value))
	{
		return false;
	}
	const float high = Feet (foe) - Feet (self);
	if (high < kLeast || high > qvr::vr_foeai_climb_height.value + 60.0f ||
	    !QCPP_SEQ (self->classname, QS ("monster_demon1")) || !((int)self->flags & (int)qk::FL_ONGROUND))
	{
		if (self->vr_fc_no != 0.0f)
		{
			Forget (self, 0.3f);
		}
		return false;
	}
	if (self->vr_fc_no == 0.0f || G->time > self->vr_fc_ask)
	{
		self.set (&qfields::vr_fc_ask, G->time + kAsk * (0.8f + 0.4f * qbi::random ()));
		if (HasWay (self, foe))
		{
			Forget (self, kAsk);
			return false;
		}
		if (self->vr_fc_no == 0.0f)
		{
			self.set (&qfields::vr_fc_no, G->time);
		}
		return false;
	}
	if (G->time - self->vr_fc_no < qvr::vr_foeai_climb_wait.value / qbi::max_ (0.2f, qvr::vr_foeai.value))
	{
		return false;
	}
	if (self->vr_fc_look < 2.0f)
	{
		March (self, foe);
		return false;
	}
	const Ent r = Wall (self);
	if (!r)
	{
		NextWay (self);
		return false;
	}
	self.set (&qfields::vr_fc_rig, r);
	self.set (&qfields::vr_fc_state, (float)toFoot);
	bi::precache_sound (QS ("vr/phys/scrape_stone1.wav"));
	bi::precache_sound (QS ("vr/phys/scrape_stone2.wav"));
	bi::precache_sound (QS ("vr/phys/scrape_stone3.wav"));
	bi::precache_sound (QS ("vr/phys/scrape_stone4.wav"));
	if (qvr::vr_agrunt_debug.value != 0.0f)
	{
		Con_DPrintf ("foeai: fiend %d: a wall to climb at %.0f %.0f %.0f, its top at %.0f\n",
		             NUM_FOR_EDICT (self.ed ()),
		             r->origin.x,
		             r->origin.y,
		             r->origin.z,
		             r->vr_fc_edge.z);
	}
	return true;
}

} // namespace qc
