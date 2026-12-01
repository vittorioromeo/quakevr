// hip_clock.cpp -- Hipnotic's func_clock (hip_clock.qc): a clock hand that turns with the time and fires its event as
// it passes 12. Rewritten from the mechanical translation on game_ent.h, the idiomatic layer (qcidiom3, the proof of
// concept: docs/vr-port/GAME_CPP_IDIOMS.md): typed entities, `self` a parameter, member stores, no statement numbers.
// Behaviour bit for bit as the translation (vr_systems_test 18: hipclock_test's hash; the entity state hash).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "gview/hip_clock.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames, the think references
namespace fnum
{
constexpr int clock_setpos = 6492;
constexpr int clock_think = 6493;
constexpr int clock_firstthink = 6494;
constexpr int func_clock = 6495;
} // namespace fnum
constexpr int clockStrImm = 62095; // "clock": its string immediate (the classname)

using game::Ent;
using game::FnFrame;

// The hand's angle from the time (cnt the start, count the seconds a turn): fires .event as it passes 12 (its last
// angle above this one), then turns the hand and its rotate targets.
void clockSetPos (Ent self)
{
	const FnFrame frame (fnum::clock_setpos);
	const float seconds = game::glob<QG_VIEW> ().time + self->cnt;
	float pos = seconds / self->count;
	pos = pos - qbi::floor (pos);
	const float ang = 360.0f * pos;
	if (!self.str (&qfields::event).empty () && self->ltime > ang)
	{
		const game::Str target = self->target; // (SUB_UseTargets fires self.target: the event for a moment)
		self.set (&qfields::target, self->event);
		qc::SUB_UseTargets ();
		self.set (&qfields::target, target);
	}
	self.set (&qfields::angles, ang * self->movedir);
	qc::RotateTargetsFinal (game::self ());
	self.set (&qfields::ltime, ang);
}

void clockThink (Ent self)
{
	const FnFrame frame (fnum::clock_think);
	clockSetPos (self);
	self.set (&qfields::nextthink, game::glob<QG_VIEW> ().time + 1.0f);
}

void clockFirstThink (Ent self)
{
	const FnFrame frame (fnum::clock_firstthink);
	qc::LinkRotateTargets (game::self ());
	self.set (&qfields::think, game::Fn (fnum::clock_think));
	clockThink (self);
}
namespace bi = game::bi;
} // namespace

// The table's and other files' entry points: self from the global (the callees still read it there). (The
// `// <file>.qc:<line>` line above each is the QuakeC's origin, which fgdgen.py reads a game function by.)
namespace qc
{
// hip_clock.qc:9
void clock_setpos (Ent self)
{
	clockSetPos (self);
}

// hip_clock.qc:46
void clock_think (Ent self)
{
	clockThink (self);
}

// hip_clock.qc:52
void clock_firstthink (Ent self)
{
	clockFirstThink (self);
}

/*QUAKED func_clock (0 0 0.5) (0 0 0) (32 32 32)
Creates one hand of a "clock".

Set the angle to be the direction the clock is facing.

"event" is the targetname of the entities to trigger when hand strikes 12.
"cnt" is the time to start at.
"count" is the # of seconds it takes to make a full revolution (seconds is 60, minutes 3600, hours 43200).  default is 60.
*/
// hip_clock.qc:69
void func_clock (Ent self)
{
	// (a spawn function's body stays here, its self from the global: the map keys it reads are fgdgen's)
	const FnFrame frame (fnum::func_clock);
	const float time = game::glob<QG_VIEW> ().time;
	self.set (&qfields::classname, game::Str::imm (clockStrImm));
	self.set (&qfields::think, game::Fn (fnum::clock_firstthink));
	self.set (&qfields::nextthink, time + 0.1f);
	self.set (&qfields::ltime, time);
	qc::SetMovedir (self);
	// the hand turns about the axis it faces: SetMovedir's forward, its components rotated and negated (0 - x, not
	// -x: a zero stays +0, as the QuakeC's subtraction left it)
	const glm::vec3 facing = self->movedir;
	self.set (&qfields::movedir, glm::vec3 (0.0f - facing.y, 0.0f - facing.z, 0.0f - facing.x));
	if (!game::truthy (self->count))
		self.set (&qfields::count, 60.0f);
	self.set (&qfields::cnt, self->cnt * (self->count / 12.0f));
}
} // namespace qc

// The function table's entries (OP_DONE's copy of globals 0-2 to OFS_RETURN, as every void function's thunk).
namespace qct
{
void clock_setpos ()
{
	qc::clock_setpos (game::self ());
	game::doneReturn ();
}
void clock_think ()
{
	qc::clock_think (game::self ());
	game::doneReturn ();
}
void clock_firstthink ()
{
	qc::clock_firstthink (game::self ());
	game::doneReturn ();
}
void func_clock ()
{
	qc::func_clock (game::self ());
	game::doneReturn ();
}
} // namespace qct
