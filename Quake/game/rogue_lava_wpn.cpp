// rogue_lava_wpn.cpp -- the game code of QuakeC's rogue_lava_wpn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/rogue_lava_wpn.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int spawn = 13;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int makeforward = 200;
constexpr int particle2 = 67;
constexpr int makevectors = 2;
constexpr int pointcontents = 36;
constexpr int remove = 14;
constexpr int WriteVec3 = 273;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_lava_wpn.qc:11
int launch_lava_spike (glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::launch_lava_spike, 1);
	int newmis;
	glm::vec3 v0;
	// newmis = spawn();
	newmis = QBUILTINI(qb::spawn);
	// newmis.owner = self;
	Ent (newmis).set (&qfields::owner, G->self);
	// newmis.movetype = MOVETYPE_FLYMISSILE;
	Ent (newmis).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// newmis.solid = SOLID_BBOX;
	Ent (newmis).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// newmis.angles = vectoangles(dir);
	QBUILTIN(qb::vectoangles, dir);
	Ent (newmis).set (&qfields::angles, QV(OFS_RETURN));
	// newmis.touch = lavaspike_touch;
	Ent (newmis).set (&qfields::touch, G->lavaspike_touch);
	// newmis.classname = "lava_spike";
	Ent (newmis).set (&qfields::classname, game::Str (QSTR(55219, "lava_spike")));
	// newmis.think = SUB_Remove;
	Ent (newmis).set (&qfields::think, G->SUB_Remove);
	// newmis.nextthink = time + 6;
	Ent (newmis).set (&qfields::nextthink, G->time + 6.0f);
	// newmis.effects = newmis.effects | EF_VERYDIMLIGHT;
	Ent (newmis).set (&qfields::effects, (float)((int)E(newmis)->effects | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// newmis.effects = newmis.effects | EF_LAVATRAIL;
	Ent (newmis).set (&qfields::effects, (float)((int)E(newmis)->effects | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// setmodel(newmis, "progs/lspike.mdl");
	QBUILTIN(qb::setmodel, newmis, QSTR(53426, "progs/lspike.mdl"));
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	QBUILTIN(qb::setsize, newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(newmis, org);
	QBUILTIN(qb::setorigin, newmis, org);
	// newmis.velocity = dir * VR_NailSpeed(); // QVR: as launch_spike's (1750 until round 23)
	v0 = dir * qc::VR_NailSpeed();
	Ent (newmis).set (&qfields::velocity, v0);
	// VR_ShotPush_Launch(newmis, QVR_SHOTPUSH_NAIL); // VR: pushes the prop it hits or flies through
	qc::VR_ShotPush_Launch(newmis, G->VR_ATT_DAGGER_);
	// return newmis;
	return newmis;
}

// rogue_lava_wpn.qc:41
void W_FireSuperLavaSpikes (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireSuperLavaSpikes, 10);
	const Ent self = game::self ();
	int newmis;
	glm::vec3 dir;
	// sound(self, VRGetGunChannel(xHand), "weapons/spike2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
	// VRSetAttackFinished(xHand, time + 0.2);
	qc::VRSetAttackFinished(xHand, G->time + 0.200000003f);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_LAVA_NAILS, 2);
	qc::delAmmoOrClipAndUpdateCounter(xHand, G->AID_LAVA_NAILS_, 2.0f);
	// makeforward(VRGetWeaponFireRot(xHand));
	QBUILTIN(qb::makeforward, qc::VRGetWeaponFireRot(xHand));
	// dir = v_forward;
	dir = G->v_forward;
	// newmis = launch_lava_spike(VRGetMuzzlePos(xHand), dir);
	newmis = qc::launch_lava_spike((self->muzzlepos * float(xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float(xHand == G->cVR_OffHand)), dir);
	// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched(newmis, xHand);
	// newmis.velocity += vrProjectileVelocity(xHand, VR_PROJK_FAST);
	QSETV(OFS_RETURN, qc::vrProjectileVelocity(xHand, G->cVR_OffHand));
	Ent (newmis).set (&qfields::velocity, E(newmis)->velocity + QV(OFS_RETURN));
	// newmis.touch = superlavaspike_touch;
	Ent (newmis).set (&qfields::touch, G->superlavaspike_touch);
	// newmis.vr_shot_push_kind = QVR_SHOTPUSH_SUPERNAIL;
	Ent (newmis).set (&qfields::vr_shot_push_kind, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel(newmis, "progs/lspike.mdl");
	QBUILTIN(qb::setmodel, newmis, QSTR(53426, "progs/lspike.mdl"));
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	QBUILTIN(qb::setsize, newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 382623, -2.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired(xHand);
	// VRGunHaptic(xHand, 0.05, 150, 1.0);
	qc::VRGunHaptic(xHand, 0.0500000007f, 150.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	QBUILTIN(qb::particle2, (self->muzzlepos * float(xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float(xHand == G->cVR_OffHand)), glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_HIP_HOLSTER_, 1.0f);
	// };
}

// rogue_lava_wpn.qc:69
void W_FireLavaSpikes (float xHand, float ox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireLavaSpikes, 2);
	const Ent self = game::self ();
	float t0;
	int newmis;
	glm::vec3 dir, v4, v7;
	// makevectors(VRGetWeaponFireRot(xHand));
	QBUILTIN(qb::makevectors, qc::VRGetWeaponFireRot(xHand));
	// if(getCurrentAmmoOrClip(xHand) >= 2 && VRGetWeapon(xHand) == WID_SUPER_NAILGUN)
	if (qc::getCurrentAmmoOrClip(xHand) >= 2.0f && ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 7.0f)
	{
		// W_FireSuperLavaSpikes(xHand);
		qc::W_FireSuperLavaSpikes(xHand);
		// return;
		return;
	}
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip(xHand) < 1.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// sound(self, VRGetGunChannel(xHand), "weapons/rocket1i.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(56741, "weapons/rocket1i.wav"), 1.0f, G->TRUE_);
	// VRSetAttackFinished(xHand, time + 0.2);
	qc::VRSetAttackFinished(xHand, G->time + 0.200000003f);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_LAVA_NAILS, 1);
	qc::delAmmoOrClipAndUpdateCounter(xHand, G->AID_LAVA_NAILS_, 1.0f);
	// dir = v_forward;
	dir = G->v_forward;
	// newmis = launch_lava_spike(VRGetMuzzlePos(xHand) + v_right*ox, dir);
	v4 = (self->muzzlepos * float(xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float(xHand == G->cVR_OffHand));
	newmis = qc::launch_lava_spike(v4 + (G->v_right * ox), dir);
	// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched(newmis, xHand);
	// newmis.velocity += vrProjectileVelocity(xHand, VR_PROJK_FAST);
	QSETV(OFS_RETURN, qc::vrProjectileVelocity(xHand, G->cVR_OffHand));
	Ent (newmis).set (&qfields::velocity, E(newmis)->velocity + QV(OFS_RETURN));
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 382711, -2.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired(xHand);
	// VRGunHaptic(xHand, 0.05, 150, 1.0);
	qc::VRGunHaptic(xHand, 0.0500000007f, 150.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand) + v_right*ox, '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	v7 = (self->muzzlepos * float(xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float(xHand == G->cVR_OffHand));
	QBUILTIN(qb::particle2, v7 + (G->v_right * ox), glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_HIP_HOLSTER_, 1.0f);
	// };
}

// rogue_lava_wpn.qc:105
void lavaspike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaspike_touch, 3);
	int t0;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E(G->other)->solid == G->TRUE_)
	{
		// return;    // trigger field, do nothing
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BOLT, 9);
	qc::VR_Proj_Begin(G->TRUE_, 9.0f);
	// makeforward_mdl(self.angles);
	qc::makeforward_mdl(E(G->self)->angles);
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// spawn_touchblood (9);
		qc::spawn_touchblood(9.0f);
		// VR_Burn_LavaNail(); // VR: yours set it on fire (vr_burning.qc)
		qc::VR_Burn_LavaNail();
		// if(other.classname == "player")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
		{
			// T_Damage(other, self, self.owner, 9 * VR_WpnDmgScale(self.owner, cvarh_vr_dmg_lava_nail, 15)); // (Weapon Damage)
			t0 = QI(9.0f * qc::VR_WpnDmgScale(QI(E(G->self)->owner.bits ()), G->cvarh_vr_dmg_lava_nail, 15.0f));
			qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), QF(t0));
			// else // is a monster
			// if(other.classname != "monster_lava_man")
		}
		else if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53859, "monster_lava_man"))))
		{
			// T_Damage(other, self, self.owner, VR_WpnDmg(self.owner, cvarh_vr_dmg_lava_nail, 15));
			F(OFS_RETURN) = qc::VR_WpnDmg(QI(E(G->self)->owner.bits ()), G->cvarh_vr_dmg_lava_nail, 15.0f);
			qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), F(OFS_RETURN));
		}
		// else
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// if(self.classname == "wizspike")
		if (QCPP_SEQ(E(G->self)->classname, QSTR(55223, "wizspike")))
		{
			// WriteByte(MSG_BROADCAST, TE_WIZSPIKE);
			qc::WriteByte(G->cVR_OffHand, G->AID_PLASMA_);
			// else if(self.classname == "knightspike")
		}
		else if (QCPP_SEQ(E(G->self)->classname, QSTR(55222, "knightspike")))
		{
			// WriteByte(MSG_BROADCAST, TE_KNIGHTSPIKE);
			qc::WriteByte(G->cVR_OffHand, G->FL_CLIENT_);
			// else
			// spike_bullethole();
		}
		else
		{
			qc::spike_bullethole();
			// WriteByte(MSG_BROADCAST, TE_SPIKE);
			qc::WriteByte(G->cVR_OffHand, G->cVR_OffHand);
			// WriteVec3(MSG_BROADCAST, self.origin);
		}
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
		// VR_Proj_End();
	}
	qc::VR_Proj_End();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// rogue_lava_wpn.qc:177
void superlavaspike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::superlavaspike_touch, 3);
	float old_armortype;
	int t0;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E(G->other)->solid == G->TRUE_)
	{
		// return;    // trigger field, do nothing
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BOLT, 18);
	qc::VR_Proj_Begin(G->TRUE_, 18.0f);
	// makeforward_mdl(self.angles);
	qc::makeforward_mdl(E(G->self)->angles);
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// spawn_touchblood (18);
		qc::spawn_touchblood(18.0f);
		// VR_Burn_LavaNail(); // VR: yours set it on fire (vr_burning.qc)
		qc::VR_Burn_LavaNail();
		// if(other.classname == "player")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
		{
			// old_armortype = other.armortype;
			old_armortype = E(G->other)->armortype;
			// other.armortype = other.armortype * 0.5;
			Ent (G->other).set (&qfields::armortype, E(G->other)->armortype * 0.5f);
			// T_Damage(other, self, self.owner, 18 * VR_WpnDmgScale(self.owner, cvarh_vr_dmg_super_lava_nail, 30)); // (Weapon Damage)
			t0 = QI(18.0f * qc::VR_WpnDmgScale(QI(E(G->self)->owner.bits ()), G->cvarh_vr_dmg_super_lava_nail, 30.0f));
			qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), QF(t0));
			// if(other.armortype != 0)
			if (E(G->other)->armortype != 0.0f)
			{
				// other.armortype = old_armortype;
				Ent (G->other).set (&qfields::armortype, old_armortype);
			}
			// else        // is a monster, do 50% more damage
			// if(other.classname != "monster_lava_man")
		}
		else if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53859, "monster_lava_man"))))
		{
			// T_Damage(other, self, self.owner, VR_WpnDmg(self.owner, cvarh_vr_dmg_super_lava_nail, 30));
			F(OFS_RETURN) = qc::VR_WpnDmg(QI(E(G->self)->owner.bits ()), G->cvarh_vr_dmg_super_lava_nail, 30.0f);
			qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), F(OFS_RETURN));
		}
		// else
		// spike_bullethole();
	}
	else
	{
		qc::spike_bullethole();
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_SUPERSPIKE);
		qc::WriteByte(G->cVR_OffHand, G->TRUE_);
		// WriteVec3(MSG_BROADCAST, self.origin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
		// VR_Proj_End();
	}
	qc::VR_Proj_End();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void launch_lava_spike ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::launch_lava_spike (QV(OFS_PARM0), QV(OFS_PARM1));
}
void W_FireSuperLavaSpikes ()
{
	float *const qg = qcvm->globals;
	qc::W_FireSuperLavaSpikes (F(OFS_PARM0));
	QCPP_DONEG();
}
void W_FireLavaSpikes ()
{
	float *const qg = qcvm->globals;
	qc::W_FireLavaSpikes (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void lavaspike_touch ()
{
	float *const qg = qcvm->globals;
	qc::lavaspike_touch ();
	QCPP_DONEG();
}
void superlavaspike_touch ()
{
	float *const qg = qcvm->globals;
	qc::superlavaspike_touch ();
	QCPP_DONEG();
}
} // namespace qct
