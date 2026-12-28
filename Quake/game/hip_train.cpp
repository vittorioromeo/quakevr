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
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int HIP_train_use = 7097;
constexpr int HIP_train_wait = 7098;
constexpr int HIP_train_next = 7099;
constexpr int HIP_func_train_find = 7100;
constexpr int func_train2 = 7101;
constexpr int train_blocked = 2471;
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
	if (self->think != game::Fn (fnum::HIP_func_train_find))
	{
		if (qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// already activated
			return;
		}
	}
	qc::HIP_train_next ();
}

// hip_train.qc:19
void HIP_train_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_train_wait);
	if (self->wait != 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
		if (self->wait != -1.0f)
		{
			self.set (&qfields::nextthink, self->ltime + self->wait);
			self.set (&qfields::wait, 0.0f);
		}
	}
	else
	{
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	}
	self.set (&qfields::think, game::Fn (fnum::HIP_train_next));
}

// hip_train.qc:37
void HIP_train_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_train_next);
	const Ent self = game::self ();
	float current = self->cnt;
	int targ = bi::find (G->world, fld::targetname, self->target).ofs ();
	self.set (&qfields::cnt, E (targ)->speed);
	self.set (&qfields::target, E (targ)->target);
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::hip_train_next_no_next_target);
	}
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::wait, E (targ)->wait);
	if (E (targ)->wait != 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::HIP_train_wait));
	}
	else
	{
		self.set (&qfields::think, game::Fn (fnum::HIP_train_next));
	}
	if (QI (QCPP_SNE (E (self->goalentity)->event, I (616))))
	{
		int t0 = self->target.id ();
		self.set (&qfields::target, E (self->goalentity)->event);
		self.set (&qfields::message, E (self->goalentity)->message);
		qc::SUB_UseTargets ();
		self.set (&qfields::target, game::Str (t0));
		self.set (&qfields::message, G->string_null);
	}
	self.set (&qfields::goalentity, Ent (targ));
	if (current == -1.0f)
	{
		bi::setorigin (G->self, E (targ)->origin - self->mins);
		self.set (&qfields::nextthink, self->ltime + 0.00999999978f);
		return;
	}
	if (current > 0.0f)
	{
		self.set (&qfields::speed, current);
	}
	qc::SUB_CalcMove (self, E (targ)->origin - self->mins, self->speed, self->think);
}

// hip_train.qc:100
void HIP_func_train_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_func_train_find);
	int targ = bi::find (G->world, fld::targetname, self->target).ofs ();
	self.set (&qfields::goalentity, Ent (targ));
	self.set (&qfields::cnt, E (targ)->speed);
	self.set (&qfields::target, E (targ)->target);
	bi::setorigin (self, E (targ)->origin - self->mins);
	if (QCPP_SNOT (self->targetname))
	{
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		self.set (&qfields::think, game::Fn (fnum::HIP_train_next));
	}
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
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::func_train_without_a_target);
	}
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
	}
	if (QCPP_SNOT (self->noise))
	{
		if (self->sounds == 0.0f)
		{
			self.set (&qfields::noise, qstr::misc_null_wav);
		}
		if (self->sounds == 1.0f)
		{
			self.set (&qfields::noise, qstr::plats_train2_wav);
		}
	}
	if (QCPP_SNOT (self->noise1))
	{
		if (self->sounds == 0.0f)
		{
			self.set (&qfields::noise1, qstr::misc_null_wav);
		}
		if (self->sounds == 1.0f)
		{
			self.set (&qfields::noise1, qstr::plats_train1_wav);
		}
	}
	bi::precache_sound (self->noise);
	bi::precache_sound (self->noise1);
	self.set (&qfields::cnt, 1.0f);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::blocked, game::Fn (fnum::train_blocked));
	self.set (&qfields::use, game::Fn (fnum::HIP_train_use));
	self.set (&qfields::classname, qstr::train2);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	bi::setorigin (self, self->origin);
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::HIP_func_train_find));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
