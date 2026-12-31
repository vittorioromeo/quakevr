// vr_itemrespawn_test.cpp -- vr_pickup_test 32: a taken item comes back where the map put it, as it was (issue 95), on
// a map's own items (e2m1 has every kind; Misc/quakevr/item_respawn_test.sh runs it in co-op, in deathmatch and alone).
//   1. Each item is taken the way a player can lose track of its place: a box knocked away by an explosion, one pulled by
//      the force grab, one carried in a hand, one just touched; armour and the biosuit into a holster; the powerups by touch.
//      Each is back at its place and angles, with the movement, solidity, thinking and owner it had.
//   2. The boxes, lifted, fall back down: they have their physics.
//   3. Taken again, all come back again. In co-op their targets fired once.
//   4. The Megahealth's rot goes on after the item is back, and ends.
//   5. A box on a lift comes back on the lift where the lift is now, and one whose place a lift fills waits for it.
//   6. Co-op: each rule alone brings back its own kind (cooprules::respawnDelay), and with the rules off all stay gone.
//   7. Deathmatch: Dwell's Haste comes back seen, its targets fired once a taking; Rogue's random power-up comes back
//      with the model of the kind it is now. (Rogue's only where its data is installed.)
// The host's rules it changes are put back at its end. Ends on "itemrespawn: N passed, M failed".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/items.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/dwell.h"
#include "decls/rogue.h"
#include "gview/vr_itemrespawn_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_test.h"
#include "vr_coop_rules.h"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "console.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
using game::check;
using game::Ent;
using game::Str;
namespace bi = game::bi;

enum class Take
{
	touched,
	knocked, // by an explosion, then touched
	pulled, // caught by the force grab, into a holster
	carried, // in a hand, into a holster
	object // armour, the biosuit: carried, into its holster
};

// an item of the map, and how it was before anyone took it
struct Case
{
	Ent item {};
	const char* what = "";
	Take take = Take::touched;
	bool box = false;
	glm::vec3 home {}, angles {};
	glm::vec3 size {};
	float solid = 0.0f, movetype = 0.0f, rigid = 0.0f;
	game::Fn think {}, handtouch {};
};

// the test's state (not saved: a test's run)
struct RespawnState
{
	static constexpr int maxCases = 16;
	Case cases[maxCases] {};
	int count = 0;
	int step = 0;
	float at = 0.0f; // the next step's time
	Ent lift {}, liftBox {};
	glm::vec3 liftHome {}, liftWas {};
	Case mega {};
	float megaHealth = 0.0f;
	Ent haste {}, random {};
	float ruleWas[16] {};
	char text[320] {};
};
RespawnState rs;

constexpr float back = 2.5f; // past the shortest wait (1 s), the item settled
constexpr float lifted = 40.0f;

void setRule (const char* name, float value)
{
	char text[32];
	q_snprintf (text, sizeof text, "%g", value);
	bi::cvar_set (Str::engine (name), Str::engine (text));
}

constexpr const char* rules[] = {"vr_mp_respawn_health",
                                 "vr_mp_respawn_ammo",
                                 "vr_mp_respawn_armor",
                                 "vr_mp_respawn_mega",
                                 "vr_mp_respawn_quad",
                                 "vr_mp_respawn_pent",
                                 "vr_mp_respawn_powerups"};
constexpr const char* delays[] = {"vr_mp_health_delay", "vr_mp_ammo_delay", "vr_mp_armor_delay", "vr_mp_powerup_delay"};

void setRules (float on)
{
	for (const char* rule : rules)
		setRule (rule, on);
	for (const char* delay : delays)
		setRule (delay, 1.0f);
}

// the host's own values, kept while the test runs
void keepRules (bool putBack)
{
	int n = 0;
	const auto one = [&n, putBack] (const char* name)
	{
		if (putBack)
			setRule (name, rs.ruleWas[n]);
		else
			rs.ruleWas[n] = bi::setting (name);
		++n;
	};
	for (const char* rule : rules)
		one (rule);
	for (const char* delay : delays)
		one (delay);
}

bool coopRules ()
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	return g.coop != 0.0f && g.deathmatch == 0.0f;
}

bool gone (Ent e)
{
	return e->model == Str {};
}

// room over a box to lift it, nothing near it to disturb the test
bool roomOver (Ent e, Ent p)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const glm::vec3 mid = (e->absmin + e->absmax) * 0.5f;
	if (qbi::vlen (mid - p->origin) < 200.0f)
		return false;
	bi::traceline (mid, mid + glm::vec3 (0.0f, 0.0f, lifted + 24.0f), 1.0f, e);
	if (g.trace_startsolid != 0.0f || g.trace_fraction < 1.0f)
		return false;
	bi::traceline (mid, mid - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, e);
	return g.trace_fraction < 1.0f && g.trace_ent == g.world; // (on the level itself, not a lift)
}

// as the map placed it: the physics has not turned or moved it since
bool undisturbed (Ent e)
{
	return qbi::vlen (e->angles) < 1.0f &&
	       (e->oldorigin == glm::vec3 (0.0f) || qbi::vlen (e->origin - e->oldorigin) < 1.0f);
}

void add (Ent e, const char* what, Take take, bool box)
{
	if (rs.count == RespawnState::maxCases)
		return;
	Case& c = rs.cases[rs.count++];
	c = {e, what, take, box, e->origin, e->angles, e->maxs - e->mins, e->solid, e->movetype, e->vr_rigid, e->think, e->handtouch};
	e.set (&qfields::target, Str::engine ("vr_itt_target"));
	e.set (&qfields::killtarget, Str {});
}

// the first item of the map of this class nobody has claimed yet (world: none)
Ent claim (const char* classname, Ent p, bool mega, bool box)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	for (Ent e = bi::find (g.world, fld::classname, Str::engine (classname)); e != g.world;
	     e = bi::find (e, fld::classname, Str::engine (classname)))
	{
		if (gone (e) || (e->healtype == 2.0f) != mega || (box && (!roomOver (e, p) || !undisturbed (e))))
			continue;
		bool used = false;
		for (int i = 0; i < rs.count; ++i)
			used = used || rs.cases[i].item == e;
		if (!used)
			return e;
	}
	return g.world;
}

void addKind (const char* classname, Ent p, const char* what, Take take, bool box, bool mega = false)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const Ent e = claim (classname, p, mega, box);
	if (e != g.world)
		add (e, what, take, box);
}

void needsAll (Ent p)
{
	p.set (&qfields::health, 50.0f);
	p.set (&qfields::ammo_shells, 0.0f);
	p.set (&qfields::ammo_nails, 0.0f);
	p.set (&qfields::ammo_rockets, 0.0f);
	p.set (&qfields::ammo_cells, 0.0f);
	p.set (&qfields::armortype, 0.0f);
	p.set (&qfields::armorvalue, 0.0f);
}

void takeCase (Ent p, const Case& c)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const Ent e = c.item;
	needsAll (p);
	// (alone and in deathmatch the item's own wait brings it back)
	if (!coopRules ())
		e.set (&qfields::wait, 1.0f);
	const game::SelfScope scope (p);
	switch (c.take)
	{
		case Take::touched:
			qc::VR_ITT_Touch (p, e);
			break;
		case Take::knocked:
			e.set (&qfields::angles, glm::vec3 (35.0f, 77.0f, 10.0f));
			e.set (&qfields::velocity, glm::vec3 (120.0f, -60.0f, 200.0f));
			e.set (&qfields::vr_spin, glm::vec3 (90.0f, 45.0f, 0.0f));
			bi::setorigin (e, p->origin + glm::vec3 (0.0f, 0.0f, 60.0f));
			qc::VR_ITT_Touch (p, e);
			break;
		case Take::pulled:
			qc::VR_Forcegrab_Launch (p, e, qk::cVR_MainHand);
			qc::VR_Forcegrab_Catch (e, p, qk::cVR_MainHand);
			q_snprintf (rs.text, sizeof rs.text, "%s: the force grab's catch puts it in the hand", c.what);
			check (e->carry_player == p, rs.text);
			qc::VR_Carry_Take (qk::cVR_MainHand, e);
			break;
		case Take::carried:
			qc::VR_Carry_Start (p, qk::cVR_OffHand, e);
			qc::VR_Carry_Take (qk::cVR_OffHand, e);
			break;
		case Take::object:
			qc::VR_Carry_Start (p, qk::cVR_OffHand, e);
			qc::VR_PickupObj_Holster (qk::cVR_OffHand, e);
			break;
	}
	q_snprintf (rs.text, sizeof rs.text, "%s: taken", c.what);
	check (gone (e) && e->solid == qk::SOLID_NOT && e->carry_player == g.world, rs.text);
}

void takeAll (Ent p)
{
	for (int i = 0; i < rs.count; ++i)
		takeCase (p, rs.cases[i]);
}

// back where the map put it, as it was
void checkBack (const Case& c, glm::vec3 home, const char* when)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const Ent e = c.item;
	const bool there = !gone (e);
	q_snprintf (rs.text, sizeof rs.text, "%s: %s: %s", c.what, when, there ? "back" : "still gone");
	check (there, rs.text);
	if (!there)
		return;
	const float off = qbi::vlen (e->origin - home);
	q_snprintf (rs.text,
	            sizeof rs.text,
	            "%s: ... %.1f units off its place (%.0f %.0f %.0f, its place %.0f %.0f %.0f)",
	            c.what,
	            off,
	            e->origin.x,
	            e->origin.y,
	            e->origin.z,
	            home.x,
	            home.y,
	            home.z);
	check (off < 3.0f, rs.text);
	// (a floating pickup turns about its axis)
	const glm::vec3 turn = e->angles - c.angles;
	const bool turns = c.movetype == qk::MOVETYPE_NONE;
	q_snprintf (rs.text,
	            sizeof rs.text,
	            "%s: ... at its angles (%.0f %.0f %.0f, were %.0f %.0f %.0f)",
	            c.what,
	            e->angles.x,
	            e->angles.y,
	            e->angles.z,
	            c.angles.x,
	            c.angles.y,
	            c.angles.z);
	check (qbi::fabs (turn.x) < 3.0f && qbi::fabs (turn.z) < 3.0f && (turns || qbi::fabs (turn.y) < 3.0f), rs.text);
	q_snprintf (rs.text,
	            sizeof rs.text,
	            "%s: ... as it was: movetype %g (%g), solid %g (%g), %s, %s, %s",
	            c.what,
	            e->movetype,
	            c.movetype,
	            e->solid,
	            c.solid,
	            e->think == c.think ? "its think" : "another think",
	            e->owner == g.world && e->carry_player == g.world ? "nobody's" : "still someone's",
	            e->fg_state == 0.0f ? "not in flight" : "in flight");
	check (e->movetype == c.movetype && e->solid == c.solid && e->vr_rigid == c.rigid &&
	           qveq (e->maxs - e->mins, c.size) && (!c.box || e->think == c.think) && e->handtouch == c.handtouch &&
	           e->owner == g.world && e->carry_player == g.world && e->fg_state == 0.0f,
	       rs.text);
}

void checkAllBack (const char* when)
{
	for (int i = 0; i < rs.count; ++i)
		checkBack (rs.cases[i], rs.cases[i].home, when);
}

// a health box put on one of the map's lifts, with room over it
void startLift (Ent p)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	rs.lift = g.world;
	for (Ent e = bi::find (g.world, fld::classname, Str::engine ("plat")); e != g.world;
	     e = bi::find (e, fld::classname, Str::engine ("plat")))
	{
		const glm::vec3 top ((e->absmin.x + e->absmax.x) * 0.5f, (e->absmin.y + e->absmax.y) * 0.5f, e->absmax.z + 8.0f);
		bi::traceline (top, top + glm::vec3 (0.0f, 0.0f, 80.0f), 1.0f, p);
		if (g.trace_startsolid == 0.0f && g.trace_fraction == 1.0f && qbi::vlen (top - p->origin) > 200.0f)
		{
			rs.lift = e;
			rs.liftBox = qc::VR_ITT_Spawn (Str::engine ("item_health"), top, 0.0f);
			break;
		}
	}
	check (rs.lift != g.world, "the map has a lift with room over it");
}

void moveLift (float dz)
{
	bi::setorigin (rs.lift, rs.lift->origin + glm::vec3 (0.0f, 0.0f, dz));
}

// Each rule alone, and what it brings back.
void checkEachRule ()
{
	const auto kindOf = [] (Ent e) -> int
	{
		const auto is = [e] (const char* name)
		{ return ZA_STRNCMP (e->classname.c_str (), name, ZA_STRLEN (name)) == 0; };
		return is ("item_health")                  ? (e->healtype == 2.0f ? 3 : 0)
		       : is ("item_shells")                ? 1
		       : is ("item_armor")                 ? 2
		       : is ("item_artifact_super_damage") ? 4
		       : is ("item_artifact_invulnerability")
		           ? 5
		           : 6;
	};
	setRules (0.0f);
	for (int rule = 0; rule < (int)(sizeof rules / sizeof rules[0]); ++rule)
	{
		setRule (rules[rule], 1.0f);
		bool right = true;
		for (int i = 0; i <= rs.count; ++i)
		{
			const Ent e = (i < rs.count ? rs.cases[i] : rs.mega).item;
			right = right && (!e || (cooprules::respawnDelay (e) > 0.0f) == (kindOf (e) == rule));
		}
		setRule (rules[rule], 0.0f);
		q_snprintf (rs.text, sizeof rs.text, "%s alone brings back its own kind", rules[rule]);
		check (right, rs.text);
	}
}

// an expansion's power-up, spawned here (none: its data isn't installed)
Ent spawnPowerup (const char* classname, void (*spawn) (Ent), glm::vec3 at)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const Ent e = bi::spawn ();
	e.set (&qfields::classname, Str::engine (classname));
	e.set (&qfields::target, Str::engine ("vr_itt_target"));
	bi::setorigin (e, at);
	const game::SelfScope scope (e);
	const float live = g.vr_spawn_live;
	g.vr_spawn_live = 1.0f;
	spawn (e);
	g.vr_spawn_live = live;
	if (gone (e))
		Con_Printf ("itemrespawn: %s: not installed, not tested\n", classname);
	return gone (e) ? Ent {} : e;
}

// Dwell's Haste (dw_powerup) with the map's own Quad Damage model: its pickup is tested without Dwell's data
void haste (Ent e)
{
	e.set (&qfields::netname, Str::engine ("Haste"));
	e.set (&qfields::noise, Str::engine ("items/damage.wav"));
	e.set (&qfields::cnt, qk::DW_PW_HASTE);
	e.set (&qfields::handtouch, game::Fn (fnum::dw_powerup_touch));
	bi::setmodel (e, Str::engine ("progs/quaddama.mdl"));
	bi::setsize (e, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (e);
}

void takeHaste (Ent p)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	if (!rs.haste)
		return;
	const float fired = g.vr_itt_fired;
	qc::VR_ITT_Touch (p, rs.haste);
	q_snprintf (rs.text, sizeof rs.text, "Dwell's Haste: taken, its targets fired %g times", g.vr_itt_fired - fired);
	check (gone (rs.haste) && g.vr_itt_fired == fired + 1.0f, rs.text);
	rs.haste.set (&qfields::nextthink, g.time + 1.0f); // (not deathmatch's 60 s)
}

void checkPowerups ()
{
	if (rs.haste)
		check (rs.haste->model == Str::engine ("progs/quaddama.mdl") && rs.haste->solid == qk::SOLID_TRIGGER,
		       "Dwell's Haste: back, and seen");
	if (!rs.random)
		return;
	constexpr const char* kinds[][2] = {{"Power Shield", "progs/shield.mdl"},
	                                    {"Anti-Grav Belt", "progs/beltup.mdl"},
	                                    {"Pentagram of Protection", "progs/invulner.mdl"},
	                                    {"Ring of Shadows", "progs/invisibl.mdl"},
	                                    {"Quad Damage", "progs/quaddama.mdl"}};
	int right = 0;
	for (int i = 0; i < 20; ++i)
	{
		qc::random_regen (rs.random);
		for (const auto& kind : kinds)
			right += rs.random->netname == Str::engine (kind[0]) && rs.random->model == Str::engine (kind[1]);
	}
	q_snprintf (rs.text, sizeof rs.text, "Rogue's random power-up: back 20 times, %d with its kind's model", right);
	check (right == 20, rs.text);
}

void next (float wait)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	++rs.step;
	rs.at = g.time + wait;
}

void finish ()
{
	rs.step = 0;
	keepRules (true);
	qc::VR_Test_Verdict ();
}
} // namespace

namespace qc
{
void VR_ItemRespawnTest_Start (Ent p)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	qc::VR_Test_BeginFlags (Str::engine ("itemrespawn"), qk::VR_TEST_LOUD);
	rs = {};
	const Ent counter = bi::spawn ();
	counter.set (&qfields::classname, Str::engine ("vr_itt_counter"));
	counter.set (&qfields::targetname, Str::engine ("vr_itt_target"));
	counter.set (&qfields::use, game::Fn (fnum::VR_ITT_Use));
	g.vr_itt_fired = 0.0f;
	qc::VRSetEntWeapon (p, qk::cVR_MainHand, WID_FIST);
	qc::VRSetEntWeapon (p, qk::cVR_OffHand, WID_FIST);
	keepRules (false);
	setRules (1.0f);

	addKind ("item_health", p, "a health box an explosion knocked away", Take::knocked, true);
	addKind ("item_health", p, "a health box the force grab pulled", Take::pulled, true);
	addKind ("item_health", p, "a health box carried in a hand", Take::carried, true);
	addKind ("item_shells", p, "a shell box carried in a hand", Take::carried, true);
	addKind ("item_health", p, "a health box touched", Take::touched, true);
	check (rs.count == 5, "the map has the boxes for it (map e2m1)");
	addKind ("item_armor1", p, "green armour", Take::object, false);
	addKind ("item_armor2", p, "yellow armour", Take::object, false);
	addKind ("item_armorInv", p, "red armour", Take::object, false);
	const int armours = rs.count;
	addKind ("item_artifact_super_damage", p, "Quad Damage", Take::touched, false);
	addKind ("item_artifact_invulnerability", p, "the Pentagram", Take::touched, false);
	addKind ("item_artifact_invisibility", p, "the Ring of Shadows", Take::touched, false);
	addKind ("item_artifact_envirosuit", p, "the Biosuit", Take::object, false);
	check (armours > 5 && rs.count >= armours + 3, "the map has armour and three powerups");
	const Ent mega = claim ("item_health", p, true, true);
	check (mega != g.world, "the map has a Megahealth");
	if (mega != g.world)
	{
		add (mega, "the Megahealth", Take::pulled, true);
		rs.mega = rs.cases[--rs.count]; // (by itself: step 4)
	}
	startLift (p);
	if (g.deathmatch != 0.0f && rs.count > armours)
	{
		const glm::vec3 at = rs.cases[armours].home; // (a power-up's place: room for another)
		rs.haste = spawnPowerup ("item_artifact_haste", haste, at);
		rs.random = spawnPowerup ("item_random_powerup", qc::item_random_powerup, at);
	}
	takeAll (p);
	next (back);
}

void VR_ItemRespawnTest_Frame ()
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	if (rs.step == 0 || g.time < rs.at)
		return;
	const Ent p = bi::find (g.world, fld::classname, Str::engine ("player"));
	if (p == g.world)
		return;
	switch (rs.step)
	{
		case 1:
			checkAllBack ("taken once");
			for (int i = 0; i < rs.count; ++i)
			{
				const Ent e = rs.cases[i].item;
				if (rs.cases[i].box && !gone (e))
					bi::setorigin (e, e->origin + glm::vec3 (0.0f, 0.0f, lifted));
			}
			next (2.0f);
			return;
		case 2:
			for (int i = 0; i < rs.count; ++i)
			{
				const Case& c = rs.cases[i];
				if (!c.box)
					continue;
				q_snprintf (rs.text,
				            sizeof rs.text,
				            "%s: lifted %g units, it falls back down (%.1f over its place)",
				            c.what,
				            lifted,
				            c.item->origin.z - c.home.z);
				check (qbi::fabs (c.item->origin.z - c.home.z) < 6.0f, rs.text);
			}
			takeAll (p);
			next (back);
			return;
		case 3:
			checkAllBack ("taken twice");
			if (coopRules ())
			{
				q_snprintf (rs.text, sizeof rs.text, "%d items taken twice: their targets fired %g times", rs.count, g.vr_itt_fired);
				check (g.vr_itt_fired == (float)rs.count, rs.text);
			}
			if (rs.mega.item)
			{
				takeCase (p, rs.mega);
				rs.megaHealth = p->health;
				check (rs.megaHealth > p->max_health, "the Megahealth: over the full health");
			}
			next (8.0f);
			return;
		case 4:
			if (rs.mega.item)
			{
				checkBack (rs.mega, rs.mega.home, "taken once");
				q_snprintf (rs.text,
				            sizeof rs.text,
				            "the Megahealth: back, its health still rots away (%g, was %g)",
				            p->health,
				            rs.megaHealth);
				check (p->health < rs.megaHealth && p->health > p->max_health, rs.text);
				p.set (&qfields::health, p->max_health + 1.0f);
			}
			// (the lift's box, an authored wait: it isn't the map's own)
			rs.liftHome = rs.liftBox->origin;
			rs.liftBox.set (&qfields::wait, 1.0f);
			needsAll (p);
			p.set (&qfields::health, p->max_health + 1.0f);
			next (3.0f);
			return;
		case 5:
			check (p->health == p->max_health && qc::VR_ItemUtil_EntHasItem (p, qk::IID_SUPERHEALTH) == 0.0f,
			       "the Megahealth: rotted away to the full health, and over");
			if (rs.lift == g.world)
			{
				next (0.0f);
				return;
			}
			p.set (&qfields::health, 50.0f);
			qc::VR_ITT_Touch (p, rs.liftBox);
			check (gone (rs.liftBox), "the box on a lift: taken");
			moveLift (24.0f);
			next (back);
			return;
		case 6:
			if (rs.lift != g.world)
			{
				const float off = qbi::vlen (rs.liftBox->origin - rs.liftHome - glm::vec3 (0.0f, 0.0f, 24.0f));
				q_snprintf (rs.text,
				            sizeof rs.text,
				            "the box on a lift that went up 24 units: %s, %.1f units off its place on it",
				            gone (rs.liftBox) ? "gone" : "back",
				            off);
				check (!gone (rs.liftBox) && off < 3.0f, rs.text);
				moveLift (-24.0f);
				// (the lift over a box's place, as one that comes down on it)
				const Case& c = rs.cases[rs.count > 4 ? 4 : 0];
				takeCase (p, c);
				rs.liftWas = rs.lift->origin;
				bi::setorigin (rs.lift, rs.liftWas + c.home - (rs.lift->absmin + rs.lift->absmax) * 0.5f);
			}
			next (back);
			return;
		case 7:
			if (rs.lift != g.world)
			{
				check (gone (rs.cases[rs.count > 4 ? 4 : 0].item), "a box whose place a lift fills: it waits");
				bi::setorigin (rs.lift, rs.liftWas);
			}
			next (back);
			return;
		case 8:
			if (rs.lift != g.world)
			{
				const Case& c = rs.cases[rs.count > 4 ? 4 : 0];
				checkBack (c, c.home, "the lift gone from its place");
			}
			if (!coopRules ())
			{
				takeHaste (p);
				next (back);
				return;
			}
			checkEachRule ();
			takeAll (p);
			if (rs.mega.item)
				takeCase (p, rs.mega);
			next (back);
			return;
		case 9:
			if (!coopRules ())
			{
				checkPowerups ();
				finish ();
				return;
			}
			for (int i = 0; i <= rs.count; ++i)
			{
				const Case& c = i < rs.count ? rs.cases[i] : rs.mega;
				if (!c.item)
					continue;
				q_snprintf (rs.text, sizeof rs.text, "%s: the rules off, it stays gone", c.what);
				check (gone (c.item), rs.text);
			}
			finish ();
			return;
	}
}
} // namespace qc

#endif // QVR_TESTS
