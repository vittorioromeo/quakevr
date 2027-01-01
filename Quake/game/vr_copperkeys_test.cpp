// vr_copperkeys_test.cpp -- what a map built for Copper asks of Quake VR's own monsters, items, keys and weapons, and of
// Copper's Shub-Niggurath (vr_pickup_test 33 and up; Misc/quakevr/copperkeys_test.sh plays them in their maps):
//   33 (any map) target2, target3 and target4 of a taken item and a killed monster, at once and after a `delay`: all fired
//      in a Copper map, none of them in another. There, too: the player blamed when a monster kills one, a monster of ours
//      woken by Copper's trigger, and the phases' targets of Dwell's bosses left to them.
//   34 (d1m9) four doors shot open kill Shub (saved and loaded halfway), and the wall over the way out goes; (d2m6) each
//      of its ten dies of one blow. Neither ends the game.
//   35 (Underdark Overbright's end) her death shows the ending, a press leads to the start map.
//   36 the exits: (d2m8) target_changelevel's intermission ends at a press, in d2m9; (Underdark Overbright's udob2) a
//      secret exit closed until its button is shot, (udob6) one closed until its Chthon dies, zapped three times;
//      (d1end) an exit's message, a page after the statistics; (e1m7) id's own Chthon.
//   37 (Underdark Overbright's udob3) its grenade launcher taken: the ambush its target2 names comes.
//   38 keys that are a field's second name in Copper's code: (d1m1) a monster jump's `include` and `exclude`, and its
//      melee-only flag for our monsters; (d2m4) a target_state's `include`; (d2m8) a secret door's `t_length`.
//   39 Copper's spawners: (d1m5) its last fight, ten knights from two of them, up to its exit; one without end, its
//      `wait`; (d2end) knights thrown out of a pit; (dwelldm2) `netname`; (d1m4) one that comes where a player stands.
//   40 (d1m7) its zombies with Copper's flag 4 lie down, shootable, and get up when woken; one comes so by a trigger.
//   41 Copper's items: hidden until triggered (d1m9's keys, saved and loaded, and d1m3's, each by the map's own trigger),
//      hanging until a target_drop (d2m6), back after `wait` as often as `count` says (d1m5, d1m4), brought back by a
//      trigger (d1m2), or kept away by one (udob6); (e1m1) none of it in another map.
//   42 Dwell's keys (worldspawn `worldtype` 3 to 5: d1m4, d2m4, d2m6): each in its model, and no locked door silent.
//   43 (d1m5, loaded again with Enemy Count) the copies of its monsters fire no target.
//   44 (d1m1, d1m5, each loaded again with Randomized Enemies) the level's count, without the monsters for co-op only.
//   45 (Dwell's maps and the re-release's, each loaded again with Randomized Enemies) what waits for its trigger still
//      waits as another kind, nothing dies as the map starts, and each comes when called; (e1m1) Quake VR's own flag.
//   46 (the re-release's maps) the bodies a map lays out are no kills when gibbed, and a crucified zombie killed on its
//      wall is one of one more.
// Each level of a scene ends on "copperkeys: N passed, M failed", the scene on "copperkeys: scene over".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/copper_cu.h"
#include "decls/items.h"
#include "decls/vr_run.h"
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

constexpr int mostWaiting = 512;

// the test's state (not saved: a test's run, which goes on after its own save and load)
struct KeysState
{
	int scene = 0;
	int step = 0;
	float at = 0.0f; // the next step's time
	Ent source {}; // what fires, of a case with a delay
	Ent late {}; // what came by a trigger
	Ent beside {}; // the monster next to it
	int left = 0; // Shubs before; 1: on the way to another level
	void (*map) (Ent) = nullptr; // the scene's steps in this map
	float monsters = 0.0f;
	float total = 0.0f; // the level's monsters
	int kills = 0;
	int later = 0;
	int waiting = 0;
	int waitingOnes[mostWaiting] {}; // the monsters called, by their edicts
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

// a player's shot at the button that fires this
void shootButton (Ent p, const char* target)
{
	const Ent button = bi::find (globals ().world, fld::target, Str::engine (target));
	checkText (button != globals ().world && button->takedamage != 0.0f, "the button for %s can be shot", target);
	const game::SelfScope scope (p);
	qc::T_Damage (button, p, p, button->health + 1.0f);
}

Ent exitNamed (const char* targetname)
{
	Ent e = named (targetname);
	while (e != globals ().world && e->classname != Str::engine ("trigger_changelevel"))
		e = bi::find (e, fld::targetname, Str::engine (targetname));
	return e;
}

// udob6's: its Chthon woken, three times both prongs raised and the current switched on, all by the map's own triggers
void bossExitStep (Ent p)
{
	QG_VIEW& g = globals ();
	const Ent out = exitNamed ("cthon_dead");
	const Ent boss = ofClass ("monster_boss");
	constexpr int zaps = 3;
	constexpr int dead = 2 + 2 * zaps;
	if (ck.step == 1)
	{
		check (out != g.world && out->solid == qk::SOLID_NOT, "udob6's exit is closed");
		check (named ("cthon_dk") != g.world, "... there is what goes when its Chthon dies");
		ck.monsters = g.killed_monsters;
		fire (p, "showstart");
		next (3.0f);
	}
	else if (ck.step < dead)
	{
		const int zapped = (ck.step - 2) / 2;
		if (ck.step % 2 == 0)
		{
			checkText (boss != g.world && boss->health == (float)(zaps - zapped) && out->solid == qk::SOLID_NOT,
			           "%d of %d zaps: he lives (health %g), the exit is closed",
			           zapped,
			           zaps,
			           boss->health);
			shootButton (p, "leftprong");
			shootButton (p, "rightprong");
		}
		else
		{
			shootButton (p, "zappy");
		}
		next (4.0f);
	}
	else if (ck.step == dead)
	{
		check (boss == g.world, "the last zap: he dies");
		checkText (g.killed_monsters == ck.monsters + 1.0f, "... one kill more (%g, was %g)", g.killed_monsters, ck.monsters);
		check (named ("cthon_dk") == g.world, "... his killtarget is gone");
		check (out->solid == qk::SOLID_TRIGGER, "... the exit is open");
		walkInto (p, out);
		next (4.0f);
	}
	else if (ck.step == dead + 1)
	{
		checkText (g.intermission_running == 1.0f, "taken: the intermission (stage %g)", g.intermission_running);
		pressToLeave (p);
	}
	else
	{
		checkArrived ("start");
	}
}

// not a Copper map: id's Chthon and id's event_lightning, as ever
void idBossStep (Ent p)
{
	QG_VIEW& g = globals ();
	const Ent door = named ("t9");
	const Ent boss = ofClass ("monster_boss");
	constexpr int zaps = 3;
	constexpr int dead = 2 + 2 * zaps;
	if (ck.step == 1)
	{
		check (door != g.world, "e1m7 has the doors its Chthon's death opens");
		ck.lastPlace = door->origin;
		ck.monsters = g.killed_monsters;
		fire (p, "t4");
		next (3.0f);
	}
	else if (ck.step < dead)
	{
		const int zapped = (ck.step - 2) / 2;
		if (ck.step % 2 == 0)
		{
			checkText (boss != g.world && boss->health == (float)(zaps - zapped) && door->origin == ck.lastPlace,
			           "%d of %d zaps: he lives (health %g), the doors are closed",
			           zapped,
			           zaps,
			           boss->health);
			fire (p, "t12");
			fire (p, "t13");
			next (4.0f);
			return;
		}
		fire (p, "t14");
		next (6.0f);
	}
	else
	{
		check (boss == g.world && g.killed_monsters == ck.monsters + 1.0f, "the last zap: he dies, one kill more");
		check (door->origin != ck.lastPlace, "... and the doors open");
		finish ();
	}
}

// udob2's secret one, opened by a hidden button, which takes the other away
void secretExitStep (Ent p)
{
	QG_VIEW& g = globals ();
	const Ent out = exitNamed ("obvious");
	switch (ck.step)
	{
		case 1:
			check (out != g.world && out->solid == qk::SOLID_NOT, "udob2's secret exit is closed");
			check (exitNamed ("normexit") != g.world, "... the other is there");
			shootButton (p, "obvious");
			next (1.5f);
			return;
		case 2:
			check (out->solid == qk::SOLID_TRIGGER && exitNamed ("normexit") == g.world,
			       "its button shot: open, and the other gone");
			walkInto (p, out);
			next (4.0f);
			return;
		case 3:
			checkText (g.intermission_running == 1.0f, "taken: the intermission (stage %g)", g.intermission_running);
			pressToLeave (p);
			return;
		case 4:
			checkArrived ("udob7");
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
			check (bi::strlen (g.MG_intermissiontext) > 100.0f, "... its text waits for a press");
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
			// (one more, removed by a killtarget in its half a second)
			fire (p, "jumpdeterrent");
			for (Ent e = ofClass (kind); e != g.world; e = bi::find (e, fld::classname, Str::engine (kind)))
			{
				if (e->MG_deferred != 0.0f && e->nextthink > g.time)
					ck.late = e;
			}
			check (static_cast<bool> (ck.late), "triggered again: one on its way");
			if (ck.late)
				qc::cu_RemoveTarget (p, ck.late);
			checkText (g.total_monsters == ck.total + 3.0f,
			           "... killed by a killtarget before it came: out of the count (%g more, 3)",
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

Ent soldierAt (const glm::vec3& place)
{
	for (Ent e = ofClass ("monster_army"); e != globals ().world;
	     e = bi::find (e, fld::classname, Str::engine ("monster_army")))
	{
		if (((int)e->flags & (int)qk::FL_MONSTER) && e->health > 0.0f && e->MG_deferred == 0.0f &&
		    qbi::fabs (e->origin.x - place.x) < 40.0f && qbi::fabs (e->origin.y - place.y) < 40.0f)
			return e;
	}
	return {};
}

// d1m4's soldiers, whose spawners' flag 64 spares what stands there: not one that comes where a player does
void standStep (Ent p)
{
	QG_VIEW& g = globals ();
	switch (ck.step)
	{
		case 1:
			ck.source = named ("armyspawn");
			check (ck.source->classname == Str::engine ("vr_spawner"), "d1m4 has its spawners of soldiers");
			ck.monsters = g.killed_monsters;
			ck.kills = livingOf (fld::classname, "monster_army");
			bi::setorigin (p, ck.source->origin);
			fire (p, "armyspawn");
			next (0.6f);
			return;
		case 2:
		{
			checkText (livingOf (fld::classname, "monster_army") == ck.kills + 1 && g.killed_monsters == ck.monsters + 1.0f,
			           "the soldier that comes where a player stands dies of it, the other doesn't (%d more, %g killed)",
			           livingOf (fld::classname, "monster_army") - ck.kills,
			           g.killed_monsters - ck.monsters);
			const glm::vec3 at = p->origin + glm::vec3 (0.0f, 0.0f, 1.0f);
			bi::tracebox (at, p->mins, p->maxs, at, 0.0f, p);
			check (p->health > 0.0f && g.trace_startsolid == 0.0f, "... the player lives, and is not stuck in it");
			// (what the trigger brought last, alive)
			for (Ent e = ofClass ("monster_army"); e != g.world;
			     e = bi::find (e, fld::classname, Str::engine ("monster_army")))
			{
				if (livingMonster (e))
					ck.late = e;
			}
			const game::SelfScope scope (p);
			qc::T_Damage (ck.late, p, p, ck.late->health + 20.0f);
			next (1.5f);
			return;
		}
		case 3:
			ck.total = g.total_monsters;
			checkText (((int)ck.late->flags & (int)qk::FL_MONSTER) && ck.late->health <= 0.0f,
			           "a dead soldier (health %g)",
			           ck.late->health);
			qc::cu_RemoveTarget (p, ck.late);
			checkText (g.total_monsters == ck.total,
			           "... its corpse a killtarget's: the level's monsters stay %g (%g)",
			           ck.total,
			           g.total_monsters);
			// (two more; the first steps aside for the next)
			bi::setorigin (p, ck.source->origin + glm::vec3 (0.0f, 96.0f, 0.0f));
			fire (p, "armyspawn");
			next (0.6f);
			return;
		case 4:
			ck.beside = soldierAt (ck.source->origin);
			check (ck.beside && ck.beside->takedamage != 0.0f, "one comes with no player in its place");
			if (ck.beside)
				bi::setorigin (ck.beside, ck.source->origin + glm::vec3 (100.0f, 0.0f, 24.0f));
			ck.monsters = g.killed_monsters;
			fire (p, "armyspawn");
			next (0.04f);
			return;
		case 5:
			ck.late = soldierAt (ck.source->origin);
			check (ck.late && ck.late != ck.beside && ck.late->takedamage == 0.0f, "... another after it, not yet awake");
			if (ck.late && ck.beside)
				bi::setorigin (ck.beside,
				               ck.late->origin + glm::vec3 (ck.late->maxs.x - ck.beside->mins.x + 2.0f, 0.0f, 0.0f));
			next (0.3f);
			return;
		case 6:
			checkText (ck.late->health > 0.0f && ck.beside->health > 0.0f && g.killed_monsters == ck.monsters,
			           "... the first steps beside it: both live (%g and %g health)",
			           ck.late->health,
			           ck.beside->health);
			finish ();
			return;
	}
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

// ---- 41: the items

bool there (Ent item)
{
	return item && item->model != Str {} && item->solid != qk::SOLID_NOT;
}

// taken by a touch, of a player who can use it
void take (Ent p, Ent item)
{
	p.set (&qfields::health, 50.0f);
	p.set (&qfields::ammo_shells, 0.0f);
	p.set (&qfields::ammo_nails, 0.0f);
	p.set (&qfields::ammo_rockets, 0.0f);
	qc::VR_ITT_Touch (p, item);
}

// the item of this name (a trigger's flash may have it too)
Ent itemNamed (const char* name)
{
	Ent e = named (name);
	while (e != globals ().world && ((int)e->flags & (int)qk::FL_ITEM) == 0)
		e = bi::find (e, fld::targetname, Str::engine (name));
	return e;
}

// an item that only Copper's box finds a floor for, still where the map put it (our boxes stand centred: 16 units off)
void checkPlaced (const char* cls, float x, float y)
{
	Ent e = ofClass (cls);
	while (e != globals ().world && (qbi::fabs (e->origin.x - x) > 20.0f || qbi::fabs (e->origin.y - y) > 20.0f))
		e = bi::find (e, fld::classname, Str::engine (cls));
	checkText (e != globals ().world, "%s at %g %g is there", cls, x, y);
}

// each item of this name: how many there are, how many of them can be seen
struct Seen
{
	int all = 0;
	int shown = 0;
};

Seen seen (const char* name)
{
	Seen s;
	for (Ent e = named (name); e != globals ().world; e = bi::find (e, fld::targetname, Str::engine (name)))
	{
		if (((int)e->flags & (int)qk::FL_ITEM) == 0)
			continue;
		++s.all;
		s.shown += there (e);
	}
	return s;
}

// ones hidden until triggered: d1m9's silver key, after a fight that a button begins, and its gold one, which hangs in the
// air, after another begun by a Quad Damage. Saved and loaded before they come, and brought by the map's own triggers.
void hiddenKeysStep (Ent p)
{
	const Ent silver = named ("dropsilverkey");
	const Ent gold = named ("key2spawnreveal");
	switch (ck.step)
	{
		case 1:
			check (silver && gold && !there (silver) && !there (gold), "d1m9: its silver key and its gold key are hidden");
			checkPlaced ("item_rockets", 1980.0f, -976.0f);
			bi::localcmd (Str::engine ("save copperkeys_items\nload copperkeys_items\n"));
			next (1.5f);
			return;
		case 2:
			check (!there (silver) && !there (gold), "... and in a loaded game");
			use (bi::find (globals ().world, fld::cu_target2, Str::engine ("lilextension")), p);
			take (p, bi::find (globals ().world, fld::target, Str::engine ("slag")));
			next (2.0f);
			return;
		case 3:
			ck.kills = killThose (p, "defeated");
			ck.later = killThose (p, "countoutdoor");
			next (11.0f);
			return;
		case 4:
			ck.later += killThose (p, "countoutdoor");
			checkText (ck.kills == 2 && there (silver), "... the silver one comes after a fight (%d killed, 2)", ck.kills);
			next (5.0f);
			return;
		case 5:
			checkText (ck.later == 8 && there (gold), "... the gold one after another (%d killed, 8)", ck.later);
			checkText (gold->origin.z == -936.0f && gold->movetype == qk::MOVETYPE_NONE,
			           "... it hangs where the map put it (%g, -936)",
			           gold->origin.z);
			take (p, silver);
			take (p, gold);
			check (!there (silver) && !there (gold), "... and both can be taken");
			finish ();
			return;
	}
}

// boxes of ammo hidden until triggered: how many, and how many of those (or of the ones there) have had their throw of the
// dice for a gun beside them
struct Rolled
{
	int hidden = 0;
	int rolled = 0;
	int thereUnrolled = 0;
};

Rolled rolledBoxes ()
{
	Rolled r;
	const Ent world = globals ().world;
	for (Ent e = bi::nextent (world); e != world; e = bi::nextent (e))
	{
		if (!qc::IsAmmoBox (e))
			continue;
		r.hidden += !there (e);
		r.rolled += !there (e) && e->vr_ammobox_rolls != 0.0f;
		r.thereUnrolled += there (e) && e->vr_ammobox_rolls != 1.0f;
	}
	return r;
}

// d1m3's: the gold key by a button, the silver one 20 seconds after its Quad Damage is taken. Its hidden boxes of ammo: no
// gun beside one before it comes.
void quadKeysStep (Ent p)
{
	QG_VIEW& g = globals ();
	const Rolled boxes = rolledBoxes ();
	const Ent silver = itemNamed ("silverkey");
	const Ent gold = itemNamed ("goldkey");
	switch (ck.step)
	{
		case 1:
			check (silver && gold && !there (silver) && !there (gold), "d1m3: its silver key and its gold key are hidden");
			ck.waiting = boxes.hidden;
			checkText (boxes.hidden > 20 && boxes.rolled == 0 && boxes.thereUnrolled == 0,
			           "... %d boxes of ammo too (over 20), %d with a gun thrown for (0); of those there %d without (0)",
			           boxes.hidden,
			           boxes.rolled,
			           boxes.thereUnrolled);
			use (bi::find (globals ().world, fld::target, Str::engine ("fbsilverbutton")), p);
			take (p, bi::find (globals ().world, fld::target, Str::engine ("fbquadstart")));
			next (2.0f);
			return;
		case 2:
			check (there (gold) && !there (silver), "... its button brings the gold one");
			checkText (boxes.hidden == ck.waiting - 2 && boxes.rolled == 0 && boxes.thereUnrolled == 0,
			           "... and two of the boxes (%d), which may bring a gun as any (%d without)",
			           ck.waiting - boxes.hidden,
			           boxes.thereUnrolled);
			// (in deathmatch no box of a map throws for a gun)
			for (Ent e = bi::nextent (g.world); e != g.world; e = bi::nextent (e))
			{
				if (!qc::IsAmmoBox (e) || there (e) || e->use != game::Fn (fnum::VR_CU_ItemAppear))
					continue;
				g.deathmatch = 1.0f;
				use (e, p);
				g.deathmatch = 0.0f;
				check (there (e) && e->vr_ammobox_rolls == 0.0f, "... in deathmatch a box comes without a throw for a gun");
				break;
			}
			next (19.5f);
			return;
		case 3:
			check (there (silver), "... its Quad Damage the silver one");
			finish ();
			return;
	}
}

// d2m6's gold key hangs until a target_drop lets it fall
void droppedKeyStep (Ent p)
{
	const Ent key = named ("goldkeydroop");
	if (ck.step == 1)
	{
		checkText (there (key) && key->origin.z == -1964.0f, "d2m6's gold key hangs (%g, -1964)", key->origin.z);
		checkPlaced ("weapon_supernailgun", 200.0f, -2760.0f);
		fire (p, "droopkey");
		next (3.0f);
		return;
	}
	checkText (there (key) && key->origin.z < -1964.0f && qbi::vlen (key->velocity) < 1.0f,
	           "... a target_drop lets it fall to what is under it (%g)",
	           key->origin.z);
	finish ();
}

// `count` of 2 and `wait`: it comes back once
void countedStep (Ent p)
{
	if (ck.step == 1)
	{
		for (Ent e = ofClass ("item_health"); e != globals ().world && !ck.source;
		     e = bi::find (e, fld::classname, Str::engine ("item_health")))
		{
			if (e->count == 2.0f)
				ck.source = e;
		}
		check (there (ck.source) && ck.source->wait == 20.0f, "d1m5: a health box with `count` 2 and `wait` 20");
		ck.source.set (&qfields::wait, 0.5f);
	}
	if (ck.step == 1 || ck.step == 3)
	{
		take (p, ck.source);
		check (!there (ck.source), ck.step == 1 ? "... taken" : "... taken again");
		next (1.0f);
		return;
	}
	if (ck.step == 2)
	{
		check (there (ck.source), "... it comes back");
		next (0.0f);
		return;
	}
	check (!there (ck.source), "... but once");
	finish ();
}

// d1m2's old trick, `use` "SUB_regen": there from the start, back when a relay it fires as it is taken triggers it
void regenStep (Ent p)
{
	const Ent box = named ("h1");
	if (ck.step == 1)
	{
		check (there (box), "d1m2: a health box that a trigger brings back is there at first");
		take (p, box);
		check (!there (box), "... taken");
		fire (p, "h1");
		next (0.5f);
		return;
	}
	check (there (box), "... back when triggered");
	finish ();
}

// d1m4's nails: two boxes that a trigger brings, each once (`count` 1, as -4, one a player, alone), though they have a `wait`
void onceStep (Ent p)
{
	const Ent first = bi::find (named ("nails"), fld::targetname, Str::engine ("nails"));
	const Ent boxes[] = {named ("nails"), first};
	if (ck.step == 1)
	{
		const Seen s = seen ("nails");
		checkText (s.all == 2 && s.shown == 0, "d1m4: %d of its %d boxes of nails to be seen (0 of 2)", s.shown, s.all);
		fire (p, "nails");
		next (1.0f);
		return;
	}
	if (ck.step == 2)
	{
		checkText (seen ("nails").shown == 2, "... triggered, %d are there (2)", seen ("nails").shown);
		boxes[1].set (&qfields::count, -4.0f);
		for (Ent e : boxes)
		{
			e.set (&qfields::wait, 0.5f);
			take (p, e);
		}
		checkText (seen ("nails").shown == 0, "... taken, %d are left (0)", seen ("nails").shown);
		next (1.5f);
		return;
	}
	checkText (seen ("nails").shown == 0, "... for good: %d came back (0)", seen ("nails").shown);
	finish ();
}

// udob6's Pentagram: a trigger brings it, `wait` brings it back, another trigger ends that
void switchedStep (Ent p)
{
	const Ent pent = itemNamed ("exitpent");
	switch (ck.step)
	{
		case 1:
			check (pent && !there (pent), "udob6's Pentagram is hidden");
			fire (p, "exitpent");
			next (1.0f);
			return;
		case 2:
			checkText (there (pent) && pent->origin.z == 72.0f,
			           "... triggered, it hangs where the map put it (%g, 72)",
			           pent->origin.z);
			pent.set (&qfields::wait, 0.5f);
			take (p, pent);
			check (!there (pent), "... taken");
			next (1.0f);
			return;
		case 3:
			check (there (pent), "... back after its `wait`");
			take (p, pent);
			fire (p, "exitpent");
			next (1.0f);
			return;
		case 4:
			check (!there (pent), "... triggered again, it stays away");
			finish ();
			return;
	}
}

// in a map that isn't Copper's: flag 4, a `count` and a trigger's target change nothing
void plainItemStep (Ent p)
{
	if (ck.step == 1)
	{
		const Ent e = bi::spawn ();
		e.set (&qfields::classname, Str::engine ("item_health"));
		e.set (&qfields::targetname, Str::engine (counters[0]));
		e.set (&qfields::spawnflags, 4.0f);
		e.set (&qfields::count, 1.0f);
		e.set (&qfields::wait, 0.5f);
		bi::setorigin (e, p->origin + glm::vec3 (0.0f, 0.0f, 40.0f));
		ck.source = e;
		ck.late = bi::spawn ();
		ck.late.set (&qfields::classname, Str::engine ("trigger_relay"));
		ck.late.set (&qfields::target, Str::engine (counters[0]));
		const game::SelfScope scope (e);
		qc::item_health (e);
		next (2.0f);
		return;
	}
	if (ck.step == 2)
	{
		checkText (there (ck.source) && ck.source->origin.z < p->origin.z + 20.0f,
		           "not a Copper map: an item with Copper's keys is there, on the floor (%g over the player)",
		           ck.source->origin.z - p->origin.z);
		take (p, ck.source);
		next (1.0f);
		return;
	}
	check (there (ck.source), "... and comes back after its `wait`, whatever its `count`");
	bi::remove (ck.source);
	bi::remove (ck.late);
	finish ();
}

// ---- 42: Dwell's keys

// Dwell's keys: of its own model, silver and gold two skins of it; and each locked door says which key it needs
void dwellKeysStep (Ent)
{
	const Str map = globals ().mapname;
	const char* model = map == Str::engine ("d1m4")   ? "progs/e1/key_scarab.mdl"
	                    : map == Str::engine ("d2m4") ? "progs/e2/key_hexen.mdl"
	                                                  : "progs/e2/key_crystal.mdl";
	const Ent world = globals ().world;
	int keys = 0;
	int right = 0;
	for (Ent e = bi::nextent (world); e != world; e = bi::nextent (e))
	{
		const bool gold = e->classname == Str::engine ("item_key2");
		if (!gold && e->classname != Str::engine ("item_key1"))
			continue;
		++keys;
		// (hidden until triggered: its model kept)
		const Str drawn = e->model.empty () ? e->mdl : e->model;
		right += drawn == Str::engine (model) && e->skin == (float)gold;
	}
	checkText (keys > 0 && right == keys, "%s: %d of %d keys", model, right, keys);
	int doors = 0;
	int silent = 0;
	for (Ent e = ofClass ("func_door"); e != world; e = bi::find (e, fld::classname, Str::engine ("func_door")))
	{
		if (e->items != 0.0f && e->owner == e)
		{
			++doors;
			silent += e->message.empty ();
		}
	}
	checkText (silent == 0, "... %d locked doors, %d of them silent (0)", doors, silent);
	finish ();
}

// ---- 43: with Enemy Count, its copies fire nothing: what counts a fight's dead would end it early

void copiesStep (Ent)
{
	QG_VIEW& g = globals ();
	if (ck.step == 1)
	{
		// (copied as the map loads)
		bi::localcmd (Str::engine ("vr_run_enemycount 2\nmap d1m5\n"));
		ck.left = 1;
		next (10.0f);
		return;
	}
	int copies = 0;
	int firing = 0;
	int originals = 0;
	for (Ent e = bi::nextent (g.world); e != g.world; e = bi::nextent (e))
	{
		if (e->vr_run_kind.empty ())
			continue;
		const bool more = !e->cu_target2.empty () || !e->cu_target3.empty () || !e->cu_target4.empty ();
		const bool copy = e->vr_run_copy != 0.0f;
		copies += copy;
		firing += copy && (more || !e->target.empty () || !e->killtarget.empty ());
		originals += more && !copy;
	}
	checkText (originals == 2, "d1m5 with Enemy Count: %d monsters with more than one target (2)", originals);
	checkText (copies > 20 && firing == 0, "... %d copies (over 20), %d of them with a target (0)", copies, firing);
	bi::localcmd (Str::engine ("vr_run_enemycount 0\n"));
	finish ();
}

// ---- 44: with monsters for co-op only among them, the level's count is of those that are there, whatever Randomized
// Enemies makes of them

struct Total
{
	const char* map;
	float monsters; // (in the map's own text: Normal, one player, a spawner's with its `count`)
	const char* again;
};
constexpr Total totals[] = {{"d1m1", 89.0f, "vr_run_enemyrandom 1\nmap d1m1\n"},
                            {"d1m5", 120.0f, "vr_run_enemyrandom 1\nmap d1m5\n"}};

void totalsStep (Ent)
{
	QG_VIEW& g = globals ();
	const bool swapped = ck.step == 2;
	for (const Total& t : totals)
	{
		if (g.mapname != Str::engine (t.map))
			continue;
		checkText (g.total_monsters == t.monsters,
		           "%s%s: %g monsters to kill (%g)",
		           t.map,
		           swapped ? " with Randomized Enemies" : "",
		           g.total_monsters,
		           t.monsters);
		check (qc::VR_Run_EnemiesCheck (0.0f, swapped ? 1.0f : 0.0f) != 0.0f, "... as many as are there");
		if (!swapped)
		{
			bi::localcmd (Str::engine (t.again));
			ck.left = 1;
			next (10.0f);
			return;
		}
	}
	bi::localcmd (Str::engine ("vr_run_enemyrandom 0\n"));
	finish ();
}

// ---- 45: what waits for its trigger still does as another kind of Randomized Enemies', and comes by it

// A monster that isn't there yet.
bool waits (Ent e)
{
	return e->MG_deferred != 0.0f;
}

void waitsStep (Ent p)
{
	QG_VIEW& g = globals ();
	if (ck.step == 1 || ck.step == 2)
	{
		int waiting = 0;
		int kinds = 0;
		for (Ent e = bi::nextent (g.world); e != g.world; e = bi::nextent (e))
		{
			waiting += waits (e);
			kinds += waits (e) && e->ad_classtype != 0.0f;
		}
		if (ck.step == 1)
		{
			ck.waiting = waiting;
			ck.monsters = g.total_monsters;
			q_snprintf (ck.text, sizeof ck.text, "vr_run_enemyrandom 1\nmap %s\n", g.mapname.c_str ());
			bi::localcmd (Str::engine (ck.text));
			ck.left = 1;
			next (10.0f);
			return;
		}
		checkText (waiting == ck.waiting && kinds > 0,
		           "%s with Randomized Enemies: %d monsters wait for their triggers (%d), %d of them AD's kinds",
		           g.mapname.c_str (),
		           waiting,
		           ck.waiting,
		           kinds);
		checkText (g.total_monsters == ck.monsters && g.killed_monsters == 0.0f,
		           "... %g monsters to kill (%g), %g killed as the map starts (0)",
		           g.total_monsters,
		           ck.monsters,
		           g.killed_monsters);
		check (qc::VR_Run_EnemiesCheck (0.0f, 1.0f) != 0.0f, "... as many as are there");
		// each called, as its trigger would (a spawner's by the spawner); he can be seen, for those that come awake
		p.set (&qfields::flags, (float)((int)p->flags & ~(int)qk::FL_NOTARGET));
		ck.later = 0;
		for (Ent e = bi::nextent (g.world); e != g.world; e = bi::nextent (e))
		{
			if (waits (e) && !e->targetname.empty () && ck.later < mostWaiting)
				ck.waitingOnes[ck.later++] = e.ofs ();
		}
		for (int i = 0; i < ck.later; ++i)
		{
			const Ent e (ck.waitingOnes[i]);
			const game::SelfScope scope (e);
			g.activator = p;
			game::call (e->use);
		}
		next (8.0f);
		return;
	}
	int still = 0;
	int came = 0;
	int dead = 0;
	int angry[2] = {0, 0}; // (the map's own kinds and the expansions'; AD's)
	int asleep[2] = {0, 0};
	for (int i = 0; i < ck.later; ++i)
	{
		const Ent e (ck.waitingOnes[i]);
		// (one that spares what stands in its place waits for that to leave)
		if (waits (e))
		{
			const bool held = qc::cu_find_touching (e, 1.0f) != g.world;
			still += !held;
			if (!held)
				Con_Printf ("copperkeys: still waiting: %s (the map's %s) at %g %g %g\n",
				            e->classname.c_str (),
				            e->vr_run_mapclass.c_str (),
				            e->origin.x,
				            e->origin.y,
				            e->origin.z);
			continue;
		}
		if (e->health <= 0.0f)
		{
			++dead;
			continue;
		}
		++came;
		if (qc::CU_Rules () && ((int)e->vr_run_kindflags & (int)qk::cu_SPAWN_INSTAWAKE) != 0)
		{
			const int ad = e->ad_classtype != 0.0f;
			++angry[ad];
			asleep[ad] += e->enemy == g.world;
		}
	}
	checkText (still == 0 && came > 0, "... called: %d came, %d died where others came, %d still wait (0)", came, dead, still);
	checkText (asleep[1] * 2 <= angry[1],
	           "... of those that come awake, asleep by now: %d of %d of AD's kinds (at most half), %d of %d others",
	           asleep[1],
	           angry[1],
	           asleep[0],
	           angry[0]);
	p.set (&qfields::flags, (float)((int)p->flags | (int)qk::FL_NOTARGET));
	bi::localcmd (Str::engine ("vr_run_enemyrandom 0\n"));
	finish ();
}

// (e1m1) Quake VR's own trigger-spawned monsters, by flags only its spawn functions of id's monsters know
void ownWaitsStep (Ent)
{
	bi::cvar_set (Str::engine ("vr_run_enemyrandom"), Str::engine ("2"));
	int swapped[2] = {0, 0};
	for (int i = 0; i < 80; ++i)
	{
		const Ent e = bi::spawn ();
		e.set (&qfields::classname, Str::engine ("monster_army"));
		e.set (&qfields::origin, glm::vec3 ((float)i * 64.0f, 0.0f, 0.0f));
		e.set (&qfields::spawnflags, i % 2 == 0 ? 0.0f : qk::SPAWNFLAG_TRIGGER_SPAWN);
		qc::VR_Run_MonsterSpawning (e);
		swapped[i % 2] += e->classname != Str::engine ("monster_army");
		bi::remove (e);
	}
	bi::cvar_set (Str::engine ("vr_run_enemyrandom"), Str::engine ("0"));
	checkText (swapped[0] > 20 && swapped[1] == 0,
	           "Randomized Enemies: %d of 40 grunts are other kinds (over 20), %d of 40 that wait by Quake VR's flag (0)",
	           swapped[0],
	           swapped[1]);
	finish ();
}

// ---- 46: the re-release's bodies and its crucified zombies: as many kills as the level counts, whatever is struck

void strike (Ent target, Ent by, float damage)
{
	if (target->takedamage != 0.0f)
		qc::T_Damage (target, by, by, damage);
}

void bodiesStep (Ent p)
{
	QG_VIEW& g = globals ();
	if (ck.step == 1)
	{
		check (qc::VR_Run_EnemiesCheck (0.0f, 0.0f) != 0.0f, "as many monsters there as the level counts");
		ck.monsters = g.total_monsters;
		ck.total = g.killed_monsters;
		ck.later = 0;
		for (Ent e = bi::nextent (g.world); e != g.world; e = bi::nextent (e))
		{
			if (e->vr_corpse_placed != 0.0f && ck.later < mostWaiting)
				ck.waitingOnes[ck.later++] = e.ofs ();
		}
		// (each struck twice, then gibbed)
		for (int i = 0; i < ck.later; ++i)
		{
			const Ent body (ck.waitingOnes[i]);
			strike (body, p, 5.0f);
			strike (body, p, 5.0f);
			strike (body, p, 2000.0f);
		}
		next (1.0f);
		return;
	}
	if (ck.step == 2)
	{
		int whole = 0;
		for (int i = 0; i < ck.later; ++i)
			whole += Ent (ck.waitingOnes[i])->vr_corpse_placed != 0.0f;
		checkText (ck.later > 0 && whole == 0 && g.killed_monsters == ck.total && g.total_monsters == ck.monsters,
		           "%s: %d bodies struck and gibbed (%d still whole): %g kills more (0), %g monsters more (0)",
		           g.mapname.c_str (),
		           ck.later,
		           whole,
		           g.killed_monsters - ck.total,
		           g.total_monsters - ck.monsters);
		// each crucified zombie killed on its wall, and one plain monster
		ck.later = 0;
		for (Ent e = bi::find (g.world, fld::classname, Str::engine ("monster_zombie")); e != g.world;
		     e = bi::find (e, fld::classname, Str::engine ("monster_zombie")))
		{
			if (((int)e->spawnflags & 1) == 0 || ((int)e->flags & (int)qk::FL_MONSTER) != 0)
				continue;
			++ck.later;
			strike (e, p, 2000.0f);
		}
		ck.late = Ent {};
		for (Ent e = bi::nextent (g.world); e != g.world && !ck.late; e = bi::nextent (e))
		{
			if (((int)e->flags & (int)qk::FL_MONSTER) != 0 && e->health > 0.0f && e->health < 100.0f &&
			    e->takedamage != 0.0f && e->classname != Str::engine ("monster_zombie"))
				ck.late = e;
		}
		if (ck.late)
			strike (ck.late, p, ck.late->health + 1.0f);
		next (5.0f);
		return;
	}
	if (ck.step == 3)
	{
		// (its own body, struck and gibbed)
		if (ck.late)
		{
			strike (ck.late, p, 5.0f);
			strike (ck.late, p, 2000.0f);
		}
		next (1.0f);
		return;
	}
	checkText (ck.late && g.killed_monsters - ck.total == (float)(ck.later + 1) &&
	               g.total_monsters - ck.monsters == (float)ck.later,
	           "... %d crucified zombies and a monster killed, its body gibbed: %g kills more (%d), %g monsters more (%d)",
	           ck.later,
	           g.killed_monsters - ck.total,
	           ck.later + 1,
	           g.total_monsters - ck.monsters,
	           ck.later);
	finish ();
}

struct Scene
{
	const char* map;
	void (*steps) (Ent);
};
constexpr Scene itemScenes[] = {{"d1m9", hiddenKeysStep},
                                {"d1m3", quadKeysStep},
                                {"d2m6", droppedKeyStep},
                                {"d1m5", countedStep},
                                {"d1m2", regenStep},
                                {"d1m4", onceStep},
                                {"udob6", switchedStep},
                                {"e1m1", plainItemStep}};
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
	         : ck.scene == 39 && globals ().mapname == Str::engine ("d1m4")  ? standStep
	         : ck.scene == 39                                                ? nameStep
	         : ck.scene == 38 && globals ().mapname == Str::engine ("d1m1")  ? jumpsStep
	         : ck.scene == 38 && globals ().mapname == Str::engine ("d2m4")  ? pillarStep
	         : ck.scene == 38                                                ? secretDoorStep
	         : globals ().mapname == Str::engine ("d2m6")                    ? d2m6Step
	         : globals ().mapname == Str::engine ("d2m8")                    ? changelevelStep
	         : globals ().mapname == Str::engine ("udob6")                   ? bossExitStep
	         : globals ().mapname == Str::engine ("udob2")                   ? secretExitStep
	         : globals ().mapname == Str::engine ("e1m7")                    ? idBossStep
	         : globals ().mapname == Str::engine ("d1end")                   ? messageStep
	         : ck.scene == 33                                                ? targetsStep
	         : ck.scene == 34                                                ? d1m9Step
	         : ck.scene == 37                                                ? ambushStep
	                                                                         : endStep;
	for (const Scene& s : itemScenes)
	{
		if (ck.scene == 41 && globals ().mapname == Str::engine (s.map))
			ck.map = s.steps;
	}
	if (ck.scene == 42)
		ck.map = dwellKeysStep;
	if (ck.scene == 43)
		ck.map = copiesStep;
	if (ck.scene == 44)
		ck.map = totalsStep;
	if (ck.scene == 46)
		ck.map = bodiesStep;
	if (ck.scene == 45)
		ck.map = globals ().mapname == Str::engine ("e1m1") ? ownWaitsStep : waitsStep;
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
