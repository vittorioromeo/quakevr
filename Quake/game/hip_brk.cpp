// hip_brk.cpp -- the game code of QuakeC's hip_brk.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/hip_brk.h"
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
constexpr int damagethreshold_killed = 6485;
constexpr int damagethreshold_pain = 6486;
constexpr int trigger_damagethreshold = 6487;
constexpr int func_breakawaywall = 6488;
constexpr int breakablewallwithrubble_killed = 6489;
constexpr int func_breakablewallwithrubble_think = 6490;
constexpr int func_breakablewallwithrubble = 6491;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm breakablewallwithrubble {54300}; // "breakablewallwithrubble"
constexpr game::StrImm breakaway {62091}; // "breakaway"
constexpr game::StrImm damagethreshold {62090}; // "damagethreshold"
constexpr game::StrImm progs_rubble1_mdl {62092}; // "progs/rubble1.mdl"
constexpr game::StrImm progs_rubble2_mdl {62093}; // "progs/rubble2.mdl"
constexpr game::StrImm progs_rubble3_mdl {62094}; // "progs/rubble3.mdl"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm progs_vr_rock2_mdl {53713}; // "progs/vr_rock2.mdl"
constexpr game::StrImm progs_vr_rock3_mdl {53714}; // "progs/vr_rock3.mdl"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// hip_brk.qc:12
void damagethreshold_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::damagethreshold_killed);
	const Ent self = game::self ();
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// activator = damage_attacker;
	G->activator = G->damage_attacker;
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self.takedamage = DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// if(!(self.spawnflags & MULTI_USE))
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// remove(self);
		bi::remove (G->self);
	}
	// };
}

// hip_brk.qc:29
void damagethreshold_pain (Ent self, Ent, float)
{
	const FnFrame frame (fnum::damagethreshold_pain);
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// };
}

/*QUAKED trigger_damagethreshold (0 .5 .8) ? MULTI_USE INVISIBLE
Triggers only when a threshold of damage is exceeded.
When used in conjunction with func_breakawaywall, allows
walls that may be destroyed with a rocket blast.

MULTI_USE tells the trigger to not to remove itself after
being fired.  Allows the trigger to be used multiple times.

INVISIBLE tells the trigger to not be visible.

"health" specifies how much damage must occur before trigger fires.
Default is 60.

*/
// hip_brk.qc:49
void trigger_damagethreshold (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_damagethreshold);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.classname = "damagethreshold";
	self.set (&qfields::classname, qstr::damagethreshold);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, self.mins , self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// if(self.spawnflags & INVISIBLE)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.model = string_null;
		self.set (&qfields::model, G->string_null);
	}
	// if(!self.health)
	if (!QI (self->health))
	{
		// self.health = 60;
		self.set (&qfields::health, 60.0f);
	}
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// self.takedamage = DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.blocked = SUB_Null;
	self.set (&qfields::blocked, G->SUB_Null);
	// self.th_pain = damagethreshold_pain;
	self.set (&qfields::th_pain, G->damagethreshold_pain);
	// self.th_die  = damagethreshold_killed;
	self.set (&qfields::th_die, G->damagethreshold_killed);
	// };
}

/*QUAKED func_breakawaywall (0 .5 .8) ?
Special walltype that removes itself when triggered.
*/
// hip_brk.qc:85
void func_breakawaywall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_breakawaywall);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.classname = "breakaway";
	self.set (&qfields::classname, qstr::breakaway);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, self.mins , self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// self.use = SUB_Remove;
	self.set (&qfields::use, G->SUB_Remove);
	// };
}

// hip_brk.qc:101
void breakablewallwithrubble_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::breakablewallwithrubble_killed);
	const Ent self = game::self ();
	// activator = damage_attacker;
	G->activator = G->damage_attacker;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self.origin = realorigin(self);
	self.set (&qfields::origin, qc::realorigin (G->self));
	// hip_rubble_use();
	qc::hip_rubble_use (self);
	// remove(self);
	bi::remove (G->self);
	// };
}

// hip_brk.qc:112
void func_breakablewallwithrubble_think ()
{
	const FnFrame frame (fnum::func_breakablewallwithrubble_think);
	// }
}

// hip_brk.qc:128
void func_breakablewallwithrubble (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_breakablewallwithrubble);
	// precache_model(VR_ModelOr("progs/rubble1.mdl", "progs/vr_rock1.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
	// precache_model(VR_ModelOr("progs/rubble2.mdl", "progs/vr_rock2.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
	// precache_model(VR_ModelOr("progs/rubble3.mdl", "progs/vr_rock3.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
	// precache_sound("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.classname = "breakablewallwithrubble";
	self.set (&qfields::classname, qstr::breakablewallwithrubble);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, self.mins, self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// if(!self.health)
	if (!QI (self->health))
	{
		// self.health = 10;
		self.set (&qfields::health, 10.0f);
	}
	// self.takedamage = DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.blocked = SUB_Null;
	self.set (&qfields::blocked, G->SUB_Null);
	// self.th_pain = SUB_NullPain;
	self.set (&qfields::th_pain, G->SUB_NullPain);
	// self.th_die  = breakablewallwithrubble_killed;
	self.set (&qfields::th_die, G->breakablewallwithrubble_killed);
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void damagethreshold_killed ()
{
	float* const qg = qcvm->globals;
	qc::damagethreshold_killed ();
	QCPP_DONEG ();
}
void damagethreshold_pain ()
{
	float* const qg = qcvm->globals;
	qc::damagethreshold_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void trigger_damagethreshold ()
{
	float* const qg = qcvm->globals;
	qc::trigger_damagethreshold (game::self ());
	QCPP_DONEG ();
}
void func_breakawaywall ()
{
	float* const qg = qcvm->globals;
	qc::func_breakawaywall (game::self ());
	QCPP_DONEG ();
}
void breakablewallwithrubble_killed ()
{
	float* const qg = qcvm->globals;
	qc::breakablewallwithrubble_killed ();
	QCPP_DONEG ();
}
void func_breakablewallwithrubble_think ()
{
	float* const qg = qcvm->globals;
	qc::func_breakablewallwithrubble_think ();
	QCPP_DONEG ();
}
void func_breakablewallwithrubble ()
{
	float* const qg = qcvm->globals;
	qc::func_breakablewallwithrubble (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
