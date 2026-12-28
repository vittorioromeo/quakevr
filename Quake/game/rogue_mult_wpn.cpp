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
namespace fld
{
constexpr int v_angle = 70;
constexpr int v_angle_y = 71;
constexpr int velocity = 16;
constexpr int punchangle_x = 25;
constexpr int velocity_z = 18;
} // namespace fld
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
	if (QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::player))
	{
		// (Weapon Damage)
		float t90 = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_multi_grenade, 90.0f);
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), t90, G->world);
	}
	else
	{
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 60.0f, G->world);
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::WriteByte (to::everyoneLossy (), 230.0f);
	qc::WriteByte (to::everyoneLossy (), 5.0f);
	qc::BecomeExplosion (game::self ());
}

// rogue_mult_wpn.qc:30
void MiniGrenadeLaunch (Ent self, float offsetAngle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MiniGrenadeLaunch);
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::owner, self->owner);
	// (a bomblet's credit: its multi grenade's)
	qc::VR_DamageCredit_Inherit (Ent (missile), self);
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (missile).set (&qfields::classname, qstr::minigrenade);
	Ent (missile).set (&qfields::v_angle, self->v_angle);
	QSETF (missile, fld::v_angle_y, 385062, E (missile)->v_angle.y + offsetAngle);
	bi::makevectors (E (missile)->v_angle);
	Ent (missile).set (&qfields::velocity, (G->v_forward * 100.0f) + (G->v_up * 400.0f));
	Ent (missile).set (&qfields::velocity, E (missile)->velocity + (((qc::crandom () * 60.0f) - 30.0f) * G->v_forward));
	Ent (missile).set (&qfields::velocity, E (missile)->velocity + (((qc::crandom () * 40.0f) - 20.0f) * G->v_right));
	Ent (missile).set (&qfields::velocity, E (missile)->velocity + (((qc::crandom () * 60.0f) - 30.0f) * G->v_up));
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	Ent (missile).set (&qfields::touch, game::Fn (fnum::MultiGrenadeTouch));
	bi::setmodel (Ent (missile), qstr::progs_mervup_mdl);
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (missile), self->origin);
	Ent (missile).set (&qfields::nextthink, (G->time + 1.0f) + (qc::crandom () * 0.5f));
	Ent (missile).set (&qfields::think, game::Fn (fnum::MiniGrenadeExplode));
}

// rogue_mult_wpn.qc:68
void MultiGrenadeExplode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MultiGrenadeExplode);
	qc::MiniGrenadeLaunch (self, 0.0f);
	qc::MiniGrenadeLaunch (self, 72.0f);
	qc::MiniGrenadeLaunch (self, 144.0f);
	qc::MiniGrenadeLaunch (self, 216.0f);
	qc::MiniGrenadeLaunch (self, 288.0f);
	bi::remove (self);
}

// rogue_mult_wpn.qc:79
void MultiGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MultiGrenadeTouch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (E (G->other)->takedamage == qk::DAMAGE_AIM)
	{
		if (QCPP_SEQ (E (G->self)->classname, qstr::minigrenade))
		{
			// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
			qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
			const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
			qc::MiniGrenadeExplode ();
			return;
		}
		if (QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::player))
		{
			const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
			qc::GrenadeExplode ();
			return;
		}
		qc::MiniGrenadeExplode ();
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_bounce_wav, 1.0f, qk::ATTN_NORM);
	if (qveq (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}

// rogue_mult_wpn.qc:118
void W_FireMultiGrenade (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireMultiGrenade);
	glm::vec3 v1;
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_MULTI_ROCKETS, 1.0f);
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_grenade_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (self, fld::punchangle_x, 385184, -2.0f);
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::owner, self);
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (missile).set (&qfields::classname, qstr::multigrenade);
	glm::vec3 v0 = qc::VRGetWeaponFireRot (self, xHand);
	bi::makevectors (v0);
	if (!((!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)) != 0.0f))
	{
		if (v0.x != 0.0f)
		{
			v1 = G->v_forward * 600.0f;
			v1 = v1 + ((qc::crandom () * G->v_right) * 10.0f);
			Ent (missile).set (&qfields::velocity, v1 + ((qc::crandom () * G->v_up) * 10.0f));
		}
		else
		{
			Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
		}
		QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_LOBBED));
		Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
	}
	else if (v0.x != 0.0f)
	{
		v1 = (G->v_forward * 600.0f) + (G->v_up * 200.0f);
		v1 = v1 + ((qc::crandom () * G->v_right) * 10.0f);
		Ent (missile).set (&qfields::velocity, v1 + ((qc::crandom () * G->v_up) * 10.0f));
	}
	else
	{
		Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
		QSETF (missile, fld::velocity_z, 385250, 200.0f);
	}
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	Ent (missile).set (&qfields::touch, game::Fn (fnum::MultiGrenadeTouch));
	Ent (missile).set (&qfields::nextthink, G->time + 1.0f);
	Ent (missile).set (&qfields::think, game::Fn (fnum::MultiGrenadeExplode));
	bi::setmodel (Ent (missile), qstr::progs_mervup_mdl);
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (missile),
	               (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)));
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (missile), xHand);
	// QVR: a shot sets it off (vr_grenade_shoot; vr_grenade.qc)
	qc::VR_GrenShot_Make (Ent (missile));
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.400000006f, 75.0f, 1.0f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               2.0f);
}

// rogue_mult_wpn.qc:188
void MultiRocketExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MultiRocketExplode);
	// (Weapon Damage)
	float multiScale = qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_multi_rocket, 60.0f);
	float damg = (60.0f + (qbi::random () * 15.0f)) * multiScale;
	if (E (G->other)->health != 0.0f)
	{
		if (qc::VR_IsShambler (G->other) != 0.0f)
		{
			// mostly immune
			damg = damg * 0.5f;
		}
		if (QCPP_SEQ (E (G->other)->classname, qstr::monster_dragon))
		{
			// mostly immune
			damg = damg * 0.5f;
		}
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg);
	}
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 75.0f * multiScale, G->other);
	game::self ().set (&qfields::origin, E (G->self)->origin - (8.0f * qbi::normalize (E (G->self)->velocity)));
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::BecomeExplosion (game::self ());
}

// rogue_mult_wpn.qc:224
void MultiRocketTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MultiRocketTouch);
	if (G->other == E (G->self)->owner)
	{
		// don't explode on owner
		return;
	}
	if (E (G->other)->owner == E (G->self)->owner)
	{
		// don't explode on owner
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
	qc::MultiRocketExplode ();
}

// rogue_mult_wpn.qc:243
void HomingMissileThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HomingMissileThink);
	if (E (self->enemy)->health < 1.0f)
	{
		bi::remove (self);
		return;
	}
	QSETV (OFS_RETURN, qc::VR_AI_HomePoint (self, E (self->enemy)->origin));
	glm::vec3 dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
	self.set (&qfields::velocity, dir * 1000.0f);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::HomingMissileThink));
}

// rogue_mult_wpn.qc:260
void HomingMissileAcquire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::HomingMissileAcquire);
	if (E (G->self)->delay < G->time)
	{
		qc::MultiRocketExplode ();
		return;
	}
	glm::vec3 oldVelocity = E (G->self)->velocity;
	bi::makevectors (E (G->self)->v_angle);
	QSETV (OFS_RETURN, qc::aim (G->self, 1000.0f));
	QSETV3 (G->self, fld::velocity, 385411, QV (OFS_RETURN));
	game::self ().set (&qfields::velocity, E (G->self)->velocity * 1000.0f);
	glm::vec3 aimangle = E (G->self)->origin + E (G->self)->velocity;
	bi::traceline (E (G->self)->origin, aimangle, 0.0f, G->self);
	if (G->trace_fraction < 1.0f)
	{
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			game::self ().set (&qfields::enemy, G->trace_ent);
			qc::HomingMissileThink (game::self ());
			return;
		}
	}
	game::self ().set (&qfields::velocity, oldVelocity);
	bi::vectoangles (E (G->self)->velocity);
	QSETV3 (G->self, fld::v_angle, 385439, QV (OFS_RETURN));
	game::self ().set (&qfields::angles, E (G->self)->v_angle);
	game::self ().set (&qfields::think, game::Fn (fnum::HomingMissileAcquire));
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// rogue_mult_wpn.qc:295
void MultiRocketLaunch (Ent self, float xHand, float offset, float frameNum)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MultiRocketLaunch);
	glm::vec3 aimangle;
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::owner, self);
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (missile).set (&qfields::classname, qstr::multirocket);
	Ent (missile).set (&qfields::delay, G->time + 4.0f);
	Ent (missile).set (&qfields::frame, frameNum);
	Ent (missile).set (&qfields::touch, game::Fn (fnum::MultiRocketTouch));
	Ent (missile).set (&qfields::effects, (float)((int)E (missile)->effects | (int)qk::EF_MINIROCKET));
	if (G->deathmatch || G->coop)
	{
		bi::setmodel (Ent (missile), qstr::progs_rockup_d_mdl);
	}
	else
	{
		bi::setmodel (Ent (missile), qstr::progs_rockup_mdl);
	}
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (missile),
	               (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)));
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (missile), xHand);
	if (G->coop || G->deathmatch)
	{
		aimangle = qc::VRGetWeaponFireRot (self, xHand);
		aimangle.y = aimangle.y + (offset * 0.660000026f);
		bi::makevectors (aimangle);
		glm::vec3 v3 = qc::VRGetWeaponFireRotFwd (self, xHand) * 1000.0f;
		Ent (missile).set (&qfields::velocity, v3);
		QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_ROCKET));
		Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
		Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
		Ent (missile).set (&qfields::think, game::Fn (fnum::MultiRocketExplode));
		Ent (missile).set (&qfields::nextthink, G->time + 4.0f);
		return;
	}
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	Ent (missile).set (&qfields::velocity, (G->v_forward * 1000.0f) - ((G->v_right * offset) * 8.0f));
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_ROCKET));
	Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	Ent (missile).set (&qfields::v_angle, self->v_angle);
	aimangle = E (missile)->origin + E (missile)->velocity;
	bi::traceline (E (missile)->origin, aimangle, 0.0f, self);
	if (G->trace_fraction < 1.0f)
	{
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			Ent (missile).set (&qfields::enemy, G->trace_ent);
			Ent (missile).set (&qfields::think, game::Fn (fnum::HomingMissileThink));
			return;
		}
	}
	Ent (missile).set (&qfields::think, game::Fn (fnum::HomingMissileAcquire));
	Ent (missile).set (&qfields::nextthink, G->time + 0.100000001f);
}

// rogue_mult_wpn.qc:365
void W_FireMultiRocket (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireMultiRocket);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_MULTI_ROCKETS, 1.0f);
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_sgun1_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (self, fld::punchangle_x, 385593, -2.0f);
	qc::MultiRocketLaunch (self, xHand, -10.0f, 2.0f);
	qc::MultiRocketLaunch (self, xHand, -5.0f, 3.0f);
	qc::MultiRocketLaunch (self, xHand, 5.0f, 0.0f);
	qc::MultiRocketLaunch (self, xHand, 10.0f, 1.0f);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.5f, 75.0f, 1.0f);
}

// rogue_mult_wpn.qc:385
void PlasmaDamage (glm::vec3 p1, glm::vec3 p2, Ent from, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaDamage);
	glm::vec3 f = p2 - p1;
	qbi::normalize (f);
	f.x = 0.0f - f.y;
	f.y = f.x;
	f.z = 0.0f;
	f = f * 16.0f;
	int e2 = G->world.ofs ();
	int e1 = G->world.ofs ();
	// VR: monsters' models (precise hits)
	bi::traceline (p1, p2, MOVE_HITMODEL, G->self);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		qc::SpawnBloodSplash (G->trace_endpos, damage * 5.0f);
		qc::T_Damage (G->trace_ent, from, E (from)->owner, damage);
		if (QCPP_SEQ (E (G->self)->classname, qstr::player))
		{
			if (QCPP_SEQ (E (G->other)->classname, qstr::player))
			{
				QSETF (G->trace_ent, fld::velocity_z, 385653, E (G->trace_ent)->velocity.z + 400.0f);
			}
		}
	}
	e1 = G->trace_ent.ofs ();
	bi::traceline (p1 + f, p2 + f, MOVE_HITMODEL, G->self);
	if ((G->trace_ent.ofs () != e1) && E (G->trace_ent)->takedamage)
	{
		qc::SpawnBloodSplash (G->trace_endpos, damage * 5.0f);
		qc::T_Damage (G->trace_ent, from, E (from)->owner, damage);
	}
	e2 = G->trace_ent.ofs ();
	bi::traceline (p1 - f, p2 - f, MOVE_HITMODEL, G->self);
	if ((G->trace_ent.ofs () != e1) && (G->trace_ent.ofs () != e2) && E (G->trace_ent)->takedamage)
	{
		qc::SpawnBloodSplash (G->trace_endpos, damage * 5.0f);
		qc::T_Damage (G->trace_ent, from, E (from)->owner, damage);
	}
}

// rogue_mult_wpn.qc:430
void PlasmaDischarge (Ent current, float doDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaDischarge);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	qc::WriteEntity (to::everyoneLossy (), current);
	// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteVec3 (to::everyoneLossy (), E (current)->origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
	if (doDamage == 1.0f)
	{
		float t0 = 50.0f * qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_plasma, 80.0f);
		qc::PlasmaDamage (E (G->self)->origin, E (current)->origin, G->self, t0);
	}
}

// rogue_mult_wpn.qc:444
void PlasmaGroundOut ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaGroundOut);
	float monstersHit, t0, t1;
	int current;
	monstersHit = 0.0f;
	// (listed first: a victim that blows up links .chain anew; one pass, as `start` was never met again)
	RadiusList inRange (E (G->self)->origin, 420.0f);
	current = inRange.next ();
s385743:
	frame.loop ();
	if (monstersHit < 6.0f)
	{
		t0 = (float)((int)E (current)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = QCPP_SEQ (E (current)->classname, qstr::player);
		}
		if (t0 || t1)
		{
			if (current != E (G->self)->owner.ofs ())
			{
				bi::traceline (E (G->self)->origin, E (current)->origin, 1.0f, G->world);
				if (G->trace_fraction == 1.0f)
				{
					monstersHit = monstersHit + 1.0f;
					qc::PlasmaDischarge (Ent (current), 1.0f);
					qc::LightningParticles (E (G->self)->origin, G->trace_endpos);
					qc::LightningParticles (E (G->self)->origin, G->trace_endpos);
					qc::LightningParticles (E (G->self)->origin, G->trace_endpos);
				}
			}
		}
		current = inRange.next ();
		if (!QCPP_ENOT (current))
			goto s385743;
		return;
	}
}

// rogue_mult_wpn.qc:476
void PlasmaTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaTouch);
	if (G->other == E (G->self)->owner)
	{
		// don't explode on owner
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	// (Weapon Damage)
	float plasmaScale = qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_plasma, 80.0f);
	float damg = (80.0f + (qbi::random () * 20.0f)) * plasmaScale;
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::plasma_explode_wav, 1.0f, qk::ATTN_NORM);
	// VR: every projectile's hit (weapons.qc: its blast pops and pushes)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, damg);
	if (E (G->other)->health != 0.0f)
	{
		if (qc::VR_IsShambler (G->other) != 0.0f)
		{
			// mostly immune
			damg = damg * 0.5f;
		}
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg);
	}
	qc::VR_Proj_End ();
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 70.0f * plasmaScale, G->other);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::WriteByte (to::everyoneLossy (), 244.0f);
	qc::WriteByte (to::everyoneLossy (), 3.0f);
	qc::PlasmaGroundOut ();
	bi::remove (G->self);
}

// rogue_mult_wpn.qc:517
void PlasmaThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaThink);
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	bi::particle2 (self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_LIGHTNING, 25.0f);
	bi::particle2 (self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 3.0f);
	if (G->time >= self->lip)
	{
		qc::SUB_Remove (self);
	}
}

// rogue_mult_wpn.qc:530
void PlasmaLaunch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlasmaLaunch);
	self.set (&qfields::velocity, qbi::normalize (self->velocity));
	self.set (&qfields::velocity, self->velocity * 1250.0f);
	// deletion time
	self.set (&qfields::lip, G->time + 5.0f);
	self.set (&qfields::think, game::Fn (fnum::PlasmaThink));
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// rogue_mult_wpn.qc:541
Ent launch_plasma (Ent self, glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::launch_plasma);
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::owner, self);
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (missile).set (&qfields::classname, qstr::plasma);
	Ent (missile).set (&qfields::velocity, dir * 0.00999999978f);
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	Ent (missile).set (&qfields::touch, game::Fn (fnum::PlasmaTouch));
	bi::setmodel (Ent (missile), qstr::progs_plasma_mdl);
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (missile), org);
	qc::sound (Ent (missile), qk::CHAN_WEAPON, qstr::plasma_flight_wav, 1.0f, qk::ATTN_NORM);
	Ent (missile).set (&qfields::effects, qk::EF_BRIGHTLIGHT);
	Ent (missile).set (&qfields::think, game::Fn (fnum::PlasmaLaunch));
	Ent (missile).set (&qfields::nextthink, G->time + 0.100000001f);
	bi::particle2 (E (missile)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_LIGHTNING, 25.0f);
	bi::particle2 (E (missile)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 3.0f);
	return Ent (missile);
}

// rogue_mult_wpn.qc:575
void W_FirePlasma (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FirePlasma);
	if (qc::getCurrentAmmoOrClip (game::self (), xHand) < 1.0f)
	{
		return;
	}
	if (E (G->self)->waterlevel > 1.0f)
	{
		float cells = E (G->self)->ammo_plasma;
		game::self ().set (&qfields::ammo_plasma, 0.0f);
		G->discharged = 1.0f;
		// (the discharge's inflictor: the player)
		qc::VR_DamageCredit_FromHand (G->self, G->self, xHand);
		qc::T_RadiusDamage (G->self, G->self, 35.0f * cells, G->world);
		G->discharged = 0.0f;
		qc::W_SetCurrentAmmo (game::self ());
		return;
	}
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_PLASMA, 1.0f);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::plasma_fire_wav,
	           0.5f,
	           qk::ATTN_NORM);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	qc::VRGunHaptic (game::self (), xHand, 0.5f, 75.0f, 1.0f);
	QSETF (G->self, fld::punchangle_x, 385988, -2.0f);
	bi::makevectors (qc::VRGetWeaponFireRot (game::self (), xHand));
	glm::vec3 dir = G->v_forward;
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (game::self (),
	                     Ent (QI (qc::launch_plasma (game::self (),
	                                                 (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                                                     (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	                                                 dir)
	                                  .bits ())),
	                     xHand);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
