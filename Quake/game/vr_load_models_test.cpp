// vr_load_models_test.cpp -- the game code of QuakeC's vr_load_models_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/honey.h"
#include "decls/vr_ad.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_load_models_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int AD_UPGRADES_ = 35867;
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
constexpr int VR_LMTest_Installed = 19721;
constexpr int VR_LMTest_Canon = 19722;
constexpr int VR_LMTest_Count = 19723;
constexpr int VR_LMTest_Item = 19724;
constexpr int VR_LMTest_ItemName = 19725;
constexpr int VR_LMTest_ItemModel = 19726;
constexpr int VR_LMTest_Put = 19727;
constexpr int VR_LMTest_Slot = 19728;
constexpr int VR_LMTest_SetBatch = 19729;
constexpr int VR_LMTest_CheckBatch = 19730;
constexpr int VR_LMTest_Start = 19731;
constexpr int VR_LMTest_Frame = 19732;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm batch_g_slot_g_weapon_s {70878}; // "batch %g slot %g: weapon %s, model %s after the load (got..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fewer_weapons_than_slots {70881}; // "fewer weapons than slots"
constexpr game::StrImm g {54991}; // "%g"
constexpr game::StrImm loadmodels {70879}; // "loadmodels"
constexpr game::StrImm loadmodels_g_weapons_id_ad_melee {70880}; // "loadmodels: %g weapons (id/AD melee kind/AD upgrade):%s\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_kind_g {70876}; // "%s/kind %g"
constexpr game::StrImm s_s {56300}; // "%s %s"
constexpr game::StrImm s_upgrade_g {70877}; // "%s/upgrade %g"
constexpr game::StrImm save_qvr_loadmodels_nl_load_qvr {70882}; // "save qvr_loadmodels\nload qvr_loadmodels\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_load_models_test.qc:24
float VR_LMTest_Installed (Str m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Installed);
	float n, i;
	bool t0;
	// if(m == "")
	if (QCPP_SEQ (m, qstr::empty))
	{
		// return FALSE;
		return 0.0f;
	}
	// float n = strlen(m);
	n = bi::strlen (m);
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// if(str2chr(m, i) == 35) // '#'
		t0 = bi::str2chr (m, i) == 35.0f;
		if (t0)
		{
			// return fileexists(substring(m, 0, i));
			return bi::fileexists (bi::substring (m, 0.0f, i));
		}
		// }
		i = i + 1.0f;
	}
	// return fileexists(m);
	return bi::fileexists (m);
}

// vr_load_models_test.qc:43
float VR_LMTest_Canon (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Canon);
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
			return 0.0f;
		}
		// if(VR_IsADGun(vr_lm_wid) && !VR_ADGun_Available())
		t0 = qc::VR_IsADGun (G->vr_lm_wid);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = !qc::VR_ADGun_Available ();
		}
		if (t0 && t1)
		{
			// return FALSE;
			return 0.0f;
		}
		// return VR_LMTest_Installed(WeaponIdToModel(vr_lm_wid, 0));
		return qc::VR_LMTest_Installed (Str (QI (qc::WeaponIdToModel (G->vr_lm_wid, 0.0f).bits ())));
	}
	// if(k < WID_LAST + VR_ADMELEE_LAST)
	if (k < 42.0f)
	{
		// if(!vr_ad_data)
		if (!QI (G->vr_ad_data))
		{
			// return FALSE;
			return 0.0f;
		}
		// vr_lm_wid = WID_SWORD;
		G->vr_lm_wid = 13.0f;
		// vr_lm_flags = VR_ADMelee_Flags(k - WID_LAST + 1);
		G->vr_lm_flags = qc::VR_ADMelee_Flags ((k - 31.0f) + 1.0f);
		// return VR_LMTest_Installed(WeaponIdToModel(vr_lm_wid, vr_lm_flags));
		return qc::VR_LMTest_Installed (Str (QI (qc::WeaponIdToModel (G->vr_lm_wid, G->vr_lm_flags).bits ())));
	}
	// float row = k - WID_LAST - VR_ADMELEE_LAST;
	row = (k - 31.0f) - G->IID_WETSUIT_;
	// if(!vr_ad_data || row >= AD_UPGRADES_N)
	if ((!G->vr_ad_data) || (row >= 3.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_lm_wid = AD_UPGRADES[row].wid;
	G->vr_lm_wid = F (g::AD_UPGRADES_ + game::arrayIndex (row * 7.0f, 21));
	// vr_lm_up = AD_UPGRADES[row].upgrade;
	G->vr_lm_up = F (g::AD_UPGRADES_ + game::arrayIndex ((row * 7.0f) + 1.0f, 21));
	// return VR_LMTest_Installed(AD_UPGRADES[row].vrmodel);
	return qc::VR_LMTest_Installed (Str (QI (F (g::AD_UPGRADES_ + game::arrayIndex ((row * 7.0f) + 2.0f, 21)))));
}

// vr_load_models_test.qc:80
float VR_LMTest_Count ()
{
	const FnFrame frame (fnum::VR_LMTest_Count);
	float n, k;
	// float n = 0;
	n = 0.0f;
	// for(float k = 0; k < VR_LM_CANON; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 45.0f))
			break;
		// n += VR_LMTest_Canon(k);
		n = n + qc::VR_LMTest_Canon (k);
		// }
		k = k + 1.0f;
	}
	// return n;
	return n;
}

// vr_load_models_test.qc:91
void VR_LMTest_Item (float i)
{
	const FnFrame frame (fnum::VR_LMTest_Item);
	float seen, k;
	bool t0;
	// float seen = 0;
	seen = 0.0f;
	// for(float k = 0; k < VR_LM_CANON; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 45.0f))
			break;
		// if(VR_LMTest_Canon(k))
		t0 = qc::VR_LMTest_Canon (k) != 0.0f;
		if (t0)
		{
			// if(seen == i)
			if (seen == i)
			{
				// return;
				return;
			}
			// seen++;
			seen = seen + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// };
}

// vr_load_models_test.qc:107
Str VR_LMTest_ItemName ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_ItemName);
	int s;
	// string s = sprintf("%g", vr_lm_wid);
	s = bi::sprintf (qstr::g, G->vr_lm_wid).id ();
	// if(vr_lm_flags) s = sprintf("%s/kind %g", s, VR_ADMelee_Kind(vr_lm_flags));
	if (G->vr_lm_flags != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_ADMelee_Kind (G->vr_lm_flags);
		s = bi::sprintf (qstr::s_kind_g, s, F (OFS_RETURN)).id ();
	}
	// if(vr_lm_up) s = sprintf("%s/upgrade %g", s, vr_lm_up);
	if (G->vr_lm_up != 0.0f)
	{
		s = bi::sprintf (qstr::s_upgrade_g, s, G->vr_lm_up).id ();
	}
	// return s;
	return Str (s);
}

// vr_load_models_test.qc:116
Str VR_LMTest_ItemModel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_ItemModel);
	float t0;
	int ternary;
	// return vr_lm_up ? AD_VRModelName(vr_lm_wid) : WeaponIdToModel(vr_lm_wid, vr_lm_flags);
	if (G->vr_lm_up != 0.0f)
	{
		t0 = qc::AD_VRModelName (G->vr_lm_wid).bits ();
		ternary = QI (t0);
		return Str (ternary);
	}
	ternary = qc::WeaponIdToModel (G->vr_lm_wid, G->vr_lm_flags).id ();
	return Str (ternary);
}

// vr_load_models_test.qc:123
void VR_LMTest_Put (Ent p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Put);
	float clip, hand, ternary;
	int m, inst;
	// VR_ADGun_Placed(vr_lm_wid);
	qc::VR_ADGun_Placed (G->vr_lm_wid);
	// VR_ADMelee_Placed(vr_lm_wid, vr_lm_flags);
	qc::VR_ADMelee_Placed (G->vr_lm_wid, G->vr_lm_flags);
	// VR_WeaponUtil_EntAddWeapon(p, vr_lm_wid);
	qc::VR_WeaponUtil_EntAddWeapon (p, G->vr_lm_wid);
	// float clip = WeaponIdToBaseClipSize(vr_lm_wid);
	clip = qc::WeaponIdToBaseClipSize (G->vr_lm_wid);
	// string m = WeaponIdToModel(vr_lm_wid, vr_lm_flags);
	m = qc::WeaponIdToModel (G->vr_lm_wid, G->vr_lm_flags).id ();
	// precache_model(m);
	bi::precache_model (Str (m));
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
		qc::VRGiveEntWeapon (p, hand, G->vr_lm_wid, G->vr_lm_flags, clip);
		// VRGetEntWeaponInst(p, hand).wi_adup = vr_lm_up;
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (p, hand).ofs ();
		Ent (I (OFS_RETURN)).set (&qfields::wi_adup, G->vr_lm_up);
		// VR_Scene_HoldGiven(p, hand); // (held, its grip unpressed: the mock's hands grip nothing)
		qc::VR_Scene_HoldGiven (p, hand);
		// if(hand == cVR_MainHand) p.weaponmodel = m; else p.weaponmodel2 = m;
		if (hand == G->TRUE_)
		{
			p.set (&qfields::weaponmodel, game::Str (m));
			// return;
			return;
		}
		// if(hand == cVR_MainHand) p.weaponmodel = m; else p.weaponmodel2 = m;
		p.set (&qfields::weaponmodel2, game::Str (m));
		// return;
		return;
	}
	// entity inst = WeaponInst_New(clip);
	inst = qc::WeaponInst_New (clip).ofs ();
	// inst.wi_adup = vr_lm_up;
	Ent (inst).set (&qfields::wi_adup, G->vr_lm_up);
	// if(s == 2) { p.holsterweapon0 = vr_lm_wid; p.holsterweaponflags0 = vr_lm_flags; p.holsterweaponinst0 = inst; p.holsterweaponmodel0 = m; }
	if (s == 2.0f)
	{
		p.set (&qfields::holsterweapon0, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags0, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst0, Ent (inst));
		p.set (&qfields::holsterweaponmodel0, game::Str (m));
	}
	// if(s == 3) { p.holsterweapon1 = vr_lm_wid; p.holsterweaponflags1 = vr_lm_flags; p.holsterweaponinst1 = inst; p.holsterweaponmodel1 = m; }
	if (s == 3.0f)
	{
		p.set (&qfields::holsterweapon1, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags1, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst1, Ent (inst));
		p.set (&qfields::holsterweaponmodel1, game::Str (m));
	}
	// if(s == 4) { p.holsterweapon2 = vr_lm_wid; p.holsterweaponflags2 = vr_lm_flags; p.holsterweaponinst2 = inst; p.holsterweaponmodel2 = m; }
	if (s == 4.0f)
	{
		p.set (&qfields::holsterweapon2, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags2, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst2, Ent (inst));
		p.set (&qfields::holsterweaponmodel2, game::Str (m));
	}
	// if(s == 5) { p.holsterweapon3 = vr_lm_wid; p.holsterweaponflags3 = vr_lm_flags; p.holsterweaponinst3 = inst; p.holsterweaponmodel3 = m; }
	if (s == 5.0f)
	{
		p.set (&qfields::holsterweapon3, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags3, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst3, Ent (inst));
		p.set (&qfields::holsterweaponmodel3, game::Str (m));
	}
	// if(s == 6) { p.holsterweapon4 = vr_lm_wid; p.holsterweaponflags4 = vr_lm_flags; p.holsterweaponinst4 = inst; p.holsterweaponmodel4 = m; }
	if (s == 6.0f)
	{
		p.set (&qfields::holsterweapon4, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags4, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst4, Ent (inst));
		p.set (&qfields::holsterweaponmodel4, game::Str (m));
	}
	// if(s == 7) { p.holsterweapon5 = vr_lm_wid; p.holsterweaponflags5 = vr_lm_flags; p.holsterweaponinst5 = inst; p.holsterweaponmodel5 = m; }
	if (s == 7.0f)
	{
		p.set (&qfields::holsterweapon5, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags5, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst5, Ent (inst));
		p.set (&qfields::holsterweaponmodel5, game::Str (m));
	}
	// };
}

// vr_load_models_test.qc:153
void VR_LMTest_Slot (Ent p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Slot);
	// if(s == 0) { vr_lm_got_wid = p.weapon; vr_lm_got_model = p.weaponmodel; }
	if (s == 0.0f)
	{
		G->vr_lm_got_wid = E (p)->weapon;
		G->vr_lm_got_model = E (p)->weaponmodel;
	}
	// if(s == 1) { vr_lm_got_wid = p.weapon2; vr_lm_got_model = p.weaponmodel2; }
	if (s == 1.0f)
	{
		G->vr_lm_got_wid = E (p)->weapon2;
		G->vr_lm_got_model = E (p)->weaponmodel2;
	}
	// if(s == 2) { vr_lm_got_wid = p.holsterweapon0; vr_lm_got_model = p.holsterweaponmodel0; }
	if (s == 2.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon0;
		G->vr_lm_got_model = E (p)->holsterweaponmodel0;
	}
	// if(s == 3) { vr_lm_got_wid = p.holsterweapon1; vr_lm_got_model = p.holsterweaponmodel1; }
	if (s == 3.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon1;
		G->vr_lm_got_model = E (p)->holsterweaponmodel1;
	}
	// if(s == 4) { vr_lm_got_wid = p.holsterweapon2; vr_lm_got_model = p.holsterweaponmodel2; }
	if (s == 4.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon2;
		G->vr_lm_got_model = E (p)->holsterweaponmodel2;
	}
	// if(s == 5) { vr_lm_got_wid = p.holsterweapon3; vr_lm_got_model = p.holsterweaponmodel3; }
	if (s == 5.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon3;
		G->vr_lm_got_model = E (p)->holsterweaponmodel3;
	}
	// if(s == 6) { vr_lm_got_wid = p.holsterweapon4; vr_lm_got_model = p.holsterweaponmodel4; }
	if (s == 6.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon4;
		G->vr_lm_got_model = E (p)->holsterweaponmodel4;
	}
	// if(s == 7) { vr_lm_got_wid = p.holsterweapon5; vr_lm_got_model = p.holsterweaponmodel5; }
	if (s == 7.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon5;
		G->vr_lm_got_model = E (p)->holsterweaponmodel5;
	}
	// };
}

// vr_load_models_test.qc:166
void VR_LMTest_SetBatch (Ent p, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_SetBatch);
	float s;
	// for(float s = 0; s < VR_LM_SLOTS; s++)
	s = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(s < 8.0f))
			break;
		// VR_LMTest_Item(mod(b + s, vr_lm_n));
		qc::VR_LMTest_Item (qc::mod (b + s, G->vr_lm_n));
		// VR_LMTest_Put(p, s);
		qc::VR_LMTest_Put (p, s);
		// }
		s = s + 1.0f;
	}
	// AD_SyncWeaponModels(p); // (the upgraded ones drawn as themselves: their "#vr" models made and precached)
	qc::AD_SyncWeaponModels (p);
	// };
}

// vr_load_models_test.qc:176
void VR_LMTest_CheckBatch (Ent p, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_CheckBatch);
	float s, ok;
	int want;
	// for(float s = 0; s < VR_LM_SLOTS; s++)
	s = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(s < 8.0f))
			break;
		// VR_LMTest_Item(mod(b + s, vr_lm_n));
		qc::VR_LMTest_Item (qc::mod (b + s, G->vr_lm_n));
		// VR_LMTest_Slot(p, s);
		qc::VR_LMTest_Slot (p, s);
		// string want = VR_LMTest_ItemModel();
		want = qc::VR_LMTest_ItemModel ().id ();
		// float ok = vr_lm_got_wid == vr_lm_wid && vr_lm_got_model == want;
		ok = (G->vr_lm_got_wid == G->vr_lm_wid) && QCPP_SEQ (G->vr_lm_got_model, want);
		// if(!ok)
		if (!QI (ok))
		{
			// b, s, VR_LMTest_ItemName(), want, vr_lm_got_wid, vr_lm_got_model));
			I (OFS_RETURN) = qc::VR_LMTest_ItemName ().id ();
			bi::sprintf (qstr::batch_g_slot_g_weapon_s, b, s, F (OFS_RETURN), want, G->vr_lm_got_wid, G->vr_lm_got_model);
			qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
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
}

// vr_load_models_test.qc:197
void VR_LMTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Start);
	float i;
	int names;
	// VR_Test_BeginFlags("loadmodels", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::loadmodels, G->TRUE_);
	// vr_lm_n = VR_LMTest_Count();
	G->vr_lm_n = qc::VR_LMTest_Count ();
	// string names = "";
	names = qstr::empty.id ();
	// for(float i = 0; i < vr_lm_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_lm_n))
			break;
		// VR_LMTest_Item(i);
		qc::VR_LMTest_Item (i);
		// names = sprintf("%s %s", names, VR_LMTest_ItemName());
		I (OFS_RETURN) = qc::VR_LMTest_ItemName ().id ();
		names = bi::sprintf (qstr::s_s, names, F (OFS_RETURN)).id ();
		// }
		i = i + 1.0f;
	}
	// VR_Test_Print(sprintf("loadmodels: %g weapons (id/AD melee kind/AD upgrade):%s\n", vr_lm_n, names));
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::loadmodels_g_weapons_id_ad_melee, G->vr_lm_n, names).bits ())));
	// if(vr_lm_n < VR_LM_SLOTS)
	if (G->vr_lm_n < 8.0f)
	{
		// VR_Test_Check(FALSE, "fewer weapons than slots");
		qc::VR_Test_Check (G->cVR_OffHand, qstr::fewer_weapons_than_slots);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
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
}

// vr_load_models_test.qc:221
void VR_LMTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Frame);
	int p;
	// if(!vr_lm_active || vr_lm_wait)
	if ((!G->vr_lm_active) || G->vr_lm_wait)
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// vr_lm_frames++;
	G->vr_lm_frames = G->vr_lm_frames + 1.0f;
	// if(vr_lm_frames < 3) // (the load's first frames: every hand's and holster's model sent by its index)
	if (G->vr_lm_frames < 3.0f)
	{
		// return;
		return;
	}
	// vr_lm_frames = 0;
	G->vr_lm_frames = 0.0f;
	// if(vr_lm_batch >= 0)
	if (G->vr_lm_batch >= 0.0f)
	{
		// VR_LMTest_CheckBatch(p, vr_lm_batch);
		qc::VR_LMTest_CheckBatch (Ent (p), G->vr_lm_batch);
	}
	// vr_lm_batch++;
	G->vr_lm_batch = G->vr_lm_batch + 1.0f;
	// if(vr_lm_batch >= vr_lm_n)
	if (G->vr_lm_batch >= G->vr_lm_n)
	{
		// vr_lm_active = FALSE;
		G->vr_lm_active = G->cVR_OffHand;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// VR_LMTest_SetBatch(p, vr_lm_batch);
	qc::VR_LMTest_SetBatch (Ent (p), G->vr_lm_batch);
	// vr_lm_wait = TRUE;
	G->vr_lm_wait = G->TRUE_;
	// localcmd("save qvr_loadmodels\nload qvr_loadmodels\n");
	bi::localcmd (qstr::save_qvr_loadmodels_nl_load_qvr);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_LMTest_Installed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_LMTest_Installed (Str (I (OFS_PARM0)));
}
void VR_LMTest_Canon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_LMTest_Canon (F (OFS_PARM0));
}
void VR_LMTest_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_LMTest_Count ();
}
void VR_LMTest_Item ()
{
	float* const qg = qcvm->globals;
	qc::VR_LMTest_Item (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_LMTest_ItemName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_LMTest_ItemName ().id ();
}
void VR_LMTest_ItemModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_LMTest_ItemModel ().id ();
}
void VR_LMTest_Put ()
{
	float* const qg = qcvm->globals;
	qc::VR_LMTest_Put (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_LMTest_Slot ()
{
	float* const qg = qcvm->globals;
	qc::VR_LMTest_Slot (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_LMTest_SetBatch ()
{
	float* const qg = qcvm->globals;
	qc::VR_LMTest_SetBatch (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_LMTest_CheckBatch ()
{
	float* const qg = qcvm->globals;
	qc::VR_LMTest_CheckBatch (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_LMTest_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_LMTest_Start ();
	QCPP_DONEG ();
}
void VR_LMTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_LMTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
