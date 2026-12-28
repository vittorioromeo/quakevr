// vr_run_pickups.cpp -- the game code of QuakeC's vr_run_pickups.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "gview/vr_run_pickups.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace g
{
constexpr int VR_WEAPONS_ = 5704;
constexpr int VR_RPK_ITEMS_ = 13457;
} // namespace g
namespace fld
{
constexpr int vr_rpk_mask = 2118;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RPK_Add = 2967;
constexpr int VR_RPK_WeaponTier = 2968;
constexpr int VR_RPK_Build = 2969;
constexpr int VR_RPK_Load = 2970;
constexpr int VR_RPK_Spawn = 2971;
constexpr int VR_RPK_RowOf = 2972;
constexpr int VR_RPK_Unclassified = 2973;
constexpr int VR_RPK_AmmoBit = 2974;
constexpr int VR_RPK_HeldMask = 2975;
constexpr int VR_RPK_Protected = 2976;
constexpr int VR_RunPickups_ItemSpawned = 2977;
constexpr int VR_RPK_Roll = 2978;
constexpr int VR_RPK_Allowed = 2979;
constexpr int VR_RPK_Candidates = 2980;
constexpr int VR_RPK_Corner = 2981;
constexpr int VR_RPK_Make = 2982;
constexpr int VR_RPK_NearMask = 2983;
constexpr int VR_RPK_One = 2984;
constexpr int VR_RunPickups_MapSpawned = 2985;
constexpr int PlaceItem = 803;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm anything_goes {57197}; // "anything goes"
constexpr game::StrImm assertion_failure_nl_vr_rpk_add {57163}; // "Assertion failure!\n'VR_RPK_Add' at 108\nExpression is fa..."
constexpr game::StrImm balanced {57198}; // "balanced"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm item_armorinv {57180}; // "item_armorinv"
constexpr game::StrImm item_armorinv_2 {51090}; // "item_armorInv"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm pickup_tier {57171}; // "pickup_tier"
constexpr game::StrImm randomized_pickups_s_g_of_g {57196}; // "Randomized pickups (%s): %g of %g items swapped, %g kept ..."
constexpr game::StrImm randomized_pickups_s_is_not_classified {
    57182}; // "Randomized pickups: %s is not classified: pickup_tier in ..."
constexpr game::StrImm randomized_pickups_s_weapon_g_is {57181}; // "Randomized pickups: %s (weapon %g) is not classified: pic..."
constexpr game::StrImm vr {57195}; // "vr"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_run_pickups.qc:107
void VR_RPK_Add (Str c, float sf, float cat, float tier, float wid, float aid, float ad)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Add);
	// if(vr_rpk_nrows >= RPK_ROWS_MAX) { ASSERT(FALSE); return; }
	if (G->vr_rpk_nrows >= 48.0f)
	{
		bi::bprint (qstr::assertion_failure_nl_vr_rpk_add);
		return;
	}
	// vr_rpk_rcls[vr_rpk_nrows] = c;
	game::ref (G->vr_rpk_rcls, G->vr_rpk_nrows) = c.id ();
	// vr_rpk_rsf[vr_rpk_nrows] = sf;
	game::ref (G->vr_rpk_rsf, G->vr_rpk_nrows) = sf;
	// vr_rpk_rcat[vr_rpk_nrows] = cat;
	game::ref (G->vr_rpk_rcat, G->vr_rpk_nrows) = cat;
	// vr_rpk_rtier[vr_rpk_nrows] = tier;
	game::ref (G->vr_rpk_rtier, G->vr_rpk_nrows) = tier;
	// vr_rpk_rwid[vr_rpk_nrows] = wid;
	game::ref (G->vr_rpk_rwid, G->vr_rpk_nrows) = wid;
	// vr_rpk_raid[vr_rpk_nrows] = aid;
	game::ref (G->vr_rpk_raid, G->vr_rpk_nrows) = aid;
	// vr_rpk_rad[vr_rpk_nrows] = ad;
	game::ref (G->vr_rpk_rad, G->vr_rpk_nrows) = ad;
	// vr_rpk_nrows++;
	G->vr_rpk_nrows = G->vr_rpk_nrows + 1.0f;
	// };
}

// vr_run_pickups.qc:120
float VR_RPK_WeaponTier (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_WeaponTier);
	// float(float wid) VR_RPK_WeaponTier = { return weaponvalue(VR_WEAPONS[wid].model, "pickup_tier"); };
	return bi::weaponvalue (Str (QI (F (g::VR_WEAPONS_ + game::arrayIndex ((wid * 13.0f) + 4.0f, 416)))), qstr::pickup_tier);
}

// vr_run_pickups.qc:123
void VR_RPK_Build ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Build);
	float t96, t98;
	int t90, t91, t92, t93, t94, t95, t97, t99, t100, t101, t102, t103;
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float i, t, wid, uw, t0, t2, t3;
	// vr_rpk_nrows = 0;
	G->vr_rpk_nrows = 0.0f;
	// for(i = 0; i < RPK_BEFORE_WEAPONS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 20.0f))
			break;
		// VR_RPK_Add(VR_RPK_ITEMS[i].cls, VR_RPK_ITEMS[i].sf, VR_RPK_ITEMS[i].cat, VR_RPK_ITEMS[i].tier, 0,
		t90 = I (g::VR_RPK_ITEMS_ + game::arrayIndex (i * 5.0f, 140));
		F (OFS_PARM0) = (i * 5.0f) + 1.0f;
		t0 = QF (t90);
		t91 = I (g::VR_RPK_ITEMS_ + game::arrayIndex (F (OFS_PARM0), 140));
		F (OFS_PARM0) = (i * 5.0f) + 2.0f;
		t1 = QF (t91);
		t92 = I (g::VR_RPK_ITEMS_ + game::arrayIndex (F (OFS_PARM0), 140));
		F (OFS_PARM0) = (i * 5.0f) + 3.0f;
		t2 = QF (t92);
		t93 = I (g::VR_RPK_ITEMS_ + game::arrayIndex (F (OFS_PARM0), 140));
		// VR_RPK_ITEMS[i].aid, FALSE);
		F (OFS_PARM0) = (i * 5.0f) + 4.0f;
		t3 = QF (t93);
		t94 = I (g::VR_RPK_ITEMS_ + game::arrayIndex (F (OFS_PARM0), 140));
		qc::VR_RPK_Add (Str (QI (t0)), t1, t2, t3, 0.0f, QF (t94), 0.0f);
		// }
		i = i + 1.0f;
	}
	// for(float t = 0; t <= 3; t++)
	t = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(t <= 3.0f))
			break;
		// for(float wid = WID_FIST; wid <= WID_LAST; wid++)
		wid = WID_FIST;
		for (;;)
		{
			frame.loop ();
			if (!(wid <= WID_LAST))
				break;
			// if(VR_WEAPONS[wid].classname != "" && VR_RPK_WeaponTier(wid) == t)
			t0 = QCPP_SNE (I (g::VR_WEAPONS_ + game::arrayIndex (wid * 13.0f, 416)), qstr::empty);
			if (QI (t0))
			{
				t1 = qc::VR_RPK_WeaponTier (wid) == t;
			}
			if (t0 && t1)
			{
				// VR_RPK_Add(VR_WEAPONS[wid].classname, 0, RPK_WEAPON, t, wid, WeaponIdToAmmoId(wid, 0), FALSE);
				t95 = I (g::VR_WEAPONS_ + game::arrayIndex (wid * 13.0f, 416));
				t0 = QF (t95);
				t96 = qc::WeaponIdToAmmoId (wid, 0.0f);
				qc::VR_RPK_Add (Str (QI (t0)), 0.0f, qk::RPK_WEAPON, t, wid, t96, 0.0f);
			}
			// }
			wid = wid + 1.0f;
		}
		// for(i = 0; i < RPK_AD_UPGRADES; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 3.0f))
				break;
			// if(weaponvalue(AD_UpgradeVRModel(i), "pickup_tier") == t)
			if (bi::weaponvalue (Str (QI (qc::AD_UpgradeVRModel (i).bits ())), qstr::pickup_tier) == t)
			{
				// float uw = AD_UpgradeWid(i);
				uw = qc::AD_UpgradeWid (i);
				// VR_RPK_Add(AD_UpgradeMapClass(i), 0, RPK_WEAPON, t, uw, WeaponIdToAmmoId(uw, 0), TRUE);
				t97 = qc::AD_UpgradeMapClass (i).id ();
				t0 = QF (t97);
				t98 = qc::WeaponIdToAmmoId (uw, 0.0f);
				qc::VR_RPK_Add (Str (QI (t0)), 0.0f, qk::RPK_WEAPON, t, uw, t98, 1.0f);
			}
			// }
			i = i + 1.0f;
		}
		// }
		t = t + 1.0f;
	}
	// for(i = RPK_BEFORE_WEAPONS; i < VR_RPK_ITEMS_N; i++)
	i = 20.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 28.0f))
			break;
		// VR_RPK_Add(VR_RPK_ITEMS[i].cls, VR_RPK_ITEMS[i].sf, VR_RPK_ITEMS[i].cat, VR_RPK_ITEMS[i].tier, 0,
		t99 = I (g::VR_RPK_ITEMS_ + game::arrayIndex (i * 5.0f, 140));
		F (OFS_PARM0) = (i * 5.0f) + 1.0f;
		t0 = QF (t99);
		t100 = I (g::VR_RPK_ITEMS_ + game::arrayIndex (F (OFS_PARM0), 140));
		F (OFS_PARM0) = (i * 5.0f) + 2.0f;
		t1 = QF (t100);
		t101 = I (g::VR_RPK_ITEMS_ + game::arrayIndex (F (OFS_PARM0), 140));
		F (OFS_PARM0) = (i * 5.0f) + 3.0f;
		t2 = QF (t101);
		t102 = I (g::VR_RPK_ITEMS_ + game::arrayIndex (F (OFS_PARM0), 140));
		// VR_RPK_ITEMS[i].aid, FALSE);
		F (OFS_PARM0) = (i * 5.0f) + 4.0f;
		t3 = QF (t102);
		t103 = I (g::VR_RPK_ITEMS_ + game::arrayIndex (F (OFS_PARM0), 140));
		qc::VR_RPK_Add (Str (QI (t0)), t1, t2, t3, 0.0f, QF (t103), 0.0f);
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_run_pickups.qc:157
void VR_RPK_Load (float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Load);
	// if(!vr_rpk_nrows) VR_RPK_Build();
	if (!QI (G->vr_rpk_nrows))
	{
		qc::VR_RPK_Build ();
	}
	// vr_rpk_cls = vr_rpk_rcls[r];
	G->vr_rpk_cls = game::Str (game::at (G->vr_rpk_rcls, r));
	// vr_rpk_sf = vr_rpk_rsf[r];
	G->vr_rpk_sf = game::at (G->vr_rpk_rsf, r);
	// vr_rpk_cat = vr_rpk_rcat[r];
	G->vr_rpk_cat = game::at (G->vr_rpk_rcat, r);
	// vr_rpk_tier = vr_rpk_rtier[r];
	G->vr_rpk_tier = game::at (G->vr_rpk_rtier, r);
	// vr_rpk_wid = vr_rpk_rwid[r];
	G->vr_rpk_wid = game::at (G->vr_rpk_rwid, r);
	// vr_rpk_aid = vr_rpk_raid[r];
	G->vr_rpk_aid = game::at (G->vr_rpk_raid, r);
	// vr_rpk_ad = vr_rpk_rad[r];
	G->vr_rpk_ad = game::at (G->vr_rpk_rad, r);
	// };
}

// vr_run_pickups.qc:170
void VR_RPK_Spawn (float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Spawn);
	// VR_RPK_Load(r);
	qc::VR_RPK_Load (r);
	// callspawn(vr_rpk_cls);
	bi::callspawn (G->vr_rpk_cls);
	// };
}

// vr_run_pickups.qc:177
float VR_RPK_RowOf (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_RowOf);
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	float vari, r, t0;
	int c;
	// if(!vr_rpk_nrows) VR_RPK_Build();
	if (!QI (G->vr_rpk_nrows))
	{
		qc::VR_RPK_Build ();
	}
	// string c = e.classname;
	c = E (e)->classname.id ();
	// if(c == "item_armorinv") c = "item_armorInv"; // (both spellings spawn it)
	if (QCPP_SEQ (c, qstr::item_armorinv))
	{
		c = qstr::item_armorinv_2.id ();
	}
	// float vari = 0;
	vari = 0.0f;
	// if(c == "item_health") vari = (e.spawnflags & H_ROTTEN) ? H_ROTTEN : ((e.spawnflags & H_MEGA) ? H_MEGA : 0);
	if (QCPP_SEQ (c, qstr::item_health))
	{
		vari = (float)((int)E (e)->spawnflags & (int)qk::H_ROTTEN) != 0.0f
		           ? qk::H_ROTTEN
		           : ((float)((int)E (e)->spawnflags & (int)qk::H_MEGA) != 0.0f ? qk::H_MEGA : 0.0f);
		// else vari = e.spawnflags & WEAPON_BIG2;
	}
	else
	{
		vari = (float)((int)E (e)->spawnflags & (int)qk::WEAPON_BIG2);
		// for(float r = 0; r < vr_rpk_nrows; r++)
	}
	r = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(r < G->vr_rpk_nrows))
			break;
		// VR_RPK_Load(r);
		qc::VR_RPK_Load (r);
		// if(vr_rpk_cls == c && (vr_rpk_cat == RPK_WEAPON || vr_rpk_cat == RPK_ARMOUR || vr_rpk_cat == RPK_POWER ||
		t0 = QCPP_SEQ (G->vr_rpk_cls, c);
		if (QI (t0))
		{
			// vr_rpk_sf == vari))
			t1 = (G->vr_rpk_cat == qk::RPK_WEAPON) || (G->vr_rpk_cat == qk::RPK_ARMOUR) ||
			     (G->vr_rpk_cat == qk::RPK_POWER) || (G->vr_rpk_sf == vari);
		}
		if (t0 && t1)
		{
			// return r;
			return r;
		}
		// }
		r = r + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_run_pickups.qc:199
float VR_RPK_Unclassified ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Unclassified);
	int t90, t91, t92, t93;
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	float n, wid, i, t0;
	// float n = 0;
	n = 0.0f;
	// for(float wid = WID_FIST; wid <= WID_LAST; wid++)
	wid = WID_FIST;
	for (;;)
	{
		frame.loop ();
		if (!(wid <= WID_LAST))
			break;
		// if(VR_WEAPONS[wid].classname == "" || VR_RPK_WeaponTier(wid) != -2) continue;
		t0 = QCPP_SEQ (I (g::VR_WEAPONS_ + game::arrayIndex (wid * 13.0f, 416)), qstr::empty);
		if (!QI (t0))
		{
			t1 = qc::VR_RPK_WeaponTier (wid) != -2.0f;
		}
		if (t0 || t1)
		{
			// n++;
		}
		else
		{
			n = n + 1.0f;
			// "slot (%s)\n", VR_WEAPONS[wid].classname, wid, VR_WEAPONS[wid].model));
			t90 = I (g::VR_WEAPONS_ + game::arrayIndex (wid * 13.0f, 416));
			F (OFS_PARM0) = (wid * 13.0f) + 4.0f;
			t0 = QF (t90);
			t91 = I (g::VR_WEAPONS_ + game::arrayIndex (F (OFS_PARM0), 416));
			bi::dprint (bi::sprintf (qstr::randomized_pickups_s_weapon_g_is, t0, wid, QF (t91)));
			// }
		}
		wid = wid + 1.0f;
	}
	// for(float i = 0; i < RPK_AD_UPGRADES; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		// if(weaponvalue(AD_UpgradeVRModel(i), "pickup_tier") != -2) continue;
		if (bi::weaponvalue (Str (QI (qc::AD_UpgradeVRModel (i).bits ())), qstr::pickup_tier) != -2.0f)
		{
			// n++;
		}
		else
		{
			n = n + 1.0f;
			// AD_UpgradeMapClass(i), AD_UpgradeVRModel(i)));
			t92 = qc::AD_UpgradeMapClass (i).id ();
			t0 = QF (t92);
			t93 = qc::AD_UpgradeVRModel (i).id ();
			bi::dprint (bi::sprintf (qstr::randomized_pickups_s_is_not_classified, t0, QF (t93)));
			// }
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_run_pickups.qc:219
float VR_RPK_AmmoBit (float aid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_AmmoBit);
	// return (aid >= AID_SHELLS && aid <= AID_CELLS) ? VRUTIL_POWER_OF_TWO((aid - 1)) : 0;
	if ((aid >= qk::AID_SHELLS) && (aid <= qk::AID_CELLS))
	{
		return qbi::floor (bi::pow (2.0f, aid - 1.0f));
	}
	return 0.0f;
}

// vr_run_pickups.qc:225
float VR_RPK_HeldMask (float items)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_HeldMask);
	float m;
	// float m = VR_RPK_AmmoBit(AID_SHELLS);
	m = qc::VR_RPK_AmmoBit (qk::AID_SHELLS);
	// if(items & (IT_NAILGUN | IT_SUPER_NAILGUN)) m = m | VR_RPK_AmmoBit(AID_NAILS);
	if ((float)((int)items & (int)12.0f) != 0.0f)
	{
		m = (float)((int)m | (int)qc::VR_RPK_AmmoBit (qk::AID_NAILS));
	}
	// if(items & (IT_GRENADE_LAUNCHER | IT_ROCKET_LAUNCHER)) m = m | VR_RPK_AmmoBit(AID_ROCKETS);
	if ((float)((int)items & (int)48.0f) != 0.0f)
	{
		m = (float)((int)m | (int)qc::VR_RPK_AmmoBit (qk::AID_ROCKETS));
	}
	// if(items & (IT_LIGHTNING | IT_LASER_CANNON)) m = m | VR_RPK_AmmoBit(AID_CELLS);
	if ((float)((int)items & (int)8388672.0f) != 0.0f)
	{
		m = (float)((int)m | (int)qc::VR_RPK_AmmoBit (qk::AID_CELLS));
	}
	// return m;
	return m;
}

// vr_run_pickups.qc:235
float VR_RPK_Protected (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Protected);
	int t1;
	int t0;
	// if(e.targetname != "" || e.target != "" || e.killtarget != "") return TRUE;
	if (QCPP_SNE (E (e)->targetname, qstr::empty) || QCPP_SNE (E (e)->target, qstr::empty) ||
	    QCPP_SNE (E (e)->killtarget, qstr::empty))
	{
		return 1.0f;
	}
	// if(e.spawnflags & (HONEY_SPAWNFLAG_ITEM_SECRET | SPAWNFLAG_TRIGGER_SPAWN)) return TRUE;
	if ((float)((int)E (e)->spawnflags &
	            (int)(float)((int)qk::HONEY_SPAWNFLAG_ITEM_SECRET | (int)qk::SPAWNFLAG_TRIGGER_SPAWN)) != 0.0f)
	{
		return 1.0f;
	}
	// if(MG3_Campaign() && (e.spawnflags & MG3_ITEM_SPAWNED)) return TRUE;
	t0 = QI (qc::MG3_Campaign ());
	t1 = QI (QF (t0) != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (e)->spawnflags & (int)qk::MG3_ITEM_SPAWNED));
	}
	if (QF (t0) && QF (t1))
	{
		return 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_run_pickups.qc:244
void VR_RunPickups_ItemSpawned (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunPickups_ItemSpawned);
	float r, ternary;
	// if(vr_rpk_busy || vr_spawn_live) return;
	if (G->vr_rpk_busy || G->vr_spawn_live)
	{
		return;
	}
	// float r = VR_RPK_RowOf(self);
	r = qc::VR_RPK_RowOf (self);
	// if(r < 0) return;
	if (r < 0.0f)
	{
		return;
	}
	// VR_RPK_Load(r);
	qc::VR_RPK_Load (r);
	// if(vr_rpk_cat == RPK_WEAPON) self.vr_rpk_wa = VR_RPK_AmmoBit(vr_rpk_aid);
	if (G->vr_rpk_cat == qk::RPK_WEAPON)
	{
		self.set (&qfields::vr_rpk_wa, qc::VR_RPK_AmmoBit (G->vr_rpk_aid));
	}
	// if(!cvar_hget(cvarh_vr_run_pickups) || deathmatch) return;
	if (!qbi::cvar_hget (G->cvarh_vr_run_pickups) || G->deathmatch)
	{
		return;
	}
	// self.vr_rpk_row = VR_RPK_Protected(self) ? -(r + 1) : r + 1;
	if (qc::VR_RPK_Protected (self) != 0.0f)
	{
		ternary = 0.0f - (r + 1.0f);
	}
	else
	{
		ternary = r + 1.0f;
	}
	self.set (&qfields::vr_rpk_row, ternary);
	// };
}

// vr_run_pickups.qc:256
float VR_RPK_Roll (Ent e, float salt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Roll);
	float x, t0;
	// float x = e.origin_x * 0.1213 + e.origin_y * 0.3377 + e.origin_z * 0.7741 + vr_rpk_seed * 0.0917 + salt * 1.618 +
	t0 = (E (e)->origin.x * 0.121299997f) + (E (e)->origin.y * 0.337700009f);
	// e.vr_rpk_row * 0.271;
	x = (((t0 + (E (e)->origin.z * 0.774100006f)) + (G->vr_rpk_seed * 0.0917000026f)) + (salt * 1.61800003f)) +
	    (E (e)->vr_rpk_row * 0.270999998f);
	// x = sin(x) * 43758.5453;
	x = qbi::sin (x) * 43758.5469f;
	// return x - floor(x);
	return x - qbi::floor (x);
}

// vr_run_pickups.qc:266
float VR_RPK_Allowed (float r, float r0)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Allowed);
	float gun0;
	bool t0;
	// if(vr_rpk_bad[r]) return FALSE;
	if (game::at (G->vr_rpk_bad, r) != 0.0f)
	{
		return 0.0f;
	}
	// VR_RPK_Load(r0);
	qc::VR_RPK_Load (r0);
	// float gun0 = (vr_rpk_cat == RPK_WEAPON) && VR_RunMeleeOnly_Refuses(vr_rpk_wid);
	gun0 = G->vr_rpk_cat == qk::RPK_WEAPON && qc::VR_RunMeleeOnly_Refuses (G->vr_rpk_wid);
	// VR_RPK_Load(r);
	qc::VR_RPK_Load (r);
	// if(vr_rpk_ad && !VR_AD_FeatureScope(1)) return FALSE;
	t0 = (G->vr_rpk_ad != 0.0f) && !qc::VR_AD_FeatureScope (1.0f);
	if (G->vr_rpk_ad && t0)
	{
		return 0.0f;
	}
	// if(vr_rpk_cat == RPK_WEAPON && !gun0 && VR_RunMeleeOnly_Refuses(vr_rpk_wid)) return FALSE;
	if (((G->vr_rpk_cat == qk::RPK_WEAPON) && (!gun0)) && qc::VR_RunMeleeOnly_Refuses (G->vr_rpk_wid))
	{
		return 0.0f;
	}
	// return TRUE;
	return 1.0f;
}

// vr_run_pickups.qc:281
void VR_RPK_Candidates (Ent e, float r0, float mode, float mask, float salt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Candidates);
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	float cat, tier, r, t0;
	// vr_rpk_ncand = 0;
	G->vr_rpk_ncand = 0.0f;
	// VR_RPK_Load(r0);
	qc::VR_RPK_Load (r0);
	// float cat = vr_rpk_cat;
	cat = G->vr_rpk_cat;
	// float tier = vr_rpk_tier;
	tier = G->vr_rpk_tier;
	// if(mode >= 2)
	if (mode >= 2.0f)
	{
		// cat = 1 + floor(VR_RPK_Roll(e, salt + 7) * 5); // (Anything Goes: a kind first, then any of it)
		cat = 1.0f + qbi::floor (qc::VR_RPK_Roll (e, salt + 7.0f) * 5.0f);
		// if(cat > RPK_POWER) cat = RPK_POWER;
		if (cat > qk::RPK_POWER)
		{
			cat = qk::RPK_POWER;
		}
		// for(float r = 0; r < vr_rpk_nrows; r++)
	}
	r = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(r < G->vr_rpk_nrows))
			break;
		// if(r != r0 && !VR_RPK_Allowed(r, r0)) continue;
		t0 = r != r0;
		if (QI (t0))
		{
			t1 = !qc::VR_RPK_Allowed (r, r0);
		}
		if (t0 && t1)
		{
			// VR_RPK_Load(r);
		}
		else
		{
			qc::VR_RPK_Load (r);
			// if(vr_rpk_cat != cat) continue;
			if (G->vr_rpk_cat != cat)
			{
				// if(mode < 2)
			}
			else
			{
				if (mode < 2.0f)
				{
					// if(vr_rpk_cat == RPK_ARMOUR) { if(fabs(vr_rpk_tier - tier) > 1) continue; }
					if (G->vr_rpk_cat == qk::RPK_ARMOUR)
					{
						t0 = qbi::fabs (G->vr_rpk_tier - tier) > 1.0f;
						if (!QI (t0))
							goto s204053;
						goto s204068;
					}
					// else if(vr_rpk_tier != tier) continue;
					if (G->vr_rpk_tier != tier)
					{
						goto s204068;
					}
					// if(vr_rpk_cat == RPK_AMMO && r != r0 && !(mask & VR_RPK_AmmoBit(vr_rpk_aid))) continue;
				s204053:
					t1 = r != r0;
					t0 = (G->vr_rpk_cat == qk::RPK_AMMO) && t1;
					if (QI (t0))
					{
						t1 = (float)((int)mask & (int)qc::VR_RPK_AmmoBit (G->vr_rpk_aid));
						t1 = !t1;
					}
					if (t0 && t1)
					{
						goto s204068;
					}
					// vr_rpk_cand[vr_rpk_ncand] = r;
				}
				game::ref (G->vr_rpk_cand, G->vr_rpk_ncand) = r;
				// vr_rpk_ncand++;
				G->vr_rpk_ncand = G->vr_rpk_ncand + 1.0f;
				// }
			}
		}
	s204068:
		r = r + 1.0f;
	}
	// };
}

// vr_run_pickups.qc:310
float VR_RPK_Corner (float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Corner);
	// VR_RPK_Load(r);
	qc::VR_RPK_Load (r);
	// return vr_rpk_cat == RPK_AMMO || vr_rpk_cat == RPK_HEALTH;
	return (G->vr_rpk_cat == qk::RPK_AMMO) || (G->vr_rpk_cat == qk::RPK_HEALTH);
}

// vr_run_pickups.qc:319
Ent VR_RPK_Make (Ent e, float r0, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Make);
	float corner0, corner, fits;
	int n, oldself;
	glm::vec3 at, o;
	// vector at = e.origin;
	at = E (e)->origin;
	// float corner0 = VR_RPK_Corner(r0);
	corner0 = qc::VR_RPK_Corner (r0);
	// float corner = VR_RPK_Corner(r);
	corner = qc::VR_RPK_Corner (r);
	// if(corner0 && !corner) at = at + '16 16 0';
	if (corner0 && (!corner))
	{
		at = at + glm::vec3 (16.0f, 16.0f, 0.0f);
		// else if(corner && !corner0) at = at - '16 16 0';
	}
	else if (corner && (!corner0))
	{
		at = at - glm::vec3 (16.0f, 16.0f, 0.0f);
	}
	// VR_RPK_Load(r);
	qc::VR_RPK_Load (r);
	// entity n = spawn();
	n = bi::spawn ().ofs ();
	// n.classname = vr_rpk_cls;
	Ent (n).set (&qfields::classname, G->vr_rpk_cls);
	// n.spawnflags = (e.spawnflags - (e.spawnflags & 3)) | vr_rpk_sf; // (its vari's bits; the rest as the map's)
	Ent (n).set (&qfields::spawnflags,
	             (float)((int)(E (e)->spawnflags - (float)((int)E (e)->spawnflags & (int)3.0f)) | (int)G->vr_rpk_sf));
	// n.angles = e.angles;
	Ent (n).set (&qfields::angles, E (e)->angles);
	// setorigin(n, at);
	bi::setorigin (Ent (n), at);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = n;
	G->self = Ent (n);
	// vr_rpk_busy = TRUE;
	G->vr_rpk_busy = 1.0f;
	// vr_rpk_misfit = FALSE;
	G->vr_rpk_misfit = 0.0f;
	// VR_RPK_Spawn(r);
	qc::VR_RPK_Spawn (r);
	// vr_rpk_busy = FALSE;
	G->vr_rpk_busy = 0.0f;
	// if(n.nextthink == -1)
	if (E (n)->nextthink == -1.0f)
	{
		// self = oldself;
		G->self = Ent (oldself);
		// return world; // (removed: its game's data missing, or not in this campaign)
		return G->world;
	}
	// if(n.think != PlaceItem)
	if (E (n)->think != game::Fn (fnum::PlaceItem))
	{
		// self = oldself;
		G->self = Ent (oldself);
		// remove(n);
		bi::remove (Ent (n));
		// return world;
		return G->world;
	}
	// vector o = n.origin;
	o = E (n)->origin;
	// setorigin(n, o + '0 0 6');
	bi::setorigin (Ent (n), o + glm::vec3 (0.0f, 0.0f, 6.0f));
	// float fits = droptofloor();
	fits = bi::droptofloor ();
	// setorigin(n, o);
	bi::setorigin (Ent (n), o);
	// self = oldself;
	G->self = Ent (oldself);
	// if(!fits)
	if (!QI (fits))
	{
		// vr_rpk_misfit = TRUE;
		G->vr_rpk_misfit = 1.0f;
		// remove(n);
		bi::remove (Ent (n));
		// return world;
		return G->world;
	}
	// return n;
	return Ent (n);
}

// vr_run_pickups.qc:366
float VR_RPK_NearMask (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_NearMask);
	float m;
	int w;
	// float m = 0;
	m = 0.0f;
	// for(entity w = vr_rpk_weapons; w; w = w.vr_rpk_wnext)
	w = G->vr_rpk_weapons.ofs ();
	for (;;)
	{
		frame.loop ();
		if (!w)
			break;
		// if(vlen(w.origin - e.origin) <= RPK_NEAR) m = m | w.vr_rpk_wa;
		if (qbi::vlen (E (w)->origin - E (e)->origin) <= qk::RPK_NEAR)
		{
			m = (float)((int)m | (int)E (w)->vr_rpk_wa);
		}
		// }
		w = E (w)->vr_rpk_wnext.ofs ();
	}
	// return m;
	return m;
}

// vr_run_pickups.qc:376
void VR_RPK_One (Ent e, float mode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_One);
	float t90;
	float r0, mask, tries, pick, t0;
	int n;
	// float r0 = e.vr_rpk_row - 1;
	r0 = E (e)->vr_rpk_row - 1.0f;
	// vr_rpk_seen++;
	G->vr_rpk_seen = G->vr_rpk_seen + 1.0f;
	// VR_RPK_Load(r0);
	qc::VR_RPK_Load (r0);
	// float mask = e.vr_rpk_mask;
	mask = E (e)->vr_rpk_mask;
	// for(float tries = 0; tries < 4; tries++)
	tries = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(tries < 4.0f))
			break;
		// VR_RPK_Candidates(e, r0, mode, mask, tries * 3);
		qc::VR_RPK_Candidates (e, r0, mode, mask, tries * 3.0f);
		// if(!vr_rpk_ncand) return;
		if (!QI (G->vr_rpk_ncand))
		{
			return;
		}
		// float pick = vr_rpk_cand[min(vr_rpk_ncand - 1, floor(VR_RPK_Roll(e, tries * 3 + 1) * vr_rpk_ncand))];
		t0 = G->vr_rpk_ncand - 1.0f;
		t90 = qc::VR_RPK_Roll (e, (tries * 3.0f) + 1.0f);
		pick = game::at (G->vr_rpk_cand, qbi::min_ (t0, qbi::floor (t90 * G->vr_rpk_ncand)));
		// if(pick == r0) return;
		if (pick == r0)
		{
			return;
		}
		// entity n = VR_RPK_Make(e, r0, pick);
		n = qc::VR_RPK_Make (e, r0, pick).ofs ();
		// if(n)
		if (n)
		{
			// n.vr_rpk_from = r0 + 1;
			Ent (n).set (&qfields::vr_rpk_from, r0 + 1.0f);
			// n.vr_rpk_mask = mask;
			Ent (n).set (&qfields::vr_rpk_mask, mask);
			// remove(e);
			bi::remove (e);
			// vr_rpk_swapped++;
			G->vr_rpk_swapped = G->vr_rpk_swapped + 1.0f;
			// return;
			return;
		}
		// if(!vr_rpk_misfit) vr_rpk_bad[pick] = TRUE;
		if (!QI (G->vr_rpk_misfit))
		{
			game::ref (G->vr_rpk_bad, pick) = 1.0f;
		}
		// }
		tries = tries + 1.0f;
	}
	// };
}

// vr_run_pickups.qc:402
void VR_RunPickups_MapSpawned (float held)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunPickups_MapSpawned);
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	float mode, r, t0;
	int e, next;
	// vr_rpk_seen = 0;
	G->vr_rpk_seen = 0.0f;
	// vr_rpk_swapped = 0;
	G->vr_rpk_swapped = 0.0f;
	// float mode = cvar_hget(cvarh_vr_run_pickups);
	mode = qbi::cvar_hget (G->cvarh_vr_run_pickups);
	// if(!mode || deathmatch || substring(mapname, 0, 2) == "vr") return; // (Quake VR's own maps are no run's)
	t0 = (!mode) || G->deathmatch;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (bi::substring (G->mapname, 0.0f, 2.0f).id (), qstr::vr);
	}
	if (t0 || t1)
	{
		return;
	}
	// vr_rpk_seed = cvar_hget(cvarh_vr_run_seed);
	G->vr_rpk_seed = qbi::cvar_hget (G->cvarh_vr_run_seed);
	// if(!vr_rpk_seed) vr_rpk_seed = 1 + floor(random() * 65535);
	if (!QI (G->vr_rpk_seed))
	{
		G->vr_rpk_seed = 1.0f + qbi::floor (qbi::random () * 65535.0f);
	}
	// for(float r = 0; r < vr_rpk_nrows; r++) vr_rpk_bad[r] = FALSE;
	r = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(r < G->vr_rpk_nrows))
			break;
		game::ref (G->vr_rpk_bad, r) = 0.0f;
		r = r + 1.0f;
	}
	// vr_rpk_heldmask = VR_RPK_HeldMask(held);
	G->vr_rpk_heldmask = qc::VR_RPK_HeldMask (held);
	// vr_rpk_weapons = world;
	G->vr_rpk_weapons = G->world;
	// vr_rpk_kept = 0;
	G->vr_rpk_kept = 0.0f;
	// for(e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_rpk_wa)
		if (E (e)->vr_rpk_wa != 0.0f)
		{
			// e.vr_rpk_wnext = vr_rpk_weapons;
			Ent (e).set (&qfields::vr_rpk_wnext, G->vr_rpk_weapons);
			// vr_rpk_weapons = e;
			G->vr_rpk_weapons = Ent (e);
		}
		// if(e.vr_rpk_row < 0) vr_rpk_kept++;
		if (E (e)->vr_rpk_row < 0.0f)
		{
			G->vr_rpk_kept = G->vr_rpk_kept + 1.0f;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// for(e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_rpk_row > 0 && e.vr_rpk_row <= RPK_AMMO_ROWS) e.vr_rpk_mask = vr_rpk_heldmask | VR_RPK_NearMask(e);
		t0 = E (e)->vr_rpk_row > 0.0f;
		if (QI (t0))
		{
			t1 = E (e)->vr_rpk_row <= 14.0f;
		}
		if (t0 && t1)
		{
			F (OFS_RETURN) = qc::VR_RPK_NearMask (Ent (e));
			t1 = QF (QCPP_ADDRESS (e, fld::vr_rpk_mask, 204290));
			QCPP_STOREP (QI (t1), QI ((float)((int)G->vr_rpk_heldmask | (int)F (OFS_RETURN))));
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = nextent(e);
		next = bi::nextent (Ent (e)).ofs ();
		// if(e.vr_rpk_row > 0)
		if (E (e)->vr_rpk_row > 0.0f)
		{
			// VR_RPK_One(e, mode);
			qc::VR_RPK_One (Ent (e), mode);
		}
		// e = next;
		e = next;
	}
	// }
	// mode >= 2 ? "anything goes" : "balanced", vr_rpk_swapped, vr_rpk_seen, vr_rpk_kept, vr_rpk_seed));
	bi::dprint (bi::sprintf (qstr::randomized_pickups_s_g_of_g,
	                         mode >= 2.0f ? qstr::anything_goes.id () : qstr::balanced.id (),
	                         G->vr_rpk_swapped,
	                         G->vr_rpk_seen,
	                         G->vr_rpk_kept,
	                         G->vr_rpk_seed));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
