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
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int punchangle_x = 25;
} // namespace fld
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
	bi::precache_model (qstr::progs_v_nailpistol_mdl);
	// its lava nails' look (nplava: vr_gunvariants.inc)
	bi::precache_model (qstr::progs_v_nailpistol_lava_mdl);
	bi::precache_model (qstr::progs_vr_mag_npistol_mdl);
	bi::precache_sound (qstr::vr_nailpistol_shot_wav);
	bi::precache_sound (qstr::vr_nailpistol_rack_wav);
	bi::precache_sound (qstr::weapons_spike2_wav);
	bi::precache_sound (qstr::gunclick_wav);
}

// vr_nailpistol.qc:62
float VR_NailPistol_MagSize ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_MagSize);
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
	return qbi::max_ (0.0140000004f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_slide_cycle)) / 3.0f);
}

// vr_nailpistol.qc:78
void VR_NailPistol_Rack (Ent e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_Rack);
	qc::sound (e, qk::CHAN_AUTO, qstr::vr_nailpistol_rack_wav, 1.0f, qk::ATTN_NORM);
	G->vr_np_racks = G->vr_np_racks + 1.0f;
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		float t90 = qc::VR_Reload_ModeOf (WID_NAILPISTOL);
		bi::dprint (bi::sprintf (qstr::nailpistol_re_racked_hand_g_s, xHand, E (e)->classname.bits (), t90));
	}
}

// vr_nailpistol.qc:90
void VR_NailPistol_PropShot (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_PropShot);
	float t90 = qc::VR_NailPistol_SlideBack ();
	p.set (&qfields::vr_np_slide, G->time + t90);
	p.set (&qfields::frame, 1.0f);
}

// vr_nailpistol.qc:98
void VR_NailPistol_PropFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_PropFrame);
	int t1 = I (82973); // (read before written on a path: the VM's slot)
	if (self->weapon != WID_NAILPISTOL)
	{
		return;
	}
	float t0 = self->weaponinst.bits ();
	if (QI (t0))
	{
		t1 = QI (E (self->weaponinst)->wi_clip < 1.0f);
	}
	float empty = t0 && QF (t1);
	if ((self->vr_np_lock == 2.0f) && (!empty))
	{
		qc::VR_NailPistol_Rack (self, qk::cVR_MainHand);
	}
	self.set (&qfields::vr_np_lock, empty != 0.0f ? 2.0f : 1.0f);
	self.set (&qfields::frame, (G->time < self->vr_np_slide) || empty ? 1.0f : 0.0f);
}

// vr_nailpistol.qc:115
float VR_NailPistol_CycleStep (float xWeapon, float xDir)
{
	const FnFrame frame (fnum::VR_NailPistol_CycleStep);
	if (xDir > 0.0f)
	{
		if (xWeapon == WID_SUPER_SHOTGUN)
		{
			return WID_NAILPISTOL;
		}
		if (!(xWeapon == WID_NAILPISTOL))
		{
			return xWeapon + xDir;
		}
		return WID_NAILGUN;
	}
	if (xWeapon == WID_NAILGUN)
	{
		return WID_NAILPISTOL;
	}
	if (xWeapon == WID_NAILPISTOL)
	{
		return WID_SUPER_SHOTGUN;
	}
	return xWeapon + xDir;
}

// vr_nailpistol.qc:133
float VR_NailPistol_LavaFactor (Ent xOwner, Ent xHit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_LavaFactor);
	float t0 = qc::VR_WpnDmg (xOwner, G->cvarh_vr_dmg_lava_nail, 15.0f);
	float k = t0 / qbi::max_ (1.0f, qc::VR_WpnDmg (xOwner, G->cvarh_vr_dmg_nail, 9.0f));
	if (QCPP_SEQ (E (xHit)->classname, qstr::player))
	{
		return k * 0.600000024f;
	}
	return k;
}

// vr_nailpistol.qc:149
void VR_NailPistol_SpikeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_SpikeTouch);
	int ternary;
	float lava = QCPP_SEQ (E (G->self)->classname, qstr::lava_spike);
	if (qc::VR_OwnerSpared (game::self (), G->other) != 0.0f)
	{
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	if (G->self == G->vr_np_lastnail)
	{
		G->vr_np_lasthit = E (G->self)->origin;
		G->vr_np_lasthitvel = E (G->self)->velocity;
		G->vr_np_lasthitat = G->time;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	float dmg = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_nailpistol, 9.0f);
	if (lava != 0.0f)
	{
		dmg = dmg * qc::VR_NailPistol_LavaFactor (Ent (QI (E (G->self)->owner.bits ())), G->other);
	}
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, dmg);
	qc::makeforward_mdl (E (G->self)->angles);
	float bleed = 0.0f;
	if (E (G->other)->takedamage != 0.0f)
	{
		// (its part: VR_Proj_Begin)
		float adjDmg = dmg * G->vr_proj_factor;
		G->vr_np_lastfactor = G->vr_proj_factor;
		G->vr_np_lastdmg = dmg;
		if (G->vr_np_target.bits () && (G->other == G->vr_np_target))
		{
			G->vr_np_hits = G->vr_np_hits + 1.0f;
		}
		if (lava != 0.0f)
		{
			G->vr_np_lavahits = G->vr_np_lavahits + 1.0f;
			// VR: yours set it on fire (vr_burning.qc), as the nailguns' lava nails
			qc::VR_Burn_LavaNail (game::self ());
			if (QCPP_SEQ (E (G->other)->classname, qstr::monster_lava_man))
			{
				// (Rogue's lava nails leave the lava man unhurt: lavaspike_touch)
				adjDmg = 0.0f;
			}
		}
		if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
		{
			if (lava != 0.0f)
			{
				ternary = qstr::lava_nail.id ();
			}
			else
			{
				ternary = qstr::nail.id ();
			}
			bi::dprint (bi::sprintf (qstr::nailpistol_s_hit_s_at_v,
			                         ternary,
			                         E (G->other)->classname.bits (),
			                         G->vr_proj_at,
			                         G->vr_proj_factor,
			                         adjDmg,
			                         E (G->other)->health));
		}
		if ((adjDmg > 0.0f) && qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), adjDmg))
		{
			qc::spawn_touchblood (game::self (), adjDmg);
			bleed = 1.0f;
		}
		// AD support: AD's Nail Piercer (vr_ad_items.qc)
		qc::AD_NailPierce (G->other);
	}
	if (!QI (bleed))
	{
		qc::spike_bullethole (game::self ());
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_SPIKE);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	}
	qc::VR_Proj_End ();
	bi::remove (G->self);
}

// vr_nailpistol.qc:214
float VR_DegreesBetween (glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DegreesBetween);
	a = qbi::normalize (a);
	b = qbi::normalize (b);
	float c = qdot (a, b);
	return bi::atan2 (qbi::vlen (a - (b * c)), c) * 57.2957802f;
}

// vr_nailpistol.qc:224
void W_FireNailPistol (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireNailPistol);
	const Ent self = game::self ();
	int ternary_77508;
	if (qc::getCurrentAmmoOrClip (self, xHand) < 1.0f)
	{
		return;
	}
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	float vol = qbi::max_ (0.0f, qbi::min_ (4.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_volume)));
	float lava = (float)((int)((self->weaponflags * (xHand != qk::cVR_OffHand)) +
	                           (self->weaponflags2 * (xHand == qk::cVR_OffHand))) &
	                     (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) &&
	             G->vr_have_lava;
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::vr_nailpistol_shot_wav,
	           vol,
	           qk::ATTN_NORM);
	if (lava != 0.0f)
	{
		qc::sound_pitch (G->self,
		                 qk::CHAN_AUTO,
		                 qstr::weapons_rocket1i_wav,
		                 vol * 0.600000024f,
		                 qk::ATTN_NORM,
		                 125.0f + (qc::crandom () * 4.0f));
	}
	else
	{
		qc::sound_pitch (G->self,
		                 qk::CHAN_AUTO,
		                 qstr::weapons_spike2_wav,
		                 vol * 0.699999988f,
		                 qk::ATTN_NORM,
		                 135.0f + (qc::crandom () * 4.0f));
	}
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, lava != 0.0f ? qk::AID_LAVA_NAILS : qk::AID_NAILS, 1.0f);
	// (radians: small, its tangent)
	float k = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_spread)) * 0.0174532998f;
	glm::vec3 v0 = G->v_right * qc::crandom ();
	glm::vec3 dir = qbi::normalize (G->v_forward + ((v0 + (G->v_up * qc::crandom ())) * k));
	if (lava != 0.0f)
	{
		float t7 = qc::launch_lava_spike (self,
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
	int newmis = ternary_77508;
	if (lava != 0.0f)
	{
		G->vr_np_lavashots = G->vr_np_lavashots + 1.0f;
	}
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	Ent (newmis).set (&qfields::touch, game::Fn (fnum::VR_NailPistol_SpikeTouch));
	Ent (newmis).set (&qfields::velocity, dir * qbi::max_ (100.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_speed)));
	// (the hand's and yours, as the other projectiles')
	glm::vec3 carried = qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST);
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + carried);
	if (!QI (lava))
	{
		// VR: through a torch's flame, a lava nail (vr_burning.qc)
		qc::VR_Burn_NailLaunched (Ent (newmis));
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	QSETF (G->self, fld::punchangle_x, 243274, -1.0f);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp; slot 36's Recoil, Flash)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.0599999987f, 160.0f, 0.850000024f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
	if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		float heat = (self->vr_np_heat * (xHand != qk::cVR_OffHand)) + (self->vr_np_heat2 * (xHand == qk::cVR_OffHand));
		float since = G->time - ((self->vr_np_heat_at * (xHand != qk::cVR_OffHand)) +
		                         (self->vr_np_heat_at2 * (xHand == qk::cVR_OffHand)));
		heat = qbi::max_ (0.0f, heat - (since * 4.0f)) + 1.0f;
		float t92 = qc::VR_NailPistol_SlideBack ();
		float until = G->time + t92;
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::vr_np_slide2, until);
			self.set (&qfields::vr_np_heat2, heat);
			self.set (&qfields::vr_np_heat_at2, G->time);
			self.set (&qfields::vr_np_smoke2, G->time + 0.300000012f);
		}
		else
		{
			self.set (&qfields::vr_np_slide, until);
			self.set (&qfields::vr_np_heat, heat);
			self.set (&qfields::vr_np_heat_at, G->time);
			self.set (&qfields::vr_np_smoke, G->time + 0.300000012f);
		}
		qc::VRSetWeaponFrame (self, xHand, 1.0f);
		G->vr_np_shots = G->vr_np_shots + 1.0f;
		G->vr_np_lastnail = Ent (newmis);
		G->vr_np_lastfrom = E (newmis)->origin;
		G->vr_np_lastfwd = qc::VRGetWeaponFireRotFwd (self, xHand);
		G->vr_np_lasthitat = 0.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		glm::vec3 v13 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
		                (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
		float t93 = qc::getCurrentAmmoOrClip (self, xHand);
		bi::dprint (bi::sprintf (qstr::nailpistol_hand_g_fired_from_v, xHand, v13, E (newmis)->velocity, t93));
		glm::vec3 fwd = qc::VRGetWeaponFireRotFwd (self, xHand);
		float t10 = qc::VR_DegreesBetween (E (newmis)->velocity, fwd);
		float t12 = qc::VR_DegreesBetween (dir, fwd);
		bi::dprint (bi::sprintf (qstr::nailpistol_off_the_shot_line_g,
		                         t10,
		                         t12,
		                         carried,
		                         (self->handvel * float (xHand != qk::cVR_OffHand)) +
		                             (self->offhandvel * float (xHand == qk::cVR_OffHand)),
		                         self->velocity));
	}
}

// vr_nailpistol.qc:303
void VR_NailPistol_Attack (float xHand, float, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_Attack);
	const Ent self = game::self ();
	float t0 = self->vr_np_rearm * (xHand != qk::cVR_OffHand);
	float t1 = self->vr_np_rearm2 * (xHand == qk::cVR_OffHand);
	float rearm = t0 + t1;
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) >= 2.0f)
	{
		bi::dprint (bi::sprintf (qstr::nailpistol_the_trigger_hand_g_re, xHand, rearm));
	}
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
		return;
	}
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::vr_np_rearm2, 1.0f);
	}
	else
	{
		self.set (&qfields::vr_np_rearm, 1.0f);
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_nailpistol_slide_delay) > 0.0f;
	if (QI (t0))
	{
		t1 = self->vr_np_lock * (xHand != qk::cVR_OffHand);
		t1 = (t1 + (self->vr_np_lock2 * (xHand == qk::cVR_OffHand))) == 2.0f;
	}
	if (t0 && t1 && !qc::VR_NailPistol_Empty (self, xHand))
	{
		return;
	}
	float cool = qbi::max_ (0.0199999996f, qbi::cvar_hget (G->cvarh_vr_nailpistol_cooldown));
	if (!QI (qc::W_CheckNoAmmo (self, xHand)))
	{
		qc::sound (G->self,
		           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		           qstr::gunclick_wav,
		           1.0f,
		           qk::ATTN_NORM);
		qc::VRGunHaptic (self, xHand, 0.0199999996f, 200.0f, 0.300000012f);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + cool));
		G->vr_np_dry = G->vr_np_dry + 1.0f;
		if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::nailpistol_dry_click_hand_g_nl, xHand));
		}
		return;
	}
	self.set (&qfields::show_hostile, G->time + 1.0f);
	// QVR: heard by its loudness (vr_stealth.qc)
	qc::VR_Stealth_Shot (G->self, WID_NAILPISTOL);
	qc::RuneApplyBlackNoise (G->self);
	qc::SuperDamageSound (self);
	qc::W_FireNailPistol (xHand);
	float t90 = qc::RuneApplyHell (cool, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + t90));
}

// vr_nailpistol.qc:344
float VR_NailPistol_Empty (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_Empty);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	if (qc::VRIsWeaponReloadingEnabledFor (self, self, xHand) != 0.0f)
	{
		// return VRGetWeaponClip(xHand) < 1 || (VR_Reload_ImmersiveFor(WID_NAILPISTOL) && self.ishuman && !VR_FlatPlay(self) &&
		float t0 = qc::VRGetWeaponClip (self, xHand) < 1.0f;
		if (!QI (t0))
		{
			t1 = qc::VR_Reload_ImmersiveFor (29.0f);
			float t2 = self->ishuman;
			t1 = (t1 && t2) && !qc::VR_FlatPlay (self) &&
			     (float)((int)((self->weaponflags * (xHand != qk::cVR_OffHand)) +
			                   (self->weaponflags2 * (xHand == qk::cVR_OffHand))) &
			             (int)qk::QVR_WPNFLAG_NOMAG);
		}
		return t0 || t1;
	}
	return float (qc::getCurrentAmmoCount (self, xHand) < 1.0f);
}

// vr_nailpistol.qc:354
void VR_NailPistol_HandFrame (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_HandFrame);
	if (((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) != WID_NAILPISTOL)
	{
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::vr_np_rearm2, 0.0f);
			self.set (&qfields::vr_np_smoke2, 0.0f);
			self.set (&qfields::vr_np_lock2, 0.0f);
			return;
		}
		self.set (&qfields::vr_np_rearm, 0.0f);
		self.set (&qfields::vr_np_smoke, 0.0f);
		self.set (&qfields::vr_np_lock, 0.0f);
		return;
	}
	if (!QI ((self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand))))
	{
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::vr_np_rearm2, 0.0f);
		}
		else
		{
			self.set (&qfields::vr_np_rearm, 0.0f);
		}
	}
	float empty = qc::VR_NailPistol_Empty (self, xHand);
	float waiting = 0.0f;
	if ((((self->vr_np_lock * (xHand != qk::cVR_OffHand)) + (self->vr_np_lock2 * (xHand == qk::cVR_OffHand))) == 2.0f) &&
	    (!empty))
	{
		float seat = (self->vr_np_seat * (xHand != qk::cVR_OffHand)) + (self->vr_np_seat2 * (xHand == qk::cVR_OffHand));
		if (seat <= 0.0f)
		{
			seat = G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_slide_delay));
			if (xHand == qk::cVR_OffHand)
			{
				self.set (&qfields::vr_np_seat2, seat);
			}
			else
			{
				self.set (&qfields::vr_np_seat, seat);
			}
		}
		if (G->time >= seat)
		{
			qc::VR_NailPistol_Rack (self, xHand);
			if (xHand == qk::cVR_OffHand)
			{
				self.set (&qfields::vr_np_seat2, 0.0f);
			}
			else
			{
				self.set (&qfields::vr_np_seat, 0.0f);
			}
		}
		else
		{
			waiting = 1.0f;
		}
	}
	else if (empty != 0.0f)
	{
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::vr_np_seat2, 0.0f);
		}
		else
		{
			self.set (&qfields::vr_np_seat, 0.0f);
		}
	}
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::vr_np_lock2, empty || waiting ? 2.0f : 1.0f);
	}
	else
	{
		self.set (&qfields::vr_np_lock, empty || waiting ? 2.0f : 1.0f);
	}
	float back = ((G->time < ((self->vr_np_slide * (xHand != qk::cVR_OffHand)) +
	                          (self->vr_np_slide2 * (xHand == qk::cVR_OffHand)))) ||
	              empty) ||
	             waiting;
	qc::VRSetWeaponFrame (self, xHand, back != 0.0f ? 1.0f : 0.0f);
	float at = (self->vr_np_smoke * (xHand != qk::cVR_OffHand)) + (self->vr_np_smoke2 * (xHand == qk::cVR_OffHand));
	if ((at > 0.0f) && (G->time >= at))
	{
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::vr_np_smoke2, 0.0f);
			return;
		}
		// if(xHand == cVR_OffHand) { self.vr_np_smoke2 = 0; } else { self.vr_np_smoke = 0; }
		self.set (&qfields::vr_np_smoke, 0.0f);
	}
}

// vr_nailpistol.qc:407
void VR_NailPistol_PlayerFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailPistol_PlayerFrame);
	qc::VR_NailPistol_HandFrame (self, qk::cVR_MainHand);
	qc::VR_NailPistol_HandFrame (self, qk::cVR_OffHand);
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
	qc::impl_weapon_item (self, qstr::progs_v_nailpistol_mdl, WID_NAILPISTOL);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
