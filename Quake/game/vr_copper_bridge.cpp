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
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// return !(e.flags & FL_CLIENT) && (e.cu_th_die || e.cu_th_pain);
	t0 = !(float)((int)E (e)->flags & (int)qk::FL_CLIENT);
	if (QI (t0))
	{
		t1 = QI (E (e)->cu_th_die.bits () || E (e)->cu_th_pain.bits ());
	}
	return t0 && QF (t1);
}

// vr_copper_bridge.qc:23
float VR_CU_DamageOurs (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CU_DamageOurs);
	float t0;
	// if(CU_Run(targ))
	t0 = qc::CU_Run (targ) != 0.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(targ.takedamage && damage > 0)
	t0 = E (targ)->takedamage;
	if (t0 && (damage > 0.0f))
	{
		// T_Damage(targ, inflictor, attacker, damage);
		qc::T_Damage (targ, inflictor, attacker, damage);
	}
	// return TRUE;
	return 1.0f;
}

// vr_copper_bridge.qc:36
float CU_Damage (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CU_Damage);
	// if(!targ.takedamage)
	if (!QI (E (targ)->takedamage))
	{
		// return FALSE;
		return 0.0f;
	}
	// (sysdmg: a player's hit on a Copper monster scaled as on ours and AD's: vr_damage_to_enemies, the sneak attack)
	if (((int)E (attacker)->flags & (int)qk::FL_CLIENT) && ((int)E (targ)->flags & (int)qk::FL_MONSTER))
	{
		damage = damage * qbi::cvar_hget (G->cvarh_vr_damage_to_enemies) * qc::VR_Stealth_SneakMult (targ, attacker);
	}
	// cu_T_Damage(targ, inflictor, attacker, damage, 0);
	qc::cu_T_Damage (targ, inflictor, attacker, damage, 0.0f);
	// return TRUE;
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
	float t0;
	// if(!CU_Rules())
	t0 = qc::CU_Rules ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	// cu_worldspawn(); // (self is the world)
	qc::cu_worldspawn (self);
	// };
}

// vr_copper_bridge.qc:55
void CU_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CU_Frame);
	float t0;
	int oself, b;
	// if(!CU_Rules())
	t0 = qc::CU_Rules ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(cu_initCleanup)
	if (G->cu_initCleanup != 0.0f)
	{
		// cu_initCleanup = cu_initCleanup - 1; // (a loaded game's settling frames: Copper's skill buttons wait for them)
		G->cu_initCleanup = G->cu_initCleanup - 1.0f;
	}
	// if(cu_skill != skill)
	if (G->cu_skill != G->skill)
	{
		// cu_skill = skill;
		G->cu_skill = G->skill;
		// entity oself = self;
		oself = G->self.ofs ();
		// entity b = cu_skill_head;
		b = G->cu_skill_head.ofs ();
		// while(b)
		for (;;)
		{
			frame.loop ();
			if (!b)
				break;
			// self = b;
			G->self = Ent (b);
			// cu_skillbutton_activate();
			qc::cu_skillbutton_activate ();
			// b = b.owner;
			b = E (b)->owner.ofs ();
		}
		// }
		// self = oself;
		G->self = Ent (oself);
	}
	// cu_framecount = cu_framecount + 1;
	G->cu_framecount = G->cu_framecount + 1.0f;
	// };
}

// vr_copper_bridge.qc:87
void CU_SpawnTargets_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CU_SpawnTargets_Think);
	const Ent self = game::self ();
	// if(self.enemy.classname == "player")
	if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
	{
		// cu_activator = self.enemy;
		G->cu_activator = self->enemy;
		// cu_SUB_UseEntTargets(self.owner);
		qc::cu_SUB_UseEntTargets (self->owner);
	}
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_copper_bridge.qc:97
void CU_PlayerSpawnedAt (Ent self, Ent xSpot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CU_PlayerSpawnedAt);
	float after, ternary, t0, t1;
	int l, t;
	// if(!CU_Rules() || xSpot == world || xSpot.target == "" ||
	t0 = !qc::CU_Rules ();
	t1 = xSpot == G->world;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (xSpot)->target, qstr::empty);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// substring(xSpot.classname, 0, 12) != "info_player_")
		t1 = QCPP_SNE (bi::substring (E (xSpot)->classname, 0.0f, 12.0f).id (), qstr::info_player);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float after = 0;
	after = 0.0f;
	// entity l = world;
	l = G->world.ofs ();
	// while((l = find(l, classname, "target_lock")))
	for (;;)
	{
		frame.loop ();
		l = bi::find (Ent (l), fld::classname, qstr::target_lock).ofs ();
		if (!QI (F (OFS_RETURN)))
			break;
		// if(l.think == cu_lock_targets && l.nextthink > time) { after = max(after, l.nextthink); }
		t0 = E (l)->think == G->cu_lock_targets;
		if (QI (t0))
		{
			t1 = E (l)->nextthink > G->time;
		}
		if (!(t0 && t1))
			continue;
		after = qbi::max_ (after, E (l)->nextthink);
	}
	// }
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "cu_spawntargets";
	Ent (t).set (&qfields::classname, qstr::cu_spawntargets);
	// t.owner = xSpot;
	Ent (t).set (&qfields::owner, xSpot);
	// t.enemy = self;
	Ent (t).set (&qfields::enemy, self);
	// t.think = CU_SpawnTargets_Think;
	Ent (t).set (&qfields::think, G->CU_SpawnTargets_Think);
	// t.nextthink = after > 0 ? after + 0.05 : time;
	if (after > 0.0f)
	{
		ternary = after + 0.0500000007f;
	}
	else
	{
		ternary = G->time;
	}
	Ent (t).set (&qfields::nextthink, ternary);
	// };
}

// vr_copper_bridge.qc:118
void VR_CU_Autosave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CU_Autosave);
	// if(!deathmatch && !coop)
	if ((!G->deathmatch) && (!G->coop))
	{
		// localcmd("vr_autosave_now\n");
		bi::localcmd (qstr::vr_autosave_now_nl);
	}
	// };
}

// vr_copper_bridge.qc:128
void VR_CU_ShaftBlocked (Ent xBlocker)
{
	const FnFrame frame (fnum::VR_CU_ShaftBlocked);
	// VR_Shaft_Blocked(xBlocker);
	qc::VR_Shaft_Blocked (xBlocker);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void CU_Run ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::CU_Run (Ent (I (OFS_PARM0)));
}
void VR_CU_DamageOurs ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_CU_DamageOurs (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void CU_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::CU_Damage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void CU_WorldSpawn ()
{
	float* const qg = qcvm->globals;
	qc::CU_WorldSpawn (game::self ());
	QCPP_DONEG ();
}
void CU_Frame ()
{
	float* const qg = qcvm->globals;
	qc::CU_Frame ();
	QCPP_DONEG ();
}
void CU_SpawnTargets_Think ()
{
	float* const qg = qcvm->globals;
	qc::CU_SpawnTargets_Think ();
	QCPP_DONEG ();
}
void CU_PlayerSpawnedAt ()
{
	float* const qg = qcvm->globals;
	qc::CU_PlayerSpawnedAt (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_CU_Autosave ()
{
	float* const qg = qcvm->globals;
	qc::VR_CU_Autosave ();
	QCPP_DONEG ();
}
void VR_CU_ShaftBlocked ()
{
	float* const qg = qcvm->globals;
	qc::VR_CU_ShaftBlocked (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
