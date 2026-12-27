// vr_achieve_test.cpp -- "vr_achievements_test": each kind of condition of the achievements (vr_achieve.h) through the game's
// own functions, what would be told only counted; then two told for real, for the client's list (vr_achievements). Needs
// e1m1 at skill 3 (Misc/quakevr/achievements_test.sh). It also says that Steam was not contacted.
#include "game_rt.h"
#include "common.h"
#include "console.h"
#include "steam.h"
#include "strl_fn.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_stealth.h"
#include "gview/vr_achieve_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_consts.h"
#include "vr_achieve.h"
#include "vr/vr_progs.hpp"
#include "vr/vr_testkit.hpp"

#include "Zancle/Base/Strcmp.hpp"

#ifdef QVR_TESTS

using game::Ent;
using game::Str;

namespace achieve
{
namespace
{
constexpr const char* testName = "achievements_test";

// The level's name for a while: the conditions ask it, nothing else here does.
class MapScope
{
public:
	explicit MapScope (const char* name)
	{
		q_strlcpy (old_, sv.name, sizeof (old_));
		q_strlcpy (sv.name, name, sizeof (sv.name));
	}
	~MapScope ()
	{
		q_strlcpy (sv.name, old_, sizeof (sv.name));
	}
	MapScope (const MapScope&) = delete;
	MapScope& operator= (const MapScope&) = delete;

private:
	char old_[MAX_QPATH];
};

struct Test
{
	qvr::testkit::Tally tally;
	Told told {};

	// What was told since the last ask is `name` (null: nothing) alone, to `who` (world: everyone).
	void only (const char* what, const char* name, Ent who = Ent ())
	{
		const bool ok = name ? told.count == 1 && !ZA_STRCMP (told.name[0], name) && told.to[0] == who : told.count == 0;
		if (!tally.check (ok, testName, what))
		{
			Con_Printf ("achievements_test: ... told %d: %s\n", told.count, told.count ? told.name[0] : "-");
		}
		told.count = 0;
	}

	void both (const char* what, const char* first, const char* second)
	{
		tally.check (told.count == 2 && !ZA_STRCMP (told.name[0], first) && !ZA_STRCMP (told.name[1], second), testName, what);
		told.count = 0;
	}
};

void trigger (Ent player, const char* classname, const char* text)
{
	const Ent t (game::bi::spawn ().ofs ());
	t.set (&qfields::classname, Str::engine (classname));
	t.set (&qfields::message, Str::engine (text));
	t.set (&qfields::enemy, player);
	const game::SelfScope scope (t);
	qc::multi_trigger ();
}

[[nodiscard]] Ent livingMonster (int nth)
{
	for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
	{
		const Ent e (EDICT_TO_PROG (EDICT_NUM (i)));
		if (!EDICT_NUM (i)->free && ((int)e->flags & (int)qk::FL_MONSTER) && e->health > 0.0f && e->deadflag == 0.0f &&
		    nth-- == 0)
		{
			return e;
		}
	}
	return Ent ();
}

void secrets (Test& t, Ent player)
{
	trigger (player, "trigger_secret", "");
	t.only ("a secret, to its finder", "ACH_FIND_SECRET", player);
	trigger (player, "trigger_multiple", "The Dopefish Lives!");
	t.only ("the dopefish's words on another map", nullptr);
	{
		const MapScope map ("e2m3");
		trigger (player, "trigger_multiple", "The Dopefish Lives!");
		t.only ("the dopefish", "ACH_FIND_DOPEFISH", player);
		trigger (player, "trigger_multiple", "$map_dopefish");
		t.only ("the dopefish, the rerelease's map", "ACH_FIND_DOPEFISH", player);
	}
	constexpr const char* others[] = {"vrstart", "nosuchmap"};
	for (const char* other : others)
	{
		const MapScope map (other);
		trigger (player, "trigger_secret", "");
		t.only ("a secret on a map that isn't id's", nullptr);
	}
}

void kills (Test& t, Ent player)
{
	const Ent a = livingMonster (0);
	const Ent b = livingMonster (1);
	const Ent c = livingMonster (2);
	const Ent d = livingMonster (3);
	if (!t.tally.check (d != Ent (), testName, "four living monsters"))
	{
		return;
	}
	qc::T_Damage (a, b, b, 1000.0f);
	t.only ("a monster killed by another", "ACH_FRIENDLY_FIRE");
	qc::T_Damage (c, player, player, 1000.0f);
	t.only ("a monster killed by the player", nullptr);

	// a shambler in the last one's shape: hit, alive, by at least what it has left
	d.set (&qfields::classname, Str::engine ("monster_shambler"));
	const float weapon = player->weapon;
	const auto hit = [&] (float wid, float bolts, float health, float damage)
	{
		d.set (&qfields::health, health);
		d.set (&qfields::vr_ach_bolts, bolts);
		player.set (&qfields::weapon, wid);
		qc::VR_DamageCredit_SetWeapon (player, wid);
		qc::T_Damage (d, player, player, damage);
	};
	hit (4.0f, 0.0f, 500.0f, 20.0f);
	t.only ("a shambler hit lightly", nullptr);
	hit (4.0f, 0.0f, 500.0f, 400.0f);
	t.only ("a shambler that never cast", "ACH_SHAMBLER_DANCE", player);
	hit (4.0f, 1.0f, 500.0f, 400.0f);
	t.only ("a shambler that cast", nullptr);
	hit (2.0f, 1.0f, 500.0f, 400.0f);
	t.only ("a shambler by the axe", "ACH_CLOSE_SHAVE", player);
	hit (13.0f, 1.0f, 500.0f, 400.0f);
	t.only ("a shambler by the sword", nullptr);
	player.set (&qfields::weapon, weapon);

	achieve::spawned (player);
	qc::T_Damage (player, b, b, 5.0f);
	t.tally.check (player->vr_ach_hurt == 1.0f, testName, "a hurt player");
}

void discharges (Test& t, Ent player)
{
	const Ent other (game::bi::spawn ().ofs ());
	other.set (&qfields::classname, Str::engine ("player"));
	other.set (&qfields::netname, Str::engine ("other"));
	const float weapon = player->weapon;
	const float water = player->waterlevel;
	player.set (&qfields::weapon, 11.0f);
	player.set (&qfields::waterlevel, 2.0f);
	constexpr bool pentagrams[] = {false, true};
	for (const bool pentagram : pentagrams)
	{
		player.set (&qfields::invincible_finished, pentagram ? 1.0f : 0.0f);
		qc::ClientObituary (player, other, player);
		t.only (pentagram ? "a discharge survived" : "a discharge without the pentagram",
		        pentagram ? "ACH_SURVIVE_DISCHARGE" : nullptr,
		        player);
	}
	player.set (&qfields::invincible_finished, 0.0f);
	player.set (&qfields::weapon, weapon);
	player.set (&qfields::waterlevel, water);
	game::bi::remove (other);
}

void shots (Test& t, Ent player)
{
	constexpr float wids[] = {0.0f, 2.0f, 13.0f, 4.0f}; // fist, axe, sword, shotgun
	for (const float wid : wids)
	{
		achieve::spawned (player);
		qc::VR_Stealth_Shot (player, wid);
		t.tally.check (player->vr_ach_fired == (wid == 4.0f ? 1.0f : 0.0f), testName, "what counts as a shot");
		levelEndOf ({0, "e1m1", "e1m2", 3.0f, true});
		t.only ("the first level at nightmare", wid == 4.0f ? nullptr : "ACH_PACIFIST", player);
	}
}

void levels (Test& t, Ent player)
{
	achieve::spawned (player);
	levelEndOf ({0, "e1m1", "e1m2", 2.0f, true});
	t.only ("the first level at hard", nullptr);
	levelEndOf ({0, "e4m6", "e4m7", 3.0f, true});
	t.only ("the maze unhurt", "ACH_PAINLESS_MAZE", player);
	player.set (&qfields::vr_ach_hurt, 1.0f);
	levelEndOf ({0, "e4m6", "e4m7", 3.0f, true});
	t.only ("the maze hurt", nullptr);
	levelEndOf ({0, "e1m7", "start", 1.0f, true});
	t.only ("an episode's end", "ACH_COMPLETE_E1M7");
	levelEndOf ({0, "e1m7", "start", 1.0f, false});
	t.only ("an episode's end in deathmatch", nullptr);
	levelEndOf ({0, "e1m4", "e1m8", 1.0f, false});
	t.only ("a secret level", "ACH_FIND_E1M8");
	levelEndOf ({0, "e1m4", "e1m5", 1.0f, true});
	t.only ("the usual exit", nullptr);
	levelEndOf ({1, "hip1m2", "hip1m5", 1.0f, true});
	t.only ("Armagon's secret level", "ACH_FIND_HIP1M5");
	levelEndOf ({2, "r1m7", "r2m1", 1.0f, true});
	t.only ("Eternity's first half", "ACH_COMPLETE_R1M7");
	levelEndOf ({3, "e1m7", "start", 1.0f, true});
	t.only ("another campaign's level of that name", nullptr);
	levelEndOf ({4, "mgend", "start", 1.0f, true});
	t.only ("a boss at normal", "ACH_COMPLETE_MGEND");
	levelEndOf ({4, "mgend", "start", 3.0f, true});
	t.both ("a boss at nightmare", "ACH_COMPLETE_MGEND", "ACH_COMPLETE_MGEND_NIGHTMARE");
	levelEndOf ({5, "boss", "map1", 3.0f, true});
	t.both ("Dawn's boss at nightmare", "ACH_COMPLETE_MG3", "ACH_COMPLETE_MG3_NIGHTMARE");
	const MapScope map ("end");
	finale ("end", "ACH_DEFEAT_SHUB", "ACH_DEFEAT_SHUB_NIGHTMARE");
	t.both ("Shub-Niggurath at nightmare", "ACH_DEFEAT_SHUB", "ACH_DEFEAT_SHUB_NIGHTMARE");
}
} // namespace

void test_f ()
{
	if (!sv.active || ZA_STRCMP (sv.name, "e1m1"))
	{
		Con_Printf ("achievements_test: needs skill 3 and map e1m1\n");
		qvr::testkit::verdict (testName, 0, 1);
		return;
	}
	const qvr::progs::ServerVm serverVm;
	QCPP_VM ();
	Test t;
	const Ent player (EDICT_TO_PROG (EDICT_NUM (1)));
	t.tally.check (G->skill == 3.0f, testName, "nightmare");
	t.tally.check (steam_blocked != nullptr && steam_contacts == 0, testName, "Steam not contacted");
	const bool refused = !Steam_Init (nullptr); // (before it looks at the game: blocked)
	t.tally.check (refused && steam_contacts == 0 && !Steam_SetAchievement ("ACH_FIND_SECRET"), testName, "Steam refused");

	testSink () = &t.told;
	secrets (t, player);
	kills (t, player);
	discharges (t, player);
	shots (t, player);
	levels (t, player);
	testSink () = nullptr;

	// and for real, for the client's list
	achieve::spawned (player);
	trigger (player, "trigger_secret", "");
	levelEnd ();
	t.tally.verdict (testName);
}
} // namespace achieve

#endif
