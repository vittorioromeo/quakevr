// ad_mon_jim.cpp -- the game code of QuakeC's ad/ad_mon_jim.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_jim.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int waitmin = 537;
constexpr int velocity_z = 18;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int pos1 = 530;
constexpr int pos1_z = 532;
constexpr int angles_z = 21;
constexpr int angles_x = 19;
constexpr int angles_y = 20;
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_jim_update = 16593;
constexpr int ad_jim_stand1 = 16594;
constexpr int ad_jim_walk1 = 16595;
constexpr int ad_jim_run1 = 16596;
constexpr int ad_jim_laser = 16597;
constexpr int ad_jim_rocket = 16598;
constexpr int ad_jim_vel = 16599;
constexpr int ad_jim_attack = 16600;
constexpr int ad_jim_fire1 = 16601;
constexpr int ad_jim_fire2 = 16602;
constexpr int ad_jim_fire3 = 16603;
constexpr int ad_jim_fire4 = 16604;
constexpr int ad_jim_fire5 = 16605;
constexpr int ad_jim_fire6 = 16606;
constexpr int ad_jim_fire7 = 16607;
constexpr int ad_jim_fire8 = 16608;
constexpr int ad_jim_fire9 = 16609;
constexpr int ad_jim_fire10 = 16610;
constexpr int ad_jim_fire11 = 16611;
constexpr int ad_jim_inpain = 16612;
constexpr int ad_jim_pain = 16613;
constexpr int ad_jim_dying1 = 16614;
constexpr int ad_jim_dying2 = 16615;
constexpr int ad_jim_is_dead = 16616;
constexpr int ad_jim_die = 16617;
constexpr int ad_monster_jim = 16618;
constexpr int ad_monster_bob = 16619;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_JimCheckAttack = 10283;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm jim_death1_wav {69241}; // "jim/death1.wav"
constexpr game::StrImm jim_explode_major_wav {69240}; // "jim/explode_major.wav"
constexpr game::StrImm jim_explode_minor_wav {69239}; // "jim/explode_minor.wav"
constexpr game::StrImm jim_gunidle2_wav {69235}; // "jim/gunidle2.wav"
constexpr game::StrImm jim_idle1_wav {69251}; // "jim/idle1.wav"
constexpr game::StrImm jim_idle2_wav {69254}; // "jim/idle2.wav"
constexpr game::StrImm jim_idle3_wav {69252}; // "jim/idle3.wav"
constexpr game::StrImm jim_laser_load_wav {69237}; // "jim/laser_load.wav"
constexpr game::StrImm jim_pain1_wav {69244}; // "jim/pain1.wav"
constexpr game::StrImm jim_pain2_wav {69245}; // "jim/pain2.wav"
constexpr game::StrImm jim_rocket_fire_wav {69236}; // "jim/rocket_fire.wav"
constexpr game::StrImm jim_rocket_hit_wav {67650}; // "jim/rocket_hit.wav"
constexpr game::StrImm jim_rocket_load_wav {69238}; // "jim/rocket_load.wav"
constexpr game::StrImm jim_sight1_wav {69246}; // "jim/sight1.wav"
constexpr game::StrImm progs_mon_jim_mdl {69243}; // "progs/mon_jim.mdl"
constexpr game::StrImm progs_mon_jimrock_mdl {69242}; // "progs/mon_jimrock.mdl"
constexpr game::StrImm was_blown_away_by_jim_nl {69250}; // " was blown away by Jim\n"
constexpr game::StrImm was_cauterized_by_jim_nl {69253}; // " was cauterized by Jim\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_jim.qc:56
void ad_jim_update (Ent self, float ad_fstate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_update);
	if (self->health < 1.0f)
	{
		return;
	}
	if (self->t_width < G->time)
	{
		self.set (&qfields::t_width, G->time + 0.899999976f);
		qc::sound (self, qk::CHAN_AUTO, qstr::jim_gunidle2_wav, 0.300000012f, qk::ad_ATTN_WEAPON);
	}
	if (self->ad_idletimer < G->time)
	{
		qc::ad_monster_idle_sound (self);
	}
	if (self->t_length < G->time)
	{
		self.set (&qfields::t_length, G->time + 0.200000003f);
		self.set (&qfields::ad_exactskin, self->ad_exactskin + 1.0f);
		if (self->ad_exactskin > 2.0f)
		{
			self.set (&qfields::ad_exactskin, 0.0f);
		}
		self.set (&qfields::skin, self->ad_exactskin);
	}
	if (self->enemy)
	{
		self.set (&qfields::ad_idlebusy, 0.0f);
		if (ad_fstate == qk::ad_JS_IDLE)
		{
			if (self->origin.z > self->oldorigin.z)
			{
				ad_fstate = qk::ad_JS_UP;
			}
			else if (self->origin.z < self->oldorigin.z)
			{
				ad_fstate = qk::ad_JS_DOWN;
			}
		}
	}
	else
	{
		if ((self->count == 0.0f) && self->ad_idlereverse)
		{
			if ((self->ad_idlebusy == qk::ad_JS_TURNLEFT) || (self->ad_idlebusy == qk::ad_JS_TURNRIGHT))
			{
				self.set (&qfields::ad_idlebusy, qk::ad_JS_IDLE);
				self.set (&qfields::ad_idlereverse, 0.0f);
				QSETF (self, fld::waitmin, 574291, (G->time + 2.0f) + (qbi::random () * 4.0f));
			}
			// else if (self.count == ad_JS_ANIMBLOCK-1 && !self.ad_idlereverse) {
		}
		else
		{
			if ((self->count == 5.0f) && !self->ad_idlereverse)
			{
				if ((self->ad_idlebusy == qk::ad_JS_IDLE) && (self->waitmin < G->time))
				{
					if ((self->velocity.x == 0.0f) && (self->velocity.y == 0.0f))
					{
						if (self->ad_idletimer < G->time)
						{
							qc::ad_monster_idle_sound (self);
						}
						self.set (&qfields::lip, qbi::random ());
						if (self->lip < 0.300000012f)
						{
							self.set (&qfields::ad_idlebusy, qk::ad_JS_TURNLEFT);
						}
						else if (self->lip < 0.600000024f)
						{
							self.set (&qfields::ad_idlebusy, qk::ad_JS_TURNRIGHT);
						}
						else if (self->lip < 0.800000012f)
						{
							self.set (&qfields::ad_idlebusy, qk::ad_JS_IDLE2);
						}
						else
						{
							self.set (&qfields::ad_idlebusy, qk::ad_JS_IDLE3);
						}
					}
				}
				else
				{
					if ((self->ad_idlebusy == qk::ad_JS_IDLE2) || (self->ad_idlebusy == qk::ad_JS_IDLE3))
					{
						self.set (&qfields::ad_idlebusy, qk::ad_JS_IDLE);
						QSETF (self, fld::waitmin, 574356, (G->time + 2.0f) + (qbi::random () * 4.0f));
					}
					else if (self->ad_idlebusy == qk::ad_JS_TURNLEFT)
					{
						self.set (&qfields::ad_idlebusy, qk::ad_JS_IDLELEFT);
						QSETF (self, fld::waitmin, 574368, (G->time + 2.0f) + (qbi::random () * 4.0f));
					}
					else if (self->ad_idlebusy == qk::ad_JS_TURNRIGHT)
					{
						self.set (&qfields::ad_idlebusy, qk::ad_JS_IDLERIGHT);
						QSETF (self, fld::waitmin, 574380, (G->time + 2.0f) + (qbi::random () * 4.0f));
					}
					else if (self->ad_idlebusy == qk::ad_JS_IDLELEFT)
					{
						if ((self->waitmin < G->time) && (qbi::random () < 0.5f))
						{
							self.set (&qfields::ad_idlebusy, qk::ad_JS_TURNLEFT);
							self.set (&qfields::ad_idlereverse, 1.0f);
						}
					}
					else if (self->ad_idlebusy == qk::ad_JS_IDLERIGHT)
					{
						if ((self->waitmin < G->time) && (qbi::random () < 0.5f))
						{
							self.set (&qfields::ad_idlebusy, qk::ad_JS_TURNRIGHT);
							self.set (&qfields::ad_idlereverse, 1.0f);
						}
					}
				}
			}
		}
		if ((self->velocity.x == 0.0f) && (self->velocity.y == 0.0f))
		{
			if (self->ad_attack_timer < G->time)
			{
				self.set (&qfields::ad_attack_timer, G->time + 1.0f);
				if (self->lip < 1.0f)
				{
					self.set (&qfields::lip, 1.0f);
				}
				else
				{
					self.set (&qfields::lip, -1.0f);
				}
				QSETF (self, fld::velocity_z, 574435, 2.0f * self->lip);
			}
		}
		else
		{
			self.set (&qfields::velocity, self->velocity * self->ad_velocityfriction);
			if ((self->velocity.x > -5.0f) && (self->velocity.x < 5.0f))
			{
				QSETF (self, fld::velocity, 574450, 0.0f);
			}
			if ((self->velocity.y > -5.0f) && (self->velocity.y < 5.0f))
			{
				QSETF (self, fld::velocity_y, 574459, 0.0f);
			}
			if ((self->velocity.z > -5.0f) && (self->velocity.z < 5.0f))
			{
				QSETF (self, fld::velocity_z, 574468, 0.0f);
			}
			self.set (&qfields::ad_attack_finished, G->time + 0.5f);
		}
	}
	if (self->ad_idlereverse != 0.0f)
	{
		self.set (&qfields::count, self->count - 1.0f);
	}
	else
	{
		self.set (&qfields::count, self->count + 1.0f);
	}
	if (self->count >= qk::ad_JS_ANIMBLOCK)
	{
		self.set (&qfields::count, 0.0f);
	}
	// if (self.count < 0) self.count = ad_JS_ANIMBLOCK-1;
	if (self->count < 0.0f)
	{
		self.set (&qfields::count, 5.0f);
	}
	if (self->ad_idlebusy > 0.0f)
	{
		ad_fstate = self->ad_idlebusy;
	}
	self.set (&qfields::frame, (ad_fstate * qk::ad_JS_ANIMBLOCK) + self->count);
	self.set (&qfields::oldorigin, self->origin);
}

// ad/ad_mon_jim.qc:180
static void ad_jim_stand1_act (Ent)
{
	QCPP_VM ();
	// void() ad_jim_stand1 =[ $idle1, ad_jim_stand1 ] {
	game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_FLY);
	qc::ad_jim_update (game::self (), qk::ad_JS_IDLE);
	qc::ad_ai_stand ();
}

// ad/ad_mon_jim.qc:186
static void ad_jim_walk1_act (Ent)
{
	QCPP_VM ();
	// void() ad_jim_walk1 =[ $idle1, ad_jim_walk1 ] {
	game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::ad_jim_update (game::self (), qk::ad_JS_IDLE);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_jim.qc:193
static void ad_jim_run1_act (Ent)
{
	QCPP_VM ();
	// void() ad_jim_run1 =[ $idle1, ad_jim_run1 ] {
	game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::ad_jim_update (game::self (), qk::ad_JS_IDLE);
	qc::ad_ai_run (16.0f);
	if (E (G->self)->ad_movespeed != 0.0f)
	{
		qc::ad_ai_face (game::self ());
	}
}

// ad/ad_mon_jim.qc:207
void ad_jim_laser (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_laser);
	// AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	if (qc::VR_AimCone_Wait (self, game::Fn (fnum::ad_jim_laser), qk::VR_AIM_NARROW) != 0.0f)
	{
		return;
	}
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
	if (!QI (qc::ad_visxray (self, Ent (t90), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 12.0f), 0.0f)))
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_LASER_FIRE), 1.0f, qk::ATTN_NORM);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	glm::vec3 ad_dir = qc::ad_SUB_orgEnemyTarget (self) + glm::vec3 (0.0f, 0.0f, 12.0f);
	glm::vec3 ad_vec = qbi::normalize (ad_dir - ad_org);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_JIMPROJ + (G->ad_skill * qk::ad_SPEED_JIMPROJSKILL));
	qc::ad_launch_projectile (self, ad_org, ad_vec, qk::ad_CT_PROJ_LASER, self->ad_attack_speed);
}

// ad/ad_mon_jim.qc:237
void ad_jim_rocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_rocket);
	// AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	if (qc::VR_AimCone_Wait (self, game::Fn (fnum::ad_jim_rocket), qk::VR_AIM_NARROW) != 0.0f)
	{
		return;
	}
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
	if (!QI (qc::ad_visxray (self, Ent (t90), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, -12.0f), 0.0f)))
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, qstr::jim_rocket_fire_wav, 1.0f, qk::ATTN_NORM);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	glm::vec3 ad_dir = qc::ad_SUB_orgEnemyTarget (self) - glm::vec3 (0.0f, 0.0f, 12.0f);
	glm::vec3 ad_vec = qbi::normalize (ad_dir - ad_org);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_JIMPROJ + (G->ad_skill * qk::ad_SPEED_JIMPROJSKILL));
	qc::ad_Launch_Missile (self, ad_org, ad_vec, glm::vec3 (0.0f, 0.0f, 0.0f), qk::ad_CT_PROJ_JIM2, self->ad_attack_speed);
}

// ad/ad_mon_jim.qc:265
void ad_jim_vel (Ent self, float ad_vspeed)
{
	const FnFrame frame (fnum::ad_jim_vel);
	qc::ad_ai_face (self);
	if (self->ad_movespeed == 0.0f)
	{
		self.set (&qfields::velocity, self->ad_attack_track * ad_vspeed);
	}
}

// ad/ad_mon_jim.qc:276
void ad_jim_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_attack);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	if (self->ad_movespeed == 0.0f)
	{
		self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	}
	bi::makevectors (self->angles);
	self.set (&qfields::pos1, G->v_up * (50.0f + (qbi::random () * 100.0f)));
	int t0 = QI (qc::ad_crandom () * 200.0f);
	self.set (&qfields::pos2, G->v_right * QF (t0));
	self.set (&qfields::ad_pos3, G->v_forward * (qbi::random () * 100.0f));
	self.set (&qfields::ad_attack_track, (self->pos1 + self->pos2) + self->ad_pos3);
	bi::traceline (self->origin, self->origin + self->ad_attack_track, 0.0f, self);
}

// ad/ad_mon_jim.qc:294
static void ad_jim_fire1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_jim_fire1 =[ $idle1, ad_jim_fire2 ] {ad_jim_update(ad_JS_IDLE);
	qc::ad_jim_update (self, qk::ad_JS_IDLE);
	if (self->ad_classtype == qk::ad_CT_MONJIM)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::jim_laser_load_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::sound (self, qk::CHAN_WEAPON, qstr::jim_rocket_load_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_jim.qc:299
static void ad_jim_fire2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_jim_fire2 =[ $idle1, ad_jim_fire3 ] {ad_jim_update(ad_JS_IDLE);ad_jim_attack();
	qc::ad_jim_update (self, qk::ad_JS_IDLE);
	qc::ad_jim_attack (self);
	if (G->ad_skill < qk::ad_SKILL_HARD)
	{
		qc::ad_jim_vel (self, 0.400000006f);
		return;
	}
	qc::ad_jim_vel (self, 1.5f);
}

// ad/ad_mon_jim.qc:303
static void ad_jim_fire3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_jim_fire3 =[ $idle1, ad_jim_fire4 ] {
	qc::ad_jim_update (self, qk::ad_JS_IDLE);
	if (G->ad_skill < qk::ad_SKILL_HARD)
	{
		qc::ad_jim_vel (self, 0.600000024f);
	}
}

// ad/ad_mon_jim.qc:305
static void ad_jim_fire4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_jim_fire4 =[ $idle1, ad_jim_fire5 ] { ad_jim_update(ad_JS_IDLE);
	qc::ad_jim_update (self, qk::ad_JS_IDLE);
	if (G->ad_skill < qk::ad_SKILL_HARD)
	{
		qc::ad_jim_vel (self, 0.800000012f);
	}
}

// ad/ad_mon_jim.qc:308
static void ad_jim_fire6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_jim_fire6 =[ $idle1, ad_jim_fire7 ] {
	qc::ad_jim_update (self, qk::ad_JS_IDLE);
	if (G->ad_skill < qk::ad_SKILL_HARD)
	{
		qc::ad_jim_vel (self, 1.20000005f);
	}
	if (self->ad_classtype == qk::ad_CT_MONJIM)
	{
		qc::ad_jim_laser (self);
		return;
	}
	qc::ad_jim_rocket (self);
}

// ad/ad_mon_jim.qc:313
static void ad_jim_fire7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_jim_fire7 =[ $idle1, ad_jim_fire8 ] {ad_jim_update(ad_JS_IDLE);
	qc::ad_jim_update (self, qk::ad_JS_IDLE);
	if (G->ad_skill < qk::ad_SKILL_HARD)
	{
		qc::ad_jim_vel (self, 1.39999998f);
	}
	if (self->ad_classtype == qk::ad_CT_MONJIM)
	{
		qc::ad_jim_laser (self);
	}
}

// ad/ad_mon_jim.qc:317
static void ad_jim_fire8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_jim_fire8 =[ $idle1, ad_jim_fire9 ] {ad_jim_update(ad_JS_IDLE);
	qc::ad_jim_update (self, qk::ad_JS_IDLE);
	if (G->ad_skill < qk::ad_SKILL_HARD)
	{
		qc::ad_jim_vel (self, 1.29999995f);
	}
	if ((self->ad_classtype == qk::ad_CT_MONJIM) && (G->ad_skill >= qk::ad_SKILL_NORMAL))
	{
		qc::ad_jim_laser (self);
	}
}

// ad/ad_mon_jim.qc:321
static void ad_jim_fire9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_jim_fire9 =[ $idle1, ad_jim_fire10] {ad_jim_update(ad_JS_IDLE);
	qc::ad_jim_update (self, qk::ad_JS_IDLE);
	if (G->ad_skill < qk::ad_SKILL_HARD)
	{
		qc::ad_jim_vel (self, 1.10000002f);
	}
	if ((self->ad_classtype == qk::ad_CT_MONJIM) && (G->ad_skill >= qk::ad_SKILL_HARD))
	{
		qc::ad_jim_laser (self);
	}
}

// ad/ad_mon_jim.qc:326
static void ad_jim_fire11_act (Ent self)
{
	QCPP_VM ();
	// void() ad_jim_fire11 =[ $idle1, ad_jim_run1 ] {ad_jim_update(ad_JS_IDLE);
	qc::ad_jim_update (self, qk::ad_JS_IDLE);
	if (qbi::random () < 0.800000012f)
	{
		qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
		return;
	}
	qc::ad_SUB_AttackFinished (self, 1.0f + (qbi::random () * 0.5f));
}

// ad/ad_mon_jim.qc:336
void ad_jim_inpain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_inpain);
	self.set (&qfields::think, game::Fn (fnum::ad_jim_inpain));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (self->ad_inpain == 0.0f)
	{
		qc::ad_particle_dust (self, self->origin, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
		self.set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
		// Pitch away from dmg
		QSETF (self, fld::pos1, 574852, qbi::random () * self->lefty);
		// Roll left / right
		int t0 = QI (qc::ad_crandom () * -10.0f);
		QSETF (self, fld::pos1_z, 574856, QF (t0));
	}
	else if (self->ad_inpain >= 5.0f)
	{
		QSETF (self, fld::angles_z, 574862, 0.0f);
		QSETF (self, fld::angles_x, 574864, 0.0f);
		self.set (&qfields::think, self->ad_th_run);
	}
	else
	{
		self.set (&qfields::pos1, self->pos1 * 1.20000005f);
		QSETV3 (self, fld::angles_x, 574877, self->angles + self->pos1);
	}
	qc::ad_jim_update (self, qk::ad_JS_PAIN);
	self.set (&qfields::ad_inpain, self->ad_inpain + 1.0f);
}

// ad/ad_mon_jim.qc:369
void ad_jim_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_pain);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	if (qbi::random () < 0.5f)
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound2, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::ad_inpain, 0.0f);
	// Hit from infront
	if (qc::ad_infront (self, ad_attacker) != 0.0f)
	{
		self.set (&qfields::lefty, 10.0f);
		// Hit from behind
	}
	else
	{
		self.set (&qfields::lefty, -10.0f);
	}
	qc::ad_jim_inpain (self);
}

// ad/ad_mon_jim.qc:397
void ad_jim_dying1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_dying1);
	self.set (&qfields::frame, qk::ad_JS_DYING + self->cnt);
	self.set (&qfields::cnt, self->cnt + 1.0f);
	bi::makevectors (self->angles);
	self.set (&qfields::velocity, (G->v_forward * 300.0f) + (G->v_up * -30.0f));
	if (self->lefty == 1.0f)
	{
		QSETF (self, fld::angles_y, 574944, self->angles.y + 10.0f);
	}
	else
	{
		QSETF (self, fld::angles_y, 574949, self->angles.y - 10.0f);
	}
	if (qbi::random () < 0.300000012f)
	{
		qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_jim_dying1));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (self->cnt > 3.0f)
	{
		// Next function
		self.set (&qfields::think, game::Fn (fnum::ad_jim_dying2));
		// Setup timer for next part
		self.set (&qfields::waitmin, G->time + 1.0f);
		// Reset death animation
		self.set (&qfields::cnt, 0.0f);
	}
}

// ad/ad_mon_jim.qc:427
void ad_jim_dying2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_dying2);
	self.set (&qfields::frame, qk::ad_JS_DYING + self->cnt);
	self.set (&qfields::cnt, self->cnt + 1.0f);
	if (self->cnt > 5.0f)
	{
		self.set (&qfields::cnt, 0.0f);
	}
	if (qbi::random () > 0.699999988f)
	{
		qc::ad_SpawnExplosion (qk::ad_EXPLODE_MED, self->origin, qstr::jim_explode_minor_wav);
	}
	else
	{
		if (qbi::random () < 0.300000012f)
		{
			qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
		}
	}
	bi::makevectors (self->angles);
	// Collision + touch
	self.set (&qfields::solid, qk::SOLID_BBOX);
	self.set (&qfields::velocity, (self->velocity * 0.200000003f) + ((G->v_forward * 100.0f) * 0.800000012f));
	glm::vec3 v0 = qbi::normalize (self->velocity) * 300.0f;
	self.set (&qfields::velocity, v0);
	QSETF (self, fld::velocity_z, 575022, self->velocity.z - 200.0f);
	if (self->lefty == 1.0f)
	{
		QSETF (self, fld::angles_y, 575029, self->angles.y + 10.0f);
	}
	else
	{
		QSETF (self, fld::angles_y, 575034, self->angles.y - 10.0f);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (self->waitmin < G->time)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_jim_is_dead));
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_jim_dying2));
}

// ad/ad_mon_jim.qc:456
void ad_jim_is_dead (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_is_dead);
	self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	qc::ad_particle_dust (self, self->origin, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
	qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
	qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_BIG, self->origin, qstr::jim_explode_major_wav);
	qc::ad_entity_hide (self);
}

// ad/ad_mon_jim.qc:472
void ad_jim_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_die);
	qc::ad_monster_death_precheck ();
	qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	qc::sound (G->self, qk::CHAN_ITEM, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	qc::sound (G->self, qk::ad_CHAN_FEET, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	qc::sound (G->self, qk::ad_CHAN_EXTRA1, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	qc::sound (G->self, qk::ad_CHAN_EXTRA2, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::jim_death1_wav, 1.0f, qk::ATTN_NORM);
	// No world colision
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	// Free velocity movement
	game::self ().set (&qfields::movetype, qk::MOVETYPE_FLY);
	// still can touch stuff
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_jim_is_dead));
	// Death frame 0
	game::self ().set (&qfields::cnt, 0.0f);
	// Make sure turret mode off
	game::self ().set (&qfields::ad_movespeed, 0.0f);
	QSETF (G->self, fld::avelocity_x, 575133, (qbi::random () * 50.0f) - 100.0f);
	QSETF (G->self, fld::avelocity_y, 575138, (qbi::random () * 50.0f) - 100.0f);
	QSETF (G->self, fld::avelocity_z, 575143, (qbi::random () * 50.0f) - 100.0f);
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::lefty, 1.0f);
	}
	else
	{
		game::self ().set (&qfields::lefty, 0.0f);
	}
	qc::ad_particle_dust (game::self (), E (G->self)->origin, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_BIG, E (G->self)->origin, qstr::jim_explode_minor_wav);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 50.0f, 150.0f);
	qc::ad_jim_dying1 (game::self ());
}

// ad/ad_mon_jim.qc:516
void ad_monster_jim ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_jim);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_JIM_ROCKET) != 0.0f)
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_mon_jimrock_mdl);
		}
	}
	else if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_mon_jim_mdl);
	}
	bi::precache_model (self->mdl);
	bi::precache_sound (qstr::jim_death1_wav);
	self.set (&qfields::ad_pain_sound, qstr::jim_pain1_wav);
	self.set (&qfields::ad_pain_sound2, qstr::jim_pain2_wav);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound2);
	bi::precache_sound (qstr::jim_explode_minor_wav);
	bi::precache_sound (qstr::jim_explode_major_wav);
	// Long buzzing sound
	bi::precache_sound (qstr::jim_gunidle2_wav);
	self.set (&qfields::ad_sight_sound, qstr::jim_sight1_wav);
	bi::precache_sound (self->ad_sight_sound);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_SHORT);
	}
	// Special explosion death
	self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	self.set (&qfields::ad_gibbed, 0.0f);
	// Sometimes flinch
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// Silent feet
	self.set (&qfields::ad_steptype, qk::ad_FS_FLYING);
	// No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// No humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, qk::ad_MONAI_ABOVEDIST);
	}
	// Used for wing angles
	self.set (&qfields::oldorigin, self->origin);
	if (self->ad_velocityfriction <= 0.0f)
	{
		self.set (&qfields::ad_velocityfriction, 0.800000012f + (qbi::random () * 0.100000001f));
	}
	// Rotate gun idle states
	self.set (&qfields::ad_idlebusy, 0.0f);
	// Reverse direction for idle
	self.set (&qfields::ad_idlereverse, 0.0f);
	// front of laser/rocket
	self.set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 0.0f, -10.0f));
	// Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_JimCheckAttack));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_jim_stand1));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_jim_walk1));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_jim_run1));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_jim_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_jim_die));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_jim_fire1));
	self.set (&qfields::ad_classgroup, qk::ad_CG_ROBOT);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEFLY);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_JIM_ROCKET) != 0.0f)
	{
		self.set (&qfields::ad_classtype, qk::ad_CT_MONJIMROCKET);
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 50.0f);
		}
		self.set (&qfields::ad_deathstring, qstr::was_blown_away_by_jim_nl);
		// Has explosive attack
		self.set (&qfields::ad_attack_explosive, 1.0f);
		self.set (&qfields::ad_idle_sound, qstr::jim_idle1_wav);
		self.set (&qfields::ad_idle_sound2, qstr::jim_idle3_wav);
		bi::precache_sound (self->ad_idle_sound);
		bi::precache_sound (self->ad_idle_sound2);
		// Wind up
		bi::precache_sound (qstr::jim_rocket_load_wav);
		// Fire
		bi::precache_sound (qstr::jim_rocket_fire_wav);
		// Impact
		bi::precache_sound (qstr::jim_rocket_hit_wav);
	}
	else
	{
		self.set (&qfields::ad_classtype, qk::ad_CT_MONJIM);
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 100.0f);
		}
		self.set (&qfields::ad_deathstring, qstr::was_cauterized_by_jim_nl);
		self.set (&qfields::ad_idle_sound, qstr::jim_idle1_wav);
		self.set (&qfields::ad_idle_sound2, qstr::jim_idle2_wav);
		bi::precache_sound (self->ad_idle_sound);
		bi::precache_sound (self->ad_idle_sound2);
		// Enforcer laser model
		bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
		// Wind up
		bi::precache_sound (qstr::jim_laser_load_wav);
		// Fire
		bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
		// Impact
		bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	}
	qc::ad_monster_start ();
}

// ad/ad_mon_jim.qc:615
void ad_monster_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_bob);
	qc::ad_monster_jim ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_jim[] = {
	// ad/ad_mon_jim.qc:180
	{fnum::ad_jim_stand1, 0, fnum::ad_jim_stand1, ad_jim_stand1_act}, // $idle1

	// ad/ad_mon_jim.qc:186
	{fnum::ad_jim_walk1, 0, fnum::ad_jim_walk1, ad_jim_walk1_act}, // $idle1

	// ad/ad_mon_jim.qc:193
	{fnum::ad_jim_run1, 0, fnum::ad_jim_run1, ad_jim_run1_act}, // $idle1

	// ad/ad_mon_jim.qc:294
	{fnum::ad_jim_fire1, 0, fnum::ad_jim_fire2, ad_jim_fire1_act}, // $idle1
	{fnum::ad_jim_fire2, 0, fnum::ad_jim_fire3, ad_jim_fire2_act}, // $idle1
	{fnum::ad_jim_fire3, 0, fnum::ad_jim_fire4, ad_jim_fire3_act}, // $idle1
	{fnum::ad_jim_fire4, 0, fnum::ad_jim_fire5, ad_jim_fire4_act}, // $idle1
	{fnum::ad_jim_fire5, 0, fnum::ad_jim_fire6, [] (Ent self) { qc::ad_jim_update (self, qk::ad_JS_IDLE); qc::ad_jim_vel (self, 1.0f); }}, // $idle1
	{fnum::ad_jim_fire6, 0, fnum::ad_jim_fire7, ad_jim_fire6_act}, // $idle1
	{fnum::ad_jim_fire7, 0, fnum::ad_jim_fire8, ad_jim_fire7_act}, // $idle1
	{fnum::ad_jim_fire8, 0, fnum::ad_jim_fire9, ad_jim_fire8_act}, // $idle1
	{fnum::ad_jim_fire9, 0, fnum::ad_jim_fire10, ad_jim_fire9_act}, // $idle1
	{fnum::ad_jim_fire10, 0, fnum::ad_jim_fire11, [] (Ent self) { qc::ad_jim_update (self, qk::ad_JS_IDLE); qc::ad_jim_vel (self, 0.5f); }}, // $idle1
	{fnum::ad_jim_fire11, 0, fnum::ad_jim_run1, ad_jim_fire11_act}, // $idle1
};
// clang-format on
extern const game::FrameTable ad_mon_jim_frames {frames_ad_mon_jim, (int)Q_COUNTOF (frames_ad_mon_jim)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
