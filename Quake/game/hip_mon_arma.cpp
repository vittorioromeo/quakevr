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
#include "vr_radiuslist.h"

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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm armagon_death_wav {62161}; // "armagon/death.wav"
constexpr game::StrImm armagon_footfall_wav {62160}; // "armagon/footfall.wav"
constexpr game::StrImm armagon_idle1_wav {62155}; // "armagon/idle1.wav"
constexpr game::StrImm armagon_idle2_wav {62156}; // "armagon/idle2.wav"
constexpr game::StrImm armagon_idle3_wav {62157}; // "armagon/idle3.wav"
constexpr game::StrImm armagon_idle4_wav {62158}; // "armagon/idle4.wav"
constexpr game::StrImm armagon_pain_wav {62162}; // "armagon/pain.wav"
constexpr game::StrImm armagon_repel_wav {62163}; // "armagon/repel.wav"
constexpr game::StrImm armagon_servo_wav {62159}; // "armagon/servo.wav"
constexpr game::StrImm armagon_sight_wav {53659}; // "armagon/sight.wav"
constexpr game::StrImm hipnotic {62108}; // "Hipnotic"
constexpr game::StrImm misc_longexpl_wav {61175}; // "misc/longexpl.wav"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_armabody_mdl {62164}; // "progs/armabody.mdl"
constexpr game::StrImm progs_armalegs_mdl {62165}; // "progs/armalegs.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm sound_armagon_death_wav {62167}; // "sound/armagon/death.wav"
constexpr game::StrImm sound_armagon_footfall_wav {62168}; // "sound/armagon/footfall.wav"
constexpr game::StrImm sound_armagon_idle1_wav {62173}; // "sound/armagon/idle1.wav"
constexpr game::StrImm sound_armagon_idle2_wav {62174}; // "sound/armagon/idle2.wav"
constexpr game::StrImm sound_armagon_idle3_wav {62175}; // "sound/armagon/idle3.wav"
constexpr game::StrImm sound_armagon_idle4_wav {62176}; // "sound/armagon/idle4.wav"
constexpr game::StrImm sound_armagon_idle_wav {62172}; // "sound/armagon/idle.wav"
constexpr game::StrImm sound_armagon_pain_wav {62169}; // "sound/armagon/pain.wav"
constexpr game::StrImm sound_armagon_repel_wav {62170}; // "sound/armagon/repel.wav"
constexpr game::StrImm sound_armagon_servo_wav {62171}; // "sound/armagon/servo.wav"
constexpr game::StrImm sound_armagon_sight_wav {62166}; // "sound/armagon/sight.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_mon_arma.qc:47
void armagon_launch_missile (Ent self, float ofs, float turn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_launch_missile);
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
	bi::makevectors (ang);
	// src = self.origin + '0 0 66' + v_right*ofs + v_forward*84;
	v0 = (self->origin + glm::vec3 (0.0f, 0.0f, 66.0f)) + (G->v_right * ofs);
	src = v0 + (G->v_forward * 84.0f);
	// if(!VR_AI_ShotReady(src)) { return; }
	t1 = qc::VR_AI_ShotReady (self, src);
	if (!QI (t1))
	{
		return;
	}
	// targ = VR_AI_Origin(self.enemy) + self.enemy.view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	targ = QV (OFS_RETURN) + E (self->enemy)->view_ofs;
	// if(skill!=0)
	if (G->skill != 0.0f)
	{
		// dist = vlen(targ-src);
		dist = qbi::vlen (targ - src);
		// targ = targ + (VR_AI_Vector(self.enemy.velocity) * (dist/1000));
		targ = targ + (qc::VR_AI_Vector (self, E (self->enemy)->velocity) * (dist / 1000.0f));
	}
	// vec = (targ - src);
	vec = targ - src;
	// vec = normalize(vec);
	vec = qbi::normalize (vec);
	// dist = vec*v_forward;
	dist = qdot (vec, G->v_forward);
	// if(dist<self.worldtype)
	if (dist < self->worldtype)
	{
		// vec=v_forward;
		vec = G->v_forward;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self, CHAN_WEAPON, "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_sgun1_wav, 1.0f, G->TRUE_);
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 368992, -2.0f);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag (self, Ent (missile));
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.classname = "missile";
	Ent (missile).set (&qfields::classname, qstr::missile);
	// missile.velocity = vec * 1000;
	Ent (missile).set (&qfields::velocity, vec * 1000.0f);
	// missile.angles = vectoangles(vec);
	Ent (missile).set (&qfields::angles, bi::vectoangles (vec));
	// missile.touch = T_MissileTouch;
	Ent (missile).set (&qfields::touch, G->T_MissileTouch);
	// missile.nextthink = time + 5;
	Ent (missile).set (&qfields::nextthink, G->time + 5.0f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/missile.mdl");
	bi::setmodel (Ent (missile), qstr::progs_missile_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, src);
	bi::setorigin (Ent (missile), src);
	// };
}

// hip_mon_arma.qc:105
void armagon_launch_laser (Ent self, float ofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_launch_laser);
	float dist, t1;
	glm::vec3 src, vec, targ, ang, v0;
	// ang = self.angles;
	ang = self->angles;
	// ang_y = ang_y + self.fixangle;
	ang.y = ang.y + self->fixangle;
	// makevectors(ang);
	bi::makevectors (ang);
	// src = self.origin + '0 0 66' + v_right*ofs + v_forward*84;
	v0 = (self->origin + glm::vec3 (0.0f, 0.0f, 66.0f)) + (G->v_right * ofs);
	src = v0 + (G->v_forward * 84.0f);
	// if(!VR_AI_ShotReady(src)) { return; }
	t1 = qc::VR_AI_ShotReady (self, src);
	if (!QI (t1))
	{
		return;
	}
	// targ = VR_AI_Origin(self.enemy) + self.enemy.view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	targ = QV (OFS_RETURN) + E (self->enemy)->view_ofs;
	// if(skill!=0)
	if (G->skill != 0.0f)
	{
		// dist = vlen(targ-src);
		dist = qbi::vlen (targ - src);
		// targ = targ + (VR_AI_Vector(self.enemy.velocity) * (dist/1000));
		targ = targ + (qc::VR_AI_Vector (self, E (self->enemy)->velocity) * (dist / 1000.0f));
	}
	// vec = (targ - src);
	vec = targ - src;
	// vec = normalize(vec);
	vec = qbi::normalize (vec);
	// dist = vec*v_forward;
	dist = qdot (vec, G->v_forward);
	// if(dist<self.worldtype)
	if (dist < self->worldtype)
	{
		// vec=v_forward;
		vec = G->v_forward;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// HIP_LaunchLaser(src, vec, '0 0 0', 0);
	qc::HIP_LaunchLaser (self, src, vec, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	// };
}

// hip_mon_arma.qc:132
void armagon_turn (Ent self, float angdelta, float delta)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_turn);
	float t0;
	// if(fabs(angdelta)<10)
	t0 = qbi::fabs (angdelta) < 10.0f;
	if (QI (t0))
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
void armagon_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_think);
	float delta, angdelta, r;
	int t0, t1;
	// setorigin(self.trigger_field, self.origin);
	bi::setorigin (self->trigger_field, self->origin);
	// self.trigger_field.angles = self.angles;
	self->trigger_field.set (&qfields::angles, self->angles);
	// self.trigger_field.frame = self.frame;
	self->trigger_field.set (&qfields::frame, self->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI (E (self->trigger_field)->angles.y + self->fixangle);
	QSETF (self->trigger_field, fld::angles_y, 369122, QF (t1));
	// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	G->enemy_yaw = bi::vectoyaw (QV (OFS_RETURN) - self->origin);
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
	t0 = QI (qbi::fabs (delta) > 90.0f);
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
	qc::armagon_turn (self, angdelta, delta);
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
		t0 = QI (qbi::random () < 0.5f);
		if (t0)
		{
			// r = random();
			r = qbi::random ();
			// if(r < 0.25)
			if (r < 0.25f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle1.wav", 1, ATTN_ARMAGON);
				qc::sound (self, G->VR_ATT_DAGGER_, qstr::armagon_idle1_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
				// };
				return;
			}
			// else if(r < 0.5)
			if (r < 0.5f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle2.wav", 1, ATTN_ARMAGON);
				qc::sound (self, G->VR_ATT_DAGGER_, qstr::armagon_idle2_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
				// };
				return;
			}
			// else if(r < 0.75)
			if (r < 0.75f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle3.wav", 1, ATTN_ARMAGON);
				qc::sound (self, G->VR_ATT_DAGGER_, qstr::armagon_idle3_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
				// };
				return;
			}
			// sound(self, CHAN_VOICE, "armagon/idle4.wav", 1, ATTN_ARMAGON);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::armagon_idle4_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
		}
		// };
	}
}

// hip_mon_arma.qc:199
void armagon_walkthink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_walkthink);
	float delta, angdelta, r;
	int client, t0, t1;
	// setorigin(self.trigger_field, self.origin);
	bi::setorigin (self->trigger_field, self->origin);
	// self.trigger_field.angles = self.angles;
	self->trigger_field.set (&qfields::angles, self->angles);
	// self.trigger_field.frame = self.frame;
	self->trigger_field.set (&qfields::frame, self->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI (E (self->trigger_field)->angles.y + self->fixangle);
	QSETF (self->trigger_field, fld::angles_y, 369220, QF (t1));
	// ChangeYaw();
	bi::ChangeYaw ();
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
	t0 = QI (qbi::fabs (delta) > 90.0f);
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
	qc::armagon_turn (self, angdelta, delta);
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
		t0 = QI (qbi::random () < 0.5f);
		if (t0)
		{
			// r = random();
			r = qbi::random ();
			// if(r < 0.25)
			if (r < 0.25f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle1.wav", 1, ATTN_ARMAGON);
				qc::sound (self, G->VR_ATT_DAGGER_, qstr::armagon_idle1_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
				// else if(r < 0.5)
			}
			else if (r < 0.5f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle2.wav", 1, ATTN_ARMAGON);
				qc::sound (self, G->VR_ATT_DAGGER_, qstr::armagon_idle2_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
				// else if(r < 0.75)
			}
			else if (r < 0.75f)
			{
				// sound(self, CHAN_VOICE, "armagon/idle3.wav", 1, ATTN_ARMAGON);
				qc::sound (self, G->VR_ATT_DAGGER_, qstr::armagon_idle3_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
				// else
				// sound(self, CHAN_VOICE, "armagon/idle4.wav", 1, ATTN_ARMAGON);
			}
			else
			{
				qc::sound (self, G->VR_ATT_DAGGER_, qstr::armagon_idle4_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
				// client = checkclient();
			}
		}
	}
	client = bi::checkclient ().ofs ();
	// if(!client)
	if (!client)
	{
		// return;  // current check entity isn't in PVS
		return;
	}
	// if(visible(client))
	t0 = QI (qc::visible (self, Ent (client)) != 0.0f);
	if (t0)
	{
		// self.enemy = client;
		self.set (&qfields::enemy, Ent (client));
		// FoundTarget();
		qc::FoundTarget (self);
	}
	// };
}

// hip_mon_arma.qc:250
void armagon_overleft_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overleft_think);
	float delta, angdelta;
	int t1;
	// ChangeYaw();
	bi::ChangeYaw ();
	// walkmove(self.angles_y, 14);
	bi::walkmove (self->angles.y, 14.0f);
	// setorigin(self.trigger_field, self.origin);
	bi::setorigin (self->trigger_field, self->origin);
	// self.trigger_field.angles = self.angles;
	self->trigger_field.set (&qfields::angles, self->angles);
	// self.trigger_field.frame = self.frame;
	self->trigger_field.set (&qfields::frame, self->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI (E (self->trigger_field)->angles.y + self->fixangle);
	QSETF (self->trigger_field, fld::angles_y, 369324, QF (t1));
	// if(self.count == 0)
	if (self->count == 0.0f)
	{
		// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		G->enemy_yaw = bi::vectoyaw (QV (OFS_RETURN) - self->origin);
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
			qc::armagon_launch_missile (self, 40.0f, 1.0f);
			// return;
			return;
		}
		// delta = 0;
		delta = 0.0f;
		// angdelta = delta-self.fixangle;
		angdelta = delta - self->fixangle;
		// armagon_turn(angdelta,delta);
	}
	qc::armagon_turn (self, angdelta, delta);
	// };
}

// hip_mon_arma.qc:284
void armagon_overright_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_overright_think);
	float delta, angdelta;
	int t1;
	// ChangeYaw();
	bi::ChangeYaw ();
	// walkmove(self.angles_y, 14);
	bi::walkmove (self->angles.y, 14.0f);
	// setorigin(self.trigger_field, self.origin);
	bi::setorigin (self->trigger_field, self->origin);
	// self.trigger_field.angles = self.angles;
	self->trigger_field.set (&qfields::angles, self->angles);
	// self.trigger_field.frame = self.frame;
	self->trigger_field.set (&qfields::frame, self->frame);
	// self.trigger_field.angles_y = self.trigger_field.angles_y + self.fixangle;
	t1 = QI (E (self->trigger_field)->angles.y + self->fixangle);
	QSETF (self->trigger_field, fld::angles_y, 369384, QF (t1));
	// if(self.count == 0)
	if (self->count == 0.0f)
	{
		// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		G->enemy_yaw = bi::vectoyaw (QV (OFS_RETURN) - self->origin);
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
			qc::armagon_launch_missile (self, -40.0f, 2.0f);
			// return;
			return;
		}
		// delta = 0;
		delta = 0.0f;
		// angdelta = delta-self.fixangle;
		angdelta = delta - self->fixangle;
		// armagon_turn(angdelta,delta);
	}
	qc::armagon_turn (self, angdelta, delta);
	// };
}

// hip_mon_arma.qc:319
static void armagon_stand1_act (Ent)
{
	QCPP_VM ();
	// void()   armagon_stand1  =[ $lstand1.asc, armagon_stand2  ] {ai_stand();armagon_think();self.nextthink = time + 0.2;};
	qc::ai_stand ();
	qc::armagon_think (game::self ());
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:328
static void armagon_stand10_act (Ent)
{
	QCPP_VM ();
	// void()   armagon_stand10  =[ $lstand10.asc, armagon_stand11  ] {ai_stand();armagon_think();self.nextthink = time + 0.2;};
	qc::ai_stand ();
	qc::armagon_think (game::self ());
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:338
static void armagon_stand20_act (Ent)
{
	QCPP_VM ();
	// void()   armagon_stand20  =[ $lstand20.asc, armagon_stand1  ] {ai_stand();armagon_think();self.nextthink = time + 0.2;};
	qc::ai_stand ();
	qc::armagon_think (game::self ());
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_arma.qc:350
static void armagon_walk3_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_walk3    =[ $lwalk3.asc  , armagon_walk4    ]
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	qc::sound (self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	// movetogoal(14);
	bi::movetogoal (14.0f);
	// armagon_walkthink();
	qc::armagon_walkthink (self);
	// };
}

// hip_mon_arma.qc:361
static void armagon_walk5_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_walk5    =[ $lwalk5.asc  , armagon_walk6    ]
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	// movetogoal(14);
	bi::movetogoal (14.0f);
	// armagon_walkthink();
	qc::armagon_walkthink (self);
	// };
}

// hip_mon_arma.qc:382
static void armagon_walk9_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_walk9    =[ $lwalk9.asc  , armagon_walk10    ]
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	qc::sound (self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	// movetogoal(14);
	bi::movetogoal (14.0f);
	// armagon_walkthink();
	qc::armagon_walkthink (self);
	// };
}

// hip_mon_arma.qc:393
static void armagon_walk11_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_walk11    =[ $lwalk11.asc  , armagon_walk12    ]
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	// movetogoal(14);
	bi::movetogoal (14.0f);
	// armagon_walkthink();
	qc::armagon_walkthink (self);
	// };
}

// hip_mon_arma.qc:419
static void armagon_run3_act (Ent)
{
	QCPP_VM ();
	// void()   armagon_run3    =[ $lwalk3.asc  , armagon_run4    ]
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	qc::sound (G->self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	// ChangeYaw();
	bi::ChangeYaw ();
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	qc::ai_run (14.0f);
	// armagon_think();
	qc::armagon_think (game::self ());
	// };
}

// hip_mon_arma.qc:434
static void armagon_run5_act (Ent)
{
	QCPP_VM ();
	// void()   armagon_run5    =[ $lwalk5.asc  , armagon_run6    ]
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	qc::sound (G->self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	// ChangeYaw();
	bi::ChangeYaw ();
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	qc::ai_run (14.0f);
	// armagon_think();
	qc::armagon_think (game::self ());
	// };
}

// hip_mon_arma.qc:463
static void armagon_run9_act (Ent)
{
	QCPP_VM ();
	// void()   armagon_run9    =[ $lwalk9.asc  , armagon_run10    ]
	// sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);
	qc::sound (G->self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	// ChangeYaw();
	bi::ChangeYaw ();
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	qc::ai_run (14.0f);
	// armagon_think();
	qc::armagon_think (game::self ());
	// };
}

// hip_mon_arma.qc:478
static void armagon_run11_act (Ent)
{
	QCPP_VM ();
	// void()   armagon_run11    =[ $lwalk11.asc  , armagon_run12    ]
	// sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);
	qc::sound (G->self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	// ChangeYaw();
	bi::ChangeYaw ();
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	qc::ai_run (14.0f);
	// armagon_think();
	qc::armagon_think (game::self ());
	// };
}

// hip_mon_arma.qc:486
static void armagon_run12_act (Ent)
{
	QCPP_VM ();
	// void()   armagon_run12    =[ $lwalk12.asc  , armagon_run1    ]
	float delta;
	// ChangeYaw();
	bi::ChangeYaw ();
	// RUN_STRAIGHT = 1;
	G->RUN_STRAIGHT_ = 1.0f;
	// ai_run(14);
	qc::ai_run (14.0f);
	// armagon_think();
	qc::armagon_think (game::self ());
	// if((self.cnt == 1) && (time > self.attack_finished))
	if (E (G->self)->cnt == 1.0f && G->time > E (G->self)->attack_finished)
	{
		// delta = self.ideal_yaw - self.angles_y;
		delta = E (G->self)->ideal_yaw - E (G->self)->angles.y;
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
	if (E (G->self)->lefty == 1.0f)
	{
		// self.lefty = 0;
		game::self ().set (&qfields::lefty, 0.0f);
		// self.think = self.th_missile;
		game::self ().set (&qfields::think, E (G->self)->th_missile);
	}
	// };
}

// hip_mon_arma.qc:512
static void armagon_watk2_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_watk2    =[ $lw0fir2.asc, armagon_watk3  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y,
	qc::sound (self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:514
static void armagon_watk4_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_watk4    =[ $lw0fir4.asc, armagon_watk5  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y, 14);arm
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:516
static void armagon_watk6_act (Ent self)
{
	// void()   armagon_watk6    =[ $lw0fir6.asc, armagon_watk7  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_missile(40,0);};
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
	qc::armagon_launch_missile (self, 40.0f, 0.0f);
}

// hip_mon_arma.qc:518
static void armagon_watk8_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_watk8    =[ $lw0fir8.asc, armagon_watk9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y,
	qc::sound (self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:520
static void armagon_watk10_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_watk10    =[ $lw0fir10.asc, armagon_watk11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_y, 14);
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:521
static void armagon_watk11_act (Ent self)
{
	// void()   armagon_watk11    =[ $lw0fir11.asc, armagon_watk13  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_missile(-40,0);};
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
	qc::armagon_launch_missile (self, -40.0f, 0.0f);
}

// hip_mon_arma.qc:523
static void armagon_watk13_act (Ent self)
{
	// void()   armagon_watk13    =[ $lw0fir12.asc, armagon_run1  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();SUB_AttackFinished (1.0);};
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
	qc::SUB_AttackFinished (self, 1.0f);
}

// hip_mon_arma.qc:526
static void armagon_wlaseratk2_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_wlaseratk2    =[ $lw0fir2.asc, armagon_wlaseratk3  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self
	qc::sound (self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:528
static void armagon_wlaseratk4_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_wlaseratk4    =[ $lw0fir4.asc, armagon_wlaseratk5  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angles_
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:530
static void armagon_wlaseratk6_act (Ent self)
{
	// void()   armagon_wlaseratk6    =[ $lw0fir6.asc, armagon_wlaseratk7  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_laser(40);};
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
	qc::armagon_launch_laser (self, 40.0f);
}

// hip_mon_arma.qc:532
static void armagon_wlaseratk8_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_wlaseratk8    =[ $lw0fir8.asc, armagon_wlaseratk9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);ChangeYaw();walkmove(self
	qc::sound (self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:534
static void armagon_wlaseratk10_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_wlaseratk10    =[ $lw0fir10.asc, armagon_wlaseratk11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);ChangeYaw();walkmove(self.angl
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:535
static void armagon_wlaseratk11_act (Ent self)
{
	// void()   armagon_wlaseratk11    =[ $lw0fir11.asc, armagon_wlaseratk13  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();armagon_launch_laser(-40);};
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
	qc::armagon_launch_laser (self, -40.0f);
}

// hip_mon_arma.qc:537
static void armagon_wlaseratk13_act (Ent self)
{
	// void()   armagon_wlaseratk13    =[ $lw0fir12.asc, armagon_run1  ] {ChangeYaw();walkmove(self.angles_y, 14);armagon_think();SUB_AttackFinished (1.0);};
	bi::ChangeYaw ();
	bi::walkmove (self->angles.y, 14.0f);
	qc::armagon_think (self);
	qc::SUB_AttackFinished (self, 1.0f);
}

// hip_mon_arma.qc:541
static void armagon_overleft3_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_overleft3    =[ $lw1fir3.asc, armagon_overleft4  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overleft_think();};
	qc::sound (self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	qc::armagon_overleft_think (self);
}

// hip_mon_arma.qc:543
static void armagon_overleft5_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_overleft5    =[ $lw1fir5.asc, armagon_overleft6  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_overleft_think();};
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	qc::armagon_overleft_think (self);
}

// hip_mon_arma.qc:546
static void armagon_overleft8_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_overleft8    =[ $lw1fir8.asc, armagon_overleft9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overleft_think();};
	qc::sound (self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	qc::armagon_overleft_think (self);
}

// hip_mon_arma.qc:548
static void armagon_overleft10_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_overleft10    =[ $lw1fir10.asc, armagon_overleft11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_overleft_think();};
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	qc::armagon_overleft_think (self);
}

// hip_mon_arma.qc:557
static void armagon_overright3_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_overright3    =[ $lw2fir3.asc, armagon_overright4  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overright_think()
	qc::sound (self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	qc::armagon_overright_think (self);
}

// hip_mon_arma.qc:559
static void armagon_overright5_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_overright5    =[ $lw2fir5.asc, armagon_overright6  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);self.count=1;armagon_overright_th
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	self.set (&qfields::count, 1.0f);
	qc::armagon_overright_think (self);
}

// hip_mon_arma.qc:562
static void armagon_overright8_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_overright8    =[ $lw2fir8.asc, armagon_overright9  ] {sound(self, 7, "armagon/servo.wav", SERVO_VOLUME, ATTN_ARMAGON);armagon_overright_think()
	qc::sound (self, 7.0f, qstr::armagon_servo_wav, G->cVR_Forcegrab_AfterFoe, G->cVR_Forcegrab_AfterFoe);
	qc::armagon_overright_think (self);
}

// hip_mon_arma.qc:564
static void armagon_overright10_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_overright10    =[ $lw2fir10.asc, armagon_overright11  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_overright_think();};
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	qc::armagon_overright_think (self);
}

// hip_mon_arma.qc:571
static void armagon_stop2_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_stop2  =[ $tranl2.asc, armagon_plant1  ] {sound(self, 6, "armagon/footfall.wav",1,ATTN_ARMAGON);armagon_think();};
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:580
static void armagon_satk6_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_satk6    =[ $lsfire6.asc, armagon_satk7  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_think();};
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:583
static void armagon_satk9_act (Ent self)
{
	// void()   armagon_satk9    =[ $lsfire9.asc, armagon_satk10 ] {armagon_think();armagon_launch_missile(40,0);armagon_launch_missile(-40,0);};
	qc::armagon_think (self);
	qc::armagon_launch_missile (self, 40.0f, 0.0f);
	qc::armagon_launch_missile (self, -40.0f, 0.0f);
}

// hip_mon_arma.qc:585
static void armagon_satk11_act (Ent self)
{
	// void()   armagon_satk11   =[ $lsfire9.asc, armagon_satk12 ] {armagon_think();armagon_launch_missile(40,0);armagon_launch_missile(-40,0);};
	qc::armagon_think (self);
	qc::armagon_launch_missile (self, 40.0f, 0.0f);
	qc::armagon_launch_missile (self, -40.0f, 0.0f);
}

// hip_mon_arma.qc:587
static void armagon_satk13_act (Ent self)
{
	// void()   armagon_satk13   =[ $lsfire9.asc, armagon_satk14 ] {armagon_think();armagon_launch_missile(40,0);armagon_launch_missile(-40,0);};
	qc::armagon_think (self);
	qc::armagon_launch_missile (self, 40.0f, 0.0f);
	qc::armagon_launch_missile (self, -40.0f, 0.0f);
}

// hip_mon_arma.qc:597
static void armagon_slaser6_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_slaser6    =[ $lsfire6.asc, armagon_slaser7  ] {sound(self, 6, "armagon/footfall.wav", 1, ATTN_ARMAGON);armagon_think();};
	qc::sound (self, 6.0f, qstr::armagon_footfall_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	qc::armagon_think (self);
}

// hip_mon_arma.qc:600
static void armagon_slaser9_act (Ent self)
{
	// void()   armagon_slaser9    =[ $lsfire9.asc, armagon_slaser10 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	qc::armagon_think (self);
	qc::armagon_launch_laser (self, 40.0f);
	qc::armagon_launch_laser (self, -40.0f);
}

// hip_mon_arma.qc:602
static void armagon_slaser11_act (Ent self)
{
	// void()   armagon_slaser11    =[ $lsfire9.asc, armagon_slaser12 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	qc::armagon_think (self);
	qc::armagon_launch_laser (self, 40.0f);
	qc::armagon_launch_laser (self, -40.0f);
}

// hip_mon_arma.qc:604
static void armagon_slaser13_act (Ent self)
{
	// void()   armagon_slaser13    =[ $lsfire9.asc, armagon_slaser14 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	qc::armagon_think (self);
	qc::armagon_launch_laser (self, 40.0f);
	qc::armagon_launch_laser (self, -40.0f);
}

// hip_mon_arma.qc:606
static void armagon_slaser15_act (Ent self)
{
	// void()   armagon_slaser15    =[ $lsfire9.asc, armagon_slaser16 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	qc::armagon_think (self);
	qc::armagon_launch_laser (self, 40.0f);
	qc::armagon_launch_laser (self, -40.0f);
}

// hip_mon_arma.qc:608
static void armagon_slaser17_act (Ent self)
{
	// void()   armagon_slaser17    =[ $lsfire9.asc, armagon_slaser18 ] {armagon_think();armagon_launch_laser(40);armagon_launch_laser(-40);};
	qc::armagon_think (self);
	qc::armagon_launch_laser (self, 40.0f);
	qc::armagon_launch_laser (self, -40.0f);
}

// hip_mon_arma.qc:618
static void armagon_die4_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_die4    =[ $ldie2.asc, armagon_die5    ]
	// armagon_think();
	qc::armagon_think (self);
	// multi_explosion(self.origin + '0 0 48', 48, 10, 6, 0.3, 0.3);
	qc::multi_explosion (self->origin + glm::vec3 (0.0f, 0.0f, 48.0f), 48.0f, 10.0f, 6.0f, 0.300000012f, 0.300000012f);
	// sound(self, CHAN_AUTO, "armagon/death.wav", 1, ATTN_NONE);
	qc::sound (G->self, G->cVR_OffHand, qstr::armagon_death_wav, 1.0f, G->cVR_OffHand);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// };
}

// hip_mon_arma.qc:638
static void armagon_die14_act (Ent self)
{
	QCPP_VM ();
	// void()   armagon_die14    =[ $ldie12.asc, armagon_die14    ]
	int body;
	// armagon_think();
	qc::armagon_think (self);
	// multi_explosion(self.origin + '0 0 80', 20, 10, 3, 0.1, 0.5);
	qc::multi_explosion (self->origin + glm::vec3 (0.0f, 0.0f, 80.0f), 20.0f, 10.0f, 3.0f, 0.100000001f, 0.5f);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setsize(self, '-32 -32 -24', '32 32 32');
	bi::setsize (G->self, glm::vec3 (-32.0f, -32.0f, -24.0f), glm::vec3 (32.0f, 32.0f, 32.0f));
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
void armagon_body_explode2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_body_explode2);
	// sound(self , CHAN_AUTO, "misc/longexpl.wav", 1, ATTN_ARMAGON);
	qc::sound (self, G->cVR_OffHand, qstr::misc_longexpl_wav, 1.0f, G->cVR_Forcegrab_AfterFoe);
	// self.think = armagon_body_explode2;
	self.set (&qfields::think, G->armagon_body_explode2);
	// ThrowGib("progs/gib1.mdl", -200);
	qc::ThrowGib (self, qstr::progs_gib1_mdl, -200.0f);
	// ThrowGib("progs/gib2.mdl", -200);
	qc::ThrowGib (self, qstr::progs_gib2_mdl, -200.0f);
	// ThrowGib("progs/gib3.mdl", -200);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, -200.0f);
	// ThrowGib("progs/gib1.mdl", -200);
	qc::ThrowGib (self, qstr::progs_gib1_mdl, -200.0f);
	// ThrowGib("progs/gib2.mdl", -200);
	qc::ThrowGib (self, qstr::progs_gib2_mdl, -200.0f);
	// ThrowGib("progs/gib3.mdl", -200);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, -200.0f);
	// ThrowGib("progs/gib1.mdl", -200);
	qc::ThrowGib (self, qstr::progs_gib1_mdl, -200.0f);
	// ThrowGib("progs/gib2.mdl", -200);
	qc::ThrowGib (self, qstr::progs_gib2_mdl, -200.0f);
	// ThrowGib("progs/gib3.mdl", -200);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, -200.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self, "progs/s_explod.spr");
	bi::setmodel (self, qstr::progs_s_explod_spr);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// s_explode1();
	game::playFrame (G->s_explode1);
	// };
}

// hip_mon_arma.qc:687
void armagon_body_explode1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_body_explode1);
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
			qc::ThrowGib (self, qstr::progs_gib1_mdl, -100.0f);
			// ThrowGib("progs/gib2.mdl", -100);
			qc::ThrowGib (self, qstr::progs_gib2_mdl, -100.0f);
			// ThrowGib("progs/gib3.mdl", -100);
			qc::ThrowGib (self, qstr::progs_gib3_mdl, -100.0f);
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
void armagon_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_pain);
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
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::armagon_pain_wav, 1.0f, G->TRUE_);
	// };
}

// hip_mon_arma.qc:730
void armagon_missile_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_missile_attack);
	bool t0;
	// if(random()<0.5)
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		// armagon_watk1();
		game::playFrame (G->armagon_watk1, self);
		// };
		return;
	}
	// armagon_wlaseratk1();
	game::playFrame (G->armagon_wlaseratk1, self);
	// };
}

// hip_mon_arma.qc:739
void armagon_repulse_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_repulse_attack);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float t0;
	int head;
	glm::vec3 dir;
	// armagon_think();
	qc::armagon_think (game::self ());
	// if(self.state == 0)
	if (E (G->self)->state == 0.0f)
	{
		// SUB_AttackFinished (0.5);
		qc::SUB_AttackFinished (game::self (), 0.5f);
		// sound(self, CHAN_BODY, "armagon/repel.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::armagon_repel_wav, 1.0f, G->TRUE_);
		// self.state = 1;
		game::self ().set (&qfields::state, 1.0f);
		// return;
		return;
	}
	// else if(self.state == 1)
	if (E (G->self)->state == 1.0f)
	{
		// head = findradius(self.origin, 300);
		RadiusList inRange (E (G->self)->origin, 300.0f);
		head = inRange.next ();
		// while(head)
		for (;;)
		{
			frame.loop ();
			if (!head)
				break;
			// if(!(head.flags & FL_NOTARGET) && (head.flags & FL_CLIENT))
			t0 = !(float)((int)E (head)->flags & (int)G->VR_HANDGUARD_MAIN_);
			if (QI (t0))
			{
				t1 = (float)((int)E (head)->flags & (int)G->FL_CLIENT_);
			}
			if (t0 && t1)
			{
				// if(visible(head) && (head.health > 0))
				t0 = qc::visible (game::self (), Ent (head));
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = E (head)->health > 0.0f;
				}
				if (t0 && t1)
				{
					// dir = head.origin - (self.origin - '0 0 24');
					dir = E (head)->origin - (E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 24.0f));
					// dir = normalize(dir);
					dir = qbi::normalize (dir);
					// head.velocity = head.velocity + dir*1500;
					Ent (head).set (&qfields::velocity, E (head)->velocity + (dir * 1500.0f));
				}
				// head = head.chain;
			}
			head = inRange.next ();
		}
		// }
		// T_RadiusDamage(self, self, 60, self);
		qc::T_RadiusDamage (G->self, G->self, 60.0f, G->self);
		// self.state = 0;
		game::self ().set (&qfields::state, 0.0f);
		// SUB_AttackFinished (0.1);
		qc::SUB_AttackFinished (game::self (), 0.100000001f);
	}
	// };
}

// hip_mon_arma.qc:776
void armagon_stand_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::armagon_stand_attack);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float ternary;
	int t0;
	glm::vec3 spot1, spot2;
	// spot1 = self.origin + self.view_ofs;
	spot1 = E (G->self)->origin + E (G->self)->view_ofs;
	// spot2 = VR_AI_Origin(self.enemy) + self.enemy.view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
	spot2 = QV (OFS_RETURN) + E (E (G->self)->enemy)->view_ofs;
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	bi::traceline (spot1, spot2, ternary, G->self);
	// if(trace_ent != self.enemy && !VR_Lean_Clear(self.enemy)) // (QVR: vr_leanaim.qc)
	t0 = QI (G->trace_ent != E (G->self)->enemy);
	if (t0)
	{
		t1 = !qc::VR_Lean_Clear (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (QF (t0) && t1)
	{
		// armagon_run1();
		game::playFrame (G->armagon_run1);
		// return;
		return;
	}
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// armagon_run1();
		game::playFrame (G->armagon_run1);
		// return;
		return;
	}
	// if(time < self.attack_finished)
	if (G->time < E (G->self)->attack_finished)
	{
		// return;
		return;
	}
	// if(self.vr_ai_gate <= 0 && (vlen(spot2-spot1) < 200) && (self.enemy.classname == "player"))
	t0 = QI (E (G->self)->vr_ai_gate <= 0.0f);
	if (t0)
	{
		t1 = qbi::vlen (spot2 - spot1) < 200.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player);
	}
	if (QF (t0) && t1)
	{
		// armagon_repulse_attack();
		qc::armagon_repulse_attack ();
		// return;
		return;
	}
	// self.state = 0;
	game::self ().set (&qfields::state, 0.0f);
	// if(vlen(spot2-spot1) > 450)
	t0 = QI (qbi::vlen (spot2 - spot1) > 450.0f);
	if (t0)
	{
		// armagon_run1();
		game::playFrame (G->armagon_run1);
		// return;
		return;
	}
	// if(random()<0.5)
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		// armagon_satk1();
		game::playFrame (G->armagon_satk1);
		// else
		// armagon_slaser1();
	}
	else
	{
		game::playFrame (G->armagon_slaser1);
		// if(self.cnt == 1)
	}
	if (E (G->self)->cnt == 1.0f)
	{
		// armagon_run1();
		game::playFrame (G->armagon_run1);
		// return;
		return;
	}
	// };
}

// hip_mon_arma.qc:830
float ArmagonCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ArmagonCheckAttack);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float ang, delta, dist, ternary;
	int targ, t0;
	glm::vec3 spot1, spot2;
	// self.lefty = 0;
	game::self ().set (&qfields::lefty, 0.0f);
	// targ = self.enemy;
	targ = E (G->self)->enemy.ofs ();
	// spot1 = self.origin + self.view_ofs;
	spot1 = E (G->self)->origin + E (G->self)->view_ofs;
	// spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (targ)));
	spot2 = QV (OFS_RETURN) + E (targ)->view_ofs;
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	bi::traceline (spot1, spot2, ternary, G->self);
	// if((trace_ent != targ) && (!self.charmed) && !VR_Lean_Clear(targ)) // (QVR: vr_leanaim.qc)
	t0 = QI (G->trace_ent.ofs () != targ);
	if (t0)
	{
		t1 = !E (G->self)->charmed;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = !qc::VR_Lean_Clear (game::self (), Ent (targ));
	}
	if (QF (t0) && t1)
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
	if (G->time < E (G->self)->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// ang = self.angles_y + self.fixangle;
	ang = E (G->self)->angles.y + E (G->self)->fixangle;
	// delta = self.ideal_yaw - ang;
	delta = E (G->self)->ideal_yaw - ang;
	// dist = vlen(spot2-spot1);
	dist = qbi::vlen (spot2 - spot1);
	// if((fabs(delta) > 10 && (dist > 200)) || (self.enemy.classname != "player"))
	t0 = QI (qbi::fabs (delta) > 10.0f);
	t1 = dist > 200.0f;
	t0 = QI (QF (t0) && t1);
	if (!t0)
	{
		t1 = QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player);
	}
	if (QF (t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(dist < 400 && self.vr_ai_gate <= 0)
	t0 = QI (dist < 400.0f);
	if (t0)
	{
		t1 = E (G->self)->vr_ai_gate <= 0.0f;
	}
	if (QF (t0) && t1)
	{
		// self.th_melee();
		QCALLD (E (G->self)->th_melee);
		// return TRUE;
		return G->TRUE_;
	}
	// self.lefty = 1;
	game::self ().set (&qfields::lefty, 1.0f);
	// if(self.vr_ai_gate > 0) { self.attack_state = AS_MISSILE; return TRUE; }
	if (E (G->self)->vr_ai_gate > 0.0f)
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
void monster_armagon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_armagon);
	float sk, t0;
	int body;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/armabody.mdl", "progs/armalegs.mdl", "sound/armagon/sight.wav", "sound/armagon/death.wav") &&
	t0 = qc::VR_Has4 (qstr::progs_armabody_mdl,
	                  qstr::progs_armalegs_mdl,
	                  qstr::sound_armagon_sight_wav,
	                  qstr::sound_armagon_death_wav);
	if (t0 != 0.0f)
	{
		// VR_Has4("sound/armagon/footfall.wav", "sound/armagon/pain.wav", "sound/armagon/repel.wav", "sound/armagon/servo.wav") &&
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_armagon_footfall_wav,
		                              qstr::sound_armagon_pain_wav,
		                              qstr::sound_armagon_repel_wav,
		                              qstr::sound_armagon_servo_wav);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		// VR_Has4("sound/armagon/idle.wav", "sound/armagon/idle1.wav", "sound/armagon/idle2.wav", "sound/armagon/idle3.wav") &&
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_armagon_idle_wav,
		                              qstr::sound_armagon_idle1_wav,
		                              qstr::sound_armagon_idle2_wav,
		                              qstr::sound_armagon_idle3_wav);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		// VR_Has("sound/armagon/idle4.wav"), "Hipnotic")) { return; }
		F (OFS_RETURN) = qc::VR_Has (qstr::sound_armagon_idle4_wav);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.lefty = 0;
	self.set (&qfields::lefty, 0.0f);
	// sk = cvar_hget(cvarh_skill);
	sk = qbi::cvar_hget (G->cvarh_skill);
	// precache_model("progs/armabody.mdl");
	bi::precache_model (qstr::progs_armabody_mdl);
	// precache_model("progs/armalegs.mdl");
	bi::precache_model (qstr::progs_armalegs_mdl);
	// precache_sound("armagon/footfall.wav");
	bi::precache_sound (qstr::armagon_footfall_wav);
	// precache_sound("armagon/servo.wav");
	bi::precache_sound (qstr::armagon_servo_wav);
	// precache_sound("armagon/death.wav");
	bi::precache_sound (qstr::armagon_death_wav);
	// precache_sound("armagon/pain.wav");
	bi::precache_sound (qstr::armagon_pain_wav);
	// precache_sound("armagon/repel.wav");
	bi::precache_sound (qstr::armagon_repel_wav);
	// precache_sound("armagon/sight.wav");
	bi::precache_sound (qstr::armagon_sight_wav);
	// precache_sound("armagon/idle1.wav");
	bi::precache_sound (qstr::armagon_idle1_wav);
	// precache_sound("armagon/idle2.wav");
	bi::precache_sound (qstr::armagon_idle2_wav);
	// precache_sound("armagon/idle3.wav");
	bi::precache_sound (qstr::armagon_idle3_wav);
	// precache_sound("armagon/idle4.wav");
	bi::precache_sound (qstr::armagon_idle4_wav);
	// body = spawn();
	body = bi::spawn ().ofs ();
	// body.origin = self.origin;
	Ent (body).set (&qfields::origin, self->origin);
	// body.origin = body.origin - '0 0 64';
	Ent (body).set (&qfields::origin, E (body)->origin - glm::vec3 (0.0f, 0.0f, 64.0f));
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
	Ent (body).set (&qfields::trigger_field, self);
	// self.vr_hit_extra = body; // QVR: precise hits meet its torso (drawn by the body, not solid) as its (vr_hitmodel.cpp)
	self.set (&qfields::vr_hit_extra, Ent (body));
	// setmodel(body, "progs/armabody.mdl");
	bi::setmodel (Ent (body), qstr::progs_armabody_mdl);
	// setmodel(self, "progs/armalegs.mdl");
	bi::setmodel (self, qstr::progs_armalegs_mdl);
	// setsize(self, '-48 -48 -24', '48 48 84');
	bi::setsize (self, glm::vec3 (-48.0f, -48.0f, -24.0f), glm::vec3 (48.0f, 48.0f, 84.0f));
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setorigin(body, body.origin);
	bi::setorigin (Ent (body), E (body)->origin);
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
	qc::walkmonster_start (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_hip_mon_arma[] = {
	// hip_mon_arma.qc:319
	{fnum::armagon_stand1, 64, fnum::armagon_stand2, armagon_stand1_act}, // $lstand1.asc
	{fnum::armagon_stand2, 65, fnum::armagon_stand3, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand2.asc
	{fnum::armagon_stand3, 66, fnum::armagon_stand4, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand3.asc
	{fnum::armagon_stand4, 67, fnum::armagon_stand5, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand4.asc
	{fnum::armagon_stand5, 68, fnum::armagon_stand6, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand5.asc
	{fnum::armagon_stand6, 69, fnum::armagon_stand7, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand6.asc
	{fnum::armagon_stand7, 70, fnum::armagon_stand8, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand7.asc
	{fnum::armagon_stand8, 71, fnum::armagon_stand9, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand8.asc
	{fnum::armagon_stand9, 72, fnum::armagon_stand10, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand9.asc
	{fnum::armagon_stand10, 73, fnum::armagon_stand11, armagon_stand10_act}, // $lstand10.asc
	{fnum::armagon_stand11, 74, fnum::armagon_stand12, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand11.asc
	{fnum::armagon_stand12, 75, fnum::armagon_stand13, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand12.asc
	{fnum::armagon_stand13, 76, fnum::armagon_stand14, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand13.asc
	{fnum::armagon_stand14, 77, fnum::armagon_stand15, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand14.asc
	{fnum::armagon_stand15, 78, fnum::armagon_stand16, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand15.asc
	{fnum::armagon_stand16, 79, fnum::armagon_stand17, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand16.asc
	{fnum::armagon_stand17, 80, fnum::armagon_stand18, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand17.asc
	{fnum::armagon_stand18, 81, fnum::armagon_stand19, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand18.asc
	{fnum::armagon_stand19, 82, fnum::armagon_stand20, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $lstand19.asc
	{fnum::armagon_stand20, 83, fnum::armagon_stand1, armagon_stand20_act}, // $lstand20.asc

	// hip_mon_arma.qc:340
	{fnum::armagon_walk1, 0, fnum::armagon_walk2, [] (Ent self) { bi::movetogoal (14.0f); qc::armagon_walkthink (self); }}, // $lwalk1.asc
	{fnum::armagon_walk2, 1, fnum::armagon_walk3, [] (Ent self) { bi::movetogoal (14.0f); qc::armagon_walkthink (self); }}, // $lwalk2.asc
	{fnum::armagon_walk3, 2, fnum::armagon_walk4, armagon_walk3_act}, // $lwalk3.asc
	{fnum::armagon_walk4, 3, fnum::armagon_walk5, [] (Ent self) { bi::movetogoal (14.0f); qc::armagon_walkthink (self); }}, // $lwalk4.asc
	{fnum::armagon_walk5, 4, fnum::armagon_walk6, armagon_walk5_act}, // $lwalk5.asc
	{fnum::armagon_walk6, 5, fnum::armagon_walk7, [] (Ent self) { bi::movetogoal (14.0f); qc::armagon_walkthink (self); }}, // $lwalk6.asc
	{fnum::armagon_walk7, 6, fnum::armagon_walk8, [] (Ent self) { bi::movetogoal (14.0f); qc::armagon_walkthink (self); }}, // $lwalk7.asc
	{fnum::armagon_walk8, 7, fnum::armagon_walk9, [] (Ent self) { bi::movetogoal (14.0f); qc::armagon_walkthink (self); }}, // $lwalk8.asc
	{fnum::armagon_walk9, 8, fnum::armagon_walk10, armagon_walk9_act}, // $lwalk9.asc
	{fnum::armagon_walk10, 9, fnum::armagon_walk11, [] (Ent self) { bi::movetogoal (14.0f); qc::armagon_walkthink (self); }}, // $lwalk10.asc
	{fnum::armagon_walk11, 10, fnum::armagon_walk12, armagon_walk11_act}, // $lwalk11.asc
	{fnum::armagon_walk12, 11, fnum::armagon_walk1, [] (Ent self) { bi::movetogoal (14.0f); qc::armagon_walkthink (self); }}, // $lwalk12.asc

	// hip_mon_arma.qc:405
	{fnum::armagon_run1, 0, fnum::armagon_run2, [] (Ent) { QCPP_VM (); bi::ChangeYaw (); G->RUN_STRAIGHT_ = 1.0f; qc::ai_run (14.0f); qc::armagon_think (game::self ()); }}, // $lwalk1.asc
	{fnum::armagon_run2, 1, fnum::armagon_run3, [] (Ent) { QCPP_VM (); bi::ChangeYaw (); G->RUN_STRAIGHT_ = 1.0f; qc::ai_run (14.0f); qc::armagon_think (game::self ()); }}, // $lwalk2.asc
	{fnum::armagon_run3, 2, fnum::armagon_run4, armagon_run3_act}, // $lwalk3.asc
	{fnum::armagon_run4, 3, fnum::armagon_run5, [] (Ent) { QCPP_VM (); bi::ChangeYaw (); G->RUN_STRAIGHT_ = 1.0f; qc::ai_run (14.0f); qc::armagon_think (game::self ()); }}, // $lwalk4.asc
	{fnum::armagon_run5, 4, fnum::armagon_run6, armagon_run5_act}, // $lwalk5.asc
	{fnum::armagon_run6, 5, fnum::armagon_run7, [] (Ent) { QCPP_VM (); bi::ChangeYaw (); G->RUN_STRAIGHT_ = 1.0f; qc::ai_run (14.0f); qc::armagon_think (game::self ()); }}, // $lwalk6.asc
	{fnum::armagon_run7, 6, fnum::armagon_run8, [] (Ent) { QCPP_VM (); bi::ChangeYaw (); G->RUN_STRAIGHT_ = 1.0f; qc::ai_run (14.0f); qc::armagon_think (game::self ()); }}, // $lwalk7.asc
	{fnum::armagon_run8, 7, fnum::armagon_run9, [] (Ent) { QCPP_VM (); bi::ChangeYaw (); G->RUN_STRAIGHT_ = 1.0f; qc::ai_run (14.0f); qc::armagon_think (game::self ()); }}, // $lwalk8.asc
	{fnum::armagon_run9, 8, fnum::armagon_run10, armagon_run9_act}, // $lwalk9.asc
	{fnum::armagon_run10, 9, fnum::armagon_run11, [] (Ent) { QCPP_VM (); bi::ChangeYaw (); G->RUN_STRAIGHT_ = 1.0f; qc::ai_run (14.0f); qc::armagon_think (game::self ()); }}, // $lwalk10.asc
	{fnum::armagon_run11, 10, fnum::armagon_run12, armagon_run11_act}, // $lwalk11.asc
	{fnum::armagon_run12, 11, fnum::armagon_run1, armagon_run12_act}, // $lwalk12.asc

	// hip_mon_arma.qc:511
	{fnum::armagon_watk1, 12, fnum::armagon_watk2, [] (Ent self) { bi::ChangeYaw (); bi::walkmove (self->angles.y, 14.0f); qc::armagon_think (self); }}, // $lw0fir1.asc
	{fnum::armagon_watk2, 13, fnum::armagon_watk3, armagon_watk2_act}, // $lw0fir2.asc
	{fnum::armagon_watk3, 14, fnum::armagon_watk4, [] (Ent self) { bi::ChangeYaw (); bi::walkmove (self->angles.y, 14.0f); qc::armagon_think (self); }}, // $lw0fir3.asc
	{fnum::armagon_watk4, 15, fnum::armagon_watk5, armagon_watk4_act}, // $lw0fir4.asc
	{fnum::armagon_watk5, 16, fnum::armagon_watk6, [] (Ent self) { bi::ChangeYaw (); bi::walkmove (self->angles.y, 14.0f); qc::armagon_think (self); }}, // $lw0fir5.asc
	{fnum::armagon_watk6, 17, fnum::armagon_watk7, armagon_watk6_act}, // $lw0fir6.asc
	{fnum::armagon_watk7, 18, fnum::armagon_watk8, [] (Ent self) { bi::ChangeYaw (); bi::walkmove (self->angles.y, 14.0f); qc::armagon_think (self); }}, // $lw0fir7.asc
	{fnum::armagon_watk8, 19, fnum::armagon_watk9, armagon_watk8_act}, // $lw0fir8.asc
	{fnum::armagon_watk9, 20, fnum::armagon_watk10, [] (Ent self) { bi::ChangeYaw (); bi::walkmove (self->angles.y, 14.0f); qc::armagon_think (self); }}, // $lw0fir9.asc
	{fnum::armagon_watk10, 21, fnum::armagon_watk11, armagon_watk10_act}, // $lw0fir10.asc
	{fnum::armagon_watk11, 22, fnum::armagon_watk13, armagon_watk11_act}, // $lw0fir11.asc
	{fnum::armagon_watk13, 23, fnum::armagon_run1, armagon_watk13_act}, // $lw0fir12.asc

	// hip_mon_arma.qc:525
	{fnum::armagon_wlaseratk1, 12, fnum::armagon_wlaseratk2, [] (Ent self) { bi::ChangeYaw (); bi::walkmove (self->angles.y, 14.0f); qc::armagon_think (self); }}, // $lw0fir1.asc
	{fnum::armagon_wlaseratk2, 13, fnum::armagon_wlaseratk3, armagon_wlaseratk2_act}, // $lw0fir2.asc
	{fnum::armagon_wlaseratk3, 14, fnum::armagon_wlaseratk4, [] (Ent self) { bi::ChangeYaw (); bi::walkmove (self->angles.y, 14.0f); qc::armagon_think (self); }}, // $lw0fir3.asc
	{fnum::armagon_wlaseratk4, 15, fnum::armagon_wlaseratk5, armagon_wlaseratk4_act}, // $lw0fir4.asc
	{fnum::armagon_wlaseratk5, 16, fnum::armagon_wlaseratk6, [] (Ent self) { bi::ChangeYaw (); bi::walkmove (self->angles.y, 14.0f); qc::armagon_think (self); }}, // $lw0fir5.asc
	{fnum::armagon_wlaseratk6, 17, fnum::armagon_wlaseratk7, armagon_wlaseratk6_act}, // $lw0fir6.asc
	{fnum::armagon_wlaseratk7, 18, fnum::armagon_wlaseratk8, [] (Ent self) { bi::ChangeYaw (); bi::walkmove (self->angles.y, 14.0f); qc::armagon_think (self); }}, // $lw0fir7.asc
	{fnum::armagon_wlaseratk8, 19, fnum::armagon_wlaseratk9, armagon_wlaseratk8_act}, // $lw0fir8.asc
	{fnum::armagon_wlaseratk9, 20, fnum::armagon_wlaseratk10, [] (Ent self) { bi::ChangeYaw (); bi::walkmove (self->angles.y, 14.0f); qc::armagon_think (self); }}, // $lw0fir9.asc
	{fnum::armagon_wlaseratk10, 21, fnum::armagon_wlaseratk11, armagon_wlaseratk10_act}, // $lw0fir10.asc
	{fnum::armagon_wlaseratk11, 22, fnum::armagon_wlaseratk13, armagon_wlaseratk11_act}, // $lw0fir11.asc
	{fnum::armagon_wlaseratk13, 23, fnum::armagon_run1, armagon_wlaseratk13_act}, // $lw0fir12.asc

	// hip_mon_arma.qc:539
	{fnum::armagon_overleft1, 25, fnum::armagon_overleft2, [] (Ent self) { self.set (&qfields::count, 0.0f); qc::armagon_overleft_think (self); }}, // $lw1fir1.asc
	{fnum::armagon_overleft2, 26, fnum::armagon_overleft3, [] (Ent self) { qc::armagon_overleft_think (self); }}, // $lw1fir2.asc
	{fnum::armagon_overleft3, 27, fnum::armagon_overleft4, armagon_overleft3_act}, // $lw1fir3.asc
	{fnum::armagon_overleft4, 28, fnum::armagon_overleft5, [] (Ent self) { qc::armagon_overleft_think (self); }}, // $lw1fir4.asc
	{fnum::armagon_overleft5, 29, fnum::armagon_overleft6, armagon_overleft5_act}, // $lw1fir5.asc
	{fnum::armagon_overleft6, 30, fnum::armagon_overleft7, [] (Ent self) { qc::armagon_overleft_think (self); }}, // $lw1fir6.asc
	{fnum::armagon_overleft7, 31, fnum::armagon_overleft8, [] (Ent self) { qc::armagon_overleft_think (self); }}, // $lw1fir7.asc
	{fnum::armagon_overleft8, 32, fnum::armagon_overleft9, armagon_overleft8_act}, // $lw1fir8.asc
	{fnum::armagon_overleft9, 33, fnum::armagon_overleft10, [] (Ent self) { qc::armagon_overleft_think (self); }}, // $lw1fir9.asc
	{fnum::armagon_overleft10, 34, fnum::armagon_overleft11, armagon_overleft10_act}, // $lw1fir10.asc
	{fnum::armagon_overleft11, 35, fnum::armagon_overleft12, [] (Ent self) { self.set (&qfields::count, 1.0f); qc::armagon_overleft_think (self); }}, // $lw1fir11.asc
	{fnum::armagon_overleft12, 36, fnum::armagon_overleft13, [] (Ent self) { self.set (&qfields::count, 2.0f); qc::armagon_overleft_think (self); }}, // $lw1fir12.asc
	{fnum::armagon_overleft13, 37, fnum::armagon_overleft14, [] (Ent self) { qc::armagon_overleft_think (self); }}, // $lw1fir13.asc
	{fnum::armagon_overleft14, 38, fnum::armagon_overleft15, [] (Ent self) { qc::armagon_overleft_think (self); }}, // $lw1fir14.asc
	{fnum::armagon_overleft15, 39, fnum::armagon_run1, [] (Ent self) { qc::armagon_overleft_think (self); qc::SUB_AttackFinished (self, 1.0f); }}, // $lw1fir15.asc

	// hip_mon_arma.qc:555
	{fnum::armagon_overright1, 40, fnum::armagon_overright2, [] (Ent self) { self.set (&qfields::count, 0.0f); qc::armagon_overright_think (self); }}, // $lw2fir1.asc
	{fnum::armagon_overright2, 41, fnum::armagon_overright3, [] (Ent self) { qc::armagon_overright_think (self); }}, // $lw2fir2.asc
	{fnum::armagon_overright3, 42, fnum::armagon_overright4, armagon_overright3_act}, // $lw2fir3.asc
	{fnum::armagon_overright4, 43, fnum::armagon_overright5, [] (Ent self) { qc::armagon_overright_think (self); }}, // $lw2fir4.asc
	{fnum::armagon_overright5, 44, fnum::armagon_overright6, armagon_overright5_act}, // $lw2fir5.asc
	{fnum::armagon_overright6, 45, fnum::armagon_overright7, [] (Ent self) { self.set (&qfields::count, 2.0f); qc::armagon_overright_think (self); }}, // $lw2fir6.asc
	{fnum::armagon_overright7, 46, fnum::armagon_overright8, [] (Ent self) { qc::armagon_overright_think (self); }}, // $lw2fir7.asc
	{fnum::armagon_overright8, 47, fnum::armagon_overright9, armagon_overright8_act}, // $lw2fir8.asc
	{fnum::armagon_overright9, 48, fnum::armagon_overright10, [] (Ent self) { qc::armagon_overright_think (self); }}, // $lw2fir9.asc
	{fnum::armagon_overright10, 49, fnum::armagon_overright11, armagon_overright10_act}, // $lw2fir10.asc
	{fnum::armagon_overright11, 50, fnum::armagon_overright12, [] (Ent self) { qc::armagon_overright_think (self); }}, // $lw2fir11.asc
	{fnum::armagon_overright12, 51, fnum::armagon_run1, [] (Ent self) { qc::armagon_overright_think (self); qc::SUB_AttackFinished (self, 1.0f); }}, // $lw2fir12.asc

	// hip_mon_arma.qc:568
	{fnum::armagon_plant1, 64, fnum::armagon_plant1, [] (Ent) { qc::armagon_stand_attack (); qc::armagon_think (game::self ()); }}, // $lstand1.asc

	// hip_mon_arma.qc:570
	{fnum::armagon_stop1, 84, fnum::armagon_stop2, [] (Ent self) { qc::armagon_think (self); }}, // $tranl1.asc
	{fnum::armagon_stop2, 85, fnum::armagon_plant1, armagon_stop2_act}, // $tranl2.asc

	// hip_mon_arma.qc:575
	{fnum::armagon_satk1, 52, fnum::armagon_satk2, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire1.asc
	{fnum::armagon_satk2, 53, fnum::armagon_satk3, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire2.asc
	{fnum::armagon_satk3, 54, fnum::armagon_satk4, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire3.asc
	{fnum::armagon_satk4, 55, fnum::armagon_satk5, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire4.asc
	{fnum::armagon_satk5, 56, fnum::armagon_satk6, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire5.asc
	{fnum::armagon_satk6, 57, fnum::armagon_satk7, armagon_satk6_act}, // $lsfire6.asc
	{fnum::armagon_satk7, 58, fnum::armagon_satk8, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire7.asc
	{fnum::armagon_satk8, 59, fnum::armagon_satk9, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire8.asc
	{fnum::armagon_satk9, 60, fnum::armagon_satk10, armagon_satk9_act}, // $lsfire9.asc
	{fnum::armagon_satk10, 61, fnum::armagon_satk11, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire10.asc
	{fnum::armagon_satk11, 60, fnum::armagon_satk12, armagon_satk11_act}, // $lsfire9.asc
	{fnum::armagon_satk12, 61, fnum::armagon_satk13, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire10.asc
	{fnum::armagon_satk13, 60, fnum::armagon_satk14, armagon_satk13_act}, // $lsfire9.asc
	{fnum::armagon_satk14, 61, fnum::armagon_satk15, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire10.asc
	{fnum::armagon_satk15, 62, fnum::armagon_satk16, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire11.asc
	{fnum::armagon_satk16, 63, fnum::armagon_plant1, [] (Ent self) { qc::armagon_think (self); qc::SUB_AttackFinished (self, 0.300000012f); }}, // $lsfire12.asc

	// hip_mon_arma.qc:592
	{fnum::armagon_slaser1, 52, fnum::armagon_slaser2, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire1.asc
	{fnum::armagon_slaser2, 53, fnum::armagon_slaser3, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire2.asc
	{fnum::armagon_slaser3, 54, fnum::armagon_slaser4, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire3.asc
	{fnum::armagon_slaser4, 55, fnum::armagon_slaser5, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire4.asc
	{fnum::armagon_slaser5, 56, fnum::armagon_slaser6, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire5.asc
	{fnum::armagon_slaser6, 57, fnum::armagon_slaser7, armagon_slaser6_act}, // $lsfire6.asc
	{fnum::armagon_slaser7, 58, fnum::armagon_slaser8, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire7.asc
	{fnum::armagon_slaser8, 59, fnum::armagon_slaser9, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire8.asc
	{fnum::armagon_slaser9, 60, fnum::armagon_slaser10, armagon_slaser9_act}, // $lsfire9.asc
	{fnum::armagon_slaser10, 61, fnum::armagon_slaser11, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire10.asc
	{fnum::armagon_slaser11, 60, fnum::armagon_slaser12, armagon_slaser11_act}, // $lsfire9.asc
	{fnum::armagon_slaser12, 61, fnum::armagon_slaser13, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire10.asc
	{fnum::armagon_slaser13, 60, fnum::armagon_slaser14, armagon_slaser13_act}, // $lsfire9.asc
	{fnum::armagon_slaser14, 61, fnum::armagon_slaser15, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire10.asc
	{fnum::armagon_slaser15, 60, fnum::armagon_slaser16, armagon_slaser15_act}, // $lsfire9.asc
	{fnum::armagon_slaser16, 61, fnum::armagon_slaser17, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire10.asc
	{fnum::armagon_slaser17, 60, fnum::armagon_slaser18, armagon_slaser17_act}, // $lsfire9.asc
	{fnum::armagon_slaser18, 61, fnum::armagon_slaser19, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire10.asc
	{fnum::armagon_slaser19, 62, fnum::armagon_slaser20, [] (Ent self) { qc::armagon_think (self); }}, // $lsfire11.asc
	{fnum::armagon_slaser20, 63, fnum::armagon_plant1, [] (Ent self) { qc::armagon_think (self); qc::SUB_AttackFinished (self, 0.300000012f); }}, // $lsfire12.asc

	// hip_mon_arma.qc:615
	{fnum::armagon_die1, 84, fnum::armagon_die2, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $tranl1.asc
	{fnum::armagon_die2, 85, fnum::armagon_die3, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $tranl2.asc
	{fnum::armagon_die3, 86, fnum::armagon_die4, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $ldie1.asc
	{fnum::armagon_die4, 87, fnum::armagon_die5, armagon_die4_act}, // $ldie2.asc
	{fnum::armagon_die5, 88, fnum::armagon_die6, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $ldie3.asc
	{fnum::armagon_die6, 89, fnum::armagon_die7, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $ldie4.asc
	{fnum::armagon_die7, 90, fnum::armagon_die8, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $ldie5.asc
	{fnum::armagon_die8, 91, fnum::armagon_die9, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 2.0f); }}, // $ldie6.asc
	{fnum::armagon_die9, 92, fnum::armagon_die10, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $ldie7.asc
	{fnum::armagon_die10, 93, fnum::armagon_die11, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $ldie8.asc
	{fnum::armagon_die11, 94, fnum::armagon_die12, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $ldie9.asc
	{fnum::armagon_die12, 95, fnum::armagon_die13, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $ldie10.asc
	{fnum::armagon_die13, 96, fnum::armagon_die14, [] (Ent self) { QCPP_VM (); qc::armagon_think (self); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $ldie11.asc
	{fnum::armagon_die14, 97, fnum::armagon_die14, armagon_die14_act}, // $ldie12.asc
};
// clang-format on
extern const game::FrameTable hip_mon_arma_frames {frames_hip_mon_arma, (int)Q_COUNTOF (frames_hip_mon_arma)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void armagon_launch_missile ()
{
	float* const qg = qcvm->globals;
	qc::armagon_launch_missile (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void armagon_launch_laser ()
{
	float* const qg = qcvm->globals;
	qc::armagon_launch_laser (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void armagon_turn ()
{
	float* const qg = qcvm->globals;
	qc::armagon_turn (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void armagon_think ()
{
	float* const qg = qcvm->globals;
	qc::armagon_think (game::self ());
	QCPP_DONEG ();
}
void armagon_walkthink ()
{
	float* const qg = qcvm->globals;
	qc::armagon_walkthink (game::self ());
	QCPP_DONEG ();
}
void armagon_overleft_think ()
{
	float* const qg = qcvm->globals;
	qc::armagon_overleft_think (game::self ());
	QCPP_DONEG ();
}
void armagon_overright_think ()
{
	float* const qg = qcvm->globals;
	qc::armagon_overright_think (game::self ());
	QCPP_DONEG ();
}
void armagon_body_explode2 ()
{
	float* const qg = qcvm->globals;
	qc::armagon_body_explode2 (game::self ());
	QCPP_DONEG ();
}
void armagon_body_explode1 ()
{
	float* const qg = qcvm->globals;
	qc::armagon_body_explode1 (game::self ());
	QCPP_DONEG ();
}
void armagon_pain ()
{
	float* const qg = qcvm->globals;
	qc::armagon_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void armagon_missile_attack ()
{
	float* const qg = qcvm->globals;
	qc::armagon_missile_attack (game::self ());
	QCPP_DONEG ();
}
void armagon_repulse_attack ()
{
	float* const qg = qcvm->globals;
	qc::armagon_repulse_attack ();
	QCPP_DONEG ();
}
void armagon_stand_attack ()
{
	float* const qg = qcvm->globals;
	qc::armagon_stand_attack ();
	QCPP_DONEG ();
}
void ArmagonCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ArmagonCheckAttack ();
}
void monster_armagon ()
{
	float* const qg = qcvm->globals;
	qc::monster_armagon (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
