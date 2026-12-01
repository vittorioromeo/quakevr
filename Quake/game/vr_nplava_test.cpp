// vr_nplava_test.cpp -- the game code of QuakeC's vr_nplava_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/honey.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_nplava_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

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
} // namespace qb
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_lava_magazine_s_skin_g {75365}; // "a lava magazine: %s skin %g (want 1)"
constexpr game::StrImm a_lava_nail_s_damage_g {75359}; // "a lava nail's damage %g (want %g: vr_dmg_nailpistol %g x ..."
constexpr game::StrImm a_plain_shot_nails_g_g {75362}; // "a plain shot: nails %g -> %g, lava nails %g -> %g"
constexpr game::StrImm flat_play_n_ejected_the_magazine {75348}; // "flat play: N ejected the magazine (the gun empty)"
constexpr game::StrImm g_lava_nails_hit_the_box {75358}; // "%g lava nails hit the box"
constexpr game::StrImm immersive_the_button_refused_the {75363}; // "immersive: the button refused (the magazine loaded sets t..."
constexpr game::StrImm impulse_43_nl {59865}; // "impulse 43\n"
constexpr game::StrImm it_starts_on_its_nails_s {75351}; // "it starts on its nails (%s)"
constexpr game::StrImm its_ammo_the_lava_nails_ammo {75354}; // "its ammo the lava nails (ammo id %g)"
constexpr game::StrImm its_button_pressed {75353}; // "its button pressed"
constexpr game::StrImm lava_nails_g_g_nails_g {75357}; // "lava nails %g -> %g, nails %g -> %g (want 3 lava used, no..."
constexpr game::StrImm n {56270}; // "N"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54936}; // "-1"
constexpr game::StrImm n1_2 {54853}; // "1"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm no_lava_nails_here_rogue_s {75369}; // "no lava nails here (Rogue's lava spike model)"
constexpr game::StrImm nplava {75368}; // "nplava"
constexpr game::StrImm nplava_no_player_nl {75367}; // "nplava: no player\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pressed_again_its_nails_its_own {75361}; // "pressed again: its nails, its own look (%s)"
constexpr game::StrImm progs_v_nailpistol_lava_mdl {54143}; // "progs/v_nailpistol_lava.mdl"
constexpr game::StrImm progs_v_nailpistol_mdl {54142}; // "progs/v_nailpistol.mdl"
constexpr game::StrImm progs_vr_mag_npistol_mdl {54699}; // "progs/vr_mag_npistol.mdl"
constexpr game::StrImm s_its_lava_nails_its_lava {75352}; // "%s: its lava nails, its lava look (%s)"
constexpr game::StrImm step_g_timed_out {60943}; // "step %g timed out"
constexpr game::StrImm the_box_took_g_want_g {75360}; // "the box took %g (want %g)"
constexpr game::StrImm the_lava_magazine_seated_lava_nails {75366}; // "the lava magazine seated: lava nails (%s)"
constexpr game::StrImm the_nail_pistol_has_another_ammo {75350}; // "the nail pistol has another ammo (its lava nails) to swit..."
constexpr game::StrImm the_pouch_in_halves_nail_pistol {75364}; // "the pouch in halves: nail pistol magazines right, lava on..."
constexpr game::StrImm three_pulls_g_lava_nails_fired {75356}; // "three pulls: %g lava nails fired"
constexpr game::StrImm vr_mock_hand_main_0_03 {75349}; // "vr_mock_hand main 0.03 1.69 -0.20 70 0 0\n"
constexpr game::StrImm vr_mock_hand_to_off_wbutton {75346}; // "vr_mock_hand_to off wbutton front 6\n"
constexpr game::StrImm vr_mock_hand_to_off_wbutton_2 {75347}; // "vr_mock_hand_to off wbutton front 1\n"
constexpr game::StrImm vr_mock_hand_to_off_wbutton_3 {75355}; // "vr_mock_hand_to off wbutton front 9\n"
constexpr game::StrImm vr_mock_key_n_down_nl {75344}; // "vr_mock_key n down\n"
constexpr game::StrImm vr_mock_key_n_up_nl {75345}; // "vr_mock_key n up\n"
constexpr game::StrImm vr_reload_mode_npistol {52938}; // "vr_reload_mode_npistol"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_nplava_test.qc:21
void VR_NPL_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPL_Next);
	// void() VR_NPL_Next = { vr_npl_step++; vr_npl_frames = 0; };
	G->vr_npl_step = G->vr_npl_step + 1.0f;
	G->vr_npl_frames = 0.0f;
}

// vr_nplava_test.qc:24
void VR_NPL_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPL_End);
	// VR_NPT_Trigger(0);
	qc::VR_NPT_Trigger (0.0f);
	// if(vr_np_target) { remove(vr_np_target); vr_np_target = world; }
	if (G->vr_np_target)
	{
		bi::remove (G->vr_np_target);
		G->vr_np_target = G->world;
	}
	// cvar_set("vr_reload_mode_npistol", ftos(vr_npl_mode));
	bi::cvar_set (qstr::vr_reload_mode_npistol, Str (QI (bi::ftos (G->vr_npl_mode).bits ())));
	// cvar_set("vr_weapon_grip_mode", ftos(vr_npl_grip));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_npl_grip).bits ())));
	// VR_NPT_Freeze(FALSE);
	qc::VR_NPT_Freeze (G->cVR_OffHand);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_npl_on = FALSE;
	G->vr_npl_on = G->cVR_OffHand;
	// };
}

// vr_nplava_test.qc:37
void VR_NPL_Press (float xFrame)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPL_Press);
	// if(vr_npl_flat)
	if (G->vr_npl_flat != 0.0f)
	{
		// if(xFrame == 1) localcmd("vr_mock_key n down\n");
		if (xFrame == 1.0f)
		{
			bi::localcmd (qstr::vr_mock_key_n_down_nl);
		}
		// if(xFrame == 4) localcmd("vr_mock_key n up\n");
		if (xFrame == 4.0f)
		{
			bi::localcmd (qstr::vr_mock_key_n_up_nl);
		}
		// return;
		return;
	}
	// if(xFrame == 1) localcmd("vr_mock_hand_to off wbutton front 6\n");
	if (xFrame == 1.0f)
	{
		bi::localcmd (qstr::vr_mock_hand_to_off_wbutton);
	}
	// if(xFrame == 6) localcmd("vr_mock_hand_to off wbutton front 1\n");
	if (xFrame == 6.0f)
	{
		bi::localcmd (qstr::vr_mock_hand_to_off_wbutton_2);
	}
	// };
}

// vr_nplava_test.qc:52
Ent VR_NPL_NewMag (float xMark)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPL_NewMag);
	int e;
	// entity e = find(world, classname, VR_RELOAD_MAGCLASS);
	e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(xMark) { e.vr_npl_seen = TRUE; }
		if (xMark != 0.0f)
		{
			Ent (e).set (&qfields::vr_npl_seen, G->TRUE_);
			// else if(e.vr_ammo_wid == WID_NAILPISTOL && !e.vr_npl_seen) { return e; }
		}
		else
		{
			if (E (e)->vr_ammo_wid == 29.0f && !E (e)->vr_npl_seen)
			{
				return Ent (e);
			}
			// e = find(e, classname, VR_RELOAD_MAGCLASS);
		}
		e = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_nplava_test.qc:65
void VR_NPL_Give ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPL_Give);
	int p;
	// entity p = vr_npt_player;
	p = G->vr_npt_player.ofs ();
	// VR_WeaponUtil_EntAddWeapon(p, WID_NAILPISTOL);
	qc::VR_WeaponUtil_EntAddWeapon (Ent (p), 29.0f);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
	F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
	qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 29.0f, 0.0f, F (OFS_RETURN));
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope {Ent (p)};
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// self = os;
	}
	// p.ammo_nails = 50;
	Ent (p).set (&qfields::ammo_nails, 50.0f);
	// p.ammo_lava_nails = 30;
	Ent (p).set (&qfields::ammo_lava_nails, 30.0f);
	// };
}

// vr_nplava_test.qc:79
float VR_NPL_Total (float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPL_Total);
	float aid, clip, ternary, ternary_77504, t0, t2, t5;
	int p;
	// entity p = vr_npt_player;
	p = G->vr_npt_player.ofs ();
	// float aid = WeaponIdToAmmoId(WID_NAILPISTOL, VRGetEntWeaponFlags(p, cVR_MainHand));
	t0 = E (p)->weaponflags;
	aid = qc::WeaponIdToAmmoId (29.0f, t0 + (E (p)->weaponflags2 * 0.0f));
	// float clip = (VRGetEntWeaponFlags(p, cVR_MainHand) & QVR_WPNFLAG_NOMAG) ? 0 : VRGetEntWeaponClip(p, cVR_MainHand);
	t2 = E (p)->weaponflags;
	if ((float)((int)(t2 + (E (p)->weaponflags2 * 0.0f)) & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qc::VRGetEntWeaponClip (Ent (p), G->TRUE_);
	}
	clip = ternary;
	// return VR_AmmoUtil_GetAmmoCountByAmmoId(p, xAid) + (aid == xAid ? clip : 0);
	t5 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (p), xAid);
	if (aid == xAid)
	{
		ternary_77504 = clip;
	}
	else
	{
		ternary_77504 = 0.0f;
	}
	return t5 + ternary_77504;
}

// vr_nplava_test.qc:90
float VR_NPL_Ready ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPL_Ready);
	float flags, aid, n, t0, t2;
	int p;
	// entity p = vr_npt_player;
	p = G->vr_npt_player.ofs ();
	// float flags = VRGetEntWeaponFlags(p, cVR_MainHand);
	t0 = E (p)->weaponflags;
	flags = t0 + (E (p)->weaponflags2 * 0.0f);
	// if(!vr_npl_flat || (VRGetEntWeaponClip(p, cVR_MainHand) >= 1 && !(flags & QVR_WPNFLAG_NOMAG)))
	if (!G->vr_npl_flat || (qc::VRGetEntWeaponClip (Ent (p), G->TRUE_) >= 1.0f &&
	                        !(float)((int)flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// VR_Test_Check((flags & QVR_WPNFLAG_NOMAG) != 0, "flat play: N ejected the magazine (the gun empty)");
	qc::VR_Test_Check (float ((float)((int)flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f),
	                   qstr::flat_play_n_ejected_the_magazine);
	// float aid = WeaponIdToAmmoId(WID_NAILPISTOL, flags);
	aid = qc::WeaponIdToAmmoId (29.0f, flags);
	// float n = min(VR_NailPistol_MagSize(), VR_AmmoUtil_GetAmmoCountByAmmoId(p, aid));
	t2 = qc::VR_NailPistol_MagSize ();
	n = qbi::min_ (t2, qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (p), aid));
	// VR_AmmoUtil_AddAmmoCountByAmmoId(p, aid, -n);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (Ent (p), aid, 0.0f - n);
	// VRSetEntWeaponClip(p, cVR_MainHand, n);
	qc::VRSetEntWeaponClip (Ent (p), G->TRUE_, n);
	// VRSetEntWeaponFlags(p, cVR_MainHand, flags - QVR_WPNFLAG_NOMAG);
	qc::VRSetEntWeaponFlags (Ent (p), G->TRUE_, flags - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// return FALSE;
	return 0.0f;
}

// vr_nplava_test.qc:107
void VR_NPL_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPL_Frame);
	float t5 = F (77514); // (read before written on a path: the VM's slot)
	float lava, ph, shots, each, dealt, t0, t2, t3, t4, t6, t8;
	int p, ternary, ternary_77503, r;
	// entity p = vr_npt_player;
	p = G->vr_npt_player.ofs ();
	// vr_npl_frames++;
	G->vr_npl_frames = G->vr_npl_frames + 1.0f;
	// if(vr_npl_frames > 300)
	if (G->vr_npl_frames > 300.0f)
	{
		// VR_Test_Check(FALSE, sprintf("step %g timed out", vr_npl_step));
		bi::sprintf (qstr::step_g_timed_out, G->vr_npl_step);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_NPL_End();
		qc::VR_NPL_End ();
		// return;
		return;
	}
	// float lava = VRGetEntWeaponFlags(p, cVR_MainHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO;
	t0 = E (p)->weaponflags;
	t3 = t0 + (E (p)->weaponflags2 * 0.0f);
	lava = (float)((int)t3 & (int)G->TRUE_);
	// if(vr_npl_step == 0)
	if (G->vr_npl_step == 0.0f)
	{
		// cvar_set("vr_reload_mode_npistol", vr_npl_flat ? "-1" : "0"); // (flat play: its own reload, R)
		if (G->vr_npl_flat != 0.0f)
		{
			ternary = qstr::n1.id ();
		}
		else
		{
			ternary = qstr::n0.id ();
		}
		bi::cvar_set (qstr::vr_reload_mode_npistol, Str (ternary));
		// if(!vr_npl_flat) localcmd("vr_mock_hand main 0.03 1.69 -0.20 70 0 0\n"); // (aimed ahead: npaim's first pose)
		if (!QI (G->vr_npl_flat))
		{
			bi::localcmd (qstr::vr_mock_hand_main_0_03);
		}
		// VR_NPL_Give();
		qc::VR_NPL_Give ();
		// VR_NPL_Next();
		qc::VR_NPL_Next ();
		// return;
		return;
	}
	// if(vr_npl_step == 1)
	if (G->vr_npl_step == 1.0f)
	{
		// if(vr_npl_frames < 3) return;
		if (G->vr_npl_frames < 3.0f)
		{
			return;
		}
		// entity os1 = self;
		// self = p;
		{
			const SelfScope selfScope {Ent (p)};
			// VR_Test_Check(VR_HasOtherAmmo(cVR_MainHand), "the nail pistol has another ammo (its lava nails) to switch to");
			qc::VR_Test_Check (qc::VR_HasOtherAmmo (game::self (), G->TRUE_), qstr::the_nail_pistol_has_another_ammo);
			// self = os1;
		}
		// VR_Test_Check(!lava && p.weaponmodel == "progs/v_nailpistol.mdl", sprintf("it starts on its nails (%s)", p.weaponmodel));
		t2 = !lava;
		if (QI (t2))
		{
			t3 = QCPP_SEQ (E (p)->weaponmodel, qstr::progs_v_nailpistol_mdl);
		}
		t2 = t2 && t3;
		bi::sprintf (qstr::it_starts_on_its_nails_s, E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VR_NPL_Next();
		qc::VR_NPL_Next ();
		// return;
		return;
	}
	// if(vr_npl_step == 2)
	if (G->vr_npl_step == 2.0f)
	{
		// VR_NPL_Press(vr_npl_frames);
		qc::VR_NPL_Press (G->vr_npl_frames);
		// if(!lava || vr_npl_frames < 8) return; // (the key let go, or the finger in, first)
		if ((!lava) || (G->vr_npl_frames < 8.0f))
		{
			return;
		}
		// VR_Test_Check(p.weaponmodel == "progs/v_nailpistol_lava.mdl", sprintf("%s: its lava nails, its lava look (%s)",
		t2 = QCPP_SEQ (E (p)->weaponmodel, qstr::progs_v_nailpistol_lava_mdl);
		// vr_npl_flat ? "N" : "its button pressed", p.weaponmodel));
		if (G->vr_npl_flat != 0.0f)
		{
			ternary_77503 = qstr::n.id ();
		}
		else
		{
			ternary_77503 = qstr::its_button_pressed.id ();
		}
		bi::sprintf (qstr::s_its_lava_nails_its_lava, ternary_77503, E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(p.currentammo == AID_LAVA_NAILS, sprintf("its ammo the lava nails (ammo id %g)", p.currentammo));
		t2 = E (p)->currentammo == G->AID_LAVA_NAILS_;
		bi::sprintf (qstr::its_ammo_the_lava_nails_ammo, E (p)->currentammo);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// if(!vr_npl_flat) localcmd("vr_mock_hand_to off wbutton front 9\n"); // (the finger away again)
		if (!QI (G->vr_npl_flat))
		{
			bi::localcmd (qstr::vr_mock_hand_to_off_wbutton_3);
		}
		// VR_NPL_Next();
		qc::VR_NPL_Next ();
		// return;
		return;
	}
	// if(vr_npl_step == 3)
	if (G->vr_npl_step == 3.0f)
	{
		// if(!VR_NPL_Ready() || vr_npl_frames < 50) return; // (the finger out of the button's reach; a seated magazine racked)
		t2 = !qc::VR_NPL_Ready ();
		if (t2 || (G->vr_npl_frames < 50.0f))
		{
			return;
		}
		// VR_NPT_Target(64);
		qc::VR_NPT_Target (64.0f);
		// vr_npl_nails0 = VR_NPL_Total(AID_NAILS);
		G->vr_npl_nails0 = qc::VR_NPL_Total (G->VR_ATT_DAGGER_);
		// vr_npl_lava0 = VR_NPL_Total(AID_LAVA_NAILS);
		G->vr_npl_lava0 = qc::VR_NPL_Total (G->AID_LAVA_NAILS_);
		// vr_npl_health0 = vr_np_target.health;
		G->vr_npl_health0 = E (G->vr_np_target)->health;
		// vr_npl_shots0 = vr_np_lavashots;
		G->vr_npl_shots0 = G->vr_np_lavashots;
		// vr_np_lavahits = 0;
		G->vr_np_lavahits = 0.0f;
		// vr_npl_pulls = 0;
		G->vr_npl_pulls = 0.0f;
		// VR_NPL_Next();
		qc::VR_NPL_Next ();
		// return;
		return;
	}
	// if(vr_npl_step == 4)
	if (G->vr_npl_step == 4.0f)
	{
		// float ph = vr_npl_frames % 34;
		ph = qc::mod (G->vr_npl_frames, 34.0f);
		// if(vr_npl_pulls < 3)
		if (G->vr_npl_pulls < 3.0f)
		{
			// if(ph == 1) { VR_NPT_Trigger(1); }
			if (ph == 1.0f)
			{
				qc::VR_NPT_Trigger (1.0f);
			}
			// if(ph == 5) { VR_NPT_Trigger(0); vr_npl_pulls++; }
			if (ph == 5.0f)
			{
				qc::VR_NPT_Trigger (0.0f);
				G->vr_npl_pulls = G->vr_npl_pulls + 1.0f;
			}
			// return;
			return;
		}
		// if(vr_np_lavahits < 3 && vr_npl_frames < 200) return; // (the last nail's flight)
		t3 = G->vr_npl_frames < 200.0f;
		if ((G->vr_np_lavahits < 3.0f) && t3)
		{
			return;
		}
		// float shots = vr_np_lavashots - vr_npl_shots0;
		shots = G->vr_np_lavashots - G->vr_npl_shots0;
		// float each = cvar_hget(cvarh_vr_dmg_nailpistol) * cvar_hget(cvarh_vr_dmg_lava_nail) / max(1, cvar_hget(cvarh_vr_dmg_nail));
		t2 = qbi::cvar_hget (G->cvarh_vr_dmg_nailpistol);
		t2 = t2 * qbi::cvar_hget (G->cvarh_vr_dmg_lava_nail);
		each = t2 / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_dmg_nail));
		// float dealt = vr_npl_health0 - vr_np_target.health;
		dealt = G->vr_npl_health0 - E (G->vr_np_target)->health;
		// VR_Test_Check(shots == 3, sprintf("three pulls: %g lava nails fired", shots));
		t2 = shots == 3.0f;
		bi::sprintf (qstr::three_pulls_g_lava_nails_fired, shots);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_npl_lava0 - VR_NPL_Total(AID_LAVA_NAILS) == 3 && VR_NPL_Total(AID_NAILS) == vr_npl_nails0,
		F (OFS_RETURN) = qc::VR_NPL_Total (G->AID_LAVA_NAILS_);
		t2 = (G->vr_npl_lava0 - F (OFS_RETURN)) == 3.0f;
		if (QI (t2))
		{
			F (OFS_RETURN) = qc::VR_NPL_Total (G->VR_ATT_DAGGER_);
			t3 = F (OFS_RETURN) == G->vr_npl_nails0;
		}
		t2 = t2 && t3;
		// VR_NPL_Total(AID_LAVA_NAILS), vr_npl_nails0, VR_NPL_Total(AID_NAILS)));
		F (OFS_RETURN) = qc::VR_NPL_Total (G->AID_LAVA_NAILS_);
		t3 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_NPL_Total (G->VR_ATT_DAGGER_);
		bi::sprintf (qstr::lava_nails_g_g_nails_g, G->vr_npl_lava0, t3, G->vr_npl_nails0, F (OFS_RETURN));
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_np_lavahits == 3, sprintf("%g lava nails hit the box", vr_np_lavahits));
		t2 = G->vr_np_lavahits == 3.0f;
		bi::sprintf (qstr::g_lava_nails_hit_the_box, G->vr_np_lavahits);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(fabs(vr_np_lastdmg - each) < 0.01, sprintf("a lava nail's damage %g (want %g: vr_dmg_nailpistol %g x lava %g / nail %g)",
		t2 = qbi::fabs (G->vr_np_lastdmg - each) < 0.00999999978f;
		// vr_np_lastdmg, each, cvar_hget(cvarh_vr_dmg_nailpistol), cvar_hget(cvarh_vr_dmg_lava_nail), cvar_hget(cvarh_vr_dmg_nail)));
		t3 = qbi::cvar_hget (G->cvarh_vr_dmg_nailpistol);
		t4 = qbi::cvar_hget (G->cvarh_vr_dmg_lava_nail);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dmg_nail);
		bi::sprintf (qstr::a_lava_nail_s_damage_g, G->vr_np_lastdmg, each, t3, t4, F (OFS_RETURN));
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(fabs(dealt - 3 * each * vr_np_lastfactor) < 0.05, sprintf("the box took %g (want %g)", dealt, 3 * each * vr_np_lastfactor));
		t2 = qbi::fabs (dealt - ((3.0f * each) * G->vr_np_lastfactor)) < 0.0500000007f;
		bi::sprintf (qstr::the_box_took_g_want_g, dealt, (3.0f * each) * G->vr_np_lastfactor);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// remove(vr_np_target);
		bi::remove (G->vr_np_target);
		// vr_np_target = world;
		G->vr_np_target = G->world;
		// VR_NPL_Next();
		qc::VR_NPL_Next ();
		// return;
		return;
	}
	// if(vr_npl_step == 5)
	if (G->vr_npl_step == 5.0f)
	{
		// VR_NPL_Press(vr_npl_frames);
		qc::VR_NPL_Press (G->vr_npl_frames);
		// if(lava || vr_npl_frames < 8) return;
		if (lava || (G->vr_npl_frames < 8.0f))
		{
			return;
		}
		// VR_Test_Check(p.weaponmodel == "progs/v_nailpistol.mdl", sprintf("pressed again: its nails, its own look (%s)", p.weaponmodel));
		t2 = QCPP_SEQ (E (p)->weaponmodel, qstr::progs_v_nailpistol_mdl);
		bi::sprintf (qstr::pressed_again_its_nails_its_own, E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// if(!vr_npl_flat) localcmd("vr_mock_hand_to off wbutton front 9\n");
		if (!QI (G->vr_npl_flat))
		{
			bi::localcmd (qstr::vr_mock_hand_to_off_wbutton_3);
		}
		// vr_npl_pulls = 0;
		G->vr_npl_pulls = 0.0f;
		// VR_NPL_Next();
		qc::VR_NPL_Next ();
		// return;
		return;
	}
	// if(vr_npl_step == 6)
	if (G->vr_npl_step == 6.0f)
	{
		// if(!vr_npl_pulls)
		if (!QI (G->vr_npl_pulls))
		{
			// if(vr_npl_frames < 12 || !VR_NPL_Ready()) return;
			t2 = G->vr_npl_frames < 12.0f;
			if (!QI (t2))
			{
				t3 = !qc::VR_NPL_Ready ();
			}
			if (t2 || t3)
			{
				return;
			}
			// vr_npl_nails0 = VR_NPL_Total(AID_NAILS);
			G->vr_npl_nails0 = qc::VR_NPL_Total (G->VR_ATT_DAGGER_);
			// vr_npl_lava0 = VR_NPL_Total(AID_LAVA_NAILS);
			G->vr_npl_lava0 = qc::VR_NPL_Total (G->AID_LAVA_NAILS_);
			// vr_npl_pulls = vr_npl_frames;
			G->vr_npl_pulls = G->vr_npl_frames;
		}
		// if(vr_npl_frames == vr_npl_pulls + 40) VR_NPT_Trigger(1); // (a magazine just seated: its slide racks first)
		if (G->vr_npl_frames == (G->vr_npl_pulls + 40.0f))
		{
			qc::VR_NPT_Trigger (1.0f);
		}
		// if(vr_npl_frames == vr_npl_pulls + 44) VR_NPT_Trigger(0);
		if (G->vr_npl_frames == (G->vr_npl_pulls + 44.0f))
		{
			qc::VR_NPT_Trigger (0.0f);
		}
		// if(vr_npl_frames < vr_npl_pulls + 70) return;
		if (G->vr_npl_frames < (G->vr_npl_pulls + 70.0f))
		{
			return;
		}
		// VR_Test_Check(vr_npl_nails0 - VR_NPL_Total(AID_NAILS) == 1 && VR_NPL_Total(AID_LAVA_NAILS) == vr_npl_lava0,
		F (OFS_RETURN) = qc::VR_NPL_Total (G->VR_ATT_DAGGER_);
		t2 = (G->vr_npl_nails0 - F (OFS_RETURN)) == 1.0f;
		if (QI (t2))
		{
			F (OFS_RETURN) = qc::VR_NPL_Total (G->AID_LAVA_NAILS_);
			t3 = F (OFS_RETURN) == G->vr_npl_lava0;
		}
		t2 = t2 && t3;
		// sprintf("a plain shot: nails %g -> %g, lava nails %g -> %g", vr_npl_nails0, VR_NPL_Total(AID_NAILS), vr_npl_lava0,
		F (OFS_RETURN) = qc::VR_NPL_Total (G->VR_ATT_DAGGER_);
		// VR_NPL_Total(AID_LAVA_NAILS)));
		t3 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_NPL_Total (G->AID_LAVA_NAILS_);
		bi::sprintf (qstr::a_plain_shot_nails_g_g, G->vr_npl_nails0, t3, G->vr_npl_lava0, F (OFS_RETURN));
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// if(vr_npl_flat) { VR_NPL_End(); return; } // (immersive reloading is the headset's)
		if (G->vr_npl_flat != 0.0f)
		{
			qc::VR_NPL_End ();
			return;
		}
		// cvar_set("vr_reload_mode_npistol", "3");
		bi::cvar_set (qstr::vr_reload_mode_npistol, qstr::n3);
		// VR_NPL_Give();
		qc::VR_NPL_Give ();
		// VR_NPL_Next();
		qc::VR_NPL_Next ();
		// return;
		return;
	}
	// if(vr_npl_step == 7)
	if (G->vr_npl_step == 7.0f)
	{
		// if(vr_npl_frames < 3) return;
		if (G->vr_npl_frames < 3.0f)
		{
			return;
		}
		// VR_NPL_NewMag(TRUE);
		qc::VR_NPL_NewMag (G->TRUE_);
		// localcmd("impulse 43\n"); // (the main hand's weapon button: its press, refused: ammomags)
		bi::localcmd (qstr::impulse_43_nl);
		// VR_NPL_Next();
		qc::VR_NPL_Next ();
		// return;
		return;
	}
	// if(vr_npl_step == 8)
	if (G->vr_npl_step == 8.0f)
	{
		// if(vr_npl_frames < 10) return;
		if (G->vr_npl_frames < 10.0f)
		{
			return;
		}
		// VR_Test_Check(!lava && VR_NPL_NewMag(FALSE) == world && !(VRGetEntWeaponFlags(p, cVR_MainHand) & QVR_WPNFLAG_NOMAG),
		t2 = !lava;
		if (QI (t2))
		{
			I (OFS_RETURN) = qc::VR_NPL_NewMag (G->cVR_OffHand).ofs ();
			t3 = I (OFS_RETURN) == G->world.ofs ();
		}
		t2 = t2 && t3;
		if (QI (t2))
		{
			t3 = E (p)->weaponflags;
			t5 = !(float)((int)(t3 + (E (p)->weaponflags2 * 0.0f)) & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		// "immersive: the button refused (the magazine loaded sets the ammo), its magazine kept in");
		qc::VR_Test_Check (float (t2 && t5), qstr::immersive_the_button_refused_the);
		// VR_NPL_Next();
		qc::VR_NPL_Next ();
		// return;
		return;
	}
	// if(vr_npl_step == 9)
	if (G->vr_npl_step == 9.0f)
	{
		// if(vr_npl_frames < 3) return; // (the pouch's kinds: VR_Reload_PlayerFrame)
		if (G->vr_npl_frames < 3.0f)
		{
			return;
		}
		// VR_Test_Check(p.vr_pouch_aid == AID_NAILS && p.vr_pouch_kind == 2 + 16 && p.vr_pouch_kind2 == 2 + 16 + 8,
		t2 = E (p)->vr_pouch_aid == G->VR_ATT_DAGGER_;
		if (QI (t2))
		{
			t5 = E (p)->vr_pouch_kind == 18.0f;
		}
		t2 = (t2 && t5) && E (p)->vr_pouch_kind2 == 26.0f;
		// p.vr_pouch_kind, p.vr_pouch_kind2));
		bi::sprintf (qstr::the_pouch_in_halves_nail_pistol, E (p)->vr_pouch_kind, E (p)->vr_pouch_kind2);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// entity r = VR_Reload_MakeRound(WID_NAILPISTOL, AID_LAVA_NAILS, VR_NailPistol_MagSize(), p.origin + '0 0 40', '0 0 0');
		F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
		r = qc::VR_Reload_MakeRound (29.0f,
		                             G->AID_LAVA_NAILS_,
		                             F (OFS_RETURN),
		                             E (p)->origin + glm::vec3 (0.0f, 0.0f, 40.0f),
		                             glm::vec3 (0.0f, 0.0f, 0.0f))
		        .ofs ();
		// VR_Test_Check(r.skin == 1 && r.model == "progs/vr_mag_npistol.mdl", sprintf("a lava magazine: %s skin %g (want 1)", r.model, r.skin));
		t2 = E (r)->skin == 1.0f && QCPP_SEQ (E (r)->model, qstr::progs_vr_mag_npistol_mdl);
		bi::sprintf (qstr::a_lava_magazine_s_skin_g, E (r)->model.bits (), E (r)->skin);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VRSetEntWeaponClip(p, cVR_MainHand, 0);
		qc::VRSetEntWeaponClip (Ent (p), G->TRUE_, 0.0f);
		// VRSetEntWeaponFlags(p, cVR_MainHand, VRGetEntWeaponFlags(p, cVR_MainHand) | QVR_WPNFLAG_NOMAG);
		t2 = E (p)->weaponflags;
		qc::VRSetEntWeaponFlags (Ent (p),
		                         G->TRUE_,
		                         (float)((int)(t2 + (E (p)->weaponflags2 * 0.0f)) |
		                                 (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		// VR_Reload_SeatMagInto(cVR_MainHand, r, FALSE);
		qc::VR_Reload_SeatMagInto (G->TRUE_, Ent (r), G->cVR_OffHand);
		// VR_Test_Check(VRGetEntWeaponFlags(p, cVR_MainHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO,
		t6 = E (p)->weaponflags;
		t8 = (float)((int)(t6 + (E (p)->weaponflags2 * 0.0f)) & (int)G->TRUE_);
		// sprintf("the lava magazine seated: lava nails (%s)", p.weaponmodel));
		bi::sprintf (qstr::the_lava_magazine_seated_lava_nails, E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		// VR_NPL_End();
		qc::VR_NPL_End ();
		// return;
		return;
	}
	// };
}

// vr_nplava_test.qc:255
void VR_NPL_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPL_Begin);
	// vr_npt_player = VR_Player();
	G->vr_npt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	// if(!vr_npt_player) { dprint("nplava: no player\n"); return; }
	if (!G->vr_npt_player)
	{
		bi::dprint (qstr::nplava_no_player_nl);
		return;
	}
	// VR_Test_Begin("nplava");
	qc::VR_Test_Begin (qstr::nplava);
	// if(!vr_have_lava)
	if (!QI (G->vr_have_lava))
	{
		// VR_Test_Check(FALSE, "no lava nails here (Rogue's lava spike model)");
		qc::VR_Test_Check (G->cVR_OffHand, qstr::no_lava_nails_here_rogue_s);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// vr_npl_flat = VR_FlatPlay(vr_npt_player);
	G->vr_npl_flat = qc::VR_FlatPlay (G->vr_npt_player);
	// vr_npl_mode = cvar_hget(cvarh_vr_reload_mode_npistol);
	G->vr_npl_mode = qbi::cvar_hget (G->cvarh_vr_reload_mode_npistol);
	// vr_npl_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
	G->vr_npl_grip = qbi::cvar_hget (G->cvarh_vr_weapon_grip_mode);
	// cvar_set("vr_weapon_grip_mode", "1"); // (the mock's hands keep what they hold)
	bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1_2);
	// vr_npt_player.flags = vr_npt_player.flags | FL_NOTARGET;
	G->vr_npt_player.set (&qfields::flags, (float)((int)E (G->vr_npt_player)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// VR_NPT_Freeze(TRUE);
	qc::VR_NPT_Freeze (G->TRUE_);
	// vr_npl_step = 0;
	G->vr_npl_step = 0.0f;
	// vr_npl_frames = 0;
	G->vr_npl_frames = 0.0f;
	// vr_npl_on = TRUE;
	G->vr_npl_on = G->TRUE_;
	// };
}

// vr_nplava_test.qc:278
float VR_NPL_Tick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPL_Tick);
	// if(!vr_npl_on) return FALSE;
	if (!QI (G->vr_npl_on))
	{
		return 0.0f;
	}
	// entity os = self;
	// self = vr_npt_player;
	{
		const SelfScope selfScope (G->vr_npt_player);
		// VR_NPL_Frame();
		qc::VR_NPL_Frame ();
		// self = os;
	}
	// return TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_NPL_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPL_Next ();
	QCPP_DONEG ();
}
void VR_NPL_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPL_End ();
	QCPP_DONEG ();
}
void VR_NPL_Press ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPL_Press (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_NPL_NewMag ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_NPL_NewMag (F (OFS_PARM0)).ofs ();
}
void VR_NPL_Give ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPL_Give ();
	QCPP_DONEG ();
}
void VR_NPL_Total ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NPL_Total (F (OFS_PARM0));
}
void VR_NPL_Ready ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NPL_Ready ();
}
void VR_NPL_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPL_Frame ();
	QCPP_DONEG ();
}
void VR_NPL_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPL_Begin ();
	QCPP_DONEG ();
}
void VR_NPL_Tick ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NPL_Tick ();
}
} // namespace qct

#endif // QVR_TESTS
