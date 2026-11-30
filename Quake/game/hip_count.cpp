// hip_count.cpp -- the game code of QuakeC's hip_count.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cnt = 519;
constexpr int state = 529;
constexpr int nextthink = 46;
constexpr int aflag = 517;
constexpr int use = 43;
constexpr int think = 44;
constexpr int wait = 511;
constexpr int count = 527;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// hip_count.qc:17
void counter_think ()
{
	QCPP_ENTERF(6496, 8);
	float t0;
	int t1;
	// self.cnt = self.cnt + 1;
	QSETF(G->self, fld::cnt, 366420, E(G->self)->cnt + 1.0f);
	// if(self.spawnflags & COUNTER_RANDOM)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.state = random() * self.count;
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::state, 366429, F(OFS_RETURN) * E(G->self)->count);
		// self.state = floor(self.state) + 1;
		t0 = qbi::floor(E(G->self)->state) + 1.0f;
		QSETF(G->self, fld::state, 366434, t0);
		// else
		// self.state = self.cnt;
	}
	else
	{
		QSETF(G->self, fld::state, 366438, E(G->self)->cnt);
		// activator = other;
	}
	G->activator = G->other;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.nextthink = time + self.wait;
	QSETF(G->self, fld::nextthink, 366444, G->time + E(G->self)->wait);
	// if(self.spawnflags & COUNTER_STEP)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// counter_on_use();
		qc::counter_on_use();
	}
	// if(self.cnt >= self.count)
	if (E(G->self)->cnt >= E(G->self)->count)
	{
		// self.cnt = 0;
		QSETF(G->self, fld::cnt, 366455, 0.0f);
		// if((self.aflag) || !(self.spawnflags & COUNTER_LOOP))
		t0 = E(G->self)->aflag;
		t1 = QI(t0 != 0.0f);
		if (!t1)
		{
			t1 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
		}
		if (t0 || QF(t1))
		{
			// if(self.spawnflags & COUNTER_TOGGLE)
			if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
			{
				// counter_on_use();
				qc::counter_on_use();
				// };
				QCPP_LEAVE(); return;
			}
			// remove(self);
			QBUILTIN(qb::remove, G->self);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// hip_count.qc:56
void counter_on_use ()
{
	QCPP_ENTERF(6497, 3);
	// if((self.cnt != 0) && (self.spawnflags & COUNTER_FINISHCOUNT))
	if (E(G->self)->cnt != 0.0f && (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_))
	{
		// self.aflag = TRUE;
		QSETF(G->self, fld::aflag, 366481, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.use = counter_off_use;
	QSETI(G->self, fld::use, 366484, G->counter_off_use);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 366486, G->SUB_Null);
	// self.aflag = FALSE;
	QSETF(G->self, fld::aflag, 366488, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_count.qc:69
void counter_off_use ()
{
	QCPP_ENTERF(6498, 6);
	// self.aflag = FALSE;
	QSETF(G->self, fld::aflag, 366491, 0.0f);
	// if(self.spawnflags & COUNTER_TOGGLE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.use = counter_on_use;
		QSETI(G->self, fld::use, 366497, G->counter_on_use);
		// else
		// self.use = SUB_Null;
	}
	else
	{
		QSETI(G->self, fld::use, 366500, G->SUB_Null);
		// if(self.spawnflags & COUNTER_RESET)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.cnt = 0;
		QSETF(G->self, fld::cnt, 366506, 0.0f);
		// self.state = 0;
		QSETF(G->self, fld::state, 366508, 0.0f);
	}
	// self.think = counter_think;
	QSETI(G->self, fld::think, 366510, G->counter_think);
	// if(self.delay)
	if (E(G->self)->delay != 0.0f)
	{
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 366517, G->time + E(G->self)->delay);
		// };
		QCPP_LEAVE(); return;
	}
	// counter_think();
	qc::counter_think();
	// };
	QCPP_LEAVE(); return;
}

// hip_count.qc:97
float counter_GetCount (int counter)
{
	QCPP_ENTERF(6499, 3);
	// if(counter.classname == "counter")
	if (QCPP_SEQ(E(counter)->classname, QSTR(61321, "counter")))
	{
		// return counter.state;
		return QRET(E(counter)->state);
	}
	// return 0;
	return QRET(0.0f);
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
void func_counter ()
{
	QCPP_ENTERF(6500, 2);
	// if(!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 1;
		QSETF(G->self, fld::wait, 366530, 1.0f);
	}
	// self.count = floor(self.count);
	F(OFS_RETURN) = qbi::floor(E(G->self)->count);
	QSETF(G->self, fld::count, 366534, F(OFS_RETURN));
	// if(self.count <= 0)
	if (E(G->self)->count <= 0.0f)
	{
		// self.count = 10;
		QSETF(G->self, fld::count, 366539, 10.0f);
	}
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 366541, 0.0f);
	// self.state = 0;
	QSETF(G->self, fld::state, 366543, 0.0f);
	// self.classname = "counter";
	QSETI(G->self, fld::classname, 366545, QSTR(61321, "counter"));
	// self.use = counter_off_use;
	QSETI(G->self, fld::use, 366547, G->counter_off_use);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 366549, G->SUB_Null);
	// if(self.spawnflags & COUNTER_START_ON)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.think = counter_off_use;
		QSETI(G->self, fld::think, 366555, G->counter_off_use);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 366558, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_count.qc:161
void oncount_use ()
{
	QCPP_ENTERF(6501, 2);
	// if(counter_GetCount(other) == self.count)
	F(OFS_RETURN) = qc::counter_GetCount(G->other);
	if (F(OFS_RETURN) == E(G->self)->count)
	{
		// activator = other;
		G->activator = G->other;
		// SUB_UseTargets();
		qc::SUB_UseTargets();
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_oncount (0 0 0.5) (0 0 0) (16 16 16)
Must be used as the target for func_counter.  When the counter
reaches the value set by count, func_oncount triggers its targets.

"count" specifies the value to trigger on.  Default is 1.

"delay" how much time to wait before firing after being triggered.
*/
// hip_count.qc:179
void func_oncount ()
{
	QCPP_ENTERF(6502, 2);
	// self.count = floor(self.count);
	F(OFS_RETURN) = qbi::floor(E(G->self)->count);
	QSETF(G->self, fld::count, 366571, F(OFS_RETURN));
	// if(self.count <= 0)
	if (E(G->self)->count <= 0.0f)
	{
		// self.count = 1;
		QSETF(G->self, fld::count, 366576, 1.0f);
	}
	// self.classname = "oncount";
	QSETI(G->self, fld::classname, 366578, QSTR(62096, "oncount"));
	// self.use = oncount_use;
	QSETI(G->self, fld::use, 366580, G->oncount_use);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 366582, G->SUB_Null);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void counter_think ()
{
	float *const qg = qcvm->globals;
	qc::counter_think ();
	QCPP_DONEG();
}
void counter_on_use ()
{
	float *const qg = qcvm->globals;
	qc::counter_on_use ();
	QCPP_DONEG();
}
void counter_off_use ()
{
	float *const qg = qcvm->globals;
	qc::counter_off_use ();
	QCPP_DONEG();
}
void counter_GetCount ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::counter_GetCount (I(OFS_PARM0));
}
void func_counter ()
{
	float *const qg = qcvm->globals;
	qc::func_counter ();
	QCPP_DONEG();
}
void oncount_use ()
{
	float *const qg = qcvm->globals;
	qc::oncount_use ();
	QCPP_DONEG();
}
void func_oncount ()
{
	float *const qg = qcvm->globals;
	qc::func_oncount ();
	QCPP_DONEG();
}
} // namespace qct
