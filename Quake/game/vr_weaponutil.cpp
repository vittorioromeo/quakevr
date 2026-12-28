// vr_weaponutil.cpp -- the game code of QuakeC's vr_weaponutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_ad.h"
#include "decls/vr_arena.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_weaponutil.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_weapons.hpp" // (weapons::hands)

namespace
{
namespace g
{
constexpr int VR_WEAPONS_ = 5704;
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
constexpr int VR_WeaponUtil_Impl_GetEnemyDrops = 922;
constexpr int VR_WeaponUtil_Impl_GetAmmoBoxDrops = 923;
constexpr int VR_WeaponUtil_IsValidWeaponId = 924;
constexpr int VR_WeaponUtil_EntHasWeapon = 925;
constexpr int VR_WeaponUtil_EntIsEligibleForWeapon = 926;
constexpr int VR_WeaponUtil_EntAddWeapon = 927;
constexpr int VR_WeaponUtil_EntDelWeapon = 928;
constexpr int FindEntPlayerForDrop = 929;
constexpr int TryEnemyDrop = 930;
constexpr int TryAmmoBoxDropRule = 931;
constexpr int TryAmmoBoxDrop = 932;
constexpr int WeaponIdToItemId = 933;
constexpr int WeaponIdToModel = 934;
constexpr int WeaponIdToAmmoId = 935;
constexpr int PlayerHasAmmoForWeapon = 936;
constexpr int WeaponIdToThrowMult = 937;
constexpr int WeaponIdToThrowStabilizeDim = 938;
constexpr int WeaponIdToThrowDamage = 939;
constexpr int WeaponIdToThrowBounds = 940;
constexpr int WeaponClassNameToWeaponId = 941;
constexpr int WeaponIdToInitialAmmoCount = 942;
constexpr int WeaponNameOf = 943;
constexpr int WeaponIdToWeaponName = 944;
constexpr int WeaponSupportsSecondaryAmmoFlag = 945;
constexpr int WeaponIdToSupportsReload = 946;
constexpr int VR_Reload_ModeOf = 947;
constexpr int VR_Reload_ModeOfInst = 948;
constexpr int VR_Reload_BestMode = 949;
constexpr int WeaponIdToSupportsReloadFlicking = 950;
constexpr int WeaponIdToBaseClipSize = 951;
constexpr int VR_ClipSizeOf = 952;
constexpr int VR_ClipSizeIn = 953;
constexpr int WeaponIdToHolsterable = 954;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm assertion_failure_nl {54153}; // "Assertion failure!\n'WeaponIdToThrowStabilizeDim' at 291\..."
constexpr game::StrImm assertion_failure_nl_2 {54154}; // "Assertion failure!\n'WeaponIdToThrowDamage' at 297\nExpre..."
constexpr game::StrImm assertion_failure_nl_3 {54155}; // "Assertion failure!\n'WeaponIdToThrowBounds' at 303\nExpre..."
constexpr game::StrImm assertion_failure_nl_4 {54156}; // "Assertion failure!\n'WeaponClassNameToWeaponId' at 317\nE..."
constexpr game::StrImm assertion_failure_nl_5 {54157}; // "Assertion failure!\n'WeaponIdToInitialAmmoCount' at 323\n..."
constexpr game::StrImm assertion_failure_nl_6 {54159}; // "Assertion failure!\n'WeaponIdToWeaponName' at 346\nExpres..."
constexpr game::StrImm assertion_failure_nl_7 {54160}; // "Assertion failure!\n'WeaponIdToSupportsReload' at 358\nEx..."
constexpr game::StrImm assertion_failure_nl_8 {54161}; // "Assertion failure!\n'WeaponIdToSupportsReloadFlicking' at..."
constexpr game::StrImm assertion_failure_nl_9 {54162}; // "Assertion failure!\n'WeaponIdToBaseClipSize' at 420\nExpr..."
constexpr game::StrImm assertion_failure_nl_vr_weaponutil {54082}; // "Assertion failure!\n'VR_WeaponUtil_EntHasWeapon' at 52\nE..."
constexpr game::StrImm assertion_failure_nl_weaponidtoammoid_at {
    54151}; // "Assertion failure!\n'WeaponIdToAmmoId' at 264\nExpression..."
constexpr game::StrImm assertion_failure_nl_weaponidtoitemid_at {
    54148}; // "Assertion failure!\n'WeaponIdToItemId' at 248\nExpression..."
constexpr game::StrImm assertion_failure_nl_weaponidtomodel_at {
    54150}; // "Assertion failure!\n'WeaponIdToModel' at 254\nExpression ..."
constexpr game::StrImm assertion_failure_nl_weaponidtothrowmult {
    54152}; // "Assertion failure!\n'WeaponIdToThrowMult' at 285\nExpress..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hell_knight_s_sword {54158}; // "Hell Knight's Sword"
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_weaponutil.qc:9
float VR_WeaponUtil_Impl_GetEnemyDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_Impl_GetEnemyDrops);
	// return cvar_hget(cvarh_vr_enemy_drops);
	F (OFS_PARM0) = G->cvarh_vr_enemy_drops;
	QCPP_BUILTIN (101945, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_weaponutil.qc:14
float VR_WeaponUtil_Impl_GetAmmoBoxDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_Impl_GetAmmoBoxDrops);
	// return cvar_hget(cvarh_vr_ammobox_drops);
	F (OFS_PARM0) = G->cvarh_vr_ammobox_drops;
	QCPP_BUILTIN (101948, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_weaponutil.qc:45
float VR_WeaponUtil_IsValidWeaponId (float xWeaponId)
{
	const FnFrame frame (fnum::VR_WeaponUtil_IsValidWeaponId);
	// return (xWeaponId >= WID_FIST)
	// && (xWeaponId <= WID_LAST);
	return (xWeaponId >= 0.0f) && (xWeaponId <= 31.0f);
}

// vr_weaponutil.qc:51
float VR_WeaponUtil_EntHasWeapon (game::Ent xEnt, float xWeaponId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_EntHasWeapon);
	float t0;
	// ASSERT(VR_WeaponUtil_IsValidWeaponId(xWeaponId));
	t0 = qc::VR_WeaponUtil_IsValidWeaponId (xWeaponId);
	if (!QI (t0))
	{
		bi::bprint (qstr::assertion_failure_nl_vr_weaponutil);
	}
	// if(!VR_Pack_WeaponAvailable(xWeaponId)) { return FALSE; }
	t0 = qc::VR_Pack_WeaponAvailable (xWeaponId);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if(xWeaponId == WID_FIST)
	if (xWeaponId == 0.0f)
	{
		// return TRUE;
		return 1.0f;
	}
	// return VR_ItemUtil_EntHasItem(xEnt, WeaponIdToItemId(xWeaponId));
	return qc::VR_ItemUtil_EntHasItem (xEnt, qc::WeaponIdToItemId (xWeaponId));
}

// vr_weaponutil.qc:65
float VR_WeaponUtil_EntIsEligibleForWeapon (game::Ent xEnt, float xWeaponId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_EntIsEligibleForWeapon);
	bool t0;
	// if(xWeaponId == WID_FIST)    { return TRUE; }
	if (xWeaponId == 0.0f)
	{
		return 1.0f;
	}
	// if(xWeaponId == WID_AXE)     { return TRUE; }
	if (xWeaponId == 2.0f)
	{
		return 1.0f;
	}
	// if(xWeaponId == WID_SHOTGUN) { return TRUE; }
	if (xWeaponId == 4.0f)
	{
		return 1.0f;
	}
	// if(VR_ARK_Running()) { return VR_Pack_WeaponAvailable(xWeaponId); }
	t0 = qc::VR_ARK_Running () != 0.0f;
	if (t0)
	{
		return qc::VR_Pack_WeaponAvailable (xWeaponId);
	}
	// return VR_WeaponUtil_EntHasWeapon(xEnt, xWeaponId);
	return qc::VR_WeaponUtil_EntHasWeapon (xEnt, xWeaponId);
}

// vr_weaponutil.qc:81
void VR_WeaponUtil_EntAddWeapon (game::Ent xEnt, float xWeaponId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_EntAddWeapon);
	// VR_ItemUtil_EntAddItem(xEnt, WeaponIdToItemId(xWeaponId));
	qc::VR_ItemUtil_EntAddItem (xEnt, qc::WeaponIdToItemId (xWeaponId));
	// }
}

// vr_weaponutil.qc:86
void VR_WeaponUtil_EntDelWeapon (game::Ent xEnt, float xWeaponId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_EntDelWeapon);
	// VR_ItemUtil_EntDelItem(xEnt, WeaponIdToItemId(xWeaponId));
	qc::VR_ItemUtil_EntDelItem (xEnt, qc::WeaponIdToItemId (xWeaponId));
	// }
}

// vr_weaponutil.qc:98
game::Ent FindEntPlayerForDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindEntPlayerForDrop);
	// if(VR_WeaponUtil_Impl_GetEnemyDrops() == QVR_ENEMYDROPS_DISABLE)
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetEnemyDrops ();
	if (F (OFS_RETURN) == qk::QVR_ENEMYDROPS_DISABLE)
	{
		// return world;
		return G->world;
	}
	// The killer when a player did it (party-aware loot, sysaudit A Items 1), else the first player (the party decides:
	// VR_Loot_Eligible).
	const game::Ent killer = qc::VR_Loot_Killer ();
	if (killer != G->world)
	{
		return killer;
	}
	return bi::find (G->world, fld::classname, qstr::player);
}

// Party-aware loot (sysaudit A Items 1): the player who killed decides what drops; with none (infighting, the world,
// a box rolled at spawn) any connected player does. The killer: damage_attacker when a player, or the player owning
// what hit (a missile, a thrown thing).
game::Ent VR_Loot_Killer ()
{
	QCPP_VM ();
	const game::Ent a = G->damage_attacker;
	if (a == G->world)
	{
		return G->world;
	}
	if (QCPP_SEQ (E (a)->classname, qstr::player))
	{
		return a;
	}
	const game::Ent o = E (a)->owner;
	if (o != G->world && QCPP_SEQ (E (o)->classname, qstr::player))
	{
		return o;
	}
	return G->world;
}

// decider: a player decides alone; anything else (world) asks every connected player. hasOnly: owns the weapon
// (VR_WeaponUtil_EntHasWeapon) instead of eligible for it.
bool VR_Loot_Eligible (game::Ent decider, float wid, bool hasOnly)
{
	QCPP_VM ();
	const auto ok = [wid, hasOnly] (game::Ent p)
	{
		return (hasOnly ? qc::VR_WeaponUtil_EntHasWeapon (p, wid) : qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, wid)) !=
		       0.0f;
	};
	if (decider != G->world && QCPP_SEQ (E (decider)->classname, qstr::player))
	{
		return ok (decider);
	}
	for (game::Ent p = qc::VR_Player (); p != G->world; p = qc::VR_NextPlayer (p))
	{
		if (ok (p))
		{
			return true;
		}
	}
	return false;
}

// vr_weaponutil.qc:108
float TryEnemyDrop (game::Ent entEnemy, game::Ent entPlayer, float xWeapon, float xChance)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TryEnemyDrop);
	float eligible, roll, t0;
	// if(!VR_Pack_WeaponAvailable(xWeapon)) { return FALSE; }
	t0 = qc::VR_Pack_WeaponAvailable (xWeapon);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if(VR_WeaponUtil_Impl_GetEnemyDrops() == QVR_ENEMYDROPS_DISABLE)
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetEnemyDrops ();
	if (F (OFS_RETURN) == qk::QVR_ENEMYDROPS_DISABLE)
	{
		// return FALSE;
		return 0.0f;
	}
	// float eligible = (VR_WeaponUtil_Impl_GetEnemyDrops() == QVR_ENEMYDROPS_ALWAYS) |
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetEnemyDrops ();
	t0 = F (OFS_RETURN) == qk::QVR_ENEMYDROPS_ALWAYS;
	// (party-aware: the killer when entPlayer killed, else any connected player; VR_Loot_Eligible)
	eligible = (float)((int)t0 |
	                   (int)qc::VR_Loot_Eligible (entPlayer == qc::VR_Loot_Killer () ? entPlayer : G->world, xWeapon, false));
	// float roll = random(); // (the chance multiplier is ShouldDrop*'s, applied once)
	roll = qbi::random ();
	// if(eligible && (roll < xChance))
	if (eligible && (roll < xChance))
	{
		// CreateWeaponDrop(entEnemy, xWeapon, entEnemy.origin);
		qc::CreateWeaponDrop (entEnemy, xWeapon, E (entEnemy)->origin);
		// return TRUE;
		return 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_weaponutil.qc:137
float TryAmmoBoxDropRule (game::Ent entAmmoBox, game::Ent entPlayer, float xWeapon, float xChance, float xRule)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TryAmmoBoxDropRule);
	float t2 = F (78235); // (read before written on a path: the VM's slot)
	float eligible, roll, t0;
	glm::vec3 at;
	// if(!VR_Pack_WeaponAvailable(xWeapon)) { return FALSE; }
	t0 = qc::VR_Pack_WeaponAvailable (xWeapon);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if(VR_WeaponUtil_Impl_GetAmmoBoxDrops() == QVR_AMMOBOXDROPS_DISABLE)
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetAmmoBoxDrops ();
	if (F (OFS_RETURN) == qk::QVR_AMMOBOXDROPS_DISABLE)
	{
		// return FALSE;
		return 0.0f;
	}
	// float eligible = (VR_WeaponUtil_Impl_GetAmmoBoxDrops() == QVR_AMMOBOXDROPS_ALWAYS) |
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetAmmoBoxDrops ();
	t0 = F (OFS_RETURN) == qk::QVR_AMMOBOXDROPS_ALWAYS;
	// (party-aware: a box has no opener when it rolls, so any connected player; VR_Loot_Eligible)
	eligible = (float)((int)t0 | (int)qc::VR_Loot_Eligible (G->world, xWeapon, false));
	// if(!VR_ARK_Running())
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		// if(xRule == AMMOBOX_RULE_ANYONE) { eligible = TRUE; }
		if (xRule == 1.0f)
		{
			eligible = 1.0f;
		}
		// if(xRule == AMMOBOX_RULE_SSG_OR_SELF && VR_WeaponUtil_Impl_GetAmmoBoxDrops() != QVR_AMMOBOXDROPS_ALWAYS)
		t0 = xRule == 2.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetAmmoBoxDrops ();
			t2 = F (OFS_RETURN) != qk::QVR_AMMOBOXDROPS_ALWAYS;
		}
		if (t0 && t2)
		{
			// eligible = VR_WeaponUtil_EntHasWeapon(entPlayer, WID_SUPER_SHOTGUN) |
			// VR_WeaponUtil_EntHasWeapon(entPlayer, xWeapon);
			// (party-aware: anyone connected)
			eligible = (float)(qc::VR_Loot_Eligible (G->world, 5.0f, true) ||
			                   qc::VR_Loot_Eligible (G->world, xWeapon, true));
		}
		// float roll = random(); // (the chance multiplier is ShouldDrop*'s, applied once)
	}
	roll = qbi::random ();
	// if(eligible && (roll < xChance))
	if (eligible && (roll < xChance))
	{
		// vector at = entAmmoBox.origin + (entAmmoBox.mins + entAmmoBox.maxs) * 0.5;
		at = E (entAmmoBox)->origin + ((E (entAmmoBox)->mins + E (entAmmoBox)->maxs) * 0.5f);
		// at_z = entAmmoBox.origin_z + entAmmoBox.maxs_z + 10;
		at.z = (E (entAmmoBox)->origin.z + E (entAmmoBox)->maxs.z) + 10.0f;
		// CreateAmmoBoxWeaponDrop(entPlayer, xWeapon, at);
		qc::CreateAmmoBoxWeaponDrop (entPlayer, xWeapon, at);
		// return TRUE;
		return 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_weaponutil.qc:175
float TryAmmoBoxDrop (game::Ent entAmmoBox, game::Ent entPlayer, float xWeapon, float xChance)
{
	const FnFrame frame (fnum::TryAmmoBoxDrop);
	// return TryAmmoBoxDropRule(entAmmoBox, entPlayer, xWeapon, xChance, AMMOBOX_RULE_OWNED);
	return qc::TryAmmoBoxDropRule (entAmmoBox, entPlayer, xWeapon, xChance, 0.0f);
}

// vr_weaponutil.qc:247
float WeaponIdToItemId (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToItemId);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return -1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_weaponidtoitemid_at);
		return -1.0f;
	}
	// return VR_WEAPONS[wid].item;
	return F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 1.0f, 416));
}

// vr_weaponutil.qc:253
game::Str WeaponIdToModel (float wid, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToModel);
	float t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return ""; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_weaponidtomodel_at);
		return qstr::empty;
	}
	// xWeaponFlags = VR_Pack_WeaponFlags(wid, xWeaponFlags);
	xWeaponFlags = qc::VR_Pack_WeaponFlags (wid, xWeaponFlags);
	// if(wid == WID_SWORD && VR_ADMelee_Kind(xWeaponFlags)) { return VR_ADMelee_Model(VR_ADMelee_Kind(xWeaponFlags)); } // AD
	if (wid == 13.0f && qc::VR_ADMelee_Kind (xWeaponFlags))
	{
		return qc::VR_ADMelee_Model (qc::VR_ADMelee_Kind (xWeaponFlags));
	}
	// if(VR_IsADGun(wid)) { return VR_ADGun_Model(wid); } // AD support (vr_ad_guns_defs.qc)
	t0 = qc::VR_IsADGun (wid) != 0.0f;
	if (QI (t0))
	{
		return qc::VR_ADGun_Model (wid);
	}
	// if(VRHasBit(xWeaponFlags, QVR_WPNFLAG_USE_SECONDARY_AMMO)) { return VR_WEAPONS[wid].model2; }
	if (!((!(float)((int)xWeaponFlags & (int)1.0f)) != 0.0f))
	{
		return game::Str (I (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 5.0f, 416)));
	}
	// return VR_WEAPONS[wid].model;
	return game::Str (I (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 4.0f, 416)));
}

// syshands (2026-12-04): how many hands the weapon drawn with `model` takes, weapons.txt's `hands` key (0 any, 1 one
// hand only, 2 two required, 3 pairable: vr_weapons.inc), by the engine's one rule (weapons::hands). No such weapon: any.
float VR_WeaponHands (game::Str model)
{
	return static_cast<float> (qvr::weapons::hands (qvr::weapons::slotForName (model.c_str ())).hands);
}

// Whether the weapon drawn with `model` is swung (weapons.txt's `melee` key).
float VR_WeaponMelee (game::Str model)
{
	return qvr::weapons::hands (qvr::weapons::slotForName (model.c_str ())).melee ? 1.0f : 0.0f;
}

// vr_weaponutil.qc:263
float WeaponIdToAmmoId (float wid, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToAmmoId);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return AID_NONE; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_weaponidtoammoid_at);
		return 0.0f;
	}
	// xWeaponFlags = VR_Pack_WeaponFlags(wid, xWeaponFlags);
	xWeaponFlags = qc::VR_Pack_WeaponFlags (wid, xWeaponFlags);
	// if(VRHasBit(xWeaponFlags, QVR_WPNFLAG_USE_SECONDARY_AMMO)) { return VR_WEAPONS[wid].ammo2; }
	if (!((!(float)((int)xWeaponFlags & (int)1.0f)) != 0.0f))
	{
		return F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 3.0f, 416));
	}
	// return VR_WEAPONS[wid].ammo;
	return F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 2.0f, 416));
}

// vr_weaponutil.qc:271
float PlayerHasAmmoForWeapon (game::Ent xPlayer, float wid, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerHasAmmoForWeapon);
	float ammoId, t0;
	// ammoId = WeaponIdToAmmoId(wid, xWeaponFlags);
	ammoId = qc::WeaponIdToAmmoId (wid, xWeaponFlags);
	// if(ammoId == AID_NONE)
	if (ammoId == qk::AID_NONE)
	{
		// return TRUE;
		return 1.0f;
	}
	// return VR_AmmoUtil_GetAmmoCountByAmmoId(xPlayer, ammoId) > 0;
	t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (xPlayer, ammoId) > 0.0f;
	return t0;
}

// vr_weaponutil.qc:284
float WeaponIdToThrowMult (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToThrowMult);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return 1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_weaponidtothrowmult);
		return 1.0f;
	}
	// return VR_WEAPONS[wid].throwMult;
	return F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 7.0f, 416));
}

// vr_weaponutil.qc:290
float WeaponIdToThrowStabilizeDim (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToThrowStabilizeDim);
	float ternary, t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return 0; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl);
		return 0.0f;
	}
	// return (VR_WEAPONS[wid].flags & VR_WROW_STABILIZE) ? 2 : 0;
	t0 = (float)((int)F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 12.0f, 416)) & (int)8.0f);
	if (t0 != 0.0f)
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_weaponutil.qc:296
float WeaponIdToThrowDamage (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToThrowDamage);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return 0; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_2);
		return 0.0f;
	}
	// return VR_WEAPONS[wid].throwDamage;
	return F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 8.0f, 416));
}

// vr_weaponutil.qc:302
float WeaponIdToThrowBounds (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToThrowBounds);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return 0; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_3);
		return 0.0f;
	}
	// return VR_WEAPONS[wid].throwBounds;
	return F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 9.0f, 416));
}

// vr_weaponutil.qc:308
float WeaponClassNameToWeaponId (game::Str wpnClassname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponClassNameToWeaponId);
	float wid, t0;
	// if(wpnClassname != "")
	if (QI (QCPP_SNE (wpnClassname, qstr::empty)))
	{
		// for(float wid = WID_FIST; wid <= WID_LAST; wid++)
		wid = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(wid <= 31.0f))
				break;
			// if(VR_WEAPONS[wid].classname == wpnClassname) { return wid; }
			t0 = QCPP_SEQ (I (g::VR_WEAPONS_ + game::arrayIndex (wid * 13.0f, 416)), wpnClassname);
			if (QI (t0))
			{
				return wid;
			}
			// }
			wid = wid + 1.0f;
		}
	}
	// ASSERT(FALSE);
	bi::bprint (qstr::assertion_failure_nl_4);
	// return WID_FIST;
	return 0.0f;
}

// vr_weaponutil.qc:322
float WeaponIdToInitialAmmoCount (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToInitialAmmoCount);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return -1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_5);
		return -1.0f;
	}
	// return VR_WEAPONS[wid].initialAmmo;
	return F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 10.0f, 416));
}

// vr_weaponutil.qc:332
game::Str WeaponNameOf (float wid, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponNameOf);
	// if(wid == WID_SWORD && VR_ADMelee_Kind(xWeaponFlags))
	if (wid == 13.0f && qc::VR_ADMelee_Kind (xWeaponFlags))
	{
		// return VR_ADMelee_Name(VR_ADMelee_Kind(xWeaponFlags));
		return qc::VR_ADMelee_Name (qc::VR_ADMelee_Kind (xWeaponFlags));
	}
	// if(wid == WID_SWORD && (xWeaponFlags & QVR_WPNFLAG_USE_SECONDARY_AMMO))
	if ((wid == 13.0f) && (float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO))
	{
		// return "Hell Knight's Sword";
		return qstr::hell_knight_s_sword;
	}
	// The drill (drillgun): the chainsaw's id with QVR_WPNFLAG_USE_SECONDARY_AMMO (Quake/vr/vr_drill.hpp).
	if (wid == 14.0f && ((int)xWeaponFlags & 1) != 0)
	{
		return game::Str::engine ("Drill");
	}
	// return WeaponIdToWeaponName(wid);
	return qc::WeaponIdToWeaponName (wid);
}

// vr_weaponutil.qc:345
game::Str WeaponIdToWeaponName (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToWeaponName);
	float t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return ""; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_6);
		return qstr::empty;
	}
	// if(VR_IsADGun(wid)) { return VR_ADGun_Name(wid); } // AD support (vr_ad_guns_defs.qc)
	t0 = qc::VR_IsADGun (wid) != 0.0f;
	if (QI (t0))
	{
		return qc::VR_ADGun_Name (wid);
	}
	// return VR_WEAPONS[wid].name;
	return game::Str (I (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 6.0f, 416)));
}

// vr_weaponutil.qc:352
float WeaponSupportsSecondaryAmmoFlag (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponSupportsSecondaryAmmoFlag);
	float t0, t1;
	// //
	t1 = wid <= 31.0f;
	t0 = (wid >= 0.0f) && t1;
	// return VR_WROW_OK(wid) && (VR_WEAPONS[wid].flags & VR_WROW_SECONDARY);
	if (QI (t0))
	{
		t1 = (float)((int)F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 12.0f, 416)) & (int)1.0f);
	}
	return t0 && t1;
}

// vr_weaponutil.qc:357
float WeaponIdToSupportsReload (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToSupportsReload);
	float ternary, t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return -1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_7);
		return -1.0f;
	}
	// return (VR_WEAPONS[wid].flags & VR_WROW_RELOAD) ? TRUE : FALSE;
	t0 = (float)((int)F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 12.0f, 416)) & (int)2.0f);
	if (t0 != 0.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_weaponutil.qc:365
float VR_Reload_ModeOf (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ModeOf);
	float own, ternary;
	// float own = -1;
	own = -1.0f;
	// if(wid == WID_SHOTGUN)               { own = cvar_hget(cvarh_vr_reload_mode_shot); }
	switch (qcpp_case (wid))
	{
		case 4:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_shot);
			// else if(wid == WID_SUPER_SHOTGUN)    { own = cvar_hget(cvarh_vr_reload_mode_sshot); }
			break;
		case 5:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_sshot);
			// else if(wid == WID_NAILGUN)          { own = cvar_hget(cvarh_vr_reload_mode_nail); }
			break;
		case 6:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_nail);
			// else if(wid == WID_SUPER_NAILGUN)    { own = cvar_hget(cvarh_vr_reload_mode_snail); }
			break;
		case 7:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_snail);
			// else if(wid == WID_GRENADE_LAUNCHER) { own = cvar_hget(cvarh_vr_reload_mode_gl); }
			break;
		case 8:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_gl);
			// else if(wid == WID_PROXIMITY_GUN)    { own = cvar_hget(cvarh_vr_reload_mode_prox); }
			break;
		case 9:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_prox);
			// else if(wid == WID_ROCKET_LAUNCHER)  { own = cvar_hget(cvarh_vr_reload_mode_rl); }
			break;
		case 10:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_rl);
			// else if(wid == WID_LIGHTNING)        { own = cvar_hget(cvarh_vr_reload_mode_light); }
			break;
		case 11:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_light);
			// else if(wid == WID_NAILPISTOL)       { own = cvar_hget(cvarh_vr_reload_mode_npistol); }
			break;
		case 29:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_npistol);
			// else if(wid == WID_REVOLVER)         { own = cvar_hget(cvarh_vr_reload_mode_revolver); }
			break;
		case 31:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_revolver);
			break;
	}
	// return own >= 0 ? own : cvar_hget(cvarh_vr_reload_mode);
	if (own >= 0.0f)
	{
		ternary = own;
		return ternary;
	}
	ternary = qbi::cvar_hget (G->cvarh_vr_reload_mode);
	return ternary;
}

// vr_weaponutil.qc:384
float VR_Reload_ModeOfInst (game::Ent self, float wid, game::Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ModeOfInst);
	// The pole lance shares the lightning weapon ID but feeds straight from the
	// pouch. It has no magazine to eject, pull or knock out in either hand.
	if (wid == 11.f && inst != G->world && qc::DW_LanceFedFromPouch (inst))
		return 0.f; // QVR_RELOADMODE_NONE
	float own, ternary;
	// float own = -1;
	own = -1.0f;
	// if(wid == WID_SUPER_SHOTGUN && AD_Widowmaker(inst))    { own = cvar_hget(cvarh_vr_reload_mode_widow); }
	if (wid == 5.0f && qc::AD_Widowmaker (self, inst))
	{
		own = qbi::cvar_hget (G->cvarh_vr_reload_mode_widow);
		// else if(wid == WID_LIGHTNING && AD_PlasmaGunInst(inst)) { own = cvar_hget(cvarh_vr_reload_mode_adplasma); }
	}
	else
	{
		if (wid == 11.0f && qc::AD_PlasmaGunInst (self, inst))
		{
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_adplasma);
			// else                                                    { return VR_Reload_ModeOf(wid); }
		}
		else
		{
			return qc::VR_Reload_ModeOf (wid);
			// return own >= 0 ? own : cvar_hget(cvarh_vr_reload_mode);
		}
	}
	if (own >= 0.0f)
	{
		ternary = own;
		return ternary;
	}
	ternary = qbi::cvar_hget (G->cvarh_vr_reload_mode);
	return ternary;
}

// vr_weaponutil.qc:395
float VR_Reload_BestMode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_BestMode);
	float best;
	// float best = cvar_hget(cvarh_vr_reload_mode);
	best = qbi::cvar_hget (G->cvarh_vr_reload_mode);
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_shot));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_shot));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_sshot));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_sshot));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_nail));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_nail));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_snail));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_snail));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_gl));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_gl));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_prox));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_prox));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_rl));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_rl));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_light));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_light));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_npistol));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_npistol));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_revolver));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_revolver));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_widow));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_widow));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_adplasma));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_adplasma));
	// return best;
	return best;
}

// vr_weaponutil.qc:413
float WeaponIdToSupportsReloadFlicking (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToSupportsReloadFlicking);
	float ternary, t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return -1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_8);
		return -1.0f;
	}
	// return (VR_WEAPONS[wid].flags & VR_WROW_FLICK) ? TRUE : FALSE;
	t0 = (float)((int)F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 12.0f, 416)) & (int)4.0f);
	if (t0 != 0.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_weaponutil.qc:419
float WeaponIdToBaseClipSize (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToBaseClipSize);
	float t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return -1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_9);
		return -1.0f;
	}
	// if(wid == WID_GRUNTGUN)   { return VR_GruntGun_ClipSize(); } // a multiple of 3 (vr_enemyguns.qc)
	if (wid == 15.0f)
	{
		return qc::VR_GruntGun_ClipSize ();
	}
	// if(wid == WID_ENFRIFLE)   { return cvar_hget(cvarh_vr_enfrifle_ammo); }
	if (wid == 16.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_enfrifle_ammo);
	}
	// if(wid == WID_NAILPISTOL) { return VR_NailPistol_MagSize(); }
	if (wid == 29.0f)
	{
		return qc::VR_NailPistol_MagSize ();
	}
	// if(wid == WID_FLAREGUN)   { return VR_FlareGun_Barrels(); }
	if (wid == 30.0f)
	{
		return qc::VR_FlareGun_Barrels ();
	}
	// if(wid == WID_REVOLVER)   { return VR_Revolver_Chambers(); }
	if (wid == 31.0f)
	{
		return qc::VR_Revolver_Chambers ();
	}
	// if(VR_IsADGun(wid))       { return VR_ADGun_ClipSize(wid); } // AD support (vr_ad_guns_defs.qc)
	t0 = qc::VR_IsADGun (wid) != 0.0f;
	if (QI (t0))
	{
		return qc::VR_ADGun_ClipSize (wid);
	}
	// return VR_WEAPONS[wid].clip;
	return F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 11.0f, 416));
}

// vr_weaponutil.qc:435
float VR_ClipSizeOf (game::Ent self, float wid, game::Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClipSizeOf);
	// if(wid == WID_SUPER_SHOTGUN && AD_Widowmaker(inst))
	if (wid == 5.0f && qc::AD_Widowmaker (self, inst))
	{
		// return max(2, rint(cvar_hget(cvarh_vr_ad_widowmaker_tube)));
		return qbi::max_ (2.0f, qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_tube)));
	}
	// if(wid == WID_LIGHTNING && AD_PlasmaGunInst(inst))
	if (wid == 11.0f && qc::AD_PlasmaGunInst (self, inst))
	{
		// return max(1, rint(cvar_hget(cvarh_vr_ad_plasmagun_cell)));
		return qbi::max_ (1.0f, qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_plasmagun_cell)));
	}
	// return WeaponIdToBaseClipSize(wid);
	return qc::WeaponIdToBaseClipSize (wid);
}

// vr_weaponutil.qc:449
float VR_ClipSizeIn (game::Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClipSizeIn);
	float t4;
	// return VR_ClipSizeOf(VRGetEntWeapon(p, xHand), VRGetEntWeaponInst(p, xHand));
	t4 = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	return qc::VR_ClipSizeOf (game::self (), t4, game::Ent (QI (qc::VRGetEntWeaponInst (p, xHand).bits ())));
}

// vr_weaponutil.qc:457
float WeaponIdToHolsterable (float wid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToHolsterable);
	// if(wid == WID_SWORD)
	if (wid == 13.0f)
	{
		// return VR_ADMelee_Holsterable(VR_ADMelee_Kind(xFlags));
		return qc::VR_ADMelee_Holsterable (qc::VR_ADMelee_Kind (xFlags));
	}
	// return TRUE;
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_WeaponUtil_Impl_GetEnemyDrops ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetEnemyDrops ();
}
void VR_WeaponUtil_Impl_GetAmmoBoxDrops ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetAmmoBoxDrops ();
}
void VR_WeaponUtil_IsValidWeaponId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponUtil_IsValidWeaponId (F (OFS_PARM0));
}
void VR_WeaponUtil_EntHasWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_WeaponUtil_EntIsEligibleForWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponUtil_EntIsEligibleForWeapon (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_WeaponUtil_EntAddWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VR_WeaponUtil_EntAddWeapon (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_WeaponUtil_EntDelWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VR_WeaponUtil_EntDelWeapon (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void FindEntPlayerForDrop ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::FindEntPlayerForDrop ().ofs ();
}
void TryEnemyDrop ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::TryEnemyDrop (game::Ent (I (OFS_PARM0)), game::Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
}
void TryAmmoBoxDropRule ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::TryAmmoBoxDropRule (game::Ent (I (OFS_PARM0)),
	                                         game::Ent (I (OFS_PARM1)),
	                                         F (OFS_PARM2),
	                                         F (OFS_PARM3),
	                                         F (OFS_PARM4));
}
void TryAmmoBoxDrop ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::TryAmmoBoxDrop (game::Ent (I (OFS_PARM0)), game::Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
}
void WeaponIdToItemId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToItemId (F (OFS_PARM0));
}
void WeaponIdToModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::WeaponIdToModel (F (OFS_PARM0), F (OFS_PARM1)).id ();
}
void WeaponIdToAmmoId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToAmmoId (F (OFS_PARM0), F (OFS_PARM1));
}
void PlayerHasAmmoForWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::PlayerHasAmmoForWeapon (game::Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void WeaponIdToThrowMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToThrowMult (F (OFS_PARM0));
}
void WeaponIdToThrowStabilizeDim ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToThrowStabilizeDim (F (OFS_PARM0));
}
void WeaponIdToThrowDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (F (OFS_PARM0));
}
void WeaponIdToThrowBounds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToThrowBounds (F (OFS_PARM0));
}
void WeaponClassNameToWeaponId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponClassNameToWeaponId (game::Str (I (OFS_PARM0)));
}
void WeaponIdToInitialAmmoCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToInitialAmmoCount (F (OFS_PARM0));
}
void WeaponNameOf ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::WeaponNameOf (F (OFS_PARM0), F (OFS_PARM1)).id ();
}
void WeaponIdToWeaponName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::WeaponIdToWeaponName (F (OFS_PARM0)).id ();
}
void WeaponSupportsSecondaryAmmoFlag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponSupportsSecondaryAmmoFlag (F (OFS_PARM0));
}
void WeaponIdToSupportsReload ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToSupportsReload (F (OFS_PARM0));
}
void VR_Reload_ModeOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_ModeOf (F (OFS_PARM0));
}
void VR_Reload_ModeOfInst ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_ModeOfInst (game::self (), F (OFS_PARM0), game::Ent (I (OFS_PARM1)));
}
void VR_Reload_BestMode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_BestMode ();
}
void WeaponIdToSupportsReloadFlicking ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToSupportsReloadFlicking (F (OFS_PARM0));
}
void WeaponIdToBaseClipSize ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (F (OFS_PARM0));
}
void VR_ClipSizeOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ClipSizeOf (game::self (), F (OFS_PARM0), game::Ent (I (OFS_PARM1)));
}
void VR_ClipSizeIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ClipSizeIn (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void WeaponIdToHolsterable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToHolsterable (F (OFS_PARM0), F (OFS_PARM1));
}
} // namespace qct
