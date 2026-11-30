// hip_push.cpp -- the game code of QuakeC's hip_push.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "gview/hip_push.h"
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
constexpr int push_use = 7046;
constexpr int func_pushable = 7047;
} // namespace fnum
using game::FnFrame;
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_push.qc:9
void push_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::push_use);
	const Ent self = game::self ();
	float x, y;
	glm::vec3 delta;
	// makevectors(other.angles);
	bi::makevectors (E(G->other)->angles);
	// x = fabs(other.velocity_x);
	x = qbi::fabs(E(G->other)->velocity.x);
	// y = fabs(other.velocity_y);
	y = qbi::fabs(E(G->other)->velocity.y);
	// dprint(ftos(x));
	bi::dprint (bi::ftos (x));
	// dprint(", ");
	bi::dprint (QSTRS(54021, ", "));
	// dprint(ftos(y));
	bi::dprint (bi::ftos (y));
	// if(x > y)
	if (x > y)
	{
		// dprint(" x move\n\n\n\n");
		bi::dprint (QSTRS(62258, " x move\n\n\n\n"));
		// if(other.velocity_x > 0)
		if (E(G->other)->velocity.x > 0.0f)
		{
			// walkmove(0, 16 * frametime);
			bi::walkmove (0.0f, 16.0f * G->frametime);
			// else
			// walkmove(180, 16 * frametime);
		}
		else
		{
			bi::walkmove (180.0f, 16.0f * G->frametime);
			// else
			// dprint(" y move\n\n\n\n");
		}
	}
	else
	{
		bi::dprint (QSTRS(62259, " y move\n\n\n\n"));
		// if(other.velocity_y > 0)
		if (E(G->other)->velocity.y > 0.0f)
		{
			// walkmove(90, 16 * frametime);
			bi::walkmove (90.0f, 16.0f * G->frametime);
			// else
			// walkmove(270, 16 * frametime);
		}
		else
		{
			bi::walkmove (270.0f, 16.0f * G->frametime);
			// delta = self.origin - self.oldorigin;
		}
	}
	delta = self->origin - self->oldorigin;
	// setorigin(self.owner, self.owner.oldorigin + delta);
	bi::setorigin (self->owner, E(self->owner)->oldorigin + delta);
	// };
}

/*QUAKED func_pushable (0 .5 .8) ?
Pushable walls.
*/
// hip_push.qc:80
void func_pushable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pushable);
	const Ent self = game::self ();
	int new_;
	glm::vec3 newsize;
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.classname = "pushablewall";
	self.set (&qfields::classname, game::Str (QSTR(62260, "pushablewall")));
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setmodel(self, self.model);
	bi::setmodel (G->self, self->model);
	// setorigin(self, self.origin);
	bi::setorigin (G->self, self->origin);
	// setsize(self, self.mins, self.maxs);
	bi::setsize (G->self, self->mins, self->maxs);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// new = spawn();
	new_ = bi::spawn ().ofs ();
	// new.owner = self;
	Ent (new_).set (&qfields::owner, G->self);
	// new.mangle = self.mangle;
	Ent (new_).set (&qfields::mangle, self->mangle);
	// new.angles = self.angles;
	Ent (new_).set (&qfields::angles, self->angles);
	// new.classname = "pushablewallproxy";
	Ent (new_).set (&qfields::classname, game::Str (QSTR(62261, "pushablewallproxy")));
	// new.solid = SOLID_BBOX;
	Ent (new_).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// new.movetype = MOVETYPE_STEP;
	Ent (new_).set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// new.origin = (self.mins + self.maxs) * 0.5 + '0 0 1';
	Ent (new_).set (&qfields::origin, ((self->mins + self->maxs) * 0.5f) + glm::vec3(0.0f, 0.0f, 1.0f));
	// newsize = (self.maxs - self.mins) * 0.5;
	newsize = (self->maxs - self->mins) * 0.5f;
	// new.mins = '-1 -1 0' - newsize;
	Ent (new_).set (&qfields::mins, glm::vec3(-1.0f, -1.0f, 0.0f) - newsize);
	// new.maxs = '1 1 -2' + newsize;
	Ent (new_).set (&qfields::maxs, glm::vec3(1.0f, 1.0f, -2.0f) + newsize);
	// setsize(new, new.mins, new.maxs);
	bi::setsize (Ent (new_), E(new_)->mins, E(new_)->maxs);
	// setorigin(new, new.origin);
	bi::setorigin (Ent (new_), E(new_)->origin);
	// new.oldorigin = new.origin;
	Ent (new_).set (&qfields::oldorigin, E(new_)->origin);
	// new.touch = push_use;
	Ent (new_).set (&qfields::touch, G->push_use);
	// };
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
