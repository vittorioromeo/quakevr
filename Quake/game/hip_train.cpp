// hip_train.cpp -- the game code of QuakeC's hip_train.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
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
constexpr int nextthink = 46;
constexpr int wait = 511;
constexpr int think = 44;
constexpr int targetname = 91;
constexpr int cnt = 519;
constexpr int target = 90;
constexpr int message = 99;
constexpr int goalentity = 88;
constexpr int speed = 470;
constexpr int dmg = 518;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int blocked = 45;
constexpr int use = 43;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int objerror = 10;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// hip_train.qc:9
void HIP_train_use ()
{
	QCPP_ENTERF(7097, 3);
	// if(self.think != HIP_func_train_find)
	if (E(G->self)->think != G->HIP_func_train_find)
	{
		// if(self.velocity != '0 0 0')
		if (qvne(E(G->self)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// return;        // already activated
			QCPP_LEAVE(); return;
		}
		// HIP_train_next();
	}
	qc::HIP_train_next();
	// };
	QCPP_LEAVE(); return;
}

// hip_train.qc:19
void HIP_train_wait ()
{
	QCPP_ENTERF(7098, 3);
	float t0;
	// if(self.wait)
	if (E(G->self)->wait != 0.0f)
	{
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// if(self.wait != -1)
		if (E(G->self)->wait != -1.0f)
		{
			// self.nextthink = self.ltime + self.wait;
			t0 = E(G->self)->ltime + E(G->self)->wait;
			QSETF(G->self, fld::nextthink, 377986, t0);
			// self.wait = 0;
			QSETF(G->self, fld::wait, 377988, 0.0f);
		}
		// else
		// self.nextthink = self.ltime + 0.1;
	}
	else
	{
		QSETF(G->self, fld::nextthink, 377993, E(G->self)->ltime + 0.100000001f);
		// self.think = HIP_train_next;
	}
	QSETI(G->self, fld::think, 377995, G->HIP_train_next);
	// };
	QCPP_LEAVE(); return;
}

// hip_train.qc:37
void HIP_train_next ()
{
	QCPP_ENTERF(7099, 5);
	float current;
	int targ, t0;
	// current = self.cnt;
	current = E(G->self)->cnt;
	// targ = find(world, targetname, self.target);
	targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// self.cnt = targ.speed;
	QSETF(G->self, fld::cnt, 378005, E(targ)->speed);
	// self.target = targ.target;
	QSETI(G->self, fld::target, 378008, E(targ)->target);
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror ("HIP_train_next: no next target");
		QBUILTIN(qb::objerror, QSTR(62288, "HIP_train_next: no next target"));
	}
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.wait = targ.wait;
	QSETF(G->self, fld::wait, 378022, E(targ)->wait);
	// if(targ.wait)
	if (E(targ)->wait != 0.0f)
	{
		// self.think = HIP_train_wait;
		QSETI(G->self, fld::think, 378027, G->HIP_train_wait);
		// else
		// self.think = HIP_train_next;
	}
	else
	{
		QSETI(G->self, fld::think, 378030, G->HIP_train_next);
		// if(self.goalentity.event != NULLSTR)
	}
	if (QI(QCPP_SNE(E(E(G->self)->goalentity)->event, I(616))))
	{
		// temp = self.target;
		t0 = E(G->self)->target;
		// self.target = self.goalentity.event;
		QSETI(G->self, fld::target, 378039, E(E(G->self)->goalentity)->event);
		// self.message = self.goalentity.message;
		QSETI(G->self, fld::message, 378043, E(E(G->self)->goalentity)->message);
		// SUB_UseTargets();
		qc::SUB_UseTargets();
		// self.target = temp;
		QSETI(G->self, fld::target, 378046, t0);
		// self.message = string_null;
		QSETI(G->self, fld::message, 378048, G->string_null);
	}
	// self.goalentity = targ;
	QSETI(G->self, fld::goalentity, 378050, targ);
	// if(current == -1)
	if (current == -1.0f)
	{
		// setorigin(self, targ.origin - self.mins);
		QBUILTIN(qb::setorigin, G->self, E(targ)->origin - E(G->self)->mins);
		// self.nextthink = self.ltime + 0.01;
		QSETF(G->self, fld::nextthink, 378062, E(G->self)->ltime + 0.00999999978f);
		// };
		QCPP_LEAVE(); return;
	}
	// if(current>0)
	if (current > 0.0f)
	{
		// self.speed = current;
		QSETF(G->self, fld::speed, 378067, current);
	}
	// SUB_CalcMove (targ.origin - self.mins, self.speed, self.think);
	qc::SUB_CalcMove(E(targ)->origin - E(G->self)->mins, E(G->self)->speed, QI(QF(E(G->self)->think)));
	// };
	QCPP_LEAVE(); return;
}

// hip_train.qc:100
void HIP_func_train_find ()
{
	QCPP_ENTERF(7100, 4);
	int targ;
	// targ = find(world, targetname, self.target);
	targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// self.goalentity = targ;
	QSETI(G->self, fld::goalentity, 378082, targ);
	// self.cnt = targ.speed;
	QSETF(G->self, fld::cnt, 378085, E(targ)->speed);
	// self.target = targ.target;
	QSETI(G->self, fld::target, 378088, E(targ)->target);
	// setorigin(self, targ.origin - self.mins);
	QBUILTIN(qb::setorigin, G->self, E(targ)->origin - E(G->self)->mins);
	// if(!self.targetname)
	if (QCPP_SNOT(E(G->self)->targetname))
	{
		// self.nextthink = self.ltime + 0.1;
		QSETF(G->self, fld::nextthink, 378101, E(G->self)->ltime + 0.100000001f);
		// self.think = HIP_train_next;
		QSETI(G->self, fld::think, 378103, G->HIP_train_next);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_train2 (0 .5 .8) ?
This is a modification of the standard func_train entity.
It is functionally equivalent, except that it removes a slight delay that
would occur after each path entry, and it adds a speed variable to the
path_corner entity.

"noise" contains the name of the sound to play when train stops.
"noise1" contains the name of the sound to play when train moves.
Both "noise" and "noise1" defaults depend upon "sounds" variable.

In path_corner, set speed to be the new speed of the train after it reaches
the path change.  If speed is -1, the train will warp directly to the next
path change after the specified wait time.

Also in path_corner, if wait is set to -1, the train will wait until it is
retriggered before moving on to the next goal.

Here is a reiteration of the func_train docs:

Trains are moving platforms that players can ride.
The targets origin specifies the min point of the train at each corner.
The train spawns at the first target it is pointing at.
If the train is the target of a button or trigger, it will not begin moving until activated.
speed    default 100
dmg        default    2
sounds
1) ratchet metal

*/
// hip_train.qc:150
void func_train2 ()
{
	QCPP_ENTERF(7101, 2);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 100;
		QSETF(G->self, fld::speed, 378108, 100.0f);
	}
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror ("func_train without a target");
		QBUILTIN(qb::objerror, QSTR(56766, "func_train without a target"));
	}
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// self.dmg = 2;
		QSETF(G->self, fld::dmg, 378117, 2.0f);
	}
	// if(!self.noise)
	if (QCPP_SNOT(E(G->self)->noise))
	{
		// if(self.sounds == 0)
		if (E(G->self)->sounds == 0.0f)
		{
			// self.noise = ("misc/null.wav");
			QSETI(G->self, fld::noise, 378125, QSTR(54326, "misc/null.wav"));
		}
		// if(self.sounds == 1)
		if (E(G->self)->sounds == 1.0f)
		{
			// self.noise = ("plats/train2.wav");
			QSETI(G->self, fld::noise, 378130, QSTR(56767, "plats/train2.wav"));
		}
		// if(!self.noise1)
	}
	if (QCPP_SNOT(E(G->self)->noise1))
	{
		// if(self.sounds == 0)
		if (E(G->self)->sounds == 0.0f)
		{
			// self.noise1 = ("misc/null.wav");
			QSETI(G->self, fld::noise1, 378138, QSTR(54326, "misc/null.wav"));
		}
		// if(self.sounds == 1)
		if (E(G->self)->sounds == 1.0f)
		{
			// self.noise1 = ("plats/train1.wav");
			QSETI(G->self, fld::noise1, 378143, QSTR(56768, "plats/train1.wav"));
		}
		// precache_sound(self.noise);
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound(self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// self.cnt = 1;
	QSETF(G->self, fld::cnt, 378149, 1.0f);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 378151, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 378153, G->AID_PLASMA_);
	// self.blocked = train_blocked;
	QSETI(G->self, fld::blocked, 378155, G->train_blocked);
	// self.use = HIP_train_use;
	QSETI(G->self, fld::use, 378157, G->HIP_train_use);
	// self.classname = "train2";
	QSETI(G->self, fld::classname, 378159, QSTR(62289, "train2"));
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 378173, E(G->self)->ltime + 0.100000001f);
	// self.think = HIP_func_train_find;
	QSETI(G->self, fld::think, 378175, G->HIP_func_train_find);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void HIP_train_use ()
{
	float *const qg = qcvm->globals;
	qc::HIP_train_use ();
	QCPP_DONEG();
}
void HIP_train_wait ()
{
	float *const qg = qcvm->globals;
	qc::HIP_train_wait ();
	QCPP_DONEG();
}
void HIP_train_next ()
{
	float *const qg = qcvm->globals;
	qc::HIP_train_next ();
	QCPP_DONEG();
}
void HIP_func_train_find ()
{
	float *const qg = qcvm->globals;
	qc::HIP_func_train_find ();
	QCPP_DONEG();
}
void func_train2 ()
{
	float *const qg = qcvm->globals;
	qc::func_train2 ();
	QCPP_DONEG();
}
} // namespace qct
