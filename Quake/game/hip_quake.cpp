// hip_quake.cpp -- the game code of QuakeC's hip_quake.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/frikbot.h"
#include "gview/hip_quake.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int StopEarthQuake = 7048;
constexpr int EarthQuakeTime = 7049;
constexpr int earthquake_prethink = 7050;
constexpr int earthquake_postthink = 7051;
constexpr int hip_earthquake_use = 7052;
constexpr int func_earthquake = 7053;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm earthquake {62265}; // "earthquake"
constexpr game::StrImm misc_quake_wav {55496}; // "misc/quake.wav"
constexpr game::StrImm misc_quakeend_wav {55497}; // "misc/quakeend.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_quake.qc:12
void StopEarthQuake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::StopEarthQuake);
	// hip_earthquake = 0;
	G->hip_earthquake = 0.0f;
	// };
}

// hip_quake.qc:17
void EarthQuakeTime (float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::EarthQuakeTime);
	// value = value + time;
	value = value + G->time;
	// if(value > hip_earthquake)
	if (value > G->hip_earthquake)
	{
		// hip_earthquake = value;
		G->hip_earthquake = value;
	}
	// };
}

// hip_quake.qc:26
void earthquake_prethink ()
{
	const FnFrame frame (fnum::earthquake_prethink);
	// };
}

// hip_quake.qc:35
void earthquake_postthink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::earthquake_postthink);
	glm::vec3 v0, v1;
	// if(hip_earthquake > time)
	if (G->hip_earthquake > G->time)
	{
		// if(quakeactive == 0)
		if (G->quakeactive == 0.0f)
		{
			// sound(self, CHAN_VOICE, "misc/quake.wav", 1, ATTN_NONE);
			qc::sound (self, qk::CHAN_VOICE, qstr::misc_quake_wav, 1.0f, qk::ATTN_NONE);
			// quakeactive = 1;
			G->quakeactive = 1.0f;
		}
		// if(self.flags & FL_ONGROUND)
		if (!((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f))
		{
			return;
		}
		// self.velocity = self.velocity + (random() * '0 0 150');
		v0 = self->velocity;
		v1 = qbi::random () * glm::vec3 (0.0f, 0.0f, 150.0f);
		self.set (&qfields::velocity, v0 + v1);
		// };
		return;
	}
	// if(quakeactive == 1)
	if (G->quakeactive == 1.0f)
	{
		// sound(self, CHAN_VOICE, "misc/quakeend.wav", 1, ATTN_NONE);
		qc::sound (self, qk::CHAN_VOICE, qstr::misc_quakeend_wav, 1.0f, qk::ATTN_NONE);
		// quakeactive = 0;
		G->quakeactive = 0.0f;
	}
	// };
}

// hip_quake.qc:62
void hip_earthquake_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hip_earthquake_use);
	// EarthQuakeTime(self.dmg);
	qc::EarthQuakeTime (self->dmg);
	// };
}

/*QUAKED func_earthquake (0 0 0.5) (0 0 0) (32 32 32)
Causes an earthquake.  Triggers targets.

"dmg" is the duration of the earthquake.  Default is 0.8 seconds.
*/
// hip_quake.qc:73
void func_earthquake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_earthquake);
	// quakeactive = 0;
	G->quakeactive = 0.0f;
	// precache_sound("misc/quake.wav");
	bi::precache_sound (qstr::misc_quake_wav);
	// precache_sound("misc/quakeend.wav");
	bi::precache_sound (qstr::misc_quakeend_wav);
	// self.classname = "earthquake";
	self.set (&qfields::classname, qstr::earthquake);
	// self.use = hip_earthquake_use;
	self.set (&qfields::use, G->hip_earthquake_use);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// if(!self.dmg)
	if (!QI (self->dmg))
	{
		// self.dmg = 0.8;
		self.set (&qfields::dmg, 0.800000012f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void StopEarthQuake ()
{
	float* const qg = qcvm->globals;
	qc::StopEarthQuake ();
	QCPP_DONEG ();
}
void EarthQuakeTime ()
{
	float* const qg = qcvm->globals;
	qc::EarthQuakeTime (F (OFS_PARM0));
	QCPP_DONEG ();
}
void earthquake_prethink ()
{
	float* const qg = qcvm->globals;
	qc::earthquake_prethink ();
	QCPP_DONEG ();
}
void earthquake_postthink ()
{
	float* const qg = qcvm->globals;
	qc::earthquake_postthink (game::self ());
	QCPP_DONEG ();
}
void hip_earthquake_use ()
{
	float* const qg = qcvm->globals;
	qc::hip_earthquake_use (game::self ());
	QCPP_DONEG ();
}
void func_earthquake ()
{
	float* const qg = qcvm->globals;
	qc::func_earthquake (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
