// plats.cpp -- the game code of QuakeC's plats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int touch = 42;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int enemy = 75;
constexpr int state = 529;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int use = 43;
constexpr int t_length = 500;
constexpr int t_width = 501;
constexpr int sounds = 100;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int mangle = 497;
constexpr int angles = 19;
constexpr int classname = 28;
constexpr int blocked = 45;
constexpr int speed = 470;
constexpr int pos1 = 530;
constexpr int pos1_z = 532;
constexpr int pos2 = 533;
constexpr int pos2_z = 535;
constexpr int attack_finished = 475;
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int wait = 511;
constexpr int dmg = 518;
constexpr int cnt = 519;
constexpr int avelocity = 22;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int objerror = 10;
constexpr int precache_sound = 18;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int find = 17;
constexpr int precache_model2 = 51;
} // namespace qb
} // namespace

namespace qc
{

// plats.qc:4
void plat_spawn_inside_trigger ()
{
	QCPP_ENTERF(2459, 1);
	int trigger;
	glm::vec3 tmin, tmax;
	// trigger = spawn();
	trigger = QBUILTINI(qb::spawn);
	// trigger.touch = plat_center_touch;
	QSETI(trigger, fld::touch, 187163, G->plat_center_touch);
	// trigger.movetype = MOVETYPE_NONE;
	QSETF(trigger, fld::movetype, 187165, 0.0f);
	// trigger.solid = SOLID_TRIGGER;
	QSETF(trigger, fld::solid, 187167, G->TRUE_);
	// trigger.enemy = self;
	QSETI(trigger, fld::enemy, 187169, G->self);
	// tmin = self.mins + '25 25 0';
	tmin = E(G->self)->mins + glm::vec3(25.0f, 25.0f, 0.0f);
	// tmax = self.maxs - '25 25 -8';
	tmax = E(G->self)->maxs - glm::vec3(25.0f, 25.0f, -8.0f);
	// tmin_z = tmax_z - (self.pos1_z - self.pos2_z + 8);
	tmin.z = tmax.z - ((E(G->self)->pos1.z - E(G->self)->pos2.z) + 8.0f);
	// if(self.spawnflags & PLAT_LOW_TRIGGER)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// tmax_z = tmin_z + 8;
		tmax.z = tmin.z + 8.0f;
	}
	// if(self.size_x <= 50)
	if (E(G->self)->size.x <= 50.0f)
	{
		// tmin_x = (self.mins_x + self.maxs_x) / 2;
		tmin.x = (E(G->self)->mins.x + E(G->self)->maxs.x) / 2.0f;
		// tmax_x = tmin_x + 1;
		tmax.x = tmin.x + 1.0f;
	}
	// if(self.size_y <= 50)
	if (E(G->self)->size.y <= 50.0f)
	{
		// tmin_y = (self.mins_y + self.maxs_y) / 2;
		tmin.y = (E(G->self)->mins.y + E(G->self)->maxs.y) / 2.0f;
		// tmax_y = tmin_y + 1;
		tmax.y = tmin.y + 1.0f;
	}
	// setsize(trigger, tmin, tmax);
	QBUILTIN(qb::setsize, trigger, tmin, tmax);
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:38
void plat_hit_top ()
{
	QCPP_ENTERF(2460, 6);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_TOP;
	QSETF(G->self, fld::state, 187212, 0.0f);
	// self.think = plat_go_down;
	QSETI(G->self, fld::think, 187214, G->plat_go_down);
	// self.nextthink = self.ltime + 3;
	QSETF(G->self, fld::nextthink, 187218, E(G->self)->ltime + 3.0f);
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:46
void plat_hit_bottom ()
{
	QCPP_ENTERF(2461, 6);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 187227, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:52
void plat_go_down ()
{
	QCPP_ENTERF(2462, 6);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = STATE_DOWN;
	QSETF(G->self, fld::state, 187236, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, plat_hit_bottom);
	qc::SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->plat_hit_bottom);
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:59
void plat_go_up ()
{
	QCPP_ENTERF(2463, 6);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	QSETF(G->self, fld::state, 187249, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.pos1, self.speed, plat_hit_top);
	qc::SUB_CalcMove(E(G->self)->pos1, E(G->self)->speed, G->plat_hit_top);
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:66
void plat_center_touch ()
{
	QCPP_ENTERF(2464, 3);
	float t1 = F(80732); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53476, "player"))))
	{
		// if(!(other.flags & FL_MONSTER) || !cvar_hget(cvarh_vr_nav) || !cvar_hget(cvarh_vr_nav_plat_monsters))
		t0 = QI(!(float)((int)E(G->other)->flags & (int)G->FL_MONSTER_));
		if (!t0)
		{
			t1 = !qbi::cvar_hget(G->cvarh_vr_nav);
		}
		t0 = QI(QF(t0) || t1);
		if (!t0)
		{
			t1 = !qbi::cvar_hget(G->cvarh_vr_nav_plat_monsters);
		}
		if (QF(t0) || t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(other.health <= 0)
	}
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self = self.enemy;
	G->self = E(G->self)->enemy;
	// if(self.state == STATE_BOTTOM)
	if (E(G->self)->state == G->TRUE_)
	{
		// plat_go_up();
		qc::plat_go_up();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.state == STATE_TOP && other.classname == "player")
	t0 = QI(E(G->self)->state == G->cVR_OffHand);
	if (t0)
	{
		t1 = QCPP_SEQ(E(G->other)->classname, QSTR(53476, "player"));
	}
	if (QF(t0) && t1)
	{
		// self.nextthink = self.ltime + 1;    // delay going down (QVR: a player's stand only: a monster on it rides it down,
		QSETF(G->self, fld::nextthink, 187293, E(G->self)->ltime + 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:88
void VR_NAV_CallLift ()
{
	QCPP_ENTERF(2465, 2);
	// if(!cvar_hget(cvarh_vr_nav) || !cvar_hget(cvarh_vr_nav_plat_monsters))
	if (!qbi::cvar_hget(G->cvarh_vr_nav) || !qbi::cvar_hget(G->cvarh_vr_nav_plat_monsters))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.state == STATE_BOTTOM)
	if (E(G->self)->state == G->TRUE_)
	{
		// plat_go_up();
		qc::plat_go_up();
	}
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:96
void plat_outside_touch ()
{
	QCPP_ENTERF(2466, 3);
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53476, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self = self.enemy;
	G->self = E(G->self)->enemy;
	// if(self.state == STATE_TOP)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// plat_go_down();
		qc::plat_go_down();
	}
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:110
void plat_trigger_use ()
{
	QCPP_ENTERF(2467, 2);
	// if(self.think)
	if (E(G->self)->think)
	{
		// return;        // allready activated
		QCPP_LEAVE(); return;
	}
	// plat_go_down();
	qc::plat_go_down();
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:118
void plat_crush ()
{
	QCPP_ENTERF(2468, 2);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Quake's
	qc::VR_Shaft_Blocked(G->other);
	// T_Damage(other, self, self, 1);
	qc::T_Damage(G->other, G->self, G->self, 1.0f);
	// if(self.state == STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// plat_go_down();
		qc::plat_go_down();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.state == STATE_DOWN)
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// plat_go_up();
		qc::plat_go_up();
		// };
		QCPP_LEAVE(); return;
	}
	// objerror ("plat_crush: bad self.state\n");
	QBUILTIN(qb::objerror, QSTR(56752, "plat_crush: bad self.state\n"));
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:133
void plat_use ()
{
	QCPP_ENTERF(2469, 5);
	// self.use = SUB_Null;
	QSETI(G->self, fld::use, 187350, G->SUB_Null);
	// if(self.state != STATE_UP)
	if (E(G->self)->state != G->VR_ATT_DAGGER_)
	{
		// objerror ("plat_use: not in up state");
		QBUILTIN(qb::objerror, QSTR(56753, "plat_use: not in up state"));
	}
	// plat_go_down();
	qc::plat_go_down();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_plat (0 .5 .8) ? PLAT_LOW_TRIGGER
speed    default 150

Plats are always drawn in the extended position, so they will light correctly.

If the plat is the target of another trigger or button, it will start out disabled in the extended position until it is triggered, when it will lower and become a normal plat.

If the "height" key is set, that will determine the amount the plat moves, instead of being implicitly determined by the model's height.
Set "sounds" to one of the following:
1) base fast
2) chain slow
*/
// plats.qc:155
void func_plat ()
{
	QCPP_ENTERF(2470, 2);
	float t0;
	// if(!self.t_length)
	if (!QI(E(G->self)->t_length))
	{
		// self.t_length = 80;
		QSETF(G->self, fld::t_length, 187361, 80.0f);
	}
	// if(!self.t_width)
	if (!QI(E(G->self)->t_width))
	{
		// self.t_width = 10;
		QSETF(G->self, fld::t_width, 187365, 10.0f);
	}
	// if(self.sounds == 0)
	if (E(G->self)->sounds == 0.0f)
	{
		// self.sounds = 2;
		QSETF(G->self, fld::sounds, 187370, 2.0f);
	}
	// if(self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// precache_sound("plats/plat1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56754, "plats/plat1.wav"));
		// precache_sound("plats/plat2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56755, "plats/plat2.wav"));
		// self.noise = "plats/plat1.wav";
		QSETI(G->self, fld::noise, 187379, QSTR(56754, "plats/plat1.wav"));
		// self.noise1 = "plats/plat2.wav";
		QSETI(G->self, fld::noise1, 187381, QSTR(56755, "plats/plat2.wav"));
	}
	// if(self.sounds == 2)
	if (E(G->self)->sounds == 2.0f)
	{
		// precache_sound("plats/medplat1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56756, "plats/medplat1.wav"));
		// precache_sound("plats/medplat2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56757, "plats/medplat2.wav"));
		// self.noise = "plats/medplat1.wav";
		QSETI(G->self, fld::noise, 187390, QSTR(56756, "plats/medplat1.wav"));
		// self.noise1 = "plats/medplat2.wav";
		QSETI(G->self, fld::noise1, 187392, QSTR(56757, "plats/medplat2.wav"));
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 187395, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 187397, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.classname = "plat";
	QSETI(G->self, fld::classname, 187399, QSTR(56285, "plat"));
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 187401, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 187403, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.blocked = plat_crush;
	QSETI(G->self, fld::blocked, 187415, G->plat_crush);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 150;
		QSETF(G->self, fld::speed, 187419, 150.0f);
	}
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 187422, E(G->self)->origin);
	// if(self.distance)
	if (E(G->self)->distance != 0.0f)
	{
		// self.pos1_z = self.origin_z + self.distance;
		t0 = E(G->self)->origin.z + E(G->self)->distance;
		QSETF(G->self, fld::pos1_z, 187430, t0);
	}
	// self.pos2 = self.origin;
	QSETV3(G->self, fld::pos2, 187433, E(G->self)->origin);
	// if(self.height)
	if (E(G->self)->height != 0.0f)
	{
		// self.pos2_z = self.origin_z - self.height;
		t0 = E(G->self)->origin.z - E(G->self)->height;
		QSETF(G->self, fld::pos2_z, 187441, t0);
		// else
		// self.pos2_z = self.origin_z - self.size_z + 8;
	}
	else
	{
		t0 = (E(G->self)->origin.z - E(G->self)->size.z) + 8.0f;
		QSETF(G->self, fld::pos2_z, 187448, t0);
		// self.use = plat_trigger_use;
	}
	QSETI(G->self, fld::use, 187450, G->plat_trigger_use);
	// plat_spawn_inside_trigger();    // the "start moving" trigger
	qc::plat_spawn_inside_trigger();
	// if(self.targetname != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->targetname, I(616))))
	{
		// self.state = STATE_UP;
		QSETF(G->self, fld::state, 187456, G->VR_ATT_DAGGER_);
		// self.use = plat_use;
		QSETI(G->self, fld::use, 187458, G->plat_use);
		// };
		QCPP_LEAVE(); return;
	}
	// setorigin(self, self.pos2);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 187464, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:231
void train_blocked ()
{
	QCPP_ENTERF(2471, 3);
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.attack_finished = time + 0.5;
	QSETF(G->self, fld::attack_finished, 187472, G->time + 0.5f);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc)
	qc::VR_Shaft_Blocked(G->other);
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other, G->self, G->self, E(G->self)->dmg);
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:239
void train_use ()
{
	QCPP_ENTERF(2472, 3);
	// if(self.think != func_train_find)
	if (E(G->self)->think != G->func_train_find)
	{
		// return;        // already activated
		QCPP_LEAVE(); return;
	}
	// train_next();
	qc::train_next();
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:246
void train_wait ()
{
	QCPP_ENTERF(2473, 3);
	float t0;
	// if(self.wait)
	if (E(G->self)->wait != 0.0f)
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = E(G->self)->ltime + E(G->self)->wait;
		QSETF(G->self, fld::nextthink, 187494, t0);
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// else
		// self.nextthink = self.ltime + 0.1;
	}
	else
	{
		QSETF(G->self, fld::nextthink, 187505, E(G->self)->ltime + 0.100000001f);
		// self.think = train_next;
	}
	QSETI(G->self, fld::think, 187507, G->train_next);
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:259
void train_next ()
{
	QCPP_ENTERF(2474, 4);
	int targ;
	// targ = find(world, targetname, self.target);
	targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// self.target = targ.target;
	QSETI(G->self, fld::target, 187516, E(targ)->target);
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror ("train_next: no next target");
		QBUILTIN(qb::objerror, QSTR(56758, "train_next: no next target"));
	}
	// if(targ.wait)
	if (E(targ)->wait != 0.0f)
	{
		// self.wait = targ.wait;
		QSETF(G->self, fld::wait, 187527, E(targ)->wait);
		// else
		// self.wait = 0;
	}
	else
	{
		QSETF(G->self, fld::wait, 187530, 0.0f);
		// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// SUB_CalcMove (targ.origin - self.mins, self.speed, train_wait);
	qc::SUB_CalcMove(E(targ)->origin - E(G->self)->mins, E(G->self)->speed, G->train_wait);
	// };
	QCPP_LEAVE(); return;
}

// plats.qc:276
void func_train_find ()
{
	QCPP_ENTERF(2475, 4);
	int targ;
	// targ = find(world, targetname, self.target);
	targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// self.target = targ.target;
	QSETI(G->self, fld::target, 187552, E(targ)->target);
	// setorigin(self, targ.origin - self.mins);
	QBUILTIN(qb::setorigin, G->self, E(targ)->origin - E(G->self)->mins);
	// if(!self.targetname)
	if (QCPP_SNOT(E(G->self)->targetname))
	{
		// self.nextthink = self.ltime + 0.1;
		QSETF(G->self, fld::nextthink, 187565, E(G->self)->ltime + 0.100000001f);
		// self.think = train_next;
		QSETI(G->self, fld::think, 187567, G->train_next);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_train (0 .5 .8) ?
Trains are moving platforms that players can ride.
The targets origin specifies the min point of the train at each corner.
The train spawns at the first target it is pointing at.
If the train is the target of a button or trigger, it will not begin moving until activated.
speed    default 100
dmg        default    2
sounds
1) ratchet metal

*/
// plats.qc:301
void func_train ()
{
	QCPP_ENTERF(2476, 2);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 100;
		QSETF(G->self, fld::speed, 187572, 100.0f);
	}
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror ("func_train without a target");
		QBUILTIN(qb::objerror, QSTR(56759, "func_train without a target"));
	}
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// self.dmg = 2;
		QSETF(G->self, fld::dmg, 187581, 2.0f);
	}
	// if(self.sounds == 0)
	if (E(G->self)->sounds == 0.0f)
	{
		// self.noise = ("misc/null.wav");
		QSETI(G->self, fld::noise, 187586, QSTR(54319, "misc/null.wav"));
		// precache_sound("misc/null.wav");
		QBUILTIN(qb::precache_sound, QSTR(54319, "misc/null.wav"));
		// self.noise1 = ("misc/null.wav");
		QSETI(G->self, fld::noise1, 187590, QSTR(54319, "misc/null.wav"));
		// precache_sound("misc/null.wav");
		QBUILTIN(qb::precache_sound, QSTR(54319, "misc/null.wav"));
	}
	// if(self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// self.noise = ("plats/train2.wav");
		QSETI(G->self, fld::noise, 187597, QSTR(56760, "plats/train2.wav"));
		// precache_sound("plats/train2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56760, "plats/train2.wav"));
		// self.noise1 = ("plats/train1.wav");
		QSETI(G->self, fld::noise1, 187601, QSTR(56761, "plats/train1.wav"));
		// precache_sound("plats/train1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56761, "plats/train1.wav"));
	}
	// self.cnt = 1;
	QSETF(G->self, fld::cnt, 187605, 1.0f);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 187607, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 187609, G->AID_PLASMA_);
	// self.blocked = train_blocked;
	QSETI(G->self, fld::blocked, 187611, G->train_blocked);
	// self.use = train_use;
	QSETI(G->self, fld::use, 187613, G->train_use);
	// self.classname = "train";
	QSETI(G->self, fld::classname, 187615, QSTR(56762, "train"));
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 187629, E(G->self)->ltime + 0.100000001f);
	// self.think = func_train_find;
	QSETI(G->self, fld::think, 187631, G->func_train_find);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED misc_teleporttrain (0 .5 .8) (-8 -8 -8) (8 8 8)
This is used for the final bos
*/
// plats.qc:346
void misc_teleporttrain ()
{
	QCPP_ENTERF(2477, 2);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 100;
		QSETF(G->self, fld::speed, 187636, 100.0f);
	}
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror ("func_train without a target");
		QBUILTIN(qb::objerror, QSTR(56759, "func_train without a target"));
	}
	// self.cnt = 1;
	QSETF(G->self, fld::cnt, 187643, 1.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 187645, 0.0f);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 187647, G->AID_PLASMA_);
	// self.blocked = train_blocked;
	QSETI(G->self, fld::blocked, 187649, G->train_blocked);
	// self.use = train_use;
	QSETI(G->self, fld::use, 187651, G->train_use);
	// self.avelocity = '100 200 300';
	QSETV3(G->self, fld::avelocity, 187653, glm::vec3(100.0f, 200.0f, 300.0f));
	// self.noise = ("misc/null.wav");
	QSETI(G->self, fld::noise, 187655, QSTR(54319, "misc/null.wav"));
	// precache_sound("misc/null.wav");
	QBUILTIN(qb::precache_sound, QSTR(54319, "misc/null.wav"));
	// self.noise1 = ("misc/null.wav");
	QSETI(G->self, fld::noise1, 187659, QSTR(54319, "misc/null.wav"));
	// precache_sound("misc/null.wav");
	QBUILTIN(qb::precache_sound, QSTR(54319, "misc/null.wav"));
	// precache_model2("progs/teleport.mdl");
	QBUILTIN(qb::precache_model2, QSTR(56766, "progs/teleport.mdl"));
	// setmodel(self, "progs/teleport.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56766, "progs/teleport.mdl"));
	// setsize(self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 187677, E(G->self)->ltime + 0.100000001f);
	// self.think = func_train_find;
	QSETI(G->self, fld::think, 187679, G->func_train_find);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void plat_spawn_inside_trigger ()
{
	float *const qg = qcvm->globals;
	qc::plat_spawn_inside_trigger ();
	QCPP_DONEG();
}
void plat_hit_top ()
{
	float *const qg = qcvm->globals;
	qc::plat_hit_top ();
	QCPP_DONEG();
}
void plat_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::plat_hit_bottom ();
	QCPP_DONEG();
}
void plat_go_down ()
{
	float *const qg = qcvm->globals;
	qc::plat_go_down ();
	QCPP_DONEG();
}
void plat_go_up ()
{
	float *const qg = qcvm->globals;
	qc::plat_go_up ();
	QCPP_DONEG();
}
void plat_center_touch ()
{
	float *const qg = qcvm->globals;
	qc::plat_center_touch ();
	QCPP_DONEG();
}
void VR_NAV_CallLift ()
{
	float *const qg = qcvm->globals;
	qc::VR_NAV_CallLift ();
	QCPP_DONEG();
}
void plat_outside_touch ()
{
	float *const qg = qcvm->globals;
	qc::plat_outside_touch ();
	QCPP_DONEG();
}
void plat_trigger_use ()
{
	float *const qg = qcvm->globals;
	qc::plat_trigger_use ();
	QCPP_DONEG();
}
void plat_crush ()
{
	float *const qg = qcvm->globals;
	qc::plat_crush ();
	QCPP_DONEG();
}
void plat_use ()
{
	float *const qg = qcvm->globals;
	qc::plat_use ();
	QCPP_DONEG();
}
void func_plat ()
{
	float *const qg = qcvm->globals;
	qc::func_plat ();
	QCPP_DONEG();
}
void train_blocked ()
{
	float *const qg = qcvm->globals;
	qc::train_blocked ();
	QCPP_DONEG();
}
void train_use ()
{
	float *const qg = qcvm->globals;
	qc::train_use ();
	QCPP_DONEG();
}
void train_wait ()
{
	float *const qg = qcvm->globals;
	qc::train_wait ();
	QCPP_DONEG();
}
void train_next ()
{
	float *const qg = qcvm->globals;
	qc::train_next ();
	QCPP_DONEG();
}
void func_train_find ()
{
	float *const qg = qcvm->globals;
	qc::func_train_find ();
	QCPP_DONEG();
}
void func_train ()
{
	float *const qg = qcvm->globals;
	qc::func_train ();
	QCPP_DONEG();
}
void misc_teleporttrain ()
{
	float *const qg = qcvm->globals;
	qc::misc_teleporttrain ();
	QCPP_DONEG();
}
} // namespace qct
