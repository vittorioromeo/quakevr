// cu_w_rockets.cpp -- the game code of QuakeC's copper/cu_w_rockets.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_w_rockets.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_type = 4339;
constexpr int punchangle_x = 25;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_T_GibDownedZombies = 22101;
constexpr int cu_T_ExplosiveTouch = 22102;
constexpr int cu_T_MissileExplode = 22103;
constexpr int cu_T_MissileTouch = 22104;
constexpr int cu_W_FireRocket = 22105;
constexpr int cu_GrenadeExplode = 22106;
constexpr int cu_GrenadeTouch = 22107;
constexpr int cu_W_FireGrenade = 22108;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm weapons_bounce_wav {54643}; // "weapons/bounce.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
constexpr game::StrImm zombie {55627}; // "zombie"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_w_rockets.qc:14
void cu_T_GibDownedZombies (glm::vec3 cu_org, float cu_rad)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_GibDownedZombies);
	float t0, t1;
	int cu_head;
	// if (cu_rad < 72) return; // not a big enough blast
	if (cu_rad < 72.0f)
	{
		return;
	}
	// cu_head = cu_findradiusplus(cu_org + '0 0 16', cu_rad, cu_type, "zombie");
	// (Copper's own walk of the shared chain: a zombie whose end blows something up cuts the rest off, as in Copper)
	SharedChain zombies (qc::cu_findradiusplus (cu_org + glm::vec3 (0.0f, 0.0f, 16.0f), cu_rad, fld::cu_type, qstr::zombie));
	cu_head = zombies.next ();
	// while(cu_head)
	for (;;)
	{
		frame.loop ();
		if (!cu_head)
			break;
		// if ( cu_head.cu_customflags & cu_CFL_KNOCKEDDOWN && // on ground
		t0 = (float)((int)E (cu_head)->cu_customflags & (int)qk::cu_CFL_KNOCKEDDOWN);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			// cu_head.solid == cu_SOLID_NOT && // can't be hurt otherwise
			t1 = E (cu_head)->solid == qk::SOLID_NOT;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// cu_CanDamage(cu_head, cu_org) && // in sight
			F (OFS_RETURN) = qc::cu_CanDamage (game::self (), Ent (cu_head), cu_org);
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			// cu_rad - vlen(cu_head.origin - cu_org) > 0.5 * cu_head.health // close enough to hurt
			t1 = cu_rad - qbi::vlen (E (cu_head)->origin - cu_org);
			t1 = t1 > (0.5f * E (cu_head)->health);
		}
		if (t0 && t1)
		{
			// cu_T_Damage (cu_head, self, self.cu_trueowner, cu_head.health + 10);
			qc::cu_T_Damage (Ent (cu_head),
			                 G->self,
			                 Ent (QI (E (G->self)->cu_trueowner.bits ())),
			                 E (cu_head)->health + 10.0f,
			                 0.0f);
		}
		// cu_head = cu_head.chain;
		cu_head = zombies.next ();
	}
	// }
	// }
}

// copper/cu_w_rockets.qc:40
void cu_T_ExplosiveTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_ExplosiveTouch);
	// if (other.classname == "monster_shambler")
	if (QCPP_SEQ (E (G->other)->classname, qstr::monster_shambler))
	{
		// cu_BecomeWeakExplosion();
		qc::cu_BecomeWeakExplosion (game::self ());
		// }
		return;
	}
	// cu_BecomeExplosion();
	qc::cu_BecomeExplosion (game::self ());
	// }
}

// copper/cu_w_rockets.qc:48
void cu_T_MissileExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_MissileExplode);
	float cu_damg, t0;
	// cu_damg = 100 + random()*20;
	t0 = qbi::random () * 20.0f;
	cu_damg = 100.0f + t0;
	// if (other.health)
	if (E (G->other)->health != 0.0f)
	{
		// cu_T_Damage (other, self, self.cu_trueowner, cu_damg, cu_DMGTYPE_EXPLOSION | cu_DMGTYPE_ZKILL ); // so ogre rockets kill zombies despite being too weak
		qc::cu_T_Damage (G->other, G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), cu_damg, 3.0f);
	}
	// cu_T_RadiusDamage (self, self.cu_trueowner, 120, other, cu_DMGTYPE_EXPLOSION);
	qc::cu_T_RadiusDamage (G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), 120.0f, G->other, qk::cu_DMGTYPE_EXPLOSION);
	// }
}

// copper/cu_w_rockets.qc:62
void cu_T_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_MissileTouch);
	int t0;
	glm::vec3 v0, v1;
	// if (other == self.owner) return;  // don't explode on owner
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (cu_CheckProjectilePassthru()) return;
	t0 = QI (qc::cu_CheckProjectilePassthru (game::self ()) != 0.0f);
	if (t0)
	{
		return;
	}
	// if (pointcontents(self.origin) == cu_CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// cu_T_MissileExplode();
	qc::cu_T_MissileExplode ();
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E (G->self)->origin;
	v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	// cu_T_ExplosiveTouch();
	qc::cu_T_ExplosiveTouch ();
	// }
}

// copper/cu_w_rockets.qc:85
void cu_W_FireRocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireRocket);
	float t0;
	[[maybe_unused]] int cu_missile;
	glm::vec3 cu_loc;
	// self.currentammo = self.ammo_rockets = self.ammo_rockets - 1;
	t0 = self->ammo_rockets - 1.0f;
	self.set (&qfields::ammo_rockets, t0);
	self.set (&qfields::currentammo, t0);
	// sound (self, cu_CHAN_WEAPON, "weapons/sgun1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sgun1_wav, 1.0f, qk::ATTN_NORM);
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 793759, -2.0f);
	// makevectors (self.v_angle);
	bi::makevectors (self->v_angle);
	// cu_loc = self.origin + v_forward * 8 + '0 0 16';
	cu_loc = (self->origin + (G->v_forward * 8.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	// cu_missile = cu_launch_rocket( cu_loc, v_forward * 1000 );
	cu_missile = qc::cu_launch_rocket (self, cu_loc, G->v_forward * 1000.0f).ofs ();
	// self.cu_attack_finished = time + 0.8;
	self.set (&qfields::cu_attack_finished, G->time + 0.800000012f);
	// }
}

// copper/cu_w_rockets.qc:113
void cu_GrenadeExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeExplode);
	// cu_T_RadiusDamage (self, self.cu_trueowner, 120, world, cu_DMGTYPE_EXPLOSION);
	F (OFS_PARM1) = E (G->self)->cu_trueowner.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM2) = 120.0f;
	I (OFS_PARM3) = G->world.ofs ();
	F (OFS_PARM4) = qk::cu_DMGTYPE_EXPLOSION;
	QCPP_CALL (793781, 5, qct::cu_T_RadiusDamage);
	// cu_BecomeExplosion ();
	qc::cu_BecomeExplosion (game::self ());
	// }
}

// copper/cu_w_rockets.qc:123
void cu_GrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeTouch);
	int t0;
	// if (other == self.owner ) return;  // don't explode on owner
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (cu_CheckProjectilePassthru()) return;
	t0 = QI (qc::cu_CheckProjectilePassthru (game::self ()) != 0.0f);
	if (t0)
	{
		return;
	}
	// if (other.takedamage == cu_DAMAGE_AIM)
	if (E (G->other)->takedamage == qk::DAMAGE_AIM)
	{
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// cu_T_MissileExplode();
		qc::cu_T_MissileExplode ();
		// cu_T_ExplosiveTouch();
		qc::cu_T_ExplosiveTouch ();
		// return;
		return;
	}
	// cu_GrenadeHandlePhysics();
	qc::cu_GrenadeHandlePhysics (game::self ());
	// sound (self, cu_CHAN_WEAPON, "weapons/bounce.wav", 1, cu_ATTN_NORM); // bounce sound
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_bounce_wav, 1.0f, qk::ATTN_NORM);
	// if (self.velocity == '0 0 0')
	if (qveq (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// }
}

// copper/cu_w_rockets.qc:147
void cu_W_FireGrenade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireGrenade);
	float cu_base, t1;
	int cu_g;
	glm::vec3 cu_gvel, v0;
	// self.currentammo = self.ammo_rockets = self.ammo_rockets - 1;
	t1 = self->ammo_rockets - 1.0f;
	self.set (&qfields::ammo_rockets, t1);
	self.set (&qfields::currentammo, t1);
	// sound (self, cu_CHAN_WEAPON, "weapons/grenade.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_grenade_wav, 1.0f, qk::ATTN_NORM);
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 793825, -2.0f);
	// makevectors (self.v_angle);
	bi::makevectors (self->v_angle);
	// cu_base = 200;
	cu_base = 200.0f;
	// if (self.v_angle_x)
	if (self->v_angle.x != 0.0f)
	{
		// cu_gvel = v_forward * cu_base * 3 + v_up * cu_base + cu_crandom() * v_right * 10 + cu_crandom() * v_up * 10;
		v0 = ((G->v_forward * cu_base) * 3.0f) + (G->v_up * cu_base);
		F (OFS_RETURN) = qc::cu_crandom ();
		v0 = v0 + ((F (OFS_RETURN) * G->v_right) * 10.0f);
		F (OFS_RETURN) = qc::cu_crandom ();
		cu_gvel = v0 + ((F (OFS_RETURN) * G->v_up) * 10.0f);
		// else
		// cu_gvel = aim(self, cu_AUTOAIM_DIST);
	}
	else
	{
		cu_gvel = qc::aim (self, qk::cu_AUTOAIM_DIST);
		// cu_gvel = cu_gvel * cu_base * 3;
		cu_gvel = (cu_gvel * cu_base) * 3.0f;
		// cu_gvel_z = cu_base;
		cu_gvel.z = cu_base;
		// cu_g = cu_launch_grenade(self.origin, cu_gvel);
	}
	cu_g = qc::cu_launch_grenade (self->origin, cu_gvel).ofs ();
	// self.cu_attack_finished = time + 0.6;
	self.set (&qfields::cu_attack_finished, G->time + 0.600000024f);
	// cu_g.touch = cu_GrenadeTouch;
	Ent (cu_g).set (&qfields::touch, G->cu_GrenadeTouch);
	// cu_g.cu_th_die = cu_GrenadeExplode;
	Ent (cu_g).set (&qfields::cu_th_die, G->cu_GrenadeExplode);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_T_GibDownedZombies ()
{
	float* const qg = qcvm->globals;
	qc::cu_T_GibDownedZombies (QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_T_ExplosiveTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_T_ExplosiveTouch ();
	QCPP_DONEG ();
}
void cu_T_MissileExplode ()
{
	float* const qg = qcvm->globals;
	qc::cu_T_MissileExplode ();
	QCPP_DONEG ();
}
void cu_T_MissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_T_MissileTouch ();
	QCPP_DONEG ();
}
void cu_W_FireRocket ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_FireRocket (game::self ());
	QCPP_DONEG ();
}
void cu_GrenadeExplode ()
{
	float* const qg = qcvm->globals;
	qc::cu_GrenadeExplode ();
	QCPP_DONEG ();
}
void cu_GrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_GrenadeTouch ();
	QCPP_DONEG ();
}
void cu_W_FireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_FireGrenade (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
