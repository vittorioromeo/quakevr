// rogue_new_ai.cpp -- the game code of QuakeC's rogue_new_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "gview/rogue_new_ai.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ai_orbit = 7924;
constexpr int ai_track = 7925;
constexpr int AccelerateGib = 7926;
constexpr int ViolentDeath = 7927;
constexpr int StartGib = 7928;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// rogue_new_ai.qc:15
void ai_orbit (Ent self, Ent destEnt, float radius, glm::vec3 offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_orbit);
	glm::vec3 dir;
	if (self->orbitPosition > 3.0f)
	{
		self.set (&qfields::orbitPosition, 0.0f);
	}
	else if (self->orbitPosition < 0.0f)
	{
		self.set (&qfields::orbitPosition, 0.0f);
	}
	bi::traceline (self->origin, E (destEnt)->origin + offset, 1.0f, G->world);
	if (G->trace_fraction < 1.0f)
	{
		bi::setorigin (self, E (destEnt)->origin + offset);
		self.set (&qfields::orbitPosition, self->orbitPosition + 1.0f);
		return;
	}
	switch (qcpp_case (self->orbitPosition))
	{
		case 0:
			dir = (E (destEnt)->origin + offset) - self->origin;
			dir.x = dir.x + radius;
			break;
		case 1:
			dir = (E (destEnt)->origin + offset) - self->origin;
			dir.y = dir.y + radius;
			break;
		case 2:
			dir = (E (destEnt)->origin + offset) - self->origin;
			dir.x = dir.x - radius;
			break;
		default:
			dir = (E (destEnt)->origin + offset) - self->origin;
			dir.y = dir.y - radius;
			break;
	}
	float dist = qbi::vlen (dir);
	if (dist < 8.0f)
	{
		self.set (&qfields::orbitPosition, self->orbitPosition + 1.0f);
		return;
	}
	if (dist < 50.0f)
	{
		self.set (&qfields::velocity, qbi::normalize (dir));
		self.set (&qfields::velocity, self->velocity * 150.0f);
		return;
	}
	self.set (&qfields::velocity, qbi::normalize (dir));
	self.set (&qfields::velocity, self->velocity * 500.0f);
}

// rogue_new_ai.qc:79
void ai_track (Ent self, Ent destEnt, float trackSpeed)
{
	const FnFrame frame (fnum::ai_track);
	glm::vec3 dir = E (destEnt)->origin + E (destEnt)->view_ofs;
	dir = qbi::normalize (dir - self->origin);
	self.set (&qfields::velocity, dir * trackSpeed);
}

// rogue_new_ai.qc:92
void AccelerateGib (Ent self, Str gibname, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AccelerateGib);
	int new_ = bi::spawn ().ofs ();
	Ent (new_).set (&qfields::origin, self->origin);
	bi::setmodel (Ent (new_), gibname);
	bi::setsize (Ent (new_), glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	Ent (new_).set (&qfields::velocity, -1.25f * self->velocity);
	bi::makevectors (E (new_)->velocity);
	float offset1 = (qbi::random () * 300.0f) - 150.0f;
	Ent (new_).set (&qfields::velocity, E (new_)->velocity + (G->v_right * offset1));
	offset1 = (qbi::random () * 300.0f) - 150.0f;
	Ent (new_).set (&qfields::velocity, E (new_)->velocity + (G->v_up * offset1));
	Ent (new_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (new_).set (&qfields::solid, qk::SOLID_NOT);
	QSETF (new_, fld::avelocity_x, 387125, qbi::random () * 600.0f);
	QSETF (new_, fld::avelocity_y, 387129, qbi::random () * 600.0f);
	QSETF (new_, fld::avelocity_z, 387133, qbi::random () * 600.0f);
	Ent (new_).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (new_).set (&qfields::ltime, G->time);
	Ent (new_).set (&qfields::nextthink, (G->time + 10.0f) + (qbi::random () * 10.0f));
	Ent (new_).set (&qfields::frame, 0.0f);
	Ent (new_).set (&qfields::flags, 0.0f);
}

// rogue_new_ai.qc:123
void ViolentDeath (Ent self, float gibCount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ViolentDeath);
	while (frame.turn () && (gibCount > 0.0f))
	{
		qc::AccelerateGib (self, qstr::progs_gib1_mdl, -4.0f * gibCount);
		qc::AccelerateGib (self, qstr::progs_gib2_mdl, -6.0f * gibCount);
		qc::AccelerateGib (self, qstr::progs_gib3_mdl, -8.0f * gibCount);
		gibCount = gibCount - 3.0f;
	}
}

// rogue_new_ai.qc:134
Ent StartGib (Ent self, Str gibname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::StartGib);
	int new_ = bi::spawn ().ofs ();
	Ent (new_).set (&qfields::origin, self->origin);
	bi::setmodel (Ent (new_), gibname);
	bi::setsize (Ent (new_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (new_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (new_).set (&qfields::solid, qk::SOLID_NOT);
	Ent (new_).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (new_).set (&qfields::ltime, G->time);
	Ent (new_).set (&qfields::nextthink, (G->time + 10.0f) + (qbi::random () * 10.0f));
	Ent (new_).set (&qfields::frame, 0.0f);
	Ent (new_).set (&qfields::flags, 0.0f);
	return Ent (new_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
