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
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int origin_z = 12;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int info_null = 2402;
constexpr int info_notnull = 2403;
constexpr int light_use = 2404;
constexpr int light = 2405;
constexpr int light_fluoro = 2406;
constexpr int light_fluorospark = 2407;
constexpr int light_globe = 2408;
constexpr int FireAmbient = 2409;
constexpr int light_torch_small_walltorch = 2410;
constexpr int light_flame_large_yellow = 2411;
constexpr int light_flame_small_yellow = 2412;
constexpr int light_flame_small_white = 2413;
constexpr int misc_fireball = 2414;
constexpr int fire_fly = 2415;
constexpr int fire_touch = 2416;
constexpr int barrel_explode = 2417;
constexpr int VR_Explobox_Impact = 2418;
constexpr int VR_Explobox_Setup = 2419;
constexpr int misc_explobox = 2420;
constexpr int misc_explobox2 = 2421;
constexpr int spikeshooter_use = 2422;
constexpr int shooter_think = 2423;
constexpr int spikeshooter_kind = 2424;
constexpr int trap_spikeshooter = 2425;
constexpr int trap_shooter = 2426;
constexpr int trap_shooter_use = 2427;
constexpr int trap_switched_shooter = 2428;
constexpr int air_bubbles = 2429;
constexpr int make_bubbles = 2430;
constexpr int bubble_split = 2431;
constexpr int bubble_remove = 2432;
constexpr int bubble_bob = 2433;
constexpr int viewthing = 2434;
constexpr int func_wall_use = 2435;
constexpr int func_wall = 2436;
constexpr int func_illusionary = 2437;
constexpr int func_episodegate = 2438;
constexpr int func_bossgate = 2439;
constexpr int ambient_suck_wind = 2440;
constexpr int ambient_drone = 2441;
constexpr int ambient_flouro_buzz = 2442;
constexpr int ambient_drip = 2443;
constexpr int ambient_comp_hum = 2444;
constexpr int ambient_thunder = 2445;
constexpr int ambient_light_buzz = 2446;
constexpr int ambient_swamp1 = 2447;
constexpr int ambient_swamp2 = 2448;
constexpr int noise_think = 2449;
constexpr int misc_noisemaker = 2450;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

/*QUAKED info_null (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for spotlights, etc.
*/
// misc.qc:6
void info_null ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_null, 2);
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(185318, 1, 14); // remove
	// };
}

/*QUAKED info_notnull (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for lightning.
*/
// misc.qc:14
void info_notnull ()
{
	const FnFrame frame (fnum::info_notnull, 1);
	// };
}

// misc.qc:24
void light_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_use, 4);
	const Ent self = game::self ();
	// if(self.spawnflags & START_OFF)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if(self.spawnflags & SWITCH_TO_FADE){ // HONEY
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.think = light_fade_in;
			self.set (&qfields::think, G->light_fade_in);
			// light_fade_in();
			qc::light_fade_in();
			// }else{
			// lightstyle(self.style, "m");
		}
		else
		{
			QBUILTIN(qb::lightstyle, self->style, QSTR(55419, "m"));
			// self.spawnflags = self.spawnflags - START_OFF;
		}
		self.set (&qfields::spawnflags, self->spawnflags - G->TRUE_);
		// };
		return;
	}
	// if(self.spawnflags & SWITCH_TO_FLICKER) // HONEY
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// lightstyle(self.style, "cbaabktsdtbccbrtbklcdfbabcbacacbclkkquakeacbcbcbbklklc");
		QBUILTIN(qb::lightstyle, self->style, QSTR(56714, "cbaabktsdtbccbrtbklcdfbabcbacacbclkkquakeacbcbcbbklklc"));
		// else if(self.spawnflags & SWITCH_TO_FADE){
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.think = light_fade_out;
		self.set (&qfields::think, G->light_fade_out);
		// light_fade_out();
		qc::light_fade_out();
		// }else{
		// lightstyle(self.style, "a");
	}
	else
	{
		QBUILTIN(qb::lightstyle, self->style, QSTR(55407, "a"));
		// self.spawnflags = self.spawnflags + START_OFF;
	}
	self.set (&qfields::spawnflags, self->spawnflags + G->TRUE_);
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::light, 3);
	const Ent self = game::self ();
	int e, t0;
	// if(!self.targetname)
	if (QCPP_SNOT(self->targetname))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(!self.waitmin) { self.waitmin = 0.1; }
	if (!QI(self->waitmin))
	{
		self.set (&qfields::waitmin, 0.100000001f);
	}
	// if(self.style >= 32)
	if (self->style >= 32.0f)
	{
		// e = find(world, targetname, self.targetname);
		e = QBUILTINI(qb::find, G->world, fld::targetname, self->targetname.bits ());
		// while(e.classname != "light"){
		for (;;)
		{
			frame.loop (3);
			if (!QI(QCPP_SNE(E(e)->classname, QSTR(56715, "light")))) break;
			// e = find(e, targetname, self.targetname);
			e = QBUILTINI(qb::find, e, fld::targetname, self->targetname.bits ());
		}
		// }
		// if(e.style == self.style && e != self) {
		t0 = QI(E(e)->style == self->style);
		if (QF(t0) && (e != G->self.ofs ()))
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			return;
		}
		// self.use = light_use;
		self.set (&qfields::use, G->light_use);
		// if(self.spawnflags & START_OFF){
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// lightstyle(self.style, "a");
			QBUILTIN(qb::lightstyle, self->style, QSTR(55407, "a"));
			// };
			return;
		}
		// lightstyle(self.style, "m");
		QBUILTIN(qb::lightstyle, self->style, QSTR(55419, "m"));
		// self.cnt = 11; //for fading
		self.set (&qfields::cnt, 11.0f);
	}
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::light_fluoro, 3);
	const Ent self = game::self ();
	// if(self.style >= 32)
	if (self->style >= 32.0f)
	{
		// self.use = light_use;
		self.set (&qfields::use, G->light_use);
		// if(self.spawnflags & START_OFF)
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// lightstyle(self.style, "a");
			QBUILTIN(qb::lightstyle, self->style, QSTR(55407, "a"));
			// else
			// lightstyle(self.style, "m");
		}
		else
		{
			QBUILTIN(qb::lightstyle, self->style, QSTR(55419, "m"));
			// precache_sound("ambience/fl_hum1.wav");
		}
	}
	QBUILTIN(qb::precache_sound, QSTR(56716, "ambience/fl_hum1.wav"));
	// ambientsound(self.origin, "ambience/fl_hum1.wav", 0.5, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, self->origin, QSTR(56716, "ambience/fl_hum1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::light_fluorospark, 2);
	const Ent self = game::self ();
	// if(!self.style)
	if (!QI(self->style))
	{
		// self.style = 10;
		self.set (&qfields::style, 10.0f);
	}
	// precache_sound("ambience/buzz1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56717, "ambience/buzz1.wav"));
	// ambientsound(self.origin, "ambience/buzz1.wav", 0.5, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, self->origin, QSTR(56717, "ambience/buzz1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

/*QUAKED light_globe (0 1 0) (-8 -8 -8) (8 8 8)
Sphere globe light.
Default light value is 300
Default style is 0
*/
// misc.qc:137
void light_globe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_globe, 2);
	// precache_model("progs/s_light.spr");
	I(OFS_PARM0) = QSTR(56718, "progs/s_light.spr");
	QCPP_BUILTIN(185454, 1, 19); // precache_model
	// setmodel(self, "progs/s_light.spr");
	I(OFS_PARM0) = G->self.ofs ();
	I(OFS_PARM1) = QSTR(56718, "progs/s_light.spr");
	QCPP_BUILTIN(185457, 2, 4); // setmodel
	// makestatic(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(185459, 1, 47); // makestatic
	// };
}

// misc.qc:144
void FireAmbient ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::FireAmbient, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/fire1.wav");
	I(OFS_PARM0) = QSTR(55271, "ambience/fire1.wav");
	QCPP_BUILTIN(185462, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/fire1.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, self->origin);
	I(OFS_PARM1) = QSTR(55271, "ambience/fire1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(185467, 4, 50); // ambientsound
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::light_torch_small_walltorch, 2);
	const Ent self = game::self ();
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
		if (!QI((float)((int)self->spawnflags & (int)1.0f)))
		{
			// precache_sound("ambience/fire1.wav");
			QBUILTIN(qb::precache_sound, QSTR(55271, "ambience/fire1.wav"));
			// self.think = VR_WallTorch_LiveCrackle; // (from its first think: vr_walltorch.qc; taken, it goes on)
			self.set (&qfields::think, G->VR_WallTorch_LiveCrackle);
			// self.nextthink = time + 0.05;
			self.set (&qfields::nextthink, G->time + 0.0500000007f);
		}
		// self.think == VR_WallTorch_LiveCrackle, self.handtouch == VR_WallTorch_Handtouch));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56720, "walltorch: made live at %v, facing %g, crackle %g, takeable ..."), self->origin, self->angles.y, float(self->think == G->VR_WallTorch_LiveCrackle), float(self->handtouch == G->VR_WallTorch_Handtouch)));
		// return;
		return;
	}
	// if(!(self.spawnflags & 1))
	if (!QI((float)((int)self->spawnflags & (int)1.0f)))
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
		return;
	}
	// VR_FireSpot(2); // static wall torch: its visible flame also burns you
	qc::VR_FireSpot(2.0f);
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
}

/*QUAKED light_flame_large_yellow (0 1 0) (-10 -10 -12) (12 12 18)
Large yellow flame ball
*/
// misc.qc:198
void light_flame_large_yellow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_flame_large_yellow, 2);
	const Ent self = game::self ();
	// precache_model("progs/flame2.mdl");
	QBUILTIN(qb::precache_model, QSTR(55323, "progs/flame2.mdl"));
	// setmodel(self, "progs/flame2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55323, "progs/flame2.mdl"));
	// self.frame = 1;
	self.set (&qfields::frame, 1.0f);
	// if(vr_spawn_live)
	if (G->vr_spawn_live != 0.0f)
	{
		// VR_FlameProp_Setup(2, TRUE); // QVR: made by the toolgun: a prop (vr_walltorch.qc)
		qc::VR_FlameProp_Setup(2.0f, G->TRUE_);
		// return;
		return;
	}
	// FireAmbient();
	qc::FireAmbient();
	// VR_FireSpot(1); // QVR: it lights taken torches again (vr_walltorch.qc)
	qc::VR_FireSpot(1.0f);
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
}

/*QUAKED light_flame_small_yellow (0 1 0) (-8 -8 -8) (8 8 8) START_OFF
Small yellow flame ball
*/
// misc.qc:216
void light_flame_small_yellow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_flame_small_yellow, 2);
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
		return;
	}
	// FireAmbient();
	qc::FireAmbient();
	// VR_FireSpot(0); // QVR: it lights taken torches again (vr_walltorch.qc)
	qc::VR_FireSpot(0.0f);
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
}

/*QUAKED light_flame_small_white (0 1 0) (-10 -10 -40) (10 10 40) START_OFF
Small white flame ball
*/
// misc.qc:233
void light_flame_small_white ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_flame_small_white, 2);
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
		return;
	}
	// FireAmbient();
	qc::FireAmbient();
	// VR_FireSpot(0); // QVR: it lights taken torches again (vr_walltorch.qc)
	qc::VR_FireSpot(0.0f);
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
}

/*QUAKED misc_fireball (0 .5 .8) (-8 -8 -8) (8 8 8)
Lava Balls
*/
// misc.qc:256
void misc_fireball ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_fireball, 2);
	const Ent self = game::self ();
	int t0;
	// precache_model("progs/lavaball.mdl");
	QBUILTIN(qb::precache_model, QSTR(56721, "progs/lavaball.mdl"));
	// self.classname = "fireball";
	self.set (&qfields::classname, game::Str (QSTR(55310, "fireball")));
	// self.nextthink = time + (random() * 5);
	t0 = QI(qbi::random() * 5.0f);
	self.set (&qfields::nextthink, G->time + QF(t0));
	// self.think = fire_fly;
	self.set (&qfields::think, G->fire_fly);
	// if(!self.speed)
	if (!QI(self->speed))
	{
		// self.speed = 1000;
		self.set (&qfields::speed, 1000.0f);
	}
	// };
}

// misc.qc:267
void fire_fly ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fire_fly, 1);
	const Ent self = game::self ();
	int fireball, t0, t1;
	// fireball = spawn();
	fireball = QBUILTINI(qb::spawn);
	// fireball.solid = SOLID_TRIGGER;
	Ent (fireball).set (&qfields::solid, G->TRUE_);
	// fireball.movetype = MOVETYPE_TOSS;
	Ent (fireball).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// fireball.velocity = '0 0 1000';
	Ent (fireball).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 1000.0f));
	// fireball.velocity_x = (random() * 100) - 50;
	t0 = QI(qbi::random() * 100.0f);
	QSETF(fireball, fld::velocity, 185599, QF(t0) - 50.0f);
	// fireball.velocity_y = (random() * 100) - 50;
	t0 = QI(qbi::random() * 100.0f);
	QSETF(fireball, fld::velocity_y, 185604, QF(t0) - 50.0f);
	// fireball.velocity_z = self.speed + (random() * 200);
	t0 = QI(self->speed);
	t1 = QI(qbi::random() * 200.0f);
	t0 = QI(QF(t0) + QF(t1));
	QSETF(fireball, fld::velocity_z, 185610, QF(t0));
	// fireball.classname = "fireball";
	Ent (fireball).set (&qfields::classname, game::Str (QSTR(55310, "fireball")));
	// setmodel(fireball, "progs/lavaball.mdl");
	QBUILTIN(qb::setmodel, fireball, QSTR(56721, "progs/lavaball.mdl"));
	// setsize(fireball, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, fireball, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(fireball, self.origin);
	QBUILTIN(qb::setorigin, fireball, self->origin);
	// fireball.nextthink = time + 5;
	Ent (fireball).set (&qfields::nextthink, G->time + 5.0f);
	// fireball.think = SUB_Remove;
	Ent (fireball).set (&qfields::think, G->SUB_Remove);
	// fireball.touch = fire_touch;
	Ent (fireball).set (&qfields::touch, G->fire_touch);
	// self.nextthink = time + (random() * 5) + 3;
	t0 = QI(qbi::random() * 5.0f);
	self.set (&qfields::nextthink, (G->time + QF(t0)) + 3.0f);
	// self.think = fire_fly;
	self.set (&qfields::think, G->fire_fly);
	// };
}

// misc.qc:291
void fire_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fire_touch, 3);
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	F(OFS_PARM0) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(185642, 2, qct::VR_Proj_Begin);
	// T_Damage(other, self, self, 20);
	I(OFS_PARM0) = G->other.ofs ();
	I(OFS_PARM1) = G->self.ofs ();
	I(OFS_PARM2) = G->self.ofs ();
	F(OFS_PARM3) = 20.0f;
	QCPP_CALL(185647, 4, qct::T_Damage);
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(185649, 1, 14); // remove
	// };
}

// misc.qc:301
void barrel_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::barrel_explode, 6);
	// self.takedamage = DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.classname = "explo_box";
	game::self ().set (&qfields::classname, game::Str (QSTR(55113, "explo_box")));
	// VR_Carry_Forget(self); // (blown up in a hand)
	qc::VR_Carry_Forget(G->self.ofs ());
	// self.origin = (self.absmin + self.absmax) * 0.5;
	game::self ().set (&qfields::origin, (E(G->self)->absmin + E(G->self)->absmax) * 0.5f);
	// dprint("explobox: blows up at "); dprint(vtos(self.origin)); dprint("\n");
	QBUILTIN(qb::dprint, QSTR(56725, "explobox: blows up at "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// T_RadiusDamage(self, self, 160, world);
	qc::T_RadiusDamage(G->self.ofs (), G->self.ofs (), 160.0f, G->world.ofs ());
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
}

// misc.qc:331
void VR_Explobox_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Explobox_Impact, 2);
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
		return;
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
		ternary = E(G->other)->classname.id ();
	}
	QBUILTIN(qb::sprintf, QSTR(55140, "hit %s at %.1f m/s"), ternary, xSpeed);
	qc::VR_Prop_Impact(G->self.ofs (), t0, E(G->self)->velocity, QI(F(OFS_RETURN)), G->world.ofs ());
	// };
}

// misc.qc:347
void VR_Explobox_Setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Explobox_Setup, 2);
	const Ent self = game::self ();
	float t0;
	// if(!cvar_hget(cvarh_vr_explobox_physics))
	t0 = qbi::cvar_hget(G->cvarh_vr_explobox_physics);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// self.handtouch = SUB_Null; // nothing to take (VR_Carry_Setup keeps it as carry_use)
	self.set (&qfields::handtouch, G->SUB_Null);
	// VR_Carry_Setup(self);
	qc::VR_Carry_Setup(G->self.ofs ());
	// self.movetype = MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.vr_rigid = 2;
	self.set (&qfields::vr_rigid, 2.0f);
	// self.carry_solid = SOLID_BBOX;
	self.set (&qfields::carry_solid, G->VR_ATT_DAGGER_);
	// self.carry_rigid = 2;
	self.set (&qfields::carry_rigid, 2.0f);
	// self.vr_impact = VR_Explobox_Impact;
	self.set (&qfields::vr_impact, G->VR_Explobox_Impact);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
}

/*QUAKED misc_explobox (0 .5 .8) (0 0 0) (32 32 64)
TESTING THING
*/
// misc.qc:367
void misc_explobox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_explobox, 6);
	const Ent self = game::self ();
	float oldz;
	// self.solid = SOLID_BBOX;
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// precache_model("maps/b_explob.bsp");
	QBUILTIN(qb::precache_model, QSTR(56726, "maps/b_explob.bsp"));
	// setmodel(self, "maps/b_explob.bsp");
	QBUILTIN(qb::setmodel, G->self, QSTR(56726, "maps/b_explob.bsp"));
	// precache_sound("weapons/r_exp3.wav");
	QBUILTIN(qb::precache_sound, QSTR(55486, "weapons/r_exp3.wav"));
	// self.health = 20;
	self.set (&qfields::health, 20.0f);
	// self.th_die = barrel_explode;
	self.set (&qfields::th_die, G->barrel_explode);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.vr_blocksight = 1; // VR: monsters don't see through it (vr_crate_sight, vr_crates.qc)
	self.set (&qfields::vr_blocksight, 1.0f);
	// self.origin_z = self.origin_z + 2;
	QSETF(G->self, fld::origin_z, 185765, self->origin.z + 2.0f);
	// oldz = self.origin_z;
	oldz = self->origin.z;
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// if(oldz - self.origin_z > 250)
	if ((oldz - self->origin.z) > 250.0f)
	{
		// dprint("explobox fell out of level at ");
		QBUILTIN(qb::dprint, QSTR(56727, "explobox fell out of level at "));
		// dprint(vtos(self.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, self->origin));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// VR_Explobox_Setup();
	qc::VR_Explobox_Setup();
	// };
}

/*QUAKED misc_explobox2 (0 .5 .8) (0 0 0) (32 32 64)
Smaller exploding box, REGISTERED ONLY
*/
// misc.qc:402
void misc_explobox2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_explobox2, 6);
	const Ent self = game::self ();
	float oldz;
	// self.solid = SOLID_BBOX;
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// precache_model2("maps/b_exbox2.bsp");
	QBUILTIN(qb::precache_model2, QSTR(56728, "maps/b_exbox2.bsp"));
	// setmodel(self, "maps/b_exbox2.bsp");
	QBUILTIN(qb::setmodel, G->self, QSTR(56728, "maps/b_exbox2.bsp"));
	// precache_sound("weapons/r_exp3.wav");
	QBUILTIN(qb::precache_sound, QSTR(55486, "weapons/r_exp3.wav"));
	// self.health = 20;
	self.set (&qfields::health, 20.0f);
	// self.th_die = barrel_explode;
	self.set (&qfields::th_die, G->barrel_explode);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.vr_blocksight = 1; // VR: monsters don't see through it (vr_crate_sight, vr_crates.qc)
	self.set (&qfields::vr_blocksight, 1.0f);
	// self.origin_z = self.origin_z + 2;
	QSETF(G->self, fld::origin_z, 185807, self->origin.z + 2.0f);
	// oldz = self.origin_z;
	oldz = self->origin.z;
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// if(oldz - self.origin_z > 250)
	if ((oldz - self->origin.z) > 250.0f)
	{
		// dprint("explobox fell out of level at ");
		QBUILTIN(qb::dprint, QSTR(56727, "explobox fell out of level at "));
		// dprint(vtos(self.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, self->origin));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// VR_Explobox_Setup();
	qc::VR_Explobox_Setup();
	// };
}

// misc.qc:433
void spikeshooter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spikeshooter_use, 2);
	const Ent self = game::self ();
	float kind, t0, t1;
	int newmis, lavaball;
	// float kind = spikeshooter_kind(self); // (the same choice its spawn precached for: misc.qc's fallbacks)
	kind = qc::spikeshooter_kind(G->self.ofs ());
	// if(mapname == "e2m3" || // VR: There is a bug in e2m3 where spikeshooters
	// mapname == "r1m7" || // VR: There is a bug in r1m7 where spikeshooters
	t1 = QCPP_SEQ(G->mapname, QSTR(56730, "r1m7"));
	t0 = QCPP_SEQ(G->mapname, QSTR(56729, "e2m3")) || t1;
	if (!QI(t0))
	{
		// (self.spawnflags & SPAWNFLAG_SUPERSPIKE) ||
		t1 = (float)((int)self->spawnflags & (int)G->TRUE_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// !(self.spawnflags))
		t1 = !self->spawnflags;
	}
	if (t0 || t1)
	{
		// sound(self, CHAN_VOICE, "weapons/spike2.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
		// newmis = launch_spike (self.origin, self.movedir);
		newmis = qc::launch_spike(self->origin, self->movedir);
		// newmis.velocity = self.movedir * 500;
		Ent (newmis).set (&qfields::velocity, self->movedir * 500.0f);
		// if(self.spawnflags & SPAWNFLAG_SUPERSPIKE)
		if (!((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)) goto s186018;
		// newmis.touch = superspike_touch;
		Ent (newmis).set (&qfields::touch, G->superspike_touch);
		// };
		return;
	}
	// else if(kind == 1)
	if (kind == 1.0f)
	{
		// if(!(self.spawnflags & SPAWNFLAG_SILENT))
		if (!QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
		{
			// sound(self, CHAN_VOICE, "enforcer/enfire.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55589, "enforcer/enfire.wav"), 1.0f, G->TRUE_);
		}
		// newmis = LaunchLaser (self.origin, self.movedir);
		newmis = qc::LaunchLaser(self->origin, self->movedir);
		// newmis.spawnflags = self.spawnflags;
		Ent (newmis).set (&qfields::spawnflags, self->spawnflags);
		// };
		return;
	}
	// else if(kind == 2)
	if (kind == 2.0f)
	{
		// newmis = launch_fireball (self.origin, self.movedir);
		newmis = qc::launch_fireball(self->origin, self->movedir);
		// };
		return;
	}
	// else if(kind == 3)
	if (kind == 3.0f)
	{
		// if(!(self.spawnflags & SPAWNFLAG_SILENT))
		if (!QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
		{
			// sound(self, CHAN_VOICE, "misc/spike.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56732, "misc/spike.wav"), 1.0f, G->TRUE_);
		}
		// lavaball = spawn();
		lavaball = QBUILTINI(qb::spawn);
		// lavaball.movetype = MOVETYPE_FLYMISSILE;
		Ent (lavaball).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// lavaball.solid = SOLID_BBOX;
		Ent (lavaball).set (&qfields::solid, G->VR_ATT_DAGGER_);
		// lavaball.classname = "lavaball";
		Ent (lavaball).set (&qfields::classname, game::Str (QSTR(56733, "lavaball")));
		// lavaball.velocity = self.movedir * 300;
		Ent (lavaball).set (&qfields::velocity, self->movedir * 300.0f);
		// lavaball.angles = vectoangles(lavaball.velocity);
		QBUILTIN(qb::vectoangles, E(lavaball)->velocity);
		Ent (lavaball).set (&qfields::angles, QV(OFS_RETURN));
		// lavaball.owner = self;
		Ent (lavaball).set (&qfields::owner, G->self);
		// lavaball.touch = T_MissileTouch;
		Ent (lavaball).set (&qfields::touch, G->T_MissileTouch);
		// setmodel(lavaball, VR_ModelOr("progs/lavarock.mdl", "progs/lavaball.mdl"));
		I(OFS_RETURN) = qc::VR_ModelOr(QSTR(53451, "progs/lavarock.mdl"), QSTR(56721, "progs/lavaball.mdl"));
		QBUILTIN(qb::setmodel, lavaball, F(OFS_RETURN));
		// setsize(lavaball, '-4 -4 -4', '4 4 4');
		QBUILTIN(qb::setsize, lavaball, glm::vec3(-4.0f, -4.0f, -4.0f), glm::vec3(4.0f, 4.0f, 4.0f));
		// setorigin(lavaball, self.origin);
		QBUILTIN(qb::setorigin, lavaball, self->origin);
		// lavaball.avelocity = '0 0 400';
		Ent (lavaball).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 400.0f));
		// lavaball.nextthink = time + 5;
		Ent (lavaball).set (&qfields::nextthink, G->time + 5.0f);
		// lavaball.think = SUB_Remove;
		Ent (lavaball).set (&qfields::think, G->SUB_Remove);
		// };
		return;
	}
	// else if(kind == 4)
	if (kind == 4.0f)
	{
		// if(!(self.spawnflags & SPAWNFLAG_SILENT))
		if (!QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
		{
			// sound(self, CHAN_VOICE, "weapons/sgun1.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56737, "weapons/sgun1.wav"), 1.0f, G->TRUE_);
		}
		// newmis = VR_LaunchRocket(self, self.origin + self.movedir*8, self.movedir);
		newmis = qc::VR_LaunchRocket(G->self.ofs (), self->origin + (self->movedir * 8.0f), self->movedir);
		// };
		return;
	}
	// else if(kind == 5)
	if (kind == 5.0f)
	{
		// sound(self, CHAN_VOICE, "weapons/spike2.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
		// newmis = launch_lava_spike (self.origin, self.movedir);
		newmis = qc::launch_lava_spike(self->origin, self->movedir);
		// newmis.velocity = self.movedir * 500;
		Ent (newmis).set (&qfields::velocity, self->movedir * 500.0f);
		// if(self.spawnflags & SPAWNFLAG_SUPERLAVA)
		if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			// newmis.touch = superlavaspike_touch;
			Ent (newmis).set (&qfields::touch, G->superlavaspike_touch);
			// else if((self.spawnflags & SPAWNFLAG_LAVASKILL) && (skill > 1))
			goto s186018;
		}
		t0 = (float)((int)self->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
		if (!(t0 && (G->skill > 1.0f))) goto s186018;
		// newmis.touch = superlavaspike_touch;
		Ent (newmis).set (&qfields::touch, G->superlavaspike_touch);
		// };
		return;
	}
	// if(!(self.spawnflags & SPAWNFLAG_SILENT))
	if (!QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// sound(self, CHAN_VOICE, "weapons/spike2.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
	}
	// newmis = launch_spike (self.origin, self.movedir);
	newmis = qc::launch_spike(self->origin, self->movedir);
	// newmis.velocity = self.movedir * 500;
	Ent (newmis).set (&qfields::velocity, self->movedir * 500.0f);
	// if(self.spawnflags & SPAWNFLAG_SUPERSPIKE)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// newmis.touch = superspike_touch;
		Ent (newmis).set (&qfields::touch, G->superspike_touch);
	}
	// };
s186018:
}

// misc.qc:513
void shooter_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shooter_think, 3);
	const Ent self = game::self ();
	// if(self.state)
	if (self->state != 0.0f)
	{
		// spikeshooter_use();
		qc::spikeshooter_use();
	}
	// self.nextthink = time + self.wait;
	self.set (&qfields::nextthink, G->time + self->wait);
	// };
}

// misc.qc:535
float spikeshooter_kind (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spikeshooter_kind, 4);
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
		return 0.0f;
	}
	// if(e.spawnflags & SPAWNFLAG_LASER)
	if ((float)((int)E(e)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return 1;
		return 1.0f;
	}
	// if((e.spawnflags & SPAWNFLAG_FIREBALL) && vr_have_fireball)
	t0 = (float)((int)E(e)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	if (t0 && G->vr_have_fireball)
	{
		// return 2;
		return 2.0f;
	}
	// if(e.spawnflags & SPAWNFLAG_LAVABALL)
	if ((float)((int)E(e)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// return 3;
		return 3.0f;
	}
	// if(e.spawnflags & SPAWNFLAG_ROCKET)
	if ((float)((int)E(e)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return 4;
		return 4.0f;
	}
	// if(e.spawnflags & (SPAWNFLAG_SUPERLAVA | SPAWNFLAG_LAVASKILL | SPAWNFLAG_LAVASPIKE))
	if ((float)((int)E(e)->spawnflags & (int)224.0f) != 0.0f)
	{
		// return vr_have_lava ? 5 : 0;
		if (G->vr_have_lava != 0.0f)
		{
			ternary = 5.0f;
			return ternary;
		}
		ternary = 0.0f;
		return ternary;
	}
	// return 0;
	return 0.0f;
}

/*QUAKED trap_spikeshooter (0 .5 .8) (-8 -8 -8) (8 8 8) superspike laser lava superlava skilllava fireball
When triggered, fires a spike in the direction set in QuakeEd.
Laser, Lava and SuperLava are only for REGISTERED.
*/
// misc.qc:552
void trap_spikeshooter ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_spikeshooter, 2);
	const Ent self = game::self ();
	float kind;
	// kind = spikeshooter_kind(self);
	kind = qc::spikeshooter_kind(G->self.ofs ());
	// SetMovedir();
	qc::SetMovedir();
	// self.use = spikeshooter_use;
	self.set (&qfields::use, G->spikeshooter_use);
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
		return;
	}
	// else if(kind == 2)
	if (kind == 2.0f)
	{
		// precache_model("progs/fireball.mdl");
		QBUILTIN(qb::precache_model, QSTR(53450, "progs/fireball.mdl"));
		// }
		return;
	}
	// else if(kind == 3)
	if (kind == 3.0f)
	{
		// precache_model(VR_ModelOr("progs/lavarock.mdl", "progs/lavaball.mdl"));
		QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(53451, "progs/lavarock.mdl"), QSTR(56721, "progs/lavaball.mdl"))));
		// precache_sound2("misc/spike.wav");
		QBUILTIN(qb::precache_sound2, QSTR(56732, "misc/spike.wav"));
		// }
		return;
	}
	// else if(kind == 4)
	if (kind == 4.0f)
	{
		// precache_model("progs/missile.mdl");
		QBUILTIN(qb::precache_model, QSTR(56739, "progs/missile.mdl"));
		// precache_sound("weapons/sgun1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56737, "weapons/sgun1.wav"));
		// }
		return;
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
		return;
	}
	// precache_sound("weapons/spike2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56731, "weapons/spike2.wav"));
	// }
}

/*QUAKED trap_shooter (0 .5 .8) (-8 -8 -8) (8 8 8) superspike laser lavaball rocket silent
Continuously fires spikes.
"wait" time between spike (1.0 default)
"nextthink" delay before firing first spike, so multiple shooters can be stagered.
*/
// misc.qc:600
void trap_shooter ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_shooter, 1);
	const Ent self = game::self ();
	float t0;
	// trap_spikeshooter();
	qc::trap_spikeshooter();
	// if(self.wait == 0)
	if (self->wait == 0.0f)
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// self.state = 1;
	self.set (&qfields::state, 1.0f);
	// self.nextthink = self.nextthink + self.wait + self.ltime;
	t0 = self->nextthink + self->wait;
	t0 = t0 + self->ltime;
	self.set (&qfields::nextthink, t0);
	// self.think = shooter_think;
	self.set (&qfields::think, G->shooter_think);
	// };
}

// misc.qc:614
void trap_shooter_use ()
{
	const FnFrame frame (fnum::trap_shooter_use, 5);
	const Ent self = game::self ();
	// self.state = 1 - self.state;
	self.set (&qfields::state, 1.0f - self->state);
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::trap_switched_shooter, 1);
	const Ent self = game::self ();
	float t0;
	// trap_spikeshooter();
	qc::trap_spikeshooter();
	// if(self.wait == 0)
	if (self->wait == 0.0f)
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// self.nextthink = self.nextthink + self.wait + self.ltime;
	t0 = self->nextthink + self->wait;
	t0 = t0 + self->ltime;
	self.set (&qfields::nextthink, t0);
	// self.think = shooter_think;
	self.set (&qfields::think, G->shooter_think);
	// self.use = trap_shooter_use;
	self.set (&qfields::use, G->trap_shooter_use);
	// };
}

/*QUAKED air_bubbles (0 .5 .8) (-8 -8 -8) (8 8 8)

testing air bubbles
*/
// misc.qc:651
void air_bubbles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::air_bubbles, 2);
	const Ent self = game::self ();
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove (self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model("progs/s_bubble.spr");
	QBUILTIN(qb::precache_model, QSTR(56742, "progs/s_bubble.spr"));
	// if(!self.speed) self.speed = 15;
	if (!QI(self->speed))
	{
		self.set (&qfields::speed, 15.0f);
	}
	// if(!self.count) self.count = 20;
	if (!QI(self->count))
	{
		self.set (&qfields::count, 20.0f);
	}
	// self.count = ceil(self.count);
	F(OFS_RETURN) = qbi::ceil(self->count);
	self.set (&qfields::count, F(OFS_RETURN));
	// if(!self.waitmin) self.waitmin = 1;
	if (!QI(self->waitmin))
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	// self.use = air_bubbles_use;
	self.set (&qfields::use, G->air_bubbles_use);
	// self.think = make_bubbles;
	self.set (&qfields::think, G->make_bubbles);
	// self.state = self.state & 1;
	self.set (&qfields::state, (float)((int)self->state & (int)1.0f));
	// if(self.targetname == "" || self.state){
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")) || self->state)
	{
		// self.nextthink = time + 1;
		self.set (&qfields::nextthink, G->time + 1.0f);
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
	}
	// };
}

// misc.qc:681
void make_bubbles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::make_bubbles, 1);
	const Ent self = game::self ();
	int bubble, t0;
	// bubble = spawn();
	bubble = QBUILTINI(qb::spawn);
	// bubble.owner = self;
	Ent (bubble).set (&qfields::owner, G->self);
	// setmodel(bubble, "progs/s_bubble.spr");
	QBUILTIN(qb::setmodel, bubble, QSTR(56742, "progs/s_bubble.spr"));
	// setorigin(bubble, self.origin);
	QBUILTIN(qb::setorigin, bubble, self->origin);
	// bubble.movetype = MOVETYPE_NOCLIP;
	Ent (bubble).set (&qfields::movetype, G->FL_CLIENT_);
	// bubble.solid = SOLID_NOT;
	Ent (bubble).set (&qfields::solid, 0.0f);
	// bubble.velocity = '0 0 0';
	Ent (bubble).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// bubble.velocity_z = self.speed;
	QSETF(bubble, fld::velocity_z, 186224, self->speed);
	// bubble.nextthink = time +  0.5 * random();
	t0 = QI(0.5f * qbi::random());
	Ent (bubble).set (&qfields::nextthink, G->time + QF(t0));
	// bubble.think = bubble_bob;
	Ent (bubble).set (&qfields::think, G->bubble_bob);
	// bubble.touch = bubble_remove;
	Ent (bubble).set (&qfields::touch, G->bubble_remove);
	// bubble.classname = "bubble";
	Ent (bubble).set (&qfields::classname, game::Str (QSTR(56743, "bubble")));
	// bubble.frame = 0;
	Ent (bubble).set (&qfields::frame, 0.0f);
	// bubble.cnt = 0;
	Ent (bubble).set (&qfields::cnt, 0.0f);
	// setsize(bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// self.nextthink = time + self.owner.waitmin + random();
	t0 = QI(G->time + E(self->owner)->waitmin);
	t0 = QI(QF(t0) + qbi::random());
	self.set (&qfields::nextthink, QF(t0));
	// self.think = make_bubbles;
	self.set (&qfields::think, G->make_bubbles);
	// };
}

// misc.qc:713
void bubble_split ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bubble_split, 1);
	const Ent self = game::self ();
	int bubble, t0;
	// bubble = spawn();
	bubble = QBUILTINI(qb::spawn);
	// bubble.owner = self.owner;
	Ent (bubble).set (&qfields::owner, self->owner);
	// setmodel(bubble, "progs/s_bubble.spr");
	QBUILTIN(qb::setmodel, bubble, QSTR(56742, "progs/s_bubble.spr"));
	// setorigin(bubble, self.origin);
	QBUILTIN(qb::setorigin, bubble, self->origin);
	// bubble.movetype = MOVETYPE_NOCLIP;
	Ent (bubble).set (&qfields::movetype, G->FL_CLIENT_);
	// bubble.solid = SOLID_NOT;
	Ent (bubble).set (&qfields::solid, 0.0f);
	// bubble.velocity = self.velocity;
	Ent (bubble).set (&qfields::velocity, self->velocity);
	// bubble.velocity_z = bubble.velocity_z * 0.9;
	QSETF(bubble, fld::velocity_z, 186275, E(bubble)->velocity.z * 0.899999976f);
	// bubble.alpha = self.alpha;
	Ent (bubble).set (&qfields::alpha, self->alpha);
	// bubble.nextthink = time + 0.5 * random();
	t0 = QI(0.5f * qbi::random());
	Ent (bubble).set (&qfields::nextthink, G->time + QF(t0));
	// bubble.think = bubble_bob;
	Ent (bubble).set (&qfields::think, G->bubble_bob);
	// bubble.touch = bubble_remove;
	Ent (bubble).set (&qfields::touch, G->bubble_remove);
	// bubble.classname = "bubble";
	Ent (bubble).set (&qfields::classname, game::Str (QSTR(56743, "bubble")));
	// bubble.frame = 1;
	Ent (bubble).set (&qfields::frame, 1.0f);
	// self.frame = 1;
	self.set (&qfields::frame, 1.0f);
	// self.cnt = bubble.cnt = self.owner.count * 0.5;
	t0 = QI(E(self->owner)->count * 0.5f);
	Ent (bubble).set (&qfields::cnt, QF(t0));
	self.set (&qfields::cnt, QF(t0));
	// setsize(bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// bubble_bob();
	qc::bubble_bob();
	// };
}

// misc.qc:747
void bubble_remove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bubble_remove, 4);
	const Ent self = game::self ();
	// if(other.classname == self.classname)
	if (QCPP_SEQ(E(G->other)->classname, self->classname))
	{
		// return;
		return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// misc.qc:757
void bubble_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bubble_bob, 2);
	const Ent self = game::self ();
	float rnd1, rnd2, rnd3, maxz, minz, t0;
	int t1;
	// rnd1 = pointcontents(self.origin);
	rnd1 = QBUILTINF(qb::pointcontents, self->origin);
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
		if (self->cnt < 16.0f)
		{
			// self.cnt = 16;
			self.set (&qfields::cnt, 16.0f);
		}
		// self.cnt = self.cnt + 1;
	}
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if(self.cnt == ceil(self.count * 0.2)) // HONEY
	t0 = self->cnt;
	t0 = t0 == qbi::ceil(self->count * 0.200000003f);
	if (QI(t0))
	{
		// bubble_split();
		qc::bubble_split();
	}
	// if(self.cnt >= self.owner.count) { // HONEY
	if (self->cnt >= E(self->owner)->count)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// rnd1 = self.velocity_x + (-10 + (random() * 20));
	t0 = self->velocity.x;
	t1 = QI(qbi::random() * 20.0f);
	rnd1 = t0 + (-10.0f + QF(t1));
	// rnd2 = self.velocity_y + (-10 + (random() * 20));
	t0 = self->velocity.y;
	t1 = QI(qbi::random() * 20.0f);
	rnd2 = t0 + (-10.0f + QF(t1));
	// rnd3 = self.velocity_z + 10 + random() * 10;
	t0 = self->velocity.z + 10.0f;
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
	if (E(self->owner)->speed != 0.0f)
	{
		// maxz = self.owner.speed + 15;
		maxz = E(self->owner)->speed + 15.0f;
		// minz = self.owner.speed - 5;
		minz = E(self->owner)->speed - 5.0f;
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
	self.set (&qfields::nextthink, G->time + t0);
	// self.think = bubble_bob;
	self.set (&qfields::think, G->bubble_bob);
	// };
}

/*QUAKED viewthing (0 .5 .8) (-8 -8 -8) (8 8 8)

Just for the debugging level.  Don't use
*/
// misc.qc:829
void viewthing ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::viewthing, 6);
	const Ent self = game::self ();
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// precache_model("progs/player.mdl");
	QBUILTIN(qb::precache_model, QSTR(55482, "progs/player.mdl"));
	// setmodel(self, "progs/player.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55482, "progs/player.mdl"));
	// };
}

// misc.qc:846
void func_wall_use ()
{
	const FnFrame frame (fnum::func_wall_use, 5);
	const Ent self = game::self ();
	// self.frame = 1 - self.frame;
	self.set (&qfields::frame, 1.0f - self->frame);
	// };
}

/*QUAKED func_wall (0 .5 .8) ?
This is just a solid wall if not inhibitted
*/
// misc.qc:854
void func_wall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_wall, 9);
	const Ent self = game::self ();
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = func_wall_use;
	self.set (&qfields::use, G->func_wall_use);
	// VR_PrecacheOwnModel(); // VR: an external brush model (vrfiringrange's second row of monster buttons)
	qc::VR_PrecacheOwnModel();
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// };
}

/*QUAKED func_illusionary (0 .5 .8) ?
A simple entity that looks solid but lets you walk through it.
*/
// misc.qc:869
void func_illusionary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_illusionary, 9);
	const Ent self = game::self ();
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
}

/*QUAKED func_episodegate (0 .5 .8) ? E1 E2 E3 E4
This bmodel will appear if the episode has allready been completed, so players can't reenter it.
*/
// misc.qc:882
void func_episodegate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_episodegate, 3);
	const Ent self = game::self ();
	// if(!(serverflags & self.spawnflags))
	if (!QI((float)((int)G->serverflags & (int)self->spawnflags)))
	{
		// return;            // can still enter episode
		return;
	}
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = func_wall_use;
	self.set (&qfields::use, G->func_wall_use);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// };
}

/*QUAKED func_bossgate (0 .5 .8) ?
This bmodel appears unless players have all of the episode sigils.
*/
// misc.qc:898
void func_bossgate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_bossgate, 3);
	const Ent self = game::self ();
	// if((serverflags & 15) == 15)
	if ((float)((int)G->serverflags & (int)15.0f) == 15.0f)
	{
		// return;        // all episodes completed
		return;
	}
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = func_wall_use;
	self.set (&qfields::use, G->func_wall_use);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// };
}

/*QUAKED ambient_suck_wind (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:912
void ambient_suck_wind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_suck_wind, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/suck1.wav");
	I(OFS_PARM0) = QSTR(56744, "ambience/suck1.wav");
	QCPP_BUILTIN(186482, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/suck1.wav", 1, ATTN_IDLE);
	QSETV(OFS_PARM0, self->origin);
	I(OFS_PARM1) = QSTR(56744, "ambience/suck1.wav");
	F(OFS_PARM2) = 1.0f;
	F(OFS_PARM3) = G->VR_ATT_DAGGER_;
	QCPP_BUILTIN(186487, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186488, 0, qct::SUB_Remove);
	// };
}

/*QUAKED ambient_drone (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:921
void ambient_drone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_drone, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/drone6.wav");
	I(OFS_PARM0) = QSTR(56745, "ambience/drone6.wav");
	QCPP_BUILTIN(186491, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/drone6.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, self->origin);
	I(OFS_PARM1) = QSTR(56745, "ambience/drone6.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186496, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186497, 0, qct::SUB_Remove);
	// };
}

/*QUAKED ambient_flouro_buzz (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:930
void ambient_flouro_buzz ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_flouro_buzz, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/buzz1.wav");
	I(OFS_PARM0) = QSTR(56717, "ambience/buzz1.wav");
	QCPP_BUILTIN(186500, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/buzz1.wav", 1, ATTN_STATIC);
	QSETV(OFS_PARM0, self->origin);
	I(OFS_PARM1) = QSTR(56717, "ambience/buzz1.wav");
	F(OFS_PARM2) = 1.0f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186505, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186506, 0, qct::SUB_Remove);
	// };
}

/*QUAKED ambient_drip (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:938
void ambient_drip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_drip, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/drip1.wav");
	I(OFS_PARM0) = QSTR(56746, "ambience/drip1.wav");
	QCPP_BUILTIN(186509, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/drip1.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, self->origin);
	I(OFS_PARM1) = QSTR(56746, "ambience/drip1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186514, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186515, 0, qct::SUB_Remove);
	// };
}

/*QUAKED ambient_comp_hum (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:946
void ambient_comp_hum ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_comp_hum, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/comp1.wav");
	I(OFS_PARM0) = QSTR(56747, "ambience/comp1.wav");
	QCPP_BUILTIN(186518, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/comp1.wav", 1, ATTN_STATIC);
	QSETV(OFS_PARM0, self->origin);
	I(OFS_PARM1) = QSTR(56747, "ambience/comp1.wav");
	F(OFS_PARM2) = 1.0f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186523, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186524, 0, qct::SUB_Remove);
	// };
}

/*QUAKED ambient_thunder (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:954
void ambient_thunder ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_thunder, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/thunder1.wav");
	I(OFS_PARM0) = QSTR(56748, "ambience/thunder1.wav");
	QCPP_BUILTIN(186527, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/thunder1.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, self->origin);
	I(OFS_PARM1) = QSTR(56748, "ambience/thunder1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186532, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186533, 0, qct::SUB_Remove);
	// };
}

/*QUAKED ambient_light_buzz (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:962
void ambient_light_buzz ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_light_buzz, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/fl_hum1.wav");
	I(OFS_PARM0) = QSTR(56716, "ambience/fl_hum1.wav");
	QCPP_BUILTIN(186536, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/fl_hum1.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, self->origin);
	I(OFS_PARM1) = QSTR(56716, "ambience/fl_hum1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186541, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186542, 0, qct::SUB_Remove);
	// };
}

/*QUAKED ambient_swamp1 (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:970
void ambient_swamp1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_swamp1, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/swamp1.wav");
	I(OFS_PARM0) = QSTR(56749, "ambience/swamp1.wav");
	QCPP_BUILTIN(186545, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/swamp1.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, self->origin);
	I(OFS_PARM1) = QSTR(56749, "ambience/swamp1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186550, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186551, 0, qct::SUB_Remove);
	// };
}

/*QUAKED ambient_swamp2 (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:978
void ambient_swamp2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_swamp2, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/swamp2.wav");
	I(OFS_PARM0) = QSTR(56750, "ambience/swamp2.wav");
	QCPP_BUILTIN(186554, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/swamp2.wav", 0.5, ATTN_STATIC);
	QSETV(OFS_PARM0, self->origin);
	I(OFS_PARM1) = QSTR(56750, "ambience/swamp2.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(186559, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(186560, 0, qct::SUB_Remove);
	// };
}

// misc.qc:989
void noise_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::noise_think, 9);
	const Ent self = game::self ();
	// self.nextthink = time + 0.5;
	self.set (&qfields::nextthink, G->time + 0.5f);
	// sound(self, 1, "enforcer/enfire.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), 1.0f, QSTR(55589, "enforcer/enfire.wav"), 1.0f, G->TRUE_);
	// sound(self, 2, "enforcer/enfstop.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), 2.0f, QSTR(55590, "enforcer/enfstop.wav"), 1.0f, G->TRUE_);
	// sound(self, 3, "enforcer/sight1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), 3.0f, QSTR(53647, "enforcer/sight1.wav"), 1.0f, G->TRUE_);
	// sound(self, 4, "enforcer/sight2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), 4.0f, QSTR(53648, "enforcer/sight2.wav"), 1.0f, G->TRUE_);
	// sound(self, 5, "enforcer/sight3.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), 5.0f, QSTR(53649, "enforcer/sight3.wav"), 1.0f, G->TRUE_);
	// sound(self, 6, "enforcer/sight4.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), 6.0f, QSTR(53650, "enforcer/sight4.wav"), 1.0f, G->TRUE_);
	// sound(self, 7, "enforcer/pain1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), 7.0f, QSTR(55592, "enforcer/pain1.wav"), 1.0f, G->TRUE_);
	// };
}

/*QUAKED misc_noisemaker (1 0.5 0) (-10 -10 -10) (10 10 10)

For optimzation testing, starts a lot of sounds.
*/
// misc.qc:1007
void misc_noisemaker ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_noisemaker, 2);
	const Ent self = game::self ();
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
	self.set (&qfields::nextthink, t0);
	// self.think = noise_think;
	self.set (&qfields::think, G->noise_think);
	// };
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
