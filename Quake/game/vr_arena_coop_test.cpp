// vr_arena_coop_test.cpp -- the Survival Arena with several players (vr_arena_test 44, vr_arena_coop.cpp), in co-op with
// room for two (`maxplayers 2;coop 1;map vrarena`): a bot is the second player. The first one falls in the wave's fight
// and stays down until it is cleared, then both fall and the run is over.
// vr_arena_test 45 (`maxplayers 4`, three bots; headset or flat screen): what one down sees and touches meanwhile
// (.vr_fallen, vr_fallencam.hpp), driven by the keys and the stick.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "vr_coop_rules.h"
#include "decls/vr_arena.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_util.h"
#include "decls/vr.h"
#include "gview/vr_arena_coop_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_fallencam.hpp"
#include "../vr/vr_hull.hpp"
#include "../vr/vr_api_content.h"
#include "vr/vr_host_status.h"


#ifdef QVR_TESTS

namespace bi = game::bi;
using game::Ent;
using game::Str;

namespace
{
namespace arenacooptest
{
constexpr float godMode = 64.0f; // FL_GODMODE
constexpr float respawnable = 3.0f; // DEAD_RESPAWNABLE
constexpr float shells = 17.0f; // what the one who stays up carries, to see they keep it

enum Step // (vr_at_step)
{
	waitWave,
	oneDown, // the first player falls
	stayDown, // ... and asks to come back for a while
	clear, // the wave's foes die one by one
	secondWave,
	allDown,
};

void check (bool ok, const char* what)
{
	qc::VR_AT_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void kill (Ent p)
{
	QCPP_VM ();
	p.set (&qfields::flags, static_cast<float> (static_cast<int> (p->flags) & ~static_cast<int> (godMode)));
	p.set (&qfields::armorvalue, 0.0f);
	qc::T_Damage (p, G->world, G->world, p->health + 5.0f);
}

// Nothing the foes or the bot do changes who is up.
void keepUp (Ent p)
{
	if (p->health > 0.0f && !p->deadflag)
	{
		p.set (&qfields::flags, static_cast<float> (static_cast<int> (p->flags) | static_cast<int> (godMode)));
	}
}

void amounts ()
{
	QCPP_VM ();
	const float foes = 1.0f + qvr::vr_arena_coop_foes.value;
	check (qc::VR_ARENA_Players () == 2.0f, "two players counted");
	check (qc::VR_ARENA_Crowd (0.5f) == 1.5f, "a second player adds the tunable's share");
	const float cap = qc::clamp (qvr::vr_arena_alive_cap.value, 1.0f, 40.0f);
	check (G->ar_pool == qbi::min_ (40.0f, qc::VR_ARENA_SkillWhole (cap * foes)), "more foes at once with two players");
	const float two = bi::arenadirplan (G->ar_wave, 0.0f);
	const float one = bi::arenadirplan (G->ar_wave, 1.0f);
	bi::dprint (
	    bi::sprintf (Str::engine ("arena: test 44: wave %g has %g foes, %g for one player\n"), G->ar_wave, two, one));
	check (two > one, "a bigger wave with two players");
	bi::arenadirplan (G->ar_wave, 2.0f); // (as it was)
}

void places (Ent a, Ent b)
{
	QCPP_VM ();
	check (qc::VR_ARENA_PlayerNear (a->origin) == a && qc::VR_ARENA_PlayerNear (b->origin) == b, "the nearest player");
	check (qc::VR_ARENA_PlayerTurn (0.0f) == a && qc::VR_ARENA_PlayerTurn (1.0f) == b && qc::VR_ARENA_PlayerTurn (2.0f) == a,
	       "each player in turn");
	float onlySecond = 0.0f;
	float wrong = 0.0f;
	for (Ent n = bi::find (G->world, fld::classname, Str::engine ("info_arena_nav")); n;
	     n = bi::find (n, fld::classname, Str::engine ("info_arena_nav")))
	{
		const float byA = qc::VR_ARENA_PlaceSeenBy (n->origin, a);
		const float byB = qc::VR_ARENA_PlaceSeenBy (n->origin, b);
		onlySecond = onlySecond + (byA == 0.0f && byB > 0.0f ? 1.0f : 0.0f);
		wrong = wrong + (qc::VR_ARENA_PlaceSeen (n->origin) != qbi::max_ (byA, byB) ? 1.0f : 0.0f);
	}
	bi::dprint (bi::sprintf (Str::engine ("arena: test 44: %g places only the second player sees\n"), onlySecond));
	check (onlySecond > 0.0f, "places only the second player sees");
	check (wrong == 0.0f, "a place either player sees is seen");
}

// Every foe with nobody to hunt goes for whom is nearest to it.
void hunt ()
{
	QCPP_VM ();
	float n = 0.0f;
	float wrong = 0.0f;
	for (Ent e = bi::findflags (G->world, fld::ar_slot, G->ar_wave); e; e = bi::findflags (e, fld::ar_slot, G->ar_wave))
	{
		if (e->health > 0.0f && e->takedamage && e->th_run)
		{
			e.set (&qfields::enemy, G->world);
		}
	}
	qc::VR_ARENA_HuntPlayer ();
	for (Ent e = bi::findflags (G->world, fld::ar_slot, G->ar_wave); e; e = bi::findflags (e, fld::ar_slot, G->ar_wave))
	{
		if (e->health > 0.0f && e->takedamage && e->th_run)
		{
			n = n + 1.0f;
			wrong = wrong + (e->enemy == qc::VR_ARENA_PlayerNear (e->origin) ? 0.0f : 1.0f);
		}
	}
	bi::dprint (bi::sprintf (Str::engine ("arena: test 44: %g foes hunt\n"), n));
	check (n > 0.0f && wrong == 0.0f, "foes go for the nearest living player");
}

void next (float step, float secs)
{
	QCPP_VM ();
	G->vr_at_step = step;
	G->vr_at_until = G->time + secs;
}

// ---- vr_arena_test 45: one down looks on ----
namespace lookon
{
constexpr float noclip = 8.0f; // MOVETYPE_NOCLIP
constexpr float walks = 3.0f; // MOVETYPE_WALK
constexpr float slideBox = 3.0f; // SOLID_SLIDEBOX
constexpr float standing = 24.0f; // a player's origin over the floor
constexpr float shellBox = 8.0f; // VR_ARENA_SpawnDrop's shells
constexpr glm::vec3 notYet {-1000.0f, -1000.0f, -1000.0f}; // vr_at_aim: the view hasn't gone to another one

enum Step // (vr_at_step)
{
	waitWave,
	falling,
	touching, // shells in the camera's own place and hands
	moved, // the stick, or the attack key: the next teammate
	flying, // flat screen: jump, a free camera
	watching, // ... and jump again, a teammate
	watchedFell, // the one watched dies
	watchedLeft, // ... the next one leaves the game
	clear,
	secondWave,
	allFell, // everyone down: still looking on
};

[[nodiscard]] int camera (Ent p)
{
	return static_cast<int> (p->vr_fallen) & (qvr::fallencam::moreToWatch - 1);
}

[[nodiscard]] int watchedBy (Ent p)
{
	return camera (p) - qvr::fallencam::freeCamera;
}

[[nodiscard]] bool flat (Ent p)
{
	return qvr::hull::isFlat (p.ed ());
}

void say (Ent p, const char* what)
{
	bi::dprint (
	    bi::sprintf (Str::engine ("arena: test 45: %s: camera %g at %v\n"), Str::engine (what).bits (), p->vr_fallen, p->origin));
}

// The seconds since the step began, of its `secs`.
[[nodiscard]] float into (float secs)
{
	QCPP_VM ();
	return secs - (G->vr_at_until - G->time);
}

void bodyAndCamera (Ent a)
{
	QCPP_VM ();
	check (a->health <= 0.0f && a->deadflag > 0.0f, "looking on: still dead");
	check (a->movetype == noclip && a->solid == 0.0f && a->takedamage == 0.0f && VR_SV_HiddenFromOthers (a.ed ()) != 0,
	       "their entity a camera: nobody sees it, not solid, not to be hurt");
	const Ent body = a->vr_deathdoll_body;
	check (!body.isWorld () && body->modelindex != 0.0f && qbi::vlen (body->origin - G->vr_at_aim) < 120.0f,
	       "their body lies where they fell");
	check (qbi::vlen (a->vr_fallen_at - G->vr_at_aim) < 120.0f, "the others' marker of them stays there");
	if (flat (a))
	{
		check (watchedBy (a) > 0, "a flat screen starts on a teammate");
	}
	else
	{
		check (camera (a) == qvr::fallencam::freeCamera, "a headset flies free, on nobody");
		check (qbi::vlen (a->origin - G->vr_at_aim) < 120.0f, "their view starts at their body");
		bi::traceline (a->origin + a->view_ofs, a->origin + a->view_ofs - glm::vec3 (0.0f, 0.0f, 100.0f), 1.0f, a);
		const float up = a->origin.z + a->view_ofs.z - G->trace_endpos.z;
		bi::dprint (bi::sprintf (Str::engine ("arena: test 45: eyes %g over the floor\n"), up));
		check (up > standing + 15.0f && up < standing + 30.0f, "... standing up, not on the floor");
	}
}

void key (const char* line)
{
	bi::localcmd (Str::engine (line));
}

// The living bot `p` watches, or world.
[[nodiscard]] Ent bot (Ent p)
{
	const int entity = watchedBy (p);
	return entity > 0 ? Ent (EDICT_TO_PROG (EDICT_NUM (entity))) : Ent {0};
}

void frame (Ent a)
{
	QCPP_VM ();
	const bool fight = G->ar_wave > 0.0f && G->ar_mgr->think == game::Fn (fnum::VR_ARENA_ManagerThink);
	const int step = static_cast<int> (G->vr_at_step);
	if (step == allFell)
	{
		if (G->ar_down == 0.0f || into (6.0f) < 4.0f)
		{
			return;
		}
		say (a, "everyone fell");
		check (a->vr_fallen != 0.0f && a->health <= 0.0f, "everyone down: they go on looking on, not back in their body");
		qc::VR_AT_End ();
		return;
	}
	int up = 0;
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		keepUp (p);
		up += p->health > 0.0f ? 1 : 0;
	}
	switch (step)
	{
		case waitWave:
			if (!fight || !bi::findflags (G->world, fld::ar_slot, G->ar_wave) || up < 4)
			{
				return;
			}
			G->vr_at_aim = a->origin;
			check (a->vr_fallen == 0.0f, "up: a view of their own");
			kill (a);
			next (falling, 10.0f);
			return;
		case falling:
			if (a->vr_fallen == 0.0f || into (10.0f) < 3.0f)
			{
				return;
			}
			say (a, "down");
			bodyAndCamera (a);
			hunt ();
			G->vr_at_dg = qc::VR_ARENA_SpawnDrop (shellBox, a->origin - glm::vec3 (0.0f, 0.0f, 16.0f));
			G->vr_at_n = a->ammo_shells;
			key ("vr_mock_button main grip 1\n");
			next (touching, 2.0f);
			return;
		case touching:
			if (into (2.0f) < 1.0f)
			{
				return;
			}
			key ("vr_mock_button main grip 0\n");
			check (G->vr_at_dg->classname == Str::engine ("item_shells") && G->vr_at_dg->modelindex != 0.0f &&
			           a->ammo_shells == G->vr_at_n,
			       "they pick nothing up");
			G->vr_at_aim = flat (a) ? notYet : a->origin;
			G->vr_at_count = static_cast<float> (watchedBy (a));
			key (flat (a) ? "+attack\n" : "vr_mock_stick off 0 1\n");
			next (moved, 2.0f);
			return;
		case moved:
			if (flat (a) && G->vr_at_aim == notYet && watchedBy (a) != static_cast<int> (G->vr_at_count))
			{
				G->vr_at_aim = bot (a)->angles; // (as they faced when the view went to them)
			}
			if (into (2.0f) < 1.0f)
			{
				return;
			}
			say (a, "moved");
			if (!flat (a))
			{
				key ("vr_mock_stick off 0 0\n");
				check (qbi::vlen (a->origin - G->vr_at_aim) > 100.0f, "the stick flies their view");
				check (a->health <= 0.0f && camera (a) == qvr::fallencam::freeCamera, "... still down, still free");
				next (clear, 90.0f);
				return;
			}
			key ("-attack\n");
			check (watchedBy (a) > 0 && watchedBy (a) != static_cast<int> (G->vr_at_count), "attack: the other teammate");
			check ((static_cast<int> (a->vr_fallen) & qvr::fallencam::moreToWatch) != 0, "... with another one to go on to");
			bi::dprint (
			    bi::sprintf (Str::engine ("arena: test 45: they faced %g, the view %g\n"), G->vr_at_aim.y, a->v_angle.y));
			check (G->vr_at_aim != notYet &&
			           bi::makevectors (glm::vec3 (0.0f, a->v_angle.y - G->vr_at_aim.y, 0.0f)).forward.x > 0.9f,
			       "... seen from behind");
			key ("+jump\n");
			next (flying, 2.0f);
			return;
		case flying:
			if (into (2.0f) < 0.5f)
			{
				return;
			}
			say (a, "jump");
			check (camera (a) == qvr::fallencam::freeCamera, "jump: a free camera, held down only once");
			key ("-jump;wait;wait;wait;wait;wait;wait;+jump\n");
			next (watching, 2.0f);
			return;
		case watching:
			if (into (2.0f) < 1.0f)
			{
				return;
			}
			key ("-jump\n");
			say (a, "jump again");
			check (watchedBy (a) > 0, "jump again: back on a teammate");
			G->vr_at_count = static_cast<float> (watchedBy (a));
			kill (bot (a));
			next (watchedFell, 2.0f);
			return;
		case watchedFell:
			if (into (2.0f) < 1.0f)
			{
				return;
			}
			say (a, "the one watched fell");
			check (watchedBy (a) > 0 && watchedBy (a) != static_cast<int> (G->vr_at_count),
			       "the one they watch falls: the other one");
			G->vr_at_count = static_cast<float> (watchedBy (a));
			qc::BotDisconnect (bot (a));
			next (watchedLeft, 2.0f);
			return;
		case watchedLeft:
			if (into (2.0f) < 1.0f)
			{
				return;
			}
			say (a, "the one watched left");
			check (watchedBy (a) > 0 && watchedBy (a) != static_cast<int> (G->vr_at_count) && bot (a)->health > 0.0f,
			       "the one they watch leaves the game: the last one up");
			check ((static_cast<int> (a->vr_fallen) & qvr::fallencam::moreToWatch) == 0, "... with nobody to go on to");
			next (clear, 90.0f);
			return;
		case clear:
			if (fight)
			{
				qc::VR_AT_KillOne (G->ar_wave);
				return;
			}
			say (a, "back");
			check (a->vr_fallen == 0.0f && a->health == a->max_health && a->deadflag == 0.0f,
			       "back at the clear, full health");
			check (a->movetype == walks && a->solid == slideBox && a->modelindex != 0.0f && a->takedamage != 0.0f,
			       "... in a body of their own");
			next (secondWave, 60.0f);
			return;
		case secondWave:
			if (!fight)
			{
				return;
			}
			if (a->health > 0.0f)
			{
				kill (a);
				return;
			}
			if (a->vr_fallen == 0.0f)
			{
				return;
			}
			for (Ent p = qc::VR_NextPlayer (a); p; p = qc::VR_NextPlayer (p))
			{
				kill (p);
			}
			next (allFell, 6.0f);
			return;
	}
}
} // namespace lookon
} // namespace arenacooptest
} // namespace

namespace qc
{

// Two real seats. Drive a continuous hold in server time without waiting on input sampling.
void VR_AT47_Run ()
{
	using namespace arenacooptest;
	QCPP_VM ();
	const Ent a = qc::VR_Player ();
	const Ent b = a ? qc::VR_NextPlayer (a) : G->world;
	if (!cooprules::multiplayer () || !b || !a->ishuman || !b->ishuman)
	{
		check (false, "test 47 needs two human co-op seats");
		return;
	}
	bi::cvar_set (Str::engine ("vr_mp_death_mode"), Str::engine ("1"));
	const glm::vec3 at = a->origin;
	bi::setorigin (b, at - glm::vec3 (44, 0, 0));
	a.set (&qfields::ammo_shells, shells);
	arenacooptest::kill (a);
	check (a->vr_downed_at && !a->health && !a->solid, "fatal damage leaves a downed player");
	if (qvr::vr_mp_downed_ragdoll.value)
	{
		const Ent doll = a->vr_deathdoll_body;
		check (doll && doll->vr_deathdoll == a && !doll->takedamage && !doll->vr_corpse,
		       "downed body belongs to the player and is not armed for damage");
		if (doll)
		{
			qc::T_Damage (doll, b, b, 1000.0f);
			check (!qc::VR_Decap_Cut (doll, b, glm::vec3 (0), 0) &&
			           !qc::VR_Limb_Cut (doll, b, glm::vec3 (0), 0, 1, 0) &&
			           !doll->vr_headless && !doll->vr_limbcut && qc::VR_DeathDoll_Has (a),
			       "damage and direct cuts leave the downed body intact");
		}
	}
	else
		check (!a->vr_deathdoll_body, "the face-up fall does not spawn a ragdoll");
	b.set (&qfields::headpos, b->origin);
	b.set (&qfields::v_viewangle, glm::vec3 (18, 0, 0));
	qvr::hull::updateCrouch (b.ed (), b->headpos, true);
	cooprules::deathFrame ();
	check (b->vr_reviving == a && !a->health, "crouching facing the body starts a hold");
	b.set (&qfields::v_viewangle, glm::vec3 (0, 180, 0));
	cooprules::deathFrame ();
	check (!b->vr_reviving && !a->health, "looking away resets the hold");
	b.set (&qfields::v_viewangle, glm::vec3 (18, 0, 0));
	cooprules::deathFrame ();
	b.set (&qfields::vr_revive_start, G->time - 2.1f);
	cooprules::deathFrame ();
	check (!a->vr_downed_at && !a->vr_deathdoll_body && !a->deadflag && a->solid && a->health == 15 && a->ammo_shells == shells,
	       "revive restores 15 hp and retains gear");
	if (G->ar_mgr)
	{
		arenacooptest::kill (a);
		qc::VR_ARENA_BringBack ();
		check (!a->deadflag && !a->vr_deathdoll_body && a->health == 15 && a->ammo_shells == shells,
		       "wave clear revives with gear and removes the body");
	}
	bi::cvar_set (Str::engine ("vr_mp_death_mode"), Str::engine ("2"));
	arenacooptest::kill (a);
	check (!a->vr_downed_at && qc::VR_ARENA_FallenThink (a) && a->vr_fallen, "dead players can spectate");
	bi::cvar_set (Str::engine ("vr_mp_death_mode"), Str::engine ("0"));
	{
		const game::SelfScope scope (a);
		qc::PlayerDeathThink ();
	}
	check (!a->deadflag && !a->vr_fallen && a->health > 0, "immediate respawn restores control");
}

void VR_AT44_Begin ()
{
	QCPP_VM ();
	if (G->coop == 0.0f || svs.maxclients < 2)
	{
		arenacooptest::check (false, "test 44 needs maxplayers 2 and coop 1");
		qc::VR_AT_End ();
		return;
	}
	bi::cvar_set (Str::engine ("vr_arena_wave_rest"), Str::engine ("2"));
	bi::cvar_set (Str::engine ("vr_arena_countdown"), Str::engine ("0"));
	qc::BotConnect (0.0f, 0.0f, 0.0f);
	arenacooptest::next (arenacooptest::waitWave, 60.0f);
}

void VR_AT44_Frame ()
{
	using namespace arenacooptest;
	QCPP_VM ();
	const Ent a = qc::VR_Player ();
	const Ent b = a ? qc::VR_NextPlayer (a) : a;
	if (!b)
	{
		check (false, "two players in the game");
		qc::VR_AT_End ();
		return;
	}
	const bool fight = G->ar_wave > 0.0f && G->ar_mgr->think == game::Fn (fnum::VR_ARENA_ManagerThink);
	const int step = static_cast<int> (G->vr_at_step);
	if (step != allDown)
	{
		keepUp (a);
		keepUp (b);
	}
	switch (step)
	{
		case waitWave:
			if (!fight || !bi::findflags (G->world, fld::ar_slot, G->ar_wave))
			{
				return;
			}
			amounts ();
			places (a, b);
			hunt ();
			check (b->weapon == 0.0f && b->ammo_shells == 0.0f, "who comes in once the run is on starts with their fists");
			b.set (&qfields::ammo_shells, shells);
			next (oneDown, 30.0f);
			return;
		case oneDown:
			kill (a);
			check (a->health <= 0.0f, "the first player falls");
			next (stayDown, 30.0f);
			G->vr_at_until = G->time + 5.0f;
			return;
		case stayDown:
		{
			if (G->time < G->vr_at_until - 3.0f)
			{
				return; // (their death's own frames)
			}
			{
				const game::SelfScope selfScope (a);
				a.set (&qfields::deadflag, respawnable);
				qc::respawn ();
			}
			check (a->health <= 0.0f && a->deadflag > 0.0f, "one down stays down while the wave is on");
			check (G->ar_down == 0.0f && fight, "the run goes on with one player up");
			check (qc::VR_ARENA_PlayerNear (a->origin) == b && qc::VR_ARENA_Target () == b,
			       "only the living one is gone for");
			check (qc::VR_ARENA_LowestHealth (0.0f) == b->health, "the supplies look at the living one");
			hunt ();
			next (clear, 90.0f);
			return;
		}
		case clear:
			if (fight)
			{
				if (a->health > 0.0f)
				{
					check (false, "nobody is back before the clear");
				}
				qc::VR_AT_KillOne (G->ar_wave);
				return;
			}
			check (a->health == a->max_health && a->deadflag == 0.0f, "back at the wave's clear with full health");
			check (a->weapon == 0.0f && a->weapon2 == 0.0f && a->ammo_shells == 0.0f, "back with no weapons");
			check (b->ammo_shells == shells, "the one who stayed up keeps what they have");
			qc::VR_ARK_Offer (5.0f);
			check (G->ar_mgr->ark_offer_wave == 0.0f && G->ark_offer_n == 0.0f,
			       "no perk cards with room for more than one player");
			check (VR_ArenaNoSave () != 0, "no saving in the arena");
			next (secondWave, 60.0f);
			return;
		case secondWave:
			if (!fight)
			{
				return;
			}
			check (G->ar_wave > 1.0f, "the next wave comes");
			kill (a);
			kill (b);
			next (allDown, 5.0f);
			return;
		default:
			if (G->ar_down == 0.0f)
			{
				return;
			}
			check (true, "all down: the run is over");
			qc::VR_AT_End ();
			return;
	}
}

void VR_AT45_Begin ()
{
	QCPP_VM ();
	if (G->coop == 0.0f || svs.maxclients < 4)
	{
		arenacooptest::check (false, "test 45 needs maxplayers 4 and coop 1");
		qc::VR_AT_End ();
		return;
	}
	bi::cvar_set (Str::engine ("vr_arena_wave_rest"), Str::engine ("2"));
	bi::cvar_set (Str::engine ("vr_arena_countdown"), Str::engine ("0"));
	for (int i = 0; i < 3; i++)
	{
		qc::BotConnect (0.0f, 0.0f, 0.0f);
	}
	arenacooptest::next (arenacooptest::lookon::waitWave, 60.0f);
}

void VR_AT45_Frame ()
{
	QCPP_VM ();
	const Ent a = qc::VR_Player ();
	if (!a || G->time > G->vr_at_until)
	{
		arenacooptest::check (false, "each step in its time");
		qc::VR_AT_End ();
		return;
	}
	arenacooptest::lookon::frame (a);
}

} // namespace qc

#endif // QVR_TESTS
