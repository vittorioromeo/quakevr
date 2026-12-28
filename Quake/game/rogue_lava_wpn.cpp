// rogue_lava_wpn.cpp -- the game code of QuakeC's rogue_lava_wpn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/rogue_lava_wpn.h"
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
constexpr int launch_lava_spike = 7394;
constexpr int W_FireSuperLavaSpikes = 7395;
constexpr int W_FireLavaSpikes = 7396;
constexpr int lavaspike_touch = 7397;
constexpr int superlavaspike_touch = 7398;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm lava_spike {55219}; // "lava_spike"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_lspike_mdl {53426}; // "progs/lspike.mdl"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
constexpr game::StrImm wizspike {55223}; // "wizspike"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_lava_wpn.qc:11
Ent launch_lava_spike (Ent self, glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::launch_lava_spike);
	int newmis = bi::spawn ().ofs ();
	Ent (newmis).set (&qfields::owner, self);
	Ent (newmis).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (newmis).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (newmis).set (&qfields::angles, bi::vectoangles (dir));
	Ent (newmis).set (&qfields::touch, game::Fn (fnum::lavaspike_touch));
	Ent (newmis).set (&qfields::classname, qstr::lava_spike);
	Ent (newmis).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (newmis).set (&qfields::nextthink, G->time + 6.0f);
	Ent (newmis).set (&qfields::effects, (float)((int)E (newmis)->effects | (int)qk::EF_VERYDIMLIGHT));
	Ent (newmis).set (&qfields::effects, (float)((int)E (newmis)->effects | (int)qk::EF_LAVATRAIL));
	bi::setmodel (Ent (newmis), qstr::progs_lspike_mdl);
	bi::setsize (Ent (newmis), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (Ent (newmis), org);
	// QVR: as launch_spike's (1750 until round 23)
	glm::vec3 v0 = dir * qc::VR_NailSpeed ();
	Ent (newmis).set (&qfields::velocity, v0);
	// VR: pushes the prop it hits or flies through
	qc::VR_ShotPush_Launch (Ent (newmis), qk::QVR_SHOTPUSH_NAIL);
	return Ent (newmis);
}

// rogue_lava_wpn.qc:41
void W_FireSuperLavaSpikes (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireSuperLavaSpikes);
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_spike2_wav,
	           1.0f,
	           qk::ATTN_NORM);
	qc::VRSetAttackFinished (self, xHand, G->time + 0.200000003f);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_LAVA_NAILS, 2.0f);
	bi::makeforward (qc::VRGetWeaponFireRot (self, xHand));
	glm::vec3 dir = G->v_forward;
	int newmis = qc::launch_lava_spike (self,
	                                    (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                                        (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	                                    dir)
	                 .ofs ();
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST));
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + QV (OFS_RETURN));
	Ent (newmis).set (&qfields::touch, game::Fn (fnum::superlavaspike_touch));
	Ent (newmis).set (&qfields::vr_shot_push_kind, qk::QVR_SHOTPUSH_SUPERNAIL);
	bi::setmodel (Ent (newmis), qstr::progs_lspike_mdl);
	bi::setsize (Ent (newmis), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	QSETF (self, fld::punchangle_x, 382623, -2.0f);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.0500000007f, 150.0f, 1.0f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
}

// rogue_lava_wpn.qc:69
void W_FireLavaSpikes (Ent self, float xHand, float ox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireLavaSpikes);
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	if (qc::getCurrentAmmoOrClip (self, xHand) >= 2.0f &&
	    ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == WID_SUPER_NAILGUN)
	{
		qc::W_FireSuperLavaSpikes (self, xHand);
		return;
	}
	if (qc::getCurrentAmmoOrClip (self, xHand) < 1.0f)
	{
		return;
	}
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_rocket1i_wav,
	           1.0f,
	           qk::ATTN_NORM);
	qc::VRSetAttackFinished (self, xHand, G->time + 0.200000003f);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_LAVA_NAILS, 1.0f);
	glm::vec3 dir = G->v_forward;
	glm::vec3 v4 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	               (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	int newmis = qc::launch_lava_spike (self, v4 + (G->v_right * ox), dir).ofs ();
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST));
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + QV (OFS_RETURN));
	QSETF (self, fld::punchangle_x, 382711, -2.0f);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.0500000007f, 150.0f, 1.0f);
	glm::vec3 v7 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	               (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	bi::particle2 (v7 + (G->v_right * ox), glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNSMOKE, 1.0f);
}

// rogue_lava_wpn.qc:105
void lavaspike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaspike_touch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// trigger field, do nothing
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, 9.0f);
	qc::makeforward_mdl (E (G->self)->angles);
	if (E (G->other)->takedamage != 0.0f)
	{
		qc::spawn_touchblood (game::self (), 9.0f);
		// VR: yours set it on fire (vr_burning.qc)
		qc::VR_Burn_LavaNail (game::self ());
		if (QCPP_SEQ (E (G->other)->classname, qstr::player))
		{
			// (Weapon Damage)
			int t0 = QI (
			    9.0f * qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_lava_nail, 15.0f));
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), QF (t0));
			// is a monster
		}
		else if (QI (QCPP_SNE (E (G->other)->classname, qstr::monster_lava_man)))
		{
			float t90 = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_lava_nail, 15.0f);
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), t90);
		}
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		if (QCPP_SEQ (E (G->self)->classname, qstr::wizspike))
		{
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
		}
		else if (QCPP_SEQ (E (G->self)->classname, qstr::knightspike))
		{
			qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
		}
		else
		{
			qc::spike_bullethole (game::self ());
			qc::WriteByte (to::everyoneLossy (), TE_SPIKE);
		}
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	}
	qc::VR_Proj_End ();
	bi::remove (G->self);
}

// rogue_lava_wpn.qc:177
void superlavaspike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::superlavaspike_touch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// trigger field, do nothing
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, 18.0f);
	qc::makeforward_mdl (E (G->self)->angles);
	if (E (G->other)->takedamage != 0.0f)
	{
		qc::spawn_touchblood (game::self (), 18.0f);
		// VR: yours set it on fire (vr_burning.qc)
		qc::VR_Burn_LavaNail (game::self ());
		if (QCPP_SEQ (E (G->other)->classname, qstr::player))
		{
			float old_armortype = E (G->other)->armortype;
			G->other.set (&qfields::armortype, E (G->other)->armortype * 0.5f);
			// (Weapon Damage)
			int t0 = QI (
			    18.0f * qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_super_lava_nail, 30.0f));
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), QF (t0));
			if (E (G->other)->armortype != 0.0f)
			{
				G->other.set (&qfields::armortype, old_armortype);
			}
			// is a monster, do 50% more damage
		}
		else if (QI (QCPP_SNE (E (G->other)->classname, qstr::monster_lava_man)))
		{
			float t90 = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_super_lava_nail, 30.0f);
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), t90);
		}
	}
	else
	{
		qc::spike_bullethole (game::self ());
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_SUPERSPIKE);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	}
	qc::VR_Proj_End ();
	bi::remove (G->self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
