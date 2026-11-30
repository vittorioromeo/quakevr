// vr_mg_func_bob.cpp -- the game code of QuakeC's vr_mg_func_bob.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/combat.h"
#include "gview/vr_mg_func_bob.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int avelocity_x = 22;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int setmodel = 4;
} // namespace qb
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_func_bob.qc:25
glm::vec3 MG_func_bob_GetPositionForAngle (float an)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_bob_GetPositionForAngle, 7);
	const Ent self = game::self ();
	float dd, ddc;
	glm::vec3 offs;
	// self.count += (an);
	self.set (&qfields::count, self->count + an);
	// self.count = MG_mod(self.count, 360);
	F(OFS_RETURN) = qc::MG_mod(self->count, 360.0f);
	self.set (&qfields::count, F(OFS_RETURN));
	// float dd = MG_sin(self.count);
	dd = qc::MG_sin(self->count);
	// vector offs = self.dest * dd;
	offs = self->dest * dd;
	// if(self.dest2)
	if (!qvnot(self->dest2))
	{
		// float ddc = MG_cos(self.count);
		ddc = qc::MG_cos(self->count);
		// offs+= (self.dest2 * ddc);
		offs = offs + (self->dest2 * ddc);
	}
	// return offs;
	return offs;
}

// vr_mg_func_bob.qc:40
void MG_func_bob_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_bob_blocked, 3);
	// if(self.attack_finished > time) return;
	if (E(G->self)->attack_finished > G->time)
	{
		return;
	}
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg);
	// self.attack_finished = time + 0.5;
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	// }
}

// vr_mg_func_bob.qc:53
void MG_func_bob_tick (float dt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_bob_tick, 3);
	const Ent self = game::self ();
	glm::vec3 offs;
	// vector offs = MG_func_bob_GetPositionForAngle(self.avelocity_x * dt);
	offs = qc::MG_func_bob_GetPositionForAngle(self->avelocity.x * dt);
	// setorigin(self, offs);
	QBUILTIN(qb::setorigin, G->self, offs);
	// }
}

// vr_mg_func_bob.qc:59
void MG_func_bob_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_bob_think, 3);
	const Ent self = game::self ();
	glm::vec3 offs, diff;
	// vector offs = MG_func_bob_GetPositionForAngle(self.avelocity_x * FUNC_BOB_THINKINTERVAL);
	offs = qc::MG_func_bob_GetPositionForAngle(self->avelocity.x * G->VR_MELEE_FREE_GRIP_);
	// vector diff = offs - self.origin;
	diff = offs - self->origin;
	// self.velocity = diff * (1/FUNC_BOB_THINKINTERVAL);
	self.set (&qfields::velocity, diff * 20.0f);
	// self.nextthink = self.ltime + FUNC_BOB_THINKINTERVAL;
	self.set (&qfields::nextthink, self->ltime + G->VR_MELEE_FREE_GRIP_);
	// }
}

// vr_mg_func_bob.qc:68
void MG_func_bob_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_bob_use, 3);
	const Ent self = game::self ();
	// if(self.state)
	if (self->state != 0.0f)
	{
		// if(self.solid)
		if (self->solid != 0.0f)
		{
			// self.velocity = '0 0 0';
			self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.nextthink = -1;
			self.set (&qfields::nextthink, -1.0f);
			// else
			// MG_RemoveFrameTickEntity(self);
		}
		else
		{
			qc::MG_RemoveFrameTickEntity(G->self.ofs ());
			// else
			// if(self.solid)
		}
	}
	else if (self->solid != 0.0f)
	{
		// MG_func_bob_think();
		qc::MG_func_bob_think();
		// else
		// MG_RegisterFrameTickEntity(self);
	}
	else
	{
		qc::MG_RegisterFrameTickEntity(G->self.ofs ());
		// self.state = 1 - self.state;
	}
	self.set (&qfields::state, 1.0f - self->state);
	// }
}

// vr_mg_func_bob.qc:96
void func_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_bob, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		return;
	}
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// if(!self.dest) self.dest = '0 0 64';
	if (qvnot(self->dest))
	{
		self.set (&qfields::dest, glm::vec3(0.0f, 0.0f, 64.0f));
	}
	// if(!self.wait) self.wait = 10;
	if (!QI(self->wait))
	{
		self.set (&qfields::wait, 10.0f);
	}
	// if(!self.dmg) self.dmg = 1;
	if (!QI(self->dmg))
	{
		self.set (&qfields::dmg, 1.0f);
	}
	// self.avelocity_x = 360 / self.wait;
	QSETF(G->self, fld::avelocity_x, 148777, 360.0f / self->wait);
	// self.count = 360 * self.delay;
	self.set (&qfields::count, 360.0f * self->delay);
	// self.use = MG_func_bob_use;
	self.set (&qfields::use, G->MG_func_bob_use);
	// self.MG_tick = MG_func_bob_tick;
	self.set (&qfields::MG_tick, G->MG_func_bob_tick);
	// self.think = MG_func_bob_think;
	self.set (&qfields::think, G->MG_func_bob_think);
	// self.blocked = MG_func_bob_blocked;
	self.set (&qfields::blocked, G->MG_func_bob_blocked);
	// if(self.spawnflags & FUNC_BOB_NONSOLID)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.movetype = MOVETYPE_NONE;
		self.set (&qfields::movetype, 0.0f);
		// self.solid = SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// else
		// self.movetype = MOVETYPE_PUSH;
	}
	else
	{
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.solid = SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setorigin(self, self.origin); // link after setting collision type, even while stopped
	}
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// if(self.spawnflags & FUNC_BOB_START_ON)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// MG_func_bob_use();
		qc::MG_func_bob_use();
	}
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_func_bob_GetPositionForAngle ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::MG_func_bob_GetPositionForAngle (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void MG_func_bob_blocked ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_bob_blocked ();
	QCPP_DONEG();
}
void MG_func_bob_tick ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_bob_tick (F(OFS_PARM0));
	QCPP_DONEG();
}
void MG_func_bob_think ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_bob_think ();
	QCPP_DONEG();
}
void MG_func_bob_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_bob_use ();
	QCPP_DONEG();
}
void func_bob ()
{
	float *const qg = qcvm->globals;
	qc::func_bob ();
	QCPP_DONEG();
}
} // namespace qct
