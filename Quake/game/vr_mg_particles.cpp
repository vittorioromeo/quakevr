// vr_mg_particles.cpp -- the game code of QuakeC's vr_mg_particles.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int size = 39;
constexpr int delay = 512;
constexpr int wait = 511;
constexpr int velocity = 16;
constexpr int think = 44;
constexpr int distance = 539;
constexpr int use = 43;
} // namespace fld
namespace qb
{
constexpr int particle = 42;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg_particles.qc:20
void MG_particle_embers_think ()
{
	QCPP_ENTERF(1758, 1);
	float t0, t6;
	glm::vec3 pos, speed, v0;
	// speed = '0 0 2' * random() + '0 0 2';
	v0 = glm::vec3(0.0f, 0.0f, 2.0f) * qbi::random();
	speed = v0 + glm::vec3(0.0f, 0.0f, 2.0f);
	// speed_x = crandom() * self.velocity_x;
	F(OFS_RETURN) = qc::crandom();
	speed.x = F(OFS_RETURN) * E(G->self)->velocity.x;
	// speed_y = crandom() * self.velocity_y;
	F(OFS_RETURN) = qc::crandom();
	speed.y = F(OFS_RETURN) * E(G->self)->velocity.y;
	// speed_z = speed_z * self.velocity_z;
	speed.z = speed.z * E(G->self)->velocity.z;
	// pos = self.origin;
	pos = E(G->self)->origin;
	// pos_x = pos_x + self.size_x * crandom();
	t0 = E(G->self)->size.x;
	t0 = t0 * qc::crandom();
	pos.x = pos.x + t0;
	// pos_y = pos_y + self.size_y * crandom();
	t0 = E(G->self)->size.y;
	t0 = t0 * qc::crandom();
	pos.y = pos.y + t0;
	// particle(pos, speed, 234, 2);
	QBUILTIN(qb::particle, pos, speed, 234.0f, 2.0f);
	// self.nextthink = time + self.wait + self.delay * random();
	t0 = G->time + E(G->self)->wait;
	t6 = E(G->self)->delay;
	t6 = t6 * qbi::random();
	t0 = t0 + t6;
	QSETF(G->self, fld::nextthink, 149614, t0);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED particle_embers (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:39
void particle_embers ()
{
	QCPP_ENTERF(1759, 3);
	float t0, t1;
	// if (!self.size)
	if (qvnot(E(G->self)->size))
	{
		// self.size = '128 128 0';
		QSETV3(G->self, fld::size, 149620, glm::vec3(128.0f, 128.0f, 0.0f));
	}
	// if (!self.delay)
	if (!QI(E(G->self)->delay))
	{
		// self.delay = 0.1;
		QSETF(G->self, fld::delay, 149624, 0.100000001f);
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 0.05;
		QSETF(G->self, fld::wait, 149628, 0.0500000007f);
	}
	// if (!self.velocity)
	if (qvnot(E(G->self)->velocity))
	{
		// self.velocity = '1 1 1';
		QSETV3(G->self, fld::velocity, 149633, glm::vec3(1.0f, 1.0f, 1.0f));
	}
	// self.think = MG_particle_embers_think;
	QSETI(G->self, fld::think, 149635, G->MG_particle_embers_think);
	// self.nextthink = time + self.wait + self.delay * random();
	t0 = G->time + E(G->self)->wait;
	t1 = E(G->self)->delay;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 149643, t0);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED particle_embers_tall (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:63
void particle_embers_tall ()
{
	QCPP_ENTERF(1760, 3);
	float t0, t1;
	// if (!self.size)
	if (qvnot(E(G->self)->size))
	{
		// self.size = '40 40 0';
		QSETV3(G->self, fld::size, 149649, glm::vec3(40.0f, 40.0f, 0.0f));
	}
	// if (!self.delay)
	if (!QI(E(G->self)->delay))
	{
		// self.delay = 0.1;
		QSETF(G->self, fld::delay, 149653, 0.100000001f);
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 0.05;
		QSETF(G->self, fld::wait, 149657, 0.0500000007f);
	}
	// if (!self.velocity) // scalar for speed
	if (qvnot(E(G->self)->velocity))
	{
		// self.velocity = '1 1 2';
		QSETV3(G->self, fld::velocity, 149662, glm::vec3(1.0f, 1.0f, 2.0f));
	}
	// self.think = MG_particle_embers_think;
	QSETI(G->self, fld::think, 149664, G->MG_particle_embers_think);
	// self.nextthink = time + self.wait + self.delay * random();
	t0 = G->time + E(G->self)->wait;
	t1 = E(G->self)->delay;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 149672, t0);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_particles.qc:80
void MG_particle_tele_think ()
{
	QCPP_ENTERF(1761, 1);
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
	if (E(G->self)->distance != 0.0f)
	{
		// dist = self.distance;
		dist = E(G->self)->distance;
	}
	// pos = self.origin + (rando * dist);
	pos = E(G->self)->origin + (rando * dist);
	// particle(pos, rando * dist * -.125, 3, 3);
	QBUILTIN(qb::particle, pos, (rando * dist) * -0.125f, 3.0f, 3.0f);
	// self.nextthink = time + self.wait + self.delay * random();
	t3 = G->time + E(G->self)->wait;
	t4 = E(G->self)->delay;
	t4 = t4 * qbi::random();
	t3 = t3 + t4;
	QSETF(G->self, fld::nextthink, 149705, t3);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED particle_tele (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:106
void particle_tele ()
{
	QCPP_ENTERF(1762, 3);
	float t0, t1;
	// if (!self.size)
	if (qvnot(E(G->self)->size))
	{
		// self.size = '128 128 0';
		QSETV3(G->self, fld::size, 149711, glm::vec3(128.0f, 128.0f, 0.0f));
	}
	// if (!self.distance)
	if (!QI(E(G->self)->distance))
	{
		// self.distance = 64;
		QSETF(G->self, fld::distance, 149715, 64.0f);
	}
	// if (!self.delay)
	if (!QI(E(G->self)->delay))
	{
		// self.delay = 0.1;
		QSETF(G->self, fld::delay, 149719, 0.100000001f);
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 0;
		QSETF(G->self, fld::wait, 149723, 0.0f);
	}
	// self.think = MG_particle_tele_think;
	QSETI(G->self, fld::think, 149725, G->MG_particle_tele_think);
	// self.nextthink = time + self.wait + self.delay * random();
	t0 = G->time + E(G->self)->wait;
	t1 = E(G->self)->delay;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 149733, t0);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_particles.qc:132
void MG_particle_tele_fountain_think ()
{
	QCPP_ENTERF(1763, 1);
	float t3, t4;
	glm::vec3 dir;
	// dir_x = crandom() * self.velocity_x;
	F(OFS_RETURN) = qc::crandom();
	dir.x = F(OFS_RETURN) * E(G->self)->velocity.x;
	// dir_y = crandom() * self.velocity_y;
	F(OFS_RETURN) = qc::crandom();
	dir.y = F(OFS_RETURN) * E(G->self)->velocity.y;
	// dir_z = self.velocity_z;
	dir.z = E(G->self)->velocity.z;
	// particle(self.origin, dir, 13, 2);
	QBUILTIN(qb::particle, E(G->self)->origin, dir, 13.0f, 2.0f);
	// self.nextthink = time + self.wait + self.delay * random();
	t3 = G->time + E(G->self)->wait;
	t4 = E(G->self)->delay;
	t4 = t4 * qbi::random();
	t3 = t3 + t4;
	QSETF(G->self, fld::nextthink, 149754, t3);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_particles.qc:141
void MG_particle_tele_fountain_use ()
{
	QCPP_ENTERF(1764, 6);
	// self.think = MG_particle_tele_fountain_think;
	QSETI(G->self, fld::think, 149757, G->MG_particle_tele_fountain_think);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 149760, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED particle_tele_fountain (1 .5 .2) (-8 -8 -8) (8 8 8)
Owned official campaign particle effect.
*/
// vr_mg_particles.qc:149
void particle_tele_fountain ()
{
	QCPP_ENTERF(1765, 2);
	float t0, t1;
	// if (!self.delay)
	if (!QI(E(G->self)->delay))
	{
		// self.delay = 0.1;
		QSETF(G->self, fld::delay, 149765, 0.100000001f);
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 0.05;
		QSETF(G->self, fld::wait, 149769, 0.0500000007f);
	}
	// if (!self.velocity)
	if (qvnot(E(G->self)->velocity))
	{
		// self.velocity = '1 1 6';
		QSETV3(G->self, fld::velocity, 149774, glm::vec3(1.0f, 1.0f, 6.0f));
	}
	// if (self.spawnflags & START_OFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.use = MG_particle_tele_fountain_use;
		QSETI(G->self, fld::use, 149780, G->MG_particle_tele_fountain_use);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = MG_particle_tele_fountain_think;
	QSETI(G->self, fld::think, 149783, G->MG_particle_tele_fountain_think);
	// self.nextthink = time + self.wait + self.delay * random();
	t0 = G->time + E(G->self)->wait;
	t1 = E(G->self)->delay;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 149791, t0);
	// };
	QCPP_LEAVE(); return;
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
