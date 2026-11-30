// bot_phys.cpp -- the game code of QuakeC's frikbot/bot_phys.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "decls/base.h"
#include "gview/frikbot/bot_phys.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
constexpr int anglemod = 283;
constexpr int traceline = 15;
constexpr int makevectors = 2;
constexpr int pointcontents = 36;
constexpr int walkmove = 29;
constexpr int droptofloor = 30;
constexpr int setorigin = 3;
constexpr int vectoyaw = 12;
constexpr int find = 17;
constexpr int error = 9;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int botmovewalk = 314;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// frikbot/bot_phys.qc:58
float CL_KeyState (float key)
{
	const FnFrame frame (fnum::CL_KeyState, 4);
	const Ent self = game::self ();
	// return ((self.keys & key) > 0);
	return (float)((int)self->keys & (int)key) > 0.0f;
}

// frikbot/bot_phys.qc:63
void CL_KeyMove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CL_KeyMove, 5);
	const Ent self = game::self ();
	float anglespeed, t0, t3;
	glm::vec3 view, v0;
	// vector view = '0 0 0';
	view = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(self.keys != self.oldkeys)
	if (self->keys != self->oldkeys)
	{
		// self.movevect = '0 0 0';
		self.set (&qfields::movevect, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.movevect_y = self.movevect_y + (350 * CL_KeyState(KEY_MOVERIGHT));
		t0 = self->movevect.y;
		t3 = 350.0f * qc::CL_KeyState(G->FL_CLIENT_);
		t0 = t0 + t3;
		QSETF(G->self, fld::movevect_y, 434896, t0);
		// self.movevect_y = self.movevect_y - (350 * CL_KeyState(KEY_MOVELEFT));
		t0 = self->movevect.y;
		t3 = 350.0f * qc::CL_KeyState(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t0 = t0 - t3;
		QSETF(G->self, fld::movevect_y, 434903, t0);
		// self.movevect_x = self.movevect_x + (200 * CL_KeyState(KEY_MOVEFORWARD));
		t0 = self->movevect.x;
		t3 = 200.0f * qc::CL_KeyState(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		t0 = t0 + t3;
		QSETF(G->self, fld::movevect, 434910, t0);
		// self.movevect_x = self.movevect_x - (200 * CL_KeyState(KEY_MOVEBACK));
		t0 = self->movevect.x;
		t3 = 200.0f * qc::CL_KeyState(G->FL_MONSTER_);
		t0 = t0 - t3;
		QSETF(G->self, fld::movevect, 434917, t0);
		// self.movevect_z = self.movevect_z + (200 * CL_KeyState(KEY_MOVEUP));
		t0 = self->movevect.z;
		t3 = 200.0f * qc::CL_KeyState(G->TRUE_);
		t0 = t0 + t3;
		QSETF(G->self, fld::movevect_z, 434924, t0);
		// self.movevect_z = self.movevect_z - (200 * CL_KeyState(KEY_MOVEDOWN));
		t0 = self->movevect.z;
		t3 = 200.0f * qc::CL_KeyState(G->VR_ATT_DAGGER_);
		t0 = t0 - t3;
		QSETF(G->self, fld::movevect_z, 434931, t0);
		// if(!(self.b_aiflags & AI_PRECISION))
		if (!QI((float)((int)self->b_aiflags & (int)G->FL_MONSTER_)))
		{
			// self.movevect = self.movevect * 2;
			self.set (&qfields::movevect, self->movevect * 2.0f);
		}
		// self.oldkeys = self.keys;
	}
	self.set (&qfields::oldkeys, self->keys);
	// if(self.b_skill != 2) // use mouse emulation
	if (self->b_skill != 2.0f)
	{
		// anglespeed = 1.5 * real_frametime * bot_turn(self); // QVR: slower at skills 0 and 1 (bot_fight.qc bot_turn)
		t0 = 1.5f * G->real_frametime;
		anglespeed = t0 * qc::bot_turn(G->self.ofs ());
		// self.v_angle_y = self.v_angle_y + anglespeed * CL_KeyState(KEY_LOOKLEFT) * 140;
		t0 = self->v_angle.y;
		t3 = anglespeed * qc::CL_KeyState(G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t0 = t0 + (t3 * 140.0f);
		QSETF(G->self, fld::v_angle_y, 434956, t0);
		// self.v_angle_y = self.v_angle_y - anglespeed * CL_KeyState(KEY_LOOKRIGHT) * 140;
		t0 = self->v_angle.y;
		t3 = anglespeed * qc::CL_KeyState(G->FL_ONGROUND_);
		t0 = t0 - (t3 * 140.0f);
		QSETF(G->self, fld::v_angle_y, 434964, t0);
		// self.v_angle_x = self.v_angle_x - anglespeed * CL_KeyState(KEY_LOOKUP) * 150;
		t0 = self->v_angle.x;
		t3 = anglespeed * qc::CL_KeyState(G->QVR_VRBITS0_OFFHAND_RELOADING_);
		t0 = t0 - (t3 * 150.0f);
		QSETF(G->self, fld::v_angle_x, 434972, t0);
		// self.v_angle_x = self.v_angle_x + anglespeed * CL_KeyState(KEY_LOOKDOWN) * 150;
		t0 = self->v_angle.x;
		t3 = anglespeed * qc::CL_KeyState(G->VR_HANDGUARD_MAIN_);
		t0 = t0 + (t3 * 150.0f);
		QSETF(G->self, fld::v_angle_x, 434980, t0);
		// else
		// view_x = angcomp(self.b_angle_x, self.v_angle_x);
	}
	else
	{
		view.x = qc::angcomp(self->b_angle.x, self->v_angle.x);
		// view_y = angcomp(self.b_angle_y, self.v_angle_y);
		view.y = qc::angcomp(self->b_angle.y, self->v_angle.y);
		// if(vlen(view) > 30)
		t0 = qbi::vlen(view) > 30.0f;
		if (QI(t0))
		{
			// self.mouse_emu = self.mouse_emu + (view * 30);
			self.set (&qfields::mouse_emu, self->mouse_emu + (view * 30.0f));
			// if(vlen(self.mouse_emu) > 180)
			t0 = qbi::vlen(self->mouse_emu) > 180.0f;
			if (QI(t0))
			{
				// self.mouse_emu = normalize(self.mouse_emu) * 180;
				v0 = qbi::normalize(self->mouse_emu) * 180.0f;
				self.set (&qfields::mouse_emu, v0);
			}
			// else
			// self.mouse_emu = view * (1 / real_frametime);
		}
		else
		{
			v0 = view * (1.0f / G->real_frametime);
			self.set (&qfields::mouse_emu, v0);
			// self.v_angle = self.v_angle + self.mouse_emu * real_frametime;
		}
		QSETV3(G->self, fld::v_angle_x, 435018, self->v_angle + (self->mouse_emu * G->real_frametime));
		// if(self.v_angle_x > 80)
	}
	if (self->v_angle.x > 80.0f)
	{
		// self.v_angle_x = 80;
		QSETF(G->self, fld::v_angle_x, 435023, 80.0f);
		// else if(self.v_angle_x < -70)
	}
	else if (self->v_angle.x < -70.0f)
	{
		// self.v_angle_x = -70;
		QSETF(G->self, fld::v_angle_x, 435029, -70.0f);
	}
	// if(self.v_angle_z > 50)
	if (self->v_angle.z > 50.0f)
	{
		// self.v_angle_z = 50;
		QSETF(G->self, fld::v_angle_z, 435034, 50.0f);
		// else if(self.v_angle_z < -50)
	}
	else if (self->v_angle.z < -50.0f)
	{
		// self.v_angle_z = -50;
		QSETF(G->self, fld::v_angle_z, 435040, -50.0f);
	}
	// self.v_angle_y = anglemod(self.v_angle_y);
	QBUILTIN(qb::anglemod, self->v_angle.y);
	QSETF(G->self, fld::v_angle_y, 435044, F(OFS_RETURN));
	// };
}

// frikbot/bot_phys.qc:137
void SV_UserFriction ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_UserFriction, 4);
	const Ent self = game::self ();
	float sped, friction, newspeed;
	glm::vec3 vel, start, stop;
	// vel = self.velocity;
	vel = self->velocity;
	// vel_z =0;
	vel.z = 0.0f;
	// sped = vlen(vel);
	sped = qbi::vlen(vel);
	// vel = self.velocity;
	vel = self->velocity;
	// if(!sped)
	if (!QI(sped))
	{
		// return;
		return;
	}
	// start_x = stop_x = self.origin_x + vel_x / (sped * 16);
	stop.x = self->origin.x + (vel.x / (sped * 16.0f));
	start.x = stop.x;
	// start_y = stop_y = self.origin_y + vel_y / (sped * 16);
	stop.y = self->origin.y + (vel.y / (sped * 16.0f));
	start.y = stop.y;
	// start_z = self.origin_z + self.mins_z;
	start.z = self->origin.z + self->mins.z;
	// stop_z = start_z - 34;
	stop.z = start.z - 34.0f;
	// traceline(start, stop, TRUE, self);
	QBUILTIN(qb::traceline, start, stop, G->TRUE_, G->self);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// friction = sv_friction * 2; // 2 is default edgefriction, removed for QW compatability
		friction = G->sv_friction * 2.0f;
		// else
		// friction = sv_friction;
	}
	else
	{
		friction = G->sv_friction;
		// if(sped < sv_stopspeed)
	}
	if (sped < G->sv_stopspeed)
	{
		// newspeed = sped - real_frametime * sv_stopspeed * friction;
		newspeed = sped - ((G->real_frametime * G->sv_stopspeed) * friction);
		// else
		// newspeed = sped - real_frametime * sped * friction;
	}
	else
	{
		newspeed = sped - ((G->real_frametime * sped) * friction);
		// if(newspeed < 0)
	}
	if (newspeed < 0.0f)
	{
		// newspeed = 0;
		newspeed = 0.0f;
	}
	// newspeed = newspeed / sped;
	newspeed = newspeed / sped;
	// self.velocity_y = vel_y * newspeed;
	QSETF(G->self, fld::velocity_y, 435093, vel.y * newspeed);
	// self.velocity_x = vel_x * newspeed;
	QSETF(G->self, fld::velocity_x, 435096, vel.x * newspeed);
	// };
}

// frikbot/bot_phys.qc:175
void SV_WaterJump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_WaterJump, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if(time > self.teleport_time || !self.waterlevel)
	t0 = G->time > self->teleport_time;
	if (!QI(t0))
	{
		t1 = !self->waterlevel;
	}
	if (t0 || t1)
	{
		// self.flags = self.flags - (self.flags & FL_WATERJUMP);
		t0 = self->flags - (float)((int)self->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
		self.set (&qfields::flags, t0);
		// self.teleport_time = 0;
		self.set (&qfields::teleport_time, 0.0f);
	}
	// self.velocity_x = self.movedir_x;
	QSETF(G->self, fld::velocity_x, 435115, self->movedir.x);
	// self.velocity_y = self.movedir_y;
	QSETF(G->self, fld::velocity_y, 435118, self->movedir.y);
	// };
}

// frikbot/bot_phys.qc:186
void DropPunchAngle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DropPunchAngle, 2);
	const Ent self = game::self ();
	float len;
	// len = vlen(self.punchangle);
	len = qbi::vlen(self->punchangle);
	// self.punchangle = normalize(self.punchangle);
	QSETV(OFS_RETURN, qbi::normalize(self->punchangle));
	self.set (&qfields::punchangle, QV(OFS_RETURN));
	// len = len - 10 * real_frametime;
	len = len - (10.0f * G->real_frametime);
	// if(len < 0)
	if (len < 0.0f)
	{
		// len = 0;
		len = 0.0f;
	}
	// self.punchangle = self.punchangle * len;
	self.set (&qfields::punchangle, self->punchangle * len);
	// };
}

// frikbot/bot_phys.qc:198
void SV_AirAccelerate (glm::vec3 wishvel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_AirAccelerate, 2);
	const Ent self = game::self ();
	float addspeed, wishspd, accelspeed, currentspeed;
	// wishspd = vlen(wishvel);
	wishspd = qbi::vlen(wishvel);
	// wishvel = normalize(wishvel);
	wishvel = qbi::normalize(wishvel);
	// if(wishspd > 30)
	if (wishspd > 30.0f)
	{
		// wishspd = 30;
		wishspd = 30.0f;
	}
	// currentspeed = self.velocity * wishvel;
	currentspeed = qdot(self->velocity, wishvel);
	// addspeed = wishspd - currentspeed;
	addspeed = wishspd - currentspeed;
	// if(addspeed <= 0)
	if (addspeed <= 0.0f)
	{
		// return;
		return;
	}
	// accelspeed = 10 * sv_accelerate * wishspd * real_frametime;
	accelspeed = ((10.0f * G->sv_accelerate) * wishspd) * G->real_frametime;
	// if(accelspeed > addspeed)
	if (accelspeed > addspeed)
	{
		// accelspeed = addspeed;
		accelspeed = addspeed;
	}
	// self.velocity = self.velocity + accelspeed * wishvel;
	QSETV3(G->self, fld::velocity_x, 435162, self->velocity + (accelspeed * wishvel));
	// };
}

// frikbot/bot_phys.qc:217
void SV_Accelerate (glm::vec3 wishvel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_Accelerate, 2);
	const Ent self = game::self ();
	float addspeed, wishspd, accelspeed, currentspeed;
	// wishspd = vlen(wishvel);
	wishspd = qbi::vlen(wishvel);
	// wishvel = normalize(wishvel);
	wishvel = qbi::normalize(wishvel);
	// currentspeed = self.velocity * wishvel;
	currentspeed = qdot(self->velocity, wishvel);
	// addspeed = wishspd - currentspeed;
	addspeed = wishspd - currentspeed;
	// if(addspeed <= 0)
	if (addspeed <= 0.0f)
	{
		// return;
		return;
	}
	// accelspeed = sv_accelerate * wishspd * real_frametime;
	accelspeed = (G->sv_accelerate * wishspd) * G->real_frametime;
	// if(accelspeed > addspeed)
	if (accelspeed > addspeed)
	{
		// accelspeed = addspeed;
		accelspeed = addspeed;
	}
	// self.velocity = self.velocity + accelspeed * wishvel;
	QSETV3(G->self, fld::velocity_x, 435185, self->velocity + (accelspeed * wishvel));
	// };
}

// frikbot/bot_phys.qc:234
void SV_WaterMove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_WaterMove, 3);
	const Ent self = game::self ();
	float max_speed, wishspeed, addspeed, cspeed, newspeed;
	glm::vec3 wishvel, v0;
	// max_speed = sv_maxspeed * 1.0;
	max_speed = G->sv_maxspeed;
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, self->v_angle);
	// wishvel = v_right * self.movevect_y + v_forward * self.movevect_x;
	v0 = G->v_right * self->movevect.y;
	wishvel = v0 + (G->v_forward * self->movevect.x);
	// if(self.movevect == '0 0 0')
	if (qveq(self->movevect, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// wishvel_z = wishvel_z - 60;
		wishvel.z = wishvel.z - 60.0f;
		// else
		// wishvel_z = wishvel_z + self.movevect_z;
	}
	else
	{
		wishvel.z = wishvel.z + self->movevect.z;
		// wishspeed = vlen(wishvel);
	}
	wishspeed = qbi::vlen(wishvel);
	// if(wishspeed > max_speed)
	if (wishspeed > max_speed)
	{
		// wishvel = (max_speed / wishspeed) * wishvel;
		wishvel = (max_speed / wishspeed) * wishvel;
		// wishspeed = max_speed;
		wishspeed = max_speed;
	}
	// wishspeed = wishspeed * 0.7;
	wishspeed = wishspeed * 0.699999988f;
	// cspeed = vlen(self.velocity);
	cspeed = qbi::vlen(self->velocity);
	// if(cspeed)
	if (cspeed != 0.0f)
	{
		// newspeed = cspeed - (real_frametime * cspeed * sv_friction);
		newspeed = cspeed - ((G->real_frametime * cspeed) * G->sv_friction);
		// if(newspeed < 0)
		if (newspeed < 0.0f)
		{
			// newspeed = 0;
			newspeed = 0.0f;
		}
		// self.velocity = self.velocity * (newspeed / cspeed);
		v0 = self->velocity * (newspeed / cspeed);
		QSETV3(G->self, fld::velocity_x, 435226, v0);
		// else
		// newspeed = 0;
	}
	else
	{
		newspeed = 0.0f;
		// if(!wishspeed)
	}
	if (!QI(wishspeed))
	{
		// return;
		return;
	}
	// addspeed = wishspeed - newspeed;
	addspeed = wishspeed - newspeed;
	// if(addspeed <= 0)
	if (addspeed <= 0.0f)
	{
		// return;
		return;
	}
	// wishvel = normalize(wishvel);
	wishvel = qbi::normalize(wishvel);
	// cspeed = sv_accelerate * wishspeed * real_frametime;
	cspeed = (G->sv_accelerate * wishspeed) * G->real_frametime;
	// if(cspeed > addspeed)
	if (cspeed > addspeed)
	{
		// cspeed = addspeed;
		cspeed = addspeed;
	}
	// self.velocity = self.velocity + cspeed * wishvel;
	QSETV3(G->self, fld::velocity_x, 435247, self->velocity + (cspeed * wishvel));
	// };
}

// frikbot/bot_phys.qc:280
void SV_AirMove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_AirMove, 6);
	const Ent self = game::self ();
	float max_speed, t3;
	glm::vec3 wishvel, vangle, v0;
	// max_speed = sv_maxspeed * 1.0;
	max_speed = G->sv_maxspeed;
	// vangle = self.v_angle;
	vangle = self->v_angle;
	// vangle_x = vangle_z = 0;
	vangle.z = 0.0f;
	vangle.x = 0.0f;
	// makevectors(vangle);
	QBUILTIN(qb::makevectors, vangle);
	// if(time < self.teleport_time && (self.movevect_x < 0))
	if (G->time < self->teleport_time && self->movevect.x < 0.0f)
	{
		// self.movevect_x = 0;
		QSETF(G->self, fld::movevect, 435263, 0.0f);
	}
	// wishvel = v_right * self.movevect_y + v_forward * self.movevect_x;
	v0 = G->v_right * self->movevect.y;
	wishvel = v0 + (G->v_forward * self->movevect.x);
	// if(self.movetype != MOVETYPE_WALK)
	if (self->movetype != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// wishvel_z = self.movevect_z;
		wishvel.z = self->movevect.z;
		// else
		// wishvel_z = 0;
	}
	else
	{
		wishvel.z = 0.0f;
		// if(vlen(wishvel) > max_speed)
	}
	t3 = qbi::vlen(wishvel) > max_speed;
	if (QI(t3))
	{
		// wishvel = normalize(wishvel) * max_speed;
		wishvel = qbi::normalize(wishvel) * max_speed;
	}
	// if(self.movetype == MOVETYPE_NOCLIP)
	if (self->movetype == G->FL_CLIENT_)
	{
		// self.velocity = wishvel;
		QSETV3(G->self, fld::velocity_x, 435286, wishvel);
		// };
		return;
	}
	// else if(self.flags & FL_ONGROUND)
	if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// SV_UserFriction();
		qc::SV_UserFriction();
		// SV_Accelerate(wishvel);
		qc::SV_Accelerate(wishvel);
		// };
		return;
	}
	// SV_AirAccelerate (wishvel);
	qc::SV_AirAccelerate(wishvel);
	// };
}

// frikbot/bot_phys.qc:312
void SV_ClientThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_ClientThink, 3);
	const Ent self = game::self ();
	float t2;
	int t3;
	glm::vec3 vangle;
	// if(self.movetype == MOVETYPE_NONE)
	if (self->movetype == G->cVR_OffHand)
	{
		// return;
		return;
	}
	// DropPunchAngle();
	qc::DropPunchAngle();
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;
		return;
	}
	// self.v_angle_z = 0; // V_CalcRoll removed, sucks
	QSETF(G->self, fld::v_angle_z, 435309, 0.0f);
	// self.angles_z = self.v_angle_z * 4;
	t3 = QCPP_ADDRESS(G->self, fld::angles_z, 435313);
	QCPP_STOREP(t3, QI(self->v_angle.z * 4.0f));
	// vangle = self.v_angle + self.punchangle;
	vangle = self->v_angle + self->punchangle;
	// if(!self.fixangle)
	if (!QI(self->fixangle))
	{
		// self.angles_x = (vangle_x / -3);
		t3 = QCPP_ADDRESS(G->self, fld::angles_x, 435321);
		QCPP_STOREP(t3, QI(vangle.x / -3.0f));
		// self.angles_y = vangle_y;
		QSETF(G->self, fld::angles_y, 435323, vangle.y);
		// } else
		// self.v_angle = self.angles;
	}
	else
	{
		QSETV3(G->self, fld::v_angle_x, 435327, self->angles);
		// self.fixangle = 0;
		self.set (&qfields::fixangle, 0.0f);
		// if(bot_pmove)
	}
	if (G->bot_pmove != 0.0f)
	{
		// return; // QVR: its walk is its move's (botmovewalk), as a player's (sv_user.c VR_PredictThink)
		return;
	}
	// if(self.flags & FL_WATERJUMP)
	if ((float)((int)self->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// SV_WaterJump();
		qc::SV_WaterJump();
		// return;
		return;
	}
	// if((self.waterlevel >= 2) && (self.movetype != MOVETYPE_NOCLIP))
	t2 = self->waterlevel >= 2.0f;
	if (QI(t2))
	{
		t3 = QI(self->movetype != G->FL_CLIENT_);
	}
	if (t2 && QF(t3))
	{
		// SV_WaterMove();
		qc::SV_WaterMove();
		// return;
		return;
	}
	// SV_AirMove();
	qc::SV_AirMove();
	// };
}

// frikbot/bot_phys.qc:358
float SV_RunThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_RunThink, 4);
	float thinktime, bkuptime;
	// thinktime = self.nextthink;
	thinktime = E(G->self)->nextthink;
	// bkuptime = time;
	bkuptime = G->time;
	// if(thinktime <= 0 || thinktime > (time + real_frametime))
	if (thinktime <= 0.0f || thinktime > (G->time + G->real_frametime))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(thinktime < time)
	if (thinktime < G->time)
	{
		// thinktime = time;
		thinktime = G->time;
	}
	// self.nextthink = 0;
	game::self ().set (&qfields::nextthink, 0.0f);
	// time = thinktime;
	G->time = thinktime;
	// other = world;
	G->other = G->world;
	// makevectors(self.v_angle); // hack
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// self.think();
	QCALLD(E(G->self)->think);
	// time = bkuptime;
	G->time = bkuptime;
	// return TRUE;
	return G->TRUE_;
}

// frikbot/bot_phys.qc:376
void SV_AddGravity (float scale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_AddGravity, 7);
	const Ent self = game::self ();
	float t0;
	// self.velocity_z = self.velocity_z - (scale * sv_gravity * real_frametime);
	t0 = self->velocity.z - ((scale * G->sv_gravity) * G->real_frametime);
	QSETF(G->self, fld::velocity_z, 435377, t0);
	// };
}

// frikbot/bot_phys.qc:381
float SV_CheckWater ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_CheckWater, 12);
	const Ent self = game::self ();
	float cont;
	glm::vec3 point;
	// point_x = self.origin_x;
	point.x = self->origin.x;
	// point_y = self.origin_y;
	point.y = self->origin.y;
	// self.waterlevel = 0;
	self.set (&qfields::waterlevel, 0.0f);
	// self.watertype = CONTENT_EMPTY;
	self.set (&qfields::watertype, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// point_z = self.origin_z + self.mins_z + 1;
	point.z = (self->origin.z + self->mins.z) + 1.0f;
	// cont = pointcontents(point);
	cont = QBUILTINF(qb::pointcontents, point);
	// if(cont <= CONTENT_WATER)
	if (cont <= G->CONTENT_WATER_)
	{
		// self.watertype = cont;
		self.set (&qfields::watertype, cont);
		// self.waterlevel = 1;
		self.set (&qfields::waterlevel, 1.0f);
		// point_z = self.origin_z + (self.mins_z + self.maxs_z) * 0.5;
		point.z = self->origin.z + ((self->mins.z + self->maxs.z) * 0.5f);
		// cont = pointcontents(point);
		cont = QBUILTINF(qb::pointcontents, point);
		// if(cont <= CONTENT_WATER)
		if (cont <= G->CONTENT_WATER_)
		{
			// self.waterlevel = 2;
			self.set (&qfields::waterlevel, 2.0f);
			// point_z = self.origin_z + self.view_ofs_z;
			point.z = self->origin.z + self->view_ofs.z;
			// cont = pointcontents(point);
			cont = QBUILTINF(qb::pointcontents, point);
			// if(cont <= CONTENT_WATER)
			if (cont <= G->CONTENT_WATER_)
			{
				// self.waterlevel = 3;
				self.set (&qfields::waterlevel, 3.0f);
			}
			// return (self.waterlevel > 1);
		}
	}
	return self->waterlevel > 1.0f;
}

// frikbot/bot_phys.qc:410
void RemoveThud ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::RemoveThud, 2);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int oself;
	// if(other == world)
	if (G->other == G->world)
	{
		// if(self.flags & FL_ONGROUND)
		if (!((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)) goto s435466;
		// self.flags = self.flags - FL_ONGROUND;
		game::self ().set (&qfields::flags, E(G->self)->flags - G->FL_ONGROUND_);
		// };
		return;
	}
	// if(other.solid == SOLID_BSP && (self.flags & FL_ONGROUND))
	t0 = E(G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	}
	if (t0 && QF(t1))
	{
		// self.flags = self.flags - FL_ONGROUND;
		game::self ().set (&qfields::flags, E(G->self)->flags - G->FL_ONGROUND_);
	}
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		return;
	}
	// if(self.owner.solid == SOLID_NOT)
	if (E(E(G->self)->owner)->solid == G->cVR_OffHand)
	{
		// return;
		return;
	}
	// oself = other;
	oself = G->other.ofs ();
	// other = self.owner;
	G->other = E(G->self)->owner;
	// self = oself;
	G->self = Ent (oself);
	// if(self.solid == SOLID_BSP)
	if (E(G->self)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if(self.touch)
		if (E(G->self)->touch)
		{
			// self.touch();
			QCALLD(E(G->self)->touch);
		}
		// };
	}
s435466:
}

// frikbot/bot_phys.qc:441
void SV_CheckOnGround ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_CheckOnGround, 10);
	const Ent self = game::self ();
	float currentflags, t4;
	int t5;
	glm::vec3 org, v;
	// org = self.origin;
	org = self->origin;
	// currentflags = self.flags;
	currentflags = self->flags;
	// self.flags = self.flags | FL_ONGROUND | FL_PARTIALGROUND;
	self.set (&qfields::flags, (float)((int)(float)((int)self->flags | (int)G->FL_ONGROUND_) | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	// walkmove(0,0); // perform C touch function
	QBUILTIN(qb::walkmove, 0.0f, 0.0f);
	// self.flags = currentflags | FL_ONGROUND;
	t5 = QCPP_ADDRESS(G->self, fld::flags, 435478);
	QCPP_STOREP(t5, QI((float)((int)currentflags | (int)G->FL_ONGROUND_)));
	// if((org_x != self.origin_x) || (org_y != self.origin_y))
	t4 = org.x != self->origin.x;
	if (!QI(t4))
	{
		t5 = QI(org.y != self->origin.y);
	}
	if (t4 || QF(t5))
	{
		// org = self.origin;
		org = self->origin;
		// else
		// self.origin = org;
	}
	else
	{
		self.set (&qfields::origin, org);
		// v = org;
	}
	v = org;
	// v_z = self.maxs_z + org_z + 1;
	v.z = (self->maxs.z + org.z) + 1.0f;
	// traceline (org, v, TRUE, self);
	QBUILTIN(qb::traceline, org, v, G->TRUE_, G->self);
	// if((self.waterlevel == 3) && (self.movetype == MOVETYPE_WALK))
	t4 = self->waterlevel == 3.0f;
	if (QI(t4))
	{
		t5 = QI(self->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	if (t4 && QF(t5))
	{
		// self.flags = self.flags - FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
		// else if((trace_plane_normal_z <= 0.7) && (trace_fraction != 1))
	}
	else if ((G->trace_plane_normal.z <= 0.699999988f) && (G->trace_fraction != 1.0f))
	{
		// self.flags = self.flags - FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
		// else if(!droptofloor())    //~ hip_fbx bugfix
	}
	else
	{
		t4 = QBUILTINF(qb::droptofloor);
		if (!QI(t4))
		{
			// self.flags = self.flags - FL_ONGROUND;
			self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
			// else if(org_z - self.origin_z < 2)
		}
		else if ((org.z - self->origin.z) < 2.0f)
		{
			// self.flags = self.flags | FL_ONGROUND;
			self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_ONGROUND_));
			// else
			// self.flags = self.flags - FL_ONGROUND;
		}
		else
		{
			self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
			// setorigin(self, org);
		}
	}
	QBUILTIN(qb::setorigin, G->self, org);
	// };
}

// frikbot/bot_phys.qc:472
float botCheckForStep (glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::botCheckForStep, 6);
	const Ent self = game::self ();
	float currentflags, yaw, stepdistance, movedistance;
	int t2;
	glm::vec3 currentorigin, v;
	// currentorigin = self.origin;
	currentorigin = self->origin;
	// currentflags = self.flags;
	currentflags = self->flags;
	// self.flags = FL_ONGROUND | FL_PARTIALGROUND;
	self.set (&qfields::flags, 1536.0f);
	// dir = normalize(dir);
	dir = qbi::normalize(dir);
	// dir_z = 0;
	dir.z = 0.0f;
	// yaw = vectoyaw(dir);
	yaw = QBUILTINF(qb::vectoyaw, dir);
	// if(walkmove(yaw, 3))
	t2 = QI(QBUILTINF(qb::walkmove, yaw, 3.0f) != 0.0f);
	if (t2)
	{
		// if(droptofloor())
		t2 = QI(QBUILTINF(qb::droptofloor) != 0.0f);
		if (t2)
		{
			// stepdistance = self.origin_z - currentorigin_z;
			stepdistance = self->origin.z - currentorigin.z;
			// v = self.origin - currentorigin;
			v = self->origin - currentorigin;
			// v_z = 0;
			v.z = 0.0f;
			// movedistance = vlen(v);
			movedistance = qbi::vlen(v);
			// if((stepdistance > 0 && stepdistance <= 16) && movedistance != 0)
			t2 = QI((stepdistance > 0.0f) && (stepdistance <= 16.0f));
			if (QF(t2) && (movedistance != 0.0f))
			{
				// self.flags = currentflags | FL_PARTIALGROUND;
				self.set (&qfields::flags, (float)((int)currentflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
				// return 1;
				return 1.0f;
			}
			// self.flags = currentflags;
		}
	}
	self.set (&qfields::flags, currentflags);
	// v = currentorigin;
	v = currentorigin;
	// v_z = self.origin_z;
	v.z = self->origin.z;
	// if(vlen(v - self.origin) <= 4)
	t2 = QI(qbi::vlen(v - self->origin) <= 4.0f);
	if (t2)
	{
		// setorigin(self, currentorigin);
		QBUILTIN(qb::setorigin, G->self, currentorigin);
	}
	// return 0;
	return 0.0f;
}

// frikbot/bot_phys.qc:507
void BruteForceStep (glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BruteForceStep, 5);
	const Ent self = game::self ();
	float t2 = F(86474); // (read before written on a path: the VM's slot)
	float currentflags, len, i, t0;
	glm::vec3 currentorigin;
	// float i = 0;
	i = 0.0f;
	// currentorigin = self.origin;
	currentorigin = self->origin;
	// currentflags = self.flags;
	currentflags = self->flags;
	// len = vlen(dir);
	len = qbi::vlen(dir);
	// if(len > 16)
	if (len > 16.0f)
	{
		// dir = normalize(dir) * 16;
		dir = qbi::normalize(dir) * 16.0f;
	}
	// setorigin(self, currentorigin + dir);
	QBUILTIN(qb::setorigin, G->self, currentorigin + dir);
	// while(i < 18 && !walkmove(0, 0))
	for (;;)
	{
		frame.loop (2);
		t0 = i < 18.0f;
		if (QI(t0))
		{
			t2 = !QBUILTINF(qb::walkmove, 0.0f, 0.0f);
		}
		if (!(t0 && t2)) break;
		// self.origin_z = currentorigin_z + i;
		t2 = QF(QCPP_ADDRESS(G->self, fld::origin_z, 435620));
		QCPP_STOREP(QI(t2), QI(currentorigin.z + i));
		// i = i + 2;
		i = i + 2.0f;
	}
	// }
	// self.flags = currentflags;
	self.set (&qfields::flags, currentflags);
	// if(i >=18)
	if (i >= 18.0f)
	{
		// setorigin(self, currentorigin);
		QBUILTIN(qb::setorigin, G->self, currentorigin);
	}
	// };
}

// frikbot/bot_phys.qc:533
void PostPhysics ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PostPhysics, 15);
	float back, dst, cflags, t4;
	int t3;
	[[maybe_unused]] glm::vec3 org;
	glm::vec3 obstr, v0;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// self.velocity = self.velocity - self.phys_obj.dest1 + self.phys_obj.velocity;
	v0 = E(G->self)->velocity - E(E(G->self)->phys_obj)->dest1;
	v0 = v0 + E(E(G->self)->phys_obj)->velocity;
	QSETV3(G->self, fld::velocity_x, 435640, v0);
	// if(self.phys_obj.dest2 == self.origin)
	if (qveq(E(E(G->self)->phys_obj)->dest2, E(G->self)->origin))
	{
		// setorigin(self, self.phys_obj.origin);
		QBUILTIN(qb::setorigin, G->self, E(E(G->self)->phys_obj)->origin);
		// if(self.movetype == MOVETYPE_WALK)
		if (E(G->self)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if(self.phys_obj.dest1_x || self.phys_obj.dest1_y)
			t3 = QI(E(E(G->self)->phys_obj)->dest1.x);
			t4 = QF(t3) != 0.0f;
			if (!QI(t4))
			{
				t4 = E(E(G->self)->phys_obj)->dest1.y;
			}
			if (QF(t3) || t4)
			{
				// if((self.flags & FL_ONGROUND) || (self.waterlevel <= 2))
				t3 = QI((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
				t4 = QF(t3) != 0.0f;
				if (!QI(t4))
				{
					t4 = E(G->self)->waterlevel <= 2.0f;
				}
				if (QF(t3) || t4)
				{
					// obstr = self.phys_obj.movedir  - self.origin;
					obstr = E(E(G->self)->phys_obj)->movedir - E(G->self)->origin;
					// obstr_z = 0;
					obstr.z = 0.0f;
					// if(vlen(obstr) > 0.1)
					t3 = QI(qbi::vlen(obstr) > 0.100000001f);
					if (t3)
					{
						// dst = vlen(obstr);
						dst = qbi::vlen(obstr);
						// back = vectoyaw(obstr);
						back = QBUILTINF(qb::vectoyaw, obstr);
						// cflags = self.flags;
						cflags = E(G->self)->flags;
						// self.flags = self.flags | FL_PARTIALGROUND;
						game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
						// if(walkmove(back, dst))
						t3 = QI(QBUILTINF(qb::walkmove, back, dst) != 0.0f);
						if (t3)
						{
							// self.flags = cflags;
							game::self ().set (&qfields::flags, cflags);
							// self.phys_obj.dest1_z = 0;
							QSETF(E(G->self)->phys_obj, fld::dest1_z, 435698, 0.0f);
							// self.velocity = self.velocity + self.phys_obj.dest1 - self.phys_obj.velocity;
							v0 = E(G->self)->velocity + E(E(G->self)->phys_obj)->dest1;
							v0 = v0 - E(E(G->self)->phys_obj)->velocity;
							QSETV3(G->self, fld::velocity_x, 435707, v0);
							// else
							// if(dst > 1)
						}
						else
						{
							if (dst > 1.0f)
							{
								// frik_obstructed(obstr, FALSE);
								qc::frik_obstructed(obstr, G->cVR_OffHand);
							}
							// org = self.origin;
							org = E(G->self)->origin;
							// self.flags = cflags;
							game::self ().set (&qfields::flags, cflags);
							// obstr = self.phys_obj.dest1;
							obstr = E(E(G->self)->phys_obj)->dest1;
							// obstr_x = 0;
							obstr.x = 0.0f;
							// if(!botCheckForStep(obstr))
							t3 = QI(qc::botCheckForStep(obstr));
							if (!t3)
							{
								// obstr = self.phys_obj.dest1;
								obstr = E(E(G->self)->phys_obj)->dest1;
								// obstr_y = 0;
								obstr.y = 0.0f;
								// if(!botCheckForStep(obstr))
								t3 = QI(qc::botCheckForStep(obstr));
								if (!t3)
								{
									// BruteForceStep(self.phys_obj.dest1);
									qc::BruteForceStep(E(E(G->self)->phys_obj)->dest1);
								}
								// SV_CheckOnGround();
							}
						}
					}
				}
			}
		}
	}
	qc::SV_CheckOnGround();
	// PlayerPostThink();
	qc::PlayerPostThink();
	// BotAI();
	qc::BotAI();
	// self.dmg_take = self.dmg_save = 0;
	game::self ().set (&qfields::dmg_save, 0.0f);
	game::self ().set (&qfields::dmg_take, 0.0f);
	// };
}

// frikbot/bot_phys.qc:605
void SV_FlyMove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_FlyMove, 3);
	const Ent self = game::self ();
	int t0, t1;
	glm::vec3 v0;
	// if(self.phys_obj == world)
	if (self->phys_obj == G->world)
	{
		// self.phys_obj = find(world,classname,"phys_obj");
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(64000, "phys_obj"));
		self.set (&qfields::phys_obj, Ent (I(OFS_RETURN)));
		// while (self.phys_obj.owner != self)
		for (;;)
		{
			frame.loop (4);
			if (!(E(self->phys_obj)->owner != G->self)) break;
			// self.phys_obj = find(self.phys_obj,classname,"phys_obj");
			QBUILTIN(qb::find, self->phys_obj.bits (), fld::classname, QSTR(64000, "phys_obj"));
			self.set (&qfields::phys_obj, Ent (I(OFS_RETURN)));
			// if(self.phys_obj == world)
			if (!(self->phys_obj == G->world)) continue;
			// error("No physics entity spawned!\nMake sure BotInit was called\n");
			QBUILTIN(qb::error, QSTR(64116, "No physics entity spawned!\nMake sure BotInit was called\n"));
		}
		// }
	}
	// setmodel(self.phys_obj, string_null);
	QBUILTIN(qb::setmodel, self->phys_obj.bits (), G->string_null);
	// self.phys_obj.movetype = MOVETYPE_STEP;
	Ent (self->phys_obj).set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.phys_obj.solid = SOLID_TRIGGER;
	Ent (self->phys_obj).set (&qfields::solid, G->TRUE_);
	// self.phys_obj.touch = RemoveThud;
	Ent (self->phys_obj).set (&qfields::touch, G->RemoveThud);
	// setsize(self.phys_obj, self.mins, self.maxs);
	QBUILTIN(qb::setsize, self->phys_obj.bits (), self->mins, self->maxs);
	// self.phys_obj.dest2 = self.phys_obj.origin = self.origin;
	t0 = self->phys_obj.ofs ();
	v0 = self->origin;
	Ent (self->phys_obj).set (&qfields::origin, v0);
	Ent (t0).set (&qfields::dest2, v0);
	// self.phys_obj.watertype = 0;
	Ent (self->phys_obj).set (&qfields::watertype, 0.0f);
	// self.phys_obj.movedir = self.origin + real_frametime * self.velocity;
	Ent (self->phys_obj).set (&qfields::movedir, self->origin + (G->real_frametime * self->velocity));
	// self.phys_obj.dest1 = self.phys_obj.velocity = self.velocity;
	t0 = self->phys_obj.ofs ();
	v0 = self->velocity;
	QSETV3(self->phys_obj, fld::velocity_x, 435804, v0);
	Ent (t0).set (&qfields::dest1, v0);
	// self.phys_obj.velocity_z = self.phys_obj.velocity_z + sv_gravity * real_frametime;
	t1 = QI(E(self->phys_obj)->velocity.z + (G->sv_gravity * G->real_frametime));
	QSETF(self->phys_obj, fld::velocity_z, 435813, QF(t1));
	// self.phys_obj.flags = 0;
	Ent (self->phys_obj).set (&qfields::flags, 0.0f);
	// self.phys_obj.think = PostPhysics;
	Ent (self->phys_obj).set (&qfields::think, G->PostPhysics);
	// self.phys_obj.nextthink = time;
	Ent (self->phys_obj).set (&qfields::nextthink, G->time);
	// };
}

// frikbot/bot_phys.qc:640
void bot_find_physobj ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_find_physobj, 3);
	const Ent self = game::self ();
	// if(self.phys_obj == world)
	if (self->phys_obj == G->world)
	{
		// self.phys_obj = find(world,classname,"phys_obj");
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(64000, "phys_obj"));
		self.set (&qfields::phys_obj, Ent (I(OFS_RETURN)));
		// while (self.phys_obj.owner != self)
		for (;;)
		{
			frame.loop (4);
			if (!(E(self->phys_obj)->owner != G->self)) break;
			// self.phys_obj = find(self.phys_obj,classname,"phys_obj");
			QBUILTIN(qb::find, self->phys_obj.bits (), fld::classname, QSTR(64000, "phys_obj"));
			self.set (&qfields::phys_obj, Ent (I(OFS_RETURN)));
			// if(self.phys_obj == world)
			if (!(self->phys_obj == G->world)) continue;
			// error("No physics entity spawned!\nMake sure BotInit was called\n");
			QBUILTIN(qb::error, QSTR(64116, "No physics entity spawned!\nMake sure BotInit was called\n"));
		}
		// }
	}
	// };
}

// frikbot/bot_phys.qc:658
void PostPmoveWalk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PostPmoveWalk, 4);
	int t0;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// if(vlen(self.phys_obj.dest1) > 1)
	t0 = QI(qbi::vlen(E(E(G->self)->phys_obj)->dest1) > 1.0f);
	if (t0)
	{
		// frik_obstructed(self.phys_obj.dest1, FALSE);
		qc::frik_obstructed(E(E(G->self)->phys_obj)->dest1, G->cVR_OffHand);
	}
	// PlayerPostThink();
	qc::PlayerPostThink();
	// BotAI();
	qc::BotAI();
	// self.dmg_take = self.dmg_save = 0;
	game::self ().set (&qfields::dmg_save, 0.0f);
	game::self ().set (&qfields::dmg_take, 0.0f);
	// };
}

// frikbot/bot_phys.qc:672
void SV_PmoveWalk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_PmoveWalk, 1);
	const Ent self = game::self ();
	glm::vec3 obstr;
	// vector obstr = botmovewalk();
	obstr = QBUILTINV(qb::botmovewalk);
	// bot_find_physobj();
	qc::bot_find_physobj();
	// setmodel(self.phys_obj, string_null);
	QBUILTIN(qb::setmodel, self->phys_obj.bits (), G->string_null);
	// self.phys_obj.movetype = MOVETYPE_NONE;
	Ent (self->phys_obj).set (&qfields::movetype, 0.0f);
	// self.phys_obj.solid = SOLID_NOT;
	Ent (self->phys_obj).set (&qfields::solid, 0.0f);
	// self.phys_obj.touch = SUB_Null;
	Ent (self->phys_obj).set (&qfields::touch, G->SUB_Null);
	// self.phys_obj.velocity = '0 0 0';
	QSETV3(self->phys_obj, fld::velocity_x, 435884, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(self.phys_obj, self.origin);
	QBUILTIN(qb::setorigin, self->phys_obj.bits (), self->origin);
	// self.phys_obj.dest1 = obstr;
	Ent (self->phys_obj).set (&qfields::dest1, obstr);
	// self.phys_obj.think = PostPmoveWalk;
	Ent (self->phys_obj).set (&qfields::think, G->PostPmoveWalk);
	// self.phys_obj.nextthink = time;
	Ent (self->phys_obj).set (&qfields::nextthink, G->time);
	// };
}

// frikbot/bot_phys.qc:687
void SV_Physics_Toss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_Physics_Toss, 1);
	float t0;
	// if(!SV_RunThink())
	t0 = qc::SV_RunThink();
	if (!QI(t0))
	{
		// return;
		return;
	}
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity_x, 435907, glm::vec3(0.0f, 0.0f, 0.0f));
		// BotAI();
		qc::BotAI();
		// return;
		return;
	}
	// if(self.movetype != MOVETYPE_FLY)
	if (E(G->self)->movetype != G->AID_LAVA_NAILS_)
	{
		// SV_AddGravity(1);
		qc::SV_AddGravity(1.0f);
	}
	// self.angles = self.angles + real_frametime * self.avelocity;
	QSETV3(G->self, fld::angles_x, 435920, E(G->self)->angles + (G->real_frametime * E(G->self)->avelocity));
	// SV_FlyMove();
	qc::SV_FlyMove();
	// };
}

// frikbot/bot_phys.qc:703
void SV_Physics_Client ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SV_Physics_Client, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// PlayerPreThink();
	qc::PlayerPreThink();
	// if(self.movetype == MOVETYPE_NONE)
	if (E(G->self)->movetype == G->cVR_OffHand)
	{
		// if(!SV_RunThink())
		t0 = qc::SV_RunThink();
		if (!QI(t0))
		{
			// return;
			return;
		}
		// PlayerPostThink();
		qc::PlayerPostThink();
		// BotAI();
		qc::BotAI();
		// };
		return;
	}
	// else if((self.movetype == MOVETYPE_WALK) || (self.movetype == MOVETYPE_STEP))
	t0 = E(G->self)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (!QI(t0))
	{
		t1 = E(G->self)->movetype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// if(!SV_RunThink())
		t0 = qc::SV_RunThink();
		if (!QI(t0))
		{
			// return;
			return;
		}
		// if(bot_pmove && self.movetype == MOVETYPE_WALK)
		t0 = G->bot_pmove != 0.0f;
		if (QI(t0))
		{
			t0 = E(G->self)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		if (G->bot_pmove && t0)
		{
			// SV_PmoveWalk(); // QVR: through the moves players' walks run
			qc::SV_PmoveWalk();
			// return;
			return;
		}
		// if(!(SV_CheckWater()) && (!(self.flags & FL_WATERJUMP)))
		t0 = !qc::SV_CheckWater();
		if (QI(t0))
		{
			t1 = !(float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
		}
		if (t0 && t1)
		{
			// SV_AddGravity(1);
			qc::SV_AddGravity(1.0f);
		}
		// SV_FlyMove();
		qc::SV_FlyMove();
		// };
		return;
	}
	// else if((self.movetype == MOVETYPE_TOSS) || (self.movetype == MOVETYPE_BOUNCE))
	t0 = E(G->self)->movetype == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (!QI(t0))
	{
		t1 = E(G->self)->movetype == G->MOVETYPE_BOUNCE_;
	}
	if (t0 || t1)
	{
		// SV_Physics_Toss();
		qc::SV_Physics_Toss();
		// };
		return;
	}
	// else if(self.movetype == MOVETYPE_FLY)
	if (E(G->self)->movetype == G->AID_LAVA_NAILS_)
	{
		// if(!SV_RunThink())
		t0 = qc::SV_RunThink();
		if (!QI(t0))
		{
			// return;
			return;
		}
		// SV_FlyMove();
		qc::SV_FlyMove();
		// };
		return;
	}
	// else if(self.movetype == MOVETYPE_NOCLIP)
	if (E(G->self)->movetype == G->FL_CLIENT_)
	{
		// if(!SV_RunThink())
		t0 = qc::SV_RunThink();
		if (!QI(t0))
		{
			// return;
			return;
		}
		// self.origin = self.origin + real_frametime * self.velocity;
		game::self ().set (&qfields::origin, E(G->self)->origin + (G->real_frametime * E(G->self)->velocity));
		// PlayerPostThink();
		qc::PlayerPostThink();
		// BotAI();
		qc::BotAI();
		// };
		return;
	}
	// error ("SV_Physics_Client: Bad Movetype (BOT)");
	QBUILTIN(qb::error, QSTR(64117, "SV_Physics_Client: Bad Movetype (BOT)"));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void CL_KeyState ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::CL_KeyState (F(OFS_PARM0));
}
void CL_KeyMove ()
{
	float *const qg = qcvm->globals;
	qc::CL_KeyMove ();
	QCPP_DONEG();
}
void SV_UserFriction ()
{
	float *const qg = qcvm->globals;
	qc::SV_UserFriction ();
	QCPP_DONEG();
}
void SV_WaterJump ()
{
	float *const qg = qcvm->globals;
	qc::SV_WaterJump ();
	QCPP_DONEG();
}
void DropPunchAngle ()
{
	float *const qg = qcvm->globals;
	qc::DropPunchAngle ();
	QCPP_DONEG();
}
void SV_AirAccelerate ()
{
	float *const qg = qcvm->globals;
	qc::SV_AirAccelerate (QV(OFS_PARM0));
	QCPP_DONEG();
}
void SV_Accelerate ()
{
	float *const qg = qcvm->globals;
	qc::SV_Accelerate (QV(OFS_PARM0));
	QCPP_DONEG();
}
void SV_WaterMove ()
{
	float *const qg = qcvm->globals;
	qc::SV_WaterMove ();
	QCPP_DONEG();
}
void SV_AirMove ()
{
	float *const qg = qcvm->globals;
	qc::SV_AirMove ();
	QCPP_DONEG();
}
void SV_ClientThink ()
{
	float *const qg = qcvm->globals;
	qc::SV_ClientThink ();
	QCPP_DONEG();
}
void SV_RunThink ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::SV_RunThink ();
}
void SV_AddGravity ()
{
	float *const qg = qcvm->globals;
	qc::SV_AddGravity (F(OFS_PARM0));
	QCPP_DONEG();
}
void SV_CheckWater ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::SV_CheckWater ();
}
void RemoveThud ()
{
	float *const qg = qcvm->globals;
	qc::RemoveThud ();
	QCPP_DONEG();
}
void SV_CheckOnGround ()
{
	float *const qg = qcvm->globals;
	qc::SV_CheckOnGround ();
	QCPP_DONEG();
}
void botCheckForStep ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::botCheckForStep (QV(OFS_PARM0));
}
void BruteForceStep ()
{
	float *const qg = qcvm->globals;
	qc::BruteForceStep (QV(OFS_PARM0));
	QCPP_DONEG();
}
void PostPhysics ()
{
	float *const qg = qcvm->globals;
	qc::PostPhysics ();
	QCPP_DONEG();
}
void SV_FlyMove ()
{
	float *const qg = qcvm->globals;
	qc::SV_FlyMove ();
	QCPP_DONEG();
}
void bot_find_physobj ()
{
	float *const qg = qcvm->globals;
	qc::bot_find_physobj ();
	QCPP_DONEG();
}
void PostPmoveWalk ()
{
	float *const qg = qcvm->globals;
	qc::PostPmoveWalk ();
	QCPP_DONEG();
}
void SV_PmoveWalk ()
{
	float *const qg = qcvm->globals;
	qc::SV_PmoveWalk ();
	QCPP_DONEG();
}
void SV_Physics_Toss ()
{
	float *const qg = qcvm->globals;
	qc::SV_Physics_Toss ();
	QCPP_DONEG();
}
void SV_Physics_Client ()
{
	float *const qg = qcvm->globals;
	qc::SV_Physics_Client ();
	QCPP_DONEG();
}
} // namespace qct
