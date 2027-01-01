// vr_foeai_evade_test.cpp -- foeevade's test (vr_agrunt_test 320), hand-written C++. It ends on `agtest: test 320 over`.
//   320 evade: a grenade among three grunts, one with its back to a wall, one behind a grunt that neither sees nor hears
//       it, a rocket at a grunt, at a knight, and from up close, your grenade and its own side's at an armed ogre: who
//       rolls, lunges or steps off it, how far, how hurt, on its feet again after it.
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

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kFoes = 3;
constexpr float kWarm = 0.9f; // s it is after you before the blast is on its way
constexpr float kWatch = 2.6f; // s watched then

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
	bool evades; // what it should do
	float hurt; // ... and be hurt by at most (evades), at least (not)
};

const Case kCases[] = {
    {"a grenade among three grunts", 0, WID_SHOTGUN, 3, 340.0f, 0.0f, 50.0f, 1.35f, false, 400.0f, true, 60.0f},
    {"a grenade, its back to a wall", 0, WID_NAILGUN, 1, 0.0f, 0.0f, 60.0f, 1.35f, false, 400.0f, true, 60.0f},
    {"a grenade behind it", 0, WID_SHOTGUN, 1, 340.0f, 0.0f, -70.0f, 1.2f, false, 400.0f, false, 40.0f},
    {"a rocket at a grunt", 0, WID_SHOTGUN, 1, 460.0f, 420.0f, 0.0f, 0.0f, false, 400.0f, true, 60.0f},
    {"a rocket at a knight", 2, WID_SWORD, 1, 0.0f, 600.0f, 0.0f, 0.0f, false, 400.0f, true, 60.0f},
    {"a rocket from up close", 0, WID_SHOTGUN, 1, 340.0f, 130.0f, 0.0f, 0.0f, false, 400.0f, false, 90.0f},
    {"your grenade at an ogre", 6, WID_SHOTGUN, 1, 340.0f, 0.0f, 60.0f, 1.3f, false, 200.0f, true, 75.0f},
    {"your grenade at a tough ogre", 6, WID_SHOTGUN, 1, 340.0f, 0.0f, 60.0f, 1.3f, false, 2000.0f, false, 40.0f},
    {"an ogre's grenade at an ogre", 6, WID_SHOTGUN, 1, 340.0f, 0.0f, 60.0f, 1.3f, true, 200.0f, false, 0.0f},
};
constexpr int kCount = sizeof kCases / sizeof kCases[0];

struct Foe
{
	float act; // the manoeuvre it did
	glm::vec3 from;
	float far; // how far it took it
	float high; // the most it left the floor it stood on by
	float took; // s from the blast's start to its manoeuvre's
};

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

struct Evade
{
	int cs;
	int bad;
	float t0;
	float yaw;
	glm::vec3 home;
	Ent foe[kFoes] {};
	Foe did[kFoes];
	Ent other {}; // the ogre's friend that threw it
	float was[kSets];
	float tuned[3];
	char num[3][32]; // (the engine's string keeps the pointer)
	char say[512];
};
Evade run;

void Tune (int slot, const char* name, float value)
{
	snprintf (run.num[slot], sizeof run.num[slot], "%g", value);
	bi::tune_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (run.num[slot])));
}

void Begin (QG_VIEW* G, const Ent p)
{
	run.home = E (p)->origin;
	run.yaw = 90.0f * qbi::rint (E (p)->angles.y / 90.0f);
	run.bad = 0;
	for (int i = 0; i < kSets; i++)
	{
		run.was[i] = kSet[i]->value;
		Cvar_SetValueQuick (kSet[i], kTo[i]);
	}
	run.tuned[0] = qvr::vr_foeai_evade_chance.value;
	run.tuned[1] = qvr::vr_foeai_evade_ogre_chance.value;
	run.tuned[2] = qvr::vr_foeai_evade_heard.value;
	Tune (0, "vr_foeai_evade_chance", 2.0f); // (each that may)
	Tune (1, "vr_foeai_evade_ogre_chance", 2.0f);
	Tune (2, "vr_foeai_evade_heard", 0.0f);
	G->vr_agt_step = 1.0f;
}

void Over ()
{
	for (int i = 0; i < kSets; i++)
	{
		Cvar_SetValueQuick (kSet[i], run.was[i]);
	}
	Tune (0, "vr_foeai_evade_chance", run.tuned[0]);
	Tune (1, "vr_foeai_evade_ogre_chance", run.tuned[1]);
	Tune (2, "vr_foeai_evade_heard", run.tuned[2]);
	Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
	run.cs = 0;
}

void Place (QG_VIEW* G, const Ent p, const Case& c)
{
	const float a = run.yaw * 0.0174532925f;
	const glm::vec3 fw (qbi::cos (a), qbi::sin (a), 0.0f), side (-fw.y, fw.x, 0.0f);
	float ahead = c.ahead;
	if (ahead == 0.0f)
	{
		bi::traceline (run.home, run.home + fw * 2000.0f, 1.0f, p);
		ahead = qbi::vlen (G->trace_endpos - run.home) - 22.0f;
	}
	constexpr float aside[kFoes] = {0.0f, 75.0f, -75.0f};
	for (int i = 0; i < c.foes; i++)
	{
		const Ent was = G->self;
		const Ent g = bi::spawn ();
		G->self = g;
		const glm::vec3 at = run.home + fw * ahead + side * aside[i];
		bi::setorigin (g, at);
		E (g)->angles = glm::vec3 (0.0f, bi::vectoyaw (run.home - at), 0.0f);
		E (g)->weapon = c.wid;
		qc::VR_AM_Spawn ((float)c.kind);
		G->self = was;
		qc::VR_AGT_Hunt (g);
		run.foe[i] = g;
		run.did[i] = Foe {};
	}
}

void Send (QG_VIEW* G, const Ent p, const Case& c)
{
	const Ent g = run.foe[0];
	const float a = E (g)->angles.y * 0.0174532925f;
	const glm::vec3 fw (qbi::cos (a), qbi::sin (a), 0.0f);
	for (int i = 0; i < c.foes; i++)
	{
		E (run.foe[i])->health = c.health;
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
		run.other = by;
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
	bi::setorigin (t, E (g)->origin + fw * c.from - glm::vec3 (0.0f, 0.0f, 16.0f));
	qc::VR_Grenade_Make (t, game::Fn (fnum::GrenadeExplode), c.fuse, 1.0f);
}

void Watch (QG_VIEW* G, const Case& c)
{
	for (int i = 0; i < c.foes; i++)
	{
		const Ent g = run.foe[i];
		Foe& did = run.did[i];
		if (g.ed ()->free || E (g)->health <= 0.0f)
		{
			continue;
		}
		if (E (g)->vr_fa_act != 0.0f && did.act == 0.0f)
		{
			did.act = E (g)->vr_fa_act;
			did.from = E (g)->origin;
			did.took = G->time - run.t0;
		}
		if (E (g)->vr_fa_act != 0.0f)
		{
			const glm::vec3 gone = E (g)->origin - did.from;
			did.far = qbi::max_ (did.far, qbi::sqrt (gone.x * gone.x + gone.y * gone.y));
			did.high = qbi::max_ (did.high, qbi::fabs (gone.z));
		}
	}
}

void Judge (const Case& c)
{
	int evaded = 0, standing = 0;
	float most = 0.0f, least = 9999.0f;
	int n = 0;
	char each[256];
	each[0] = 0;
	for (int i = 0; i < c.foes; i++)
	{
		const Ent g = run.foe[i];
		const bool alive = !g.ed ()->free && E (g)->health > 0.0f;
		const float hurt = alive ? c.health - E (g)->health : c.health;
		const Foe& did = run.did[i];
		evaded += did.act != 0.0f ? 1 : 0;
		standing += alive && E (g)->vr_fa_act == 0.0f && E (g)->vr_fa_tuck_n < 0.05f ? 1 : 0;
		most = qbi::max_ (most, hurt);
		least = qbi::min_ (least, hurt);
		const char* const what = did.act == (float)foeai::roll ? "rolls" : did.act != 0.0f ? "lunges" : "stays";
		n += snprintf (each + n, sizeof each - n, "%s%s %.0f after %.2f s, hurt by %.0f", i ? "; " : "", what, did.far, did.took, hurt);
	}
	const bool ok = c.evades ? evaded == c.foes && standing == c.foes && most <= c.hurt : evaded == 0 && least >= c.hurt;
	snprintf (run.say, sizeof run.say, "evade: %s: %s", c.name, each);
	qc::VR_AGT_Check (Str (PR_SetEngineString (run.say)), ok ? 1.0f : 0.0f);
	run.bad += ok ? 0 : 1;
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
	if (G->vr_agt_step == 0.0f)
	{
		Begin (G, p);
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (run.cs >= kCount)
		{
			snprintf (run.say, sizeof run.say, "evade: %d of %d cases failed", run.bad, kCount);
			qc::VR_AGT_Check (Str (PR_SetEngineString (run.say)), run.bad == 0 ? 1.0f : 0.0f);
			Over ();
			return;
		}
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		bi::setorigin (p, run.home);
		Place (G, p, kCases[run.cs]);
		run.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	const Case& c = kCases[run.cs];
	if (G->vr_agt_step == 2.0f)
	{
		if (G->time > run.t0 + kWarm)
		{
			Send (G, p, c);
			run.t0 = G->time;
			G->vr_agt_step = 3.0f;
		}
		return;
	}
	Watch (G, c);
	if (G->time < run.t0 + kWatch)
	{
		return;
	}
	Judge (c);
	for (int i = 0; i < c.foes; i++)
	{
		if (!run.foe[i].ed ()->free)
		{
			qc::VR_AGT_Remove (run.foe[i]);
		}
	}
	if (c.monsters)
	{
		bi::remove (run.other);
	}
	run.cs++;
	G->vr_agt_step = 1.0f;
}

} // namespace qc

#endif
