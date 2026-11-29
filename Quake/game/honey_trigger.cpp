// honey_trigger.cpp -- the game code of QuakeC's honey_trigger.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int sounds = 100;
constexpr int targetname = 91;
constexpr int think1 = 520;
constexpr int use = 43;
constexpr int cnt = 519;
constexpr int nextthink = 46;
constexpr int enemy = 75;
constexpr int think = 44;
constexpr int count = 527;
constexpr int wait = 511;
constexpr int velocity_z = 18;
constexpr int touch = 42;
constexpr int distance = 539;
constexpr int speed = 470;
} // namespace fld
namespace qb
{
} // namespace qb
} // namespace

namespace qc
{

// honey_trigger.qc:2
void SPAWNFLAG_TRIGGER_SPAWN_use ()
{
	QCPP_ENTERF(8474, 7);
	// self.sounds = 0;
	QSETF(G->self, fld::sounds, 400216, 0.0f);
	// self.targetname = "";
	QSETI(G->self, fld::targetname, 400218, QSTR(53418, ""));
	// SUB_DoLater(self.think1, 0.1);
	qc::SUB_DoLater(QI(QF(E(G->self)->think1)), 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:9
void trigger_once_spawn ()
{
	QCPP_ENTERF(8475, 5);
	// self.think1 = trigger_once;
	QSETI(G->self, fld::think1, 400224, G->trigger_once);
	// self.use = SPAWNFLAG_TRIGGER_SPAWN_use;
	QSETI(G->self, fld::use, 400226, G->SPAWNFLAG_TRIGGER_SPAWN_use);
	// }
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:15
void trigger_multiple_spawn ()
{
	QCPP_ENTERF(8476, 5);
	// self.think1 = trigger_multiple;
	QSETI(G->self, fld::think1, 400229, G->trigger_multiple);
	// self.use = SPAWNFLAG_TRIGGER_SPAWN_use;
	QSETI(G->self, fld::use, 400231, G->SPAWNFLAG_TRIGGER_SPAWN_use);
	// }
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:21
void trigger_monsterjump_spawn ()
{
	QCPP_ENTERF(8477, 5);
	// self.think1 = trigger_monsterjump;
	QSETI(G->self, fld::think1, 400234, G->trigger_monsterjump);
	// self.use = SPAWNFLAG_TRIGGER_SPAWN_use;
	QSETI(G->self, fld::use, 400236, G->SPAWNFLAG_TRIGGER_SPAWN_use);
	// }
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:27
void relay_many_think ()
{
	QCPP_ENTERF(8478, 2);
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.cnt = self.cnt - 1;
	QSETF(G->self, fld::cnt, 400243, E(G->self)->cnt - 1.0f);
	// if(self.cnt > 0)
	if (E(G->self)->cnt > 0.0f)
	{
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 400250, G->time + E(G->self)->wait);
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:38
void relay_many_use ()
{
	QCPP_ENTERF(8479, 3);
	// if(self.cnt > 0) return;
	if (E(G->self)->cnt > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 400257, G->activator);
	// self.cnt = self.count;
	QSETF(G->self, fld::cnt, 400260, E(G->self)->count);
	// relay_many_think();
	qc::relay_many_think();
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_relay_many (.5 .5 .5) (-8 -8 -8) (8 8 8)
This fixed size trigger cannot be touched, it can only be fired by other events.  It can contain killtargets, targets, delays, and messages.
*/
// honey_trigger.qc:49
void trigger_relay_many ()
{
	QCPP_ENTERF(8480, 6);
	// self.use = relay_many_use;
	QSETI(G->self, fld::use, 400264, G->relay_many_use);
	// self.think = relay_many_think;
	QSETI(G->self, fld::think, 400266, G->relay_many_think);
	// if(!self.count) self.count = 3;
	if (!QI(E(G->self)->count))
	{
		QSETF(G->self, fld::count, 400270, 3.0f);
	}
	// if(!self.wait) self.wait = 1;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 400274, 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:57
void trigger_skill_use ()
{
	QCPP_ENTERF(8481, 3);
	// cvar_set ("skill", self.message);
	F(OFS_PARM1) = QF(E(G->self)->message);
	I(OFS_PARM0) = QSTR(51100, "skill");
	QCPP_BUILTIN(400279, 2, 49); // cvar_set
	// };
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:62
void target_setskill ()
{
	QCPP_ENTERF(8482, 3);
	// self.use = trigger_skill_use;
	QSETI(G->self, fld::use, 400281, G->trigger_skill_use);
	// };
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:67
void trigger_babyhop_touch ()
{
	QCPP_ENTERF(8483, 3);
	// if(other.classname != "monster_tarbaby")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53514, "monster_tarbaby"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// other.velocity_z = other.velocity_z * -1;
	QSETF(G->other, fld::velocity_z, 400290, E(G->other)->velocity.z * -1.0f);
	// }
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:76
void trigger_babyhop ()
{
	QCPP_ENTERF(8484, 3);
	// self.touch = trigger_babyhop_touch;
	QSETI(G->self, fld::touch, 400293, G->trigger_babyhop_touch);
	// InitTrigger();
	qc::InitTrigger();
	// }
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:82
void trigger_babyboost_touch ()
{
	QCPP_ENTERF(8485, 3);
	// if(other.classname != "monster_tarbaby")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53514, "monster_tarbaby"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// other.distance = self.speed;
	QSETF(G->other, fld::distance, 400302, E(G->self)->speed);
	// }
	QCPP_LEAVE(); return;
}

// honey_trigger.qc:91
void trigger_babyboost ()
{
	QCPP_ENTERF(8486, 2);
	// if(!self.speed) self.speed = 500;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 400307, 500.0f);
	}
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_babyboost_touch;
	QSETI(G->self, fld::touch, 400310, G->trigger_babyboost_touch);
	// }
	QCPP_LEAVE(); return;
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
