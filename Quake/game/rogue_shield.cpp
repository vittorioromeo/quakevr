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
	if (E (self->owner)->shield_death_time < G->time)
	{
		self->owner.set (&qfields::shield_entity, G->world);
		bi::remove (self);
		return;
	}
	if ((E (self->owner)->shield_death_time - 0.25f) <= G->time)
	{
		self.set (&qfields::model, G->string_null);
	}
	else
	{
		bi::setorigin (self, E (self->owner)->origin);
		glm::vec3 v0 = E (self->owner)->v_angle;
		self.set (&qfields::v_angle, v0);
		v0 = E (self->owner)->angles;
		self.set (&qfields::angles, v0);
	}
	self.set (&qfields::think, game::Fn (fnum::shield_think));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_shield.qc:35
void shield_spawn (Ent shieldOwner, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::shield_spawn);
	if (E (shieldOwner)->shield_death_time > G->time)
	{
		return;
	}
	int newShield = bi::spawn ().ofs ();
	Ent (newShield).set (&qfields::owner, shieldOwner);
	Ent (newShield).set (&qfields::solid, qk::SOLID_NOT);
	Ent (newShield).set (&qfields::takedamage, qk::DAMAGE_NO);
	Ent (newShield).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (newShield).set (&qfields::classname, qstr::power_shield);
	shieldOwner.set (&qfields::shield_death_time, G->time + 0.300000012f);
	shieldOwner.set (&qfields::shield_entity, Ent (newShield));
	Ent (newShield).set (&qfields::v_angle, E (shieldOwner)->v_angle);
	Ent (newShield).set (&qfields::angles, E (shieldOwner)->angles);
	bi::setorigin (Ent (newShield), E (shieldOwner)->origin);
	bi::setmodel (Ent (newShield), qstr::progs_p_shield_mdl);
	bi::setsize (Ent (newShield), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (newShield).set (&qfields::nextthink, G->time + 0.100000001f);
	Ent (newShield).set (&qfields::think, game::Fn (fnum::shield_think));
}

// rogue_shield.qc:70
float shield_hit (Ent targ, Ent inflictor, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::shield_hit);
	glm::vec3 dir = E (inflictor)->origin - E (targ)->origin;
	float save = bi::vectoyaw (dir);
	bi::makevectors (E (targ)->angles);
	float hitAngle = save - bi::vectoyaw (G->v_forward);
	if ((hitAngle > 90.0f) && (hitAngle < 270.0f))
	{
		return damage;
	}
	if ((hitAngle < -90.0f) && (hitAngle > -270.0f))
	{
		return damage;
	}
	qc::shield_spawn (targ, dir);
	if (E (targ)->shieldSoundTime < G->time)
	{
		qc::sound (targ, qk::CHAN_ITEM, qstr::shield_hit_wav, 1.0f, qk::ATTN_NORM);
		targ.set (&qfields::shieldSoundTime, G->time + 0.5f);
	}
	if (QCPP_SEQ (E (inflictor)->classname, qstr::lava_spike))
	{
		save = damage * 0.699999988f;
		return save;
	}
	save = damage * 0.300000012f;
	return save;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
