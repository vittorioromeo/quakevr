// hip_mon_arma.cpp -- the game code of QuakeC's hip_mon_arma.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/hip_mon_arma.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int punchangle_x = 25;
constexpr int angles_y = 20;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int armagon_launch_missile = 6570;
constexpr int armagon_launch_laser = 6571;
constexpr int armagon_turn = 6572;
constexpr int armagon_think = 6573;
constexpr int armagon_walkthink = 6574;
constexpr int armagon_overleft_think = 6575;
constexpr int armagon_overright_think = 6576;
constexpr int armagon_stand1 = 6577;
constexpr int armagon_stand2 = 6578;
constexpr int armagon_stand3 = 6579;
constexpr int armagon_stand4 = 6580;
constexpr int armagon_stand5 = 6581;
constexpr int armagon_stand6 = 6582;
constexpr int armagon_stand7 = 6583;
constexpr int armagon_stand8 = 6584;
constexpr int armagon_stand9 = 6585;
constexpr int armagon_stand10 = 6586;
constexpr int armagon_stand11 = 6587;
constexpr int armagon_stand12 = 6588;
constexpr int armagon_stand13 = 6589;
constexpr int armagon_stand14 = 6590;
constexpr int armagon_stand15 = 6591;
constexpr int armagon_stand16 = 6592;
constexpr int armagon_stand17 = 6593;
constexpr int armagon_stand18 = 6594;
constexpr int armagon_stand19 = 6595;
constexpr int armagon_stand20 = 6596;
constexpr int armagon_walk1 = 6597;
constexpr int armagon_walk2 = 6598;
constexpr int armagon_walk3 = 6599;
constexpr int armagon_walk4 = 6600;
constexpr int armagon_walk5 = 6601;
constexpr int armagon_walk6 = 6602;
constexpr int armagon_walk7 = 6603;
constexpr int armagon_walk8 = 6604;
constexpr int armagon_walk9 = 6605;
constexpr int armagon_walk10 = 6606;
constexpr int armagon_walk11 = 6607;
constexpr int armagon_walk12 = 6608;
constexpr int armagon_run1 = 6609;
constexpr int armagon_run2 = 6610;
constexpr int armagon_run3 = 6611;
constexpr int armagon_run4 = 6612;
constexpr int armagon_run5 = 6613;
constexpr int armagon_run6 = 6614;
constexpr int armagon_run7 = 6615;
constexpr int armagon_run8 = 6616;
constexpr int armagon_run9 = 6617;
constexpr int armagon_run10 = 6618;
constexpr int armagon_run11 = 6619;
constexpr int armagon_run12 = 6620;
constexpr int armagon_watk1 = 6621;
constexpr int armagon_watk2 = 6622;
constexpr int armagon_watk3 = 6623;
constexpr int armagon_watk4 = 6624;
constexpr int armagon_watk5 = 6625;
constexpr int armagon_watk6 = 6626;
constexpr int armagon_watk7 = 6627;
constexpr int armagon_watk8 = 6628;
constexpr int armagon_watk9 = 6629;
constexpr int armagon_watk10 = 6630;
constexpr int armagon_watk11 = 6631;
constexpr int armagon_watk13 = 6632;
constexpr int armagon_wlaseratk1 = 6633;
constexpr int armagon_wlaseratk2 = 6634;
constexpr int armagon_wlaseratk3 = 6635;
constexpr int armagon_wlaseratk4 = 6636;
constexpr int armagon_wlaseratk5 = 6637;
constexpr int armagon_wlaseratk6 = 6638;
constexpr int armagon_wlaseratk7 = 6639;
constexpr int armagon_wlaseratk8 = 6640;
constexpr int armagon_wlaseratk9 = 6641;
constexpr int armagon_wlaseratk10 = 6642;
constexpr int armagon_wlaseratk11 = 6643;
constexpr int armagon_wlaseratk13 = 6644;
constexpr int armagon_overleft1 = 6645;
constexpr int armagon_overleft2 = 6646;
constexpr int armagon_overleft3 = 6647;
constexpr int armagon_overleft4 = 6648;
constexpr int armagon_overleft5 = 6649;
constexpr int armagon_overleft6 = 6650;
constexpr int armagon_overleft7 = 6651;
constexpr int armagon_overleft8 = 6652;
constexpr int armagon_overleft9 = 6653;
constexpr int armagon_overleft10 = 6654;
constexpr int armagon_overleft11 = 6655;
constexpr int armagon_overleft12 = 6656;
constexpr int armagon_overleft13 = 6657;
constexpr int armagon_overleft14 = 6658;
constexpr int armagon_overleft15 = 6659;
constexpr int armagon_overright1 = 6660;
constexpr int armagon_overright2 = 6661;
constexpr int armagon_overright3 = 6662;
constexpr int armagon_overright4 = 6663;
constexpr int armagon_overright5 = 6664;
constexpr int armagon_overright6 = 6665;
constexpr int armagon_overright7 = 6666;
constexpr int armagon_overright8 = 6667;
constexpr int armagon_overright9 = 6668;
constexpr int armagon_overright10 = 6669;
constexpr int armagon_overright11 = 6670;
constexpr int armagon_overright12 = 6671;
constexpr int armagon_plant1 = 6672;
constexpr int armagon_stop1 = 6673;
constexpr int armagon_stop2 = 6674;
constexpr int armagon_satk1 = 6675;
constexpr int armagon_satk2 = 6676;
constexpr int armagon_satk3 = 6677;
constexpr int armagon_satk4 = 6678;
constexpr int armagon_satk5 = 6679;
constexpr int armagon_satk6 = 6680;
constexpr int armagon_satk7 = 6681;
constexpr int armagon_satk8 = 6682;
constexpr int armagon_satk9 = 6683;
constexpr int armagon_satk10 = 6684;
constexpr int armagon_satk11 = 6685;
constexpr int armagon_satk12 = 6686;
constexpr int armagon_satk13 = 6687;
constexpr int armagon_satk14 = 6688;
constexpr int armagon_satk15 = 6689;
constexpr int armagon_satk16 = 6690;
constexpr int armagon_slaser1 = 6691;
constexpr int armagon_slaser2 = 6692;
constexpr int armagon_slaser3 = 6693;
constexpr int armagon_slaser4 = 6694;
constexpr int armagon_slaser5 = 6695;
constexpr int armagon_slaser6 = 6696;
constexpr int armagon_slaser7 = 6697;
constexpr int armagon_slaser8 = 6698;
constexpr int armagon_slaser9 = 6699;
constexpr int armagon_slaser10 = 6700;
constexpr int armagon_slaser11 = 6701;
constexpr int armagon_slaser12 = 6702;
constexpr int armagon_slaser13 = 6703;
constexpr int armagon_slaser14 = 6704;
constexpr int armagon_slaser15 = 6705;
constexpr int armagon_slaser16 = 6706;
constexpr int armagon_slaser17 = 6707;
constexpr int armagon_slaser18 = 6708;
constexpr int armagon_slaser19 = 6709;
constexpr int armagon_slaser20 = 6710;
constexpr int armagon_die1 = 6711;
constexpr int armagon_die2 = 6712;
constexpr int armagon_die3 = 6713;
constexpr int armagon_die4 = 6714;
constexpr int armagon_die5 = 6715;
constexpr int armagon_die6 = 6716;
constexpr int armagon_die7 = 6717;
constexpr int armagon_die8 = 6718;
constexpr int armagon_die9 = 6719;
constexpr int armagon_die10 = 6720;
constexpr int armagon_die11 = 6721;
constexpr int armagon_die12 = 6722;
constexpr int armagon_die13 = 6723;
constexpr int armagon_die14 = 6724;
constexpr int armagon_body_explode2 = 6725;
constexpr int armagon_body_explode1 = 6726;
constexpr int armagon_pain = 6727;
constexpr int armagon_missile_attack = 6728;
constexpr int armagon_repulse_attack = 6729;
constexpr int armagon_stand_attack = 6730;
constexpr int ArmagonCheckAttack = 6731;
constexpr int monster_armagon = 6732;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// hip_mon_arma.qc:47
void armagon_launch_missile (float ofs, float turn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_launch_missile, 5);
	const Ent self = game::self ();
	float dist, t1;
	int missile;
	glm::vec3 src, vec, targ, ang, v0;
	// ang = self.angles;
	ang = self->angles;
	// ang_y = ang_y + self.fixangle;
	ang.y = ang.y + self->fixangle;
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
	v0 = (self->origin + glm::vec3(0.0f, 0.0f, 66.0f)) + (G->v_right * ofs);
	src = v0 + (G->v_forward * 84.0f);
	// if(!VR_AI_ShotReady(src)) { return; }
	t1 = qc::VR_AI_ShotReady(src);
	if (!QI(t1))
	{
		return;
	}
	// targ = VR_AI_Origin(self.enemy) + self.enemy.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
	targ = QV(OFS_RETURN) + E(self->enemy)->view_ofs;
	// if(skill!=0)
	if (G->skill != 0.0f)
	{
		// dist = vlen(targ-src);
		dist = qbi::vlen(targ - src);
		// targ = targ + (VR_AI_Vector(self.enemy.velocity) * (dist/1000));
		QSETV(OFS_RETURN, qc::VR_AI_Vector(E(self->enemy)->velocity));
		targ = targ + (QV(OFS_RETURN) * (dist / 1000.0f));
	}
	// vec = (targ - src);
	vec = targ - src;
	// vec = normalize(vec);
	vec = qbi::normalize(vec);
	// dist = vec*v_forward;
	dist = qdot(vec, G->v_forward);
	// if(dist<self.worldtype)
	if (dist < self->worldtype)
	{
		// vec=v_forward;
		vec = G->v_forward;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self, CHAN_WEAPON, "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(56737, "weapons/sgun1.wav"), 1.0f, G->TRUE_);
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 368992, -2.0f);
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, G->self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag(missile);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.classname = "missile";
	Ent (missile).set (&qfields::classname, game::Str (QSTR(55215, "missile")));
	// missile.velocity = vec * 1000;
	Ent (missile).set (&qfields::velocity, vec * 1000.0f);
	// missile.angles = vectoangles(vec);
	QBUILTIN(qb::vectoangles, vec);
	Ent (missile).set (&qfields::angles, QV(OFS_RETURN));
	// missile.touch = T_MissileTouch;
	Ent (missile).set (&qfields::touch, G->T_MissileTouch);
	// missile.nextthink = time + 5;
	Ent (missile).set (&qfields::nextthink, G->time + 5.0f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/missile.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(56739, "progs/missile.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, src);
	QBUILTIN(qb::setorigin, missile, src);
	// };
}

// hip_mon_arma.qc:105
void armagon_launch_laser (float ofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_launch_laser, 5);
	const Ent self = game::self ();
	float dist, t1;
	glm::vec3 src, vec, targ, ang, v0;
	// ang = self.angles;
	ang = self->angles;
	// ang_y = ang_y + self.fixangle;
	ang.y = ang.y + self->fixangle;
	// makevectors(ang);
	QBUILTIN(qb::makevectors, ang);
	// src = self.origin + '0 0 66' + v_right*ofs + v_forward*84;
	v0 = (self->origin + glm::vec3(0.0f, 0.0f, 66.0f)) + (G->v_right * ofs);
	src = v0 + (G->v_forward * 84.0f);
	// if(!VR_AI_ShotReady(src)) { return; }
	t1 = qc::VR_AI_ShotReady(src);
	if (!QI(t1))
	{
		return;
	}
	// targ = VR_AI_Origin(self.enemy) + self.enemy.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
	targ = QV(OFS_RETURN) + E(self->enemy)->view_ofs;
	// if(skill!=0)
	if (G->skill != 0.0f)
	{
		// dist = vlen(targ-src);
		dist = qbi::vlen(targ - src);
		// targ = targ + (VR_AI_Vector(self.enemy.velocity) * (dist/1000));
		QSETV(OFS_RETURN, qc::VR_AI_Vector(E(self->enemy)->velocity));
		targ = targ + (QV(OFS_RETURN) * (dist / 1000.0f));
	}
	// vec = (targ - src);
	vec = targ - src;
	// vec = normalize(vec);
	vec = qbi::normalize(vec);
	// dist = vec*v_forward;
	dist = qdot(vec, G->v_forward);
	// if(dist<self.worldtype)
	if (dist < self->worldtype)
	{
		// vec=v_forward;
		vec = G->v_forward;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// HIP_LaunchLaser(src, vec, '0 0 0', 0);
	qc::HIP_LaunchLaser(src, vec, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f);
	// };
}

// hip_mon_arma.qc:132
void armagon_turn (float angdelta, float delta)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_turn, 2);
	const Ent self = game::self ();
	float t0;
	// if(fabs(angdelta)<10)
	t0 = qbi::fabs(angdelta) < 10.0f;
	if (QI(t0))
	{
		// self.fixangle = delta;
		self.set (&qfields::fixangle, delta);
		// };
		return;
	}
	// if(angdelta > 5)
	if (angdelta > 5.0f)
	{
		// self.fixangle = self.fixangle + 9;
		self.set (&qfields::fixangle, self->fixangle + 9.0f);
		// };
		return;
	}
	// else if(angdelta < -5)
	if (angdelta < -5.0f)
	{
		// self.fixangle = self.fixangle - 9;
		self.set (&qfields::fixangle, self->fixangle - 9.0f);
		// };
		return;
	}
	// self.fixangle = delta;
	self.set (&qfields::fixangle, delta);
	// };
}

// hip_mon_arma.qc:155
void armagon_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_think, 3);
	const Ent self = game::self ();
	float delta, angdelta, r;
	int t0, t1;
	// setorigin(self.trigger_field, self.origin);
	QBUILTIN(qb::setorigin, self->trigger_field.bits (), self->origin);
	// self.trigger_field.angles = self.angles;
	Ent (self->trigger_field).set (&qfields::angles, self->angles);
	// self.trigger_field.frame = self.frame;
	Ent (self->trigger_field).set (&qfields::frame, self->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI(E(self->trigger_field)->angles.y + self->fixangle);
	QSETF(self->trigger_field, fld::angles_y, 369122, QF(t1));
	// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
	G->enemy_yaw = QBUILTINF(qb::vectoyaw, QV(OFS_RETURN) - self->origin);
	// self.ideal_yaw = enemy_yaw;
	self.set (&qfields::ideal_yaw, G->enemy_yaw);
	// delta = self.ideal_yaw - self.angles_y;
	delta = self->ideal_yaw - self->angles.y;
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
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
		self.set (&qfields::cnt, 1.0f);
	}
	// angdelta = delta-self.fixangle;
	angdelta = delta - self->fixangle;
	// armagon_turn(angdelta,delta);
	qc::armagon_turn(angdelta, delta);
	// if(self.health < 0)
	if (self->health < 0.0f)
	{
		// return;
		return;
	}
	// if(time > self.super_time)
	if (G->time > self->super_time)
	{
		// self.super_time = time + 3;
		self.set (&qfields::super_time, G->time + 3.0f);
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
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62155, "armagon/idle1.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// };
				return;
			}
			// else if(r < 0.5)
			if (r < 0.5f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle2.wav", 1, ATTN_ARMAGON);
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62156, "armagon/idle2.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// };
				return;
			}
			// else if(r < 0.75)
			if (r < 0.75f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle3.wav", 1, ATTN_ARMAGON);
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62157, "armagon/idle3.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// };
				return;
			}
			// sound(self, CHAN_VOICE, "armagon/idle4.wav", 1, ATTN_ARMAGON);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62158, "armagon/idle4.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
		}
		// };
	}
}

// hip_mon_arma.qc:199
void armagon_walkthink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walkthink, 3);
	const Ent self = game::self ();
	float delta, angdelta, r;
	int client, t0, t1;
	// setorigin(self.trigger_field, self.origin);
	QBUILTIN(qb::setorigin, self->trigger_field.bits (), self->origin);
	// self.trigger_field.angles = self.angles;
	Ent (self->trigger_field).set (&qfields::angles, self->angles);
	// self.trigger_field.frame = self.frame;
	Ent (self->trigger_field).set (&qfields::frame, self->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI(E(self->trigger_field)->angles.y + self->fixangle);
	QSETF(self->trigger_field, fld::angles_y, 369220, QF(t1));
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// delta = 0;
	delta = 0.0f;
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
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
		self.set (&qfields::cnt, 1.0f);
	}
	// angdelta = delta-self.fixangle;
	angdelta = delta - self->fixangle;
	// armagon_turn(angdelta,delta);
	qc::armagon_turn(angdelta, delta);
	// if(self.health < 0)
	if (self->health < 0.0f)
	{
		// return;
		return;
	}
	// if(time > self.super_time)
	if (G->time > self->super_time)
	{
		// self.super_time = time + 3;
		self.set (&qfields::super_time, G->time + 3.0f);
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
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62155, "armagon/idle1.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// else if(r < 0.5)
			}
			else if (r < 0.5f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle2.wav", 1, ATTN_ARMAGON);
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62156, "armagon/idle2.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// else if(r < 0.75)
			}
			else if (r < 0.75f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle3.wav", 1, ATTN_ARMAGON);
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62157, "armagon/idle3.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// else
				// sound(self, CHAN_VOICE, "armagon/idle4.wav", 1, ATTN_ARMAGON);
			}
			else
			{
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62158, "armagon/idle4.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
				// client = checkclient();
			}
		}
	}
	client = QBUILTINI(qb::checkclient);
	// if(!client)
	if (!client)
	{
		// return;  // current check entity isn't in PVS
		return;
	}
	// if(visible(client))
	t0 = QI(qc::visible(client) != 0.0f);
	if (t0)
	{
		// self.enemy = client;
		self.set (&qfields::enemy, Ent (client));
		// FoundTarget();
		qc::FoundTarget();
	}
	// };
}

// hip_mon_arma.qc:250
void armagon_overleft_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft_think, 1);
	const Ent self = game::self ();
	float delta, angdelta;
	int t1;
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// walkmove(self.angles_y, 14);
	QBUILTIN(qb::walkmove, self->angles.y, 14.0f);
	// setorigin(self.trigger_field, self.origin);
	QBUILTIN(qb::setorigin, self->trigger_field.bits (), self->origin);
	// self.trigger_field.angles = self.angles;
	Ent (self->trigger_field).set (&qfields::angles, self->angles);
	// self.trigger_field.frame = self.frame;
	Ent (self->trigger_field).set (&qfields::frame, self->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI(E(self->trigger_field)->angles.y + self->fixangle);
	QSETF(self->trigger_field, fld::angles_y, 369324, QF(t1));
	// if(self.count == 0)
	if (self->count == 0.0f)
	{
		// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
		QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
		G->enemy_yaw = QBUILTINF(qb::vectoyaw, QV(OFS_RETURN) - self->origin);
		// self.ideal_yaw = enemy_yaw;
		self.set (&qfields::ideal_yaw, G->enemy_yaw);
		// delta = self.ideal_yaw - self.angles_y - 165;
		delta = (self->ideal_yaw - self->angles.y) - 165.0f;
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
		angdelta = delta - self->fixangle;
		// else if(self.count == 1)
	}
	else
	{
		if (self->count == 1.0f)
		{
			// armagon_launch_missile(40,1);
			qc::armagon_launch_missile(40.0f, 1.0f);
			// return;
			return;
		}
		// delta = 0;
		delta = 0.0f;
		// angdelta = delta-self.fixangle;
		angdelta = delta - self->fixangle;
		// armagon_turn(angdelta,delta);
	}
	qc::armagon_turn(angdelta, delta);
	// };
}

// hip_mon_arma.qc:284
void armagon_overright_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright_think, 1);
	const Ent self = game::self ();
	float delta, angdelta;
	int t1;
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// walkmove(self.angles_y, 14);
	QBUILTIN(qb::walkmove, self->angles.y, 14.0f);
	// setorigin(self.trigger_field, self.origin);
	QBUILTIN(qb::setorigin, self->trigger_field.bits (), self->origin);
	// self.trigger_field.angles = self.angles;
	Ent (self->trigger_field).set (&qfields::angles, self->angles);
	// self.trigger_field.frame = self.frame;
	Ent (self->trigger_field).set (&qfields::frame, self->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI(E(self->trigger_field)->angles.y + self->fixangle);
	QSETF(self->trigger_field, fld::angles_y, 369384, QF(t1));
	// if(self.count == 0)
	if (self->count == 0.0f)
	{
		// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
		QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
		G->enemy_yaw = QBUILTINF(qb::vectoyaw, QV(OFS_RETURN) - self->origin);
		// self.ideal_yaw = enemy_yaw;
		self.set (&qfields::ideal_yaw, G->enemy_yaw);
		// delta = self.ideal_yaw - self.angles_y + 165;
		delta = (self->ideal_yaw - self->angles.y) + 165.0f;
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
		angdelta = delta - self->fixangle;
		// else if(self.count == 1)
	}
	else
	{
		if (self->count == 1.0f)
		{
			// armagon_launch_missile(-40,2);
			qc::armagon_launch_missile(-40.0f, 2.0f);
			// return;
			return;
		}
		// delta = 0;
		delta = 0.0f;
		// angdelta = delta-self.fixangle;
		angdelta = delta - self->fixangle;
		// armagon_turn(angdelta,delta);
	}
	qc::armagon_turn(angdelta, delta);
	// };
}

// hip_mon_arma.qc:319
void armagon_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand1, 2);
	// void()   armagon_stand1  =[ $lstand1.asc, armagon_stand2  ] {ai_stand();armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(64.0f, G->armagon_stand2);
	qc::ai_stand();
	qc::armagon_think();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:320
void armagon_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand2, 2);
	const Ent self = game::self ();
	// void()   armagon_stand2  =[ $lstand2.asc, armagon_stand3  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(65.0f, G->armagon_stand3);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:321
void armagon_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand3, 2);
	const Ent self = game::self ();
	// void()   armagon_stand3  =[ $lstand3.asc, armagon_stand4  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(66.0f, G->armagon_stand4);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:322
void armagon_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand4, 2);
	const Ent self = game::self ();
	// void()   armagon_stand4  =[ $lstand4.asc, armagon_stand5  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(67.0f, G->armagon_stand5);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:323
void armagon_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand5, 2);
	const Ent self = game::self ();
	// void()   armagon_stand5  =[ $lstand5.asc, armagon_stand6  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(68.0f, G->armagon_stand6);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:324
void armagon_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand6, 2);
	const Ent self = game::self ();
	// void()   armagon_stand6  =[ $lstand6.asc, armagon_stand7  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(69.0f, G->armagon_stand7);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:325
void armagon_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand7, 2);
	const Ent self = game::self ();
	// void()   armagon_stand7  =[ $lstand7.asc, armagon_stand8  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(70.0f, G->armagon_stand8);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:326
void armagon_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand8, 2);
	const Ent self = game::self ();
	// void()   armagon_stand8  =[ $lstand8.asc, armagon_stand9  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(71.0f, G->armagon_stand9);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:327
void armagon_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand9, 2);
	const Ent self = game::self ();
	// void()   armagon_stand9  =[ $lstand9.asc, armagon_stand10  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(72.0f, G->armagon_stand10);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:328
void armagon_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand10, 2);
	// void()   armagon_stand10  =[ $lstand10.asc, armagon_stand11  ] {ai_stand();armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(73.0f, G->armagon_stand11);
	qc::ai_stand();
	qc::armagon_think();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:329
void armagon_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand11, 2);
	const Ent self = game::self ();
	// void()   armagon_stand11  =[ $lstand11.asc, armagon_stand12  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(74.0f, G->armagon_stand12);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:330
void armagon_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand12, 2);
	const Ent self = game::self ();
	// void()   armagon_stand12  =[ $lstand12.asc, armagon_stand13  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(75.0f, G->armagon_stand13);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:331
void armagon_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand13, 2);
	const Ent self = game::self ();
	// void()   armagon_stand13  =[ $lstand13.asc, armagon_stand14  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(76.0f, G->armagon_stand14);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:332
void armagon_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand14, 2);
	const Ent self = game::self ();
	// void()   armagon_stand14  =[ $lstand14.asc, armagon_stand15  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(77.0f, G->armagon_stand15);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:333
void armagon_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand15, 2);
	const Ent self = game::self ();
	// void()   armagon_stand15  =[ $lstand15.asc, armagon_stand16  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(78.0f, G->armagon_stand16);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:334
void armagon_stand16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand16, 2);
	const Ent self = game::self ();
	// void()   armagon_stand16  =[ $lstand16.asc, armagon_stand17  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(79.0f, G->armagon_stand17);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:335
void armagon_stand17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand17, 2);
	const Ent self = game::self ();
	// void()   armagon_stand17  =[ $lstand17.asc, armagon_stand18  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(80.0f, G->armagon_stand18);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:336
void armagon_stand18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand18, 2);
	const Ent self = game::self ();
	// void()   armagon_stand18  =[ $lstand18.asc, armagon_stand19  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(81.0f, G->armagon_stand19);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:337
void armagon_stand19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand19, 2);
	const Ent self = game::self ();
	// void()   armagon_stand19  =[ $lstand19.asc, armagon_stand20  ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(82.0f, G->armagon_stand20);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:338
void armagon_stand20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand20, 2);
	// void()   armagon_stand20  =[ $lstand20.asc, armagon_stand1  ] {ai_stand();armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(83.0f, G->armagon_stand1);
	qc::ai_stand();
	qc::armagon_think();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:340
void armagon_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk1, 3);
	// void()   armagon_walk1    =[ $lwalk1.asc  , armagon_walk2    ]
	QCPP_STATE(0.0f, G->armagon_walk2);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369549, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369550, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:345
void armagon_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk2, 3);
	// void()   armagon_walk2    =[ $lwalk2.asc  , armagon_walk3    ]
	QCPP_STATE(1.0f, G->armagon_walk3);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369554, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369555, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:350
void armagon_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk3, 7);
	// void()   armagon_walk3    =[ $lwalk3.asc  , armagon_walk4    ]
	QCPP_STATE(2.0f, G->armagon_walk4);
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369563, 5, qct::sound);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369565, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369566, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:356
void armagon_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk4, 3);
	// void()   armagon_walk4    =[ $lwalk4.asc  , armagon_walk5    ]
	QCPP_STATE(3.0f, G->armagon_walk5);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369570, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369571, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:361
void armagon_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk5, 7);
	// void()   armagon_walk5    =[ $lwalk5.asc  , armagon_walk6    ]
	QCPP_STATE(4.0f, G->armagon_walk6);
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369579, 5, qct::sound);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369581, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369582, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:367
void armagon_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk6, 3);
	// void()   armagon_walk6    =[ $lwalk6.asc  , armagon_walk7    ]
	QCPP_STATE(5.0f, G->armagon_walk7);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369586, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369587, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:372
void armagon_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk7, 3);
	// void()   armagon_walk7    =[ $lwalk7.asc  , armagon_walk8    ]
	QCPP_STATE(6.0f, G->armagon_walk8);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369591, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369592, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:377
void armagon_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk8, 3);
	// void()   armagon_walk8    =[ $lwalk8.asc  , armagon_walk9    ]
	QCPP_STATE(7.0f, G->armagon_walk9);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369596, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369597, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:382
void armagon_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk9, 7);
	// void()   armagon_walk9    =[ $lwalk9.asc  , armagon_walk10    ]
	QCPP_STATE(8.0f, G->armagon_walk10);
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369605, 5, qct::sound);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369607, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369608, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:388
void armagon_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk10, 3);
	// void()   armagon_walk10    =[ $lwalk10.asc  , armagon_walk11    ]
	QCPP_STATE(9.0f, G->armagon_walk11);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369612, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369613, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:393
void armagon_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk11, 7);
	// void()   armagon_walk11    =[ $lwalk11.asc  , armagon_walk12    ]
	QCPP_STATE(10.0f, G->armagon_walk12);
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369621, 5, qct::sound);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369623, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369624, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:399
void armagon_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walk12, 3);
	// void()   armagon_walk12    =[ $lwalk12.asc  , armagon_walk1    ]
	QCPP_STATE(11.0f, G->armagon_walk1);
	// movetogoal(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_BUILTIN(369628, 1, 45); // movetogoal
	// armagon_walkthink();
	QCPP_CALL(369629, 0, qct::armagon_walkthink);
	// };
}

// hip_mon_arma.qc:405
void armagon_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run1, 2);
	// void()   armagon_run1    =[ $lwalk1.asc  , armagon_run2    ]
	QCPP_STATE(0.0f, G->armagon_run2);
	// ChangeYaw();
	QCPP_BUILTIN(369632, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369635, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369636, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:412
void armagon_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run2, 2);
	// void()   armagon_run2    =[ $lwalk2.asc  , armagon_run3    ]
	QCPP_STATE(1.0f, G->armagon_run3);
	// ChangeYaw();
	QCPP_BUILTIN(369639, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369642, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369643, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:419
void armagon_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run3, 7);
	// void()   armagon_run3    =[ $lwalk3.asc  , armagon_run4    ]
	QCPP_STATE(2.0f, G->armagon_run4);
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369651, 5, qct::sound);
	// ChangeYaw();
	QCPP_BUILTIN(369652, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369655, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369656, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:427
void armagon_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run4, 2);
	// void()   armagon_run4    =[ $lwalk4.asc  , armagon_run5    ]
	QCPP_STATE(3.0f, G->armagon_run5);
	// ChangeYaw();
	QCPP_BUILTIN(369659, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369662, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369663, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:434
void armagon_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run5, 7);
	// void()   armagon_run5    =[ $lwalk5.asc  , armagon_run6    ]
	QCPP_STATE(4.0f, G->armagon_run6);
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369671, 5, qct::sound);
	// ChangeYaw();
	QCPP_BUILTIN(369672, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369675, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369676, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:442
void armagon_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run6, 2);
	// void()   armagon_run6    =[ $lwalk6.asc  , armagon_run7    ]
	QCPP_STATE(5.0f, G->armagon_run7);
	// ChangeYaw();
	QCPP_BUILTIN(369679, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369682, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369683, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:449
void armagon_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run7, 2);
	// void()   armagon_run7    =[ $lwalk7.asc  , armagon_run8    ]
	QCPP_STATE(6.0f, G->armagon_run8);
	// ChangeYaw();
	QCPP_BUILTIN(369686, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369689, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369690, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:456
void armagon_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run8, 2);
	// void()   armagon_run8    =[ $lwalk8.asc  , armagon_run9    ]
	QCPP_STATE(7.0f, G->armagon_run9);
	// ChangeYaw();
	QCPP_BUILTIN(369693, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369696, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369697, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:463
void armagon_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run9, 7);
	// void()   armagon_run9    =[ $lwalk9.asc  , armagon_run10    ]
	QCPP_STATE(8.0f, G->armagon_run10);
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369705, 5, qct::sound);
	// ChangeYaw();
	QCPP_BUILTIN(369706, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369709, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369710, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:471
void armagon_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run10, 2);
	// void()   armagon_run10    =[ $lwalk10.asc  , armagon_run11    ]
	QCPP_STATE(9.0f, G->armagon_run11);
	// ChangeYaw();
	QCPP_BUILTIN(369713, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369716, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369717, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:478
void armagon_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run11, 7);
	// void()   armagon_run11    =[ $lwalk11.asc  , armagon_run12    ]
	QCPP_STATE(10.0f, G->armagon_run12);
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369725, 5, qct::sound);
	// ChangeYaw();
	QCPP_BUILTIN(369726, 0, 43); // ChangeYaw
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(369729, 1, qct::ai_run);
	// armagon_think();
	QCPP_CALL(369730, 0, qct::armagon_think);
	// };
}

// hip_mon_arma.qc:486
void armagon_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_run12, 2);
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
			game::self ().set (&qfields::think, G->armagon_overleft1);
			// return;
			return;
		}
		// self.think = armagon_overright1;
		game::self ().set (&qfields::think, G->armagon_overright1);
		// return;
		return;
	}
	// if(self.lefty == 1)
	if (E(G->self)->lefty == 1.0f)
	{
		// self.lefty = 0;
		game::self ().set (&qfields::lefty, 0.0f);
		// self.think = self.th_missile;
		game::self ().set (&qfields::think, E(G->self)->th_missile);
	}
	// };
}

// hip_mon_arma.qc:511
void armagon_watk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk1, 2);
	const Ent self = game::self ();
	// void()   armagon_watk1    =[ $lw0fir1.asc, armagon_watk2  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(12.0f, G->armagon_watk2);
	QCPP_BUILTIN(369772, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369775, 2, 29); // walkmove
	QCPP_CALL(369776, 0, qct::armagon_think);
}

// hip_mon_arma.qc:512
void armagon_watk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk2, 7);
	const Ent self = game::self ();
	// void()   armagon_watk2    =[ $lw0fir2.asc, armagon_watk3  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y,
	QCPP_STATE(13.0f, G->armagon_watk3);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369784, 5, qct::sound);
	QCPP_BUILTIN(369785, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369788, 2, 29); // walkmove
	QCPP_CALL(369789, 0, qct::armagon_think);
}

// hip_mon_arma.qc:513
void armagon_watk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk3, 2);
	const Ent self = game::self ();
	// void()   armagon_watk3    =[ $lw0fir3.asc, armagon_watk4  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(14.0f, G->armagon_watk4);
	QCPP_BUILTIN(369792, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369795, 2, 29); // walkmove
	QCPP_CALL(369796, 0, qct::armagon_think);
}

// hip_mon_arma.qc:514
void armagon_watk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk4, 7);
	const Ent self = game::self ();
	// void()   armagon_watk4    =[ $lw0fir4.asc, armagon_watk5  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y, 14);arm
	QCPP_STATE(15.0f, G->armagon_watk5);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369804, 5, qct::sound);
	QCPP_BUILTIN(369805, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369808, 2, 29); // walkmove
	QCPP_CALL(369809, 0, qct::armagon_think);
}

// hip_mon_arma.qc:515
void armagon_watk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk5, 2);
	const Ent self = game::self ();
	// void()   armagon_watk5    =[ $lw0fir5.asc, armagon_watk6  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(16.0f, G->armagon_watk6);
	QCPP_BUILTIN(369812, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369815, 2, 29); // walkmove
	QCPP_CALL(369816, 0, qct::armagon_think);
}

// hip_mon_arma.qc:516
void armagon_watk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk6, 2);
	const Ent self = game::self ();
	// void()   armagon_watk6    =[ $lw0fir6.asc, armagon_watk7  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_missile(40,0);};
	QCPP_STATE(17.0f, G->armagon_watk7);
	QCPP_BUILTIN(369819, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369822, 2, 29); // walkmove
	QCPP_CALL(369823, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(369826, 2, qct::armagon_launch_missile);
}

// hip_mon_arma.qc:517
void armagon_watk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk7, 2);
	const Ent self = game::self ();
	// void()   armagon_watk7    =[ $lw0fir7.asc, armagon_watk8  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(18.0f, G->armagon_watk8);
	QCPP_BUILTIN(369829, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369832, 2, 29); // walkmove
	QCPP_CALL(369833, 0, qct::armagon_think);
}

// hip_mon_arma.qc:518
void armagon_watk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk8, 7);
	const Ent self = game::self ();
	// void()   armagon_watk8    =[ $lw0fir8.asc, armagon_watk9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y,
	QCPP_STATE(19.0f, G->armagon_watk9);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369841, 5, qct::sound);
	QCPP_BUILTIN(369842, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369845, 2, 29); // walkmove
	QCPP_CALL(369846, 0, qct::armagon_think);
}

// hip_mon_arma.qc:519
void armagon_watk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk9, 2);
	const Ent self = game::self ();
	// void()   armagon_watk9    =[ $lw0fir9.asc, armagon_watk10  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(20.0f, G->armagon_watk10);
	QCPP_BUILTIN(369849, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369852, 2, 29); // walkmove
	QCPP_CALL(369853, 0, qct::armagon_think);
}

// hip_mon_arma.qc:520
void armagon_watk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk10, 7);
	const Ent self = game::self ();
	// void()   armagon_watk10    =[ $lw0fir10.asc, armagon_watk11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y, 14);
	QCPP_STATE(21.0f, G->armagon_watk11);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369861, 5, qct::sound);
	QCPP_BUILTIN(369862, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369865, 2, 29); // walkmove
	QCPP_CALL(369866, 0, qct::armagon_think);
}

// hip_mon_arma.qc:521
void armagon_watk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk11, 2);
	const Ent self = game::self ();
	// void()   armagon_watk11    =[ $lw0fir11.asc, armagon_watk13  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_missile(-40,0);};
	QCPP_STATE(22.0f, G->armagon_watk13);
	QCPP_BUILTIN(369869, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369872, 2, 29); // walkmove
	QCPP_CALL(369873, 0, qct::armagon_think);
	F(OFS_PARM0) = -40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(369876, 2, qct::armagon_launch_missile);
}

// hip_mon_arma.qc:523
void armagon_watk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_watk13, 2);
	const Ent self = game::self ();
	// void()   armagon_watk13    =[ $lw0fir12.asc, armagon_run1  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();SUB_AttackFinished (1.0);};
	QCPP_STATE(23.0f, G->armagon_run1);
	QCPP_BUILTIN(369879, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369882, 2, 29); // walkmove
	QCPP_CALL(369883, 0, qct::armagon_think);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(369885, 1, qct::SUB_AttackFinished);
}

// hip_mon_arma.qc:525
void armagon_wlaseratk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk1, 2);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk1    =[ $lw0fir1.asc, armagon_wlaseratk2  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(12.0f, G->armagon_wlaseratk2);
	QCPP_BUILTIN(369888, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369891, 2, 29); // walkmove
	QCPP_CALL(369892, 0, qct::armagon_think);
}

// hip_mon_arma.qc:526
void armagon_wlaseratk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk2, 7);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk2    =[ $lw0fir2.asc, armagon_wlaseratk3  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self
	QCPP_STATE(13.0f, G->armagon_wlaseratk3);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369900, 5, qct::sound);
	QCPP_BUILTIN(369901, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369904, 2, 29); // walkmove
	QCPP_CALL(369905, 0, qct::armagon_think);
}

// hip_mon_arma.qc:527
void armagon_wlaseratk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk3, 2);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk3    =[ $lw0fir3.asc, armagon_wlaseratk4  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(14.0f, G->armagon_wlaseratk4);
	QCPP_BUILTIN(369908, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369911, 2, 29); // walkmove
	QCPP_CALL(369912, 0, qct::armagon_think);
}

// hip_mon_arma.qc:528
void armagon_wlaseratk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk4, 7);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk4    =[ $lw0fir4.asc, armagon_wlaseratk5  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_
	QCPP_STATE(15.0f, G->armagon_wlaseratk5);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369920, 5, qct::sound);
	QCPP_BUILTIN(369921, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369924, 2, 29); // walkmove
	QCPP_CALL(369925, 0, qct::armagon_think);
}

// hip_mon_arma.qc:529
void armagon_wlaseratk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk5, 2);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk5    =[ $lw0fir5.asc, armagon_wlaseratk6  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(16.0f, G->armagon_wlaseratk6);
	QCPP_BUILTIN(369928, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369931, 2, 29); // walkmove
	QCPP_CALL(369932, 0, qct::armagon_think);
}

// hip_mon_arma.qc:530
void armagon_wlaseratk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk6, 2);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk6    =[ $lw0fir6.asc, armagon_wlaseratk7  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_laser(40);};
	QCPP_STATE(17.0f, G->armagon_wlaseratk7);
	QCPP_BUILTIN(369935, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369938, 2, 29); // walkmove
	QCPP_CALL(369939, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(369941, 1, qct::armagon_launch_laser);
}

// hip_mon_arma.qc:531
void armagon_wlaseratk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk7, 2);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk7    =[ $lw0fir7.asc, armagon_wlaseratk8  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(18.0f, G->armagon_wlaseratk8);
	QCPP_BUILTIN(369944, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369947, 2, 29); // walkmove
	QCPP_CALL(369948, 0, qct::armagon_think);
}

// hip_mon_arma.qc:532
void armagon_wlaseratk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk8, 7);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk8    =[ $lw0fir8.asc, armagon_wlaseratk9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self
	QCPP_STATE(19.0f, G->armagon_wlaseratk9);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369956, 5, qct::sound);
	QCPP_BUILTIN(369957, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369960, 2, 29); // walkmove
	QCPP_CALL(369961, 0, qct::armagon_think);
}

// hip_mon_arma.qc:533
void armagon_wlaseratk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk9, 2);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk9    =[ $lw0fir9.asc, armagon_wlaseratk10  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();};
	QCPP_STATE(20.0f, G->armagon_wlaseratk10);
	QCPP_BUILTIN(369964, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369967, 2, 29); // walkmove
	QCPP_CALL(369968, 0, qct::armagon_think);
}

// hip_mon_arma.qc:534
void armagon_wlaseratk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk10, 7);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk10    =[ $lw0fir10.asc, armagon_wlaseratk11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angl
	QCPP_STATE(21.0f, G->armagon_wlaseratk11);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(369976, 5, qct::sound);
	QCPP_BUILTIN(369977, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369980, 2, 29); // walkmove
	QCPP_CALL(369981, 0, qct::armagon_think);
}

// hip_mon_arma.qc:535
void armagon_wlaseratk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk11, 2);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk11    =[ $lw0fir11.asc, armagon_wlaseratk13  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_laser(-40);};
	QCPP_STATE(22.0f, G->armagon_wlaseratk13);
	QCPP_BUILTIN(369984, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369987, 2, 29); // walkmove
	QCPP_CALL(369988, 0, qct::armagon_think);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(369990, 1, qct::armagon_launch_laser);
}

// hip_mon_arma.qc:537
void armagon_wlaseratk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_wlaseratk13, 2);
	const Ent self = game::self ();
	// void()   armagon_wlaseratk13    =[ $lw0fir12.asc, armagon_run1  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();SUB_AttackFinished (1.0);};
	QCPP_STATE(23.0f, G->armagon_run1);
	QCPP_BUILTIN(369993, 0, 43); // ChangeYaw
	F(OFS_PARM0) = self->angles.y;
	F(OFS_PARM1) = 14.0f;
	QCPP_BUILTIN(369996, 2, 29); // walkmove
	QCPP_CALL(369997, 0, qct::armagon_think);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(369999, 1, qct::SUB_AttackFinished);
}

// hip_mon_arma.qc:539
void armagon_overleft1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft1, 4);
	const Ent self = game::self ();
	// void()   armagon_overleft1    =[ $lw1fir1.asc, armagon_overleft2  ] {self.count=0;armagon_overleft_think();};
	QCPP_STATE(25.0f, G->armagon_overleft2);
	self.set (&qfields::count, 0.0f);
	qc::armagon_overleft_think();
}

// hip_mon_arma.qc:540
void armagon_overleft2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft2, 2);
	// void()   armagon_overleft2    =[ $lw1fir2.asc, armagon_overleft3  ] {armagon_overleft_think();};
	QCPP_STATE(26.0f, G->armagon_overleft3);
	QCPP_CALL(370007, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:541
void armagon_overleft3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft3, 7);
	// void()   armagon_overleft3    =[ $lw1fir3.asc, armagon_overleft4  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overleft_think();};
	QCPP_STATE(27.0f, G->armagon_overleft4);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370015, 5, qct::sound);
	QCPP_CALL(370016, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:542
void armagon_overleft4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft4, 2);
	// void()   armagon_overleft4    =[ $lw1fir4.asc, armagon_overleft5  ] {armagon_overleft_think();};
	QCPP_STATE(28.0f, G->armagon_overleft5);
	QCPP_CALL(370019, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:543
void armagon_overleft5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft5, 7);
	// void()   armagon_overleft5    =[ $lw1fir5.asc, armagon_overleft6  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_overleft_think();};
	QCPP_STATE(29.0f, G->armagon_overleft6);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370027, 5, qct::sound);
	QCPP_CALL(370028, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:544
void armagon_overleft6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft6, 2);
	// void()   armagon_overleft6    =[ $lw1fir6.asc, armagon_overleft7  ] {armagon_overleft_think();};
	QCPP_STATE(30.0f, G->armagon_overleft7);
	QCPP_CALL(370031, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:545
void armagon_overleft7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft7, 2);
	// void()   armagon_overleft7    =[ $lw1fir7.asc, armagon_overleft8  ] {armagon_overleft_think();};
	QCPP_STATE(31.0f, G->armagon_overleft8);
	QCPP_CALL(370034, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:546
void armagon_overleft8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft8, 7);
	// void()   armagon_overleft8    =[ $lw1fir8.asc, armagon_overleft9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overleft_think();};
	QCPP_STATE(32.0f, G->armagon_overleft9);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370042, 5, qct::sound);
	QCPP_CALL(370043, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:547
void armagon_overleft9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft9, 2);
	// void()   armagon_overleft9    =[ $lw1fir9.asc, armagon_overleft10  ] {armagon_overleft_think();};
	QCPP_STATE(33.0f, G->armagon_overleft10);
	QCPP_CALL(370046, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:548
void armagon_overleft10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft10, 7);
	// void()   armagon_overleft10    =[ $lw1fir10.asc, armagon_overleft11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_overleft_think();};
	QCPP_STATE(34.0f, G->armagon_overleft11);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370054, 5, qct::sound);
	QCPP_CALL(370055, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:549
void armagon_overleft11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft11, 4);
	const Ent self = game::self ();
	// void()   armagon_overleft11    =[ $lw1fir11.asc, armagon_overleft12  ] {self.count=1;armagon_overleft_think();};
	QCPP_STATE(35.0f, G->armagon_overleft12);
	self.set (&qfields::count, 1.0f);
	qc::armagon_overleft_think();
}

// hip_mon_arma.qc:550
void armagon_overleft12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft12, 4);
	const Ent self = game::self ();
	// void()   armagon_overleft12    =[ $lw1fir12.asc, armagon_overleft13  ] {self.count=2;armagon_overleft_think();};
	QCPP_STATE(36.0f, G->armagon_overleft13);
	self.set (&qfields::count, 2.0f);
	qc::armagon_overleft_think();
}

// hip_mon_arma.qc:551
void armagon_overleft13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft13, 2);
	// void()   armagon_overleft13    =[ $lw1fir13.asc, armagon_overleft14  ] {armagon_overleft_think();};
	QCPP_STATE(37.0f, G->armagon_overleft14);
	QCPP_CALL(370068, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:552
void armagon_overleft14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft14, 2);
	// void()   armagon_overleft14    =[ $lw1fir14.asc, armagon_overleft15  ] {armagon_overleft_think();};
	QCPP_STATE(38.0f, G->armagon_overleft15);
	QCPP_CALL(370071, 0, qct::armagon_overleft_think);
}

// hip_mon_arma.qc:553
void armagon_overleft15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft15, 2);
	// void()   armagon_overleft15    =[ $lw1fir15.asc, armagon_run1  ] {armagon_overleft_think();SUB_AttackFinished (1.0);};
	QCPP_STATE(39.0f, G->armagon_run1);
	QCPP_CALL(370074, 0, qct::armagon_overleft_think);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(370076, 1, qct::SUB_AttackFinished);
}

// hip_mon_arma.qc:555
void armagon_overright1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright1, 4);
	const Ent self = game::self ();
	// void()   armagon_overright1    =[ $lw2fir1.asc, armagon_overright2  ] {self.count=0;armagon_overright_think();};
	QCPP_STATE(40.0f, G->armagon_overright2);
	self.set (&qfields::count, 0.0f);
	qc::armagon_overright_think();
}

// hip_mon_arma.qc:556
void armagon_overright2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright2, 2);
	// void()   armagon_overright2    =[ $lw2fir2.asc, armagon_overright3  ] {armagon_overright_think();};
	QCPP_STATE(41.0f, G->armagon_overright3);
	QCPP_CALL(370084, 0, qct::armagon_overright_think);
}

// hip_mon_arma.qc:557
void armagon_overright3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright3, 7);
	// void()   armagon_overright3    =[ $lw2fir3.asc, armagon_overright4  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overright_think()
	QCPP_STATE(42.0f, G->armagon_overright4);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370092, 5, qct::sound);
	QCPP_CALL(370093, 0, qct::armagon_overright_think);
}

// hip_mon_arma.qc:558
void armagon_overright4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright4, 2);
	// void()   armagon_overright4    =[ $lw2fir4.asc, armagon_overright5  ] {armagon_overright_think();};
	QCPP_STATE(43.0f, G->armagon_overright5);
	QCPP_CALL(370096, 0, qct::armagon_overright_think);
}

// hip_mon_arma.qc:559
void armagon_overright5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright5, 7);
	const Ent self = game::self ();
	// void()   armagon_overright5    =[ $lw2fir5.asc, armagon_overright6  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);self.count=1;armagon_overright_th
	QCPP_STATE(44.0f, G->armagon_overright6);
	qc::sound(G->self.ofs (), 6.0f, QSTR(62160, "armagon/footfall.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
	self.set (&qfields::count, 1.0f);
	qc::armagon_overright_think();
}

// hip_mon_arma.qc:560
void armagon_overright6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright6, 4);
	const Ent self = game::self ();
	// void()   armagon_overright6    =[ $lw2fir6.asc, armagon_overright7  ] {self.count=2;armagon_overright_think();};
	QCPP_STATE(45.0f, G->armagon_overright7);
	self.set (&qfields::count, 2.0f);
	qc::armagon_overright_think();
}

// hip_mon_arma.qc:561
void armagon_overright7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright7, 2);
	// void()   armagon_overright7    =[ $lw2fir7.asc, armagon_overright8  ] {armagon_overright_think();};
	QCPP_STATE(46.0f, G->armagon_overright8);
	QCPP_CALL(370115, 0, qct::armagon_overright_think);
}

// hip_mon_arma.qc:562
void armagon_overright8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright8, 7);
	// void()   armagon_overright8    =[ $lw2fir8.asc, armagon_overright9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overright_think()
	QCPP_STATE(47.0f, G->armagon_overright9);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 7.0f;
	I(OFS_PARM2) = QSTR(62159, "armagon/servo.wav");
	F(OFS_PARM3) = G->cVR_Forcegrab_AfterFoe;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370123, 5, qct::sound);
	QCPP_CALL(370124, 0, qct::armagon_overright_think);
}

// hip_mon_arma.qc:563
void armagon_overright9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright9, 2);
	// void()   armagon_overright9    =[ $lw2fir9.asc, armagon_overright10  ] {armagon_overright_think();};
	QCPP_STATE(48.0f, G->armagon_overright10);
	QCPP_CALL(370127, 0, qct::armagon_overright_think);
}

// hip_mon_arma.qc:564
void armagon_overright10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright10, 7);
	// void()   armagon_overright10    =[ $lw2fir10.asc, armagon_overright11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_overright_think();};
	QCPP_STATE(49.0f, G->armagon_overright11);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370135, 5, qct::sound);
	QCPP_CALL(370136, 0, qct::armagon_overright_think);
}

// hip_mon_arma.qc:565
void armagon_overright11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright11, 2);
	// void()   armagon_overright11    =[ $lw2fir11.asc, armagon_overright12  ] {armagon_overright_think();};
	QCPP_STATE(50.0f, G->armagon_overright12);
	QCPP_CALL(370139, 0, qct::armagon_overright_think);
}

// hip_mon_arma.qc:566
void armagon_overright12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright12, 2);
	// void()   armagon_overright12    =[ $lw2fir12.asc, armagon_run1  ] {armagon_overright_think();SUB_AttackFinished (1.0);};
	QCPP_STATE(51.0f, G->armagon_run1);
	QCPP_CALL(370142, 0, qct::armagon_overright_think);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(370144, 1, qct::SUB_AttackFinished);
}

// hip_mon_arma.qc:568
void armagon_plant1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_plant1, 2);
	// void()   armagon_plant1  =[ $lstand1.asc, armagon_plant1  ] {armagon_stand_attack();armagon_think();};
	QCPP_STATE(64.0f, G->armagon_plant1);
	QCPP_CALL(370147, 0, qct::armagon_stand_attack);
	QCPP_CALL(370148, 0, qct::armagon_think);
}

// hip_mon_arma.qc:570
void armagon_stop1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stop1, 2);
	// void()   armagon_stop1  =[ $tranl1.asc, armagon_stop2  ] {armagon_think();};
	QCPP_STATE(84.0f, G->armagon_stop2);
	QCPP_CALL(370151, 0, qct::armagon_think);
}

// hip_mon_arma.qc:571
void armagon_stop2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stop2, 7);
	// void()   armagon_stop2  =[ $tranl2.asc, armagon_plant1  ] {sound(self, 6, "armagon/footfall.wav",1,ATTN_ARMAGON);armagon_think();};
	QCPP_STATE(85.0f, G->armagon_plant1);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370159, 5, qct::sound);
	QCPP_CALL(370160, 0, qct::armagon_think);
}

// hip_mon_arma.qc:575
void armagon_satk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk1, 2);
	// void()   armagon_satk1    =[ $lsfire1.asc, armagon_satk2  ] {armagon_think();};
	QCPP_STATE(52.0f, G->armagon_satk2);
	QCPP_CALL(370163, 0, qct::armagon_think);
}

// hip_mon_arma.qc:576
void armagon_satk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk2, 2);
	// void()   armagon_satk2    =[ $lsfire2.asc, armagon_satk3  ] {armagon_think();};
	QCPP_STATE(53.0f, G->armagon_satk3);
	QCPP_CALL(370166, 0, qct::armagon_think);
}

// hip_mon_arma.qc:577
void armagon_satk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk3, 2);
	// void()   armagon_satk3    =[ $lsfire3.asc, armagon_satk4  ] {armagon_think();};
	QCPP_STATE(54.0f, G->armagon_satk4);
	QCPP_CALL(370169, 0, qct::armagon_think);
}

// hip_mon_arma.qc:578
void armagon_satk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk4, 2);
	// void()   armagon_satk4    =[ $lsfire4.asc, armagon_satk5  ] {armagon_think();};
	QCPP_STATE(55.0f, G->armagon_satk5);
	QCPP_CALL(370172, 0, qct::armagon_think);
}

// hip_mon_arma.qc:579
void armagon_satk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk5, 2);
	// void()   armagon_satk5    =[ $lsfire5.asc, armagon_satk6  ] {armagon_think();};
	QCPP_STATE(56.0f, G->armagon_satk6);
	QCPP_CALL(370175, 0, qct::armagon_think);
}

// hip_mon_arma.qc:580
void armagon_satk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk6, 7);
	// void()   armagon_satk6    =[ $lsfire6.asc, armagon_satk7  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_think();};
	QCPP_STATE(57.0f, G->armagon_satk7);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370183, 5, qct::sound);
	QCPP_CALL(370184, 0, qct::armagon_think);
}

// hip_mon_arma.qc:581
void armagon_satk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk7, 2);
	// void()   armagon_satk7    =[ $lsfire7.asc, armagon_satk8  ] {armagon_think();};
	QCPP_STATE(58.0f, G->armagon_satk8);
	QCPP_CALL(370187, 0, qct::armagon_think);
}

// hip_mon_arma.qc:582
void armagon_satk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk8, 2);
	// void()   armagon_satk8    =[ $lsfire8.asc, armagon_satk9  ] {armagon_think();};
	QCPP_STATE(59.0f, G->armagon_satk9);
	QCPP_CALL(370190, 0, qct::armagon_think);
}

// hip_mon_arma.qc:583
void armagon_satk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk9, 2);
	// void()   armagon_satk9    =[ $lsfire9.asc, armagon_satk10 ] {armagon_think();armagon_launch_missile(40,0);armagon_launch_missile(-40,0);};
	QCPP_STATE(60.0f, G->armagon_satk10);
	QCPP_CALL(370193, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370196, 2, qct::armagon_launch_missile);
	F(OFS_PARM0) = -40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370199, 2, qct::armagon_launch_missile);
}

// hip_mon_arma.qc:584
void armagon_satk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk10, 2);
	// void()   armagon_satk10   =[ $lsfire10.asc, armagon_satk11 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_satk11);
	QCPP_CALL(370202, 0, qct::armagon_think);
}

// hip_mon_arma.qc:585
void armagon_satk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk11, 2);
	// void()   armagon_satk11   =[ $lsfire9.asc, armagon_satk12 ] {armagon_think();armagon_launch_missile(40,0);armagon_launch_missile(-40,0);};
	QCPP_STATE(60.0f, G->armagon_satk12);
	QCPP_CALL(370205, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370208, 2, qct::armagon_launch_missile);
	F(OFS_PARM0) = -40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370211, 2, qct::armagon_launch_missile);
}

// hip_mon_arma.qc:586
void armagon_satk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk12, 2);
	// void()   armagon_satk12   =[ $lsfire10.asc, armagon_satk13 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_satk13);
	QCPP_CALL(370214, 0, qct::armagon_think);
}

// hip_mon_arma.qc:587
void armagon_satk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk13, 2);
	// void()   armagon_satk13   =[ $lsfire9.asc, armagon_satk14 ] {armagon_think();armagon_launch_missile(40,0);armagon_launch_missile(-40,0);};
	QCPP_STATE(60.0f, G->armagon_satk14);
	QCPP_CALL(370217, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370220, 2, qct::armagon_launch_missile);
	F(OFS_PARM0) = -40.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(370223, 2, qct::armagon_launch_missile);
}

// hip_mon_arma.qc:588
void armagon_satk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk14, 2);
	// void()   armagon_satk14   =[ $lsfire10.asc, armagon_satk15 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_satk15);
	QCPP_CALL(370226, 0, qct::armagon_think);
}

// hip_mon_arma.qc:589
void armagon_satk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk15, 2);
	// void()   armagon_satk15   =[ $lsfire11.asc, armagon_satk16 ] {armagon_think();};
	QCPP_STATE(62.0f, G->armagon_satk16);
	QCPP_CALL(370229, 0, qct::armagon_think);
}

// hip_mon_arma.qc:590
void armagon_satk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_satk16, 2);
	// void()   armagon_satk16   =[ $lsfire12.asc, armagon_plant1   ] {armagon_think();SUB_AttackFinished (0.3);};
	QCPP_STATE(63.0f, G->armagon_plant1);
	QCPP_CALL(370232, 0, qct::armagon_think);
	F(OFS_PARM0) = 0.300000012f;
	QCPP_CALL(370234, 1, qct::SUB_AttackFinished);
}

// hip_mon_arma.qc:592
void armagon_slaser1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser1, 2);
	// void()   armagon_slaser1    =[ $lsfire1.asc, armagon_slaser2  ] {armagon_think();};
	QCPP_STATE(52.0f, G->armagon_slaser2);
	QCPP_CALL(370237, 0, qct::armagon_think);
}

// hip_mon_arma.qc:593
void armagon_slaser2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser2, 2);
	// void()   armagon_slaser2    =[ $lsfire2.asc, armagon_slaser3  ] {armagon_think();};
	QCPP_STATE(53.0f, G->armagon_slaser3);
	QCPP_CALL(370240, 0, qct::armagon_think);
}

// hip_mon_arma.qc:594
void armagon_slaser3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser3, 2);
	// void()   armagon_slaser3    =[ $lsfire3.asc, armagon_slaser4  ] {armagon_think();};
	QCPP_STATE(54.0f, G->armagon_slaser4);
	QCPP_CALL(370243, 0, qct::armagon_think);
}

// hip_mon_arma.qc:595
void armagon_slaser4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser4, 2);
	// void()   armagon_slaser4    =[ $lsfire4.asc, armagon_slaser5  ] {armagon_think();};
	QCPP_STATE(55.0f, G->armagon_slaser5);
	QCPP_CALL(370246, 0, qct::armagon_think);
}

// hip_mon_arma.qc:596
void armagon_slaser5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser5, 2);
	// void()   armagon_slaser5    =[ $lsfire5.asc, armagon_slaser6  ] {armagon_think();};
	QCPP_STATE(56.0f, G->armagon_slaser6);
	QCPP_CALL(370249, 0, qct::armagon_think);
}

// hip_mon_arma.qc:597
void armagon_slaser6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser6, 7);
	// void()   armagon_slaser6    =[ $lsfire6.asc, armagon_slaser7  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_think();};
	QCPP_STATE(57.0f, G->armagon_slaser7);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(62160, "armagon/footfall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(370257, 5, qct::sound);
	QCPP_CALL(370258, 0, qct::armagon_think);
}

// hip_mon_arma.qc:598
void armagon_slaser7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser7, 2);
	// void()   armagon_slaser7    =[ $lsfire7.asc, armagon_slaser8  ] {armagon_think();};
	QCPP_STATE(58.0f, G->armagon_slaser8);
	QCPP_CALL(370261, 0, qct::armagon_think);
}

// hip_mon_arma.qc:599
void armagon_slaser8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser8, 2);
	// void()   armagon_slaser8    =[ $lsfire8.asc, armagon_slaser9  ] {armagon_think();};
	QCPP_STATE(59.0f, G->armagon_slaser9);
	QCPP_CALL(370264, 0, qct::armagon_think);
}

// hip_mon_arma.qc:600
void armagon_slaser9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser9, 2);
	// void()   armagon_slaser9    =[ $lsfire9.asc, armagon_slaser10 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	QCPP_STATE(60.0f, G->armagon_slaser10);
	QCPP_CALL(370267, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(370269, 1, qct::armagon_launch_laser);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(370271, 1, qct::armagon_launch_laser);
}

// hip_mon_arma.qc:601
void armagon_slaser10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser10, 2);
	// void()   armagon_slaser10   =[ $lsfire10.asc, armagon_slaser11 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_slaser11);
	QCPP_CALL(370274, 0, qct::armagon_think);
}

// hip_mon_arma.qc:602
void armagon_slaser11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser11, 2);
	// void()   armagon_slaser11    =[ $lsfire9.asc, armagon_slaser12 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	QCPP_STATE(60.0f, G->armagon_slaser12);
	QCPP_CALL(370277, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(370279, 1, qct::armagon_launch_laser);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(370281, 1, qct::armagon_launch_laser);
}

// hip_mon_arma.qc:603
void armagon_slaser12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser12, 2);
	// void()   armagon_slaser12   =[ $lsfire10.asc, armagon_slaser13 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_slaser13);
	QCPP_CALL(370284, 0, qct::armagon_think);
}

// hip_mon_arma.qc:604
void armagon_slaser13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser13, 2);
	// void()   armagon_slaser13    =[ $lsfire9.asc, armagon_slaser14 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	QCPP_STATE(60.0f, G->armagon_slaser14);
	QCPP_CALL(370287, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(370289, 1, qct::armagon_launch_laser);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(370291, 1, qct::armagon_launch_laser);
}

// hip_mon_arma.qc:605
void armagon_slaser14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser14, 2);
	// void()   armagon_slaser14   =[ $lsfire10.asc, armagon_slaser15 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_slaser15);
	QCPP_CALL(370294, 0, qct::armagon_think);
}

// hip_mon_arma.qc:606
void armagon_slaser15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser15, 2);
	// void()   armagon_slaser15    =[ $lsfire9.asc, armagon_slaser16 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	QCPP_STATE(60.0f, G->armagon_slaser16);
	QCPP_CALL(370297, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(370299, 1, qct::armagon_launch_laser);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(370301, 1, qct::armagon_launch_laser);
}

// hip_mon_arma.qc:607
void armagon_slaser16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser16, 2);
	// void()   armagon_slaser16   =[ $lsfire10.asc, armagon_slaser17 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_slaser17);
	QCPP_CALL(370304, 0, qct::armagon_think);
}

// hip_mon_arma.qc:608
void armagon_slaser17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser17, 2);
	// void()   armagon_slaser17    =[ $lsfire9.asc, armagon_slaser18 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	QCPP_STATE(60.0f, G->armagon_slaser18);
	QCPP_CALL(370307, 0, qct::armagon_think);
	F(OFS_PARM0) = 40.0f;
	QCPP_CALL(370309, 1, qct::armagon_launch_laser);
	F(OFS_PARM0) = -40.0f;
	QCPP_CALL(370311, 1, qct::armagon_launch_laser);
}

// hip_mon_arma.qc:609
void armagon_slaser18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser18, 2);
	// void()   armagon_slaser18   =[ $lsfire10.asc, armagon_slaser19 ] {armagon_think();};
	QCPP_STATE(61.0f, G->armagon_slaser19);
	QCPP_CALL(370314, 0, qct::armagon_think);
}

// hip_mon_arma.qc:610
void armagon_slaser19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser19, 2);
	// void()   armagon_slaser19   =[ $lsfire11.asc, armagon_slaser20 ] {armagon_think();};
	QCPP_STATE(62.0f, G->armagon_slaser20);
	QCPP_CALL(370317, 0, qct::armagon_think);
}

// hip_mon_arma.qc:611
void armagon_slaser20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_slaser20, 2);
	// void()   armagon_slaser20   =[ $lsfire12.asc, armagon_plant1   ] {armagon_think();SUB_AttackFinished (0.3);};
	QCPP_STATE(63.0f, G->armagon_plant1);
	QCPP_CALL(370320, 0, qct::armagon_think);
	F(OFS_PARM0) = 0.300000012f;
	QCPP_CALL(370322, 1, qct::SUB_AttackFinished);
}

// hip_mon_arma.qc:615
void armagon_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die1, 2);
	const Ent self = game::self ();
	// void()   armagon_die1    =[ $tranl1.asc, armagon_die2    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(84.0f, G->armagon_die2);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:616
void armagon_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die2, 2);
	const Ent self = game::self ();
	// void()   armagon_die2    =[ $tranl2.asc, armagon_die3    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(85.0f, G->armagon_die3);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:617
void armagon_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die3, 2);
	const Ent self = game::self ();
	// void()   armagon_die3    =[ $ldie1.asc, armagon_die4    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(86.0f, G->armagon_die4);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:618
void armagon_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die4, 2);
	const Ent self = game::self ();
	// void()   armagon_die4    =[ $ldie2.asc, armagon_die5    ]
	QCPP_STATE(87.0f, G->armagon_die5);
	// armagon_think();
	qc::armagon_think();
	// multi_explosion(self.origin + '0 0 48', 48, 10, 6, 0.3, 0.3);
	qc::multi_explosion(self->origin + glm::vec3(0.0f, 0.0f, 48.0f), 48.0f, 10.0f, 6.0f, 0.300000012f, 0.300000012f);
	// sound(self, CHAN_AUTO, "armagon/death.wav", 1, ATTN_NONE);
	qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(62161, "armagon/death.wav"), 1.0f, G->cVR_OffHand);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// };
}

// hip_mon_arma.qc:625
void armagon_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die5, 2);
	const Ent self = game::self ();
	// void()   armagon_die5    =[ $ldie3.asc, armagon_die6    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(88.0f, G->armagon_die6);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:626
void armagon_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die6, 2);
	const Ent self = game::self ();
	// void()   armagon_die6    =[ $ldie4.asc, armagon_die7    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(89.0f, G->armagon_die7);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:627
void armagon_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die7, 2);
	const Ent self = game::self ();
	// void()   armagon_die7    =[ $ldie5.asc, armagon_die8    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(90.0f, G->armagon_die8);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:628
void armagon_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die8, 2);
	const Ent self = game::self ();
	// void()   armagon_die8    =[ $ldie6.asc, armagon_die9    ]
	QCPP_STATE(91.0f, G->armagon_die9);
	// armagon_think();
	qc::armagon_think();
	// self.nextthink = time + 2;
	self.set (&qfields::nextthink, G->time + 2.0f);
	// };
}

// hip_mon_arma.qc:633
void armagon_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die9, 2);
	const Ent self = game::self ();
	// void()   armagon_die9    =[ $ldie7.asc, armagon_die10    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(92.0f, G->armagon_die10);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:634
void armagon_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die10, 2);
	const Ent self = game::self ();
	// void()   armagon_die10    =[ $ldie8.asc, armagon_die11    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(93.0f, G->armagon_die11);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:635
void armagon_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die11, 2);
	const Ent self = game::self ();
	// void()   armagon_die11    =[ $ldie9.asc, armagon_die12    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(94.0f, G->armagon_die12);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:636
void armagon_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die12, 2);
	const Ent self = game::self ();
	// void()   armagon_die12    =[ $ldie10.asc, armagon_die13    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(95.0f, G->armagon_die13);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:637
void armagon_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die13, 2);
	const Ent self = game::self ();
	// void()   armagon_die13    =[ $ldie11.asc, armagon_die14    ] {armagon_think();self.nextthink = time + 0.2;};
	QCPP_STATE(96.0f, G->armagon_die14);
	qc::armagon_think();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:638
void armagon_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_die14, 2);
	const Ent self = game::self ();
	int body;
	// void()   armagon_die14    =[ $ldie12.asc, armagon_die14    ]
	QCPP_STATE(97.0f, G->armagon_die14);
	// armagon_think();
	qc::armagon_think();
	// multi_explosion(self.origin + '0 0 80', 20, 10, 3, 0.1, 0.5);
	qc::multi_explosion(self->origin + glm::vec3(0.0f, 0.0f, 80.0f), 20.0f, 10.0f, 3.0f, 0.100000001f, 0.5f);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setsize(self, '-32 -32 -24', '32 32 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-32.0f, -32.0f, -24.0f), glm::vec3(32.0f, 32.0f, 32.0f));
	// self.flags = 0;
	self.set (&qfields::flags, 0.0f);
	// self.gorging = TRUE;
	self.set (&qfields::gorging, G->TRUE_);
	// self.wait = time + 5;
	self.set (&qfields::wait, G->time + 5.0f);
	// body = self.trigger_field;
	body = self->trigger_field.ofs ();
	// body.nextthink = -1;
	Ent (body).set (&qfields::nextthink, -1.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// body.takedamage = DAMAGE_NO;
	Ent (body).set (&qfields::takedamage, 0.0f);
	// body.solid = SOLID_NOT;
	Ent (body).set (&qfields::solid, 0.0f);
	// body.think = armagon_body_explode1;
	Ent (body).set (&qfields::think, G->armagon_body_explode1);
	// body.nextthink = time + 0.1;
	Ent (body).set (&qfields::nextthink, G->time + 0.100000001f);
	// body.gorging = TRUE;
	Ent (body).set (&qfields::gorging, G->TRUE_);
	// };
}

// hip_mon_arma.qc:667
void armagon_body_explode2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_body_explode2, 6);
	const Ent self = game::self ();
	// sound(self , CHAN_AUTO, "misc/longexpl.wav", 1, ATTN_ARMAGON);
	qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(61175, "misc/longexpl.wav"), 1.0f, G->cVR_Forcegrab_AfterFoe);
	// self.think = armagon_body_explode2;
	self.set (&qfields::think, G->armagon_body_explode2);
	// ThrowGib("progs/gib1.mdl", -200);
	qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), -200.0f);
	// ThrowGib("progs/gib2.mdl", -200);
	qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), -200.0f);
	// ThrowGib("progs/gib3.mdl", -200);
	qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), -200.0f);
	// ThrowGib("progs/gib1.mdl", -200);
	qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), -200.0f);
	// ThrowGib("progs/gib2.mdl", -200);
	qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), -200.0f);
	// ThrowGib("progs/gib3.mdl", -200);
	qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), -200.0f);
	// ThrowGib("progs/gib1.mdl", -200);
	qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), -200.0f);
	// ThrowGib("progs/gib2.mdl", -200);
	qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), -200.0f);
	// ThrowGib("progs/gib3.mdl", -200);
	qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), -200.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self, "progs/s_explod.spr");
	QBUILTIN(qb::setmodel, G->self, QSTR(57005, "progs/s_explod.spr"));
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// s_explode1();
	qc::s_explode1();
	// };
}

// hip_mon_arma.qc:687
void armagon_body_explode1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_body_explode1, 8);
	const Ent self = game::self ();
	// self.think = armagon_body_explode1;
	self.set (&qfields::think, G->armagon_body_explode1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if(self.cnt == 0)
	if (self->cnt == 0.0f)
	{
		// self.count = 0;
		self.set (&qfields::count, 0.0f);
	}
	// if(self.cnt < 25)
	if (self->cnt < 25.0f)
	{
		// if(self.cnt > self.count)
		if (self->cnt > self->count)
		{
			// ThrowGib("progs/gib1.mdl", -100);
			qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), -100.0f);
			// ThrowGib("progs/gib2.mdl", -100);
			qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), -100.0f);
			// ThrowGib("progs/gib3.mdl", -100);
			qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), -100.0f);
			// self.count = self.cnt + 1;
			self.set (&qfields::count, self->cnt + 1.0f);
		}
		// self.cnt = self.cnt + 1;
		self.set (&qfields::cnt, self->cnt + 1.0f);
		// };
		return;
	}
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// self.think = armagon_body_explode2;
	self.set (&qfields::think, G->armagon_body_explode2);
	// };
}

// hip_mon_arma.qc:714
void armagon_pain (int, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_pain, 3);
	const Ent self = game::self ();
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;        // allready dying, don't go into pain frame
		return;
	}
	// if(damage < 25)
	if (damage < 25.0f)
	{
		// return;
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// self.pain_finished = time + 2;
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// sound(self, CHAN_VOICE, "armagon/pain.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62162, "armagon/pain.wav"), 1.0f, G->TRUE_);
	// };
}

// hip_mon_arma.qc:730
void armagon_missile_attack ()
{
	const FnFrame frame (fnum::armagon_missile_attack, 1);
	bool t0;
	// if(random()<0.5)
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		// armagon_watk1();
		qc::armagon_watk1();
		// };
		return;
	}
	// armagon_wlaseratk1();
	qc::armagon_wlaseratk1();
	// };
}

// hip_mon_arma.qc:739
void armagon_repulse_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_repulse_attack, 1);
	float t1 = F(86279); // (read before written on a path: the VM's slot)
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
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(62163, "armagon/repel.wav"), 1.0f, G->TRUE_);
		// self.state = 1;
		game::self ().set (&qfields::state, 1.0f);
		// return;
		return;
	}
	// else if(self.state == 1)
	if (E(G->self)->state == 1.0f)
	{
		// head = findradius(self.origin, 300);
		head = QBUILTINI(qb::findradius, E(G->self)->origin, 300.0f);
		// while(head)
		for (;;)
		{
			frame.loop (1);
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
					Ent (head).set (&qfields::velocity, E(head)->velocity + (dir * 1500.0f));
				}
				// head = head.chain;
			}
			head = E(head)->chain.ofs ();
		}
		// }
		// T_RadiusDamage(self, self, 60, self);
		qc::T_RadiusDamage(G->self.ofs (), G->self.ofs (), 60.0f, G->self.ofs ());
		// self.state = 0;
		game::self ().set (&qfields::state, 0.0f);
		// SUB_AttackFinished (0.1);
		qc::SUB_AttackFinished(0.100000001f);
	}
	// };
}

// hip_mon_arma.qc:776
void armagon_stand_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand_attack, 5);
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	float ternary;
	int t0;
	glm::vec3 spot1, spot2;
	// spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// spot2 = VR_AI_Origin(self.enemy) + self.enemy.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(E(G->self)->enemy.bits ())));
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
		t1 = !qc::VR_Lean_Clear(QI(E(G->self)->enemy.bits ()));
	}
	if (QF(t0) && t1)
	{
		// armagon_run1();
		qc::armagon_run1();
		// return;
		return;
	}
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// armagon_run1();
		qc::armagon_run1();
		// return;
		return;
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return;
		return;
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
		t1 = QCPP_SEQ(E(E(G->self)->enemy)->classname, QSTR(53483, "player"));
	}
	if (QF(t0) && t1)
	{
		// armagon_repulse_attack();
		qc::armagon_repulse_attack();
		// return;
		return;
	}
	// self.state = 0;
	game::self ().set (&qfields::state, 0.0f);
	// if(vlen(spot2-spot1) > 450)
	t0 = QI(qbi::vlen(spot2 - spot1) > 450.0f);
	if (t0)
	{
		// armagon_run1();
		qc::armagon_run1();
		// return;
		return;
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
		return;
	}
	// };
}

// hip_mon_arma.qc:830
float ArmagonCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ArmagonCheckAttack, 8);
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	float ang, delta, dist, ternary;
	int targ, t0;
	glm::vec3 spot1, spot2;
	// self.lefty = 0;
	game::self ().set (&qfields::lefty, 0.0f);
	// targ = self.enemy;
	targ = E(G->self)->enemy.ofs ();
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
	t0 = QI(G->trace_ent.ofs () != targ);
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
		return 0.0f;
	}
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return 0.0f;
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return FALSE;
		return 0.0f;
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
		t1 = QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"));
	}
	if (QF(t0) || t1)
	{
		// return FALSE;
		return 0.0f;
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
		return G->TRUE_;
	}
	// self.lefty = 1;
	game::self ().set (&qfields::lefty, 1.0f);
	// if(self.vr_ai_gate > 0) { self.attack_state = AS_MISSILE; return TRUE; }
	if (E(G->self)->vr_ai_gate > 0.0f)
	{
		game::self ().set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

/*QUAKED monster_armagon (1 0 0) (-32 -32 -24) (32 32 64) Ambush
*/
// hip_mon_arma.qc:878
void monster_armagon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_armagon, 5);
	const Ent self = game::self ();
	float sk, t0;
	int body;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/armabody.mdl", "progs/armalegs.mdl", "sound/armagon/sight.wav", "sound/armagon/death.wav") &&
	t0 = qc::VR_Has4(QSTR(62164, "progs/armabody.mdl"), QSTR(62165, "progs/armalegs.mdl"), QSTR(62166, "sound/armagon/sight.wav"), QSTR(62167, "sound/armagon/death.wav"));
	if (t0 != 0.0f)
	{
		// VR_Has4("sound/armagon/footfall.wav", "sound/armagon/pain.wav", "sound/armagon/repel.wav", "sound/armagon/servo.wav") &&
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62168, "sound/armagon/footfall.wav"), QSTR(62169, "sound/armagon/pain.wav"), QSTR(62170, "sound/armagon/repel.wav"), QSTR(62171, "sound/armagon/servo.wav"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		// VR_Has4("sound/armagon/idle.wav", "sound/armagon/idle1.wav", "sound/armagon/idle2.wav", "sound/armagon/idle3.wav") &&
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62172, "sound/armagon/idle.wav"), QSTR(62173, "sound/armagon/idle1.wav"), QSTR(62174, "sound/armagon/idle2.wav"), QSTR(62175, "sound/armagon/idle3.wav"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		// VR_Has("sound/armagon/idle4.wav"), "Hipnotic")) { return; }
		F(OFS_RETURN) = qc::VR_Has(QSTR(62176, "sound/armagon/idle4.wav"));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.lefty = 0;
	self.set (&qfields::lefty, 0.0f);
	// sk = cvar_hget(cvarh_skill);
	sk = qbi::cvar_hget(G->cvarh_skill);
	// precache_model("progs/armabody.mdl");
	QBUILTIN(qb::precache_model, QSTR(62164, "progs/armabody.mdl"));
	// precache_model("progs/armalegs.mdl");
	QBUILTIN(qb::precache_model, QSTR(62165, "progs/armalegs.mdl"));
	// precache_sound("armagon/footfall.wav");
	QBUILTIN(qb::precache_sound, QSTR(62160, "armagon/footfall.wav"));
	// precache_sound("armagon/servo.wav");
	QBUILTIN(qb::precache_sound, QSTR(62159, "armagon/servo.wav"));
	// precache_sound("armagon/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(62161, "armagon/death.wav"));
	// precache_sound("armagon/pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(62162, "armagon/pain.wav"));
	// precache_sound("armagon/repel.wav");
	QBUILTIN(qb::precache_sound, QSTR(62163, "armagon/repel.wav"));
	// precache_sound("armagon/sight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53659, "armagon/sight.wav"));
	// precache_sound("armagon/idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62155, "armagon/idle1.wav"));
	// precache_sound("armagon/idle2.wav");
	QBUILTIN(qb::precache_sound, QSTR(62156, "armagon/idle2.wav"));
	// precache_sound("armagon/idle3.wav");
	QBUILTIN(qb::precache_sound, QSTR(62157, "armagon/idle3.wav"));
	// precache_sound("armagon/idle4.wav");
	QBUILTIN(qb::precache_sound, QSTR(62158, "armagon/idle4.wav"));
	// body = spawn();
	body = QBUILTINI(qb::spawn);
	// body.origin = self.origin;
	Ent (body).set (&qfields::origin, self->origin);
	// body.origin = body.origin - '0 0 64';
	Ent (body).set (&qfields::origin, E(body)->origin - glm::vec3(0.0f, 0.0f, 64.0f));
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.fixangle = 0;
	self.set (&qfields::fixangle, 0.0f);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// body.solid = SOLID_NOT;
	Ent (body).set (&qfields::solid, 0.0f);
	// body.movetype = MOVETYPE_STEP;
	Ent (body).set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.trigger_field = body;
	self.set (&qfields::trigger_field, Ent (body));
	// body.trigger_field = self;
	Ent (body).set (&qfields::trigger_field, G->self);
	// self.vr_hit_extra = body; // QVR: precise hits meet its torso (drawn by the body, not solid) as its (vr_hitmodel.cpp)
	self.set (&qfields::vr_hit_extra, Ent (body));
	// setmodel(body, "progs/armabody.mdl");
	QBUILTIN(qb::setmodel, body, QSTR(62164, "progs/armabody.mdl"));
	// setmodel(self, "progs/armalegs.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62165, "progs/armalegs.mdl"));
	// setsize(self, '-48 -48 -24', '48 48 84');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-48.0f, -48.0f, -24.0f), glm::vec3(48.0f, 48.0f, 84.0f));
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setorigin(body, body.origin);
	QBUILTIN(qb::setorigin, body, E(body)->origin);
	// if(sk==0)
	if (sk == 0.0f)
	{
		// self.yaw_speed = 5;
		self.set (&qfields::yaw_speed, 5.0f);
		// self.health = 2000;
		self.set (&qfields::health, 2000.0f);
		// self.worldtype = 0.9;
		self.set (&qfields::worldtype, 0.899999976f);
		// else if(sk==1)
	}
	else if (sk == 1.0f)
	{
		// self.yaw_speed = 9;
		self.set (&qfields::yaw_speed, 9.0f);
		// self.health = 2500;
		self.set (&qfields::health, 2500.0f);
		// self.worldtype = 0.85;
		self.set (&qfields::worldtype, 0.850000024f);
		// else
		// self.yaw_speed = 12;
	}
	else
	{
		self.set (&qfields::yaw_speed, 12.0f);
		// self.health = 3500;
		self.set (&qfields::health, 3500.0f);
		// self.worldtype = 0.75;
		self.set (&qfields::worldtype, 0.75f);
		// self.state = 0;
	}
	self.set (&qfields::state, 0.0f);
	// self.super_time = 0;
	self.set (&qfields::super_time, 0.0f);
	// self.endtime = 0;
	self.set (&qfields::endtime, 0.0f);
	// self.th_stand = armagon_stand1;
	self.set (&qfields::th_stand, G->armagon_stand1);
	// self.th_walk = armagon_walk1;
	self.set (&qfields::th_walk, G->armagon_walk1);
	// self.th_run = armagon_run1;
	self.set (&qfields::th_run, G->armagon_run1);
	// self.th_die = armagon_die1;
	self.set (&qfields::th_die, G->armagon_die1);
	// self.th_missile = armagon_missile_attack;
	self.set (&qfields::th_missile, G->armagon_missile_attack);
	// self.th_melee = armagon_stop1;
	self.set (&qfields::th_melee, G->armagon_stop1);
	// self.th_pain = armagon_pain;
	self.set (&qfields::th_pain, G->armagon_pain);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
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
