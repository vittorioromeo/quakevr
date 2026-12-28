// hip_push.cpp -- the game code of QuakeC's hip_push.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "gview/hip_push.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int push_use = 7046;
constexpr int func_pushable = 7047;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm comma_space {54021}; // ", "
constexpr game::StrImm pushablewall {62260}; // "pushablewall"
constexpr game::StrImm pushablewallproxy {62261}; // "pushablewallproxy"
constexpr game::StrImm x_move_nl_nl_nl_nl {62258}; // " x move\n\n\n\n"
constexpr game::StrImm y_move_nl_nl_nl_nl {62259}; // " y move\n\n\n\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_push.qc:9
void push_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::push_use);
	bi::makevectors (E (G->other)->angles);
	float x = qbi::fabs (E (G->other)->velocity.x);
	float y = qbi::fabs (E (G->other)->velocity.y);
	game::dprint (x, qstr::comma_space, y);
	if (x > y)
	{
		bi::dprint (qstr::x_move_nl_nl_nl_nl);
		if (E (G->other)->velocity.x > 0.0f)
		{
			bi::walkmove (0.0f, 16.0f * G->frametime);
		}
		else
		{
			bi::walkmove (180.0f, 16.0f * G->frametime);
		}
	}
	else
	{
		bi::dprint (qstr::y_move_nl_nl_nl_nl);
		if (E (G->other)->velocity.y > 0.0f)
		{
			bi::walkmove (90.0f, 16.0f * G->frametime);
		}
		else
		{
			bi::walkmove (270.0f, 16.0f * G->frametime);
		}
	}
	glm::vec3 delta = self->origin - self->oldorigin;
	bi::setorigin (self->owner, E (self->owner)->oldorigin + delta);
}

/*QUAKED func_pushable (0 .5 .8) ?
Pushable walls.
*/
// hip_push.qc:80
void func_pushable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pushable);
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::classname, qstr::pushablewall);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setmodel (self, self->model);
	bi::setorigin (self, self->origin);
	bi::setsize (self, self->mins, self->maxs);
	self.set (&qfields::oldorigin, self->origin);
	int new_ = bi::spawn ().ofs ();
	Ent (new_).set (&qfields::owner, self);
	Ent (new_).set (&qfields::mangle, self->mangle);
	Ent (new_).set (&qfields::angles, self->angles);
	Ent (new_).set (&qfields::classname, qstr::pushablewallproxy);
	Ent (new_).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (new_).set (&qfields::movetype, qk::MOVETYPE_STEP);
	Ent (new_).set (&qfields::origin, ((self->mins + self->maxs) * 0.5f) + glm::vec3 (0.0f, 0.0f, 1.0f));
	glm::vec3 newsize = (self->maxs - self->mins) * 0.5f;
	Ent (new_).set (&qfields::mins, glm::vec3 (-1.0f, -1.0f, 0.0f) - newsize);
	Ent (new_).set (&qfields::maxs, glm::vec3 (1.0f, 1.0f, -2.0f) + newsize);
	bi::setsize (Ent (new_), E (new_)->mins, E (new_)->maxs);
	bi::setorigin (Ent (new_), E (new_)->origin);
	Ent (new_).set (&qfields::oldorigin, E (new_)->origin);
	Ent (new_).set (&qfields::touch, game::Fn (fnum::push_use));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
