// vr_foeai_climb_down_test.cpp -- fiendleap's part of test 323 (vr_foeai_climb_test.cpp; after its climbs, or alone with
// scratch4 -N: N rounds of it), hand-written C++. Fiends on a ledge, you under it: each leaps down and has hurt you or
// stands on your floor within a few seconds, unhurt, upright, its own again. e1m2's balcony: you before it, right under it,
// running past it; up again and down again (it climbs, then leaps again); a ledge higher than it dares, the setting off: it
// stays. vrfoecliffs: off each of its ledges, over a railing, a lava pit (it stays), a ledge with a stair (either way).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai_climb.h"
#include "decls/vr_armedgrunt.h"
#include "decls/orig_mon_demon.h"
#include "decls/vr.h"
#include "gview/vr_foeai_climb_down_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "server.h"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

enum Wants : int
{
	comes, // each of them
	stays,
	either, // it gets to you, by a leap or not
	again, // comes; you up there again: it climbs; you down again: comes
};

struct Ledge
{
	const char* what;
	Wants wants;
	glm::vec3 you;
	glm::vec3 fiends[3]; // (0 0 0: none)
	float runs = 0.0f; // units to either side you run
	float height = 320.0f; // vr_foeai_climb_down_height
	float on = 1.0f;
};

constexpr glm::vec3 kUpThere (-260.0f, 20.0f, 489.0f); // (e1m2's balcony)

constexpr Ledge kBalcony[] = {
    {"before the balcony",
     comes,
     {-96.0f, 200.0f, 322.0f},
     {{-96.0f, 10.0f, 490.0f}, {-210.0f, 5.0f, 490.0f}, {30.0f, 5.0f, 490.0f}}},
    {"right under it", comes, {-100.0f, 0.0f, 322.0f}, {{-200.0f, 10.0f, 490.0f}, {20.0f, 5.0f, 490.0f}}},
    {"at its foot", comes, {-180.0f, 62.0f, 322.0f}, {{-180.0f, 0.0f, 490.0f}}},
    {"far off", comes, {-60.0f, 330.0f, 322.0f}, {{-300.0f, -30.0f, 490.0f}, {100.0f, 0.0f, 490.0f}}},
    {"running past", comes, {-96.0f, 210.0f, 322.0f}, {{-160.0f, 5.0f, 490.0f}, {-20.0f, 5.0f, 490.0f}}, 150.0f},
    {"down, up and down again", again, {-200.0f, 190.0f, 322.0f}, {{-230.0f, 5.0f, 490.0f}}},
    {"higher than it dares", stays, {-96.0f, 200.0f, 322.0f}, {{-96.0f, 10.0f, 490.0f}}, 0.0f, 100.0f},
    {"the setting off", stays, {-96.0f, 200.0f, 322.0f}, {{-96.0f, 10.0f, 490.0f}}, 0.0f, 320.0f, 0.0f},
};

constexpr Ledge kCliffs[] = {
    {"a rough cliff", comes, {88.0f, -250.0f, 26.0f}, {{128.0f, 70.0f, 218.0f}}},
    {"60 degrees", comes, {376.0f, -250.0f, 26.0f}, {{416.0f, 80.0f, 218.0f}}},
    {"75 degrees", comes, {664.0f, -250.0f, 26.0f}, {{704.0f, 80.0f, 218.0f}}},
    {"an overhang", comes, {952.0f, -100.0f, 26.0f}, {{992.0f, 70.0f, 218.0f}}},
    {"steps", comes, {1240.0f, -100.0f, 26.0f}, {{1280.0f, 100.0f, 218.0f}}},
    {"a rounded top", comes, {1528.0f, -250.0f, 26.0f}, {{1568.0f, 110.0f, 218.0f}}},
    {"a broken edge", comes, {1816.0f, -250.0f, 26.0f}, {{1856.0f, 100.0f, 218.0f}}},
    {"under a slab", comes, {2104.0f, 60.0f, 26.0f}, {{2144.0f, 60.0f, 218.0f}}},
    {"a railing", comes, {2392.0f, -200.0f, 26.0f}, {{2432.0f, 80.0f, 218.0f}}},
    {"a lava pit", stays, {2720.0f, -200.0f, 26.0f}, {{2720.0f, 80.0f, 218.0f}}},
    {"a stair", either, {3050.0f, -200.0f, 26.0f}, {{3050.0f, 80.0f, 122.0f}}},
};

constexpr float kTime = 7.0f; // s it may take
constexpr float kStays = 5.0f;
constexpr float kClimbs = 24.0f;

struct Cases
{
	const Ledge* all;
	int count;
};

Cases Here ()
{
	if (!q_strcasecmp (sv.name, "vrfoecliffs"))
	{
		return {kCliffs, (int)(sizeof (kCliffs) / sizeof (kCliffs[0]))};
	}
	return {kBalcony, (int)(sizeof (kBalcony) / sizeof (kBalcony[0]))};
}

void Tune (const Str& name, float value)
{
	bi::tune_set (name, bi::ftos (value));
}

float Feet (Ent e)
{
	return E (e)->origin.z + E (e)->mins.z;
}

void Clean (Ent p)
{
	for (Ent e = bi::nextent (p); e; e = bi::nextent (e))
	{
		if (((int)E (e)->flags & (int)qk::FL_MONSTER) && !e.ed ()->free)
		{
			bi::remove (e);
		}
	}
}

Ent SpawnFiend (QG_VIEW* const G, glm::vec3 at)
{
	const Ent was = G->self;
	const Ent g = bi::spawn ();
	G->self = g;
	g.set (&qfields::classname, QS ("monster_demon1"));
	bi::setorigin (g, at);
	E (g)->angles = glm::vec3 (0.0f, 90.0f * qbi::floor (qbi::random () * 4.0f), 0.0f);
	qc::monster_demon1 (g);
	G->self = was;
	qc::VR_AGT_Hunt (g);
	return g;
}

void Settle (QG_VIEW* const G, const Ledge& l)
{
	Tune (QS ("vr_foeai_climb_down_height"), l.height);
	Tune (QS ("vr_foeai_climb_down"), l.on);
	G->vr_fkd_t0 = G->time;
	G->vr_fkd_first = 0.0f;
	G->vr_fkd_hits = 0.0f;
	G->vr_fkd_stage = 0.0f;
	G->vr_fkd_hurt = 0.0f;
}

void Over (QG_VIEW* const G, const Ledge& l, bool good, int there, int all, Ent p)
{
	const float took = G->time - G->vr_fkd_t0;
	G->vr_fkd_good += good ? 1.0f : 0.0f;
	G->vr_fkd_all += 1.0f;
	Con_Printf ("agtest: fiendleap: %s: %d of %d there after %.1f s, the first off %.1f s, %.0f blows, stage %.0f%s\n",
	            l.what,
	            there,
	            all,
	            took,
	            G->vr_fkd_first,
	            G->vr_fkd_hits,
	            G->vr_fkd_stage,
	            good ? "" : " -- NOT GOOD");
	for (Ent e = bi::find (G->world, fld::classname, QS ("monster_demon1")); e && !good;
	     e = bi::find (e, fld::classname, QS ("monster_demon1")))
	{
		Con_Printf ("agtest: fiendleap:   at %.0f %.0f %.0f, state %.0f, health %.0f, leaps %.0f, climbs %.0f, way %.0f, its goal you %d its marker %d, a way on foot %.0f, you at %.0f %.0f %.0f; frame %.0f, thinks in %.2f s, attack %.0f, flags %d, looks %.2f s off\n",
		            E (e)->origin.x,
		            E (e)->origin.y,
		            E (e)->origin.z,
		            E (e)->vr_fc_state,
		            E (e)->health,
		            E (e)->vr_fd_leaps,
		            E (e)->vr_fc_climbs,
		            E (e)->vr_fd_dir,
		            (int)(E (e)->goalentity == p),
		            (int)(E (e)->goalentity == E (e)->stl_marker),
		            bi::navreach (e, p),
		            E (p)->origin.x,
		            E (p)->origin.y,
		            E (p)->origin.z,
		            E (e)->frame,
		            E (e)->nextthink - G->time,
		            E (e)->attack_state,
		            (int)E (e)->flags,
		            E (e)->vr_fd_next - G->time);
	}
	G->vr_fkd_new = 1.0f;
	G->vr_fkd_case += 1.0f;
}
} // namespace

namespace qc
{

bool VR_FC_DownTestFrame (bool begins)
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Cases cases = Here ();
	if (begins)
	{
		G->vr_fkd_case = 0.0f;
		G->vr_fkd_new = 1.0f;
		G->vr_fkd_good = 0.0f;
		G->vr_fkd_all = 0.0f;
		G->vr_fkd_round = 0.0f;
		G->vr_fkd_height = qvr::vr_foeai_climb_down_height.value;
		G->vr_fkd_down = qvr::vr_foeai_climb_down.value;
		return true;
	}
	if ((int)G->vr_fkd_case >= cases.count)
	{
		G->vr_fkd_case = 0.0f;
		G->vr_fkd_round += 1.0f;
		const float rounds = qbi::max_ (1.0f, -::scratch4.value);
		if (G->vr_fkd_round >= rounds)
		{
			Clean (p);
			Tune (QS ("vr_foeai_climb_down_height"), G->vr_fkd_height);
			Tune (QS ("vr_foeai_climb_down"), G->vr_fkd_down);
			// (one in twenty may miss: a fight of three, or you on the run)
			VR_AGT_Check (Str (PR_SetEngineString (va ("fiendleap: down at you, or staying, as it should: %g of %g",
			                                           G->vr_fkd_good,
			                                           G->vr_fkd_all))),
			              G->vr_fkd_good >= G->vr_fkd_all * 0.95f ? 1.0f : 0.0f);
			return false;
		}
	}
	const Ledge& l = cases.all[(int)G->vr_fkd_case];
	if (G->vr_fkd_new != 0.0f)
	{
		G->vr_fkd_new = 0.0f;
		Clean (p);
		bi::setorigin (p, l.you);
		Settle (G, l);
		for (const glm::vec3 at : l.fiends)
		{
			if (at != glm::vec3 (0.0f))
			{
				SpawnFiend (G, at);
			}
		}
		return true;
	}
	const float since = G->time - G->vr_fkd_t0;
	// where you are: it isn't moved by blows
	const bool above = G->vr_fkd_stage == 1.0f;
	glm::vec3 you = above ? kUpThere : l.you;
	if (l.runs > 0.0f)
	{
		const float turn = since * 260.0f / l.runs;
		you.x += l.runs * qbi::sin (turn);
		E (p)->velocity = glm::vec3 (260.0f * qbi::cos (turn), 0.0f, 0.0f);
		bi::setorigin (p, glm::vec3 (you.x, you.y, E (p)->origin.z));
	}
	else if (qbi::vlen (E (p)->origin - you) > 8.0f)
	{
		bi::setorigin (p, you);
	}
	int all = 0, there = 0, leapt = 0, up = 0;
	bool whole = true;
	for (Ent e = bi::find (G->world, fld::classname, QS ("monster_demon1")); e;
	     e = bi::find (e, fld::classname, QS ("monster_demon1")))
	{
		all++;
		const bool its = E (e)->vr_fc_state == 0.0f && ((int)E (e)->flags & (int)qk::FL_ONGROUND);
		const bool near = qbi::fabs (Feet (e) - Feet (p)) < 40.0f;
		there += its && near ? 1 : 0;
		leapt += E (e)->vr_fd_leaps > 0.0f ? 1 : 0;
		up += its && near && E (e)->vr_fc_climbs > 0.0f ? 1 : 0;
		// (its leap costs it nothing; a crate knocked against it before may have)
		if (E (e)->vr_fc_state < 8.0f)
		{
			e.set (&qfields::dmg_save, E (e)->health);
		}
		G->vr_fkd_hurt += E (e)->health < E (e)->dmg_save ? 1.0f : 0.0f;
		whole = whole && G->vr_fkd_hurt == 0.0f && (!its || qbi::fabs (E (e)->angles.x) < 1.0f);
		if (G->vr_fkd_first == 0.0f && E (e)->vr_fc_state >= 8.0f)
		{
			G->vr_fkd_first = since;
		}
		const Ent r = E (e)->vr_fc_rig;
		if (r && E (e)->vr_fc_state == 9.0f && E (r)->vr_fd_blow == 1.0f)
		{
			E (r)->vr_fd_blow = 2.0f;
			G->vr_fkd_hits += 1.0f;
		}
	}
	if (l.wants == stays)
	{
		if (since > kStays)
		{
			Over (G, l, leapt == 0, there, all, p);
		}
		return true;
	}
	if (above)
	{
		if (up == all || since > kClimbs)
		{
			if (up < all)
			{
				Over (G, l, false, there, all, p);
				return true;
			}
			G->vr_fkd_stage = 2.0f;
			G->vr_fkd_t0 = G->time;
			bi::setorigin (p, l.you);
		}
		return true;
	}
	const bool good = there == all && whole && (l.wants == either || leapt == all);
	if (!good && since < kTime)
	{
		return true;
	}
	if (good && l.wants == again && G->vr_fkd_stage == 0.0f)
	{
		G->vr_fkd_stage = 1.0f;
		G->vr_fkd_t0 = G->time;
		bi::setorigin (p, kUpThere);
		return true;
	}
	Over (G, l, good, there, all, p);
	return true;
}

} // namespace qc

#endif
