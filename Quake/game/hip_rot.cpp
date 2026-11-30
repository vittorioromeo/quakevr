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
constexpr int makevectors = 2;
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_sound = 18;
constexpr int objerror = 10;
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
using game::FnFrame;
using game::Ent;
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
void info_rotate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_rotate, 6);
	const Ent self = game::self ();
	// self.nextthink = time + 2;
	self.set (&qfields::nextthink, G->time + 2.0f);
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// };
}

// hip_rot.qc:58
void RotateTargets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::RotateTargets, 2);
	const Ent self = game::self ();
	int ent;
	glm::vec3 vx, vy, vz, org, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ent = find(world, targetname, self.target);
	ent = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
	// while(ent)
	for (;;)
	{
		frame.loop (1);
		if (!ent) break;
		// if(ent.rotate_type == OBJECT_SETORIGIN)
		if (E(ent)->rotate_type == G->VR_ATT_DAGGER_)
		{
			// org = ent.oldorigin;
			org = E(ent)->oldorigin;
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
			QBUILTIN(qb::setorigin, ent, E(ent)->neworigin + self->origin);
			// else if(ent.rotate_type == OBJECT_ROTATE)
		}
		else if (E(ent)->rotate_type == G->cVR_OffHand)
		{
			// ent.angles = self.angles;
			Ent (ent).set (&qfields::angles, self->angles);
			// org = ent.oldorigin;
			org = E(ent)->oldorigin;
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
			QBUILTIN(qb::setorigin, ent, E(ent)->neworigin + self->origin);
			// else
			// org = ent.oldorigin;
		}
		else
		{
			org = E(ent)->oldorigin;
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
			Ent (ent).set (&qfields::neworigin, v0 + (E(ent)->neworigin - E(ent)->oldorigin));
			// ent.velocity = (ent.neworigin-ent.origin)*25;
			Ent (ent).set (&qfields::velocity, (E(ent)->neworigin - E(ent)->origin) * 25.0f);
			// ent = find(ent, targetname, self.target);
		}
		ent = QBUILTINI(qb::find, ent, fld::targetname, self->target.bits ());
	}
	// }
	// };
}

// hip_rot.qc:107
void RotateTargetsFinal ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::RotateTargetsFinal, 4);
	const Ent self = game::self ();
	int ent;
	// ent = find(world, targetname, self.target);
	ent = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
	// while(ent)
	for (;;)
	{
		frame.loop (1);
		if (!ent) break;
		// ent.velocity = '0 0 0';
		Ent (ent).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// if(ent.rotate_type == OBJECT_ROTATE)
		if (E(ent)->rotate_type == G->cVR_OffHand)
		{
			// ent.angles = self.angles;
			Ent (ent).set (&qfields::angles, self->angles);
		}
		// ent = find(ent, targetname, self.target);
		ent = QBUILTINI(qb::find, ent, fld::targetname, self->target.bits ());
	}
	// }
	// };
}

// hip_rot.qc:123
void SetTargetOrigin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetTargetOrigin, 4);
	const Ent self = game::self ();
	int ent;
	glm::vec3 v0;
	// ent = find(world, targetname, self.target);
	ent = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
	// while(ent)
	for (;;)
	{
		frame.loop (1);
		if (!ent) break;
		// if(ent.rotate_type == OBJECT_MOVEWALL)
		if (E(ent)->rotate_type == G->TRUE_)
		{
			// setorigin(ent, self.origin - self.oldorigin +
			v0 = self->origin - self->oldorigin;
			// (ent.neworigin - ent.oldorigin));
			QBUILTIN(qb::setorigin, ent, v0 + (E(ent)->neworigin - E(ent)->oldorigin));
			// else
			// setorigin(ent, ent.neworigin + self.origin);
		}
		else
		{
			QBUILTIN(qb::setorigin, ent, E(ent)->neworigin + self->origin);
			// ent = find(ent, targetname, self.target);
		}
		ent = QBUILTINI(qb::find, ent, fld::targetname, self->target.bits ());
	}
	// }
	// };
}

// hip_rot.qc:143
void LinkRotateTargets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::LinkRotateTargets, 7);
	const Ent self = game::self ();
	int ent;
	glm::vec3 v0;
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// ent = find(world, targetname, self.target);
	ent = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
	// while(ent)
	for (;;)
	{
		frame.loop (1);
		if (!ent) break;
		// if(ent.classname == "rotate_object")
		if (QCPP_SEQ(E(ent)->classname, QSTR(62266, "rotate_object")))
		{
			// ent.rotate_type = OBJECT_ROTATE;
			Ent (ent).set (&qfields::rotate_type, 0.0f);
			// ent.oldorigin = ent.origin - self.oldorigin;
			Ent (ent).set (&qfields::oldorigin, E(ent)->origin - self->oldorigin);
			// ent.neworigin = ent.origin - self.oldorigin;
			Ent (ent).set (&qfields::neworigin, E(ent)->origin - self->oldorigin);
			// ent.owner = self;
			Ent (ent).set (&qfields::owner, G->self);
			// else if(ent.classname == "func_movewall")
		}
		else if (QCPP_SEQ(E(ent)->classname, QSTR(62267, "func_movewall")))
		{
			// ent.rotate_type = OBJECT_MOVEWALL;
			Ent (ent).set (&qfields::rotate_type, G->TRUE_);
			// tempvec = (ent.absmin + ent.absmax) * 0.5;
			v0 = (E(ent)->absmin + E(ent)->absmax) * 0.5f;
			// ent.oldorigin = tempvec - self.oldorigin;
			Ent (ent).set (&qfields::oldorigin, v0 - self->oldorigin);
			// ent.neworigin = ent.oldorigin;
			Ent (ent).set (&qfields::neworigin, E(ent)->oldorigin);
			// ent.owner = self;
			Ent (ent).set (&qfields::owner, G->self);
			// else
			// ent.rotate_type = OBJECT_SETORIGIN;
		}
		else
		{
			Ent (ent).set (&qfields::rotate_type, G->VR_ATT_DAGGER_);
			// ent.oldorigin = ent.origin - self.oldorigin;
			Ent (ent).set (&qfields::oldorigin, E(ent)->origin - self->oldorigin);
			// ent.neworigin = ent.origin - self.oldorigin;
			Ent (ent).set (&qfields::neworigin, E(ent)->origin - self->oldorigin);
			// ent = find(ent, targetname, self.target);
		}
		ent = QBUILTINI(qb::find, ent, fld::targetname, self->target.bits ());
	}
	// }
	// };
}

// hip_rot.qc:177
void SetDamageOnTargets (float amount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetDamageOnTargets, 4);
	const Ent self = game::self ();
	int ent;
	// ent = find(world, targetname, self.target);
	ent = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
	// while(ent)
	for (;;)
	{
		frame.loop (1);
		if (!ent) break;
		// if(ent.classname == "trigger_hurt")
		if (QCPP_SEQ(E(ent)->classname, QSTR(62268, "trigger_hurt")))
		{
			// hurt_setdamage(ent, amount);
			qc::hurt_setdamage(ent, amount);
			// else if(ent.classname == "func_movewall")
		}
		else if (QCPP_SEQ(E(ent)->classname, QSTR(62267, "func_movewall")))
		{
			// ent.dmg = amount;
			Ent (ent).set (&qfields::dmg, amount);
		}
		// ent = find(ent, targetname, self.target);
		ent = QBUILTINI(qb::find, ent, fld::targetname, self->target.bits ());
	}
	// }
	// };
}

// hip_rot.qc:203
void rotate_entity_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_entity_think, 7);
	const Ent self = game::self ();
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
			qc::RotateTargetsFinal();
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
	QSETV(OFS_RETURN, qc::SUB_NormalizeAngles(self->angles));
	self.set (&qfields::angles, QV(OFS_RETURN));
	// RotateTargets();
	qc::RotateTargets();
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// hip_rot.qc:242
void rotate_entity_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_entity_use, 7);
	const Ent self = game::self ();
	// self.frame = 1 - self.frame;
	self.set (&qfields::frame, 1.0f - self->frame);
	// if(self.state == STATE_ACTIVE)
	if (self->state == G->cVR_OffHand)
	{
		// if(self.spawnflags & TOGGLE)
		if (!((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)) goto s375742;
		// if(self.speed)
		if (self->speed != 0.0f)
		{
			// self.count = 1;
			self.set (&qfields::count, 1.0f);
			// self.state = STATE_SLOWINGDOWN;
			self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else
			goto s375742;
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
			goto s375742;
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
		if (!((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)) goto s375742;
		// self.state = STATE_SLOWINGDOWN;
		self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// self.state = STATE_SPEEDINGUP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
s375742:
}

// hip_rot.qc:291
void rotate_entity_firstthink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_entity_firstthink, 1);
	const Ent self = game::self ();
	// LinkRotateTargets();
	qc::LinkRotateTargets();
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
void func_rotate_entity ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_rotate_entity, 7);
	const Ent self = game::self ();
	// self.solid    = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, self->mins, self->maxs);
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
void path_rotate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::path_rotate, 3);
	const Ent self = game::self ();
	// if(self.noise != NULLSTR)
	if (QI(QCPP_SNE(self->noise, I(616))))
	{
		// precache_sound(self.noise);
		QBUILTIN(qb::precache_sound, self->noise.bits ());
	}
	// if(self.noise1 != NULLSTR)
	if (QI(QCPP_SNE(self->noise1, I(616))))
	{
		// precache_sound(self.noise1);
		QBUILTIN(qb::precache_sound, self->noise1.bits ());
	}
	// };
}

// hip_rot.qc:388
void rotate_train_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_think, 7);
	float t, timeelapsed, t0, t1;
	// t = time - self.ltime;
	t = G->time - E(G->self)->ltime;
	// self.ltime = time;
	game::self ().set (&qfields::ltime, G->time);
	// if((self.endtime) && (time >= self.endtime))
	t0 = E(G->self)->endtime;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = G->time >= E(G->self)->endtime;
	}
	if (t0 && t1)
	{
		// self.endtime = 0;
		game::self ().set (&qfields::endtime, 0.0f);
		// if(self.state == STATE_MOVE)
		if (E(G->self)->state == G->TRUE_)
		{
			// setorigin(self, self.finaldest);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->finaldest);
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		// if(self.think1)
		if (E(G->self)->think1)
		{
			// self.think1();
			QCALLD(E(G->self)->think1);
		}
		// else
		// timeelapsed = (time - self.cnt) * self.duration;
	}
	else
	{
		timeelapsed = (G->time - E(G->self)->cnt) * E(G->self)->duration;
		// if(timeelapsed > 1)
		if (timeelapsed > 1.0f)
		{
			// timeelapsed = 1;
			timeelapsed = 1.0f;
		}
		// setorigin(self, self.dest1 + (self.dest2 * timeelapsed));
		QBUILTIN(qb::setorigin, G->self, E(G->self)->dest1 + (E(G->self)->dest2 * timeelapsed));
		// self.angles = self.angles + (self.rotate * t);
	}
	game::self ().set (&qfields::angles, E(G->self)->angles + (E(G->self)->rotate * t));
	// self.angles = SUB_NormalizeAngles(self.angles);
	QSETV(OFS_RETURN, qc::SUB_NormalizeAngles(E(G->self)->angles));
	QSETV3(G->self, fld::angles, 375850, QV(OFS_RETURN));
	// RotateTargets();
	qc::RotateTargets();
	// self.nextthink = time + 0.02;
	game::self ().set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// hip_rot.qc:423
void rotate_train_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_use, 3);
	// if(self.think1 != rotate_train_find)
	if (E(G->self)->think1 != G->rotate_train_find)
	{
		// if(self.velocity != '0 0 0')
		if (qvne(E(G->self)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// return;        // already activated
			return;
		}
		// if(self.think1)
		if (E(G->self)->think1)
		{
			// self.think1();
			QCALLD(E(G->self)->think1);
		}
		// };
	}
}

// hip_rot.qc:436
void rotate_train_wait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_wait, 6);
	const Ent self = game::self ();
	int t0;
	// self.state = STATE_WAIT;
	self.set (&qfields::state, 0.0f);
	// if(self.goalentity.noise != NULLSTR)
	if (QI(QCPP_SNE(E(self->goalentity)->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.goalentity.noise, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(self->goalentity)->noise.bits ()), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
		// if(self.goalentity.spawnflags & ANGLES)
	}
	if ((float)((int)E(self->goalentity)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		self.set (&qfields::angles, self->finalangle);
	}
	// if(self.goalentity.spawnflags & NO_ROTATE)
	if ((float)((int)E(self->goalentity)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// self.endtime = self.ltime + self.goalentity.wait;
	t0 = QI(self->ltime + E(self->goalentity)->wait);
	self.set (&qfields::endtime, QF(t0));
	// self.think1 = rotate_train_next;
	self.set (&qfields::think1, G->rotate_train_next);
	// };
}

// hip_rot.qc:461
void rotate_train_stop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_stop, 6);
	const Ent self = game::self ();
	// self.state = STATE_STOP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// if(self.goalentity.noise != NULLSTR)
	if (QI(QCPP_SNE(E(self->goalentity)->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.goalentity.noise, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(self->goalentity)->noise.bits ()), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
		// if(self.goalentity.spawnflags & ANGLES)
	}
	if ((float)((int)E(self->goalentity)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		self.set (&qfields::angles, self->finalangle);
	}
	// if(self.goalentity.spawnflags & NO_ROTATE)
	if ((float)((int)E(self->goalentity)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3(0.0f, 0.0f, 0.0f));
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
	const FnFrame frame (fnum::rotate_train_next, 7);
	const Ent self = game::self ();
	float len, traveltime, div;
	int targ, current, t0;
	glm::vec3 vdestdelta;
	// self.state = STATE_NEXT;
	self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// current = self.goalentity;
	current = self->goalentity.ofs ();
	// targ = find(world, targetname, self.path);
	targ = QBUILTINI(qb::find, G->world, fld::targetname, self->path.bits ());
	// if(targ.classname != "path_rotate")
	if (QI(QCPP_SNE(E(targ)->classname, QSTR(62269, "path_rotate"))))
	{
		// objerror("Next target is not path_rotate");
		QBUILTIN(qb::objerror, QSTR(62270, "Next target is not path_rotate"));
	}
	// if(self.goalentity.noise1 != NULLSTR)
	if (QI(QCPP_SNE(E(self->goalentity)->noise1, I(616))))
	{
		// self.noise1 = self.goalentity.noise1;
		self.set (&qfields::noise1, E(self->goalentity)->noise1);
	}
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
	// self.goalentity = targ;
	self.set (&qfields::goalentity, Ent (targ));
	// self.path = targ.target;
	self.set (&qfields::path, E(targ)->target);
	// if(!self.path)
	if (QCPP_SNOT(self->path))
	{
		// objerror ("rotate_train_next: no next target");
		QBUILTIN(qb::objerror, QSTR(62271, "rotate_train_next: no next target"));
	}
	// if(targ.spawnflags & STOP)
	if ((float)((int)E(targ)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.think1 = rotate_train_stop;
		self.set (&qfields::think1, G->rotate_train_stop);
		// else if(targ.wait)
	}
	else if (E(targ)->wait != 0.0f)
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
	if (QI(QCPP_SNE(E(current)->event, I(616))))
	{
		// temp = self.target;
		t0 = self->target.id ();
		// self.target = current.event;
		self.set (&qfields::target, E(current)->event);
		// self.message = current.message;
		self.set (&qfields::message, E(current)->message);
		// SUB_UseTargets();
		qc::SUB_UseTargets();
		// self.target = temp;
		self.set (&qfields::target, game::Str (t0));
		// self.message = string_null;
		self.set (&qfields::message, G->string_null);
	}
	// if(current.spawnflags & ANGLES)
	if ((float)((int)E(current)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		self.set (&qfields::angles, self->finalangle);
	}
	// if(current.spawnflags & ROTATION)
	if ((float)((int)E(current)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.rotate = current.rotate;
		self.set (&qfields::rotate, E(current)->rotate);
	}
	// if(current.spawnflags & DAMAGE)
	if ((float)((int)E(current)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.dmg = current.dmg;
		self.set (&qfields::dmg, E(current)->dmg);
	}
	// if(current.spawnflags & SET_DAMAGE)
	if ((float)((int)E(current)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// SetDamageOnTargets(current.dmg);
		qc::SetDamageOnTargets(E(current)->dmg);
	}
	// if(current.speed == -1)
	if (E(current)->speed == -1.0f)
	{
		// setorigin(self, targ.origin);
		QBUILTIN(qb::setorigin, G->self, E(targ)->origin);
		// self.endtime = self.ltime + 0.01;
		self.set (&qfields::endtime, self->ltime + 0.00999999978f);
		// SetTargetOrigin();
		qc::SetTargetOrigin();
		// if(targ.spawnflags & ANGLES)
		if ((float)((int)E(targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.angles = targ.angles;
			self.set (&qfields::angles, E(targ)->angles);
		}
		// self.duration = 1;         // 1 / duration
		self.set (&qfields::duration, 1.0f);
		// self.cnt = time;           // start time
		self.set (&qfields::cnt, G->time);
		// self.dest2 = '0 0 0';      // delta
		self.set (&qfields::dest2, glm::vec3(0.0f, 0.0f, 0.0f));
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
	self.set (&qfields::finaldest, E(targ)->origin);
	// if(self.finaldest == self.origin)
	if (qveq(self->finaldest, self->origin))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.endtime = self.ltime + 0.1;
		self.set (&qfields::endtime, self->ltime + 0.100000001f);
		// self.duration = 1;        // 1 / duration
		self.set (&qfields::duration, 1.0f);
		// self.cnt = time;          // start time
		self.set (&qfields::cnt, G->time);
		// self.dest2 = '0 0 0';     // delta
		self.set (&qfields::dest2, glm::vec3(0.0f, 0.0f, 0.0f));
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
	len = qbi::vlen(vdestdelta);
	// if(current.spawnflags & MOVETIME)
	if ((float)((int)E(current)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// traveltime = current.speed;
		traveltime = E(current)->speed;
		// else
		// if(current.speed>0)
	}
	else
	{
		if (E(current)->speed > 0.0f)
		{
			// self.speed = current.speed;
			self.set (&qfields::speed, E(current)->speed);
		}
		// if(!self.speed)
		if (!QI(self->speed))
		{
			// objerror("No speed is defined!");
			QBUILTIN(qb::objerror, QSTR(54046, "No speed is defined!"));
		}
		// traveltime = len / self.speed;
		traveltime = len / self->speed;
		// if(traveltime < 0.1)
	}
	if (traveltime < 0.100000001f)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.endtime = self.ltime + 0.1;
		self.set (&qfields::endtime, self->ltime + 0.100000001f);
		// if(targ.spawnflags & ANGLES)
		if ((float)((int)E(targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.angles = targ.angles;
			self.set (&qfields::angles, E(targ)->angles);
		}
		// return;
		return;
	}
	// div = 1 / traveltime;
	div = 1.0f / traveltime;
	// if(targ.spawnflags & ANGLES)
	if ((float)((int)E(targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.finalangle = SUB_NormalizeAngles(targ.angles);
		QSETV(OFS_RETURN, qc::SUB_NormalizeAngles(E(targ)->angles));
		self.set (&qfields::finalangle, QV(OFS_RETURN));
		// self.rotate = (targ.angles - self.angles) * div;
		self.set (&qfields::rotate, (E(targ)->angles - self->angles) * div);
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
void rotate_train_find ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train_find, 3);
	const Ent self = game::self ();
	int targ;
	// self.state = STATE_FIND;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// LinkRotateTargets();
	qc::LinkRotateTargets();
	// targ = find(world, targetname, self.path);
	targ = QBUILTINI(qb::find, G->world, fld::targetname, self->path.bits ());
	// if(targ.classname != "path_rotate")
	if (QI(QCPP_SNE(E(targ)->classname, QSTR(62269, "path_rotate"))))
	{
		// objerror("Next target is not path_rotate");
		QBUILTIN(qb::objerror, QSTR(62270, "Next target is not path_rotate"));
	}
	// self.goalentity = targ;
	self.set (&qfields::goalentity, Ent (targ));
	// if(targ.spawnflags & ANGLES)
	if ((float)((int)E(targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.angles = targ.angles;
		self.set (&qfields::angles, E(targ)->angles);
		// self.finalangle = SUB_NormalizeAngles(targ.angles);
		QSETV(OFS_RETURN, qc::SUB_NormalizeAngles(E(targ)->angles));
		self.set (&qfields::finalangle, QV(OFS_RETURN));
	}
	// self.path = targ.target;
	self.set (&qfields::path, E(targ)->target);
	// setorigin(self, targ.origin);
	QBUILTIN(qb::setorigin, G->self, E(targ)->origin);
	// SetTargetOrigin();
	qc::SetTargetOrigin();
	// RotateTargetsFinal();
	qc::RotateTargetsFinal();
	// self.think1 = rotate_train_next;
	self.set (&qfields::think1, G->rotate_train_next);
	// if(!self.targetname)
	if (QCPP_SNOT(self->targetname))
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
	self.set (&qfields::dest2, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.dest1 = self.origin; // original position
	self.set (&qfields::dest1, self->origin);
	// };
}

// hip_rot.qc:721
void rotate_train ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_train, 2);
	// objerror ("rotate_train entities should be changed to rotate_object with\nfunc_rotate_train controllers\n");
	I(OFS_PARM0) = QSTR(62272, "rotate_train entities should be changed to rotate_object wit...");
	QCPP_BUILTIN(376241, 1, 10); // objerror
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
void func_rotate_train ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_rotate_train, 2);
	const Ent self = game::self ();
	// if(!self.speed)
	if (!QI(self->speed))
	{
		// self.speed = 100;
		self.set (&qfields::speed, 100.0f);
	}
	// if(!self.target)
	if (QCPP_SNOT(self->target))
	{
		// objerror ("rotate_train without a target");
		QBUILTIN(qb::objerror, QSTR(62273, "rotate_train without a target"));
	}
	// if(!self.noise)
	if (QCPP_SNOT(self->noise))
	{
		// if(self.sounds == 0)
		if (self->sounds == 0.0f)
		{
			// self.noise = ("misc/null.wav");
			self.set (&qfields::noise, game::Str (QSTR(54326, "misc/null.wav")));
		}
		// if(self.sounds == 1)
		if (self->sounds == 1.0f)
		{
			// self.noise = ("plats/train2.wav");
			self.set (&qfields::noise, game::Str (QSTR(56767, "plats/train2.wav")));
		}
		// if(!self.noise1)
	}
	if (QCPP_SNOT(self->noise1))
	{
		// if(self.sounds == 0)
		if (self->sounds == 0.0f)
		{
			// self.noise1 = ("misc/null.wav");
			self.set (&qfields::noise1, game::Str (QSTR(54326, "misc/null.wav")));
		}
		// if(self.sounds == 1)
		if (self->sounds == 1.0f)
		{
			// self.noise1 = ("plats/train1.wav");
			self.set (&qfields::noise1, game::Str (QSTR(56768, "plats/train1.wav")));
		}
		// precache_sound(self.noise);
	}
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// precache_sound(self.noise1);
	QBUILTIN(qb::precache_sound, self->noise1.bits ());
	// self.cnt = 1;
	self.set (&qfields::cnt, 1.0f);
	// self.solid    = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = rotate_train_use;
	self.set (&qfields::use, G->rotate_train_use);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, self->mins, self->maxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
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
	self.set (&qfields::dest2, glm::vec3(0.0f, 0.0f, 0.0f));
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
	const FnFrame frame (fnum::movewall_touch, 4);
	// if(time < self.owner.attack_finished)
	if (G->time < E(E(G->self)->owner)->attack_finished)
	{
		// return;
		return;
	}
	// if(self.dmg)
	if (E(G->self)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.dmg);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), E(G->self)->dmg);
		// self.owner.attack_finished = time + 0.5;
		Ent (E(G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
		// };
		return;
	}
	// else if(self.owner.dmg)
	if (E(E(G->self)->owner)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.owner.dmg);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), E(E(G->self)->owner)->dmg);
		// self.owner.attack_finished = time + 0.5;
		Ent (E(G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
	}
	// };
}

// hip_rot.qc:814
void movewall_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::movewall_blocked, 4);
	int t0;
	// if(time < self.owner.attack_finished)
	if (G->time < E(E(G->self)->owner)->attack_finished)
	{
		// return;
		return;
	}
	// self.owner.attack_finished = time + 0.5;
	Ent (E(G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
	// if(self.owner.classname == "func_rotate_door")
	if (QCPP_SEQ(E(E(G->self)->owner)->classname, QSTR(62274, "func_rotate_door")))
	{
		// temp = self;
		t0 = G->self.ofs ();
		// self = self.owner;
		G->self = E(G->self)->owner;
		// rotate_door_group_reversedirection();
		qc::rotate_door_group_reversedirection();
		// self = temp;
		G->self = Ent (t0);
	}
	// if(self.dmg)
	if (E(G->self)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.dmg);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), E(G->self)->dmg);
		// self.owner.attack_finished = time + 0.5;
		Ent (E(G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
		// };
		return;
	}
	// else if(self.owner.dmg)
	if (E(E(G->self)->owner)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.owner.dmg);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), E(E(G->self)->owner)->dmg);
		// self.owner.attack_finished = time + 0.5;
		Ent (E(G->self)->owner).set (&qfields::attack_finished, G->time + 0.5f);
	}
	// };
}

// hip_rot.qc:843
void movewall_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::movewall_think, 6);
	const Ent self = game::self ();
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
void func_movewall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_movewall, 8);
	const Ent self = game::self ();
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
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
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// if(!(self.spawnflags & VISIBLE))
	if (!QI((float)((int)self->spawnflags & (int)G->TRUE_)))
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
void rotate_object ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_object, 9);
	const Ent self = game::self ();
	// self.classname = "rotate_object";
	self.set (&qfields::classname, game::Str (QSTR(62266, "rotate_object")));
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, self->mins, self->maxs);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// };
}

// hip_rot.qc:908
void rotate_door_think2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_think2, 14);
	[[maybe_unused]] float t;
	// t = time - self.ltime;
	t = G->time - E(G->self)->ltime;
	// self.ltime = time;
	game::self ().set (&qfields::ltime, G->time);
	// self.frame = 1 - self.frame;
	game::self ().set (&qfields::frame, 1.0f - E(G->self)->frame);
	// self.angles = self.dest;
	game::self ().set (&qfields::angles, E(G->self)->dest);
	// if(self.state == STATE_OPENING)
	if (E(G->self)->state == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.state = STATE_OPEN;
		game::self ().set (&qfields::state, G->AID_LAVA_NAILS_);
		// else
		// if(self.spawnflags & STAYOPEN)
	}
	else
	{
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// rotate_door_group_reversedirection();
			qc::rotate_door_group_reversedirection();
			// return;
			return;
		}
		// self.state = STATE_CLOSED;
		game::self ().set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	}
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->noise3.bits ()), 1.0f, G->TRUE_);
	// self.think = SUB_Null;
	game::self ().set (&qfields::think, G->SUB_Null);
	// RotateTargetsFinal();
	qc::RotateTargetsFinal();
	// };
}

// hip_rot.qc:940
void rotate_door_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_think, 7);
	const Ent self = game::self ();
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
		qc::RotateTargets();
		// else
		// self.angles = self.dest;
	}
	else
	{
		self.set (&qfields::angles, self->dest);
		// RotateTargets();
		qc::RotateTargets();
		// self.think = rotate_door_think2;
		self.set (&qfields::think, G->rotate_door_think2);
		// self.nextthink = time + 0.01;
	}
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// };
}

// hip_rot.qc:962
void rotate_door_reversedirection ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_reversedirection, 7);
	const Ent self = game::self ();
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
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise2.bits ()), 1.0f, G->TRUE_);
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
	const FnFrame frame (fnum::rotate_door_group_reversedirection, 3);
	int name;
	// if(self.group != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->group, I(616))))
	{
		// name = self.group;
		name = E(G->self)->group.id ();
		// self = find(world, group, name);
		G->self = Ent (QBUILTINI(qb::find, G->world, fld::group, name));
		// while(self)
		for (;;)
		{
			frame.loop (1);
			if (!G->self) goto s376594;
			// rotate_door_reversedirection();
			qc::rotate_door_reversedirection();
			// self = find(self, group, name);
			G->self = Ent (QBUILTINI(qb::find, G->self, fld::group, name));
		}
		// }
	}
	// rotate_door_reversedirection();
	qc::rotate_door_reversedirection();
	// };
s376594:
}

// hip_rot.qc:1012
void rotate_door_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rotate_door_use, 3);
	const Ent self = game::self ();
	glm::vec3 start, v0;
	// if((self.state != STATE_OPEN) && (self.state != STATE_CLOSED))
	if (self->state != G->AID_LAVA_NAILS_ && self->state != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// if(!self.cnt)
	if (!QI(self->cnt))
	{
		// self.cnt = 1;
		self.set (&qfields::cnt, 1.0f);
		// LinkRotateTargets();
		qc::LinkRotateTargets();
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
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise2.bits ()), 1.0f, G->TRUE_);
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
void func_rotate_door ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_rotate_door, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/doors/airdoor1.wav", "sound/doors/airdoor2.wav", "sound/doors/basesec1.wav", "sound/doors/basesec2.wav") && VR_Has4("sou
	t0 = qc::VR_Has4(QSTR(62275, "sound/doors/airdoor1.wav"), QSTR(62276, "sound/doors/airdoor2.wav"), QSTR(62277, "sound/doors/basesec1.wav"), QSTR(62278, "sound/doors/basesec2.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62279, "sound/doors/drclos4.wav"), QSTR(62280, "sound/doors/latch2.wav"), QSTR(62281, "sound/doors/winch2.wav"), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// if(!self.target)
	if (QCPP_SNOT(self->target))
	{
		// objerror("rotate_door without target.");
		QBUILTIN(qb::objerror, QSTR(62282, "rotate_door without target."));
	}
	// self.dest1 = '0 0 0';
	self.set (&qfields::dest1, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.dest2 = self.angles;
	self.set (&qfields::dest2, self->angles);
	// self.angles = self.dest1;
	self.set (&qfields::angles, self->dest1);
	// if(!self.speed)
	if (!QI(self->speed))
	{
		// self.speed = 2;
		self.set (&qfields::speed, 2.0f);
	}
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// if(!self.dmg)
	if (!QI(self->dmg))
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
		QBUILTIN(qb::precache_sound, QSTR(56708, "doors/latch2.wav"));
		// precache_sound("doors/winch2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56709, "doors/winch2.wav"));
		// precache_sound("doors/drclos4.wav");
		QBUILTIN(qb::precache_sound, QSTR(55537, "doors/drclos4.wav"));
		// self.noise1 = "doors/latch2.wav";
		self.set (&qfields::noise1, game::Str (QSTR(56708, "doors/latch2.wav")));
		// self.noise2 = "doors/winch2.wav";
		self.set (&qfields::noise2, game::Str (QSTR(56709, "doors/winch2.wav")));
		// self.noise3 = "doors/drclos4.wav";
		self.set (&qfields::noise3, game::Str (QSTR(55537, "doors/drclos4.wav")));
	}
	// if(self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// precache_sound("doors/airdoor1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56710, "doors/airdoor1.wav"));
		// precache_sound("doors/airdoor2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56711, "doors/airdoor2.wav"));
		// self.noise2 = "doors/airdoor1.wav";
		self.set (&qfields::noise2, game::Str (QSTR(56710, "doors/airdoor1.wav")));
		// self.noise1 = "doors/airdoor2.wav";
		self.set (&qfields::noise1, game::Str (QSTR(56711, "doors/airdoor2.wav")));
		// self.noise3 = "doors/airdoor2.wav";
		self.set (&qfields::noise3, game::Str (QSTR(56711, "doors/airdoor2.wav")));
	}
	// if(self.sounds == 3)
	if (self->sounds == 3.0f)
	{
		// precache_sound("doors/basesec1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56712, "doors/basesec1.wav"));
		// precache_sound("doors/basesec2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56713, "doors/basesec2.wav"));
		// self.noise2 = "doors/basesec1.wav";
		self.set (&qfields::noise2, game::Str (QSTR(56712, "doors/basesec1.wav")));
		// self.noise1 = "doors/basesec2.wav";
		self.set (&qfields::noise1, game::Str (QSTR(56713, "doors/basesec2.wav")));
		// self.noise3 = "doors/basesec2.wav";
		self.set (&qfields::noise3, game::Str (QSTR(56713, "doors/basesec2.wav")));
	}
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, self->mins, self->maxs);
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
	float *const qg = qcvm->globals;
	qc::info_rotate ();
	QCPP_DONEG();
}
void RotateTargets ()
{
	float *const qg = qcvm->globals;
	qc::RotateTargets ();
	QCPP_DONEG();
}
void RotateTargetsFinal ()
{
	float *const qg = qcvm->globals;
	qc::RotateTargetsFinal ();
	QCPP_DONEG();
}
void SetTargetOrigin ()
{
	float *const qg = qcvm->globals;
	qc::SetTargetOrigin ();
	QCPP_DONEG();
}
void LinkRotateTargets ()
{
	float *const qg = qcvm->globals;
	qc::LinkRotateTargets ();
	QCPP_DONEG();
}
void SetDamageOnTargets ()
{
	float *const qg = qcvm->globals;
	qc::SetDamageOnTargets (F(OFS_PARM0));
	QCPP_DONEG();
}
void rotate_entity_think ()
{
	float *const qg = qcvm->globals;
	qc::rotate_entity_think ();
	QCPP_DONEG();
}
void rotate_entity_use ()
{
	float *const qg = qcvm->globals;
	qc::rotate_entity_use ();
	QCPP_DONEG();
}
void rotate_entity_firstthink ()
{
	float *const qg = qcvm->globals;
	qc::rotate_entity_firstthink ();
	QCPP_DONEG();
}
void func_rotate_entity ()
{
	float *const qg = qcvm->globals;
	qc::func_rotate_entity ();
	QCPP_DONEG();
}
void path_rotate ()
{
	float *const qg = qcvm->globals;
	qc::path_rotate ();
	QCPP_DONEG();
}
void rotate_train_think ()
{
	float *const qg = qcvm->globals;
	qc::rotate_train_think ();
	QCPP_DONEG();
}
void rotate_train_use ()
{
	float *const qg = qcvm->globals;
	qc::rotate_train_use ();
	QCPP_DONEG();
}
void rotate_train_wait ()
{
	float *const qg = qcvm->globals;
	qc::rotate_train_wait ();
	QCPP_DONEG();
}
void rotate_train_stop ()
{
	float *const qg = qcvm->globals;
	qc::rotate_train_stop ();
	QCPP_DONEG();
}
void rotate_train_next ()
{
	float *const qg = qcvm->globals;
	qc::rotate_train_next ();
	QCPP_DONEG();
}
void rotate_train_find ()
{
	float *const qg = qcvm->globals;
	qc::rotate_train_find ();
	QCPP_DONEG();
}
void rotate_train ()
{
	float *const qg = qcvm->globals;
	qc::rotate_train ();
	QCPP_DONEG();
}
void func_rotate_train ()
{
	float *const qg = qcvm->globals;
	qc::func_rotate_train ();
	QCPP_DONEG();
}
void movewall_touch ()
{
	float *const qg = qcvm->globals;
	qc::movewall_touch ();
	QCPP_DONEG();
}
void movewall_blocked ()
{
	float *const qg = qcvm->globals;
	qc::movewall_blocked ();
	QCPP_DONEG();
}
void movewall_think ()
{
	float *const qg = qcvm->globals;
	qc::movewall_think ();
	QCPP_DONEG();
}
void func_movewall ()
{
	float *const qg = qcvm->globals;
	qc::func_movewall ();
	QCPP_DONEG();
}
void rotate_object ()
{
	float *const qg = qcvm->globals;
	qc::rotate_object ();
	QCPP_DONEG();
}
void rotate_door_think2 ()
{
	float *const qg = qcvm->globals;
	qc::rotate_door_think2 ();
	QCPP_DONEG();
}
void rotate_door_think ()
{
	float *const qg = qcvm->globals;
	qc::rotate_door_think ();
	QCPP_DONEG();
}
void rotate_door_reversedirection ()
{
	float *const qg = qcvm->globals;
	qc::rotate_door_reversedirection ();
	QCPP_DONEG();
}
void rotate_door_group_reversedirection ()
{
	float *const qg = qcvm->globals;
	qc::rotate_door_group_reversedirection ();
	QCPP_DONEG();
}
void rotate_door_use ()
{
	float *const qg = qcvm->globals;
	qc::rotate_door_use ();
	QCPP_DONEG();
}
void func_rotate_door ()
{
	float *const qg = qcvm->globals;
	qc::func_rotate_door ();
	QCPP_DONEG();
}
} // namespace qct
