// vr_copperkeys_test.cpp -- what a map built for Copper asks of Quake VR's own monsters, items, keys and weapons, and of
// Copper's Shub-Niggurath (vr_pickup_test 33 and up; Misc/quakevr/copperkeys_test.sh plays them in their maps):
//   33 (any map) target2, target3 and target4 of a taken item and a killed monster, at once and after a `delay`: all fired
//      in a Copper map, none of them in another. There, too: the player blamed when a monster kills one, a monster of ours
//      woken by Copper's trigger, and the phases' targets of Dwell's bosses left to them.
//   34 (d1m9) four doors shot open kill Shub (saved and loaded halfway), and the wall over the way out goes; (d2m6) each
//      of its ten dies of one blow. Neither ends the game.
//   35 (Underdark Overbright's end) her death shows the ending, a press leads to the start map.
//   36 the exits: (d2m8) target_changelevel's intermission ends at a press, in d2m9; (Underdark Overbright's udob6) an exit
//      closed until triggered; (d1end) an exit's message, a page after the statistics.
//   37 (Underdark Overbright's udob3) its grenade launcher taken: the ambush its target2 names comes.
//   38 keys that are a field's second name in Copper's code: (d1m1) a monster jump's `include` and `exclude`, and its
//      melee-only flag for our monsters; (d2m4) a target_state's `include`; (d2m8) a secret door's `t_length`.
//   39 Copper's spawners: (d1m5) its last fight, ten knights from two of them, up to its exit; one without end, its
//      `wait`; (d2end) knights thrown out of a pit; (dwelldm2) `netname`.
//   40 (d1m7) its zombies with Copper's flag 4 lie down, shootable, and get up when woken; one comes so by a trigger.
// Each level of a scene ends on "copperkeys: N passed, M failed", the scene on "copperkeys: scene over".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/copper_cu.h"
#include "decls/items.h"
#include "decls/vr_util.h"
#include "gview/vr_copperkeys_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_test.h"
#include "console.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
using game::check;
using game::Ent;
using game::Str;
namespace bi = game::bi;

// the test's state (not saved: a test's run, which goes on after its own save and load)
struct KeysState
{
	int scene = 0;
	int step = 0;
	float at = 0.0f; // the next step's time
	Ent source {}; // what fires, of a case with a delay
	Ent late {}; // what came by a trigger
	int left = 0; // Shubs before; 1: on the way to another level
	void (*map) (Ent) = nullptr; // the scene's steps in this map
	float monsters = 0.0f;
	float total = 0.0f; // the level's monsters
	int kills = 0;
	int later = 0;
	int waiting = 0;
	glm::vec3 lastPlace {0.0f, 0.0f, 0.0f};
	char text[320] {};
};
KeysState ck;

template <typename... A>
void checkText (bool ok, const char* format, const A&... args)
{
	q_snprintf (ck.text, sizeof ck.text, format, args...);
	check (ok, ck.text);
}

QG_VIEW& globals ()
{
	return game::glob<QG_VIEW> ();
}

Ent named (const char* targetname)
{
	return bi::find (globals ().world, fld::targetname, Str::engine (targetname));
}

Ent ofClass (const char* classname)
{
	return bi::find (globals ().world, fld::classname, Str::engine (classname));
}

void next (float wait)
{
	++ck.step;
	ck.at = globals ().time + wait;
}

void begin ()
{
	qc::VR_Test_BeginFlags (Str::engine ("copperkeys"), qk::VR_TEST_LOUD);
}

void finish ()
{
	ck.step = 0;
	qc::VR_Test_Verdict ();
	Con_Printf ("\ncopperkeys: scene over\n");
	// (copperkeys_test.sh's next scene, its alias; elsewhere an unknown command)
	bi::localcmd (Str::engine ("ck_next\n"));
}

// ---- 33: the targets

constexpr const char* counters[] = {"vr_ck_1", "vr_ck_2", "vr_ck_3", "vr_ck_4"};

void makeCounters ()
{
	for (const char* name : counters)
	{
		const Ent e = bi::spawn ();
		e.set (&qfields::classname, Str::engine ("vr_ck_counter"));
		e.set (&qfields::targetname, Str::engine (name));
		e.set (&qfields::use, game::Fn (fnum::VR_CK_Count));
	}
}

void clearCounters ()
{
	for (const char* name : counters)
	{
		named (name).set (&qfields::count, 0.0f);
		named (name).set (&qfields::enemy, globals ().world);
		named (name).set (&qfields::owner, globals ().world);
	}
}

void giveTargets (Ent e, float delay, bool first)
{
	e.set (&qfields::target, first ? Str::engine (counters[0]) : Str {});
	e.set (&qfields::cu_target2, Str::engine (counters[1]));
	e.set (&qfields::cu_target3, Str::engine (counters[2]));
	e.set (&qfields::cu_target4, Str::engine (counters[3]));
	e.set (&qfields::delay, delay);
	clearCounters ();
}

// each of its targets fired once (outside Copper's maps: only `target`), by the player
void checkFired (Ent p, const char* what, bool first)
{
	const bool copper = qc::CU_Rules () != 0.0f;
	const float n[] = {named (counters[0])->count,
	                   named (counters[1])->count,
	                   named (counters[2])->count,
	                   named (counters[3])->count};
	const float more = copper ? 1.0f : 0.0f;
	checkText (n[0] == (first ? 1.0f : 0.0f) && n[1] == more && n[2] == more && n[3] == more,
	           "%s: target, target2, target3 and target4 fired %g, %g, %g and %g times",
	           what,
	           n[0],
	           n[1],
	           n[2],
	           n[3]);
	if (!copper)
		return;
	checkText (named (counters[1])->enemy == p && named (counters[1])->owner == p,
	           "%s: ... by the player, for our entities and for Copper's",
	           what);
}

Ent giveItem (Ent p, const char* classname, float delay)
{
	p.set (&qfields::health, 50.0f);
	p.set (&qfields::ammo_shells, 0.0f);
	p.set (&qfields::armortype, 0.0f);
	p.set (&qfields::armorvalue, 0.0f);
	qc::VR_ItemUtil_EntDelItem (p, qk::IID_KEY1);
	qc::VRSetEntWeapon (p, qk::cVR_MainHand, WID_FIST);
	qc::VRSetMainHandGrabbingBit (p, 1.0f);
	const Ent item = qc::VR_ITT_Spawn (Str::engine (classname), p->origin + glm::vec3 (0.0f, 0.0f, 8.0f), 0.0f);
	giveTargets (item, delay, true);
	return item;
}

Ent giveMonster (Ent p, float delay, bool first)
{
	QG_VIEW& g = globals ();
	bi::makevectors (p->angles);
	const Ent grunt = qc::VR_Test_Spawn (p, 0.0f, p->origin + g.v_forward * 80.0f, -1.0f);
	if (grunt == g.world)
	{
		check (false, "a grunt spawned");
		return grunt;
	}
	giveTargets (grunt, delay, first);
	return grunt;
}

void kill (Ent p, Ent e)
{
	QG_VIEW& g = globals ();
	const game::SelfScope scope (p);
	// (as if something else had fired in Copper's code meanwhile)
	g.cu_activator = g.world;
	check (e != g.world && e->takedamage != 0.0f, "the grunt can be hurt");
	qc::T_Damage (e, p, p, e->health + 20.0f);
}

void bossTargets (Ent p)
{
	QG_VIEW& g = globals ();
	const Ent boss = bi::spawn ();
	giveTargets (boss, 0.0f, true);
	boss.set (&qfields::dw_mon, qk::DW_MON_D1BOSS);
	const game::SelfScope scope (boss);
	g.activator = p;
	qc::SUB_UseTargets ();
	check (named (counters[0])->count == 1.0f && named (counters[1])->count == 0.0f && named (counters[3])->count == 0.0f,
	       "Dwell's boss fires one target a phase, not all four");
}

// Copper's trigger fires a sleeping monster of ours, our activator somebody else
void wakeByCopper (Ent p, Ent monster)
{
	QG_VIEW& g = globals ();
	const float flags = p->flags;
	p.set (&qfields::flags, (float)((int)flags & ~(int)qk::FL_NOTARGET));
	monster.set (&qfields::enemy, g.world);
	monster.set (&qfields::targetname, Str::engine ("vr_ck_sleeper"));
	const Ent trigger = bi::spawn ();
	trigger.set (&qfields::target, monster->targetname);
	const game::SelfScope scope (trigger);
	g.activator = g.world;
	g.cu_activator = p;
	qc::cu_SUB_UseTargets ();
	check (monster->enemy == p, "a monster of ours woken by Copper's trigger: after the player");
	check (g.activator == g.world, "... our activator as it was");
	p.set (&qfields::flags, flags);
}

void targetsStep (Ent p)
{
	QG_VIEW& g = globals ();
	switch (ck.step)
	{
		case 1:
		{
			makeCounters ();
			constexpr const char* items[][2] = {{"item_health", "a health box taken"},
			                                    {"item_key1", "a key taken"},
			                                    {"weapon_supershotgun", "a weapon taken"},
			                                    {"item_armor1", "armour taken"}};
			for (const auto& it : items)
			{
				const Ent item = giveItem (p, it[0], 0.0f);
				g.cu_activator = g.world;
				qc::VR_ITT_Touch (p, item);
				checkFired (p, it[1], true);
			}
			ck.source = giveItem (p, "item_health", 0.5f);
			qc::VR_ITT_Touch (p, ck.source);
			check (named (counters[0])->count == 0.0f && named (counters[3])->count == 0.0f,
			       "an item with a delay taken: nothing fired yet");
			next (0.8f);
			return;
		}
		case 2:
			checkFired (p, "an item with a delay, after it", true);
			ck.source = giveMonster (p, 0.0f, true);
			next (0.5f); // (on its feet first)
			return;
		case 3:
			kill (p, ck.source);
			checkFired (p, "a monster killed", true);
			ck.source = giveMonster (p, 0.0f, false);
			next (0.5f);
			return;
		case 4:
			kill (p, ck.source);
			checkFired (p, "a monster killed, no target of its own", false);
			ck.source = giveMonster (p, 0.5f, true);
			next (0.5f);
			return;
		case 5:
			kill (p, ck.source);
			next (0.8f);
			return;
		case 6:
			checkFired (p, "a monster with a delay, after it", true);
			if (qc::CU_Rules () == 0.0f)
			{
				finish ();
				return;
			}
			ck.source = giveMonster (p, 0.0f, true);
			next (0.5f);
			return;
		case 7:
		{
			// (by another monster; no fight with the player before)
			const Ent other = bi::spawn ();
			other.set (&qfields::classname, Str::engine ("monster_ogre"));
			other.set (&qfields::flags, qk::FL_MONSTER);
			kill (other, ck.source);
			checkFired (p, "a monster killed by another", true);
			bossTargets (p);
			ck.source = giveMonster (p, 0.0f, true);
			next (0.5f);
			return;
		}
		case 8:
			wakeByCopper (p, ck.source);
			finish ();
			return;
	}
}

// ---- 34: Shub

int shubs ()
{
	int n = 0;
	for (Ent e = ofClass ("monster_oldone"); e != globals ().world;
	     e = bi::find (e, fld::classname, Str::engine ("monster_oldone")))
		++n;
	return n;
}

bool gameOn ()
{
	QG_VIEW& g = globals ();
	return g.intermission_running == 0.0f && g.cu_intermission == 0.0f;
}

void use (Ent e, Ent by)
{
	QCPP_VM ();
	QG_VIEW& g = globals ();
	const game::SelfScope scope (e);
	g.other = by;
	g.activator = by;
	g.cu_activator = by;
	QCALLD (e->use);
}

// a player's shot opens a tentacle's door: it hurts her
void shootDoor (Ent p, const char* name)
{
	const Ent door = named (name);
	checkText (door != globals ().world && door->takedamage != 0.0f, "%s can be shot", name);
	const game::SelfScope scope (p);
	qc::T_Damage (door, p, p, door->health + 1.0f);
}

Ent wayOut ()
{
	QG_VIEW& g = globals ();
	for (Ent e = named ("oldoneded"); e != g.world; e = bi::find (e, fld::targetname, Str::engine ("oldoneded")))
	{
		if (e->classname == Str::engine ("func_wall"))
			return e;
	}
	return g.world;
}

void d1m9Step (Ent p)
{
	QG_VIEW& g = globals ();
	switch (ck.step)
	{
		case 1:
			check (shubs () == 1, "d1m9 has its Shub-Niggurath");
			check (wayOut () != g.world && wayOut ()->solid == qk::SOLID_BSP, "a wall closes the way out");
			ck.monsters = g.killed_monsters;
			shootDoor (p, "tent1");
			next (3.0f);
			return;
		case 2:
			check (shubs () == 1, "one door: she lives");
			shootDoor (p, "tent2");
			next (3.0f);
			return;
		case 3:
			// (the rest from a loaded game)
			bi::localcmd (Str::engine ("save copperkeys_shub\nload copperkeys_shub\n"));
			next (1.5f);
			return;
		case 4:
			check (shubs () == 1 && wayOut ()->solid == qk::SOLID_BSP,
			       "two doors, saved and loaded: she lives, the way out closed");
			shootDoor (p, "tent3");
			next (3.0f);
			return;
		case 5:
			check (shubs () == 1, "three doors: she lives");
			shootDoor (p, "tent4");
			next (4.0f);
			return;
		case 6:
			check (shubs () == 0, "four doors: she is dead");
			check (wayOut ()->solid == qk::SOLID_NOT, "... and the wall over the way out is gone");
			checkText (g.killed_monsters == ck.monsters + 1.0f, "... one kill more (%g, was %g)", g.killed_monsters, ck.monsters);
			check (gameOn () && p->takedamage != 0.0f && p->movetype == qk::MOVETYPE_WALK, "... the game goes on");
			finish ();
			return;
	}
}

void d2m6Step (Ent p)
{
	QG_VIEW& g = globals ();
	switch (ck.step)
	{
		case 1:
			ck.left = shubs ();
			checkText (ck.left == 10, "d2m6 has %d Shub-Nigguraths (10)", ck.left);
			ck.monsters = g.killed_monsters;
			next (0.0f);
			return;
		case 2:
			for (Ent e = ofClass ("monster_oldone"); e != g.world;
			     e = bi::find (e, fld::classname, Str::engine ("monster_oldone")))
			{
				check (static_cast<bool> (e->use), "a trigger hurts her");
				if (e->use)
					use (e, p);
			}
			next (4.0f);
			return;
		case 3:
			checkText (shubs () == 0 && g.killed_monsters == ck.monsters + ck.left,
			           "each dies of it: %d left, %g kills",
			           shubs (),
			           g.killed_monsters - ck.monsters);
			check (gameOn (), "... the game goes on");
			finish ();
			return;
	}
}

// ---- 35: the endings

// a press of the player's
void press (Ent p)
{
	const game::SelfScope scope (p);
	p.set (&qfields::button0, 1.0f);
	qc::IntermissionThink (p);
}

// ... which leads to another level: this one's verdict first (the test's counts are the level's)
void pressToLeave (Ent p)
{
	qc::VR_Test_Verdict ();
	press (p);
	ck.left = 1;
	next (3.0f);
}

void checkArrived (const char* map)
{
	QG_VIEW& g = globals ();
	checkText (g.mapname == Str::engine (map) && gameOn (), "a press: the map it leads to (%s, %s)", g.mapname.c_str (), map);
	finish ();
}

void endStep (Ent p)
{
	QG_VIEW& g = globals ();
	switch (ck.step)
	{
		case 1:
		{
			const Ent shub = ofClass ("monster_oldone");
			check (shub != g.world && shub->use, "Underdark Overbright's end has its Shub-Niggurath");
			if (shub == g.world || !shub->use)
			{
				finish ();
				return;
			}
			// (the four runes in hand: her death takes them, and the way is not to the four runes' text)
			g.serverflags = 15.0f;
			use (shub, p);
			next (3.0f);
			return;
		}
		case 2:
		case 3:
			checkText (shubs () == 1 && gameOn (), "%d blows: she lives", ck.step - 1);
			use (ofClass ("monster_oldone"), p);
			next (ck.step == 3 ? 12.0f : 3.0f);
			return;
		case 4:
			check (shubs () == 0, "the third blow: she is dead");
			checkText (!gameOn () && g.intermission_running != 0.0f && p->movetype == qk::MOVETYPE_NONE,
			           "... the ending is shown (stage %g)",
			           g.intermission_running);
			checkText (g.serverflags == 0.0f, "... the runes are used up (%g)", g.serverflags);
			pressToLeave (p);
			return;
		case 5:
			checkArrived ("start");
			return;
	}
}

void changelevelStep (Ent p)
{
	QG_VIEW& g = globals ();
	switch (ck.step)
	{
		case 1:
		{
			const Ent e = named ("theend2");
			check (e != g.world && e->use, "d2m8 has its target_changelevel");
			use (e, p);
			next (4.0f);
			return;
		}
		case 2:
			checkText (g.intermission_running == 1.0f && p->movetype == qk::MOVETYPE_NONE,
			           "used: the intermission (stage %g)",
			           g.intermission_running);
			pressToLeave (p);
			return;
		case 3:
			checkArrived ("d2m9");
			return;
	}
}

void walkInto (Ent p, Ent trigger)
{
	QCPP_VM ();
	QG_VIEW& g = globals ();
	const game::SelfScope scope (trigger);
	g.other = p;
	g.activator = p;
	QCALLD (trigger->touch);
}

void closedExitStep (Ent p)
{
	QG_VIEW& g = globals ();
	const Ent out = ofClass ("trigger_changelevel");
	switch (ck.step)
	{
		case 1:
		{
			check (out != g.world && out->solid == qk::SOLID_NOT, "udob6's exit is closed");
			const Ent boss = bi::spawn ();
			boss.set (&qfields::classname, Str::engine ("vr_ck_boss"));
			boss.set (&qfields::target, out->targetname);
			const game::SelfScope scope (boss);
			g.activator = p;
			qc::SUB_UseTargets ();
			next (0.5f);
			return;
		}
		case 2:
			check (out->solid == qk::SOLID_TRIGGER, "its boss dead: open");
			walkInto (p, out);
			next (4.0f);
			return;
		case 3:
			checkText (g.intermission_running == 1.0f, "taken: the intermission (stage %g)", g.intermission_running);
			pressToLeave (p);
			return;
		case 4:
			checkArrived ("start");
			return;
	}
}

void messageStep (Ent p)
{
	QG_VIEW& g = globals ();
	const Ent out = ofClass ("trigger_changelevel");
	switch (ck.step)
	{
		case 1:
			check (out != g.world && bi::strlen (out->message) > 100.0f, "d1end's exit has its text");
			walkInto (p, out);
			next (4.0f);
			return;
		case 2:
			checkText (g.intermission_running == 1.0f, "taken: the statistics (stage %g)", g.intermission_running);
			checkText (bi::strlen (g.MG_intermissiontext) > 100.0f, "... its text waits for a press");
			press (p);
			next (2.0f);
			return;
		case 3:
			checkText (g.intermission_running == 2.0f && g.MG_intermissiontext == Str {},
			           "a press: the text (stage %g)",
			           g.intermission_running);
			pressToLeave (p);
			return;
		case 4:
			checkArrived ("start");
			return;
	}
}

// monsters waiting unseen for their trigger, of this name
int waiting (const char* targetname)
{
	int n = 0;
	for (Ent e = named (targetname); e != globals ().world; e = bi::find (e, fld::targetname, Str::engine (targetname)))
		n += e->MG_deferred != 0.0f;
	return n;
}

int living ()
{
	int n = 0;
	for (Ent e = bi::nextent (globals ().world); e != globals ().world; e = bi::nextent (e))
		n += ((int)e->flags & (int)qk::FL_MONSTER) && e->health > 0.0f && e->MG_deferred == 0.0f;
	return n;
}

void ambushStep (Ent p)
{
	switch (ck.step)
	{
		case 1:
		{
			const Ent gun = bi::find (globals ().world, fld::cu_target2, Str::engine ("ringguys"));
			ck.left = waiting ("ringguys");
			ck.monsters = (float)living ();
			checkText (gun->classname == Str::engine ("weapon_grenadelauncher") && ck.left > 3,
			           "udob3's grenade launcher names %d waiting monsters",
			           ck.left);
			qc::VRSetEntWeapon (p, qk::cVR_MainHand, WID_FIST);
			qc::VRSetMainHandGrabbingBit (p, 1.0f);
			qc::VR_ITT_Touch (p, gun);
			next (1.0f);
			return;
		}
		case 2:
			checkText (waiting ("ringguys") == 0 && living () == (int)ck.monsters + ck.left,
			           "taken: they come (%d there, %d before)",
			           living (),
			           (int)ck.monsters);
			ck.left = 0;
			finish ();
			return;
	}
}

// a monster of this kind steps on the jump: thrown?
bool jumps (Ent trigger, const char* kind, float halfWidth)
{
	QCPP_VM ();
	QG_VIEW& g = globals ();
	const Ent monster = bi::spawn ();
	monster.set (&qfields::classname, Str::engine (kind));
	monster.set (&qfields::flags, (float)((int)qk::FL_MONSTER | (int)qk::FL_ONGROUND));
	monster.set (&qfields::health, 10.0f);
	bi::setsize (monster, glm::vec3 (-halfWidth, -halfWidth, -24.0f), glm::vec3 (halfWidth, halfWidth, 40.0f));
	trigger.set (&qfields::cu_attack_finished, 0.0f);
	const game::SelfScope scope (trigger);
	g.other = monster;
	QCALLD (trigger->touch);
	const bool thrown = monster->velocity.z > 0.0f;
	bi::remove (monster);
	return thrown;
}

void jumpsStep (Ent)
{
	const Ent world = globals ().world;
	const Ent army = bi::find (world, fld::wad, Str::engine ("monster_army"));
	check (army != world && jumps (army, "monster_army", 16.0f) && !jumps (army, "monster_dog", 32.0f) &&
	           !jumps (army, "monster_enforcer", 16.0f),
	       "d1m1's jump for grunts throws a grunt, no dog and no enforcer");
	const Ent rest = bi::find (world, fld::map, Str::engine ("monster_enforcer"));
	check (rest != world && !jumps (rest, "monster_enforcer", 16.0f) && jumps (rest, "monster_army", 16.0f),
	       "d1m1's jump for all but enforcers throws a grunt, no enforcer");
	rest.set (&qfields::spawnflags, qk::cu_SPAWN_MJUMP_MELEES);
	check (jumps (rest, "monster_knight", 16.0f) && !jumps (rest, "monster_army", 16.0f),
	       "a jump for melee monsters throws a knight, no grunt");
	finish ();
}

void pillarStep (Ent p)
{
	const Ent pillar = named ("centralpillar");
	check (named ("centralpillar_raise")->use && pillar->state == 1.0f, "d2m4's pillar is down, its switches there");
	if (named ("centralpillar_raise")->use)
	{
		use (named ("centralpillar_lower"), p);
		check (pillar->state == 1.0f, "told to go down: nothing");
		use (named ("centralpillar_raise"), p);
		check (pillar->state == 2.0f, "told to go up: it does");
	}
	finish ();
}

void secretDoorStep (Ent)
{
	const Ent door = bi::find (globals ().world, fld::model, Str::engine ("*58"));
	checkText (door->cu_width == 16.0f && door->cu_length == 62.0f,
	           "d2m8's secret door goes 16 and 62 units (%g, %g)",
	           door->cu_width,
	           door->cu_length);
	finish ();
}

// ---- 39: Copper's spawners

void fire (Ent p, const char* name)
{
	QG_VIEW& g = globals ();
	const Ent relay = bi::spawn ();
	relay.set (&qfields::target, Str::engine (name));
	const game::SelfScope scope (relay);
	g.activator = p;
	qc::SUB_UseTargets ();
	bi::remove (relay);
}

// every monster waiting unseen
int deferred ()
{
	int n = 0;
	for (Ent e = bi::nextent (globals ().world); e != globals ().world; e = bi::nextent (e))
		n += e->MG_deferred != 0.0f;
	return n;
}

bool livingMonster (Ent e)
{
	return ((int)e->flags & (int)qk::FL_MONSTER) && e->health > 0.0f && e->MG_deferred == 0.0f && e->takedamage != 0.0f;
}

// those there, on their feet, of this kind or name
int livingOf (int field, const char* text)
{
	int n = 0;
	for (Ent e = bi::find (globals ().world, field, Str::engine (text)); e != globals ().world;
	     e = bi::find (e, field, Str::engine (text)))
		n += livingMonster (e);
	return n;
}

// each monster there that a target of the map counts is killed, as a player would: how many new ones there were
int killThose (Ent p, const char* target)
{
	constexpr float counted = 77.0f;
	const game::SelfScope scope (p);
	int n = 0;
	const Ent world = globals ().world;
	for (Ent e = bi::nextent (world); e != world; e = bi::nextent (e))
	{
		if (livingMonster (e) && (e->target == Str::engine (target) || e->cu_target2 == Str::engine (target)))
		{
			// (some take less of a hit: again next time)
			n += e->count != counted;
			e.set (&qfields::count, counted);
			qc::T_Damage (e, p, p, e->health + 200.0f);
		}
	}
	return n;
}

void deterrentStep (Ent p);

// d1m5's last fight, to its exit: ten knights from two spawners, then what their deaths bring
void fightStep (Ent p)
{
	QG_VIEW& g = globals ();
	const Ent exit = named ("exitdr");
	if (ck.step == 1)
	{
		ck.total = g.total_monsters;
		check (exit->classname == Str::engine ("func_door") && exit->velocity.z == 0.0f, "d1m5's exit is closed");
		ck.lastPlace = exit->origin;
		fire (p, "am5");
		next (0.7f);
		return;
	}
	if (ck.step == 3)
	{
		// (the rest from a loaded game)
		bi::localcmd (Str::engine ("save copperkeys_spawn\nload copperkeys_spawn\n"));
		next (1.5f);
		return;
	}
	ck.kills += killThose (p, "am5_c");
	const int first = ck.kills;
	ck.later += killThose (p, "am5_c2") + killThose (p, "am5_c3");
	const bool open = exit->origin.z != ck.lastPlace.z;
	if (!open && ck.step < 60)
	{
		next (0.5f);
		return;
	}
	checkText (first == 14, "d1m5's last fight: its 4 monsters and ten knights from two spawners (%d)", first);
	checkText (ck.later == 6, "... their deaths brought %d more (6)", ck.later);
	check (open, "... and the exit opens");
	checkText (g.total_monsters == ck.total, "... the level's monsters stay %g (%g)", ck.total, g.total_monsters);
	ck.map = deterrentStep;
	ck.step = 0;
	next (0.0f);
}

// one without end, half a second after its trigger
void deterrentStep (Ent p)
{
	QG_VIEW& g = globals ();
	constexpr const char* kind = "monster_tarbaby";
	switch (ck.step)
	{
		case 1:
			ck.left = 0;
			ck.kills = livingOf (fld::classname, kind);
			ck.total = g.total_monsters;
			fire (p, "jumpdeterrent");
			next (0.3f);
			return;
		case 2:
			check (livingOf (fld::classname, kind) == ck.kills, "a spawner with `wait` 0.5: nothing after 0.3 s");
			next (0.7f);
			return;
		case 3:
			check (livingOf (fld::classname, kind) == ck.kills + 1, "... its monster after 1 s");
			[[fallthrough]];
		case 4:
		case 5:
			// (away from its place, where the next one would kill it: Copper's do too)
			for (Ent e = bi::find (g.world, fld::classname, Str::engine (kind)); e != g.world;
			     e = bi::find (e, fld::classname, Str::engine (kind)))
			{
				if (livingMonster (e) && qbi::vlen (e->origin - named ("jumpdeterrent")->origin) < 200.0f)
				{
					++ck.left;
					bi::remove (e);
				}
			}
			if (ck.step < 5)
			{
				fire (p, "jumpdeterrent");
				next (1.0f);
				return;
			}
			checkText (ck.left == 3 && g.total_monsters == ck.total + 3.0f,
			           "triggered three times: %d monsters, %g more in the count",
			           ck.left,
			           g.total_monsters - ck.total);
			ck.monsters = g.total_monsters;
			ck.waiting = deferred ();
			qc::cu_RemoveTarget (p, named ("jumpdeterrent"));
			check (named ("jumpdeterrent") == g.world && g.total_monsters == ck.monsters && deferred () == ck.waiting - 1,
			       "killed by a killtarget: gone, with the one waiting");
			finish ();
			return;
	}
}

// d2end's death knights, thrown out of the pit: two at once, two after 4 s
void thrownStep (Ent p)
{
	switch (ck.step)
	{
		case 1:
			ck.kills = waiting ("bullet2_dudes");
			fire (p, "bullet2_dudes");
			next (0.5f);
			return;
		case 2:
		{
			int up = 0;
			for (Ent e = ofClass ("monster_hell_knight"); e != globals ().world;
			     e = bi::find (e, fld::classname, Str::engine ("monster_hell_knight")))
				up += livingMonster (e) && e->velocity.z > 100.0f && e->origin.z > 40.0f;
			checkText (up == 2, "d2end: %d death knights fly out of the pit (2)", up);
			finish ();
			return;
		}
	}
}

// dwelldm2's knights answer to the spawner's `netname`
void nameStep (Ent p)
{
	if (ck.step == 1)
	{
		ck.kills = livingOf (fld::targetname, "dr3");
		fire (p, "am5_pre");
		next (1.0f);
		return;
	}
	checkText (ck.kills == 0 && livingOf (fld::targetname, "dr3") == 2,
	           "dwelldm2: %d of its spawners' monsters go by their netname (2)",
	           livingOf (fld::targetname, "dr3"));
	finish ();
}

// ---- 40: the zombies that lie down

bool lies (Ent zombie)
{
	return zombie->maxs.z == -16.0f && zombie->frame >= 172.0f && zombie->frame <= 173.0f;
}

void zombiesStep (Ent p)
{
	QG_VIEW& g = globals ();
	constexpr const char* late = "EnchantmentMiddle1";
	switch (ck.step)
	{
		case 1:
		{
			int down = 0;
			for (Ent e = ofClass ("monster_zombie"); e != g.world;
			     e = bi::find (e, fld::classname, Str::engine ("monster_zombie")))
			{
				if (((int)e->spawnflags & 4) == 0 || e->MG_deferred != 0.0f)
					continue;
				++ck.kills;
				down += lies (e) && e->solid == qk::SOLID_SLIDEBOX && e->takedamage != 0.0f;
				ck.source = e;
			}
			checkText (ck.kills == 7 && down == 7, "d1m7: %d of its %d zombies with flag 4 lie down (7)", down, ck.kills);
			ck.late = named (late);
			check (ck.late->MG_deferred != 0.0f, "... another waits for its trigger");
			fire (p, late);
			next (1.0f);
			return;
		}
		case 2:
			check (ck.late->MG_deferred == 0.0f && lies (ck.late) && ck.late->solid == qk::SOLID_NOT,
			       "... it comes lying down");
			p.set (&qfields::flags, (float)((int)p->flags & ~(int)qk::FL_NOTARGET));
			use (ck.late, p);
			use (ck.source, p);
			next (4.0f);
			return;
		case 3:
		{
			const Ent both[] = {ck.late, ck.source};
			for (const Ent e : both)
			{
				checkText (!lies (e) && e->maxs.z > 0.0f && e->solid == qk::SOLID_SLIDEBOX && e->enemy == p,
				           "... woken, it stands and comes for you (box %g, frame %g)",
				           e->maxs.z,
				           e->frame);
			}
			finish ();
			return;
		}
	}
}

} // namespace

namespace qc
{
// a counter's use: how often, and who fired it for our entities and for Copper's
void VR_CK_Count (Ent self)
{
	QG_VIEW& g = globals ();
	self.set (&qfields::count, self->count + 1.0f);
	self.set (&qfields::enemy, g.activator);
	self.set (&qfields::owner, g.cu_activator);
}

void VR_CopperKeysTest_Start (Ent, float ask)
{
	begin ();
	ck = {};
	ck.scene = (int)ask;
	ck.map = ck.scene == 40                                                  ? zombiesStep
	         : ck.scene == 39 && globals ().mapname == Str::engine ("d1m5")  ? fightStep
	         : ck.scene == 39 && globals ().mapname == Str::engine ("d2end") ? thrownStep
	         : ck.scene == 39                                                ? nameStep
	         : ck.scene == 38 && globals ().mapname == Str::engine ("d1m1")  ? jumpsStep
	         : ck.scene == 38 && globals ().mapname == Str::engine ("d2m4")  ? pillarStep
	         : ck.scene == 38                                                ? secretDoorStep
	         : globals ().mapname == Str::engine ("d2m6")                    ? d2m6Step
	         : globals ().mapname == Str::engine ("d2m8")                    ? changelevelStep
	         : globals ().mapname == Str::engine ("udob6")                   ? closedExitStep
	         : globals ().mapname == Str::engine ("d1end")                   ? messageStep
	         : ck.scene == 33                                                ? targetsStep
	         : ck.scene == 34                                                ? d1m9Step
	         : ck.scene == 37                                                ? ambushStep
	                                                                         : endStep;
	next (0.0f);
}

void VR_CopperKeysTest_Frame ()
{
	QG_VIEW& g = globals ();
	const Ent p = ofClass ("player");
	if (ck.step == 0 || p == g.world)
		return;
	if (ck.left != 0 && g.time + 5.0f < ck.at)
	{
		// (the next level, whose time starts over)
		ck.left = 0;
		ck.at = g.time + 1.0f;
		begin ();
	}
	if (g.time >= ck.at)
		ck.map (p);
}
} // namespace qc

#endif // QVR_TESTS
