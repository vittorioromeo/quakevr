// rogue_mult_wpn.cpp -- the game code of QuakeC's rogue_mult_wpn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_mg3_supershambler.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "vr_gibblast.h"
#include "gview/rogue_mult_wpn.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int v_angle = 70;
constexpr int v_angle_y = 71;
constexpr int velocity = 16;
constexpr int punchangle_x = 25;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MiniGrenadeExplode = 7705;
constexpr int MiniGrenadeLaunch = 7706;
constexpr int MultiGrenadeExplode = 7707;
constexpr int MultiGrenadeTouch = 7708;
constexpr int W_FireMultiGrenade = 7709;
constexpr int MultiRocketExplode = 7710;
constexpr int MultiRocketTouch = 7711;
constexpr int HomingMissileThink = 7712;
constexpr int HomingMissileAcquire = 7713;
constexpr int MultiRocketLaunch = 7714;
constexpr int W_FireMultiRocket = 7715;
constexpr int PlasmaDamage = 7716;
constexpr int PlasmaDischarge = 7717;
constexpr int PlasmaGroundOut = 7718;
constexpr int PlasmaTouch = 7719;
constexpr int PlasmaThink = 7720;
constexpr int PlasmaLaunch = 7721;
constexpr int launch_plasma = 7722;
constexpr int W_FirePlasma = 7723;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm minigrenade {55217}; // "MiniGrenade"
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm multigrenade {54666}; // "MultiGrenade"
constexpr game::StrImm multirocket {55216}; // "MultiRocket"
constexpr game::StrImm plasma {53560}; // "plasma"
constexpr game::StrImm plasma_explode_wav {61179}; // "plasma/explode.wav"
constexpr game::StrImm plasma_fire_wav {61181}; // "plasma/fire.wav"
constexpr game::StrImm plasma_flight_wav {61180}; // "plasma/flight.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_mervup_mdl {54215}; // "progs/mervup.mdl"
constexpr game::StrImm progs_plasma_mdl {53429}; // "progs/plasma.mdl"
constexpr game::StrImm progs_rockup_d_mdl {53428}; // "progs/rockup_d.mdl"
constexpr game::StrImm progs_rockup_mdl {53427}; // "progs/rockup.mdl"
constexpr game::StrImm weapons_bounce_wav {54643}; // "weapons/bounce.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_mult_wpn.qc:10
void MiniGrenadeExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MiniGrenadeExplode);
	// if(self.owner.classname == "player")
	if (QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::player))
	{
		// T_RadiusDamage(self, self.owner, VR_WpnDmg(self.owner, cvarh_vr_dmg_multi_grenade, 90), world); // (Weapon Damage)
		F (OFS_RETURN) = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_multi_grenade, 90.0f);
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), F (OFS_RETURN), G->world);
		// else
		// T_RadiusDamage(self, self.owner, 60, world);
	}
	else
	{
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 60.0f, G->world);
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// WriteByte(MSG_BROADCAST, 230);
	qc::WriteByte (to::everyoneLossy (), 230.0f);
	// WriteByte(MSG_BROADCAST, 5);
	qc::WriteByte (to::everyoneLossy (), 5.0f);
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// };
}

// rogue_mult_wpn.qc:30
void MiniGrenadeLaunch (Ent self, float offsetAngle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MiniGrenadeLaunch);
	int missile, t1, t2;
	glm::vec3 v0;
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self.owner;
	Ent (missile).set (&qfields::owner, self->owner);
	// VR_DamageCredit_Inherit(missile, self); // (a bomblet's credit: its multi grenade's)
	qc::VR_DamageCredit_Inherit (Ent (missile), self);
	// missile.movetype = MOVETYPE_BOUNCE;
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	// missile.classname = "MiniGrenade";
	Ent (missile).set (&qfields::classname, qstr::minigrenade);
	// missile.v_angle = self.v_angle;
	Ent (missile).set (&qfields::v_angle, self->v_angle);
	// missile.v_angle_y = missile.v_angle_y + offsetAngle;
	QSETF (missile, fld::v_angle_y, 385062, E (missile)->v_angle.y + offsetAngle);
	// makevectors(missile.v_angle);
	bi::makevectors (E (missile)->v_angle);
	// missile.velocity = v_forward*100 + v_up*400;
	Ent (missile).set (&qfields::velocity, (G->v_forward * 100.0f) + (G->v_up * 400.0f));
	// tempRand = (crandom()*60) - 30;
	t1 = QI (qc::crandom () * 60.0f);
	// missile.velocity += tempRand * v_forward;
	v0 = E (missile)->velocity + ((QF (t1) - 30.0f) * G->v_forward);
	Ent (missile).set (&qfields::velocity, v0);
	// tempRand = (crandom()*40) - 20;
	t1 = QI (qc::crandom () * 40.0f);
	// missile.velocity += tempRand * v_right;
	v0 = E (missile)->velocity + ((QF (t1) - 20.0f) * G->v_right);
	Ent (missile).set (&qfields::velocity, v0);
	// tempRand = (crandom()*60) - 30;
	t1 = QI (qc::crandom () * 60.0f);
	// missile.velocity += tempRand * v_up;
	v0 = E (missile)->velocity + ((QF (t1) - 30.0f) * G->v_up);
	Ent (missile).set (&qfields::velocity, v0);
	// missile.avelocity = '300 300 300';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.touch = MultiGrenadeTouch;
	Ent (missile).set (&qfields::touch, G->MultiGrenadeTouch);
	// setmodel(missile, "progs/mervup.mdl");
	bi::setmodel (Ent (missile), qstr::progs_mervup_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin);
	bi::setorigin (Ent (missile), self->origin);
	// missile.nextthink = time + 1 + (crandom() * 0.5);
	t1 = QI (G->time + 1.0f);
	t2 = QI (qc::crandom () * 0.5f);
	t1 = QI (QF (t1) + QF (t2));
	Ent (missile).set (&qfields::nextthink, QF (t1));
	// missile.think = MiniGrenadeExplode;
	Ent (missile).set (&qfields::think, G->MiniGrenadeExplode);
	// };
}

// rogue_mult_wpn.qc:68
void MultiGrenadeExplode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MultiGrenadeExplode);
	// MiniGrenadeLaunch(0);
	qc::MiniGrenadeLaunch (self, 0.0f);
	// MiniGrenadeLaunch(72);
	qc::MiniGrenadeLaunch (self, 72.0f);
	// MiniGrenadeLaunch(144);
	qc::MiniGrenadeLaunch (self, 144.0f);
	// MiniGrenadeLaunch(216);
	qc::MiniGrenadeLaunch (self, 216.0f);
	// MiniGrenadeLaunch(288);
	qc::MiniGrenadeLaunch (self, 288.0f);
	// remove(self);
	bi::remove (self);
	// };
}

// rogue_mult_wpn.qc:79
void MultiGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MultiGrenadeTouch);
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;
		return;
	}
	// if(other.takedamage == DAMAGE_AIM)
	if (E (G->other)->takedamage == qk::DAMAGE_AIM)
	{
		// if(self.classname == "MiniGrenade")
		if (QCPP_SEQ (E (G->self)->classname, qstr::minigrenade))
		{
			// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
			qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
			// MiniGrenadeExplode();
			const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
			qc::MiniGrenadeExplode ();
			// return;
			return;
		}
		// if(self.owner.classname == "player")
		if (QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::player))
		{
			// GrenadeExplode();
			const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
			qc::GrenadeExplode ();
			// return;
			return;
		}
		// MiniGrenadeExplode();
		qc::MiniGrenadeExplode ();
		// return;
		return;
	}
	// sound(self, CHAN_WEAPON, "weapons/bounce.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_bounce_wav, 1.0f, qk::ATTN_NORM);
	// if(self.velocity == '0 0 0')
	if (qveq (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// rogue_mult_wpn.qc:118
void W_FireMultiGrenade (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireMultiGrenade);
	int missile;
	glm::vec3 v0, v1;
	// delAmmoOrClipAndUpdateCounter(xHand, AID_MULTI_ROCKETS, 1);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_MULTI_ROCKETS, 1.0f);
	// sound(self, VRGetGunChannel(xHand), "weapons/grenade.wav", 1, ATTN_NORM);
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_grenade_wav,
	           1.0f,
	           qk::ATTN_NORM);
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 385184, -2.0f);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// missile.movetype = MOVETYPE_BOUNCE;
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	// missile.classname = "MultiGrenade";
	Ent (missile).set (&qfields::classname, qstr::multigrenade);
	// tmpAngles = VRGetWeaponFireRot(xHand);
	v0 = qc::VRGetWeaponFireRot (self, xHand);
	// makevectors(tmpAngles);
	bi::makevectors (v0);
	// if(VRHandsTracked(self))
	if (!((!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)) != 0.0f))
	{
		// if(tmpAngles_x)
		if (v0.x != 0.0f)
		{
			// missile.velocity = v_forward*600 + crandom()*v_right*10 + crandom()*v_up*10;
			v1 = G->v_forward * 600.0f;
			F (OFS_RETURN) = qc::crandom ();
			v1 = v1 + ((F (OFS_RETURN) * G->v_right) * 10.0f);
			F (OFS_RETURN) = qc::crandom ();
			Ent (missile).set (&qfields::velocity, v1 + ((F (OFS_RETURN) * G->v_up) * 10.0f));
			// else
			// missile.velocity = v_forward * 600;
		}
		else
		{
			Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
			// missile.velocity += vrProjectileVelocity(xHand, VR_PROJK_LOBBED);
		}
		QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_LOBBED));
		Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
		// else
		// if(tmpAngles_x)
	}
	else if (v0.x != 0.0f)
	{
		// missile.velocity = v_forward*600 + v_up * 200 + crandom()*v_right*10 + crandom()*v_up*10;
		v1 = (G->v_forward * 600.0f) + (G->v_up * 200.0f);
		F (OFS_RETURN) = qc::crandom ();
		v1 = v1 + ((F (OFS_RETURN) * G->v_right) * 10.0f);
		F (OFS_RETURN) = qc::crandom ();
		Ent (missile).set (&qfields::velocity, v1 + ((F (OFS_RETURN) * G->v_up) * 10.0f));
		// else
		// missile.velocity = v_forward * 600;
	}
	else
	{
		Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
		// missile.velocity_z = 200;
		QSETF (missile, fld::velocity_z, 385250, 200.0f);
		// missile.avelocity = '300 300 300';
	}
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.touch = MultiGrenadeTouch;
	Ent (missile).set (&qfields::touch, G->MultiGrenadeTouch);
	// missile.nextthink = time + 1;
	Ent (missile).set (&qfields::nextthink, G->time + 1.0f);
	// missile.think = MultiGrenadeExplode;
	Ent (missile).set (&qfields::think, G->MultiGrenadeExplode);
	// setmodel(missile, "progs/mervup.mdl");
	bi::setmodel (Ent (missile), qstr::progs_mervup_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, VRGetMuzzlePos(xHand));
	bi::setorigin (Ent (missile),
	               (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)));
	// VR_ShotLaunched(missile, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (missile), xHand);
	// VR_GrenShot_Make(missile); // QVR: a shot sets it off (vr_grenade_shoot; vr_grenade.qc)
	qc::VR_GrenShot_Make (Ent (missile));
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.4, 75, 1.0);
	qc::VRGunHaptic (self, xHand, 0.400000006f, 75.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 2);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               2.0f);
	// };
}

// rogue_mult_wpn.qc:188
void MultiRocketExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MultiRocketExplode);
	float damg, multiScale, t0;
	glm::vec3 v0, v1;
	// float multiScale = VR_WpnDmgScale(self.owner, cvarh_vr_dmg_multi_rocket, 60); // (Weapon Damage)
	multiScale = qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_multi_rocket, 60.0f);
	// damg = (60 + random()*15) * multiScale;
	t0 = qbi::random () * 15.0f;
	damg = (60.0f + t0) * multiScale;
	// if(other.health)
	if (E (G->other)->health != 0.0f)
	{
		// if(VR_IsShambler(other))
		t0 = qc::VR_IsShambler (G->other) != 0.0f;
		if (QI (t0))
		{
			// damg = damg * 0.5;    // mostly immune
			damg = damg * 0.5f;
		}
		// if(other.classname == "monster_dragon")
		if (QCPP_SEQ (E (G->other)->classname, qstr::monster_dragon))
		{
			// damg = damg * 0.5;    // mostly immune
			damg = damg * 0.5f;
		}
		// T_Damage(other, self, self.owner, damg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg);
	}
	// T_RadiusDamage(self, self.owner, 75 * multiScale, other);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 75.0f * multiScale, G->other);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E (G->self)->origin;
	v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// };
}

// rogue_mult_wpn.qc:224
void MultiRocketTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MultiRocketTouch);
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;        // don't explode on owner
		return;
	}
	// if(other.owner == self.owner)
	if (E (G->other)->owner == E (G->self)->owner)
	{
		// return;        // don't explode on owner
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
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// MultiRocketExplode();
	qc::MultiRocketExplode ();
	// };
}

// rogue_mult_wpn.qc:243
void HomingMissileThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HomingMissileThink);
	glm::vec3 dir;
	// if(self.enemy.health < 1)
	if (E (self->enemy)->health < 1.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// dir = normalize(VR_AI_HomePoint(self.enemy.origin) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_HomePoint (self, E (self->enemy)->origin));
	dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// self.velocity = dir * 1000;
	self.set (&qfields::velocity, dir * 1000.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = HomingMissileThink;
	self.set (&qfields::think, G->HomingMissileThink);
	// };
}

// rogue_mult_wpn.qc:260
void HomingMissileAcquire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::HomingMissileAcquire);
	glm::vec3 oldVelocity, aimangle;
	// if(self.delay < time)
	if (E (G->self)->delay < G->time)
	{
		// MultiRocketExplode();
		qc::MultiRocketExplode ();
		// return;
		return;
	}
	// oldVelocity = self.velocity;
	oldVelocity = E (G->self)->velocity;
	// makevectors(self.v_angle);
	bi::makevectors (E (G->self)->v_angle);
	// self.velocity = aim(self, 1000);
	QSETV (OFS_RETURN, qc::aim (G->self, 1000.0f));
	QSETV3 (G->self, fld::velocity, 385411, QV (OFS_RETURN));
	// self.velocity = self.velocity * 1000;
	game::self ().set (&qfields::velocity, E (G->self)->velocity * 1000.0f);
	// aimangle = self.origin + self.velocity;
	aimangle = E (G->self)->origin + E (G->self)->velocity;
	// traceline(self.origin, aimangle, FALSE, self);
	bi::traceline (E (G->self)->origin, aimangle, 0.0f, G->self);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// if(trace_ent.flags & FL_MONSTER)
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			// self.enemy = trace_ent;
			game::self ().set (&qfields::enemy, G->trace_ent);
			// HomingMissileThink();
			qc::HomingMissileThink (game::self ());
			// return;
			return;
		}
		// self.velocity = oldVelocity;
	}
	game::self ().set (&qfields::velocity, oldVelocity);
	// self.v_angle = vectoangles (self.velocity);
	bi::vectoangles (E (G->self)->velocity);
	QSETV3 (G->self, fld::v_angle, 385439, QV (OFS_RETURN));
	// self.angles = self.v_angle;
	game::self ().set (&qfields::angles, E (G->self)->v_angle);
	// self.think = HomingMissileAcquire;
	game::self ().set (&qfields::think, G->HomingMissileAcquire);
	// self.nextthink = time + 0.2;
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
	// };
}

// rogue_mult_wpn.qc:295
void MultiRocketLaunch (Ent self, float xHand, float offset, float frameNum)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MultiRocketLaunch);
	int missile;
	glm::vec3 aimangle, v3;
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	// missile.classname = "MultiRocket";
	Ent (missile).set (&qfields::classname, qstr::multirocket);
	// missile.delay = time + 4;
	Ent (missile).set (&qfields::delay, G->time + 4.0f);
	// missile.frame = frameNum;
	Ent (missile).set (&qfields::frame, frameNum);
	// missile.touch = MultiRocketTouch;
	Ent (missile).set (&qfields::touch, G->MultiRocketTouch);
	// missile.effects = missile.effects | EF_MINIROCKET;
	Ent (missile).set (&qfields::effects, (float)((int)E (missile)->effects | (int)qk::EF_MINIROCKET));
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// setmodel(missile, "progs/rockup_d.mdl");
		bi::setmodel (Ent (missile), qstr::progs_rockup_d_mdl);
		// else
		// setmodel(missile, "progs/rockup.mdl");
	}
	else
	{
		bi::setmodel (Ent (missile), qstr::progs_rockup_mdl);
		// setsize(missile, '0 0 0', '0 0 0');
	}
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, VRGetMuzzlePos(xHand));
	bi::setorigin (Ent (missile),
	               (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)));
	// VR_ShotLaunched(missile, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (missile), xHand);
	// if(coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// aimangle = VRGetWeaponFireRot(xHand);
		aimangle = qc::VRGetWeaponFireRot (self, xHand);
		// aimangle_y = aimangle_y + (offset * 0.66);
		aimangle.y = aimangle.y + (offset * 0.660000026f);
		// makevectors(aimangle);
		bi::makevectors (aimangle);
		// missile.velocity = VRGetWeaponFireRotFwd(xHand) * 1000;
		v3 = qc::VRGetWeaponFireRotFwd (self, xHand) * 1000.0f;
		Ent (missile).set (&qfields::velocity, v3);
		// missile.velocity += vrProjectileVelocity(xHand, VR_PROJK_ROCKET);
		QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
		Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
		// missile.angles = vectoangles(missile.velocity);
		Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
		// missile.think = MultiRocketExplode;
		Ent (missile).set (&qfields::think, G->MultiRocketExplode);
		// missile.nextthink = time + 4;
		Ent (missile).set (&qfields::nextthink, G->time + 4.0f);
		// };
		return;
	}
	// makevectors(VRGetWeaponFireRot(xHand));
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	// missile.velocity = v_forward * 1000 - v_right*offset*8;
	Ent (missile).set (&qfields::velocity, (G->v_forward * 1000.0f) - ((G->v_right * offset) * 8.0f));
	// missile.velocity += vrProjectileVelocity(xHand, VR_PROJK_ROCKET);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
	Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.v_angle = self.v_angle;
	Ent (missile).set (&qfields::v_angle, self->v_angle);
	// aimangle = missile.origin + missile.velocity;
	aimangle = E (missile)->origin + E (missile)->velocity;
	// traceline(missile.origin, aimangle, FALSE, self);
	bi::traceline (E (missile)->origin, aimangle, 0.0f, self);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// if(trace_ent.flags & FL_MONSTER)
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			// missile.enemy = trace_ent;
			Ent (missile).set (&qfields::enemy, G->trace_ent);
			// missile.think = HomingMissileThink;
			Ent (missile).set (&qfields::think, G->HomingMissileThink);
			// return;
			return;
		}
		// missile.think = HomingMissileAcquire;
	}
	Ent (missile).set (&qfields::think, G->HomingMissileAcquire);
	// missile.nextthink = time + 0.1;
	Ent (missile).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_mult_wpn.qc:365
void W_FireMultiRocket (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireMultiRocket);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_MULTI_ROCKETS, 1);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_MULTI_ROCKETS, 1.0f);
	// sound(self, VRGetGunChannel(xHand), "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_sgun1_wav,
	           1.0f,
	           qk::ATTN_NORM);
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 385593, -2.0f);
	// MultiRocketLaunch(xHand, -10, 2);
	qc::MultiRocketLaunch (self, xHand, -10.0f, 2.0f);
	// MultiRocketLaunch(xHand, -5, 3);
	qc::MultiRocketLaunch (self, xHand, -5.0f, 3.0f);
	// MultiRocketLaunch(xHand, 5, 0);
	qc::MultiRocketLaunch (self, xHand, 5.0f, 0.0f);
	// MultiRocketLaunch(xHand, 10, 1);
	qc::MultiRocketLaunch (self, xHand, 10.0f, 1.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.5, 75, 1.0);
	qc::VRGunHaptic (self, xHand, 0.5f, 75.0f, 1.0f);
	// };
}

// rogue_mult_wpn.qc:385
void PlasmaDamage (glm::vec3 p1, glm::vec3 p2, Ent from, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaDamage);
	float t3;
	int e1, e2;
	glm::vec3 f;
	// f = p2 - p1;
	f = p2 - p1;
	// normalize(f);
	qbi::normalize (f);
	// f_x = 0 - f_y;
	f.x = 0.0f - f.y;
	// f_y = f_x;
	f.y = f.x;
	// f_z = 0;
	f.z = 0.0f;
	// f = f*16;
	f = f * 16.0f;
	// e1 = e2 = world;
	e2 = G->world.ofs ();
	e1 = G->world.ofs ();
	// traceline(p1, p2, MOVE_HITMODEL, self); // VR: monsters' models (precise hits)
	bi::traceline (p1, p2, MOVE_HITMODEL, G->self);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// SpawnBloodSplash (trace_endpos, damage*5);
		qc::SpawnBloodSplash (G->trace_endpos, damage * 5.0f);
		// T_Damage(trace_ent, from, from.owner, damage);
		qc::T_Damage (G->trace_ent, from, E (from)->owner, damage);
		// if(self.classname == "player")
		if (QCPP_SEQ (E (G->self)->classname, qstr::player))
		{
			// if(other.classname == "player")
			if (QCPP_SEQ (E (G->other)->classname, qstr::player))
			{
				// trace_ent.velocity_z = trace_ent.velocity_z + 400;
				QSETF (G->trace_ent, fld::velocity_z, 385653, E (G->trace_ent)->velocity.z + 400.0f);
			}
			// e1 = trace_ent;
		}
	}
	e1 = G->trace_ent.ofs ();
	// traceline(p1 + f, p2 + f, MOVE_HITMODEL, self);
	bi::traceline (p1 + f, p2 + f, MOVE_HITMODEL, G->self);
	// if(trace_ent != e1 && trace_ent.takedamage)
	if ((G->trace_ent.ofs () != e1) && E (G->trace_ent)->takedamage)
	{
		// SpawnBloodSplash (trace_endpos, damage*5);
		qc::SpawnBloodSplash (G->trace_endpos, damage * 5.0f);
		// T_Damage(trace_ent, from, from.owner, damage);
		qc::T_Damage (G->trace_ent, from, E (from)->owner, damage);
	}
	// e2 = trace_ent;
	e2 = G->trace_ent.ofs ();
	// traceline(p1 - f, p2 - f, MOVE_HITMODEL, self);
	bi::traceline (p1 - f, p2 - f, MOVE_HITMODEL, G->self);
	// if(trace_ent != e1 && trace_ent != e2 && trace_ent.takedamage)
	t3 = (G->trace_ent.ofs () != e1) && (G->trace_ent.ofs () != e2);
	if (t3 && E (G->trace_ent)->takedamage)
	{
		// SpawnBloodSplash (trace_endpos, damage*5);
		qc::SpawnBloodSplash (G->trace_endpos, damage * 5.0f);
		// T_Damage(trace_ent, from, from.owner, damage);
		qc::T_Damage (G->trace_ent, from, E (from)->owner, damage);
	}
	// };
}

// rogue_mult_wpn.qc:430
void PlasmaDischarge (Ent current, float doDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaDischarge);
	float t0;
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	// WriteEntity(MSG_BROADCAST, current);
	qc::WriteEntity (to::everyoneLossy (), current);
	// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteVec3(MSG_BROADCAST, current.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (current)->origin);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// sound(self, CHAN_VOICE, "weapons/lhit.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
	// if(doDamage == 1)
	if (doDamage == 1.0f)
	{
		// PlasmaDamage(self.origin, current.origin, self, 50 * VR_WpnDmgScale(self.owner, cvarh_vr_dmg_plasma, 80));
		t0 = 50.0f * qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_plasma, 80.0f);
		qc::PlasmaDamage (E (G->self)->origin, E (current)->origin, G->self, t0);
	}
	// };
}

// rogue_mult_wpn.qc:444
void PlasmaGroundOut ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaGroundOut);
	float monstersHit, t0, t1;
	int current;
	// monstersHit = 0;
	monstersHit = 0.0f;
	// current = findradius (self.origin, 420);
	// (listed first: a victim that blows up links .chain anew; one pass, as `start` was never met again)
	RadiusList inRange (E (G->self)->origin, 420.0f);
	current = inRange.next ();
	// while(monstersHit < 6)
s385743:
	frame.loop ();
	if (monstersHit < 6.0f)
	{
		// if(current.flags & FL_MONSTER || current.classname == "player")
		t0 = (float)((int)E (current)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = QCPP_SEQ (E (current)->classname, qstr::player);
		}
		if (t0 || t1)
		{
			// if(current != self.owner)
			if (current != E (G->self)->owner.ofs ())
			{
				// traceline(self.origin, current.origin, TRUE, world);
				bi::traceline (E (G->self)->origin, E (current)->origin, 1.0f, G->world);
				// if(trace_fraction == 1)
				if (G->trace_fraction == 1.0f)
				{
					// monstersHit = monstersHit + 1;
					monstersHit = monstersHit + 1.0f;
					// PlasmaDischarge (current, 1);
					qc::PlasmaDischarge (Ent (current), 1.0f);
					// LightningParticles(self.origin, trace_endpos);
					qc::LightningParticles (E (G->self)->origin, G->trace_endpos);
					// LightningParticles(self.origin, trace_endpos);
					qc::LightningParticles (E (G->self)->origin, G->trace_endpos);
					// LightningParticles(self.origin, trace_endpos);
					qc::LightningParticles (E (G->self)->origin, G->trace_endpos);
				}
				// current = current.chain;
			}
		}
		current = inRange.next ();
		// if(start == current || !current)
		if (!QCPP_ENOT (current))
			goto s385743;
		// return;
		return;
	}
	// };
}

// rogue_mult_wpn.qc:476
void PlasmaTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaTouch);
	float damg, plasmaScale;
	int t0;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;        // don't explode on owner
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
	// float plasmaScale = VR_WpnDmgScale(self.owner, cvarh_vr_dmg_plasma, 80); // (Weapon Damage)
	plasmaScale = qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_plasma, 80.0f);
	// damg = (80 + random()*20) * plasmaScale;
	t0 = QI (qbi::random () * 20.0f);
	damg = (80.0f + QF (t0)) * plasmaScale;
	// sound(self, CHAN_WEAPON, "plasma/explode.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::plasma_explode_wav, 1.0f, qk::ATTN_NORM);
	// VR_Proj_Begin(QVR_PROJ_BLAST, damg); // VR: every projectile's hit (weapons.qc: its blast pops and pushes)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, damg);
	// if(other.health)
	if (E (G->other)->health != 0.0f)
	{
		// if(VR_IsShambler(other))
		t0 = QI (qc::VR_IsShambler (G->other) != 0.0f);
		if (t0)
		{
			// damg = damg * 0.5;    // mostly immune
			damg = damg * 0.5f;
		}
		// T_Damage(other, self, self.owner, damg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg);
	}
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// T_RadiusDamage(self, self.owner, 70 * plasmaScale, other);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 70.0f * plasmaScale, G->other);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// WriteByte(MSG_BROADCAST, 244);
	qc::WriteByte (to::everyoneLossy (), 244.0f);
	// WriteByte(MSG_BROADCAST, 3);
	qc::WriteByte (to::everyoneLossy (), 3.0f);
	// PlasmaGroundOut();
	qc::PlasmaGroundOut ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// rogue_mult_wpn.qc:517
void PlasmaThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaThink);
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_LIGHTNING, 25);
	bi::particle2 (self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 25.0f);
	// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 3);
	bi::particle2 (self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 3.0f);
	// if(time >= self.lip)
	if (G->time >= self->lip)
	{
		// SUB_Remove();
		qc::SUB_Remove (self);
	}
	// }
}

// rogue_mult_wpn.qc:530
void PlasmaLaunch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaLaunch);
	// self.velocity = normalize(self.velocity);
	self.set (&qfields::velocity, qbi::normalize (self->velocity));
	// self.velocity = self.velocity * 1250;
	self.set (&qfields::velocity, self->velocity * 1250.0f);
	// self.lip = time + 5; // deletion time
	self.set (&qfields::lip, G->time + 5.0f);
	// self.think = PlasmaThink;
	self.set (&qfields::think, G->PlasmaThink);
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// };
}

// rogue_mult_wpn.qc:541
Ent launch_plasma (Ent self, glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::launch_plasma);
	int missile;
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	// missile.classname = "plasma";
	Ent (missile).set (&qfields::classname, qstr::plasma);
	// missile.velocity = dir * 0.01;
	Ent (missile).set (&qfields::velocity, dir * 0.00999999978f);
	// missile.avelocity = '300 300 300';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.touch = PlasmaTouch;
	Ent (missile).set (&qfields::touch, G->PlasmaTouch);
	// setmodel(missile, "progs/plasma.mdl");
	bi::setmodel (Ent (missile), qstr::progs_plasma_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, org);
	bi::setorigin (Ent (missile), org);
	// sound(missile, CHAN_WEAPON, "plasma/flight.wav", 1, ATTN_NORM);
	qc::sound (Ent (missile), qk::CHAN_WEAPON, qstr::plasma_flight_wav, 1.0f, qk::ATTN_NORM);
	// missile.effects = EF_BRIGHTLIGHT;
	Ent (missile).set (&qfields::effects, qk::EF_BRIGHTLIGHT);
	// missile.think = PlasmaLaunch;
	Ent (missile).set (&qfields::think, G->PlasmaLaunch);
	// missile.nextthink = time + 0.1;
	Ent (missile).set (&qfields::nextthink, G->time + 0.100000001f);
	// particle2(missile.origin, '0 0 0', QVR_PARTICLE_PRESET_LIGHTNING, 25);
	bi::particle2 (E (missile)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 25.0f);
	// particle2(missile.origin, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 3);
	bi::particle2 (E (missile)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 3.0f);
	// return missile;
	return Ent (missile);
}

// rogue_mult_wpn.qc:575
void W_FirePlasma (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FirePlasma);
	float cells, t0;
	glm::vec3 dir;
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip (game::self (), xHand) < 1.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(self.waterlevel > 1)
	if (E (G->self)->waterlevel > 1.0f)
	{
		// cells = self.ammo_plasma;
		cells = E (G->self)->ammo_plasma;
		// self.ammo_plasma = 0;
		game::self ().set (&qfields::ammo_plasma, 0.0f);
		// discharged = 1;
		G->discharged = 1.0f;
		// VR_DamageCredit_FromHand(self, self, xHand); // (the discharge's inflictor: the player)
		qc::VR_DamageCredit_FromHand (G->self, G->self, xHand);
		// T_RadiusDamage(self, self, 35*cells, world);
		qc::T_RadiusDamage (G->self, G->self, 35.0f * cells, G->world);
		// discharged = 0;
		G->discharged = 0.0f;
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo (game::self ());
		// return;
		return;
	}
	// delAmmoOrClipAndUpdateCounter(xHand, AID_PLASMA, 1);
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_PLASMA, 1.0f);
	// sound(self, VRGetGunChannel(xHand), "plasma/fire.wav", 0.5, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::plasma_fire_wav,
	           0.5f,
	           qk::ATTN_NORM);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	// VRGunHaptic(xHand, 0.5, 75, 1.0);
	qc::VRGunHaptic (game::self (), xHand, 0.5f, 75.0f, 1.0f);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 385988, -2.0f);
	// makevectors(VRGetWeaponFireRot(xHand));
	bi::makevectors (qc::VRGetWeaponFireRot (game::self (), xHand));
	// dir = v_forward;
	dir = G->v_forward;
	// VR_ShotLaunched(launch_plasma(VRGetMuzzlePos(xHand), dir), xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (game::self (),
	                     Ent (QI (qc::launch_plasma (game::self (),
	                                                 (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                                                     (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	                                                 dir)
	                                  .bits ())),
	                     xHand);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MiniGrenadeExplode ()
{
	float* const qg = qcvm->globals;
	qc::MiniGrenadeExplode ();
	QCPP_DONEG ();
}
void MiniGrenadeLaunch ()
{
	float* const qg = qcvm->globals;
	qc::MiniGrenadeLaunch (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void MultiGrenadeExplode ()
{
	float* const qg = qcvm->globals;
	qc::MultiGrenadeExplode (game::self ());
	QCPP_DONEG ();
}
void MultiGrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::MultiGrenadeTouch ();
	QCPP_DONEG ();
}
void W_FireMultiGrenade ()
{
	float* const qg = qcvm->globals;
	qc::W_FireMultiGrenade (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void MultiRocketExplode ()
{
	float* const qg = qcvm->globals;
	qc::MultiRocketExplode ();
	QCPP_DONEG ();
}
void MultiRocketTouch ()
{
	float* const qg = qcvm->globals;
	qc::MultiRocketTouch ();
	QCPP_DONEG ();
}
void HomingMissileThink ()
{
	float* const qg = qcvm->globals;
	qc::HomingMissileThink (game::self ());
	QCPP_DONEG ();
}
void HomingMissileAcquire ()
{
	float* const qg = qcvm->globals;
	qc::HomingMissileAcquire ();
	QCPP_DONEG ();
}
void MultiRocketLaunch ()
{
	float* const qg = qcvm->globals;
	qc::MultiRocketLaunch (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void W_FireMultiRocket ()
{
	float* const qg = qcvm->globals;
	qc::W_FireMultiRocket (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void PlasmaDamage ()
{
	float* const qg = qcvm->globals;
	qc::PlasmaDamage (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void PlasmaDischarge ()
{
	float* const qg = qcvm->globals;
	qc::PlasmaDischarge (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void PlasmaGroundOut ()
{
	float* const qg = qcvm->globals;
	qc::PlasmaGroundOut ();
	QCPP_DONEG ();
}
void PlasmaTouch ()
{
	float* const qg = qcvm->globals;
	qc::PlasmaTouch ();
	QCPP_DONEG ();
}
void PlasmaThink ()
{
	float* const qg = qcvm->globals;
	qc::PlasmaThink (game::self ());
	QCPP_DONEG ();
}
void PlasmaLaunch ()
{
	float* const qg = qcvm->globals;
	qc::PlasmaLaunch (game::self ());
	QCPP_DONEG ();
}
void launch_plasma ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::launch_plasma (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void W_FirePlasma ()
{
	float* const qg = qcvm->globals;
	qc::W_FirePlasma (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
