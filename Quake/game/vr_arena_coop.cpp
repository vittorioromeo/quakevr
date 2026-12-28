// vr_arena_coop.cpp -- the Survival Arena with several players (co-op online, split screen): who a foe goes for, whom a
// surge comes round, how much more comes for each further player, and what happens to one who falls
// (docs/vr-port/ARENA_DIRECTOR.md, "Several players"). With one player every answer here is what the arena did before.
//
// One who falls is told so (VR_ARENA_Fell, player.cpp's PlayerDie) and stays down until the wave is cleared
// (VR_ARENA_StaysDown, asked by client.cpp's respawn: a press says it again), looking on meanwhile through a camera of
// their own (VR_ARENA_FallenThink, asked by PlayerDeathThink; its view: vr/vr_fallencam.hpp), then comes
// back at a start with full health and no weapons (VR_ARENA_BringBack); all down ends the run (VR_ARENA_ManagerThink).
// Who comes in once the run has begun, back from a death or new to the game, starts it as the first ones did: with
// their fists (VR_ARENA_PlayerIn, asked by PutClientInServer).
#include "game_rt.h"
#include "decls/vr_arena.h"
#include "decls/base.h"
#include "decls/vr_util.h"
#include "gview/vr_arena_coop.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_fallencam.hpp"
#include "../vr/vr_hull.hpp"

// the functions' numbers (their game_table.cpp lines)
namespace fnum
{
constexpr int SUB_Null = 879;
constexpr int VR_ARENA_ManagerThink = 20670;
} // namespace fnum

namespace bi = game::bi;
using game::Ent;
using game::Str;

namespace
{
namespace arenacoop
{
constexpr float dead = 2.0f; // DEAD_DEAD: the button has to come up before it asks again
constexpr float saySecs = 3.0f;
constexpr float eyes = 22.0f; // a standing player's view_ofs z
constexpr float feet = 24.0f; // ... and how far their origin is over the floor
constexpr float noclip = 8.0f; // MOVETYPE_NOCLIP
constexpr int onGround = 512; // FL_ONGROUND
constexpr float freeCamera = static_cast<float> (qvr::fallencam::freeCamera);
enum Key // (.vr_fallen_keys)
{
	attackKey = 1,
	jumpKey = 2,
};

// In the game: a client in play or a bot. (Who left leaves their player behind, dead.)
[[nodiscard]] bool inGame (Ent p)
{
	QCPP_VM ();
	const int slot = NUM_FOR_EDICT (p.ed ()) - 1;
	if (slot < 0 || slot >= svs.maxclients)
	{
		return false;
	}
	const client_t& client = svs.clients[slot];
	// (active_clients: the bots' own list of the slots in use, a bot having no client)
	return (client.active && client.spawned) || (static_cast<int> (G->active_clients) & (1 << slot)) != 0;
}

[[nodiscard]] bool living (Ent p)
{
	return p->health > 0.0f && !p->deadflag;
}

// The first living player from p on (p itself too), or world.
[[nodiscard]] Ent livingFrom (Ent p)
{
	while (p && !living (p))
	{
		p = qc::VR_NextPlayer (p);
	}
	return p;
}

[[nodiscard]] bool coopRun ()
{
	QCPP_VM ();
	return G->ar_mgr && G->coop != 0.0f;
}

// A wave is on: not the rest or the countdown between two, nor a run that is over.
[[nodiscard]] bool waveOn ()
{
	QCPP_VM ();
	return G->ar_down == 0.0f && G->ar_mgr->think == game::Fn (fnum::VR_ARENA_ManagerThink);
}

// Who has a camera of their own: a client (a bot has none).
[[nodiscard]] bool person (Ent p)
{
	const int slot = NUM_FOR_EDICT (p.ed ()) - 1;
	return slot >= 0 && slot < svs.maxclients && svs.clients[slot].active && svs.clients[slot].spawned;
}

[[nodiscard]] bool onFlatScreen (Ent p)
{
	return qvr::hull::isFlat (p.ed ());
}

void sayDown (Ent p)
{
	const char* const text = onFlatScreen (p)
	                             ? "YOU ARE DOWN\n\nyou are back when the wave is cleared\n"
	                             : "YOU ARE DOWN\n\nyou are back when the wave is cleared\nyour stick flies your view until then\n";
	qc::VR_ARENA_Show (p, Str::engine (text), saySecs);
}

// ---- A fallen one looking on (.vr_fallen: vr_fallencam.hpp) ----

// The teammate p watches, or world.
[[nodiscard]] Ent watched (Ent p)
{
	const int entity = (static_cast<int> (p->vr_fallen) & (qvr::fallencam::moreToWatch - 1)) - qvr::fallencam::freeCamera;
	return entity > 0 ? Ent (EDICT_TO_PROG (EDICT_NUM (entity))) : Ent {0};
}

// The living player after p, counting round them, or world.
[[nodiscard]] Ent livingAfter (Ent p)
{
	const Ent next = livingFrom (qc::VR_NextPlayer (p));
	return next ? next : qc::VR_ARENA_PlayerTurn (0.0f);
}

void flyFrom (Ent p, const glm::vec3& eye)
{
	p.set (&qfields::vr_fallen, freeCamera);
	bi::setorigin (p, eye - glm::vec3 (0.0f, 0.0f, eyes));
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// Let go to fly: from where the camera behind `who` was.
void flyFromBehind (Ent p, Ent who)
{
	QCPP_VM ();
	using namespace qvr::fallencam;
	const glm::vec3 pivot = who->origin + glm::vec3 (0.0f, 0.0f, watchAbove);
	const glm::vec3 back = bi::makevectors (p->v_angle).forward * -watchBehind;
	bi::traceline (pivot, pivot + back, 1.0f, p);
	flyFrom (p, pivot + back * qbi::max_ (0.0f, G->trace_fraction - watchRoom / watchBehind));
}

// From behind them to begin with: p's view turned the way they face, p's own to turn from there.
void watch (Ent p, Ent who)
{
	QCPP_VM ();
	p.set (&qfields::angles, glm::vec3 (0.0f, who->angles.y, 0.0f));
	p.set (&qfields::fixangle, 1.0f);
	p.set (&qfields::vr_fallen, freeCamera + static_cast<float> (NUM_FOR_EDICT (who.ed ())));
}

// Their body left where it fell, their own entity a camera from here on: standing up there, touching nothing.
void lookOn (Ent p)
{
	QCPP_VM ();
	if (p->vr_deathdoll_body.isWorld ()) // (else a body of its own lies there: vr_deathdoll.cpp)
	{
		qc::CopyToBodyQue (p);
	}
	p.set (&qfields::vr_fallen_at, p->origin);
	const glm::vec3 floor = p->origin + glm::vec3 (0.0f, 0.0f, p->mins.z);
	p.set (&qfields::health, qbi::min_ (0.0f, p->health)); // (the kill command leaves it)
	// (A model stays: the client moves no entity without one, and this one is its view. A gibbed one's head trails blood.
	// Nobody else is sent it: VR_SV_HiddenFromOthers.)
	bi::setmodel (p, Str::engine ("progs/player.mdl"));
	p.set (&qfields::effects, 0.0f);
	p.set (&qfields::flags, static_cast<float> (static_cast<int> (p->flags) & ~onGround));
	p.set (&qfields::waterlevel, 0.0f); // (nothing sets either again: noclip)
	p.set (&qfields::solid, 0.0f); // SOLID_NOT
	p.set (&qfields::takedamage, 0.0f);
	p.set (&qfields::think, game::Fn (fnum::SUB_Null)); // (a gibbed one's head rolling)
	p.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	p.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, eyes));
	bi::setsize (p, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	p.set (&qfields::vr_fallen_keys, static_cast<float> (attackKey | jumpKey)); // (held as they fell: no press)
	flyFrom (p, floor + glm::vec3 (0.0f, 0.0f, feet + eyes));
	if (const Ent who = livingAfter (p); who && onFlatScreen (p))
	{
		watch (p, who);
	}
	bi::dprint (bi::sprintf (Str::engine ("arena: %s looks on (camera %g)\n"), p->netname.bits (), p->vr_fallen));
}

// What the flat screen's line offers: someone else up to watch.
void offerMore (Ent p)
{
	const Ent who = watched (p);
	const Ent to = who ? livingAfter (who) : qc::VR_ARENA_PlayerTurn (0.0f);
	const int camera = static_cast<int> (p->vr_fallen) & (qvr::fallencam::moreToWatch - 1);
	p.set (&qfields::vr_fallen, static_cast<float> (camera + (to && to != who ? qvr::fallencam::moreToWatch : 0)));
}

// The flat screen's keys: attack the next teammate, jump between watching one and flying.
void lookOnKeys (Ent p)
{
	const int held = (p->button0 != 0.0f ? attackKey : 0) | (p->button2 != 0.0f ? jumpKey : 0);
	const int pressed = held & ~static_cast<int> (p->vr_fallen_keys);
	p.set (&qfields::vr_fallen_keys, static_cast<float> (held));
	const Ent who = watched (p);
	if (pressed == 0)
	{
		return;
	}
	bi::dprint (bi::sprintf (Str::engine ("arena: %s looks on, pressed %g (camera %g)\n"),
	                         p->netname.bits (),
	                         static_cast<float> (pressed),
	                         p->vr_fallen));
	if (who && (pressed & jumpKey) != 0)
	{
		flyFromBehind (p, who);
	}
	else if (const Ent to = who ? livingAfter (who) : qc::VR_ARENA_PlayerNear (p->origin); to)
	{
		watch (p, to);
	}
}
} // namespace arenacoop
} // namespace

namespace qc
{

// The players in the game, living or down; 1 before anyone is in.
float VR_ARENA_Players ()
{
	QCPP_VM ();
	float n = 0.0f;
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		n = n + (arenacoop::inGame (p) ? 1.0f : 0.0f);
	}
	return qbi::max_ (1.0f, n);
}

// How many times one player's amount all of them get: xMore more for each further player.
float VR_ARENA_Crowd (float xMore)
{
	return 1.0f + (qbi::max_ (0.0f, xMore) * (qc::VR_ARENA_Players () - 1.0f));
}

// The living player nearest to a place in a straight line, or world.
Ent VR_ARENA_PlayerNear (glm::vec3 xAt)
{
	QCPP_VM ();
	Ent best = arenacoop::livingFrom (qc::VR_Player ());
	if (!best)
	{
		return best;
	}
	float bestD = qbi::vlen (best->origin - xAt);
	for (Ent p = arenacoop::livingFrom (qc::VR_NextPlayer (best)); p; p = arenacoop::livingFrom (qc::VR_NextPlayer (p)))
	{
		const float d = qbi::vlen (p->origin - xAt);
		if (d < bestD)
		{
			best = p;
			bestD = d;
		}
	}
	return best;
}

// The n-th living player, counting round them, or world: what must come round each of them in turn.
Ent VR_ARENA_PlayerTurn (float n)
{
	QCPP_VM ();
	const Ent first = arenacoop::livingFrom (qc::VR_Player ());
	if (!first)
	{
		return first;
	}
	float up = 0.0f;
	for (Ent p = first; p; p = arenacoop::livingFrom (qc::VR_NextPlayer (p)))
	{
		up = up + 1.0f;
	}
	Ent p = first;
	for (float k = qc::VR_ARENA_Mod (qbi::floor (n), up); k > 0.0f; k = k - 1.0f)
	{
		p = arenacoop::livingFrom (qc::VR_NextPlayer (p));
	}
	return p;
}

// The living player in most need: the lowest health, with xArmour of the armour's worth added; 0 with nobody up.
float VR_ARENA_LowestHealth (float xArmour)
{
	QCPP_VM ();
	float low = 0.0f;
	for (Ent p = arenacoop::livingFrom (qc::VR_Player ()); p; p = arenacoop::livingFrom (qc::VR_NextPlayer (p)))
	{
		const float h = p->health + (xArmour * p->armorvalue);
		low = low > 0.0f ? qbi::min_ (low, h) : h;
	}
	return low;
}

// Whom the group coming in now goes round, or the surge announced: each living player in turn (the groups done so far
// change only once a group is in); world with nobody up.
Ent VR_ARENA_Target ()
{
	QCPP_VM ();
	return qc::VR_ARENA_PlayerTurn (G->ar_dir_groups);
}

// The ambush's warning: "behind you" to the one it comes behind, their name to the others.
void VR_ARENA_AmbushSay (float xSecs)
{
	QCPP_VM ();
	const Ent at = qc::VR_ARENA_Target ();
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		Str say = Str::engine ("AMBUSH!\n\nbehind you\n");
		if (at && p != at)
		{
			say = bi::sprintf (Str::engine ("AMBUSH!\n\nbehind %s\n"), at->netname.bits ());
		}
		qc::VR_ARENA_Show (p, say, xSecs);
	}
}

// PlayerDie: one falls in a wave with others still up. (The last one is told of the run's end: VR_ARENA_ManagerThink.)
void VR_ARENA_Fell (Ent self)
{
	if (arenacoop::coopRun () && arenacoop::waveOn () && qc::VR_ARENA_AnyPlayerUp ())
	{
		arenacoop::sayDown (self);
	}
}

// respawn: whether this player has to stay down: a wave is on, or the run is over and starts again by itself. (Between
// two waves, or once a preset's waves are all beaten, they come back at the press as in any co-op game.)
float VR_ARENA_StaysDown (Ent self)
{
	QCPP_VM ();
	if (!arenacoop::coopRun ())
	{
		return 0.0f;
	}
	const bool on = arenacoop::waveOn ();
	if (!on && G->ar_down == 0.0f)
	{
		return 0.0f;
	}
	self.set (&qfields::deadflag, arenacoop::dead);
	if (on)
	{
		arenacoop::sayDown (self);
	}
	return 1.0f;
}

// PlayerDeathThink, each frame of a dead player's: once their fall is over with the wave still on, they look on through
// a camera until they are back. 0: not so, dead as in any game. (The run over, those already looking on go on so.)
float VR_ARENA_FallenThink (Ent self)
{
	QCPP_VM ();
	if (!arenacoop::coopRun () || !arenacoop::person (self))
	{
		return 0.0f;
	}
	if (self->vr_fallen == 0.0f)
	{
		if (!arenacoop::waveOn () || !qc::VR_ARENA_AnyPlayerUp ())
		{
			return 0.0f;
		}
		arenacoop::lookOn (self);
	}
	else if (!arenacoop::waveOn () && G->ar_down == 0.0f)
	{
		return 0.0f;
	}
	self.set (&qfields::deadflag, arenacoop::dead);
	self.set (&qfields::movetype, arenacoop::noclip);
	if (arenacoop::onFlatScreen (self))
	{
		arenacoop::lookOnKeys (self);
	}
	const Ent who = arenacoop::watched (self);
	if (who && !arenacoop::onFlatScreen (self)) // (a headset put on meanwhile)
	{
		arenacoop::flyFromBehind (self, who);
	}
	else if (who && arenacoop::living (who))
	{
		bi::setorigin (self, who->origin); // (what is sent to them: what is round the one they watch)
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	else if (const Ent to = who ? arenacoop::livingAfter (who) : who; to) // (they fell, or left)
	{
		arenacoop::watch (self, to);
	}
	else if (who)
	{
		arenacoop::flyFromBehind (self, who);
	}
	arenacoop::offerMore (self);
	return 1.0f;
}

// Everyone down comes back. The manager calls it as a wave is cleared, and as one starts (for who fell between two).
void VR_ARENA_BringBack ()
{
	QCPP_VM ();
	if (!arenacoop::coopRun ())
	{
		return;
	}
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		if (p->deadflag > 0.0f && arenacoop::inGame (p))
		{
			const game::SelfScope selfScope (p);
			qc::respawn ();
			bi::dprint (bi::sprintf (Str::engine ("arena: %s is back (wave %g)\n"), p->netname.bits (), G->ar_wave));
		}
	}
}

// PutClientInServer's end: a player who comes in once the run's first ones were stripped (VR_ARENA_Frame).
void VR_ARENA_PlayerIn (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::vr_fallen, 0.0f); // (the view their own again)
	if (!arenacoop::coopRun () || !G->ar_stripped)
	{
		return;
	}
	qc::VR_ARENA_StripPlayer (self);
	self.set (&qfields::health, self->max_health);
}

} // namespace qc
