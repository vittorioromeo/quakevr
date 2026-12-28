// ad_mon_lostsoul.cpp -- the game code of QuakeC's ad/ad_mon_lostsoul.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_lostsoul.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int skin = 31;
constexpr int velocity_z = 18;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int avelocity_y = 23;
constexpr int think = 44;
constexpr int angles_z = 21;
constexpr int angles_x = 19;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_lost_update = 16620;
constexpr int ad_lost_flymode = 16621;
constexpr int ad_lost_stepmode = 16622;
constexpr int ad_lost_stand1 = 16623;
constexpr int ad_lost_guard1 = 16624;
constexpr int ad_lost_walk1 = 16625;
constexpr int ad_lost_run1 = 16626;
constexpr int ad_lost_charge_touch = 16627;
constexpr int ad_lost_charge1 = 16628;
constexpr int ad_lost_charge2 = 16629;
constexpr int ad_lost_bite = 16630;
constexpr int ad_lost_melee2 = 16631;
constexpr int ad_lost_melee1 = 16632;
constexpr int ad_lost_growangle = 16633;
constexpr int ad_lost_grow1 = 16634;
constexpr int ad_lost_grow2 = 16635;
constexpr int ad_lost_grow3 = 16636;
constexpr int ad_lost_grow4 = 16637;
constexpr int ad_lost_grow5 = 16638;
constexpr int ad_lost_grow6 = 16639;
constexpr int ad_lost_grow7 = 16640;
constexpr int ad_lost_grow8 = 16641;
constexpr int ad_lost_grow9 = 16642;
constexpr int ad_lost_grow10 = 16643;
constexpr int ad_lost_grow = 16644;
constexpr int ad_lost_inpain = 16645;
constexpr int ad_lost_pain = 16646;
constexpr int ad_lost_die1 = 16647;
constexpr int ad_lost_die2 = 16648;
constexpr int ad_lost_die = 16649;
constexpr int ad_monster_lostsoul = 16650;
constexpr int ad_monster_skullwizminion = 16651;
constexpr int ad_setup_lostsoul = 16652;
constexpr int ad_minion_lostsoul = 16653;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_LostCheckAttack = 10282;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm lostsoul_bite_wav {69256}; // "lostsoul/bite.wav"
constexpr game::StrImm lostsoul_charge_wav {69255}; // "lostsoul/charge.wav"
constexpr game::StrImm lostsoul_death_wav {69257}; // "lostsoul/death.wav"
constexpr game::StrImm lostsoul_idle1_wav {69259}; // "lostsoul/idle1.wav"
constexpr game::StrImm lostsoul_idle2_wav {69260}; // "lostsoul/idle2.wav"
constexpr game::StrImm lostsoul_pain1_wav {69261}; // "lostsoul/pain1.wav"
constexpr game::StrImm monster_lostsoul {57087}; // "monster_lostsoul"
constexpr game::StrImm progs_mon_lostsoul_mdl {69258}; // "progs/mon_lostsoul.mdl"
constexpr game::StrImm was_found_by_a_lost_soul {69262}; // " was found by a Lost Soul\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_lostsoul.qc:66
void ad_lost_update (Ent self, float ad_fstate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_update);
	float t1;
	float t0;
	if (self->health < 1.0f)
	{
		return;
	}
	if ((self->ad_idletimer < G->time) && (self->state == qk::ad_LOST_STATE_RUN))
	{
		qc::ad_monster_idle_sound (self);
	}
	if (self->t_length < G->time)
	{
		qc::ad_particle_explode (self,
		                         self->origin + glm::vec3 (0.0f, 0.0f, 12.0f),
		                         self->state,
		                         1.0f,
		                         qk::ad_PARTICLE_BURST_YELLOW,
		                         qk::ad_PARTICLE_BURST_LOSTUP);
		self.set (&qfields::t_length, G->time + 0.200000003f);
		self.set (&qfields::ad_exactskin, self->ad_exactskin + 1.0f);
		if (self->ad_exactskin > 5.0f)
		{
			self.set (&qfields::ad_exactskin, 0.0f);
		}
		QSETF (self, fld::skin, 575379, self->ad_exactskin);
	}
	if ((self->state == qk::ad_LOST_STATE_STAND) || (self->state == qk::ad_LOST_STATE_GUARD))
	{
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
				QSETF (self, fld::velocity_z, 575411, 2.0f * self->lip);
			}
		}
		else
		{
			self.set (&qfields::velocity, self->velocity * self->ad_velocityfriction);
			if ((self->velocity.x > -5.0f) && (self->velocity.x < 5.0f))
			{
				QSETF (self, fld::velocity, 575426, 0.0f);
			}
			if ((self->velocity.y > -5.0f) && (self->velocity.y < 5.0f))
			{
				QSETF (self, fld::velocity_y, 575435, 0.0f);
			}
			if ((self->velocity.z > -5.0f) && (self->velocity.z < 5.0f))
			{
				QSETF (self, fld::velocity_z, 575444, 0.0f);
			}
		}
	}
	if (self->state == qk::ad_LOST_STATE_GUARD)
	{
		if (self->ad_meleeattack < G->time)
		{
			t0 = G->time + 4.0f;
			t1 = qbi::random ();
			t1 = t1 + qbi::random ();
			self.set (&qfields::ad_meleeattack, t0 + (t1 + (qbi::random () * 4.0f)));
			if (qbi::random () < 0.5f)
			{
				self.set (&qfields::lefty, 1.0f);
			}
			else
			{
				self.set (&qfields::lefty, -1.0f);
			}
			self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			QSETF (self, fld::avelocity_y, 575475, self->lefty * 50.0f);
			self.set (&qfields::ad_attack_sidestep, 0.0f);
			self.set (&qfields::ad_attack_sidedeny, qbi::rint (4.0f + (qbi::random () * 4.0f)));
		}
		self.set (&qfields::ad_attack_sidestep, self->ad_attack_sidestep + 1.0f);
		t1 = self->ad_attack_sidedeny;
		if (self->ad_attack_sidestep > t1)
		{
			self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		else
		{
			t1 = QF (QCPP_ADDRESS (self, fld::avelocity_y, 575498));
			QCPP_STOREP (QI (t1), QI (self->avelocity.y * 1.25f));
		}
		t0 = self->ad_lostenemy.bits ();
		if (QI (t0))
		{
			t1 = self->ad_losttimer < G->time;
		}
		if (t0 && t1)
		{
			self.set (&qfields::ad_losttimer, qk::ad_LARGE_TIMER);
			if (E (self->ad_lostenemy)->health < 0.0f)
			{
				self.set (&qfields::ad_lostenemy, G->world);
			}
			else
			{
				self.set (&qfields::enemy, self->ad_lostenemy);
				t1 = QF (QCPP_ADDRESS (self, fld::think, 575519));
				QCPP_STOREP (QI (t1), self->ad_th_run);
				self.set (&qfields::state, qk::ad_LOST_STATE_RUN);
				qc::ad_FoundHuntTarget (self, 0.0f);
			}
		}
	}
	if ((self->state == qk::ad_LOST_STATE_STAND) || (self->state == qk::ad_LOST_STATE_WALK))
	{
		if ((self->count == 0.0f) && self->ad_idlereverse)
		{
			if ((self->ad_idlebusy == qk::ad_LOST_TURNLEFT) || (self->ad_idlebusy == qk::ad_LOST_TURNRIGHT))
			{
				self.set (&qfields::ad_idlebusy, qk::ad_LOST_IDLE);
				self.set (&qfields::ad_idlereverse, 0.0f);
				self.set (&qfields::waitmin, (G->time + 2.0f) + (qbi::random () * 4.0f));
			}
			// else if (self.count == ad_LOST_ANIMBLOCK-1 && !self.ad_idlereverse) {
		}
		else
		{
			if ((self->count == 5.0f) && !self->ad_idlereverse)
			{
				if (self->state == qk::ad_LOST_STATE_WALK)
				{
					if (self->ad_idlebusy == qk::ad_LOST_IDLELEFT)
					{
						self.set (&qfields::ad_idlebusy, qk::ad_LOST_TURNLEFT);
						self.set (&qfields::ad_idlereverse, 1.0f);
					}
					else if (self->ad_idlebusy == qk::ad_LOST_IDLERIGHT)
					{
						self.set (&qfields::ad_idlebusy, qk::ad_LOST_TURNRIGHT);
						self.set (&qfields::ad_idlereverse, 1.0f);
					}
					else
					{
						self.set (&qfields::ad_idlebusy, qk::ad_LOST_IDLE);
						self.set (&qfields::waitmin, (G->time + 2.0f) + (qbi::random () * 4.0f));
					}
				}
				else
				{
					if ((self->ad_idlebusy == qk::ad_LOST_IDLE) && (self->waitmin < G->time))
					{
						self.set (&qfields::lip, qbi::random ());
						if (self->lip < 0.400000006f)
						{
							self.set (&qfields::ad_idlebusy, qk::ad_LOST_TURNLEFT);
						}
						else if (self->lip < 0.600000024f)
						{
							self.set (&qfields::ad_idlebusy, qk::ad_LOST_TURNRIGHT);
						}
						else if (self->lip < 0.800000012f)
						{
							self.set (&qfields::ad_idlebusy, qk::ad_LOST_IDLEB);
						}
						else
						{
							self.set (&qfields::ad_idlebusy, qk::ad_LOST_IDLEF);
						}
					}
					else
					{
						if ((self->ad_idlebusy == qk::ad_LOST_IDLEB) || (self->ad_idlebusy == qk::ad_LOST_IDLEF))
						{
							self.set (&qfields::ad_idlebusy, qk::ad_LOST_IDLE);
							self.set (&qfields::waitmin, (G->time + 2.0f) + (qbi::random () * 4.0f));
						}
						else if (self->ad_idlebusy == qk::ad_LOST_TURNLEFT)
						{
							self.set (&qfields::ad_idlebusy, qk::ad_LOST_IDLELEFT);
							self.set (&qfields::waitmin, (G->time + 2.0f) + (qbi::random () * 4.0f));
						}
						else if (self->ad_idlebusy == qk::ad_LOST_TURNRIGHT)
						{
							self.set (&qfields::ad_idlebusy, qk::ad_LOST_IDLERIGHT);
							self.set (&qfields::waitmin, (G->time + 2.0f) + (qbi::random () * 4.0f));
						}
						else if (self->ad_idlebusy == qk::ad_LOST_IDLELEFT)
						{
							if (self->waitmin < G->time && qbi::random () < 0.5f)
							{
								self.set (&qfields::ad_idlebusy, qk::ad_LOST_TURNLEFT);
								self.set (&qfields::ad_idlereverse, 1.0f);
							}
						}
						else if (self->ad_idlebusy == qk::ad_LOST_IDLERIGHT)
						{
							if (self->waitmin < G->time && qbi::random () < 0.5f)
							{
								self.set (&qfields::ad_idlebusy, qk::ad_LOST_TURNRIGHT);
								self.set (&qfields::ad_idlereverse, 1.0f);
							}
						}
					}
				}
			}
		}
	}
	else
	{
		self.set (&qfields::ad_idlereverse, 0.0f);
		self.set (&qfields::ad_idlebusy, 0.0f);
	}
	if (self->ad_idlereverse != 0.0f)
	{
		self.set (&qfields::count, self->count - 1.0f);
	}
	else
	{
		self.set (&qfields::count, self->count + 1.0f);
	}
	if (self->count >= qk::ad_LOST_ANIMBLOCK)
	{
		self.set (&qfields::count, 0.0f);
	}
	// if (self.count < 0) self.count = ad_LOST_ANIMBLOCK-1;
	if (self->count < 0.0f)
	{
		self.set (&qfields::count, 5.0f);
	}
	if (self->ad_idlebusy > 0.0f)
	{
		ad_fstate = self->ad_idlebusy;
	}
	self.set (&qfields::frame, (ad_fstate * qk::ad_LOST_ANIMBLOCK) + self->count);
	self.set (&qfields::oldorigin, self->origin);
}

// ad/ad_mon_lostsoul.qc:230
void ad_lost_flymode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_flymode);
	// Reset just in case
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	// Turn body into projectile
	self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
}

// ad/ad_mon_lostsoul.qc:239
void ad_lost_stepmode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_stepmode);
	// Back to regular movement
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// Cancel any rotation velocity
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// Reset any X/Y angles
	QSETF (self, fld::angles_z, 575745, 0.0f);
	QSETF (self, fld::angles_x, 575747, 0.0f);
	// Always reset
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	// Back to discreet movement
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
}

// ad/ad_mon_lostsoul.qc:251
static void ad_lost_stand1_act (Ent)
{
	QCPP_VM ();
	// void() ad_lost_stand1 = [ $idle1, ad_lost_stand1 ] {
	if (E (G->self)->state != qk::ad_LOST_STATE_GUARD)
	{
		game::self ().set (&qfields::state, qk::ad_LOST_STATE_STAND);
	}
	// allow velocity updates
	qc::ad_lost_flymode (game::self ());
	// Update skin + velocity
	qc::ad_lost_update (game::self (), qk::ad_LOST_IDLE);
	qc::ad_ai_stand ();
}

// ad/ad_mon_lostsoul.qc:257
void ad_lost_guard1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_guard1);
	game::self ().set (&qfields::state, qk::ad_LOST_STATE_GUARD);
	game::playFrame (game::Fn (fnum::ad_lost_stand1));
}

// ad/ad_mon_lostsoul.qc:259
static void ad_lost_walk1_act (Ent)
{
	QCPP_VM ();
	// void() ad_lost_walk1 = [ $idle1, ad_lost_walk1 ] {
	game::self ().set (&qfields::state, qk::ad_LOST_STATE_WALK);
	// back to discreet step mode
	qc::ad_lost_stepmode (game::self ());
	// Update skin
	qc::ad_lost_update (game::self (), qk::ad_LOST_IDLE);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_lostsoul.qc:265
static void ad_lost_run1_act (Ent)
{
	QCPP_VM ();
	// void() ad_lost_run1 = [ $idle1, ad_lost_run1 ] {
	game::self ().set (&qfields::state, qk::ad_LOST_STATE_RUN);
	// back to discreet step mode
	qc::ad_lost_stepmode (game::self ());
	// Update skin
	qc::ad_lost_update (game::self (), qk::ad_LOST_IDLE);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_lostsoul.qc:276
void ad_lost_charge_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_charge_touch);
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	game::self ().set (&qfields::think, E (G->self)->ad_th_run);
	if ((E (G->self)->ad_classtype != E (G->other)->ad_classtype) && E (G->other)->takedamage)
	{
		qc::ad_T_Damage (G->other, G->self, G->self, qk::ad_DAMAGE_LOSTCHARGE, qk::ad_DAMARMOR);
		// ad_spawn_touchblood (self, other, ad_DAMAGE_LOSTCHARGE*3);
		qc::ad_spawn_touchblood (G->self, G->other, 30.0f);
		if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			game::self ().set (&qfields::ad_lostsearch, 0.0f);
			bi::makevectors (E (G->self)->angles);
			G->other.set (&qfields::velocity,
			              E (G->other)->velocity + ((G->v_forward * 200.0f) + glm::vec3 (0.0f, 0.0f, 50.0f)));
		}
	}
}

// ad/ad_mon_lostsoul.qc:298
void ad_lost_charge1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_charge1);
	qc::sound (self, qk::CHAN_WEAPON, qstr::lostsoul_charge_wav, 1.0f, qk::ATTN_NORM);
	// reset start of animation block
	self.set (&qfields::count, 0.0f);
	// allow velocity updates
	qc::ad_lost_flymode (self);
	// Update skin
	qc::ad_lost_update (self, qk::ad_LOST_CHARGE);
	if (G->ad_skill < qk::ad_SKILL_HARD)
	{
		self.set (&qfields::ad_lostsearch, 0.0f);
	}
	// reset speed updates
	self.set (&qfields::cnt, 0.0f);
	// Initial speed
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_LOSTSTART);
	// Aim towards head
	glm::vec3 v0 = qc::ad_SUB_orgEnemyTarget (self) + glm::vec3 (0.0f, 0.0f, 12.0f);
	self.set (&qfields::pos1, v0);
	// Vector direction
	self.set (&qfields::pos2, qbi::normalize (self->pos1 - self->origin));
	// Damage/end function
	self.set (&qfields::touch, game::Fn (fnum::ad_lost_charge_touch));
	// Launch body missile!
	v0 = self->pos2 * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	// Turn straight away
	bi::vectoangles (self->velocity);
	QSETV3 (self, fld::angles_x, 575861, QV (OFS_RETURN));
	self.set (&qfields::think, self->ad_th_charge);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_lostsoul.qc:322
void ad_lost_charge2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_charge2);
	if (self->health < 1.0f)
	{
		return;
	}
	qc::ad_lost_update (self, qk::ad_LOST_CHARGE);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// speed updates
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// End of charge attack
	if (self->cnt > 12.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
		return;
	}
	if (self->ad_attack_speed < qk::ad_SPEED_LOSTMAX)
	{
		self.set (&qfields::ad_attack_speed, self->ad_attack_speed + qk::ad_SPEED_LOSTCHARGE);
	}
	glm::vec3 v0 = self->pos2 * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	self.set (&qfields::think, self->ad_th_charge);
}

// ad/ad_mon_lostsoul.qc:343
void ad_lost_bite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_bite);
	int ad_enemy_targ = qc::ad_SUB_entEnemyTarget (game::self ()).ofs ();
	if (!ad_enemy_targ)
	{
		return;
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// Get closer for extra bite
	qc::ad_ai_charge (game::self (), 10.0f);
	// Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// Too far away // AD support: reach and melee arc (fight.qc V
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEELOSTSOUL, 0.0f);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (575924, 3, game::entrySelf<qc::VR_MeleeBlow>);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	if (E (ad_enemy_targ)->takedamage < 1.0f)
	{
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::lostsoul_bite_wav, 1.0f, qk::ATTN_NORM);
	float t0 = qbi::random ();
	t0 = t0 + qbi::random ();
	float ad_ldmg = (t0 + qbi::random ()) * 3.0f;
	qc::ad_T_Damage (Ent (ad_enemy_targ), G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	qc::ad_spawn_touchblood (G->self, Ent (ad_enemy_targ), ad_ldmg * 3.0f);
}

// ad/ad_mon_lostsoul.qc:374
void ad_lost_melee2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_melee2);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// Update skin
	qc::ad_lost_update (game::self (), qk::ad_LOST_MELEE);
	// Next frame
	game::self ().set (&qfields::cnt, E (G->self)->cnt + 1.0f);
	if (E (G->self)->cnt == 3.0f)
	{
		qc::ad_lost_bite ();
	}
	if (E (G->self)->cnt >= 5.0f)
	{
		game::self ().set (&qfields::think, E (G->self)->ad_th_run);
	}
	else
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_lost_melee2));
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_lostsoul.qc:398
void ad_lost_melee1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_melee1);
	// reset start of animation block
	self.set (&qfields::count, 0.0f);
	// Reset bite frame counter
	self.set (&qfields::cnt, 0.0f);
	// stay in flymode just in case collison probs
	qc::ad_lost_flymode (self);
	// Update skin
	qc::ad_lost_update (self, qk::ad_LOST_MELEE);
	self.set (&qfields::think, game::Fn (fnum::ad_lost_melee2));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_lostsoul.qc:411
void ad_lost_growangle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_growangle);
	QSETF (self, fld::angles_y, 576005, self->angles.y + self->lefty);
}

// ad/ad_mon_lostsoul.qc:421
static void ad_lost_grow10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_lost_grow10= [ $grow10, ad_lost_run1 ] {
	if (bi::pointcontents (self->origin) == qk::CONTENT_SOLID)
	{
		self.set (&qfields::health, self->ad_gibhealth);
		qc::ad_Killed (G->self, G->self);
		return;
	}
	self.set (&qfields::state, qk::ad_LOST_STATE_RUN);
	self.set (&qfields::count, 0.0f);
	// Update skin
	qc::ad_lost_update (self, qk::ad_LOST_IDLE);
	QSETF (G->self, fld::angles_y, 576055, self->angles.y + self->lefty);
	qc::ad_FoundHuntTarget (self, 1.0f);
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_lost_stand1));
	self.set (&qfields::ad_th_altstand, game::Fn (fnum::ad_lost_guard1));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_lost_walk1));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_lost_run1));
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_lost_melee1));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_lost_charge1));
	self.set (&qfields::ad_th_charge, game::Fn (fnum::ad_lost_charge2));
	if ((self->health > 0.0f) && self->enemy.bits ())
	{
		qc::ad_ai_face (self);
		self.set (&qfields::think, self->ad_th_missile);
	}
}

// ad/ad_mon_lostsoul.qc:457
void ad_lost_grow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow);
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_SUB_Null));
	if (qbi::random () < 0.5f)
	{
		self.set (&qfields::lefty, 36.0f);
	}
	else
	{
		self.set (&qfields::lefty, -36.0f);
	}
	qc::ad_monster_sightsound (self);
	qc::ad_lost_stepmode (self);
	game::playFrame (game::Fn (fnum::ad_lost_grow1));
}

// ad/ad_mon_lostsoul.qc:471
void ad_lost_inpain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_inpain);
	qc::ad_lost_update (self, self->ad_attack_rage);
	self.set (&qfields::ad_inpain, self->ad_inpain + 1.0f);
	if (self->ad_inpain >= 5.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
	}
	else
	{
		self.set (&qfields::think, game::Fn (fnum::ad_lost_inpain));
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_lostsoul.qc:484
void ad_lost_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_pain);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	if (self->state != qk::ad_LOST_STATE_PAIN)
	{
		qc::ad_lost_stepmode (self);
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
	}
	// Hit from infront
	if (qc::ad_infront (self, ad_attacker) != 0.0f)
	{
		self.set (&qfields::ad_attack_rage, qk::ad_LOST_PAINB);
		// Hit from behind
	}
	else
	{
		self.set (&qfields::ad_attack_rage, qk::ad_LOST_PAINF);
	}
	self.set (&qfields::state, qk::ad_LOST_STATE_PAIN);
	self.set (&qfields::count, 0.0f);
	self.set (&qfields::ad_inpain, 0.0f);
	qc::ad_lost_inpain (self);
}

// ad/ad_mon_lostsoul.qc:507
static void ad_lost_die2_act (Ent)
{
	QCPP_VM ();
	// void() ad_lost_die2 = [ $pain2, ad_lost_die2 ] {
	qc::ad_T_RadiusDamage (G->self, G->self, qk::ad_DAMAGE_LOSTSOUL, G->world, qk::ad_DAMAGEALL);
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::lip, qk::ad_EXPLODE_SMALL);
	}
	else
	{
		if (qbi::random () < 0.899999976f)
		{
			game::self ().set (&qfields::lip, qk::ad_EXPLODE_MED);
		}
		else
		{
			game::self ().set (&qfields::lip, qk::ad_EXPLODE_BIG);
		}
	}
	qc::ad_SpawnExplosion (E (G->self)->lip, E (G->self)->origin, qstr::lostsoul_death_wav);
	qc::ad_entity_remove (G->self, 0.100000001f);
}

// ad/ad_mon_lostsoul.qc:520
void ad_lost_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_die);
	qc::ad_monster_death_precheck ();
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_FLY));
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	game::playFrame (game::Fn (fnum::ad_lost_die1));
}

// ad/ad_mon_lostsoul.qc:535
void ad_monster_lostsoul ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_lostsoul);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::mdl, qstr::progs_mon_lostsoul_mdl);
	bi::precache_model (self->mdl);
	self.set (&qfields::ad_idle_sound, qstr::lostsoul_idle1_wav);
	self.set (&qfields::ad_idle_sound2, qstr::lostsoul_idle2_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound2);
	// charge hiss/scream
	bi::precache_sound (qstr::lostsoul_charge_wav);
	// chomp with teeth
	bi::precache_sound (qstr::lostsoul_bite_wav);
	self.set (&qfields::ad_pain_sound, qstr::lostsoul_pain1_wav);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (qstr::lostsoul_death_wav);
	if (self->ad_classtype != qk::ad_CT_CACHELOSTSOUL)
	{
		qc::ad_setup_lostsoul ();
	}
}

// ad/ad_mon_lostsoul.qc:559
void ad_monster_skullwizminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_skullwizminion);
	const Ent self = game::self ();
	self.set (&qfields::ad_classtype, qk::ad_CT_CACHELOSTSOUL);
	qc::ad_monster_lostsoul ();
}

// ad/ad_mon_lostsoul.qc:566
void ad_setup_lostsoul ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_lostsoul);
	const Ent self = game::self ();
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_TINY);
	}
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 30.0f);
	}
	// Really fast at turning
	self.set (&qfields::yaw_speed, 35.0f);
	// Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	// Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// Always go into pain
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// no humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// Silent feet
	self.set (&qfields::ad_steptype, qk::ad_FS_FLYING);
	// No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, qk::ad_MONAI_ABOVEDIST);
	}
	// no rotation at spawn
	self.set (&qfields::ad_meleeattack, G->time + 4.0f);
	// idle rotate left/right
	self.set (&qfields::mangle, self->angles);
	// Tilt/turn head animations
	self.set (&qfields::ad_idlebusy, 0.0f);
	// Reverse direction for idle
	self.set (&qfields::ad_idlereverse, 0.0f);
	if (self->ad_velocityfriction <= 0.0f)
	{
		self.set (&qfields::ad_velocityfriction, 0.800000012f + (qbi::random () * 0.100000001f));
	}
	// Randomize eye glow
	self.set (&qfields::ad_exactskin, qbi::rint (qbi::random () * 5.0f));
	// Setup old enemy
	self.set (&qfields::ad_lostenemy, G->world);
	// Stop lost timer
	self.set (&qfields::ad_losttimer, qk::ad_LARGE_TIMER);
	// Not searching for an enemy
	self.set (&qfields::ad_lostsearch, 0.0f);
	self.set (&qfields::ad_deathstring, qstr::was_found_by_a_lost_soul);
	self.set (&qfields::ad_poisonous, 0.0f);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_LostCheckAttack));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_lost_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_lost_die));
	if (self->ad_classtype == qk::ad_CT_MINIONLOSTSOUL)
	{
		self.set (&qfields::ad_th_run, game::Fn (fnum::ad_lost_grow));
		self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_lost_grow));
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_lost_grow));
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_SUB_Null));
	}
	else
	{
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_lost_stand1));
		self.set (&qfields::ad_th_altstand, game::Fn (fnum::ad_lost_guard1));
		self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_lost_walk1));
		self.set (&qfields::ad_th_run, game::Fn (fnum::ad_lost_run1));
		self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_lost_melee1));
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_lost_charge1));
		self.set (&qfields::ad_th_charge, game::Fn (fnum::ad_lost_charge2));
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_MONLOSTSOUL);
	self.set (&qfields::ad_classgroup, qk::ad_CG_WIZARD);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEFLY);
	qc::ad_monster_start ();
}

// ad/ad_mon_lostsoul.qc:631
void ad_minion_lostsoul (glm::vec3 ad_minion_org, Ent ad_minion_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_lostsoul);
	if (qc::ad_entity_pcontent (game::self (), ad_minion_org) != 0.0f)
	{
		return;
	}
	// Update spawn counters
	qc::ad_update_minioncount (G->self, 1.0f);
	int ad_minion = bi::spawn ().ofs ();
	// For function searching
	Ent (ad_minion).set (&qfields::classname, qstr::monster_lostsoul);
	// Move to new location
	bi::setorigin (Ent (ad_minion), ad_minion_org);
	// Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, G->self);
	// make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, qk::ad_CT_MINIONLOSTSOUL);
	// Target to attack
	Ent (ad_minion).set (&qfields::enemy, ad_minion_targ);
	Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
	// Don't turn on master
	Ent (ad_minion).set (&qfields::ad_classgroup, qk::ad_CG_WIZARD);
	// Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, 1.0f);
	// Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, 1.0f);
	Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_lostsoul_mdl);
	Ent (ad_minion).set (&qfields::ad_pain_sound, qstr::lostsoul_pain1_wav);
	Ent (ad_minion).set (&qfields::ad_idle_sound, qstr::lostsoul_idle1_wav);
	Ent (ad_minion).set (&qfields::ad_idle_sound2, qstr::lostsoul_idle2_wav);
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	Ent (ad_minion).set (&qfields::think, game::Fn (fnum::ad_setup_lostsoul));
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_lostsoul[] = {
	// ad/ad_mon_lostsoul.qc:251
	{fnum::ad_lost_stand1, 0, fnum::ad_lost_stand1, ad_lost_stand1_act}, // $idle1

	// ad/ad_mon_lostsoul.qc:259
	{fnum::ad_lost_walk1, 0, fnum::ad_lost_walk1, ad_lost_walk1_act}, // $idle1

	// ad/ad_mon_lostsoul.qc:265
	{fnum::ad_lost_run1, 0, fnum::ad_lost_run1, ad_lost_run1_act}, // $idle1

	// ad/ad_mon_lostsoul.qc:412
	{fnum::ad_lost_grow1, 66, fnum::ad_lost_grow2}, // $grow1
	{fnum::ad_lost_grow2, 67, fnum::ad_lost_grow3, [] (Ent self) { qc::ad_lost_growangle (self); }}, // $grow2
	{fnum::ad_lost_grow3, 68, fnum::ad_lost_grow4, [] (Ent self) { qc::ad_lost_growangle (self); }}, // $grow3
	{fnum::ad_lost_grow4, 69, fnum::ad_lost_grow5, [] (Ent self) { qc::ad_lost_growangle (self); }}, // $grow4
	{fnum::ad_lost_grow5, 70, fnum::ad_lost_grow6, [] (Ent self) { qc::ad_lost_growangle (self); }}, // $grow5
	{fnum::ad_lost_grow6, 71, fnum::ad_lost_grow7, [] (Ent self) { qc::ad_lost_growangle (self); }}, // $grow6
	{fnum::ad_lost_grow7, 72, fnum::ad_lost_grow8, [] (Ent self) { qc::ad_lost_growangle (self); }}, // $grow7
	{fnum::ad_lost_grow8, 73, fnum::ad_lost_grow9, [] (Ent self) { qc::ad_lost_growangle (self); }}, // $grow8
	{fnum::ad_lost_grow9, 74, fnum::ad_lost_grow10, [] (Ent self) { qc::ad_lost_growangle (self); }}, // $grow9
	{fnum::ad_lost_grow10, 75, fnum::ad_lost_run1, ad_lost_grow10_act}, // $grow10

	// ad/ad_mon_lostsoul.qc:506
	{fnum::ad_lost_die1, 54, fnum::ad_lost_die2}, // $pain1
	{fnum::ad_lost_die2, 55, fnum::ad_lost_die2, ad_lost_die2_act}, // $pain2
};
// clang-format on
extern const game::FrameTable ad_mon_lostsoul_frames {frames_ad_mon_lostsoul, (int)Q_COUNTOF (frames_ad_mon_lostsoul)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
