// vr_foeai_breach_test.cpp -- the walls a shambler breaks to get to you (vr_foeai_breach.cpp; docs/vr-port/FOE_TACTICS.md),
// vr_agrunt_test 324, on vrdestruct. Ends on `agtest: test 324 over`.
//   324 foebreach: you in the yard's closed lights room, its door too small for a shambler outside: it breaks the wall,
//       in so many blows, comes through and reaches you; with the tactic off, the destruction off, the walls thicker
//       than it can break, or its holes all made, it stays outside and the wall stays whole.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/orig_mon_shambler.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_foeai.h"
#include "decls/base.h"
#include "decls/vr_stealth.h"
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

// The places it has to begin from: you at the walls and in the corners of a room, it at three places outside.
struct Sweep
{
	const char* map;
	glm::vec3 room; // where you start from to the walls
	glm::vec3 lo, hi; // ... no further than this (not out by the door)
	glm::vec3 from[3];
};
constexpr Sweep sweeps[] = {
    {"vrdestruct",
     {-200.0f, 184.0f, 27.0f},
     {-284.0f, 100.0f, 0.0f},
     {-112.0f, 260.0f, 99.0f},
     {{-200.0f, -40.0f, 27.0f}, {-180.0f, 320.0f, 27.0f}, {20.0f, 200.0f, 27.0f}}},
    {"e3m4",
     {784.0f, -692.0f, -231.0f},
     {640.0f, -836.0f, -300.0f},
     {928.0f, -548.0f, 0.0f},
     {{784.0f, -904.0f, -231.0f}, {720.0f, -904.0f, -231.0f}, {848.0f, -904.0f, -231.0f}}},
    // (the author's own place: a tunnel too low for it, its floor above it)
    {"e1m3",
     {-966.0f, -912.0f, -7.0f},
     {-1130.0f, -960.0f, 0.0f},
     {-890.0f, -908.0f, 0.0f},
     {{-1074.6f, -802.2f, -53.0f}, {-1060.0f, -735.0f, -71.0f}, {-1130.0f, -740.0f, -71.0f}}},
};
constexpr int kPlaces = 24, kFroms = 3;
constexpr float kBlow = 0.9f; // seconds from its smash's first frame to the blow
constexpr float kSoon = 5.0f; // ... and it has to have struck by then

Ent Shambler (QG_VIEW* G, glm::vec3 at, float yaw, bool hunts = true)
{
	const Ent was = G->self, g = bi::spawn ();
	G->self = g;
	bi::setorigin (g, at);
	g.set (&qfields::angles, glm::vec3 (0.0f, yaw, 0.0f));
	g.set (&qfields::classname, QS ("monster_shambler"));
	qc::monster_shambler (g);
	G->self = was;
	G->vr_agt_grunt = g;
	if (hunts)
	{
		qc::VR_AGT_Hunt (g);
	}
	G->vr_fbt_t0 = G->time;
	return g;
}

void SweepFrame (QG_VIEW* G, const Sweep& s)
{
	const int n = (int)G->vr_fbt_sweep, from = n / kPlaces;
	const Ent p = G->vr_agt_player;
	if (G->vr_agt_step == 0.0f)
	{
		if (n == 0)
		{
			G->vr_fbt_hits[0] = G->vr_fbt_hits[1] = G->vr_fbt_hits[2] = 0.0f;
		}
		if (n % kPlaces == 0)
		{
			G->vr_fbt_slowest = 0.0f;
		}
		// round the room's sides, its corners among them
		const float at = (float)(n % kPlaces) * 4.0f / (float)kPlaces, on = at - qbi::floor (at);
		const int side = (int)at;
		const float x = side == 0 ? on : side == 1 ? 1.0f : side == 2 ? 1.0f - on : 0.0f;
		const float y = side == 0 ? 0.0f : side == 1 ? on : side == 2 ? 1.0f : 1.0f - on;
		const glm::vec3 far (s.lo.x + (s.hi.x - s.lo.x) * x, s.lo.y + (s.hi.y - s.lo.y) * y, s.room.z);
		bi::tracebox (s.room, p->mins, p->maxs, far, 1.0f, p);
		bi::setorigin (p, G->trace_endpos);
		Shambler (G, s.from[from], 90.0f);
		G->vr_agt_step = 1.0f;
		return;
	}
	const Ent g = G->vr_agt_grunt;
	const float now = G->time - G->vr_fbt_t0 + kBlow;
	const bool strikes = g->vr_fb_state == 4.0f;
	if (!strikes && now < kSoon + 1.0f)
	{
		return;
	}
	// (or it has you in sight, by the door, and fights you as ever)
	const bool soon = (strikes && now <= kSoon) || (!strikes && qc::visible (g, p) != 0.0f);
	G->vr_fbt_hits[from] += soon ? 1.0f : 0.0f;
	G->vr_fbt_slowest = qbi::max_ (G->vr_fbt_slowest, now);
	if (!soon)
	{
		Con_Printf ("foebreach: you at %.0f %.0f, it from %.0f %.0f, now at %.0f %.0f, state %.0f: not by %.1f s\n",
		            p->origin.x,
		            p->origin.y,
		            s.from[from].x,
		            s.from[from].y,
		            g->origin.x,
		            g->origin.y,
		            g->vr_fb_state,
		            now);
	}
	qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	G->vr_agt_step = 0.0f;
	G->vr_fbt_sweep += 1.0f;
	if ((n + 1) % kPlaces == 0)
	{
		Verdict (G,
		         va ("foebreach: from place %d it strikes a wall within %.0f s in %.0f of %d places you stand in (the slowest %.1f s)",
		             from + 1,
		             kSoon,
		             G->vr_fbt_hits[from],
		             kPlaces,
		             G->vr_fbt_slowest),
		         G->vr_fbt_hits[from] >= (float)(kPlaces - 2));
	}
}

// vrfoewalls (Misc/quakevr/climb/make_vrfoewalls_map.py): which walls it breaks, and when it goes round.
enum Want
{
	kStays,
	kBreaks,
	kWalks,
	kHears // knows nothing of you, until you make a noise
};
struct Room
{
	const char* name;
	glm::vec3 you, it;
	Want want;
	float seconds;
};
constexpr Room rooms[] = {
    {"it knows nothing of you, then hears a shot", {2512.0f, 560.0f, 27.0f}, {2512.0f, 150.0f, 27.0f}, kHears, 14.0f},
    {"a wall of 16", {112.0f, 560.0f, 27.0f}, {112.0f, 150.0f, 27.0f}, kBreaks, 12.0f},
    {"a wall of 48", {512.0f, 590.0f, 27.0f}, {512.0f, 150.0f, 27.0f}, kBreaks, 13.0f},
    {"a wall of 96", {912.0f, 640.0f, 27.0f}, {912.0f, 150.0f, 27.0f}, kBreaks, 16.0f},
    {"a wall of 160", {1312.0f, 700.0f, 27.0f}, {1312.0f, 150.0f, 27.0f}, kBreaks, 20.0f},
    {"a wall of 224, too thick", {1712.0f, 770.0f, 27.0f}, {1712.0f, 150.0f, 27.0f}, kStays, 7.0f},
    {"a core nothing breaks", {2112.0f, 610.0f, 27.0f}, {2112.0f, 150.0f, 27.0f}, kStays, 7.0f},
    {"a short way round", {60.0f, -230.0f, 27.0f}, {60.0f, 200.0f, 27.0f}, kWalks, 12.0f},
    {"a long way round", {752.0f, -200.0f, 27.0f}, {752.0f, 200.0f, 27.0f}, kBreaks, 13.0f},
};
constexpr int kRooms = sizeof rooms / sizeof rooms[0];

// True once all are done.
bool RoomsFrame (QG_VIEW* G)
{
	const int n = (int)G->vr_fbt_cs;
	if (n >= kRooms)
	{
		return true;
	}
	const Room& r = rooms[n];
	const Ent p = G->vr_agt_player;
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_fb_level = 0.0f;
		if (n == 0)
		{
			Cvar_SetValueQuick (&qvr::vr_ai_enhanced, 1.0f); // (its ears)
		}
		G->vr_fbt_blow_at = G->vr_fbt_traces = 0.0f;
		bi::setorigin (p, r.you);
		Shambler (G, r.it, r.want == kHears ? 270.0f : r.you.y > r.it.y ? 90.0f : 270.0f, r.want != kHears);
		G->vr_agt_step = 1.0f;
		return false;
	}
	const Ent g = G->vr_agt_grunt;
	const float now = G->time - G->vr_fbt_t0;
	constexpr float quiet = 3.0f;
	const bool early = r.want == kHears && G->vr_agt_step == 1.0f && g->vr_fb_state != 0.0f;
	if (r.want == kHears && now > quiet && G->vr_agt_step == 1.0f && !early)
	{
		p.set (&qfields::flags, (float)((int)p->flags & ~(int)qk::FL_NOTARGET)); // (the tests' own)
		qc::VR_Stealth_Noise (p->origin, 1650.0f, p, qk::STL_N_GUN); // (a shotgun's: vr_stealth_noise_guns)
		G->vr_agt_step = 2.0f;
	}
	G->vr_fbt_traces = qbi::max_ (G->vr_fbt_traces, g->vr_fb_traces);
	if (g->vr_fb_blow > 0.0f && G->vr_fbt_blow_at == 0.0f)
	{
		G->vr_fbt_blow_at = now;
	}
	const bool open = g->vr_fb_holes > 0.0f, here = qbi::vlen (p->origin - g->origin) < 110.0f;
	if (qvr::vr_agrunt_debug.value >= 2.0f && qbi::floor (now) != qbi::floor (now - G->frametime))
	{
		Con_Printf ("foebreach: %.0f s: you at %.0f %.0f %.0f, it at %.0f %.0f %.0f, state %.0f\n",
		            now,
		            p->origin.x,
		            p->origin.y,
		            p->origin.z,
		            g->origin.x,
		            g->origin.y,
		            g->origin.z,
		            g->vr_fb_state);
	}
	const bool over = early || now > r.seconds || open || (r.want == kWalks && here);
	if (!over)
	{
		return false;
	}
	const auto& st = qvr::blastcarve::stats ();
	const bool struck = g->vr_fb_blow > 0.0f; // (not by its holes: the last wall's may still be cut)
	const bool ok = !early && (r.want == kStays ? !struck : r.want == kWalks ? here && !struck : open);
	Verdict (G,
	         va ("foebreach: %s: %s after %.1f s, its first blow at %.1f s, %.0f blows, %.0f traces a step at most, the worst step of a hole %.2f ms",
	             r.name,
	             early  ? "it knew"
	             : open ? "open"
	             : here ? "at you"
	                    : "outside",
	             now,
	             G->vr_fbt_blow_at,
	             g->vr_fb_blow,
	             G->vr_fbt_traces,
	             st.worstMs),
	         ok);
	qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	G->vr_agt_step = 0.0f;
	G->vr_fbt_cs += 1.0f;
	return false;
}

void Keep (QG_VIEW* G)
{
	G->vr_fbt_bad = 0.0f;
	G->vr_fbt_keep[0] = qvr::vr_foeai.value;
	G->vr_fbt_keep[1] = qvr::vr_foeai_breach.value;
	G->vr_fbt_keep[2] = qvr::vr_geomod.value;
	G->vr_fbt_keep[3] = qvr::vr_foeai_breach_thick.value;
	G->vr_fbt_keep[4] = qvr::vr_foeai_breach_level.value;
	G->vr_fbt_ears = qvr::vr_ai_enhanced.value;
}

void Over (QG_VIEW* G)
{
	Settings (G->vr_fbt_keep[0], G->vr_fbt_keep[1], G->vr_fbt_keep[2], G->vr_fbt_keep[3], G->vr_fbt_keep[4]);
	Cvar_SetValueQuick (&qvr::vr_ai_enhanced, G->vr_fbt_ears);
	G->vr_fbt_cs = G->vr_fbt_sweep = 0.0f;
	Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
}
} // namespace

namespace qc
{

void VR_FABT_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const bool yard = QCPP_SEQ (G->mapname, QS ("vrdestruct"));
	const bool tunnel = QCPP_SEQ (G->mapname, QS ("e1m3"));
	const bool walls = QCPP_SEQ (G->mapname, QS ("vrfoewalls"));
	if (!yard && !tunnel && !walls && !QCPP_SEQ (G->mapname, QS ("e3m4")))
	{
		// (started on another map, as the full run does: on its own)
		Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
		bi::localcmd (QS ("map vrdestruct;wait120;vr_agrunt_test 324\n"));
		return;
	}
	const Ent p = G->vr_agt_player;
	E (p)->health = 100.0f;
	E (p)->velocity = glm::vec3 (0.0f);
	if (G->vr_fbt_cs == 0.0f && G->vr_fbt_sweep == 0.0f && G->vr_agt_step == 0.0f)
	{
		Keep (G);
		Settings (1.0f, 1.0f, 1.0f, qvr::vr_foeai_breach_thick.value, 6.0f);
	}
	if (walls)
	{
		if (RoomsFrame (G))
		{
			Over (G);
		}
		return;
	}
	if (G->vr_fbt_cs == 0.0f && G->vr_fbt_sweep < (float)(kPlaces * kFroms))
	{
		SweepFrame (G, sweeps[yard ? 0 : tunnel ? 2 : 1]);
		return;
	}
	if (!yard)
	{
		Over (G);
		return;
	}
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_fbt_cs == 0.0f)
		{
			G->vr_fbt_bad = 0.0f;
		}
		if (G->vr_fbt_cs >= (float)kCases)
		{
			Verdict (G, va ("foebreach: %d of %d cases failed", (int)G->vr_fbt_bad, kCases), G->vr_fbt_bad == 0.0f);
			Over (G);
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
		G->vr_fbt_traces = qbi::max_ (G->vr_fbt_traces, E (g)->vr_fb_traces);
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
