// hip_rot.cpp -- the game code of QuakeC's hip_rot.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/hip_rot.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int angles = 19;
constexpr int group = 2782;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int info_rotate = 7054;
constexpr int RotateTargets = 7055;
constexpr int RotateTargetsFinal = 7056;
constexpr int SetTargetOrigin = 7057;
constexpr int LinkRotateTargets = 7058;
constexpr int SetDamageOnTargets = 7059;
constexpr int rotate_entity_think = 7060;
constexpr int rotate_entity_use = 7061;
constexpr int rotate_entity_firstthink = 7062;
constexpr int func_rotate_entity = 7063;
constexpr int path_rotate = 7064;
constexpr int rotate_train_think = 7065;
constexpr int rotate_train_use = 7066;
constexpr int rotate_train_wait = 7067;
constexpr int rotate_train_stop = 7068;
constexpr int rotate_train_next = 7069;
constexpr int rotate_train_find = 7070;
constexpr int rotate_train = 7071;
constexpr int func_rotate_train = 7072;
constexpr int movewall_touch = 7073;
constexpr int movewall_blocked = 7074;
constexpr int movewall_think = 7075;
constexpr int func_movewall = 7076;
constexpr int rotate_object = 7077;
constexpr int rotate_door_think2 = 7078;
constexpr int rotate_door_think = 7079;
constexpr int rotate_door_reversedirection = 7080;
constexpr int rotate_door_group_reversedirection = 7081;
constexpr int rotate_door_use = 7082;
constexpr int func_rotate_door = 7083;
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm doors_airdoor1_wav {56710}; // "doors/airdoor1.wav"
constexpr game::StrImm doors_airdoor2_wav {56711}; // "doors/airdoor2.wav"
constexpr game::StrImm doors_basesec1_wav {56712}; // "doors/basesec1.wav"
constexpr game::StrImm doors_basesec2_wav {56713}; // "doors/basesec2.wav"
constexpr game::StrImm doors_drclos4_wav {55537}; // "doors/drclos4.wav"
constexpr game::StrImm doors_latch2_wav {56708}; // "doors/latch2.wav"
constexpr game::StrImm doors_winch2_wav {56709}; // "doors/winch2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_movewall {62267}; // "func_movewall"
constexpr game::StrImm func_rotate_door {62274}; // "func_rotate_door"
constexpr game::StrImm hipnotic {62108}; // "Hipnotic"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm next_target_is_not_path_rotate {62270}; // "Next target is not path_rotate"
constexpr game::StrImm no_speed_is_defined {54046}; // "No speed is defined!"
constexpr game::StrImm path_rotate {62269}; // "path_rotate"
constexpr game::StrImm plats_train1_wav {56768}; // "plats/train1.wav"
constexpr game::StrImm plats_train2_wav {56767}; // "plats/train2.wav"
constexpr game::StrImm rotate_door_without_target {62282}; // "rotate_door without target."
constexpr game::StrImm rotate_object {62266}; // "rotate_object"
constexpr game::StrImm rotate_train_entities_should_be_changed {
    62272}; // "rotate_train entities should be changed to rotate_object ..."
constexpr game::StrImm rotate_train_next_no_next_target {62271}; // "rotate_train_next: no next target"
constexpr game::StrImm rotate_train_without_a_target {62273}; // "rotate_train without a target"
constexpr game::StrImm sound_doors_airdoor1_wav {62275}; // "sound/doors/airdoor1.wav"
constexpr game::StrImm sound_doors_airdoor2_wav {62276}; // "sound/doors/airdoor2.wav"
constexpr game::StrImm sound_doors_basesec1_wav {62277}; // "sound/doors/basesec1.wav"
constexpr game::StrImm sound_doors_basesec2_wav {62278}; // "sound/doors/basesec2.wav"
constexpr game::StrImm sound_doors_drclos4_wav {62279}; // "sound/doors/drclos4.wav"
constexpr game::StrImm sound_doors_latch2_wav {62280}; // "sound/doors/latch2.wav"
constexpr game::StrImm sound_doors_winch2_wav {62281}; // "sound/doors/winch2.wav"
constexpr game::StrImm trigger_hurt {62268}; // "trigger_hurt"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

/*QUAKED info_rotate (0.4 1.0 0.6) (-8 -8 -8) (8 8 8) 
Used to indicate center of rotation.
*/
/*QUAKED info_rotate (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as the point of rotation for rotatable objects.
*/
// hip_rot.qc:49
void info_rotate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_rotate);
	self.set (&qfields::nextthink, G->time + 2.0f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Remove));
}

// hip_rot.qc:58
void RotateTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RotateTargets);
	glm::vec3 vx, vy, vz, org;
	bi::makevectors (self->angles);
	int ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && ent)
	{
		if (E (ent)->rotate_type == qk::OBJECT_SETORIGIN)
		{
			org = E (ent)->oldorigin;
			vx = G->v_forward * org.x;
			vy = G->v_right * org.y;
			vy = vy * -1.0f;
			vz = G->v_up * org.z;
			Ent (ent).set (&qfields::neworigin, (vx + vy) + vz);
			bi::setorigin (Ent (ent), E (ent)->neworigin + self->origin);
		}
		else if (E (ent)->rotate_type == qk::OBJECT_ROTATE)
		{
			Ent (ent).set (&qfields::angles, self->angles);
			org = E (ent)->oldorigin;
			vx = G->v_forward * org.x;
			vy = G->v_right * org.y;
			vy = vy * -1.0f;
			vz = G->v_up * org.z;
			Ent (ent).set (&qfields::neworigin, (vx + vy) + vz);
			bi::setorigin (Ent (ent), E (ent)->neworigin + self->origin);
		}
		else
		{
			org = E (ent)->oldorigin;
			vx = G->v_forward * org.x;
			vy = G->v_right * org.y;
			vy = vy * -1.0f;
			vz = G->v_up * org.z;
			Ent (ent).set (&qfields::neworigin, (vx + vy) + vz);
			glm::vec3 v0 = self->origin - self->oldorigin;
			Ent (ent).set (&qfields::neworigin, v0 + (E (ent)->neworigin - E (ent)->oldorigin));
			Ent (ent).set (&qfields::velocity, (E (ent)->neworigin - E (ent)->origin) * 25.0f);
		}
		ent = bi::find (Ent (ent), fld::targetname, self->target).ofs ();
	}
}

// hip_rot.qc:107
void RotateTargetsFinal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RotateTargetsFinal);
	int ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && ent)
	{
		Ent (ent).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (E (ent)->rotate_type == qk::OBJECT_ROTATE)
		{
			Ent (ent).set (&qfields::angles, self->angles);
		}
		ent = bi::find (Ent (ent), fld::targetname, self->target).ofs ();
	}
}

// hip_rot.qc:123
void SetTargetOrigin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetTargetOrigin);
	int ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && ent)
	{
		if (E (ent)->rotate_type == qk::OBJECT_MOVEWALL)
		{
			glm::vec3 v0 = self->origin - self->oldorigin;
			bi::setorigin (Ent (ent), v0 + (E (ent)->neworigin - E (ent)->oldorigin));
		}
		else
		{
			bi::setorigin (Ent (ent), E (ent)->neworigin + self->origin);
		}
		ent = bi::find (Ent (ent), fld::targetname, self->target).ofs ();
	}
}

// hip_rot.qc:143
void LinkRotateTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LinkRotateTargets);
	self.set (&qfields::oldorigin, self->origin);
	int ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && ent)
	{
		if (QCPP_SEQ (E (ent)->classname, qstr::rotate_object))
		{
			Ent (ent).set (&qfields::rotate_type, qk::OBJECT_ROTATE);
			Ent (ent).set (&qfields::oldorigin, E (ent)->origin - self->oldorigin);
			Ent (ent).set (&qfields::neworigin, E (ent)->origin - self->oldorigin);
			Ent (ent).set (&qfields::owner, self);
		}
		else if (QCPP_SEQ (E (ent)->classname, qstr::func_movewall))
		{
			Ent (ent).set (&qfields::rotate_type, qk::OBJECT_MOVEWALL);
			glm::vec3 v0 = (E (ent)->absmin + E (ent)->absmax) * 0.5f;
			Ent (ent).set (&qfields::oldorigin, v0 - self->oldorigin);
			Ent (ent).set (&qfields::neworigin, E (ent)->oldorigin);
			Ent (ent).set (&qfields::owner, self);
		}
		else
		{
			Ent (ent).set (&qfields::rotate_type, qk::OBJECT_SETORIGIN);
			Ent (ent).set (&qfields::oldorigin, E (ent)->origin - self->oldorigin);
			Ent (ent).set (&qfields::neworigin, E (ent)->origin - self->oldorigin);
		}
		ent = bi::find (Ent (ent), fld::targetname, self->target).ofs ();
	}
}

// hip_rot.qc:177
void SetDamageOnTargets (Ent self, float amount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetDamageOnTargets);
	int ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && ent)
	{
		if (QCPP_SEQ (E (ent)->classname, qstr::trigger_hurt))
		{
			qc::hurt_setdamage (Ent (ent), amount);
		}
		else if (QCPP_SEQ (E (ent)->classname, qstr::func_movewall))
		{
			Ent (ent).set (&qfields::dmg, amount);
		}
		ent = bi::find (Ent (ent), fld::targetname, self->target).ofs ();
	}
}

// hip_rot.qc:203
void rotate_entity_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_entity_think);
	float t = G->time - self->ltime;
	self.set (&qfields::ltime, G->time);
	if (self->state == qk::STATE_SPEEDINGUP)
	{
		self.set (&qfields::count, self->count + (self->cnt * t));
		if (self->count > 1.0f)
		{
			self.set (&qfields::count, 1.0f);
		}
		t = t * self->count;
	}
	else if (self->state == qk::STATE_SLOWINGDOWN)
	{
		self.set (&qfields::count, self->count - (self->cnt * t));
		if (self->count < 0.0f)
		{
			qc::RotateTargetsFinal (self);
			self.set (&qfields::state, qk::STATE_INACTIVE);
			self.set (&qfields::think, game::Fn (fnum::SUB_Null));
			return;
		}
		t = t * self->count;
	}
	self.set (&qfields::angles, self->angles + (self->rotate * t));
	self.set (&qfields::angles, qc::SUB_NormalizeAngles (self->angles));
	qc::RotateTargets (self);
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
}

// hip_rot.qc:242
void rotate_entity_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_entity_use);
	self.set (&qfields::frame, 1.0f - self->frame);
	if (self->state == qk::STATE_ACTIVE)
	{
		if (!((float)((int)self->spawnflags & (int)qk::TOGGLE) != 0.0f))
		{
			return;
		}
		if (self->speed != 0.0f)
		{
			self.set (&qfields::count, 1.0f);
			self.set (&qfields::state, qk::STATE_SLOWINGDOWN);
			return;
		}
		self.set (&qfields::state, qk::STATE_INACTIVE);
		self.set (&qfields::think, game::Fn (fnum::SUB_Null));
		return;
	}
	if (self->state == qk::STATE_INACTIVE)
	{
		self.set (&qfields::think, game::Fn (fnum::rotate_entity_think));
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		self.set (&qfields::ltime, G->time);
		if (self->speed != 0.0f)
		{
			self.set (&qfields::count, 0.0f);
			self.set (&qfields::state, qk::STATE_SPEEDINGUP);
			return;
		}
		self.set (&qfields::state, qk::STATE_ACTIVE);
		return;
	}
	if (self->state == qk::STATE_SPEEDINGUP)
	{
		if (!((float)((int)self->spawnflags & (int)qk::TOGGLE) != 0.0f))
		{
			return;
		}
		self.set (&qfields::state, qk::STATE_SLOWINGDOWN);
		return;
	}
	self.set (&qfields::state, qk::STATE_SPEEDINGUP);
}

// hip_rot.qc:291
void rotate_entity_firstthink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_entity_firstthink);
	qc::LinkRotateTargets (self);
	if ((float)((int)self->spawnflags & (int)qk::START_ON) != 0.0f)
	{
		self.set (&qfields::state, qk::STATE_ACTIVE);
		self.set (&qfields::think, game::Fn (fnum::rotate_entity_think));
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		self.set (&qfields::ltime, G->time);
	}
	else
	{
		self.set (&qfields::state, qk::STATE_INACTIVE);
		self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	}
	self.set (&qfields::use, game::Fn (fnum::rotate_entity_use));
}

/*QUAKED func_rotate_entity (0 .5 .8) (-8 -8 -8) (8 8 8) TOGGLE START_ON
Creates an entity that continually rotates.  Can be toggled on and
off if targeted.

TOGGLE = allows the rotation to be toggled on/off

START_ON = wether the entity is spinning when spawned.  If TOGGLE is 0, entity can be turned on, but not off.

If "deathtype" is set with a string, this is the message that will appear when a player is killed by the train.

"rotate" is the rate to rotate.
"target" is the center of rotation.
"speed"  is how long the entity takes to go from standing still to full speed and vice-versa.
*/
// hip_rot.qc:324
void func_rotate_entity (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_rotate_entity);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	if (self->speed != 0.0f)
	{
		self.set (&qfields::cnt, 1.0f / self->speed);
	}
	self.set (&qfields::think, game::Fn (fnum::rotate_entity_firstthink));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::ltime, G->time);
}

/*QUAKED path_rotate (0.5 0.3 0) (-8 -8 -8) (8 8 8) ROTATION ANGLES STOP NO_ROTATE DAMAGE MOVETIME SET_DAMAGE
 Path for rotate_train.

 ROTATION tells train to rotate at rate specified by "rotate".  Use '0 0 0' to stop rotation.

 ANGLES tells train to rotate to the angles specified by "angles" while traveling to this path_rotate.  Use values < 0 or > 360 to guarantee that it turns in a certain direction.  Having this flag set automatically clears any rotation.

 STOP tells the train to stop and wait to be retriggered.

 NO_ROTATE tells the train to stop rotating when waiting to be triggered.

 DAMAGE tells the train to cause damage based on "dmg".

 MOVETIME tells the train to interpret "speed" as the length of time to take moving from one corner to another.

 SET_DAMAGE tells the train to set all targets damage to "dmg"

 "noise" contains the name of the sound to play when train stops.
 "noise1" contains the name of the sound to play when train moves.
 "event" is a target to trigger when train arrives at path_rotate.
*/
// hip_rot.qc:370
void path_rotate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::path_rotate);
	if (QI (QCPP_SNE (self->noise, I (616))))
	{
		bi::precache_sound (self->noise);
	}
	if (QI (QCPP_SNE (self->noise1, I (616))))
	{
		bi::precache_sound (self->noise1);
	}
}

// hip_rot.qc:388
void rotate_train_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_think);
	float t = G->time - E (G->self)->ltime;
	game::self ().set (&qfields::ltime, G->time);
	if (E (G->self)->endtime && (G->time >= E (G->self)->endtime))
	{
		game::self ().set (&qfields::endtime, 0.0f);
		if (E (G->self)->state == qk::STATE_MOVE)
		{
			bi::setorigin (G->self, E (G->self)->finaldest);
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		if (E (G->self)->think1)
		{
			QCALLD (E (G->self)->think1);
		}
	}
	else
	{
		float timeelapsed = (G->time - E (G->self)->cnt) * E (G->self)->duration;
		if (timeelapsed > 1.0f)
		{
			timeelapsed = 1.0f;
		}
		bi::setorigin (G->self, E (G->self)->dest1 + (E (G->self)->dest2 * timeelapsed));
	}
	game::self ().set (&qfields::angles, E (G->self)->angles + (E (G->self)->rotate * t));
	QSETV (OFS_RETURN, qc::SUB_NormalizeAngles (E (G->self)->angles));
	QSETV3 (G->self, fld::angles, 375850, QV (OFS_RETURN));
	qc::RotateTargets (game::self ());
	game::self ().set (&qfields::nextthink, G->time + 0.0199999996f);
}

// hip_rot.qc:423
void rotate_train_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_use);
	if (E (G->self)->think1 != game::Fn (fnum::rotate_train_find))
	{
		if (qvne (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// already activated
			return;
		}
		if (E (G->self)->think1)
		{
			QCALLD (E (G->self)->think1);
		}
	}
}

// hip_rot.qc:436
void rotate_train_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_wait);
	// self.state = STATE_WAIT;
	self.set (&qfields::state, 0.0f);
	if (QI (QCPP_SNE (E (self->goalentity)->noise, I (616))))
	{
		qc::sound (self, qk::CHAN_VOICE, Str (QI (E (self->goalentity)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ANGLES) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::angles, self->finalangle);
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::NO_ROTATE) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	self.set (&qfields::endtime, self->ltime + E (self->goalentity)->wait);
	self.set (&qfields::think1, game::Fn (fnum::rotate_train_next));
}

// hip_rot.qc:461
void rotate_train_stop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_stop);
	self.set (&qfields::state, qk::STATE_STOP);
	if (QI (QCPP_SNE (E (self->goalentity)->noise, I (616))))
	{
		qc::sound (self, qk::CHAN_VOICE, Str (QI (E (self->goalentity)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ANGLES) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::angles, self->finalangle);
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::NO_ROTATE) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	self.set (&qfields::dmg, 0.0f);
	self.set (&qfields::think1, game::Fn (fnum::rotate_train_next));
}

// hip_rot.qc:487
void rotate_train_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_next);
	const Ent self = game::self ();
	float traveltime;
	self.set (&qfields::state, qk::STATE_NEXT);
	int current = self->goalentity.ofs ();
	int targ = bi::find (G->world, fld::targetname, self->path).ofs ();
	if (QI (QCPP_SNE (E (targ)->classname, qstr::path_rotate)))
	{
		bi::objerror (qstr::next_target_is_not_path_rotate);
	}
	if (QI (QCPP_SNE (E (self->goalentity)->noise1, I (616))))
	{
		self.set (&qfields::noise1, E (self->goalentity)->noise1);
	}
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::goalentity, Ent (targ));
	self.set (&qfields::path, E (targ)->target);
	if (QCPP_SNOT (self->path))
	{
		bi::objerror (qstr::rotate_train_next_no_next_target);
	}
	if ((float)((int)E (targ)->spawnflags & (int)qk::STOP) != 0.0f)
	{
		self.set (&qfields::think1, game::Fn (fnum::rotate_train_stop));
	}
	else if (E (targ)->wait != 0.0f)
	{
		self.set (&qfields::think1, game::Fn (fnum::rotate_train_wait));
	}
	else
	{
		self.set (&qfields::think1, game::Fn (fnum::rotate_train_next));
	}
	if (QI (QCPP_SNE (E (current)->event, I (616))))
	{
		int t0 = self->target.id ();
		self.set (&qfields::target, E (current)->event);
		self.set (&qfields::message, E (current)->message);
		qc::SUB_UseTargets ();
		self.set (&qfields::target, game::Str (t0));
		self.set (&qfields::message, G->string_null);
	}
	if ((float)((int)E (current)->spawnflags & (int)qk::ANGLES) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::angles, self->finalangle);
	}
	if ((float)((int)E (current)->spawnflags & (int)qk::ROTATION) != 0.0f)
	{
		self.set (&qfields::rotate, E (current)->rotate);
	}
	if ((float)((int)E (current)->spawnflags & (int)qk::DAMAGE) != 0.0f)
	{
		self.set (&qfields::dmg, E (current)->dmg);
	}
	if ((float)((int)E (current)->spawnflags & (int)qk::SET_DAMAGE) != 0.0f)
	{
		qc::SetDamageOnTargets (self, E (current)->dmg);
	}
	if (E (current)->speed == -1.0f)
	{
		bi::setorigin (G->self, E (targ)->origin);
		self.set (&qfields::endtime, self->ltime + 0.00999999978f);
		qc::SetTargetOrigin (self);
		if ((float)((int)E (targ)->spawnflags & (int)qk::ANGLES) != 0.0f)
		{
			self.set (&qfields::angles, E (targ)->angles);
		}
		// 1 / duration
		self.set (&qfields::duration, 1.0f);
		// start time
		self.set (&qfields::cnt, G->time);
		// delta
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
		// original position
		self.set (&qfields::dest1, self->origin);
		self.set (&qfields::finaldest, self->origin);
		return;
	}
	self.set (&qfields::state, qk::STATE_MOVE);
	self.set (&qfields::finaldest, E (targ)->origin);
	if (qveq (self->finaldest, self->origin))
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::endtime, self->ltime + 0.100000001f);
		// 1 / duration
		self.set (&qfields::duration, 1.0f);
		// start time
		self.set (&qfields::cnt, G->time);
		// delta
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
		// original position
		self.set (&qfields::dest1, self->origin);
		self.set (&qfields::finaldest, self->origin);
		return;
	}
	glm::vec3 vdestdelta = self->finaldest - self->origin;
	float len = qbi::vlen (vdestdelta);
	if ((float)((int)E (current)->spawnflags & (int)qk::MOVETIME) != 0.0f)
	{
		traveltime = E (current)->speed;
	}
	else
	{
		if (E (current)->speed > 0.0f)
		{
			self.set (&qfields::speed, E (current)->speed);
		}
		if (!QI (self->speed))
		{
			bi::objerror (qstr::no_speed_is_defined);
		}
		traveltime = len / self->speed;
	}
	if (traveltime < 0.100000001f)
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::endtime, self->ltime + 0.100000001f);
		if ((float)((int)E (targ)->spawnflags & (int)qk::ANGLES) != 0.0f)
		{
			self.set (&qfields::angles, E (targ)->angles);
		}
		return;
	}
	float div = 1.0f / traveltime;
	if ((float)((int)E (targ)->spawnflags & (int)qk::ANGLES) != 0.0f)
	{
		self.set (&qfields::finalangle, qc::SUB_NormalizeAngles (E (targ)->angles));
		self.set (&qfields::rotate, (E (targ)->angles - self->angles) * div);
	}
	self.set (&qfields::endtime, self->ltime + traveltime);
	self.set (&qfields::velocity, vdestdelta * div);
	// 1 / duration
	self.set (&qfields::duration, div);
	// start time
	self.set (&qfields::cnt, G->time);
	// delta
	self.set (&qfields::dest2, vdestdelta);
	// original position
	self.set (&qfields::dest1, self->origin);
}

// hip_rot.qc:649
void rotate_train_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_find);
	self.set (&qfields::state, qk::STATE_FIND);
	qc::LinkRotateTargets (self);
	int targ = bi::find (G->world, fld::targetname, self->path).ofs ();
	if (QI (QCPP_SNE (E (targ)->classname, qstr::path_rotate)))
	{
		bi::objerror (qstr::next_target_is_not_path_rotate);
	}
	self.set (&qfields::goalentity, Ent (targ));
	if ((float)((int)E (targ)->spawnflags & (int)qk::ANGLES) != 0.0f)
	{
		self.set (&qfields::angles, E (targ)->angles);
		self.set (&qfields::finalangle, qc::SUB_NormalizeAngles (E (targ)->angles));
	}
	self.set (&qfields::path, E (targ)->target);
	bi::setorigin (self, E (targ)->origin);
	qc::SetTargetOrigin (self);
	qc::RotateTargetsFinal (self);
	self.set (&qfields::think1, game::Fn (fnum::rotate_train_next));
	if (QCPP_SNOT (self->targetname))
	{
		self.set (&qfields::endtime, self->ltime + 0.100000001f);
	}
	else
	{
		self.set (&qfields::endtime, 0.0f);
		// 1 / duration
	}
	self.set (&qfields::duration, 1.0f);
	// start time
	self.set (&qfields::cnt, G->time);
	// delta
	self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
	// original position
	self.set (&qfields::dest1, self->origin);
}

// hip_rot.qc:721
void rotate_train ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train);
	bi::objerror (qstr::rotate_train_entities_should_be_changed);
}

/*QUAKED func_rotate_train (0 .5 .8) (-8 -8 -8) (8 8 8)
In path_rotate, set speed to be the new speed of the train after it reaches
the path change.  If speed is -1, the train will warp directly to the next
path change after the specified wait time.  If MOVETIME is set on the
path_rotate, the train to interprets "speed" as the length of time to
take moving from one corner to another.

"noise" contains the name of the sound to play when train stops.
"noise1" contains the name of the sound to play when train moves.
Both "noise" and "noise1" defaults depend upon "sounds" variable and
can be overridden by the "noise" and "noise1" variable in path_rotate.

Also in path_rotate, if STOP is set, the train will wait until it is
retriggered before moving on to the next goal.

Trains are moving platforms that players can ride.
"path" specifies the first path_rotate and is the starting position.
If the train is the target of a button or trigger, it will not begin moving until activated.
The func_rotate_train entity is the center of rotation of all objects targeted by it.

If "deathtype" is set with a string, this is the message that will appear when a player is killed by the train.

speed    default 100
dmg      default  0
sounds
1) ratchet metal
*/
// hip_rot.qc:726
void func_rotate_train (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_rotate_train);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::rotate_train_without_a_target);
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
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	self.set (&qfields::use, game::Fn (fnum::rotate_train_use));
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	bi::setorigin (self, self->origin);
	self.set (&qfields::ltime, G->time);
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	self.set (&qfields::endtime, self->ltime + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::rotate_train_think));
	self.set (&qfields::think1, game::Fn (fnum::rotate_train_find));
	self.set (&qfields::state, qk::STATE_FIND);
	// 1 / duration
	self.set (&qfields::duration, 1.0f);
	// start time
	self.set (&qfields::cnt, 0.100000001f);
	// delta
	self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
	// original position
	self.set (&qfields::dest1, self->origin);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_ONGROUND));
}

// hip_rot.qc:797
void movewall_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::movewall_touch);
	if (G->time < E (E (G->self)->owner)->attack_finished)
	{
		return;
	}
	if (E (G->self)->dmg != 0.0f)
	{
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg);
		Ent (E (G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
		return;
	}
	if (E (E (G->self)->owner)->dmg != 0.0f)
	{
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (E (G->self)->owner)->dmg);
		Ent (E (G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
	}
}

// hip_rot.qc:814
void movewall_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::movewall_blocked);
	if (G->time < E (E (G->self)->owner)->attack_finished)
	{
		return;
	}
	Ent (E (G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
	if (QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::func_rotate_door))
	{
		const SelfScope selfScope (E (G->self)->owner);
		qc::rotate_door_group_reversedirection ();
	}
	if (E (G->self)->dmg != 0.0f)
	{
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg);
		Ent (E (G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
		return;
	}
	if (E (E (G->self)->owner)->dmg != 0.0f)
	{
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (E (G->self)->owner)->dmg);
		Ent (E (G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
	}
}

// hip_rot.qc:843
void movewall_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::movewall_think);
	self.set (&qfields::ltime, G->time);
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
}

/*QUAKED func_movewall (0 .5 .8) ? VISIBLE TOUCH NONBLOCKING
Used to emulate collision on rotating objects.

VISIBLE causes brush to be displayed.

TOUCH specifies whether to cause damage when touched by player.

NONBLOCKING makes the brush non-solid.  This is useless if VISIBLE is set.

"dmg" specifies the damage to cause when touched or blocked.
*/
// hip_rot.qc:860
void func_movewall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_movewall);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	if ((float)((int)self->spawnflags & (int)qk::NONBLOCKING) != 0.0f)
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
	}
	else
	{
		self.set (&qfields::solid, qk::SOLID_BSP);
		self.set (&qfields::blocked, game::Fn (fnum::movewall_blocked));
	}
	if ((float)((int)self->spawnflags & (int)qk::TOUCH) != 0.0f)
	{
		self.set (&qfields::touch, game::Fn (fnum::movewall_touch));
	}
	bi::setmodel (self, self->model);
	if (!QI ((float)((int)self->spawnflags & (int)qk::VISIBLE)))
	{
		self.set (&qfields::model, G->string_null);
	}
	self.set (&qfields::think, game::Fn (fnum::movewall_think));
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	self.set (&qfields::ltime, G->time);
}

/*QUAKED rotate_object (0 .5 .8) ?
This defines an object to be rotated.  Used as the target of func_rotate_door.
*/
// hip_rot.qc:891
void rotate_object (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_object);
	self.set (&qfields::classname, qstr::rotate_object);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
}

// hip_rot.qc:908
void rotate_door_think2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_think2);
	[[maybe_unused]] float t;
	t = G->time - E (G->self)->ltime;
	game::self ().set (&qfields::ltime, G->time);
	game::self ().set (&qfields::frame, 1.0f - E (G->self)->frame);
	game::self ().set (&qfields::angles, E (G->self)->dest);
	if (E (G->self)->state == qk::STATE_OPENING)
	{
		game::self ().set (&qfields::state, qk::STATE_OPEN);
	}
	else
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::STAYOPEN) != 0.0f)
		{
			qc::rotate_door_group_reversedirection ();
			return;
		}
		game::self ().set (&qfields::state, qk::STATE_CLOSED);
	}
	qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->noise3.bits ())), 1.0f, qk::ATTN_NORM);
	game::self ().set (&qfields::think, game::Fn (fnum::SUB_Null));
	qc::RotateTargetsFinal (game::self ());
}

// hip_rot.qc:940
void rotate_door_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_think);
	float t = G->time - self->ltime;
	self.set (&qfields::ltime, G->time);
	if (G->time < self->endtime)
	{
		self.set (&qfields::angles, self->angles + (self->rotate * t));
		qc::RotateTargets (self);
	}
	else
	{
		self.set (&qfields::angles, self->dest);
		qc::RotateTargets (self);
		self.set (&qfields::think, game::Fn (fnum::rotate_door_think2));
	}
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// hip_rot.qc:962
void rotate_door_reversedirection (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_reversedirection);
	glm::vec3 start;
	self.set (&qfields::frame, 1.0f - self->frame);
	if (self->state == qk::STATE_CLOSING)
	{
		start = self->dest1;
		self.set (&qfields::dest, self->dest2);
		self.set (&qfields::state, qk::STATE_OPENING);
	}
	else
	{
		start = self->dest2;
		self.set (&qfields::dest, self->dest1);
		self.set (&qfields::state, qk::STATE_CLOSING);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::rotate, (self->dest - start) * (1.0f / self->speed));
	self.set (&qfields::think, game::Fn (fnum::rotate_door_think));
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	self.set (&qfields::endtime, (G->time + self->speed) - (self->endtime - G->time));
	self.set (&qfields::ltime, G->time);
}

// hip_rot.qc:991
void rotate_door_group_reversedirection ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_group_reversedirection);
	if (QI (QCPP_SNE (E (G->self)->group, I (616))))
	{
		int name = E (G->self)->group.id ();
		G->self = Ent (bi::find (G->world, fld::group, Str (name)).ofs ());
		while (frame.turn ())
		{
			if (!G->self)
			{
				return;
			}
			qc::rotate_door_reversedirection (game::self ());
			G->self = Ent (bi::find (G->self, fld::group, Str (name)).ofs ());
		}
	}
	qc::rotate_door_reversedirection (game::self ());
}

// hip_rot.qc:1012
void rotate_door_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_use);
	glm::vec3 start;
	if (self->state != qk::STATE_OPEN && self->state != qk::STATE_CLOSED)
	{
		return;
	}
	if (!QI (self->cnt))
	{
		self.set (&qfields::cnt, 1.0f);
		qc::LinkRotateTargets (self);
	}
	self.set (&qfields::frame, 1.0f - self->frame);
	if (self->state == qk::STATE_CLOSED)
	{
		start = self->dest1;
		self.set (&qfields::dest, self->dest2);
		self.set (&qfields::state, qk::STATE_OPENING);
	}
	else
	{
		start = self->dest2;
		self.set (&qfields::dest, self->dest1);
		self.set (&qfields::state, qk::STATE_CLOSING);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	glm::vec3 v0 = (self->dest - start) * (1.0f / self->speed);
	self.set (&qfields::rotate, v0);
	self.set (&qfields::think, game::Fn (fnum::rotate_door_think));
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::endtime, G->time + self->speed);
	self.set (&qfields::ltime, G->time);
}

/*QUAKED func_rotate_door (0 .5 .8) (-8 -8 -8) (8 8 8) STAYOPEN
Creates a door that rotates between two positions around a point of
rotation each time it's triggered.

STAYOPEN tells the door to reopen after closing.  This prevents a trigger-
once door from closing again when it's blocked.

"dmg" specifies the damage to cause when blocked.  Defaults to 2.  Negative numbers indicate no damage.
"speed" specifies how the time it takes to rotate

"sounds"
1) medieval (default)
2) metal
3) base
*/
// hip_rot.qc:1067
void func_rotate_door (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_rotate_door);
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/doors/airdoor1.wav", "sound/doors/airdoor2.wav", "sound/doors/basesec1.wav", "sound/doors/basesec2.wav") && VR_Has4("sou
	float t0 = qc::VR_Has4 (qstr::sound_doors_airdoor1_wav,
	                        qstr::sound_doors_airdoor2_wav,
	                        qstr::sound_doors_basesec1_wav,
	                        qstr::sound_doors_basesec2_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_doors_drclos4_wav,
		                              qstr::sound_doors_latch2_wav,
		                              qstr::sound_doors_winch2_wav,
		                              qstr::empty);
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::hipnotic)))
	{
		return;
	}
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::rotate_door_without_target);
	}
	self.set (&qfields::dest1, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::dest2, self->angles);
	self.set (&qfields::angles, self->dest1);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 2.0f);
	}
	self.set (&qfields::cnt, 0.0f);
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
	}
	else if (self->dmg < 0.0f)
	{
		self.set (&qfields::dmg, 0.0f);
	}
	if (self->sounds == 0.0f)
	{
		self.set (&qfields::sounds, 1.0f);
	}
	if (self->sounds == 1.0f)
	{
		bi::precache_sound (qstr::doors_latch2_wav);
		bi::precache_sound (qstr::doors_winch2_wav);
		bi::precache_sound (qstr::doors_drclos4_wav);
		self.set (&qfields::noise1, qstr::doors_latch2_wav);
		self.set (&qfields::noise2, qstr::doors_winch2_wav);
		self.set (&qfields::noise3, qstr::doors_drclos4_wav);
	}
	if (self->sounds == 2.0f)
	{
		bi::precache_sound (qstr::doors_airdoor1_wav);
		bi::precache_sound (qstr::doors_airdoor2_wav);
		self.set (&qfields::noise2, qstr::doors_airdoor1_wav);
		self.set (&qfields::noise1, qstr::doors_airdoor2_wav);
		self.set (&qfields::noise3, qstr::doors_airdoor2_wav);
	}
	if (self->sounds == 3.0f)
	{
		bi::precache_sound (qstr::doors_basesec1_wav);
		bi::precache_sound (qstr::doors_basesec2_wav);
		self.set (&qfields::noise2, qstr::doors_basesec1_wav);
		self.set (&qfields::noise1, qstr::doors_basesec2_wav);
		self.set (&qfields::noise3, qstr::doors_basesec2_wav);
	}
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setmodel (self, self->model);
	bi::setorigin (self, self->origin);
	bi::setsize (self, self->mins, self->maxs);
	self.set (&qfields::state, qk::STATE_CLOSED);
	self.set (&qfields::use, game::Fn (fnum::rotate_door_use));
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
