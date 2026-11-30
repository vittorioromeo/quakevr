// hip_clock.cpp -- the game code of QuakeC's hip_clock.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int target = 90;
constexpr int angles_x = 19;
constexpr int angles_y = 20;
constexpr int angles_z = 21;
constexpr int ltime = 7;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int classname = 28;
constexpr int movedir_x = 96;
constexpr int movedir_y = 97;
constexpr int movedir_z = 98;
constexpr int count = 527;
constexpr int cnt = 519;
} // namespace fld
namespace qb
{
} // namespace qb
} // namespace

namespace qc
{

// hip_clock.qc:9
void clock_setpos ()
{
	QCPP_ENTERF(6492, 6);
	float pos, ang, seconds;
	int t0;
	// seconds = time + self.cnt;
	seconds = G->time + E(G->self)->cnt;
	// pos = seconds / self.count;
	pos = seconds / E(G->self)->count;
	// pos = pos - floor(pos);
	pos = pos - qbi::floor(pos);
	// ang = 360 * pos;
	ang = 360.0f * pos;
	// if(self.event != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->event, I(616))))
	{
		// if(self.ltime > ang)
		if (E(G->self)->ltime > ang)
		{
			// temp = self.target;
			t0 = E(G->self)->target;
			// self.target = self.event;
			QSETI(G->self, fld::target, 366356, E(G->self)->event);
			// SUB_UseTargets();
			qc::SUB_UseTargets();
			// self.target = temp;
			QSETI(G->self, fld::target, 366359, t0);
		}
		// self.angles_x = ang * self.movedir_x;
	}
	QSETF(G->self, fld::angles_x, 366363, ang * E(G->self)->movedir.x);
	// self.angles_y = ang * self.movedir_y;
	QSETF(G->self, fld::angles_y, 366367, ang * E(G->self)->movedir.y);
	// self.angles_z = ang * self.movedir_z;
	QSETF(G->self, fld::angles_z, 366371, ang * E(G->self)->movedir.z);
	// RotateTargetsFinal();
	qc::RotateTargetsFinal();
	// self.ltime = ang;
	QSETF(G->self, fld::ltime, 366374, ang);
	// };
	QCPP_LEAVE(); return;
}

// hip_clock.qc:46
void clock_think ()
{
	QCPP_ENTERF(6493, 1);
	// clock_setpos();
	qc::clock_setpos();
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 366379, G->time + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_clock.qc:52
void clock_firstthink ()
{
	QCPP_ENTERF(6494, 1);
	// LinkRotateTargets();
	qc::LinkRotateTargets();
	// self.think = clock_think;
	QSETI(G->self, fld::think, 366383, G->clock_think);
	// clock_think();
	qc::clock_think();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_clock (0 0 0.5) (0 0 0) (32 32 32)
Creates one hand of a "clock".

Set the angle to be the direction the clock is facing.

"event" is the targetname of the entities to trigger when hand strikes 12.
"cnt" is the time to start at.
"count" is the # of seconds it takes to make a full revolution (seconds is 60, minutes 3600, hours 43200).  default is 60.
*/
// hip_clock.qc:69
void func_clock ()
{
	QCPP_ENTERF(6495, 10);
	int t3;
	glm::vec3 v0;
	// self.classname = "clock";
	QSETI(G->self, fld::classname, 366387, QSTR(62095, "clock"));
	// self.think = clock_firstthink;
	QSETI(G->self, fld::think, 366389, G->clock_firstthink);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 366392, G->time + 0.100000001f);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 366394, G->time);
	// SetMovedir();
	qc::SetMovedir();
	// temp = self.movedir;
	v0 = E(G->self)->movedir;
	// self.movedir_x = 0 - temp_y;
	QSETF(G->self, fld::movedir_x, 366399, 0.0f - v0.y);
	// self.movedir_y = 0 - temp_z;
	QSETF(G->self, fld::movedir_y, 366402, 0.0f - v0.z);
	// self.movedir_z = 0 - temp_x;
	QSETF(G->self, fld::movedir_z, 366405, 0.0f - v0.x);
	// if(!self.count)
	if (!QI(E(G->self)->count))
	{
		// self.count = 60;
		QSETF(G->self, fld::count, 366409, 60.0f);
	}
	// self.cnt = self.cnt * (self.count / 12);
	t3 = QI(E(G->self)->cnt * (E(G->self)->count / 12.0f));
	QSETF(G->self, fld::cnt, 366415, QF(t3));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void clock_setpos ()
{
	float *const qg = qcvm->globals;
	qc::clock_setpos ();
	QCPP_DONEG();
}
void clock_think ()
{
	float *const qg = qcvm->globals;
	qc::clock_think ();
	QCPP_DONEG();
}
void clock_firstthink ()
{
	float *const qg = qcvm->globals;
	qc::clock_firstthink ();
	QCPP_DONEG();
}
void func_clock ()
{
	float *const qg = qcvm->globals;
	qc::func_clock ();
	QCPP_DONEG();
}
} // namespace qct
