// vr_mg_rotate.cpp -- the game code of QuakeC's vr_mg_rotate.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/vr_util.h"
#include "gview/vr_mg_rotate.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int angles = 19;
} // namespace fld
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
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg_rotate.qc:26
glm::vec3 MG_ModAngles (glm::vec3 a)
{
	const FnFrame frame (fnum::MG_ModAngles);
	while (frame.turn () && (a.x > 360.0f))
	{
		a.x = a.x - 360.0f;
	}
	while (frame.turn () && (a.x < 0.0f))
	{
		a.x = a.x + 360.0f;
	}
	while (frame.turn () && (a.y > 360.0f))
	{
		a.y = a.y - 360.0f;
	}
	while (frame.turn () && (a.y < 0.0f))
	{
		a.y = a.y + 360.0f;
	}
	while (frame.turn () && (a.z > 360.0f))
	{
		a.z = a.z - 360.0f;
	}
	while (frame.turn () && (a.z < 0.0f))
	{
		a.z = a.z + 360.0f;
	}
	return a;
}

// vr_mg_rotate.qc:39
void info_rotate_axis (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_rotate_axis);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return;
	}
	bi::remove (self);
}

// vr_mg_rotate.qc:63
void MG_rotate_object_continuously_tick (Ent self, float DeltaTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_rotate_object_continuously_tick);
	self.set (&qfields::angles, qc::MG_ModAngles (self->angles + (self->avelocity * DeltaTime)));
}

// vr_mg_rotate.qc:67
void MG_rotate_object_tween_tick (float DeltaTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_rotate_object_tween_tick);
	game::self ().set (&qfields::speed, E (G->self)->speed + (E (G->self)->distance * DeltaTime));
	float t90 = qc::clamp (E (G->self)->speed, 0.0f, 1.0f);
	game::self ().set (&qfields::speed, t90);
	if (E (G->self)->speed == 0.0f)
	{
		game::self ().set (&qfields::state, 0.0f);
		qc::MG_RemoveFrameTickEntity (G->self);
		return;
	}
	if (E (G->self)->speed == 1.0f)
	{
		game::self ().set (&qfields::state, 2.0f);
		game::self ().set (&qfields::MG_tick, game::Fn (fnum::MG_rotate_object_continuously_tick));
		QCALLD (E (G->self)->MG_tick, DeltaTime);
		return;
	}
	QSETV (OFS_RETURN,
	       qc::MG_ModAngles (E (G->self)->angles + ((E (G->self)->avelocity * DeltaTime) * E (G->self)->speed)));
	QSETV3 (G->self, fld::angles, 149182, QV (OFS_RETURN));
}

// vr_mg_rotate.qc:87
void MG_rotate_object_continuously_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_rotate_object_continuously_use);
	if (self->delay <= 0.0f)
	{
		if (self->state == 0.0f)
		{
			self.set (&qfields::state, 2.0f);
			qc::MG_RegisterFrameTickEntity (self);
			return;
		}
		self.set (&qfields::state, 0.0f);
		qc::MG_RemoveFrameTickEntity (self);
		return;
	}
	float t0 = self->state;
	switch (qcpp_case (t0))
	{
		case 0:
			self.set (&qfields::state, 1.0f);
			self.set (&qfields::MG_tick, game::Fn (fnum::MG_rotate_object_tween_tick));
			self.set (&qfields::distance, qbi::fabs (self->distance));
			qc::MG_RegisterFrameTickEntity (self);
			return;
		case 1:
			self.set (&qfields::state, 3.0f);
			self.set (&qfields::MG_tick, game::Fn (fnum::MG_rotate_object_tween_tick));
			self.set (&qfields::distance, 0.0f - qbi::fabs (self->distance));
			return;
		case 2:
			self.set (&qfields::state, 3.0f);
			self.set (&qfields::MG_tick, game::Fn (fnum::MG_rotate_object_tween_tick));
			self.set (&qfields::distance, 0.0f - qbi::fabs (self->distance));
			return;
		case 3:
			self.set (&qfields::state, 1.0f);
			self.set (&qfields::MG_tick, game::Fn (fnum::MG_rotate_object_tween_tick));
			self.set (&qfields::distance, qbi::fabs (self->distance));
			return;
	}
}

/*QUAKED rotate_object_continuously (0.4 1.0 0.6) (? ? ?) (? ? ?) START_OFF 
Non-solid object that rotates continuously.
Trigger to turn on and off.
*/
// vr_mg_rotate.qc:137
void rotate_object_continuously (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_object_continuously);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return;
	}
	if (qvnot (self->avelocity))
	{
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 30.0f, 0.0f));
	}
	if (self->delay > 0.0f)
	{
		self.set (&qfields::distance, 1.0f / self->delay);
	}
	if ((float)((int)self->spawnflags & (int)qk::SOLID_BSP) != 0.0f)
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		self.set (&qfields::solid, qk::SOLID_BSP);
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self.set (&qfields::solid, qk::SOLID_NOT);
	}
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!qvnot (self->pos2))
	{
		self.set (&qfields::origin, self->pos2);
		bi::setorigin (self, self->origin);
	}
	bi::setmodel (self, self->model);
	self.set (&qfields::use, game::Fn (fnum::MG_rotate_object_continuously_use));
	self.set (&qfields::MG_tick, game::Fn (fnum::MG_rotate_object_continuously_tick));
	if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		self.set (&qfields::state, 0.0f);
		return;
	}
	self.set (&qfields::state, 2.0f);
	self.set (&qfields::speed, 1.0f);
	qc::MG_RegisterFrameTickEntity (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
