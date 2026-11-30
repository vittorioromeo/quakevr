// vr_mg_func_bob.cpp -- the game code of QuakeC's vr_mg_func_bob.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/combat.h"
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
constexpr int attack_finished = 475;
constexpr int velocity = 16;
constexpr int nextthink = 46;
constexpr int state = 529;
constexpr int dest = 502;
constexpr int wait = 511;
constexpr int dmg = 518;
constexpr int avelocity_x = 22;
constexpr int use = 43;
constexpr int MG_tick = 1962;
constexpr int think = 44;
constexpr int blocked = 45;
constexpr int movetype = 8;
constexpr int solid = 9;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg_func_bob.qc:25
glm::vec3 MG_func_bob_GetPositionForAngle (float an)
{
	QCPP_ENTERF(1728, 7);
	float dd, ddc;
	glm::vec3 offs;
	// self.count += (an);
	QSETF(G->self, fld::count, 148669, E(G->self)->count + an);
	// self.count = MG_mod(self.count, 360);
	F(OFS_RETURN) = qc::MG_mod(E(G->self)->count, 360.0f);
	QSETF(G->self, fld::count, 148674, F(OFS_RETURN));
	// float dd = MG_sin(self.count);
	dd = qc::MG_sin(E(G->self)->count);
	// vector offs = self.dest * dd;
	offs = E(G->self)->dest * dd;
	// if(self.dest2)
	if (!qvnot(E(G->self)->dest2))
	{
		// float ddc = MG_cos(self.count);
		ddc = qc::MG_cos(E(G->self)->count);
		// offs+= (self.dest2 * ddc);
		offs = offs + (E(G->self)->dest2 * ddc);
	}
	// return offs;
	return QRET(offs);
}

// vr_mg_func_bob.qc:40
void MG_func_bob_blocked ()
{
	QCPP_ENTERF(1729, 3);
	// if(self.attack_finished > time) return;
	if (E(G->self)->attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other, G->self, G->self, E(G->self)->dmg);
	// self.attack_finished = time + 0.5;
	QSETF(G->self, fld::attack_finished, 148701, G->time + 0.5f);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_func_bob.qc:53
void MG_func_bob_tick (float dt)
{
	QCPP_ENTERF(1730, 3);
	glm::vec3 offs;
	// vector offs = MG_func_bob_GetPositionForAngle(self.avelocity_x * dt);
	offs = qc::MG_func_bob_GetPositionForAngle(E(G->self)->avelocity.x * dt);
	// setorigin(self, offs);
	QBUILTIN(qb::setorigin, G->self, offs);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_func_bob.qc:59
void MG_func_bob_think ()
{
	QCPP_ENTERF(1731, 3);
	glm::vec3 offs, diff;
	// vector offs = MG_func_bob_GetPositionForAngle(self.avelocity_x * FUNC_BOB_THINKINTERVAL);
	offs = qc::MG_func_bob_GetPositionForAngle(E(G->self)->avelocity.x * G->VR_MELEE_FREE_GRIP_);
	// vector diff = offs - self.origin;
	diff = offs - E(G->self)->origin;
	// self.velocity = diff * (1/FUNC_BOB_THINKINTERVAL);
	QSETV3(G->self, fld::velocity, 148719, diff * 20.0f);
	// self.nextthink = self.ltime + FUNC_BOB_THINKINTERVAL;
	QSETF(G->self, fld::nextthink, 148723, E(G->self)->ltime + G->VR_MELEE_FREE_GRIP_);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_func_bob.qc:68
void MG_func_bob_use ()
{
	QCPP_ENTERF(1732, 3);
	// if(self.state)
	if (E(G->self)->state != 0.0f)
	{
		// if(self.solid)
		if (E(G->self)->solid != 0.0f)
		{
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity, 148732, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.nextthink = -1;
			QSETF(G->self, fld::nextthink, 148734, -1.0f);
			// else
			// MG_RemoveFrameTickEntity(self);
		}
		else
		{
			qc::MG_RemoveFrameTickEntity(G->self);
			// else
			// if(self.solid)
		}
	}
	else if (E(G->self)->solid != 0.0f)
	{
		// MG_func_bob_think();
		qc::MG_func_bob_think();
		// else
		// MG_RegisterFrameTickEntity(self);
	}
	else
	{
		qc::MG_RegisterFrameTickEntity(G->self);
		// self.state = 1 - self.state;
	}
	QSETF(G->self, fld::state, 148749, 1.0f - E(G->self)->state);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_func_bob.qc:96
void func_bob ()
{
	QCPP_ENTERF(1733, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// if(!self.dest) self.dest = '0 0 64';
	if (qvnot(E(G->self)->dest))
	{
		QSETV3(G->self, fld::dest, 148765, glm::vec3(0.0f, 0.0f, 64.0f));
	}
	// if(!self.wait) self.wait = 10;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 148769, 10.0f);
	}
	// if(!self.dmg) self.dmg = 1;
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 148773, 1.0f);
	}
	// self.avelocity_x = 360 / self.wait;
	QSETF(G->self, fld::avelocity_x, 148777, 360.0f / E(G->self)->wait);
	// self.count = 360 * self.delay;
	QSETF(G->self, fld::count, 148781, 360.0f * E(G->self)->delay);
	// self.use = MG_func_bob_use;
	QSETI(G->self, fld::use, 148783, G->MG_func_bob_use);
	// self.MG_tick = MG_func_bob_tick;
	QSETI(G->self, fld::MG_tick, 148785, G->MG_func_bob_tick);
	// self.think = MG_func_bob_think;
	QSETI(G->self, fld::think, 148787, G->MG_func_bob_think);
	// self.blocked = MG_func_bob_blocked;
	QSETI(G->self, fld::blocked, 148789, G->MG_func_bob_blocked);
	// if(self.spawnflags & FUNC_BOB_NONSOLID)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.movetype = MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 148795, 0.0f);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 148797, 0.0f);
		// else
		// self.movetype = MOVETYPE_PUSH;
	}
	else
	{
		QSETF(G->self, fld::movetype, 148800, G->AID_PLASMA_);
		// self.solid = SOLID_BSP;
		QSETF(G->self, fld::solid, 148802, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setorigin(self, self.origin); // link after setting collision type, even while stopped
	}
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// if(self.spawnflags & FUNC_BOB_START_ON)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// MG_func_bob_use();
		qc::MG_func_bob_use();
	}
	// }
	QCPP_LEAVE(); return;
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
