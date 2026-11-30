// rogue_mult_wpn.cpp -- the game code of QuakeC's rogue_mult_wpn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_mg3_supershambler.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int owner = 95;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int classname = 28;
constexpr int v_angle = 70;
constexpr int v_angle_y = 71;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int angles = 19;
constexpr int touch = 42;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int punchangle_x = 25;
constexpr int velocity_z = 18;
constexpr int origin = 10;
constexpr int enemy = 75;
constexpr int delay = 512;
constexpr int frame = 30;
constexpr int effects = 32;
constexpr int lip = 528;
constexpr int ammo_plasma = 2789;
} // namespace fld
namespace qb
{
constexpr int WriteVec3 = 273;
constexpr int spawn = 13;
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int particle2 = 67;
constexpr int pointcontents = 36;
constexpr int remove = 14;
constexpr int traceline = 15;
constexpr int findradius = 20;
} // namespace qb
} // namespace

namespace qc
{

// rogue_mult_wpn.qc:10
void MiniGrenadeExplode ()
{
	QCPP_ENTERF(7705, 4);
	// if(self.owner.classname == "player")
	if (QCPP_SEQ(E(E(G->self)->owner)->classname, QSTR(53483, "player")))
	{
		// T_RadiusDamage(self, self.owner, VR_WpnDmg(self.owner, cvarh_vr_dmg_multi_grenade, 90), world); // (Weapon Damage)
		F(OFS_RETURN) = qc::VR_WpnDmg(QI(QF(E(G->self)->owner)), G->cvarh_vr_dmg_multi_grenade, 90.0f);
		qc::T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), F(OFS_RETURN), G->world);
		// else
		// T_RadiusDamage(self, self.owner, 60, world);
	}
	else
	{
		qc::T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), 60.0f, G->world);
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	}
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// WriteByte(MSG_BROADCAST, 230);
	qc::WriteByte(G->cVR_OffHand, 230.0f);
	// WriteByte(MSG_BROADCAST, 5);
	qc::WriteByte(G->cVR_OffHand, 5.0f);
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:30
void MiniGrenadeLaunch (float offsetAngle)
{
	QCPP_ENTERF(7706, 1);
	int missile, t1, t2;
	glm::vec3 v0;
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self.owner;
	QSETI(missile, fld::owner, 385046, E(G->self)->owner);
	// VR_DamageCredit_Inherit(missile, self); // (a bomblet's credit: its multi grenade's)
	qc::VR_DamageCredit_Inherit(missile, G->self);
	// missile.movetype = MOVETYPE_BOUNCE;
	QSETF(missile, fld::movetype, 385051, G->MOVETYPE_BOUNCE_);
	// missile.solid = SOLID_BBOX;
	QSETF(missile, fld::solid, 385053, G->VR_ATT_DAGGER_);
	// missile.classname = "MiniGrenade";
	QSETI(missile, fld::classname, 385055, QSTR(55217, "MiniGrenade"));
	// missile.v_angle = self.v_angle;
	QSETV3(missile, fld::v_angle, 385058, E(G->self)->v_angle);
	// missile.v_angle_y = missile.v_angle_y + offsetAngle;
	QSETF(missile, fld::v_angle_y, 385062, E(missile)->v_angle.y + offsetAngle);
	// makevectors(missile.v_angle);
	QBUILTIN(qb::makevectors, E(missile)->v_angle);
	// missile.velocity = v_forward*100 + v_up*400;
	QSETV3(missile, fld::velocity, 385069, (G->v_forward * 100.0f) + (G->v_up * 400.0f));
	// tempRand = (crandom()*60) - 30;
	t1 = QI(qc::crandom() * 60.0f);
	// missile.velocity += tempRand * v_forward;
	v0 = E(missile)->velocity + ((QF(t1) - 30.0f) * G->v_forward);
	QSETV3(missile, fld::velocity, 385077, v0);
	// tempRand = (crandom()*40) - 20;
	t1 = QI(qc::crandom() * 40.0f);
	// missile.velocity += tempRand * v_right;
	v0 = E(missile)->velocity + ((QF(t1) - 20.0f) * G->v_right);
	QSETV3(missile, fld::velocity, 385085, v0);
	// tempRand = (crandom()*60) - 30;
	t1 = QI(qc::crandom() * 60.0f);
	// missile.velocity += tempRand * v_up;
	v0 = E(missile)->velocity + ((QF(t1) - 30.0f) * G->v_up);
	QSETV3(missile, fld::velocity, 385093, v0);
	// missile.avelocity = '300 300 300';
	QSETV3(missile, fld::avelocity, 385095, glm::vec3(300.0f, 300.0f, 300.0f));
	// missile.angles = vectoangles(missile.velocity);
	QBUILTIN(qb::vectoangles, E(missile)->velocity);
	QSETV3(missile, fld::angles, 385099, QV(OFS_RETURN));
	// missile.touch = MultiGrenadeTouch;
	QSETI(missile, fld::touch, 385101, G->MultiGrenadeTouch);
	// setmodel(missile, "progs/mervup.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(54215, "progs/mervup.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin);
	QBUILTIN(qb::setorigin, missile, E(G->self)->origin);
	// missile.nextthink = time + 1 + (crandom() * 0.5);
	t1 = QI(G->time + 1.0f);
	t2 = QI(qc::crandom() * 0.5f);
	t1 = QI(QF(t1) + QF(t2));
	QSETF(missile, fld::nextthink, 385117, QF(t1));
	// missile.think = MiniGrenadeExplode;
	QSETI(missile, fld::think, 385119, G->MiniGrenadeExplode);
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:68
void MultiGrenadeExplode ()
{
	QCPP_ENTERF(7707, 2);
	// MiniGrenadeLaunch(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(385123, 1, qct::MiniGrenadeLaunch);
	// MiniGrenadeLaunch(72);
	F(OFS_PARM0) = 72.0f;
	QCPP_CALL(385125, 1, qct::MiniGrenadeLaunch);
	// MiniGrenadeLaunch(144);
	F(OFS_PARM0) = 144.0f;
	QCPP_CALL(385127, 1, qct::MiniGrenadeLaunch);
	// MiniGrenadeLaunch(216);
	F(OFS_PARM0) = 216.0f;
	QCPP_CALL(385129, 1, qct::MiniGrenadeLaunch);
	// MiniGrenadeLaunch(288);
	F(OFS_PARM0) = 288.0f;
	QCPP_CALL(385131, 1, qct::MiniGrenadeLaunch);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(385133, 1, 14); // remove
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:79
void MultiGrenadeTouch ()
{
	QCPP_ENTERF(7708, 3);
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.takedamage == DAMAGE_AIM)
	if (E(G->other)->takedamage == G->VR_ATT_DAGGER_)
	{
		// if(self.classname == "MiniGrenade")
		if (QCPP_SEQ(E(G->self)->classname, QSTR(55217, "MiniGrenade")))
		{
			// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
			qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
			// MiniGrenadeExplode();
			qc::MiniGrenadeExplode();
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.owner.classname == "player")
		if (QCPP_SEQ(E(E(G->self)->owner)->classname, QSTR(53483, "player")))
		{
			// GrenadeExplode();
			qc::GrenadeExplode();
			// return;
			QCPP_LEAVE(); return;
		}
		// MiniGrenadeExplode();
		qc::MiniGrenadeExplode();
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_WEAPON, "weapons/bounce.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(54643, "weapons/bounce.wav"), 1.0f, G->TRUE_);
	// if(self.velocity == '0 0 0')
	if (qveq(E(G->self)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.avelocity = '0 0 0';
		QSETV3(G->self, fld::avelocity, 385167, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:118
void W_FireMultiGrenade (float xHand)
{
	QCPP_ENTERF(7709, 4);
	int missile;
	glm::vec3 v0, v1;
	// delAmmoOrClipAndUpdateCounter(xHand, AID_MULTI_ROCKETS, 1);
	qc::delAmmoOrClipAndUpdateCounter(xHand, G->QVR_HS_RIGHT_HIP_HOLSTER_, 1.0f);
	// sound(self, VRGetGunChannel(xHand), "weapons/grenade.wav", 1, ATTN_NORM);
	qc::sound(G->self, (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(56878, "weapons/grenade.wav"), 1.0f, G->TRUE_);
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 385184, -2.0f);
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	QSETI(missile, fld::owner, 385188, G->self);
	// missile.movetype = MOVETYPE_BOUNCE;
	QSETF(missile, fld::movetype, 385190, G->MOVETYPE_BOUNCE_);
	// missile.solid = SOLID_BBOX;
	QSETF(missile, fld::solid, 385192, G->VR_ATT_DAGGER_);
	// missile.classname = "MultiGrenade";
	QSETI(missile, fld::classname, 385194, QSTR(54666, "MultiGrenade"));
	// tmpAngles = VRGetWeaponFireRot(xHand);
	v0 = qc::VRGetWeaponFireRot(xHand);
	// makevectors(tmpAngles);
	QBUILTIN(qb::makevectors, v0);
	// if(VRHandsTracked(self))
	if (!((!(float)((int)E(G->self)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)) != 0.0f))
	{
		// if(tmpAngles_x)
		if (v0.x != 0.0f)
		{
			// missile.velocity = v_forward*600 + crandom()*v_right*10 + crandom()*v_up*10;
			v1 = G->v_forward * 600.0f;
			F(OFS_RETURN) = qc::crandom();
			v1 = v1 + ((F(OFS_RETURN) * G->v_right) * 10.0f);
			F(OFS_RETURN) = qc::crandom();
			QSETV3(missile, fld::velocity, 385217, v1 + ((F(OFS_RETURN) * G->v_up) * 10.0f));
			// else
			// missile.velocity = v_forward * 600;
		}
		else
		{
			QSETV3(missile, fld::velocity, 385221, G->v_forward * 600.0f);
			// missile.velocity += vrProjectileVelocity(xHand, VR_PROJK_LOBBED);
		}
		QSETV(OFS_RETURN, qc::vrProjectileVelocity(xHand, G->TRUE_));
		QSETV3(missile, fld::velocity, 385228, E(missile)->velocity + QV(OFS_RETURN));
		// else
		// if(tmpAngles_x)
	}
	else if (v0.x != 0.0f)
	{
		// missile.velocity = v_forward*600 + v_up * 200 + crandom()*v_right*10 + crandom()*v_up*10;
		v1 = (G->v_forward * 600.0f) + (G->v_up * 200.0f);
		F(OFS_RETURN) = qc::crandom();
		v1 = v1 + ((F(OFS_RETURN) * G->v_right) * 10.0f);
		F(OFS_RETURN) = qc::crandom();
		QSETV3(missile, fld::velocity, 385244, v1 + ((F(OFS_RETURN) * G->v_up) * 10.0f));
		// else
		// missile.velocity = v_forward * 600;
	}
	else
	{
		QSETV3(missile, fld::velocity, 385248, G->v_forward * 600.0f);
		// missile.velocity_z = 200;
		QSETF(missile, fld::velocity_z, 385250, 200.0f);
		// missile.avelocity = '300 300 300';
	}
	QSETV3(missile, fld::avelocity, 385252, glm::vec3(300.0f, 300.0f, 300.0f));
	// missile.angles = vectoangles(missile.velocity);
	QBUILTIN(qb::vectoangles, E(missile)->velocity);
	QSETV3(missile, fld::angles, 385256, QV(OFS_RETURN));
	// missile.touch = MultiGrenadeTouch;
	QSETI(missile, fld::touch, 385258, G->MultiGrenadeTouch);
	// missile.nextthink = time + 1;
	QSETF(missile, fld::nextthink, 385261, G->time + 1.0f);
	// missile.think = MultiGrenadeExplode;
	QSETI(missile, fld::think, 385263, G->MultiGrenadeExplode);
	// setmodel(missile, "progs/mervup.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(54215, "progs/mervup.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, VRGetMuzzlePos(xHand));
	QBUILTIN(qb::setorigin, missile, (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand)));
	// VR_ShotLaunched(missile, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched(missile, xHand);
	// VR_GrenShot_Make(missile); // QVR: a shot sets it off (vr_grenade_shoot; vr_grenade.qc)
	qc::VR_GrenShot_Make(missile);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired(xHand);
	// VRGunHaptic(xHand, 0.4, 75, 1.0);
	qc::VRGunHaptic(xHand, 0.400000006f, 75.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 2);
	QBUILTIN(qb::particle2, (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand)), glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_HIP_HOLSTER_, 2.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:188
void MultiRocketExplode ()
{
	QCPP_ENTERF(7710, 4);
	float damg, multiScale, t0;
	glm::vec3 v0, v1;
	// float multiScale = VR_WpnDmgScale(self.owner, cvarh_vr_dmg_multi_rocket, 60); // (Weapon Damage)
	multiScale = qc::VR_WpnDmgScale(QI(QF(E(G->self)->owner)), G->cvarh_vr_dmg_multi_rocket, 60.0f);
	// damg = (60 + random()*15) * multiScale;
	t0 = qbi::random() * 15.0f;
	damg = (60.0f + t0) * multiScale;
	// if(other.health)
	if (E(G->other)->health != 0.0f)
	{
		// if(VR_IsShambler(other))
		t0 = qc::VR_IsShambler(G->other) != 0.0f;
		if (QI(t0))
		{
			// damg = damg * 0.5;    // mostly immune
			damg = damg * 0.5f;
		}
		// if(other.classname == "monster_dragon")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53660, "monster_dragon")))
		{
			// damg = damg * 0.5;    // mostly immune
			damg = damg * 0.5f;
		}
		// T_Damage(other, self, self.owner, damg);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), damg);
	}
	// T_RadiusDamage(self, self.owner, 75 * multiScale, other);
	qc::T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), 75.0f * multiScale, G->other);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E(G->self)->origin;
	v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
	QSETV3(G->self, fld::origin, 385343, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:224
void MultiRocketTouch ()
{
	QCPP_ENTERF(7711, 3);
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;        // don't explode on owner
		QCPP_LEAVE(); return;
	}
	// if(other.owner == self.owner)
	if (E(G->other)->owner == E(G->self)->owner)
	{
		// return;        // don't explode on owner
		QCPP_LEAVE(); return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// MultiRocketExplode();
	qc::MultiRocketExplode();
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:243
void HomingMissileThink ()
{
	QCPP_ENTERF(7712, 4);
	glm::vec3 dir;
	// if(self.enemy.health < 1)
	if (E(E(G->self)->enemy)->health < 1.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// dir = normalize(VR_AI_HomePoint(self.enemy.origin) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_HomePoint(E(E(G->self)->enemy)->origin));
	dir = qbi::normalize(QV(OFS_RETURN) - E(G->self)->origin);
	// self.velocity = dir * 1000;
	QSETV3(G->self, fld::velocity, 385392, dir * 1000.0f);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 385395, G->time + 0.100000001f);
	// self.think = HomingMissileThink;
	QSETI(G->self, fld::think, 385397, G->HomingMissileThink);
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:260
void HomingMissileAcquire ()
{
	QCPP_ENTERF(7713, 3);
	glm::vec3 oldVelocity, aimangle;
	// if(self.delay < time)
	if (E(G->self)->delay < G->time)
	{
		// MultiRocketExplode();
		qc::MultiRocketExplode();
		// return;
		QCPP_LEAVE(); return;
	}
	// oldVelocity = self.velocity;
	oldVelocity = E(G->self)->velocity;
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// self.velocity = aim(self, 1000);
	QSETV(OFS_RETURN, qc::aim(G->self, 1000.0f));
	QSETV3(G->self, fld::velocity, 385411, QV(OFS_RETURN));
	// self.velocity = self.velocity * 1000;
	QSETV3(G->self, fld::velocity, 385415, E(G->self)->velocity * 1000.0f);
	// aimangle = self.origin + self.velocity;
	aimangle = E(G->self)->origin + E(G->self)->velocity;
	// traceline(self.origin, aimangle, FALSE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin, aimangle, G->cVR_OffHand, G->self);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// if(trace_ent.flags & FL_MONSTER)
		if ((float)((int)E(G->trace_ent)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// self.enemy = trace_ent;
			QSETI(G->self, fld::enemy, 385431, G->trace_ent);
			// HomingMissileThink();
			qc::HomingMissileThink();
			// return;
			QCPP_LEAVE(); return;
		}
		// self.velocity = oldVelocity;
	}
	QSETV3(G->self, fld::velocity, 385435, oldVelocity);
	// self.v_angle = vectoangles (self.velocity);
	QBUILTIN(qb::vectoangles, E(G->self)->velocity);
	QSETV3(G->self, fld::v_angle, 385439, QV(OFS_RETURN));
	// self.angles = self.v_angle;
	QSETV3(G->self, fld::angles, 385442, E(G->self)->v_angle);
	// self.think = HomingMissileAcquire;
	QSETI(G->self, fld::think, 385444, G->HomingMissileAcquire);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 385447, G->time + 0.200000003f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:295
void MultiRocketLaunch (float xHand, float offset, float frameNum)
{
	QCPP_ENTERF(7714, 1);
	int missile;
	glm::vec3 aimangle, v3;
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	QSETI(missile, fld::owner, 385452, G->self);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	QSETF(missile, fld::movetype, 385454, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	QSETF(missile, fld::solid, 385456, G->VR_ATT_DAGGER_);
	// missile.classname = "MultiRocket";
	QSETI(missile, fld::classname, 385458, QSTR(55216, "MultiRocket"));
	// missile.delay = time + 4;
	QSETF(missile, fld::delay, 385461, G->time + 4.0f);
	// missile.frame = frameNum;
	QSETF(missile, fld::frame, 385463, frameNum);
	// missile.touch = MultiRocketTouch;
	QSETI(missile, fld::touch, 385465, G->MultiRocketTouch);
	// missile.effects = missile.effects | EF_MINIROCKET;
	QSETF(missile, fld::effects, 385469, (float)((int)E(missile)->effects | (int)G->FL_MONSTER_));
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// setmodel(missile, "progs/rockup_d.mdl");
		QBUILTIN(qb::setmodel, missile, QSTR(53428, "progs/rockup_d.mdl"));
		// else
		// setmodel(missile, "progs/rockup.mdl");
	}
	else
	{
		QBUILTIN(qb::setmodel, missile, QSTR(53427, "progs/rockup.mdl"));
		// setsize(missile, '0 0 0', '0 0 0');
	}
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, VRGetMuzzlePos(xHand));
	QBUILTIN(qb::setorigin, missile, (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand)));
	// VR_ShotLaunched(missile, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched(missile, xHand);
	// if(coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// aimangle = VRGetWeaponFireRot(xHand);
		aimangle = qc::VRGetWeaponFireRot(xHand);
		// aimangle_y = aimangle_y + (offset * 0.66);
		aimangle.y = aimangle.y + (offset * 0.660000026f);
		// makevectors(aimangle);
		QBUILTIN(qb::makevectors, aimangle);
		// missile.velocity = VRGetWeaponFireRotFwd(xHand) * 1000;
		v3 = qc::VRGetWeaponFireRotFwd(xHand) * 1000.0f;
		QSETV3(missile, fld::velocity, 385511, v3);
		// missile.velocity += vrProjectileVelocity(xHand, VR_PROJK_ROCKET);
		QSETV(OFS_RETURN, qc::vrProjectileVelocity(xHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
		QSETV3(missile, fld::velocity, 385518, E(missile)->velocity + QV(OFS_RETURN));
		// missile.angles = vectoangles(missile.velocity);
		QBUILTIN(qb::vectoangles, E(missile)->velocity);
		QSETV3(missile, fld::angles, 385522, QV(OFS_RETURN));
		// missile.think = MultiRocketExplode;
		QSETI(missile, fld::think, 385524, G->MultiRocketExplode);
		// missile.nextthink = time + 4;
		QSETF(missile, fld::nextthink, 385527, G->time + 4.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// makevectors(VRGetWeaponFireRot(xHand));
	QBUILTIN(qb::makevectors, qc::VRGetWeaponFireRot(xHand));
	// missile.velocity = v_forward * 1000 - v_right*offset*8;
	QSETV3(missile, fld::velocity, 385538, (G->v_forward * 1000.0f) - ((G->v_right * offset) * 8.0f));
	// missile.velocity += vrProjectileVelocity(xHand, VR_PROJK_ROCKET);
	QSETV(OFS_RETURN, qc::vrProjectileVelocity(xHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
	QSETV3(missile, fld::velocity, 385545, E(missile)->velocity + QV(OFS_RETURN));
	// missile.angles = vectoangles(missile.velocity);
	QBUILTIN(qb::vectoangles, E(missile)->velocity);
	QSETV3(missile, fld::angles, 385549, QV(OFS_RETURN));
	// missile.v_angle = self.v_angle;
	QSETV3(missile, fld::v_angle, 385552, E(G->self)->v_angle);
	// aimangle = missile.origin + missile.velocity;
	aimangle = E(missile)->origin + E(missile)->velocity;
	// traceline(missile.origin, aimangle, FALSE, self);
	QBUILTIN(qb::traceline, E(missile)->origin, aimangle, G->cVR_OffHand, G->self);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// if(trace_ent.flags & FL_MONSTER)
		if ((float)((int)E(G->trace_ent)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// missile.enemy = trace_ent;
			QSETI(missile, fld::enemy, 385568, G->trace_ent);
			// missile.think = HomingMissileThink;
			QSETI(missile, fld::think, 385570, G->HomingMissileThink);
			// return;
			QCPP_LEAVE(); return;
		}
		// missile.think = HomingMissileAcquire;
	}
	QSETI(missile, fld::think, 385573, G->HomingMissileAcquire);
	// missile.nextthink = time + 0.1;
	QSETF(missile, fld::nextthink, 385576, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:365
void W_FireMultiRocket (float xHand)
{
	QCPP_ENTERF(7715, 4);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_MULTI_ROCKETS, 1);
	qc::delAmmoOrClipAndUpdateCounter(xHand, G->QVR_HS_RIGHT_HIP_HOLSTER_, 1.0f);
	// sound(self, VRGetGunChannel(xHand), "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound(G->self, (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(56737, "weapons/sgun1.wav"), 1.0f, G->TRUE_);
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 385593, -2.0f);
	// MultiRocketLaunch(xHand, -10, 2);
	qc::MultiRocketLaunch(xHand, -10.0f, 2.0f);
	// MultiRocketLaunch(xHand, -5, 3);
	qc::MultiRocketLaunch(xHand, -5.0f, 3.0f);
	// MultiRocketLaunch(xHand, 5, 0);
	qc::MultiRocketLaunch(xHand, 5.0f, 0.0f);
	// MultiRocketLaunch(xHand, 10, 1);
	qc::MultiRocketLaunch(xHand, 10.0f, 1.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired(xHand);
	// VRGunHaptic(xHand, 0.5, 75, 1.0);
	qc::VRGunHaptic(xHand, 0.5f, 75.0f, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:385
void PlasmaDamage (glm::vec3 p1, glm::vec3 p2, int from, float damage)
{
	QCPP_ENTERF(7716, 3);
	float t3;
	int e1, e2;
	glm::vec3 f;
	// f = p2 - p1;
	f = p2 - p1;
	// normalize(f);
	qbi::normalize(f);
	// f_x = 0 - f_y;
	f.x = 0.0f - f.y;
	// f_y = f_x;
	f.y = f.x;
	// f_z = 0;
	f.z = 0.0f;
	// f = f*16;
	f = f * 16.0f;
	// e1 = e2 = world;
	e2 = G->world;
	e1 = G->world;
	// traceline(p1, p2, MOVE_HITMODEL, self); // VR: monsters' models (precise hits)
	QBUILTIN(qb::traceline, p1, p2, G->FL_ONGROUND_, G->self);
	// if(trace_ent.takedamage)
	if (E(G->trace_ent)->takedamage != 0.0f)
	{
		// SpawnBloodSplash (trace_endpos, damage*5);
		qc::SpawnBloodSplash(G->trace_endpos, damage * 5.0f);
		// T_Damage(trace_ent, from, from.owner, damage);
		qc::T_Damage(G->trace_ent, from, QI(QF(E(from)->owner)), damage);
		// if(self.classname == "player")
		if (QCPP_SEQ(E(G->self)->classname, QSTR(53483, "player")))
		{
			// if(other.classname == "player")
			if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
			{
				// trace_ent.velocity_z = trace_ent.velocity_z + 400;
				QSETF(G->trace_ent, fld::velocity_z, 385653, E(G->trace_ent)->velocity.z + 400.0f);
			}
			// e1 = trace_ent;
		}
	}
	e1 = G->trace_ent;
	// traceline(p1 + f, p2 + f, MOVE_HITMODEL, self);
	QBUILTIN(qb::traceline, p1 + f, p2 + f, G->FL_ONGROUND_, G->self);
	// if(trace_ent != e1 && trace_ent.takedamage)
	if ((G->trace_ent != e1) && E(G->trace_ent)->takedamage)
	{
		// SpawnBloodSplash (trace_endpos, damage*5);
		qc::SpawnBloodSplash(G->trace_endpos, damage * 5.0f);
		// T_Damage(trace_ent, from, from.owner, damage);
		qc::T_Damage(G->trace_ent, from, QI(QF(E(from)->owner)), damage);
	}
	// e2 = trace_ent;
	e2 = G->trace_ent;
	// traceline(p1 - f, p2 - f, MOVE_HITMODEL, self);
	QBUILTIN(qb::traceline, p1 - f, p2 - f, G->FL_ONGROUND_, G->self);
	// if(trace_ent != e1 && trace_ent != e2 && trace_ent.takedamage)
	t3 = (G->trace_ent != e1) && (G->trace_ent != e2);
	if (t3 && E(G->trace_ent)->takedamage)
	{
		// SpawnBloodSplash (trace_endpos, damage*5);
		qc::SpawnBloodSplash(G->trace_endpos, damage * 5.0f);
		// T_Damage(trace_ent, from, from.owner, damage);
		qc::T_Damage(G->trace_ent, from, QI(QF(E(from)->owner)), damage);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:430
void PlasmaDischarge (int current, float doDamage)
{
	QCPP_ENTERF(7717, 3);
	float t0;
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity(MSG_BROADCAST, current);
	qc::WriteEntity(G->cVR_OffHand, current);
	// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteVec3(MSG_BROADCAST, current.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(current)->origin);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// sound(self, CHAN_VOICE, "weapons/lhit.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(57012, "weapons/lhit.wav"), 1.0f, G->TRUE_);
	// if(doDamage == 1)
	if (doDamage == 1.0f)
	{
		// PlasmaDamage(self.origin, current.origin, self, 50 * VR_WpnDmgScale(self.owner, cvarh_vr_dmg_plasma, 80));
		t0 = 50.0f * qc::VR_WpnDmgScale(QI(QF(E(G->self)->owner)), G->cvarh_vr_dmg_plasma, 80.0f);
		qc::PlasmaDamage(E(G->self)->origin, E(current)->origin, G->self, t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:444
void PlasmaGroundOut ()
{
	QCPP_ENTERF(7718, 4);
	float monstersHit, t0, t1;
	int current, start;
	// monstersHit = 0;
	monstersHit = 0.0f;
	// current = findradius (self.origin, 420);
	current = QBUILTINI(qb::findradius, E(G->self)->origin, 420.0f);
	// start = current;
	start = current;
	// while(monstersHit < 6)
s385743:
	QCPP_LOOP(2);
	if (monstersHit < 6.0f)
	{
		// if(current.flags & FL_MONSTER || current.classname == "player")
		t0 = (float)((int)E(current)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			t1 = QCPP_SEQ(E(current)->classname, QSTR(53483, "player"));
		}
		if (t0 || t1)
		{
			// if(current != self.owner)
			if (current != E(G->self)->owner)
			{
				// traceline(self.origin, current.origin, TRUE, world);
				QBUILTIN(qb::traceline, E(G->self)->origin, E(current)->origin, G->TRUE_, G->world);
				// if(trace_fraction == 1)
				if (G->trace_fraction == 1.0f)
				{
					// monstersHit = monstersHit + 1;
					monstersHit = monstersHit + 1.0f;
					// PlasmaDischarge (current, 1);
					qc::PlasmaDischarge(current, 1.0f);
					// LightningParticles(self.origin, trace_endpos);
					qc::LightningParticles(E(G->self)->origin, G->trace_endpos);
					// LightningParticles(self.origin, trace_endpos);
					qc::LightningParticles(E(G->self)->origin, G->trace_endpos);
					// LightningParticles(self.origin, trace_endpos);
					qc::LightningParticles(E(G->self)->origin, G->trace_endpos);
				}
				// current = current.chain;
			}
		}
		current = E(current)->chain;
		// if(start == current || !current)
		if (!((start == current) || QCPP_ENOT(current))) goto s385743;
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:476
void PlasmaTouch ()
{
	QCPP_ENTERF(7719, 3);
	float damg, plasmaScale;
	int t0;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;        // don't explode on owner
		QCPP_LEAVE(); return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// float plasmaScale = VR_WpnDmgScale(self.owner, cvarh_vr_dmg_plasma, 80); // (Weapon Damage)
	plasmaScale = qc::VR_WpnDmgScale(QI(QF(E(G->self)->owner)), G->cvarh_vr_dmg_plasma, 80.0f);
	// damg = (80 + random()*20) * plasmaScale;
	t0 = QI(qbi::random() * 20.0f);
	damg = (80.0f + QF(t0)) * plasmaScale;
	// sound(self, CHAN_WEAPON, "plasma/explode.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(61179, "plasma/explode.wav"), 1.0f, G->TRUE_);
	// VR_Proj_Begin(QVR_PROJ_BLAST, damg); // VR: every projectile's hit (weapons.qc: its blast pops and pushes)
	qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, damg);
	// if(other.health)
	if (E(G->other)->health != 0.0f)
	{
		// if(VR_IsShambler(other))
		t0 = QI(qc::VR_IsShambler(G->other) != 0.0f);
		if (t0)
		{
			// damg = damg * 0.5;    // mostly immune
			damg = damg * 0.5f;
		}
		// T_Damage(other, self, self.owner, damg);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), damg);
	}
	// VR_Proj_End();
	qc::VR_Proj_End();
	// T_RadiusDamage(self, self.owner, 70 * plasmaScale, other);
	qc::T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), 70.0f * plasmaScale, G->other);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// WriteByte(MSG_BROADCAST, 244);
	qc::WriteByte(G->cVR_OffHand, 244.0f);
	// WriteByte(MSG_BROADCAST, 3);
	qc::WriteByte(G->cVR_OffHand, 3.0f);
	// PlasmaGroundOut();
	qc::PlasmaGroundOut();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:517
void PlasmaThink ()
{
	QCPP_ENTERF(7720, 8);
	// self.nextthink = time + 0.01;
	QSETF(G->self, fld::nextthink, 385853, G->time + 0.00999999978f);
	// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_LIGHTNING, 25);
	QBUILTIN(qb::particle2, E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 25.0f);
	// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 3);
	QBUILTIN(qb::particle2, E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), G->AID_LAVA_NAILS_, 3.0f);
	// if(time >= self.lip)
	if (G->time >= E(G->self)->lip)
	{
		// SUB_Remove();
		qc::SUB_Remove();
	}
	// }
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:530
void PlasmaLaunch ()
{
	QCPP_ENTERF(7721, 2);
	// self.velocity = normalize(self.velocity);
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->velocity));
	QSETV3(G->self, fld::velocity, 385872, QV(OFS_RETURN));
	// self.velocity = self.velocity * 1250;
	QSETV3(G->self, fld::velocity, 385876, E(G->self)->velocity * 1250.0f);
	// self.lip = time + 5; // deletion time
	QSETF(G->self, fld::lip, 385879, G->time + 5.0f);
	// self.think = PlasmaThink;
	QSETI(G->self, fld::think, 385881, G->PlasmaThink);
	// self.nextthink = time + 0.01;
	QSETF(G->self, fld::nextthink, 385884, G->time + 0.00999999978f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_mult_wpn.qc:541
int launch_plasma (glm::vec3 org, glm::vec3 dir)
{
	QCPP_ENTERF(7722, 1);
	int missile;
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	QSETI(missile, fld::owner, 385889, G->self);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	QSETF(missile, fld::movetype, 385891, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	QSETF(missile, fld::solid, 385893, G->VR_ATT_DAGGER_);
	// missile.classname = "plasma";
	QSETI(missile, fld::classname, 385895, QSTR(53560, "plasma"));
	// missile.velocity = dir * 0.01;
	QSETV3(missile, fld::velocity, 385898, dir * 0.00999999978f);
	// missile.avelocity = '300 300 300';
	QSETV3(missile, fld::avelocity, 385900, glm::vec3(300.0f, 300.0f, 300.0f));
	// missile.angles = vectoangles(missile.velocity);
	QBUILTIN(qb::vectoangles, E(missile)->velocity);
	QSETV3(missile, fld::angles, 385904, QV(OFS_RETURN));
	// missile.touch = PlasmaTouch;
	QSETI(missile, fld::touch, 385906, G->PlasmaTouch);
	// setmodel(missile, "progs/plasma.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(53429, "progs/plasma.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, org);
	QBUILTIN(qb::setorigin, missile, org);
	// sound(missile, CHAN_WEAPON, "plasma/flight.wav", 1, ATTN_NORM);
	qc::sound(missile, G->TRUE_, QSTR(61180, "plasma/flight.wav"), 1.0f, G->TRUE_);
	// missile.effects = EF_BRIGHTLIGHT;
	QSETF(missile, fld::effects, 385924, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// missile.think = PlasmaLaunch;
	QSETI(missile, fld::think, 385926, G->PlasmaLaunch);
	// missile.nextthink = time + 0.1;
	QSETF(missile, fld::nextthink, 385929, G->time + 0.100000001f);
	// particle2(missile.origin, '0 0 0', QVR_PARTICLE_PRESET_LIGHTNING, 25);
	QBUILTIN(qb::particle2, E(missile)->origin, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 25.0f);
	// particle2(missile.origin, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 3);
	QBUILTIN(qb::particle2, E(missile)->origin, glm::vec3(0.0f, 0.0f, 0.0f), G->AID_LAVA_NAILS_, 3.0f);
	// return missile;
	return QRET(missile);
}

// rogue_mult_wpn.qc:575
void W_FirePlasma (float xHand)
{
	QCPP_ENTERF(7723, 2);
	float cells, t0;
	glm::vec3 dir;
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip(xHand) < 1.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.waterlevel > 1)
	if (E(G->self)->waterlevel > 1.0f)
	{
		// cells = self.ammo_plasma;
		cells = E(G->self)->ammo_plasma;
		// self.ammo_plasma = 0;
		QSETF(G->self, fld::ammo_plasma, 385951, 0.0f);
		// discharged = 1;
		G->discharged = 1.0f;
		// VR_DamageCredit_FromHand(self, self, xHand); // (the discharge's inflictor: the player)
		qc::VR_DamageCredit_FromHand(G->self, G->self, xHand);
		// T_RadiusDamage(self, self, 35*cells, world);
		qc::T_RadiusDamage(G->self, G->self, 35.0f * cells, G->world);
		// discharged = 0;
		G->discharged = 0.0f;
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo();
		// return;
		QCPP_LEAVE(); return;
	}
	// delAmmoOrClipAndUpdateCounter(xHand, AID_PLASMA, 1);
	qc::delAmmoOrClipAndUpdateCounter(xHand, G->AID_PLASMA_, 1.0f);
	// sound(self, VRGetGunChannel(xHand), "plasma/fire.wav", 0.5, ATTN_NORM);
	qc::sound(G->self, (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(61181, "plasma/fire.wav"), 0.5f, G->TRUE_);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired(xHand);
	// VRGunHaptic(xHand, 0.5, 75, 1.0);
	qc::VRGunHaptic(xHand, 0.5f, 75.0f, 1.0f);
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 385988, -2.0f);
	// makevectors(VRGetWeaponFireRot(xHand));
	QBUILTIN(qb::makevectors, qc::VRGetWeaponFireRot(xHand));
	// dir = v_forward;
	dir = G->v_forward;
	// VR_ShotLaunched(launch_plasma(VRGetMuzzlePos(xHand), dir), xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched(QI(QF(qc::launch_plasma((E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand)), dir))), xHand);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MiniGrenadeExplode ()
{
	float *const qg = qcvm->globals;
	qc::MiniGrenadeExplode ();
	QCPP_DONEG();
}
void MiniGrenadeLaunch ()
{
	float *const qg = qcvm->globals;
	qc::MiniGrenadeLaunch (F(OFS_PARM0));
	QCPP_DONEG();
}
void MultiGrenadeExplode ()
{
	float *const qg = qcvm->globals;
	qc::MultiGrenadeExplode ();
	QCPP_DONEG();
}
void MultiGrenadeTouch ()
{
	float *const qg = qcvm->globals;
	qc::MultiGrenadeTouch ();
	QCPP_DONEG();
}
void W_FireMultiGrenade ()
{
	float *const qg = qcvm->globals;
	qc::W_FireMultiGrenade (F(OFS_PARM0));
	QCPP_DONEG();
}
void MultiRocketExplode ()
{
	float *const qg = qcvm->globals;
	qc::MultiRocketExplode ();
	QCPP_DONEG();
}
void MultiRocketTouch ()
{
	float *const qg = qcvm->globals;
	qc::MultiRocketTouch ();
	QCPP_DONEG();
}
void HomingMissileThink ()
{
	float *const qg = qcvm->globals;
	qc::HomingMissileThink ();
	QCPP_DONEG();
}
void HomingMissileAcquire ()
{
	float *const qg = qcvm->globals;
	qc::HomingMissileAcquire ();
	QCPP_DONEG();
}
void MultiRocketLaunch ()
{
	float *const qg = qcvm->globals;
	qc::MultiRocketLaunch (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void W_FireMultiRocket ()
{
	float *const qg = qcvm->globals;
	qc::W_FireMultiRocket (F(OFS_PARM0));
	QCPP_DONEG();
}
void PlasmaDamage ()
{
	float *const qg = qcvm->globals;
	qc::PlasmaDamage (QV(OFS_PARM0), QV(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void PlasmaDischarge ()
{
	float *const qg = qcvm->globals;
	qc::PlasmaDischarge (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void PlasmaGroundOut ()
{
	float *const qg = qcvm->globals;
	qc::PlasmaGroundOut ();
	QCPP_DONEG();
}
void PlasmaTouch ()
{
	float *const qg = qcvm->globals;
	qc::PlasmaTouch ();
	QCPP_DONEG();
}
void PlasmaThink ()
{
	float *const qg = qcvm->globals;
	qc::PlasmaThink ();
	QCPP_DONEG();
}
void PlasmaLaunch ()
{
	float *const qg = qcvm->globals;
	qc::PlasmaLaunch ();
	QCPP_DONEG();
}
void launch_plasma ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::launch_plasma (QV(OFS_PARM0), QV(OFS_PARM1));
}
void W_FirePlasma ()
{
	float *const qg = qcvm->globals;
	qc::W_FirePlasma (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
