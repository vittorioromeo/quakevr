// vr_foeai_melee_test.cpp -- the blades' tactics (vr_foeai_melee.cpp): vr_agrunt_test 322, ends on `agtest: test 322 over`.
//   foemelee: a grunt with a sword, one with an axe and a knight, each told to lunge, to strike in passing and to leap: it
//   does, its blow reaches you standing still while it is at it, it ends on the floor (past you, for the strike in passing;
//   in the air between, for the leap). A lunge reaches you walking backwards, misses you out of its line, stops at a parry.
//   One that weaves goes to both sides and arrives. An ogre does none of it. A lunge goes no further than it may, you
//   running from it or not, and never in its held stride. A strike in passing, forehand and backhand, reaches you a small
//   step aside of it and misses you a real one aside. Three from in front are round you as the first of them strikes.
//   On vrfoeslopes instead: up and down gentle slopes and over hills as on the flat, none of them on stairs or a steep one.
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
#include "gview/vr_foeai_melee_test.h"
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

enum class You : unsigned char
{
	stand,
	back, // walking backwards
	aside, // out of its line as it goes
	parry,
	watch, // it weaves
	ogre,
	flee, // running backwards, from as it winds up
	tiny, // a small step aside as it steers no more
	three, // three of them, from in front
	never, // it begins none of them
};

struct Case
{
	const char* name;
	foeai::Act act; // the one it is to begin (none: whatever it does)
	float kind;
	float wid;
	float from; // units away it begins
	You you;
	float backhand {0.0f}; // how often it passes you on its other side
	float x {0.0f}; // vrfoeslopes: where you stand
	float y {0.0f};
	float yaw {90.0f}; // ... and the way to it: 90 uphill from you, 270 downhill
};

// (the lanes: make_vrfoeslopes_map.py)
constexpr float kStairs8 = 128.0f, kStairs16 = 384.0f, kSlope10 = 896.0f, kSlope20 = 1152.0f, kSlope30 = 1408.0f,
                kHills = -160.0f;
constexpr Case kSlopes[] = {
    {"lunge, down 10 degrees", foeai::lunge, 0.0f, WID_SWORD, 300.0f, You::stand, 0.0f, kSlope10, 120.0f, 90.0f},
    {"lunge, up 10 degrees", foeai::lunge, 0.0f, WID_SWORD, 300.0f, You::stand, 0.0f, kSlope10, 420.0f, 270.0f},
    {"lunge, down 20 degrees", foeai::lunge, 2.0f, WID_SWORD, 260.0f, You::stand, 0.0f, kSlope20, 40.0f, 90.0f},
    {"lunge, up 20 degrees", foeai::lunge, 2.0f, WID_SWORD, 260.0f, You::stand, 0.0f, kSlope20, 220.0f, 270.0f},
    {"lunge, over the hills", foeai::lunge, 0.0f, WID_AXE, 300.0f, You::stand, 0.0f, kHills, 100.0f, 90.0f},
    {"in passing, down 10 degrees", foeai::runBy, 0.0f, WID_SWORD, 380.0f, You::stand, 0.0f, kSlope10, 130.0f, 90.0f},
    {"in passing, up 10 degrees", foeai::runBy, 0.0f, WID_SWORD, 380.0f, You::stand, 1.0f, kSlope10, 400.0f, 270.0f},
    {"in passing, down 20 degrees", foeai::runBy, 0.0f, WID_SWORD, 380.0f, You::stand, 1.0f, kSlope20, 130.0f, 90.0f},
    {"in passing, up 20 degrees", foeai::runBy, 2.0f, WID_SWORD, 380.0f, You::stand, 0.0f, kSlope20, 180.0f, 270.0f},
    {"in passing, over the hills", foeai::runBy, 0.0f, WID_SWORD, 380.0f, You::stand, 0.0f, kHills, 60.0f, 90.0f},
    {"leap, down 10 degrees", foeai::leap, 0.0f, WID_SWORD, 300.0f, You::stand, 0.0f, kSlope10, 120.0f, 90.0f},
    {"leap, up 10 degrees", foeai::leap, 0.0f, WID_SWORD, 300.0f, You::stand, 0.0f, kSlope10, 420.0f, 270.0f},
    {"leap, over the hills", foeai::leap, 0.0f, WID_SWORD, 300.0f, You::stand, 0.0f, kHills, 100.0f, 90.0f},
    {"down the stairs of 8", foeai::none, 0.0f, WID_SWORD, 340.0f, You::never, 0.0f, kStairs8, 60.0f, 90.0f},
    {"up the stairs of 8", foeai::none, 0.0f, WID_SWORD, 360.0f, You::never, 0.0f, kStairs8, 140.0f, 270.0f},
    {"down the stairs of 16", foeai::none, 2.0f, WID_SWORD, 300.0f, You::never, 0.0f, kStairs16, 30.0f, 90.0f},
    {"down 30 degrees", foeai::none, 0.0f, WID_SWORD, 300.0f, You::never, 0.0f, kSlope30, 50.0f, 90.0f},
};

constexpr Case kCases[] = {
    {"lunge, a grunt's sword", foeai::lunge, 0.0f, WID_SWORD, 280.0f, You::stand},
    {"lunge, a grunt's axe", foeai::lunge, 0.0f, WID_AXE, 280.0f, You::stand},
    {"lunge, a knight", foeai::lunge, 2.0f, WID_SWORD, 280.0f, You::stand},
    {"in passing, a grunt's sword", foeai::runBy, 0.0f, WID_SWORD, 380.0f, You::stand},
    {"in passing, a grunt's axe", foeai::runBy, 0.0f, WID_AXE, 380.0f, You::stand},
    {"in passing, a knight", foeai::runBy, 2.0f, WID_SWORD, 380.0f, You::stand},
    {"leap, a grunt's sword", foeai::leap, 0.0f, WID_SWORD, 300.0f, You::stand},
    {"leap, a grunt's axe", foeai::leap, 0.0f, WID_AXE, 300.0f, You::stand},
    {"leap, a knight", foeai::leap, 2.0f, WID_SWORD, 300.0f, You::stand},
    {"lunge, you walking backwards", foeai::lunge, 0.0f, WID_SWORD, 150.0f, You::back},
    {"lunge, you out of its line", foeai::lunge, 0.0f, WID_SWORD, 200.0f, You::aside},
    {"lunge, parried", foeai::lunge, 0.0f, WID_SWORD, 200.0f, You::parry},
    {"lunge, you running from it", foeai::lunge, 0.0f, WID_SWORD, 200.0f, You::flee},
    {"in passing, a small step aside", foeai::runBy, 0.0f, WID_SWORD, 380.0f, You::tiny},
    {"in passing, a real step aside", foeai::runBy, 0.0f, WID_SWORD, 380.0f, You::aside},
    {"backhand, a grunt's sword", foeai::runBy, 0.0f, WID_SWORD, 380.0f, You::stand, 1.0f},
    {"backhand, a knight", foeai::runBy, 2.0f, WID_SWORD, 380.0f, You::stand, 1.0f},
    {"backhand, a small step aside", foeai::runBy, 0.0f, WID_AXE, 380.0f, You::tiny, 1.0f},
    {"backhand, a real step aside", foeai::runBy, 0.0f, WID_AXE, 380.0f, You::aside, 1.0f},
    {"three from 420 units", foeai::none, 2.0f, WID_SWORD, 420.0f, You::three},
    {"three from 520 units", foeai::none, 2.0f, WID_SWORD, 520.0f, You::three},
    {"three from 620 units", foeai::none, 0.0f, WID_SWORD, 620.0f, You::three},
    {"weave", foeai::none, 0.0f, WID_SWORD, 560.0f, You::watch},
    {"an ogre with a sword", foeai::none, armed::ogre, WID_SWORD, 380.0f, You::ogre},
};

bool OnSlopes ()
{
	QCPP_VM ();
	return QCPP_SEQ (G->mapname, QS ("vrfoeslopes"));
}

int Count ()
{
	return OnSlopes () ? (int)Q_COUNTOF (kSlopes) : (int)Q_COUNTOF (kCases);
}

const Case& Now ()
{
	QCPP_VM ();
	const int i = (int)G->vr_fmt_cs;
	return OnSlopes () ? kSlopes[i] : kCases[i];
}

constexpr float kCaseTime = 8.0f; // s a case may take
constexpr float kBackSpeed = 100.0f;
constexpr float kFleeSpeed = 320.0f;
constexpr float kFleeFor = 1.0f; // s
constexpr float kTiny = 18.0f; // units aside
constexpr float kReal = 80.0f;
constexpr float kOpen = 120.0f; // degrees between the outermost two of three, seen from you
constexpr int kThrees = 3; // ... such cases; most of them
constexpr float kBackFrom = 250.0f; // units ahead of where you stand you begin to walk back

// The settings it needs, with their values for it.
struct Setting
{
	const char* name;
	const char* set;
};

constexpr Setting kSettings[] = {
    {"vr_foeai", "2"}, // (never left to chance)
    {"vr_foeai_lunge", "1"},
    {"vr_foeai_weave", "1"},
    {"vr_foeai_runby", "1"},
    {"vr_foeai_leap", "1"},
    {"vr_enemy_shove", "0"},
    {"vr_agrunt_preparry", "0"},
};
constexpr int kKept = (int)Q_COUNTOF (kSettings);

void Set (const char* name, const char* value)
{
	Cvar_Set (name, value);
}

void Chances (float lunge, float pass, float leap)
{
	bi::tune_set (QS ("vr_foeai_lunge_chance"), bi::sprintf (QS ("%g"), lunge));
	bi::tune_set (QS ("vr_foeai_runby_chance"), bi::sprintf (QS ("%g"), pass));
	bi::tune_set (QS ("vr_foeai_leap_chance"), bi::sprintf (QS ("%g"), leap));
}

void KeepSettings ()
{
	QCPP_VM ();
	static_assert (kKept <= (int)Q_COUNTOF (G->vr_fmt_keep));
	G->vr_fmt_chances = glm::vec3 (qvr::vr_foeai_lunge_chance.value,
	                               qvr::vr_foeai_runby_chance.value,
	                               qvr::vr_foeai_leap_chance.value);
	Chances (1.0f, 1.0f, 1.0f);
	G->vr_fmt_back = qvr::vr_foeai_runby_backhand.value;
	G->vr_fmt_open = 0.0f;
	for (int i = 0; i < kKept; i++)
	{
		G->vr_fmt_keep[i] = Cvar_VariableValue (kSettings[i].name);
		Set (kSettings[i].name, kSettings[i].set);
	}
}

void PutBackSettings ()
{
	QCPP_VM ();
	Chances (G->vr_fmt_chances.x, G->vr_fmt_chances.y, G->vr_fmt_chances.z);
	bi::tune_set (QS ("vr_foeai_runby_backhand"), bi::sprintf (QS ("%g"), G->vr_fmt_back));
	for (int i = 0; i < kKept; i++)
	{
		Cvar_SetValue (kSettings[i].name, G->vr_fmt_keep[i]);
	}
}

glm::vec3 Ahead ()
{
	QCPP_VM ();
	const float a = G->vr_fmt_yaw * 0.0174532925f;
	return glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f);
}

void Say (Str what, bool ok)
{
	QCPP_VM ();
	qc::VR_AGT_Check (what, ok ? 1.0f : 0.0f);
	G->vr_fmt_bad += ok ? 0.0f : 1.0f;
}

glm::vec3 Left ()
{
	return glm::vec3 (-Ahead ().y, Ahead ().x, 0.0f);
}

Ent Spawned (float kind, float wid, glm::vec3 at)
{
	QCPP_VM ();
	const Ent g = bi::spawn ();
	{
		const game::SelfScope scope (g);
		bi::setorigin (g, at);
		g.set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (-Ahead ()), 0.0f));
		g.set (&qfields::weapon, wid);
		qc::VR_AM_Spawn (kind);
	}
	qc::VR_AGT_Hunt (g);
	return g;
}

// It strikes, or has begun to.
bool AtIt (Ent g)
{
	const int act = (int)g->vr_fa_act;
	return act == foeai::lunge || act == foeai::runBy || act == foeai::leap || g->vr_ag_act == qk::VR_AGP_SWING;
}

// The widest angle between two of the three, seen from you (degrees).
float Open (Ent p)
{
	QCPP_VM ();
	const Ent all[] = {G->vr_agt_grunt, G->vr_fmt_mate[0], G->vr_fmt_mate[1]};
	float most = 0.0f;
	for (const Ent& a : all)
	{
		for (const Ent& b : all)
		{
			const float off = bi::anglemod (bi::vectoyaw (a->origin - p->origin) - bi::vectoyaw (b->origin - p->origin));
			most = qbi::max_ (most, qbi::min_ (off, 360.0f - off));
		}
	}
	return most;
}

// A humanoid's or your own place on the floor at `at`.
glm::vec3 OnFloor (glm::vec3 at, Ent but)
{
	QCPP_VM ();
	const glm::vec3 low (-16.0f, -16.0f, -24.0f), high (16.0f, 16.0f, 32.0f);
	bi::tracebox (glm::vec3 (at.x, at.y, 250.0f), low, high, glm::vec3 (at.x, at.y, -64.0f), 1.0f, but);
	return G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f);
}

void Begin (const Case& c)
{
	QCPP_VM ();
	if (OnSlopes ())
	{
		G->vr_fmt_yaw = c.yaw;
		G->vr_fmt_home = OnFloor (glm::vec3 (c.x, c.y, 0.0f), G->vr_agt_player);
	}
	const Ent p = G->vr_agt_player;
	qc::VR_AGT_ClearWeapons ();
	qc::VR_AGPT_EmptyHand (p);
	const bool any = c.you == You::ogre || c.you == You::three || c.you == You::never;
	bi::tune_set (QS ("vr_foeai_runby_backhand"), bi::sprintf (QS ("%g"), c.backhand));
	Set ("vr_foeai_lunge", any || c.act == foeai::lunge ? "1" : "0");
	Set ("vr_foeai_runby", any || c.act == foeai::runBy ? "1" : "0");
	Set ("vr_foeai_leap", any || c.act == foeai::leap ? "1" : "0");
	Set ("vr_foeai_weave", any || c.you == You::watch ? "1" : "0");
	const glm::vec3 you = G->vr_fmt_home + Ahead () * (c.you == You::back ? kBackFrom : 0.0f);
	bi::setorigin (p, you);
	p.set (&qfields::vr_fm_struck, 0.0f);
	const glm::vec3 from = you + Ahead () * c.from;
	G->vr_agt_grunt = Spawned (c.kind, c.wid, OnSlopes () ? OnFloor (from, p) : from);
	if (c.you == You::three)
	{
		G->vr_fmt_mate[0] = Spawned (0.0f, WID_SWORD, you + Ahead () * (c.from + 40.0f) + Left () * 110.0f);
		G->vr_fmt_mate[1] = Spawned (0.0f, WID_AXE, you + Ahead () * (c.from + 40.0f) - Left () * 110.0f);
	}
	G->vr_fmt_aside = G->vr_fmt_gone = G->vr_fmt_held = G->vr_fmt_took = 0.0f;
	G->vr_fmt_t0 = G->time;
	G->vr_fmt_begun = G->vr_fmt_put = false;
	G->vr_fmt_top = G->vr_fmt_left = G->vr_fmt_right = G->vr_fmt_d0 = 0.0f;
	G->vr_fmt_hits = 0;
}

// Where you are this frame.
void Move (const Case& c, Ent p)
{
	QCPP_VM ();
	glm::vec3 at = G->vr_fmt_home;
	glm::vec3 goes (0.0f, 0.0f, 0.0f);
	if (c.you == You::back)
	{
		const float gone = qbi::min_ (kBackFrom + 60.0f, (G->time - G->vr_fmt_t0) * kBackSpeed);
		at = at + Ahead () * (kBackFrom - gone);
		goes = Ahead () * (gone < kBackFrom + 60.0f ? -kBackSpeed : 0.0f);
	}
	else if (c.you == You::flee && G->vr_fmt_begun)
	{
		const float ran = G->time - G->vr_fmt_begun_at;
		at = at - Ahead () * (qbi::min_ (kFleeFor, ran) * kFleeSpeed);
		goes = Ahead () * (ran < kFleeFor ? -kFleeSpeed : 0.0f);
	}
	at = at + Left () * G->vr_fmt_aside;
	at.z = p->origin.z;
	bi::setorigin (p, at);
	p.set (&qfields::velocity, goes);
	p.set (&qfields::health, 100.0f);
}

// It has just gone off, or steers no more: what you do about it.
void Goes (const Case& c, Ent g, float side)
{
	QCPP_VM ();
	G->vr_fmt_put = true;
	G->vr_fmt_put_at = G->time;
	G->vr_fmt_go = g->origin;
	if (c.you == You::parry)
	{
		qc::VR_Parry_InterruptFor (g, G->vr_agt_player, 1.0f);
	}
	else if (c.you == You::aside || c.you == You::tiny)
	{
		G->vr_fmt_aside = (c.you == You::tiny ? kTiny : kReal) * (side > 0.0f ? -1.0f : 1.0f); // (away from it)
	}
}
} // namespace

namespace qc
{

void VR_AGFoeMelee_Frame ()
{
	QCPP_VM ();
	const Ent p = G->vr_agt_player;
	Str say {};
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_fmt_cs == 0)
		{
			G->vr_fmt_home = p->origin;
			G->vr_fmt_yaw = 90.0f * qbi::rint (p->angles.y / 90.0f);
			G->vr_fmt_bad = 0;
			KeepSettings ();
		}
		if (G->vr_fmt_cs >= Count ())
		{
			say = bi::sprintf (QS ("foemelee: %.0f of %.0f cases failed"), G->vr_fmt_bad, (float)Count ());
			Say (say, G->vr_fmt_bad == 0.0f);
			PutBackSettings ();
			bi::setorigin (p, G->vr_fmt_home);
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			G->vr_fmt_cs = 0;
			return;
		}
		Begin (Now ());
		G->vr_agt_step = 1.0f;
		return;
	}
	const Case& c = Now ();
	const Ent g = G->vr_agt_grunt;
	Move (c, p);
	const float after = G->time - G->vr_fmt_t0;
	const bool alive = !g.ed ()->free && g->health > 0.0f;
	const glm::vec3 to = alive ? g->origin - p->origin : glm::vec3 (0.0f, 0.0f, 0.0f);
	const float ahead = qdot (to, Ahead ());
	const float side = to.x * -Ahead ().y + to.y * Ahead ().x;
	const int act = alive ? (int)g->vr_fa_act : 0;
	bool over = !alive || after > kCaseTime;
	bool ok = false;

	if (c.you == You::watch)
	{
		G->vr_fmt_left = qbi::max_ (G->vr_fmt_left, side);
		G->vr_fmt_right = qbi::max_ (G->vr_fmt_right, -side);
		const bool there = alive && ahead < 130.0f;
		over = over || there;
		ok = there && G->vr_fmt_left + G->vr_fmt_right > 40.0f;
		say = bi::sprintf (QS ("foemelee: %s: by you after %.1f s, %.0f units to its one side, %.0f to the other"),
		                   Str (PR_SetEngineString (c.name)),
		                   after,
		                   G->vr_fmt_left,
		                   G->vr_fmt_right);
	}
	else if (c.you == You::three)
	{
		const bool strikes = alive && (AtIt (g) || AtIt (G->vr_fmt_mate[0]) || AtIt (G->vr_fmt_mate[1]));
		const float open = alive ? Open (p) : 0.0f;
		over = over || strikes;
		G->vr_fmt_open += strikes && open >= kOpen ? 1.0f : 0.0f;
		// (most of them: the last one tells)
		const bool last = kCases[(int)G->vr_fmt_cs + 1].you != You::three;
		ok = strikes && (!last || G->vr_fmt_open * 2.0f > (float)kThrees);
		say = bi::sprintf (QS ("foemelee: %s: the first strikes after %.1f s, the outermost two %.0f degrees apart round you"),
		                   Str (PR_SetEngineString (c.name)),
		                   after,
		                   open);
	}
	else if (c.you == You::ogre || c.you == You::never)
	{
		G->vr_fmt_begun = G->vr_fmt_begun || act == foeai::lunge || act == foeai::runBy || act == foeai::leap;
		// (its plain blow: it has come as near as it goes)
		over = over || G->vr_fmt_begun || after > 6.0f || (alive && g->vr_ag_act != 0.0f && act == foeai::none);
		ok = alive && !G->vr_fmt_begun;
		say = G->vr_fmt_begun
		          ? bi::sprintf (QS ("foemelee: %s: began number %.0f from %.0f units, %.0f over you"),
		                         Str (PR_SetEngineString (c.name)),
		                         (float)act,
		                         ahead,
		                         to.z)
		          : bi::sprintf (QS ("foemelee: %s: none of them"), Str (PR_SetEngineString (c.name)));
	}
	else
	{
		if (!G->vr_fmt_begun && alive && act == c.act)
		{
			G->vr_fmt_begun = true;
			G->vr_fmt_begun_at = G->time;
			G->vr_fmt_d0 = ahead;
			G->vr_fmt_dmg0 = G->vr_ag_player_dmg;
			G->vr_fmt_z0 = g->origin.z;
		}
		if (G->vr_fmt_begun)
		{
			G->vr_fmt_top = alive ? qbi::max_ (G->vr_fmt_top, g->origin.z - G->vr_fmt_z0) : G->vr_fmt_top;
			G->vr_fmt_hits = G->vr_ag_player_dmg > G->vr_fmt_dmg0 ? 1 : G->vr_fmt_hits;
			if (!G->vr_fmt_put && act == c.act && g->vr_fm_phase == 1.0f)
			{
				Goes (c, g, side);
			}
			if (G->vr_fmt_put && act == foeai::lunge && g->vr_fa_speed > 0.0f)
			{
				// (how far, how long, and how much of it in its stride already)
				const float gone = qbi::vlen (g->origin - G->vr_fmt_go);
				G->vr_fmt_held += g->vr_fa_lunge_n > 0.95f ? gone - G->vr_fmt_gone : 0.0f;
				G->vr_fmt_gone = gone;
				G->vr_fmt_took = G->time - G->vr_fmt_put_at;
			}
			over = over || act != c.act;
		}
		const bool floor = alive && ((int)g->flags & (int)qk::FL_ONGROUND) != 0;
		const bool hit = G->vr_fmt_hits != 0;
		const bool quick = G->vr_fmt_put && G->time - G->vr_fmt_put_at < 0.2f;
		const bool reaches = c.you == You::stand || c.you == You::back || c.you == You::tiny;
		const bool bounded = c.act != foeai::lunge || (G->vr_fmt_gone <= qvr::vr_foeai_lunge_far.value + 8.0f &&
		                                               G->vr_fmt_took < 0.5f && G->vr_fmt_held < 20.0f);
		ok = G->vr_fmt_begun && act != c.act && floor && (hit == reaches || c.you == You::flee) && bounded &&
		     (c.act != foeai::runBy || ahead < -40.0f) && (c.act != foeai::leap || G->vr_fmt_top > 20.0f) &&
		     (c.you != You::parry || quick);
		say = bi::sprintf (QS ("foemelee: %s: %s from %.0f units, %s, ends %.0f ahead of you%s, %.0f the highest"),
		                   Str (PR_SetEngineString (c.name)),
		                   G->vr_fmt_begun ? QS ("begun") : QS ("NOT begun"),
		                   G->vr_fmt_d0,
		                   hit ? QS ("hits") : QS ("no hit"),
		                   ahead,
		                   floor ? QS ("") : QS (" IN THE AIR"),
		                   G->vr_fmt_top);
		if (c.act == foeai::lunge)
		{
			say = bi::sprintf (QS ("%s, %.0f units in %.2f s, %.0f of them in its stride"),
			                   say,
			                   G->vr_fmt_gone,
			                   G->vr_fmt_took,
			                   G->vr_fmt_held);
		}
	}
	if (!over)
	{
		return;
	}
	Say (say, ok);
	if (!g.ed ()->free)
	{
		qc::VR_AGT_Remove (g);
	}
	for (Ent& mate : G->vr_fmt_mate)
	{
		if (c.you == You::three && !mate.ed ()->free)
		{
			qc::VR_AGT_Remove (mate);
		}
	}
	G->vr_agt_grunt = G->world;
	G->vr_fmt_cs += 1.0f;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
