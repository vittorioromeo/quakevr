// vr_flatreload.cpp -- the game code of QuakeC's vr_flatreload.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int strcat = 9630;
constexpr int strstrofs = 9680;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_flatreload.qc:77
float VR_FlatReload_Bit (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Bit, 2);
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
int VR_FlatReload_HandName (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_HandName, 2);
	int ternary;
	// return xHand == cVR_MainHand ? "main" : "off";
	if (xHand == G->TRUE_)
	{
		ternary = QSTR(53500, "main");
		return ternary;
	}
	ternary = QSTR(53501, "off");
	return ternary;
}

// vr_flatreload.qc:95
float VR_FlatReload_NewGameCycles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_NewGameCycles, 2);
	const Ent self = game::self ();
	float t0;
	// if(cvar_hget(cvarh_vr_flat_holsters) != 0)
	t0 = qbi::cvar_hget(G->cvarh_vr_flat_holsters) != 0.0f;
	if (QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.classname == "player" && VR_FlatPlay(self))
	if (QCPP_SEQ(self->classname, QSTR(53483, "player")) && qc::VR_FlatPlay(G->self.ofs ()))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return !deathmatch && !coop && cvar_hget(cvarh_vr_flatplay);
	t0 = (!G->deathmatch) && (!G->coop);
	if (QI(t0))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flatplay);
	}
	return t0 && F(OFS_RETURN);
}

// vr_flatreload.qc:108
float VR_FlatReload_Busy (int p, float xHand)
{
	const FnFrame frame (fnum::VR_FlatReload_Busy, 3);
	float t0;
	// return (p.vr_flatrl & VR_FlatReload_Bit(xHand)) != 0;
	t0 = E(p)->vr_flatrl;
	t0 = (float)((int)t0 & (int)qc::VR_FlatReload_Bit(xHand));
	return t0 != 0.0f;
}

// vr_flatreload.qc:112
float VR_FlatReload_DownTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_DownTime, 2);
	// float() VR_FlatReload_DownTime = { return max(0.05, cvar_hget(cvarh_vr_flat_reload_down)); };
	F(OFS_PARM0) = G->cvarh_vr_flat_reload_down;
	QCPP_BUILTIN(210147, 1, 241); // cvar_hget
	F(OFS_PARM0) = 0.0500000007f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(210150, 2, 58); // max
	return F(OFS_RETURN);
}

// vr_flatreload.qc:113
float VR_FlatReload_HoldTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_HoldTime, 2);
	// float() VR_FlatReload_HoldTime = { return max(0, cvar_hget(cvarh_vr_flat_reload_hold)); };
	F(OFS_PARM0) = G->cvarh_vr_flat_reload_hold;
	QCPP_BUILTIN(210153, 1, 241); // cvar_hget
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(210156, 2, 58); // max
	return F(OFS_RETURN);
}

// vr_flatreload.qc:114
float VR_FlatReload_UpTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_UpTime, 2);
	// float() VR_FlatReload_UpTime = { return max(0.05, cvar_hget(cvarh_vr_flat_reload_up)); };
	F(OFS_PARM0) = G->cvarh_vr_flat_reload_up;
	QCPP_BUILTIN(210159, 1, 241); // cvar_hget
	F(OFS_PARM0) = 0.0500000007f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(210162, 2, 58); // max
	return F(OFS_RETURN);
}

// vr_flatreload.qc:120
float VR_FlatReload_Storage (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Storage, 10);
	const Ent self = game::self ();
	float aid, ternary, t13;
	// if(VRIsHandWeaponless(self, xHand)) { return 0; }
	if ((((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f) != 0.0f)
	{
		return 0.0f;
	}
	// float aid = WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand));
	t13 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	aid = qc::WeaponIdToAmmoId(t13, (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand)));
	// return aid == AID_NONE ? 0 : VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid);
	if (aid == G->cVR_OffHand)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid);
	return ternary;
}

// vr_flatreload.qc:129
float VR_FlatReload_Can (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Can, 2);
	const Ent self = game::self ();
	float t1 = F(77503); // (read before written on a path: the VM's slot)
	float w, f, t0, t13, t14;
	// if(!VR_FlatPlay(self) || !self.ishuman || self.health <= 0 || VRIsHandWeaponless(self, xHand))
	t0 = !qc::VR_FlatPlay(G->self.ofs ());
	if (!QI(t0))
	{
		t1 = !self->ishuman;
	}
	if (((t0 || t1) || self->health <= 0.0f) || ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f)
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
	t13 = qc::VRIsWeaponReloadingEnabledFor(G->self.ofs (), xHand);
	t14 = t13 != 0.0f;
	if (QI(t14))
	{
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
		t14 = F(OFS_RETURN);
		t14 = t14 < qc::VR_ClipSizeIn(G->self.ofs (), xHand);
	}
	t13 = t13 && t14;
	if (QI(t13))
	{
		// PlayerHasAmmoForWeapon(self, w, f);
		F(OFS_RETURN) = qc::PlayerHasAmmoForWeapon(G->self.ofs (), w, f);
	}
	return t13 && F(OFS_RETURN);
}

// vr_flatreload.qc:148
float VR_FlatReload_SsgBreaks (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_SsgBreaks, 2);
	float t5 = F(81810); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_FlatPlay(p) && cvar_hget(cvarh_vr_flat_ssg_break) && VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN &&
	t0 = qc::VR_FlatPlay(p);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_ssg_break);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		t5 = ((E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand))) == 5.0f;
	}
	t0 = t0 && t5;
	if (QI(t0))
	{
		// !AD_WidowmakerIn(p, xHand) && VRIsWeaponReloadingEnabledFor(p, xHand);
		t5 = !qc::AD_WidowmakerIn(p, xHand);
	}
	t0 = t0 && t5;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabledFor(p, xHand);
	}
	return t0 && F(OFS_RETURN);
}

// vr_flatreload.qc:155
float VR_FlatReload_MagEjects (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_MagEjects, 2);
	const Ent self = game::self ();
	float t9 = F(81818); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_mag_eject) && VR_Reload_UsesMag(VRGetEntWeapon(self, xHand)) &&
	t0 = qc::VR_FlatPlay(G->self.ofs ());
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_mag_eject);
	}
	t0 = (t0 && F(OFS_RETURN)) && qc::VR_Reload_UsesMag((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand)));
	if (QI(t0))
	{
		// !(VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_FOREGRIP_CARRIED) && VRIsWeaponReloadingEnabledFor(self, xHand);
		t9 = !(float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->VR_ATT_DAGGER_);
	}
	t0 = t0 && t9;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabledFor(G->self.ofs (), xHand);
	}
	return t0 && F(OFS_RETURN);
}

// vr_flatreload.qc:162
float VR_FlatReload_RevolverOpens (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_RevolverOpens, 2);
	const Ent self = game::self ();
	float t5 = F(81822); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_revolver_eject) && VRGetEntWeapon(self, xHand) == WID_REVOLVER &&
	t0 = qc::VR_FlatPlay(G->self.ofs ());
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_revolver_eject);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		t5 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 31.0f;
	}
	t0 = t0 && t5;
	if (QI(t0))
	{
		// VRGetEntWeaponInst(self, xHand) != world && VRIsWeaponReloadingEnabledFor(self, xHand);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		t5 = I(OFS_RETURN) != G->world.ofs ();
	}
	t0 = t0 && t5;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabledFor(G->self.ofs (), xHand);
	}
	return t0 && F(OFS_RETURN);
}

// vr_flatreload.qc:170
float VR_FlatReload_EjectWanted (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_EjectWanted, 10);
	const Ent self = game::self ();
	float f, t4, t7, t9, t10;
	int r;
	// if(VRIsHandWeaponless(self, xHand) || VRGetEntWeaponClip(self, xHand) > 0)
	t7 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	t4 = t7 != 0.0f;
	if (!QI(t4))
	{
		t4 = qc::VRGetEntWeaponClip(G->self.ofs (), xHand) > 0.0f;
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
	t9 = qc::VR_FlatReload_SsgBreaks(G->self.ofs (), xHand) != 0.0f;
	if (QI(t9))
	{
		// return !(f & QVR_WPNFLAG_SSG_OPEN) && VR_Reload_SsgSpentOf(f) > 0;
		t9 = !(float)((int)f & (int)G->FL_MONSTER_);
		if (QI(t9))
		{
			t10 = qc::VR_Reload_SsgSpentOf(f) > 0.0f;
		}
		return t9 && t10;
	}
	// if(VR_FlatReload_RevolverOpens(xHand))
	t9 = qc::VR_FlatReload_RevolverOpens(xHand) != 0.0f;
	if (QI(t9))
	{
		// entity r = VRGetEntWeaponInst(self, xHand);
		r = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		// return !VR_Revolver_IsOut(r) && VR_Revolver_Count(r, 2) > 0;
		t9 = !qc::VR_Revolver_IsOut(r);
		if (QI(t9))
		{
			t10 = qc::VR_Revolver_Count(r, 2.0f) > 0.0f;
		}
		return t9 && t10;
	}
	// return VR_FlatReload_MagEjects(xHand) && !(f & QVR_WPNFLAG_NOMAG) && !(self.vr_mag_out & VR_FlatReload_Bit(xHand));
	t9 = qc::VR_FlatReload_MagEjects(xHand);
	t10 = t9 != 0.0f;
	if (QI(t10))
	{
		t10 = !(float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	t9 = t9 && t10;
	if (QI(t9))
	{
		t10 = self->vr_mag_out;
		t10 = (float)((int)t10 & (int)qc::VR_FlatReload_Bit(xHand));
		t10 = !t10;
	}
	return t9 && t10;
}

// vr_flatreload.qc:189
void VR_FlatReload_SetDue (float xHand, float xDue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_SetDue, 2);
	const Ent self = game::self ();
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// self.vr_flatrl_due1 = xDue;
		self.set (&qfields::vr_flatrl_due1, xDue);
		// self.vr_flatrl_duei1 = VRGetEntWeaponInst(self, xHand);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		self.set (&qfields::vr_flatrl_duei1, Ent (I(OFS_RETURN)));
		// };
		return;
	}
	// self.vr_flatrl_due0 = xDue;
	self.set (&qfields::vr_flatrl_due0, xDue);
	// self.vr_flatrl_duei0 = VRGetEntWeaponInst(self, xHand);
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
	self.set (&qfields::vr_flatrl_duei0, Ent (I(OFS_RETURN)));
	// };
}

// vr_flatreload.qc:205
void VR_FlatReload_RvOpen (float xHand, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_RvOpen, 3);
	const Ent self = game::self ();
	float at, t0;
	int r;
	// entity r = VRGetEntWeaponInst(self, xHand);
	r = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
	// VR_Revolver_Open(xHand, r, xHow);
	qc::VR_Revolver_Open(xHand, r, xHow);
	// float at = time + VR_FLATRL_RV_SWING_TIME + max(0, cvar_hget(cvarh_vr_flat_revolver_eject_delay));
	t0 = G->time + G->VR_FLATRL_RV_SWING_TIME_;
	at = t0 + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_revolver_eject_delay));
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
	const FnFrame frame (fnum::VR_FlatReload_RvEjectFrame, 3);
	const Ent self = game::self ();
	float t1 = F(81831); // (read before written on a path: the VM's slot)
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
	if (!QI(t0))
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
	if (!QI(t0))
	{
		t1 = qc::VRGetEntWeaponInst(G->self.ofs (), xHand) != r;
	}
	if ((t0 || t1) || !qc::VR_Revolver_IsOut(r))
	{
		// return;
		return;
	}
	// vr_rv_keep_live = TRUE;
	G->vr_rv_keep_live = G->TRUE_;
	// VR_Revolver_Eject(xHand, r, "flat-screen play: swung out", '0 0 0');
	qc::VR_Revolver_Eject(xHand, r, QSTR(57284, "flat-screen play: swung out"), glm::vec3(0.0f, 0.0f, 0.0f));
	// vr_rv_keep_live = FALSE;
	G->vr_rv_keep_live = G->cVR_OffHand;
	// dprint(sprintf("flat reload: %s hand: the revolver's shells out %.3f s after it swung out\n", VR_FlatReload_HandName(xHand),
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
	// since));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57285, "flat reload: %s hand: the revolver's shells out %.3f s after..."), F(OFS_RETURN), since));
	// };
}

// vr_flatreload.qc:256
void VR_FlatReload_EjectNow (float xHand, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_EjectNow, 3);
	const Ent self = game::self ();
	float t8, t9;
	int how;
	// VR_FlatReload_SetDue(xHand, 0);
	qc::VR_FlatReload_SetDue(xHand, 0.0f);
	// if(!VR_FlatReload_EjectWanted(xHand))
	t8 = qc::VR_FlatReload_EjectWanted(xHand);
	if (!QI(t8))
	{
		// return;
		return;
	}
	// string how = strcat("flat-screen play: ", xWhy);
	how = QBUILTINI(qb::strcat, QSTR(57286, "flat-screen play: "), xWhy);
	// if(VR_FlatReload_SsgBreaks(self, xHand))
	t8 = qc::VR_FlatReload_SsgBreaks(G->self.ofs (), xHand) != 0.0f;
	if (QI(t8))
	{
		// vr_ssg_eject_after_open = TRUE; // (its shells out once it is drawn fully open: vr_flat_ssg_eject_delay)
		G->vr_ssg_eject_after_open = G->TRUE_;
		// VR_Reload_SsgBreak(self, xHand, how);
		qc::VR_Reload_SsgBreak(G->self.ofs (), xHand, how);
		// vr_ssg_eject_after_open = FALSE;
		G->vr_ssg_eject_after_open = G->cVR_OffHand;
		// else if(VR_FlatReload_RevolverOpens(xHand))
	}
	else
	{
		t8 = qc::VR_FlatReload_RevolverOpens(xHand) != 0.0f;
		if (QI(t8))
		{
			// VR_FlatReload_RvOpen(xHand, how);
			qc::VR_FlatReload_RvOpen(xHand, how);
			// else
			// VR_Reload_EjectOut(self, xHand, max(0, cvar_hget(cvarh_vr_flat_mag_eject_speed)), how);
		}
		else
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_mag_eject_speed);
			F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
			qc::VR_Reload_EjectOut(G->self.ofs (), xHand, F(OFS_RETURN), how);
			// dprint(sprintf("flat reload: %s hand: %s (weapon %g, flags %g)\n", VR_FlatReload_HandName(xHand), how,
		}
	}
	// VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)));
	t8 = QF(qc::VR_FlatReload_HandName(xHand));
	t9 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57287, "flat reload: %s hand: %s (weapon %g, flags %g)\n"), t8, how, t9, (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))));
	// };
}

// vr_flatreload.qc:287
void VR_FlatReload_EjectFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_EjectFrame, 2);
	const Ent self = game::self ();
	float t1 = F(77508); // (read before written on a path: the VM's slot)
	float t9 = F(77516); // (read before written on a path: the VM's slot)
	float main_, due, ternary, f, wait, t0, t4, t5, t13;
	int dueInst, ternary_77504;
	// VR_FlatReload_CloseDueFrame(xHand);
	qc::VR_FlatReload_CloseDueFrame(xHand);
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
	if (!QI(t0))
	{
		t1 = !qc::VR_FlatReload_EjectWanted(xHand);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = due != 0.0f;
		if (QI(t1))
		{
			t1 = dueInst != qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		}
		t1 = due && t1;
	}
	if (t0 || t1)
	{
		// if(due)
		if (due != 0.0f)
		{
			// VR_FlatReload_SetDue(xHand, 0);
			qc::VR_FlatReload_SetDue(xHand, 0.0f);
		}
		// float f = VRGetEntWeaponFlags(self, xHand);
		t5 = self->weaponflags2 * (xHand == G->cVR_OffHand);
		f = (self->weaponflags * (xHand != G->cVR_OffHand)) + t5;
		// if(self.health > 0 && !VR_FlatReload_Busy(self, xHand) && !VRIsHandWeaponless(self, xHand) &&
		t4 = self->health > 0.0f && !qc::VR_FlatReload_Busy(G->self.ofs (), xHand);
		if (QI(t4))
		{
			t9 = !(((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f);
		}
		t4 = t4 && t9;
		if (QI(t4))
		{
			// VRGetEntWeaponClip(self, xHand) > 0 && !VR_FlatReload_ProcIn(self, xHand) && self.vr_fprl_closeh != xHand + 1)
			t9 = qc::VRGetEntWeaponClip(G->self.ofs (), xHand) > 0.0f;
		}
		t4 = t4 && t9;
		if (QI(t4))
		{
			t9 = !qc::VR_FlatReload_ProcIn(G->self.ofs (), xHand);
		}
		t4 = t4 && t9;
		if (QI(t4))
		{
			t9 = self->vr_fprl_closeh != (xHand + 1.0f);
		}
		if (t4 && t9)
		{
			// if((f & QVR_WPNFLAG_NOMAG) && VR_FlatReload_MagEjects(xHand) && !(self.vr_mag_out & VR_FlatReload_Bit(xHand)))
			t4 = (float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			t9 = t4 != 0.0f;
			if (QI(t9))
			{
				F(OFS_RETURN) = qc::VR_FlatReload_MagEjects(xHand);
			}
			t4 = t4 && F(OFS_RETURN);
			if (QI(t4))
			{
				t9 = self->vr_mag_out;
				t9 = (float)((int)t9 & (int)qc::VR_FlatReload_Bit(xHand));
				t9 = !t9;
			}
			if (t4 && t9)
			{
				// VRSetEntWeaponFlags(self, xHand, f - QVR_WPNFLAG_NOMAG);
				qc::VRSetEntWeaponFlags(G->self.ofs (), xHand, f - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			}
			// if((f & QVR_WPNFLAG_SSG_OPEN) && VR_FlatReload_SsgBreaks(self, xHand))
			t4 = (float)((int)f & (int)G->FL_MONSTER_);
			if (t4 != 0.0f)
			{
				F(OFS_RETURN) = qc::VR_FlatReload_SsgBreaks(G->self.ofs (), xHand);
			}
			if (t4 && F(OFS_RETURN))
			{
				// VRSetEntWeaponFlags(self, xHand, VRGetEntWeaponFlags(self, xHand) - QVR_WPNFLAG_SSG_OPEN);
				qc::VRSetEntWeaponFlags(G->self.ofs (), xHand, ((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) - G->FL_MONSTER_);
			}
			// if(VR_FlatReload_RevolverOpens(xHand) && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand)))
			t13 = qc::VR_FlatReload_RevolverOpens(xHand);
			if (t13 != 0.0f)
			{
				F(OFS_RETURN) = qc::VR_Revolver_IsOut(QI(QF(qc::VRGetEntWeaponInst(G->self.ofs (), xHand))));
			}
			if (t13 && F(OFS_RETURN))
			{
				// VR_Revolver_Home(VRGetEntWeaponInst(self, xHand));
				qc::VR_Revolver_Home(QI(QF(qc::VRGetEntWeaponInst(G->self.ofs (), xHand))));
			}
			// return;
		}
		return;
	}
	// if(!due)
	if (!QI(due))
	{
		// float wait = cvar_hget(cvarh_vr_flat_mag_eject_delay);
		wait = qbi::cvar_hget(G->cvarh_vr_flat_mag_eject_delay);
		// if(VR_FlatReload_SsgBreaks(self, xHand))
		t13 = qc::VR_FlatReload_SsgBreaks(G->self.ofs (), xHand) != 0.0f;
		if (QI(t13))
		{
			// wait = cvar_hget(cvarh_vr_flat_ssg_break_delay);
			wait = qbi::cvar_hget(G->cvarh_vr_flat_ssg_break_delay);
			// else if(VR_FlatReload_RevolverOpens(xHand))
		}
		else
		{
			t13 = qc::VR_FlatReload_RevolverOpens(xHand) != 0.0f;
			if (QI(t13))
			{
				// wait = cvar_hget(cvarh_vr_flat_revolver_open_delay);
				wait = qbi::cvar_hget(G->cvarh_vr_flat_revolver_open_delay);
			}
			// due = time + max(0, wait);
		}
		due = G->time + qbi::max_(0.0f, wait);
		// VR_FlatReload_SetDue(xHand, due);
		qc::VR_FlatReload_SetDue(xHand, due);
	}
	// if(time >= due - 0.001)
	if (G->time >= (due - 0.00100000005f))
	{
		// VR_FlatReload_EjectNow(xHand, "fired empty");
		qc::VR_FlatReload_EjectNow(xHand, QSTR(57288, "fired empty"));
	}
	// };
}

// vr_flatreload.qc:340
void VR_FlatReload_Shut (float xHand, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Shut, 3);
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
	if (!QI(ternary))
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
	how = QBUILTINI(qb::strcat, QSTR(57286, "flat-screen play: "), xWhy);
	// float w = VRGetEntWeapon(self, xHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// if(w == WID_SUPER_SHOTGUN && (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_SSG_OPEN))
	if (w == 5.0f && (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->FL_MONSTER_))
	{
		// VR_Reload_SsgClose(self, xHand, how);
		qc::VR_Reload_SsgClose(G->self.ofs (), xHand, how);
		// };
		return;
	}
	// else if(w == WID_REVOLVER && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand))) // (out for this trip)
	if (w == 31.0f && qc::VR_Revolver_IsOut(QI(QF(qc::VRGetEntWeaponInst(G->self.ofs (), xHand)))))
	{
		// VR_Revolver_Close(xHand, VRGetEntWeaponInst(self, xHand), how);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		qc::VR_Revolver_Close(xHand, QI(F(OFS_RETURN)), how);
	}
	// };
}

// vr_flatreload.qc:367
void VR_FlatReload_Start (float xHand, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Start, 3);
	const Ent self = game::self ();
	[[maybe_unused]] float w;
	float shut, t0, t4, t9, t10, t11;
	int r, t1;
	// self.vr_flatrl = self.vr_flatrl | VR_FlatReload_Bit(xHand);
	t0 = self->vr_flatrl;
	t0 = (float)((int)t0 | (int)qc::VR_FlatReload_Bit(xHand));
	t1 = QCPP_ADDRESS(G->self, fld::vr_flatrl, 210850);
	QCPP_STOREP(t1, QI(t0));
	// if(vr_fire_prop != world || VR_PropFire_Held(self, xHand) != world) // (R brackets its start: vr_fire_prop the stuck gun)
	t0 = G->vr_fire_prop != G->world;
	if (!QI(t0))
	{
		I(OFS_RETURN) = qc::VR_PropFire_Held(G->self.ofs (), xHand);
		t1 = QI(I(OFS_RETURN) != G->world.ofs ());
	}
	if (t0 || QF(t1))
	{
		// self.vr_flatrl = self.vr_flatrl | (VR_FlatReload_Bit(xHand) * 4); // (stuck: the hand stays on it, the same times)
		t0 = self->vr_flatrl;
		t1 = QI(qc::VR_FlatReload_Bit(xHand) * 4.0f);
		t0 = (float)((int)t0 | (int)QF(t1));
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
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		self.set (&qfields::vr_flatrl_inst1, Ent (I(OFS_RETURN)));
		// else
		// self.vr_flatrl_at0 = time;
	}
	else
	{
		self.set (&qfields::vr_flatrl_at0, G->time);
		// self.vr_flatrl_done0 = FALSE;
		self.set (&qfields::vr_flatrl_done0, 0.0f);
		// self.vr_flatrl_inst0 = VRGetEntWeaponInst(self, xHand);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		self.set (&qfields::vr_flatrl_inst0, Ent (I(OFS_RETURN)));
		// float shut = FALSE;
	}
	shut = 0.0f;
	// float w = VRGetEntWeapon(self, xHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// if(VR_FlatReload_SsgBreaks(self, xHand))
	t4 = qc::VR_FlatReload_SsgBreaks(G->self.ofs (), xHand) != 0.0f;
	if (QI(t4))
	{
		// shut = TRUE; // (VR_FlatReload_Shut: if it is open by then)
		shut = G->TRUE_;
		// else if(VR_FlatReload_RevolverOpens(xHand))
	}
	else
	{
		t4 = qc::VR_FlatReload_RevolverOpens(xHand) != 0.0f;
		if (QI(t4))
		{
			// entity r = VRGetEntWeaponInst(self, xHand);
			r = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
			// if(!VR_Revolver_IsOut(r))
			t4 = qc::VR_Revolver_IsOut(r);
			if (!QI(t4))
			{
				// VR_FlatReload_RvOpen(xHand, "flat-screen play: the reload");
				qc::VR_FlatReload_RvOpen(xHand, QSTR(57289, "flat-screen play: the reload"));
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
	t4 = QF(qc::VR_FlatReload_HandName(xHand));
	t11 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	t9 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), xHand);
	t10 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57290, "flat reload: start %s hand (%s): weapon %g, clip %g of %g, s..."), t4, xWhy, t11, t9, t10, F(OFS_RETURN)));
	// };
}

// vr_flatreload.qc:418
void VR_FlatReload_Stop (float xHand, float xDone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Stop, 2);
	const Ent self = game::self ();
	float bits, t0;
	// if(xDone)
	if (xDone != 0.0f)
	{
		// VR_FlatReload_Shut(xHand, "the reload's end");
		qc::VR_FlatReload_Shut(xHand, QSTR(57291, "the reload's end"));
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
	bits = qc::VR_FlatReload_Bit(xHand) * 5.0f;
	// self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & bits);
	t0 = self->vr_flatrl - (float)((int)self->vr_flatrl & (int)bits);
	self.set (&qfields::vr_flatrl, t0);
	// };
}

// vr_flatreload.qc:463
float VR_FlatReload_ProcBit (float xHand)
{
	const FnFrame frame (fnum::VR_FlatReload_ProcBit, 2);
	float t0;
	// return VR_FlatReload_Bit(xHand) * 16;
	t0 = qc::VR_FlatReload_Bit(xHand) * 16.0f;
	return t0;
}

// vr_flatreload.qc:468
float VR_FlatReload_ProcIn (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcIn, 2);
	float t0, t1;
	// return VR_FlatPlay(p) && (p.vr_flatrl & VR_FlatReload_ProcBit(xHand)) != 0;
	t0 = qc::VR_FlatPlay(p);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(p)->vr_flatrl;
		t1 = (float)((int)t1 & (int)qc::VR_FlatReload_ProcBit(xHand));
		t1 = t1 != 0.0f;
	}
	return t0 && t1;
}

// vr_flatreload.qc:475
float VR_FlatReload_ProcHolds (int p, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcHolds, 1);
	float t3 = F(81870); // (read before written on a path: the VM's slot)
	float h, t0;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
		// if(VR_FlatReload_ProcIn(p, h) && VR_Carry_Held(p, VRGetOtherHand(h)) == xBox)
		t0 = qc::VR_FlatReload_ProcIn(p, h);
		if (t0 != 0.0f)
		{
			t3 = qc::VR_Carry_Held(p, (G->cVR_OffHand * (h != G->cVR_OffHand)) + (h == G->cVR_OffHand)) == xBox;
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
float VR_FlatReload_ProcKind (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcKind, 9);
	const Ent self = game::self ();
	float t6 = F(81875); // (read before written on a path: the VM's slot)
	float w, t4, t5;
	// float w = VRGetEntWeapon(self, xHand);
	t5 = self->weapon2 * (xHand == G->cVR_OffHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + t5;
	// return w == WID_SHOTGUN || VR_Reload_UsesMag(w) || (w == WID_SUPER_SHOTGUN && VR_FlatReload_SsgBreaks(self, xHand)) ||
	t4 = w == 4.0f || qc::VR_Reload_UsesMag(w);
	if (!QI(t4))
	{
		t5 = w == 5.0f && qc::VR_FlatReload_SsgBreaks(G->self.ofs (), xHand);
	}
	t4 = t4 || t5;
	if (!QI(t4))
	{
		// AD_WidowmakerIn(self, xHand) ||
		F(OFS_RETURN) = qc::AD_WidowmakerIn(G->self.ofs (), xHand);
	}
	t4 = t4 || F(OFS_RETURN);
	if (!QI(t4))
	{
		// VR_Reload_IsFront(w) || (w == WID_REVOLVER && VRGetEntWeaponInst(self, xHand) != world);
		F(OFS_RETURN) = qc::VR_Reload_IsFront(w);
	}
	t4 = t4 || F(OFS_RETURN);
	if (!QI(t4))
	{
		t5 = w == 31.0f;
		if (QI(t5))
		{
			I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
			t6 = I(OFS_RETURN) != G->world.ofs ();
		}
		t5 = t5 && t6;
	}
	return t4 || t5;
}

// vr_flatreload.qc:502
float VR_FlatReload_ProcWanted (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcWanted, 2);
	const Ent self = game::self ();
	float t1 = F(77502); // (read before written on a path: the VM's slot)
	float t10 = F(81883); // (read before written on a path: the VM's slot)
	float other, t0, t2;
	// if(!cvar_hget(cvarh_vr_flat_proc_reload) || !VR_FlatReload_ProcKind(xHand) || !VR_FlatReload_Can(xHand))
	t0 = !qbi::cvar_hget(G->cvarh_vr_flat_proc_reload);
	if (!QI(t0))
	{
		t1 = !qc::VR_FlatReload_ProcKind(xHand);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !qc::VR_FlatReload_Can(xHand);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(vr_fire_prop != world || VR_PropFire_Held(self, xHand) != world)
	t0 = G->vr_fire_prop != G->world;
	if (!QI(t0))
	{
		I(OFS_RETURN) = qc::VR_PropFire_Held(G->self.ofs (), xHand);
		t1 = I(OFS_RETURN) != G->world.ofs ();
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// return VR_HandGrenade_PouchHandEmpty(self, other) && VRIsHandWeaponless(self, other);
	t2 = qc::VR_HandGrenade_PouchHandEmpty(G->self.ofs (), other);
	if (t2 != 0.0f)
	{
		t10 = ((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) == 0.0f;
	}
	return t2 && t10;
}

// vr_flatreload.qc:518
void VR_FlatReload_ProcPutBack (float xHand, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcPutBack, 7);
	float free, t2;
	int r;
	// float free = VRGetOtherHand(xHand);
	free = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// entity r = VR_Carry_Held(self, free);
	r = qc::VR_Carry_Held(G->self.ofs (), free);
	// if(r == world || !VR_Reload_IsRound(r))
	if (r == G->world.ofs () || !qc::VR_Reload_IsRound(r))
	{
		// return;
		return;
	}
	// VR_CollectFx_Note(r);
	qc::VR_CollectFx_Note(r);
	// if(VR_Reload_Refund(self, r, free))
	t2 = qc::VR_Reload_Refund(G->self.ofs (), r, free) != 0.0f;
	if (QI(t2))
	{
		// VR_CollectFx_Send(free, r, QVR_HS_AMMO_POUCH);
		qc::VR_CollectFx_Send(free, r, G->IID_EMPATHY_SHIELDS_);
		// VR_FlatReload_HandName(free), xWhy, VR_FlatReload_Storage(xHand)));
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(free);
		t2 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57292, "flat proc reload: the round in the %s hand back in the pouch..."), t2, xWhy, F(OFS_RETURN)));
		// };
		return;
	}
	// VR_Carry_Release(free, r);
	qc::VR_Carry_Release(free, r);
	// VR_FlatReload_HandName(free), xWhy));
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(free);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57293, "flat proc reload: the round in the %s hand let go of (%s): t..."), F(OFS_RETURN), xWhy));
	// };
}

// vr_flatreload.qc:541
void VR_FlatReload_ProcStart (float xHand, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcStart, 3);
	const Ent self = game::self ();
	float t0, t5, t6, t7;
	// self.vr_flatrl = self.vr_flatrl | VR_FlatReload_ProcBit(xHand);
	t0 = self->vr_flatrl;
	t0 = (float)((int)t0 | (int)qc::VR_FlatReload_ProcBit(xHand));
	self.set (&qfields::vr_flatrl, t0);
	// self.vr_fprl_at = time;
	self.set (&qfields::vr_fprl_at, G->time);
	// self.vr_fprl_prog = time;
	self.set (&qfields::vr_fprl_prog, G->time);
	// self.vr_fprl_clip = VRGetEntWeaponClip(self, xHand);
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	self.set (&qfields::vr_fprl_clip, F(OFS_RETURN));
	// self.vr_fprl_takes = 0;
	self.set (&qfields::vr_fprl_takes, 0.0f);
	// self.vr_fprl_inst = VRGetEntWeaponInst(self, xHand);
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
	self.set (&qfields::vr_fprl_inst, Ent (I(OFS_RETURN)));
	// dprint(sprintf("flat proc reload: start %s hand (%s): weapon %g, clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
	// xWhy, VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
	t0 = QF(qc::VR_FlatReload_HandName(xHand));
	t7 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	t5 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), xHand);
	t6 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57294, "flat proc reload: start %s hand (%s): weapon %g, clip %g of ..."), t0, xWhy, t7, t5, t6, F(OFS_RETURN)));
	// };
}

// vr_flatreload.qc:555
void VR_FlatReload_ProcStop (float xHand, float xDone, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcStop, 3);
	const Ent self = game::self ();
	float t13 = F(77517); // (read before written on a path: the VM's slot)
	float ternary, t0, t1, t4;
	int ternary_77503;
	// if(!VR_FlatReload_ProcIn(self, xHand))
	t0 = qc::VR_FlatReload_ProcIn(G->self.ofs (), xHand);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// VR_FlatReload_ProcPutBack(xHand, xWhy);
	qc::VR_FlatReload_ProcPutBack(xHand, xWhy);
	// self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & VR_FlatReload_ProcBit(xHand));
	t0 = self->vr_flatrl;
	t1 = self->vr_flatrl;
	t1 = (float)((int)t1 & (int)qc::VR_FlatReload_ProcBit(xHand));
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
	t4 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 5.0f && (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->FL_MONSTER_);
	if (!QI(t4))
	{
		// (VRGetEntWeapon(self, xHand) == WID_REVOLVER && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand)))) &&
		t13 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 31.0f && qc::VR_Revolver_IsOut(QI(QF(qc::VRGetEntWeaponInst(G->self.ofs (), xHand))));
	}
	t4 = t4 || t13;
	if (QI(t4))
	{
		// VRGetEntWeaponClip(self, xHand) > 0)
		t13 = qc::VRGetEntWeaponClip(G->self.ofs (), xHand) > 0.0f;
	}
	if (t4 && t13)
	{
		// self.vr_fprl_closeh = xHand + 1;
		self.set (&qfields::vr_fprl_closeh, xHand + 1.0f);
		// self.vr_fprl_closeat = time + 1;
		self.set (&qfields::vr_fprl_closeat, G->time + 1.0f);
	}
	// dprint(sprintf("flat proc reload: %s hand %s (%s; %.2f s, %g taken): ", VR_FlatReload_HandName(xHand),
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
	// xDone ? "done" : "cancelled", xWhy, time - self.vr_fprl_at, self.vr_fprl_takes));
	t13 = F(OFS_RETURN);
	if (xDone != 0.0f)
	{
		ternary_77503 = QSTR(57296, "done");
	}
	else
	{
		ternary_77503 = QSTR(57297, "cancelled");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57295, "flat proc reload: %s hand %s (%s; %.2f s, %g taken): "), t13, ternary_77503, xWhy, G->time - self->vr_fprl_at, self->vr_fprl_takes));
	// dprint(sprintf("clip %g of %g, storage %g\n", VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand),
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	t4 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), xHand);
	// VR_FlatReload_Storage(xHand)));
	t13 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57298, "clip %g of %g, storage %g\n"), t4, t13, F(OFS_RETURN)));
	// };
}

// vr_flatreload.qc:581
void VR_FlatReload_ProcCancelAll (int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcCancelAll, 4);
	// VR_FlatReload_ProcStop(cVR_MainHand, FALSE, xWhy);
	qc::VR_FlatReload_ProcStop(G->TRUE_, G->cVR_OffHand, xWhy);
	// VR_FlatReload_ProcStop(cVR_OffHand, FALSE, xWhy);
	qc::VR_FlatReload_ProcStop(G->cVR_OffHand, G->cVR_OffHand, xWhy);
	// };
}

// vr_flatreload.qc:592
float VR_FlatReload_ProcEjectHand (float xHand, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcEjectHand, 16);
	const Ent self = game::self ();
	float w, f, n, aid, back, t8, t9;
	// float w = VRGetEntWeapon(self, xHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float f = VRGetEntWeaponFlags(self, xHand);
	f = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// if(!VR_Reload_UsesMag(w) || (f & QVR_WPNFLAG_NOMAG) || (self.vr_mag_out & VR_FlatReload_Bit(xHand)))
	t8 = !qc::VR_Reload_UsesMag(w);
	t9 = (float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t8 = t8 || t9;
	if (!QI(t8))
	{
		t9 = self->vr_mag_out;
		t9 = (float)((int)t9 & (int)qc::VR_FlatReload_Bit(xHand));
	}
	if (t8 || t9)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_FlatReload_SetDue(xHand, 0);
	qc::VR_FlatReload_SetDue(xHand, 0.0f);
	// float n = VRGetEntWeaponClip(self, xHand);
	n = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	// float aid = WeaponIdToAmmoId(w, f);
	aid = qc::WeaponIdToAmmoId(w, f);
	// float back = 0;
	back = 0.0f;
	// if(n > 0 && aid != AID_NONE)
	if ((n > 0.0f) && (aid != G->cVR_OffHand))
	{
		// back = min(n, max(0, VR_MaxAmmo(self, aid) - VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
		F(OFS_RETURN) = qc::VR_MaxAmmo(G->self.ofs (), aid);
		t8 = F(OFS_RETURN);
		t8 = t8 - qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid);
		back = qbi::min_(n, qbi::max_(0.0f, t8));
		// VR_AmmoUtil_AddAmmoCountByAmmoId(self, aid, back);
		qc::VR_AmmoUtil_AddAmmoCountByAmmoId(G->self.ofs (), aid, back);
		// VRSetEntWeaponClip(self, xHand, n - back);
		qc::VRSetEntWeaponClip(G->self.ofs (), xHand, n - back);
	}
	// VR_Reload_EjectOut(self, xHand, max(0, cvar_hget(cvarh_vr_flat_mag_eject_speed)), strcat("flat-screen play: ", xWhy));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_mag_eject_speed);
	t8 = qbi::max_(0.0f, F(OFS_RETURN));
	QBUILTIN(qb::strcat, QSTR(57286, "flat-screen play: "), xWhy);
	qc::VR_Reload_EjectOut(G->self.ofs (), xHand, t8, QI(F(OFS_RETURN)));
	// self.vr_fprl_prog = time;
	self.set (&qfields::vr_fprl_prog, G->time);
	// self.vr_fprl_clip = VRGetEntWeaponClip(self, xHand);
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	self.set (&qfields::vr_fprl_clip, F(OFS_RETURN));
	// VR_FlatReload_HandName(xHand), xWhy, back, n, VR_FlatReload_Storage(xHand)));
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
	t8 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57299, "flat proc reload: %s hand: the magazine out (%s): %g of its ..."), t8, xWhy, back, n, F(OFS_RETURN)));
	// return TRUE;
	return G->TRUE_;
}

// vr_flatreload.qc:620
void VR_FlatReload_ProcTake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcTake, 3);
	const Ent self = game::self ();
	float t3 = F(77509); // (read before written on a path: the VM's slot)
	float gun, ternary, ternary_77501, free, spot, ternary_77504, t0, t2;
	int r;
	// float gun = VR_FlatReload_ProcIn(self, cVR_MainHand) ? cVR_MainHand : (VR_FlatReload_ProcIn(self, cVR_OffHand) ? cVR_OffHand : -1);
	t0 = qc::VR_FlatReload_ProcIn(G->self.ofs (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		ternary = G->TRUE_;
	}
	else
	{
		t0 = qc::VR_FlatReload_ProcIn(G->self.ofs (), G->cVR_OffHand) != 0.0f;
		if (QI(t0))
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
		QBUILTIN(qb::dprint, QSTR(57300, "flat proc reload: take: no procedural reload on\n"));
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
	if (!QI(t2))
	{
		t3 = !qc::VR_HandGrenade_PouchHandEmpty(G->self.ofs (), free);
	}
	if (t2 || t3)
	{
		// VR_FlatReload_HandName(free), spot, VR_HandGrenade_PouchHandEmpty(self, free)));
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(free);
		t2 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_HandGrenade_PouchHandEmpty(G->self.ofs (), free);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57301, "flat proc reload: take: the %s hand isn't empty at the pouch..."), t2, spot, F(OFS_RETURN)));
		// return;
		return;
	}
	// VR_FlatReload_RvEjectFrame(gun, TRUE);
	qc::VR_FlatReload_RvEjectFrame(gun, G->TRUE_);
	// VR_FlatReload_ProcEjectHand(gun, "the take, a magazine still in");
	qc::VR_FlatReload_ProcEjectHand(gun, QSTR(57302, "the take, a magazine still in"));
	// vr_flatreload_proc_go = TRUE;
	G->vr_flatreload_proc_go = G->TRUE_;
	// VR_Reload_Take(free);
	qc::VR_Reload_Take(free);
	// vr_flatreload_proc_go = FALSE;
	G->vr_flatreload_proc_go = G->cVR_OffHand;
	// entity r = VR_Carry_Held(self, free);
	r = qc::VR_Carry_Held(G->self.ofs (), free);
	// if(r != world && VR_Reload_IsRound(r))
	t2 = r != G->world.ofs ();
	if (QI(t2))
	{
		F(OFS_RETURN) = qc::VR_Reload_IsRound(r);
	}
	if (t2 && F(OFS_RETURN))
	{
		// self.vr_fprl_takes = self.vr_fprl_takes + r.vr_ammo_count;
		t2 = self->vr_fprl_takes + E(r)->vr_ammo_count;
		self.set (&qfields::vr_fprl_takes, t2);
		// self.vr_fprl_prog = time;
		self.set (&qfields::vr_fprl_prog, G->time);
		// VR_FlatReload_HandName(free), time - self.vr_fprl_at, VR_FlatReload_Storage(gun)));
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(free);
		t2 = G->time - self->vr_fprl_at;
		t3 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_FlatReload_Storage(gun);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57303, "flat proc reload: take: %g from the pouch into the %s hand (..."), E(r)->vr_ammo_count, t3, t2, F(OFS_RETURN)));
	}
	// };
}

// vr_flatreload.qc:655
float VR_FlatReload_ProcGun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcGun, 3);
	float ternary, ternary_77500;
	bool t0;
	// return VR_FlatReload_ProcIn(self, cVR_MainHand) ? cVR_MainHand : (VR_FlatReload_ProcIn(self, cVR_OffHand) ? cVR_OffHand : -1);
	t0 = qc::VR_FlatReload_ProcIn(G->self.ofs (), G->TRUE_) != 0.0f;
	if (t0)
	{
		ternary = G->TRUE_;
		return ternary;
	}
	t0 = qc::VR_FlatReload_ProcIn(G->self.ofs (), G->cVR_OffHand) != 0.0f;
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
	const FnFrame frame (fnum::VR_FlatReload_ProcEject, 1);
	float gun;
	// float gun = VR_FlatReload_ProcGun();
	gun = qc::VR_FlatReload_ProcGun();
	// if(gun < 0 || !VR_FlatReload_ProcEjectHand(gun, "the reload's eject"))
	if (gun < 0.0f || !qc::VR_FlatReload_ProcEjectHand(gun, QSTR(57304, "the reload's eject")))
	{
		// dprint("flat proc reload: eject: no magazine in a gun reloading\n");
		QBUILTIN(qb::dprint, QSTR(57305, "flat proc reload: eject: no magazine in a gun reloading\n"));
	}
	// };
}

// vr_flatreload.qc:672
void VR_FlatReload_ProcOpen ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcOpen, 1);
	const Ent self = game::self ();
	float t5 = F(77506); // (read before written on a path: the VM's slot)
	float t9 = F(77510); // (read before written on a path: the VM's slot)
	float t13 = F(77514); // (read before written on a path: the VM's slot)
	float gun, t0;
	int rv;
	// float gun = VR_FlatReload_ProcGun();
	gun = qc::VR_FlatReload_ProcGun();
	// if(gun >= 0 && VRGetEntWeapon(self, gun) == WID_REVOLVER)
	t0 = gun >= 0.0f;
	if (QI(t0))
	{
		t5 = ((self->weapon * (gun != G->cVR_OffHand)) + (self->weapon2 * (gun == G->cVR_OffHand))) == 31.0f;
	}
	if (t0 && t5)
	{
		// entity rv = VRGetEntWeaponInst(self, gun);
		rv = qc::VRGetEntWeaponInst(G->self.ofs (), gun);
		// if(rv == world || VR_Revolver_IsOut(rv))
		if (rv == G->world.ofs () || qc::VR_Revolver_IsOut(rv))
		{
			// dprint("flat proc reload: open: the revolver is out already\n");
			QBUILTIN(qb::dprint, QSTR(57306, "flat proc reload: open: the revolver is out already\n"));
			// return;
			return;
		}
		// VR_FlatReload_SetDue(gun, 0);
		qc::VR_FlatReload_SetDue(gun, 0.0f);
		// VR_FlatReload_RvOpen(gun, "flat-screen play: the reload's flick");
		qc::VR_FlatReload_RvOpen(gun, QSTR(57307, "flat-screen play: the reload's flick"));
		// self.vr_fprl_prog = time;
		self.set (&qfields::vr_fprl_prog, G->time);
		// dprint(sprintf("flat proc reload: %s hand: the revolver swung out: clip %g of %g\n", VR_FlatReload_HandName(gun),
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(gun);
		// VRGetEntWeaponClip(self, gun), VR_ClipSizeIn(self, gun)));
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), gun);
		t5 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), gun);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57308, "flat proc reload: %s hand: the revolver swung out: clip %g o..."), t0, t5, F(OFS_RETURN)));
		// return;
		return;
	}
	// if(gun < 0 || VRGetEntWeapon(self, gun) != WID_SUPER_SHOTGUN || !VR_FlatReload_SsgBreaks(self, gun) ||
	t0 = gun < 0.0f;
	if (!QI(t0))
	{
		t9 = ((self->weapon * (gun != G->cVR_OffHand)) + (self->weapon2 * (gun == G->cVR_OffHand))) != 5.0f;
	}
	t0 = (t0 || t9) || !qc::VR_FlatReload_SsgBreaks(G->self.ofs (), gun);
	if (!QI(t0))
	{
		// (VRGetEntWeaponFlags(self, gun) & QVR_WPNFLAG_SSG_OPEN))
		t13 = (float)((int)((self->weaponflags * (gun != G->cVR_OffHand)) + (self->weaponflags2 * (gun == G->cVR_OffHand))) & (int)G->FL_MONSTER_);
	}
	if (t0 || t13)
	{
		// dprint("flat proc reload: open: no shut super shotgun reloading\n");
		QBUILTIN(qb::dprint, QSTR(57309, "flat proc reload: open: no shut super shotgun reloading\n"));
		// return;
		return;
	}
	// VR_FlatReload_SetDue(gun, 0);
	qc::VR_FlatReload_SetDue(gun, 0.0f);
	// vr_ssg_keep_live = TRUE;
	G->vr_ssg_keep_live = G->TRUE_;
	// vr_ssg_eject_after_open = TRUE;
	G->vr_ssg_eject_after_open = G->TRUE_;
	// VR_Reload_SsgBreak(self, gun, "flat-screen play: the reload's flick");
	qc::VR_Reload_SsgBreak(G->self.ofs (), gun, QSTR(57307, "flat-screen play: the reload's flick"));
	// vr_ssg_eject_after_open = FALSE;
	G->vr_ssg_eject_after_open = G->cVR_OffHand;
	// vr_ssg_keep_live = FALSE;
	G->vr_ssg_keep_live = G->cVR_OffHand;
	// self.vr_fprl_prog = time;
	self.set (&qfields::vr_fprl_prog, G->time);
	// self.vr_fprl_clip = VRGetEntWeaponClip(self, gun);
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), gun);
	self.set (&qfields::vr_fprl_clip, F(OFS_RETURN));
	// dprint(sprintf("flat proc reload: %s hand: the super shotgun broken open: clip %g of %g\n", VR_FlatReload_HandName(gun),
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(gun);
	// VRGetEntWeaponClip(self, gun), VR_ClipSizeIn(self, gun)));
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), gun);
	t13 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), gun);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57310, "flat proc reload: %s hand: the super shotgun broken open: cl..."), t0, t13, F(OFS_RETURN)));
	// };
}

// vr_flatreload.qc:711
void VR_FlatReload_ProcCloseHand (float xHand, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcCloseHand, 9);
	const Ent self = game::self ();
	float t9 = F(77510); // (read before written on a path: the VM's slot)
	float t4, t12, t13;
	// if(VRGetEntWeapon(self, xHand) == WID_SUPER_SHOTGUN && (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_SSG_OPEN) &&
	t4 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 5.0f;
	if (QI(t4))
	{
		t9 = (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->FL_MONSTER_);
	}
	t4 = t4 && t9;
	if (QI(t4))
	{
		// VR_FlatReload_SsgBreaks(self, xHand) && !VR_FlatReload_ProcIn(self, xHand) && VRGetEntWeaponClip(self, xHand) > 0)
		F(OFS_RETURN) = qc::VR_FlatReload_SsgBreaks(G->self.ofs (), xHand);
	}
	t4 = t4 && F(OFS_RETURN);
	if (QI(t4))
	{
		t9 = !qc::VR_FlatReload_ProcIn(G->self.ofs (), xHand);
	}
	t4 = t4 && t9;
	if (QI(t4))
	{
		t9 = qc::VRGetEntWeaponClip(G->self.ofs (), xHand) > 0.0f;
	}
	if (t4 && t9)
	{
		// VR_Reload_SsgClose(self, xHand, xHow);
		qc::VR_Reload_SsgClose(G->self.ofs (), xHand, xHow);
		// dprint(sprintf("flat proc reload: %s hand: the super shotgun closed (%s): clip %g\n", VR_FlatReload_HandName(xHand), xHow,
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
		// VRGetEntWeaponClip(self, xHand)));
		t4 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57311, "flat proc reload: %s hand: the super shotgun closed (%s): cl..."), t4, xHow, F(OFS_RETURN)));
	}
	// if(VRGetEntWeapon(self, xHand) == WID_REVOLVER && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand)) &&
	t13 = self->weapon2 * (xHand == G->cVR_OffHand);
	t12 = ((self->weapon * (xHand != G->cVR_OffHand)) + t13) == 31.0f && qc::VR_Revolver_IsOut(QI(QF(qc::VRGetEntWeaponInst(G->self.ofs (), xHand))));
	if (QI(t12))
	{
		// !VR_FlatReload_ProcIn(self, xHand) && VRGetEntWeaponClip(self, xHand) > 0)
		t13 = !qc::VR_FlatReload_ProcIn(G->self.ofs (), xHand);
	}
	t12 = t12 && t13;
	if (QI(t12))
	{
		t13 = qc::VRGetEntWeaponClip(G->self.ofs (), xHand) > 0.0f;
	}
	if (t12 && t13)
	{
		// VR_Revolver_Close(xHand, VRGetEntWeaponInst(self, xHand), xHow);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		qc::VR_Revolver_Close(xHand, QI(F(OFS_RETURN)), xHow);
		// dprint(sprintf("flat proc reload: %s hand: the revolver closed (%s): clip %g\n", VR_FlatReload_HandName(xHand), xHow,
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
		// VRGetEntWeaponClip(self, xHand)));
		t12 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57312, "flat proc reload: %s hand: the revolver closed (%s): clip %g..."), t12, xHow, F(OFS_RETURN)));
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
	const FnFrame frame (fnum::VR_FlatReload_ProcClose, 3);
	// VR_FlatReload_ProcCloseHand(cVR_MainHand, "flat-screen play: the reload's flick");
	F(OFS_PARM0) = G->TRUE_;
	I(OFS_PARM1) = QSTR(57307, "flat-screen play: the reload's flick");
	QCPP_CALL(211785, 2, qct::VR_FlatReload_ProcCloseHand);
	// VR_FlatReload_ProcCloseHand(cVR_OffHand, "flat-screen play: the reload's flick");
	F(OFS_PARM0) = G->cVR_OffHand;
	I(OFS_PARM1) = QSTR(57307, "flat-screen play: the reload's flick");
	QCPP_CALL(211788, 2, qct::VR_FlatReload_ProcCloseHand);
	// };
}

// vr_flatreload.qc:741
void VR_FlatReload_CloseDueFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_CloseDueFrame, 4);
	const Ent self = game::self ();
	float t1;
	// if(self.vr_fprl_closeh == xHand + 1 && time >= self.vr_fprl_closeat)
	t1 = xHand + 1.0f;
	if (self->vr_fprl_closeh == t1 && G->time >= self->vr_fprl_closeat)
	{
		// VR_FlatReload_ProcCloseHand(xHand, "flat-screen play: the reload's end (no flick came)");
		qc::VR_FlatReload_ProcCloseHand(xHand, QSTR(57313, "flat-screen play: the reload's end (no flick came)"));
		// self.vr_fprl_closeh = 0;
		self.set (&qfields::vr_fprl_closeh, 0.0f);
	}
	// };
}

// vr_flatreload.qc:751
void VR_FlatReload_ProcFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ProcFrame, 6);
	const Ent self = game::self ();
	float t7 = F(77512); // (read before written on a path: the VM's slot)
	float t10 = F(77515); // (read before written on a path: the VM's slot)
	float t12 = F(77517); // (read before written on a path: the VM's slot)
	float free, holdsRound, clip, giveUp, t2, t16, t20, t21, t22, t23;
	int r;
	// float free = VRGetOtherHand(xHand);
	free = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// if(!VR_FlatPlay(self) || self.health <= 0 || VRIsHandWeaponless(self, xHand) || VRGetEntWeaponInst(self, xHand) != self.vr_fprl_inst ||
	t2 = !qc::VR_FlatPlay(G->self.ofs ()) || self->health <= 0.0f;
	if (!QI(t2))
	{
		t7 = xHand == G->cVR_OffHand;
		t10 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * t7)) == 0.0f;
	}
	t2 = t2 || t10;
	if (!QI(t2))
	{
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		t7 = I(OFS_RETURN) != self->vr_fprl_inst.ofs ();
	}
	t2 = t2 || t7;
	if (!QI(t2))
	{
		// (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_FOREGRIP_CARRIED))
		t12 = (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->VR_ATT_DAGGER_);
	}
	if (t2 || t12)
	{
		// VR_FlatReload_ProcStop(xHand, FALSE, "the weapon changed");
		qc::VR_FlatReload_ProcStop(xHand, G->cVR_OffHand, QSTR(57314, "the weapon changed"));
		// return;
		return;
	}
	// if(!cvar_hget(cvarh_vr_flat_proc_reload))
	t2 = qbi::cvar_hget(G->cvarh_vr_flat_proc_reload);
	if (!QI(t2))
	{
		// VR_FlatReload_ProcStop(xHand, FALSE, "turned off");
		qc::VR_FlatReload_ProcStop(xHand, G->cVR_OffHand, QSTR(57315, "turned off"));
		// return;
		return;
	}
	// entity r = VR_Carry_Held(self, free);
	r = qc::VR_Carry_Held(G->self.ofs (), free);
	// float holdsRound = r != world && VR_Reload_IsRound(r);
	holdsRound = r != G->world.ofs () && qc::VR_Reload_IsRound(r);
	// if(!VRIsHandWeaponless(self, free) || (r != world && !holdsRound))
	t16 = self->weapon2 * (free == G->cVR_OffHand);
	if (!(((self->weapon * (free != G->cVR_OffHand)) + t16) == 0.0f) || ((r != G->world.ofs ()) && (!holdsRound)))
	{
		// VR_FlatReload_ProcStop(xHand, FALSE, "the free hand took something else");
		qc::VR_FlatReload_ProcStop(xHand, G->cVR_OffHand, QSTR(57316, "the free hand took something else"));
		// return;
		return;
	}
	// if(VRGetFireButtonPressed(xHand))
	t21 = self->button3 * (xHand == G->cVR_OffHand);
	if (((self->button0 * (xHand != G->cVR_OffHand)) + t21) != 0.0f)
	{
		// VR_FlatReload_ProcStop(xHand, FALSE, "fired");
		qc::VR_FlatReload_ProcStop(xHand, G->cVR_OffHand, QSTR(57317, "fired"));
		// return;
		return;
	}
	// float clip = VRGetEntWeaponClip(self, xHand);
	clip = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	// if(clip != self.vr_fprl_clip)
	if (clip != self->vr_fprl_clip)
	{
		// dprint(sprintf("flat proc reload: %s hand: %g in (%.2f s): clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
		// clip - self.vr_fprl_clip, time - self.vr_fprl_at, clip, VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
		t20 = clip - self->vr_fprl_clip;
		t21 = G->time - self->vr_fprl_at;
		t22 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), xHand);
		t23 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57318, "flat proc reload: %s hand: %g in (%.2f s): clip %g of %g, st..."), t22, t20, t21, clip, t23, F(OFS_RETURN)));
		// self.vr_fprl_clip = clip;
		self.set (&qfields::vr_fprl_clip, clip);
		// self.vr_fprl_prog = time;
		self.set (&qfields::vr_fprl_prog, G->time);
	}
	// if(clip >= VR_ClipSizeIn(self, xHand))
	t20 = clip >= qc::VR_ClipSizeIn(G->self.ofs (), xHand);
	if (QI(t20))
	{
		// VR_FlatReload_ProcStop(xHand, TRUE, "full");
		qc::VR_FlatReload_ProcStop(xHand, G->TRUE_, QSTR(57036, "full"));
		// return;
		return;
	}
	// if(!holdsRound && VR_FlatReload_Storage(xHand) <= 0)
	if (!holdsRound && qc::VR_FlatReload_Storage(xHand) <= 0.0f)
	{
		// VR_FlatReload_ProcStop(xHand, TRUE, "the reserve is out");
		qc::VR_FlatReload_ProcStop(xHand, G->TRUE_, QSTR(57319, "the reserve is out"));
		// return;
		return;
	}
	// float giveUp = max(0.5, cvar_hget(cvarh_vr_flat_prl_giveup)) / min(1, max(0.5, cvar_hget(cvarh_vr_reload_speed)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_prl_giveup);
	t20 = qbi::max_(0.5f, F(OFS_RETURN));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_reload_speed);
	giveUp = t20 / qbi::min_(1.0f, qbi::max_(0.5f, F(OFS_RETURN)));
	// if(time >= self.vr_fprl_prog + giveUp)
	if (G->time >= (self->vr_fprl_prog + giveUp))
	{
		// VR_FlatReload_ProcStop(xHand, FALSE, sprintf("failsafe: nothing taken or loaded for %g s", giveUp));
		QBUILTIN(qb::sprintf, QSTR(57320, "failsafe: nothing taken or loaded for %g s"), giveUp);
		qc::VR_FlatReload_ProcStop(xHand, G->cVR_OffHand, QI(F(OFS_RETURN)));
	}
	// };
}

// vr_flatreload.qc:808
void VR_FlatReload_Begin (float xHand, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Begin, 4);
	bool t0;
	// if(VR_FlatDual_Try(strstrofs(xWhy, "auto", 0) == 0, xWhy))
	t0 = qc::VR_FlatDual_Try(float(QBUILTINF(qb::strstrofs, xWhy, QSTR(57321, "auto"), 0.0f) == 0.0f), xWhy) != 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// if(VR_FlatReload_ProcWanted(xHand))
	t0 = qc::VR_FlatReload_ProcWanted(xHand) != 0.0f;
	if (t0)
	{
		// VR_FlatReload_ProcStart(xHand, xWhy);
		qc::VR_FlatReload_ProcStart(xHand, xWhy);
		// return;
		return;
	}
	// VR_FlatReload_Start(xHand, xWhy);
	qc::VR_FlatReload_Start(xHand, xWhy);
	// };
}

// vr_flatreload.qc:823
void VR_FlatReload_Key ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Key, 2);
	const Ent self = game::self ();
	float n, h, hand, ternary, t0, t2, t3, t4, t6, t7, t8;
	int prop, t5;
	// float n = 0;
	n = 0.0f;
	// for(float h = 0; h < 2; ++h)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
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
		prop = qc::VR_PropFire_Held(G->self.ofs (), hand);
		// if(prop != world)
		if (prop != G->world.ofs ())
		{
			// VR_PropFire_Begin(prop, hand);
			qc::VR_PropFire_Begin(prop, hand);
		}
		// if(!VR_FlatReload_Busy(self, hand) && !VR_FlatReload_ProcIn(self, hand) && VR_FlatReload_Can(hand))
		t0 = !qc::VR_FlatReload_Busy(G->self.ofs (), hand) && !qc::VR_FlatReload_ProcIn(G->self.ofs (), hand);
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_FlatReload_Can(hand);
		}
		if (t0 && F(OFS_RETURN))
		{
			// VR_FlatReload_Begin(hand, "R");
			qc::VR_FlatReload_Begin(hand, QSTR(57322, "R"));
			// ++n;
			n = n + 1.0f;
		}
		// if(prop != world)
		if (prop != G->world.ofs ())
		{
			// VR_PropFire_End(prop, hand);
			qc::VR_PropFire_End(prop, hand);
		}
		// }
		h = h + 1.0f;
	}
	// if(!n)
	if (!QI(n))
	{
		// VRGetEntWeapon(self, cVR_MainHand), VRGetEntWeaponClip(self, cVR_MainHand), VR_ClipSizeIn(self, cVR_MainHand),
		t0 = self->weapon;
		t3 = t0 + (self->weapon2 * 0.0f);
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->TRUE_);
		t2 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), G->TRUE_);
		// VR_FlatReload_Storage(cVR_MainHand)));
		t4 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_FlatReload_Storage(G->TRUE_);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57323, "flat reload: R: nothing to reload (main: weapon %g clip %g o..."), t3, t2, t4, F(OFS_RETURN)));
		// dprint(sprintf("off: weapon %g clip %g of %g storage %g; reloading %g)\n", VRGetEntWeapon(self, cVR_OffHand),
		t4 = self->weapon2;
		t5 = QI((self->weapon * 0.0f) + t4);
		// VRGetEntWeaponClip(self, cVR_OffHand), VR_ClipSizeIn(self, cVR_OffHand), VR_FlatReload_Storage(cVR_OffHand),
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
		t6 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), G->cVR_OffHand);
		t7 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_FlatReload_Storage(G->cVR_OffHand);
		// VRIsWeaponReloadingEnabled(self)));
		t8 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabled(G->self.ofs ());
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57324, "off: weapon %g clip %g of %g storage %g; reloading %g)\n"), t5, t6, t7, t8, F(OFS_RETURN)));
	}
	// };
}

// vr_flatreload.qc:861
void VR_FlatReload_CycleOut (float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_CycleOut, 2);
	float clip;
	bool t0, t1;
	// if(!VR_FlatPlay(self) || xWeapon == WID_FIST || !VRIsWeaponReloadingEnabledForInst(self, xWeapon, VRGetEntWeaponInst(self, xHand)))
	t0 = !qc::VR_FlatPlay(G->self.ofs ());
	t1 = xWeapon == 0.0f;
	t0 = t0 || t1;
	if (!t0)
	{
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		t1 = !qc::VRIsWeaponReloadingEnabledForInst(G->self.ofs (), xWeapon, QI(F(OFS_RETURN)));
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float clip = VR_FlatReload_ClipBack(xHand, xWeapon, xWeaponFlags, FALSE);
	clip = qc::VR_FlatReload_ClipBack(xHand, xWeapon, xWeaponFlags, G->cVR_OffHand);
	// dprint(sprintf("flat reload: %s hand put weapon %g away: %g rounds back into the reserve\n", VR_FlatReload_HandName(xHand),
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
	// xWeapon, clip));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57325, "flat reload: %s hand put weapon %g away: %g rounds back into..."), F(OFS_RETURN), xWeapon, clip));
	// };
}

// vr_flatreload.qc:877
float VR_FlatReload_Unloadable (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_Unloadable, 10);
	const Ent self = game::self ();
	float t14 = F(81969); // (read before written on a path: the VM's slot)
	float t4, t5, t7;
	// if(VRIsHandWeaponless(self, xHand) || !VRIsWeaponReloadingEnabledFor(self, xHand) ||
	t5 = self->weapon2 * (xHand == G->cVR_OffHand);
	t7 = ((self->weapon * (xHand != G->cVR_OffHand)) + t5) == 0.0f;
	t4 = t7 != 0.0f;
	if (!QI(t4))
	{
		t4 = !qc::VRIsWeaponReloadingEnabledFor(G->self.ofs (), xHand);
	}
	t4 = t7 || t4;
	if (!QI(t4))
	{
		// VR_ClipSizeIn(self, xHand) <= 0 || WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)) == AID_NONE)
		t5 = qc::VR_ClipSizeIn(G->self.ofs (), xHand) <= 0.0f;
	}
	t4 = t4 || t5;
	if (!QI(t4))
	{
		t14 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		F(OFS_RETURN) = qc::WeaponIdToAmmoId(t14, (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand)));
		t14 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	if (t4 || t14)
	{
		// return 0;
		return 0.0f;
	}
	// return max(0, VRGetEntWeaponClip(self, xHand));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	return qbi::max_(0.0f, F(OFS_RETURN));
}

// vr_flatreload.qc:889
float VR_FlatReload_UnloadFits (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_UnloadFits, 2);
	const Ent self = game::self ();
	float clip, aid, t6;
	// float clip = VR_FlatReload_Unloadable(xHand);
	clip = qc::VR_FlatReload_Unloadable(xHand);
	// if(clip <= 0)
	if (clip <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float aid = WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand));
	t6 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	aid = qc::WeaponIdToAmmoId(t6, (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand)));
	// return max(0, min(clip, VR_MaxAmmo(self, aid) - VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
	F(OFS_RETURN) = qc::VR_MaxAmmo(G->self.ofs (), aid);
	t6 = F(OFS_RETURN);
	t6 = t6 - qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid);
	F(OFS_RETURN) = qbi::min_(clip, t6);
	return qbi::max_(0.0f, F(OFS_RETURN));
}

// vr_flatreload.qc:903
float VR_FlatReload_ClipBack (float xHand, float xWeapon, float xWeaponFlags, float xCapped)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_ClipBack, 3);
	float clip, aid, n, t0;
	// float clip = VRGetEntWeaponClip(self, xHand);
	clip = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	// float aid = WeaponIdToAmmoId(xWeapon, xWeaponFlags);
	aid = qc::WeaponIdToAmmoId(xWeapon, xWeaponFlags);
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
		F(OFS_RETURN) = qc::VR_MaxAmmo(G->self.ofs (), aid);
		t0 = F(OFS_RETURN);
		t0 = t0 - qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid);
		n = qbi::max_(0.0f, qbi::min_(clip, t0));
	}
	// if(n > 0)
	if (n > 0.0f)
	{
		// VR_AmmoUtil_AddAmmoCountByAmmoId(self, aid, n);
		qc::VR_AmmoUtil_AddAmmoCountByAmmoId(G->self.ofs (), aid, n);
		// VRSetEntWeaponClip(self, xHand, clip - n);
		qc::VRSetEntWeaponClip(G->self.ofs (), xHand, clip - n);
	}
	// return n;
	return n;
}

// vr_flatreload.qc:925
void VR_FlatReload_CycleIn (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_CycleIn, 2);
	const Ent self = game::self ();
	float t5 = F(77507); // (read before written on a path: the VM's slot)
	float t8 = F(77510); // (read before written on a path: the VM's slot)
	float clip, n, t0, t11, t18, t19, t20;
	// if(!VR_FlatPlay(self) || VRIsHandWeaponless(self, xHand) || !VRIsWeaponReloadingEnabledFor(self, xHand))
	t0 = !qc::VR_FlatPlay(G->self.ofs ());
	if (!QI(t0))
	{
		t5 = xHand == G->cVR_OffHand;
		t8 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * t5)) == 0.0f;
	}
	if ((t0 || t8) || !qc::VRIsWeaponReloadingEnabledFor(G->self.ofs (), xHand))
	{
		// return;
		return;
	}
	// float clip = VRGetEntWeaponClip(self, xHand);
	clip = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	// float n = max(0, min(VR_ClipSizeIn(self, xHand) - clip, VR_FlatReload_Storage(xHand)));
	t0 = qc::VR_ClipSizeIn(G->self.ofs (), xHand) - clip;
	F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
	n = qbi::max_(0.0f, qbi::min_(t0, F(OFS_RETURN)));
	// if(n > 0)
	if (n > 0.0f)
	{
		// VR_AmmoUtil_DelAmmoCountByAmmoId(self, WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)), n);
		t11 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		F(OFS_RETURN) = qc::WeaponIdToAmmoId(t11, (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand)));
		qc::VR_AmmoUtil_DelAmmoCountByAmmoId(G->self.ofs (), F(OFS_RETURN), n);
		// VRSetEntWeaponClip(self, xHand, clip + n);
		qc::VRSetEntWeaponClip(G->self.ofs (), xHand, clip + n);
	}
	// dprint(sprintf("flat reload: %s hand took weapon %g: clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
	// VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
	t11 = QF(qc::VR_FlatReload_HandName(xHand));
	t20 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	t18 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), xHand);
	t19 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57326, "flat reload: %s hand took weapon %g: clip %g of %g, storage ..."), t11, t20, t18, t19, F(OFS_RETURN)));
	// };
}

// vr_flatreload.qc:945
void VR_FlatReload_AmmoSwitch (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_AmmoSwitch, 2);
	const Ent self = game::self ();
	float t0, t8;
	// if(!VR_FlatPlay(self))
	t0 = qc::VR_FlatPlay(G->self.ofs ());
	if (!QI(t0))
	{
		// return;
		return;
	}
	// if(VR_FlatReload_Busy(self, xHand))
	t0 = qc::VR_FlatReload_Busy(G->self.ofs (), xHand) != 0.0f;
	if (QI(t0))
	{
		// VR_FlatReload_Stop(xHand, FALSE);
		qc::VR_FlatReload_Stop(xHand, G->cVR_OffHand);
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
	qc::VRTryUnloadWeapon(G->self.ofs (), xHand, t8, (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand)));
	// VR_FlatReload_EjectNow(xHand, "the ammo changed");
	qc::VR_FlatReload_EjectNow(xHand, QSTR(57037, "the ammo changed"));
	// };
}

// vr_flatreload.qc:970
void VR_FlatReload_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_HandFrame, 3);
	int prop;
	// entity prop = VR_PropFire_Held(self, xHand);
	prop = qc::VR_PropFire_Held(G->self.ofs (), xHand);
	// if(prop != world)
	if (prop != G->world.ofs ())
	{
		// VR_PropFire_Begin(prop, xHand);
		qc::VR_PropFire_Begin(prop, xHand);
	}
	// VR_FlatReload_HandFrameOn(xHand);
	qc::VR_FlatReload_HandFrameOn(xHand);
	// if(prop != world)
	if (prop != G->world.ofs ())
	{
		// VR_PropFire_End(prop, xHand);
		qc::VR_PropFire_End(prop, xHand);
	}
	// };
}

// vr_flatreload.qc:984
void VR_FlatReload_HandFrameOn (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatReload_HandFrameOn, 2);
	const Ent self = game::self ();
	float t1 = F(77524); // (read before written on a path: the VM's slot)
	float t12 = F(77535); // (read before written on a path: the VM's slot)
	float t17 = F(77540); // (read before written on a path: the VM's slot)
	float t22 = F(77545); // (read before written on a path: the VM's slot)
	float t27 = F(77550); // (read before written on a path: the VM's slot)
	float t30 = F(77553); // (read before written on a path: the VM's slot)
	float t32 = F(77555); // (read before written on a path: the VM's slot)
	float fbit, ubit, bbit, gshift, ternary, gcode, ternary_77507, ternary_77508, unl, ternary_77510, procOn, ternary_77512, main_, at, ternary_77515, done, ternary_77519, f, closeAt, ternary_77522, t0, t4, t18, t37, t38, t39, t41, t47, t48, t49, t50, t51, t52;
	int hg, inst, ternary_77517;
	// float fbit = VR_FlatReload_Bit(xHand);
	fbit = qc::VR_FlatReload_Bit(xHand);
	// if(VR_FlatReload_Unloadable(xHand) > 0 && VR_FlatReload_UnloadFits(xHand) <= 0)
	t0 = qc::VR_FlatReload_Unloadable(xHand) > 0.0f;
	if (QI(t0))
	{
		t1 = qc::VR_FlatReload_UnloadFits(xHand) <= 0.0f;
	}
	if (t0 && t1)
	{
		// self.vr_flatrl_full = self.vr_flatrl_full | fbit;
		t1 = QF(QCPP_ADDRESS(G->self, fld::vr_flatrl_full, 212437));
		QCPP_STOREP(QI(t1), QI((float)((int)self->vr_flatrl_full | (int)fbit)));
		// else
		// self.vr_flatrl_full = self.vr_flatrl_full - (self.vr_flatrl_full & fbit);
	}
	else
	{
		t0 = self->vr_flatrl_full - (float)((int)self->vr_flatrl_full & (int)fbit);
		t1 = QF(QCPP_ADDRESS(G->self, fld::vr_flatrl_full, 212444));
		QCPP_STOREP(QI(t1), QI(t0));
		// float ubit = fbit * 16;
	}
	ubit = fbit * 16.0f;
	// if(VR_FlatReload_UnloadFits(xHand) > 0 && !VR_FlatReload_Busy(self, xHand))
	t0 = qc::VR_FlatReload_UnloadFits(xHand) > 0.0f;
	if (QI(t0))
	{
		t1 = !qc::VR_FlatReload_Busy(G->self.ofs (), xHand);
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
	if (QI(t4))
	{
		t12 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		t17 = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
		t12 = !qc::WeaponIdToHolsterable(t12, t17);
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
	hg = qc::VR_Carry_Held(G->self.ofs (), xHand);
	// if(hg != world && hg.vr_hgren)
	if ((hg != G->world.ofs ()) && E(hg)->vr_hgren)
	{
		// gcode = hg.vr_hgren_armed ? 3 : (hg.vr_hgren_multi ? 2 : 1);
		if (E(hg)->vr_hgren_armed != 0.0f)
		{
			ternary_77507 = 3.0f;
		}
		else
		{
			if (E(hg)->vr_hgren_multi != 0.0f)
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
	t4 = qc::VR_FlatPlay(G->self.ofs ()) != 0.0f;
	if (QI(t4))
	{
		// VR_FlatReload_RvEjectFrame(xHand, FALSE);
		qc::VR_FlatReload_RvEjectFrame(xHand, G->cVR_OffHand);
		// VR_FlatReload_EjectFrame(xHand);
		qc::VR_FlatReload_EjectFrame(xHand);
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
		t17 = ((self->weapon * (xHand != G->cVR_OffHand)) + t18) != unl || qc::VRGetEntWeaponClip(G->self.ofs (), xHand) > 0.0f;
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
		t17 = qc::VR_FlatPlay(G->self.ofs ());
		if (t17 != 0.0f)
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_proc_reload);
		}
		procOn = t17 && F(OFS_RETURN);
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
	t17 = qc::VR_FlatReload_ProcIn(G->self.ofs (), xHand) != 0.0f;
	if (QI(t17))
	{
		// VR_FlatReload_ProcFrame(xHand);
		qc::VR_FlatReload_ProcFrame(xHand);
		// return;
		return;
	}
	// if(!VR_FlatReload_Busy(self, xHand))
	t17 = qc::VR_FlatReload_Busy(G->self.ofs (), xHand);
	if (!QI(t17))
	{
		// if(cvar_hget(cvarh_vr_flat_autoreload) && !unl && !VRIsHandWeaponless(self, xHand) && VRGetEntWeaponClip(self, xHand) <= 0 &&
		t17 = qbi::cvar_hget(G->cvarh_vr_flat_autoreload);
		t17 = t17 && (!unl);
		if (QI(t17))
		{
			t22 = !(((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f);
		}
		t17 = (t17 && t22) && qc::VRGetEntWeaponClip(G->self.ofs (), xHand) <= 0.0f;
		if (QI(t17))
		{
			// VR_FlatReload_Can(xHand))
			F(OFS_RETURN) = qc::VR_FlatReload_Can(xHand);
		}
		if (t17 && F(OFS_RETURN))
		{
			// VR_FlatReload_Begin(xHand, "auto: the clip is empty");
			qc::VR_FlatReload_Begin(xHand, QSTR(57327, "auto: the clip is empty"));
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
	t17 = !qc::VR_FlatPlay(G->self.ofs ()) || self->health <= 0.0f;
	if (!QI(t17))
	{
		t27 = xHand == G->cVR_OffHand;
		t30 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * t27)) == 0.0f;
	}
	t17 = (t17 || t30) || qc::VRGetEntWeaponInst(G->self.ofs (), xHand) != inst;
	if (!QI(t17))
	{
		// (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_FOREGRIP_CARRIED))
		t32 = (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->VR_ATT_DAGGER_);
	}
	if (t17 || t32)
	{
		// VR_FlatReload_Stop(xHand, FALSE);
		qc::VR_FlatReload_Stop(xHand, G->cVR_OffHand);
		// VR_FlatReload_HandName(xHand), time - at, VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand),
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
		t17 = G->time - at;
		t32 = F(OFS_RETURN);
		t39 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
		// VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
		t37 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), xHand);
		t38 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57328, "flat reload: %s hand cancelled: the weapon changed (%.2f s; ..."), t32, t17, t39, t37, t38, F(OFS_RETURN)));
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
	if (QI(t17))
	{
		t32 = at + qc::VR_FlatReload_DownTime();
		t32 = G->time >= (t32 - 0.00100000005f);
	}
	if (t17 && t32)
	{
		// VR_FlatReload_EjectNow(xHand, "fired empty, reloading");
		qc::VR_FlatReload_EjectNow(xHand, QSTR(57329, "fired empty, reloading"));
		// VR_FlatReload_RvEjectFrame(xHand, TRUE);
		qc::VR_FlatReload_RvEjectFrame(xHand, G->TRUE_);
		// vr_flatreload_go = TRUE;
		G->vr_flatreload_go = G->TRUE_;
		// VRTryReloadWeapon(self, xHand, VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand));
		t41 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		qc::VRTryReloadWeapon(G->self.ofs (), xHand, t41, (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand)));
		// vr_flatreload_go = FALSE;
		G->vr_flatreload_go = G->cVR_OffHand;
		// float f = VRGetEntWeaponFlags(self, xHand);
		f = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
		// if((f & QVR_WPNFLAG_NOMAG) && VRGetEntWeaponClip(self, xHand) > 0)
		t47 = (float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		t48 = t47 != 0.0f;
		if (QI(t48))
		{
			t48 = qc::VRGetEntWeaponClip(G->self.ofs (), xHand) > 0.0f;
		}
		if (t47 && t48)
		{
			// VR_Reload_MagOutRelease(self, xHand, "flat-screen play: the reload"); // (the nail pistol's, still sliding out)
			qc::VR_Reload_MagOutRelease(G->self.ofs (), xHand, QSTR(57289, "flat-screen play: the reload"));
			// VRSetEntWeaponFlags(self, xHand, f - QVR_WPNFLAG_NOMAG);
			qc::VRSetEntWeaponFlags(G->self.ofs (), xHand, f - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// VR_Reload_Sound(self, VRGetGunChannel(xHand), "vr/reload_mag_in.wav", 1);
			qc::VR_Reload_Sound(G->self.ofs (), (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(54700, "vr/reload_mag_in.wav"), 1.0f);
			// dprint(sprintf("flat reload: %s hand: a new magazine seated (clip %g)\n", VR_FlatReload_HandName(xHand),
			I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
			// VRGetEntWeaponClip(self, xHand)));
			t49 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57330, "flat reload: %s hand: a new magazine seated (clip %g)\n"), t49, F(OFS_RETURN)));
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
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
		// time - at, VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
		t49 = G->time - at;
		t50 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
		t51 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), xHand);
		t52 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57331, "flat reload: %s hand at the hip (%.2f s): clip %g of %g, sto..."), t50, t49, t51, t52, F(OFS_RETURN)));
	}
	// float closeAt = min(max(0, cvar_hget(cvarh_vr_flat_reload_close_delay)), VR_FlatReload_HoldTime() + VR_FlatReload_UpTime() * 0.5);
	t49 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_reload_close_delay));
	t50 = qc::VR_FlatReload_HoldTime();
	t51 = qc::VR_FlatReload_UpTime() * 0.5f;
	closeAt = qbi::min_(t49, t50 + t51);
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
	if (QI(t49))
	{
		t49 = at + qc::VR_FlatReload_DownTime();
		t49 = G->time >= ((t49 + closeAt) - 0.00100000005f);
	}
	if (ternary_77522 && t49)
	{
		// VR_FlatReload_Shut(xHand, "the reload");
		qc::VR_FlatReload_Shut(xHand, QSTR(57332, "the reload"));
	}
	// if(time >= at + VR_FlatReload_DownTime() + VR_FlatReload_HoldTime() + VR_FlatReload_UpTime() - 0.001)
	t49 = at + qc::VR_FlatReload_DownTime();
	t49 = t49 + qc::VR_FlatReload_HoldTime();
	t49 = t49 + qc::VR_FlatReload_UpTime();
	if (G->time >= (t49 - 0.00100000005f))
	{
		// VR_FlatReload_Stop(xHand, TRUE);
		qc::VR_FlatReload_Stop(xHand, G->TRUE_);
		// dprint(sprintf("flat reload: %s hand done (%.2f s): clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand), time - at,
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
		t49 = G->time - at;
		// VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
		t50 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
		t51 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), xHand);
		t52 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_FlatReload_Storage(xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57333, "flat reload: %s hand done (%.2f s): clip %g of %g, storage %..."), t50, t49, t51, t52, F(OFS_RETURN)));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FlatReload_Bit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_Bit (F(OFS_PARM0));
}
void VR_FlatReload_HandName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_FlatReload_HandName (F(OFS_PARM0));
}
void VR_FlatReload_NewGameCycles ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_NewGameCycles ();
}
void VR_FlatReload_Busy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_Busy (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_FlatReload_DownTime ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_DownTime ();
}
void VR_FlatReload_HoldTime ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_HoldTime ();
}
void VR_FlatReload_UpTime ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_UpTime ();
}
void VR_FlatReload_Storage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_Storage (F(OFS_PARM0));
}
void VR_FlatReload_Can ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_Can (F(OFS_PARM0));
}
void VR_FlatReload_SsgBreaks ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_SsgBreaks (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_FlatReload_MagEjects ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_MagEjects (F(OFS_PARM0));
}
void VR_FlatReload_RevolverOpens ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_RevolverOpens (F(OFS_PARM0));
}
void VR_FlatReload_EjectWanted ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_EjectWanted (F(OFS_PARM0));
}
void VR_FlatReload_SetDue ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_SetDue (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_RvOpen ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_RvOpen (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_RvEjectFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_RvEjectFrame (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_EjectNow ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_EjectNow (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_EjectFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_EjectFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatReload_Shut ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_Shut (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_Start ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_Start (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_Stop ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_Stop (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_ProcBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_ProcBit (F(OFS_PARM0));
}
void VR_FlatReload_ProcIn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_ProcIn (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_FlatReload_ProcHolds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_ProcHolds (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_FlatReload_ProcKind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_ProcKind (F(OFS_PARM0));
}
void VR_FlatReload_ProcWanted ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_ProcWanted (F(OFS_PARM0));
}
void VR_FlatReload_ProcPutBack ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_ProcPutBack (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_ProcStart ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_ProcStart (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_ProcStop ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_ProcStop (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_FlatReload_ProcCancelAll ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_ProcCancelAll (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatReload_ProcEjectHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_ProcEjectHand (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_FlatReload_ProcTake ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_ProcTake ();
	QCPP_DONEG();
}
void VR_FlatReload_ProcGun ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_ProcGun ();
}
void VR_FlatReload_ProcEject ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_ProcEject ();
	QCPP_DONEG();
}
void VR_FlatReload_ProcOpen ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_ProcOpen ();
	QCPP_DONEG();
}
void VR_FlatReload_ProcCloseHand ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_ProcCloseHand (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_ProcClose ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_ProcClose ();
	QCPP_DONEG();
}
void VR_FlatReload_CloseDueFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_CloseDueFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatReload_ProcFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_ProcFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatReload_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_Begin (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatReload_Key ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_Key ();
	QCPP_DONEG();
}
void VR_FlatReload_CycleOut ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_CycleOut (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_FlatReload_Unloadable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_Unloadable (F(OFS_PARM0));
}
void VR_FlatReload_UnloadFits ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_UnloadFits (F(OFS_PARM0));
}
void VR_FlatReload_ClipBack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatReload_ClipBack (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_FlatReload_CycleIn ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_CycleIn (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatReload_AmmoSwitch ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_AmmoSwitch (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatReload_HandFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_HandFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatReload_HandFrameOn ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatReload_HandFrameOn (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
