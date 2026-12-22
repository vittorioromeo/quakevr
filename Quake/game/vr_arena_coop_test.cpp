// vr_arena_coop_test.cpp -- the Survival Arena with several players (vr_arena_test 44, vr_arena_coop.cpp), in co-op with
// room for two (`maxplayers 2;coop 1;map vrarena`): a bot is the second player. The first one falls in the wave's fight
// and stays down until it is cleared, then both fall and the run is over.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_arena.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_util.h"
#include "gview/vr_arena_coop_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/tunables/vr_tunables_misc_a.hpp"
#include "vr/vr_host_status.h"

#ifdef QVR_TESTS

namespace bi = game::bi;
using game::Ent;
using game::Str;

namespace
{
namespace fld
{
constexpr int ar_slot = 4240;
constexpr int classname = 28;
} // namespace fld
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
	const float cap = qc::clamp (qbi::cvar_hget (G->cvarh_vr_arena_alive_cap), 1.0f, 40.0f);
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
} // namespace arenacooptest
} // namespace

namespace qc
{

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
	const bool fight = G->ar_wave > 0.0f && G->ar_mgr->think == G->VR_ARENA_ManagerThink;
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

} // namespace qc

#endif // QVR_TESTS
