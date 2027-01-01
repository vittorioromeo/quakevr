// vr_foeai_cover_test.cpp -- cover (vr_foeai_cover.cpp): vr_agrunt_test 321, ends on `agtest: test 321 over`.
//   foecover: a grunt by something low and by something tall, and an enforcer: each goes behind it, hidden from your eyes
//   while it is down, comes out to fire, goes back. You go round it: it leaves. Its gun empty: loaded behind it. Two and one
//   pillar: never both behind it. Nothing near, and an ogre with a gun: no cover.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_weapon_ids.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "gview/vr_foeai_cover_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr_armedkinds.h"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

enum class What : unsigned char
{
	fights, // hidden, out, a shot, hidden again
	flanked, // ... then you are on its side of it
	reloads, // behind it, its gun empty
	two, // of them
	none, // it never goes
};

struct Case
{
	const char* name;
	What what;
	float kind;
	float wid;
	float high; // what it may hide behind: so high (0: nothing there)
};

constexpr Case kCases[] = {
    {"a grunt, something low", What::fights, 0.0f, WID_SHOTGUN, 34.0f},
    {"a grunt, something tall", What::fights, 0.0f, WID_SHOTGUN, 100.0f},
    {"an enforcer, something tall", What::fights, 1.0f, WID_NAILGUN, 100.0f},
    {"a grunt, you go round it", What::flanked, 0.0f, WID_SHOTGUN, 100.0f},
    {"a grunt, its gun empty", What::reloads, 0.0f, WID_SUPER_SHOTGUN, 100.0f},
    {"two grunts, one pillar", What::two, 0.0f, WID_SHOTGUN, 100.0f},
    {"a grunt, nothing near", What::none, 0.0f, WID_SHOTGUN, 0.0f},
    {"an ogre with a shotgun", What::none, armed::ogre, WID_SHOTGUN, 100.0f},
};
constexpr int kCount = (int)Q_COUNTOF (kCases);
constexpr float kCaseTime = 20.0f; // s a case may take
constexpr float kNoneTime = 5.0f; // s it is watched for going where it shouldn't
constexpr float kPillarAt = 260.0f; // units ahead of you
constexpr float kFoeAt = 350.0f;

struct Setting
{
	const char* name;
	const char* set;
};

constexpr Setting kSettings[] = {
    {"vr_foeai", "2"}, // (never left to chance)
    {"vr_foeai_cover", "1"},
    {"vr_foeai_cover_reload", "1"},
    {"vr_foeai_crouch", "0"},
    {"vr_foeai_evade", "0"},
    {"vr_enemy_shove", "0"},
};
constexpr int kKept = (int)Q_COUNTOF (kSettings);

void KeepSettings ()
{
	QCPP_VM ();
	static_assert (kKept <= (int)Q_COUNTOF (G->vr_fct_keep));
	G->vr_fct_chance = qvr::vr_foeai_cover_chance.value;
	bi::tune_set (QS ("vr_foeai_cover_chance"), QS ("1"));
	for (int i = 0; i < kKept; i++)
	{
		G->vr_fct_keep[i] = Cvar_VariableValue (kSettings[i].name);
		Cvar_Set (kSettings[i].name, kSettings[i].set);
	}
}

void PutBackSettings ()
{
	QCPP_VM ();
	bi::tune_set (QS ("vr_foeai_cover_chance"), bi::sprintf (QS ("%g"), G->vr_fct_chance));
	for (int i = 0; i < kKept; i++)
	{
		Cvar_SetValue (kSettings[i].name, G->vr_fct_keep[i]);
	}
}

glm::vec3 Ahead ()
{
	QCPP_VM ();
	const float a = G->vr_fct_yaw * 0.0174532925f;
	return glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f);
}

glm::vec3 Across ()
{
	const glm::vec3 a = Ahead ();
	return glm::vec3 (-a.y, a.x, 0.0f);
}

void Say (Str what, bool ok)
{
	QCPP_VM ();
	qc::VR_AGT_Check (what, ok ? 1.0f : 0.0f);
	G->vr_fct_bad += ok ? 0.0f : 1.0f;
}

Ent Foe (const Case& c, float aside)
{
	QCPP_VM ();
	const Ent g = bi::spawn ();
	{
		const game::SelfScope scope (g);
		bi::setorigin (g, G->vr_fct_home + Ahead () * kFoeAt + Across () * aside);
		g.set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (-Ahead ()), 0.0f));
		g.set (&qfields::weapon, c.wid);
		qc::VR_AM_Spawn (c.kind);
	}
	qc::VR_AGT_Hunt (g);
	return g;
}

void Begin (const Case& c)
{
	QCPP_VM ();
	const Ent p = G->vr_agt_player;
	qc::VR_AGT_ClearWeapons ();
	qc::VR_AGPT_EmptyHand (p);
	G->vr_fct_panel = G->vr_fct_mate = G->world;
	if (c.high > 0.0f)
	{
		const Ent panel = bi::spawn ();
		const float floor = G->vr_fct_home.z + p->mins.z;
		panel.set (&qfields::solid, qk::SOLID_BBOX);
		bi::setsize (panel, glm::vec3 (-22.0f, -22.0f, 0.0f), glm::vec3 (22.0f, 22.0f, c.high));
		bi::setorigin (panel, glm::vec3 (G->vr_fct_home.x, G->vr_fct_home.y, floor) + Ahead () * kPillarAt);
		G->vr_fct_panel = panel;
	}
	G->vr_agt_grunt = Foe (c, 40.0f);
	if (c.what == What::two)
	{
		G->vr_fct_mate = Foe (c, -40.0f);
	}
	G->vr_fct_t0 = G->time;
	G->vr_fct_in = G->vr_fct_shots = G->vr_fct_back = G->vr_fct_seen = G->vr_fct_downs = 0.0f;
	G->vr_fct_both = G->vr_fct_round = G->vr_fct_dry = 0.0f;
}

bool IsHiding (Ent g)
{
	return g->vr_fa_act == (float)foeai::inCover;
}

// Down in its cover: counted, and how often your eyes' line to its chest is free.
void Watch (Ent g)
{
	QCPP_VM ();
	const Ent p = G->vr_agt_player;
	if (g->vr_fa_cv_phase != 0.0f || g->vr_fa_crouch_n < 0.95f)
	{
		return;
	}
	G->vr_fct_downs += 1.0f;
	bi::traceline (p->origin + qc::VR_SightOfs (p),
	               g->origin + qc::VR_FA_Held (g, 1.0f, 0.0f).z * glm::vec3 (0.0f, 0.0f, 1.0f),
	               0.0f,
	               p);
	G->vr_fct_seen += G->trace_fraction >= 1.0f || G->trace_ent == g ? 1.0f : 0.0f;
}
} // namespace

namespace qc
{

void VR_AGFoeCover_Frame ()
{
	QCPP_VM ();
	const Ent p = G->vr_agt_player;
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_fct_cs == 0.0f)
		{
			G->vr_fct_home = p->origin;
			G->vr_fct_yaw = 90.0f * qbi::rint (p->angles.y / 90.0f);
			G->vr_fct_bad = 0.0f;
			KeepSettings ();
		}
		if (G->vr_fct_cs >= (float)kCount)
		{
			Say (bi::sprintf (QS ("foecover: %.0f of %.0f cases failed"), G->vr_fct_bad, (float)kCount),
			     G->vr_fct_bad == 0.0f);
			PutBackSettings ();
			bi::setorigin (p, G->vr_fct_home);
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			G->vr_fct_cs = 0.0f;
			return;
		}
		Begin (kCases[(int)G->vr_fct_cs]);
		G->vr_agt_step = 1.0f;
		return;
	}
	const Case& c = kCases[(int)G->vr_fct_cs];
	const Ent g = G->vr_agt_grunt;
	const Ent mate = G->vr_fct_mate;
	const float after = G->time - G->vr_fct_t0;
	p.set (&qfields::health, 100.0f);
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	const bool alive = !g.ed ()->free && g->health > 0.0f;
	const bool hides = alive && IsHiding (g);
	bool over = !alive || after > (c.what == What::none ? kNoneTime : kCaseTime);
	bool ok = false;
	if (G->vr_fct_round == 0.0f)
	{
		bi::setorigin (p, glm::vec3 (G->vr_fct_home.x, G->vr_fct_home.y, p->origin.z));
	}
	if (hides)
	{
		if (G->vr_fct_in == 0.0f)
		{
			G->vr_fct_in = after;
			G->vr_fct_shots = g->vr_ag_total_shots;
		}
		if (G->vr_fct_round == 0.0f)
		{
			Watch (g);
		}
		if (g->vr_ag_total_shots > G->vr_fct_shots && g->vr_fa_cv_phase == 0.0f && g->vr_fa_crouch_n > 0.95f)
		{
			G->vr_fct_back = 1.0f; // (it fired from there, and is down again)
		}
	}
	const bool hidden = G->vr_fct_downs > 0.0f && G->vr_fct_seen < 0.1f * G->vr_fct_downs;
	switch (c.what)
	{
		case What::none:
			ok = alive && G->vr_fct_in == 0.0f && g->vr_fa_act == 0.0f;
			over = over || !ok;
			break;
		case What::fights:
			ok = G->vr_fct_back != 0.0f && hidden;
			over = over || G->vr_fct_back != 0.0f;
			break;
		case What::flanked:
			if (G->vr_fct_round == 0.0f && hides && g->vr_fa_crouch_n > 0.95f)
			{
				G->vr_fct_round = G->time;
				bi::setorigin (p, G->vr_fct_home + Ahead () * (kPillarAt + 60.0f) + Across () * 230.0f);
			}
			ok = G->vr_fct_round != 0.0f && !hides && G->time - G->vr_fct_round < 2.5f;
			over = over || (G->vr_fct_round != 0.0f && !hides);
			break;
		case What::reloads:
			// (empty from its first shot on)
			if (alive && g->vr_ag_prop && g->vr_ag_prop->weaponinst)
			{
				const bool dry = g->vr_ag_prop->weaponinst->wi_clip <= 0.0f;
				const bool loaded = G->vr_fct_dry != 0.0f && !dry;
				G->vr_fct_dry = dry ? 1.0f : 0.0f;
				ok = loaded && hides && g->vr_fa_crouch_n > 0.9f;
				over = over || loaded;
			}
			break;
		case What::two:
			G->vr_fct_both += hides && !mate.ed ()->free && IsHiding (mate) ? 1.0f : 0.0f;
			G->vr_fct_in = !mate.ed ()->free && IsHiding (mate) && G->vr_fct_in == 0.0f ? after : G->vr_fct_in;
			over = over || (G->vr_fct_in != 0.0f && after > G->vr_fct_in + 4.0f);
			ok = G->vr_fct_in != 0.0f && G->vr_fct_both == 0.0f;
			break;
	}
	if (!over)
	{
		return;
	}
	Say (bi::sprintf (QS ("foecover: %s: in cover after %.1f s%s, in your sight %.0f of %.0f frames down, over after %.1f s%s"),
	                  Str (PR_SetEngineString (c.name)),
	                  G->vr_fct_in,
	                  G->vr_fct_back != 0.0f ? QS (", fired from it") : QS (""),
	                  G->vr_fct_seen,
	                  G->vr_fct_downs,
	                  after,
	                  G->vr_fct_both != 0.0f ? QS (", BOTH in it") : QS ("")),
	     ok);
	if (!g.ed ()->free)
	{
		qc::VR_AGT_Remove (g);
	}
	if (mate && !mate.ed ()->free)
	{
		qc::VR_AGT_Remove (mate);
	}
	if (G->vr_fct_panel)
	{
		bi::remove (G->vr_fct_panel);
	}
	G->vr_agt_grunt = G->vr_fct_panel = G->vr_fct_mate = G->world;
	bi::setorigin (p, G->vr_fct_home);
	G->vr_fct_cs += 1.0f;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
