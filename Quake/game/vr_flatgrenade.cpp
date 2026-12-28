// vr_flatgrenade.cpp -- the game code of QuakeC's vr_flatgrenade.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include <initializer_list>
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_flatgrenade.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_axestick.hpp"
#include "../vr/tunables/vr_tunables_flat.hpp"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FlatThrow_ReleaseTime = 3215;
constexpr int VR_FlatThrow_FollowTime = 3216;
constexpr int VR_FlatThrow_Bits = 3217;
constexpr int VR_FlatGrenade_HandName = 3218;
constexpr int VR_FlatGrenade_SwapSlots = 3219;
constexpr int VR_FlatGrenade_SlotBits = 3220;
constexpr int VR_FlatGrenade_SlotIn = 3221;
constexpr int VR_FlatGrenade_SlotOut = 3222;
constexpr int VR_FlatGrenade_HandBusy = 3223;
constexpr int VR_FlatGrenade_Set = 3224;
constexpr int VR_FlatGrenade_Cancel = 3225;
constexpr int VR_FlatGrenade_OnGrip = 3226;
constexpr int VR_FlatGrenade_HandFree = 3227;
constexpr int VR_FlatGrenade_Choose = 3228;
constexpr int VR_FlatGrenade_PutBack = 3229;
constexpr int VR_HandGrenade_StowSlot = 3230;
constexpr int VR_HandGrenade_Stow = 3231;
constexpr int VR_FlatGrenade_Key = 3232;
constexpr int VR_Wheel_GrenadeSlot = 3233;
constexpr int VR_Wheel_Grenade = 3234;
constexpr int VR_Wheel_TestHeld = 3235;
constexpr int VR_Wheel_TestStow = 3236;
constexpr int VR_FlatThrow_FromShifted = 3237;
constexpr int VR_FlatThrow_From = 3238;
constexpr int VR_FlatGrenade_Speed = 3239;
constexpr int VR_FlatGrenade_Up = 3240;
constexpr int VR_FlatGrenade_Throw = 3241;
constexpr int VR_FlatGrenade_LetGo = 3242;
constexpr int VR_FlatGrenade_Adopt = 3243;
constexpr int VR_FlatGrenade_Owns = 3244;
constexpr int VR_FlatGrenade_SwapBusy = 3245;
constexpr int VR_FlatGrenade_HandsSwapped = 3246;
constexpr int VR_FlatGrenade_Frame = 3247;
constexpr int VR_FlatGrenade_FrameSlot = 3248;
constexpr int VR_FlatThrow_Rounds = 3249;
constexpr int VR_FlatThrow_Set = 3250;
constexpr int VR_FlatThrow_WindsUp = 3251;
constexpr int VR_FlatThrow_WindsUpWeapon = 3252;
constexpr int VR_FlatThrow_What = 3253;
constexpr int VR_FlatThrow_Choose = 3254;
constexpr int VR_FlatThrow_BeginWind = 3255;
constexpr int VR_FlatThrow_Press = 3256;
constexpr int VR_FlatThrow_SetHand = 3257;
constexpr int VR_FlatThrow_Drop = 3258;
constexpr int VR_FlatThrow_Speed = 3259;
constexpr int VR_FlatThrow_Up = 3260;
constexpr int VR_FlatThrow_RagVel = 3261;
constexpr int VR_FlatThrow_Throw = 3262;
constexpr int VR_FlatThrow_Release = 3263;
constexpr int VR_FlatThrow_Cancel = 3264;
constexpr int VR_FlatThrow_Guides = 3265;
constexpr int VR_FlatThrow_StillHeld = 3266;
constexpr int VR_Throw_ArcEnd = 3267;
constexpr int VR_FlatThrow_Aim = 3268;
constexpr int VR_FlatThrow_WatchHit = 3269;
constexpr int VR_FlatThrow_Frame = 3270;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm armed {57471}; // "armed"
constexpr game::StrImm at_rest {57549}; // "at rest"
constexpr game::StrImm cluster {57481}; // "CLUSTER"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm dropped {57357}; // "dropped"
constexpr game::StrImm dud {57502}; // "dud"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm flat_drop_ragdoll_s_dropped_by {57523}; // "flat drop: ragdoll %s dropped by the %s hand after %.2f s\n"
constexpr game::StrImm flat_drop_s_dropped_by_the {57524}; // "flat drop: %s dropped by the %s hand after %.2f s: the ha..."
constexpr game::StrImm flat_grenade_done_the_s_hand {57511}; // "flat grenade: done; the %s hand holds %s (kind %g)\n"
constexpr game::StrImm flat_grenade_g_no_free_hand {57478}; // "flat grenade: G: no free hand (main weapon %g, off weapon..."
constexpr game::StrImm flat_grenade_g_the_pouch_is {57477}; // "flat grenade: G: the pouch is empty (no rockets)\n"
constexpr game::StrImm flat_grenade_g_the_s_hand {57475}; // "flat grenade: G: the %s hand is busy with one (phase %g)\n"
constexpr game::StrImm flat_grenade_g_the_s_hand_2 {57479}; // "flat grenade: G: the %s hand goes for the pouch%s\n"
constexpr game::StrImm flat_grenade_launched_1f_deg_above {57497}; // "flat grenade: launched %.1f deg above level, %.1f above t..."
constexpr game::StrImm flat_grenade_left_the_hand_3f {57498}; // "flat grenade: left the hand %.3f s after the release, %.1..."
constexpr game::StrImm flat_grenade_let_go_of_after {57499}; // "flat grenade: let go of after %.2f s wound up: carried on..."
constexpr game::StrImm flat_grenade_s_hand_over_s {57465}; // "flat grenade: %s hand: over (%s)\n"
constexpr game::StrImm flat_grenade_the_s_hand_has {57509}; // "flat grenade: the %s hand has it (%.2f s), %g rockets left\n"
constexpr game::StrImm flat_grenade_the_s_hand_no {57510}; // "flat grenade: the %s hand no longer holds its grenade at ..."
constexpr game::StrImm flat_grenade_the_s_hand_took {57500}; // "flat grenade: the %s hand took a %s grenade (%s): as afte..."
constexpr game::StrImm flat_grenade_thrown_by_the_s {57496}; // "flat grenade: thrown by the %s hand after %.2f s wound up..."
constexpr game::StrImm flat_grenade_winding_up_2f_s {57514}; // "flat grenade: winding up, %.2f s of fuse left\n"
constexpr game::StrImm flat_swap_the_quick_grenade_now {57505}; // "flat swap: the quick grenade now the %s hand's\n"
constexpr game::StrImm flat_the_fire_button {57513}; // "flat: the fire button"
constexpr game::StrImm flat_throw_aim_v_from_v {57540}; // "flat throw: aim %v from %v at %v\n"
constexpr game::StrImm flat_throw_ammo_g_at_the {57533}; // "flat throw:   ammo %g at the wind-up, %g now; fire refuse..."
constexpr game::StrImm flat_throw_b_nothing_in_either {57522}; // "flat throw: B: nothing in either hand to drop or throw\n"
constexpr game::StrImm flat_throw_b_the_s_hand {57515}; // "flat throw: B: the %s hand winds up its grenade (%s)\n"
constexpr game::StrImm flat_throw_b_the_s_hand_2 {57517}; // "flat throw: B: the %s hand winds up %s%s (ammo %g)\n"
constexpr game::StrImm flat_throw_b_the_s_hand_3 {57521}; // "flat throw: B: the %s hand is busy with a grenade (phase ..."
constexpr game::StrImm flat_throw_cancelled_the_s_hand {57535}; // "flat throw: cancelled: the %s hand keeps its grenade (%s)\n"
constexpr game::StrImm flat_throw_cancelled_the_s_hand_2 {57537}; // "flat throw: cancelled: the %s hand keeps %s (ammo %g)\n"
constexpr game::StrImm flat_throw_first_hit_at_v {57542}; // "flat throw: first hit at %v (%s)\n"
constexpr game::StrImm flat_throw_flying_from_v_at {57541}; // "flat throw: flying from %v at %v (%s)\n"
constexpr game::StrImm flat_throw_from_v_at_v {57530}; // "flat throw:   from %v at %v (the aim %v, the eye %v)\n"
constexpr game::StrImm flat_throw_hit_from_v_at {57543}; // "flat throw: hit from %v at %v\n"
constexpr game::StrImm flat_throw_landed_s_0f_units {57547}; // "flat throw: landed: %s %.0f units level from where it lef..."
constexpr game::StrImm flat_throw_left_1f_forward_1f {57531}; // "flat throw:   left %.1f forward, %.1f right, %.1f up of t..."
constexpr game::StrImm flat_throw_left_the_hand_3f {57532}; // "flat throw:   left the hand %.3f s after the key's releas..."
constexpr game::StrImm flat_throw_path_v_at_v {57545}; // "flat throw: path %v at %v, box %v %v\n"
constexpr game::StrImm flat_throw_s_thrown_by_the {57526}; // "flat throw: %s thrown by the %s hand%s after %.2f s: the ..."
constexpr game::StrImm flat_throw_stuck_at_v_nl {57544}; // "flat throw: stuck at %v\n"
constexpr game::StrImm flat_throw_the_other_hand_let {57552}; // "flat throw: the other hand let go of the grip, %.2f s int..."
constexpr game::StrImm flat_throw_the_s_hand_let {57534}; // "flat throw: the %s hand let go of the key after %.2f s wo..."
constexpr game::StrImm flat_throw_the_s_hand_no {57525}; // "flat throw: the %s hand no longer holds what it wound up ..."
constexpr game::StrImm flat_throw_the_s_hand_s {57551}; // "flat throw: the %s hand's wind-up is over: what it held i..."
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm grenade_2 {57482}; // "GRENADE"
constexpr game::StrImm grenade_hand_g_not_put_back {57470}; // "grenade: hand %g: not put back (%s)\n"
constexpr game::StrImm grenade_hand_s_put_back_in {57473}; // "grenade: hand %s put back in the pouch by a pick for hand..."
constexpr game::StrImm held_in_both_hands {57519}; // " (held in both hands)"
constexpr game::StrImm held_in_both_hands_the_other {57520}; // " (held in both hands: the other hand lets go)"
constexpr game::StrImm it_leaves_at_0f_u_s {57529}; // "it leaves at %.0f u/s, spin %.1f rad/s\n"
constexpr game::StrImm its_grenade {57538}; // "its grenade"
constexpr game::StrImm live {57501}; // "live"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm multi_grenade {54683}; // "multi-grenade"
constexpr game::StrImm multi_rockets {54684}; // "multi-rockets"
constexpr game::StrImm no_grenade_came_out_of_the {57508}; // "no grenade came out of the pouch"
constexpr game::StrImm no_multi_rockets_for_a_grenade {57486}; // "No multi-rockets for a grenade.\n"
constexpr game::StrImm no_rockets_for_a_grenade_nl {57476}; // "No rockets for a grenade.\n"
constexpr game::StrImm not_flat_screen_play {57506}; // "not flat-screen play"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm nothing_came_out {57495}; // "nothing came out"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm off_the_weapon_s_grip {57480}; // " (off the weapon's grip)"
constexpr game::StrImm one_handed_the_other_hand_let {57528}; // " (one-handed: the other hand let go)"
constexpr game::StrImm put_back_in_the_pouch {57343}; // "put back in the pouch"
constexpr game::StrImm put_back_in_the_pouch_by {57474}; // "put back in the pouch by a pick"
constexpr game::StrImm rockets {54058}; // "rockets"
constexpr game::StrImm still_moving {57550}; // "still moving"
constexpr game::StrImm stow {57466}; // "stow"
constexpr game::StrImm stuck {57548}; // "stuck"
constexpr game::StrImm taken_from_the_pouch {57494}; // "taken from the pouch"
constexpr game::StrImm that_hand_carries_something_drop_it {57334}; // "That hand carries something: drop it first.\n"
constexpr game::StrImm the_fire_button_arms_it {57504}; // "the fire button arms it"
constexpr game::StrImm the_fire_button_throws_it {57503}; // "the fire button throws it"
constexpr game::StrImm the_grenade_is_armed_throw_it {57468}; // "The grenade is armed: throw it or drop it.\n"
constexpr game::StrImm the_grenade_left_the_hand {57512}; // "the grenade left the hand"
constexpr game::StrImm the_hand_took_something_else {57507}; // "the hand took something else"
constexpr game::StrImm the_pouch_is_full {57472}; // "the pouch is full"
constexpr game::StrImm the_pouch_is_full_throw_the {57469}; // "The pouch is full: throw the grenade or drop it.\n"
constexpr game::StrImm the_trip_to_the_pouch_called {57467}; // "the trip to the pouch called off: a pick of the weapon wh..."
constexpr game::StrImm throw_ {54258}; // "throw"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm two_handed {57527}; // " (two-handed)"
constexpr game::StrImm unarmed {57536}; // "unarmed"
constexpr game::StrImm unarmed_a_dud {57516}; // "unarmed: a dud"
constexpr game::StrImm vr_grenade_pouch_wav {54680}; // "vr/grenade_pouch.wav"
constexpr game::StrImm vr_pack_full_wav {54265}; // "vr/pack_full.wav"
constexpr game::StrImm weapon_g {57518}; // "weapon %g"
constexpr game::StrImm weapon_wheel_hand_g_s_its {57490}; // "weapon wheel: hand %g, %s: its weapon stays (not holstere..."
constexpr game::StrImm weapon_wheel_hand_g_s_no {57483}; // "weapon wheel: hand %g, %s: no grenade pouch\n"
constexpr game::StrImm weapon_wheel_hand_g_s_s {57493}; // "weapon wheel: hand %g, %s: %s\n"
constexpr game::StrImm weapon_wheel_hand_g_s_the {57484}; // "weapon wheel: hand %g, %s: the one held put back\n"
constexpr game::StrImm weapon_wheel_hand_g_s_the_2 {57485}; // "weapon wheel: hand %g, %s: the one held put back, swapped\n"
constexpr game::StrImm weapon_wheel_hand_g_s_the_3 {57487}; // "weapon wheel: hand %g, %s: the pouch is empty\n"
constexpr game::StrImm weapon_wheel_hand_g_s_the_4 {57488}; // "weapon wheel: hand %g, %s: the %s hand is busy with one (..."
constexpr game::StrImm weapon_wheel_hand_g_s_the_5 {57489}; // "weapon wheel: hand %g, %s: the hand carries something\n"
constexpr game::StrImm weapon_wheel_hand_g_s_the_6 {57491}; // "weapon wheel: hand %g, %s: the hand is not free\n"
constexpr game::StrImm weapon_wheel_hand_g_s_the_7 {57492}; // "weapon wheel: hand %g, %s: the hand goes for the pouch\n"
constexpr game::StrImm what_it_holds {57539}; // "what it holds"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_flatgrenade.qc:56
float VR_FlatThrow_ReleaseTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_ReleaseTime);
	// return min(0.5, max(0, cvar_hget(cvarh_vr_flat_throw_release_time)));
	F (OFS_PARM0) = G->cvarh_vr_flat_throw_release_time;
	QCPP_BUILTIN (217336, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (217339, 2, 58); // max
	F (OFS_PARM0) = 0.5f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (217342, 2, 57); // min
	return F (OFS_RETURN);
}

// vr_flatgrenade.qc:62
float VR_FlatThrow_FollowTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_FollowTime);
	float t0, t1;
	// return max(max(0.02, cvar_hget(cvarh_vr_flat_throw_follow_time)), VR_FlatThrow_ReleaseTime() + 0.02);
	t0 = qbi::max_ (0.0199999996f, qbi::cvar_hget (G->cvarh_vr_flat_throw_follow_time));
	t1 = qc::VR_FlatThrow_ReleaseTime () + 0.0199999996f;
	return qbi::max_ (t0, t1);
}

// vr_flatgrenade.qc:86
float VR_FlatThrow_Bits (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Bits);
	float ternary, ternary_77500, t0;
	// if(!self.vr_flatthrow_phase)
	if (!QI (self->vr_flatthrow_phase))
	{
		// return 0;
		return 0.0f;
	}
	// return self.vr_flatthrow_phase * 16 + (self.vr_flatthrow_hand == cVR_MainHand ? 64 : 0) + (self.vr_flatthrow_both ? 128 : 0);
	t0 = self->vr_flatthrow_phase * 16.0f;
	if (self->vr_flatthrow_hand == qk::cVR_MainHand)
	{
		ternary = 64.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	t0 = t0 + ternary;
	if (self->vr_flatthrow_both != 0.0f)
	{
		ternary_77500 = 128.0f;
	}
	else
	{
		ternary_77500 = 0.0f;
	}
	return t0 + ternary_77500;
}

// vr_flatgrenade.qc:104
Str VR_FlatGrenade_HandName (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_HandName);
	int ternary;
	// return xHand == cVR_MainHand ? "main" : "off";
	if (xHand == qk::cVR_MainHand)
	{
		ternary = qstr::main.id ();
		return Str (ternary);
	}
	ternary = qstr::off.id ();
	return Str (ternary);
}

// vr_flatgrenade.qc:126
void VR_FlatGrenade_SwapSlots (Ent self)
{
	const FnFrame frame (fnum::VR_FlatGrenade_SwapSlots);
	float f;
	int e;
	// float f = self.vr_flatgren_phase; self.vr_flatgren_phase = self.vr_flatgren2_phase; self.vr_flatgren2_phase = f;
	f = self->vr_flatgren_phase;
	self.set (&qfields::vr_flatgren_phase, self->vr_flatgren2_phase);
	self.set (&qfields::vr_flatgren2_phase, f);
	// f = self.vr_flatgren_hand; self.vr_flatgren_hand = self.vr_flatgren2_hand; self.vr_flatgren2_hand = f;
	f = self->vr_flatgren_hand;
	self.set (&qfields::vr_flatgren_hand, self->vr_flatgren2_hand);
	self.set (&qfields::vr_flatgren2_hand, f);
	// f = self.vr_flatgren_at; self.vr_flatgren_at = self.vr_flatgren2_at; self.vr_flatgren2_at = f;
	f = self->vr_flatgren_at;
	self.set (&qfields::vr_flatgren_at, self->vr_flatgren2_at);
	self.set (&qfields::vr_flatgren2_at, f);
	// f = self.vr_flatgren_btn; self.vr_flatgren_btn = self.vr_flatgren2_btn; self.vr_flatgren2_btn = f;
	f = self->vr_flatgren_btn;
	self.set (&qfields::vr_flatgren_btn, self->vr_flatgren2_btn);
	self.set (&qfields::vr_flatgren2_btn, f);
	// f = self.vr_flatgren_bykey; self.vr_flatgren_bykey = self.vr_flatgren2_bykey; self.vr_flatgren2_bykey = f;
	f = self->vr_flatgren_bykey;
	self.set (&qfields::vr_flatgren_bykey, self->vr_flatgren2_bykey);
	self.set (&qfields::vr_flatgren2_bykey, f);
	// f = self.vr_flatgren_launch; self.vr_flatgren_launch = self.vr_flatgren2_launch; self.vr_flatgren2_launch = f;
	f = self->vr_flatgren_launch;
	self.set (&qfields::vr_flatgren_launch, self->vr_flatgren2_launch);
	self.set (&qfields::vr_flatgren2_launch, f);
	// f = self.vr_flatgren_held; self.vr_flatgren_held = self.vr_flatgren2_held; self.vr_flatgren2_held = f;
	f = self->vr_flatgren_held;
	self.set (&qfields::vr_flatgren_held, self->vr_flatgren2_held);
	self.set (&qfields::vr_flatgren2_held, f);
	// f = self.vr_hgren_want; self.vr_hgren_want = self.vr_flatgren2_want; self.vr_flatgren2_want = f;
	f = self->vr_hgren_want;
	self.set (&qfields::vr_hgren_want, self->vr_flatgren2_want);
	self.set (&qfields::vr_flatgren2_want, f);
	// entity e = self.vr_flatgren_ent; self.vr_flatgren_ent = self.vr_flatgren2_ent; self.vr_flatgren2_ent = e;
	e = self->vr_flatgren_ent.ofs ();
	self.set (&qfields::vr_flatgren_ent, self->vr_flatgren2_ent);
	self.set (&qfields::vr_flatgren2_ent, Ent (e));
	// };
}

// vr_flatgrenade.qc:141
float VR_FlatGrenade_SlotBits (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_SlotBits);
	float a, ternary, ternary_77501, b, ternary_77503, ternary_77504, t0;
	// float a = self.vr_flatgren_phase ? self.vr_flatgren_phase + (self.vr_flatgren_hand == cVR_MainHand ? 8 : 0) : 0;
	if (self->vr_flatgren_phase != 0.0f)
	{
		t0 = self->vr_flatgren_phase;
		if (self->vr_flatgren_hand == qk::cVR_MainHand)
		{
			ternary = 8.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		ternary_77501 = t0 + ternary;
	}
	else
	{
		ternary_77501 = 0.0f;
	}
	a = ternary_77501;
	// float b = self.vr_flatgren2_phase ? self.vr_flatgren2_phase + (self.vr_flatgren2_hand == cVR_MainHand ? 8 : 0) : 0;
	if (self->vr_flatgren2_phase != 0.0f)
	{
		t0 = self->vr_flatgren2_phase;
		if (self->vr_flatgren2_hand == qk::cVR_MainHand)
		{
			ternary_77503 = 8.0f;
		}
		else
		{
			ternary_77503 = 0.0f;
		}
		ternary_77504 = t0 + ternary_77503;
	}
	else
	{
		ternary_77504 = 0.0f;
	}
	b = ternary_77504;
	// return a + b * 2048;
	return a + (b * 2048.0f);
}

// vr_flatgrenade.qc:150
float VR_FlatGrenade_SlotIn (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_SlotIn);
	float t0, t1;
	// if(self.vr_flatgren_phase && self.vr_flatgren_hand != xHand)
	t0 = self->vr_flatgren_phase;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->vr_flatgren_hand != xHand;
	}
	if (t0 && t1)
	{
		// VR_FlatGrenade_SwapSlots();
		qc::VR_FlatGrenade_SwapSlots (self);
		// return TRUE;
		return 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_flatgrenade.qc:160
void VR_FlatGrenade_SlotOut (Ent self, float xSwapped)
{
	const FnFrame frame (fnum::VR_FlatGrenade_SlotOut);
	float t0;
	// if(xSwapped)
	if (xSwapped != 0.0f)
	{
		// VR_FlatGrenade_SwapSlots();
		qc::VR_FlatGrenade_SwapSlots (self);
	}
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = qc::VR_FlatGrenade_SlotBits (self);
	t0 = t0 + qc::VR_FlatThrow_Bits (self);
	t0 = t0 + qc::VR_FlatGrab_Bits (self);
	self.set (&qfields::vr_flatgren, t0);
	// };
}

// vr_flatgrenade.qc:170
float VR_FlatGrenade_HandBusy (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_HandBusy);
	float t0, t1, t2;
	// return (self.vr_flatgren_phase && self.vr_flatgren_hand == xHand) ||
	t0 = self->vr_flatgren_phase;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->vr_flatgren_hand == xHand;
	}
	t0 = t0 && t1;
	if (!QI (t0))
	{
		// (self.vr_flatgren2_phase && self.vr_flatgren2_hand == xHand);
		t1 = self->vr_flatgren2_phase;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = self->vr_flatgren2_hand == xHand;
		}
		t1 = t1 && t2;
	}
	return t0 || t1;
}

// vr_flatgrenade.qc:176
void VR_FlatGrenade_Set (Ent self, float xPhase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Set);
	int t0;
	// self.vr_flatgren_phase = xPhase;
	self.set (&qfields::vr_flatgren_phase, xPhase);
	// self.vr_flatgren_at = time;
	self.set (&qfields::vr_flatgren_at, G->time);
	// self.vr_flatgren_bykey = FALSE;
	self.set (&qfields::vr_flatgren_bykey, 0.0f);
	// if(xPhase != VR_FLATGREN_THROWN)
	if (xPhase != qk::VR_FLATGREN_THROWN)
	{
		// self.vr_flatgren_launch = 0;
		self.set (&qfields::vr_flatgren_launch, 0.0f);
	}
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = QI (qc::VR_FlatGrenade_SlotBits (self));
	t0 = QI (QF (t0) + qc::VR_FlatThrow_Bits (self));
	t0 = QI (QF (t0) + qc::VR_FlatGrab_Bits (self));
	self.set (&qfields::vr_flatgren, QF (t0));
	// };
}

// vr_flatgrenade.qc:188
void VR_FlatGrenade_Cancel (Ent self, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Cancel);
	// if(self.vr_flatgren_phase)
	if (self->vr_flatgren_phase != 0.0f)
	{
		// dprint(sprintf("flat grenade: %s hand: over (%s)\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand), xWhy));
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).id ();
		bi::dprint (bi::sprintf (qstr::flat_grenade_s_hand_over_s, F (OFS_RETURN), xWhy));
	}
	// self.vr_flatgren_ent = world;
	self.set (&qfields::vr_flatgren_ent, G->world);
	// self.vr_hgren_want = 0; // (a wheel's kind never outlives its trip)
	self.set (&qfields::vr_hgren_want, 0.0f);
	// VR_FlatGrenade_Set(VR_FLATGREN_NONE);
	qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_NONE);
	// };
}

// vr_flatgrenade.qc:201
float VR_FlatGrenade_OnGrip (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_OnGrip);
	float t11 = F (77511); // (read before written on a path: the VM's slot)
	float t16 = F (82287); // (read before written on a path: the VM's slot)
	float t3;
	// return VRGet2HAiming(self) && VRIsHandWeaponless(self, xHand) && !VRIsHandWeaponless(self, VRGetOtherHand(xHand)) &&
	t3 = !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
	if (t3 != 0.0f)
	{
		t11 = ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f;
	}
	t3 = t3 && t11;
	if (QI (t3))
	{
		t16 = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
		t16 = !(((self->weapon * (t16 != 0.0f)) + (self->weapon2 * (t16 == 0.0f))) == 0.0f);
	}
	t3 = t3 && t16;
	if (QI (t3))
	{
		// VR_Carry_Held(self, xHand) == world;
		I (OFS_RETURN) = qc::VR_Carry_Held (self, xHand).ofs ();
		t16 = I (OFS_RETURN) == G->world.ofs ();
	}
	return t3 && t16;
}

// vr_flatgrenade.qc:209
float VR_FlatGrenade_HandFree (Ent self, float xHand, float xGrip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_HandFree);
	float t2;
	// if(VR_FlatReload_Busy(self, VRGetOtherHand(xHand)) || VR_FlatReload_Busy(self, xHand))
	t2 = qc::VR_FlatReload_Busy (self, (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand));
	if (!(t2 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_FlatReload_Busy (self, xHand);
	}
	if (t2 || F (OFS_RETURN))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(xGrip)
	if (xGrip != 0.0f)
	{
		// return VR_FlatGrenade_OnGrip(xHand) && VR_Hand_Free(self, xHand, VR_HANDFREE_GUNGRIP);
		t2 = qc::VR_FlatGrenade_OnGrip (self, xHand);
		if (t2 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Hand_Free (self, xHand, qk::VR_HANDFREE_GUNGRIP);
		}
		return t2 && F (OFS_RETURN);
	}
	// return !VR_FlatGrenade_OnGrip(xHand) && VR_HandGrenade_PouchHandEmpty(self, xHand);
	t2 = !qc::VR_FlatGrenade_OnGrip (self, xHand);
	if (QI (t2))
	{
		F (OFS_RETURN) = qc::VR_HandGrenade_PouchHandEmpty (self, xHand);
	}
	return t2 && F (OFS_RETURN);
}

// vr_flatgrenade.qc:224
float VR_FlatGrenade_Choose (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Choose);
	float t8 = F (82300); // (read before written on a path: the VM's slot)
	float t0, t5, t7;
	// if(!VRIsHandWeaponless(self, cVR_MainHand) && !VRIsHandWeaponless(self, cVR_OffHand))
	t0 = self->weapon;
	t7 = !((t0 + (self->weapon2 * 0.0f)) == 0.0f);
	if (QI (t7))
	{
		t5 = self->weapon2;
		t8 = !(((self->weapon * 0.0f) + t5) == 0.0f);
	}
	if (t7 && t8)
	{
		// return -1;
		return -1.0f;
	}
	// if(VR_FlatGrenade_HandFree(cVR_MainHand, FALSE)) { return cVR_MainHand; }
	t7 = qc::VR_FlatGrenade_HandFree (self, qk::cVR_MainHand, 0.0f) != 0.0f;
	if (QI (t7))
	{
		return qk::cVR_MainHand;
	}
	// if(VR_FlatGrenade_HandFree(cVR_OffHand, FALSE)) { return cVR_OffHand; }
	t7 = qc::VR_FlatGrenade_HandFree (self, 0.0f, 0.0f) != 0.0f;
	if (QI (t7))
	{
		return 0.0f;
	}
	// if(VR_FlatGrenade_HandFree(cVR_OffHand, TRUE)) { return cVR_OffHand; }
	t7 = qc::VR_FlatGrenade_HandFree (self, 0.0f, 1.0f) != 0.0f;
	if (QI (t7))
	{
		return 0.0f;
	}
	// if(VR_FlatGrenade_HandFree(cVR_MainHand, TRUE)) { return cVR_MainHand; }
	t7 = qc::VR_FlatGrenade_HandFree (self, qk::cVR_MainHand, 1.0f) != 0.0f;
	if (QI (t7))
	{
		return qk::cVR_MainHand;
	}
	// return -1;
	return -1.0f;
}

// vr_flatgrenade.qc:238
void VR_FlatGrenade_PutBack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_PutBack);
	const Ent self = game::self ();
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	float h, t0;
	int g_;
	// entity g = self.vr_flatgren_ent;
	g_ = self->vr_flatgren_ent.ofs ();
	// float h = self.vr_flatgren_hand;
	h = self->vr_flatgren_hand;
	// if(g == world || VR_Carry_Held(self, h) != g || !VR_HandGrenade_Unarmed(g) ||
	t0 = g_ == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = qc::VR_Carry_Held (G->self, h).ofs () != g_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_HandGrenade_Unarmed (Ent (g_));
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// VR_HandGrenade_Ammo(self, g) + 1 > VR_HandGrenade_MaxAmmo(self, g))
		t1 = qc::VR_HandGrenade_Ammo (G->self, Ent (g_)) + 1.0f;
		t1 = t1 > qc::VR_HandGrenade_MaxAmmo (G->self, Ent (g_));
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// VR_Hand_Release(self, h, "stow");
	qc::VR_Hand_Release (G->self, h, qstr::stow);
	// g.carry_player = world;
	Ent (g_).set (&qfields::carry_player, G->world);
	// VR_HandGrenade_AmmoBack(self, g);
	qc::VR_HandGrenade_AmmoBack (G->self, Ent (g_));
	// VR_HandGrenade_AmmoChanged(self);
	qc::VR_HandGrenade_AmmoChanged (G->self);
	// sound(self, VRGetHandChannel(h), "vr/grenade_pouch.wav", 0.6, ATTN_NORM);
	qc::sound (G->self,
	           (qk::CHAN_HAND * (h != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (h == qk::cVR_OffHand)),
	           qstr::vr_grenade_pouch_wav,
	           0.600000024f,
	           qk::ATTN_NORM);
	// remove(g);
	bi::remove (Ent (g_));
	// VR_FlatGrenade_Cancel("put back in the pouch");
	qc::VR_FlatGrenade_Cancel (self, qstr::put_back_in_the_pouch);
	// };
}

// vr_flatgrenade.qc:265
float VR_HandGrenade_StowSlot (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_StowSlot);
	const Ent self = game::self ();
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	float flat, t0, t6, t7;
	int g_, why, ternary, ternary_77504, ternary_77505;
	// if(self.vr_flatgren_phase == VR_FLATGREN_FETCH && self.vr_flatgren_hand == xHand)
	t0 = self->vr_flatgren_phase == qk::VR_FLATGREN_FETCH;
	if (QI (t0))
	{
		t1 = self->vr_flatgren_hand == xHand;
	}
	if (t0 && t1)
	{
		// VR_FlatGrenade_Cancel("the trip to the pouch called off: a pick of the weapon wheel or the holster menu");
		qc::VR_FlatGrenade_Cancel (self, qstr::the_trip_to_the_pouch_called);
		// return TRUE;
		return 1.0f;
	}
	// entity g = VR_Carry_Held(self, xHand);
	g_ = qc::VR_Carry_Held (G->self, xHand).ofs ();
	// if(g == world || !g.vr_hgren)
	t0 = g_ == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = !E (g_)->vr_hgren;
	}
	if (t0 || t1)
	{
		// return TRUE;
		return 1.0f;
	}
	// string why = string_null;
	why = G->string_null.id ();
	// if(g.vr_hgren_armed)
	if (E (g_)->vr_hgren_armed != 0.0f)
	{
		// why = "The grenade is armed: throw it or drop it.\n";
		why = qstr::the_grenade_is_armed_throw_it.id ();
		// else if(VR_HandGrenade_Ammo(self, g) + 1 > VR_HandGrenade_MaxAmmo(self, g))
	}
	else
	{
		t0 = qc::VR_HandGrenade_Ammo (G->self, Ent (g_)) + 1.0f;
		t0 = t0 > qc::VR_HandGrenade_MaxAmmo (G->self, Ent (g_));
		if (QI (t0))
		{
			// why = "The pouch is full: throw the grenade or drop it.\n";
			why = qstr::the_pouch_is_full_throw_the.id ();
		}
		// if(why != string_null)
	}
	if (QI (QCPP_SNE (why, G->string_null)))
	{
		// vr_hgren_stow_refused++;
		G->vr_hgren_stow_refused = G->vr_hgren_stow_refused + 1.0f;
		// sprint(self, why);
		qc::sprint (G->self, Str (why));
		// sound(self, VRGetHandChannel(xHand), "vr/pack_full.wav", 0.7, ATTN_NORM);
		qc::sound (G->self,
		           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		           qstr::vr_pack_full_wav,
		           0.699999988f,
		           qk::ATTN_NORM);
		// VR_HandGrenade_Haptic(self, xHand, 0.12, 30, 0.8);
		qc::VR_HandGrenade_Haptic (G->self, xHand, 0.119999997f, 30.0f, 0.800000012f);
		// dprint(sprintf("grenade: hand %g: not put back (%s)\n", xHand, g.vr_hgren_armed ? "armed" : "the pouch is full"));
		if (E (g_)->vr_hgren_armed != 0.0f)
		{
			ternary = qstr::armed.id ();
		}
		else
		{
			ternary = qstr::the_pouch_is_full.id ();
		}
		bi::dprint (bi::sprintf (qstr::grenade_hand_g_not_put_back, xHand, ternary));
		// return FALSE;
		return 0.0f;
	}
	// float flat = VR_FlatPlay(self);
	flat = qc::VR_FlatPlay (G->self);
	// VR_Hand_Release(self, xHand, "stow");
	qc::VR_Hand_Release (G->self, xHand, qstr::stow);
	// g.carry_player = world;
	Ent (g_).set (&qfields::carry_player, G->world);
	// VR_HandGrenade_AmmoBack(self, g);
	qc::VR_HandGrenade_AmmoBack (G->self, Ent (g_));
	// VR_HandGrenade_AmmoChanged(self);
	qc::VR_HandGrenade_AmmoChanged (G->self);
	// VR_Carry_HoldGiven(self, xHand, world);
	qc::VR_Carry_HoldGiven (G->self, xHand, G->world);
	// sound(self, VRGetHandChannel(xHand), "vr/grenade_pouch.wav", 0.6, ATTN_NORM);
	qc::sound (G->self,
	           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	           qstr::vr_grenade_pouch_wav,
	           0.600000024f,
	           qk::ATTN_NORM);
	// VR_HandGrenade_Haptic(self, xHand, 0.08, 90, 0.6);
	qc::VR_HandGrenade_Haptic (G->self, xHand, 0.0799999982f, 90.0f, 0.600000024f);
	// if(!flat)
	if (!QI (flat))
	{
		// VR_CollectFx_Note(g);
		qc::VR_CollectFx_Note (Ent (g_));
		// VR_CollectFx_Send(xHand, g, QVR_HS_GRENADE_POUCH); // (drawn going in: vr_collect_fx)
		qc::VR_CollectFx_Send (self, xHand, Ent (g_), qk::QVR_HS_GRENADE_POUCH);
	}
	// vr_hgren_stowed++;
	G->vr_hgren_stowed = G->vr_hgren_stowed + 1.0f;
	// dprint(sprintf("grenade: hand %s put back in the pouch by a pick for hand %g, %g %s\n", g.vr_hgren_multi ?
	if (E (g_)->vr_hgren_multi != 0.0f)
	{
		// "multi-grenade" : "grenade", xHand, VR_HandGrenade_Ammo(self, g), g.vr_hgren_multi ? "multi-rockets" : "rockets"));
		ternary_77504 = qstr::multi_grenade.id ();
	}
	else
	{
		ternary_77504 = qstr::grenade.id ();
	}
	t7 = qc::VR_HandGrenade_Ammo (G->self, Ent (g_));
	if (E (g_)->vr_hgren_multi != 0.0f)
	{
		ternary_77505 = qstr::multi_rockets.id ();
	}
	else
	{
		ternary_77505 = qstr::rockets.id ();
	}
	bi::dprint (bi::sprintf (qstr::grenade_hand_s_put_back_in, ternary_77504, xHand, t7, ternary_77505));
	// remove(g);
	bi::remove (Ent (g_));
	// if(self.vr_flatgren_phase && self.vr_flatgren_hand == xHand)
	t6 = self->vr_flatgren_phase;
	t7 = t6 != 0.0f;
	if (QI (t7))
	{
		t7 = self->vr_flatgren_hand == xHand;
	}
	if (t6 && t7)
	{
		// VR_FlatGrenade_Cancel("put back in the pouch by a pick");
		qc::VR_FlatGrenade_Cancel (self, qstr::put_back_in_the_pouch_by);
	}
	// return TRUE;
	return 1.0f;
}

// vr_flatgrenade.qc:320
float VR_HandGrenade_Stow (float xHand)
{
	const FnFrame frame (fnum::VR_HandGrenade_Stow);
	float sw, ok;
	// float sw = VR_FlatGrenade_SlotIn(xHand);
	sw = qc::VR_FlatGrenade_SlotIn (game::self (), xHand);
	// float ok = VR_HandGrenade_StowSlot(xHand);
	ok = qc::VR_HandGrenade_StowSlot (xHand);
	// VR_FlatGrenade_SlotOut(sw);
	qc::VR_FlatGrenade_SlotOut (game::self (), sw);
	// return ok;
	return ok;
}

// vr_flatgrenade.qc:329
void VR_FlatGrenade_Key ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Key);
	const Ent self = game::self ();
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float ph, h, t0, t3, t5;
	int ternary, t9;
	// if(!VR_FlatPlay(self) || !cvar_hget(cvarh_vr_flat_grenade) || self.health <= 0 || !self.ishuman)
	t0 = !qc::VR_FlatPlay (G->self);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_flat_grenade);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	if ((t0 || t1) || !self->ishuman)
	{
		// return;
		return;
	}
	// float ph = self.vr_flatgren_phase;
	ph = self->vr_flatgren_phase;
	// if(ph == VR_FLATGREN_HELD)
	if (ph == qk::VR_FLATGREN_HELD)
	{
		// VR_FlatGrenade_PutBack();
		qc::VR_FlatGrenade_PutBack ();
		// return;
		return;
	}
	// if(ph == VR_FLATGREN_FETCH || ph == VR_FLATGREN_ARMED || ph == VR_FLATGREN_WIND || self.vr_flatgren_launch)
	t0 = (ph == qk::VR_FLATGREN_FETCH) || (ph == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = t0 || (ph == qk::VR_FLATGREN_WIND);
	if (t0 || self->vr_flatgren_launch)
	{
		// dprint(sprintf("flat grenade: G: the %s hand is busy with one (phase %g)\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand), ph));
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).id ();
		bi::dprint (bi::sprintf (qstr::flat_grenade_g_the_s_hand, F (OFS_RETURN), ph));
		// return;
		return;
	}
	// if(self.ammo_rockets < 1)
	if (self->ammo_rockets < 1.0f)
	{
		// sprint(self, "No rockets for a grenade.\n");
		qc::sprint (G->self, qstr::no_rockets_for_a_grenade_nl);
		// dprint("flat grenade: G: the pouch is empty (no rockets)\n");
		bi::dprint (qstr::flat_grenade_g_the_pouch_is);
		// return;
		return;
	}
	// float h = VR_FlatGrenade_Choose();
	h = qc::VR_FlatGrenade_Choose (self);
	// if(h < 0)
	if (h < 0.0f)
	{
		// VRGetEntWeapon(self, cVR_MainHand), VRGetEntWeapon(self, cVR_OffHand), VRGet2HAiming(self)));
		t0 = self->weapon;
		t3 = t0 + (self->weapon2 * 0.0f);
		t5 = self->weapon2;
		bi::dprint (bi::sprintf (qstr::flat_grenade_g_no_free_hand,
		                         t3,
		                         (self->weapon * 0.0f) + t5,
		                         float (!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)))));
		// return;
		return;
	}
	// self.vr_flatgren_hand = h;
	self.set (&qfields::vr_flatgren_hand, h);
	// self.vr_flatgren_ent = world;
	self.set (&qfields::vr_flatgren_ent, G->world);
	// self.vr_hgren_want = 0; // (the pouch's own choice)
	self.set (&qfields::vr_hgren_want, 0.0f);
	// VR_FlatGrenade_Set(VR_FLATGREN_FETCH);
	qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_FETCH);
	// dprint(sprintf("flat grenade: G: the %s hand goes for the pouch%s\n", VR_FlatGrenade_HandName(h),
	// VR_FlatGrenade_OnGrip(h) ? " (off the weapon's grip)" : ""));
	t3 = qc::VR_FlatGrenade_HandName (h).bits ();
	t9 = QI (qc::VR_FlatGrenade_OnGrip (self, h) != 0.0f);
	if (t9)
	{
		ternary = qstr::off_the_weapon_s_grip.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::flat_grenade_g_the_s_hand_2, t3, ternary));
	// };
}

// vr_flatgrenade.qc:373
void VR_Wheel_GrenadeSlot (float xHand, float xMulti)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wheel_GrenadeSlot);
	const Ent self = game::self ();
	float t1 = F (77513); // (read before written on a path: the VM's slot)
	float t11 = F (82326); // (read before written on a path: the VM's slot)
	float same, ternary_77505, flat, ternary_77508, ternary_77509, t0, t9;
	int kind, ternary, held, ternary_77506, g_, ternary_77511;
	// string kind = xMulti ? "CLUSTER" : "GRENADE";
	if (xMulti != 0.0f)
	{
		ternary = qstr::cluster.id ();
	}
	else
	{
		ternary = qstr::grenade_2.id ();
	}
	kind = ternary;
	// if(!self.ishuman || !cvar_hget(cvarh_vr_handgrenade))
	t0 = !self->ishuman;
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_handgrenade);
	}
	if (t0 || t1)
	{
		// dprint(sprintf("weapon wheel: hand %g, %s: no grenade pouch\n", xHand, kind));
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_no, xHand, kind));
		// return;
		return;
	}
	// entity held = VR_Carry_Held(self, xHand);
	held = qc::VR_Carry_Held (G->self, xHand).ofs ();
	// if(held != world && held.vr_hgren)
	if ((held != G->world.ofs ()) && E (held)->vr_hgren)
	{
		// float same = (held.vr_hgren_multi != 0) == (xMulti != 0);
		same = (E (held)->vr_hgren_multi != 0.0f) == (xMulti != 0.0f);
		// if(!VR_HandGrenade_Stow(xHand))
		t0 = qc::VR_HandGrenade_Stow (xHand);
		if (!QI (t0))
		{
			// return;
			return;
		}
		// if(same)
		if (same != 0.0f)
		{
			// dprint(sprintf("weapon wheel: hand %g, %s: the one held put back\n", xHand, kind));
			bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the, xHand, kind));
			// return;
			return;
		}
		// dprint(sprintf("weapon wheel: hand %g, %s: the one held put back, swapped\n", xHand, kind));
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_2, xHand, kind));
		// else if(!VR_HandGrenade_Stow(xHand)) // (flat-screen play's trip to the pouch with that hand: called off, another kind asked)
	}
	else
	{
		t0 = qc::VR_HandGrenade_Stow (xHand);
		if (!QI (t0))
		{
			// return;
			return;
		}
		// if((xMulti ? self.ammo_multi_rockets : self.ammo_rockets) < 1)
	}
	if (xMulti != 0.0f)
	{
		ternary_77505 = self->ammo_multi_rockets;
	}
	else
	{
		ternary_77505 = self->ammo_rockets;
	}
	if (ternary_77505 < 1.0f)
	{
		// sprint(self, xMulti ? "No multi-rockets for a grenade.\n" : "No rockets for a grenade.\n");
		if (xMulti != 0.0f)
		{
			ternary_77506 = qstr::no_multi_rockets_for_a_grenade.id ();
		}
		else
		{
			ternary_77506 = qstr::no_rockets_for_a_grenade_nl.id ();
		}
		qc::sprint (G->self, Str (ternary_77506));
		// dprint(sprintf("weapon wheel: hand %g, %s: the pouch is empty\n", xHand, kind));
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_3, xHand, kind));
		// return;
		return;
	}
	// float flat = VR_FlatPlay(self);
	flat = qc::VR_FlatPlay (G->self);
	// if(flat && (self.vr_flatgren_phase || self.vr_flatgren_launch))
	t0 = flat != 0.0f;
	if (QI (t0))
	{
		t0 = self->vr_flatgren_phase;
		t0 = t0 || self->vr_flatgren_launch;
	}
	if (flat && t0)
	{
		// VR_FlatGrenade_HandName(self.vr_flatgren_hand), self.vr_flatgren_phase));
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).id ();
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_4, xHand, kind, F (OFS_RETURN), self->vr_flatgren_phase));
		// return;
		return;
	}
	// if(VR_Carry_Held(self, xHand) != world)
	I (OFS_RETURN) = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if (I (OFS_RETURN) != G->world.ofs ())
	{
		// sprint(self, "That hand carries something: drop it first.\n");
		qc::sprint (G->self, qstr::that_hand_carries_something_drop_it);
		// dprint(sprintf("weapon wheel: hand %g, %s: the hand carries something\n", xHand, kind));
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_5, xHand, kind));
		// return;
		return;
	}
	// if(!VRIsHandWeaponless(self, xHand))
	if (!(((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
	{
		// VR_Wheel_Pick(xHand, -1); // (its weapon put away)
		qc::VR_Wheel_Pick (xHand, -1.0f);
		// if(!VRIsHandWeaponless(self, xHand))
		t11 = self->weapon2 * (xHand == qk::cVR_OffHand);
		if (!(((self->weapon * (xHand != qk::cVR_OffHand)) + t11) == 0.0f))
		{
			// dprint(sprintf("weapon wheel: hand %g, %s: its weapon stays (not holstered)\n", xHand, kind));
			bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_its, xHand, kind));
			// return;
			return;
		}
		// if(flat)
	}
	if (flat != 0.0f)
	{
		// if(!VR_FlatGrenade_HandFree(xHand, FALSE) && !VR_FlatGrenade_HandFree(xHand, TRUE))
		if (!qc::VR_FlatGrenade_HandFree (self, xHand, 0.0f) && !qc::VR_FlatGrenade_HandFree (self, xHand, 1.0f))
		{
			// dprint(sprintf("weapon wheel: hand %g, %s: the hand is not free\n", xHand, kind));
			bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_6, xHand, kind));
			// return;
			return;
		}
		// self.vr_flatgren_hand = xHand;
		self.set (&qfields::vr_flatgren_hand, xHand);
		// self.vr_flatgren_ent = world;
		self.set (&qfields::vr_flatgren_ent, G->world);
		// self.vr_hgren_want = xMulti ? VR_HGREN_WANT_MULTI : VR_HGREN_WANT_GRENADE;
		if (xMulti != 0.0f)
		{
			ternary_77508 = qk::VR_HGREN_WANT_MULTI;
		}
		else
		{
			ternary_77508 = qk::VR_HGREN_WANT_GRENADE;
		}
		self.set (&qfields::vr_hgren_want, ternary_77508);
		// VR_FlatGrenade_Set(VR_FLATGREN_FETCH);
		qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_FETCH);
		// dprint(sprintf("weapon wheel: hand %g, %s: the hand goes for the pouch\n", xHand, kind));
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_7, xHand, kind));
		// return;
		return;
	}
	// if(!VR_HandGrenade_PouchHandEmpty(self, xHand))
	t9 = qc::VR_HandGrenade_PouchHandEmpty (G->self, xHand);
	if (!QI (t9))
	{
		// dprint(sprintf("weapon wheel: hand %g, %s: the hand is not free\n", xHand, kind));
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_6, xHand, kind));
		// return;
		return;
	}
	// self.vr_hgren_want = xMulti ? VR_HGREN_WANT_MULTI : VR_HGREN_WANT_GRENADE;
	if (xMulti != 0.0f)
	{
		ternary_77509 = qk::VR_HGREN_WANT_MULTI;
	}
	else
	{
		ternary_77509 = qk::VR_HGREN_WANT_GRENADE;
	}
	self.set (&qfields::vr_hgren_want, ternary_77509);
	// VR_HandGrenade_Take(xHand);
	qc::VR_HandGrenade_Take (xHand);
	// entity g = VR_Carry_Held(self, xHand);
	g_ = qc::VR_Carry_Held (G->self, xHand).ofs ();
	// if(g != world && g.vr_hgren)
	if ((g_ != G->world.ofs ()) && E (g_)->vr_hgren)
	{
		// VR_Carry_HoldGiven(self, xHand, g);
		qc::VR_Carry_HoldGiven (G->self, xHand, Ent (g_));
	}
	// dprint(sprintf("weapon wheel: hand %g, %s: %s\n", xHand, kind, g != world ? "taken from the pouch" : "nothing came out"));
	if (g_ != G->world.ofs ())
	{
		ternary_77511 = qstr::taken_from_the_pouch.id ();
	}
	else
	{
		ternary_77511 = qstr::nothing_came_out.id ();
	}
	bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_s, xHand, kind, ternary_77511));
	// };
}

// vr_flatgrenade.qc:461
void VR_Wheel_Grenade (float xHand, float xMulti)
{
	const FnFrame frame (fnum::VR_Wheel_Grenade);
	float sw;
	// float sw = VR_FlatGrenade_SlotIn(xHand);
	sw = qc::VR_FlatGrenade_SlotIn (game::self (), xHand);
	// VR_Wheel_GrenadeSlot(xHand, xMulti);
	qc::VR_Wheel_GrenadeSlot (xHand, xMulti);
	// VR_FlatGrenade_SlotOut(sw);
	qc::VR_FlatGrenade_SlotOut (game::self (), sw);
	// };
}

// vr_flatgrenade.qc:470
float VR_Wheel_TestHeld (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wheel_TestHeld);
	float r, ternary, ternary_77504, ternary_77505, t0, t1;
	int p, g_;
	// entity p = nextent(world);
	p = bi::nextent (G->world).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return 0;
		return 0.0f;
	}
	// entity g = VR_Carry_Held(p, xHand);
	g_ = qc::VR_Carry_Held (Ent (p), xHand).ofs ();
	// float r = 0;
	r = 0.0f;
	// if(g != world && g.vr_hgren)
	if ((g_ != G->world.ofs ()) && E (g_)->vr_hgren)
	{
		// r = (g.vr_hgren_prox ? 3 : (g.vr_hgren_multi ? 2 : 1)) + (g.vr_hgren_armed ? 10 : 0);
		if (E (g_)->vr_hgren_prox != 0.0f)
		{
			ternary = 3.0f;
		}
		else
		{
			if (E (g_)->vr_hgren_multi != 0.0f)
			{
				ternary_77504 = 2.0f;
			}
			else
			{
				ternary_77504 = 1.0f;
			}
			ternary = ternary_77504;
		}
		if (E (g_)->vr_hgren_armed != 0.0f)
		{
			ternary_77505 = 10.0f;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		r = ternary + ternary_77505;
	}
	// if(p.vr_flatgren_phase && p.vr_flatgren_hand == xHand)
	t0 = E (p)->vr_flatgren_phase;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (p)->vr_flatgren_hand == xHand;
	}
	if (t0 && t1)
	{
		// r = r + 100 * p.vr_flatgren_phase;
		r = r + (100.0f * E (p)->vr_flatgren_phase);
		// return r;
		return r;
	}
	// else if(p.vr_flatgren2_phase && p.vr_flatgren2_hand == xHand) // (flatmenu4: the other slot's)
	t0 = E (p)->vr_flatgren2_phase;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (p)->vr_flatgren2_hand == xHand;
	}
	if (t0 && t1)
	{
		// r = r + 100 * p.vr_flatgren2_phase;
		r = r + (100.0f * E (p)->vr_flatgren2_phase);
	}
	// return r;
	return r;
}

// vr_flatgrenade.qc:495
float VR_Wheel_TestStow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wheel_TestStow);
	// return vr_hgren_stowed + 1000 * vr_hgren_stow_refused;
	return G->vr_hgren_stowed + (1000.0f * G->vr_hgren_stow_refused);
}

// vr_flatgrenade.qc:512
glm::vec3 VR_FlatThrow_FromShifted (Ent self, float xHand, float xUp, glm::vec3 xShift)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_FromShifted);
	glm::vec3 head, aim, at, hand, from, ternary, way, ang, v3;
	// vector head = VRGetHeadPos(self);
	head = qc::VRGetHeadPos (self);
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// vector aim = v_forward;
	aim = G->v_forward;
	// traceline(head, head + aim * VR_FLATTHROW_AIM_FAR, FALSE, self);
	bi::traceline (head, head + (aim * qk::VR_FLATTHROW_AIM_FAR), 0.0f, self);
	// vector at = trace_endpos;
	at = G->trace_endpos;
	// vector hand = VRGetEntHandPos(self, xHand) + xShift;
	hand = ((self->handpos * float (xHand != qk::cVR_OffHand)) + (self->offhandpos * float (xHand == qk::cVR_OffHand))) +
	       xShift;
	// traceline(head, hand, TRUE, self);
	bi::traceline (head, hand, 1.0f, self);
	// vector from = trace_fraction < 1 ? trace_endpos - normalize(hand - head) * 2 : hand;
	if (G->trace_fraction < 1.0f)
	{
		v3 = qbi::normalize (hand - head) * 2.0f;
		ternary = G->trace_endpos - v3;
	}
	else
	{
		ternary = hand;
	}
	from = ternary;
	// vector way = at - from;
	way = at - from;
	// if(way * aim < VR_FLATTHROW_AIM_NEAR)
	if (qdot (way, aim) < qk::VR_FLATTHROW_AIM_NEAR)
	{
		// way = aim;
		way = aim;
	}
	// vector ang = vectoangles(way);
	ang = bi::vectoangles (way);
	// ang_x = -ang_x - xUp; // (vectoangles' pitch is up positive, makevectors' down positive)
	ang.x = (0.0f - ang.x) - xUp;
	// vr_flatthrow_ang = ang;
	G->vr_flatthrow_ang = ang;
	// makevectors(ang);
	bi::makevectors (ang);
	// vr_flatthrow_dir = v_forward;
	G->vr_flatthrow_dir = G->v_forward;
	// return from;
	return from;
}

// vr_flatgrenade.qc:535
glm::vec3 VR_FlatThrow_From (Ent self, float xHand, float xUp)
{
	const FnFrame frame (fnum::VR_FlatThrow_From);
	// return VR_FlatThrow_FromShifted(xHand, xUp, '0 0 0');
	return qc::VR_FlatThrow_FromShifted (self, xHand, xUp, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_flatgrenade.qc:542
float VR_FlatGrenade_Speed (float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Speed);
	float full, k, lo, hi, t0;
	// float full = min(5, max(0.1, cvar_hget(cvarh_vr_flat_grenade_wind_full)));
	full = qbi::min_ (5.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_wind_full)));
	// float k = min(1, max(0, xHeld / full));
	k = qbi::min_ (1.0f, qbi::max_ (0.0f, xHeld / full));
	// float lo = max(0, cvar_hget(cvarh_vr_flat_grenade_speed_min));
	lo = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_speed_min));
	// float hi = max(lo, cvar_hget(cvarh_vr_flat_grenade_speed_max));
	hi = qbi::max_ (lo, qbi::cvar_hget (G->cvarh_vr_flat_grenade_speed_max));
	// return (lo + (hi - lo) * k) * min(3, max(0.1, cvar_hget(cvarh_vr_flat_grenade_speed_scale)));
	t0 = lo + ((hi - lo) * k);
	t0 = t0 * qbi::min_ (3.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_speed_scale)));
	return t0;
}

// How much of its distance a throw keeps: a tap's share, all of it at the full charge, evenly between.
static float flatReach (float tapReach, float held, float full)
{
	const float tap = za::clamp (qvr::vr_flat_throw_tap_time.value, 0.0f, full * 0.5f);
	const float k = za::clamp ((held - tap) / (full - tap), 0.0f, 1.0f);
	return glm::mix (za::clamp (tapReach, 0.05f, 1.0f), 1.0f, k);
}

// The speed at which a throw from `from` along dir comes down at `reach` times as far from its thrower as at `speed`, on
// the level he stands on; never nearer to him than vr_flat_throw_tap_nearest, if it wasn't already.
static float shortenedSpeed (Ent self, glm::vec3 from, glm::vec3 dir, float speed, float reach)
{
	const float level = glm::length (glm::vec2 (dir));
	if (reach >= 1.0f || speed <= 1.0f || level < 0.01f)
		return speed;
	const float g = za::max (1.0f, qc::VR_Throw_Gravity ());
	const float height = za::max (1.0f, from.z - (self->origin.z + self->mins.z));
	const float up = speed * dir.z;
	// (its way along dir, and how far ahead of him, level, it starts and comes down)
	const float way = speed * (up + za::sqrt (up * up + 2.0f * g * height)) / g;
	const float start = glm::dot (glm::vec2 (from - self->origin), glm::vec2 (dir)) / level;
	const float lands = start + way * level;
	const float nearest = za::min (lands, za::max (0.0f, qvr::vr_flat_throw_tap_nearest.value));
	const float shorter = (za::max (lands * reach, nearest) - start) / level;
	if (shorter <= 1.0f || shorter >= way)
		return speed;
	return shorter * za::sqrt (g / (2.0f * (height + shorter * dir.z)));
}

static float grenadeSpeed (Ent self, float held, glm::vec3 from, glm::vec3 dir)
{
	const float full = za::clamp (qvr::vr_flat_grenade_wind_full.value, 0.1f, 5.0f);
	return shortenedSpeed (self,
	                       from,
	                       dir,
	                       qc::VR_FlatGrenade_Speed (held),
	                       flatReach (qvr::vr_flat_grenade_tap_reach.value, held, full));
}

// The throw key's hand speed (m/s). Dynamite's tap is shorter: the hand's speed that its weight's throw rules turn into
// the shorter throw's.
static float flatThrowSpeed (Ent self, Ent thrown, float held, glm::vec3 from, glm::vec3 dir)
{
	QCPP_VM ();
	const float speed = qc::VR_FlatThrow_Speed (held);
	if (thrown == G->world || (thrown->vr_debris != 3.0f && thrown->vr_debris != 4.0f))
		return speed;
	const float full = za::clamp (qvr::vr_flat_throw_charge_time.value, 0.05f, 5.0f);
	const auto leaves = [&] (float hand)
	{ return qbi::vlen (qc::VR_Carry_ThrowVel (thrown, dir * hand, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f)); };
	const float now = leaves (speed);
	const float want = shortenedSpeed (self, from, dir, now, flatReach (qvr::vr_flat_dynamite_tap_reach.value, held, full));
	if (want >= now)
		return speed;
	float lo = 0.0f, hi = speed;
	for (int i = 0; i < 10; i++)
	{
		const float mid = (lo + hi) * 0.5f;
		(leaves (mid) < want ? lo : hi) = mid;
	}
	return hi;
}

// vr_flatgrenade.qc:551
float VR_FlatGrenade_Up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Up);
	float up, t0;
	// float up = min(60, max(-30, cvar_hget(cvarh_vr_flat_grenade_throw_up)));
	up = qbi::min_ (60.0f, qbi::max_ (-30.0f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_throw_up)));
	// return min(80, up + min(60, max(-30, cvar_hget(cvarh_vr_flat_grenade_throw_pitch))));
	t0 = up + qbi::min_ (60.0f, qbi::max_ (-30.0f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_throw_pitch)));
	return qbi::min_ (80.0f, t0);
}

// vr_flatgrenade.qc:558
void VR_FlatGrenade_Throw (float xHand, Ent g_, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Throw);
	const Ent self = game::self ();
	float full, k, hi, speed, up, launch, ternary, t0;
	glm::vec3 start, dir, launchAng, gOff, v0, v1;
	// float full = min(5, max(0.1, cvar_hget(cvarh_vr_flat_grenade_wind_full)));
	full = qbi::min_ (5.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_wind_full)));
	// float k = min(1, max(0, xHeld / full));
	k = qbi::min_ (1.0f, qbi::max_ (0.0f, xHeld / full));
	// float hi = max(max(0, cvar_hget(cvarh_vr_flat_grenade_speed_min)), cvar_hget(cvarh_vr_flat_grenade_speed_max));
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_speed_min));
	hi = qbi::max_ (t0, qbi::cvar_hget (G->cvarh_vr_flat_grenade_speed_max));
	// float up = VR_FlatGrenade_Up();
	up = qc::VR_FlatGrenade_Up ();
	// vector start = VR_FlatThrow_From(xHand, up);
	start = qc::VR_FlatThrow_From (self, xHand, up);
	// vector dir = vr_flatthrow_dir;
	dir = G->vr_flatthrow_dir;
	speed = grenadeSpeed (self, xHeld, start, dir);
	// VR_Hand_Release(self, xHand, "throw");
	qc::VR_Hand_Release (G->self, xHand, qstr::throw_);
	// setorigin(g, start);
	bi::setorigin (g_, start);
	// VR_Carry_Loose(g);
	qc::VR_Carry_Loose (g_);
	// g.vr_spin = '0 0 0';
	g_.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// VR_Carry_Throw(g, dir * speed); // (the carry's throw: its true-scale gravity; fast, a missile)
	qc::VR_Carry_Throw (self, g_, dir * speed);
	// g.velocity = g.velocity + self.velocity * VR_Throw_Inherit(self);
	v0 = E (g_)->velocity;
	v1 = self->velocity;
	v1 = v1 * qc::VR_Throw_Inherit (G->self);
	g_.set (&qfields::velocity, v0 + v1);
	// VR_Grenade_Released(g, xHand); // (the player's now; armed already)
	qc::VR_Grenade_Released (g_, xHand);
	// vr_flatgren_thrown++;
	G->vr_flatgren_thrown = G->vr_flatgren_thrown + 1.0f;
	// vr_flatgren_lastspeed = speed;
	G->vr_flatgren_lastspeed = speed;
	// vr_flatgren_lastheld = xHeld;
	G->vr_flatgren_lastheld = xHeld;
	// vr_flatgren_last = g;
	G->vr_flatgren_last = g_;
	// vr_flatthrow_last = g; // (developer 1: where it first meets something, VR_FlatThrow_WatchHit, as the throw key's)
	G->vr_flatthrow_last = g_;
	// vr_flatthrow_from = start;
	G->vr_flatthrow_from = start;
	// vr_flatthrow_watch = time + 4;
	G->vr_flatthrow_watch = G->time + 4.0f;
	// vr_flatthrow_hitwho = world;
	G->vr_flatthrow_hitwho = G->world;
	// vector launchAng = vectoangles(g.velocity);
	launchAng = bi::vectoangles (E (g_)->velocity);
	// float launch = launchAng_x; // (up positive)
	launch = launchAng.x;
	// if(launch > 180)
	if (launch > 180.0f)
	{
		// launch = launch - 360;
		launch = launch - 360.0f;
	}
	// VR_FlatGrenade_HandName(xHand), xHeld, vlen(g.velocity), k * 100, hi, g.vr_gren_fuse - time));
	t0 = qc::VR_FlatGrenade_HandName (xHand).bits ();
	bi::dprint (bi::sprintf (qstr::flat_grenade_thrown_by_the_s,
	                         t0,
	                         xHeld,
	                         qbi::vlen (E (g_)->velocity),
	                         k * 100.0f,
	                         hi,
	                         E (g_)->vr_gren_fuse - G->time));
	// dprint(sprintf("flat grenade: launched %.1f deg above level, %.1f above the crosshair, %.1f u/s\n", launch, up, vlen(g.velocity)));
	bi::dprint (bi::sprintf (qstr::flat_grenade_launched_1f_deg_above, launch, up, qbi::vlen (E (g_)->velocity)));
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// vector gOff = start - VRGetHeadPos(self);
	gOff = start - qc::VRGetHeadPos (G->self);
	// self.vr_flatgren_phase == VR_FLATGREN_THROWN ? time - self.vr_flatgren_at : 0, gOff * v_forward));
	if (self->vr_flatgren_phase == qk::VR_FLATGREN_THROWN)
	{
		ternary = G->time - self->vr_flatgren_at;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::dprint (bi::sprintf (qstr::flat_grenade_left_the_hand_3f, ternary, qdot (gOff, G->v_forward)));
	// self.vr_flatgren_ent = world;
	self.set (&qfields::vr_flatgren_ent, G->world);
	// VR_FlatGrenade_Set(VR_FLATGREN_THROWN);
	qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_THROWN);
	// };
}

// vr_flatgrenade.qc:602
void VR_FlatGrenade_LetGo (float xHand, Ent g_, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_LetGo);
	const Ent self = game::self ();
	float rt;
	// float rt = VR_FlatThrow_ReleaseTime();
	rt = qc::VR_FlatThrow_ReleaseTime ();
	// if(rt <= 0)
	if (rt <= 0.0f)
	{
		// VR_FlatGrenade_Throw(xHand, g, xHeld);
		qc::VR_FlatGrenade_Throw (xHand, g_, xHeld);
		// return;
		return;
	}
	// VR_FlatGrenade_Set(VR_FLATGREN_THROWN);
	qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_THROWN);
	// self.vr_flatgren_launch = time + rt;
	self.set (&qfields::vr_flatgren_launch, G->time + rt);
	// self.vr_flatgren_held = xHeld;
	self.set (&qfields::vr_flatgren_held, xHeld);
	// dprint(sprintf("flat grenade: let go of after %.2f s wound up: carried on %.2f s into the follow-through\n", xHeld, rt));
	bi::dprint (bi::sprintf (qstr::flat_grenade_let_go_of_after, xHeld, rt));
	// };
}

// vr_flatgrenade.qc:622
void VR_FlatGrenade_Adopt (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Adopt);
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float h, ternary, t0, t2, t6, t7, t8;
	int g_, ternary_77502, ternary_77503;
	// if(!VR_FlatPlay(self) || !cvar_hget(cvarh_vr_flat_grenade) || self.health <= 0 || !self.ishuman)
	t0 = !qc::VR_FlatPlay (self);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_flat_grenade);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float h = cVR_MainHand;
	h = qk::cVR_MainHand;
	// entity g = VR_Carry_Held(self, h);
	g_ = qc::VR_Carry_Held (self, h).ofs ();
	// if(g == world || !g.vr_grenade || (self.vr_flatgren2_phase && self.vr_flatgren2_hand == h))
	t0 = g_ == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = !E (g_)->vr_grenade;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->vr_flatgren2_phase;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = self->vr_flatgren2_hand == h;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// h = cVR_OffHand;
		h = qk::cVR_OffHand;
		// g = VR_Carry_Held(self, h);
		g_ = qc::VR_Carry_Held (self, h).ofs ();
	}
	// if(self.vr_flatgren2_phase && self.vr_flatgren2_hand == h)
	t0 = self->vr_flatgren2_phase;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->vr_flatgren2_hand == h;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// if(g == world || !g.vr_grenade || VR_Carry_Held(self, VRGetOtherHand(h)) == g)
	if ((g_ == G->world.ofs () || !E (g_)->vr_grenade) ||
	    qc::VR_Carry_Held (self, (0.0f * (h != qk::cVR_OffHand)) + (h == qk::cVR_OffHand)).ofs () == g_)
	{
		// return; // (none; or held in both hands: the carry's two-handed throw)
		return;
	}
	// if(VR_FlatReload_ProcHolds(self, g))
	t0 = qc::VR_FlatReload_ProcHolds (self, Ent (g_)) != 0.0f;
	if (QI (t0))
	{
		// return; // (reloadmuzzle: a launcher's grenade on its way to the muzzle, the procedural reload's: not a quick grenade)
		return;
	}
	// self.vr_flatgren_hand = h;
	self.set (&qfields::vr_flatgren_hand, h);
	// self.vr_flatgren_ent = g;
	self.set (&qfields::vr_flatgren_ent, Ent (g_));
	// self.vr_flatgren_btn = VRGetFireButtonPressed(h); // (a button already down arms nothing)
	t8 = (self->button0 * (h != qk::cVR_OffHand)) + (self->button3 * (h == qk::cVR_OffHand));
	self.set (&qfields::vr_flatgren_btn, t8);
	// VR_FlatGrenade_Set(VR_HandGrenade_Armed(g) ? VR_FLATGREN_ARMED : VR_FLATGREN_HELD);
	t6 = qc::VR_HandGrenade_Armed (Ent (g_)) != 0.0f;
	if (QI (t6))
	{
		ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	else
	{
		ternary = qk::VR_FLATGREN_HELD;
	}
	qc::VR_FlatGrenade_Set (self, ternary);
	// dprint(sprintf("flat grenade: the %s hand took a %s grenade (%s): as after G, %s\n", VR_FlatGrenade_HandName(h),
	// VR_HandGrenade_Armed(g) ? "live" : "dud", g.classname, VR_HandGrenade_Armed(g) ? "the fire button throws it" :
	t6 = qc::VR_FlatGrenade_HandName (h).bits ();
	t7 = qc::VR_HandGrenade_Armed (Ent (g_)) != 0.0f;
	if (QI (t7))
	{
		ternary_77502 = qstr::live.id ();
	}
	else
	{
		ternary_77502 = qstr::dud.id ();
	}
	t7 = qc::VR_HandGrenade_Armed (Ent (g_)) != 0.0f;
	if (QI (t7))
	{
		ternary_77503 = qstr::the_fire_button_throws_it.id ();
		// "the fire button arms it"));
	}
	else
	{
		ternary_77503 = qstr::the_fire_button_arms_it.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::flat_grenade_the_s_hand_took, t6, ternary_77502, E (g_)->classname.bits (), ternary_77503));
	// };
}

// vr_flatgrenade.qc:658
float VR_FlatGrenade_Owns (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Owns);
	float t2 = F (82344); // (read before written on a path: the VM's slot)
	float t3 = F (82345); // (read before written on a path: the VM's slot)
	float t0;
	int t1 = I (82343); // (read before written on a path: the VM's slot)
	// return g != world && ((self.vr_flatgren_ent == g && self.vr_flatgren_phase >= VR_FLATGREN_HELD &&
	t0 = g_ != G->world;
	if (QI (t0))
	{
		t1 = QI (self->vr_flatgren_ent == g_);
		if (t1)
		{
			t2 = self->vr_flatgren_phase >= qk::VR_FLATGREN_HELD;
		}
		t1 = QI (QF (t1) && t2);
		if (t1)
		{
			// self.vr_flatgren_phase <= VR_FLATGREN_WIND) || (self.vr_flatgren2_ent == g &&
			t2 = self->vr_flatgren_phase <= qk::VR_FLATGREN_WIND;
		}
		t1 = QI (QF (t1) && t2);
		if (!t1)
		{
			t2 = self->vr_flatgren2_ent == g_;
			if (QI (t2))
			{
				// self.vr_flatgren2_phase >= VR_FLATGREN_HELD && self.vr_flatgren2_phase <= VR_FLATGREN_WIND));
				t3 = self->vr_flatgren2_phase >= qk::VR_FLATGREN_HELD;
			}
			t2 = (t2 && t3) && self->vr_flatgren2_phase <= qk::VR_FLATGREN_WIND;
		}
		t1 = QI (QF (t1) || t2);
	}
	return t0 && QF (t1);
}

// vr_flatgrenade.qc:669
float VR_FlatGrenade_SwapBusy (Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_SwapBusy);
	float a, b, t0;
	// float a = ent.vr_flatgren_phase, b = ent.vr_flatgren2_phase;
	a = E (ent)->vr_flatgren_phase;
	b = E (ent)->vr_flatgren2_phase;
	// return a == VR_FLATGREN_FETCH || a == VR_FLATGREN_WIND || a == VR_FLATGREN_THROWN || ent.vr_flatgren_launch ||
	t0 = (a == qk::VR_FLATGREN_FETCH) || (a == qk::VR_FLATGREN_WIND);
	t0 = t0 || (a == qk::VR_FLATGREN_THROWN);
	t0 = t0 || E (ent)->vr_flatgren_launch;
	// b == VR_FLATGREN_FETCH || b == VR_FLATGREN_WIND || b == VR_FLATGREN_THROWN || ent.vr_flatgren2_launch;
	t0 = t0 || (b == qk::VR_FLATGREN_FETCH);
	t0 = t0 || (b == qk::VR_FLATGREN_WIND);
	t0 = t0 || (b == qk::VR_FLATGREN_THROWN);
	return t0 || E (ent)->vr_flatgren2_launch;
}

// vr_flatgrenade.qc:676
void VR_FlatGrenade_HandsSwapped (Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_HandsSwapped);
	float slot, t0, t1, t6, t11;
	int oself;
	// entity oself = self;
	oself = G->self.ofs ();
	// self = ent;
	G->self = ent;
	// for(float slot = 0; slot < 2; slot++)
	slot = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(slot < 2.0f))
			break;
		// if(self.vr_flatgren_phase && self.vr_flatgren_ent != world &&
		t0 = E (G->self)->vr_flatgren_phase;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (G->self)->vr_flatgren_ent != G->world;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// VR_Carry_Held(self, VRGetOtherHand(self.vr_flatgren_hand)) == self.vr_flatgren_ent)
			t1 = E (G->self)->vr_flatgren_hand;
			I (OFS_RETURN) = qc::VR_Carry_Held (G->self, (0.0f * (t1 != 0.0f)) + (t1 == 0.0f)).ofs ();
			t1 = I (OFS_RETURN) == E (G->self)->vr_flatgren_ent.ofs ();
		}
		if (t0 && t1)
		{
			// self.vr_flatgren_hand = VRGetOtherHand(self.vr_flatgren_hand);
			t0 = E (G->self)->vr_flatgren_hand;
			t6 = (0.0f * (t0 != 0.0f)) + (t0 == 0.0f);
			game::self ().set (&qfields::vr_flatgren_hand, t6);
			// self.vr_flatgren_btn = VRGetFireButtonPressed(self.vr_flatgren_hand);
			t0 = E (G->self)->vr_flatgren_hand;
			t11 = (E (G->self)->button0 * (t0 != 0.0f)) + (E (G->self)->button3 * (t0 == 0.0f));
			game::self ().set (&qfields::vr_flatgren_btn, t11);
			// dprint(sprintf("flat swap: the quick grenade now the %s hand's\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand)));
			bi::dprint (bi::sprintf (qstr::flat_swap_the_quick_grenade_now,
			                         qc::VR_FlatGrenade_HandName (E (G->self)->vr_flatgren_hand).bits ()));
		}
		// VR_FlatGrenade_SwapSlots();
		qc::VR_FlatGrenade_SwapSlots (game::self ());
		// }
		slot = slot + 1.0f;
	}
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = qc::VR_FlatGrenade_SlotBits (game::self ());
	t0 = t0 + qc::VR_FlatThrow_Bits (game::self ());
	t0 = t0 + qc::VR_FlatGrab_Bits (game::self ());
	game::self ().set (&qfields::vr_flatgren, t0);
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_flatgrenade.qc:699
void VR_FlatGrenade_Frame ()
{
	const FnFrame frame (fnum::VR_FlatGrenade_Frame);
	const Ent self = game::self ();
	float t0;
	// VR_FlatGrenade_FrameSlot();
	qc::VR_FlatGrenade_FrameSlot ();
	// VR_FlatGrenade_SwapSlots();
	qc::VR_FlatGrenade_SwapSlots (self);
	// VR_FlatGrenade_FrameSlot();
	qc::VR_FlatGrenade_FrameSlot ();
	// VR_FlatGrenade_SwapSlots();
	qc::VR_FlatGrenade_SwapSlots (self);
	// if(!self.vr_flatgren_phase && self.vr_flatgren2_phase)
	if ((!self->vr_flatgren_phase) && self->vr_flatgren2_phase)
	{
		// VR_FlatGrenade_SwapSlots();
		qc::VR_FlatGrenade_SwapSlots (self);
	}
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = qc::VR_FlatGrenade_SlotBits (self);
	t0 = t0 + qc::VR_FlatThrow_Bits (self);
	t0 = t0 + qc::VR_FlatGrab_Bits (self);
	self.set (&qfields::vr_flatgren, t0);
	// };
}

// vr_flatgrenade.qc:714
void VR_FlatGrenade_FrameSlot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_FrameSlot);
	const Ent self = game::self ();
	float t1 = F (77513); // (read before written on a path: the VM's slot)
	float t5 = F (77517); // (read before written on a path: the VM's slot)
	float ph, h, since, began, ternary_77507, btn, pressed, ternary_77511, t0, t4, t6, t8, t9;
	int ternary, taken, lg, ternary_77506, g_;
	// float ph = self.vr_flatgren_phase;
	ph = self->vr_flatgren_phase;
	// if(!ph)
	if (!QI (ph))
	{
		// VR_FlatGrenade_Adopt();
		qc::VR_FlatGrenade_Adopt (self);
		// return;
		return;
	}
	// float h = self.vr_flatgren_hand;
	h = self->vr_flatgren_hand;
	// if(!VR_FlatPlay(self) || self.health <= 0 || self.vr_flatgren_at > time)
	t0 = !qc::VR_FlatPlay (G->self);
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->vr_flatgren_at > G->time;
	}
	if (t0 || t1)
	{
		// VR_FlatGrenade_Cancel(self.health <= 0 ? "dead" : "not flat-screen play");
		if (self->health <= 0.0f)
		{
			ternary = qstr::dead.id ();
		}
		else
		{
			ternary = qstr::not_flat_screen_play.id ();
		}
		qc::VR_FlatGrenade_Cancel (self, Str (ternary));
		// return;
		return;
	}
	// float since = time - self.vr_flatgren_at;
	since = G->time - self->vr_flatgren_at;
	// if(ph == VR_FLATGREN_FETCH)
	if (ph == qk::VR_FLATGREN_FETCH)
	{
		// if(since < max(0.05, cvar_hget(cvarh_vr_flat_grenade_fetch_time)) - 0.001)
		t0 = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_fetch_time)) - 0.00100000005f;
		if (since < t0)
		{
			// return;
			return;
		}
		// if(!VR_Hand_Free(self, h, VR_HANDFREE_GUNGRIP))
		t0 = qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_GUNGRIP);
		if (!QI (t0))
		{
			// VR_FlatGrenade_Cancel("the hand took something else");
			qc::VR_FlatGrenade_Cancel (self, qstr::the_hand_took_something_else);
			// return;
			return;
		}
		// VR_HandGrenade_Take(h); // (the back pouch's: vr_grenade.qc; its rocket leaves the reserve)
		qc::VR_HandGrenade_Take (h);
		// entity taken = VR_Carry_Held(self, h);
		taken = qc::VR_Carry_Held (G->self, h).ofs ();
		// if(taken == world || !taken.vr_hgren)
		if (taken == G->world.ofs () || !E (taken)->vr_hgren)
		{
			// VR_FlatGrenade_Cancel("no grenade came out of the pouch");
			qc::VR_FlatGrenade_Cancel (self, qstr::no_grenade_came_out_of_the);
			// return;
			return;
		}
		// self.vr_flatgren_ent = taken;
		self.set (&qfields::vr_flatgren_ent, Ent (taken));
		// self.vr_flatgren_btn = VRGetFireButtonPressed(h); // (a button already down arms nothing)
		t6 = (self->button0 * (h != qk::cVR_OffHand)) + (self->button3 * (h == qk::cVR_OffHand));
		self.set (&qfields::vr_flatgren_btn, t6);
		// VR_FlatGrenade_Set(VR_FLATGREN_HELD);
		qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_HELD);
		// dprint(sprintf("flat grenade: the %s hand has it (%.2f s), %g rockets left\n", VR_FlatGrenade_HandName(h), since,
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (h).id ();
		// self.ammo_rockets));
		bi::dprint (bi::sprintf (qstr::flat_grenade_the_s_hand_has, F (OFS_RETURN), since, self->ammo_rockets));
		// return;
		return;
	}
	// if(ph == VR_FLATGREN_THROWN)
	if (ph == qk::VR_FLATGREN_THROWN)
	{
		// if(self.vr_flatgren_launch && time >= self.vr_flatgren_launch - 0.001) // (the release: carried on, it leaves now)
		t4 = self->vr_flatgren_launch;
		t5 = t4 != 0.0f;
		if (QI (t5))
		{
			t5 = G->time >= (self->vr_flatgren_launch - 0.00100000005f);
		}
		if (t4 && t5)
		{
			// self.vr_flatgren_launch = 0;
			self.set (&qfields::vr_flatgren_launch, 0.0f);
			// entity lg = self.vr_flatgren_ent;
			lg = self->vr_flatgren_ent.ofs ();
			// if(lg != world && VR_Carry_Held(self, h) == lg)
			if (lg != G->world.ofs () && qc::VR_Carry_Held (G->self, h).ofs () == lg)
			{
				// float began = self.vr_flatgren_at;
				began = self->vr_flatgren_at;
				// VR_FlatGrenade_Throw(h, lg, self.vr_flatgren_held);
				qc::VR_FlatGrenade_Throw (h, Ent (lg), self->vr_flatgren_held);
				// self.vr_flatgren_at = began; // (the follow-through goes on from the key's release)
				self.set (&qfields::vr_flatgren_at, began);
				// return;
				return;
			}
			// dprint(sprintf("flat grenade: the %s hand no longer holds its grenade at the release: nothing thrown\n", VR_FlatGrenade_HandName(h)));
			bi::dprint (bi::sprintf (qstr::flat_grenade_the_s_hand_no, qc::VR_FlatGrenade_HandName (h).bits ()));
			// self.vr_flatgren_ent = world;
			self.set (&qfields::vr_flatgren_ent, G->world);
			// return;
			return;
		}
		// if(self.vr_flatgren_launch)
		if (self->vr_flatgren_launch != 0.0f)
		{
			// return;
			return;
		}
		// if(since >= VR_FlatThrow_FollowTime() - 0.001)
		t4 = qc::VR_FlatThrow_FollowTime () - 0.00100000005f;
		if (since >= t4)
		{
			// dprint(sprintf("flat grenade: done; the %s hand holds %s (kind %g)\n", VR_FlatGrenade_HandName(h),
			// VR_Carry_Held(self, h) == world ? "nothing" : VR_Carry_Held(self, h).classname, VR_Hand_Kind(self, h)));
			t4 = qc::VR_FlatGrenade_HandName (h).bits ();
			I (OFS_RETURN) = qc::VR_Carry_Held (G->self, h).ofs ();
			if (I (OFS_RETURN) == G->world.ofs ())
			{
				ternary_77506 = qstr::nothing.id ();
			}
			else
			{
				ternary_77506 = E (qc::VR_Carry_Held (G->self, h))->classname.id ();
			}
			if (h == qk::cVR_OffHand)
			{
				ternary_77507 = self->vr_hold_kind_off;
			}
			else
			{
				ternary_77507 = self->vr_hold_kind_main;
			}
			bi::dprint (bi::sprintf (qstr::flat_grenade_done_the_s_hand, t4, ternary_77506, ternary_77507));
			// VR_FlatGrenade_Set(VR_FLATGREN_NONE);
			qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_NONE);
		}
		// return;
		return;
	}
	// entity g = self.vr_flatgren_ent;
	g_ = self->vr_flatgren_ent.ofs ();
	// if(g == world || VR_Carry_Held(self, h) != g)
	if (g_ == G->world.ofs () || qc::VR_Carry_Held (G->self, h).ofs () != g_)
	{
		// VR_FlatGrenade_Cancel("the grenade left the hand");
		qc::VR_FlatGrenade_Cancel (self, qstr::the_grenade_left_the_hand);
		// return;
		return;
	}
	// float btn = VRGetFireButtonPressed(h);
	btn = (self->button0 * (h != qk::cVR_OffHand)) + (self->button3 * (h == qk::cVR_OffHand));
	// float pressed = btn && !self.vr_flatgren_btn;
	t8 = btn != 0.0f;
	if (QI (t8))
	{
		t8 = !self->vr_flatgren_btn;
	}
	pressed = btn && t8;
	// self.vr_flatgren_btn = btn;
	self.set (&qfields::vr_flatgren_btn, btn);
	// if(ph == VR_FLATGREN_HELD)
	if (ph == qk::VR_FLATGREN_HELD)
	{
		// if(VR_HandGrenade_Armed(g))
		t8 = qc::VR_HandGrenade_Armed (Ent (g_)) != 0.0f;
		if (QI (t8))
		{
			// VR_FlatGrenade_Set(VR_FLATGREN_ARMED); // (armed some other way)
			qc::VR_FlatGrenade_Set (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// else if(pressed)
		if (pressed != 0.0f)
		{
			// VR_HandGrenade_Arm(g, h, "flat: the fire button");
			qc::VR_HandGrenade_Arm (self, Ent (g_), h, qstr::flat_the_fire_button);
			// VR_FlatGrenade_Set(cvar_hget(cvarh_vr_flat_grenade_arm_mode) == 0 ? VR_FLATGREN_WIND : VR_FLATGREN_ARMED);
			t8 = bi::clientpref (self, G->cvarh_vr_flat_grenade_arm_mode) == 0.0f;
			if (QI (t8))
			{
				ternary_77511 = qk::VR_FLATGREN_WIND;
			}
			else
			{
				ternary_77511 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			qc::VR_FlatGrenade_Set (self, ternary_77511);
		}
		// return;
		return;
	}
	// if(ph == VR_FLATGREN_ARMED)
	if (ph == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(pressed)
		if (pressed != 0.0f)
		{
			// VR_FlatGrenade_Set(VR_FLATGREN_WIND);
			qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_WIND);
			// dprint(sprintf("flat grenade: winding up, %.2f s of fuse left\n", g.vr_gren_fuse - time));
			bi::dprint (bi::sprintf (qstr::flat_grenade_winding_up_2f_s, E (g_)->vr_gren_fuse - G->time));
		}
		// return;
		return;
	}
	// if(ph == VR_FLATGREN_WIND && !btn && !self.vr_flatgren_bykey) // (the throw key's wind-up: its release throws)
	t9 = !btn;
	if (((ph == qk::VR_FLATGREN_WIND) && t9) && !self->vr_flatgren_bykey)
	{
		// VR_FlatGrenade_LetGo(h, g, since);
		qc::VR_FlatGrenade_LetGo (h, Ent (g_), since);
	}
	// };
}

// vr_flatgrenade.qc:849
float VR_FlatThrow_Rounds (Ent self, float xHand)
{
	const FnFrame frame (fnum::VR_FlatThrow_Rounds);
	float t0;
	// return self.ammo_shells + self.ammo_nails + self.ammo_rockets + self.ammo_cells + VR_FlatReload_Unloadable(xHand);
	t0 = self->ammo_shells + self->ammo_nails;
	t0 = t0 + self->ammo_rockets;
	t0 = t0 + self->ammo_cells;
	t0 = t0 + qc::VR_FlatReload_Unloadable (self, xHand);
	return t0;
}

// vr_flatgrenade.qc:858
void VR_FlatThrow_Set (Ent self, float xPhase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Set);
	int t0;
	// self.vr_flatthrow_phase = xPhase;
	self.set (&qfields::vr_flatthrow_phase, xPhase);
	// self.vr_flatthrow_at = time;
	self.set (&qfields::vr_flatthrow_at, G->time);
	// if(xPhase != VR_FLATTHROW_THROWN)
	if (xPhase != qk::VR_FLATTHROW_THROWN)
	{
		// self.vr_flatthrow_launch = 0;
		self.set (&qfields::vr_flatthrow_launch, 0.0f);
	}
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = QI (qc::VR_FlatGrenade_SlotBits (self));
	t0 = QI (QF (t0) + qc::VR_FlatThrow_Bits (self));
	t0 = QI (QF (t0) + qc::VR_FlatGrab_Bits (self));
	self.set (&qfields::vr_flatgren, QF (t0));
	// };
}

// vr_flatgrenade.qc:870
float VR_FlatThrow_WindsUp (Ent self, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_WindsUp);
	float t0;
	int t1 = I (82359); // (read before written on a path: the VM's slot)
	// return self.vr_flatthrow_phase == VR_FLATTHROW_WIND && self.vr_flatthrow_ent == xBox;
	t0 = self->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND;
	if (QI (t0))
	{
		t1 = QI (self->vr_flatthrow_ent == xBox);
	}
	return t0 && QF (t1);
}

// doorgrab4: whether flat play's throw has xBox in its hand: wound up, or in its swing until it leaves the hand (any
// phase of the throw, the thing its own). C++ only, no table line.
float VR_FlatThrow_Has (Ent self, Ent xBox)
{
	QCPP_VM ();
	return self->vr_flatthrow_phase != 0.0f && self->vr_flatthrow_ent == xBox ? 1.0f : 0.0f;
}

// vr_flatgrenade.qc:877
float VR_FlatThrow_WindsUpWeapon (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_WindsUpWeapon);
	float t0, t1;
	// return (p.vr_flatthrow_phase == VR_FLATTHROW_WIND || p.vr_flatthrow_launch) && p.vr_flatthrow_hand == xHand &&
	t1 = E (p)->vr_flatthrow_launch;
	t0 = (E (p)->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND) || t1;
	if (QI (t0))
	{
		t1 = E (p)->vr_flatthrow_hand == xHand;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// p.vr_flatthrow_kind == 1;
		t1 = E (p)->vr_flatthrow_kind == 1.0f;
	}
	return t0 && t1;
}

// vr_flatgrenade.qc:885
float VR_FlatThrow_What (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_What);
	float ternary, ternary_77501, ternary_77503, t0, t5, t6;
	int e;
	// if(VR_FlatReload_Busy(self, xHand))
	t0 = qc::VR_FlatReload_Busy (self, xHand) != 0.0f;
	if (QI (t0))
	{
		// return 0;
		return 0.0f;
	}
	// if(!VRIsHandWeaponless(self, xHand))
	t6 = self->weapon2 * (xHand == qk::cVR_OffHand);
	if (!(((self->weapon * (xHand != qk::cVR_OffHand)) + t6) == 0.0f))
	{
		// return 1;
		return 1.0f;
	}
	// if(VR_Hand_Kind(self, xHand) == VR_HOLD_EMBED)
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->vr_hold_kind_off;
	}
	else
	{
		ternary = self->vr_hold_kind_main;
	}
	if (ternary == qk::VR_HOLD_EMBED)
	{
		// return 4;
		return 4.0f;
	}
	// if(VR_Hand_Kind(self, xHand) == VR_HOLD_DRAG)
	if (xHand == qk::cVR_OffHand)
	{
		ternary_77501 = self->vr_hold_kind_off;
	}
	else
	{
		ternary_77501 = self->vr_hold_kind_main;
	}
	if (ternary_77501 == qk::VR_HOLD_DRAG)
	{
		// return 3; // (a big prop dragged by its surface: dropped and thrown as a ragdoll held, vr_flatgrab.qc)
		return 3.0f;
	}
	// entity e = VR_Carry_Held(self, xHand);
	e = qc::VR_Carry_Held (self, xHand).ofs ();
	// if(e != world && !e.vr_grenade)
	t5 = e != G->world.ofs ();
	if (QI (t5))
	{
		t6 = !E (e)->vr_grenade;
	}
	if (t5 && t6)
	{
		// return isragdoll(e) ? 3 : 2;
		t5 = bi::isragdoll (Ent (e)) != 0.0f;
		if (QI (t5))
		{
			ternary_77503 = 3.0f;
			return ternary_77503;
		}
		ternary_77503 = 2.0f;
		return ternary_77503;
	}
	// return 0;
	return 0.0f;
}

// vr_flatgrenade.qc:913
float VR_FlatThrow_Choose (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Choose);
	float wOff, wMain;
	// float wOff = VR_FlatThrow_What(cVR_OffHand);
	wOff = qc::VR_FlatThrow_What (self, qk::cVR_OffHand);
	// float wMain = VR_FlatThrow_What(cVR_MainHand);
	wMain = qc::VR_FlatThrow_What (self, qk::cVR_MainHand);
	// if(wOff == 2 || wOff == 3) { return cVR_OffHand; }
	if ((wOff == 2.0f) || (wOff == 3.0f))
	{
		return 0.0f;
	}
	// if(wMain == 2 || wMain == 3) { return cVR_MainHand; }
	if ((wMain == 2.0f) || (wMain == 3.0f))
	{
		return qk::cVR_MainHand;
	}
	// if(wOff == 4) { return cVR_OffHand; }
	if (wOff == 4.0f)
	{
		return 0.0f;
	}
	// if(wMain == 4) { return cVR_MainHand; }
	if (wMain == 4.0f)
	{
		return qk::cVR_MainHand;
	}
	// if(wOff == 1) { return cVR_OffHand; }
	if (wOff == 1.0f)
	{
		return 0.0f;
	}
	// if(wMain == 1) { return cVR_MainHand; }
	if (wMain == 1.0f)
	{
		return 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_flatgrenade.qc:927
void VR_FlatThrow_BeginWind (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_BeginWind);
	float t3 = F (77512); // (read before written on a path: the VM's slot)
	float kind, gph, h, other, both, t1, t2;
	int ternary, e, ternary_77506, ternary_77507, ternary_77508;
	// float kind = self.vr_flatthrow_kind;
	kind = self->vr_flatthrow_kind;
	// if(kind == 5)
	if (kind == 5.0f)
	{
		// float gph = self.vr_flatgren_phase;
		gph = self->vr_flatgren_phase;
		// if(gph != VR_FLATGREN_HELD && gph != VR_FLATGREN_ARMED)
		if ((gph != qk::VR_FLATGREN_HELD) && (gph != G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
		{
			// VR_FlatThrow_Set(0);
			qc::VR_FlatThrow_Set (self, 0.0f);
			// return;
			return;
		}
		// self.vr_flatthrow_phase = 0;
		self.set (&qfields::vr_flatthrow_phase, 0.0f);
		// VR_FlatGrenade_Set(VR_FLATGREN_WIND);
		qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_WIND);
		// self.vr_flatgren_bykey = TRUE;
		self.set (&qfields::vr_flatgren_bykey, 1.0f);
		// dprint(sprintf("flat throw: B: the %s hand winds up its grenade (%s)\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand),
		// gph == VR_FLATGREN_ARMED ? "armed" : "unarmed: a dud"));
		t1 = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).bits ();
		if (gph == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			ternary = qstr::armed.id ();
		}
		else
		{
			ternary = qstr::unarmed_a_dud.id ();
		}
		bi::dprint (bi::sprintf (qstr::flat_throw_b_the_s_hand, t1, ternary));
		// return;
		return;
	}
	// float h = self.vr_flatthrow_hand;
	h = self->vr_flatthrow_hand;
	// float other = VRGetOtherHand(h);
	other = (0.0f * (h != qk::cVR_OffHand)) + (h == qk::cVR_OffHand);
	// entity e = self.vr_flatthrow_ent;
	e = self->vr_flatthrow_ent.ofs ();
	// float both = FALSE;
	both = 0.0f;
	// if(kind == 2)
	switch (qcpp_case (kind))
	{
		case 2:
			// if(e != world && e.carry_2h && VR_Carry_Held(self, other) == e)
			t3 = E (e)->carry_2h;
			t2 = (e != G->world.ofs ()) && t3;
			if (QI (t2))
			{
				t3 = qc::VR_Carry_Held (self, other).ofs () == e;
			}
			if (t2 && t3)
			{
				// both = TRUE;
				both = 1.0f;
				// h = cVR_MainHand;
				h = qk::cVR_MainHand;
				// VR_Carry_EndTwoHands(e); // (the off hand lets go now, the main hand winds up and throws it alone)
				qc::VR_Carry_EndTwoHands (self, Ent (e));
			}
			// else if(kind == 3)
			break;
		case 3:
			// both = (e != world && VR_FlatGrab_Held(self, other) == e);
			t2 = e != G->world.ofs ();
			if (QI (t2))
			{
				t3 = qc::VR_FlatGrab_Held (self, other).ofs () == e;
			}
			both = t2 && t3;
			// if(both)
			if (both != 0.0f)
			{
				// h = cVR_MainHand;
				h = qk::cVR_MainHand;
			}
			// else if(kind == 1)
			break;
		case 1:
			// both = VR_FlatGrenade_OnGrip(other); // (the other hand on this weapon's grip)
			both = qc::VR_FlatGrenade_OnGrip (self, other);
			break;
	}
	// self.vr_flatthrow_hand = h;
	self.set (&qfields::vr_flatthrow_hand, h);
	// self.vr_flatthrow_both = both;
	self.set (&qfields::vr_flatthrow_both, both);
	// VR_FlatThrow_Set(VR_FLATTHROW_WIND);
	qc::VR_FlatThrow_Set (self, qk::VR_FLATTHROW_WIND);
	// vr_flatthrow_refused = 0;
	G->vr_flatthrow_refused = 0.0f;
	// vr_flatthrow_ammo0 = VR_FlatThrow_Rounds(h);
	G->vr_flatthrow_ammo0 = qc::VR_FlatThrow_Rounds (self, h);
	// dprint(sprintf("flat throw: B: the %s hand winds up %s%s (ammo %g)\n", VR_FlatGrenade_HandName(h),
	// kind == 1 ? sprintf("weapon %g", self.vr_flatthrow_wid) : e.classname,
	t3 = qc::VR_FlatGrenade_HandName (h).bits ();
	if (kind == 1.0f)
	{
		t2 = bi::sprintf (qstr::weapon_g, self->vr_flatthrow_wid).bits ();
		ternary_77506 = QI (t2);
	}
	else
	{
		ternary_77506 = E (e)->classname.id ();
		// both ? (kind == 3 ? " (held in both hands)" : " (held in both hands: the other hand lets go)") : "", vr_flatthrow_ammo0));
	}
	if (both != 0.0f)
	{
		if (kind == 3.0f)
		{
			ternary_77507 = qstr::held_in_both_hands.id ();
		}
		else
		{
			ternary_77507 = qstr::held_in_both_hands_the_other.id ();
		}
		ternary_77508 = ternary_77507;
	}
	else
	{
		ternary_77508 = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::flat_throw_b_the_s_hand_2, t3, ternary_77506, ternary_77508, G->vr_flatthrow_ammo0));
	// };
}

// vr_flatgrenade.qc:981
void VR_FlatThrow_Press (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Press);
	float t1 = F (77506); // (read before written on a path: the VM's slot)
	float t5 = F (82370); // (read before written on a path: the VM's slot)
	float gph, h, kind, ternary_77504, t0;
	int e, ternary;
	// if(!VR_FlatPlay(self) || self.health <= 0 || !self.ishuman ||
	t0 = !qc::VR_FlatPlay (self);
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// self.vr_flatthrow_phase == VR_FLATTHROW_WIND || self.vr_flatthrow_phase == VR_FLATTHROW_PENDING ||
		t1 = self->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND;
	}
	t0 = (t0 || t1) || self->vr_flatthrow_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// self.vr_flatthrow_launch || self.vr_flatgren_launch) // (the release: still in the hand, about to leave it)
	t0 = t0 || self->vr_flatthrow_launch;
	if (t0 || self->vr_flatgren_launch)
	{
		// return;
		return;
	}
	// float gph = self.vr_flatgren_phase;
	gph = self->vr_flatgren_phase;
	// if(gph == VR_FLATGREN_HELD || gph == VR_FLATGREN_ARMED)
	if ((gph == qk::VR_FLATGREN_HELD) || (gph == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// self.vr_flatthrow_hand = self.vr_flatgren_hand;
		self.set (&qfields::vr_flatthrow_hand, self->vr_flatgren_hand);
		// self.vr_flatthrow_ent = self.vr_flatgren_ent;
		self.set (&qfields::vr_flatthrow_ent, self->vr_flatgren_ent);
		// self.vr_flatthrow_wid = 0;
		self.set (&qfields::vr_flatthrow_wid, 0.0f);
		// self.vr_flatthrow_kind = 5;
		self.set (&qfields::vr_flatthrow_kind, 5.0f);
		// self.vr_flatthrow_both = FALSE;
		self.set (&qfields::vr_flatthrow_both, 0.0f);
		// self.vr_flatthrow_press_at = time;
		self.set (&qfields::vr_flatthrow_press_at, G->time);
		// VR_FlatThrow_Set(VR_FLATTHROW_PENDING);
		qc::VR_FlatThrow_Set (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if(cvar_hget(cvarh_vr_flat_throw_tap_time) <= 0)
		t0 = qbi::cvar_hget (G->cvarh_vr_flat_throw_tap_time) <= 0.0f;
		if (QI (t0))
		{
			// VR_FlatThrow_BeginWind();
			qc::VR_FlatThrow_BeginWind (self);
		}
		// return;
		return;
	}
	// if(gph)
	if (gph != 0.0f)
	{
		// dprint(sprintf("flat throw: B: the %s hand is busy with a grenade (phase %g)\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand), gph));
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).id ();
		bi::dprint (bi::sprintf (qstr::flat_throw_b_the_s_hand_3, F (OFS_RETURN), gph));
		// return;
		return;
	}
	// A lit prop's attack button uses the same wind-up, release, aim
	// preview and follow-through as B, without B's tap-to-drop delay.
	bool byAttack = false;
	h = qc::VR_FlatThrow_Choose (self);
	for (int side : {1, 0})
	{
		if (!(side ? self->button0 : self->button3))
			continue;
		const Ent prop = qc::VR_Carry_Held (self, static_cast<float> (side));
		if (prop != G->world && (prop->vr_debris == 3.f || prop->vr_debris == 4.f) && prop->vr_gren_lit == 1.f &&
		    qc::VR_FlatThrow_What (self, static_cast<float> (side)) == 2.f)
		{
			h = static_cast<float> (side);
			byAttack = true;
			break;
		}
	}
	// if(h < 0)
	if (h < 0.0f)
	{
		// dprint("flat throw: B: nothing in either hand to drop or throw\n");
		bi::dprint (qstr::flat_throw_b_nothing_in_either);
		// return;
		return;
	}
	// float kind = VR_FlatThrow_What(h);
	kind = qc::VR_FlatThrow_What (self, h);
	// entity e = (kind == 2 || kind == 3) ? VR_FlatGrab_Held(self, h) : world;
	if ((kind == 2.0f) || (kind == 3.0f))
	{
		t0 = qc::VR_FlatGrab_Held (self, h).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = G->world.ofs ();
	}
	e = ternary;
	// self.vr_flatthrow_hand = h;
	self.set (&qfields::vr_flatthrow_hand, h);
	// self.vr_flatthrow_ent = e;
	self.set (&qfields::vr_flatthrow_ent, Ent (e));
	// self.vr_flatthrow_wid = kind == 1 ? VRGetEntWeapon(self, h) : 0;
	if (kind == 1.0f)
	{
		t5 = self->weapon2 * (h == qk::cVR_OffHand);
		ternary_77504 = (self->weapon * (h != qk::cVR_OffHand)) + t5;
	}
	else
	{
		ternary_77504 = 0.0f;
	}
	self.set (&qfields::vr_flatthrow_wid, ternary_77504);
	// self.vr_flatthrow_kind = kind;
	self.set (&qfields::vr_flatthrow_kind, kind);
	// self.vr_flatthrow_both = FALSE;
	self.set (&qfields::vr_flatthrow_both, 0.0f);
	// self.vr_flatthrow_press_at = time;
	self.set (&qfields::vr_flatthrow_press_at, G->time);
	// VR_FlatThrow_Set(VR_FLATTHROW_PENDING);
	qc::VR_FlatThrow_Set (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(kind != 4 && cvar_hget(cvarh_vr_flat_throw_tap_time) <= 0)
	if (byAttack || (kind != 4.0f && qbi::cvar_hget (G->cvarh_vr_flat_throw_tap_time) <= 0.0f))
	{
		// VR_FlatThrow_BeginWind();
		qc::VR_FlatThrow_BeginWind (self);
	}
	// };
}

// vr_flatgrenade.qc:1033
void VR_FlatThrow_SetHand (Ent self, float xHand, glm::vec3 xVel, glm::vec3 xAVel, glm::vec3 xFrom, glm::vec3 xRot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_SetHand);
	// if(xHand == cVR_OffHand)
	if (xHand == qk::cVR_OffHand)
	{
		// self.offhandthrowvel = xVel; self.offhandthrowflick = '0 0 0'; self.offhandavel = xAVel;
		self.set (&qfields::offhandthrowvel, xVel);
		self.set (&qfields::offhandthrowflick, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::offhandavel, xAVel);
		// self.offhandthrowpos = xFrom; self.offhandthrowage = 0; self.offhandrot = xRot;
		self.set (&qfields::offhandthrowpos, xFrom);
		self.set (&qfields::offhandthrowage, 0.0f);
		self.set (&qfields::offhandrot, xRot);
		// return;
		return;
	}
	// self.handthrowvel = xVel; self.handthrowflick = '0 0 0'; self.handavel = xAVel;
	self.set (&qfields::handthrowvel, xVel);
	self.set (&qfields::handthrowflick, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::handavel, xAVel);
	// self.handthrowpos = xFrom; self.handthrowage = 0; self.handrot = xRot;
	self.set (&qfields::handthrowpos, xFrom);
	self.set (&qfields::handthrowage, 0.0f);
	self.set (&qfields::handrot, xRot);
	// };
}

// vr_flatgrenade.qc:1050
void VR_FlatThrow_Drop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Drop);
	const Ent self = game::self ();
	float t1 = F (77570); // (read before written on a path: the VM's slot)
	float t11 = F (77580); // (read before written on a path: the VM's slot)
	float t15 = F (77584); // (read before written on a path: the VM's slot)
	float t24 = F (77593); // (read before written on a path: the VM's slot)
	float h, kind, held, dropSpeed, mG, oG, revHeld, was2h, last2h, t0, t13, t26, t29;
	int rag, dropped, g_, e;
	glm::vec3 dvel, from, dir, rot, mV, mF, mA, mP, mR, oV, oF, oA, oP, oR, ternary, ternary_77552, v3;
	// float h = self.vr_flatthrow_hand;
	h = self->vr_flatthrow_hand;
	// float kind = self.vr_flatthrow_kind;
	kind = self->vr_flatthrow_kind;
	// float held = time - self.vr_flatthrow_press_at;
	held = G->time - self->vr_flatthrow_press_at;
	// float dropSpeed = max(0, cvar_hget(cvarh_vr_flat_throw_drop_speed));
	dropSpeed = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_drop_speed));
	// if(kind == 4)
	if (kind == 4.0f)
	{
		// VR_Forcegrab_FlatDropHand(h);
		qc::VR_Forcegrab_FlatDropHand (h);
		// VR_FlatThrow_Set(0);
		qc::VR_FlatThrow_Set (self, 0.0f);
		// return;
		return;
	}
	// if(kind == 3)
	if (kind == 3.0f)
	{
		// entity rag = self.vr_flatthrow_ent;
		rag = self->vr_flatthrow_ent.ofs ();
		// if(rag != world && (VR_FlatGrab_Held(self, cVR_OffHand) == rag || VR_FlatGrab_Held(self, cVR_MainHand) == rag))
		t0 = rag != G->world.ofs ();
		if (QI (t0))
		{
			t1 = qc::VR_FlatGrab_Held (G->self, qk::cVR_OffHand).ofs () == rag ||
			     qc::VR_FlatGrab_Held (G->self, qk::cVR_MainHand).ofs () == rag;
		}
		if (t0 && t1)
		{
			// makevectors(self.v_angle);
			bi::makevectors (self->v_angle);
			// vector dvel = v_forward * (dropSpeed * 0.5 * VRMetersToUnits());
			t0 = dropSpeed * 0.5f;
			t0 = t0 * qc::VRMetersToUnits ();
			dvel = G->v_forward * t0;
			// VR_FlatGrab_ReleaseHeld(rag, dvel);
			qc::VR_FlatGrab_ReleaseHeld (self, Ent (rag), dvel);
			// VR_FlatGrab_NoteThrown(rag);
			qc::VR_FlatGrab_NoteThrown (self, Ent (rag));
			// dprint(sprintf("flat drop: ragdoll %s dropped by the %s hand after %.2f s\n", rag.classname, VR_FlatGrenade_HandName(h), held));
			I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (h).id ();
			bi::dprint (
			    bi::sprintf (qstr::flat_drop_ragdoll_s_dropped_by, E (rag)->classname.bits (), F (OFS_RETURN), held));
		}
		// VR_FlatThrow_Set(0);
		qc::VR_FlatThrow_Set (self, 0.0f);
		// return;
		return;
	}
	// vector from = VR_FlatThrow_From(h, 0);
	from = qc::VR_FlatThrow_From (self, h, 0.0f);
	// vector dir = vr_flatthrow_dir;
	dir = G->vr_flatthrow_dir;
	// vector rot = VRGetHandRot(h);
	rot = (self->handrot * float (h != qk::cVR_OffHand)) + (self->offhandrot * float (h == qk::cVR_OffHand));
	// vector mV = self.handthrowvel, mF = self.handthrowflick, mA = self.handavel, mP = self.handthrowpos, mR = self.handrot;
	mV = self->handthrowvel;
	mF = self->handthrowflick;
	mA = self->handavel;
	mP = self->handthrowpos;
	mR = self->handrot;
	// float mG = self.handthrowage;
	mG = self->handthrowage;
	// vector oV = self.offhandthrowvel, oF = self.offhandthrowflick, oA = self.offhandavel, oP = self.offhandthrowpos, oR = self.offhandrot;
	oV = self->offhandthrowvel;
	oF = self->offhandthrowflick;
	oA = self->offhandavel;
	oP = self->offhandthrowpos;
	oR = self->offhandrot;
	// float oG = self.offhandthrowage;
	oG = self->offhandthrowage;
	// float revHeld = (kind == 1 && !VRIsHandWeaponless(self, h) && VRGetEntWeapon(self, h) == self.vr_flatthrow_wid &&
	t1 = kind == 1.0f && !(((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == 0.0f);
	if (QI (t1))
	{
		t13 = (self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand));
		t11 = t13 == self->vr_flatthrow_wid;
	}
	t1 = t1 && t11;
	if (QI (t1))
	{
		// (VRGetEntWeaponFlags(self, h) & QVR_WPNFLAG_REVGRIP) != 0);
		t15 = (float)((int)((self->weaponflags * (h != qk::cVR_OffHand)) + (self->weaponflags2 * (h == qk::cVR_OffHand))) &
		              (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f;
	}
	revHeld = t1 && t15;
	// VR_FlatThrow_SetHand(h, dir * dropSpeed, '0 0 0', from, revHeld ? (h == cVR_MainHand ? mR : oR) : rot);
	v3 = dir * dropSpeed;
	if (revHeld != 0.0f)
	{
		if (h == qk::cVR_MainHand)
		{
			ternary = mR;
		}
		else
		{
			ternary = oR;
		}
		ternary_77552 = ternary;
	}
	else
	{
		ternary_77552 = rot;
	}
	qc::VR_FlatThrow_SetHand (self, h, v3, glm::vec3 (0.0f, 0.0f, 0.0f), from, ternary_77552);
	// entity dropped = world;
	dropped = G->world.ofs ();
	// if(kind == 5)
	if (kind == 5.0f)
	{
		// entity g = self.vr_flatgren_ent;
		g_ = self->vr_flatgren_ent.ofs ();
		// if(g != world && VR_Carry_Held(self, h) == g)
		t1 = g_ != G->world.ofs ();
		if (QI (t1))
		{
			t15 = qc::VR_Carry_Held (G->self, h).ofs () == g_;
		}
		if (t1 && t15)
		{
			// VR_Carry_Release(h, g);
			qc::VR_Carry_Release (h, Ent (g_));
			// dropped = g;
			dropped = g_;
		}
		// VR_FlatGrenade_Cancel("dropped");
		qc::VR_FlatGrenade_Cancel (self, qstr::dropped);
		// else if(kind == 2)
	}
	else if (kind == 2.0f)
	{
		// entity e = self.vr_flatthrow_ent;
		e = self->vr_flatthrow_ent.ofs ();
		// if(e != world && VR_Carry_Held(self, h) == e)
		t1 = e != G->world.ofs ();
		if (QI (t1))
		{
			t15 = qc::VR_Carry_Held (G->self, h).ofs () == e;
		}
		if (t1 && t15)
		{
			// if(e.carry_2h)
			if (E (e)->carry_2h != 0.0f)
			{
				// VR_Carry_EndTwoHands(e);
				qc::VR_Carry_EndTwoHands (self, Ent (e));
			}
			// float was2h = e.carry_2h_end;
			was2h = E (e)->carry_2h_end;
			// e.carry_2h_end = 0;
			Ent (e).set (&qfields::carry_2h_end, 0.0f);
			// VR_Carry_Release(h, e);
			qc::VR_Carry_Release (h, Ent (e));
			// e.carry_2h_end = was2h;
			Ent (e).set (&qfields::carry_2h_end, was2h);
			// dropped = e;
			dropped = e;
		}
		// else if(kind == 1 && !VRIsHandWeaponless(self, h) && VRGetEntWeapon(self, h) == self.vr_flatthrow_wid)
	}
	else
	{
		t1 = kind == 1.0f &&
		     !(((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == 0.0f);
		if (QI (t1))
		{
			t26 = (self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand));
			t24 = t26 == self->vr_flatthrow_wid;
		}
		if (t1 && t24)
		{
			// float last2h = self.last_2h_time;
			last2h = self->last_2h_time;
			// self.last_2h_time = 0;
			self.set (&qfields::last_2h_time, 0.0f);
			// vr_wpn_dropped = world;
			G->vr_wpn_dropped = G->world;
			// DropWeaponInHand(self, h, VRGetEntWeapon(self, h), VRGetEntWeaponFlags(self, h));
			t29 = (self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand));
			qc::DropWeaponInHand (self,
			                      G->self,
			                      h,
			                      t29,
			                      (self->weaponflags * (h != qk::cVR_OffHand)) +
			                          (self->weaponflags2 * (h == qk::cVR_OffHand)));
			// VRHandStopFiring(self, h);
			qc::VRHandStopFiring (G->self, h);
			// dropped = vr_wpn_dropped;
			dropped = G->vr_wpn_dropped.ofs ();
			// self.last_2h_time = last2h;
			self.set (&qfields::last_2h_time, last2h);
		}
		// self.handthrowvel = mV; self.handthrowflick = mF; self.handavel = mA; self.handthrowpos = mP; self.handrot = mR;
	}
	self.set (&qfields::handthrowvel, mV);
	self.set (&qfields::handthrowflick, mF);
	self.set (&qfields::handavel, mA);
	self.set (&qfields::handthrowpos, mP);
	self.set (&qfields::handrot, mR);
	// self.handthrowage = mG;
	self.set (&qfields::handthrowage, mG);
	// self.offhandthrowvel = oV; self.offhandthrowflick = oF; self.offhandavel = oA; self.offhandthrowpos = oP; self.offhandrot = oR;
	self.set (&qfields::offhandthrowvel, oV);
	self.set (&qfields::offhandthrowflick, oF);
	self.set (&qfields::offhandavel, oA);
	self.set (&qfields::offhandthrowpos, oP);
	self.set (&qfields::offhandrot, oR);
	// self.offhandthrowage = oG;
	self.set (&qfields::offhandthrowage, oG);
	// VR_FlatThrow_Set(0);
	qc::VR_FlatThrow_Set (self, 0.0f);
	// if(dropped != world)
	if (dropped != G->world.ofs ())
	{
		// VR_FlatGrab_NoteThrown(dropped);
		qc::VR_FlatGrab_NoteThrown (self, Ent (dropped));
		// vr_flatthrow_last = dropped;
		G->vr_flatthrow_last = Ent (dropped);
		// vr_flatthrow_from = dropped.origin;
		G->vr_flatthrow_from = E (dropped)->origin;
		// vr_flatthrow_watch = time + 4;
		G->vr_flatthrow_watch = G->time + 4.0f;
		// vr_flatthrow_hitwho = world;
		G->vr_flatthrow_hitwho = G->world;
		// dropped.classname, VR_FlatGrenade_HandName(h), held, dropSpeed, vlen(dropped.velocity)));
		t29 = qc::VR_FlatGrenade_HandName (h).bits ();
		bi::dprint (bi::sprintf (qstr::flat_drop_s_dropped_by_the,
		                         E (dropped)->classname.bits (),
		                         t29,
		                         held,
		                         dropSpeed,
		                         qbi::vlen (E (dropped)->velocity)));
	}
	// };
}

// vr_flatgrenade.qc:1151
float VR_FlatThrow_Speed (float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Speed);
	float full, k, lo, hi;
	// float full = min(5, max(0.05, cvar_hget(cvarh_vr_flat_throw_charge_time)));
	full = qbi::min_ (5.0f, qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_flat_throw_charge_time)));
	// float k = min(1, max(0, xHeld / full));
	k = qbi::min_ (1.0f, qbi::max_ (0.0f, xHeld / full));
	// float lo = max(0, cvar_hget(cvarh_vr_flat_throw_speed_min));
	lo = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_speed_min));
	// float hi = max(lo, cvar_hget(cvarh_vr_flat_throw_speed_max));
	hi = qbi::max_ (lo, qbi::cvar_hget (G->cvarh_vr_flat_throw_speed_max));
	// return lo + (hi - lo) * k;
	return lo + ((hi - lo) * k);
}

// vr_flatgrenade.qc:1160
float VR_FlatThrow_Up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Up);
	// return min(60, max(-30, cvar_hget(cvarh_vr_flat_throw_up)));
	F (OFS_PARM0) = G->cvarh_vr_flat_throw_up;
	QCPP_BUILTIN (219736, 1, 241); // cvar_hget
	F (OFS_PARM0) = -30.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (219739, 2, 58); // max
	F (OFS_PARM0) = 60.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (219742, 2, 57); // min
	return F (OFS_RETURN);
}

// vr_flatgrenade.qc:1167
glm::vec3 VR_FlatThrow_RagVel (Ent self, Ent e, glm::vec3 xDir, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_RagVel);
	float bothRag, ragScale, handMult, ternary, t0;
	glm::vec3 v0, v1;
	// float bothRag = VR_FlatGrab_Held(self, cVR_OffHand) == e && VR_FlatGrab_Held(self, cVR_MainHand) == e;
	bothRag = qc::VR_FlatGrab_Held (self, qk::cVR_OffHand) == e && qc::VR_FlatGrab_Held (self, qk::cVR_MainHand) == e;
	// float ragScale = max(0, cvar_hget(cvarh_vr_flat_grab_ragdoll_throw));
	ragScale = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_grab_ragdoll_throw));
	// float handMult = bothRag ? 1.0 : 0.65;
	if (bothRag != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.649999976f;
	}
	handMult = ternary;
	// return xDir * (xSpeed * VRMetersToUnits() * ragScale * handMult) + self.velocity * VR_Throw_Inherit(self);
	t0 = xSpeed * qc::VRMetersToUnits ();
	v0 = xDir * ((t0 * ragScale) * handMult);
	v1 = self->velocity;
	v1 = v1 * qc::VR_Throw_Inherit (self);
	return v0 + v1;
}

// vr_flatgrenade.qc:1176
void VR_FlatThrow_Throw (float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Throw);
	const Ent self = game::self ();
	float t10 = F (77607); // (read before written on a path: the VM's slot)
	float t14 = F (77611); // (read before written on a path: the VM's slot)
	float t23 = F (77620); // (read before written on a path: the VM's slot)
	float h, kind, afterKey, ternary, full, k, speed, mG, oG, revHeld, hasOff, hasMain, was2h, last2h, spun, most,
	    outSpeed, ternary_77576, t0, t12, t25, t28, t32;
	int e, thrown, ternary_77577, ternary_77578;
	glm::vec3 from, ang, dir, spin, rot, head, mV, mF, mA, mP, mR, oV, oF, oA, oP, oR, ternary_77558, ternary_77561,
	    ragLaunchVel, ternary_77579, off, handOff, v0;
	// float h = self.vr_flatthrow_hand;
	h = self->vr_flatthrow_hand;
	// float kind = self.vr_flatthrow_kind;
	kind = self->vr_flatthrow_kind;
	// float afterKey = self.vr_flatthrow_phase == VR_FLATTHROW_THROWN ? time - self.vr_flatthrow_at : 0; // (the release's delay)
	if (self->vr_flatthrow_phase == qk::VR_FLATTHROW_THROWN)
	{
		ternary = G->time - self->vr_flatthrow_at;
	}
	else
	{
		ternary = 0.0f;
	}
	afterKey = ternary;
	// float full = min(5, max(0.05, cvar_hget(cvarh_vr_flat_throw_charge_time)));
	full = qbi::min_ (5.0f, qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_flat_throw_charge_time)));
	// float k = min(1, max(0, xHeld / full));
	k = qbi::min_ (1.0f, qbi::max_ (0.0f, xHeld / full));
	// vector from = VR_FlatThrow_From(h, VR_FlatThrow_Up());
	from = qc::VR_FlatThrow_From (self, h, qc::VR_FlatThrow_Up ());
	// vector ang = vr_flatthrow_ang;
	ang = G->vr_flatthrow_ang;
	// vector dir = vr_flatthrow_dir;
	dir = G->vr_flatthrow_dir;
	speed = flatThrowSpeed (self, kind == 2.0f ? Ent (self->vr_flatthrow_ent) : Ent (G->world), xHeld, from, dir);
	// vector spin = -v_right * max(0, cvar_hget(cvarh_vr_flat_throw_spin)); // end over end, the top going forward and down
	v0 = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right;
	spin = v0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_spin));
	// vector rot = ang;
	rot = ang;
	// rot_x = rot_x + min(90, max(-90, cvar_hget(cvarh_vr_flat_throw_release_pitch)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flat_throw_release_pitch);
	rot.x = rot.x + qbi::min_ (90.0f, qbi::max_ (-90.0f, F (OFS_RETURN)));
	// vector head = VRGetHeadPos(self);
	head = qc::VRGetHeadPos (G->self);
	// vector mV = self.handthrowvel, mF = self.handthrowflick, mA = self.handavel, mP = self.handthrowpos, mR = self.handrot;
	mV = self->handthrowvel;
	mF = self->handthrowflick;
	mA = self->handavel;
	mP = self->handthrowpos;
	mR = self->handrot;
	// float mG = self.handthrowage;
	mG = self->handthrowage;
	// vector oV = self.offhandthrowvel, oF = self.offhandthrowflick, oA = self.offhandavel, oP = self.offhandthrowpos, oR = self.offhandrot;
	oV = self->offhandthrowvel;
	oF = self->offhandthrowflick;
	oA = self->offhandavel;
	oP = self->offhandthrowpos;
	oR = self->offhandrot;
	// float oG = self.offhandthrowage;
	oG = self->offhandthrowage;
	// float revHeld = (kind == 1 && !VRIsHandWeaponless(self, h) && VRGetEntWeapon(self, h) == self.vr_flatthrow_wid &&
	t0 = kind == 1.0f && !(((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == 0.0f);
	if (QI (t0))
	{
		t12 = (self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand));
		t10 = t12 == self->vr_flatthrow_wid;
	}
	t0 = t0 && t10;
	if (QI (t0))
	{
		// (VRGetEntWeaponFlags(self, h) & QVR_WPNFLAG_REVGRIP) != 0);
		t14 = (float)((int)((self->weaponflags * (h != qk::cVR_OffHand)) + (self->weaponflags2 * (h == qk::cVR_OffHand))) &
		              (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f;
	}
	revHeld = t0 && t14;
	// VR_FlatThrow_SetHand(h, dir * speed, spin, from, revHeld ? (h == cVR_MainHand ? mR : oR) : rot);
	v0 = dir * speed;
	if (revHeld != 0.0f)
	{
		if (h == qk::cVR_MainHand)
		{
			ternary_77558 = mR;
		}
		else
		{
			ternary_77558 = oR;
		}
		ternary_77561 = ternary_77558;
	}
	else
	{
		ternary_77561 = rot;
	}
	qc::VR_FlatThrow_SetHand (self, h, v0, spin, from, ternary_77561);
	// vr_flatthrow_ammo1 = VR_FlatThrow_Rounds(h);
	G->vr_flatthrow_ammo1 = qc::VR_FlatThrow_Rounds (self, h);
	// entity e = self.vr_flatthrow_ent;
	e = self->vr_flatthrow_ent.ofs ();
	// entity thrown = world;
	thrown = G->world.ofs ();
	// vector ragLaunchVel = '0 0 0';
	ragLaunchVel = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(kind == 3 && e != world)
	if ((kind == 3.0f) && (e != G->world.ofs ()))
	{
		// float hasOff = (VR_FlatGrab_Held(self, cVR_OffHand) == e);
		hasOff = qc::VR_FlatGrab_Held (G->self, qk::cVR_OffHand).ofs () == e;
		// float hasMain = (VR_FlatGrab_Held(self, cVR_MainHand) == e);
		hasMain = qc::VR_FlatGrab_Held (G->self, qk::cVR_MainHand).ofs () == e;
		// if(hasOff || hasMain)
		if (hasOff || hasMain)
		{
			// ragLaunchVel = VR_FlatThrow_RagVel(e, dir, speed);
			ragLaunchVel = qc::VR_FlatThrow_RagVel (self, Ent (e), dir, speed);
			// VR_FlatGrab_ReleaseHeld(e, ragLaunchVel);
			qc::VR_FlatGrab_ReleaseHeld (self, Ent (e), ragLaunchVel);
			// thrown = e;
			thrown = e;
		}
		// else if(kind == 2 && e != world)
	}
	else if ((kind == 2.0f) && (e != G->world.ofs ()))
	{
		// if(VR_Carry_Held(self, h) == e)
		t0 = qc::VR_Carry_Held (G->self, h).ofs () == e;
		if (QI (t0))
		{
			// if(e.carry_2h)
			if (E (e)->carry_2h != 0.0f)
			{
				// VR_Carry_EndTwoHands(e); // (taken in both again since the wind-up began: let go of now)
				qc::VR_Carry_EndTwoHands (self, Ent (e));
			}
			// float was2h = e.carry_2h_end;
			was2h = E (e)->carry_2h_end;
			// e.carry_2h_end = 0;
			Ent (e).set (&qfields::carry_2h_end, 0.0f);
			// bayothrow: a blade carried as a prop (the loose bayonet: an engine blade) leaves the flat hand as a thrown
			// weapon does, its point along the throw's turn (CreateThrownWeapon's angles, `rot`), not as the flat hand
			// holds it (point down and back: it flew handle first, the throw's end-over-end spin turning its point away)
			if (qvr::axestick::bladeHow (Ent (e).ed ()) > 0)
			{
				bi::makevectors (rot);
				glm::vec3 bladeAng = qc::VR_AxeStick_Angles (G->v_forward, G->v_up);
				bladeAng.x = -bladeAng.x; // (a prop's angles as drawn: an alias model's pitch is Quake's other way round)
				Ent (e).set (&qfields::angles, bladeAng);
			}
			// VR_Carry_Release(h, e);
			qc::VR_Carry_Release (h, Ent (e));
			// e.carry_2h_end = was2h;
			Ent (e).set (&qfields::carry_2h_end, was2h);
			// thrown = e;
			thrown = e;
		}
		// else if(kind == 1 && !VRIsHandWeaponless(self, h) && VRGetEntWeapon(self, h) == self.vr_flatthrow_wid)
	}
	else
	{
		t0 = kind == 1.0f &&
		     !(((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == 0.0f);
		if (QI (t0))
		{
			t25 = (self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand));
			t23 = t25 == self->vr_flatthrow_wid;
		}
		if (t0 && t23)
		{
			// float last2h = self.last_2h_time;
			last2h = self->last_2h_time;
			// self.last_2h_time = 0;
			self.set (&qfields::last_2h_time, 0.0f);
			// vr_wpn_dropped = world;
			G->vr_wpn_dropped = G->world;
			// DropWeaponInHand(self, h, VRGetEntWeapon(self, h), VRGetEntWeaponFlags(self, h));
			t28 = (self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand));
			qc::DropWeaponInHand (self,
			                      G->self,
			                      h,
			                      t28,
			                      (self->weaponflags * (h != qk::cVR_OffHand)) +
			                          (self->weaponflags2 * (h == qk::cVR_OffHand)));
			// VRHandStopFiring(self, h);
			qc::VRHandStopFiring (G->self, h);
			// thrown = vr_wpn_dropped;
			thrown = G->vr_wpn_dropped.ofs ();
			// self.last_2h_time = last2h;
			self.set (&qfields::last_2h_time, last2h);
		}
		// self.handthrowvel = mV; self.handthrowflick = mF; self.handavel = mA; self.handthrowpos = mP; self.handrot = mR;
	}
	self.set (&qfields::handthrowvel, mV);
	self.set (&qfields::handthrowflick, mF);
	self.set (&qfields::handavel, mA);
	self.set (&qfields::handthrowpos, mP);
	self.set (&qfields::handrot, mR);
	// self.handthrowage = mG;
	self.set (&qfields::handthrowage, mG);
	// self.offhandthrowvel = oV; self.offhandthrowflick = oF; self.offhandavel = oA; self.offhandthrowpos = oP; self.offhandrot = oR;
	self.set (&qfields::offhandthrowvel, oV);
	self.set (&qfields::offhandthrowflick, oF);
	self.set (&qfields::offhandavel, oA);
	self.set (&qfields::offhandthrowpos, oP);
	self.set (&qfields::offhandrot, oR);
	// self.offhandthrowage = oG;
	self.set (&qfields::offhandthrowage, oG);
	// VR_FlatThrow_Set(VR_FLATTHROW_THROWN);
	qc::VR_FlatThrow_Set (self, qk::VR_FLATTHROW_THROWN);
	// if(thrown == world)
	if (thrown == G->world.ofs ())
	{
		// dprint(sprintf("flat throw: the %s hand no longer holds what it wound up with: nothing thrown\n", VR_FlatGrenade_HandName(h)));
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (h).id ();
		bi::dprint (bi::sprintf (qstr::flat_throw_the_s_hand_no, F (OFS_RETURN)));
		// return;
		return;
	}
	// VR_FlatGrab_NoteThrown(thrown);
	qc::VR_FlatGrab_NoteThrown (self, Ent (thrown));
	// float spun = vlen(thrown.vr_spin);
	spun = qbi::vlen (E (thrown)->vr_spin);
	// if(thrown.classname == "thrown_weapon" && cvar_hget(cvarh_vr_flat_throw_spin_time) && spun > 0.1)
	t28 = QCPP_SEQ (E (thrown)->classname, qstr::thrown_weapon);
	if (QI (t28))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flat_throw_spin_time);
	}
	if ((t28 && F (OFS_RETURN)) && (spun > 0.100000001f))
	{
		// float most = min(VR_FLATTHROW_SPIN_MOST, max(1, cvar_hget(cvarh_vr_throw_spin_max) / spun));
		t28 = qbi::cvar_hget (G->cvarh_vr_throw_spin_max) / spun;
		most = qbi::min_ (qk::VR_FLATTHROW_SPIN_MOST, qbi::max_ (1.0f, t28));
		// thrown.vr_spin = bladespinto(thrown, thrown.vr_spin, VR_FLATTHROW_SPIN_LEAST, most);
		Ent (thrown).set (&qfields::vr_spin,
		                  bi::bladespinto (Ent (thrown), E (thrown)->vr_spin, qk::VR_FLATTHROW_SPIN_LEAST, most));
	}
	// vr_flatthrow_count++;
	G->vr_flatthrow_count = G->vr_flatthrow_count + 1.0f;
	// vr_flatthrow_lastspeed = speed;
	G->vr_flatthrow_lastspeed = speed;
	// vr_flatthrow_lastheld = xHeld;
	G->vr_flatthrow_lastheld = xHeld;
	// vr_flatthrow_last = thrown;
	G->vr_flatthrow_last = Ent (thrown);
	// vr_flatthrow_from = thrown.origin;
	G->vr_flatthrow_from = E (thrown)->origin;
	// vr_flatthrow_watch = time + 4;
	G->vr_flatthrow_watch = G->time + 4.0f;
	// vr_flatthrow_hitwho = world;
	G->vr_flatthrow_hitwho = G->world;
	// float outSpeed = kind == 3 ? vlen(ragLaunchVel) : vlen(thrown.velocity);
	if (kind == 3.0f)
	{
		t28 = qbi::vlen (ragLaunchVel);
		ternary_77576 = t28;
	}
	else
	{
		ternary_77576 = qbi::vlen (E (thrown)->velocity);
	}
	outSpeed = ternary_77576;
	// thrown.classname, VR_FlatGrenade_HandName(h), self.vr_flatthrow_both ? (kind == 3 ? " (two-handed)" : " (one-handed: the other hand let go)") : "", xHeld, speed
	t32 = qc::VR_FlatGrenade_HandName (h).bits ();
	if (self->vr_flatthrow_both != 0.0f)
	{
		if (kind == 3.0f)
		{
			ternary_77577 = qstr::two_handed.id ();
		}
		else
		{
			ternary_77577 = qstr::one_handed_the_other_hand_let.id ();
		}
		ternary_77578 = ternary_77577;
	}
	else
	{
		ternary_77578 = qstr::empty.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::flat_throw_s_thrown_by_the, E (thrown)->classname.bits (), t32, ternary_77578, xHeld, speed, k * 100.0f));
	// dprint(sprintf("it leaves at %.0f u/s, spin %.1f rad/s\n", outSpeed, vlen(thrown.vr_spin)));
	bi::dprint (bi::sprintf (qstr::it_leaves_at_0f_u_s, outSpeed, qbi::vlen (E (thrown)->vr_spin)));
	// dprint(sprintf("flat throw:   from %v at %v (the aim %v, the eye %v)\n", thrown.origin, kind == 3 ? ragLaunchVel : thrown.velocity, self.v_angle, head));
	if (kind == 3.0f)
	{
		ternary_77579 = ragLaunchVel;
	}
	else
	{
		ternary_77579 = E (thrown)->velocity;
	}
	bi::dprint (bi::sprintf (qstr::flat_throw_from_v_at_v, E (thrown)->origin, ternary_77579, self->v_angle, head));
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// vector off = thrown.origin - head;
	off = E (thrown)->origin - head;
	// dprint(sprintf("flat throw:   left %.1f forward, %.1f right, %.1f up of the eye\n", off * v_forward, off * v_right, off * v_up));
	bi::dprint (bi::sprintf (qstr::flat_throw_left_1f_forward_1f,
	                         qdot (off, G->v_forward),
	                         qdot (off, G->v_right),
	                         qdot (off, G->v_up)));
	// vector handOff = thrown.origin - VRGetEntHandPos(self, h);
	handOff = E (thrown)->origin -
	          ((self->handpos * float (h != qk::cVR_OffHand)) + (self->offhandpos * float (h == qk::cVR_OffHand)));
	// dprint(sprintf("flat throw:   left the hand %.3f s after the key's release, %.1f units from it\n", afterKey, vlen(handOff)));
	bi::dprint (bi::sprintf (qstr::flat_throw_left_the_hand_3f, afterKey, qbi::vlen (handOff)));
	// vr_flatthrow_refused));
	bi::dprint (
	    bi::sprintf (qstr::flat_throw_ammo_g_at_the, G->vr_flatthrow_ammo0, G->vr_flatthrow_ammo1, G->vr_flatthrow_refused));
	// };
}

// vr_flatgrenade.qc:1287
void VR_FlatThrow_Release ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Release);
	const Ent self = game::self ();
	float held, rt, t0, t1;
	int g_;
	// if(self.vr_flatgren_bykey && self.vr_flatgren_phase == VR_FLATGREN_WIND)
	t0 = self->vr_flatgren_bykey;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->vr_flatgren_phase == qk::VR_FLATGREN_WIND;
	}
	if (t0 && t1)
	{
		// entity g = self.vr_flatgren_ent;
		g_ = self->vr_flatgren_ent.ofs ();
		// if(g != world && VR_Carry_Held(self, self.vr_flatgren_hand) == g)
		if (g_ != G->world.ofs () && qc::VR_Carry_Held (G->self, self->vr_flatgren_hand).ofs () == g_)
		{
			// VR_FlatGrenade_LetGo(self.vr_flatgren_hand, g, time - self.vr_flatgren_at);
			qc::VR_FlatGrenade_LetGo (self->vr_flatgren_hand, Ent (g_), G->time - self->vr_flatgren_at);
		}
		// return;
		return;
	}
	// if(self.vr_flatthrow_phase == VR_FLATTHROW_PENDING)
	if (self->vr_flatthrow_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_FlatThrow_Drop();
		qc::VR_FlatThrow_Drop ();
		// return;
		return;
	}
	// if(self.vr_flatthrow_phase == VR_FLATTHROW_WIND)
	if (self->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND)
	{
		// float held = time - self.vr_flatthrow_at;
		held = G->time - self->vr_flatthrow_at;
		// float rt = VR_FlatThrow_ReleaseTime();
		rt = qc::VR_FlatThrow_ReleaseTime ();
		// if(rt <= 0)
		if (rt <= 0.0f)
		{
			// VR_FlatThrow_Throw(held);
			qc::VR_FlatThrow_Throw (held);
			// return;
			return;
		}
		// VR_FlatThrow_Set(VR_FLATTHROW_THROWN);
		qc::VR_FlatThrow_Set (self, qk::VR_FLATTHROW_THROWN);
		// self.vr_flatthrow_launch = time + rt;
		self.set (&qfields::vr_flatthrow_launch, G->time + rt);
		// self.vr_flatthrow_held = held;
		self.set (&qfields::vr_flatthrow_held, held);
		// VR_FlatGrenade_HandName(self.vr_flatthrow_hand), held, rt));
		bi::dprint (bi::sprintf (qstr::flat_throw_the_s_hand_let,
		                         qc::VR_FlatGrenade_HandName (self->vr_flatthrow_hand).bits (),
		                         held,
		                         rt));
	}
	// };
}

// vr_flatgrenade.qc:1326
void VR_FlatThrow_Cancel (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Cancel);
	float armed, ternary, ph, h, kind, t0, t1;
	int g_, ternary_77502, ternary_77506, ternary_77507, ternary_77508;
	// if(self.vr_flatgren_bykey && self.vr_flatgren_phase == VR_FLATGREN_WIND)
	t0 = self->vr_flatgren_bykey;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->vr_flatgren_phase == qk::VR_FLATGREN_WIND;
	}
	if (t0 && t1)
	{
		// entity g = self.vr_flatgren_ent;
		g_ = self->vr_flatgren_ent.ofs ();
		// float armed = g != world && VR_HandGrenade_Armed(g);
		t0 = g_ != G->world.ofs ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_HandGrenade_Armed (Ent (g_));
		}
		armed = t0 && F (OFS_RETURN);
		// VR_FlatGrenade_Set(armed ? VR_FLATGREN_ARMED : VR_FLATGREN_HELD);
		if (armed != 0.0f)
		{
			ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		else
		{
			ternary = qk::VR_FLATGREN_HELD;
		}
		qc::VR_FlatGrenade_Set (self, ternary);
		// self.vr_flatgren_btn = TRUE; // (the button that cancelled is no fresh press: it neither arms nor winds up)
		self.set (&qfields::vr_flatgren_btn, 1.0f);
		// vr_flatthrow_cancels = vr_flatthrow_cancels + 1;
		G->vr_flatthrow_cancels = G->vr_flatthrow_cancels + 1.0f;
		// dprint(sprintf("flat throw: cancelled: the %s hand keeps its grenade (%s)\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand),
		// armed ? "armed" : "unarmed"));
		t1 = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).bits ();
		if (armed != 0.0f)
		{
			ternary_77502 = qstr::armed.id ();
		}
		else
		{
			ternary_77502 = qstr::unarmed.id ();
		}
		bi::dprint (bi::sprintf (qstr::flat_throw_cancelled_the_s_hand, t1, ternary_77502));
		// return;
		return;
	}
	// float ph = self.vr_flatthrow_phase;
	ph = self->vr_flatthrow_phase;
	// if(ph != VR_FLATTHROW_WIND && ph != VR_FLATTHROW_PENDING)
	if ((ph != qk::VR_FLATTHROW_WIND) && (ph != G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// return;
		return;
	}
	// float h = self.vr_flatthrow_hand;
	h = self->vr_flatthrow_hand;
	// float kind = self.vr_flatthrow_kind;
	kind = self->vr_flatthrow_kind;
	// vr_flatthrow_cancels = vr_flatthrow_cancels + 1;
	G->vr_flatthrow_cancels = G->vr_flatthrow_cancels + 1.0f;
	// dprint(sprintf("flat throw: cancelled: the %s hand keeps %s (ammo %g)\n", VR_FlatGrenade_HandName(h),
	// kind == 1 ? sprintf("weapon %g", self.vr_flatthrow_wid) : (kind == 5 ? "its grenade" : (self.vr_flatthrow_ent != world ?
	t1 = qc::VR_FlatGrenade_HandName (h).bits ();
	if (kind == 1.0f)
	{
		t0 = bi::sprintf (qstr::weapon_g, self->vr_flatthrow_wid).bits ();
		ternary_77506 = QI (t0);
	}
	else
	{
		if (kind == 5.0f)
		{
			ternary_77507 = qstr::its_grenade.id ();
		}
		else
		{
			if (self->vr_flatthrow_ent != G->world)
			{
				// self.vr_flatthrow_ent.classname : "what it holds")), VR_FlatThrow_Rounds(h)));
				ternary_77508 = E (self->vr_flatthrow_ent)->classname.id ();
			}
			else
			{
				ternary_77508 = qstr::what_it_holds.id ();
			}
			ternary_77507 = ternary_77508;
		}
		ternary_77506 = ternary_77507;
	}
	F (OFS_RETURN) = qc::VR_FlatThrow_Rounds (self, h);
	bi::dprint (bi::sprintf (qstr::flat_throw_cancelled_the_s_hand_2, t1, ternary_77506, F (OFS_RETURN)));
	// VR_FlatThrow_Set(0);
	qc::VR_FlatThrow_Set (self, 0.0f);
	// };
}

// vr_flatgrenade.qc:1356
float VR_FlatThrow_Guides (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Guides);
	float t1 = F (82441); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay (p);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(p.vr_flatthrow_phase == VR_FLATTHROW_WIND)
	if (E (p)->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND)
	{
		// return xHand != p.vr_flatthrow_hand;
		return xHand != E (p)->vr_flatthrow_hand;
	}
	// return p.vr_flatgren_phase == VR_FLATGREN_WIND && xHand != p.vr_flatgren_hand;
	t0 = E (p)->vr_flatgren_phase == qk::VR_FLATGREN_WIND;
	if (QI (t0))
	{
		t1 = xHand != E (p)->vr_flatgren_hand;
	}
	return t0 && t1;
}

// vr_flatgrenade.qc:1370
float VR_FlatThrow_StillHeld (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_StillHeld);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float t10 = F (82462); // (read before written on a path: the VM's slot)
	float h, kind, ternary, t0, t4, t12;
	int t2 = I (82442); // (read before written on a path: the VM's slot)
	// float h = self.vr_flatthrow_hand;
	h = self->vr_flatthrow_hand;
	// float kind = self.vr_flatthrow_kind;
	kind = self->vr_flatthrow_kind;
	// if(kind == 5)
	if (kind == 5.0f)
	{
		// return (self.vr_flatgren_phase == VR_FLATGREN_HELD || self.vr_flatgren_phase == VR_FLATGREN_ARMED) &&
		t0 = self->vr_flatgren_phase == qk::VR_FLATGREN_HELD;
		if (!QI (t0))
		{
			t1 = self->vr_flatgren_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		t0 = t0 || t1;
		if (QI (t0))
		{
			// self.vr_flatgren_ent != world && VR_Carry_Held(self, self.vr_flatgren_hand) == self.vr_flatgren_ent;
			t1 = self->vr_flatgren_ent != G->world;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (self, self->vr_flatgren_hand).ofs ();
			t1 = I (OFS_RETURN) == self->vr_flatgren_ent.ofs ();
		}
		return t0 && t1;
	}
	// if(kind == 4)
	if (kind == 4.0f)
	{
		// return VR_Hand_Kind(self, h) == VR_HOLD_EMBED;
		if (h == qk::cVR_OffHand)
		{
			ternary = self->vr_hold_kind_off;
		}
		else
		{
			ternary = self->vr_hold_kind_main;
		}
		return ternary == qk::VR_HOLD_EMBED;
	}
	// if(kind == 3)
	if (kind == 3.0f)
	{
		// return self.vr_flatthrow_ent != world &&
		t0 = self->vr_flatthrow_ent != G->world;
		if (QI (t0))
		{
			// (VR_FlatGrab_Held(self, cVR_OffHand) == self.vr_flatthrow_ent || VR_FlatGrab_Held(self, cVR_MainHand) == self.vr_flatthrow_ent);
			I (OFS_RETURN) = qc::VR_FlatGrab_Held (self, qk::cVR_OffHand).ofs ();
			t1 = I (OFS_RETURN) == self->vr_flatthrow_ent.ofs ();
			if (!QI (t1))
			{
				I (OFS_RETURN) = qc::VR_FlatGrab_Held (self, qk::cVR_MainHand).ofs ();
				t2 = QI (I (OFS_RETURN) == self->vr_flatthrow_ent.ofs ());
			}
			t1 = t1 || QF (t2);
		}
		return t0 && t1;
	}
	// if(kind == 2)
	if (kind == 2.0f)
	{
		// return self.vr_flatthrow_ent != world && VR_Carry_Held(self, h) == self.vr_flatthrow_ent;
		t0 = self->vr_flatthrow_ent != G->world;
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (self, h).ofs ();
			t1 = I (OFS_RETURN) == self->vr_flatthrow_ent.ofs ();
		}
		return t0 && t1;
	}
	// return !VRIsHandWeaponless(self, h) && VRGetEntWeapon(self, h) == self.vr_flatthrow_wid;
	t4 = !(((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == 0.0f);
	if (QI (t4))
	{
		t12 = (self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand));
		t10 = t12 == self->vr_flatthrow_wid;
	}
	return t4 && t10;
}

// vr_flatgrenade.qc:1400
glm::vec3 VR_Throw_ArcEnd (glm::vec3 xFrom, glm::vec3 xVel, float xGravity, Ent xSelf, Ent xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_ArcEnd);
	float t, dt;
	glm::vec3 p, v, q;
	// vector p = xFrom;
	p = xFrom;
	// vector v = xVel;
	v = xVel;
	// float t = 0;
	t = 0.0f;
	// float dt = VR_THROWARC_STEP;
	dt = qk::VR_THROWARC_STEP;
	// while(t < VR_THROWARC_MOST)
	for (;;)
	{
		frame.loop ();
		if (!(t < qk::VR_THROWARC_MOST))
			break;
		// vector q = p + v * dt - '0 0 1' * (0.5 * xGravity * dt * dt);
		q = (p + (v * dt)) - (glm::vec3 (0.0f, 0.0f, 1.0f) * (((0.5f * xGravity) * dt) * dt));
		// traceline(p, q, FALSE, xSelf);
		bi::traceline (p, q, 0.0f, xSelf);
		// if(trace_ent != world && trace_ent == xHeld)
		if ((G->trace_ent != G->world) && (G->trace_ent == xHeld))
		{
			// traceline(trace_endpos, q, FALSE, xHeld); // (the thing in the hand itself: on past it)
			bi::traceline (G->trace_endpos, q, 0.0f, xHeld);
		}
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// return trace_endpos;
			return G->trace_endpos;
		}
		// p = q;
		p = q;
		// v_z = v_z - xGravity * dt;
		v.z = v.z - (xGravity * dt);
		// t = t + dt;
		t = t + dt;
	}
	// }
	// return p;
	return p;
}

// vr_flatgrenade.qc:1432
void VR_FlatThrow_Aim (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Aim);
	float h, g_, kind, speed, wflags, t0, t1, t8;
	int e;
	glm::vec3 from, vel, inherit, dir, c, rot, ternary, at, v0;
	// float h = -1;
	h = -1.0f;
	// vector from = '0 0 0';
	from = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector vel = '0 0 0';
	vel = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float g = VR_Throw_Gravity();
	g_ = qc::VR_Throw_Gravity ();
	// entity e = world;
	e = G->world.ofs ();
	// vector inherit = self.velocity * VR_Throw_Inherit(self);
	v0 = self->velocity;
	inherit = v0 * qc::VR_Throw_Inherit (self);
	// if(VR_FlatPlay(self) && self.health > 0 && self.ishuman)
	t0 = qc::VR_FlatPlay (self);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->health > 0.0f;
	}
	t0 = t0 && t1;
	t1 = self->ishuman;
	if (t0 && t1)
	{
		// if(self.vr_flatgren_phase == VR_FLATGREN_WIND && self.vr_flatgren_ent != world)
		t0 = self->vr_flatgren_phase == qk::VR_FLATGREN_WIND;
		if (QI (t0))
		{
			t1 = self->vr_flatgren_ent != G->world;
		}
		if (t0 && t1)
		{
			// h = self.vr_flatgren_hand;
			h = self->vr_flatgren_hand;
			// e = self.vr_flatgren_ent;
			e = self->vr_flatgren_ent.ofs ();
			// from = VR_FlatThrow_FromShifted(h, VR_FlatGrenade_Up(), flatthrowfrom(self, h));
			F (OFS_RETURN) = qc::VR_FlatGrenade_Up ();
			t0 = F (OFS_RETURN);
			from = qc::VR_FlatThrow_FromShifted (self, h, t0, bi::flatthrowfrom (self, h));
			dir = G->vr_flatthrow_dir;
			vel = (dir * grenadeSpeed (self, G->time - self->vr_flatgren_at, from, dir)) + inherit;
			// else if(self.vr_flatthrow_phase == VR_FLATTHROW_WIND && VR_FlatThrow_StillHeld())
		}
		else
		{
			t0 = self->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_FlatThrow_StillHeld (self);
			}
			if (t0 && F (OFS_RETURN))
			{
				// h = self.vr_flatthrow_hand;
				h = self->vr_flatthrow_hand;
				// float kind = self.vr_flatthrow_kind;
				kind = self->vr_flatthrow_kind;
				// from = VR_FlatThrow_FromShifted(h, VR_FlatThrow_Up(), flatthrowfrom(self, h));
				t0 = qc::VR_FlatThrow_Up ();
				from = qc::VR_FlatThrow_FromShifted (self, h, t0, bi::flatthrowfrom (self, h));
				// vector dir = vr_flatthrow_dir;
				dir = G->vr_flatthrow_dir;
				// e = self.vr_flatthrow_ent;
				e = self->vr_flatthrow_ent.ofs ();
				speed = flatThrowSpeed (self, kind == 2.0f ? Ent (e) : Ent (G->world), G->time - self->vr_flatthrow_at, from, dir);
				// if(kind == 1)
				if (kind == 1.0f)
				{
					// float wflags = VRGetEntWeaponFlags(self, h);
					wflags = (self->weaponflags * (h != qk::cVR_OffHand)) + (self->weaponflags2 * (h == qk::cVR_OffHand));
					// vel = VR_Throw_WeaponVel(self.vr_flatthrow_wid, wflags, dir * speed, '0 0 0', 1);
					vel = qc::VR_Throw_WeaponVel (self->vr_flatthrow_wid, wflags, dir * speed, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
					// vel = VRThrowAssist(self, from, vel, g) + inherit;
					vel = qc::VRThrowAssist (self, from, vel, g_) + inherit;
					// vector c = weaponmasscentre(AD_WeaponModel(self.vr_flatthrow_wid, wflags, VRGetEntWeaponInst(self, h)));
					I (OFS_RETURN) = qc::VRGetEntWeaponInst (self, h).ofs ();
					c = bi::weaponmasscentre (Str (
					    QI (qc::AD_WeaponModel (self->vr_flatthrow_wid, wflags, Ent (QI (F (OFS_RETURN)))).bits ())));
					// vector rot = vr_flatthrow_ang;
					rot = G->vr_flatthrow_ang;
					// rot_x = rot_x + min(90, max(-90, cvar_hget(cvarh_vr_flat_throw_release_pitch)));
					rot.x = rot.x +
					        qbi::min_ (90.0f, qbi::max_ (-90.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_release_pitch)));
					// if(wflags & QVR_WPNFLAG_REVGRIP)
					if ((float)((int)wflags & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f)
					{
						// rot = h == cVR_MainHand ? self.handrot : self.offhandrot;
						if (h == qk::cVR_MainHand)
						{
							ternary = self->handrot;
						}
						else
						{
							ternary = self->offhandrot;
						}
						rot = ternary;
					}
					// makevectors(rot);
					bi::makevectors (rot);
					// from = from + v_forward * c_x - v_right * c_y + v_up * c_z;
					v0 = (from + (G->v_forward * c.x)) - (G->v_right * c.y);
					from = v0 + (G->v_up * c.z);
					// else if(kind == 2 && e != world)
				}
				else if ((kind == 2.0f) && (e != G->world.ofs ()))
				{
					// vel = VRThrowAssist(self, from, VR_Carry_ThrowVel(e, dir * speed, '0 0 0', 1), g) + inherit;
					QSETV (OFS_RETURN, qc::VR_Carry_ThrowVel (Ent (e), dir * speed, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f));
					vel = qc::VRThrowAssist (self, from, QV (OFS_RETURN), g_) + inherit;
					// else if(kind == 3 && e != world)
				}
				else if ((kind == 3.0f) && (e != G->world.ofs ()))
				{
					// vel = VR_FlatThrow_RagVel(e, dir, speed);
					vel = qc::VR_FlatThrow_RagVel (self, Ent (e), dir, speed);
					// g = cvar_hget(cvarh_sv_gravity); // (a body falls as the world's things do)
					g_ = qbi::cvar_hget (G->cvarh_sv_gravity);
					// else
					// h = -1;
				}
				else
				{
					h = -1.0f;
					// if(h < 0)
				}
			}
		}
	}
	if (h < 0.0f)
	{
		// flatthrowaim(self, -1, '0 0 0');
		bi::flatthrowaim (self, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// vector at = VR_Throw_ArcEnd(from, vel, g, self, e);
	at = qc::VR_Throw_ArcEnd (from, vel, g_, self, Ent (e));
	// flatthrowaim(self, h, at);
	bi::flatthrowaim (self, h, at);
	// if(cvar_hget(cvarh_vr_flat_grenade_debug) >= 2)
	t8 = qbi::cvar_hget (G->cvarh_vr_flat_grenade_debug) >= 2.0f;
	if (QI (t8))
	{
		// dprint(sprintf("flat throw: aim %v from %v at %v\n", at, from, vel));
		bi::dprint (bi::sprintf (qstr::flat_throw_aim_v_from_v, at, from, vel));
	}
	// };
}

// vr_flatgrenade.qc:1510
void VR_FlatThrow_WatchHit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_WatchHit);
	float t0;
	int t;
	glm::vec3 fall;
	bool t1;
	// entity t = vr_flatthrow_last;
	t = G->vr_flatthrow_last.ofs ();
	// if(!vr_flatthrow_watch || t == world || !cvar_hget(cvarh_developer))
	t1 = t == G->world.ofs ();
	if (((!G->vr_flatthrow_watch) || t1) || !qbi::cvar_hget (G->cvarh_developer))
	{
		// return;
		return;
	}
	// if(t != vr_flatthrow_hitwho)
	if (t != G->vr_flatthrow_hitwho.ofs ())
	{
		// vr_flatthrow_hitwho = t;
		G->vr_flatthrow_hitwho = Ent (t);
		// vr_flatthrow_hitvel = t.velocity;
		G->vr_flatthrow_hitvel = E (t)->velocity;
		// vr_flatthrow_hitorg = t.origin;
		G->vr_flatthrow_hitorg = E (t)->origin;
		// dprint(sprintf("flat throw: flying from %v at %v (%s)\n", t.origin, t.velocity, t.classname));
		bi::dprint (
		    bi::sprintf (qstr::flat_throw_flying_from_v_at, E (t)->origin, E (t)->velocity, E (t)->classname.bits ()));
		// return;
		return;
	}
	// if(vr_flatthrow_hitvel == '0 0 0')
	if (qveq (G->vr_flatthrow_hitvel, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return; // (printed)
		return;
	}
	// vector fall = vr_flatthrow_hitvel - '0 0 1' * (VR_Throw_Gravity() * frametime);
	F (OFS_RETURN) = qc::VR_Throw_Gravity ();
	fall = G->vr_flatthrow_hitvel - (glm::vec3 (0.0f, 0.0f, 1.0f) * (F (OFS_RETURN) * G->frametime));
	// if(vlen(t.velocity - fall) > 100 || VR_AxeStick_IsStuck(t))
	t0 = qbi::vlen (E (t)->velocity - fall) > 100.0f;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (Ent (t));
	}
	if (t0 || F (OFS_RETURN))
	{
		// dprint(sprintf("flat throw: first hit at %v (%s)\n", t.origin, t.classname));
		bi::dprint (bi::sprintf (qstr::flat_throw_first_hit_at_v, E (t)->origin, E (t)->classname.bits ()));
		// dprint(sprintf("flat throw: hit from %v at %v\n", vr_flatthrow_hitorg, vr_flatthrow_hitvel));
		bi::dprint (bi::sprintf (qstr::flat_throw_hit_from_v_at, G->vr_flatthrow_hitorg, G->vr_flatthrow_hitvel));
		// if(VR_AxeStick_IsStuck(t))
		t0 = qc::VR_AxeStick_IsStuck (Ent (t)) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("flat throw: stuck at %v\n", t.vr_stick_at)); // (its blade's edge or point in the wall)
			bi::dprint (bi::sprintf (qstr::flat_throw_stuck_at_v_nl, E (t)->vr_stick_at));
		}
		// vr_flatthrow_hitvel = '0 0 0';
		G->vr_flatthrow_hitvel = glm::vec3 (0.0f, 0.0f, 0.0f);
		// return;
		return;
	}
	// vr_flatthrow_hitvel = t.velocity;
	G->vr_flatthrow_hitvel = E (t)->velocity;
	// vr_flatthrow_hitorg = t.origin;
	G->vr_flatthrow_hitorg = E (t)->origin;
	// };
}

// vr_flatgrenade.qc:1547
void VR_FlatThrow_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Frame);
	const Ent self = game::self ();
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float t5 = F (82469); // (read before written on a path: the VM's slot)
	float stuck, down, ph, h, began, t0;
	int t, ternary, ternary_77506;
	glm::vec3 flew;
	// VR_FlatThrow_Aim();
	qc::VR_FlatThrow_Aim (self);
	// VR_FlatThrow_WatchHit();
	qc::VR_FlatThrow_WatchHit ();
	// if(vr_flatthrow_watch && vr_flatthrow_last != world && cvar_hget(cvarh_developer))
	t0 = G->vr_flatthrow_watch && (G->vr_flatthrow_last != G->world);
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_developer);
	}
	if (t0 && F (OFS_RETURN))
	{
		// entity t = vr_flatthrow_last;
		t = G->vr_flatthrow_last.ofs ();
		// float stuck = VR_AxeStick_IsStuck(t);
		stuck = qc::VR_AxeStick_IsStuck (Ent (t));
		// if(cvar_hget(cvarh_vr_flat_grenade_debug) >= 2) // (its path, a line a frame: what it met on the way)
		t0 = qbi::cvar_hget (G->cvarh_vr_flat_grenade_debug) >= 2.0f;
		if (QI (t0))
		{
			// dprint(sprintf("flat throw: path %v at %v, box %v %v\n", t.origin, t.velocity, t.mins, t.maxs));
			bi::dprint (
			    bi::sprintf (qstr::flat_throw_path_v_at_v, E (t)->origin, E (t)->velocity, E (t)->mins, E (t)->maxs));
		}
		// if(stuck || time > vr_flatthrow_watch || (t.velocity == '0 0 0' && time > vr_flatthrow_watch - 3.8))
		t0 = stuck || (G->time > G->vr_flatthrow_watch);
		if (!QI (t0))
		{
			t1 = qveq (E (t)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)) && G->time > (G->vr_flatthrow_watch - 3.79999995f);
		}
		if (t0 || t1)
		{
			// vector flew = t.origin - vr_flatthrow_from;
			flew = E (t)->origin - G->vr_flatthrow_from;
			// float down = -flew_z;
			down = 0.0f - flew.z;
			// flew_z = 0;
			flew.z = 0.0f;
			// vlen(flew), down, stuck ? "stuck" : (t.velocity == '0 0 0' ? "at rest" : "still moving"), t.origin));
			t1 = qbi::vlen (flew);
			if (stuck != 0.0f)
			{
				ternary = qstr::stuck.id ();
			}
			else
			{
				if (qveq (E (t)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
				{
					ternary_77506 = qstr::at_rest.id ();
				}
				else
				{
					ternary_77506 = qstr::still_moving.id ();
				}
				ternary = ternary_77506;
			}
			bi::dprint (
			    bi::sprintf (qstr::flat_throw_landed_s_0f_units, E (t)->classname.bits (), t1, down, ternary, E (t)->origin));
			// vr_flatthrow_watch = 0;
			G->vr_flatthrow_watch = 0.0f;
		}
		// float ph = self.vr_flatthrow_phase;
	}
	ph = self->vr_flatthrow_phase;
	// if(!ph)
	if (!QI (ph))
	{
		// return;
		return;
	}
	// float h = self.vr_flatthrow_hand;
	h = self->vr_flatthrow_hand;
	// if(!VR_FlatPlay(self) || self.health <= 0)
	t0 = !qc::VR_FlatPlay (G->self);
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// VR_FlatThrow_Set(0);
		qc::VR_FlatThrow_Set (self, 0.0f);
		// return;
		return;
	}
	// if(ph == VR_FLATTHROW_PENDING)
	if (ph == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(!VR_FlatThrow_StillHeld())
		t0 = qc::VR_FlatThrow_StillHeld (self);
		if (!QI (t0))
		{
			// VR_FlatThrow_Set(0);
			qc::VR_FlatThrow_Set (self, 0.0f);
			// return;
			return;
		}
		// if(self.vr_flatthrow_kind != 4 && time - self.vr_flatthrow_press_at >= max(0, cvar_hget(cvarh_vr_flat_throw_tap_time)))
		t0 = self->vr_flatthrow_kind != 4.0f;
		if (QI (t0))
		{
			t1 = G->time - self->vr_flatthrow_press_at;
			t1 = t1 >= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_tap_time));
		}
		if (t0 && t1)
		{
			// VR_FlatThrow_BeginWind();
			qc::VR_FlatThrow_BeginWind (self);
		}
		// return;
		return;
	}
	// if(ph == VR_FLATTHROW_WIND)
	if (ph == qk::VR_FLATTHROW_WIND)
	{
		// if(!VR_FlatThrow_StillHeld())
		t0 = qc::VR_FlatThrow_StillHeld (self);
		if (!QI (t0))
		{
			// dprint(sprintf("flat throw: the %s hand's wind-up is over: what it held is gone\n", VR_FlatGrenade_HandName(h)));
			bi::dprint (bi::sprintf (qstr::flat_throw_the_s_hand_s, qc::VR_FlatGrenade_HandName (h).bits ()));
			// VR_FlatThrow_Set(0);
			qc::VR_FlatThrow_Set (self, 0.0f);
			// return;
			return;
		}
		// else if(self.vr_flatthrow_both == 1 && self.vr_flatthrow_kind == 1 && !VRGet2HAiming(self))
		if ((self->vr_flatthrow_both == 1.0f && self->vr_flatthrow_kind == 1.0f) &&
		    !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING))))
		{
			// self.vr_flatthrow_both = 2; // (printed once)
			self.set (&qfields::vr_flatthrow_both, 2.0f);
			// dprint(sprintf("flat throw: the other hand let go of the grip, %.2f s into the wind-up\n", time - self.vr_flatthrow_at));
			bi::dprint (bi::sprintf (qstr::flat_throw_the_other_hand_let, G->time - self->vr_flatthrow_at));
		}
		// return;
		return;
	}
	// if(self.vr_flatthrow_launch) // (the release: carried on into the follow-through, it leaves the hand now)
	if (self->vr_flatthrow_launch != 0.0f)
	{
		// if(time >= self.vr_flatthrow_launch - 0.001)
		if (G->time >= (self->vr_flatthrow_launch - 0.00100000005f))
		{
			// self.vr_flatthrow_launch = 0;
			self.set (&qfields::vr_flatthrow_launch, 0.0f);
			// float began = self.vr_flatthrow_at;
			began = self->vr_flatthrow_at;
			// VR_FlatThrow_Throw(self.vr_flatthrow_held);
			qc::VR_FlatThrow_Throw (self->vr_flatthrow_held);
			// self.vr_flatthrow_at = began; // (the follow-through goes on from the key's release)
			self.set (&qfields::vr_flatthrow_at, began);
		}
		// return;
		return;
	}
	// if(time - self.vr_flatthrow_at >= VR_FlatThrow_FollowTime() - 0.001)
	t0 = G->time - self->vr_flatthrow_at;
	t5 = qc::VR_FlatThrow_FollowTime () - 0.00100000005f;
	if (t0 >= t5)
	{
		// VR_FlatThrow_Set(0);
		qc::VR_FlatThrow_Set (self, 0.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FlatThrow_ReleaseTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_ReleaseTime ();
}
void VR_FlatThrow_FollowTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_FollowTime ();
}
void VR_FlatThrow_Bits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_Bits (game::self ());
}
void VR_FlatGrenade_HandName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (F (OFS_PARM0)).id ();
}
void VR_FlatGrenade_SwapSlots ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_SwapSlots (game::self ());
	QCPP_DONEG ();
}
void VR_FlatGrenade_SlotBits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrenade_SlotBits (game::self ());
}
void VR_FlatGrenade_SlotIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrenade_SlotIn (game::self (), F (OFS_PARM0));
}
void VR_FlatGrenade_SlotOut ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_SlotOut (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatGrenade_HandBusy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrenade_HandBusy (game::self (), F (OFS_PARM0));
}
void VR_FlatGrenade_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_Set (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatGrenade_Cancel ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_Cancel (game::self (), Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FlatGrenade_OnGrip ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrenade_OnGrip (game::self (), F (OFS_PARM0));
}
void VR_FlatGrenade_HandFree ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrenade_HandFree (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_FlatGrenade_Choose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrenade_Choose (game::self ());
}
void VR_FlatGrenade_PutBack ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_PutBack ();
	QCPP_DONEG ();
}
void VR_HandGrenade_StowSlot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HandGrenade_StowSlot (F (OFS_PARM0));
}
void VR_HandGrenade_Stow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HandGrenade_Stow (F (OFS_PARM0));
}
void VR_FlatGrenade_Key ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_Key ();
	QCPP_DONEG ();
}
void VR_Wheel_GrenadeSlot ()
{
	float* const qg = qcvm->globals;
	qc::VR_Wheel_GrenadeSlot (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Wheel_Grenade ()
{
	float* const qg = qcvm->globals;
	qc::VR_Wheel_Grenade (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Wheel_TestHeld ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Wheel_TestHeld (F (OFS_PARM0));
}
void VR_Wheel_TestStow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Wheel_TestStow ();
}
void VR_FlatThrow_FromShifted ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlatThrow_FromShifted (game::self (), F (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_FlatThrow_From ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlatThrow_From (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_FlatGrenade_Speed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrenade_Speed (F (OFS_PARM0));
}
void VR_FlatGrenade_Up ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrenade_Up ();
}
void VR_FlatGrenade_Throw ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_Throw (F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_FlatGrenade_LetGo ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_LetGo (F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_FlatGrenade_Adopt ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_Adopt (game::self ());
	QCPP_DONEG ();
}
void VR_FlatGrenade_Owns ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrenade_Owns (game::self (), Ent (I (OFS_PARM0)));
}
void VR_FlatGrenade_SwapBusy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrenade_SwapBusy (Ent (I (OFS_PARM0)));
}
void VR_FlatGrenade_HandsSwapped ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_HandsSwapped (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FlatGrenade_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_Frame ();
	QCPP_DONEG ();
}
void VR_FlatGrenade_FrameSlot ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrenade_FrameSlot ();
	QCPP_DONEG ();
}
void VR_FlatThrow_Rounds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_Rounds (game::self (), F (OFS_PARM0));
}
void VR_FlatThrow_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_Set (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatThrow_WindsUp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_WindsUp (game::self (), Ent (I (OFS_PARM0)));
}
void VR_FlatThrow_WindsUpWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_WindsUpWeapon (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_FlatThrow_What ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_What (game::self (), F (OFS_PARM0));
}
void VR_FlatThrow_Choose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_Choose (game::self ());
}
void VR_FlatThrow_BeginWind ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_BeginWind (game::self ());
	QCPP_DONEG ();
}
void VR_FlatThrow_Press ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_Press (game::self ());
	QCPP_DONEG ();
}
void VR_FlatThrow_SetHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_SetHand (game::self (), F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_FlatThrow_Drop ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_Drop ();
	QCPP_DONEG ();
}
void VR_FlatThrow_Speed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_Speed (F (OFS_PARM0));
}
void VR_FlatThrow_Up ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_Up ();
}
void VR_FlatThrow_RagVel ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlatThrow_RagVel (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_FlatThrow_Throw ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_Throw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatThrow_Release ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_Release ();
	QCPP_DONEG ();
}
void VR_FlatThrow_Cancel ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_Cancel (game::self ());
	QCPP_DONEG ();
}
void VR_FlatThrow_Guides ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_Guides (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_FlatThrow_StillHeld ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatThrow_StillHeld (game::self ());
}
void VR_Throw_ArcEnd ()
{
	float* const qg = qcvm->globals;
	const glm::vec3
	    r = qc::VR_Throw_ArcEnd (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)), Ent (I (OFS_PARM4)));
	QSETV (OFS_RETURN, r);
}
void VR_FlatThrow_Aim ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_Aim (game::self ());
	QCPP_DONEG ();
}
void VR_FlatThrow_WatchHit ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_WatchHit ();
	QCPP_DONEG ();
}
void VR_FlatThrow_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatThrow_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
