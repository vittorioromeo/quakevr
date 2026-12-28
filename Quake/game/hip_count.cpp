// hip_count.cpp -- the game code of QuakeC's hip_count.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "gview/hip_count.h"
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
constexpr int counter_think = 6496;
constexpr int counter_on_use = 6497;
constexpr int counter_off_use = 6498;
constexpr int counter_GetCount = 6499;
constexpr int func_counter = 6500;
constexpr int oncount_use = 6501;
constexpr int func_oncount = 6502;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm counter {61321}; // "counter"
constexpr game::StrImm oncount {62096}; // "oncount"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_count.qc:17
void counter_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::counter_think);
	const Ent self = game::self ();
	float t0;
	int t1;
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if(self.spawnflags & COUNTER_RANDOM)
	if ((float)((int)self->spawnflags & (int)qk::COUNTER_RANDOM) != 0.0f)
	{
		// self.state = random() * self.count;
		F (OFS_RETURN) = qbi::random ();
		self.set (&qfields::state, F (OFS_RETURN) * self->count);
		// self.state = floor(self.state) + 1;
		t0 = qbi::floor (self->state) + 1.0f;
		self.set (&qfields::state, t0);
		// else
		// self.state = self.cnt;
	}
	else
	{
		self.set (&qfields::state, self->cnt);
		// activator = other;
	}
	G->activator = G->other;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self.nextthink = time + self.wait;
	self.set (&qfields::nextthink, G->time + self->wait);
	// if(self.spawnflags & COUNTER_STEP)
	if ((float)((int)self->spawnflags & (int)qk::COUNTER_STEP) != 0.0f)
	{
		// counter_on_use();
		qc::counter_on_use (self);
	}
	// if(self.cnt >= self.count)
	if (self->cnt >= self->count)
	{
		// self.cnt = 0;
		self.set (&qfields::cnt, 0.0f);
		// if((self.aflag) || !(self.spawnflags & COUNTER_LOOP))
		t0 = self->aflag;
		t1 = QI (t0 != 0.0f);
		if (!t1)
		{
			t1 = QI (!(float)((int)self->spawnflags & (int)qk::COUNTER_LOOP));
		}
		if (t0 || QF (t1))
		{
			// if(self.spawnflags & COUNTER_TOGGLE)
			if ((float)((int)self->spawnflags & (int)qk::COUNTER_TOGGLE) != 0.0f)
			{
				// counter_on_use();
				qc::counter_on_use (self);
				// };
				return;
			}
			// remove(self);
			bi::remove (G->self);
		}
		// };
	}
}

// hip_count.qc:56
void counter_on_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::counter_on_use);
	// if((self.cnt != 0) && (self.spawnflags & COUNTER_FINISHCOUNT))
	if (self->cnt != 0.0f && (float)((int)self->spawnflags & (int)qk::COUNTER_FINISHCOUNT))
	{
		// self.aflag = TRUE;
		self.set (&qfields::aflag, 1.0f);
		// return;
		return;
	}
	// self.use = counter_off_use;
	self.set (&qfields::use, G->counter_off_use);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.aflag = FALSE;
	self.set (&qfields::aflag, 0.0f);
	// };
}

// hip_count.qc:69
void counter_off_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::counter_off_use);
	const Ent self = game::self ();
	// self.aflag = FALSE;
	self.set (&qfields::aflag, 0.0f);
	// if(self.spawnflags & COUNTER_TOGGLE)
	if ((float)((int)self->spawnflags & (int)qk::COUNTER_TOGGLE) != 0.0f)
	{
		// self.use = counter_on_use;
		self.set (&qfields::use, G->counter_on_use);
		// else
		// self.use = SUB_Null;
	}
	else
	{
		self.set (&qfields::use, G->SUB_Null);
		// if(self.spawnflags & COUNTER_RESET)
	}
	if ((float)((int)self->spawnflags & (int)qk::COUNTER_RESET) != 0.0f)
	{
		// self.cnt = 0;
		self.set (&qfields::cnt, 0.0f);
		// self.state = 0;
		self.set (&qfields::state, 0.0f);
	}
	// self.think = counter_think;
	self.set (&qfields::think, G->counter_think);
	// if(self.delay)
	if (self->delay != 0.0f)
	{
		// self.nextthink = time + self.delay;
		self.set (&qfields::nextthink, G->time + self->delay);
		// };
		return;
	}
	// counter_think();
	qc::counter_think ();
	// };
}

// hip_count.qc:97
float counter_GetCount (Ent counter)
{
	QCPP_VM ();
	const FnFrame frame (fnum::counter_GetCount);
	// if(counter.classname == "counter")
	if (QCPP_SEQ (E (counter)->classname, qstr::counter))
	{
		// return counter.state;
		return E (counter)->state;
	}
	// return 0;
	return 0.0f;
}

/*QUAKED func_counter (0 0 0.5) (0 0 0) (32 32 32) TOGGLE LOOP STEP RESET RANDOM FINISHCOUNT START_ON
TOGGLE causes the counter to switch between an on and off state
each time the counter is triggered.

LOOP causes the counter to repeat infinitly.  The count resets to zero
after reaching the value in "count".

STEP causes the counter to only increment when triggered.  Effectively,
this turns the counter into a relay with counting abilities.

RESET causes the counter to reset to 0 when restarted.

RANDOM causes the counter to generate random values in the range 1 to "count"
at the specified interval.

FINISHCOUNT causes the counter to continue counting until it reaches "count"
before shutting down even after being set to an off state.

START_ON causes the counter to be on when the level starts.

"count" specifies how many times to repeat the event.  If LOOP is set,
it specifies how high to count before reseting to zero.  Default is 10.

"wait"  the length of time between each trigger event. Default is 1 second.

"delay" how much time to wait before firing after being switched on.
*/
// hip_count.qc:135
void func_counter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_counter);
	// if(!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// self.count = floor(self.count);
	self.set (&qfields::count, qbi::floor (self->count));
	// if(self.count <= 0)
	if (self->count <= 0.0f)
	{
		// self.count = 10;
		self.set (&qfields::count, 10.0f);
	}
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// self.classname = "counter";
	self.set (&qfields::classname, qstr::counter);
	// self.use = counter_off_use;
	self.set (&qfields::use, G->counter_off_use);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// if(self.spawnflags & COUNTER_START_ON)
	if ((float)((int)self->spawnflags & (int)qk::COUNTER_START_ON) != 0.0f)
	{
		// self.think = counter_off_use;
		self.set (&qfields::think, G->counter_off_use);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// hip_count.qc:161
void oncount_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oncount_use);
	const Ent self = game::self ();
	// if(counter_GetCount(other) == self.count)
	F (OFS_RETURN) = qc::counter_GetCount (G->other);
	if (F (OFS_RETURN) == self->count)
	{
		// activator = other;
		G->activator = G->other;
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
	}
	// };
}

/*QUAKED func_oncount (0 0 0.5) (0 0 0) (16 16 16)
Must be used as the target for func_counter.  When the counter
reaches the value set by count, func_oncount triggers its targets.

"count" specifies the value to trigger on.  Default is 1.

"delay" how much time to wait before firing after being triggered.
*/
// hip_count.qc:179
void func_oncount (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_oncount);
	// self.count = floor(self.count);
	self.set (&qfields::count, qbi::floor (self->count));
	// if(self.count <= 0)
	if (self->count <= 0.0f)
	{
		// self.count = 1;
		self.set (&qfields::count, 1.0f);
	}
	// self.classname = "oncount";
	self.set (&qfields::classname, qstr::oncount);
	// self.use = oncount_use;
	self.set (&qfields::use, G->oncount_use);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void counter_think ()
{
	float* const qg = qcvm->globals;
	qc::counter_think ();
	QCPP_DONEG ();
}
void counter_on_use ()
{
	float* const qg = qcvm->globals;
	qc::counter_on_use (game::self ());
	QCPP_DONEG ();
}
void counter_off_use ()
{
	float* const qg = qcvm->globals;
	qc::counter_off_use ();
	QCPP_DONEG ();
}
void counter_GetCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::counter_GetCount (Ent (I (OFS_PARM0)));
}
void func_counter ()
{
	float* const qg = qcvm->globals;
	qc::func_counter (game::self ());
	QCPP_DONEG ();
}
void oncount_use ()
{
	float* const qg = qcvm->globals;
	qc::oncount_use ();
	QCPP_DONEG ();
}
void func_oncount ()
{
	float* const qg = qcvm->globals;
	qc::func_oncount (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
