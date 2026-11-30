// hip_brk.cpp -- the game code of QuakeC's hip_brk.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int mangle = 497;
constexpr int angles = 19;
constexpr int classname = 28;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int model = 29;
constexpr int max_health = 79;
constexpr int blocked = 45;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int use = 43;
constexpr int origin = 10;
constexpr int cnt = 519;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// hip_brk.qc:12
void damagethreshold_killed ()
{
	QCPP_ENTERF(6485, 7);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 366191, E(G->self)->max_health);
	// activator = damage_attacker;
	G->activator = G->damage_attacker;
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 366194, 0.0f);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.takedamage = DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 366197, G->TRUE_);
	// if(!(self.spawnflags & MULTI_USE))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_brk.qc:29
void damagethreshold_pain (int, float)
{
	QCPP_ENTERF(6486, 4);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 366206, E(G->self)->max_health);
	// };
	QCPP_LEAVE(); return;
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
void trigger_damagethreshold ()
{
	QCPP_ENTERF(6487, 14);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 366210, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 366212, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.classname = "damagethreshold";
	QSETI(G->self, fld::classname, 366214, QSTR(62090, "damagethreshold"));
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 366216, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 366218, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// if(self.spawnflags & INVISIBLE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.model = string_null;
		QSETI(G->self, fld::model, 366234, G->string_null);
	}
	// if(!self.health)
	if (!QI(E(G->self)->health))
	{
		// self.health = 60;
		QSETF(G->self, fld::health, 366238, 60.0f);
	}
	// self.max_health = self.health;
	QSETF(G->self, fld::max_health, 366241, E(G->self)->health);
	// self.takedamage = DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 366243, G->TRUE_);
	// self.blocked = SUB_Null;
	QSETI(G->self, fld::blocked, 366245, G->SUB_Null);
	// self.th_pain = damagethreshold_pain;
	QSETI(G->self, fld::th_pain, 366247, G->damagethreshold_pain);
	// self.th_die  = damagethreshold_killed;
	QSETI(G->self, fld::th_die, 366249, G->damagethreshold_killed);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_breakawaywall (0 .5 .8) ?
Special walltype that removes itself when triggered.
*/
// hip_brk.qc:85
void func_breakawaywall ()
{
	QCPP_ENTERF(6488, 14);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 366253, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 366255, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.classname = "breakaway";
	QSETI(G->self, fld::classname, 366257, QSTR(62091, "breakaway"));
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 366259, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 366261, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.use = SUB_Remove;
	QSETI(G->self, fld::use, 366273, G->SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

// hip_brk.qc:101
void breakablewallwithrubble_killed ()
{
	QCPP_ENTERF(6489, 2);
	// activator = damage_attacker;
	G->activator = G->damage_attacker;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.origin = realorigin(self);
	QSETV(OFS_RETURN, qc::realorigin(G->self));
	QSETV3(G->self, fld::origin, 366280, QV(OFS_RETURN));
	// hip_rubble_use();
	qc::hip_rubble_use();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// hip_brk.qc:112
void func_breakablewallwithrubble_think ()
{
	QCPP_ENTERF(6490, 1);
	// }
	QCPP_LEAVE(); return;
}

// hip_brk.qc:128
void func_breakablewallwithrubble ()
{
	QCPP_ENTERF(6491, 3);
	// precache_model(VR_ModelOr("progs/rubble1.mdl", "progs/vr_rock1.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62092, "progs/rubble1.mdl"), QSTR(53712, "progs/vr_rock1.mdl"))));
	// precache_model(VR_ModelOr("progs/rubble2.mdl", "progs/vr_rock2.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62093, "progs/rubble2.mdl"), QSTR(53713, "progs/vr_rock2.mdl"))));
	// precache_model(VR_ModelOr("progs/rubble3.mdl", "progs/vr_rock3.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62094, "progs/rubble3.mdl"), QSTR(53714, "progs/vr_rock3.mdl"))));
	// precache_sound("zombie/z_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 366305, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 366307, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.classname = "breakablewallwithrubble";
	QSETI(G->self, fld::classname, 366309, QSTR(54300, "breakablewallwithrubble"));
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 366311, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 366313, 0.0f);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// if(!self.health)
	if (!QI(E(G->self)->health))
	{
		// self.health = 10;
		QSETF(G->self, fld::health, 366327, 10.0f);
	}
	// self.takedamage = DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 366329, G->TRUE_);
	// self.blocked = SUB_Null;
	QSETI(G->self, fld::blocked, 366331, G->SUB_Null);
	// self.th_pain = SUB_NullPain;
	QSETI(G->self, fld::th_pain, 366333, G->SUB_NullPain);
	// self.th_die  = breakablewallwithrubble_killed;
	QSETI(G->self, fld::th_die, 366335, G->breakablewallwithrubble_killed);
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 366337, 0.0f);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void damagethreshold_killed ()
{
	float *const qg = qcvm->globals;
	qc::damagethreshold_killed ();
	QCPP_DONEG();
}
void damagethreshold_pain ()
{
	float *const qg = qcvm->globals;
	qc::damagethreshold_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void trigger_damagethreshold ()
{
	float *const qg = qcvm->globals;
	qc::trigger_damagethreshold ();
	QCPP_DONEG();
}
void func_breakawaywall ()
{
	float *const qg = qcvm->globals;
	qc::func_breakawaywall ();
	QCPP_DONEG();
}
void breakablewallwithrubble_killed ()
{
	float *const qg = qcvm->globals;
	qc::breakablewallwithrubble_killed ();
	QCPP_DONEG();
}
void func_breakablewallwithrubble_think ()
{
	float *const qg = qcvm->globals;
	qc::func_breakablewallwithrubble_think ();
	QCPP_DONEG();
}
void func_breakablewallwithrubble ()
{
	float *const qg = qcvm->globals;
	qc::func_breakablewallwithrubble ();
	QCPP_DONEG();
}
} // namespace qct
