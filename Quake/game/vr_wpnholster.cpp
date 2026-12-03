// vr_wpnholster.cpp -- the game code of QuakeC's vr_wpnholster.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
#include "vr_mpwpnhands.h"
#include "console.h"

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
namespace qb
{
} // namespace qb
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
constexpr int getWeaponMode = 3055;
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
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm flat_swap_a_hand_carries_something {57271}; // "flat swap: a hand carries something: nothing swapped\n"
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
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { return self.holsterweapon0; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return self->holsterweapon0;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { return self.holsterweapon1; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return self->holsterweapon1;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { return self.holsterweapon2; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		return self->holsterweapon2;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { return self.holsterweapon3; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return self->holsterweapon3;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { return self.holsterweapon4; }
	if (xHolster == G->FL_CLIENT_)
	{
		return self->holsterweapon4;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { return self.holsterweapon5; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return self->holsterweapon5;
	}
	// bprint("`getHolsterWeapon`: invalid holster ID: ");
	// bprint(ftos(xHolster));
	// bprint("\n");
	game::bprint (qstr::getholsterweapon_invalid_holster_id, xHolster, qstr::nl);
	// return self.holsterweapon0;
	return self->holsterweapon0;
}

// vr_wpnholster.qc:24
void setHolsterWeapon (Ent self, float xHolster, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHolsterWeapon);
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { self.holsterweapon0 = v; return; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweapon0, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { self.holsterweapon1 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweapon1, v);
		return;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { self.holsterweapon2 = v; return; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		self.set (&qfields::holsterweapon2, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { self.holsterweapon3 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		self.set (&qfields::holsterweapon3, v);
		return;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { self.holsterweapon4 = v; return; }
	if (xHolster == G->FL_CLIENT_)
	{
		self.set (&qfields::holsterweapon4, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { self.holsterweapon5 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		self.set (&qfields::holsterweapon5, v);
		return;
	}
	// bprint("`setHolsterWeapon`: invalid holster ID: ");
	// bprint(ftos(xHolster));
	// bprint("\n");
	game::bprint (qstr::setholsterweapon_invalid_holster_id, xHolster, qstr::nl);
	// }
}

// vr_wpnholster.qc:44
void setHolsterWeaponModel (Ent self, float xHolster, Str v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHolsterWeaponModel);
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { self.holsterweaponmodel0 = v; return; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponmodel0, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { self.holsterweaponmodel1 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponmodel1, v);
		return;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { self.holsterweaponmodel2 = v; return; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		self.set (&qfields::holsterweaponmodel2, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { self.holsterweaponmodel3 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		self.set (&qfields::holsterweaponmodel3, v);
		return;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { self.holsterweaponmodel4 = v; return; }
	if (xHolster == G->FL_CLIENT_)
	{
		self.set (&qfields::holsterweaponmodel4, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { self.holsterweaponmodel5 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponmodel5, v);
		return;
	}
	// bprint("`setHolsterWeaponModel`: invalid holster ID: ");
	// bprint(ftos(xHolster));
	// bprint("\n");
	game::bprint (qstr::setholsterweaponmodel_invalid_holster_id, xHolster, qstr::nl);
	// }
}

// vr_wpnholster.qc:60
float getHolsterWeaponFlags (Ent self, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getHolsterWeaponFlags);
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  return self.holsterweaponflags0;
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return self->holsterweaponflags0;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) return self.holsterweaponflags1;
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return self->holsterweaponflags1;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       return self.holsterweaponflags2;
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		return self->holsterweaponflags2;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      return self.holsterweaponflags3;
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return self->holsterweaponflags3;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     return self.holsterweaponflags4;
	if (xHolster == G->FL_CLIENT_)
	{
		return self->holsterweaponflags4;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    return self.holsterweaponflags5;
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return self->holsterweaponflags5;
	}
	// bprint("`getHolsterWeaponFlags`: invalid holster ID: ");
	// bprint(ftos(xHolster));
	// bprint("\n");
	game::bprint (qstr::getholsterweaponflags_invalid_holster_id, xHolster, qstr::nl);
	// return self.holsterweaponflags0;
	return self->holsterweaponflags0;
}

// vr_wpnholster.qc:77
void setHolsterWeaponFlags (Ent self, float xHolster, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHolsterWeaponFlags);
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { self.holsterweaponflags0 = v; return; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponflags0, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { self.holsterweaponflags1 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponflags1, v);
		return;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { self.holsterweaponflags2 = v; return; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		self.set (&qfields::holsterweaponflags2, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { self.holsterweaponflags3 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		self.set (&qfields::holsterweaponflags3, v);
		return;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { self.holsterweaponflags4 = v; return; }
	if (xHolster == G->FL_CLIENT_)
	{
		self.set (&qfields::holsterweaponflags4, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { self.holsterweaponflags5 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponflags5, v);
		return;
	}
	// bprint("`setHolsterWeaponFlags`: invalid holster ID: ");
	// bprint(ftos(xHolster));
	// bprint("\n");
	game::bprint (qstr::setholsterweaponflags_invalid_holster_id, xHolster, qstr::nl);
	// }
}

// vr_wpnholster.qc:97
float isReloadHolsterHotspot (float xHotspot, float xWeapon, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::isReloadHolsterHotspot);
	float mode;
	// float mode = VR_Reload_ModeOfInst(xWeapon, xInst); // (the weapon's own override, else the global)
	mode = qc::VR_Reload_ModeOfInst (game::self (), xWeapon, xInst);
	// if(mode == QVR_RELOADMODE_ALLHOLSTERS)
	if (mode == G->TRUE_)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(mode == QVR_RELOADMODE_NONE)
	if (mode == G->cVR_OffHand)
	{
		// return FALSE;
		return 0.0f;
	}
	// return xHotspot == QVR_HS_LEFT_HIP_HOLSTER ||
	// xHotspot == QVR_HS_RIGHT_HIP_HOLSTER;
	return (xHotspot == G->AID_LAVA_NAILS_) || (xHotspot == G->QVR_HS_RIGHT_HIP_HOLSTER_);
}

// vr_wpnholster.qc:117
void forcegrabbable_think_impl (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::forcegrabbable_think_impl);
	float ternary, t0;
	// propthink((VR_EnemyGun_DepletedSkipped(self) || VR_Run_RefusesEnt(self)) ? 0 : vr_weapondrop_particles_on);
	t0 = qc::VR_EnemyGun_DepletedSkipped (self);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Run_RefusesEnt (self);
	}
	if (t0 || F (OFS_RETURN))
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = G->vr_weapondrop_particles_on;
	}
	bi::propthink (ternary);
	// }
}

// vr_wpnholster.qc:124
void forcegrabbable_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::forcegrabbable_think);
	// forcegrabbable_think_impl();
	qc::forcegrabbable_think_impl (self);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// }
}

// vr_wpnholster.qc:145
void wpnthrow_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_think);
	float ternary, t0;
	// if(deathmatch && time > GetThrownWeaponTimeout(self))
	t0 = G->deathmatch != 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::GetThrownWeaponTimeout (G->self);
		t0 = G->time > F (OFS_RETURN);
	}
	if (G->deathmatch && t0)
	{
		// VR_Saw_PropStop(self);
		qc::VR_Saw_PropStop (G->self);
		// SUB_Remove();
		qc::SUB_Remove (game::self ());
		// return;
		return;
	}
	// VR_Saw_PropThink();
	qc::VR_Saw_PropThink (game::self ());
	// if(VR_AxeStick_IsStuck(self))
	t0 = qc::VR_AxeStick_IsStuck (G->self) != 0.0f;
	if (QI (t0))
	{
		// VR_AxeStick_Think(); // stuck in something by its blade (vr_axestick.qc)
		qc::VR_AxeStick_Think ();
		// if(self.think == wpnthrow_think)
		if (E (G->self)->think == G->wpnthrow_think)
		{
			// self.nextthink = (self.vr_stick_kind == 2 && VR_Embed_Held(self)) ? time : time + 0.02; // (2: AXESTICK_PROP)
			if (E (G->self)->vr_stick_kind == 2.0f && qc::VR_Embed_Held (G->self))
			{
				ternary = G->time;
			}
			else
			{
				ternary = G->time + 0.0199999996f;
			}
			game::self ().set (&qfields::nextthink, ternary);
		}
		// return;
		return;
	}
	// forcegrabbable_think_impl();
	qc::forcegrabbable_think_impl (game::self ());
	// self.nextthink = time + 0.02;
	game::self ().set (&qfields::nextthink, G->time + 0.0199999996f);
	// }
}

// vr_wpnholster.qc:171
void forcegrabbable_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::forcegrabbable_touch);
	float finalDmg, posDmgType, adjDmg, ternary_77505, pop, wasAlive, t2;
	int t1 = I (77513); // (read before written on a path: the VM's slot)
	int ternary, ternary_77501, ternary_77504, thrower, t0;
	glm::vec3 dir, v0;
	// if(self.owner != world && other == self.owner)
	t0 = QI (E (G->self)->owner != G->world);
	if (t0)
	{
		t1 = QI (G->other == E (G->self)->owner);
	}
	if (QF (t0) && QF (t1))
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E (G->other)->solid == G->TRUE_)
	{
		// return;    // trigger field, do nothing
		return;
	}
	// VR_Prop_Flung(0, 0, TRUE);
	qc::VR_Prop_Flung (0.0f, 0.0f, G->TRUE_);
	// if(!self.vr_rigid)
	if (!QI (E (G->self)->vr_rigid))
	{
		// self.gravity = 0;
		game::self ().set (&qfields::gravity, 0.0f);
	}
	// if(self.throwhit == QVR_THROWHIT_NEVER_HIT && other.takedamage && vlen(self.velocity) < VR_Thrown_HitSpeed(self))
	t1 = QI (E (G->other)->takedamage);
	t0 = QI ((E (G->self)->throwhit == G->cVR_OffHand) && QF (t1));
	if (t0)
	{
		t1 = QI (qbi::vlen (E (G->self)->velocity));
		t1 = QI (QF (t1) < qc::VR_Thrown_HitSpeed (G->self));
	}
	if (QF (t0) && QF (t1))
	{
		// self.netname != "" ? self.netname : self.classname, other.classname, vlen(self.velocity) / VRMetersToUnits(),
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
		// VR_Thrown_HitSpeed(self) / VRMetersToUnits()));
		t1 = QI (qc::VR_Thrown_HitSpeed (G->self));
		t1 = QI (QF (t1) / qc::VRMetersToUnits ());
		bi::dprint (bi::sprintf (qstr::throw_hit_s_into_s_at, ternary, E (G->other)->classname.bits (), t0, t1));
		// self.solid = SOLID_NOT_BUT_TOUCHABLE;
		game::self ().set (&qfields::solid, G->AID_LAVA_NAILS_);
		// self.throwhit = QVR_THROWHIT_HIT;
		game::self ().set (&qfields::throwhit, G->TRUE_);
	}
	// if(self.throwhit == QVR_THROWHIT_NEVER_HIT)
	if (E (G->self)->throwhit == G->cVR_OffHand)
	{
		// float finalDmg = VR_Thrown_Damage(self, vlen(self.velocity));
		finalDmg = qc::VR_Thrown_Damage (G->self, qbi::vlen (E (G->self)->velocity));
		// if(GetThrownWeaponDealDamage(self) && other.takedamage)
		t0 = QI (qc::GetThrownWeaponDealDamage (G->self));
		t1 = QI (E (G->other)->takedamage);
		if (QF (t0) && QF (t1))
		{
			// VR_SoundVaried(self, CHAN_AUTO, VR_Hit_Metal(other) ? impactsound(VR_MAT_METAL, VR_Hit_BlowKind(self, self.owner, VR_HIT_BLADE), VR_IMPACT_SOUND) : "fisthit.wav
			t0 = QI (qc::VR_Hit_Metal (G->other) != 0.0f);
			if (t0)
			{
				F (OFS_RETURN) = qc::VR_Hit_BlowKind (G->self, Ent (QI (E (G->self)->owner.bits ())), 6.0f);
				t0 = QI (bi::impactsound (3.0f, F (OFS_RETURN), 0.0f).bits ());
				ternary_77501 = t0;
			}
			else
			{
				ternary_77501 = qstr::fisthit_wav.id ();
			}
			qc::VR_SoundVaried (G->self, G->cVR_OffHand, Str (ternary_77501), 1.0f, G->TRUE_);
			// VR_Blunt_HitLayer(self, CHAN_AUTO, other);
			qc::VR_Blunt_HitLayer (G->self, G->cVR_OffHand, G->other);
			// float posDmgType = PositionalDamage(other, self.origin, normalize(self.velocity));
			posDmgType = qc::PositionalDamage (game::self (), G->other, E (G->self)->origin, qbi::normalize (E (G->self)->velocity));
			// float adjDmg = finalDmg * PositionalDamageFactor(posDmgType);
			adjDmg = finalDmg * qc::PositionalDamageFactor (posDmgType);
			// spawn_touchblood(adjDmg);
			qc::spawn_touchblood (game::self (), adjDmg);
			// self.netname != "" ? self.netname : self.classname, other.classname, vlen(self.velocity),
			if (QI (QCPP_SNE (E (G->self)->netname, qstr::empty)))
			{
				ternary_77504 = E (G->self)->netname.id ();
			}
			else
			{
				ternary_77504 = E (G->self)->classname.id ();
			}
			// vlen(self.velocity) / VRMetersToUnits(), VR_Thrown_HitSpeed(self) / VRMetersToUnits(), adjDmg, finalDmg));
			t0 = QI (qbi::vlen (E (G->self)->velocity));
			t1 = QI (qbi::vlen (E (G->self)->velocity));
			t1 = QI (QF (t1) / qc::VRMetersToUnits ());
			t2 = qc::VR_Thrown_HitSpeed (G->self);
			t2 = t2 / qc::VRMetersToUnits ();
			bi::dprint (
			    bi::sprintf (qstr::throw_hit_s_into_s_at_2, ternary_77504, E (G->other)->classname.bits (), t0, t1, t2, adjDmg, finalDmg));
			// dprint(sprintf(" hands %g: x%.2f)\n", self.vr_throw_2h ? 2 : 1, VR_Thrown_2hMult(self)));
			if (E (G->self)->vr_throw_2h != 0.0f)
			{
				ternary_77505 = 2.0f;
			}
			else
			{
				ternary_77505 = 1.0f;
			}
			F (OFS_RETURN) = qc::VR_Thrown_2hMult (G->self);
			bi::dprint (bi::sprintf (qstr::hands_g_x_2f_nl, ternary_77505, F (OFS_RETURN)));
			// entity thrower = VR_Throw_Thrower(self); // (its owner; past vr_throw_self_grace the player who threw it)
			thrower = qc::VR_Throw_Thrower (G->self).ofs ();
			// if(other == thrower)
			if (G->other.ofs () == thrower)
			{
				// self.classname, vlen(self.velocity), time - self.carry_letgo_time, adjDmg));
				F (OFS_RETURN) = qbi::vlen (E (G->self)->velocity);
				bi::dprint (bi::sprintf (qstr::throw_s_fell_on_its_thrower,
				                         E (G->self)->classname.bits (),
				                         F (OFS_RETURN),
				                         G->time - E (G->self)->carry_letgo_time,
				                         adjDmg));
			}
			// float pop = VR_Dismember_ThrownArm(other, self, thrower, adjDmg); // VR: a heavy blunt thing at the head pops it if it kills (vr_decap.qc)
			pop = qc::VR_Dismember_ThrownArm (G->other, G->self, Ent (thrower), adjDmg);
			// float wasAlive = other.health > 0 && !other.vr_corpse && !other.vr_corpse_dying;
			t0 = QI (E (G->other)->health > 0.0f);
			if (t0)
			{
				t1 = QI (!E (G->other)->vr_corpse);
			}
			t0 = QI (QF (t0) && QF (t1));
			if (t0)
			{
				t1 = QI (!E (G->other)->vr_corpse_dying);
			}
			wasAlive = QF (t0) && QF (t1);
			// vr_throw_bladein = (vr_throw_bladestuck || VR_Throw_PointFirst(self, other));
			if (!(G->vr_throw_bladestuck != 0.0f))
			{
				F (OFS_RETURN) = qc::VR_Throw_PointFirst (G->self, G->other);
			}
			G->vr_throw_bladein = G->vr_throw_bladestuck || F (OFS_RETURN);
			// VR_Decap_Damage(other, self, thrower, adjDmg, pop);
			qc::VR_Decap_Damage (G->other, G->self, Ent (thrower), adjDmg, pop);
			// vr_throw_bladein = FALSE;
			G->vr_throw_bladein = G->cVR_OffHand;
			// if(wasAlive && (other.health <= 0 || other.vr_corpse || other.vr_corpse_dying))
			t0 = QI (wasAlive != 0.0f);
			if (t0)
			{
				t0 = QI ((E (G->other)->health <= 0.0f) || E (G->other)->vr_corpse);
				t1 = QI (E (G->other)->vr_corpse_dying);
				t0 = QI (QF (t0) || QF (t1));
			}
			if (wasAlive && QF (t0))
			{
				// self.vr_throw_kill = time;
				game::self ().set (&qfields::vr_throw_kill, G->time);
			}
			// VR_HotBlade_ThrownStruck(self, other, thrower, wasAlive, self.origin, normalize(self.velocity));
			qc::VR_HotBlade_ThrownStruck (G->self,
			                              G->other,
			                              Ent (thrower),
			                              wasAlive,
			                              E (G->self)->origin,
			                              qbi::normalize (E (G->self)->velocity));
			// self.vr_fling_hit = time; // (not hit again as a flung prop as it bounces off: VR_FLING_REHIT)
			game::self ().set (&qfields::vr_fling_hit, G->time);
			// else
			// if(GetThrownWeaponMetalNoiseOnTouch(self))
		}
		else
		{
			t0 = QI (qc::GetThrownWeaponMetalNoiseOnTouch (G->self) != 0.0f);
			if (t0)
			{
				// VR_SoundVaried(self, CHAN_AUTO, "player/axhit2.wav", 0.65, ATTN_NORM);
				qc::VR_SoundVaried (G->self, G->cVR_OffHand, qstr::player_axhit2_wav, 0.649999976f, G->TRUE_);
			}
			// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_BULLETPUFF, 24);
			bi::particle2 (E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), G->cVR_OffHand, 24.0f);
			// if(GetThrownWeaponDisappearOnHit(self) == TRUE)
		}
		F (OFS_RETURN) = qc::GetThrownWeaponDisappearOnHit (G->self);
		if (F (OFS_RETURN) == G->TRUE_)
		{
			// VR_Saw_PropStop(self);
			qc::VR_Saw_PropStop (G->self);
			// remove(self);
			bi::remove (G->self);
			return; // (sysauditB: not its fields written on the freed edict below)
		}
		// self.solid = SOLID_NOT_BUT_TOUCHABLE;
		game::self ().set (&qfields::solid, G->AID_LAVA_NAILS_);
		// self.throwhit = QVR_THROWHIT_HIT;
		game::self ().set (&qfields::throwhit, G->TRUE_);
	}
	// if(!self.vr_rigid && !(self.flags & FL_ONGROUND) && vlen(self.velocity) > 2.0)
	t0 = QI (!E (G->self)->vr_rigid);
	if (t0)
	{
		t1 = QI (!(float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (qbi::vlen (E (G->self)->velocity) > 2.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// vector dir = normalize(self.velocity);
		dir = qbi::normalize (E (G->self)->velocity);
		// dir_z = 0;
		dir.z = 0.0f;
		// traceline(self.origin - dir * 2, self.origin + dir * 8, FALSE, self);
		v0 = E (G->self)->origin - (dir * 2.0f);
		bi::traceline (v0, E (G->self)->origin + (dir * 8.0f), G->cVR_OffHand, G->self);
		// if(trace_fraction != 1.0)
		if (G->trace_fraction != 1.0f)
		{
			// setorigin(self, trace_endpos - dir * 8);
			bi::setorigin (G->self, G->trace_endpos - (dir * 8.0f));
		}
		// dir = normalize(self.velocity);
		dir = qbi::normalize (E (G->self)->velocity);
		// dir_x = 0;
		dir.x = 0.0f;
		// dir_y = 0;
		dir.y = 0.0f;
		// traceline(self.origin - dir * 2, self.origin + dir * 2, FALSE, self);
		v0 = E (G->self)->origin - (dir * 2.0f);
		bi::traceline (v0, E (G->self)->origin + (dir * 2.0f), G->cVR_OffHand, G->self);
		// if(trace_fraction != 1.0)
		if (G->trace_fraction != 1.0f)
		{
			// setorigin(self, trace_endpos - dir * 2);
			bi::setorigin (G->self, G->trace_endpos - (dir * 2.0f));
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// self.avelocity = '0 0 0';
			game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// }
	}
}

// vr_wpnholster.qc:292
void wpnthrow_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_touch);
	bool t0;
	// if(VR_AxeStick_IsStuck(self))
	t0 = qc::VR_AxeStick_IsStuck (G->self) != 0.0f;
	if (t0)
	{
		// return; // stuck in something by its blade: bodies walking into it do nothing (vr_axestick.qc)
		return;
	}
	// forcegrabbable_touch();
	qc::forcegrabbable_touch ();
	// }
}

// vr_wpnholster.qc:303
void wpnthrow_handtouch_impl (float xHand, int ent, int entPlayer, int xOutEntWeapon, int xOutEntWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch_impl);
	float k, spot, ternary_77511, flags, t3, t4, t5;
	int grab, ternary, ternary_77507, ternary_77508, ternary_77509, ternary_77512, ternary_77513, ternary_77514,
	    ternary_77516, ternary_77517;
	glm::vec3 v4;
	// if(ent.vr_wpn_from == entPlayer)
	if (E (ent)->vr_wpn_from.ofs () == entPlayer)
	{
		// float k = floor(random() * 3);
		k = qbi::floor (qbi::random () * 3.0f);
		// string grab = k < 1 ? "vr/phys/grab_metal1.wav" : (k < 2 ? "vr/phys/grab_metal2.wav" : "vr/phys/grab_metal3.wav");
		if (k < 1.0f)
		{
			ternary = qstr::vr_phys_grab_metal1_wav.id ();
		}
		else
		{
			if (k < 2.0f)
			{
				ternary_77507 = qstr::vr_phys_grab_metal2_wav.id ();
			}
			else
			{
				ternary_77507 = qstr::vr_phys_grab_metal3_wav.id ();
			}
			ternary = ternary_77507;
		}
		grab = ternary;
		// if(ent.weapon == WID_AXE)
		if (E (ent)->weapon == 2.0f)
		{
			// grab = k < 1 ? "vr/phys/grab_wood1.wav" : (k < 2 ? "vr/phys/grab_wood2.wav" : "vr/phys/grab_wood3.wav");
			if (k < 1.0f)
			{
				ternary_77508 = qstr::vr_phys_grab_wood1_wav.id ();
			}
			else
			{
				if (k < 2.0f)
				{
					ternary_77509 = qstr::vr_phys_grab_wood2_wav.id ();
				}
				else
				{
					ternary_77509 = qstr::vr_phys_grab_wood3_wav.id ();
				}
				ternary_77508 = ternary_77509;
			}
			grab = ternary_77508;
		}
		// VR_SoundVaried(entPlayer, VRGetHandChannel(xHand), grab, 0.9, ATTN_NORM);
		qc::VR_SoundVaried (Ent (entPlayer),
		                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		                    Str (grab),
		                    0.899999976f,
		                    G->TRUE_);
		// VRGunHaptic(xHand, 0.12, 75, 0.7);
		// (sysauditB: the taker's hand; self is the weapon on a hand's touch: VRGunHaptic gave none)
		{
			const SelfScope taker {Ent (entPlayer)};
			qc::VRGunHaptic (Ent (entPlayer), xHand, 0.119999997f, 75.0f, 0.699999988f);
		}
		// dprint(sprintf("weapon: %s taken back (%s)\n", ent.classname, grab));
		bi::dprint (bi::sprintf (qstr::weapon_s_taken_back_s_nl, E (ent)->classname.bits (), grab));
		// else
		// VR_SoundVaried(ent, CHAN_AUTO, "weapons/pkup.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::VR_SoundVaried (Ent (ent), G->cVR_OffHand, qstr::weapons_pkup_wav, 1.0f, G->TRUE_);
		// VRGunHaptic(xHand, 0.3, 75, 1.0);
		{
			const SelfScope taker {Ent (entPlayer)};
			qc::VRGunHaptic (Ent (entPlayer), xHand, 0.300000012f, 75.0f, 1.0f);
		}
		// if(VR_AxeStick_IsStuck(ent))
	}
	t3 = qc::VR_AxeStick_IsStuck (Ent (ent)) != 0.0f;
	if (QI (t3))
	{
		// VR_AxeStick_PulledOut(ent); // out of what it was stuck in (vr_axestick.qc)
		qc::VR_AxeStick_PulledOut (Ent (ent));
	}
	// float spot = (forcegrabCatching || ent.vr_grab_by_handle) ? 0 : weapongrabspot(entPlayer, xHand, ent);
	if (G->forcegrabCatching || E (ent)->vr_grab_by_handle)
	{
		ternary_77511 = 0.0f;
	}
	else
	{
		ternary_77511 = bi::weapongrabspot (Ent (entPlayer), xHand, Ent (ent));
	}
	spot = ternary_77511;
	// if(cvar_hget(cvarh_developer))
	t3 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t3))
	{
		// xHand == cVR_MainHand ? "main" : "off", vlen(VRGetEntHandPos(entPlayer, xHand) - ent.origin),
		if (xHand == G->TRUE_)
		{
			ternary_77512 = qstr::main.id ();
		}
		else
		{
			ternary_77512 = qstr::off.id ();
		}
		v4 = (E (entPlayer)->handpos * float (xHand != G->cVR_OffHand)) +
		     (E (entPlayer)->offhandpos * float (xHand == G->cVR_OffHand));
		// spot == 5 ? ", anywhere on it" : spot ? sprintf(", by its hotspot %g", spot - 1) : ""));
		t4 = qbi::vlen (v4 - E (ent)->origin);
		if (spot == 5.0f)
		{
			ternary_77513 = qstr::anywhere_on_it.id ();
		}
		else
		{
			if (spot != 0.0f)
			{
				t5 = bi::sprintf (qstr::by_its_hotspot_g, spot - 1.0f).bits ();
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
	// VR_Saw_PropTaken(ent); // a chainsaw still running: its fuel as burnt, its sound the hand's from now on
	qc::VR_Saw_PropTaken (Ent (ent));
	// float flags = ent.weaponflags - (ent.weaponflags & QVR_WPNFLAG_FOREGRIP_CARRIED);
	flags = E (ent)->weaponflags - (float)((int)E (ent)->weaponflags & (int)G->VR_ATT_DAGGER_);
	// if(spot)
	if (spot != 0.0f)
	{
		// flags = flags | QVR_WPNFLAG_FOREGRIP_CARRIED;
		flags = (float)((int)flags | (int)G->VR_ATT_DAGGER_);
	}
	// flags = VR_RevGrip_OnTake(ent, entPlayer, xHand, flags, forcegrabCatching);
	flags = qc::VR_RevGrip_OnTake (Ent (ent), Ent (entPlayer), xHand, flags, G->forcegrabCatching);
	// *xOutEntWeapon = ent.weapon;
	QCPP_STOREP (xOutEntWeapon, QI (E (ent)->weapon));
	// *xOutEntWeaponFlags = flags;
	QCPP_STOREP (xOutEntWeaponFlags, QI (flags));
	// VRSetEntWeaponInst(entPlayer, xHand, WeaponInst_Owned(entPlayer, ent.weapon, ent.weaponinst ? ent.weaponinst : WeaponInst_New(0))); // (its magazine, its id; a
	if (E (ent)->weaponinst)
	{
		ternary_77516 = E (ent)->weaponinst.ofs ();
	}
	else
	{
		ternary_77516 = qc::WeaponInst_New (0.0f).ofs ();
	}
	qc::VRSetEntWeaponInst (Ent (entPlayer),
	                        xHand,
	                        Ent (QI (qc::WeaponInst_Owned (Ent (entPlayer), E (ent)->weapon, Ent (ternary_77516)).bits ())));
	// if(cvar_hget(cvarh_developer))
	t5 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t5))
	{
		// dprint(sprintf("weapon: %s hand takes %s\n", xHand == cVR_MainHand ? "main" : "off", VRWeaponInstDesc(entPlayer, xHand)));
		if (xHand == G->TRUE_)
		{
			ternary_77517 = qstr::main.id ();
		}
		else
		{
			ternary_77517 = qstr::off.id ();
		}
		bi::dprint (bi::sprintf (qstr::weapon_s_hand_takes_s_nl,
		                         ternary_77517,
		                         qc::VRWeaponInstDesc (Ent (entPlayer), xHand).bits ()));
	}
	// VR_FlailHead_Taken(ent, entPlayer, xHand); // AD support: a flail's head lying about becomes the hand's (vr_ad_melee.qc)
	qc::VR_FlailHead_Taken (Ent (ent), Ent (entPlayer), xHand);
	// MG3_Bloody_PropTaken(ent, entPlayer); // the toolgun's bloody shotguns: what their pickup gives (vr_mg3_weapons.qc)
	qc::MG3_Bloody_PropTaken (Ent (ent), Ent (entPlayer));
	// remove(ent);
	bi::remove (Ent (ent));
	// self = entPlayer;
	G->self = Ent (entPlayer);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo (game::self ());
	// }
}

// vr_wpnholster.qc:372
float wpnthrow_midair_catch (Ent ent, Ent entPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_midair_catch);
	float t1 = F (81448); // (read before written on a path: the VM's slot)
	float window, grabbed, released, t0, t8, t9;
	// float window = cvar_hget(cvarh_vr_weapon_catch_window);
	window = qbi::cvar_hget (G->cvarh_vr_weapon_catch_window);
	// if(window <= 0 || (ent.flags & FL_ONGROUND) || ent.fg_state == 1 || vlen(ent.velocity) < 30)
	t0 = window <= 0.0f;
	if (!QI (t0))
	{
		t1 = (float)((int)E (ent)->flags & (int)G->FL_ONGROUND_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (ent)->fg_state == 1.0f;
	}
	if ((t0 || t1) || qbi::vlen (E (ent)->velocity) < 30.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_HandGrabUtil_IsHandGrabbing(entPlayer, xHand))
	if (!QI (((!(!(float)((int)E (entPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) +
	         ((!(!(float)((int)E (entPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))))
	{
		// return FALSE;
		return 0.0f;
	}
	// float grabbed = VR_HandGrabUtil_Impl_GetLastGrabTime(entPlayer, xHand);
	grabbed = (E (entPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) +
	          (E (entPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand));
	// float released = VR_HandGrabUtil_Impl_GetLastReleaseTime(entPlayer, xHand);
	t9 = E (entPlayer)->offhand_lastreleasetime * (xHand == G->cVR_OffHand);
	released = (E (entPlayer)->mainhand_lastreleasetime * (xHand != G->cVR_OffHand)) + t9;
	// if(grabbed <= released || time >= grabbed + window)
	t8 = grabbed <= released;
	if (!QI (t8))
	{
		t9 = G->time >= (grabbed + window);
	}
	if (t8 || t9)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(released + 0.125 > grabbed)
	if ((released + 0.125f) > grabbed)
	{
		// return ent.velocity_z < 0 && time >= released + 0.05;
		t8 = E (ent)->velocity.z < 0.0f;
		if (QI (t8))
		{
			t9 = G->time >= (released + 0.0500000007f);
		}
		return t8 && t9;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_wpnholster.qc:396
float wpnthrow_handtouch_ent_hand (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch_ent_hand);
	float pStartedGrabbing, performWeaponSwitch, t0, t4, t12;
	int entPlayer, pWeaponPtr, pWeaponFlagsPtr, ternary;
	// entity entPlayer = ent.handtouch_ent;
	entPlayer = E (ent)->handtouch_ent.ofs ();
	// if(VR_Run_RefusesEnt(ent))
	t0 = qc::VR_Run_RefusesEnt (ent) != 0.0f;
	if (QI (t0))
	{
		// return FALSE; // Melee Only: a gun is never taken in hand (a grab, a catch, a grunt's yank: it falls), vr_run_meleeonly.qc
		return 0.0f;
	}
	// if(!VR_Hand_Free(entPlayer, xHand, VR_HANDFREE_LOCKED)) // (a busy hand catches no weapon)
	t0 = qc::VR_Hand_Free (Ent (entPlayer), xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float pStartedGrabbing = VR_HandGrabUtil_StartedHandGrabbing(entPlayer, xHand);
	pStartedGrabbing = qc::VR_HandGrabUtil_StartedHandGrabbing (Ent (entPlayer), xHand);
	// float* pWeaponPtr = VRGetEntWeaponPtr(entPlayer, xHand);
	pWeaponPtr = QI (QF (qc::VRGetEntWeaponPtr (entPlayer, xHand)));
	// float* pWeaponFlagsPtr = VRGetEntWeaponFlagsPtr(entPlayer, xHand);
	pWeaponFlagsPtr = QI (QF (qc::VRGetEntWeaponFlagsPtr (entPlayer, xHand)));
	// float performWeaponSwitch = FALSE;
	performWeaponSwitch = 0.0f;
	// if(VRGetHandtouchHand(ent) == xHand && (pStartedGrabbing || forcegrabCatching || wpnthrow_midair_catch(ent, entPlayer, xHand)))
	if (qc::VRGetHandtouchHand (ent) == xHand &&
	    ((pStartedGrabbing || G->forcegrabCatching) || qc::wpnthrow_midair_catch (ent, Ent (entPlayer), xHand)))
	{
		// performWeaponSwitch = TRUE;
		performWeaponSwitch = G->TRUE_;
		// else if(VRGetHandtouchHand(ent) == xHand && cvar_hget(cvarh_vr_debug_carry) >= 2)
	}
	else
	{
		if (qc::VRGetHandtouchHand (ent) == xHand && qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f)
		{
			// xHand == cVR_MainHand ? "main" : "off", time, VR_HandGrabUtil_IsHandGrabbing(entPlayer, xHand),
			if (xHand == G->TRUE_)
			{
				ternary = qstr::main.id ();
			}
			else
			{
				ternary = qstr::off.id ();
			}
			t12 = ((!(!(float)((int)E (entPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) +
			      ((!(!(float)((int)E (entPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
			// time - VR_HandGrabUtil_Impl_GetLastGrabTime(entPlayer, xHand),
			t4 = G->time - ((E (entPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) +
			                (E (entPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand)));
			// time - VR_HandGrabUtil_Impl_GetLastReleaseTime(entPlayer, xHand)));
			bi::dprint (bi::sprintf (qstr::weapon_s_not_taken_by_the,
			                         E (ent)->netname.bits (),
			                         ternary,
			                         G->time,
			                         t12,
			                         t4,
			                         G->time - ((E (entPlayer)->mainhand_lastreleasetime * (xHand != G->cVR_OffHand)) +
			                                    (E (entPlayer)->offhand_lastreleasetime * (xHand == G->cVR_OffHand)))));
		}
		// if(performWeaponSwitch)
	}
	// holdpoint (c): a hand on the magazine of the gun stuck in a body the other hand holds by its handle grips the
	// magazine (VR_Reload_MagFrame through VR_PropFire's bracket), not the gun (a second hand on it)
	const bool onMag = ((int)E (entPlayer)->flags & (int)G->FL_CLIENT_) != 0 &&
	                   (xHand == G->cVR_OffHand ? E (entPlayer)->offhand_hotspot : E (entPlayer)->mainhand_hotspot) ==
	                       G->IID_HORN_OF_CONJURING_;
	const float otherHand = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	if (performWeaponSwitch != 0.0f && onMag && qc::VR_PropFire_Held (Ent (entPlayer), otherHand) == ent)
	{
		return 0.0f;
	}
	if (performWeaponSwitch != 0.0f)
	{
		// if(!forcegrabCatching && VR_Embed_Grip(ent, entPlayer, xHand))
		if (!G->forcegrabCatching && qc::VR_Embed_Grip (ent, Ent (entPlayer), xHand))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// pWeaponPtr, pWeaponFlagsPtr);
		qc::wpnthrow_handtouch_impl (xHand, ent.ofs (), entPlayer, pWeaponPtr, pWeaponFlagsPtr);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_wpnholster.qc:444
void wpnthrow_handtouch_ent (Ent entWpn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch_ent);
	bool t0;
	// if(wpnthrow_handtouch_ent_hand(entWpn, cVR_OffHand)) { return; }
	t0 = qc::wpnthrow_handtouch_ent_hand (entWpn, G->cVR_OffHand) != 0.0f;
	if (t0)
	{
		return;
	}
	// if(wpnthrow_handtouch_ent_hand(entWpn, cVR_MainHand)) { return; }
	t0 = qc::wpnthrow_handtouch_ent_hand (entWpn, G->TRUE_) != 0.0f;
	if (t0)
	{
		return;
	}
	// }
}

// vr_wpnholster.qc:450
void wpnthrow_handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch);
	float t0;
	// if(cvar_hget(cvarh_vr_debug_axestick) >= 2 && VR_AxeStick_IsStuck(self))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 2.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (G->self);
	}
	if (t0 && F (OFS_RETURN))
	{
		// dprint(sprintf("axestick: a hand (%g) on the stuck %s, grabbing %g\n", VRGetHandtouchHand(self), self.netname,
		// VR_HandGrabUtil_StartedHandGrabbing(self.handtouch_ent, VRGetHandtouchHand(self))));
		t0 = qc::VRGetHandtouchHand (G->self);
		F (OFS_RETURN) = qc::VRGetHandtouchHand (G->self);
		F (OFS_RETURN) = qc::VR_HandGrabUtil_StartedHandGrabbing (Ent (QI (E (G->self)->handtouch_ent.bits ())),
		                                                          F (OFS_RETURN));
		bi::dprint (bi::sprintf (qstr::axestick_a_hand_g_on_the, t0, E (G->self)->netname.bits (), F (OFS_RETURN)));
	}
	// wpnthrow_handtouch_ent(self);
	qc::wpnthrow_handtouch_ent (G->self);
	// }
}

// vr_wpnholster.qc:467
Str VRGetHolsterName (float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetHolsterName);
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { return "Left shoulder"; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qstr::left_shoulder;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { return "Right shoulder"; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return qstr::right_shoulder;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { return "Left thigh"; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		return qstr::left_thigh;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { return "Right thigh"; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return qstr::right_thigh;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { return "Left waist"; }
	if (xHolster == G->FL_CLIENT_)
	{
		return qstr::left_waist;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { return "Right waist"; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return qstr::right_waist;
	}
	// bprint("`VRGetHolsterName`: invalid holster ID: ");
	bi::bprint (qstr::vrgetholstername_invalid_holster_id);
	// bprint(ftos(xHolster));
	bi::bprint (bi::ftos (xHolster));
	// bprint("\n");
	bi::bprint (qstr::nl);
	// return 0;
	return Str (I (616));
}

// vr_wpnholster.qc:483
float VRIsHolsterHovered (Ent xEntPlayer, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsHolsterHovered);
	float t1;
	// return xEntPlayer.holsterhover[VRHolsterToIndex(xHolster)];
	t1 = QCPP_LOADF (xEntPlayer,
	                 (qc::ArrayGet_holsterhover (
	                      (xHolster - G->QVR_HS_LEFT_SHOULDER_HOLSTER_) - float (xHolster > G->AID_PLASMA_)),
	                  I (OFS_RETURN)));
	return t1;
}

// vr_wpnholster.qc:488
void VRSetHolsterHovered (Ent xEntPlayer, float xHolster, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetHolsterHovered);
	// xEntPlayer.holsterhover[VRHolsterToIndex(xHolster)] = xValue;
	qc::ArrayGet_holsterhover ((xHolster - G->QVR_HS_LEFT_SHOULDER_HOLSTER_) - float (xHolster > G->AID_PLASMA_));
	QSETF (xEntPlayer, I (OFS_RETURN), 206669, xValue);
	// }
}

// vr_wpnholster.qc:493
float VRIsHolsterPrevHovered (Ent xEntPlayer, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsHolsterPrevHovered);
	float t1;
	// return xEntPlayer.holsterprevhover[VRHolsterToIndex(xHolster)];
	t1 = QCPP_LOADF (xEntPlayer,
	                 (qc::ArrayGet_holsterprevhover (
	                      (xHolster - G->QVR_HS_LEFT_SHOULDER_HOLSTER_) - float (xHolster > G->AID_PLASMA_)),
	                  I (OFS_RETURN)));
	return t1;
}

// vr_wpnholster.qc:500
void UpdateHolsterHover (Ent xEntPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::UpdateHolsterHover);
	// xEntPlayer.holsterprevhover[0] = xEntPlayer.holsterhover[0];
	QSETF (xEntPlayer, fld::holsterprevhover, 206679, E (xEntPlayer)->holsterhover_0_);
	// xEntPlayer.holsterprevhover[1] = xEntPlayer.holsterhover[1];
	QSETF (xEntPlayer, I (g::holsterprevhover + 1), 206682, QCPP_LOADF (xEntPlayer, I (g::holsterhover + 1)));
	// xEntPlayer.holsterprevhover[2] = xEntPlayer.holsterhover[2];
	QSETF (xEntPlayer, I (g::holsterprevhover + 2), 206685, QCPP_LOADF (xEntPlayer, I (g::holsterhover + 2)));
	// xEntPlayer.holsterprevhover[3] = xEntPlayer.holsterhover[3];
	QSETF (xEntPlayer, I (g::holsterprevhover + 3), 206688, QCPP_LOADF (xEntPlayer, I (g::holsterhover + 3)));
	// xEntPlayer.holsterprevhover[4] = xEntPlayer.holsterhover[4];
	QSETF (xEntPlayer, I (g::holsterprevhover + 4), 206691, QCPP_LOADF (xEntPlayer, I (g::holsterhover + 4)));
	// xEntPlayer.holsterprevhover[5] = xEntPlayer.holsterhover[5];
	QSETF (xEntPlayer, I (g::holsterprevhover + 5), 206694, QCPP_LOADF (xEntPlayer, I (g::holsterhover + 5)));
	// xEntPlayer.holsterhover[0] = FALSE;
	QSETF (xEntPlayer, fld::holsterhover, 206696, 0.0f);
	// xEntPlayer.holsterhover[1] = FALSE;
	QSETF (xEntPlayer, I (g::holsterhover + 1), 206698, 0.0f);
	// xEntPlayer.holsterhover[2] = FALSE;
	QSETF (xEntPlayer, I (g::holsterhover + 2), 206700, 0.0f);
	// xEntPlayer.holsterhover[3] = FALSE;
	QSETF (xEntPlayer, I (g::holsterhover + 3), 206702, 0.0f);
	// xEntPlayer.holsterhover[4] = FALSE;
	QSETF (xEntPlayer, I (g::holsterhover + 4), 206704, 0.0f);
	// xEntPlayer.holsterhover[5] = FALSE;
	QSETF (xEntPlayer, I (g::holsterhover + 5), 206706, 0.0f);
	// }
}

// vr_wpnholster.qc:516
void VRHolsterHaptic (Ent self, Ent xEntPlayer, float xHand, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterHaptic);
	float holsterHapticsMode, t, t0;
	// if(!xEntPlayer.ishuman)
	if (!QI (E (xEntPlayer)->ishuman))
	{
		// return;
		return;
	}
	// holsterHapticsMode = clientpref(xEntPlayer, cvarh_vr_holster_haptics);
	holsterHapticsMode = bi::clientpref (xEntPlayer, G->cvarh_vr_holster_haptics);
	// if(holsterHapticsMode == 1 /* continuous ./)
	if (holsterHapticsMode == 1.0f)
	{
		// VRGunHaptic(xHand, 0.1, 75, 0.02);
		qc::VRGunHaptic (self, xHand, 0.100000001f, 75.0f, 0.0199999996f);
		// }
		return;
	}
	// else if(!VRIsHolsterPrevHovered(xEntPlayer, xHolster) &&
	t0 = !qc::VRIsHolsterPrevHovered (xEntPlayer, xHolster);
	if (QI (t0))
	{
		// VRIsHolsterHovered(xEntPlayer, xHolster) &&
		F (OFS_RETURN) = qc::VRIsHolsterHovered (xEntPlayer, xHolster);
	}
	// holsterHapticsMode == 2 /* once ./)
	if ((t0 && F (OFS_RETURN)) && (holsterHapticsMode == 2.0f))
	{
		// float t = max(0.05, cvar_hget(cvarh_vr_holster_haptic_time));
		t = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_holster_haptic_time));
		// VR_Haptic_HolsterHover(xHand);
		qc::VR_Haptic_HolsterHover (xHand);
		// dprint("holster haptic: hand "); dprint(ftos(xHand)); dprint(", holster "); dprint(ftos(xHolster));
		// dprint(", "); dprint(ftos(rint(t * 1000))); dprint(" ms\n");
		game::dprint (qstr::holster_haptic_hand,
		              xHand,
		              qstr::holster,
		              xHolster,
		              qstr::comma_space,
		              qbi::rint (t * 1000.0f),
		              qstr::ms_nl);
	}
	// }
}

// vr_wpnholster.qc:545
void VRHolsterHapticBuzz (Ent self, Ent xEntPlayer, float xHand, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterHapticBuzz);
	// if(!xEntPlayer.ishuman)
	if (!QI (E (xEntPlayer)->ishuman))
	{
		// return;
		return;
	}
	// VRGunHaptic(xHand, 0.1, 75, 0.5);
	qc::VRGunHaptic (self, xHand, 0.100000001f, 75.0f, 0.5f);
	// }
}

// vr_wpnholster.qc:555
void SetThrownWeaponMetalNoiseOnTouch (Ent ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponMetalNoiseOnTouch);
	// ent.fixangle = xValue;
	ent.set (&qfields::fixangle, xValue);
	// }
}

// vr_wpnholster.qc:560
float GetThrownWeaponMetalNoiseOnTouch (Ent ent)
{
	const FnFrame frame (fnum::GetThrownWeaponMetalNoiseOnTouch);
	// return ent.fixangle;
	return E (ent)->fixangle;
}

// vr_wpnholster.qc:565
void SetThrownWeaponDisappearOnHit (Ent ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponDisappearOnHit);
	// ent.lip = xValue;
	ent.set (&qfields::lip, xValue);
	// }
}

// vr_wpnholster.qc:570
float GetThrownWeaponDisappearOnHit (Ent ent)
{
	const FnFrame frame (fnum::GetThrownWeaponDisappearOnHit);
	// return ent.lip;
	return E (ent)->lip;
}

// vr_wpnholster.qc:575
void SetThrownWeaponDealDamage (Ent ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponDealDamage);
	// ent.health = xValue;
	ent.set (&qfields::health, xValue);
	// }
}

// vr_wpnholster.qc:580
float GetThrownWeaponDealDamage (Ent ent)
{
	const FnFrame frame (fnum::GetThrownWeaponDealDamage);
	// return ent.health;
	return E (ent)->health;
}

// vr_wpnholster.qc:585
void SetThrownWeaponBaseDamage (Ent ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponBaseDamage);
	// ent.frags = xValue;
	ent.set (&qfields::frags, xValue);
	// }
}

// vr_wpnholster.qc:590
float GetThrownWeaponBaseDamage (Ent ent)
{
	const FnFrame frame (fnum::GetThrownWeaponBaseDamage);
	// return ent.frags;
	return E (ent)->frags;
}

// vr_wpnholster.qc:596
void SetThrownWeaponTimeout (Ent ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponTimeout);
	// ent.thrownweapon_timeout = xValue;
	ent.set (&qfields::thrownweapon_timeout, xValue);
	// }
}

// vr_wpnholster.qc:601
float GetThrownWeaponTimeout (Ent ent)
{
	const FnFrame frame (fnum::GetThrownWeaponTimeout);
	// return ent.thrownweapon_timeout;
	return E (ent)->thrownweapon_timeout;
}

// vr_wpnholster.qc:606
void MakeGrabbable (Ent newmis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MakeGrabbable);
	// newmis.movetype = MOVETYPE_TOSS;
	newmis.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// newmis.solid = SOLID_BBOX;
	newmis.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// newmis.throwhit = QVR_THROWHIT_NEVER_HIT;
	newmis.set (&qfields::throwhit, 0.0f);
	// newmis.throwstabilizedim = -1;
	newmis.set (&qfields::throwstabilizedim, -1.0f);
	// newmis.flags |= FL_EASYHANDTOUCH;
	newmis.set (&qfields::flags, (float)((int)E (newmis)->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// SetThrownWeaponMetalNoiseOnTouch(newmis, FALSE);
	qc::SetThrownWeaponMetalNoiseOnTouch (newmis, G->cVR_OffHand);
	// }
}

// vr_wpnholster.qc:627
void MakeThrown ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MakeThrown);
	float xWeapon = F (OFS_PARM2);
	float xWeaponFlags = F (OFS_PARM3);
	float xDisappearOnHit, xDealDamage, xBaseDamage, ternary, t0;
	int newmis = I (OFS_PARM0);
	int thrower = I (OFS_PARM1);
	int xInst = I (OFS_PARM4);
	int ternary_77520, t1;
	glm::vec3 xOrigin = QV (OFS_PARM5);
	glm::vec3 xRotation = QV (OFS_PARM6);
	glm::vec3 xThrowVel = QV (OFS_PARM7);
	glm::vec3 xAVel, v0, v1;
	// float xBaseDamage)
	xAVel = QV (54559);
	xDisappearOnHit = F (54562);
	xDealDamage = F (54605);
	xBaseDamage = F (54608);
	// MakeGrabbable(newmis);
	qc::MakeGrabbable (Ent (newmis));
	// newmis.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (newmis).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// SetThrownWeaponDisappearOnHit(newmis, xDisappearOnHit);
	qc::SetThrownWeaponDisappearOnHit (Ent (newmis), xDisappearOnHit);
	// SetThrownWeaponDealDamage(newmis, xDealDamage);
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
	// SetThrownWeaponMetalNoiseOnTouch(newmis, TRUE);
	qc::SetThrownWeaponMetalNoiseOnTouch (Ent (newmis), G->TRUE_);
	// newmis.owner = thrower;
	Ent (newmis).set (&qfields::owner, Ent (thrower));
	// newmis.vr_throw_self = 0;
	Ent (newmis).set (&qfields::vr_throw_self, 0.0f);
	// VR_DamageCredit_SetWeapon(newmis, xWeapon); // (its blow the weapon's: vr_dmgcredit.qc)
	qc::VR_DamageCredit_SetWeapon (Ent (newmis), xWeapon);
	// newmis.throwstabilize = 8;
	Ent (newmis).set (&qfields::throwstabilize, 8.0f);
	// newmis.throwstabilizedim = WeaponIdToThrowStabilizeDim(xWeapon);
	Ent (newmis).set (&qfields::throwstabilizedim, qc::WeaponIdToThrowStabilizeDim (xWeapon));
	// newmis.angles = xRotation;
	Ent (newmis).set (&qfields::angles, xRotation);
	// newmis.angles_x = newmis.angles_x * -1;
	QSETF (newmis, fld::angles, 206863, E (newmis)->angles.x * -1.0f);
	// newmis.touch = wpnthrow_touch;
	Ent (newmis).set (&qfields::touch, G->wpnthrow_touch);
	// newmis.handtouch = wpnthrow_handtouch;
	Ent (newmis).set (&qfields::handtouch, G->wpnthrow_handtouch);
	// newmis.classname = "thrown_weapon";
	Ent (newmis).set (&qfields::classname, qstr::thrown_weapon);
	// newmis.netname = WeaponNameOf(xWeapon, xWeaponFlags);
	Ent (newmis).set (&qfields::netname, qc::WeaponNameOf (xWeapon, xWeaponFlags));
	// newmis.avelocity = xAVel;
	Ent (newmis).set (&qfields::avelocity, xAVel);
	// newmis.waterlevel = 0;
	Ent (newmis).set (&qfields::waterlevel, 0.0f);
	// newmis.ammocounter = 0; // water frame counter
	Ent (newmis).set (&qfields::ammocounter, 0.0f);
	// newmis.think = wpnthrow_think;
	Ent (newmis).set (&qfields::think, G->wpnthrow_think);
	// newmis.nextthink = time + 0.02;
	Ent (newmis).set (&qfields::nextthink, G->time + 0.0199999996f);
	// SetThrownWeaponTimeout(newmis, time + VR_WPN_DM_LIFETIME); // removal time (timeout) in deathmatch
	qc::SetThrownWeaponTimeout (Ent (newmis), G->time + G->VR_MELEE_JUMP_);
	// newmis.weapon = xWeapon;
	Ent (newmis).set (&qfields::weapon, xWeapon);
	// newmis.weaponflags = xWeaponFlags;
	Ent (newmis).set (&qfields::weaponflags, xWeaponFlags);
	// newmis.weaponinst = xInst ? xInst : WeaponInst_New(0); // its record: its magazine, its id
	if (xInst)
	{
		ternary_77520 = xInst;
	}
	else
	{
		ternary_77520 = qc::WeaponInst_New (0.0f).ofs ();
	}
	Ent (newmis).set (&qfields::weaponinst, Ent (ternary_77520));
	// float tmp = WeaponIdToThrowBounds(xWeapon);
	t0 = qc::WeaponIdToThrowBounds (xWeapon);
	// tmp_bounds_x = tmp;
	v0.x = t0;
	// tmp_bounds_y = tmp;
	v0.y = t0;
	// tmp_bounds_z = tmp;
	v0.z = t0;
	// setmodel(newmis, AD_WeaponModel(xWeapon, xWeaponFlags, newmis.weaponinst)); // (AD support: an upgraded one's own)
	bi::setmodel (Ent (newmis), Str (QI (qc::AD_WeaponModel (xWeapon, xWeaponFlags, E (newmis)->weaponinst).bits ())));
	// setsize(newmis, -tmp_bounds, tmp_bounds);
	bi::setsize (Ent (newmis), glm::vec3 (0.0f, 0.0f, 0.0f) - v0, v0);
	// setorigin(newmis, xOrigin);
	bi::setorigin (Ent (newmis), xOrigin);
	// newmis.velocity = xThrowVel + thrower.velocity * VR_Throw_Inherit(thrower); // (a player's: vr_throw_inherit of it)
	v1 = E (thrower)->velocity;
	v1 = v1 * qc::VR_Throw_Inherit (Ent (thrower));
	Ent (newmis).set (&qfields::velocity, xThrowVel + v1);
	// if(vlen(xThrowVel) >= VR_THROW_MISSILE_SPEED * VR_Thrown_Lenient(newmis))
	t1 = QI (qbi::vlen (xThrowVel));
	F (OFS_RETURN) = qc::VR_Thrown_Lenient (Ent (newmis));
	if (QF (t1) >= (G->VR_THROW_MISSILE_SPEED_ * F (OFS_RETURN)))
	{
		// VR_Throw_SelfStart(newmis, thrower); // (a player's throw spares him only for vr_throw_self_grace)
		qc::VR_Throw_SelfStart (Ent (newmis), Ent (thrower));
		// else if(thrower.flags & FL_CLIENT)
	}
	else if ((float)((int)E (thrower)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// vlen(xThrowVel), VR_THROW_MISSILE_SPEED * VR_Thrown_Lenient(newmis), thrower.netname));
		t1 = QI (qbi::vlen (xThrowVel));
		F (OFS_RETURN) = qc::VR_Thrown_Lenient (Ent (newmis));
		bi::dprint (bi::sprintf (qstr::thrown_s_let_go_of_gently,
		                         E (newmis)->netname.bits (),
		                         t1,
		                         G->VR_THROW_MISSILE_SPEED_ * F (OFS_RETURN),
		                         E (thrower)->netname.bits ()));
	}
	// newmis.vr_rigid = 1;
	Ent (newmis).set (&qfields::vr_rigid, 1.0f);
	// newmis.vr_spin = VRThrowSpinCapped(xAVel * 0.0175);
	Ent (newmis).set (&qfields::vr_spin, qc::VRThrowSpinCapped (xAVel * 0.0175000001f));
	// newmis.avelocity = '0 0 0';
	Ent (newmis).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// }
	QCPP_DONE ();
	return;
}

// vr_wpnholster.qc:706
glm::vec3 LegacyThrowVelocity (float xWeapon, glm::vec3 xThrowVel)
{
	const FnFrame frame (fnum::LegacyThrowVelocity);
	glm::vec3 v0;
	// return xThrowVel * 120 * WeaponIdToThrowMult(xWeapon);
	v0 = xThrowVel * 120.0f;
	v0 = v0 * qc::WeaponIdToThrowMult (xWeapon);
	return v0;
}

// vr_wpnholster.qc:711
glm::vec3 LegacyThrowSpin (glm::vec3 xThrowVel, glm::vec3 xAVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LegacyThrowSpin);
	glm::vec3 v0;
	// makevectors(xThrowVel);
	bi::makevectors (xThrowVel);
	// return xAVel_x * v_forward * 30
	// + xAVel_y * v_right * -30
	v0 = ((xAVel.x * G->v_forward) * 30.0f) + ((xAVel.y * G->v_right) * -30.0f);
	// + xAVel_z * v_up * -30;
	return v0 + ((xAVel.z * G->v_up) * -30.0f);
}

// vr_wpnholster.qc:719
float VRMetersToUnits ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMetersToUnits);
	float t0;
	// return cvar_hget(cvarh_vr_world_scale) / (1.5 * 0.0254);
	t0 = qbi::cvar_hget (G->cvarh_vr_world_scale) / 0.0381000005f;
	return t0;
}

// vr_wpnholster.qc:726
float VR_Throw_Gravity ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Gravity);
	float t0;
	// if(cvar_hget(cvarh_vr_throw_gravity) > 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_throw_gravity) > 0.0f;
	if (QI (t0))
	{
		// return cvar_hget(cvarh_vr_throw_gravity) * VRMetersToUnits();
		t0 = qbi::cvar_hget (G->cvarh_vr_throw_gravity);
		t0 = t0 * qc::VRMetersToUnits ();
		return t0;
	}
	// return cvar_hget(cvarh_sv_gravity);
	return qbi::cvar_hget (G->cvarh_sv_gravity);
}

// vr_wpnholster.qc:736
float VR_Throw_GravityScale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_GravityScale);
	float t0;
	// if(cvar_hget(cvarh_sv_gravity) > 0)
	t0 = qbi::cvar_hget (G->cvarh_sv_gravity) > 0.0f;
	if (QI (t0))
	{
		// return VR_Throw_Gravity() / cvar_hget(cvarh_sv_gravity);
		t0 = qc::VR_Throw_Gravity ();
		t0 = t0 / qbi::cvar_hget (G->cvarh_sv_gravity);
		return t0;
	}
	// return 0;
	return 0.0f;
}

// vr_wpnholster.qc:746
float VR_Throw_DmgSpeed ()
{
	const FnFrame frame (fnum::VR_Throw_DmgSpeed);
	float t0;
	// return 700 * VRMetersToUnits() / 120;
	t0 = 700.0f * qc::VRMetersToUnits ();
	return t0 / 120.0f;
}

// vr_wpnholster.qc:757
void CreateThrownWeapon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CreateThrownWeapon);
	float xWeapon = F (OFS_PARM1);
	float xWeaponFlags = F (OFS_PARM2);
	float xDisappearOnHit, xDealDamage, xBaseDamage, t0;
	int thrower = I (OFS_PARM0);
	int xInst = I (OFS_PARM3);
	int newmis;
	glm::vec3 xOrigin = QV (OFS_PARM4);
	glm::vec3 xRotation = QV (OFS_PARM5);
	glm::vec3 xThrowVel = QV (OFS_PARM6);
	glm::vec3 xAVel = QV (OFS_PARM7);
	// float xBaseDamage) CreateThrownWeapon =
	xDisappearOnHit = F (54559);
	xDealDamage = F (54562);
	xBaseDamage = F (54605);
	// if(!VR_Pack_WeaponAvailable(xWeapon)) { return world; }
	t0 = qc::VR_Pack_WeaponAvailable (xWeapon);
	if (!QI (t0))
	{
		I (OFS_RETURN) = G->world.ofs ();
		return;
	}
	// xWeaponFlags = VR_Pack_WeaponFlags(xWeapon, xWeaponFlags);
	xWeaponFlags = qc::VR_Pack_WeaponFlags (xWeapon, xWeaponFlags);
	// entity newmis = spawn();
	newmis = bi::spawn ().ofs ();
	// xBaseDamage);
	QSETV (54559, xAVel);
	F (54562) = xDisappearOnHit;
	F (54605) = xDealDamage;
	F (54608) = xBaseDamage;
	QCALL (qc::MakeThrown, newmis, thrower, xWeapon, xWeaponFlags, xInst, xOrigin, xRotation, xThrowVel);
	// if((thrower.flags & FL_MONSTER) || thrower.vr_was_monster) // (a gibbed one's head: TryEnemyDrop after ThrowHead)
	t0 = (float)((int)E (thrower)->flags & (int)G->FL_MONSTER_);
	if (t0 || E (thrower)->vr_was_monster)
	{
		// newmis.vr_monster_drop = time; // dropped by a monster: it can't hurt players just yet (vr_prop_drop_grace)
		Ent (newmis).set (&qfields::vr_monster_drop, G->time);
		// newmis.weaponinst.vr_enemy_drop = 1; // (its record: still a monster's drop in a hand, a holster, dropped again)
		E (newmis)->weaponinst.set (&qfields::vr_enemy_drop, 1.0f);
	}
	// newmis.vr_drop_born = time;
	Ent (newmis).set (&qfields::vr_drop_born, G->time);
	// newmis.vr_depleted = VR_Weapon_Spent(xWeapon, newmis.weaponinst);
	Ent (newmis).set (&qfields::vr_depleted, qc::VR_Weapon_Spent (xWeapon, E (newmis)->weaponinst));
	// if(xWeapon == WID_FLAREGUN)
	if (xWeapon == 30.0f)
	{
		// newmis.skin = VR_FlareGun_Skin(newmis.weaponinst.wi_clip); // (its muzzles sooted by the flares fired: vr_flaregun.qc)
		Ent (newmis).set (&qfields::skin, qc::VR_FlareGun_Skin (E (E (newmis)->weaponinst)->wi_clip));
	}
	// VR_EnemyWeapons_MakeRoom(newmis); // (a single-use enemy weapon: at most vr_enemy_weapon_drop_max lie about)
	qc::VR_EnemyWeapons_MakeRoom (Ent (newmis));
	// VR_FuelTank_Attach(newmis, thrower); // AD support: a flamethrower's or poison sprayer's tank with it (vr_ad_enemyguns.qc)
	qc::VR_FuelTank_Attach (Ent (newmis), Ent (thrower));
	// VR_FlailHead_Attach(newmis, thrower); // AD support: the death sergeant's flail's head on its chain (vr_ad_melee.qc)
	qc::VR_FlailHead_Attach (Ent (newmis), Ent (thrower));
	// return newmis;
	I (OFS_RETURN) = newmis;
	return;
}

// vr_wpnholster.qc:793
glm::vec3 randomVec (float range)
{
	const FnFrame frame (fnum::randomVec);
	glm::vec3 res;
	// res_x = crandom() * range;
	res.x = qc::crandom () * range;
	// res_y = crandom() * range;
	res.y = qc::crandom () * range;
	// res_z = crandom() * range;
	res.z = qc::crandom () * range;
	// return res;
	return res;
}

// vr_wpnholster.qc:804
void CreateWeaponDrop (Ent thrower, float xWeapon, glm::vec3 xOrigin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CreateWeaponDrop);
	float t0;
	glm::vec3 throwVel, v0, v1, v2;
	// throwVel = randomVec(0.9);
	throwVel = qc::randomVec (0.899999976f);
	// throwVel_z = 1.1 + random() * 1.1;
	t0 = qbi::random () * 1.10000002f;
	throwVel.z = 1.10000002f + t0;
	// WeaponInst_Owned(thrower, xWeapon, WeaponInst_New(WeaponIdToBaseClipSize(xWeapon))) /* a new one, loaded (a player's: his variant) ./,
	I (OFS_RETURN) = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (xWeapon)).ofs ();
	I (OFS_RETURN) = qc::WeaponInst_OwnedNew (thrower.ofs (), xWeapon, QI (F (OFS_RETURN))); // (weaponident: a new record)
	// xOrigin, randomVec(180),
	t0 = F (OFS_RETURN);
	// LegacyThrowVelocity(xWeapon, throwVel), LegacyThrowSpin(throwVel, randomVec(20)),
	v0 = qc::randomVec (180.0f);
	v1 = qc::LegacyThrowVelocity (xWeapon, throwVel);
	QSETV (OFS_RETURN, qc::randomVec (20.0f));
	QSETV (OFS_RETURN, qc::LegacyThrowSpin (throwVel, QV (OFS_RETURN)));
	// WeaponIdToThrowDamage(xWeapon)
	v2 = QV (OFS_RETURN);
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (xWeapon);
	// );
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = F (OFS_RETURN);
	QCALL (qc::CreateThrownWeapon, thrower, xWeapon, 0.0f, t0, xOrigin, v0, v1, v2);
	// }
}

// vr_wpnholster.qc:825
Ent VR_DeathDropOf (Ent thrower, float xWeapon, float xFlags, Ent xInst, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDropOf);
	float t1;
	glm::vec3 throwVel, v0, v1, v2;
	// if(xWeapon == WID_FIST)
	if (xWeapon == 0.0f)
	{
		// return world;
		return G->world;
	}
	// if(xHand)
	if (xHand != 0.0f)
	{
		// xFlags = xFlags - (xFlags & QVR_WPNFLAG_FOREGRIP_CARRIED); // a hand's state, not the weapon's (as a hand's throw)
		xFlags = xFlags - (float)((int)xFlags & (int)G->VR_ATT_DAGGER_);
		// xFlags = xFlags - (xFlags & QVR_WPNFLAG_SAW_STATE);
		xFlags = xFlags - (float)((int)xFlags & (int)G->IID_EMPATHY_SHIELDS_);
	}
	// xInst = WeaponInst_Ensure(thrower, xInst, xWeapon, WeaponIdToBaseClipSize(xWeapon));
	xInst = qc::WeaponInst_Ensure (thrower, xInst, xWeapon, qc::WeaponIdToBaseClipSize (xWeapon));
	// vector throwVel = randomVec(0.9);
	throwVel = qc::randomVec (0.899999976f);
	// throwVel_z = 1.1 + random() * 1.1;
	t1 = qbi::random () * 1.10000002f;
	throwVel.z = 1.10000002f + t1;
	// return CreateThrownWeapon(thrower, xWeapon, xFlags, xInst, thrower.origin, randomVec(180),
	// LegacyThrowVelocity(xWeapon, throwVel), LegacyThrowSpin(throwVel, randomVec(20)),
	v0 = qc::randomVec (180.0f);
	v1 = qc::LegacyThrowVelocity (xWeapon, throwVel);
	QSETV (OFS_RETURN, qc::randomVec (20.0f));
	QSETV (OFS_RETURN, qc::LegacyThrowSpin (throwVel, QV (OFS_RETURN)));
	// WeaponIdToThrowDamage(xWeapon)
	v2 = QV (OFS_RETURN);
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (xWeapon);
	// );
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = F (OFS_RETURN);
	return Ent (QCALLI (qc::CreateThrownWeapon, thrower, xWeapon, xFlags, xInst, E (thrower)->origin, v0, v1, v2));
}

// vr_wpnholster.qc:849
void VR_DeathDrops (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDrops);
	float hs, t1;
	int t0;
	// VR_DeathDropOf(p, p.weapon, p.weaponflags, p.weaponinst, TRUE);
	qc::VR_DeathDropOf (p, E (p)->weapon, E (p)->weaponflags, E (p)->weaponinst, G->TRUE_);
	// VR_DeathDropOf(p, p.weapon2, p.weaponflags2, p.weaponinst2, TRUE);
	qc::VR_DeathDropOf (p, E (p)->weapon2, E (p)->weaponflags2, E (p)->weaponinst2, G->TRUE_);
	// p.weaponinst = world;
	p.set (&qfields::weaponinst, G->world);
	// p.weaponinst2 = world;
	p.set (&qfields::weaponinst2, G->world);
	// float hs = QVR_HS_LEFT_SHOULDER_HOLSTER;
	hs = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// while(hs <= QVR_HS_RIGHT_UPPER_HOLSTER)
	for (;;)
	{
		frame.loop ();
		if (!(hs <= G->QVR_HS_RIGHT_UPPER_HOLSTER_))
			break;
		// if(hs != QVR_HS_HAND_SWITCH) // (not a holster)
		if (hs != G->AID_PLASMA_)
		{
			// VR_DeathDropOf(p, VR_Grapple_HolsterWeapon(p, hs), VR_Grapple_HolsterFlags(p, hs), VRGetEntHolsterWeaponInst(p, hs),
			t0 = QI (qc::VR_Grapple_HolsterWeapon (p, hs));
			t1 = qc::VR_Grapple_HolsterFlags (p, hs);
			I (OFS_RETURN) = qc::VRGetEntHolsterWeaponInst (p, hs).ofs ();
			// FALSE);
			qc::VR_DeathDropOf (p, QF (t0), t1, Ent (QI (F (OFS_RETURN))), G->cVR_OffHand);
			// VRSetEntHolsterWeaponInst(p, hs, world);
			qc::VRSetEntHolsterWeaponInst (p, hs, G->world);
		}
		// hs = hs + 1;
		hs = hs + 1.0f;
	}
	// }
	// }
}

// vr_wpnholster.qc:868
void CreateAmmoBoxWeaponDrop (Ent thrower, float xWeapon, glm::vec3 xOrigin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CreateAmmoBoxWeaponDrop);
	float t0;
	glm::vec3 throwVel, v0, v1, v2;
	// throwVel = randomVec(0.1);
	throwVel = qc::randomVec (0.100000001f);
	// throwVel_z = 0.2 + random() * 0.1;
	t0 = qbi::random () * 0.100000001f;
	throwVel.z = 0.200000003f + t0;
	// WeaponInst_Owned(thrower, xWeapon, WeaponInst_New(WeaponIdToBaseClipSize(xWeapon))) /* a new one, loaded (a player's: his variant) ./,
	I (OFS_RETURN) = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (xWeapon)).ofs ();
	I (OFS_RETURN) = qc::WeaponInst_OwnedNew (thrower.ofs (), xWeapon, QI (F (OFS_RETURN))); // (weaponident: a new record)
	// xOrigin, randomVec(180),
	t0 = F (OFS_RETURN);
	// LegacyThrowVelocity(xWeapon, throwVel), LegacyThrowSpin(throwVel, randomVec(20)),
	v0 = qc::randomVec (180.0f);
	v1 = qc::LegacyThrowVelocity (xWeapon, throwVel);
	QSETV (OFS_RETURN, qc::randomVec (20.0f));
	QSETV (OFS_RETURN, qc::LegacyThrowSpin (throwVel, QV (OFS_RETURN)));
	// WeaponIdToThrowDamage(xWeapon)
	v2 = QV (OFS_RETURN);
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (xWeapon);
	// );
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = F (OFS_RETURN);
	QCALL (qc::CreateThrownWeapon, thrower, xWeapon, 0.0f, t0, xOrigin, v0, v1, v2);
	// }
}

// vr_wpnholster.qc:885
float getWeaponMode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::getWeaponMode);
	// return cvar_hget(cvarh_vr_holster_mode);
	F (OFS_PARM0) = G->cvarh_vr_holster_mode;
	QCPP_BUILTIN (207269, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_wpnholster.qc:891
float VRAngleBetween (glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRAngleBetween);
	float t3;
	glm::vec3 c;
	// c_x = xA_y * xB_z - xA_z * xB_y;
	c.x = (xA.y * xB.z) - (xA.z * xB.y);
	// c_y = xA_z * xB_x - xA_x * xB_z;
	c.y = (xA.z * xB.x) - (xA.x * xB.z);
	// c_z = xA_x * xB_y - xA_y * xB_x;
	c.z = (xA.x * xB.y) - (xA.y * xB.x);
	// return atan2(vlen(c), xA * xB) * (180 / 3.14159265);
	F (OFS_RETURN) = qbi::vlen (c);
	t3 = bi::atan2 (F (OFS_RETURN), qdot (xA, xB)) * 57.2957764f;
	return t3;
}

// vr_wpnholster.qc:905
glm::vec3 VRThrowAssist (Ent xThrower, glm::vec3 xOrigin, glm::vec3 xVel, float xGravity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRThrowAssist);
	float speed, cone, full, range, flatSpeed, bestScore, bestAngle, a, score, x, y, g_, s, disc, theta, k, t0, t7, t8;
	int best, e;
	glm::vec3 dir, flatVel, bestPos, c, flat, d, flatD, aim, v0, v1;
	// if(!cvar_hget(cvarh_vr_throw_assist))
	t0 = qbi::cvar_hget (G->cvarh_vr_throw_assist);
	if (!QI (t0))
	{
		// return xVel;
		return xVel;
	}
	// float speed = vlen(xVel);
	speed = qbi::vlen (xVel);
	// if(speed < 1 || xGravity <= 0)
	if ((speed < 1.0f) || (xGravity <= 0.0f))
	{
		// return xVel;
		return xVel;
	}
	// vector dir = normalize(xVel);
	dir = qbi::normalize (xVel);
	// float cone = cvar_hget(cvarh_vr_throw_assist_cone);
	cone = qbi::cvar_hget (G->cvarh_vr_throw_assist_cone);
	// float full = cvar_hget(cvarh_vr_throw_assist_full);
	full = qbi::cvar_hget (G->cvarh_vr_throw_assist_full);
	// float range = cvar_hget(cvarh_vr_throw_assist_range);
	range = qbi::cvar_hget (G->cvarh_vr_throw_assist_range);
	// vector flatVel = xVel;
	flatVel = xVel;
	// flatVel_z = 0;
	flatVel.z = 0.0f;
	// float flatSpeed = vlen(flatVel);
	flatSpeed = qbi::vlen (flatVel);
	// if(flatSpeed < 1)
	if (flatSpeed < 1.0f)
	{
		// flatSpeed = 1;
		flatSpeed = 1.0f;
	}
	// entity best = world;
	best = G->world.ofs ();
	// float bestScore = 1000000;
	bestScore = 1000000.0f;
	// float bestAngle = 0;
	bestAngle = 0.0f;
	// vector bestPos = '0 0 0';
	bestPos = glm::vec3 (0.0f, 0.0f, 0.0f);
	// entity e = findradius(xOrigin, range);
	e = bi::findradius (xOrigin, range).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e != xThrower && e.takedamage && e.health > 0 && ((e.flags & FL_MONSTER) || e.solid == SOLID_BSP) &&
		t7 = E (e)->takedamage;
		t0 = (e != xThrower.ofs ()) && t7;
		if (QI (t0))
		{
			t7 = E (e)->health > 0.0f;
		}
		t0 = t0 && t7;
		if (QI (t0))
		{
			t7 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
			t8 = t7 != 0.0f;
			if (!QI (t8))
			{
				t8 = E (e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			t7 = t7 || t8;
		}
		t0 = t0 && t7;
		if (QI (t0))
		{
			// e.classname != "player")
			t7 = QCPP_SNE (E (e)->classname, qstr::player);
		}
		if (t0 && t7)
		{
			// vector c = (e.absmin + e.absmax) * 0.5;
			c = (E (e)->absmin + E (e)->absmax) * 0.5f;
			// vector flat = c - xOrigin;
			flat = c - xOrigin;
			// flat_z = 0;
			flat.z = 0.0f;
			// c = c + e.velocity * (vlen(flat) / flatSpeed);
			v0 = E (e)->velocity;
			t0 = qbi::vlen (flat) / flatSpeed;
			c = c + (v0 * t0);
			// float a = VRAngleBetween(dir, normalize(c - xOrigin));
			a = qc::VRAngleBetween (dir, qbi::normalize (c - xOrigin));
			// if(a <= cone)
			if (a <= cone)
			{
				// traceline(xOrigin, c, TRUE, xThrower);
				bi::traceline (xOrigin, c, G->TRUE_, xThrower);
				// if(trace_fraction == 1 || trace_ent == e)
				if ((G->trace_fraction == 1.0f) || (G->trace_ent.ofs () == e))
				{
					// float score = a / cone + 0.2 * vlen(c - xOrigin) / range;
					t0 = a / cone;
					t7 = 0.200000003f * qbi::vlen (c - xOrigin);
					score = t0 + (t7 / range);
					// if(score < bestScore)
					if (score < bestScore)
					{
						// bestScore = score;
						bestScore = score;
						// best = e;
						best = e;
						// bestAngle = a;
						bestAngle = a;
						// bestPos = c;
						bestPos = c;
					}
					// e = e.chain;
				}
			}
		}
		e = E (e)->chain.ofs ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// return xVel;
		return xVel;
	}
	// vector d = bestPos - xOrigin;
	d = bestPos - xOrigin;
	// vector flatD = d;
	flatD = d;
	// flatD_z = 0;
	flatD.z = 0.0f;
	// float x = vlen(flatD);
	x = qbi::vlen (flatD);
	// float y = d_z;
	y = d.z;
	// float g = xGravity;
	g_ = xGravity;
	// float s = speed;
	s = speed;
	// float disc = s * s * s * s - g * (g * x * x + 2 * y * s * s);
	disc = (((s * s) * s) * s) - (g_ * (((g_ * x) * x) + (((2.0f * y) * s) * s)));
	// if(disc < 0)
	if (disc < 0.0f)
	{
		// s = speed * (1 + cvar_hget(cvarh_vr_throw_assist_speed));
		t0 = 1.0f + qbi::cvar_hget (G->cvarh_vr_throw_assist_speed);
		s = speed * t0;
		// disc = s * s * s * s - g * (g * x * x + 2 * y * s * s);
		disc = (((s * s) * s) * s) - (g_ * (((g_ * x) * x) + (((2.0f * y) * s) * s)));
	}
	// if(disc >= 0 && x > 1)
	if ((disc >= 0.0f) && (x > 1.0f))
	{
		// float theta = atan2(s * s - sqrt(disc), g * x);
		t0 = s * s;
		t0 = t0 - qbi::sqrt (disc);
		theta = bi::atan2 (t0, g_ * x);
		// aim = normalize(flatD) * cos(theta) + '0 0 1' * sin(theta);
		v0 = qbi::normalize (flatD);
		v0 = v0 * qbi::cos (theta);
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::sin (theta);
		aim = v0 + v1;
		// else
		// s = speed;
	}
	else
	{
		s = speed;
		// aim = normalize(flatD) * (flatSpeed / speed);
		aim = qbi::normalize (flatD) * (flatSpeed / speed);
		// aim_z = dir_z;
		aim.z = dir.z;
		// aim = normalize(aim);
		aim = qbi::normalize (aim);
		// float k = cvar_hget(cvarh_vr_throw_assist_strength);
	}
	k = qbi::cvar_hget (G->cvarh_vr_throw_assist_strength);
	// if(bestAngle > full && cone > full)
	if ((bestAngle > full) && (cone > full))
	{
		// k = k * (cone - bestAngle) / (cone - full);
		k = (k * (cone - bestAngle)) / (cone - full);
	}
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// particle2(bestPos, '0 0 0', QVR_PARTICLE_PRESET_GUNPICKUP, 8);
		bi::particle2 (bestPos, glm::vec3 (0.0f, 0.0f, 0.0f), G->FL_CLIENT_, 8.0f);
	}
	// return normalize(dir * (1 - k) + aim * k) * (speed + (s - speed) * k);
	return qbi::normalize ((dir * (1.0f - k)) + (aim * k)) * (speed + ((s - speed) * k));
}

// vr_wpnholster.qc:1023
glm::vec3 VRThrowSpinCapped (glm::vec3 xAVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRThrowSpinCapped);
	float rate, spinMax;
	// float rate = vlen(xAVel);
	rate = qbi::vlen (xAVel);
	// float spinMax = cvar_hget(cvarh_vr_throw_spin_max);
	spinMax = qbi::cvar_hget (G->cvarh_vr_throw_spin_max);
	// if(rate > spinMax && rate > 0)
	if ((rate > spinMax) && (rate > 0.0f))
	{
		// return xAVel * (spinMax / rate);
		return xAVel * (spinMax / rate);
	}
	// return xAVel;
	return xAVel;
}

// vr_wpnholster.qc:1038
glm::vec3 VR_Throw_WeaponVel (float xWeapon, float xWeaponFlags, glm::vec3 xVel, glm::vec3 xFlick, float xHands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_WeaponVel);
	float weight, throwMass, t0;
	glm::vec3 v0;
	// float weight = 1 + (WeaponIdToThrowMult(xWeapon) - 1) * cvar_hget(cvarh_vr_throw_weight_influence);
	t0 = qc::WeaponIdToThrowMult (xWeapon) - 1.0f;
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_throw_weight_influence);
	weight = 1.0f + t0;
	// float throwMass = weaponvalue(WeaponIdToModel(xWeapon, xWeaponFlags), "w_mass");
	throwMass = bi::weaponvalue (Str (QI (qc::WeaponIdToModel (xWeapon, xWeaponFlags).bits ())), qstr::w_mass);
	// return throwvelocity(xVel, xFlick, throwMass, xHands) * VRMetersToUnits() * weight *
	v0 = bi::throwvelocity (xVel, xFlick, throwMass, xHands);
	v0 = v0 * qc::VRMetersToUnits ();
	v0 = v0 * weight;
	// cvar_hget(cvarh_vr_weapon_throw_velocity_mult);
	v0 = v0 * qbi::cvar_hget (G->cvarh_vr_weapon_throw_velocity_mult);
	return v0;
}

// vr_wpnholster.qc:1052
void DropWeaponInHandScaled (Ent self, Ent ent, float xHand, float xWeapon, float xWeaponFlags, float xVelScale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DropWeaponInHandScaled);
	float twoHThrowVelMult, throwHands, throwMass, throwGravity, age, sawRuns, gravityScale, spinRate, spinCos, ternary,
	    spinOff, t4, t5, t9, t13, t17, t18, t19, t26;
	int inst, thrown;
	glm::vec3 throwVel, throwFlick, asThrown, throwVelUnits, handNow, origin, throwRot, revAt, carriedAt, v4, v10, v27, v30;
	// if(VRIsHandWeaponless(ent, xHand))
	t5 = E (ent)->weapon2 * (xHand == G->cVR_OffHand);
	if ((((E (ent)->weapon * (xHand != G->cVR_OffHand)) + t5) == 0.0f) != 0.0f)
	{
		// return;
		return;
	}
	// entity inst = VRGetEntWeaponInst(ent, xHand);
	inst = qc::VRGetEntWeaponInst (ent, xHand).ofs ();
	// float throwHands = 1;
	throwHands = 1.0f;
	// if(self.last_2h_time > 0 && time - self.last_2h_time < 1)
	if (self->last_2h_time > 0.0f && (G->time - self->last_2h_time) < 1.0f)
	{
		// dprint(sprintf("throw: a weapon held in both hands until %.3f s ago\n", time - self.last_2h_time));
		bi::dprint (bi::sprintf (qstr::throw_a_weapon_held_in_both, G->time - self->last_2h_time));
	}
	// if(VR_Throw_2hRecent(self.last_2h_time)) // (its foregrip let go of within vr_throw_2h_window: vr_carry.qc)
	t4 = qc::VR_Throw_2hRecent (self->last_2h_time) != 0.0f;
	if (QI (t4))
	{
		// twoHThrowVelMult = cvar_hget(cvarh_vr_2h_throw_velocity_mult);
		twoHThrowVelMult = qbi::cvar_hget (G->cvarh_vr_2h_throw_velocity_mult);
		// throwVel = VRGetHandThrowVel(xHand) + VRGetHandThrowVel(VRGetOtherHand(xHand));
		v4 = (self->handthrowvel * float (xHand != G->cVR_OffHand)) +
		     (self->offhandthrowvel * float (xHand == G->cVR_OffHand));
		t9 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		throwVel = v4 + ((self->handthrowvel * float (t9 != G->cVR_OffHand)) +
		                 (self->offhandthrowvel * float (t9 == G->cVR_OffHand)));
		// throwVel /= 2.0;
		throwVel = throwVel * 0.5f;
		// throwVel *= twoHThrowVelMult;
		throwVel = throwVel * twoHThrowVelMult;
		// throwFlick = (VRGetHandThrowFlick(xHand) + VRGetHandThrowFlick(VRGetOtherHand(xHand))) * 0.5 * twoHThrowVelMult;
		v10 = (self->handthrowflick * float (xHand != G->cVR_OffHand)) +
		      (self->offhandthrowflick * float (xHand == G->cVR_OffHand));
		t13 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		throwFlick = ((v10 + ((self->handthrowflick * float (t13 != G->cVR_OffHand)) +
		                      (self->offhandthrowflick * float (t13 == G->cVR_OffHand)))) *
		              0.5f) *
		             twoHThrowVelMult;
		// throwHands = 2;
		throwHands = 2.0f;
		// else
		// twoHThrowVelMult = 1.0;
	}
	else
	{
		twoHThrowVelMult = 1.0f;
		// throwVel = VRGetHandThrowVel(xHand);
		throwVel = (self->handthrowvel * float (xHand != G->cVR_OffHand)) +
		           (self->offhandthrowvel * float (xHand == G->cVR_OffHand));
		// throwFlick = VRGetHandThrowFlick(xHand);
		throwFlick = (self->handthrowflick * float (xHand != G->cVR_OffHand)) +
		             (self->offhandthrowflick * float (xHand == G->cVR_OffHand));
		// wpnstate2: not let go of now (a swap, a disarm, a scripted drop): the hand's own motion, not its last release's
		if (qc::VR_Throw_Stale (self, xHand) != 0.0f)
		{
			throwVel = xHand != G->cVR_OffHand ? self->handvel : self->offhandvel;
			throwFlick = glm::vec3 (0.0f);
		}
		// float throwMass = weaponvalue(WeaponIdToModel(xWeapon, xWeaponFlags), "w_mass");
	}
	throwMass = bi::weaponvalue (Str (QI (qc::WeaponIdToModel (xWeapon, xWeaponFlags).bits ())), qstr::w_mass);
	// vector asThrown = VR_Throw_WeaponVel(xWeapon, xWeaponFlags, throwVel, throwFlick, throwHands);
	asThrown = qc::VR_Throw_WeaponVel (xWeapon, xWeaponFlags, throwVel, throwFlick, throwHands);
	// vector throwVelUnits = asThrown * xVelScale;
	throwVelUnits = asThrown * xVelScale;
	// float throwGravity = VR_Throw_Gravity();
	throwGravity = qc::VR_Throw_Gravity ();
	// vector handNow = VRGetHandPos(xHand);
	handNow = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
	// vector origin = VR_Throw_BackProject(ent, xHand, handNow, handNow, throwVelUnits, '0 0 0', '0 0 0', throwGravity);
	origin = qc::VR_Throw_BackProject (self,
	                                   ent,
	                                   xHand,
	                                   handNow,
	                                   handNow,
	                                   throwVelUnits,
	                                   glm::vec3 (0.0f, 0.0f, 0.0f),
	                                   glm::vec3 (0.0f, 0.0f, 0.0f),
	                                   throwGravity);
	// throwVelUnits = vr_throw_vel;
	throwVelUnits = G->vr_throw_vel;
	// float age = vr_throw_age;
	age = G->vr_throw_age;
	// vector throwRot = VRGetHandRot(xHand);
	throwRot = (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand));
	// if((xWeaponFlags & QVR_WPNFLAG_REVGRIP) && !(xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED))
	t17 = (float)((int)xWeaponFlags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	t18 = t17 != 0.0f;
	if (QI (t18))
	{
		t18 = !(float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
	}
	if (t17 && t18)
	{
		// vector revAt = origin + weapondrawnpose(ent, xHand, 50);
		revAt = origin + bi::weapondrawnpose (ent, xHand, 50.0f);
		// traceline(origin, revAt, TRUE, ent); // never inside a wall
		bi::traceline (origin, revAt, G->TRUE_, ent);
		// origin = trace_endpos;
		origin = G->trace_endpos;
		// throwRot = weapondrawnpose(ent, xHand, 49);
		throwRot = bi::weapondrawnpose (ent, xHand, 49.0f);
		// dprint(sprintf("thrown: held reversed, angles %v (the hand's %v)\n", throwRot, VRGetHandRot(xHand)));
		bi::dprint (bi::sprintf (qstr::thrown_held_reversed_angles_v_the,
		                         throwRot,
		                         (self->handrot * float (xHand != G->cVR_OffHand)) +
		                             (self->offhandrot * float (xHand == G->cVR_OffHand))));
	}
	// if((xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED) && weapondrawnpose(ent, xHand, 2) != '0 0 0')
	t18 = (float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
	t19 = t18 != 0.0f;
	if (QI (t19))
	{
		t19 = qvne (bi::weapondrawnpose (ent, xHand, 2.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (t18 && t19)
	{
		// vector carriedAt = origin + (weapondrawnpose(ent, xHand, 0) - handNow);
		v27 = bi::weapondrawnpose (ent, xHand, 0.0f) - handNow;
		carriedAt = origin + v27;
		// traceline(origin, carriedAt, TRUE, ent); // never inside a wall
		bi::traceline (origin, carriedAt, G->TRUE_, ent);
		// origin = trace_endpos;
		origin = G->trace_endpos;
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// origin = origin - normalize(carriedAt - handNow) * 2;
			v27 = qbi::normalize (carriedAt - handNow) * 2.0f;
			origin = origin - v27;
		}
		// throwRot = weapondrawnpose(ent, xHand, 1);
		throwRot = bi::weapondrawnpose (ent, xHand, 1.0f);
		// dprint(sprintf("thrown: carried off its handle, from %v (the hand at %v), angles %v\n", origin, handNow, throwRot));
		bi::dprint (bi::sprintf (qstr::thrown_carried_off_its_handle_from, origin, handNow, throwRot));
	}
	// if(xVelScale == 1)
	if (xVelScale == 1.0f)
	{
		// throwVelUnits = VRThrowAssist(ent, origin, throwVelUnits, throwGravity);
		throwVelUnits = qc::VRThrowAssist (ent, origin, throwVelUnits, throwGravity);
	}
	// float sawRuns = xWeapon == WID_CHAINSAW && (xWeaponFlags & QVR_WPNFLAG_SAW_RUNNING) && inst.wi_clip > 0 &&
	t19 = (float)((int)xWeaponFlags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t18 = (xWeapon == 14.0f) && t19;
	if (QI (t18))
	{
		t19 = E (inst)->wi_clip > 0.0f;
	}
	t18 = t18 && t19;
	if (QI (t18))
	{
		// cvar_hget(cvarh_vr_chainsaw_drop_run) > 0;
		t19 = qbi::cvar_hget (G->cvarh_vr_chainsaw_drop_run) > 0.0f;
	}
	sawRuns = t18 && t19;
	// xWeaponFlags = xWeaponFlags - (xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED); // a hand's state, not the weapon's
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
	// xWeaponFlags = xWeaponFlags - (xWeaponFlags & QVR_WPNFLAG_SAW_STATE); // (the hand's chainsaw's engine stops)
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)G->IID_EMPATHY_SHIELDS_);
	// if(xWeapon == WID_LIGHTNING)
	if (xWeapon == 11.0f)
	{
		// sound(ent, VRGetGunChannel(xHand), "misc/null.wav", 1, ATTN_NORM);
		qc::sound (ent,
		           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		           qstr::misc_null_wav,
		           1.0f,
		           G->TRUE_);
	}
	// WeaponIdToThrowDamage(xWeapon));
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (xWeapon);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->TRUE_;
	F (54605) = F (OFS_RETURN);
	thrown = QCALLI (qc::CreateThrownWeapon,
	                 ent,
	                 xWeapon,
	                 xWeaponFlags,
	                 inst,
	                 origin,
	                 throwRot,
	                 throwVelUnits,
	                 glm::vec3 (0.0f, 0.0f, 0.0f));
	// vr_wpn_dropped = thrown;
	G->vr_wpn_dropped = Ent (thrown);
	// if(thrown != world)
	if (thrown != G->world.ofs ())
	{
		// if(ent.flags & FL_CLIENT)
		if ((float)((int)E (ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// thrown.vr_wpn_from = ent; // (taken back: a regrip, not a pickup: wpnthrow_handtouch_impl)
			Ent (thrown).set (&qfields::vr_wpn_from, ent);
		}
		// if(sawRuns)
		if (sawRuns != 0.0f)
		{
			// VR_Saw_PropRuns(thrown);
			qc::VR_Saw_PropRuns (Ent (thrown));
		}
		// thrown.throwdmgspeed = VR_Throw_DmgSpeed();
		Ent (thrown).set (&qfields::throwdmgspeed, qc::VR_Throw_DmgSpeed ());
		// float gravityScale = VR_Throw_GravityScale();
		gravityScale = qc::VR_Throw_GravityScale ();
		// if(gravityScale)
		if (gravityScale != 0.0f)
		{
			// thrown.gravity = gravityScale;
			Ent (thrown).set (&qfields::gravity, gravityScale);
		}
		// if(throwHands == 2 && xVelScale == 1)
		if ((throwHands == 2.0f) && (xVelScale == 1.0f))
		{
			// thrown.vr_throw_2h = 1; // (its hits hurt vr_throw_2h_damage times more: VR_Thrown_Damage)
			Ent (thrown).set (&qfields::vr_throw_2h, 1.0f);
			// VR_Throw_TwoHanded(ent, thrown); // (neither hand strikes in its follow-through)
			qc::VR_Throw_TwoHanded (ent, Ent (thrown));
		}
		// thrown.vr_rigid = 1;
		Ent (thrown).set (&qfields::vr_rigid, 1.0f);
		// thrown.vr_spin = VR_Throw_Spin(VRThrowSpinCapped(VRGetHandAVel(xHand)), throwMass, throwHands) * xVelScale;
		v30 = qc::VR_Throw_Spin (qc::VRThrowSpinCapped ((self->handavel * float (xHand != G->cVR_OffHand)) +
		                                                (self->offhandavel * float (xHand == G->cVR_OffHand))),
		                         throwMass,
		                         throwHands) *
		      xVelScale;
		Ent (thrown).set (&qfields::vr_spin, v30);
		// thrown.velocity, thrown.gravity, thrown.vr_spin, age, VRGetHandThrowAge(xHand), xVelScale, asThrown));
		bi::dprint (bi::sprintf (qstr::thrown_velocity_v_gravity_2f_spin,
		                         E (thrown)->velocity,
		                         E (thrown)->gravity,
		                         E (thrown)->vr_spin,
		                         age,
		                         (self->handthrowage * (xHand != G->cVR_OffHand)) +
		                             (self->offhandthrowage * (xHand == G->cVR_OffHand)),
		                         xVelScale,
		                         asThrown));
		// makevectors(VRGetHandRot(xHand));
		bi::makevectors (
		    (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand)));
		// float spinRate = vlen(thrown.vr_spin);
		spinRate = qbi::vlen (E (thrown)->vr_spin);
		// float spinCos = spinRate > 0.01 ? max(-1, min(1, normalize(thrown.vr_spin) * -v_right)) : 1;
		if (spinRate > 0.00999999978f)
		{
			t26 = qbi::max_ (-1.0f,
			                 qbi::min_ (1.0f,
			                            qdot (qbi::normalize (E (thrown)->vr_spin),
			                                  glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right)));
			ternary = t26;
		}
		else
		{
			ternary = 1.0f;
		}
		spinCos = ternary;
		// float spinOff = atan2(sqrt(1 - spinCos * spinCos), spinCos) * 57.29578;
		spinOff = bi::atan2 (qbi::sqrt (1.0f - (spinCos * spinCos)), spinCos) * 57.2957802f;
		// VRGetHandRot(xHand), thrown.angles));
		bi::dprint (bi::sprintf (qstr::thrown_spin_2f_rad_s_1f,
		                         spinRate,
		                         spinOff,
		                         (self->handrot * float (xHand != G->cVR_OffHand)) +
		                             (self->offhandrot * float (xHand == G->cVR_OffHand)),
		                         E (thrown)->angles));
	}
	// VR_SoundVaried(ent, VRGetHandChannel(xHand), "knight/sword2.wav", 0.7, ATTN_NORM);
	qc::VR_SoundVaried (ent,
	                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                    qstr::knight_sword2_wav,
	                    0.699999988f,
	                    G->TRUE_);
	// VRSetHandEmpty(ent, xHand);
	qc::VRSetHandEmpty (ent, xHand);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
	// }
}

// vr_wpnholster.qc:1200
void DropWeaponInHand (Ent self, Ent ent, float xHand, float xWeapon, float xWeaponFlags)
{
	const FnFrame frame (fnum::DropWeaponInHand);
	// DropWeaponInHandScaled(ent, xHand, xWeapon, xWeaponFlags, 1);
	qc::DropWeaponInHandScaled (self, ent, xHand, xWeapon, xWeaponFlags, 1.0f);
	// }
}

// vr_wpnholster.qc:1207
void VRPutWeaponInHolster (Ent self, Ent entPlayer, float xHand, float xHotspot, float xWeapon, float xWeaponFlags, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRPutWeaponInHolster);
	// VR_SoundVaried(entPlayer, VRGetHandChannel(xHand), "weapons/holster1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (entPlayer,
	                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                    qstr::weapons_holster1_wav,
	                    1.0f,
	                    G->TRUE_);
	// xWeaponFlags = xWeaponFlags - (xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED); // a hand's state, not the weapon's
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
	// xWeaponFlags = xWeaponFlags - (xWeaponFlags & QVR_WPNFLAG_SAW_STATE); // a chainsaw's engine stops
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)G->IID_EMPATHY_SHIELDS_);
	// setHolsterWeapon(xHotspot, xWeapon);
	qc::setHolsterWeapon (self, xHotspot, xWeapon);
	// setHolsterWeaponModel(xHotspot, AD_WeaponModel(xWeapon, xWeaponFlags, xInst)); // (AD support: an upgraded one's own)
	qc::setHolsterWeaponModel (self, xHotspot, Str (QI (qc::AD_WeaponModel (xWeapon, xWeaponFlags, xInst).bits ())));
	// setHolsterWeaponFlags(xHotspot, xWeaponFlags);
	qc::setHolsterWeaponFlags (self, xHotspot, xWeaponFlags);
	// VRSetEntHolsterWeaponInst(self, xHotspot, xInst);
	qc::VRSetEntHolsterWeaponInst (self, xHotspot, xInst);
	// }
}

// vr_wpnholster.qc:1221
void VRReloadWeapon (Ent entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRReloadWeapon);
	float clip, ammoId, missingAmmo, remainingAmmo, clampedMissingAmmo, ternary, t3, t4;
	// float clip = VRGetEntWeaponClip(entPlayer, xHand);
	clip = qc::VRGetEntWeaponClip (entPlayer, xHand);
	// VRGunHaptic(xHand, 0.25, 70, 1.0);
	qc::VRGunHaptic (game::self (), xHand, 0.25f, 70.0f, 1.0f);
	// VR_SoundVaried(entPlayer, VRGetHandChannel(xHand), "reload1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (entPlayer,
	                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                    qstr::reload1_wav,
	                    1.0f,
	                    G->TRUE_);
	// float ammoId = WeaponIdToAmmoId(xWeapon, xWeaponFlags);
	ammoId = qc::WeaponIdToAmmoId (xWeapon, xWeaponFlags);
	// float missingAmmo = VR_ClipSizeIn(entPlayer, xHand) - clip;
	missingAmmo = qc::VR_ClipSizeIn (entPlayer, xHand) - clip;
	// float remainingAmmo = VR_AmmoUtil_GetAmmoCountByAmmoId(entPlayer, ammoId);
	remainingAmmo = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (entPlayer, ammoId);
	// float clampedMissingAmmo = clamp(missingAmmo, 0, remainingAmmo);
	clampedMissingAmmo = qc::clamp (missingAmmo, 0.0f, remainingAmmo);
	// delAmmoAndUpdateCounter(xHand, ammoId, clampedMissingAmmo);
	qc::delAmmoAndUpdateCounter (game::self (), xHand, ammoId, clampedMissingAmmo);
	// VRSetEntWeaponClip(entPlayer, xHand, clip + clampedMissingAmmo);
	qc::VRSetEntWeaponClip (entPlayer, xHand, clip + clampedMissingAmmo);
	// if(xWeapon == WID_SUPER_SHOTGUN && missingAmmo > 0 && !AD_WidowmakerIn(entPlayer, xHand) && // (the Widowmaker's go as it fires)
	t4 = missingAmmo > 0.0f;
	t3 = (xWeapon == 5.0f) && t4;
	if (QI (t3))
	{
		t4 = !qc::AD_WidowmakerIn (game::self (), entPlayer, xHand);
	}
	t3 = t3 && t4;
	if (QI (t3))
	{
		// !VR_FlatReload_SsgBreaks(entPlayer, xHand))
		t4 = !qc::VR_FlatReload_SsgBreaks (game::self (), entPlayer, xHand);
	}
	if (t3 && t4)
	{
		// entity oself = self;
		// self = entPlayer;
		const SelfScope selfScope (entPlayer);
		// ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, clamp(missingAmmo, 1, 2), 0,
		// VR_HandGrabUtil_IsHandReloadFlicking(entPlayer, xHand) ? QVR_EJECT_FLICK : 0);
		t3 = qc::clamp (missingAmmo, 1.0f, 2.0f);
		if ((((!(!(float)((int)E (entPlayer)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))) *
		      (xHand != G->cVR_OffHand)) +
		     ((!(!(float)((int)E (entPlayer)->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_))) *
		      (xHand == G->cVR_OffHand))) != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = 0.0f;
		}
		bi::ejectcasings (xHand, G->cVR_OffHand, t3, 0.0f, ternary);
		// self = oself;
	}
	// }
}

// vr_wpnholster.qc:1249
void VRUnloadWeapon (Ent self, Ent entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRUnloadWeapon);
	float clip, ammoId;
	// float clip = VRGetEntWeaponClip(entPlayer, xHand);
	clip = qc::VRGetEntWeaponClip (entPlayer, xHand);
	// VRGunHaptic(xHand, 0.25, 70, 1.0);
	qc::VRGunHaptic (self, xHand, 0.25f, 70.0f, 1.0f);
	// VR_SoundVaried(entPlayer, VRGetHandChannel(xHand), "reload1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (entPlayer,
	                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                    qstr::reload1_wav,
	                    1.0f,
	                    G->TRUE_);
	// float ammoId = WeaponIdToAmmoId(xWeapon, xWeaponFlags);
	ammoId = qc::WeaponIdToAmmoId (xWeapon, xWeaponFlags);
	// addAmmoAndUpdateCounter(xHand, ammoId, clip);
	qc::addAmmoAndUpdateCounter (self, xHand, ammoId, clip);
	// VRSetEntWeaponClip(entPlayer, xHand, 0);
	qc::VRSetEntWeaponClip (entPlayer, xHand, 0.0f);
	// }
}

// vr_wpnholster.qc:1268
void VRTryReloadWeapon (Ent entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRTryReloadWeapon);
	float t0, t1;
	bool t2;
	// if(VR_FlatPlay(entPlayer) && !vr_flatreload_go)
	t0 = qc::VR_FlatPlay (entPlayer);
	if (t0 && (!G->vr_flatreload_go))
	{
		// return;
		return;
	}
	// if(VRIsWeaponReloadingEnabledFor(entPlayer, xHand) &&
	t0 = qc::VRIsWeaponReloadingEnabledFor (game::self (), entPlayer, xHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		// (VR_FlatPlay(entPlayer) || !VR_Reload_ManualForInst(xWeapon, VRGetEntWeaponInst(entPlayer, xHand))) &&
		t1 = qc::VR_FlatPlay (entPlayer);
		t2 = t1 != 0.0f;
		if (!t2)
		{
			I (OFS_RETURN) = qc::VRGetEntWeaponInst (entPlayer, xHand).ofs ();
			t2 = !qc::VR_Reload_ManualForInst (game::self (), xWeapon, Ent (QI (F (OFS_RETURN))));
		}
		t1 = t1 || t2;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (VRGetEntWeaponClip(entPlayer, xHand) < VR_ClipSizeIn(entPlayer, xHand)) &&
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (entPlayer, xHand);
		t1 = F (OFS_RETURN);
		t1 = t1 < qc::VR_ClipSizeIn (entPlayer, xHand);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// PlayerHasAmmoForWeapon(entPlayer, xWeapon, xWeaponFlags))
		F (OFS_RETURN) = qc::PlayerHasAmmoForWeapon (entPlayer, xWeapon, xWeaponFlags);
	}
	if (t0 && F (OFS_RETURN))
	{
		// VRReloadWeapon(entPlayer, xHand, xWeapon, xWeaponFlags);
		qc::VRReloadWeapon (entPlayer, xHand, xWeapon, xWeaponFlags);
	}
	// }
}

// vr_wpnholster.qc:1284
void VRTryUnloadWeapon (Ent self, Ent entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	const FnFrame frame (fnum::VRTryUnloadWeapon);
	float t0;
	bool t1;
	// if(VRIsWeaponReloadingEnabledFor(entPlayer, xHand) && VRGetEntWeaponClip(entPlayer, xHand) > 0)
	t0 = qc::VRIsWeaponReloadingEnabledFor (self, entPlayer, xHand);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = qc::VRGetEntWeaponClip (entPlayer, xHand) > 0.0f;
	}
	if (t0 && t1)
	{
		// VRUnloadWeapon(entPlayer, xHand, xWeapon, xWeaponFlags);
		qc::VRUnloadWeapon (self, entPlayer, xHand, xWeapon, xWeaponFlags);
	}
	// }
}

// vr_wpnholster.qc:1293
float VRWeaponLoadProtected (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLoadProtected);
	float t0;
	int restored, ternary;
	bool t1;
	// entity restored = VR_HAND_FIELD(ent, xHand, vr_weapon_load_main, vr_weapon_load_off);
	if (xHand == G->TRUE_)
	{
		ternary = E (ent)->vr_weapon_load_main.ofs ();
	}
	else
	{
		ternary = E (ent)->vr_weapon_load_off.ofs ();
	}
	restored = ternary;
	// return time < ent.vr_weapon_load_until && restored != world && restored == VRGetEntWeaponInst(ent, xHand);
	t1 = restored != G->world.ofs ();
	t0 = (G->time < E (ent)->vr_weapon_load_until) && t1;
	if (QI (t0))
	{
		t1 = restored == qc::VRGetEntWeaponInst (ent, xHand).ofs ();
	}
	return t0 && t1;
}

// vr_wpnholster.qc:1302
float VRWeaponGivenHeld (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponGivenHeld);
	float t0;
	int given, ternary;
	// entity given = VR_HAND_FIELD(ent, xHand, vr_weapon_given_main, vr_weapon_given_off);
	if (xHand == G->TRUE_)
	{
		ternary = E (ent)->vr_weapon_given_main.ofs ();
	}
	else
	{
		ternary = E (ent)->vr_weapon_given_off.ofs ();
	}
	given = ternary;
	// if(given == world)
	if (given == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// if(given != VRGetEntWeaponInst(ent, xHand) || VR_HandGrabUtil_IsHandGrabbing(ent, xHand))
	if (given != qc::VRGetEntWeaponInst (ent, xHand).ofs () ||
	    ((!(!(float)((int)E (ent)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) +
	        ((!(!(float)((int)E (ent)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand)))
	{
		// if(xHand == cVR_MainHand)
		if (xHand == G->TRUE_)
		{
			// ent.vr_weapon_given_main = world;
			ent.set (&qfields::vr_weapon_given_main, G->world);
			// return FALSE;
			return 0.0f;
		}
		// ent.vr_weapon_given_off = world;
		ent.set (&qfields::vr_weapon_given_off, G->world);
		// return FALSE;
		return 0.0f;
	}
	// return clientpref(ent, cvarh_vr_weapon_grip_mode) != 1 && !vr_grip_sticky_test;
	t0 = bi::clientpref (ent, G->cvarh_vr_weapon_grip_mode) != 1.0f;
	return t0 && (!G->vr_grip_sticky_test);
}

// vr_wpnholster.qc:1326
void VR_Scene_HoldGiven (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_HoldGiven);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// p.vr_weapon_given_main = VRGetEntWeaponInst(p, cVR_MainHand);
		p.set (&qfields::vr_weapon_given_main, qc::VRGetEntWeaponInst (p, G->TRUE_));
		// }
		return;
	}
	// p.vr_weapon_given_off = VRGetEntWeaponInst(p, cVR_OffHand);
	p.set (&qfields::vr_weapon_given_off, qc::VRGetEntWeaponInst (p, G->cVR_OffHand));
	// }
}

// vr_wpnholster.qc:1341
float VRWeaponLetGo (Ent ent, float xHand, float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLetGo);
	float grabbing, bit, lastWeapon, t0, t4, t5, t7, t17;
	// if(VRWeaponLoadProtected(ent, xHand) || VRWeaponGivenHeld(ent, xHand))
	t0 = qc::VRWeaponLoadProtected (ent, xHand);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VRWeaponGivenHeld (ent, xHand);
	}
	if (t0 || F (OFS_RETURN))
	{
		// return FALSE;
		return 0.0f;
	}
	// float grabbing = VR_HandGrabUtil_IsHandGrabbing(ent, xHand);
	grabbing = ((!(!(float)((int)E (ent)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) +
	           ((!(!(float)((int)E (ent)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
	// if(clientpref(ent, cvarh_vr_weapon_grip_mode) != 1)
	t0 = bi::clientpref (ent, G->cvarh_vr_weapon_grip_mode) != 1.0f;
	if (QI (t0))
	{
		// return !grabbing;
		return !grabbing;
	}
	// float bit = 1;
	bit = 1.0f;
	// float lastWeapon = ent.stickyweaponoff;
	lastWeapon = E (ent)->stickyweaponoff;
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// bit = 2;
		bit = 2.0f;
		// lastWeapon = ent.stickyweaponmain;
		lastWeapon = E (ent)->stickyweaponmain;
		// ent.stickyweaponmain = xWeapon;
		ent.set (&qfields::stickyweaponmain, xWeapon);
		// else
		// ent.stickyweaponoff = xWeapon;
	}
	else
	{
		ent.set (&qfields::stickyweaponoff, xWeapon);
		// if(VRIsHandWeaponless(ent, xHand) || xWeapon != lastWeapon)
	}
	t7 = ((E (ent)->weapon * (xHand != G->cVR_OffHand)) + (E (ent)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	if (t7 || (xWeapon != lastWeapon))
	{
		// ent.stickyarmed &= ~bit;
		t4 = (float)((int)E (ent)->stickyarmed & (int)(-1.0f - bit));
		ent.set (&qfields::stickyarmed, t4);
		// ent.stickypending &= ~bit;
		t4 = (float)((int)E (ent)->stickypending & (int)(-1.0f - bit));
		ent.set (&qfields::stickypending, t4);
	}
	// if(grabbing)
	if (grabbing != 0.0f)
	{
		// ent.stickypending &= ~bit;
		t4 = (float)((int)E (ent)->stickypending & (int)(-1.0f - bit));
		t5 = QF (QCPP_ADDRESS (ent, fld::stickypending, 208320));
		QCPP_STOREP (QI (t5), QI (t4));
		// else
		// if(VR_HandGrabUtil_IsHandPrevGrabbing(ent, xHand) && (ent.stickyarmed & bit))
	}
	else
	{
		t17 = ((!(!(float)((int)E (ent)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))) *
		       (xHand != G->cVR_OffHand)) +
		      ((!(!(float)((int)E (ent)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))) * (xHand == G->cVR_OffHand));
		t4 = t17 != 0.0f;
		if (QI (t4))
		{
			t4 = (float)((int)E (ent)->stickyarmed & (int)bit);
		}
		if (t17 && t4)
		{
			// ent.stickypending |= bit;
			ent.set (&qfields::stickypending, (float)((int)E (ent)->stickypending | (int)bit));
		}
		// ent.stickyarmed |= bit;
		t5 = QF (QCPP_ADDRESS (ent, fld::stickyarmed, 208348));
		QCPP_STOREP (QI (t5), QI ((float)((int)E (ent)->stickyarmed | (int)bit)));
		// return !grabbing && (ent.stickypending & bit);
	}
	t4 = !grabbing;
	if (QI (t4))
	{
		t5 = (float)((int)E (ent)->stickypending & (int)bit);
	}
	return t4 && t5;
}

// vr_wpnholster.qc:1393
float VRLetGoDropsAt (float xHotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRLetGoDropsAt);
	float t0;
	// return xHotspot == QVR_HS_NONE ||
	// xHotspot == QVR_HS_OFFHAND_2H_GRAB ||
	t0 = (xHotspot == G->cVR_OffHand) || (xHotspot == G->TRUE_);
	// xHotspot == QVR_HS_MAINHAND_2H_GRAB ||
	t0 = t0 || (xHotspot == G->VR_ATT_DAGGER_);
	// xHotspot == QVR_HS_CARRIED_GRIP ||
	t0 = t0 || (xHotspot == G->MOVETYPE_BOUNCE_);
	// xHotspot == QVR_HS_GRENADE_POUCH ||
	t0 = t0 || (xHotspot == G->IID_WETSUIT_);
	// xHotspot == QVR_HS_AMMO_POUCH;
	return t0 || (xHotspot == G->IID_EMPATHY_SHIELDS_);
}

// vr_wpnholster.qc:1406
float VRWeaponLeavingHand (Ent self, Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLeavingHand);
	float t13 = F (77521); // (read before written on a path: the VM's slot)
	float t18 = F (81645); // (read before written on a path: the VM's slot)
	float bit, ternary, lastWeapon, ternary_77504, armedNow, hotspot, ternary_77507, t4, t7, t10, t14, t17;
	// if(VRIsHandWeaponless(ent, xHand) || VR_HandGrabUtil_IsHandGrabbing(ent, xHand) || VRWeaponLoadProtected(ent, xHand) ||
	t7 = ((E (ent)->weapon * (xHand != G->cVR_OffHand)) + (E (ent)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	if (!(t7 != 0.0f))
	{
		t13 = (float)((int)E (ent)->vrbits0 & (int)G->VR_ATT_DAGGER_);
		t18 = ((!(!(float)((int)E (ent)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) +
		      ((!(!t13)) * (xHand == G->cVR_OffHand));
	}
	t4 = (t7 || t18) || qc::VRWeaponLoadProtected (ent, xHand);
	if (!QI (t4))
	{
		// VRWeaponGivenHeld(ent, xHand))
		F (OFS_RETURN) = qc::VRWeaponGivenHeld (ent, xHand);
	}
	if (t4 || F (OFS_RETURN))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(clientpref(ent, cvarh_vr_weapon_grip_mode) == 1)
	t4 = bi::clientpref (ent, G->cvarh_vr_weapon_grip_mode) == 1.0f;
	if (QI (t4))
	{
		// float bit = xHand == cVR_MainHand ? 2 : 1;
		if (xHand == G->TRUE_)
		{
			ternary = 2.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		bit = ternary;
		// float lastWeapon = VR_HAND_FIELD(ent, xHand, stickyweaponmain, stickyweaponoff);
		if (xHand == G->TRUE_)
		{
			ternary_77504 = E (ent)->stickyweaponmain;
		}
		else
		{
			ternary_77504 = E (ent)->stickyweaponoff;
		}
		lastWeapon = ternary_77504;
		// float armedNow = VR_HandGrabUtil_IsHandPrevGrabbing(ent, xHand) && (ent.stickyarmed & bit) &&
		t10 = (!(!(float)((int)E (ent)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))) * (xHand != G->cVR_OffHand);
		t13 = !(float)((int)E (ent)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t17 = t10 + ((!t13) * (xHand == G->cVR_OffHand));
		t4 = t17 != 0.0f;
		if (QI (t4))
		{
			t4 = (float)((int)E (ent)->stickyarmed & (int)bit);
		}
		t4 = t17 && t4;
		if (QI (t4))
		{
			// VRGetEntWeapon(ent, xHand) == lastWeapon;
			t10 = ((E (ent)->weapon * (xHand != G->cVR_OffHand)) + (E (ent)->weapon2 * (xHand == G->cVR_OffHand))) ==
			      lastWeapon;
		}
		armedNow = t4 && t10;
		// if(!(ent.stickypending & bit) && !armedNow)
		if ((!(float)((int)E (ent)->stickypending & (int)bit)) && (!armedNow))
		{
			// return FALSE;
			return 0.0f;
		}
		// float hotspot = VR_HAND_FIELD(ent, xHand, mainhand_hotspot, offhand_hotspot);
	}
	if (xHand == G->TRUE_)
	{
		ternary_77507 = E (ent)->mainhand_hotspot;
	}
	else
	{
		ternary_77507 = E (ent)->offhand_hotspot;
	}
	hotspot = ternary_77507;
	// return VRLetGoDropsAt(hotspot) ||
	t4 = qc::VRLetGoDropsAt (hotspot);
	if (!(t4 != 0.0f))
	{
		// (isHolsterHotspot(hotspot) && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE &&
		t14 = ((hotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (hotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) *
		      (hotspot != G->AID_PLASMA_);
		t13 = t14 != 0.0f;
		if (QI (t13))
		{
			F (OFS_RETURN) = qc::getWeaponMode ();
			t13 = F (OFS_RETURN) == G->cVR_OffHand;
		}
		t13 = t14 && t13;
		if (QI (t13))
		{
			// getHolsterWeapon(hotspot) == WID_FIST);
			t14 = qc::getHolsterWeapon (self, hotspot) == 0.0f;
		}
		t13 = t13 && t14;
	}
	return t4 || t13;
}

// vr_wpnholster.qc:1434
void VRHandStopFiring (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHandStopFiring);
	// entity oself = self;
	// self = ent;
	const SelfScope selfScope (ent);
	// player_run(xHand);
	qc::player_run (game::self (), xHand);
	// self = oself;
	// }
}

// vr_wpnholster.qc:1453
void VRHandOffWeapon (Ent self, Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHandOffWeapon);
	float other, wflags;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float wflags = VRGetEntWeaponFlags(ent, xHand);
	wflags = (E (ent)->weaponflags * (xHand != G->cVR_OffHand)) + (E (ent)->weaponflags2 * (xHand == G->cVR_OffHand));
	// VRPassEntWeapon(ent, other, VRGetEntWeapon(ent, xHand));
	qc::VRPassEntWeapon (ent,
	                     other,
	                     (E (ent)->weapon * (xHand != G->cVR_OffHand)) + (E (ent)->weapon2 * (xHand == G->cVR_OffHand)));
	// VRSetEntWeaponFlags(ent, other, (wflags - (wflags & QVR_WPNFLAG_FOREGRIP_CARRIED)) | QVR_WPNFLAG_FOREGRIP_CARRIED);
	qc::VRSetEntWeaponFlags (ent,
	                         other,
	                         (float)((int)(wflags - (float)((int)wflags & (int)G->VR_ATT_DAGGER_)) | (int)G->VR_ATT_DAGGER_));
	// VRMoveEntWeaponInst(ent, xHand, other);
	qc::VRMoveEntWeaponInst (ent, xHand, other);
	// VRSetHandEmpty(ent, xHand);
	qc::VRSetHandEmpty (ent, xHand);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo (self);
	// VR_SoundVaried(ent, VRGetHandChannel(other), "weapons/holster0.wav", 0.5, ATTN_NORM);
	qc::VR_SoundVaried (ent,
	                    (G->FL_CLIENT_ * (other != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (other == G->cVR_OffHand)),
	                    qstr::weapons_holster0_wav,
	                    0.5f,
	                    G->TRUE_);
	// VRGunHaptic(other, 0.08, 75, 0.6);
	qc::VRGunHaptic (self, other, 0.0799999982f, 75.0f, 0.600000024f);
	// };
}

// vr_wpnholster.qc:1467
float VRTryHandOff (Ent ent, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRTryHandOff);
	float t3 = F (77510); // (read before written on a path: the VM's slot)
	float t6 = F (81658); // (read before written on a path: the VM's slot)
	float other, anywhere, t2, t7;
	int ternary, ternary_77506;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float anywhere = weaponanygrip(ent, other) == 2;
	anywhere = bi::weaponanygrip (ent, other) == 2.0f;
	// if(!clientpref(ent, cvarh_vr_2h_handoff) ||
	t2 = !bi::clientpref (ent, G->cvarh_vr_2h_handoff);
	if (!QI (t2))
	{
		// ((xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED) && !anywhere) ||
		t3 = (float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
		t3 = t3 && (!anywhere);
	}
	t2 = t2 || t3;
	if (!QI (t2))
	{
		// !(VRGet2HAiming(ent) || time - ent.last_2h_time < 0.1 || anywhere) ||
		t6 = !(!(float)((int)E (ent)->vrbits0 & (int)G->FL_MONSTER_));
		t7 = t6 != 0.0f;
		if (!QI (t7))
		{
			t7 = (G->time - E (ent)->last_2h_time) < 0.100000001f;
		}
		t6 = !((t6 || t7) || anywhere);
	}
	t2 = t2 || t6;
	if (!QI (t2))
	{
		// !VR_HandGrabUtil_IsHandGrabbing(ent, other) ||
		t6 = !(((!(!(float)((int)E (ent)->vrbits0 & (int)G->FL_CLIENT_))) * (other != G->cVR_OffHand)) +
		       ((!(!(float)((int)E (ent)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (other == G->cVR_OffHand)));
	}
	t2 = t2 || t6;
	if (!QI (t2))
	{
		// !VR_Hand_Free(ent, other, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED)) // (on this gun's fore-end: yes; the flashlight's: no)
		t6 = !qc::VR_Hand_Free (ent, other, 12.0f);
	}
	if (t2 || t6)
	{
		// return FALSE;
		return 0.0f;
	}
	// dprint(sprintf("weapon: %g handed off to the %s hand%s\n", xWeapon, other == cVR_MainHand ? "main" : "off",
	if (other == G->TRUE_)
	{
		ternary = qstr::main.id ();
	}
	else
	{
		ternary = qstr::off.id ();
		// anywhere ? ", held anywhere" : ""));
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
	// VRHandOffWeapon(ent, xHand);
	qc::VRHandOffWeapon (game::self (), ent, xHand);
	// return TRUE;
	return G->TRUE_;
}

// vr_wpnholster.qc:1488
void VRTakeCarriedWeapon (Ent self, Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRTakeCarriedWeapon);
	float other, flags;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float flags = VRGetEntWeaponFlags(ent, other);
	flags = (E (ent)->weaponflags * (other != G->cVR_OffHand)) + (E (ent)->weaponflags2 * (other == G->cVR_OffHand));
	// flags = VR_RevGrip_TakeCarried(ent, xHand, flags - (flags & QVR_WPNFLAG_FOREGRIP_CARRIED));
	flags = qc::VR_RevGrip_TakeCarried (ent, xHand, flags - (float)((int)flags & (int)G->VR_ATT_DAGGER_));
	// VRPassEntWeapon(ent, xHand, VRGetEntWeapon(ent, other));
	qc::VRPassEntWeapon (ent,
	                     xHand,
	                     (E (ent)->weapon * (other != G->cVR_OffHand)) + (E (ent)->weapon2 * (other == G->cVR_OffHand)));
	// VRSetEntWeaponFlags(ent, xHand, flags);
	qc::VRSetEntWeaponFlags (ent, xHand, flags);
	// VRMoveEntWeaponInst(ent, other, xHand); // (its magazine, its id)
	qc::VRMoveEntWeaponInst (ent, other, xHand);
	// VRSetHandEmpty(ent, other);
	qc::VRSetHandEmpty (ent, other);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo (self);
	// VR_SoundVaried(ent, VRGetHandChannel(xHand), "weapons/holster0.wav", 0.5, ATTN_NORM);
	qc::VR_SoundVaried (ent,
	                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                    qstr::weapons_holster0_wav,
	                    0.5f,
	                    G->TRUE_);
	// VRGunHaptic(xHand, 0.08, 75, 0.6);
	qc::VRGunHaptic (self, xHand, 0.0799999982f, 75.0f, 0.600000024f);
	// }
}

// vr_wpnholster.qc:1509
void VRWeightWrenchFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeightWrenchFrame);
	const Ent self = game::self ();
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float bit, ternary, wid, flags, t0, t13;
	// float bit = xHand == cVR_MainHand ? VR_HANDDROP_MAIN : VR_HANDDROP_OFF;
	if (xHand == G->TRUE_)
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	bit = ternary;
	// if(!(self.handdrop & bit) || self.health <= 0 || VRIsHandWeaponless(self, xHand))
	t0 = !(float)((int)self->handdrop & (int)bit);
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	if ((t0 || t1) || ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f)
	{
		// return;
		return;
	}
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float flags = VRGetEntWeaponFlags(self, xHand);
	flags = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// if(!VRTryHandOff(self, xHand, wid, flags))
	t13 = qc::VRTryHandOff (G->self, xHand, wid, flags);
	if (!QI (t13))
	{
		// DropWeaponInHandScaled(self, xHand, wid, flags, max(0, cvar_hget(cvarh_vr_weight_drop_velocity)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_weight_drop_velocity);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		qc::DropWeaponInHandScaled (self, G->self, xHand, wid, flags, F (OFS_RETURN));
	}
	// VRHandStopFiring(self, xHand);
	qc::VRHandStopFiring (G->self, xHand);
	// VRGunHaptic(xHand, 0.15, 60, 1);
	qc::VRGunHaptic (self, xHand, 0.150000006f, 60.0f, 1.0f);
	// sprint(self, "Too heavy for that: it is wrenched out of your hand!\n");
	qc::sprint (G->self, qstr::too_heavy_for_that_it_is);
	// dprint(sprintf("weight drop: weapon %g wrenched out of hand %g\n", wid, xHand));
	bi::dprint (bi::sprintf (qstr::weight_drop_weapon_g_wrenched_out, wid, xHand));
	// };
}

// vr_wpnholster.qc:1533
void VRHolsterRefused (Ent ent, float xHand, float xHotspot, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterRefused);
	// vr_holster_refused++;
	G->vr_holster_refused = G->vr_holster_refused + 1.0f;
	// sprint(ent, sprintf("The %s is too big for a holster.\n", WeaponNameOf(xWeapon, xWeaponFlags)));
	I (OFS_RETURN) = qc::WeaponNameOf (xWeapon, xWeaponFlags).id ();
	bi::sprintf (qstr::the_s_is_too_big_for, F (OFS_RETURN));
	qc::sprint (ent, Str (QI (F (OFS_RETURN))));
	// VRHolsterHapticBuzz(ent, xHand, xHotspot);
	qc::VRHolsterHapticBuzz (game::self (), ent, xHand, xHotspot);
	// dprint(sprintf("holster: weapon %g (flags %g) refused by holster %g: not holsterable\n", xWeapon, xWeaponFlags, xHotspot));
	bi::dprint (bi::sprintf (qstr::holster_weapon_g_flags_g_refused, xWeapon, xWeaponFlags, xHotspot));
	// };
}

// vr_wpnholster.qc:1543
void VRHolsterHandWeapon (Ent self, Ent ent, float xHand, float xHotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterHandWeapon);
	float t6, t9;
	// VRPutWeaponInHolster(ent, xHand, xHotspot, VRGetEntWeapon(ent, xHand), VRGetEntWeaponFlags(ent, xHand),
	t6 = (E (ent)->weapon * (xHand != G->cVR_OffHand)) + (E (ent)->weapon2 * (xHand == G->cVR_OffHand));
	t9 = (E (ent)->weaponflags * (xHand != G->cVR_OffHand)) + (E (ent)->weaponflags2 * (xHand == G->cVR_OffHand));
	// VRGetEntWeaponInst(ent, xHand));
	qc::VRPutWeaponInHolster (self, ent, xHand, xHotspot, t6, t9, Ent (QI (qc::VRGetEntWeaponInst (ent, xHand).bits ())));
	// VRSetHandEmpty(ent, xHand);
	qc::VRSetHandEmpty (ent, xHand);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
	// };
}

// vr_wpnholster.qc:1552
void VRSwitchWeaponHands (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSwitchWeaponHands);
	float other, wflags;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float wflags = VRGetEntWeaponFlags(ent, xHand);
	wflags = (E (ent)->weaponflags * (xHand != G->cVR_OffHand)) + (E (ent)->weaponflags2 * (xHand == G->cVR_OffHand));
	// VR_SoundVaried(ent, VRGetHandChannel(other), "knight/sword2.wav", 0.7, ATTN_NORM);
	qc::VR_SoundVaried (ent,
	                    (G->FL_CLIENT_ * (other != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (other == G->cVR_OffHand)),
	                    qstr::knight_sword2_wav,
	                    0.699999988f,
	                    G->TRUE_);
	// VRPassEntWeapon(ent, other, VRGetEntWeapon(ent, xHand));
	qc::VRPassEntWeapon (ent,
	                     other,
	                     (E (ent)->weapon * (xHand != G->cVR_OffHand)) + (E (ent)->weapon2 * (xHand == G->cVR_OffHand)));
	// VRSetEntWeaponFlags(ent, other, wflags - (wflags & QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::VRSetEntWeaponFlags (ent, other, wflags - (float)((int)wflags & (int)G->VR_ATT_DAGGER_));
	// VRMoveEntWeaponInst(ent, xHand, other); // (its magazine, its id)
	qc::VRMoveEntWeaponInst (ent, xHand, other);
	// VRSetHandEmpty(ent, xHand);
	qc::VRSetHandEmpty (ent, xHand);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo (game::self ());
	// };
}

// vr_wpnholster.qc:1575
float VR_FlatSwap_Passable (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatSwap_Passable);
	float k, ternary, t0;
	bool t1;
	// float k = VR_Hand_Kind(ent, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E (ent)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (ent)->vr_hold_kind_main;
	}
	k = ternary;
	// return k == VR_HOLD_NONE || k == VR_HOLD_PROP || k == VR_HOLD_TORCH || k == VR_HOLD_GRENADE || k == VR_HOLD_RAGDOLL ||
	t0 = (k == G->cVR_OffHand) || (k == G->TRUE_);
	t0 = t0 || (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = t0 || (k == G->AID_LAVA_NAILS_);
	t1 = k == G->VR_ATT_DAGGER_;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (k == VR_HOLD_ROUND && VR_Carry_Held(ent, xHand).vr_hgren);
		t1 = k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ && E (qc::VR_Carry_Held (ent, xHand))->vr_hgren;
	}
	return t0 || t1;
}

// vr_wpnholster.qc:1586
float VR_FlatSwap_Give (Ent ent, float xHand, float xFrom, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatSwap_Give);
	int t0;
	// if(xBox.carry_player == ent)
	if (E (xBox)->carry_player == ent)
	{
		// VR_Hand_Take(ent, xHand, xBox);
		qc::VR_Hand_Take (ent, xHand, xBox);
		// portal_carry(xBox, ent, xHand, FALSE);
		bi::portal_carry (xBox, ent, xHand, G->cVR_OffHand);
		// VR_Carry_FitToHand(ent, xHand, xBox);
		qc::VR_Carry_FitToHand (ent, xHand, xBox);
		// return TRUE;
		return G->TRUE_;
	}
	// if(isragdoll(xBox))
	t0 = QI (bi::isragdoll (xBox) != 0.0f);
	if (t0)
	{
		// if(ragdollgrab(xBox, ent, xHand) == 1)
		t0 = QI (bi::ragdollgrab (xBox, ent, xHand) == 1.0f);
		if (t0)
		{
			// VR_Hand_Take(ent, xHand, xBox);
			qc::VR_Hand_Take (ent, xHand, xBox);
			// return TRUE;
			return G->TRUE_;
		}
		// if(ragdollgrab(xBox, ent, xFrom) == 1)
		t0 = QI (bi::ragdollgrab (xBox, ent, xFrom) == 1.0f);
		if (t0)
		{
			// VR_Hand_Take(ent, xFrom, xBox);
			qc::VR_Hand_Take (ent, xFrom, xBox);
			// dprint("flat swap: the limb out of the other hand's reach: kept\n");
			bi::dprint (qstr::flat_swap_the_limb_out_of);
			// return TRUE;
			return G->TRUE_;
		}
		// dprint(sprintf("flat swap: %s lost on the way\n", xBox.classname));
	}
	bi::dprint (bi::sprintf (qstr::flat_swap_s_lost_on_the, E (xBox)->classname.bits ()));
	// return FALSE;
	return 0.0f;
}

// vr_wpnholster.qc:1616
void VR_FlatSwapHands (Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatSwapHands);
	float t1 = F (77513); // (read before written on a path: the VM's slot)
	float ternary, ternary_77503, wm, wo, fm, fo, am, t0, t4, t9;
	int tm, to, im, io, t5;
	// if(VR_FlatGrenade_SwapBusy(ent))
	t0 = qc::VR_FlatGrenade_SwapBusy (ent) != 0.0f;
	if (QI (t0))
	{
		// dprint("flat swap: a quick grenade on its way (to the pouch, wound up, thrown): nothing swapped\n");
		bi::dprint (qstr::flat_swap_a_quick_grenade_on);
		// return;
		return;
	}
	// entity tm = VR_Carry_Held(ent, cVR_MainHand);
	tm = qc::VR_Carry_Held (ent, G->TRUE_).ofs ();
	// entity to = VR_Carry_Held(ent, cVR_OffHand);
	to = qc::VR_Carry_Held (ent, G->cVR_OffHand).ofs ();
	// if(!cvar_hget(cvarh_vr_flat_swap_things) && (tm != world || to != world))
	if (!qbi::cvar_hget (G->cvarh_vr_flat_swap_things) && ((tm != G->world.ofs ()) || (to != G->world.ofs ())))
	{
		// dprint("flat swap: a hand carries something: nothing swapped\n");
		bi::dprint (qstr::flat_swap_a_hand_carries_something);
		// return;
		return;
	}
	// if(tm != world && tm == to)
	t1 = tm == to;
	if ((tm != G->world.ofs ()) && t1)
	{
		// dprint("flat swap: one thing in both hands: nothing swapped\n");
		bi::dprint (qstr::flat_swap_one_thing_in_both);
		// return;
		return;
	}
	// if(!VR_FlatSwap_Passable(ent, cVR_MainHand) || !VR_FlatSwap_Passable(ent, cVR_OffHand))
	if (!qc::VR_FlatSwap_Passable (ent, G->TRUE_) || !qc::VR_FlatSwap_Passable (ent, G->cVR_OffHand))
	{
		// dprint(sprintf("flat swap: a hand is busy (main %g, off %g): nothing swapped\n", VR_Hand_Kind(ent, cVR_MainHand),
		if (I (616))
		{
			ternary = E (ent)->vr_hold_kind_off;
		}
		else
		{
			ternary = E (ent)->vr_hold_kind_main;
			// VR_Hand_Kind(ent, cVR_OffHand)));
		}
		if (I (617))
		{
			ternary_77503 = E (ent)->vr_hold_kind_off;
		}
		else
		{
			ternary_77503 = E (ent)->vr_hold_kind_main;
		}
		bi::dprint (bi::sprintf (qstr::flat_swap_a_hand_is_busy, ternary, ternary_77503));
		// return;
		return;
	}
	// float wm = VRGetEntWeapon(ent, cVR_MainHand);
	t0 = E (ent)->weapon;
	wm = t0 + (E (ent)->weapon2 * 0.0f);
	// float wo = VRGetEntWeapon(ent, cVR_OffHand);
	t4 = E (ent)->weapon2;
	wo = (E (ent)->weapon * 0.0f) + t4;
	// if(wm == WID_FIST && wo == WID_FIST && tm == world && to == world)
	t5 = QI ((wm == 0.0f) && (wo == 0.0f));
	t5 = QI (QF (t5) && (tm == G->world.ofs ()));
	if (QF (t5) && (to == G->world.ofs ()))
	{
		// dprint("flat swap: both hands empty\n");
		bi::dprint (qstr::flat_swap_both_hands_empty_nl);
		// return;
		return;
	}
	// if(tm != world)
	if (tm != G->world.ofs ())
	{
		// VR_Hand_Release(ent, cVR_MainHand, "swap");
		qc::VR_Hand_Release (ent, G->TRUE_, qstr::swap);
		// if(tm.carry_player != ent && isragdoll(tm))
		t5 = QI (E (tm)->carry_player != ent);
		if (t5)
		{
			bi::isragdoll (Ent (tm));
		}
		if (QF (t5) && F (OFS_RETURN))
		{
			// ragdollrelease(ent, cVR_MainHand, '0 0 0');
			bi::ragdollrelease (ent, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// if(to != world)
	}
	if (to != G->world.ofs ())
	{
		// VR_Hand_Release(ent, cVR_OffHand, "swap");
		qc::VR_Hand_Release (ent, G->cVR_OffHand, qstr::swap);
		// if(to.carry_player != ent && isragdoll(to))
		t5 = QI (E (to)->carry_player != ent);
		if (t5)
		{
			bi::isragdoll (Ent (to));
		}
		if (QF (t5) && F (OFS_RETURN))
		{
			// ragdollrelease(ent, cVR_OffHand, '0 0 0');
			bi::ragdollrelease (ent, G->cVR_OffHand, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// if(tm != world)
	}
	if (tm != G->world.ofs ())
	{
		// VR_FlatSwap_Give(ent, cVR_OffHand, cVR_MainHand, tm);
		qc::VR_FlatSwap_Give (ent, G->cVR_OffHand, G->TRUE_, Ent (tm));
	}
	// if(to != world)
	if (to != G->world.ofs ())
	{
		// VR_FlatSwap_Give(ent, cVR_MainHand, cVR_OffHand, to);
		qc::VR_FlatSwap_Give (ent, G->TRUE_, G->cVR_OffHand, Ent (to));
	}
	// if(tm != world || to != world)
	if ((tm != G->world.ofs ()) || (to != G->world.ofs ()))
	{
		// VR_FlatGrenade_HandsSwapped(ent); // (a held quick grenade's state goes with it: flatmenu4)
		qc::VR_FlatGrenade_HandsSwapped (ent);
		// VR_Carry_Held(ent, cVR_MainHand).classname, to.classname, VR_Carry_Held(ent, cVR_OffHand).classname));
		t5 = QI (qc::VR_Carry_Held (ent, G->TRUE_).bits ());
		I (OFS_RETURN) = qc::VR_Carry_Held (ent, G->cVR_OffHand).ofs ();
		bi::dprint (bi::sprintf (qstr::flat_swap_carried_main_s_s,
		                         E (tm)->classname.bits (),
		                         E (t5)->classname.bits (),
		                         E (to)->classname.bits (),
		                         E (I (OFS_RETURN))->classname.bits ()));
	}
	// if(wm == WID_FIST && wo == WID_FIST)
	if ((wm == 0.0f) && (wo == 0.0f))
	{
		// VR_SoundVaried(ent, VRGetHandChannel(cVR_OffHand), "knight/sword2.wav", 0.4, ATTN_NORM);
		qc::VR_SoundVaried (ent, 9.0f, qstr::knight_sword2_wav, 0.400000006f, G->TRUE_);
		// return;
		return;
	}
	// float fm = VRGetEntWeaponFlags(ent, cVR_MainHand);
	t5 = QI (E (ent)->weaponflags);
	fm = QF (t5) + (E (ent)->weaponflags2 * 0.0f);
	// float fo = VRGetEntWeaponFlags(ent, cVR_OffHand);
	t9 = E (ent)->weaponflags2;
	fo = (E (ent)->weaponflags * 0.0f) + t9;
	// entity im = VRGetEntWeaponInst(ent, cVR_MainHand);
	im = qc::VRGetEntWeaponInst (ent, G->TRUE_).ofs ();
	// entity io = VRGetEntWeaponInst(ent, cVR_OffHand);
	io = qc::VRGetEntWeaponInst (ent, G->cVR_OffHand).ofs ();
	// float am = ent.attack_finished;
	am = E (ent)->attack_finished;
	// VRHandStopFiring(ent, cVR_MainHand);
	qc::VRHandStopFiring (ent, G->TRUE_);
	// VRHandStopFiring(ent, cVR_OffHand);
	qc::VRHandStopFiring (ent, G->cVR_OffHand);
	// VRPassEntWeapon(ent, cVR_MainHand, wo);
	qc::VRPassEntWeapon (ent, G->TRUE_, wo);
	// VRSetEntWeaponFlags(ent, cVR_MainHand, fo - (fo & QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::VRSetEntWeaponFlags (ent, G->TRUE_, fo - (float)((int)fo & (int)G->VR_ATT_DAGGER_));
	// VRSetEntWeaponInst(ent, cVR_MainHand, io);
	qc::VRSetEntWeaponInst (ent, G->TRUE_, Ent (io));
	// VRPassEntWeapon(ent, cVR_OffHand, wm);
	qc::VRPassEntWeapon (ent, G->cVR_OffHand, wm);
	// VRSetEntWeaponFlags(ent, cVR_OffHand, fm - (fm & QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::VRSetEntWeaponFlags (ent, G->cVR_OffHand, fm - (float)((int)fm & (int)G->VR_ATT_DAGGER_));
	// VRSetEntWeaponInst(ent, cVR_OffHand, im);
	qc::VRSetEntWeaponInst (ent, G->cVR_OffHand, Ent (im));
	// ent.attack_finished = ent.offhand_attack_finished;
	ent.set (&qfields::attack_finished, E (ent)->offhand_attack_finished);
	// ent.offhand_attack_finished = am;
	ent.set (&qfields::offhand_attack_finished, am);
	// VR_SoundVaried(ent, VRGetHandChannel(cVR_OffHand), "knight/sword2.wav", 0.7, ATTN_NORM);
	qc::VR_SoundVaried (ent, 9.0f, qstr::knight_sword2_wav, 0.699999988f, G->TRUE_);
	// entity oself = self;
	// self = ent;
	{
		const SelfScope selfScope (ent);
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo (game::self ());
		// self = oself;
	}
	// dprint(sprintf("flat swap: main hand %g -> %g, off hand %g -> %g\n", wm, wo, wo, wm));
	bi::dprint (bi::sprintf (qstr::flat_swap_main_hand_g_g, wm, wo, wo, wm));
	// };
}

// vr_wpnholster.qc:1712
void VRDrawHolsterWeapon (Ent self, Ent ent, float xHand, float xHotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRDrawHolsterWeapon);
	float wid;
	int holstered;
	// float wid = getHolsterWeapon(xHotspot);
	wid = qc::getHolsterWeapon (ent, xHotspot);
	// entity holstered = VRGetEntHolsterWeaponInst(ent, xHotspot);
	holstered = qc::VRGetEntHolsterWeaponInst (ent, xHotspot).ofs ();
	// VR_SoundVaried(ent, VRGetHandChannel(xHand), "weapons/holster0.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (ent,
	                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                    qstr::weapons_holster0_wav,
	                    1.0f,
	                    G->TRUE_);
	// VR_MagHolster_DrawSound(ent, xHand, xHotspot, holstered); // (bound: the chain heard too)
	qc::VR_MagHolster_DrawSound (ent, xHand, xHotspot, Ent (holstered));
	// VRPassEntWeapon(ent, xHand, wid);
	qc::VRPassEntWeapon (ent, xHand, wid);
	// VRSetEntWeaponFlags(ent, xHand, getHolsterWeaponFlags(xHotspot));
	qc::VRSetEntWeaponFlags (ent, xHand, qc::getHolsterWeaponFlags (ent, xHotspot));
	// if(getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE)
	F (OFS_RETURN) = qc::getWeaponMode ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		// VRSetEntWeaponInst(ent, xHand, WeaponInst_Ensure(ent, holstered, wid, 0));
		qc::VRSetEntWeaponInst (ent, xHand, Ent (QI (qc::WeaponInst_Ensure (ent, Ent (holstered), wid, 0.0f).bits ())));
		// setHolsterWeapon(xHotspot, WID_FIST);
		qc::setHolsterWeapon (ent, xHotspot, 0.0f);
		// setHolsterWeaponModel(xHotspot, WeaponIdToModel(WID_FIST, 0 /* weaponflags ./));
		qc::setHolsterWeaponModel (ent, xHotspot, Str (QI (qc::WeaponIdToModel (0.0f, 0.0f).bits ())));
		// setHolsterWeaponFlags(xHotspot, 0);
		qc::setHolsterWeaponFlags (ent, xHotspot, 0.0f);
		// VRSetEntHolsterWeaponInst(ent, xHotspot, world);
		qc::VRSetEntHolsterWeaponInst (ent, xHotspot, G->world);
		// else
		// VRSetEntWeaponInst(ent, xHand, WeaponInst_Owned(ent, wid, WeaponInst_Clone(holstered)));
	}
	else
	{
		I (OFS_RETURN) = qc::WeaponInst_Clone (Ent (holstered)).ofs ();
		I (OFS_RETURN) = qc::WeaponInst_Owned (ent, wid, Ent (QI (F (OFS_RETURN)))).ofs ();
		qc::VRSetEntWeaponInst (ent, xHand, Ent (QI (F (OFS_RETURN))));
		// W_SetCurrentAmmoFor(xHand);
	}
	qc::W_SetCurrentAmmoFor (ent, xHand);
	// };
}

// vr_wpnholster.qc:1738
void VRLetGoAtHolster (Ent self, Ent ent, float xHand, float xHotspot, float xWeapon, float xWeaponFlags, float xPrevGrabbing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRLetGoAtHolster);
	float t0;
	// if(!WeaponIdToHolsterable(xWeapon, xWeaponFlags))
	t0 = qc::WeaponIdToHolsterable (xWeapon, xWeaponFlags);
	if (!QI (t0))
	{
		// VRHolsterRefused(ent, xHand, xHotspot, xWeapon, xWeaponFlags);
		qc::VRHolsterRefused (ent, xHand, xHotspot, xWeapon, xWeaponFlags);
		// if(getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE)
		F (OFS_RETURN) = qc::getWeaponMode ();
		if (F (OFS_RETURN) == G->cVR_OffHand)
		{
			// DropWeaponInHand(ent, xHand, xWeapon, xWeaponFlags);
			qc::DropWeaponInHand (self, ent, xHand, xWeapon, xWeaponFlags);
		}
		// return;
		return;
	}
	// if(getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE)
	F (OFS_RETURN) = qc::getWeaponMode ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		// if(getHolsterWeapon(xHotspot) == WID_FIST)
		t0 = qc::getHolsterWeapon (ent, xHotspot) == 0.0f;
		if (QI (t0))
		{
			// VRHolsterHandWeapon(ent, xHand, xHotspot);
			qc::VRHolsterHandWeapon (self, ent, xHand, xHotspot);
			// else if(xPrevGrabbing)
			return;
		}
		if (!(xPrevGrabbing != 0.0f))
		{
			return;
		}
		// sprint(ent, VRGetHolsterName(xHotspot));
		qc::sprint (ent, Str (QI (qc::VRGetHolsterName (xHotspot).bits ())));
		// sprint(ent, " holster is not empty.\n");
		qc::sprint (ent, qstr::holster_is_not_empty_nl);
		// VRHolsterHapticBuzz(ent, xHand, xHotspot);
		qc::VRHolsterHapticBuzz (self, ent, xHand, xHotspot);
		// };
		return;
	}
	// else if(getWeaponMode() == QVR_WEAPONMODE_CYCLEQUICKSLOT)
	F (OFS_RETURN) = qc::getWeaponMode ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		// if(getHolsterWeapon(xHotspot) != xWeapon)
		t0 = qc::getHolsterWeapon (ent, xHotspot) != xWeapon;
		if (QI (t0))
		{
			// WeaponInst_Clone(VRGetEntWeaponInst(ent, xHand)));
			qc::VRPutWeaponInHolster (self,
			                          ent,
			                          xHand,
			                          xHotspot,
			                          xWeapon,
			                          xWeaponFlags,
			                          Ent (QI (qc::WeaponInst_Clone (Ent (QI (qc::VRGetEntWeaponInst (ent, xHand).bits ())))
			                                       .bits ())));
		}
		// };
	}
}

// vr_wpnholster.qc:1780
void VRWeaponLetGoDone (Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLetGoDone);
	// if(xHand == cVR_MainHand) ent.stickypending &= ~2;
	if (xHand == G->TRUE_)
	{
		ent.set (&qfields::stickypending, (float)((int)E (ent)->stickypending & (int)-3.0f));
		// }
		return;
	}
	// else                      ent.stickypending &= ~1;
	ent.set (&qfields::stickypending, (float)((int)E (ent)->stickypending & (int)-2.0f));
	// }
}

// vr_wpnholster.qc:1791
void DoHandImpl (Ent ent, float xHand, float xWeapon, float xWeaponFlags, float xAttackFinished, float xHotspot, float xOtherAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoHandImpl);
	float t58 = F (77575); // (read before written on a path: the VM's slot)
	float letGo, handGrabbing, handPrevGrabbing, otherHandGrabbing, handWeaponless, handEmpty, otherHandEmpty,
	    triggerPressed, startedHandGrabbing, handReloadFlicking, carried, t3, t13, t14, t26, t36, t40, t53, t59;
	// float letGo = VRWeaponLetGo(ent, xHand, xWeapon);
	letGo = qc::VRWeaponLetGo (ent, xHand, xWeapon);
	// float handGrabbing = VR_HandGrabUtil_IsHandGrabbing(ent, xHand);
	handGrabbing = ((!(!(float)((int)E (ent)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) +
	               ((!(!(float)((int)E (ent)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
	// float handPrevGrabbing = VR_HandGrabUtil_IsHandPrevGrabbing(ent, xHand);
	handPrevGrabbing = ((!(!(float)((int)E (ent)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))) *
	                    (xHand != G->cVR_OffHand)) +
	                   ((!(!(float)((int)E (ent)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))) *
	                    (xHand == G->cVR_OffHand));
	// float otherHandGrabbing = VR_HandGrabUtil_IsHandGrabbing(ent, VRGetOtherHand(xHand));
	t3 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	otherHandGrabbing = ((!(!(float)((int)E (ent)->vrbits0 & (int)G->FL_CLIENT_))) * (t3 != G->cVR_OffHand)) +
	                    ((!(!(float)((int)E (ent)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (t3 == G->cVR_OffHand));
	// float handWeaponless = VRIsHandWeaponless(ent, xHand);
	handWeaponless = ((E (ent)->weapon * (xHand != G->cVR_OffHand)) + (E (ent)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	// float handEmpty = VR_Hand_Free(ent, xHand, VR_HANDFREE_LOCKED);
	handEmpty = qc::VR_Hand_Free (ent, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// float otherHandEmpty = VRIsHandEmpty(ent, VRGetOtherHand(xHand));
	otherHandEmpty = qc::VRIsHandEmpty (ent, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	// float triggerPressed = VRGetEntFireButtonPressed(ent, xHand);
	triggerPressed = (E (ent)->button0 * (xHand != G->cVR_OffHand)) + (E (ent)->button3 * (xHand == G->cVR_OffHand));
	// float startedHandGrabbing = VR_HandGrabUtil_StartedHandGrabbing(ent, xHand);
	startedHandGrabbing = qc::VR_HandGrabUtil_StartedHandGrabbing (ent, xHand);
	// float handReloadFlicking = VR_HandGrabUtil_IsHandReloadFlicking(ent, xHand);
	t14 = (float)((int)E (ent)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	handReloadFlicking = ((!(!t14)) * (xHand != G->cVR_OffHand)) +
	                     ((!(!(float)((int)E (ent)->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_))) *
	                      (xHand == G->cVR_OffHand));
	// if(!deathmatch && time < ent.vr_readytime)
	t13 = !G->deathmatch;
	if (QI (t13))
	{
		t14 = G->time < E (ent)->vr_readytime;
	}
	if (t13 && t14)
	{
		// return;
		return;
	}
	// float carried = !handWeaponless && (xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED);
	carried = (!handWeaponless) && (float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
	// (noreloadbtn, his words 2026-12-03: "remove the reload buttons completely from VR": no reload by a held button here;
	// Simple reloads at a hip holster, All Holsters at any, Immersive by hand, below; flat play's key: vr_flatreload.)
	// if(isHolsterHotspot(xHotspot))
	if ((((xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) *
	     (xHotspot != G->AID_PLASMA_)) != 0.0f)
	{
		// VRSetHolsterHovered(ent, xHotspot, TRUE);
		qc::VRSetHolsterHovered (ent, xHotspot, G->TRUE_);
	}
	// if(!handWeaponless && letGo)
	if ((!handWeaponless) && letGo)
	{
		// VRWeaponLetGoDone(ent, xHand);
		qc::VRWeaponLetGoDone (ent, xHand);
		// if(VRTryHandOff(ent, xHand, xWeapon, xWeaponFlags))
		t26 = qc::VRTryHandOff (ent, xHand, xWeapon, xWeaponFlags) != 0.0f;
		if (QI (t26))
		{
			// else if(VRLetGoDropsAt(xHotspot))
		}
		else
		{
			t26 = qc::VRLetGoDropsAt (xHotspot) != 0.0f;
			if (QI (t26))
			{
				// DropWeaponInHand(ent, xHand, xWeapon, xWeaponFlags);
				qc::DropWeaponInHand (game::self (), ent, xHand, xWeapon, xWeaponFlags);
				// else if(isHolsterHotspot(xHotspot))
			}
			else if ((((xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) *
			          (xHotspot != G->AID_PLASMA_)) != 0.0f)
			{
				// VRLetGoAtHolster(ent, xHand, xHotspot, xWeapon, xWeaponFlags, handPrevGrabbing);
				qc::VRLetGoAtHolster (game::self (), ent, xHand, xHotspot, xWeapon, xWeaponFlags, handPrevGrabbing);
				// else if(xHotspot == QVR_HS_HAND_SWITCH)
			}
			else if (xHotspot == G->AID_PLASMA_)
			{
				// if(otherHandGrabbing && otherHandEmpty && time >= xOtherAttackFinished)
				if ((otherHandGrabbing && otherHandEmpty) && (G->time >= xOtherAttackFinished))
				{
					// VRSwitchWeaponHands(ent, xHand);
					qc::VRSwitchWeaponHands (ent, xHand);
				}
				// if(VRGetEntWeapon(ent, xHand) != xWeapon)
			}
		}
		if (!(((E (ent)->weapon * (xHand != G->cVR_OffHand)) + (E (ent)->weapon2 * (xHand == G->cVR_OffHand))) != xWeapon))
		{
			return;
		}
		// VRHandStopFiring(ent, xHand);
		qc::VRHandStopFiring (ent, xHand);
		// }
		return;
	}
	// else if(!handWeaponless && !letGo) // holding it: gripping, or (vr_weapon_grip_mode 1) not let go of
	if ((!handWeaponless) && (!letGo))
	{
		// if(isHolsterHotspot(xHotspot))
		if ((((xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) *
		     (xHotspot != G->AID_PLASMA_)) != 0.0f)
		{
			// if(getHolsterWeapon(xHotspot) == WID_FIST && time >= xAttackFinished)
			t36 = qc::getHolsterWeapon (game::self (), xHotspot) == 0.0f;
			if (t36 && (G->time >= xAttackFinished))
			{
				// VRHolsterHaptic(ent, xHand, xHotspot);
				qc::VRHolsterHaptic (game::self (), ent, xHand, xHotspot);
			}
			// if(VRIsWeaponReloadingEnabledFor(ent, xHand) && isReloadHolsterHotspot(xHotspot, xWeapon, VRGetEntWeaponInst(ent, xHand)) && !carried)
			t36 = qc::VRIsWeaponReloadingEnabledFor (game::self (), ent, xHand);
			if (t36 != 0.0f)
			{
				I (OFS_RETURN) = qc::VRGetEntWeaponInst (ent, xHand).ofs ();
				F (OFS_RETURN) = qc::isReloadHolsterHotspot (xHotspot, xWeapon, Ent (QI (F (OFS_RETURN))));
			}
			if (!((t36 && F (OFS_RETURN)) && (!carried)))
			{
				return;
			}
			// VRTryReloadWeapon(ent, xHand, xWeapon, xWeaponFlags);
			qc::VRTryReloadWeapon (ent, xHand, xWeapon, xWeaponFlags);
			// else if(handReloadFlicking && !carried)
			return;
		}
		if (!(handReloadFlicking && (!carried)))
		{
			return;
		}
		// if(VRIsWeaponReloadingEnabledFor(ent, xHand) && VRIsWeaponReloadFlickingEnabledFor(ent, xHand))
		t36 = qc::VRIsWeaponReloadingEnabledFor (game::self (), ent, xHand);
		if (t36 != 0.0f)
		{
			F (OFS_RETURN) = qc::VRIsWeaponReloadFlickingEnabledFor (game::self (), ent, xHand);
		}
		if (!(t36 && F (OFS_RETURN)))
		{
			return;
		}
		// VRTryReloadWeapon(ent, xHand, xWeapon, xWeaponFlags);
		qc::VRTryReloadWeapon (ent, xHand, xWeapon, xWeaponFlags);
		// }
		return;
	}
	// else if(handEmpty && startedHandGrabbing && xHotspot == QVR_HS_CARRIED_GRIP &&
	t36 = (handEmpty && startedHandGrabbing) && (xHotspot == G->MOVETYPE_BOUNCE_);
	if (QI (t36))
	{
		// VRIsHandCarryingByForegrip(ent, VRGetOtherHand(xHand)))
		t40 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		t58 = (((E (ent)->weapon * (t40 != G->cVR_OffHand)) + (E (ent)->weapon2 * (t40 == G->cVR_OffHand))) != 0.0f) *
		      (!(!(float)((int)((E (ent)->weaponflags * (t40 != G->cVR_OffHand)) +
		                        (E (ent)->weaponflags2 * (t40 == G->cVR_OffHand))) &
		                  (int)G->VR_ATT_DAGGER_)));
	}
	if (t36 && t58)
	{
		// VRTakeCarriedWeapon(ent, xHand);
		qc::VRTakeCarriedWeapon (game::self (), ent, xHand);
		// }
		return;
	}
	// else if(handEmpty && triggerPressed)
	if (handEmpty && triggerPressed)
	{
		// }
		return;
	}
	// else if(handEmpty && !handGrabbing)
	if (handEmpty && (!handGrabbing))
	{
		// if(isHolsterHotspot(xHotspot))
		if (!((((xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) *
		       (xHotspot != G->AID_PLASMA_)) != 0.0f))
		{
			return;
		}
		// if(getHolsterWeapon(xHotspot) != WID_FIST)
		t53 = qc::getHolsterWeapon (game::self (), xHotspot) != 0.0f;
		if (!QI (t53))
		{
			return;
		}
		// VRHolsterHaptic(ent, xHand, xHotspot);
		qc::VRHolsterHaptic (game::self (), ent, xHand, xHotspot);
		// }
		return;
	}
	// else if(handEmpty && startedHandGrabbing)
	if (handEmpty && startedHandGrabbing)
	{
		// if(xHotspot == QVR_HS_NONE ||
		// xHotspot == QVR_HS_CARRIED_GRIP ||
		t53 = (xHotspot == G->cVR_OffHand) || (xHotspot == G->MOVETYPE_BOUNCE_);
		// xHotspot == QVR_HS_OFFHAND_2H_GRAB ||
		t53 = t53 || (xHotspot == G->TRUE_);
		// xHotspot == QVR_HS_MAINHAND_2H_GRAB ||
		t53 = t53 || (xHotspot == G->VR_ATT_DAGGER_);
		// xHotspot == QVR_HS_HAND_SWITCH ||
		t53 = t53 || (xHotspot == G->AID_PLASMA_);
		// xHotspot == QVR_HS_GRENADE_POUCH || // (a grenade from the pouch: VR_HandGrenade_HandFrame)
		t53 = t53 || (xHotspot == G->IID_WETSUIT_);
		// xHotspot == QVR_HS_AMMO_POUCH)      // (a round from the ammo pouch: VR_Reload_HandFrame)
		if (t53 || (xHotspot == G->IID_EMPATHY_SHIELDS_))
		{
			// }
			return;
		}
		// else if(isHolsterHotspot(xHotspot))
		if ((((xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) *
		     (xHotspot != G->AID_PLASMA_)) != 0.0f)
		{
			// if(getHolsterWeapon(xHotspot) != WID_FIST)
			t59 = qc::getHolsterWeapon (game::self (), xHotspot) != 0.0f;
			if (QI (t59))
			{
				// VRDrawHolsterWeapon(ent, xHand, xHotspot);
				qc::VRDrawHolsterWeapon (game::self (), ent, xHand, xHotspot);
			}
			// }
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
	if (!qc::mpwpnHolsterStealOn () || !((int)E (p)->flags & (int)G->FL_CLIENT_) || E (p)->health <= 0.0f ||
	    qc::VR_HandGrabUtil_StartedHandGrabbing (p, xHand) == 0.0f || qc::VRIsHandEmpty (p, xHand) == 0.0f ||
	    qc::VR_Carry_Held (p, xHand) != G->world || qc::VR_Hand_Free (p, xHand, 0.0f) == 0.0f)
		return;
	const glm::vec3 at = xHand != G->cVR_OffHand ? E (p)->handpos : E (p)->offhandpos;
	Ent bestQ = G->world;
	float bestSlot = -1.0f, bestD = mpwpnHolsterReach;
	for (int i = 1; i <= svs.maxclients; i++)
	{
		const Ent q (EDICT_TO_PROG (EDICT_NUM (i)));
		if (q == p || q.ed ()->free || !((int)E (q)->flags & (int)G->FL_CLIENT_) || E (q)->health <= 0.0f)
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
	                    xHand != G->cVR_OffHand ? G->FL_CLIENT_ : G->QVR_HS_RIGHT_UPPER_HOLSTER_,
	                    Str::engine ("weapons/holster0.wav"),
	                    1.0f,
	                    G->TRUE_);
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
	// if(self.impulse)
	if (E (G->self)->impulse != 0.0f)
	{
		// ImpulseCommands();
		qc::ImpulseCommands ();
	}
	// VR_Skewer_Frame(); // (the gibs on the hands' blades: vr_skewer.qc)
	qc::VR_Skewer_Frame (game::self ());
	// VR_Carry_TwoHandFrame();
	qc::VR_Carry_TwoHandFrame ();
	// VR_Carry_HandFrame(cVR_MainHand);
	qc::VR_Carry_HandFrame (G->TRUE_);
	// VR_Carry_HandFrame(cVR_OffHand);
	qc::VR_Carry_HandFrame (G->cVR_OffHand);
	// VR_Carry_ItemsFrame(); // (the hands carrying a thing to put away: their zones larger, STAT_QVR_CARRYITEM)
	qc::VR_Carry_ItemsFrame (game::self ());
	// VR_WallTorch_HandFrame(cVR_MainHand); // a torch gripped on its wall pulled out (vr_walltorch.qc)
	qc::VR_WallTorch_HandFrame (G->TRUE_);
	// VR_WallTorch_HandFrame(cVR_OffHand);
	qc::VR_WallTorch_HandFrame (G->cVR_OffHand);
#ifdef QVR_TESTS
	// VR_AI_TestFrame();
	qc::VR_AI_TestFrame ();
	// VR_WallTorch_TestShot(); // vr_test_walltorch_shot: a wall torch shot off its wall (vr_walltorch.qc)
	qc::VR_WallTorch_TestShot ();
#endif
	// VR_HandGrenade_HandFrame(cVR_MainHand); // a grenade taken from the pouch at the small of the back (vr_grenade.qc)
	qc::VR_HandGrenade_HandFrame (G->TRUE_);
	// VR_HandGrenade_HandFrame(cVR_OffHand);
	qc::VR_HandGrenade_HandFrame (G->cVR_OffHand);
	// VR_Reload_PlayerFrame(); // what the ammo pouch gives and shows (vr_reload.qc)
	qc::VR_Reload_PlayerFrame ();
	// VR_Reload_HandFrame(cVR_MainHand); // a round taken from the ammo pouch on the belt (vr_reload.qc)
	qc::VR_Reload_HandFrame (G->TRUE_);
	// VR_Reload_HandFrame(cVR_OffHand);
	qc::VR_Reload_HandFrame (G->cVR_OffHand);
	qc::mpwpnHolsterFrame (game::self (), G->TRUE_); // (mpwpnhands: a gun taken from another player's holster)
	qc::mpwpnHolsterFrame (game::self (), G->cVR_OffHand);
	// VR_RevGrip_HandFrame(cVR_MainHand); // a sword's or dagger's eject button flips its grip, blade down (vr_revgrip.qc)
	qc::VR_RevGrip_HandFrame (game::self (), G->TRUE_);
	// VR_RevGrip_HandFrame(cVR_OffHand);
	qc::VR_RevGrip_HandFrame (game::self (), G->cVR_OffHand);
	// VR_FlatDual_Frame(); // flat-screen play's dual reload: one gun holstered while the free hand reloads the other (vr_flatdualreload.qc)
	qc::VR_FlatDual_Frame ();
	// VR_FlatReload_HandFrame(cVR_MainHand); // flat-screen play's reload: R, the empty clip, the trip to the hip (vr_flatreload.qc)
	qc::VR_FlatReload_HandFrame (G->TRUE_);
	// VR_FlatReload_HandFrame(cVR_OffHand);
	qc::VR_FlatReload_HandFrame (G->cVR_OffHand);
	// VR_FlatGrenade_Frame(); // flat-screen play's quick grenade: G, the pouch, the arming, the wind-up and the throw (vr_flatgrenade.qc)
	qc::VR_FlatGrenade_Frame ();
	// VR_FlatThrow_Frame(); // flat-screen play's throw/drop key: B's tap-drop and wind-up throw (vr_flatgrenade.qc)
	qc::VR_FlatThrow_Frame ();
	// VR_FlatGrab_Frame();  // flat-screen play's Grab / Pull key: H's carried/ragdoll hold sync (vr_flatgrab.qc)
	qc::VR_FlatGrab_Frame ();
	// UpdateHolsterHover(self);
	qc::UpdateHolsterHover (G->self);
	// if(VRGet2HAiming(self))
	if (!((!(float)((int)E (G->self)->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
	{
		// self.last_2h_time = time;
		game::self ().set (&qfields::last_2h_time, G->time);
	}
	// VRWeightWrenchFrame(cVR_MainHand);
	qc::VRWeightWrenchFrame (G->TRUE_);
	// VRWeightWrenchFrame(cVR_OffHand);
	qc::VRWeightWrenchFrame (G->cVR_OffHand);
	// self.offhand_attack_finished, self.offhand_hotspot, self.attack_finished);
	qc::DoHandImpl (G->self,
	                G->cVR_OffHand,
	                E (G->self)->weapon2,
	                E (G->self)->weaponflags2,
	                E (G->self)->offhand_attack_finished,
	                E (G->self)->offhand_hotspot,
	                E (G->self)->attack_finished);
	// self.attack_finished, self.mainhand_hotspot, self.offhand_attack_finished);
	qc::DoHandImpl (G->self,
	                G->TRUE_,
	                E (G->self)->weapon,
	                E (G->self)->weaponflags,
	                E (G->self)->attack_finished,
	                E (G->self)->mainhand_hotspot,
	                E (G->self)->offhand_attack_finished);
	// W_Frame_Forcegrab();
	qc::W_Frame_Forcegrab (game::self ());
	// VR_MagHolster_Frame(); // magnetic holsters: binds, and the bound weapons' way home (vr_magholster.qc)
	qc::VR_MagHolster_Frame (game::self ());
	// }
}

// vr_wpnholster.qc:2001
void SuperDamageSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SuperDamageSound);
	// VR_QuadSound(self, "a shot");
	qc::VR_QuadSound (self, qstr::a_shot);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void getHolsterWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::getHolsterWeapon (game::self (), F (OFS_PARM0));
}
void setHolsterWeapon ()
{
	float* const qg = qcvm->globals;
	qc::setHolsterWeapon (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void setHolsterWeaponModel ()
{
	float* const qg = qcvm->globals;
	qc::setHolsterWeaponModel (game::self (), F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void getHolsterWeaponFlags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::getHolsterWeaponFlags (game::self (), F (OFS_PARM0));
}
void setHolsterWeaponFlags ()
{
	float* const qg = qcvm->globals;
	qc::setHolsterWeaponFlags (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void isReloadHolsterHotspot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::isReloadHolsterHotspot (F (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2)));
}
void forcegrabbable_think_impl ()
{
	float* const qg = qcvm->globals;
	qc::forcegrabbable_think_impl (game::self ());
	QCPP_DONEG ();
}
void forcegrabbable_think ()
{
	float* const qg = qcvm->globals;
	qc::forcegrabbable_think (game::self ());
	QCPP_DONEG ();
}
void wpnthrow_think ()
{
	float* const qg = qcvm->globals;
	qc::wpnthrow_think ();
	QCPP_DONEG ();
}
void forcegrabbable_touch ()
{
	float* const qg = qcvm->globals;
	qc::forcegrabbable_touch ();
	QCPP_DONEG ();
}
void wpnthrow_touch ()
{
	float* const qg = qcvm->globals;
	qc::wpnthrow_touch ();
	QCPP_DONEG ();
}
void wpnthrow_handtouch_impl ()
{
	float* const qg = qcvm->globals;
	qc::wpnthrow_handtouch_impl (F (OFS_PARM0), I (OFS_PARM1), I (OFS_PARM2), I (OFS_PARM3), I (OFS_PARM4));
	QCPP_DONEG ();
}
void wpnthrow_midair_catch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::wpnthrow_midair_catch (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void wpnthrow_handtouch_ent_hand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::wpnthrow_handtouch_ent_hand (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void wpnthrow_handtouch_ent ()
{
	float* const qg = qcvm->globals;
	qc::wpnthrow_handtouch_ent (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void wpnthrow_handtouch ()
{
	float* const qg = qcvm->globals;
	qc::wpnthrow_handtouch ();
	QCPP_DONEG ();
}
void VRGetHolsterName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VRGetHolsterName (F (OFS_PARM0)).id ();
}
void VRIsHolsterHovered ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsHolsterHovered (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VRSetHolsterHovered ()
{
	float* const qg = qcvm->globals;
	qc::VRSetHolsterHovered (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VRIsHolsterPrevHovered ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsHolsterPrevHovered (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void UpdateHolsterHover ()
{
	float* const qg = qcvm->globals;
	qc::UpdateHolsterHover (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VRHolsterHaptic ()
{
	float* const qg = qcvm->globals;
	qc::VRHolsterHaptic (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VRHolsterHapticBuzz ()
{
	float* const qg = qcvm->globals;
	qc::VRHolsterHapticBuzz (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void SetThrownWeaponMetalNoiseOnTouch ()
{
	float* const qg = qcvm->globals;
	qc::SetThrownWeaponMetalNoiseOnTouch (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void GetThrownWeaponMetalNoiseOnTouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GetThrownWeaponMetalNoiseOnTouch (Ent (I (OFS_PARM0)));
}
void SetThrownWeaponDisappearOnHit ()
{
	float* const qg = qcvm->globals;
	qc::SetThrownWeaponDisappearOnHit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void GetThrownWeaponDisappearOnHit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GetThrownWeaponDisappearOnHit (Ent (I (OFS_PARM0)));
}
void SetThrownWeaponDealDamage ()
{
	float* const qg = qcvm->globals;
	qc::SetThrownWeaponDealDamage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void GetThrownWeaponDealDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GetThrownWeaponDealDamage (Ent (I (OFS_PARM0)));
}
void SetThrownWeaponBaseDamage ()
{
	float* const qg = qcvm->globals;
	qc::SetThrownWeaponBaseDamage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void GetThrownWeaponBaseDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GetThrownWeaponBaseDamage (Ent (I (OFS_PARM0)));
}
void SetThrownWeaponTimeout ()
{
	float* const qg = qcvm->globals;
	qc::SetThrownWeaponTimeout (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void GetThrownWeaponTimeout ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GetThrownWeaponTimeout (Ent (I (OFS_PARM0)));
}
void MakeGrabbable ()
{
	float* const qg = qcvm->globals;
	qc::MakeGrabbable (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void LegacyThrowVelocity ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::LegacyThrowVelocity (F (OFS_PARM0), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void LegacyThrowSpin ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::LegacyThrowSpin (QV (OFS_PARM0), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VRMetersToUnits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRMetersToUnits ();
}
void VR_Throw_Gravity ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Throw_Gravity ();
}
void VR_Throw_GravityScale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Throw_GravityScale ();
}
void VR_Throw_DmgSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Throw_DmgSpeed ();
}
void randomVec ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::randomVec (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void CreateWeaponDrop ()
{
	float* const qg = qcvm->globals;
	qc::CreateWeaponDrop (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_DeathDropOf ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_DeathDropOf (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)), F (OFS_PARM4))
	                     .ofs ();
}
void VR_DeathDrops ()
{
	float* const qg = qcvm->globals;
	qc::VR_DeathDrops (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void CreateAmmoBoxWeaponDrop ()
{
	float* const qg = qcvm->globals;
	qc::CreateAmmoBoxWeaponDrop (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void getWeaponMode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::getWeaponMode ();
}
void VRAngleBetween ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRAngleBetween (QV (OFS_PARM0), QV (OFS_PARM1));
}
void VRThrowAssist ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VRThrowAssist (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VRThrowSpinCapped ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VRThrowSpinCapped (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_Throw_WeaponVel ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Throw_WeaponVel (F (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4));
	QSETV (OFS_RETURN, r);
}
void DropWeaponInHandScaled ()
{
	float* const qg = qcvm->globals;
	qc::DropWeaponInHandScaled (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void DropWeaponInHand ()
{
	float* const qg = qcvm->globals;
	qc::DropWeaponInHand (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VRPutWeaponInHolster ()
{
	float* const qg = qcvm->globals;
	qc::VRPutWeaponInHolster (game::self (),
	                          Ent (I (OFS_PARM0)),
	                          F (OFS_PARM1),
	                          F (OFS_PARM2),
	                          F (OFS_PARM3),
	                          F (OFS_PARM4),
	                          Ent (I (OFS_PARM5)));
	QCPP_DONEG ();
}
void VRReloadWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VRReloadWeapon (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VRUnloadWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VRUnloadWeapon (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VRTryReloadWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VRTryReloadWeapon (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VRTryUnloadWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VRTryUnloadWeapon (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VRWeaponLoadProtected ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRWeaponLoadProtected (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VRWeaponGivenHeld ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRWeaponGivenHeld (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Scene_HoldGiven ()
{
	float* const qg = qcvm->globals;
	qc::VR_Scene_HoldGiven (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRWeaponLetGo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRWeaponLetGo (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VRLetGoDropsAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRLetGoDropsAt (F (OFS_PARM0));
}
void VRWeaponLeavingHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRWeaponLeavingHand (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VRHandStopFiring ()
{
	float* const qg = qcvm->globals;
	qc::VRHandStopFiring (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRHandOffWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VRHandOffWeapon (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRTryHandOff ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRTryHandOff (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VRTakeCarriedWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VRTakeCarriedWeapon (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRWeightWrenchFrame ()
{
	float* const qg = qcvm->globals;
	qc::VRWeightWrenchFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VRHolsterRefused ()
{
	float* const qg = qcvm->globals;
	qc::VRHolsterRefused (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VRHolsterHandWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VRHolsterHandWeapon (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VRSwitchWeaponHands ()
{
	float* const qg = qcvm->globals;
	qc::VRSwitchWeaponHands (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatSwap_Passable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatSwap_Passable (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_FlatSwap_Give ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatSwap_Give (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)));
}
void VR_FlatSwapHands ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatSwapHands (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VRDrawHolsterWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VRDrawHolsterWeapon (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VRLetGoAtHolster ()
{
	float* const qg = qcvm->globals;
	qc::VRLetGoAtHolster (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void VRWeaponLetGoDone ()
{
	float* const qg = qcvm->globals;
	qc::VRWeaponLetGoDone (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void DoHandImpl ()
{
	float* const qg = qcvm->globals;
	qc::DoHandImpl (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	QCPP_DONEG ();
}
void W_Frame ()
{
	float* const qg = qcvm->globals;
	qc::W_Frame ();
	QCPP_DONEG ();
}
void SuperDamageSound ()
{
	float* const qg = qcvm->globals;
	qc::SuperDamageSound (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
