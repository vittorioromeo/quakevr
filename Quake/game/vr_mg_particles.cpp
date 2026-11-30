// vr_mg_particles.cpp -- the game code of QuakeC's vr_mg_particles.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/weapons.h"
#include "gview/vr_mg_particles.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int particle = 42;
} // namespace qb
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_particles.qc:20
void MG_particle_embers_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_particle_embers_think, 1);
	const Ent self = game::self ();
	float t0, t6;
	glm::vec3 pos, speed, v0;
	// speed = '0 0 2' * random() + '0 0 2';
	v0 = glm::vec3(0.0f, 0.0f, 2.0f) * qbi::random();
	speed = v0 + glm::vec3(0.0f, 0.0f, 2.0f);
	// speed_x = crandom() * self.velocity_x;
	F(OFS_RETURN) = qc::crandom();
	speed.x = F(OFS_RETURN) * self->velocity.x;
	// speed_y = crandom() * self.velocity_y;
	F(OFS_RETURN) = qc::crandom();
	speed.y = F(OFS_RETURN) * self->velocity.y;
	// speed_z = speed_z * self.velocity_z;
	speed.z = speed.z * self->velocity.z;
	// pos = self.origin;
	pos = self->origin;
	// pos_x = pos_x + self.size_x * crandom();
	t0 = self->size.x;
	t0 = t0 * qc::crandom();
	pos.x = pos.x + t0;
	// pos_y = pos_y + self.size_y * crandom();
	t0 = self->size.y;
	t0 = t0 * qc::crandom();
	pos.y = pos.y + t0;
	// particle(pos, speed, 234, 2);
	QBUILTIN(qb::particle, pos, speed, 234.0f, 2.0f);
	// self.nextthink = time + self.wait + self.delay * random();
	t0 = G->time + self->wait;
	t6 = self->delay;
	t6 = t6 * qbi::random();
	t0 = t0 + t6;
	self.set (&qfields::nextthink, t0);
	// }
}

/*QUAKED particle_embers (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:39
void particle_embers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::particle_embers, 3);
	const Ent self = game::self ();
	float t0, t1;
	// if (!self.size)
	if (qvnot(self->size))
	{
		// self.size = '128 128 0';
		self.set (&qfields::size, glm::vec3(128.0f, 128.0f, 0.0f));
	}
	// if (!self.delay)
	if (!QI(self->delay))
	{
		// self.delay = 0.1;
		self.set (&qfields::delay, 0.100000001f);
	}
	// if (!self.wait)
	if (!QI(self->wait))
	{
		// self.wait = 0.05;
		self.set (&qfields::wait, 0.0500000007f);
	}
	// if (!self.velocity)
	if (qvnot(self->velocity))
	{
		// self.velocity = '1 1 1';
		self.set (&qfields::velocity, glm::vec3(1.0f, 1.0f, 1.0f));
	}
	// self.think = MG_particle_embers_think;
	self.set (&qfields::think, G->MG_particle_embers_think);
	// self.nextthink = time + self.wait + self.delay * random();
	t0 = G->time + self->wait;
	t1 = self->delay;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

/*QUAKED particle_embers_tall (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:63
void particle_embers_tall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::particle_embers_tall, 3);
	const Ent self = game::self ();
	float t0, t1;
	// if (!self.size)
	if (qvnot(self->size))
	{
		// self.size = '40 40 0';
		self.set (&qfields::size, glm::vec3(40.0f, 40.0f, 0.0f));
	}
	// if (!self.delay)
	if (!QI(self->delay))
	{
		// self.delay = 0.1;
		self.set (&qfields::delay, 0.100000001f);
	}
	// if (!self.wait)
	if (!QI(self->wait))
	{
		// self.wait = 0.05;
		self.set (&qfields::wait, 0.0500000007f);
	}
	// if (!self.velocity) // scalar for speed
	if (qvnot(self->velocity))
	{
		// self.velocity = '1 1 2';
		self.set (&qfields::velocity, glm::vec3(1.0f, 1.0f, 2.0f));
	}
	// self.think = MG_particle_embers_think;
	self.set (&qfields::think, G->MG_particle_embers_think);
	// self.nextthink = time + self.wait + self.delay * random();
	t0 = G->time + self->wait;
	t1 = self->delay;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// vr_mg_particles.qc:80
void MG_particle_tele_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_particle_tele_think, 1);
	const Ent self = game::self ();
	float dist, t3, t4;
	glm::vec3 pos, rando;
	// rando_x = crandom() * 10;
	rando.x = qc::crandom() * 10.0f;
	// rando_y = crandom() * 10;
	rando.y = qc::crandom() * 10.0f;
	// rando_z = crandom() * 5;
	rando.z = qc::crandom() * 5.0f;
	// rando = normalize(rando);
	rando = qbi::normalize(rando);
	// dist = 64;
	dist = 64.0f;
	// if (self.distance)
	if (self->distance != 0.0f)
	{
		// dist = self.distance;
		dist = self->distance;
	}
	// pos = self.origin + (rando * dist);
	pos = self->origin + (rando * dist);
	// particle(pos, rando * dist * -.125, 3, 3);
	QBUILTIN(qb::particle, pos, (rando * dist) * -0.125f, 3.0f, 3.0f);
	// self.nextthink = time + self.wait + self.delay * random();
	t3 = G->time + self->wait;
	t4 = self->delay;
	t4 = t4 * qbi::random();
	t3 = t3 + t4;
	self.set (&qfields::nextthink, t3);
	// }
}

/*QUAKED particle_tele (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:106
void particle_tele ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::particle_tele, 3);
	const Ent self = game::self ();
	float t0, t1;
	// if (!self.size)
	if (qvnot(self->size))
	{
		// self.size = '128 128 0';
		self.set (&qfields::size, glm::vec3(128.0f, 128.0f, 0.0f));
	}
	// if (!self.distance)
	if (!QI(self->distance))
	{
		// self.distance = 64;
		self.set (&qfields::distance, 64.0f);
	}
	// if (!self.delay)
	if (!QI(self->delay))
	{
		// self.delay = 0.1;
		self.set (&qfields::delay, 0.100000001f);
	}
	// if (!self.wait)
	if (!QI(self->wait))
	{
		// self.wait = 0;
		self.set (&qfields::wait, 0.0f);
	}
	// self.think = MG_particle_tele_think;
	self.set (&qfields::think, G->MG_particle_tele_think);
	// self.nextthink = time + self.wait + self.delay * random();
	t0 = G->time + self->wait;
	t1 = self->delay;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// }
}

// vr_mg_particles.qc:132
void MG_particle_tele_fountain_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_particle_tele_fountain_think, 1);
	const Ent self = game::self ();
	float t3, t4;
	glm::vec3 dir;
	// dir_x = crandom() * self.velocity_x;
	F(OFS_RETURN) = qc::crandom();
	dir.x = F(OFS_RETURN) * self->velocity.x;
	// dir_y = crandom() * self.velocity_y;
	F(OFS_RETURN) = qc::crandom();
	dir.y = F(OFS_RETURN) * self->velocity.y;
	// dir_z = self.velocity_z;
	dir.z = self->velocity.z;
	// particle(self.origin, dir, 13, 2);
	QBUILTIN(qb::particle, self->origin, dir, 13.0f, 2.0f);
	// self.nextthink = time + self.wait + self.delay * random();
	t3 = G->time + self->wait;
	t4 = self->delay;
	t4 = t4 * qbi::random();
	t3 = t3 + t4;
	self.set (&qfields::nextthink, t3);
	// };
}

// vr_mg_particles.qc:141
void MG_particle_tele_fountain_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_particle_tele_fountain_use, 6);
	const Ent self = game::self ();
	// self.think = MG_particle_tele_fountain_think;
	self.set (&qfields::think, G->MG_particle_tele_fountain_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED particle_tele_fountain (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:149
void particle_tele_fountain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::particle_tele_fountain, 2);
	const Ent self = game::self ();
	float t0, t1;
	// if (!self.delay)
	if (!QI(self->delay))
	{
		// self.delay = 0.1;
		self.set (&qfields::delay, 0.100000001f);
	}
	// if (!self.wait)
	if (!QI(self->wait))
	{
		// self.wait = 0.05;
		self.set (&qfields::wait, 0.0500000007f);
	}
	// if (!self.velocity)
	if (qvnot(self->velocity))
	{
		// self.velocity = '1 1 6';
		self.set (&qfields::velocity, glm::vec3(1.0f, 1.0f, 6.0f));
	}
	// if (self.spawnflags & START_OFF)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.use = MG_particle_tele_fountain_use;
		self.set (&qfields::use, G->MG_particle_tele_fountain_use);
		// };
		return;
	}
	// self.think = MG_particle_tele_fountain_think;
	self.set (&qfields::think, G->MG_particle_tele_fountain_think);
	// self.nextthink = time + self.wait + self.delay * random();
	t0 = G->time + self->wait;
	t1 = self->delay;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_particle_embers_think ()
{
	float *const qg = qcvm->globals;
	qc::MG_particle_embers_think ();
	QCPP_DONEG();
}
void particle_embers ()
{
	float *const qg = qcvm->globals;
	qc::particle_embers ();
	QCPP_DONEG();
}
void particle_embers_tall ()
{
	float *const qg = qcvm->globals;
	qc::particle_embers_tall ();
	QCPP_DONEG();
}
void MG_particle_tele_think ()
{
	float *const qg = qcvm->globals;
	qc::MG_particle_tele_think ();
	QCPP_DONEG();
}
void particle_tele ()
{
	float *const qg = qcvm->globals;
	qc::particle_tele ();
	QCPP_DONEG();
}
void MG_particle_tele_fountain_think ()
{
	float *const qg = qcvm->globals;
	qc::MG_particle_tele_fountain_think ();
	QCPP_DONEG();
}
void MG_particle_tele_fountain_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_particle_tele_fountain_use ();
	QCPP_DONEG();
}
void particle_tele_fountain ()
{
	float *const qg = qcvm->globals;
	qc::particle_tele_fountain ();
	QCPP_DONEG();
}
} // namespace qct
