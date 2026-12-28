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
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int vr_att_fresh = 1914;
} // namespace fld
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
	if ((e != G->world) && QCPP_SEQ (E (e)->classname, qstr::vr_bayonet))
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
	float f = (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand));
	return qbi::cvar_hget (G->cvarh_vr_attach_daggers) &&
	       (((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == WID_SWORD) &&
	       (qc::VR_ADMelee_Kind (f) == qk::VR_SWORDKIND_DAGGER) &&
	       !(float)((int)f & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
}

// vr_attach.qc:50
glm::vec3 VR_Attach_MuzzleOf (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_MuzzleOf);
	glm::vec3 ternary, ternary_77507;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (p)->offmuzzlepos;
	}
	else
	{
		ternary = E (p)->muzzlepos;
	}
	glm::vec3 m = ternary;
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
	const SelfScope selfScope (p);
	qc::W_SetCurrentAmmo (game::self ());
}

// vr_attach.qc:69
Str VR_Attach_HandModel (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_HandModel);
	float t6 = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	float t9 = (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand));
	return qc::AD_WeaponModel (t6, t9, Ent (QI (qc::VRGetEntWeaponInst (p, xHand).bits ())));
}

// vr_attach.qc:76
float VR_Attach_CanTake (Ent p, float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_CanTake);
	int inst = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	if (((xKind <= 0.0f) || (inst == G->world.ofs ()) || E (inst)->wi_attach) ||
	    ((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f ||
	    (float)((int)((E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand))) &
	            (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED))
	{
		return 0.0f;
	}
	glm::vec3 fits = bi::attachinfo (Str (QI (qc::VR_Attach_HandModel (p, xHand).bits ())), xKind, 0.0f);
	return fits.x > 0.0f;
}

// vr_attach.qc:90
glm::vec3 VR_Attach_HandPoint (Ent p, float xHand, float xKind, float xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_HandPoint);
	float ternary;
	glm::vec3 d = bi::attachinfo (Str (QI (qc::VR_Attach_HandModel (p, xHand).bits ())), xKind, xWhat);
	glm::vec3 m = qc::VR_Attach_MuzzleOf (p, xHand);
	glm::vec3 oldF = G->v_forward;
	glm::vec3 oldR = G->v_right;
	glm::vec3 oldU = G->v_up;
	bi::makevectors (
	    (E (p)->handrot * float (xHand != qk::cVR_OffHand)) + (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)));
	// (left: -right; the off hand's mirrored)
	if (xHand == qk::cVR_OffHand)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = -1.0f;
	}
	float side = ternary;
	glm::vec3 v3 = (m + (G->v_forward * d.x)) + (G->v_right * (d.y * side));
	glm::vec3 w = v3 + (G->v_up * d.z);
	G->v_forward = oldF;
	G->v_right = oldR;
	G->v_up = oldU;
	return w;
}

// vr_attach.qc:105
glm::vec3 VR_Attach_Way (Ent p, float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Way);
	glm::vec3 v0 = qc::VR_Attach_HandPoint (p, xHand, xKind, 2.0f);
	return qbi::normalize (v0 - qc::VR_Attach_HandPoint (p, xHand, xKind, 1.0f));
}

// vr_attach.qc:111
glm::vec3 VR_Attach_TipOf (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_TipOf);
	return qc::VR_Attach_HandPoint (p, xHand, qc::VR_Attach_Hand (p, xHand), 2.0f);
}

// vr_attach.qc:117
void VR_Attach_Put (Ent p, float xGunHand, Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Put);
	int inst = qc::VRGetEntWeaponInst (p, xGunHand).ofs ();
	float kind = qc::VR_Attach_PropKind (xProp);
	if ((inst == G->world.ofs ()) || (!kind))
	{
		return;
	}
	Ent (inst).set (&qfields::wi_attach, kind);
	// sysbayonet (B Embed 9): the loose bayonet's record (its blood's id, its heat) kept on the gun's while it is fitted,
	// as a dagger's is; the prop itself goes (no rigid body or classname left to find), made again on it taken off
	Ent (inst).set (&qfields::wi_attach_inst, E (xProp)->weaponinst);
	xProp.set (&qfields::weaponinst, G->world);
	qc::VR_Carry_Forget (xProp);
	bi::remove (xProp);
	qc::sound (p, qk::CHAN_AUTO, qstr::vr_reload_mag_in_wav, 1.0f, qk::ATTN_NORM);
	G->vr_att_attached = G->vr_att_attached + 1.0f;
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::attach_kind_g_on_weapon_g, kind, E (inst)->wi_uid, xGunHand));
	}
}

// vr_attach.qc:135
void VR_Attach_PutDagger (Ent p, float xGunHand, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_PutDagger);
	int inst = qc::VRGetEntWeaponInst (p, xGunHand).ofs ();
	if (inst == G->world.ofs ())
	{
		return;
	}
	int d = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	Ent (inst).set (&qfields::wi_attach, qk::VR_ATT_DAGGER);
	Ent (inst).set (&qfields::wi_attach_inst, Ent (d));
	qc::VRSetHandEmpty (p, xHand);
	qc::VR_Attach_Ammo (p);
	qc::sound (p, qk::CHAN_AUTO, qstr::vr_reload_mag_in_wav, 1.0f, qk::ATTN_NORM);
	G->vr_att_attached = G->vr_att_attached + 1.0f;
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::attach_dagger_g_on_weapon_g, E (d)->wi_uid, E (inst)->wi_uid, xGunHand));
	}
}

// vr_attach.qc:158
void VR_Attach_TakeOff (Ent p, float xHand, float xByKey)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_TakeOff);
	float ternary, ternary_77509, ternary_77518;
	int ternary_77507;
	float g_ = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	int inst = qc::VRGetEntWeaponInst (p, g_).ofs ();
	if (inst != G->world.ofs ())
	{
		ternary = E (inst)->wi_attach;
	}
	else
	{
		ternary = 0.0f;
	}
	float kind = ternary;
	if (kind == qk::VR_ATT_DAGGER)
	{
		if (E (inst)->wi_attach_inst != G->world)
		{
			ternary_77507 = E (inst)->wi_attach_inst.ofs ();
		}
		else
		{
			ternary_77507 = qc::WeaponInst_New (0.0f).ofs ();
		}
		int d = ternary_77507;
		Ent (inst).set (&qfields::wi_attach_inst, G->world);
		Ent (inst).set (&qfields::wi_attach, 0.0f);
		qc::VRSetEntWeapon (p, xHand, WID_SWORD);
		qc::VRSetEntWeaponFlags (p, xHand, qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER));
		// VRSetEntWeaponInst(p, xHand, WeaponInst_Owned(p, WID_SWORD, d));
		qc::VRSetEntWeaponInst (p, xHand, Ent (QI (qc::WeaponInst_Owned (p, 13.0f, Ent (d)).bits ())));
		if (xHand == qk::cVR_MainHand)
		{
			ternary_77509 = 2.0f;
		}
		else
		{
			ternary_77509 = 1.0f;
		}
		float fb = ternary_77509;
		p.set (&qfields::vr_att_fresh, (float)((int)E (p)->vr_att_fresh | (int)fb));
		qc::VR_Attach_Ammo (p);
		qc::sound (p, qk::CHAN_AUTO, qstr::vr_reload_mag_out_wav, 1.0f, qk::ATTN_NORM);
		G->vr_att_detached = G->vr_att_detached + 1.0f;
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::attach_dagger_g_off_weapon_g, E (d)->wi_uid, E (inst)->wi_uid, xHand));
		}
		return;
	}
	if (kind != qk::VR_ATT_BAYONET)
	{
		return;
	}
	glm::vec3 at = qc::VR_Attach_HandPoint (p, g_, kind, 1.0f);
	int e = bi::spawn ().ofs ();
	bi::setorigin (Ent (e), at);
	// sysbayonet (B Embed 9): the bayonet's own record back on it (its blood, its heat), else vr_bayonet makes one
	Ent (e).set (&qfields::weaponinst, E (inst)->wi_attach_inst);
	Ent (inst).set (&qfields::wi_attach_inst, G->world);
	{
		const SelfScope selfScope {Ent (e)};
		// (it lies where it is put below: its spawn's drop to the floor undone)
		qc::vr_bayonet (game::self ());
	}
	if (xByKey != 0.0f)
	{
		ternary_77518 = xHand;
	}
	else
	{
		ternary_77518 = g_;
	}
	glm::vec3 a = (E (p)->handrot * float (ternary_77518 != 0.0f)) + (E (p)->offhandrot * float (ternary_77518 == 0.0f));
	// (an entity's pitch)
	a.x = 0.0f - a.x;
	Ent (e).set (&qfields::angles, a);
	bi::setorigin (Ent (e), at);
	Ent (inst).set (&qfields::wi_attach, 0.0f);
	// (VR_Attach_Frame: not on again before it leaves the mount)
	Ent (e).set (&qfields::vr_att_fresh, 1.0f);
	qc::VR_Carry_Start (p, xHand, Ent (e));
	qc::sound (p, qk::CHAN_AUTO, qstr::vr_reload_mag_out_wav, 1.0f, qk::ATTN_NORM);
	G->vr_att_detached = G->vr_att_detached + 1.0f;
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::attach_kind_g_off_weapon_g, kind, E (inst)->wi_uid, xHand));
	}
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
	float ternary_77535, t3;
	int ternary_77537;
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float g_ = (0.0f * (h != qk::cVR_OffHand)) + (h == qk::cVR_OffHand);
		int c = qc::VR_Carry_Held (p, h).ofs ();
		float kind = qc::VR_Attach_PropKind (Ent (c));
		float t2 = kind && !E (c)->carry_2h;
		if (QI (t2))
		{
			F (OFS_RETURN) = qc::VR_Attach_CanTake (p, g_, kind);
		}
		if (t2 && F (OFS_RETURN))
		{
			glm::vec3 at = qc::VR_Attach_HandPoint (p, g_, kind, 1.0f);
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
				Ent (c).set (&qfields::vr_att_fresh, 0.0f);
			}
			t2 = !E (c)->vr_att_fresh;
			if (QI (t2))
			{
				t3 = qbi::vlen (E (c)->origin - at);
				t3 = t3 <= qbi::cvar_hget (G->cvarh_vr_attach_snap_radius);
			}
			if (t2 && t3)
			{
				glm::vec3 oldF = G->v_forward;
				glm::vec3 oldR = G->v_right;
				glm::vec3 oldU = G->v_up;
				glm::vec3 ca = E (c)->angles;
				ca.x = 0.0f - ca.x;
				bi::makevectors (ca);
				glm::vec3 cf = G->v_forward;
				G->v_forward = oldF;
				G->v_right = oldR;
				G->v_up = oldU;
				float along = qdot (cf, qc::VR_Attach_Way (p, g_, kind));
				if (along >= qbi::cos (qbi::cvar_hget (G->cvarh_vr_attach_snap_angle) * 0.0174532998f))
				{
					qc::VR_Attach_Put (p, g_, Ent (c));
				}
			}
		}
		float bit = h == qk::cVR_MainHand ? 2.0f : 1.0f;
		t2 = qc::VR_Attach_HeldDagger (p, h);
		if (t2 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Attach_CanTake (p, g_, qk::VR_ATT_DAGGER);
		}
		if (t2 && F (OFS_RETURN))
		{
			glm::vec3 dt = qc::VR_Attach_MuzzleOf (p, h);
			float dgap = qbi::vlen (dt - qc::VR_Attach_HandPoint (p, g_, qk::VR_ATT_DAGGER, 2.0f));
			t2 = (float)((int)E (p)->vr_att_fresh & (int)bit);
			t3 = t2 != 0.0f;
			if (QI (t3))
			{
				t3 = 2.0f * qbi::cvar_hget (G->cvarh_vr_attach_snap_radius);
				t3 = dgap > t3;
			}
			if (t2 && t3)
			{
				QSETF (p, fld::vr_att_fresh, 139958, E (p)->vr_att_fresh - bit);
			}
			t2 = !(float)((int)E (p)->vr_att_fresh & (int)bit) &&
			     (dgap <= qbi::cvar_hget (G->cvarh_vr_attach_snap_radius));
			if (QI (t2))
			{
				QSETV (OFS_RETURN,
				       qbi::normalize (dt - ((E (p)->handpos * float (h != qk::cVR_OffHand)) +
				                             (E (p)->offhandpos * float (h == qk::cVR_OffHand)))));
				glm::vec3 v3 = QV (OFS_RETURN);
				t4 = qdot (v3, qc::VR_Attach_Way (p, g_, qk::VR_ATT_DAGGER));
				t4 = t4 >= qbi::cos (qbi::cvar_hget (G->cvarh_vr_attach_snap_angle) * 0.0174532998f);
			}
			if (t2 && t4)
			{
				qc::VR_Attach_PutDagger (p, g_, h);
			}
		}
		else
		{
			if (!QI (qc::VR_Attach_HeldDagger (p, h)))
			{
				// (let go of: fresh no more)
				p.set (&qfields::vr_att_fresh, E (p)->vr_att_fresh - (float)((int)E (p)->vr_att_fresh & (int)bit));
			}
		}
		float t6 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
		float t7 = h != qk::cVR_OffHand;
		float grip = (t6 * t7) +
		             ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand));
		float was = (float)((int)E (p)->vr_att_grip & (int)bit);
		p.set (&qfields::vr_att_grip,
		       grip != 0.0f ? (float)((int)E (p)->vr_att_grip | (int)bit)
		                    : E (p)->vr_att_grip - (float)((int)E (p)->vr_att_grip & (int)bit));
		t4 = (float)((int)E (p)->vrbits0 &
		             (int)(h == qk::cVR_MainHand ? qk::QVR_VRBITS0_MAINHAND_SECONDARY : qk::QVR_VRBITS0_OFFHAND_SECONDARY));
		float sec = !(!t4);
		float secWas = (float)((int)E (p)->vr_att_sec & (int)bit);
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
		if (qbi::cvar_hget (G->cvarh_vr_attach_pull_button) != 0.0f)
		{
			t6 = !secWas;
			ternary_77537 = QI ((grip && sec) && t6);
		}
		else
		{
			ternary_77537 = QI (grip && (!was));
		}
		float pull = QF (ternary_77537);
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
			glm::vec3 v6 = (E (p)->handpos * float (h != qk::cVR_OffHand)) +
			               (E (p)->offhandpos * float (h == qk::cVR_OffHand));
			float t90 = qc::VR_Attach_Hand (p, g_);
			F (OFS_RETURN) = qbi::vlen (v6 - qc::VR_Attach_HandPoint (p, g_, t90, 1.0f));
			t7 = F (OFS_RETURN);
			t7 = t7 <= qbi::cvar_hget (G->cvarh_vr_attach_pull_radius);
		}
		if (t2 && t7)
		{
			qc::VR_Attach_TakeOff (p, h, 0.0f);
		}
		h = h + 1.0f;
	}
}

// vr_attach.qc:283
void VR_Attach_Key (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Key);
	float i = 0.0f;
	while (frame.turn () && (i < 2.0f))
	{
		float g_ = i == 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		float o = (0.0f * (g_ != 0.0f)) + (g_ == 0.0f);
		int c = qc::VR_Carry_Held (p, o).ofs ();
		float kind = qc::VR_Attach_PropKind (Ent (c));
		if (kind != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Attach_CanTake (p, g_, kind);
		}
		if (kind && F (OFS_RETURN))
		{
			qc::VR_Attach_Put (p, g_, Ent (c));
			return;
		}
		// (Daggers as Bayonets)
		float t2 = qc::VR_Attach_HeldDagger (p, o);
		if (t2 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Attach_CanTake (p, g_, qk::VR_ATT_DAGGER);
		}
		if (t2 && F (OFS_RETURN))
		{
			qc::VR_Attach_PutDagger (p, g_, o);
			return;
		}
		i = i + 1.0f;
	}
	float j = 0.0f;
	while (frame.turn () && (j < 2.0f))
	{
		float gg = j == 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		float oo = (0.0f * (gg != 0.0f)) + (gg == 0.0f);
		float t4 = qc::VR_Attach_Hand (p, gg);
		bool t5 = t4 != 0.0f;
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
			qc::VR_Attach_TakeOff (p, oo, 1.0f);
			return;
		}
		j = j + 1.0f;
	}
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (qstr::attach_nothing_to_put_on_or);
	}
}

// vr_attach.qc:316
Ent VR_Attach_Carried (Ent p, float i)
{
	const FnFrame frame (fnum::VR_Attach_Carried);
	if (i == 0.0f)
	{
		return E (p)->weaponinst;
	}
	if (i == 1.0f)
	{
		return E (p)->weaponinst2;
	}
	if (i == 2.0f)
	{
		return E (p)->holsterweaponinst0;
	}
	if (i == 3.0f)
	{
		return E (p)->holsterweaponinst1;
	}
	if (i == 4.0f)
	{
		return E (p)->holsterweaponinst2;
	}
	if (i == 5.0f)
	{
		return E (p)->holsterweaponinst3;
	}
	if (i == 6.0f)
	{
		return E (p)->holsterweaponinst4;
	}
	return E (p)->holsterweaponinst5;
}

// vr_attach.qc:329
float VR_Attach_Pack (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Pack);
	float packed = 0.0f;
	float k = 1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		int r = qc::VR_Attach_Carried (p, i).ofs ();
		float kind = r != G->world.ofs () ? E (r)->wi_attach : 0.0f;
		packed = packed + (qbi::min_ (7.0f, qbi::max_ (0.0f, kind)) * k);
		k = k * 8.0f;
		i = i + 1.0f;
	}
	return packed;
}

// vr_attach.qc:343
void VR_Attach_Unpack (Ent p, float xPacked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Unpack);
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		float kind = xPacked - (qbi::floor (xPacked / 8.0f) * 8.0f);
		xPacked = qbi::floor (xPacked / 8.0f);
		int r = qc::VR_Attach_Carried (p, i).ofs ();
		if (r != G->world.ofs ())
		{
			Ent (r).set (&qfields::wi_attach, kind);
		}
		i = i + 1.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
