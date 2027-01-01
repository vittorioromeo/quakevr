// vr_foeai_breach_test.cpp -- the walls a shambler breaks to get to you (vr_foeai_breach.cpp; docs/vr-port/FOE_TACTICS.md),
// vr_agrunt_test 324, on vrdestruct. Ends on `agtest: test 324 over`.
//   324 foebreach: you in the yard's closed lights room, its door too small for a shambler outside: it breaks the wall,
//       in so many blows, comes through and reaches you; with the tactic off, the destruction off, the walls thicker
//       than it can break, or its holes all made, it stays outside and the wall stays whole.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/orig_mon_shambler.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_foeai.h"
#include "gview/vr_foeai_breach_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr/vr_blastcarve.hpp"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

struct Case
{
	const char* name;
	bool breaks; // it is to come through
	float tactic, geomod, thick, level;
	float seconds; // the case may take
};
// (the wall it breaks stays broken: the cases it leaves whole first)
constexpr Case cases[] = {
    {"the tactic off", false, 0.0f, 1.0f, 64.0f, 6.0f, 8.0f},
    {"the destruction off", false, 1.0f, 0.0f, 64.0f, 6.0f, 7.0f},
    {"walls too thick for it", false, 1.0f, 1.0f, 8.0f, 6.0f, 9.0f},
    {"the level's holes all made", false, 1.0f, 1.0f, 64.0f, 0.0f, 7.0f},
    {"a wall it can break", true, 1.0f, 1.0f, 64.0f, 6.0f, 28.0f},
};
constexpr int kCases = sizeof cases / sizeof cases[0];
constexpr glm::vec3 kYou (-200.0f, 184.0f, 27.0f), kShambler (-200.0f, -40.0f, 27.0f); // in the lights room; before it

void Verdict (QG_VIEW* G, const char* say, bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (say)), ok ? 1.0f : 0.0f);
	G->vr_fbt_bad += ok ? 0.0f : 1.0f;
}

void Settings (float foeai, float tactic, float geomod, float thick, float level)
{
	Cvar_SetValueQuick (&qvr::vr_foeai, foeai);
	Cvar_SetValueQuick (&qvr::vr_foeai_breach, tactic);
	Cvar_SetValueQuick (&qvr::vr_geomod, geomod);
	bi::tune_set (QS ("vr_foeai_breach_thick"), bi::ftos (thick));
	bi::tune_set (QS ("vr_foeai_breach_level"), bi::ftos (level));
}
} // namespace

namespace qc
{

void VR_FABT_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	if (!QCPP_SEQ (G->mapname, QS ("vrdestruct")))
	{
		// (started on another map, as the full run does: on its own)
		Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
		bi::localcmd (QS ("map vrdestruct;wait120;vr_agrunt_test 324\n"));
		return;
	}
	const Ent p = G->vr_agt_player;
	E (p)->health = 100.0f;
	E (p)->velocity = glm::vec3 (0.0f);
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_fbt_cs == 0.0f)
		{
			G->vr_fbt_bad = 0.0f;
			G->vr_fbt_keep[0] = qvr::vr_foeai.value;
			G->vr_fbt_keep[1] = qvr::vr_foeai_breach.value;
			G->vr_fbt_keep[2] = qvr::vr_geomod.value;
			G->vr_fbt_keep[3] = qvr::vr_foeai_breach_thick.value;
			G->vr_fbt_keep[4] = qvr::vr_foeai_breach_level.value;
		}
		if (G->vr_fbt_cs >= (float)kCases)
		{
			Verdict (G, va ("foebreach: %d of %d cases failed", (int)G->vr_fbt_bad, kCases), G->vr_fbt_bad == 0.0f);
			Settings (G->vr_fbt_keep[0], G->vr_fbt_keep[1], G->vr_fbt_keep[2], G->vr_fbt_keep[3], G->vr_fbt_keep[4]);
			G->vr_fbt_cs = 0.0f;
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			return;
		}
		const Case& c = cases[(int)G->vr_fbt_cs];
		Settings (1.0f, c.tactic, c.geomod, c.thick, c.level);
		G->vr_fb_level = 0.0f;
		bi::setorigin (p, kYou);
		const Ent was = G->self, g = bi::spawn ();
		G->self = g;
		bi::setorigin (g, kShambler);
		E (g)->angles = glm::vec3 (0.0f, 90.0f, 0.0f);
		g.set (&qfields::classname, QS ("monster_shambler"));
		qc::monster_shambler (g);
		G->self = was;
		G->vr_agt_grunt = g;
		qc::VR_AGT_Hunt (g);
		G->vr_fbt_t0 = G->time;
		G->vr_fbt_carved = (float)qvr::blastcarve::stats ().carved;
		G->vr_fbt_blow_at = G->vr_fbt_open_at = G->vr_fbt_here_at = G->vr_fbt_traces = 0.0f;
		G->vr_fbt_blows = 0.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	const Case& c = cases[(int)G->vr_fbt_cs];
	const Ent g = G->vr_agt_grunt;
	const bool alive = !g.ed ()->free && E (g)->health > 0.0f;
	const float now = G->time - G->vr_fbt_t0;
	if (alive)
	{
		const float blows = E (g)->vr_fb_blow;
		if (blows > 0.0f && G->vr_fbt_blows == 0.0f)
		{
			G->vr_fbt_blow_at = now;
		}
		G->vr_fbt_blows = qbi::max_ (G->vr_fbt_blows, blows);
		G->vr_fbt_traces = E (g)->vr_fb_traces;
		const glm::vec3 to = E (p)->origin - E (g)->origin;
		if (G->vr_fbt_open_at == 0.0f && E (g)->vr_fb_holes > 0.0f)
		{
			G->vr_fbt_open_at = now;
		}
		if (G->vr_fbt_here_at == 0.0f && to.x * to.x + to.y * to.y < 100.0f * 100.0f)
		{
			G->vr_fbt_here_at = now;
		}
	}
	if (alive && G->vr_fbt_here_at == 0.0f && now < c.seconds)
	{
		return;
	}
	const auto& st = qvr::blastcarve::stats ();
	const int carved = st.carved - (int)G->vr_fbt_carved;
	const bool ok = alive &&
	                (c.breaks ? G->vr_fbt_here_at > 0.0f && G->vr_fbt_open_at > 0.0f && carved >= 3 && st.refused == 0
	                          : G->vr_fbt_here_at == 0.0f && carved == 0);
	Verdict (G,
	         va ("foebreach: %s: %.0f blows, %d holes cut, the first after %.1f s, open %.1f s, at you %.1f s",
	             c.name,
	             G->vr_fbt_blows,
	             carved,
	             G->vr_fbt_blow_at,
	             G->vr_fbt_open_at,
	             G->vr_fbt_here_at),
	         ok);
	Con_Printf ("foebreach: %.0f traces a step at most, the worst step of a hole %.2f ms\n", G->vr_fbt_traces, st.worstMs);
	if (!g.ed ()->free)
	{
		qc::VR_AGT_Remove (g);
	}
	G->vr_agt_grunt = G->world;
	G->vr_fbt_cs += 1.0f;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif // QVR_TESTS
