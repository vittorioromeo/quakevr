// hip_rot.cpp -- the game code of QuakeC's hip_rot.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int angles = 19;
constexpr int group = 2782;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// self.nextthink = time + 2;
	self.set (&qfields::nextthink, G->time + 2.0f);
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// };
}

// hip_rot.qc:58
void RotateTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RotateTargets);
	int ent;
	glm::vec3 vx, vy, vz, org, v0;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ent = find(world, targetname, self.target);
	ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while(ent)
	for (;;)
	{
		frame.loop ();
		if (!ent)
			break;
		// if(ent.rotate_type == OBJECT_SETORIGIN)
		if (E (ent)->rotate_type == G->VR_ATT_DAGGER_)
		{
			// org = ent.oldorigin;
			org = E (ent)->oldorigin;
			// vx = (v_forward * org_x);
			vx = G->v_forward * org.x;
			// vy = (v_right   * org_y);
			vy = G->v_right * org.y;
			// vy = vy * -1;
			vy = vy * -1.0f;
			// vz = (v_up      * org_z);
			vz = G->v_up * org.z;
			// ent.neworigin = vx + vy + vz;
			Ent (ent).set (&qfields::neworigin, (vx + vy) + vz);
			// setorigin(ent, ent.neworigin + self.origin);
			bi::setorigin (Ent (ent), E (ent)->neworigin + self->origin);
			// else if(ent.rotate_type == OBJECT_ROTATE)
		}
		else if (E (ent)->rotate_type == G->cVR_OffHand)
		{
			// ent.angles = self.angles;
			Ent (ent).set (&qfields::angles, self->angles);
			// org = ent.oldorigin;
			org = E (ent)->oldorigin;
			// vx = (v_forward * org_x);
			vx = G->v_forward * org.x;
			// vy = (v_right   * org_y);
			vy = G->v_right * org.y;
			// vy = vy * -1;
			vy = vy * -1.0f;
			// vz = (v_up      * org_z);
			vz = G->v_up * org.z;
			// ent.neworigin = vx + vy + vz;
			Ent (ent).set (&qfields::neworigin, (vx + vy) + vz);
			// setorigin(ent, ent.neworigin + self.origin);
			bi::setorigin (Ent (ent), E (ent)->neworigin + self->origin);
			// else
			// org = ent.oldorigin;
		}
		else
		{
			org = E (ent)->oldorigin;
			// vx = (v_forward * org_x);
			vx = G->v_forward * org.x;
			// vy = (v_right   * org_y);
			vy = G->v_right * org.y;
			// vy = vy * -1;
			vy = vy * -1.0f;
			// vz = (v_up      * org_z);
			vz = G->v_up * org.z;
			// ent.neworigin = vx + vy + vz;
			Ent (ent).set (&qfields::neworigin, (vx + vy) + vz);
			// ent.neworigin = self.origin - self.oldorigin + (ent.neworigin - ent.oldorigin);
			v0 = self->origin - self->oldorigin;
			Ent (ent).set (&qfields::neworigin, v0 + (E (ent)->neworigin - E (ent)->oldorigin));
			// ent.velocity = (ent.neworigin-ent.origin)*25;
			Ent (ent).set (&qfields::velocity, (E (ent)->neworigin - E (ent)->origin) * 25.0f);
			// ent = find(ent, targetname, self.target);
		}
		ent = bi::find (Ent (ent), fld::targetname, self->target).ofs ();
	}
	// }
	// };
}

// hip_rot.qc:107
void RotateTargetsFinal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RotateTargetsFinal);
	int ent;
	// ent = find(world, targetname, self.target);
	ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while(ent)
	for (;;)
	{
		frame.loop ();
		if (!ent)
			break;
		// ent.velocity = '0 0 0';
		Ent (ent).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(ent.rotate_type == OBJECT_ROTATE)
		if (E (ent)->rotate_type == G->cVR_OffHand)
		{
			// ent.angles = self.angles;
			Ent (ent).set (&qfields::angles, self->angles);
		}
		// ent = find(ent, targetname, self.target);
		ent = bi::find (Ent (ent), fld::targetname, self->target).ofs ();
	}
	// }
	// };
}

// hip_rot.qc:123
void SetTargetOrigin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetTargetOrigin);
	int ent;
	glm::vec3 v0;
	// ent = find(world, targetname, self.target);
	ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while(ent)
	for (;;)
	{
		frame.loop ();
		if (!ent)
			break;
		// if(ent.rotate_type == OBJECT_MOVEWALL)
		if (E (ent)->rotate_type == G->TRUE_)
		{
			// setorigin(ent, self.origin - self.oldorigin +
			v0 = self->origin - self->oldorigin;
			// (ent.neworigin - ent.oldorigin));
			bi::setorigin (Ent (ent), v0 + (E (ent)->neworigin - E (ent)->oldorigin));
			// else
			// setorigin(ent, ent.neworigin + self.origin);
		}
		else
		{
			bi::setorigin (Ent (ent), E (ent)->neworigin + self->origin);
			// ent = find(ent, targetname, self.target);
		}
		ent = bi::find (Ent (ent), fld::targetname, self->target).ofs ();
	}
	// }
	// };
}

// hip_rot.qc:143
void LinkRotateTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LinkRotateTargets);
	int ent;
	glm::vec3 v0;
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// ent = find(world, targetname, self.target);
	ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while(ent)
	for (;;)
	{
		frame.loop ();
		if (!ent)
			break;
		// if(ent.classname == "rotate_object")
		if (QCPP_SEQ (E (ent)->classname, qstr::rotate_object))
		{
			// ent.rotate_type = OBJECT_ROTATE;
			Ent (ent).set (&qfields::rotate_type, 0.0f);
			// ent.oldorigin = ent.origin - self.oldorigin;
			Ent (ent).set (&qfields::oldorigin, E (ent)->origin - self->oldorigin);
			// ent.neworigin = ent.origin - self.oldorigin;
			Ent (ent).set (&qfields::neworigin, E (ent)->origin - self->oldorigin);
			// ent.owner = self;
			Ent (ent).set (&qfields::owner, self);
			// else if(ent.classname == "func_movewall")
		}
		else if (QCPP_SEQ (E (ent)->classname, qstr::func_movewall))
		{
			// ent.rotate_type = OBJECT_MOVEWALL;
			Ent (ent).set (&qfields::rotate_type, G->TRUE_);
			// tempvec = (ent.absmin + ent.absmax) * 0.5;
			v0 = (E (ent)->absmin + E (ent)->absmax) * 0.5f;
			// ent.oldorigin = tempvec - self.oldorigin;
			Ent (ent).set (&qfields::oldorigin, v0 - self->oldorigin);
			// ent.neworigin = ent.oldorigin;
			Ent (ent).set (&qfields::neworigin, E (ent)->oldorigin);
			// ent.owner = self;
			Ent (ent).set (&qfields::owner, self);
			// else
			// ent.rotate_type = OBJECT_SETORIGIN;
		}
		else
		{
			Ent (ent).set (&qfields::rotate_type, G->VR_ATT_DAGGER_);
			// ent.oldorigin = ent.origin - self.oldorigin;
			Ent (ent).set (&qfields::oldorigin, E (ent)->origin - self->oldorigin);
			// ent.neworigin = ent.origin - self.oldorigin;
			Ent (ent).set (&qfields::neworigin, E (ent)->origin - self->oldorigin);
			// ent = find(ent, targetname, self.target);
		}
		ent = bi::find (Ent (ent), fld::targetname, self->target).ofs ();
	}
	// }
	// };
}

// hip_rot.qc:177
void SetDamageOnTargets (Ent self, float amount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetDamageOnTargets);
	int ent;
	// ent = find(world, targetname, self.target);
	ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while(ent)
	for (;;)
	{
		frame.loop ();
		if (!ent)
			break;
		// if(ent.classname == "trigger_hurt")
		if (QCPP_SEQ (E (ent)->classname, qstr::trigger_hurt))
		{
			// hurt_setdamage(ent, amount);
			qc::hurt_setdamage (Ent (ent), amount);
			// else if(ent.classname == "func_movewall")
		}
		else if (QCPP_SEQ (E (ent)->classname, qstr::func_movewall))
		{
			// ent.dmg = amount;
			Ent (ent).set (&qfields::dmg, amount);
		}
		// ent = find(ent, targetname, self.target);
		ent = bi::find (Ent (ent), fld::targetname, self->target).ofs ();
	}
	// }
	// };
}

// hip_rot.qc:203
void rotate_entity_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_entity_think);
	float t, t0;
	// t = time - self.ltime;
	t = G->time - self->ltime;
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// if(self.state == STATE_SPEEDINGUP)
	if (self->state == G->VR_ATT_DAGGER_)
	{
		// self.count = self.count + self.cnt * t;
		t0 = self->count + (self->cnt * t);
		self.set (&qfields::count, t0);
		// if(self.count > 1)
		if (self->count > 1.0f)
		{
			// self.count = 1;
			self.set (&qfields::count, 1.0f);
		}
		// t = t * self.count;
		t = t * self->count;
		// else if(self.state == STATE_SLOWINGDOWN)
	}
	else if (self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.count = self.count - self.cnt * t;
		t0 = self->count - (self->cnt * t);
		self.set (&qfields::count, t0);
		// if(self.count < 0)
		if (self->count < 0.0f)
		{
			// RotateTargetsFinal();
			qc::RotateTargetsFinal (self);
			// self.state = STATE_INACTIVE;
			self.set (&qfields::state, G->TRUE_);
			// self.think = SUB_Null;
			self.set (&qfields::think, G->SUB_Null);
			// return;
			return;
		}
		// t = t * self.count;
		t = t * self->count;
	}
	// self.angles = self.angles + (self.rotate * t);
	self.set (&qfields::angles, self->angles + (self->rotate * t));
	// self.angles = SUB_NormalizeAngles(self.angles);
	self.set (&qfields::angles, qc::SUB_NormalizeAngles (self->angles));
	// RotateTargets();
	qc::RotateTargets (self);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// hip_rot.qc:242
void rotate_entity_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_entity_use);
	// self.frame = 1 - self.frame;
	self.set (&qfields::frame, 1.0f - self->frame);
	// if(self.state == STATE_ACTIVE)
	if (self->state == G->cVR_OffHand)
	{
		// if(self.spawnflags & TOGGLE)
		if (!((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f))
		{
			return;
		}
		// if(self.speed)
		if (self->speed != 0.0f)
		{
			// self.count = 1;
			self.set (&qfields::count, 1.0f);
			// self.state = STATE_SLOWINGDOWN;
			self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else
			return;
		}
		// self.state = STATE_INACTIVE;
		self.set (&qfields::state, G->TRUE_);
		// self.think = SUB_Null;
		self.set (&qfields::think, G->SUB_Null);
		// };
		return;
	}
	// else if(self.state == STATE_INACTIVE)
	if (self->state == G->TRUE_)
	{
		// self.think = rotate_entity_think;
		self.set (&qfields::think, G->rotate_entity_think);
		// self.nextthink = time + 0.02;
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		// self.ltime = time;
		self.set (&qfields::ltime, G->time);
		// if(self.speed)
		if (self->speed != 0.0f)
		{
			// self.count = 0;
			self.set (&qfields::count, 0.0f);
			// self.state = STATE_SPEEDINGUP;
			self.set (&qfields::state, G->VR_ATT_DAGGER_);
			// else
			return;
		}
		// self.state = STATE_ACTIVE;
		self.set (&qfields::state, 0.0f);
		// };
		return;
	}
	// else if(self.state == STATE_SPEEDINGUP)
	if (self->state == G->VR_ATT_DAGGER_)
	{
		// if(self.spawnflags & TOGGLE)
		if (!((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f))
		{
			return;
		}
		// self.state = STATE_SLOWINGDOWN;
		self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// self.state = STATE_SPEEDINGUP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
}

// hip_rot.qc:291
void rotate_entity_firstthink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_entity_firstthink);
	// LinkRotateTargets();
	qc::LinkRotateTargets (self);
	// if(self.spawnflags & START_ON)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.state = STATE_ACTIVE;
		self.set (&qfields::state, 0.0f);
		// self.think = rotate_entity_think;
		self.set (&qfields::think, G->rotate_entity_think);
		// self.nextthink = time + 0.02;
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		// self.ltime = time;
		self.set (&qfields::ltime, G->time);
		// else
		// self.state = STATE_INACTIVE;
	}
	else
	{
		self.set (&qfields::state, G->TRUE_);
		// self.think = SUB_Null;
		self.set (&qfields::think, G->SUB_Null);
		// self.use = rotate_entity_use;
	}
	self.set (&qfields::use, G->rotate_entity_use);
	// };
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
	// self.solid    = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, self.mins, self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// if(self.speed != 0)
	if (self->speed != 0.0f)
	{
		// self.cnt = 1 / self.speed;
		self.set (&qfields::cnt, 1.0f / self->speed);
	}
	// self.think = rotate_entity_firstthink;
	self.set (&qfields::think, G->rotate_entity_firstthink);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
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
	// if(self.noise != NULLSTR)
	if (QI (QCPP_SNE (self->noise, I (616))))
	{
		// precache_sound(self.noise);
		bi::precache_sound (self->noise);
	}
	// if(self.noise1 != NULLSTR)
	if (QI (QCPP_SNE (self->noise1, I (616))))
	{
		// precache_sound(self.noise1);
		bi::precache_sound (self->noise1);
	}
	// };
}

// hip_rot.qc:388
void rotate_train_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_think);
	float t, timeelapsed, t0, t1;
	// t = time - self.ltime;
	t = G->time - E (G->self)->ltime;
	// self.ltime = time;
	game::self ().set (&qfields::ltime, G->time);
	// if((self.endtime) && (time >= self.endtime))
	t0 = E (G->self)->endtime;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= E (G->self)->endtime;
	}
	if (t0 && t1)
	{
		// self.endtime = 0;
		game::self ().set (&qfields::endtime, 0.0f);
		// if(self.state == STATE_MOVE)
		if (E (G->self)->state == G->TRUE_)
		{
			// setorigin(self, self.finaldest);
			bi::setorigin (G->self, E (G->self)->finaldest);
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// if(self.think1)
		if (E (G->self)->think1)
		{
			// self.think1();
			QCALLD (E (G->self)->think1);
		}
		// else
		// timeelapsed = (time - self.cnt) * self.duration;
	}
	else
	{
		timeelapsed = (G->time - E (G->self)->cnt) * E (G->self)->duration;
		// if(timeelapsed > 1)
		if (timeelapsed > 1.0f)
		{
			// timeelapsed = 1;
			timeelapsed = 1.0f;
		}
		// setorigin(self, self.dest1 + (self.dest2 * timeelapsed));
		bi::setorigin (G->self, E (G->self)->dest1 + (E (G->self)->dest2 * timeelapsed));
		// self.angles = self.angles + (self.rotate * t);
	}
	game::self ().set (&qfields::angles, E (G->self)->angles + (E (G->self)->rotate * t));
	// self.angles = SUB_NormalizeAngles(self.angles);
	QSETV (OFS_RETURN, qc::SUB_NormalizeAngles (E (G->self)->angles));
	QSETV3 (G->self, fld::angles, 375850, QV (OFS_RETURN));
	// RotateTargets();
	qc::RotateTargets (game::self ());
	// self.nextthink = time + 0.02;
	game::self ().set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// hip_rot.qc:423
void rotate_train_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_use);
	// if(self.think1 != rotate_train_find)
	if (E (G->self)->think1 != G->rotate_train_find)
	{
		// if(self.velocity != '0 0 0')
		if (qvne (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// return;        // already activated
			return;
		}
		// if(self.think1)
		if (E (G->self)->think1)
		{
			// self.think1();
			QCALLD (E (G->self)->think1);
		}
		// };
	}
}

// hip_rot.qc:436
void rotate_train_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_wait);
	int t0;
	// self.state = STATE_WAIT;
	self.set (&qfields::state, 0.0f);
	// if(self.goalentity.noise != NULLSTR)
	if (QI (QCPP_SNE (E (self->goalentity)->noise, I (616))))
	{
		// sound(self, CHAN_VOICE, self.goalentity.noise, 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, Str (QI (E (self->goalentity)->noise.bits ())), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
		// if(self.goalentity.spawnflags & ANGLES)
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		self.set (&qfields::angles, self->finalangle);
	}
	// if(self.goalentity.spawnflags & NO_ROTATE)
	if ((float)((int)E (self->goalentity)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// self.endtime = self.ltime + self.goalentity.wait;
	t0 = QI (self->ltime + E (self->goalentity)->wait);
	self.set (&qfields::endtime, QF (t0));
	// self.think1 = rotate_train_next;
	self.set (&qfields::think1, G->rotate_train_next);
	// };
}

// hip_rot.qc:461
void rotate_train_stop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_stop);
	// self.state = STATE_STOP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// if(self.goalentity.noise != NULLSTR)
	if (QI (QCPP_SNE (E (self->goalentity)->noise, I (616))))
	{
		// sound(self, CHAN_VOICE, self.goalentity.noise, 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, Str (QI (E (self->goalentity)->noise.bits ())), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
		// if(self.goalentity.spawnflags & ANGLES)
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		self.set (&qfields::angles, self->finalangle);
	}
	// if(self.goalentity.spawnflags & NO_ROTATE)
	if ((float)((int)E (self->goalentity)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// self.dmg = 0;
	self.set (&qfields::dmg, 0.0f);
	// self.think1 = rotate_train_next;
	self.set (&qfields::think1, G->rotate_train_next);
	// };
}

// hip_rot.qc:487
void rotate_train_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_next);
	const Ent self = game::self ();
	float len, traveltime, div;
	int targ, current, t0;
	glm::vec3 vdestdelta;
	// self.state = STATE_NEXT;
	self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// current = self.goalentity;
	current = self->goalentity.ofs ();
	// targ = find(world, targetname, self.path);
	targ = bi::find (G->world, fld::targetname, self->path).ofs ();
	// if(targ.classname != "path_rotate")
	if (QI (QCPP_SNE (E (targ)->classname, qstr::path_rotate)))
	{
		// objerror("Next target is not path_rotate");
		bi::objerror (qstr::next_target_is_not_path_rotate);
	}
	// if(self.goalentity.noise1 != NULLSTR)
	if (QI (QCPP_SNE (E (self->goalentity)->noise1, I (616))))
	{
		// self.noise1 = self.goalentity.noise1;
		self.set (&qfields::noise1, E (self->goalentity)->noise1);
	}
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise1, 1.0f, G->TRUE_);
	// self.goalentity = targ;
	self.set (&qfields::goalentity, Ent (targ));
	// self.path = targ.target;
	self.set (&qfields::path, E (targ)->target);
	// if(!self.path)
	if (QCPP_SNOT (self->path))
	{
		// objerror ("rotate_train_next: no next target");
		bi::objerror (qstr::rotate_train_next_no_next_target);
	}
	// if(targ.spawnflags & STOP)
	if ((float)((int)E (targ)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.think1 = rotate_train_stop;
		self.set (&qfields::think1, G->rotate_train_stop);
		// else if(targ.wait)
	}
	else if (E (targ)->wait != 0.0f)
	{
		// self.think1 = rotate_train_wait;
		self.set (&qfields::think1, G->rotate_train_wait);
		// else
		// self.think1 = rotate_train_next;
	}
	else
	{
		self.set (&qfields::think1, G->rotate_train_next);
		// if(current.event != NULLSTR)
	}
	if (QI (QCPP_SNE (E (current)->event, I (616))))
	{
		// temp = self.target;
		t0 = self->target.id ();
		// self.target = current.event;
		self.set (&qfields::target, E (current)->event);
		// self.message = current.message;
		self.set (&qfields::message, E (current)->message);
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
		// self.target = temp;
		self.set (&qfields::target, game::Str (t0));
		// self.message = string_null;
		self.set (&qfields::message, G->string_null);
	}
	// if(current.spawnflags & ANGLES)
	if ((float)((int)E (current)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		self.set (&qfields::angles, self->finalangle);
	}
	// if(current.spawnflags & ROTATION)
	if ((float)((int)E (current)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.rotate = current.rotate;
		self.set (&qfields::rotate, E (current)->rotate);
	}
	// if(current.spawnflags & DAMAGE)
	if ((float)((int)E (current)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.dmg = current.dmg;
		self.set (&qfields::dmg, E (current)->dmg);
	}
	// if(current.spawnflags & SET_DAMAGE)
	if ((float)((int)E (current)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// SetDamageOnTargets(current.dmg);
		qc::SetDamageOnTargets (self, E (current)->dmg);
	}
	// if(current.speed == -1)
	if (E (current)->speed == -1.0f)
	{
		// setorigin(self, targ.origin);
		bi::setorigin (G->self, E (targ)->origin);
		// self.endtime = self.ltime + 0.01;
		self.set (&qfields::endtime, self->ltime + 0.00999999978f);
		// SetTargetOrigin();
		qc::SetTargetOrigin (self);
		// if(targ.spawnflags & ANGLES)
		if ((float)((int)E (targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.angles = targ.angles;
			self.set (&qfields::angles, E (targ)->angles);
		}
		// self.duration = 1;         // 1 / duration
		self.set (&qfields::duration, 1.0f);
		// self.cnt = time;           // start time
		self.set (&qfields::cnt, G->time);
		// self.dest2 = '0 0 0';      // delta
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.dest1 = self.origin;  // original position
		self.set (&qfields::dest1, self->origin);
		// self.finaldest = self.origin;
		self.set (&qfields::finaldest, self->origin);
		// };
		return;
	}
	// self.state = STATE_MOVE;
	self.set (&qfields::state, G->TRUE_);
	// self.finaldest = targ.origin;
	self.set (&qfields::finaldest, E (targ)->origin);
	// if(self.finaldest == self.origin)
	if (qveq (self->finaldest, self->origin))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.endtime = self.ltime + 0.1;
		self.set (&qfields::endtime, self->ltime + 0.100000001f);
		// self.duration = 1;        // 1 / duration
		self.set (&qfields::duration, 1.0f);
		// self.cnt = time;          // start time
		self.set (&qfields::cnt, G->time);
		// self.dest2 = '0 0 0';     // delta
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.dest1 = self.origin; // original position
		self.set (&qfields::dest1, self->origin);
		// self.finaldest = self.origin;
		self.set (&qfields::finaldest, self->origin);
		// return;
		return;
	}
	// vdestdelta = self.finaldest - self.origin;
	vdestdelta = self->finaldest - self->origin;
	// len = vlen(vdestdelta);
	len = qbi::vlen (vdestdelta);
	// if(current.spawnflags & MOVETIME)
	if ((float)((int)E (current)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// traveltime = current.speed;
		traveltime = E (current)->speed;
		// else
		// if(current.speed>0)
	}
	else
	{
		if (E (current)->speed > 0.0f)
		{
			// self.speed = current.speed;
			self.set (&qfields::speed, E (current)->speed);
		}
		// if(!self.speed)
		if (!QI (self->speed))
		{
			// objerror("No speed is defined!");
			bi::objerror (qstr::no_speed_is_defined);
		}
		// traveltime = len / self.speed;
		traveltime = len / self->speed;
		// if(traveltime < 0.1)
	}
	if (traveltime < 0.100000001f)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.endtime = self.ltime + 0.1;
		self.set (&qfields::endtime, self->ltime + 0.100000001f);
		// if(targ.spawnflags & ANGLES)
		if ((float)((int)E (targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.angles = targ.angles;
			self.set (&qfields::angles, E (targ)->angles);
		}
		// return;
		return;
	}
	// div = 1 / traveltime;
	div = 1.0f / traveltime;
	// if(targ.spawnflags & ANGLES)
	if ((float)((int)E (targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.finalangle = SUB_NormalizeAngles(targ.angles);
		self.set (&qfields::finalangle, qc::SUB_NormalizeAngles (E (targ)->angles));
		// self.rotate = (targ.angles - self.angles) * div;
		self.set (&qfields::rotate, (E (targ)->angles - self->angles) * div);
	}
	// self.endtime = self.ltime + traveltime;
	self.set (&qfields::endtime, self->ltime + traveltime);
	// self.velocity = vdestdelta * div;
	self.set (&qfields::velocity, vdestdelta * div);
	// self.duration = div;      // 1 / duration
	self.set (&qfields::duration, div);
	// self.cnt = time;          // start time
	self.set (&qfields::cnt, G->time);
	// self.dest2 = vdestdelta;  // delta
	self.set (&qfields::dest2, vdestdelta);
	// self.dest1 = self.origin; // original position
	self.set (&qfields::dest1, self->origin);
	// };
}

// hip_rot.qc:649
void rotate_train_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_find);
	int targ;
	// self.state = STATE_FIND;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// LinkRotateTargets();
	qc::LinkRotateTargets (self);
	// targ = find(world, targetname, self.path);
	targ = bi::find (G->world, fld::targetname, self->path).ofs ();
	// if(targ.classname != "path_rotate")
	if (QI (QCPP_SNE (E (targ)->classname, qstr::path_rotate)))
	{
		// objerror("Next target is not path_rotate");
		bi::objerror (qstr::next_target_is_not_path_rotate);
	}
	// self.goalentity = targ;
	self.set (&qfields::goalentity, Ent (targ));
	// if(targ.spawnflags & ANGLES)
	if ((float)((int)E (targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.angles = targ.angles;
		self.set (&qfields::angles, E (targ)->angles);
		// self.finalangle = SUB_NormalizeAngles(targ.angles);
		self.set (&qfields::finalangle, qc::SUB_NormalizeAngles (E (targ)->angles));
	}
	// self.path = targ.target;
	self.set (&qfields::path, E (targ)->target);
	// setorigin(self, targ.origin);
	bi::setorigin (self, E (targ)->origin);
	// SetTargetOrigin();
	qc::SetTargetOrigin (self);
	// RotateTargetsFinal();
	qc::RotateTargetsFinal (self);
	// self.think1 = rotate_train_next;
	self.set (&qfields::think1, G->rotate_train_next);
	// if(!self.targetname)
	if (QCPP_SNOT (self->targetname))
	{
		// self.endtime = self.ltime + 0.1;
		self.set (&qfields::endtime, self->ltime + 0.100000001f);
		// else
		// self.endtime = 0;
	}
	else
	{
		self.set (&qfields::endtime, 0.0f);
		// self.duration = 1;        // 1 / duration
	}
	self.set (&qfields::duration, 1.0f);
	// self.cnt = time;          // start time
	self.set (&qfields::cnt, G->time);
	// self.dest2 = '0 0 0';     // delta
	self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.dest1 = self.origin; // original position
	self.set (&qfields::dest1, self->origin);
	// };
}

// hip_rot.qc:721
void rotate_train ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train);
	// objerror ("rotate_train entities should be changed to rotate_object with\nfunc_rotate_train controllers\n");
	bi::objerror (qstr::rotate_train_entities_should_be_changed);
	// };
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
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 100;
		self.set (&qfields::speed, 100.0f);
	}
	// if(!self.target)
	if (QCPP_SNOT (self->target))
	{
		// objerror ("rotate_train without a target");
		bi::objerror (qstr::rotate_train_without_a_target);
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
	// self.solid    = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = rotate_train_use;
	self.set (&qfields::use, G->rotate_train_use);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, self.mins, self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// self.endtime = self.ltime + 0.1;
	self.set (&qfields::endtime, self->ltime + 0.100000001f);
	// self.think = rotate_train_think;
	self.set (&qfields::think, G->rotate_train_think);
	// self.think1 = rotate_train_find;
	self.set (&qfields::think1, G->rotate_train_find);
	// self.state = STATE_FIND;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.duration = 1;        // 1 / duration
	self.set (&qfields::duration, 1.0f);
	// self.cnt = 0.1;           // start time
	self.set (&qfields::cnt, 0.100000001f);
	// self.dest2 = '0 0 0';     // delta
	self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.dest1 = self.origin; // original position
	self.set (&qfields::dest1, self->origin);
	// self.flags = self.flags | FL_ONGROUND;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_ONGROUND_));
	// };
}

// hip_rot.qc:797
void movewall_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::movewall_touch);
	// if(time < self.owner.attack_finished)
	if (G->time < E (E (G->self)->owner)->attack_finished)
	{
		// return;
		return;
	}
	// if(self.dmg)
	if (E (G->self)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.dmg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg);
		// self.owner.attack_finished = time + 0.5;
		Ent (E (G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
		// };
		return;
	}
	// else if(self.owner.dmg)
	if (E (E (G->self)->owner)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.owner.dmg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (E (G->self)->owner)->dmg);
		// self.owner.attack_finished = time + 0.5;
		Ent (E (G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
	}
	// };
}

// hip_rot.qc:814
void movewall_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::movewall_blocked);
	// if(time < self.owner.attack_finished)
	if (G->time < E (E (G->self)->owner)->attack_finished)
	{
		// return;
		return;
	}
	// self.owner.attack_finished = time + 0.5;
	Ent (E (G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
	// if(self.owner.classname == "func_rotate_door")
	if (QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::func_rotate_door))
	{
		// temp = self;
		// self = self.owner;
		const SelfScope selfScope (E (G->self)->owner);
		// rotate_door_group_reversedirection();
		qc::rotate_door_group_reversedirection ();
		// self = temp;
	}
	// if(self.dmg)
	if (E (G->self)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.dmg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg);
		// self.owner.attack_finished = time + 0.5;
		Ent (E (G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
		// };
		return;
	}
	// else if(self.owner.dmg)
	if (E (E (G->self)->owner)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.owner.dmg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (E (G->self)->owner)->dmg);
		// self.owner.attack_finished = time + 0.5;
		Ent (E (G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
	}
	// };
}

// hip_rot.qc:843
void movewall_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::movewall_think);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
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
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// if(self.spawnflags & NONBLOCKING)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.solid = SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// else
		// self.solid = SOLID_BSP;
	}
	else
	{
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.blocked = movewall_blocked;
		self.set (&qfields::blocked, G->movewall_blocked);
		// if(self.spawnflags & TOUCH)
	}
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.touch = movewall_touch;
		self.set (&qfields::touch, G->movewall_touch);
	}
	// setmodel(self,self.model);
	bi::setmodel (self, self->model);
	// if(!(self.spawnflags & VISIBLE))
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// self.model = string_null;
		self.set (&qfields::model, G->string_null);
	}
	// self.think = movewall_think;
	self.set (&qfields::think, G->movewall_think);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
}

/*QUAKED rotate_object (0 .5 .8) ?
This defines an object to be rotated.  Used as the target of func_rotate_door.
*/
// hip_rot.qc:891
void rotate_object (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_object);
	// self.classname = "rotate_object";
	self.set (&qfields::classname, qstr::rotate_object);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self,self.model);
	bi::setmodel (self, self->model);
	// setsize(self, self.mins, self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// };
}

// hip_rot.qc:908
void rotate_door_think2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_think2);
	[[maybe_unused]] float t;
	// t = time - self.ltime;
	t = G->time - E (G->self)->ltime;
	// self.ltime = time;
	game::self ().set (&qfields::ltime, G->time);
	// self.frame = 1 - self.frame;
	game::self ().set (&qfields::frame, 1.0f - E (G->self)->frame);
	// self.angles = self.dest;
	game::self ().set (&qfields::angles, E (G->self)->dest);
	// if(self.state == STATE_OPENING)
	if (E (G->self)->state == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.state = STATE_OPEN;
		game::self ().set (&qfields::state, G->AID_LAVA_NAILS_);
		// else
		// if(self.spawnflags & STAYOPEN)
	}
	else
	{
		if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// rotate_door_group_reversedirection();
			qc::rotate_door_group_reversedirection ();
			// return;
			return;
		}
		// self.state = STATE_CLOSED;
		game::self ().set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	}
	qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->noise3.bits ())), 1.0f, G->TRUE_);
	// self.think = SUB_Null;
	game::self ().set (&qfields::think, G->SUB_Null);
	// RotateTargetsFinal();
	qc::RotateTargetsFinal (game::self ());
	// };
}

// hip_rot.qc:940
void rotate_door_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_think);
	float t;
	// t = time - self.ltime;
	t = G->time - self->ltime;
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// if(time < self.endtime)
	if (G->time < self->endtime)
	{
		// self.angles = self.angles + (self.rotate * t);
		self.set (&qfields::angles, self->angles + (self->rotate * t));
		// RotateTargets();
		qc::RotateTargets (self);
		// else
		// self.angles = self.dest;
	}
	else
	{
		self.set (&qfields::angles, self->dest);
		// RotateTargets();
		qc::RotateTargets (self);
		// self.think = rotate_door_think2;
		self.set (&qfields::think, G->rotate_door_think2);
		// self.nextthink = time + 0.01;
	}
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// };
}

// hip_rot.qc:962
void rotate_door_reversedirection (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_reversedirection);
	float t0;
	glm::vec3 start, v0;
	// self.frame = 1 - self.frame;
	self.set (&qfields::frame, 1.0f - self->frame);
	// if(self.state == STATE_CLOSING)
	if (self->state == G->AID_PLASMA_)
	{
		// start = self.dest1;
		start = self->dest1;
		// self.dest = self.dest2;
		self.set (&qfields::dest, self->dest2);
		// self.state = STATE_OPENING;
		self.set (&qfields::state, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else
		// start = self.dest2;
	}
	else
	{
		start = self->dest2;
		// self.dest = self.dest1;
		self.set (&qfields::dest, self->dest1);
		// self.state = STATE_CLOSING;
		self.set (&qfields::state, G->AID_PLASMA_);
		// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	}
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	// self.rotate = (self.dest - start) * (1 / self.speed);
	v0 = (self->dest - start) * (1.0f / self->speed);
	self.set (&qfields::rotate, v0);
	// self.think = rotate_door_think;
	self.set (&qfields::think, G->rotate_door_think);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// self.endtime = time + self.speed - (self.endtime - time);
	t0 = (G->time + self->speed) - (self->endtime - G->time);
	self.set (&qfields::endtime, t0);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
}

// hip_rot.qc:991
void rotate_door_group_reversedirection ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_group_reversedirection);
	int name;
	// if(self.group != NULLSTR)
	if (QI (QCPP_SNE (E (G->self)->group, I (616))))
	{
		// name = self.group;
		name = E (G->self)->group.id ();
		// self = find(world, group, name);
		G->self = Ent (bi::find (G->world, fld::group, Str (name)).ofs ());
		// while(self)
		for (;;)
		{
			frame.loop ();
			if (!G->self)
			{
				return;
			}
			// rotate_door_reversedirection();
			qc::rotate_door_reversedirection (game::self ());
			// self = find(self, group, name);
			G->self = Ent (bi::find (G->self, fld::group, Str (name)).ofs ());
		}
		// }
	}
	// rotate_door_reversedirection();
	qc::rotate_door_reversedirection (game::self ());
	// };
}

// hip_rot.qc:1012
void rotate_door_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_use);
	glm::vec3 start, v0;
	// if((self.state != STATE_OPEN) && (self.state != STATE_CLOSED))
	if (self->state != G->AID_LAVA_NAILS_ && self->state != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// if(!self.cnt)
	if (!QI (self->cnt))
	{
		// self.cnt = 1;
		self.set (&qfields::cnt, 1.0f);
		// LinkRotateTargets();
		qc::LinkRotateTargets (self);
	}
	// self.frame = 1 - self.frame;
	self.set (&qfields::frame, 1.0f - self->frame);
	// if(self.state == STATE_CLOSED)
	if (self->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// start = self.dest1;
		start = self->dest1;
		// self.dest = self.dest2;
		self.set (&qfields::dest, self->dest2);
		// self.state = STATE_OPENING;
		self.set (&qfields::state, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else
		// start = self.dest2;
	}
	else
	{
		start = self->dest2;
		// self.dest = self.dest1;
		self.set (&qfields::dest, self->dest1);
		// self.state = STATE_CLOSING;
		self.set (&qfields::state, G->AID_PLASMA_);
		// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	}
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	// self.rotate = (self.dest - start) * (1 / self.speed);
	v0 = (self->dest - start) * (1.0f / self->speed);
	self.set (&qfields::rotate, v0);
	// self.think = rotate_door_think;
	self.set (&qfields::think, G->rotate_door_think);
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// self.endtime = time + self.speed;
	self.set (&qfields::endtime, G->time + self->speed);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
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
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/doors/airdoor1.wav", "sound/doors/airdoor2.wav", "sound/doors/basesec1.wav", "sound/doors/basesec2.wav") && VR_Has4("sou
	t0 = qc::VR_Has4 (qstr::sound_doors_airdoor1_wav,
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
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// if(!self.target)
	if (QCPP_SNOT (self->target))
	{
		// objerror("rotate_door without target.");
		bi::objerror (qstr::rotate_door_without_target);
	}
	// self.dest1 = '0 0 0';
	self.set (&qfields::dest1, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.dest2 = self.angles;
	self.set (&qfields::dest2, self->angles);
	// self.angles = self.dest1;
	self.set (&qfields::angles, self->dest1);
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 2;
		self.set (&qfields::speed, 2.0f);
	}
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// if(!self.dmg)
	if (!QI (self->dmg))
	{
		// self.dmg = 2;
		self.set (&qfields::dmg, 2.0f);
		// else if(self.dmg < 0)
	}
	else if (self->dmg < 0.0f)
	{
		// self.dmg = 0;
		self.set (&qfields::dmg, 0.0f);
	}
	// if(self.sounds == 0)
	if (self->sounds == 0.0f)
	{
		// self.sounds = 1;
		self.set (&qfields::sounds, 1.0f);
	}
	// if(self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// precache_sound("doors/latch2.wav");
		bi::precache_sound (qstr::doors_latch2_wav);
		// precache_sound("doors/winch2.wav");
		bi::precache_sound (qstr::doors_winch2_wav);
		// precache_sound("doors/drclos4.wav");
		bi::precache_sound (qstr::doors_drclos4_wav);
		// self.noise1 = "doors/latch2.wav";
		self.set (&qfields::noise1, qstr::doors_latch2_wav);
		// self.noise2 = "doors/winch2.wav";
		self.set (&qfields::noise2, qstr::doors_winch2_wav);
		// self.noise3 = "doors/drclos4.wav";
		self.set (&qfields::noise3, qstr::doors_drclos4_wav);
	}
	// if(self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// precache_sound("doors/airdoor1.wav");
		bi::precache_sound (qstr::doors_airdoor1_wav);
		// precache_sound("doors/airdoor2.wav");
		bi::precache_sound (qstr::doors_airdoor2_wav);
		// self.noise2 = "doors/airdoor1.wav";
		self.set (&qfields::noise2, qstr::doors_airdoor1_wav);
		// self.noise1 = "doors/airdoor2.wav";
		self.set (&qfields::noise1, qstr::doors_airdoor2_wav);
		// self.noise3 = "doors/airdoor2.wav";
		self.set (&qfields::noise3, qstr::doors_airdoor2_wav);
	}
	// if(self.sounds == 3)
	if (self->sounds == 3.0f)
	{
		// precache_sound("doors/basesec1.wav");
		bi::precache_sound (qstr::doors_basesec1_wav);
		// precache_sound("doors/basesec2.wav");
		bi::precache_sound (qstr::doors_basesec2_wav);
		// self.noise2 = "doors/basesec1.wav";
		self.set (&qfields::noise2, qstr::doors_basesec1_wav);
		// self.noise1 = "doors/basesec2.wav";
		self.set (&qfields::noise1, qstr::doors_basesec2_wav);
		// self.noise3 = "doors/basesec2.wav";
		self.set (&qfields::noise3, qstr::doors_basesec2_wav);
	}
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setsize(self, self.mins, self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// self.state = STATE_CLOSED;
	self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = rotate_door_use;
	self.set (&qfields::use, G->rotate_door_use);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void info_rotate ()
{
	float* const qg = qcvm->globals;
	qc::info_rotate (game::self ());
	QCPP_DONEG ();
}
void RotateTargets ()
{
	float* const qg = qcvm->globals;
	qc::RotateTargets (game::self ());
	QCPP_DONEG ();
}
void RotateTargetsFinal ()
{
	float* const qg = qcvm->globals;
	qc::RotateTargetsFinal (game::self ());
	QCPP_DONEG ();
}
void SetTargetOrigin ()
{
	float* const qg = qcvm->globals;
	qc::SetTargetOrigin (game::self ());
	QCPP_DONEG ();
}
void LinkRotateTargets ()
{
	float* const qg = qcvm->globals;
	qc::LinkRotateTargets (game::self ());
	QCPP_DONEG ();
}
void SetDamageOnTargets ()
{
	float* const qg = qcvm->globals;
	qc::SetDamageOnTargets (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void rotate_entity_think ()
{
	float* const qg = qcvm->globals;
	qc::rotate_entity_think (game::self ());
	QCPP_DONEG ();
}
void rotate_entity_use ()
{
	float* const qg = qcvm->globals;
	qc::rotate_entity_use (game::self ());
	QCPP_DONEG ();
}
void rotate_entity_firstthink ()
{
	float* const qg = qcvm->globals;
	qc::rotate_entity_firstthink (game::self ());
	QCPP_DONEG ();
}
void func_rotate_entity ()
{
	float* const qg = qcvm->globals;
	qc::func_rotate_entity (game::self ());
	QCPP_DONEG ();
}
void path_rotate ()
{
	float* const qg = qcvm->globals;
	qc::path_rotate (game::self ());
	QCPP_DONEG ();
}
void rotate_train_think ()
{
	float* const qg = qcvm->globals;
	qc::rotate_train_think ();
	QCPP_DONEG ();
}
void rotate_train_use ()
{
	float* const qg = qcvm->globals;
	qc::rotate_train_use ();
	QCPP_DONEG ();
}
void rotate_train_wait ()
{
	float* const qg = qcvm->globals;
	qc::rotate_train_wait (game::self ());
	QCPP_DONEG ();
}
void rotate_train_stop ()
{
	float* const qg = qcvm->globals;
	qc::rotate_train_stop (game::self ());
	QCPP_DONEG ();
}
void rotate_train_next ()
{
	float* const qg = qcvm->globals;
	qc::rotate_train_next ();
	QCPP_DONEG ();
}
void rotate_train_find ()
{
	float* const qg = qcvm->globals;
	qc::rotate_train_find (game::self ());
	QCPP_DONEG ();
}
void rotate_train ()
{
	float* const qg = qcvm->globals;
	qc::rotate_train ();
	QCPP_DONEG ();
}
void func_rotate_train ()
{
	float* const qg = qcvm->globals;
	qc::func_rotate_train (game::self ());
	QCPP_DONEG ();
}
void movewall_touch ()
{
	float* const qg = qcvm->globals;
	qc::movewall_touch ();
	QCPP_DONEG ();
}
void movewall_blocked ()
{
	float* const qg = qcvm->globals;
	qc::movewall_blocked ();
	QCPP_DONEG ();
}
void movewall_think ()
{
	float* const qg = qcvm->globals;
	qc::movewall_think (game::self ());
	QCPP_DONEG ();
}
void func_movewall ()
{
	float* const qg = qcvm->globals;
	qc::func_movewall (game::self ());
	QCPP_DONEG ();
}
void rotate_object ()
{
	float* const qg = qcvm->globals;
	qc::rotate_object (game::self ());
	QCPP_DONEG ();
}
void rotate_door_think2 ()
{
	float* const qg = qcvm->globals;
	qc::rotate_door_think2 ();
	QCPP_DONEG ();
}
void rotate_door_think ()
{
	float* const qg = qcvm->globals;
	qc::rotate_door_think (game::self ());
	QCPP_DONEG ();
}
void rotate_door_reversedirection ()
{
	float* const qg = qcvm->globals;
	qc::rotate_door_reversedirection (game::self ());
	QCPP_DONEG ();
}
void rotate_door_group_reversedirection ()
{
	float* const qg = qcvm->globals;
	qc::rotate_door_group_reversedirection ();
	QCPP_DONEG ();
}
void rotate_door_use ()
{
	float* const qg = qcvm->globals;
	qc::rotate_door_use (game::self ());
	QCPP_DONEG ();
}
void func_rotate_door ()
{
	float* const qg = qcvm->globals;
	qc::func_rotate_door (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
