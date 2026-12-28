// vr_copper_bridge.cpp -- the game code of QuakeC's vr_copper_bridge.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_server_counter.hpp"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/copper_cu.h"
#include "decls/vr_stealth.h"
#include "gview/vr_copper_bridge.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int CU_Run = 24480;
constexpr int VR_CU_DamageOurs = 24481;
constexpr int CU_Damage = 24482;
constexpr int CU_WorldSpawn = 24483;
constexpr int CU_Frame = 24484;
constexpr int CU_SpawnTargets_Think = 24485;
constexpr int CU_PlayerSpawnedAt = 24486;
constexpr int VR_CU_Autosave = 24487;
constexpr int VR_CU_ShaftBlocked = 24488;
constexpr int cu_lock_targets = 22501;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cu_spawntargets {76142}; // "cu_spawntargets"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm info_player {76141}; // "info_player_"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm target_lock {75925}; // "target_lock"
constexpr game::StrImm vr_autosave_now_nl {76143}; // "vr_autosave_now\n"
} // namespace qstr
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
	QCPP_VM ();
	const FnFrame frame (fnum::CU_Run);
	return !(float)((int)E (e)->flags & (int)qk::FL_CLIENT) && (E (e)->cu_th_die.bits () || E (e)->cu_th_pain.bits ());
}

// vr_copper_bridge.qc:23
float VR_CU_DamageOurs (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CU_DamageOurs);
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

// vr_copper_bridge.qc:36
float CU_Damage (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CU_Damage);
	if (!QI (E (targ)->takedamage))
	{
		return 0.0f;
	}
	// (sysdmg: a player's hit on a Copper monster scaled as on ours and AD's: vr_damage_to_enemies, the sneak attack)
	if (((int)E (attacker)->flags & (int)qk::FL_CLIENT) && ((int)E (targ)->flags & (int)qk::FL_MONSTER))
	{
		damage = damage * qbi::cvar_hget (G->cvarh_vr_damage_to_enemies) * qc::VR_Stealth_SneakMult (targ, attacker);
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

// vr_copper_bridge.qc:46
void CU_WorldSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CU_WorldSpawn);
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
	QCPP_VM ();
	const FnFrame frame (fnum::CU_Frame);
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
	QCPP_VM ();
	const FnFrame frame (fnum::CU_SpawnTargets_Think);
	const Ent self = game::self ();
	if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
	{
		G->cu_activator = self->enemy;
		qc::cu_SUB_UseEntTargets (self->owner);
	}
	bi::remove (G->self);
}

// vr_copper_bridge.qc:97
void CU_PlayerSpawnedAt (Ent self, Ent xSpot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CU_PlayerSpawnedAt);
	float t0 = !qc::CU_Rules ();
	float t1 = xSpot == G->world;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (xSpot)->target, qstr::empty);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SNE (bi::substring (E (xSpot)->classname, 0.0f, 12.0f).id (), qstr::info_player);
	}
	if (t0 || t1)
	{
		return;
	}
	float after = 0.0f;
	int l = G->world.ofs ();
	while (frame.turn ())
	{
		l = bi::find (Ent (l), fld::classname, qstr::target_lock).ofs ();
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
	Ent (t).set (&qfields::classname, qstr::cu_spawntargets);
	Ent (t).set (&qfields::owner, xSpot);
	Ent (t).set (&qfields::enemy, self);
	Ent (t).set (&qfields::think, game::Fn (fnum::CU_SpawnTargets_Think));
	Ent (t).set (&qfields::nextthink, after > 0.0f ? after + 0.0500000007f : G->time);
}

// vr_copper_bridge.qc:118
void VR_CU_Autosave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CU_Autosave);
	if ((!G->deathmatch) && (!G->coop))
	{
		bi::localcmd (qstr::vr_autosave_now_nl);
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
