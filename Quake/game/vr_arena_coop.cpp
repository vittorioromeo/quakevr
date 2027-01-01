// vr_arena_coop.cpp -- the Survival Arena with several players (co-op online, split screen): who a foe goes for, whom a
// surge comes round, how much more comes for each further player, and what happens to one who falls
// (docs/vr-port/ARENA_DIRECTOR.md, "Several players"). With one player every answer here is what the arena did before.
//
// Co-op death rules apply to both campaigns and Arena. A wave boundary releases spectators and revives downed players.
// Who comes in once the run has begun, back from a death or new to the game, starts it as the first ones did: with
// their fists (VR_ARENA_PlayerIn, asked by PutClientInServer).
#include "game_rt.h"
#include "game_consts.h"
#include "vr_coop_rules.h"
#include "decls/player.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/weapons.h"
#include "decls/vr_arena.h"
#include "decls/base.h"
#include "decls/vr_util.h"
#include "gview/vr_arena_coop.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_fallencam.hpp"
#include "../vr/vr_hull.hpp"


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
	const char* const text = coopRun () ? "SPECTATING\nBack next wave" : "SPECTATING\nBack next map";
	bi::viewmessage (p, Str::engine (text), saySecs, qk::AR_MSG_KIND);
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

void resetHold (Ent p)
{
	p.set (&qfields::vr_reviving, Ent {0});
	p.set (&qfields::vr_revive_start, 0.0f);
	p.set (&qfields::vr_revive_prompt, 0.0f);
}

void revive (Ent p)
{
	QCPP_VM ();
	const game::SelfScope scope (p);
	cooprules::releaseBody (p);
	// Reuse co-op spawn placement to avoid standing up inside a teammate, beside a pit or through a wall.
	glm::vec3 at = p->origin;
	const float floor = bi::pointcontents (at - glm::vec3 (0, 0, feet - 1));
	bi::tracebox (at, p->mins, p->maxs, at, 0.0f, p);
	if (G->trace_startsolid || G->trace_allsolid || floor == qk::CONTENT_LAVA || floor == qk::CONTENT_SLIME ||
	    qc::VR_SpawnPlace_Taken (p, at, 0.0f))
	{
		if (qc::VR_SpawnPlace_Beside (p, p))
			at = G->vr_dm_beside_at;
		else
			at = qc::VR_SpawnPlace_Arrive (p, qc::SelectSpawnPoint (p))->origin + glm::vec3 (0, 0, 1);
	}
	p.set (&qfields::vr_downed_at, 0.0f);
	p.set (&qfields::health, 15.0f);
	p.set (&qfields::deadflag, qk::DEAD_NO);
	p.set (&qfields::takedamage, qk::DAMAGE_AIM);
	p.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	p.set (&qfields::movetype, qk::MOVETYPE_WALK);
	p.set (&qfields::velocity, glm::vec3 (0.0f));
	p.set (&qfields::jump_flag, 0.0f);
	p.set (&qfields::view_ofs, glm::vec3 (0, 0, eyes));
	p.set (&qfields::air_finished, G->time + qc::VR_AirSupply ());
	bi::setorigin (p, at);
	qc::W_SetCurrentAmmo (p);
	qc::player_stand1 (p, qk::cVR_MainHand);
	qc::player_stand1 (p, qk::cVR_OffHand);
	bi::viewmessage (p, Str::engine ("REVIVED\n15 HP"), 2.0f, qk::AR_MSG_KIND);
}

[[nodiscard]] int humanCount ()
{
	QCPP_VM ();
	int n = 0;
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
		n += person (p) ? 1 : 0;
	return n;
}

Ent rescueTarget (Ent helper)
{
	QCPP_VM ();
	if (!living (helper) || !person (helper) || qvr::hull::isProne (helper.ed ()))
		return G->world;
	if (onFlatScreen (helper) ? !qvr::hull::flatCrouchHeld (helper.ed ()) : !qvr::hull::isCrouched (helper.ed ()))
		return G->world;
	const glm::vec3 eye = qc::VRGetHeadPos (helper);
	const glm::vec3 look = bi::makevectors (helper->v_viewangle).forward;
	Ent nearest = G->world;
	float range = 64.0f;
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		if (!p->vr_downed_at || !inGame (p))
			continue;
		const glm::vec3 torso = p->origin + glm::vec3 (0, 0, -14);
		const float distance = qbi::vlen (helper->origin - p->origin);
		if (distance > range || qdot (look, qbi::normalize (torso - eye)) < 0.819152f) // 35 degrees
			continue;
		bi::traceline (eye, torso, 1.0f, helper);
		if (G->trace_startsolid || G->trace_fraction < 1.0f)
			continue;
		range = distance;
		nearest = p;
	}
	return nearest;
}

void rescue (Ent helper, Ent target)
{
	QCPP_VM ();
	if (helper->vr_reviving != target)
	{
		resetHold (helper);
		helper.set (&qfields::vr_reviving, target);
		helper.set (&qfields::vr_revive_start, G->time);
	}
	if (!target)
		return;
	const float elapsed = G->time - helper->vr_revive_start;
	if (elapsed >= 2.0f)
	{
		revive (target);
		resetHold (helper);
		bi::viewmessage (helper, Str::engine ("Teammate revived"), 1.0f, qk::AR_MSG_KIND);
	}
	else if (G->time >= helper->vr_revive_prompt)
	{
		helper.set (&qfields::vr_revive_prompt, G->time + 0.2f);
		const Str text = bi::sprintf (Str::engine ("Reviving %s\n%.0f%%"), target->netname.bits (), elapsed * 50.0f);
		bi::viewmessage (helper, text, 0.35f, qk::AR_MSG_KIND);
		bi::viewmessage (target, text, 0.35f, qk::AR_MSG_KIND);
	}
}
} // namespace arenacoop
} // namespace

namespace cooprules
{
bool multiplayer ()
{
	QCPP_VM ();
	return G->coop && !G->deathmatch && svs.maxclients > 1 && !qc::MGH_Active ();
}

DeathMode deathMode ()
{
	return qvr::vr_mp_death_mode.value == 1   ? DeathMode::Incapacitation
	       : qvr::vr_mp_death_mode.value == 2 ? DeathMode::Spectate
	                                          : DeathMode::Immediate;
}

void releaseBody (Ent p)
{
	if (!p->vr_downed_at || !p->vr_deathdoll_body)
		return;
	if (qc::VR_DeathDoll_Has (p))
		bi::remove (p->vr_deathdoll_body);
	p.set (&qfields::vr_deathdoll_body, Ent {0});
}

void disconnect (Ent p)
{
	releaseBody (p);
	arenacoop::resetHold (p);
	p.set (&qfields::vr_downed_at, 0.0f);
	p.set (&qfields::vr_fallen, 0.0f);
}

bool down (Ent p)
{
	QCPP_VM ();
	if (!multiplayer () || deathMode () != DeathMode::Incapacitation || G->intermission_running ||
	    !arenacoop::person (p) || p->deadflag || arenacoop::humanCount () < 2)
		return false;
	const game::SelfScope scope (p);
	arenacoop::resetHold (p);
	qc::VR_FlatDual_Die ();
	qc::VR_HandGrenade_LevelEnd (p);
	qc::VR_Reload_LevelEnd ();
	qc::VR_Carry_Dead (p);
	qc::VR_Chainsaw_Silence (p);
	p.set (&qfields::vr_downed_at, G->time);
	// CheckPowerups is suspended while down. Keep the expiry times for revival.
	p.set (&qfields::effects, static_cast<float> (static_cast<int> (p->effects) & ~static_cast<int> (qk::EF_DIMLIGHT)));
	p.set (&qfields::health, 0.0f);
	p.set (&qfields::deadflag, qk::DEAD_DEAD);
	p.set (&qfields::takedamage, qk::DAMAGE_NO);
	p.set (&qfields::solid, qk::SOLID_NOT);
	// Copy the killing impulse before stopping the player's own movement.
	const bool doll = qvr::vr_mp_downed_ragdoll.value && qc::VR_DeathDoll_Make (p);
	p.set (&qfields::movetype, doll ? qk::MOVETYPE_NONE : qk::MOVETYPE_TOSS);
	p.set (&qfields::velocity, glm::vec3 (0.0f));
	p.set (&qfields::modelindex, G->modelindex_player);
	p.set (&qfields::weaponmodel, Str::engine (""));
	p.set (&qfields::weaponmodel2, Str::engine (""));
	p.set (&qfields::view_ofs, glm::vec3 (0, 0, -8));
	p.set (&qfields::think, game::Fn (fnum::SUB_Null));
	p.set (&qfields::think2, game::Fn (fnum::SUB_Null));
	p.set (&qfields::flags, static_cast<float> (static_cast<int> (p->flags) & ~arenacoop::onGround));
	p.set (&qfields::angles, glm::vec3 (0.0f, p->angles.y, 0.0f));
	p.set (&qfields::frame, 41.0f); // player.mdl axdeth1..9 lands on its back
	bi::viewmessage (p, Str::engine ("YOU ARE DOWN\nA teammate can revive you"), 4.0f, qk::AR_MSG_KIND);
	for (Ent other = qc::VR_Player (); other; other = qc::VR_NextPlayer (other))
		if (arenacoop::living (other) && arenacoop::person (other))
			bi::viewmessage (other,
			                 bi::sprintf (Str::engine ("%s is down\nCrouch facing them for 2 seconds"), p->netname.bits ()),
			                 4.0f,
			                 qk::AR_MSG_KIND);
	return true;
}

void deathFrame ()
{
	QCPP_VM ();
	if (!multiplayer () || G->intermission_running || G->ar_down)
		return;
	const DeathMode mode = deathMode ();
	bool up = false, humanUp = false, fallen = false, downed = false;
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		if (!arenacoop::inGame (p))
			continue;
		if (p->vr_downed_at)
		{
			if (mode != DeathMode::Incapacitation)
				arenacoop::revive (p);
			else
			{
				downed = true;
				if (p->vr_deathdoll_body)
				{
					const Ent body = p->vr_deathdoll_body;
					if (qc::VR_DeathDoll_Has (p) && bi::isragdoll (body))
					{
						// Physics writes the model origin relative to its pose. Anchor the
						// player's feet to the actual bounds, including on moving platforms.
						glm::vec3 at = body->origin + (body->mins + body->maxs) * 0.5f;
						at.z = body->origin.z + body->mins.z + arenacoop::feet;
						bi::setorigin (p, at);
					}
					else if (G->time - p->vr_downed_at > 0.5f)
					{
						// No rig or no room in the physics pool. Leave a visible animated body.
						releaseBody (p);
						p.set (&qfields::movetype, qk::MOVETYPE_TOSS);
					}
				}
				p.set (&qfields::frame, 41.0f + qbi::min_ (8.0f, qbi::floor ((G->time - p->vr_downed_at) * 10.0f)));
			}
		}
		const bool alive = arenacoop::living (p);
		up |= alive;
		humanUp |= alive && arenacoop::person (p);
		fallen |= p->deadflag != 0.0f;
	}
	if (mode != DeathMode::Immediate && fallen && (!up || (downed && !G->ar_mgr && !humanUp)))
	{
		if (G->ar_mgr)
			qc::VR_ARENA_Wipe ();
		else if (!G->vr_coop_restart_at)
		{
			G->vr_coop_restart_at = G->time + 10.0f;
			qc::VR_ARENA_ShowAll (Str::engine ("TEAM DOWN\nRestart in 10 seconds or load a co-op save"), 10.0f);
		}
		else if (G->time >= G->vr_coop_restart_at && !G->vr_restart_queued)
		{
			G->vr_restart_queued = 1.0f;
			bi::localcmd (Str::engine ("restart fresh\n"));
		}
		return;
	}
	G->vr_coop_restart_at = 0.0f;
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		if (downed && arenacoop::inGame (p))
			arenacoop::rescue (p, arenacoop::rescueTarget (p));
		else if (p->vr_reviving)
			arenacoop::resetHold (p);
	}
}
} // namespace cooprules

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

// The last player to fall sees the team result instead.
void VR_ARENA_Fell (Ent self)
{
	if (cooprules::multiplayer () && cooprules::deathMode () != cooprules::DeathMode::Immediate &&
	    qc::VR_ARENA_AnyPlayerUp ())
	{
		arenacoop::sayDown (self);
	}
}

// Normal respawn requests cannot bypass a rescue or a spectator wait.
float VR_ARENA_StaysDown (Ent self)
{
	QCPP_VM ();
	if (!cooprules::multiplayer () || cooprules::deathMode () == cooprules::DeathMode::Immediate)
		return 0.0f;
	self.set (&qfields::deadflag, arenacoop::dead);
	self.set (&qfields::health, 0.0f);
	return 1.0f;
}

// Once the death animation ends, keep a spectator's camera active until the map or wave changes.
float VR_ARENA_FallenThink (Ent self)
{
	QCPP_VM ();
	if (!cooprules::multiplayer () || !arenacoop::person (self) || cooprules::deathMode () == cooprules::DeathMode::Immediate)
	{
		return 0.0f;
	}
	if (self->vr_fallen == 0.0f)
	{
		if (!qc::VR_ARENA_AnyPlayerUp ())
		{
			return 1.0f;
		}
		arenacoop::lookOn (self);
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
			if (p->vr_downed_at)
				arenacoop::revive (p);
			else
			{
				qc::setspawnparms (p);
				qc::PutClientInServer ();
			}
			bi::dprint (bi::sprintf (Str::engine ("arena: %s is back (wave %g)\n"), p->netname.bits (), G->ar_wave));
		}
	}
}

// PutClientInServer's end: a player who comes in once the run's first ones were stripped (VR_ARENA_Frame).
void VR_ARENA_PlayerIn (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::vr_fallen, 0.0f); // (the view their own again)
	self.set (&qfields::vr_downed_at, 0.0f);
	arenacoop::resetHold (self);
	if (!arenacoop::coopRun () || !G->ar_stripped)
	{
		return;
	}
	qc::VR_ARENA_StripPlayer (self);
	self.set (&qfields::health, self->max_health);
}

} // namespace qc
