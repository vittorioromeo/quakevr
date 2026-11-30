// hip_part.cpp -- the game code of QuakeC's hip_part.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "gview/hip_part.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int dest1 = 505;
constexpr int dest1_z = 507;
constexpr int dest1_y = 506;
} // namespace fld
namespace qb
{
constexpr int checkclient = 16;
constexpr int particle = 42;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int particlefield_XZ = 7038;
constexpr int particlefield_YZ = 7039;
constexpr int particlefield_XY = 7040;
constexpr int particlefield_touch = 7041;
constexpr int func_particlefield = 7042;
constexpr int blocker_touch = 7043;
constexpr int blocker_use = 7044;
constexpr int func_togglewall = 7045;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// hip_part.qc:12
void particlefield_XZ ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::particlefield_XZ, 5);
	const Ent self = game::self ();
	float t0, t9;
	glm::vec3 pos, start, end;
	// vector pos = '0 0 0';
	pos = glm::vec3(0.0f, 0.0f, 0.0f);
	// if((self.spawnflags & USE_COUNT) &&
	t0 = (float)((int)self->spawnflags & (int)G->TRUE_);
	t9 = t0 != 0.0f;
	if (QI(t9))
	{
		// (counter_GetCount(other) != self.cnt))
		F(OFS_RETURN) = qc::counter_GetCount(G->other.ofs ());
		t9 = F(OFS_RETURN) != self->cnt;
	}
	if (t0 && t9)
	{
		// return;
		return;
	}
	// self.ltime = time + 0.25;
	self.set (&qfields::ltime, G->time + 0.25f);
	// if(self.noise != NULLSTR)
	if (QI(QCPP_SNE(self->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// if(!checkclient())
	t0 = QBUILTINF(qb::checkclient);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// start = self.dest1 + self.origin;
	start = self->dest1 + self->origin;
	// end   = self.dest2 + self.origin;
	end = self->dest2 + self->origin;
	// pos_y = start_y;
	pos.y = start.y;
	// pos_z = start_z;
	pos.z = start.z;
	// while(pos_z <= end_z)
	for (;;)
	{
		frame.loop (2);
		if (!(pos.z <= end.z)) break;
		// pos_x = start_x;
		pos.x = start.x;
		// while(pos_x <= end_x)
		for (;;)
		{
			frame.loop (2);
			if (!(pos.x <= end.x)) break;
			// particle (pos, '0 0 0', self.color, self.count);
			QBUILTIN(qb::particle, pos, glm::vec3(0.0f, 0.0f, 0.0f), self->color, self->count);
			// pos_x = pos_x + 16;
			pos.x = pos.x + 16.0f;
		}
		// }
		// pos_z = pos_z + 16;
		pos.z = pos.z + 16.0f;
	}
	// }
	// };
}

// hip_part.qc:52
void particlefield_YZ ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::particlefield_YZ, 5);
	const Ent self = game::self ();
	float t0, t9;
	glm::vec3 pos, start, end;
	// vector pos = '0 0 0';
	pos = glm::vec3(0.0f, 0.0f, 0.0f);
	// if((self.spawnflags & USE_COUNT) &&
	t0 = (float)((int)self->spawnflags & (int)G->TRUE_);
	t9 = t0 != 0.0f;
	if (QI(t9))
	{
		// (counter_GetCount(other) != self.cnt))
		F(OFS_RETURN) = qc::counter_GetCount(G->other.ofs ());
		t9 = F(OFS_RETURN) != self->cnt;
	}
	if (t0 && t9)
	{
		// return;
		return;
	}
	// self.ltime = time + 0.25;
	self.set (&qfields::ltime, G->time + 0.25f);
	// if(self.noise != NULLSTR)
	if (QI(QCPP_SNE(self->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// if(!checkclient())
	t0 = QBUILTINF(qb::checkclient);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// start = self.dest1 + self.origin;
	start = self->dest1 + self->origin;
	// end   = self.dest2 + self.origin;
	end = self->dest2 + self->origin;
	// pos_x = start_x;
	pos.x = start.x;
	// pos_z = start_z;
	pos.z = start.z;
	// while(pos_z < end_z)
	for (;;)
	{
		frame.loop (2);
		if (!(pos.z < end.z)) break;
		// pos_y = start_y;
		pos.y = start.y;
		// while(pos_y < end_y)
		for (;;)
		{
			frame.loop (2);
			if (!(pos.y < end.y)) break;
			// particle (pos, '0 0 0', self.color, self.count);
			QBUILTIN(qb::particle, pos, glm::vec3(0.0f, 0.0f, 0.0f), self->color, self->count);
			// pos_y = pos_y + 16;
			pos.y = pos.y + 16.0f;
		}
		// }
		// pos_z = pos_z + 16;
		pos.z = pos.z + 16.0f;
	}
	// }
	// };
}

// hip_part.qc:96
void particlefield_XY ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::particlefield_XY, 5);
	const Ent self = game::self ();
	float t0, t9;
	glm::vec3 pos, start, end;
	// vector pos = '0 0 0';
	pos = glm::vec3(0.0f, 0.0f, 0.0f);
	// if((self.spawnflags & USE_COUNT) &&
	t0 = (float)((int)self->spawnflags & (int)G->TRUE_);
	t9 = t0 != 0.0f;
	if (QI(t9))
	{
		// (counter_GetCount(other) != self.cnt))
		F(OFS_RETURN) = qc::counter_GetCount(G->other.ofs ());
		t9 = F(OFS_RETURN) != self->cnt;
	}
	if (t0 && t9)
	{
		// return;
		return;
	}
	// self.ltime = time + 0.25;
	self.set (&qfields::ltime, G->time + 0.25f);
	// if(self.noise != NULLSTR)
	if (QI(QCPP_SNE(self->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// if(!checkclient())
	t0 = QBUILTINF(qb::checkclient);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// start = self.dest1 + self.origin;
	start = self->dest1 + self->origin;
	// end   = self.dest2 + self.origin;
	end = self->dest2 + self->origin;
	// pos_x = start_x;
	pos.x = start.x;
	// pos_z = start_z;
	pos.z = start.z;
	// while(pos_x < end_x)
	for (;;)
	{
		frame.loop (2);
		if (!(pos.x < end.x)) break;
		// pos_y = start_y;
		pos.y = start.y;
		// while(pos_y < end_y)
		for (;;)
		{
			frame.loop (2);
			if (!(pos.y < end.y)) break;
			// particle (pos, '0 0 0', self.color, self.count);
			QBUILTIN(qb::particle, pos, glm::vec3(0.0f, 0.0f, 0.0f), self->color, self->count);
			// pos_y = pos_y + 16;
			pos.y = pos.y + 16.0f;
		}
		// }
		// pos_x = pos_x + 16;
		pos.x = pos.x + 16.0f;
	}
	// }
	// };
}

// hip_part.qc:137
void particlefield_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::particlefield_touch, 2);
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// return;
		return;
	}
	// if(time > self.ltime)
	if (G->time > E(G->self)->ltime)
	{
		// return;
		return;
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return;
		return;
	}
	// self.attack_finished = time + 0.5;
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg);
	// };
}

/*QUAKED func_particlefield (0 .5 .8) ? USE_COUNT
Creates a brief particle flash roughly the size of the defining
brush each time it is triggered.

USE_COUNT when the activator is a func_counter, the field will only
   activate when count is equal to "cnt".  Same as using a func_oncount
   to trigger.

"cnt" is the count to activate on when USE_COUNT is set.
"color" is the color of the particles.  Default is 192 (yellow).
"count" is the density of the particles.  Default is 2.
"noise" is the sound to play when triggered.  Do not use a looping sound here.
"dmg" is the amount of damage to cause when touched.
*/
// hip_part.qc:166
void func_particlefield ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_particlefield, 2);
	const Ent self = game::self ();
	float t0;
	// if(!self.color)
	if (!QI(self->color))
	{
		// self.color = 192;
		self.set (&qfields::color, 192.0f);
	}
	// if(self.count == 0)
	if (self->count == 0.0f)
	{
		// self.count = 2;
		self.set (&qfields::count, 2.0f);
	}
	// self.classname = "particlefield";
	self.set (&qfields::classname, game::Str (QSTR(62250, "particlefield")));
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// self.origin = (self.mins + self.maxs) * 0.5;
	self.set (&qfields::origin, (self->mins + self->maxs) * 0.5f);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.dest = self.maxs - self.mins - '16 16 16';
	self.set (&qfields::dest, (self->maxs - self->mins) - glm::vec3(16.0f, 16.0f, 16.0f));
	// self.dest1 = self.mins + '8 8 8' - self.origin;
	self.set (&qfields::dest1, (self->mins + glm::vec3(8.0f, 8.0f, 8.0f)) - self->origin);
	// self.dest2 = self.maxs + '7.9 7.9 7.9' - self.origin;
	self.set (&qfields::dest2, (self->maxs + glm::vec3(7.9000001f, 7.9000001f, 7.9000001f)) - self->origin);
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, self->mins, self->maxs);
	// self.touch = particlefield_touch;
	self.set (&qfields::touch, G->particlefield_touch);
	// if(self.dest_x > self.dest_z)
	if (self->dest.x > self->dest.z)
	{
		// if(self.dest_y > self.dest_z)
		if (self->dest.y > self->dest.z)
		{
			// self.use = particlefield_XY;
			self.set (&qfields::use, G->particlefield_XY);
			// self.dest1_z = (self.dest1_z + self.dest2_z) / 2;
			t0 = (self->dest1.z + self->dest2.z) / 2.0f;
			QSETF(G->self, fld::dest1_z, 375060, t0);
			// else
			// self.use = particlefield_XZ;
		}
		else
		{
			self.set (&qfields::use, G->particlefield_XZ);
			// self.dest1_y = (self.dest1_y + self.dest2_y) / 2;
			t0 = (self->dest1.y + self->dest2.y) / 2.0f;
			QSETF(G->self, fld::dest1_y, 375069, t0);
			// else
			// if(self.dest_y > self.dest_x)
		}
	}
	else if (self->dest.y > self->dest.x)
	{
		// self.use = particlefield_YZ;
		self.set (&qfields::use, G->particlefield_YZ);
		// self.dest1_x = (self.dest1_x + self.dest2_x) / 2;
		t0 = (self->dest1.x + self->dest2.x) / 2.0f;
		QSETF(G->self, fld::dest1, 375082, t0);
		// else
		// self.use = particlefield_XZ;
	}
	else
	{
		self.set (&qfields::use, G->particlefield_XZ);
		// self.dest1_y = (self.dest1_y + self.dest2_y) / 2;
		t0 = (self->dest1.y + self->dest2.y) / 2.0f;
		QSETF(G->self, fld::dest1_y, 375091, t0);
		// if(self.noise != NULLSTR)
	}
	if (QI(QCPP_SNE(self->noise, I(616))))
	{
		// precache_sound(self.noise);
		QBUILTIN(qb::precache_sound, self->noise.bits ());
	}
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
}

// hip_part.qc:238
void blocker_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::blocker_touch, 2);
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// return;
		return;
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return;
		return;
	}
	// self.attack_finished = time + 0.5;
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg);
	// };
}

// hip_part.qc:249
void blocker_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::blocker_use, 2);
	const Ent self = game::self ();
	// if(!self.state)
	if (!QI(self->state))
	{
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
		// setorigin(self, self.origin - '8000 8000 8000');
		QBUILTIN(qb::setorigin, G->self, self->origin - glm::vec3(8000.0f, 8000.0f, 8000.0f));
		// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
		// };
		return;
	}
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// setorigin(self, self.origin + '8000 8000 8000');
	QBUILTIN(qb::setorigin, G->self, self->origin + glm::vec3(8000.0f, 8000.0f, 8000.0f));
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// };
}

/*QUAKED func_togglewall (0 .5 .8) ? START_OFF
Creates a invisible wall that can be toggled on and off.

START_OFF wall doesn't block until triggered.

"noise" is the sound to play when wall is turned off.
"noise1" is the sound to play when wall is blocking.
"dmg" is the amount of damage to cause when touched.
*/
// hip_part.qc:275
void func_togglewall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_togglewall, 10);
	const Ent self = game::self ();
	// self.classname = "togglewall";
	self.set (&qfields::classname, game::Str (QSTR(62257, "togglewall")));
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.mdl = self.model;
	self.set (&qfields::mdl, self->model);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, self->mins, self->maxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.touch = blocker_touch;
	self.set (&qfields::touch, G->blocker_touch);
	// self.use = blocker_use;
	self.set (&qfields::use, G->blocker_use);
	// self.vr_monster_avoid = self.dmg > 0; // QVR: monsters keep off a hurting one (the engine's SV_movestep; defs.qc)
	self.set (&qfields::vr_monster_avoid, self->dmg > 0.0f);
	// if(!self.noise)
	if (QCPP_SNOT(self->noise))
	{
		// self.noise = ("misc/null.wav");
		self.set (&qfields::noise, game::Str (QSTR(54326, "misc/null.wav")));
	}
	// if(!self.noise1)
	if (QCPP_SNOT(self->noise1))
	{
		// self.noise1 = ("misc/null.wav");
		self.set (&qfields::noise1, game::Str (QSTR(54326, "misc/null.wav")));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// precache_sound(self.noise1);
	QBUILTIN(qb::precache_sound, self->noise1.bits ());
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// if(self.spawnflags & START_OFF)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.state = 0;
		self.set (&qfields::state, 0.0f);
		// setorigin(self, self.origin + '8000 8000 8000');
		QBUILTIN(qb::setorigin, G->self, self->origin + glm::vec3(8000.0f, 8000.0f, 8000.0f));
		// };
		return;
	}
	// self.state = 1;
	self.set (&qfields::state, 1.0f);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void particlefield_XZ ()
{
	float *const qg = qcvm->globals;
	qc::particlefield_XZ ();
	QCPP_DONEG();
}
void particlefield_YZ ()
{
	float *const qg = qcvm->globals;
	qc::particlefield_YZ ();
	QCPP_DONEG();
}
void particlefield_XY ()
{
	float *const qg = qcvm->globals;
	qc::particlefield_XY ();
	QCPP_DONEG();
}
void particlefield_touch ()
{
	float *const qg = qcvm->globals;
	qc::particlefield_touch ();
	QCPP_DONEG();
}
void func_particlefield ()
{
	float *const qg = qcvm->globals;
	qc::func_particlefield ();
	QCPP_DONEG();
}
void blocker_touch ()
{
	float *const qg = qcvm->globals;
	qc::blocker_touch ();
	QCPP_DONEG();
}
void blocker_use ()
{
	float *const qg = qcvm->globals;
	qc::blocker_use ();
	QCPP_DONEG();
}
void func_togglewall ()
{
	float *const qg = qcvm->globals;
	qc::func_togglewall ();
	QCPP_DONEG();
}
} // namespace qct
