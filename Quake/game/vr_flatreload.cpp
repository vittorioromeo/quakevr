// vr_flatreload.cpp -- the game code of QuakeC's vr_flatreload.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_connection.hpp"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_flatreload.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_flatrl = 2126;
constexpr int vr_flatrl_full = 2129;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FlatReload_Bit = 3099;
constexpr int VR_FlatReload_HandName = 3100;
constexpr int VR_FlatReload_NewGameCycles = 3101;
constexpr int VR_FlatReload_Busy = 3102;
constexpr int VR_FlatReload_DownTime = 3103;
constexpr int VR_FlatReload_HoldTime = 3104;
constexpr int VR_FlatReload_UpTime = 3105;
constexpr int VR_FlatReload_Storage = 3106;
constexpr int VR_FlatReload_Can = 3107;
constexpr int VR_FlatReload_SsgBreaks = 3108;
constexpr int VR_FlatReload_MagEjects = 3109;
constexpr int VR_FlatReload_RevolverOpens = 3110;
constexpr int VR_FlatReload_EjectWanted = 3111;
constexpr int VR_FlatReload_SetDue = 3112;
constexpr int VR_FlatReload_RvOpen = 3113;
constexpr int VR_FlatReload_RvEjectFrame = 3114;
constexpr int VR_FlatReload_EjectNow = 3115;
constexpr int VR_FlatReload_EjectFrame = 3116;
constexpr int VR_FlatReload_Shut = 3117;
constexpr int VR_FlatReload_Start = 3118;
constexpr int VR_FlatReload_Stop = 3119;
constexpr int VR_FlatReload_ProcBit = 3120;
constexpr int VR_FlatReload_ProcIn = 3121;
constexpr int VR_FlatReload_ProcHolds = 3122;
constexpr int VR_FlatReload_ProcKind = 3123;
constexpr int VR_FlatReload_ProcWanted = 3124;
constexpr int VR_FlatReload_ProcPutBack = 3125;
constexpr int VR_FlatReload_ProcStart = 3126;
constexpr int VR_FlatReload_ProcStop = 3127;
constexpr int VR_FlatReload_ProcCancelAll = 3128;
constexpr int VR_FlatReload_ProcEjectHand = 3129;
constexpr int VR_FlatReload_ProcTake = 3130;
constexpr int VR_FlatReload_ProcGun = 3131;
constexpr int VR_FlatReload_ProcEject = 3132;
constexpr int VR_FlatReload_ProcOpen = 3133;
constexpr int VR_FlatReload_ProcCloseHand = 3134;
constexpr int VR_FlatReload_ProcClose = 3135;
constexpr int VR_FlatReload_CloseDueFrame = 3136;
constexpr int VR_FlatReload_ProcFrame = 3137;
constexpr int VR_FlatReload_Begin = 3138;
constexpr int VR_FlatReload_Key = 3139;
constexpr int VR_FlatReload_CycleOut = 3140;
constexpr int VR_FlatReload_Unloadable = 3141;
constexpr int VR_FlatReload_UnloadFits = 3142;
constexpr int VR_FlatReload_ClipBack = 3143;
constexpr int VR_FlatReload_CycleIn = 3144;
constexpr int VR_FlatReload_AmmoSwitch = 3145;
constexpr int VR_FlatReload_HandFrame = 3146;
constexpr int VR_FlatReload_HandFrameOn = 3147;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm auto_ {57321}; // "auto"
constexpr game::StrImm auto_the_clip_is_empty {57327}; // "auto: the clip is empty"
constexpr game::StrImm cancelled {57297}; // "cancelled"
constexpr game::StrImm clip_g_of_g_storage_g {57298}; // "clip %g of %g, storage %g\n"
constexpr game::StrImm done {57296}; // "done"
constexpr game::StrImm failsafe_nothing_taken_or_loaded_for {57320}; // "failsafe: nothing taken or loaded for %g s"
constexpr game::StrImm fired {57317}; // "fired"
constexpr game::StrImm fired_empty {57288}; // "fired empty"
constexpr game::StrImm fired_empty_reloading {57329}; // "fired empty, reloading"
constexpr game::StrImm flat_proc_reload_eject_no_magazine {57305}; // "flat proc reload: eject: no magazine in a gun reloading\n"
constexpr game::StrImm flat_proc_reload_open_no_shut {57309}; // "flat proc reload: open: no shut super shotgun reloading\n"
constexpr game::StrImm flat_proc_reload_open_the_revolver {57306}; // "flat proc reload: open: the revolver is out already\n"
constexpr game::StrImm flat_proc_reload_s_hand_g {57318}; // "flat proc reload: %s hand: %g in (%.2f s): clip %g of %g,..."
constexpr game::StrImm flat_proc_reload_s_hand_s {57295}; // "flat proc reload: %s hand %s (%s; %.2f s, %g taken): "
constexpr game::StrImm flat_proc_reload_s_hand_the {57299}; // "flat proc reload: %s hand: the magazine out (%s): %g of i..."
constexpr game::StrImm flat_proc_reload_s_hand_the_2 {57308}; // "flat proc reload: %s hand: the revolver swung out: clip %..."
constexpr game::StrImm flat_proc_reload_s_hand_the_3 {57310}; // "flat proc reload: %s hand: the super shotgun broken open:..."
constexpr game::StrImm flat_proc_reload_s_hand_the_4 {57311}; // "flat proc reload: %s hand: the super shotgun closed (%s):..."
constexpr game::StrImm flat_proc_reload_s_hand_the_5 {57312}; // "flat proc reload: %s hand: the revolver closed (%s): clip..."
constexpr game::StrImm flat_proc_reload_start_s_hand {57294}; // "flat proc reload: start %s hand (%s): weapon %g, clip %g ..."
constexpr game::StrImm flat_proc_reload_take_g_from {57303}; // "flat proc reload: take: %g from the pouch into the %s han..."
constexpr game::StrImm flat_proc_reload_take_no_procedural {57300}; // "flat proc reload: take: no procedural reload on\n"
constexpr game::StrImm flat_proc_reload_take_the_s {57301}; // "flat proc reload: take: the %s hand isn't empty at the po..."
constexpr game::StrImm flat_proc_reload_the_round_in {57292}; // "flat proc reload: the round in the %s hand back in the po..."
constexpr game::StrImm flat_proc_reload_the_round_in_2 {57293}; // "flat proc reload: the round in the %s hand let go of (%s)..."
constexpr game::StrImm flat_reload_r_nothing_to_reload {57323}; // "flat reload: R: nothing to reload (main: weapon %g clip %..."
constexpr game::StrImm flat_reload_s_hand_a_new {57330}; // "flat reload: %s hand: a new magazine seated (clip %g)\n"
constexpr game::StrImm flat_reload_s_hand_at_the {57331}; // "flat reload: %s hand at the hip (%.2f s): clip %g of %g, ..."
constexpr game::StrImm flat_reload_s_hand_cancelled_the {57328}; // "flat reload: %s hand cancelled: the weapon changed (%.2f ..."
constexpr game::StrImm flat_reload_s_hand_done_2f {57333}; // "flat reload: %s hand done (%.2f s): clip %g of %g, storag..."
constexpr game::StrImm flat_reload_s_hand_put_weapon {57325}; // "flat reload: %s hand put weapon %g away: %g rounds back i..."
constexpr game::StrImm flat_reload_s_hand_s_weapon {57287}; // "flat reload: %s hand: %s (weapon %g, flags %g)\n"
constexpr game::StrImm flat_reload_s_hand_the_revolver {57285}; // "flat reload: %s hand: the revolver's shells out %.3f s af..."
constexpr game::StrImm flat_reload_s_hand_took_weapon {57326}; // "flat reload: %s hand took weapon %g: clip %g of %g, stora..."
constexpr game::StrImm flat_reload_start_s_hand_s {57290}; // "flat reload: start %s hand (%s): weapon %g, clip %g of %g..."
constexpr game::StrImm flat_screen_play {57286}; // "flat-screen play: "
constexpr game::StrImm flat_screen_play_swung_out {57284}; // "flat-screen play: swung out"
constexpr game::StrImm flat_screen_play_the_reload {57289}; // "flat-screen play: the reload"
constexpr game::StrImm flat_screen_play_the_reload_s {57307}; // "flat-screen play: the reload's flick"
constexpr game::StrImm flat_screen_play_the_reload_s_2 {57313}; // "flat-screen play: the reload's end (no flick came)"
constexpr game::StrImm full {57036}; // "full"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm off_weapon_g_clip_g_of {57324}; // "off: weapon %g clip %g of %g storage %g; reloading %g)\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm r {57322}; // "R"
constexpr game::StrImm the_ammo_changed {57037}; // "the ammo changed"
constexpr game::StrImm the_free_hand_took_something_else {57316}; // "the free hand took something else"
constexpr game::StrImm the_reload {57332}; // "the reload"
constexpr game::StrImm the_reload_s_eject {57304}; // "the reload's eject"
constexpr game::StrImm the_reload_s_end {57291}; // "the reload's end"
constexpr game::StrImm the_reserve_is_out {57319}; // "the reserve is out"
constexpr game::StrImm the_take_a_magazine_still_in {57302}; // "the take, a magazine still in"
constexpr game::StrImm the_weapon_changed {57314}; // "the weapon changed"
constexpr game::StrImm turned_off {57315}; // "turned off"
constexpr game::StrImm vr_reload_mag_in_wav {54700}; // "vr/reload_mag_in.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace
{
// testdebt3: each player's fire button let go since his procedural reload began, a hand each (the off 0, the main 1):
// a trigger held on from before on an empty clip (the auto reload's) never cancels it; a fresh press (a dry click) does.
// (Input state, not saved: a loaded game's reads held, the safe side.)
struct ReloadInput
{
	bool released[2] {};

	// The rounds a gun was switched away with (Immersive), by weapon id: they wait in the reserve, and the gun is taken out
	// again with that many (VR_FlatReload_CycleOut, _CycleIn). A switch makes a new record for the next gun
	// (VRCycleEntWeaponInst): what was left in the old record's clip was lost. (After a load: such a gun comes out empty, its
	// rounds in the reserve.)
	static constexpr int weapons = 64;
	float putAway[weapons] {};
};
qvr::seat::PerMapConnection<ReloadInput, qvr::seat::Replication::Authoritative> prlFireUps {"reload input"};

int prlFireSlot (const Ent& p)
{
	const int n = NUM_FOR_EDICT (p.ed ());
	return n > 0 && n <= MAX_SCOREBOARD ? n - 1 : -1;
}

void prlFireUpSet (const Ent& p, float xHand, bool up)
{
	if (const int n = prlFireSlot (p); n >= 0)
	{
		prlFireUps.get (n).released[xHand == 1.0f ? 1 : 0] = up; // (cVR_MainHand: 1)
	}
}

bool prlFireUp (const Ent& p, float xHand)
{
	const int n = prlFireSlot (p);
	return n < 0 || prlFireUps.get (n).released[xHand == 1.0f ? 1 : 0];
}

// (null: not a player, or no weapon id)
float* putAwayClip (const Ent& p, float wid)
{
	const int n = prlFireSlot (p);
	const int w = (int)wid;
	return n >= 0 && w > 0 && w < ReloadInput::weapons ? &prlFireUps.get (n).putAway[w] : nullptr;
}
} // namespace

namespace qc
{

// vr_flatreload.qc:77
float VR_FlatReload_Bit (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Bit);
	float ternary;
	// return xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_flatreload.qc:82
Str VR_FlatReload_HandName (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_HandName);
	int ternary;
	// return xHand == cVR_MainHand ? "main" : "off";
	if (xHand == G->TRUE_)
	{
		ternary = qstr::main.id ();
		return Str (ternary);
	}
	ternary = qstr::off.id ();
	return Str (ternary);
}

// vr_flatreload.qc:95
float VR_FlatReload_NewGameCycles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_NewGameCycles);
	float t0;
	// if(cvar_hget(cvarh_vr_flat_holsters) != 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_flat_holsters) != 0.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.classname == "player" && VR_FlatPlay(self))
	if (QCPP_SEQ (self->classname, qstr::player) && qc::VR_FlatPlay (self))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return !deathmatch && !coop && cvar_hget(cvarh_vr_flatplay);
	t0 = (!G->deathmatch) && (!G->coop);
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flatplay);
	}
	return t0 && F (OFS_RETURN);
}

// vr_flatreload.qc:108
float VR_FlatReload_Busy (Ent p, float xHand)
{
	const FnFrame frame (fnum::VR_FlatReload_Busy);
	float t0;
	// return (p.vr_flatrl & VR_FlatReload_Bit(xHand)) != 0;
	t0 = E (p)->vr_flatrl;
	t0 = (float)((int)t0 & (int)qc::VR_FlatReload_Bit (xHand));
	return t0 != 0.0f;
}

// vr_flatreload.qc:112
float VR_FlatReload_DownTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_DownTime);
	// float() VR_FlatReload_DownTime = { return max(0.05, cvar_hget(cvarh_vr_flat_reload_down)); };
	F (OFS_PARM0) = G->cvarh_vr_flat_reload_down;
	QCPP_BUILTIN (210147, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.0500000007f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (210150, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_flatreload.qc:113
float VR_FlatReload_HoldTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_HoldTime);
	// float() VR_FlatReload_HoldTime = { return max(0, cvar_hget(cvarh_vr_flat_reload_hold)); };
	F (OFS_PARM0) = G->cvarh_vr_flat_reload_hold;
	QCPP_BUILTIN (210153, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (210156, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_flatreload.qc:114
float VR_FlatReload_UpTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_UpTime);
	// float() VR_FlatReload_UpTime = { return max(0.05, cvar_hget(cvarh_vr_flat_reload_up)); };
	F (OFS_PARM0) = G->cvarh_vr_flat_reload_up;
	QCPP_BUILTIN (210159, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.0500000007f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (210162, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_flatreload.qc:120
float VR_FlatReload_Storage (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Storage);
	float aid, ternary, t13;
	// if(VRIsHandWeaponless(self, xHand)) { return 0; }
	if ((((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f) != 0.0f)
	{
		return 0.0f;
	}
	// float aid = WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand));
	t13 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	aid = qc::WeaponIdToAmmoId (t13,
	                            (self->weaponflags * (xHand != G->cVR_OffHand)) +
	                                (self->weaponflags2 * (xHand == G->cVR_OffHand)));
	// return aid == AID_NONE ? 0 : VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid);
	if (aid == G->cVR_OffHand)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, aid);
	return ternary;
}

// vr_flatreload.qc:129
float VR_FlatReload_Can (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Can);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float w, f, t0, t13, t14;
	// if(!VR_FlatPlay(self) || !self.ishuman || self.health <= 0 || VRIsHandWeaponless(self, xHand))
	t0 = !qc::VR_FlatPlay (self);
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	if (((t0 || t1) || self->health <= 0.0f) ||
	    ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float w = VRGetEntWeapon(self, xHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float f = VRGetEntWeaponFlags(self, xHand);
	f = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// if(f & QVR_WPNFLAG_FOREGRIP_CARRIED)
	if ((float)((int)f & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// return VRIsWeaponReloadingEnabledFor(self, xHand) && VRGetEntWeaponClip(self, xHand) < VR_ClipSizeIn(self, xHand) &&
	t13 = qc::VRIsWeaponReloadingEnabledFor (self, self, xHand);
	t14 = t13 != 0.0f;
	if (QI (t14))
	{
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (self, xHand);
		t14 = F (OFS_RETURN);
		t14 = t14 < qc::VR_ClipSizeIn (self, xHand);
	}
	t13 = t13 && t14;
	if (QI (t13))
	{
		// PlayerHasAmmoForWeapon(self, w, f);
		F (OFS_RETURN) = qc::PlayerHasAmmoForWeapon (self, w, f);
	}
	return t13 && F (OFS_RETURN);
}

// vr_flatreload.qc:148
float VR_FlatReload_SsgBreaks (Ent self, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_SsgBreaks);
	float t5 = F (81810); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_FlatPlay(p) && cvar_hget(cvarh_vr_flat_ssg_break) && VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN &&
	t0 = qc::VR_FlatPlay (p);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = bi::clientpref (p, G->cvarh_vr_flat_ssg_break); // (sysprefs: p's own, self may be another)
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t5 = ((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand))) == 5.0f;
	}
	t0 = t0 && t5;
	if (QI (t0))
	{
		// !AD_WidowmakerIn(p, xHand) && VRIsWeaponReloadingEnabledFor(p, xHand);
		t5 = !qc::AD_WidowmakerIn (self, p, xHand);
	}
	t0 = t0 && t5;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabledFor (self, p, xHand);
	}
	return t0 && F (OFS_RETURN);
}

// vr_flatreload.qc:155
float VR_FlatReload_MagEjects (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_MagEjects);
	float t9 = F (81818); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_mag_eject) && VR_Reload_UsesMag(VRGetEntWeapon(self, xHand)) &&
	t0 = qc::VR_FlatPlay (self);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flat_mag_eject);
	}
	t0 = (t0 && F (OFS_RETURN)) &&
	     qc::VR_Reload_UsesMag ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand)));
	if (QI (t0))
	{
		// !(VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_FOREGRIP_CARRIED) && VRIsWeaponReloadingEnabledFor(self, xHand);
		t9 = !(float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) +
		                    (self->weaponflags2 * (xHand == G->cVR_OffHand))) &
		              (int)G->VR_ATT_DAGGER_);
	}
	t0 = t0 && t9;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabledFor (self, self, xHand);
	}
	return t0 && F (OFS_RETURN);
}

// vr_flatreload.qc:162
float VR_FlatReload_RevolverOpens (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_RevolverOpens);
	float t5 = F (81822); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_revolver_eject) && VRGetEntWeapon(self, xHand) == WID_REVOLVER &&
	t0 = qc::VR_FlatPlay (self);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flat_revolver_eject);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t5 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 31.0f;
	}
	t0 = t0 && t5;
	if (QI (t0))
	{
		// VRGetEntWeaponInst(self, xHand) != world && VRIsWeaponReloadingEnabledFor(self, xHand);
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (self, xHand).ofs ();
		t5 = I (OFS_RETURN) != G->world.ofs ();
	}
	t0 = t0 && t5;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabledFor (self, self, xHand);
	}
	return t0 && F (OFS_RETURN);
}

// vr_flatreload.qc:170
float VR_FlatReload_EjectWanted (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_EjectWanted);
	float f, t4, t7, t9, t10;
	int r;
	// if(VRIsHandWeaponless(self, xHand) || VRGetEntWeaponClip(self, xHand) > 0)
	t7 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	t4 = t7 != 0.0f;
	if (!QI (t4))
	{
		t4 = qc::VRGetEntWeaponClip (self, xHand) > 0.0f;
	}
	if (t7 || t4)
	{
		// return FALSE;
		return 0.0f;
	}
	// float f = VRGetEntWeaponFlags(self, xHand);
	t10 = self->weaponflags2 * (xHand == G->cVR_OffHand);
	f = (self->weaponflags * (xHand != G->cVR_OffHand)) + t10;
	// if(VR_FlatReload_SsgBreaks(self, xHand))
	t9 = qc::VR_FlatReload_SsgBreaks (self, self, xHand) != 0.0f;
	if (QI (t9))
	{
		// return !(f & QVR_WPNFLAG_SSG_OPEN) && VR_Reload_SsgSpentOf(f) > 0;
		t9 = !(float)((int)f & (int)G->FL_MONSTER_);
		if (QI (t9))
		{
			t10 = qc::VR_Reload_SsgSpentOf (f) > 0.0f;
		}
		return t9 && t10;
	}
	// if(VR_FlatReload_RevolverOpens(xHand))
	t9 = qc::VR_FlatReload_RevolverOpens (self, xHand) != 0.0f;
	if (QI (t9))
	{
		// entity r = VRGetEntWeaponInst(self, xHand);
		r = qc::VRGetEntWeaponInst (self, xHand).ofs ();
		// return !VR_Revolver_IsOut(r) && VR_Revolver_Count(r, 2) > 0;
		t9 = !qc::VR_Revolver_IsOut (Ent (r));
		if (QI (t9))
		{
			t10 = qc::VR_Revolver_Count (Ent (r), 2.0f) > 0.0f;
		}
		return t9 && t10;
	}
	// return VR_FlatReload_MagEjects(xHand) && !(f & QVR_WPNFLAG_NOMAG) && !(self.vr_mag_out & VR_FlatReload_Bit(xHand));
	t9 = qc::VR_FlatReload_MagEjects (self, xHand);
	t10 = t9 != 0.0f;
	if (QI (t10))
	{
		t10 = !(float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	t9 = t9 && t10;
	if (QI (t9))
	{
		t10 = self->vr_mag_out;
		t10 = (float)((int)t10 & (int)qc::VR_FlatReload_Bit (xHand));
		t10 = !t10;
	}
	return t9 && t10;
}

// vr_flatreload.qc:189
void VR_FlatReload_SetDue (Ent self, float xHand, float xDue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_SetDue);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// self.vr_flatrl_due1 = xDue;
		self.set (&qfields::vr_flatrl_due1, xDue);
		// self.vr_flatrl_duei1 = VRGetEntWeaponInst(self, xHand);
		self.set (&qfields::vr_flatrl_duei1, qc::VRGetEntWeaponInst (self, xHand));
		// };
		return;
	}
	// self.vr_flatrl_due0 = xDue;
	self.set (&qfields::vr_flatrl_due0, xDue);
	// self.vr_flatrl_duei0 = VRGetEntWeaponInst(self, xHand);
	self.set (&qfields::vr_flatrl_duei0, qc::VRGetEntWeaponInst (self, xHand));
	// };
}

// vr_flatreload.qc:205
void VR_FlatReload_RvOpen (float xHand, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_RvOpen);
	const Ent self = game::self ();
	float at, t0;
	int r;
	// entity r = VRGetEntWeaponInst(self, xHand);
	r = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	// VR_Revolver_Open(xHand, r, xHow);
	qc::VR_Revolver_Open (xHand, Ent (r), xHow);
	// float at = time + VR_FLATRL_RV_SWING_TIME + max(0, cvar_hget(cvarh_vr_flat_revolver_eject_delay));
	t0 = G->time + G->VR_FLATRL_RV_SWING_TIME_;
	at = t0 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_revolver_eject_delay));
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// self.vr_flatrl_rvej1 = at;
		self.set (&qfields::vr_flatrl_rvej1, at);
		// self.vr_flatrl_rvat1 = time;
		self.set (&qfields::vr_flatrl_rvat1, G->time);
		// self.vr_flatrl_rvi1 = r;
		self.set (&qfields::vr_flatrl_rvi1, Ent (r));
		// };
		return;
	}
	// self.vr_flatrl_rvej0 = at;
	self.set (&qfields::vr_flatrl_rvej0, at);
	// self.vr_flatrl_rvat0 = time;
	self.set (&qfields::vr_flatrl_rvat0, G->time);
	// self.vr_flatrl_rvi0 = r;
	self.set (&qfields::vr_flatrl_rvi0, Ent (r));
	// };
}

// vr_flatreload.qc:226
void VR_FlatReload_RvEjectFrame (float xHand, float xNow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_RvEjectFrame);
	const Ent self = game::self ();
	float t1 = F (81831); // (read before written on a path: the VM's slot)
	float main_, at, ternary, since, ternary_77507, t0;
	int r, ternary_77505;
	// float main = xHand == cVR_MainHand;
	main_ = xHand == G->TRUE_;
	// float at = main ? self.vr_flatrl_rvej1 : self.vr_flatrl_rvej0;
	if (main_ != 0.0f)
	{
		ternary = self->vr_flatrl_rvej1;
	}
	else
	{
		ternary = self->vr_flatrl_rvej0;
	}
	at = ternary;
	// if(!at || (!xNow && time < at - 0.001))
	t0 = !at;
	if (!QI (t0))
	{
		t1 = !xNow && G->time < (at - 0.00100000005f);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// entity r = main ? self.vr_flatrl_rvi1 : self.vr_flatrl_rvi0;
	if (main_ != 0.0f)
	{
		ternary_77505 = self->vr_flatrl_rvi1.ofs ();
	}
	else
	{
		ternary_77505 = self->vr_flatrl_rvi0.ofs ();
	}
	r = ternary_77505;
	// float since = time - (main ? self.vr_flatrl_rvat1 : self.vr_flatrl_rvat0);
	if (main_ != 0.0f)
	{
		ternary_77507 = self->vr_flatrl_rvat1;
	}
	else
	{
		ternary_77507 = self->vr_flatrl_rvat0;
	}
	since = G->time - ternary_77507;
	// if(main)
	if (main_ != 0.0f)
	{
		// self.vr_flatrl_rvej1 = 0;
		self.set (&qfields::vr_flatrl_rvej1, 0.0f);
		// else
		// self.vr_flatrl_rvej0 = 0;
	}
	else
	{
		self.set (&qfields::vr_flatrl_rvej0, 0.0f);
		// if(r == world || VRGetEntWeaponInst(self, xHand) != r || !VR_Revolver_IsOut(r))
	}
	t0 = r == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = qc::VRGetEntWeaponInst (G->self, xHand).ofs () != r;
	}
	if ((t0 || t1) || !qc::VR_Revolver_IsOut (Ent (r)))
	{
		// return;
		return;
	}
	// vr_rv_keep_live = TRUE;
	G->vr_rv_keep_live = G->TRUE_;
	// VR_Revolver_Eject(xHand, r, "flat-screen play: swung out", '0 0 0');
	qc::VR_Revolver_Eject (xHand, Ent (r), qstr::flat_screen_play_swung_out, glm::vec3 (0.0f, 0.0f, 0.0f));
	// vr_rv_keep_live = FALSE;
	G->vr_rv_keep_live = G->cVR_OffHand;
	// dprint(sprintf("flat reload: %s hand: the revolver's shells out %.3f s after it swung out\n", VR_FlatReload_HandName(xHand),
	// since));
	bi::dprint (bi::sprintf (qstr::flat_reload_s_hand_the_revolver, qc::VR_FlatReload_HandName (xHand).bits (), since));
	// };
}

// vr_flatreload.qc:256
void VR_FlatReload_EjectNow (float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_EjectNow);
	const Ent self = game::self ();
	float t8, t9;
	int how;
	// VR_FlatReload_SetDue(xHand, 0);
	qc::VR_FlatReload_SetDue (self, xHand, 0.0f);
	// if(!VR_FlatReload_EjectWanted(xHand))
	t8 = qc::VR_FlatReload_EjectWanted (self, xHand);
	if (!QI (t8))
	{
		// return;
		return;
	}
	// string how = strcat("flat-screen play: ", xWhy);
	how = bi::strcat (qstr::flat_screen_play, xWhy).id ();
	// if(VR_FlatReload_SsgBreaks(self, xHand))
	t8 = qc::VR_FlatReload_SsgBreaks (self, G->self, xHand) != 0.0f;
	if (QI (t8))
	{
		// vr_ssg_eject_after_open = TRUE; // (its shells out once it is drawn fully open: vr_flat_ssg_eject_delay)
		G->vr_ssg_eject_after_open = G->TRUE_;
		// VR_Reload_SsgBreak(self, xHand, how);
		qc::VR_Reload_SsgBreak (G->self, xHand, Str (how));
		// vr_ssg_eject_after_open = FALSE;
		G->vr_ssg_eject_after_open = G->cVR_OffHand;
		// else if(VR_FlatReload_RevolverOpens(xHand))
	}
	else
	{
		t8 = qc::VR_FlatReload_RevolverOpens (self, xHand) != 0.0f;
		if (QI (t8))
		{
			// VR_FlatReload_RvOpen(xHand, how);
			qc::VR_FlatReload_RvOpen (xHand, Str (how));
			// else
			// VR_Reload_EjectOut(self, xHand, max(0, cvar_hget(cvarh_vr_flat_mag_eject_speed)), how);
		}
		else
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flat_mag_eject_speed);
			F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
			qc::VR_Reload_EjectOut (G->self, xHand, F (OFS_RETURN), Str (how));
			// dprint(sprintf("flat reload: %s hand: %s (weapon %g, flags %g)\n", VR_FlatReload_HandName(xHand), how,
		}
	}
	// VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)));
	t8 = qc::VR_FlatReload_HandName (xHand).bits ();
	t9 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	bi::dprint (
	    bi::sprintf (qstr::flat_reload_s_hand_s_weapon,
	                 t8,
	                 how,
	                 t9,
	                 (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))));
	// };
}

// vr_flatreload.qc:287
void VR_FlatReload_EjectFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_EjectFrame);
	const Ent self = game::self ();
	float t1 = F (77508); // (read before written on a path: the VM's slot)
	float t9 = F (77516); // (read before written on a path: the VM's slot)
	float main_, due, ternary, f, wait, t0, t4, t5, t13;
	int dueInst, ternary_77504;
	// VR_FlatReload_CloseDueFrame(xHand);
	qc::VR_FlatReload_CloseDueFrame (xHand);
	// float main = xHand == cVR_MainHand;
	main_ = xHand == G->TRUE_;
	// float due = main ? self.vr_flatrl_due1 : self.vr_flatrl_due0;
	if (main_ != 0.0f)
	{
		ternary = self->vr_flatrl_due1;
	}
	else
	{
		ternary = self->vr_flatrl_due0;
	}
	due = ternary;
	// entity dueInst = main ? self.vr_flatrl_duei1 : self.vr_flatrl_duei0;
	if (main_ != 0.0f)
	{
		ternary_77504 = self->vr_flatrl_duei1.ofs ();
	}
	else
	{
		ternary_77504 = self->vr_flatrl_duei0.ofs ();
	}
	dueInst = ternary_77504;
	// if(self.health <= 0 || !VR_FlatReload_EjectWanted(xHand) || (due && dueInst != VRGetEntWeaponInst(self, xHand)))
	t0 = self->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = !qc::VR_FlatReload_EjectWanted (self, xHand);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = due != 0.0f;
		if (QI (t1))
		{
			t1 = dueInst != qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
		}
		t1 = due && t1;
	}
	if (t0 || t1)
	{
		// if(due)
		if (due != 0.0f)
		{
			// VR_FlatReload_SetDue(xHand, 0);
			qc::VR_FlatReload_SetDue (self, xHand, 0.0f);
		}
		// float f = VRGetEntWeaponFlags(self, xHand);
		t5 = self->weaponflags2 * (xHand == G->cVR_OffHand);
		f = (self->weaponflags * (xHand != G->cVR_OffHand)) + t5;
		// if(self.health > 0 && !VR_FlatReload_Busy(self, xHand) && !VRIsHandWeaponless(self, xHand) &&
		t4 = self->health > 0.0f && !qc::VR_FlatReload_Busy (G->self, xHand);
		if (QI (t4))
		{
			t9 = !(((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f);
		}
		t4 = t4 && t9;
		if (QI (t4))
		{
			// VRGetEntWeaponClip(self, xHand) > 0 && !VR_FlatReload_ProcIn(self, xHand) && self.vr_fprl_closeh != xHand + 1)
			t9 = qc::VRGetEntWeaponClip (G->self, xHand) > 0.0f;
		}
		t4 = t4 && t9;
		if (QI (t4))
		{
			t9 = !qc::VR_FlatReload_ProcIn (G->self, xHand);
		}
		t4 = t4 && t9;
		if (QI (t4))
		{
			t9 = self->vr_fprl_closeh != (xHand + 1.0f);
		}
		if (t4 && t9)
		{
			// if((f & QVR_WPNFLAG_NOMAG) && VR_FlatReload_MagEjects(xHand) && !(self.vr_mag_out & VR_FlatReload_Bit(xHand)))
			t4 = (float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			t9 = t4 != 0.0f;
			if (QI (t9))
			{
				F (OFS_RETURN) = qc::VR_FlatReload_MagEjects (self, xHand);
			}
			t4 = t4 && F (OFS_RETURN);
			if (QI (t4))
			{
				t9 = self->vr_mag_out;
				t9 = (float)((int)t9 & (int)qc::VR_FlatReload_Bit (xHand));
				t9 = !t9;
			}
			if (t4 && t9)
			{
				// VRSetEntWeaponFlags(self, xHand, f - QVR_WPNFLAG_NOMAG);
				qc::VRSetEntWeaponFlags (G->self, xHand, f - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			}
			// if((f & QVR_WPNFLAG_SSG_OPEN) && VR_FlatReload_SsgBreaks(self, xHand))
			t4 = (float)((int)f & (int)G->FL_MONSTER_);
			if (t4 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_FlatReload_SsgBreaks (self, G->self, xHand);
			}
			if (t4 && F (OFS_RETURN))
			{
				// VRSetEntWeaponFlags(self, xHand, VRGetEntWeaponFlags(self, xHand) - QVR_WPNFLAG_SSG_OPEN);
				qc::VRSetEntWeaponFlags (G->self,
				                         xHand,
				                         ((self->weaponflags * (xHand != G->cVR_OffHand)) +
				                          (self->weaponflags2 * (xHand == G->cVR_OffHand))) -
				                             G->FL_MONSTER_);
			}
			// if(VR_FlatReload_RevolverOpens(xHand) && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand)))
			t13 = qc::VR_FlatReload_RevolverOpens (self, xHand);
			if (t13 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_Revolver_IsOut (Ent (QI (qc::VRGetEntWeaponInst (G->self, xHand).bits ())));
			}
			if (t13 && F (OFS_RETURN))
			{
				// VR_Revolver_Home(VRGetEntWeaponInst(self, xHand));
				qc::VR_Revolver_Home (Ent (QI (qc::VRGetEntWeaponInst (G->self, xHand).bits ())));
			}
			// return;
		}
		return;
	}
	// if(!due)
	if (!QI (due))
	{
		// float wait = cvar_hget(cvarh_vr_flat_mag_eject_delay);
		wait = qbi::cvar_hget (G->cvarh_vr_flat_mag_eject_delay);
		// if(VR_FlatReload_SsgBreaks(self, xHand))
		t13 = qc::VR_FlatReload_SsgBreaks (self, G->self, xHand) != 0.0f;
		if (QI (t13))
		{
			// wait = cvar_hget(cvarh_vr_flat_ssg_break_delay);
			wait = qbi::cvar_hget (G->cvarh_vr_flat_ssg_break_delay);
			// else if(VR_FlatReload_RevolverOpens(xHand))
		}
		else
		{
			t13 = qc::VR_FlatReload_RevolverOpens (self, xHand) != 0.0f;
			if (QI (t13))
			{
				// wait = cvar_hget(cvarh_vr_flat_revolver_open_delay);
				wait = qbi::cvar_hget (G->cvarh_vr_flat_revolver_open_delay);
			}
			// due = time + max(0, wait);
		}
		due = G->time + qbi::max_ (0.0f, wait);
		// VR_FlatReload_SetDue(xHand, due);
		qc::VR_FlatReload_SetDue (self, xHand, due);
	}
	// if(time >= due - 0.001)
	if (G->time >= (due - 0.00100000005f))
	{
		// VR_FlatReload_EjectNow(xHand, "fired empty");
		qc::VR_FlatReload_EjectNow (xHand, qstr::fired_empty);
	}
	// };
}

// vr_flatreload.qc:340
void VR_FlatReload_Shut (float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Shut);
	const Ent self = game::self ();
	float main_, ternary, w;
	int how;
	// float main = xHand == cVR_MainHand;
	main_ = xHand == G->TRUE_;
	// if(!(main ? self.vr_flatrl_shut1 : self.vr_flatrl_shut0))
	if (main_ != 0.0f)
	{
		ternary = self->vr_flatrl_shut1;
	}
	else
	{
		ternary = self->vr_flatrl_shut0;
	}
	if (!QI (ternary))
	{
		// return;
		return;
	}
	// if(main)
	if (main_ != 0.0f)
	{
		// self.vr_flatrl_shut1 = FALSE;
		self.set (&qfields::vr_flatrl_shut1, 0.0f);
		// else
		// self.vr_flatrl_shut0 = FALSE;
	}
	else
	{
		self.set (&qfields::vr_flatrl_shut0, 0.0f);
		// string how = strcat("flat-screen play: ", xWhy);
	}
	how = bi::strcat (qstr::flat_screen_play, xWhy).id ();
	// float w = VRGetEntWeapon(self, xHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// if(w == WID_SUPER_SHOTGUN && (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_SSG_OPEN))
	if (w == 5.0f &&
	    (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) &
	            (int)G->FL_MONSTER_))
	{
		// VR_Reload_SsgClose(self, xHand, how);
		qc::VR_Reload_SsgClose (G->self, xHand, Str (how));
		// };
		return;
	}
	// else if(w == WID_REVOLVER && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand))) // (out for this trip)
	if (w == 31.0f && qc::VR_Revolver_IsOut (Ent (QI (qc::VRGetEntWeaponInst (G->self, xHand).bits ()))))
	{
		// VR_Revolver_Close(xHand, VRGetEntWeaponInst(self, xHand), how);
		qc::VR_Revolver_Close (xHand, Ent (QI (qc::VRGetEntWeaponInst (G->self, xHand).bits ())), Str (how));
	}
	// };
}

// vr_flatreload.qc:367
void VR_FlatReload_Start (float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Start);
	const Ent self = game::self ();
	[[maybe_unused]] float w;
	float shut, t0, t4, t9, t10, t11;
	int r, t1;
	// self.vr_flatrl = self.vr_flatrl | VR_FlatReload_Bit(xHand);
	t0 = self->vr_flatrl;
	t0 = (float)((int)t0 | (int)qc::VR_FlatReload_Bit (xHand));
	t1 = QCPP_ADDRESS (G->self, fld::vr_flatrl, 210850);
	QCPP_STOREP (t1, QI (t0));
	// if(vr_fire_prop != world || VR_PropFire_Held(self, xHand) != world) // (R brackets its start: vr_fire_prop the stuck gun)
	t0 = G->vr_fire_prop != G->world;
	if (!QI (t0))
	{
		I (OFS_RETURN) = qc::VR_PropFire_Held (G->self, xHand).ofs ();
		t1 = QI (I (OFS_RETURN) != G->world.ofs ());
	}
	if (t0 || QF (t1))
	{
		// self.vr_flatrl = self.vr_flatrl | (VR_FlatReload_Bit(xHand) * 4); // (stuck: the hand stays on it, the same times)
		t0 = self->vr_flatrl;
		t1 = QI (qc::VR_FlatReload_Bit (xHand) * 4.0f);
		t0 = (float)((int)t0 | (int)QF (t1));
		self.set (&qfields::vr_flatrl, t0);
	}
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// self.vr_flatrl_at1 = time;
		self.set (&qfields::vr_flatrl_at1, G->time);
		// self.vr_flatrl_done1 = FALSE;
		self.set (&qfields::vr_flatrl_done1, 0.0f);
		// self.vr_flatrl_inst1 = VRGetEntWeaponInst(self, xHand);
		self.set (&qfields::vr_flatrl_inst1, qc::VRGetEntWeaponInst (G->self, xHand));
		// else
		// self.vr_flatrl_at0 = time;
	}
	else
	{
		self.set (&qfields::vr_flatrl_at0, G->time);
		// self.vr_flatrl_done0 = FALSE;
		self.set (&qfields::vr_flatrl_done0, 0.0f);
		// self.vr_flatrl_inst0 = VRGetEntWeaponInst(self, xHand);
		self.set (&qfields::vr_flatrl_inst0, qc::VRGetEntWeaponInst (G->self, xHand));
		// float shut = FALSE;
	}
	shut = 0.0f;
	// float w = VRGetEntWeapon(self, xHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// if(VR_FlatReload_SsgBreaks(self, xHand))
	t4 = qc::VR_FlatReload_SsgBreaks (self, G->self, xHand) != 0.0f;
	if (QI (t4))
	{
		// shut = TRUE; // (VR_FlatReload_Shut: if it is open by then)
		shut = G->TRUE_;
		// else if(VR_FlatReload_RevolverOpens(xHand))
	}
	else
	{
		t4 = qc::VR_FlatReload_RevolverOpens (self, xHand) != 0.0f;
		if (QI (t4))
		{
			// entity r = VRGetEntWeaponInst(self, xHand);
			r = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
			// if(!VR_Revolver_IsOut(r))
			t4 = qc::VR_Revolver_IsOut (Ent (r));
			if (!QI (t4))
			{
				// VR_FlatReload_RvOpen(xHand, "flat-screen play: the reload");
				qc::VR_FlatReload_RvOpen (xHand, qstr::flat_screen_play_the_reload);
			}
			// shut = TRUE;
			shut = G->TRUE_;
		}
		// if(xHand == cVR_MainHand)
	}
	if (xHand == G->TRUE_)
	{
		// self.vr_flatrl_shut1 = shut;
		self.set (&qfields::vr_flatrl_shut1, shut);
		// else
		// self.vr_flatrl_shut0 = shut;
	}
	else
	{
		self.set (&qfields::vr_flatrl_shut0, shut);
		// dprint(sprintf("flat reload: start %s hand (%s): weapon %g, clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand), xWhy,
	}
	// VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
	t4 = qc::VR_FlatReload_HandName (xHand).bits ();
	t11 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	t9 = qc::VRGetEntWeaponClip (G->self, xHand);
	t10 = qc::VR_ClipSizeIn (G->self, xHand);
	F (OFS_RETURN) = qc::VR_FlatReload_Storage (self, xHand);
	bi::dprint (bi::sprintf (qstr::flat_reload_start_s_hand_s, t4, xWhy, t11, t9, t10, F (OFS_RETURN)));
	// };
}

// vr_flatreload.qc:418
void VR_FlatReload_Stop (float xHand, float xDone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Stop);
	const Ent self = game::self ();
	float bits, t0;
	// if(xDone)
	if (xDone != 0.0f)
	{
		// VR_FlatReload_Shut(xHand, "the reload's end");
		qc::VR_FlatReload_Shut (xHand, qstr::the_reload_s_end);
	}
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// self.vr_flatrl_shut1 = FALSE;
		self.set (&qfields::vr_flatrl_shut1, 0.0f);
		// else
		// self.vr_flatrl_shut0 = FALSE;
	}
	else
	{
		self.set (&qfields::vr_flatrl_shut0, 0.0f);
		// float bits = VR_FlatReload_Bit(xHand) * 5; // (its trip's bit and its in-place bit)
	}
	bits = qc::VR_FlatReload_Bit (xHand) * 5.0f;
	// self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & bits);
	t0 = self->vr_flatrl - (float)((int)self->vr_flatrl & (int)bits);
	self.set (&qfields::vr_flatrl, t0);
	// };
}

// vr_flatreload.qc:463
float VR_FlatReload_ProcBit (float xHand)
{
	const FnFrame frame (fnum::VR_FlatReload_ProcBit);
	float t0;
	// return VR_FlatReload_Bit(xHand) * 16;
	t0 = qc::VR_FlatReload_Bit (xHand) * 16.0f;
	return t0;
}

// vr_flatreload.qc:468
float VR_FlatReload_ProcIn (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcIn);
	float t0, t1;
	// return VR_FlatPlay(p) && (p.vr_flatrl & VR_FlatReload_ProcBit(xHand)) != 0;
	t0 = qc::VR_FlatPlay (p);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (p)->vr_flatrl;
		t1 = (float)((int)t1 & (int)qc::VR_FlatReload_ProcBit (xHand));
		t1 = t1 != 0.0f;
	}
	return t0 && t1;
}

// vr_flatreload.qc:475
float VR_FlatReload_ProcHolds (Ent p, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcHolds);
	float t3 = F (81870); // (read before written on a path: the VM's slot)
	float h, t0;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// if(VR_FlatReload_ProcIn(p, h) && VR_Carry_Held(p, VRGetOtherHand(h)) == xBox)
		t0 = qc::VR_FlatReload_ProcIn (p, h);
		if (t0 != 0.0f)
		{
			t3 = qc::VR_Carry_Held (p, (G->cVR_OffHand * (h != G->cVR_OffHand)) + (h == G->cVR_OffHand)) == xBox;
		}
		if (t0 && t3)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// }
		h = h + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_flatreload.qc:490
float VR_FlatReload_ProcKind (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcKind);
	float t6 = F (81875); // (read before written on a path: the VM's slot)
	float w, t4, t5;
	// float w = VRGetEntWeapon(self, xHand);
	t5 = self->weapon2 * (xHand == G->cVR_OffHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + t5;
	// return w == WID_SHOTGUN || VR_Reload_UsesMag(w) || (w == WID_SUPER_SHOTGUN && VR_FlatReload_SsgBreaks(self, xHand)) ||
	t4 = w == 4.0f || qc::VR_Reload_UsesMag (w);
	if (!QI (t4))
	{
		t5 = w == 5.0f && qc::VR_FlatReload_SsgBreaks (self, self, xHand);
	}
	t4 = t4 || t5;
	if (!QI (t4))
	{
		// AD_WidowmakerIn(self, xHand) ||
		F (OFS_RETURN) = qc::AD_WidowmakerIn (self, self, xHand);
	}
	t4 = t4 || F (OFS_RETURN);
	if (!QI (t4))
	{
		// VR_Reload_IsFront(w) || (w == WID_REVOLVER && VRGetEntWeaponInst(self, xHand) != world);
		F (OFS_RETURN) = qc::VR_Reload_IsFront (w);
	}
	t4 = t4 || F (OFS_RETURN);
	if (!QI (t4))
	{
		t5 = w == 31.0f;
		if (QI (t5))
		{
			I (OFS_RETURN) = qc::VRGetEntWeaponInst (self, xHand).ofs ();
			t6 = I (OFS_RETURN) != G->world.ofs ();
		}
		t5 = t5 && t6;
	}
	return t4 || t5;
}

// vr_flatreload.qc:502
float VR_FlatReload_ProcWanted (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcWanted);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	float t10 = F (81883); // (read before written on a path: the VM's slot)
	float other, t0, t2;
	// if(!cvar_hget(cvarh_vr_flat_proc_reload) || !VR_FlatReload_ProcKind(xHand) || !VR_FlatReload_Can(xHand))
	t0 = !qbi::cvar_hget (G->cvarh_vr_flat_proc_reload);
	if (!QI (t0))
	{
		t1 = !qc::VR_FlatReload_ProcKind (self, xHand);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_FlatReload_Can (self, xHand);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(vr_fire_prop != world || VR_PropFire_Held(self, xHand) != world)
	t0 = G->vr_fire_prop != G->world;
	if (!QI (t0))
	{
		I (OFS_RETURN) = qc::VR_PropFire_Held (self, xHand).ofs ();
		t1 = I (OFS_RETURN) != G->world.ofs ();
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// return VR_HandGrenade_PouchHandEmpty(self, other) && VRIsHandWeaponless(self, other);
	t2 = qc::VR_HandGrenade_PouchHandEmpty (self, other);
	// testdebt3: a hand steadying its own gun (sysweap B Dual 3: weaponanygrip, busy for a fresh grab) is free for the
	// reload, which takes it off the grip to the pouch: the launchers held in both hands went to the timed trip instead.
	// (On the grip it climbs nothing: PouchHandEmpty's climbing check is moot.)
	constexpr float allowGunGrip = 8.0f; // VR_HANDFREE_GUNGRIP
	if (t2 == 0.0f && bi::weaponanygrip (self, other) != 0.0f)
	{
		t2 = qc::VR_Hand_Free (self, other, allowGunGrip);
	}
	if (t2 != 0.0f)
	{
		t10 = ((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) == 0.0f;
	}
	return t2 && t10;
}

// vr_flatreload.qc:518
void VR_FlatReload_ProcPutBack (float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcPutBack);
	float free, t2;
	int r;
	// float free = VRGetOtherHand(xHand);
	free = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// entity r = VR_Carry_Held(self, free);
	r = qc::VR_Carry_Held (G->self, free).ofs ();
	// if(r == world || !VR_Reload_IsRound(r))
	if (r == G->world.ofs () || !qc::VR_Reload_IsRound (Ent (r)))
	{
		// return;
		return;
	}
	// VR_CollectFx_Note(r);
	qc::VR_CollectFx_Note (Ent (r));
	// if(VR_Reload_Refund(self, r, free))
	t2 = qc::VR_Reload_Refund (G->self, Ent (r), free) != 0.0f;
	if (QI (t2))
	{
		// VR_CollectFx_Send(free, r, QVR_HS_AMMO_POUCH);
		qc::VR_CollectFx_Send (game::self (), free, Ent (r), G->IID_EMPATHY_SHIELDS_);
		// VR_FlatReload_HandName(free), xWhy, VR_FlatReload_Storage(xHand)));
		t2 = qc::VR_FlatReload_HandName (free).bits ();
		bi::dprint (
		    bi::sprintf (qstr::flat_proc_reload_the_round_in, t2, xWhy, qc::VR_FlatReload_Storage (game::self (), xHand)));
		// };
		return;
	}
	// VR_Carry_Release(free, r);
	qc::VR_Carry_Release (free, Ent (r));
	// VR_FlatReload_HandName(free), xWhy));
	I (OFS_RETURN) = qc::VR_FlatReload_HandName (free).id ();
	bi::dprint (bi::sprintf (qstr::flat_proc_reload_the_round_in_2, F (OFS_RETURN), xWhy));
	// };
}

// vr_flatreload.qc:541
void VR_FlatReload_ProcStart (Ent self, float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcStart);
	float t0, t5, t6, t7;
	// self.vr_flatrl = self.vr_flatrl | VR_FlatReload_ProcBit(xHand);
	t0 = self->vr_flatrl;
	t0 = (float)((int)t0 | (int)qc::VR_FlatReload_ProcBit (xHand));
	self.set (&qfields::vr_flatrl, t0);
	// self.vr_fprl_at = time;
	self.set (&qfields::vr_fprl_at, G->time);
	// self.vr_fprl_prog = time;
	self.set (&qfields::vr_fprl_prog, G->time);
	// self.vr_fprl_clip = VRGetEntWeaponClip(self, xHand);
	self.set (&qfields::vr_fprl_clip, qc::VRGetEntWeaponClip (self, xHand));
	// self.vr_fprl_takes = 0;
	self.set (&qfields::vr_fprl_takes, 0.0f);
	// self.vr_fprl_inst = VRGetEntWeaponInst(self, xHand);
	self.set (&qfields::vr_fprl_inst, qc::VRGetEntWeaponInst (self, xHand));
	// (testdebt3: its trigger up as it begins, or not yet: ProcFrame's cancel by a dry click)
	prlFireUpSet (self,
	              xHand,
	              ((self->button0 * (xHand != G->cVR_OffHand)) + (self->button3 * (xHand == G->cVR_OffHand))) == 0.0f);
	// dprint(sprintf("flat proc reload: start %s hand (%s): weapon %g, clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
	// xWhy, VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
	t0 = qc::VR_FlatReload_HandName (xHand).bits ();
	t7 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	t5 = qc::VRGetEntWeaponClip (self, xHand);
	t6 = qc::VR_ClipSizeIn (self, xHand);
	F (OFS_RETURN) = qc::VR_FlatReload_Storage (self, xHand);
	bi::dprint (bi::sprintf (qstr::flat_proc_reload_start_s_hand, t0, xWhy, t7, t5, t6, F (OFS_RETURN)));
	// };
}

// vr_flatreload.qc:555
void VR_FlatReload_ProcStop (float xHand, float xDone, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcStop);
	const Ent self = game::self ();
	float t13 = F (77517); // (read before written on a path: the VM's slot)
	float ternary, t0, t1, t4;
	int ternary_77503;
	// if(!VR_FlatReload_ProcIn(self, xHand))
	t0 = qc::VR_FlatReload_ProcIn (G->self, xHand);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// VR_FlatReload_ProcPutBack(xHand, xWhy);
	qc::VR_FlatReload_ProcPutBack (xHand, xWhy);
	// self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & VR_FlatReload_ProcBit(xHand));
	t0 = self->vr_flatrl;
	t1 = self->vr_flatrl;
	t1 = (float)((int)t1 & (int)qc::VR_FlatReload_ProcBit (xHand));
	t0 = t0 - t1;
	self.set (&qfields::vr_flatrl, t0);
	// self.vr_fprl_end = xDone ? 1 : 2;
	if (xDone != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 2.0f;
	}
	self.set (&qfields::vr_fprl_end, ternary);
	// if(((VRGetEntWeapon(self, xHand) == WID_SUPER_SHOTGUN && (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_SSG_OPEN)) ||
	t4 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 5.0f &&
	     (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) &
	             (int)G->FL_MONSTER_);
	if (!QI (t4))
	{
		// (VRGetEntWeapon(self, xHand) == WID_REVOLVER && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand)))) &&
		t13 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 31.0f &&
		      qc::VR_Revolver_IsOut (Ent (QI (qc::VRGetEntWeaponInst (G->self, xHand).bits ())));
	}
	t4 = t4 || t13;
	if (QI (t4))
	{
		// VRGetEntWeaponClip(self, xHand) > 0)
		t13 = qc::VRGetEntWeaponClip (G->self, xHand) > 0.0f;
	}
	if (t4 && t13)
	{
		// self.vr_fprl_closeh = xHand + 1;
		self.set (&qfields::vr_fprl_closeh, xHand + 1.0f);
		// self.vr_fprl_closeat = time + 1;
		self.set (&qfields::vr_fprl_closeat, G->time + 1.0f);
	}
	// dprint(sprintf("flat proc reload: %s hand %s (%s; %.2f s, %g taken): ", VR_FlatReload_HandName(xHand),
	// xDone ? "done" : "cancelled", xWhy, time - self.vr_fprl_at, self.vr_fprl_takes));
	t13 = qc::VR_FlatReload_HandName (xHand).bits ();
	if (xDone != 0.0f)
	{
		ternary_77503 = qstr::done.id ();
	}
	else
	{
		ternary_77503 = qstr::cancelled.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::flat_proc_reload_s_hand_s, t13, ternary_77503, xWhy, G->time - self->vr_fprl_at, self->vr_fprl_takes));
	// dprint(sprintf("clip %g of %g, storage %g\n", VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand),
	t4 = qc::VRGetEntWeaponClip (G->self, xHand);
	// VR_FlatReload_Storage(xHand)));
	t13 = qc::VR_ClipSizeIn (G->self, xHand);
	bi::dprint (bi::sprintf (qstr::clip_g_of_g_storage_g, t4, t13, qc::VR_FlatReload_Storage (self, xHand)));
	// };
}

// vr_flatreload.qc:581
void VR_FlatReload_ProcCancelAll (Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcCancelAll);
	// VR_FlatReload_ProcStop(cVR_MainHand, FALSE, xWhy);
	qc::VR_FlatReload_ProcStop (G->TRUE_, G->cVR_OffHand, xWhy);
	// VR_FlatReload_ProcStop(cVR_OffHand, FALSE, xWhy);
	qc::VR_FlatReload_ProcStop (G->cVR_OffHand, G->cVR_OffHand, xWhy);
	// };
}

// vr_flatreload.qc:592
float VR_FlatReload_ProcEjectHand (float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcEjectHand);
	const Ent self = game::self ();
	float w, f, n, aid, back, t8, t9;
	// float w = VRGetEntWeapon(self, xHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float f = VRGetEntWeaponFlags(self, xHand);
	f = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// if(!VR_Reload_UsesMag(w) || (f & QVR_WPNFLAG_NOMAG) || (self.vr_mag_out & VR_FlatReload_Bit(xHand)))
	t8 = !qc::VR_Reload_UsesMag (w);
	t9 = (float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t8 = t8 || t9;
	if (!QI (t8))
	{
		t9 = self->vr_mag_out;
		t9 = (float)((int)t9 & (int)qc::VR_FlatReload_Bit (xHand));
	}
	if (t8 || t9)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_FlatReload_SetDue(xHand, 0);
	qc::VR_FlatReload_SetDue (self, xHand, 0.0f);
	// float n = VRGetEntWeaponClip(self, xHand);
	n = qc::VRGetEntWeaponClip (G->self, xHand);
	// float aid = WeaponIdToAmmoId(w, f);
	aid = qc::WeaponIdToAmmoId (w, f);
	// float back = 0;
	back = 0.0f;
	// if(n > 0 && aid != AID_NONE)
	if ((n > 0.0f) && (aid != G->cVR_OffHand))
	{
		// back = min(n, max(0, VR_MaxAmmo(self, aid) - VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
		t8 = qc::VR_MaxAmmo (G->self, aid);
		t8 = t8 - qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid);
		back = qbi::min_ (n, qbi::max_ (0.0f, t8));
		// VR_AmmoUtil_AddAmmoCountByAmmoId(self, aid, back);
		qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, aid, back);
		// VRSetEntWeaponClip(self, xHand, n - back);
		qc::VRSetEntWeaponClip (G->self, xHand, n - back);
	}
	// VR_Reload_EjectOut(self, xHand, max(0, cvar_hget(cvarh_vr_flat_mag_eject_speed)), strcat("flat-screen play: ", xWhy));
	t8 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_mag_eject_speed));
	qc::VR_Reload_EjectOut (G->self, xHand, t8, Str (QI (bi::strcat (qstr::flat_screen_play, xWhy).bits ())));
	// self.vr_fprl_prog = time;
	self.set (&qfields::vr_fprl_prog, G->time);
	// self.vr_fprl_clip = VRGetEntWeaponClip(self, xHand);
	self.set (&qfields::vr_fprl_clip, qc::VRGetEntWeaponClip (G->self, xHand));
	// VR_FlatReload_HandName(xHand), xWhy, back, n, VR_FlatReload_Storage(xHand)));
	t8 = qc::VR_FlatReload_HandName (xHand).bits ();
	F (OFS_RETURN) = qc::VR_FlatReload_Storage (self, xHand);
	bi::dprint (bi::sprintf (qstr::flat_proc_reload_s_hand_the, t8, xWhy, back, n, F (OFS_RETURN)));
	// return TRUE;
	return G->TRUE_;
}

// vr_flatreload.qc:620
void VR_FlatReload_ProcTake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcTake);
	const Ent self = game::self ();
	float t3 = F (77509); // (read before written on a path: the VM's slot)
	float gun, ternary, ternary_77501, free, spot, ternary_77504, t0, t2;
	int r;
	// float gun = VR_FlatReload_ProcIn(self, cVR_MainHand) ? cVR_MainHand : (VR_FlatReload_ProcIn(self, cVR_OffHand) ? cVR_OffHand : -1);
	t0 = qc::VR_FlatReload_ProcIn (G->self, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		ternary = G->TRUE_;
	}
	else
	{
		t0 = qc::VR_FlatReload_ProcIn (G->self, G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			ternary_77501 = G->cVR_OffHand;
		}
		else
		{
			ternary_77501 = -1.0f;
		}
		ternary = ternary_77501;
	}
	gun = ternary;
	// if(gun < 0)
	if (gun < 0.0f)
	{
		// dprint("flat proc reload: take: no procedural reload on\n");
		bi::dprint (qstr::flat_proc_reload_take_no_procedural);
		// return;
		return;
	}
	// float free = VRGetOtherHand(gun);
	free = (G->cVR_OffHand * (gun != G->cVR_OffHand)) + (gun == G->cVR_OffHand);
	// float spot = VR_HAND_FIELD(self, free, mainhand_hotspot, offhand_hotspot);
	if (free == G->TRUE_)
	{
		ternary_77504 = self->mainhand_hotspot;
	}
	else
	{
		ternary_77504 = self->offhand_hotspot;
	}
	spot = ternary_77504;
	// if(spot != QVR_HS_AMMO_POUCH || !VR_HandGrenade_PouchHandEmpty(self, free))
	t2 = spot != G->IID_EMPATHY_SHIELDS_;
	if (!QI (t2))
	{
		t3 = !qc::VR_HandGrenade_PouchHandEmpty (G->self, free);
	}
	if (t2 || t3)
	{
		// VR_FlatReload_HandName(free), spot, VR_HandGrenade_PouchHandEmpty(self, free)));
		I (OFS_RETURN) = qc::VR_FlatReload_HandName (free).id ();
		t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_HandGrenade_PouchHandEmpty (G->self, free);
		bi::dprint (bi::sprintf (qstr::flat_proc_reload_take_the_s, t2, spot, F (OFS_RETURN)));
		// return;
		return;
	}
	// VR_FlatReload_RvEjectFrame(gun, TRUE);
	qc::VR_FlatReload_RvEjectFrame (gun, G->TRUE_);
	// VR_FlatReload_ProcEjectHand(gun, "the take, a magazine still in");
	qc::VR_FlatReload_ProcEjectHand (gun, qstr::the_take_a_magazine_still_in);
	// vr_flatreload_proc_go = TRUE;
	G->vr_flatreload_proc_go = G->TRUE_;
	// VR_Reload_Take(free);
	qc::VR_Reload_Take (free);
	// vr_flatreload_proc_go = FALSE;
	G->vr_flatreload_proc_go = G->cVR_OffHand;
	// entity r = VR_Carry_Held(self, free);
	r = qc::VR_Carry_Held (G->self, free).ofs ();
	// if(r != world && VR_Reload_IsRound(r))
	t2 = r != G->world.ofs ();
	if (QI (t2))
	{
		F (OFS_RETURN) = qc::VR_Reload_IsRound (Ent (r));
	}
	if (t2 && F (OFS_RETURN))
	{
		// self.vr_fprl_takes = self.vr_fprl_takes + r.vr_ammo_count;
		t2 = self->vr_fprl_takes + E (r)->vr_ammo_count;
		self.set (&qfields::vr_fprl_takes, t2);
		// self.vr_fprl_prog = time;
		self.set (&qfields::vr_fprl_prog, G->time);
		// VR_FlatReload_HandName(free), time - self.vr_fprl_at, VR_FlatReload_Storage(gun)));
		I (OFS_RETURN) = qc::VR_FlatReload_HandName (free).id ();
		t2 = G->time - self->vr_fprl_at;
		t3 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_FlatReload_Storage (self, gun);
		bi::dprint (bi::sprintf (qstr::flat_proc_reload_take_g_from, E (r)->vr_ammo_count, t3, t2, F (OFS_RETURN)));
	}
	// };
}

// vr_flatreload.qc:655
float VR_FlatReload_ProcGun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcGun);
	float ternary, ternary_77500;
	bool t0;
	// return VR_FlatReload_ProcIn(self, cVR_MainHand) ? cVR_MainHand : (VR_FlatReload_ProcIn(self, cVR_OffHand) ? cVR_OffHand : -1);
	t0 = qc::VR_FlatReload_ProcIn (self, G->TRUE_) != 0.0f;
	if (t0)
	{
		ternary = G->TRUE_;
		return ternary;
	}
	t0 = qc::VR_FlatReload_ProcIn (self, G->cVR_OffHand) != 0.0f;
	if (t0)
	{
		ternary_77500 = G->cVR_OffHand;
	}
	else
	{
		ternary_77500 = -1.0f;
	}
	ternary = ternary_77500;
	return ternary;
}

// vr_flatreload.qc:661
void VR_FlatReload_ProcEject ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcEject);
	float gun;
	// float gun = VR_FlatReload_ProcGun();
	gun = qc::VR_FlatReload_ProcGun (game::self ());
	// if(gun < 0 || !VR_FlatReload_ProcEjectHand(gun, "the reload's eject"))
	if (gun < 0.0f || !qc::VR_FlatReload_ProcEjectHand (gun, qstr::the_reload_s_eject))
	{
		// dprint("flat proc reload: eject: no magazine in a gun reloading\n");
		bi::dprint (qstr::flat_proc_reload_eject_no_magazine);
	}
	// };
}

// vr_flatreload.qc:672
void VR_FlatReload_ProcOpen ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcOpen);
	const Ent self = game::self ();
	float t5 = F (77506); // (read before written on a path: the VM's slot)
	float t9 = F (77510); // (read before written on a path: the VM's slot)
	float t13 = F (77514); // (read before written on a path: the VM's slot)
	float gun, t0;
	int rv;
	// float gun = VR_FlatReload_ProcGun();
	gun = qc::VR_FlatReload_ProcGun (self);
	// if(gun >= 0 && VRGetEntWeapon(self, gun) == WID_REVOLVER)
	t0 = gun >= 0.0f;
	if (QI (t0))
	{
		t5 = ((self->weapon * (gun != G->cVR_OffHand)) + (self->weapon2 * (gun == G->cVR_OffHand))) == 31.0f;
	}
	if (t0 && t5)
	{
		// entity rv = VRGetEntWeaponInst(self, gun);
		rv = qc::VRGetEntWeaponInst (G->self, gun).ofs ();
		// if(rv == world || VR_Revolver_IsOut(rv))
		if (rv == G->world.ofs () || qc::VR_Revolver_IsOut (Ent (rv)))
		{
			// dprint("flat proc reload: open: the revolver is out already\n");
			bi::dprint (qstr::flat_proc_reload_open_the_revolver);
			// return;
			return;
		}
		// VR_FlatReload_SetDue(gun, 0);
		qc::VR_FlatReload_SetDue (self, gun, 0.0f);
		// VR_FlatReload_RvOpen(gun, "flat-screen play: the reload's flick");
		qc::VR_FlatReload_RvOpen (gun, qstr::flat_screen_play_the_reload_s);
		// self.vr_fprl_prog = time;
		self.set (&qfields::vr_fprl_prog, G->time);
		// dprint(sprintf("flat proc reload: %s hand: the revolver swung out: clip %g of %g\n", VR_FlatReload_HandName(gun),
		// VRGetEntWeaponClip(self, gun), VR_ClipSizeIn(self, gun)));
		t0 = qc::VR_FlatReload_HandName (gun).bits ();
		t5 = qc::VRGetEntWeaponClip (G->self, gun);
		bi::dprint (bi::sprintf (qstr::flat_proc_reload_s_hand_the_2, t0, t5, qc::VR_ClipSizeIn (G->self, gun)));
		// return;
		return;
	}
	// if(gun < 0 || VRGetEntWeapon(self, gun) != WID_SUPER_SHOTGUN || !VR_FlatReload_SsgBreaks(self, gun) ||
	t0 = gun < 0.0f;
	if (!QI (t0))
	{
		t9 = ((self->weapon * (gun != G->cVR_OffHand)) + (self->weapon2 * (gun == G->cVR_OffHand))) != 5.0f;
	}
	t0 = (t0 || t9) || !qc::VR_FlatReload_SsgBreaks (self, G->self, gun);
	if (!QI (t0))
	{
		// (VRGetEntWeaponFlags(self, gun) & QVR_WPNFLAG_SSG_OPEN))
		t13 = (float)((int)((self->weaponflags * (gun != G->cVR_OffHand)) + (self->weaponflags2 * (gun == G->cVR_OffHand))) &
		              (int)G->FL_MONSTER_);
	}
	if (t0 || t13)
	{
		// dprint("flat proc reload: open: no shut super shotgun reloading\n");
		bi::dprint (qstr::flat_proc_reload_open_no_shut);
		// return;
		return;
	}
	// VR_FlatReload_SetDue(gun, 0);
	qc::VR_FlatReload_SetDue (self, gun, 0.0f);
	// vr_ssg_keep_live = TRUE;
	G->vr_ssg_keep_live = G->TRUE_;
	// vr_ssg_eject_after_open = TRUE;
	G->vr_ssg_eject_after_open = G->TRUE_;
	// VR_Reload_SsgBreak(self, gun, "flat-screen play: the reload's flick");
	qc::VR_Reload_SsgBreak (G->self, gun, qstr::flat_screen_play_the_reload_s);
	// vr_ssg_eject_after_open = FALSE;
	G->vr_ssg_eject_after_open = G->cVR_OffHand;
	// vr_ssg_keep_live = FALSE;
	G->vr_ssg_keep_live = G->cVR_OffHand;
	// self.vr_fprl_prog = time;
	self.set (&qfields::vr_fprl_prog, G->time);
	// self.vr_fprl_clip = VRGetEntWeaponClip(self, gun);
	self.set (&qfields::vr_fprl_clip, qc::VRGetEntWeaponClip (G->self, gun));
	// dprint(sprintf("flat proc reload: %s hand: the super shotgun broken open: clip %g of %g\n", VR_FlatReload_HandName(gun),
	// VRGetEntWeaponClip(self, gun), VR_ClipSizeIn(self, gun)));
	t0 = qc::VR_FlatReload_HandName (gun).bits ();
	t13 = qc::VRGetEntWeaponClip (G->self, gun);
	bi::dprint (bi::sprintf (qstr::flat_proc_reload_s_hand_the_3, t0, t13, qc::VR_ClipSizeIn (G->self, gun)));
	// };
}

// vr_flatreload.qc:711
void VR_FlatReload_ProcCloseHand (float xHand, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcCloseHand);
	const Ent self = game::self ();
	float t9 = F (77510); // (read before written on a path: the VM's slot)
	float t4, t12, t13;
	// if(VRGetEntWeapon(self, xHand) == WID_SUPER_SHOTGUN && (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_SSG_OPEN) &&
	t4 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 5.0f;
	if (QI (t4))
	{
		t9 = (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) +
		                   (self->weaponflags2 * (xHand == G->cVR_OffHand))) &
		             (int)G->FL_MONSTER_);
	}
	t4 = t4 && t9;
	if (QI (t4))
	{
		// VR_FlatReload_SsgBreaks(self, xHand) && !VR_FlatReload_ProcIn(self, xHand) && VRGetEntWeaponClip(self, xHand) > 0)
		F (OFS_RETURN) = qc::VR_FlatReload_SsgBreaks (self, G->self, xHand);
	}
	t4 = t4 && F (OFS_RETURN);
	if (QI (t4))
	{
		t9 = !qc::VR_FlatReload_ProcIn (G->self, xHand);
	}
	t4 = t4 && t9;
	if (QI (t4))
	{
		t9 = qc::VRGetEntWeaponClip (G->self, xHand) > 0.0f;
	}
	if (t4 && t9)
	{
		// VR_Reload_SsgClose(self, xHand, xHow);
		qc::VR_Reload_SsgClose (G->self, xHand, xHow);
		// dprint(sprintf("flat proc reload: %s hand: the super shotgun closed (%s): clip %g\n", VR_FlatReload_HandName(xHand), xHow,
		// VRGetEntWeaponClip(self, xHand)));
		t4 = qc::VR_FlatReload_HandName (xHand).bits ();
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, xHand);
		bi::dprint (bi::sprintf (qstr::flat_proc_reload_s_hand_the_4, t4, xHow, F (OFS_RETURN)));
	}
	// if(VRGetEntWeapon(self, xHand) == WID_REVOLVER && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand)) &&
	t13 = self->weapon2 * (xHand == G->cVR_OffHand);
	t12 = ((self->weapon * (xHand != G->cVR_OffHand)) + t13) == 31.0f &&
	      qc::VR_Revolver_IsOut (Ent (QI (qc::VRGetEntWeaponInst (G->self, xHand).bits ())));
	if (QI (t12))
	{
		// !VR_FlatReload_ProcIn(self, xHand) && VRGetEntWeaponClip(self, xHand) > 0)
		t13 = !qc::VR_FlatReload_ProcIn (G->self, xHand);
	}
	t12 = t12 && t13;
	if (QI (t12))
	{
		t13 = qc::VRGetEntWeaponClip (G->self, xHand) > 0.0f;
	}
	if (t12 && t13)
	{
		// VR_Revolver_Close(xHand, VRGetEntWeaponInst(self, xHand), xHow);
		qc::VR_Revolver_Close (xHand, Ent (QI (qc::VRGetEntWeaponInst (G->self, xHand).bits ())), xHow);
		// dprint(sprintf("flat proc reload: %s hand: the revolver closed (%s): clip %g\n", VR_FlatReload_HandName(xHand), xHow,
		// VRGetEntWeaponClip(self, xHand)));
		t12 = qc::VR_FlatReload_HandName (xHand).bits ();
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, xHand);
		bi::dprint (bi::sprintf (qstr::flat_proc_reload_s_hand_the_5, t12, xHow, F (OFS_RETURN)));
	}
	// if(self.vr_fprl_closeh == xHand + 1)
	if (self->vr_fprl_closeh == (xHand + 1.0f))
	{
		// self.vr_fprl_closeh = 0;
		self.set (&qfields::vr_fprl_closeh, 0.0f);
	}
	// };
}

// vr_flatreload.qc:734
void VR_FlatReload_ProcClose ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcClose);
	// VR_FlatReload_ProcCloseHand(cVR_MainHand, "flat-screen play: the reload's flick");
	qc::VR_FlatReload_ProcCloseHand (G->TRUE_, qstr::flat_screen_play_the_reload_s);
	// VR_FlatReload_ProcCloseHand(cVR_OffHand, "flat-screen play: the reload's flick");
	qc::VR_FlatReload_ProcCloseHand (G->cVR_OffHand, qstr::flat_screen_play_the_reload_s);
	// };
}

// vr_flatreload.qc:741
void VR_FlatReload_CloseDueFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_CloseDueFrame);
	const Ent self = game::self ();
	float t1;
	// if(self.vr_fprl_closeh == xHand + 1 && time >= self.vr_fprl_closeat)
	t1 = xHand + 1.0f;
	if (self->vr_fprl_closeh == t1 && G->time >= self->vr_fprl_closeat)
	{
		// VR_FlatReload_ProcCloseHand(xHand, "flat-screen play: the reload's end (no flick came)");
		qc::VR_FlatReload_ProcCloseHand (xHand, qstr::flat_screen_play_the_reload_s_2);
		// self.vr_fprl_closeh = 0;
		self.set (&qfields::vr_fprl_closeh, 0.0f);
	}
	// };
}

// vr_flatreload.qc:751
void VR_FlatReload_ProcFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcFrame);
	const Ent self = game::self ();
	float t7 = F (77512); // (read before written on a path: the VM's slot)
	float t10 = F (77515); // (read before written on a path: the VM's slot)
	float t12 = F (77517); // (read before written on a path: the VM's slot)
	float free, holdsRound, clip, giveUp, t2, t16, t20, t21, t22, t23;
	int r;
	// float free = VRGetOtherHand(xHand);
	free = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// if(!VR_FlatPlay(self) || self.health <= 0 || VRIsHandWeaponless(self, xHand) || VRGetEntWeaponInst(self, xHand) != self.vr_fprl_inst ||
	t2 = !qc::VR_FlatPlay (G->self) || self->health <= 0.0f;
	if (!QI (t2))
	{
		t7 = xHand == G->cVR_OffHand;
		t10 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * t7)) == 0.0f;
	}
	t2 = t2 || t10;
	if (!QI (t2))
	{
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
		t7 = I (OFS_RETURN) != self->vr_fprl_inst.ofs ();
	}
	t2 = t2 || t7;
	if (!QI (t2))
	{
		// (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_FOREGRIP_CARRIED))
		t12 = (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) +
		                    (self->weaponflags2 * (xHand == G->cVR_OffHand))) &
		              (int)G->VR_ATT_DAGGER_);
	}
	if (t2 || t12)
	{
		// VR_FlatReload_ProcStop(xHand, FALSE, "the weapon changed");
		qc::VR_FlatReload_ProcStop (xHand, G->cVR_OffHand, qstr::the_weapon_changed);
		// return;
		return;
	}
	// if(!cvar_hget(cvarh_vr_flat_proc_reload))
	t2 = qbi::cvar_hget (G->cvarh_vr_flat_proc_reload);
	if (!QI (t2))
	{
		// VR_FlatReload_ProcStop(xHand, FALSE, "turned off");
		qc::VR_FlatReload_ProcStop (xHand, G->cVR_OffHand, qstr::turned_off);
		// return;
		return;
	}
	// entity r = VR_Carry_Held(self, free);
	r = qc::VR_Carry_Held (G->self, free).ofs ();
	// float holdsRound = r != world && VR_Reload_IsRound(r);
	holdsRound = r != G->world.ofs () && qc::VR_Reload_IsRound (Ent (r));
	// if(!VRIsHandWeaponless(self, free) || (r != world && !holdsRound))
	t16 = self->weapon2 * (free == G->cVR_OffHand);
	if (!(((self->weapon * (free != G->cVR_OffHand)) + t16) == 0.0f) || ((r != G->world.ofs ()) && (!holdsRound)))
	{
		// VR_FlatReload_ProcStop(xHand, FALSE, "the free hand took something else");
		qc::VR_FlatReload_ProcStop (xHand, G->cVR_OffHand, qstr::the_free_hand_took_something_else);
		// return;
		return;
	}
	// if(VRGetFireButtonPressed(xHand))
	// QVR (testdebt, 2026-12-04): only with a round in to fire. On an empty clip the held trigger only clicks: it
	// cancelled the empty clip's auto reload every frame, which began again the next (vr_flat_autoreload 1: holding fire
	// on an empty gun never reloaded it; flatitems_test case 5 timed out on it). testdebt3: a fresh press on the empty
	// clip (its trigger let go since the reload began: a dry click) still cancels it, as before (flatprocreload "fire").
	t21 = self->button3 * (xHand == G->cVR_OffHand);
	const bool fireDown = ((self->button0 * (xHand != G->cVR_OffHand)) + t21) != 0.0f;
	if (!fireDown)
	{
		prlFireUpSet (self, xHand, true);
	}
	if (fireDown && (qc::VRGetEntWeaponClip (G->self, xHand) > 0.0f || prlFireUp (self, xHand)))
	{
		// VR_FlatReload_ProcStop(xHand, FALSE, "fired");
		qc::VR_FlatReload_ProcStop (xHand, G->cVR_OffHand, qstr::fired);
		// return;
		return;
	}
	// float clip = VRGetEntWeaponClip(self, xHand);
	clip = qc::VRGetEntWeaponClip (G->self, xHand);
	// if(clip != self.vr_fprl_clip)
	if (clip != self->vr_fprl_clip)
	{
		// dprint(sprintf("flat proc reload: %s hand: %g in (%.2f s): clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
		I (OFS_RETURN) = qc::VR_FlatReload_HandName (xHand).id ();
		// clip - self.vr_fprl_clip, time - self.vr_fprl_at, clip, VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
		t20 = clip - self->vr_fprl_clip;
		t21 = G->time - self->vr_fprl_at;
		t22 = F (OFS_RETURN);
		t23 = qc::VR_ClipSizeIn (G->self, xHand);
		F (OFS_RETURN) = qc::VR_FlatReload_Storage (self, xHand);
		bi::dprint (bi::sprintf (qstr::flat_proc_reload_s_hand_g, t22, t20, t21, clip, t23, F (OFS_RETURN)));
		// self.vr_fprl_clip = clip;
		self.set (&qfields::vr_fprl_clip, clip);
		// self.vr_fprl_prog = time;
		self.set (&qfields::vr_fprl_prog, G->time);
	}
	// if(clip >= VR_ClipSizeIn(self, xHand))
	t20 = clip >= qc::VR_ClipSizeIn (G->self, xHand);
	if (QI (t20))
	{
		// VR_FlatReload_ProcStop(xHand, TRUE, "full");
		qc::VR_FlatReload_ProcStop (xHand, G->TRUE_, qstr::full);
		// return;
		return;
	}
	// if(!holdsRound && VR_FlatReload_Storage(xHand) <= 0)
	if (!holdsRound && qc::VR_FlatReload_Storage (self, xHand) <= 0.0f)
	{
		// VR_FlatReload_ProcStop(xHand, TRUE, "the reserve is out");
		qc::VR_FlatReload_ProcStop (xHand, G->TRUE_, qstr::the_reserve_is_out);
		// return;
		return;
	}
	// float giveUp = max(0.5, cvar_hget(cvarh_vr_flat_prl_giveup)) / min(1, max(0.5, cvar_hget(cvarh_vr_reload_speed)));
	t20 = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_flat_prl_giveup));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_reload_speed);
	giveUp = t20 / qbi::min_ (1.0f, qbi::max_ (0.5f, F (OFS_RETURN)));
	// if(time >= self.vr_fprl_prog + giveUp)
	if (G->time >= (self->vr_fprl_prog + giveUp))
	{
		// VR_FlatReload_ProcStop(xHand, FALSE, sprintf("failsafe: nothing taken or loaded for %g s", giveUp));
		bi::sprintf (qstr::failsafe_nothing_taken_or_loaded_for, giveUp);
		qc::VR_FlatReload_ProcStop (xHand, G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
	}
	// };
}

// vr_flatreload.qc:808
void VR_FlatReload_Begin (float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Begin);
	bool t0;
	// if(VR_FlatDual_Try(strstrofs(xWhy, "auto", 0) == 0, xWhy))
	t0 = qc::VR_FlatDual_Try (game::self (), float (bi::strstrofs (xWhy, qstr::auto_, 0.0f) == 0.0f), xWhy) != 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// if(VR_FlatReload_ProcWanted(xHand))
	t0 = qc::VR_FlatReload_ProcWanted (game::self (), xHand) != 0.0f;
	if (t0)
	{
		// VR_FlatReload_ProcStart(xHand, xWhy);
		qc::VR_FlatReload_ProcStart (game::self (), xHand, xWhy);
		// return;
		return;
	}
	// VR_FlatReload_Start(xHand, xWhy);
	qc::VR_FlatReload_Start (xHand, xWhy);
	// };
}

// vr_flatreload.qc:823
void VR_FlatReload_Key ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Key);
	const Ent self = game::self ();
	float n, h, hand, ternary, t0, t2, t3, t4, t6, t7, t8;
	int prop, t5;
	// float n = 0;
	n = 0.0f;
	// for(float h = 0; h < 2; ++h)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// float hand = h == 0 ? cVR_MainHand : cVR_OffHand;
		if (h == 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// entity prop = VR_PropFire_Held(self, hand); // (a gun stuck by its bayonet, the hand on it: reloaded where it is)
		prop = qc::VR_PropFire_Held (G->self, hand).ofs ();
		// if(prop != world)
		if (prop != G->world.ofs ())
		{
			// VR_PropFire_Begin(prop, hand);
			qc::VR_PropFire_Begin (self, Ent (prop), hand);
		}
		// if(!VR_FlatReload_Busy(self, hand) && !VR_FlatReload_ProcIn(self, hand) && VR_FlatReload_Can(hand))
		t0 = !qc::VR_FlatReload_Busy (G->self, hand) && !qc::VR_FlatReload_ProcIn (G->self, hand);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_FlatReload_Can (self, hand);
		}
		if (t0 && F (OFS_RETURN))
		{
			// VR_FlatReload_Begin(hand, "R");
			qc::VR_FlatReload_Begin (hand, qstr::r);
			// ++n;
			n = n + 1.0f;
		}
		// if(prop != world)
		if (prop != G->world.ofs ())
		{
			// VR_PropFire_End(prop, hand);
			qc::VR_PropFire_End (self, Ent (prop), hand);
		}
		// }
		h = h + 1.0f;
	}
	// if(!n)
	if (!QI (n))
	{
		// VRGetEntWeapon(self, cVR_MainHand), VRGetEntWeaponClip(self, cVR_MainHand), VR_ClipSizeIn(self, cVR_MainHand),
		t0 = self->weapon;
		t3 = t0 + (self->weapon2 * 0.0f);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, G->TRUE_);
		t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ClipSizeIn (G->self, G->TRUE_);
		// VR_FlatReload_Storage(cVR_MainHand)));
		t4 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_FlatReload_Storage (self, G->TRUE_);
		bi::dprint (bi::sprintf (qstr::flat_reload_r_nothing_to_reload, t3, t2, t4, F (OFS_RETURN)));
		// dprint(sprintf("off: weapon %g clip %g of %g storage %g; reloading %g)\n", VRGetEntWeapon(self, cVR_OffHand),
		t4 = self->weapon2;
		t5 = QI ((self->weapon * 0.0f) + t4);
		// VRGetEntWeaponClip(self, cVR_OffHand), VR_ClipSizeIn(self, cVR_OffHand), VR_FlatReload_Storage(cVR_OffHand),
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, G->cVR_OffHand);
		t6 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ClipSizeIn (G->self, G->cVR_OffHand);
		t7 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_FlatReload_Storage (self, G->cVR_OffHand);
		// VRIsWeaponReloadingEnabled(self)));
		t8 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabled (G->self);
		bi::dprint (bi::sprintf (qstr::off_weapon_g_clip_g_of, t5, t6, t7, t8, F (OFS_RETURN)));
	}
	// };
}

// vr_flatreload.qc:861
void VR_FlatReload_CycleOut (Ent self, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_CycleOut);
	float clip;
	bool t0, t1;
	// if(!VR_FlatPlay(self) || xWeapon == WID_FIST || !VRIsWeaponReloadingEnabledForInst(self, xWeapon, VRGetEntWeaponInst(self, xHand)))
	t0 = !qc::VR_FlatPlay (self);
	t1 = xWeapon == 0.0f;
	t0 = t0 || t1;
	if (!t0)
	{
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (self, xHand).ofs ();
		t1 = !qc::VRIsWeaponReloadingEnabledForInst (self, xWeapon, Ent (QI (F (OFS_RETURN))));
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// sysweap (B top 4): the switch's reload follows the reload mode: in Immersive (loaded by hand) a gun comes back with
	// the clip it was put away with (putAwayClip, VR_FlatReload_CycleIn), no instant free reload; the holster modes
	// (a gun put away at a holster reloads: their rule) keep it.
	const bool immersive = qc::VR_Reload_ImmersiveForInst (xWeapon, qc::VRGetEntWeaponInst (self, xHand)) != 0.0f;
	// float clip = VR_FlatReload_ClipBack(xHand, xWeapon, xWeaponFlags, FALSE);
	// (sysauditB2: capped: the reserve never past its most; what doesn't fit stays in the gun's clip, its record's)
	clip = qc::VR_FlatReload_ClipBack (self, xHand, xWeapon, xWeaponFlags, G->TRUE_);
	if (float* const kept = putAwayClip (self, xWeapon))
	{
		*kept = immersive ? clip : 0.0f;
	}
	// dprint(sprintf("flat reload: %s hand put weapon %g away: %g rounds back into the reserve\n", VR_FlatReload_HandName(xHand),
	// xWeapon, clip));
	bi::dprint (
	    bi::sprintf (qstr::flat_reload_s_hand_put_weapon, qc::VR_FlatReload_HandName (xHand).bits (), xWeapon, clip));
	// };
}

// vr_flatreload.qc:877
float VR_FlatReload_Unloadable (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Unloadable);
	float t14 = F (81969); // (read before written on a path: the VM's slot)
	float t4, t5, t7;
	// if(VRIsHandWeaponless(self, xHand) || !VRIsWeaponReloadingEnabledFor(self, xHand) ||
	t5 = self->weapon2 * (xHand == G->cVR_OffHand);
	t7 = ((self->weapon * (xHand != G->cVR_OffHand)) + t5) == 0.0f;
	t4 = t7 != 0.0f;
	if (!QI (t4))
	{
		t4 = !qc::VRIsWeaponReloadingEnabledFor (self, self, xHand);
	}
	t4 = t7 || t4;
	if (!QI (t4))
	{
		// VR_ClipSizeIn(self, xHand) <= 0 || WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)) == AID_NONE)
		t5 = qc::VR_ClipSizeIn (self, xHand) <= 0.0f;
	}
	t4 = t4 || t5;
	if (!QI (t4))
	{
		t14 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		F (OFS_RETURN) = qc::WeaponIdToAmmoId (t14,
		                                       (self->weaponflags * (xHand != G->cVR_OffHand)) +
		                                           (self->weaponflags2 * (xHand == G->cVR_OffHand)));
		t14 = F (OFS_RETURN) == G->cVR_OffHand;
	}
	if (t4 || t14)
	{
		// return 0;
		return 0.0f;
	}
	// return max(0, VRGetEntWeaponClip(self, xHand));
	return qbi::max_ (0.0f, qc::VRGetEntWeaponClip (self, xHand));
}

// vr_flatreload.qc:889
float VR_FlatReload_UnloadFits (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_UnloadFits);
	float clip, aid, t6;
	// float clip = VR_FlatReload_Unloadable(xHand);
	clip = qc::VR_FlatReload_Unloadable (self, xHand);
	// if(clip <= 0)
	if (clip <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float aid = WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand));
	t6 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	aid = qc::WeaponIdToAmmoId (t6,
	                            (self->weaponflags * (xHand != G->cVR_OffHand)) +
	                                (self->weaponflags2 * (xHand == G->cVR_OffHand)));
	// return max(0, min(clip, VR_MaxAmmo(self, aid) - VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
	t6 = qc::VR_MaxAmmo (self, aid);
	t6 = t6 - qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, aid);
	return qbi::max_ (0.0f, qbi::min_ (clip, t6));
}

// vr_flatreload.qc:903
float VR_FlatReload_ClipBack (Ent self, float xHand, float xWeapon, float xWeaponFlags, float xCapped)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ClipBack);
	float clip, aid, n, t0;
	// float clip = VRGetEntWeaponClip(self, xHand);
	clip = qc::VRGetEntWeaponClip (self, xHand);
	// float aid = WeaponIdToAmmoId(xWeapon, xWeaponFlags);
	aid = qc::WeaponIdToAmmoId (xWeapon, xWeaponFlags);
	// if(clip <= 0 || aid == AID_NONE)
	if ((clip <= 0.0f) || (aid == G->cVR_OffHand))
	{
		// return 0;
		return 0.0f;
	}
	// float n = clip;
	n = clip;
	// if(xCapped)
	if (xCapped != 0.0f)
	{
		// n = max(0, min(clip, VR_MaxAmmo(self, aid) - VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
		t0 = qc::VR_MaxAmmo (self, aid);
		t0 = t0 - qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, aid);
		n = qbi::max_ (0.0f, qbi::min_ (clip, t0));
	}
	// if(n > 0)
	if (n > 0.0f)
	{
		// VR_AmmoUtil_AddAmmoCountByAmmoId(self, aid, n);
		qc::VR_AmmoUtil_AddAmmoCountByAmmoId (self, aid, n);
		// VRSetEntWeaponClip(self, xHand, clip - n);
		qc::VRSetEntWeaponClip (self, xHand, clip - n);
	}
	// return n;
	return n;
}

// vr_flatreload.qc:925
void VR_FlatReload_CycleIn (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_CycleIn);
	float t5 = F (77507); // (read before written on a path: the VM's slot)
	float t8 = F (77510); // (read before written on a path: the VM's slot)
	float clip, n, t0, t11, t18, t19, t20;
	// if(!VR_FlatPlay(self) || VRIsHandWeaponless(self, xHand) || !VRIsWeaponReloadingEnabledFor(self, xHand))
	t0 = !qc::VR_FlatPlay (self);
	if (!QI (t0))
	{
		t5 = xHand == G->cVR_OffHand;
		t8 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * t5)) == 0.0f;
	}
	if ((t0 || t8) || !qc::VRIsWeaponReloadingEnabledFor (self, self, xHand))
	{
		// return;
		return;
	}
	t11 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	const bool immersive = qc::VR_Reload_ImmersiveForInst (t11, qc::VRGetEntWeaponInst (self, xHand)) != 0.0f;
	float* const kept = putAwayClip (self, t11);
	// float clip = VRGetEntWeaponClip(self, xHand);
	clip = qc::VRGetEntWeaponClip (self, xHand);
	// float n = max(0, min(VR_ClipSizeIn(self, xHand) - clip, VR_FlatReload_Storage(xHand)));
	t0 = qc::VR_ClipSizeIn (self, xHand) - clip;
	n = qbi::max_ (0.0f, qbi::min_ (t0, qc::VR_FlatReload_Storage (self, xHand)));
	// sysweap (B top 4): Immersive: taken out with the clip it was put away with (VR_FlatReload_CycleOut), not filled
	if (immersive)
	{
		n = qbi::min_ (n, kept ? *kept : 0.0f);
	}
	if (kept)
	{
		*kept = 0.0f;
	}
	// if(n > 0)
	if (n > 0.0f)
	{
		// VR_AmmoUtil_DelAmmoCountByAmmoId(self, WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)), n);
		t11 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		F (OFS_RETURN) = qc::WeaponIdToAmmoId (t11,
		                                       (self->weaponflags * (xHand != G->cVR_OffHand)) +
		                                           (self->weaponflags2 * (xHand == G->cVR_OffHand)));
		qc::VR_AmmoUtil_DelAmmoCountByAmmoId (self, F (OFS_RETURN), n);
		// VRSetEntWeaponClip(self, xHand, clip + n);
		qc::VRSetEntWeaponClip (self, xHand, clip + n);
	}
	// dprint(sprintf("flat reload: %s hand took weapon %g: clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
	// VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
	t11 = qc::VR_FlatReload_HandName (xHand).bits ();
	t20 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	t18 = qc::VRGetEntWeaponClip (self, xHand);
	t19 = qc::VR_ClipSizeIn (self, xHand);
	bi::dprint (
	    bi::sprintf (qstr::flat_reload_s_hand_took_weapon, t11, t20, t18, t19, qc::VR_FlatReload_Storage (self, xHand)));
	// };
}

// vr_flatreload.qc:945
void VR_FlatReload_AmmoSwitch (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_AmmoSwitch);
	const Ent self = game::self ();
	float t0, t8;
	// if(!VR_FlatPlay(self))
	t0 = qc::VR_FlatPlay (G->self);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(VR_FlatReload_Busy(self, xHand))
	t0 = qc::VR_FlatReload_Busy (G->self, xHand) != 0.0f;
	if (QI (t0))
	{
		// VR_FlatReload_Stop(xHand, FALSE);
		qc::VR_FlatReload_Stop (xHand, G->cVR_OffHand);
	}
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// self.vr_flatrl_unl1 = 0;
		self.set (&qfields::vr_flatrl_unl1, 0.0f);
		// else
		// self.vr_flatrl_unl0 = 0;
	}
	else
	{
		self.set (&qfields::vr_flatrl_unl0, 0.0f);
		// VRTryUnloadWeapon(self, xHand, VRGetEntWeapon(self, xHand), VRGetWeaponFlags(xHand));
	}
	t8 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	qc::VRTryUnloadWeapon (self,
	                       G->self,
	                       xHand,
	                       t8,
	                       (self->weaponflags * (xHand != G->cVR_OffHand)) +
	                           (self->weaponflags2 * (xHand == G->cVR_OffHand)));
	// VR_FlatReload_EjectNow(xHand, "the ammo changed");
	qc::VR_FlatReload_EjectNow (xHand, qstr::the_ammo_changed);
	// };
}

// vr_flatreload.qc:970
void VR_FlatReload_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_HandFrame);
	int prop;
	// entity prop = VR_PropFire_Held(self, xHand);
	prop = qc::VR_PropFire_Held (G->self, xHand).ofs ();
	// if(prop != world)
	if (prop != G->world.ofs ())
	{
		// VR_PropFire_Begin(prop, xHand);
		qc::VR_PropFire_Begin (game::self (), Ent (prop), xHand);
	}
	// VR_FlatReload_HandFrameOn(xHand);
	qc::VR_FlatReload_HandFrameOn (xHand);
	// if(prop != world)
	if (prop != G->world.ofs ())
	{
		// VR_PropFire_End(prop, xHand);
		qc::VR_PropFire_End (game::self (), Ent (prop), xHand);
	}
	// };
}

// vr_flatreload.qc:984
void VR_FlatReload_HandFrameOn (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_HandFrameOn);
	const Ent self = game::self ();
	float t1 = F (77524); // (read before written on a path: the VM's slot)
	float t12 = F (77535); // (read before written on a path: the VM's slot)
	float t17 = F (77540); // (read before written on a path: the VM's slot)
	float t22 = F (77545); // (read before written on a path: the VM's slot)
	float t27 = F (77550); // (read before written on a path: the VM's slot)
	float t30 = F (77553); // (read before written on a path: the VM's slot)
	float t32 = F (77555); // (read before written on a path: the VM's slot)
	float fbit, ubit, bbit, gshift, ternary, gcode, ternary_77507, ternary_77508, unl, ternary_77510, procOn,
	    ternary_77512, main_, at, ternary_77515, done, ternary_77519, f, closeAt, ternary_77522, t0, t4, t18, t37, t38,
	    t39, t41, t47, t48, t49, t50, t51, t52;
	int hg, inst, ternary_77517;
	// float fbit = VR_FlatReload_Bit(xHand);
	fbit = qc::VR_FlatReload_Bit (xHand);
	// if(VR_FlatReload_Unloadable(xHand) > 0 && VR_FlatReload_UnloadFits(xHand) <= 0)
	t0 = qc::VR_FlatReload_Unloadable (self, xHand) > 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_FlatReload_UnloadFits (self, xHand) <= 0.0f;
	}
	if (t0 && t1)
	{
		// self.vr_flatrl_full = self.vr_flatrl_full | fbit;
		t1 = QF (QCPP_ADDRESS (G->self, fld::vr_flatrl_full, 212437));
		QCPP_STOREP (QI (t1), QI ((float)((int)self->vr_flatrl_full | (int)fbit)));
		// else
		// self.vr_flatrl_full = self.vr_flatrl_full - (self.vr_flatrl_full & fbit);
	}
	else
	{
		t0 = self->vr_flatrl_full - (float)((int)self->vr_flatrl_full & (int)fbit);
		t1 = QF (QCPP_ADDRESS (G->self, fld::vr_flatrl_full, 212444));
		QCPP_STOREP (QI (t1), QI (t0));
		// float ubit = fbit * 16;
	}
	ubit = fbit * 16.0f;
	// if(VR_FlatReload_UnloadFits(xHand) > 0 && !VR_FlatReload_Busy(self, xHand))
	t0 = qc::VR_FlatReload_UnloadFits (self, xHand) > 0.0f;
	if (QI (t0))
	{
		t1 = !qc::VR_FlatReload_Busy (G->self, xHand);
	}
	if (t0 && t1)
	{
		// self.vr_flatrl_full = self.vr_flatrl_full | ubit;
		self.set (&qfields::vr_flatrl_full, (float)((int)self->vr_flatrl_full | (int)ubit));
		// else
		// self.vr_flatrl_full = self.vr_flatrl_full - (self.vr_flatrl_full & ubit);
	}
	else
	{
		t0 = self->vr_flatrl_full - (float)((int)self->vr_flatrl_full & (int)ubit);
		self.set (&qfields::vr_flatrl_full, t0);
		// float bbit = fbit * 4;
	}
	bbit = fbit * 4.0f;
	// if(!VRIsHandWeaponless(self, xHand) && !WeaponIdToHolsterable(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)))
	t4 = !(((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f);
	if (QI (t4))
	{
		t12 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		t17 = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
		t12 = !qc::WeaponIdToHolsterable (t12, t17);
	}
	if (t4 && t12)
	{
		// self.vr_flatrl_full = self.vr_flatrl_full | bbit;
		self.set (&qfields::vr_flatrl_full, (float)((int)self->vr_flatrl_full | (int)bbit));
		// else
		// self.vr_flatrl_full = self.vr_flatrl_full - (self.vr_flatrl_full & bbit);
	}
	else
	{
		t4 = self->vr_flatrl_full - (float)((int)self->vr_flatrl_full & (int)bbit);
		self.set (&qfields::vr_flatrl_full, t4);
		// float gshift = fbit == 1 ? 64 : 256;
	}
	if (fbit == 1.0f)
	{
		ternary = 64.0f;
	}
	else
	{
		ternary = 256.0f;
	}
	gshift = ternary;
	// float gcode = 0;
	gcode = 0.0f;
	// entity hg = VR_Carry_Held(self, xHand);
	hg = qc::VR_Carry_Held (G->self, xHand).ofs ();
	// if(hg != world && hg.vr_hgren)
	if ((hg != G->world.ofs ()) && E (hg)->vr_hgren)
	{
		// gcode = hg.vr_hgren_armed ? 3 : (hg.vr_hgren_multi ? 2 : 1);
		if (E (hg)->vr_hgren_armed != 0.0f)
		{
			ternary_77507 = 3.0f;
		}
		else
		{
			if (E (hg)->vr_hgren_multi != 0.0f)
			{
				ternary_77508 = 2.0f;
			}
			else
			{
				ternary_77508 = 1.0f;
			}
			ternary_77507 = ternary_77508;
		}
		gcode = ternary_77507;
	}
	// self.vr_flatrl_full = self.vr_flatrl_full - (self.vr_flatrl_full & (gshift * 3)) + gcode * gshift;
	t4 = self->vr_flatrl_full - (float)((int)self->vr_flatrl_full & (int)(gshift * 3.0f));
	t4 = t4 + (gcode * gshift);
	self.set (&qfields::vr_flatrl_full, t4);
	// if(VR_FlatPlay(self))
	t4 = qc::VR_FlatPlay (G->self) != 0.0f;
	if (QI (t4))
	{
		// VR_FlatReload_RvEjectFrame(xHand, FALSE);
		qc::VR_FlatReload_RvEjectFrame (xHand, G->cVR_OffHand);
		// VR_FlatReload_EjectFrame(xHand);
		qc::VR_FlatReload_EjectFrame (xHand);
	}
	// float unl = xHand == cVR_MainHand ? self.vr_flatrl_unl1 : self.vr_flatrl_unl0;
	if (xHand == G->TRUE_)
	{
		ternary_77510 = self->vr_flatrl_unl1;
	}
	else
	{
		ternary_77510 = self->vr_flatrl_unl0;
	}
	unl = ternary_77510;
	// if(unl && (VRGetEntWeapon(self, xHand) != unl || VRGetEntWeaponClip(self, xHand) > 0))
	if (unl != 0.0f)
	{
		t18 = self->weapon2 * (xHand == G->cVR_OffHand);
		t17 = ((self->weapon * (xHand != G->cVR_OffHand)) + t18) != unl || qc::VRGetEntWeaponClip (G->self, xHand) > 0.0f;
	}
	if (unl && t17)
	{
		// unl = 0;
		unl = 0.0f;
		// if(xHand == cVR_MainHand) { self.vr_flatrl_unl1 = 0; } else { self.vr_flatrl_unl0 = 0; }
		if (xHand == G->TRUE_)
		{
			self.set (&qfields::vr_flatrl_unl1, 0.0f);
		}
		else
		{
			self.set (&qfields::vr_flatrl_unl0, 0.0f);
			// if(xHand == cVR_MainHand)
		}
	}
	if (xHand == G->TRUE_)
	{
		// float procOn = VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_proc_reload);
		t17 = qc::VR_FlatPlay (G->self);
		if (t17 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flat_proc_reload);
		}
		procOn = t17 && F (OFS_RETURN);
		// self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & VR_FLATRL_PROC_ON) + (procOn ? VR_FLATRL_PROC_ON : 0);
		t17 = self->vr_flatrl - (float)((int)self->vr_flatrl & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		if (procOn != 0.0f)
		{
			ternary_77512 = G->QVR_VRBITS0_OFFHAND_RELOADING_;
		}
		else
		{
			ternary_77512 = 0.0f;
		}
		self.set (&qfields::vr_flatrl, t17 + ternary_77512);
	}
	// if(VR_FlatReload_ProcIn(self, xHand))
	t17 = qc::VR_FlatReload_ProcIn (G->self, xHand) != 0.0f;
	if (QI (t17))
	{
		// VR_FlatReload_ProcFrame(xHand);
		qc::VR_FlatReload_ProcFrame (xHand);
		// return;
		return;
	}
	// if(!VR_FlatReload_Busy(self, xHand))
	t17 = qc::VR_FlatReload_Busy (G->self, xHand);
	if (!QI (t17))
	{
		// if(cvar_hget(cvarh_vr_flat_autoreload) && !unl && !VRIsHandWeaponless(self, xHand) && VRGetEntWeaponClip(self, xHand) <= 0 &&
		t17 = qbi::cvar_hget (G->cvarh_vr_flat_autoreload);
		t17 = t17 && (!unl);
		if (QI (t17))
		{
			t22 = !(((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f);
		}
		t17 = (t17 && t22) && qc::VRGetEntWeaponClip (G->self, xHand) <= 0.0f;
		if (QI (t17))
		{
			// VR_FlatReload_Can(xHand))
			F (OFS_RETURN) = qc::VR_FlatReload_Can (self, xHand);
		}
		if (t17 && F (OFS_RETURN))
		{
			// VR_FlatReload_Begin(xHand, "auto: the clip is empty");
			qc::VR_FlatReload_Begin (xHand, qstr::auto_the_clip_is_empty);
		}
		// return;
		return;
	}
	// float main = xHand == cVR_MainHand;
	main_ = xHand == G->TRUE_;
	// float at = main ? self.vr_flatrl_at1 : self.vr_flatrl_at0;
	if (main_ != 0.0f)
	{
		ternary_77515 = self->vr_flatrl_at1;
	}
	else
	{
		ternary_77515 = self->vr_flatrl_at0;
	}
	at = ternary_77515;
	// entity inst = main ? self.vr_flatrl_inst1 : self.vr_flatrl_inst0;
	if (main_ != 0.0f)
	{
		ternary_77517 = self->vr_flatrl_inst1.ofs ();
	}
	else
	{
		ternary_77517 = self->vr_flatrl_inst0.ofs ();
	}
	inst = ternary_77517;
	// if(!VR_FlatPlay(self) || self.health <= 0 || VRIsHandWeaponless(self, xHand) || VRGetEntWeaponInst(self, xHand) != inst ||
	t17 = !qc::VR_FlatPlay (G->self) || self->health <= 0.0f;
	if (!QI (t17))
	{
		t27 = xHand == G->cVR_OffHand;
		t30 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * t27)) == 0.0f;
	}
	t17 = (t17 || t30) || qc::VRGetEntWeaponInst (G->self, xHand).ofs () != inst;
	if (!QI (t17))
	{
		// (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_FOREGRIP_CARRIED))
		t32 = (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) +
		                    (self->weaponflags2 * (xHand == G->cVR_OffHand))) &
		              (int)G->VR_ATT_DAGGER_);
	}
	if (t17 || t32)
	{
		// VR_FlatReload_Stop(xHand, FALSE);
		qc::VR_FlatReload_Stop (xHand, G->cVR_OffHand);
		// VR_FlatReload_HandName(xHand), time - at, VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand),
		I (OFS_RETURN) = qc::VR_FlatReload_HandName (xHand).id ();
		t17 = G->time - at;
		t32 = F (OFS_RETURN);
		t39 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		// VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
		t37 = qc::VRGetEntWeaponClip (G->self, xHand);
		t38 = qc::VR_ClipSizeIn (G->self, xHand);
		F (OFS_RETURN) = qc::VR_FlatReload_Storage (self, xHand);
		bi::dprint (bi::sprintf (qstr::flat_reload_s_hand_cancelled_the, t32, t17, t39, t37, t38, F (OFS_RETURN)));
		// return;
		return;
	}
	// float done = main ? self.vr_flatrl_done1 : self.vr_flatrl_done0;
	if (main_ != 0.0f)
	{
		ternary_77519 = self->vr_flatrl_done1;
	}
	else
	{
		ternary_77519 = self->vr_flatrl_done0;
	}
	done = ternary_77519;
	// if(!done && time >= at + VR_FlatReload_DownTime() - 0.001)
	t17 = !done;
	if (QI (t17))
	{
		t32 = at + qc::VR_FlatReload_DownTime ();
		t32 = G->time >= (t32 - 0.00100000005f);
	}
	if (t17 && t32)
	{
		// VR_FlatReload_EjectNow(xHand, "fired empty, reloading");
		qc::VR_FlatReload_EjectNow (xHand, qstr::fired_empty_reloading);
		// VR_FlatReload_RvEjectFrame(xHand, TRUE);
		qc::VR_FlatReload_RvEjectFrame (xHand, G->TRUE_);
		// vr_flatreload_go = TRUE;
		G->vr_flatreload_go = G->TRUE_;
		// VRTryReloadWeapon(self, xHand, VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand));
		t41 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		qc::VRTryReloadWeapon (G->self,
		                       xHand,
		                       t41,
		                       (self->weaponflags * (xHand != G->cVR_OffHand)) +
		                           (self->weaponflags2 * (xHand == G->cVR_OffHand)));
		// vr_flatreload_go = FALSE;
		G->vr_flatreload_go = G->cVR_OffHand;
		// float f = VRGetEntWeaponFlags(self, xHand);
		f = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
		// if((f & QVR_WPNFLAG_NOMAG) && VRGetEntWeaponClip(self, xHand) > 0)
		t47 = (float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		t48 = t47 != 0.0f;
		if (QI (t48))
		{
			t48 = qc::VRGetEntWeaponClip (G->self, xHand) > 0.0f;
		}
		if (t47 && t48)
		{
			// VR_Reload_MagOutRelease(self, xHand, "flat-screen play: the reload"); // (the nail pistol's, still sliding out)
			qc::VR_Reload_MagOutRelease (G->self, xHand, qstr::flat_screen_play_the_reload);
			// VRSetEntWeaponFlags(self, xHand, f - QVR_WPNFLAG_NOMAG);
			qc::VRSetEntWeaponFlags (G->self, xHand, f - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// VR_Reload_Sound(self, VRGetGunChannel(xHand), "vr/reload_mag_in.wav", 1);
			qc::VR_Reload_Sound (G->self,
			                     (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
			                     qstr::vr_reload_mag_in_wav,
			                     1.0f);
			// dprint(sprintf("flat reload: %s hand: a new magazine seated (clip %g)\n", VR_FlatReload_HandName(xHand),
			// VRGetEntWeaponClip(self, xHand)));
			t49 = qc::VR_FlatReload_HandName (xHand).bits ();
			F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, xHand);
			bi::dprint (bi::sprintf (qstr::flat_reload_s_hand_a_new, t49, F (OFS_RETURN)));
		}
		// if(main)
		if (main_ != 0.0f)
		{
			// self.vr_flatrl_done1 = TRUE;
			self.set (&qfields::vr_flatrl_done1, G->TRUE_);
			// else
			// self.vr_flatrl_done0 = TRUE;
		}
		else
		{
			self.set (&qfields::vr_flatrl_done0, G->TRUE_);
			// dprint(sprintf("flat reload: %s hand at the hip (%.2f s): clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
		}
		I (OFS_RETURN) = qc::VR_FlatReload_HandName (xHand).id ();
		// time - at, VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
		t49 = G->time - at;
		t50 = F (OFS_RETURN);
		t51 = qc::VRGetEntWeaponClip (G->self, xHand);
		t52 = qc::VR_ClipSizeIn (G->self, xHand);
		F (OFS_RETURN) = qc::VR_FlatReload_Storage (self, xHand);
		bi::dprint (bi::sprintf (qstr::flat_reload_s_hand_at_the, t50, t49, t51, t52, F (OFS_RETURN)));
	}
	// float closeAt = min(max(0, cvar_hget(cvarh_vr_flat_reload_close_delay)), VR_FlatReload_HoldTime() + VR_FlatReload_UpTime() * 0.5);
	t49 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_reload_close_delay));
	t50 = qc::VR_FlatReload_HoldTime ();
	t51 = qc::VR_FlatReload_UpTime () * 0.5f;
	closeAt = qbi::min_ (t49, t50 + t51);
	// if((main ? self.vr_flatrl_done1 : self.vr_flatrl_done0) && time >= at + VR_FlatReload_DownTime() + closeAt - 0.001)
	if (main_ != 0.0f)
	{
		ternary_77522 = self->vr_flatrl_done1;
	}
	else
	{
		ternary_77522 = self->vr_flatrl_done0;
	}
	t49 = ternary_77522 != 0.0f;
	if (QI (t49))
	{
		t49 = at + qc::VR_FlatReload_DownTime ();
		t49 = G->time >= ((t49 + closeAt) - 0.00100000005f);
	}
	if (ternary_77522 && t49)
	{
		// VR_FlatReload_Shut(xHand, "the reload");
		qc::VR_FlatReload_Shut (xHand, qstr::the_reload);
	}
	// if(time >= at + VR_FlatReload_DownTime() + VR_FlatReload_HoldTime() + VR_FlatReload_UpTime() - 0.001)
	t49 = at + qc::VR_FlatReload_DownTime ();
	t49 = t49 + qc::VR_FlatReload_HoldTime ();
	t49 = t49 + qc::VR_FlatReload_UpTime ();
	if (G->time >= (t49 - 0.00100000005f))
	{
		// VR_FlatReload_Stop(xHand, TRUE);
		qc::VR_FlatReload_Stop (xHand, G->TRUE_);
		// dprint(sprintf("flat reload: %s hand done (%.2f s): clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand), time - at,
		I (OFS_RETURN) = qc::VR_FlatReload_HandName (xHand).id ();
		t49 = G->time - at;
		// VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
		t50 = F (OFS_RETURN);
		t51 = qc::VRGetEntWeaponClip (G->self, xHand);
		t52 = qc::VR_ClipSizeIn (G->self, xHand);
		F (OFS_RETURN) = qc::VR_FlatReload_Storage (self, xHand);
		bi::dprint (bi::sprintf (qstr::flat_reload_s_hand_done_2f, t50, t49, t51, t52, F (OFS_RETURN)));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FlatReload_Bit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_Bit (F (OFS_PARM0));
}
void VR_FlatReload_HandName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FlatReload_HandName (F (OFS_PARM0)).id ();
}
void VR_FlatReload_NewGameCycles ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_NewGameCycles (game::self ());
}
void VR_FlatReload_Busy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_Busy (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_FlatReload_DownTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_DownTime ();
}
void VR_FlatReload_HoldTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_HoldTime ();
}
void VR_FlatReload_UpTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_UpTime ();
}
void VR_FlatReload_Storage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_Storage (game::self (), F (OFS_PARM0));
}
void VR_FlatReload_Can ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_Can (game::self (), F (OFS_PARM0));
}
void VR_FlatReload_SsgBreaks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_SsgBreaks (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_FlatReload_MagEjects ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_MagEjects (game::self (), F (OFS_PARM0));
}
void VR_FlatReload_RevolverOpens ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_RevolverOpens (game::self (), F (OFS_PARM0));
}
void VR_FlatReload_EjectWanted ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_EjectWanted (game::self (), F (OFS_PARM0));
}
void VR_FlatReload_SetDue ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_SetDue (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatReload_RvOpen ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_RvOpen (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FlatReload_RvEjectFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_RvEjectFrame (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatReload_EjectNow ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_EjectNow (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FlatReload_EjectFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_EjectFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatReload_Shut ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_Shut (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FlatReload_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_Start (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FlatReload_Stop ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_Stop (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatReload_ProcBit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_ProcBit (F (OFS_PARM0));
}
void VR_FlatReload_ProcIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_ProcIn (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_FlatReload_ProcHolds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_ProcHolds (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_FlatReload_ProcKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_ProcKind (game::self (), F (OFS_PARM0));
}
void VR_FlatReload_ProcWanted ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_ProcWanted (game::self (), F (OFS_PARM0));
}
void VR_FlatReload_ProcPutBack ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_ProcPutBack (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FlatReload_ProcStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_ProcStart (game::self (), F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FlatReload_ProcStop ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_ProcStop (F (OFS_PARM0), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_FlatReload_ProcCancelAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_ProcCancelAll (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FlatReload_ProcEjectHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_ProcEjectHand (F (OFS_PARM0), Str (I (OFS_PARM1)));
}
void VR_FlatReload_ProcTake ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_ProcTake ();
	QCPP_DONEG ();
}
void VR_FlatReload_ProcGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_ProcGun (game::self ());
}
void VR_FlatReload_ProcEject ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_ProcEject ();
	QCPP_DONEG ();
}
void VR_FlatReload_ProcOpen ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_ProcOpen ();
	QCPP_DONEG ();
}
void VR_FlatReload_ProcCloseHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_ProcCloseHand (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FlatReload_ProcClose ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_ProcClose ();
	QCPP_DONEG ();
}
void VR_FlatReload_CloseDueFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_CloseDueFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatReload_ProcFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_ProcFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatReload_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_Begin (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FlatReload_Key ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_Key ();
	QCPP_DONEG ();
}
void VR_FlatReload_CycleOut ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_CycleOut (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_FlatReload_Unloadable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_Unloadable (game::self (), F (OFS_PARM0));
}
void VR_FlatReload_UnloadFits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_UnloadFits (game::self (), F (OFS_PARM0));
}
void VR_FlatReload_ClipBack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatReload_ClipBack (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_FlatReload_CycleIn ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_CycleIn (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatReload_AmmoSwitch ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_AmmoSwitch (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatReload_HandFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_HandFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatReload_HandFrameOn ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatReload_HandFrameOn (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
