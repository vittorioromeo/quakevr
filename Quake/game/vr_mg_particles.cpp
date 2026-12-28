// vr_mg_particles.cpp -- the game code of QuakeC's vr_mg_particles.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/weapons.h"
#include "gview/vr_mg_particles.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_particle_embers_think = 1758;
constexpr int particle_embers = 1759;
constexpr int particle_embers_tall = 1760;
constexpr int MG_particle_tele_think = 1761;
constexpr int particle_tele = 1762;
constexpr int MG_particle_tele_fountain_think = 1763;
constexpr int MG_particle_tele_fountain_use = 1764;
constexpr int particle_tele_fountain = 1765;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg_particles.qc:20
void MG_particle_embers_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_particle_embers_think);
	glm::vec3 speed = (glm::vec3 (0.0f, 0.0f, 2.0f) * qbi::random ()) + glm::vec3 (0.0f, 0.0f, 2.0f);
	speed.x = qc::crandom () * self->velocity.x;
	speed.y = qc::crandom () * self->velocity.y;
	speed.z = speed.z * self->velocity.z;
	glm::vec3 pos = self->origin;
	pos.x = pos.x + (self->size.x * qc::crandom ());
	pos.y = pos.y + (self->size.y * qc::crandom ());
	bi::particle (pos, speed, 234.0f, 2.0f);
	self.set (&qfields::nextthink, (G->time + self->wait) + (self->delay * qbi::random ()));
}

/*QUAKED particle_embers (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:39
void particle_embers (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::particle_embers);
	if (qvnot (self->size))
	{
		self.set (&qfields::size, glm::vec3 (128.0f, 128.0f, 0.0f));
	}
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 0.100000001f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 0.0500000007f);
	}
	if (qvnot (self->velocity))
	{
		self.set (&qfields::velocity, glm::vec3 (1.0f, 1.0f, 1.0f));
	}
	self.set (&qfields::think, game::Fn (fnum::MG_particle_embers_think));
	self.set (&qfields::nextthink, (G->time + self->wait) + (self->delay * qbi::random ()));
}

/*QUAKED particle_embers_tall (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:63
void particle_embers_tall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::particle_embers_tall);
	if (qvnot (self->size))
	{
		self.set (&qfields::size, glm::vec3 (40.0f, 40.0f, 0.0f));
	}
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 0.100000001f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 0.0500000007f);
	}
	// scalar for speed
	if (qvnot (self->velocity))
	{
		self.set (&qfields::velocity, glm::vec3 (1.0f, 1.0f, 2.0f));
	}
	self.set (&qfields::think, game::Fn (fnum::MG_particle_embers_think));
	self.set (&qfields::nextthink, (G->time + self->wait) + (self->delay * qbi::random ()));
}

// vr_mg_particles.qc:80
void MG_particle_tele_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_particle_tele_think);
	glm::vec3 rando;
	rando.x = qc::crandom () * 10.0f;
	rando.y = qc::crandom () * 10.0f;
	rando.z = qc::crandom () * 5.0f;
	rando = qbi::normalize (rando);
	float dist = 64.0f;
	if (self->distance != 0.0f)
	{
		dist = self->distance;
	}
	glm::vec3 pos = self->origin + (rando * dist);
	bi::particle (pos, (rando * dist) * -0.125f, 3.0f, 3.0f);
	self.set (&qfields::nextthink, (G->time + self->wait) + (self->delay * qbi::random ()));
}

/*QUAKED particle_tele (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:106
void particle_tele (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::particle_tele);
	if (qvnot (self->size))
	{
		self.set (&qfields::size, glm::vec3 (128.0f, 128.0f, 0.0f));
	}
	if (!QI (self->distance))
	{
		self.set (&qfields::distance, 64.0f);
	}
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 0.100000001f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 0.0f);
	}
	self.set (&qfields::think, game::Fn (fnum::MG_particle_tele_think));
	self.set (&qfields::nextthink, (G->time + self->wait) + (self->delay * qbi::random ()));
}

// vr_mg_particles.qc:132
void MG_particle_tele_fountain_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_particle_tele_fountain_think);
	glm::vec3 dir;
	dir.x = qc::crandom () * self->velocity.x;
	dir.y = qc::crandom () * self->velocity.y;
	dir.z = self->velocity.z;
	bi::particle (self->origin, dir, 13.0f, 2.0f);
	self.set (&qfields::nextthink, (G->time + self->wait) + (self->delay * qbi::random ()));
}

// vr_mg_particles.qc:141
void MG_particle_tele_fountain_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_particle_tele_fountain_use);
	self.set (&qfields::think, game::Fn (fnum::MG_particle_tele_fountain_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

/*QUAKED particle_tele_fountain (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:149
void particle_tele_fountain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::particle_tele_fountain);
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 0.100000001f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 0.0500000007f);
	}
	if (qvnot (self->velocity))
	{
		self.set (&qfields::velocity, glm::vec3 (1.0f, 1.0f, 6.0f));
	}
	if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::MG_particle_tele_fountain_use));
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::MG_particle_tele_fountain_think));
	self.set (&qfields::nextthink, (G->time + self->wait) + (self->delay * qbi::random ()));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
