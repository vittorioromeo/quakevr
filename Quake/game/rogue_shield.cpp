// rogue_shield.cpp -- the game code of QuakeC's rogue_shield.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/frikbot.h"
#include "gview/rogue_shield.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int shield_think = 8139;
constexpr int shield_spawn = 8140;
constexpr int shield_hit = 8141;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_shield.qc:8
void shield_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shield_think, 4);
	const Ent self = game::self ();
	glm::vec3 v0;
	// if(self.owner.shield_death_time < time)
	if (E(self->owner)->shield_death_time < G->time)
	{
		// self.owner.shield_entity = world;
		Ent (self->owner).set (&qfields::shield_entity, G->world);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if((self.owner.shield_death_time - 0.25) <= time)
	if ((E(self->owner)->shield_death_time - 0.25f) <= G->time)
	{
		// self.model = string_null;
		self.set (&qfields::model, G->string_null);
		// else
		// setorigin(self, self.owner.origin);
	}
	else
	{
		QBUILTIN(qb::setorigin, G->self, E(self->owner)->origin);
		// self.v_angle = self.owner.v_angle;
		v0 = E(self->owner)->v_angle;
		self.set (&qfields::v_angle, v0);
		// self.angles = self.owner.angles;
		v0 = E(self->owner)->angles;
		self.set (&qfields::angles, v0);
		// self.think = shield_think;
	}
	self.set (&qfields::think, G->shield_think);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// rogue_shield.qc:35
void shield_spawn (int shieldOwner, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::shield_spawn, 3);
	int newShield;
	// if(shieldOwner.shield_death_time > time)
	if (E(shieldOwner)->shield_death_time > G->time)
	{
		// return;
		return;
	}
	// newShield = spawn();
	newShield = QBUILTINI(qb::spawn);
	// newShield.owner = shieldOwner;
	Ent (newShield).set (&qfields::owner, Ent (shieldOwner));
	// newShield.solid = SOLID_NOT;
	Ent (newShield).set (&qfields::solid, 0.0f);
	// newShield.takedamage = DAMAGE_NO;
	Ent (newShield).set (&qfields::takedamage, 0.0f);
	// newShield.movetype = MOVETYPE_NONE;
	Ent (newShield).set (&qfields::movetype, 0.0f);
	// newShield.classname = "power_shield";
	Ent (newShield).set (&qfields::classname, game::Str (QSTR(56675, "power_shield")));
	// shieldOwner.shield_death_time = time + 0.3;
	Ent (shieldOwner).set (&qfields::shield_death_time, G->time + 0.300000012f);
	// shieldOwner.shield_entity = newShield;
	Ent (shieldOwner).set (&qfields::shield_entity, Ent (newShield));
	// newShield.v_angle = shieldOwner.v_angle;
	Ent (newShield).set (&qfields::v_angle, E(shieldOwner)->v_angle);
	// newShield.angles = shieldOwner.angles;
	Ent (newShield).set (&qfields::angles, E(shieldOwner)->angles);
	// setorigin(newShield, shieldOwner.origin);
	QBUILTIN(qb::setorigin, newShield, E(shieldOwner)->origin);
	// setmodel(newShield, "progs/p_shield.mdl");
	QBUILTIN(qb::setmodel, newShield, QSTR(53440, "progs/p_shield.mdl"));
	// setsize(newShield, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, newShield, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// newShield.nextthink = time + 0.1;
	Ent (newShield).set (&qfields::nextthink, G->time + 0.100000001f);
	// newShield.think = shield_think;
	Ent (newShield).set (&qfields::think, G->shield_think);
	// };
}

// rogue_shield.qc:70
float shield_hit (int targ, int inflictor, int, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::shield_hit, 5);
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
		return damage;
	}
	// else if(hitAngle < -90 && hitAngle > -270)
	if ((hitAngle < -90.0f) && (hitAngle > -270.0f))
	{
		// return damage;
		return damage;
	}
	// shield_spawn (targ, dir);
	qc::shield_spawn(targ, dir);
	// if(targ.shieldSoundTime < time)
	if (E(targ)->shieldSoundTime < G->time)
	{
		// sound(targ, CHAN_ITEM, "shield/hit.wav", 1, ATTN_NORM);
		qc::sound(targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(61182, "shield/hit.wav"), 1.0f, G->TRUE_);
		// targ.shieldSoundTime = time + 0.5;
		Ent (targ).set (&qfields::shieldSoundTime, G->time + 0.5f);
	}
	// if(inflictor.classname == "lava_spike")
	if (QCPP_SEQ(E(inflictor)->classname, QSTR(55219, "lava_spike")))
	{
		// save = damage * 0.70;
		save = damage * 0.699999988f;
		// return save;
		return save;
	}
	// save = damage * 0.30;
	save = damage * 0.300000012f;
	// return save;
	return save;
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
