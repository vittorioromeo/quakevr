// hip_expl.cpp -- the game code of QuakeC's hip_expl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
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
constexpr int delay = 512;
constexpr int think = 44;
constexpr int classname = 28;
constexpr int use = 43;
constexpr int dmg = 518;
constexpr int speed = 470;
constexpr int volume = 540;
constexpr int state = 529;
constexpr int duration = 2769;
constexpr int owner = 95;
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
constexpr int wait = 511;
constexpr int absmin = 1;
constexpr int absmax = 4;
constexpr int movetype = 8;
constexpr int modelindex = 0;
constexpr int model = 29;
} // namespace fld
namespace qb
{
constexpr int WriteVec3 = 273;
constexpr int precache_sound = 18;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// hip_expl.qc:11
void exploder_fire ()
{
	QCPP_ENTERF(6509, 3);
	int t0;
	// temp = self;
	t0 = G->self;
	// activator = other;
	G->activator = G->other;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self = temp;
	G->self = t0;
	// other = self;
	G->other = G->self;
	// if(self.dmg<120)
	if (E(G->self)->dmg < 120.0f)
	{
		// sound(self , CHAN_AUTO, "misc/shortexp.wav", self.volume, self.speed);
		qc::sound(G->self, G->cVR_OffHand, QSTR(61174, "misc/shortexp.wav"), E(G->self)->volume, E(G->self)->speed);
		// else
		// sound(self , CHAN_AUTO, "misc/longexpl.wav", self.volume, self.speed);
	}
	else
	{
		qc::sound(G->self, G->cVR_OffHand, QSTR(61175, "misc/longexpl.wav"), E(G->self)->volume, E(G->self)->speed);
		// T_RadiusDamage(self, self.owner, self.dmg, other);
	}
	qc::T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg, G->other);
	// if(self.spawnflags & USE_PARTICLES)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteVec3(MSG_BROADCAST, self.origin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	}
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
	QCPP_LEAVE(); return;
}

// hip_expl.qc:38
void exploder_use ()
{
	QCPP_ENTERF(6510, 3);
	// if(self.delay)
	if (E(G->self)->delay != 0.0f)
	{
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 366873, G->time + E(G->self)->delay);
		// self.delay = 0;
		QSETF(G->self, fld::delay, 366875, 0.0f);
		// self.think = exploder_fire;
		QSETI(G->self, fld::think, 366877, G->exploder_fire);
		// };
		QCPP_LEAVE(); return;
	}
	// exploder_fire();
	qc::exploder_fire();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_exploder (0.4 0 0) (0 0 0) (8 8 8) particles
  Spawns an explosion when triggered.  Triggers any targets.

  "dmg" specifies how much damage to cause.  Negative values
  indicate no damage.  Default or 0 indicates 120.
  "volume" volume at which to play explosions (default 1.0)
  "speed" attenuation for explosions (default normal)
*/
// hip_expl.qc:60
void func_exploder ()
{
	QCPP_ENTERF(6511, 2);
	// precache_sound("misc/shortexp.wav");
	QBUILTIN(qb::precache_sound, QSTR(61174, "misc/shortexp.wav"));
	// precache_sound("misc/longexpl.wav");
	QBUILTIN(qb::precache_sound, QSTR(61175, "misc/longexpl.wav"));
	// self.classname = "exploder";
	QSETI(G->self, fld::classname, 366886, QSTR(62098, "exploder"));
	// self.use = exploder_use;
	QSETI(G->self, fld::use, 366888, G->exploder_use);
	// if(self.dmg == 0)
	if (E(G->self)->dmg == 0.0f)
	{
		// self.dmg = 120;
		QSETF(G->self, fld::dmg, 366893, 120.0f);
	}
	// if(self.dmg < 0)
	if (E(G->self)->dmg < 0.0f)
	{
		// self.dmg = 0;
		QSETF(G->self, fld::dmg, 366898, 0.0f);
	}
	// if(self.speed == 0)
	if (E(G->self)->speed == 0.0f)
	{
		// self.speed = 1;
		QSETF(G->self, fld::speed, 366903, 1.0f);
	}
	// if(self.volume == 0)
	if (E(G->self)->volume == 0.0f)
	{
		// self.volume = 1.0;
		QSETF(G->self, fld::volume, 366908, 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_expl.qc:85
void multi_exploder_fire ()
{
	QCPP_ENTERF(6512, 7);
	float t1;
	int t0, expl;
	// self.nextthink = time + self.wait;
	QSETF(G->self, fld::nextthink, 366913, G->time + E(G->self)->wait);
	// if(self.state == 0)
	if (E(G->self)->state == 0.0f)
	{
		// self.state = 1;
		QSETF(G->self, fld::state, 366918, 1.0f);
		// self.duration = time + self.duration;
		QSETF(G->self, fld::duration, 366922, G->time + E(G->self)->duration);
		// temp = self;
		t0 = G->self;
		// activator = other;
		G->activator = G->other;
		// SUB_UseTargets();
		qc::SUB_UseTargets();
		// self = temp;
		G->self = t0;
		// other = self;
		G->other = G->self;
	}
	// if(time > self.duration)
	if (G->time > E(G->self)->duration)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// expl = spawn();
	expl = QBUILTINI(qb::spawn);
	// expl.owner = self.owner;
	QSETI(expl, fld::owner, 366938, E(G->self)->owner);
	// expl.dmg = self.dmg;
	QSETF(expl, fld::dmg, 366941, E(G->self)->dmg);
	// expl.origin_x = self.absmin_x + (random() * (self.absmax_x - self.absmin_x));
	t1 = E(G->self)->absmin.x;
	F(OFS_RETURN) = qbi::random();
	t1 = t1 + (F(OFS_RETURN) * (E(G->self)->absmax.x - E(G->self)->absmin.x));
	QSETF(expl, fld::origin_x, 366950, t1);
	// expl.origin_y = self.absmin_y + (random() * (self.absmax_y - self.absmin_y));
	t1 = E(G->self)->absmin.y;
	F(OFS_RETURN) = qbi::random();
	t1 = t1 + (F(OFS_RETURN) * (E(G->self)->absmax.y - E(G->self)->absmin.y));
	QSETF(expl, fld::origin_y, 366959, t1);
	// expl.origin_z = self.absmin_z + (random() * (self.absmax_z - self.absmin_z));
	t1 = E(G->self)->absmin.z;
	F(OFS_RETURN) = qbi::random();
	t1 = t1 + (F(OFS_RETURN) * (E(G->self)->absmax.z - E(G->self)->absmin.z));
	QSETF(expl, fld::origin_z, 366968, t1);
	// sound(expl , CHAN_VOICE, "misc/shortexp.wav", self.volume, self.speed);
	qc::sound(expl, G->VR_ATT_DAGGER_, QSTR(61174, "misc/shortexp.wav"), E(G->self)->volume, E(G->self)->speed);
	// T_RadiusDamage(expl, self.owner, self.dmg, other);
	qc::T_RadiusDamage(expl, QI(QF(E(G->self)->owner)), E(G->self)->dmg, G->other);
	// if(self.spawnflags & USE_PARTICLES)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteVec3(MSG_BROADCAST, expl.origin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(expl)->origin);
	}
	// temp = self;
	t0 = G->self;
	// self = expl;
	G->self = expl;
	// BecomeExplosion();
	qc::BecomeExplosion();
	// self = temp;
	G->self = t0;
	// };
	QCPP_LEAVE(); return;
}

// hip_expl.qc:126
void multi_explosion (glm::vec3 loc, float rad, float damage, float dur, float pause, float vol)
{
	QCPP_ENTERF(6513, 2);
	int t0;
	// temp = self;
	t0 = G->self;
	// self = spawn();
	G->self = QBUILTINI(qb::spawn);
	// self.origin = loc;
	QSETV3(G->self, fld::origin_x, 367002, loc);
	// self.dmg = damage;
	QSETF(G->self, fld::dmg, 367004, damage);
	// self.duration = dur;
	QSETF(G->self, fld::duration, 367006, dur);
	// self.wait = pause;
	QSETF(G->self, fld::wait, 367008, pause);
	// self.owner = world;
	QSETI(G->self, fld::owner, 367010, G->world);
	// self.absmin = self.origin - (rad * '1 1 1');
	QSETV3(G->self, fld::absmin, 367015, E(G->self)->origin - (rad * glm::vec3(1.0f, 1.0f, 1.0f)));
	// self.absmax = self.origin + (rad * '1 1 1');
	QSETV3(G->self, fld::absmax, 367020, E(G->self)->origin + (rad * glm::vec3(1.0f, 1.0f, 1.0f)));
	// self.think = multi_exploder_fire;
	QSETI(G->self, fld::think, 367022, G->multi_exploder_fire);
	// self.volume = vol;
	QSETF(G->self, fld::volume, 367024, vol);
	// multi_exploder_fire();
	qc::multi_exploder_fire();
	// self = temp;
	G->self = t0;
	// };
	QCPP_LEAVE(); return;
}

// hip_expl.qc:145
void multi_exploder_use ()
{
	QCPP_ENTERF(6514, 3);
	// if(self.delay)
	if (E(G->self)->delay != 0.0f)
	{
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 367034, G->time + E(G->self)->delay);
		// self.delay = 0;
		QSETF(G->self, fld::delay, 367036, 0.0f);
		// self.think = multi_exploder_fire;
		QSETI(G->self, fld::think, 367038, G->multi_exploder_fire);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = multi_exploder_fire;
	QSETI(G->self, fld::think, 367041, G->multi_exploder_fire);
	// multi_exploder_fire();
	qc::multi_exploder_fire();
	// };
	QCPP_LEAVE(); return;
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
void func_multi_exploder ()
{
	QCPP_ENTERF(6515, 2);
	// precache_sound("misc/shortexp.wav");
	QBUILTIN(qb::precache_sound, QSTR(61174, "misc/shortexp.wav"));
	// precache_sound("misc/longexpl.wav");
	QBUILTIN(qb::precache_sound, QSTR(61175, "misc/longexpl.wav"));
	// self.classname = "exploder";
	QSETI(G->self, fld::classname, 367049, QSTR(62098, "exploder"));
	// self.use = multi_exploder_use;
	QSETI(G->self, fld::use, 367051, G->multi_exploder_use);
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 367056, 0.0f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 367058, 0.0f);
	// self.model = "";
	QSETI(G->self, fld::model, 367060, QSTR(53425, ""));
	// if(self.dmg == 0)
	if (E(G->self)->dmg == 0.0f)
	{
		// self.dmg = 120;
		QSETF(G->self, fld::dmg, 367065, 120.0f);
	}
	// if(self.dmg < 0)
	if (E(G->self)->dmg < 0.0f)
	{
		// self.dmg = 0;
		QSETF(G->self, fld::dmg, 367070, 0.0f);
	}
	// if(self.duration == 0)
	if (E(G->self)->duration == 0.0f)
	{
		// self.duration = 1.0;
		QSETF(G->self, fld::duration, 367075, 1.0f);
	}
	// if(self.speed == 0)
	if (E(G->self)->speed == 0.0f)
	{
		// self.speed = 1.0;
		QSETF(G->self, fld::speed, 367080, 1.0f);
	}
	// if(self.volume == 0)
	if (E(G->self)->volume == 0.0f)
	{
		// self.volume = 0.5;
		QSETF(G->self, fld::volume, 367085, 0.5f);
	}
	// if(self.wait == 0)
	if (E(G->self)->wait == 0.0f)
	{
		// self.wait = 0.25;
		QSETF(G->self, fld::wait, 367090, 0.25f);
	}
	// self.state = 0;
	QSETF(G->self, fld::state, 367092, 0.0f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void exploder_fire ()
{
	float *const qg = qcvm->globals;
	qc::exploder_fire ();
	QCPP_DONEG();
}
void exploder_use ()
{
	float *const qg = qcvm->globals;
	qc::exploder_use ();
	QCPP_DONEG();
}
void func_exploder ()
{
	float *const qg = qcvm->globals;
	qc::func_exploder ();
	QCPP_DONEG();
}
void multi_exploder_fire ()
{
	float *const qg = qcvm->globals;
	qc::multi_exploder_fire ();
	QCPP_DONEG();
}
void multi_explosion ()
{
	float *const qg = qcvm->globals;
	qc::multi_explosion (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
	QCPP_DONEG();
}
void multi_exploder_use ()
{
	float *const qg = qcvm->globals;
	qc::multi_exploder_use ();
	QCPP_DONEG();
}
void func_multi_exploder ()
{
	float *const qg = qcvm->globals;
	qc::func_multi_exploder ();
	QCPP_DONEG();
}
} // namespace qct
