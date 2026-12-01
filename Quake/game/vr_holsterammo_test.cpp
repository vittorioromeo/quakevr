// vr_holsterammo_test.cpp -- the game code of QuakeC's vr_holsterammo_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_holsterammo_test.h"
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
constexpr int items = 58;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_HolsterAmmo_What = 3197;
constexpr int VR_HolsterAmmo_Setup = 3198;
constexpr int VR_HolsterAmmo_SlotOf = 3199;
constexpr int VR_HolsterAmmo_Expect = 3200;
constexpr int VR_HolsterAmmo_Test = 3201;
constexpr int VR_AmmoSwitch_ClearMags = 3202;
constexpr int VR_AmmoSwitch_OnlyMag = 3203;
constexpr int VR_AmmoSwitch_CheckMagGun = 3204;
constexpr int VR_AmmoSwitch_CheckRefused = 3205;
constexpr int VR_AmmoSwitch_Test = 3206;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm alt {57423}; // "alt"
constexpr game::StrImm ammoswitch_test {57430}; // "ammoswitch_test"
constexpr game::StrImm flat {57420}; // "flat"
constexpr game::StrImm flat_nailgun_mid_reload_trip_n {57432}; // "flat Nailgun mid-reload trip: N cancels trip, refunds 12 ..."
constexpr game::StrImm flat_nailgun_pending_empty_eject_delay {
    57431}; // "flat Nailgun pending empty-eject delay: N flushes and eje..."
constexpr game::StrImm flat_s_refunds_4_rockets_14 {57433}; // "flat %s: refunds 4 rockets (14), 0 multi-rockets, no unpa..."
constexpr game::StrImm flat_s_switching_back_preserves_14 {57434}; // "flat %s: switching back preserves 14 rockets"
constexpr game::StrImm holsterammo_test {57409}; // "holsterammo_test"
constexpr game::StrImm in {55792}; // "in"
constexpr game::StrImm let_go_at_a_holster_in {57410}; // "let go at a holster: in it with %g rounds"
constexpr game::StrImm mode_g_s {57406}; // "mode %g: %s"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54936}; // "-1"
constexpr game::StrImm n1_2 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n5_put_away_2_drawn {57412}; // "5 put away, 2 drawn"
constexpr game::StrImm out {57408}; // "OUT"
constexpr game::StrImm own {57424}; // "own"
constexpr game::StrImm quick_slots_the_copy_drawn_no {57419}; // "Quick Slots: the copy drawn, no clips, the reserve %g (%g)"
constexpr game::StrImm reached_let_go_at_a_holster {57411}; // "reached: let go at a holster, drawn by a grip there"
constexpr game::StrImm s_ejected_old_mag_aid_g {57425}; // "%s: ejected old mag (aid %g/%g, skin %g/%g, rounds %g/%g)"
constexpr game::StrImm s_firing_dry_with_0_target {57427}; // "%s: firing dry with 0 target ammo refuses cleanly"
constexpr game::StrImm s_gun_switched_without_mag_flags {57426}; // "%s: gun switched without mag (flags %g, model %s, clip %g..."
constexpr game::StrImm s_s_s_s_0_target {57422}; // "%s %s (%s -> %s, 0 target reserve)"
constexpr game::StrImm s_switching_back_with_no_mag {57428}; // "%s: switching back with no mag attached ejects nothing an..."
constexpr game::StrImm s_weapon_g_g_rounds_g {57407}; // "%s: weapon %g, %g rounds (%g before), magazine %s, reserv..."
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_holster_menu_s_swap_in {57417}; // "the holster menu's swap, in and out"
constexpr game::StrImm the_holsters_reload_g_rounds_g {57418}; // "the holsters' reload: %g rounds + %g reserve (%g + %g bef..."
constexpr game::StrImm the_wheel_s_empty_hand_its {57413}; // "the wheel's EMPTY HAND, its slot %g drawn by the other hand"
constexpr game::StrImm the_wheel_s_trade_and_back {57415}; // "the wheel's trade and back (slot %g)"
constexpr game::StrImm the_wheel_s_trade_the_shotgun {57414}; // "the wheel's trade: the shotgun drawn with %g shells (5)"
constexpr game::StrImm the_wheel_s_trade_the_shotgun_2 {57416}; // "the wheel's trade: the shotgun back in a holster with its..."
constexpr game::StrImm vr {57421}; // "VR"
constexpr game::StrImm vr_ammo_switch_empty_hand {51551}; // "vr_ammo_switch_empty_hand"
constexpr game::StrImm vr_flat_mag_eject {52230}; // "vr_flat_mag_eject"
constexpr game::StrImm vr_flat_reload {52240}; // "vr_flat_reload"
constexpr game::StrImm vr_holster_mode {52449}; // "vr_holster_mode"
constexpr game::StrImm vr_reload_mode {52933}; // "vr_reload_mode"
constexpr game::StrImm vr_reload_mode_light {52936}; // "vr_reload_mode_light"
constexpr game::StrImm vr_reload_mode_nail {52937}; // "vr_reload_mode_nail"
constexpr game::StrImm vr_reload_mode_shot {52942}; // "vr_reload_mode_shot"
constexpr game::StrImm vr_reload_mode_snail {52943}; // "vr_reload_mode_snail"
constexpr game::StrImm vr_s_s_immersive_reloading_refuses {57429}; // "VR %s (%s): immersive reloading refuses the switch, the r..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_holsterammo_test.qc:19
Str VR_HolsterAmmo_What (Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HolsterAmmo_What);
	// return sprintf("mode %g: %s", vr_hat_mode, what);
	return bi::sprintf (qstr::mode_g_s, G->vr_hat_mode, what);
}

// vr_holsterammo_test.qc:26
void VR_HolsterAmmo_Setup (Ent self, float xClip, float xNails)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HolsterAmmo_Setup);
	float i, hs;
	// for(float i = 0; i < 6; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 6.0f))
			break;
		// float hs = VR_FlatHolster_Hotspot(i);
		hs = qc::VR_FlatHolster_Hotspot (i);
		// setHolsterWeapon(hs, WID_FIST);
		qc::setHolsterWeapon (self, hs, 0.0f);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
		qc::setHolsterWeaponModel (self, hs, Str (QI (qc::WeaponIdToModel (0.0f, 0.0f).bits ())));
		// setHolsterWeaponFlags(hs, 0);
		qc::setHolsterWeaponFlags (self, hs, 0.0f);
		// VRSetEntHolsterWeaponInst(self, hs, world);
		qc::VRSetEntHolsterWeaponInst (self, hs, G->world);
		// }
		i = i + 1.0f;
	}
	// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (self, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(self, cVR_MainHand, WID_NAILGUN, 0, xClip);
	qc::VRGiveEntWeapon (self, G->TRUE_, 6.0f, 0.0f, xClip);
	// self.items = self.items | IT_NAILGUN | IT_SHOTGUN;
	self.set (&qfields::items,
	          (float)((int)(float)((int)self->items | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) | (int)G->TRUE_));
	// self.ammo_nails = xNails;
	self.set (&qfields::ammo_nails, xNails);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (self, G->TRUE_);
	// W_SetCurrentAmmoFor(cVR_OffHand);
	qc::W_SetCurrentAmmoFor (self, G->cVR_OffHand);
	// };
}

// vr_holsterammo_test.qc:45
float VR_HolsterAmmo_SlotOf (Ent self, float xWid)
{
	const FnFrame frame (fnum::VR_HolsterAmmo_SlotOf);
	float i;
	bool t0;
	// for(float i = 0; i < 6; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 6.0f))
			break;
		// if(getHolsterWeapon(VR_FlatHolster_Hotspot(i)) == xWid)
		t0 = qc::getHolsterWeapon (self, qc::VR_FlatHolster_Hotspot (i)) == xWid;
		if (t0)
		{
			// return i;
			return i;
		}
		// }
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_holsterammo_test.qc:58
void VR_HolsterAmmo_Expect (Ent self, float xHand, float xClip, float xNails, Str xPath)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HolsterAmmo_Expect);
	float wid, clip, nomag, t8, t9;
	int ternary;
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float clip = VRGetEntWeaponClip(self, xHand);
	clip = qc::VRGetEntWeaponClip (self, xHand);
	// float nomag = VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_NOMAG;
	nomag = (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) &
	                (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// VR_Test_Check(wid == WID_NAILGUN && clip == xClip && !nomag && self.ammo_nails == xNails,
	t8 = (wid == 6.0f) && (clip == xClip);
	t9 = !nomag;
	t8 = (t8 && t9) && self->ammo_nails == xNails;
	// wid, clip, xClip, nomag ? "OUT" : "in", self.ammo_nails, xNails)));
	if (nomag != 0.0f)
	{
		ternary = qstr::out.id ();
	}
	else
	{
		ternary = qstr::in.id ();
	}
	qc::VR_Test_Check (t8,
	                   Str (QI (
	                       qc::VR_HolsterAmmo_What (
	                           Str (QI (bi::sprintf (qstr::s_weapon_g_g_rounds_g, xPath, wid, clip, xClip, ternary, self->ammo_nails, xNails)
	                                        .bits ())))
	                           .bits ())));
	// };
}

// vr_holsterammo_test.qc:68
void VR_HolsterAmmo_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HolsterAmmo_Test);
	const Ent self = game::self ();
	float t1 = F (77512); // (read before written on a path: the VM's slot)
	float oldHolster, oldReload, oldNail, oldShot, clip, nails, at, shells, got, full, reloads, ternary, t0, t2, t3, t4, t5;
	// VR_Test_BeginFlags("holsterammo_test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::holsterammo_test, G->TRUE_);
	// float oldHolster = cvar_hget(cvarh_vr_holster_mode);
	oldHolster = qbi::cvar_hget (G->cvarh_vr_holster_mode);
	// float oldReload = cvar_hget(cvarh_vr_reload_mode);
	oldReload = qbi::cvar_hget (G->cvarh_vr_reload_mode);
	// float oldNail = cvar_hget(cvarh_vr_reload_mode_nail);
	oldNail = qbi::cvar_hget (G->cvarh_vr_reload_mode_nail);
	// float oldShot = cvar_hget(cvarh_vr_reload_mode_shot);
	oldShot = qbi::cvar_hget (G->cvarh_vr_reload_mode_shot);
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (G->cVR_OffHand).bits ())));
	// cvar_set("vr_reload_mode_nail", "-1");
	bi::cvar_set (qstr::vr_reload_mode_nail, qstr::n1);
	// cvar_set("vr_reload_mode_shot", "-1");
	bi::cvar_set (qstr::vr_reload_mode_shot, qstr::n1);
	// float clip = 17;
	clip = 17.0f;
	// float nails = 50;
	nails = 50.0f;
	// for(vr_hat_mode = 1; vr_hat_mode <= 3; vr_hat_mode++)
	G->vr_hat_mode = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(G->vr_hat_mode <= 3.0f))
			break;
		// cvar_set("vr_reload_mode", ftos(vr_hat_mode));
		bi::cvar_set (qstr::vr_reload_mode, Str (QI (bi::ftos (G->vr_hat_mode).bits ())));
		// VR_HolsterAmmo_Setup(clip, nails);
		qc::VR_HolsterAmmo_Setup (self, clip, nails);
		// VRLetGoAtHolster(self, cVR_MainHand, QVR_HS_RIGHT_HIP_HOLSTER, WID_NAILGUN, 0, TRUE);
		qc::VRLetGoAtHolster (self, G->self, G->TRUE_, G->QVR_HS_RIGHT_HIP_HOLSTER_, 6.0f, 0.0f, G->TRUE_);
		// VR_Test_Check(getHolsterWeapon(QVR_HS_RIGHT_HIP_HOLSTER) == WID_NAILGUN &&
		t0 = qc::getHolsterWeapon (self, G->QVR_HS_RIGHT_HIP_HOLSTER_) == 6.0f;
		if (QI (t0))
		{
			// VRGetEntHolsterWeaponInst(self, QVR_HS_RIGHT_HIP_HOLSTER).wi_clip == clip,
			t1 = E (qc::VRGetEntHolsterWeaponInst (G->self, G->QVR_HS_RIGHT_HIP_HOLSTER_))->wi_clip;
			t1 = t1 == clip;
		}
		t0 = t0 && t1;
		// VRGetEntHolsterWeaponInst(self, QVR_HS_RIGHT_HIP_HOLSTER).wi_clip)));
		I (OFS_RETURN) = qc::VR_HolsterAmmo_What (
		                     Str (QI (
		                         bi::sprintf (qstr::let_go_at_a_holster_in,
		                                      E (qc::VRGetEntHolsterWeaponInst (G->self, G->QVR_HS_RIGHT_HIP_HOLSTER_))->wi_clip)
		                             .bits ())))
		                     .id ();
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VRDrawHolsterWeapon(self, cVR_OffHand, QVR_HS_RIGHT_HIP_HOLSTER);
		qc::VRDrawHolsterWeapon (self, G->self, G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// VR_HolsterAmmo_Expect(cVR_OffHand, clip, nails, "reached: let go at a holster, drawn by a grip there");
		qc::VR_HolsterAmmo_Expect (self, G->cVR_OffHand, clip, nails, qstr::reached_let_go_at_a_holster);
		// VR_HolsterAmmo_Setup(clip, nails);
		qc::VR_HolsterAmmo_Setup (self, clip, nails);
		// VR_FlatHolster_Put(cVR_MainHand);
		qc::VR_FlatHolster_Put (G->TRUE_);
		// VR_FlatHolster_Cycle(cVR_MainHand);
		qc::VR_FlatHolster_Cycle (G->TRUE_);
		// VR_HolsterAmmo_Expect(cVR_MainHand, clip, nails, "5 put away, 2 drawn");
		qc::VR_HolsterAmmo_Expect (self, G->TRUE_, clip, nails, qstr::n5_put_away_2_drawn);
		// VR_HolsterAmmo_Setup(clip, nails);
		qc::VR_HolsterAmmo_Setup (self, clip, nails);
		// VR_Wheel_Pick(cVR_MainHand, -1);
		qc::VR_Wheel_Pick (G->TRUE_, -1.0f);
		// float at = VR_HolsterAmmo_SlotOf(WID_NAILGUN);
		at = qc::VR_HolsterAmmo_SlotOf (self, 6.0f);
		// VR_Wheel_Pick(cVR_OffHand, at);
		qc::VR_Wheel_Pick (G->cVR_OffHand, at);
		// VR_HolsterAmmo_Expect(cVR_OffHand, clip, nails, sprintf("the wheel's EMPTY HAND, its slot %g drawn by the other hand", at));
		bi::sprintf (qstr::the_wheel_s_empty_hand_its, at);
		qc::VR_HolsterAmmo_Expect (self, G->cVR_OffHand, clip, nails, Str (QI (F (OFS_RETURN))));
		// VR_HolsterAmmo_Setup(clip, nails);
		qc::VR_HolsterAmmo_Setup (self, clip, nails);
		// setHolsterWeapon(QVR_HS_RIGHT_SHOULDER_HOLSTER, WID_SHOTGUN);
		qc::setHolsterWeapon (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 4.0f);
		// setHolsterWeaponModel(QVR_HS_RIGHT_SHOULDER_HOLSTER, WeaponIdToModel(WID_SHOTGUN, 0));
		I (OFS_RETURN) = qc::WeaponIdToModel (4.0f, 0.0f).id ();
		qc::setHolsterWeaponModel (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (QI (F (OFS_RETURN))));
		// VRSetEntHolsterWeaponInst(self, QVR_HS_RIGHT_SHOULDER_HOLSTER, WeaponInst_New(5));
		I (OFS_RETURN) = qc::WeaponInst_New (5.0f).ofs ();
		qc::VRSetEntHolsterWeaponInst (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Ent (QI (F (OFS_RETURN))));
		// VR_Wheel_Pick(cVR_MainHand, 1);
		qc::VR_Wheel_Pick (G->TRUE_, 1.0f);
		// float shells = VRGetEntWeaponClip(self, cVR_MainHand);
		shells = qc::VRGetEntWeaponClip (G->self, G->TRUE_);
		// VR_Test_Check(VRGetEntWeapon(self, cVR_MainHand) == WID_SHOTGUN && shells == 5,
		t0 = self->weapon;
		t1 = self->weapon2;
		t2 = (t0 + (t1 * 0.0f)) == 4.0f;
		t3 = shells == 5.0f;
		t2 = t2 && t3;
		// VR_HolsterAmmo_What(sprintf("the wheel's trade: the shotgun drawn with %g shells (5)", shells)));
		I (OFS_RETURN) = qc::VR_HolsterAmmo_What (
		                     Str (QI (bi::sprintf (qstr::the_wheel_s_trade_the_shotgun, shells).bits ())))
		                     .id ();
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// at = VR_HolsterAmmo_SlotOf(WID_NAILGUN);
		at = qc::VR_HolsterAmmo_SlotOf (self, 6.0f);
		// VR_Wheel_Pick(cVR_MainHand, at);
		qc::VR_Wheel_Pick (G->TRUE_, at);
		// VR_HolsterAmmo_Expect(cVR_MainHand, clip, nails, sprintf("the wheel's trade and back (slot %g)", at));
		bi::sprintf (qstr::the_wheel_s_trade_and_back, at);
		qc::VR_HolsterAmmo_Expect (self, G->TRUE_, clip, nails, Str (QI (F (OFS_RETURN))));
		// at = VR_HolsterAmmo_SlotOf(WID_SHOTGUN);
		at = qc::VR_HolsterAmmo_SlotOf (self, 4.0f);
		// VR_Test_Check(at >= 0 && VRGetEntHolsterWeaponInst(self, VR_FlatHolster_Hotspot(at)).wi_clip == 5,
		t2 = at >= 0.0f;
		if (QI (t2))
		{
			F (OFS_RETURN) = qc::VR_FlatHolster_Hotspot (at);
			t3 = E (qc::VRGetEntHolsterWeaponInst (G->self, F (OFS_RETURN)))->wi_clip;
			t3 = t3 == 5.0f;
		}
		t2 = t2 && t3;
		// VR_HolsterAmmo_What("the wheel's trade: the shotgun back in a holster with its 5 shells"));
		qc::VR_Test_Check (t2, Str (QI (qc::VR_HolsterAmmo_What (qstr::the_wheel_s_trade_the_shotgun_2).bits ())));
		// VR_HolsterAmmo_Setup(clip, nails);
		qc::VR_HolsterAmmo_Setup (self, clip, nails);
		// VR_FlatHolster_Swap(QVR_HS_LEFT_HIP_HOLSTER, cVR_MainHand);
		qc::VR_FlatHolster_Swap (G->AID_LAVA_NAILS_, G->TRUE_);
		// VR_FlatHolster_Swap(QVR_HS_LEFT_HIP_HOLSTER, cVR_MainHand);
		qc::VR_FlatHolster_Swap (G->AID_LAVA_NAILS_, G->TRUE_);
		// VR_HolsterAmmo_Expect(cVR_MainHand, clip, nails, "the holster menu's swap, in and out");
		qc::VR_HolsterAmmo_Expect (self, G->TRUE_, clip, nails, qstr::the_holster_menu_s_swap_in);
		// VR_HolsterAmmo_Setup(clip, nails);
		qc::VR_HolsterAmmo_Setup (self, clip, nails);
		// VRTryReloadWeapon(self, cVR_MainHand, WID_NAILGUN, 0);
		qc::VRTryReloadWeapon (G->self, G->TRUE_, 6.0f, 0.0f);
		// float got = VRGetEntWeaponClip(self, cVR_MainHand);
		got = qc::VRGetEntWeaponClip (G->self, G->TRUE_);
		// float full = VR_ClipSizeIn(self, cVR_MainHand);
		full = qc::VR_ClipSizeIn (G->self, G->TRUE_);
		// float reloads = vr_hat_mode != 3 && !VR_FlatPlay(self);
		reloads = G->vr_hat_mode != 3.0f && !qc::VR_FlatPlay (G->self);
		// VR_Test_Check(got + self.ammo_nails == clip + nails && got == (reloads ? full : clip),
		t3 = clip + nails;
		t2 = (got + self->ammo_nails) == t3;
		if (QI (t2))
		{
			if (reloads != 0.0f)
			{
				ternary = full;
			}
			else
			{
				ternary = clip;
			}
			t3 = got == ternary;
		}
		t2 = t2 && t3;
		// self.ammo_nails, clip, nails, full)));
		qc::VR_Test_Check (t2,
		                   qc::VR_HolsterAmmo_What (Str (QI (
		                       bi::sprintf (qstr::the_holsters_reload_g_rounds_g, got, self->ammo_nails, clip, nails, full)
		                           .bits ()))));
		// }
		G->vr_hat_mode = G->vr_hat_mode + 1.0f;
	}
	// vr_hat_mode = 2;
	G->vr_hat_mode = 2.0f;
	// cvar_set("vr_reload_mode", "2");
	bi::cvar_set (qstr::vr_reload_mode, qstr::n2);
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_CYCLEQUICKSLOT));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (G->TRUE_).bits ())));
	// VR_HolsterAmmo_Setup(clip, nails);
	qc::VR_HolsterAmmo_Setup (self, clip, nails);
	// VRLetGoAtHolster(self, cVR_MainHand, QVR_HS_RIGHT_HIP_HOLSTER, WID_NAILGUN, 0, TRUE);
	qc::VRLetGoAtHolster (self, G->self, G->TRUE_, G->QVR_HS_RIGHT_HIP_HOLSTER_, 6.0f, 0.0f, G->TRUE_);
	// VR_Wheel_Pick(cVR_MainHand, -1);
	qc::VR_Wheel_Pick (G->TRUE_, -1.0f);
	// VRDrawHolsterWeapon(self, cVR_MainHand, QVR_HS_RIGHT_HIP_HOLSTER);
	qc::VRDrawHolsterWeapon (self, G->self, G->TRUE_, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// VR_Test_Check(VRGetEntWeapon(self, cVR_MainHand) == WID_NAILGUN && self.ammo_nails == nails &&
	t2 = self->weapon;
	t5 = t2 + (self->weapon2 * 0.0f);
	t4 = t5 == 6.0f;
	if (QI (t4))
	{
		t5 = self->ammo_nails == nails;
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		// !VRIsWeaponReloadingEnabledFor(self, cVR_MainHand),
		t5 = !qc::VRIsWeaponReloadingEnabledFor (self, G->self, G->TRUE_);
	}
	t4 = t4 && t5;
	// VR_HolsterAmmo_What(sprintf("Quick Slots: the copy drawn, no clips, the reserve %g (%g)", self.ammo_nails, nails)));
	qc::VR_Test_Check (t4,
	                   Str (QI (
	                       qc::VR_HolsterAmmo_What (
	                           Str (QI (bi::sprintf (qstr::quick_slots_the_copy_drawn_no, self->ammo_nails, nails).bits ())))
	                           .bits ())));
	// cvar_set("vr_holster_mode", ftos(oldHolster));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (oldHolster).bits ())));
	// cvar_set("vr_reload_mode", ftos(oldReload));
	bi::cvar_set (qstr::vr_reload_mode, Str (QI (bi::ftos (oldReload).bits ())));
	// cvar_set("vr_reload_mode_nail", ftos(oldNail));
	bi::cvar_set (qstr::vr_reload_mode_nail, Str (QI (bi::ftos (oldNail).bits ())));
	// cvar_set("vr_reload_mode_shot", ftos(oldShot));
	bi::cvar_set (qstr::vr_reload_mode_shot, Str (QI (bi::ftos (oldShot).bits ())));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_holsterammo_test.qc:163
float VR_AmmoSwitch_ClearMags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoSwitch_ClearMags);
	float n;
	int e, next;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, VR_RELOAD_MAGCLASS);
	e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = find(e, classname, VR_RELOAD_MAGCLASS);
		next = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
		// remove(e);
		bi::remove (Ent (e));
		// n++;
		n = n + 1.0f;
		// e = next;
		e = next;
	}
	// }
	// return n;
	return n;
}

// vr_holsterammo_test.qc:178
Ent VR_AmmoSwitch_OnlyMag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoSwitch_OnlyMag);
	int first;
	// entity first = find(world, classname, VR_RELOAD_MAGCLASS);
	first = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	// if(!first)
	if (!first)
	{
		// return world;
		return G->world;
	}
	// if(find(first, classname, VR_RELOAD_MAGCLASS) != world)
	if (bi::find (Ent (first), fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs () != G->world.ofs ())
	{
		// return world;
		return G->world;
	}
	// return first;
	return Ent (first);
}

// vr_holsterammo_test.qc:194
void VR_AmmoSwitch_CheckMagGun (float xWid, float xFromSec, float xFlat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoSwitch_CheckMagGun);
	float oldFlags, ternary_77505, oldAid, newAid, full, reserve, f, expectedSkin, ternary_77513, expectedRounds,
	    ternary_77515, expectedReserve, ternary_77517, short0, fBack, t0, t2, t3, t4, t5;
	int modeTag, ternary, mag, label, ternary_77519, ternary_77520;
	// string modeTag = xFlat ? "flat" : "VR";
	if (xFlat != 0.0f)
	{
		ternary = qstr::flat.id ();
	}
	else
	{
		ternary = qstr::vr.id ();
	}
	modeTag = ternary;
	// float oldFlags = xFromSec ? QVR_WPNFLAG_USE_SECONDARY_AMMO : 0;
	if (xFromSec != 0.0f)
	{
		ternary_77505 = G->TRUE_;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	oldFlags = ternary_77505;
	// float oldAid = WeaponIdToAmmoId(xWid, oldFlags);
	oldAid = qc::WeaponIdToAmmoId (xWid, oldFlags);
	// float newAid = WeaponIdToAmmoId(xWid, oldFlags ^ QVR_WPNFLAG_USE_SECONDARY_AMMO);
	newAid = qc::WeaponIdToAmmoId (xWid,
	                               (float)((int)(float)((int)oldFlags & (int)-2.0f) |
	                                       (int)(float)((int)G->TRUE_ & (int)(-1.0f - oldFlags))));
	// float full = WeaponIdToBaseClipSize(xWid);
	full = qc::WeaponIdToBaseClipSize (xWid);
	// float reserve = 50;
	reserve = 50.0f;
	// VR_AmmoSwitch_ClearMags();
	qc::VR_AmmoSwitch_ClearMags ();
	// VRGiveEntWeapon(self, cVR_MainHand, xWid, oldFlags, full);
	qc::VRGiveEntWeapon (G->self, G->TRUE_, xWid, oldFlags, full);
	// VR_AmmoUtil_SetAmmoCountByAmmoId(self, oldAid, reserve);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->self, oldAid, reserve);
	// VR_AmmoUtil_SetAmmoCountByAmmoId(self, newAid, 0);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->self, newAid, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// ToggleSecondaryAmmo(cVR_MainHand);
	qc::ToggleSecondaryAmmo (G->TRUE_);
	// entity mag = VR_AmmoSwitch_OnlyMag();
	mag = qc::VR_AmmoSwitch_OnlyMag ().ofs ();
	// float f = VRGetEntWeaponFlags(self, cVR_MainHand);
	t0 = E (G->self)->weaponflags;
	f = t0 + (E (G->self)->weaponflags2 * 0.0f);
	// float expectedSkin = xFromSec ? 1 : 0;
	if (xFromSec != 0.0f)
	{
		ternary_77513 = 1.0f;
	}
	else
	{
		ternary_77513 = 0.0f;
	}
	expectedSkin = ternary_77513;
	// float expectedRounds = xFlat ? 0 : full;
	if (xFlat != 0.0f)
	{
		ternary_77515 = 0.0f;
	}
	else
	{
		ternary_77515 = full;
	}
	expectedRounds = ternary_77515;
	// float expectedReserve = xFlat ? (reserve + full) : reserve;
	if (xFlat != 0.0f)
	{
		ternary_77517 = reserve + full;
	}
	else
	{
		ternary_77517 = reserve;
	}
	expectedReserve = ternary_77517;
	// string label = sprintf("%s %s (%s -> %s, 0 target reserve)", modeTag, WeaponIdToWeaponName(xWid),
	I (OFS_RETURN) = qc::WeaponIdToWeaponName (xWid).id ();
	// xFromSec ? "alt" : "own", xFromSec ? "own" : "alt");
	t3 = F (OFS_RETURN);
	if (xFromSec != 0.0f)
	{
		ternary_77519 = qstr::alt.id ();
	}
	else
	{
		ternary_77519 = qstr::own.id ();
	}
	if (xFromSec != 0.0f)
	{
		ternary_77520 = qstr::own.id ();
	}
	else
	{
		ternary_77520 = qstr::alt.id ();
	}
	label = bi::sprintf (qstr::s_s_s_s_0_target, modeTag, t3, ternary_77519, ternary_77520).id ();
	// VR_Test_Check(mag != world && mag.vr_ammo_wid == xWid && mag.vr_ammo_aid == oldAid &&
	t2 = mag != G->world.ofs ();
	if (QI (t2))
	{
		t3 = E (mag)->vr_ammo_wid == xWid;
	}
	t2 = t2 && t3;
	if (QI (t2))
	{
		t3 = E (mag)->vr_ammo_aid == oldAid;
	}
	t2 = t2 && t3;
	if (QI (t2))
	{
		// mag.skin == expectedSkin && mag.vr_ammo_count == expectedRounds,
		t3 = E (mag)->skin == expectedSkin;
	}
	t2 = (t2 && t3) && E (mag)->vr_ammo_count == expectedRounds;
	// mag.vr_ammo_aid, oldAid, mag.skin, expectedSkin, mag.vr_ammo_count, expectedRounds));
	bi::sprintf (qstr::s_ejected_old_mag_aid_g,
	             label,
	             E (mag)->vr_ammo_aid,
	             oldAid,
	             E (mag)->skin,
	             expectedSkin,
	             E (mag)->vr_ammo_count,
	             expectedRounds);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check((f & QVR_WPNFLAG_NOMAG) && ((f & QVR_WPNFLAG_USE_SECONDARY_AMMO) == (oldFlags ^ QVR_WPNFLAG_USE_SECONDARY_AMMO)) &&
	t2 = (float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t3 = t2 != 0.0f;
	if (QI (t3))
	{
		t3 = (float)((int)f & (int)G->TRUE_) ==
		     (float)((int)(float)((int)oldFlags & (int)-2.0f) | (int)(float)((int)G->TRUE_ & (int)(-1.0f - oldFlags)));
	}
	t2 = t2 && t3;
	if (QI (t2))
	{
		// self.weaponmodel == WeaponIdToModel(xWid, f) && VRGetEntWeaponClip(self, cVR_MainHand) == 0 &&
		t3 = E (G->self)->weaponmodel.bits ();
		t3 = QCPP_SEQ (QI (t3), qc::WeaponIdToModel (xWid, f));
	}
	t2 = t2 && t3;
	if (QI (t2))
	{
		t3 = qc::VRGetEntWeaponClip (G->self, G->TRUE_) == 0.0f;
	}
	t2 = t2 && t3;
	if (QI (t2))
	{
		// self.currentammo == newAid && VR_AmmoUtil_GetAmmoCountByAmmoId(self, oldAid) == expectedReserve &&
		t3 = E (G->self)->currentammo == newAid;
	}
	t2 = t2 && t3;
	if (QI (t2))
	{
		t3 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, oldAid) == expectedReserve;
	}
	t2 = t2 && t3;
	if (QI (t2))
	{
		// VR_AmmoUtil_GetAmmoCountByAmmoId(self, newAid) == 0,
		t3 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, newAid) == 0.0f;
	}
	t2 = t2 && t3;
	// self.weaponmodel, VRGetEntWeaponClip(self, cVR_MainHand),
	// VR_AmmoUtil_GetAmmoCountByAmmoId(self, oldAid), expectedReserve));
	t3 = qc::VRGetEntWeaponClip (G->self, G->TRUE_);
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, oldAid);
	bi::sprintf (qstr::s_gun_switched_without_mag_flags, label, f, E (G->self)->weaponmodel.bits (), t3, F (OFS_RETURN), expectedReserve);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// float short0 = vr_clip_short;
	short0 = G->vr_clip_short;
	// self.attack_finished = 0;
	game::self ().set (&qfields::attack_finished, 0.0f);
	// W_Attack();
	qc::W_Attack ();
	// VR_Test_Check(vr_clip_short == short0 && VRGetEntWeaponClip(self, cVR_MainHand) == 0,
	t2 = G->vr_clip_short == short0 && qc::VRGetEntWeaponClip (G->self, G->TRUE_) == 0.0f;
	// sprintf("%s: firing dry with 0 target ammo refuses cleanly", label));
	bi::sprintf (qstr::s_firing_dry_with_0_target, label);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// VR_AmmoSwitch_ClearMags();
	qc::VR_AmmoSwitch_ClearMags ();
	// ToggleSecondaryAmmo(cVR_MainHand);
	qc::ToggleSecondaryAmmo (G->TRUE_);
	// float fBack = VRGetEntWeaponFlags(self, cVR_MainHand);
	t2 = E (G->self)->weaponflags;
	fBack = t2 + (E (G->self)->weaponflags2 * 0.0f);
	// VR_Test_Check(find(world, classname, VR_RELOAD_MAGCLASS) == world && (fBack & QVR_WPNFLAG_NOMAG) &&
	bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_));
	t5 = (float)((int)fBack & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t4 = (I (OFS_RETURN) == G->world.ofs ()) && t5;
	if (QI (t4))
	{
		// ((fBack & QVR_WPNFLAG_USE_SECONDARY_AMMO) == oldFlags) &&
		t5 = (float)((int)fBack & (int)G->TRUE_) == oldFlags;
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		// VR_AmmoUtil_GetAmmoCountByAmmoId(self, oldAid) == expectedReserve,
		t5 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, oldAid) == expectedReserve;
	}
	t4 = t4 && t5;
	// VR_AmmoUtil_GetAmmoCountByAmmoId(self, oldAid)));
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, oldAid);
	bi::sprintf (qstr::s_switching_back_with_no_mag, label, F (OFS_RETURN));
	qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
	// VR_AmmoSwitch_ClearMags();
	qc::VR_AmmoSwitch_ClearMags ();
	// };
}

// vr_holsterammo_test.qc:253
void VR_AmmoSwitch_CheckRefused (float xWid, float xFromSec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoSwitch_CheckRefused);
	const Ent self = game::self ();
	float t4 = F (82245); // (read before written on a path: the VM's slot)
	float oldFlags, ternary, full, f, t0, t2, t3;
	int ternary_77505;
	// float oldFlags = xFromSec ? QVR_WPNFLAG_USE_SECONDARY_AMMO : 0;
	if (xFromSec != 0.0f)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = 0.0f;
	}
	oldFlags = ternary;
	// float full = WeaponIdToBaseClipSize(xWid);
	full = qc::WeaponIdToBaseClipSize (xWid);
	// VR_AmmoSwitch_ClearMags();
	qc::VR_AmmoSwitch_ClearMags ();
	// VRGiveEntWeapon(self, cVR_MainHand, xWid, oldFlags, full);
	qc::VRGiveEntWeapon (G->self, G->TRUE_, xWid, oldFlags, full);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (self, G->TRUE_);
	// if(!VR_Reload_AmmoByMag(self, cVR_MainHand))
	t0 = qc::VR_Reload_AmmoByMag (G->self, G->TRUE_);
	if (!QI (t0))
	{
		// return; // (no other ammo in this game: no switch at all)
		return;
	}
	// ToggleSecondaryAmmo(cVR_MainHand);
	qc::ToggleSecondaryAmmo (G->TRUE_);
	// float f = VRGetEntWeaponFlags(self, cVR_MainHand);
	t0 = self->weaponflags;
	f = t0 + (self->weaponflags2 * 0.0f);
	// VR_Test_Check(find(world, classname, VR_RELOAD_MAGCLASS) == world && (f & QVR_WPNFLAG_USE_SECONDARY_AMMO) == oldFlags &&
	t2 = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs () == G->world.ofs ();
	if (QI (t2))
	{
		t4 = (float)((int)f & (int)G->TRUE_) == oldFlags;
	}
	t2 = t2 && t4;
	if (QI (t2))
	{
		// !(f & QVR_WPNFLAG_NOMAG) && VRGetEntWeaponClip(self, cVR_MainHand) == full,
		t4 = !(float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	t2 = (t2 && t4) && qc::VRGetEntWeaponClip (G->self, G->TRUE_) == full;
	// WeaponIdToWeaponName(xWid), xFromSec ? "alt" : "own", f, VRGetEntWeaponClip(self, cVR_MainHand)));
	t3 = qc::WeaponIdToWeaponName (xWid).bits ();
	if (xFromSec != 0.0f)
	{
		ternary_77505 = qstr::alt.id ();
	}
	else
	{
		ternary_77505 = qstr::own.id ();
	}
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, G->TRUE_);
	bi::sprintf (qstr::vr_s_s_immersive_reloading_refuses, t3, ternary_77505, f, F (OFS_RETURN));
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// VR_AmmoSwitch_ClearMags();
	qc::VR_AmmoSwitch_ClearMags ();
	// };
}

// vr_holsterammo_test.qc:273
void VR_AmmoSwitch_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoSwitch_Test);
	float t3 = F (77519); // (read before written on a path: the VM's slot)
	float t5 = F (77521); // (read before written on a path: the VM's slot)
	float t7 = F (77523); // (read before written on a path: the VM's slot)
	float t9 = F (82253); // (read before written on a path: the VM's slot)
	float oldFlat, oldHolster, oldReload, oldFlatReload, oldFlatEject, oldNail, oldSnail, oldLight, oldEmptyHand, flat,
	    fromSec, l, lw, ternary, short0, t0;
	int delayedMag, busyMag, t1;
	// VR_Test_BeginFlags("ammoswitch_test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::ammoswitch_test, G->TRUE_);
	// float oldFlat = self.vr_flatscreen;
	oldFlat = E (G->self)->vr_flatscreen;
	// float oldHolster = cvar_hget(cvarh_vr_holster_mode);
	oldHolster = qbi::cvar_hget (G->cvarh_vr_holster_mode);
	// float oldReload = cvar_hget(cvarh_vr_reload_mode);
	oldReload = qbi::cvar_hget (G->cvarh_vr_reload_mode);
	// float oldFlatReload = cvar_hget(cvarh_vr_flat_reload);
	oldFlatReload = qbi::cvar_hget (G->cvarh_vr_flat_reload);
	// float oldFlatEject = cvar_hget(cvarh_vr_flat_mag_eject);
	oldFlatEject = qbi::cvar_hget (G->cvarh_vr_flat_mag_eject);
	// float oldNail = cvar_hget(cvarh_vr_reload_mode_nail);
	oldNail = qbi::cvar_hget (G->cvarh_vr_reload_mode_nail);
	// float oldSnail = cvar_hget(cvarh_vr_reload_mode_snail);
	oldSnail = qbi::cvar_hget (G->cvarh_vr_reload_mode_snail);
	// float oldLight = cvar_hget(cvarh_vr_reload_mode_light);
	oldLight = qbi::cvar_hget (G->cvarh_vr_reload_mode_light);
	// float oldEmptyHand = cvar_hget(cvarh_vr_ammo_switch_empty_hand);
	oldEmptyHand = qbi::cvar_hget (G->cvarh_vr_ammo_switch_empty_hand);
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (G->cVR_OffHand).bits ())));
	// cvar_set("vr_reload_mode", ftos(QVR_RELOADMODE_IMMERSIVE));
	bi::cvar_set (qstr::vr_reload_mode, Str (QI (bi::ftos (G->QVR_HS_LEFT_SHOULDER_HOLSTER_).bits ())));
	// cvar_set("vr_flat_reload", "1");
	bi::cvar_set (qstr::vr_flat_reload, qstr::n1_2);
	// cvar_set("vr_flat_mag_eject", "1");
	bi::cvar_set (qstr::vr_flat_mag_eject, qstr::n1_2);
	// cvar_set("vr_reload_mode_nail", "-1");
	bi::cvar_set (qstr::vr_reload_mode_nail, qstr::n1);
	// cvar_set("vr_reload_mode_snail", "-1");
	bi::cvar_set (qstr::vr_reload_mode_snail, qstr::n1);
	// cvar_set("vr_reload_mode_light", "-1");
	bi::cvar_set (qstr::vr_reload_mode_light, qstr::n1);
	// cvar_set("vr_ammo_switch_empty_hand", "0");
	bi::cvar_set (qstr::vr_ammo_switch_empty_hand, qstr::n0);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (G->self, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// self.items = self.items | IT_NAILGUN | IT_SUPER_NAILGUN | IT_LIGHTNING | IT_ROCKET_LAUNCHER | IT_GRENADE_LAUNCHER;
	t1 = QCPP_ADDRESS (G->self, fld::items, 216326);
	QCPP_STOREP (t1,
	             QI ((float)((int)(float)((int)(float)((int)(float)((int)(float)((int)E (G->self)->items |
	                                                                             (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) |
	                                                                (int)G->FL_CLIENT_) |
	                                                   (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
	                                      (int)G->FL_MONSTER_) |
	                         (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)));
	// for(float flat = 0; flat <= 1; flat++)
	flat = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(flat <= 1.0f))
			break;
		// self.vr_flatscreen = flat;
		game::self ().set (&qfields::vr_flatscreen, flat);
		// for(float fromSec = 0; fromSec <= 1; fromSec++)
		fromSec = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(fromSec <= 1.0f))
				break;
			// if(!flat)
			if (!QI (flat))
			{
				// VR_AmmoSwitch_CheckRefused(WID_NAILGUN, fromSec);
				qc::VR_AmmoSwitch_CheckRefused (6.0f, fromSec);
				// VR_AmmoSwitch_CheckRefused(WID_SUPER_NAILGUN, fromSec);
				qc::VR_AmmoSwitch_CheckRefused (7.0f, fromSec);
				// VR_AmmoSwitch_CheckRefused(WID_LIGHTNING, fromSec);
				qc::VR_AmmoSwitch_CheckRefused (11.0f, fromSec);
				// continue;
				// VR_AmmoSwitch_CheckMagGun(WID_NAILGUN, fromSec, flat);
			}
			else
			{
				qc::VR_AmmoSwitch_CheckMagGun (6.0f, fromSec, flat);
				// VR_AmmoSwitch_CheckMagGun(WID_SUPER_NAILGUN, fromSec, flat);
				qc::VR_AmmoSwitch_CheckMagGun (7.0f, fromSec, flat);
				// VR_AmmoSwitch_CheckMagGun(WID_LIGHTNING, fromSec, flat);
				qc::VR_AmmoSwitch_CheckMagGun (11.0f, fromSec, flat);
				// }
			}
			fromSec = fromSec + 1.0f;
		}
		// }
		flat = flat + 1.0f;
	}
	// self.vr_flatscreen = 1;
	game::self ().set (&qfields::vr_flatscreen, 1.0f);
	// VR_AmmoSwitch_ClearMags();
	qc::VR_AmmoSwitch_ClearMags ();
	// VRGiveEntWeapon(self, cVR_MainHand, WID_NAILGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, G->TRUE_, 6.0f, 0.0f, 0.0f);
	// self.ammo_nails = 40;
	game::self ().set (&qfields::ammo_nails, 40.0f);
	// self.ammo_lava_nails = 0;
	game::self ().set (&qfields::ammo_lava_nails, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// VR_FlatReload_SetDue(cVR_MainHand, time + 0.1);
	qc::VR_FlatReload_SetDue (game::self (), G->TRUE_, G->time + 0.100000001f);
	// ToggleSecondaryAmmo(cVR_MainHand);
	qc::ToggleSecondaryAmmo (G->TRUE_);
	// entity delayedMag = VR_AmmoSwitch_OnlyMag();
	delayedMag = qc::VR_AmmoSwitch_OnlyMag ().ofs ();
	// VR_Test_Check(delayedMag != world && delayedMag.vr_ammo_aid == AID_NAILS && delayedMag.skin == 0 &&
	t0 = delayedMag != G->world.ofs ();
	if (QI (t0))
	{
		t1 = QI (E (delayedMag)->vr_ammo_aid == G->VR_ATT_DAGGER_);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (delayedMag)->skin == 0.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// (VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_NOMAG) && self.vr_flatrl_due1 == 0,
		t1 = QI (E (G->self)->weaponflags);
		t3 = (float)((int)(QF (t1) + (E (G->self)->weaponflags2 * 0.0f)) & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = E (G->self)->vr_flatrl_due1 == 0.0f;
	}
	// "flat Nailgun pending empty-eject delay: N flushes and ejects old normal nail mag immediately");
	qc::VR_Test_Check (float (t0 && t3), qstr::flat_nailgun_pending_empty_eject_delay);
	// VR_AmmoSwitch_ClearMags();
	qc::VR_AmmoSwitch_ClearMags ();
	// VRGiveEntWeapon(self, cVR_MainHand, WID_NAILGUN, 0, 12);
	qc::VRGiveEntWeapon (G->self, G->TRUE_, 6.0f, 0.0f, 12.0f);
	// self.ammo_nails = 30;
	game::self ().set (&qfields::ammo_nails, 30.0f);
	// self.ammo_lava_nails = 0;
	game::self ().set (&qfields::ammo_lava_nails, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// VR_FlatReload_Start(cVR_MainHand, "test");
	qc::VR_FlatReload_Start (G->TRUE_, qstr::test);
	// ToggleSecondaryAmmo(cVR_MainHand);
	qc::ToggleSecondaryAmmo (G->TRUE_);
	// entity busyMag = VR_AmmoSwitch_OnlyMag();
	busyMag = qc::VR_AmmoSwitch_OnlyMag ().ofs ();
	// VR_Test_Check(!VR_FlatReload_Busy(self, cVR_MainHand) && busyMag != world && busyMag.vr_ammo_aid == AID_NAILS &&
	t0 = !qc::VR_FlatReload_Busy (G->self, G->TRUE_);
	t3 = busyMag != G->world.ofs ();
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = E (busyMag)->vr_ammo_aid == G->VR_ATT_DAGGER_;
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		// busyMag.skin == 0 && self.ammo_nails == 42 && (VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_NOMAG),
		t3 = E (busyMag)->skin == 0.0f;
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = E (G->self)->ammo_nails == 42.0f;
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = E (G->self)->weaponflags;
		t5 = (float)((int)(t3 + (E (G->self)->weaponflags2 * 0.0f)) & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	// "flat Nailgun mid-reload trip: N cancels trip, refunds 12 nails (42), ejects old normal nail mag");
	qc::VR_Test_Check (float (t0 && t5), qstr::flat_nailgun_mid_reload_trip_n);
	// VR_AmmoSwitch_ClearMags();
	qc::VR_AmmoSwitch_ClearMags ();
	// for(float l = 0; l < 2; l++)
	l = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(l < 2.0f))
			break;
		// float lw = l ? WID_GRENADE_LAUNCHER : WID_ROCKET_LAUNCHER;
		if (l != 0.0f)
		{
			ternary = 8.0f;
		}
		else
		{
			ternary = 10.0f;
		}
		lw = ternary;
		// VRGiveEntWeapon(self, cVR_MainHand, lw, 0, 4);
		qc::VRGiveEntWeapon (G->self, G->TRUE_, lw, 0.0f, 4.0f);
		// self.ammo_rockets = 10;
		game::self ().set (&qfields::ammo_rockets, 10.0f);
		// self.ammo_multi_rockets = 0;
		game::self ().set (&qfields::ammo_multi_rockets, 0.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// ToggleSecondaryAmmo(cVR_MainHand);
		qc::ToggleSecondaryAmmo (G->TRUE_);
		// float short0 = vr_clip_short;
		short0 = G->vr_clip_short;
		// self.attack_finished = 0;
		game::self ().set (&qfields::attack_finished, 0.0f);
		// W_Attack();
		qc::W_Attack ();
		// VR_Test_Check(find(world, classname, VR_RELOAD_MAGCLASS) == world && self.ammo_rockets == 14 &&
		t0 = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs () == G->world.ofs ();
		if (QI (t0))
		{
			t5 = E (G->self)->ammo_rockets == 14.0f;
		}
		t0 = t0 && t5;
		if (QI (t0))
		{
			// self.ammo_multi_rockets == 0 && VRGetEntWeaponClip(self, cVR_MainHand) == 0 &&
			t5 = E (G->self)->ammo_multi_rockets == 0.0f;
		}
		t0 = t0 && t5;
		if (QI (t0))
		{
			t5 = qc::VRGetEntWeaponClip (G->self, G->TRUE_) == 0.0f;
		}
		t0 = t0 && t5;
		if (QI (t0))
		{
			// (VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO) && vr_clip_short == short0,
			t5 = E (G->self)->weaponflags;
			t7 = (float)((int)(t5 + (E (G->self)->weaponflags2 * 0.0f)) & (int)G->TRUE_);
		}
		t0 = t0 && t7;
		t7 = G->vr_clip_short == short0;
		t0 = t0 && t7;
		// sprintf("flat %s: refunds 4 rockets (14), 0 multi-rockets, no unpaid shot", WeaponIdToWeaponName(lw)));
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (lw).id ();
		bi::sprintf (qstr::flat_s_refunds_4_rockets_14, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// ToggleSecondaryAmmo(cVR_MainHand);
		qc::ToggleSecondaryAmmo (G->TRUE_);
		// VR_Test_Check(self.ammo_rockets == 14 && !(VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO),
		t0 = E (G->self)->ammo_rockets == 14.0f;
		if (QI (t0))
		{
			t7 = E (G->self)->weaponflags;
			t9 = !(float)((int)(t7 + (E (G->self)->weaponflags2 * 0.0f)) & (int)G->TRUE_);
		}
		t0 = t0 && t9;
		// sprintf("flat %s: switching back preserves 14 rockets", WeaponIdToWeaponName(lw)));
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (lw).id ();
		bi::sprintf (qstr::flat_s_switching_back_preserves_14, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		l = l + 1.0f;
	}
	// self.vr_flatscreen = oldFlat;
	game::self ().set (&qfields::vr_flatscreen, oldFlat);
	// cvar_set("vr_holster_mode", ftos(oldHolster));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (oldHolster).bits ())));
	// cvar_set("vr_reload_mode", ftos(oldReload));
	bi::cvar_set (qstr::vr_reload_mode, Str (QI (bi::ftos (oldReload).bits ())));
	// cvar_set("vr_flat_reload", ftos(oldFlatReload));
	bi::cvar_set (qstr::vr_flat_reload, Str (QI (bi::ftos (oldFlatReload).bits ())));
	// cvar_set("vr_flat_mag_eject", ftos(oldFlatEject));
	bi::cvar_set (qstr::vr_flat_mag_eject, Str (QI (bi::ftos (oldFlatEject).bits ())));
	// cvar_set("vr_reload_mode_nail", ftos(oldNail));
	bi::cvar_set (qstr::vr_reload_mode_nail, Str (QI (bi::ftos (oldNail).bits ())));
	// cvar_set("vr_reload_mode_snail", ftos(oldSnail));
	bi::cvar_set (qstr::vr_reload_mode_snail, Str (QI (bi::ftos (oldSnail).bits ())));
	// cvar_set("vr_reload_mode_light", ftos(oldLight));
	bi::cvar_set (qstr::vr_reload_mode_light, Str (QI (bi::ftos (oldLight).bits ())));
	// cvar_set("vr_ammo_switch_empty_hand", ftos(oldEmptyHand));
	bi::cvar_set (qstr::vr_ammo_switch_empty_hand, Str (QI (bi::ftos (oldEmptyHand).bits ())));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HolsterAmmo_What ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_HolsterAmmo_What (Str (I (OFS_PARM0))).id ();
}
void VR_HolsterAmmo_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_HolsterAmmo_Setup (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_HolsterAmmo_SlotOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HolsterAmmo_SlotOf (game::self (), F (OFS_PARM0));
}
void VR_HolsterAmmo_Expect ()
{
	float* const qg = qcvm->globals;
	qc::VR_HolsterAmmo_Expect (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_HolsterAmmo_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_HolsterAmmo_Test ();
	QCPP_DONEG ();
}
void VR_AmmoSwitch_ClearMags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AmmoSwitch_ClearMags ();
}
void VR_AmmoSwitch_OnlyMag ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AmmoSwitch_OnlyMag ().ofs ();
}
void VR_AmmoSwitch_CheckMagGun ()
{
	float* const qg = qcvm->globals;
	qc::VR_AmmoSwitch_CheckMagGun (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AmmoSwitch_CheckRefused ()
{
	float* const qg = qcvm->globals;
	qc::VR_AmmoSwitch_CheckRefused (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AmmoSwitch_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_AmmoSwitch_Test ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
