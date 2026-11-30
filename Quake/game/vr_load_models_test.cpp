// vr_load_models_test.cpp -- the game code of QuakeC's vr_load_models_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/honey.h"
#include "decls/vr_ad.h"
#include "decls/vr_wpnholster.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int wi_adup = 716;
constexpr int weaponmodel = 51;
constexpr int weaponmodel2 = 126;
constexpr int holsterweapon0 = 141;
constexpr int holsterweaponflags0 = 153;
constexpr int holsterweaponinst0 = 131;
constexpr int holsterweaponmodel0 = 147;
constexpr int holsterweapon1 = 142;
constexpr int holsterweaponflags1 = 154;
constexpr int holsterweaponinst1 = 132;
constexpr int holsterweaponmodel1 = 148;
constexpr int holsterweapon2 = 143;
constexpr int holsterweaponflags2 = 155;
constexpr int holsterweaponinst2 = 133;
constexpr int holsterweaponmodel2 = 149;
constexpr int holsterweapon3 = 144;
constexpr int holsterweaponflags3 = 156;
constexpr int holsterweaponinst3 = 134;
constexpr int holsterweaponmodel3 = 150;
constexpr int holsterweapon4 = 145;
constexpr int holsterweaponflags4 = 157;
constexpr int holsterweaponinst4 = 135;
constexpr int holsterweaponmodel4 = 151;
constexpr int holsterweapon5 = 146;
constexpr int holsterweaponflags5 = 158;
constexpr int holsterweaponinst5 = 136;
constexpr int holsterweaponmodel5 = 152;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int strlen = 60;
constexpr int str2chr = 63;
constexpr int substring = 62;
constexpr int fileexists = 301;
constexpr int sprintf = 65;
constexpr int precache_model = 19;
constexpr int find = 17;
constexpr int localcmd = 39;
} // namespace qb
} // namespace

namespace qc
{

// vr_load_models_test.qc:24
float VR_LMTest_Installed (int m)
{
	QCPP_ENTERF(19721, 2);
	float n, i;
	bool t0;
	// if(m == "")
	if (QCPP_SEQ(m, QSTR(53425, "")))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// float n = strlen(m);
	n = QBUILTINF(qb::strlen, m);
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// if(str2chr(m, i) == 35) // '#'
		t0 = QBUILTINF(qb::str2chr, m, i) == 35.0f;
		if (t0)
		{
			// return fileexists(substring(m, 0, i));
			return QRET(QBUILTINF(qb::fileexists, QBUILTINF(qb::substring, m, 0.0f, i)));
		}
		// }
		i = i + 1.0f;
	}
	// return fileexists(m);
	return QRET(QBUILTINF(qb::fileexists, m));
}

// vr_load_models_test.qc:43
float VR_LMTest_Canon (float k)
{
	QCPP_ENTERF(19722, 4);
	float row, t0;
	bool t1;
	// vr_lm_flags = 0;
	G->vr_lm_flags = 0.0f;
	// vr_lm_up = 0;
	G->vr_lm_up = 0.0f;
	// if(k < WID_LAST)
	if (k < 31.0f)
	{
		// vr_lm_wid = k + 1;
		G->vr_lm_wid = k + 1.0f;
		// if(vr_lm_wid == WID_ADELIMINATOR)
		if (G->vr_lm_wid == 24.0f)
		{
			// return FALSE; // (gone: an older save's, the centurion's)
			return QRET(0.0f);
		}
		// if(VR_IsADGun(vr_lm_wid) && !VR_ADGun_Available())
		t0 = qc::VR_IsADGun(G->vr_lm_wid);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = !qc::VR_ADGun_Available();
		}
		if (t0 && t1)
		{
			// return FALSE;
			return QRET(0.0f);
		}
		// return VR_LMTest_Installed(WeaponIdToModel(vr_lm_wid, 0));
		return QRET(qc::VR_LMTest_Installed(QI(QF(qc::WeaponIdToModel(G->vr_lm_wid, 0.0f)))));
	}
	// if(k < WID_LAST + VR_ADMELEE_LAST)
	if (k < 42.0f)
	{
		// if(!vr_ad_data)
		if (!QI(G->vr_ad_data))
		{
			// return FALSE;
			return QRET(0.0f);
		}
		// vr_lm_wid = WID_SWORD;
		G->vr_lm_wid = 13.0f;
		// vr_lm_flags = VR_ADMelee_Flags(k - WID_LAST + 1);
		G->vr_lm_flags = qc::VR_ADMelee_Flags((k - 31.0f) + 1.0f);
		// return VR_LMTest_Installed(WeaponIdToModel(vr_lm_wid, vr_lm_flags));
		return QRET(qc::VR_LMTest_Installed(QI(QF(qc::WeaponIdToModel(G->vr_lm_wid, G->vr_lm_flags)))));
	}
	// float row = k - WID_LAST - VR_ADMELEE_LAST;
	row = (k - 31.0f) - G->IID_WETSUIT_;
	// if(!vr_ad_data || row >= AD_UPGRADES_N)
	if ((!G->vr_ad_data) || (row >= 3.0f))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// vr_lm_wid = AD_UPGRADES[row].wid;
	G->vr_lm_wid = (qc::ArrayGet_AD_UPGRADES(row * 7.0f), F(OFS_RETURN));
	// vr_lm_up = AD_UPGRADES[row].upgrade;
	G->vr_lm_up = (qc::ArrayGet_AD_UPGRADES((row * 7.0f) + 1.0f), F(OFS_RETURN));
	// return VR_LMTest_Installed(AD_UPGRADES[row].vrmodel);
	return QRET(qc::VR_LMTest_Installed(QI((qc::ArrayGet_AD_UPGRADES((row * 7.0f) + 2.0f), F(OFS_RETURN)))));
}

// vr_load_models_test.qc:80
float VR_LMTest_Count ()
{
	QCPP_ENTERF(19723, 2);
	float n, k;
	// float n = 0;
	n = 0.0f;
	// for(float k = 0; k < VR_LM_CANON; k++)
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(k < 45.0f)) break;
		// n += VR_LMTest_Canon(k);
		n = n + qc::VR_LMTest_Canon(k);
		// }
		k = k + 1.0f;
	}
	// return n;
	return QRET(n);
}

// vr_load_models_test.qc:91
void VR_LMTest_Item (float i)
{
	QCPP_ENTERF(19724, 2);
	float seen, k;
	bool t0;
	// float seen = 0;
	seen = 0.0f;
	// for(float k = 0; k < VR_LM_CANON; k++)
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(k < 45.0f)) break;
		// if(VR_LMTest_Canon(k))
		t0 = qc::VR_LMTest_Canon(k) != 0.0f;
		if (t0)
		{
			// if(seen == i)
			if (seen == i)
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// seen++;
			seen = seen + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_load_models_test.qc:107
int VR_LMTest_ItemName ()
{
	QCPP_ENTERF(19725, 3);
	int s;
	// string s = sprintf("%g", vr_lm_wid);
	s = QBUILTINI(qb::sprintf, QSTR(54991, "%g"), G->vr_lm_wid);
	// if(vr_lm_flags) s = sprintf("%s/kind %g", s, VR_ADMelee_Kind(vr_lm_flags));
	if (G->vr_lm_flags != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_ADMelee_Kind(G->vr_lm_flags);
		s = QBUILTINI(qb::sprintf, QSTR(70876, "%s/kind %g"), s, F(OFS_RETURN));
	}
	// if(vr_lm_up) s = sprintf("%s/upgrade %g", s, vr_lm_up);
	if (G->vr_lm_up != 0.0f)
	{
		s = QBUILTINI(qb::sprintf, QSTR(70877, "%s/upgrade %g"), s, G->vr_lm_up);
	}
	// return s;
	return QRET(s);
}

// vr_load_models_test.qc:116
int VR_LMTest_ItemModel ()
{
	QCPP_ENTERF(19726, 2);
	float t0;
	int ternary;
	// return vr_lm_up ? AD_VRModelName(vr_lm_wid) : WeaponIdToModel(vr_lm_wid, vr_lm_flags);
	if (G->vr_lm_up != 0.0f)
	{
		t0 = QF(qc::AD_VRModelName(G->vr_lm_wid));
		ternary = QI(t0);
		return QRET(ternary);
	}
	ternary = qc::WeaponIdToModel(G->vr_lm_wid, G->vr_lm_flags);
	return QRET(ternary);
}

// vr_load_models_test.qc:123
void VR_LMTest_Put (int p, float s)
{
	QCPP_ENTERF(19727, 2);
	float clip, hand, ternary;
	int m, inst;
	// VR_ADGun_Placed(vr_lm_wid);
	qc::VR_ADGun_Placed(G->vr_lm_wid);
	// VR_ADMelee_Placed(vr_lm_wid, vr_lm_flags);
	qc::VR_ADMelee_Placed(G->vr_lm_wid, G->vr_lm_flags);
	// VR_WeaponUtil_EntAddWeapon(p, vr_lm_wid);
	qc::VR_WeaponUtil_EntAddWeapon(p, G->vr_lm_wid);
	// float clip = WeaponIdToBaseClipSize(vr_lm_wid);
	clip = qc::WeaponIdToBaseClipSize(G->vr_lm_wid);
	// string m = WeaponIdToModel(vr_lm_wid, vr_lm_flags);
	m = qc::WeaponIdToModel(G->vr_lm_wid, G->vr_lm_flags);
	// precache_model(m);
	QBUILTIN(qb::precache_model, m);
	// if(s < 2)
	if (s < 2.0f)
	{
		// float hand = s == 0 ? cVR_MainHand : cVR_OffHand;
		if (s == 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// VRGiveEntWeapon(p, hand, vr_lm_wid, vr_lm_flags, clip);
		qc::VRGiveEntWeapon(p, hand, G->vr_lm_wid, G->vr_lm_flags, clip);
		// VRGetEntWeaponInst(p, hand).wi_adup = vr_lm_up;
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, hand);
		QSETF(I(OFS_RETURN), fld::wi_adup, 638422, G->vr_lm_up);
		// VR_Scene_HoldGiven(p, hand); // (held, its grip unpressed: the mock's hands grip nothing)
		qc::VR_Scene_HoldGiven(p, hand);
		// if(hand == cVR_MainHand) p.weaponmodel = m; else p.weaponmodel2 = m;
		if (hand == G->TRUE_)
		{
			QSETI(p, fld::weaponmodel, 638429, m);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(hand == cVR_MainHand) p.weaponmodel = m; else p.weaponmodel2 = m;
		QSETI(p, fld::weaponmodel2, 638432, m);
		// return;
		QCPP_LEAVE(); return;
	}
	// entity inst = WeaponInst_New(clip);
	inst = qc::WeaponInst_New(clip);
	// inst.wi_adup = vr_lm_up;
	QSETF(inst, fld::wi_adup, 638438, G->vr_lm_up);
	// if(s == 2) { p.holsterweapon0 = vr_lm_wid; p.holsterweaponflags0 = vr_lm_flags; p.holsterweaponinst0 = inst; p.holsterweaponmodel0 = m; }
	if (s == 2.0f)
	{
		QSETF(p, fld::holsterweapon0, 638442, G->vr_lm_wid);
		QSETF(p, fld::holsterweaponflags0, 638444, G->vr_lm_flags);
		QSETI(p, fld::holsterweaponinst0, 638446, inst);
		QSETI(p, fld::holsterweaponmodel0, 638448, m);
	}
	// if(s == 3) { p.holsterweapon1 = vr_lm_wid; p.holsterweaponflags1 = vr_lm_flags; p.holsterweaponinst1 = inst; p.holsterweaponmodel1 = m; }
	if (s == 3.0f)
	{
		QSETF(p, fld::holsterweapon1, 638452, G->vr_lm_wid);
		QSETF(p, fld::holsterweaponflags1, 638454, G->vr_lm_flags);
		QSETI(p, fld::holsterweaponinst1, 638456, inst);
		QSETI(p, fld::holsterweaponmodel1, 638458, m);
	}
	// if(s == 4) { p.holsterweapon2 = vr_lm_wid; p.holsterweaponflags2 = vr_lm_flags; p.holsterweaponinst2 = inst; p.holsterweaponmodel2 = m; }
	if (s == 4.0f)
	{
		QSETF(p, fld::holsterweapon2, 638462, G->vr_lm_wid);
		QSETF(p, fld::holsterweaponflags2, 638464, G->vr_lm_flags);
		QSETI(p, fld::holsterweaponinst2, 638466, inst);
		QSETI(p, fld::holsterweaponmodel2, 638468, m);
	}
	// if(s == 5) { p.holsterweapon3 = vr_lm_wid; p.holsterweaponflags3 = vr_lm_flags; p.holsterweaponinst3 = inst; p.holsterweaponmodel3 = m; }
	if (s == 5.0f)
	{
		QSETF(p, fld::holsterweapon3, 638472, G->vr_lm_wid);
		QSETF(p, fld::holsterweaponflags3, 638474, G->vr_lm_flags);
		QSETI(p, fld::holsterweaponinst3, 638476, inst);
		QSETI(p, fld::holsterweaponmodel3, 638478, m);
	}
	// if(s == 6) { p.holsterweapon4 = vr_lm_wid; p.holsterweaponflags4 = vr_lm_flags; p.holsterweaponinst4 = inst; p.holsterweaponmodel4 = m; }
	if (s == 6.0f)
	{
		QSETF(p, fld::holsterweapon4, 638482, G->vr_lm_wid);
		QSETF(p, fld::holsterweaponflags4, 638484, G->vr_lm_flags);
		QSETI(p, fld::holsterweaponinst4, 638486, inst);
		QSETI(p, fld::holsterweaponmodel4, 638488, m);
	}
	// if(s == 7) { p.holsterweapon5 = vr_lm_wid; p.holsterweaponflags5 = vr_lm_flags; p.holsterweaponinst5 = inst; p.holsterweaponmodel5 = m; }
	if (s == 7.0f)
	{
		QSETF(p, fld::holsterweapon5, 638492, G->vr_lm_wid);
		QSETF(p, fld::holsterweaponflags5, 638494, G->vr_lm_flags);
		QSETI(p, fld::holsterweaponinst5, 638496, inst);
		QSETI(p, fld::holsterweaponmodel5, 638498, m);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_load_models_test.qc:153
void VR_LMTest_Slot (int p, float s)
{
	QCPP_ENTERF(19728, 2);
	// if(s == 0) { vr_lm_got_wid = p.weapon; vr_lm_got_model = p.weaponmodel; }
	if (s == 0.0f)
	{
		G->vr_lm_got_wid = E(p)->weapon;
		G->vr_lm_got_model = E(p)->weaponmodel;
	}
	// if(s == 1) { vr_lm_got_wid = p.weapon2; vr_lm_got_model = p.weaponmodel2; }
	if (s == 1.0f)
	{
		G->vr_lm_got_wid = E(p)->weapon2;
		G->vr_lm_got_model = E(p)->weaponmodel2;
	}
	// if(s == 2) { vr_lm_got_wid = p.holsterweapon0; vr_lm_got_model = p.holsterweaponmodel0; }
	if (s == 2.0f)
	{
		G->vr_lm_got_wid = E(p)->holsterweapon0;
		G->vr_lm_got_model = E(p)->holsterweaponmodel0;
	}
	// if(s == 3) { vr_lm_got_wid = p.holsterweapon1; vr_lm_got_model = p.holsterweaponmodel1; }
	if (s == 3.0f)
	{
		G->vr_lm_got_wid = E(p)->holsterweapon1;
		G->vr_lm_got_model = E(p)->holsterweaponmodel1;
	}
	// if(s == 4) { vr_lm_got_wid = p.holsterweapon2; vr_lm_got_model = p.holsterweaponmodel2; }
	if (s == 4.0f)
	{
		G->vr_lm_got_wid = E(p)->holsterweapon2;
		G->vr_lm_got_model = E(p)->holsterweaponmodel2;
	}
	// if(s == 5) { vr_lm_got_wid = p.holsterweapon3; vr_lm_got_model = p.holsterweaponmodel3; }
	if (s == 5.0f)
	{
		G->vr_lm_got_wid = E(p)->holsterweapon3;
		G->vr_lm_got_model = E(p)->holsterweaponmodel3;
	}
	// if(s == 6) { vr_lm_got_wid = p.holsterweapon4; vr_lm_got_model = p.holsterweaponmodel4; }
	if (s == 6.0f)
	{
		G->vr_lm_got_wid = E(p)->holsterweapon4;
		G->vr_lm_got_model = E(p)->holsterweaponmodel4;
	}
	// if(s == 7) { vr_lm_got_wid = p.holsterweapon5; vr_lm_got_model = p.holsterweaponmodel5; }
	if (s == 7.0f)
	{
		G->vr_lm_got_wid = E(p)->holsterweapon5;
		G->vr_lm_got_model = E(p)->holsterweaponmodel5;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_load_models_test.qc:166
void VR_LMTest_SetBatch (int p, float b)
{
	QCPP_ENTERF(19729, 1);
	float s;
	// for(float s = 0; s < VR_LM_SLOTS; s++)
	s = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(s < 8.0f)) break;
		// VR_LMTest_Item(mod(b + s, vr_lm_n));
		qc::VR_LMTest_Item(qc::mod(b + s, G->vr_lm_n));
		// VR_LMTest_Put(p, s);
		qc::VR_LMTest_Put(p, s);
		// }
		s = s + 1.0f;
	}
	// AD_SyncWeaponModels(p); // (the upgraded ones drawn as themselves: their "#vr" models made and precached)
	qc::AD_SyncWeaponModels(p);
	// };
	QCPP_LEAVE(); return;
}

// vr_load_models_test.qc:176
void VR_LMTest_CheckBatch (int p, float b)
{
	QCPP_ENTERF(19730, 1);
	float s, ok;
	int want;
	// for(float s = 0; s < VR_LM_SLOTS; s++)
	s = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(s < 8.0f)) break;
		// VR_LMTest_Item(mod(b + s, vr_lm_n));
		qc::VR_LMTest_Item(qc::mod(b + s, G->vr_lm_n));
		// VR_LMTest_Slot(p, s);
		qc::VR_LMTest_Slot(p, s);
		// string want = VR_LMTest_ItemModel();
		want = qc::VR_LMTest_ItemModel();
		// float ok = vr_lm_got_wid == vr_lm_wid && vr_lm_got_model == want;
		ok = (G->vr_lm_got_wid == G->vr_lm_wid) && QCPP_SEQ(G->vr_lm_got_model, want);
		// if(!ok)
		if (!QI(ok))
		{
			// b, s, VR_LMTest_ItemName(), want, vr_lm_got_wid, vr_lm_got_model));
			I(OFS_RETURN) = qc::VR_LMTest_ItemName();
			QBUILTIN(qb::sprintf, QSTR(70878, "batch %g slot %g: weapon %s, model %s after the load (got we..."), b, s, F(OFS_RETURN), want, G->vr_lm_got_wid, G->vr_lm_got_model);
			qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// else
			// vr_test_pass++;
		}
		else
		{
			G->vr_test_pass = G->vr_test_pass + 1.0f;
			// }
		}
		s = s + 1.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_load_models_test.qc:197
void VR_LMTest_Start ()
{
	QCPP_ENTERF(19731, 3);
	float i;
	int names;
	// VR_Test_BeginFlags("loadmodels", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(70879, "loadmodels"), G->TRUE_);
	// vr_lm_n = VR_LMTest_Count();
	G->vr_lm_n = qc::VR_LMTest_Count();
	// string names = "";
	names = QSTR(53425, "");
	// for(float i = 0; i < vr_lm_n; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < G->vr_lm_n)) break;
		// VR_LMTest_Item(i);
		qc::VR_LMTest_Item(i);
		// names = sprintf("%s %s", names, VR_LMTest_ItemName());
		I(OFS_RETURN) = qc::VR_LMTest_ItemName();
		names = QBUILTINI(qb::sprintf, QSTR(56300, "%s %s"), names, F(OFS_RETURN));
		// }
		i = i + 1.0f;
	}
	// VR_Test_Print(sprintf("loadmodels: %g weapons (id/AD melee kind/AD upgrade):%s\n", vr_lm_n, names));
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(70880, "loadmodels: %g weapons (id/AD melee kind/AD upgrade):%s\n"), G->vr_lm_n, names)));
	// if(vr_lm_n < VR_LM_SLOTS)
	if (G->vr_lm_n < 8.0f)
	{
		// VR_Test_Check(FALSE, "fewer weapons than slots");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(70881, "fewer weapons than slots"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_lm_active = TRUE;
	G->vr_lm_active = G->TRUE_;
	// vr_lm_batch = -1;
	G->vr_lm_batch = -1.0f;
	// vr_lm_wait = FALSE;
	G->vr_lm_wait = G->cVR_OffHand;
	// vr_lm_frames = 0;
	G->vr_lm_frames = 0.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_load_models_test.qc:221
void VR_LMTest_Frame ()
{
	QCPP_ENTERF(19732, 3);
	int p;
	// if(!vr_lm_active || vr_lm_wait)
	if ((!G->vr_lm_active) || G->vr_lm_wait)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world)
	if (p == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_lm_frames++;
	G->vr_lm_frames = G->vr_lm_frames + 1.0f;
	// if(vr_lm_frames < 3) // (the load's first frames: every hand's and holster's model sent by its index)
	if (G->vr_lm_frames < 3.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_lm_frames = 0;
	G->vr_lm_frames = 0.0f;
	// if(vr_lm_batch >= 0)
	if (G->vr_lm_batch >= 0.0f)
	{
		// VR_LMTest_CheckBatch(p, vr_lm_batch);
		qc::VR_LMTest_CheckBatch(p, G->vr_lm_batch);
	}
	// vr_lm_batch++;
	G->vr_lm_batch = G->vr_lm_batch + 1.0f;
	// if(vr_lm_batch >= vr_lm_n)
	if (G->vr_lm_batch >= G->vr_lm_n)
	{
		// vr_lm_active = FALSE;
		G->vr_lm_active = G->cVR_OffHand;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_LMTest_SetBatch(p, vr_lm_batch);
	qc::VR_LMTest_SetBatch(p, G->vr_lm_batch);
	// vr_lm_wait = TRUE;
	G->vr_lm_wait = G->TRUE_;
	// localcmd("save qvr_loadmodels\nload qvr_loadmodels\n");
	QBUILTIN(qb::localcmd, QSTR(70882, "save qvr_loadmodels\nload qvr_loadmodels\n"));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_LMTest_Installed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_LMTest_Installed (I(OFS_PARM0));
}
void VR_LMTest_Canon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_LMTest_Canon (F(OFS_PARM0));
}
void VR_LMTest_Count ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_LMTest_Count ();
}
void VR_LMTest_Item ()
{
	float *const qg = qcvm->globals;
	qc::VR_LMTest_Item (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_LMTest_ItemName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_LMTest_ItemName ();
}
void VR_LMTest_ItemModel ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_LMTest_ItemModel ();
}
void VR_LMTest_Put ()
{
	float *const qg = qcvm->globals;
	qc::VR_LMTest_Put (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_LMTest_Slot ()
{
	float *const qg = qcvm->globals;
	qc::VR_LMTest_Slot (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_LMTest_SetBatch ()
{
	float *const qg = qcvm->globals;
	qc::VR_LMTest_SetBatch (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_LMTest_CheckBatch ()
{
	float *const qg = qcvm->globals;
	qc::VR_LMTest_CheckBatch (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_LMTest_Start ()
{
	float *const qg = qcvm->globals;
	qc::VR_LMTest_Start ();
	QCPP_DONEG();
}
void VR_LMTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_LMTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
