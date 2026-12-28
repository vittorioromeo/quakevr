// vr_wpnholster.cpp -- the game code of QuakeC's vr_wpnholster.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_wpnholster.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_mg3.h"
#include "decls/vr_reload.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_wpnholster.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr_flatlighter.h"
#include "vr_mpwpnhands.h"
#include "console.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace g
{
constexpr int holsterhover = 948;
constexpr int holsterprevhover = 954;
} // namespace g
namespace fld
{
constexpr int holsterprevhover = 641;
constexpr int holsterhover = 635;
constexpr int angles = 19;
constexpr int stickyarmed = 613;
constexpr int stickypending = 614;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int getHolsterWeapon = 3007;
constexpr int setHolsterWeapon = 3008;
constexpr int setHolsterWeaponModel = 3009;
constexpr int getHolsterWeaponFlags = 3010;
constexpr int setHolsterWeaponFlags = 3011;
constexpr int isReloadHolsterHotspot = 3012;
constexpr int forcegrabbable_think_impl = 3013;
constexpr int forcegrabbable_think = 3014;
constexpr int wpnthrow_think = 3015;
constexpr int forcegrabbable_touch = 3016;
constexpr int wpnthrow_touch = 3017;
constexpr int wpnthrow_handtouch_impl = 3018;
constexpr int wpnthrow_midair_catch = 3019;
constexpr int wpnthrow_handtouch_ent_hand = 3020;
constexpr int wpnthrow_handtouch_ent = 3021;
constexpr int wpnthrow_handtouch = 3022;
constexpr int VRGetHolsterName = 3024;
constexpr int VRIsHolsterHovered = 3025;
constexpr int VRSetHolsterHovered = 3026;
constexpr int VRIsHolsterPrevHovered = 3027;
constexpr int UpdateHolsterHover = 3028;
constexpr int VRHolsterHaptic = 3029;
constexpr int VRHolsterHapticBuzz = 3030;
constexpr int SetThrownWeaponMetalNoiseOnTouch = 3031;
constexpr int GetThrownWeaponMetalNoiseOnTouch = 3032;
constexpr int SetThrownWeaponDisappearOnHit = 3033;
constexpr int GetThrownWeaponDisappearOnHit = 3034;
constexpr int SetThrownWeaponDealDamage = 3035;
constexpr int GetThrownWeaponDealDamage = 3036;
constexpr int SetThrownWeaponBaseDamage = 3037;
constexpr int GetThrownWeaponBaseDamage = 3038;
constexpr int SetThrownWeaponTimeout = 3039;
constexpr int GetThrownWeaponTimeout = 3040;
constexpr int MakeGrabbable = 3041;
constexpr int MakeThrown = 3042;
constexpr int LegacyThrowVelocity = 3043;
constexpr int LegacyThrowSpin = 3044;
constexpr int VRMetersToUnits = 3045;
constexpr int VR_Throw_Gravity = 3046;
constexpr int VR_Throw_GravityScale = 3047;
constexpr int VR_Throw_DmgSpeed = 3048;
constexpr int CreateThrownWeapon = 3049;
constexpr int randomVec = 3050;
constexpr int CreateWeaponDrop = 3051;
constexpr int VR_DeathDropOf = 3052;
constexpr int VR_DeathDrops = 3053;
constexpr int CreateAmmoBoxWeaponDrop = 3054;
constexpr int VRAngleBetween = 3056;
constexpr int VRThrowAssist = 3057;
constexpr int VRThrowSpinCapped = 3058;
constexpr int VR_Throw_WeaponVel = 3059;
constexpr int DropWeaponInHandScaled = 3060;
constexpr int DropWeaponInHand = 3061;
constexpr int VRPutWeaponInHolster = 3062;
constexpr int VRReloadWeapon = 3063;
constexpr int VRUnloadWeapon = 3064;
constexpr int VRTryReloadWeapon = 3065;
constexpr int VRTryUnloadWeapon = 3066;
constexpr int VRWeaponLoadProtected = 3067;
constexpr int VRWeaponGivenHeld = 3068;
constexpr int VR_Scene_HoldGiven = 3069;
constexpr int VRWeaponLetGo = 3070;
constexpr int VRLetGoDropsAt = 3071;
constexpr int VRWeaponLeavingHand = 3072;
constexpr int VRHandStopFiring = 3073;
constexpr int VRHandOffWeapon = 3074;
constexpr int VRTryHandOff = 3075;
constexpr int VRTakeCarriedWeapon = 3076;
constexpr int VRWeightWrenchFrame = 3077;
constexpr int VRHolsterRefused = 3078;
constexpr int VRHolsterHandWeapon = 3079;
constexpr int VRSwitchWeaponHands = 3080;
constexpr int VR_FlatSwap_Passable = 3081;
constexpr int VR_FlatSwap_Give = 3082;
constexpr int VR_FlatSwapHands = 3083;
constexpr int VRDrawHolsterWeapon = 3084;
constexpr int VRLetGoAtHolster = 3085;
constexpr int VRWeaponLetGoDone = 3086;
constexpr int DoHandImpl = 3087;
constexpr int W_Frame = 3088;
constexpr int SuperDamageSound = 3089;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_shot {57279}; // "a shot"
constexpr game::StrImm anywhere_on_it {57236}; // ", anywhere on it"
constexpr game::StrImm axestick_a_hand_g_on_the {57240}; // "axestick: a hand (%g) on the stuck %s, grabbing %g\n"
constexpr game::StrImm by_its_hotspot_g {57237}; // ", by its hotspot %g"
constexpr game::StrImm comma_space {54021}; // ", "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm flat_swap_a_hand_is_busy {57273}; // "flat swap: a hand is busy (main %g, off %g): nothing swap..."
constexpr game::StrImm flat_swap_a_quick_grenade_on {57270}; // "flat swap: a quick grenade on its way (to the pouch, woun..."
constexpr game::StrImm flat_swap_both_hands_empty_nl {57274}; // "flat swap: both hands empty\n"
constexpr game::StrImm flat_swap_carried_main_s_s {57276}; // "flat swap: carried main %s -> %s, off %s -> %s\n"
constexpr game::StrImm flat_swap_main_hand_g_g {57277}; // "flat swap: main hand %g -> %g, off hand %g -> %g\n"
constexpr game::StrImm flat_swap_one_thing_in_both {57272}; // "flat swap: one thing in both hands: nothing swapped\n"
constexpr game::StrImm flat_swap_s_lost_on_the {57269}; // "flat swap: %s lost on the way\n"
constexpr game::StrImm flat_swap_the_limb_out_of {57268}; // "flat swap: the limb out of the other hand's reach: kept\n"
constexpr game::StrImm getholsterweapon_invalid_holster_id {57225}; // "`getHolsterWeapon`: invalid holster ID: "
constexpr game::StrImm getholsterweaponflags_invalid_holster_id {57228}; // "`getHolsterWeaponFlags`: invalid holster ID: "
constexpr game::StrImm hands_g_x_2f_nl {57232}; // " hands %g: x%.2f)\n"
constexpr game::StrImm held_anywhere {57263}; // ", held anywhere"
constexpr game::StrImm holster {57250}; // ", holster "
constexpr game::StrImm holster_haptic_hand {57249}; // "holster haptic: hand "
constexpr game::StrImm holster_is_not_empty_nl {57278}; // " holster is not empty.\n"
constexpr game::StrImm holster_weapon_g_flags_g_refused {57267}; // "holster: weapon %g (flags %g) refused by holster %g: not ..."
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm left_shoulder {57241}; // "Left shoulder"
constexpr game::StrImm left_thigh {57243}; // "Left thigh"
constexpr game::StrImm left_waist {57245}; // "Left waist"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm ms_nl {57251}; // " ms\n"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm reload1_wav {57261}; // "reload1.wav"
constexpr game::StrImm right_shoulder {57242}; // "Right shoulder"
constexpr game::StrImm right_thigh {57244}; // "Right thigh"
constexpr game::StrImm right_waist {57246}; // "Right waist"
constexpr game::StrImm setholsterweapon_invalid_holster_id {57226}; // "`setHolsterWeapon`: invalid holster ID: "
constexpr game::StrImm setholsterweaponflags_invalid_holster_id {57229}; // "`setHolsterWeaponFlags`: invalid holster ID: "
constexpr game::StrImm setholsterweaponmodel_invalid_holster_id {57227}; // "`setHolsterWeaponModel`: invalid holster ID: "
constexpr game::StrImm swap {57275}; // "swap"
constexpr game::StrImm the_s_is_too_big_for {57266}; // "The %s is too big for a holster.\n"
constexpr game::StrImm throw_a_weapon_held_in_both {57256}; // "throw: a weapon held in both hands until %.3f s ago\n"
constexpr game::StrImm throw_hit_s_into_s_at {57230}; // "throw hit: %s into %s at %.1f m/s, under %.1f: no damage,..."
constexpr game::StrImm throw_hit_s_into_s_at_2 {57231}; // "throw hit: %s into %s at %.0f u/s (%.1f m/s; hurts from %..."
constexpr game::StrImm throw_s_fell_on_its_thrower {57233}; // "throw: %s fell on its thrower at %.0f u/s, %.2f s after t..."
constexpr game::StrImm thrown_carried_off_its_handle_from {57258}; // "thrown: carried off its handle, from %v (the hand at %v),..."
constexpr game::StrImm thrown_held_reversed_angles_v_the {57257}; // "thrown: held reversed, angles %v (the hand's %v)\n"
constexpr game::StrImm thrown_s_let_go_of_gently {57252}; // "thrown: %s let go of gently (%.0f u/s, under %.0f): never..."
constexpr game::StrImm thrown_spin_2f_rad_s_1f {57260}; // "thrown spin: %.2f rad/s, %.1f deg off end over end; hand ..."
constexpr game::StrImm thrown_velocity_v_gravity_2f_spin {57259}; // "thrown: velocity %v gravity %.2f spin %v age %.3f release..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm too_heavy_for_that_it_is {57264}; // "Too heavy for that: it is wrenched out of your hand!\n"
constexpr game::StrImm vr_phys_grab_metal1_wav {54225}; // "vr/phys/grab_metal1.wav"
constexpr game::StrImm vr_phys_grab_metal2_wav {54226}; // "vr/phys/grab_metal2.wav"
constexpr game::StrImm vr_phys_grab_metal3_wav {54227}; // "vr/phys/grab_metal3.wav"
constexpr game::StrImm vr_phys_grab_wood1_wav {54231}; // "vr/phys/grab_wood1.wav"
constexpr game::StrImm vr_phys_grab_wood2_wav {54232}; // "vr/phys/grab_wood2.wav"
constexpr game::StrImm vr_phys_grab_wood3_wav {54233}; // "vr/phys/grab_wood3.wav"
constexpr game::StrImm vrgetholstername_invalid_holster_id {57247}; // "`VRGetHolsterName`: invalid holster ID: "
constexpr game::StrImm w_mass {54222}; // "w_mass"
constexpr game::StrImm weapon_g_handed_off_to_the {57262}; // "weapon: %g handed off to the %s hand%s\n"
constexpr game::StrImm weapon_s_hand_takes_s_nl {57238}; // "weapon: %s hand takes %s\n"
constexpr game::StrImm weapon_s_not_taken_by_the {57239}; // "weapon: %s not taken by the %s hand at %.3f: grip %g, pre..."
constexpr game::StrImm weapon_s_taken_back_s_nl {57234}; // "weapon: %s taken back (%s)\n"
constexpr game::StrImm weapon_s_taken_into_the_s {57235}; // "weapon: %s taken into the %s hand, %g units from its hand..."
constexpr game::StrImm weapons_holster0_wav {56978}; // "weapons/holster0.wav"
constexpr game::StrImm weapons_holster1_wav {56979}; // "weapons/holster1.wav"
constexpr game::StrImm weapons_pkup_wav {53931}; // "weapons/pkup.wav"
constexpr game::StrImm weight_drop_weapon_g_wrenched_out {57265}; // "weight drop: weapon %g wrenched out of hand %g\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_wpnholster.qc:7
float getHolsterWeapon (Ent self, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getHolsterWeapon);
	if (xHolster == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		return self->holsterweapon0;
	}
	if (xHolster == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		return self->holsterweapon1;
	}
	if (xHolster == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		return self->holsterweapon2;
	}
	if (xHolster == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		return self->holsterweapon3;
	}
	if (xHolster == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		return self->holsterweapon4;
	}
	if (xHolster == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		return self->holsterweapon5;
	}
	game::bprint (qstr::getholsterweapon_invalid_holster_id, xHolster, qstr::nl);
	return self->holsterweapon0;
}

// vr_wpnholster.qc:24
void setHolsterWeapon (Ent self, float xHolster, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHolsterWeapon);
	if (xHolster == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		self.set (&qfields::holsterweapon0, v);
		return;
	}
	if (xHolster == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		self.set (&qfields::holsterweapon1, v);
		return;
	}
	if (xHolster == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		self.set (&qfields::holsterweapon2, v);
		return;
	}
	if (xHolster == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		self.set (&qfields::holsterweapon3, v);
		return;
	}
	if (xHolster == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		self.set (&qfields::holsterweapon4, v);
		return;
	}
	if (xHolster == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		self.set (&qfields::holsterweapon5, v);
		return;
	}
	game::bprint (qstr::setholsterweapon_invalid_holster_id, xHolster, qstr::nl);
}

// vr_wpnholster.qc:44
void setHolsterWeaponModel (Ent self, float xHolster, Str v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHolsterWeaponModel);
	if (xHolster == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		self.set (&qfields::holsterweaponmodel0, v);
		return;
	}
	if (xHolster == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		self.set (&qfields::holsterweaponmodel1, v);
		return;
	}
	if (xHolster == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		self.set (&qfields::holsterweaponmodel2, v);
		return;
	}
	if (xHolster == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		self.set (&qfields::holsterweaponmodel3, v);
		return;
	}
	if (xHolster == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		self.set (&qfields::holsterweaponmodel4, v);
		return;
	}
	if (xHolster == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		self.set (&qfields::holsterweaponmodel5, v);
		return;
	}
	game::bprint (qstr::setholsterweaponmodel_invalid_holster_id, xHolster, qstr::nl);
}

// vr_wpnholster.qc:60
float getHolsterWeaponFlags (Ent self, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getHolsterWeaponFlags);
	if (xHolster == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		return self->holsterweaponflags0;
	}
	if (xHolster == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		return self->holsterweaponflags1;
	}
	if (xHolster == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		return self->holsterweaponflags2;
	}
	if (xHolster == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		return self->holsterweaponflags3;
	}
	if (xHolster == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		return self->holsterweaponflags4;
	}
	if (xHolster == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		return self->holsterweaponflags5;
	}
	game::bprint (qstr::getholsterweaponflags_invalid_holster_id, xHolster, qstr::nl);
	return self->holsterweaponflags0;
}

// vr_wpnholster.qc:77
void setHolsterWeaponFlags (Ent self, float xHolster, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHolsterWeaponFlags);
	if (xHolster == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		self.set (&qfields::holsterweaponflags0, v);
		return;
	}
	if (xHolster == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		self.set (&qfields::holsterweaponflags1, v);
		return;
	}
	if (xHolster == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		self.set (&qfields::holsterweaponflags2, v);
		return;
	}
	if (xHolster == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		self.set (&qfields::holsterweaponflags3, v);
		return;
	}
	if (xHolster == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		self.set (&qfields::holsterweaponflags4, v);
		return;
	}
	if (xHolster == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		self.set (&qfields::holsterweaponflags5, v);
		return;
	}
	game::bprint (qstr::setholsterweaponflags_invalid_holster_id, xHolster, qstr::nl);
}

// vr_wpnholster.qc:97
float isReloadHolsterHotspot (float xHotspot, float xWeapon, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::isReloadHolsterHotspot);
	// (the weapon's own override, else the global)
	float mode = qc::VR_Reload_ModeOfInst (game::self (), xWeapon, xInst);
	if (mode == qk::QVR_RELOADMODE_ALLHOLSTERS)
	{
		return 1.0f;
	}
	if (mode == qk::QVR_RELOADMODE_NONE)
	{
		return 0.0f;
	}
	return (xHotspot == qk::QVR_HS_LEFT_HIP_HOLSTER) || (xHotspot == qk::QVR_HS_RIGHT_HIP_HOLSTER);
}

// vr_wpnholster.qc:117
void forcegrabbable_think_impl (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::forcegrabbable_think_impl);
	float t0 = qc::VR_EnemyGun_DepletedSkipped (self);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Run_RefusesEnt (self);
	}
	bi::propthink (t0 || F (OFS_RETURN) ? 0.0f : G->vr_weapondrop_particles_on);
}

// vr_wpnholster.qc:124
void forcegrabbable_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::forcegrabbable_think);
	qc::forcegrabbable_think_impl (self);
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
}

// vr_wpnholster.qc:145
void wpnthrow_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_think);
	// (player11: held stuck in a body, or tugged at: it is in use, its time to vanish starts as it is let go of)
	if (G->deathmatch != 0.0f && (qc::VR_Embed_Held (G->self) != 0.0f || qc::VR_AxeStick_Tugging (G->self) != 0.0f))
		qc::SetThrownWeaponTimeout (G->self, G->time + 20.0f);
	float t0 = G->deathmatch != 0.0f;
	if (QI (t0))
	{
		float t90 = qc::GetThrownWeaponTimeout (G->self);
		t0 = G->time > t90;
	}
	if (G->deathmatch && t0)
	{
		qc::VR_Saw_PropStop (G->self);
		qc::SUB_Remove (game::self ());
		return;
	}
	qc::VR_Saw_PropThink (game::self ());
	if (qc::VR_AxeStick_IsStuck (G->self) != 0.0f)
	{
		// stuck in something by its blade (vr_axestick.qc)
		qc::VR_AxeStick_Think ();
		if (E (G->self)->think == game::Fn (fnum::wpnthrow_think))
		{
			// (2: AXESTICK_PROP)
			float ternary = E (G->self)->vr_stick_kind == 2.0f && qc::VR_Embed_Held (G->self) ? G->time : G->time + 0.0199999996f;
			game::self ().set (&qfields::nextthink, ternary);
		}
		return;
	}
	qc::forcegrabbable_think_impl (game::self ());
	game::self ().set (&qfields::nextthink, G->time + 0.0199999996f);
}

// vr_wpnholster.qc:171
void forcegrabbable_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::forcegrabbable_touch);
	float finalDmg, adjDmg, wasAlive, t2;
	int t1 = I (77513); // (read before written on a path: the VM's slot)
	int ternary, ternary_77504, thrower, t0;
	glm::vec3 dir, v0;
	t0 = QI (E (G->self)->owner != G->world);
	if (t0)
	{
		t1 = QI (G->other == E (G->self)->owner);
	}
	if (QF (t0) && QF (t1))
	{
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// trigger field, do nothing
		return;
	}
	qc::VR_Prop_Flung (0.0f, 0.0f, 1.0f);
	if (!QI (E (G->self)->vr_rigid))
	{
		game::self ().set (&qfields::gravity, 0.0f);
	}
	t1 = QI (E (G->other)->takedamage);
	t0 = QI ((E (G->self)->throwhit == qk::QVR_THROWHIT_NEVER_HIT) && QF (t1));
	if (t0)
	{
		t1 = QI (qbi::vlen (E (G->self)->velocity));
		t1 = QI (QF (t1) < qc::VR_Thrown_HitSpeed (G->self));
	}
	if (QF (t0) && QF (t1))
	{
		if (QI (QCPP_SNE (E (G->self)->netname, qstr::empty)))
		{
			ternary = E (G->self)->netname.id ();
		}
		else
		{
			ternary = E (G->self)->classname.id ();
		}
		t0 = QI (qbi::vlen (E (G->self)->velocity));
		t0 = QI (QF (t0) / qc::VRMetersToUnits ());
		t1 = QI (qc::VR_Thrown_HitSpeed (G->self));
		t1 = QI (QF (t1) / qc::VRMetersToUnits ());
		bi::dprint (bi::sprintf (qstr::throw_hit_s_into_s_at, ternary, E (G->other)->classname.bits (), t0, t1));
		game::self ().set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
		game::self ().set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	}
	if (E (G->self)->throwhit == qk::QVR_THROWHIT_NEVER_HIT)
	{
		finalDmg = qc::VR_Thrown_Damage (G->self, qbi::vlen (E (G->self)->velocity));
		t0 = QI (qc::GetThrownWeaponDealDamage (G->self));
		t1 = QI (E (G->other)->takedamage);
		if (QF (t0) && QF (t1))
		{
			// systhrow (sysauditB top 3): the one strike of a thrown or flung thing, a prop's too (vr_carry.cpp
			// VR_Thrown_Strike): the zone (head vs body), the target's material (no blood from a crate), its sound, the
			// dismember and decap rules, and now a stagger by its momentum (a thrown weapon never staggered)
			// (its owner; past vr_throw_self_grace the player who threw it)
			thrower = qc::VR_Throw_Thrower (G->self).ofs ();
			wasAlive = E (G->other)->health > 0.0f && !E (G->other)->vr_corpse && !E (G->other)->vr_corpse_dying;
			const bool bladeFirst = G->vr_throw_bladestuck != 0.0f || qc::VR_Throw_PointFirst (G->self, G->other) != 0.0f;
			adjDmg = qc::VR_Thrown_Strike (G->self,
			                               G->other,
			                               Ent (thrower),
			                               finalDmg,
			                               bladeFirst ? 6.0f : 9.0f, // VR_HIT_BLADE, VR_HIT_BASH
			                               qc::VR_Thrown_Mass (G->self),
			                               qbi::vlen (E (G->self)->velocity));
			if (QI (QCPP_SNE (E (G->self)->netname, qstr::empty)))
			{
				ternary_77504 = E (G->self)->netname.id ();
			}
			else
			{
				ternary_77504 = E (G->self)->classname.id ();
			}
			t0 = QI (qbi::vlen (E (G->self)->velocity));
			t1 = QI (qbi::vlen (E (G->self)->velocity));
			t1 = QI (QF (t1) / qc::VRMetersToUnits ());
			t2 = qc::VR_Thrown_HitSpeed (G->self);
			t2 = t2 / qc::VRMetersToUnits ();
			bi::dprint (
			    bi::sprintf (qstr::throw_hit_s_into_s_at_2, ternary_77504, E (G->other)->classname.bits (), t0, t1, t2, adjDmg, finalDmg));
			bi::dprint (bi::sprintf (qstr::hands_g_x_2f_nl,
			                         E (G->self)->vr_throw_2h != 0.0f ? 2.0f : 1.0f,
			                         qc::VR_Thrown_2hMult (G->self)));
			if (G->other.ofs () == thrower)
			{
				bi::dprint (bi::sprintf (qstr::throw_s_fell_on_its_thrower,
				                         E (G->self)->classname.bits (),
				                         qbi::vlen (E (G->self)->velocity),
				                         G->time - E (G->self)->carry_letgo_time,
				                         adjDmg));
			}
			t0 = QI (wasAlive != 0.0f);
			if (t0)
			{
				t0 = QI ((E (G->other)->health <= 0.0f) || E (G->other)->vr_corpse);
				t1 = QI (E (G->other)->vr_corpse_dying);
				t0 = QI (QF (t0) || QF (t1));
			}
			if (wasAlive && QF (t0))
			{
				game::self ().set (&qfields::vr_throw_kill, G->time);
			}
			qc::VR_HotBlade_ThrownStruck (G->self,
			                              G->other,
			                              Ent (thrower),
			                              wasAlive,
			                              E (G->self)->origin,
			                              qbi::normalize (E (G->self)->velocity));
			// (not hit again as a flung prop as it bounces off: VR_FLING_REHIT)
			game::self ().set (&qfields::vr_fling_hit, G->time);
		}
		else
		{
			t0 = QI (qc::GetThrownWeaponMetalNoiseOnTouch (G->self) != 0.0f);
			if (t0)
			{
				qc::VR_SoundVaried (G->self, qk::CHAN_AUTO, qstr::player_axhit2_wav, 0.649999976f, qk::ATTN_NORM);
			}
			// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_BULLETPUFF, 24);
			bi::particle2 (E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 24.0f);
		}
		F (OFS_RETURN) = qc::GetThrownWeaponDisappearOnHit (G->self);
		if (F (OFS_RETURN) == 1.0f)
		{
			qc::VR_Saw_PropStop (G->self);
			bi::remove (G->self);
			return; // (sysauditB: not its fields written on the freed edict below)
		}
		game::self ().set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
		game::self ().set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	}
	t0 = QI (!E (G->self)->vr_rigid);
	if (t0)
	{
		t1 = QI (!(float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (qbi::vlen (E (G->self)->velocity) > 2.0f);
	}
	if (QF (t0) && QF (t1))
	{
		dir = qbi::normalize (E (G->self)->velocity);
		dir.z = 0.0f;
		v0 = E (G->self)->origin - (dir * 2.0f);
		bi::traceline (v0, E (G->self)->origin + (dir * 8.0f), 0.0f, G->self);
		if (G->trace_fraction != 1.0f)
		{
			bi::setorigin (G->self, G->trace_endpos - (dir * 8.0f));
		}
		dir = qbi::normalize (E (G->self)->velocity);
		dir.x = 0.0f;
		dir.y = 0.0f;
		v0 = E (G->self)->origin - (dir * 2.0f);
		bi::traceline (v0, E (G->self)->origin + (dir * 2.0f), 0.0f, G->self);
		if (G->trace_fraction != 1.0f)
		{
			bi::setorigin (G->self, G->trace_endpos - (dir * 2.0f));
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
	}
}

// vr_wpnholster.qc:292
void wpnthrow_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_touch);
	if (qc::VR_AxeStick_IsStuck (G->self) != 0.0f)
	{
		// stuck in something by its blade: bodies walking into it do nothing (vr_axestick.qc)
		return;
	}
	qc::forcegrabbable_touch ();
}

// vr_wpnholster.qc:303
void wpnthrow_handtouch_impl (float xHand, int ent, int entPlayer, int xOutEntWeapon, int xOutEntWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch_impl);
	int ternary_77513, ternary_77514;
	if (E (ent)->vr_wpn_from.ofs () == entPlayer)
	{
		float k = qbi::floor (qbi::random () * 3.0f);
		int grab = k < 1.0f ? qstr::vr_phys_grab_metal1_wav.id ()
		                    : (k < 2.0f ? qstr::vr_phys_grab_metal2_wav.id () : qstr::vr_phys_grab_metal3_wav.id ());
		if (E (ent)->weapon == WID_AXE)
		{
			grab = k < 1.0f ? qstr::vr_phys_grab_wood1_wav.id ()
			                : (k < 2.0f ? qstr::vr_phys_grab_wood2_wav.id () : qstr::vr_phys_grab_wood3_wav.id ());
		}
		qc::VR_SoundVaried (Ent (entPlayer),
		                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		                    Str (grab),
		                    0.899999976f,
		                    qk::ATTN_NORM);
		// (sysauditB: the taker's hand; self is the weapon on a hand's touch: VRGunHaptic gave none)
		{
			const SelfScope taker {Ent (entPlayer)};
			qc::VRGunHaptic (Ent (entPlayer), xHand, 0.119999997f, 75.0f, 0.699999988f);
		}
		bi::dprint (bi::sprintf (qstr::weapon_s_taken_back_s_nl, E (ent)->classname.bits (), grab));
	}
	else
	{
		qc::VR_SoundVaried (Ent (ent), qk::CHAN_AUTO, qstr::weapons_pkup_wav, 1.0f, qk::ATTN_NORM);
		{
			const SelfScope taker {Ent (entPlayer)};
			qc::VRGunHaptic (Ent (entPlayer), xHand, 0.300000012f, 75.0f, 1.0f);
		}
	}
	if (qc::VR_AxeStick_IsStuck (Ent (ent)) != 0.0f)
	{
		qc::VR_AxeStick_TakeOut (Ent (ent), Str::engine ("taken in a hand")); // out of what it was stuck in (vr_axestick.qc)
	}
	float spot = G->forcegrabCatching || E (ent)->vr_grab_by_handle
	                 ? 0.0f
	                 : bi::weapongrabspot (Ent (entPlayer), xHand, Ent (ent));
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		int ternary_77512 = xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ();
		glm::vec3 v4 = (E (entPlayer)->handpos * float (xHand != qk::cVR_OffHand)) +
		               (E (entPlayer)->offhandpos * float (xHand == qk::cVR_OffHand));
		float t4 = qbi::vlen (v4 - E (ent)->origin);
		if (spot == 5.0f)
		{
			ternary_77513 = qstr::anywhere_on_it.id ();
		}
		else
		{
			if (spot != 0.0f)
			{
				float t5 = bi::sprintf (qstr::by_its_hotspot_g, spot - 1.0f).bits ();
				ternary_77514 = QI (t5);
			}
			else
			{
				ternary_77514 = qstr::empty.id ();
			}
			ternary_77513 = ternary_77514;
		}
		bi::dprint (
		    bi::sprintf (qstr::weapon_s_taken_into_the_s, E (ent)->netname.bits (), ternary_77512, t4, ternary_77513));
	}
	// a chainsaw still running: its fuel as burnt, its sound the hand's from now on
	qc::VR_Saw_PropTaken (Ent (ent));
	float flags = E (ent)->weaponflags - (float)((int)E (ent)->weaponflags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
	if (spot != 0.0f)
	{
		flags = (float)((int)flags | (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
	}
	flags = qc::VR_RevGrip_OnTake (Ent (ent), Ent (entPlayer), xHand, flags, G->forcegrabCatching);
	QCPP_STOREP (xOutEntWeapon, QI (E (ent)->weapon));
	QCPP_STOREP (xOutEntWeaponFlags, QI (flags));
	// (its magazine, its id; a
	int ternary_77516 = E (ent)->weaponinst ? E (ent)->weaponinst.ofs () : qc::WeaponInst_New (0.0f).ofs ();
	qc::VRSetEntWeaponInst (Ent (entPlayer),
	                        xHand,
	                        Ent (QI (qc::WeaponInst_Owned (Ent (entPlayer), E (ent)->weapon, Ent (ternary_77516)).bits ())));
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		int ternary_77517 = xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ();
		bi::dprint (bi::sprintf (qstr::weapon_s_hand_takes_s_nl,
		                         ternary_77517,
		                         qc::VRWeaponInstDesc (Ent (entPlayer), xHand).bits ()));
	}
	// AD support: a flail's head lying about becomes the hand's (vr_ad_melee.qc)
	qc::VR_FlailHead_Taken (Ent (ent), Ent (entPlayer), xHand);
	// the toolgun's bloody shotguns: what their pickup gives (vr_mg3_weapons.qc)
	qc::MG3_Bloody_PropTaken (Ent (ent), Ent (entPlayer));
	bi::remove (Ent (ent));
	G->self = Ent (entPlayer);
	qc::W_SetCurrentAmmo (game::self ());
}

// vr_wpnholster.qc:372
float wpnthrow_midair_catch (Ent ent, Ent entPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_midair_catch);
	float window = qbi::cvar_hget (G->cvarh_vr_weapon_catch_window);
	if (((window <= 0.0f) || (float)((int)E (ent)->flags & (int)qk::FL_ONGROUND) || (E (ent)->fg_state == 1.0f)) ||
	    qbi::vlen (E (ent)->velocity) < 30.0f)
	{
		return 0.0f;
	}
	if (!QI (((!(!(float)((int)E (entPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) *
	          (xHand != qk::cVR_OffHand)) +
	         ((!(!(float)((int)E (entPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) *
	          (xHand == qk::cVR_OffHand))))
	{
		return 0.0f;
	}
	float grabbed = (E (entPlayer)->mainhand_lastgrabtime * (xHand != qk::cVR_OffHand)) +
	                (E (entPlayer)->offhand_lastgrabtime * (xHand == qk::cVR_OffHand));
	float t9 = E (entPlayer)->offhand_lastreleasetime * (xHand == qk::cVR_OffHand);
	float released = (E (entPlayer)->mainhand_lastreleasetime * (xHand != qk::cVR_OffHand)) + t9;
	if ((grabbed <= released) || (G->time >= (grabbed + window)))
	{
		return 0.0f;
	}
	if ((released + 0.125f) > grabbed)
	{
		return (E (ent)->velocity.z < 0.0f) && (G->time >= (released + 0.0500000007f));
	}
	return 1.0f;
}

// loosegun (his approval 2026-12-07: a loose gun on a corpse is taken every time, "I don't want it to look like the gun
// teleports in your hand from far away"): whether hand `xHand` of `entPlayer`, its fist on loose weapon `ent` (the
// engine's touch test, vr_physics.cpp onWeapon, decided that), takes it now. One test for the gun's own take
// (wpnthrow_handtouch_ent_hand) and the engine's choice between it and a corpse's limb under the same hand (gunUnderHand,
// which calls it by name): the run does not refuse it, the hand is free, its grip has just closed, in this frame too (VR_HandGrabUtil_PressedNow: the press frame's touches; or a force grab's or
// a mid-air catch's), and the hand is not on the magazine of this gun the other hand holds by its handle (holdpoint (c):
// that hand grips the magazine, VR_Reload_MagFrame through VR_PropFire's bracket, not a second hand on the gun).
float wpnthrow_hand_takes (Ent ent, Ent entPlayer, float xHand)
{
	QCPP_VM ();
	if (qc::VR_Run_RefusesEnt (ent) != 0.0f || qc::VR_Hand_Free (entPlayer, xHand, qk::QVR_HS_RIGHT_SHOULDER_HOLSTER) == 0.0f)
	{
		return 0.0f;
	}
	if (qc::VR_HandGrabUtil_StartedHandGrabbing (entPlayer, xHand) == 0.0f &&
	    qc::VR_HandGrabUtil_PressedNow (entPlayer, xHand) == 0.0f && G->forcegrabCatching == 0.0f &&
	    qc::wpnthrow_midair_catch (ent, entPlayer, xHand) == 0.0f)
	{
		return 0.0f;
	}
	const bool onMag = ((int)E (entPlayer)->flags & (int)qk::FL_CLIENT) != 0 &&
	                   (xHand == qk::cVR_OffHand ? E (entPlayer)->offhand_hotspot : E (entPlayer)->mainhand_hotspot) == 13.0f;
	const float otherHand = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	if (onMag && qc::VR_PropFire_Held (entPlayer, otherHand) == ent)
	{
		return 0.0f;
	}
	return 1.0f;
}

// vr_wpnholster.qc:396
float wpnthrow_handtouch_ent_hand (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch_ent_hand);
	int entPlayer = E (ent)->handtouch_ent.ofs ();
	// loosegun: the run's refusal (Melee Only: a gun is never taken in hand), the free hand (a busy hand catches no
	// weapon), the grip's start (or a force grab's or mid-air catch) and the hand on the magazine are wpnthrow_hand_takes,
	// the engine's too (vr_physics.cpp gunUnderHand); asked once, below (gemrev4: they were asked here first as well)
	int pWeaponPtr = QI (QF (qc::VRGetEntWeaponPtr (entPlayer, xHand)));
	int pWeaponFlagsPtr = QI (QF (qc::VRGetEntWeaponFlagsPtr (entPlayer, xHand)));
	float performWeaponSwitch = 0.0f;
	if (qc::VRGetHandtouchHand (ent) == xHand && qc::wpnthrow_hand_takes (ent, Ent (entPlayer), xHand) != 0.0f)
	{
		performWeaponSwitch = 1.0f;
	}
	else
	{
		if (qc::VRGetHandtouchHand (ent) == xHand && qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f)
		{
			int ternary = xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ();
			float t12 = ((!(!(float)((int)E (entPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) *
			             (xHand != qk::cVR_OffHand)) +
			            ((!(!(float)((int)E (entPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) *
			             (xHand == qk::cVR_OffHand));
			float t4 = G->time - ((E (entPlayer)->mainhand_lastgrabtime * (xHand != qk::cVR_OffHand)) +
			                      (E (entPlayer)->offhand_lastgrabtime * (xHand == qk::cVR_OffHand)));
			bi::dprint (bi::sprintf (qstr::weapon_s_not_taken_by_the,
			                         E (ent)->netname.bits (),
			                         ternary,
			                         G->time,
			                         t12,
			                         t4,
			                         G->time - ((E (entPlayer)->mainhand_lastreleasetime * (xHand != qk::cVR_OffHand)) +
			                                    (E (entPlayer)->offhand_lastreleasetime * (xHand == qk::cVR_OffHand)))));
		}
	}
	if (performWeaponSwitch != 0.0f)
	{
		if (!G->forcegrabCatching && qc::VR_Embed_Grip (ent, Ent (entPlayer), xHand))
		{
			return 1.0f;
		}
		qc::wpnthrow_handtouch_impl (xHand, ent.ofs (), entPlayer, pWeaponPtr, pWeaponFlagsPtr);
		return 1.0f;
	}
	return 0.0f;
}

// vr_wpnholster.qc:444
void wpnthrow_handtouch_ent (Ent entWpn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch_ent);
	// if(wpnthrow_handtouch_ent_hand(entWpn, cVR_OffHand)) { return; }
	if (qc::wpnthrow_handtouch_ent_hand (entWpn, 0.0f) != 0.0f)
	{
		return;
	}
	if (qc::wpnthrow_handtouch_ent_hand (entWpn, qk::cVR_MainHand) != 0.0f)
	{
		return;
	}
}

// vr_wpnholster.qc:450
void wpnthrow_handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch);
	if ((qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 2.0f) && qc::VR_AxeStick_IsStuck (G->self))
	{
		float t0 = qc::VRGetHandtouchHand (G->self);
		float t91 = qc::VRGetHandtouchHand (G->self);
		float t92 = qc::VR_HandGrabUtil_StartedHandGrabbing (Ent (QI (E (G->self)->handtouch_ent.bits ())), t91);
		bi::dprint (bi::sprintf (qstr::axestick_a_hand_g_on_the, t0, E (G->self)->netname.bits (), t92));
	}
	qc::wpnthrow_handtouch_ent (G->self);
}

// vr_wpnholster.qc:467
Str VRGetHolsterName (float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetHolsterName);
	if (xHolster == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		return qstr::left_shoulder;
	}
	if (xHolster == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		return qstr::right_shoulder;
	}
	if (xHolster == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		return qstr::left_thigh;
	}
	if (xHolster == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		return qstr::right_thigh;
	}
	if (xHolster == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		return qstr::left_waist;
	}
	if (xHolster == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		return qstr::right_waist;
	}
	bi::bprint (qstr::vrgetholstername_invalid_holster_id);
	bi::bprint (bi::ftos (xHolster));
	bi::bprint (qstr::nl);
	return Str (I (616));
}

// vr_wpnholster.qc:483
float VRIsHolsterHovered (Ent xEntPlayer, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsHolsterHovered);
	float t1 = QCPP_LOADF (xEntPlayer,
	                       game::at (G->holsterhover,
	                                 (xHolster - qk::QVR_HS_LEFT_SHOULDER_HOLSTER) - float (xHolster > 7.0f)));
	return t1;
}

// vr_wpnholster.qc:488
void VRSetHolsterHovered (Ent xEntPlayer, float xHolster, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetHolsterHovered);
	int t90 = game::at (G->holsterhover, (xHolster - qk::QVR_HS_LEFT_SHOULDER_HOLSTER) - float (xHolster > 7.0f));
	QSETF (xEntPlayer, t90, 206669, xValue);
}

// vr_wpnholster.qc:493
float VRIsHolsterPrevHovered (Ent xEntPlayer, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsHolsterPrevHovered);
	float t1 = QCPP_LOADF (xEntPlayer,
	                       game::at (G->holsterprevhover,
	                                 (xHolster - qk::QVR_HS_LEFT_SHOULDER_HOLSTER) - float (xHolster > 7.0f)));
	return t1;
}

// vr_wpnholster.qc:500
void UpdateHolsterHover (Ent xEntPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::UpdateHolsterHover);
	QSETF (xEntPlayer, fld::holsterprevhover, 206679, E (xEntPlayer)->holsterhover_0_);
	QSETF (xEntPlayer, I (g::holsterprevhover + 1), 206682, QCPP_LOADF (xEntPlayer, I (g::holsterhover + 1)));
	QSETF (xEntPlayer, I (g::holsterprevhover + 2), 206685, QCPP_LOADF (xEntPlayer, I (g::holsterhover + 2)));
	QSETF (xEntPlayer, I (g::holsterprevhover + 3), 206688, QCPP_LOADF (xEntPlayer, I (g::holsterhover + 3)));
	QSETF (xEntPlayer, I (g::holsterprevhover + 4), 206691, QCPP_LOADF (xEntPlayer, I (g::holsterhover + 4)));
	QSETF (xEntPlayer, I (g::holsterprevhover + 5), 206694, QCPP_LOADF (xEntPlayer, I (g::holsterhover + 5)));
	QSETF (xEntPlayer, fld::holsterhover, 206696, 0.0f);
	QSETF (xEntPlayer, I (g::holsterhover + 1), 206698, 0.0f);
	QSETF (xEntPlayer, I (g::holsterhover + 2), 206700, 0.0f);
	QSETF (xEntPlayer, I (g::holsterhover + 3), 206702, 0.0f);
	QSETF (xEntPlayer, I (g::holsterhover + 4), 206704, 0.0f);
	QSETF (xEntPlayer, I (g::holsterhover + 5), 206706, 0.0f);
}

// vr_wpnholster.qc:516
void VRHolsterHaptic (Ent self, Ent xEntPlayer, float xHand, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterHaptic);
	if (!QI (E (xEntPlayer)->ishuman))
	{
		return;
	}
	float holsterHapticsMode = bi::clientpref (xEntPlayer, G->cvarh_vr_holster_haptics);
	// if(holsterHapticsMode == 1 /* continuous ./)
	if (holsterHapticsMode == 1.0f)
	{
		qc::VRGunHaptic (self, xHand, 0.100000001f, 75.0f, 0.0199999996f);
		return;
	}
	// holsterHapticsMode == 2 /* once ./)
	if ((!qc::VRIsHolsterPrevHovered (xEntPlayer, xHolster) && qc::VRIsHolsterHovered (xEntPlayer, xHolster)) &&
	    (holsterHapticsMode == 2.0f))
	{
		float t = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_holster_haptic_time));
		qc::VR_Haptic_HolsterHover (xHand);
		game::dprint (qstr::holster_haptic_hand,
		              xHand,
		              qstr::holster,
		              xHolster,
		              qstr::comma_space,
		              qbi::rint (t * 1000.0f),
		              qstr::ms_nl);
	}
}

// vr_wpnholster.qc:545
void VRHolsterHapticBuzz (Ent self, Ent xEntPlayer, float xHand, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterHapticBuzz);
	if (!QI (E (xEntPlayer)->ishuman))
	{
		return;
	}
	qc::VRGunHaptic (self, xHand, 0.100000001f, 75.0f, 0.5f);
}

// vr_wpnholster.qc:555
void SetThrownWeaponMetalNoiseOnTouch (Ent ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponMetalNoiseOnTouch);
	ent.set (&qfields::fixangle, xValue);
}

// vr_wpnholster.qc:560
float GetThrownWeaponMetalNoiseOnTouch (Ent ent)
{
	const FnFrame frame (fnum::GetThrownWeaponMetalNoiseOnTouch);
	return E (ent)->fixangle;
}

// vr_wpnholster.qc:565
void SetThrownWeaponDisappearOnHit (Ent ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponDisappearOnHit);
	ent.set (&qfields::lip, xValue);
}

// vr_wpnholster.qc:570
float GetThrownWeaponDisappearOnHit (Ent ent)
{
	const FnFrame frame (fnum::GetThrownWeaponDisappearOnHit);
	return E (ent)->lip;
}

// vr_wpnholster.qc:575
void SetThrownWeaponDealDamage (Ent ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponDealDamage);
	ent.set (&qfields::health, xValue);
}

// vr_wpnholster.qc:580
float GetThrownWeaponDealDamage (Ent ent)
{
	const FnFrame frame (fnum::GetThrownWeaponDealDamage);
	return E (ent)->health;
}

// vr_wpnholster.qc:585
void SetThrownWeaponBaseDamage (Ent ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponBaseDamage);
	ent.set (&qfields::frags, xValue);
}

// vr_wpnholster.qc:590
float GetThrownWeaponBaseDamage (Ent ent)
{
	const FnFrame frame (fnum::GetThrownWeaponBaseDamage);
	return E (ent)->frags;
}

// vr_wpnholster.qc:596
void SetThrownWeaponTimeout (Ent ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponTimeout);
	ent.set (&qfields::thrownweapon_timeout, xValue);
}

// vr_wpnholster.qc:601
float GetThrownWeaponTimeout (Ent ent)
{
	const FnFrame frame (fnum::GetThrownWeaponTimeout);
	return E (ent)->thrownweapon_timeout;
}

// vr_wpnholster.qc:606
void MakeGrabbable (Ent newmis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MakeGrabbable);
	newmis.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	newmis.set (&qfields::solid, qk::SOLID_BBOX);
	newmis.set (&qfields::throwhit, qk::QVR_THROWHIT_NEVER_HIT);
	newmis.set (&qfields::throwstabilizedim, -1.0f);
	newmis.set (&qfields::flags, (float)((int)E (newmis)->flags | (int)qk::FL_EASYHANDTOUCH));
	qc::SetThrownWeaponMetalNoiseOnTouch (newmis, 0.0f);
}

// vr_wpnholster.qc:627
void MakeThrown ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MakeThrown);
	float xWeapon = F (OFS_PARM2);
	float xWeaponFlags = F (OFS_PARM3);
	float ternary;
	int newmis = I (OFS_PARM0);
	int thrower = I (OFS_PARM1);
	int xInst = I (OFS_PARM4);
	int t1;
	glm::vec3 xOrigin = QV (OFS_PARM5);
	glm::vec3 xRotation = QV (OFS_PARM6);
	glm::vec3 xThrowVel = QV (OFS_PARM7);
	glm::vec3 v0;
	glm::vec3 xAVel = QV (54559);
	float xDisappearOnHit = F (54562);
	float xDealDamage = F (54605);
	float xBaseDamage = F (54608);
	qc::MakeGrabbable (Ent (newmis));
	Ent (newmis).set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	qc::SetThrownWeaponDisappearOnHit (Ent (newmis), xDisappearOnHit);
	qc::SetThrownWeaponDealDamage (Ent (newmis), xDealDamage);
	// SetThrownWeaponBaseDamage(newmis, xBaseDamage * (xWeapon == WID_SWORD ? VR_SwordKind_DamageMult(xWeaponFlags) : 1));
	if (xWeapon == 13.0f)
	{
		t1 = QI (qc::VR_SwordKind_DamageMult (xWeaponFlags));
		ternary = QF (t1);
	}
	else
	{
		ternary = 1.0f;
	}
	qc::SetThrownWeaponBaseDamage (Ent (newmis), xBaseDamage * ternary);
	qc::SetThrownWeaponMetalNoiseOnTouch (Ent (newmis), 1.0f);
	Ent (newmis).set (&qfields::owner, Ent (thrower));
	Ent (newmis).set (&qfields::vr_throw_self, 0.0f);
	// (its blow the weapon's: vr_dmgcredit.qc)
	qc::VR_DamageCredit_SetWeapon (Ent (newmis), xWeapon);
	Ent (newmis).set (&qfields::throwstabilize, 8.0f);
	Ent (newmis).set (&qfields::throwstabilizedim, qc::WeaponIdToThrowStabilizeDim (xWeapon));
	Ent (newmis).set (&qfields::angles, xRotation);
	QSETF (newmis, fld::angles, 206863, E (newmis)->angles.x * -1.0f);
	Ent (newmis).set (&qfields::touch, game::Fn (fnum::wpnthrow_touch));
	Ent (newmis).set (&qfields::handtouch, game::Fn (fnum::wpnthrow_handtouch));
	Ent (newmis).set (&qfields::classname, qstr::thrown_weapon);
	Ent (newmis).set (&qfields::netname, qc::WeaponNameOf (xWeapon, xWeaponFlags));
	Ent (newmis).set (&qfields::avelocity, xAVel);
	Ent (newmis).set (&qfields::waterlevel, 0.0f);
	// water frame counter
	Ent (newmis).set (&qfields::ammocounter, 0.0f);
	Ent (newmis).set (&qfields::think, game::Fn (fnum::wpnthrow_think));
	Ent (newmis).set (&qfields::nextthink, G->time + 0.0199999996f);
	// removal time (timeout) in deathmatch
	qc::SetThrownWeaponTimeout (Ent (newmis), G->time + qk::VR_WPN_DM_LIFETIME);
	Ent (newmis).set (&qfields::weapon, xWeapon);
	Ent (newmis).set (&qfields::weaponflags, xWeaponFlags);
	// its record: its magazine, its id
	Ent (newmis).set (&qfields::weaponinst, Ent (xInst ? xInst : qc::WeaponInst_New (0.0f).ofs ()));
	float t0 = qc::WeaponIdToThrowBounds (xWeapon);
	v0.x = t0;
	v0.y = t0;
	v0.z = t0;
	// (AD support: an upgraded one's own)
	bi::setmodel (Ent (newmis), Str (QI (qc::AD_WeaponModel (xWeapon, xWeaponFlags, E (newmis)->weaponinst).bits ())));
	bi::setsize (Ent (newmis), glm::vec3 (0.0f, 0.0f, 0.0f) - v0, v0);
	bi::setorigin (Ent (newmis), xOrigin);
	// (a player's: vr_throw_inherit of it)
	glm::vec3 v1 = E (thrower)->velocity;
	Ent (newmis).set (&qfields::velocity, xThrowVel + (v1 * qc::VR_Throw_Inherit (Ent (thrower))));
	t1 = QI (qbi::vlen (xThrowVel));
	float t90 = qc::VR_Thrown_Lenient (Ent (newmis));
	if (QF (t1) >= (qk::VR_THROW_MISSILE_SPEED * t90))
	{
		// (a player's throw spares him only for vr_throw_self_grace)
		qc::VR_Throw_SelfStart (Ent (newmis), Ent (thrower));
	}
	else if ((float)((int)E (thrower)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		t1 = QI (qbi::vlen (xThrowVel));
		float t91 = qc::VR_Thrown_Lenient (Ent (newmis));
		bi::dprint (bi::sprintf (qstr::thrown_s_let_go_of_gently,
		                         E (newmis)->netname.bits (),
		                         t1,
		                         qk::VR_THROW_MISSILE_SPEED * t91,
		                         E (thrower)->netname.bits ()));
	}
	Ent (newmis).set (&qfields::vr_rigid, 1.0f);
	Ent (newmis).set (&qfields::vr_spin, qc::VRThrowSpinCapped (xAVel * 0.0175000001f));
	Ent (newmis).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	QCPP_DONE ();
	return;
}

// vr_wpnholster.qc:706
glm::vec3 LegacyThrowVelocity (float xWeapon, glm::vec3 xThrowVel)
{
	const FnFrame frame (fnum::LegacyThrowVelocity);
	glm::vec3 v0 = xThrowVel * 120.0f;
	v0 = v0 * qc::WeaponIdToThrowMult (xWeapon);
	return v0;
}

// vr_wpnholster.qc:711
glm::vec3 LegacyThrowSpin (glm::vec3 xThrowVel, glm::vec3 xAVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LegacyThrowSpin);
	bi::makevectors (xThrowVel);
	glm::vec3 v0 = ((xAVel.x * G->v_forward) * 30.0f) + ((xAVel.y * G->v_right) * -30.0f);
	return v0 + ((xAVel.z * G->v_up) * -30.0f);
}

// vr_wpnholster.qc:719
float VRMetersToUnits ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMetersToUnits);
	return qbi::cvar_hget (G->cvarh_vr_world_scale) / 0.0381000005f;
}

// vr_wpnholster.qc:726
float VR_Throw_Gravity ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Gravity);
	if (qbi::cvar_hget (G->cvarh_vr_throw_gravity) > 0.0f)
	{
		float t0 = qbi::cvar_hget (G->cvarh_vr_throw_gravity);
		return t0 * qc::VRMetersToUnits ();
	}
	return qbi::cvar_hget (G->cvarh_sv_gravity);
}

// vr_wpnholster.qc:736
float VR_Throw_GravityScale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_GravityScale);
	if (qbi::cvar_hget (G->cvarh_sv_gravity) > 0.0f)
	{
		float t0 = qc::VR_Throw_Gravity ();
		return t0 / qbi::cvar_hget (G->cvarh_sv_gravity);
	}
	return 0.0f;
}

// vr_wpnholster.qc:746
float VR_Throw_DmgSpeed ()
{
	const FnFrame frame (fnum::VR_Throw_DmgSpeed);
	return (700.0f * qc::VRMetersToUnits ()) / 120.0f;
}

// vr_wpnholster.qc:757
void CreateThrownWeapon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CreateThrownWeapon);
	float xWeapon = F (OFS_PARM1);
	float xWeaponFlags = F (OFS_PARM2);
	int thrower = I (OFS_PARM0);
	int xInst = I (OFS_PARM3);
	glm::vec3 xOrigin = QV (OFS_PARM4);
	glm::vec3 xRotation = QV (OFS_PARM5);
	glm::vec3 xThrowVel = QV (OFS_PARM6);
	glm::vec3 xAVel = QV (OFS_PARM7);
	float xDisappearOnHit = F (54559);
	float xDealDamage = F (54562);
	float xBaseDamage = F (54605);
	if (!QI (qc::VR_Pack_WeaponAvailable (xWeapon)))
	{
		I (OFS_RETURN) = G->world.ofs ();
		return;
	}
	xWeaponFlags = qc::VR_Pack_WeaponFlags (xWeapon, xWeaponFlags);
	int newmis = bi::spawn ().ofs ();
	QSETV (54559, xAVel);
	F (54562) = xDisappearOnHit;
	F (54605) = xDealDamage;
	F (54608) = xBaseDamage;
	QCALL (qc::MakeThrown, newmis, thrower, xWeapon, xWeaponFlags, xInst, xOrigin, xRotation, xThrowVel);
	// (a gibbed one's head: TryEnemyDrop after ThrowHead)
	if ((float)((int)E (thrower)->flags & (int)qk::FL_MONSTER) || E (thrower)->vr_was_monster)
	{
		// dropped by a monster: it can't hurt players just yet (vr_prop_drop_grace)
		Ent (newmis).set (&qfields::vr_monster_drop, G->time);
		// (its record: still a monster's drop in a hand, a holster, dropped again)
		E (newmis)->weaponinst.set (&qfields::vr_enemy_drop, 1.0f);
	}
	Ent (newmis).set (&qfields::vr_drop_born, G->time);
	Ent (newmis).set (&qfields::vr_depleted, qc::VR_Weapon_Spent (xWeapon, E (newmis)->weaponinst));
	if (xWeapon == WID_FLAREGUN)
	{
		// (its muzzles sooted by the flares fired: vr_flaregun.qc)
		Ent (newmis).set (&qfields::skin, qc::VR_FlareGun_Skin (E (E (newmis)->weaponinst)->wi_clip));
	}
	// (a single-use enemy weapon: at most vr_enemy_weapon_drop_max lie about)
	qc::VR_EnemyWeapons_MakeRoom (Ent (newmis));
	// AD support: a flamethrower's or poison sprayer's tank with it (vr_ad_enemyguns.qc)
	qc::VR_FuelTank_Attach (Ent (newmis), Ent (thrower));
	// AD support: the death sergeant's flail's head on its chain (vr_ad_melee.qc)
	qc::VR_FlailHead_Attach (Ent (newmis), Ent (thrower));
	I (OFS_RETURN) = newmis;
	return;
}

// vr_wpnholster.qc:793
glm::vec3 randomVec (float range)
{
	const FnFrame frame (fnum::randomVec);
	glm::vec3 res;
	res.x = qc::crandom () * range;
	res.y = qc::crandom () * range;
	res.z = qc::crandom () * range;
	return res;
}

// vr_wpnholster.qc:804
void CreateWeaponDrop (Ent thrower, float xWeapon, glm::vec3 xOrigin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CreateWeaponDrop);
	glm::vec3 throwVel = qc::randomVec (0.899999976f);
	throwVel.z = 1.10000002f + (qbi::random () * 1.10000002f);
	// WeaponInst_Owned(thrower, xWeapon, WeaponInst_New(WeaponIdToBaseClipSize(xWeapon))) /* a new one, loaded (a player's: his variant) ./,
	int t90 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (xWeapon)).ofs ();
	int t91 = qc::WeaponInst_OwnedNew (thrower.ofs (), xWeapon, t90); // (weaponident: a new record)
	float t0 = QF (t91);
	glm::vec3 v0 = qc::randomVec (180.0f);
	glm::vec3 v1 = qc::LegacyThrowVelocity (xWeapon, throwVel);
	QSETV (OFS_RETURN, qc::randomVec (20.0f));
	QSETV (OFS_RETURN, qc::LegacyThrowSpin (throwVel, QV (OFS_RETURN)));
	glm::vec3 v2 = QV (OFS_RETURN);
	float t92 = qc::WeaponIdToThrowDamage (xWeapon);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t92;
	QCALL (qc::CreateThrownWeapon, thrower, xWeapon, 0.0f, t0, xOrigin, v0, v1, v2);
}

// vr_wpnholster.qc:825
Ent VR_DeathDropOf (Ent thrower, float xWeapon, float xFlags, Ent xInst, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDropOf);
	if (xWeapon == WID_FIST)
	{
		return G->world;
	}
	if (xHand != 0.0f)
	{
		// a hand's state, not the weapon's (as a hand's throw)
		xFlags = xFlags - (float)((int)xFlags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
		xFlags = xFlags - (float)((int)xFlags & (int)qk::QVR_WPNFLAG_SAW_STATE);
	}
	xInst = qc::WeaponInst_Ensure (thrower, xInst, xWeapon, qc::WeaponIdToBaseClipSize (xWeapon));
	glm::vec3 throwVel = qc::randomVec (0.899999976f);
	throwVel.z = 1.10000002f + (qbi::random () * 1.10000002f);
	glm::vec3 v0 = qc::randomVec (180.0f);
	glm::vec3 v1 = qc::LegacyThrowVelocity (xWeapon, throwVel);
	QSETV (OFS_RETURN, qc::randomVec (20.0f));
	QSETV (OFS_RETURN, qc::LegacyThrowSpin (throwVel, QV (OFS_RETURN)));
	glm::vec3 v2 = QV (OFS_RETURN);
	float t90 = qc::WeaponIdToThrowDamage (xWeapon);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t90;
	return Ent (QCALLI (qc::CreateThrownWeapon, thrower, xWeapon, xFlags, xInst, E (thrower)->origin, v0, v1, v2));
}

// vr_wpnholster.qc:849
void VR_DeathDrops (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDrops);
	qc::VR_DeathDropOf (p, E (p)->weapon, E (p)->weaponflags, E (p)->weaponinst, 1.0f);
	qc::VR_DeathDropOf (p, E (p)->weapon2, E (p)->weaponflags2, E (p)->weaponinst2, 1.0f);
	p.set (&qfields::weaponinst, G->world);
	p.set (&qfields::weaponinst2, G->world);
	float hs = qk::QVR_HS_LEFT_SHOULDER_HOLSTER;
	while (frame.turn () && (hs <= qk::QVR_HS_RIGHT_UPPER_HOLSTER))
	{
		// (not a holster)
		if (hs != qk::QVR_HS_HAND_SWITCH)
		{
			int t0 = QI (qc::VR_Grapple_HolsterWeapon (p, hs));
			float t1 = qc::VR_Grapple_HolsterFlags (p, hs);
			int t90 = qc::VRGetEntHolsterWeaponInst (p, hs).ofs ();
			qc::VR_DeathDropOf (p, QF (t0), t1, Ent (t90), 0.0f);
			qc::VRSetEntHolsterWeaponInst (p, hs, G->world);
		}
		hs = hs + 1.0f;
	}
}

// vr_wpnholster.qc:868
void CreateAmmoBoxWeaponDrop (Ent thrower, float xWeapon, glm::vec3 xOrigin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CreateAmmoBoxWeaponDrop);
	glm::vec3 throwVel = qc::randomVec (0.100000001f);
	throwVel.z = 0.200000003f + (qbi::random () * 0.100000001f);
	// WeaponInst_Owned(thrower, xWeapon, WeaponInst_New(WeaponIdToBaseClipSize(xWeapon))) /* a new one, loaded (a player's: his variant) ./,
	int t90 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (xWeapon)).ofs ();
	int t91 = qc::WeaponInst_OwnedNew (thrower.ofs (), xWeapon, t90); // (weaponident: a new record)
	float t0 = QF (t91);
	glm::vec3 v0 = qc::randomVec (180.0f);
	glm::vec3 v1 = qc::LegacyThrowVelocity (xWeapon, throwVel);
	QSETV (OFS_RETURN, qc::randomVec (20.0f));
	QSETV (OFS_RETURN, qc::LegacyThrowSpin (throwVel, QV (OFS_RETURN)));
	glm::vec3 v2 = QV (OFS_RETURN);
	float t92 = qc::WeaponIdToThrowDamage (xWeapon);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t92;
	QCALL (qc::CreateThrownWeapon, thrower, xWeapon, 0.0f, t0, xOrigin, v0, v1, v2);
}

// vr_wpnholster.qc:891
float VRAngleBetween (glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRAngleBetween);
	glm::vec3 c;
	c.x = (xA.y * xB.z) - (xA.z * xB.y);
	c.y = (xA.z * xB.x) - (xA.x * xB.z);
	c.z = (xA.x * xB.y) - (xA.y * xB.x);
	return bi::atan2 (qbi::vlen (c), qdot (xA, xB)) * 57.2957764f;
}

// vr_wpnholster.qc:905
glm::vec3 VRThrowAssist (Ent xThrower, glm::vec3 xOrigin, glm::vec3 xVel, float xGravity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRThrowAssist);
	glm::vec3 aim;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_throw_assist)))
	{
		return xVel;
	}
	float speed = qbi::vlen (xVel);
	if ((speed < 1.0f) || (xGravity <= 0.0f))
	{
		return xVel;
	}
	glm::vec3 dir = qbi::normalize (xVel);
	float cone = qbi::cvar_hget (G->cvarh_vr_throw_assist_cone);
	float full = qbi::cvar_hget (G->cvarh_vr_throw_assist_full);
	float range = qbi::cvar_hget (G->cvarh_vr_throw_assist_range);
	glm::vec3 flatVel = xVel;
	flatVel.z = 0.0f;
	float flatSpeed = qbi::vlen (flatVel);
	if (flatSpeed < 1.0f)
	{
		flatSpeed = 1.0f;
	}
	int best = G->world.ofs ();
	float bestScore = 1000000.0f;
	float bestAngle = 0.0f;
	glm::vec3 bestPos = glm::vec3 (0.0f, 0.0f, 0.0f);
	RadiusList inRange (xOrigin, range);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		if ((e != xThrower.ofs ()) && E (e)->takedamage && (E (e)->health > 0.0f) &&
		    ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) || (E (e)->solid == qk::SOLID_BSP)) &&
		    QCPP_SNE (E (e)->classname, qstr::player))
		{
			glm::vec3 c = (E (e)->absmin + E (e)->absmax) * 0.5f;
			glm::vec3 flat = c - xOrigin;
			flat.z = 0.0f;
			c = c + (E (e)->velocity * (qbi::vlen (flat) / flatSpeed));
			float a = qc::VRAngleBetween (dir, qbi::normalize (c - xOrigin));
			if (a <= cone)
			{
				bi::traceline (xOrigin, c, 1.0f, xThrower);
				if ((G->trace_fraction == 1.0f) || (G->trace_ent.ofs () == e))
				{
					float score = (a / cone) + ((0.200000003f * qbi::vlen (c - xOrigin)) / range);
					if (score < bestScore)
					{
						bestScore = score;
						best = e;
						bestAngle = a;
						bestPos = c;
					}
				}
			}
		}
		e = inRange.next ();
	}
	if (best == G->world.ofs ())
	{
		return xVel;
	}
	glm::vec3 d = bestPos - xOrigin;
	glm::vec3 flatD = d;
	flatD.z = 0.0f;
	float x = qbi::vlen (flatD);
	float y = d.z;
	float g_ = xGravity;
	float s = speed;
	float disc = (((s * s) * s) * s) - (g_ * (((g_ * x) * x) + (((2.0f * y) * s) * s)));
	if (disc < 0.0f)
	{
		s = speed * (1.0f + qbi::cvar_hget (G->cvarh_vr_throw_assist_speed));
		disc = (((s * s) * s) * s) - (g_ * (((g_ * x) * x) + (((2.0f * y) * s) * s)));
	}
	if ((disc >= 0.0f) && (x > 1.0f))
	{
		float theta = bi::atan2 ((s * s) - qbi::sqrt (disc), g_ * x);
		aim = (qbi::normalize (flatD) * qbi::cos (theta)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::sin (theta));
	}
	else
	{
		s = speed;
		aim = qbi::normalize (flatD) * (flatSpeed / speed);
		aim.z = dir.z;
		aim = qbi::normalize (aim);
	}
	float k = qbi::cvar_hget (G->cvarh_vr_throw_assist_strength);
	if ((bestAngle > full) && (cone > full))
	{
		k = (k * (cone - bestAngle)) / (cone - full);
	}
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::particle2 (bestPos, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNPICKUP, 8.0f);
	}
	return qbi::normalize ((dir * (1.0f - k)) + (aim * k)) * (speed + ((s - speed) * k));
}

// vr_wpnholster.qc:1023
glm::vec3 VRThrowSpinCapped (glm::vec3 xAVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRThrowSpinCapped);
	float rate = qbi::vlen (xAVel);
	float spinMax = qbi::cvar_hget (G->cvarh_vr_throw_spin_max);
	if ((rate > spinMax) && (rate > 0.0f))
	{
		return xAVel * (spinMax / rate);
	}
	return xAVel;
}

// vr_wpnholster.qc:1038
glm::vec3 VR_Throw_WeaponVel (float xWeapon, float xWeaponFlags, glm::vec3 xVel, glm::vec3 xFlick, float xHands, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_WeaponVel);
	float t0 = qc::WeaponIdToThrowMult (xWeapon) - 1.0f;
	float weight = 1.0f + (t0 * qbi::cvar_hget (G->cvarh_vr_throw_weight_influence));
	// (systhrow, sysauditB Thrown 6: AD_WeaponModel, an upgraded AD weapon's own model's mass: the one it hits with;
	// xInst its record, world: the base model's, as before)
	float throwMass = bi::weaponvalue (qc::AD_WeaponModel (xWeapon, xWeaponFlags, xInst), qstr::w_mass);
	glm::vec3 v0 = bi::throwvelocity (xVel, xFlick, throwMass, xHands);
	v0 = v0 * qc::VRMetersToUnits ();
	return (v0 * weight) * qbi::cvar_hget (G->cvarh_vr_weapon_throw_velocity_mult);
}
glm::vec3 VR_Throw_WeaponVel (float xWeapon, float xWeaponFlags, glm::vec3 xVel, glm::vec3 xFlick, float xHands)
{
	return VR_Throw_WeaponVel (xWeapon, xWeaponFlags, xVel, xFlick, xHands, Ent ());
}

// vr_wpnholster.qc:1052
void DropWeaponInHandScaled (Ent self, Ent ent, float xHand, float xWeapon, float xWeaponFlags, float xVelScale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DropWeaponInHandScaled);
	float twoHThrowVelMult;
	glm::vec3 throwVel, throwFlick;
	if ((((E (ent)->weapon * (xHand != qk::cVR_OffHand)) + (E (ent)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f) != 0.0f)
	{
		return;
	}
	int inst = qc::VRGetEntWeaponInst (ent, xHand).ofs ();
	float throwHands = 1.0f;
	if (self->last_2h_time > 0.0f && (G->time - self->last_2h_time) < 1.0f)
	{
		bi::dprint (bi::sprintf (qstr::throw_a_weapon_held_in_both, G->time - self->last_2h_time));
	}
	// (its foregrip let go of within vr_throw_2h_window: vr_carry.qc)
	if (qc::VR_Throw_2hRecent (self->last_2h_time) != 0.0f)
	{
		twoHThrowVelMult = qbi::cvar_hget (G->cvarh_vr_2h_throw_velocity_mult);
		// throwVel = (VRGetHandThrowVel(xHand) + VRGetHandThrowVel(VRGetOtherHand(xHand))) / 2 * twoHThrowVelMult;
		// (systhrow, sysauditB Thrown 5: the one two-hand throw model, a prop's too: VR_Throw_HandsVel)
		throwVel = qc::VR_Throw_HandsVel (self, xHand, 2.0f, twoHThrowVelMult, throwFlick);
		throwHands = 2.0f;
	}
	else
	{
		twoHThrowVelMult = 1.0f;
		// throwVel = VRGetHandThrowVel(xHand); throwFlick = VRGetHandThrowFlick(xHand);
		throwVel = qc::VR_Throw_HandsVel (self, xHand, 1.0f, 1.0f, throwFlick);
		// wpnstate2: not let go of now (a swap, a disarm, a scripted drop): the hand's own motion, not its last release's
		if (qc::VR_Throw_Stale (self, xHand) != 0.0f)
		{
			throwVel = xHand != qk::cVR_OffHand ? self->handvel : self->offhandvel;
			throwFlick = glm::vec3 (0.0f);
		}
	}
	// (systhrow, sysauditB Thrown 6: an upgraded AD weapon's own model, the one it flies and hits with: CreateThrownWeapon)
	float throwMass = bi::weaponvalue (qc::AD_WeaponModel (xWeapon, xWeaponFlags, Ent (inst)), qstr::w_mass);
	glm::vec3 asThrown = qc::VR_Throw_WeaponVel (xWeapon, xWeaponFlags, throwVel, throwFlick, throwHands, Ent (inst));
	glm::vec3 throwVelUnits = asThrown * xVelScale;
	float throwGravity = qc::VR_Throw_Gravity ();
	glm::vec3 handNow = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                    (self->offhandpos * float (xHand == qk::cVR_OffHand));
	glm::vec3 origin = qc::VR_Throw_BackProject (self,
	                                             ent,
	                                             xHand,
	                                             handNow,
	                                             handNow,
	                                             throwVelUnits,
	                                             glm::vec3 (0.0f, 0.0f, 0.0f),
	                                             glm::vec3 (0.0f, 0.0f, 0.0f),
	                                             throwGravity);
	throwVelUnits = G->vr_throw_vel;
	float age = G->vr_throw_age;
	glm::vec3 throwRot = (self->handrot * float (xHand != qk::cVR_OffHand)) +
	                     (self->offhandrot * float (xHand == qk::cVR_OffHand));
	if ((float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_REVGRIP) &&
	    !(float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED))
	{
		glm::vec3 revAt = origin + bi::weapondrawnpose (ent, xHand, 50.0f);
		// never inside a wall
		bi::traceline (origin, revAt, 1.0f, ent);
		origin = G->trace_endpos;
		throwRot = bi::weapondrawnpose (ent, xHand, 49.0f);
		bi::dprint (bi::sprintf (qstr::thrown_held_reversed_angles_v_the,
		                         throwRot,
		                         (self->handrot * float (xHand != qk::cVR_OffHand)) +
		                             (self->offhandrot * float (xHand == qk::cVR_OffHand))));
	}
	if ((float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED) &&
	    qvne (bi::weapondrawnpose (ent, xHand, 2.0f), glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		glm::vec3 carriedAt = origin + (bi::weapondrawnpose (ent, xHand, 0.0f) - handNow);
		// never inside a wall
		bi::traceline (origin, carriedAt, 1.0f, ent);
		origin = G->trace_endpos;
		if (G->trace_fraction < 1.0f)
		{
			origin = origin - (qbi::normalize (carriedAt - handNow) * 2.0f);
		}
		throwRot = bi::weapondrawnpose (ent, xHand, 1.0f);
		bi::dprint (bi::sprintf (qstr::thrown_carried_off_its_handle_from, origin, handNow, throwRot));
	}
	if (xVelScale == 1.0f)
	{
		throwVelUnits = qc::VRThrowAssist (ent, origin, throwVelUnits, throwGravity);
	}
	// float sawRuns = xWeapon == WID_CHAINSAW && (xWeaponFlags & QVR_WPNFLAG_SAW_RUNNING) && inst.wi_clip > 0 &&
	float t19 = (float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_SAW_RUNNING);
	float sawRuns = (xWeapon == 14.0f) && t19 && (E (inst)->wi_clip > 0.0f) &&
	                (qbi::cvar_hget (G->cvarh_vr_chainsaw_drop_run) > 0.0f);
	// a hand's state, not the weapon's
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
	// (the hand's chainsaw's engine stops)
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_SAW_STATE);
	if (xWeapon == WID_LIGHTNING)
	{
		qc::sound (ent,
		           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		           qstr::misc_null_wav,
		           1.0f,
		           qk::ATTN_NORM);
	}
	float t90 = qc::WeaponIdToThrowDamage (xWeapon);
	F (54559) = 0.0f;
	F (54562) = 1.0f;
	F (54605) = t90;
	int thrown = QCALLI (qc::CreateThrownWeapon,
	                     ent,
	                     xWeapon,
	                     xWeaponFlags,
	                     inst,
	                     origin,
	                     throwRot,
	                     throwVelUnits,
	                     glm::vec3 (0.0f, 0.0f, 0.0f));
	G->vr_wpn_dropped = Ent (thrown);
	if (thrown != G->world.ofs ())
	{
		if ((float)((int)E (ent)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			// (taken back: a regrip, not a pickup: wpnthrow_handtouch_impl)
			Ent (thrown).set (&qfields::vr_wpn_from, ent);
		}
		if (sawRuns != 0.0f)
		{
			qc::VR_Saw_PropRuns (Ent (thrown));
		}
		Ent (thrown).set (&qfields::throwdmgspeed, qc::VR_Throw_DmgSpeed ());
		float gravityScale = qc::VR_Throw_GravityScale ();
		if (gravityScale != 0.0f)
		{
			Ent (thrown).set (&qfields::gravity, gravityScale);
		}
		if ((throwHands == 2.0f) && (xVelScale == 1.0f))
		{
			// (its hits hurt vr_throw_2h_damage times more: VR_Thrown_Damage)
			Ent (thrown).set (&qfields::vr_throw_2h, 1.0f);
			// (neither hand strikes in its follow-through)
			qc::VR_Throw_TwoHanded (ent, Ent (thrown));
		}
		Ent (thrown).set (&qfields::vr_rigid, 1.0f);
		glm::vec3 v30 = qc::VR_Throw_Spin (qc::VRThrowSpinCapped ((self->handavel * float (xHand != qk::cVR_OffHand)) +
		                                                          (self->offhandavel * float (xHand == qk::cVR_OffHand))),
		                                   throwMass,
		                                   throwHands) *
		                xVelScale;
		Ent (thrown).set (&qfields::vr_spin, v30);
		bi::dprint (bi::sprintf (qstr::thrown_velocity_v_gravity_2f_spin,
		                         E (thrown)->velocity,
		                         E (thrown)->gravity,
		                         E (thrown)->vr_spin,
		                         age,
		                         (self->handthrowage * (xHand != qk::cVR_OffHand)) +
		                             (self->offhandthrowage * (xHand == qk::cVR_OffHand)),
		                         xVelScale,
		                         asThrown));
		bi::makevectors (
		    (self->handrot * float (xHand != qk::cVR_OffHand)) + (self->offhandrot * float (xHand == qk::cVR_OffHand)));
		float spinRate = qbi::vlen (E (thrown)->vr_spin);
		float spinCos = spinRate > 0.00999999978f
		                    ? qbi::max_ (-1.0f,
		                                 qbi::min_ (1.0f,
		                                            qdot (qbi::normalize (E (thrown)->vr_spin),
		                                                  glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right)))
		                    : 1.0f;
		float spinOff = bi::atan2 (qbi::sqrt (1.0f - (spinCos * spinCos)), spinCos) * 57.2957802f;
		bi::dprint (bi::sprintf (qstr::thrown_spin_2f_rad_s_1f,
		                         spinRate,
		                         spinOff,
		                         (self->handrot * float (xHand != qk::cVR_OffHand)) +
		                             (self->offhandrot * float (xHand == qk::cVR_OffHand)),
		                         E (thrown)->angles));
	}
	qc::VR_SoundVaried (ent,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::knight_sword2_wav,
	                    0.699999988f,
	                    qk::ATTN_NORM);
	qc::VRSetHandEmpty (ent, xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
}

// vr_wpnholster.qc:1200
void DropWeaponInHand (Ent self, Ent ent, float xHand, float xWeapon, float xWeaponFlags)
{
	const FnFrame frame (fnum::DropWeaponInHand);
	qc::DropWeaponInHandScaled (self, ent, xHand, xWeapon, xWeaponFlags, 1.0f);
}

// vr_wpnholster.qc:1207
void VRPutWeaponInHolster (Ent self, Ent entPlayer, float xHand, float xHotspot, float xWeapon, float xWeaponFlags, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRPutWeaponInHolster);
	qc::VR_SoundVaried (entPlayer,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::weapons_holster1_wav,
	                    1.0f,
	                    qk::ATTN_NORM);
	// a hand's state, not the weapon's
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
	// a chainsaw's engine stops
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_SAW_STATE);
	qc::setHolsterWeapon (self, xHotspot, xWeapon);
	// (AD support: an upgraded one's own)
	qc::setHolsterWeaponModel (self, xHotspot, Str (QI (qc::AD_WeaponModel (xWeapon, xWeaponFlags, xInst).bits ())));
	qc::setHolsterWeaponFlags (self, xHotspot, xWeaponFlags);
	qc::VRSetEntHolsterWeaponInst (self, xHotspot, xInst);
}

// vr_wpnholster.qc:1221
void VRReloadWeapon (Ent entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRReloadWeapon);
	float ternary;
	float clip = qc::VRGetEntWeaponClip (entPlayer, xHand);
	qc::VRGunHaptic (game::self (), xHand, 0.25f, 70.0f, 1.0f);
	qc::VR_SoundVaried (entPlayer,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::reload1_wav,
	                    1.0f,
	                    qk::ATTN_NORM);
	float ammoId = qc::WeaponIdToAmmoId (xWeapon, xWeaponFlags);
	float missingAmmo = qc::VR_ClipSizeIn (entPlayer, xHand) - clip;
	float remainingAmmo = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (entPlayer, ammoId);
	float clampedMissingAmmo = qc::clamp (missingAmmo, 0.0f, remainingAmmo);
	qc::delAmmoAndUpdateCounter (game::self (), xHand, ammoId, clampedMissingAmmo);
	qc::VRSetEntWeaponClip (entPlayer, xHand, clip + clampedMissingAmmo);
	// if(xWeapon == WID_SUPER_SHOTGUN && missingAmmo > 0 && !AD_WidowmakerIn(entPlayer, xHand) && // (the Widowmaker's go as it fires)
	float t4 = missingAmmo > 0.0f;
	if ((xWeapon == 5.0f) && t4 && !qc::AD_WidowmakerIn (game::self (), entPlayer, xHand) &&
	    !qc::VR_FlatReload_SsgBreaks (game::self (), entPlayer, xHand))
	{
		const SelfScope selfScope (entPlayer);
		// ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, clamp(missingAmmo, 1, 2), 0,
		// VR_HandGrabUtil_IsHandReloadFlicking(entPlayer, xHand) ? QVR_EJECT_FLICK : 0);
		float t3 = qc::clamp (missingAmmo, 1.0f, 2.0f);
		if ((((!(!(float)((int)E (entPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_RELOADFLICKING))) *
		      (xHand != qk::cVR_OffHand)) +
		     ((!(!(float)((int)E (entPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_RELOADFLICKING))) *
		      (xHand == qk::cVR_OffHand))) != 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		bi::ejectcasings (xHand, 0.0f, t3, 0.0f, ternary);
	}
}

// vr_wpnholster.qc:1249
void VRUnloadWeapon (Ent self, Ent entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRUnloadWeapon);
	float clip = qc::VRGetEntWeaponClip (entPlayer, xHand);
	qc::VRGunHaptic (self, xHand, 0.25f, 70.0f, 1.0f);
	qc::VR_SoundVaried (entPlayer,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::reload1_wav,
	                    1.0f,
	                    qk::ATTN_NORM);
	float ammoId = qc::WeaponIdToAmmoId (xWeapon, xWeaponFlags);
	qc::addAmmoAndUpdateCounter (self, xHand, ammoId, clip);
	qc::VRSetEntWeaponClip (entPlayer, xHand, 0.0f);
}

// vr_wpnholster.qc:1268
void VRTryReloadWeapon (Ent entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRTryReloadWeapon);
	if (qc::VR_FlatPlay (entPlayer) && (!G->vr_flatreload_go))
	{
		return;
	}
	float t0 = qc::VRIsWeaponReloadingEnabledFor (game::self (), entPlayer, xHand);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VR_FlatPlay (entPlayer);
		bool t2 = t1 != 0.0f;
		if (!t2)
		{
			int t90 = qc::VRGetEntWeaponInst (entPlayer, xHand).ofs ();
			t2 = !qc::VR_Reload_ManualForInst (game::self (), xWeapon, Ent (t90));
		}
		t1 = t1 || t2;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VRGetEntWeaponClip (entPlayer, xHand);
		t1 = t1 < qc::VR_ClipSizeIn (entPlayer, xHand);
	}
	if (t0 && t1 && qc::PlayerHasAmmoForWeapon (entPlayer, xWeapon, xWeaponFlags))
	{
		qc::VRReloadWeapon (entPlayer, xHand, xWeapon, xWeaponFlags);
	}
}

// vr_wpnholster.qc:1284
void VRTryUnloadWeapon (Ent self, Ent entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	const FnFrame frame (fnum::VRTryUnloadWeapon);
	if (qc::VRIsWeaponReloadingEnabledFor (self, entPlayer, xHand) && (qc::VRGetEntWeaponClip (entPlayer, xHand) > 0.0f))
	{
		qc::VRUnloadWeapon (self, entPlayer, xHand, xWeapon, xWeaponFlags);
	}
}

// vr_wpnholster.qc:1293
float VRWeaponLoadProtected (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLoadProtected);
	int restored = xHand == qk::VR_HAND_FIELD ? E (ent)->vr_weapon_load_main.ofs () : E (ent)->vr_weapon_load_off.ofs ();
	bool t1 = restored != G->world.ofs ();
	return (G->time < E (ent)->vr_weapon_load_until) && t1 && (restored == qc::VRGetEntWeaponInst (ent, xHand).ofs ());
}

// vr_wpnholster.qc:1302
float VRWeaponGivenHeld (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponGivenHeld);
	int ternary;
	if (xHand == qk::VR_HAND_FIELD)
	{
		ternary = E (ent)->vr_weapon_given_main.ofs ();
	}
	else
	{
		ternary = E (ent)->vr_weapon_given_off.ofs ();
	}
	int given = ternary;
	if (given == G->world.ofs ())
	{
		return 0.0f;
	}
	if (given != qc::VRGetEntWeaponInst (ent, xHand).ofs () ||
	    ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	        ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand)))
	{
		if (xHand == qk::cVR_MainHand)
		{
			ent.set (&qfields::vr_weapon_given_main, G->world);
			return 0.0f;
		}
		ent.set (&qfields::vr_weapon_given_off, G->world);
		return 0.0f;
	}
	return (bi::clientpref (ent, G->cvarh_vr_weapon_grip_mode) != 1.0f) && (!G->vr_grip_sticky_test);
}

// vr_wpnholster.qc:1326
void VR_Scene_HoldGiven (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_HoldGiven);
	if (xHand == qk::cVR_MainHand)
	{
		p.set (&qfields::vr_weapon_given_main, qc::VRGetEntWeaponInst (p, qk::cVR_MainHand));
		return;
	}
	p.set (&qfields::vr_weapon_given_off, qc::VRGetEntWeaponInst (p, qk::cVR_OffHand));
}

// vr_wpnholster.qc:1341
float VRWeaponLetGo (Ent ent, float xHand, float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLetGo);
	float t0 = qc::VRWeaponLoadProtected (ent, xHand);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VRWeaponGivenHeld (ent, xHand);
	}
	if (t0 || F (OFS_RETURN))
	{
		return 0.0f;
	}
	float grabbing = ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) *
	                  (xHand != qk::cVR_OffHand)) +
	                 ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) *
	                  (xHand == qk::cVR_OffHand));
	if (bi::clientpref (ent, G->cvarh_vr_weapon_grip_mode) != 1.0f)
	{
		return !grabbing;
	}
	float bit = 1.0f;
	float lastWeapon = E (ent)->stickyweaponoff;
	if (xHand == qk::cVR_MainHand)
	{
		bit = 2.0f;
		lastWeapon = E (ent)->stickyweaponmain;
		ent.set (&qfields::stickyweaponmain, xWeapon);
	}
	else
	{
		ent.set (&qfields::stickyweaponoff, xWeapon);
	}
	if ((((E (ent)->weapon * (xHand != qk::cVR_OffHand)) + (E (ent)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f) ||
	    (xWeapon != lastWeapon))
	{
		ent.set (&qfields::stickyarmed, (float)((int)E (ent)->stickyarmed & (int)(-1.0f - bit)));
		ent.set (&qfields::stickypending, (float)((int)E (ent)->stickypending & (int)(-1.0f - bit)));
	}
	if (grabbing != 0.0f)
	{
		QSETF (ent, fld::stickypending, 208320, (float)((int)E (ent)->stickypending & (int)(-1.0f - bit)));
	}
	else
	{
		float t17 = ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_PREVGRABBING))) *
		             (xHand != qk::cVR_OffHand)) +
		            ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING))) *
		             (xHand == qk::cVR_OffHand));
		float t4 = t17 != 0.0f;
		if (QI (t4))
		{
			t4 = (float)((int)E (ent)->stickyarmed & (int)bit);
		}
		if (t17 && t4)
		{
			ent.set (&qfields::stickypending, (float)((int)E (ent)->stickypending | (int)bit));
		}
		QSETF (ent, fld::stickyarmed, 208348, (float)((int)E (ent)->stickyarmed | (int)bit));
	}
	return !grabbing && (float)((int)E (ent)->stickypending & (int)bit);
}

// vr_wpnholster.qc:1393
float VRLetGoDropsAt (float xHotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRLetGoDropsAt);
	return (xHotspot == qk::QVR_HS_NONE) || (xHotspot == qk::QVR_HS_OFFHAND_2H_GRAB) ||
	       (xHotspot == qk::QVR_HS_MAINHAND_2H_GRAB) || (xHotspot == qk::QVR_HS_CARRIED_GRIP) ||
	       (xHotspot == qk::QVR_HS_GRENADE_POUCH) || (xHotspot == qk::QVR_HS_AMMO_POUCH);
}

// vr_wpnholster.qc:1406
float VRWeaponLeavingHand (Ent self, Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLeavingHand);
	float t13 = F (77521); // (read before written on a path: the VM's slot)
	float t18 = F (81645); // (read before written on a path: the VM's slot)
	float t4;
	float t7 = ((E (ent)->weapon * (xHand != qk::cVR_OffHand)) + (E (ent)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f;
	if (!(t7 != 0.0f))
	{
		t13 = (float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING);
		t18 = ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
		      ((!(!t13)) * (xHand == qk::cVR_OffHand));
	}
	if ((t7 || t18) || qc::VRWeaponLoadProtected (ent, xHand) || qc::VRWeaponGivenHeld (ent, xHand))
	{
		return 0.0f;
	}
	if (bi::clientpref (ent, G->cvarh_vr_weapon_grip_mode) == 1.0f)
	{
		float bit = xHand == qk::cVR_MainHand ? 2.0f : 1.0f;
		float lastWeapon = xHand == qk::VR_HAND_FIELD ? E (ent)->stickyweaponmain : E (ent)->stickyweaponoff;
		float t10 = (!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_PREVGRABBING))) *
		            (xHand != qk::cVR_OffHand);
		t13 = !(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING);
		float t17 = t10 + ((!t13) * (xHand == qk::cVR_OffHand));
		t4 = t17 != 0.0f;
		if (QI (t4))
		{
			t4 = (float)((int)E (ent)->stickyarmed & (int)bit);
		}
		float armedNow = t17 && t4 &&
		                 (((E (ent)->weapon * (xHand != qk::cVR_OffHand)) +
		                   (E (ent)->weapon2 * (xHand == qk::cVR_OffHand))) == lastWeapon);
		if ((!(float)((int)E (ent)->stickypending & (int)bit)) && (!armedNow))
		{
			return 0.0f;
		}
	}
	float hotspot = xHand == qk::VR_HAND_FIELD ? E (ent)->mainhand_hotspot : E (ent)->offhand_hotspot;
	t4 = qc::VRLetGoDropsAt (hotspot);
	if (!(t4 != 0.0f))
	{
		// (isHolsterHotspot(hotspot) &&
		float t14 = ((hotspot >= qk::QVR_HS_LEFT_SHOULDER_HOLSTER) * (hotspot <= qk::QVR_HS_RIGHT_UPPER_HOLSTER)) *
		            (hotspot != 7.0f);
		t13 = (t14 != 0.0f) && (qc::getHolsterWeapon (self, hotspot) == WID_FIST);
	}
	return t4 || t13;
}

// vr_wpnholster.qc:1434
void VRHandStopFiring (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHandStopFiring);
	const SelfScope selfScope (ent);
	qc::player_run (game::self (), xHand);
}

// vr_wpnholster.qc:1453
void VRHandOffWeapon (Ent self, Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHandOffWeapon);
	float other = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	float wflags = (E (ent)->weaponflags * (xHand != qk::cVR_OffHand)) +
	               (E (ent)->weaponflags2 * (xHand == qk::cVR_OffHand));
	qc::VRPassEntWeapon (ent,
	                     other,
	                     (E (ent)->weapon * (xHand != qk::cVR_OffHand)) + (E (ent)->weapon2 * (xHand == qk::cVR_OffHand)));
	qc::VRSetEntWeaponFlags (ent,
	                         other,
	                         (float)((int)(wflags - (float)((int)wflags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED)) |
	                                 (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::VRMoveEntWeaponInst (ent, xHand, other);
	qc::VRSetHandEmpty (ent, xHand);
	qc::W_SetCurrentAmmo (self);
	qc::VR_SoundVaried (ent,
	                    (qk::CHAN_HAND * (other != 0.0f)) + (qk::CHAN_HAND2 * (other == 0.0f)),
	                    qstr::weapons_holster0_wav,
	                    0.5f,
	                    qk::ATTN_NORM);
	qc::VRGunHaptic (self, other, 0.0799999982f, 75.0f, 0.600000024f);
}

// vr_wpnholster.qc:1467
float VRTryHandOff (Ent ent, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRTryHandOff);
	int ternary, ternary_77506;
	float other = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	float anywhere = bi::weaponanygrip (ent, other) == 2.0f;
	// !VR_Hand_Free(ent, other, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED)) // (on this gun's fore-end: yes; the flashlight's: no)
	if (!bi::clientpref (ent, G->cvarh_vr_2h_handoff) ||
	    ((float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED) && (!anywhere)) ||
	    !((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) ||
	       ((G->time - E (ent)->last_2h_time) < 0.100000001f)) ||
	      anywhere) ||
	    !(((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (other != 0.0f)) +
	      ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (other == 0.0f))) ||
	    !qc::VR_Hand_Free (ent, other, 12.0f))
	{
		return 0.0f;
	}
	if (other == qk::cVR_MainHand)
	{
		ternary = qstr::main.id ();
	}
	else
	{
		ternary = qstr::off.id ();
	}
	if (anywhere != 0.0f)
	{
		ternary_77506 = qstr::held_anywhere.id ();
	}
	else
	{
		ternary_77506 = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::weapon_g_handed_off_to_the, xWeapon, ternary, ternary_77506));
	qc::VRHandOffWeapon (game::self (), ent, xHand);
	return 1.0f;
}

// vr_wpnholster.qc:1488
void VRTakeCarriedWeapon (Ent self, Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRTakeCarriedWeapon);
	float other = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	float flags = (E (ent)->weaponflags * (other != 0.0f)) + (E (ent)->weaponflags2 * (other == 0.0f));
	flags = qc::VR_RevGrip_TakeCarried (ent, xHand, flags - (float)((int)flags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::VRPassEntWeapon (ent, xHand, (E (ent)->weapon * (other != 0.0f)) + (E (ent)->weapon2 * (other == 0.0f)));
	qc::VRSetEntWeaponFlags (ent, xHand, flags);
	// (its magazine, its id)
	qc::VRMoveEntWeaponInst (ent, other, xHand);
	qc::VRSetHandEmpty (ent, other);
	qc::W_SetCurrentAmmo (self);
	qc::VR_SoundVaried (ent,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::weapons_holster0_wav,
	                    0.5f,
	                    qk::ATTN_NORM);
	qc::VRGunHaptic (self, xHand, 0.0799999982f, 75.0f, 0.600000024f);
}

// vr_wpnholster.qc:1509
void VRWeightWrenchFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeightWrenchFrame);
	const Ent self = game::self ();
	float bit = xHand == qk::cVR_MainHand ? qk::VR_HANDDROP_MAIN : qk::VR_HANDDROP_OFF;
	if ((!(float)((int)self->handdrop & (int)bit) || (self->health <= 0.0f)) ||
	    ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		return;
	}
	float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float flags = (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand));
	if (!QI (qc::VRTryHandOff (G->self, xHand, wid, flags)))
	{
		qc::DropWeaponInHandScaled (self,
		                            G->self,
		                            xHand,
		                            wid,
		                            flags,
		                            qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_weight_drop_velocity)));
	}
	qc::VRHandStopFiring (G->self, xHand);
	qc::VRGunHaptic (self, xHand, 0.150000006f, 60.0f, 1.0f);
	qc::sprint (G->self, qstr::too_heavy_for_that_it_is);
	bi::dprint (bi::sprintf (qstr::weight_drop_weapon_g_wrenched_out, wid, xHand));
}

// vr_wpnholster.qc:1533
void VRHolsterRefused (Ent ent, float xHand, float xHotspot, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterRefused);
	G->vr_holster_refused = G->vr_holster_refused + 1.0f;
	I (OFS_RETURN) = qc::WeaponNameOf (xWeapon, xWeaponFlags).id ();
	bi::sprintf (qstr::the_s_is_too_big_for, F (OFS_RETURN));
	qc::sprint (ent, Str (QI (F (OFS_RETURN))));
	qc::VRHolsterHapticBuzz (game::self (), ent, xHand, xHotspot);
	bi::dprint (bi::sprintf (qstr::holster_weapon_g_flags_g_refused, xWeapon, xWeaponFlags, xHotspot));
}

// vr_wpnholster.qc:1543
void VRHolsterHandWeapon (Ent self, Ent ent, float xHand, float xHotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterHandWeapon);
	float t6 = (E (ent)->weapon * (xHand != qk::cVR_OffHand)) + (E (ent)->weapon2 * (xHand == qk::cVR_OffHand));
	float t9 = (E (ent)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (ent)->weaponflags2 * (xHand == qk::cVR_OffHand));
	qc::VRPutWeaponInHolster (self, ent, xHand, xHotspot, t6, t9, Ent (QI (qc::VRGetEntWeaponInst (ent, xHand).bits ())));
	qc::VRSetHandEmpty (ent, xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
}

// vr_wpnholster.qc:1552
void VRSwitchWeaponHands (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSwitchWeaponHands);
	float other = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	float wflags = (E (ent)->weaponflags * (xHand != qk::cVR_OffHand)) +
	               (E (ent)->weaponflags2 * (xHand == qk::cVR_OffHand));
	qc::VR_SoundVaried (ent,
	                    (qk::CHAN_HAND * (other != 0.0f)) + (qk::CHAN_HAND2 * (other == 0.0f)),
	                    qstr::knight_sword2_wav,
	                    0.699999988f,
	                    qk::ATTN_NORM);
	qc::VRPassEntWeapon (ent,
	                     other,
	                     (E (ent)->weapon * (xHand != qk::cVR_OffHand)) + (E (ent)->weapon2 * (xHand == qk::cVR_OffHand)));
	qc::VRSetEntWeaponFlags (ent, other, wflags - (float)((int)wflags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED));
	// (its magazine, its id)
	qc::VRMoveEntWeaponInst (ent, xHand, other);
	qc::VRSetHandEmpty (ent, xHand);
	qc::W_SetCurrentAmmo (game::self ());
}

// vr_wpnholster.qc:1575
float VR_FlatSwap_Passable (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatSwap_Passable);
	float k = xHand == qk::cVR_OffHand ? E (ent)->vr_hold_kind_off : E (ent)->vr_hold_kind_main;
	// VR_HOLD_FLASHLIGHT is also used for the lighter, which the flat client
	// transfers at contact. Other busy equipment stays non-passable.
	if (k == qk::VR_HOLD_FLASHLIGHT && qc::flatLighterIn (ent, xHand))
		return 1.0f;
	float t0 = (k == qk::VR_HOLD_NONE) || (k == qk::VR_HOLD_PROP) || (k == qk::VR_HOLD_TORCH) || (k == qk::VR_HOLD_GRENADE);
	bool t1 = k == qk::VR_HOLD_RAGDOLL;
	return t0 || t1 || (k == qk::VR_HOLD_ROUND && E (qc::VR_Carry_Held (ent, xHand))->vr_hgren);
}

// vr_wpnholster.qc:1586
float VR_FlatSwap_Give (Ent ent, float xHand, float xFrom, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatSwap_Give);
	if (E (xBox)->carry_player == ent)
	{
		qc::VR_Hand_Take (ent, xHand, xBox);
		bi::portal_carry (xBox, ent, xHand, 0.0f);
		qc::VR_Carry_FitToHand (ent, xHand, xBox);
		return 1.0f;
	}
	if (bi::isragdoll (xBox) != 0.0f)
	{
		if (bi::ragdollgrab (xBox, ent, xHand) == 1.0f)
		{
			qc::VR_Hand_Take (ent, xHand, xBox);
			return 1.0f;
		}
		if (bi::ragdollgrab (xBox, ent, xFrom) == 1.0f)
		{
			qc::VR_Hand_Take (ent, xFrom, xBox);
			bi::dprint (qstr::flat_swap_the_limb_out_of);
			return 1.0f;
		}
	}
	bi::dprint (bi::sprintf (qstr::flat_swap_s_lost_on_the, E (xBox)->classname.bits ()));
	return 0.0f;
}

// vr_wpnholster.qc:1616
void VR_FlatSwapHands (Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatSwapHands);
	int t5;
	if (qc::VR_FlatGrenade_SwapBusy (ent) != 0.0f)
	{
		bi::dprint (qstr::flat_swap_a_quick_grenade_on);
		return;
	}
	int tm = qc::VR_Carry_Held (ent, qk::cVR_MainHand).ofs ();
	int to = qc::VR_Carry_Held (ent, qk::cVR_OffHand).ofs ();
	if ((tm != G->world.ofs ()) && (tm == to))
	{
		bi::dprint (qstr::flat_swap_one_thing_in_both);
		return;
	}
	if (!qc::VR_FlatSwap_Passable (ent, qk::cVR_MainHand) || !qc::VR_FlatSwap_Passable (ent, qk::cVR_OffHand))
	{
		// dprint(sprintf("flat swap: a hand is busy (main %g, off %g): nothing swapped\n", VR_Hand_Kind(ent, cVR_MainHand),
		// VR_Hand_Kind(ent, cVR_OffHand)));
		bi::dprint (bi::sprintf (qstr::flat_swap_a_hand_is_busy,
		                         I (616) ? E (ent)->vr_hold_kind_off : E (ent)->vr_hold_kind_main,
		                         I (617) ? E (ent)->vr_hold_kind_off : E (ent)->vr_hold_kind_main));
		return;
	}
	// float wm = VRGetEntWeapon(ent, cVR_MainHand);
	float wm = E (ent)->weapon + (E (ent)->weapon2 * 0.0f);
	// float wo = VRGetEntWeapon(ent, cVR_OffHand);
	float wo = (E (ent)->weapon * 0.0f) + E (ent)->weapon2;
	if ((wm == WID_FIST) && (wo == WID_FIST) && (tm == G->world.ofs ()) && (to == G->world.ofs ()))
	{
		bi::dprint (qstr::flat_swap_both_hands_empty_nl);
		return;
	}
	// (flatgrab: what H took is still H's to let go of, in the other hand)
	{
		const int bits = (int)E (ent)->vr_flatgrab_hands & 3;
		ent.set (&qfields::vr_flatgrab_hands, (float)(((bits & 1) << 1) | (bits >> 1)));
	}
	if (tm != G->world.ofs ())
	{
		qc::VR_Hand_Release (ent, qk::cVR_MainHand, qstr::swap);
		t5 = QI (E (tm)->carry_player != ent);
		if (t5)
		{
			bi::isragdoll (Ent (tm));
		}
		if (QF (t5) && F (OFS_RETURN))
		{
			bi::ragdollrelease (ent, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
	}
	if (to != G->world.ofs ())
	{
		qc::VR_Hand_Release (ent, qk::cVR_OffHand, qstr::swap);
		t5 = QI (E (to)->carry_player != ent);
		if (t5)
		{
			bi::isragdoll (Ent (to));
		}
		if (QF (t5) && F (OFS_RETURN))
		{
			// ragdollrelease(ent, cVR_OffHand, '0 0 0');
			bi::ragdollrelease (ent, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
	}
	if (tm != G->world.ofs ())
	{
		qc::VR_FlatSwap_Give (ent, qk::cVR_OffHand, qk::cVR_MainHand, Ent (tm));
	}
	if (to != G->world.ofs ())
	{
		qc::VR_FlatSwap_Give (ent, qk::cVR_MainHand, qk::cVR_OffHand, Ent (to));
	}
	if ((tm != G->world.ofs ()) || (to != G->world.ofs ()))
	{
		// Reserve the hand just vacated by a carried item (VR_Hand_DeriveHand).
		if (tm != G->world.ofs () && qc::flatLighterIn (ent, 1.0f))
			qc::VR_Hand_DeriveHand (ent, 1.0f);
		if (to != G->world.ofs () && qc::flatLighterIn (ent, 0.0f))
			qc::VR_Hand_DeriveHand (ent, 0.0f);
		// (a held quick grenade's state goes with it: flatmenu4)
		qc::VR_FlatGrenade_HandsSwapped (ent);
		t5 = QI (qc::VR_Carry_Held (ent, qk::cVR_MainHand).bits ());
		int t90 = qc::VR_Carry_Held (ent, qk::cVR_OffHand).ofs ();
		bi::dprint (bi::sprintf (qstr::flat_swap_carried_main_s_s,
		                         E (tm)->classname.bits (),
		                         E (t5)->classname.bits (),
		                         E (to)->classname.bits (),
		                         E (t90)->classname.bits ()));
	}
	if ((wm == WID_FIST) && (wo == WID_FIST))
	{
		// VR_SoundVaried(ent, VRGetHandChannel(cVR_OffHand), "knight/sword2.wav", 0.4, ATTN_NORM);
		qc::VR_SoundVaried (ent, 9.0f, qstr::knight_sword2_wav, 0.400000006f, qk::ATTN_NORM);
		return;
	}
	// float fm = VRGetEntWeaponFlags(ent, cVR_MainHand);
	float fm = E (ent)->weaponflags + (E (ent)->weaponflags2 * 0.0f);
	// float fo = VRGetEntWeaponFlags(ent, cVR_OffHand);
	float fo = (E (ent)->weaponflags * 0.0f) + E (ent)->weaponflags2;
	int im = qc::VRGetEntWeaponInst (ent, qk::cVR_MainHand).ofs ();
	int io = qc::VRGetEntWeaponInst (ent, qk::cVR_OffHand).ofs ();
	float am = E (ent)->attack_finished;
	qc::VRHandStopFiring (ent, qk::cVR_MainHand);
	qc::VRHandStopFiring (ent, qk::cVR_OffHand);
	qc::VRPassEntWeapon (ent, qk::cVR_MainHand, wo);
	qc::VRSetEntWeaponFlags (ent, qk::cVR_MainHand, fo - (float)((int)fo & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::VRSetEntWeaponInst (ent, qk::cVR_MainHand, Ent (io));
	qc::VRPassEntWeapon (ent, qk::cVR_OffHand, wm);
	qc::VRSetEntWeaponFlags (ent, qk::cVR_OffHand, fm - (float)((int)fm & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::VRSetEntWeaponInst (ent, qk::cVR_OffHand, Ent (im));
	ent.set (&qfields::attack_finished, E (ent)->offhand_attack_finished);
	ent.set (&qfields::offhand_attack_finished, am);
	// VR_SoundVaried(ent, VRGetHandChannel(cVR_OffHand), "knight/sword2.wav", 0.7, ATTN_NORM);
	qc::VR_SoundVaried (ent, 9.0f, qstr::knight_sword2_wav, 0.699999988f, qk::ATTN_NORM);
	{
		const SelfScope selfScope (ent);
		qc::W_SetCurrentAmmo (game::self ());
	}
	bi::dprint (bi::sprintf (qstr::flat_swap_main_hand_g_g, wm, wo, wo, wm));
}

// vr_wpnholster.qc:1712
void VRDrawHolsterWeapon (Ent self, Ent ent, float xHand, float xHotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRDrawHolsterWeapon);
	float wid = qc::getHolsterWeapon (ent, xHotspot);
	int holstered = qc::VRGetEntHolsterWeaponInst (ent, xHotspot).ofs ();
	qc::VR_SoundVaried (ent,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::weapons_holster0_wav,
	                    1.0f,
	                    qk::ATTN_NORM);
	// (bound: the chain heard too)
	qc::VR_MagHolster_DrawSound (ent, xHand, xHotspot, Ent (holstered));
	qc::VRPassEntWeapon (ent, xHand, wid);
	qc::VRSetEntWeaponFlags (ent, xHand, qc::getHolsterWeaponFlags (ent, xHotspot));
	qc::VRSetEntWeaponInst (ent, xHand, Ent (QI (qc::WeaponInst_Ensure (ent, Ent (holstered), wid, 0.0f).bits ())));
	qc::setHolsterWeapon (ent, xHotspot, WID_FIST);
	// setHolsterWeaponModel(xHotspot, WeaponIdToModel(WID_FIST, 0 /* weaponflags ./));
	qc::setHolsterWeaponModel (ent, xHotspot, Str (QI (qc::WeaponIdToModel (0.0f, 0.0f).bits ())));
	qc::setHolsterWeaponFlags (ent, xHotspot, 0.0f);
	qc::VRSetEntHolsterWeaponInst (ent, xHotspot, G->world);
	qc::W_SetCurrentAmmoFor (ent, xHand);
}

// vr_wpnholster.qc:1738
void VRLetGoAtHolster (Ent self, Ent ent, float xHand, float xHotspot, float xWeapon, float xWeaponFlags, float xPrevGrabbing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRLetGoAtHolster);
	if (!QI (qc::WeaponIdToHolsterable (xWeapon, xWeaponFlags)))
	{
		qc::VRHolsterRefused (ent, xHand, xHotspot, xWeapon, xWeaponFlags);
		qc::DropWeaponInHand (self, ent, xHand, xWeapon, xWeaponFlags);
		return;
	}
	if (qc::getHolsterWeapon (ent, xHotspot) == WID_FIST)
	{
		qc::VRHolsterHandWeapon (self, ent, xHand, xHotspot);
		return;
	}
	if (!(xPrevGrabbing != 0.0f))
	{
		return;
	}
	qc::sprint (ent, Str (QI (qc::VRGetHolsterName (xHotspot).bits ())));
	qc::sprint (ent, qstr::holster_is_not_empty_nl);
	qc::VRHolsterHapticBuzz (self, ent, xHand, xHotspot);
}

// vr_wpnholster.qc:1780
void VRWeaponLetGoDone (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLetGoDone);
	if (xHand == qk::cVR_MainHand)
	{
		ent.set (&qfields::stickypending, (float)((int)E (ent)->stickypending & (int)-3.0f));
		return;
	}
	ent.set (&qfields::stickypending, (float)((int)E (ent)->stickypending & (int)-2.0f));
}

// vr_wpnholster.qc:1791
void DoHandImpl (Ent ent, float xHand, float xWeapon, float xWeaponFlags, float xAttackFinished, float xHotspot, float xOtherAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoHandImpl);
	float t58 = F (77575); // (read before written on a path: the VM's slot)
	float t36;
	float letGo = qc::VRWeaponLetGo (ent, xHand, xWeapon);
	float handGrabbing = ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) *
	                      (xHand != qk::cVR_OffHand)) +
	                     ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) *
	                      (xHand == qk::cVR_OffHand));
	float handPrevGrabbing = ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_PREVGRABBING))) *
	                          (xHand != qk::cVR_OffHand)) +
	                         ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING))) *
	                          (xHand == qk::cVR_OffHand));
	float t3 = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	float otherHandGrabbing = ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (t3 != 0.0f)) +
	                          ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (t3 == 0.0f));
	float handWeaponless = ((E (ent)->weapon * (xHand != qk::cVR_OffHand)) +
	                        (E (ent)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f;
	float handEmpty = qc::VR_Hand_Free (ent, xHand, qk::VR_HANDFREE_LOCKED);
	float otherHandEmpty = qc::VRIsHandEmpty (ent, (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand));
	float triggerPressed = (E (ent)->button0 * (xHand != qk::cVR_OffHand)) + (E (ent)->button3 * (xHand == qk::cVR_OffHand));
	float startedHandGrabbing = qc::VR_HandGrabUtil_StartedHandGrabbing (ent, xHand);
	float handReloadFlicking = ((!(!((float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_RELOADFLICKING)))) *
	                            (xHand != qk::cVR_OffHand)) +
	                           ((!(!(float)((int)E (ent)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_RELOADFLICKING))) *
	                            (xHand == qk::cVR_OffHand));
	if (!G->deathmatch && (G->time < E (ent)->vr_readytime))
	{
		return;
	}
	float carried = (!handWeaponless) && (float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
	// (noreloadbtn, his words 2026-12-03: "remove the reload buttons completely from VR": no reload by a held button here;
	// Simple reloads at a hip holster, All Holsters at any, Immersive by hand, below; flat play's key: vr_flatreload.)
	if ((((xHotspot >= 3.0f) * (xHotspot <= qk::QVR_HS_RIGHT_UPPER_HOLSTER)) * (xHotspot != 7.0f)) != 0.0f)
	{
		qc::VRSetHolsterHovered (ent, xHotspot, 1.0f);
	}
	if ((!handWeaponless) && letGo)
	{
		qc::VRWeaponLetGoDone (ent, xHand);
		if (qc::VRTryHandOff (ent, xHand, xWeapon, xWeaponFlags) != 0.0f)
		{
		}
		else
		{
			if (qc::VRLetGoDropsAt (xHotspot) != 0.0f)
			{
				qc::DropWeaponInHand (game::self (), ent, xHand, xWeapon, xWeaponFlags);
			}
			else if ((((xHotspot >= qk::QVR_HS_LEFT_SHOULDER_HOLSTER) * (xHotspot <= qk::QVR_HS_RIGHT_UPPER_HOLSTER)) *
			          (xHotspot != 7.0f)) != 0.0f)
			{
				qc::VRLetGoAtHolster (game::self (), ent, xHand, xHotspot, xWeapon, xWeaponFlags, handPrevGrabbing);
			}
			else if (xHotspot == qk::QVR_HS_HAND_SWITCH)
			{
				if ((otherHandGrabbing && otherHandEmpty) && (G->time >= xOtherAttackFinished))
				{
					qc::VRSwitchWeaponHands (ent, xHand);
				}
			}
		}
		if (!(((E (ent)->weapon * (xHand != qk::cVR_OffHand)) + (E (ent)->weapon2 * (xHand == qk::cVR_OffHand))) != xWeapon))
		{
			return;
		}
		qc::VRHandStopFiring (ent, xHand);
		return;
	}
	// holding it: gripping, or (vr_weapon_grip_mode 1) not let go of
	if ((!handWeaponless) && (!letGo))
	{
		if ((((xHotspot >= qk::QVR_HS_LEFT_SHOULDER_HOLSTER) * (xHotspot <= qk::QVR_HS_RIGHT_UPPER_HOLSTER)) *
		     (xHotspot != 7.0f)) != 0.0f)
		{
			if ((qc::getHolsterWeapon (game::self (), xHotspot) == WID_FIST) && (G->time >= xAttackFinished))
			{
				qc::VRHolsterHaptic (game::self (), ent, xHand, xHotspot);
			}
			t36 = qc::VRIsWeaponReloadingEnabledFor (game::self (), ent, xHand);
			if (t36 != 0.0f)
			{
				int t90 = qc::VRGetEntWeaponInst (ent, xHand).ofs ();
				F (OFS_RETURN) = qc::isReloadHolsterHotspot (xHotspot, xWeapon, Ent (t90));
			}
			if (!((t36 && F (OFS_RETURN)) && (!carried)))
			{
				return;
			}
			qc::VRTryReloadWeapon (ent, xHand, xWeapon, xWeaponFlags);
			return;
		}
		if (!(handReloadFlicking && (!carried)))
		{
			return;
		}
		t36 = qc::VRIsWeaponReloadingEnabledFor (game::self (), ent, xHand);
		if (t36 != 0.0f)
		{
			F (OFS_RETURN) = qc::VRIsWeaponReloadFlickingEnabledFor (game::self (), ent, xHand);
		}
		if (!(t36 && F (OFS_RETURN)))
		{
			return;
		}
		qc::VRTryReloadWeapon (ent, xHand, xWeapon, xWeaponFlags);
		return;
	}
	t36 = (handEmpty && startedHandGrabbing) && (xHotspot == qk::QVR_HS_CARRIED_GRIP);
	if (QI (t36))
	{
		float t40 = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
		t58 = (((E (ent)->weapon * (t40 != 0.0f)) + (E (ent)->weapon2 * (t40 == 0.0f))) != 0.0f) *
		      (!(!(float)((int)((E (ent)->weaponflags * (t40 != 0.0f)) + (E (ent)->weaponflags2 * (t40 == 0.0f))) & 2)));
	}
	if (t36 && t58)
	{
		qc::VRTakeCarriedWeapon (game::self (), ent, xHand);
		return;
	}
	if (handEmpty && triggerPressed)
	{
		return;
	}
	if (handEmpty && (!handGrabbing))
	{
		if (!((((xHotspot >= qk::QVR_HS_LEFT_SHOULDER_HOLSTER) * (xHotspot <= qk::QVR_HS_RIGHT_UPPER_HOLSTER)) *
		       (xHotspot != 7.0f)) != 0.0f))
		{
			return;
		}
		if (!(qc::getHolsterWeapon (game::self (), xHotspot) != WID_FIST))
		{
			return;
		}
		qc::VRHolsterHaptic (game::self (), ent, xHand, xHotspot);
		return;
	}
	if (handEmpty && startedHandGrabbing)
	{
		// (a grenade from the pouch: VR_HandGrenade_HandFrame)
		// (a round from the ammo pouch: VR_Reload_HandFrame)
		if ((xHotspot == qk::QVR_HS_NONE) || (xHotspot == qk::QVR_HS_CARRIED_GRIP) ||
		    (xHotspot == qk::QVR_HS_OFFHAND_2H_GRAB) || (xHotspot == qk::QVR_HS_MAINHAND_2H_GRAB) ||
		    (xHotspot == qk::QVR_HS_HAND_SWITCH) || (xHotspot == qk::QVR_HS_GRENADE_POUCH) ||
		    (xHotspot == qk::QVR_HS_AMMO_POUCH))
		{
			return;
		}
		if ((((xHotspot >= qk::QVR_HS_LEFT_SHOULDER_HOLSTER) * (xHotspot <= qk::QVR_HS_RIGHT_UPPER_HOLSTER)) *
		     (xHotspot != 7.0f)) != 0.0f)
		{
			if (qc::getHolsterWeapon (game::self (), xHotspot) != WID_FIST)
			{
				qc::VRDrawHolsterWeapon (game::self (), ent, xHand, xHotspot);
			}
		}
	}
}

// mpwpnhands (his words: "the ability for one player to reach onto another player's holster and grab their guns"; a
// host's rule, multiplayer only, vr_mp_holster_steal): `p`'s empty hand closing within mpwpnHolsterReach of another
// player's holster (its place as his client drew it: holsterpos, VR_MagHolster_Home) that has a gun takes it out as
// the owner draws his own (VRDrawHolsterWeapon's steps): the gun, its flags and its record (its state) into `p`'s hand,
// the holster emptied. Holstered guns stay unphysical: nothing else touches them (no hits, no knock-outs).
constexpr float mpwpnHolsterReach = 12.0f; // units from a holster's place (about a holster's own grab zone)

void mpwpnHolsterFrame (Ent p, float xHand)
{
	QCPP_VM ();
	if (!qc::mpwpnHolsterStealOn () || !((int)E (p)->flags & (int)qk::FL_CLIENT) || E (p)->health <= 0.0f ||
	    qc::VR_HandGrabUtil_StartedHandGrabbing (p, xHand) == 0.0f || qc::VRIsHandEmpty (p, xHand) == 0.0f ||
	    qc::VR_Carry_Held (p, xHand) != G->world || qc::VR_Hand_Free (p, xHand, 0.0f) == 0.0f)
		return;
	const glm::vec3 at = xHand != qk::cVR_OffHand ? E (p)->handpos : E (p)->offhandpos;
	Ent bestQ = G->world;
	float bestSlot = -1.0f, bestD = mpwpnHolsterReach;
	for (int i = 1; i <= svs.maxclients; i++)
	{
		const Ent q (EDICT_TO_PROG (EDICT_NUM (i)));
		if (q == p || q.ed ()->free || !((int)E (q)->flags & (int)qk::FL_CLIENT) || E (q)->health <= 0.0f)
			continue;
		for (float s = 0.0f; s < 6.0f; s += 1.0f)
		{
			if (qc::getHolsterWeapon (q, qc::VR_MagHolster_Hotspot (s)) == 0.0f)
				continue;
			const float d = qbi::vlen (qc::VR_MagHolster_Home (q, s) - at);
			if (d <= bestD)
			{
				bestQ = q;
				bestSlot = s;
				bestD = d;
			}
		}
	}
	if (bestQ == G->world)
		return;
	const float hs = qc::VR_MagHolster_Hotspot (bestSlot);
	const float wid = qc::getHolsterWeapon (bestQ, hs);
	const float flags = qc::getHolsterWeaponFlags (bestQ, hs);
	const Ent inst = qc::VRGetEntHolsterWeaponInst (bestQ, hs);
	qc::VR_SoundVaried (p,
	                    xHand != qk::cVR_OffHand ? qk::FL_CLIENT : qk::QVR_HS_RIGHT_UPPER_HOLSTER,
	                    Str::engine ("weapons/holster0.wav"),
	                    1.0f,
	                    1.0f);
	qc::VRPassEntWeapon (p, xHand, wid);
	qc::VRSetEntWeaponFlags (p, xHand, flags);
	qc::VRSetEntWeaponInst (p, xHand, qc::WeaponInst_Ensure (p, inst, wid, 0.0f));
	qc::setHolsterWeapon (bestQ, hs, 0.0f);
	qc::setHolsterWeaponModel (bestQ, hs, qc::WeaponIdToModel (0.0f, 0.0f));
	qc::setHolsterWeaponFlags (bestQ, hs, 0.0f);
	qc::VRSetEntHolsterWeaponInst (bestQ, hs, G->world);
	qc::W_SetCurrentAmmoFor (p, xHand);
	{
		const SelfScope selfScope (bestQ);
		qc::W_SetCurrentAmmo (bestQ);
	}
	Con_DPrintf ("mpwpnhands: player %d took weapon %g from player %d's holster %g (hand %g)\n",
	             NUM_FOR_EDICT (p.ed ()),
	             wid,
	             NUM_FOR_EDICT (bestQ.ed ()),
	             bestSlot,
	             xHand);
}

// vr_wpnholster.qc:1939
void W_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Frame);
	if (E (G->self)->impulse != 0.0f)
	{
		qc::ImpulseCommands ();
	}
	// (the gibs on the hands' blades: vr_skewer.qc)
	qc::VR_Skewer_Frame (game::self ());
	qc::VR_Carry_TwoHandFrame ();
	qc::VR_Carry_HandFrame (qk::cVR_MainHand);
	qc::VR_Carry_HandFrame (qk::cVR_OffHand);
	// (the hands carrying a thing to put away: their zones larger, STAT_QVR_CARRYITEM)
	qc::VR_Carry_ItemsFrame (game::self ());
	// a torch gripped on its wall pulled out (vr_walltorch.qc)
	qc::VR_WallTorch_HandFrame (qk::cVR_MainHand);
	qc::VR_WallTorch_HandFrame (qk::cVR_OffHand);
#ifdef QVR_TESTS
	qc::VR_AI_TestFrame ();
	// vr_test_walltorch_shot: a wall torch shot off its wall (vr_walltorch.qc)
	qc::VR_WallTorch_TestShot ();
#endif
	// a grenade taken from the pouch at the small of the back (vr_grenade.qc)
	qc::VR_HandGrenade_HandFrame (qk::cVR_MainHand);
	qc::VR_HandGrenade_HandFrame (qk::cVR_OffHand);
	// what the ammo pouch gives and shows (vr_reload.qc)
	qc::VR_Reload_PlayerFrame ();
	// a round taken from the ammo pouch on the belt (vr_reload.qc)
	qc::VR_Reload_HandFrame (qk::cVR_MainHand);
	// VR_Reload_HandFrame(cVR_OffHand);
	qc::VR_Reload_HandFrame (0.0f);
	qc::mpwpnHolsterFrame (game::self (), 1.0f); // (mpwpnhands: a gun taken from another player's holster)
	qc::mpwpnHolsterFrame (game::self (), 0.0f);
	// a sword's or dagger's eject button flips its grip, blade down (vr_revgrip.qc)
	qc::VR_RevGrip_HandFrame (game::self (), qk::cVR_MainHand);
	qc::VR_RevGrip_HandFrame (game::self (), qk::cVR_OffHand);
	// flat-screen play's dual reload: one gun holstered while the free hand reloads the other (vr_flatdualreload.qc)
	qc::VR_FlatDual_Frame ();
	// flat-screen play's reload: R, the empty clip, the trip to the hip (vr_flatreload.qc)
	qc::VR_FlatReload_HandFrame (qk::cVR_MainHand);
	qc::VR_FlatReload_HandFrame (qk::cVR_OffHand);
	// flat-screen play's quick grenade: G, the pouch, the arming, the wind-up and the throw (vr_flatgrenade.qc)
	qc::VR_FlatGrenade_Frame ();
	// flat-screen play's throw/drop key: B's tap-drop and wind-up throw (vr_flatgrenade.qc)
	qc::VR_FlatThrow_Frame ();
	// flat-screen play's Grab key: H's carried/ragdoll hold sync (vr_flatgrab.qc)
	qc::VR_FlatGrab_Frame ();
	qc::UpdateHolsterHover (G->self);
	if (!((!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) != 0.0f))
	{
		game::self ().set (&qfields::last_2h_time, G->time);
	}
	qc::VRWeightWrenchFrame (qk::cVR_MainHand);
	qc::VRWeightWrenchFrame (qk::cVR_OffHand);
	qc::DoHandImpl (G->self,
	                0.0f,
	                E (G->self)->weapon2,
	                E (G->self)->weaponflags2,
	                E (G->self)->offhand_attack_finished,
	                E (G->self)->offhand_hotspot,
	                E (G->self)->attack_finished);
	qc::DoHandImpl (G->self,
	                1.0f,
	                E (G->self)->weapon,
	                E (G->self)->weaponflags,
	                E (G->self)->attack_finished,
	                E (G->self)->mainhand_hotspot,
	                E (G->self)->offhand_attack_finished);
	qc::W_Frame_Forcegrab (game::self ());
	// magnetic holsters: binds, and the bound weapons' way home (vr_magholster.qc)
	qc::VR_MagHolster_Frame (game::self ());
}

// vr_wpnholster.qc:2001
void SuperDamageSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SuperDamageSound);
	qc::VR_QuadSound (self, qstr::a_shot);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Throw_WeaponVel ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Throw_WeaponVel (F (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4));
	QSETV (OFS_RETURN, r);
}
} // namespace qct
