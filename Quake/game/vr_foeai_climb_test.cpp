// vr_foeai_climb_test.cpp -- foeclimb's test (vr_agrunt_test 323; map e1m2), hand-written C++. You on the round tower's
// balcony in the last room, a fiend on the floor under it:
//   it climbs up to you (and never leaves the level, is never left in the air);
//   hurt on the wall it comes off it, alive, its own again (gravity, angles);
//   with vr_foeai_climb 0 it stays down.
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
#include "console.h"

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

void Verdict (const char* const said, bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (said)), ok ? 1.0f : 0.0f);
}

void SpawnFiend (QG_VIEW* const G)
{
	const Ent was = G->self;
	const Ent g = bi::spawn ();
	G->self = g;
	g.set (&qfields::classname, QS ("monster_demon1"));
	bi::setorigin (g, kFiend);
	E (g)->angles = glm::vec3 (0.0f, 270.0f, 0.0f);
	qc::monster_demon1 (g);
	G->self = was;
	G->vr_agt_grunt = g;
	qc::VR_AGT_Hunt (g);
	G->vr_fkt_t0 = G->time;
	G->vr_fkt_high = -9999.0f;
	G->vr_fkt_hit = 0.0f;
	G->vr_fkt_pitched = 0.0f;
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
	if (step == 0)
	{
		G->vr_fkt_foeai = qvr::vr_foeai.value;
		G->vr_fkt_climb = qvr::vr_foeai_climb.value;
		Cvar_SetValueQuick (&qvr::vr_foeai, 1.0f);
		Cvar_SetValueQuick (&qvr::vr_foeai_climb, 1.0f);
		for (Ent e = bi::nextent (p); e; e = bi::nextent (e))
		{
			if (((int)E (e)->flags & (int)qk::FL_MONSTER) && E (e)->health > 0.0f)
			{
				bi::remove (e); // (the map's own: they would hurt it)
			}
		}
		bi::setorigin (p, kYou);
		SpawnFiend (G);
		G->vr_agt_step = 1.0f;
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
	if (alive && E (g)->vr_fc_state == 3.0f && E (g)->angles.x > 60.0f)
	{
		G->vr_fkt_pitched = 1.0f;
	}
	const bool itself = alive && E (g)->vr_fc_state == 0.0f && E (g)->vr_knockdown == 0.0f &&
	                    qbi::fabs (E (g)->angles.x) < 1.0f && (E (g)->gravity == 0.0f || E (g)->gravity > 0.01f) &&
	                    !E (g)->vr_fc_rig;
	bool done = false;
	if (step == 1)
	{
		const bool up = itself && feet > kBalcony && ((int)E (g)->flags & (int)qk::FL_ONGROUND);
		if (up || !alive || since > kTime)
		{
			const char* const said = va ("foeclimb: up to you: %s after %.1f s, its feet at %.0f (the highest %.0f), its body to the wall %d, %g climbs",
			                             up ? "there" : "not there",
			                             since,
			                             feet,
			                             G->vr_fkt_high,
			                             (int)G->vr_fkt_pitched,
			                             alive ? E (g)->vr_fc_climbs : -1.0f);
			Verdict (said, up && G->vr_fkt_pitched != 0.0f && E (g)->vr_fc_climbs == 1.0f);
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
		Cvar_SetValueQuick (&qvr::vr_foeai, G->vr_fkt_foeai);
		Cvar_SetValueQuick (&qvr::vr_foeai_climb, G->vr_fkt_climb);
		Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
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
