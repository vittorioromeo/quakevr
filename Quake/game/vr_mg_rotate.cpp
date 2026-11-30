// vr_mg_rotate.cpp -- the game code of QuakeC's vr_mg_rotate.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/vr_util.h"
#include "gview/vr_mg_rotate.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles = 19;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_ModAngles = 1741;
constexpr int info_rotate_axis = 1742;
constexpr int MG_rotate_object_continuously_tick = 1743;
constexpr int MG_rotate_object_tween_tick = 1744;
constexpr int MG_rotate_object_continuously_use = 1745;
constexpr int rotate_object_continuously = 1746;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_rotate.qc:26
glm::vec3 MG_ModAngles (glm::vec3 a)
{
	const FnFrame frame (fnum::MG_ModAngles, 2);
	// while(a_x > 360) a_x -= 360;
	for (;;)
	{
		frame.loop (2);
		if (!(a.x > 360.0f)) break;
		a.x = a.x - 360.0f;
	}
	// while(a_x < 0)   a_x += 360;
	for (;;)
	{
		frame.loop (2);
		if (!(a.x < 0.0f)) break;
		a.x = a.x + 360.0f;
	}
	// while(a_y > 360) a_y -= 360;
	for (;;)
	{
		frame.loop (2);
		if (!(a.y > 360.0f)) break;
		a.y = a.y - 360.0f;
	}
	// while(a_y < 0)   a_y += 360;
	for (;;)
	{
		frame.loop (2);
		if (!(a.y < 0.0f)) break;
		a.y = a.y + 360.0f;
	}
	// while(a_z > 360) a_z -= 360;
	for (;;)
	{
		frame.loop (2);
		if (!(a.z > 360.0f)) break;
		a.z = a.z - 360.0f;
	}
	// while(a_z < 0)   a_z += 360;
	for (;;)
	{
		frame.loop (2);
		if (!(a.z < 0.0f)) break;
		a.z = a.z + 360.0f;
	}
	// return a;
	return a;
}

// vr_mg_rotate.qc:39
void info_rotate_axis ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_rotate_axis, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// }
}

// vr_mg_rotate.qc:63
void MG_rotate_object_continuously_tick (float DeltaTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_rotate_object_continuously_tick, 5);
	const Ent self = game::self ();
	// self.angles = MG_ModAngles(self.angles + self.avelocity * DeltaTime);
	QSETV(OFS_RETURN, qc::MG_ModAngles(self->angles + (self->avelocity * DeltaTime)));
	self.set (&qfields::angles, QV(OFS_RETURN));
	// }
}

// vr_mg_rotate.qc:67
void MG_rotate_object_tween_tick (float DeltaTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_rotate_object_tween_tick, 10);
	float t0;
	// self.speed += self.distance * DeltaTime;
	t0 = E(G->self)->speed + (E(G->self)->distance * DeltaTime);
	game::self ().set (&qfields::speed, t0);
	// self.speed = clamp(self.speed, 0, 1);
	F(OFS_RETURN) = qc::clamp(E(G->self)->speed, 0.0f, 1.0f);
	game::self ().set (&qfields::speed, F(OFS_RETURN));
	// if(self.speed == 0)
	if (E(G->self)->speed == 0.0f)
	{
		// self.state = RotateStateOff;
		game::self ().set (&qfields::state, 0.0f);
		// MG_RemoveFrameTickEntity(self);
		qc::MG_RemoveFrameTickEntity(G->self.ofs ());
		// return;
		return;
	}
	// if(self.speed == 1)
	if (E(G->self)->speed == 1.0f)
	{
		// self.state = RotateStateOn;
		game::self ().set (&qfields::state, 2.0f);
		// self.MG_tick = MG_rotate_object_continuously_tick;
		game::self ().set (&qfields::MG_tick, G->MG_rotate_object_continuously_tick);
		// self.MG_tick(DeltaTime);
		QCALLD(E(G->self)->MG_tick, DeltaTime);
		// return;
		return;
	}
	// self.angles = MG_ModAngles(self.angles + self.avelocity * DeltaTime * self.speed);
	QSETV(OFS_RETURN, qc::MG_ModAngles(E(G->self)->angles + ((E(G->self)->avelocity * DeltaTime) * E(G->self)->speed)));
	QSETV3(G->self, fld::angles, 149182, QV(OFS_RETURN));
	// }
}

// vr_mg_rotate.qc:87
void MG_rotate_object_continuously_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_rotate_object_continuously_use, 3);
	const Ent self = game::self ();
	float t0;
	// if(self.delay <= 0)
	if (self->delay <= 0.0f)
	{
		// if(self.state == RotateStateOff)
		if (self->state == 0.0f)
		{
			// self.state = RotateStateOn;
			self.set (&qfields::state, 2.0f);
			// MG_RegisterFrameTickEntity(self);
			qc::MG_RegisterFrameTickEntity(G->self.ofs ());
			// return;
			return;
		}
		// self.state = RotateStateOff;
		self.set (&qfields::state, 0.0f);
		// MG_RemoveFrameTickEntity(self);
		qc::MG_RemoveFrameTickEntity(G->self.ofs ());
		// return;
		return;
	}
	// switch(self.state)
	t0 = self->state;
	goto s149243;
	// self.state = RotateStateAccelUp;
s149203:
	frame.loop (6);
	self.set (&qfields::state, 1.0f);
	// self.MG_tick = MG_rotate_object_tween_tick;
	self.set (&qfields::MG_tick, G->MG_rotate_object_tween_tick);
	// self.distance = fabs(self.distance);
	F(OFS_RETURN) = qbi::fabs(self->distance);
	self.set (&qfields::distance, F(OFS_RETURN));
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(G->self.ofs ());
	// return;
	return;
	// self.state = RotateStateDecelDown;
s149214:
	frame.loop (6);
	self.set (&qfields::state, 3.0f);
	// self.MG_tick = MG_rotate_object_tween_tick;
	self.set (&qfields::MG_tick, G->MG_rotate_object_tween_tick);
	// self.distance = -fabs(self.distance);
	t0 = 0.0f - qbi::fabs(self->distance);
	self.set (&qfields::distance, t0);
	// return;
	return;
	// self.state = RotateStateDecelDown;
s149224:
	frame.loop (6);
	self.set (&qfields::state, 3.0f);
	// self.MG_tick = MG_rotate_object_tween_tick;
	self.set (&qfields::MG_tick, G->MG_rotate_object_tween_tick);
	// self.distance = -fabs(self.distance);
	t0 = 0.0f - qbi::fabs(self->distance);
	self.set (&qfields::distance, t0);
	// return;
	return;
	// self.state = RotateStateAccelUp;
s149234:
	frame.loop (6);
	self.set (&qfields::state, 1.0f);
	// self.MG_tick = MG_rotate_object_tween_tick;
	self.set (&qfields::MG_tick, G->MG_rotate_object_tween_tick);
	// self.distance = fabs(self.distance);
	F(OFS_RETURN) = qbi::fabs(self->distance);
	self.set (&qfields::distance, F(OFS_RETURN));
	// return;
	return;
	// switch(self.state)
s149243:
	if (!(t0 != 0.0f)) goto s149203;
	if (t0 == 1.0f) goto s149214;
	if (t0 == 2.0f) goto s149224;
	if (t0 == 3.0f) goto s149234;
	// }
}

/*QUAKED rotate_object_continuously (0.4 1.0 0.6) (? ? ?) (? ? ?) START_OFF 
Non-solid object that rotates continuously.
Trigger to turn on and off.
*/
// vr_mg_rotate.qc:137
void rotate_object_continuously ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_object_continuously, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		return;
	}
	// if(!self.avelocity)
	if (qvnot(self->avelocity))
	{
		// self.avelocity = '0 30 0';
		self.set (&qfields::avelocity, glm::vec3(0.0f, 30.0f, 0.0f));
	}
	// if(self.delay > 0)
	if (self->delay > 0.0f)
	{
		// self.distance = 1 / self.delay;
		self.set (&qfields::distance, 1.0f / self->delay);
	}
	// if(self.spawnflags & SOLID_BSP)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = MOVETYPE_PUSH;
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.solid = SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else
		// self.movetype = MOVETYPE_NONE;
	}
	else
	{
		self.set (&qfields::movetype, 0.0f);
		// self.solid = SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// self.angles = '0 0 0';
	}
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(self.pos2)
	if (!qvnot(self->pos2))
	{
		// self.origin = self.pos2;
		self.set (&qfields::origin, self->pos2);
		// setorigin(self, self.origin);
		QBUILTIN(qb::setorigin, G->self, self->origin);
	}
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// self.use = MG_rotate_object_continuously_use;
	self.set (&qfields::use, G->MG_rotate_object_continuously_use);
	// self.MG_tick = MG_rotate_object_continuously_tick;
	self.set (&qfields::MG_tick, G->MG_rotate_object_continuously_tick);
	// if(self.spawnflags & START_OFF)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.state = RotateStateOff;
		self.set (&qfields::state, 0.0f);
		// }
		return;
	}
	// self.state = RotateStateOn;
	self.set (&qfields::state, 2.0f);
	// self.speed = 1;
	self.set (&qfields::speed, 1.0f);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(G->self.ofs ());
	// }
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
