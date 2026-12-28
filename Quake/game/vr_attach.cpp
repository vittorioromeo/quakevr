// vr_attach.cpp -- the game code of QuakeC's vr_attach.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_shared_world.hpp"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_attach.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_mpwpnhands.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_att_fresh = 1914;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Attach_PropKind = 1541;
constexpr int VR_Attach_HeldDagger = 1542;
constexpr int VR_Attach_MuzzleOf = 1543;
constexpr int VR_Attach_Ammo = 1544;
constexpr int VR_Attach_HandModel = 1545;
constexpr int VR_Attach_CanTake = 1546;
constexpr int VR_Attach_HandPoint = 1547;
constexpr int VR_Attach_Way = 1548;
constexpr int VR_Attach_TipOf = 1549;
constexpr int VR_Attach_Put = 1550;
constexpr int VR_Attach_PutDagger = 1551;
constexpr int VR_Attach_TakeOff = 1552;
constexpr int VR_Attach_Frame = 1553;
constexpr int VR_Attach_Key = 1554;
constexpr int VR_Attach_Carried = 1555;
constexpr int VR_Attach_Pack = 1556;
constexpr int VR_Attach_Unpack = 1557;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm attach_dagger_g_off_weapon_g {55087}; // "attach: dagger #%g off weapon #%g into hand %g\n"
constexpr game::StrImm attach_dagger_g_on_weapon_g {55086}; // "attach: dagger #%g on weapon #%g (hand %g)\n"
constexpr game::StrImm attach_kind_g_off_weapon_g {55088}; // "attach: kind %g off weapon #%g into hand %g\n"
constexpr game::StrImm attach_kind_g_on_weapon_g {55085}; // "attach: kind %g on weapon #%g (hand %g)\n"
constexpr game::StrImm attach_nothing_to_put_on_or {55089}; // "attach: nothing to put on or take off\n"
constexpr game::StrImm vr_bayonet {55084}; // "vr_bayonet"
constexpr game::StrImm vr_reload_mag_in_wav {54700}; // "vr/reload_mag_in.wav"
constexpr game::StrImm vr_reload_mag_out_wav {54701}; // "vr/reload_mag_out.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_attach.qc:36
float VR_Attach_PropKind (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_PropKind);
	float ternary;
	int t1 = I (80345); // (read before written on a path: the VM's slot)
	bool t0;
	// return (e != world && e.classname == "vr_bayonet") ? VR_ATT_BAYONET : 0;
	t0 = e != G->world;
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_bayonet));
	}
	if (t0 && QF (t1))
	{
		ternary = qk::VR_ATT_BAYONET;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_attach.qc:42
float VR_Attach_HeldDagger (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_HeldDagger);
	float t9 = F (80353); // (read before written on a path: the VM's slot)
	float f, t4;
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand));
	// return cvar_hget(cvarh_vr_attach_daggers) && VRGetEntWeapon(p, xHand) == WID_SWORD &&
	t4 = qbi::cvar_hget (G->cvarh_vr_attach_daggers);
	if (t4 != 0.0f)
	{
		t9 = ((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == 13.0f;
	}
	t4 = t4 && t9;
	if (QI (t4))
	{
		// VR_ADMelee_Kind(f) == VR_SWORDKIND_DAGGER && !(f & QVR_WPNFLAG_FOREGRIP_CARRIED);
		F (OFS_RETURN) = qc::VR_ADMelee_Kind (f);
		t9 = F (OFS_RETURN) == qk::VR_SWORDKIND_DAGGER;
	}
	t4 = t4 && t9;
	if (QI (t4))
	{
		t9 = !(float)((int)f & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
	}
	return t4 && t9;
}

// vr_attach.qc:50
glm::vec3 VR_Attach_MuzzleOf (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_MuzzleOf);
	glm::vec3 m, ternary, ternary_77507;
	// vector m = xHand == cVR_OffHand ? p.offmuzzlepos : p.muzzlepos;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (p)->offmuzzlepos;
	}
	else
	{
		ternary = E (p)->muzzlepos;
	}
	m = ternary;
	// return m != '0 0 0' ? m : VRGetEntHandPos(p, xHand);
	if (qvne (m, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary_77507 = m;
		return ternary_77507;
	}
	ternary_77507 = (E (p)->handpos * float (xHand != qk::cVR_OffHand)) +
	                (E (p)->offhandpos * float (xHand == qk::cVR_OffHand));
	return ternary_77507;
}

// vr_attach.qc:57
void VR_Attach_Ammo (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Ammo);
	// entity oldSelf = self;
	// self = p;
	const SelfScope selfScope (p);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo (game::self ());
	// self = oldSelf;
	// };
}

// vr_attach.qc:69
Str VR_Attach_HandModel (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_HandModel);
	float t6, t9;
	// return AD_WeaponModel(VRGetEntWeapon(p, xHand), VRGetEntWeaponFlags(p, xHand), VRGetEntWeaponInst(p, xHand));
	t6 = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	t9 = (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand));
	return qc::AD_WeaponModel (t6, t9, Ent (QI (qc::VRGetEntWeaponInst (p, xHand).bits ())));
}

// vr_attach.qc:76
float VR_Attach_CanTake (Ent p, float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_CanTake);
	float t11 = F (80380); // (read before written on a path: the VM's slot)
	float t10;
	int inst;
	glm::vec3 fits;
	// entity inst = VRGetEntWeaponInst(p, xHand);
	inst = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	// if(xKind <= 0 || inst == world || inst.wi_attach || VRIsHandWeaponless(p, xHand) ||
	t10 = (xKind <= 0.0f) || (inst == G->world.ofs ());
	t10 = (t10 || E (inst)->wi_attach) ||
	      ((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f;
	if (!QI (t10))
	{
		// (VRGetEntWeaponFlags(p, xHand) & QVR_WPNFLAG_FOREGRIP_CARRIED))
		t11 = (float)((int)((E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
		                    (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand))) &
		              (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
	}
	if (t10 || t11)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector fits = attachinfo(VR_Attach_HandModel(p, xHand), xKind, 0);
	fits = bi::attachinfo (Str (QI (qc::VR_Attach_HandModel (p, xHand).bits ())), xKind, 0.0f);
	// return fits_x > 0;
	return fits.x > 0.0f;
}

// vr_attach.qc:90
glm::vec3 VR_Attach_HandPoint (Ent p, float xHand, float xKind, float xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_HandPoint);
	float side, ternary;
	glm::vec3 d, m, oldF, oldR, oldU, w, v3;
	// vector d = attachinfo(VR_Attach_HandModel(p, xHand), xKind, xWhat);
	d = bi::attachinfo (Str (QI (qc::VR_Attach_HandModel (p, xHand).bits ())), xKind, xWhat);
	// vector m = VR_Attach_MuzzleOf(p, xHand);
	m = qc::VR_Attach_MuzzleOf (p, xHand);
	// vector oldF = v_forward, oldR = v_right, oldU = v_up;
	oldF = G->v_forward;
	oldR = G->v_right;
	oldU = G->v_up;
	// makevectors(VRGetEntHandRot(p, xHand));
	bi::makevectors (
	    (E (p)->handrot * float (xHand != qk::cVR_OffHand)) + (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)));
	// float side = xHand == cVR_OffHand ? 1 : -1; // (left: -right; the off hand's mirrored)
	if (xHand == qk::cVR_OffHand)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = -1.0f;
	}
	side = ternary;
	// vector w = m + v_forward * d_x + v_right * (d_y * side) + v_up * d_z;
	v3 = (m + (G->v_forward * d.x)) + (G->v_right * (d.y * side));
	w = v3 + (G->v_up * d.z);
	// v_forward = oldF;
	G->v_forward = oldF;
	// v_right = oldR;
	G->v_right = oldR;
	// v_up = oldU;
	G->v_up = oldU;
	// return w;
	return w;
}

// vr_attach.qc:105
glm::vec3 VR_Attach_Way (Ent p, float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Way);
	glm::vec3 v0;
	// return normalize(VR_Attach_HandPoint(p, xHand, xKind, 2) - VR_Attach_HandPoint(p, xHand, xKind, 1));
	v0 = qc::VR_Attach_HandPoint (p, xHand, xKind, 2.0f);
	return qbi::normalize (v0 - qc::VR_Attach_HandPoint (p, xHand, xKind, 1.0f));
}

// vr_attach.qc:111
glm::vec3 VR_Attach_TipOf (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_TipOf);
	// return VR_Attach_HandPoint(p, xHand, VR_Attach_Hand(p, xHand), 2);
	return qc::VR_Attach_HandPoint (p, xHand, qc::VR_Attach_Hand (p, xHand), 2.0f);
}

// vr_attach.qc:117
void VR_Attach_Put (Ent p, float xGunHand, Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Put);
	float kind, t0;
	int inst;
	// entity inst = VRGetEntWeaponInst(p, xGunHand);
	inst = qc::VRGetEntWeaponInst (p, xGunHand).ofs ();
	// float kind = VR_Attach_PropKind(xProp);
	kind = qc::VR_Attach_PropKind (xProp);
	// if(inst == world || !kind)
	if ((inst == G->world.ofs ()) || (!kind))
	{
		// return;
		return;
	}
	// inst.wi_attach = kind;
	Ent (inst).set (&qfields::wi_attach, kind);
	// sysbayonet (B Embed 9): the loose bayonet's record (its blood's id, its heat) kept on the gun's while it is fitted,
	// as a dagger's is; the prop itself goes (no rigid body or classname left to find), made again on it taken off
	Ent (inst).set (&qfields::wi_attach_inst, E (xProp)->weaponinst);
	xProp.set (&qfields::weaponinst, G->world);
	// VR_Carry_Forget(xProp);
	qc::VR_Carry_Forget (xProp);
	// remove(xProp);
	bi::remove (xProp);
	// sound(p, CHAN_AUTO, "vr/reload_mag_in.wav", 1, ATTN_NORM);
	qc::sound (p, qk::CHAN_AUTO, qstr::vr_reload_mag_in_wav, 1.0f, qk::ATTN_NORM);
	// vr_att_attached = vr_att_attached + 1;
	G->vr_att_attached = G->vr_att_attached + 1.0f;
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("attach: kind %g on weapon #%g (hand %g)\n", kind, inst.wi_uid, xGunHand));
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (bi::sprintf (qstr::attach_kind_g_on_weapon_g, kind, E (inst)->wi_uid, xGunHand));
	}
	// };
}

// vr_attach.qc:135
void VR_Attach_PutDagger (Ent p, float xGunHand, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_PutDagger);
	float t0;
	int inst, d;
	// entity inst = VRGetEntWeaponInst(p, xGunHand);
	inst = qc::VRGetEntWeaponInst (p, xGunHand).ofs ();
	// if(inst == world)
	if (inst == G->world.ofs ())
	{
		// return;
		return;
	}
	// entity d = VRGetEntWeaponInst(p, xHand);
	d = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	// inst.wi_attach = VR_ATT_DAGGER;
	Ent (inst).set (&qfields::wi_attach, qk::VR_ATT_DAGGER);
	// inst.wi_attach_inst = d;
	Ent (inst).set (&qfields::wi_attach_inst, Ent (d));
	// VRSetHandEmpty(p, xHand);
	qc::VRSetHandEmpty (p, xHand);
	// VR_Attach_Ammo(p);
	qc::VR_Attach_Ammo (p);
	// sound(p, CHAN_AUTO, "vr/reload_mag_in.wav", 1, ATTN_NORM);
	qc::sound (p, qk::CHAN_AUTO, qstr::vr_reload_mag_in_wav, 1.0f, qk::ATTN_NORM);
	// vr_att_attached = vr_att_attached + 1;
	G->vr_att_attached = G->vr_att_attached + 1.0f;
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("attach: dagger #%g on weapon #%g (hand %g)\n", d.wi_uid, inst.wi_uid, xGunHand));
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (bi::sprintf (qstr::attach_dagger_g_on_weapon_g, E (d)->wi_uid, E (inst)->wi_uid, xGunHand));
	}
	// };
}

// vr_attach.qc:158
void VR_Attach_TakeOff (Ent p, float xHand, float xByKey)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_TakeOff);
	float g_, kind, ternary, fb, ternary_77509, ternary_77518, t2;
	int inst, d, ternary_77507, e, t4;
	glm::vec3 at, a;
	// float g = VRGetOtherHand(xHand);
	g_ = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	// entity inst = VRGetEntWeaponInst(p, g);
	inst = qc::VRGetEntWeaponInst (p, g_).ofs ();
	// float kind = inst != world ? inst.wi_attach : 0;
	if (inst != G->world.ofs ())
	{
		ternary = E (inst)->wi_attach;
	}
	else
	{
		ternary = 0.0f;
	}
	kind = ternary;
	// if(kind == VR_ATT_DAGGER)
	if (kind == qk::VR_ATT_DAGGER)
	{
		// entity d = inst.wi_attach_inst != world ? inst.wi_attach_inst : WeaponInst_New(0);
		if (E (inst)->wi_attach_inst != G->world)
		{
			ternary_77507 = E (inst)->wi_attach_inst.ofs ();
		}
		else
		{
			ternary_77507 = qc::WeaponInst_New (0.0f).ofs ();
		}
		d = ternary_77507;
		// inst.wi_attach_inst = world;
		Ent (inst).set (&qfields::wi_attach_inst, G->world);
		// inst.wi_attach = 0;
		Ent (inst).set (&qfields::wi_attach, 0.0f);
		// VRSetEntWeapon(p, xHand, WID_SWORD);
		qc::VRSetEntWeapon (p, xHand, 13.0f);
		// VRSetEntWeaponFlags(p, xHand, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER));
		qc::VRSetEntWeaponFlags (p, xHand, qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER));
		// VRSetEntWeaponInst(p, xHand, WeaponInst_Owned(p, WID_SWORD, d));
		qc::VRSetEntWeaponInst (p, xHand, Ent (QI (qc::WeaponInst_Owned (p, 13.0f, Ent (d)).bits ())));
		// float fb = xHand == cVR_MainHand ? 2 : 1;
		if (xHand == qk::cVR_MainHand)
		{
			ternary_77509 = 2.0f;
		}
		else
		{
			ternary_77509 = 1.0f;
		}
		fb = ternary_77509;
		// p.vr_att_fresh = p.vr_att_fresh | fb;
		p.set (&qfields::vr_att_fresh, (float)((int)E (p)->vr_att_fresh | (int)fb));
		// VR_Attach_Ammo(p);
		qc::VR_Attach_Ammo (p);
		// sound(p, CHAN_AUTO, "vr/reload_mag_out.wav", 1, ATTN_NORM);
		qc::sound (p, qk::CHAN_AUTO, qstr::vr_reload_mag_out_wav, 1.0f, qk::ATTN_NORM);
		// vr_att_detached = vr_att_detached + 1;
		G->vr_att_detached = G->vr_att_detached + 1.0f;
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("attach: dagger #%g off weapon #%g into hand %g\n", d.wi_uid, inst.wi_uid, xHand));
		t2 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t2))
		{
			bi::dprint (bi::sprintf (qstr::attach_dagger_g_off_weapon_g, E (d)->wi_uid, E (inst)->wi_uid, xHand));
		}
		// return;
		return;
	}
	// if(kind != VR_ATT_BAYONET)
	if (kind != qk::VR_ATT_BAYONET)
	{
		// return;
		return;
	}
	// vector at = VR_Attach_HandPoint(p, g, kind, 1);
	at = qc::VR_Attach_HandPoint (p, g_, kind, 1.0f);
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// setorigin(e, at);
	bi::setorigin (Ent (e), at);
	// sysbayonet (B Embed 9): the bayonet's own record back on it (its blood, its heat), else vr_bayonet makes one
	Ent (e).set (&qfields::weaponinst, E (inst)->wi_attach_inst);
	Ent (inst).set (&qfields::wi_attach_inst, G->world);
	// entity oldSelf = self;
	// self = e;
	{
		const SelfScope selfScope {Ent (e)};
		// vr_bayonet(); // (it lies where it is put below: its spawn's drop to the floor undone)
		qc::vr_bayonet (game::self ());
		// self = oldSelf;
	}
	// vector a = VRGetEntHandRot(p, xByKey ? xHand : g);
	if (xByKey != 0.0f)
	{
		ternary_77518 = xHand;
	}
	else
	{
		ternary_77518 = g_;
	}
	a = (E (p)->handrot * float (ternary_77518 != 0.0f)) + (E (p)->offhandrot * float (ternary_77518 == 0.0f));
	// a_x = -a_x; // (an entity's pitch)
	a.x = 0.0f - a.x;
	// e.angles = a;
	Ent (e).set (&qfields::angles, a);
	// setorigin(e, at);
	bi::setorigin (Ent (e), at);
	// inst.wi_attach = 0;
	Ent (inst).set (&qfields::wi_attach, 0.0f);
	// e.vr_att_fresh = TRUE; // (VR_Attach_Frame: not on again before it leaves the mount)
	Ent (e).set (&qfields::vr_att_fresh, 1.0f);
	// VR_Carry_Start(p, xHand, e);
	qc::VR_Carry_Start (p, xHand, Ent (e));
	// sound(p, CHAN_AUTO, "vr/reload_mag_out.wav", 1, ATTN_NORM);
	qc::sound (p, qk::CHAN_AUTO, qstr::vr_reload_mag_out_wav, 1.0f, qk::ATTN_NORM);
	// vr_att_detached = vr_att_detached + 1;
	G->vr_att_detached = G->vr_att_detached + 1.0f;
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("attach: kind %g off weapon #%g into hand %g\n", kind, inst.wi_uid, xHand));
	t4 = QI (qbi::cvar_hget (G->cvarh_developer) != 0.0f);
	if (t4)
	{
		bi::dprint (bi::sprintf (qstr::attach_kind_g_off_weapon_g, kind, E (inst)->wi_uid, xHand));
	}
	// };
}

// mpwpnhands: VR_Attach_Frame run again with another player's gun on a hand (mpwpnAttachFrame's call): no second look.
qvr::seat::SharedWorld<bool, qvr::seat::Replication::Authoritative> attachMpwpnBracketedStorage {"attachment context"};
bool& attachMpwpnBracketed ()
{
	return attachMpwpnBracketedStorage.get ();
}
constexpr float attachMpwpnGate = 32.0f; // units from a held gun's muzzle a hand's bayonet, dagger or reach looks at it

// mpwpnhands (his words: "attaching a bayonet to your own gun or to another player's gun"): a hand of `p` with a bayonet
// (a prop) or a dagger at the muzzle of a gun another player holds that takes it, or empty at one wearing an
// attachment: VR_Attach_Frame with that gun on `p`'s other hand (put on, taken off: its record's wi_attach). His own
// gun's muzzle nearer: his own.
bool mpwpnAttachFrame (Ent p)
{
	QCPP_VM ();
	if (attachMpwpnBracketed () || qc::mpwpnActive () || !qc::mpwpnHandsOn () || !((int)E (p)->flags & (int)qk::FL_CLIENT))
		return false;
	for (int i = 0; i < 2; i++)
	{
		const float h = i ? 1.0f : 0.0f;
		const float g = i ? 0.0f : 1.0f;
		const Ent c = qc::VR_Carry_Held (p, h);
		const float kind = qc::VR_Attach_PropKind (c);
		const bool dagger = qc::VR_Attach_HeldDagger (p, h) != 0.0f;
		const bool empty = c == G->world && qc::VRIsHandEmpty (p, h) != 0.0f;
		if (!kind && !dagger && !empty)
			continue;
		const glm::vec3 at = kind     ? E (c)->origin
		                     : dagger ? qc::VR_Attach_MuzzleOf (p, h)
		                              : (i ? E (p)->handpos : E (p)->offhandpos);
		const qc::PlayerGun pg = qc::mpwpnNearest (p, at, attachMpwpnGate, 2);
		if (pg.q == G->world)
			continue;
		const bool fits = kind     ? qc::VR_Attach_CanTake (pg.q, pg.hand, kind) != 0.0f
		                  : dagger ? qc::VR_Attach_CanTake (pg.q, pg.hand, qk::VR_ATT_DAGGER) != 0.0f
		                           : qc::VR_Attach_Hand (pg.q, pg.hand) != 0.0f;
		const bool ownGun = (i ? E (p)->weapon2 : E (p)->weapon) != 0.0f;
		if (!fits || (ownGun && qbi::vlen (qc::VR_Attach_MuzzleOf (p, g) - at) < pg.dist))
			continue;
		{
			const qc::PlayerGunOnHand on (p, g, pg.q, pg.hand);
			attachMpwpnBracketed () = true;
			qc::VR_Attach_Frame (p);
			attachMpwpnBracketed () = false;
		}
		return true;
	}
	return false;
}

// vr_attach.qc:208
void VR_Attach_Frame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Frame);
	if (!attachMpwpnBracketed () && mpwpnAttachFrame (p))
		return; // (mpwpnhands: a hand at another player's gun this frame)
	float t4 = F (77551); // (read before written on a path: the VM's slot)
	float h, g_, kind, along, bit, ternary, dgap, grip, was, ternary_77531, sec, ternary_77533, secWas, ternary_77535,
	    pull, t2, t3, t6, t7;
	int c, ternary_77537;
	glm::vec3 at, oldF, oldR, oldU, ca, cf, dt, v3, v6;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// float g = VRGetOtherHand(h);
		g_ = (0.0f * (h != qk::cVR_OffHand)) + (h == qk::cVR_OffHand);
		// entity c = VR_Carry_Held(p, h);
		c = qc::VR_Carry_Held (p, h).ofs ();
		// float kind = VR_Attach_PropKind(c);
		kind = qc::VR_Attach_PropKind (Ent (c));
		// if(kind && !c.carry_2h && VR_Attach_CanTake(p, g, kind))
		t2 = kind != 0.0f;
		if (QI (t2))
		{
			t2 = !E (c)->carry_2h;
		}
		t2 = kind && t2;
		if (QI (t2))
		{
			F (OFS_RETURN) = qc::VR_Attach_CanTake (p, g_, kind);
		}
		if (t2 && F (OFS_RETURN))
		{
			// vector at = VR_Attach_HandPoint(p, g, kind, 1);
			at = qc::VR_Attach_HandPoint (p, g_, kind, 1.0f);
			// if(c.vr_att_fresh && vlen(c.origin - at) > 2 * cvar_hget(cvarh_vr_attach_snap_radius))
			t2 = E (c)->vr_att_fresh;
			t3 = t2 != 0.0f;
			if (QI (t3))
			{
				t3 = qbi::vlen (E (c)->origin - at);
				t4 = 2.0f * qbi::cvar_hget (G->cvarh_vr_attach_snap_radius);
				t3 = t3 > t4;
			}
			if (t2 && t3)
			{
				// c.vr_att_fresh = FALSE;
				Ent (c).set (&qfields::vr_att_fresh, 0.0f);
			}
			// if(!c.vr_att_fresh && vlen(c.origin - at) <= cvar_hget(cvarh_vr_attach_snap_radius))
			t2 = !E (c)->vr_att_fresh;
			if (QI (t2))
			{
				t3 = qbi::vlen (E (c)->origin - at);
				t3 = t3 <= qbi::cvar_hget (G->cvarh_vr_attach_snap_radius);
			}
			if (t2 && t3)
			{
				// vector oldF = v_forward, oldR = v_right, oldU = v_up;
				oldF = G->v_forward;
				oldR = G->v_right;
				oldU = G->v_up;
				// vector ca = c.angles;
				ca = E (c)->angles;
				// ca_x = -ca_x;
				ca.x = 0.0f - ca.x;
				// makevectors(ca);
				bi::makevectors (ca);
				// vector cf = v_forward;
				cf = G->v_forward;
				// v_forward = oldF;
				G->v_forward = oldF;
				// v_right = oldR;
				G->v_right = oldR;
				// v_up = oldU;
				G->v_up = oldU;
				// float along = cf * VR_Attach_Way(p, g, kind);
				along = qdot (cf, qc::VR_Attach_Way (p, g_, kind));
				// if(along >= cos(cvar_hget(cvarh_vr_attach_snap_angle) * 0.0174533))
				t2 = along >= qbi::cos (qbi::cvar_hget (G->cvarh_vr_attach_snap_angle) * 0.0174532998f);
				if (QI (t2))
				{
					// VR_Attach_Put(p, g, c);
					qc::VR_Attach_Put (p, g_, Ent (c));
				}
				// float bit = h == cVR_MainHand ? 2 : 1;
			}
		}
		if (h == qk::cVR_MainHand)
		{
			ternary = 2.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		bit = ternary;
		// if(VR_Attach_HeldDagger(p, h) && VR_Attach_CanTake(p, g, VR_ATT_DAGGER))
		t2 = qc::VR_Attach_HeldDagger (p, h);
		if (t2 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Attach_CanTake (p, g_, qk::VR_ATT_DAGGER);
		}
		if (t2 && F (OFS_RETURN))
		{
			// vector dt = VR_Attach_MuzzleOf(p, h);
			dt = qc::VR_Attach_MuzzleOf (p, h);
			// float dgap = vlen(dt - VR_Attach_HandPoint(p, g, VR_ATT_DAGGER, 2));
			dgap = qbi::vlen (dt - qc::VR_Attach_HandPoint (p, g_, qk::VR_ATT_DAGGER, 2.0f));
			// if((p.vr_att_fresh & bit) && dgap > 2 * cvar_hget(cvarh_vr_attach_snap_radius))
			t2 = (float)((int)E (p)->vr_att_fresh & (int)bit);
			t3 = t2 != 0.0f;
			if (QI (t3))
			{
				t3 = 2.0f * qbi::cvar_hget (G->cvarh_vr_attach_snap_radius);
				t3 = dgap > t3;
			}
			if (t2 && t3)
			{
				// p.vr_att_fresh = p.vr_att_fresh - bit;
				t3 = QF (QCPP_ADDRESS (p, fld::vr_att_fresh, 139958));
				QCPP_STOREP (QI (t3), QI (E (p)->vr_att_fresh - bit));
			}
			// if(!(p.vr_att_fresh & bit) && dgap <= cvar_hget(cvarh_vr_attach_snap_radius) &&
			t2 = !(float)((int)E (p)->vr_att_fresh & (int)bit);
			if (QI (t2))
			{
				t3 = dgap <= qbi::cvar_hget (G->cvarh_vr_attach_snap_radius);
			}
			t2 = t2 && t3;
			if (QI (t2))
			{
				// normalize(dt - VRGetEntHandPos(p, h)) * VR_Attach_Way(p, g, VR_ATT_DAGGER) >=
				QSETV (OFS_RETURN,
				       qbi::normalize (dt - ((E (p)->handpos * float (h != qk::cVR_OffHand)) +
				                             (E (p)->offhandpos * float (h == qk::cVR_OffHand)))));
				v3 = QV (OFS_RETURN);
				t4 = qdot (v3, qc::VR_Attach_Way (p, g_, qk::VR_ATT_DAGGER));
				// cos(cvar_hget(cvarh_vr_attach_snap_angle) * 0.0174533))
				t4 = t4 >= qbi::cos (qbi::cvar_hget (G->cvarh_vr_attach_snap_angle) * 0.0174532998f);
			}
			if (t2 && t4)
			{
				// VR_Attach_PutDagger(p, g, h);
				qc::VR_Attach_PutDagger (p, g_, h);
			}
			// else if(!VR_Attach_HeldDagger(p, h))
		}
		else
		{
			t2 = qc::VR_Attach_HeldDagger (p, h);
			if (!QI (t2))
			{
				// p.vr_att_fresh = p.vr_att_fresh - (p.vr_att_fresh & bit); // (let go of: fresh no more)
				t2 = E (p)->vr_att_fresh - (float)((int)E (p)->vr_att_fresh & (int)bit);
				p.set (&qfields::vr_att_fresh, t2);
			}
			// float grip = VR_HandGrabUtil_IsHandGrabbing(p, h);
		}
		t6 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
		t7 = h != qk::cVR_OffHand;
		grip = (t6 * t7) +
		       ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand));
		// float was = p.vr_att_grip & bit;
		was = (float)((int)E (p)->vr_att_grip & (int)bit);
		// p.vr_att_grip = grip ? (p.vr_att_grip | bit) : (p.vr_att_grip - (p.vr_att_grip & bit));
		if (grip != 0.0f)
		{
			ternary_77531 = (float)((int)E (p)->vr_att_grip | (int)bit);
		}
		else
		{
			ternary_77531 = E (p)->vr_att_grip - (float)((int)E (p)->vr_att_grip & (int)bit);
		}
		p.set (&qfields::vr_att_grip, ternary_77531);
		// float sec = VRHasBit(p.vrbits0, h == cVR_MainHand ? QVR_VRBITS0_MAINHAND_SECONDARY : QVR_VRBITS0_OFFHAND_SECONDARY);
		if (h == qk::cVR_MainHand)
		{
			ternary_77533 = qk::QVR_VRBITS0_MAINHAND_SECONDARY;
		}
		else
		{
			ternary_77533 = qk::QVR_VRBITS0_OFFHAND_SECONDARY;
		}
		t4 = (float)((int)E (p)->vrbits0 & (int)ternary_77533);
		sec = !(!t4);
		// float secWas = p.vr_att_sec & bit;
		secWas = (float)((int)E (p)->vr_att_sec & (int)bit);
		// p.vr_att_sec = sec ? (p.vr_att_sec | bit) : (p.vr_att_sec - (p.vr_att_sec & bit));
		if (sec != 0.0f)
		{
			ternary_77535 = (float)((int)E (p)->vr_att_sec | (int)bit);
		}
		else
		{
			t6 = (float)((int)E (p)->vr_att_sec & (int)bit);
			ternary_77535 = E (p)->vr_att_sec - t6;
		}
		p.set (&qfields::vr_att_sec, ternary_77535);
		// float pull = cvar_hget(cvarh_vr_attach_pull_button) ? (grip && sec && !secWas) : (grip && !was);
		t2 = qbi::cvar_hget (G->cvarh_vr_attach_pull_button) != 0.0f;
		if (QI (t2))
		{
			t6 = !secWas;
			ternary_77537 = QI ((grip && sec) && t6);
		}
		else
		{
			ternary_77537 = QI (grip && (!was));
		}
		pull = QF (ternary_77537);
		// if(pull && VR_Attach_Hand(p, g) && VRIsHandEmpty(p, h) && VR_Carry_Held(p, h) == world &&
		if (pull != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Attach_Hand (p, g_);
		}
		t2 = (pull && F (OFS_RETURN)) && qc::VRIsHandEmpty (p, h);
		if (QI (t2))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, h).ofs ();
			t6 = I (OFS_RETURN) == G->world.ofs ();
		}
		t2 = t2 && t6;
		if (QI (t2))
		{
			// vlen(VRGetEntHandPos(p, h) - VR_Attach_HandPoint(p, g, VR_Attach_Hand(p, g), 1)) <= cvar_hget(cvarh_vr_attach_pull_radius))
			v6 = (E (p)->handpos * float (h != qk::cVR_OffHand)) + (E (p)->offhandpos * float (h == qk::cVR_OffHand));
			F (OFS_RETURN) = qc::VR_Attach_Hand (p, g_);
			F (OFS_RETURN) = qbi::vlen (v6 - qc::VR_Attach_HandPoint (p, g_, F (OFS_RETURN), 1.0f));
			t7 = F (OFS_RETURN);
			t7 = t7 <= qbi::cvar_hget (G->cvarh_vr_attach_pull_radius);
		}
		if (t2 && t7)
		{
			// VR_Attach_TakeOff(p, h, FALSE);
			qc::VR_Attach_TakeOff (p, h, 0.0f);
		}
		// }
		h = h + 1.0f;
	}
	// };
}

// vr_attach.qc:283
void VR_Attach_Key (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Key);
	float i, g_, ternary, o, kind, j, gg, ternary_77508, oo, t2, t4;
	int c;
	bool t5;
	// for(float i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 2.0f))
			break;
		// float g = i == 0 ? cVR_MainHand : cVR_OffHand;
		if (i == 0.0f)
		{
			ternary = qk::cVR_MainHand;
		}
		else
		{
			ternary = 0.0f;
		}
		g_ = ternary;
		// float o = VRGetOtherHand(g);
		o = (0.0f * (g_ != 0.0f)) + (g_ == 0.0f);
		// entity c = VR_Carry_Held(p, o);
		c = qc::VR_Carry_Held (p, o).ofs ();
		// float kind = VR_Attach_PropKind(c);
		kind = qc::VR_Attach_PropKind (Ent (c));
		// if(kind && VR_Attach_CanTake(p, g, kind))
		if (kind != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Attach_CanTake (p, g_, kind);
		}
		if (kind && F (OFS_RETURN))
		{
			// VR_Attach_Put(p, g, c);
			qc::VR_Attach_Put (p, g_, Ent (c));
			// return;
			return;
		}
		// if(VR_Attach_HeldDagger(p, o) && VR_Attach_CanTake(p, g, VR_ATT_DAGGER)) // (Daggers as Bayonets)
		t2 = qc::VR_Attach_HeldDagger (p, o);
		if (t2 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Attach_CanTake (p, g_, qk::VR_ATT_DAGGER);
		}
		if (t2 && F (OFS_RETURN))
		{
			// VR_Attach_PutDagger(p, g, o);
			qc::VR_Attach_PutDagger (p, g_, o);
			// return;
			return;
		}
		// }
		i = i + 1.0f;
	}
	// for(float j = 0; j < 2; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(j < 2.0f))
			break;
		// float gg = j == 0 ? cVR_MainHand : cVR_OffHand;
		if (j == 0.0f)
		{
			ternary_77508 = qk::cVR_MainHand;
		}
		else
		{
			ternary_77508 = 0.0f;
		}
		gg = ternary_77508;
		// float oo = VRGetOtherHand(gg);
		oo = (0.0f * (gg != 0.0f)) + (gg == 0.0f);
		// if(VR_Attach_Hand(p, gg) && VRIsHandEmpty(p, oo) && VR_Carry_Held(p, oo) == world)
		t4 = qc::VR_Attach_Hand (p, gg);
		t5 = t4 != 0.0f;
		if (t5)
		{
			F (OFS_RETURN) = qc::VRIsHandEmpty (p, oo);
		}
		t4 = t4 && F (OFS_RETURN);
		if (QI (t4))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (p, oo).ofs ();
			t5 = I (OFS_RETURN) == G->world.ofs ();
		}
		if (t4 && t5)
		{
			// VR_Attach_TakeOff(p, oo, TRUE);
			qc::VR_Attach_TakeOff (p, oo, 1.0f);
			// return;
			return;
		}
		// }
		j = j + 1.0f;
	}
	// if(cvar_hget(cvarh_developer)) dprint("attach: nothing to put on or take off\n");
	t4 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t4))
	{
		bi::dprint (qstr::attach_nothing_to_put_on_or);
	}
	// };
}

// vr_attach.qc:316
Ent VR_Attach_Carried (Ent p, float i)
{
	const FnFrame frame (fnum::VR_Attach_Carried);
	// if(i == 0) return p.weaponinst;
	if (i == 0.0f)
	{
		return E (p)->weaponinst;
	}
	// if(i == 1) return p.weaponinst2;
	if (i == 1.0f)
	{
		return E (p)->weaponinst2;
	}
	// if(i == 2) return p.holsterweaponinst0;
	if (i == 2.0f)
	{
		return E (p)->holsterweaponinst0;
	}
	// if(i == 3) return p.holsterweaponinst1;
	if (i == 3.0f)
	{
		return E (p)->holsterweaponinst1;
	}
	// if(i == 4) return p.holsterweaponinst2;
	if (i == 4.0f)
	{
		return E (p)->holsterweaponinst2;
	}
	// if(i == 5) return p.holsterweaponinst3;
	if (i == 5.0f)
	{
		return E (p)->holsterweaponinst3;
	}
	// if(i == 6) return p.holsterweaponinst4;
	if (i == 6.0f)
	{
		return E (p)->holsterweaponinst4;
	}
	// return p.holsterweaponinst5;
	return E (p)->holsterweaponinst5;
}

// vr_attach.qc:329
float VR_Attach_Pack (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Pack);
	float packed, k, i, kind, ternary, t0;
	int r;
	// float packed = 0, k = 1;
	packed = 0.0f;
	k = 1.0f;
	// for(float i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 8.0f))
			break;
		// entity r = VR_Attach_Carried(p, i);
		r = qc::VR_Attach_Carried (p, i).ofs ();
		// float kind = r != world ? r.wi_attach : 0;
		if (r != G->world.ofs ())
		{
			ternary = E (r)->wi_attach;
		}
		else
		{
			ternary = 0.0f;
		}
		kind = ternary;
		// packed = packed + min(7, max(0, kind)) * k;
		t0 = qbi::min_ (7.0f, qbi::max_ (0.0f, kind)) * k;
		packed = packed + t0;
		// k = k * 8;
		k = k * 8.0f;
		// }
		i = i + 1.0f;
	}
	// return packed;
	return packed;
}

// vr_attach.qc:343
void VR_Attach_Unpack (Ent p, float xPacked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Unpack);
	float i, kind, t0;
	int r;
	// for(float i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 8.0f))
			break;
		// float kind = xPacked - floor(xPacked / 8) * 8;
		t0 = qbi::floor (xPacked / 8.0f) * 8.0f;
		kind = xPacked - t0;
		// xPacked = floor(xPacked / 8);
		xPacked = qbi::floor (xPacked / 8.0f);
		// entity r = VR_Attach_Carried(p, i);
		r = qc::VR_Attach_Carried (p, i).ofs ();
		// if(r != world)
		if (r != G->world.ofs ())
		{
			// r.wi_attach = kind;
			Ent (r).set (&qfields::wi_attach, kind);
		}
		// }
		i = i + 1.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Attach_PropKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Attach_PropKind (Ent (I (OFS_PARM0)));
}
void VR_Attach_HeldDagger ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Attach_HeldDagger (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Attach_MuzzleOf ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Attach_MuzzleOf (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Attach_Ammo ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attach_Ammo (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Attach_HandModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Attach_HandModel (Ent (I (OFS_PARM0)), F (OFS_PARM1)).id ();
}
void VR_Attach_CanTake ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Attach_CanTake (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Attach_HandPoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Attach_HandPoint (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VR_Attach_Way ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Attach_Way (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Attach_TipOf ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Attach_TipOf (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Attach_Put ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attach_Put (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Attach_PutDagger ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attach_PutDagger (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Attach_TakeOff ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attach_TakeOff (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Attach_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attach_Frame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Attach_Key ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attach_Key (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Attach_Carried ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Attach_Carried (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_Attach_Pack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Attach_Pack (Ent (I (OFS_PARM0)));
}
void VR_Attach_Unpack ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attach_Unpack (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
} // namespace qct
