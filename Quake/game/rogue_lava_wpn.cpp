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
constexpr int launch_lava_spike = 7394;
constexpr int W_FireSuperLavaSpikes = 7395;
constexpr int W_FireLavaSpikes = 7396;
constexpr int lavaspike_touch = 7397;
constexpr int superlavaspike_touch = 7398;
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
	int newmis;
	glm::vec3 v0;
	// newmis = spawn();
	newmis = bi::spawn ().ofs ();
	// newmis.owner = self;
	Ent (newmis).set (&qfields::owner, self);
	// newmis.movetype = MOVETYPE_FLYMISSILE;
	Ent (newmis).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// newmis.solid = SOLID_BBOX;
	Ent (newmis).set (&qfields::solid, qk::SOLID_BBOX);
	// newmis.angles = vectoangles(dir);
	Ent (newmis).set (&qfields::angles, bi::vectoangles (dir));
	// newmis.touch = lavaspike_touch;
	Ent (newmis).set (&qfields::touch, G->lavaspike_touch);
	// newmis.classname = "lava_spike";
	Ent (newmis).set (&qfields::classname, qstr::lava_spike);
	// newmis.think = SUB_Remove;
	Ent (newmis).set (&qfields::think, G->SUB_Remove);
	// newmis.nextthink = time + 6;
	Ent (newmis).set (&qfields::nextthink, G->time + 6.0f);
	// newmis.effects = newmis.effects | EF_VERYDIMLIGHT;
	Ent (newmis).set (&qfields::effects, (float)((int)E (newmis)->effects | (int)qk::EF_VERYDIMLIGHT));
	// newmis.effects = newmis.effects | EF_LAVATRAIL;
	Ent (newmis).set (&qfields::effects, (float)((int)E (newmis)->effects | (int)qk::EF_LAVATRAIL));
	// setmodel(newmis, "progs/lspike.mdl");
	bi::setmodel (Ent (newmis), qstr::progs_lspike_mdl);
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (newmis), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// setorigin(newmis, org);
	bi::setorigin (Ent (newmis), org);
	// newmis.velocity = dir * VR_NailSpeed(); // QVR: as launch_spike's (1750 until round 23)
	v0 = dir * qc::VR_NailSpeed ();
	Ent (newmis).set (&qfields::velocity, v0);
	// VR_ShotPush_Launch(newmis, QVR_SHOTPUSH_NAIL); // VR: pushes the prop it hits or flies through
	qc::VR_ShotPush_Launch (Ent (newmis), qk::QVR_SHOTPUSH_NAIL);
	// return newmis;
	return Ent (newmis);
}

// rogue_lava_wpn.qc:41
void W_FireSuperLavaSpikes (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireSuperLavaSpikes);
	int newmis;
	glm::vec3 dir;
	// sound(self, VRGetGunChannel(xHand), "weapons/spike2.wav", 1, ATTN_NORM);
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_spike2_wav,
	           1.0f,
	           qk::ATTN_NORM);
	// VRSetAttackFinished(xHand, time + 0.2);
	qc::VRSetAttackFinished (self, xHand, G->time + 0.200000003f);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_LAVA_NAILS, 2);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_LAVA_NAILS, 2.0f);
	// makeforward(VRGetWeaponFireRot(xHand));
	bi::makeforward (qc::VRGetWeaponFireRot (self, xHand));
	// dir = v_forward;
	dir = G->v_forward;
	// newmis = launch_lava_spike(VRGetMuzzlePos(xHand), dir);
	newmis = qc::launch_lava_spike (self,
	                                (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                                    (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	                                dir)
	             .ofs ();
	// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	// newmis.velocity += vrProjectileVelocity(xHand, VR_PROJK_FAST);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST));
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + QV (OFS_RETURN));
	// newmis.touch = superlavaspike_touch;
	Ent (newmis).set (&qfields::touch, G->superlavaspike_touch);
	// newmis.vr_shot_push_kind = QVR_SHOTPUSH_SUPERNAIL;
	Ent (newmis).set (&qfields::vr_shot_push_kind, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel(newmis, "progs/lspike.mdl");
	bi::setmodel (Ent (newmis), qstr::progs_lspike_mdl);
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (newmis), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 382623, -2.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.05, 150, 1.0);
	qc::VRGunHaptic (self, xHand, 0.0500000007f, 150.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
	// };
}

// rogue_lava_wpn.qc:69
void W_FireLavaSpikes (Ent self, float xHand, float ox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireLavaSpikes);
	float t0;
	int newmis;
	glm::vec3 dir, v4, v7;
	// makevectors(VRGetWeaponFireRot(xHand));
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	// if(getCurrentAmmoOrClip(xHand) >= 2 && VRGetWeapon(xHand) == WID_SUPER_NAILGUN)
	if (qc::getCurrentAmmoOrClip (self, xHand) >= 2.0f &&
	    ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 7.0f)
	{
		// W_FireSuperLavaSpikes(xHand);
		qc::W_FireSuperLavaSpikes (self, xHand);
		// return;
		return;
	}
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip (self, xHand) < 1.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// sound(self, VRGetGunChannel(xHand), "weapons/rocket1i.wav", 1, ATTN_NORM);
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_rocket1i_wav,
	           1.0f,
	           qk::ATTN_NORM);
	// VRSetAttackFinished(xHand, time + 0.2);
	qc::VRSetAttackFinished (self, xHand, G->time + 0.200000003f);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_LAVA_NAILS, 1);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_LAVA_NAILS, 1.0f);
	// dir = v_forward;
	dir = G->v_forward;
	// newmis = launch_lava_spike(VRGetMuzzlePos(xHand) + v_right*ox, dir);
	v4 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) + (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	newmis = qc::launch_lava_spike (self, v4 + (G->v_right * ox), dir).ofs ();
	// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	// newmis.velocity += vrProjectileVelocity(xHand, VR_PROJK_FAST);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST));
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + QV (OFS_RETURN));
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 382711, -2.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.05, 150, 1.0);
	qc::VRGunHaptic (self, xHand, 0.0500000007f, 150.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand) + v_right*ox, '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	v7 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) + (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	bi::particle2 (v7 + (G->v_right * ox), glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNSMOKE, 1.0f);
	// };
}

// rogue_lava_wpn.qc:105
void lavaspike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaspike_touch);
	int t0;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// return;    // trigger field, do nothing
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BOLT, 9);
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, 9.0f);
	// makeforward_mdl(self.angles);
	qc::makeforward_mdl (E (G->self)->angles);
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// spawn_touchblood (9);
		qc::spawn_touchblood (game::self (), 9.0f);
		// VR_Burn_LavaNail(); // VR: yours set it on fire (vr_burning.qc)
		qc::VR_Burn_LavaNail (game::self ());
		// if(other.classname == "player")
		if (QCPP_SEQ (E (G->other)->classname, qstr::player))
		{
			// T_Damage(other, self, self.owner, 9 * VR_WpnDmgScale(self.owner, cvarh_vr_dmg_lava_nail, 15)); // (Weapon Damage)
			t0 = QI (9.0f * qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_lava_nail, 15.0f));
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), QF (t0));
			// else // is a monster
			// if(other.classname != "monster_lava_man")
		}
		else if (QI (QCPP_SNE (E (G->other)->classname, qstr::monster_lava_man)))
		{
			// T_Damage(other, self, self.owner, VR_WpnDmg(self.owner, cvarh_vr_dmg_lava_nail, 15));
			F (OFS_RETURN) = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_lava_nail, 15.0f);
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), F (OFS_RETURN));
		}
		// else
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// if(self.classname == "wizspike")
		if (QCPP_SEQ (E (G->self)->classname, qstr::wizspike))
		{
			// WriteByte(MSG_BROADCAST, TE_WIZSPIKE);
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
			// else if(self.classname == "knightspike")
		}
		else if (QCPP_SEQ (E (G->self)->classname, qstr::knightspike))
		{
			// WriteByte(MSG_BROADCAST, TE_KNIGHTSPIKE);
			qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
			// else
			// spike_bullethole();
		}
		else
		{
			qc::spike_bullethole (game::self ());
			// WriteByte(MSG_BROADCAST, TE_SPIKE);
			qc::WriteByte (to::everyoneLossy (), 0.0f);
			// WriteVec3(MSG_BROADCAST, self.origin);
		}
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
		// VR_Proj_End();
	}
	qc::VR_Proj_End ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// rogue_lava_wpn.qc:177
void superlavaspike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::superlavaspike_touch);
	float old_armortype;
	int t0;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// return;    // trigger field, do nothing
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BOLT, 18);
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, 18.0f);
	// makeforward_mdl(self.angles);
	qc::makeforward_mdl (E (G->self)->angles);
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// spawn_touchblood (18);
		qc::spawn_touchblood (game::self (), 18.0f);
		// VR_Burn_LavaNail(); // VR: yours set it on fire (vr_burning.qc)
		qc::VR_Burn_LavaNail (game::self ());
		// if(other.classname == "player")
		if (QCPP_SEQ (E (G->other)->classname, qstr::player))
		{
			// old_armortype = other.armortype;
			old_armortype = E (G->other)->armortype;
			// other.armortype = other.armortype * 0.5;
			G->other.set (&qfields::armortype, E (G->other)->armortype * 0.5f);
			// T_Damage(other, self, self.owner, 18 * VR_WpnDmgScale(self.owner, cvarh_vr_dmg_super_lava_nail, 30)); // (Weapon Damage)
			t0 = QI (18.0f *
			         qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_super_lava_nail, 30.0f));
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), QF (t0));
			// if(other.armortype != 0)
			if (E (G->other)->armortype != 0.0f)
			{
				// other.armortype = old_armortype;
				G->other.set (&qfields::armortype, old_armortype);
			}
			// else        // is a monster, do 50% more damage
			// if(other.classname != "monster_lava_man")
		}
		else if (QI (QCPP_SNE (E (G->other)->classname, qstr::monster_lava_man)))
		{
			// T_Damage(other, self, self.owner, VR_WpnDmg(self.owner, cvarh_vr_dmg_super_lava_nail, 30));
			F (OFS_RETURN) = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_super_lava_nail, 30.0f);
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), F (OFS_RETURN));
		}
		// else
		// spike_bullethole();
	}
	else
	{
		qc::spike_bullethole (game::self ());
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte(MSG_BROADCAST, TE_SUPERSPIKE);
		qc::WriteByte (to::everyoneLossy (), TE_SUPERSPIKE);
		// WriteVec3(MSG_BROADCAST, self.origin);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
		// VR_Proj_End();
	}
	qc::VR_Proj_End ();
	// remove(self);
	bi::remove (G->self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void launch_lava_spike ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::launch_lava_spike (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void W_FireSuperLavaSpikes ()
{
	float* const qg = qcvm->globals;
	qc::W_FireSuperLavaSpikes (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_FireLavaSpikes ()
{
	float* const qg = qcvm->globals;
	qc::W_FireLavaSpikes (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void lavaspike_touch ()
{
	float* const qg = qcvm->globals;
	qc::lavaspike_touch ();
	QCPP_DONEG ();
}
void superlavaspike_touch ()
{
	float* const qg = qcvm->globals;
	qc::superlavaspike_touch ();
	QCPP_DONEG ();
}
} // namespace qct
