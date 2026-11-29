// hip_water.cpp -- the game code of QuakeC's hip_water.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int count = 527;
constexpr int origin_z = 12;
constexpr int ltime = 7;
constexpr int nextthink = 46;
constexpr int angles = 19;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int think = 44;
constexpr int cnt = 519;
constexpr int speed = 470;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// hip_water.qc:9
void bobbingwater_think ()
{
	QCPP_ENTERF(7115, 11);
	float t3;
	glm::vec3 ang;
	// self.count = self.count + self.speed * (time - self.ltime);
	t3 = E(G->self)->count + (E(G->self)->speed * (G->time - E(G->self)->ltime));
	QSETF(G->self, fld::count, 378491, t3);
	// if(self.count > 360)
	if (E(G->self)->count > 360.0f)
	{
		// self.count = self.count - 360;
		QSETF(G->self, fld::count, 378498, E(G->self)->count - 360.0f);
	}
	// ang_x = self.count;
	ang.x = E(G->self)->count;
	// ang_y = 0;
	ang.y = 0.0f;
	// ang_z = 0;
	ang.z = 0.0f;
	// makevectors(ang);
	QBUILTIN(qb::makevectors, ang);
	// self.origin_z = v_forward_z * self.cnt;
	QSETF(G->self, fld::origin_z, 378507, G->v_forward.z * E(G->self)->cnt);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 378512, G->time);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 378515, G->time + 0.0199999996f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_bobbingwater (0 .5 .8) ?
Used to emulate water.  To use, create a thin water brush and center it
on the water line of the body of water to bob.  The amount of the bob
is the depth of the brush.

"speed" is how long in seconds it takes the brush to do one full bob.
*/
// hip_water.qc:35
void func_bobbingwater ()
{
	QCPP_ENTERF(7116, 9);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 378518, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 378520, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 378522, 0.0f);
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.think = bobbingwater_think;
	QSETI(G->self, fld::think, 378527, G->bobbingwater_think);
	// self.count = 0;
	QSETF(G->self, fld::count, 378529, 0.0f);
	// self.cnt = self.size_z / 2;
	QSETF(G->self, fld::cnt, 378533, E(G->self)->size.z / 2.0f);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 4;
		QSETF(G->self, fld::speed, 378537, 4.0f);
	}
	// self.speed = 360 / self.speed;
	QSETF(G->self, fld::speed, 378541, 360.0f / E(G->self)->speed);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 378544, G->time + 0.0199999996f);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 378546, G->time);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void bobbingwater_think ()
{
	float *const qg = qcvm->globals;
	qc::bobbingwater_think ();
	QCPP_DONEG();
}
void func_bobbingwater ()
{
	float *const qg = qcvm->globals;
	qc::func_bobbingwater ();
	QCPP_DONEG();
}
} // namespace qct
