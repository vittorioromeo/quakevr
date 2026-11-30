// bot_phys.cpp -- the game code of QuakeC's frikbot/bot_phys.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "decls/base.h"
#include "game_globals.h"
#include "game_fields.h"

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
constexpr int oldkeys = 2964;
constexpr int v_angle_y = 71;
constexpr int v_angle_x = 70;
constexpr int mouse_emu = 3002;
constexpr int v_angle_z = 72;
constexpr int velocity_y = 17;
constexpr int velocity_x = 16;
constexpr int flags = 76;
constexpr int teleport_time = 80;
constexpr int punchangle = 25;
constexpr int angles_z = 21;
constexpr int angles_x = 19;
constexpr int angles_y = 20;
constexpr int fixangle = 69;
constexpr int nextthink = 46;
constexpr int velocity_z = 18;
constexpr int waterlevel = 83;
constexpr int watertype = 84;
constexpr int origin = 10;
constexpr int origin_z = 12;
constexpr int dest1_z = 507;
constexpr int dmg_save = 93;
constexpr int dmg_take = 92;
constexpr int classname = 28;
constexpr int phys_obj = 2988;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int touch = 42;
constexpr int dest2 = 508;
constexpr int movedir = 96;
constexpr int dest1 = 505;
constexpr int think = 44;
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
} // namespace

namespace qc
{

// frikbot/bot_phys.qc:58
float CL_KeyState (float key)
{
	QCPP_ENTERF(9577, 4);
	// return ((self.keys & key) > 0);
	return QRET((float)((int)E(G->self)->keys & (int)key) > 0.0f);
}

// frikbot/bot_phys.qc:63
void CL_KeyMove ()
{
	QCPP_ENTERF(9578, 5);
	float anglespeed, t0, t3;
	glm::vec3 view, v0;
	// vector view = '0 0 0';
	view = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(self.keys != self.oldkeys)
	if (E(G->self)->keys != E(G->self)->oldkeys)
	{
		// self.movevect = '0 0 0';
		QSETV3(G->self, fld::movevect, 434889, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.movevect_y = self.movevect_y + (350 * CL_KeyState(KEY_MOVERIGHT));
		t0 = E(G->self)->movevect.y;
		t3 = 350.0f * qc::CL_KeyState(G->FL_CLIENT_);
		t0 = t0 + t3;
		QSETF(G->self, fld::movevect_y, 434896, t0);
		// self.movevect_y = self.movevect_y - (350 * CL_KeyState(KEY_MOVELEFT));
		t0 = E(G->self)->movevect.y;
		t3 = 350.0f * qc::CL_KeyState(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t0 = t0 - t3;
		QSETF(G->self, fld::movevect_y, 434903, t0);
		// self.movevect_x = self.movevect_x + (200 * CL_KeyState(KEY_MOVEFORWARD));
		t0 = E(G->self)->movevect.x;
		t3 = 200.0f * qc::CL_KeyState(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		t0 = t0 + t3;
		QSETF(G->self, fld::movevect, 434910, t0);
		// self.movevect_x = self.movevect_x - (200 * CL_KeyState(KEY_MOVEBACK));
		t0 = E(G->self)->movevect.x;
		t3 = 200.0f * qc::CL_KeyState(G->FL_MONSTER_);
		t0 = t0 - t3;
		QSETF(G->self, fld::movevect, 434917, t0);
		// self.movevect_z = self.movevect_z + (200 * CL_KeyState(KEY_MOVEUP));
		t0 = E(G->self)->movevect.z;
		t3 = 200.0f * qc::CL_KeyState(G->TRUE_);
		t0 = t0 + t3;
		QSETF(G->self, fld::movevect_z, 434924, t0);
		// self.movevect_z = self.movevect_z - (200 * CL_KeyState(KEY_MOVEDOWN));
		t0 = E(G->self)->movevect.z;
		t3 = 200.0f * qc::CL_KeyState(G->VR_ATT_DAGGER_);
		t0 = t0 - t3;
		QSETF(G->self, fld::movevect_z, 434931, t0);
		// if(!(self.b_aiflags & AI_PRECISION))
		if (!QI((float)((int)E(G->self)->b_aiflags & (int)G->FL_MONSTER_)))
		{
			// self.movevect = self.movevect * 2;
			QSETV3(G->self, fld::movevect, 434938, E(G->self)->movevect * 2.0f);
		}
		// self.oldkeys = self.keys;
	}
	QSETF(G->self, fld::oldkeys, 434941, E(G->self)->keys);
	// if(self.b_skill != 2) // use mouse emulation
	if (E(G->self)->b_skill != 2.0f)
	{
		// anglespeed = 1.5 * real_frametime * bot_turn(self); // QVR: slower at skills 0 and 1 (bot_fight.qc bot_turn)
		t0 = 1.5f * G->real_frametime;
		anglespeed = t0 * qc::bot_turn(G->self);
		// self.v_angle_y = self.v_angle_y + anglespeed * CL_KeyState(KEY_LOOKLEFT) * 140;
		t0 = E(G->self)->v_angle.y;
		t3 = anglespeed * qc::CL_KeyState(G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t0 = t0 + (t3 * 140.0f);
		QSETF(G->self, fld::v_angle_y, 434956, t0);
		// self.v_angle_y = self.v_angle_y - anglespeed * CL_KeyState(KEY_LOOKRIGHT) * 140;
		t0 = E(G->self)->v_angle.y;
		t3 = anglespeed * qc::CL_KeyState(G->FL_ONGROUND_);
		t0 = t0 - (t3 * 140.0f);
		QSETF(G->self, fld::v_angle_y, 434964, t0);
		// self.v_angle_x = self.v_angle_x - anglespeed * CL_KeyState(KEY_LOOKUP) * 150;
		t0 = E(G->self)->v_angle.x;
		t3 = anglespeed * qc::CL_KeyState(G->QVR_VRBITS0_OFFHAND_RELOADING_);
		t0 = t0 - (t3 * 150.0f);
		QSETF(G->self, fld::v_angle_x, 434972, t0);
		// self.v_angle_x = self.v_angle_x + anglespeed * CL_KeyState(KEY_LOOKDOWN) * 150;
		t0 = E(G->self)->v_angle.x;
		t3 = anglespeed * qc::CL_KeyState(G->VR_HANDGUARD_MAIN_);
		t0 = t0 + (t3 * 150.0f);
		QSETF(G->self, fld::v_angle_x, 434980, t0);
		// else
		// view_x = angcomp(self.b_angle_x, self.v_angle_x);
	}
	else
	{
		view.x = qc::angcomp(E(G->self)->b_angle.x, E(G->self)->v_angle.x);
		// view_y = angcomp(self.b_angle_y, self.v_angle_y);
		view.y = qc::angcomp(E(G->self)->b_angle.y, E(G->self)->v_angle.y);
		// if(vlen(view) > 30)
		t0 = qbi::vlen(view) > 30.0f;
		if (QI(t0))
		{
			// self.mouse_emu = self.mouse_emu + (view * 30);
			QSETV3(G->self, fld::mouse_emu, 434998, E(G->self)->mouse_emu + (view * 30.0f));
			// if(vlen(self.mouse_emu) > 180)
			t0 = qbi::vlen(E(G->self)->mouse_emu) > 180.0f;
			if (QI(t0))
			{
				// self.mouse_emu = normalize(self.mouse_emu) * 180;
				v0 = qbi::normalize(E(G->self)->mouse_emu) * 180.0f;
				QSETV3(G->self, fld::mouse_emu, 435007, v0);
			}
			// else
			// self.mouse_emu = view * (1 / real_frametime);
		}
		else
		{
			v0 = view * (1.0f / G->real_frametime);
			QSETV3(G->self, fld::mouse_emu, 435012, v0);
			// self.v_angle = self.v_angle + self.mouse_emu * real_frametime;
		}
		QSETV3(G->self, fld::v_angle_x, 435018, E(G->self)->v_angle + (E(G->self)->mouse_emu * G->real_frametime));
		// if(self.v_angle_x > 80)
	}
	if (E(G->self)->v_angle.x > 80.0f)
	{
		// self.v_angle_x = 80;
		QSETF(G->self, fld::v_angle_x, 435023, 80.0f);
		// else if(self.v_angle_x < -70)
	}
	else if (E(G->self)->v_angle.x < -70.0f)
	{
		// self.v_angle_x = -70;
		QSETF(G->self, fld::v_angle_x, 435029, -70.0f);
	}
	// if(self.v_angle_z > 50)
	if (E(G->self)->v_angle.z > 50.0f)
	{
		// self.v_angle_z = 50;
		QSETF(G->self, fld::v_angle_z, 435034, 50.0f);
		// else if(self.v_angle_z < -50)
	}
	else if (E(G->self)->v_angle.z < -50.0f)
	{
		// self.v_angle_z = -50;
		QSETF(G->self, fld::v_angle_z, 435040, -50.0f);
	}
	// self.v_angle_y = anglemod(self.v_angle_y);
	QBUILTIN(qb::anglemod, E(G->self)->v_angle.y);
	QSETF(G->self, fld::v_angle_y, 435044, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:137
void SV_UserFriction ()
{
	QCPP_ENTERF(9579, 4);
	float sped, friction, newspeed;
	glm::vec3 vel, start, stop;
	// vel = self.velocity;
	vel = E(G->self)->velocity;
	// vel_z =0;
	vel.z = 0.0f;
	// sped = vlen(vel);
	sped = qbi::vlen(vel);
	// vel = self.velocity;
	vel = E(G->self)->velocity;
	// if(!sped)
	if (!QI(sped))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// start_x = stop_x = self.origin_x + vel_x / (sped * 16);
	stop.x = E(G->self)->origin.x + (vel.x / (sped * 16.0f));
	start.x = stop.x;
	// start_y = stop_y = self.origin_y + vel_y / (sped * 16);
	stop.y = E(G->self)->origin.y + (vel.y / (sped * 16.0f));
	start.y = stop.y;
	// start_z = self.origin_z + self.mins_z;
	start.z = E(G->self)->origin.z + E(G->self)->mins.z;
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
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:175
void SV_WaterJump ()
{
	QCPP_ENTERF(9580, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if(time > self.teleport_time || !self.waterlevel)
	t0 = G->time > E(G->self)->teleport_time;
	if (!QI(t0))
	{
		t1 = !E(G->self)->waterlevel;
	}
	if (t0 || t1)
	{
		// self.flags = self.flags - (self.flags & FL_WATERJUMP);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
		QSETF(G->self, fld::flags, 435110, t0);
		// self.teleport_time = 0;
		QSETF(G->self, fld::teleport_time, 435112, 0.0f);
	}
	// self.velocity_x = self.movedir_x;
	QSETF(G->self, fld::velocity_x, 435115, E(G->self)->movedir.x);
	// self.velocity_y = self.movedir_y;
	QSETF(G->self, fld::velocity_y, 435118, E(G->self)->movedir.y);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:186
void DropPunchAngle ()
{
	QCPP_ENTERF(9581, 2);
	float len;
	// len = vlen(self.punchangle);
	len = qbi::vlen(E(G->self)->punchangle);
	// self.punchangle = normalize(self.punchangle);
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->punchangle));
	QSETV3(G->self, fld::punchangle, 435126, QV(OFS_RETURN));
	// len = len - 10 * real_frametime;
	len = len - (10.0f * G->real_frametime);
	// if(len < 0)
	if (len < 0.0f)
	{
		// len = 0;
		len = 0.0f;
	}
	// self.punchangle = self.punchangle * len;
	QSETV3(G->self, fld::punchangle, 435135, E(G->self)->punchangle * len);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:198
void SV_AirAccelerate (glm::vec3 wishvel)
{
	QCPP_ENTERF(9582, 2);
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
	currentspeed = qdot(E(G->self)->velocity, wishvel);
	// addspeed = wishspd - currentspeed;
	addspeed = wishspd - currentspeed;
	// if(addspeed <= 0)
	if (addspeed <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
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
	QSETV3(G->self, fld::velocity_x, 435162, E(G->self)->velocity + (accelspeed * wishvel));
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:217
void SV_Accelerate (glm::vec3 wishvel)
{
	QCPP_ENTERF(9583, 2);
	float addspeed, wishspd, accelspeed, currentspeed;
	// wishspd = vlen(wishvel);
	wishspd = qbi::vlen(wishvel);
	// wishvel = normalize(wishvel);
	wishvel = qbi::normalize(wishvel);
	// currentspeed = self.velocity * wishvel;
	currentspeed = qdot(E(G->self)->velocity, wishvel);
	// addspeed = wishspd - currentspeed;
	addspeed = wishspd - currentspeed;
	// if(addspeed <= 0)
	if (addspeed <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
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
	QSETV3(G->self, fld::velocity_x, 435185, E(G->self)->velocity + (accelspeed * wishvel));
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:234
void SV_WaterMove ()
{
	QCPP_ENTERF(9584, 3);
	float max_speed, wishspeed, addspeed, cspeed, newspeed;
	glm::vec3 wishvel, v0;
	// max_speed = sv_maxspeed * 1.0;
	max_speed = G->sv_maxspeed;
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// wishvel = v_right * self.movevect_y + v_forward * self.movevect_x;
	v0 = G->v_right * E(G->self)->movevect.y;
	wishvel = v0 + (G->v_forward * E(G->self)->movevect.x);
	// if(self.movevect == '0 0 0')
	if (qveq(E(G->self)->movevect, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// wishvel_z = wishvel_z - 60;
		wishvel.z = wishvel.z - 60.0f;
		// else
		// wishvel_z = wishvel_z + self.movevect_z;
	}
	else
	{
		wishvel.z = wishvel.z + E(G->self)->movevect.z;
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
	cspeed = qbi::vlen(E(G->self)->velocity);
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
		v0 = E(G->self)->velocity * (newspeed / cspeed);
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
		QCPP_LEAVE(); return;
	}
	// addspeed = wishspeed - newspeed;
	addspeed = wishspeed - newspeed;
	// if(addspeed <= 0)
	if (addspeed <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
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
	QSETV3(G->self, fld::velocity_x, 435247, E(G->self)->velocity + (cspeed * wishvel));
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:280
void SV_AirMove ()
{
	QCPP_ENTERF(9585, 6);
	float max_speed, t3;
	glm::vec3 wishvel, vangle, v0;
	// max_speed = sv_maxspeed * 1.0;
	max_speed = G->sv_maxspeed;
	// vangle = self.v_angle;
	vangle = E(G->self)->v_angle;
	// vangle_x = vangle_z = 0;
	vangle.z = 0.0f;
	vangle.x = 0.0f;
	// makevectors(vangle);
	QBUILTIN(qb::makevectors, vangle);
	// if(time < self.teleport_time && (self.movevect_x < 0))
	if (G->time < E(G->self)->teleport_time && E(G->self)->movevect.x < 0.0f)
	{
		// self.movevect_x = 0;
		QSETF(G->self, fld::movevect, 435263, 0.0f);
	}
	// wishvel = v_right * self.movevect_y + v_forward * self.movevect_x;
	v0 = G->v_right * E(G->self)->movevect.y;
	wishvel = v0 + (G->v_forward * E(G->self)->movevect.x);
	// if(self.movetype != MOVETYPE_WALK)
	if (E(G->self)->movetype != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// wishvel_z = self.movevect_z;
		wishvel.z = E(G->self)->movevect.z;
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
	if (E(G->self)->movetype == G->FL_CLIENT_)
	{
		// self.velocity = wishvel;
		QSETV3(G->self, fld::velocity_x, 435286, wishvel);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.flags & FL_ONGROUND)
	if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// SV_UserFriction();
		qc::SV_UserFriction();
		// SV_Accelerate(wishvel);
		qc::SV_Accelerate(wishvel);
		// };
		QCPP_LEAVE(); return;
	}
	// SV_AirAccelerate (wishvel);
	qc::SV_AirAccelerate(wishvel);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:312
void SV_ClientThink ()
{
	QCPP_ENTERF(9586, 3);
	float t2;
	int t3;
	glm::vec3 vangle;
	// if(self.movetype == MOVETYPE_NONE)
	if (E(G->self)->movetype == G->cVR_OffHand)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// DropPunchAngle();
	qc::DropPunchAngle();
	// if(self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.v_angle_z = 0; // V_CalcRoll removed, sucks
	QSETF(G->self, fld::v_angle_z, 435309, 0.0f);
	// self.angles_z = self.v_angle_z * 4;
	t3 = QCPP_ADDRESS(G->self, fld::angles_z, 435313);
	QCPP_STOREP(t3, QI(E(G->self)->v_angle.z * 4.0f));
	// vangle = self.v_angle + self.punchangle;
	vangle = E(G->self)->v_angle + E(G->self)->punchangle;
	// if(!self.fixangle)
	if (!QI(E(G->self)->fixangle))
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
		QSETV3(G->self, fld::v_angle_x, 435327, E(G->self)->angles);
		// self.fixangle = 0;
		QSETF(G->self, fld::fixangle, 435329, 0.0f);
		// if(bot_pmove)
	}
	if (G->bot_pmove != 0.0f)
	{
		// return; // QVR: its walk is its move's (botmovewalk), as a player's (sv_user.c VR_PredictThink)
		QCPP_LEAVE(); return;
	}
	// if(self.flags & FL_WATERJUMP)
	if ((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// SV_WaterJump();
		qc::SV_WaterJump();
		// return;
		QCPP_LEAVE(); return;
	}
	// if((self.waterlevel >= 2) && (self.movetype != MOVETYPE_NOCLIP))
	t2 = E(G->self)->waterlevel >= 2.0f;
	if (QI(t2))
	{
		t3 = QI(E(G->self)->movetype != G->FL_CLIENT_);
	}
	if (t2 && QF(t3))
	{
		// SV_WaterMove();
		qc::SV_WaterMove();
		// return;
		QCPP_LEAVE(); return;
	}
	// SV_AirMove();
	qc::SV_AirMove();
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:358
float SV_RunThink ()
{
	QCPP_ENTERF(9587, 4);
	float thinktime, bkuptime;
	// thinktime = self.nextthink;
	thinktime = E(G->self)->nextthink;
	// bkuptime = time;
	bkuptime = G->time;
	// if(thinktime <= 0 || thinktime > (time + real_frametime))
	if (thinktime <= 0.0f || thinktime > (G->time + G->real_frametime))
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(thinktime < time)
	if (thinktime < G->time)
	{
		// thinktime = time;
		thinktime = G->time;
	}
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 435363, 0.0f);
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
	return QRET(G->TRUE_);
}

// frikbot/bot_phys.qc:376
void SV_AddGravity (float scale)
{
	QCPP_ENTERF(9588, 7);
	float t0;
	// self.velocity_z = self.velocity_z - (scale * sv_gravity * real_frametime);
	t0 = E(G->self)->velocity.z - ((scale * G->sv_gravity) * G->real_frametime);
	QSETF(G->self, fld::velocity_z, 435377, t0);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:381
float SV_CheckWater ()
{
	QCPP_ENTERF(9589, 12);
	float cont;
	glm::vec3 point;
	// point_x = self.origin_x;
	point.x = E(G->self)->origin.x;
	// point_y = self.origin_y;
	point.y = E(G->self)->origin.y;
	// self.waterlevel = 0;
	QSETF(G->self, fld::waterlevel, 435382, 0.0f);
	// self.watertype = CONTENT_EMPTY;
	QSETF(G->self, fld::watertype, 435384, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// point_z = self.origin_z + self.mins_z + 1;
	point.z = (E(G->self)->origin.z + E(G->self)->mins.z) + 1.0f;
	// cont = pointcontents(point);
	cont = QBUILTINF(qb::pointcontents, point);
	// if(cont <= CONTENT_WATER)
	if (cont <= G->CONTENT_WATER_)
	{
		// self.watertype = cont;
		QSETF(G->self, fld::watertype, 435395, cont);
		// self.waterlevel = 1;
		QSETF(G->self, fld::waterlevel, 435397, 1.0f);
		// point_z = self.origin_z + (self.mins_z + self.maxs_z) * 0.5;
		point.z = E(G->self)->origin.z + ((E(G->self)->mins.z + E(G->self)->maxs.z) * 0.5f);
		// cont = pointcontents(point);
		cont = QBUILTINF(qb::pointcontents, point);
		// if(cont <= CONTENT_WATER)
		if (cont <= G->CONTENT_WATER_)
		{
			// self.waterlevel = 2;
			QSETF(G->self, fld::waterlevel, 435410, 2.0f);
			// point_z = self.origin_z + self.view_ofs_z;
			point.z = E(G->self)->origin.z + E(G->self)->view_ofs.z;
			// cont = pointcontents(point);
			cont = QBUILTINF(qb::pointcontents, point);
			// if(cont <= CONTENT_WATER)
			if (cont <= G->CONTENT_WATER_)
			{
				// self.waterlevel = 3;
				QSETF(G->self, fld::waterlevel, 435420, 3.0f);
			}
			// return (self.waterlevel > 1);
		}
	}
	return QRET(E(G->self)->waterlevel > 1.0f);
}

// frikbot/bot_phys.qc:410
void RemoveThud ()
{
	QCPP_ENTERF(9590, 2);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int oself;
	// if(other == world)
	if (G->other == G->world)
	{
		// if(self.flags & FL_ONGROUND)
		if (!((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)) goto s435466;
		// self.flags = self.flags - FL_ONGROUND;
		QSETF(G->self, fld::flags, 435433, E(G->self)->flags - G->FL_ONGROUND_);
		// };
		QCPP_LEAVE(); return;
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
		QSETF(G->self, fld::flags, 435445, E(G->self)->flags - G->FL_ONGROUND_);
	}
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.owner.solid == SOLID_NOT)
	if (E(E(G->self)->owner)->solid == G->cVR_OffHand)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// oself = other;
	oself = G->other;
	// other = self.owner;
	G->other = E(G->self)->owner;
	// self = oself;
	G->self = oself;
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
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:441
void SV_CheckOnGround ()
{
	QCPP_ENTERF(9591, 10);
	float currentflags, t4;
	int t5;
	glm::vec3 org, v;
	// org = self.origin;
	org = E(G->self)->origin;
	// currentflags = self.flags;
	currentflags = E(G->self)->flags;
	// self.flags = self.flags | FL_ONGROUND | FL_PARTIALGROUND;
	QSETF(G->self, fld::flags, 435472, (float)((int)(float)((int)E(G->self)->flags | (int)G->FL_ONGROUND_) | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	// walkmove(0,0); // perform C touch function
	QBUILTIN(qb::walkmove, 0.0f, 0.0f);
	// self.flags = currentflags | FL_ONGROUND;
	t5 = QCPP_ADDRESS(G->self, fld::flags, 435478);
	QCPP_STOREP(t5, QI((float)((int)currentflags | (int)G->FL_ONGROUND_)));
	// if((org_x != self.origin_x) || (org_y != self.origin_y))
	t4 = org.x != E(G->self)->origin.x;
	if (!QI(t4))
	{
		t5 = QI(org.y != E(G->self)->origin.y);
	}
	if (t4 || QF(t5))
	{
		// org = self.origin;
		org = E(G->self)->origin;
		// else
		// self.origin = org;
	}
	else
	{
		QSETV3(G->self, fld::origin, 435489, org);
		// v = org;
	}
	v = org;
	// v_z = self.maxs_z + org_z + 1;
	v.z = (E(G->self)->maxs.z + org.z) + 1.0f;
	// traceline (org, v, TRUE, self);
	QBUILTIN(qb::traceline, org, v, G->TRUE_, G->self);
	// if((self.waterlevel == 3) && (self.movetype == MOVETYPE_WALK))
	t4 = E(G->self)->waterlevel == 3.0f;
	if (QI(t4))
	{
		t5 = QI(E(G->self)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	if (t4 && QF(t5))
	{
		// self.flags = self.flags - FL_ONGROUND;
		QSETF(G->self, fld::flags, 435509, E(G->self)->flags - G->FL_ONGROUND_);
		// else if((trace_plane_normal_z <= 0.7) && (trace_fraction != 1))
	}
	else if ((G->trace_plane_normal.z <= 0.699999988f) && (G->trace_fraction != 1.0f))
	{
		// self.flags = self.flags - FL_ONGROUND;
		QSETF(G->self, fld::flags, 435518, E(G->self)->flags - G->FL_ONGROUND_);
		// else if(!droptofloor())    //~ hip_fbx bugfix
	}
	else
	{
		t4 = QBUILTINF(qb::droptofloor);
		if (!QI(t4))
		{
			// self.flags = self.flags - FL_ONGROUND;
			QSETF(G->self, fld::flags, 435526, E(G->self)->flags - G->FL_ONGROUND_);
			// else if(org_z - self.origin_z < 2)
		}
		else if ((org.z - E(G->self)->origin.z) < 2.0f)
		{
			// self.flags = self.flags | FL_ONGROUND;
			QSETF(G->self, fld::flags, 435535, (float)((int)E(G->self)->flags | (int)G->FL_ONGROUND_));
			// else
			// self.flags = self.flags - FL_ONGROUND;
		}
		else
		{
			QSETF(G->self, fld::flags, 435540, E(G->self)->flags - G->FL_ONGROUND_);
			// setorigin(self, org);
		}
	}
	QBUILTIN(qb::setorigin, G->self, org);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:472
float botCheckForStep (glm::vec3 dir)
{
	QCPP_ENTERF(9592, 6);
	float currentflags, yaw, stepdistance, movedistance;
	int t2;
	glm::vec3 currentorigin, v;
	// currentorigin = self.origin;
	currentorigin = E(G->self)->origin;
	// currentflags = self.flags;
	currentflags = E(G->self)->flags;
	// self.flags = FL_ONGROUND | FL_PARTIALGROUND;
	QSETF(G->self, fld::flags, 435548, 1536.0f);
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
			stepdistance = E(G->self)->origin.z - currentorigin.z;
			// v = self.origin - currentorigin;
			v = E(G->self)->origin - currentorigin;
			// v_z = 0;
			v.z = 0.0f;
			// movedistance = vlen(v);
			movedistance = qbi::vlen(v);
			// if((stepdistance > 0 && stepdistance <= 16) && movedistance != 0)
			t2 = QI((stepdistance > 0.0f) && (stepdistance <= 16.0f));
			if (QF(t2) && (movedistance != 0.0f))
			{
				// self.flags = currentflags | FL_PARTIALGROUND;
				QSETF(G->self, fld::flags, 435580, (float)((int)currentflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
				// return 1;
				return QRET(1.0f);
			}
			// self.flags = currentflags;
		}
	}
	QSETF(G->self, fld::flags, 435583, currentflags);
	// v = currentorigin;
	v = currentorigin;
	// v_z = self.origin_z;
	v.z = E(G->self)->origin.z;
	// if(vlen(v - self.origin) <= 4)
	t2 = QI(qbi::vlen(v - E(G->self)->origin) <= 4.0f);
	if (t2)
	{
		// setorigin(self, currentorigin);
		QBUILTIN(qb::setorigin, G->self, currentorigin);
	}
	// return 0;
	return QRET(0.0f);
}

// frikbot/bot_phys.qc:507
void BruteForceStep (glm::vec3 dir)
{
	QCPP_ENTERF(9593, 5);
	float t2 = F(86474); // (read before written on a path: the VM's slot)
	float currentflags, len, i, t0;
	glm::vec3 currentorigin;
	// float i = 0;
	i = 0.0f;
	// currentorigin = self.origin;
	currentorigin = E(G->self)->origin;
	// currentflags = self.flags;
	currentflags = E(G->self)->flags;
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
		QCPP_LOOP(2);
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
	QSETF(G->self, fld::flags, 435624, currentflags);
	// if(i >=18)
	if (i >= 18.0f)
	{
		// setorigin(self, currentorigin);
		QBUILTIN(qb::setorigin, G->self, currentorigin);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:533
void PostPhysics ()
{
	QCPP_ENTERF(9594, 15);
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
						QSETF(G->self, fld::flags, 435688, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
						// if(walkmove(back, dst))
						t3 = QI(QBUILTINF(qb::walkmove, back, dst) != 0.0f);
						if (t3)
						{
							// self.flags = cflags;
							QSETF(G->self, fld::flags, 435695, cflags);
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
							QSETF(G->self, fld::flags, 435716, cflags);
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
	QSETF(G->self, fld::dmg_save, 435738, 0.0f);
	QSETF(G->self, fld::dmg_take, 435740, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:605
void SV_FlyMove ()
{
	QCPP_ENTERF(9595, 3);
	int t0, t1;
	glm::vec3 v0;
	// if(self.phys_obj == world)
	if (E(G->self)->phys_obj == G->world)
	{
		// self.phys_obj = find(world,classname,"phys_obj");
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(64000, "phys_obj"));
		QSETI(G->self, fld::phys_obj, 435750, I(OFS_RETURN));
		// while (self.phys_obj.owner != self)
		for (;;)
		{
			QCPP_LOOP(4);
			if (!(E(E(G->self)->phys_obj)->owner != G->self)) break;
			// self.phys_obj = find(self.phys_obj,classname,"phys_obj");
			QBUILTIN(qb::find, QF(E(G->self)->phys_obj), fld::classname, QSTR(64000, "phys_obj"));
			QSETI(G->self, fld::phys_obj, 435760, I(OFS_RETURN));
			// if(self.phys_obj == world)
			if (!(E(G->self)->phys_obj == G->world)) continue;
			// error("No physics entity spawned!\nMake sure BotInit was called\n");
			QBUILTIN(qb::error, QSTR(64116, "No physics entity spawned!\nMake sure BotInit was called\n"));
		}
		// }
	}
	// setmodel(self.phys_obj, string_null);
	QBUILTIN(qb::setmodel, QF(E(G->self)->phys_obj), G->string_null);
	// self.phys_obj.movetype = MOVETYPE_STEP;
	QSETF(E(G->self)->phys_obj, fld::movetype, 435772, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.phys_obj.solid = SOLID_TRIGGER;
	QSETF(E(G->self)->phys_obj, fld::solid, 435775, G->TRUE_);
	// self.phys_obj.touch = RemoveThud;
	QSETI(E(G->self)->phys_obj, fld::touch, 435778, G->RemoveThud);
	// setsize(self.phys_obj, self.mins, self.maxs);
	QBUILTIN(qb::setsize, QF(E(G->self)->phys_obj), E(G->self)->mins, E(G->self)->maxs);
	// self.phys_obj.dest2 = self.phys_obj.origin = self.origin;
	t0 = E(G->self)->phys_obj;
	v0 = E(G->self)->origin;
	QSETV3(E(G->self)->phys_obj, fld::origin, 435787, v0);
	QSETV3(t0, fld::dest2, 435789, v0);
	// self.phys_obj.watertype = 0;
	QSETF(E(G->self)->phys_obj, fld::watertype, 435792, 0.0f);
	// self.phys_obj.movedir = self.origin + real_frametime * self.velocity;
	QSETV3(E(G->self)->phys_obj, fld::movedir, 435799, E(G->self)->origin + (G->real_frametime * E(G->self)->velocity));
	// self.phys_obj.dest1 = self.phys_obj.velocity = self.velocity;
	t0 = E(G->self)->phys_obj;
	v0 = E(G->self)->velocity;
	QSETV3(E(G->self)->phys_obj, fld::velocity_x, 435804, v0);
	QSETV3(t0, fld::dest1, 435806, v0);
	// self.phys_obj.velocity_z = self.phys_obj.velocity_z + sv_gravity * real_frametime;
	t1 = QI(E(E(G->self)->phys_obj)->velocity.z + (G->sv_gravity * G->real_frametime));
	QSETF(E(G->self)->phys_obj, fld::velocity_z, 435813, QF(t1));
	// self.phys_obj.flags = 0;
	QSETF(E(G->self)->phys_obj, fld::flags, 435816, 0.0f);
	// self.phys_obj.think = PostPhysics;
	QSETI(E(G->self)->phys_obj, fld::think, 435819, G->PostPhysics);
	// self.phys_obj.nextthink = time;
	QSETF(E(G->self)->phys_obj, fld::nextthink, 435822, G->time);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:640
void bot_find_physobj ()
{
	QCPP_ENTERF(9596, 3);
	// if(self.phys_obj == world)
	if (E(G->self)->phys_obj == G->world)
	{
		// self.phys_obj = find(world,classname,"phys_obj");
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(64000, "phys_obj"));
		QSETI(G->self, fld::phys_obj, 435832, I(OFS_RETURN));
		// while (self.phys_obj.owner != self)
		for (;;)
		{
			QCPP_LOOP(4);
			if (!(E(E(G->self)->phys_obj)->owner != G->self)) break;
			// self.phys_obj = find(self.phys_obj,classname,"phys_obj");
			QBUILTIN(qb::find, QF(E(G->self)->phys_obj), fld::classname, QSTR(64000, "phys_obj"));
			QSETI(G->self, fld::phys_obj, 435842, I(OFS_RETURN));
			// if(self.phys_obj == world)
			if (!(E(G->self)->phys_obj == G->world)) continue;
			// error("No physics entity spawned!\nMake sure BotInit was called\n");
			QBUILTIN(qb::error, QSTR(64116, "No physics entity spawned!\nMake sure BotInit was called\n"));
		}
		// }
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:658
void PostPmoveWalk ()
{
	QCPP_ENTERF(9597, 4);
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
	QSETF(G->self, fld::dmg_save, 435863, 0.0f);
	QSETF(G->self, fld::dmg_take, 435865, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:672
void SV_PmoveWalk ()
{
	QCPP_ENTERF(9598, 1);
	glm::vec3 obstr;
	// vector obstr = botmovewalk();
	obstr = QBUILTINV(qb::botmovewalk);
	// bot_find_physobj();
	qc::bot_find_physobj();
	// setmodel(self.phys_obj, string_null);
	QBUILTIN(qb::setmodel, QF(E(G->self)->phys_obj), G->string_null);
	// self.phys_obj.movetype = MOVETYPE_NONE;
	QSETF(E(G->self)->phys_obj, fld::movetype, 435875, 0.0f);
	// self.phys_obj.solid = SOLID_NOT;
	QSETF(E(G->self)->phys_obj, fld::solid, 435878, 0.0f);
	// self.phys_obj.touch = SUB_Null;
	QSETI(E(G->self)->phys_obj, fld::touch, 435881, G->SUB_Null);
	// self.phys_obj.velocity = '0 0 0';
	QSETV3(E(G->self)->phys_obj, fld::velocity_x, 435884, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(self.phys_obj, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->phys_obj), E(G->self)->origin);
	// self.phys_obj.dest1 = obstr;
	QSETV3(E(G->self)->phys_obj, fld::dest1, 435890, obstr);
	// self.phys_obj.think = PostPmoveWalk;
	QSETI(E(G->self)->phys_obj, fld::think, 435893, G->PostPmoveWalk);
	// self.phys_obj.nextthink = time;
	QSETF(E(G->self)->phys_obj, fld::nextthink, 435896, G->time);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:687
void SV_Physics_Toss ()
{
	QCPP_ENTERF(9599, 1);
	float t0;
	// if(!SV_RunThink())
	t0 = qc::SV_RunThink();
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity_x, 435907, glm::vec3(0.0f, 0.0f, 0.0f));
		// BotAI();
		qc::BotAI();
		// return;
		QCPP_LEAVE(); return;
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
	QCPP_LEAVE(); return;
}

// frikbot/bot_phys.qc:703
void SV_Physics_Client ()
{
	QCPP_ENTERF(9600, 1);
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
			QCPP_LEAVE(); return;
		}
		// PlayerPostThink();
		qc::PlayerPostThink();
		// BotAI();
		qc::BotAI();
		// };
		QCPP_LEAVE(); return;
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
			QCPP_LEAVE(); return;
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
			QCPP_LEAVE(); return;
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
		QCPP_LEAVE(); return;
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
		QCPP_LEAVE(); return;
	}
	// else if(self.movetype == MOVETYPE_FLY)
	if (E(G->self)->movetype == G->AID_LAVA_NAILS_)
	{
		// if(!SV_RunThink())
		t0 = qc::SV_RunThink();
		if (!QI(t0))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// SV_FlyMove();
		qc::SV_FlyMove();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.movetype == MOVETYPE_NOCLIP)
	if (E(G->self)->movetype == G->FL_CLIENT_)
	{
		// if(!SV_RunThink())
		t0 = qc::SV_RunThink();
		if (!QI(t0))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// self.origin = self.origin + real_frametime * self.velocity;
		QSETV3(G->self, fld::origin, 435995, E(G->self)->origin + (G->real_frametime * E(G->self)->velocity));
		// PlayerPostThink();
		qc::PlayerPostThink();
		// BotAI();
		qc::BotAI();
		// };
		QCPP_LEAVE(); return;
	}
	// error ("SV_Physics_Client: Bad Movetype (BOT)");
	QBUILTIN(qb::error, QSTR(64117, "SV_Physics_Client: Bad Movetype (BOT)"));
	// };
	QCPP_LEAVE(); return;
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
