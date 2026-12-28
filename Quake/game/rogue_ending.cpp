// rogue_ending.cpp -- the game code of QuakeC's rogue_ending.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int targetname = 91;
constexpr int angles = 19;
constexpr int v_angle = 70;
constexpr int classname = 28;
constexpr int ideal_yaw = 85;
} // namespace fld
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
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int time_crash_think = 8185;
constexpr int time_crash_die = 8186;
constexpr int time_crash_pain = 8187;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_ending.qc:45
void ending_for_coop (Ent self)
{
	QCPP_FN (ending_for_coop);
	// never allow exit
	G->intermission_exittime = G->time + 10000000.0f;
	G->intermission_running = 1.0f;
	self.set (&qfields::model, QS (""));
	self.set (&qfields::yaw_speed, 20.0f);
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::modelindex, 0.0f);
	bi::setorigin (self, self->origin + glm::vec3 (0.0f, 0.0f, 48.0f));
	qc::WriteByte (to::everyone (), qk::SVC_FINALE);
	qc::WriteString (to::everyone (),
	                 QS ("You have destroyed Quake's\nTemporal Teleporter. His assault\non Time has been defeated."));
	qc::ending_remove_stuff ();
	G->theMachine.set (&qfields::think, game::Fn (fnum::time_crash_think));
	G->theMachine.set (&qfields::nextthink, G->time + 0.100000001f);
}

// rogue_ending.qc:72
void xpackEnding (Ent self)
{
	QCPP_FN (xpackEnding);
	if (G->coop != 0.0f)
	{
		qc::ending_for_coop (self);
		return;
	}
	// never allow exit
	G->intermission_exittime = G->time + 10000000.0f;
	G->intermission_running = 1.0f;
	qc::WriteByte (to::everyone (), qk::SVC_CUTSCENE);
	qc::WriteString (to::everyone (), QS (""));
	int cameraview = bi::find (G->world, fld::targetname, QS ("cameraview")).ofs ();
	if (cameraview == G->world.ofs ())
	{
		qc::ending_for_coop (self);
		return;
	}
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	qc::spawn_actor (self, self);
	qc::move_camera (self, self);
}

// rogue_ending.qc:101
void track_camera (Ent self)
{
	QCPP_FN (track_camera);
	glm::vec3 cameraAngle = E (G->theActor)->origin - self->origin;
	cameraAngle.z = 0.0f - cameraAngle.z;
	self.set (&qfields::angles, bi::vectoangles (cameraAngle));
	self.set (&qfields::v_angle, self->angles);
	self.set (&qfields::think, game::Fn (fnum::track_camera));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// rogue_ending.qc:114
void move_camera (Ent self, Ent)
{
	QCPP_FN (move_camera);
	int cameraPoint = bi::find (G->world, fld::targetname, QS ("cameraview")).ofs ();
	if (cameraPoint == G->world.ofs ())
	{
		bi::objerror (QS ("Could not find camerapoint!"));
	}
	self.set (&qfields::model, QS (""));
	self.set (&qfields::yaw_speed, 20.0f);
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::modelindex, 0.0f);
	bi::setorigin (self, E (cameraPoint)->origin);
	glm::vec3 cameraAngle = E (G->theActor)->origin - self->origin;
	self.set (&qfields::angles, bi::vectoangles (cameraAngle));
	self.set (&qfields::v_angle, self->angles);
	self.set (&qfields::think, game::Fn (fnum::track_camera));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_ending.qc:140
void ending_remove_stuff ()
{
	QCPP_FN (ending_remove_stuff);
	int curEnt = bi::find (G->world, fld::classname, QS ("ltrail_start")).ofs ();
	while (frame.turn () && curEnt)
	{
		bi::remove (Ent (curEnt));
		curEnt = bi::find (G->world, fld::classname, QS ("ltrail_start")).ofs ();
	}
	curEnt = bi::find (G->world, fld::classname, QS ("item_time_core")).ofs ();
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
	qc::WriteVec3 (to::everyoneLossy (), E (curEnt)->origin);
	qc::WriteByte (to::everyoneLossy (), 230.0f);
	qc::WriteByte (to::everyoneLossy (), 5.0f);
	Ent (curEnt).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (curEnt).set (&qfields::nextthink, G->time + 0.100000001f);
}

// rogue_ending.qc:165
void actor_run (Ent self)
{
	QCPP_FN (actor_run);
	[[maybe_unused]] glm::vec3 dist;
	if (bi::pointcontents (self->origin) == qk::CONTENT_LAVA)
	{
		int pointOne = bi::find (G->world, fld::targetname, QS ("point1")).ofs ();
		if (pointOne != G->world.ofs ())
		{
			bi::setorigin (self, E (pointOne)->origin);
		}
	}
	if (QCPP_SEQ (E (self->goalentity)->targetname, QS ("endpoint1")))
	{
		G->actorStage = qk::STAGE_AT_POINT1;
		self.set (&qfields::think, game::Fn (fnum::actor_control));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	if (QCPP_SEQ (E (self->goalentity)->targetname, QS ("endpoint2")))
	{
		G->actorStage = qk::STAGE_AT_POINT2;
		self.set (&qfields::think, game::Fn (fnum::actor_control));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	self.set (&qfields::frame, self->frame + 1.0f);
	if (self->frame > 11.0f)
	{
		self.set (&qfields::frame, 6.0f);
	}
	dist = E (self->goalentity)->origin - self->origin;
	bi::movetogoal (15.0f);
	self.set (&qfields::think, game::Fn (fnum::actor_run));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// rogue_ending.qc:204
static void actor_fire1_act (Ent self)
{
	QCPP_VM ();
	// void() actor_fire1 =[$rockatt1, actor_fire2 ]
	self.set (&qfields::goalentity, G->theMachine);
	G->theMachine.set (&qfields::th_pain, game::Fn (fnum::time_crash_pain));
	G->theMachine.set (&qfields::th_die, game::Fn (fnum::time_crash_die));
	G->theMachine.set (&qfields::health, 1.0f);
	self.set (&qfields::angles, bi::vectoangles (E (self->goalentity)->origin - self->origin));
	self.set (&qfields::v_angle, self->angles);
	QSETF (self, fld::v_angle, 381967, 0.0f - self->angles.x);
	self.set (&qfields::effects, qk::EF_MUZZLEFLASH);
	qc::sound (self, qk::CHAN_WEAPON, QS ("weapons/sgun1.wav"), 1.0f, qk::ATTN_NORM);
	bi::makevectors (self->v_angle);
	qc::VR_LaunchRocket (self, (self->origin + (G->v_forward * 8.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f), G->v_forward);
	qc::WriteByte (to::everyone (), qk::SVC_FINALE);
	// WriteString (MSG_ALL, "\nFinally, Quake's Temporal Teleporter\nyields to your assault. A high\npitched scream emits from the\ndevastated device as stressed stee
	qc::WriteString (to::everyone (),
	                 QS ("\nFinally, Quake's Temporal Teleporter\nyields to your assault. A high\npitched scream emits from the\ndevastated device as stressed steel\nblasts outward to rock the cavern.\nThe machine is devoured by molten lava.\n\nThe ground shudders as reality shifts\nback to its predestined path.\n\nYou run to enter the charged time pod,\nscrambling in as the chamber closes.\nYour consciousness fades as you realize\nyou have halted Quake's plans for...\n\nThe Dissolution of Eternity."));
	achieve::finale ("r2m8", "ACH_COMPLETE_R2M8", "ACH_COMPLETE_R2M8_NIGHTMARE");
}

// rogue_ending.qc:225
static void actor_fire2_act (Ent self)
{
	QCPP_VM ();
	// void() actor_fire2 =[$rockatt2, actor_fire3 ]
	QSETF (self, fld::v_angle, 381995, 0.0f);
	QSETF (self, fld::angles, 381997, 0.0f);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_ending.qc:229
static void actor_fire5_act (Ent self)
{
	QCPP_VM ();
	// void() actor_fire5 =[$rockatt5, actor_fire6 ]
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	qc::ending_remove_stuff ();
	if (E (G->theMachine)->health > 0.0f)
	{
		G->theMachine.set (&qfields::think, game::Fn (fnum::time_crash_think));
		G->theMachine.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// rogue_ending.qc:255
static void actor_fire21_act (Ent self)
{
	QCPP_VM ();
	// void() actor_fire21 =[$stand5, actor_control ]
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	G->actorStage = qk::STAGE_TO_POINT2;
}

// rogue_ending.qc:262
void actor_teleport (Ent self)
{
	QCPP_FN (actor_teleport);
	qc::spawn_tfog (self->origin);
	self.set (&qfields::model, G->string_null);
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink, G->time + 999999.0f);
}

// rogue_ending.qc:270
void actor_control ()
{
	QCPP_FN (actor_control);
	const Ent self = game::self ();
	if (G->actorStage == qk::STAGE_START)
	{
		self.set (&qfields::target, QS ("point1"));
		self.set (&qfields::movetarget, bi::find (G->world, fld::targetname, self->target));
		self.set (&qfields::goalentity, self->movetarget);
		if (self->goalentity == G->world)
		{
			bi::objerror (QS ("End Sequence point1 placing screwed up!"));
		}
		self.set (&qfields::frame, 6.0f);
		self.set (&qfields::think, game::Fn (fnum::actor_run));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		G->actorStage = qk::STAGE_TO_POINT1;
		return;
	}
	if (G->actorStage == qk::STAGE_AT_POINT1)
	{
		self.set (&qfields::target, QS ("machine"));
		self.set (&qfields::movetarget, bi::find (G->world, fld::targetname, self->target));
		self.set (&qfields::goalentity, self->movetarget);
		if (self->goalentity == G->world)
		{
			bi::objerror (QS ("End Sequence machine placing screwed up!"));
		}
		G->actorStage = qk::STAGE_FIRING;
		self.set (&qfields::think, game::Fn (fnum::actor_fire1));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	if (G->actorStage == qk::STAGE_AT_POINT2)
	{
		// self.frame = $stand1;
		self.set (&qfields::frame, 12.0f);
		self.set (&qfields::think, game::Fn (fnum::actor_teleport));
		self.set (&qfields::nextthink, G->time + 2.0f);
		return;
	}
	if (G->actorStage == qk::STAGE_TO_POINT2)
	{
		self.set (&qfields::target, QS ("timepod"));
		qc::SUB_UseTargets ();
		self.set (&qfields::target, QS ("point2"));
		self.set (&qfields::movetarget, bi::find (G->world, fld::targetname, self->target));
		self.set (&qfields::goalentity, self->movetarget);
		if (self->goalentity == G->world)
		{
			bi::objerror (QS ("End Sequence point2 placing screwed up!"));
		}
		self.set (&qfields::frame, 6.0f);
		self.set (&qfields::think, game::Fn (fnum::actor_run));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// rogue_ending.qc:320
void spawn_actor (Ent self, Ent)
{
	QCPP_FN (spawn_actor);
	G->theActor = Ent (bi::spawn ().ofs ());
	G->theActor.set (&qfields::owner, self);
	G->theActor.set (&qfields::classname, QS ("actor"));
	G->theActor.set (&qfields::health, 100.0f);
	G->theActor.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	G->theActor.set (&qfields::movetype, qk::MOVETYPE_STEP);
	G->theActor.set (&qfields::frame, self->frame);
	bi::setmodel (G->theActor, QS ("progs/player.mdl"));
	bi::setorigin (G->theActor, self->origin);
	bi::setsize (G->theActor, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	G->theActor.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
	G->theActor.set (&qfields::angles, self->angles);
	QSETF (G->theActor, fld::ideal_yaw, 382243, qdot (E (G->theActor)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	if (!QI (E (G->theActor)->yaw_speed))
	{
		G->theActor.set (&qfields::yaw_speed, 20.0f);
	}
	G->theActor.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	G->theActor.set (&qfields::flags, (float)((int)E (G->theActor)->flags | (int)qk::FL_MONSTER));
	G->actorStage = qk::STAGE_START;
	if (bi::pointcontents (E (G->theActor)->origin) == qk::CONTENT_LAVA)
	{
		int pointOne = bi::find (G->world, fld::targetname, QS ("point1")).ofs ();
		if (pointOne != G->world.ofs ())
		{
			bi::setorigin (G->theActor, E (pointOne)->origin);
		}
	}
	G->theActor.set (&qfields::think, game::Fn (fnum::actor_control));
	G->theActor.set (&qfields::nextthink, G->time + 0.100000001f);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_rogue_ending[] = {
	// rogue_ending.qc:204
	{fnum::actor_fire1, 107, fnum::actor_fire2, actor_fire1_act}, // $rockatt1
	{fnum::actor_fire2, 108, fnum::actor_fire3, actor_fire2_act}, // $rockatt2
	{fnum::actor_fire3, 109, fnum::actor_fire4, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $rockatt3
	{fnum::actor_fire4, 110, fnum::actor_fire5, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $rockatt4
	{fnum::actor_fire5, 111, fnum::actor_fire6, actor_fire5_act}, // $rockatt5
	{fnum::actor_fire6, 112, fnum::actor_fire7, [] (Ent self) { QCPP_VM (); self.set (&qfields::effects, 0.0f); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $rockatt6
	{fnum::actor_fire7, 12, fnum::actor_fire8, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand1
	{fnum::actor_fire8, 13, fnum::actor_fire9, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand2
	{fnum::actor_fire9, 14, fnum::actor_fire10, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand3
	{fnum::actor_fire10, 15, fnum::actor_fire11, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand4
	{fnum::actor_fire11, 16, fnum::actor_fire12, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand5
	{fnum::actor_fire12, 12, fnum::actor_fire13, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand1
	{fnum::actor_fire13, 13, fnum::actor_fire14, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand2
	{fnum::actor_fire14, 14, fnum::actor_fire15, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand3
	{fnum::actor_fire15, 15, fnum::actor_fire16, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand4
	{fnum::actor_fire16, 16, fnum::actor_fire17, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand5
	{fnum::actor_fire17, 12, fnum::actor_fire18, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand1
	{fnum::actor_fire18, 13, fnum::actor_fire19, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand2
	{fnum::actor_fire19, 14, fnum::actor_fire20, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand3
	{fnum::actor_fire20, 15, fnum::actor_fire21, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $stand4
	{fnum::actor_fire21, 16, fnum::actor_control, actor_fire21_act}, // $stand5
};
// clang-format on
extern const game::FrameTable rogue_ending_frames {frames_rogue_ending, (int)Q_COUNTOF (frames_rogue_ending)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
