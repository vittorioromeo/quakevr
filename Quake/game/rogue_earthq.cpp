// rogue_earthq.cpp -- the game code of QuakeC's rogue_earthq.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/rogue_earthq.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int earthquake_rumble = 7244;
constexpr int start_earthquake = 7245;
constexpr int stop_earthquake = 7246;
constexpr int earthquake = 7247;
constexpr int earthquake_touch = 7248;
constexpr int rogue_earthquake_use = 7249;
constexpr int trigger_earthquake = 7250;
constexpr int kill_earthquake = 7251;
constexpr int trigger_earthquake_kill = 7252;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm earthquake {62265}; // "earthquake"
constexpr game::StrImm equake_rumble_wav {62363}; // "equake/rumble.wav"
constexpr game::StrImm misc_quake_wav {55496}; // "misc/quake.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm sound_equake_rumble_wav {62364}; // "sound/equake/rumble.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// rogue_earthq.qc:9
void earthquake_rumble (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::earthquake_rumble);
	// if(self.attack_finished < time)
	if (self->attack_finished < G->time)
	{
		// stop_earthquake();
		qc::stop_earthquake (self);
		// };
		return;
	}
	// sound(self, CHAN_VOICE, VR_SoundOr("equake/rumble.wav", "misc/quake.wav", "sound/equake/rumble.wav"), 1, ATTN_NONE);
	I (OFS_RETURN) = qc::VR_SoundOr (qstr::equake_rumble_wav, qstr::misc_quake_wav, qstr::sound_equake_rumble_wav).id ();
	qc::sound (self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NONE);
	// self.think = earthquake_rumble;
	self.set (&qfields::think, G->earthquake_rumble);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// };
}

// rogue_earthq.qc:21
void start_earthquake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::start_earthquake);
	// earthquake_active = 1;
	G->earthquake_active = 1.0f;
	// if(self.spawnflags & EQ_RANDOM)
	if ((float)((int)self->spawnflags & (int)qk::EQ_RANDOM) != 0.0f)
	{
		// self.attack_finished = time + random() * self.delay;
		F (OFS_RETURN) = qbi::random ();
		self.set (&qfields::attack_finished, G->time + (F (OFS_RETURN) * self->delay));
		// else
		// self.attack_finished = time + self.delay;
	}
	else
	{
		self.set (&qfields::attack_finished, G->time + self->delay);
		// earthquake_rumble();
	}
	qc::earthquake_rumble (self);
	// };
}

// rogue_earthq.qc:31
void stop_earthquake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::stop_earthquake);
	// earthquake_active = 0;
	G->earthquake_active = 0.0f;
	// self.think = start_earthquake;
	self.set (&qfields::think, G->start_earthquake);
	// if(self.spawnflags & EQ_RANDOM)
	if ((float)((int)self->spawnflags & (int)qk::EQ_RANDOM) != 0.0f)
	{
		// self.nextthink = time + random() * self.wait;
		F (OFS_RETURN) = qbi::random ();
		self.set (&qfields::nextthink, G->time + (F (OFS_RETURN) * self->wait));
		// };
		return;
	}
	// self.nextthink = time + self.wait;
	self.set (&qfields::nextthink, G->time + self->wait);
	// };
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
void earthquake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::earthquake);
	// if(!self.delay)
	if (!QI (self->delay))
	{
		// self.delay = 20;
		self.set (&qfields::delay, 20.0f);
	}
	// if(!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 60;
		self.set (&qfields::wait, 60.0f);
	}
	// if(!self.weapon)
	if (!QI (self->weapon))
	{
		// self.weapon = 40;
		self.set (&qfields::weapon, 40.0f);
	}
	// precache_sound(VR_SoundOr("equake/rumble.wav", "misc/quake.wav", "sound/equake/rumble.wav"));
	bi::precache_sound (
	    Str (QI (qc::VR_SoundOr (qstr::equake_rumble_wav, qstr::misc_quake_wav, qstr::sound_equake_rumble_wav).bits ())));
	// earthquake_active = 0;
	G->earthquake_active = 0.0f;
	// earthquake_intensity = self.weapon * 0.5;
	G->earthquake_intensity = self->weapon * 0.5f;
	// setsize(self, '0 0 0', '0 0 0');
	bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.think = stop_earthquake;
	self.set (&qfields::think, G->stop_earthquake);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// };
}

// rogue_earthq.qc:76
void earthquake_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::earthquake_touch);
	float t0;
	// if(self.delay)
	if (self->delay != 0.0f)
	{
		// if(self.attack_finished < time)
		if (self->attack_finished < G->time)
		{
			// sound(self, CHAN_VOICE, VR_SoundOr("equake/rumble.wav", "misc/quake.wav", "sound/equake/rumble.wav"), 1, ATTN_NORM);
			I (OFS_RETURN) = qc::VR_SoundOr (qstr::equake_rumble_wav, qstr::misc_quake_wav, qstr::sound_equake_rumble_wav)
			                     .id ();
			qc::sound (self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
			// self.attack_finished = time + 1;
			self.set (&qfields::attack_finished, G->time + 1.0f);
		}
		// if(other.classname == "player")
		if (QCPP_SEQ (E (G->other)->classname, qstr::player))
		{
			// if(other.flags & FL_ONGROUND)
			if ((float)((int)E (G->other)->flags & (int)qk::FL_ONGROUND) != 0.0f)
			{
				// other.velocity_x = other.velocity_x +
				t0 = E (G->other)->velocity.x;
				// (random() * self.weapon * 2) -
				F (OFS_RETURN) = qbi::random ();
				t0 = t0 + ((F (OFS_RETURN) * self->weapon) * 2.0f);
				// self.weapon;
				t0 = t0 - self->weapon;
				QSETF (G->other, fld::velocity_x, 381045, t0);
				// other.velocity_y = other.velocity_y +
				t0 = E (G->other)->velocity.y;
				// (random() * self.weapon * 2) -
				F (OFS_RETURN) = qbi::random ();
				t0 = t0 + ((F (OFS_RETURN) * self->weapon) * 2.0f);
				// self.weapon;
				t0 = t0 - self->weapon;
				QSETF (G->other, fld::velocity_y, 381055, t0);
				// other.velocity_z = other.velocity_z +
				t0 = E (G->other)->velocity.z;
				// (random() * self.weapon * 2) -
				F (OFS_RETURN) = qbi::random ();
				t0 = t0 + ((F (OFS_RETURN) * self->weapon) * 2.0f);
				// self.weapon;
				t0 = t0 - self->weapon;
				QSETF (G->other, fld::velocity_z, 381065, t0);
			}
			// };
		}
	}
}

// rogue_earthq.qc:104
void rogue_earthquake_use (Ent self)
{
	const FnFrame frame (fnum::rogue_earthquake_use);
	// self.delay = !self.delay;
	self.set (&qfields::delay, !self->delay);
	// };
}

/*QUAKED trigger_earthquake (.5 .5 .5) ?
The Earthquake generator.

Anytime a person is in an active field, they shake. If the trigger is a target, it will be OFF until triggered. It will then toggle between ON and OFF.

weapon - richter scale of movement (default 40)

weapon - if you give a weapon value of 40, the X and Y displacement
can vary between -20 and +20, a range of 40.
*/
// rogue_earthq.qc:119
void trigger_earthquake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_earthquake);
	// precache_sound(VR_SoundOr("equake/rumble.wav", "misc/quake.wav", "sound/equake/rumble.wav"));
	bi::precache_sound (
	    Str (QI (qc::VR_SoundOr (qstr::equake_rumble_wav, qstr::misc_quake_wav, qstr::sound_equake_rumble_wav).bits ())));
	// if(!self.weapon)
	if (!QI (self->weapon))
	{
		// self.weapon = 40;
		self.set (&qfields::weapon, 40.0f);
	}
	// self.weapon = self.weapon * 0.5;
	self.set (&qfields::weapon, self->weapon * 0.5f);
	// self.delay = 1;
	self.set (&qfields::delay, 1.0f);
	// self.touch = earthquake_touch;
	self.set (&qfields::touch, G->earthquake_touch);
	// if(self.targetname != NULLSTR)
	if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		// self.use = rogue_earthquake_use;
		self.set (&qfields::use, G->rogue_earthquake_use);
		// self.delay = 0;
		self.set (&qfields::delay, 0.0f);
	}
	// InitTrigger();
	qc::InitTrigger (self);
	// };
}

// rogue_earthq.qc:140
void kill_earthquake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::kill_earthquake);
	int eq;
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// eq = find(world, classname, "earthquake");
	eq = bi::find (G->world, fld::classname, qstr::earthquake).ofs ();
	// if(eq != world)
	if (eq != G->world.ofs ())
	{
		// earthquake_active = 0;
		G->earthquake_active = 0.0f;
		// remove(eq);
		bi::remove (Ent (eq));
	}
	// };
}

/*QUAKED trigger_earthquake_kill (.5 .5 .5) ?
Trigger to kill the level-wide earthquake.
*/
// rogue_earthq.qc:158
void trigger_earthquake_kill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_earthquake_kill);
	// self.touch = kill_earthquake;
	self.set (&qfields::touch, G->kill_earthquake);
	// InitTrigger();
	qc::InitTrigger (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void earthquake_rumble ()
{
	float* const qg = qcvm->globals;
	qc::earthquake_rumble (game::self ());
	QCPP_DONEG ();
}
void start_earthquake ()
{
	float* const qg = qcvm->globals;
	qc::start_earthquake (game::self ());
	QCPP_DONEG ();
}
void stop_earthquake ()
{
	float* const qg = qcvm->globals;
	qc::stop_earthquake (game::self ());
	QCPP_DONEG ();
}
void earthquake ()
{
	float* const qg = qcvm->globals;
	qc::earthquake (game::self ());
	QCPP_DONEG ();
}
void earthquake_touch ()
{
	float* const qg = qcvm->globals;
	qc::earthquake_touch (game::self ());
	QCPP_DONEG ();
}
void rogue_earthquake_use ()
{
	float* const qg = qcvm->globals;
	qc::rogue_earthquake_use (game::self ());
	QCPP_DONEG ();
}
void trigger_earthquake ()
{
	float* const qg = qcvm->globals;
	qc::trigger_earthquake (game::self ());
	QCPP_DONEG ();
}
void kill_earthquake ()
{
	float* const qg = qcvm->globals;
	qc::kill_earthquake ();
	QCPP_DONEG ();
}
void trigger_earthquake_kill ()
{
	float* const qg = qcvm->globals;
	qc::trigger_earthquake_kill (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
