// rogue_shield.cpp -- the game code of QuakeC's rogue_shield.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int shield_think = 8139;
constexpr int shield_spawn = 8140;
constexpr int shield_hit = 8141;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm lava_spike {55219}; // "lava_spike"
constexpr game::StrImm power_shield {56675}; // "power_shield"
constexpr game::StrImm progs_p_shield_mdl {53440}; // "progs/p_shield.mdl"
constexpr game::StrImm shield_hit_wav {61182}; // "shield/hit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_shield.qc:8
void shield_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::shield_think);
	glm::vec3 v0;
	// if(self.owner.shield_death_time < time)
	if (E (self->owner)->shield_death_time < G->time)
	{
		// self.owner.shield_entity = world;
		self->owner.set (&qfields::shield_entity, G->world);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if((self.owner.shield_death_time - 0.25) <= time)
	if ((E (self->owner)->shield_death_time - 0.25f) <= G->time)
	{
		// self.model = string_null;
		self.set (&qfields::model, G->string_null);
		// else
		// setorigin(self, self.owner.origin);
	}
	else
	{
		bi::setorigin (self, E (self->owner)->origin);
		// self.v_angle = self.owner.v_angle;
		v0 = E (self->owner)->v_angle;
		self.set (&qfields::v_angle, v0);
		// self.angles = self.owner.angles;
		v0 = E (self->owner)->angles;
		self.set (&qfields::angles, v0);
		// self.think = shield_think;
	}
	self.set (&qfields::think, G->shield_think);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// rogue_shield.qc:35
void shield_spawn (Ent shieldOwner, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::shield_spawn);
	int newShield;
	// if(shieldOwner.shield_death_time > time)
	if (E (shieldOwner)->shield_death_time > G->time)
	{
		// return;
		return;
	}
	// newShield = spawn();
	newShield = bi::spawn ().ofs ();
	// newShield.owner = shieldOwner;
	Ent (newShield).set (&qfields::owner, shieldOwner);
	// newShield.solid = SOLID_NOT;
	Ent (newShield).set (&qfields::solid, 0.0f);
	// newShield.takedamage = DAMAGE_NO;
	Ent (newShield).set (&qfields::takedamage, 0.0f);
	// newShield.movetype = MOVETYPE_NONE;
	Ent (newShield).set (&qfields::movetype, 0.0f);
	// newShield.classname = "power_shield";
	Ent (newShield).set (&qfields::classname, qstr::power_shield);
	// shieldOwner.shield_death_time = time + 0.3;
	shieldOwner.set (&qfields::shield_death_time, G->time + 0.300000012f);
	// shieldOwner.shield_entity = newShield;
	shieldOwner.set (&qfields::shield_entity, Ent (newShield));
	// newShield.v_angle = shieldOwner.v_angle;
	Ent (newShield).set (&qfields::v_angle, E (shieldOwner)->v_angle);
	// newShield.angles = shieldOwner.angles;
	Ent (newShield).set (&qfields::angles, E (shieldOwner)->angles);
	// setorigin(newShield, shieldOwner.origin);
	bi::setorigin (Ent (newShield), E (shieldOwner)->origin);
	// setmodel(newShield, "progs/p_shield.mdl");
	bi::setmodel (Ent (newShield), qstr::progs_p_shield_mdl);
	// setsize(newShield, '0 0 0', '0 0 0');
	bi::setsize (Ent (newShield), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// newShield.nextthink = time + 0.1;
	Ent (newShield).set (&qfields::nextthink, G->time + 0.100000001f);
	// newShield.think = shield_think;
	Ent (newShield).set (&qfields::think, G->shield_think);
	// };
}

// rogue_shield.qc:70
float shield_hit (Ent targ, Ent inflictor, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::shield_hit);
	float save, hitAngle;
	glm::vec3 dir;
	// dir = inflictor.origin - targ.origin;
	dir = E (inflictor)->origin - E (targ)->origin;
	// save = vectoyaw (dir);
	save = bi::vectoyaw (dir);
	// makevectors(targ.angles);
	bi::makevectors (E (targ)->angles);
	// hitAngle = save - vectoyaw (v_forward);
	hitAngle = save - bi::vectoyaw (G->v_forward);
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
	qc::shield_spawn (targ, dir);
	// if(targ.shieldSoundTime < time)
	if (E (targ)->shieldSoundTime < G->time)
	{
		// sound(targ, CHAN_ITEM, "shield/hit.wav", 1, ATTN_NORM);
		qc::sound (targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::shield_hit_wav, 1.0f, qk::ATTN_NORM);
		// targ.shieldSoundTime = time + 0.5;
		targ.set (&qfields::shieldSoundTime, G->time + 0.5f);
	}
	// if(inflictor.classname == "lava_spike")
	if (QCPP_SEQ (E (inflictor)->classname, qstr::lava_spike))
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
	float* const qg = qcvm->globals;
	qc::shield_think (game::self ());
	QCPP_DONEG ();
}
void shield_spawn ()
{
	float* const qg = qcvm->globals;
	qc::shield_spawn (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void shield_hit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::shield_hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
} // namespace qct
