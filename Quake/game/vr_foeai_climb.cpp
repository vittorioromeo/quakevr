// vr_foeai_climb.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): fiends climb walls to get to you.
//
// A fiend after you that has no way on foot (or a very long one) to you up there looks for a ledge: outwards from you over
// the floor you stand on, one way after the other, until the floor ends; room for it past that edge; then the wall down
// from it a step at a time, as it is (upright, a steep slope, rough rock, leaning out), to the floor at its foot, or to
// where it ends over one; a way for it to the foot. It runs there, leaps on, goes up hand over hand, its body along the
// wall, and pulls itself over the edge: claws, chest, one hind leg, the other.
//
// While it does, an entity of its own (`vr_fiendclimb`, its rig: .vr_fc_rig) moves it every server frame, by its
// velocity, without its box (wider than its body held to a wall): lines find the wall and whoever is in its way.
// Everything is in the two entities' fields: a save in mid-climb loads as it was. Whatever else takes the fiend over (its
// death, a knockdown) ends the climb, and its box gets its room back.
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
#include "decls/vr_ad.h"
#include "gview/vr_foeai_climb.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_nav.hpp"
#include "console.h"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Sqrt.hpp"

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
	// (6 on: a leap down, vr_foeai_climb_down.cpp)
};

constexpr float kFloor = 0.7f; // a face this level is a floor: it walks there
constexpr float kLeast = 52.0f; // units: a ledge lower than this it jumps or walks up
constexpr float kAsk = 0.8f; // s between two looks for a way on foot, about
constexpr int kWays = 16; // directions looked along from you
constexpr float kStride = 32.0f; // units between two places the floor is looked for
constexpr int kStrides = 4; // ... so many a step
constexpr float kFarthest = 480.0f; // how far from you the edge may be
constexpr float kProbe = 24.0f; // units between two places the wall is looked at, from its edge down
constexpr int kProbes = 3; // ... so many a step
constexpr float kBody = 17.0f; // its middle from the wall, its claws and feet on it
constexpr float kBowed = 20.0f; // degrees: its body bowed this much from the wall's own slope, its claws and feet both on it
constexpr float kUp = 42.0f; // units: its claws ahead of its middle, up the wall
constexpr float kDown = 14.0f; // ... its feet behind
constexpr float kHook = 50.0f; // its middle this far under the edge, its claws come over it
constexpr float kLeapFrom = 84.0f; // it leaps when it is this near the foot
constexpr float kLeapUp = 46.0f; // ... this far up the wall
constexpr float kLeapTime = 0.42f;
constexpr float kReach = 29.0f; // units it climbs with one claw
constexpr float kApart = 72.0f; // two climbs' feet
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

// What a line met.
struct Touch
{
	bool hit = false; // ... a face
	bool inside = false; // ... it began in the wall
	glm::vec3 at {0.0f}, n {0.0f};
};

Touch Line (glm::vec3 from, glm::vec3 to, Ent self, float what = 1.0f)
{
	QCPP_VM ();
	bi::traceline (from, to, what, self);
	Touch t;
	t.inside = G->trace_startsolid != 0.0f;
	t.hit = !t.inside && G->trace_fraction < 1.0f;
	t.at = G->trace_endpos;
	t.n = G->trace_plane_normal;
	return t;
}

// Up along a face (`n` out of it).
glm::vec3 UpAlong (glm::vec3 n)
{
	return qbi::normalize (glm::vec3 (0.0f, 0.0f, 1.0f) - n * n.z);
}

// Level, into the wall.
glm::vec3 Into (glm::vec3 n)
{
	return -qbi::normalize (glm::vec3 (n.x, n.y, 0.0f));
}

// A face steep enough to climb, and not too far over it: a steeper overhang is a ceiling.
bool Steep (glm::vec3 n)
{
	return n.z < kFloor && n.z > -qbi::sin (qvr::vr_foeai_climb_overhang.value * 0.0174532925f) - 0.01f;
}

// Its own box stands at `at` (`what`: 1 the map alone, 0 you and the others too).
bool Fits (Ent self, glm::vec3 at, float what)
{
	QCPP_VM ();
	bi::tracebox (at, self->mins, self->maxs, at, what, self);
	return G->trace_startsolid == 0.0f;
}

// Why not this wall (vr_agrunt_debug).
void Why (Ent self, const char* const what)
{
	if (qvr::vr_agrunt_debug.value != 0.0f)
	{
		Con_DPrintf ("foeai: fiend %d: way %.0f: %s\n", NUM_FOR_EDICT (self.ed ()), self->vr_fc_dir, what);
	}
}

// The first place past the edge its box stands: `lip` the edge, `in` level and into the wall. False: none.
bool Landing (Ent self, glm::vec3 lip, glm::vec3 in, glm::vec3& out)
{
	QCPP_VM ();
	constexpr float places[] = {19.0f, 27.0f, 36.0f, 48.0f};
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	for (const float far : places)
	{
		const glm::vec3 over = lip + in * far + up * (26.0f - self->mins.z);
		bi::tracebox (over, self->mins, self->maxs, over - up * 54.0f, 1.0f, self);
		if (G->trace_startsolid == 0.0f && G->trace_fraction < 1.0f && G->trace_plane_normal.z >= kFloor)
		{
			out = G->trace_endpos;
			return Dry (out + up * (self->mins.z + 2.0f));
		}
	}
	return false;
}

// Its own box again, where it is or the nearest place it fits: out from the wall, else the ledge, else the wall's foot.
void Free (Ent g, Ent r)
{
	if (g->movetype != qk::MOVETYPE_NOCLIP)
	{
		return; // (not its rig's any more: a corpse, a knockdown)
	}
	g.set (&qfields::movetype, qk::MOVETYPE_STEP);
	const glm::vec3 at = g->origin, out = -r->vr_fc_in;
	if (Fits (g, at, 1.0f))
	{
		return;
	}
	const bool up = g->vr_fc_state == (float)over && at.z > r->vr_fc_edge.z;
	if (up && Fits (g, r->vr_fc_land, 1.0f))
	{
		bi::setorigin (g, r->vr_fc_land);
		return;
	}
	for (float far = 4.0f; far < 90.0f; far += 6.0f)
	{
		if (Fits (g, at + out * far, 1.0f))
		{
			bi::setorigin (g, at + out * far);
			return;
		}
	}
	bi::setorigin (g, Fits (g, r->vr_fc_land, 1.0f) ? r->vr_fc_land : r->origin);
}

void Upright (Ent g)
{
	g.set (&qfields::angles, glm::vec3 (0.0f, g->angles.y, 0.0f));
}

// The climb over, whatever ended it: the fiend is its own again.
void End (Ent g, Ent r)
{
	QCPP_VM ();
	if (g->vr_fc_state >= (float)leap)
	{
		Free (g, r);
		Upright (g);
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

// Off the wall: `hard`, knocked off it (hurt as it lands, and stunned), else it lets go and lands on its feet.
void LetGo (Ent g, Ent r, bool hard)
{
	QCPP_VM ();
	const glm::vec3 away = r->vr_fc_in * (hard ? -170.0f : -90.0f) + glm::vec3 (0.0f, 0.0f, 40.0f);
	qc::VR_AG_Log (hard ? QS ("foeai: knocked off the wall") : QS ("foeai: lets go of the wall"));
	Free (g, r);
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

// Dust and bits of the wall's own stuff from a claw driven into it (drillfx::claw, each client's own; `hard` 100 a pull's).
void Bite (glm::vec3 at, glm::vec3 n, float hard)
{
	const float amount = hard * qvr::vr_foeai_climb_dust.value;
	if (amount >= 1.0f)
	{
		bi::particle2 (at, n * 7.0f, qk::QVR_PARTICLE_PRESET_CLAWBITE, qbi::min_ (1000.0f, amount));
	}
}

void Scrape (Ent g)
{
	const int which = (int)(qbi::random () * 3.99f);
	qc::sound (g,
	           qk::CHAN_BODY,
	           which == 0   ? QS ("vr/phys/scrape_stone1.wav")
	           : which == 1 ? QS ("vr/phys/scrape_stone2.wav")
	           : which == 2 ? QS ("vr/phys/scrape_stone3.wav")
	                        : QS ("vr/phys/scrape_stone4.wav"),
	           1.0f,
	           qk::ATTN_NORM);
}

// A claw driven into the wall: heard, seen, its mark left.
void Claw (Ent g, Ent r, float ahead, float hard)
{
	QCPP_VM ();
	const float side = r->vr_fc_hand > 0.0f ? 1.0f : -1.0f;
	r.set (&qfields::vr_fc_hand, -side);
	const glm::vec3 n = r->vr_fc_norm, in = Into (n);
	const glm::vec3 right (in.y, -in.x, 0.0f);
	const glm::vec3 from = g->origin + right * (side * 9.0f) + UpAlong (n) * ahead;
	const Touch wall = Line (from, from - n * (kBody + 30.0f), g);
	if (wall.hit)
	{
		constexpr float mark = 1000.0f + 90.0f; // a slash (vr_decals.hpp)
		const glm::vec3 at = wall.at + wall.n * 2.0f;
		for (int i = -1; i <= 1; i++)
		{
			bi::particle2 (at + right * (float)(i * 4),
			               glm::vec3 (right.x * side * 0.7f, right.y * side * 0.7f, -7.0f),
			               qk::QVR_DECAL_MELEEMARK,
			               mark);
		}
		Bite (wall.at, wall.n, hard);
	}
	Scrape (g);
	if (qbi::random () < 0.22f)
	{
		qc::sound (g, qk::CHAN_VOICE, QS ("demon/idle1.wav"), 1.0f, qk::ATTN_NORM);
	}
}

// The next direction to look along; all of them looked along: a rest, and false.
bool NextWay (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::vr_fc_look, 0.0f);
	self.set (&qfields::vr_fc_dir, self->vr_fc_dir + 1.0f);
	if (self->vr_fc_dir < (float)kWays)
	{
		return true;
	}
	self.set (&qfields::vr_fc_dir, 0.0f);
	self.set (&qfields::vr_fc_next, G->time + 0.6f + 0.4f * qbi::random ());
	return false;
}

glm::vec3 WayOf (Ent self, Ent foe)
{
	QCPP_VM ();
	const int k = (int)self->vr_fc_dir;
	const float off = (float)((k + 1) / 2) * (360.0f / (float)kWays) * ((k & 1) ? 1.0f : -1.0f);
	bi::makevectors (glm::vec3 (0.0f, bi::vectoyaw (self->origin - foe->origin) + off, 0.0f));
	return G->v_forward;
}

// The floor you stand on: under you, or, over an edge with your middle past it, under a corner of your box.
Touch Floor (Ent foe)
{
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	Touch under = Line (foe->origin, foe->origin - up * 46.0f, foe);
	if (!((int)foe->flags & (int)qk::FL_ONGROUND))
	{
		return under;
	}
	for (int i = 0; i < 4 && (!under.hit || under.n.z < kFloor); i++)
	{
		const glm::vec3 at = foe->origin + glm::vec3 (i & 1 ? 14.0f : -14.0f, i & 2 ? 14.0f : -14.0f, 0.0f);
		under = Line (at, at - up * 46.0f, foe);
	}
	return under;
}

// Outwards from you over your floor, a few strides a step (two lines each), until it ends; then the next way.
void March (Ent self, Ent foe)
{
	QCPP_VM ();
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	for (int i = 0; i < kStrides && self->vr_fc_dir >= 0.0f; i++)
	{
		if (self->vr_fc_look == 0.0f)
		{
			const Touch under = Floor (foe);
			if (!under.hit)
			{
				return; // (you are in the air)
			}
			self.set (&qfields::vr_fc_from, under.at);
			self.set (&qfields::vr_fc_way, WayOf (self, foe));
			self.set (&qfields::vr_fc_look, 1.0f);
		}
		const glm::vec3 at = self->vr_fc_from;
		const glm::vec3 to = at + self->vr_fc_way * kStride;
		const Touch ahead = Line (at + up * 28.0f, to + up * 28.0f, foe);
		if (ahead.hit || ahead.inside || Flat (to - foe->origin) > kFarthest)
		{
			if (!NextWay (self))
			{
				return;
			}
			continue;
		}
		const Touch floor = Line (to + up * 28.0f, to - up * 20.0f, foe);
		if (!floor.hit || floor.n.z < kFloor)
		{
			self.set (&qfields::vr_fc_look, 2.0f); // (the edge is in this stride)
			return;
		}
		self.set (&qfields::vr_fc_from, floor.at);
	}
}

// The face under the edge found, and room for it up there. At most eight lines and boxes.
bool Edge (Ent self)
{
	QCPP_VM ();
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	const glm::vec3 way = self->vr_fc_way;
	const glm::vec3 from = self->vr_fc_from;
	Touch face;
	constexpr float unders[] = {10.0f, 26.0f, 4.0f}; // (4: a thin slab)
	for (const float under : unders)
	{
		const glm::vec3 low = from - up * under;
		face = Line (low + way * (kStride + 40.0f), low - way * 8.0f, self);
		if (face.inside)
		{
			face = Line (low + way * (kStride + 6.0f), low - way * 8.0f, self); // (another wall near by)
		}
		if (face.hit && Steep (face.n) && Holds (-face.n))
		{
			break;
		}
		face.hit = false;
	}
	if (!face.hit)
	{
		Why (self, "no face under the edge");
		return false;
	}
	const glm::vec3 in = Into (face.n);
	const glm::vec3 t = UpAlong (face.n);
	const float tz = qbi::max_ (0.3f, t.z);
	glm::vec3 lip = face.at + t * ((from.z - face.at.z) / tz);
	const Touch top = Line (lip + in * 6.0f + up * 26.0f, lip + in * 6.0f - up * 26.0f, self);
	if (top.hit)
	{
		lip = face.at + t * ((top.at.z - face.at.z) / tz);
	}
	glm::vec3 land;
	if (!Landing (self, lip, in, land))
	{
		Why (self, "no room over the edge");
		return false;
	}
	self.set (&qfields::vr_fc_lip, lip);
	self.set (&qfields::vr_fc_land, land);
	self.set (&qfields::vr_fc_in, in);
	self.set (&qfields::vr_fc_low, face.at);
	self.set (&qfields::vr_fc_norm, face.n);
	self.set (&qfields::vr_fc_look, 3.0f);
	return true;
}

// The wall found good down to a floor: its foot there, its way to it, its rig.
Ent Foot (Ent self, glm::vec3 floor, bool under)
{
	QCPP_VM ();
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	const glm::vec3 lip = self->vr_fc_lip, low = self->vr_fc_low;
	const glm::vec3 in = Into (self->vr_fc_norm);
	const float high = lip.z - floor.z;
	if (high < kLeast || !Dry (floor + up * 2.0f))
	{
		Why (self, "its foot is too near the top, or wet");
		return G->world;
	}
	glm::vec3 foot (0.0f);
	bool stands = false;
	constexpr float offs[] = {20.0f, 30.0f, 46.0f, 66.0f, 90.0f};
	for (const float off : offs)
	{
		const glm::vec3 over = glm::vec3 (low.x, low.y, floor.z) - in * off + up * (20.0f - self->mins.z);
		bi::tracebox (over, self->mins, self->maxs, over - up * 44.0f, 1.0f, self);
		if (G->trace_startsolid == 0.0f && G->trace_fraction < 1.0f && G->trace_plane_normal.z >= kFloor)
		{
			foot = G->trace_endpos;
			stands = true;
			break;
		}
	}
	if (!stands)
	{
		Why (self, "no room at its foot");
		return G->world;
	}
	if (G->time < self->vr_fc_bad_till && qbi::vlen (foot - self->vr_fc_bad) < 40.0f)
	{
		Why (self, "failed there lately");
		return G->world;
	}
	// where it first holds on
	glm::vec3 hold = low, n = self->vr_fc_norm;
	const float rise = qbi::max_ (6.0f, qbi::min_ (kLeapUp, high - 24.0f - 44.0f));
	const Touch wall = Line (foot + up * rise, foot + up * rise + in * 130.0f, self);
	if (under)
	{
		const glm::vec3 along = UpAlong (n);
		hold = low + along * ((qbi::min_ (low.z - 30.0f, lip.z - kHook) - low.z) / qbi::max_ (0.3f, along.z));
	}
	else if (wall.hit && Steep (wall.n))
	{
		hold = wall.at;
		n = wall.n;
	}
	else
	{
		hold = low + UpAlong (n) * 10.0f;
	}
	if (hold.z + n.z * kBody - foot.z > qvr::vr_foeai_climb_leap.value)
	{
		Why (self, "nothing to hold on to low enough");
		return G->world;
	}
	// nobody else there
	for (Ent e = bi::find (G->world, fld::classname, QS ("vr_fiendclimb")); e;
	     e = bi::find (e, fld::classname, QS ("vr_fiendclimb")))
	{
		if (Flat (e->origin - foot) < kApart)
		{
			Why (self, "another is there");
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
	if (!walks)
	{
		// (not known yet, or a place its mesh leaves out: straight there)
		bi::tracebox (self->origin + up * 18.0f, self->mins, self->maxs, foot + up * 18.0f, 1.0f, self);
		walks = G->trace_fraction >= 1.0f && qbi::fabs (foot.z - self->origin.z) < 20.0f;
	}
	if (!walks)
	{
		Why (self, "no way to its foot");
		bi::remove (r);
		return G->world;
	}
	r.set (&qfields::owner, self);
	r.set (&qfields::vr_fc_in, in);
	r.set (&qfields::vr_fc_edge, lip);
	r.set (&qfields::vr_fc_land, self->vr_fc_land);
	r.set (&qfields::vr_fc_low, hold);
	r.set (&qfields::vr_fc_norm, n);
	r.set (&qfields::vr_fc_at, G->time);
	r.set (&qfields::think, game::Fn (fnum::VR_FC_Rig));
	r.set (&qfields::nextthink, G->time + 0.05f);
	return r;
}

// Down the wall from its edge, a few steps a time (three lines each), as it is: bumps, slopes, overhangs; to the floor, or
// to where it ends over one. 0: not there yet, 1: its rig made, -1: no good.
int Probe (Ent self, Ent& rig)
{
	QCPP_VM ();
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	for (int i = 0; i < kProbes; i++)
	{
		const glm::vec3 p = self->vr_fc_low, n = self->vr_fc_norm;
		if (self->vr_fc_lip.z - p.z > qvr::vr_foeai_climb_height.value)
		{
			Why (self, "too high");
			return -1;
		}
		const glm::vec3 from = p + n * 10.0f, to = from - UpAlong (n) * kProbe;
		Touch next = Line (from, to, self);
		if (next.inside)
		{
			Why (self, "its wall closes up");
			return -1;
		}
		if (!next.hit)
		{
			next = Line (to, to - n * 40.0f, self);
		}
		if (next.hit && next.n.z >= kFloor)
		{
			// (a step in the wall too narrow to stand on: on down its own face)
			const glm::vec3 in = Into (n), past = next.at - in * 30.0f;
			const Touch step = Line (past + up * 10.0f, past - up * 26.0f, self);
			const Touch face = step.hit || step.inside ? Touch {} : Line (past - up * 12.0f, next.at - up * 12.0f, self);
			if (!face.hit || !Steep (face.n) || !Holds (-face.n))
			{
				rig = Foot (self, next.at, false);
				return rig ? 1 : -1;
			}
			next = face;
		}
		if (!next.hit)
		{
			// (the wall ends here: a slab's or a balcony's underside; it leaps up to it from the floor)
			const glm::vec3 out = p + n * 20.0f;
			const Touch floor = Line (out, out - up * (qvr::vr_foeai_climb_leap.value + kUp + 34.0f), self);
			if (!floor.hit || floor.n.z < kFloor)
			{
				Why (self, "its wall ends too high up");
				return -1;
			}
			rig = Foot (self, floor.at, true);
			return rig ? 1 : -1;
		}
		if (!Steep (next.n) || !Holds (-next.n))
		{
			Why (self, "a ceiling, or nothing to hold on to");
			return -1;
		}
		// room for its body
		const Touch room = Line (p + n * 34.0f, next.at + next.n * 34.0f, self);
		if (room.inside || (room.hit && room.n.z < kFloor))
		{
			Why (self, "no room on the way up");
			return -1;
		}
		self.set (&qfields::vr_fc_low, next.at);
		self.set (&qfields::vr_fc_norm, qbi::normalize (n * 0.35f + next.n * 0.65f));
	}
	return 0;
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
	// (its rig keeps it out of the walls: its box is wider than its body held to one)
	g.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	g.set (&qfields::velocity, glm::vec3 (0.0f));
	g.set (&qfields::flags, (float)((int)g->flags & ~(int)qk::FL_ONGROUND));
	g.set (&qfields::think, game::Fn (fnum::VR_FC_Hang));
	g.set (&qfields::nextthink, G->time + 0.1f);
	qc::sound (g, qk::CHAN_VOICE, QS ("demon/djump.wav"), 1.0f, qk::ATTN_NORM);
	qc::VR_AG_Log (QS ("foeai: leaps onto the wall"));
}

// Degrees up from level of a face's own slope: 90 upright, more leaning out.
float Slope (glm::vec3 n)
{
	const glm::vec3 t = UpAlong (n);
	const float flat = qdot (t, Into (n));
	return 90.0f - za::atan2 (flat, t.z) * 57.29578f;
}

// --- over the edge ---
// Its way over, as keys: a frame, its pitch, a point of its body (its claws', then its hind feet's: the model's own places
// in that frame) and where that point is then, from the edge: `s` into the ledge, `h` over it. What lies between them is
// drawn smooth. The edge, the ledge's height under its claws and the place it stands at last are the map's as they are.
struct Key
{
	float t; // s, of a mantle of kMantle
	float frame;
	float pitch;
	float lean; // ... this share of how far the wall is off upright on top
	float x, z; // the point, in the model
	float s, h;
	float claws; // the share of the height under its claws (else its place's) that `h` is over
};
constexpr float kMantle = 1.3f;
constexpr float kHangAt = 0.24f; // where it hangs while you are in its way
constexpr float kChestUp = 0.74f; // from here on it would fall onto the ledge, not off it
constexpr Key kKeys[] = {
    {0.0f, 37.0f, 50.0f, 1.0f, 49.5f, 19.0f, 4.0f, -2.0f, 1.0f}, // $leap11: its claws come over the edge
    {0.14f, 37.0f, 44.0f, 1.0f, 49.5f, 19.0f, 7.0f, 0.0f, 1.0f},
    {0.34f, 37.0f, 40.0f, 0.8f, 49.5f, 19.0f, 8.0f, 0.0f, 1.0f}, // ... it hangs by them
    {0.52f, 38.0f, 52.0f, 0.4f, 59.0f, -14.5f, 25.0f, 0.0f, 1.0f}, // $leap12: reaching further in, pulling
    {0.74f, 38.0f, 22.0f, 0.2f, 59.0f, -14.5f, 36.0f, 3.0f, 1.0f}, // ... its chest on the ledge
    {0.98f, 54.0f, 12.0f, 0.0f, 8.0f, -25.0f, 4.0f, 0.0f, 0.5f}, // $attacka1: one hind foot on the edge
    {1.16f, 15.0f, 4.0f, 0.0f, 0.0f, -25.0f, 10.0f, 0.0f, 0.0f}, // $walk3: ... the other
    {1.3f, 28.0f, 0.0f, 0.0f, 0.0f, -24.0f, 0.0f, 0.0f, 0.0f}, // $leap2: it stands, crouched (at its place: VR_FC_Rig's)
};
constexpr int kKeyCount = (int)(sizeof (kKeys) / sizeof (kKeys[0]));

struct Place
{
	glm::vec3 at {0.0f};
	float pitch = 0.0f;
};

Place KeyPlace (Ent g, Ent r, int i)
{
	const Key& k = kKeys[i];
	const glm::vec3 lip = r->vr_fc_edge, in = r->vr_fc_in, land = r->vr_fc_land;
	Place p;
	if (i == kKeyCount - 1)
	{
		p.at = land;
		return p;
	}
	p.pitch = k.pitch + k.lean * r->vr_fc_lean;
	const float a = p.pitch * 0.0174532925f, c = qbi::cos (a), s = qbi::sin (a);
	const float claws = k.s < 16.0f ? r->vr_fc_claw_z : r->vr_fc_claw_in;
	const float floor = claws * k.claws + (land.z + g->mins.z) * (1.0f - k.claws);
	p.at = lip + in * (k.s - (k.x * c - k.z * s));
	p.at.z = floor + k.h - (k.x * s + k.z * c);
	// (it stands a little aside of the edge it came over, or further in: there by and by)
	if (i >= kKeyCount - 3)
	{
		glm::vec3 off = land - (lip + in * 19.0f);
		off.z = 0.0f;
		p.at += off * (i == kKeyCount - 2 ? 0.6f : 0.25f);
	}
	return p;
}

// Where it is `t` into its mantle (smooth through the keys), and its pitch.
Place Mantle (Ent g, Ent r, float t)
{
	t = qbi::max_ (0.0f, qbi::min_ (kMantle, t));
	int i = 0;
	while (i < kKeyCount - 2 && t >= kKeys[i + 1].t)
	{
		i++;
	}
	const int a = i > 0 ? i - 1 : 0, d = i + 2 < kKeyCount ? i + 2 : kKeyCount - 1;
	const Place pa = KeyPlace (g, r, a), pb = KeyPlace (g, r, i), pc = KeyPlace (g, r, i + 1), pd = KeyPlace (g, r, d);
	const float ta = kKeys[a].t, tb = kKeys[i].t, tc = kKeys[i + 1].t, td = kKeys[d].t;
	const float span = tc - tb, u = (t - tb) / span;
	const float m0 = span / qbi::max_ (0.001f, tc - ta), m1 = span / qbi::max_ (0.001f, td - tb);
	const float u2 = u * u, u3 = u2 * u;
	const float h0 = 2.0f * u3 - 3.0f * u2 + 1.0f, h1 = u3 - 2.0f * u2 + u, h2 = 3.0f * u2 - 2.0f * u3, h3 = u3 - u2;
	Place p;
	p.at = pb.at * h0 + (pc.at - pa.at) * (h1 * m0) + pc.at * h2 + (pd.at - pb.at) * (h3 * m1);
	p.pitch = pb.pitch * h0 + (pc.pitch - pa.pitch) * (h1 * m0) + pc.pitch * h2 + (pd.pitch - pb.pitch) * (h3 * m1);
	return p;
}

// Its frame then: the next key's from a little before it (the drawing takes 0.1 s from one to the next).
float MantleFrame (float t)
{
	float frame = kKeys[0].frame;
	for (int i = 1; i < kKeyCount; i++)
	{
		const float from = kKeys[i - 1].t, to = kKeys[i].t;
		if (t >= from + (to - from) * 0.35f)
		{
			frame = kKeys[i].frame;
		}
	}
	return frame;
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
		if (G->trace_fraction < 1.0f && r->vr_fc_stall > 0.25f)
		{
			// (one of its own in the way: over its back)
			bi::tracebox (self->origin + lift, self->mins, self->maxs, r->origin + lift, 1.0f, self);
		}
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
		Why (self, "stuck on its way there");
		Drop (self, r, 3.0f);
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
	return deep > -32.0f && deep < 46.0f && aside < 32.0f && to.z > 0.0f && to.z < 64.0f;
}

// Held up at the edge by you: it claws at you.
void StrikeAtEdge (Ent g, Ent r)
{
	QCPP_VM ();
	const Ent foe = g->enemy;
	if (G->time < r->vr_fc_struck || !foe || qbi::vlen (foe->origin - g->origin) > 96.0f)
	{
		return;
	}
	r.set (&qfields::vr_fc_struck, G->time + 0.7f);
	qc::sound (g, qk::CHAN_WEAPON, QS ("demon/dhit2.wav"), 1.0f, qk::ATTN_NORM);
	qc::T_Damage (foe, g, g, 8.0f + 5.0f * qbi::random ());
}

// Its claws at the edge: `lip` there. False: no room to stand over it.
bool Hook (Ent g, Ent r, glm::vec3 lip, glm::vec3 n)
{
	QCPP_VM ();
	const glm::vec3 in = Into (n), up (0.0f, 0.0f, 1.0f);
	const Touch brim = Line (lip - in * 24.0f - up * 3.0f, lip + in * 24.0f - up * 3.0f, g);
	if (brim.hit)
	{
		lip = brim.at + up * 3.0f; // (where the wall really ends)
	}
	glm::vec3 land;
	if (!Landing (g, lip, in, land))
	{
		if (qbi::vlen (lip - r->vr_fc_edge) > 40.0f)
		{
			return false;
		}
		lip = r->vr_fc_edge; // (where the search found room)
		land = r->vr_fc_land;
	}
	// (the ledge under its claws: a slope, a broken edge)
	const auto under = [&] (float deep)
	{
		const glm::vec3 claws = lip + in * deep;
		const Touch floor = Line (claws + up * 26.0f, claws - up * 24.0f, g);
		return floor.hit ? floor.at.z : lip.z;
	};
	r.set (&qfields::vr_fc_claw_z, under (8.0f));
	r.set (&qfields::vr_fc_claw_in, under (32.0f));
	r.set (&qfields::vr_fc_edge, lip);
	r.set (&qfields::vr_fc_land, land);
	r.set (&qfields::vr_fc_in, in);
	r.set (&qfields::vr_fc_lean, qbi::max_ (-40.0f, qbi::min_ (35.0f, Slope (n) - 90.0f)));
	r.set (&qfields::vr_fc_from, g->origin);
	r.set (&qfields::vr_fc_yaw, g->angles.x);
	r.set (&qfields::vr_fc_at, G->time);
	r.set (&qfields::vr_fc_stall, 0.0f);
	r.set (&qfields::vr_fc_beat, 0.0f);
	r.set (&qfields::vr_fc_beside, 0.0f);
	g.set (&qfields::vr_fc_state, (float)over);
	return true;
}

// Up the wall as it is: its feet's and its claws' places looked for on it (three lines, up to two more by its top), its
// body along the line through them.
void Climb (Ent g, Ent r)
{
	QCPP_VM ();
	const float dt = G->frametime;
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	const glm::vec3 o = g->origin;
	glm::vec3 n = r->vr_fc_norm, t = UpAlong (n);
	const float rise = qdot (o - r->vr_fc_from, t);
	r.set (&qfields::vr_fc_from, o);
	const float was = r->vr_fc_rise;
	r.set (&qfields::vr_fc_rise, was + qbi::max_ (0.0f, rise));
	if (qbi::floor (r->vr_fc_rise / kReach) != qbi::floor (was / kReach))
	{
		Claw (g, r, 42.0f, 100.0f);
	}
	const float speed = qbi::max_ (20.0f, qvr::vr_foeai_climb_speed.value) * qc::VR_AGAI_Skill (0.85f, 1.0f, 1.2f);
	r.set (&qfields::vr_fc_stall, rise < speed * dt * 0.3f ? r->vr_fc_stall + dt : qbi::max_ (0.0f, r->vr_fc_stall - dt));
	if (r->vr_fc_stall > 0.9f)
	{
		Why (g, "stuck on the wall");
		LetGo (g, r, false);
		return;
	}
	const auto look = [&] (float along)
	{
		const glm::vec3 from = o + t * along;
		return Line (from + n * 20.0f, from - n * 46.0f, g);
	};
	Touch low = look (-kDown), high = look (kUp);
	low.hit = low.hit && low.n.z < kFloor;
	if (!high.hit)
	{
		// (leaning out over it from here on: met from below)
		const Touch ahead = Line (o + n * 4.0f, o + n * 4.0f + t * (kUp + 8.0f), g);
		if (ahead.hit)
		{
			high = ahead;
		}
	}
	const bool goesOn = high.hit && high.n.z < kFloor;
	if (!low.hit && !goesOn && r->vr_fc_edge.z - o.z >= kHook * t.z)
	{
		Why (g, "wall gone");
		LetGo (g, r, false);
		return;
	}
	glm::vec3 base = o - n * kBody, m = n;
	if (low.hit && goesOn)
	{
		const glm::vec3 d = qbi::normalize (high.at - low.at);
		const glm::vec3 both = low.n + high.n;
		m = qbi::normalize (both - d * qdot (both, d));
		base = low.at + d * qdot (o - low.at, d);
		const Touch mid = look (0.0f);
		if (mid.hit && mid.n.z < kFloor)
		{
			base += m * qbi::max_ (0.0f, qdot (mid.at - base, m)); // (a bump under its belly)
		}
	}
	else if (low.hit || goesOn)
	{
		const Touch& one = low.hit ? low : high;
		m = one.n;
		base = o - m * qdot (o - one.at, m);
	}
	if (qbi::vlen (m) < 0.5f || !Steep (m))
	{
		m = n;
	}
	n = qbi::normalize (n + (m - n) * (1.0f - za::exp (-9.0f * dt)));
	r.set (&qfields::vr_fc_norm, n);
	t = UpAlong (n);
	const glm::vec3 in = Into (n);
	Pose (g, Slope (n) - kBowed, bi::vectoyaw (in));
	if (!goesOn)
	{
		// (nothing more under its claws: the edge, as it is here)
		const glm::vec3 past = o + in * (kBody + 14.0f);
		const Touch top = Line (past + up * 66.0f, past - up * 16.0f, g);
		glm::vec3 lip = r->vr_fc_edge;
		if (top.hit && top.n.z >= kFloor)
		{
			const glm::vec3 c = low.hit ? low.at : base;
			const glm::vec3 along = low.hit && Steep (low.n) ? UpAlong (low.n) : t;
			lip = c + along * ((top.at.z - c.z) / qbi::max_ (0.3f, along.z));
		}
		else if (high.hit)
		{
			lip = high.at;
		}
		if (lip.z - o.z < kHook * t.z)
		{
			if (!Hook (g, r, lip, n))
			{
				Why (g, "no room over the edge");
				LetGo (g, r, false);
			}
			return;
		}
	}
	// (in pulls, a claw at a time)
	const float pull = 1.0f + 0.45f * qbi::cos (r->vr_fc_rise / kReach * 6.2831853f);
	float gain = speed * pull * dt;
	bi::traceline (o, o + t * (gain + 12.0f), 0.0f, g);
	if (G->trace_fraction < 1.0f)
	{
		gain = 0.0f; // (somebody in its way, or a ceiling)
	}
	glm::vec3 side = base + n * kBody - o;
	side -= t * qdot (side, t);
	const float far = qbi::vlen (side), most = 170.0f * dt;
	if (far > most)
	{
		side = side * (most / far);
	}
	MoveTo (g, r, o + side + t * gain, 400.0f);
}

// Over the edge: its claws on it, its chest, one hind leg, the other.
void Over (Ent g, Ent r)
{
	QCPP_VM ();
	const float dt = G->frametime;
	const float rate = kMantle / qbi::max_ (0.3f, qvr::vr_foeai_climb_mantle.value);
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	const glm::vec3 lip = r->vr_fc_edge, in = r->vr_fc_in, land = r->vr_fc_land;
	const glm::vec3 right (in.y, -in.x, 0.0f);
	float t = (G->time - r->vr_fc_at) * rate;
	const bool hangs = t >= kHangAt && t < 0.4f, ends = t >= kMantle;
	if ((hangs || ends) && ((hangs && r->vr_fc_beside == 0.0f && InItsWay (g, r)) || !Fits (g, land, 0.0f)))
	{
		// (you, or somebody, where it would come up: it hangs by its claws and strikes at you; on up when you step back)
		t = hangs ? kHangAt : kMantle;
		r.set (&qfields::vr_fc_at, G->time - t / rate);
		const float was = r->vr_fc_stall;
		r.set (&qfields::vr_fc_stall, was + dt);
		StrikeAtEdge (g, r);
		// (by and by it comes up beside whoever that is: one place looked at a time)
		const int look = (int)qbi::floor (r->vr_fc_stall * 8.0f);
		if (hangs && r->vr_fc_stall > 0.9f && look != (int)qbi::floor (was * 8.0f))
		{
			const float aside = (look & 1 ? 1.0f : -1.0f) * (34.0f + 14.0f * (float)((look / 2) % 3));
			glm::vec3 there;
			if (Landing (g, lip + right * aside, in, there) && Fits (g, there, 0.0f))
			{
				r.set (&qfields::vr_fc_land, there);
				r.set (&qfields::vr_fc_beside, 1.0f);
			}
		}
		if (r->vr_fc_stall > qvr::vr_foeai_climb_hang.value)
		{
			LetGo (g, r, false);
			return;
		}
	}
	else if (ends)
	{
		const game::Fn run = r->vr_fc_think;
		Upright (g);
		bi::setorigin (g, land);
		End (g, r);
		g.set (&qfields::velocity, in * 60.0f - up * 30.0f);
		g.set (&qfields::think, run);
		g.set (&qfields::vr_fc_climbs, g->vr_fc_climbs + 1.0f);
		g.set (&qfields::vr_fc_next, G->time + 0.2f); // (another wall behind this ledge: straight on)
		g.set (&qfields::vr_fc_no, G->time - 60.0f);
		g.set (&qfields::vr_fd_next, G->time + qvr::vr_foeai_climb_down_rest.value); // (down again not at once)
		qc::VR_AG_Log (QS ("foeai: over the edge"));
		return;
	}
	// what each part of it does to the ledge
	constexpr float beats[] = {0.1f, 0.5f, 0.96f, 1.14f};
	const int beat = (int)r->vr_fc_beat;
	if (beat < 4 && t >= beats[beat])
	{
		r.set (&qfields::vr_fc_beat, (float)(beat + 1));
		const float deep[] = {5.0f, 22.0f, 5.0f, 9.0f};
		for (int i = -1; i <= 1; i += 2)
		{
			if (beat >= 2 && (i > 0) == (beat == 2))
			{
				continue; // (one foot, then the other)
			}
			const glm::vec3 at = lip + in * deep[beat] + right * (float)(i * (beat >= 2 ? 9 : 15));
			const Touch floor = Line (at + up * 20.0f, at - up * 24.0f, g);
			if (floor.hit)
			{
				Bite (floor.at, floor.n, beat == 0 ? 230.0f : 120.0f);
			}
			if (beat == 0)
			{
				Bite (lip + right * (float)(i * 12) - in * 1.0f - up * 3.0f, -in, 150.0f); // (and down the wall)
			}
		}
		if (beat < 2)
		{
			Scrape (g);
		}
	}
	g.set (&qfields::frame, MantleFrame (t));
	g.set (&qfields::nextthink, G->time + 0.1f);
	const float next = qbi::min_ (kMantle, t + dt * rate);
	Place p = Mantle (g, r, next);
	// (from where the climb left it)
	const float left = 1.0f - Smooth (next / 0.2f);
	if (left > 0.0f)
	{
		const Place first = Mantle (g, r, 0.0f);
		p.at += (r->vr_fc_from - first.at) * left;
		p.pitch += (r->vr_fc_yaw - first.pitch) * left;
	}
	MoveTo (g, r, p.at, 900.0f);
	Pose (g, p.pitch, bi::vectoyaw (in));
}
} // namespace

namespace qc
{

// Its think on the wall: none of its own (VR_FC_Rig moves it and sets its frame each server frame).
void VR_FC_Hang (Ent self)
{
	QCPP_FN (VR_FC_Hang);
	self.set (&qfields::nextthink, G->time + 0.1f);
	const Ent r = self->vr_fc_rig;
	if (!r || r->owner != self)
	{
		// (never: its rig gone without it)
		self.set (&qfields::vr_fc_state, 0.0f);
		self.set (&qfields::gravity, 0.0f);
		self.set (&qfields::movetype, qk::MOVETYPE_STEP);
		Upright (self);
		if (qc::VR_AD_Code (self) != 0.0f)
		{
			qc::VR_AD_RunNow (self);
		}
		else if (self->cu_th_run)
		{
			self.set (&qfields::think, self->cu_th_run);
		}
		else
		{
			self.set (&qfields::think, self->th_run);
		}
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
		if (g->vr_knockdown != 0.0f && g->vr_kd_movetype == qk::MOVETYPE_NOCLIP)
		{
			g.set (&qfields::vr_kd_movetype, qk::MOVETYPE_STEP); // (its rig's was no movement of its own to get up with)
		}
		End (g, r); // (its death's now, or a knockdown's)
		return;
	}
	const float dt = G->frametime;
	const float since = G->time - r->vr_fc_at;
	if (state == fall)
	{
		Pose (g, g->angles.x * (1.0f - Smooth (since / 0.4f)), g->angles.y);
		g.set (&qfields::frame, r->vr_fc_hard != 0.0f ? kPainFrame : kLeapFrame + 5.0f);
		if (!((int)g->flags & (int)qk::FL_ONGROUND) && since < 3.0f)
		{
			g.set (&qfields::nextthink, G->time + 0.1f);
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
	// (flinched: it holds on, unless it was hurt enough, below)
	g.set (&qfields::think, game::Fn (fnum::VR_FC_Hang));
	g.set (&qfields::nextthink, G->time + 0.1f);
	const glm::vec3 in = r->vr_fc_in;
	// (hurt enough, or shoved: thrown off the wall faster than it was sent)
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
	if (state == leap)
	{
		const glm::vec3 n = r->vr_fc_norm, from = r->vr_fc_from;
		const glm::vec3 to = r->vr_fc_low + n * kBody;
		// (a higher one takes longer)
		const float takes = kLeapTime * za::sqrt (qbi::max_ (1.0f, (to.z - from.z) / kLeapUp));
		const float u = (since + dt) / takes, w = qbi::min_ (1.0f, u);
		// (its arms up at the wall; later frames of the leap rear up further than the wall lets it)
		g.set (&qfields::frame,
		       since > takes * 0.65f ? kLeftFrame : kLeapFrame + qbi::min_ (2.0f, qbi::floor (since * 10.0f)));
		glm::vec3 next = from + (to - from) * w;
		next.z = from.z + (to.z - from.z) * qbi::sin (w * 1.5707963f) + 8.0f * 4.0f * w * (1.0f - w);
		bi::traceline (g->origin, next, 0.0f, g);
		if (G->trace_fraction < 1.0f)
		{
			Why (g, "something in the way of its leap");
			LetGo (g, r, false);
			return;
		}
		MoveTo (g, r, next, 900.0f);
		const float turn = Turn (bi::vectoyaw (Into (n)) - r->vr_fc_yaw);
		Pose (g, (Slope (n) - kBowed) * Smooth (u * 1.3f - 0.3f), r->vr_fc_yaw + turn * Smooth (u * 1.5f));
		if (u < 1.0f)
		{
			return;
		}
		g.set (&qfields::vr_fc_state, (float)climb);
		r.set (&qfields::vr_fc_at, G->time);
		r.set (&qfields::vr_fc_from, g->origin);
		Claw (g, r, 40.0f, 230.0f);
		Claw (g, r, 32.0f, 230.0f);
		return;
	}
	if (state == climb)
	{
		// (from its strokes: the left claw up and pulling, then the right)
		const float turn = qbi::floor (r->vr_fc_rise / kReach * 4.0f);
		const float stroke = turn - qbi::floor (turn / 8.0f) * 8.0f;
		g.set (&qfields::frame, stroke + (stroke < 4.0f ? kLeftFrame : kRightFrame - 4.0f));
		Climb (g, r);
		return;
	}
	Over (g, r);
}

bool VR_FA_ClimbStep (Ent self, float dist)
{
	if (self->vr_fc_state != 0.0f)
	{
		return self->vr_fc_state != (float)toFoot || Approach (self, dist);
	}
	QCPP_VM ();
	const Ent foe = self->enemy;
	if (G->time < self->vr_fc_next || !foe || !qc::VR_FA_On (qvr::vr_foeai_climb.value) ||
	    !QCPP_SEQ (self->classname, QS ("monster_demon1")))
	{
		return false;
	}
	// (right under your ledge it doesn't see you, and runs to where it last did: it knows you are up there a while longer)
	if (self->goalentity == foe)
	{
		self.set (&qfields::vr_fc_knew, G->time);
	}
	else if (self->goalentity != self->stl_marker || G->time > self->vr_fc_knew + qvr::vr_foeai_climb_mind.value)
	{
		return false;
	}
	const float high = Feet (foe) - Feet (self);
	if (high < kLeast || high > qvr::vr_foeai_climb_height.value + 60.0f || !((int)self->flags & (int)qk::FL_ONGROUND))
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
	// (it looks for its wall while it thinks of it)
	if (self->vr_fc_look < 2.0f)
	{
		March (self, foe);
		return false;
	}
	if (self->vr_fc_look == 2.0f)
	{
		if (!Edge (self))
		{
			NextWay (self);
		}
		return false;
	}
	if (G->time - self->vr_fc_no < qvr::vr_foeai_climb_wait.value / qbi::max_ (0.2f, qvr::vr_foeai.value))
	{
		return false;
	}
	Ent r = G->world;
	const int found = Probe (self, r);
	if (found < 0)
	{
		NextWay (self);
	}
	if (found > 0)
	{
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
	}
	return found > 0;
}

} // namespace qc
