// vr_foeai_charge_test.cpp -- the ogre's charge (vr_foeai_charge.cpp), vr_agrunt_test 325, hand-written C++. Ends on
// `agtest: test 325 over`.
//   325 ogrecharge: an armed ogre with a chainsaw, an axe, a shotgun and a chainsaw charges you from 300 units: you stand
//       there (one hit, hurt by its weapon, thrown back and to the side you are on), walk aside once it is off (no damage,
//       it runs past and stands spent), parry (stopped, staggered, you pushed a little), step aside with a wall behind you
//       (it reels), a grunt and a crate in its way (shoved aside unhurt; sent flying). scratch1: one case + 1.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_foeai.h"
#include "decls/vr.h"
#include "gview/vr_foeai_charge_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

enum Does : int
{
	stands,
	walksAside,
	parries,
	wallBehind,
	gruntBetween,
	crateBetween,
};

struct Case
{
	const char* name;
	float wid;
	float wid2; // in its other hand; 0 none
	Does does;
};

constexpr Case kCases[] = {
    {"chainsaw, you stand there", WID_CHAINSAW, 0.0f, stands},
    {"axe, you stand there", WID_AXE, 0.0f, stands},
    {"shotgun and chainsaw, you stand there", WID_CHAINSAW, WID_SHOTGUN, stands},
    {"chainsaw, you walk aside", WID_CHAINSAW, 0.0f, walksAside},
    {"axe, you walk aside", WID_AXE, 0.0f, walksAside},
    {"chainsaw, parried", WID_CHAINSAW, 0.0f, parries},
    {"axe, parried", WID_AXE, 0.0f, parries},
    {"chainsaw, a wall behind you", WID_CHAINSAW, 0.0f, wallBehind},
    {"chainsaw, a grunt in its way", WID_CHAINSAW, 0.0f, gruntBetween},
    {"chainsaw, a crate in its way", WID_CHAINSAW, 0.0f, crateBetween},
};
constexpr int kNum = (int)(sizeof kCases / sizeof kCases[0]);
constexpr float kFrom = 430.0f; // units away it begins
constexpr float kWalk = 200.0f; // units a second you step aside at
constexpr float kReacts = 0.1f; // s after it is off you begin to
constexpr float kAfter = 1.6f; // s watched after its charge
constexpr float kLongest = 7.0f; // s a case may take

constexpr const char* kCvars[] =
    {"vr_foeai", "vr_foeai_charge", "vr_foeai_evade", "vr_foeai_crouch", "vr_foeai_cover", "vr_agrunt_preparry"};
constexpr float kCvarsSet[] = {1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f};
constexpr int kNumCvars = (int)(sizeof kCvars / sizeof kCvars[0]);

struct ChargeRun
{
	int cs;
	int bad;
	glm::vec3 home;
	float yaw; // the way it comes from, seen by you
	float was[kNumCvars];
	float chance;
	float t0;
	float goes; // when it set off; 0 not yet
	float ended; // when its manoeuvre was over
	float from; // ... its distance as it began
	float dmg0;
	float dmg; // ... your damage in its first hit
	int hits;
	float back; // the furthest you were thrown back, and aside
	float aside;
	float reels; // it staggered: when
	glm::vec3 you; // where you were as it set off
	glm::vec3 atGo; // where it was
	glm::vec3 way;
	float ran; // the units it ran
	float other; // how far the thing in its way went
	glm::vec3 other0;
	float health0;
	Ent thing {};
	char say[400];
};
ChargeRun chargeRun;

glm::vec3 Flat (glm::vec3 v)
{
	v.z = 0.0f;
	return v;
}

void Begin (QG_VIEW* const G, const Ent p, const Case& cs)
{
	ChargeRun& run = chargeRun;
	qc::VR_AGT_ClearWeapons ();
	qc::VR_AGPT_EmptyHand (p);
	bi::makevectors (glm::vec3 (0.0f, run.yaw, 0.0f));
	const glm::vec3 fw = G->v_forward;
	glm::vec3 you = run.home;
	if (cs.does == wallBehind)
	{
		bi::traceline (you, you - fw * 2000.0f, 1.0f, p);
		you = G->trace_endpos + fw * 30.0f;
	}
	bi::setorigin (p, you);
	p.set (&qfields::velocity, glm::vec3 (0.0f));
	p.set (&qfields::vr_fc_at, 0.0f);
	run.you = you;
	const glm::vec3 at = you + fw * kFrom;
	const Ent was = G->self;
	const Ent g = bi::spawn ();
	G->self = g;
	bi::setorigin (g, at);
	g.set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (you - at), 0.0f));
	g.set (&qfields::weapon, cs.wid);
	if (cs.wid2 != 0.0f)
	{
		g.set (&qfields::weapon2, cs.wid2);
	}
	qc::VR_AM_Spawn (armed::ogre);
	run.thing = G->world;
	if (cs.does == gruntBetween || cs.does == crateBetween)
	{
		const Ent m = bi::spawn ();
		G->self = m;
		bi::setorigin (m, at - fw * 240.0f + glm::vec3 (0.0f, 0.0f, 2.0f));
		if (cs.does == gruntBetween)
		{
			m.set (&qfields::weapon, WID_SHOTGUN);
			qc::VR_AM_Spawn (0.0f);
		}
		else
		{
			m.set (&qfields::classname, Str::engine ("vr_crate"));
			qc::vr_crate ();
		}
		run.thing = m;
	}
	G->self = was;
	G->vr_agt_grunt = g;
	qc::VR_AGT_Hunt (g);
	run.t0 = G->time;
	run.goes = run.ended = run.from = run.dmg = run.back = run.aside = run.reels = run.ran = run.other = 0.0f;
	run.hits = 0;
	run.dmg0 = G->vr_ag_player_dmg;
	G->vr_parry_test_force = cs.does == parries ? 2.0f : 0.0f;
}

void Verdict (const Case& cs)
{
	ChargeRun& run = chargeRun;
	const bool went = run.goes > 0.0f && run.ended > 0.0f;
	bool ok = went;
	switch (cs.does)
	{
		case stands:
			ok = ok && run.hits == 1 && run.dmg > 8.0f && run.back > 50.0f && run.aside > 20.0f && run.reels == 0.0f;
			break;
		case walksAside:
			ok = ok && run.hits == 0 && run.reels == 0.0f && run.ran > run.from + 60.0f;
			break;
		case parries:
			ok = ok && run.reels > 0.0f && run.back > 8.0f && run.back < 80.0f;
			break;
		case wallBehind:
			ok = ok && run.hits == 0 && run.reels > 0.0f;
			break;
		case gruntBetween:
			ok = ok && run.other > 30.0f && run.thing->health >= run.health0 && run.ran > 150.0f;
			break;
		case crateBetween:
			ok = ok && run.other > 40.0f && run.ran > 150.0f;
			break;
	}
	snprintf (run.say,
	          sizeof run.say,
	          "ogrecharge: %s: from %.0f units, off after %.2f s, over after %.2f, ran %.0f; %d hits, damage %.0f, you back %.0f aside %.0f; "
	          "%s; what was in its way went %.0f",
	          cs.name,
	          run.from,
	          run.goes > 0.0f ? run.goes - run.t0 : -1.0f,
	          run.ended > 0.0f ? run.ended - run.t0 : -1.0f,
	          run.ran,
	          run.hits,
	          run.dmg,
	          run.back,
	          run.aside,
	          run.reels > 0.0f ? "it reels" : "it stands",
	          run.other);
	qc::VR_AGT_Check (Str (PR_SetEngineString (run.say)), ok ? 1.0f : 0.0f);
	run.bad += ok ? 0 : 1;
}

void Settings (bool on)
{
	ChargeRun& run = chargeRun;
	for (int i = 0; i < kNumCvars; i++)
	{
		if (on)
		{
			run.was[i] = Cvar_VariableValue (kCvars[i]);
		}
		Cvar_SetValue (kCvars[i], on ? kCvarsSet[i] : run.was[i]);
	}
	if (on)
	{
		run.chance = qvr::vr_foeai_charge_chance.value;
	}
	bi::tune_set (QS ("vr_foeai_charge_chance"), on ? QS ("4") : bi::sprintf (QS ("%g"), run.chance));
}
} // namespace

namespace qc
{

void VR_AGCharge_Frame ()
{
	QCPP_VM ();
	ChargeRun& run = chargeRun;
	const Ent p = G->vr_agt_player;
	p.set (&qfields::health, 100.0f);
	const int only = (int)::scratch1.value;
	if (G->vr_agt_step == 0.0f)
	{
		if (run.cs == 0)
		{
			run.home = p->origin;
			run.yaw = 90.0f * qbi::rint (p->angles.y / 90.0f);
			run.bad = 0;
			run.cs = only > 0 ? only - 1 : 0;
			Settings (true);
		}
		if (run.cs >= kNum || (only > 0 && run.cs >= only))
		{
			snprintf (run.say, sizeof run.say, "ogrecharge: %d cases failed", run.bad);
			qc::VR_AGT_Check (Str (PR_SetEngineString (run.say)), run.bad == 0 ? 1.0f : 0.0f);
			Settings (false);
			G->vr_parry_test_force = 0.0f;
			bi::setorigin (p, run.home);
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			run.cs = 0;
			return;
		}
		Begin (G, p, kCases[run.cs]);
		G->vr_agt_step = 1.0f;
		return;
	}
	const Case& cs = kCases[run.cs];
	const Ent g = G->vr_agt_grunt;
	const bool charging = g->vr_fa_act == (float)foeai::charge;
	if (charging && run.from == 0.0f)
	{
		run.from = qbi::vlen (Flat (p->origin - g->origin));
		run.other0 = run.thing->origin;
		run.health0 = run.thing->health;
	}
	if (charging && run.goes == 0.0f && g->vr_fc_phase >= 1.0f)
	{
		run.goes = G->time;
		run.atGo = g->origin;
		run.way = g->vr_fa_way;
		run.you = p->origin;
	}
	if (run.goes > 0.0f)
	{
		const glm::vec3 left (-run.way.y, run.way.x, 0.0f);
		const glm::vec3 moved = p->origin - run.you;
		run.back = qbi::max_ (run.back, qdot (moved, run.way));
		run.aside = qbi::max_ (run.aside, qbi::fabs (qdot (moved, left)));
		if (run.ended == 0.0f)
		{
			run.ran = qbi::max_ (run.ran, qdot (g->origin - run.atGo, run.way));
			if ((cs.does == walksAside || cs.does == wallBehind) && G->time > run.goes + kReacts && run.aside < 90.0f)
			{
				p.set (&qfields::velocity, left * kWalk);
			}
		}
		if (run.thing != G->world && !run.thing.ed ()->free)
		{
			run.other = qbi::max_ (run.other, qbi::vlen (Flat (run.thing->origin - run.other0)));
		}
		else if (cs.does == crateBetween)
		{
			run.other = 999.0f; // (broken to pieces)
		}
		if (g->vr_kd_stagger != 0.0f || g->vr_knockdown != 0.0f || g->vr_parry_stagger_until > G->time)
		{
			run.reels = run.reels > 0.0f ? run.reels : G->time;
		}
	}
	else
	{
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, p->velocity.z));
	}
	if (G->vr_ag_player_dmg > run.dmg0 && run.ended == 0.0f)
	{
		run.hits++;
		run.dmg = run.hits == 1 ? G->vr_ag_player_dmg - run.dmg0 : run.dmg;
	}
	run.dmg0 = G->vr_ag_player_dmg;
	if (run.goes > 0.0f && !charging && run.ended == 0.0f)
	{
		run.ended = G->time;
	}
	if ((run.ended == 0.0f || G->time < run.ended + kAfter) && G->time < run.t0 + kLongest)
	{
		return;
	}
	Verdict (cs);
	if (run.thing != G->world && !run.thing.ed ()->free)
	{
		cs.does == gruntBetween ? qc::VR_AGT_Remove (run.thing) : bi::remove (run.thing);
	}
	qc::VR_AGT_Remove (g);
	run.cs++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif // QVR_TESTS
