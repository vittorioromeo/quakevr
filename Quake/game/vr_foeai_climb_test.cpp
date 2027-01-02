// vr_foeai_climb_test.cpp -- foeclimb's test (vr_agrunt_test 323; map e1m2), hand-written C++. You on the round tower's
// balcony in the last room, a fiend on the floor under it:
//   it climbs up to you (and never leaves the level, is never left in the air);
//   hurt on the wall it comes off it, alive, its own again (gravity, angles);
//   with vr_foeai_climb 0 it stays down;
//   you at twenty places of that balcony, three fiends under it: one is on its wall within 4 s of losing the way on foot
//   at nine in ten of them, and none is left hanging or stuck at any. Five of the places; `scratch4 1`: all twenty.
// On vrfoecliffs: a fiend up each of its walls (a rough cliff, 60 and 75 degrees, an overhang, steps, a rounded top, a
// broken edge), its claws on the edge as it pulls itself over, no jolt on the way.
// On any other map: you stay where you stand, a fiend at scratch1 scratch2 scratch3 (to try a wall);
//   none given: it goes to e1m2.
// Then the leap down at you: vr_foeai_climb_down_test.cpp; `scratch4 -N`: that alone, N rounds.
// Ends on `agtest: test 323 over`.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai_climb.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/orig_mon_demon.h"
#include "decls/vr.h"
#include "gview/vr_foeai_climb_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "cmd.h"
#include "console.h"
#include "server.h"
#include <glm/vec2.hpp>

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr glm::vec3 kYou (-260.0f, 20.0f, 489.0f);
constexpr glm::vec3 kFiend (-96.0f, 240.0f, 322.0f);
constexpr float kBalcony = 440.0f; // its feet above this: up there
constexpr float kTime = 24.0f; // s a climb may take, from its first sight of you
constexpr float kOffTime = 8.0f;
constexpr float kSoon = 4.0f; // s from losing the way to being on the wall
constexpr float kPlaceTime = 12.0f;

constexpr glm::vec2 kPlaces[] = {{-28.0f, 5.0f}, // (the note's: e1m2_2027-01-02_00-22-34)
                                 {-300.0f, 12.0f},  {-260.0f, 20.0f},  {-200.0f, 8.0f},    {-160.0f, 28.0f},
                                 {-128.0f, 4.0f},   {-96.0f, 36.0f},   {-60.0f, 30.0f},    {0.0f, 20.0f},
                                 {60.0f, 24.0f},    {100.0f, 10.0f},   {138.0f, -4.0f},    {-340.0f, -24.0f},
                                 {-290.0f, -30.0f}, {-330.0f, -80.0f}, {-365.0f, -130.0f}, {80.0f, -20.0f},
                                 {160.0f, -62.0f},  {150.0f, -100.0f}, {178.0f, -130.0f}};
constexpr int kPlaceCount = (int)(sizeof (kPlaces) / sizeof (kPlaces[0]));
constexpr glm::vec3 kBelow[] = {{-96.0f, 240.0f, 322.0f}, {-220.0f, 190.0f, 322.0f}, {60.0f, 190.0f, 322.0f}};

struct Cliff
{
	const char* what;
	glm::vec3 you;
	glm::vec3 fiend;
};
// (make_vrfoecliffs_map.py prints them)
constexpr Cliff kCliffs[] = {
    {"a rough cliff", {128.0f, 70.0f, 217.0f}, {88.0f, -250.0f, 26.0f}},
    {"60 degrees", {416.0f, 80.0f, 217.0f}, {376.0f, -250.0f, 26.0f}},
    {"75 degrees", {704.0f, 80.0f, 217.0f}, {664.0f, -250.0f, 26.0f}},
    {"an overhang", {992.0f, 70.0f, 217.0f}, {952.0f, -250.0f, 26.0f}},
    {"steps", {1280.0f, 100.0f, 217.0f}, {1240.0f, -250.0f, 26.0f}},
    {"a rounded top", {1568.0f, 110.0f, 217.0f}, {1528.0f, -250.0f, 26.0f}},
    {"a broken edge", {1856.0f, 100.0f, 217.0f}, {1816.0f, -250.0f, 26.0f}},
    {"a balcony", {2144.0f, 60.0f, 217.0f}, {2104.0f, -250.0f, 26.0f}},
};
constexpr int kCliffCount = (int)(sizeof (kCliffs) / sizeof (kCliffs[0]));

bool OnMap (const char* const name)
{
	return !q_strcasecmp (sv.name, name);
}

void Verdict (const char* const said, bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (said)), ok ? 1.0f : 0.0f);
}

Ent SpawnFiend (QG_VIEW* const G, glm::vec3 at = kFiend)
{
	const Ent was = G->self;
	const Ent g = bi::spawn ();
	G->self = g;
	g.set (&qfields::classname, QS ("monster_demon1"));
	bi::setorigin (g, at);
	E (g)->angles = glm::vec3 (0.0f, 270.0f, 0.0f);
	qc::monster_demon1 (g);
	G->self = was;
	G->vr_agt_grunt = g;
	qc::VR_AGT_Hunt (g);
	G->vr_fkt_t0 = G->time;
	G->vr_fkt_high = -9999.0f;
	G->vr_fkt_hit = 0.0f;
	G->vr_fkt_pitched = 0.0f;
	G->vr_fkt_jolt = 0.0f;
	G->vr_fkt_gap = -1.0f;
	G->vr_fkt_was = E (g)->angles;
	return g;
}

// How it moves on the wall: the most its pitch changes in a frame, its claws' distance from the ledge they hang on.
void Watch (QG_VIEW* const G, Ent g)
{
	const float state = E (g)->vr_fc_state;
	const float pitch = E (g)->angles.x;
	if (state == 3.0f || state == 4.0f)
	{
		G->vr_fkt_jolt = qbi::max_ (G->vr_fkt_jolt, qbi::fabs (pitch - G->vr_fkt_was.x));
	}
	G->vr_fkt_was = E (g)->angles;
	const Ent r = E (g)->vr_fc_rig;
	if (state == 4.0f && E (g)->frame == 37.0f && r && G->time > E (r)->vr_fc_at + 0.14f && G->time < E (r)->vr_fc_at + 0.34f)
	{
		const float a = pitch * 0.0174532925f, c = qbi::cos (a), h = qbi::sin (a);
		glm::vec3 claw = E (g)->origin + E (r)->vr_fc_in * (49.5f * c - 19.0f * h);
		claw.z += 49.5f * h + 19.0f * c;
		const glm::vec3 up (0.0f, 0.0f, 20.0f);
		bi::traceline (claw + up, claw - up, 1.0f, g);
		float gap = qbi::fabs (G->trace_endpos.z - claw.z);
		const glm::vec3 in = E (r)->vr_fc_in * 20.0f;
		bi::traceline (claw - in, claw + in, 1.0f, g); // (or the face beside them: a slope, a rounded edge)
		gap = qbi::min_ (gap, qbi::vlen (G->trace_endpos - claw));
		G->vr_fkt_gap = qbi::max_ (G->vr_fkt_gap, gap);
	}
}

bool Itself (Ent g)
{
	return E (g)->vr_fc_state == 0.0f && E (g)->vr_knockdown == 0.0f && qbi::fabs (E (g)->angles.x) < 1.0f &&
	       (E (g)->gravity == 0.0f || E (g)->gravity > 0.01f) && !E (g)->vr_fc_rig && E (g)->movetype == qk::MOVETYPE_STEP;
}

void RemoveMonsters (Ent p)
{
	for (Ent e = bi::nextent (p); e; e = bi::nextent (e))
	{
		if (((int)E (e)->flags & (int)qk::FL_MONSTER) && !e.ed ()->free)
		{
			bi::remove (e);
		}
	}
}

void Done (QG_VIEW* const G)
{
	if (G->vr_agt_step != 7.0f && !(::scratch1.value != 0.0f || ::scratch2.value != 0.0f || ::scratch3.value != 0.0f))
	{
		G->vr_agt_step = 7.0f; // (the leap down: vr_foeai_climb_down_test.cpp)
		qc::VR_FC_DownTestFrame (true);
		return;
	}
	Cvar_SetValueQuick (&qvr::vr_foeai, G->vr_fkt_foeai);
	Cvar_SetValueQuick (&qvr::vr_foeai_climb, G->vr_fkt_climb);
	Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
}

// What a fiend that isn't up is about.
void Tell (QG_VIEW* const G, Ent p, Ent e)
{
	const Ent goal = E (e)->goalentity;
	Con_Printf ("agtest: foeclimb:   at %.0f %.0f %.0f, frame %.0f, state %.0f, after you %d, its goal you %d its marker %d (%.0f %.0f %.0f), the way lost for %.1f s, asks in %.1f s, looks %.0f, a way on foot %.0f, you at %.0f %.0f %.0f on the ground %d\n",
	            E (e)->origin.x,
	            E (e)->origin.y,
	            E (e)->origin.z,
	            E (e)->frame,
	            E (e)->vr_fc_state,
	            (int)(E (e)->enemy == p),
	            (int)(goal == p),
	            (int)(goal == E (e)->stl_marker),
	            goal ? E (goal)->origin.x : 0.0f,
	            goal ? E (goal)->origin.y : 0.0f,
	            goal ? E (goal)->origin.z : 0.0f,
	            E (e)->vr_fc_no != 0.0f ? G->time - E (e)->vr_fc_no : 0.0f,
	            E (e)->vr_fc_ask - G->time,
	            E (e)->vr_fc_look,
	            bi::navreach (e, p),
	            E (p)->origin.x,
	            E (p)->origin.y,
	            E (p)->origin.z,
	            (int)(((int)E (p)->flags & (int)qk::FL_ONGROUND) != 0));
}

// You at place after place of the balcony, three fiends below.
void Places (QG_VIEW* const G, Ent p)
{
	const int i = (int)G->vr_fkt_place;
	const glm::vec3 you (kPlaces[i].x, kPlaces[i].y, 489.0f);
	if (G->vr_fkt_new != 0.0f)
	{
		G->vr_fkt_new = 0.0f;
		RemoveMonsters (p);
		E (p)->angles = glm::vec3 (0.0f, 90.0f, 0.0f);
		bi::setorigin (p, you);
		for (const glm::vec3 at : kBelow)
		{
			SpawnFiend (G, at);
		}
		G->vr_fkt_lost = 0.0f;
		G->vr_fkt_wall = 0.0f;
		return;
	}
	if (qbi::vlen (E (p)->origin - you) > 8.0f)
	{
		bi::setorigin (p, you);
	}
	bool up = false, all = true;
	for (Ent e = bi::find (G->world, fld::classname, QS ("monster_demon1")); e;
	     e = bi::find (e, fld::classname, QS ("monster_demon1")))
	{
		if (G->vr_fkt_lost == 0.0f && E (e)->vr_fc_no != 0.0f)
		{
			G->vr_fkt_lost = G->time;
		}
		if (G->vr_fkt_wall == 0.0f && E (e)->vr_fc_state >= 2.0f)
		{
			G->vr_fkt_wall = G->time;
		}
		up = up || E (e)->vr_fc_climbs > 0.0f;
		all = all && E (e)->vr_fc_state < 2.0f;
	}
	const float since = G->time - G->vr_fkt_t0;
	// (up, and the others off the wall too, or it took too long)
	if ((!up && since < kPlaceTime) || (!all && since < kPlaceTime + 12.0f))
	{
		return;
	}
	const float soon = G->vr_fkt_wall != 0.0f ? G->vr_fkt_wall - G->vr_fkt_lost : -1.0f;
	const bool good = soon >= 0.0f && soon <= kSoon && up;
	G->vr_fkt_good += good ? 1.0f : 0.0f;
	G->vr_fkt_left += all ? 0.0f : 1.0f;
	Con_Printf ("agtest: foeclimb: place %d (%.0f %.0f): on the wall %.1f s after losing the way, up %d, over after %.1f s%s\n",
	            i,
	            you.x,
	            you.y,
	            soon,
	            (int)up,
	            since,
	            good ? "" : " -- NOT GOOD");
	for (Ent e = bi::find (G->world, fld::classname, QS ("monster_demon1")); e && !good;
	     e = bi::find (e, fld::classname, QS ("monster_demon1")))
	{
		Tell (G, p, e);
	}
	G->vr_fkt_new = 1.0f;
	const bool every = ::scratch4.value != 0.0f;
	const int next = i + (every ? 1 : 4);
	G->vr_fkt_place = (float)next;
	if (next < kPlaceCount)
	{
		return;
	}
	RemoveMonsters (p);
	const int places = every ? kPlaceCount : (kPlaceCount + 3) / 4;
	Verdict (va ("foeclimb: the balcony: soon on the wall, and up, from %g of %d places, %g left hanging",
	             G->vr_fkt_good,
	             places,
	             G->vr_fkt_left),
	         G->vr_fkt_good >= (float)places * 0.9f && G->vr_fkt_left == 0.0f);
	Done (G);
}

// A wall after the other: you over it, a fiend under it. `you`: where; any other map's: where you stand.
void Cliffs (QG_VIEW* const G, Ent p, bool ours)
{
	const int i = (int)G->vr_fkt_place;
	const int only = ours ? (int)::scratch4.value : 0; // (only this one, from 1)
	if (ours && only > 0 && i != only - 1)
	{
		G->vr_fkt_place = (float)(only - 1);
		return;
	}
	if (G->vr_fkt_new != 0.0f)
	{
		G->vr_fkt_new = 0.0f;
		RemoveMonsters (p);
		if (ours)
		{
			G->vr_fkt_you = kCliffs[i].you;
			bi::setorigin (p, kCliffs[i].you);
		}
		else
		{
			G->vr_fkt_you = E (p)->origin;
		}
		SpawnFiend (G, ours ? kCliffs[i].fiend : glm::vec3 (::scratch1.value, ::scratch2.value, ::scratch3.value));
		return;
	}
	if (qbi::vlen (E (p)->origin - G->vr_fkt_you) > 8.0f)
	{
		bi::setorigin (p, G->vr_fkt_you);
	}
	const Ent g = G->vr_agt_grunt;
	const bool alive = !g.ed ()->free && E (g)->health > 0.0f;
	if (alive)
	{
		Watch (G, g);
	}
	const float since = G->time - G->vr_fkt_t0;
	const bool up = alive && Itself (g) && E (g)->vr_fc_climbs > 0.0f && E (g)->origin.z > E (p)->origin.z - 40.0f &&
	                ((int)E (g)->flags & (int)qk::FL_ONGROUND);
	if (alive && !up && since < kTime)
	{
		return;
	}
	Verdict (va ("foeclimb: %s: %s after %.1f s, %g climbs, at %.0f %.0f %.0f, its claws %.1f from the ledge, at most %.1f degrees a frame",
	             ours ? kCliffs[i].what : "here",
	             up ? "up to you" : "not up",
	             since,
	             alive ? E (g)->vr_fc_climbs : -1.0f,
	             alive ? E (g)->origin.x : 0.0f,
	             alive ? E (g)->origin.y : 0.0f,
	             alive ? E (g)->origin.z : 0.0f,
	             G->vr_fkt_gap,
	             G->vr_fkt_jolt),
	         up && G->vr_fkt_gap >= 0.0f && G->vr_fkt_gap < 9.0f && G->vr_fkt_jolt < 8.0f);
	if (alive && !up)
	{
		Tell (G, p, g);
	}
	G->vr_fkt_new = 1.0f;
	G->vr_fkt_place = (float)(i + 1);
	if (ours && only == 0 && i + 1 < kCliffCount)
	{
		return;
	}
	Done (G);
}
} // namespace

namespace qc
{

void VR_FC_TestFrame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	E (p)->health = 100.0f;
	E (p)->velocity = glm::vec3 (0.0f, 0.0f, 0.0f);
	const int step = (int)G->vr_agt_step;
	if (step == 99)
	{
		return; // (the next map is loading)
	}
	if (step == 0)
	{
		const bool asked = ::scratch1.value != 0.0f || ::scratch2.value != 0.0f || ::scratch3.value != 0.0f;
		if (!OnMap ("e1m2") && !OnMap ("vrfoecliffs") && !asked)
		{
			G->vr_agt_step = 99.0f; // (it goes on there: vr_agrunt_test stays set)
			Cbuf_AddText ("map e1m2\n");
			return;
		}
		G->vr_fkt_place = 0.0f;
		G->vr_fkt_new = 1.0f;
		G->vr_fkt_good = 0.0f;
		G->vr_fkt_left = 0.0f;
		G->vr_fkt_foeai = qvr::vr_foeai.value;
		G->vr_fkt_climb = qvr::vr_foeai_climb.value;
		Cvar_SetValueQuick (&qvr::vr_foeai, 1.0f);
		Cvar_SetValueQuick (&qvr::vr_foeai_climb, 1.0f);
		RemoveMonsters (p); // (the map's own: they would hurt it)
		if (::scratch4.value < 0.0f)
		{
			Done (G); // (the leap down alone)
			return;
		}
		if (!OnMap ("e1m2"))
		{
			G->vr_agt_step = OnMap ("vrfoecliffs") ? 5.0f : 6.0f;
			return;
		}
		bi::setorigin (p, kYou);
		SpawnFiend (G);
		G->vr_agt_step = 1.0f;
		return;
	}
	if (step == 4)
	{
		Places (G, p);
		return;
	}
	if (step == 7)
	{
		if (!qc::VR_FC_DownTestFrame (false))
		{
			Done (G);
		}
		return;
	}
	if (step >= 5)
	{
		Cliffs (G, p, step == 5);
		return;
	}
	if (qbi::vlen (E (p)->origin - kYou) > 8.0f)
	{
		bi::setorigin (p, kYou); // (no blow or push moves you)
	}
	const bool alive = !g.ed ()->free && E (g)->health > 0.0f;
	const float feet = alive ? E (g)->origin.z + E (g)->mins.z : -9999.0f;
	const float since = G->time - G->vr_fkt_t0;
	G->vr_fkt_high = qbi::max_ (G->vr_fkt_high, feet);
	if (alive && E (g)->vr_fc_state == 3.0f && E (g)->angles.x > 55.0f)
	{
		G->vr_fkt_pitched = 1.0f;
	}
	const bool itself = alive && Itself (g);
	if (alive)
	{
		Watch (G, g);
	}
	bool done = false;
	if (step == 1)
	{
		const bool up = itself && feet > kBalcony && ((int)E (g)->flags & (int)qk::FL_ONGROUND);
		if (up || !alive || since > kTime)
		{
			const char* const
			    said = va ("foeclimb: up to you: %s after %.1f s, its feet at %.0f (the highest %.0f), its body to the wall %d, %g climbs, its claws %.1f from the ledge, at most %.1f degrees a frame",
			               up ? "there" : "not there",
			               since,
			               feet,
			               G->vr_fkt_high,
			               (int)G->vr_fkt_pitched,
			               alive ? E (g)->vr_fc_climbs : -1.0f,
			               G->vr_fkt_gap,
			               G->vr_fkt_jolt);
			Verdict (said,
			         up && G->vr_fkt_pitched != 0.0f && E (g)->vr_fc_climbs == 1.0f && G->vr_fkt_gap >= 0.0f &&
			             G->vr_fkt_gap < 9.0f && G->vr_fkt_jolt < 8.0f);
			done = true;
		}
	}
	else if (step == 2)
	{
		if (alive && G->vr_fkt_hit == 0.0f && E (g)->vr_fc_state == 3.0f && feet > 360.0f)
		{
			G->vr_fkt_hit = 1.0f;
			G->vr_fkt_t0 = G->time;
			qc::T_Damage (g, p, p, 60.0f);
		}
		const bool down = G->vr_fkt_hit != 0.0f && since > 1.0f && itself && feet < 320.0f &&
		                  ((int)E (g)->flags & (int)qk::FL_ONGROUND);
		if (down || !alive || since > kTime)
		{
			const char* const said = va ("foeclimb: hurt on the wall: struck %d, %s %.1f s after, its feet at %.0f, health %.0f, %g times knocked off",
			                             (int)G->vr_fkt_hit,
			                             down ? "down and itself" : "not itself",
			                             since,
			                             feet,
			                             alive ? E (g)->health : 0.0f,
			                             alive ? E (g)->vr_fc_knocked : -1.0f);
			Verdict (said, down && E (g)->vr_fc_knocked == 1.0f);
			done = true;
		}
	}
	else if (!alive || since > kOffTime)
	{
		const char* const said = va ("foeclimb: the setting off: the highest its feet came in %.0f s: %.0f, %g climbs",
		                             kOffTime,
		                             G->vr_fkt_high,
		                             alive ? E (g)->vr_fc_climbs : -1.0f);
		Verdict (said, alive && E (g)->vr_fc_climbs == 0.0f && E (g)->vr_fc_state == 0.0f && G->vr_fkt_high < kBalcony);
		done = true;
	}
	if (!done)
	{
		return;
	}
	if (!g.ed ()->free)
	{
		bi::remove (g);
	}
	G->vr_agt_grunt = G->world;
	if (step >= 3)
	{
		Cvar_SetValueQuick (&qvr::vr_foeai_climb, 1.0f);
		G->vr_agt_step = 4.0f;
		return;
	}
	if (step == 2)
	{
		Cvar_SetValueQuick (&qvr::vr_foeai_climb, 0.0f);
	}
	SpawnFiend (G);
	G->vr_agt_step = (float)(step + 1);
}

} // namespace qc

#endif
