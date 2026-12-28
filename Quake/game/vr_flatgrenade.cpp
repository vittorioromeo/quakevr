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
	float t0 = qbi::max_ (0.0199999996f, qbi::cvar_hget (G->cvarh_vr_flat_throw_follow_time));
	return qbi::max_ (t0, qc::VR_FlatThrow_ReleaseTime () + 0.0199999996f);
}

// vr_flatgrenade.qc:86
float VR_FlatThrow_Bits (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Bits);
	if (!QI (self->vr_flatthrow_phase))
	{
		return 0.0f;
	}
	return ((self->vr_flatthrow_phase * 16.0f) + (self->vr_flatthrow_hand == qk::cVR_MainHand ? 64.0f : 0.0f)) +
	       (self->vr_flatthrow_both != 0.0f ? 128.0f : 0.0f);
}

// vr_flatgrenade.qc:104
Str VR_FlatGrenade_HandName (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_HandName);
	int ternary;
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
	float f = self->vr_flatgren_phase;
	self.set (&qfields::vr_flatgren_phase, self->vr_flatgren2_phase);
	self.set (&qfields::vr_flatgren2_phase, f);
	f = self->vr_flatgren_hand;
	self.set (&qfields::vr_flatgren_hand, self->vr_flatgren2_hand);
	self.set (&qfields::vr_flatgren2_hand, f);
	f = self->vr_flatgren_at;
	self.set (&qfields::vr_flatgren_at, self->vr_flatgren2_at);
	self.set (&qfields::vr_flatgren2_at, f);
	f = self->vr_flatgren_btn;
	self.set (&qfields::vr_flatgren_btn, self->vr_flatgren2_btn);
	self.set (&qfields::vr_flatgren2_btn, f);
	f = self->vr_flatgren_bykey;
	self.set (&qfields::vr_flatgren_bykey, self->vr_flatgren2_bykey);
	self.set (&qfields::vr_flatgren2_bykey, f);
	f = self->vr_flatgren_launch;
	self.set (&qfields::vr_flatgren_launch, self->vr_flatgren2_launch);
	self.set (&qfields::vr_flatgren2_launch, f);
	f = self->vr_flatgren_held;
	self.set (&qfields::vr_flatgren_held, self->vr_flatgren2_held);
	self.set (&qfields::vr_flatgren2_held, f);
	f = self->vr_hgren_want;
	self.set (&qfields::vr_hgren_want, self->vr_flatgren2_want);
	self.set (&qfields::vr_flatgren2_want, f);
	int e = self->vr_flatgren_ent.ofs ();
	self.set (&qfields::vr_flatgren_ent, self->vr_flatgren2_ent);
	self.set (&qfields::vr_flatgren2_ent, Ent (e));
}

// vr_flatgrenade.qc:141
float VR_FlatGrenade_SlotBits (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_SlotBits);
	float a = self->vr_flatgren_phase != 0.0f
	              ? self->vr_flatgren_phase + (self->vr_flatgren_hand == qk::cVR_MainHand ? 8.0f : 0.0f)
	              : 0.0f;
	float b = self->vr_flatgren2_phase != 0.0f
	              ? self->vr_flatgren2_phase + (self->vr_flatgren2_hand == qk::cVR_MainHand ? 8.0f : 0.0f)
	              : 0.0f;
	return a + (b * 2048.0f);
}

// vr_flatgrenade.qc:150
float VR_FlatGrenade_SlotIn (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_SlotIn);
	if (self->vr_flatgren_phase && (self->vr_flatgren_hand != xHand))
	{
		qc::VR_FlatGrenade_SwapSlots (self);
		return 1.0f;
	}
	return 0.0f;
}

// vr_flatgrenade.qc:160
void VR_FlatGrenade_SlotOut (Ent self, float xSwapped)
{
	const FnFrame frame (fnum::VR_FlatGrenade_SlotOut);
	if (xSwapped != 0.0f)
	{
		qc::VR_FlatGrenade_SwapSlots (self);
	}
	float t0 = qc::VR_FlatGrenade_SlotBits (self);
	t0 = t0 + qc::VR_FlatThrow_Bits (self);
	self.set (&qfields::vr_flatgren, t0 + qc::VR_FlatGrab_Bits (self));
}

// vr_flatgrenade.qc:170
float VR_FlatGrenade_HandBusy (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_HandBusy);
	float t0 = self->vr_flatgren_phase;
	return (t0 && (t0 != 0.0f) && (self->vr_flatgren_hand == xHand)) ||
	       (self->vr_flatgren2_phase && (self->vr_flatgren2_hand == xHand));
}

// vr_flatgrenade.qc:176
void VR_FlatGrenade_Set (Ent self, float xPhase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Set);
	self.set (&qfields::vr_flatgren_phase, xPhase);
	self.set (&qfields::vr_flatgren_at, G->time);
	self.set (&qfields::vr_flatgren_bykey, 0.0f);
	if (xPhase != qk::VR_FLATGREN_THROWN)
	{
		self.set (&qfields::vr_flatgren_launch, 0.0f);
	}
	int t0 = QI (qc::VR_FlatGrenade_SlotBits (self));
	t0 = QI (QF (t0) + qc::VR_FlatThrow_Bits (self));
	t0 = QI (QF (t0) + qc::VR_FlatGrab_Bits (self));
	self.set (&qfields::vr_flatgren, QF (t0));
}

// vr_flatgrenade.qc:188
void VR_FlatGrenade_Cancel (Ent self, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Cancel);
	if (self->vr_flatgren_phase != 0.0f)
	{
		int t90 = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).id ();
		bi::dprint (bi::sprintf (qstr::flat_grenade_s_hand_over_s, QF (t90), xWhy));
	}
	self.set (&qfields::vr_flatgren_ent, G->world);
	// (a wheel's kind never outlives its trip)
	self.set (&qfields::vr_hgren_want, 0.0f);
	qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_NONE);
}

// vr_flatgrenade.qc:201
float VR_FlatGrenade_OnGrip (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_OnGrip);
	float t16 = F (82287); // (read before written on a path: the VM's slot)
	float t3 = !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) &&
	           (((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f);
	if (QI (t3))
	{
		t16 = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
		t16 = !(((self->weapon * (t16 != 0.0f)) + (self->weapon2 * (t16 == 0.0f))) == 0.0f);
	}
	t3 = t3 && t16;
	if (QI (t3))
	{
		int t90 = qc::VR_Carry_Held (self, xHand).ofs ();
		t16 = t90 == G->world.ofs ();
	}
	return t3 && t16;
}

// vr_flatgrenade.qc:209
float VR_FlatGrenade_HandFree (Ent self, float xHand, float xGrip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_HandFree);
	float t2 = qc::VR_FlatReload_Busy (self, (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand));
	if (!(t2 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_FlatReload_Busy (self, xHand);
	}
	if (t2 || F (OFS_RETURN))
	{
		return 0.0f;
	}
	if (xGrip != 0.0f)
	{
		t2 = qc::VR_FlatGrenade_OnGrip (self, xHand);
		if (t2 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Hand_Free (self, xHand, qk::VR_HANDFREE_GUNGRIP);
		}
		return t2 && F (OFS_RETURN);
	}
	return !qc::VR_FlatGrenade_OnGrip (self, xHand) && qc::VR_HandGrenade_PouchHandEmpty (self, xHand);
}

// vr_flatgrenade.qc:224
float VR_FlatGrenade_Choose (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Choose);
	// if(!VRIsHandWeaponless(self, cVR_MainHand) && !VRIsHandWeaponless(self, cVR_OffHand))
	if (!((self->weapon + (self->weapon2 * 0.0f)) == 0.0f) && !(((self->weapon * 0.0f) + self->weapon2) == 0.0f))
	{
		return -1.0f;
	}
	if (qc::VR_FlatGrenade_HandFree (self, qk::cVR_MainHand, 0.0f) != 0.0f)
	{
		return qk::cVR_MainHand;
	}
	if (qc::VR_FlatGrenade_HandFree (self, qk::cVR_OffHand, 0.0f) != 0.0f)
	{
		return qk::cVR_OffHand;
	}
	if (qc::VR_FlatGrenade_HandFree (self, qk::cVR_OffHand, 1.0f) != 0.0f)
	{
		return qk::cVR_OffHand;
	}
	if (qc::VR_FlatGrenade_HandFree (self, qk::cVR_MainHand, 1.0f) != 0.0f)
	{
		return qk::cVR_MainHand;
	}
	return -1.0f;
}

// vr_flatgrenade.qc:238
void VR_FlatGrenade_PutBack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_PutBack);
	const Ent self = game::self ();
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	int g_ = self->vr_flatgren_ent.ofs ();
	float h = self->vr_flatgren_hand;
	float t0 = g_ == G->world.ofs ();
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
		t1 = qc::VR_HandGrenade_Ammo (G->self, Ent (g_)) + 1.0f;
		t1 = t1 > qc::VR_HandGrenade_MaxAmmo (G->self, Ent (g_));
	}
	if (t0 || t1)
	{
		return;
	}
	qc::VR_Hand_Release (G->self, h, qstr::stow);
	Ent (g_).set (&qfields::carry_player, G->world);
	qc::VR_HandGrenade_AmmoBack (G->self, Ent (g_));
	qc::VR_HandGrenade_AmmoChanged (G->self);
	qc::sound (G->self,
	           (qk::CHAN_HAND * (h != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (h == qk::cVR_OffHand)),
	           qstr::vr_grenade_pouch_wav,
	           0.600000024f,
	           qk::ATTN_NORM);
	bi::remove (Ent (g_));
	qc::VR_FlatGrenade_Cancel (self, qstr::put_back_in_the_pouch);
}

// vr_flatgrenade.qc:265
float VR_HandGrenade_StowSlot (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_StowSlot);
	const Ent self = game::self ();
	if ((self->vr_flatgren_phase == qk::VR_FLATGREN_FETCH) && (self->vr_flatgren_hand == xHand))
	{
		qc::VR_FlatGrenade_Cancel (self, qstr::the_trip_to_the_pouch_called);
		return 1.0f;
	}
	int g_ = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if ((g_ == G->world.ofs ()) || !E (g_)->vr_hgren)
	{
		return 1.0f;
	}
	int why = G->string_null.id ();
	if (E (g_)->vr_hgren_armed != 0.0f)
	{
		why = qstr::the_grenade_is_armed_throw_it.id ();
	}
	else
	{
		float t0 = qc::VR_HandGrenade_Ammo (G->self, Ent (g_)) + 1.0f;
		if (t0 > qc::VR_HandGrenade_MaxAmmo (G->self, Ent (g_)))
		{
			why = qstr::the_pouch_is_full_throw_the.id ();
		}
	}
	if (QI (QCPP_SNE (why, G->string_null)))
	{
		G->vr_hgren_stow_refused = G->vr_hgren_stow_refused + 1.0f;
		qc::sprint (G->self, Str (why));
		qc::sound (G->self,
		           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		           qstr::vr_pack_full_wav,
		           0.699999988f,
		           qk::ATTN_NORM);
		qc::VR_HandGrenade_Haptic (G->self, xHand, 0.119999997f, 30.0f, 0.800000012f);
		bi::dprint (bi::sprintf (qstr::grenade_hand_g_not_put_back,
		                         xHand,
		                         E (g_)->vr_hgren_armed != 0.0f ? qstr::armed.id () : qstr::the_pouch_is_full.id ()));
		return 0.0f;
	}
	float flat = qc::VR_FlatPlay (G->self);
	qc::VR_Hand_Release (G->self, xHand, qstr::stow);
	Ent (g_).set (&qfields::carry_player, G->world);
	qc::VR_HandGrenade_AmmoBack (G->self, Ent (g_));
	qc::VR_HandGrenade_AmmoChanged (G->self);
	qc::VR_Carry_HoldGiven (G->self, xHand, G->world);
	qc::sound (G->self,
	           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	           qstr::vr_grenade_pouch_wav,
	           0.600000024f,
	           qk::ATTN_NORM);
	qc::VR_HandGrenade_Haptic (G->self, xHand, 0.0799999982f, 90.0f, 0.600000024f);
	if (!QI (flat))
	{
		qc::VR_CollectFx_Note (Ent (g_));
		// (drawn going in: vr_collect_fx)
		qc::VR_CollectFx_Send (self, xHand, Ent (g_), qk::QVR_HS_GRENADE_POUCH);
	}
	G->vr_hgren_stowed = G->vr_hgren_stowed + 1.0f;
	int ternary_77504 = E (g_)->vr_hgren_multi != 0.0f ? qstr::multi_grenade.id () : qstr::grenade.id ();
	float t7 = qc::VR_HandGrenade_Ammo (G->self, Ent (g_));
	bi::dprint (bi::sprintf (qstr::grenade_hand_s_put_back_in,
	                         ternary_77504,
	                         xHand,
	                         t7,
	                         E (g_)->vr_hgren_multi != 0.0f ? qstr::multi_rockets.id () : qstr::rockets.id ()));
	bi::remove (Ent (g_));
	if (self->vr_flatgren_phase && (self->vr_flatgren_hand == xHand))
	{
		qc::VR_FlatGrenade_Cancel (self, qstr::put_back_in_the_pouch_by);
	}
	return 1.0f;
}

// vr_flatgrenade.qc:320
float VR_HandGrenade_Stow (float xHand)
{
	const FnFrame frame (fnum::VR_HandGrenade_Stow);
	float sw = qc::VR_FlatGrenade_SlotIn (game::self (), xHand);
	float ok = qc::VR_HandGrenade_StowSlot (xHand);
	qc::VR_FlatGrenade_SlotOut (game::self (), sw);
	return ok;
}

// vr_flatgrenade.qc:329
void VR_FlatGrenade_Key ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Key);
	const Ent self = game::self ();
	if ((!qc::VR_FlatPlay (G->self) || !qbi::cvar_hget (G->cvarh_vr_flat_grenade) || (self->health <= 0.0f)) ||
	    !self->ishuman)
	{
		return;
	}
	float ph = self->vr_flatgren_phase;
	if (ph == qk::VR_FLATGREN_HELD)
	{
		qc::VR_FlatGrenade_PutBack ();
		return;
	}
	if ((ph == qk::VR_FLATGREN_FETCH) || (ph == qk::VR_FLATGREN_ARMED) || (ph == qk::VR_FLATGREN_WIND) ||
	    self->vr_flatgren_launch)
	{
		int t90 = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).id ();
		bi::dprint (bi::sprintf (qstr::flat_grenade_g_the_s_hand, QF (t90), ph));
		return;
	}
	if (self->ammo_rockets < 1.0f)
	{
		qc::sprint (G->self, qstr::no_rockets_for_a_grenade_nl);
		bi::dprint (qstr::flat_grenade_g_the_pouch_is);
		return;
	}
	float h = qc::VR_FlatGrenade_Choose (self);
	if (h < 0.0f)
	{
		// VRGetEntWeapon(self, cVR_MainHand), VRGetEntWeapon(self, cVR_OffHand), VRGet2HAiming(self)));
		bi::dprint (bi::sprintf (qstr::flat_grenade_g_no_free_hand,
		                         self->weapon + (self->weapon2 * 0.0f),
		                         (self->weapon * 0.0f) + self->weapon2,
		                         float (!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)))));
		return;
	}
	self.set (&qfields::vr_flatgren_hand, h);
	self.set (&qfields::vr_flatgren_ent, G->world);
	// (the pouch's own choice)
	self.set (&qfields::vr_hgren_want, 0.0f);
	qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_FETCH);
	float t3 = qc::VR_FlatGrenade_HandName (h).bits ();
	bi::dprint (
	    bi::sprintf (qstr::flat_grenade_g_the_s_hand_2,
	                 t3,
	                 qc::VR_FlatGrenade_OnGrip (self, h) != 0.0f ? qstr::off_the_weapon_s_grip.id () : qstr::empty.id ()));
}

// vr_flatgrenade.qc:373
void VR_Wheel_GrenadeSlot (float xHand, float xMulti)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wheel_GrenadeSlot);
	const Ent self = game::self ();
	int kind = xMulti != 0.0f ? qstr::cluster.id () : qstr::grenade_2.id ();
	if (!self->ishuman || !qbi::cvar_hget (G->cvarh_vr_handgrenade))
	{
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_no, xHand, kind));
		return;
	}
	int held = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if ((held != G->world.ofs ()) && E (held)->vr_hgren)
	{
		float same = (E (held)->vr_hgren_multi != 0.0f) == (xMulti != 0.0f);
		if (!QI (qc::VR_HandGrenade_Stow (xHand)))
		{
			return;
		}
		if (same != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the, xHand, kind));
			return;
		}
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_2, xHand, kind));
		// (flat-screen play's trip to the pouch with that hand: called off, another kind asked)
	}
	else
	{
		if (!QI (qc::VR_HandGrenade_Stow (xHand)))
		{
			return;
		}
	}
	if ((xMulti != 0.0f ? self->ammo_multi_rockets : self->ammo_rockets) < 1.0f)
	{
		qc::sprint (G->self,
		            Str (xMulti != 0.0f ? qstr::no_multi_rockets_for_a_grenade.id ()
		                                : qstr::no_rockets_for_a_grenade_nl.id ()));
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_3, xHand, kind));
		return;
	}
	float flat = qc::VR_FlatPlay (G->self);
	if (flat && (self->vr_flatgren_phase || self->vr_flatgren_launch))
	{
		int t90 = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).id ();
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_4, xHand, kind, QF (t90), self->vr_flatgren_phase));
		return;
	}
	int t91 = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if (t91 != G->world.ofs ())
	{
		qc::sprint (G->self, qstr::that_hand_carries_something_drop_it);
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_5, xHand, kind));
		return;
	}
	if (!(((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
	{
		// (its weapon put away)
		qc::VR_Wheel_Pick (xHand, -1.0f);
		if (!(((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
		{
			bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_its, xHand, kind));
			return;
		}
	}
	if (flat != 0.0f)
	{
		if (!qc::VR_FlatGrenade_HandFree (self, xHand, 0.0f) && !qc::VR_FlatGrenade_HandFree (self, xHand, 1.0f))
		{
			bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_6, xHand, kind));
			return;
		}
		self.set (&qfields::vr_flatgren_hand, xHand);
		self.set (&qfields::vr_flatgren_ent, G->world);
		self.set (&qfields::vr_hgren_want, xMulti != 0.0f ? qk::VR_HGREN_WANT_MULTI : qk::VR_HGREN_WANT_GRENADE);
		qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_FETCH);
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_7, xHand, kind));
		return;
	}
	if (!QI (qc::VR_HandGrenade_PouchHandEmpty (G->self, xHand)))
	{
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_the_6, xHand, kind));
		return;
	}
	self.set (&qfields::vr_hgren_want, xMulti != 0.0f ? qk::VR_HGREN_WANT_MULTI : qk::VR_HGREN_WANT_GRENADE);
	qc::VR_HandGrenade_Take (xHand);
	int g_ = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if ((g_ != G->world.ofs ()) && E (g_)->vr_hgren)
	{
		qc::VR_Carry_HoldGiven (G->self, xHand, Ent (g_));
	}
	bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_s_s,
	                         xHand,
	                         kind,
	                         g_ != G->world.ofs () ? qstr::taken_from_the_pouch.id () : qstr::nothing_came_out.id ()));
}

// vr_flatgrenade.qc:461
void VR_Wheel_Grenade (float xHand, float xMulti)
{
	const FnFrame frame (fnum::VR_Wheel_Grenade);
	float sw = qc::VR_FlatGrenade_SlotIn (game::self (), xHand);
	qc::VR_Wheel_GrenadeSlot (xHand, xMulti);
	qc::VR_FlatGrenade_SlotOut (game::self (), sw);
}

// vr_flatgrenade.qc:470
float VR_Wheel_TestHeld (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wheel_TestHeld);
	float ternary, ternary_77504, ternary_77505;
	int p = bi::nextent (G->world).ofs ();
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	int g_ = qc::VR_Carry_Held (Ent (p), xHand).ofs ();
	float r = 0.0f;
	if ((g_ != G->world.ofs ()) && E (g_)->vr_hgren)
	{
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
	if (E (p)->vr_flatgren_phase && (E (p)->vr_flatgren_hand == xHand))
	{
		r = r + (100.0f * E (p)->vr_flatgren_phase);
		return r;
	}
	// (flatmenu4: the other slot's)
	if (E (p)->vr_flatgren2_phase && (E (p)->vr_flatgren2_hand == xHand))
	{
		r = r + (100.0f * E (p)->vr_flatgren2_phase);
	}
	return r;
}

// vr_flatgrenade.qc:495
float VR_Wheel_TestStow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wheel_TestStow);
	return G->vr_hgren_stowed + (1000.0f * G->vr_hgren_stow_refused);
}

// vr_flatgrenade.qc:512
glm::vec3 VR_FlatThrow_FromShifted (Ent self, float xHand, float xUp, glm::vec3 xShift)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_FromShifted);
	glm::vec3 ternary;
	glm::vec3 head = qc::VRGetHeadPos (self);
	bi::makevectors (self->v_angle);
	glm::vec3 aim = G->v_forward;
	bi::traceline (head, head + (aim * qk::VR_FLATTHROW_AIM_FAR), 0.0f, self);
	glm::vec3 at = G->trace_endpos;
	glm::vec3 hand = ((self->handpos * float (xHand != qk::cVR_OffHand)) +
	                  (self->offhandpos * float (xHand == qk::cVR_OffHand))) +
	                 xShift;
	bi::traceline (head, hand, 1.0f, self);
	if (G->trace_fraction < 1.0f)
	{
		glm::vec3 v3 = qbi::normalize (hand - head) * 2.0f;
		ternary = G->trace_endpos - v3;
	}
	else
	{
		ternary = hand;
	}
	glm::vec3 from = ternary;
	glm::vec3 way = at - from;
	if (qdot (way, aim) < qk::VR_FLATTHROW_AIM_NEAR)
	{
		way = aim;
	}
	glm::vec3 ang = bi::vectoangles (way);
	// (vectoangles' pitch is up positive, makevectors' down positive)
	ang.x = (0.0f - ang.x) - xUp;
	G->vr_flatthrow_ang = ang;
	bi::makevectors (ang);
	G->vr_flatthrow_dir = G->v_forward;
	return from;
}

// vr_flatgrenade.qc:535
glm::vec3 VR_FlatThrow_From (Ent self, float xHand, float xUp)
{
	const FnFrame frame (fnum::VR_FlatThrow_From);
	return qc::VR_FlatThrow_FromShifted (self, xHand, xUp, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_flatgrenade.qc:542
float VR_FlatGrenade_Speed (float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Speed);
	float full = qbi::min_ (5.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_wind_full)));
	float k = qbi::min_ (1.0f, qbi::max_ (0.0f, xHeld / full));
	float lo = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_speed_min));
	float hi = qbi::max_ (lo, qbi::cvar_hget (G->cvarh_vr_flat_grenade_speed_max));
	return (lo + ((hi - lo) * k)) *
	       qbi::min_ (3.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_speed_scale)));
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
	float up = qbi::min_ (60.0f, qbi::max_ (-30.0f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_throw_up)));
	return qbi::min_ (80.0f,
	                  up + qbi::min_ (60.0f, qbi::max_ (-30.0f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_throw_pitch))));
}

// vr_flatgrenade.qc:558
void VR_FlatGrenade_Throw (float xHand, Ent g_, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Throw);
	const Ent self = game::self ();
	float full = qbi::min_ (5.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_wind_full)));
	float k = qbi::min_ (1.0f, qbi::max_ (0.0f, xHeld / full));
	float hi = qbi::max_ (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_speed_min)),
	                      qbi::cvar_hget (G->cvarh_vr_flat_grenade_speed_max));
	float up = qc::VR_FlatGrenade_Up ();
	glm::vec3 start = qc::VR_FlatThrow_From (self, xHand, up);
	glm::vec3 dir = G->vr_flatthrow_dir;
	float speed = grenadeSpeed (self, xHeld, start, dir);
	qc::VR_Hand_Release (G->self, xHand, qstr::throw_);
	bi::setorigin (g_, start);
	qc::VR_Carry_Loose (g_);
	g_.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (the carry's throw: its true-scale gravity; fast, a missile)
	qc::VR_Carry_Throw (self, g_, dir * speed);
	glm::vec3 v0 = E (g_)->velocity;
	glm::vec3 v1 = self->velocity;
	g_.set (&qfields::velocity, v0 + (v1 * qc::VR_Throw_Inherit (G->self)));
	// (the player's now; armed already)
	qc::VR_Grenade_Released (g_, xHand);
	G->vr_flatgren_thrown = G->vr_flatgren_thrown + 1.0f;
	G->vr_flatgren_lastspeed = speed;
	G->vr_flatgren_lastheld = xHeld;
	G->vr_flatgren_last = g_;
	// (developer 1: where it first meets something, VR_FlatThrow_WatchHit, as the throw key's)
	G->vr_flatthrow_last = g_;
	G->vr_flatthrow_from = start;
	G->vr_flatthrow_watch = G->time + 4.0f;
	G->vr_flatthrow_hitwho = G->world;
	glm::vec3 launchAng = bi::vectoangles (E (g_)->velocity);
	// (up positive)
	float launch = launchAng.x;
	if (launch > 180.0f)
	{
		launch = launch - 360.0f;
	}
	float t0 = qc::VR_FlatGrenade_HandName (xHand).bits ();
	bi::dprint (bi::sprintf (qstr::flat_grenade_thrown_by_the_s,
	                         t0,
	                         xHeld,
	                         qbi::vlen (E (g_)->velocity),
	                         k * 100.0f,
	                         hi,
	                         E (g_)->vr_gren_fuse - G->time));
	bi::dprint (bi::sprintf (qstr::flat_grenade_launched_1f_deg_above, launch, up, qbi::vlen (E (g_)->velocity)));
	bi::makevectors (self->v_angle);
	glm::vec3 gOff = start - qc::VRGetHeadPos (G->self);
	bi::dprint (bi::sprintf (qstr::flat_grenade_left_the_hand_3f,
	                         self->vr_flatgren_phase == qk::VR_FLATGREN_THROWN ? G->time - self->vr_flatgren_at : 0.0f,
	                         qdot (gOff, G->v_forward)));
	self.set (&qfields::vr_flatgren_ent, G->world);
	qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_THROWN);
}

// vr_flatgrenade.qc:602
void VR_FlatGrenade_LetGo (float xHand, Ent g_, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_LetGo);
	const Ent self = game::self ();
	float rt = qc::VR_FlatThrow_ReleaseTime ();
	if (rt <= 0.0f)
	{
		qc::VR_FlatGrenade_Throw (xHand, g_, xHeld);
		return;
	}
	qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_THROWN);
	self.set (&qfields::vr_flatgren_launch, G->time + rt);
	self.set (&qfields::vr_flatgren_held, xHeld);
	bi::dprint (bi::sprintf (qstr::flat_grenade_let_go_of_after, xHeld, rt));
}

// vr_flatgrenade.qc:622
void VR_FlatGrenade_Adopt (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Adopt);
	if (!qc::VR_FlatPlay (self) || !qbi::cvar_hget (G->cvarh_vr_flat_grenade) || (self->health <= 0.0f) || !self->ishuman)
	{
		return;
	}
	float h = qk::cVR_MainHand;
	int g_ = qc::VR_Carry_Held (self, h).ofs ();
	if ((g_ == G->world.ofs ()) || !E (g_)->vr_grenade || (self->vr_flatgren2_phase && (self->vr_flatgren2_hand == h)))
	{
		h = qk::cVR_OffHand;
		g_ = qc::VR_Carry_Held (self, h).ofs ();
	}
	if (self->vr_flatgren2_phase && (self->vr_flatgren2_hand == h))
	{
		return;
	}
	if ((g_ == G->world.ofs () || !E (g_)->vr_grenade) ||
	    qc::VR_Carry_Held (self, (0.0f * (h != qk::cVR_OffHand)) + (h == qk::cVR_OffHand)).ofs () == g_)
	{
		// (none; or held in both hands: the carry's two-handed throw)
		return;
	}
	if (qc::VR_FlatReload_ProcHolds (self, Ent (g_)) != 0.0f)
	{
		// (reloadmuzzle: a launcher's grenade on its way to the muzzle, the procedural reload's: not a quick grenade)
		return;
	}
	self.set (&qfields::vr_flatgren_hand, h);
	self.set (&qfields::vr_flatgren_ent, Ent (g_));
	// (a button already down arms nothing)
	self.set (&qfields::vr_flatgren_btn,
	          (self->button0 * (h != qk::cVR_OffHand)) + (self->button3 * (h == qk::cVR_OffHand)));
	qc::VR_FlatGrenade_Set (self, qc::VR_HandGrenade_Armed (Ent (g_)) != 0.0f ? qk::VR_FLATGREN_ARMED : qk::VR_FLATGREN_HELD);
	float t6 = qc::VR_FlatGrenade_HandName (h).bits ();
	int ternary_77502 = qc::VR_HandGrenade_Armed (Ent (g_)) != 0.0f ? qstr::live.id () : qstr::dud.id ();
	int ternary_77503 = qc::VR_HandGrenade_Armed (Ent (g_)) != 0.0f ? qstr::the_fire_button_throws_it.id ()
	                                                                : qstr::the_fire_button_arms_it.id ();
	bi::dprint (
	    bi::sprintf (qstr::flat_grenade_the_s_hand_took, t6, ternary_77502, E (g_)->classname.bits (), ternary_77503));
}

// vr_flatgrenade.qc:658
float VR_FlatGrenade_Owns (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_Owns);
	return (g_ != G->world) &&
	       (((self->vr_flatgren_ent == g_) && (self->vr_flatgren_phase >= qk::VR_FLATGREN_HELD) &&
	         (self->vr_flatgren_phase <= qk::VR_FLATGREN_WIND)) ||
	        (((self->vr_flatgren2_ent == g_) && (self->vr_flatgren2_phase >= qk::VR_FLATGREN_HELD)) &&
	         self->vr_flatgren2_phase <= qk::VR_FLATGREN_WIND));
}

// vr_flatgrenade.qc:669
float VR_FlatGrenade_SwapBusy (Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_SwapBusy);
	float a = E (ent)->vr_flatgren_phase;
	float b = E (ent)->vr_flatgren2_phase;
	return (a == qk::VR_FLATGREN_FETCH) || (a == qk::VR_FLATGREN_WIND) || (a == qk::VR_FLATGREN_THROWN) ||
	       E (ent)->vr_flatgren_launch || (b == qk::VR_FLATGREN_FETCH) || (b == qk::VR_FLATGREN_WIND) ||
	       (b == qk::VR_FLATGREN_THROWN) || E (ent)->vr_flatgren2_launch;
}

// vr_flatgrenade.qc:676
void VR_FlatGrenade_HandsSwapped (Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_HandsSwapped);
	float t0;
	int oself = G->self.ofs ();
	G->self = ent;
	float slot = 0.0f;
	while (frame.turn () && (slot < 2.0f))
	{
		t0 = E (G->self)->vr_flatgren_phase;
		float t1 = (t0 != 0.0f) && (E (G->self)->vr_flatgren_ent != G->world);
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->self)->vr_flatgren_hand;
			int t90 = qc::VR_Carry_Held (G->self, (0.0f * (t1 != 0.0f)) + (t1 == 0.0f)).ofs ();
			t1 = t90 == E (G->self)->vr_flatgren_ent.ofs ();
		}
		if (t0 && t1)
		{
			t0 = E (G->self)->vr_flatgren_hand;
			game::self ().set (&qfields::vr_flatgren_hand, (0.0f * (t0 != 0.0f)) + (t0 == 0.0f));
			t0 = E (G->self)->vr_flatgren_hand;
			game::self ().set (&qfields::vr_flatgren_btn,
			                   (E (G->self)->button0 * (t0 != 0.0f)) + (E (G->self)->button3 * (t0 == 0.0f)));
			bi::dprint (bi::sprintf (qstr::flat_swap_the_quick_grenade_now,
			                         qc::VR_FlatGrenade_HandName (E (G->self)->vr_flatgren_hand).bits ()));
		}
		qc::VR_FlatGrenade_SwapSlots (game::self ());
		slot = slot + 1.0f;
	}
	t0 = qc::VR_FlatGrenade_SlotBits (game::self ());
	t0 = t0 + qc::VR_FlatThrow_Bits (game::self ());
	t0 = t0 + qc::VR_FlatGrab_Bits (game::self ());
	game::self ().set (&qfields::vr_flatgren, t0);
	G->self = Ent (oself);
}

// vr_flatgrenade.qc:699
void VR_FlatGrenade_Frame ()
{
	const FnFrame frame (fnum::VR_FlatGrenade_Frame);
	const Ent self = game::self ();
	qc::VR_FlatGrenade_FrameSlot ();
	qc::VR_FlatGrenade_SwapSlots (self);
	qc::VR_FlatGrenade_FrameSlot ();
	qc::VR_FlatGrenade_SwapSlots (self);
	if ((!self->vr_flatgren_phase) && self->vr_flatgren2_phase)
	{
		qc::VR_FlatGrenade_SwapSlots (self);
	}
	float t0 = qc::VR_FlatGrenade_SlotBits (self);
	t0 = t0 + qc::VR_FlatThrow_Bits (self);
	self.set (&qfields::vr_flatgren, t0 + qc::VR_FlatGrab_Bits (self));
}

// vr_flatgrenade.qc:714
void VR_FlatGrenade_FrameSlot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrenade_FrameSlot);
	const Ent self = game::self ();
	float ph = self->vr_flatgren_phase;
	if (!QI (ph))
	{
		qc::VR_FlatGrenade_Adopt (self);
		return;
	}
	float h = self->vr_flatgren_hand;
	if (!qc::VR_FlatPlay (G->self) || (self->health <= 0.0f) || (self->vr_flatgren_at > G->time))
	{
		qc::VR_FlatGrenade_Cancel (self, Str (self->health <= 0.0f ? qstr::dead.id () : qstr::not_flat_screen_play.id ()));
		return;
	}
	float since = G->time - self->vr_flatgren_at;
	if (ph == qk::VR_FLATGREN_FETCH)
	{
		if (since < (qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_flat_grenade_fetch_time)) - 0.00100000005f))
		{
			return;
		}
		if (!QI (qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_GUNGRIP)))
		{
			qc::VR_FlatGrenade_Cancel (self, qstr::the_hand_took_something_else);
			return;
		}
		// (the back pouch's: vr_grenade.qc; its rocket leaves the reserve)
		qc::VR_HandGrenade_Take (h);
		int taken = qc::VR_Carry_Held (G->self, h).ofs ();
		if (taken == G->world.ofs () || !E (taken)->vr_hgren)
		{
			qc::VR_FlatGrenade_Cancel (self, qstr::no_grenade_came_out_of_the);
			return;
		}
		self.set (&qfields::vr_flatgren_ent, Ent (taken));
		// (a button already down arms nothing)
		self.set (&qfields::vr_flatgren_btn,
		          (self->button0 * (h != qk::cVR_OffHand)) + (self->button3 * (h == qk::cVR_OffHand)));
		qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_HELD);
		int t90 = qc::VR_FlatGrenade_HandName (h).id ();
		bi::dprint (bi::sprintf (qstr::flat_grenade_the_s_hand_has, QF (t90), since, self->ammo_rockets));
		return;
	}
	if (ph == qk::VR_FLATGREN_THROWN)
	{
		// (the release: carried on, it leaves now)
		if (self->vr_flatgren_launch && (G->time >= (self->vr_flatgren_launch - 0.00100000005f)))
		{
			self.set (&qfields::vr_flatgren_launch, 0.0f);
			int lg = self->vr_flatgren_ent.ofs ();
			if (lg != G->world.ofs () && qc::VR_Carry_Held (G->self, h).ofs () == lg)
			{
				float began = self->vr_flatgren_at;
				qc::VR_FlatGrenade_Throw (h, Ent (lg), self->vr_flatgren_held);
				// (the follow-through goes on from the key's release)
				self.set (&qfields::vr_flatgren_at, began);
				return;
			}
			bi::dprint (bi::sprintf (qstr::flat_grenade_the_s_hand_no, qc::VR_FlatGrenade_HandName (h).bits ()));
			self.set (&qfields::vr_flatgren_ent, G->world);
			return;
		}
		if (self->vr_flatgren_launch != 0.0f)
		{
			return;
		}
		float t4 = qc::VR_FlatThrow_FollowTime () - 0.00100000005f;
		if (since >= t4)
		{
			t4 = qc::VR_FlatGrenade_HandName (h).bits ();
			int t91 = qc::VR_Carry_Held (G->self, h).ofs ();
			int ternary_77506 = t91 == G->world.ofs () ? qstr::nothing.id ()
			                                           : E (qc::VR_Carry_Held (G->self, h))->classname.id ();
			bi::dprint (bi::sprintf (qstr::flat_grenade_done_the_s_hand,
			                         t4,
			                         ternary_77506,
			                         h == qk::cVR_OffHand ? self->vr_hold_kind_off : self->vr_hold_kind_main));
			qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_NONE);
		}
		return;
	}
	int g_ = self->vr_flatgren_ent.ofs ();
	if (g_ == G->world.ofs () || qc::VR_Carry_Held (G->self, h).ofs () != g_)
	{
		qc::VR_FlatGrenade_Cancel (self, qstr::the_grenade_left_the_hand);
		return;
	}
	float btn = (self->button0 * (h != qk::cVR_OffHand)) + (self->button3 * (h == qk::cVR_OffHand));
	float pressed = btn && !self->vr_flatgren_btn;
	self.set (&qfields::vr_flatgren_btn, btn);
	if (ph == qk::VR_FLATGREN_HELD)
	{
		if (qc::VR_HandGrenade_Armed (Ent (g_)) != 0.0f)
		{
			// (armed some other way)
			qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_ARMED);
			return;
		}
		if (pressed != 0.0f)
		{
			qc::VR_HandGrenade_Arm (self, Ent (g_), h, qstr::flat_the_fire_button);
			qc::VR_FlatGrenade_Set (self,
			                        bi::clientpref (self, G->cvarh_vr_flat_grenade_arm_mode) == 0.0f
			                            ? qk::VR_FLATGREN_WIND
			                            : qk::VR_FLATGREN_ARMED);
		}
		return;
	}
	if (ph == qk::VR_FLATGREN_ARMED)
	{
		if (pressed != 0.0f)
		{
			qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_WIND);
			bi::dprint (bi::sprintf (qstr::flat_grenade_winding_up_2f_s, E (g_)->vr_gren_fuse - G->time));
		}
		return;
	}
	// (the throw key's wind-up: its release throws)
	if (((ph == qk::VR_FLATGREN_WIND) && !btn) && !self->vr_flatgren_bykey)
	{
		qc::VR_FlatGrenade_LetGo (h, Ent (g_), since);
	}
}

// vr_flatgrenade.qc:849
float VR_FlatThrow_Rounds (Ent self, float xHand)
{
	const FnFrame frame (fnum::VR_FlatThrow_Rounds);
	float t0 = self->ammo_shells + self->ammo_nails;
	t0 = t0 + self->ammo_rockets;
	t0 = t0 + self->ammo_cells;
	return t0 + qc::VR_FlatReload_Unloadable (self, xHand);
}

// vr_flatgrenade.qc:858
void VR_FlatThrow_Set (Ent self, float xPhase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Set);
	self.set (&qfields::vr_flatthrow_phase, xPhase);
	self.set (&qfields::vr_flatthrow_at, G->time);
	if (xPhase != qk::VR_FLATTHROW_THROWN)
	{
		self.set (&qfields::vr_flatthrow_launch, 0.0f);
	}
	int t0 = QI (qc::VR_FlatGrenade_SlotBits (self));
	t0 = QI (QF (t0) + qc::VR_FlatThrow_Bits (self));
	t0 = QI (QF (t0) + qc::VR_FlatGrab_Bits (self));
	self.set (&qfields::vr_flatgren, QF (t0));
}

// vr_flatgrenade.qc:870
float VR_FlatThrow_WindsUp (Ent self, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_WindsUp);
	return (self->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND) && (self->vr_flatthrow_ent == xBox);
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
	return ((E (p)->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND) || E (p)->vr_flatthrow_launch) &&
	       (E (p)->vr_flatthrow_hand == xHand) && (E (p)->vr_flatthrow_kind == 1.0f);
}

// vr_flatgrenade.qc:885
float VR_FlatThrow_What (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_What);
	if (qc::VR_FlatReload_Busy (self, xHand) != 0.0f)
	{
		return 0.0f;
	}
	if (!(((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
	{
		return 1.0f;
	}
	if ((xHand == qk::cVR_OffHand ? self->vr_hold_kind_off : self->vr_hold_kind_main) == qk::VR_HOLD_EMBED)
	{
		return 4.0f;
	}
	if ((xHand == qk::cVR_OffHand ? self->vr_hold_kind_off : self->vr_hold_kind_main) == qk::VR_HOLD_DRAG)
	{
		// (a big prop dragged by its surface: dropped and thrown as a ragdoll held, vr_flatgrab.qc)
		return 3.0f;
	}
	int e = qc::VR_Carry_Held (self, xHand).ofs ();
	if ((e != G->world.ofs ()) && !E (e)->vr_grenade)
	{
		if (bi::isragdoll (Ent (e)) != 0.0f)
		{
			return 3.0f;
		}
		return 2.0f;
	}
	return 0.0f;
}

// vr_flatgrenade.qc:913
float VR_FlatThrow_Choose (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Choose);
	float wOff = qc::VR_FlatThrow_What (self, qk::cVR_OffHand);
	float wMain = qc::VR_FlatThrow_What (self, qk::cVR_MainHand);
	if ((wOff == 2.0f) || (wOff == 3.0f))
	{
		return qk::cVR_OffHand;
	}
	if ((wMain == 2.0f) || (wMain == 3.0f))
	{
		return qk::cVR_MainHand;
	}
	if (wOff == 4.0f)
	{
		return qk::cVR_OffHand;
	}
	if (wMain == 4.0f)
	{
		return qk::cVR_MainHand;
	}
	if (wOff == 1.0f)
	{
		return qk::cVR_OffHand;
	}
	if (wMain == 1.0f)
	{
		return qk::cVR_MainHand;
	}
	return -1.0f;
}

// vr_flatgrenade.qc:927
void VR_FlatThrow_BeginWind (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_BeginWind);
	float t3;
	int ternary_77506;
	float kind = self->vr_flatthrow_kind;
	if (kind == 5.0f)
	{
		float gph = self->vr_flatgren_phase;
		if ((gph != qk::VR_FLATGREN_HELD) && (gph != qk::VR_FLATGREN_ARMED))
		{
			qc::VR_FlatThrow_Set (self, 0.0f);
			return;
		}
		self.set (&qfields::vr_flatthrow_phase, 0.0f);
		qc::VR_FlatGrenade_Set (self, qk::VR_FLATGREN_WIND);
		self.set (&qfields::vr_flatgren_bykey, 1.0f);
		float t1 = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).bits ();
		bi::dprint (bi::sprintf (qstr::flat_throw_b_the_s_hand,
		                         t1,
		                         gph == qk::VR_FLATGREN_ARMED ? qstr::armed.id () : qstr::unarmed_a_dud.id ()));
		return;
	}
	float h = self->vr_flatthrow_hand;
	float other = (0.0f * (h != qk::cVR_OffHand)) + (h == qk::cVR_OffHand);
	int e = self->vr_flatthrow_ent.ofs ();
	float both = 0.0f;
	switch (qcpp_case (kind))
	{
		case 2:
			t3 = E (e)->carry_2h;
			if ((e != G->world.ofs ()) && t3 && (qc::VR_Carry_Held (self, other).ofs () == e))
			{
				both = 1.0f;
				h = qk::cVR_MainHand;
				// (the off hand lets go now, the main hand winds up and throws it alone)
				qc::VR_Carry_EndTwoHands (self, Ent (e));
			}
			break;
		case 3:
			both = (e != G->world.ofs ()) && (qc::VR_FlatGrab_Held (self, other).ofs () == e);
			if (both != 0.0f)
			{
				h = qk::cVR_MainHand;
			}
			break;
		case 1:
			// (the other hand on this weapon's grip)
			both = qc::VR_FlatGrenade_OnGrip (self, other);
			break;
	}
	self.set (&qfields::vr_flatthrow_hand, h);
	self.set (&qfields::vr_flatthrow_both, both);
	qc::VR_FlatThrow_Set (self, qk::VR_FLATTHROW_WIND);
	G->vr_flatthrow_refused = 0.0f;
	G->vr_flatthrow_ammo0 = qc::VR_FlatThrow_Rounds (self, h);
	t3 = qc::VR_FlatGrenade_HandName (h).bits ();
	if (kind == 1.0f)
	{
		float t2 = bi::sprintf (qstr::weapon_g, self->vr_flatthrow_wid).bits ();
		ternary_77506 = QI (t2);
	}
	else
	{
		ternary_77506 = E (e)->classname.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::flat_throw_b_the_s_hand_2,
	                 t3,
	                 ternary_77506,
	                 both != 0.0f
	                     ? (kind == 3.0f ? qstr::held_in_both_hands.id () : qstr::held_in_both_hands_the_other.id ())
	                     : qstr::empty.id (),
	                 G->vr_flatthrow_ammo0));
}

// vr_flatgrenade.qc:981
void VR_FlatThrow_Press (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Press);
	int ternary;
	// (the release: still in the hand, about to leave it)
	if ((!qc::VR_FlatPlay (self) || (self->health <= 0.0f) || !self->ishuman ||
	     (self->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND)) ||
	    self->vr_flatthrow_phase == qk::VR_FLATTHROW_PENDING || self->vr_flatthrow_launch || self->vr_flatgren_launch)
	{
		return;
	}
	float gph = self->vr_flatgren_phase;
	if ((gph == qk::VR_FLATGREN_HELD) || (gph == qk::VR_FLATGREN_ARMED))
	{
		self.set (&qfields::vr_flatthrow_hand, self->vr_flatgren_hand);
		self.set (&qfields::vr_flatthrow_ent, self->vr_flatgren_ent);
		self.set (&qfields::vr_flatthrow_wid, 0.0f);
		self.set (&qfields::vr_flatthrow_kind, 5.0f);
		self.set (&qfields::vr_flatthrow_both, 0.0f);
		self.set (&qfields::vr_flatthrow_press_at, G->time);
		qc::VR_FlatThrow_Set (self, qk::VR_FLATTHROW_PENDING);
		if (qbi::cvar_hget (G->cvarh_vr_flat_throw_tap_time) <= 0.0f)
		{
			qc::VR_FlatThrow_BeginWind (self);
		}
		return;
	}
	if (gph != 0.0f)
	{
		int t90 = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).id ();
		bi::dprint (bi::sprintf (qstr::flat_throw_b_the_s_hand_3, QF (t90), gph));
		return;
	}
	// A lit prop's attack button uses the same wind-up, release, aim
	// preview and follow-through as B, without B's tap-to-drop delay.
	bool byAttack = false;
	float h = qc::VR_FlatThrow_Choose (self);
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
	if (h < 0.0f)
	{
		bi::dprint (qstr::flat_throw_b_nothing_in_either);
		return;
	}
	float kind = qc::VR_FlatThrow_What (self, h);
	if ((kind == 2.0f) || (kind == 3.0f))
	{
		float t0 = qc::VR_FlatGrab_Held (self, h).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = G->world.ofs ();
	}
	int e = ternary;
	self.set (&qfields::vr_flatthrow_hand, h);
	self.set (&qfields::vr_flatthrow_ent, Ent (e));
	self.set (&qfields::vr_flatthrow_wid,
	          kind == 1.0f ? (self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand)) : 0.0f);
	self.set (&qfields::vr_flatthrow_kind, kind);
	self.set (&qfields::vr_flatthrow_both, 0.0f);
	self.set (&qfields::vr_flatthrow_press_at, G->time);
	qc::VR_FlatThrow_Set (self, qk::VR_FLATTHROW_PENDING);
	if (byAttack || (kind != 4.0f && qbi::cvar_hget (G->cvarh_vr_flat_throw_tap_time) <= 0.0f))
	{
		qc::VR_FlatThrow_BeginWind (self);
	}
}

// vr_flatgrenade.qc:1033
void VR_FlatThrow_SetHand (Ent self, float xHand, glm::vec3 xVel, glm::vec3 xAVel, glm::vec3 xFrom, glm::vec3 xRot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_SetHand);
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::offhandthrowvel, xVel);
		self.set (&qfields::offhandthrowflick, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::offhandavel, xAVel);
		self.set (&qfields::offhandthrowpos, xFrom);
		self.set (&qfields::offhandthrowage, 0.0f);
		self.set (&qfields::offhandrot, xRot);
		return;
	}
	self.set (&qfields::handthrowvel, xVel);
	self.set (&qfields::handthrowflick, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::handavel, xAVel);
	self.set (&qfields::handthrowpos, xFrom);
	self.set (&qfields::handthrowage, 0.0f);
	self.set (&qfields::handrot, xRot);
}

// vr_flatgrenade.qc:1050
void VR_FlatThrow_Drop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Drop);
	const Ent self = game::self ();
	float t29;
	float h = self->vr_flatthrow_hand;
	float kind = self->vr_flatthrow_kind;
	float held = G->time - self->vr_flatthrow_press_at;
	float dropSpeed = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_drop_speed));
	if (kind == 4.0f)
	{
		qc::VR_Forcegrab_FlatDropHand (h);
		qc::VR_FlatThrow_Set (self, 0.0f);
		return;
	}
	if (kind == 3.0f)
	{
		int rag = self->vr_flatthrow_ent.ofs ();
		if ((rag != G->world.ofs ()) && (qc::VR_FlatGrab_Held (G->self, qk::cVR_OffHand).ofs () == rag ||
		                                 qc::VR_FlatGrab_Held (G->self, qk::cVR_MainHand).ofs () == rag))
		{
			bi::makevectors (self->v_angle);
			float t0 = dropSpeed * 0.5f;
			t0 = t0 * qc::VRMetersToUnits ();
			glm::vec3 dvel = G->v_forward * t0;
			qc::VR_FlatGrab_ReleaseHeld (self, Ent (rag), dvel);
			qc::VR_FlatGrab_NoteThrown (self, Ent (rag));
			int t90 = qc::VR_FlatGrenade_HandName (h).id ();
			bi::dprint (bi::sprintf (qstr::flat_drop_ragdoll_s_dropped_by, E (rag)->classname.bits (), QF (t90), held));
		}
		qc::VR_FlatThrow_Set (self, 0.0f);
		return;
	}
	glm::vec3 from = qc::VR_FlatThrow_From (self, h, 0.0f);
	glm::vec3 dir = G->vr_flatthrow_dir;
	glm::vec3 rot = (self->handrot * float (h != qk::cVR_OffHand)) + (self->offhandrot * float (h == qk::cVR_OffHand));
	glm::vec3 mV = self->handthrowvel;
	glm::vec3 mF = self->handthrowflick;
	glm::vec3 mA = self->handavel;
	glm::vec3 mP = self->handthrowpos;
	glm::vec3 mR = self->handrot;
	float mG = self->handthrowage;
	glm::vec3 oV = self->offhandthrowvel;
	glm::vec3 oF = self->offhandthrowflick;
	glm::vec3 oA = self->offhandavel;
	glm::vec3 oP = self->offhandthrowpos;
	glm::vec3 oR = self->offhandrot;
	float oG = self->offhandthrowage;
	float revHeld = kind == 1.0f &&
	                !(((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) &&
	                (((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) ==
	                 self->vr_flatthrow_wid) &&
	                ((float)((int)((self->weaponflags * (h != qk::cVR_OffHand)) +
	                               (self->weaponflags2 * (h == qk::cVR_OffHand))) &
	                         (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f);
	qc::VR_FlatThrow_SetHand (self,
	                          h,
	                          dir * dropSpeed,
	                          glm::vec3 (0.0f, 0.0f, 0.0f),
	                          from,
	                          revHeld != 0.0f ? (h == qk::cVR_MainHand ? mR : oR) : rot);
	int dropped = G->world.ofs ();
	if (kind == 5.0f)
	{
		int g_ = self->vr_flatgren_ent.ofs ();
		if ((g_ != G->world.ofs ()) && (qc::VR_Carry_Held (G->self, h).ofs () == g_))
		{
			qc::VR_Carry_Release (h, Ent (g_));
			dropped = g_;
		}
		qc::VR_FlatGrenade_Cancel (self, qstr::dropped);
	}
	else if (kind == 2.0f)
	{
		int e = self->vr_flatthrow_ent.ofs ();
		if ((e != G->world.ofs ()) && (qc::VR_Carry_Held (G->self, h).ofs () == e))
		{
			if (E (e)->carry_2h != 0.0f)
			{
				qc::VR_Carry_EndTwoHands (self, Ent (e));
			}
			float was2h = E (e)->carry_2h_end;
			Ent (e).set (&qfields::carry_2h_end, 0.0f);
			qc::VR_Carry_Release (h, Ent (e));
			Ent (e).set (&qfields::carry_2h_end, was2h);
			dropped = e;
		}
	}
	else
	{
		if (kind == 1.0f &&
		    !(((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) &&
		    (((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == self->vr_flatthrow_wid))
		{
			float last2h = self->last_2h_time;
			self.set (&qfields::last_2h_time, 0.0f);
			G->vr_wpn_dropped = G->world;
			t29 = (self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand));
			qc::DropWeaponInHand (self,
			                      G->self,
			                      h,
			                      t29,
			                      (self->weaponflags * (h != qk::cVR_OffHand)) +
			                          (self->weaponflags2 * (h == qk::cVR_OffHand)));
			qc::VRHandStopFiring (G->self, h);
			dropped = G->vr_wpn_dropped.ofs ();
			self.set (&qfields::last_2h_time, last2h);
		}
	}
	self.set (&qfields::handthrowvel, mV);
	self.set (&qfields::handthrowflick, mF);
	self.set (&qfields::handavel, mA);
	self.set (&qfields::handthrowpos, mP);
	self.set (&qfields::handrot, mR);
	self.set (&qfields::handthrowage, mG);
	self.set (&qfields::offhandthrowvel, oV);
	self.set (&qfields::offhandthrowflick, oF);
	self.set (&qfields::offhandavel, oA);
	self.set (&qfields::offhandthrowpos, oP);
	self.set (&qfields::offhandrot, oR);
	self.set (&qfields::offhandthrowage, oG);
	qc::VR_FlatThrow_Set (self, 0.0f);
	if (dropped != G->world.ofs ())
	{
		qc::VR_FlatGrab_NoteThrown (self, Ent (dropped));
		G->vr_flatthrow_last = Ent (dropped);
		G->vr_flatthrow_from = E (dropped)->origin;
		G->vr_flatthrow_watch = G->time + 4.0f;
		G->vr_flatthrow_hitwho = G->world;
		t29 = qc::VR_FlatGrenade_HandName (h).bits ();
		bi::dprint (bi::sprintf (qstr::flat_drop_s_dropped_by_the,
		                         E (dropped)->classname.bits (),
		                         t29,
		                         held,
		                         dropSpeed,
		                         qbi::vlen (E (dropped)->velocity)));
	}
}

// vr_flatgrenade.qc:1151
float VR_FlatThrow_Speed (float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Speed);
	float full = qbi::min_ (5.0f, qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_flat_throw_charge_time)));
	float k = qbi::min_ (1.0f, qbi::max_ (0.0f, xHeld / full));
	float lo = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_speed_min));
	float hi = qbi::max_ (lo, qbi::cvar_hget (G->cvarh_vr_flat_throw_speed_max));
	return lo + ((hi - lo) * k);
}

// vr_flatgrenade.qc:1160
float VR_FlatThrow_Up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Up);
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
	float bothRag = qc::VR_FlatGrab_Held (self, qk::cVR_OffHand) == e && qc::VR_FlatGrab_Held (self, qk::cVR_MainHand) == e;
	float ragScale = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_grab_ragdoll_throw));
	float handMult = bothRag != 0.0f ? 1.0f : 0.649999976f;
	glm::vec3 v0 = xDir * (((xSpeed * qc::VRMetersToUnits ()) * ragScale) * handMult);
	glm::vec3 v1 = self->velocity;
	return v0 + (v1 * qc::VR_Throw_Inherit (self));
}

// vr_flatgrenade.qc:1176
void VR_FlatThrow_Throw (float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Throw);
	const Ent self = game::self ();
	float h = self->vr_flatthrow_hand;
	float kind = self->vr_flatthrow_kind;
	// (the release's delay)
	float afterKey = self->vr_flatthrow_phase == qk::VR_FLATTHROW_THROWN ? G->time - self->vr_flatthrow_at : 0.0f;
	float full = qbi::min_ (5.0f, qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_flat_throw_charge_time)));
	float k = qbi::min_ (1.0f, qbi::max_ (0.0f, xHeld / full));
	glm::vec3 from = qc::VR_FlatThrow_From (self, h, qc::VR_FlatThrow_Up ());
	glm::vec3 ang = G->vr_flatthrow_ang;
	glm::vec3 dir = G->vr_flatthrow_dir;
	float speed = flatThrowSpeed (self, kind == 2.0f ? Ent (self->vr_flatthrow_ent) : Ent (G->world), xHeld, from, dir);
	// end over end, the top going forward and down
	glm::vec3 spin = (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right) *
	                 qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_spin));
	glm::vec3 rot = ang;
	rot.x = rot.x + qbi::min_ (90.0f, qbi::max_ (-90.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_release_pitch)));
	glm::vec3 head = qc::VRGetHeadPos (G->self);
	glm::vec3 mV = self->handthrowvel;
	glm::vec3 mF = self->handthrowflick;
	glm::vec3 mA = self->handavel;
	glm::vec3 mP = self->handthrowpos;
	glm::vec3 mR = self->handrot;
	float mG = self->handthrowage;
	glm::vec3 oV = self->offhandthrowvel;
	glm::vec3 oF = self->offhandthrowflick;
	glm::vec3 oA = self->offhandavel;
	glm::vec3 oP = self->offhandthrowpos;
	glm::vec3 oR = self->offhandrot;
	float oG = self->offhandthrowage;
	float revHeld = kind == 1.0f &&
	                !(((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) &&
	                (((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) ==
	                 self->vr_flatthrow_wid) &&
	                ((float)((int)((self->weaponflags * (h != qk::cVR_OffHand)) +
	                               (self->weaponflags2 * (h == qk::cVR_OffHand))) &
	                         (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f);
	qc::VR_FlatThrow_SetHand (self, h, dir * speed, spin, from, revHeld != 0.0f ? (h == qk::cVR_MainHand ? mR : oR) : rot);
	G->vr_flatthrow_ammo1 = qc::VR_FlatThrow_Rounds (self, h);
	int e = self->vr_flatthrow_ent.ofs ();
	int thrown = G->world.ofs ();
	glm::vec3 ragLaunchVel = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((kind == 3.0f) && (e != G->world.ofs ()))
	{
		float hasOff = qc::VR_FlatGrab_Held (G->self, qk::cVR_OffHand).ofs () == e;
		float hasMain = qc::VR_FlatGrab_Held (G->self, qk::cVR_MainHand).ofs () == e;
		if (hasOff || hasMain)
		{
			ragLaunchVel = qc::VR_FlatThrow_RagVel (self, Ent (e), dir, speed);
			qc::VR_FlatGrab_ReleaseHeld (self, Ent (e), ragLaunchVel);
			thrown = e;
		}
	}
	else if ((kind == 2.0f) && (e != G->world.ofs ()))
	{
		if (qc::VR_Carry_Held (G->self, h).ofs () == e)
		{
			if (E (e)->carry_2h != 0.0f)
			{
				// (taken in both again since the wind-up began: let go of now)
				qc::VR_Carry_EndTwoHands (self, Ent (e));
			}
			float was2h = E (e)->carry_2h_end;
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
			qc::VR_Carry_Release (h, Ent (e));
			Ent (e).set (&qfields::carry_2h_end, was2h);
			thrown = e;
		}
	}
	else
	{
		if (kind == 1.0f &&
		    !(((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) &&
		    (((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == self->vr_flatthrow_wid))
		{
			float last2h = self->last_2h_time;
			self.set (&qfields::last_2h_time, 0.0f);
			G->vr_wpn_dropped = G->world;
			float t28 = (self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand));
			qc::DropWeaponInHand (self,
			                      G->self,
			                      h,
			                      t28,
			                      (self->weaponflags * (h != qk::cVR_OffHand)) +
			                          (self->weaponflags2 * (h == qk::cVR_OffHand)));
			qc::VRHandStopFiring (G->self, h);
			thrown = G->vr_wpn_dropped.ofs ();
			self.set (&qfields::last_2h_time, last2h);
		}
	}
	self.set (&qfields::handthrowvel, mV);
	self.set (&qfields::handthrowflick, mF);
	self.set (&qfields::handavel, mA);
	self.set (&qfields::handthrowpos, mP);
	self.set (&qfields::handrot, mR);
	self.set (&qfields::handthrowage, mG);
	self.set (&qfields::offhandthrowvel, oV);
	self.set (&qfields::offhandthrowflick, oF);
	self.set (&qfields::offhandavel, oA);
	self.set (&qfields::offhandthrowpos, oP);
	self.set (&qfields::offhandrot, oR);
	self.set (&qfields::offhandthrowage, oG);
	qc::VR_FlatThrow_Set (self, qk::VR_FLATTHROW_THROWN);
	if (thrown == G->world.ofs ())
	{
		int t91 = qc::VR_FlatGrenade_HandName (h).id ();
		bi::dprint (bi::sprintf (qstr::flat_throw_the_s_hand_no, QF (t91)));
		return;
	}
	qc::VR_FlatGrab_NoteThrown (self, Ent (thrown));
	float spun = qbi::vlen (E (thrown)->vr_spin);
	if ((QCPP_SEQ (E (thrown)->classname, qstr::thrown_weapon) && qbi::cvar_hget (G->cvarh_vr_flat_throw_spin_time)) &&
	    (spun > 0.100000001f))
	{
		float most = qbi::min_ (qk::VR_FLATTHROW_SPIN_MOST,
		                        qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_throw_spin_max) / spun));
		Ent (thrown).set (&qfields::vr_spin,
		                  bi::bladespinto (Ent (thrown), E (thrown)->vr_spin, qk::VR_FLATTHROW_SPIN_LEAST, most));
	}
	G->vr_flatthrow_count = G->vr_flatthrow_count + 1.0f;
	G->vr_flatthrow_lastspeed = speed;
	G->vr_flatthrow_lastheld = xHeld;
	G->vr_flatthrow_last = Ent (thrown);
	G->vr_flatthrow_from = E (thrown)->origin;
	G->vr_flatthrow_watch = G->time + 4.0f;
	G->vr_flatthrow_hitwho = G->world;
	float outSpeed = kind == 3.0f ? qbi::vlen (ragLaunchVel) : qbi::vlen (E (thrown)->velocity);
	// thrown.classname, VR_FlatGrenade_HandName(h), self.vr_flatthrow_both ? (kind == 3 ? " (two-handed)" : " (one-handed: the other hand let go)") : "", xHeld, speed
	float t32 = qc::VR_FlatGrenade_HandName (h).bits ();
	int ternary_77578 = self->vr_flatthrow_both != 0.0f
	                        ? (kind == 3.0f ? qstr::two_handed.id () : qstr::one_handed_the_other_hand_let.id ())
	                        : qstr::empty.id ();
	bi::dprint (
	    bi::sprintf (qstr::flat_throw_s_thrown_by_the, E (thrown)->classname.bits (), t32, ternary_77578, xHeld, speed, k * 100.0f));
	bi::dprint (bi::sprintf (qstr::it_leaves_at_0f_u_s, outSpeed, qbi::vlen (E (thrown)->vr_spin)));
	bi::dprint (bi::sprintf (qstr::flat_throw_from_v_at_v,
	                         E (thrown)->origin,
	                         kind == 3.0f ? ragLaunchVel : E (thrown)->velocity,
	                         self->v_angle,
	                         head));
	bi::makevectors (self->v_angle);
	glm::vec3 off = E (thrown)->origin - head;
	bi::dprint (bi::sprintf (qstr::flat_throw_left_1f_forward_1f,
	                         qdot (off, G->v_forward),
	                         qdot (off, G->v_right),
	                         qdot (off, G->v_up)));
	glm::vec3 handOff = E (thrown)->origin - ((self->handpos * float (h != qk::cVR_OffHand)) +
	                                          (self->offhandpos * float (h == qk::cVR_OffHand)));
	bi::dprint (bi::sprintf (qstr::flat_throw_left_the_hand_3f, afterKey, qbi::vlen (handOff)));
	bi::dprint (
	    bi::sprintf (qstr::flat_throw_ammo_g_at_the, G->vr_flatthrow_ammo0, G->vr_flatthrow_ammo1, G->vr_flatthrow_refused));
}

// vr_flatgrenade.qc:1287
void VR_FlatThrow_Release ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Release);
	const Ent self = game::self ();
	if (self->vr_flatgren_bykey && (self->vr_flatgren_phase == qk::VR_FLATGREN_WIND))
	{
		int g_ = self->vr_flatgren_ent.ofs ();
		if (g_ != G->world.ofs () && qc::VR_Carry_Held (G->self, self->vr_flatgren_hand).ofs () == g_)
		{
			qc::VR_FlatGrenade_LetGo (self->vr_flatgren_hand, Ent (g_), G->time - self->vr_flatgren_at);
		}
		return;
	}
	if (self->vr_flatthrow_phase == qk::VR_FLATTHROW_PENDING)
	{
		qc::VR_FlatThrow_Drop ();
		return;
	}
	if (self->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND)
	{
		float held = G->time - self->vr_flatthrow_at;
		float rt = qc::VR_FlatThrow_ReleaseTime ();
		if (rt <= 0.0f)
		{
			qc::VR_FlatThrow_Throw (held);
			return;
		}
		qc::VR_FlatThrow_Set (self, qk::VR_FLATTHROW_THROWN);
		self.set (&qfields::vr_flatthrow_launch, G->time + rt);
		self.set (&qfields::vr_flatthrow_held, held);
		bi::dprint (bi::sprintf (qstr::flat_throw_the_s_hand_let,
		                         qc::VR_FlatGrenade_HandName (self->vr_flatthrow_hand).bits (),
		                         held,
		                         rt));
	}
}

// vr_flatgrenade.qc:1326
void VR_FlatThrow_Cancel (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Cancel);
	float t1;
	int ternary_77506;
	if (self->vr_flatgren_bykey && (self->vr_flatgren_phase == qk::VR_FLATGREN_WIND))
	{
		int g_ = self->vr_flatgren_ent.ofs ();
		float armed = (g_ != G->world.ofs ()) && qc::VR_HandGrenade_Armed (Ent (g_));
		qc::VR_FlatGrenade_Set (self, armed != 0.0f ? qk::VR_FLATGREN_ARMED : qk::VR_FLATGREN_HELD);
		// (the button that cancelled is no fresh press: it neither arms nor winds up)
		self.set (&qfields::vr_flatgren_btn, 1.0f);
		G->vr_flatthrow_cancels = G->vr_flatthrow_cancels + 1.0f;
		t1 = qc::VR_FlatGrenade_HandName (self->vr_flatgren_hand).bits ();
		bi::dprint (
		    bi::sprintf (qstr::flat_throw_cancelled_the_s_hand, t1, armed != 0.0f ? qstr::armed.id () : qstr::unarmed.id ()));
		return;
	}
	float ph = self->vr_flatthrow_phase;
	if ((ph != qk::VR_FLATTHROW_WIND) && (ph != qk::VR_FLATTHROW_PENDING))
	{
		return;
	}
	float h = self->vr_flatthrow_hand;
	float kind = self->vr_flatthrow_kind;
	G->vr_flatthrow_cancels = G->vr_flatthrow_cancels + 1.0f;
	t1 = qc::VR_FlatGrenade_HandName (h).bits ();
	if (kind == 1.0f)
	{
		float t0 = bi::sprintf (qstr::weapon_g, self->vr_flatthrow_wid).bits ();
		ternary_77506 = QI (t0);
	}
	else
	{
		ternary_77506 = kind == 5.0f ? qstr::its_grenade.id ()
		                             : (self->vr_flatthrow_ent != G->world ? E (self->vr_flatthrow_ent)->classname.id ()
		                                                                   : qstr::what_it_holds.id ());
	}
	bi::dprint (bi::sprintf (qstr::flat_throw_cancelled_the_s_hand_2, t1, ternary_77506, qc::VR_FlatThrow_Rounds (self, h)));
	qc::VR_FlatThrow_Set (self, 0.0f);
}

// vr_flatgrenade.qc:1356
float VR_FlatThrow_Guides (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Guides);
	if (!QI (qc::VR_FlatPlay (p)))
	{
		return 0.0f;
	}
	if (E (p)->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND)
	{
		return xHand != E (p)->vr_flatthrow_hand;
	}
	return (E (p)->vr_flatgren_phase == qk::VR_FLATGREN_WIND) && (xHand != E (p)->vr_flatgren_hand);
}

// vr_flatgrenade.qc:1370
float VR_FlatThrow_StillHeld (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_StillHeld);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float t0;
	int t2 = I (82442); // (read before written on a path: the VM's slot)
	float h = self->vr_flatthrow_hand;
	float kind = self->vr_flatthrow_kind;
	if (kind == 5.0f)
	{
		t0 = self->vr_flatgren_phase == qk::VR_FLATGREN_HELD;
		if (!QI (t0))
		{
			t1 = self->vr_flatgren_phase == qk::VR_FLATGREN_ARMED;
		}
		t0 = t0 || t1;
		if (QI (t0))
		{
			t1 = self->vr_flatgren_ent != G->world;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			int t90 = qc::VR_Carry_Held (self, self->vr_flatgren_hand).ofs ();
			t1 = t90 == self->vr_flatgren_ent.ofs ();
		}
		return t0 && t1;
	}
	if (kind == 4.0f)
	{
		return (h == qk::cVR_OffHand ? self->vr_hold_kind_off : self->vr_hold_kind_main) == qk::VR_HOLD_EMBED;
	}
	if (kind == 3.0f)
	{
		t0 = self->vr_flatthrow_ent != G->world;
		if (QI (t0))
		{
			int t91 = qc::VR_FlatGrab_Held (self, qk::cVR_OffHand).ofs ();
			t1 = t91 == self->vr_flatthrow_ent.ofs ();
			if (!QI (t1))
			{
				int t92 = qc::VR_FlatGrab_Held (self, qk::cVR_MainHand).ofs ();
				t2 = QI (t92 == self->vr_flatthrow_ent.ofs ());
			}
			t1 = t1 || QF (t2);
		}
		return t0 && t1;
	}
	if (kind == 2.0f)
	{
		t0 = self->vr_flatthrow_ent != G->world;
		if (QI (t0))
		{
			int t93 = qc::VR_Carry_Held (self, h).ofs ();
			t1 = t93 == self->vr_flatthrow_ent.ofs ();
		}
		return t0 && t1;
	}
	return !(((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) &&
	       (((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) == self->vr_flatthrow_wid);
}

// vr_flatgrenade.qc:1400
glm::vec3 VR_Throw_ArcEnd (glm::vec3 xFrom, glm::vec3 xVel, float xGravity, Ent xSelf, Ent xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_ArcEnd);
	glm::vec3 p = xFrom;
	glm::vec3 v = xVel;
	float t = 0.0f;
	float dt = qk::VR_THROWARC_STEP;
	while (frame.turn () && (t < qk::VR_THROWARC_MOST))
	{
		glm::vec3 q = (p + (v * dt)) - (glm::vec3 (0.0f, 0.0f, 1.0f) * (((0.5f * xGravity) * dt) * dt));
		bi::traceline (p, q, 0.0f, xSelf);
		if ((G->trace_ent != G->world) && (G->trace_ent == xHeld))
		{
			// (the thing in the hand itself: on past it)
			bi::traceline (G->trace_endpos, q, 0.0f, xHeld);
		}
		if (G->trace_fraction < 1.0f)
		{
			return G->trace_endpos;
		}
		p = q;
		v.z = v.z - (xGravity * dt);
		t = t + dt;
	}
	return p;
}

// vr_flatgrenade.qc:1432
void VR_FlatThrow_Aim (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Aim);
	float t0;
	glm::vec3 dir;
	float h = -1.0f;
	glm::vec3 from = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 vel = glm::vec3 (0.0f, 0.0f, 0.0f);
	float g_ = qc::VR_Throw_Gravity ();
	int e = G->world.ofs ();
	glm::vec3 v0 = self->velocity;
	glm::vec3 inherit = v0 * qc::VR_Throw_Inherit (self);
	if (qc::VR_FlatPlay (self) && (self->health > 0.0f) && self->ishuman)
	{
		if ((self->vr_flatgren_phase == qk::VR_FLATGREN_WIND) && (self->vr_flatgren_ent != G->world))
		{
			h = self->vr_flatgren_hand;
			e = self->vr_flatgren_ent.ofs ();
			t0 = qc::VR_FlatGrenade_Up ();
			from = qc::VR_FlatThrow_FromShifted (self, h, t0, bi::flatthrowfrom (self, h));
			dir = G->vr_flatthrow_dir;
			vel = (dir * grenadeSpeed (self, G->time - self->vr_flatgren_at, from, dir)) + inherit;
		}
		else
		{
			if ((self->vr_flatthrow_phase == qk::VR_FLATTHROW_WIND) && qc::VR_FlatThrow_StillHeld (self))
			{
				h = self->vr_flatthrow_hand;
				float kind = self->vr_flatthrow_kind;
				t0 = qc::VR_FlatThrow_Up ();
				from = qc::VR_FlatThrow_FromShifted (self, h, t0, bi::flatthrowfrom (self, h));
				dir = G->vr_flatthrow_dir;
				e = self->vr_flatthrow_ent.ofs ();
				float speed = flatThrowSpeed (self,
				                              kind == 2.0f ? Ent (e) : Ent (G->world),
				                              G->time - self->vr_flatthrow_at,
				                              from,
				                              dir);
				if (kind == 1.0f)
				{
					float wflags = (self->weaponflags * (h != qk::cVR_OffHand)) +
					               (self->weaponflags2 * (h == qk::cVR_OffHand));
					vel = qc::VR_Throw_WeaponVel (self->vr_flatthrow_wid, wflags, dir * speed, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
					vel = qc::VRThrowAssist (self, from, vel, g_) + inherit;
					int t92 = qc::VRGetEntWeaponInst (self, h).ofs ();
					glm::vec3 c = bi::weaponmasscentre (
					    Str (QI (qc::AD_WeaponModel (self->vr_flatthrow_wid, wflags, Ent (t92)).bits ())));
					glm::vec3 rot = G->vr_flatthrow_ang;
					rot.x = rot.x +
					        qbi::min_ (90.0f, qbi::max_ (-90.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_release_pitch)));
					if ((float)((int)wflags & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f)
					{
						rot = h == qk::cVR_MainHand ? self->handrot : self->offhandrot;
					}
					bi::makevectors (rot);
					from = ((from + (G->v_forward * c.x)) - (G->v_right * c.y)) + (G->v_up * c.z);
				}
				else if ((kind == 2.0f) && (e != G->world.ofs ()))
				{
					QSETV (OFS_RETURN, qc::VR_Carry_ThrowVel (Ent (e), dir * speed, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f));
					vel = qc::VRThrowAssist (self, from, QV (OFS_RETURN), g_) + inherit;
				}
				else if ((kind == 3.0f) && (e != G->world.ofs ()))
				{
					vel = qc::VR_FlatThrow_RagVel (self, Ent (e), dir, speed);
					// (a body falls as the world's things do)
					g_ = qbi::cvar_hget (G->cvarh_sv_gravity);
				}
				else
				{
					h = -1.0f;
				}
			}
		}
	}
	if (h < 0.0f)
	{
		bi::flatthrowaim (self, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	glm::vec3 at = qc::VR_Throw_ArcEnd (from, vel, g_, self, Ent (e));
	bi::flatthrowaim (self, h, at);
	if (qbi::cvar_hget (G->cvarh_vr_flat_grenade_debug) >= 2.0f)
	{
		bi::dprint (bi::sprintf (qstr::flat_throw_aim_v_from_v, at, from, vel));
	}
}

// vr_flatgrenade.qc:1510
void VR_FlatThrow_WatchHit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_WatchHit);
	int t = G->vr_flatthrow_last.ofs ();
	bool t1 = t == G->world.ofs ();
	if (((!G->vr_flatthrow_watch) || t1) || !qbi::cvar_hget (G->cvarh_developer))
	{
		return;
	}
	if (t != G->vr_flatthrow_hitwho.ofs ())
	{
		G->vr_flatthrow_hitwho = Ent (t);
		G->vr_flatthrow_hitvel = E (t)->velocity;
		G->vr_flatthrow_hitorg = E (t)->origin;
		bi::dprint (
		    bi::sprintf (qstr::flat_throw_flying_from_v_at, E (t)->origin, E (t)->velocity, E (t)->classname.bits ()));
		return;
	}
	if (qveq (G->vr_flatthrow_hitvel, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// (printed)
		return;
	}
	float t90 = qc::VR_Throw_Gravity ();
	glm::vec3 fall = G->vr_flatthrow_hitvel - (glm::vec3 (0.0f, 0.0f, 1.0f) * (t90 * G->frametime));
	if ((qbi::vlen (E (t)->velocity - fall) > 100.0f) || qc::VR_AxeStick_IsStuck (Ent (t)))
	{
		bi::dprint (bi::sprintf (qstr::flat_throw_first_hit_at_v, E (t)->origin, E (t)->classname.bits ()));
		bi::dprint (bi::sprintf (qstr::flat_throw_hit_from_v_at, G->vr_flatthrow_hitorg, G->vr_flatthrow_hitvel));
		if (qc::VR_AxeStick_IsStuck (Ent (t)) != 0.0f)
		{
			// (its blade's edge or point in the wall)
			bi::dprint (bi::sprintf (qstr::flat_throw_stuck_at_v_nl, E (t)->vr_stick_at));
		}
		G->vr_flatthrow_hitvel = glm::vec3 (0.0f, 0.0f, 0.0f);
		return;
	}
	G->vr_flatthrow_hitvel = E (t)->velocity;
	G->vr_flatthrow_hitorg = E (t)->origin;
}

// vr_flatgrenade.qc:1547
void VR_FlatThrow_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatThrow_Frame);
	const Ent self = game::self ();
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float t0;
	qc::VR_FlatThrow_Aim (self);
	qc::VR_FlatThrow_WatchHit ();
	if (G->vr_flatthrow_watch && (G->vr_flatthrow_last != G->world) && qbi::cvar_hget (G->cvarh_developer))
	{
		int t = G->vr_flatthrow_last.ofs ();
		float stuck = qc::VR_AxeStick_IsStuck (Ent (t));
		// (its path, a line a frame: what it met on the way)
		if (qbi::cvar_hget (G->cvarh_vr_flat_grenade_debug) >= 2.0f)
		{
			bi::dprint (
			    bi::sprintf (qstr::flat_throw_path_v_at_v, E (t)->origin, E (t)->velocity, E (t)->mins, E (t)->maxs));
		}
		t0 = stuck || (G->time > G->vr_flatthrow_watch);
		if (!QI (t0))
		{
			t1 = qveq (E (t)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)) && G->time > (G->vr_flatthrow_watch - 3.79999995f);
		}
		if (t0 || t1)
		{
			glm::vec3 flew = E (t)->origin - G->vr_flatthrow_from;
			float down = 0.0f - flew.z;
			flew.z = 0.0f;
			t1 = qbi::vlen (flew);
			int ternary = stuck != 0.0f
			                  ? qstr::stuck.id ()
			                  : (qveq (E (t)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)) ? qstr::at_rest.id ()
			                                                                          : qstr::still_moving.id ());
			bi::dprint (
			    bi::sprintf (qstr::flat_throw_landed_s_0f_units, E (t)->classname.bits (), t1, down, ternary, E (t)->origin));
			G->vr_flatthrow_watch = 0.0f;
		}
	}
	float ph = self->vr_flatthrow_phase;
	if (!QI (ph))
	{
		return;
	}
	float h = self->vr_flatthrow_hand;
	t0 = !qc::VR_FlatPlay (G->self);
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	if (t0 || t1)
	{
		qc::VR_FlatThrow_Set (self, 0.0f);
		return;
	}
	if (ph == qk::VR_FLATTHROW_PENDING)
	{
		if (!QI (qc::VR_FlatThrow_StillHeld (self)))
		{
			qc::VR_FlatThrow_Set (self, 0.0f);
			return;
		}
		t0 = self->vr_flatthrow_kind != 4.0f;
		if (QI (t0))
		{
			t1 = G->time - self->vr_flatthrow_press_at;
			t1 = t1 >= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_throw_tap_time));
		}
		if (t0 && t1)
		{
			qc::VR_FlatThrow_BeginWind (self);
		}
		return;
	}
	if (ph == qk::VR_FLATTHROW_WIND)
	{
		if (!QI (qc::VR_FlatThrow_StillHeld (self)))
		{
			bi::dprint (bi::sprintf (qstr::flat_throw_the_s_hand_s, qc::VR_FlatGrenade_HandName (h).bits ()));
			qc::VR_FlatThrow_Set (self, 0.0f);
			return;
		}
		if ((self->vr_flatthrow_both == 1.0f && self->vr_flatthrow_kind == 1.0f) &&
		    !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING))))
		{
			// (printed once)
			self.set (&qfields::vr_flatthrow_both, 2.0f);
			bi::dprint (bi::sprintf (qstr::flat_throw_the_other_hand_let, G->time - self->vr_flatthrow_at));
		}
		return;
	}
	// (the release: carried on into the follow-through, it leaves the hand now)
	if (self->vr_flatthrow_launch != 0.0f)
	{
		if (G->time >= (self->vr_flatthrow_launch - 0.00100000005f))
		{
			self.set (&qfields::vr_flatthrow_launch, 0.0f);
			float began = self->vr_flatthrow_at;
			qc::VR_FlatThrow_Throw (self->vr_flatthrow_held);
			// (the follow-through goes on from the key's release)
			self.set (&qfields::vr_flatthrow_at, began);
		}
		return;
	}
	t0 = G->time - self->vr_flatthrow_at;
	float t5 = qc::VR_FlatThrow_FollowTime () - 0.00100000005f;
	if (t0 >= t5)
	{
		qc::VR_FlatThrow_Set (self, 0.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
