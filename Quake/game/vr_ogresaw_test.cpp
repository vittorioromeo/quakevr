// vr_ogresaw_test.cpp -- ogresaw's test (vr_agrunt_test 294), hand-written C++ (a player's words, 2026-12-24: "Armed ogre
// chainsaw and drill strikes seem only to glance the player, causing less damage than intended."). The damage of one whole
// attack on a player standing still: id's ogre's swing and smash (chainsaw(), orig_mon_ogre.cpp), and the armed ogre's
// thrust, swing, smash and drill thrust, over distances and angles; parried; stepped away from. A line a stroke, a line a
// kind. A test file: built only with the tests (QVR_TESTS). Ends on `agtest: test 294 over`.
#include "game_rt.h"
#include "game_bi.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_carry.h"
#include "decls/orig_mon_ogre.h"
#include "gview/vr_ogresaw_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"
#include "console.h"
#include <glm/geometric.hpp>


#ifdef QVR_TESTS

	#include <stdio.h>

namespace ogs // (named: the unity build puts other tests' helpers beside these)
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

enum Who : int
{
	StockSwing,
	StockSmash,
	Thrust, // (the armed ogre's: onesaw::Stroke + Thrust)
	Swing,
	Smash,
	Drill,
	Grunt, // (the other armed kinds' two-handed saw: measured, nothing checked)
	Enforcer,
	NumWho
};
constexpr const char* kWho[NumWho] =
    {"id's swing", "id's smash", "thrust", "swing", "smash", "drill", "grunt's saw", "enforcer's saw"};

enum Mode : int
{
	Still,
	Parried,
	Dodged, // you step away as its blow starts
	Left, // you step away a moment after it touched you
	NumModes
};
constexpr const char* kMode[NumModes] = {"", " parried", " dodged", " left"};

constexpr float kDists[] = {44.0f, 52.0f, 60.0f, 70.0f};
constexpr float kAngles[] = {0.0f, 22.0f, -22.0f, 0.0f}; // (the last: your boxes corner to corner)
constexpr int kNumDists = 4, kNumAngles = 4;
constexpr int kStill = NumWho * kNumDists * kNumAngles;
constexpr int kOther = (Drill + 1) * (NumModes - 1);
constexpr int kCases = kStill + kOther;
constexpr float kSaw = 14.0f, kDrill = 107.0f; // (the "weapon" codes)
constexpr float kAway = 110.0f; // units stepped back
constexpr float kLeftAfter = 0.12f; // s after its first cut

struct Sum
{
	int n;
	int clean; // strokes that hurt at all
	float total, least, most;
};

struct State
{
	int cs;
	float t0; // the stroke's start (the game's time)
	float dmg0, dmgWas;
	int hits;
	float first, last; // its first and last cuts, seconds into it
	bool moved;
	glm::vec3 home;
	Sum sums[NumWho][NumModes];
	char msgs[8][320];
	int msg;
	float keepKind, keepAgogre;
};
State st;

char* Msg ()
{
	return st.msgs[st.msg++ % 8];
}

void SetCvar (const char* name, float v)
{
	char* val = Msg (); // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof st.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

void Check (bool ok, const char* what)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}

struct Case
{
	int who, mode;
	float dist, angle;
	bool corner;
};

Case caseOf (int i)
{
	if (i < kStill)
		return {i / (kNumDists * kNumAngles),
		        Still,
		        kDists[(i / kNumAngles) % kNumDists],
		        kAngles[i % kNumAngles],
		        i % kNumAngles == 3};
	i -= kStill;
	return {i / (NumModes - 1), Parried + i % (NumModes - 1), 52.0f, 0.0f, false};
}

bool stock (int who)
{
	return who <= StockSmash;
}

// Its ogre, grunt or enforcer, knowing you, its own thinking held till the stroke.
Ent spawnFor (QG_VIEW* G, const Case& c)
{
	Ent g {};
	if (stock (c.who))
	{
		g = bi::spawn ();
		bi::setorigin (g, E (G->vr_agt_player)->origin + glm::vec3 (160.0f, 0.0f, 0.0f));
		g.set (&qfields::classname, Str::engine ("monster_ogre"));
		const game::SelfScope selfScope (g);
		qc::monster_ogre (g);
	}
	else
	{
		SetCvar ("vr_agrunt_test_kind", c.who == Grunt ? 0.0f : c.who == Enforcer ? 1.0f : 6.0f);
		g = qc::VR_AGT_Spawn (c.who == Drill ? kDrill : kSaw, 160.0f);
	}
	// Exercise both ogre engines on either side of the first acquisition.
	const bool checkStart = (c.who == Thrust || c.who == Drill) && st.sums[c.who][Still].n == 0;
	if (checkStart)
	{
		const Ent saw = g->vr_ag_prop;
		const bool drill = ((int)saw->weaponflags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0;
		const float fuel = saw->weaponinst->wi_clip;
		qc::VR_AGP_Saw (g, saw);
		Check (drill == (c.who == Drill) && fuel > 0.0f && saw->weaponinst->wi_clip == fuel &&
		           g->vr_ag_saw_snd == qk::VR_SAW_LOOP_NONE && g->vr_ag_saw_puff == 0.0f,
		       c.who == Drill ? "ogresaw: an unaware ogre keeps its drill off without burning fuel or puffing smoke"
		                      : "ogresaw: an unaware ogre keeps its saw off without burning fuel or puffing smoke");
	}
	qc::VR_AGT_Hunt (g);
	if (checkStart)
	{
		qc::VR_AGP_Saw (g, g->vr_ag_prop);
		Check (g->vr_ag_saw_snd == qk::VR_SAW_LOOP_IDLE && g->vr_ag_saw_puff > G->time,
		       c.who == Drill ? "ogresaw: acquiring a target starts the drill idle loop and exhaust"
		                      : "ogresaw: acquiring a target starts the chainsaw idle loop and exhaust");
	}
	g.set (&qfields::nextthink, G->time + 99.0f);
	return g;
}

void startStroke (QG_VIEW* G, const Case& c, const Ent g, const Ent p)
{
	E (p)->velocity = glm::vec3 (0.0f);
	bi::setorigin (p, st.home);
	// The player at c.dist from it, c.angle off its way (degrees)
	bi::makevectors (glm::vec3 (0.0f, E (p)->angles.y + (c.corner ? 45.0f : 0.0f), 0.0f));
	const glm::vec3 at = st.home + G->v_forward * c.dist;
	bi::setorigin (g, glm::vec3 (at.x, at.y, E (g)->origin.z));
	const float yaw = bi::vectoyaw (st.home - at);
	E (g)->angles = glm::vec3 (0.0f, yaw + c.angle, 0.0f);
	E (g)->ideal_yaw = yaw;
	E (g)->velocity = glm::vec3 (0.0f);
	g.set (&qfields::enemy, p);
	st.t0 = G->time;
	st.dmg0 = st.dmgWas = G->vr_agr_pl_dmg;
	st.hits = 0;
	st.first = st.last = -1.0f;
	st.moved = false;
	G->vr_parry_test_force = c.mode == Parried ? 2.0f : 0.0f;
	if (stock (c.who))
	{
		g.set (&qfields::think, c.who == StockSwing ? game::Fn (fnum::ogre_swing1) : game::Fn (fnum::ogre_smash1));
		g.set (&qfields::nextthink, G->time);
		return;
	}
	const game::SelfScope selfScope (g);
	qc::VR_AGP_Begin (armed::actSaw);
	g.set (&qfields::vr_ag_act_kind, c.who == Swing || c.who == Smash ? (float)(c.who - Thrust) : 0.0f);
}

bool strokeOver (QG_VIEW* G, const Case& c, const Ent g)
{
	if (G->time > st.t0 + 5.0f)
		return true;
	if (stock (c.who))
		return E (g)->think == game::Fn (fnum::ogre_run1);
	return E (g)->vr_ag_act == 0.0f || E (g)->vr_ag_act_at != st.t0; // (or its next one begun)
}

void note (const Case& c, float dmg)
{
	Sum& s = st.sums[c.who][c.mode];
	s.least = s.n ? qbi::min_ (s.least, dmg) : dmg;
	s.most = s.n ? qbi::max_ (s.most, dmg) : dmg;
	s.total += dmg;
	s.clean += dmg > 0.0f ? 1 : 0;
	s.n++;
	Con_Printf ("ogresaw: %s%s at %.0f, %+.0f deg%s: %.1f damage in %d cuts, %.2f..%.2f s, over at %.2f\n",
	            kWho[c.who],
	            kMode[c.mode],
	            c.dist,
	            c.angle,
	            c.corner ? " corner" : "",
	            dmg,
	            st.hits,
	            st.first,
	            st.last,
	            qcvm->time - st.t0);
}

float mean (int who, int mode = Still)
{
	const Sum& s = st.sums[who][mode];
	return s.n ? s.total / (float)s.n : 0.0f;
}

void verdict ()
{
	for (int w = 0; w < NumWho; w++)
	{
		for (int m = 0; m < NumModes; m++)
		{
			const Sum& s = st.sums[w][m];
			if (s.n)
				Con_Printf ("ogresaw: %s%s: mean %.1f, %.1f..%.1f, %d of %d strokes hurt\n",
				            kWho[w],
				            kMode[m],
				            mean (w, m),
				            s.least,
				            s.most,
				            s.clean,
				            s.n);
		}
	}
	const float id = (mean (StockSwing) + mean (StockSmash)) * 0.5f;
	for (int w = Thrust; w <= Drill; w++)
	{
		const Sum& s = st.sums[w][Still];
		char* const what = Msg ();
		snprintf (what,
		          sizeof st.msgs[0],
		          "ogresaw: the armed ogre's %s hurts as id's ogre's attack does: %.1f (%.1f..%.1f) against %.1f",
		          kWho[w],
		          mean (w),
		          s.least,
		          s.most,
		          id);
		Check (mean (w) > id * 0.8f && mean (w) < id * 1.25f && s.least > id * 0.6f, what);
		char* const less = Msg ();
		snprintf (less,
		          sizeof st.msgs[0],
		          "ogresaw: ... %s parried %.1f, dodged %.1f, left %.1f",
		          kWho[w],
		          mean (w, Parried),
		          mean (w, Dodged),
		          mean (w, Left));
		Check (mean (w, Parried) < id * 0.2f && mean (w, Dodged) == 0.0f && mean (w, Left) > 0.0f &&
		           mean (w, Left) < mean (w) * 0.75f,
		       less);
	}
}

// Its bar this frame, seen along its way to you: its hand and tip (forward, left, up), how far you are, met or not.
void barLine (const Ent g, const Ent p, float s)
{
	const Ent saw = E (g)->vr_ag_prop;
	const glm::vec3 from = E (g)->origin, hand = E (saw)->origin - from, tip = qc::weaponmuzzle (saw) - from;
	glm::vec3 fw = E (p)->origin - from;
	fw.z = 0.0f;
	const float away = glm::length (fw);
	fw = away > 1.0f ? fw / away : glm::vec3 (1.0f, 0.0f, 0.0f);
	const glm::vec3 left (-fw.y, fw.x, 0.0f);
	const float along = qc::VR_SegmentBox (from + hand + (tip - hand) * 0.3f,
	                                       from + tip,
	                                       E (p)->origin + E (p)->mins,
	                                       E (p)->origin + E (p)->maxs);
	Con_Printf ("ogresawbar: %.3f hand %.0f %.0f %.0f tip %.0f %.0f %.0f you %.1f met %.2f\n",
	            s,
	            glm::dot (hand, fw),
	            glm::dot (hand, left),
	            hand.z,
	            glm::dot (tip, fw),
	            glm::dot (tip, left),
	            tip.z,
	            away,
	            along);
}

void Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE)

	if (G->vr_agt_step == 0.0f)
	{
		if (st.cs == 0)
		{
			st.home = E (p)->origin;
			st.keepKind = bi::cvar (Str (PR_SetEngineString ("vr_agrunt_test_kind")));
			st.keepAgogre = bi::cvar (Str (PR_SetEngineString ("vr_agogre")));
			SetCvar ("vr_agogre", 0.0f); // (id's ogre stays id's)
			for (auto& a : st.sums)
				for (Sum& s : a)
					s = Sum {};
		}
		if (st.cs >= kCases)
		{
			verdict ();
			SetCvar ("vr_agrunt_test_kind", st.keepKind);
			SetCvar ("vr_agogre", st.keepAgogre);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~128);
			bi::setorigin (p, st.home);
			st.cs = 0;
			return;
		}
		G->vr_agt_grunt = spawnFor (G, caseOf (st.cs));
		// (its arms posed and sent first; a tick's phase of its own for each)
		G->vr_agt_until = G->time + 0.4f + 0.0139f * (float)(st.cs % 7);
		G->vr_agt_step = 1.0f;
		return;
	}
	const Case c = caseOf (st.cs);
	if (G->vr_agt_step == 1.0f)
	{
		if (G->time < G->vr_agt_until)
			return;
		startStroke (G, c, g, p);
		G->vr_agt_step = 2.0f;
		return;
	}
	const float s = G->time - st.t0;
	if (G->vr_agr_pl_dmg > st.dmgWas)
	{
		st.dmgWas = G->vr_agr_pl_dmg;
		st.hits++;
		st.first = st.first < 0.0f ? s : st.first;
		st.last = s;
	}
	if (!st.moved &&
	    ((c.mode == Dodged && s >= 0.3f) || (c.mode == Left && st.first >= 0.0f && s >= st.first + kLeftAfter)))
	{
		bi::makevectors (glm::vec3 (0.0f, E (p)->angles.y, 0.0f));
		bi::setorigin (p, st.home - G->v_forward * kAway);
		st.moved = true;
	}
	if (!stock (c.who) && qvr::vr_debug_chainsaw.value >= 3.0f)
		barLine (g, p, s); // (a test aid: where its bar is, each frame)
	if (!strokeOver (G, c, g))
		return;
	note (c, G->vr_agr_pl_dmg - st.dmg0);
	G->vr_parry_test_force = 0.0f;
	qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	qc::VR_AGT_ClearWeapons ();
	E (p)->velocity = glm::vec3 (0.0f);
	bi::setorigin (p, st.home);
	st.cs++;
	G->vr_agt_step = 0.0f;
}
} // namespace ogs

namespace qc
{
void VR_AGOS_Frame ()
{
	ogs::Frame ();
}
} // namespace qc

#endif
