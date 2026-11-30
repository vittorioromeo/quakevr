// hip_part.cpp -- the game code of QuakeC's hip_part.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ltime = 7;
constexpr int attack_finished = 475;
constexpr int color = 2744;
constexpr int count = 527;
constexpr int classname = 28;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int model = 29;
constexpr int origin = 10;
constexpr int dest = 502;
constexpr int dest1 = 505;
constexpr int dest2 = 508;
constexpr int touch = 42;
constexpr int use = 43;
constexpr int dest1_z = 507;
constexpr int dest1_y = 506;
constexpr int state = 529;
constexpr int mdl = 496;
constexpr int vr_monster_avoid = 715;
constexpr int noise = 101;
constexpr int noise1 = 102;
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
} // namespace

namespace qc
{

// hip_part.qc:12
void particlefield_XZ ()
{
	QCPP_ENTERF(7038, 5);
	float t0, t9;
	glm::vec3 pos, start, end;
	// vector pos = '0 0 0';
	pos = glm::vec3(0.0f, 0.0f, 0.0f);
	// if((self.spawnflags & USE_COUNT) &&
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t9 = t0 != 0.0f;
	if (QI(t9))
	{
		// (counter_GetCount(other) != self.cnt))
		F(OFS_RETURN) = qc::counter_GetCount(G->other);
		t9 = F(OFS_RETURN) != E(G->self)->cnt;
	}
	if (t0 && t9)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ltime = time + 0.25;
	QSETF(G->self, fld::ltime, 374833, G->time + 0.25f);
	// if(self.noise != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// if(!checkclient())
	t0 = QBUILTINF(qb::checkclient);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// start = self.dest1 + self.origin;
	start = E(G->self)->dest1 + E(G->self)->origin;
	// end   = self.dest2 + self.origin;
	end = E(G->self)->dest2 + E(G->self)->origin;
	// pos_y = start_y;
	pos.y = start.y;
	// pos_z = start_z;
	pos.z = start.z;
	// while(pos_z <= end_z)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(pos.z <= end.z)) break;
		// pos_x = start_x;
		pos.x = start.x;
		// while(pos_x <= end_x)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(pos.x <= end.x)) break;
			// particle (pos, '0 0 0', self.color, self.count);
			QBUILTIN(qb::particle, pos, glm::vec3(0.0f, 0.0f, 0.0f), E(G->self)->color, E(G->self)->count);
			// pos_x = pos_x + 16;
			pos.x = pos.x + 16.0f;
		}
		// }
		// pos_z = pos_z + 16;
		pos.z = pos.z + 16.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// hip_part.qc:52
void particlefield_YZ ()
{
	QCPP_ENTERF(7039, 5);
	float t0, t9;
	glm::vec3 pos, start, end;
	// vector pos = '0 0 0';
	pos = glm::vec3(0.0f, 0.0f, 0.0f);
	// if((self.spawnflags & USE_COUNT) &&
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t9 = t0 != 0.0f;
	if (QI(t9))
	{
		// (counter_GetCount(other) != self.cnt))
		F(OFS_RETURN) = qc::counter_GetCount(G->other);
		t9 = F(OFS_RETURN) != E(G->self)->cnt;
	}
	if (t0 && t9)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ltime = time + 0.25;
	QSETF(G->self, fld::ltime, 374884, G->time + 0.25f);
	// if(self.noise != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// if(!checkclient())
	t0 = QBUILTINF(qb::checkclient);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// start = self.dest1 + self.origin;
	start = E(G->self)->dest1 + E(G->self)->origin;
	// end   = self.dest2 + self.origin;
	end = E(G->self)->dest2 + E(G->self)->origin;
	// pos_x = start_x;
	pos.x = start.x;
	// pos_z = start_z;
	pos.z = start.z;
	// while(pos_z < end_z)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(pos.z < end.z)) break;
		// pos_y = start_y;
		pos.y = start.y;
		// while(pos_y < end_y)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(pos.y < end.y)) break;
			// particle (pos, '0 0 0', self.color, self.count);
			QBUILTIN(qb::particle, pos, glm::vec3(0.0f, 0.0f, 0.0f), E(G->self)->color, E(G->self)->count);
			// pos_y = pos_y + 16;
			pos.y = pos.y + 16.0f;
		}
		// }
		// pos_z = pos_z + 16;
		pos.z = pos.z + 16.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// hip_part.qc:96
void particlefield_XY ()
{
	QCPP_ENTERF(7040, 5);
	float t0, t9;
	glm::vec3 pos, start, end;
	// vector pos = '0 0 0';
	pos = glm::vec3(0.0f, 0.0f, 0.0f);
	// if((self.spawnflags & USE_COUNT) &&
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t9 = t0 != 0.0f;
	if (QI(t9))
	{
		// (counter_GetCount(other) != self.cnt))
		F(OFS_RETURN) = qc::counter_GetCount(G->other);
		t9 = F(OFS_RETURN) != E(G->self)->cnt;
	}
	if (t0 && t9)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ltime = time + 0.25;
	QSETF(G->self, fld::ltime, 374935, G->time + 0.25f);
	// if(self.noise != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// if(!checkclient())
	t0 = QBUILTINF(qb::checkclient);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// start = self.dest1 + self.origin;
	start = E(G->self)->dest1 + E(G->self)->origin;
	// end   = self.dest2 + self.origin;
	end = E(G->self)->dest2 + E(G->self)->origin;
	// pos_x = start_x;
	pos.x = start.x;
	// pos_z = start_z;
	pos.z = start.z;
	// while(pos_x < end_x)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(pos.x < end.x)) break;
		// pos_y = start_y;
		pos.y = start.y;
		// while(pos_y < end_y)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(pos.y < end.y)) break;
			// particle (pos, '0 0 0', self.color, self.count);
			QBUILTIN(qb::particle, pos, glm::vec3(0.0f, 0.0f, 0.0f), E(G->self)->color, E(G->self)->count);
			// pos_y = pos_y + 16;
			pos.y = pos.y + 16.0f;
		}
		// }
		// pos_x = pos_x + 16;
		pos.x = pos.x + 16.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// hip_part.qc:137
void particlefield_touch ()
{
	QCPP_ENTERF(7041, 2);
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time > self.ltime)
	if (G->time > E(G->self)->ltime)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.attack_finished = time + 0.5;
	QSETF(G->self, fld::attack_finished, 374985, G->time + 0.5f);
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other, G->self, G->self, E(G->self)->dmg);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7042, 2);
	float t0;
	// if(!self.color)
	if (!QI(E(G->self)->color))
	{
		// self.color = 192;
		QSETF(G->self, fld::color, 374995, 192.0f);
	}
	// if(self.count == 0)
	if (E(G->self)->count == 0.0f)
	{
		// self.count = 2;
		QSETF(G->self, fld::count, 375000, 2.0f);
	}
	// self.classname = "particlefield";
	QSETI(G->self, fld::classname, 375002, QSTR(62250, "particlefield"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 375004, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 375006, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.model = string_null;
	QSETI(G->self, fld::model, 375011, G->string_null);
	// self.origin = (self.mins + self.maxs) * 0.5;
	QSETV3(G->self, fld::origin, 375017, (E(G->self)->mins + E(G->self)->maxs) * 0.5f);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.dest = self.maxs - self.mins - '16 16 16';
	QSETV3(G->self, fld::dest, 375026, (E(G->self)->maxs - E(G->self)->mins) - glm::vec3(16.0f, 16.0f, 16.0f));
	// self.dest1 = self.mins + '8 8 8' - self.origin;
	QSETV3(G->self, fld::dest1, 375032, (E(G->self)->mins + glm::vec3(8.0f, 8.0f, 8.0f)) - E(G->self)->origin);
	// self.dest2 = self.maxs + '7.9 7.9 7.9' - self.origin;
	QSETV3(G->self, fld::dest2, 375038, (E(G->self)->maxs + glm::vec3(7.9000001f, 7.9000001f, 7.9000001f)) - E(G->self)->origin);
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.touch = particlefield_touch;
	QSETI(G->self, fld::touch, 375044, G->particlefield_touch);
	// if(self.dest_x > self.dest_z)
	if (E(G->self)->dest.x > E(G->self)->dest.z)
	{
		// if(self.dest_y > self.dest_z)
		if (E(G->self)->dest.y > E(G->self)->dest.z)
		{
			// self.use = particlefield_XY;
			QSETI(G->self, fld::use, 375054, G->particlefield_XY);
			// self.dest1_z = (self.dest1_z + self.dest2_z) / 2;
			t0 = (E(G->self)->dest1.z + E(G->self)->dest2.z) / 2.0f;
			QSETF(G->self, fld::dest1_z, 375060, t0);
			// else
			// self.use = particlefield_XZ;
		}
		else
		{
			QSETI(G->self, fld::use, 375063, G->particlefield_XZ);
			// self.dest1_y = (self.dest1_y + self.dest2_y) / 2;
			t0 = (E(G->self)->dest1.y + E(G->self)->dest2.y) / 2.0f;
			QSETF(G->self, fld::dest1_y, 375069, t0);
			// else
			// if(self.dest_y > self.dest_x)
		}
	}
	else if (E(G->self)->dest.y > E(G->self)->dest.x)
	{
		// self.use = particlefield_YZ;
		QSETI(G->self, fld::use, 375076, G->particlefield_YZ);
		// self.dest1_x = (self.dest1_x + self.dest2_x) / 2;
		t0 = (E(G->self)->dest1.x + E(G->self)->dest2.x) / 2.0f;
		QSETF(G->self, fld::dest1, 375082, t0);
		// else
		// self.use = particlefield_XZ;
	}
	else
	{
		QSETI(G->self, fld::use, 375085, G->particlefield_XZ);
		// self.dest1_y = (self.dest1_y + self.dest2_y) / 2;
		t0 = (E(G->self)->dest1.y + E(G->self)->dest2.y) / 2.0f;
		QSETF(G->self, fld::dest1_y, 375091, t0);
		// if(self.noise != NULLSTR)
	}
	if (QI(QCPP_SNE(E(G->self)->noise, I(616))))
	{
		// precache_sound(self.noise);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	}
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 375098, G->time);
	// };
	QCPP_LEAVE(); return;
}

// hip_part.qc:238
void blocker_touch ()
{
	QCPP_ENTERF(7043, 2);
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.attack_finished = time + 0.5;
	QSETF(G->self, fld::attack_finished, 375109, G->time + 0.5f);
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other, G->self, G->self, E(G->self)->dmg);
	// };
	QCPP_LEAVE(); return;
}

// hip_part.qc:249
void blocker_use ()
{
	QCPP_ENTERF(7044, 2);
	// if(!self.state)
	if (!QI(E(G->self)->state))
	{
		// self.state = 1;
		QSETF(G->self, fld::state, 375119, 1.0f);
		// setorigin(self, self.origin - '8000 8000 8000');
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin - glm::vec3(8000.0f, 8000.0f, 8000.0f));
		// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = 0;
	QSETF(G->self, fld::state, 375133, 0.0f);
	// setorigin(self, self.origin + '8000 8000 8000');
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(8000.0f, 8000.0f, 8000.0f));
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7045, 10);
	// self.classname = "togglewall";
	QSETI(G->self, fld::classname, 375147, QSTR(62257, "togglewall"));
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 375149, G->AID_PLASMA_);
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 375152, E(G->self)->model);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.touch = blocker_touch;
	QSETI(G->self, fld::touch, 375164, G->blocker_touch);
	// self.use = blocker_use;
	QSETI(G->self, fld::use, 375166, G->blocker_use);
	// self.vr_monster_avoid = self.dmg > 0; // QVR: monsters keep off a hurting one (the engine's SV_movestep; defs.qc)
	QSETF(G->self, fld::vr_monster_avoid, 375170, E(G->self)->dmg > 0.0f);
	// if(!self.noise)
	if (QCPP_SNOT(E(G->self)->noise))
	{
		// self.noise = ("misc/null.wav");
		QSETI(G->self, fld::noise, 375175, QSTR(54326, "misc/null.wav"));
	}
	// if(!self.noise1)
	if (QCPP_SNOT(E(G->self)->noise1))
	{
		// self.noise1 = ("misc/null.wav");
		QSETI(G->self, fld::noise1, 375180, QSTR(54326, "misc/null.wav"));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound(self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 375186, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.model = string_null;
	QSETI(G->self, fld::model, 375188, G->string_null);
	// if(self.spawnflags & START_OFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.state = 0;
		QSETF(G->self, fld::state, 375194, 0.0f);
		// setorigin(self, self.origin + '8000 8000 8000');
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(8000.0f, 8000.0f, 8000.0f));
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = 1;
	QSETF(G->self, fld::state, 375202, 1.0f);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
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
