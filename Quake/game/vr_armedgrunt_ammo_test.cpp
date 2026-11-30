// vr_armedgrunt_ammo_test.cpp -- the game code of QuakeC's vr_armedgrunt_ammo_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_armedgrunt_ammo_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_agam_e = 45208;
} // namespace g
namespace fld
{
constexpr int classname = 28;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGAM_Print = 21308;
constexpr int VR_AGAM_Check = 21309;
constexpr int VR_AGAM_Code = 21310;
constexpr int VR_AGAM_SpawnOk = 21311;
constexpr int VR_AGAM_Expected = 21312;
constexpr int VR_AGAM_Backpack = 21313;
constexpr int VR_AGAM_ClearBackpacks = 21314;
constexpr int VR_AGAM_Begin = 21315;
constexpr int VR_AGAM_Frame = 21316;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedgrunt_ammo_test.qc:114
void ArraySet_vr_agam_e (float indexs___, float value___)
{
	QCPP_ENTERF(25153, 2);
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
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_ammo_test.qc:114
void ArrayGet_vr_agam_e (float __indexg)
{
	QCPP_ENTERF(25154, 2);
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
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::vr_agam_e + 7); return;
}


// vr_armedgrunt_ammo_test.qc:38
void VR_AGAM_Print (int s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Print, 3);
	// void(string s) VR_AGAM_Print = { bprint(sprintf("agammo: %s\n", s)); };
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(74034, "agammo: %s\n"), s));
}

// vr_armedgrunt_ammo_test.qc:41
void VR_AGAM_Check (int what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Check, 2);
	int ternary;
	// VR_AGAM_Print(sprintf("%s %s", what, ok ? "PASS" : "FAIL"));
	if (ok != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(56300, "%s %s"), what, ternary)));
	// VR_Test_Count(ok);
	qc::VR_Test_Count(ok);
	// };
}

// vr_armedgrunt_ammo_test.qc:49
float VR_AGAM_Code (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Code, 2);
	float ad, ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509, ternary_77510, ternary_77511;
	// vr_agt_weapon2 = 0;
	G->vr_agt_weapon2 = 0.0f;
	// float ad = VR_ADGun_Available();
	ad = qc::VR_ADGun_Available();
	// if(i == 0) { vr_agam_name = "fists"; return -1; }
	if (i == 0.0f)
	{
		G->vr_agam_name = game::Str (QSTR(55237, "fists"));
		return -1.0f;
	}
	// if(i == 1) { vr_agam_name = "axe"; return WID_AXE; }
	if (i == 1.0f)
	{
		G->vr_agam_name = game::Str (QSTR(59883, "axe"));
		return 2.0f;
	}
	// if(i == 2) { vr_agam_name = "sword"; return WID_SWORD; }
	if (i == 2.0f)
	{
		G->vr_agam_name = game::Str (QSTR(59838, "sword"));
		return 13.0f;
	}
	// if(i == 3) { vr_agam_name = "crowbar"; return WID_CROWBAR; }
	if (i == 3.0f)
	{
		G->vr_agam_name = game::Str (QSTR(57739, "crowbar"));
		return 17.0f;
	}
	// if(i == 4) { vr_agam_name = "chainsaw"; return WID_CHAINSAW; }
	if (i == 4.0f)
	{
		G->vr_agam_name = game::Str (QSTR(55232, "chainsaw"));
		return 14.0f;
	}
	// if(i == 5) { vr_agam_name = "mjolnir"; return WID_MJOLNIR; }
	if (i == 5.0f)
	{
		G->vr_agam_name = game::Str (QSTR(57741, "mjolnir"));
		return 3.0f;
	}
	// if(i == 6) { vr_agam_name = "shotgun"; return WID_SHOTGUN; }
	if (i == 6.0f)
	{
		G->vr_agam_name = game::Str (QSTR(58864, "shotgun"));
		return 4.0f;
	}
	// if(i == 7) { vr_agam_name = "super shotgun"; return WID_SUPER_SHOTGUN; }
	if (i == 7.0f)
	{
		G->vr_agam_name = game::Str (QSTR(58865, "super shotgun"));
		return 5.0f;
	}
	// if(i == 8) { vr_agam_name = "nailgun"; return WID_NAILGUN; }
	if (i == 8.0f)
	{
		G->vr_agam_name = game::Str (QSTR(58998, "nailgun"));
		return 6.0f;
	}
	// if(i == 9) { vr_agam_name = "super nailgun"; return WID_SUPER_NAILGUN; }
	if (i == 9.0f)
	{
		G->vr_agam_name = game::Str (QSTR(72225, "super nailgun"));
		return 7.0f;
	}
	// if(i == 10) { vr_agam_name = "grenade launcher"; return WID_GRENADE_LAUNCHER; }
	if (i == 10.0f)
	{
		G->vr_agam_name = game::Str (QSTR(72227, "grenade launcher"));
		return 8.0f;
	}
	// if(i == 11) { vr_agam_name = "rocket launcher"; return WID_ROCKET_LAUNCHER; }
	if (i == 11.0f)
	{
		G->vr_agam_name = game::Str (QSTR(72231, "rocket launcher"));
		return 10.0f;
	}
	// if(i == 12) { vr_agam_name = "thunderbolt"; return WID_LIGHTNING; }
	if (i == 12.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74035, "thunderbolt"));
		return 11.0f;
	}
	// if(i == 13) { vr_agam_name = "laser cannon"; return WID_LASER_CANNON; }
	if (i == 13.0f)
	{
		G->vr_agam_name = game::Str (QSTR(71100, "laser cannon"));
		return 12.0f;
	}
	// if(i == 14) { vr_agam_name = "proximity gun"; return WID_PROXIMITY_GUN; }
	if (i == 14.0f)
	{
		G->vr_agam_name = game::Str (QSTR(72230, "proximity gun"));
		return 9.0f;
	}
	// if(i == 15) { vr_agam_name = "burst rifle"; return WID_GRUNTGUN; }
	if (i == 15.0f)
	{
		G->vr_agam_name = game::Str (QSTR(72226, "burst rifle"));
		return 15.0f;
	}
	// if(i == 16) { vr_agam_name = "enforcer rifle"; return WID_ENFRIFLE; }
	if (i == 16.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74036, "enforcer rifle"));
		return 16.0f;
	}
	// if(i == 17) { vr_agam_name = "nail pistol"; return WID_NAILPISTOL; }
	if (i == 17.0f)
	{
		G->vr_agam_name = game::Str (QSTR(72223, "nail pistol"));
		return 29.0f;
	}
	// if(i == 18) { vr_agam_name = "flare gun"; return WID_FLAREGUN; }
	if (i == 18.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74037, "flare gun"));
		return 30.0f;
	}
	// if(i == 19) { vr_agam_name = "revolver"; return WID_REVOLVER; }
	if (i == 19.0f)
	{
		G->vr_agam_name = game::Str (QSTR(58166, "revolver"));
		return 31.0f;
	}
	// if(i == 20) { vr_agam_name = "super axe"; return WID_SUPERAXE; }
	if (i == 20.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74038, "super axe"));
		return 18.0f;
	}
	// if(i == 21) { vr_agam_name = "AD rocket launcher"; return ad ? WID_ADROCKET : 0; }
	if (i == 21.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74039, "AD rocket launcher"));
		if (ad != 0.0f)
		{
			ternary = 20.0f;
			return ternary;
		}
		ternary = 0.0f;
		return ternary;
	}
	// if(i == 22) { vr_agam_name = "AD grenade launcher"; return ad ? WID_ADGRENADE : 0; }
	if (i == 22.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74040, "AD grenade launcher"));
		if (ad != 0.0f)
		{
			ternary_77502 = 21.0f;
			return ternary_77502;
		}
		ternary_77502 = 0.0f;
		return ternary_77502;
	}
	// if(i == 23) { vr_agam_name = "AD plasma rifle"; return ad ? WID_ADPLASMA : 0; }
	if (i == 23.0f)
	{
		G->vr_agam_name = game::Str (QSTR(71106, "AD plasma rifle"));
		if (ad != 0.0f)
		{
			ternary_77503 = 22.0f;
			return ternary_77503;
		}
		ternary_77503 = 0.0f;
		return ternary_77503;
	}
	// if(i == 24) { vr_agam_name = "AD defender shotgun"; return ad ? WID_ADDEFENDER : 0; }
	if (i == 24.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74041, "AD defender shotgun"));
		if (ad != 0.0f)
		{
			ternary_77504 = 23.0f;
			return ternary_77504;
		}
		ternary_77504 = 0.0f;
		return ternary_77504;
	}
	// if(i == 25) { vr_agam_name = "AD centurion plasma gun"; return ad ? WID_ADCENTURION : 0; }
	if (i == 25.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74042, "AD centurion plasma gun"));
		if (ad != 0.0f)
		{
			ternary_77505 = 25.0f;
			return ternary_77505;
		}
		ternary_77505 = 0.0f;
		return ternary_77505;
	}
	// if(i == 26) { vr_agam_name = "AD flamethrower"; return ad ? WID_ADPYRO : 0; }
	if (i == 26.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74043, "AD flamethrower"));
		if (ad != 0.0f)
		{
			ternary_77506 = 26.0f;
			return ternary_77506;
		}
		ternary_77506 = 0.0f;
		return ternary_77506;
	}
	// if(i == 27) { vr_agam_name = "AD poison sprayer"; return ad ? WID_ADFUMIGATOR : 0; }
	if (i == 27.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74044, "AD poison sprayer"));
		if (ad != 0.0f)
		{
			ternary_77507 = 27.0f;
			return ternary_77507;
		}
		ternary_77507 = 0.0f;
		return ternary_77507;
	}
	// if(i == 28) { vr_agam_name = "AD crossbow"; return ad ? WID_ADCROSSBOW : 0; }
	if (i == 28.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74045, "AD crossbow"));
		if (ad != 0.0f)
		{
			ternary_77508 = 28.0f;
			return ternary_77508;
		}
		ternary_77508 = 0.0f;
		return ternary_77508;
	}
	// if(i == 29) { vr_agam_name = "AD shadow axe"; return ad ? VR_AG_CODE_SHADOWAXE : 0; }
	if (i == 29.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74046, "AD shadow axe"));
		if (ad != 0.0f)
		{
			ternary_77509 = G->VR_AG_CODE_SHADOWAXE_;
			return ternary_77509;
		}
		ternary_77509 = 0.0f;
		return ternary_77509;
	}
	// if(i == 30) { vr_agam_name = "AD widowmaker"; return ad ? VR_AG_CODE_WIDOWMAKER : 0; }
	if (i == 30.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74047, "AD widowmaker"));
		if (ad != 0.0f)
		{
			ternary_77510 = G->VR_AG_CODE_WIDOWMAKER_;
			return ternary_77510;
		}
		ternary_77510 = 0.0f;
		return ternary_77510;
	}
	// if(i == 31) { vr_agam_name = "AD plasma gun"; return ad ? VR_AG_CODE_PLASMAGUN : 0; }
	if (i == 31.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74048, "AD plasma gun"));
		if (ad != 0.0f)
		{
			ternary_77511 = G->VR_AG_CODE_PLASMAGUN_;
			return ternary_77511;
		}
		ternary_77511 = 0.0f;
		return ternary_77511;
	}
	// if(i == 32) { vr_agam_name = "dual revolver + nail pistol"; vr_agt_weapon2 = WID_NAILPISTOL; return WID_REVOLVER; }
	if (i == 32.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74049, "dual revolver + nail pistol"));
		G->vr_agt_weapon2 = 29.0f;
		return 31.0f;
	}
	// if(i == 33) { vr_agam_name = "dual shotgun + burst rifle"; vr_agt_weapon2 = WID_GRUNTGUN; return WID_SHOTGUN; }
	if (i == 33.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74050, "dual shotgun + burst rifle"));
		G->vr_agt_weapon2 = 15.0f;
		return 4.0f;
	}
	// if(i == 34) { vr_agam_name = "disarmed shotgun"; return WID_SHOTGUN; }
	if (i == 34.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74051, "disarmed shotgun"));
		return 4.0f;
	}
	// if(i == 35) { vr_agam_name = "disarmed burst rifle"; return WID_GRUNTGUN; }
	if (i == 35.0f)
	{
		G->vr_agam_name = game::Str (QSTR(74052, "disarmed burst rifle"));
		return 15.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_armedgrunt_ammo_test.qc:94
float VR_AGAM_SpawnOk (int p, float reserve)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_SpawnOk, 1);
	float size, ternary, full;
	int ternary_77504, t0;
	// if(!p)
	if (!p)
	{
		// vr_agam_line = "no weapon";
		G->vr_agam_line = game::Str (QSTR(74053, "no weapon"));
		// return TRUE;
		return G->TRUE_;
	}
	// float size = VR_AG_ClipOf(p.weapon, p.weaponinst);
	size = qc::VR_AG_ClipOf(E(p)->weapon, QI(E(p)->weaponinst.bits ()));
	// vr_agam_line = sprintf("%s clip %g/%g, reserve %g (%.1f magazines)", p.netname, p.weaponinst.wi_clip, size, reserve,
	t0 = E(p)->weaponinst.ofs ();
	// size > 0 ? reserve / size : 0);
	if (size > 0.0f)
	{
		ternary = reserve / size;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_agam_line = game::Str (QBUILTINI(qb::sprintf, QSTR(74054, "%s clip %g/%g, reserve %g (%.1f magazines)"), E(p)->netname.bits (), E(t0)->wi_clip, size, reserve, ternary));
	// if(size <= 0)
	if (size <= 0.0f)
	{
		// return reserve == 0;
		return reserve == 0.0f;
	}
	// float full = p.weapon == WID_CHAINSAW ? p.weaponinst.wi_clip >= size - 1 : p.weaponinst.wi_clip == size;
	if (E(p)->weapon == 14.0f)
	{
		ternary_77504 = QI(E(E(p)->weaponinst)->wi_clip >= (size - 1.0f));
	}
	else
	{
		ternary_77504 = QI(E(E(p)->weaponinst)->wi_clip == size);
	}
	full = QF(ternary_77504);
	// return full && reserve >= 2 * size;
	t0 = QI(full != 0.0f);
	if (t0)
	{
		t0 = QI(reserve >= (2.0f * size));
	}
	return full && QF(t0);
}

// vr_armedgrunt_ammo_test.qc:116
void VR_AGAM_Expected (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Expected, 1);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float k, a1, ternary, a2, ternary_77504, total, t0;
	// for(k = 0; k < 8; k++) { vr_agam_e[k] = 0; }
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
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
	t0 = E(g_)->vr_ag_prop2.bits ();
	if (QI(t0))
	{
		t1 = E(g_)->vr_ag_wid2 > 0.0f;
	}
	if (t0 && t1)
	{
		t0 = qc::WeaponIdToAmmoId(E(g_)->vr_ag_wid2, E(g_)->vr_ag_wflags2);
		ternary_77504 = t0;
	}
	else
	{
		ternary_77504 = G->cVR_OffHand;
	}
	a2 = ternary_77504;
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
		frame.loop (2);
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
		frame.loop (2);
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
}

// vr_armedgrunt_ammo_test.qc:135
int VR_AGAM_Backpack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Backpack, 2);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	int e, t0;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.model == "progs/backpack.mdl" && e.vr_wp_state != VR_WP_WORN)
		t0 = QI(QCPP_SEQ(E(e)->model, QSTR(54033, "progs/backpack.mdl")));
		if (t0)
		{
			t1 = E(e)->vr_wp_state != G->TRUE_;
		}
		if (QF(t0) && t1)
		{
			// return e;
			return e;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return world;
	return G->world.ofs ();
}

// vr_armedgrunt_ammo_test.qc:150
void VR_AGAM_ClearBackpacks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_ClearBackpacks, 2);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	int e, n, t0;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity n = nextent(e);
		n = QBUILTINI(qb::nextent, e);
		// if(e.model == "progs/backpack.mdl" && e.vr_wp_state != VR_WP_WORN)
		t0 = QI(QCPP_SEQ(E(e)->model, QSTR(54033, "progs/backpack.mdl")));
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
}

// vr_armedgrunt_ammo_test.qc:164
void VR_AGAM_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Begin, 2);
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
}

// vr_armedgrunt_ammo_test.qc:173
void VR_AGAM_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Frame, 8);
	float t1 = F(77532); // (read before written on a path: the VM's slot)
	float t2 = F(87718); // (read before written on a path: the VM's slot)
	float agamPass, agamFail, code, c, dist, ternary, ternary_77508, ok, dwid, kept, ternary_77513, ternary_77514, hits, done, raw, dmg, ternary_77520, ternary_77521, k, same, none;
	int g_, pl, bt, line, p, ternary_77522, b, ternary_77527, got, ternary_77529, ternary_77530, t0;
	// entity g = vr_agam_g;
	g_ = G->vr_agam_g.ofs ();
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// pl.armorvalue = 0; // (its damage as dealt: no armour's share)
	Ent (pl).set (&qfields::armorvalue, 0.0f);
	// pl.armortype = 0;
	Ent (pl).set (&qfields::armortype, 0.0f);
	// if(vr_agam_org_set)
	if (G->vr_agam_org_set != 0.0f)
	{
		// setorigin(pl, vr_agam_org);
		QBUILTIN(qb::setorigin, pl, G->vr_agam_org);
		// pl.velocity = '0 0 0';
		Ent (pl).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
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
			qc::VR_Test_Nest(QSTR(74057, "agammo"), G->TRUE_);
			// vr_agam_nested = TRUE;
			G->vr_agam_nested = G->TRUE_;
		}
		// if(vr_test_pass + vr_test_fail == 0)
		if ((G->vr_test_pass + G->vr_test_fail) == 0.0f)
		{
			// cvar_set("vr_debug_sound_log", "2");
			QBUILTIN(qb::cvar_set, QSTR(74058, "vr_debug_sound_log"), QSTR(54925, "2"));
			// entity bt = find(world, classname, "func_button");
			bt = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54047, "func_button"));
			// while(bt)
			for (;;)
			{
				frame.loop (1);
				if (!bt) break;
				// bt.takedamage = DAMAGE_NO;
				Ent (bt).set (&qfields::takedamage, 0.0f);
				// bt = find(bt, classname, "func_button");
				bt = QBUILTINI(qb::find, bt, fld::classname, QSTR(54047, "func_button"));
			}
			// }
			// cvar_hget(cvarh_vr_agrunt_damage_scale), cvar_hget(cvarh_vr_agrunt_reserve), skill, VR_ADGun_Available()));
			t0 = QI(qbi::cvar_hget(G->cvarh_vr_agrunt_damage_scale));
			t1 = qbi::cvar_hget(G->cvarh_vr_agrunt_reserve);
			F(OFS_RETURN) = qc::VR_ADGun_Available();
			qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(74059, "start: vr_agrunt_damage_scale %g, vr_agrunt_reserve %g, skil..."), t0, t1, G->skill, F(OFS_RETURN))));
		}
		// if(vr_agam_i >= vr_agam_last)
		if (G->vr_agam_i >= G->vr_agam_last)
		{
			// cvar_set("vr_debug_sound_log", "0");
			QBUILTIN(qb::cvar_set, QSTR(74058, "vr_debug_sound_log"), QSTR(53525, "0"));
			// VR_Test_VerdictPart("done:");
			qc::VR_Test_VerdictPart(QSTR(72941, "done:"));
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
			QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
			// return;
			return;
		}
		// float code = VR_AGAM_Code(vr_agam_i);
		code = qc::VR_AGAM_Code(G->vr_agam_i);
		// if(code == 0)
		if (code == 0.0f)
		{
			// VR_AGAM_Print(sprintf("case %g %s: skipped (no Arcane Dimensions data)", vr_agam_i, vr_agam_name));
			qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(74060, "case %g %s: skipped (no Arcane Dimensions data)"), G->vr_agam_i, G->vr_agam_name)));
			// vr_agam_i = vr_agam_i + 1;
			G->vr_agam_i = G->vr_agam_i + 1.0f;
			// return;
			return;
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
				ternary_77508 = 360.0f;
			}
			else
			{
				ternary_77508 = 240.0f;
			}
			ternary = ternary_77508;
		}
		dist = ternary;
		// g = VR_AGT_Spawn(code, dist);
		g_ = qc::VR_AGT_Spawn(code, dist);
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// vr_agam_g = g;
		G->vr_agam_g = Ent (g_);
		// VR_AGAM_Print(sprintf("case %g %s", vr_agam_i, vr_agam_name));
		qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(74061, "case %g %s"), G->vr_agam_i, G->vr_agam_name)));
		// float ok = VR_AGAM_SpawnOk(g.vr_ag_prop, g.vr_ag_reserve);
		ok = qc::VR_AGAM_SpawnOk(QI(E(g_)->vr_ag_prop.bits ()), E(g_)->vr_ag_reserve);
		// string line = vr_agam_line;
		line = G->vr_agam_line.id ();
		// if(g.vr_ag_prop2)
		if (E(g_)->vr_ag_prop2)
		{
			// ok = (VR_AGAM_SpawnOk(g.vr_ag_prop2, g.vr_ag_reserve2) && ok);
			t0 = QI(qc::VR_AGAM_SpawnOk(QI(E(g_)->vr_ag_prop2.bits ()), E(g_)->vr_ag_reserve2));
			ok = QF(t0) && ok;
			// line = strcat(line, strcat("; left: ", vr_agam_line)); // (strcat takes two: a third was dropped)
			QBUILTIN(qb::strcat, QSTR(74062, "; left: "), G->vr_agam_line);
			line = QBUILTINI(qb::strcat, line, F(OFS_RETURN));
		}
		// VR_AGAM_Check(sprintf("%s spawn: %s:", vr_agam_name, line), ok);
		qc::VR_AGAM_Check(QI(QBUILTINF(qb::sprintf, QSTR(74063, "%s spawn: %s:"), G->vr_agam_name, line)), ok);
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
			qc::VR_AG_Disarm(g_, glm::vec3(1.0f, 0.0f, 0.0f), 150.0f, QSTR(54858, "the test"));
			// float kept = vr_agam_disarm_aid != AID_NONE ? VR_AmmoUtil_GetAmmoCountByAmmoId(g, vr_agam_disarm_aid) :
			if (G->vr_agam_disarm_aid != G->cVR_OffHand)
			{
				t0 = QI(qc::VR_AmmoUtil_GetAmmoCountByAmmoId(g_, G->vr_agam_disarm_aid));
				ternary_77513 = QF(t0);
				// (g.vr_ag_pocket_wid == dwid ? g.vr_ag_pocket_n : 0);
			}
			else
			{
				if (E(g_)->vr_ag_pocket_wid == dwid)
				{
					ternary_77514 = E(g_)->vr_ag_pocket_n;
				}
				else
				{
					ternary_77514 = 0.0f;
				}
				ternary_77513 = ternary_77514;
			}
			kept = ternary_77513;
			// vr_agam_disarmed, kept), kept == vr_agam_disarmed);
			QBUILTIN(qb::sprintf, QSTR(74064, "%s: knocked out of its hand, %g in reserve before, %g in its..."), G->vr_agam_name, G->vr_agam_disarmed, kept);
			t0 = QI(kept == G->vr_agam_disarmed);
			qc::VR_AGAM_Check(QI(F(OFS_RETURN)), QF(t0));
		}
		// vr_agam_reload = FALSE;
		G->vr_agam_reload = G->cVR_OffHand;
		// entity p = g.vr_ag_prop;
		p = E(g_)->vr_ag_prop.ofs ();
		// if(p && VR_AG_Class(p.weapon) != VR_AG_CLASS_MELEE && VR_AG_ClipOf(p.weapon, p.weaponinst) > 1 && g.vr_ag_reserve > 0)
		if (p)
		{
			t0 = QI(qc::VR_AG_Class(E(p)->weapon) != 1.0f);
		}
		t0 = QI(QF(p) && QF(t0));
		if (t0)
		{
			t1 = qc::VR_AG_ClipOf(E(p)->weapon, QI(E(p)->weaponinst.bits ())) > 1.0f;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(g_)->vr_ag_reserve > 0.0f;
		}
		if (QF(t0) && t1)
		{
			// p.weaponinst.wi_clip = 1;
			Ent (E(p)->weaponinst).set (&qfields::wi_clip, 1.0f);
			// vr_agam_reload = TRUE;
			G->vr_agam_reload = G->TRUE_;
		}
		// vr_agam_step = 1;
		G->vr_agam_step = 1.0f;
		// vr_agam_until = time + 0.6; // (as test 1's: it lands and stands first)
		G->vr_agam_until = G->time + 0.600000024f;
		// return;
		return;
	}
	// if(vr_agam_step == 1)
	if (G->vr_agam_step == 1.0f)
	{
		// if(time < vr_agam_until) { return; }
		if (G->time < G->vr_agam_until)
		{
			return;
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
		return;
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
			return;
		}
		// float raw = vr_agr_pl_raw - vr_agam_raw0;
		raw = G->vr_agr_pl_raw - G->vr_agam_raw0;
		// float dmg = vr_agr_pl_dmg - vr_agam_dmg0;
		dmg = G->vr_agr_pl_dmg - G->vr_agam_dmg0;
		// hits, hits > 0 ? raw / hits : 0, hits > 0 ? dmg / hits : 0), sprintf("%g shots, %g blows, %g reloads%s:",
		if (hits > 0.0f)
		{
			ternary_77520 = raw / hits;
		}
		else
		{
			ternary_77520 = 0.0f;
		}
		if (hits > 0.0f)
		{
			ternary_77521 = dmg / hits;
		}
		else
		{
			ternary_77521 = 0.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(74065, "%s damage: %g hits, %.2f a hit before the armed scale, %.2f ..."), G->vr_agam_name, hits, ternary_77520, ternary_77521);
		// g.vr_ag_total_shots, g.vr_ag_strikes, g.vr_ag_reloads, done ? "" : " (timed out)")),
		t1 = F(OFS_RETURN);
		if (done != 0.0f)
		{
			ternary_77522 = QSTR(53425, "");
		}
		else
		{
			ternary_77522 = QSTR(61011, " (timed out)");
		}
		QBUILTIN(qb::sprintf, QSTR(74066, "%g shots, %g blows, %g reloads%s:"), E(g_)->vr_ag_total_shots, E(g_)->vr_ag_strikes, E(g_)->vr_ag_reloads, ternary_77522);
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
		qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(74067, "%s killed: health %g, %s, model %s"), G->vr_agam_name, E(g_)->health, E(g_)->classname.bits (), E(g_)->model.bits ())));
		// vr_agam_step = 3;
		G->vr_agam_step = 3.0f;
		// vr_agam_until = time;
		G->vr_agam_until = G->time;
		// return;
		return;
	}
	// if(g && g.health > 0 && g.classname == "monster_army" && time < vr_agam_until + 3)
	if (g_)
	{
		t0 = QI(E(g_)->health > 0.0f);
	}
	t0 = QI(QF(g_) && QF(t0));
	if (t0)
	{
		t1 = QCPP_SEQ(E(g_)->classname, QSTR(53651, "monster_army"));
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = G->time < (G->vr_agam_until + 3.0f);
	}
	if (QF(t0) && t1)
	{
		// vr_agam_name, g.health, g.takedamage, g.vr_knockdown, g.vr_ar_type, g.vr_ar_mask, vr_ar_last_save));
		qc::VR_AGAM_Print(QI(QBUILTINF(qb::sprintf, QSTR(74068, "%s still alive after the blow: health %g, takedamage %g, kno..."), G->vr_agam_name, E(g_)->health, E(g_)->takedamage, E(g_)->vr_knockdown, E(g_)->vr_ar_type, E(g_)->vr_ar_mask, G->vr_ar_last_save)));
		// T_Damage(g, pl, pl, 5000);
		qc::T_Damage(g_, pl, pl, 5000.0f);
		// return;
		return;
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
		return;
	}
	// float same = b != world;
	same = b != G->world.ofs ();
	// for(k = 1; k < 8; k++)
	k = 1.0f;
	for (;;)
	{
		frame.loop (2);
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
		ternary_77527 = QI(QCPP_ENOT(b));
	}
	else
	{
		ternary_77527 = QI(same);
	}
	same = QF(ternary_77527);
	// string got = b ? sprintf("backpack %g %g %g %g (+%g %g %g)", b.ammo_shells, b.ammo_nails, b.ammo_rockets,
	if (b)
	{
		// b.ammo_cells, b.ammo_lava_nails, b.ammo_multi_rockets, b.ammo_plasma) : "no backpack";
		t0 = QI(QBUILTINF(qb::sprintf, QSTR(74069, "backpack %g %g %g %g (+%g %g %g)"), E(b)->ammo_shells, E(b)->ammo_nails, E(b)->ammo_rockets, E(b)->ammo_cells, E(b)->ammo_lava_nails, E(b)->ammo_multi_rockets, E(b)->ammo_plasma));
		ternary_77529 = t0;
	}
	else
	{
		ternary_77529 = QSTR(74070, "no backpack");
	}
	got = ternary_77529;
	// VR_AGAM_Check(strcat(sprintf("%s loot: %s, ", vr_agam_name, got), sprintf(none ? "expected none (%g %g %g %g +%g %g %g not dropped):" : "expected %g %g %g %g (+
	QBUILTIN(qb::sprintf, QSTR(74071, "%s loot: %s, "), G->vr_agam_name, got);
	t1 = F(OFS_RETURN);
	if (none != 0.0f)
	{
		ternary_77530 = QSTR(74072, "expected none (%g %g %g %g +%g %g %g not dropped):");
	}
	else
	{
		ternary_77530 = QSTR(74073, "expected %g %g %g %g (+%g %g %g):");
		// vr_agam_e[1], vr_agam_e[2], vr_agam_e[3], vr_agam_e[4], vr_agam_e[5], vr_agam_e[6], vr_agam_e[7])), same);
	}
	QBUILTIN(qb::sprintf, ternary_77530, G->vr_agam_e[1], G->vr_agam_e[2], G->vr_agam_e[3], G->vr_agam_e[4], G->vr_agam_e[5], G->vr_agam_e[6], G->vr_agam_e[7]);
	qc::VR_AGAM_Check(QI(QBUILTINF(qb::strcat, t1, F(OFS_RETURN))), same);
	// VR_AGAM_Print("case end");
	qc::VR_AGAM_Print(QSTR(74074, "case end"));
	// vr_agam_i = vr_agam_i + 1;
	G->vr_agam_i = G->vr_agam_i + 1.0f;
	// vr_agam_step = 0;
	G->vr_agam_step = 0.0f;
	// };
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
