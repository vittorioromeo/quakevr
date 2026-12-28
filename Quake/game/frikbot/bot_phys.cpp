// bot_phys.cpp -- the game code of QuakeC's frikbot/bot_phys.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/frikbot.h"
#include "decls/base.h"
#include "gview/frikbot/bot_phys.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int movevect = 3008;
constexpr int movevect_y = 3009;
constexpr int movevect_z = 3010;
constexpr int v_angle_y = 71;
constexpr int v_angle_x = 70;
constexpr int v_angle_z = 72;
constexpr int velocity_y = 17;
constexpr int velocity_x = 16;
constexpr int flags = 76;
constexpr int angles_z = 21;
constexpr int angles_x = 19;
constexpr int angles_y = 20;
constexpr int velocity_z = 18;
constexpr int origin_z = 12;
constexpr int dest1_z = 507;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int CL_KeyState = 9577;
constexpr int CL_KeyMove = 9578;
constexpr int SV_UserFriction = 9579;
constexpr int SV_WaterJump = 9580;
constexpr int DropPunchAngle = 9581;
constexpr int SV_AirAccelerate = 9582;
constexpr int SV_Accelerate = 9583;
constexpr int SV_WaterMove = 9584;
constexpr int SV_AirMove = 9585;
constexpr int SV_ClientThink = 9586;
constexpr int SV_RunThink = 9587;
constexpr int SV_AddGravity = 9588;
constexpr int SV_CheckWater = 9589;
constexpr int RemoveThud = 9590;
constexpr int SV_CheckOnGround = 9591;
constexpr int botCheckForStep = 9592;
constexpr int BruteForceStep = 9593;
constexpr int PostPhysics = 9594;
constexpr int SV_FlyMove = 9595;
constexpr int bot_find_physobj = 9596;
constexpr int PostPmoveWalk = 9597;
constexpr int SV_PmoveWalk = 9598;
constexpr int SV_Physics_Toss = 9599;
constexpr int SV_Physics_Client = 9600;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm no_physics_entity_spawned_nl_make {64116}; // "No physics entity spawned!\nMake sure BotInit was called\n"
constexpr game::StrImm phys_obj {64000}; // "phys_obj"
constexpr game::StrImm sv_physics_client_bad_movetype_bot {64117}; // "SV_Physics_Client: Bad Movetype (BOT)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// frikbot/bot_phys.qc:58
float CL_KeyState (Ent self, float key)
{
	const FnFrame frame (fnum::CL_KeyState);
	return (float)((int)self->keys & (int)key) > 0.0f;
}

// frikbot/bot_phys.qc:63
void CL_KeyMove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CL_KeyMove);
	float t0;
	glm::vec3 view = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (self->keys != self->oldkeys)
	{
		self.set (&qfields::movevect, glm::vec3 (0.0f, 0.0f, 0.0f));
		t0 = self->movevect.y;
		QSETF (self, fld::movevect_y, 434896, t0 + (350.0f * qc::CL_KeyState (self, qk::KEY_MOVERIGHT)));
		t0 = self->movevect.y;
		QSETF (self, fld::movevect_y, 434903, t0 - (350.0f * qc::CL_KeyState (self, qk::KEY_MOVELEFT)));
		t0 = self->movevect.x;
		QSETF (self, fld::movevect, 434910, t0 + (200.0f * qc::CL_KeyState (self, qk::KEY_MOVEFORWARD)));
		t0 = self->movevect.x;
		QSETF (self, fld::movevect, 434917, t0 - (200.0f * qc::CL_KeyState (self, qk::KEY_MOVEBACK)));
		t0 = self->movevect.z;
		QSETF (self, fld::movevect_z, 434924, t0 + (200.0f * qc::CL_KeyState (self, qk::KEY_MOVEUP)));
		t0 = self->movevect.z;
		QSETF (self, fld::movevect_z, 434931, t0 - (200.0f * qc::CL_KeyState (self, qk::KEY_MOVEDOWN)));
		if (!QI ((float)((int)self->b_aiflags & (int)qk::AI_PRECISION)))
		{
			self.set (&qfields::movevect, self->movevect * 2.0f);
		}
	}
	self.set (&qfields::oldkeys, self->keys);
	// use mouse emulation
	if (self->b_skill != 2.0f)
	{
		// QVR: slower at skills 0 and 1 (bot_fight.qc bot_turn)
		t0 = 1.5f * G->real_frametime;
		float anglespeed = t0 * qc::bot_turn (self);
		t0 = self->v_angle.y;
		QSETF (self, fld::v_angle_y, 434956, t0 + ((anglespeed * qc::CL_KeyState (self, qk::KEY_LOOKLEFT)) * 140.0f));
		t0 = self->v_angle.y;
		QSETF (self, fld::v_angle_y, 434964, t0 - ((anglespeed * qc::CL_KeyState (self, qk::KEY_LOOKRIGHT)) * 140.0f));
		t0 = self->v_angle.x;
		QSETF (self, fld::v_angle_x, 434972, t0 - ((anglespeed * qc::CL_KeyState (self, qk::KEY_LOOKUP)) * 150.0f));
		t0 = self->v_angle.x;
		QSETF (self, fld::v_angle_x, 434980, t0 + ((anglespeed * qc::CL_KeyState (self, qk::KEY_LOOKDOWN)) * 150.0f));
	}
	else
	{
		view.x = qc::angcomp (self->b_angle.x, self->v_angle.x);
		view.y = qc::angcomp (self->b_angle.y, self->v_angle.y);
		if (qbi::vlen (view) > 30.0f)
		{
			self.set (&qfields::mouse_emu, self->mouse_emu + (view * 30.0f));
			if (qbi::vlen (self->mouse_emu) > 180.0f)
			{
				self.set (&qfields::mouse_emu, qbi::normalize (self->mouse_emu) * 180.0f);
			}
		}
		else
		{
			self.set (&qfields::mouse_emu, view * (1.0f / G->real_frametime));
		}
		QSETV3 (self, fld::v_angle_x, 435018, self->v_angle + (self->mouse_emu * G->real_frametime));
	}
	if (self->v_angle.x > 80.0f)
	{
		QSETF (self, fld::v_angle_x, 435023, 80.0f);
	}
	else if (self->v_angle.x < -70.0f)
	{
		QSETF (self, fld::v_angle_x, 435029, -70.0f);
	}
	if (self->v_angle.z > 50.0f)
	{
		QSETF (self, fld::v_angle_z, 435034, 50.0f);
	}
	else if (self->v_angle.z < -50.0f)
	{
		QSETF (self, fld::v_angle_z, 435040, -50.0f);
	}
	bi::anglemod (self->v_angle.y);
	QSETF (self, fld::v_angle_y, 435044, F (OFS_RETURN));
}

// frikbot/bot_phys.qc:137
void SV_UserFriction (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_UserFriction);
	float friction, newspeed;
	glm::vec3 start, stop;
	glm::vec3 vel = self->velocity;
	vel.z = 0.0f;
	float sped = qbi::vlen (vel);
	vel = self->velocity;
	if (!QI (sped))
	{
		return;
	}
	stop.x = self->origin.x + (vel.x / (sped * 16.0f));
	start.x = stop.x;
	stop.y = self->origin.y + (vel.y / (sped * 16.0f));
	start.y = stop.y;
	start.z = self->origin.z + self->mins.z;
	stop.z = start.z - 34.0f;
	bi::traceline (start, stop, 1.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		// 2 is default edgefriction, removed for QW compatability
		friction = G->sv_friction * 2.0f;
	}
	else
	{
		friction = G->sv_friction;
	}
	if (sped < G->sv_stopspeed)
	{
		newspeed = sped - ((G->real_frametime * G->sv_stopspeed) * friction);
	}
	else
	{
		newspeed = sped - ((G->real_frametime * sped) * friction);
	}
	if (newspeed < 0.0f)
	{
		newspeed = 0.0f;
	}
	newspeed = newspeed / sped;
	QSETF (self, fld::velocity_y, 435093, vel.y * newspeed);
	QSETF (self, fld::velocity_x, 435096, vel.x * newspeed);
}

// frikbot/bot_phys.qc:175
void SV_WaterJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_WaterJump);
	if ((G->time > self->teleport_time) || !self->waterlevel)
	{
		self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_WATERJUMP));
		self.set (&qfields::teleport_time, 0.0f);
	}
	QSETF (self, fld::velocity_x, 435115, self->movedir.x);
	QSETF (self, fld::velocity_y, 435118, self->movedir.y);
}

// frikbot/bot_phys.qc:186
void DropPunchAngle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DropPunchAngle);
	float len = qbi::vlen (self->punchangle);
	self.set (&qfields::punchangle, qbi::normalize (self->punchangle));
	len = len - (10.0f * G->real_frametime);
	if (len < 0.0f)
	{
		len = 0.0f;
	}
	self.set (&qfields::punchangle, self->punchangle * len);
}

// frikbot/bot_phys.qc:198
void SV_AirAccelerate (Ent self, glm::vec3 wishvel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_AirAccelerate);
	float wishspd = qbi::vlen (wishvel);
	wishvel = qbi::normalize (wishvel);
	if (wishspd > 30.0f)
	{
		wishspd = 30.0f;
	}
	float currentspeed = qdot (self->velocity, wishvel);
	float addspeed = wishspd - currentspeed;
	if (addspeed <= 0.0f)
	{
		return;
	}
	float accelspeed = ((10.0f * G->sv_accelerate) * wishspd) * G->real_frametime;
	if (accelspeed > addspeed)
	{
		accelspeed = addspeed;
	}
	QSETV3 (self, fld::velocity_x, 435162, self->velocity + (accelspeed * wishvel));
}

// frikbot/bot_phys.qc:217
void SV_Accelerate (Ent self, glm::vec3 wishvel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_Accelerate);
	float wishspd = qbi::vlen (wishvel);
	wishvel = qbi::normalize (wishvel);
	float currentspeed = qdot (self->velocity, wishvel);
	float addspeed = wishspd - currentspeed;
	if (addspeed <= 0.0f)
	{
		return;
	}
	float accelspeed = (G->sv_accelerate * wishspd) * G->real_frametime;
	if (accelspeed > addspeed)
	{
		accelspeed = addspeed;
	}
	QSETV3 (self, fld::velocity_x, 435185, self->velocity + (accelspeed * wishvel));
}

// frikbot/bot_phys.qc:234
void SV_WaterMove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_WaterMove);
	float newspeed;
	float max_speed = G->sv_maxspeed;
	bi::makevectors (self->v_angle);
	glm::vec3 v0 = G->v_right * self->movevect.y;
	glm::vec3 wishvel = v0 + (G->v_forward * self->movevect.x);
	if (qveq (self->movevect, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		wishvel.z = wishvel.z - 60.0f;
	}
	else
	{
		wishvel.z = wishvel.z + self->movevect.z;
	}
	float wishspeed = qbi::vlen (wishvel);
	if (wishspeed > max_speed)
	{
		wishvel = (max_speed / wishspeed) * wishvel;
		wishspeed = max_speed;
	}
	wishspeed = wishspeed * 0.699999988f;
	float cspeed = qbi::vlen (self->velocity);
	if (cspeed != 0.0f)
	{
		newspeed = cspeed - ((G->real_frametime * cspeed) * G->sv_friction);
		if (newspeed < 0.0f)
		{
			newspeed = 0.0f;
		}
		v0 = self->velocity * (newspeed / cspeed);
		QSETV3 (self, fld::velocity_x, 435226, v0);
	}
	else
	{
		newspeed = 0.0f;
	}
	if (!QI (wishspeed))
	{
		return;
	}
	float addspeed = wishspeed - newspeed;
	if (addspeed <= 0.0f)
	{
		return;
	}
	wishvel = qbi::normalize (wishvel);
	cspeed = (G->sv_accelerate * wishspeed) * G->real_frametime;
	if (cspeed > addspeed)
	{
		cspeed = addspeed;
	}
	QSETV3 (self, fld::velocity_x, 435247, self->velocity + (cspeed * wishvel));
}

// frikbot/bot_phys.qc:280
void SV_AirMove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_AirMove);
	float max_speed = G->sv_maxspeed;
	glm::vec3 vangle = self->v_angle;
	vangle.z = 0.0f;
	vangle.x = 0.0f;
	bi::makevectors (vangle);
	if (G->time < self->teleport_time && self->movevect.x < 0.0f)
	{
		QSETF (self, fld::movevect, 435263, 0.0f);
	}
	glm::vec3 v0 = G->v_right * self->movevect.y;
	glm::vec3 wishvel = v0 + (G->v_forward * self->movevect.x);
	if (self->movetype != qk::MOVETYPE_WALK)
	{
		wishvel.z = self->movevect.z;
	}
	else
	{
		wishvel.z = 0.0f;
	}
	if (qbi::vlen (wishvel) > max_speed)
	{
		wishvel = qbi::normalize (wishvel) * max_speed;
	}
	if (self->movetype == qk::MOVETYPE_NOCLIP)
	{
		QSETV3 (self, fld::velocity_x, 435286, wishvel);
		return;
	}
	if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		qc::SV_UserFriction (self);
		qc::SV_Accelerate (self, wishvel);
		return;
	}
	qc::SV_AirAccelerate (self, wishvel);
}

// frikbot/bot_phys.qc:312
void SV_ClientThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_ClientThink);
	if (self->movetype == qk::MOVETYPE_NONE)
	{
		return;
	}
	qc::DropPunchAngle (self);
	if (self->health <= 0.0f)
	{
		return;
	}
	// V_CalcRoll removed, sucks
	QSETF (self, fld::v_angle_z, 435309, 0.0f);
	QSETF (self, fld::angles_z, 435313, self->v_angle.z * 4.0f);
	glm::vec3 vangle = self->v_angle + self->punchangle;
	if (!QI (self->fixangle))
	{
		QSETF (self, fld::angles_x, 435321, vangle.x / -3.0f);
		QSETF (self, fld::angles_y, 435323, vangle.y);
	}
	else
	{
		QSETV3 (self, fld::v_angle_x, 435327, self->angles);
		self.set (&qfields::fixangle, 0.0f);
	}
	if (G->bot_pmove != 0.0f)
	{
		// QVR: its walk is its move's (botmovewalk), as a player's (sv_user.c VR_PredictThink)
		return;
	}
	if ((float)((int)self->flags & (int)qk::FL_WATERJUMP) != 0.0f)
	{
		qc::SV_WaterJump (self);
		return;
	}
	if ((self->waterlevel >= 2.0f) && (self->movetype != qk::MOVETYPE_NOCLIP))
	{
		qc::SV_WaterMove (self);
		return;
	}
	qc::SV_AirMove (self);
}

// frikbot/bot_phys.qc:358
float SV_RunThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_RunThink);
	// Like sv_phys.c SV_RunThink, run the off hand first, even when the main timer is idle.
	// Otherwise a bot's left shotgun stays on the muzzle flash until its next weapon change.
	const Ent bot = game::self ();
	const float now = G->time;
	const auto run = [&] (bool off)
	{
		const float due = off ? bot->nextthink2 : bot->nextthink;
		if (due <= 0.0f || due > now + G->real_frametime || (off && !bot->think2))
			return;

		bot.set (off ? &qfields::nextthink2 : &qfields::nextthink, 0.0f);
		G->time = due < now ? now : due;
		G->other = G->world;
		bi::makevectors (bot->v_angle);
		QCALLD (off ? bot->think2 : bot->think);
		G->self = bot;
		G->time = now;
	};
	run (true);
	run (false);
	return 1.0f;
}

// frikbot/bot_phys.qc:376
void SV_AddGravity (Ent self, float scale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_AddGravity);
	QSETF (self, fld::velocity_z, 435377, self->velocity.z - ((scale * G->sv_gravity) * G->real_frametime));
}

// frikbot/bot_phys.qc:381
float SV_CheckWater (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_CheckWater);
	glm::vec3 point;
	point.x = self->origin.x;
	point.y = self->origin.y;
	self.set (&qfields::waterlevel, 0.0f);
	self.set (&qfields::watertype, qk::CONTENT_EMPTY);
	point.z = (self->origin.z + self->mins.z) + 1.0f;
	float cont = bi::pointcontents (point);
	if (cont <= qk::CONTENT_WATER)
	{
		self.set (&qfields::watertype, cont);
		self.set (&qfields::waterlevel, 1.0f);
		point.z = self->origin.z + ((self->mins.z + self->maxs.z) * 0.5f);
		cont = bi::pointcontents (point);
		if (cont <= qk::CONTENT_WATER)
		{
			self.set (&qfields::waterlevel, 2.0f);
			point.z = self->origin.z + self->view_ofs.z;
			cont = bi::pointcontents (point);
			if (cont <= qk::CONTENT_WATER)
			{
				self.set (&qfields::waterlevel, 3.0f);
			}
		}
	}
	return self->waterlevel > 1.0f;
}

// frikbot/bot_phys.qc:410
void RemoveThud ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::RemoveThud);
	if (G->other == G->world)
	{
		if (!((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f))
		{
			return;
		}
		game::self ().set (&qfields::flags, E (G->self)->flags - qk::FL_ONGROUND);
		return;
	}
	if ((E (G->other)->solid == qk::SOLID_BSP) && (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND))
	{
		game::self ().set (&qfields::flags, E (G->self)->flags - qk::FL_ONGROUND);
	}
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (E (E (G->self)->owner)->solid == qk::SOLID_NOT)
	{
		return;
	}
	int oself = G->other.ofs ();
	G->other = E (G->self)->owner;
	G->self = Ent (oself);
	if (E (G->self)->solid == qk::SOLID_BSP)
	{
		if (E (G->self)->touch)
		{
			QCALLD (E (G->self)->touch);
		}
	}
}

// frikbot/bot_phys.qc:441
void SV_CheckOnGround (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_CheckOnGround);
	glm::vec3 org = self->origin;
	float currentflags = self->flags;
	self.set (&qfields::flags, (float)((int)(float)((int)self->flags | (int)qk::FL_ONGROUND) | (int)qk::FL_PARTIALGROUND));
	// perform C touch function
	bi::walkmove (0.0f, 0.0f);
	QSETF (self, fld::flags, 435478, (float)((int)currentflags | (int)qk::FL_ONGROUND));
	if ((org.x != self->origin.x) || (org.y != self->origin.y))
	{
		org = self->origin;
	}
	else
	{
		self.set (&qfields::origin, org);
	}
	glm::vec3 v = org;
	v.z = (self->maxs.z + org.z) + 1.0f;
	bi::traceline (org, v, 1.0f, self);
	if ((self->waterlevel == 3.0f) && (self->movetype == qk::MOVETYPE_WALK))
	{
		self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
	}
	else if ((G->trace_plane_normal.z <= 0.699999988f) && (G->trace_fraction != 1.0f))
	{
		self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
		// ~ hip_fbx bugfix
	}
	else
	{
		if (!QI (bi::droptofloor ()))
		{
			self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
		}
		else if ((org.z - self->origin.z) < 2.0f)
		{
			self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_ONGROUND));
		}
		else
		{
			self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
		}
	}
	bi::setorigin (self, org);
}

// frikbot/bot_phys.qc:472
float botCheckForStep (Ent self, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::botCheckForStep);
	glm::vec3 v;
	glm::vec3 currentorigin = self->origin;
	float currentflags = self->flags;
	// self.flags = FL_ONGROUND | FL_PARTIALGROUND;
	self.set (&qfields::flags, 1536.0f);
	dir = qbi::normalize (dir);
	dir.z = 0.0f;
	float yaw = bi::vectoyaw (dir);
	if (bi::walkmove (yaw, 3.0f) != 0.0f)
	{
		if (bi::droptofloor () != 0.0f)
		{
			float stepdistance = self->origin.z - currentorigin.z;
			v = self->origin - currentorigin;
			v.z = 0.0f;
			float movedistance = qbi::vlen (v);
			if ((stepdistance > 0.0f) && (stepdistance <= 16.0f) && (movedistance != 0.0f))
			{
				self.set (&qfields::flags, (float)((int)currentflags | (int)qk::FL_PARTIALGROUND));
				return 1.0f;
			}
		}
	}
	self.set (&qfields::flags, currentflags);
	v = currentorigin;
	v.z = self->origin.z;
	if (qbi::vlen (v - self->origin) <= 4.0f)
	{
		bi::setorigin (self, currentorigin);
	}
	return 0.0f;
}

// frikbot/bot_phys.qc:507
void BruteForceStep (Ent self, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BruteForceStep);
	float t2 = F (86474); // (read before written on a path: the VM's slot)
	float i = 0.0f;
	glm::vec3 currentorigin = self->origin;
	float currentflags = self->flags;
	float len = qbi::vlen (dir);
	if (len > 16.0f)
	{
		dir = qbi::normalize (dir) * 16.0f;
	}
	bi::setorigin (self, currentorigin + dir);
	while (frame.turn ())
	{
		float t0 = i < 18.0f;
		if (QI (t0))
		{
			t2 = !bi::walkmove (0.0f, 0.0f);
		}
		if (!(t0 && t2))
			break;
		t2 = QF (QCPP_ADDRESS (self, fld::origin_z, 435620));
		QCPP_STOREP (QI (t2), QI (currentorigin.z + i));
		i = i + 2.0f;
	}
	self.set (&qfields::flags, currentflags);
	if (i >= 18.0f)
	{
		bi::setorigin (self, currentorigin);
	}
}

// frikbot/bot_phys.qc:533
void PostPhysics ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PostPhysics);
	[[maybe_unused]] glm::vec3 org;
	G->self = E (G->self)->owner;
	QSETV3 (G->self,
	        fld::velocity_x,
	        435640,
	        (E (G->self)->velocity - E (E (G->self)->phys_obj)->dest1) + E (E (G->self)->phys_obj)->velocity);
	if (qveq (E (E (G->self)->phys_obj)->dest2, E (G->self)->origin))
	{
		bi::setorigin (G->self, E (E (G->self)->phys_obj)->origin);
		if (E (G->self)->movetype == qk::MOVETYPE_WALK)
		{
			int t3 = QI (E (E (G->self)->phys_obj)->dest1.x);
			float t4 = QF (t3) != 0.0f;
			if (!QI (t4))
			{
				t4 = E (E (G->self)->phys_obj)->dest1.y;
			}
			if (QF (t3) || t4)
			{
				if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) || (E (G->self)->waterlevel <= 2.0f))
				{
					glm::vec3 obstr = E (E (G->self)->phys_obj)->movedir - E (G->self)->origin;
					obstr.z = 0.0f;
					if (qbi::vlen (obstr) > 0.100000001f)
					{
						float dst = qbi::vlen (obstr);
						float back = bi::vectoyaw (obstr);
						float cflags = E (G->self)->flags;
						game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_PARTIALGROUND));
						if (bi::walkmove (back, dst) != 0.0f)
						{
							game::self ().set (&qfields::flags, cflags);
							QSETF (E (G->self)->phys_obj, fld::dest1_z, 435698, 0.0f);
							QSETV3 (G->self,
							        fld::velocity_x,
							        435707,
							        (E (G->self)->velocity + E (E (G->self)->phys_obj)->dest1) -
							            E (E (G->self)->phys_obj)->velocity);
						}
						else
						{
							if (dst > 1.0f)
							{
								qc::frik_obstructed (game::self (), obstr, 0.0f);
							}
							org = E (G->self)->origin;
							game::self ().set (&qfields::flags, cflags);
							obstr = E (E (G->self)->phys_obj)->dest1;
							obstr.x = 0.0f;
							if (!QI (qc::botCheckForStep (game::self (), obstr)))
							{
								obstr = E (E (G->self)->phys_obj)->dest1;
								obstr.y = 0.0f;
								if (!QI (qc::botCheckForStep (game::self (), obstr)))
								{
									qc::BruteForceStep (game::self (), E (E (G->self)->phys_obj)->dest1);
								}
							}
						}
					}
				}
			}
		}
	}
	qc::SV_CheckOnGround (game::self ());
	qc::PlayerPostThink ();
	qc::BotAI ();
	game::self ().set (&qfields::dmg_save, 0.0f);
	game::self ().set (&qfields::dmg_take, 0.0f);
}

// frikbot/bot_phys.qc:605
void SV_FlyMove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_FlyMove);
	if (self->phys_obj == G->world)
	{
		self.set (&qfields::phys_obj, bi::find (G->world, fld::classname, qstr::phys_obj));
		while (frame.turn () && (E (self->phys_obj)->owner != self))
		{
			self.set (&qfields::phys_obj, bi::find (self->phys_obj, fld::classname, qstr::phys_obj));
			if (!(self->phys_obj == G->world))
				continue;
			bi::error (qstr::no_physics_entity_spawned_nl_make);
		}
	}
	bi::setmodel (self->phys_obj, G->string_null);
	self->phys_obj.set (&qfields::movetype, qk::MOVETYPE_STEP);
	self->phys_obj.set (&qfields::solid, qk::SOLID_TRIGGER);
	self->phys_obj.set (&qfields::touch, game::Fn (fnum::RemoveThud));
	bi::setsize (self->phys_obj, self->mins, self->maxs);
	int t0 = self->phys_obj.ofs ();
	glm::vec3 v0 = self->origin;
	self->phys_obj.set (&qfields::origin, v0);
	Ent (t0).set (&qfields::dest2, v0);
	self->phys_obj.set (&qfields::watertype, 0.0f);
	self->phys_obj.set (&qfields::movedir, self->origin + (G->real_frametime * self->velocity));
	t0 = self->phys_obj.ofs ();
	v0 = self->velocity;
	QSETV3 (self->phys_obj, fld::velocity_x, 435804, v0);
	Ent (t0).set (&qfields::dest1, v0);
	QSETF (self->phys_obj, fld::velocity_z, 435813, E (self->phys_obj)->velocity.z + (G->sv_gravity * G->real_frametime));
	self->phys_obj.set (&qfields::flags, 0.0f);
	self->phys_obj.set (&qfields::think, game::Fn (fnum::PostPhysics));
	self->phys_obj.set (&qfields::nextthink, G->time);
}

// frikbot/bot_phys.qc:640
void bot_find_physobj (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_find_physobj);
	if (self->phys_obj == G->world)
	{
		self.set (&qfields::phys_obj, bi::find (G->world, fld::classname, qstr::phys_obj));
		while (frame.turn () && (E (self->phys_obj)->owner != self))
		{
			self.set (&qfields::phys_obj, bi::find (self->phys_obj, fld::classname, qstr::phys_obj));
			if (!(self->phys_obj == G->world))
				continue;
			bi::error (qstr::no_physics_entity_spawned_nl_make);
		}
	}
}

// frikbot/bot_phys.qc:658
void PostPmoveWalk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PostPmoveWalk);
	G->self = E (G->self)->owner;
	if (qbi::vlen (E (E (G->self)->phys_obj)->dest1) > 1.0f)
	{
		qc::frik_obstructed (game::self (), E (E (G->self)->phys_obj)->dest1, 0.0f);
	}
	qc::PlayerPostThink ();
	qc::BotAI ();
	game::self ().set (&qfields::dmg_save, 0.0f);
	game::self ().set (&qfields::dmg_take, 0.0f);
}

// frikbot/bot_phys.qc:672
void SV_PmoveWalk (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_PmoveWalk);
	glm::vec3 obstr = bi::botmovewalk ();
	qc::bot_find_physobj (self);
	bi::setmodel (self->phys_obj, G->string_null);
	self->phys_obj.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self->phys_obj.set (&qfields::solid, qk::SOLID_NOT);
	self->phys_obj.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	QSETV3 (self->phys_obj, fld::velocity_x, 435884, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (self->phys_obj, self->origin);
	self->phys_obj.set (&qfields::dest1, obstr);
	self->phys_obj.set (&qfields::think, game::Fn (fnum::PostPmoveWalk));
	self->phys_obj.set (&qfields::nextthink, G->time);
}

// frikbot/bot_phys.qc:687
void SV_Physics_Toss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_Physics_Toss);
	if (!QI (qc::SV_RunThink ()))
	{
		return;
	}
	if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		QSETV3 (G->self, fld::velocity_x, 435907, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::BotAI ();
		return;
	}
	if (E (G->self)->movetype != qk::MOVETYPE_FLY)
	{
		qc::SV_AddGravity (game::self (), 1.0f);
	}
	QSETV3 (G->self, fld::angles_x, 435920, E (G->self)->angles + (G->real_frametime * E (G->self)->avelocity));
	qc::SV_FlyMove (game::self ());
}

// frikbot/bot_phys.qc:703
void SV_Physics_Client ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_Physics_Client);
	qc::PlayerPreThink ();
	if (E (G->self)->movetype == qk::MOVETYPE_NONE)
	{
		if (!QI (qc::SV_RunThink ()))
		{
			return;
		}
		qc::PlayerPostThink ();
		qc::BotAI ();
		return;
	}
	if ((E (G->self)->movetype == qk::MOVETYPE_WALK) || (E (G->self)->movetype == qk::MOVETYPE_STEP))
	{
		if (!QI (qc::SV_RunThink ()))
		{
			return;
		}
		if (G->bot_pmove && (G->bot_pmove != 0.0f) && (E (G->self)->movetype == qk::MOVETYPE_WALK))
		{
			// QVR: through the moves players' walks run
			qc::SV_PmoveWalk (game::self ());
			return;
		}
		if (!qc::SV_CheckWater (game::self ()) && !(float)((int)E (G->self)->flags & (int)qk::FL_WATERJUMP))
		{
			qc::SV_AddGravity (game::self (), 1.0f);
		}
		qc::SV_FlyMove (game::self ());
		return;
	}
	if ((E (G->self)->movetype == qk::MOVETYPE_TOSS) || (E (G->self)->movetype == qk::MOVETYPE_BOUNCE))
	{
		qc::SV_Physics_Toss ();
		return;
	}
	if (E (G->self)->movetype == qk::MOVETYPE_FLY)
	{
		if (!QI (qc::SV_RunThink ()))
		{
			return;
		}
		qc::SV_FlyMove (game::self ());
		return;
	}
	if (E (G->self)->movetype == qk::MOVETYPE_NOCLIP)
	{
		if (!QI (qc::SV_RunThink ()))
		{
			return;
		}
		game::self ().set (&qfields::origin, E (G->self)->origin + (G->real_frametime * E (G->self)->velocity));
		qc::PlayerPostThink ();
		qc::BotAI ();
		return;
	}
	bi::error (qstr::sv_physics_client_bad_movetype_bot);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
