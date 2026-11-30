// rogue_earthq.cpp -- the game code of QuakeC's rogue_earthq.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int attack_finished = 475;
constexpr int delay = 512;
constexpr int wait = 511;
constexpr int weapon = 50;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int touch = 42;
constexpr int use = 43;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int precache_sound = 18;
constexpr int setsize = 5;
constexpr int find = 17;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// rogue_earthq.qc:9
void earthquake_rumble ()
{
	QCPP_ENTERF(7244, 3);
	// if(self.attack_finished < time)
	if (E(G->self)->attack_finished < G->time)
	{
		// stop_earthquake();
		qc::stop_earthquake();
		// };
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, VR_SoundOr("equake/rumble.wav", "misc/quake.wav", "sound/equake/rumble.wav"), 1, ATTN_NONE);
	I(OFS_RETURN) = qc::VR_SoundOr(QSTR(62363, "equake/rumble.wav"), QSTR(55496, "misc/quake.wav"), QSTR(62364, "sound/equake/rumble.wav"));
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->cVR_OffHand);
	// self.think = earthquake_rumble;
	QSETI(G->self, fld::think, 380937, G->earthquake_rumble);
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 380940, G->time + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_earthq.qc:21
void start_earthquake ()
{
	QCPP_ENTERF(7245, 5);
	// earthquake_active = 1;
	G->earthquake_active = 1.0f;
	// if(self.spawnflags & EQ_RANDOM)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.attack_finished = time + random() * self.delay;
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::attack_finished, 380952, G->time + (F(OFS_RETURN) * E(G->self)->delay));
		// else
		// self.attack_finished = time + self.delay;
	}
	else
	{
		QSETF(G->self, fld::attack_finished, 380957, G->time + E(G->self)->delay);
		// earthquake_rumble();
	}
	qc::earthquake_rumble();
	// };
	QCPP_LEAVE(); return;
}

// rogue_earthq.qc:31
void stop_earthquake ()
{
	QCPP_ENTERF(7246, 7);
	// earthquake_active = 0;
	G->earthquake_active = 0.0f;
	// self.think = start_earthquake;
	QSETI(G->self, fld::think, 380962, G->start_earthquake);
	// if(self.spawnflags & EQ_RANDOM)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.nextthink = time + random() * self.wait;
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::nextthink, 380972, G->time + (F(OFS_RETURN) * E(G->self)->wait));
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.wait;
	QSETF(G->self, fld::nextthink, 380977, G->time + E(G->self)->wait);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED earthquake (0 1 0) (-8 -8 -8) (8 8 8) Random
The Earthquake generator.

delay - duration of the tremor (default 20)
wait - time between tremors (default 60)
weapon - richter scale of movement (default 40)

RANDOM affects the times only. It will change the randomly between
0-n where n is the duration or time between.

weapon - if you give a weapon value of 40, the X and Y displacement
can vary between -20 and +20, a range of 40.
*/
// rogue_earthq.qc:54
void earthquake ()
{
	QCPP_ENTERF(7247, 2);
	// if(!self.delay)
	if (!QI(E(G->self)->delay))
	{
		// self.delay = 20;
		QSETF(G->self, fld::delay, 380982, 20.0f);
	}
	// if(!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 60;
		QSETF(G->self, fld::wait, 380986, 60.0f);
	}
	// if(!self.weapon)
	if (!QI(E(G->self)->weapon))
	{
		// self.weapon = 40;
		QSETF(G->self, fld::weapon, 380990, 40.0f);
	}
	// precache_sound(VR_SoundOr("equake/rumble.wav", "misc/quake.wav", "sound/equake/rumble.wav"));
	QBUILTIN(qb::precache_sound, QF(qc::VR_SoundOr(QSTR(62363, "equake/rumble.wav"), QSTR(55496, "misc/quake.wav"), QSTR(62364, "sound/equake/rumble.wav"))));
	// earthquake_active = 0;
	G->earthquake_active = 0.0f;
	// earthquake_intensity = self.weapon * 0.5;
	G->earthquake_intensity = E(G->self)->weapon * 0.5f;
	// setsize(self, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// self.think = stop_earthquake;
	QSETI(G->self, fld::think, 381005, G->stop_earthquake);
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 381008, G->time + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_earthq.qc:76
void earthquake_touch ()
{
	QCPP_ENTERF(7248, 3);
	float t0;
	// if(self.delay)
	if (E(G->self)->delay != 0.0f)
	{
		// if(self.attack_finished < time)
		if (E(G->self)->attack_finished < G->time)
		{
			// sound(self, CHAN_VOICE, VR_SoundOr("equake/rumble.wav", "misc/quake.wav", "sound/equake/rumble.wav"), 1, ATTN_NORM);
			I(OFS_RETURN) = qc::VR_SoundOr(QSTR(62363, "equake/rumble.wav"), QSTR(55496, "misc/quake.wav"), QSTR(62364, "sound/equake/rumble.wav"));
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
			// self.attack_finished = time + 1;
			QSETF(G->self, fld::attack_finished, 381028, G->time + 1.0f);
		}
		// if(other.classname == "player")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
		{
			// if(other.flags & FL_ONGROUND)
			if ((float)((int)E(G->other)->flags & (int)G->FL_ONGROUND_) != 0.0f)
			{
				// other.velocity_x = other.velocity_x +
				t0 = E(G->other)->velocity.x;
				// (random() * self.weapon * 2) -
				F(OFS_RETURN) = qbi::random();
				t0 = t0 + ((F(OFS_RETURN) * E(G->self)->weapon) * 2.0f);
				// self.weapon;
				t0 = t0 - E(G->self)->weapon;
				QSETF(G->other, fld::velocity_x, 381045, t0);
				// other.velocity_y = other.velocity_y +
				t0 = E(G->other)->velocity.y;
				// (random() * self.weapon * 2) -
				F(OFS_RETURN) = qbi::random();
				t0 = t0 + ((F(OFS_RETURN) * E(G->self)->weapon) * 2.0f);
				// self.weapon;
				t0 = t0 - E(G->self)->weapon;
				QSETF(G->other, fld::velocity_y, 381055, t0);
				// other.velocity_z = other.velocity_z +
				t0 = E(G->other)->velocity.z;
				// (random() * self.weapon * 2) -
				F(OFS_RETURN) = qbi::random();
				t0 = t0 + ((F(OFS_RETURN) * E(G->self)->weapon) * 2.0f);
				// self.weapon;
				t0 = t0 - E(G->self)->weapon;
				QSETF(G->other, fld::velocity_z, 381065, t0);
			}
			// };
		}
	}
	QCPP_LEAVE(); return;
}

// rogue_earthq.qc:104
void rogue_earthquake_use ()
{
	QCPP_ENTERF(7249, 5);
	// self.delay = !self.delay;
	QSETF(G->self, fld::delay, 381070, !E(G->self)->delay);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_earthquake (.5 .5 .5) ?
The Earthquake generator.

Anytime a person is in an active field, they shake. If the trigger is a target, it will be OFF until triggered. It will then toggle between ON and OFF.

weapon - richter scale of movement (default 40)

weapon - if you give a weapon value of 40, the X and Y displacement
can vary between -20 and +20, a range of 40.
*/
// rogue_earthq.qc:119
void trigger_earthquake ()
{
	QCPP_ENTERF(7250, 4);
	// precache_sound(VR_SoundOr("equake/rumble.wav", "misc/quake.wav", "sound/equake/rumble.wav"));
	QBUILTIN(qb::precache_sound, QF(qc::VR_SoundOr(QSTR(62363, "equake/rumble.wav"), QSTR(55496, "misc/quake.wav"), QSTR(62364, "sound/equake/rumble.wav"))));
	// if(!self.weapon)
	if (!QI(E(G->self)->weapon))
	{
		// self.weapon = 40;
		QSETF(G->self, fld::weapon, 381081, 40.0f);
	}
	// self.weapon = self.weapon * 0.5;
	QSETF(G->self, fld::weapon, 381085, E(G->self)->weapon * 0.5f);
	// self.delay = 1;
	QSETF(G->self, fld::delay, 381087, 1.0f);
	// self.touch = earthquake_touch;
	QSETI(G->self, fld::touch, 381089, G->earthquake_touch);
	// if(self.targetname != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->targetname, I(616))))
	{
		// self.use = rogue_earthquake_use;
		QSETI(G->self, fld::use, 381094, G->rogue_earthquake_use);
		// self.delay = 0;
		QSETF(G->self, fld::delay, 381096, 0.0f);
	}
	// InitTrigger();
	qc::InitTrigger();
	// };
	QCPP_LEAVE(); return;
}

// rogue_earthq.qc:140
void kill_earthquake ()
{
	QCPP_ENTERF(7251, 3);
	int eq;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// eq = find(world, classname, "earthquake");
	eq = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62265, "earthquake"));
	// if(eq != world)
	if (eq != G->world)
	{
		// earthquake_active = 0;
		G->earthquake_active = 0.0f;
		// remove(eq);
		QBUILTIN(qb::remove, eq);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_earthquake_kill (.5 .5 .5) ?
Trigger to kill the level-wide earthquake.
*/
// rogue_earthq.qc:158
void trigger_earthquake_kill ()
{
	QCPP_ENTERF(7252, 3);
	// self.touch = kill_earthquake;
	QSETI(G->self, fld::touch, 381115, G->kill_earthquake);
	// InitTrigger();
	qc::InitTrigger();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void earthquake_rumble ()
{
	float *const qg = qcvm->globals;
	qc::earthquake_rumble ();
	QCPP_DONEG();
}
void start_earthquake ()
{
	float *const qg = qcvm->globals;
	qc::start_earthquake ();
	QCPP_DONEG();
}
void stop_earthquake ()
{
	float *const qg = qcvm->globals;
	qc::stop_earthquake ();
	QCPP_DONEG();
}
void earthquake ()
{
	float *const qg = qcvm->globals;
	qc::earthquake ();
	QCPP_DONEG();
}
void earthquake_touch ()
{
	float *const qg = qcvm->globals;
	qc::earthquake_touch ();
	QCPP_DONEG();
}
void rogue_earthquake_use ()
{
	float *const qg = qcvm->globals;
	qc::rogue_earthquake_use ();
	QCPP_DONEG();
}
void trigger_earthquake ()
{
	float *const qg = qcvm->globals;
	qc::trigger_earthquake ();
	QCPP_DONEG();
}
void kill_earthquake ()
{
	float *const qg = qcvm->globals;
	qc::kill_earthquake ();
	QCPP_DONEG();
}
void trigger_earthquake_kill ()
{
	float *const qg = qcvm->globals;
	qc::trigger_earthquake_kill ();
	QCPP_DONEG();
}
} // namespace qct
