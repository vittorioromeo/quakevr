// hip_rot.cpp -- the game code of QuakeC's hip_rot.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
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
constexpr int think = 44;
constexpr int targetname = 91;
constexpr int neworigin = 2773;
constexpr int angles = 19;
constexpr int velocity = 16;
constexpr int oldorigin = 13;
constexpr int rotate_type = 2780;
constexpr int owner = 95;
constexpr int dmg = 518;
constexpr int ltime = 7;
constexpr int count = 527;
constexpr int state = 529;
constexpr int frame = 30;
constexpr int use = 43;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int cnt = 519;
constexpr int endtime = 2779;
constexpr int rotate = 2776;
constexpr int think1 = 520;
constexpr int noise1 = 102;
constexpr int goalentity = 88;
constexpr int path = 2781;
constexpr int target = 90;
constexpr int message = 99;
constexpr int duration = 2769;
constexpr int dest2 = 508;
constexpr int dest1 = 505;
constexpr int finaldest = 521;
constexpr int speed = 470;
constexpr int finalangle = 524;
constexpr int noise = 101;
constexpr int flags = 76;
constexpr int attack_finished = 475;
constexpr int blocked = 45;
constexpr int touch = 42;
constexpr int model = 29;
constexpr int classname = 28;
constexpr int dest = 502;
constexpr int group = 2782;
constexpr int sounds = 100;
constexpr int noise2 = 103;
constexpr int noise3 = 104;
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
	QCPP_ENTERF(7054, 6);
	// self.nextthink = time + 2;
	QSETF(G->self, fld::nextthink, 375400, G->time + 2.0f);
	// self.think = SUB_Remove;
	QSETI(G->self, fld::think, 375402, G->SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:58
void RotateTargets ()
{
	QCPP_ENTERF(7055, 2);
	int ent;
	glm::vec3 vx, vy, vz, org, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ent = find(world, targetname, self.target);
	ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while(ent)
	for (;;)
	{
		QCPP_LOOP(1);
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
			QSETV3(ent, fld::neworigin, 375423, (vx + vy) + vz);
			// setorigin(ent, ent.neworigin + self.origin);
			QBUILTIN(qb::setorigin, ent, E(ent)->neworigin + E(G->self)->origin);
			// else if(ent.rotate_type == OBJECT_ROTATE)
		}
		else if (E(ent)->rotate_type == G->cVR_OffHand)
		{
			// ent.angles = self.angles;
			QSETV3(ent, fld::angles, 375436, E(G->self)->angles);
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
			QSETV3(ent, fld::neworigin, 375445, (vx + vy) + vz);
			// setorigin(ent, ent.neworigin + self.origin);
			QBUILTIN(qb::setorigin, ent, E(ent)->neworigin + E(G->self)->origin);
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
			QSETV3(ent, fld::neworigin, 375461, (vx + vy) + vz);
			// ent.neworigin = self.origin - self.oldorigin + (ent.neworigin - ent.oldorigin);
			v0 = E(G->self)->origin - E(G->self)->oldorigin;
			QSETV3(ent, fld::neworigin, 375470, v0 + (E(ent)->neworigin - E(ent)->oldorigin));
			// ent.velocity = (ent.neworigin-ent.origin)*25;
			QSETV3(ent, fld::velocity, 375476, (E(ent)->neworigin - E(ent)->origin) * 25.0f);
			// ent = find(ent, targetname, self.target);
		}
		ent = QBUILTINI(qb::find, ent, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:107
void RotateTargetsFinal ()
{
	QCPP_ENTERF(7056, 4);
	int ent;
	// ent = find(world, targetname, self.target);
	ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while(ent)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ent) break;
		// ent.velocity = '0 0 0';
		QSETV3(ent, fld::velocity, 375491, glm::vec3(0.0f, 0.0f, 0.0f));
		// if(ent.rotate_type == OBJECT_ROTATE)
		if (E(ent)->rotate_type == G->cVR_OffHand)
		{
			// ent.angles = self.angles;
			QSETV3(ent, fld::angles, 375497, E(G->self)->angles);
		}
		// ent = find(ent, targetname, self.target);
		ent = QBUILTINI(qb::find, ent, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:123
void SetTargetOrigin ()
{
	QCPP_ENTERF(7057, 4);
	int ent;
	glm::vec3 v0;
	// ent = find(world, targetname, self.target);
	ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while(ent)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ent) break;
		// if(ent.rotate_type == OBJECT_MOVEWALL)
		if (E(ent)->rotate_type == G->TRUE_)
		{
			// setorigin(ent, self.origin - self.oldorigin +
			v0 = E(G->self)->origin - E(G->self)->oldorigin;
			// (ent.neworigin - ent.oldorigin));
			QBUILTIN(qb::setorigin, ent, v0 + (E(ent)->neworigin - E(ent)->oldorigin));
			// else
			// setorigin(ent, ent.neworigin + self.origin);
		}
		else
		{
			QBUILTIN(qb::setorigin, ent, E(ent)->neworigin + E(G->self)->origin);
			// ent = find(ent, targetname, self.target);
		}
		ent = QBUILTINI(qb::find, ent, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:143
void LinkRotateTargets ()
{
	QCPP_ENTERF(7058, 7);
	int ent;
	glm::vec3 v0;
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 375540, E(G->self)->origin);
	// ent = find(world, targetname, self.target);
	ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while(ent)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ent) break;
		// if(ent.classname == "rotate_object")
		if (QCPP_SEQ(E(ent)->classname, QSTR(62266, "rotate_object")))
		{
			// ent.rotate_type = OBJECT_ROTATE;
			QSETF(ent, fld::rotate_type, 375551, 0.0f);
			// ent.oldorigin = ent.origin - self.oldorigin;
			QSETV3(ent, fld::oldorigin, 375556, E(ent)->origin - E(G->self)->oldorigin);
			// ent.neworigin = ent.origin - self.oldorigin;
			QSETV3(ent, fld::neworigin, 375561, E(ent)->origin - E(G->self)->oldorigin);
			// ent.owner = self;
			QSETI(ent, fld::owner, 375563, G->self);
			// else if(ent.classname == "func_movewall")
		}
		else if (QCPP_SEQ(E(ent)->classname, QSTR(62267, "func_movewall")))
		{
			// ent.rotate_type = OBJECT_MOVEWALL;
			QSETF(ent, fld::rotate_type, 375569, G->TRUE_);
			// tempvec = (ent.absmin + ent.absmax) * 0.5;
			v0 = (E(ent)->absmin + E(ent)->absmax) * 0.5f;
			// ent.oldorigin = tempvec - self.oldorigin;
			QSETV3(ent, fld::oldorigin, 375577, v0 - E(G->self)->oldorigin);
			// ent.neworigin = ent.oldorigin;
			QSETV3(ent, fld::neworigin, 375580, E(ent)->oldorigin);
			// ent.owner = self;
			QSETI(ent, fld::owner, 375582, G->self);
			// else
			// ent.rotate_type = OBJECT_SETORIGIN;
		}
		else
		{
			QSETF(ent, fld::rotate_type, 375585, G->VR_ATT_DAGGER_);
			// ent.oldorigin = ent.origin - self.oldorigin;
			QSETV3(ent, fld::oldorigin, 375590, E(ent)->origin - E(G->self)->oldorigin);
			// ent.neworigin = ent.origin - self.oldorigin;
			QSETV3(ent, fld::neworigin, 375595, E(ent)->origin - E(G->self)->oldorigin);
			// ent = find(ent, targetname, self.target);
		}
		ent = QBUILTINI(qb::find, ent, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:177
void SetDamageOnTargets (float amount)
{
	QCPP_ENTERF(7059, 4);
	int ent;
	// ent = find(world, targetname, self.target);
	ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while(ent)
	for (;;)
	{
		QCPP_LOOP(1);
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
			QSETF(ent, fld::dmg, 375620, amount);
		}
		// ent = find(ent, targetname, self.target);
		ent = QBUILTINI(qb::find, ent, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:203
void rotate_entity_think ()
{
	QCPP_ENTERF(7060, 7);
	float t, t0;
	// t = time - self.ltime;
	t = G->time - E(G->self)->ltime;
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 375631, G->time);
	// if(self.state == STATE_SPEEDINGUP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.count = self.count + self.cnt * t;
		t0 = E(G->self)->count + (E(G->self)->cnt * t);
		QSETF(G->self, fld::count, 375640, t0);
		// if(self.count > 1)
		if (E(G->self)->count > 1.0f)
		{
			// self.count = 1;
			QSETF(G->self, fld::count, 375645, 1.0f);
		}
		// t = t * self.count;
		t = t * E(G->self)->count;
		// else if(self.state == STATE_SLOWINGDOWN)
	}
	else if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.count = self.count - self.cnt * t;
		t0 = E(G->self)->count - (E(G->self)->cnt * t);
		QSETF(G->self, fld::count, 375657, t0);
		// if(self.count < 0)
		if (E(G->self)->count < 0.0f)
		{
			// RotateTargetsFinal();
			qc::RotateTargetsFinal();
			// self.state = STATE_INACTIVE;
			QSETF(G->self, fld::state, 375663, G->TRUE_);
			// self.think = SUB_Null;
			QSETI(G->self, fld::think, 375665, G->SUB_Null);
			// return;
			QCPP_LEAVE(); return;
		}
		// t = t * self.count;
		t = t * E(G->self)->count;
	}
	// self.angles = self.angles + (self.rotate * t);
	QSETV3(G->self, fld::angles, 375674, E(G->self)->angles + (E(G->self)->rotate * t));
	// self.angles = SUB_NormalizeAngles(self.angles);
	QSETV(OFS_RETURN, qc::SUB_NormalizeAngles(E(G->self)->angles));
	QSETV3(G->self, fld::angles, 375678, QV(OFS_RETURN));
	// RotateTargets();
	qc::RotateTargets();
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 375682, G->time + 0.0199999996f);
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:242
void rotate_entity_use ()
{
	QCPP_ENTERF(7061, 7);
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 375687, 1.0f - E(G->self)->frame);
	// if(self.state == STATE_ACTIVE)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// if(self.spawnflags & TOGGLE)
		if (!((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)) goto s375742;
		// if(self.speed)
		if (E(G->self)->speed != 0.0f)
		{
			// self.count = 1;
			QSETF(G->self, fld::count, 375699, 1.0f);
			// self.state = STATE_SLOWINGDOWN;
			QSETF(G->self, fld::state, 375701, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else
			goto s375742;
		}
		// self.state = STATE_INACTIVE;
		QSETF(G->self, fld::state, 375704, G->TRUE_);
		// self.think = SUB_Null;
		QSETI(G->self, fld::think, 375706, G->SUB_Null);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.state == STATE_INACTIVE)
	if (E(G->self)->state == G->TRUE_)
	{
		// self.think = rotate_entity_think;
		QSETI(G->self, fld::think, 375712, G->rotate_entity_think);
		// self.nextthink = time + 0.02;
		QSETF(G->self, fld::nextthink, 375715, G->time + 0.0199999996f);
		// self.ltime = time;
		QSETF(G->self, fld::ltime, 375717, G->time);
		// if(self.speed)
		if (E(G->self)->speed != 0.0f)
		{
			// self.count = 0;
			QSETF(G->self, fld::count, 375722, 0.0f);
			// self.state = STATE_SPEEDINGUP;
			QSETF(G->self, fld::state, 375724, G->VR_ATT_DAGGER_);
			// else
			goto s375742;
		}
		// self.state = STATE_ACTIVE;
		QSETF(G->self, fld::state, 375727, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.state == STATE_SPEEDINGUP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// if(self.spawnflags & TOGGLE)
		if (!((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)) goto s375742;
		// self.state = STATE_SLOWINGDOWN;
		QSETF(G->self, fld::state, 375737, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = STATE_SPEEDINGUP;
	QSETF(G->self, fld::state, 375740, G->VR_ATT_DAGGER_);
	// };
s375742:
	QCPP_LEAVE(); return;
}

// hip_rot.qc:291
void rotate_entity_firstthink ()
{
	QCPP_ENTERF(7062, 1);
	// LinkRotateTargets();
	qc::LinkRotateTargets();
	// if(self.spawnflags & START_ON)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.state = STATE_ACTIVE;
		QSETF(G->self, fld::state, 375748, 0.0f);
		// self.think = rotate_entity_think;
		QSETI(G->self, fld::think, 375750, G->rotate_entity_think);
		// self.nextthink = time + 0.02;
		QSETF(G->self, fld::nextthink, 375753, G->time + 0.0199999996f);
		// self.ltime = time;
		QSETF(G->self, fld::ltime, 375755, G->time);
		// else
		// self.state = STATE_INACTIVE;
	}
	else
	{
		QSETF(G->self, fld::state, 375758, G->TRUE_);
		// self.think = SUB_Null;
		QSETI(G->self, fld::think, 375760, G->SUB_Null);
		// self.use = rotate_entity_use;
	}
	QSETI(G->self, fld::use, 375762, G->rotate_entity_use);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7063, 7);
	// self.solid    = SOLID_NOT;
	QSETF(G->self, fld::solid, 375765, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 375767, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// if(self.speed != 0)
	if (E(G->self)->speed != 0.0f)
	{
		// self.cnt = 1 / self.speed;
		QSETF(G->self, fld::cnt, 375781, 1.0f / E(G->self)->speed);
	}
	// self.think = rotate_entity_firstthink;
	QSETI(G->self, fld::think, 375783, G->rotate_entity_firstthink);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 375786, G->time + 0.100000001f);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 375788, G->time);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7064, 3);
	// if(self.noise != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->noise, I(616))))
	{
		// precache_sound(self.noise);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	}
	// if(self.noise1 != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->noise1, I(616))))
	{
		// precache_sound(self.noise1);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:388
void rotate_train_think ()
{
	QCPP_ENTERF(7065, 7);
	float t, timeelapsed, t0, t1;
	// t = time - self.ltime;
	t = G->time - E(G->self)->ltime;
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 375804, G->time);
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
		QSETF(G->self, fld::endtime, 375813, 0.0f);
		// if(self.state == STATE_MOVE)
		if (E(G->self)->state == G->TRUE_)
		{
			// setorigin(self, self.finaldest);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->finaldest);
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity, 375821, glm::vec3(0.0f, 0.0f, 0.0f));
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
	QSETV3(G->self, fld::angles, 375846, E(G->self)->angles + (E(G->self)->rotate * t));
	// self.angles = SUB_NormalizeAngles(self.angles);
	QSETV(OFS_RETURN, qc::SUB_NormalizeAngles(E(G->self)->angles));
	QSETV3(G->self, fld::angles, 375850, QV(OFS_RETURN));
	// RotateTargets();
	qc::RotateTargets();
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 375854, G->time + 0.0199999996f);
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:423
void rotate_train_use ()
{
	QCPP_ENTERF(7066, 3);
	// if(self.think1 != rotate_train_find)
	if (E(G->self)->think1 != G->rotate_train_find)
	{
		// if(self.velocity != '0 0 0')
		if (qvne(E(G->self)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// return;        // already activated
			QCPP_LEAVE(); return;
		}
		// if(self.think1)
		if (E(G->self)->think1)
		{
			// self.think1();
			QCALLD(E(G->self)->think1);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// hip_rot.qc:436
void rotate_train_wait ()
{
	QCPP_ENTERF(7067, 6);
	int t0;
	// self.state = STATE_WAIT;
	QSETF(G->self, fld::state, 375869, 0.0f);
	// if(self.goalentity.noise != NULLSTR)
	if (QI(QCPP_SNE(E(E(G->self)->goalentity)->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.goalentity.noise, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->goalentity)->noise)), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// if(self.goalentity.spawnflags & ANGLES)
	}
	if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		QSETV3(G->self, fld::rotate, 375894, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		QSETV3(G->self, fld::angles, 375897, E(G->self)->finalangle);
	}
	// if(self.goalentity.spawnflags & NO_ROTATE)
	if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		QSETV3(G->self, fld::rotate, 375904, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// self.endtime = self.ltime + self.goalentity.wait;
	t0 = QI(E(G->self)->ltime + E(E(G->self)->goalentity)->wait);
	QSETF(G->self, fld::endtime, 375910, QF(t0));
	// self.think1 = rotate_train_next;
	QSETI(G->self, fld::think1, 375912, G->rotate_train_next);
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:461
void rotate_train_stop ()
{
	QCPP_ENTERF(7068, 6);
	// self.state = STATE_STOP;
	QSETF(G->self, fld::state, 375915, G->VR_ATT_DAGGER_);
	// if(self.goalentity.noise != NULLSTR)
	if (QI(QCPP_SNE(E(E(G->self)->goalentity)->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.goalentity.noise, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->goalentity)->noise)), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// if(self.goalentity.spawnflags & ANGLES)
	}
	if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		QSETV3(G->self, fld::rotate, 375940, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		QSETV3(G->self, fld::angles, 375943, E(G->self)->finalangle);
	}
	// if(self.goalentity.spawnflags & NO_ROTATE)
	if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		QSETV3(G->self, fld::rotate, 375950, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// self.dmg = 0;
	QSETF(G->self, fld::dmg, 375952, 0.0f);
	// self.think1 = rotate_train_next;
	QSETI(G->self, fld::think1, 375954, G->rotate_train_next);
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:487
void rotate_train_next ()
{
	QCPP_ENTERF(7069, 7);
	float len, traveltime, div;
	int targ, current, t0;
	glm::vec3 vdestdelta;
	// self.state = STATE_NEXT;
	QSETF(G->self, fld::state, 375957, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// current = self.goalentity;
	current = E(G->self)->goalentity;
	// targ = find(world, targetname, self.path);
	targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->path));
	// if(targ.classname != "path_rotate")
	if (QI(QCPP_SNE(E(targ)->classname, QSTR(62269, "path_rotate"))))
	{
		// objerror("Next target is not path_rotate");
		QBUILTIN(qb::objerror, QSTR(62270, "Next target is not path_rotate"));
	}
	// if(self.goalentity.noise1 != NULLSTR)
	if (QI(QCPP_SNE(E(E(G->self)->goalentity)->noise1, I(616))))
	{
		// self.noise1 = self.goalentity.noise1;
		QSETI(G->self, fld::noise1, 375976, E(E(G->self)->goalentity)->noise1);
	}
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.goalentity = targ;
	QSETI(G->self, fld::goalentity, 375984, targ);
	// self.path = targ.target;
	QSETI(G->self, fld::path, 375987, E(targ)->target);
	// if(!self.path)
	if (QCPP_SNOT(E(G->self)->path))
	{
		// objerror ("rotate_train_next: no next target");
		QBUILTIN(qb::objerror, QSTR(62271, "rotate_train_next: no next target"));
	}
	// if(targ.spawnflags & STOP)
	if ((float)((int)E(targ)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.think1 = rotate_train_stop;
		QSETI(G->self, fld::think1, 375998, G->rotate_train_stop);
		// else if(targ.wait)
	}
	else if (E(targ)->wait != 0.0f)
	{
		// self.think1 = rotate_train_wait;
		QSETI(G->self, fld::think1, 376004, G->rotate_train_wait);
		// else
		// self.think1 = rotate_train_next;
	}
	else
	{
		QSETI(G->self, fld::think1, 376007, G->rotate_train_next);
		// if(current.event != NULLSTR)
	}
	if (QI(QCPP_SNE(E(current)->event, I(616))))
	{
		// temp = self.target;
		t0 = E(G->self)->target;
		// self.target = current.event;
		QSETI(G->self, fld::target, 376014, E(current)->event);
		// self.message = current.message;
		QSETI(G->self, fld::message, 376017, E(current)->message);
		// SUB_UseTargets();
		qc::SUB_UseTargets();
		// self.target = temp;
		QSETI(G->self, fld::target, 376020, t0);
		// self.message = string_null;
		QSETI(G->self, fld::message, 376022, G->string_null);
	}
	// if(current.spawnflags & ANGLES)
	if ((float)((int)E(current)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		QSETV3(G->self, fld::rotate, 376028, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		QSETV3(G->self, fld::angles, 376031, E(G->self)->finalangle);
	}
	// if(current.spawnflags & ROTATION)
	if ((float)((int)E(current)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.rotate = current.rotate;
		QSETV3(G->self, fld::rotate, 376038, E(current)->rotate);
	}
	// if(current.spawnflags & DAMAGE)
	if ((float)((int)E(current)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.dmg = current.dmg;
		QSETF(G->self, fld::dmg, 376045, E(current)->dmg);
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
		QSETF(G->self, fld::endtime, 376061, E(G->self)->ltime + 0.00999999978f);
		// SetTargetOrigin();
		qc::SetTargetOrigin();
		// if(targ.spawnflags & ANGLES)
		if ((float)((int)E(targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.angles = targ.angles;
			QSETV3(G->self, fld::angles, 376069, E(targ)->angles);
		}
		// self.duration = 1;         // 1 / duration
		QSETF(G->self, fld::duration, 376071, 1.0f);
		// self.cnt = time;           // start time
		QSETF(G->self, fld::cnt, 376073, G->time);
		// self.dest2 = '0 0 0';      // delta
		QSETV3(G->self, fld::dest2, 376075, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.dest1 = self.origin;  // original position
		QSETV3(G->self, fld::dest1, 376078, E(G->self)->origin);
		// self.finaldest = self.origin;
		QSETV3(G->self, fld::finaldest, 376081, E(G->self)->origin);
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = STATE_MOVE;
	QSETF(G->self, fld::state, 376084, G->TRUE_);
	// self.finaldest = targ.origin;
	QSETV3(G->self, fld::finaldest, 376087, E(targ)->origin);
	// if(self.finaldest == self.origin)
	if (qveq(E(G->self)->finaldest, E(G->self)->origin))
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 376093, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.endtime = self.ltime + 0.1;
		QSETF(G->self, fld::endtime, 376097, E(G->self)->ltime + 0.100000001f);
		// self.duration = 1;        // 1 / duration
		QSETF(G->self, fld::duration, 376099, 1.0f);
		// self.cnt = time;          // start time
		QSETF(G->self, fld::cnt, 376101, G->time);
		// self.dest2 = '0 0 0';     // delta
		QSETV3(G->self, fld::dest2, 376103, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.dest1 = self.origin; // original position
		QSETV3(G->self, fld::dest1, 376106, E(G->self)->origin);
		// self.finaldest = self.origin;
		QSETV3(G->self, fld::finaldest, 376109, E(G->self)->origin);
		// return;
		QCPP_LEAVE(); return;
	}
	// vdestdelta = self.finaldest - self.origin;
	vdestdelta = E(G->self)->finaldest - E(G->self)->origin;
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
			QSETF(G->self, fld::speed, 376128, E(current)->speed);
		}
		// if(!self.speed)
		if (!QI(E(G->self)->speed))
		{
			// objerror("No speed is defined!");
			QBUILTIN(qb::objerror, QSTR(54046, "No speed is defined!"));
		}
		// traveltime = len / self.speed;
		traveltime = len / E(G->self)->speed;
		// if(traveltime < 0.1)
	}
	if (traveltime < 0.100000001f)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 376138, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.endtime = self.ltime + 0.1;
		QSETF(G->self, fld::endtime, 376142, E(G->self)->ltime + 0.100000001f);
		// if(targ.spawnflags & ANGLES)
		if ((float)((int)E(targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.angles = targ.angles;
			QSETV3(G->self, fld::angles, 376149, E(targ)->angles);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// div = 1 / traveltime;
	div = 1.0f / traveltime;
	// if(targ.spawnflags & ANGLES)
	if ((float)((int)E(targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.finalangle = SUB_NormalizeAngles(targ.angles);
		QSETV(OFS_RETURN, qc::SUB_NormalizeAngles(E(targ)->angles));
		QSETV3(G->self, fld::finalangle, 376159, QV(OFS_RETURN));
		// self.rotate = (targ.angles - self.angles) * div;
		QSETV3(G->self, fld::rotate, 376165, (E(targ)->angles - E(G->self)->angles) * div);
	}
	// self.endtime = self.ltime + traveltime;
	QSETF(G->self, fld::endtime, 376169, E(G->self)->ltime + traveltime);
	// self.velocity = vdestdelta * div;
	QSETV3(G->self, fld::velocity, 376172, vdestdelta * div);
	// self.duration = div;      // 1 / duration
	QSETF(G->self, fld::duration, 376174, div);
	// self.cnt = time;          // start time
	QSETF(G->self, fld::cnt, 376176, G->time);
	// self.dest2 = vdestdelta;  // delta
	QSETV3(G->self, fld::dest2, 376178, vdestdelta);
	// self.dest1 = self.origin; // original position
	QSETV3(G->self, fld::dest1, 376181, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:649
void rotate_train_find ()
{
	QCPP_ENTERF(7070, 3);
	int targ;
	// self.state = STATE_FIND;
	QSETF(G->self, fld::state, 376184, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// LinkRotateTargets();
	qc::LinkRotateTargets();
	// targ = find(world, targetname, self.path);
	targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->path));
	// if(targ.classname != "path_rotate")
	if (QI(QCPP_SNE(E(targ)->classname, QSTR(62269, "path_rotate"))))
	{
		// objerror("Next target is not path_rotate");
		QBUILTIN(qb::objerror, QSTR(62270, "Next target is not path_rotate"));
	}
	// self.goalentity = targ;
	QSETI(G->self, fld::goalentity, 376197, targ);
	// if(targ.spawnflags & ANGLES)
	if ((float)((int)E(targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.angles = targ.angles;
		QSETV3(G->self, fld::angles, 376204, E(targ)->angles);
		// self.finalangle = SUB_NormalizeAngles(targ.angles);
		QSETV(OFS_RETURN, qc::SUB_NormalizeAngles(E(targ)->angles));
		QSETV3(G->self, fld::finalangle, 376208, QV(OFS_RETURN));
	}
	// self.path = targ.target;
	QSETI(G->self, fld::path, 376211, E(targ)->target);
	// setorigin(self, targ.origin);
	QBUILTIN(qb::setorigin, G->self, E(targ)->origin);
	// SetTargetOrigin();
	qc::SetTargetOrigin();
	// RotateTargetsFinal();
	qc::RotateTargetsFinal();
	// self.think1 = rotate_train_next;
	QSETI(G->self, fld::think1, 376218, G->rotate_train_next);
	// if(!self.targetname)
	if (QCPP_SNOT(E(G->self)->targetname))
	{
		// self.endtime = self.ltime + 0.1;
		QSETF(G->self, fld::endtime, 376225, E(G->self)->ltime + 0.100000001f);
		// else
		// self.endtime = 0;
	}
	else
	{
		QSETF(G->self, fld::endtime, 376228, 0.0f);
		// self.duration = 1;        // 1 / duration
	}
	QSETF(G->self, fld::duration, 376230, 1.0f);
	// self.cnt = time;          // start time
	QSETF(G->self, fld::cnt, 376232, G->time);
	// self.dest2 = '0 0 0';     // delta
	QSETV3(G->self, fld::dest2, 376234, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.dest1 = self.origin; // original position
	QSETV3(G->self, fld::dest1, 376237, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:721
void rotate_train ()
{
	QCPP_ENTERF(7071, 2);
	// objerror ("rotate_train entities should be changed to rotate_object with\nfunc_rotate_train controllers\n");
	I(OFS_PARM0) = QSTR(62272, "rotate_train entities should be changed to rotate_object wit...");
	QCPP_BUILTIN(376241, 1, 10); // objerror
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7072, 2);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 100;
		QSETF(G->self, fld::speed, 376245, 100.0f);
	}
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror ("rotate_train without a target");
		QBUILTIN(qb::objerror, QSTR(62273, "rotate_train without a target"));
	}
	// if(!self.noise)
	if (QCPP_SNOT(E(G->self)->noise))
	{
		// if(self.sounds == 0)
		if (E(G->self)->sounds == 0.0f)
		{
			// self.noise = ("misc/null.wav");
			QSETI(G->self, fld::noise, 376258, QSTR(54326, "misc/null.wav"));
		}
		// if(self.sounds == 1)
		if (E(G->self)->sounds == 1.0f)
		{
			// self.noise = ("plats/train2.wav");
			QSETI(G->self, fld::noise, 376263, QSTR(56767, "plats/train2.wav"));
		}
		// if(!self.noise1)
	}
	if (QCPP_SNOT(E(G->self)->noise1))
	{
		// if(self.sounds == 0)
		if (E(G->self)->sounds == 0.0f)
		{
			// self.noise1 = ("misc/null.wav");
			QSETI(G->self, fld::noise1, 376271, QSTR(54326, "misc/null.wav"));
		}
		// if(self.sounds == 1)
		if (E(G->self)->sounds == 1.0f)
		{
			// self.noise1 = ("plats/train1.wav");
			QSETI(G->self, fld::noise1, 376276, QSTR(56768, "plats/train1.wav"));
		}
		// precache_sound(self.noise);
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound(self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// self.cnt = 1;
	QSETF(G->self, fld::cnt, 376282, 1.0f);
	// self.solid    = SOLID_NOT;
	QSETF(G->self, fld::solid, 376284, 0.0f);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 376286, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = rotate_train_use;
	QSETI(G->self, fld::use, 376288, G->rotate_train_use);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 376300, G->time);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 376304, E(G->self)->ltime + 0.100000001f);
	// self.endtime = self.ltime + 0.1;
	QSETF(G->self, fld::endtime, 376308, E(G->self)->ltime + 0.100000001f);
	// self.think = rotate_train_think;
	QSETI(G->self, fld::think, 376310, G->rotate_train_think);
	// self.think1 = rotate_train_find;
	QSETI(G->self, fld::think1, 376312, G->rotate_train_find);
	// self.state = STATE_FIND;
	QSETF(G->self, fld::state, 376314, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.duration = 1;        // 1 / duration
	QSETF(G->self, fld::duration, 376316, 1.0f);
	// self.cnt = 0.1;           // start time
	QSETF(G->self, fld::cnt, 376318, 0.100000001f);
	// self.dest2 = '0 0 0';     // delta
	QSETV3(G->self, fld::dest2, 376320, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.dest1 = self.origin; // original position
	QSETV3(G->self, fld::dest1, 376323, E(G->self)->origin);
	// self.flags = self.flags | FL_ONGROUND;
	QSETF(G->self, fld::flags, 376327, (float)((int)E(G->self)->flags | (int)G->FL_ONGROUND_));
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:797
void movewall_touch ()
{
	QCPP_ENTERF(7073, 4);
	// if(time < self.owner.attack_finished)
	if (G->time < E(E(G->self)->owner)->attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.dmg)
	if (E(G->self)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.dmg);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg);
		// self.owner.attack_finished = time + 0.5;
		QSETF(E(G->self)->owner, fld::attack_finished, 376345, G->time + 0.5f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.owner.dmg)
	if (E(E(G->self)->owner)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.owner.dmg);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(E(G->self)->owner)->dmg);
		// self.owner.attack_finished = time + 0.5;
		QSETF(E(G->self)->owner, fld::attack_finished, 376360, G->time + 0.5f);
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:814
void movewall_blocked ()
{
	QCPP_ENTERF(7074, 4);
	int t0;
	// if(time < self.owner.attack_finished)
	if (G->time < E(E(G->self)->owner)->attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.owner.attack_finished = time + 0.5;
	QSETF(E(G->self)->owner, fld::attack_finished, 376370, G->time + 0.5f);
	// if(self.owner.classname == "func_rotate_door")
	if (QCPP_SEQ(E(E(G->self)->owner)->classname, QSTR(62274, "func_rotate_door")))
	{
		// temp = self;
		t0 = G->self;
		// self = self.owner;
		G->self = E(G->self)->owner;
		// rotate_door_group_reversedirection();
		qc::rotate_door_group_reversedirection();
		// self = temp;
		G->self = t0;
	}
	// if(self.dmg)
	if (E(G->self)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.dmg);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg);
		// self.owner.attack_finished = time + 0.5;
		QSETF(E(G->self)->owner, fld::attack_finished, 376390, G->time + 0.5f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.owner.dmg)
	if (E(E(G->self)->owner)->dmg != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.owner.dmg);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(E(G->self)->owner)->dmg);
		// self.owner.attack_finished = time + 0.5;
		QSETF(E(G->self)->owner, fld::attack_finished, 376405, G->time + 0.5f);
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:843
void movewall_think ()
{
	QCPP_ENTERF(7075, 6);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 376408, G->time);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 376411, G->time + 0.0199999996f);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7076, 8);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 376414, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 376416, G->AID_PLASMA_);
	// if(self.spawnflags & NONBLOCKING)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 376422, 0.0f);
		// else
		// self.solid = SOLID_BSP;
	}
	else
	{
		QSETF(G->self, fld::solid, 376425, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.blocked = movewall_blocked;
		QSETI(G->self, fld::blocked, 376427, G->movewall_blocked);
		// if(self.spawnflags & TOUCH)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.touch = movewall_touch;
		QSETI(G->self, fld::touch, 376433, G->movewall_touch);
	}
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// if(!(self.spawnflags & VISIBLE))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.model = string_null;
		QSETI(G->self, fld::model, 376441, G->string_null);
	}
	// self.think = movewall_think;
	QSETI(G->self, fld::think, 376443, G->movewall_think);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 376446, G->time + 0.0199999996f);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 376448, G->time);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED rotate_object (0 .5 .8) ?
This defines an object to be rotated.  Used as the target of func_rotate_door.
*/
// hip_rot.qc:891
void rotate_object ()
{
	QCPP_ENTERF(7077, 9);
	// self.classname = "rotate_object";
	QSETI(G->self, fld::classname, 376451, QSTR(62266, "rotate_object"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 376453, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 376455, 0.0f);
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 376464, G->SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:908
void rotate_door_think2 ()
{
	QCPP_ENTERF(7078, 14);
	[[maybe_unused]] float t;
	// t = time - self.ltime;
	t = G->time - E(G->self)->ltime;
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 376469, G->time);
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 376473, 1.0f - E(G->self)->frame);
	// self.angles = self.dest;
	QSETV3(G->self, fld::angles, 376476, E(G->self)->dest);
	// if(self.state == STATE_OPENING)
	if (E(G->self)->state == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.state = STATE_OPEN;
		QSETF(G->self, fld::state, 376481, G->AID_LAVA_NAILS_);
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
			QCPP_LEAVE(); return;
		}
		// self.state = STATE_CLOSED;
		QSETF(G->self, fld::state, 376490, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 376498, G->SUB_Null);
	// RotateTargetsFinal();
	qc::RotateTargetsFinal();
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:940
void rotate_door_think ()
{
	QCPP_ENTERF(7079, 7);
	float t;
	// t = time - self.ltime;
	t = G->time - E(G->self)->ltime;
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 376504, G->time);
	// if(time < self.endtime)
	if (G->time < E(G->self)->endtime)
	{
		// self.angles = self.angles + (self.rotate * t);
		QSETV3(G->self, fld::angles, 376513, E(G->self)->angles + (E(G->self)->rotate * t));
		// RotateTargets();
		qc::RotateTargets();
		// else
		// self.angles = self.dest;
	}
	else
	{
		QSETV3(G->self, fld::angles, 376518, E(G->self)->dest);
		// RotateTargets();
		qc::RotateTargets();
		// self.think = rotate_door_think2;
		QSETI(G->self, fld::think, 376521, G->rotate_door_think2);
		// self.nextthink = time + 0.01;
	}
	QSETF(G->self, fld::nextthink, 376524, G->time + 0.00999999978f);
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:962
void rotate_door_reversedirection ()
{
	QCPP_ENTERF(7080, 7);
	float t0;
	glm::vec3 start, v0;
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 376529, 1.0f - E(G->self)->frame);
	// if(self.state == STATE_CLOSING)
	if (E(G->self)->state == G->AID_PLASMA_)
	{
		// start = self.dest1;
		start = E(G->self)->dest1;
		// self.dest = self.dest2;
		QSETV3(G->self, fld::dest, 376536, E(G->self)->dest2);
		// self.state = STATE_OPENING;
		QSETF(G->self, fld::state, 376538, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else
		// start = self.dest2;
	}
	else
	{
		start = E(G->self)->dest2;
		// self.dest = self.dest1;
		QSETV3(G->self, fld::dest, 376543, E(G->self)->dest1);
		// self.state = STATE_CLOSING;
		QSETF(G->self, fld::state, 376545, G->AID_PLASMA_);
		// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// self.rotate = (self.dest - start) * (1 / self.speed);
	v0 = (E(G->self)->dest - start) * (1.0f / E(G->self)->speed);
	QSETV3(G->self, fld::rotate, 376558, v0);
	// self.think = rotate_door_think;
	QSETI(G->self, fld::think, 376560, G->rotate_door_think);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 376563, G->time + 0.0199999996f);
	// self.endtime = time + self.speed - (self.endtime - time);
	t0 = (G->time + E(G->self)->speed) - (E(G->self)->endtime - G->time);
	QSETF(G->self, fld::endtime, 376570, t0);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 376572, G->time);
	// };
	QCPP_LEAVE(); return;
}

// hip_rot.qc:991
void rotate_door_group_reversedirection ()
{
	QCPP_ENTERF(7081, 3);
	int name;
	// if(self.group != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->group, I(616))))
	{
		// name = self.group;
		name = E(G->self)->group;
		// self = find(world, group, name);
		G->self = QBUILTINI(qb::find, G->world, fld::group, name);
		// while(self)
		for (;;)
		{
			QCPP_LOOP(1);
			if (!G->self) goto s376594;
			// rotate_door_reversedirection();
			qc::rotate_door_reversedirection();
			// self = find(self, group, name);
			G->self = QBUILTINI(qb::find, G->self, fld::group, name);
		}
		// }
	}
	// rotate_door_reversedirection();
	qc::rotate_door_reversedirection();
	// };
s376594:
	QCPP_LEAVE(); return;
}

// hip_rot.qc:1012
void rotate_door_use ()
{
	QCPP_ENTERF(7082, 3);
	glm::vec3 start, v0;
	// if((self.state != STATE_OPEN) && (self.state != STATE_CLOSED))
	if (E(G->self)->state != G->AID_LAVA_NAILS_ && E(G->self)->state != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.cnt)
	if (!QI(E(G->self)->cnt))
	{
		// self.cnt = 1;
		QSETF(G->self, fld::cnt, 376605, 1.0f);
		// LinkRotateTargets();
		qc::LinkRotateTargets();
	}
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 376610, 1.0f - E(G->self)->frame);
	// if(self.state == STATE_CLOSED)
	if (E(G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// start = self.dest1;
		start = E(G->self)->dest1;
		// self.dest = self.dest2;
		QSETV3(G->self, fld::dest, 376617, E(G->self)->dest2);
		// self.state = STATE_OPENING;
		QSETF(G->self, fld::state, 376619, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else
		// start = self.dest2;
	}
	else
	{
		start = E(G->self)->dest2;
		// self.dest = self.dest1;
		QSETV3(G->self, fld::dest, 376624, E(G->self)->dest1);
		// self.state = STATE_CLOSING;
		QSETF(G->self, fld::state, 376626, G->AID_PLASMA_);
		// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// self.rotate = (self.dest - start) * (1 / self.speed);
	v0 = (E(G->self)->dest - start) * (1.0f / E(G->self)->speed);
	QSETV3(G->self, fld::rotate, 376639, v0);
	// self.think = rotate_door_think;
	QSETI(G->self, fld::think, 376641, G->rotate_door_think);
	// self.nextthink = time + 0.01;
	QSETF(G->self, fld::nextthink, 376644, G->time + 0.00999999978f);
	// self.endtime = time + self.speed;
	QSETF(G->self, fld::endtime, 376648, G->time + E(G->self)->speed);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 376650, G->time);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7083, 5);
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
		QCPP_LEAVE(); return;
	}
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror("rotate_door without target.");
		QBUILTIN(qb::objerror, QSTR(62282, "rotate_door without target."));
	}
	// self.dest1 = '0 0 0';
	QSETV3(G->self, fld::dest1, 376677, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.dest2 = self.angles;
	QSETV3(G->self, fld::dest2, 376680, E(G->self)->angles);
	// self.angles = self.dest1;
	QSETV3(G->self, fld::angles, 376683, E(G->self)->dest1);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 2;
		QSETF(G->self, fld::speed, 376687, 2.0f);
	}
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 376689, 0.0f);
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// self.dmg = 2;
		QSETF(G->self, fld::dmg, 376693, 2.0f);
		// else if(self.dmg < 0)
	}
	else if (E(G->self)->dmg < 0.0f)
	{
		// self.dmg = 0;
		QSETF(G->self, fld::dmg, 376699, 0.0f);
	}
	// if(self.sounds == 0)
	if (E(G->self)->sounds == 0.0f)
	{
		// self.sounds = 1;
		QSETF(G->self, fld::sounds, 376704, 1.0f);
	}
	// if(self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// precache_sound("doors/latch2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56708, "doors/latch2.wav"));
		// precache_sound("doors/winch2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56709, "doors/winch2.wav"));
		// precache_sound("doors/drclos4.wav");
		QBUILTIN(qb::precache_sound, QSTR(55537, "doors/drclos4.wav"));
		// self.noise1 = "doors/latch2.wav";
		QSETI(G->self, fld::noise1, 376715, QSTR(56708, "doors/latch2.wav"));
		// self.noise2 = "doors/winch2.wav";
		QSETI(G->self, fld::noise2, 376717, QSTR(56709, "doors/winch2.wav"));
		// self.noise3 = "doors/drclos4.wav";
		QSETI(G->self, fld::noise3, 376719, QSTR(55537, "doors/drclos4.wav"));
	}
	// if(self.sounds == 2)
	if (E(G->self)->sounds == 2.0f)
	{
		// precache_sound("doors/airdoor1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56710, "doors/airdoor1.wav"));
		// precache_sound("doors/airdoor2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56711, "doors/airdoor2.wav"));
		// self.noise2 = "doors/airdoor1.wav";
		QSETI(G->self, fld::noise2, 376728, QSTR(56710, "doors/airdoor1.wav"));
		// self.noise1 = "doors/airdoor2.wav";
		QSETI(G->self, fld::noise1, 376730, QSTR(56711, "doors/airdoor2.wav"));
		// self.noise3 = "doors/airdoor2.wav";
		QSETI(G->self, fld::noise3, 376732, QSTR(56711, "doors/airdoor2.wav"));
	}
	// if(self.sounds == 3)
	if (E(G->self)->sounds == 3.0f)
	{
		// precache_sound("doors/basesec1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56712, "doors/basesec1.wav"));
		// precache_sound("doors/basesec2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56713, "doors/basesec2.wav"));
		// self.noise2 = "doors/basesec1.wav";
		QSETI(G->self, fld::noise2, 376741, QSTR(56712, "doors/basesec1.wav"));
		// self.noise1 = "doors/basesec2.wav";
		QSETI(G->self, fld::noise1, 376743, QSTR(56713, "doors/basesec2.wav"));
		// self.noise3 = "doors/basesec2.wav";
		QSETI(G->self, fld::noise3, 376745, QSTR(56713, "doors/basesec2.wav"));
	}
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 376747, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 376749, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.state = STATE_CLOSED;
	QSETF(G->self, fld::state, 376761, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = rotate_door_use;
	QSETI(G->self, fld::use, 376763, G->rotate_door_use);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 376765, G->SUB_Null);
	// };
	QCPP_LEAVE(); return;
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
