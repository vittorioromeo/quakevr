// vr_nplava_test.cpp -- the game code of QuakeC's vr_nplava_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/honey.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_nplava_test.h"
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
constexpr int VR_NPL_Next = 21645;
constexpr int VR_NPL_End = 21646;
constexpr int VR_NPL_Press = 21647;
constexpr int VR_NPL_NewMag = 21648;
constexpr int VR_NPL_Give = 21649;
constexpr int VR_NPL_Total = 21650;
constexpr int VR_NPL_Ready = 21651;
constexpr int VR_NPL_Frame = 21652;
constexpr int VR_NPL_Begin = 21653;
constexpr int VR_NPL_Tick = 21654;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_nplava_test.qc:21
void VR_NPL_Next ()
{
	QCPP_FN (VR_NPL_Next);
	// void() VR_NPL_Next = { vr_npl_step++; vr_npl_frames = 0; };
	G->vr_npl_step = G->vr_npl_step + 1.0f;
	G->vr_npl_frames = 0.0f;
}

// vr_nplava_test.qc:24
void VR_NPL_End ()
{
	QCPP_FN (VR_NPL_End);
	qc::VR_NPT_Trigger (0.0f);
	if (G->vr_np_target)
	{
		bi::remove (G->vr_np_target);
		G->vr_np_target = G->world;
	}
	bi::cvar_set (QS ("vr_reload_mode_npistol"), Str (QI (bi::ftos (G->vr_npl_mode).bits ())));
	bi::cvar_set (QS ("vr_weapon_grip_mode"), Str (QI (bi::ftos (G->vr_npl_grip).bits ())));
	qc::VR_NPT_Freeze (0.0f);
	qc::VR_Test_Verdict ();
	G->vr_npl_on = 0.0f;
}

// vr_nplava_test.qc:37
void VR_NPL_Press (float xFrame)
{
	QCPP_FN (VR_NPL_Press);
	if (G->vr_npl_flat != 0.0f)
	{
		if (xFrame == 1.0f)
		{
			bi::localcmd (QS ("vr_mock_key n down\n"));
		}
		if (xFrame == 4.0f)
		{
			bi::localcmd (QS ("vr_mock_key n up\n"));
		}
		return;
	}
	if (xFrame == 1.0f)
	{
		bi::localcmd (QS ("vr_mock_hand_to off wbutton front 6\n"));
	}
	if (xFrame == 6.0f)
	{
		bi::localcmd (QS ("vr_mock_hand_to off wbutton front 1\n"));
	}
}

// vr_nplava_test.qc:52
Ent VR_NPL_NewMag (float xMark)
{
	QCPP_FN (VR_NPL_NewMag);
	// entity e = find(world, classname, VR_RELOAD_MAGCLASS);
	int e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	while (frame.turn () && e)
	{
		if (xMark != 0.0f)
		{
			Ent (e).set (&qfields::vr_npl_seen, 1.0f);
		}
		else
		{
			if (E (e)->vr_ammo_wid == WID_NAILPISTOL && !E (e)->vr_npl_seen)
			{
				return Ent (e);
			}
			// e = find(e, classname, VR_RELOAD_MAGCLASS);
		}
		e = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	}
	return G->world;
}

// vr_nplava_test.qc:65
void VR_NPL_Give ()
{
	QCPP_FN (VR_NPL_Give);
	int p = G->vr_npt_player.ofs ();
	qc::VR_WeaponUtil_EntAddWeapon (Ent (p), WID_NAILPISTOL);
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_NAILPISTOL, 0.0f, qc::VR_NailPistol_MagSize ());
	{
		const SelfScope selfScope {Ent (p)};
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	}
	Ent (p).set (&qfields::ammo_nails, 50.0f);
	Ent (p).set (&qfields::ammo_lava_nails, 30.0f);
}

// vr_nplava_test.qc:79
float VR_NPL_Total (float xAid)
{
	QCPP_FN (VR_NPL_Total);
	int p = G->vr_npt_player.ofs ();
	// float aid = WeaponIdToAmmoId(WID_NAILPISTOL, VRGetEntWeaponFlags(p, cVR_MainHand));
	float aid = qc::WeaponIdToAmmoId (WID_NAILPISTOL, E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f));
	float clip = (float)((int)(E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f)) & (int)qk::QVR_WPNFLAG_NOMAG) != 0.0f
	                 ? 0.0f
	                 : qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
	float t5 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (p), xAid);
	return t5 + (aid == xAid ? clip : 0.0f);
}

// vr_nplava_test.qc:90
float VR_NPL_Ready ()
{
	QCPP_FN (VR_NPL_Ready);
	int p = G->vr_npt_player.ofs ();
	// float flags = VRGetEntWeaponFlags(p, cVR_MainHand);
	float flags = E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f);
	if (!G->vr_npl_flat ||
	    (qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand) >= 1.0f && !(float)((int)flags & (int)qk::QVR_WPNFLAG_NOMAG)))
	{
		return 1.0f;
	}
	qc::VR_Test_Check (float ((float)((int)flags & (int)qk::QVR_WPNFLAG_NOMAG) != 0.0f),
	                   QS ("flat play: N ejected the magazine (the gun empty)"));
	float aid = qc::WeaponIdToAmmoId (WID_NAILPISTOL, flags);
	float t2 = qc::VR_NailPistol_MagSize ();
	float n = qbi::min_ (t2, qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (p), aid));
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (Ent (p), aid, 0.0f - n);
	qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, n);
	qc::VRSetEntWeaponFlags (Ent (p), qk::cVR_MainHand, flags - qk::QVR_WPNFLAG_NOMAG);
	return 0.0f;
}

// vr_nplava_test.qc:107
void VR_NPL_Frame ()
{
	QCPP_FN (VR_NPL_Frame);
	float t2;
	int p = G->vr_npt_player.ofs ();
	G->vr_npl_frames = G->vr_npl_frames + 1.0f;
	if (G->vr_npl_frames > 300.0f)
	{
		bi::sprintf (QS ("step %g timed out"), G->vr_npl_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_NPL_End ();
		return;
	}
	// float lava = VRGetEntWeaponFlags(p, cVR_MainHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO;
	float t3 = E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f);
	float lava = (float)((int)t3 & 1);
	if (G->vr_npl_step == 0.0f)
	{
		// (flat play: its own reload, R)
		bi::cvar_set (QS ("vr_reload_mode_npistol"), Str (G->vr_npl_flat != 0.0f ? QS ("-1").id () : QS ("0").id ()));
		// (aimed ahead: npaim's first pose)
		if (!QI (G->vr_npl_flat))
		{
			bi::localcmd (QS ("vr_mock_hand main 0.03 1.69 -0.20 70 0 0\n"));
		}
		qc::VR_NPL_Give ();
		qc::VR_NPL_Next ();
		return;
	}
	if (G->vr_npl_step == 1.0f)
	{
		if (G->vr_npl_frames < 3.0f)
		{
			return;
		}
		{
			const SelfScope selfScope {Ent (p)};
			qc::VR_Test_Check (qc::VR_HasOtherAmmo (game::self (), qk::cVR_MainHand),
			                   QS ("the nail pistol has another ammo (its lava nails) to switch to"));
		}
		t2 = !lava && QCPP_SEQ (E (p)->weaponmodel, QS ("progs/v_nailpistol.mdl"));
		bi::sprintf (QS ("it starts on its nails (%s)"), E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		qc::VR_NPL_Next ();
		return;
	}
	if (G->vr_npl_step == 2.0f)
	{
		qc::VR_NPL_Press (G->vr_npl_frames);
		// (the key let go, or the finger in, first)
		if ((!lava) || (G->vr_npl_frames < 8.0f))
		{
			return;
		}
		t2 = QCPP_SEQ (E (p)->weaponmodel, QS ("progs/v_nailpistol_lava.mdl"));
		bi::sprintf (QS ("%s: its lava nails, its lava look (%s)"),
		             G->vr_npl_flat != 0.0f ? QS ("N").id () : QS ("its button pressed").id (),
		             E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		t2 = E (p)->currentammo == qk::AID_LAVA_NAILS;
		bi::sprintf (QS ("its ammo the lava nails (ammo id %g)"), E (p)->currentammo);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// (the finger away again)
		if (!QI (G->vr_npl_flat))
		{
			bi::localcmd (QS ("vr_mock_hand_to off wbutton front 9\n"));
		}
		qc::VR_NPL_Next ();
		return;
	}
	if (G->vr_npl_step == 3.0f)
	{
		// (the finger out of the button's reach; a seated magazine racked)
		if (!qc::VR_NPL_Ready () || (G->vr_npl_frames < 50.0f))
		{
			return;
		}
		qc::VR_NPT_Target (64.0f);
		G->vr_npl_nails0 = qc::VR_NPL_Total (qk::AID_NAILS);
		G->vr_npl_lava0 = qc::VR_NPL_Total (qk::AID_LAVA_NAILS);
		G->vr_npl_health0 = E (G->vr_np_target)->health;
		G->vr_npl_shots0 = G->vr_np_lavashots;
		G->vr_np_lavahits = 0.0f;
		G->vr_npl_pulls = 0.0f;
		qc::VR_NPL_Next ();
		return;
	}
	if (G->vr_npl_step == 4.0f)
	{
		float ph = qc::mod (G->vr_npl_frames, 34.0f);
		if (G->vr_npl_pulls < 3.0f)
		{
			if (ph == 1.0f)
			{
				qc::VR_NPT_Trigger (1.0f);
			}
			if (ph == 5.0f)
			{
				qc::VR_NPT_Trigger (0.0f);
				G->vr_npl_pulls = G->vr_npl_pulls + 1.0f;
			}
			return;
		}
		// (the last nail's flight)
		t3 = G->vr_npl_frames < 200.0f;
		if ((G->vr_np_lavahits < 3.0f) && t3)
		{
			return;
		}
		float shots = G->vr_np_lavashots - G->vr_npl_shots0;
		t2 = qbi::cvar_hget (G->cvarh_vr_dmg_nailpistol);
		float each = (t2 * qbi::cvar_hget (G->cvarh_vr_dmg_lava_nail)) /
		             qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_dmg_nail));
		float dealt = G->vr_npl_health0 - E (G->vr_np_target)->health;
		t2 = shots == 3.0f;
		bi::sprintf (QS ("three pulls: %g lava nails fired"), shots);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		float t90 = qc::VR_NPL_Total (qk::AID_LAVA_NAILS);
		t2 = (G->vr_npl_lava0 - t90) == 3.0f;
		if (QI (t2))
		{
			float t91 = qc::VR_NPL_Total (qk::AID_NAILS);
			t3 = t91 == G->vr_npl_nails0;
		}
		t2 = t2 && t3;
		t3 = qc::VR_NPL_Total (qk::AID_LAVA_NAILS);
		F (OFS_RETURN) = qc::VR_NPL_Total (qk::AID_NAILS);
		bi::sprintf (QS ("lava nails %g -> %g, nails %g -> %g (want 3 lava used, no nails)"),
		             G->vr_npl_lava0,
		             t3,
		             G->vr_npl_nails0,
		             F (OFS_RETURN));
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		t2 = G->vr_np_lavahits == 3.0f;
		bi::sprintf (QS ("%g lava nails hit the box"), G->vr_np_lavahits);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		t2 = qbi::fabs (G->vr_np_lastdmg - each) < 0.00999999978f;
		t3 = qbi::cvar_hget (G->cvarh_vr_dmg_nailpistol);
		float t4 = qbi::cvar_hget (G->cvarh_vr_dmg_lava_nail);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dmg_nail);
		bi::sprintf (QS ("a lava nail's damage %g (want %g: vr_dmg_nailpistol %g x lava %g / nail %g)"),
		             G->vr_np_lastdmg,
		             each,
		             t3,
		             t4,
		             F (OFS_RETURN));
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		t2 = qbi::fabs (dealt - ((3.0f * each) * G->vr_np_lastfactor)) < 0.0500000007f;
		bi::sprintf (QS ("the box took %g (want %g)"), dealt, (3.0f * each) * G->vr_np_lastfactor);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		bi::remove (G->vr_np_target);
		G->vr_np_target = G->world;
		qc::VR_NPL_Next ();
		return;
	}
	if (G->vr_npl_step == 5.0f)
	{
		qc::VR_NPL_Press (G->vr_npl_frames);
		if (lava || (G->vr_npl_frames < 8.0f))
		{
			return;
		}
		t2 = QCPP_SEQ (E (p)->weaponmodel, QS ("progs/v_nailpistol.mdl"));
		bi::sprintf (QS ("pressed again: its nails, its own look (%s)"), E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		if (!QI (G->vr_npl_flat))
		{
			bi::localcmd (QS ("vr_mock_hand_to off wbutton front 9\n"));
		}
		G->vr_npl_pulls = 0.0f;
		qc::VR_NPL_Next ();
		return;
	}
	if (G->vr_npl_step == 6.0f)
	{
		if (!QI (G->vr_npl_pulls))
		{
			t2 = G->vr_npl_frames < 12.0f;
			if (!QI (t2))
			{
				t3 = !qc::VR_NPL_Ready ();
			}
			if (t2 || t3)
			{
				return;
			}
			G->vr_npl_nails0 = qc::VR_NPL_Total (qk::AID_NAILS);
			G->vr_npl_lava0 = qc::VR_NPL_Total (qk::AID_LAVA_NAILS);
			G->vr_npl_pulls = G->vr_npl_frames;
		}
		// (a magazine just seated: its slide racks first)
		if (G->vr_npl_frames == (G->vr_npl_pulls + 40.0f))
		{
			qc::VR_NPT_Trigger (1.0f);
		}
		if (G->vr_npl_frames == (G->vr_npl_pulls + 44.0f))
		{
			qc::VR_NPT_Trigger (0.0f);
		}
		if (G->vr_npl_frames < (G->vr_npl_pulls + 70.0f))
		{
			return;
		}
		float t93 = qc::VR_NPL_Total (qk::AID_NAILS);
		t2 = (G->vr_npl_nails0 - t93) == 1.0f;
		if (QI (t2))
		{
			float t94 = qc::VR_NPL_Total (qk::AID_LAVA_NAILS);
			t3 = t94 == G->vr_npl_lava0;
		}
		t2 = t2 && t3;
		t3 = qc::VR_NPL_Total (qk::AID_NAILS);
		F (OFS_RETURN) = qc::VR_NPL_Total (qk::AID_LAVA_NAILS);
		bi::sprintf (QS ("a plain shot: nails %g -> %g, lava nails %g -> %g"),
		             G->vr_npl_nails0,
		             t3,
		             G->vr_npl_lava0,
		             F (OFS_RETURN));
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// (immersive reloading is the headset's)
		if (G->vr_npl_flat != 0.0f)
		{
			qc::VR_NPL_End ();
			return;
		}
		bi::cvar_set (QS ("vr_reload_mode_npistol"), QS ("3"));
		qc::VR_NPL_Give ();
		qc::VR_NPL_Next ();
		return;
	}
	if (G->vr_npl_step == 7.0f)
	{
		if (G->vr_npl_frames < 3.0f)
		{
			return;
		}
		qc::VR_NPL_NewMag (1.0f);
		// (the main hand's weapon button: its press, refused: ammomags)
		bi::localcmd (QS ("impulse 43\n"));
		qc::VR_NPL_Next ();
		return;
	}
	if (G->vr_npl_step == 8.0f)
	{
		if (G->vr_npl_frames < 10.0f)
		{
			return;
		}
		// VR_Test_Check(!lava && VR_NPL_NewMag(FALSE) == world && !(VRGetEntWeaponFlags(p, cVR_MainHand) & QVR_WPNFLAG_NOMAG),
		t2 = !lava;
		if (QI (t2))
		{
			int t96 = qc::VR_NPL_NewMag (0.0f).ofs ();
			t3 = t96 == G->world.ofs ();
		}
		qc::VR_Test_Check (float (t2 && t3 &&
		                          !(float)((int)(E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f)) &
		                                   (int)qk::QVR_WPNFLAG_NOMAG)),
		                   QS ("immersive: the button refused (the magazine loaded sets the ammo), its magazine kept in"));
		qc::VR_NPL_Next ();
		return;
	}
	if (G->vr_npl_step == 9.0f)
	{
		// (the pouch's kinds: VR_Reload_PlayerFrame)
		if (G->vr_npl_frames < 3.0f)
		{
			return;
		}
		t2 = ((E (p)->vr_pouch_aid == qk::AID_NAILS) && (E (p)->vr_pouch_kind == 18.0f)) && E (p)->vr_pouch_kind2 == 26.0f;
		bi::sprintf (QS ("the pouch in halves: nail pistol magazines right, lava ones left (kinds %g, %g: want 18, 26)"),
		             E (p)->vr_pouch_kind,
		             E (p)->vr_pouch_kind2);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
		int r = qc::VR_Reload_MakeRound (WID_NAILPISTOL,
		                                 qk::AID_LAVA_NAILS,
		                                 F (OFS_RETURN),
		                                 E (p)->origin + glm::vec3 (0.0f, 0.0f, 40.0f),
		                                 glm::vec3 (0.0f, 0.0f, 0.0f))
		            .ofs ();
		t2 = E (r)->skin == 1.0f && QCPP_SEQ (E (r)->model, QS ("progs/vr_mag_npistol.mdl"));
		bi::sprintf (QS ("a lava magazine: %s skin %g (want 1)"), E (r)->model.bits (), E (r)->skin);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, 0.0f);
		qc::VRSetEntWeaponFlags (Ent (p),
		                         qk::cVR_MainHand,
		                         (float)((int)(E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f)) |
		                                 (int)qk::QVR_WPNFLAG_NOMAG));
		qc::VR_Reload_SeatMagInto (qk::cVR_MainHand, Ent (r), 0.0f);
		// VR_Test_Check(VRGetEntWeaponFlags(p, cVR_MainHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO,
		float t8 = (float)((int)(E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f)) & 1);
		bi::sprintf (QS ("the lava magazine seated: lava nails (%s)"), E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		qc::VR_NPL_End ();
		return;
	}
}

// vr_nplava_test.qc:255
void VR_NPL_Begin ()
{
	QCPP_FN (VR_NPL_Begin);
	G->vr_npt_player = Ent (bi::find (G->world, fld::classname, QS ("player")).ofs ());
	if (!G->vr_npt_player)
	{
		bi::dprint (QS ("nplava: no player\n"));
		return;
	}
	qc::VR_Test_Begin (QS ("nplava"));
	if (!QI (G->vr_have_lava))
	{
		qc::VR_Test_Check (0.0f, QS ("no lava nails here (Rogue's lava spike model)"));
		qc::VR_Test_Verdict ();
		return;
	}
	G->vr_npl_flat = qc::VR_FlatPlay (G->vr_npt_player);
	G->vr_npl_mode = qbi::cvar_hget (G->cvarh_vr_reload_mode_npistol);
	G->vr_npl_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
	// (the mock's hands keep what they hold)
	bi::cvar_set (QS ("vr_weapon_grip_mode"), QS ("1"));
	G->vr_npt_player.set (&qfields::flags, (float)((int)E (G->vr_npt_player)->flags | (int)qk::FL_NOTARGET));
	qc::VR_NPT_Freeze (1.0f);
	G->vr_npl_step = 0.0f;
	G->vr_npl_frames = 0.0f;
	G->vr_npl_on = 1.0f;
}

// vr_nplava_test.qc:278
float VR_NPL_Tick ()
{
	QCPP_FN (VR_NPL_Tick);
	if (!QI (G->vr_npl_on))
	{
		return 0.0f;
	}
	{
		const SelfScope selfScope (G->vr_npt_player);
		qc::VR_NPL_Frame ();
	}
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
