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
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// honey_trigger.qc:2
void SPAWNFLAG_TRIGGER_SPAWN_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SPAWNFLAG_TRIGGER_SPAWN_use, 7);
	// self.sounds = 0;
	game::self ().set (&qfields::sounds, 0.0f);
	// self.targetname = "";
	game::self ().set (&qfields::targetname, game::Str (QSTR(53425, "")));
	// SUB_DoLater(self.think1, 0.1);
	qc::SUB_DoLater(QI(E(G->self)->think1.bits ()), 0.100000001f);
	// }
}

// honey_trigger.qc:9
void trigger_once_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_once_spawn, 5);
	const Ent self = game::self ();
	// self.think1 = trigger_once;
	self.set (&qfields::think1, G->trigger_once);
	// self.use = SPAWNFLAG_TRIGGER_SPAWN_use;
	self.set (&qfields::use, G->SPAWNFLAG_TRIGGER_SPAWN_use);
	// }
}

// honey_trigger.qc:15
void trigger_multiple_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_multiple_spawn, 5);
	const Ent self = game::self ();
	// self.think1 = trigger_multiple;
	self.set (&qfields::think1, G->trigger_multiple);
	// self.use = SPAWNFLAG_TRIGGER_SPAWN_use;
	self.set (&qfields::use, G->SPAWNFLAG_TRIGGER_SPAWN_use);
	// }
}

// honey_trigger.qc:21
void trigger_monsterjump_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_monsterjump_spawn, 5);
	const Ent self = game::self ();
	// self.think1 = trigger_monsterjump;
	self.set (&qfields::think1, G->trigger_monsterjump);
	// self.use = SPAWNFLAG_TRIGGER_SPAWN_use;
	self.set (&qfields::use, G->SPAWNFLAG_TRIGGER_SPAWN_use);
	// }
}

// honey_trigger.qc:27
void relay_many_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::relay_many_think, 2);
	const Ent self = game::self ();
	// activator = self.enemy;
	G->activator = self->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.cnt = self.cnt - 1;
	self.set (&qfields::cnt, self->cnt - 1.0f);
	// if(self.cnt > 0)
	if (self->cnt > 0.0f)
	{
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
	}
	// }
}

// honey_trigger.qc:38
void relay_many_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::relay_many_use, 3);
	const Ent self = game::self ();
	// if(self.cnt > 0) return;
	if (self->cnt > 0.0f)
	{
		return;
	}
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.cnt = self.count;
	self.set (&qfields::cnt, self->count);
	// relay_many_think();
	qc::relay_many_think();
	// }
}

/*QUAKED trigger_relay_many (.5 .5 .5) (-8 -8 -8) (8 8 8)
This fixed size trigger cannot be touched, it can only be fired by other events.  It can contain killtargets, targets, delays, and messages.
*/
// honey_trigger.qc:49
void trigger_relay_many ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_relay_many, 6);
	const Ent self = game::self ();
	// self.use = relay_many_use;
	self.set (&qfields::use, G->relay_many_use);
	// self.think = relay_many_think;
	self.set (&qfields::think, G->relay_many_think);
	// if(!self.count) self.count = 3;
	if (!QI(self->count))
	{
		self.set (&qfields::count, 3.0f);
	}
	// if(!self.wait) self.wait = 1;
	if (!QI(self->wait))
	{
		self.set (&qfields::wait, 1.0f);
	}
	// };
}

// honey_trigger.qc:57
void trigger_skill_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_skill_use, 3);
	const Ent self = game::self ();
	// cvar_set ("skill", self.message);
	F(OFS_PARM1) = self->message.bits ();
	I(OFS_PARM0) = QSTR(51107, "skill");
	QCPP_BUILTIN(400288, 2, 49); // cvar_set
	// };
}

// honey_trigger.qc:62
void target_setskill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_setskill, 3);
	const Ent self = game::self ();
	// self.use = trigger_skill_use;
	self.set (&qfields::use, G->trigger_skill_use);
	// };
}

// honey_trigger.qc:67
void trigger_babyhop_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_babyhop_touch, 3);
	// if(other.classname != "monster_tarbaby")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53521, "monster_tarbaby"))))
	{
		// return;
		return;
	}
	// other.velocity_z = other.velocity_z * -1;
	QSETF(G->other, fld::velocity_z, 400299, E(G->other)->velocity.z * -1.0f);
	// }
}

// honey_trigger.qc:76
void trigger_babyhop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_babyhop, 3);
	const Ent self = game::self ();
	// self.touch = trigger_babyhop_touch;
	self.set (&qfields::touch, G->trigger_babyhop_touch);
	// InitTrigger();
	qc::InitTrigger();
	// }
}

// honey_trigger.qc:82
void trigger_babyboost_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_babyboost_touch, 3);
	const Ent self = game::self ();
	// if(other.classname != "monster_tarbaby")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53521, "monster_tarbaby"))))
	{
		// return;
		return;
	}
	// other.distance = self.speed;
	Ent (G->other).set (&qfields::distance, self->speed);
	// }
}

// honey_trigger.qc:91
void trigger_babyboost ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_babyboost, 2);
	const Ent self = game::self ();
	// if(!self.speed) self.speed = 500;
	if (!QI(self->speed))
	{
		self.set (&qfields::speed, 500.0f);
	}
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_babyboost_touch;
	self.set (&qfields::touch, G->trigger_babyboost_touch);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void SPAWNFLAG_TRIGGER_SPAWN_use ()
{
	float *const qg = qcvm->globals;
	qc::SPAWNFLAG_TRIGGER_SPAWN_use ();
	QCPP_DONEG();
}
void trigger_once_spawn ()
{
	float *const qg = qcvm->globals;
	qc::trigger_once_spawn ();
	QCPP_DONEG();
}
void trigger_multiple_spawn ()
{
	float *const qg = qcvm->globals;
	qc::trigger_multiple_spawn ();
	QCPP_DONEG();
}
void trigger_monsterjump_spawn ()
{
	float *const qg = qcvm->globals;
	qc::trigger_monsterjump_spawn ();
	QCPP_DONEG();
}
void relay_many_think ()
{
	float *const qg = qcvm->globals;
	qc::relay_many_think ();
	QCPP_DONEG();
}
void relay_many_use ()
{
	float *const qg = qcvm->globals;
	qc::relay_many_use ();
	QCPP_DONEG();
}
void trigger_relay_many ()
{
	float *const qg = qcvm->globals;
	qc::trigger_relay_many ();
	QCPP_DONEG();
}
void trigger_skill_use ()
{
	float *const qg = qcvm->globals;
	qc::trigger_skill_use ();
	QCPP_DONEG();
}
void target_setskill ()
{
	float *const qg = qcvm->globals;
	qc::target_setskill ();
	QCPP_DONEG();
}
void trigger_babyhop_touch ()
{
	float *const qg = qcvm->globals;
	qc::trigger_babyhop_touch ();
	QCPP_DONEG();
}
void trigger_babyhop ()
{
	float *const qg = qcvm->globals;
	qc::trigger_babyhop ();
	QCPP_DONEG();
}
void trigger_babyboost_touch ()
{
	float *const qg = qcvm->globals;
	qc::trigger_babyboost_touch ();
	QCPP_DONEG();
}
void trigger_babyboost ()
{
	float *const qg = qcvm->globals;
	qc::trigger_babyboost ();
	QCPP_DONEG();
}
} // namespace qct
