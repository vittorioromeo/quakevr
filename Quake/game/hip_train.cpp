// hip_train.cpp -- the game code of QuakeC's hip_train.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/hip_train.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int HIP_train_use = 7097;
constexpr int HIP_train_wait = 7098;
constexpr int HIP_train_next = 7099;
constexpr int HIP_func_train_find = 7100;
constexpr int func_train2 = 7101;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm func_train_without_a_target {56766}; // "func_train without a target"
constexpr game::StrImm hip_train_next_no_next_target {62288}; // "HIP_train_next: no next target"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm plats_train1_wav {56768}; // "plats/train1.wav"
constexpr game::StrImm plats_train2_wav {56767}; // "plats/train2.wav"
constexpr game::StrImm train2 {62289}; // "train2"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_train.qc:9
void HIP_train_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_train_use);
	const Ent self = game::self ();
	// if(self.think != HIP_func_train_find)
	if (self->think != G->HIP_func_train_find)
	{
		// if(self.velocity != '0 0 0')
		if (qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// return;        // already activated
			return;
		}
		// HIP_train_next();
	}
	qc::HIP_train_next ();
	// };
}

// hip_train.qc:19
void HIP_train_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_train_wait);
	float t0;
	// if(self.wait)
	if (self->wait != 0.0f)
	{
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
		// if(self.wait != -1)
		if (self->wait != -1.0f)
		{
			// self.nextthink = self.ltime + self.wait;
			t0 = self->ltime + self->wait;
			self.set (&qfields::nextthink, t0);
			// self.wait = 0;
			self.set (&qfields::wait, 0.0f);
		}
		// else
		// self.nextthink = self.ltime + 0.1;
	}
	else
	{
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		// self.think = HIP_train_next;
	}
	self.set (&qfields::think, G->HIP_train_next);
	// };
}

// hip_train.qc:37
void HIP_train_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_train_next);
	const Ent self = game::self ();
	float current;
	int targ, t0;
	// current = self.cnt;
	current = self->cnt;
	// targ = find(world, targetname, self.target);
	targ = bi::find (G->world, fld::targetname, self->target).ofs ();
	// self.cnt = targ.speed;
	self.set (&qfields::cnt, E (targ)->speed);
	// self.target = targ.target;
	self.set (&qfields::target, E (targ)->target);
	// if(!self.target)
	if (QCPP_SNOT (self->target))
	{
		// objerror ("HIP_train_next: no next target");
		bi::objerror (qstr::hip_train_next_no_next_target);
	}
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.wait = targ.wait;
	self.set (&qfields::wait, E (targ)->wait);
	// if(targ.wait)
	if (E (targ)->wait != 0.0f)
	{
		// self.think = HIP_train_wait;
		self.set (&qfields::think, G->HIP_train_wait);
		// else
		// self.think = HIP_train_next;
	}
	else
	{
		self.set (&qfields::think, G->HIP_train_next);
		// if(self.goalentity.event != NULLSTR)
	}
	if (QI (QCPP_SNE (E (self->goalentity)->event, I (616))))
	{
		// temp = self.target;
		t0 = self->target.id ();
		// self.target = self.goalentity.event;
		self.set (&qfields::target, E (self->goalentity)->event);
		// self.message = self.goalentity.message;
		self.set (&qfields::message, E (self->goalentity)->message);
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
		// self.target = temp;
		self.set (&qfields::target, game::Str (t0));
		// self.message = string_null;
		self.set (&qfields::message, G->string_null);
	}
	// self.goalentity = targ;
	self.set (&qfields::goalentity, Ent (targ));
	// if(current == -1)
	if (current == -1.0f)
	{
		// setorigin(self, targ.origin - self.mins);
		bi::setorigin (G->self, E (targ)->origin - self->mins);
		// self.nextthink = self.ltime + 0.01;
		self.set (&qfields::nextthink, self->ltime + 0.00999999978f);
		// };
		return;
	}
	// if(current>0)
	if (current > 0.0f)
	{
		// self.speed = current;
		self.set (&qfields::speed, current);
	}
	// SUB_CalcMove (targ.origin - self.mins, self.speed, self.think);
	qc::SUB_CalcMove (self, E (targ)->origin - self->mins, self->speed, self->think);
	// };
}

// hip_train.qc:100
void HIP_func_train_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_func_train_find);
	int targ;
	// targ = find(world, targetname, self.target);
	targ = bi::find (G->world, fld::targetname, self->target).ofs ();
	// self.goalentity = targ;
	self.set (&qfields::goalentity, Ent (targ));
	// self.cnt = targ.speed;
	self.set (&qfields::cnt, E (targ)->speed);
	// self.target = targ.target;
	self.set (&qfields::target, E (targ)->target);
	// setorigin(self, targ.origin - self.mins);
	bi::setorigin (self, E (targ)->origin - self->mins);
	// if(!self.targetname)
	if (QCPP_SNOT (self->targetname))
	{
		// self.nextthink = self.ltime + 0.1;
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		// self.think = HIP_train_next;
		self.set (&qfields::think, G->HIP_train_next);
	}
	// };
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
void func_train2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_train2);
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 100;
		self.set (&qfields::speed, 100.0f);
	}
	// if(!self.target)
	if (QCPP_SNOT (self->target))
	{
		// objerror ("func_train without a target");
		bi::objerror (qstr::func_train_without_a_target);
	}
	// if(!self.dmg)
	if (!QI (self->dmg))
	{
		// self.dmg = 2;
		self.set (&qfields::dmg, 2.0f);
	}
	// if(!self.noise)
	if (QCPP_SNOT (self->noise))
	{
		// if(self.sounds == 0)
		if (self->sounds == 0.0f)
		{
			// self.noise = ("misc/null.wav");
			self.set (&qfields::noise, qstr::misc_null_wav);
		}
		// if(self.sounds == 1)
		if (self->sounds == 1.0f)
		{
			// self.noise = ("plats/train2.wav");
			self.set (&qfields::noise, qstr::plats_train2_wav);
		}
		// if(!self.noise1)
	}
	if (QCPP_SNOT (self->noise1))
	{
		// if(self.sounds == 0)
		if (self->sounds == 0.0f)
		{
			// self.noise1 = ("misc/null.wav");
			self.set (&qfields::noise1, qstr::misc_null_wav);
		}
		// if(self.sounds == 1)
		if (self->sounds == 1.0f)
		{
			// self.noise1 = ("plats/train1.wav");
			self.set (&qfields::noise1, qstr::plats_train1_wav);
		}
		// precache_sound(self.noise);
	}
	bi::precache_sound (self->noise);
	// precache_sound(self.noise1);
	bi::precache_sound (self->noise1);
	// self.cnt = 1;
	self.set (&qfields::cnt, 1.0f);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, qk::SOLID_BSP);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// self.blocked = train_blocked;
	self.set (&qfields::blocked, G->train_blocked);
	// self.use = HIP_train_use;
	self.set (&qfields::use, G->HIP_train_use);
	// self.classname = "train2";
	self.set (&qfields::classname, qstr::train2);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, self.mins , self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// self.think = HIP_func_train_find;
	self.set (&qfields::think, G->HIP_func_train_find);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void HIP_train_use ()
{
	float* const qg = qcvm->globals;
	qc::HIP_train_use ();
	QCPP_DONEG ();
}
void HIP_train_wait ()
{
	float* const qg = qcvm->globals;
	qc::HIP_train_wait (game::self ());
	QCPP_DONEG ();
}
void HIP_train_next ()
{
	float* const qg = qcvm->globals;
	qc::HIP_train_next ();
	QCPP_DONEG ();
}
void HIP_func_train_find ()
{
	float* const qg = qcvm->globals;
	qc::HIP_func_train_find (game::self ());
	QCPP_DONEG ();
}
void func_train2 ()
{
	float* const qg = qcvm->globals;
	qc::func_train2 (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
