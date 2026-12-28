// hip_brk.cpp -- the game code of QuakeC's hip_brk.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/hip_brk.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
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
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int SUB_Remove = 881;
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
	self.set (&qfields::health, self->max_health);
	G->activator = G->damage_attacker;
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	qc::SUB_UseTargets ();
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	if (!QI ((float)((int)self->spawnflags & (int)qk::MULTI_USE)))
	{
		bi::remove (G->self);
	}
}

// hip_brk.qc:29
void damagethreshold_pain (Ent self, Ent, float)
{
	const FnFrame frame (fnum::damagethreshold_pain);
	self.set (&qfields::health, self->max_health);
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
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::classname, qstr::damagethreshold);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	if ((float)((int)self->spawnflags & (int)qk::INVISIBLE) != 0.0f)
	{
		self.set (&qfields::model, G->string_null);
	}
	if (!QI (self->health))
	{
		self.set (&qfields::health, 60.0f);
	}
	self.set (&qfields::max_health, self->health);
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	self.set (&qfields::blocked, game::Fn (fnum::SUB_Null));
	self.set (&qfields::th_pain, game::Fn (fnum::damagethreshold_pain));
	self.set (&qfields::th_die, game::Fn (fnum::damagethreshold_killed));
}

/*QUAKED func_breakawaywall (0 .5 .8) ?
Special walltype that removes itself when triggered.
*/
// hip_brk.qc:85
void func_breakawaywall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_breakawaywall);
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::classname, qstr::breakaway);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	self.set (&qfields::use, game::Fn (fnum::SUB_Remove));
}

// hip_brk.qc:101
void breakablewallwithrubble_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::breakablewallwithrubble_killed);
	const Ent self = game::self ();
	G->activator = G->damage_attacker;
	qc::SUB_UseTargets ();
	self.set (&qfields::origin, qc::realorigin (G->self));
	qc::hip_rubble_use (self);
	bi::remove (G->self);
}

// hip_brk.qc:112
void func_breakablewallwithrubble_think ()
{
	const FnFrame frame (fnum::func_breakablewallwithrubble_think);
}

// hip_brk.qc:128
void func_breakablewallwithrubble (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_breakablewallwithrubble);
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
	bi::precache_sound (qstr::zombie_z_hit_wav);
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::classname, qstr::breakablewallwithrubble);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	if (!QI (self->health))
	{
		self.set (&qfields::health, 10.0f);
	}
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	self.set (&qfields::blocked, game::Fn (fnum::SUB_Null));
	self.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
	self.set (&qfields::th_die, game::Fn (fnum::breakablewallwithrubble_killed));
	self.set (&qfields::cnt, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
