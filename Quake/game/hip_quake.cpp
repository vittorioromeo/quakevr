// hip_quake.cpp -- the game code of QuakeC's hip_quake.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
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
constexpr int velocity = 16;
constexpr int classname = 28;
constexpr int use = 43;
constexpr int think = 44;
constexpr int dmg = 518;
} // namespace fld
namespace qb
{
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// hip_quake.qc:12
void StopEarthQuake ()
{
	QCPP_ENTERF(7048, 2);
	// hip_earthquake = 0;
	G->hip_earthquake = 0.0f;
	// };
	QCPP_LEAVE(); return;
}

// hip_quake.qc:17
void EarthQuakeTime (float value)
{
	QCPP_ENTERF(7049, 3);
	// value = value + time;
	value = value + G->time;
	// if(value > hip_earthquake)
	if (value > G->hip_earthquake)
	{
		// hip_earthquake = value;
		G->hip_earthquake = value;
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_quake.qc:26
void earthquake_prethink ()
{
	QCPP_ENTERF(7050, 1);
	// };
	QCPP_LEAVE(); return;
}

// hip_quake.qc:35
void earthquake_postthink ()
{
	QCPP_ENTERF(7051, 2);
	glm::vec3 v0, v1;
	// if(hip_earthquake > time)
	if (G->hip_earthquake > G->time)
	{
		// if(quakeactive == 0)
		if (G->quakeactive == 0.0f)
		{
			// sound(self, CHAN_VOICE, "misc/quake.wav", 1, ATTN_NONE);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55496, "misc/quake.wav"), 1.0f, G->cVR_OffHand);
			// quakeactive = 1;
			G->quakeactive = 1.0f;
		}
		// if(self.flags & FL_ONGROUND)
		if (!((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)) goto s375379;
		// self.velocity = self.velocity + (random() * '0 0 150');
		v0 = E(G->self)->velocity;
		v1 = qbi::random() * glm::vec3(0.0f, 0.0f, 150.0f);
		QSETV3(G->self, fld::velocity, 375367, v0 + v1);
		// };
		QCPP_LEAVE(); return;
	}
	// if(quakeactive == 1)
	if (G->quakeactive == 1.0f)
	{
		// sound(self, CHAN_VOICE, "misc/quakeend.wav", 1, ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55497, "misc/quakeend.wav"), 1.0f, G->cVR_OffHand);
		// quakeactive = 0;
		G->quakeactive = 0.0f;
	}
	// };
s375379:
	QCPP_LEAVE(); return;
}

// hip_quake.qc:62
void hip_earthquake_use ()
{
	QCPP_ENTERF(7052, 2);
	// EarthQuakeTime(self.dmg);
	F(OFS_PARM0) = E(G->self)->dmg;
	QCPP_CALL(375381, 1, qct::EarthQuakeTime);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_earthquake (0 0 0.5) (0 0 0) (32 32 32)
Causes an earthquake.  Triggers targets.

"dmg" is the duration of the earthquake.  Default is 0.8 seconds.
*/
// hip_quake.qc:73
void func_earthquake ()
{
	QCPP_ENTERF(7053, 3);
	// quakeactive = 0;
	G->quakeactive = 0.0f;
	// precache_sound("misc/quake.wav");
	QBUILTIN(qb::precache_sound, QSTR(55496, "misc/quake.wav"));
	// precache_sound("misc/quakeend.wav");
	QBUILTIN(qb::precache_sound, QSTR(55497, "misc/quakeend.wav"));
	// self.classname = "earthquake";
	QSETI(G->self, fld::classname, 375388, QSTR(62265, "earthquake"));
	// self.use = hip_earthquake_use;
	QSETI(G->self, fld::use, 375390, G->hip_earthquake_use);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 375392, G->SUB_Null);
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// self.dmg = 0.8;
		QSETF(G->self, fld::dmg, 375396, 0.800000012f);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void StopEarthQuake ()
{
	float *const qg = qcvm->globals;
	qc::StopEarthQuake ();
	QCPP_DONEG();
}
void EarthQuakeTime ()
{
	float *const qg = qcvm->globals;
	qc::EarthQuakeTime (F(OFS_PARM0));
	QCPP_DONEG();
}
void earthquake_prethink ()
{
	float *const qg = qcvm->globals;
	qc::earthquake_prethink ();
	QCPP_DONEG();
}
void earthquake_postthink ()
{
	float *const qg = qcvm->globals;
	qc::earthquake_postthink ();
	QCPP_DONEG();
}
void hip_earthquake_use ()
{
	float *const qg = qcvm->globals;
	qc::hip_earthquake_use ();
	QCPP_DONEG();
}
void func_earthquake ()
{
	float *const qg = qcvm->globals;
	qc::func_earthquake ();
	QCPP_DONEG();
}
} // namespace qct
