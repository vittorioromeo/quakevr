// hip_water.cpp -- the game code of QuakeC's hip_water.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "gview/hip_water.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int bobbingwater_think = 7115;
constexpr int func_bobbingwater = 7116;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// hip_water.qc:9
void bobbingwater_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bobbingwater_think, 11);
	const Ent self = game::self ();
	float t3;
	glm::vec3 ang;
	// self.count = self.count + self.speed * (time - self.ltime);
	t3 = self->count + (self->speed * (G->time - self->ltime));
	self.set (&qfields::count, t3);
	// if(self.count > 360)
	if (self->count > 360.0f)
	{
		// self.count = self.count - 360;
		self.set (&qfields::count, self->count - 360.0f);
	}
	// ang_x = self.count;
	ang.x = self->count;
	// ang_y = 0;
	ang.y = 0.0f;
	// ang_z = 0;
	ang.z = 0.0f;
	// makevectors(ang);
	QBUILTIN(qb::makevectors, ang);
	// self.origin_z = v_forward_z * self.cnt;
	QSETF(G->self, fld::origin_z, 378516, G->v_forward.z * self->cnt);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::func_bobbingwater, 9);
	const Ent self = game::self ();
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// self.think = bobbingwater_think;
	self.set (&qfields::think, G->bobbingwater_think);
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// self.cnt = self.size_z / 2;
	self.set (&qfields::cnt, self->size.z / 2.0f);
	// if(!self.speed)
	if (!QI(self->speed))
	{
		// self.speed = 4;
		self.set (&qfields::speed, 4.0f);
	}
	// self.speed = 360 / self.speed;
	self.set (&qfields::speed, 360.0f / self->speed);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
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
