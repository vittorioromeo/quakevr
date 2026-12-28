// vr_mg_func_bob.cpp -- the game code of QuakeC's vr_mg_func_bob.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/combat.h"
#include "gview/vr_mg_func_bob.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int avelocity_x = 22;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_func_bob_GetPositionForAngle = 1728;
constexpr int MG_func_bob_blocked = 1729;
constexpr int MG_func_bob_tick = 1730;
constexpr int MG_func_bob_think = 1731;
constexpr int MG_func_bob_use = 1732;
constexpr int func_bob = 1733;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg_func_bob.qc:25
glm::vec3 MG_func_bob_GetPositionForAngle (Ent self, float an)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_bob_GetPositionForAngle);
	self.set (&qfields::count, self->count + an);
	self.set (&qfields::count, qc::MG_mod (self->count, 360.0f));
	float dd = qc::MG_sin (self->count);
	glm::vec3 offs = self->dest * dd;
	if (!qvnot (self->dest2))
	{
		float ddc = qc::MG_cos (self->count);
		offs = offs + (self->dest2 * ddc);
	}
	return offs;
}

// vr_mg_func_bob.qc:40
void MG_func_bob_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_bob_blocked);
	if (E (G->self)->attack_finished > G->time)
	{
		return;
	}
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
}

// vr_mg_func_bob.qc:53
void MG_func_bob_tick (Ent self, float dt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_bob_tick);
	glm::vec3 offs = qc::MG_func_bob_GetPositionForAngle (self, self->avelocity.x * dt);
	bi::setorigin (self, offs);
}

// vr_mg_func_bob.qc:59
void MG_func_bob_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_bob_think);
	// vector offs = MG_func_bob_GetPositionForAngle(self.avelocity_x * FUNC_BOB_THINKINTERVAL);
	glm::vec3 offs = qc::MG_func_bob_GetPositionForAngle (self, self->avelocity.x * 0.0500000007f);
	glm::vec3 diff = offs - self->origin;
	// self.velocity = diff * (1/FUNC_BOB_THINKINTERVAL);
	self.set (&qfields::velocity, diff * 20.0f);
	// self.nextthink = self.ltime + FUNC_BOB_THINKINTERVAL;
	self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
}

// vr_mg_func_bob.qc:68
void MG_func_bob_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_bob_use);
	if (self->state != 0.0f)
	{
		if (self->solid != 0.0f)
		{
			self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			self.set (&qfields::nextthink, -1.0f);
		}
		else
		{
			qc::MG_RemoveFrameTickEntity (self);
		}
	}
	else if (self->solid != 0.0f)
	{
		qc::MG_func_bob_think (self);
	}
	else
	{
		qc::MG_RegisterFrameTickEntity (self);
	}
	self.set (&qfields::state, 1.0f - self->state);
}

// vr_mg_func_bob.qc:96
void func_bob (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_bob);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return;
	}
	bi::setmodel (self, self->model);
	bi::setorigin (self, self->origin);
	if (qvnot (self->dest))
	{
		self.set (&qfields::dest, glm::vec3 (0.0f, 0.0f, 64.0f));
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 10.0f);
	}
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 1.0f);
	}
	QSETF (self, fld::avelocity_x, 148777, 360.0f / self->wait);
	self.set (&qfields::count, 360.0f * self->delay);
	self.set (&qfields::use, game::Fn (fnum::MG_func_bob_use));
	self.set (&qfields::MG_tick, game::Fn (fnum::MG_func_bob_tick));
	self.set (&qfields::think, game::Fn (fnum::MG_func_bob_think));
	self.set (&qfields::blocked, game::Fn (fnum::MG_func_bob_blocked));
	if ((float)((int)self->spawnflags & (int)qk::FUNC_BOB_NONSOLID) != 0.0f)
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self.set (&qfields::solid, qk::SOLID_NOT);
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		self.set (&qfields::solid, qk::SOLID_BSP);
		// link after setting collision type, even while stopped
	}
	bi::setorigin (self, self->origin);
	if ((float)((int)self->spawnflags & (int)qk::FUNC_BOB_START_ON) != 0.0f)
	{
		qc::MG_func_bob_use (self);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
