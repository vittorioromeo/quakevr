// hip_push.cpp -- the game code of QuakeC's hip_push.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int mangle = 497;
constexpr int angles = 19;
constexpr int classname = 28;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int oldorigin = 13;
constexpr int owner = 95;
constexpr int origin = 10;
constexpr int mins = 33;
constexpr int maxs = 36;
constexpr int touch = 42;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int ftos = 23;
constexpr int dprint = 22;
constexpr int walkmove = 29;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// hip_push.qc:9
void push_use ()
{
	QCPP_ENTERF(7046, 2);
	float x, y;
	glm::vec3 delta;
	// makevectors(other.angles);
	QBUILTIN(qb::makevectors, E(G->other)->angles);
	// x = fabs(other.velocity_x);
	x = qbi::fabs(E(G->other)->velocity.x);
	// y = fabs(other.velocity_y);
	y = qbi::fabs(E(G->other)->velocity.y);
	// dprint(ftos(x));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, x));
	// dprint(", ");
	QBUILTIN(qb::dprint, QSTR(54021, ", "));
	// dprint(ftos(y));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, y));
	// if(x > y)
	if (x > y)
	{
		// dprint(" x move\n\n\n\n");
		QBUILTIN(qb::dprint, QSTR(62258, " x move\n\n\n\n"));
		// if(other.velocity_x > 0)
		if (E(G->other)->velocity.x > 0.0f)
		{
			// walkmove(0, 16 * frametime);
			QBUILTIN(qb::walkmove, 0.0f, 16.0f * G->frametime);
			// else
			// walkmove(180, 16 * frametime);
		}
		else
		{
			QBUILTIN(qb::walkmove, 180.0f, 16.0f * G->frametime);
			// else
			// dprint(" y move\n\n\n\n");
		}
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(62259, " y move\n\n\n\n"));
		// if(other.velocity_y > 0)
		if (E(G->other)->velocity.y > 0.0f)
		{
			// walkmove(90, 16 * frametime);
			QBUILTIN(qb::walkmove, 90.0f, 16.0f * G->frametime);
			// else
			// walkmove(270, 16 * frametime);
		}
		else
		{
			QBUILTIN(qb::walkmove, 270.0f, 16.0f * G->frametime);
			// delta = self.origin - self.oldorigin;
		}
	}
	delta = E(G->self)->origin - E(G->self)->oldorigin;
	// setorigin(self.owner, self.owner.oldorigin + delta);
	QBUILTIN(qb::setorigin, QF(E(G->self)->owner), E(E(G->self)->owner)->oldorigin + delta);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_pushable (0 .5 .8) ?
Pushable walls.
*/
// hip_push.qc:80
void func_pushable ()
{
	QCPP_ENTERF(7047, 14);
	int new_;
	glm::vec3 newsize;
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 375271, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 375273, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.classname = "pushablewall";
	QSETI(G->self, fld::classname, 375275, QSTR(62260, "pushablewall"));
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 375277, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 375279, G->AID_PLASMA_);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 375292, E(G->self)->origin);
	// new = spawn();
	new_ = QBUILTINI(qb::spawn);
	// new.owner = self;
	QSETI(new_, fld::owner, 375296, G->self);
	// new.mangle = self.mangle;
	QSETV3(new_, fld::mangle, 375299, E(G->self)->mangle);
	// new.angles = self.angles;
	QSETV3(new_, fld::angles, 375302, E(G->self)->angles);
	// new.classname = "pushablewallproxy";
	QSETI(new_, fld::classname, 375304, QSTR(62261, "pushablewallproxy"));
	// new.solid = SOLID_BBOX;
	QSETF(new_, fld::solid, 375306, G->VR_ATT_DAGGER_);
	// new.movetype = MOVETYPE_STEP;
	QSETF(new_, fld::movetype, 375308, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// new.origin = (self.mins + self.maxs) * 0.5 + '0 0 1';
	QSETV3(new_, fld::origin, 375315, ((E(G->self)->mins + E(G->self)->maxs) * 0.5f) + glm::vec3(0.0f, 0.0f, 1.0f));
	// newsize = (self.maxs - self.mins) * 0.5;
	newsize = (E(G->self)->maxs - E(G->self)->mins) * 0.5f;
	// new.mins = '-1 -1 0' - newsize;
	QSETV3(new_, fld::mins, 375322, glm::vec3(-1.0f, -1.0f, 0.0f) - newsize);
	// new.maxs = '1 1 -2' + newsize;
	QSETV3(new_, fld::maxs, 375325, glm::vec3(1.0f, 1.0f, -2.0f) + newsize);
	// setsize(new, new.mins, new.maxs);
	QBUILTIN(qb::setsize, new_, E(new_)->mins, E(new_)->maxs);
	// setorigin(new, new.origin);
	QBUILTIN(qb::setorigin, new_, E(new_)->origin);
	// new.oldorigin = new.origin;
	QSETV3(new_, fld::oldorigin, 375335, E(new_)->origin);
	// new.touch = push_use;
	QSETI(new_, fld::touch, 375337, G->push_use);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void push_use ()
{
	float *const qg = qcvm->globals;
	qc::push_use ();
	QCPP_DONEG();
}
void func_pushable ()
{
	float *const qg = qcvm->globals;
	qc::func_pushable ();
	QCPP_DONEG();
}
} // namespace qct
