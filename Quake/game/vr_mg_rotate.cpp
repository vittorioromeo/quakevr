// vr_mg_rotate.cpp -- the game code of QuakeC's vr_mg_rotate.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/vr_util.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles = 19;
constexpr int speed = 470;
constexpr int state = 529;
constexpr int MG_tick = 1962;
constexpr int distance = 539;
constexpr int avelocity = 22;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int origin = 10;
constexpr int use = 43;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg_rotate.qc:26
glm::vec3 MG_ModAngles (glm::vec3 a)
{
	QCPP_ENTERF(1741, 2);
	// while(a_x > 360) a_x -= 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(a.x > 360.0f)) break;
		a.x = a.x - 360.0f;
	}
	// while(a_x < 0)   a_x += 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(a.x < 0.0f)) break;
		a.x = a.x + 360.0f;
	}
	// while(a_y > 360) a_y -= 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(a.y > 360.0f)) break;
		a.y = a.y - 360.0f;
	}
	// while(a_y < 0)   a_y += 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(a.y < 0.0f)) break;
		a.y = a.y + 360.0f;
	}
	// while(a_z > 360) a_z -= 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(a.z > 360.0f)) break;
		a.z = a.z - 360.0f;
	}
	// while(a_z < 0)   a_z += 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(a.z < 0.0f)) break;
		a.z = a.z + 360.0f;
	}
	// return a;
	return QRET(a);
}

// vr_mg_rotate.qc:39
void info_rotate_axis ()
{
	QCPP_ENTERF(1742, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_rotate.qc:63
void MG_rotate_object_continuously_tick (float DeltaTime)
{
	QCPP_ENTERF(1743, 5);
	// self.angles = MG_ModAngles(self.angles + self.avelocity * DeltaTime);
	QSETV(OFS_RETURN, qc::MG_ModAngles(E(G->self)->angles + (E(G->self)->avelocity * DeltaTime)));
	QSETV3(G->self, fld::angles, 149141, QV(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_rotate.qc:67
void MG_rotate_object_tween_tick (float DeltaTime)
{
	QCPP_ENTERF(1744, 10);
	float t0;
	// self.speed += self.distance * DeltaTime;
	t0 = E(G->self)->speed + (E(G->self)->distance * DeltaTime);
	QSETF(G->self, fld::speed, 149148, t0);
	// self.speed = clamp(self.speed, 0, 1);
	F(OFS_RETURN) = qc::clamp(E(G->self)->speed, 0.0f, 1.0f);
	QSETF(G->self, fld::speed, 149154, F(OFS_RETURN));
	// if(self.speed == 0)
	if (E(G->self)->speed == 0.0f)
	{
		// self.state = RotateStateOff;
		QSETF(G->self, fld::state, 149159, 0.0f);
		// MG_RemoveFrameTickEntity(self);
		qc::MG_RemoveFrameTickEntity(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.speed == 1)
	if (E(G->self)->speed == 1.0f)
	{
		// self.state = RotateStateOn;
		QSETF(G->self, fld::state, 149167, 2.0f);
		// self.MG_tick = MG_rotate_object_continuously_tick;
		QSETI(G->self, fld::MG_tick, 149169, G->MG_rotate_object_continuously_tick);
		// self.MG_tick(DeltaTime);
		QCALLD(E(G->self)->MG_tick, DeltaTime);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.angles = MG_ModAngles(self.angles + self.avelocity * DeltaTime * self.speed);
	QSETV(OFS_RETURN, qc::MG_ModAngles(E(G->self)->angles + ((E(G->self)->avelocity * DeltaTime) * E(G->self)->speed)));
	QSETV3(G->self, fld::angles, 149182, QV(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_rotate.qc:87
void MG_rotate_object_continuously_use ()
{
	QCPP_ENTERF(1745, 3);
	float t0;
	// if(self.delay <= 0)
	if (E(G->self)->delay <= 0.0f)
	{
		// if(self.state == RotateStateOff)
		if (E(G->self)->state == 0.0f)
		{
			// self.state = RotateStateOn;
			QSETF(G->self, fld::state, 149191, 2.0f);
			// MG_RegisterFrameTickEntity(self);
			qc::MG_RegisterFrameTickEntity(G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.state = RotateStateOff;
		QSETF(G->self, fld::state, 149196, 0.0f);
		// MG_RemoveFrameTickEntity(self);
		qc::MG_RemoveFrameTickEntity(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// switch(self.state)
	t0 = E(G->self)->state;
	goto s149243;
	// self.state = RotateStateAccelUp;
s149203:
	QCPP_LOOP(6);
	QSETF(G->self, fld::state, 149203, 1.0f);
	// self.MG_tick = MG_rotate_object_tween_tick;
	QSETI(G->self, fld::MG_tick, 149205, G->MG_rotate_object_tween_tick);
	// self.distance = fabs(self.distance);
	F(OFS_RETURN) = qbi::fabs(E(G->self)->distance);
	QSETF(G->self, fld::distance, 149209, F(OFS_RETURN));
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(G->self);
	// return;
	QCPP_LEAVE(); return;
	// self.state = RotateStateDecelDown;
s149214:
	QCPP_LOOP(6);
	QSETF(G->self, fld::state, 149214, 3.0f);
	// self.MG_tick = MG_rotate_object_tween_tick;
	QSETI(G->self, fld::MG_tick, 149216, G->MG_rotate_object_tween_tick);
	// self.distance = -fabs(self.distance);
	t0 = 0.0f - qbi::fabs(E(G->self)->distance);
	QSETF(G->self, fld::distance, 149221, t0);
	// return;
	QCPP_LEAVE(); return;
	// self.state = RotateStateDecelDown;
s149224:
	QCPP_LOOP(6);
	QSETF(G->self, fld::state, 149224, 3.0f);
	// self.MG_tick = MG_rotate_object_tween_tick;
	QSETI(G->self, fld::MG_tick, 149226, G->MG_rotate_object_tween_tick);
	// self.distance = -fabs(self.distance);
	t0 = 0.0f - qbi::fabs(E(G->self)->distance);
	QSETF(G->self, fld::distance, 149231, t0);
	// return;
	QCPP_LEAVE(); return;
	// self.state = RotateStateAccelUp;
s149234:
	QCPP_LOOP(6);
	QSETF(G->self, fld::state, 149234, 1.0f);
	// self.MG_tick = MG_rotate_object_tween_tick;
	QSETI(G->self, fld::MG_tick, 149236, G->MG_rotate_object_tween_tick);
	// self.distance = fabs(self.distance);
	F(OFS_RETURN) = qbi::fabs(E(G->self)->distance);
	QSETF(G->self, fld::distance, 149240, F(OFS_RETURN));
	// return;
	QCPP_LEAVE(); return;
	// switch(self.state)
s149243:
	if (!(t0 != 0.0f)) goto s149203;
	if (t0 == 1.0f) goto s149214;
	if (t0 == 2.0f) goto s149224;
	if (t0 == 3.0f) goto s149234;
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED rotate_object_continuously (0.4 1.0 0.6) (? ? ?) (? ? ?) START_OFF 
Non-solid object that rotates continuously.
Trigger to turn on and off.
*/
// vr_mg_rotate.qc:137
void rotate_object_continuously ()
{
	QCPP_ENTERF(1746, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!self.avelocity)
	if (qvnot(E(G->self)->avelocity))
	{
		// self.avelocity = '0 30 0';
		QSETV3(G->self, fld::avelocity, 149259, glm::vec3(0.0f, 30.0f, 0.0f));
	}
	// if(self.delay > 0)
	if (E(G->self)->delay > 0.0f)
	{
		// self.distance = 1 / self.delay;
		QSETF(G->self, fld::distance, 149266, 1.0f / E(G->self)->delay);
	}
	// if(self.spawnflags & SOLID_BSP)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 149272, G->AID_PLASMA_);
		// self.solid = SOLID_BSP;
		QSETF(G->self, fld::solid, 149274, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else
		// self.movetype = MOVETYPE_NONE;
	}
	else
	{
		QSETF(G->self, fld::movetype, 149277, 0.0f);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 149279, 0.0f);
		// self.angles = '0 0 0';
	}
	QSETV3(G->self, fld::angles, 149281, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(self.pos2)
	if (!qvnot(E(G->self)->pos2))
	{
		// self.origin = self.pos2;
		QSETV3(G->self, fld::origin, 149287, E(G->self)->pos2);
		// setorigin(self, self.origin);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	}
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.use = MG_rotate_object_continuously_use;
	QSETI(G->self, fld::use, 149295, G->MG_rotate_object_continuously_use);
	// self.MG_tick = MG_rotate_object_continuously_tick;
	QSETI(G->self, fld::MG_tick, 149297, G->MG_rotate_object_continuously_tick);
	// if(self.spawnflags & START_OFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.state = RotateStateOff;
		QSETF(G->self, fld::state, 149303, 0.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// self.state = RotateStateOn;
	QSETF(G->self, fld::state, 149306, 2.0f);
	// self.speed = 1;
	QSETF(G->self, fld::speed, 149308, 1.0f);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(G->self);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_ModAngles ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::MG_ModAngles (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void info_rotate_axis ()
{
	float *const qg = qcvm->globals;
	qc::info_rotate_axis ();
	QCPP_DONEG();
}
void MG_rotate_object_continuously_tick ()
{
	float *const qg = qcvm->globals;
	qc::MG_rotate_object_continuously_tick (F(OFS_PARM0));
	QCPP_DONEG();
}
void MG_rotate_object_tween_tick ()
{
	float *const qg = qcvm->globals;
	qc::MG_rotate_object_tween_tick (F(OFS_PARM0));
	QCPP_DONEG();
}
void MG_rotate_object_continuously_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_rotate_object_continuously_use ();
	QCPP_DONEG();
}
void rotate_object_continuously ()
{
	float *const qg = qcvm->globals;
	qc::rotate_object_continuously ();
	QCPP_DONEG();
}
} // namespace qct
