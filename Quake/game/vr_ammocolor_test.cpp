// vr_ammocolor_test.cpp -- the game code of QuakeC's vr_ammocolor_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ammocolor_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ACT_Gun = 21727;
constexpr int VR_ACT_Fill = 21728;
constexpr int VR_ACT_Wid = 21729;
constexpr int VR_ACT_Name = 21730;
constexpr int VR_ACT_Give = 21731;
constexpr int VR_ACT_End = 21732;
constexpr int VR_ACT_Start = 21733;
constexpr int VR_AmmoColor_TestFrame = 21734;
} // namespace fnum
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ammocolor_test.qc:34
float VR_ACT_Gun (float c)
{
	const FnFrame frame (fnum::VR_ACT_Gun);
	if (c >= 19.0f)
	{
		return 0.0f;
	}
	if (c < 15.0f)
	{
		return qbi::floor (c / 3.0f);
	}
	if (c < 17.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// vr_ammocolor_test.qc:42
float VR_ACT_Fill (float c)
{
	const FnFrame frame (fnum::VR_ACT_Fill);
	if (c >= 19.0f)
	{
		if (c == 19.0f)
		{
			return 0.0f;
		}
		return (c == 20.0f) || (c == 22.0f) ? 1.0f : 2.0f;
	}
	if (c < 15.0f)
	{
		return c - (3.0f * qbi::floor (c / 3.0f));
	}
	if ((c == 15.0f) || (c == 18.0f))
	{
		return 1.0f;
	}
	return 2.0f;
}

// vr_ammocolor_test.qc:51
float VR_ACT_Wid (float g_)
{
	const FnFrame frame (fnum::VR_ACT_Wid);
	if (g_ == 1.0f)
	{
		return WID_NAILGUN;
	}
	if (g_ == 2.0f)
	{
		return WID_NAILPISTOL;
	}
	if (g_ == 3.0f)
	{
		return WID_REVOLVER;
	}
	if (g_ == 4.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	return WID_SHOTGUN;
}

// vr_ammocolor_test.qc:60
Str VR_ACT_Name (float g_)
{
	QCPP_FN (VR_ACT_Name);
	if (g_ == 1.0f)
	{
		return QS ("nailgun");
	}
	if (g_ == 2.0f)
	{
		return QS ("nail pistol");
	}
	if (g_ == 3.0f)
	{
		return QS ("revolver");
	}
	if (g_ == 4.0f)
	{
		return QS ("Widowmaker");
	}
	return QS ("shotgun");
}

// vr_ammocolor_test.qc:70
float VR_ACT_Give (float xHand, float g_, float xFill)
{
	QCPP_FN (VR_ACT_Give);
	float size, clip;
	int p = G->vr_act_player.ofs ();
	{
		const SelfScope selfScope {Ent (p)};
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		Ent (p).set (&qfields::ammo_rockets, 100.0f);
		Ent (p).set (&qfields::ammo_nails, 100.0f);
		Ent (p).set (&qfields::ammo_shells, 100.0f);
		qc::VRGiveEntWeapon (Ent (p), xHand, qc::VR_ACT_Wid (g_), 0.0f, 0.0f);
		if (g_ == 4.0f)
		{
			int inst = qc::VRGetEntWeaponInst (Ent (p), xHand).ofs ();
			if (inst != G->world.ofs ())
			{
				// (AD's upgrade: the super shotgun is the Widowmaker)
				Ent (inst).set (&qfields::wi_adup, (float)((int)E (inst)->wi_adup | (int)qk::ad_IT_UPGRADE_SSG));
			}
		}
		size = qc::VR_ClipSizeIn (Ent (p), xHand);
		clip = size;
		if (xFill == 1.0f)
		{
			clip = qbi::max_ (1.0f, qbi::floor (size * 0.200000003f));
		}
		if (xFill == 2.0f)
		{
			clip = 0.0f;
		}
		qc::VRSetEntWeaponClip (Ent (p), xHand, clip);
		qc::W_SetCurrentAmmoFor (game::self (), xHand);
		qc::updateAmmoCounters (game::self ());
	}
	G->vr_act_loaded = clip;
	return size;
}

// vr_ammocolor_test.qc:97
void VR_ACT_End ()
{
	QCPP_FN (VR_ACT_End);
	qc::VR_Test_Verdict ();
	if (G->vr_act_prop != G->world)
	{
		bi::remove (G->vr_act_prop);
		G->vr_act_prop = G->world;
	}
	bi::cvar_set (QS ("vr_ammo_color_probe"), QS ("-1"));
	bi::cvar_set (QS ("vr_ammo_color_warn"), Str (QI (bi::ftos (G->vr_act_warn).bits ())));
	bi::cvar_set (QS ("vr_ammo_color_debug"), Str (QI (bi::ftos (G->vr_act_debug).bits ())));
	bi::cvar_set (QS ("vr_weapon_grip_mode"), Str (QI (bi::ftos (G->vr_act_grip).bits ())));
	bi::cvar_set (QS ("vr_wofs_wpntxtmode_37"), Str (QI (bi::ftos (G->vr_act_npText).bits ())));
	bi::cvar_set (QS ("vr_wofs_wpntxtmode_39"), Str (QI (bi::ftos (G->vr_act_rvText).bits ())));
	G->vr_act_case = -1.0f;
}

// vr_ammocolor_test.qc:110
void VR_ACT_Start ()
{
	QCPP_FN (VR_ACT_Start);
	float c = G->vr_act_case;
	float g_ = qc::VR_ACT_Gun (c);
	float fill = qc::VR_ACT_Fill (c);
	float warn = (c < 17.0f) || ((c >= 19.0f) && (c < 24.0f));
	bi::cvar_set (QS ("vr_ammo_color_warn"), Str (warn != 0.0f ? QS ("1").id () : QS ("0").id ()));
	G->vr_act_hand = (c == 15.0f) || (c == 16.0f) ? qk::cVR_OffHand : qk::cVR_MainHand;
	G->vr_act_mode = c < 19.0f ? 0.0f : (c < 22.0f ? 1.0f : 2.0f);
	if (G->vr_act_prop != G->world)
	{
		bi::remove (G->vr_act_prop);
		G->vr_act_prop = G->world;
	}
	bi::cvar_set (QS ("vr_ammo_color_probe"), QS ("-1"));
	bi::cvar_set (QS ("vr_ammo_color_seen"), QS ("-1"));
	bi::cvar_set (QS ("vr_ammo_color_seen2"), QS ("-1"));
	bi::cvar_set (QS ("vr_ammo_color_seen3"), QS ("-1"));
	bi::cvar_set (QS ("vr_ammo_color_seen4"), QS ("-1"));
	int p = G->vr_act_player.ofs ();
	if (G->vr_act_mode == 2.0f)
	{
		G->vr_act_size = qc::WeaponIdToBaseClipSize (WID_SHOTGUN);
		G->vr_act_loaded = fill == 0.0f
		                       ? G->vr_act_size
		                       : (fill == 1.0f ? qbi::max_ (1.0f, qbi::floor (G->vr_act_size * 0.200000003f)) : 0.0f);
		// vr_act_prop = CreateThrownWeapon(p, WID_SHOTGUN, 0, WeaponInst_New(vr_act_loaded),
		int t90 = qc::WeaponInst_New (G->vr_act_loaded).ofs ();
		F (54559) = 0.0f;
		F (54562) = 0.0f;
		F (54605) = 0.0f;
		G->vr_act_prop = Ent (
		    QCALLI (qc::CreateThrownWeapon,
		            p,
		            4.0f,
		            0.0f,
		            QF (t90),
		            E (p)->origin + glm::vec3 (0.0f, 0.0f, 30.0f),
		            glm::vec3 (0.0f, 0.0f, 0.0f),
		            glm::vec3 (0.0f, 0.0f, 0.0f),
		            glm::vec3 (0.0f, 0.0f, 0.0f)));
	}
	else
	{
		G->vr_act_size = qc::VR_ACT_Give (G->vr_act_hand, g_, fill);
	}
	if (G->vr_act_mode == 1.0f)
	{
		{
			const SelfScope selfScope {Ent (p)};
			// (the left hip emptied: the last case's gun, a start's axe)
			qc::setHolsterWeapon (game::self (), qk::QVR_HS_LEFT_HIP_HOLSTER, WID_FIST);
			// setHolsterWeaponModel(QVR_HS_LEFT_HIP_HOLSTER, WeaponIdToModel(WID_FIST, 0));
			int t91 = qc::WeaponIdToModel (0.0f, 0.0f).id ();
			qc::setHolsterWeaponModel (game::self (), qk::QVR_HS_LEFT_HIP_HOLSTER, Str (t91));
			qc::setHolsterWeaponFlags (game::self (), qk::QVR_HS_LEFT_HIP_HOLSTER, 0.0f);
			qc::VRSetEntHolsterWeaponInst (Ent (p), qk::QVR_HS_LEFT_HIP_HOLSTER, G->world);
			// (files the record under self)
			qc::VRHolsterHandWeapon (game::self (), Ent (p), G->vr_act_hand, qk::QVR_HS_LEFT_HIP_HOLSTER);
		}
		// (the left hip's stat: body::LeftHip)
		bi::cvar_set (QS ("vr_ammo_color_probe"), QS ("2"));
	}
	if ((g_ == 4.0f) && (G->vr_act_size <= 2.0f))
	{
		qc::VR_Test_Print (QS ("ammocolor: SKIP the Widowmaker (AD's upgrades are not on here)\n"));
		G->vr_act_case = G->vr_act_case + 3.0f;
		if (G->vr_act_case >= qk::VR_ACT_CASES)
		{
			qc::VR_ACT_End ();
			return;
		}
		qc::VR_ACT_Start ();
		return;
	}
	G->vr_act_expect = 0.0f;
	if (warn != 0.0f)
	{
		if (G->vr_act_loaded <= 0.0f)
		{
			G->vr_act_expect = 2.0f;
		}
		else if (G->vr_act_loaded < (0.25f * G->vr_act_size))
		{
			G->vr_act_expect = 1.0f;
		}
	}
	G->vr_act_frames = 0.0f;
}

// vr_ammocolor_test.qc:168
void VR_AmmoColor_TestFrame ()
{
	QCPP_FN (VR_AmmoColor_TestFrame);
	float req, seen, ternary, ternary_77502, ternary_77503, wantLoaded, ternary_77505, loaded, size, state, ok, t0, t1;
	int what, ternary_77511, ternary_77512, ternary_77513, ternary_77514, ternary_77515;
	req = qbi::cvar_hget (G->cvarh_vr_ammocolor_test);
	if (req != 0.0f)
	{
		bi::cvar_set (QS ("vr_ammocolor_test"), QS ("0"));
		G->vr_act_player = Ent (bi::find (G->world, fld::classname, QS ("player")).ofs ());
		if (!G->vr_act_player)
		{
			bi::bprint (QS ("ammocolor: no player\n"));
			return;
		}
		if (req == 2.0f)
		{
			qc::VR_ACT_Give (qk::cVR_MainHand, 0.0f, 1.0f);
			qc::VR_ACT_Give (qk::cVR_OffHand, 1.0f, 2.0f);
			bi::dprint (QS ("ammocolor: scene: a shotgun at a fifth in the main hand, an empty nailgun in the off hand\n"));
			return;
		}
		if (req == 3.0f)
		{
			qc::VR_ACT_Give (qk::cVR_MainHand, 1.0f, 2.0f);
			bi::dprint (QS ("ammocolor: scene: an empty nailgun in the main hand\n"));
			return;
		}
		// (broadcast: its verdict ends a run without developer 1)
		qc::VR_Test_BeginFlags (QS ("ammocolor"), qk::VR_TEST_LOUD);
		G->vr_act_warn = qbi::cvar_hget (G->cvarh_vr_ammo_color_warn);
		G->vr_act_debug = qbi::cvar_hget (G->cvarh_vr_ammo_color_debug);
		G->vr_act_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		bi::cvar_set (QS ("vr_weapon_grip_mode"), QS ("1"));
		G->vr_act_npText = qbi::cvar_hget (G->cvarh_vr_wofs_wpntxtmode_37);
		G->vr_act_rvText = qbi::cvar_hget (G->cvarh_vr_wofs_wpntxtmode_39);
		bi::cvar_set (QS ("vr_wofs_wpntxtmode_37"), QS ("1"));
		bi::cvar_set (QS ("vr_wofs_wpntxtmode_39"), QS ("1"));
		bi::cvar_set (QS ("vr_ammo_color_debug"), QS ("1"));
		G->vr_act_case = 0.0f;
		qc::VR_ACT_Start ();
		return;
	}
	if ((G->vr_act_case < 0.0f) || QCPP_ENOT (G->vr_act_player))
	{
		return;
	}
	if (G->vr_act_mode == 1.0f)
	{
		ternary = G->cvarh_vr_ammo_color_seen3;
	}
	else
	{
		if (G->vr_act_mode == 2.0f)
		{
			ternary_77502 = G->cvarh_vr_ammo_color_seen4;
		}
		else
		{
			if (G->vr_act_hand == qk::cVR_OffHand)
			{
				ternary_77503 = G->cvarh_vr_ammo_color_seen2;
			}
			else
			{
				ternary_77503 = G->cvarh_vr_ammo_color_seen;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	seen = qbi::cvar_hget (ternary);
	t0 = qbi::cvar_hget (G->cvarh_vr_ammo_color_warn) != 0.0f;
	if (QI (t0))
	{
		ternary_77505 = G->vr_act_loaded;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	wantLoaded = ternary_77505;
	loaded = qbi::floor (seen / 10000.0f);
	size = qbi::floor ((seen - (loaded * 10000.0f)) / 10.0f);
	state = (seen - (loaded * 10000.0f)) - (size * 10.0f);
	G->vr_act_frames = G->vr_act_frames + 1.0f;
	t0 = (seen < 0.0f) || (loaded != wantLoaded);
	if (t0 || (size != G->vr_act_size))
	{
		// (a safety net: the readout shows a case within a few frames)
		if (G->vr_act_frames > 90.0f)
		{
			I (OFS_RETURN) = qc::VR_ACT_Name (qc::VR_ACT_Gun (G->vr_act_case)).id ();
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (QS ("ammocolor: FAIL case %g (%s): timed out, the readout at %g\n"), G->vr_act_case, F (OFS_RETURN), seen)
			        .bits ())));
			G->vr_test_fail = G->vr_test_fail + 1.0f;
			goto s782057;
		}
		return;
	}
	ok = state == G->vr_act_expect;
	t1 = qc::VR_ACT_Name (qc::VR_ACT_Gun (G->vr_act_case)).bits ();
	if (G->vr_act_mode == 1.0f)
	{
		ternary_77511 = QS ("holstered").id ();
	}
	else
	{
		if (G->vr_act_mode == 2.0f)
		{
			ternary_77512 = QS ("lying").id ();
		}
		else
		{
			if (G->vr_act_hand == qk::cVR_OffHand)
			{
				ternary_77513 = QS ("off hand").id ();
			}
			else
			{
				ternary_77513 = QS ("main hand").id ();
			}
			ternary_77512 = ternary_77513;
		}
		ternary_77511 = ternary_77512;
	}
	what = bi::sprintf (QS ("case %g: %s, %s, %g of %g loaded"), G->vr_act_case, t1, ternary_77511, G->vr_act_loaded, G->vr_act_size)
	           .id ();
	if (ok != 0.0f)
	{
		ternary_77514 = QS ("PASS").id ();
	}
	else
	{
		ternary_77514 = QS ("FAIL").id ();
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_ammo_color_warn) != 0.0f;
	if (QI (t0))
	{
		ternary_77515 = QS ("").id ();
	}
	else
	{
		ternary_77515 = QS (", the option off").id ();
	}
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (QS ("ammocolor: %s %s%s: state %g (want %g)\n"), ternary_77514, what, ternary_77515, state, G->vr_act_expect)
	        .bits ())));
	qc::VR_Test_Count (ok);
s782057:
	G->vr_act_case = G->vr_act_case + 1.0f;
	if (G->vr_act_case >= qk::VR_ACT_CASES)
	{
		qc::VR_ACT_End ();
		return;
	}
	qc::VR_ACT_Start ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
