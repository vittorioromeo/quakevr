// cu_w_rockets.cpp -- the game code of QuakeC's copper/cu_w_rockets.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_type = 4339;
constexpr int origin = 10;
constexpr int ammo_rockets = 56;
constexpr int currentammo = 53;
constexpr int punchangle_x = 25;
constexpr int cu_attack_finished = 4290;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int touch = 42;
constexpr int cu_th_die = 4287;
} // namespace fld
namespace qb
{
constexpr int pointcontents = 36;
constexpr int remove = 14;
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_w_rockets.qc:14
void cu_T_GibDownedZombies (glm::vec3 cu_org, float cu_rad)
{
	QCPP_ENTERF(22101, 2);
	float t0, t1;
	int cu_head;
	// if (cu_rad < 72) return; // not a big enough blast
	if (cu_rad < 72.0f)
	{
		QCPP_LEAVE(); return;
	}
	// cu_head = cu_findradiusplus(cu_org + '0 0 16', cu_rad, cu_type, "zombie");
	cu_head = qc::cu_findradiusplus(cu_org + glm::vec3(0.0f, 0.0f, 16.0f), cu_rad, fld::cu_type, QSTR(55627, "zombie"));
	// while(cu_head)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_head) break;
		// if ( cu_head.cu_customflags & cu_CFL_KNOCKEDDOWN && // on ground
		t0 = (float)((int)E(cu_head)->cu_customflags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			// cu_head.solid == cu_SOLID_NOT && // can't be hurt otherwise
			t1 = E(cu_head)->solid == G->cVR_OffHand;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			// cu_CanDamage(cu_head, cu_org) && // in sight
			F(OFS_RETURN) = qc::cu_CanDamage(cu_head, cu_org);
		}
		t0 = t0 && F(OFS_RETURN);
		if (QI(t0))
		{
			// cu_rad - vlen(cu_head.origin - cu_org) > 0.5 * cu_head.health // close enough to hurt
			t1 = cu_rad - qbi::vlen(E(cu_head)->origin - cu_org);
			t1 = t1 > (0.5f * E(cu_head)->health);
		}
		if (t0 && t1)
		{
			// cu_T_Damage (cu_head, self, self.cu_trueowner, cu_head.health + 10);
			qc::cu_T_Damage(cu_head, G->self, QI(QF(E(G->self)->cu_trueowner)), E(cu_head)->health + 10.0f, 0.0f);
		}
		// cu_head = cu_head.chain;
		cu_head = E(cu_head)->chain;
	}
	// }
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_rockets.qc:40
void cu_T_ExplosiveTouch ()
{
	QCPP_ENTERF(22102, 3);
	// if (other.classname == "monster_shambler")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53630, "monster_shambler")))
	{
		// cu_BecomeWeakExplosion();
		qc::cu_BecomeWeakExplosion();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_BecomeExplosion();
	qc::cu_BecomeExplosion();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_rockets.qc:48
void cu_T_MissileExplode ()
{
	QCPP_ENTERF(22103, 1);
	float cu_damg, t0;
	// cu_damg = 100 + random()*20;
	t0 = qbi::random() * 20.0f;
	cu_damg = 100.0f + t0;
	// if (other.health)
	if (E(G->other)->health != 0.0f)
	{
		// cu_T_Damage (other, self, self.cu_trueowner, cu_damg, cu_DMGTYPE_EXPLOSION | cu_DMGTYPE_ZKILL ); // so ogre rockets kill zombies despite being too weak
		qc::cu_T_Damage(G->other, G->self, QI(QF(E(G->self)->cu_trueowner)), cu_damg, 3.0f);
	}
	// cu_T_RadiusDamage (self, self.cu_trueowner, 120, other, cu_DMGTYPE_EXPLOSION);
	qc::cu_T_RadiusDamage(G->self, QI(QF(E(G->self)->cu_trueowner)), 120.0f, G->other, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_rockets.qc:62
void cu_T_MissileTouch ()
{
	QCPP_ENTERF(22104, 3);
	int t0;
	glm::vec3 v0, v1;
	// if (other == self.owner) return;  // don't explode on owner
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_CheckProjectilePassthru()) return;
	t0 = QI(qc::cu_CheckProjectilePassthru() != 0.0f);
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// if (pointcontents(self.origin) == cu_CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_T_MissileExplode();
	qc::cu_T_MissileExplode();
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E(G->self)->origin;
	v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
	QSETV3(G->self, fld::origin, 793743, v0 - v1);
	// cu_T_ExplosiveTouch();
	qc::cu_T_ExplosiveTouch();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_rockets.qc:85
void cu_W_FireRocket ()
{
	QCPP_ENTERF(22105, 12);
	float t0;
	[[maybe_unused]] int cu_missile;
	glm::vec3 cu_loc;
	// self.currentammo = self.ammo_rockets = self.ammo_rockets - 1;
	t0 = E(G->self)->ammo_rockets - 1.0f;
	QSETF(G->self, fld::ammo_rockets, 793749, t0);
	QSETF(G->self, fld::currentammo, 793751, t0);
	// sound (self, cu_CHAN_WEAPON, "weapons/sgun1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56737, "weapons/sgun1.wav"), 1.0f, G->TRUE_);
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 793759, -2.0f);
	// makevectors (self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// cu_loc = self.origin + v_forward * 8 + '0 0 16';
	cu_loc = (E(G->self)->origin + (G->v_forward * 8.0f)) + glm::vec3(0.0f, 0.0f, 16.0f);
	// cu_missile = cu_launch_rocket( cu_loc, v_forward * 1000 );
	cu_missile = qc::cu_launch_rocket(cu_loc, G->v_forward * 1000.0f);
	// self.cu_attack_finished = time + 0.8;
	QSETF(G->self, fld::cu_attack_finished, 793773, G->time + 0.800000012f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_rockets.qc:113
void cu_GrenadeExplode ()
{
	QCPP_ENTERF(22106, 6);
	// cu_T_RadiusDamage (self, self.cu_trueowner, 120, world, cu_DMGTYPE_EXPLOSION);
	F(OFS_PARM1) = QF(E(G->self)->cu_trueowner);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM2) = 120.0f;
	I(OFS_PARM3) = G->world;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(793781, 5, qct::cu_T_RadiusDamage);
	// cu_BecomeExplosion ();
	QCPP_CALL(793782, 0, qct::cu_BecomeExplosion);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_rockets.qc:123
void cu_GrenadeTouch ()
{
	QCPP_ENTERF(22107, 3);
	int t0;
	// if (other == self.owner ) return;  // don't explode on owner
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_CheckProjectilePassthru()) return;
	t0 = QI(qc::cu_CheckProjectilePassthru() != 0.0f);
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.takedamage == cu_DAMAGE_AIM)
	if (E(G->other)->takedamage == G->VR_ATT_DAGGER_)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 793795, glm::vec3(0.0f, 0.0f, 0.0f));
		// cu_T_MissileExplode();
		qc::cu_T_MissileExplode();
		// cu_T_ExplosiveTouch();
		qc::cu_T_ExplosiveTouch();
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_GrenadeHandlePhysics();
	qc::cu_GrenadeHandlePhysics();
	// sound (self, cu_CHAN_WEAPON, "weapons/bounce.wav", 1, cu_ATTN_NORM); // bounce sound
	qc::sound(G->self, G->TRUE_, QSTR(54643, "weapons/bounce.wav"), 1.0f, G->TRUE_);
	// if (self.velocity == '0 0 0')
	if (qveq(E(G->self)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.avelocity = '0 0 0';
		QSETV3(G->self, fld::avelocity, 793810, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_rockets.qc:147
void cu_W_FireGrenade ()
{
	QCPP_ENTERF(22108, 12);
	float cu_base, t1;
	int cu_g;
	glm::vec3 cu_gvel, v0;
	// self.currentammo = self.ammo_rockets = self.ammo_rockets - 1;
	t1 = E(G->self)->ammo_rockets - 1.0f;
	QSETF(G->self, fld::ammo_rockets, 793815, t1);
	QSETF(G->self, fld::currentammo, 793817, t1);
	// sound (self, cu_CHAN_WEAPON, "weapons/grenade.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56878, "weapons/grenade.wav"), 1.0f, G->TRUE_);
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 793825, -2.0f);
	// makevectors (self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// cu_base = 200;
	cu_base = 200.0f;
	// if (self.v_angle_x)
	if (E(G->self)->v_angle.x != 0.0f)
	{
		// cu_gvel = v_forward * cu_base * 3 + v_up * cu_base + cu_crandom() * v_right * 10 + cu_crandom() * v_up * 10;
		v0 = ((G->v_forward * cu_base) * 3.0f) + (G->v_up * cu_base);
		F(OFS_RETURN) = qc::cu_crandom();
		v0 = v0 + ((F(OFS_RETURN) * G->v_right) * 10.0f);
		F(OFS_RETURN) = qc::cu_crandom();
		cu_gvel = v0 + ((F(OFS_RETURN) * G->v_up) * 10.0f);
		// else
		// cu_gvel = aim(self, cu_AUTOAIM_DIST);
	}
	else
	{
		cu_gvel = qc::aim(G->self, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
		// cu_gvel = cu_gvel * cu_base * 3;
		cu_gvel = (cu_gvel * cu_base) * 3.0f;
		// cu_gvel_z = cu_base;
		cu_gvel.z = cu_base;
		// cu_g = cu_launch_grenade(self.origin, cu_gvel);
	}
	cu_g = qc::cu_launch_grenade(E(G->self)->origin, cu_gvel);
	// self.cu_attack_finished = time + 0.6;
	QSETF(G->self, fld::cu_attack_finished, 793858, G->time + 0.600000024f);
	// cu_g.touch = cu_GrenadeTouch;
	QSETI(cu_g, fld::touch, 793860, G->cu_GrenadeTouch);
	// cu_g.cu_th_die = cu_GrenadeExplode;
	QSETI(cu_g, fld::cu_th_die, 793862, G->cu_GrenadeExplode);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_T_GibDownedZombies ()
{
	float *const qg = qcvm->globals;
	qc::cu_T_GibDownedZombies (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_T_ExplosiveTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_T_ExplosiveTouch ();
	QCPP_DONEG();
}
void cu_T_MissileExplode ()
{
	float *const qg = qcvm->globals;
	qc::cu_T_MissileExplode ();
	QCPP_DONEG();
}
void cu_T_MissileTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_T_MissileTouch ();
	QCPP_DONEG();
}
void cu_W_FireRocket ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_FireRocket ();
	QCPP_DONEG();
}
void cu_GrenadeExplode ()
{
	float *const qg = qcvm->globals;
	qc::cu_GrenadeExplode ();
	QCPP_DONEG();
}
void cu_GrenadeTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_GrenadeTouch ();
	QCPP_DONEG();
}
void cu_W_FireGrenade ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_FireGrenade ();
	QCPP_DONEG();
}
} // namespace qct
