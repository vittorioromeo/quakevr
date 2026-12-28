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
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int classname = 28;
} // namespace fld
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
	if (self->attack_finished < G->time)
	{
		qc::stop_earthquake (self);
		return;
	}
	qc::sound (self,
	           qk::CHAN_VOICE,
	           qc::VR_SoundOr (qstr::equake_rumble_wav, qstr::misc_quake_wav, qstr::sound_equake_rumble_wav),
	           1.0f,
	           qk::ATTN_NONE);
	self.set (&qfields::think, game::Fn (fnum::earthquake_rumble));
	self.set (&qfields::nextthink, G->time + 1.0f);
}

// rogue_earthq.qc:21
void start_earthquake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::start_earthquake);
	G->earthquake_active = 1.0f;
	if ((float)((int)self->spawnflags & (int)qk::EQ_RANDOM) != 0.0f)
	{
		self.set (&qfields::attack_finished, G->time + (qbi::random () * self->delay));
	}
	else
	{
		self.set (&qfields::attack_finished, G->time + self->delay);
	}
	qc::earthquake_rumble (self);
}

// rogue_earthq.qc:31
void stop_earthquake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::stop_earthquake);
	G->earthquake_active = 0.0f;
	self.set (&qfields::think, game::Fn (fnum::start_earthquake));
	if ((float)((int)self->spawnflags & (int)qk::EQ_RANDOM) != 0.0f)
	{
		self.set (&qfields::nextthink, G->time + (qbi::random () * self->wait));
		return;
	}
	self.set (&qfields::nextthink, G->time + self->wait);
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
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 20.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 60.0f);
	}
	if (!QI (self->weapon))
	{
		self.set (&qfields::weapon, 40.0f);
	}
	bi::precache_sound (
	    Str (QI (qc::VR_SoundOr (qstr::equake_rumble_wav, qstr::misc_quake_wav, qstr::sound_equake_rumble_wav).bits ())));
	G->earthquake_active = 0.0f;
	G->earthquake_intensity = self->weapon * 0.5f;
	bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::think, game::Fn (fnum::stop_earthquake));
	self.set (&qfields::nextthink, G->time + 1.0f);
}

// rogue_earthq.qc:76
void earthquake_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::earthquake_touch);
	if (self->delay != 0.0f)
	{
		if (self->attack_finished < G->time)
		{
			qc::sound (self,
			           qk::CHAN_VOICE,
			           qc::VR_SoundOr (qstr::equake_rumble_wav, qstr::misc_quake_wav, qstr::sound_equake_rumble_wav),
			           1.0f,
			           qk::ATTN_NORM);
			self.set (&qfields::attack_finished, G->time + 1.0f);
		}
		if (QCPP_SEQ (E (G->other)->classname, qstr::player))
		{
			if ((float)((int)E (G->other)->flags & (int)qk::FL_ONGROUND) != 0.0f)
			{
				QSETF (G->other,
				       fld::velocity_x,
				       381045,
				       (E (G->other)->velocity.x + ((qbi::random () * self->weapon) * 2.0f)) - self->weapon);
				QSETF (G->other,
				       fld::velocity_y,
				       381055,
				       (E (G->other)->velocity.y + ((qbi::random () * self->weapon) * 2.0f)) - self->weapon);
				QSETF (G->other,
				       fld::velocity_z,
				       381065,
				       (E (G->other)->velocity.z + ((qbi::random () * self->weapon) * 2.0f)) - self->weapon);
			}
		}
	}
}

// rogue_earthq.qc:104
void rogue_earthquake_use (Ent self)
{
	const FnFrame frame (fnum::rogue_earthquake_use);
	self.set (&qfields::delay, !self->delay);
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
	bi::precache_sound (
	    Str (QI (qc::VR_SoundOr (qstr::equake_rumble_wav, qstr::misc_quake_wav, qstr::sound_equake_rumble_wav).bits ())));
	if (!QI (self->weapon))
	{
		self.set (&qfields::weapon, 40.0f);
	}
	self.set (&qfields::weapon, self->weapon * 0.5f);
	self.set (&qfields::delay, 1.0f);
	self.set (&qfields::touch, game::Fn (fnum::earthquake_touch));
	if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		self.set (&qfields::use, game::Fn (fnum::rogue_earthquake_use));
		self.set (&qfields::delay, 0.0f);
	}
	qc::InitTrigger (self);
}

// rogue_earthq.qc:140
void kill_earthquake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::kill_earthquake);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	int eq = bi::find (G->world, fld::classname, qstr::earthquake).ofs ();
	if (eq != G->world.ofs ())
	{
		G->earthquake_active = 0.0f;
		bi::remove (Ent (eq));
	}
}

/*QUAKED trigger_earthquake_kill (.5 .5 .5) ?
Trigger to kill the level-wide earthquake.
*/
// rogue_earthq.qc:158
void trigger_earthquake_kill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_earthquake_kill);
	self.set (&qfields::touch, G->kill_earthquake);
	qc::InitTrigger (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
