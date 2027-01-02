// vr_foeai_charge_test.cpp -- the ogre's charge (vr_foeai_charge.cpp), vr_agrunt_test 325, hand-written C++. Ends on
// `agtest: test 325 over`.
//   325 ogrecharge: an armed ogre with a chainsaw, an axe, a shotgun and a chainsaw charges you from 300 units: you stand
//       there (one hit, hurt by its weapon, thrown back and to the side you are on), walk aside once it is off (no damage,
//       it runs past and stands spent), parry (stopped, staggered, you pushed a little), step aside with a wall behind you
//       (it reels), a grunt, a knight, both and a crate in its way (run aside unhurt, stumbling, and you are hit; sent
//       flying), you shoot it all the way (it comes on), another ogre in its way (no charge); and by its shots alone, no
//       chance at all: after three or four. On vrfoeslopes instead: up and down gentle slopes and over hills as on the
//       flat, never with stairs or a steep slope between. scratch1: one case + 1.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/combat.h"
#include "decls/vr_foeai.h"
#include "decls/vr.h"
#include "gview/vr_foeai_charge_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"

#ifdef QVR_TESTS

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
	gruntBetween, // (one of them or more)
	crateBetween,
	shoots,
	ogreBetween,
	afterShots,
	never, // (nothing in its way but the floor)
};

struct Case
{
	const char* name;
	float wid;
	float wid2; // in its other hand; 0 none
	Does does;
	float x {0.0f}; // vrfoeslopes: where you stand
	float y {0.0f};
	float yaw {90.0f}; // ... and the way to it: 90 uphill from you, 270 downhill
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
    {"chainsaw, a knight in its way", WID_CHAINSAW, WID_SWORD, gruntBetween},
    {"chainsaw, a crate in its way", WID_CHAINSAW, 0.0f, crateBetween},
    {"chainsaw, you shoot it", WID_CHAINSAW, 0.0f, shoots},
    {"axe, you shoot it", WID_AXE, 0.0f, shoots},
    {"chainsaw, an ogre in its way", WID_CHAINSAW, 0.0f, ogreBetween},
    {"grenades, then a charge", WID_CHAINSAW, WID_GRENADE_LAUNCHER, afterShots},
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

constexpr Case kSlopes[] = {
    {"down 10 degrees", WID_CHAINSAW, 0.0f, stands, kSlope10, 60.0f, 90.0f},
    {"up 10 degrees", WID_CHAINSAW, 0.0f, stands, kSlope10, 480.0f, 270.0f},
    {"down 20 degrees", WID_AXE, 0.0f, stands, kSlope20, 20.0f, 90.0f},
    {"up 20 degrees", WID_CHAINSAW, 0.0f, stands, kSlope20, 300.0f, 270.0f},
    {"over the hills", WID_CHAINSAW, 0.0f, stands, kHills, 100.0f, 90.0f},
    {"down the stairs of 8", WID_CHAINSAW, 0.0f, never, kStairs8, -30.0f, 90.0f},
    {"up the stairs of 8", WID_CHAINSAW, 0.0f, never, kStairs8, 230.0f, 270.0f},
    {"down the stairs of 16", WID_AXE, 0.0f, never, kStairs16, -60.0f, 90.0f},
    {"down 30 degrees", WID_CHAINSAW, 0.0f, never, kSlope30, -30.0f, 90.0f},
};

int Count ()
{
	return OnSlopes () ? (int)Q_COUNTOF (kSlopes) : (int)Q_COUNTOF (kCases);
}

const Case& Now ()
{
	QCPP_VM ();
	return OnSlopes () ? kSlopes[(int)G->vr_fcht_cs] : kCases[(int)G->vr_fcht_cs];
}

constexpr float kFrom = 430.0f; // units away it begins
constexpr float kWalk = 200.0f; // units a second you step aside at
constexpr float kReacts = 0.1f; // s after it is off you begin to
constexpr float kAfter = 1.6f; // s watched after its charge
constexpr float kLongest = 7.0f; // s a case may take
constexpr float kShotsLongest = 30.0f; // ... the one of its shots
constexpr float kNotFor = 4.0f; // s it doesn't charge, another in its way
constexpr float kShot = 24.0f; // your shots' damage
constexpr float kTough = 1000.0f; // its health, shot at

constexpr const char* kCvars[] =
    {"vr_foeai", "vr_foeai_charge", "vr_foeai_evade", "vr_foeai_crouch", "vr_foeai_cover", "vr_agrunt_preparry"};
constexpr float kCvarsSet[] = {1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f};
constexpr int kNumCvars = (int)(sizeof kCvars / sizeof kCvars[0]);

// Its state: G->vr_fcht_* (game_globals.h): .._cs the case; _goes when it set off, _ended when its manoeuvre was over, _from
// its distance as it began, _dmg your damage in its first hit, _back and _aside the furthest you were thrown, _reels when it
// staggered, _you and _atgo where you and it were as it set off, _ran how far it ran, _other how far what was in its way went.

glm::vec3 Flat (glm::vec3 v)
{
	v.z = 0.0f;
	return v;
}

void Begin (const Ent p, const Case& cs)
{
	QCPP_VM ();
	qc::VR_AGT_ClearWeapons ();
	qc::VR_AGPT_EmptyHand (p);
	bi::makevectors (glm::vec3 (0.0f, OnSlopes () ? cs.yaw : G->vr_fcht_yaw, 0.0f));
	const glm::vec3 fw = G->v_forward;
	glm::vec3 you = OnSlopes () ? OnFloor (glm::vec3 (cs.x, cs.y, 0.0f), 16.0f) : G->vr_fcht_home;
	if (cs.does == wallBehind)
	{
		bi::traceline (you, you - fw * 2000.0f, 1.0f, p);
		you = G->trace_endpos + fw * 30.0f;
	}
	bi::setorigin (p, you);
	p.set (&qfields::velocity, glm::vec3 (0.0f));
	p.set (&qfields::vr_fch_at, 0.0f);
	G->vr_fcht_you = you;
	bi::tune_set (QS ("vr_foeai_charge_chance"), cs.does == afterShots ? QS ("0") : QS ("4"));
	const glm::vec3 at = OnSlopes () ? OnFloor (you + fw * kFrom, 32.0f) : you + fw * kFrom;
	const Ent was = G->self;
	const Ent g = bi::spawn ();
	G->self = g;
	bi::setorigin (g, at);
	g.set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (you - at), 0.0f));
	g.set (&qfields::weapon, cs.wid);
	if (cs.wid2 != 0.0f && cs.does != gruntBetween)
	{
		g.set (&qfields::weapon2, cs.wid2);
	}
	qc::VR_AM_Spawn (armed::ogre);
	G->vr_fcht_thing = G->world;
	if (cs.does == shoots)
	{
		g.set (&qfields::health, kTough);
	}
	if (cs.does == gruntBetween || cs.does == crateBetween || cs.does == ogreBetween)
	{
		const Ent m = bi::spawn ();
		G->self = m;
		bi::setorigin (m, at - fw * 240.0f + glm::vec3 (0.0f, 0.0f, 2.0f));
		if (cs.does != crateBetween)
		{
			const bool knight = cs.wid2 == WID_SWORD;
			m.set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (you - at), 0.0f));
			m.set (&qfields::weapon, knight ? WID_SWORD : WID_SHOTGUN);
			qc::VR_AM_Spawn (cs.does == ogreBetween ? armed::ogre : knight ? 2.0f : 0.0f);
			m.set (&qfields::attack_finished, G->time + 60.0f); // (none of its own hits)
		}
		else
		{
			m.set (&qfields::classname, Str::engine ("vr_crate"));
			qc::vr_crate ();
		}
		G->vr_fcht_thing = m;
	}
	G->self = was;
	G->vr_agt_grunt = g;
	qc::VR_AGT_Hunt (g);
	G->vr_fcht_t0 = G->time;
	G->vr_fcht_goes = G->vr_fcht_ended = G->vr_fcht_from = G->vr_fcht_dmg = G->vr_fcht_back = G->vr_fcht_aside =
	    G->vr_fcht_reels = G->vr_fcht_ran = G->vr_fcht_other = 0.0f;
	G->vr_fcht_hits = 0;
	G->vr_fcht_stumbles = G->vr_fcht_shots = 0.0f;
	G->vr_fcht_dmg0 = G->vr_ag_player_dmg;
	G->vr_parry_test_force = cs.does == parries ? 2.0f : 0.0f;
}

void Verdict (const Case& cs)
{
	QCPP_VM ();
	const bool went = G->vr_fcht_goes > 0.0f && G->vr_fcht_ended > 0.0f;
	bool ok = went;
	switch (cs.does)
	{
		case stands:
			ok = ok && G->vr_fcht_hits == 1 && G->vr_fcht_dmg > 8.0f && G->vr_fcht_back > 50.0f &&
			     G->vr_fcht_aside > 20.0f && G->vr_fcht_reels == 0.0f;
			break;
		case walksAside:
			ok = ok && G->vr_fcht_hits == 0 && G->vr_fcht_reels == 0.0f && G->vr_fcht_ran > G->vr_fcht_from + 60.0f;
			break;
		case parries:
			ok = ok && G->vr_fcht_reels > 0.0f && G->vr_fcht_back > 8.0f && G->vr_fcht_back < 80.0f;
			break;
		case wallBehind:
			ok = ok && G->vr_fcht_hits == 0 && G->vr_fcht_reels > 0.0f;
			break;
		case gruntBetween:
			ok = ok && G->vr_fcht_other > 30.0f && G->vr_fcht_thing->health >= G->vr_fcht_health0 &&
			     G->vr_fcht_stumbles > 0.0f && G->vr_fcht_ran > 150.0f && G->vr_fcht_dmg > 30.0f &&
			     G->vr_fcht_reels == 0.0f;
			break;
		case shoots:
			ok = ok && G->vr_fcht_hits == 1 && G->vr_fcht_reels == 0.0f && G->vr_fcht_ran > 200.0f &&
			     G->vr_fcht_shots >= 5.0f && G->vr_agt_grunt->health < kTough - 50.0f;
			break;
		case ogreBetween:
		case never:
			ok = G->vr_fcht_from == 0.0f;
			break;
		case afterShots:
			ok = ok && G->vr_fcht_shots >= 3.0f && G->vr_fcht_shots <= 5.0f;
			break;
		case crateBetween:
			ok = ok && G->vr_fcht_other > 40.0f && G->vr_fcht_ran > 150.0f;
			break;
	}
	const Str when = bi::sprintf (QS ("from %.0f units, off after %.2f s, over after %.2f, ran %.0f"),
	                              G->vr_fcht_from,
	                              G->vr_fcht_goes > 0.0f ? G->vr_fcht_goes - G->vr_fcht_t0 : -1.0f,
	                              G->vr_fcht_ended > 0.0f ? G->vr_fcht_ended - G->vr_fcht_t0 : -1.0f,
	                              G->vr_fcht_ran);
	const Str you = bi::sprintf (QS ("%.0f hits, damage %.0f, you back %.0f aside %.0f; what was in its way went %.0f"),
	                             G->vr_fcht_hits,
	                             G->vr_fcht_dmg,
	                             G->vr_fcht_back,
	                             G->vr_fcht_aside,
	                             G->vr_fcht_other);
	qc::VR_AGT_Check (bi::sprintf (QS ("ogrecharge: %s: %s; %s%s; %s; %.0f shots"),
	                               Str::engine (cs.name),
	                               when,
	                               you,
	                               G->vr_fcht_stumbles > 0.0f && cs.does != shoots ? QS (", stumbling") : QS (""),
	                               G->vr_fcht_reels > 0.0f ? QS ("it reels") : QS ("it stands"),
	                               G->vr_fcht_shots),
	                  ok ? 1.0f : 0.0f);
	G->vr_fcht_bad += ok ? 0.0f : 1.0f;
}

void Settings (bool on)
{
	QCPP_VM ();
	for (int i = 0; i < kNumCvars; i++)
	{
		if (on)
		{
			G->vr_fcht_was[i] = Cvar_VariableValue (kCvars[i]);
		}
		Cvar_SetValue (kCvars[i], on ? kCvarsSet[i] : G->vr_fcht_was[i]);
	}
	if (on)
	{
		G->vr_fcht_chance = qvr::vr_foeai_charge_chance.value;
		G->vr_fcht_blasts = qvr::vr_blastkind_ogre_grenade.value;
	}
	Cvar_SetValue ("vr_blastkind_ogre_grenade", on ? 0.0f : G->vr_fcht_blasts); // (no holes in the floor round you)
	bi::tune_set (QS ("vr_foeai_charge_chance"), on ? QS ("4") : bi::sprintf (QS ("%g"), G->vr_fcht_chance));
}
} // namespace

namespace qc
{

void VR_AGCharge_Frame ()
{
	QCPP_VM ();
	const Ent p = G->vr_agt_player;
	p.set (&qfields::health, 100.0f);
	const int only = (int)::scratch1.value;
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_fcht_cs == 0)
		{
			G->vr_fcht_home = p->origin;
			G->vr_fcht_yaw = 90.0f * qbi::rint (p->angles.y / 90.0f);
			G->vr_fcht_bad = 0;
			G->vr_fcht_cs = only > 0 ? only - 1 : 0;
			Settings (true);
		}
		if (G->vr_fcht_cs >= Count () || (only > 0 && G->vr_fcht_cs >= only))
		{
			qc::VR_AGT_Check (bi::sprintf (QS ("ogrecharge: %.0f cases failed"), G->vr_fcht_bad),
			                  G->vr_fcht_bad == 0.0f ? 1.0f : 0.0f);
			Settings (false);
			G->vr_parry_test_force = 0.0f;
			bi::setorigin (p, G->vr_fcht_home);
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			G->vr_fcht_cs = 0;
			return;
		}
		Begin (p, Now ());
		G->vr_agt_step = 1.0f;
		return;
	}
	const Case& cs = Now ();
	const Ent g = G->vr_agt_grunt;
	const bool charging = g->vr_fa_act == (float)foeai::charge;
	if (cs.does == afterShots && G->vr_fcht_from == 0.0f)
	{
		G->vr_fcht_shots = qbi::max_ (G->vr_fcht_shots, g->vr_fch_shots);
	}
	if (G->vr_fcht_from == 0.0f && cs.does == afterShots)
	{
		bi::setorigin (p, G->vr_fcht_you); // (its grenades throw you about)
	}
	if ((cs.does == ogreBetween || cs.does == gruntBetween) && !G->vr_fcht_thing.ed ()->free)
	{
		// (it keeps in its way until it is nearly there)
		const glm::vec3 to = qbi::normalize (Flat (p->origin - g->origin));
		const glm::vec3 at = glm::vec3 (0.0f, 0.0f, G->vr_fcht_thing->origin.z) + Flat (p->origin) - to * 140.0f;
		if (cs.does == ogreBetween ||
		    (G->vr_fcht_hits == 0.0f && G->vr_fcht_stumbles == 0.0f && qdot (at - g->origin, to) > 130.0f))
		{
			bi::setorigin (G->vr_fcht_thing, at);
		}
	}

	if (cs.does == shoots && charging && G->time >= G->vr_fcht_t0 + G->vr_fcht_stumbles)
	{
		// (every 0.15 s, from its wind-up on)
		G->vr_fcht_stumbles = G->time - G->vr_fcht_t0 + 0.15f;
		G->vr_fcht_shots++;
		qc::T_Damage (g, p, p, kShot);
	}
	if (G->vr_fcht_thing != G->world && !G->vr_fcht_thing.ed ()->free &&
	    (G->vr_fcht_thing->vr_kd_stagger != 0.0f || G->vr_fcht_thing->vr_parry_stagger_until > G->time))
	{
		G->vr_fcht_stumbles = 1.0f;
	}
	if (charging && G->vr_fcht_from == 0.0f)
	{
		G->vr_fcht_from = qbi::vlen (Flat (p->origin - g->origin));
		G->vr_fcht_other0 = G->vr_fcht_thing->origin;
		G->vr_fcht_health0 = G->vr_fcht_thing->health;
	}
	if (charging && G->vr_fcht_goes == 0.0f && g->vr_fch_phase >= 1.0f)
	{
		G->vr_fcht_goes = G->time;
		G->vr_fcht_atgo = g->origin;
		G->vr_fcht_way = g->vr_fa_way;
		G->vr_fcht_you = p->origin;
	}
	if (G->vr_fcht_goes > 0.0f)
	{
		const glm::vec3 left (-G->vr_fcht_way.y, G->vr_fcht_way.x, 0.0f);
		const glm::vec3 moved = p->origin - G->vr_fcht_you;
		G->vr_fcht_back = qbi::max_ (G->vr_fcht_back, qdot (moved, G->vr_fcht_way));
		G->vr_fcht_aside = qbi::max_ (G->vr_fcht_aside, qbi::fabs (qdot (moved, left)));
		if (G->vr_fcht_ended == 0.0f)
		{
			G->vr_fcht_ran = qbi::max_ (G->vr_fcht_ran, qdot (g->origin - G->vr_fcht_atgo, G->vr_fcht_way));
			if ((cs.does == walksAside || cs.does == wallBehind) && G->time > G->vr_fcht_goes + kReacts &&
			    G->vr_fcht_aside < 90.0f)
			{
				p.set (&qfields::velocity, left * kWalk);
			}
		}
		if (G->vr_fcht_thing != G->world && !G->vr_fcht_thing.ed ()->free)
		{
			G->vr_fcht_other = qbi::max_ (G->vr_fcht_other, qbi::vlen (Flat (G->vr_fcht_thing->origin - G->vr_fcht_other0)));
		}
		else if (cs.does == crateBetween)
		{
			G->vr_fcht_other = 999.0f; // (broken to pieces)
		}
		if (g->vr_kd_stagger != 0.0f || g->vr_knockdown != 0.0f || g->vr_parry_stagger_until > G->time)
		{
			G->vr_fcht_reels = G->vr_fcht_reels > 0.0f ? G->vr_fcht_reels : G->time;
		}
	}
	else
	{
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, p->velocity.z));
	}
	// (its hits, not the shots it may fire before it charges)
	if (G->vr_ag_player_dmg > G->vr_fcht_dmg0 && G->vr_fcht_goes > 0.0f && G->vr_fcht_ended == 0.0f)
	{
		G->vr_fcht_hits++;
		G->vr_fcht_dmg = qbi::max_ (G->vr_fcht_dmg, G->vr_ag_player_dmg - G->vr_fcht_dmg0);
	}
	G->vr_fcht_dmg0 = G->vr_ag_player_dmg;
	if (G->vr_fcht_goes > 0.0f && !charging && G->vr_fcht_ended == 0.0f)
	{
		G->vr_fcht_ended = G->time;
	}
	const float longest = cs.does == afterShots                        ? kShotsLongest
	                      : cs.does == ogreBetween || cs.does == never ? kNotFor
	                                                                   : kLongest;
	if ((G->vr_fcht_ended == 0.0f || G->time < G->vr_fcht_ended + kAfter) && G->time < G->vr_fcht_t0 + longest)
	{
		return;
	}
	Verdict (cs);
	if (G->vr_fcht_thing != G->world && !G->vr_fcht_thing.ed ()->free)
	{
		cs.does != crateBetween ? qc::VR_AGT_Remove (G->vr_fcht_thing) : bi::remove (G->vr_fcht_thing);
	}
	qc::VR_AGT_Remove (g);
	G->vr_fcht_cs++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif // QVR_TESTS
