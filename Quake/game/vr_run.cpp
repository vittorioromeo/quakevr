// vr_run.cpp -- the game code of QuakeC's vr_run.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_run.h"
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
constexpr int cvar_set = 49;
constexpr int localcmd = 39;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int sprintf = 65;
constexpr int bprint = 21;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Run_NewParms = 2940;
constexpr int VR_Run_Damage = 2941;
constexpr int VR_Run_RefusesPickup = 2942;
constexpr int VR_Run_RefusesFire = 2943;
constexpr int VR_Run_RefusesEnt = 2944;
constexpr int VR_Run_ItemSpawned = 2945;
constexpr int VR_Run_MapSpawned = 2946;
constexpr int VR_Run_ForcesElite = 2947;
constexpr int VR_Run_Respawn = 2948;
constexpr int VR_Run_MonsterSpawning = 2949;
constexpr int VR_Run_MonsterCopy = 2950;
constexpr int VR_Run_EnemiesCheck = 2951;
constexpr int VR_Run_EnemiesChains = 2952;
constexpr int VR_Run_HubAsks = 2953;
constexpr int VR_Run_TestCheck = 2954;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_run.qc:17
void VR_Run_NewParms ()
{
	const FnFrame frame (fnum::VR_Run_NewParms, 1);
	bool t0;
	// if(VR_GameUtil_InTutorialMap()) return; // (the tutorial's own loadout)
	t0 = qc::VR_GameUtil_InTutorialMap() != 0.0f;
	if (t0)
	{
		return;
	}
	// VR_RunStartWeapon_NewParms();
	qc::VR_RunStartWeapon_NewParms();
	// };
}

// vr_run.qc:23
float VR_Run_Damage (int targ, int, float damage)
{
	const FnFrame frame (fnum::VR_Run_Damage, 3);
	// return VR_RunGlassCannon_Damage(targ, damage);
	return qc::VR_RunGlassCannon_Damage(targ, damage);
}

// vr_run.qc:28
float VR_Run_RefusesPickup (float wid)
{
	const FnFrame frame (fnum::VR_Run_RefusesPickup, 2);
	// return VR_RunMeleeOnly_Refuses(wid);
	return qc::VR_RunMeleeOnly_Refuses(wid);
}

// vr_run.qc:33
float VR_Run_RefusesFire (float wid)
{
	const FnFrame frame (fnum::VR_Run_RefusesFire, 2);
	// return VR_RunMeleeOnly_Refuses(wid);
	return qc::VR_RunMeleeOnly_Refuses(wid);
}

// vr_run.qc:40
float VR_Run_RefusesEnt (int e)
{
	const FnFrame frame (fnum::VR_Run_RefusesEnt, 2);
	// return VR_RunMeleeOnly_RefusesEnt(e);
	return qc::VR_RunMeleeOnly_RefusesEnt(e);
}

// vr_run.qc:45
void VR_Run_ItemSpawned ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_ItemSpawned, 1);
	// VR_RunPickups_ItemSpawned();
	QCPP_CALL(202982, 0, qct::VR_RunPickups_ItemSpawned);
	// };
}

// vr_run.qc:52
void VR_Run_MapSpawned (float held)
{
	const FnFrame frame (fnum::VR_Run_MapSpawned, 2);
	// VR_RunPickups_MapSpawned(held);
	qc::VR_RunPickups_MapSpawned(held);
	// };
}

// vr_run.qc:59
float VR_Run_ForcesElite (int e)
{
	const FnFrame frame (fnum::VR_Run_ForcesElite, 2);
	// return VR_RunAllElites_Forces(e);
	return qc::VR_RunAllElites_Forces(e);
}

// vr_run.qc:65
float VR_Run_Respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_Respawn, 1);
	// return VR_RunIronman_Respawn();
	QCPP_CALL(202990, 0, qct::VR_RunIronman_Respawn);
	return F(OFS_RETURN);
}

// vr_run.qc:74
float VR_Run_MonsterSpawning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_MonsterSpawning, 1);
	const Ent self = game::self ();
	float t0;
	// if(VR_GameUtil_InTutorialMap()) return 0;
	t0 = qc::VR_GameUtil_InTutorialMap() != 0.0f;
	if (QI(t0))
	{
		return 0.0f;
	}
	// self.vr_run_mapclass = self.classname;
	self.set (&qfields::vr_run_mapclass, self->classname);
	// VR_RunEnemyRandom_Swap();
	qc::VR_RunEnemyRandom_Swap();
	// self.vr_run_kind = self.classname;
	self.set (&qfields::vr_run_kind, self->classname);
	// self.vr_run_kindflags = self.spawnflags;
	self.set (&qfields::vr_run_kindflags, self->spawnflags);
	// return VR_RunEnemyCount_Copies();
	return qc::VR_RunEnemyCount_Copies();
}

// vr_run.qc:84
float VR_Run_MonsterCopy (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_MonsterCopy, 4);
	const Ent self = game::self ();
	int orig;
	// entity orig = other;
	orig = G->other.ofs ();
	// if(orig.vr_run_kind == "") return FALSE; // (gone: its edict another's now)
	if (QCPP_SEQ(E(orig)->vr_run_kind, QSTR(53425, "")))
	{
		return 0.0f;
	}
	// self.vr_run_mapclass = self.classname;
	self.set (&qfields::vr_run_mapclass, self->classname);
	// if(self.classname != orig.vr_run_kind)
	if (QI(QCPP_SNE(self->classname, E(orig)->vr_run_kind)))
	{
		// VR_RunEnemyRandom_Become(orig.vr_run_kind, orig.vr_run_kindflags); // (its monster's swap, on the same keys)
		qc::VR_RunEnemyRandom_Become(QI(E(orig)->vr_run_kind.bits ()), E(orig)->vr_run_kindflags);
	}
	// self.vr_run_kind = self.classname;
	self.set (&qfields::vr_run_kind, self->classname);
	// return VR_RunEnemyCount_Place(k, orig);
	return qc::VR_RunEnemyCount_Place(k, orig);
}

// vr_run.qc:99
float VR_Run_EnemiesCheck (float count, float random)
{
	const FnFrame frame (fnum::VR_Run_EnemiesCheck, 2);
	float ok, t0;
	// float ok = VR_RunEnemyRandom_Check(random);
	ok = qc::VR_RunEnemyRandom_Check(random);
	// return VR_RunEnemyCount_Check(count) && ok;
	t0 = qc::VR_RunEnemyCount_Check(count);
	return t0 && ok;
}

// vr_run.qc:104
float VR_Run_EnemiesChains ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_EnemiesChains, 1);
	// float() VR_Run_EnemiesChains = { return VR_RunEnemyCount_Chains(); };
	QCPP_CALL(203039, 0, qct::VR_RunEnemyCount_Chains);
	return F(OFS_RETURN);
}

// vr_run.qc:113
float VR_Run_HubAsks (int trig)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_HubAsks, 2);
	float inside, t0;
	int t1 = I(81444); // (read before written on a path: the VM's slot)
	// if(mapname != "vrstart" || trig.map != "start" || deathmatch || coop) return FALSE;
	t0 = QCPP_SNE(G->mapname, QSTR(56533, "vrstart"));
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(trig)->map, QSTR(54065, "start")));
	}
	if (((t0 || QF(t1)) || G->deathmatch) || G->coop)
	{
		return 0.0f;
	}
	// if(cvar_hget(cvarh_vr_run_hubgo))
	t0 = qbi::cvar_hget(G->cvarh_vr_run_hubgo) != 0.0f;
	if (QI(t0))
	{
		// cvar_set("vr_run_hubgo", "0");
		QBUILTIN(qb::cvar_set, QSTR(53058, "vr_run_hubgo"), QSTR(53525, "0"));
		// return FALSE;
		return 0.0f;
	}
	// if(!cvar_hget(cvarh_vr_runsetup_ask)) return FALSE;
	t0 = qbi::cvar_hget(G->cvarh_vr_runsetup_ask);
	if (!QI(t0))
	{
		return 0.0f;
	}
	// float inside = ((time - vr_run_hub_touched) < 0.5);
	inside = (G->time - G->vr_run_hub_touched) < 0.5f;
	// vr_run_hub_touched = time;
	G->vr_run_hub_touched = G->time;
	// if(!inside) localcmd("vr_runsetup hub\n");
	if (!QI(inside))
	{
		QBUILTIN(qb::localcmd, QSTR(57072, "vr_runsetup hub\n"));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_run.qc:131
float VR_Run_TestCheck (float w, float g_, float m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_TestCheck, 4);
	float t1 = F(81444); // (read before written on a path: the VM's slot)
	float ok, sg, sm, load, noShotgun, noAxe, gunHolster, meleeHolster, ternary, t0;
	int p;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!p) { dprint("vr_run_check: no player\n"); return FALSE; }
	if (!p)
	{
		QBUILTIN(qb::dprint, QSTR(57073, "vr_run_check: no player\n"));
		return 0.0f;
	}
	// float ok = TRUE;
	ok = G->TRUE_;
	// float sg = floor(w / 10);
	sg = qbi::floor(w / 10.0f);
	// float sm = w - sg * 10;
	sm = w - (sg * 10.0f);
	// float load = TRUE;
	load = G->TRUE_;
	// float noShotgun = !(p.items & IT_SHOTGUN);
	noShotgun = !(float)((int)E(p)->items & (int)G->TRUE_);
	// float noAxe = !(p.items & IT_AXE);
	noAxe = !(float)((int)E(p)->items & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// float gunHolster = p.holsterweapon3;
	gunHolster = E(p)->holsterweapon3;
	// float meleeHolster = p.holsterweapon2;
	meleeHolster = E(p)->holsterweapon2;
	// if(sg == RUN_SG_SHOTGUN)
	if (sg == G->cVR_OffHand)
	{
		// load = ((!noShotgun) && (gunHolster == WID_SHOTGUN));
		load = (!noShotgun) && (gunHolster == 4.0f);
		// else if(sg == RUN_SG_NAILPISTOL)
	}
	else if (sg == G->TRUE_)
	{
		// load = (noShotgun && (gunHolster == WID_NAILPISTOL) && ((p.hipnotic_items & HIP_IT_NAILPISTOL) != 0));
		t0 = noShotgun && (gunHolster == 29.0f);
		if (QI(t0))
		{
			t1 = (float)((int)E(p)->hipnotic_items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f;
		}
		load = t0 && t1;
		// if(p.holsterweaponinst3.wi_clip != VR_NailPistol_MagSize()) load = FALSE;
		t0 = E(E(p)->holsterweaponinst3)->wi_clip;
		t0 = t0 != qc::VR_NailPistol_MagSize();
		if (QI(t0))
		{
			load = G->cVR_OffHand;
		}
		// if(p.ammo_nails < 50) load = FALSE;
		if (E(p)->ammo_nails < 50.0f)
		{
			load = G->cVR_OffHand;
		}
		// else if(sg == RUN_SG_REVOLVER)
	}
	else if (sg == G->VR_ATT_DAGGER_)
	{
		// load = (noShotgun && (gunHolster == WID_REVOLVER) && ((p.hipnotic_items & HIP_IT_REVOLVER) != 0));
		t0 = noShotgun && (gunHolster == 31.0f);
		if (QI(t0))
		{
			t1 = (float)((int)E(p)->hipnotic_items & (int)G->IT_LASER_CANNON_) != 0.0f;
		}
		load = t0 && t1;
		// else
		// load = (noShotgun && (gunHolster == WID_FIST));
	}
	else
	{
		load = noShotgun && (gunHolster == 0.0f);
		// if(sm == RUN_SM_AXE)
	}
	if (sm == G->cVR_OffHand)
	{
		// if(noAxe || meleeHolster != WID_AXE) load = FALSE;
		if (noAxe || (meleeHolster != 2.0f))
		{
			load = G->cVR_OffHand;
		}
		// else if(sm == RUN_SM_DAGGER)
	}
	else if (sm == G->TRUE_)
	{
		// if(!noAxe || meleeHolster != WID_SWORD || VR_ADMelee_Kind(p.holsterweaponflags2) != VR_SWORDKIND_DAGGER) load = FALSE;
		t1 = meleeHolster != 13.0f;
		t0 = (!noAxe) || t1;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::VR_ADMelee_Kind(E(p)->holsterweaponflags2);
			t1 = F(OFS_RETURN) != G->IID_EMPATHY_SHIELDS_;
		}
		if (t0 || t1)
		{
			load = G->cVR_OffHand;
		}
		// else if(sm == RUN_SM_SPEAR)
	}
	else if (sm == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(!noAxe || meleeHolster != WID_SWORD || VR_ADMelee_Kind(p.holsterweaponflags2) != VR_SWORDKIND_SPEAR) load = FALSE;
		t1 = meleeHolster != 13.0f;
		t0 = (!noAxe) || t1;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::VR_ADMelee_Kind(E(p)->holsterweaponflags2);
			t1 = F(OFS_RETURN) != G->IID_HORN_OF_CONJURING_;
		}
		if (t0 || t1)
		{
			load = G->cVR_OffHand;
		}
		// else
		// if(!noAxe || meleeHolster != WID_FIST) load = FALSE;
	}
	else if ((!noAxe) || (meleeHolster != 0.0f))
	{
		load = G->cVR_OffHand;
	}
	// if(!load) { ok = FALSE; bprint(sprintf("vr_run_check: loadout not start gun/melee %g (items %g, holsters %g %g)\n", w, p.items, p.holsterweapon2, p.holsterweapo
	if (!QI(load))
	{
		ok = G->cVR_OffHand;
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(57074, "vr_run_check: loadout not start gun/melee %g (items %g, hols..."), w, E(p)->items, E(p)->holsterweapon2, E(p)->holsterweapon3));
	}
	// if((VR_Run_Damage(p, world, 10) != (g ? 20 : 10)) || (VR_Run_Damage(world, p, 10) != 10))
	F(OFS_RETURN) = qc::VR_Run_Damage(p, G->world.ofs (), 10.0f);
	t1 = F(OFS_RETURN);
	if (g_ != 0.0f)
	{
		ternary = 20.0f;
	}
	else
	{
		ternary = 10.0f;
	}
	if (t1 != ternary || qc::VR_Run_Damage(G->world.ofs (), p, 10.0f) != 10.0f)
	{
		// { ok = FALSE; bprint(sprintf("vr_run_check: a 10 hit does %g, glass cannon %g\n", VR_Run_Damage(p, world, 10), g)); }
		ok = G->cVR_OffHand;
		F(OFS_RETURN) = qc::VR_Run_Damage(p, G->world.ofs (), 10.0f);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(57075, "vr_run_check: a 10 hit does %g, glass cannon %g\n"), F(OFS_RETURN), g_));
	}
	// if((VR_Run_RefusesFire(WID_SHOTGUN) != m) || (VR_Run_RefusesPickup(WID_REVOLVER) != m) || VR_Run_RefusesFire(WID_AXE))
	if ((qc::VR_Run_RefusesFire(4.0f) != m || qc::VR_Run_RefusesPickup(31.0f) != m) || qc::VR_Run_RefusesFire(2.0f))
	{
		// { ok = FALSE; bprint(sprintf("vr_run_check: guns refused %g, melee only %g\n", VR_Run_RefusesFire(WID_SHOTGUN), m)); }
		ok = G->cVR_OffHand;
		F(OFS_RETURN) = qc::VR_Run_RefusesFire(4.0f);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(57076, "vr_run_check: guns refused %g, melee only %g\n"), F(OFS_RETURN), m));
	}
	// return ok;
	return ok;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Run_NewParms ()
{
	float *const qg = qcvm->globals;
	qc::VR_Run_NewParms ();
	QCPP_DONEG();
}
void VR_Run_Damage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_Damage (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Run_RefusesPickup ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_RefusesPickup (F(OFS_PARM0));
}
void VR_Run_RefusesFire ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_RefusesFire (F(OFS_PARM0));
}
void VR_Run_RefusesEnt ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_RefusesEnt (I(OFS_PARM0));
}
void VR_Run_ItemSpawned ()
{
	float *const qg = qcvm->globals;
	qc::VR_Run_ItemSpawned ();
	QCPP_DONEG();
}
void VR_Run_MapSpawned ()
{
	float *const qg = qcvm->globals;
	qc::VR_Run_MapSpawned (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Run_ForcesElite ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_ForcesElite (I(OFS_PARM0));
}
void VR_Run_Respawn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_Respawn ();
}
void VR_Run_MonsterSpawning ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_MonsterSpawning ();
}
void VR_Run_MonsterCopy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_MonsterCopy (F(OFS_PARM0));
}
void VR_Run_EnemiesCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_EnemiesCheck (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_Run_EnemiesChains ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_EnemiesChains ();
}
void VR_Run_HubAsks ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_HubAsks (I(OFS_PARM0));
}
void VR_Run_TestCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_TestCheck (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
} // namespace qct
