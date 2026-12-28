// vr_nailpistol.cpp -- the game code of QuakeC's vr_nailpistol.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/rogue.h"
#include "decls/vr_ad.h"
#include "decls/vr_reload.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_nailpistol.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int punchangle_x = 25;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_NailPistol_Precache = 3574;
constexpr int VR_NailPistol_MagSize = 3575;
constexpr int VR_NailPistol_SlideBack = 3576;
constexpr int VR_NailPistol_Rack = 3577;
constexpr int VR_NailPistol_PropShot = 3578;
constexpr int VR_NailPistol_PropFrame = 3579;
constexpr int VR_NailPistol_CycleStep = 3580;
constexpr int VR_NailPistol_LavaFactor = 3581;
constexpr int VR_NailPistol_SpikeTouch = 3582;
constexpr int VR_DegreesBetween = 3583;
constexpr int W_FireNailPistol = 3584;
constexpr int VR_NailPistol_Attack = 3585;
constexpr int VR_NailPistol_Empty = 3586;
constexpr int VR_NailPistol_HandFrame = 3587;
constexpr int VR_NailPistol_PlayerFrame = 3588;
constexpr int weapon_nailpistol = 3589;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm gunclick_wav {54712}; // "gunclick.wav"
constexpr game::StrImm lava_nail {58142}; // "lava nail"
constexpr game::StrImm lava_spike {55219}; // "lava_spike"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm nail {57641}; // "nail"
constexpr game::StrImm nailpistol_dry_click_hand_g_nl {58146}; // "nailpistol: dry click, hand %g\n"
constexpr game::StrImm nailpistol_hand_g_fired_from_v {58143}; // "nailpistol: hand %g fired from %v at %v, %g left\n"
constexpr game::StrImm nailpistol_off_the_shot_line_g {58144}; // "nailpistol: off the shot line %g deg (spread %g deg); car..."
constexpr game::StrImm nailpistol_re_racked_hand_g_s {58140}; // "nailpistol: re-racked, hand %g (%s), reload mode %g\n"
constexpr game::StrImm nailpistol_s_hit_s_at_v {58141}; // "nailpistol: %s hit %s at %v, part x%.2f: %g (health %g)\n"
constexpr game::StrImm nailpistol_the_trigger_hand_g_re {58145}; // "nailpistol: the trigger, hand %g, re-arm %g\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_v_nailpistol_lava_mdl {54143}; // "progs/v_nailpistol_lava.mdl"
constexpr game::StrImm progs_v_nailpistol_mdl {54142}; // "progs/v_nailpistol.mdl"
constexpr game::StrImm progs_vr_mag_npistol_mdl {54699}; // "progs/vr_mag_npistol.mdl"
constexpr game::StrImm vr_nailpistol_rack_wav {58138}; // "vr/nailpistol_rack.wav"
constexpr game::StrImm vr_nailpistol_shot_wav {58137}; // "vr/nailpistol_shot.wav"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_nailpistol.qc:51
void VR_NailPistol_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_Precache);
	// precache_model("progs/v_nailpistol.mdl");
	bi::precache_model (qstr::progs_v_nailpistol_mdl);
	// precache_model("progs/v_nailpistol_lava.mdl"); // its lava nails' look (nplava: vr_gunvariants.inc)
	bi::precache_model (qstr::progs_v_nailpistol_lava_mdl);
	// precache_model("progs/vr_mag_npistol.mdl");
	bi::precache_model (qstr::progs_vr_mag_npistol_mdl);
	// precache_sound("vr/nailpistol_shot.wav");
	bi::precache_sound (qstr::vr_nailpistol_shot_wav);
	// precache_sound("vr/nailpistol_rack.wav");
	bi::precache_sound (qstr::vr_nailpistol_rack_wav);
	// precache_sound("weapons/spike2.wav");
	bi::precache_sound (qstr::weapons_spike2_wav);
	// precache_sound("gunclick.wav");
	bi::precache_sound (qstr::gunclick_wav);
	// };
}

// vr_nailpistol.qc:62
float VR_NailPistol_MagSize ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_MagSize);
	// return max(1, rint(cvar_hget(cvarh_vr_nailpistol_mag)));
	F (OFS_PARM0) = G->cvarh_vr_nailpistol_mag;
	QCPP_BUILTIN (242893, 1, 241); // cvar_hget
	F (OFS_PARM0) = F (OFS_RETURN);
	QCPP_BUILTIN (242895, 1, 32); // rint
	F (OFS_PARM0) = 1.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (242898, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_nailpistol.qc:69
float VR_NailPistol_SlideBack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_SlideBack);
	float t0;
	// return max(0.014, max(0, cvar_hget(cvarh_vr_nailpistol_slide_cycle)) / 3);
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_slide_cycle)) / 3.0f;
	return qbi::max_ (0.0140000004f, t0);
}

// vr_nailpistol.qc:78
void VR_NailPistol_Rack (Ent e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_Rack);
	bool t0;
	// sound(e, CHAN_AUTO, "vr/nailpistol_rack.wav", 1, ATTN_NORM);
	qc::sound (e, qk::CHAN_AUTO, qstr::vr_nailpistol_rack_wav, 1.0f, qk::ATTN_NORM);
	// vr_np_racks++;
	G->vr_np_racks = G->vr_np_racks + 1.0f;
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (t0)
	{
		// VR_Reload_ModeOf(WID_NAILPISTOL)));
		F (OFS_RETURN) = qc::VR_Reload_ModeOf (29.0f);
		bi::dprint (bi::sprintf (qstr::nailpistol_re_racked_hand_g_s, xHand, E (e)->classname.bits (), F (OFS_RETURN)));
	}
	// };
}

// vr_nailpistol.qc:90
void VR_NailPistol_PropShot (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_PropShot);
	// p.vr_np_slide = time + VR_NailPistol_SlideBack();
	F (OFS_RETURN) = qc::VR_NailPistol_SlideBack ();
	p.set (&qfields::vr_np_slide, G->time + F (OFS_RETURN));
	// p.frame = 1;
	p.set (&qfields::frame, 1.0f);
	// };
}

// vr_nailpistol.qc:98
void VR_NailPistol_PropFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_PropFrame);
	float empty, ternary, ternary_77501, t0;
	int t1 = I (82973); // (read before written on a path: the VM's slot)
	// if(self.weapon != WID_NAILPISTOL)
	if (self->weapon != 29.0f)
	{
		// return;
		return;
	}
	// float empty = self.weaponinst && self.weaponinst.wi_clip < 1;
	t0 = self->weaponinst.bits ();
	if (QI (t0))
	{
		t1 = QI (E (self->weaponinst)->wi_clip < 1.0f);
	}
	empty = t0 && QF (t1);
	// if(self.vr_np_lock == 2 && !empty)
	if ((self->vr_np_lock == 2.0f) && (!empty))
	{
		// VR_NailPistol_Rack(self, cVR_MainHand);
		qc::VR_NailPistol_Rack (self, qk::cVR_MainHand);
	}
	// self.vr_np_lock = empty ? 2 : 1;
	if (empty != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	self.set (&qfields::vr_np_lock, ternary);
	// self.frame = (time < self.vr_np_slide || empty) ? 1 : 0;
	if ((G->time < self->vr_np_slide) || empty)
	{
		ternary_77501 = 1.0f;
	}
	else
	{
		ternary_77501 = 0.0f;
	}
	self.set (&qfields::frame, ternary_77501);
	// };
}

// vr_nailpistol.qc:115
float VR_NailPistol_CycleStep (float xWeapon, float xDir)
{
	const FnFrame frame (fnum::VR_NailPistol_CycleStep);
	// if(xDir > 0)
	if (xDir > 0.0f)
	{
		// if(xWeapon == WID_SUPER_SHOTGUN) { return WID_NAILPISTOL; }
		if (xWeapon == 5.0f)
		{
			return 29.0f;
		}
		// if(xWeapon == WID_NAILPISTOL)    { return WID_NAILGUN; }
		if (!(xWeapon == 29.0f))
		{
			return xWeapon + xDir;
		}
		return 6.0f;
	}
	// if(xWeapon == WID_NAILGUN)       { return WID_NAILPISTOL; }
	if (xWeapon == 6.0f)
	{
		return 29.0f;
	}
	// if(xWeapon == WID_NAILPISTOL)    { return WID_SUPER_SHOTGUN; }
	if (xWeapon == 29.0f)
	{
		return 5.0f;
	}
	// return xWeapon + xDir;
	return xWeapon + xDir;
}

// vr_nailpistol.qc:133
float VR_NailPistol_LavaFactor (Ent xOwner, Ent xHit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_LavaFactor);
	float k, ternary, t0;
	// float k = VR_WpnDmg(xOwner, cvarh_vr_dmg_lava_nail, 15) / max(1, VR_WpnDmg(xOwner, cvarh_vr_dmg_nail, 9));
	t0 = qc::VR_WpnDmg (xOwner, G->cvarh_vr_dmg_lava_nail, 15.0f);
	k = t0 / qbi::max_ (1.0f, qc::VR_WpnDmg (xOwner, G->cvarh_vr_dmg_nail, 9.0f));
	// return xHit.classname == "player" ? k * 0.6 : k;
	if (QCPP_SEQ (E (xHit)->classname, qstr::player))
	{
		ternary = k * 0.600000024f;
		return ternary;
	}
	ternary = k;
	return ternary;
}

// vr_nailpistol.qc:149
void VR_NailPistol_SpikeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_SpikeTouch);
	float lava, dmg, bleed, adjDmg;
	int ternary, t0;
	// float lava = self.classname == "lava_spike";
	lava = QCPP_SEQ (E (G->self)->classname, qstr::lava_spike);
	// if(VR_OwnerSpared(other))
	t0 = QI (qc::VR_OwnerSpared (game::self (), G->other) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// return;
		return;
	}
	// if(self == vr_np_lastnail)
	if (G->self == G->vr_np_lastnail)
	{
		// vr_np_lasthit = self.origin;
		G->vr_np_lasthit = E (G->self)->origin;
		// vr_np_lasthitvel = self.velocity;
		G->vr_np_lasthitvel = E (G->self)->velocity;
		// vr_np_lasthitat = time;
		G->vr_np_lasthitat = G->time;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// float dmg = VR_WpnDmg(self.owner, cvarh_vr_dmg_nailpistol, 9);
	dmg = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_nailpistol, 9.0f);
	// if(lava)
	if (lava != 0.0f)
	{
		// dmg = dmg * VR_NailPistol_LavaFactor(self.owner, other);
		dmg = dmg * qc::VR_NailPistol_LavaFactor (Ent (QI (E (G->self)->owner.bits ())), G->other);
	}
	// VR_Proj_Begin(QVR_PROJ_BOLT, dmg);
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, dmg);
	// makeforward_mdl(self.angles);
	qc::makeforward_mdl (E (G->self)->angles);
	// float bleed = FALSE;
	bleed = 0.0f;
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// float adjDmg = dmg * vr_proj_factor; // (its part: VR_Proj_Begin)
		adjDmg = dmg * G->vr_proj_factor;
		// vr_np_lastfactor = vr_proj_factor;
		G->vr_np_lastfactor = G->vr_proj_factor;
		// vr_np_lastdmg = dmg;
		G->vr_np_lastdmg = dmg;
		// if(vr_np_target && other == vr_np_target) { vr_np_hits++; }
		if (G->vr_np_target.bits () && (G->other == G->vr_np_target))
		{
			G->vr_np_hits = G->vr_np_hits + 1.0f;
		}
		// if(lava)
		if (lava != 0.0f)
		{
			// vr_np_lavahits++;
			G->vr_np_lavahits = G->vr_np_lavahits + 1.0f;
			// VR_Burn_LavaNail(); // VR: yours set it on fire (vr_burning.qc), as the nailguns' lava nails
			qc::VR_Burn_LavaNail (game::self ());
			// if(other.classname == "monster_lava_man")
			if (QCPP_SEQ (E (G->other)->classname, qstr::monster_lava_man))
			{
				// adjDmg = 0; // (Rogue's lava nails leave the lava man unhurt: lavaspike_touch)
				adjDmg = 0.0f;
			}
			// if(cvar_hget(cvarh_vr_debug_shots))
		}
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f);
		if (t0)
		{
			// dprint(sprintf("nailpistol: %s hit %s at %v, part x%.2f: %g (health %g)\n", lava ? "lava nail" : "nail",
			if (lava != 0.0f)
			{
				ternary = qstr::lava_nail.id ();
			}
			else
			{
				ternary = qstr::nail.id ();
				// other.classname, vr_proj_at, vr_proj_factor, adjDmg, other.health));
			}
			bi::dprint (bi::sprintf (qstr::nailpistol_s_hit_s_at_v,
			                         ternary,
			                         E (G->other)->classname.bits (),
			                         G->vr_proj_at,
			                         G->vr_proj_factor,
			                         adjDmg,
			                         E (G->other)->health));
		}
		// if(adjDmg > 0 && T_Damage(other, self, self.owner, adjDmg))
		t0 = QI (adjDmg > 0.0f);
		if (t0)
		{
			F (OFS_RETURN) = qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), adjDmg);
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			// spawn_touchblood(adjDmg);
			qc::spawn_touchblood (game::self (), adjDmg);
			// bleed = TRUE;
			bleed = 1.0f;
		}
		// AD_NailPierce(other); // AD support: AD's Nail Piercer (vr_ad_items.qc)
		qc::AD_NailPierce (G->other);
	}
	// if(!bleed)
	if (!QI (bleed))
	{
		// spike_bullethole();
		qc::spike_bullethole (game::self ());
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte(MSG_BROADCAST, TE_SPIKE);
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		// WriteVec3(MSG_BROADCAST, self.origin);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	}
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_nailpistol.qc:214
float VR_DegreesBetween (glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DegreesBetween);
	float c, t0;
	// a = normalize(a);
	a = qbi::normalize (a);
	// b = normalize(b);
	b = qbi::normalize (b);
	// float c = a * b;
	c = qdot (a, b);
	// return atan2(vlen(a - b * c), c) * 57.29578;
	t0 = bi::atan2 (qbi::vlen (a - (b * c)), c) * 57.2957802f;
	return t0;
}

// vr_nailpistol.qc:224
void W_FireNailPistol (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireNailPistol);
	const Ent self = game::self ();
	float vol, lava, ternary, k, heat, since, until, t0, t4, t6, t7, t10, t12;
	int newmis, ternary_77508, t9;
	glm::vec3 dir, carried, fwd, v0, v6, v13;
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip (self, xHand) < 1.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// makevectors(VRGetWeaponFireRot(xHand));
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	// float vol = max(0, min(4, cvar_hget(cvarh_vr_nailpistol_volume)));
	vol = qbi::max_ (0.0f, qbi::min_ (4.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_volume)));
	// float lava = (VRGetWeaponFlags(xHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO) && vr_have_lava;
	t4 = (float)((int)((self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand))) &
	             (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
	lava = t4 && G->vr_have_lava;
	// sound(self, VRGetGunChannel(xHand), "vr/nailpistol_shot.wav", vol, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::vr_nailpistol_shot_wav,
	           vol,
	           qk::ATTN_NORM);
	// if(lava) { sound_pitch(self, CHAN_AUTO, "weapons/rocket1i.wav", vol * 0.6, ATTN_NORM, 125 + crandom() * 4); }
	if (lava != 0.0f)
	{
		t6 = vol * 0.600000024f;
		t7 = qc::crandom () * 4.0f;
		qc::sound_pitch (G->self, qk::CHAN_AUTO, qstr::weapons_rocket1i_wav, t6, qk::ATTN_NORM, 125.0f + t7);
		// else     { sound_pitch(self, CHAN_AUTO, "weapons/spike2.wav", vol * 0.7, ATTN_NORM, 135 + crandom() * 4); }
	}
	else
	{
		t6 = vol * 0.699999988f;
		t7 = qc::crandom () * 4.0f;
		qc::sound_pitch (G->self, qk::CHAN_AUTO, qstr::weapons_spike2_wav, t6, qk::ATTN_NORM, 135.0f + t7);
		// delAmmoOrClipAndUpdateCounter(xHand, lava ? AID_LAVA_NAILS : AID_NAILS, 1);
	}
	if (lava != 0.0f)
	{
		ternary = qk::AID_LAVA_NAILS;
	}
	else
	{
		ternary = qk::AID_NAILS;
	}
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, ternary, 1.0f);
	// float k = max(0, cvar_hget(cvarh_vr_nailpistol_spread)) * 0.0174533; // (radians: small, its tangent)
	k = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_spread)) * 0.0174532998f;
	// vector dir = normalize(v_forward + (v_right * crandom() + v_up * crandom()) * k);
	F (OFS_RETURN) = qc::crandom ();
	v0 = G->v_right * F (OFS_RETURN);
	F (OFS_RETURN) = qc::crandom ();
	dir = qbi::normalize (G->v_forward + ((v0 + (G->v_up * F (OFS_RETURN))) * k));
	// entity newmis = lava ? launch_lava_spike(VRGetMuzzlePos(xHand), dir) : launch_spike(VRGetMuzzlePos(xHand), dir);
	if (lava != 0.0f)
	{
		t7 = qc::launch_lava_spike (self,
		                            (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
		                                (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
		                            dir)
		         .bits ();
		ternary_77508 = QI (t7);
	}
	else
	{
		ternary_77508 = qc::launch_spike ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
		                                      (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
		                                  dir)
		                    .ofs ();
	}
	newmis = ternary_77508;
	// if(lava) { vr_np_lavashots++; }
	if (lava != 0.0f)
	{
		G->vr_np_lavashots = G->vr_np_lavashots + 1.0f;
	}
	// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	// newmis.touch = VR_NailPistol_SpikeTouch;
	Ent (newmis).set (&qfields::touch, G->VR_NailPistol_SpikeTouch);
	// newmis.velocity = dir * max(100, cvar_hget(cvarh_vr_nailpistol_speed));
	v6 = dir * qbi::max_ (100.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_speed));
	Ent (newmis).set (&qfields::velocity, v6);
	// vector carried = vrProjectileVelocity(xHand, VR_PROJK_FAST); // (the hand's and yours, as the other projectiles')
	carried = qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST);
	// newmis.velocity += carried;
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + carried);
	// if(!lava)
	if (!QI (lava))
	{
		// VR_Burn_NailLaunched(newmis); // VR: through a torch's flame, a lava nail (vr_burning.qc)
		qc::VR_Burn_NailLaunched (Ent (newmis));
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// self.punchangle_x = -1;
	QSETF (G->self, fld::punchangle_x, 243274, -1.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp; slot 36's Recoil, Flash)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.06, 160, 0.85);
	qc::VRGunHaptic (self, xHand, 0.0599999987f, 160.0f, 0.850000024f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
	// if(self.flags & FL_CLIENT)
	if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// float heat = VR_IMPL_SELECT(xHand, self.vr_np_heat2, self.vr_np_heat);
		t9 = QI (self->vr_np_heat * (xHand != qk::cVR_OffHand));
		heat = QF (t9) + (self->vr_np_heat2 * (xHand == qk::cVR_OffHand));
		// float since = time - VR_IMPL_SELECT(xHand, self.vr_np_heat_at2, self.vr_np_heat_at);
		t9 = QI (self->vr_np_heat_at * (xHand != qk::cVR_OffHand));
		since = G->time - (QF (t9) + (self->vr_np_heat_at2 * (xHand == qk::cVR_OffHand)));
		// heat = max(0, heat - since * 4) + 1;
		heat = qbi::max_ (0.0f, heat - (since * 4.0f)) + 1.0f;
		// float until = time + VR_NailPistol_SlideBack();
		F (OFS_RETURN) = qc::VR_NailPistol_SlideBack ();
		until = G->time + F (OFS_RETURN);
		// if(xHand == cVR_OffHand)
		if (xHand == qk::cVR_OffHand)
		{
			// self.vr_np_slide2 = until;
			self.set (&qfields::vr_np_slide2, until);
			// self.vr_np_heat2 = heat;
			self.set (&qfields::vr_np_heat2, heat);
			// self.vr_np_heat_at2 = time;
			self.set (&qfields::vr_np_heat_at2, G->time);
			// self.vr_np_smoke2 = time + 0.3;
			self.set (&qfields::vr_np_smoke2, G->time + 0.300000012f);
			// else
			// self.vr_np_slide = until;
		}
		else
		{
			self.set (&qfields::vr_np_slide, until);
			// self.vr_np_heat = heat;
			self.set (&qfields::vr_np_heat, heat);
			// self.vr_np_heat_at = time;
			self.set (&qfields::vr_np_heat_at, G->time);
			// self.vr_np_smoke = time + 0.3;
			self.set (&qfields::vr_np_smoke, G->time + 0.300000012f);
			// VRSetWeaponFrame(xHand, 1);
		}
		qc::VRSetWeaponFrame (self, xHand, 1.0f);
		// vr_np_shots++;
		G->vr_np_shots = G->vr_np_shots + 1.0f;
		// vr_np_lastnail = newmis;
		G->vr_np_lastnail = Ent (newmis);
		// vr_np_lastfrom = newmis.origin;
		G->vr_np_lastfrom = E (newmis)->origin;
		// vr_np_lastfwd = VRGetWeaponFireRotFwd(xHand);
		G->vr_np_lastfwd = qc::VRGetWeaponFireRotFwd (self, xHand);
		// vr_np_lasthitat = 0;
		G->vr_np_lasthitat = 0.0f;
	}
	// if(cvar_hget(cvarh_vr_debug_shots))
	t9 = QI (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f);
	if (t9)
	{
		// dprint(sprintf("nailpistol: hand %g fired from %v at %v, %g left\n", xHand, VRGetMuzzlePos(xHand),
		v13 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
		      (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
		// newmis.velocity, getCurrentAmmoOrClip(xHand)));
		F (OFS_RETURN) = qc::getCurrentAmmoOrClip (self, xHand);
		bi::dprint (bi::sprintf (qstr::nailpistol_hand_g_fired_from_v, xHand, v13, E (newmis)->velocity, F (OFS_RETURN)));
		// vector fwd = VRGetWeaponFireRotFwd(xHand);
		fwd = qc::VRGetWeaponFireRotFwd (self, xHand);
		// VR_DegreesBetween(newmis.velocity, fwd), VR_DegreesBetween(dir, fwd), carried, VRGetHandVel(xHand),
		t10 = qc::VR_DegreesBetween (E (newmis)->velocity, fwd);
		t12 = qc::VR_DegreesBetween (dir, fwd);
		// self.velocity));
		bi::dprint (bi::sprintf (qstr::nailpistol_off_the_shot_line_g,
		                         t10,
		                         t12,
		                         carried,
		                         (self->handvel * float (xHand != qk::cVR_OffHand)) +
		                             (self->offhandvel * float (xHand == qk::cVR_OffHand)),
		                         self->velocity));
	}
	// };
}

// vr_nailpistol.qc:303
void VR_NailPistol_Attack (float xHand, float, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_Attack);
	const Ent self = game::self ();
	float rearm, cool, t0, t1, t3;
	// float rearm = VR_IMPL_SELECT(xHand, self.vr_np_rearm2, self.vr_np_rearm);
	t0 = self->vr_np_rearm * (xHand != qk::cVR_OffHand);
	t1 = self->vr_np_rearm2 * (xHand == qk::cVR_OffHand);
	rearm = t0 + t1;
	// if(cvar_hget(cvarh_vr_debug_shots) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) >= 2.0f;
	if (QI (t0))
	{
		// dprint(sprintf("nailpistol: the trigger, hand %g, re-arm %g\n", xHand, rearm));
		bi::dprint (bi::sprintf (qstr::nailpistol_the_trigger_hand_g_re, xHand, rearm));
	}
	// if(rearm && !(VR_Haste_FullAuto(self) && W_CheckNoAmmo(xHand)))
	t0 = rearm != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VR_Haste_FullAuto (G->self);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::W_CheckNoAmmo (self, xHand);
		}
		t0 = !(t0 && F (OFS_RETURN));
	}
	if (rearm && t0)
	{
		// return;
		return;
	}
	// if(xHand == cVR_OffHand) { self.vr_np_rearm2 = TRUE; } else { self.vr_np_rearm = TRUE; }
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::vr_np_rearm2, 1.0f);
	}
	else
	{
		self.set (&qfields::vr_np_rearm, 1.0f);
		// if(cvar_hget(cvarh_vr_nailpistol_slide_delay) > 0 && VR_IMPL_SELECT(xHand, self.vr_np_lock2, self.vr_np_lock) == 2 &&
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_nailpistol_slide_delay) > 0.0f;
	if (QI (t0))
	{
		t1 = self->vr_np_lock * (xHand != qk::cVR_OffHand);
		t1 = (t1 + (self->vr_np_lock2 * (xHand == qk::cVR_OffHand))) == 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// !VR_NailPistol_Empty(xHand))
		t1 = !qc::VR_NailPistol_Empty (self, xHand);
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// float cool = max(0.02, cvar_hget(cvarh_vr_nailpistol_cooldown));
	cool = qbi::max_ (0.0199999996f, qbi::cvar_hget (G->cvarh_vr_nailpistol_cooldown));
	// if(!W_CheckNoAmmo(xHand))
	t0 = qc::W_CheckNoAmmo (self, xHand);
	if (!QI (t0))
	{
		// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
		qc::sound (G->self,
		           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		           qstr::gunclick_wav,
		           1.0f,
		           qk::ATTN_NORM);
		// VRGunHaptic(xHand, 0.02, 200, 0.3);
		qc::VRGunHaptic (self, xHand, 0.0199999996f, 200.0f, 0.300000012f);
		// *xOutAttackFinished = time + cool;
		QCPP_STOREP (xOutAttackFinished, QI (G->time + cool));
		// vr_np_dry++;
		G->vr_np_dry = G->vr_np_dry + 1.0f;
		// if(cvar_hget(cvarh_vr_debug_shots))
		t3 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
		if (QI (t3))
		{
			// dprint(sprintf("nailpistol: dry click, hand %g\n", xHand));
			bi::dprint (bi::sprintf (qstr::nailpistol_dry_click_hand_g_nl, xHand));
		}
		// return;
		return;
	}
	// self.show_hostile = time + 1;
	self.set (&qfields::show_hostile, G->time + 1.0f);
	// VR_Stealth_Shot(self, WID_NAILPISTOL); // QVR: heard by its loudness (vr_stealth.qc)
	qc::VR_Stealth_Shot (G->self, 29.0f);
	// RuneApplyBlackNoise(self);
	qc::RuneApplyBlackNoise (G->self);
	// SuperDamageSound();
	qc::SuperDamageSound (self);
	// W_FireNailPistol(xHand);
	qc::W_FireNailPistol (xHand);
	// *xOutAttackFinished = time + RuneApplyHell(cool, self);
	F (OFS_RETURN) = qc::RuneApplyHell (cool, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	// };
}

// vr_nailpistol.qc:344
float VR_NailPistol_Empty (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_Empty);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t6 = F (83037); // (read before written on a path: the VM's slot)
	float t0, t2;
	// if(VRIsWeaponReloadingEnabledFor(self, xHand))
	t0 = qc::VRIsWeaponReloadingEnabledFor (self, self, xHand) != 0.0f;
	if (QI (t0))
	{
		// return VRGetWeaponClip(xHand) < 1 || (VR_Reload_ImmersiveFor(WID_NAILPISTOL) && self.ishuman && !VR_FlatPlay(self) &&
		t0 = qc::VRGetWeaponClip (self, xHand) < 1.0f;
		if (!QI (t0))
		{
			t1 = qc::VR_Reload_ImmersiveFor (29.0f);
			t2 = self->ishuman;
			t1 = (t1 && t2) && !qc::VR_FlatPlay (self);
			if (QI (t1))
			{
				// (VRGetWeaponFlags(xHand) & QVR_WPNFLAG_NOMAG));
				t6 = (float)((int)((self->weaponflags * (xHand != qk::cVR_OffHand)) +
				                   (self->weaponflags2 * (xHand == qk::cVR_OffHand))) &
				             (int)qk::QVR_WPNFLAG_NOMAG);
			}
			t1 = t1 && t6;
		}
		return t0 || t1;
	}
	// return getCurrentAmmoCount(xHand) < 1;
	t0 = qc::getCurrentAmmoCount (self, xHand) < 1.0f;
	return t0;
}

// vr_nailpistol.qc:354
void VR_NailPistol_HandFrame (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_HandFrame);
	float empty, waiting, seat, ternary, ternary_77504, back, ternary_77506, at, t8;
	// if(VRGetWeapon(xHand) != WID_NAILPISTOL)
	if (((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) != 29.0f)
	{
		// if(xHand == cVR_OffHand) { self.vr_np_rearm2 = FALSE; self.vr_np_smoke2 = 0; self.vr_np_lock2 = 0; }
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::vr_np_rearm2, 0.0f);
			self.set (&qfields::vr_np_smoke2, 0.0f);
			self.set (&qfields::vr_np_lock2, 0.0f);
			// return;
			return;
		}
		// else                     { self.vr_np_rearm = FALSE; self.vr_np_smoke = 0; self.vr_np_lock = 0; }
		self.set (&qfields::vr_np_rearm, 0.0f);
		self.set (&qfields::vr_np_smoke, 0.0f);
		self.set (&qfields::vr_np_lock, 0.0f);
		// return;
		return;
	}
	// if(!VRGetFireButtonPressed(xHand))
	if (!QI ((self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand))))
	{
		// if(xHand == cVR_OffHand) { self.vr_np_rearm2 = FALSE; } else { self.vr_np_rearm = FALSE; }
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::vr_np_rearm2, 0.0f);
		}
		else
		{
			self.set (&qfields::vr_np_rearm, 0.0f);
			// float empty = VR_NailPistol_Empty(xHand);
		}
	}
	empty = qc::VR_NailPistol_Empty (self, xHand);
	// float waiting = FALSE;
	waiting = 0.0f;
	// if(VR_IMPL_SELECT(xHand, self.vr_np_lock2, self.vr_np_lock) == 2 && !empty)
	t8 = self->vr_np_lock * (xHand != qk::cVR_OffHand);
	t8 = (t8 + (self->vr_np_lock2 * (xHand == qk::cVR_OffHand))) == 2.0f;
	if (t8 && (!empty))
	{
		// float seat = VR_IMPL_SELECT(xHand, self.vr_np_seat2, self.vr_np_seat);
		t8 = self->vr_np_seat * (xHand != qk::cVR_OffHand);
		seat = t8 + (self->vr_np_seat2 * (xHand == qk::cVR_OffHand));
		// if(seat <= 0)
		if (seat <= 0.0f)
		{
			// seat = time + max(0, cvar_hget(cvarh_vr_nailpistol_slide_delay));
			seat = G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_slide_delay));
			// if(xHand == cVR_OffHand) { self.vr_np_seat2 = seat; } else { self.vr_np_seat = seat; }
			if (xHand == qk::cVR_OffHand)
			{
				self.set (&qfields::vr_np_seat2, seat);
			}
			else
			{
				self.set (&qfields::vr_np_seat, seat);
				// if(time >= seat)
			}
		}
		if (G->time >= seat)
		{
			// VR_NailPistol_Rack(self, xHand);
			qc::VR_NailPistol_Rack (self, xHand);
			// if(xHand == cVR_OffHand) { self.vr_np_seat2 = 0; } else { self.vr_np_seat = 0; }
			if (xHand == qk::cVR_OffHand)
			{
				self.set (&qfields::vr_np_seat2, 0.0f);
			}
			else
			{
				self.set (&qfields::vr_np_seat, 0.0f);
				// else
				// waiting = TRUE;
			}
		}
		else
		{
			waiting = 1.0f;
			// else if(empty)
		}
	}
	else if (empty != 0.0f)
	{
		// if(xHand == cVR_OffHand) { self.vr_np_seat2 = 0; } else { self.vr_np_seat = 0; }
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::vr_np_seat2, 0.0f);
		}
		else
		{
			self.set (&qfields::vr_np_seat, 0.0f);
			// if(xHand == cVR_OffHand) { self.vr_np_lock2 = (empty || waiting) ? 2 : 1; } else { self.vr_np_lock = (empty || waiting) ? 2 : 1; }
		}
	}
	if (xHand == qk::cVR_OffHand)
	{
		if (empty || waiting)
		{
			ternary = 2.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		self.set (&qfields::vr_np_lock2, ternary);
	}
	else
	{
		if (empty || waiting)
		{
			ternary_77504 = 2.0f;
		}
		else
		{
			ternary_77504 = 1.0f;
		}
		self.set (&qfields::vr_np_lock, ternary_77504);
		// float back = (time < VR_IMPL_SELECT(xHand, self.vr_np_slide2, self.vr_np_slide) || empty || waiting);
	}
	t8 = self->vr_np_slide * (xHand != qk::cVR_OffHand);
	back = ((G->time < (t8 + (self->vr_np_slide2 * (xHand == qk::cVR_OffHand)))) || empty) || waiting;
	// VRSetWeaponFrame(xHand, back ? 1 : 0);
	if (back != 0.0f)
	{
		ternary_77506 = 1.0f;
	}
	else
	{
		ternary_77506 = 0.0f;
	}
	qc::VRSetWeaponFrame (self, xHand, ternary_77506);
	// float at = VR_IMPL_SELECT(xHand, self.vr_np_smoke2, self.vr_np_smoke);
	t8 = self->vr_np_smoke * (xHand != qk::cVR_OffHand);
	at = t8 + (self->vr_np_smoke2 * (xHand == qk::cVR_OffHand));
	// if(at > 0 && time >= at)
	if ((at > 0.0f) && (G->time >= at))
	{
		// if(xHand == cVR_OffHand) { self.vr_np_smoke2 = 0; } else { self.vr_np_smoke = 0; }
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::vr_np_smoke2, 0.0f);
			// };
			return;
		}
		// if(xHand == cVR_OffHand) { self.vr_np_smoke2 = 0; } else { self.vr_np_smoke = 0; }
		self.set (&qfields::vr_np_smoke, 0.0f);
	}
	// };
}

// vr_nailpistol.qc:407
void VR_NailPistol_PlayerFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_PlayerFrame);
	// VR_NailPistol_HandFrame(cVR_MainHand);
	qc::VR_NailPistol_HandFrame (self, qk::cVR_MainHand);
	// VR_NailPistol_HandFrame(cVR_OffHand);
	qc::VR_NailPistol_HandFrame (self, qk::cVR_OffHand);
	// };
}

/*QUAKED weapon_nailpistol (0 .5 .8) (-16 -16 0) (16 16 32)
Quake VR's nail pistol: one-handed, semi-automatic, a 12-round magazine in its grip fed from your nails. Picked up as the
other weapons are (with 24 nails); its own model lies there (no classic pickup model).
*/
// vr_nailpistol.qc:417
void weapon_nailpistol (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_nailpistol);
	// impl_weapon_item("progs/v_nailpistol.mdl", WID_NAILPISTOL);
	qc::impl_weapon_item (self, qstr::progs_v_nailpistol_mdl, 29.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_NailPistol_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_NailPistol_Precache ();
	QCPP_DONEG ();
}
void VR_NailPistol_MagSize ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
}
void VR_NailPistol_SlideBack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NailPistol_SlideBack ();
}
void VR_NailPistol_Rack ()
{
	float* const qg = qcvm->globals;
	qc::VR_NailPistol_Rack (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_NailPistol_PropShot ()
{
	float* const qg = qcvm->globals;
	qc::VR_NailPistol_PropShot (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_NailPistol_PropFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_NailPistol_PropFrame (game::self ());
	QCPP_DONEG ();
}
void VR_NailPistol_CycleStep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NailPistol_CycleStep (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_NailPistol_LavaFactor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NailPistol_LavaFactor (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_NailPistol_SpikeTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_NailPistol_SpikeTouch ();
	QCPP_DONEG ();
}
void VR_DegreesBetween ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DegreesBetween (QV (OFS_PARM0), QV (OFS_PARM1));
}
void W_FireNailPistol ()
{
	float* const qg = qcvm->globals;
	qc::W_FireNailPistol (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_NailPistol_Attack ()
{
	float* const qg = qcvm->globals;
	qc::VR_NailPistol_Attack (F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_NailPistol_Empty ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NailPistol_Empty (game::self (), F (OFS_PARM0));
}
void VR_NailPistol_HandFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_NailPistol_HandFrame (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_NailPistol_PlayerFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_NailPistol_PlayerFrame (game::self ());
	QCPP_DONEG ();
}
void weapon_nailpistol ()
{
	float* const qg = qcvm->globals;
	qc::weapon_nailpistol (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
