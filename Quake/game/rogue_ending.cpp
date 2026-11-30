// rogue_ending.cpp -- the game code of QuakeC's rogue_ending.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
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
constexpr int model = 29;
constexpr int yaw_speed = 86;
constexpr int view_ofs = 62;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int modelindex = 0;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int targetname = 91;
constexpr int angles = 19;
constexpr int v_angle = 70;
constexpr int classname = 28;
constexpr int frame = 30;
constexpr int goalentity = 88;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int health = 48;
constexpr int effects = 32;
constexpr int target = 90;
constexpr int movetarget = 516;
constexpr int owner = 95;
constexpr int ideal_yaw = 85;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int vectoangles = 44;
constexpr int objerror = 10;
constexpr int remove = 14;
constexpr int WriteVec3 = 273;
constexpr int pointcontents = 36;
constexpr int movetogoal = 45;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// rogue_ending.qc:45
void ending_for_coop ()
{
	QCPP_ENTERF(7320, 21);
	// intermission_exittime = time + 10000000;    // never allow exit
	G->intermission_exittime = G->time + 10000000.0f;
	// intermission_running = 1;
	G->intermission_running = 1.0f;
	// self.model = "";
	QSETI(G->self, fld::model, 381728, QSTR(53425, ""));
	// self.yaw_speed = 20;
	QSETF(G->self, fld::yaw_speed, 381730, 20.0f);
	// self.view_ofs = '0 0 0';
	QSETV3(G->self, fld::view_ofs, 381732, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 381734, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 381736, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 381738, 0.0f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 381740, 0.0f);
	// setorigin(self, self.origin + '0 0 48');
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 48.0f));
	// WriteByte(MSG_ALL, SVC_FINALE);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (MSG_ALL, "You have destroyed Quake's\nTemporal Teleporter. His assault\non Time has been defeated.");
	qc::WriteString(G->VR_ATT_DAGGER_, QSTR(62378, "You have destroyed Quake's\nTemporal Teleporter. His assault\n..."));
	// ending_remove_stuff();
	qc::ending_remove_stuff();
	// theMachine.think = time_crash_think;
	QSETI(G->theMachine, fld::think, 381754, G->time_crash_think);
	// theMachine.nextthink = time + 0.1;
	QSETF(G->theMachine, fld::nextthink, 381757, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:72
void xpackEnding ()
{
	QCPP_ENTERF(7321, 2);
	int cameraview;
	// if(coop)
	if (G->coop != 0.0f)
	{
		// ending_for_coop();
		qc::ending_for_coop();
		// return;
		QCPP_LEAVE(); return;
	}
	// intermission_exittime = time + 10000000;    // never allow exit
	G->intermission_exittime = G->time + 10000000.0f;
	// intermission_running = 1;
	G->intermission_running = 1.0f;
	// WriteByte(MSG_ALL, SVC_CUTSCENE);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_PLASMA_GUN_);
	// WriteString (MSG_ALL, "");
	qc::WriteString(G->VR_ATT_DAGGER_, QSTR(53425, ""));
	// cameraview = find(world, targetname, "cameraview");
	cameraview = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(62379, "cameraview"));
	// if(cameraview == world)
	if (cameraview == G->world)
	{
		// ending_for_coop();
		qc::ending_for_coop();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 381781, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 381783, 0.0f);
	// spawn_actor(self);
	qc::spawn_actor(G->self);
	// move_camera(self);
	qc::move_camera(G->self);
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:101
void track_camera ()
{
	QCPP_ENTERF(7322, 6);
	glm::vec3 cameraAngle;
	// cameraAngle = theActor.origin - self.origin;
	cameraAngle = E(G->theActor)->origin - E(G->self)->origin;
	// cameraAngle_z = 0 - cameraAngle_z;
	cameraAngle.z = 0.0f - cameraAngle.z;
	// self.angles = vectoangles (cameraAngle);
	QBUILTIN(qb::vectoangles, cameraAngle);
	QSETV3(G->self, fld::angles, 381796, QV(OFS_RETURN));
	// self.v_angle = self.angles;
	QSETV3(G->self, fld::v_angle, 381799, E(G->self)->angles);
	// self.think = track_camera;
	QSETI(G->self, fld::think, 381801, G->track_camera);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 381804, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:114
void move_camera (int)
{
	QCPP_ENTERF(7323, 4);
	int cameraPoint;
	glm::vec3 cameraAngle;
	// cameraPoint = find(world, targetname, "cameraview");
	cameraPoint = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(62379, "cameraview"));
	// if(cameraPoint == world)
	if (cameraPoint == G->world)
	{
		// objerror ("Could not find camerapoint!");
		QBUILTIN(qb::objerror, QSTR(62380, "Could not find camerapoint!"));
	}
	// self.model = "";
	QSETI(G->self, fld::model, 381816, QSTR(53425, ""));
	// self.yaw_speed = 20;
	QSETF(G->self, fld::yaw_speed, 381818, 20.0f);
	// self.view_ofs = '0 0 0';
	QSETV3(G->self, fld::view_ofs, 381820, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 381822, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 381824, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 381826, 0.0f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 381828, 0.0f);
	// setorigin(self, cameraPoint.origin);
	QBUILTIN(qb::setorigin, G->self, E(cameraPoint)->origin);
	// cameraAngle = theActor.origin - self.origin;
	cameraAngle = E(G->theActor)->origin - E(G->self)->origin;
	// self.angles = vectoangles (cameraAngle);
	QBUILTIN(qb::vectoangles, cameraAngle);
	QSETV3(G->self, fld::angles, 381838, QV(OFS_RETURN));
	// self.v_angle = self.angles;
	QSETV3(G->self, fld::v_angle, 381841, E(G->self)->angles);
	// self.think = track_camera;
	QSETI(G->self, fld::think, 381843, G->track_camera);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 381846, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:140
void ending_remove_stuff ()
{
	QCPP_ENTERF(7324, 4);
	int curEnt;
	// curEnt = find(world, classname, "ltrail_start");
	curEnt = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56611, "ltrail_start"));
	// while(curEnt)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!curEnt) break;
		// remove(curEnt);
		QBUILTIN(qb::remove, curEnt);
		// curEnt = find(world, classname, "ltrail_start");
		curEnt = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56611, "ltrail_start"));
	}
	// }
	// curEnt = find(world, classname, "item_time_core");
	curEnt = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62381, "item_time_core"));
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, curEnt.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(curEnt)->origin);
	// WriteByte(MSG_BROADCAST, 230);
	qc::WriteByte(G->cVR_OffHand, 230.0f);
	// WriteByte(MSG_BROADCAST, 5);
	qc::WriteByte(G->cVR_OffHand, 5.0f);
	// curEnt.think = SUB_Remove;
	QSETI(curEnt, fld::think, 381883, G->SUB_Remove);
	// curEnt.nextthink = time + 0.1;
	QSETF(curEnt, fld::nextthink, 381886, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:165
void actor_run ()
{
	QCPP_ENTERF(7325, 2);
	int pointOne;
	[[maybe_unused]] glm::vec3 dist;
	// if(pointcontents(self.origin) == CONTENT_LAVA)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_LAVA_)
	{
		// pointOne = find(world, targetname, "point1");
		pointOne = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(62382, "point1"));
		// if(pointOne != world)
		if (pointOne != G->world)
		{
			// setorigin(self, pointOne.origin);
			QBUILTIN(qb::setorigin, G->self, E(pointOne)->origin);
		}
		// if(self.goalentity.targetname == "endpoint1")
	}
	if (QCPP_SEQ(E(E(G->self)->goalentity)->targetname, QSTR(62383, "endpoint1")))
	{
		// actorStage = STAGE_AT_POINT1;
		G->actorStage = G->VR_ATT_DAGGER_;
		// self.think = actor_control;
		QSETI(G->self, fld::think, 381908, G->actor_control);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 381911, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.goalentity.targetname == "endpoint2")
	if (QCPP_SEQ(E(E(G->self)->goalentity)->targetname, QSTR(62384, "endpoint2")))
	{
		// actorStage = STAGE_AT_POINT2;
		G->actorStage = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// self.think = actor_control;
		QSETI(G->self, fld::think, 381919, G->actor_control);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 381922, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.frame = self.frame + 1;
	QSETF(G->self, fld::frame, 381927, E(G->self)->frame + 1.0f);
	// if(self.frame > 11)
	if (E(G->self)->frame > 11.0f)
	{
		// self.frame = 6;
		QSETF(G->self, fld::frame, 381932, 6.0f);
	}
	// dist = self.goalentity.origin - self.origin;
	dist = E(E(G->self)->goalentity)->origin - E(G->self)->origin;
	// movetogoal (15);
	QBUILTIN(qb::movetogoal, 15.0f);
	// self.think = actor_run;
	QSETI(G->self, fld::think, 381940, G->actor_run);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 381943, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:204
void actor_fire1 ()
{
	QCPP_ENTERF(7326, 14);
	// void() actor_fire1 =[$rockatt1, actor_fire2 ]
	QCPP_STATE(107.0f, G->actor_fire2);
	// self.goalentity = theMachine;
	QSETI(G->self, fld::goalentity, 381947, G->theMachine);
	// theMachine.th_pain = time_crash_pain;
	QSETI(G->theMachine, fld::th_pain, 381949, G->time_crash_pain);
	// theMachine.th_die = time_crash_die;
	QSETI(G->theMachine, fld::th_die, 381951, G->time_crash_die);
	// theMachine.health = 1;
	QSETF(G->theMachine, fld::health, 381953, 1.0f);
	// self.angles = vectoangles (self.goalentity.origin - self.origin);
	QBUILTIN(qb::vectoangles, E(E(G->self)->goalentity)->origin - E(G->self)->origin);
	QSETV3(G->self, fld::angles, 381960, QV(OFS_RETURN));
	// self.v_angle = self.angles;
	QSETV3(G->self, fld::v_angle, 381963, E(G->self)->angles);
	// self.v_angle_x = 0 - self.angles_x;
	QSETF(G->self, fld::v_angle, 381967, 0.0f - E(G->self)->angles.x);
	// self.effects = EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 381969, G->VR_ATT_DAGGER_);
	// sound(self, CHAN_WEAPON, "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56737, "weapons/sgun1.wav"), 1.0f, G->TRUE_);
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// VR_LaunchRocket(self, self.origin + v_forward * 8 + '0 0 16', v_forward);
	qc::VR_LaunchRocket(G->self, (E(G->self)->origin + (G->v_forward * 8.0f)) + glm::vec3(0.0f, 0.0f, 16.0f), G->v_forward);
	// WriteByte(MSG_ALL, SVC_FINALE);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (MSG_ALL, "\nFinally, Quake's Temporal Teleporter\nyields to your assault. A high\npitched scream emits from the\ndevastated device as stressed stee
	qc::WriteString(G->VR_ATT_DAGGER_, QSTR(62385, "\nFinally, Quake's Temporal Teleporter\nyields to your assault..."));
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:225
void actor_fire2 ()
{
	QCPP_ENTERF(7327, 9);
	// void() actor_fire2 =[$rockatt2, actor_fire3 ]
	QCPP_STATE(108.0f, G->actor_fire3);
	// {self.v_angle_x = 0; self.angles_x = 0; self.nextthink=time+0.15;};
	QSETF(G->self, fld::v_angle, 381995, 0.0f);
	QSETF(G->self, fld::angles, 381997, 0.0f);
	QSETF(G->self, fld::nextthink, 382000, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:227
void actor_fire3 ()
{
	QCPP_ENTERF(7328, 5);
	// void() actor_fire3 =[$rockatt3, actor_fire4 ] {self.nextthink=time+0.15;};
	QCPP_STATE(109.0f, G->actor_fire4);
	QSETF(G->self, fld::nextthink, 382005, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:228
void actor_fire4 ()
{
	QCPP_ENTERF(7329, 5);
	// void() actor_fire4 =[$rockatt4, actor_fire5 ] {self.nextthink=time+0.15;};
	QCPP_STATE(110.0f, G->actor_fire5);
	QSETF(G->self, fld::nextthink, 382010, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:229
void actor_fire5 ()
{
	QCPP_ENTERF(7330, 5);
	// void() actor_fire5 =[$rockatt5, actor_fire6 ]
	QCPP_STATE(111.0f, G->actor_fire6);
	// self.nextthink=time+0.15;
	QSETF(G->self, fld::nextthink, 382015, G->time + 0.150000006f);
	// ending_remove_stuff();
	qc::ending_remove_stuff();
	// if(theMachine.health > 0)
	if (E(G->theMachine)->health > 0.0f)
	{
		// theMachine.think = time_crash_think;
		QSETI(G->theMachine, fld::think, 382021, G->time_crash_think);
		// theMachine.nextthink = time + 0.1;
		QSETF(G->theMachine, fld::nextthink, 382024, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:239
void actor_fire6 ()
{
	QCPP_ENTERF(7331, 7);
	// void() actor_fire6 =[$rockatt6, actor_fire7 ]
	QCPP_STATE(112.0f, G->actor_fire7);
	// { self.effects=0;self.nextthink=time+0.15;};
	QSETF(G->self, fld::effects, 382028, 0.0f);
	QSETF(G->self, fld::nextthink, 382031, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:241
void actor_fire7 ()
{
	QCPP_ENTERF(7332, 5);
	// void() actor_fire7 =[$stand1,  actor_fire8 ] {self.nextthink=time+0.15;};
	QCPP_STATE(12.0f, G->actor_fire8);
	QSETF(G->self, fld::nextthink, 382036, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:242
void actor_fire8 ()
{
	QCPP_ENTERF(7333, 5);
	// void() actor_fire8 =[$stand2,  actor_fire9 ] {self.nextthink=time+0.15;};
	QCPP_STATE(13.0f, G->actor_fire9);
	QSETF(G->self, fld::nextthink, 382041, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:243
void actor_fire9 ()
{
	QCPP_ENTERF(7334, 5);
	// void() actor_fire9 =[$stand3,  actor_fire10 ] {self.nextthink=time+0.15;};
	QCPP_STATE(14.0f, G->actor_fire10);
	QSETF(G->self, fld::nextthink, 382046, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:244
void actor_fire10 ()
{
	QCPP_ENTERF(7335, 5);
	// void() actor_fire10 =[$stand4, actor_fire11 ] {self.nextthink=time+0.15;};
	QCPP_STATE(15.0f, G->actor_fire11);
	QSETF(G->self, fld::nextthink, 382051, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:245
void actor_fire11 ()
{
	QCPP_ENTERF(7336, 5);
	// void() actor_fire11 =[$stand5, actor_fire12 ] {self.nextthink=time+0.15;};
	QCPP_STATE(16.0f, G->actor_fire12);
	QSETF(G->self, fld::nextthink, 382056, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:246
void actor_fire12 ()
{
	QCPP_ENTERF(7337, 5);
	// void() actor_fire12 =[$stand1, actor_fire13 ] {self.nextthink=time+0.15;};
	QCPP_STATE(12.0f, G->actor_fire13);
	QSETF(G->self, fld::nextthink, 382061, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:247
void actor_fire13 ()
{
	QCPP_ENTERF(7338, 5);
	// void() actor_fire13 =[$stand2, actor_fire14 ] {self.nextthink=time+0.15;};
	QCPP_STATE(13.0f, G->actor_fire14);
	QSETF(G->self, fld::nextthink, 382066, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:248
void actor_fire14 ()
{
	QCPP_ENTERF(7339, 5);
	// void() actor_fire14 =[$stand3, actor_fire15 ] {self.nextthink=time+0.15;};
	QCPP_STATE(14.0f, G->actor_fire15);
	QSETF(G->self, fld::nextthink, 382071, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:249
void actor_fire15 ()
{
	QCPP_ENTERF(7340, 5);
	// void() actor_fire15 =[$stand4, actor_fire16 ] {self.nextthink=time+0.15;};
	QCPP_STATE(15.0f, G->actor_fire16);
	QSETF(G->self, fld::nextthink, 382076, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:250
void actor_fire16 ()
{
	QCPP_ENTERF(7341, 5);
	// void() actor_fire16 =[$stand5, actor_fire17 ] {self.nextthink=time+0.15;};
	QCPP_STATE(16.0f, G->actor_fire17);
	QSETF(G->self, fld::nextthink, 382081, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:251
void actor_fire17 ()
{
	QCPP_ENTERF(7342, 5);
	// void() actor_fire17 =[$stand1, actor_fire18 ] {self.nextthink=time+0.15;};
	QCPP_STATE(12.0f, G->actor_fire18);
	QSETF(G->self, fld::nextthink, 382086, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:252
void actor_fire18 ()
{
	QCPP_ENTERF(7343, 5);
	// void() actor_fire18 =[$stand2, actor_fire19 ] {self.nextthink=time+0.15;};
	QCPP_STATE(13.0f, G->actor_fire19);
	QSETF(G->self, fld::nextthink, 382091, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:253
void actor_fire19 ()
{
	QCPP_ENTERF(7344, 5);
	// void() actor_fire19 =[$stand3, actor_fire20 ] {self.nextthink=time+0.15;};
	QCPP_STATE(14.0f, G->actor_fire20);
	QSETF(G->self, fld::nextthink, 382096, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:254
void actor_fire20 ()
{
	QCPP_ENTERF(7345, 5);
	// void() actor_fire20 =[$stand4, actor_fire21 ] {self.nextthink=time+0.15;};
	QCPP_STATE(15.0f, G->actor_fire21);
	QSETF(G->self, fld::nextthink, 382101, G->time + 0.150000006f);
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:255
void actor_fire21 ()
{
	QCPP_ENTERF(7346, 6);
	// void() actor_fire21 =[$stand5, actor_control ]
	QCPP_STATE(16.0f, G->actor_control);
	// self.nextthink=time+0.15;
	QSETF(G->self, fld::nextthink, 382106, G->time + 0.150000006f);
	// actorStage = STAGE_TO_POINT2;
	G->actorStage = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:262
void actor_teleport ()
{
	QCPP_ENTERF(7347, 2);
	// spawn_tfog(self.origin);
	qc::spawn_tfog(E(G->self)->origin);
	// self.model = string_null;
	QSETI(G->self, fld::model, 382112, G->string_null);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 382114, G->SUB_Null);
	// self.nextthink = time + 999999;
	QSETF(G->self, fld::nextthink, 382117, G->time + 999999.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:270
void actor_control ()
{
	QCPP_ENTERF(7348, 2);
	// if(actorStage == STAGE_START)
	if (G->actorStage == G->cVR_OffHand)
	{
		// self.target = "point1";
		QSETI(G->self, fld::target, 382122, QSTR(62382, "point1"));
		// self.movetarget = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::movetarget, 382128, I(OFS_RETURN));
		// self.goalentity = self.movetarget;
		QSETI(G->self, fld::goalentity, 382131, E(G->self)->movetarget);
		// if(self.goalentity == world)
		if (E(G->self)->goalentity == G->world)
		{
			// objerror ("End Sequence point1 placing screwed up!");
			QBUILTIN(qb::objerror, QSTR(62386, "End Sequence point1 placing screwed up!"));
		}
		// self.frame = 6;
		QSETF(G->self, fld::frame, 382138, 6.0f);
		// self.think = actor_run;
		QSETI(G->self, fld::think, 382140, G->actor_run);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 382143, G->time + 0.100000001f);
		// actorStage = STAGE_TO_POINT1;
		G->actorStage = G->TRUE_;
		// };
		QCPP_LEAVE(); return;
	}
	// else if(actorStage == STAGE_AT_POINT1)
	if (G->actorStage == G->VR_ATT_DAGGER_)
	{
		// self.target = "machine";
		QSETI(G->self, fld::target, 382149, QSTR(62387, "machine"));
		// self.movetarget = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::movetarget, 382155, I(OFS_RETURN));
		// self.goalentity = self.movetarget;
		QSETI(G->self, fld::goalentity, 382158, E(G->self)->movetarget);
		// if(self.goalentity == world)
		if (E(G->self)->goalentity == G->world)
		{
			// objerror ("End Sequence machine placing screwed up!");
			QBUILTIN(qb::objerror, QSTR(62388, "End Sequence machine placing screwed up!"));
		}
		// actorStage = STAGE_FIRING;
		G->actorStage = G->AID_LAVA_NAILS_;
		// self.think = actor_fire1;
		QSETI(G->self, fld::think, 382166, G->actor_fire1);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 382169, G->time + 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(actorStage == STAGE_AT_POINT2)
	if (G->actorStage == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.frame = $stand1;
		QSETF(G->self, fld::frame, 382174, 12.0f);
		// self.think = actor_teleport;
		QSETI(G->self, fld::think, 382176, G->actor_teleport);
		// self.nextthink = time + 2;
		QSETF(G->self, fld::nextthink, 382179, G->time + 2.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(actorStage == STAGE_TO_POINT2)
	if (G->actorStage == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.target = "timepod";
		QSETI(G->self, fld::target, 382184, QSTR(62389, "timepod"));
		// SUB_UseTargets();
		qc::SUB_UseTargets();
		// self.target = "point2";
		QSETI(G->self, fld::target, 382187, QSTR(62390, "point2"));
		// self.movetarget = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::movetarget, 382193, I(OFS_RETURN));
		// self.goalentity = self.movetarget;
		QSETI(G->self, fld::goalentity, 382196, E(G->self)->movetarget);
		// if(self.goalentity == world)
		if (E(G->self)->goalentity == G->world)
		{
			// objerror ("End Sequence point2 placing screwed up!");
			QBUILTIN(qb::objerror, QSTR(62391, "End Sequence point2 placing screwed up!"));
		}
		// self.frame = 6;
		QSETF(G->self, fld::frame, 382203, 6.0f);
		// self.think = actor_run;
		QSETI(G->self, fld::think, 382205, G->actor_run);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 382208, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_ending.qc:320
void spawn_actor (int)
{
	QCPP_ENTERF(7349, 1);
	int pointOne;
	// theActor = spawn();
	G->theActor = QBUILTINI(qb::spawn);
	// theActor.owner = self;
	QSETI(G->theActor, fld::owner, 382213, G->self);
	// theActor.classname = "actor";
	QSETI(G->theActor, fld::classname, 382215, QSTR(62392, "actor"));
	// theActor.health = 100;
	QSETF(G->theActor, fld::health, 382217, 100.0f);
	// theActor.solid = SOLID_SLIDEBOX;
	QSETF(G->theActor, fld::solid, 382219, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// theActor.movetype = MOVETYPE_STEP;
	QSETF(G->theActor, fld::movetype, 382221, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// theActor.frame = self.frame;
	QSETF(G->theActor, fld::frame, 382224, E(G->self)->frame);
	// setmodel(theActor, "progs/player.mdl");
	QBUILTIN(qb::setmodel, G->theActor, QSTR(55482, "progs/player.mdl"));
	// setorigin(theActor, self.origin);
	QBUILTIN(qb::setorigin, G->theActor, E(G->self)->origin);
	// setsize(theActor, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->theActor, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// theActor.view_ofs = '0 0 22';
	QSETV3(G->theActor, fld::view_ofs, 382236, glm::vec3(0.0f, 0.0f, 22.0f));
	// theActor.angles = self.angles;
	QSETV3(G->theActor, fld::angles, 382239, E(G->self)->angles);
	// theActor.ideal_yaw = theActor.angles * '0 1 0';
	QSETF(G->theActor, fld::ideal_yaw, 382243, qdot(E(G->theActor)->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
	// if(!theActor.yaw_speed)
	if (!QI(E(G->theActor)->yaw_speed))
	{
		// theActor.yaw_speed = 20;
		QSETF(G->theActor, fld::yaw_speed, 382247, 20.0f);
	}
	// theActor.view_ofs = '0 0 25';
	QSETV3(G->theActor, fld::view_ofs, 382249, glm::vec3(0.0f, 0.0f, 25.0f));
	// theActor.flags = theActor.flags | FL_MONSTER;
	QSETF(G->theActor, fld::flags, 382253, (float)((int)E(G->theActor)->flags | (int)G->FL_MONSTER_));
	// actorStage = STAGE_START;
	G->actorStage = G->cVR_OffHand;
	// if(pointcontents(theActor.origin) == CONTENT_LAVA)
	QBUILTIN(qb::pointcontents, E(G->theActor)->origin);
	if (F(OFS_RETURN) == G->CONTENT_LAVA_)
	{
		// pointOne = find(world, targetname, "point1");
		pointOne = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(62382, "point1"));
		// if(pointOne != world)
		if (pointOne != G->world)
		{
			// setorigin(theActor, pointOne.origin);
			QBUILTIN(qb::setorigin, G->theActor, E(pointOne)->origin);
		}
		// theActor.think = actor_control;
	}
	QSETI(G->theActor, fld::think, 382270, G->actor_control);
	// theActor.nextthink = time + 0.1;
	QSETF(G->theActor, fld::nextthink, 382273, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ending_for_coop ()
{
	float *const qg = qcvm->globals;
	qc::ending_for_coop ();
	QCPP_DONEG();
}
void xpackEnding ()
{
	float *const qg = qcvm->globals;
	qc::xpackEnding ();
	QCPP_DONEG();
}
void track_camera ()
{
	float *const qg = qcvm->globals;
	qc::track_camera ();
	QCPP_DONEG();
}
void move_camera ()
{
	float *const qg = qcvm->globals;
	qc::move_camera (I(OFS_PARM0));
	QCPP_DONEG();
}
void ending_remove_stuff ()
{
	float *const qg = qcvm->globals;
	qc::ending_remove_stuff ();
	QCPP_DONEG();
}
void actor_run ()
{
	float *const qg = qcvm->globals;
	qc::actor_run ();
	QCPP_DONEG();
}
void actor_fire1 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire1 ();
	QCPP_DONEG();
}
void actor_fire2 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire2 ();
	QCPP_DONEG();
}
void actor_fire3 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire3 ();
	QCPP_DONEG();
}
void actor_fire4 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire4 ();
	QCPP_DONEG();
}
void actor_fire5 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire5 ();
	QCPP_DONEG();
}
void actor_fire6 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire6 ();
	QCPP_DONEG();
}
void actor_fire7 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire7 ();
	QCPP_DONEG();
}
void actor_fire8 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire8 ();
	QCPP_DONEG();
}
void actor_fire9 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire9 ();
	QCPP_DONEG();
}
void actor_fire10 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire10 ();
	QCPP_DONEG();
}
void actor_fire11 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire11 ();
	QCPP_DONEG();
}
void actor_fire12 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire12 ();
	QCPP_DONEG();
}
void actor_fire13 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire13 ();
	QCPP_DONEG();
}
void actor_fire14 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire14 ();
	QCPP_DONEG();
}
void actor_fire15 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire15 ();
	QCPP_DONEG();
}
void actor_fire16 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire16 ();
	QCPP_DONEG();
}
void actor_fire17 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire17 ();
	QCPP_DONEG();
}
void actor_fire18 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire18 ();
	QCPP_DONEG();
}
void actor_fire19 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire19 ();
	QCPP_DONEG();
}
void actor_fire20 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire20 ();
	QCPP_DONEG();
}
void actor_fire21 ()
{
	float *const qg = qcvm->globals;
	qc::actor_fire21 ();
	QCPP_DONEG();
}
void actor_teleport ()
{
	float *const qg = qcvm->globals;
	qc::actor_teleport ();
	QCPP_DONEG();
}
void actor_control ()
{
	float *const qg = qcvm->globals;
	qc::actor_control ();
	QCPP_DONEG();
}
void spawn_actor ()
{
	float *const qg = qcvm->globals;
	qc::spawn_actor (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
