// hip_mon_arma.cpp -- the game code of QuakeC's hip_mon_arma.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int effects = 32;
constexpr int punchangle_x = 25;
constexpr int owner = 95;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int classname = 28;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int touch = 42;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int fixangle = 69;
constexpr int frame = 30;
constexpr int angles_y = 20;
constexpr int ideal_yaw = 85;
constexpr int cnt = 519;
constexpr int super_time = 485;
constexpr int enemy = 75;
constexpr int lefty = 471;
constexpr int count = 527;
constexpr int takedamage = 59;
constexpr int flags = 76;
constexpr int gorging = 2746;
constexpr int wait = 511;
constexpr int pain_finished = 476;
constexpr int state = 529;
constexpr int attack_state = 473;
constexpr int origin = 10;
constexpr int trigger_field = 513;
constexpr int vr_hit_extra = 564;
constexpr int yaw_speed = 86;
constexpr int health = 48;
constexpr int worldtype = 458;
constexpr int endtime = 2779;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_die = 468;
constexpr int th_missile = 465;
constexpr int th_melee = 466;
constexpr int th_pain = 467;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int vectoyaw = 12;
constexpr int ChangeYaw = 43;
constexpr int checkclient = 16;
constexpr int walkmove = 29;
constexpr int findradius = 20;
constexpr int traceline = 15;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// hip_mon_arma.qc:47
void armagon_launch_missile (float ofs, float turn)
{
	QCPP_ENTERF(6570, 5);
	float dist, t1;
	int missile;
	glm::vec3 src, vec, targ, ang, v0;
	// ang = self.angles;
	ang = E(G->self)->angles;
	// ang_y = ang_y + self.fixangle;
	ang.y = ang.y + E(G->self)->fixangle;
	// if(turn==1)
	if (turn == 1.0f)
	{
		// ang_y = ang_y + 165;
		ang.y = ang.y + 165.0f;
		// else if(turn==2)
	}
	else if (turn == 2.0f)
	{
		// ang_y = ang_y - 165;
		ang.y = ang.y - 165.0f;
	}
	// makevectors(ang);
	QBUILTIN(qb::makevectors, ang);
	// src = self.origin + '0 0 66' + v_right*ofs + v_forward*84;
	v0 = (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 66.0f)) + (G->v_right * ofs);
	src = v0 + (G->v_forward * 84.0f);
	// if(!VR_AI_ShotReady(src)) { return; }
	t1 = qc::VR_AI_ShotReady(src);
	if (!QI(t1))
	{
		QCPP_LEAVE(); return;
	}
	// targ = VR_AI_Origin(self.enemy) + self.enemy.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	targ = QV(OFS_RETURN) + E(E(G->self)->enemy)->view_ofs;
	// if(skill!=0)
	if (G->skill != 0.0f)
	{
		// dist = vlen(targ-src);
		dist = qbi::vlen(targ - src);
		// targ = targ + (VR_AI_Vector(self.enemy.velocity) * (dist/1000));
		QSETV(OFS_RETURN, qc::VR_AI_Vector(E(E(G->self)->enemy)->velocity));
		targ = targ + (QV(OFS_RETURN) * (dist / 1000.0f));
	}
	// vec = (targ - src);
	vec = targ - src;
	// vec = normalize(vec);
	vec = qbi::normalize(vec);
	// dist = vec*v_forward;
	dist = qdot(vec, G->v_forward);
	// if(dist<self.worldtype)
	if (dist < E(G->self)->worldtype)
	{
		// vec=v_forward;
		vec = G->v_forward;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 368975, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self, CHAN_WEAPON, "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56730, "weapons/sgun1.wav"), 1.0f, G->TRUE_);
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 368983, -2.0f);
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	QSETI(missile, fld::owner, 368987, G->self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag(missile);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	QSETF(missile, fld::movetype, 368991, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	QSETF(missile, fld::solid, 368993, G->VR_ATT_DAGGER_);
	// missile.classname = "missile";
	QSETI(missile, fld::classname, 368995, QSTR(55208, "missile"));
	// missile.velocity = vec * 1000;
	QSETV3(missile, fld::velocity, 368998, vec * 1000.0f);
	// missile.angles = vectoangles(vec);
	QBUILTIN(qb::vectoangles, vec);
	QSETV3(missile, fld::angles, 369002, QV(OFS_RETURN));
	// missile.touch = T_MissileTouch;
	QSETI(missile, fld::touch, 369004, G->T_MissileTouch);
	// missile.nextthink = time + 5;
	QSETF(missile, fld::nextthink, 369007, G->time + 5.0f);
	// missile.think = SUB_Remove;
	QSETI(missile, fld::think, 369009, G->SUB_Remove);
	// setmodel(missile, "progs/missile.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(56732, "progs/missile.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, src);
	QBUILTIN(qb::setorigin, missile, src);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:105
void armagon_launch_laser (float ofs)
{
	QCPP_ENTERF(6571, 5);
	float dist, t1;
	glm::vec3 src, vec, targ, ang, v0;
	// ang = self.angles;
	ang = E(G->self)->angles;
	// ang_y = ang_y + self.fixangle;
	ang.y = ang.y + E(G->self)->fixangle;
	// makevectors(ang);
	QBUILTIN(qb::makevectors, ang);
	// src = self.origin + '0 0 66' + v_right*ofs + v_forward*84;
	v0 = (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 66.0f)) + (G->v_right * ofs);
	src = v0 + (G->v_forward * 84.0f);
	// if(!VR_AI_ShotReady(src)) { return; }
	t1 = qc::VR_AI_ShotReady(src);
	if (!QI(t1))
	{
		QCPP_LEAVE(); return;
	}
	// targ = VR_AI_Origin(self.enemy) + self.enemy.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	targ = QV(OFS_RETURN) + E(E(G->self)->enemy)->view_ofs;
	// if(skill!=0)
	if (G->skill != 0.0f)
	{
		// dist = vlen(targ-src);
		dist = qbi::vlen(targ - src);
		// targ = targ + (VR_AI_Vector(self.enemy.velocity) * (dist/1000));
		QSETV(OFS_RETURN, qc::VR_AI_Vector(E(E(G->self)->enemy)->velocity));
		targ = targ + (QV(OFS_RETURN) * (dist / 1000.0f));
	}
	// vec = (targ - src);
	vec = targ - src;
	// vec = normalize(vec);
	vec = qbi::normalize(vec);
	// dist = vec*v_forward;
	dist = qdot(vec, G->v_forward);
	// if(dist<self.worldtype)
	if (dist < E(G->self)->worldtype)
	{
		// vec=v_forward;
		vec = G->v_forward;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 369065, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// HIP_LaunchLaser(src, vec, '0 0 0', 0);
	qc::HIP_LaunchLaser(src, vec, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:132
void armagon_turn (float angdelta, float delta)
{
	QCPP_ENTERF(6572, 2);
	float t0;
	// if(fabs(angdelta)<10)
	t0 = qbi::fabs(angdelta) < 10.0f;
	if (QI(t0))
	{
		// self.fixangle = delta;
		QSETF(G->self, fld::fixangle, 369077, delta);
		// };
		QCPP_LEAVE(); return;
	}
	// if(angdelta > 5)
	if (angdelta > 5.0f)
	{
		// self.fixangle = self.fixangle + 9;
		QSETF(G->self, fld::fixangle, 369084, E(G->self)->fixangle + 9.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(angdelta < -5)
	if (angdelta < -5.0f)
	{
		// self.fixangle = self.fixangle - 9;
		QSETF(G->self, fld::fixangle, 369091, E(G->self)->fixangle - 9.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.fixangle = delta;
	QSETF(G->self, fld::fixangle, 369094, delta);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:155
void armagon_think ()
{
	QCPP_ENTERF(6573, 3);
	float delta, angdelta, r;
	int t0, t1;
	// setorigin(self.trigger_field, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->trigger_field), E(G->self)->origin);
	// self.trigger_field.angles = self.angles;
	QSETV3(E(G->self)->trigger_field, fld::angles, 369102, E(G->self)->angles);
	// self.trigger_field.frame = self.frame;
	QSETF(E(G->self)->trigger_field, fld::frame, 369106, E(G->self)->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI(E(E(G->self)->trigger_field)->angles.y + E(G->self)->fixangle);
	QSETF(E(G->self)->trigger_field, fld::angles_y, 369113, QF(t1));
	// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	G->enemy_yaw = QBUILTINF(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
	// self.ideal_yaw = enemy_yaw;
	QSETF(G->self, fld::ideal_yaw, 369121, G->enemy_yaw);
	// delta = self.ideal_yaw - self.angles_y;
	delta = E(G->self)->ideal_yaw - E(G->self)->angles.y;
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 369126, 0.0f);
	// if(delta > 180) delta = delta - 360;
	if (delta > 180.0f)
	{
		delta = delta - 360.0f;
	}
	// if(delta < -180) delta = delta + 360;
	if (delta < -180.0f)
	{
		delta = delta + 360.0f;
	}
	// if(fabs(delta) > 90)
	t0 = QI(qbi::fabs(delta) > 90.0f);
	if (t0)
	{
		// delta = 0;
		delta = 0.0f;
		// self.cnt = 1;
		QSETF(G->self, fld::cnt, 369139, 1.0f);
	}
	// angdelta = delta-self.fixangle;
	angdelta = delta - E(G->self)->fixangle;
	// armagon_turn(angdelta,delta);
	qc::armagon_turn(angdelta, delta);
	// if(self.health < 0)
	if (E(G->self)->health < 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time > self.super_time)
	if (G->time > E(G->self)->super_time)
	{
		// self.super_time = time + 3;
		QSETF(G->self, fld::super_time, 369154, G->time + 3.0f);
		// if(random() < 0.5)
		t0 = QI(qbi::random() < 0.5f);
		if (t0)
		{
			// r = random();
			r = qbi::random();
			// if(r < 0.25)
			if (r < 0.25f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle1.wav", 1, ATTN_ARMAGON);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62148, "armagon/idle1.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// };
				QCPP_LEAVE(); return;
			}
			// else if(r < 0.5)
			if (r < 0.5f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle2.wav", 1, ATTN_ARMAGON);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62149, "armagon/idle2.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// };
				QCPP_LEAVE(); return;
			}
			// else if(r < 0.75)
			if (r < 0.75f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle3.wav", 1, ATTN_ARMAGON);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62150, "armagon/idle3.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// };
				QCPP_LEAVE(); return;
			}
			// sound(self, CHAN_VOICE, "armagon/idle4.wav", 1, ATTN_ARMAGON);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62151, "armagon/idle4.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:199
void armagon_walkthink ()
{
	QCPP_ENTERF(6574, 3);
	float delta, angdelta, r;
	int client, t0, t1;
	// setorigin(self.trigger_field, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->trigger_field), E(G->self)->origin);
	// self.trigger_field.angles = self.angles;
	QSETV3(E(G->self)->trigger_field, fld::angles, 369200, E(G->self)->angles);
	// self.trigger_field.frame = self.frame;
	QSETF(E(G->self)->trigger_field, fld::frame, 369204, E(G->self)->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI(E(E(G->self)->trigger_field)->angles.y + E(G->self)->fixangle);
	QSETF(E(G->self)->trigger_field, fld::angles_y, 369211, QF(t1));
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// delta = 0;
	delta = 0.0f;
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 369215, 0.0f);
	// if(delta > 180) delta = delta - 360;
	if (delta > 180.0f)
	{
		delta = delta - 360.0f;
	}
	// if(delta < -180) delta = delta + 360;
	if (delta < -180.0f)
	{
		delta = delta + 360.0f;
	}
	// if(fabs(delta) > 90)
	t0 = QI(qbi::fabs(delta) > 90.0f);
	if (t0)
	{
		// delta = 0;
		delta = 0.0f;
		// self.cnt = 1;
		QSETF(G->self, fld::cnt, 369228, 1.0f);
	}
	// angdelta = delta-self.fixangle;
	angdelta = delta - E(G->self)->fixangle;
	// armagon_turn(angdelta,delta);
	qc::armagon_turn(angdelta, delta);
	// if(self.health < 0)
	if (E(G->self)->health < 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time > self.super_time)
	if (G->time > E(G->self)->super_time)
	{
		// self.super_time = time + 3;
		QSETF(G->self, fld::super_time, 369243, G->time + 3.0f);
		// if(random() < 0.5)
		t0 = QI(qbi::random() < 0.5f);
		if (t0)
		{
			// r = random();
			r = qbi::random();
			// if(r < 0.25)
			if (r < 0.25f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle1.wav", 1, ATTN_ARMAGON);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62148, "armagon/idle1.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// else if(r < 0.5)
			}
			else if (r < 0.5f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle2.wav", 1, ATTN_ARMAGON);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62149, "armagon/idle2.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// else if(r < 0.75)
			}
			else if (r < 0.75f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle3.wav", 1, ATTN_ARMAGON);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62150, "armagon/idle3.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// else
				// sound(self, CHAN_VOICE, "armagon/idle4.wav", 1, ATTN_ARMAGON);
			}
			else
			{
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62151, "armagon/idle4.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// client = checkclient();
			}
		}
	}
	client = QBUILTINI(qb::checkclient);
	// if(!client)
	if (!client)
	{
		// return;  // current check entity isn't in PVS
		QCPP_LEAVE(); return;
	}
	// if(visible(client))
	t0 = QI(qc::visible(client) != 0.0f);
	if (t0)
	{
		// self.enemy = client;
		QSETI(G->self, fld::enemy, 369291, client);
		// FoundTarget();
		qc::FoundTarget();
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:250
void armagon_overleft_think ()
{
	QCPP_ENTERF(6575, 1);
	float delta, angdelta;
	int t1;
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// walkmove(self.angles_y, 14);
	QBUILTIN(qb::walkmove, E(G->self)->angles.y, 14.0f);
	// setorigin(self.trigger_field, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->trigger_field), E(G->self)->origin);
	// self.trigger_field.angles = self.angles;
	QSETV3(E(G->self)->trigger_field, fld::angles, 369304, E(G->self)->angles);
	// self.trigger_field.frame = self.frame;
	QSETF(E(G->self)->trigger_field, fld::frame, 369308, E(G->self)->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI(E(E(G->self)->trigger_field)->angles.y + E(G->self)->fixangle);
	QSETF(E(G->self)->trigger_field, fld::angles_y, 369315, QF(t1));
	// if(self.count == 0)
	if (E(G->self)->count == 0.0f)
	{
		// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
		QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
		G->enemy_yaw = QBUILTINF(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
		// self.ideal_yaw = enemy_yaw;
		QSETF(G->self, fld::ideal_yaw, 369326, G->enemy_yaw);
		// delta = self.ideal_yaw - self.angles_y - 165;
		delta = (E(G->self)->ideal_yaw - E(G->self)->angles.y) - 165.0f;
		// if(delta > 180) delta = delta - 360;
		if (delta > 180.0f)
		{
			delta = delta - 360.0f;
		}
		// if(delta < -180) delta = delta + 360;
		if (delta < -180.0f)
		{
			delta = delta + 360.0f;
		}
		// angdelta = delta-self.fixangle;
		angdelta = delta - E(G->self)->fixangle;
		// else if(self.count == 1)
	}
	else
	{
		if (E(G->self)->count == 1.0f)
		{
			// armagon_launch_missile(40,1);
			qc::armagon_launch_missile(40.0f, 1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// delta = 0;
		delta = 0.0f;
		// angdelta = delta-self.fixangle;
		angdelta = delta - E(G->self)->fixangle;
		// armagon_turn(angdelta,delta);
	}
	qc::armagon_turn(angdelta, delta);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:284
void armagon_overright_think ()
{
	QCPP_ENTERF(6576, 1);
	float delta, angdelta;
	int t1;
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// walkmove(self.angles_y, 14);
	QBUILTIN(qb::walkmove, E(G->self)->angles.y, 14.0f);
	// setorigin(self.trigger_field, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->trigger_field), E(G->self)->origin);
	// self.trigger_field.angles = self.angles;
	QSETV3(E(G->self)->trigger_field, fld::angles, 369364, E(G->self)->angles);
	// self.trigger_field.frame = self.frame;
	QSETF(E(G->self)->trigger_field, fld::frame, 369368, E(G->self)->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI(E(E(G->self)->trigger_field)->angles.y + E(G->self)->fixangle);
	QSETF(E(G->self)->trigger_field, fld::angles_y, 369375, QF(t1));
	// if(self.count == 0)
	if (E(G->self)->count == 0.0f)
	{
		// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
		QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
		G->enemy_yaw = QBUILTINF(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
		// self.ideal_yaw = enemy_yaw;
		QSETF(G->self, fld::ideal_yaw, 369386, G->enemy_yaw);
		// delta = self.ideal_yaw - self.angles_y + 165;
		delta = (E(G->self)->ideal_yaw - E(G->self)->angles.y) + 165.0f;
		// if(delta > 180) delta = delta - 360;
		if (delta > 180.0f)
		{
			delta = delta - 360.0f;
		}
		// if(delta < -180) delta = delta + 360;
		if (delta < -180.0f)
		{
			delta = delta + 360.0f;
		}
		// angdelta = delta-self.fixangle;
		angdelta = delta - E(G->self)->fixangle;
		// else if(self.count == 1)
	}
	else
	{
		if (E(G->self)->count == 1.0f)
		{
			// armagon_launch_missile(-40,2);
			qc::armagon_launch_missile(-40.0f, 2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// delta = 0;
		delta = 0.0f;
		// angdelta = delta-self.fixangle;
		angdelta = delta - E(G->self)->fixangle;
		// armagon_turn(angdelta,delta);
	}
	qc::armagon_turn(angdelta, delta);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:319
void armagon_stand1 ()
{
	QCPP_ENTERF(6577, 2);
	// void()   armagon_stand1  =[ $lstand1.asc, armagon_stand2  ] {ai_stand();armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(64.0f, G->armagon_stand2);
	qc::ai_stand();
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369419, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:320
void armagon_stand2 ()
{
	QCPP_ENTERF(6578, 2);
	// void()   armagon_stand2  =[ $lstand2.asc, armagon_stand3  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(65.0f, G->armagon_stand3);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369425, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:321
void armagon_stand3 ()
{
	QCPP_ENTERF(6579, 2);
	// void()   armagon_stand3  =[ $lstand3.asc, armagon_stand4  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(66.0f, G->armagon_stand4);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369431, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:322
void armagon_stand4 ()
{
	QCPP_ENTERF(6580, 2);
	// void()   armagon_stand4  =[ $lstand4.asc, armagon_stand5  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(67.0f, G->armagon_stand5);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369437, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:323
void armagon_stand5 ()
{
	QCPP_ENTERF(6581, 2);
	// void()   armagon_stand5  =[ $lstand5.asc, armagon_stand6  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(68.0f, G->armagon_stand6);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369443, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:324
void armagon_stand6 ()
{
	QCPP_ENTERF(6582, 2);
	// void()   armagon_stand6  =[ $lstand6.asc, armagon_stand7  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(69.0f, G->armagon_stand7);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369449, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:325
void armagon_stand7 ()
{
	QCPP_ENTERF(6583, 2);
	// void()   armagon_stand7  =[ $lstand7.asc, armagon_stand8  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(70.0f, G->armagon_stand8);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369455, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:326
void armagon_stand8 ()
{
	QCPP_ENTERF(6584, 2);
	// void()   armagon_stand8  =[ $lstand8.asc, armagon_stand9  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(71.0f, G->armagon_stand9);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369461, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:327
void armagon_stand9 ()
{
	QCPP_ENTERF(6585, 2);
	// void()   armagon_stand9  =[ $lstand9.asc, armagon_stand10  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(72.0f, G->armagon_stand10);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369467, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:328
void armagon_stand10 ()
{
	QCPP_ENTERF(6586, 2);
	// void()   armagon_stand10  =[ $lstand10.asc, armagon_stand11  ] {ai_stand();armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(73.0f, G->armagon_stand11);
	qc::ai_stand();
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369474, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:329
void armagon_stand11 ()
{
	QCPP_ENTERF(6587, 2);
	// void()   armagon_stand11  =[ $lstand11.asc, armagon_stand12  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(74.0f, G->armagon_stand12);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369480, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:330
void armagon_stand12 ()
{
	QCPP_ENTERF(6588, 2);
	// void()   armagon_stand12  =[ $lstand12.asc, armagon_stand13  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(75.0f, G->armagon_stand13);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369486, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:331
void armagon_stand13 ()
{
	QCPP_ENTERF(6589, 2);
	// void()   armagon_stand13  =[ $lstand13.asc, armagon_stand14  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(76.0f, G->armagon_stand14);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369492, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:332
void armagon_stand14 ()
{
	QCPP_ENTERF(6590, 2);
	// void()   armagon_stand14  =[ $lstand14.asc, armagon_stand15  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(77.0f, G->armagon_stand15);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369498, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:333
void armagon_stand15 ()
{
	QCPP_ENTERF(6591, 2);
	// void()   armagon_stand15  =[ $lstand15.asc, armagon_stand16  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(78.0f, G->armagon_stand16);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369504, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:334
void armagon_stand16 ()
{
	QCPP_ENTERF(6592, 2);
	// void()   armagon_stand16  =[ $lstand16.asc, armagon_stand17  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(79.0f, G->armagon_stand17);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369510, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:335
void armagon_stand17 ()
{
	QCPP_ENTERF(6593, 2);
	// void()   armagon_stand17  =[ $lstand17.asc, armagon_stand18  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(80.0f, G->armagon_stand18);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369516, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:336
void armagon_stand18 ()
{
	QCPP_ENTERF(6594, 2);
	// void()   armagon_stand18  =[ $lstand18.asc, armagon_stand19  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(81.0f, G->armagon_stand19);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369522, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:337
void armagon_stand19 ()
{
	QCPP_ENTERF(6595, 2);
	// void()   armagon_stand19  =[ $lstand19.asc, armagon_stand20  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(82.0f, G->armagon_stand20);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369528, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:338
void armagon_stand20 ()
{
	QCPP_ENTERF(6596, 2);
	// void()   armagon_stand20  =[ $lstand20.asc, armagon_stand1  ] {ai_stand();armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(83.0f, G->armagon_stand1);
	qc::ai_stand();
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 369535, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:340
void armagon_walk1 ()
{
	QCPP_ENTERF(6597, 3);
	// void()   armagon_walk1    =[ $lwalk1.asc  , armagon_walk2    ]
	QCPP_STATE(0.0f, G->armagon_walk2);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369540, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369541, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:345
void armagon_walk2 ()
{
	QCPP_ENTERF(6598, 3);
	// void()   armagon_walk2    =[ $lwalk2.asc  , armagon_walk3    ]
	QCPP_STATE(1.0f, G->armagon_walk3);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369545, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369546, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:350
void armagon_walk3 ()
{
	QCPP_ENTERF(6599, 7);
	// void()   armagon_walk3    =[ $lwalk3.asc  , armagon_walk4    ]
	QCPP_STATE(2.0f, G->armagon_walk4);
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369554, 5, qct::sound);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369556, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369557, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:356
void armagon_walk4 ()
{
	QCPP_ENTERF(6600, 3);
	// void()   armagon_walk4    =[ $lwalk4.asc  , armagon_walk5    ]
	QCPP_STATE(3.0f, G->armagon_walk5);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369561, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369562, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:361
void armagon_walk5 ()
{
	QCPP_ENTERF(6601, 7);
	// void()   armagon_walk5    =[ $lwalk5.asc  , armagon_walk6    ]
	QCPP_STATE(4.0f, G->armagon_walk6);
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369570, 5, qct::sound);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369572, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369573, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:367
void armagon_walk6 ()
{
	QCPP_ENTERF(6602, 3);
	// void()   armagon_walk6    =[ $lwalk6.asc  , armagon_walk7    ]
	QCPP_STATE(5.0f, G->armagon_walk7);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369577, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369578, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:372
void armagon_walk7 ()
{
	QCPP_ENTERF(6603, 3);
	// void()   armagon_walk7    =[ $lwalk7.asc  , armagon_walk8    ]
	QCPP_STATE(6.0f, G->armagon_walk8);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369582, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369583, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:377
void armagon_walk8 ()
{
	QCPP_ENTERF(6604, 3);
	// void()   armagon_walk8    =[ $lwalk8.asc  , armagon_walk9    ]
	QCPP_STATE(7.0f, G->armagon_walk9);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369587, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369588, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:382
void armagon_walk9 ()
{
	QCPP_ENTERF(6605, 7);
	// void()   armagon_walk9    =[ $lwalk9.asc  , armagon_walk10    ]
	QCPP_STATE(8.0f, G->armagon_walk10);
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369596, 5, qct::sound);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369598, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369599, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:388
void armagon_walk10 ()
{
	QCPP_ENTERF(6606, 3);
	// void()   armagon_walk10    =[ $lwalk10.asc  , armagon_walk11    ]
	QCPP_STATE(9.0f, G->armagon_walk11);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369603, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369604, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:393
void armagon_walk11 ()
{
	QCPP_ENTERF(6607, 7);
	// void()   armagon_walk11    =[ $lwalk11.asc  , armagon_walk12    ]
	QCPP_STATE(10.0f, G->armagon_walk12);
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369612, 5, qct::sound);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369614, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369615, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:399
void armagon_walk12 ()
{
	QCPP_ENTERF(6608, 3);
	// void()   armagon_walk12    =[ $lwalk12.asc  , armagon_walk1    ]
	QCPP_STATE(11.0f, G->armagon_walk1);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369619, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369620, 0, qct::armagon_walkthink);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:405
void armagon_run1 ()
{
	QCPP_ENTERF(6609, 2);
	// void()   armagon_run1    =[ $lwalk1.asc  , armagon_run2    ]
	QCPP_STATE(0.0f, G->armagon_run2);
	// ChangeYaw();
	QCPP_BUILTIN(369623, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369626, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369627, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:412
void armagon_run2 ()
{
	QCPP_ENTERF(6610, 2);
	// void()   armagon_run2    =[ $lwalk2.asc  , armagon_run3    ]
	QCPP_STATE(1.0f, G->armagon_run3);
	// ChangeYaw();
	QCPP_BUILTIN(369630, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369633, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369634, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:419
void armagon_run3 ()
{
	QCPP_ENTERF(6611, 7);
	// void()   armagon_run3    =[ $lwalk3.asc  , armagon_run4    ]
	QCPP_STATE(2.0f, G->armagon_run4);
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369642, 5, qct::sound);
	// ChangeYaw();
	QCPP_BUILTIN(369643, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369646, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369647, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:427
void armagon_run4 ()
{
	QCPP_ENTERF(6612, 2);
	// void()   armagon_run4    =[ $lwalk4.asc  , armagon_run5    ]
	QCPP_STATE(3.0f, G->armagon_run5);
	// ChangeYaw();
	QCPP_BUILTIN(369650, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369653, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369654, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:434
void armagon_run5 ()
{
	QCPP_ENTERF(6613, 7);
	// void()   armagon_run5    =[ $lwalk5.asc  , armagon_run6    ]
	QCPP_STATE(4.0f, G->armagon_run6);
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369662, 5, qct::sound);
	// ChangeYaw();
	QCPP_BUILTIN(369663, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369666, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369667, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:442
void armagon_run6 ()
{
	QCPP_ENTERF(6614, 2);
	// void()   armagon_run6    =[ $lwalk6.asc  , armagon_run7    ]
	QCPP_STATE(5.0f, G->armagon_run7);
	// ChangeYaw();
	QCPP_BUILTIN(369670, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369673, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369674, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:449
void armagon_run7 ()
{
	QCPP_ENTERF(6615, 2);
	// void()   armagon_run7    =[ $lwalk7.asc  , armagon_run8    ]
	QCPP_STATE(6.0f, G->armagon_run8);
	// ChangeYaw();
	QCPP_BUILTIN(369677, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369680, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369681, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:456
void armagon_run8 ()
{
	QCPP_ENTERF(6616, 2);
	// void()   armagon_run8    =[ $lwalk8.asc  , armagon_run9    ]
	QCPP_STATE(7.0f, G->armagon_run9);
	// ChangeYaw();
	QCPP_BUILTIN(369684, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369687, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369688, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:463
void armagon_run9 ()
{
	QCPP_ENTERF(6617, 7);
	// void()   armagon_run9    =[ $lwalk9.asc  , armagon_run10    ]
	QCPP_STATE(8.0f, G->armagon_run10);
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369696, 5, qct::sound);
	// ChangeYaw();
	QCPP_BUILTIN(369697, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369700, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369701, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:471
void armagon_run10 ()
{
	QCPP_ENTERF(6618, 2);
	// void()   armagon_run10    =[ $lwalk10.asc  , armagon_run11    ]
	QCPP_STATE(9.0f, G->armagon_run11);
	// ChangeYaw();
	QCPP_BUILTIN(369704, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369707, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369708, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:478
void armagon_run11 ()
{
	QCPP_ENTERF(6619, 7);
	// void()   armagon_run11    =[ $lwalk11.asc  , armagon_run12    ]
	QCPP_STATE(10.0f, G->armagon_run12);
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369716, 5, qct::sound);
	// ChangeYaw();
	QCPP_BUILTIN(369717, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369720, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369721, 0, qct::armagon_think);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:486
void armagon_run12 ()
{
	QCPP_ENTERF(6620, 2);
	float delta;
	// void()   armagon_run12    =[ $lwalk12.asc  , armagon_run1    ]
	QCPP_STATE(11.0f, G->armagon_run1);
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	qc::ai_run(14.0f);
	// armagon_think();
	qc::armagon_think();
	// if((self.cnt == 1) && (time > self.attack_finished))
	if (E(G->self)->cnt == 1.0f && G->time > E(G->self)->attack_finished)
	{
		// delta = self.ideal_yaw - self.angles_y;
		delta = E(G->self)->ideal_yaw - E(G->self)->angles.y;
		// if(delta > 180) delta = delta - 360;
		if (delta > 180.0f)
		{
			delta = delta - 360.0f;
		}
		// if(delta < -180) delta = delta + 360;
		if (delta < -180.0f)
		{
			delta = delta + 360.0f;
		}
		// if(delta>0)
		if (delta > 0.0f)
		{
			// self.think = armagon_overleft1;
			QSETI(G->self, fld::think, 369747, G->armagon_overleft1);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.think = armagon_overright1;
		QSETI(G->self, fld::think, 369750, G->armagon_overright1);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.lefty == 1)
	if (E(G->self)->lefty == 1.0f)
	{
		// self.lefty = 0;
		QSETF(G->self, fld::lefty, 369756, 0.0f);
		// self.think = self.th_missile;
		QSETI(G->self, fld::think, 369759, E(G->self)->th_missile);
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:511
void armagon_watk1 ()
{
	QCPP_ENTERF(6621, 2);
	// void()   armagon_watk1    =[ $lw0fir1.asc, armagon_watk2  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(12.0f, G->armagon_watk2);
	QCPP_BUILTIN(369763, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369766, 2, 29); // walkmove
	QCPP_CALL(369767, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:512
void armagon_watk2 ()
{
	QCPP_ENTERF(6622, 7);
	// void()   armagon_watk2    =[ $lw0fir2.asc, armagon_watk3  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y,
	QCPP_STATE(13.0f, G->armagon_watk3);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369775, 5, qct::sound);
	QCPP_BUILTIN(369776, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369779, 2, 29); // walkmove
	QCPP_CALL(369780, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:513
void armagon_watk3 ()
{
	QCPP_ENTERF(6623, 2);
	// void()   armagon_watk3    =[ $lw0fir3.asc, armagon_watk4  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(14.0f, G->armagon_watk4);
	QCPP_BUILTIN(369783, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369786, 2, 29); // walkmove
	QCPP_CALL(369787, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:514
void armagon_watk4 ()
{
	QCPP_ENTERF(6624, 7);
	// void()   armagon_watk4    =[ $lw0fir4.asc, armagon_watk5  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y, 14);arm
	QCPP_STATE(15.0f, G->armagon_watk5);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369795, 5, qct::sound);
	QCPP_BUILTIN(369796, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369799, 2, 29); // walkmove
	QCPP_CALL(369800, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:515
void armagon_watk5 ()
{
	QCPP_ENTERF(6625, 2);
	// void()   armagon_watk5    =[ $lw0fir5.asc, armagon_watk6  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(16.0f, G->armagon_watk6);
	QCPP_BUILTIN(369803, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369806, 2, 29); // walkmove
	QCPP_CALL(369807, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:516
void armagon_watk6 ()
{
	QCPP_ENTERF(6626, 2);
	// void()   armagon_watk6    =[ $lw0fir6.asc, armagon_watk7  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_missile(40,0);};
	QCPP_STATE(17.0f, G->armagon_watk7);
	QCPP_BUILTIN(369810, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369813, 2, 29); // walkmove
	QCPP_CALL(369814, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(369817, 2, qct::armagon_launch_missile);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:517
void armagon_watk7 ()
{
	QCPP_ENTERF(6627, 2);
	// void()   armagon_watk7    =[ $lw0fir7.asc, armagon_watk8  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(18.0f, G->armagon_watk8);
	QCPP_BUILTIN(369820, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369823, 2, 29); // walkmove
	QCPP_CALL(369824, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:518
void armagon_watk8 ()
{
	QCPP_ENTERF(6628, 7);
	// void()   armagon_watk8    =[ $lw0fir8.asc, armagon_watk9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y,
	QCPP_STATE(19.0f, G->armagon_watk9);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369832, 5, qct::sound);
	QCPP_BUILTIN(369833, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369836, 2, 29); // walkmove
	QCPP_CALL(369837, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:519
void armagon_watk9 ()
{
	QCPP_ENTERF(6629, 2);
	// void()   armagon_watk9    =[ $lw0fir9.asc, armagon_watk10  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(20.0f, G->armagon_watk10);
	QCPP_BUILTIN(369840, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369843, 2, 29); // walkmove
	QCPP_CALL(369844, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:520
void armagon_watk10 ()
{
	QCPP_ENTERF(6630, 7);
	// void()   armagon_watk10    =[ $lw0fir10.asc, armagon_watk11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y, 14);
	QCPP_STATE(21.0f, G->armagon_watk11);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369852, 5, qct::sound);
	QCPP_BUILTIN(369853, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369856, 2, 29); // walkmove
	QCPP_CALL(369857, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:521
void armagon_watk11 ()
{
	QCPP_ENTERF(6631, 2);
	// void()   armagon_watk11    =[ $lw0fir11.asc, armagon_watk13  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_missile(-40,0);};
	QCPP_STATE(22.0f, G->armagon_watk13);
	QCPP_BUILTIN(369860, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369863, 2, 29); // walkmove
	QCPP_CALL(369864, 0, qct::armagon_think);
	F(OFS_PARM0) = -40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(369867, 2, qct::armagon_launch_missile);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:523
void armagon_watk13 ()
{
	QCPP_ENTERF(6632, 2);
	// void()   armagon_watk13    =[ $lw0fir12.asc, armagon_run1  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();SUB_AttackFinished (1.0);};
	QCPP_STATE(23.0f, G->armagon_run1);
	QCPP_BUILTIN(369870, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369873, 2, 29); // walkmove
	QCPP_CALL(369874, 0, qct::armagon_think);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(369876, 1, qct::SUB_AttackFinished);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:525
void armagon_wlaseratk1 ()
{
	QCPP_ENTERF(6633, 2);
	// void()   armagon_wlaseratk1    =[ $lw0fir1.asc, armagon_wlaseratk2  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(12.0f, G->armagon_wlaseratk2);
	QCPP_BUILTIN(369879, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369882, 2, 29); // walkmove
	QCPP_CALL(369883, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:526
void armagon_wlaseratk2 ()
{
	QCPP_ENTERF(6634, 7);
	// void()   armagon_wlaseratk2    =[ $lw0fir2.asc, armagon_wlaseratk3  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self
	QCPP_STATE(13.0f, G->armagon_wlaseratk3);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369891, 5, qct::sound);
	QCPP_BUILTIN(369892, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369895, 2, 29); // walkmove
	QCPP_CALL(369896, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:527
void armagon_wlaseratk3 ()
{
	QCPP_ENTERF(6635, 2);
	// void()   armagon_wlaseratk3    =[ $lw0fir3.asc, armagon_wlaseratk4  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(14.0f, G->armagon_wlaseratk4);
	QCPP_BUILTIN(369899, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369902, 2, 29); // walkmove
	QCPP_CALL(369903, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:528
void armagon_wlaseratk4 ()
{
	QCPP_ENTERF(6636, 7);
	// void()   armagon_wlaseratk4    =[ $lw0fir4.asc, armagon_wlaseratk5  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_
	QCPP_STATE(15.0f, G->armagon_wlaseratk5);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369911, 5, qct::sound);
	QCPP_BUILTIN(369912, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369915, 2, 29); // walkmove
	QCPP_CALL(369916, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:529
void armagon_wlaseratk5 ()
{
	QCPP_ENTERF(6637, 2);
	// void()   armagon_wlaseratk5    =[ $lw0fir5.asc, armagon_wlaseratk6  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(16.0f, G->armagon_wlaseratk6);
	QCPP_BUILTIN(369919, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369922, 2, 29); // walkmove
	QCPP_CALL(369923, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:530
void armagon_wlaseratk6 ()
{
	QCPP_ENTERF(6638, 2);
	// void()   armagon_wlaseratk6    =[ $lw0fir6.asc, armagon_wlaseratk7  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_laser(40);};
	QCPP_STATE(17.0f, G->armagon_wlaseratk7);
	QCPP_BUILTIN(369926, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369929, 2, 29); // walkmove
	QCPP_CALL(369930, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(369932, 1, qct::armagon_launch_laser);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:531
void armagon_wlaseratk7 ()
{
	QCPP_ENTERF(6639, 2);
	// void()   armagon_wlaseratk7    =[ $lw0fir7.asc, armagon_wlaseratk8  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(18.0f, G->armagon_wlaseratk8);
	QCPP_BUILTIN(369935, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369938, 2, 29); // walkmove
	QCPP_CALL(369939, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:532
void armagon_wlaseratk8 ()
{
	QCPP_ENTERF(6640, 7);
	// void()   armagon_wlaseratk8    =[ $lw0fir8.asc, armagon_wlaseratk9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self
	QCPP_STATE(19.0f, G->armagon_wlaseratk9);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369947, 5, qct::sound);
	QCPP_BUILTIN(369948, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369951, 2, 29); // walkmove
	QCPP_CALL(369952, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:533
void armagon_wlaseratk9 ()
{
	QCPP_ENTERF(6641, 2);
	// void()   armagon_wlaseratk9    =[ $lw0fir9.asc, armagon_wlaseratk10  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(20.0f, G->armagon_wlaseratk10);
	QCPP_BUILTIN(369955, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369958, 2, 29); // walkmove
	QCPP_CALL(369959, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:534
void armagon_wlaseratk10 ()
{
	QCPP_ENTERF(6642, 7);
	// void()   armagon_wlaseratk10    =[ $lw0fir10.asc, armagon_wlaseratk11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angl
	QCPP_STATE(21.0f, G->armagon_wlaseratk11);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369967, 5, qct::sound);
	QCPP_BUILTIN(369968, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369971, 2, 29); // walkmove
	QCPP_CALL(369972, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:535
void armagon_wlaseratk11 ()
{
	QCPP_ENTERF(6643, 2);
	// void()   armagon_wlaseratk11    =[ $lw0fir11.asc, armagon_wlaseratk13  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_laser(-40);};
	QCPP_STATE(22.0f, G->armagon_wlaseratk13);
	QCPP_BUILTIN(369975, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369978, 2, 29); // walkmove
	QCPP_CALL(369979, 0, qct::armagon_think);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(369981, 1, qct::armagon_launch_laser);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:537
void armagon_wlaseratk13 ()
{
	QCPP_ENTERF(6644, 2);
	// void()   armagon_wlaseratk13    =[ $lw0fir12.asc, armagon_run1  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();SUB_AttackFinished (1.0);};
	QCPP_STATE(23.0f, G->armagon_run1);
	QCPP_BUILTIN(369984, 0, 43); // ChangeYaw
	F(OFS_PARM0) = E(G->self)->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369987, 2, 29); // walkmove
	QCPP_CALL(369988, 0, qct::armagon_think);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(369990, 1, qct::SUB_AttackFinished);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:539
void armagon_overleft1 ()
{
	QCPP_ENTERF(6645, 4);
	// void()   armagon_overleft1    =[ $lw1fir1.asc, armagon_overleft2  ] {self.count=0;armagon_overleft_think();};
	QCPP_STATE(25.0f, G->armagon_overleft2);
	QSETF(G->self, fld::count, 369993, 0.0f);
	qc::armagon_overleft_think();
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:540
void armagon_overleft2 ()
{
	QCPP_ENTERF(6646, 2);
	// void()   armagon_overleft2    =[ $lw1fir2.asc, armagon_overleft3  ] {armagon_overleft_think();};
	QCPP_STATE(26.0f, G->armagon_overleft3);
	QCPP_CALL(369998, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:541
void armagon_overleft3 ()
{
	QCPP_ENTERF(6647, 7);
	// void()   armagon_overleft3    =[ $lw1fir3.asc, armagon_overleft4  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overleft_think();};
	QCPP_STATE(27.0f, G->armagon_overleft4);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370006, 5, qct::sound);
	QCPP_CALL(370007, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:542
void armagon_overleft4 ()
{
	QCPP_ENTERF(6648, 2);
	// void()   armagon_overleft4    =[ $lw1fir4.asc, armagon_overleft5  ] {armagon_overleft_think();};
	QCPP_STATE(28.0f, G->armagon_overleft5);
	QCPP_CALL(370010, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:543
void armagon_overleft5 ()
{
	QCPP_ENTERF(6649, 7);
	// void()   armagon_overleft5    =[ $lw1fir5.asc, armagon_overleft6  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_overleft_think();};
	QCPP_STATE(29.0f, G->armagon_overleft6);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370018, 5, qct::sound);
	QCPP_CALL(370019, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:544
void armagon_overleft6 ()
{
	QCPP_ENTERF(6650, 2);
	// void()   armagon_overleft6    =[ $lw1fir6.asc, armagon_overleft7  ] {armagon_overleft_think();};
	QCPP_STATE(30.0f, G->armagon_overleft7);
	QCPP_CALL(370022, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:545
void armagon_overleft7 ()
{
	QCPP_ENTERF(6651, 2);
	// void()   armagon_overleft7    =[ $lw1fir7.asc, armagon_overleft8  ] {armagon_overleft_think();};
	QCPP_STATE(31.0f, G->armagon_overleft8);
	QCPP_CALL(370025, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:546
void armagon_overleft8 ()
{
	QCPP_ENTERF(6652, 7);
	// void()   armagon_overleft8    =[ $lw1fir8.asc, armagon_overleft9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overleft_think();};
	QCPP_STATE(32.0f, G->armagon_overleft9);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370033, 5, qct::sound);
	QCPP_CALL(370034, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:547
void armagon_overleft9 ()
{
	QCPP_ENTERF(6653, 2);
	// void()   armagon_overleft9    =[ $lw1fir9.asc, armagon_overleft10  ] {armagon_overleft_think();};
	QCPP_STATE(33.0f, G->armagon_overleft10);
	QCPP_CALL(370037, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:548
void armagon_overleft10 ()
{
	QCPP_ENTERF(6654, 7);
	// void()   armagon_overleft10    =[ $lw1fir10.asc, armagon_overleft11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_overleft_think();};
	QCPP_STATE(34.0f, G->armagon_overleft11);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370045, 5, qct::sound);
	QCPP_CALL(370046, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:549
void armagon_overleft11 ()
{
	QCPP_ENTERF(6655, 4);
	// void()   armagon_overleft11    =[ $lw1fir11.asc, armagon_overleft12  ] {self.count=1;armagon_overleft_think();};
	QCPP_STATE(35.0f, G->armagon_overleft12);
	QSETF(G->self, fld::count, 370049, 1.0f);
	qc::armagon_overleft_think();
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:550
void armagon_overleft12 ()
{
	QCPP_ENTERF(6656, 4);
	// void()   armagon_overleft12    =[ $lw1fir12.asc, armagon_overleft13  ] {self.count=2;armagon_overleft_think();};
	QCPP_STATE(36.0f, G->armagon_overleft13);
	QSETF(G->self, fld::count, 370054, 2.0f);
	qc::armagon_overleft_think();
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:551
void armagon_overleft13 ()
{
	QCPP_ENTERF(6657, 2);
	// void()   armagon_overleft13    =[ $lw1fir13.asc, armagon_overleft14  ] {armagon_overleft_think();};
	QCPP_STATE(37.0f, G->armagon_overleft14);
	QCPP_CALL(370059, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:552
void armagon_overleft14 ()
{
	QCPP_ENTERF(6658, 2);
	// void()   armagon_overleft14    =[ $lw1fir14.asc, armagon_overleft15  ] {armagon_overleft_think();};
	QCPP_STATE(38.0f, G->armagon_overleft15);
	QCPP_CALL(370062, 0, qct::armagon_overleft_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:553
void armagon_overleft15 ()
{
	QCPP_ENTERF(6659, 2);
	// void()   armagon_overleft15    =[ $lw1fir15.asc, armagon_run1  ] {armagon_overleft_think();SUB_AttackFinished (1.0);};
	QCPP_STATE(39.0f, G->armagon_run1);
	QCPP_CALL(370065, 0, qct::armagon_overleft_think);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(370067, 1, qct::SUB_AttackFinished);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:555
void armagon_overright1 ()
{
	QCPP_ENTERF(6660, 4);
	// void()   armagon_overright1    =[ $lw2fir1.asc, armagon_overright2  ] {self.count=0;armagon_overright_think();};
	QCPP_STATE(40.0f, G->armagon_overright2);
	QSETF(G->self, fld::count, 370070, 0.0f);
	qc::armagon_overright_think();
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:556
void armagon_overright2 ()
{
	QCPP_ENTERF(6661, 2);
	// void()   armagon_overright2    =[ $lw2fir2.asc, armagon_overright3  ] {armagon_overright_think();};
	QCPP_STATE(41.0f, G->armagon_overright3);
	QCPP_CALL(370075, 0, qct::armagon_overright_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:557
void armagon_overright3 ()
{
	QCPP_ENTERF(6662, 7);
	// void()   armagon_overright3    =[ $lw2fir3.asc, armagon_overright4  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overright_think()
	QCPP_STATE(42.0f, G->armagon_overright4);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370083, 5, qct::sound);
	QCPP_CALL(370084, 0, qct::armagon_overright_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:558
void armagon_overright4 ()
{
	QCPP_ENTERF(6663, 2);
	// void()   armagon_overright4    =[ $lw2fir4.asc, armagon_overright5  ] {armagon_overright_think();};
	QCPP_STATE(43.0f, G->armagon_overright5);
	QCPP_CALL(370087, 0, qct::armagon_overright_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:559
void armagon_overright5 ()
{
	QCPP_ENTERF(6664, 7);
	// void()   armagon_overright5    =[ $lw2fir5.asc, armagon_overright6  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);self.count=1;armagon_overright_th
	QCPP_STATE(44.0f, G->armagon_overright6);
	qc::sound(G->self, 6.0f, QSTR(62153, "armagon/footfall.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
	QSETF(G->self, fld::count, 370096, 1.0f);
	qc::armagon_overright_think();
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:560
void armagon_overright6 ()
{
	QCPP_ENTERF(6665, 4);
	// void()   armagon_overright6    =[ $lw2fir6.asc, armagon_overright7  ] {self.count=2;armagon_overright_think();};
	QCPP_STATE(45.0f, G->armagon_overright7);
	QSETF(G->self, fld::count, 370101, 2.0f);
	qc::armagon_overright_think();
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:561
void armagon_overright7 ()
{
	QCPP_ENTERF(6666, 2);
	// void()   armagon_overright7    =[ $lw2fir7.asc, armagon_overright8  ] {armagon_overright_think();};
	QCPP_STATE(46.0f, G->armagon_overright8);
	QCPP_CALL(370106, 0, qct::armagon_overright_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:562
void armagon_overright8 ()
{
	QCPP_ENTERF(6667, 7);
	// void()   armagon_overright8    =[ $lw2fir8.asc, armagon_overright9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overright_think()
	QCPP_STATE(47.0f, G->armagon_overright9);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62152, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370114, 5, qct::sound);
	QCPP_CALL(370115, 0, qct::armagon_overright_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:563
void armagon_overright9 ()
{
	QCPP_ENTERF(6668, 2);
	// void()   armagon_overright9    =[ $lw2fir9.asc, armagon_overright10  ] {armagon_overright_think();};
	QCPP_STATE(48.0f, G->armagon_overright10);
	QCPP_CALL(370118, 0, qct::armagon_overright_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:564
void armagon_overright10 ()
{
	QCPP_ENTERF(6669, 7);
	// void()   armagon_overright10    =[ $lw2fir10.asc, armagon_overright11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_overright_think();};
	QCPP_STATE(49.0f, G->armagon_overright11);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370126, 5, qct::sound);
	QCPP_CALL(370127, 0, qct::armagon_overright_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:565
void armagon_overright11 ()
{
	QCPP_ENTERF(6670, 2);
	// void()   armagon_overright11    =[ $lw2fir11.asc, armagon_overright12  ] {armagon_overright_think();};
	QCPP_STATE(50.0f, G->armagon_overright12);
	QCPP_CALL(370130, 0, qct::armagon_overright_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:566
void armagon_overright12 ()
{
	QCPP_ENTERF(6671, 2);
	// void()   armagon_overright12    =[ $lw2fir12.asc, armagon_run1  ] {armagon_overright_think();SUB_AttackFinished (1.0);};
	QCPP_STATE(51.0f, G->armagon_run1);
	QCPP_CALL(370133, 0, qct::armagon_overright_think);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(370135, 1, qct::SUB_AttackFinished);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:568
void armagon_plant1 ()
{
	QCPP_ENTERF(6672, 2);
	// void()   armagon_plant1  =[ $lstand1.asc, armagon_plant1  ] {armagon_stand_attack();armagon_think();};
	QCPP_STATE(64.0f, G->armagon_plant1);
	QCPP_CALL(370138, 0, qct::armagon_stand_attack);
	QCPP_CALL(370139, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:570
void armagon_stop1 ()
{
	QCPP_ENTERF(6673, 2);
	// void()   armagon_stop1  =[ $tranl1.asc, armagon_stop2  ] {armagon_think();};
	QCPP_STATE(84.0f, G->armagon_stop2);
	QCPP_CALL(370142, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:571
void armagon_stop2 ()
{
	QCPP_ENTERF(6674, 7);
	// void()   armagon_stop2  =[ $tranl2.asc, armagon_plant1  ] {sound(self, 6, "armagon/footfall.wav",1,ATTN_ARMAGON);armagon_think();};
	QCPP_STATE(85.0f, G->armagon_plant1);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370150, 5, qct::sound);
	QCPP_CALL(370151, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:575
void armagon_satk1 ()
{
	QCPP_ENTERF(6675, 2);
	// void()   armagon_satk1    =[ $lsfire1.asc, armagon_satk2  ] {armagon_think();};
	QCPP_STATE(52.0f, G->armagon_satk2);
	QCPP_CALL(370154, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:576
void armagon_satk2 ()
{
	QCPP_ENTERF(6676, 2);
	// void()   armagon_satk2    =[ $lsfire2.asc, armagon_satk3  ] {armagon_think();};
	QCPP_STATE(53.0f, G->armagon_satk3);
	QCPP_CALL(370157, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:577
void armagon_satk3 ()
{
	QCPP_ENTERF(6677, 2);
	// void()   armagon_satk3    =[ $lsfire3.asc, armagon_satk4  ] {armagon_think();};
	QCPP_STATE(54.0f, G->armagon_satk4);
	QCPP_CALL(370160, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:578
void armagon_satk4 ()
{
	QCPP_ENTERF(6678, 2);
	// void()   armagon_satk4    =[ $lsfire4.asc, armagon_satk5  ] {armagon_think();};
	QCPP_STATE(55.0f, G->armagon_satk5);
	QCPP_CALL(370163, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:579
void armagon_satk5 ()
{
	QCPP_ENTERF(6679, 2);
	// void()   armagon_satk5    =[ $lsfire5.asc, armagon_satk6  ] {armagon_think();};
	QCPP_STATE(56.0f, G->armagon_satk6);
	QCPP_CALL(370166, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:580
void armagon_satk6 ()
{
	QCPP_ENTERF(6680, 7);
	// void()   armagon_satk6    =[ $lsfire6.asc, armagon_satk7  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_think();};
	QCPP_STATE(57.0f, G->armagon_satk7);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370174, 5, qct::sound);
	QCPP_CALL(370175, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:581
void armagon_satk7 ()
{
	QCPP_ENTERF(6681, 2);
	// void()   armagon_satk7    =[ $lsfire7.asc, armagon_satk8  ] {armagon_think();};
	QCPP_STATE(58.0f, G->armagon_satk8);
	QCPP_CALL(370178, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:582
void armagon_satk8 ()
{
	QCPP_ENTERF(6682, 2);
	// void()   armagon_satk8    =[ $lsfire8.asc, armagon_satk9  ] {armagon_think();};
	QCPP_STATE(59.0f, G->armagon_satk9);
	QCPP_CALL(370181, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:583
void armagon_satk9 ()
{
	QCPP_ENTERF(6683, 2);
	// void()   armagon_satk9    =[ $lsfire9.asc, armagon_satk10 ] {armagon_think();armagon_launch_missile(40,0);armagon_launch_missile(-40,0);};
	QCPP_STATE(60.0f, G->armagon_satk10);
	QCPP_CALL(370184, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370187, 2, qct::armagon_launch_missile);
	F(OFS_PARM0) = -40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370190, 2, qct::armagon_launch_missile);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:584
void armagon_satk10 ()
{
	QCPP_ENTERF(6684, 2);
	// void()   armagon_satk10   =[ $lsfire10.asc, armagon_satk11 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_satk11);
	QCPP_CALL(370193, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:585
void armagon_satk11 ()
{
	QCPP_ENTERF(6685, 2);
	// void()   armagon_satk11   =[ $lsfire9.asc, armagon_satk12 ] {armagon_think();armagon_launch_missile(40,0);armagon_launch_missile(-40,0);};
	QCPP_STATE(60.0f, G->armagon_satk12);
	QCPP_CALL(370196, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370199, 2, qct::armagon_launch_missile);
	F(OFS_PARM0) = -40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370202, 2, qct::armagon_launch_missile);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:586
void armagon_satk12 ()
{
	QCPP_ENTERF(6686, 2);
	// void()   armagon_satk12   =[ $lsfire10.asc, armagon_satk13 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_satk13);
	QCPP_CALL(370205, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:587
void armagon_satk13 ()
{
	QCPP_ENTERF(6687, 2);
	// void()   armagon_satk13   =[ $lsfire9.asc, armagon_satk14 ] {armagon_think();armagon_launch_missile(40,0);armagon_launch_missile(-40,0);};
	QCPP_STATE(60.0f, G->armagon_satk14);
	QCPP_CALL(370208, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370211, 2, qct::armagon_launch_missile);
	F(OFS_PARM0) = -40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370214, 2, qct::armagon_launch_missile);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:588
void armagon_satk14 ()
{
	QCPP_ENTERF(6688, 2);
	// void()   armagon_satk14   =[ $lsfire10.asc, armagon_satk15 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_satk15);
	QCPP_CALL(370217, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:589
void armagon_satk15 ()
{
	QCPP_ENTERF(6689, 2);
	// void()   armagon_satk15   =[ $lsfire11.asc, armagon_satk16 ] {armagon_think();};
	QCPP_STATE(62.0f, G->armagon_satk16);
	QCPP_CALL(370220, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:590
void armagon_satk16 ()
{
	QCPP_ENTERF(6690, 2);
	// void()   armagon_satk16   =[ $lsfire12.asc, armagon_plant1   ] {armagon_think();SUB_AttackFinished (0.3);};
	QCPP_STATE(63.0f, G->armagon_plant1);
	QCPP_CALL(370223, 0, qct::armagon_think);
	F(OFS_PARM0) = 0.300000012f;
	QCPP_CALL(370225, 1, qct::SUB_AttackFinished);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:592
void armagon_slaser1 ()
{
	QCPP_ENTERF(6691, 2);
	// void()   armagon_slaser1    =[ $lsfire1.asc, armagon_slaser2  ] {armagon_think();};
	QCPP_STATE(52.0f, G->armagon_slaser2);
	QCPP_CALL(370228, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:593
void armagon_slaser2 ()
{
	QCPP_ENTERF(6692, 2);
	// void()   armagon_slaser2    =[ $lsfire2.asc, armagon_slaser3  ] {armagon_think();};
	QCPP_STATE(53.0f, G->armagon_slaser3);
	QCPP_CALL(370231, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:594
void armagon_slaser3 ()
{
	QCPP_ENTERF(6693, 2);
	// void()   armagon_slaser3    =[ $lsfire3.asc, armagon_slaser4  ] {armagon_think();};
	QCPP_STATE(54.0f, G->armagon_slaser4);
	QCPP_CALL(370234, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:595
void armagon_slaser4 ()
{
	QCPP_ENTERF(6694, 2);
	// void()   armagon_slaser4    =[ $lsfire4.asc, armagon_slaser5  ] {armagon_think();};
	QCPP_STATE(55.0f, G->armagon_slaser5);
	QCPP_CALL(370237, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:596
void armagon_slaser5 ()
{
	QCPP_ENTERF(6695, 2);
	// void()   armagon_slaser5    =[ $lsfire5.asc, armagon_slaser6  ] {armagon_think();};
	QCPP_STATE(56.0f, G->armagon_slaser6);
	QCPP_CALL(370240, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:597
void armagon_slaser6 ()
{
	QCPP_ENTERF(6696, 7);
	// void()   armagon_slaser6    =[ $lsfire6.asc, armagon_slaser7  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_think();};
	QCPP_STATE(57.0f, G->armagon_slaser7);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62153, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370248, 5, qct::sound);
	QCPP_CALL(370249, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:598
void armagon_slaser7 ()
{
	QCPP_ENTERF(6697, 2);
	// void()   armagon_slaser7    =[ $lsfire7.asc, armagon_slaser8  ] {armagon_think();};
	QCPP_STATE(58.0f, G->armagon_slaser8);
	QCPP_CALL(370252, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:599
void armagon_slaser8 ()
{
	QCPP_ENTERF(6698, 2);
	// void()   armagon_slaser8    =[ $lsfire8.asc, armagon_slaser9  ] {armagon_think();};
	QCPP_STATE(59.0f, G->armagon_slaser9);
	QCPP_CALL(370255, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:600
void armagon_slaser9 ()
{
	QCPP_ENTERF(6699, 2);
	// void()   armagon_slaser9    =[ $lsfire9.asc, armagon_slaser10 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	QCPP_STATE(60.0f, G->armagon_slaser10);
	QCPP_CALL(370258, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(370260, 1, qct::armagon_launch_laser);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(370262, 1, qct::armagon_launch_laser);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:601
void armagon_slaser10 ()
{
	QCPP_ENTERF(6700, 2);
	// void()   armagon_slaser10   =[ $lsfire10.asc, armagon_slaser11 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_slaser11);
	QCPP_CALL(370265, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:602
void armagon_slaser11 ()
{
	QCPP_ENTERF(6701, 2);
	// void()   armagon_slaser11    =[ $lsfire9.asc, armagon_slaser12 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	QCPP_STATE(60.0f, G->armagon_slaser12);
	QCPP_CALL(370268, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(370270, 1, qct::armagon_launch_laser);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(370272, 1, qct::armagon_launch_laser);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:603
void armagon_slaser12 ()
{
	QCPP_ENTERF(6702, 2);
	// void()   armagon_slaser12   =[ $lsfire10.asc, armagon_slaser13 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_slaser13);
	QCPP_CALL(370275, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:604
void armagon_slaser13 ()
{
	QCPP_ENTERF(6703, 2);
	// void()   armagon_slaser13    =[ $lsfire9.asc, armagon_slaser14 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	QCPP_STATE(60.0f, G->armagon_slaser14);
	QCPP_CALL(370278, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(370280, 1, qct::armagon_launch_laser);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(370282, 1, qct::armagon_launch_laser);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:605
void armagon_slaser14 ()
{
	QCPP_ENTERF(6704, 2);
	// void()   armagon_slaser14   =[ $lsfire10.asc, armagon_slaser15 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_slaser15);
	QCPP_CALL(370285, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:606
void armagon_slaser15 ()
{
	QCPP_ENTERF(6705, 2);
	// void()   armagon_slaser15    =[ $lsfire9.asc, armagon_slaser16 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	QCPP_STATE(60.0f, G->armagon_slaser16);
	QCPP_CALL(370288, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(370290, 1, qct::armagon_launch_laser);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(370292, 1, qct::armagon_launch_laser);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:607
void armagon_slaser16 ()
{
	QCPP_ENTERF(6706, 2);
	// void()   armagon_slaser16   =[ $lsfire10.asc, armagon_slaser17 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_slaser17);
	QCPP_CALL(370295, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:608
void armagon_slaser17 ()
{
	QCPP_ENTERF(6707, 2);
	// void()   armagon_slaser17    =[ $lsfire9.asc, armagon_slaser18 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	QCPP_STATE(60.0f, G->armagon_slaser18);
	QCPP_CALL(370298, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(370300, 1, qct::armagon_launch_laser);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(370302, 1, qct::armagon_launch_laser);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:609
void armagon_slaser18 ()
{
	QCPP_ENTERF(6708, 2);
	// void()   armagon_slaser18   =[ $lsfire10.asc, armagon_slaser19 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_slaser19);
	QCPP_CALL(370305, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:610
void armagon_slaser19 ()
{
	QCPP_ENTERF(6709, 2);
	// void()   armagon_slaser19   =[ $lsfire11.asc, armagon_slaser20 ] {armagon_think();};
	QCPP_STATE(62.0f, G->armagon_slaser20);
	QCPP_CALL(370308, 0, qct::armagon_think);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:611
void armagon_slaser20 ()
{
	QCPP_ENTERF(6710, 2);
	// void()   armagon_slaser20   =[ $lsfire12.asc, armagon_plant1   ] {armagon_think();SUB_AttackFinished (0.3);};
	QCPP_STATE(63.0f, G->armagon_plant1);
	QCPP_CALL(370311, 0, qct::armagon_think);
	F(OFS_PARM0) = 0.300000012f;
	QCPP_CALL(370313, 1, qct::SUB_AttackFinished);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:615
void armagon_die1 ()
{
	QCPP_ENTERF(6711, 2);
	// void()   armagon_die1    =[ $tranl1.asc, armagon_die2    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(84.0f, G->armagon_die2);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370318, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:616
void armagon_die2 ()
{
	QCPP_ENTERF(6712, 2);
	// void()   armagon_die2    =[ $tranl2.asc, armagon_die3    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(85.0f, G->armagon_die3);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370324, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:617
void armagon_die3 ()
{
	QCPP_ENTERF(6713, 2);
	// void()   armagon_die3    =[ $ldie1.asc, armagon_die4    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(86.0f, G->armagon_die4);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370330, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:618
void armagon_die4 ()
{
	QCPP_ENTERF(6714, 2);
	// void()   armagon_die4    =[ $ldie2.asc, armagon_die5    ]
	QCPP_STATE(87.0f, G->armagon_die5);
	// armagon_think();
	qc::armagon_think();
	// multi_explosion(self.origin + '0 0 48', 48, 10, 6, 0.3, 0.3);
	qc::multi_explosion(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 48.0f), 48.0f, 10.0f, 6.0f, 0.300000012f, 0.300000012f);
	// sound(self, CHAN_AUTO, "armagon/death.wav", 1, ATTN_NONE);
	qc::sound(G->self, G->cVR_OffHand, QSTR(62154, "armagon/death.wav"), 1.0f, G->cVR_OffHand);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 370350, G->time + 0.200000003f);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:625
void armagon_die5 ()
{
	QCPP_ENTERF(6715, 2);
	// void()   armagon_die5    =[ $ldie3.asc, armagon_die6    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(88.0f, G->armagon_die6);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370356, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:626
void armagon_die6 ()
{
	QCPP_ENTERF(6716, 2);
	// void()   armagon_die6    =[ $ldie4.asc, armagon_die7    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(89.0f, G->armagon_die7);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370362, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:627
void armagon_die7 ()
{
	QCPP_ENTERF(6717, 2);
	// void()   armagon_die7    =[ $ldie5.asc, armagon_die8    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(90.0f, G->armagon_die8);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370368, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:628
void armagon_die8 ()
{
	QCPP_ENTERF(6718, 2);
	// void()   armagon_die8    =[ $ldie6.asc, armagon_die9    ]
	QCPP_STATE(91.0f, G->armagon_die9);
	// armagon_think();
	qc::armagon_think();
	// self.nextthink = time + 2;
	QSETF(G->self, fld::nextthink, 370374, G->time + 2.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:633
void armagon_die9 ()
{
	QCPP_ENTERF(6719, 2);
	// void()   armagon_die9    =[ $ldie7.asc, armagon_die10    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(92.0f, G->armagon_die10);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370380, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:634
void armagon_die10 ()
{
	QCPP_ENTERF(6720, 2);
	// void()   armagon_die10    =[ $ldie8.asc, armagon_die11    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(93.0f, G->armagon_die11);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370386, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:635
void armagon_die11 ()
{
	QCPP_ENTERF(6721, 2);
	// void()   armagon_die11    =[ $ldie9.asc, armagon_die12    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(94.0f, G->armagon_die12);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370392, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:636
void armagon_die12 ()
{
	QCPP_ENTERF(6722, 2);
	// void()   armagon_die12    =[ $ldie10.asc, armagon_die13    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(95.0f, G->armagon_die13);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370398, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:637
void armagon_die13 ()
{
	QCPP_ENTERF(6723, 2);
	// void()   armagon_die13    =[ $ldie11.asc, armagon_die14    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(96.0f, G->armagon_die14);
	qc::armagon_think();
	QSETF(G->self, fld::nextthink, 370404, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:638
void armagon_die14 ()
{
	QCPP_ENTERF(6724, 2);
	int body;
	// void()   armagon_die14    =[ $ldie12.asc, armagon_die14    ]
	QCPP_STATE(97.0f, G->armagon_die14);
	// armagon_think();
	qc::armagon_think();
	// multi_explosion(self.origin + '0 0 80', 20, 10, 3, 0.1, 0.5);
	qc::multi_explosion(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 80.0f), 20.0f, 10.0f, 3.0f, 0.100000001f, 0.5f);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 370417, -1.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 370419, 0.0f);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 370421, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 370423, 0.0f);
	// setsize(self, '-32 -32 -24', '32 32 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-32.0f, -32.0f, -24.0f), glm::vec3(32.0f, 32.0f, 32.0f));
	// self.flags = 0;
	QSETF(G->self, fld::flags, 370429, 0.0f);
	// self.gorging = TRUE;
	QSETF(G->self, fld::gorging, 370431, G->TRUE_);
	// self.wait = time + 5;
	QSETF(G->self, fld::wait, 370434, G->time + 5.0f);
	// body = self.trigger_field;
	body = E(G->self)->trigger_field;
	// body.nextthink = -1;
	QSETF(body, fld::nextthink, 370437, -1.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 370439, 0.0f);
	// body.takedamage = DAMAGE_NO;
	QSETF(body, fld::takedamage, 370441, 0.0f);
	// body.solid = SOLID_NOT;
	QSETF(body, fld::solid, 370443, 0.0f);
	// body.think = armagon_body_explode1;
	QSETI(body, fld::think, 370445, G->armagon_body_explode1);
	// body.nextthink = time + 0.1;
	QSETF(body, fld::nextthink, 370448, G->time + 0.100000001f);
	// body.gorging = TRUE;
	QSETF(body, fld::gorging, 370450, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:667
void armagon_body_explode2 ()
{
	QCPP_ENTERF(6725, 6);
	// sound(self , CHAN_AUTO, "misc/longexpl.wav", 1, ATTN_ARMAGON);
	qc::sound(G->self, G->cVR_OffHand, QSTR(61168, "misc/longexpl.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
	// self.think = armagon_body_explode2;
	QSETI(G->self, fld::think, 370459, G->armagon_body_explode2);
	// ThrowGib("progs/gib1.mdl", -200);
	qc::ThrowGib(QSTR(53695, "progs/gib1.mdl"), -200.0f);
	// ThrowGib("progs/gib2.mdl", -200);
	qc::ThrowGib(QSTR(53696, "progs/gib2.mdl"), -200.0f);
	// ThrowGib("progs/gib3.mdl", -200);
	qc::ThrowGib(QSTR(53697, "progs/gib3.mdl"), -200.0f);
	// ThrowGib("progs/gib1.mdl", -200);
	qc::ThrowGib(QSTR(53695, "progs/gib1.mdl"), -200.0f);
	// ThrowGib("progs/gib2.mdl", -200);
	qc::ThrowGib(QSTR(53696, "progs/gib2.mdl"), -200.0f);
	// ThrowGib("progs/gib3.mdl", -200);
	qc::ThrowGib(QSTR(53697, "progs/gib3.mdl"), -200.0f);
	// ThrowGib("progs/gib1.mdl", -200);
	qc::ThrowGib(QSTR(53695, "progs/gib1.mdl"), -200.0f);
	// ThrowGib("progs/gib2.mdl", -200);
	qc::ThrowGib(QSTR(53696, "progs/gib2.mdl"), -200.0f);
	// ThrowGib("progs/gib3.mdl", -200);
	qc::ThrowGib(QSTR(53697, "progs/gib3.mdl"), -200.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 370488, 0.0f);
	// setmodel(self, "progs/s_explod.spr");
	QBUILTIN(qb::setmodel, G->self, QSTR(56998, "progs/s_explod.spr"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 370493, 0.0f);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 370496, G->time + 0.100000001f);
	// s_explode1();
	qc::s_explode1();
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:687
void armagon_body_explode1 ()
{
	QCPP_ENTERF(6726, 8);
	// self.think = armagon_body_explode1;
	QSETI(G->self, fld::think, 370500, G->armagon_body_explode1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 370503, G->time + 0.100000001f);
	// if(self.cnt == 0)
	if (E(G->self)->cnt == 0.0f)
	{
		// self.count = 0;
		QSETF(G->self, fld::count, 370508, 0.0f);
	}
	// if(self.cnt < 25)
	if (E(G->self)->cnt < 25.0f)
	{
		// if(self.cnt > self.count)
		if (E(G->self)->cnt > E(G->self)->count)
		{
			// ThrowGib("progs/gib1.mdl", -100);
			qc::ThrowGib(QSTR(53695, "progs/gib1.mdl"), -100.0f);
			// ThrowGib("progs/gib2.mdl", -100);
			qc::ThrowGib(QSTR(53696, "progs/gib2.mdl"), -100.0f);
			// ThrowGib("progs/gib3.mdl", -100);
			qc::ThrowGib(QSTR(53697, "progs/gib3.mdl"), -100.0f);
			// self.count = self.cnt + 1;
			QSETF(G->self, fld::count, 370528, E(G->self)->cnt + 1.0f);
		}
		// self.cnt = self.cnt + 1;
		QSETF(G->self, fld::cnt, 370532, E(G->self)->cnt + 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 370535, 0.0f);
	// self.think = armagon_body_explode2;
	QSETI(G->self, fld::think, 370537, G->armagon_body_explode2);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:714
void armagon_pain (int, float damage)
{
	QCPP_ENTERF(6727, 3);
	// if(self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// return;        // allready dying, don't go into pain frame
		QCPP_LEAVE(); return;
	}
	// if(damage < 25)
	if (damage < 25.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.pain_finished = time + 2;
	QSETF(G->self, fld::pain_finished, 370552, G->time + 2.0f);
	// sound(self, CHAN_VOICE, "armagon/pain.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62155, "armagon/pain.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:730
void armagon_missile_attack ()
{
	QCPP_ENTERF(6728, 1);
	bool t0;
	// if(random()<0.5)
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		// armagon_watk1();
		qc::armagon_watk1();
		// };
		QCPP_LEAVE(); return;
	}
	// armagon_wlaseratk1();
	qc::armagon_wlaseratk1();
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:739
void armagon_repulse_attack ()
{
	QCPP_ENTERF(6729, 1);
	float t1 = F(86262); // (read before written on a path: the VM's slot)
	float t0;
	int head;
	glm::vec3 dir;
	// armagon_think();
	qc::armagon_think();
	// if(self.state == 0)
	if (E(G->self)->state == 0.0f)
	{
		// SUB_AttackFinished (0.5);
		qc::SUB_AttackFinished(0.5f);
		// sound(self, CHAN_BODY, "armagon/repel.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(62156, "armagon/repel.wav"), 1.0f, G->TRUE_);
		// self.state = 1;
		QSETF(G->self, fld::state, 370580, 1.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// else if(self.state == 1)
	if (E(G->self)->state == 1.0f)
	{
		// head = findradius(self.origin, 300);
		head = QBUILTINI(qb::findradius, E(G->self)->origin, 300.0f);
		// while(head)
		for (;;)
		{
			QCPP_LOOP(1);
			if (!head) break;
			// if(!(head.flags & FL_NOTARGET) && (head.flags & FL_CLIENT))
			t0 = !(float)((int)E(head)->flags & (int)G->VR_HANDGUARD_MAIN_);
			if (QI(t0))
			{
				t1 = (float)((int)E(head)->flags & (int)G->FL_CLIENT_);
			}
			if (t0 && t1)
			{
				// if(visible(head) && (head.health > 0))
				t0 = qc::visible(head);
				t1 = t0 != 0.0f;
				if (QI(t1))
				{
					t1 = E(head)->health > 0.0f;
				}
				if (t0 && t1)
				{
					// dir = head.origin - (self.origin - '0 0 24');
					dir = E(head)->origin - (E(G->self)->origin - glm::vec3(0.0f, 0.0f, 24.0f));
					// dir = normalize(dir);
					dir = qbi::normalize(dir);
					// head.velocity = head.velocity + dir*1500;
					QSETV3(head, fld::velocity, 370618, E(head)->velocity + (dir * 1500.0f));
				}
				// head = head.chain;
			}
			head = E(head)->chain;
		}
		// }
		// T_RadiusDamage(self, self, 60, self);
		qc::T_RadiusDamage(G->self, G->self, 60.0f, G->self);
		// self.state = 0;
		QSETF(G->self, fld::state, 370627, 0.0f);
		// SUB_AttackFinished (0.1);
		qc::SUB_AttackFinished(0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:776
void armagon_stand_attack ()
{
	QCPP_ENTERF(6730, 5);
	float t1 = F(86262); // (read before written on a path: the VM's slot)
	float ternary;
	int t0;
	glm::vec3 spot1, spot2;
	// spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// spot2 = VR_AI_Origin(self.enemy) + self.enemy.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	spot2 = QV(OFS_RETURN) + E(E(G->self)->enemy)->view_ofs;
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (E(G->self)->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	QBUILTIN(qb::traceline, spot1, spot2, ternary, G->self);
	// if(trace_ent != self.enemy && !VR_Lean_Clear(self.enemy)) // (QVR: vr_leanaim.qc)
	t0 = QI(G->trace_ent != E(G->self)->enemy);
	if (t0)
	{
		t1 = !qc::VR_Lean_Clear(QI(QF(E(G->self)->enemy)));
	}
	if (QF(t0) && t1)
	{
		// armagon_run1();
		qc::armagon_run1();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// armagon_run1();
		qc::armagon_run1();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_ai_gate <= 0 && (vlen(spot2-spot1) < 200) && (self.enemy.classname == "player"))
	t0 = QI(E(G->self)->vr_ai_gate <= 0.0f);
	if (t0)
	{
		t1 = qbi::vlen(spot2 - spot1) < 200.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = QCPP_SEQ(E(E(G->self)->enemy)->classname, QSTR(53476, "player"));
	}
	if (QF(t0) && t1)
	{
		// armagon_repulse_attack();
		qc::armagon_repulse_attack();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.state = 0;
	QSETF(G->self, fld::state, 370685, 0.0f);
	// if(vlen(spot2-spot1) > 450)
	t0 = QI(qbi::vlen(spot2 - spot1) > 450.0f);
	if (t0)
	{
		// armagon_run1();
		qc::armagon_run1();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(random()<0.5)
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		// armagon_satk1();
		qc::armagon_satk1();
		// else
		// armagon_slaser1();
	}
	else
	{
		qc::armagon_slaser1();
		// if(self.cnt == 1)
	}
	if (E(G->self)->cnt == 1.0f)
	{
		// armagon_run1();
		qc::armagon_run1();
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_arma.qc:830
float ArmagonCheckAttack ()
{
	QCPP_ENTERF(6731, 8);
	float t1 = F(86262); // (read before written on a path: the VM's slot)
	float ang, delta, dist, ternary;
	int targ, t0;
	glm::vec3 spot1, spot2;
	// self.lefty = 0;
	QSETF(G->self, fld::lefty, 370705, 0.0f);
	// targ = self.enemy;
	targ = E(G->self)->enemy;
	// spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(targ));
	spot2 = QV(OFS_RETURN) + E(targ)->view_ofs;
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (E(G->self)->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	QBUILTIN(qb::traceline, spot1, spot2, ternary, G->self);
	// if((trace_ent != targ) && (!self.charmed) && !VR_Lean_Clear(targ)) // (QVR: vr_leanaim.qc)
	t0 = QI(G->trace_ent != targ);
	if (t0)
	{
		t1 = !E(G->self)->charmed;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = !qc::VR_Lean_Clear(targ);
	}
	if (QF(t0) && t1)
	{
		// return FALSE;     // don't have a clear shot
		return QRET(0.0f);
	}
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return QRET(0.0f);
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// ang = self.angles_y + self.fixangle;
	ang = E(G->self)->angles.y + E(G->self)->fixangle;
	// delta = self.ideal_yaw - ang;
	delta = E(G->self)->ideal_yaw - ang;
	// dist = vlen(spot2-spot1);
	dist = qbi::vlen(spot2 - spot1);
	// if((fabs(delta) > 10 && (dist > 200)) || (self.enemy.classname != "player"))
	t0 = QI(qbi::fabs(delta) > 10.0f);
	t1 = dist > 200.0f;
	t0 = QI(QF(t0) && t1);
	if (!t0)
	{
		t1 = QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53476, "player"));
	}
	if (QF(t0) || t1)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(dist < 400 && self.vr_ai_gate <= 0)
	t0 = QI(dist < 400.0f);
	if (t0)
	{
		t1 = E(G->self)->vr_ai_gate <= 0.0f;
	}
	if (QF(t0) && t1)
	{
		// self.th_melee();
		QCALLD(E(G->self)->th_melee);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// self.lefty = 1;
	QSETF(G->self, fld::lefty, 370775, 1.0f);
	// if(self.vr_ai_gate > 0) { self.attack_state = AS_MISSILE; return TRUE; }
	if (E(G->self)->vr_ai_gate > 0.0f)
	{
		QSETF(G->self, fld::attack_state, 370780, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

/*QUAKED monster_armagon (1 0 0) (-32 -32 -24) (32 32 64) Ambush
*/
// hip_mon_arma.qc:878
void monster_armagon ()
{
	QCPP_ENTERF(6732, 5);
	float sk, t0;
	int body;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/armabody.mdl", "progs/armalegs.mdl", "sound/armagon/sight.wav", "sound/armagon/death.wav") &&
	t0 = qc::VR_Has4(QSTR(62157, "progs/armabody.mdl"), QSTR(62158, "progs/armalegs.mdl"), QSTR(62159, "sound/armagon/sight.wav"), QSTR(62160, "sound/armagon/death.wav"));
	if (t0 != 0.0f)
	{
		// VR_Has4("sound/armagon/footfall.wav", "sound/armagon/pain.wav", "sound/armagon/repel.wav", "sound/armagon/servo.wav") &&
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62161, "sound/armagon/footfall.wav"), QSTR(62162, "sound/armagon/pain.wav"), QSTR(62163, "sound/armagon/repel.wav"), QSTR(62164, "sound/armagon/servo.wav"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		// VR_Has4("sound/armagon/idle.wav", "sound/armagon/idle1.wav", "sound/armagon/idle2.wav", "sound/armagon/idle3.wav") &&
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62165, "sound/armagon/idle.wav"), QSTR(62166, "sound/armagon/idle1.wav"), QSTR(62167, "sound/armagon/idle2.wav"), QSTR(62168, "sound/armagon/idle3.wav"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		// VR_Has("sound/armagon/idle4.wav"), "Hipnotic")) { return; }
		F(OFS_RETURN) = qc::VR_Has(QSTR(62169, "sound/armagon/idle4.wav"));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62101, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.lefty = 0;
	QSETF(G->self, fld::lefty, 370819, 0.0f);
	// sk = cvar_hget(cvarh_skill);
	sk = qbi::cvar_hget(G->cvarh_skill);
	// precache_model("progs/armabody.mdl");
	QBUILTIN(qb::precache_model, QSTR(62157, "progs/armabody.mdl"));
	// precache_model("progs/armalegs.mdl");
	QBUILTIN(qb::precache_model, QSTR(62158, "progs/armalegs.mdl"));
	// precache_sound("armagon/footfall.wav");
	QBUILTIN(qb::precache_sound, QSTR(62153, "armagon/footfall.wav"));
	// precache_sound("armagon/servo.wav");
	QBUILTIN(qb::precache_sound, QSTR(62152, "armagon/servo.wav"));
	// precache_sound("armagon/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(62154, "armagon/death.wav"));
	// precache_sound("armagon/pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(62155, "armagon/pain.wav"));
	// precache_sound("armagon/repel.wav");
	QBUILTIN(qb::precache_sound, QSTR(62156, "armagon/repel.wav"));
	// precache_sound("armagon/sight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53652, "armagon/sight.wav"));
	// precache_sound("armagon/idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62148, "armagon/idle1.wav"));
	// precache_sound("armagon/idle2.wav");
	QBUILTIN(qb::precache_sound, QSTR(62149, "armagon/idle2.wav"));
	// precache_sound("armagon/idle3.wav");
	QBUILTIN(qb::precache_sound, QSTR(62150, "armagon/idle3.wav"));
	// precache_sound("armagon/idle4.wav");
	QBUILTIN(qb::precache_sound, QSTR(62151, "armagon/idle4.wav"));
	// body = spawn();
	body = QBUILTINI(qb::spawn);
	// body.origin = self.origin;
	QSETV3(body, fld::origin, 370851, E(G->self)->origin);
	// body.origin = body.origin - '0 0 64';
	QSETV3(body, fld::origin, 370855, E(body)->origin - glm::vec3(0.0f, 0.0f, 64.0f));
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 370857, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.fixangle = 0;
	QSETF(G->self, fld::fixangle, 370859, 0.0f);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 370861, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// body.solid = SOLID_NOT;
	QSETF(body, fld::solid, 370863, 0.0f);
	// body.movetype = MOVETYPE_STEP;
	QSETF(body, fld::movetype, 370865, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.trigger_field = body;
	QSETI(G->self, fld::trigger_field, 370867, body);
	// body.trigger_field = self;
	QSETI(body, fld::trigger_field, 370869, G->self);
	// self.vr_hit_extra = body; // QVR: precise hits meet its torso (drawn by the body, not solid) as its (vr_hitmodel.cpp)
	QSETI(G->self, fld::vr_hit_extra, 370871, body);
	// setmodel(body, "progs/armabody.mdl");
	QBUILTIN(qb::setmodel, body, QSTR(62157, "progs/armabody.mdl"));
	// setmodel(self, "progs/armalegs.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62158, "progs/armalegs.mdl"));
	// setsize(self, '-48 -48 -24', '48 48 84');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-48.0f, -48.0f, -24.0f), glm::vec3(48.0f, 48.0f, 84.0f));
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setorigin(body, body.origin);
	QBUILTIN(qb::setorigin, body, E(body)->origin);
	// if(sk==0)
	if (sk == 0.0f)
	{
		// self.yaw_speed = 5;
		QSETF(G->self, fld::yaw_speed, 370891, 5.0f);
		// self.health = 2000;
		QSETF(G->self, fld::health, 370893, 2000.0f);
		// self.worldtype = 0.9;
		QSETF(G->self, fld::worldtype, 370895, 0.899999976f);
		// else if(sk==1)
	}
	else if (sk == 1.0f)
	{
		// self.yaw_speed = 9;
		QSETF(G->self, fld::yaw_speed, 370900, 9.0f);
		// self.health = 2500;
		QSETF(G->self, fld::health, 370902, 2500.0f);
		// self.worldtype = 0.85;
		QSETF(G->self, fld::worldtype, 370904, 0.850000024f);
		// else
		// self.yaw_speed = 12;
	}
	else
	{
		QSETF(G->self, fld::yaw_speed, 370907, 12.0f);
		// self.health = 3500;
		QSETF(G->self, fld::health, 370909, 3500.0f);
		// self.worldtype = 0.75;
		QSETF(G->self, fld::worldtype, 370911, 0.75f);
		// self.state = 0;
	}
	QSETF(G->self, fld::state, 370913, 0.0f);
	// self.super_time = 0;
	QSETF(G->self, fld::super_time, 370915, 0.0f);
	// self.endtime = 0;
	QSETF(G->self, fld::endtime, 370917, 0.0f);
	// self.th_stand = armagon_stand1;
	QSETI(G->self, fld::th_stand, 370919, G->armagon_stand1);
	// self.th_walk = armagon_walk1;
	QSETI(G->self, fld::th_walk, 370921, G->armagon_walk1);
	// self.th_run = armagon_run1;
	QSETI(G->self, fld::th_run, 370923, G->armagon_run1);
	// self.th_die = armagon_die1;
	QSETI(G->self, fld::th_die, 370925, G->armagon_die1);
	// self.th_missile = armagon_missile_attack;
	QSETI(G->self, fld::th_missile, 370927, G->armagon_missile_attack);
	// self.th_melee = armagon_stop1;
	QSETI(G->self, fld::th_melee, 370929, G->armagon_stop1);
	// self.th_pain = armagon_pain;
	QSETI(G->self, fld::th_pain, 370931, G->armagon_pain);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void armagon_launch_missile ()
{
	float *const qg = qcvm->globals;
	qc::armagon_launch_missile (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void armagon_launch_laser ()
{
	float *const qg = qcvm->globals;
	qc::armagon_launch_laser (F(OFS_PARM0));
	QCPP_DONEG();
}
void armagon_turn ()
{
	float *const qg = qcvm->globals;
	qc::armagon_turn (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void armagon_think ()
{
	float *const qg = qcvm->globals;
	qc::armagon_think ();
	QCPP_DONEG();
}
void armagon_walkthink ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walkthink ();
	QCPP_DONEG();
}
void armagon_overleft_think ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft_think ();
	QCPP_DONEG();
}
void armagon_overright_think ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright_think ();
	QCPP_DONEG();
}
void armagon_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand1 ();
	QCPP_DONEG();
}
void armagon_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand2 ();
	QCPP_DONEG();
}
void armagon_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand3 ();
	QCPP_DONEG();
}
void armagon_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand4 ();
	QCPP_DONEG();
}
void armagon_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand5 ();
	QCPP_DONEG();
}
void armagon_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand6 ();
	QCPP_DONEG();
}
void armagon_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand7 ();
	QCPP_DONEG();
}
void armagon_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand8 ();
	QCPP_DONEG();
}
void armagon_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand9 ();
	QCPP_DONEG();
}
void armagon_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand10 ();
	QCPP_DONEG();
}
void armagon_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand11 ();
	QCPP_DONEG();
}
void armagon_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand12 ();
	QCPP_DONEG();
}
void armagon_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand13 ();
	QCPP_DONEG();
}
void armagon_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand14 ();
	QCPP_DONEG();
}
void armagon_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand15 ();
	QCPP_DONEG();
}
void armagon_stand16 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand16 ();
	QCPP_DONEG();
}
void armagon_stand17 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand17 ();
	QCPP_DONEG();
}
void armagon_stand18 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand18 ();
	QCPP_DONEG();
}
void armagon_stand19 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand19 ();
	QCPP_DONEG();
}
void armagon_stand20 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand20 ();
	QCPP_DONEG();
}
void armagon_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk1 ();
	QCPP_DONEG();
}
void armagon_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk2 ();
	QCPP_DONEG();
}
void armagon_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk3 ();
	QCPP_DONEG();
}
void armagon_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk4 ();
	QCPP_DONEG();
}
void armagon_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk5 ();
	QCPP_DONEG();
}
void armagon_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk6 ();
	QCPP_DONEG();
}
void armagon_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk7 ();
	QCPP_DONEG();
}
void armagon_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk8 ();
	QCPP_DONEG();
}
void armagon_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk9 ();
	QCPP_DONEG();
}
void armagon_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk10 ();
	QCPP_DONEG();
}
void armagon_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk11 ();
	QCPP_DONEG();
}
void armagon_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_walk12 ();
	QCPP_DONEG();
}
void armagon_run1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run1 ();
	QCPP_DONEG();
}
void armagon_run2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run2 ();
	QCPP_DONEG();
}
void armagon_run3 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run3 ();
	QCPP_DONEG();
}
void armagon_run4 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run4 ();
	QCPP_DONEG();
}
void armagon_run5 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run5 ();
	QCPP_DONEG();
}
void armagon_run6 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run6 ();
	QCPP_DONEG();
}
void armagon_run7 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run7 ();
	QCPP_DONEG();
}
void armagon_run8 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run8 ();
	QCPP_DONEG();
}
void armagon_run9 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run9 ();
	QCPP_DONEG();
}
void armagon_run10 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run10 ();
	QCPP_DONEG();
}
void armagon_run11 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run11 ();
	QCPP_DONEG();
}
void armagon_run12 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_run12 ();
	QCPP_DONEG();
}
void armagon_watk1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk1 ();
	QCPP_DONEG();
}
void armagon_watk2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk2 ();
	QCPP_DONEG();
}
void armagon_watk3 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk3 ();
	QCPP_DONEG();
}
void armagon_watk4 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk4 ();
	QCPP_DONEG();
}
void armagon_watk5 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk5 ();
	QCPP_DONEG();
}
void armagon_watk6 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk6 ();
	QCPP_DONEG();
}
void armagon_watk7 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk7 ();
	QCPP_DONEG();
}
void armagon_watk8 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk8 ();
	QCPP_DONEG();
}
void armagon_watk9 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk9 ();
	QCPP_DONEG();
}
void armagon_watk10 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk10 ();
	QCPP_DONEG();
}
void armagon_watk11 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk11 ();
	QCPP_DONEG();
}
void armagon_watk13 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_watk13 ();
	QCPP_DONEG();
}
void armagon_wlaseratk1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk1 ();
	QCPP_DONEG();
}
void armagon_wlaseratk2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk2 ();
	QCPP_DONEG();
}
void armagon_wlaseratk3 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk3 ();
	QCPP_DONEG();
}
void armagon_wlaseratk4 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk4 ();
	QCPP_DONEG();
}
void armagon_wlaseratk5 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk5 ();
	QCPP_DONEG();
}
void armagon_wlaseratk6 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk6 ();
	QCPP_DONEG();
}
void armagon_wlaseratk7 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk7 ();
	QCPP_DONEG();
}
void armagon_wlaseratk8 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk8 ();
	QCPP_DONEG();
}
void armagon_wlaseratk9 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk9 ();
	QCPP_DONEG();
}
void armagon_wlaseratk10 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk10 ();
	QCPP_DONEG();
}
void armagon_wlaseratk11 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk11 ();
	QCPP_DONEG();
}
void armagon_wlaseratk13 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_wlaseratk13 ();
	QCPP_DONEG();
}
void armagon_overleft1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft1 ();
	QCPP_DONEG();
}
void armagon_overleft2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft2 ();
	QCPP_DONEG();
}
void armagon_overleft3 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft3 ();
	QCPP_DONEG();
}
void armagon_overleft4 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft4 ();
	QCPP_DONEG();
}
void armagon_overleft5 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft5 ();
	QCPP_DONEG();
}
void armagon_overleft6 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft6 ();
	QCPP_DONEG();
}
void armagon_overleft7 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft7 ();
	QCPP_DONEG();
}
void armagon_overleft8 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft8 ();
	QCPP_DONEG();
}
void armagon_overleft9 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft9 ();
	QCPP_DONEG();
}
void armagon_overleft10 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft10 ();
	QCPP_DONEG();
}
void armagon_overleft11 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft11 ();
	QCPP_DONEG();
}
void armagon_overleft12 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft12 ();
	QCPP_DONEG();
}
void armagon_overleft13 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft13 ();
	QCPP_DONEG();
}
void armagon_overleft14 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft14 ();
	QCPP_DONEG();
}
void armagon_overleft15 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overleft15 ();
	QCPP_DONEG();
}
void armagon_overright1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright1 ();
	QCPP_DONEG();
}
void armagon_overright2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright2 ();
	QCPP_DONEG();
}
void armagon_overright3 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright3 ();
	QCPP_DONEG();
}
void armagon_overright4 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright4 ();
	QCPP_DONEG();
}
void armagon_overright5 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright5 ();
	QCPP_DONEG();
}
void armagon_overright6 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright6 ();
	QCPP_DONEG();
}
void armagon_overright7 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright7 ();
	QCPP_DONEG();
}
void armagon_overright8 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright8 ();
	QCPP_DONEG();
}
void armagon_overright9 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright9 ();
	QCPP_DONEG();
}
void armagon_overright10 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright10 ();
	QCPP_DONEG();
}
void armagon_overright11 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright11 ();
	QCPP_DONEG();
}
void armagon_overright12 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_overright12 ();
	QCPP_DONEG();
}
void armagon_plant1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_plant1 ();
	QCPP_DONEG();
}
void armagon_stop1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stop1 ();
	QCPP_DONEG();
}
void armagon_stop2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stop2 ();
	QCPP_DONEG();
}
void armagon_satk1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk1 ();
	QCPP_DONEG();
}
void armagon_satk2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk2 ();
	QCPP_DONEG();
}
void armagon_satk3 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk3 ();
	QCPP_DONEG();
}
void armagon_satk4 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk4 ();
	QCPP_DONEG();
}
void armagon_satk5 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk5 ();
	QCPP_DONEG();
}
void armagon_satk6 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk6 ();
	QCPP_DONEG();
}
void armagon_satk7 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk7 ();
	QCPP_DONEG();
}
void armagon_satk8 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk8 ();
	QCPP_DONEG();
}
void armagon_satk9 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk9 ();
	QCPP_DONEG();
}
void armagon_satk10 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk10 ();
	QCPP_DONEG();
}
void armagon_satk11 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk11 ();
	QCPP_DONEG();
}
void armagon_satk12 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk12 ();
	QCPP_DONEG();
}
void armagon_satk13 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk13 ();
	QCPP_DONEG();
}
void armagon_satk14 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk14 ();
	QCPP_DONEG();
}
void armagon_satk15 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk15 ();
	QCPP_DONEG();
}
void armagon_satk16 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_satk16 ();
	QCPP_DONEG();
}
void armagon_slaser1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser1 ();
	QCPP_DONEG();
}
void armagon_slaser2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser2 ();
	QCPP_DONEG();
}
void armagon_slaser3 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser3 ();
	QCPP_DONEG();
}
void armagon_slaser4 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser4 ();
	QCPP_DONEG();
}
void armagon_slaser5 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser5 ();
	QCPP_DONEG();
}
void armagon_slaser6 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser6 ();
	QCPP_DONEG();
}
void armagon_slaser7 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser7 ();
	QCPP_DONEG();
}
void armagon_slaser8 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser8 ();
	QCPP_DONEG();
}
void armagon_slaser9 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser9 ();
	QCPP_DONEG();
}
void armagon_slaser10 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser10 ();
	QCPP_DONEG();
}
void armagon_slaser11 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser11 ();
	QCPP_DONEG();
}
void armagon_slaser12 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser12 ();
	QCPP_DONEG();
}
void armagon_slaser13 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser13 ();
	QCPP_DONEG();
}
void armagon_slaser14 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser14 ();
	QCPP_DONEG();
}
void armagon_slaser15 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser15 ();
	QCPP_DONEG();
}
void armagon_slaser16 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser16 ();
	QCPP_DONEG();
}
void armagon_slaser17 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser17 ();
	QCPP_DONEG();
}
void armagon_slaser18 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser18 ();
	QCPP_DONEG();
}
void armagon_slaser19 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser19 ();
	QCPP_DONEG();
}
void armagon_slaser20 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_slaser20 ();
	QCPP_DONEG();
}
void armagon_die1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die1 ();
	QCPP_DONEG();
}
void armagon_die2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die2 ();
	QCPP_DONEG();
}
void armagon_die3 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die3 ();
	QCPP_DONEG();
}
void armagon_die4 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die4 ();
	QCPP_DONEG();
}
void armagon_die5 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die5 ();
	QCPP_DONEG();
}
void armagon_die6 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die6 ();
	QCPP_DONEG();
}
void armagon_die7 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die7 ();
	QCPP_DONEG();
}
void armagon_die8 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die8 ();
	QCPP_DONEG();
}
void armagon_die9 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die9 ();
	QCPP_DONEG();
}
void armagon_die10 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die10 ();
	QCPP_DONEG();
}
void armagon_die11 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die11 ();
	QCPP_DONEG();
}
void armagon_die12 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die12 ();
	QCPP_DONEG();
}
void armagon_die13 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die13 ();
	QCPP_DONEG();
}
void armagon_die14 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_die14 ();
	QCPP_DONEG();
}
void armagon_body_explode2 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_body_explode2 ();
	QCPP_DONEG();
}
void armagon_body_explode1 ()
{
	float *const qg = qcvm->globals;
	qc::armagon_body_explode1 ();
	QCPP_DONEG();
}
void armagon_pain ()
{
	float *const qg = qcvm->globals;
	qc::armagon_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void armagon_missile_attack ()
{
	float *const qg = qcvm->globals;
	qc::armagon_missile_attack ();
	QCPP_DONEG();
}
void armagon_repulse_attack ()
{
	float *const qg = qcvm->globals;
	qc::armagon_repulse_attack ();
	QCPP_DONEG();
}
void armagon_stand_attack ()
{
	float *const qg = qcvm->globals;
	qc::armagon_stand_attack ();
	QCPP_DONEG();
}
void ArmagonCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ArmagonCheckAttack ();
}
void monster_armagon ()
{
	float *const qg = qcvm->globals;
	qc::monster_armagon ();
	QCPP_DONEG();
}
} // namespace qct
