// rogue_new_ai.cpp -- the game code of QuakeC's rogue_new_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int orbitPosition = 2805;
constexpr int velocity = 16;
constexpr int origin = 10;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int think = 44;
constexpr int ltime = 7;
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// rogue_new_ai.qc:15
void ai_orbit (int destEnt, float radius, glm::vec3 offset)
{
	QCPP_ENTERF(7924, 3);
	float dist;
	glm::vec3 dir;
	// if(self.orbitPosition > 3)
	if (E(G->self)->orbitPosition > 3.0f)
	{
		// self.orbitPosition = 0;
		QSETF(G->self, fld::orbitPosition, 386985, 0.0f);
		// else if(self.orbitPosition < 0)
	}
	else if (E(G->self)->orbitPosition < 0.0f)
	{
		// self.orbitPosition = 0;
		QSETF(G->self, fld::orbitPosition, 386991, 0.0f);
	}
	// traceline (self.origin, destEnt.origin + offset, TRUE, world);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(destEnt)->origin + offset, G->TRUE_, G->world);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// setorigin(self, destEnt.origin + offset);
		QBUILTIN(qb::setorigin, G->self, E(destEnt)->origin + offset);
		// self.orbitPosition = self.orbitPosition + 1;
		QSETF(G->self, fld::orbitPosition, 387009, E(G->self)->orbitPosition + 1.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.orbitPosition == 0)
	switch (qcpp_case(E(G->self)->orbitPosition))
	{
	case 0:
		// dir = (destEnt.origin + offset) - self.origin;
		dir = (E(destEnt)->origin + offset) - E(G->self)->origin;
		// dir_x = dir_x + radius;
		dir.x = dir.x + radius;
		// else if(self.orbitPosition == 1)
		break;
	case 1:
		// dir = (destEnt.origin + offset) - self.origin;
		dir = (E(destEnt)->origin + offset) - E(G->self)->origin;
		// dir_y = dir_y + radius;
		dir.y = dir.y + radius;
		// else if(self.orbitPosition == 2)
		break;
	case 2:
		// dir = (destEnt.origin + offset) - self.origin;
		dir = (E(destEnt)->origin + offset) - E(G->self)->origin;
		// dir_x = dir_x - radius;
		dir.x = dir.x - radius;
		// else
		// dir = (destEnt.origin + offset) - self.origin;
		break;
	default:
		dir = (E(destEnt)->origin + offset) - E(G->self)->origin;
		// dir_y = dir_y - radius;
		dir.y = dir.y - radius;
		// dist = vlen(dir);
		break;
	}
	dist = qbi::vlen(dir);
	// if(dist < 8)
	if (dist < 8.0f)
	{
		// self.orbitPosition = self.orbitPosition + 1;
		QSETF(G->self, fld::orbitPosition, 387051, E(G->self)->orbitPosition + 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(dist < 50)
	if (dist < 50.0f)
	{
		// self.velocity = normalize(dir);
		QSETV(OFS_RETURN, qbi::normalize(dir));
		QSETV3(G->self, fld::velocity, 387058, QV(OFS_RETURN));
		// self.velocity = self.velocity * 150;
		QSETV3(G->self, fld::velocity, 387062, E(G->self)->velocity * 150.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.velocity = normalize(dir);
	QSETV(OFS_RETURN, qbi::normalize(dir));
	QSETV3(G->self, fld::velocity, 387067, QV(OFS_RETURN));
	// self.velocity = self.velocity * 500;
	QSETV3(G->self, fld::velocity, 387071, E(G->self)->velocity * 500.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_new_ai.qc:79
void ai_track (int destEnt, float trackSpeed)
{
	QCPP_ENTERF(7925, 6);
	glm::vec3 dir;
	// dir = destEnt.origin + destEnt.view_ofs;
	dir = E(destEnt)->origin + E(destEnt)->view_ofs;
	// dir = normalize(dir - self.origin);
	dir = qbi::normalize(dir - E(G->self)->origin);
	// self.velocity = dir * trackSpeed;
	QSETV3(G->self, fld::velocity, 387082, dir * trackSpeed);
	// };
	QCPP_LEAVE(); return;
}

// rogue_new_ai.qc:92
void AccelerateGib (int gibname, float)
{
	QCPP_ENTERF(7926, 1);
	float offset1;
	int new_, t0, t1;
	// new = spawn();
	new_ = QBUILTINI(qb::spawn);
	// new.origin = self.origin;
	QSETV3(new_, fld::origin, 387088, E(G->self)->origin);
	// setmodel(new, gibname);
	QBUILTIN(qb::setmodel, new_, gibname);
	// setsize(new, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, new_, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// new.velocity = -1.25 * self.velocity;
	QSETV3(new_, fld::velocity, 387099, -1.25f * E(G->self)->velocity);
	// makevectors(new.velocity);
	QBUILTIN(qb::makevectors, E(new_)->velocity);
	// offset1 = random() * 300 - 150;
	t0 = QI(qbi::random() * 300.0f);
	offset1 = QF(t0) - 150.0f;
	// new.velocity = new.velocity + v_right * offset1;
	QSETV3(new_, fld::velocity, 387109, E(new_)->velocity + (G->v_right * offset1));
	// offset1 = random() * 300 - 150;
	t0 = QI(qbi::random() * 300.0f);
	offset1 = QF(t0) - 150.0f;
	// new.velocity = new.velocity + v_up * offset1;
	QSETV3(new_, fld::velocity, 387117, E(new_)->velocity + (G->v_up * offset1));
	// new.movetype = MOVETYPE_BOUNCE;
	QSETF(new_, fld::movetype, 387119, G->MOVETYPE_BOUNCE_);
	// new.solid = SOLID_NOT;
	QSETF(new_, fld::solid, 387121, 0.0f);
	// new.avelocity_x = random()*600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(new_, fld::avelocity_x, 387125, QF(t0));
	// new.avelocity_y = random()*600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(new_, fld::avelocity_y, 387129, QF(t0));
	// new.avelocity_z = random()*600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(new_, fld::avelocity_z, 387133, QF(t0));
	// new.think = SUB_Remove;
	QSETI(new_, fld::think, 387135, G->SUB_Remove);
	// new.ltime = time;
	QSETF(new_, fld::ltime, 387137, G->time);
	// new.nextthink = time + 10 + random()*10;
	t0 = QI(G->time + 10.0f);
	t1 = QI(qbi::random() * 10.0f);
	t0 = QI(QF(t0) + QF(t1));
	QSETF(new_, fld::nextthink, 387143, QF(t0));
	// new.frame = 0;
	QSETF(new_, fld::frame, 387145, 0.0f);
	// new.flags = 0;
	QSETF(new_, fld::flags, 387147, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_new_ai.qc:123
void ViolentDeath (float gibCount)
{
	QCPP_ENTERF(7927, 2);
	// while(gibCount > 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(gibCount > 0.0f)) break;
		// AccelerateGib ("progs/gib1.mdl", (-4 * gibCount));
		qc::AccelerateGib(QSTR(53702, "progs/gib1.mdl"), -4.0f * gibCount);
		// AccelerateGib ("progs/gib2.mdl", (-6 * gibCount));
		qc::AccelerateGib(QSTR(53703, "progs/gib2.mdl"), -6.0f * gibCount);
		// AccelerateGib ("progs/gib3.mdl", (-8 * gibCount));
		qc::AccelerateGib(QSTR(53704, "progs/gib3.mdl"), -8.0f * gibCount);
		// gibCount = gibCount - 3;
		gibCount = gibCount - 3.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// rogue_new_ai.qc:134
int StartGib (int gibname)
{
	QCPP_ENTERF(7928, 1);
	float t1;
	int new_, t0;
	// new = spawn();
	new_ = QBUILTINI(qb::spawn);
	// new.origin = self.origin;
	QSETV3(new_, fld::origin, 387170, E(G->self)->origin);
	// setmodel(new, gibname);
	QBUILTIN(qb::setmodel, new_, gibname);
	// setsize(new, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, new_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// new.movetype = MOVETYPE_BOUNCE;
	QSETF(new_, fld::movetype, 387179, G->MOVETYPE_BOUNCE_);
	// new.solid = SOLID_NOT;
	QSETF(new_, fld::solid, 387181, 0.0f);
	// new.think = SUB_Remove;
	QSETI(new_, fld::think, 387183, G->SUB_Remove);
	// new.ltime = time;
	QSETF(new_, fld::ltime, 387185, G->time);
	// new.nextthink = time + 10 + random()*10;
	t0 = QI(G->time + 10.0f);
	t1 = qbi::random() * 10.0f;
	t0 = QI(QF(t0) + t1);
	QSETF(new_, fld::nextthink, 387191, QF(t0));
	// new.frame = 0;
	QSETF(new_, fld::frame, 387193, 0.0f);
	// new.flags = 0;
	QSETF(new_, fld::flags, 387195, 0.0f);
	// return new;
	return QRET(new_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ai_orbit ()
{
	float *const qg = qcvm->globals;
	qc::ai_orbit (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void ai_track ()
{
	float *const qg = qcvm->globals;
	qc::ai_track (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void AccelerateGib ()
{
	float *const qg = qcvm->globals;
	qc::AccelerateGib (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ViolentDeath ()
{
	float *const qg = qcvm->globals;
	qc::ViolentDeath (F(OFS_PARM0));
	QCPP_DONEG();
}
void StartGib ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::StartGib (I(OFS_PARM0));
}
} // namespace qct
