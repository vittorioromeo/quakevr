// vr_copper_bridge.cpp -- the game code of QuakeC's vr_copper_bridge.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_server_counter.hpp"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/copper_cu.h"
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
