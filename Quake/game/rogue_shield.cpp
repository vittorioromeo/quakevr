// rogue_shield.cpp -- the game code of QuakeC's rogue_shield.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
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
constexpr int shield_entity = 2794;
constexpr int model = 29;
constexpr int v_angle = 70;
constexpr int angles = 19;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int owner = 95;
constexpr int solid = 9;
constexpr int takedamage = 59;
constexpr int movetype = 8;
constexpr int classname = 28;
constexpr int shield_death_time = 2818;
constexpr int shieldSoundTime = 2819;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int vectoyaw = 12;
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// rogue_shield.qc:8
void shield_think ()
{
	QCPP_ENTERF(8139, 4);
	glm::vec3 v0;
	// if(self.owner.shield_death_time < time)
	if (E(E(G->self)->owner)->shield_death_time < G->time)
	{
		// self.owner.shield_entity = world;
		QSETI(E(G->self)->owner, fld::shield_entity, 390558, G->world);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if((self.owner.shield_death_time - 0.25) <= time)
	if ((E(E(G->self)->owner)->shield_death_time - 0.25f) <= G->time)
	{
		// self.model = string_null;
		QSETI(G->self, fld::model, 390568, G->string_null);
		// else
		// setorigin(self, self.owner.origin);
	}
	else
	{
		QBUILTIN(qb::setorigin, G->self, E(E(G->self)->owner)->origin);
		// self.v_angle = self.owner.v_angle;
		v0 = E(E(G->self)->owner)->v_angle;
		QSETV3(G->self, fld::v_angle, 390577, v0);
		// self.angles = self.owner.angles;
		v0 = E(E(G->self)->owner)->angles;
		QSETV3(G->self, fld::angles, 390581, v0);
		// self.think = shield_think;
	}
	QSETI(G->self, fld::think, 390583, G->shield_think);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 390586, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_shield.qc:35
void shield_spawn (int shieldOwner, glm::vec3)
{
	QCPP_ENTERF(8140, 3);
	int newShield;
	// if(shieldOwner.shield_death_time > time)
	if (E(shieldOwner)->shield_death_time > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// newShield = spawn();
	newShield = QBUILTINI(qb::spawn);
	// newShield.owner = shieldOwner;
	QSETI(newShield, fld::owner, 390595, shieldOwner);
	// newShield.solid = SOLID_NOT;
	QSETF(newShield, fld::solid, 390597, 0.0f);
	// newShield.takedamage = DAMAGE_NO;
	QSETF(newShield, fld::takedamage, 390599, 0.0f);
	// newShield.movetype = MOVETYPE_NONE;
	QSETF(newShield, fld::movetype, 390601, 0.0f);
	// newShield.classname = "power_shield";
	QSETI(newShield, fld::classname, 390603, QSTR(56675, "power_shield"));
	// shieldOwner.shield_death_time = time + 0.3;
	QSETF(shieldOwner, fld::shield_death_time, 390606, G->time + 0.300000012f);
	// shieldOwner.shield_entity = newShield;
	QSETI(shieldOwner, fld::shield_entity, 390608, newShield);
	// newShield.v_angle = shieldOwner.v_angle;
	QSETV3(newShield, fld::v_angle, 390611, E(shieldOwner)->v_angle);
	// newShield.angles = shieldOwner.angles;
	QSETV3(newShield, fld::angles, 390614, E(shieldOwner)->angles);
	// setorigin(newShield, shieldOwner.origin);
	QBUILTIN(qb::setorigin, newShield, E(shieldOwner)->origin);
	// setmodel(newShield, "progs/p_shield.mdl");
	QBUILTIN(qb::setmodel, newShield, QSTR(53440, "progs/p_shield.mdl"));
	// setsize(newShield, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, newShield, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// newShield.nextthink = time + 0.1;
	QSETF(newShield, fld::nextthink, 390627, G->time + 0.100000001f);
	// newShield.think = shield_think;
	QSETI(newShield, fld::think, 390629, G->shield_think);
	// };
	QCPP_LEAVE(); return;
}

// rogue_shield.qc:70
float shield_hit (int targ, int inflictor, int, float damage)
{
	QCPP_ENTERF(8141, 5);
	float save, hitAngle;
	glm::vec3 dir;
	// dir = inflictor.origin - targ.origin;
	dir = E(inflictor)->origin - E(targ)->origin;
	// save = vectoyaw (dir);
	save = QBUILTINF(qb::vectoyaw, dir);
	// makevectors(targ.angles);
	QBUILTIN(qb::makevectors, E(targ)->angles);
	// hitAngle = save - vectoyaw (v_forward);
	hitAngle = save - QBUILTINF(qb::vectoyaw, G->v_forward);
	// if(hitAngle > 90 && hitAngle < 270)
	if ((hitAngle > 90.0f) && (hitAngle < 270.0f))
	{
		// return damage;
		return QRET(damage);
	}
	// else if(hitAngle < -90 && hitAngle > -270)
	if ((hitAngle < -90.0f) && (hitAngle > -270.0f))
	{
		// return damage;
		return QRET(damage);
	}
	// shield_spawn (targ, dir);
	qc::shield_spawn(targ, dir);
	// if(targ.shieldSoundTime < time)
	if (E(targ)->shieldSoundTime < G->time)
	{
		// sound(targ, CHAN_ITEM, "shield/hit.wav", 1, ATTN_NORM);
		qc::sound(targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(61182, "shield/hit.wav"), 1.0f, G->TRUE_);
		// targ.shieldSoundTime = time + 0.5;
		QSETF(targ, fld::shieldSoundTime, 390666, G->time + 0.5f);
	}
	// if(inflictor.classname == "lava_spike")
	if (QCPP_SEQ(E(inflictor)->classname, QSTR(55219, "lava_spike")))
	{
		// save = damage * 0.70;
		save = damage * 0.699999988f;
		// return save;
		return QRET(save);
	}
	// save = damage * 0.30;
	save = damage * 0.300000012f;
	// return save;
	return QRET(save);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void shield_think ()
{
	float *const qg = qcvm->globals;
	qc::shield_think ();
	QCPP_DONEG();
}
void shield_spawn ()
{
	float *const qg = qcvm->globals;
	qc::shield_spawn (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void shield_hit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::shield_hit (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
}
} // namespace qct
