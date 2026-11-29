// vr_armedgrunt_ammo_test.cpp -- the game code of QuakeC's vr_armedgrunt_ammo_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_agam_e = 45208;
} // namespace g
namespace fld
{
constexpr int armorvalue = 82;
constexpr int armortype = 81;
constexpr int velocity = 16;
constexpr int classname = 28;
constexpr int takedamage = 59;
constexpr int wi_clip = 138;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int nextent = 41;
constexpr int remove = 14;
constexpr int setorigin = 3;
constexpr int cvar_set = 49;
constexpr int find = 17;
constexpr int strcat = 9630;
} // namespace qb
} // namespace

namespace qc
{

// vr_armedgrunt_ammo_test.qc:114
void ArraySet_vr_agam_e (float indexs___, float value___)
{
	QCPP_ENTERF(25148, 2);
	// float vr_agam_e[8]; // by AID_* (1..7)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_agam_e[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_agam_e[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_agam_e[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_agam_e[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_agam_e[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_agam_e[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_agam_e[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_agam_e[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76582, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_ammo_test.qc:114
void ArrayGet_vr_agam_e (float __indexg)
{
	QCPP_ENTERF(25149, 2);
	// float vr_agam_e[8]; // by AID_* (1..7)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::vr_agam_e); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::vr_agam_e + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::vr_agam_e + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::vr_agam_e + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::vr_agam_e + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::vr_agam_e + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::vr_agam_e + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::vr_agam_e + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76581, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::vr_agam_e + 7); return;
}


// vr_armedgrunt_ammo_test.qc:38
void VR_AGAM_Print (int s)
{
	QCPP_ENTERF(21308, 3);
	// void(string s) VR_AGAM_Print = { bprint(sprintf("agammo: %s\n", s)); };
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(74027, "agammo: %s\n"), s));
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_ammo_test.qc:41
void VR_AGAM_Check (int what, float ok)
{
	QCPP_ENTERF(21309, 2);
	int ternary;
	// VR_AGAM_Print(sprintf("%s %s", what, ok ? "PASS" : "FAIL"));
	if (ok != 0.0f)
	{
		ternary = QSTR(53499, "PASS");
	}
	else
	{
		ternary = QSTR(53500, "FAIL");
	}
	qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(56293, "%s %s"), what, ternary)));
	// VR_Test_Count(ok);
	qc::VR_Test_Count(ok);
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_ammo_test.qc:49
float VR_AGAM_Code (float i)
{
	QCPP_ENTERF(21310, 2);
	float ad, ternary, ternary_77485, ternary_77486, ternary_77487, ternary_77488, ternary_77489, ternary_77490, ternary_77491, ternary_77492, ternary_77493, ternary_77494;
	// vr_agt_weapon2 = 0;
	G->vr_agt_weapon2 = 0.0f;
	// float ad = VR_ADGun_Available();
	ad = qc::VR_ADGun_Available();
	// if(i == 0) { vr_agam_name = "fists"; return -1; }
	if (i == 0.0f)
	{
		G->vr_agam_name = QSTR(55230, "fists");
		return QRET(-1.0f);
	}
	// if(i == 1) { vr_agam_name = "axe"; return WID_AXE; }
	if (i == 1.0f)
	{
		G->vr_agam_name = QSTR(59876, "axe");
		return QRET(2.0f);
	}
	// if(i == 2) { vr_agam_name = "sword"; return WID_SWORD; }
	if (i == 2.0f)
	{
		G->vr_agam_name = QSTR(59831, "sword");
		return QRET(13.0f);
	}
	// if(i == 3) { vr_agam_name = "crowbar"; return WID_CROWBAR; }
	if (i == 3.0f)
	{
		G->vr_agam_name = QSTR(57732, "crowbar");
		return QRET(17.0f);
	}
	// if(i == 4) { vr_agam_name = "chainsaw"; return WID_CHAINSAW; }
	if (i == 4.0f)
	{
		G->vr_agam_name = QSTR(55225, "chainsaw");
		return QRET(14.0f);
	}
	// if(i == 5) { vr_agam_name = "mjolnir"; return WID_MJOLNIR; }
	if (i == 5.0f)
	{
		G->vr_agam_name = QSTR(57734, "mjolnir");
		return QRET(3.0f);
	}
	// if(i == 6) { vr_agam_name = "shotgun"; return WID_SHOTGUN; }
	if (i == 6.0f)
	{
		G->vr_agam_name = QSTR(58857, "shotgun");
		return QRET(4.0f);
	}
	// if(i == 7) { vr_agam_name = "super shotgun"; return WID_SUPER_SHOTGUN; }
	if (i == 7.0f)
	{
		G->vr_agam_name = QSTR(58858, "super shotgun");
		return QRET(5.0f);
	}
	// if(i == 8) { vr_agam_name = "nailgun"; return WID_NAILGUN; }
	if (i == 8.0f)
	{
		G->vr_agam_name = QSTR(58991, "nailgun");
		return QRET(6.0f);
	}
	// if(i == 9) { vr_agam_name = "super nailgun"; return WID_SUPER_NAILGUN; }
	if (i == 9.0f)
	{
		G->vr_agam_name = QSTR(72218, "super nailgun");
		return QRET(7.0f);
	}
	// if(i == 10) { vr_agam_name = "grenade launcher"; return WID_GRENADE_LAUNCHER; }
	if (i == 10.0f)
	{
		G->vr_agam_name = QSTR(72220, "grenade launcher");
		return QRET(8.0f);
	}
	// if(i == 11) { vr_agam_name = "rocket launcher"; return WID_ROCKET_LAUNCHER; }
	if (i == 11.0f)
	{
		G->vr_agam_name = QSTR(72224, "rocket launcher");
		return QRET(10.0f);
	}
	// if(i == 12) { vr_agam_name = "thunderbolt"; return WID_LIGHTNING; }
	if (i == 12.0f)
	{
		G->vr_agam_name = QSTR(74028, "thunderbolt");
		return QRET(11.0f);
	}
	// if(i == 13) { vr_agam_name = "laser cannon"; return WID_LASER_CANNON; }
	if (i == 13.0f)
	{
		G->vr_agam_name = QSTR(71093, "laser cannon");
		return QRET(12.0f);
	}
	// if(i == 14) { vr_agam_name = "proximity gun"; return WID_PROXIMITY_GUN; }
	if (i == 14.0f)
	{
		G->vr_agam_name = QSTR(72223, "proximity gun");
		return QRET(9.0f);
	}
	// if(i == 15) { vr_agam_name = "burst rifle"; return WID_GRUNTGUN; }
	if (i == 15.0f)
	{
		G->vr_agam_name = QSTR(72219, "burst rifle");
		return QRET(15.0f);
	}
	// if(i == 16) { vr_agam_name = "enforcer rifle"; return WID_ENFRIFLE; }
	if (i == 16.0f)
	{
		G->vr_agam_name = QSTR(74029, "enforcer rifle");
		return QRET(16.0f);
	}
	// if(i == 17) { vr_agam_name = "nail pistol"; return WID_NAILPISTOL; }
	if (i == 17.0f)
	{
		G->vr_agam_name = QSTR(72216, "nail pistol");
		return QRET(29.0f);
	}
	// if(i == 18) { vr_agam_name = "flare gun"; return WID_FLAREGUN; }
	if (i == 18.0f)
	{
		G->vr_agam_name = QSTR(74030, "flare gun");
		return QRET(30.0f);
	}
	// if(i == 19) { vr_agam_name = "revolver"; return WID_REVOLVER; }
	if (i == 19.0f)
	{
		G->vr_agam_name = QSTR(58159, "revolver");
		return QRET(31.0f);
	}
	// if(i == 20) { vr_agam_name = "super axe"; return WID_SUPERAXE; }
	if (i == 20.0f)
	{
		G->vr_agam_name = QSTR(74031, "super axe");
		return QRET(18.0f);
	}
	// if(i == 21) { vr_agam_name = "AD rocket launcher"; return ad ? WID_ADROCKET : 0; }
	if (i == 21.0f)
	{
		G->vr_agam_name = QSTR(74032, "AD rocket launcher");
		if (ad != 0.0f)
		{
			ternary = 20.0f;
			return QRET(ternary);
		}
		ternary = 0.0f;
		return QRET(ternary);
	}
	// if(i == 22) { vr_agam_name = "AD grenade launcher"; return ad ? WID_ADGRENADE : 0; }
	if (i == 22.0f)
	{
		G->vr_agam_name = QSTR(74033, "AD grenade launcher");
		if (ad != 0.0f)
		{
			ternary_77485 = 21.0f;
			return QRET(ternary_77485);
		}
		ternary_77485 = 0.0f;
		return QRET(ternary_77485);
	}
	// if(i == 23) { vr_agam_name = "AD plasma rifle"; return ad ? WID_ADPLASMA : 0; }
	if (i == 23.0f)
	{
		G->vr_agam_name = QSTR(71099, "AD plasma rifle");
		if (ad != 0.0f)
		{
			ternary_77486 = 22.0f;
			return QRET(ternary_77486);
		}
		ternary_77486 = 0.0f;
		return QRET(ternary_77486);
	}
	// if(i == 24) { vr_agam_name = "AD defender shotgun"; return ad ? WID_ADDEFENDER : 0; }
	if (i == 24.0f)
	{
		G->vr_agam_name = QSTR(74034, "AD defender shotgun");
		if (ad != 0.0f)
		{
			ternary_77487 = 23.0f;
			return QRET(ternary_77487);
		}
		ternary_77487 = 0.0f;
		return QRET(ternary_77487);
	}
	// if(i == 25) { vr_agam_name = "AD centurion plasma gun"; return ad ? WID_ADCENTURION : 0; }
	if (i == 25.0f)
	{
		G->vr_agam_name = QSTR(74035, "AD centurion plasma gun");
		if (ad != 0.0f)
		{
			ternary_77488 = 25.0f;
			return QRET(ternary_77488);
		}
		ternary_77488 = 0.0f;
		return QRET(ternary_77488);
	}
	// if(i == 26) { vr_agam_name = "AD flamethrower"; return ad ? WID_ADPYRO : 0; }
	if (i == 26.0f)
	{
		G->vr_agam_name = QSTR(74036, "AD flamethrower");
		if (ad != 0.0f)
		{
			ternary_77489 = 26.0f;
			return QRET(ternary_77489);
		}
		ternary_77489 = 0.0f;
		return QRET(ternary_77489);
	}
	// if(i == 27) { vr_agam_name = "AD poison sprayer"; return ad ? WID_ADFUMIGATOR : 0; }
	if (i == 27.0f)
	{
		G->vr_agam_name = QSTR(74037, "AD poison sprayer");
		if (ad != 0.0f)
		{
			ternary_77490 = 27.0f;
			return QRET(ternary_77490);
		}
		ternary_77490 = 0.0f;
		return QRET(ternary_77490);
	}
	// if(i == 28) { vr_agam_name = "AD crossbow"; return ad ? WID_ADCROSSBOW : 0; }
	if (i == 28.0f)
	{
		G->vr_agam_name = QSTR(74038, "AD crossbow");
		if (ad != 0.0f)
		{
			ternary_77491 = 28.0f;
			return QRET(ternary_77491);
		}
		ternary_77491 = 0.0f;
		return QRET(ternary_77491);
	}
	// if(i == 29) { vr_agam_name = "AD shadow axe"; return ad ? VR_AG_CODE_SHADOWAXE : 0; }
	if (i == 29.0f)
	{
		G->vr_agam_name = QSTR(74039, "AD shadow axe");
		if (ad != 0.0f)
		{
			ternary_77492 = G->VR_AG_CODE_SHADOWAXE_;
			return QRET(ternary_77492);
		}
		ternary_77492 = 0.0f;
		return QRET(ternary_77492);
	}
	// if(i == 30) { vr_agam_name = "AD widowmaker"; return ad ? VR_AG_CODE_WIDOWMAKER : 0; }
	if (i == 30.0f)
	{
		G->vr_agam_name = QSTR(74040, "AD widowmaker");
		if (ad != 0.0f)
		{
			ternary_77493 = G->VR_AG_CODE_WIDOWMAKER_;
			return QRET(ternary_77493);
		}
		ternary_77493 = 0.0f;
		return QRET(ternary_77493);
	}
	// if(i == 31) { vr_agam_name = "AD plasma gun"; return ad ? VR_AG_CODE_PLASMAGUN : 0; }
	if (i == 31.0f)
	{
		G->vr_agam_name = QSTR(74041, "AD plasma gun");
		if (ad != 0.0f)
		{
			ternary_77494 = G->VR_AG_CODE_PLASMAGUN_;
			return QRET(ternary_77494);
		}
		ternary_77494 = 0.0f;
		return QRET(ternary_77494);
	}
	// if(i == 32) { vr_agam_name = "dual revolver + nail pistol"; vr_agt_weapon2 = WID_NAILPISTOL; return WID_REVOLVER; }
	if (i == 32.0f)
	{
		G->vr_agam_name = QSTR(74042, "dual revolver + nail pistol");
		G->vr_agt_weapon2 = 29.0f;
		return QRET(31.0f);
	}
	// if(i == 33) { vr_agam_name = "dual shotgun + burst rifle"; vr_agt_weapon2 = WID_GRUNTGUN; return WID_SHOTGUN; }
	if (i == 33.0f)
	{
		G->vr_agam_name = QSTR(74043, "dual shotgun + burst rifle");
		G->vr_agt_weapon2 = 15.0f;
		return QRET(4.0f);
	}
	// if(i == 34) { vr_agam_name = "disarmed shotgun"; return WID_SHOTGUN; }
	if (i == 34.0f)
	{
		G->vr_agam_name = QSTR(74044, "disarmed shotgun");
		return QRET(4.0f);
	}
	// if(i == 35) { vr_agam_name = "disarmed burst rifle"; return WID_GRUNTGUN; }
	if (i == 35.0f)
	{
		G->vr_agam_name = QSTR(74045, "disarmed burst rifle");
		return QRET(15.0f);
	}
	// return 0;
	return QRET(0.0f);
}

// vr_armedgrunt_ammo_test.qc:94
float VR_AGAM_SpawnOk (int p, float reserve)
{
	QCPP_ENTERF(21311, 1);
	float size, ternary, full;
	int ternary_77487, t0;
	// if(!p)
	if (!p)
	{
		// vr_agam_line = "no weapon";
		G->vr_agam_line = QSTR(74046, "no weapon");
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// float size = VR_AG_ClipOf(p.weapon, p.weaponinst);
	size = qc::VR_AG_ClipOf(E(p)->weapon, QI(QF(E(p)->weaponinst)));
	// vr_agam_line = sprintf("%s clip %g/%g, reserve %g (%.1f magazines)", p.netname, p.weaponinst.wi_clip, size, reserve,
	t0 = E(p)->weaponinst;
	// size > 0 ? reserve / size : 0);
	if (size > 0.0f)
	{
		ternary = reserve / size;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_agam_line = QBUILTINI(qb::sprintf, QSTR(74047, "%s clip %g/%g, reserve %g (%.1f magazines)"), QF(E(p)->netname), E(t0)->wi_clip, size, reserve, ternary);
	// if(size <= 0)
	if (size <= 0.0f)
	{
		// return reserve == 0;
		return QRET(reserve == 0.0f);
	}
	// float full = p.weapon == WID_CHAINSAW ? p.weaponinst.wi_clip >= size - 1 : p.weaponinst.wi_clip == size;
	if (E(p)->weapon == 14.0f)
	{
		ternary_77487 = QI(E(E(p)->weaponinst)->wi_clip >= (size - 1.0f));
	}
	else
	{
		ternary_77487 = QI(E(E(p)->weaponinst)->wi_clip == size);
	}
	full = QF(ternary_77487);
	// return full && reserve >= 2 * size;
	t0 = QI(full != 0.0f);
	if (t0)
	{
		t0 = QI(reserve >= (2.0f * size));
	}
	return QRET(full && QF(t0));
}

// vr_armedgrunt_ammo_test.qc:116
void VR_AGAM_Expected (int g_)
{
	QCPP_ENTERF(21312, 1);
	float t1 = F(87700); // (read before written on a path: the VM's slot)
	float k, a1, ternary, a2, ternary_77487, total, t0;
	// for(k = 0; k < 8; k++) { vr_agam_e[k] = 0; }
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(k < 8.0f)) break;
		qc::ArraySet_vr_agam_e(k, 0.0f);
		k = k + 1.0f;
	}
	// float a1 = g.vr_ag_wid > 0 ? WeaponIdToAmmoId(g.vr_ag_wid, g.vr_ag_wflags) : AID_NONE;
	if (E(g_)->vr_ag_wid > 0.0f)
	{
		t0 = qc::WeaponIdToAmmoId(E(g_)->vr_ag_wid, E(g_)->vr_ag_wflags);
		ternary = t0;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	a1 = ternary;
	// if(a1 != AID_NONE) { vr_agam_e[a1] = vr_agam_e[a1] + g.vr_ag_reserve; }
	if (a1 != G->cVR_OffHand)
	{
		qc::ArrayGet_vr_agam_e(a1);
		qc::ArraySet_vr_agam_e(a1, F(OFS_RETURN) + E(g_)->vr_ag_reserve);
	}
	// float a2 = (g.vr_ag_prop2 && g.vr_ag_wid2 > 0) ? WeaponIdToAmmoId(g.vr_ag_wid2, g.vr_ag_wflags2) : AID_NONE;
	t0 = QF(E(g_)->vr_ag_prop2);
	if (QI(t0))
	{
		t1 = E(g_)->vr_ag_wid2 > 0.0f;
	}
	if (t0 && t1)
	{
		t0 = qc::WeaponIdToAmmoId(E(g_)->vr_ag_wid2, E(g_)->vr_ag_wflags2);
		ternary_77487 = t0;
	}
	else
	{
		ternary_77487 = G->cVR_OffHand;
	}
	a2 = ternary_77487;
	// if(a2 != AID_NONE) { vr_agam_e[a2] = vr_agam_e[a2] + g.vr_ag_reserve2; }
	if (a2 != G->cVR_OffHand)
	{
		qc::ArrayGet_vr_agam_e(a2);
		qc::ArraySet_vr_agam_e(a2, F(OFS_RETURN) + E(g_)->vr_ag_reserve2);
	}
	// for(k = 1; k < 8; k++) { vr_agam_e[k] = vr_agam_e[k] + VR_AmmoUtil_GetAmmoCountByAmmoId(g, k); } // (its pockets)
	k = 1.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(k < 8.0f)) break;
		qc::ArrayGet_vr_agam_e(k);
		t0 = F(OFS_RETURN);
		t0 = t0 + qc::VR_AmmoUtil_GetAmmoCountByAmmoId(g_, k);
		qc::ArraySet_vr_agam_e(k, t0);
		k = k + 1.0f;
	}
	// float total = 0;
	total = 0.0f;
	// for(k = 1; k < 8; k++) { total = total + vr_agam_e[k]; }
	k = 1.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(k < 8.0f)) break;
		total = total + (qc::ArrayGet_vr_agam_e(k), F(OFS_RETURN));
		k = k + 1.0f;
	}
	// if(total <= 0)
	if (total <= 0.0f)
	{
		// VR_AM_Row(g.vr_ag_kind);
		qc::VR_AM_Row(E(g_)->vr_ag_kind);
		// vr_agam_e[vr_am_loot_aid] = vr_am_loot_n;
		qc::ArraySet_vr_agam_e(G->vr_am_loot_aid, G->vr_am_loot_n);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_ammo_test.qc:135
int VR_AGAM_Backpack ()
{
	QCPP_ENTERF(21313, 2);
	float t1 = F(87700); // (read before written on a path: the VM's slot)
	int e, t0;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.model == "progs/backpack.mdl" && e.vr_wp_state != VR_WP_WORN)
		t0 = QI(QCPP_SEQ(E(e)->model, QSTR(54026, "progs/backpack.mdl")));
		if (t0)
		{
			t1 = E(e)->vr_wp_state != G->TRUE_;
		}
		if (QF(t0) && t1)
		{
			// return e;
			return QRET(e);
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return world;
	return QRET(G->world);
}

// vr_armedgrunt_ammo_test.qc:150
void VR_AGAM_ClearBackpacks ()
{
	QCPP_ENTERF(21314, 2);
	float t1 = F(87700); // (read before written on a path: the VM's slot)
	int e, n, t0;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// entity n = nextent(e);
		n = QBUILTINI(qb::nextent, e);
		// if(e.model == "progs/backpack.mdl" && e.vr_wp_state != VR_WP_WORN)
		t0 = QI(QCPP_SEQ(E(e)->model, QSTR(54026, "progs/backpack.mdl")));
		if (t0)
		{
			t1 = E(e)->vr_wp_state != G->TRUE_;
		}
		if (QF(t0) && t1)
		{
			// remove(e);
			QBUILTIN(qb::remove, e);
		}
		// e = n;
		e = n;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_ammo_test.qc:164
void VR_AGAM_Begin ()
{
	QCPP_ENTERF(21315, 2);
	float ternary, t0;
	// vr_agam_i = max(0, rint(cvar_hget(cvarh_scratch2)) - 1); // (scratch2 n: from case n-1; scratch3 k: k cases, 1 that one alone)
	t0 = qbi::rint(qbi::cvar_hget(G->cvarh_scratch2)) - 1.0f;
	G->vr_agam_i = qbi::max_(0.0f, t0);
	// vr_agam_last = cvar_hget(cvarh_scratch3) > 0 ? min(VR_AGAM_COUNT, vr_agam_i + rint(cvar_hget(cvarh_scratch3))) : VR_AGAM_COUNT;
	t0 = qbi::cvar_hget(G->cvarh_scratch3) > 0.0f;
	if (QI(t0))
	{
		t0 = qbi::min_(G->IID_LAVA_NAILS_, G->vr_agam_i + qbi::rint(qbi::cvar_hget(G->cvarh_scratch3)));
		ternary = t0;
	}
	else
	{
		ternary = G->IID_LAVA_NAILS_;
	}
	G->vr_agam_last = ternary;
	// vr_agam_step = 0;
	G->vr_agam_step = 0.0f;
	// vr_agam_nested = FALSE;
	G->vr_agam_nested = G->cVR_OffHand;
	// vr_agam_org_set = FALSE;
	G->vr_agam_org_set = G->cVR_OffHand;
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_ammo_test.qc:173
void VR_AGAM_Frame ()
{
	QCPP_ENTERF(21316, 8);
	float t1 = F(77515); // (read before written on a path: the VM's slot)
	float t2 = F(87701); // (read before written on a path: the VM's slot)
	float agamPass, agamFail, code, c, dist, ternary, ternary_77491, ok, dwid, kept, ternary_77496, ternary_77497, hits, done, raw, dmg, ternary_77503, ternary_77504, k, same, none;
	int g_, pl, bt, line, p, ternary_77505, b, ternary_77510, got, ternary_77512, ternary_77513, t0;
	// entity g = vr_agam_g;
	g_ = G->vr_agam_g;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player;
	// pl.armorvalue = 0; // (its damage as dealt: no armour's share)
	QSETF(pl, fld::armorvalue, 748103, 0.0f);
	// pl.armortype = 0;
	QSETF(pl, fld::armortype, 748105, 0.0f);
	// if(vr_agam_org_set)
	if (G->vr_agam_org_set != 0.0f)
	{
		// setorigin(pl, vr_agam_org);
		QBUILTIN(qb::setorigin, pl, G->vr_agam_org);
		// pl.velocity = '0 0 0';
		QSETV3(pl, fld::velocity, 748112, glm::vec3(0.0f, 0.0f, 0.0f));
		// else
		// vr_agam_org = pl.origin;
	}
	else
	{
		G->vr_agam_org = E(pl)->origin;
		// vr_agam_org_set = TRUE;
		G->vr_agam_org_set = G->TRUE_;
		// if(vr_agam_step == 0)
	}
	if (G->vr_agam_step == 0.0f)
	{
		// if(!vr_agam_nested)
		if (!QI(G->vr_agam_nested))
		{
			// VR_Test_Nest("agammo", VR_TEST_LOUD);
			qc::VR_Test_Nest(QSTR(74050, "agammo"), G->TRUE_);
			// vr_agam_nested = TRUE;
			G->vr_agam_nested = G->TRUE_;
		}
		// if(vr_test_pass + vr_test_fail == 0)
		if ((G->vr_test_pass + G->vr_test_fail) == 0.0f)
		{
			// cvar_set("vr_debug_sound_log", "2");
			QBUILTIN(qb::cvar_set, QSTR(74051, "vr_debug_sound_log"), QSTR(54918, "2"));
			// entity bt = find(world, classname, "func_button");
			bt = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54040, "func_button"));
			// while(bt)
			for (;;)
			{
				QCPP_LOOP(1);
				if (!bt) break;
				// bt.takedamage = DAMAGE_NO;
				QSETF(bt, fld::takedamage, 748136, 0.0f);
				// bt = find(bt, classname, "func_button");
				bt = QBUILTINI(qb::find, bt, fld::classname, QSTR(54040, "func_button"));
			}
			// }
			// cvar_hget(cvarh_vr_agrunt_damage_scale), cvar_hget(cvarh_vr_agrunt_reserve), skill, VR_ADGun_Available()));
			t0 = QI(qbi::cvar_hget(G->cvarh_vr_agrunt_damage_scale));
			t1 = qbi::cvar_hget(G->cvarh_vr_agrunt_reserve);
			F(OFS_RETURN) = qc::VR_ADGun_Available();
			qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(74052, "start: vr_agrunt_damage_scale %g, vr_agrunt_reserve %g, skil..."), t0, t1, G->skill, F(OFS_RETURN))));
		}
		// if(vr_agam_i >= vr_agam_last)
		if (G->vr_agam_i >= G->vr_agam_last)
		{
			// cvar_set("vr_debug_sound_log", "0");
			QBUILTIN(qb::cvar_set, QSTR(74051, "vr_debug_sound_log"), QSTR(53518, "0"));
			// VR_Test_VerdictPart("done:");
			qc::VR_Test_VerdictPart(QSTR(72934, "done:"));
			// float agamPass = vr_test_pass, agamFail = vr_test_fail;
			agamPass = G->vr_test_pass;
			agamFail = G->vr_test_fail;
			// VR_Test_Unnest();
			qc::VR_Test_Unnest();
			// vr_test_pass = agamPass; // (agtest's "test N over" counts these)
			G->vr_test_pass = agamPass;
			// vr_test_fail = agamFail;
			G->vr_test_fail = agamFail;
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51434, "vr_agrunt_test"), QSTR(53518, "0"));
			// return;
			QCPP_LEAVE(); return;
		}
		// float code = VR_AGAM_Code(vr_agam_i);
		code = qc::VR_AGAM_Code(G->vr_agam_i);
		// if(code == 0)
		if (code == 0.0f)
		{
			// VR_AGAM_Print(sprintf("case %g %s: skipped (no Arcane Dimensions data)", vr_agam_i, vr_agam_name));
			qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(74053, "case %g %s: skipped (no Arcane Dimensions data)"), G->vr_agam_i, G->vr_agam_name)));
			// vr_agam_i = vr_agam_i + 1;
			G->vr_agam_i = G->vr_agam_i + 1.0f;
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons();
		// VR_AGAM_ClearBackpacks();
		qc::VR_AGAM_ClearBackpacks();
		// VR_AGT_ClearGibs(); // (the last case's gibbed body's limbs knocked the next one's gun out of its hand)
		qc::VR_AGT_ClearGibs();
		// float c = VR_AGT_Class(code);
		c = qc::VR_AGT_Class(code);
		// float dist = (c == VR_AG_CLASS_MELEE || c == VR_AG_CLASS_FISTS) ? 70 : c == VR_AG_CLASS_EXPLOSIVE ? 360 : 240;
		if ((c == 1.0f) || (c == 0.0f))
		{
			ternary = 70.0f;
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77491 = 360.0f;
			}
			else
			{
				ternary_77491 = 240.0f;
			}
			ternary = ternary_77491;
		}
		dist = ternary;
		// g = VR_AGT_Spawn(code, dist);
		g_ = qc::VR_AGT_Spawn(code, dist);
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// vr_agam_g = g;
		G->vr_agam_g = g_;
		// VR_AGAM_Print(sprintf("case %g %s", vr_agam_i, vr_agam_name));
		qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(74054, "case %g %s"), G->vr_agam_i, G->vr_agam_name)));
		// float ok = VR_AGAM_SpawnOk(g.vr_ag_prop, g.vr_ag_reserve);
		ok = qc::VR_AGAM_SpawnOk(QI(QF(E(g_)->vr_ag_prop)), E(g_)->vr_ag_reserve);
		// string line = vr_agam_line;
		line = G->vr_agam_line;
		// if(g.vr_ag_prop2)
		if (E(g_)->vr_ag_prop2)
		{
			// ok = (VR_AGAM_SpawnOk(g.vr_ag_prop2, g.vr_ag_reserve2) && ok);
			t0 = QI(qc::VR_AGAM_SpawnOk(QI(QF(E(g_)->vr_ag_prop2)), E(g_)->vr_ag_reserve2));
			ok = QF(t0) && ok;
			// line = strcat(line, strcat("; left: ", vr_agam_line)); // (strcat takes two: a third was dropped)
			QBUILTIN(qb::strcat, QSTR(74055, "; left: "), G->vr_agam_line);
			line = QBUILTINI(qb::strcat, line, F(OFS_RETURN));
		}
		// VR_AGAM_Check(sprintf("%s spawn: %s:", vr_agam_name, line), ok);
		qc::VR_AGAM_Check(QI(QBUILTINF(qb::sprintf, QSTR(74056, "%s spawn: %s:"), G->vr_agam_name, line)), ok);
		// vr_agam_disarmed = 0;
		G->vr_agam_disarmed = 0.0f;
		// vr_agam_disarm_aid = AID_NONE;
		G->vr_agam_disarm_aid = G->cVR_OffHand;
		// if(vr_agam_i == 34 || vr_agam_i == 35)
		t1 = G->vr_agam_i == 35.0f;
		t0 = QI((G->vr_agam_i == 34.0f) || t1);
		if (t0)
		{
			// vr_agam_disarmed = g.vr_ag_reserve;
			G->vr_agam_disarmed = E(g_)->vr_ag_reserve;
			// vr_agam_disarm_aid = WeaponIdToAmmoId(g.vr_ag_wid, g.vr_ag_wflags);
			G->vr_agam_disarm_aid = qc::WeaponIdToAmmoId(E(g_)->vr_ag_wid, E(g_)->vr_ag_wflags);
			// float dwid = g.vr_ag_wid;
			dwid = E(g_)->vr_ag_wid;
			// VR_AG_Disarm(g, '1 0 0', 150, "the test");
			qc::VR_AG_Disarm(g_, glm::vec3(1.0f, 0.0f, 0.0f), 150.0f, QSTR(54851, "the test"));
			// float kept = vr_agam_disarm_aid != AID_NONE ? VR_AmmoUtil_GetAmmoCountByAmmoId(g, vr_agam_disarm_aid) :
			if (G->vr_agam_disarm_aid != G->cVR_OffHand)
			{
				t0 = QI(qc::VR_AmmoUtil_GetAmmoCountByAmmoId(g_, G->vr_agam_disarm_aid));
				ternary_77496 = QF(t0);
				// (g.vr_ag_pocket_wid == dwid ? g.vr_ag_pocket_n : 0);
			}
			else
			{
				if (E(g_)->vr_ag_pocket_wid == dwid)
				{
					ternary_77497 = E(g_)->vr_ag_pocket_n;
				}
				else
				{
					ternary_77497 = 0.0f;
				}
				ternary_77496 = ternary_77497;
			}
			kept = ternary_77496;
			// vr_agam_disarmed, kept), kept == vr_agam_disarmed);
			QBUILTIN(qb::sprintf, QSTR(74057, "%s: knocked out of its hand, %g in reserve before, %g in its..."), G->vr_agam_name, G->vr_agam_disarmed, kept);
			t0 = QI(kept == G->vr_agam_disarmed);
			qc::VR_AGAM_Check(QI(F(OFS_RETURN)), QF(t0));
		}
		// vr_agam_reload = FALSE;
		G->vr_agam_reload = G->cVR_OffHand;
		// entity p = g.vr_ag_prop;
		p = E(g_)->vr_ag_prop;
		// if(p && VR_AG_Class(p.weapon) != VR_AG_CLASS_MELEE && VR_AG_ClipOf(p.weapon, p.weaponinst) > 1 && g.vr_ag_reserve > 0)
		if (p)
		{
			t0 = QI(qc::VR_AG_Class(E(p)->weapon) != 1.0f);
		}
		t0 = QI(QF(p) && QF(t0));
		if (t0)
		{
			t1 = qc::VR_AG_ClipOf(E(p)->weapon, QI(QF(E(p)->weaponinst))) > 1.0f;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(g_)->vr_ag_reserve > 0.0f;
		}
		if (QF(t0) && t1)
		{
			// p.weaponinst.wi_clip = 1;
			QSETF(E(p)->weaponinst, fld::wi_clip, 748307, 1.0f);
			// vr_agam_reload = TRUE;
			G->vr_agam_reload = G->TRUE_;
		}
		// vr_agam_step = 1;
		G->vr_agam_step = 1.0f;
		// vr_agam_until = time + 0.6; // (as test 1's: it lands and stands first)
		G->vr_agam_until = G->time + 0.600000024f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agam_step == 1)
	if (G->vr_agam_step == 1.0f)
	{
		// if(time < vr_agam_until) { return; }
		if (G->time < G->vr_agam_until)
		{
			QCPP_LEAVE(); return;
		}
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt(g_);
		// vr_agam_hits0 = vr_agr_pl_hits;
		G->vr_agam_hits0 = G->vr_agr_pl_hits;
		// vr_agam_raw0 = vr_agr_pl_raw;
		G->vr_agam_raw0 = G->vr_agr_pl_raw;
		// vr_agam_dmg0 = vr_agr_pl_dmg;
		G->vr_agam_dmg0 = G->vr_agr_pl_dmg;
		// vr_agam_step = 2;
		G->vr_agam_step = 2.0f;
		// vr_agam_until = time + 15; // (a safety net: the case ends on its hits and its reload)
		G->vr_agam_until = G->time + 15.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agam_step == 2)
	t0 = QI(G->vr_agam_step == 2.0f);
	if (t0)
	{
		// float hits = vr_agr_pl_hits - vr_agam_hits0;
		hits = G->vr_agr_pl_hits - G->vr_agam_hits0;
		// float done = ((hits >= 3 || (vr_agam_i == 14 && g.vr_ag_total_shots >= 1)) &&
		t0 = QI(hits >= 3.0f);
		if (!t0)
		{
			t1 = G->vr_agam_i == 14.0f;
			if (QI(t1))
			{
				t2 = E(g_)->vr_ag_total_shots >= 1.0f;
			}
			t1 = t1 && t2;
		}
		t0 = QI(QF(t0) || t1);
		if (t0)
		{
			// (!vr_agam_reload || g.vr_ag_reloads >= 1));
			t1 = !G->vr_agam_reload;
			if (!QI(t1))
			{
				t2 = E(g_)->vr_ag_reloads >= 1.0f;
			}
			t1 = t1 || t2;
		}
		done = QF(t0) && t1;
		// if(!done && time < vr_agam_until && g.health > 0)
		t1 = G->time < G->vr_agam_until;
		t0 = QI((!done) && t1);
		if (t0)
		{
			t1 = E(g_)->health > 0.0f;
		}
		if (QF(t0) && t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// float raw = vr_agr_pl_raw - vr_agam_raw0;
		raw = G->vr_agr_pl_raw - G->vr_agam_raw0;
		// float dmg = vr_agr_pl_dmg - vr_agam_dmg0;
		dmg = G->vr_agr_pl_dmg - G->vr_agam_dmg0;
		// hits, hits > 0 ? raw / hits : 0, hits > 0 ? dmg / hits : 0), sprintf("%g shots, %g blows, %g reloads%s:",
		if (hits > 0.0f)
		{
			ternary_77503 = raw / hits;
		}
		else
		{
			ternary_77503 = 0.0f;
		}
		if (hits > 0.0f)
		{
			ternary_77504 = dmg / hits;
		}
		else
		{
			ternary_77504 = 0.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(74058, "%s damage: %g hits, %.2f a hit before the armed scale, %.2f ..."), G->vr_agam_name, hits, ternary_77503, ternary_77504);
		// g.vr_ag_total_shots, g.vr_ag_strikes, g.vr_ag_reloads, done ? "" : " (timed out)")),
		t1 = F(OFS_RETURN);
		if (done != 0.0f)
		{
			ternary_77505 = QSTR(53418, "");
		}
		else
		{
			ternary_77505 = QSTR(61004, " (timed out)");
		}
		QBUILTIN(qb::sprintf, QSTR(74059, "%g shots, %g blows, %g reloads%s:"), E(g_)->vr_ag_total_shots, E(g_)->vr_ag_strikes, E(g_)->vr_ag_reloads, ternary_77505);
		QBUILTIN(qb::strcat, t1, F(OFS_RETURN));
		// vr_agam_i == 14 || (hits > 0 && (!vr_agam_reload || g.vr_ag_reloads >= 1))); // (the proximity gun: test 1's
		t0 = QI(G->vr_agam_i == 14.0f);
		t1 = F(OFS_RETURN);
		if (!t0)
		{
			t2 = hits > 0.0f && (!G->vr_agam_reload || E(g_)->vr_ag_reloads >= 1.0f);
		}
		qc::VR_AGAM_Check(QI(t1), float(QF(t0) || t2));
		// VR_AGAM_Expected(g);
		qc::VR_AGAM_Expected(g_);
		// VR_AGAM_ClearBackpacks(); // (the next one is its)
		qc::VR_AGAM_ClearBackpacks();
		// T_Damage(g, pl, pl, 5000);
		qc::T_Damage(g_, pl, pl, 5000.0f);
		// VR_AGAM_Print(sprintf("%s killed: health %g, %s, model %s", vr_agam_name, g.health, g.classname, g.model));
		qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(74060, "%s killed: health %g, %s, model %s"), G->vr_agam_name, E(g_)->health, QF(E(g_)->classname), QF(E(g_)->model))));
		// vr_agam_step = 3;
		G->vr_agam_step = 3.0f;
		// vr_agam_until = time;
		G->vr_agam_until = G->time;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(g && g.health > 0 && g.classname == "monster_army" && time < vr_agam_until + 3)
	if (g_)
	{
		t0 = QI(E(g_)->health > 0.0f);
	}
	t0 = QI(QF(g_) && QF(t0));
	if (t0)
	{
		t1 = QCPP_SEQ(E(g_)->classname, QSTR(53644, "monster_army"));
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = G->time < (G->vr_agam_until + 3.0f);
	}
	if (QF(t0) && t1)
	{
		// vr_agam_name, g.health, g.takedamage, g.vr_knockdown, g.vr_ar_type, g.vr_ar_mask, vr_ar_last_save));
		qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(74061, "%s still alive after the blow: health %g, takedamage %g, kno..."), G->vr_agam_name, E(g_)->health, E(g_)->takedamage, E(g_)->vr_knockdown, E(g_)->vr_ar_type, E(g_)->vr_ar_mask, G->vr_ar_last_save)));
		// T_Damage(g, pl, pl, 5000);
		qc::T_Damage(g_, pl, pl, 5000.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// entity b = VR_AGAM_Backpack();
	b = qc::VR_AGAM_Backpack();
	// if(!b && time < vr_agam_until + 3)
	t0 = QI(QCPP_ENOT(b));
	if (t0)
	{
		t1 = G->time < (G->vr_agam_until + 3.0f);
	}
	if (QF(t0) && t1)
	{
		// return; // (a safety net: it drops one within a few frames)
		QCPP_LEAVE(); return;
	}
	// float same = b != world;
	same = b != G->world;
	// for(k = 1; k < 8; k++)
	k = 1.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(k < 8.0f)) break;
		// same = (same && (VR_AmmoUtil_GetAmmoCountByAmmoId(b, k) == vr_agam_e[k]));
		t0 = QI(same != 0.0f);
		if (t0)
		{
			F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(b, k);
			t0 = QI(F(OFS_RETURN));
			t0 = QI(QF(t0) == (qc::ArrayGet_vr_agam_e(k), F(OFS_RETURN)));
		}
		same = same && QF(t0);
		// }
		k = k + 1.0f;
	}
	// float none = VR_WP_Packless(g); // (melee-only, its fists: no pack, no loot: vr_wornpack.qc)
	none = qc::VR_WP_Packless(g_);
	// same = none ? !b : same;
	if (none != 0.0f)
	{
		ternary_77510 = QI(QCPP_ENOT(b));
	}
	else
	{
		ternary_77510 = QI(same);
	}
	same = QF(ternary_77510);
	// string got = b ? sprintf("backpack %g %g %g %g (+%g %g %g)", b.ammo_shells, b.ammo_nails, b.ammo_rockets,
	if (b)
	{
		// b.ammo_cells, b.ammo_lava_nails, b.ammo_multi_rockets, b.ammo_plasma) : "no backpack";
		t0 = QI(QBUILTINF(qb::sprintf, QSTR(74062, "backpack %g %g %g %g (+%g %g %g)"), E(b)->ammo_shells, E(b)->ammo_nails, E(b)->ammo_rockets, E(b)->ammo_cells, E(b)->ammo_lava_nails, E(b)->ammo_multi_rockets, E(b)->ammo_plasma));
		ternary_77512 = t0;
	}
	else
	{
		ternary_77512 = QSTR(74063, "no backpack");
	}
	got = ternary_77512;
	// VR_AGAM_Check(strcat(sprintf("%s loot: %s, ", vr_agam_name, got), sprintf(none ? "expected none (%g %g %g %g +%g %g %g not dropped):" : "expected %g %g %g %g (+
	QBUILTIN(qb::sprintf, QSTR(74064, "%s loot: %s, "), G->vr_agam_name, got);
	t1 = F(OFS_RETURN);
	if (none != 0.0f)
	{
		ternary_77513 = QSTR(74065, "expected none (%g %g %g %g +%g %g %g not dropped):");
	}
	else
	{
		ternary_77513 = QSTR(74066, "expected %g %g %g %g (+%g %g %g):");
		// vr_agam_e[1], vr_agam_e[2], vr_agam_e[3], vr_agam_e[4], vr_agam_e[5], vr_agam_e[6], vr_agam_e[7])), same);
	}
	QBUILTIN(qb::sprintf, ternary_77513, G->vr_agam_e[1], G->vr_agam_e[2], G->vr_agam_e[3], G->vr_agam_e[4], G->vr_agam_e[5], G->vr_agam_e[6], G->vr_agam_e[7]);
	qc::VR_AGAM_Check(QI(QBUILTINF(qb::strcat, t1, F(OFS_RETURN))), same);
	// VR_AGAM_Print("case end");
	qc::VR_AGAM_Print(QSTR(74067, "case end"));
	// vr_agam_i = vr_agam_i + 1;
	G->vr_agam_i = G->vr_agam_i + 1.0f;
	// vr_agam_step = 0;
	G->vr_agam_step = 0.0f;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_agam_e ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_agam_e (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_agam_e ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_agam_e (F(OFS_PARM0));
}
void VR_AGAM_Print ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAM_Print (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGAM_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAM_Check (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGAM_Code ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGAM_Code (F(OFS_PARM0));
}
void VR_AGAM_SpawnOk ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGAM_SpawnOk (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_AGAM_Expected ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAM_Expected (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGAM_Backpack ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGAM_Backpack ();
}
void VR_AGAM_ClearBackpacks ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAM_ClearBackpacks ();
	QCPP_DONEG();
}
void VR_AGAM_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAM_Begin ();
	QCPP_DONEG();
}
void VR_AGAM_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAM_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
