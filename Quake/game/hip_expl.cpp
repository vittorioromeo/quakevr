// hip_expl.cpp -- the game code of QuakeC's hip_expl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/weapons.h"
#include "gview/hip_expl.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int exploder_fire = 6509;
constexpr int exploder_use = 6510;
constexpr int func_exploder = 6511;
constexpr int multi_exploder_fire = 6512;
constexpr int multi_explosion = 6513;
constexpr int multi_exploder_use = 6514;
constexpr int func_multi_exploder = 6515;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm exploder {62098}; // "exploder"
constexpr game::StrImm misc_longexpl_wav {61175}; // "misc/longexpl.wav"
constexpr game::StrImm misc_shortexp_wav {61174}; // "misc/shortexp.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_expl.qc:11
void exploder_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::exploder_fire);
	int t0;
	// temp = self;
	t0 = G->self.ofs ();
	// activator = other;
	G->activator = G->other;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self = temp;
	G->self = Ent (t0);
	// other = self;
	G->other = G->self;
	// if(self.dmg<120)
	if (E (G->self)->dmg < 120.0f)
	{
		// sound(self , CHAN_AUTO, "misc/shortexp.wav", self.volume, self.speed);
		qc::sound (G->self, qk::CHAN_AUTO, qstr::misc_shortexp_wav, E (G->self)->volume, E (G->self)->speed);
		// else
		// sound(self , CHAN_AUTO, "misc/longexpl.wav", self.volume, self.speed);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_AUTO, qstr::misc_longexpl_wav, E (G->self)->volume, E (G->self)->speed);
		// T_RadiusDamage(self, self.owner, self.dmg, other);
	}
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->other);
	// if(self.spawnflags & USE_PARTICLES)
	if ((float)((int)E (G->self)->spawnflags & (int)qk::USE_PARTICLES) != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteVec3(MSG_BROADCAST, self.origin);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	}
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// };
}

// hip_expl.qc:38
void exploder_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::exploder_use);
	// if(self.delay)
	if (E (G->self)->delay != 0.0f)
	{
		// self.nextthink = time + self.delay;
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		// self.delay = 0;
		game::self ().set (&qfields::delay, 0.0f);
		// self.think = exploder_fire;
		game::self ().set (&qfields::think, G->exploder_fire);
		// };
		return;
	}
	// exploder_fire();
	qc::exploder_fire ();
	// };
}

/*QUAKED func_exploder (0.4 0 0) (0 0 0) (8 8 8) particles
  Spawns an explosion when triggered.  Triggers any targets.

  "dmg" specifies how much damage to cause.  Negative values
  indicate no damage.  Default or 0 indicates 120.
  "volume" volume at which to play explosions (default 1.0)
  "speed" attenuation for explosions (default normal)
*/
// hip_expl.qc:60
void func_exploder (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_exploder);
	// precache_sound("misc/shortexp.wav");
	bi::precache_sound (qstr::misc_shortexp_wav);
	// precache_sound("misc/longexpl.wav");
	bi::precache_sound (qstr::misc_longexpl_wav);
	// self.classname = "exploder";
	self.set (&qfields::classname, qstr::exploder);
	// self.use = exploder_use;
	self.set (&qfields::use, G->exploder_use);
	// if(self.dmg == 0)
	if (self->dmg == 0.0f)
	{
		// self.dmg = 120;
		self.set (&qfields::dmg, 120.0f);
	}
	// if(self.dmg < 0)
	if (self->dmg < 0.0f)
	{
		// self.dmg = 0;
		self.set (&qfields::dmg, 0.0f);
	}
	// if(self.speed == 0)
	if (self->speed == 0.0f)
	{
		// self.speed = 1;
		self.set (&qfields::speed, 1.0f);
	}
	// if(self.volume == 0)
	if (self->volume == 0.0f)
	{
		// self.volume = 1.0;
		self.set (&qfields::volume, 1.0f);
	}
	// };
}

// hip_expl.qc:85
void multi_exploder_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_exploder_fire);
	float t1;
	int t0, expl;
	// self.nextthink = time + self.wait;
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->wait);
	// if(self.state == 0)
	if (E (G->self)->state == 0.0f)
	{
		// self.state = 1;
		game::self ().set (&qfields::state, 1.0f);
		// self.duration = time + self.duration;
		game::self ().set (&qfields::duration, G->time + E (G->self)->duration);
		// temp = self;
		t0 = G->self.ofs ();
		// activator = other;
		G->activator = G->other;
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
		// self = temp;
		G->self = Ent (t0);
		// other = self;
		G->other = G->self;
	}
	// if(time > self.duration)
	if (G->time > E (G->self)->duration)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// expl = spawn();
	expl = bi::spawn ().ofs ();
	// expl.owner = self.owner;
	Ent (expl).set (&qfields::owner, E (G->self)->owner);
	// expl.dmg = self.dmg;
	Ent (expl).set (&qfields::dmg, E (G->self)->dmg);
	// expl.origin_x = self.absmin_x + (random() * (self.absmax_x - self.absmin_x));
	t1 = E (G->self)->absmin.x;
	F (OFS_RETURN) = qbi::random ();
	t1 = t1 + (F (OFS_RETURN) * (E (G->self)->absmax.x - E (G->self)->absmin.x));
	QSETF (expl, fld::origin_x, 366950, t1);
	// expl.origin_y = self.absmin_y + (random() * (self.absmax_y - self.absmin_y));
	t1 = E (G->self)->absmin.y;
	F (OFS_RETURN) = qbi::random ();
	t1 = t1 + (F (OFS_RETURN) * (E (G->self)->absmax.y - E (G->self)->absmin.y));
	QSETF (expl, fld::origin_y, 366959, t1);
	// expl.origin_z = self.absmin_z + (random() * (self.absmax_z - self.absmin_z));
	t1 = E (G->self)->absmin.z;
	F (OFS_RETURN) = qbi::random ();
	t1 = t1 + (F (OFS_RETURN) * (E (G->self)->absmax.z - E (G->self)->absmin.z));
	QSETF (expl, fld::origin_z, 366968, t1);
	// sound(expl , CHAN_VOICE, "misc/shortexp.wav", self.volume, self.speed);
	qc::sound (Ent (expl), qk::CHAN_VOICE, qstr::misc_shortexp_wav, E (G->self)->volume, E (G->self)->speed);
	// T_RadiusDamage(expl, self.owner, self.dmg, other);
	qc::T_RadiusDamage (Ent (expl), Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->other);
	// if(self.spawnflags & USE_PARTICLES)
	if ((float)((int)E (G->self)->spawnflags & (int)qk::USE_PARTICLES) != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteVec3(MSG_BROADCAST, expl.origin);
		qc::WriteVec3 (to::everyoneLossy (), E (expl)->origin);
	}
	// temp = self;
	t0 = G->self.ofs ();
	// self = expl;
	G->self = Ent (expl);
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// self = temp;
	G->self = Ent (t0);
	// };
}

// hip_expl.qc:126
void multi_explosion (glm::vec3 loc, float rad, float damage, float dur, float pause, float vol)
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_explosion);
	int t0;
	// temp = self;
	t0 = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// self.origin = loc;
	QSETV3 (G->self, fld::origin_x, 367002, loc);
	// self.dmg = damage;
	game::self ().set (&qfields::dmg, damage);
	// self.duration = dur;
	game::self ().set (&qfields::duration, dur);
	// self.wait = pause;
	game::self ().set (&qfields::wait, pause);
	// self.owner = world;
	game::self ().set (&qfields::owner, G->world);
	// self.absmin = self.origin - (rad * '1 1 1');
	game::self ().set (&qfields::absmin, E (G->self)->origin - (rad * glm::vec3 (1.0f, 1.0f, 1.0f)));
	// self.absmax = self.origin + (rad * '1 1 1');
	game::self ().set (&qfields::absmax, E (G->self)->origin + (rad * glm::vec3 (1.0f, 1.0f, 1.0f)));
	// self.think = multi_exploder_fire;
	game::self ().set (&qfields::think, G->multi_exploder_fire);
	// self.volume = vol;
	game::self ().set (&qfields::volume, vol);
	// multi_exploder_fire();
	qc::multi_exploder_fire ();
	// self = temp;
	G->self = Ent (t0);
	// };
}

// hip_expl.qc:145
void multi_exploder_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_exploder_use);
	// if(self.delay)
	if (E (G->self)->delay != 0.0f)
	{
		// self.nextthink = time + self.delay;
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		// self.delay = 0;
		game::self ().set (&qfields::delay, 0.0f);
		// self.think = multi_exploder_fire;
		game::self ().set (&qfields::think, G->multi_exploder_fire);
		// };
		return;
	}
	// self.think = multi_exploder_fire;
	game::self ().set (&qfields::think, G->multi_exploder_fire);
	// multi_exploder_fire();
	qc::multi_exploder_fire ();
	// };
}

/*QUAKED func_multi_exploder (0.4 0 0) ?
  Spawns an explosion when triggered.  Triggers any targets.
  size of brush determines where explosions will occur.

  "dmg" specifies how much damage to cause from each explosion
  Negative values indicate no damage.  Default or 0 indicates 120.
  "delay" delay before exploding (Default 0 seconds)
  "duration" how long to explode for(Default 1 second)
  "wait" time between each explosion (default 0.25 seconds)
  "volume" volume to play explosion sound at (default 0.5)
  "speed" attenuation for explosions (default normal)

*/
// hip_expl.qc:173
void func_multi_exploder (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_multi_exploder);
	// precache_sound("misc/shortexp.wav");
	bi::precache_sound (qstr::misc_shortexp_wav);
	// precache_sound("misc/longexpl.wav");
	bi::precache_sound (qstr::misc_longexpl_wav);
	// self.classname = "exploder";
	self.set (&qfields::classname, qstr::exploder);
	// self.use = multi_exploder_use;
	self.set (&qfields::use, G->multi_exploder_use);
	// setmodel(self,self.model);
	bi::setmodel (self, self->model);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// if(self.dmg == 0)
	if (self->dmg == 0.0f)
	{
		// self.dmg = 120;
		self.set (&qfields::dmg, 120.0f);
	}
	// if(self.dmg < 0)
	if (self->dmg < 0.0f)
	{
		// self.dmg = 0;
		self.set (&qfields::dmg, 0.0f);
	}
	// if(self.duration == 0)
	if (self->duration == 0.0f)
	{
		// self.duration = 1.0;
		self.set (&qfields::duration, 1.0f);
	}
	// if(self.speed == 0)
	if (self->speed == 0.0f)
	{
		// self.speed = 1.0;
		self.set (&qfields::speed, 1.0f);
	}
	// if(self.volume == 0)
	if (self->volume == 0.0f)
	{
		// self.volume = 0.5;
		self.set (&qfields::volume, 0.5f);
	}
	// if(self.wait == 0)
	if (self->wait == 0.0f)
	{
		// self.wait = 0.25;
		self.set (&qfields::wait, 0.25f);
	}
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void exploder_fire ()
{
	float* const qg = qcvm->globals;
	qc::exploder_fire ();
	QCPP_DONEG ();
}
void exploder_use ()
{
	float* const qg = qcvm->globals;
	qc::exploder_use ();
	QCPP_DONEG ();
}
void func_exploder ()
{
	float* const qg = qcvm->globals;
	qc::func_exploder (game::self ());
	QCPP_DONEG ();
}
void multi_exploder_fire ()
{
	float* const qg = qcvm->globals;
	qc::multi_exploder_fire ();
	QCPP_DONEG ();
}
void multi_explosion ()
{
	float* const qg = qcvm->globals;
	qc::multi_explosion (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void multi_exploder_use ()
{
	float* const qg = qcvm->globals;
	qc::multi_exploder_use ();
	QCPP_DONEG ();
}
void func_multi_exploder ()
{
	float* const qg = qcvm->globals;
	qc::func_multi_exploder (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
