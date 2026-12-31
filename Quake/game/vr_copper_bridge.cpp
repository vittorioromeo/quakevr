// vr_copper_bridge.cpp -- the game code of QuakeC's vr_copper_bridge.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_server_counter.hpp"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/copper_cu.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "gview/vr_copper_bridge.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
qvr::mem::ServerCounter cuPostHits {}; // sysdmg: Copper monsters' hits our hooks ran on (VR_CU_PostHits: the systems test reads it)
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_copper_bridge.qc:18
float CU_Run (Ent e)
{
	QCPP_FN (CU_Run);
	return !(float)((int)E (e)->flags & (int)qk::FL_CLIENT) && (E (e)->cu_th_die.bits () || E (e)->cu_th_pain.bits ());
}

// vr_copper_bridge.qc:23
float VR_CU_DamageOurs (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_FN (VR_CU_DamageOurs);
	if (qc::CU_Run (targ) != 0.0f)
	{
		return 0.0f;
	}
	if (E (targ)->takedamage && (damage > 0.0f))
	{
		qc::T_Damage (targ, inflictor, attacker, damage);
	}
	return 1.0f;
}

// how many players there are: a `count` of -4
float VR_CU_Players ()
{
	QCPP_VM ();
	float players = 0.0f;
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		players = players + 1.0f;
	}
	return players;
}

// ---- Copper's items (cu_items.cpp), for ours in its maps: hidden until something triggers them, hanging where the map put
// them (spawnflag 4, a rune's 16), back after `wait` as often as `count` says (0: always; -4: once for each player), and
// what a trigger does to one that has been there.

static bool copperFloats (Ent item)
{
	const int flag = item->classname == QS ("item_sigil") ? 16 : (int)qk::cu_ITEM_SUSPENDED;
	return ((int)item->spawnflags & flag) != 0;
}

bool VR_CU_ItemFloats (Ent self)
{
	QCPP_VM ();
	return qc::CU_Rules () != 0.0f && copperFloats (self);
}

// Dropped to the floor (PlaceItem) it found none. Copper's boxes are wider than ours, a weapon's and its biosuit's reach
// less far down, and it drops the whole box where ours (VR_DropToFloor) looks along five lines, so a map may have put it on
// a ledge ours slips off, on a clip brush the lines go through, or with ours in the floor: with Copper's box, swept as a
// solid's. A key or a rune stays in the level whatever comes. False: it goes (Copper's would, too).
bool VR_CU_ItemDrops (Ent self, float wasZ)
{
	QCPP_VM ();
	if (!qc::CU_Rules ())
	{
		return false;
	}
	const glm::vec3 lo = self->mins;
	const glm::vec3 hi = self->maxs;
	const bool corner = lo.x == 0.0f;
	const float down = self->classname == QS ("item_artifact_envirosuit") ? -8.0f : lo.z > -8.0f ? 0.0f : lo.z;
	const float solid = self->solid;
	bi::setsize (self,
	             corner ? glm::vec3 (0.0f, 0.0f, down) : glm::vec3 (-16.0f, -16.0f, down),
	             corner ? glm::vec3 (32.0f, 32.0f, 56.0f) : glm::vec3 (16.0f, 16.0f, down + 56.0f));
	const game::SelfScope scope (self);
	self.set (&qfields::solid, qk::SOLID_BBOX);
	const bool found = bi::droptofloor () != 0.0f;
	self.set (&qfields::solid, solid);
	bi::setsize (self, lo, hi);
	glm::vec3 place = self->origin;
	if (found)
	{
		place.z = place.z + down - lo.z;
	}
	else if (self->classname == QS ("item_key1") || self->classname == QS ("item_key2") ||
	         self->classname == QS ("item_sigil"))
	{
		place.z = wasZ;
	}
	else
	{
		return false;
	}
	bi::setorigin (self, place);
	return true;
}

// Whether something in the map triggers it: it is hidden until then. (`use` "SUB_regen", an old trick of maps: there from
// the start, brought back by a trigger.)
bool VR_CU_ItemWaits (Ent self)
{
	QCPP_VM ();
	return qc::CU_Rules () != 0.0f && self->use != game::Fn (fnum::SUB_regen) && qc::cu_SUB_VerifyTriggerable (self) != 0.0f;
}

// a hidden item's trigger
void VR_CU_ItemAppear (Ent self)
{
	QCPP_FN (VR_CU_ItemAppear);
	if (self->solid != qk::SOLID_NOT)
	{
		return;
	}
	qc::item_spawn (self);
	self.set (&qfields::use, game::Fn (self->wait != 0.0f ? fnum::VR_CU_ItemUse : fnum::VR_CU_ItemAppear));
	qc::cu_ItemPiff (self);
	if (G->deathmatch == 0.0f)
	{
		qc::SpawnAmmoBoxWeapons (self); // (in deathmatch no box of a map throws for a gun: SpawnAllAmmoBoxWeapons)
	}
}

// the trigger of one that has been there: it no longer comes back by itself, or it is back at once
void VR_CU_ItemUse (Ent self)
{
	QCPP_FN (VR_CU_ItemUse);
	if (self->wait > 0.0f)
	{
		self.set (&qfields::wait, 0.0f);
		if (self->think2 == game::Fn (fnum::SUB_regen))
		{
			self.set (&qfields::think2, game::Fn (fnum::SUB_Null));
		}
		return;
	}
	if (self->solid == qk::SOLID_NOT)
	{
		qc::SUB_regen (self);
	}
}

// taken (itemTouch): when it comes back
void VR_CU_ItemTaken (Ent item)
{
	QCPP_VM ();
	if (item->wait > 0.0f)
	{
		item.set (&qfields::think2, game::Fn (fnum::SUB_regen));
		item.set (&qfields::nextthink2, G->time + item->wait);
	}
	else if (item->wait < 0.0f || item->use == game::Fn (fnum::VR_CU_ItemAppear))
	{
		item.set (&qfields::use, game::Fn (fnum::VR_CU_ItemUse));
	}
	else if (item->use == game::Fn (fnum::VR_CU_ItemUse))
	{
		item.set (&qfields::use, game::Fn (fnum::SUB_Null));
	}
	if (item->count == -4.0f)
	{
		item.set (&qfields::count, qc::VR_CU_Players ());
	}
	if (item->count > 0.0f)
	{
		item.set (&qfields::count, item->count - 1.0f);
		if (item->count == 0.0f)
		{
			item.set (&qfields::use, game::Fn (fnum::SUB_Null));
			item.set (&qfields::think2, game::Fn (fnum::SUB_Null));
		}
	}
}

// Copper's target_drop: a hanging item falls (one in a hand does when it is let go)
void VR_CU_ItemFall (Ent item)
{
	QCPP_VM ();
	item.set (&qfields::spawnflags, (float)((int)item->spawnflags & ~(int)qk::cu_ITEM_SUSPENDED));
	item.set (&qfields::vr_wear_floats, 0.0f);
	if (item->carry_player)
	{
		return;
	}
	item.set (&qfields::flags, (float)((int)item->flags & ~(int)qk::FL_ONGROUND));
	item.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	item.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 1.0f));
}

// vr_copper_bridge.qc:36
float CU_Damage (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_FN (CU_Damage);
	if (!QI (E (targ)->takedamage))
	{
		return 0.0f;
	}
	// (sysdmg: a player's hit on a Copper monster scaled as on ours and AD's: vr_damage_to_enemies, the sneak attack)
	if (((int)E (attacker)->flags & (int)qk::FL_CLIENT) && ((int)E (targ)->flags & (int)qk::FL_MONSTER))
	{
		damage = damage * qvr::vr_damage_to_enemies.value * qc::VR_Stealth_SneakMult (targ, attacker);
	}
	qc::cu_T_Damage (targ, inflictor, attacker, damage, 0.0f);
	return 1.0f;
}

// sysdmg (systems audit A top 2 / A Damage 2): the VR damage hooks after Copper's damage took `take` off its monster
// (cu_T_Damage), as AD's (VR_AD_Hit): gore, wounds, small gibs, the flinch, damage numbers, bullet time. No knockdown:
// Copper's monsters run by Copper's cu_th_* (a knockdown's recovery runs th_run). A count for the systems test.
void VR_CU_PostHit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	if (take <= 0.0f || !((int)E (targ)->flags & (int)qk::FL_MONSTER))
	{
		return;
	}
	qc::VR_PostHit (targ, inflictor, attacker, take, 0.0f, false);
	cuPostHits.record ();
}

int VR_CU_PostHits ()
{
	return cuPostHits.value ();
}

// Copper's intermission is our player's (client.cpp's IntermissionThink leaves it): its stage, until when a press does
// nothing, and the map it leads to.
void VR_CU_Intermission (float stage, float until, game::Str nextMap)
{
	QCPP_VM ();
	G->cu_intermission = stage; // (Copper's screen shake asks it)
	G->intermission_running = stage;
	G->intermission_exittime = until;
	G->nextmap = nextMap;
}

// Our entities fire Copper's, which read its activator (SUB_UseTargets; the other way: cu_SUB_UseNextTarget)
void VR_CU_ShareActivator ()
{
	QCPP_VM ();
	if (qc::CU_Rules () != 0.0f)
	{
		G->cu_activator = G->activator;
	}
}

// In a Copper map an entity fires its target2, target3 and target4 too. Dwell's two bosses fire theirs themselves, one at
// the end of each phase (dw_bosses.cpp).
bool VR_CU_MoreTargets (Ent e)
{
	return qc::CU_Rules () && e->dw_mon != qk::DW_MON_D1BOSS && e->dw_mon != qk::DW_MON_D2BOSS &&
	       (QCPP_SNE (e->cu_target2, game::Str {}) || QCPP_SNE (e->cu_target3, game::Str {}) ||
	        QCPP_SNE (e->cu_target4, game::Str {}));
}

// Who a dead monster's targets are fired by in a Copper map (cu_monster_death_use): the player who killed it, or, killed by
// another monster or the map, the one it fought before, or the nearest: what it wakes comes for a player.
Ent VR_CU_PlayerBehind (Ent monster)
{
	QCPP_VM ();
	if (QCPP_SEQ (E (monster->enemy)->classname, QS ("player")))
	{
		return monster->enemy;
	}
	if (QCPP_SEQ (E (monster->oldenemy)->classname, QS ("player")))
	{
		return monster->oldenemy;
	}
	return qc::cu_get_closest_client (monster);
}

// vr_copper_bridge.qc:46
void CU_WorldSpawn (Ent self)
{
	QCPP_FN (CU_WorldSpawn);
	if (!QI (qc::CU_Rules ()))
	{
		return;
	}
	// (self is the world)
	qc::cu_worldspawn (self);
}

// vr_copper_bridge.qc:55
void CU_Frame ()
{
	QCPP_FN (CU_Frame);
	if (!QI (qc::CU_Rules ()))
	{
		return;
	}
	if (G->cu_initCleanup != 0.0f)
	{
		// (a loaded game's settling frames: Copper's skill buttons wait for them)
		G->cu_initCleanup = G->cu_initCleanup - 1.0f;
	}
	if (G->cu_skill != G->skill)
	{
		G->cu_skill = G->skill;
		int oself = G->self.ofs ();
		int b = G->cu_skill_head.ofs ();
		while (frame.turn () && b)
		{
			G->self = Ent (b);
			qc::cu_skillbutton_activate ();
			b = E (b)->owner.ofs ();
		}
		G->self = Ent (oself);
	}
	G->cu_framecount = G->cu_framecount + 1.0f;
}

// vr_copper_bridge.qc:87
void CU_SpawnTargets_Think ()
{
	QCPP_FN (CU_SpawnTargets_Think);
	const Ent self = game::self ();
	if (QCPP_SEQ (E (self->enemy)->classname, QS ("player")))
	{
		G->cu_activator = self->enemy;
		qc::cu_SUB_UseEntTargets (self->owner);
	}
	bi::remove (G->self);
}

// vr_copper_bridge.qc:97
void CU_PlayerSpawnedAt (Ent self, Ent xSpot)
{
	QCPP_FN (CU_PlayerSpawnedAt);
	float t0 = !qc::CU_Rules ();
	float t1 = xSpot == G->world;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (xSpot)->target, QS (""));
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SNE (bi::substring (E (xSpot)->classname, 0.0f, 12.0f).id (), QS ("info_player_"));
	}
	if (t0 || t1)
	{
		return;
	}
	float after = 0.0f;
	int l = G->world.ofs ();
	while (frame.turn ())
	{
		l = bi::find (Ent (l), fld::classname, QS ("target_lock")).ofs ();
		if (!QI (F (OFS_RETURN)))
			break;
		t0 = E (l)->think == game::Fn (fnum::cu_lock_targets);
		if (QI (t0))
		{
			t1 = E (l)->nextthink > G->time;
		}
		if (!(t0 && t1))
			continue;
		after = qbi::max_ (after, E (l)->nextthink);
	}
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, QS ("cu_spawntargets"));
	Ent (t).set (&qfields::owner, xSpot);
	Ent (t).set (&qfields::enemy, self);
	Ent (t).set (&qfields::think, game::Fn (fnum::CU_SpawnTargets_Think));
	Ent (t).set (&qfields::nextthink, after > 0.0f ? after + 0.0500000007f : G->time);
}

// vr_copper_bridge.qc:118
void VR_CU_Autosave ()
{
	QCPP_FN (VR_CU_Autosave);
	if ((!G->deathmatch) && (!G->coop))
	{
		bi::localcmd (QS ("vr_autosave_now\n"));
	}
}

// vr_copper_bridge.qc:128
void VR_CU_ShaftBlocked (Ent xBlocker)
{
	const FnFrame frame (fnum::VR_CU_ShaftBlocked);
	qc::VR_Shaft_Blocked (xBlocker);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
