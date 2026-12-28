// honey_trigger.cpp -- the game code of QuakeC's honey_trigger.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "gview/honey_trigger.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int velocity_z = 18;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int SPAWNFLAG_TRIGGER_SPAWN_use = 8474;
constexpr int trigger_once_spawn = 8475;
constexpr int trigger_multiple_spawn = 8476;
constexpr int trigger_monsterjump_spawn = 8477;
constexpr int relay_many_think = 8478;
constexpr int relay_many_use = 8479;
constexpr int trigger_relay_many = 8480;
constexpr int trigger_skill_use = 8481;
constexpr int target_setskill = 8482;
constexpr int trigger_babyhop_touch = 8483;
constexpr int trigger_babyhop = 8484;
constexpr int trigger_babyboost_touch = 8485;
constexpr int trigger_babyboost = 8486;
constexpr int trigger_multiple = 2644;
constexpr int trigger_once = 2645;
constexpr int trigger_monsterjump = 2673;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm skill {51107}; // "skill"
} // namespace qstr
using game::Ent;
using game::FnFrame;
} // namespace

namespace qc
{

// honey_trigger.qc:2
void SPAWNFLAG_TRIGGER_SPAWN_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SPAWNFLAG_TRIGGER_SPAWN_use);
	game::self ().set (&qfields::sounds, 0.0f);
	game::self ().set (&qfields::targetname, qstr::empty);
	qc::SUB_DoLater (game::Fn (QI (E (G->self)->think1.bits ())), 0.100000001f);
}

// honey_trigger.qc:9
void trigger_once_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_once_spawn);
	self.set (&qfields::think1, game::Fn (fnum::trigger_once));
	self.set (&qfields::use, game::Fn (fnum::SPAWNFLAG_TRIGGER_SPAWN_use));
}

// honey_trigger.qc:15
void trigger_multiple_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_multiple_spawn);
	self.set (&qfields::think1, game::Fn (fnum::trigger_multiple));
	self.set (&qfields::use, game::Fn (fnum::SPAWNFLAG_TRIGGER_SPAWN_use));
}

// honey_trigger.qc:21
void trigger_monsterjump_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_monsterjump_spawn);
	self.set (&qfields::think1, game::Fn (fnum::trigger_monsterjump));
	self.set (&qfields::use, game::Fn (fnum::SPAWNFLAG_TRIGGER_SPAWN_use));
}

// honey_trigger.qc:27
void relay_many_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::relay_many_think);
	const Ent self = game::self ();
	G->activator = self->enemy;
	qc::SUB_UseTargets ();
	self.set (&qfields::cnt, self->cnt - 1.0f);
	if (self->cnt > 0.0f)
	{
		self.set (&qfields::nextthink, G->time + self->wait);
	}
}

// honey_trigger.qc:38
void relay_many_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::relay_many_use);
	const Ent self = game::self ();
	if (self->cnt > 0.0f)
	{
		return;
	}
	self.set (&qfields::enemy, G->activator);
	self.set (&qfields::cnt, self->count);
	qc::relay_many_think ();
}

/*QUAKED trigger_relay_many (.5 .5 .5) (-8 -8 -8) (8 8 8)
This fixed size trigger cannot be touched, it can only be fired by other events.  It can contain killtargets, targets, delays, and messages.
*/
// honey_trigger.qc:49
void trigger_relay_many (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_relay_many);
	self.set (&qfields::use, game::Fn (fnum::relay_many_use));
	self.set (&qfields::think, game::Fn (fnum::relay_many_think));
	if (!QI (self->count))
	{
		self.set (&qfields::count, 3.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 1.0f);
	}
}

// honey_trigger.qc:57
void trigger_skill_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_skill_use);
	F (OFS_PARM1) = self->message.bits ();
	I (OFS_PARM0) = qstr::skill.id ();
	QCPP_BUILTIN (400288, 2, 49); // cvar_set
}

// honey_trigger.qc:62
void target_setskill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_setskill);
	self.set (&qfields::use, game::Fn (fnum::trigger_skill_use));
}

// honey_trigger.qc:67
void trigger_babyhop_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_babyhop_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::monster_tarbaby)))
	{
		return;
	}
	QSETF (G->other, fld::velocity_z, 400299, E (G->other)->velocity.z * -1.0f);
}

// honey_trigger.qc:76
void trigger_babyhop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_babyhop);
	self.set (&qfields::touch, game::Fn (fnum::trigger_babyhop_touch));
	qc::InitTrigger (self);
}

// honey_trigger.qc:82
void trigger_babyboost_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_babyboost_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::monster_tarbaby)))
	{
		return;
	}
	G->other.set (&qfields::distance, self->speed);
}

// honey_trigger.qc:91
void trigger_babyboost (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_babyboost);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 500.0f);
	}
	qc::InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::trigger_babyboost_touch));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
