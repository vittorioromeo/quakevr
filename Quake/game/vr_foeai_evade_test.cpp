// vr_foeai_evade_test.cpp -- foeevade's test (vr_agrunt_test 320), hand-written C++. It ends on `agtest: test 320 over`.
//   320 evade: a grenade fresh from the gun at a grunt's feet (it runs, and rolls the last of it if it must), a rocket from
//       afar (it rolls across its way), a grenade among three grunts, one with its back to a wall, one behind a grunt that neither sees nor hears
//       it, a rocket at a grunt, at a knight, and from up close, your grenade and its own side's at an armed ogre: who
//       rolls, lunges or steps off it, how far, how hurt, on its feet again after it. On vrfoeslopes instead: rolls on
//       gentle slopes and hills, none on stairs or a steep one. scratch1: one case + 1.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_foeai.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_foeai_evade_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr_armedkinds.h"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kFoes = 3;
constexpr float kWarm = 0.9f; // s it is after you before the blast is on its way
constexpr float kWatch = 2.6f; // s watched then, at least
constexpr float kRan = 60.0f; // units it runs at least, off a long fuse

enum class Does : unsigned char
{
	stays,
	evades, // a roll or a lunge
	rolls,
	runs,
	noRoll, // (a lunge aside, or a run)
};

struct Case
{
	const char* name;
	int kind;
	float wid;
	int foes;
	float ahead; // where it stands, units ahead of you (0: with its back to the wall ahead)
	float rocket; // a rocket fired at it from so far; 0: a grenade
	float from; // a grenade so far in front of it (-: behind it)
	float fuse;
	bool monsters; // its own side's
	float health;
	Does does; // what it should do
	float hurt; // ... and be hurt by at most; at least, if it stays
	bool elite = false;
	float x = 0.0f; // vrfoeslopes: where you stand
	float y = 0.0f;
	float yaw = 90.0f; // ... and the way to it: 90 uphill from you, 270 downhill
};

const Case kCases[] = {
    {"a fresh grenade at its feet", 0, WID_SHOTGUN, 1, 340.0f, 0.0f, 50.0f, 2.5f, false, 400.0f, Does::runs, 60.0f},
    {"a rocket from afar", 0, WID_SHOTGUN, 1, 520.0f, 640.0f, 0.0f, 0.0f, false, 400.0f, Does::rolls, 60.0f},
    {"a grenade among three grunts", 0, WID_SHOTGUN, 3, 340.0f, 0.0f, 50.0f, 1.35f, false, 400.0f, Does::evades, 60.0f},
    {"a grenade, its back to a wall", 0, WID_NAILGUN, 1, 0.0f, 0.0f, 60.0f, 1.35f, false, 400.0f, Does::evades, 60.0f},
    {"a grenade behind it", 0, WID_SHOTGUN, 1, 340.0f, 0.0f, -70.0f, 1.2f, false, 400.0f, Does::stays, 40.0f},
    {"a rocket at a grunt", 0, WID_SHOTGUN, 1, 460.0f, 420.0f, 0.0f, 0.0f, false, 400.0f, Does::evades, 60.0f},
    {"a rocket at a knight", 2, WID_SWORD, 1, 0.0f, 600.0f, 0.0f, 0.0f, false, 400.0f, Does::evades, 60.0f},
    {"a rocket from up close", 0, WID_SHOTGUN, 1, 340.0f, 130.0f, 0.0f, 0.0f, false, 400.0f, Does::stays, 90.0f},
    {"your grenade at an ogre", 6, WID_SHOTGUN, 1, 340.0f, 0.0f, 85.0f, 1.3f, false, 200.0f, Does::evades, 75.0f},
    {"your grenade at a tough ogre", 6, WID_SHOTGUN, 1, 340.0f, 0.0f, 60.0f, 1.3f, false, 2000.0f, Does::stays, 40.0f},
    {"an ogre's grenade at an ogre", 6, WID_SHOTGUN, 1, 340.0f, 0.0f, 60.0f, 1.3f, true, 200.0f, Does::stays, 0.0f},
    {"a short fuse, an elite grunt", 0, WID_SHOTGUN, 1, 340.0f, 0.0f, 50.0f, 1.05f, false, 400.0f, Does::evades, 45.0f, true},
    {"a rocket from near, an elite grunt", 0, WID_SHOTGUN, 1, 460.0f, 260.0f, 0.0f, 0.0f, false, 400.0f, Does::evades, 60.0f, true},
};
// (the lanes: make_vrfoeslopes_map.py)
constexpr float kStairs8 = 128.0f, kStairs16 = 384.0f, kSlope10 = 896.0f, kSlope20 = 1152.0f, kSlope30 = 1408.0f,
                kHills = -160.0f;

bool OnSlopes ()
{
	QCPP_VM ();
	return QCPP_SEQ (G->mapname, QS ("vrfoeslopes"));
}

// Where one stands there, its box on the floor.
glm::vec3 OnFloor (glm::vec3 at, float half)
{
	QCPP_VM ();
	at.z = 200.0f;
	const glm::vec3 mins (-half, -half, -24.0f), maxs (half, half, 32.0f);
	bi::tracebox (at, mins, maxs, at - glm::vec3 (0.0f, 0.0f, 400.0f), 1.0f, G->world);
	return G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f);
}

constexpr int kGr = 0;
const Case kSlopes[] = {
    {"10 degrees, from below", kGr, WID_SHOTGUN, 1, 300.0f, 0.0f, 50.0f, 1.35f, false, 400.0f, Does::rolls, 60.0f, false, kSlope10, 0.0f, 90.0f},
    {"10 degrees, from above", kGr, WID_SHOTGUN, 1, 300.0f, 0.0f, 50.0f, 1.35f, false, 400.0f, Does::rolls, 60.0f, false, kSlope10, 560.0f, 270.0f},
    {"20 degrees, from below", kGr, WID_NAILGUN, 1, 300.0f, 0.0f, 50.0f, 1.35f, false, 400.0f, Does::rolls, 60.0f, false, kSlope20, -170.0f, 90.0f},
    {"20 degrees, from above", kGr, WID_SHOTGUN, 1, 300.0f, 0.0f, 50.0f, 1.35f, false, 400.0f, Does::rolls, 60.0f, false, kSlope20, 430.0f, 270.0f},
    {"over the hills", kGr, WID_SHOTGUN, 1, 300.0f, 0.0f, 50.0f, 1.35f, false, 400.0f, Does::rolls, 60.0f, false, kHills, 60.0f, 90.0f},
    {"30 degrees", kGr, WID_SHOTGUN, 1, 300.0f, 0.0f, 50.0f, 1.35f, false, 400.0f, Does::noRoll, 60.0f, false, kSlope30, -210.0f, 90.0f},
    {"the stairs of 8", kGr, WID_SHOTGUN, 1, 300.0f, 0.0f, 50.0f, 1.35f, false, 400.0f, Does::noRoll, 60.0f, false, kStairs8, -200.0f, 90.0f},
    {"the stairs of 16", kGr, WID_SHOTGUN, 1, 300.0f, 0.0f, 50.0f, 1.35f, false, 400.0f, Does::noRoll, 60.0f, false, kStairs16, -250.0f, 90.0f},
};

int Count ()
{
	return OnSlopes () ? (int)Q_COUNTOF (kSlopes) : (int)Q_COUNTOF (kCases);
}

const Case& Now ()
{
	QCPP_VM ();
	return OnSlopes () ? kSlopes[(int)G->vr_fet_cs] : kCases[(int)G->vr_fet_cs];
}

// What the test sets, and how it was.
cvar_t* const kSet[] = {
    &qvr::vr_foeai,
    &qvr::vr_foeai_evade,
    &qvr::vr_foeai_crouch,
    &qvr::vr_foeai_cover,
    &qvr::vr_foeai_cover_reload,
    &qvr::vr_foeai_lunge,
    &qvr::vr_foeai_weave,
    &qvr::vr_foeai_runby,
    &qvr::vr_foeai_leap,
    &qvr::vr_foeai_charge,
    &qvr::vr_enemy_shove,
};
constexpr float kTo[] = {1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
constexpr int kSets = sizeof kSet / sizeof kSet[0];

void Tune (const Str& name, float value)
{
	bi::tune_set (name, bi::sprintf (QS ("%g"), value));
}

void Begin (QG_VIEW* G, const Ent p)
{
	static_assert (kFoes == (int)Q_COUNTOF (G->vr_fet_foe) && kSets == (int)Q_COUNTOF (G->vr_fet_keep));
	G->vr_fet_home = E (p)->origin;
	G->vr_fet_yaw = 90.0f * qbi::rint (E (p)->angles.y / 90.0f);
	G->vr_fet_cs = 0.0f;
	G->vr_fet_bad = 0.0f;
	for (int i = 0; i < kSets; i++)
	{
		G->vr_fet_keep[i] = kSet[i]->value;
		Cvar_SetValueQuick (kSet[i], kTo[i]);
	}
	G->vr_fet_tuned = glm::vec3 (qvr::vr_foeai_evade_chance.value,
	                             qvr::vr_foeai_evade_ogre_chance.value,
	                             qvr::vr_foeai_evade_heard.value);
	Tune (QS ("vr_foeai_evade_chance"), 2.0f); // (each that may)
	Tune (QS ("vr_foeai_evade_ogre_chance"), 2.0f);
	Tune (QS ("vr_foeai_evade_heard"), 0.0f);
	G->vr_agt_step = 1.0f;
}

void Over (QG_VIEW* G)
{
	for (int i = 0; i < kSets; i++)
	{
		Cvar_SetValueQuick (kSet[i], G->vr_fet_keep[i]);
	}
	Tune (QS ("vr_foeai_evade_chance"), G->vr_fet_tuned.x);
	Tune (QS ("vr_foeai_evade_ogre_chance"), G->vr_fet_tuned.y);
	Tune (QS ("vr_foeai_evade_heard"), G->vr_fet_tuned.z);
	Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
}

void Place (QG_VIEW* G, const Ent p, const Case& c)
{
	const float a = G->vr_fet_yaw * 0.0174532925f;
	const glm::vec3 fw (qbi::cos (a), qbi::sin (a), 0.0f), side (-fw.y, fw.x, 0.0f);
	float ahead = c.ahead;
	if (ahead == 0.0f)
	{
		bi::traceline (G->vr_fet_home, G->vr_fet_home + fw * 2000.0f, 1.0f, p);
		ahead = qbi::vlen (G->trace_endpos - G->vr_fet_home) - 22.0f;
	}
	constexpr float aside[kFoes] = {0.0f, 75.0f, -75.0f};
	for (int i = 0; i < c.foes; i++)
	{
		const Ent was = G->self;
		const Ent g = bi::spawn ();
		G->self = g;
		glm::vec3 at = G->vr_fet_home + fw * ahead + side * aside[i];
		at = OnSlopes () ? OnFloor (at, 16.0f) : at;
		bi::setorigin (g, at);
		E (g)->angles = glm::vec3 (0.0f, bi::vectoyaw (G->vr_fet_home - at), 0.0f);
		E (g)->weapon = c.wid;
		qc::VR_AM_Spawn ((float)c.kind);
		G->self = was;
		if (c.elite)
		{
			qc::VR_Attr_Set (g, qk::VR_ATTR_ELITE, 1.0f);
		}
		qc::VR_AGT_Hunt (g);
		G->vr_fet_foe[i] = g;
		G->vr_fet_act[i] = 0.0f;
		G->vr_fet_far[i] = 0.0f;
		G->vr_fet_ran[i] = 0.0f;
		G->vr_fet_took[i] = 0.0f;
	}
}

void Send (QG_VIEW* G, const Ent p, const Case& c)
{
	const Ent g = G->vr_fet_foe[0];
	const float a = E (g)->angles.y * 0.0174532925f;
	const glm::vec3 fw (qbi::cos (a), qbi::sin (a), 0.0f);
	for (int i = 0; i < c.foes; i++)
	{
		E (G->vr_fet_foe[i])->health = c.health;
		G->vr_fet_from[i] = E (G->vr_fet_foe[i])->origin;
	}
	if (c.rocket > 0.0f)
	{
		glm::vec3 to = E (p)->origin - E (g)->origin;
		to.z = 0.0f;
		to = qbi::normalize (to);
		qc::VR_LaunchRocket (p, E (g)->origin + to * c.rocket, -to);
		return;
	}
	const Ent t = bi::spawn ();
	Ent by = p;
	if (c.monsters)
	{
		by = bi::spawn ();
		E (by)->flags = qk::FL_MONSTER;
		G->vr_fet_other = by;
	}
	E (t)->owner = by;
	E (t)->classname = QS ("grenade");
	E (t)->movetype = qk::MOVETYPE_BOUNCE;
	E (t)->solid = qk::SOLID_BBOX;
	E (t)->touch = game::Fn (fnum::GrenadeTouch);
	E (t)->think = game::Fn (fnum::GrenadeExplode);
	E (t)->nextthink = G->time + c.fuse;
	bi::setmodel (t, QS ("progs/grenade.mdl"));
	bi::setsize (t, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	const glm::vec3 lies = E (g)->origin + fw * c.from;
	bi::setorigin (t, (OnSlopes () ? OnFloor (lies, 2.0f) : lies) - glm::vec3 (0.0f, 0.0f, 16.0f));
	qc::VR_Grenade_Make (t, game::Fn (fnum::GrenadeExplode), c.fuse, 1.0f);
}

void Watch (QG_VIEW* G, const Case& c)
{
	for (int i = 0; i < c.foes; i++)
	{
		const Ent g = G->vr_fet_foe[i];
		if (g.ed ()->free || E (g)->health <= 0.0f)
		{
			continue;
		}
		glm::vec3 gone = E (g)->origin - G->vr_fet_from[i];
		gone.z = 0.0f;
		if (G->vr_fet_act[i] == 0.0f)
		{
			// (away from you: as it comes at you this is less than nothing)
			const float a = G->vr_fet_yaw * 0.0174532925f;
			G->vr_fet_ran[i] = qbi::max_ (G->vr_fet_ran[i], gone.x * qbi::cos (a) + gone.y * qbi::sin (a));
			if (E (g)->vr_fa_act == 0.0f)
			{
				continue;
			}
			G->vr_fet_act[i] = E (g)->vr_fa_act;
			G->vr_fet_from[i] = E (g)->origin;
			G->vr_fet_took[i] = G->time - G->vr_fet_t0;
		}
		else if (E (g)->vr_fa_act != 0.0f)
		{
			G->vr_fet_far[i] = qbi::max_ (G->vr_fet_far[i], qbi::vlen (gone));
		}
	}
}

void Judge (QG_VIEW* G, const Case& c)
{
	bool ok = true;
	Str say = bi::sprintf (QS ("evade: %s:"), Str (PR_SetEngineString (c.name)));
	for (int i = 0; i < c.foes; i++)
	{
		const Ent g = G->vr_fet_foe[i];
		const bool alive = !g.ed ()->free && E (g)->health > 0.0f;
		const float hurt = alive ? c.health - E (g)->health : c.health;
		const bool standing = alive && E (g)->vr_fa_act == 0.0f && E (g)->vr_fa_tuck_n < 0.05f;
		const bool rolled = G->vr_fet_act[i] == (float)foeai::roll;
		switch (c.does)
		{
			case Does::stays:
				ok &= G->vr_fet_act[i] == 0.0f && hurt >= c.hurt;
				break;
			case Does::evades:
				ok &= G->vr_fet_act[i] != 0.0f && standing && hurt <= c.hurt;
				break;
			case Does::rolls:
				ok &= rolled && standing && hurt <= c.hurt;
				break;
			case Does::noRoll:
				ok &= !rolled && standing && hurt <= c.hurt;
				break;
			case Does::runs:
				ok &= G->vr_fet_ran[i] >= kRan && standing && hurt <= c.hurt;
				break;
		}
		say = bi::sprintf (QS ("%s runs %.0f,"), say, G->vr_fet_ran[i]);
		say = bi::sprintf (QS ("%s %s %.0f after %.2f s, hurt by %.0f%s;"),
		                   say,
		                   rolled ? QS ("rolls") : (G->vr_fet_act[i] != 0.0f ? QS ("lunges") : QS ("stays")),
		                   G->vr_fet_far[i],
		                   G->vr_fet_took[i],
		                   hurt,
		                   standing ? QS ("")
		                            : bi::sprintf (QS (", not on its feet (act %g, tuck %.2f, down %g)"),
		                                           E (g)->vr_fa_act,
		                                           E (g)->vr_fa_tuck_n,
		                                           E (g)->vr_knockdown));
	}
	qc::VR_AGT_Check (say, ok ? 1.0f : 0.0f);
	G->vr_fet_bad += ok ? 0.0f : 1.0f;
}
} // namespace

namespace qc
{

void VR_AGEvade_Frame ()
{
	QCPP_VM ();
	const Ent p = G->vr_agt_player;
	E (p)->health = 500.0f;
	E (p)->velocity = glm::vec3 (0.0f, 0.0f, 0.0f);
	const int only = (int)::scratch1.value;
	if (G->vr_agt_step == 0.0f)
	{
		Begin (G, p);
		G->vr_fet_cs = only > 0 ? (float)(only - 1) : 0.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if ((int)G->vr_fet_cs >= Count () || (only > 0 && (int)G->vr_fet_cs >= only))
		{
			qc::VR_AGT_Check (bi::sprintf (QS ("evade: %g of %g cases failed"), G->vr_fet_bad, (float)Count ()),
			                  G->vr_fet_bad == 0.0f ? 1.0f : 0.0f);
			Over (G);
			return;
		}
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		if (OnSlopes ())
		{
			G->vr_fet_home = OnFloor (glm::vec3 (Now ().x, Now ().y, 0.0f), 16.0f);
			G->vr_fet_yaw = Now ().yaw;
		}
		bi::setorigin (p, G->vr_fet_home);
		Place (G, p, Now ());
		G->vr_fet_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	const Case& c = Now ();
	if (G->vr_agt_step == 2.0f)
	{
		if (G->time > G->vr_fet_t0 + kWarm)
		{
			Send (G, p, c);
			G->vr_fet_t0 = G->time;
			G->vr_agt_step = 3.0f;
		}
		return;
	}
	Watch (G, c);
	if (c.rocket > 0.0f && c.does == Does::stays && G->time < G->vr_fet_t0 + 0.15f)
	{
		// (held where it was aimed at: one step aside in its ordinary fight and the rocket goes by between its arm and its
		// body. What it does about the rocket is what is asked, and its act tells that)
		bi::setorigin (G->vr_fet_foe[0], G->vr_fet_from[0]);
	}
	if (G->time < G->vr_fet_t0 + qbi::max_ (kWatch, c.fuse + 1.3f))
	{
		return;
	}
	Judge (G, c);
	for (int i = 0; i < c.foes; i++)
	{
		if (!G->vr_fet_foe[i].ed ()->free)
		{
			qc::VR_AGT_Remove (G->vr_fet_foe[i]);
		}
	}
	if (c.monsters)
	{
		bi::remove (G->vr_fet_other);
	}
	G->vr_fet_cs += 1.0f;
	G->vr_agt_step = 1.0f;
}

} // namespace qc

#endif
