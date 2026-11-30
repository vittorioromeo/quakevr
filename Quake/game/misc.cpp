// misc.cpp -- the game code of QuakeC's misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/rogue.h"
#include "decls/rogue_dragon.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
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
constexpr int think = 44;
constexpr int spawnflags = 89;
constexpr int waitmin = 537;
constexpr int targetname = 91;
constexpr int use = 43;
constexpr int cnt = 519;
constexpr int style = 461;
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int classname = 28;
constexpr int speed = 470;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int touch = 42;
constexpr int takedamage = 59;
constexpr int origin = 10;
constexpr int handtouch = 120;
constexpr int vr_rigid = 348;
constexpr int carry_solid = 1105;
constexpr int carry_rigid = 1106;
constexpr int vr_impact = 417;
constexpr int health = 48;
constexpr int th_die = 468;
constexpr int vr_blocksight = 418;
constexpr int origin_z = 12;
constexpr int angles = 19;
constexpr int owner = 95;
constexpr int avelocity = 22;
constexpr int wait = 511;
constexpr int state = 529;
constexpr int count = 527;
constexpr int alpha = 662;
} // namespace fld
namespace qb
{
constexpr int lightstyle = 31;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int precache_sound = 18;
constexpr int ambientsound = 50;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int makestatic = 47;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int vtos = 24;
constexpr int WriteVec3 = 273;
constexpr int droptofloor = 30;
constexpr int precache_model2 = 51;
constexpr int vectoangles = 44;
constexpr int precache_sound2 = 52;
constexpr int pointcontents = 36;
} // namespace qb
} // namespace

namespace qc
{

/*QUAKED info_null (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for spotlights, etc.
*/
// misc.qc:6
void info_null ()
{
	QCPP_ENTERF(2402, 2);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(185318, 1, 14); // remove
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_notnull (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for lightning.
*/
// misc.qc:14
void info_notnull ()
{
	QCPP_ENTERF(2403, 1);
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:24
void light_use ()
{
	QCPP_ENTERF(2404, 4);
	// if(self.spawnflags & START_OFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if(self.spawnflags & SWITCH_TO_FADE){ // HONEY
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.think = light_fade_in;
			QSETI(G->self, fld::think, 185329, G->light_fade_in);
			// light_fade_in();
			qc::light_fade_in();
			// }else{
			// lightstyle(self.style, "m");
		}
		else
		{
			QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55419, "m"));
			// self.spawnflags = self.spawnflags - START_OFF;
		}
		QSETF(G->self, fld::spawnflags, 185338, E(G->self)->spawnflags - G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// if(self.spawnflags & SWITCH_TO_FLICKER) // HONEY
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// lightstyle(self.style, "cbaabktsdtbccbrtbklcdfbabcbacacbclkkquakeacbcbcbbklklc");
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(56714, "cbaabktsdtbccbrtbklcdfbabcbacacbclkkquakeacbcbcbbklklc"));
		// else if(self.spawnflags & SWITCH_TO_FADE){
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.think = light_fade_out;
		QSETI(G->self, fld::think, 185353, G->light_fade_out);
		// light_fade_out();
		qc::light_fade_out();
		// }else{
		// lightstyle(self.style, "a");
	}
	else
	{
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55407, "a"));
		// self.spawnflags = self.spawnflags + START_OFF;
	}
	QSETF(G->self, fld::spawnflags, 185362, E(G->self)->spawnflags + G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED light (0 1 0) (-8 -8 -8) (8 8 8) START_OFF SWITCH_TO_FLICKER SWITCH_TO_FADE
Non-displayed light.
Default light value is 300
Default style is 0
If targeted, it will toggle between on or off.
*/
// misc.qc:56
void light ()
{
	QCPP_ENTERF(2405, 3);
	int e, t0;
	// if(!self.targetname)
	if (QCPP_SNOT(E(G->self)->targetname))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.waitmin) { self.waitmin = 0.1; }
	if (!QI(E(G->self)->waitmin))
	{
		QSETF(G->self, fld::waitmin, 185373, 0.100000001f);
	}
	// if(self.style >= 32)
	if (E(G->self)->style >= 32.0f)
	{
		// e = find(world, targetname, self.targetname);
		e = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->targetname));
		// while(e.classname != "light"){
		for (;;)
		{
			QCPP_LOOP(3);
			if (!QI(QCPP_SNE(E(e)->classname, QSTR(56715, "light")))) break;
			// e = find(e, targetname, self.targetname);
			e = QBUILTINI(qb::find, e, fld::targetname, QF(E(G->self)->targetname));
		}
		// }
		// if(e.style == self.style && e != self) {
		t0 = QI(E(e)->style == E(G->self)->style);
		if (QF(t0) && (e != G->self))
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.use = light_use;
		QSETI(G->self, fld::use, 185401, G->light_use);
		// if(self.spawnflags & START_OFF){
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// lightstyle(self.style, "a");
			QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55407, "a"));
			// };
			QCPP_LEAVE(); return;
		}
		// lightstyle(self.style, "m");
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55419, "m"));
		// self.cnt = 11; //for fading
		QSETF(G->self, fld::cnt, 185414, 11.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED light_fluoro (0 1 0) (-8 -8 -8) (8 8 8) START_OFF
Non-displayed light.
Default light value is 300
Default style is 0
If targeted, it will toggle between on or off.
Makes steady fluorescent humming sound
*/
// misc.qc:102
void light_fluoro ()
{
	QCPP_ENTERF(2406, 3);
	// if(self.style >= 32)
	if (E(G->self)->style >= 32.0f)
	{
		// self.use = light_use;
		QSETI(G->self, fld::use, 185420, G->light_use);
		// if(self.spawnflags & START_OFF)
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// lightstyle(self.style, "a");
			QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55407, "a"));
			// else
			// lightstyle(self.style, "m");
		}
		else
		{
			QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55419, "m"));
			// precache_sound("ambience/fl_hum1.wav");
		}
	}
	QBUILTIN(qb::precache_sound, QSTR(56716, "ambience/fl_hum1.wav"));
	// ambientsound(self.origin, "ambience/fl_hum1.wav", 0.5, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(56716, "ambience/fl_hum1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED light_fluorospark (0 1 0) (-8 -8 -8) (8 8 8)
Non-displayed light.
Default light value is 300
Default style is 10
Makes sparking, broken fluorescent sound
*/
// misc.qc:123
void light_fluorospark ()
{
	QCPP_ENTERF(2407, 2);
	// if(!self.style)
	if (!QI(E(G->self)->style))
	{
		// self.style = 10;
		QSETF(G->self, fld::style, 185443, 10.0f);
	}
	// precache_sound("ambience/buzz1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56717, "ambience/buzz1.wav"));
	// ambientsound(self.origin, "ambience/buzz1.wav", 0.5, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(56717, "ambience/buzz1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED light_globe (0 1 0) (-8 -8 -8) (8 8 8)
Sphere globe light.
Default light value is 300
Default style is 0
*/
// misc.qc:137
void light_globe ()
{
	QCPP_ENTERF(2408, 2);
	// precache_model("progs/s_light.spr");
	I(OFS_PARM0) = QSTR(56718, "progs/s_light.spr");
	QCPP_BUILTIN(185454, 1, 19); // precache_model
	// setmodel(self, "progs/s_light.spr");
	I(OFS_PARM0) = G->self;
	I(OFS_PARM1) = QSTR(56718, "progs/s_light.spr");
	QCPP_BUILTIN(185457, 2, 4); // setmodel
	// makestatic(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(185459, 1, 47); // makestatic
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:144
void FireAmbient ()
{
	QCPP_ENTERF(2409, 2);
	// precache_sound("ambience/fire1.wav");
	I(OFS_PARM0) = QSTR(55271, "ambience/fire1.wav");
	QCPP_BUILTIN(185462, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/fire1.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(55271, "ambience/fire1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(185467, 4, 50); // ambientsound
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED light_torch_small_walltorch (0 .5 0) (-10 -10 -20) (10 10 20) Quiet
Short wall torch
Default light value is 300
Default style is 0
Quake VR: the player can take it off the wall (grip and pull, or force grab: vr_walltorch) and use it as a burning club
that lights the room round them; its baked light stays on the wall. Place it where a hand can reach it (or leave it out
of reach). Quiet: no crackle.
*/
// misc.qc:159
void light_torch_small_walltorch ()
{
	QCPP_ENTERF(2410, 2);
	float t0;
	// precache_model("progs/flame.mdl");
	QBUILTIN(qb::precache_model, QSTR(56719, "progs/flame.mdl"));
	// setmodel(self, "progs/flame.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56719, "progs/flame.mdl"));
	// if(vr_spawn_live)
	if (G->vr_spawn_live != 0.0f)
	{
		// if(cvar_hget(cvarh_vr_walltorch))
		t0 = qbi::cvar_hget(G->cvarh_vr_walltorch) != 0.0f;
		if (QI(t0))
		{
			// VR_WallTorch_Setup();
			qc::VR_WallTorch_Setup();
		}
		// if(!(self.spawnflags & 1))
		if (!QI((float)((int)E(G->self)->spawnflags & (int)1.0f)))
		{
			// precache_sound("ambience/fire1.wav");
			QBUILTIN(qb::precache_sound, QSTR(55271, "ambience/fire1.wav"));
			// self.think = VR_WallTorch_LiveCrackle; // (from its first think: vr_walltorch.qc; taken, it goes on)
			QSETI(G->self, fld::think, 185486, G->VR_WallTorch_LiveCrackle);
			// self.nextthink = time + 0.05;
			QSETF(G->self, fld::nextthink, 185489, G->time + 0.0500000007f);
		}
		// self.think == VR_WallTorch_LiveCrackle, self.handtouch == VR_WallTorch_Handtouch));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56720, "walltorch: made live at %v, facing %g, crackle %g, takeable ..."), E(G->self)->origin, E(G->self)->angles.y, float(E(G->self)->think == G->VR_WallTorch_LiveCrackle), float(E(G->self)->handtouch == G->VR_WallTorch_Handtouch)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!(self.spawnflags & 1))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)1.0f)))
	{
		// FireAmbient();
		qc::FireAmbient();
	}
	// if(cvar_hget(cvarh_vr_walltorch))
	t0 = qbi::cvar_hget(G->cvarh_vr_walltorch) != 0.0f;
	if (QI(t0))
	{
		// VR_WallTorch_Setup();
		qc::VR_WallTorch_Setup();
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_FireSpot(2); // static wall torch: its visible flame also burns you
	qc::VR_FireSpot(2.0f);
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED light_flame_large_yellow (0 1 0) (-10 -10 -12) (12 12 18)
Large yellow flame ball
*/
// misc.qc:198
void light_flame_large_yellow ()
{
	QCPP_ENTERF(2411, 2);
	// precache_model("progs/flame2.mdl");
	QBUILTIN(qb::precache_model, QSTR(55323, "progs/flame2.mdl"));
	// setmodel(self, "progs/flame2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55323, "progs/flame2.mdl"));
	// self.frame = 1;
	QSETF(G->self, fld::frame, 185524, 1.0f);
	// if(vr_spawn_live)
	if (G->vr_spawn_live != 0.0f)
	{
		// VR_FlameProp_Setup(2, TRUE); // QVR: made by the toolgun: a prop (vr_walltorch.qc)
		qc::VR_FlameProp_Setup(2.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// FireAmbient();
	qc::FireAmbient();
	// VR_FireSpot(1); // QVR: it lights taken torches again (vr_walltorch.qc)
	qc::VR_FireSpot(1.0f);
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED light_flame_small_yellow (0 1 0) (-8 -8 -8) (8 8 8) START_OFF
Small yellow flame ball
*/
// misc.qc:216
void light_flame_small_yellow ()
{
	QCPP_ENTERF(2412, 2);
	// precache_model("progs/flame2.mdl");
	QBUILTIN(qb::precache_model, QSTR(55323, "progs/flame2.mdl"));
	// setmodel(self, "progs/flame2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55323, "progs/flame2.mdl"));
	// if(vr_spawn_live)
	if (G->vr_spawn_live != 0.0f)
	{
		// VR_FlameProp_Setup(1, TRUE); // QVR: made by the toolgun: a prop (vr_walltorch.qc)
		qc::VR_FlameProp_Setup(1.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// FireAmbient();
	qc::FireAmbient();
	// VR_FireSpot(0); // QVR: it lights taken torches again (vr_walltorch.qc)
	qc::VR_FireSpot(0.0f);
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED light_flame_small_white (0 1 0) (-10 -10 -40) (10 10 40) START_OFF
Small white flame ball
*/
// misc.qc:233
void light_flame_small_white ()
{
	QCPP_ENTERF(2413, 2);
	// precache_model("progs/flame2.mdl");
	QBUILTIN(qb::precache_model, QSTR(55323, "progs/flame2.mdl"));
	// setmodel(self, "progs/flame2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55323, "progs/flame2.mdl"));
	// if(vr_spawn_live)
	if (G->vr_spawn_live != 0.0f)
	{
		// VR_FlameProp_Setup(1, TRUE); // QVR: made by the toolgun: a prop (vr_walltorch.qc)
		qc::VR_FlameProp_Setup(1.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// FireAmbient();
	qc::FireAmbient();
	// VR_FireSpot(0); // QVR: it lights taken torches again (vr_walltorch.qc)
	qc::VR_FireSpot(0.0f);
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED misc_fireball (0 .5 .8) (-8 -8 -8) (8 8 8)
Lava Balls
*/
// misc.qc:256
void misc_fireball ()
{
	QCPP_ENTERF(2414, 2);
	int t0;
	// precache_model("progs/lavaball.mdl");
	QBUILTIN(qb::precache_model, QSTR(56721, "progs/lavaball.mdl"));
	// self.classname = "fireball";
	QSETI(G->self, fld::classname, 185574, QSTR(55310, "fireball"));
	// self.nextthink = time + (random() * 5);
	t0 = QI(qbi::random() * 5.0f);
	QSETF(G->self, fld::nextthink, 185579, G->time + QF(t0));
	// self.think = fire_fly;
	QSETI(G->self, fld::think, 185581, G->fire_fly);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 1000;
		QSETF(G->self, fld::speed, 185585, 1000.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:267
void fire_fly ()
{
	QCPP_ENTERF(2415, 1);
	int fireball, t0, t1;
	// fireball = spawn();
	fireball = QBUILTINI(qb::spawn);
	// fireball.solid = SOLID_TRIGGER;
	QSETF(fireball, fld::solid, 185590, G->TRUE_);
	// fireball.movetype = MOVETYPE_TOSS;
	QSETF(fireball, fld::movetype, 185592, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// fireball.velocity = '0 0 1000';
	QSETV3(fireball, fld::velocity, 185594, glm::vec3(0.0f, 0.0f, 1000.0f));
	// fireball.velocity_x = (random() * 100) - 50;
	t0 = QI(qbi::random() * 100.0f);
	QSETF(fireball, fld::velocity, 185599, QF(t0) - 50.0f);
	// fireball.velocity_y = (random() * 100) - 50;
	t0 = QI(qbi::random() * 100.0f);
	QSETF(fireball, fld::velocity_y, 185604, QF(t0) - 50.0f);
	// fireball.velocity_z = self.speed + (random() * 200);
	t0 = QI(E(G->self)->speed);
	t1 = QI(qbi::random() * 200.0f);
	t0 = QI(QF(t0) + QF(t1));
	QSETF(fireball, fld::velocity_z, 185610, QF(t0));
	// fireball.classname = "fireball";
	QSETI(fireball, fld::classname, 185612, QSTR(55310, "fireball"));
	// setmodel(fireball, "progs/lavaball.mdl");
	QBUILTIN(qb::setmodel, fireball, QSTR(56721, "progs/lavaball.mdl"));
	// setsize(fireball, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, fireball, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(fireball, self.origin);
	QBUILTIN(qb::setorigin, fireball, E(G->self)->origin);
	// fireball.nextthink = time + 5;
	QSETF(fireball, fld::nextthink, 185625, G->time + 5.0f);
	// fireball.think = SUB_Remove;
	QSETI(fireball, fld::think, 185627, G->SUB_Remove);
	// fireball.touch = fire_touch;
	QSETI(fireball, fld::touch, 185629, G->fire_touch);
	// self.nextthink = time + (random() * 5) + 3;
	t0 = QI(qbi::random() * 5.0f);
	QSETF(G->self, fld::nextthink, 185635, (G->time + QF(t0)) + 3.0f);
	// self.think = fire_fly;
	QSETI(G->self, fld::think, 185637, G->fire_fly);
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:291
void fire_touch ()
{
	QCPP_ENTERF(2416, 3);
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	F(OFS_PARM0) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(185642, 2, qct::VR_Proj_Begin);
	// T_Damage(other, self, self, 20);
	I(OFS_PARM0) = G->other;
	I(OFS_PARM1) = G->self;
	I(OFS_PARM2) = G->self;
	F(OFS_PARM3) = 20.0f;
	QCPP_CALL(185647, 4, qct::T_Damage);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(185649, 1, 14); // remove
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:301
void barrel_explode ()
{
	QCPP_ENTERF(2417, 6);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 185651, 0.0f);
	// self.classname = "explo_box";
	QSETI(G->self, fld::classname, 185653, QSTR(55113, "explo_box"));
	// VR_Carry_Forget(self); // (blown up in a hand)
	qc::VR_Carry_Forget(G->self);
	// self.origin = (self.absmin + self.absmax) * 0.5;
	QSETV3(G->self, fld::origin, 185661, (E(G->self)->absmin + E(G->self)->absmax) * 0.5f);
	// dprint("explobox: blows up at "); dprint(vtos(self.origin)); dprint("\n");
	QBUILTIN(qb::dprint, QSTR(56725, "explobox: blows up at "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// T_RadiusDamage(self, self, 160, world);
	qc::T_RadiusDamage(G->self, G->self, 160.0f, G->world);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:331
void VR_Explobox_Impact (float xSpeed)
{
	QCPP_ENTERF(2418, 2);
	float threshold, t0, t1;
	int ternary;
	// VR_SolidProp_Impact(xSpeed);
	qc::VR_SolidProp_Impact(xSpeed);
	// float threshold = cvar_hget(cvarh_vr_explobox_impact);
	threshold = qbi::cvar_hget(G->cvarh_vr_explobox_impact);
	// if(threshold <= 0 || xSpeed < threshold || self.takedamage == DAMAGE_NO || self.health <= 0)
	t1 = xSpeed < threshold;
	t0 = (threshold <= 0.0f) || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->takedamage == G->cVR_OffHand;
	}
	if ((t0 || t1) || E(G->self)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Prop_Impact(self, xSpeed / threshold, self.velocity, sprintf("hit %s at %.1f m/s",
	t0 = xSpeed / threshold;
	// other == world ? "the level" : other.classname, xSpeed), world);
	if (G->other == G->world)
	{
		ternary = QSTR(54288, "the level");
	}
	else
	{
		ternary = E(G->other)->classname;
	}
	QBUILTIN(qb::sprintf, QSTR(55140, "hit %s at %.1f m/s"), ternary, xSpeed);
	qc::VR_Prop_Impact(G->self, t0, E(G->self)->velocity, QI(F(OFS_RETURN)), G->world);
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:347
void VR_Explobox_Setup ()
{
	QCPP_ENTERF(2419, 2);
	float t0;
	// if(!cvar_hget(cvarh_vr_explobox_physics))
	t0 = qbi::cvar_hget(G->cvarh_vr_explobox_physics);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.handtouch = SUB_Null; // nothing to take (VR_Carry_Setup keeps it as carry_use)
	QSETI(G->self, fld::handtouch, 185727, G->SUB_Null);
	// VR_Carry_Setup(self);
	qc::VR_Carry_Setup(G->self);
	// self.movetype = MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 185731, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.vr_rigid = 2;
	QSETF(G->self, fld::vr_rigid, 185733, 2.0f);
	// self.carry_solid = SOLID_BBOX;
	QSETF(G->self, fld::carry_solid, 185735, G->VR_ATT_DAGGER_);
	// self.carry_rigid = 2;
	QSETF(G->self, fld::carry_rigid, 185737, 2.0f);
	// self.vr_impact = VR_Explobox_Impact;
	QSETI(G->self, fld::vr_impact, 185739, G->VR_Explobox_Impact);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 185741, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED misc_explobox (0 .5 .8) (0 0 0) (32 32 64)
TESTING THING
*/
// misc.qc:367
void misc_explobox ()
{
	QCPP_ENTERF(2420, 6);
	float oldz;
	// self.solid = SOLID_BBOX;
	QSETF(G->self, fld::solid, 185744, G->VR_ATT_DAGGER_);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 185746, 0.0f);
	// precache_model("maps/b_explob.bsp");
	QBUILTIN(qb::precache_model, QSTR(56726, "maps/b_explob.bsp"));
	// setmodel(self, "maps/b_explob.bsp");
	QBUILTIN(qb::setmodel, G->self, QSTR(56726, "maps/b_explob.bsp"));
	// precache_sound("weapons/r_exp3.wav");
	QBUILTIN(qb::precache_sound, QSTR(55486, "weapons/r_exp3.wav"));
	// self.health = 20;
	QSETF(G->self, fld::health, 185755, 20.0f);
	// self.th_die = barrel_explode;
	QSETI(G->self, fld::th_die, 185757, G->barrel_explode);
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 185759, G->VR_ATT_DAGGER_);
	// self.vr_blocksight = 1; // VR: monsters don't see through it (vr_crate_sight, vr_crates.qc)
	QSETF(G->self, fld::vr_blocksight, 185761, 1.0f);
	// self.origin_z = self.origin_z + 2;
	QSETF(G->self, fld::origin_z, 185765, E(G->self)->origin.z + 2.0f);
	// oldz = self.origin_z;
	oldz = E(G->self)->origin.z;
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// if(oldz - self.origin_z > 250)
	if ((oldz - E(G->self)->origin.z) > 250.0f)
	{
		// dprint("explobox fell out of level at ");
		QBUILTIN(qb::dprint, QSTR(56727, "explobox fell out of level at "));
		// dprint(vtos(self.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Explobox_Setup();
	qc::VR_Explobox_Setup();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED misc_explobox2 (0 .5 .8) (0 0 0) (32 32 64)
Smaller exploding box, REGISTERED ONLY
*/
// misc.qc:402
void misc_explobox2 ()
{
	QCPP_ENTERF(2421, 6);
	float oldz;
	// self.solid = SOLID_BBOX;
	QSETF(G->self, fld::solid, 185786, G->VR_ATT_DAGGER_);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 185788, 0.0f);
	// precache_model2("maps/b_exbox2.bsp");
	QBUILTIN(qb::precache_model2, QSTR(56728, "maps/b_exbox2.bsp"));
	// setmodel(self, "maps/b_exbox2.bsp");
	QBUILTIN(qb::setmodel, G->self, QSTR(56728, "maps/b_exbox2.bsp"));
	// precache_sound("weapons/r_exp3.wav");
	QBUILTIN(qb::precache_sound, QSTR(55486, "weapons/r_exp3.wav"));
	// self.health = 20;
	QSETF(G->self, fld::health, 185797, 20.0f);
	// self.th_die = barrel_explode;
	QSETI(G->self, fld::th_die, 185799, G->barrel_explode);
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 185801, G->VR_ATT_DAGGER_);
	// self.vr_blocksight = 1; // VR: monsters don't see through it (vr_crate_sight, vr_crates.qc)
	QSETF(G->self, fld::vr_blocksight, 185803, 1.0f);
	// self.origin_z = self.origin_z + 2;
	QSETF(G->self, fld::origin_z, 185807, E(G->self)->origin.z + 2.0f);
	// oldz = self.origin_z;
	oldz = E(G->self)->origin.z;
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// if(oldz - self.origin_z > 250)
	if ((oldz - E(G->self)->origin.z) > 250.0f)
	{
		// dprint("explobox fell out of level at ");
		QBUILTIN(qb::dprint, QSTR(56727, "explobox fell out of level at "));
		// dprint(vtos(self.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Explobox_Setup();
	qc::VR_Explobox_Setup();
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:433
void spikeshooter_use ()
{
	QCPP_ENTERF(2422, 2);
	float kind, t0, t1;
	int newmis, lavaball;
	// float kind = spikeshooter_kind(self); // (the same choice its spawn precached for: misc.qc's fallbacks)
	kind = qc::spikeshooter_kind(G->self);
	// if(mapname == "e2m3" || // VR: There is a bug in e2m3 where spikeshooters
	// mapname == "r1m7" || // VR: There is a bug in r1m7 where spikeshooters
	t1 = QCPP_SEQ(G->mapname, QSTR(56730, "r1m7"));
	t0 = QCPP_SEQ(G->mapname, QSTR(56729, "e2m3")) || t1;
	if (!QI(t0))
	{
		// (self.spawnflags & SPAWNFLAG_SUPERSPIKE) ||
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// !(self.spawnflags))
		t1 = !E(G->self)->spawnflags;
	}
	if (t0 || t1)
	{
		// sound(self, CHAN_VOICE, "weapons/spike2.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
		// newmis = launch_spike (self.origin, self.movedir);
		newmis = qc::launch_spike(E(G->self)->origin, E(G->self)->movedir);
		// newmis.velocity = self.movedir * 500;
		QSETV3(newmis, fld::velocity, 185855, E(G->self)->movedir * 500.0f);
		// if(self.spawnflags & SPAWNFLAG_SUPERSPIKE)
		if (!((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)) goto s186018;
		// newmis.touch = superspike_touch;
		QSETI(newmis, fld::touch, 185861, G->superspike_touch);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(kind == 1)
	if (kind == 1.0f)
	{
		// if(!(self.spawnflags & SPAWNFLAG_SILENT))
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
		{
			// sound(self, CHAN_VOICE, "enforcer/enfire.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55589, "enforcer/enfire.wav"), 1.0f, G->TRUE_);
		}
		// newmis = LaunchLaser (self.origin, self.movedir);
		newmis = qc::LaunchLaser(E(G->self)->origin, E(G->self)->movedir);
		// newmis.spawnflags = self.spawnflags;
		QSETF(newmis, fld::spawnflags, 185880, E(G->self)->spawnflags);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(kind == 2)
	if (kind == 2.0f)
	{
		// newmis = launch_fireball (self.origin, self.movedir);
		newmis = qc::launch_fireball(E(G->self)->origin, E(G->self)->movedir);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(kind == 3)
	if (kind == 3.0f)
	{
		// if(!(self.spawnflags & SPAWNFLAG_SILENT))
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
		{
			// sound(self, CHAN_VOICE, "misc/spike.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56732, "misc/spike.wav"), 1.0f, G->TRUE_);
		}
		// lavaball = spawn();
		lavaball = QBUILTINI(qb::spawn);
		// lavaball.movetype = MOVETYPE_FLYMISSILE;
		QSETF(lavaball, fld::movetype, 185903, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// lavaball.solid = SOLID_BBOX;
		QSETF(lavaball, fld::solid, 185905, G->VR_ATT_DAGGER_);
		// lavaball.classname = "lavaball";
		QSETI(lavaball, fld::classname, 185907, QSTR(56733, "lavaball"));
		// lavaball.velocity = self.movedir * 300;
		QSETV3(lavaball, fld::velocity, 185911, E(G->self)->movedir * 300.0f);
		// lavaball.angles = vectoangles(lavaball.velocity);
		QBUILTIN(qb::vectoangles, E(lavaball)->velocity);
		QSETV3(lavaball, fld::angles, 185915, QV(OFS_RETURN));
		// lavaball.owner = self;
		QSETI(lavaball, fld::owner, 185917, G->self);
		// lavaball.touch = T_MissileTouch;
		QSETI(lavaball, fld::touch, 185919, G->T_MissileTouch);
		// setmodel(lavaball, VR_ModelOr("progs/lavarock.mdl", "progs/lavaball.mdl"));
		I(OFS_RETURN) = qc::VR_ModelOr(QSTR(53451, "progs/lavarock.mdl"), QSTR(56721, "progs/lavaball.mdl"));
		QBUILTIN(qb::setmodel, lavaball, F(OFS_RETURN));
		// setsize(lavaball, '-4 -4 -4', '4 4 4');
		QBUILTIN(qb::setsize, lavaball, glm::vec3(-4.0f, -4.0f, -4.0f), glm::vec3(4.0f, 4.0f, 4.0f));
		// setorigin(lavaball, self.origin);
		QBUILTIN(qb::setorigin, lavaball, E(G->self)->origin);
		// lavaball.avelocity = '0 0 400';
		QSETV3(lavaball, fld::avelocity, 185934, glm::vec3(0.0f, 0.0f, 400.0f));
		// lavaball.nextthink = time + 5;
		QSETF(lavaball, fld::nextthink, 185937, G->time + 5.0f);
		// lavaball.think = SUB_Remove;
		QSETI(lavaball, fld::think, 185939, G->SUB_Remove);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(kind == 4)
	if (kind == 4.0f)
	{
		// if(!(self.spawnflags & SPAWNFLAG_SILENT))
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
		{
			// sound(self, CHAN_VOICE, "weapons/sgun1.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56737, "weapons/sgun1.wav"), 1.0f, G->TRUE_);
		}
		// newmis = VR_LaunchRocket(self, self.origin + self.movedir*8, self.movedir);
		newmis = qc::VR_LaunchRocket(G->self, E(G->self)->origin + (E(G->self)->movedir * 8.0f), E(G->self)->movedir);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(kind == 5)
	if (kind == 5.0f)
	{
		// sound(self, CHAN_VOICE, "weapons/spike2.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
		// newmis = launch_lava_spike (self.origin, self.movedir);
		newmis = qc::launch_lava_spike(E(G->self)->origin, E(G->self)->movedir);
		// newmis.velocity = self.movedir * 500;
		QSETV3(newmis, fld::velocity, 185977, E(G->self)->movedir * 500.0f);
		// if(self.spawnflags & SPAWNFLAG_SUPERLAVA)
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			// newmis.touch = superlavaspike_touch;
			QSETI(newmis, fld::touch, 185983, G->superlavaspike_touch);
			// else if((self.spawnflags & SPAWNFLAG_LAVASKILL) && (skill > 1))
			goto s186018;
		}
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
		if (!(t0 && (G->skill > 1.0f))) goto s186018;
		// newmis.touch = superlavaspike_touch;
		QSETI(newmis, fld::touch, 185992, G->superlavaspike_touch);
		// };
		QCPP_LEAVE(); return;
	}
	// if(!(self.spawnflags & SPAWNFLAG_SILENT))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// sound(self, CHAN_VOICE, "weapons/spike2.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
	}
	// newmis = launch_spike (self.origin, self.movedir);
	newmis = qc::launch_spike(E(G->self)->origin, E(G->self)->movedir);
	// newmis.velocity = self.movedir * 500;
	QSETV3(newmis, fld::velocity, 186010, E(G->self)->movedir * 500.0f);
	// if(self.spawnflags & SPAWNFLAG_SUPERSPIKE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// newmis.touch = superspike_touch;
		QSETI(newmis, fld::touch, 186016, G->superspike_touch);
	}
	// };
s186018:
	QCPP_LEAVE(); return;
}

// misc.qc:513
void shooter_think ()
{
	QCPP_ENTERF(2423, 3);
	// if(self.state)
	if (E(G->self)->state != 0.0f)
	{
		// spikeshooter_use();
		qc::spikeshooter_use();
	}
	// self.nextthink = time + self.wait;
	QSETF(G->self, fld::nextthink, 186025, G->time + E(G->self)->wait);
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:535
float spikeshooter_kind (int e)
{
	QCPP_ENTERF(2424, 4);
	float ternary, t0, t1;
	// if(mapname == "e2m3" || mapname == "r1m7" || (e.spawnflags & SPAWNFLAG_SUPERSPIKE) || !e.spawnflags)
	t1 = QCPP_SEQ(G->mapname, QSTR(56730, "r1m7"));
	t0 = QCPP_SEQ(G->mapname, QSTR(56729, "e2m3")) || t1;
	if (!QI(t0))
	{
		t1 = (float)((int)E(e)->spawnflags & (int)G->TRUE_);
	}
	if ((t0 || t1) || !E(e)->spawnflags)
	{
		// return 0;
		return QRET(0.0f);
	}
	// if(e.spawnflags & SPAWNFLAG_LASER)
	if ((float)((int)E(e)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return 1;
		return QRET(1.0f);
	}
	// if((e.spawnflags & SPAWNFLAG_FIREBALL) && vr_have_fireball)
	t0 = (float)((int)E(e)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	if (t0 && G->vr_have_fireball)
	{
		// return 2;
		return QRET(2.0f);
	}
	// if(e.spawnflags & SPAWNFLAG_LAVABALL)
	if ((float)((int)E(e)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// return 3;
		return QRET(3.0f);
	}
	// if(e.spawnflags & SPAWNFLAG_ROCKET)
	if ((float)((int)E(e)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return 4;
		return QRET(4.0f);
	}
	// if(e.spawnflags & (SPAWNFLAG_SUPERLAVA | SPAWNFLAG_LAVASKILL | SPAWNFLAG_LAVASPIKE))
	if ((float)((int)E(e)->spawnflags & (int)224.0f) != 0.0f)
	{
		// return vr_have_lava ? 5 : 0;
		if (G->vr_have_lava != 0.0f)
		{
			ternary = 5.0f;
			return QRET(ternary);
		}
		ternary = 0.0f;
		return QRET(ternary);
	}
	// return 0;
	return QRET(0.0f);
}

/*QUAKED trap_spikeshooter (0 .5 .8) (-8 -8 -8) (8 8 8) superspike laser lava superlava skilllava fireball
When triggered, fires a spike in the direction set in QuakeEd.
Laser, Lava and SuperLava are only for REGISTERED.
*/
// misc.qc:552
void trap_spikeshooter ()
{
	QCPP_ENTERF(2425, 2);
	float kind;
	// kind = spikeshooter_kind(self);
	kind = qc::spikeshooter_kind(G->self);
	// SetMovedir();
	qc::SetMovedir();
	// self.use = spikeshooter_use;
	QSETI(G->self, fld::use, 186077, G->spikeshooter_use);
	// if(kind == 1)
	if (kind == 1.0f)
	{
		// precache_model2("progs/laser.mdl");
		QBUILTIN(qb::precache_model2, QSTR(55587, "progs/laser.mdl"));
		// precache_sound2("enforcer/enfire.wav");
		QBUILTIN(qb::precache_sound2, QSTR(55589, "enforcer/enfire.wav"));
		// precache_sound2("enforcer/enfstop.wav");
		QBUILTIN(qb::precache_sound2, QSTR(55590, "enforcer/enfstop.wav"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(kind == 2)
	if (kind == 2.0f)
	{
		// precache_model("progs/fireball.mdl");
		QBUILTIN(qb::precache_model, QSTR(53450, "progs/fireball.mdl"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(kind == 3)
	if (kind == 3.0f)
	{
		// precache_model(VR_ModelOr("progs/lavarock.mdl", "progs/lavaball.mdl"));
		QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(53451, "progs/lavarock.mdl"), QSTR(56721, "progs/lavaball.mdl"))));
		// precache_sound2("misc/spike.wav");
		QBUILTIN(qb::precache_sound2, QSTR(56732, "misc/spike.wav"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(kind == 4)
	if (kind == 4.0f)
	{
		// precache_model("progs/missile.mdl");
		QBUILTIN(qb::precache_model, QSTR(56739, "progs/missile.mdl"));
		// precache_sound("weapons/sgun1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56737, "weapons/sgun1.wav"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(kind == 5)
	if (kind == 5.0f)
	{
		// precache_model2("progs/lspike.mdl");
		QBUILTIN(qb::precache_model2, QSTR(53426, "progs/lspike.mdl"));
		// precache_sound2("lavagun/snail.wav");        // lava nail gun cooldown
		QBUILTIN(qb::precache_sound2, QSTR(56740, "lavagun/snail.wav"));
		// precache_sound2("weapons/rocket1i.wav");
		QBUILTIN(qb::precache_sound2, QSTR(56741, "weapons/rocket1i.wav"));
		// precache_sound2("weapons/spike2.wav");
		QBUILTIN(qb::precache_sound2, QSTR(56731, "weapons/spike2.wav"));
		// }
		QCPP_LEAVE(); return;
	}
	// precache_sound("weapons/spike2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56731, "weapons/spike2.wav"));
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED trap_shooter (0 .5 .8) (-8 -8 -8) (8 8 8) superspike laser lavaball rocket silent
Continuously fires spikes.
"wait" time between spike (1.0 default)
"nextthink" delay before firing first spike, so multiple shooters can be stagered.
*/
// misc.qc:600
void trap_shooter ()
{
	QCPP_ENTERF(2426, 1);
	float t0;
	// trap_spikeshooter();
	qc::trap_spikeshooter();
	// if(self.wait == 0)
	if (E(G->self)->wait == 0.0f)
	{
		// self.wait = 1;
		QSETF(G->self, fld::wait, 186128, 1.0f);
	}
	// self.state = 1;
	QSETF(G->self, fld::state, 186130, 1.0f);
	// self.nextthink = self.nextthink + self.wait + self.ltime;
	t0 = E(G->self)->nextthink + E(G->self)->wait;
	t0 = t0 + E(G->self)->ltime;
	QSETF(G->self, fld::nextthink, 186137, t0);
	// self.think = shooter_think;
	QSETI(G->self, fld::think, 186139, G->shooter_think);
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:614
void trap_shooter_use ()
{
	QCPP_ENTERF(2427, 5);
	// self.state = 1 - self.state;
	QSETF(G->self, fld::state, 186144, 1.0f - E(G->self)->state);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trap_switched_shooter (0 .5 .8) (-8 -8 -8) (8 8 8) superspike laser lavaball rocket silent
Continuously fires spikes.
"wait" time between spike (1.0 default)
"nextthink" delay before firing first spike, so multiple shooters can be stagered.
"state" 0 initially off, 1 initially on. (0 default)
*/
// misc.qc:625
void trap_switched_shooter ()
{
	QCPP_ENTERF(2428, 1);
	float t0;
	// trap_spikeshooter();
	qc::trap_spikeshooter();
	// if(self.wait == 0)
	if (E(G->self)->wait == 0.0f)
	{
		// self.wait = 1;
		QSETF(G->self, fld::wait, 186151, 1.0f);
	}
	// self.nextthink = self.nextthink + self.wait + self.ltime;
	t0 = E(G->self)->nextthink + E(G->self)->wait;
	t0 = t0 + E(G->self)->ltime;
	QSETF(G->self, fld::nextthink, 186158, t0);
	// self.think = shooter_think;
	QSETI(G->self, fld::think, 186160, G->shooter_think);
	// self.use = trap_shooter_use;
	QSETI(G->self, fld::use, 186162, G->trap_shooter_use);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED air_bubbles (0 .5 .8) (-8 -8 -8) (8 8 8)

testing air bubbles
*/
// misc.qc:651
void air_bubbles ()
{
	QCPP_ENTERF(2429, 2);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove (self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/s_bubble.spr");
	QBUILTIN(qb::precache_model, QSTR(56742, "progs/s_bubble.spr"));
	// if(!self.speed) self.speed = 15;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 186174, 15.0f);
	}
	// if(!self.count) self.count = 20;
	if (!QI(E(G->self)->count))
	{
		QSETF(G->self, fld::count, 186178, 20.0f);
	}
	// self.count = ceil(self.count);
	F(OFS_RETURN) = qbi::ceil(E(G->self)->count);
	QSETF(G->self, fld::count, 186182, F(OFS_RETURN));
	// if(!self.waitmin) self.waitmin = 1;
	if (!QI(E(G->self)->waitmin))
	{
		QSETF(G->self, fld::waitmin, 186186, 1.0f);
	}
	// self.use = air_bubbles_use;
	QSETI(G->self, fld::use, 186188, G->air_bubbles_use);
	// self.think = make_bubbles;
	QSETI(G->self, fld::think, 186190, G->make_bubbles);
	// self.state = self.state & 1;
	QSETF(G->self, fld::state, 186194, (float)((int)E(G->self)->state & (int)1.0f));
	// if(self.targetname == "" || self.state){
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")) || E(G->self)->state)
	{
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 186202, G->time + 1.0f);
		// self.state = 1;
		QSETF(G->self, fld::state, 186204, 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:681
void make_bubbles ()
{
	QCPP_ENTERF(2430, 1);
	int bubble, t0;
	// bubble = spawn();
	bubble = QBUILTINI(qb::spawn);
	// bubble.owner = self;
	QSETI(bubble, fld::owner, 186209, G->self);
	// setmodel(bubble, "progs/s_bubble.spr");
	QBUILTIN(qb::setmodel, bubble, QSTR(56742, "progs/s_bubble.spr"));
	// setorigin(bubble, self.origin);
	QBUILTIN(qb::setorigin, bubble, E(G->self)->origin);
	// bubble.movetype = MOVETYPE_NOCLIP;
	QSETF(bubble, fld::movetype, 186217, G->FL_CLIENT_);
	// bubble.solid = SOLID_NOT;
	QSETF(bubble, fld::solid, 186219, 0.0f);
	// bubble.velocity = '0 0 0';
	QSETV3(bubble, fld::velocity, 186221, glm::vec3(0.0f, 0.0f, 0.0f));
	// bubble.velocity_z = self.speed;
	QSETF(bubble, fld::velocity_z, 186224, E(G->self)->speed);
	// bubble.nextthink = time +  0.5 * random();
	t0 = QI(0.5f * qbi::random());
	QSETF(bubble, fld::nextthink, 186229, G->time + QF(t0));
	// bubble.think = bubble_bob;
	QSETI(bubble, fld::think, 186231, G->bubble_bob);
	// bubble.touch = bubble_remove;
	QSETI(bubble, fld::touch, 186233, G->bubble_remove);
	// bubble.classname = "bubble";
	QSETI(bubble, fld::classname, 186235, QSTR(56743, "bubble"));
	// bubble.frame = 0;
	QSETF(bubble, fld::frame, 186237, 0.0f);
	// bubble.cnt = 0;
	QSETF(bubble, fld::cnt, 186239, 0.0f);
	// setsize(bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// self.nextthink = time + self.owner.waitmin + random();
	t0 = QI(G->time + E(E(G->self)->owner)->waitmin);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(G->self, fld::nextthink, 186250, QF(t0));
	// self.think = make_bubbles;
	QSETI(G->self, fld::think, 186252, G->make_bubbles);
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:713
void bubble_split ()
{
	QCPP_ENTERF(2431, 1);
	int bubble, t0;
	// bubble = spawn();
	bubble = QBUILTINI(qb::spawn);
	// bubble.owner = self.owner;
	QSETI(bubble, fld::owner, 186258, E(G->self)->owner);
	// setmodel(bubble, "progs/s_bubble.spr");
	QBUILTIN(qb::setmodel, bubble, QSTR(56742, "progs/s_bubble.spr"));
	// setorigin(bubble, self.origin);
	QBUILTIN(qb::setorigin, bubble, E(G->self)->origin);
	// bubble.movetype = MOVETYPE_NOCLIP;
	QSETF(bubble, fld::movetype, 186266, G->FL_CLIENT_);
	// bubble.solid = SOLID_NOT;
	QSETF(bubble, fld::solid, 186268, 0.0f);
	// bubble.velocity = self.velocity;
	QSETV3(bubble, fld::velocity, 186271, E(G->self)->velocity);
	// bubble.velocity_z = bubble.velocity_z * 0.9;
	QSETF(bubble, fld::velocity_z, 186275, E(bubble)->velocity.z * 0.899999976f);
	// bubble.alpha = self.alpha;
	QSETF(bubble, fld::alpha, 186278, E(G->self)->alpha);
	// bubble.nextthink = time + 0.5 * random();
	t0 = QI(0.5f * qbi::random());
	QSETF(bubble, fld::nextthink, 186283, G->time + QF(t0));
	// bubble.think = bubble_bob;
	QSETI(bubble, fld::think, 186285, G->bubble_bob);
	// bubble.touch = bubble_remove;
	QSETI(bubble, fld::touch, 186287, G->bubble_remove);
	// bubble.classname = "bubble";
	QSETI(bubble, fld::classname, 186289, QSTR(56743, "bubble"));
	// bubble.frame = 1;
	QSETF(bubble, fld::frame, 186291, 1.0f);
	// self.frame = 1;
	QSETF(G->self, fld::frame, 186293, 1.0f);
	// self.cnt = bubble.cnt = self.owner.count * 0.5;
	t0 = QI(E(E(G->self)->owner)->count * 0.5f);
	QSETF(bubble, fld::cnt, 186298, QF(t0));
	QSETF(G->self, fld::cnt, 186300, QF(t0));
	// setsize(bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// bubble_bob();
	qc::bubble_bob();
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:747
void bubble_remove ()
{
	QCPP_ENTERF(2432, 4);
	// if(other.classname == self.classname)
	if (QCPP_SEQ(E(G->other)->classname, E(G->self)->classname))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:757
void bubble_bob ()
{
	QCPP_ENTERF(2433, 2);
	float rnd1, rnd2, rnd3, maxz, minz, t0;
	int t1;
	// rnd1 = pointcontents(self.origin);
	rnd1 = QBUILTINF(qb::pointcontents, E(G->self)->origin);
	// if(rnd1 == CONTENT_SOLID)
	if (rnd1 == G->CONTENT_SOLID_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// else if(rnd1 == CONTENT_EMPTY)
	}
	else if (rnd1 == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if(self.cnt < 16)
		if (E(G->self)->cnt < 16.0f)
		{
			// self.cnt = 16;
			QSETF(G->self, fld::cnt, 186329, 16.0f);
		}
		// self.cnt = self.cnt + 1;
	}
	QSETF(G->self, fld::cnt, 186333, E(G->self)->cnt + 1.0f);
	// if(self.cnt == ceil(self.count * 0.2)) // HONEY
	t0 = E(G->self)->cnt;
	t0 = t0 == qbi::ceil(E(G->self)->count * 0.200000003f);
	if (QI(t0))
	{
		// bubble_split();
		qc::bubble_split();
	}
	// if(self.cnt >= self.owner.count) { // HONEY
	if (E(G->self)->cnt >= E(E(G->self)->owner)->count)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// rnd1 = self.velocity_x + (-10 + (random() * 20));
	t0 = E(G->self)->velocity.x;
	t1 = QI(qbi::random() * 20.0f);
	rnd1 = t0 + (-10.0f + QF(t1));
	// rnd2 = self.velocity_y + (-10 + (random() * 20));
	t0 = E(G->self)->velocity.y;
	t1 = QI(qbi::random() * 20.0f);
	rnd2 = t0 + (-10.0f + QF(t1));
	// rnd3 = self.velocity_z + 10 + random() * 10;
	t0 = E(G->self)->velocity.z + 10.0f;
	t1 = QI(qbi::random() * 10.0f);
	rnd3 = t0 + QF(t1);
	// if(rnd1 > 10)
	if (rnd1 > 10.0f)
	{
		// rnd1 = 5;
		rnd1 = 5.0f;
	}
	// if(rnd1 < -10)
	if (rnd1 < -10.0f)
	{
		// rnd1 = -5;
		rnd1 = -5.0f;
	}
	// if(rnd2 > 10)
	if (rnd2 > 10.0f)
	{
		// rnd2 = 5;
		rnd2 = 5.0f;
	}
	// if(rnd2 < -10)
	if (rnd2 < -10.0f)
	{
		// rnd2 = -5;
		rnd2 = -5.0f;
	}
	// if(self.owner.speed){
	if (E(E(G->self)->owner)->speed != 0.0f)
	{
		// maxz = self.owner.speed + 15;
		maxz = E(E(G->self)->owner)->speed + 15.0f;
		// minz = self.owner.speed - 5;
		minz = E(E(G->self)->owner)->speed - 5.0f;
		// }else{
		// maxz = 30;
	}
	else
	{
		maxz = 30.0f;
		// minz = 10;
		minz = 10.0f;
		// if(rnd3 < minz)
	}
	if (rnd3 < minz)
	{
		// rnd3 = minz + 5;
		rnd3 = minz + 5.0f;
	}
	// if(rnd3 > maxz)
	if (rnd3 > maxz)
	{
		// rnd3 = maxz - 5;
		rnd3 = maxz - 5.0f;
	}
	// self.velocity_x = rnd1;
	QSETF(G->self, fld::velocity, 186395, rnd1);
	// self.velocity_y = rnd2;
	QSETF(G->self, fld::velocity_y, 186397, rnd2);
	// self.velocity_z = rnd3;
	QSETF(G->self, fld::velocity_z, 186399, rnd3);
	// self.nextthink = time  + 0.5 * random();
	t0 = 0.5f * qbi::random();
	QSETF(G->self, fld::nextthink, 186404, G->time + t0);
	// self.think = bubble_bob;
	QSETI(G->self, fld::think, 186406, G->bubble_bob);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED viewthing (0 .5 .8) (-8 -8 -8) (8 8 8)

Just for the debugging level.  Don't use
*/
// misc.qc:829
void viewthing ()
{
	QCPP_ENTERF(2434, 6);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 186409, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 186411, 0.0f);
	// precache_model("progs/player.mdl");
	QBUILTIN(qb::precache_model, QSTR(55482, "progs/player.mdl"));
	// setmodel(self, "progs/player.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55482, "progs/player.mdl"));
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:846
void func_wall_use ()
{
	QCPP_ENTERF(2435, 5);
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 186421, 1.0f - E(G->self)->frame);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_wall (0 .5 .8) ?
This is just a solid wall if not inhibitted
*/
// misc.qc:854
void func_wall ()
{
	QCPP_ENTERF(2436, 9);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 186424, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
	QSETF(G->self, fld::movetype, 186426, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 186428, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = func_wall_use;
	QSETI(G->self, fld::use, 186430, G->func_wall_use);
	// VR_PrecacheOwnModel(); // VR: an external brush model (vrfiringrange's second row of monster buttons)
	qc::VR_PrecacheOwnModel();
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_illusionary (0 .5 .8) ?
A simple entity that looks solid but lets you walk through it.
*/
// misc.qc:869
void func_illusionary ()
{
	QCPP_ENTERF(2437, 9);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 186437, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 186439, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 186441, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_episodegate (0 .5 .8) ? E1 E2 E3 E4
This bmodel will appear if the episode has allready been completed, so players can't reenter it.
*/
// misc.qc:882
void func_episodegate ()
{
	QCPP_ENTERF(2438, 3);
	// if(!(serverflags & self.spawnflags))
	if (!QI((float)((int)G->serverflags & (int)E(G->self)->spawnflags)))
	{
		// return;            // can still enter episode
		QCPP_LEAVE(); return;
	}
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 186453, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
	QSETF(G->self, fld::movetype, 186455, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 186457, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = func_wall_use;
	QSETI(G->self, fld::use, 186459, G->func_wall_use);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_bossgate (0 .5 .8) ?
This bmodel appears unless players have all of the episode sigils.
*/
// misc.qc:898
void func_bossgate ()
{
	QCPP_ENTERF(2439, 3);
	// if((serverflags & 15) == 15)
	if ((float)((int)G->serverflags & (int)15.0f) == 15.0f)
	{
		// return;        // all episodes completed
		QCPP_LEAVE(); return;
	}
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 186469, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
	QSETF(G->self, fld::movetype, 186471, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 186473, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = func_wall_use;
	QSETI(G->self, fld::use, 186475, G->func_wall_use);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_suck_wind (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:912
void ambient_suck_wind ()
{
	QCPP_ENTERF(2440, 2);
	// precache_sound("ambience/suck1.wav");
	I(OFS_PARM0) = QSTR(56744, "ambience/suck1.wav");
	QCPP_BUILTIN(186482, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/suck1.wav", 1, ATTN_IDLE);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(56744, "ambience/suck1.wav");
	F(OFS_PARM2) = 1.0f;
	F(OFS_PARM3) = G->VR_ATT_DAGGER_;
	QCPP_BUILTIN(186487, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186488, 0, qct::SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_drone (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:921
void ambient_drone ()
{
	QCPP_ENTERF(2441, 2);
	// precache_sound("ambience/drone6.wav");
	I(OFS_PARM0) = QSTR(56745, "ambience/drone6.wav");
	QCPP_BUILTIN(186491, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/drone6.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(56745, "ambience/drone6.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186496, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186497, 0, qct::SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_flouro_buzz (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:930
void ambient_flouro_buzz ()
{
	QCPP_ENTERF(2442, 2);
	// precache_sound("ambience/buzz1.wav");
	I(OFS_PARM0) = QSTR(56717, "ambience/buzz1.wav");
	QCPP_BUILTIN(186500, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/buzz1.wav", 1, ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(56717, "ambience/buzz1.wav");
	F(OFS_PARM2) = 1.0f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186505, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186506, 0, qct::SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_drip (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:938
void ambient_drip ()
{
	QCPP_ENTERF(2443, 2);
	// precache_sound("ambience/drip1.wav");
	I(OFS_PARM0) = QSTR(56746, "ambience/drip1.wav");
	QCPP_BUILTIN(186509, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/drip1.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(56746, "ambience/drip1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186514, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186515, 0, qct::SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_comp_hum (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:946
void ambient_comp_hum ()
{
	QCPP_ENTERF(2444, 2);
	// precache_sound("ambience/comp1.wav");
	I(OFS_PARM0) = QSTR(56747, "ambience/comp1.wav");
	QCPP_BUILTIN(186518, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/comp1.wav", 1, ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(56747, "ambience/comp1.wav");
	F(OFS_PARM2) = 1.0f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186523, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186524, 0, qct::SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_thunder (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:954
void ambient_thunder ()
{
	QCPP_ENTERF(2445, 2);
	// precache_sound("ambience/thunder1.wav");
	I(OFS_PARM0) = QSTR(56748, "ambience/thunder1.wav");
	QCPP_BUILTIN(186527, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/thunder1.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(56748, "ambience/thunder1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186532, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186533, 0, qct::SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_light_buzz (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:962
void ambient_light_buzz ()
{
	QCPP_ENTERF(2446, 2);
	// precache_sound("ambience/fl_hum1.wav");
	I(OFS_PARM0) = QSTR(56716, "ambience/fl_hum1.wav");
	QCPP_BUILTIN(186536, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/fl_hum1.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(56716, "ambience/fl_hum1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186541, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186542, 0, qct::SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_swamp1 (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:970
void ambient_swamp1 ()
{
	QCPP_ENTERF(2447, 2);
	// precache_sound("ambience/swamp1.wav");
	I(OFS_PARM0) = QSTR(56749, "ambience/swamp1.wav");
	QCPP_BUILTIN(186545, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/swamp1.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(56749, "ambience/swamp1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186550, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186551, 0, qct::SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_swamp2 (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:978
void ambient_swamp2 ()
{
	QCPP_ENTERF(2448, 2);
	// precache_sound("ambience/swamp2.wav");
	I(OFS_PARM0) = QSTR(56750, "ambience/swamp2.wav");
	QCPP_BUILTIN(186554, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/swamp2.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(56750, "ambience/swamp2.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186559, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186560, 0, qct::SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

// misc.qc:989
void noise_think ()
{
	QCPP_ENTERF(2449, 9);
	// self.nextthink = time + 0.5;
	QSETF(G->self, fld::nextthink, 186563, G->time + 0.5f);
	// sound(self, 1, "enforcer/enfire.wav", 1, ATTN_NORM);
	qc::sound(G->self, 1.0f, QSTR(55589, "enforcer/enfire.wav"), 1.0f, G->TRUE_);
	// sound(self, 2, "enforcer/enfstop.wav", 1, ATTN_NORM);
	qc::sound(G->self, 2.0f, QSTR(55590, "enforcer/enfstop.wav"), 1.0f, G->TRUE_);
	// sound(self, 3, "enforcer/sight1.wav", 1, ATTN_NORM);
	qc::sound(G->self, 3.0f, QSTR(53647, "enforcer/sight1.wav"), 1.0f, G->TRUE_);
	// sound(self, 4, "enforcer/sight2.wav", 1, ATTN_NORM);
	qc::sound(G->self, 4.0f, QSTR(53648, "enforcer/sight2.wav"), 1.0f, G->TRUE_);
	// sound(self, 5, "enforcer/sight3.wav", 1, ATTN_NORM);
	qc::sound(G->self, 5.0f, QSTR(53649, "enforcer/sight3.wav"), 1.0f, G->TRUE_);
	// sound(self, 6, "enforcer/sight4.wav", 1, ATTN_NORM);
	qc::sound(G->self, 6.0f, QSTR(53650, "enforcer/sight4.wav"), 1.0f, G->TRUE_);
	// sound(self, 7, "enforcer/pain1.wav", 1, ATTN_NORM);
	qc::sound(G->self, 7.0f, QSTR(55592, "enforcer/pain1.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED misc_noisemaker (1 0.5 0) (-10 -10 -10) (10 10 10)

For optimzation testing, starts a lot of sounds.
*/
// misc.qc:1007
void misc_noisemaker ()
{
	QCPP_ENTERF(2450, 2);
	float t0;
	// precache_sound2("enforcer/enfire.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55589, "enforcer/enfire.wav"));
	// precache_sound2("enforcer/enfstop.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55590, "enforcer/enfstop.wav"));
	// precache_sound2("enforcer/sight1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53647, "enforcer/sight1.wav"));
	// precache_sound2("enforcer/sight2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53648, "enforcer/sight2.wav"));
	// precache_sound2("enforcer/sight3.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53649, "enforcer/sight3.wav"));
	// precache_sound2("enforcer/sight4.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53650, "enforcer/sight4.wav"));
	// precache_sound2("enforcer/pain1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55592, "enforcer/pain1.wav"));
	// precache_sound2("enforcer/pain2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55593, "enforcer/pain2.wav"));
	// precache_sound2("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55588, "enforcer/death1.wav"));
	// precache_sound2("enforcer/idle1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55591, "enforcer/idle1.wav"));
	// self.nextthink = time + 0.1 + random();
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::nextthink, 186631, t0);
	// self.think = noise_think;
	QSETI(G->self, fld::think, 186633, G->noise_think);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void info_null ()
{
	float *const qg = qcvm->globals;
	qc::info_null ();
	QCPP_DONEG();
}
void info_notnull ()
{
	float *const qg = qcvm->globals;
	qc::info_notnull ();
	QCPP_DONEG();
}
void light_use ()
{
	float *const qg = qcvm->globals;
	qc::light_use ();
	QCPP_DONEG();
}
void light ()
{
	float *const qg = qcvm->globals;
	qc::light ();
	QCPP_DONEG();
}
void light_fluoro ()
{
	float *const qg = qcvm->globals;
	qc::light_fluoro ();
	QCPP_DONEG();
}
void light_fluorospark ()
{
	float *const qg = qcvm->globals;
	qc::light_fluorospark ();
	QCPP_DONEG();
}
void light_globe ()
{
	float *const qg = qcvm->globals;
	qc::light_globe ();
	QCPP_DONEG();
}
void FireAmbient ()
{
	float *const qg = qcvm->globals;
	qc::FireAmbient ();
	QCPP_DONEG();
}
void light_torch_small_walltorch ()
{
	float *const qg = qcvm->globals;
	qc::light_torch_small_walltorch ();
	QCPP_DONEG();
}
void light_flame_large_yellow ()
{
	float *const qg = qcvm->globals;
	qc::light_flame_large_yellow ();
	QCPP_DONEG();
}
void light_flame_small_yellow ()
{
	float *const qg = qcvm->globals;
	qc::light_flame_small_yellow ();
	QCPP_DONEG();
}
void light_flame_small_white ()
{
	float *const qg = qcvm->globals;
	qc::light_flame_small_white ();
	QCPP_DONEG();
}
void misc_fireball ()
{
	float *const qg = qcvm->globals;
	qc::misc_fireball ();
	QCPP_DONEG();
}
void fire_fly ()
{
	float *const qg = qcvm->globals;
	qc::fire_fly ();
	QCPP_DONEG();
}
void fire_touch ()
{
	float *const qg = qcvm->globals;
	qc::fire_touch ();
	QCPP_DONEG();
}
void barrel_explode ()
{
	float *const qg = qcvm->globals;
	qc::barrel_explode ();
	QCPP_DONEG();
}
void VR_Explobox_Impact ()
{
	float *const qg = qcvm->globals;
	qc::VR_Explobox_Impact (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Explobox_Setup ()
{
	float *const qg = qcvm->globals;
	qc::VR_Explobox_Setup ();
	QCPP_DONEG();
}
void misc_explobox ()
{
	float *const qg = qcvm->globals;
	qc::misc_explobox ();
	QCPP_DONEG();
}
void misc_explobox2 ()
{
	float *const qg = qcvm->globals;
	qc::misc_explobox2 ();
	QCPP_DONEG();
}
void spikeshooter_use ()
{
	float *const qg = qcvm->globals;
	qc::spikeshooter_use ();
	QCPP_DONEG();
}
void shooter_think ()
{
	float *const qg = qcvm->globals;
	qc::shooter_think ();
	QCPP_DONEG();
}
void spikeshooter_kind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::spikeshooter_kind (I(OFS_PARM0));
}
void trap_spikeshooter ()
{
	float *const qg = qcvm->globals;
	qc::trap_spikeshooter ();
	QCPP_DONEG();
}
void trap_shooter ()
{
	float *const qg = qcvm->globals;
	qc::trap_shooter ();
	QCPP_DONEG();
}
void trap_shooter_use ()
{
	float *const qg = qcvm->globals;
	qc::trap_shooter_use ();
	QCPP_DONEG();
}
void trap_switched_shooter ()
{
	float *const qg = qcvm->globals;
	qc::trap_switched_shooter ();
	QCPP_DONEG();
}
void air_bubbles ()
{
	float *const qg = qcvm->globals;
	qc::air_bubbles ();
	QCPP_DONEG();
}
void make_bubbles ()
{
	float *const qg = qcvm->globals;
	qc::make_bubbles ();
	QCPP_DONEG();
}
void bubble_split ()
{
	float *const qg = qcvm->globals;
	qc::bubble_split ();
	QCPP_DONEG();
}
void bubble_remove ()
{
	float *const qg = qcvm->globals;
	qc::bubble_remove ();
	QCPP_DONEG();
}
void bubble_bob ()
{
	float *const qg = qcvm->globals;
	qc::bubble_bob ();
	QCPP_DONEG();
}
void viewthing ()
{
	float *const qg = qcvm->globals;
	qc::viewthing ();
	QCPP_DONEG();
}
void func_wall_use ()
{
	float *const qg = qcvm->globals;
	qc::func_wall_use ();
	QCPP_DONEG();
}
void func_wall ()
{
	float *const qg = qcvm->globals;
	qc::func_wall ();
	QCPP_DONEG();
}
void func_illusionary ()
{
	float *const qg = qcvm->globals;
	qc::func_illusionary ();
	QCPP_DONEG();
}
void func_episodegate ()
{
	float *const qg = qcvm->globals;
	qc::func_episodegate ();
	QCPP_DONEG();
}
void func_bossgate ()
{
	float *const qg = qcvm->globals;
	qc::func_bossgate ();
	QCPP_DONEG();
}
void ambient_suck_wind ()
{
	float *const qg = qcvm->globals;
	qc::ambient_suck_wind ();
	QCPP_DONEG();
}
void ambient_drone ()
{
	float *const qg = qcvm->globals;
	qc::ambient_drone ();
	QCPP_DONEG();
}
void ambient_flouro_buzz ()
{
	float *const qg = qcvm->globals;
	qc::ambient_flouro_buzz ();
	QCPP_DONEG();
}
void ambient_drip ()
{
	float *const qg = qcvm->globals;
	qc::ambient_drip ();
	QCPP_DONEG();
}
void ambient_comp_hum ()
{
	float *const qg = qcvm->globals;
	qc::ambient_comp_hum ();
	QCPP_DONEG();
}
void ambient_thunder ()
{
	float *const qg = qcvm->globals;
	qc::ambient_thunder ();
	QCPP_DONEG();
}
void ambient_light_buzz ()
{
	float *const qg = qcvm->globals;
	qc::ambient_light_buzz ();
	QCPP_DONEG();
}
void ambient_swamp1 ()
{
	float *const qg = qcvm->globals;
	qc::ambient_swamp1 ();
	QCPP_DONEG();
}
void ambient_swamp2 ()
{
	float *const qg = qcvm->globals;
	qc::ambient_swamp2 ();
	QCPP_DONEG();
}
void noise_think ()
{
	float *const qg = qcvm->globals;
	qc::noise_think ();
	QCPP_DONEG();
}
void misc_noisemaker ()
{
	float *const qg = qcvm->globals;
	qc::misc_noisemaker ();
	QCPP_DONEG();
}
} // namespace qct
