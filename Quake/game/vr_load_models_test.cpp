// vr_load_models_test.cpp -- the game code of QuakeC's vr_load_models_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/honey.h"
#include "decls/vr_ad.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_load_models_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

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
	if (QCPP_SEQ (m, qstr::empty))
	{
		return 0.0f;
	}
	float n = bi::strlen (m);
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		if (bi::str2chr (m, i) == 35.0f)
		{
			return bi::fileexists (bi::substring (m, 0.0f, i));
		}
		i = i + 1.0f;
	}
	return bi::fileexists (m);
}

// vr_load_models_test.qc:43
float VR_LMTest_Canon (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Canon);
	G->vr_lm_flags = 0.0f;
	G->vr_lm_up = 0.0f;
	if (k < WID_LAST)
	{
		G->vr_lm_wid = k + 1.0f;
		if (G->vr_lm_wid == WID_ADELIMINATOR)
		{
			// (gone: an older save's, the centurion's)
			return 0.0f;
		}
		if (qc::VR_IsADGun (G->vr_lm_wid) && !qc::VR_ADGun_Available ())
		{
			return 0.0f;
		}
		return qc::VR_LMTest_Installed (Str (QI (qc::WeaponIdToModel (G->vr_lm_wid, 0.0f).bits ())));
	}
	// if(k < WID_LAST + VR_ADMELEE_LAST)
	if (k < 42.0f)
	{
		if (!QI (G->vr_ad_data))
		{
			return 0.0f;
		}
		G->vr_lm_wid = WID_SWORD;
		G->vr_lm_flags = qc::VR_ADMelee_Flags ((k - WID_LAST) + 1.0f);
		return qc::VR_LMTest_Installed (Str (QI (qc::WeaponIdToModel (G->vr_lm_wid, G->vr_lm_flags).bits ())));
	}
	float row = (k - WID_LAST) - qk::VR_ADMELEE_LAST;
	// if(!vr_ad_data || row >= AD_UPGRADES_N)
	if ((!G->vr_ad_data) || (row >= 3.0f))
	{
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
	float n = 0.0f;
	// for(float k = 0; k < VR_LM_CANON; k++)
	float k = 0.0f;
	while (frame.turn () && (k < 45.0f))
	{
		n = n + qc::VR_LMTest_Canon (k);
		k = k + 1.0f;
	}
	return n;
}

// vr_load_models_test.qc:91
void VR_LMTest_Item (float i)
{
	const FnFrame frame (fnum::VR_LMTest_Item);
	float seen = 0.0f;
	// for(float k = 0; k < VR_LM_CANON; k++)
	float k = 0.0f;
	while (frame.turn () && (k < 45.0f))
	{
		if (qc::VR_LMTest_Canon (k) != 0.0f)
		{
			if (seen == i)
			{
				return;
			}
			seen = seen + 1.0f;
		}
		k = k + 1.0f;
	}
}

// vr_load_models_test.qc:107
Str VR_LMTest_ItemName ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_ItemName);
	int s = bi::sprintf (qstr::g, G->vr_lm_wid).id ();
	if (G->vr_lm_flags != 0.0f)
	{
		float t90 = qc::VR_ADMelee_Kind (G->vr_lm_flags);
		s = bi::sprintf (qstr::s_kind_g, s, t90).id ();
	}
	if (G->vr_lm_up != 0.0f)
	{
		s = bi::sprintf (qstr::s_upgrade_g, s, G->vr_lm_up).id ();
	}
	return Str (s);
}

// vr_load_models_test.qc:116
Str VR_LMTest_ItemModel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_ItemModel);
	if (G->vr_lm_up != 0.0f)
	{
		float t0 = qc::AD_VRModelName (G->vr_lm_wid).bits ();
		return Str (QI (t0));
	}
	return qc::WeaponIdToModel (G->vr_lm_wid, G->vr_lm_flags);
}

// vr_load_models_test.qc:123
void VR_LMTest_Put (Ent p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Put);
	qc::VR_ADGun_Placed (G->vr_lm_wid);
	qc::VR_ADMelee_Placed (G->vr_lm_wid, G->vr_lm_flags);
	qc::VR_WeaponUtil_EntAddWeapon (p, G->vr_lm_wid);
	float clip = qc::WeaponIdToBaseClipSize (G->vr_lm_wid);
	int m = qc::WeaponIdToModel (G->vr_lm_wid, G->vr_lm_flags).id ();
	bi::precache_model (Str (m));
	if (s < 2.0f)
	{
		float hand = s == 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		qc::VRGiveEntWeapon (p, hand, G->vr_lm_wid, G->vr_lm_flags, clip);
		int t90 = qc::VRGetEntWeaponInst (p, hand).ofs ();
		Ent (t90).set (&qfields::wi_adup, G->vr_lm_up);
		// (held, its grip unpressed: the mock's hands grip nothing)
		qc::VR_Scene_HoldGiven (p, hand);
		if (hand == qk::cVR_MainHand)
		{
			p.set (&qfields::weaponmodel, game::Str (m));
			return;
		}
		// if(hand == cVR_MainHand) p.weaponmodel = m; else p.weaponmodel2 = m;
		p.set (&qfields::weaponmodel2, game::Str (m));
		return;
	}
	int inst = qc::WeaponInst_New (clip).ofs ();
	Ent (inst).set (&qfields::wi_adup, G->vr_lm_up);
	if (s == 2.0f)
	{
		p.set (&qfields::holsterweapon0, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags0, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst0, Ent (inst));
		p.set (&qfields::holsterweaponmodel0, game::Str (m));
	}
	if (s == 3.0f)
	{
		p.set (&qfields::holsterweapon1, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags1, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst1, Ent (inst));
		p.set (&qfields::holsterweaponmodel1, game::Str (m));
	}
	if (s == 4.0f)
	{
		p.set (&qfields::holsterweapon2, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags2, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst2, Ent (inst));
		p.set (&qfields::holsterweaponmodel2, game::Str (m));
	}
	if (s == 5.0f)
	{
		p.set (&qfields::holsterweapon3, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags3, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst3, Ent (inst));
		p.set (&qfields::holsterweaponmodel3, game::Str (m));
	}
	if (s == 6.0f)
	{
		p.set (&qfields::holsterweapon4, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags4, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst4, Ent (inst));
		p.set (&qfields::holsterweaponmodel4, game::Str (m));
	}
	if (s == 7.0f)
	{
		p.set (&qfields::holsterweapon5, G->vr_lm_wid);
		p.set (&qfields::holsterweaponflags5, G->vr_lm_flags);
		p.set (&qfields::holsterweaponinst5, Ent (inst));
		p.set (&qfields::holsterweaponmodel5, game::Str (m));
	}
}

// vr_load_models_test.qc:153
void VR_LMTest_Slot (Ent p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Slot);
	if (s == 0.0f)
	{
		G->vr_lm_got_wid = E (p)->weapon;
		G->vr_lm_got_model = E (p)->weaponmodel;
	}
	if (s == 1.0f)
	{
		G->vr_lm_got_wid = E (p)->weapon2;
		G->vr_lm_got_model = E (p)->weaponmodel2;
	}
	if (s == 2.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon0;
		G->vr_lm_got_model = E (p)->holsterweaponmodel0;
	}
	if (s == 3.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon1;
		G->vr_lm_got_model = E (p)->holsterweaponmodel1;
	}
	if (s == 4.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon2;
		G->vr_lm_got_model = E (p)->holsterweaponmodel2;
	}
	if (s == 5.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon3;
		G->vr_lm_got_model = E (p)->holsterweaponmodel3;
	}
	if (s == 6.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon4;
		G->vr_lm_got_model = E (p)->holsterweaponmodel4;
	}
	if (s == 7.0f)
	{
		G->vr_lm_got_wid = E (p)->holsterweapon5;
		G->vr_lm_got_model = E (p)->holsterweaponmodel5;
	}
}

// vr_load_models_test.qc:166
void VR_LMTest_SetBatch (Ent p, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_SetBatch);
	// for(float s = 0; s < VR_LM_SLOTS; s++)
	float s = 0.0f;
	while (frame.turn () && (s < 8.0f))
	{
		qc::VR_LMTest_Item (qc::mod (b + s, G->vr_lm_n));
		qc::VR_LMTest_Put (p, s);
		s = s + 1.0f;
	}
	// (the upgraded ones drawn as themselves: their "#vr" models made and precached)
	qc::AD_SyncWeaponModels (p);
}

// vr_load_models_test.qc:176
void VR_LMTest_CheckBatch (Ent p, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_CheckBatch);
	// for(float s = 0; s < VR_LM_SLOTS; s++)
	float s = 0.0f;
	while (frame.turn () && (s < 8.0f))
	{
		qc::VR_LMTest_Item (qc::mod (b + s, G->vr_lm_n));
		qc::VR_LMTest_Slot (p, s);
		int want = qc::VR_LMTest_ItemModel ().id ();
		float ok = (G->vr_lm_got_wid == G->vr_lm_wid) && QCPP_SEQ (G->vr_lm_got_model, want);
		if (!QI (ok))
		{
			I (OFS_RETURN) = qc::VR_LMTest_ItemName ().id ();
			bi::sprintf (qstr::batch_g_slot_g_weapon_s, b, s, F (OFS_RETURN), want, G->vr_lm_got_wid, G->vr_lm_got_model);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			G->vr_test_pass = G->vr_test_pass + 1.0f;
		}
		s = s + 1.0f;
	}
}

// vr_load_models_test.qc:197
void VR_LMTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Start);
	qc::VR_Test_BeginFlags (qstr::loadmodels, qk::VR_TEST_LOUD);
	G->vr_lm_n = qc::VR_LMTest_Count ();
	int names = qstr::empty.id ();
	float i = 0.0f;
	while (frame.turn () && (i < G->vr_lm_n))
	{
		qc::VR_LMTest_Item (i);
		int t90 = qc::VR_LMTest_ItemName ().id ();
		names = bi::sprintf (qstr::s_s, names, QF (t90)).id ();
		i = i + 1.0f;
	}
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::loadmodels_g_weapons_id_ad_melee, G->vr_lm_n, names).bits ())));
	// if(vr_lm_n < VR_LM_SLOTS)
	if (G->vr_lm_n < 8.0f)
	{
		qc::VR_Test_Check (0.0f, qstr::fewer_weapons_than_slots);
		qc::VR_Test_Verdict ();
		return;
	}
	G->vr_lm_active = 1.0f;
	G->vr_lm_batch = -1.0f;
	G->vr_lm_wait = 0.0f;
	G->vr_lm_frames = 0.0f;
}

// vr_load_models_test.qc:221
void VR_LMTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LMTest_Frame);
	if ((!G->vr_lm_active) || G->vr_lm_wait)
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	G->vr_lm_frames = G->vr_lm_frames + 1.0f;
	// (the load's first frames: every hand's and holster's model sent by its index)
	if (G->vr_lm_frames < 3.0f)
	{
		return;
	}
	G->vr_lm_frames = 0.0f;
	if (G->vr_lm_batch >= 0.0f)
	{
		qc::VR_LMTest_CheckBatch (Ent (p), G->vr_lm_batch);
	}
	G->vr_lm_batch = G->vr_lm_batch + 1.0f;
	if (G->vr_lm_batch >= G->vr_lm_n)
	{
		G->vr_lm_active = 0.0f;
		qc::VR_Test_Verdict ();
		return;
	}
	qc::VR_LMTest_SetBatch (Ent (p), G->vr_lm_batch);
	G->vr_lm_wait = 1.0f;
	bi::localcmd (qstr::save_qvr_loadmodels_nl_load_qvr);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
