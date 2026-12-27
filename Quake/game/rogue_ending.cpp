// rogue_ending.cpp -- the game code of QuakeC's rogue_ending.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/weapons.h"
#include "gview/rogue_ending.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_achieve.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int angles = 19;
constexpr int v_angle = 70;
constexpr int classname = 28;
constexpr int ideal_yaw = 85;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ending_for_coop = 7320;
constexpr int xpackEnding = 7321;
constexpr int track_camera = 7322;
constexpr int move_camera = 7323;
constexpr int ending_remove_stuff = 7324;
constexpr int actor_run = 7325;
constexpr int actor_fire1 = 7326;
constexpr int actor_fire2 = 7327;
constexpr int actor_fire3 = 7328;
constexpr int actor_fire4 = 7329;
constexpr int actor_fire5 = 7330;
constexpr int actor_fire6 = 7331;
constexpr int actor_fire7 = 7332;
constexpr int actor_fire8 = 7333;
constexpr int actor_fire9 = 7334;
constexpr int actor_fire10 = 7335;
constexpr int actor_fire11 = 7336;
constexpr int actor_fire12 = 7337;
constexpr int actor_fire13 = 7338;
constexpr int actor_fire14 = 7339;
constexpr int actor_fire15 = 7340;
constexpr int actor_fire16 = 7341;
constexpr int actor_fire17 = 7342;
constexpr int actor_fire18 = 7343;
constexpr int actor_fire19 = 7344;
constexpr int actor_fire20 = 7345;
constexpr int actor_fire21 = 7346;
constexpr int actor_teleport = 7347;
constexpr int actor_control = 7348;
constexpr int spawn_actor = 7349;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm actor {62392}; // "actor"
constexpr game::StrImm cameraview {62379}; // "cameraview"
constexpr game::StrImm could_not_find_camerapoint {62380}; // "Could not find camerapoint!"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm end_sequence_machine_placing_screwed_up {62388}; // "End Sequence machine placing screwed up!"
constexpr game::StrImm end_sequence_point1_placing_screwed_up {62386}; // "End Sequence point1 placing screwed up!"
constexpr game::StrImm end_sequence_point2_placing_screwed_up {62391}; // "End Sequence point2 placing screwed up!"
constexpr game::StrImm endpoint1 {62383}; // "endpoint1"
constexpr game::StrImm endpoint2 {62384}; // "endpoint2"
constexpr game::StrImm item_time_core {62381}; // "item_time_core"
constexpr game::StrImm ltrail_start {56611}; // "ltrail_start"
constexpr game::StrImm machine {62387}; // "machine"
constexpr game::StrImm nl_finally_quake_s_temporal_teleporter {
    62385}; // "\nFinally, Quake's Temporal Teleporter\nyields to your as..."
constexpr game::StrImm point1 {62382}; // "point1"
constexpr game::StrImm point2 {62390}; // "point2"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm timepod {62389}; // "timepod"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
constexpr game::StrImm you_have_destroyed_quake_s_nl {62378}; // "You have destroyed Quake's\nTemporal Teleporter. His assa..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_ending.qc:45
void ending_for_coop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ending_for_coop);
	// intermission_exittime = time + 10000000;    // never allow exit
	G->intermission_exittime = G->time + 10000000.0f;
	// intermission_running = 1;
	G->intermission_running = 1.0f;
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// self.yaw_speed = 20;
	self.set (&qfields::yaw_speed, 20.0f);
	// self.view_ofs = '0 0 0';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// setorigin(self, self.origin + '0 0 48');
	bi::setorigin (self, self->origin + glm::vec3 (0.0f, 0.0f, 48.0f));
	// WriteByte(MSG_ALL, SVC_FINALE);
	qc::WriteByte (to::everyone (), G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (MSG_ALL, "You have destroyed Quake's\nTemporal Teleporter. His assault\non Time has been defeated.");
	qc::WriteString (to::everyone (), qstr::you_have_destroyed_quake_s_nl);
	// ending_remove_stuff();
	qc::ending_remove_stuff ();
	// theMachine.think = time_crash_think;
	G->theMachine.set (&qfields::think, G->time_crash_think);
	// theMachine.nextthink = time + 0.1;
	G->theMachine.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_ending.qc:72
void xpackEnding (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::xpackEnding);
	int cameraview;
	// if(coop)
	if (G->coop != 0.0f)
	{
		// ending_for_coop();
		qc::ending_for_coop (self);
		// return;
		return;
	}
	// intermission_exittime = time + 10000000;    // never allow exit
	G->intermission_exittime = G->time + 10000000.0f;
	// intermission_running = 1;
	G->intermission_running = 1.0f;
	// WriteByte(MSG_ALL, SVC_CUTSCENE);
	qc::WriteByte (to::everyone (), G->IID_PLASMA_GUN_);
	// WriteString (MSG_ALL, "");
	qc::WriteString (to::everyone (), qstr::empty);
	// cameraview = find(world, targetname, "cameraview");
	cameraview = bi::find (G->world, fld::targetname, qstr::cameraview).ofs ();
	// if(cameraview == world)
	if (cameraview == G->world.ofs ())
	{
		// ending_for_coop();
		qc::ending_for_coop (self);
		// return;
		return;
	}
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// spawn_actor(self);
	qc::spawn_actor (self, self);
	// move_camera(self);
	qc::move_camera (self, self);
	// };
}

// rogue_ending.qc:101
void track_camera (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::track_camera);
	glm::vec3 cameraAngle;
	// cameraAngle = theActor.origin - self.origin;
	cameraAngle = E (G->theActor)->origin - self->origin;
	// cameraAngle_z = 0 - cameraAngle_z;
	cameraAngle.z = 0.0f - cameraAngle.z;
	// self.angles = vectoangles (cameraAngle);
	self.set (&qfields::angles, bi::vectoangles (cameraAngle));
	// self.v_angle = self.angles;
	self.set (&qfields::v_angle, self->angles);
	// self.think = track_camera;
	self.set (&qfields::think, G->track_camera);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_ending.qc:114
void move_camera (Ent self, Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::move_camera);
	int cameraPoint;
	glm::vec3 cameraAngle;
	// cameraPoint = find(world, targetname, "cameraview");
	cameraPoint = bi::find (G->world, fld::targetname, qstr::cameraview).ofs ();
	// if(cameraPoint == world)
	if (cameraPoint == G->world.ofs ())
	{
		// objerror ("Could not find camerapoint!");
		bi::objerror (qstr::could_not_find_camerapoint);
	}
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// self.yaw_speed = 20;
	self.set (&qfields::yaw_speed, 20.0f);
	// self.view_ofs = '0 0 0';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// setorigin(self, cameraPoint.origin);
	bi::setorigin (self, E (cameraPoint)->origin);
	// cameraAngle = theActor.origin - self.origin;
	cameraAngle = E (G->theActor)->origin - self->origin;
	// self.angles = vectoangles (cameraAngle);
	self.set (&qfields::angles, bi::vectoangles (cameraAngle));
	// self.v_angle = self.angles;
	self.set (&qfields::v_angle, self->angles);
	// self.think = track_camera;
	self.set (&qfields::think, G->track_camera);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// rogue_ending.qc:140
void ending_remove_stuff ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ending_remove_stuff);
	int curEnt;
	// curEnt = find(world, classname, "ltrail_start");
	curEnt = bi::find (G->world, fld::classname, qstr::ltrail_start).ofs ();
	// while(curEnt)
	for (;;)
	{
		frame.loop ();
		if (!curEnt)
			break;
		// remove(curEnt);
		bi::remove (Ent (curEnt));
		// curEnt = find(world, classname, "ltrail_start");
		curEnt = bi::find (G->world, fld::classname, qstr::ltrail_start).ofs ();
	}
	// }
	// curEnt = find(world, classname, "item_time_core");
	curEnt = bi::find (G->world, fld::classname, qstr::item_time_core).ofs ();
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, curEnt.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (curEnt)->origin);
	// WriteByte(MSG_BROADCAST, 230);
	qc::WriteByte (to::everyoneLossy (), 230.0f);
	// WriteByte(MSG_BROADCAST, 5);
	qc::WriteByte (to::everyoneLossy (), 5.0f);
	// curEnt.think = SUB_Remove;
	Ent (curEnt).set (&qfields::think, G->SUB_Remove);
	// curEnt.nextthink = time + 0.1;
	Ent (curEnt).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_ending.qc:165
void actor_run (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_run);
	int pointOne;
	[[maybe_unused]] glm::vec3 dist;
	// if(pointcontents(self.origin) == CONTENT_LAVA)
	if (bi::pointcontents (self->origin) == G->CONTENT_LAVA_)
	{
		// pointOne = find(world, targetname, "point1");
		pointOne = bi::find (G->world, fld::targetname, qstr::point1).ofs ();
		// if(pointOne != world)
		if (pointOne != G->world.ofs ())
		{
			// setorigin(self, pointOne.origin);
			bi::setorigin (self, E (pointOne)->origin);
		}
		// if(self.goalentity.targetname == "endpoint1")
	}
	if (QCPP_SEQ (E (self->goalentity)->targetname, qstr::endpoint1))
	{
		// actorStage = STAGE_AT_POINT1;
		G->actorStage = G->VR_ATT_DAGGER_;
		// self.think = actor_control;
		self.set (&qfields::think, G->actor_control);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// if(self.goalentity.targetname == "endpoint2")
	if (QCPP_SEQ (E (self->goalentity)->targetname, qstr::endpoint2))
	{
		// actorStage = STAGE_AT_POINT2;
		G->actorStage = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// self.think = actor_control;
		self.set (&qfields::think, G->actor_control);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if(self.frame > 11)
	if (self->frame > 11.0f)
	{
		// self.frame = 6;
		self.set (&qfields::frame, 6.0f);
	}
	// dist = self.goalentity.origin - self.origin;
	dist = E (self->goalentity)->origin - self->origin;
	// movetogoal (15);
	bi::movetogoal (15.0f);
	// self.think = actor_run;
	self.set (&qfields::think, G->actor_run);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_ending.qc:204
void actor_fire1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire1);
	// void() actor_fire1 =[$rockatt1, actor_fire2 ]
	self.state (107.0f, G->actor_fire2);
	// self.goalentity = theMachine;
	self.set (&qfields::goalentity, G->theMachine);
	// theMachine.th_pain = time_crash_pain;
	G->theMachine.set (&qfields::th_pain, G->time_crash_pain);
	// theMachine.th_die = time_crash_die;
	G->theMachine.set (&qfields::th_die, G->time_crash_die);
	// theMachine.health = 1;
	G->theMachine.set (&qfields::health, 1.0f);
	// self.angles = vectoangles (self.goalentity.origin - self.origin);
	self.set (&qfields::angles, bi::vectoangles (E (self->goalentity)->origin - self->origin));
	// self.v_angle = self.angles;
	self.set (&qfields::v_angle, self->angles);
	// self.v_angle_x = 0 - self.angles_x;
	QSETF (self, fld::v_angle, 381967, 0.0f - self->angles.x);
	// self.effects = EF_MUZZLEFLASH;
	self.set (&qfields::effects, G->VR_ATT_DAGGER_);
	// sound(self, CHAN_WEAPON, "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_sgun1_wav, 1.0f, G->TRUE_);
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// VR_LaunchRocket(self, self.origin + v_forward * 8 + '0 0 16', v_forward);
	qc::VR_LaunchRocket (self, (self->origin + (G->v_forward * 8.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f), G->v_forward);
	// WriteByte(MSG_ALL, SVC_FINALE);
	qc::WriteByte (to::everyone (), G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (MSG_ALL, "\nFinally, Quake's Temporal Teleporter\nyields to your assault. A high\npitched scream emits from the\ndevastated device as stressed stee
	qc::WriteString (to::everyone (), qstr::nl_finally_quake_s_temporal_teleporter);
	achieve::finale ("r2m8", "ACH_COMPLETE_R2M8", "ACH_COMPLETE_R2M8_NIGHTMARE");
	// };
}

// rogue_ending.qc:225
void actor_fire2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire2);
	// void() actor_fire2 =[$rockatt2, actor_fire3 ]
	self.state (108.0f, G->actor_fire3);
	// {self.v_angle_x = 0; self.angles_x = 0; self.nextthink=time+0.15;};
	QSETF (self, fld::v_angle, 381995, 0.0f);
	QSETF (self, fld::angles, 381997, 0.0f);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:227
void actor_fire3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire3);
	// void() actor_fire3 =[$rockatt3, actor_fire4 ] {self.nextthink=time+0.15;};
	self.state (109.0f, G->actor_fire4);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:228
void actor_fire4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire4);
	// void() actor_fire4 =[$rockatt4, actor_fire5 ] {self.nextthink=time+0.15;};
	self.state (110.0f, G->actor_fire5);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:229
void actor_fire5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire5);
	// void() actor_fire5 =[$rockatt5, actor_fire6 ]
	self.state (111.0f, G->actor_fire6);
	// self.nextthink=time+0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// ending_remove_stuff();
	qc::ending_remove_stuff ();
	// if(theMachine.health > 0)
	if (E (G->theMachine)->health > 0.0f)
	{
		// theMachine.think = time_crash_think;
		G->theMachine.set (&qfields::think, G->time_crash_think);
		// theMachine.nextthink = time + 0.1;
		G->theMachine.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// rogue_ending.qc:239
void actor_fire6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire6);
	// void() actor_fire6 =[$rockatt6, actor_fire7 ]
	self.state (112.0f, G->actor_fire7);
	// { self.effects=0;self.nextthink=time+0.15;};
	self.set (&qfields::effects, 0.0f);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:241
void actor_fire7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire7);
	// void() actor_fire7 =[$stand1,  actor_fire8 ] {self.nextthink=time+0.15;};
	self.state (12.0f, G->actor_fire8);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:242
void actor_fire8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire8);
	// void() actor_fire8 =[$stand2,  actor_fire9 ] {self.nextthink=time+0.15;};
	self.state (13.0f, G->actor_fire9);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:243
void actor_fire9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire9);
	// void() actor_fire9 =[$stand3,  actor_fire10 ] {self.nextthink=time+0.15;};
	self.state (14.0f, G->actor_fire10);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:244
void actor_fire10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire10);
	// void() actor_fire10 =[$stand4, actor_fire11 ] {self.nextthink=time+0.15;};
	self.state (15.0f, G->actor_fire11);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:245
void actor_fire11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire11);
	// void() actor_fire11 =[$stand5, actor_fire12 ] {self.nextthink=time+0.15;};
	self.state (16.0f, G->actor_fire12);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:246
void actor_fire12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire12);
	// void() actor_fire12 =[$stand1, actor_fire13 ] {self.nextthink=time+0.15;};
	self.state (12.0f, G->actor_fire13);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:247
void actor_fire13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire13);
	// void() actor_fire13 =[$stand2, actor_fire14 ] {self.nextthink=time+0.15;};
	self.state (13.0f, G->actor_fire14);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:248
void actor_fire14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire14);
	// void() actor_fire14 =[$stand3, actor_fire15 ] {self.nextthink=time+0.15;};
	self.state (14.0f, G->actor_fire15);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:249
void actor_fire15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire15);
	// void() actor_fire15 =[$stand4, actor_fire16 ] {self.nextthink=time+0.15;};
	self.state (15.0f, G->actor_fire16);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:250
void actor_fire16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire16);
	// void() actor_fire16 =[$stand5, actor_fire17 ] {self.nextthink=time+0.15;};
	self.state (16.0f, G->actor_fire17);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:251
void actor_fire17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire17);
	// void() actor_fire17 =[$stand1, actor_fire18 ] {self.nextthink=time+0.15;};
	self.state (12.0f, G->actor_fire18);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:252
void actor_fire18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire18);
	// void() actor_fire18 =[$stand2, actor_fire19 ] {self.nextthink=time+0.15;};
	self.state (13.0f, G->actor_fire19);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:253
void actor_fire19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire19);
	// void() actor_fire19 =[$stand3, actor_fire20 ] {self.nextthink=time+0.15;};
	self.state (14.0f, G->actor_fire20);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:254
void actor_fire20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire20);
	// void() actor_fire20 =[$stand4, actor_fire21 ] {self.nextthink=time+0.15;};
	self.state (15.0f, G->actor_fire21);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:255
void actor_fire21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_fire21);
	// void() actor_fire21 =[$stand5, actor_control ]
	self.state (16.0f, G->actor_control);
	// self.nextthink=time+0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// actorStage = STAGE_TO_POINT2;
	G->actorStage = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// };
}

// rogue_ending.qc:262
void actor_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_teleport);
	// spawn_tfog(self.origin);
	qc::spawn_tfog (self->origin);
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.nextthink = time + 999999;
	self.set (&qfields::nextthink, G->time + 999999.0f);
	// };
}

// rogue_ending.qc:270
void actor_control ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::actor_control);
	const Ent self = game::self ();
	// if(actorStage == STAGE_START)
	if (G->actorStage == G->cVR_OffHand)
	{
		// self.target = "point1";
		self.set (&qfields::target, qstr::point1);
		// self.movetarget = find(world, targetname, self.target);
		self.set (&qfields::movetarget, bi::find (G->world, fld::targetname, self->target));
		// self.goalentity = self.movetarget;
		self.set (&qfields::goalentity, self->movetarget);
		// if(self.goalentity == world)
		if (self->goalentity == G->world)
		{
			// objerror ("End Sequence point1 placing screwed up!");
			bi::objerror (qstr::end_sequence_point1_placing_screwed_up);
		}
		// self.frame = 6;
		self.set (&qfields::frame, 6.0f);
		// self.think = actor_run;
		self.set (&qfields::think, G->actor_run);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// actorStage = STAGE_TO_POINT1;
		G->actorStage = G->TRUE_;
		// };
		return;
	}
	// else if(actorStage == STAGE_AT_POINT1)
	if (G->actorStage == G->VR_ATT_DAGGER_)
	{
		// self.target = "machine";
		self.set (&qfields::target, qstr::machine);
		// self.movetarget = find(world, targetname, self.target);
		self.set (&qfields::movetarget, bi::find (G->world, fld::targetname, self->target));
		// self.goalentity = self.movetarget;
		self.set (&qfields::goalentity, self->movetarget);
		// if(self.goalentity == world)
		if (self->goalentity == G->world)
		{
			// objerror ("End Sequence machine placing screwed up!");
			bi::objerror (qstr::end_sequence_machine_placing_screwed_up);
		}
		// actorStage = STAGE_FIRING;
		G->actorStage = G->AID_LAVA_NAILS_;
		// self.think = actor_fire1;
		self.set (&qfields::think, G->actor_fire1);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// };
		return;
	}
	// else if(actorStage == STAGE_AT_POINT2)
	if (G->actorStage == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.frame = $stand1;
		self.set (&qfields::frame, 12.0f);
		// self.think = actor_teleport;
		self.set (&qfields::think, G->actor_teleport);
		// self.nextthink = time + 2;
		self.set (&qfields::nextthink, G->time + 2.0f);
		// };
		return;
	}
	// else if(actorStage == STAGE_TO_POINT2)
	if (G->actorStage == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.target = "timepod";
		self.set (&qfields::target, qstr::timepod);
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
		// self.target = "point2";
		self.set (&qfields::target, qstr::point2);
		// self.movetarget = find(world, targetname, self.target);
		self.set (&qfields::movetarget, bi::find (G->world, fld::targetname, self->target));
		// self.goalentity = self.movetarget;
		self.set (&qfields::goalentity, self->movetarget);
		// if(self.goalentity == world)
		if (self->goalentity == G->world)
		{
			// objerror ("End Sequence point2 placing screwed up!");
			bi::objerror (qstr::end_sequence_point2_placing_screwed_up);
		}
		// self.frame = 6;
		self.set (&qfields::frame, 6.0f);
		// self.think = actor_run;
		self.set (&qfields::think, G->actor_run);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// rogue_ending.qc:320
void spawn_actor (Ent self, Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_actor);
	int pointOne;
	// theActor = spawn();
	G->theActor = Ent (bi::spawn ().ofs ());
	// theActor.owner = self;
	G->theActor.set (&qfields::owner, self);
	// theActor.classname = "actor";
	G->theActor.set (&qfields::classname, qstr::actor);
	// theActor.health = 100;
	G->theActor.set (&qfields::health, 100.0f);
	// theActor.solid = SOLID_SLIDEBOX;
	G->theActor.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// theActor.movetype = MOVETYPE_STEP;
	G->theActor.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// theActor.frame = self.frame;
	G->theActor.set (&qfields::frame, self->frame);
	// setmodel(theActor, "progs/player.mdl");
	bi::setmodel (G->theActor, qstr::progs_player_mdl);
	// setorigin(theActor, self.origin);
	bi::setorigin (G->theActor, self->origin);
	// setsize(theActor, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (G->theActor, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// theActor.view_ofs = '0 0 22';
	G->theActor.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
	// theActor.angles = self.angles;
	G->theActor.set (&qfields::angles, self->angles);
	// theActor.ideal_yaw = theActor.angles * '0 1 0';
	QSETF (G->theActor, fld::ideal_yaw, 382243, qdot (E (G->theActor)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// if(!theActor.yaw_speed)
	if (!QI (E (G->theActor)->yaw_speed))
	{
		// theActor.yaw_speed = 20;
		G->theActor.set (&qfields::yaw_speed, 20.0f);
	}
	// theActor.view_ofs = '0 0 25';
	G->theActor.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// theActor.flags = theActor.flags | FL_MONSTER;
	G->theActor.set (&qfields::flags, (float)((int)E (G->theActor)->flags | (int)G->FL_MONSTER_));
	// actorStage = STAGE_START;
	G->actorStage = G->cVR_OffHand;
	// if(pointcontents(theActor.origin) == CONTENT_LAVA)
	if (bi::pointcontents (E (G->theActor)->origin) == G->CONTENT_LAVA_)
	{
		// pointOne = find(world, targetname, "point1");
		pointOne = bi::find (G->world, fld::targetname, qstr::point1).ofs ();
		// if(pointOne != world)
		if (pointOne != G->world.ofs ())
		{
			// setorigin(theActor, pointOne.origin);
			bi::setorigin (G->theActor, E (pointOne)->origin);
		}
		// theActor.think = actor_control;
	}
	G->theActor.set (&qfields::think, G->actor_control);
	// theActor.nextthink = time + 0.1;
	G->theActor.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ending_for_coop ()
{
	float* const qg = qcvm->globals;
	qc::ending_for_coop (game::self ());
	QCPP_DONEG ();
}
void xpackEnding ()
{
	float* const qg = qcvm->globals;
	qc::xpackEnding (game::self ());
	QCPP_DONEG ();
}
void track_camera ()
{
	float* const qg = qcvm->globals;
	qc::track_camera (game::self ());
	QCPP_DONEG ();
}
void move_camera ()
{
	float* const qg = qcvm->globals;
	qc::move_camera (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ending_remove_stuff ()
{
	float* const qg = qcvm->globals;
	qc::ending_remove_stuff ();
	QCPP_DONEG ();
}
void actor_run ()
{
	float* const qg = qcvm->globals;
	qc::actor_run (game::self ());
	QCPP_DONEG ();
}
void actor_fire1 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire1 (game::self ());
	QCPP_DONEG ();
}
void actor_fire2 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire2 (game::self ());
	QCPP_DONEG ();
}
void actor_fire3 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire3 (game::self ());
	QCPP_DONEG ();
}
void actor_fire4 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire4 (game::self ());
	QCPP_DONEG ();
}
void actor_fire5 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire5 (game::self ());
	QCPP_DONEG ();
}
void actor_fire6 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire6 (game::self ());
	QCPP_DONEG ();
}
void actor_fire7 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire7 (game::self ());
	QCPP_DONEG ();
}
void actor_fire8 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire8 (game::self ());
	QCPP_DONEG ();
}
void actor_fire9 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire9 (game::self ());
	QCPP_DONEG ();
}
void actor_fire10 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire10 (game::self ());
	QCPP_DONEG ();
}
void actor_fire11 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire11 (game::self ());
	QCPP_DONEG ();
}
void actor_fire12 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire12 (game::self ());
	QCPP_DONEG ();
}
void actor_fire13 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire13 (game::self ());
	QCPP_DONEG ();
}
void actor_fire14 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire14 (game::self ());
	QCPP_DONEG ();
}
void actor_fire15 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire15 (game::self ());
	QCPP_DONEG ();
}
void actor_fire16 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire16 (game::self ());
	QCPP_DONEG ();
}
void actor_fire17 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire17 (game::self ());
	QCPP_DONEG ();
}
void actor_fire18 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire18 (game::self ());
	QCPP_DONEG ();
}
void actor_fire19 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire19 (game::self ());
	QCPP_DONEG ();
}
void actor_fire20 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire20 (game::self ());
	QCPP_DONEG ();
}
void actor_fire21 ()
{
	float* const qg = qcvm->globals;
	qc::actor_fire21 (game::self ());
	QCPP_DONEG ();
}
void actor_teleport ()
{
	float* const qg = qcvm->globals;
	qc::actor_teleport (game::self ());
	QCPP_DONEG ();
}
void actor_control ()
{
	float* const qg = qcvm->globals;
	qc::actor_control ();
	QCPP_DONEG ();
}
void spawn_actor ()
{
	float* const qg = qcvm->globals;
	qc::spawn_actor (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
