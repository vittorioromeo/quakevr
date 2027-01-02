// vr_foeai_cover_test.cpp -- cover (vr_foeai_cover.cpp): vr_agrunt_test 321, ends on `agtest: test 321 over`.
//   foecover: a grunt by something low and by something tall, and an enforcer: each goes behind it, hidden from your eyes
//   while it is down, comes out to fire, goes back. You go round it: it leaves. Its gun empty: loaded behind it. Two and one
//   pillar: never both behind it. A live grenade beside it: off, and not back to it; its crate broken, or pushed away: out. You
//   walking from side to side: seldom in and out. Nothing near, and an ogre with a gun: no cover. Hurt as it waits, loads or is
//   out of its cover, or on one knee in the open, every armed kind; you dead and back; its gun gone: it fights on. It has just
//   found you, cover to one side: there before its first shot. Cover behind it: backwards to it, its gun on you, firing. Round a
//   pillar, a doorway and a wall's corner: how little of it shows. Six and five pillars: never two behind one, about half in
//   cover, the others nearer. An elite: to its cover between its bursts; none near: no pause.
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
	grenade, // a live one beside it: off, and not back while it is live
	broken, // its crate, to pieces
	pushed, // ... or away from in front of it
	strafed, // you walk from side to side for a while: how often it goes in and out
	none, // it never goes
	hurt, // .when: it fires again soon after
	died, // you, and back again: the same
	dropped, // on one knee in the open, its gun gone: up
	first, // from where it finds you straight there
	backs, // ... backwards, its gun on you, firing on its way
	shows, // how little of it you see, down and as it leans out
	group, // six of them and five things to hide behind: some in different cover, some at you
	elite, // firing away: to its cover between its bursts
	rate, // ... with none near: never a pause
};

enum class Form : unsigned char
{
	pillar,
	door, // a wall with a doorway
	corner, // a wall that ends
};

enum class When : unsigned char
{
	waits, // down behind its cover
	loads,
	out, // ... of it, to fire
	open, // on one knee, nothing before it
};

struct Case
{
	const char* name;
	What what;
	float kind;
	float wid;
	float high; // what it may hide behind: so high (0: nothing there; -1: a large crate)
	bool evades = false; // vr_foeai_evade on
	When when = When::waits;
	Form form = Form::pillar;
};

constexpr Case kCases[] = {
    {"a grunt, something low", What::fights, 0.0f, WID_SHOTGUN, 34.0f},
    {"a grunt, something tall", What::fights, 0.0f, WID_SHOTGUN, 100.0f},
    {"an enforcer, something tall", What::fights, 1.0f, WID_NAILGUN, 100.0f},
    {"a grunt, you go round it", What::flanked, 0.0f, WID_SHOTGUN, 100.0f},
    {"a grunt, its gun empty", What::reloads, 0.0f, WID_SUPER_SHOTGUN, 100.0f},
    {"two grunts, one pillar", What::two, 0.0f, WID_SHOTGUN, 100.0f},
    {"a grunt, a grenade beside it", What::grenade, 0.0f, WID_SHOTGUN, 100.0f},
    {"a grunt that dodges, a grenade beside it", What::grenade, 0.0f, WID_SHOTGUN, 100.0f, true},
    {"a grunt, its crate broken", What::broken, 0.0f, WID_SHOTGUN, -1.0f},
    {"a grunt, its crate pushed away", What::pushed, 0.0f, WID_SHOTGUN, -1.0f},
    {"a grunt, you walking from side to side", What::strafed, 0.0f, WID_SHOTGUN, 100.0f},
    {"a grunt, nothing near", What::none, 0.0f, WID_SHOTGUN, 0.0f},
    {"an ogre with a shotgun", What::none, armed::ogre, WID_SHOTGUN, 100.0f},
    {"a grunt, hurt as it waits", What::hurt, 0.0f, WID_SHOTGUN, 100.0f},
    {"a grunt, hurt as it loads", What::hurt, 0.0f, WID_SUPER_SHOTGUN, 100.0f, false, When::loads},
    {"a grunt, hurt as it is out", What::hurt, 0.0f, WID_SHOTGUN, 100.0f, false, When::out},
    {"an enforcer, hurt as it loads", What::hurt, 1.0f, WID_SUPER_SHOTGUN, 34.0f, false, When::loads},
    {"a knight with a gun, hurt as it waits", What::hurt, 2.0f, WID_SHOTGUN, 100.0f},
    {"a death knight with a gun, hurt as it is out", What::hurt, 3.0f, WID_SHOTGUN, 100.0f, false, When::out},
    {"AD's death guard with a gun, hurt as it waits", What::hurt, qk::VR_AM_DGUARD, WID_SHOTGUN, 100.0f},
    {"AD's crossbow knight with a gun, hurt as it loads", What::hurt, qk::VR_AM_DCROSSBOW, WID_SUPER_SHOTGUN, 100.0f, false, When::loads},
    {"a grunt on one knee in the open, hurt", What::hurt, 0.0f, WID_SHOTGUN, 0.0f, false, When::open},
    {"a grunt, you dead and back", What::died, 0.0f, WID_SHOTGUN, 100.0f},
    {"a grunt on one knee in the open, its gun gone", What::dropped, 0.0f, WID_SHOTGUN, 0.0f, false, When::open},
    {"a grunt that has just found you, a pillar to one side", What::first, 0.0f, WID_SHOTGUN, 100.0f},
    {"a grunt that has just found you, something low to one side", What::first, 0.0f, WID_NAILGUN, 34.0f},
    {"a grunt, a pillar behind it", What::backs, 0.0f, WID_SHOTGUN, 100.0f},
    {"an enforcer, a pillar behind it", What::backs, 1.0f, WID_NAILGUN, 100.0f},
    {"a grunt round a pillar", What::shows, 0.0f, WID_SHOTGUN, 100.0f},
    {"a grunt in a doorway", What::shows, 0.0f, WID_SHOTGUN, 100.0f, false, When::waits, Form::door},
    {"a grunt round a wall's corner", What::shows, 0.0f, WID_SHOTGUN, 100.0f, false, When::waits, Form::corner},
    {"an enforcer round a wall's corner", What::shows, 1.0f, WID_NAILGUN, 100.0f, false, When::waits, Form::corner},
    {"six grunts, five pillars", What::group, 0.0f, WID_SHOTGUN, 100.0f},
    {"an elite grunt firing, a pillar near", What::elite, 0.0f, WID_SHOTGUN, 100.0f},
    {"an elite grunt, nothing near", What::rate, 0.0f, WID_SHOTGUN, 0.0f},
};
constexpr int kCount = (int)Q_COUNTOF (kCases);
constexpr float kCaseTime = 20.0f; // s a case may take
constexpr float kNoneTime = 5.0f; // s it is watched for going where it shouldn't
constexpr float kPillarAt = 260.0f; // units ahead of you
constexpr float kFoeAt = 350.0f;
constexpr float kFurther = 100.0f; // ... both, as you walk from side to side
constexpr float kStrafe = 200.0f; // units a second
constexpr float kAside = 160.0f; // units to either side
constexpr float kAbreast = 150.0f; // units from pillar to pillar there
constexpr float kStrafeTime = 15.0f; // s
constexpr float kFuse = 2.2f; // s
constexpr float kAgain = 4.0f; // s after it is hurt it has fired again
constexpr float kLoads = 1.0f; // ... and it had to load again
constexpr float kFirstAside = 190.0f; // units it stands to one side of the cover it should run to first
constexpr float kBacksAt = 250.0f; // it stands so far off, the cover behind it
constexpr float kBacksTo = 400.0f;
constexpr float kDead = 0.5f; // s you are
constexpr float kShownDown = 0.1f; // the share of it you may see, down behind an edge
constexpr float kShownOut = 0.6f; // ... leaning out round it
constexpr float kGroupTime = 16.0f; // s
constexpr float kPause = 1.6f; // s an elite may hold its fire in the open
constexpr int kMates = 6;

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
    {"vr_geomod", "0"}, // (no crater where the next one stands)
};
constexpr int kKept = (int)Q_COUNTOF (kSettings);

void KeepSettings ()
{
	QCPP_VM ();
	static_assert (kKept <= (int)Q_COUNTOF (G->vr_fct_keep));
	G->vr_fct_chance = qvr::vr_foeai_cover_chance.value;
	G->vr_fct_first = qvr::vr_foeai_cover_first.value;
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
	bi::tune_set (QS ("vr_foeai_cover_first"), bi::sprintf (QS ("%g"), G->vr_fct_first));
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
	const float far = c.what == What::strafed ? kFoeAt + kFurther : c.what == What::backs ? kBacksAt : kFoeAt;
	const Ent g = bi::spawn ();
	{
		const game::SelfScope scope (g);
		bi::setorigin (g, G->vr_fct_home + Ahead () * far + Across () * aside);
		g.set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (-Ahead ()), 0.0f));
		g.set (&qfields::weapon, c.wid);
		qc::VR_AM_Spawn (c.kind);
	}
	if (c.what == What::elite || c.what == What::rate)
	{
		qc::VR_Attr_Set (g, qk::VR_ATTR_ELITE, 1.0f);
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
	G->vr_fct_panel = G->vr_fct_mate = G->vr_fct_nade = G->world;
	Cvar_Set ("vr_foeai_evade", c.evades ? "1" : "0");
	Cvar_Set ("vr_foeai_crouch", c.when == When::open ? "1" : "0");
	Cvar_Set ("vr_foeai_cover", c.when == When::open ? "0" : "1");
	const float pillar = c.what == What::strafed ? kPillarAt + kFurther : c.what == What::backs ? kBacksTo : kPillarAt;
	if (c.high < 0.0f)
	{
		const Ent crate = bi::spawn ();
		const game::SelfScope scope (crate);
		crate.set (&qfields::spawnflags, 1.0f);
		crate.set (&qfields::contents, QS ("none"));
		bi::setorigin (crate, G->vr_fct_home + Ahead () * pillar);
		qc::vr_crate ();
		G->vr_fct_panel = crate;
	}
	// (as you walk from side to side: three abreast, so that there is always one to go to)
	const int panels = c.high <= 0.0f            ? 0
	                   : c.what == What::strafed ? 3
	                   : c.what == What::group   ? 5
	                   : c.form == Form::door    ? 2
	                                             : 1;
	constexpr float wall = 110.0f, gap = 40.0f; // half a wall's width, half the doorway's
	const glm::vec3 across (qbi::fabs (Across ().x), qbi::fabs (Across ().y), 0.0f);
	for (int i = 0; i < panels; i++)
	{
		const Ent panel = bi::spawn ();
		const float aside = c.what == What::group    ? (float)(i - 2) * 130.0f
		                    : c.form == Form::door   ? (i == 0 ? wall + gap : -wall - gap)
		                    : c.form == Form::corner ? wall
		                    : i == 0                 ? 0.0f
		                    : i == 1                 ? kAbreast
		                                             : -kAbreast;
		const glm::vec3 half = c.form == Form::pillar ? glm::vec3 (22.0f, 22.0f, 0.0f)
		                                              : across * wall + (glm::vec3 (1.0f, 1.0f, 0.0f) - across) * 8.0f;
		const float floor = G->vr_fct_home.z + p->mins.z;
		panel.set (&qfields::solid, qk::SOLID_BBOX);
		bi::setsize (panel, -half, half + glm::vec3 (0.0f, 0.0f, c.high));
		bi::setorigin (panel, glm::vec3 (G->vr_fct_home.x, G->vr_fct_home.y, floor) + Ahead () * pillar + Across () * aside);
		panel.set (&qfields::owner, G->vr_fct_panel);
		G->vr_fct_panel = panel;
	}
	bi::tune_set (QS ("vr_foeai_cover_first"), c.what == What::elite ? QS ("0") : QS ("1"));
	G->vr_agt_grunt = Foe (c, c.what == What::first ? kFirstAside : c.what == What::group ? -200.0f : 40.0f);
	for (int i = 1; i < kMates && c.what == What::group; i++)
	{
		Foe (c, -200.0f + 80.0f * (float)i);
	}
	G->vr_fct_out = G->vr_fct_outseen = G->vr_fct_hidseen = 0.0f;
	G->vr_fct_near = 99999.0f;
	G->vr_fct_faces = G->vr_fct_goes = 0.0f;
	if (c.what == What::two)
	{
		G->vr_fct_mate = Foe (c, -40.0f);
	}
	G->vr_fct_t0 = G->time;
	G->vr_fct_in = G->vr_fct_shots = G->vr_fct_back = G->vr_fct_seen = G->vr_fct_downs = 0.0f;
	G->vr_fct_both = G->vr_fct_round = G->vr_fct_dry = 0.0f;
	G->vr_fct_enters = G->vr_fct_leaves = G->vr_fct_was = G->vr_fct_off = 0.0f;
}

// A live grenade on the floor beside `g`, yours.
void Grenade (Ent g)
{
	QCPP_VM ();
	const Ent t = bi::spawn ();
	t.set (&qfields::owner, G->vr_agt_player);
	t.set (&qfields::classname, QS ("grenade"));
	t.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	t.set (&qfields::solid, qk::SOLID_BBOX);
	t.set (&qfields::touch, game::Fn (fnum::GrenadeTouch));
	t.set (&qfields::think, game::Fn (fnum::GrenadeExplode));
	t.set (&qfields::nextthink, G->time + kFuse);
	bi::setmodel (t, QS ("progs/grenade.mdl"));
	bi::setsize (t, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	G->vr_fct_at = g->origin + Ahead () * 40.0f - glm::vec3 (0.0f, 0.0f, 16.0f);
	bi::setorigin (t, G->vr_fct_at);
	qc::VR_Grenade_Make (t, game::Fn (fnum::GrenadeExplode), kFuse, 1.0f);
	G->vr_fct_nade = t;
	g.set (&qfields::health, 400.0f);
}

// It is as the case wants it before it is hurt.
bool IsThen (Ent g, When when)
{
	QCPP_VM ();
	const bool hides = g->vr_fa_act == (float)foeai::inCover, kneels = g->vr_fa_crouch_n > 0.95f;
	const float loading = G->time - g->vr_agp_rl_at;
	switch (when)
	{
		case When::waits:
			return hides && kneels && g->vr_fa_cv_phase == 0.0f;
		case When::loads:
			return hides && g->vr_agp_rl_at > 0.0f && loading > 0.3f && loading < 0.6f;
		case When::out:
			return hides && g->vr_fa_cv_phase != 0.0f;
		case When::open:
			return kneels && g->vr_fa_act == 0.0f;
	}
	return false;
}

bool IsHiding (Ent g)
{
	return g->vr_fa_act == (float)foeai::inCover;
}

// The next of the armed ones at you after `e`.
Ent NextMate (Ent e)
{
	QCPP_VM ();
	for (e = bi::nextent (e); e; e = bi::nextent (e))
	{
		if (((int)e->flags & (int)qk::FL_MONSTER) && e->vr_ag != 0.0f && e->health > 0.0f)
		{
			return e;
		}
	}
	return e;
}

// A frame of the group: how many are in cover or on their way, how many are in the same one, the nearest to you.
void WatchGroup ()
{
	QCPP_VM ();
	constexpr float same = 60.0f; // units between two spots
	const Ent p = G->vr_agt_player;
	for (Ent e = NextMate (G->world); e; e = NextMate (e))
	{
		e.set (&qfields::health, 100.0f);
		const bool has = IsHiding (e) || e->vr_fa_act == (float)foeai::toCover;
		G->vr_fct_goes += 1.0f;
		G->vr_fct_faces += has ? 1.0f : 0.0f;
		G->vr_fct_near = has ? G->vr_fct_near : qbi::min_ (G->vr_fct_near, qbi::vlen (e->origin - p->origin));
		for (Ent o = NextMate (e); has && o; o = NextMate (o))
		{
			const bool too = IsHiding (o) || o->vr_fa_act == (float)foeai::toCover;
			G->vr_fct_both += too && qbi::vlen (e->vr_fa_cv_spot - o->vr_fa_cv_spot) < same ? 1.0f : 0.0f;
		}
	}
}

// How much of it you see: down in its cover, and as it is out with its gun on you.
void WatchShown (Ent g)
{
	QCPP_VM ();
	const Ent p = G->vr_agt_player;
	const bool still = qbi::fabs (g->vr_fa_lean_n - g->vr_fa_lean) < 0.06f &&
	                   qbi::fabs (g->vr_fa_crouch_n - g->vr_fa_crouch) < 0.06f;
	if (!still || g->vr_fa_cv_how < 2.0f)
	{
		return;
	}
	const float shown = qc::VR_FA_Shown (g, p->origin + qc::VR_SightOfs (p));
	if (g->vr_fa_cv_phase != 0.0f)
	{
		G->vr_fct_out += 1.0f;
		G->vr_fct_outseen += shown;
		G->vr_fct_dry = g->vr_fa_lean;
		G->vr_fct_off = g->vr_fa_crouch;
		return;
	}
	G->vr_fct_goes += 1.0f;
	G->vr_fct_hidseen += shown;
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
	const bool dead = c.what == What::died && G->vr_fct_round != 0.0f && G->time - G->vr_fct_round < kDead;
	p.set (&qfields::health, dead ? 0.0f : 100.0f);
	glm::vec3 goes (0.0f, 0.0f, 0.0f);
	const bool alive = !g.ed ()->free && g->health > 0.0f;
	const bool hides = alive && IsHiding (g);
	bool over = !alive || after > (c.what == What::none      ? kNoneTime
	                               : c.what == What::strafed ? kStrafeTime
	                               : c.what == What::group   ? kGroupTime
	                               : c.what == What::rate    ? kGroupTime
	                                                         : kCaseTime);
	bool ok = false;
	if (G->vr_fct_round == 0.0f)
	{
		glm::vec3 at (G->vr_fct_home.x, G->vr_fct_home.y, p->origin.z);
		if (c.what == What::strafed)
		{
			// (from its one side to its other and back)
			const float turn = 4.0f * kAside / kStrafe;
			const float q = after / turn - qbi::floor (after / turn);
			const float s = q < 0.25f ? q * 4.0f : q < 0.75f ? 2.0f - q * 4.0f : q * 4.0f - 4.0f;
			at = at + Across () * (s * kAside);
			goes = Across () * (q < 0.25f || q >= 0.75f ? kStrafe : -kStrafe);
		}
		bi::setorigin (p, at);
	}
	p.set (&qfields::velocity, goes);
	const bool busy = alive && (hides || g->vr_fa_act == (float)foeai::toCover);
	if (busy != (G->vr_fct_was != 0.0f))
	{
		G->vr_fct_enters += busy ? 1.0f : 0.0f;
		G->vr_fct_leaves += busy ? 0.0f : 1.0f;
		G->vr_fct_was = busy ? 1.0f : 0.0f;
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
		case What::broken:
		case What::pushed:
			if (G->vr_fct_round == 0.0f && hides && g->vr_fa_crouch_n > 0.95f)
			{
				G->vr_fct_round = G->time;
				const Ent crate = G->vr_fct_panel;
				G->vr_fct_at = crate->origin;
				if (c.what == What::broken)
				{
					qc::T_Damage (crate, p, p, crate->health + 1.0f);
					G->vr_fct_panel = G->world; // (it takes itself away)
				}
			}
			else if (G->vr_fct_round != 0.0f && c.what == What::pushed && G->time - G->vr_fct_round < 0.6f)
			{
				G->vr_fct_panel.set (&qfields::velocity, Across () * 220.0f);
			}
			ok = G->vr_fct_round != 0.0f && !hides && G->time - G->vr_fct_round < 2.5f;
			over = over || (G->vr_fct_round != 0.0f && !hides);
			break;
		case What::grenade:
			if (G->vr_fct_round == 0.0f)
			{
				if (hides && g->vr_fa_crouch_n > 0.95f)
				{
					G->vr_fct_round = G->time;
					Grenade (g);
				}
				break;
			}
			{
				// (.vr_fct_dry: when it left; .vr_fct_both: it came back to it)
				const float live = G->time - G->vr_fct_round;
				if (!hides && G->vr_fct_dry == 0.0f)
				{
					G->vr_fct_dry = live;
				}
				if (live < kFuse - 0.05f)
				{
					const glm::vec3 off = g->vr_fa_cv_spot - G->vr_fct_at;
					G->vr_fct_both += G->vr_fct_dry != 0.0f && busy && off.x * off.x + off.y * off.y < 160.0f * 160.0f
					                      ? 1.0f
					                      : 0.0f;
					G->vr_fct_off = qbi::vlen (g->origin - G->vr_fct_at);
				}
				ok = G->vr_fct_dry != 0.0f && G->vr_fct_dry < 1.2f && G->vr_fct_both == 0.0f && G->vr_fct_off > 100.0f;
				over = over || live > kFuse + 0.2f;
			}
			break;
		case What::hurt:
		case What::died:
		case What::dropped:
			if (G->vr_fct_round == 0.0f)
			{
				if (alive && IsThen (g, c.when))
				{
					G->vr_fct_round = G->time;
					G->vr_fct_shots = g->vr_ag_total_shots;
					g.set (&qfields::health, 400.0f);
					if (c.what == What::hurt)
					{
						const game::SelfScope scope (g);
						QCALLD (g->th_pain, p, 20.0f);
					}
					else if (c.what == What::dropped)
					{
						qc::VR_AG_DropHeld (g, Across () * 120.0f);
						qc::VR_AGT_ClearWeapons ();
					}
				}
				break;
			}
			if (c.what == What::dropped)
			{
				ok = alive && g->vr_fa_crouch == 0.0f && g->vr_fa_crouch_n < 0.1f;
				over = over || ok || G->time - G->vr_fct_round > 1.5f;
				break;
			}
			if (alive && !dead && c.what == What::died && !g->enemy)
			{
				qc::VR_AGT_Hunt (g);
			}
			ok = alive && g->vr_ag_total_shots > G->vr_fct_shots;
			over = over || ok ||
			       G->time - G->vr_fct_round > kAgain + (c.what == What::died    ? kDead + 2.0f
			                                             : c.when == When::loads ? kLoads
			                                                                     : 0.0f);
			break;
		case What::first:
			if (alive)
			{
				G->vr_fct_near = qbi::min_ (G->vr_fct_near, qbi::vlen (g->origin - p->origin));
				ok = hides && g->vr_ag_total_shots == 0.0f && after < 4.5f &&
				     G->vr_fct_near > qbi::vlen (g->origin - p->origin) - 24.0f;
				over = over || hides || after > 6.0f;
			}
			break;
		case What::backs:
			if (alive && g->vr_fa_act == (float)foeai::toCover)
			{
				const float off = bi::anglemod (bi::vectoyaw (p->origin - g->origin) - g->angles.y);
				G->vr_fct_goes += 1.0f;
				G->vr_fct_faces += off < 30.0f || off > 330.0f ? 1.0f : 0.0f;
				G->vr_fct_shots = g->vr_ag_total_shots;
			}
			ok = hides && G->vr_fct_goes > 0.0f && G->vr_fct_faces > 0.8f * G->vr_fct_goes && G->vr_fct_shots > 0.0f;
			over = over || hides;
			break;
		case What::shows:
			if (hides)
			{
				WatchShown (g);
			}
			ok = G->vr_fct_out > 0.0f && G->vr_fct_hidseen < kShownDown * G->vr_fct_goes &&
			     G->vr_fct_outseen < kShownOut * G->vr_fct_out;
			over = over || (G->vr_fct_out > 20.0f && G->vr_fct_back != 0.0f);
			break;
		case What::group:
		{
			WatchGroup ();
			const float share = G->vr_fct_faces / G->vr_fct_goes;
			ok = G->vr_fct_both == 0.0f && share > 0.25f && share < 0.67f && G->vr_fct_near < 260.0f;
			break;
		}
		case What::elite:
			ok = hides && g->vr_ag_total_shots > 0.0f && after < 9.0f;
			over = over || hides;
			break;
		case What::rate:
			// (.vr_fct_dry: its last shot; .vr_fct_off: the longest pause)
			// (its gun empty, it may run for cover to load it, or loads: no pause between its bursts)
			if (alive && (g->vr_ag_total_shots > G->vr_fct_shots || G->vr_fct_dry == 0.0f || g->vr_agp_rl_at > 0.0f ||
			              qc::VR_AG_Spent (g->vr_ag_prop) != 0.0f))
			{
				G->vr_fct_shots = g->vr_ag_total_shots;
				G->vr_fct_dry = after;
			}
			G->vr_fct_off = qbi::max_ (G->vr_fct_off, after - G->vr_fct_dry);
			ok = G->vr_fct_off < kPause; // (cover further off than it can see here: it may go)
			break;
		case What::strafed:
			// (none at all: you were out of its line each time it looked; only hopping in and out is wrong)
			ok = G->vr_fct_enters <= 3.0f;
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
	if (c.what == What::strafed)
	{
		bi::dprint (
		    bi::sprintf (QS ("foecover: you walking from side to side for %.0f s: to cover %.0f times, out of it %.0f\n"),
		                 after,
		                 G->vr_fct_enters,
		                 G->vr_fct_leaves));
	}
	else if (c.what == What::hurt || c.what == What::died || c.what == What::dropped)
	{
		bi::dprint (
		    bi::sprintf (QS ("foecover: that came %.1f s in, over %.2f s later, its tactic %.0f, on its knee %.1f, shots %.0f\n"),
		                 G->vr_fct_round - G->vr_fct_t0,
		                 G->time - G->vr_fct_round,
		                 alive ? g->vr_fa_act : -1.0f,
		                 alive ? g->vr_fa_crouch_n : 0.0f,
		                 alive ? g->vr_ag_total_shots - G->vr_fct_shots : 0.0f));
	}
	else if (c.what == What::first || c.what == What::backs)
	{
		bi::dprint (
		    bi::sprintf (QS ("foecover: on its way: %.0f shots, nearest to you %.0f, facing you %.0f of %.0f frames\n"),
		                 alive ? g->vr_ag_total_shots : 0.0f,
		                 G->vr_fct_near,
		                 G->vr_fct_faces,
		                 G->vr_fct_goes));
	}
	else if (c.what == What::shows)
	{
		bi::dprint (
		    bi::sprintf (QS ("foecover: of its body you saw %.2f as it was down, %.2f as it was out (%.0f frames)\n"),
		                 G->vr_fct_hidseen / qbi::max_ (1.0f, G->vr_fct_goes),
		                 G->vr_fct_outseen / qbi::max_ (1.0f, G->vr_fct_out),
		                 G->vr_fct_out));
		bi::dprint (
		    bi::sprintf (QS ("foecover: ... at %.1f to its side, %.0f off, how %.0f, lean %.2f, knee %.0f, a lean low %.1f standing %.1f\n"),
		                 alive ? qdot (g->origin - G->vr_fct_home, Across ()) : 0.0f,
		                 alive ? qdot (g->origin - G->vr_fct_home, Ahead ()) : 0.0f,
		                 alive ? g->vr_fa_cv_how : 0.0f,
		                 G->vr_fct_dry,
		                 G->vr_fct_off,
		                 qc::VR_FA_Held (g, 1.0f, 1.0f).y,
		                 qc::VR_FA_Held (g, 0.0f, 1.0f).y));
	}
	else if (c.what == What::group)
	{
		bi::dprint (
		    bi::sprintf (QS ("foecover: %.2f of them in cover at a time, two in one %.0f frames, the nearest of the others to you %.0f\n"),
		                 G->vr_fct_faces / qbi::max_ (1.0f, G->vr_fct_goes),
		                 G->vr_fct_both,
		                 G->vr_fct_near));
	}
	else if (c.what == What::elite || c.what == What::rate)
	{
		bi::dprint (
		    bi::sprintf (QS ("foecover: the elite: %.0f shots in %.1f s, %.1f a minute, its longest pause %.1f s\n"),
		                 alive ? g->vr_ag_total_shots : 0.0f,
		                 after,
		                 alive ? g->vr_ag_total_shots * 60.0f / after : 0.0f,
		                 G->vr_fct_off));
	}
	else if (c.what == What::grenade)
	{
		bi::dprint (
		    bi::sprintf (QS ("foecover: the grenade: left after %.2f s, %.0f units off it as it blew, %.0f frames back at it, health %.0f\n"),
		                 G->vr_fct_dry,
		                 G->vr_fct_off,
		                 G->vr_fct_both,
		                 alive ? g->health : 0.0f));
	}
	else if (c.what == What::broken && alive)
	{
		bi::dprint (bi::sprintf (QS ("foecover: the crate broken: left after %.2f s, knocked down %.0f, act %.0f, at %v\n"),
		                         G->time - G->vr_fct_round,
		                         g->vr_knockdown,
		                         g->vr_fa_act,
		                         g->origin));
	}
	else if (c.what == What::pushed)
	{
		bi::dprint (bi::sprintf (QS ("foecover: the crate pushed %.0f units, left after %.2f s\n"),
		                         qbi::vlen (G->vr_fct_panel->origin - G->vr_fct_at),
		                         G->time - G->vr_fct_round));
	}
	for (Ent e = NextMate (G->world); c.what == What::group && e;)
	{
		const Ent next = NextMate (e);
		if (e != g)
		{
			qc::VR_AGT_Remove (e);
		}
		e = next;
	}
	if (!g.ed ()->free)
	{
		qc::VR_AGT_Remove (g);
	}
	if (mate && !mate.ed ()->free)
	{
		qc::VR_AGT_Remove (mate);
	}
	while (G->vr_fct_panel)
	{
		const Ent panel = G->vr_fct_panel;
		G->vr_fct_panel = panel->owner;
		bi::remove (panel);
	}
	G->vr_agt_grunt = G->vr_fct_panel = G->vr_fct_mate = G->world;
	bi::setorigin (p, G->vr_fct_home);
	G->vr_fct_cs += 1.0f;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
